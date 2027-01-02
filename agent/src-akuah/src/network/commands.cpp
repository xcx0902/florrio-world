#include "functions.hpp"
#include "entities/hitfeedback.hpp"

// 原函式 2418
void receivecommands(U32 context, U32 stream, U32 skip) {
    U32 value3 = 0, scratch4 = 0, value5 = 0, scratch6 = 0, value7 = 0, scratch8 = 0;
    U32 scratch9 = 0, value10 = 0, scratch11 = 0, scratch12 = 0, frame = 0, scratch14 = 0;
    U32 scratch15 = 0, scratch16 = 0, scratch17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6, word8;
    U32 word9, word10, word12;
    U64 value25 = 0, value26 = 0, value27 = 0, value28 = 0, wide1, wide0;
    U64 wide2, wide3;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 magnitude;
    F32 magnitude2;
    F32 magnitude3;
    F32 magnitude4;
    F32 magnitude5;
    F32 magnitude6;
    F32 magnitude7;
    F32 magnitude8;
    F32 magnitude9;
    F32 magnitude10;
    F32 magnitude11;
    F32 magnitude12;
    F32 magnitude13;
    F32 value35 = 0, value36 = 0, value37 = 0, value38 = 0, real1, real2;
    F32 minimum;
    F32 minimum4;
    F32 minimum5;
    F32 real3, real0;
    F32 minimum2;
    F32 minimum3;
    F64 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    F64 value45 = 0, value46 = 0, decimal1, decimal2, decimal0, decimal3;
    F64 decimal4;
    frame = clientmem::pushframe(160);
    value5 = stream;
    scratch8 = load<U32>(value5, 0);
    scratch12 = load<U32>(stream, 4);
    if (load<U32>(stream, 12)) {
        store<U32>(value5, 12, 0u);
        scratch4 = load<U32>(value5, 8);
        stream = scratch4 + 1u;
        store<U32>(value5, 8, stream);
        value3 = scratch4 + 2u;
        word1 = value3;
        if (scratch12 < word1) {
            value3 = stream;
            goto done4;
        }
        store<U32>(value5, 8, value3);
        stream = load<S8>((stream + scratch8), 0u);
        value7 = stream & 127u;
        if (S32(stream) >= 0) goto done5;
        if (value3 == scratch12) goto done5;
        scratch4 = scratch4 + 3u;
        word0 = scratch4;
        if (word0 <= scratch12) goto done7;
        scratch4 = value3;
        goto done6;
    }
    stream = load<U32>(value5, 8);
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done4;
    }
    store<U32>(value5, 8, value3);
    scratch4 = load<S8>((stream + scratch8), 0u);
    value7 = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done5;
    if (value3 == scratch12) goto done5;
    scratch4 = stream + 2u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = value3;
        goto done11;
    }
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
done11:;
    value7 = ((scratch6 & 127u) << 7) | value7;
    if (S32(S8(scratch6)) >= 0) {
        value3 = scratch4;
        goto done5;
    }
    if (scratch4 == scratch12) {
        value3 = scratch4;
        goto done5;
    }
    scratch6 = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = scratch4;
        goto done15;
    }
    store<U32>(value5, 8, value3);
    scratch6 = U32(load<U8>((scratch4 + scratch8), 0u));
done15:;
    value7 = ((scratch6 & 127u) << 14) | value7;
    if (S32(S8(scratch6)) >= 0) goto done5;
    if (value3 == scratch12) goto done5;
    scratch6 = 0u;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = value3;
        goto done17;
    }
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
done17:;
    value7 = ((scratch6 & 127u) << 21) | value7;
    if (S32(S8(scratch6)) >= 0) {
        value3 = scratch4;
        goto done5;
    }
    if (scratch4 == scratch12) {
        value3 = scratch4;
        goto done5;
    }
    scratch6 = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = scratch4;
        goto done21;
    }
    store<U32>(value5, 8, value3);
    scratch6 = U32(load<U8>((scratch4 + scratch8), 0u));
done21:;
    value7 = (scratch6 << 28) | value7;
    goto done5;
done7:;
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
done6:;
    value7 = ((scratch6 & 127u) << 7) | value7;
    if (S32(S8(scratch6)) >= 0) {
        value3 = scratch4;
        goto done5;
    }
    if (scratch4 == scratch12) {
        value3 = scratch4;
        goto done5;
    }
    scratch6 = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = scratch4;
        goto done25;
    }
    store<U32>(value5, 8, value3);
    scratch6 = U32(load<U8>((scratch4 + scratch8), 0u));
done25:;
    value7 = ((scratch6 & 127u) << 14) | value7;
    if (S32(S8(scratch6)) >= 0) goto done5;
    if (value3 == scratch12) goto done5;
    scratch6 = 0u;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = value3;
        goto done27;
    }
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
done27:;
    value7 = ((scratch6 & 127u) << 21) | value7;
    if (S32(S8(scratch6)) >= 0) {
        value3 = scratch4;
        goto done5;
    }
    if (scratch4 == scratch12) {
        value3 = scratch4;
        goto done5;
    }
    scratch6 = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = scratch4;
        goto done31;
    }
    store<U32>(value5, 8, value3);
    scratch6 = U32(load<U8>((scratch4 + scratch8), 0u));
done31:;
    value7 = (scratch6 << 28) | value7;
done5:;
    switch ((value7 - 1u)) {
        case 0: goto done35;
        case 1: goto done35;
        case 2: goto done72;
        case 3: goto done35;
        case 4: goto done71;
        case 5: goto done70;
        case 6: goto done69;
        case 7: goto done68;
        case 8: goto done35;
        case 9: goto done67;
        case 10: goto done35;
        case 11: goto done35;
        case 12: goto done66;
        case 13: goto done65;
        case 14: goto done35;
        case 15: goto done35;
        case 16: goto done64;
        case 17: goto done63;
        case 18: goto done35;
        case 19: goto done35;
        case 20: goto done35;
        case 21: goto done35;
        case 22: goto done62;
        case 23: goto done35;
        case 24: goto done61;
        case 25: goto done35;
        case 26: goto done35;
        case 27: goto done60;
        case 28: goto done35;
        case 29: goto done35;
        case 30: goto done35;
        case 31: goto done35;
        case 32: goto done35;
        case 33: goto done59;
        case 34: goto done35;
        case 35: goto done35;
        case 36: goto done35;
        case 37: goto done35;
        case 38: goto done58;
        case 39: goto done57;
        case 40: goto done35;
        case 41: goto done35;
        case 42: goto done56;
        case 43: goto done35;
        case 44: goto done55;
        case 45: goto done35;
        case 46: goto done35;
        case 47: goto done35;
        case 48: goto done35;
        case 49: goto done35;
        case 50: goto done35;
        case 51: goto done54;
        case 52: goto done35;
        case 53: goto done35;
        case 54: goto done35;
        case 55: goto done35;
        case 56: goto done35;
        case 57: goto done35;
        case 58: goto done35;
        case 59: goto done35;
        case 60: goto done53;
        case 61: goto done52;
        case 62: goto done51;
        case 63: goto done35;
        case 64: goto done50;
        case 65: goto done35;
        case 66: goto done35;
        case 67: goto done35;
        case 68: goto done35;
        case 69: goto done49;
        case 70: goto done48;
        case 71: goto done47;
        case 72: goto done35;
        case 73: goto done46;
        case 74: goto done35;
        case 75: goto done45;
        case 76: goto done44;
        case 77: goto done43;
        case 78: goto done35;
        case 79: goto done35;
        case 80: goto done35;
        case 81: goto done42;
        case 82: goto done41;
        case 83: goto done35;
        case 84: goto done35;
        case 85: goto done35;
        case 86: goto done35;
        case 87: goto done40;
        case 88: goto done35;
        case 89: goto done39;
        case 90: goto done38;
        case 91: goto done35;
        case 92: goto done35;
        case 93: goto done35;
        case 94: goto done35;
        case 95: goto done37;
        case 96: goto done36;
        default: goto done4;
    }
done72:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    value7 = load<U32>(frame, 8);
    if (!(!skip)) goto branch73;
    context = load<U32>(frame, 0);
    skip = value7;
    scratch8 = stackptr + 4294967232u;
    stackptr = scratch8;
    if (!load<U8>(5650716u, 0)) goto done74;
    stream = load<U32>(5650704u, 0);
    word0 = stream;
    if (!word0) goto done74;
    if (context != stream) goto done74;
    scratch4 = load<U32>(5650712u, 0);
    context = scratch4 + stream;
    do {
        word0 = load<U8>(scratch4, 0);
        if (word0 != U32(load<U8>(skip, 0))) goto done74;
        ++skip;
        ++scratch4;
        word0 = scratch4;
    } while (word0 != context);
    if (load<U8>(6370596u, 0)) {
        scratch9 = load<U32>(6370592u, 0);
        goto done76;
    }
    store<U32>(scratch8, 16, 0u);
    scratch9 = browserint(4632611u, 303300u, (scratch8 + 16u));
    store<U8>(6370596u, 0, 1u);
    store<U32>(6370592u, 0, scratch9);
done76:;
    scratch6 = textlength(scratch9);
    if (load<U8>(5402656u, 0)) {
        skip = U32(load<U8>(5402655u, 0));
        goto done78;
    }
    context = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    skip = context != 0u;
    store<U8>(5402655u, 0, skip);
done78:;
    if (!(skip & 255u)) goto done80;
    context = load<U32>(5650704u, 0);
    word0 = context;
    if (!word0) goto done80;
    store<U64>(scratch8, 56, 0ull);
    store<U32>(scratch8, 52, context);
    store<U32>(scratch8, 48, load<U32>(5650712u, 0));
    buffers992((scratch8 + 32u), (scratch8 + 48u), 0u);
    scratch4 = load<U32>(scratch8, 32);
    context = load<U32>(scratch8, 36);
    skip = load<U8>(scratch8, 43);
    stream = S32((skip << 24)) >> (24 & 31);
    value3 = S32(stream) < 0;
    scratch12 = value3 ? context : skip;
    if (!scratch12) goto branch81;
    value10 = value3 ? scratch4 : (scratch8 + 32u);
    skip = 0u;
    if (!((scratch12 - 1u) >= 3u)) goto branch82;
    value5 = scratch12 & 4294967292u;
repeat83:;
    context = 45u;
    stream = 45u;
    scratch4 = skip + value10;
    value3 = load<U8>(scratch4, 0);
    switch ((value3 - 43u)) {
        case 0: goto done84;
        case 1: goto done85;
        case 2: goto done85;
        case 3: goto done85;
        case 4: goto done86;
        default: goto done85;
    }
done86:;
    stream = 95u;
    goto done84;
done85:;
    stream = value3;
done84:;
    store<U8>(scratch4, 0, stream);
    value3 = value10 + (skip | 1u);
    stream = load<U8>(value3, 0);
    switch ((stream - 43u)) {
        case 0: goto done87;
        case 1: goto done88;
        case 2: goto done88;
        case 3: goto done88;
        case 4: goto done89;
        default: goto done88;
    }
done89:;
    context = 95u;
    goto done87;
done88:;
    context = stream;
done87:;
    store<U8>(value3, 0, context);
    context = 45u;
    stream = 45u;
    scratch4 = value10 + (skip | 2u);
    value3 = load<U8>(scratch4, 0);
    switch ((value3 - 43u)) {
        case 0: goto done90;
        case 1: goto done91;
        case 2: goto done91;
        case 3: goto done91;
        case 4: goto done92;
        default: goto done91;
    }
done92:;
    stream = 95u;
    goto done90;
done91:;
    stream = value3;
done90:;
    store<U8>(scratch4, 0, stream);
    value3 = value10 + (skip | 3u);
    stream = load<U8>(value3, 0);
    switch ((stream - 43u)) {
        case 0: goto done93;
        case 1: goto done94;
        case 2: goto done94;
        case 3: goto done94;
        case 4: goto done95;
        default: goto done94;
    }
done95:;
    context = 95u;
    goto done93;
done94:;
    context = stream;
done93:;
    store<U8>(value3, 0, context);
    skip = skip + 4u;
    word0 = skip;
    if (word0 != value5) goto repeat83;
branch82:;
    scratch4 = scratch12 & 3u;
    if (!scratch4) goto branch96;
repeat97:;
    context = 45u;
    value3 = skip + value10;
    stream = load<U8>(value3, 0);
    switch ((stream - 43u)) {
        case 0: goto done98;
        case 1: goto done99;
        case 2: goto done99;
        case 3: goto done99;
        case 4: goto done100;
        default: goto done99;
    }
done100:;
    context = 95u;
    goto done98;
done99:;
    context = stream;
done98:;
    store<U8>(value3, 0, context);
    ++skip;
    ++value20;
    word0 = value20;
    if (word0 != scratch4) goto repeat97;
branch96:;
    skip = load<U8>(scratch8, 43);
    stream = skip;
    word0 = stream;
    scratch4 = load<U32>(scratch8, 32);
    context = load<U32>(scratch8, 36);
branch81:;
    store<U32>(scratch8, 0, scratch9);
    store<U32>(scratch8, 4, scratch6);
    stream = S32(S8(stream)) < 0;
    store<U32>(scratch8, 8, (stream ? scratch4 : (scratch8 + 32u)));
    store<U32>(scratch8, 12, (stream ? context : skip));
    word0 = browserint(4620284u, 443397u, scratch8);
    textview{scratch8, 32}.release();
done80:;
    if (!load<U8>(5650716u, 0)) goto done74;
    store<U32>(5650704u, 0, 0u);
    freeblock(load<U32>(5650712u, 0));
    textview{5650688u}.release();
    store<U32>(5650676u, 0, 0u);
    freeblock(load<U32>(5650684u, 0));
    store<U32>(5650660u, 0, 0u);
    freeblock(load<U32>(5650668u, 0));
    textview{5650644u}.release();
    store<U8>(5650716u, 0, 0u);
done74:;
    clientmem::popframe(scratch8, 64);
branch73:;
    freeblock(value7);
    goto done3;
done71:;
    value7 = 0u;
    stream = value3 + 4u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = value3;
        word0 = 0u;
        goto done103;
    }
    scratch4 = value3 + 1u;
    store<U32>(value5, 8, scratch4);
    value10 = U32(load<U8>((value3 + scratch8), 0u));
    scratch6 = value3 + 2u;
    store<U32>(value5, 8, scratch6);
    scratch9 = U32(load<U8>((scratch4 + scratch8), 0u));
    scratch4 = value3 + 3u;
    store<U32>(value5, 8, scratch4);
    value3 = U32(load<U8>((scratch6 + scratch8), 0u));
    store<U32>(value5, 8, stream);
    word0 = ((value10 | (scratch9 << 8)) | (value3 << 16)) | (U32(load<U8>((scratch4 + scratch8), 0u)) << 24);
done103:;
    scratch4 = word0;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done105;
    }
    store<U32>(value5, 8, value3);
    value7 = U32(load<U8>((stream + scratch8), 0u));
done105:;
    word0 = frame;
    stream = value3 + 4u;
    word2 = stream;
    if (scratch12 >= word2) {
        value30 = load<F32>((value3 + scratch8), 0u);
        store<U32>(value5, 8, stream);
        magnitude = __builtin_fabsf(value30);
        word4 = magnitude >= __builtin_inff();
        word3 = magnitude < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value30 == value30) ? (word4 ? 0.0f : value30) : 0.0f);
        goto done107;
    }
    real1 = 0.0f;
done107:;
    store<F32>(word0, 8, real1);
    store<U8>(frame, 4, value7);
    store<U32>(frame, 0, U32(__builtin_rotateleft32(scratch4, 15u)));
    if (skip) goto done3;
    value10 = load<U32>(context, 1388) + 25360u;
    scratch4 = 0u;
    scratch8 = clientmem::pushframe(80);
    skip = load<U32>(frame, 0);
    word0 = skip;
    if (word0 < 32768u) goto done108;
    stream = load<U32>((value10 - 25360u), 0u);
    context = load<U32>(((stream + ((skip >> 7) & 252u)) + 1504u), 0u);
    word0 = context;
    if (!word0) goto done108;
    scratch12 = context + ((skip & 511u) * 408u);
    scratch9 = load<U32>(scratch12, 28);
    word0 = scratch9;
    if ((word0 ^ skip) > 32767u) goto done108;
    if (load<U8>(6245084u, 0)) {
        if (!load<U8>(6245044u, 0)) goto done108;
    }
    if (!(U32(load<U8>(scratch12, 59)) & 4u)) goto done110;
    value5 = load<U32>(stream, 1388);
    value25 = (U64(((scratch9 & 32767u) ^ (scratch9 >> 15)))) * 3432918353ull;
    value25 = (value25 >> (32ull & 63)) ^ value25;
    value27 = (value25 & 127ull) * 72340172838076673ull;
    context = U32(value25) >> 7;
    stream = load<U32>(scratch12, 0);
    skip = load<U32>(stream, 860);
    value7 = load<U32>(stream, 868);
    stream = load<U32>(stream, 856);
repeat111:;
    value3 = context & value7;
    value25 = (load<U64>((stream + value3), 0u)) ^ value27;
    value26 = ((value25 ^ 18446744073709551615ull) & (value25 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value26)) {
        do {
            context = skip + ((((U32(U64(__builtin_ctzg(value26, 64))) >> 3) + value3) & value7) << 3);
            word0 = context;
            if (load<U32>(word0, 0) == scratch9) goto done112;
            value26 = (value26 - 1ull) & value26;
            wide0 = value26;
        } while (wide0 != 0ull);
    }
    scratch4 = scratch4 + 8u;
    context = scratch4 + value3;
    goto repeat111;
done112:;
    value7 = load<U32>(context, 4);
    word0 = value7;
    if (!word0) goto done110;
    decimal1 = load<F64>(value7, 32);
    store<F64>(value7, 32, (decimal1 + F64(load<F32>(frame, 8))));
    if (load<F64>(value7, 16) == 0.0) {
        store<F64>(value7, 16, load<F64>(value5, 560));
    }
    store<F64>(value7, 24, load<F64>(value5, 560));
    if (load<U8>(6363944u, 0)) {
        stream = load<U32>(6363940u, 0);
        goto done116;
    }
    stream = localization399(55834944834ull);
    store<U8>(6363944u, 0, 1u);
    store<U32>(6363940u, 0, stream);
done116:;
    value29 = load<F32>(frame, 8);
    store<U8>(scratch8, 64, 9u);
    store<F32>(scratch8, 56, value29);
    value27 = U64((scratch8 + 56u));
    formatlabel((scratch8 + 72u), stream, (value27 | 4294967296ull), 1u);
    scratch4 = value7 + 60u;
    value25 = load<U64>(scratch8, 72);
    value3 = U32(value25);
    word0 = load<U32>((value7 + 64u), 0u);
    context = load<U8>(value7, 71);
    stream = S32(S8(context)) < 0;
    skip = stream ? word0 : context;
    word0 = skip;
    context = U32((value25 >> (32ull & 63)));
    word1 = context;
    if (word0 == word1) {
        if (!skip) goto done118;
        word0 = load<U32>(scratch4, 0);
        if (!(comparebytes((stream ? word0 : scratch4), value3, skip))) goto done118;
    }
    if (load<U8>(value7, 44)) {
        store<U8>(value7, 44, 0u);
    }
    if (load<U8>(value7, 56)) {
        store<U8>(value7, 56, 0u);
    }
    assigntextbytes(scratch4, value3, context);
done118:;
    if (load<U8>(6363952u, 0)) {
        stream = load<U32>(6363948u, 0);
        goto done122;
    }
    stream = localization399(60129927990ull);
    store<U8>(6363952u, 0, 1u);
    store<U32>(6363948u, 0, stream);
done122:;
    value39 = load<F64>(value7, 32);
    store<U8>(scratch8, 64, 10u);
    store<F64>(scratch8, 56, value39);
    formatlabel((scratch8 + 48u), stream, (value27 | 4294967296ull), 1u);
    scratch4 = value7 + 108u;
    value25 = load<U64>(scratch8, 48);
    value3 = U32(value25);
    word0 = load<U32>(value7, 112);
    context = load<U8>(value7, 119);
    stream = S32(S8(context)) < 0;
    skip = stream ? word0 : context;
    word0 = skip;
    context = U32((value25 >> (32ull & 63)));
    word1 = context;
    if (word0 == word1) {
        if (!skip) goto done124;
        word0 = load<U32>(scratch4, 0);
        if (!(comparebytes((stream ? word0 : scratch4), value3, skip))) goto done124;
    }
    if (load<U8>(value7, 92)) {
        store<U8>(value7, 92, 0u);
    }
    if (load<U8>(value7, 104)) {
        store<U8>(value7, 104, 0u);
    }
    assigntextbytes(scratch4, value3, context);
done124:;
    value40 = load<F64>(value7, 32);
    decimal0 = load<F64>(value5, 560);
    value39 = decimal0 - load<F64>(value7, 16);
    decimal0 = value39;
    if (!U32(decimal0 <= 1000.0)) {
        value40 = value40 / (value39 / 1000.0);
    }
    if (load<U8>(6363960u, 0)) {
        stream = load<U32>(6363956u, 0);
        goto done129;
    }
    stream = localization399(51540022621ull);
    store<U8>(6363960u, 0, 1u);
    store<U32>(6363956u, 0, stream);
done129:;
    store<U8>(scratch8, 64, 10u);
    store<F64>(scratch8, 56, value40);
    formatlabel((scratch8 + 40u), stream, (value27 | 4294967296ull), 1u);
    scratch4 = value7 + 156u;
    value25 = load<U64>(scratch8, 40);
    value3 = U32(value25);
    word0 = load<U32>(value7, 160);
    context = load<U8>(value7, 167);
    stream = S32(S8(context)) < 0;
    skip = stream ? word0 : context;
    word0 = skip;
    context = U32((value25 >> (32ull & 63)));
    word1 = context;
    if (word0 == word1) {
        if (!skip) goto done110;
        word0 = load<U32>(scratch4, 0);
        if (!(comparebytes((stream ? word0 : scratch4), value3, skip))) goto done110;
    }
    if (load<U8>(value7, 140)) {
        store<U8>(value7, 140, 0u);
    }
    if (load<U8>(value7, 152)) {
        store<U8>(value7, 152, 0u);
    }
    assigntextbytes(scratch4, value3, context);
done110:;
    value5 = U32(load<U8>(frame, 4));
    stream = load<U32>(value10, 0);
    if (stream) {
        context = load<U32>(value10, 8);
        stream = context + (stream * 96u);
        do {
            word0 = load<U32>(context, 0);
            if (word0 != load<U32>(frame, 0)) goto done137;
            decimal0 = clockms();
            if (!U32((decimal0 - load<F64>(context, 24)) < 200.0)) goto done137;
            if (load<U32>(context, 4) == value5) goto done134;
        done137:;
            context = context + 96u;
            word0 = context;
        } while (word0 != stream);
        word0 = load<U32>(value10, 0);
        goto done135;
    }
    word0 = 0u;
done135:;
    value7 = word0;
    context = load<U32>(value10, 4);
    word0 = context;
    scratch4 = value7 + 1u;
    word1 = scratch4;
    if (word0 < word1) {
        context = context ? (context << 1) : 1u;
        do {
            stream = context;
            context = stream << 1;
        } while (stream < scratch4);
        value3 = load<U32>(value10, 8);
        skip = allocblock((stream * 96u));
        if (load<U32>(value10, 0)) {
            scratch6 = 0u;
            do {
                context = scratch6 * 96u;
                scratch9 = skip + context;
                context = context + value3;
                store<U64>(scratch9, 0, load<U64>(context, 0));
                store<U64>(scratch9, 40, load<U64>(context, 40));
                store<U64>(scratch9, 32, load<U64>(context, 32));
                store<U64>(scratch9, 24, load<U64>(context, 24));
                store<U64>(scratch9, 16, load<U64>(context, 16));
                store<U64>(scratch9, 8, load<U64>(context, 8));
                store<U8>((scratch9 + 64u), 0u, U32(load<U8>((context + 64u), 0u)));
                store<U64>(scratch9, 56, load<U64>(context, 56));
                store<U64>(scratch9, 48, load<U64>(context, 48));
                store<U32>(scratch9, 76, load<U32>(context, 76));
                store<U64>(scratch9, 68, load<U64>(context, 68));
                store<U64>(context, 68, 0ull);
                store<U32>(context, 76, 0u);
                store<U64>(scratch9, 88, load<U64>(context, 88));
                store<U64>(scratch9, 80, load<U64>(context, 80));
                textview{context, 68}.release();
                ++scratch6;
                word0 = scratch6;
            } while (word0 < load<U32>(value10, 0));
        }
        freeblock(value3);
        store<U32>(value10, 8, skip);
        store<U32>(value10, 4, stream);
    }
    skip = load<U32>(value10, 8);
    stream = value7 * 96u;
    context = skip + stream;
    scratch9 = fillmemory(context, 0u, 96u);
    value39 = clockms();
    store<U8>(scratch9, 79, 0u);
    store<U8>((scratch9 + 64u), 0u, 0u);
    store<U8>(scratch9, 56, 0u);
    store<U8>(scratch9, 52, 0u);
    store<F64>(scratch9, 24, value39);
    store<U8>(scratch9, 68, 0u);
    store<U64>(scratch9, 32, 0ull);
    store<U64>(scratch9, 40, 0ull);
    store<U8>(scratch9, 48, 0u);
    store<U64>(scratch9, 88, 4719772410523796111ull);
    store<U16>(scratch9, 84, 0u);
    store<U32>(scratch9, 80, 16777215u);
    store<U32>(value10, 0, scratch4);
    store<U32>(scratch9, 0, load<U32>(frame, 0));
    value3 = 206u;
    value20 = 118u;
    scratch4 = 219u;
    switch (value5) {
        case 0: goto done145;
        case 1: goto done146;
        case 2: goto done147;
        case 3: goto done144;
        default: goto done143;
    }
done147:;
    value3 = 54u;
    value20 = 255u;
    scratch4 = 231u;
done146:;
    store<U8>(scratch9, 82, scratch4);
    store<U8>(scratch9, 81, value20);
    store<U8>(scratch9, 80, value3);
    goto done143;
done145:;
    store<U8>(scratch9, 82, 85u);
    store<U16>(scratch9, 80, 22015u);
    goto done143;
done144:;
    store<U8>(scratch9, 82, 201u);
    store<U16>(scratch9, 80, 38143u);
    store<U32>((stream + skip), 8u, 1u);
done143:;
    stream = load<U32>(scratch12, 84);
    word0 = stream;
    if (!load<U8>(word0, 352)) {
        mathusers452(stream);
    }
    value39 = load<F64>(stream, 360);
    store<F32>(scratch9, 36, F32(load<F64>(stream, 368)));
    store<F32>(scratch9, 32, F32(value39));
    stream = skip + (value7 * 96u);
    store<U32>(stream, 4, value5);
    switch (load<U32>(stream, 8)) {
        case 0: goto done150;
        case 1: goto done149;
        default: goto done134;
    }
done150:;
    value30 = owners425(-200.0f, 200.0f);
    value29 = owners425(-500.0f, -400.0f);
    store<F32>(stream, 40, value30);
    store<F32>(stream, 44, value29);
    goto done134;
done149:;
    store<F32>(stream, 40, owners425(-50.0f, 50.0f));
    store<U32>(stream, 44, 3259498496u);
done134:;
    switch ((load<U32>(context, 4) - 4u)) {
        case 0: goto done154;
        case 1: goto done153;
        default: goto done152;
    }
done154:;
    if (load<U8>(6363968u, 0)) {
        stream = load<U32>(6363964u, 0);
        goto done155;
    }
    buffers386((scratch8 + 56u), 60129915143ull);
    word0 = 6363964u;
    if (!load<U8>(scratch8, 60)) {
        store<U32>(scratch8, 20, 372999u);
        store<U32>(scratch8, 16, 14u);
        recordwriters381(376503u, (scratch8 + 16u));
        word1 = 0u;
        goto done157;
    }
    word1 = load<U32>(scratch8, 56);
done157:;
    stream = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363968u, 0, 1u);
done155:;
    formatlabel((scratch8 + 56u), stream, 0ull, 1u);
    value7 = context + 68u;
    value25 = load<U64>(scratch8, 56);
    scratch4 = U32(value25);
    word0 = load<U32>(context, 72);
    stream = load<U8>(context, 79);
    skip = S32(S8(stream)) < 0;
    value3 = skip ? word0 : stream;
    word0 = value3;
    stream = U32((value25 >> (32ull & 63)));
    word1 = stream;
    if (word0 == word1) {
        if (!value3) goto done159;
        word0 = load<U32>(value7, 0);
        if (!(comparebytes((skip ? word0 : value7), scratch4, value3))) goto done159;
    }
    if (load<U8>(context, 52)) {
        store<U8>(context, 52, 0u);
    }
    if (load<U8>((context + 64u), 0u)) {
        store<U8>(context, 64, 0u);
    }
    assigntextbytes(value7, scratch4, stream);
done159:;
    if (load<F32>(context, 92) == 12.0f) goto done108;
    store<U32>(context, 92, 1094713344u);
    if (load<U8>(context, 52)) {
        store<U8>(context, 52, 0u);
    }
    context = context + 64u;
    word0 = context;
    if (load<U8>(word0, 0)) goto done151;
    goto done108;
done153:;
    if (load<U8>(6363976u, 0)) {
        stream = load<U32>(6363972u, 0);
        goto done164;
    }
    buffers386((scratch8 + 56u), 64424907292ull);
    word0 = 6363972u;
    if (!load<U8>(scratch8, 60)) {
        store<U32>(scratch8, 36, 397852u);
        store<U32>(scratch8, 32, 15u);
        recordwriters381(376503u, (scratch8 + 32u));
        word1 = 0u;
        goto done166;
    }
    word1 = load<U32>(scratch8, 56);
done166:;
    stream = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6363976u, 0, 1u);
done164:;
    formatlabel((scratch8 + 56u), stream, 0ull, 1u);
    value7 = context + 68u;
    value25 = load<U64>(scratch8, 56);
    scratch4 = U32(value25);
    word0 = load<U32>(context, 72);
    stream = load<U8>(context, 79);
    skip = S32(S8(stream)) < 0;
    value3 = skip ? word0 : stream;
    word0 = value3;
    stream = U32((value25 >> (32ull & 63)));
    word1 = stream;
    if (word0 == word1) {
        if (!value3) goto done168;
        word0 = load<U32>(value7, 0);
        if (!(comparebytes((skip ? word0 : value7), scratch4, value3))) goto done168;
    }
    if (load<U8>(context, 52)) {
        store<U8>(context, 52, 0u);
    }
    if (load<U8>((context + 64u), 0u)) {
        store<U8>(context, 64, 0u);
    }
    assigntextbytes(value7, scratch4, stream);
done168:;
    if (load<F32>(context, 92) == 12.0f) goto done108;
    store<U32>(context, 92, 1094713344u);
    if (load<U8>(context, 52)) {
        store<U8>(context, 52, 0u);
    }
    context = context + 64u;
    word0 = context;
    if (load<U8>(word0, 0)) goto done151;
    goto done108;
done152:;
    decimal1 = load<F64>(context, 16);
    value39 = decimal1 + F64(load<F32>(frame, 8));
    store<F64>(context, 16, value39);
    store<F64>(scratch8, 0, value39);
    strings539((context + 48u), U32(U32(value39 < 0.95) ? 393295u : 393302u), scratch8);
    value39 = load<F64>(context, 16);
    value39 = U32(value39 > 2.0) ? value39 : 2.0;
    value27 = __builtin_bit_cast(U64, value39);
    if ((value27 - 4606800540372828160ull) <= 581272283906047ull) {
        decimal0 = 0.0;
        if (value27 == 4607182418800017408ull) goto done174;
        value43 = load<F64>(5264u, 0);
        value42 = value39 + -1.0;
        wide1 = U64(__builtin_bit_cast(U64, value42)) & 18446744069414584320ull;
        value44 = __builtin_bit_cast(F64, wide1);
        value45 = value43 * value44;
        value41 = value42 * value42;
        decimal2 = value42 * load<F64>(5336u, 0);
        value46 = value41 * (decimal2 + load<F64>(5328u, 0));
        value40 = value45 + value46;
        value39 = value41 * value41;
        decimal4 = value42 * load<F64>(5400u, 0);
        decimal3 = value41 * (decimal4 + load<F64>(5392u, 0));
        decimal4 = value42 * load<F64>(5384u, 0);
        decimal2 = value39 * (decimal3 + (decimal4 + load<F64>(5376u, 0)));
        decimal4 = value42 * load<F64>(5368u, 0);
        decimal3 = value41 * (decimal4 + load<F64>(5360u, 0));
        decimal4 = value42 * load<F64>(5352u, 0);
        decimal1 = value39 * (decimal2 + (decimal3 + (decimal4 + load<F64>(5344u, 0))));
        decimal0 = value40 + (decimal1 + ((((value42 - value44) * value43) + (value42 * load<F64>(5272u, 0))) + (value46 + (value45 - value40))));
        goto done174;
    }
    stream = U32((value27 >> (48ull & 63)));
    word0 = stream;
    if ((word0 - 32752u) <= 4294934559u) {
        if (!(value27 & 9223372036854775807ull)) {
            stream = stackptr - 16u;
            store<F64>(stream, 8, -1.0);
            decimal0 = load<F64>(stream, 8) / 0.0;
            goto done174;
        }
        if (value27 == 9218868437227405312ull) goto done176;
        if (!U32(U32((stream & 32752u) != 32752u) & U32(stream <= 32767u))) {
            value39 = value39 - value39;
            decimal0 = value39 / value39;
            goto done174;
        }
        decimal0 = value39 * 4503599627370496.0;
        value27 = U64(__builtin_bit_cast(U64, decimal0)) - 234187180623265792ull;
    }
    value25 = value27 - 4604367669032910848ull;
    stream = ((U32((value25 >> (46ull & 63)))) & 63u) << 4;
    value44 = (load<F64>((stream + 5416u), 0u)) + (F64(S32((U32(U64(S64(value25) >> (S64(52ull) & 63)))))));
    value45 = load<F64>(5264u, 0);
    decimal2 = load<F64>((stream + 5408u), 0u);
    decimal3 = __builtin_bit_cast(F64, (value27 - (value25 & 18442240474082181120ull)));
    decimal3 = decimal3 - (load<F64>((stream + 6432u), 0u));
    value41 = decimal2 * (decimal3 - (load<F64>((stream + 6440u), 0u)));
    wide2 = U64(__builtin_bit_cast(U64, value41)) & 18446744069414584320ull;
    value46 = __builtin_bit_cast(F64, wide2);
    value40 = value45 * value46;
    value39 = value44 + value40;
    value43 = value41 * value41;
    decimal3 = value41 * load<F64>(5320u, 0);
    decimal2 = (value43 * value43) * (decimal3 + load<F64>(5312u, 0));
    decimal4 = value41 * load<F64>(5304u, 0);
    decimal3 = value43 * (decimal4 + load<F64>(5296u, 0));
    decimal4 = value41 * load<F64>(5288u, 0);
    decimal1 = value43 * (decimal2 + (decimal3 + (decimal4 + load<F64>(5280u, 0))));
    value39 = value39 + (decimal1 + ((((value41 - value46) * value45) + (load<F64>(5272u, 0) * value41)) + (value40 + (value44 - value39))));
done176:;
    decimal0 = value39;
done174:;
    value39 = decimal0;
    value39 = (decimal0 + value39) + 10.0;
    decimal0 = value39;
    if (__builtin_fabs(decimal0) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value39);
        goto done173;
    }
    word0 = 2147483648u;
done173:;
    stream = word0;
    value29 = F32(S32(U32(U32(S32(stream) < 50) ? word0 : 50u)));
    if (value29 == load<F32>(context, 92)) goto done108;
    store<F32>(context, 92, value29);
    if (load<U8>(context, 52)) {
        store<U8>(context, 52, 0u);
    }
    context = context + 64u;
    word0 = context;
    if (!load<U8>(word0, 0)) goto done108;
done151:;
    store<U8>(context, 0, 0u);
done108:;
    clientmem::popframe(scratch8, 80);
    goto done3;
done70:;
    if (skip) goto done3;
    store<U8>(5455692u, 0, 0u);
    goto done3;
done69:;
    scratch4 = 0u;
    value3 = 0u;
    store<U64>(frame, 4, 0ull);
    store<U64>(frame, 11, 0ull);
    value7 = frame + 4u;
    scratch6 = load<U32>(value5, 0);
    scratch12 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
        scratch9 = load<U32>(value5, 8);
        stream = scratch9 + 1u;
        store<U32>(value5, 8, stream);
        context = scratch9 + 2u;
        word0 = context;
        if (word0 > scratch12) goto done182;
        store<U32>(value5, 8, context);
        stream = load<S8>((stream + scratch6), 0u);
        value3 = stream & 127u;
        if (S32(stream) >= 0) goto done182;
        if (context == scratch12) goto done182;
        stream = scratch9 + 3u;
        word0 = stream;
        if (word0 <= scratch12) goto done184;
        stream = context;
        goto done183;
    }
    scratch9 = load<U32>(value5, 8);
    stream = scratch9 + 1u;
    word0 = stream;
    if (word0 > scratch12) goto done182;
    store<U32>(value5, 8, stream);
    context = load<S8>((scratch6 + scratch9), 0u);
    value3 = context & 127u;
    if (S32(context) >= 0) goto done182;
    if (stream == scratch12) goto done182;
    context = scratch9 + 2u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done186;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + scratch6), 0u));
done186:;
    value3 = ((scratch4 & 127u) << 7) | value3;
    if (S32(S8(scratch4)) >= 0) goto done182;
    if (context == scratch12) goto done182;
    scratch4 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done188;
    }
    store<U32>(value5, 8, stream);
    scratch4 = U32(load<U8>((context + scratch6), 0u));
done188:;
    value3 = ((scratch4 & 127u) << 14) | value3;
    if (S32(S8(scratch4)) >= 0) goto done182;
    if (stream == scratch12) goto done182;
    context = 0u;
    scratch4 = stream + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = stream;
        goto done190;
    }
    store<U32>(value5, 8, scratch4);
    context = U32(load<U8>((stream + scratch6), 0u));
done190:;
    value3 = ((context & 127u) << 21) | value3;
    if (S32(S8(context)) >= 0) goto done182;
    if (scratch4 == scratch12) goto done182;
    context = scratch4 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((scratch4 + scratch6), 0u)) << 28;
        goto done192;
    }
    word0 = 0u;
done192:;
    value3 = word0 | value3;
    goto done182;
done184:;
    store<U32>(value5, 8, stream);
    scratch4 = U32(load<U8>((context + scratch6), 0u));
done183:;
    value3 = ((scratch4 & 127u) << 7) | value3;
    if (S32(S8(scratch4)) >= 0) goto done182;
    if (stream == scratch12) goto done182;
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done193;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + scratch6), 0u));
done193:;
    value3 = ((scratch4 & 127u) << 14) | value3;
    if (S32(S8(scratch4)) >= 0) goto done182;
    if (context == scratch12) goto done182;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = context;
        goto done195;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + scratch6), 0u));
done195:;
    value3 = ((stream & 127u) << 21) | value3;
    if (S32(S8(stream)) >= 0) goto done182;
    if (scratch4 == scratch12) goto done182;
    context = scratch4 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((scratch4 + scratch6), 0u)) << 28;
        goto done197;
    }
    word0 = 0u;
done197:;
    value3 = word0 | value3;
done182:;
    store<U32>(frame, 0, value3);
    owners1538(value5, value7);
    if (!load<U32>(value5, 12)) {
        value7 = load<U32>(value5, 8);
        goto done198;
    }
    store<U32>(value5, 12, 0u);
    value7 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, value7);
done198:;
    stream = 0u;
    scratch4 = value7 + 1u;
    word0 = scratch4;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (word0 > word1) {
        value3 = scratch4;
        scratch4 = value7;
        word0 = 0u;
        goto done200;
    }
    store<U32>(value5, 8, scratch4);
    value3 = value7 + 2u;
    word0 = load<U32>(value5, 0) + value7;
    word0 = load<U8>(word0, 0);
done200:;
    scratch9 = word0;
    if (value3 > scratch6) {
        context = value3;
        value3 = scratch4;
        goto done202;
    }
    store<U32>(value5, 8, value3);
    context = value3 + 1u;
    word0 = load<U32>(value5, 0) + scratch4;
    stream = U32(load<U8>(word0, 0));
done202:;
    value7 = 0u;
    if (context <= scratch6) {
        store<U32>(value5, 8, context);
        word0 = load<U32>(value5, 0) + value3;
        value7 = U32(load<U8>(word0, 0));
    }
    store<U8>(frame, 16, scratch9);
    store<U8>(frame, 18, value7);
    store<U8>(frame, 17, stream);
    context = load<U32>(frame, 12);
    store<U32>(frame, 124, context);
    store<U8>(frame, 130, U32(load<U8>(frame, 18)));
    store<U32>(frame, 112, load<U32>(frame, 0));
    store<U64>(frame, 116, load<U64>(frame, 4));
    store<U16>(frame, 128, U32(load<U16>(frame, 16)));
    if (!skip) {
        skip = stackptr - 16u;
        stackptr = skip;
        stream = frame + 112u;
        word1 = load<U32>(stream, 0);
        wide2 = load<U32>(stream, 12);
        formatlabel((skip + 8u), word1, (wide2 | (U64(load<U32>(stream, 4)) << (32ull & 63))), 1u);
        buffers521(load<U64>(skip, 8), (stream + 16u));
        stackptr = (skip + 16u);
    }
    freeblock(context);
    goto done3;
done68:;
    scratch9 = value3 + scratch8;
    if (value3 >= scratch12) {
        value7 = scratch9;
        goto done34;
    }
    context = scratch8 + scratch12;
    value7 = scratch9;
    do {
        stream = value3 + 1u;
        store<U32>(value5, 8, stream);
        if (!U32(load<U8>((value3 + scratch8), 0u))) {
            value3 = stream;
            goto done34;
        }
        ++value7;
        value3 = stream;
        word0 = value3;
    } while (word0 != scratch12);
    value7 = context;
    scratch4 = value7;
    word0 = scratch4;
    goto done33;
done67:;
    if (skip) goto done3;
    store<U8>(5455692u, 0, 1u);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    word2 = load<U8>(6243808u, 0);
    browserhooks2358((word2 ? 6241368u : 0u));
    goto done3;
done66:;
    store<U8>(frame, 124, 0u);
    store<U8>(frame, 112, 0u);
    scratch6 = clientmem::pushframe(16);
    store<U64>(frame, 16, 0ull);
    store<U8>(frame, 12, 0u);
    store<U8>(frame, 0, 0u);
    store<U32>(frame, 24, 0u);
    browserhooks971(value5, frame);
    if (!load<U32>(value5, 12)) {
        value7 = load<U32>(value5, 8);
        goto done210;
    }
    store<U32>(value5, 12, 0u);
    value7 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, value7);
done210:;
    value10 = load<U32>(value5, 0);
    value3 = value10 + value7;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(value5, 4);
    word1 = scratch12;
    if (value7 >= word1) goto done212;
    scratch9 = value10 + scratch12;
    context = value7;
    stream = value3;
    do {
        scratch4 = context + 1u;
        store<U32>(value5, 8, scratch4);
        if (!U32(load<U8>((context + value10), 0u))) goto done212;
        ++stream;
        context = scratch4;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done212:;
    value5 = stream - value3;
    word0 = value5;
    if (word0 < 4294967280u) {
        if (value5 <= 10u) {
            store<U8>(scratch6, 11, value5);
            context = scratch6;
            goto done216;
        }
        scratch4 = (value5 + 16u) & 4294967280u;
        context = newblock(scratch4);
        store<U32>(scratch6, 8, (scratch4 | 2147483648u));
        store<U32>(scratch6, 0, context);
        store<U32>(scratch6, 4, value5);
    done216:;
        if (stream == value3) goto done218;
        scratch4 = (stream - (value7 + value10)) & 7u;
        if (scratch4) {
            value5 = 0u;
            do {
                store<U8>(context, 0, U32(load<U8>(value3, 0)));
                ++context;
                ++value3;
                ++value5;
                word0 = value5;
            } while (word0 != scratch4);
        }
        if ((((value7 ^ 4294967295u) + stream) - value10) < 7u) goto done218;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            store<U8>(context, 1, U32(load<U8>(value3, 1)));
            store<U8>(context, 2, U32(load<U8>(value3, 2)));
            store<U8>(context, 3, U32(load<U8>(value3, 3)));
            store<U8>(context, 4, U32(load<U8>(value3, 4)));
            store<U8>(context, 5, U32(load<U8>(value3, 5)));
            store<U8>(context, 6, U32(load<U8>(value3, 6)));
            store<U8>(context, 7, U32(load<U8>(value3, 7)));
            context = context + 8u;
            value3 = value3 + 8u;
            word0 = value3;
        } while (word0 != stream);
    done218:;
        store<U8>(context, 0, 0u);
        textview{frame, 16}.release();
        store<U64>(frame, 16, load<U64>(scratch6, 0));
        store<U32>(frame, 24, load<U32>(scratch6, 8));
        clientmem::popframe(scratch6, 16);
        goto done214;
    }
    goto done2;
done214:;
    if (load<U8>(frame, 12)) {
        store<U32>(frame, 120, load<U32>(frame, 8));
        store<U32>(frame, 8, 0u);
        store<U64>(frame, 112, load<U64>(frame, 0));
        store<U64>(frame, 0, 0ull);
        store<U8>(frame, 124, 1u);
    }
    store<U64>(frame, 128, load<U64>(frame, 16));
    store<U32>(frame, 136, load<U32>(frame, 24));
    if (!(!skip)) goto branch224;
    scratch15 = clientmem::pushframe(192);
    scratch8 = frame + 112u;
    word0 = scratch8;
    if (!load<U8>(word0, 12)) {
        recordwriters381(423662u, 0u);
        goto done225;
    }
    skip = load<U32>(scratch8, 20);
    scratch6 = load<U32>(scratch8, 0);
    stream = load<U32>(scratch8, 4);
    value5 = U32(load<U8>(scratch8, 11));
    value7 = load<U32>(scratch8, 16);
    value3 = U32(load<U8>(scratch8, 27));
    store<U32>(scratch15, 8, 4557240u);
    store<U32>(scratch15, 24, (scratch15 + 8u));
    store<U32>(scratch15, 188, 0u);
    store<U32>(scratch15, 180, 0u);
    store<U64>(scratch15, 172, 0ull);
    store<U32>(scratch15, 168, 4428592u);
    context = scratch15 + 168u;
    owners2508(context, 0u);
    store<U32>(scratch15, 80, 5u);
    word1 = newblock(24u);
    store<U32>(scratch15, 88, browserhooks495(word1, context));
    scratch4 = S32(S8(value3)) < 0;
    value10 = scratch4 ? skip : value3;
    value3 = S32(S8(value5)) < 0;
    scratch12 = value3 ? stream : value5;
    skip = load<U32>(scratch15, 180);
    if (skip) {
        context = load<U32>(scratch15, 172);
        scratch9 = load<U32>(scratch15, 168);
        stream = 0u;
        do {
            if (S32(U32(load<S8>((stream + scratch9), 0u))) < 0) goto done229;
            value5 = context + (stream << 5);
            word0 = owners420((value5 + 16u));
            textview{value5}.release();
        done229:;
            ++stream;
            word0 = stream;
        } while (word0 != skip);
        freeblock(scratch9);
    }
    store<U32>(scratch15, 160, 0u);
    store<U64>(scratch15, 152, 0ull);
    context = scratch15 + 80u;
    owners844(context, (scratch15 + 152u));
    word0 = owners420(context);
    store<U32>(scratch15, 144, 0u);
    store<U64>(scratch15, 136, 0ull);
    context = scratch15 + 136u;
    reservetext(context, (value10 + 60u));
    word0 = appendcstring(context, 387775u);
    word0 = appendcstring(word0, 423533u);
    word0 = appendcstring(word0, 421792u);
    word0 = appendcstring(word0, 423594u);
    value10 = appendtextbytes(word0, (scratch4 ? value7 : (scratch8 + 16u)), value10);
    scratch9 = load<U32>(value10, 0);
    scratch4 = load<U32>(value10, 4);
    value7 = U32(load<U8>(value10, 11));
    value5 = load<U32>(scratch15, 152);
    skip = U32(load<S8>(scratch15, 163));
    store<U32>(scratch15, 112, 0u);
    store<U64>(scratch15, 104, 0ull);
    context = scratch15 + 104u;
    reservetext(context, (scratch12 + 7u));
    word0 = appendcstring(context, 427436u);
    scratch12 = appendtextbytes(word0, (value3 ? scratch6 : scratch8), scratch12);
    stream = load<U32>(scratch12, 0);
    context = load<U32>(scratch12, 4);
    value3 = U32(load<U8>(scratch12, 11));
    scratch8 = allocblock(64u);
    store<U32>(scratch15, 128, scratch8);
    store<U64>(scratch15, 120, 17179869186ull);
    store<U32>(scratch8, 28, 16u);
    store<U32>(scratch8, 24, 382301u);
    store<U32>(scratch8, 20, 12u);
    store<U32>(scratch8, 16, 394965u);
    store<U32>(scratch8, 4, 13u);
    store<U32>(scratch8, 0, 382953u);
    word1 = context;
    context = S32(S8(value3)) < 0;
    store<U32>(scratch8, 12, (context ? word1 : value3));
    store<U32>(scratch8, 8, (context ? stream : scratch12));
    scratch6 = U32(S32(S8(value7)) < 0);
    skip = U32(S32(skip) < 0);
    context = load<U32>(scratch15, 24);
    word0 = context;
    if (!word0) {
        store<U32>(scratch15, 96, 0u);
        stream = newblock(32u);
        store<U32>(stream, 0, 4432208u);
        goto done232;
    }
    if ((scratch15 + 8u) == context) {
        context = scratch15 + 80u;
        store<U32>(scratch15, 96, context);
        word0 = scratch15 + 8u;
        word1 = context;
        word2 = load<U32>(scratch15, 8);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(scratch15, 96);
        goto done234;
    }
    word2 = load<U32>(context, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32)>(word2)(context);
    store<U32>(scratch15, 96, value3);
done234:;
    stream = newblock(32u);
    store<U32>(stream, 0, 4432208u);
    if (!value3) {
    done232:;
        store<U32>(stream, 24, 0u);
        goto done230;
    }
    if ((scratch15 + 80u) == value3) {
        context = stream + 8u;
        store<U32>(stream, 24, context);
        word0 = scratch15 + 80u;
        word1 = context;
        word2 = load<U32>(scratch15, 80);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done230;
    }
    store<U32>(stream, 24, value3);
    store<U32>(scratch15, 96, 0u);
done230:;
    value7 = scratch6 ? scratch4 : value7;
    scratch4 = scratch6 ? scratch9 : value10;
    skip = skip ? value5 : (scratch15 + 152u);
    store<U32>(scratch15, 184, stream);
    context = load<U32>(scratch15, 24);
    word0 = context;
    if (!word0) {
        store<U32>(scratch15, 48, 0u);
        stream = newblock(32u);
        store<U32>(stream, 0, 4432264u);
        goto done239;
    }
    if ((scratch15 + 8u) == context) {
        context = scratch15 + 32u;
        store<U32>(scratch15, 48, context);
        word0 = scratch15 + 8u;
        word1 = context;
        word2 = load<U32>(scratch15, 8);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(scratch15, 48);
        goto done241;
    }
    word2 = load<U32>(context, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32)>(word2)(context);
    store<U32>(scratch15, 48, value3);
done241:;
    stream = newblock(32u);
    store<U32>(stream, 0, 4432264u);
    if (!value3) {
    done239:;
        store<U32>(stream, 24, 0u);
        goto done237;
    }
    if ((scratch15 + 32u) == value3) {
        context = stream + 8u;
        store<U32>(stream, 24, context);
        word0 = scratch15 + 32u;
        word1 = context;
        word2 = load<U32>(scratch15, 32);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done237;
    }
    store<U32>(stream, 24, value3);
    store<U32>(scratch15, 48, 0u);
done237:;
    store<U32>(scratch15, 72, stream);
    context = scratch15 + 56u;
    strings1537((U64(scratch4) | (U64(value7) << (32ull & 63))), 414530u, skip, (scratch15 + 120u), (scratch15 + 168u), context);
    stream = load<U32>(scratch15, 72);
    word1 = stream;
    if (context == word1) {
        stream = scratch15 + 56u;
        word0 = load<U32>(scratch15, 56) + 16u;
        goto done245;
    }
    if (stream) {
        word0 = load<U32>(stream, 0) + 20u;
    done245:;
        context = word0;
        word0 = stream;
        word1 = load<U32>(context, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    stream = load<U32>(scratch15, 48);
    word0 = stream;
    if (word0 == (scratch15 + 32u)) {
        stream = scratch15 + 32u;
        word0 = load<U32>(scratch15, 32) + 16u;
        goto done248;
    }
    if (stream) {
        word0 = load<U32>(stream, 0) + 20u;
    done248:;
        context = word0;
        word0 = stream;
        word1 = load<U32>(context, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    stream = load<U32>(scratch15, 184);
    word0 = stream;
    if (word0 == (scratch15 + 168u)) {
        stream = scratch15 + 168u;
        word0 = load<U32>(scratch15, 168) + 16u;
        goto done251;
    }
    if (stream) {
        word0 = load<U32>(stream, 0) + 20u;
    done251:;
        context = word0;
        word0 = stream;
        word1 = load<U32>(context, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    stream = load<U32>(scratch15, 96);
    word0 = stream;
    if (word0 == (scratch15 + 80u)) {
        stream = scratch15 + 80u;
        word0 = load<U32>(scratch15, 80) + 16u;
        goto done254;
    }
    if (stream) {
        word0 = load<U32>(stream, 0) + 20u;
    done254:;
        context = word0;
        word0 = stream;
        word1 = load<U32>(context, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(scratch8);
    textview{scratch12}.release();
    textview{value10}.release();
    textview{scratch15, 152}.release();
    stream = load<U32>(scratch15, 24);
    word0 = stream;
    if (word0 == (scratch15 + 8u)) {
        stream = scratch15 + 8u;
        word0 = load<U32>(scratch15, 8) + 16u;
        goto done259;
    }
    if (!stream) goto done225;
    word0 = load<U32>(stream, 0) + 20u;
done259:;
    context = word0;
    word0 = stream;
    word1 = load<U32>(context, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done225:;
    clientmem::popframe(scratch15, 192);
branch224:;
    textview{frame, 128}.release();
    if (!load<U8>(frame, 124)) goto done3;
    if (S32(load<S8>(frame, 123)) >= 0) goto done3;
    freeblock(load<U32>(frame, 112));
    goto done3;
done65:;
    scratch4 = clientmem::pushframe(16);
    store<U64>(frame, 0, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    scratch6 = value5;
    word0 = scratch6;
    if (!load<U32>(word0, 12)) {
        value5 = load<U32>(scratch6, 8);
        goto done262;
    }
    store<U32>(scratch6, 12, 0u);
    value5 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value5);
done262:;
    value10 = load<U32>(scratch6, 0);
    value3 = value10 + value5;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value5 >= word1) goto done264;
    scratch9 = value10 + scratch12;
    context = value5;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((context + value10), 0u))) goto done264;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done264:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch4, 11, scratch9);
        context = scratch4;
        goto done266;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch4, 8, (value7 | 2147483648u));
    store<U32>(scratch4, 0, context);
    store<U32>(scratch4, 4, scratch9);
done266:;
    if (stream == value3) goto done268;
    value7 = (stream - (value5 + value10)) & 7u;
    if (value7) {
        scratch9 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++scratch9;
            word0 = scratch9;
        } while (word0 != value7);
    }
    if ((((value5 ^ 4294967295u) + stream) - value10) < 7u) goto done268;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done268:;
    store<U8>(context, 0, 0u);
    textview{frame}.release();
    store<U64>(frame, 0, load<U64>(scratch4, 0));
    store<U32>(frame, 8, load<U32>(scratch4, 8));
    if (!load<U32>(scratch6, 12)) {
        value5 = load<U32>(scratch6, 8);
        goto done273;
    }
    store<U32>(scratch6, 12, 0u);
    value5 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value5);
done273:;
    value10 = load<U32>(scratch6, 0);
    value3 = value10 + value5;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value5 >= word1) goto done275;
    scratch9 = value10 + scratch12;
    context = value5;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((context + value10), 0u))) goto done275;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done275:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch4, 11, scratch9);
        context = scratch4;
        goto done277;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch4, 8, (value7 | 2147483648u));
    store<U32>(scratch4, 0, context);
    store<U32>(scratch4, 4, scratch9);
done277:;
    if (stream == value3) goto done279;
    scratch9 = (stream - (value5 + value10)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((value5 ^ 4294967295u) + stream) - value10) < 7u) goto done279;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done279:;
    store<U8>(context, 0, 0u);
    textview{frame, 12}.release();
    store<U64>(frame, 12, load<U64>(scratch4, 0));
    store<U32>(frame, 20, load<U32>(scratch4, 8));
    clientmem::popframe(scratch4, 16);
    store<U32>(frame, 120, load<U32>(frame, 8));
    store<U32>(frame, 132, load<U32>(frame, 20));
    store<U64>(frame, 112, load<U64>(frame, 0));
    store<U64>(frame, 124, load<U64>(frame, 12));
    if (!skip) {
        scratch4 = frame + 112u;
        word0 = load<U32>(scratch4, 16);
        context = load<U8>(scratch4, 23);
        word1 = context;
        context = S32(S8(context)) < 0;
        value3 = context ? word0 : word1;
        if (value3) {
            word0 = load<U32>(scratch4, 12);
            skip = context ? word0 : (scratch4 + 12u);
            if (!load<U8>(5455694u, 0)) {
                word1 = load<U32>(scratch4, 0);
                stream = load<U8>(scratch4, 11);
                context = S32(S8(stream)) < 0;
                word2 = load<U32>(scratch4, 4);
                assigntextbytes(5455656u, (context ? word1 : scratch4), (context ? word2 : stream));
            }
            assigntextbytes(5455668u, skip, value3);
            if (S32(load<S8>(5455691u, 0)) < 0) {
                store<U32>(5455684u, 0, 0u);
                word0 = load<U32>(5455680u, 0);
                goto done287;
            }
            store<U8>(5455691u, 0, 0u);
            word0 = 5455680u;
        done287:;
            store<U8>(word0, 0, 0u);
            store<U8>(5442248u, 0, 1u);
            recordwriters839();
        }
    }
    textview{frame, 124}.release();
    if (S32(load<S8>(frame, 123)) >= 0) goto done3;
    freeblock(load<U32>(frame, 112));
    goto done3;
done64:;
    scratch4 = clientmem::pushframe(16);
    store<U64>(frame, 0, 0ull);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    scratch6 = value5;
    word0 = scratch6;
    if (!load<U32>(word0, 12)) {
        value5 = load<U32>(scratch6, 8);
        goto done290;
    }
    store<U32>(scratch6, 12, 0u);
    value5 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value5);
done290:;
    value10 = load<U32>(scratch6, 0);
    value3 = value10 + value5;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value5 >= word1) goto done292;
    scratch9 = value10 + scratch12;
    context = value5;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((context + value10), 0u))) goto done292;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done292:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch4, 11, scratch9);
        context = scratch4;
        goto done294;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch4, 8, (value7 | 2147483648u));
    store<U32>(scratch4, 0, context);
    store<U32>(scratch4, 4, scratch9);
done294:;
    if (stream == value3) goto done296;
    value7 = (stream - (value5 + value10)) & 7u;
    if (value7) {
        scratch9 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++scratch9;
            word0 = scratch9;
        } while (word0 != value7);
    }
    if ((((value5 ^ 4294967295u) + stream) - value10) < 7u) goto done296;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done296:;
    store<U8>(context, 0, 0u);
    textview{frame}.release();
    store<U64>(frame, 0, load<U64>(scratch4, 0));
    store<U32>(frame, 8, load<U32>(scratch4, 8));
    if (!load<U32>(scratch6, 12)) {
        value5 = load<U32>(scratch6, 8);
        goto done301;
    }
    store<U32>(scratch6, 12, 0u);
    value5 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value5);
done301:;
    value10 = load<U32>(scratch6, 0);
    value3 = value10 + value5;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value5 >= word1) goto done303;
    scratch9 = value10 + scratch12;
    context = value5;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((context + value10), 0u))) goto done303;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done303:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch4, 11, scratch9);
        context = scratch4;
        goto done305;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch4, 8, (value7 | 2147483648u));
    store<U32>(scratch4, 0, context);
    store<U32>(scratch4, 4, scratch9);
done305:;
    if (stream == value3) goto done307;
    value7 = (stream - (value5 + value10)) & 7u;
    if (value7) {
        scratch9 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++scratch9;
            word0 = scratch9;
        } while (word0 != value7);
    }
    if ((((value5 ^ 4294967295u) + stream) - value10) < 7u) goto done307;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done307:;
    store<U8>(context, 0, 0u);
    textview{frame, 12}.release();
    store<U64>(frame, 12, load<U64>(scratch4, 0));
    store<U32>(frame, 20, load<U32>(scratch4, 8));
    if (!load<U32>(scratch6, 12)) {
        value5 = load<U32>(scratch6, 8);
        goto done312;
    }
    store<U32>(scratch6, 12, 0u);
    value5 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value5);
done312:;
    value10 = load<U32>(scratch6, 0);
    value3 = value10 + value5;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value5 >= word1) goto done314;
    scratch9 = value10 + scratch12;
    context = value5;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((context + value10), 0u))) goto done314;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done314:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch4, 11, scratch9);
        context = scratch4;
        goto done316;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch4, 8, (value7 | 2147483648u));
    store<U32>(scratch4, 0, context);
    store<U32>(scratch4, 4, scratch9);
done316:;
    if (stream == value3) goto done318;
    scratch9 = (stream - (value5 + value10)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((value5 ^ 4294967295u) + stream) - value10) < 7u) goto done318;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done318:;
    store<U8>(context, 0, 0u);
    textview{frame, 24}.release();
    store<U64>(frame, 24, load<U64>(scratch4, 0));
    store<U32>(frame, 32, load<U32>(scratch4, 8));
    clientmem::popframe(scratch4, 16);
    store<U32>(frame, 120, load<U32>(frame, 8));
    store<U32>(frame, 132, load<U32>(frame, 20));
    store<U32>(frame, 144, load<U32>(frame, 32));
    store<U64>(frame, 112, load<U64>(frame, 0));
    store<U64>(frame, 124, load<U64>(frame, 12));
    store<U64>(frame, 136, load<U64>(frame, 24));
    if (!skip) {
        value5 = frame + 112u;
        word0 = load<U32>(value5, 28);
        context = load<U8>(value5, 35);
        word1 = context;
        context = S32(S8(context)) < 0;
        value7 = context ? word0 : word1;
        if (value7) {
            word0 = load<U32>(value5, 24);
            scratch4 = context ? word0 : (value5 + 24u);
            word0 = load<U32>(value5, 16);
            context = load<U8>(value5, 23);
            word1 = context;
            context = S32(S8(context)) < 0;
            value3 = context ? word0 : word1;
            word0 = load<U32>(value5, 12);
            skip = context ? word0 : (value5 + 12u);
            if (!load<U8>(5455694u, 0)) {
                word1 = load<U32>(value5, 0);
                stream = load<U8>(value5, 11);
                context = S32(S8(stream)) < 0;
                word2 = load<U32>(value5, 4);
                assigntextbytes(5455656u, (context ? word1 : value5), (context ? word2 : stream));
            }
            assigntextbytes(5455668u, skip, value3);
            assigntextbytes(5455680u, scratch4, value7);
            store<U8>(5442248u, 0, 1u);
            recordwriters839();
        }
    }
    textview{frame, 136}.release();
    textview{frame, 124}.release();
    if (S32(load<S8>(frame, 123)) >= 0) goto done3;
    freeblock(load<U32>(frame, 112));
    goto done3;
done63:;
    value7 = value3 + 4u;
    word1 = value7;
    if (scratch12 < word1) {
        stream = value7;
        value7 = value3;
        real0 = 0.0f;
        goto done328;
    }
    value31 = load<F32>((value3 + scratch8), 0u);
    store<U32>(value5, 8, value7);
    stream = value3 + 8u;
    magnitude2 = __builtin_fabsf(value31);
    word3 = magnitude2 >= __builtin_inff();
    word2 = magnitude2 < 1.1754944e-38f;
    real0 = word2 ? 0.0f : (U32(value31 == value31) ? (word3 ? 0.0f : value31) : 0.0f);
done328:;
    value31 = real0;
    if (stream > scratch12) {
        value3 = stream;
        stream = value7;
        goto done330;
    }
    value30 = load<F32>((value7 + scratch8), 0u);
    store<U32>(value5, 8, stream);
    magnitude3 = __builtin_fabsf(value30);
    word3 = magnitude3 >= __builtin_inff();
    word2 = magnitude3 < 1.1754944e-38f;
    value30 = word2 ? 0.0f : (U32(value30 == value30) ? (word3 ? 0.0f : value30) : 0.0f);
    value3 = stream + 4u;
done330:;
    word0 = frame;
    if (value3 <= scratch12) {
        value32 = load<F32>((stream + scratch8), 0u);
        store<U32>(value5, 8, value3);
        magnitude4 = __builtin_fabsf(value32);
        word4 = magnitude4 >= __builtin_inff();
        word3 = magnitude4 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value32 == value32) ? (word4 ? 0.0f : value32) : 0.0f);
        goto done332;
    }
    real1 = 0.0f;
done332:;
    store<F32>(word0, 8, real1);
    store<F32>(frame, 4, value30);
    store<F32>(frame, 0, value31);
    if (skip) goto done3;
    stream = load<U32>(context, 1388) + 24936u;
    scratch6 = clientmem::pushframe(880);
    value39 = clockms();
    store<U32>(scratch6, 840, 4294967295u);
    store<U16>(scratch6, 828, 0u);
    store<U8>(scratch6, 846, 0u);
    store<U16>(scratch6, 844, 0u);
    store<U64>(scratch6, 820, 137438953472ull);
    store<U32>(scratch6, 816, (scratch6 + 752u));
    store<U64>(scratch6, 744, 274877906944ull);
    value7 = scratch6 + 740u;
    store<U32>(value7, 0, (scratch6 + 708u));
    store<U64>(scratch6, 700, 274877906944ull);
    scratch4 = scratch6 + 696u;
    scratch9 = scratch6 + 440u;
    store<U32>(scratch4, 0, scratch9);
    store<U8>(scratch6, 864, 0u);
    store<U8>(scratch6, 860, 0u);
    store<U8>(scratch6, 856, 0u);
    store<U8>(scratch6, 848, 0u);
    store<U64>(scratch6, 832, 4ull);
    store<F64>(scratch6, 432, value39);
    value33 = load<F32>(frame, 8);
    value39 = (F64(value33) * 6.283185307179586) / 70.0;
    decimal0 = value39;
    if (__builtin_fabs(decimal0) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value39);
        goto done336;
    }
    word0 = 2147483648u;
done336:;
    value3 = word0;
    context = word0 + 1u;
    word0 = context;
    if (!word0) goto done335;
    value35 = load<F32>(frame, 4);
    value34 = load<F32>(frame, 0);
    value30 = owners425(0.0f, 1.0f);
    value32 = F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586));
    value29 = sinef(value32);
    value39 = F64(context);
    value31 = F32((0.0 / value39));
    value30 = value30 * 30.0f;
    store<F32>(scratch6, 4, ((value35 + (sinef(value31) * value33)) + (value29 * value30)));
    value29 = cosinef(value32);
    store<F32>(scratch6, 0, ((value34 + (cosinef(value31) * value33)) + (value30 * value29)));
    context = load<U32>(scratch6, 744);
    word0 = context;
    if (!word0) goto done339;
    word0 = (context + load<U32>(scratch6, 740)) - 1u;
    if (load<U8>(word0, 0)) goto done339;
    context = load<U32>(scratch6, 700);
    word0 = context;
    if (!word0) goto done334;
    word0 = (load<U32>(scratch6, 696) + (context << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch6, 0));
    goto done338;
done339:;
    store<U32>(scratch6, 840, load<U32>(scratch6, 700));
    browserhooks395(scratch4, scratch6);
    store<U8>(scratch6, 879, 0u);
    browserhooks380(value7, (scratch6 + 879u));
    if (((U32(load<U8>(scratch6, 844)) - 1u) & 255u) <= 1u) {
        store<U8>(scratch6, 844, 0u);
    }
    store<U32>(scratch6, 832, 4u);
done338:;
    if (load<U8>(scratch6, 856)) {
        skip = load<U32>(scratch6, 848);
        word0 = skip;
        if (!word0) goto done342;
        context = load<U32>(skip, 0);
        store<U32>(skip, 0, (context - 1u));
        if (context != 1u) goto done342;
        indirect371((skip + 4u));
        freeblock(skip);
    done342:;
        store<U8>(scratch6, 856, 0u);
    }
    if (load<U8>(scratch6, 864)) {
        context = load<U32>(scratch6, 860);
        word0 = context;
        if (word0 != 4294967295u) {
            releasepathid(context);
            store<U32>(scratch6, 860, 4294967295u);
        }
        store<U8>(scratch6, 864, 0u);
    }
    if (!value3) goto done335;
    skip = 1u;
    do {
        value33 = load<F32>(frame, 8);
        value30 = owners425(0.0f, 1.0f);
        value32 = F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586));
        value29 = sinef(value32);
        value31 = F32(((F64(skip) * 6.283185307179586) / value39));
        value30 = value30 * 30.0f;
        store<F32>(scratch6, 4, ((value35 + (value33 * sinef(value31))) + (value29 * value30)));
        value29 = cosinef(value32);
        store<F32>(scratch6, 0, ((value34 + (value33 * cosinef(value31))) + (value30 * value29)));
        recordwriters387(scratch9);
        browserhooks395(scratch4, scratch6);
        store<U8>(scratch6, 879, 1u);
        browserhooks380(value7, (scratch6 + 879u));
        store<U32>(scratch6, 836, (load<U32>(scratch6, 836) | 1u));
        if (load<U8>(scratch6, 856)) {
            value5 = load<U32>(scratch6, 848);
            word0 = value5;
            if (!word0) goto done347;
            context = load<U32>(value5, 0);
            store<U32>(value5, 0, (context - 1u));
            if (context != 1u) goto done347;
            indirect371((value5 + 4u));
            freeblock(value5);
        done347:;
            store<U8>(scratch6, 856, 0u);
        }
        if (load<U8>(scratch6, 864)) {
            context = load<U32>(scratch6, 860);
            word0 = context;
            if (word0 != 4294967295u) {
                releasepathid(context);
                store<U32>(scratch6, 860, 4294967295u);
            }
            store<U8>(scratch6, 864, 0u);
        }
        context = U32(skip == value3);
        ++skip;
    } while (!context);
done335:;
    context = load<U32>(scratch6, 744);
    word0 = context;
    if (!word0) goto done350;
    word0 = (context + load<U32>(scratch6, 740)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done350;
    recordwriters387(scratch9);
    store<U8>(scratch6, 0, 5u);
    browserhooks380(value7, scratch6);
done350:;
    if (load<U8>(scratch6, 856)) {
        skip = load<U32>(scratch6, 848);
        word0 = skip;
        if (!word0) goto done352;
        context = load<U32>(skip, 0);
        store<U32>(skip, 0, (context - 1u));
        if (context != 1u) goto done352;
        indirect371((skip + 4u));
        freeblock(skip);
    done352:;
        store<U8>(scratch6, 856, 0u);
    }
    if (load<U8>(scratch6, 864)) {
        context = load<U32>(scratch6, 860);
        word0 = context;
        if (word0 != 4294967295u) {
            releasepathid(context);
            store<U32>(scratch6, 860, 4294967295u);
        }
        store<U8>(scratch6, 864, 0u);
    }
    browserhooks403(scratch6, scratch9, 2.5f, 1u, 0u, 30.0f);
    word0 = owners516(scratch9, scratch6);
    if (!load<U8>(scratch6, 424)) goto done355;
    context = load<U32>(scratch6, 420);
    word0 = context;
    if (word0 == 4294967295u) goto done355;
    releasepathid(context);
    store<U32>(scratch6, 420, 4294967295u);
done355:;
    if (!load<U8>(scratch6, 416)) goto done356;
    skip = load<U32>(scratch6, 408);
    word0 = skip;
    if (!word0) goto done356;
    context = load<U32>(skip, 0);
    store<U32>(skip, 0, (context - 1u));
    if (context != 1u) goto done356;
    indirect371((skip + 4u));
    freeblock(skip);
done356:;
    if (!(U32(load<U8>(scratch6, 384)) & 1u)) goto done357;
    context = load<U32>(scratch6, 376);
    word0 = context;
    if (!word0) goto done357;
    freeblock(context);
done357:;
    if (!(U32(load<U8>(scratch6, 308)) & 1u)) goto done358;
    context = load<U32>(scratch6, 300);
    word0 = context;
    if (!word0) goto done358;
    freeblock(context);
done358:;
    if (!(U32(load<U8>(scratch6, 264)) & 1u)) goto done359;
    context = load<U32>(scratch6, 256);
    word0 = context;
    if (!word0) goto done359;
    freeblock(context);
done359:;
    owners2357((stream + 164u), (scratch6 + 432u));
    if (!load<U8>(scratch6, 864)) goto done360;
    context = load<U32>(scratch6, 860);
    word0 = context;
    if (word0 == 4294967295u) goto done360;
    releasepathid(context);
    store<U32>(scratch6, 860, 4294967295u);
done360:;
    if (!load<U8>(scratch6, 856)) goto done361;
    stream = load<U32>(scratch6, 848);
    word0 = stream;
    if (!word0) goto done361;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done361;
    indirect371((stream + 4u));
    freeblock(stream);
done361:;
    if (!(U32(load<U8>(scratch6, 824)) & 1u)) goto done362;
    context = load<U32>(scratch6, 816);
    word0 = context;
    if (!word0) goto done362;
    freeblock(context);
done362:;
    if (!(U32(load<U8>(scratch6, 748)) & 1u)) goto done363;
    context = load<U32>(scratch6, 740);
    word0 = context;
    if (!word0) goto done363;
    freeblock(context);
done363:;
    if (!(U32(load<U8>(scratch6, 704)) & 1u)) goto done364;
    context = load<U32>(scratch6, 696);
    word0 = context;
    if (!word0) goto done364;
    freeblock(context);
done364:;
    clientmem::popframe(scratch6, 880);
    goto done333;
done334:;
    __builtin_trap();
done333:;
    goto done3;
done62:;
    word0 = frame;
    if (scratch12 >= (value3 + 1u)) {
        context = U32(load<U8>((value3 + scratch8), 0u));
        store<U32>(value5, 12, 1u);
        word1 = context & 1u;
        goto done365;
    }
    word1 = 0u;
done365:;
    store<U8>(word0, 0, word1);
    if (skip) goto done3;
    if (!load<U8>(4643688u, 0)) {
        owners551(4643600u);
        store<U32>(4643600u, 0, 4423684u);
        store<U8>(4643680u, 0, 0u);
        store<U8>(4643664u, 0, 0u);
        store<U32>(4643656u, 0, 0u);
        store<U8>(4643648u, 0, 0u);
        store<U8>(4643640u, 0, 0u);
        store<U16>(4643632u, 0, 0u);
        store<U32>(4643628u, 0, 0u);
        store<U16>(4643624u, 0, 0u);
        store<U8>(4643688u, 0, 1u);
    }
    if (!load<U8>(4643680u, 0)) goto done367;
    store<U32>(4643628u, 0, 0u);
    store<U8>(4643680u, 0, 0u);
    context = U32(load<U8>(4643633u, 0));
    if (!load<U8>(frame, 0)) {
        if (!context) goto done367;
        store<U8>(4643633u, 0, 0u);
        goto done367;
    }
    store<U8>(4643632u, 0, 1u);
    if (!context) {
        store<U8>(4643633u, 0, 1u);
    }
    store<U32>(4643656u, 0, 1065353216u);
    store<F64>(4643640u, 0, clockms());
    if (load<U8>(4643648u, 0)) goto done367;
    store<U8>(4643648u, 0, 1u);
done367:;
    goto done3;
done61:;
    word0 = frame;
    if (scratch12 >= (value3 + 1u)) {
        context = U32(load<U8>((value3 + scratch8), 0u));
        store<U32>(value5, 12, 1u);
        word1 = context & 1u;
        goto done370;
    }
    word1 = 0u;
done370:;
    store<U8>(word0, 0, word1);
    if (skip) goto done3;
    if (!load<U8>(5221880u, 0)) {
        owners551(5221800u);
        store<U32>(5221800u, 0, 4423860u);
        store<U8>(5221872u, 0, 0u);
        store<U8>(5221856u, 0, 0u);
        store<U32>(5221848u, 0, 0u);
        store<U8>(5221840u, 0, 0u);
        store<U8>(5221832u, 0, 0u);
        store<U32>(5221824u, 0, 0u);
        store<U8>(5221880u, 0, 1u);
    }
    if (!load<U8>(5221872u, 0)) goto done372;
    store<U8>(5221872u, 0, 0u);
    context = U32(load<U8>(5221827u, 0));
    if (!load<U8>(frame, 0)) {
        if (!context) goto done372;
        store<U8>(5221827u, 0, 0u);
        goto done372;
    }
    store<U8>(5221826u, 0, 1u);
    if (!context) {
        store<U8>(5221827u, 0, 1u);
    }
    store<U32>(5221848u, 0, 1065353216u);
    store<F64>(5221832u, 0, clockms());
    if (load<U8>(5221840u, 0)) goto done372;
    store<U8>(5221840u, 0, 1u);
done372:;
    goto done3;
done60:;
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 0, 0ull);
    store<U64>(frame, 40, 0ull);
    scratch17 = stackptr + 4294967232u;
    stackptr = scratch17;
    store<U32>(scratch17, 40, 0u);
    store<U32>(scratch17, 43, 0u);
    store<U32>(scratch17, 32, 0u);
    store<U32>(scratch17, 35, 0u);
    store<U32>(scratch17, 24, 0u);
    store<U32>(scratch17, 27, 0u);
    store<U32>(scratch17, 16, 0u);
    store<U32>(scratch17, 19, 0u);
    store<U32>(scratch17, 8, 0u);
    store<U32>(scratch17, 11, 0u);
    if (!load<U32>(value5, 12)) {
        scratch4 = load<U32>(value5, 8);
        goto done375;
    }
    store<U32>(value5, 12, 0u);
    scratch4 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, scratch4);
done375:;
    scratch12 = load<U32>(value5, 0);
    value3 = scratch12 + scratch4;
    stream = value3;
    word0 = stream;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (scratch4 >= word1) goto done377;
    scratch9 = scratch6 + scratch12;
    context = scratch4;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(value5, 8, value7);
        if (!U32(load<U8>((context + scratch12), 0u))) goto done377;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch6);
    stream = scratch9;
done377:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch17, 59, scratch9);
        context = scratch17 + 48u;
        goto done379;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch17, 56, (value7 | 2147483648u));
    store<U32>(scratch17, 48, context);
    store<U32>(scratch17, 52, scratch9);
done379:;
    if (stream == value3) goto done381;
    scratch9 = (stream - (scratch4 + scratch12)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((scratch4 ^ 4294967295u) + stream) - scratch12) < 7u) goto done381;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done381:;
    store<U8>(context, 0, 0u);
    context = load<U32>(value5, 12);
    store<U32>(scratch17, 40, load<U32>(scratch17, 52));
    store<U32>(scratch17, 43, load<U32>(scratch17, 55));
    if (!context) {
        scratch4 = load<U32>(value5, 8);
        goto done385;
    }
    store<U32>(value5, 12, 0u);
    scratch4 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, scratch4);
done385:;
    scratch12 = load<U32>(value5, 0);
    value3 = scratch12 + scratch4;
    stream = value3;
    word0 = stream;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (scratch4 >= word1) goto done387;
    scratch9 = scratch6 + scratch12;
    context = scratch4;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(value5, 8, value7);
        if (!U32(load<U8>((context + scratch12), 0u))) goto done387;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch6);
    stream = scratch9;
done387:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    scratch16 = load<U32>(scratch17, 48);
    scratch14 = U32(load<U8>(scratch17, 59));
    if (scratch9 <= 10u) {
        store<U8>(scratch17, 59, scratch9);
        context = scratch17 + 48u;
        goto done389;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch17, 56, (value7 | 2147483648u));
    store<U32>(scratch17, 48, context);
    store<U32>(scratch17, 52, scratch9);
done389:;
    if (stream == value3) goto done391;
    scratch9 = (stream - (scratch4 + scratch12)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((scratch4 ^ 4294967295u) + stream) - scratch12) < 7u) goto done391;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done391:;
    store<U8>(context, 0, 0u);
    context = load<U32>(value5, 12);
    store<U32>(scratch17, 32, load<U32>(scratch17, 52));
    store<U32>(scratch17, 35, load<U32>(scratch17, 55));
    if (!context) {
        scratch4 = load<U32>(value5, 8);
        goto done395;
    }
    store<U32>(value5, 12, 0u);
    scratch4 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, scratch4);
done395:;
    scratch12 = load<U32>(value5, 0);
    value3 = scratch12 + scratch4;
    stream = value3;
    word0 = stream;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (scratch4 >= word1) goto done397;
    scratch9 = scratch6 + scratch12;
    context = scratch4;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(value5, 8, value7);
        if (!U32(load<U8>((context + scratch12), 0u))) goto done397;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch6);
    stream = scratch9;
done397:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    scratch15 = load<U32>(scratch17, 48);
    scratch8 = U32(load<U8>(scratch17, 59));
    if (scratch9 <= 10u) {
        store<U8>(scratch17, 59, scratch9);
        context = scratch17 + 48u;
        goto done399;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch17, 56, (value7 | 2147483648u));
    store<U32>(scratch17, 48, context);
    store<U32>(scratch17, 52, scratch9);
done399:;
    if (stream == value3) goto done401;
    scratch9 = (stream - (scratch4 + scratch12)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((scratch4 ^ 4294967295u) + stream) - scratch12) < 7u) goto done401;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done401:;
    store<U8>(context, 0, 0u);
    context = load<U32>(value5, 12);
    store<U32>(scratch17, 24, load<U32>(scratch17, 52));
    store<U32>(scratch17, 27, load<U32>(scratch17, 55));
    if (!context) {
        value3 = load<U32>(value5, 8);
        goto done405;
    }
    store<U32>(value5, 12, 0u);
    value3 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, value3);
done405:;
    value18 = load<U32>(value5, 0);
    scratch4 = value3 + 8u;
    word0 = scratch4;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (word0 > word1) {
        scratch4 = value3;
        goto done407;
    }
    value40 = load<F64>((value3 + value18), 0u);
    store<U32>(value5, 8, scratch4);
    value39 = __builtin_fabs(value40);
    word3 = value39 >= __builtin_inf();
    word2 = value39 < 2.2250738585072014e-308;
    value40 = word2 ? 0.0 : (U32(value40 == value40) ? (word3 ? 0.0 : value40) : 0.0);
done407:;
    value3 = scratch4 + value18;
    stream = value3;
    word0 = stream;
    if (scratch4 >= scratch6) goto done409;
    scratch9 = scratch6 + value18;
    context = scratch4;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(value5, 8, value7);
        if (!U32(load<U8>((context + value18), 0u))) goto done409;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch6);
    stream = scratch9;
done409:;
    scratch9 = stream - value3;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    value10 = load<U32>(scratch17, 48);
    scratch12 = U32(load<U8>(scratch17, 59));
    if (scratch9 <= 10u) {
        store<U8>(scratch17, 59, scratch9);
        context = scratch17 + 48u;
        goto done411;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch17, 56, (value7 | 2147483648u));
    store<U32>(scratch17, 48, context);
    store<U32>(scratch17, 52, scratch9);
done411:;
    if (stream == value3) goto done413;
    scratch9 = (stream - (scratch4 + value18)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((scratch4 ^ 4294967295u) + stream) - value18) < 7u) goto done413;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done413:;
    store<U8>(context, 0, 0u);
    context = load<U32>(value5, 12);
    store<U32>(scratch17, 16, load<U32>(scratch17, 52));
    store<U32>(scratch17, 19, load<U32>(scratch17, 55));
    if (!context) {
        scratch4 = load<U32>(value5, 8);
        goto done417;
    }
    store<U32>(value5, 12, 0u);
    scratch4 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, scratch4);
done417:;
    value18 = load<U32>(value5, 0);
    value3 = value18 + scratch4;
    stream = value3;
    word0 = stream;
    scratch6 = load<U32>(value5, 4);
    word1 = scratch6;
    if (scratch4 >= word1) goto done419;
    scratch9 = scratch6 + value18;
    context = scratch4;
    stream = value3;
    do {
        value7 = context + 1u;
        store<U32>(value5, 8, value7);
        if (!U32(load<U8>((context + value18), 0u))) goto done419;
        ++stream;
        context = value7;
        word0 = context;
    } while (word0 != scratch6);
    stream = scratch9;
done419:;
    value5 = stream - value3;
    word0 = value5;
    if (word0 >= 4294967280u) goto done2;
    scratch6 = load<U32>(scratch17, 48);
    scratch9 = U32(load<U8>(scratch17, 59));
    if (value5 <= 10u) {
        store<U8>(scratch17, 59, value5);
        context = scratch17 + 48u;
        goto done421;
    }
    value7 = (value5 + 16u) & 4294967280u;
    context = newblock(value7);
    store<U32>(scratch17, 56, (value7 | 2147483648u));
    store<U32>(scratch17, 48, context);
    store<U32>(scratch17, 52, value5);
done421:;
    if (stream == value3) goto done423;
    value7 = (stream - (scratch4 + value18)) & 7u;
    if (value7) {
        value5 = 0u;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            ++context;
            ++value3;
            ++value5;
            word0 = value5;
        } while (word0 != value7);
    }
    if ((((scratch4 ^ 4294967295u) + stream) - value18) < 7u) goto done423;
    do {
        store<U8>(context, 0, U32(load<U8>(value3, 0)));
        store<U8>(context, 1, U32(load<U8>(value3, 1)));
        store<U8>(context, 2, U32(load<U8>(value3, 2)));
        store<U8>(context, 3, U32(load<U8>(value3, 3)));
        store<U8>(context, 4, U32(load<U8>(value3, 4)));
        store<U8>(context, 5, U32(load<U8>(value3, 5)));
        store<U8>(context, 6, U32(load<U8>(value3, 6)));
        store<U8>(context, 7, U32(load<U8>(value3, 7)));
        context = context + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != stream);
done423:;
    store<U8>(context, 0, 0u);
    value3 = U32(load<S8>(frame, 11));
    store<U32>(scratch17, 8, load<U32>(scratch17, 52));
    store<U32>(scratch17, 11, load<U32>(scratch17, 55));
    stream = load<U32>(scratch17, 48);
    context = U32(load<U8>(scratch17, 59));
    if (S32(value3) < 0) {
        freeblock(load<U32>(frame, 0));
    }
    store<U32>(frame, 0, scratch16);
    store<U32>(frame, 4, load<U32>(scratch17, 40));
    store<U32>(frame, 7, load<U32>(scratch17, 43));
    store<U8>(frame, 11, scratch14);
    textview{frame, 12}.release();
    store<U32>(frame, 12, scratch15);
    store<U32>(frame, 16, load<U32>(scratch17, 32));
    store<U32>(frame, 19, load<U32>(scratch17, 35));
    store<U8>(frame, 23, scratch8);
    textview{frame, 24}.release();
    store<U32>(frame, 24, value10);
    store<U32>(frame, 28, load<U32>(scratch17, 24));
    store<U32>(frame, 31, load<U32>(scratch17, 27));
    store<F64>(frame, 40, value40);
    store<U8>(frame, 35, scratch12);
    textview{frame, 48}.release();
    store<U32>(frame, 48, scratch6);
    store<U32>(frame, 52, load<U32>(scratch17, 16));
    store<U32>(frame, 55, load<U32>(scratch17, 19));
    store<U8>(frame, 59, scratch9);
    textview{frame, 60}.release();
    store<U32>(frame, 60, stream);
    store<U32>((frame + 64u), 0u, load<U32>(scratch17, 8));
    store<U32>(frame, 67, load<U32>(scratch17, 11));
    store<U8>(frame, 71, context);
    clientmem::popframe(scratch17, 64);
    if (!(!skip)) goto branch432;
    value7 = stackptr + 4294967232u;
    stackptr = value7;
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    value39 = load<F64>(frame, 40);
    word0 = load<U32>(frame, 48);
    word2 = S32(load<S8>(frame, 59)) < 0;
    stream = word2 ? word0 : (frame + 48u);
    skip = textlength(stream);
    word0 = skip;
    if (word0 >= 4294967280u) goto done435;
    if (skip >= 11u) {
        context = (skip + 16u) & 4294967280u;
        value5 = newblock(context);
        store<U32>(value7, 24, (context | 2147483648u));
        store<U32>(value7, 16, value5);
        store<U32>(value7, 20, skip);
        goto done437;
    }
    store<U8>(value7, 27, skip);
    value5 = value7 + 16u;
    if (skip) {
    done437:;
        word0 = copymemory(value5, stream, skip);
    }
    store<U8>((skip + value5), 0u, 0u);
    word0 = load<U32>(frame, 60);
    word2 = S32(load<S8>(frame, 71)) < 0;
    stream = word2 ? word0 : (frame + 60u);
    skip = textlength(stream);
    word0 = skip;
    if (word0 >= 4294967280u) goto done435;
    if (skip >= 11u) {
        context = (skip + 16u) & 4294967280u;
        value5 = newblock(context);
        store<U32>(value7, 8, (context | 2147483648u));
        store<U32>(value7, 0, value5);
        store<U32>(value7, 4, skip);
        goto done440;
    }
    store<U8>(value7, 11, skip);
    value5 = value7;
    if (skip) {
    done440:;
        word0 = copymemory(value5, stream, skip);
    }
    scratch8 = frame + 24u;
    value10 = frame + 12u;
    store<U8>((skip + value5), 0u, 0u);
    if (!(load<U8>(5650632u, 0))) goto branch443;
    word0 = load<U32>(5650580u, 0);
    scratch9 = load<U8>(5650587u, 0);
    scratch12 = S32((scratch9 << 24)) >> (24 & 31);
    scratch6 = U32(S32(scratch12) < 0) ? word0 : scratch9;
    word0 = scratch6;
    skip = load<U32>(value7, 4);
    word1 = skip;
    scratch4 = load<U8>(value7, 11);
    word2 = scratch4;
    value3 = S32((scratch4 << 24)) >> (24 & 31);
    word3 = value3;
    if (word0 != U32(U32(S32(word3) < 0) ? word1 : word2)) goto done445;
    value5 = 5650576u;
    word0 = load<U32>(value7, 0);
    context = U32(U32(S32(value3) < 0) ? word0 : value7);
    stream = S32(scratch12) < 0;
    word0 = stream;
    if (!word0) {
        if (!scratch12) goto done444;
        do {
            word0 = load<U8>(value5, 0);
            if (word0 != U32(load<U8>(context, 0))) goto done445;
            ++context;
            ++value5;
            --scratch9;
        } while (scratch9);
        goto done444;
    }
    if (!scratch6) goto done444;
    word0 = load<U32>(5650576u, 0);
    if (!(comparebytes((stream ? word0 : 5650576u), context, scratch6))) goto done444;
done445:;
    if (load<U8>(5650628u, 0)) {
        context = load<U32>(5650600u, 0);
        word0 = context;
        if (word0 != 4294967295u) {
            releaseimageid(context);
        }
        stream = load<U32>(5650616u, 0);
        if (stream) {
            store<U32>(stream, 0, (load<U32>(stream, 0) - 1u));
            value5 = load<U32>(5650624u, 0);
            context = load<U32>(5650620u, 0);
            if (context) {
                store<U32>(context, 8, value5);
                value5 = load<U32>(5650624u, 0);
                goto done451;
            }
            store<U32>(stream, 4, value5);
        done451:;
            store<U32>((value5 ? (value5 + 4u) : (stream + 8u)), 0u, context);
            store<U64>(5650616u, 0, 0ull);
            store<U32>(5650624u, 0, 0u);
        }
        textview{5650588u}.release();
        store<U8>(5650628u, 0, 0u);
        scratch4 = load<U8>(value7, 11);
        value3 = scratch4;
        word0 = value3;
        word0 = load<U32>(value7, 4);
        goto done448;
    }
    word0 = skip;
done448:;
    context = S32((value3 << 24)) >> (24 & 31);
    word2 = context;
    if (!U32(U32(S32(word2) < 0) ? word0 : scratch4)) goto done444;
    word1 = load<U32>(value7, 0);
    strings2493(5650588u, U32(U32(S32(context) < 0) ? word1 : value7));
    store<U8>(5650628u, 0, 1u);
done444:;
    if (frame == 5650520u) goto done454;
    stream = load<U8>(frame, 11);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(5650531u, 0)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(5650520u, 0, load<U64>(frame, 0));
            store<U32>(5650528u, 0, load<U32>(frame, 8));
            goto done454;
        }
        word1 = load<U32>(frame, 0);
        word2 = load<U32>(frame, 4);
        word0 = assigninlinetext(5650520u, word1, word2);
        goto done454;
    }
    word1 = load<U32>(frame, 0);
    context = S32(context) < 0;
    word2 = load<U32>(frame, 4);
    word0 = assignheaptext(5650520u, (context ? word1 : frame), (context ? word2 : stream));
done454:;
    if (value10 == 5650532u) goto done457;
    stream = load<U8>(frame, 23);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(5650543u, 0)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(5650532u, 0, load<U64>(value10, 0));
            store<U32>(5650540u, 0, load<U32>(value10, 8));
            goto done457;
        }
        word1 = load<U32>(frame, 12);
        word2 = load<U32>(frame, 16);
        word0 = assigninlinetext(5650532u, word1, word2);
        goto done457;
    }
    word1 = load<U32>(frame, 12);
    context = S32(context) < 0;
    word2 = load<U32>(frame, 16);
    word0 = assignheaptext(5650532u, (context ? word1 : value10), (context ? word2 : stream));
done457:;
    if (scratch8 == 5650544u) goto done460;
    stream = load<U8>(frame, 35);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(5650555u, 0)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(5650544u, 0, load<U64>(scratch8, 0));
            store<U32>(5650552u, 0, load<U32>(scratch8, 8));
            goto done460;
        }
        word1 = load<U32>(frame, 24);
        word2 = load<U32>(frame, 28);
        word0 = assigninlinetext(5650544u, word1, word2);
        goto done460;
    }
    word1 = load<U32>(frame, 24);
    context = S32(context) < 0;
    word2 = load<U32>(frame, 28);
    word0 = assignheaptext(5650544u, (context ? word1 : scratch8), (context ? word2 : stream));
done460:;
    store<F64>(5650568u, 0, value39);
    stream = U32(load<S8>(value7, 27));
    if (S32(load<S8>(5650567u, 0)) >= 0) {
        if (S32(stream) >= 0) {
            store<U64>(5650556u, 0, load<U64>(value7, 16));
            store<U32>(5650564u, 0, load<U32>(value7, 24));
            goto done463;
        }
        word1 = load<U32>(value7, 16);
        word2 = load<U32>(value7, 20);
        word0 = assigninlinetext(5650556u, word1, word2);
        goto done463;
    }
    word1 = load<U32>(value7, 16);
    context = S32(stream) < 0;
    word2 = load<U32>(value7, 20);
    word0 = assignheaptext(5650556u, (context ? word1 : (value7 + 16u)), (context ? word2 : (stream & 255u)));
done463:;
    stream = load<U8>(value7, 11);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(5650587u, 0)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(5650576u, 0, load<U64>(value7, 0));
            store<U32>(5650584u, 0, load<U32>(value7, 8));
            goto done442;
        }
        word1 = load<U32>(value7, 0);
        word2 = load<U32>(value7, 4);
        word0 = assigninlinetext(5650576u, word1, word2);
        goto done442;
    }
    word1 = load<U32>(value7, 0);
    context = S32(context) < 0;
    word2 = load<U32>(value7, 4);
    word0 = assignheaptext(5650576u, (context ? word1 : value7), (context ? word2 : stream));
    goto done442;
branch443:;
    word1 = load<U32>(frame, 0);
    stream = load<U8>(frame, 11);
    context = S32(S8(stream)) < 0;
    word1 = context ? word1 : frame;
    word2 = load<U32>(frame, 4);
    word2 = context ? word2 : stream;
    word3 = load<U32>(frame, 12);
    stream = load<U8>(frame, 23);
    context = S32(S8(stream)) < 0;
    word3 = context ? word3 : value10;
    word4 = load<U32>(frame, 16);
    word4 = context ? word4 : stream;
    word5 = load<U32>(frame, 24);
    stream = load<U8>(frame, 35);
    context = S32(S8(stream)) < 0;
    word5 = context ? word5 : scratch8;
    word6 = load<U32>(frame, 28);
    word6 = context ? word6 : stream;
    word8 = load<U32>(value7, 16);
    stream = load<U8>(value7, 27);
    context = S32(S8(stream)) < 0;
    word8 = context ? word8 : (value7 + 16u);
    word9 = load<U32>(value7, 20);
    word9 = context ? word9 : stream;
    word10 = load<U32>(value7, 0);
    word12 = S32(load<S8>(value7, 11)) < 0;
    word0 = strings2496(5650520u, word1, word2, word3, word4, word5, word6, value39, word8, word9, (word12 ? word10 : value7));
    store<U8>(5650632u, 0, 1u);
done442:;
    context = 0u;
    word0 = load<U32>(frame, 4);
    stream = load<U8>(frame, 11);
    word0 = U32(U32(S32(S8(stream)) < 0) ? word0 : stream) != 7u;
    if (word0) goto done469;
    if (comparetextbytes(frame, 364244u, 7u)) goto done469;
    browserhooks732(416718u);
    goto done468;
done469:;
    word0 = load<U32>(5650520u, 0);
    skip = load<U8>(5650531u, 0);
    stream = S32(S8(skip)) < 0;
    value3 = stream ? word0 : 5650520u;
    word0 = load<U32>(5650524u, 0);
    scratch4 = stream ? word0 : skip;
    word0 = scratch4;
    if (!word0) {
        stream = 0u;
        goto done471;
    }
    skip = value3 + scratch4;
    stream = value3;
    do {
        value5 = context + 1u;
        if (!load<U8>(stream, 0)) {
            scratch9 = 64u;
            do {
                stream = scratch9;
                scratch9 = stream << 1;
            } while (context >= stream);
            skip = allocblock(stream);
            freeblock(0u);
            word0 = copymemory(skip, value3, value5);
            goto done470;
        }
        context = value5;
        ++stream;
        word0 = stream;
    } while (word0 != skip);
    stream = 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < scratch4);
    stream = allocblock(context);
    freeblock(0u);
done471:;
    value3 = copymemory(stream, value3, scratch4);
    value5 = scratch4 + 1u;
    word0 = value5;
    if (word0 <= context) {
        stream = context;
        skip = value3;
        goto done477;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    skip = allocblock(stream);
    word0 = copymemory(skip, value3, scratch4);
    freeblock(value3);
done477:;
    store<U8>((skip + scratch4), 0u, 0u);
done470:;
    scratch9 = 0u;
    word0 = load<U32>(5650532u, 0);
    value3 = load<U8>(5650543u, 0);
    context = S32(S8(value3)) < 0;
    scratch4 = context ? word0 : 5650532u;
    word0 = load<U32>(5650536u, 0);
    scratch6 = context ? word0 : value3;
    if (scratch6) {
        value3 = scratch4 + scratch6;
        context = scratch4;
        do {
            ++scratch9;
            if (!load<U8>(context, 0)) {
                scratch6 = value5 + scratch9;
                word0 = scratch6;
                if (word0 <= stream) {
                    word0 = copymemory((skip + value5), scratch4, scratch9);
                    goto done480;
                }
                context = stream ? (stream << 1) : 64u;
                do {
                    stream = context;
                    context = stream << 1;
                } while (stream < scratch6);
                word0 = allocblock(stream);
                context = copymemory(word0, skip, value5);
                freeblock(skip);
                word0 = copymemory((context + value5), scratch4, scratch9);
                skip = context;
                goto done480;
            }
            ++context;
            word0 = context;
        } while (word0 != value3);
    }
    scratch9 = value5 + scratch6;
    word0 = scratch9;
    if (word0 <= stream) {
        value3 = skip;
        goto done486;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch9);
    value3 = allocblock(stream);
    word0 = copymemory(value3, skip, value5);
    freeblock(skip);
done486:;
    word0 = copymemory((value3 + value5), scratch4, scratch6);
    scratch6 = scratch9 + 1u;
    word0 = scratch6;
    if (word0 <= stream) {
        skip = value3;
        goto done489;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch6);
    skip = allocblock(stream);
    word0 = copymemory(skip, value3, scratch9);
    freeblock(value3);
done489:;
    store<U8>((skip + scratch9), 0u, 0u);
done480:;
    value5 = 0u;
    word0 = load<U32>(5650544u, 0);
    value3 = load<U8>(5650555u, 0);
    context = S32(S8(value3)) < 0;
    scratch4 = context ? word0 : 5650544u;
    word0 = load<U32>(5650548u, 0);
    scratch9 = context ? word0 : value3;
    if (scratch9) {
        value3 = scratch4 + scratch9;
        context = scratch4;
        do {
            ++value5;
            if (!load<U8>(context, 0)) {
                scratch9 = value5 + scratch6;
                word0 = scratch9;
                if (word0 <= stream) {
                    word0 = copymemory((skip + scratch6), scratch4, value5);
                    goto done492;
                }
                context = stream ? (stream << 1) : 64u;
                do {
                    stream = context;
                    context = stream << 1;
                } while (stream < scratch9);
                word0 = allocblock(stream);
                context = copymemory(word0, skip, scratch6);
                freeblock(skip);
                word0 = copymemory((context + scratch6), scratch4, value5);
                skip = context;
                goto done492;
            }
            ++context;
            word0 = context;
        } while (word0 != value3);
    }
    value5 = scratch6 + scratch9;
    word0 = value5;
    if (word0 <= stream) {
        value3 = skip;
        goto done498;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    value3 = allocblock(stream);
    word0 = copymemory(value3, skip, scratch6);
    freeblock(skip);
done498:;
    word0 = copymemory((value3 + scratch6), scratch4, scratch9);
    scratch9 = value5 + 1u;
    word0 = scratch9;
    if (word0 <= stream) {
        skip = value3;
        goto done501;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch9);
    skip = allocblock(stream);
    word0 = copymemory(skip, value3, value5);
    freeblock(value3);
done501:;
    store<U8>((skip + value5), 0u, 0u);
done492:;
    value5 = 0u;
    word0 = load<U32>(5650556u, 0);
    value3 = load<U8>(5650567u, 0);
    context = S32(S8(value3)) < 0;
    scratch4 = context ? word0 : 5650556u;
    word0 = load<U32>(5650560u, 0);
    scratch6 = context ? word0 : value3;
    if (scratch6) {
        value3 = scratch4 + scratch6;
        context = scratch4;
        do {
            ++value5;
            if (!load<U8>(context, 0)) {
                scratch6 = value5 + scratch9;
                word0 = scratch6;
                if (word0 <= stream) {
                    word0 = copymemory((skip + scratch9), scratch4, value5);
                    goto done504;
                }
                context = stream ? (stream << 1) : 64u;
                do {
                    stream = context;
                    context = stream << 1;
                } while (stream < scratch6);
                word0 = allocblock(stream);
                context = copymemory(word0, skip, scratch9);
                freeblock(skip);
                word0 = copymemory((context + scratch9), scratch4, value5);
                skip = context;
                goto done504;
            }
            ++context;
            word0 = context;
        } while (word0 != value3);
    }
    value5 = scratch6 + scratch9;
    word0 = value5;
    if (word0 <= stream) {
        value3 = skip;
        goto done510;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    value3 = allocblock(stream);
    word0 = copymemory(value3, skip, scratch9);
    freeblock(skip);
done510:;
    word0 = copymemory((value3 + scratch9), scratch4, scratch6);
    scratch6 = value5 + 1u;
    word0 = scratch6;
    if (word0 <= stream) {
        skip = value3;
        goto done513;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch6);
    skip = allocblock(stream);
    word0 = copymemory(skip, value3, value5);
    freeblock(value3);
done513:;
    store<U8>((skip + value5), 0u, 0u);
done504:;
    value5 = 0u;
    value39 = load<F64>(5650568u, 0);
    scratch12 = scratch6 + 8u;
    word0 = scratch12;
    if (word0 <= stream) {
        scratch4 = skip;
        goto done516;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch12);
    scratch4 = allocblock(stream);
    word0 = copymemory(scratch4, skip, scratch6);
    freeblock(skip);
done516:;
    store<F64>((scratch4 + scratch6), 0u, value39);
    word0 = load<U32>(5650576u, 0);
    value3 = load<U8>(5650587u, 0);
    context = S32(S8(value3)) < 0;
    skip = context ? word0 : 5650576u;
    word0 = load<U32>(5650580u, 0);
    scratch9 = context ? word0 : value3;
    if (scratch9) {
        value3 = skip + scratch9;
        context = skip;
        do {
            ++value5;
            if (!load<U8>(context, 0)) {
                scratch6 = value5 + scratch12;
                word0 = scratch6;
                if (word0 <= stream) {
                    word0 = copymemory((scratch4 + scratch12), skip, value5);
                    goto done519;
                }
                context = stream ? (stream << 1) : 64u;
                do {
                    stream = context;
                    context = stream << 1;
                } while (stream < scratch6);
                word0 = allocblock(stream);
                context = copymemory(word0, scratch4, scratch12);
                freeblock(scratch4);
                word0 = copymemory((context + scratch12), skip, value5);
                scratch4 = context;
                goto done519;
            }
            ++context;
            word0 = context;
        } while (word0 != value3);
    }
    value5 = scratch9 + scratch12;
    word0 = value5;
    if (word0 <= stream) {
        value3 = scratch4;
        goto done525;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    value3 = allocblock(stream);
    word0 = copymemory(value3, scratch4, scratch12);
    freeblock(scratch4);
done525:;
    word0 = copymemory((value3 + scratch12), skip, scratch9);
    scratch6 = value5 + 1u;
    word0 = scratch6;
    if (word0 <= stream) {
        scratch4 = value3;
        goto done528;
    }
    context = stream ? (stream << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch6);
    scratch4 = allocblock(stream);
    word0 = copymemory(scratch4, value3, value5);
    freeblock(value3);
done528:;
    store<U8>((scratch4 + value5), 0u, 0u);
done519:;
    skip = strings2495();
    value3 = scratch6 + 4u;
    word0 = value3;
    if (word0 <= stream) {
        stream = scratch4;
        goto done531;
    }
    stream = stream ? (stream << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < value3);
    stream = allocblock(context);
    word0 = copymemory(stream, scratch4, scratch6);
    freeblock(scratch4);
done531:;
    store<U32>((stream + scratch6), 0u, skip);
    store<U64>(value7, 56, 0ull);
    store<U32>(value7, 52, value3);
    store<U32>(value7, 48, stream);
    context = value7 + 32u;
    buffers992(context, (value7 + 48u), 1u);
    word1 = load<U32>(value7, 32);
    word3 = S32(load<S8>(value7, 43)) < 0;
    strings706(416718u, (word3 ? word1 : context));
    textview{value7, 32}.release();
    freeblock(stream);
done468:;
    textview{value7}.release();
    textview{value7, 16}.release();
    if (U32(load<U8>(5650720u, 0)) == 1u) {
        store<U8>(5650720u, 0, 0u);
    }
    if (load<U8>(4655652u, 0)) {
        textview{4655640u}.release();
        textview{4655628u}.release();
        textview{4655616u}.release();
        textview{4655604u}.release();
        store<U8>(4655652u, 0, 0u);
    }
    clientmem::popframe(value7, 64);
    goto done433;
done435:;
    goto done2;
done433:;
branch432:;
    textview{frame, 60}.release();
    textview{frame, 48}.release();
    textview{frame, 24}.release();
    textview{frame, 12}.release();
    if (S32(load<S8>(frame, 11)) >= 0) goto done3;
    freeblock(load<U32>(frame, 0));
    goto done3;
done59:;
    scratch4 = 0u;
    store<U32>(frame, 4, 0u);
    store<U16>(frame, 1, 0u);
    scratch9 = frame + 1u;
    context = load<U32>(value5, 8);
    value7 = context + 1u;
    word0 = value7;
    if (word0 > load<U32>(value5, 4)) goto done547;
    word0 = load<U32>(value5, 0) + context;
    value3 = U32(load<U8>(word0, 0));
    stream = load<U32>(value5, 12);
    context = stream + 1u;
    store<U32>(value5, 12, context);
    scratch4 = (value3 >> (stream & 31)) & 1u;
    if (context != 8u) goto done547;
    store<U32>(value5, 8, value7);
    store<U32>(value5, 12, 0u);
done547:;
    store<U8>(frame, 0, scratch4);
    recordwriters1545(value5, scratch9);
    scratch9 = load<U32>(value5, 0);
    scratch6 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        scratch4 = 0u;
        store<U32>(value5, 12, 0u);
        value7 = load<U32>(value5, 8);
        context = value7 + 1u;
        store<U32>(value5, 8, context);
        stream = value7 + 2u;
        word0 = stream;
        if (word0 > scratch6) goto done549;
        store<U32>(value5, 8, stream);
        context = load<S8>((context + scratch9), 0u);
        scratch4 = context & 127u;
        if (S32(context) >= 0) goto done549;
        if (stream == scratch6) goto done549;
        value3 = 0u;
        context = value7 + 3u;
        word0 = context;
        if (word0 <= scratch6) goto done551;
        context = stream;
        goto done550;
    }
    scratch4 = 0u;
    value7 = load<U32>(value5, 8);
    context = value7 + 1u;
    word0 = context;
    if (word0 > scratch6) goto done549;
    store<U32>(value5, 8, context);
    stream = load<S8>((value7 + scratch9), 0u);
    scratch4 = stream & 127u;
    if (S32(stream) >= 0) goto done549;
    if (context == scratch6) goto done549;
    value3 = 0u;
    stream = value7 + 2u;
    word1 = stream;
    if (scratch6 < word1) {
        stream = context;
        goto done553;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done553:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done549;
    if (stream == scratch6) goto done549;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch6 < word1) {
        context = stream;
        goto done555;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done555:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done549;
    if (context == scratch6) goto done549;
    stream = 0u;
    value3 = context + 1u;
    word1 = value3;
    if (scratch6 < word1) {
        value3 = context;
        goto done557;
    }
    store<U32>(value5, 8, value3);
    stream = U32(load<U8>((context + scratch9), 0u));
done557:;
    scratch4 = ((stream & 127u) << 21) | scratch4;
    if (S32(S8(stream)) >= 0) goto done549;
    if (value3 == scratch6) goto done549;
    word0 = frame;
    context = value3 + 1u;
    word2 = context;
    if (scratch6 >= word2) {
        store<U32>(value5, 8, context);
        word1 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done559;
    }
    word1 = 0u;
done559:;
    store<U32>(word0, 4, (word1 | scratch4));
    goto done548;
done551:;
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done550:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done549;
    if (context == scratch6) goto done549;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch6 < word1) {
        stream = context;
        goto done560;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done560:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done549;
    if (stream == scratch6) goto done549;
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch6 < word1) {
        value3 = stream;
        goto done562;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch9), 0u));
done562:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) goto done549;
    if (value3 == scratch6) goto done549;
    context = value3 + 1u;
    word1 = context;
    if (scratch6 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done564;
    }
    word0 = 0u;
done564:;
    scratch4 = word0 | scratch4;
done549:;
    store<U32>(frame, 4, scratch4);
done548:;
    store<U8>(frame, 112, U32(load<U8>(frame, 0)));
    store<U16>(frame, 113, U32(load<U16>(frame, 1)));
    store<U32>(frame, 116, load<U32>(frame, 4));
    if (skip) goto done3;
    if (!load<U8>(5338704u, 0)) {
        owners551(5338616u);
        store<U64>(5338672u, 0, 4294967296ull);
        store<U32>(5338616u, 0, 4423928u);
        store<U8>(5338696u, 0, 0u);
        store<U8>(5338680u, 0, 0u);
        store<U8>(5338664u, 0, 0u);
        store<U8>(5338656u, 0, 0u);
        store<U8>(5338648u, 0, 0u);
        store<U8>(5338640u, 0, 0u);
        store<U8>(5338704u, 0, 1u);
    }
    if (!load<U8>(5338696u, 0)) goto done566;
    store<U8>(5338696u, 0, 0u);
    context = U32(load<U8>(5338648u, 0));
    if (!load<U8>(frame, 112)) {
        if (!context) goto done566;
        store<U8>(5338648u, 0, 0u);
        goto done566;
    }
    if (context) {
        store<U8>(5338640u, 0, 1u);
        store<U8>(5338641u, 0, U32(load<U8>(frame, 113)));
        store<U8>(5338642u, 0, U32(load<U8>(frame, 114)));
        store<U32>(5338644u, 0, load<U32>(frame, 116));
        goto done568;
    }
    value25 = load<U64>(frame, 112);
    store<U8>(5338648u, 0, 1u);
    store<U64>(5338640u, 0, value25);
done568:;
    store<U32>(5338672u, 0, 1065353216u);
    store<F64>(5338656u, 0, clockms());
    if (load<U8>(5338664u, 0)) goto done566;
    store<U8>(5338664u, 0, 1u);
done566:;
    goto done3;
done58:;
    scratch4 = 0u;
    store<U64>(frame, 4, 0ull);
    store<U32>(frame, 12, 0u);
    value7 = frame + 4u;
    scratch6 = load<U32>(value5, 0);
    scratch12 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
        scratch9 = load<U32>(value5, 8);
        context = scratch9 + 1u;
        store<U32>(value5, 8, context);
        stream = scratch9 + 2u;
        word0 = stream;
        if (word0 > scratch12) goto done570;
        store<U32>(value5, 8, stream);
        context = load<S8>((context + scratch6), 0u);
        scratch4 = context & 127u;
        if (S32(context) >= 0) goto done570;
        if (stream == scratch12) goto done570;
        value3 = 0u;
        context = scratch9 + 3u;
        word0 = context;
        if (word0 <= scratch12) goto done572;
        context = stream;
        goto done571;
    }
    scratch9 = load<U32>(value5, 8);
    context = scratch9 + 1u;
    word0 = context;
    if (word0 > scratch12) goto done570;
    store<U32>(value5, 8, context);
    stream = load<S8>((scratch6 + scratch9), 0u);
    scratch4 = stream & 127u;
    if (S32(stream) >= 0) goto done570;
    if (context == scratch12) goto done570;
    value3 = 0u;
    stream = scratch9 + 2u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done574;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch6), 0u));
done574:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done570;
    if (stream == scratch12) goto done570;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done576;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch6), 0u));
done576:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done570;
    if (context == scratch12) goto done570;
    stream = 0u;
    value3 = context + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = context;
        goto done578;
    }
    store<U32>(value5, 8, value3);
    stream = U32(load<U8>((context + scratch6), 0u));
done578:;
    scratch4 = ((stream & 127u) << 21) | scratch4;
    if (S32(S8(stream)) >= 0) goto done570;
    if (value3 == scratch12) goto done570;
    context = value3 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((value3 + scratch6), 0u)) << 28;
        goto done580;
    }
    word0 = 0u;
done580:;
    scratch4 = word0 | scratch4;
    goto done570;
done572:;
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch6), 0u));
done571:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done570;
    if (context == scratch12) goto done570;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done581;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch6), 0u));
done581:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done570;
    if (stream == scratch12) goto done570;
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done583;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch6), 0u));
done583:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) goto done570;
    if (value3 == scratch12) goto done570;
    context = value3 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((value3 + scratch6), 0u)) << 28;
        goto done585;
    }
    word0 = 0u;
done585:;
    scratch4 = word0 | scratch4;
done570:;
    store<U32>(frame, 0, scratch4);
    owners1538(value5, value7);
    value3 = load<U32>(frame, 12);
    store<U32>(frame, 124, value3);
    store<U32>(frame, 112, load<U32>(frame, 0));
    store<U64>(frame, 116, load<U64>(frame, 4));
    if (!skip) {
        scratch4 = clientmem::pushframe(16);
        word1 = load<U32>(frame, 112);
        wide2 = load<U32>(frame, 124);
        formatlabel((scratch4 + 8u), word1, (wide2 | (U64(load<U32>(frame, 116)) << (32ull & 63))), 1u);
        if (load<U8>(6263088u, 0)) {
            store<U8>(6263088u, 0, 0u);
        }
        value7 = load<U32>(scratch4, 12);
        stream = load<U32>(scratch4, 8);
        value39 = clockms();
        if (load<U8>(5325464u, 0)) {
            textview{5325448u}.release();
            store<U8>(5325464u, 0, 0u);
        }
        store<F64>(5325440u, 0, value39);
        if (value7 < 4294967280u) {
            if (value7 >= 11u) {
                context = (value7 + 16u) & 4294967280u;
                skip = newblock(context);
                store<U32>(5325456u, 0, (context | 2147483648u));
                store<U32>(5325448u, 0, skip);
                store<U32>(5325452u, 0, value7);
                goto done593;
            }
            store<U8>(5325459u, 0, value7);
            skip = 5325448u;
            if (value7) {
            done593:;
                word0 = copymemory(skip, stream, value7);
            }
            store<U8>((skip + value7), 0u, 0u);
            store<U8>(5325464u, 0, 1u);
            clientmem::popframe(scratch4, 16);
            goto done587;
        }
        goto done2;
    done587:;
    }
    freeblock(value3);
    goto done3;
done57:;
    stream = value3 + 4u;
    word1 = stream;
    if (scratch12 < word1) {
        value7 = stream;
        stream = value3;
        wide0 = 0ull;
        goto done595;
    }
    value30 = load<F32>((value3 + scratch8), 0u);
    store<U32>(value5, 8, stream);
    value7 = value3 + 8u;
    wide2 = U64(U32(__builtin_bit_cast(U32, value30)));
    magnitude5 = __builtin_fabsf(value30);
    word3 = magnitude5 >= __builtin_inff();
    word2 = magnitude5 < 1.1754944e-38f;
    wide0 = word2 ? 0ull : U64(U32(value30 == value30) ? (word3 ? 0ull : wide2) : 0ull);
done595:;
    value25 = wide0;
    word0 = frame;
    if (value7 <= scratch12) {
        value30 = load<F32>((stream + scratch8), 0u);
        store<U32>(value5, 8, value7);
        wide3 = U64(U32(__builtin_bit_cast(U32, value30))) << (32ull & 63);
        magnitude6 = __builtin_fabsf(value30);
        word4 = magnitude6 >= __builtin_inff();
        word3 = magnitude6 < 1.1754944e-38f;
        wide1 = word3 ? 0ull : U64(U32(value30 == value30) ? (word4 ? 0ull : wide3) : 0ull);
        goto done597;
    }
    wide1 = 0ull;
done597:;
    store<U64>(word0, 0, (wide1 | value25));
    if (skip) goto done3;
    scratch9 = load<U32>(context, 1388) + 24936u;
    value3 = 0u;
    do {
        value39 = clockms();
        value25 = load<U64>(frame, 0);
        value30 = owners425(12.0f, 50.0f);
        value29 = F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586));
        value32 = value30 * sinef(value29);
        value31 = value30 * cosinef(value29);
        value30 = owners425(3.0f, 6.0f);
        value29 = owners425(800.0f, 1300.0f);
        context = load<U32>(scratch9, 288);
        word0 = context;
        value5 = load<U32>(scratch9, 284);
        value7 = value5 + 1u;
        word1 = value7;
        if (word0 >= word1) {
            context = load<U32>(scratch9, 292);
            goto done599;
        }
        context = context ? (context << 1) : 1u;
        do {
            stream = context;
            context = stream << 1;
        } while (stream < value7);
        scratch4 = load<U32>(scratch9, 292);
        context = allocblock((stream * 48u));
        skip = copymemory(context, scratch4, (value5 * 48u));
        freeblock(scratch4);
        store<U32>(scratch9, 292, skip);
        store<U32>(scratch9, 288, stream);
    done599:;
        context = context + (value5 * 48u);
        store<F64>(context, 40, value39);
        store<F32>(context, 32, value29);
        store<U32>(context, 28, 0u);
        store<F32>(context, 24, value30);
        store<U32>(context, 20, 1036831949u);
        store<F32>(context, 16, value32);
        store<F32>(context, 12, value31);
        store<U64>(context, 4, value25);
        store<U32>(context, 0, 33554431u);
        store<U32>(scratch9, 284, value7);
        ++value3;
        word0 = value3;
    } while (word0 != 5u);
    goto done3;
done56:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    value5 = load<U32>(frame, 8);
    if (!(!skip)) goto branch602;
    context = load<U32>(frame, 0);
    scratch4 = clientmem::pushframe(16);
    store<U64>(scratch4, 8, 0ull);
    store<U32>(scratch4, 4, context);
    store<U32>(scratch4, 0, value5);
    if (!load<U8>(6245084u, 0)) {
        recordwriters381(427285u, 0u);
        goto done603;
    }
    value7 = 0u;
    scratch6 = stackptr + 4294967232u;
    stackptr = scratch6;
    value10 = load<U32>(scratch4, 4);
    word0 = value10;
    stream = load<U32>(scratch4, 8);
    word1 = stream;
    context = load<U32>(scratch4, 12);
    word2 = context;
    if (word0 == U32(word1 + U32(word2 != 0u))) goto done605;
repeat606:;
    scratch9 = load<U32>(scratch4, 0);
    if (context) {
        store<U32>(scratch4, 12, 0u);
        scratch12 = 1u;
        skip = stream + 1u;
        store<U32>(scratch4, 8, skip);
        context = stream + 2u;
        word1 = context;
        if (value10 < word1) {
            context = skip;
            goto done607;
        }
        store<U32>(scratch4, 8, context);
        skip = load<S8>((skip + scratch9), 0u);
        scratch12 = skip & 127u;
        if (S32(skip) >= 0) goto done608;
        if (context == value10) goto done608;
        skip = 0u;
        stream = stream + 3u;
        word0 = stream;
        if (word0 <= value10) goto done610;
        stream = context;
        goto done609;
    }
    scratch12 = 1u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done607;
    }
    store<U32>(scratch4, 8, context);
    skip = load<S8>((stream + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done608;
    if (context == value10) goto done608;
    skip = 0u;
    stream = stream + 2u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done614;
    }
    store<U32>(scratch4, 8, stream);
    skip = U32(load<U8>((context + scratch9), 0u));
done614:;
    scratch12 = ((skip & 127u) << 7) | scratch12;
    if (S32(S8(skip)) >= 0) {
        context = stream;
        goto done608;
    }
    if (stream == value10) {
        context = stream;
        goto done608;
    }
    skip = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done618;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((stream + scratch9), 0u));
done618:;
    scratch12 = ((skip & 127u) << 14) | scratch12;
    if (S32(S8(skip)) >= 0) goto done608;
    if (context == value10) goto done608;
    skip = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done620;
    }
    store<U32>(scratch4, 8, stream);
    skip = U32(load<U8>((context + scratch9), 0u));
done620:;
    scratch12 = ((skip & 127u) << 21) | scratch12;
    if (S32(S8(skip)) >= 0) {
        context = stream;
        goto done608;
    }
    if (stream == value10) {
        context = stream;
        goto done608;
    }
    skip = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done624;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((stream + scratch9), 0u));
done624:;
    scratch12 = (skip << 28) | scratch12;
    goto done608;
done610:;
    store<U32>(scratch4, 8, stream);
    skip = U32(load<U8>((context + scratch9), 0u));
done609:;
    scratch12 = ((skip & 127u) << 7) | scratch12;
    if (S32(S8(skip)) >= 0) {
        context = stream;
        goto done608;
    }
    if (stream == value10) {
        context = stream;
        goto done608;
    }
    skip = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done628;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((stream + scratch9), 0u));
done628:;
    scratch12 = ((skip & 127u) << 14) | scratch12;
    if (S32(S8(skip)) >= 0) goto done608;
    if (context == value10) goto done608;
    skip = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done630;
    }
    store<U32>(scratch4, 8, stream);
    skip = U32(load<U8>((context + scratch9), 0u));
done630:;
    scratch12 = ((skip & 127u) << 21) | scratch12;
    if (S32(S8(skip)) >= 0) {
        context = stream;
        goto done608;
    }
    if (stream == value10) {
        context = stream;
        goto done608;
    }
    skip = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done634;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((stream + scratch9), 0u));
done634:;
    scratch12 = (skip << 28) | scratch12;
done608:;
    scratch12 = scratch12 ^ 1u;
    word0 = scratch12;
    if (!word0) goto done605;
done607:;
    value7 = value7 + scratch12;
    switch ((value7 - 1u)) {
        case 0: goto done661;
        case 1: goto done660;
        case 2: goto done659;
        case 3: goto done658;
        case 4: goto done657;
        case 5: goto done656;
        case 6: goto done655;
        case 7: goto done654;
        case 8: goto done653;
        case 9: goto done652;
        case 10: goto done651;
        case 11: goto done650;
        case 12: goto done649;
        case 13: goto done648;
        case 14: goto done647;
        case 15: goto done646;
        case 16: goto done645;
        case 17: goto done644;
        case 18: goto done643;
        case 19: goto done642;
        case 20: goto done641;
        case 21: goto done640;
        case 22: goto done639;
        case 23: goto done638;
        case 24: goto done637;
        default: goto done636;
    }
done661:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done662;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done662;
    }
    if (skip == value10) {
        context = skip;
        goto done662;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done666;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done666:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done662;
    if (context == value10) goto done662;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done668;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done668:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done662;
    }
    if (skip == value10) {
        context = skip;
        goto done662;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done672;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done672:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done662;
    }
    if (value3 == value10) {
        context = value3;
        goto done662;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done676;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done676:;
    stream = stream | skip;
done662:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6244116u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done678;
    }
    word1 = 0u;
done678:;
    store<U8>(word0, 0, word1);
    store<U8>(6244117u, 0, 0u);
    goto done636;
done660:;
    stream = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        scratch12 = 0u;
        goto done679;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    scratch12 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done679;
    }
    if (skip == value10) {
        context = skip;
        goto done679;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done683;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done683:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) goto done679;
    if (context == value10) goto done679;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done685;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done685:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done679;
    }
    if (skip == value10) {
        context = skip;
        goto done679;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done689;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done689:;
    scratch12 = ((context & 127u) << 21) | scratch12;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done679;
    }
    if (value3 == value10) {
        context = value3;
        goto done679;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done693;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done693:;
    scratch12 = skip | scratch12;
done679:;
    store<U64>(scratch6, 8, 0ull);
    store<U32>(scratch6, 0, (context + scratch9));
    skip = value10 - context;
    value10 = U32(skip < scratch12) ? skip : scratch12;
    store<U32>(scratch6, 4, value10);
    store<U32>(scratch4, 8, (context + value10));
    scratch12 = 0u;
    if (!value10) goto done695;
    do {
        context = 1u;
        skip = stream + 1u;
        word1 = skip;
        if (value10 >= word1) {
            scratch9 = load<U32>(scratch6, 0);
            store<U32>(scratch6, 8, skip);
            value3 = load<S8>((stream + scratch9), 0u);
            context = value3 & 127u;
            if (S32(value3) >= 0) {
                stream = skip;
                goto done698;
            }
            if (skip == value10) {
                stream = skip;
                goto done698;
            }
            value3 = 0u;
            stream = stream + 2u;
            word1 = stream;
            if (value10 < word1) {
                stream = skip;
                goto done701;
            }
            store<U32>(scratch6, 8, stream);
            value3 = U32(load<U8>((skip + scratch9), 0u));
        done701:;
            context = ((value3 & 127u) << 7) | context;
            if (S32(S8(value3)) >= 0) goto done698;
            if (stream == value10) goto done698;
            value3 = 0u;
            skip = stream + 1u;
            word1 = skip;
            if (value10 < word1) {
                skip = stream;
                goto done703;
            }
            store<U32>(scratch6, 8, skip);
            value3 = U32(load<U8>((stream + scratch9), 0u));
        done703:;
            context = ((value3 & 127u) << 14) | context;
            if (S32(S8(value3)) >= 0) {
                stream = skip;
                goto done698;
            }
            if (skip == value10) {
                stream = skip;
                goto done698;
            }
            stream = 0u;
            value3 = skip + 1u;
            word1 = value3;
            if (value10 < word1) {
                value3 = skip;
                goto done707;
            }
            store<U32>(scratch6, 8, value3);
            stream = U32(load<U8>((skip + scratch9), 0u));
        done707:;
            context = ((stream & 127u) << 21) | context;
            if (S32(S8(stream)) >= 0) {
                stream = value3;
                goto done698;
            }
            if (value3 == value10) {
                stream = value3;
                goto done698;
            }
            skip = 0u;
            stream = value3 + 1u;
            word1 = stream;
            if (value10 < word1) {
                stream = value3;
                goto done711;
            }
            store<U32>(scratch6, 8, stream);
            skip = U32(load<U8>((value3 + scratch9), 0u));
        done711:;
            context = (skip << 28) | context;
        done698:;
            context = context ^ 1u;
            word0 = context;
            if (!word0) goto done695;
        }
        scratch12 = context + scratch12;
        value3 = scratch12 - 1u;
        word0 = value3;
        if (word0 <= 19u) {
            store<U64>(scratch6, 48, 0ull);
            store<U64>(scratch6, 40, 0ull);
            store<U64>(scratch6, 32, 0ull);
            store<U64>(scratch6, 24, 0ull);
            store<U64>(scratch6, 16, 0ull);
            context = value3 * 44u;
            recordwriters2537(scratch6, (scratch6 + 16u));
            if (!load<U32>(scratch6, 12)) {
                skip = load<U32>(scratch6, 8);
                goto done714;
            }
            store<U32>(scratch6, 12, 0u);
            skip = load<U32>(scratch6, 8) + 1u;
            store<U32>(scratch6, 8, skip);
        done714:;
            context = context + 6244120u;
            value29 = 0.0f;
            stream = skip + 4u;
            word0 = stream;
            value10 = load<U32>(scratch6, 4);
            word1 = value10;
            if (word0 > word1) {
                stream = skip;
                goto done716;
            }
            word0 = load<U32>(scratch6, 0) + skip;
            value30 = load<F32>(word0, 0);
            store<U32>(scratch6, 8, stream);
            magnitude7 = __builtin_fabsf(value30);
            word3 = magnitude7 >= __builtin_inff();
            word2 = magnitude7 < 1.1754944e-38f;
            value29 = word2 ? 0.0f : (U32(value30 == value30) ? (word3 ? 0.0f : value30) : 0.0f);
        done716:;
            store<F32>(scratch6, 56, value29);
            store<U64>(context, 32, load<U64>(scratch6, 48));
            store<U64>(context, 24, load<U64>(scratch6, 40));
            store<U64>(context, 16, load<U64>(scratch6, 32));
            store<U64>(context, 8, load<U64>(scratch6, 24));
            store<U64>(context, 0, load<U64>(scratch6, 16));
            store<U32>(context, 40, load<U32>(scratch6, 56));
            store<U8>((value3 + 6245001u), 0u, 0u);
        }
    } while (stream != value10);
done695:;
    store<U8>(6245000u, 0, 0u);
    goto done636;
done659:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done718;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done718;
    }
    if (skip == value10) {
        context = skip;
        goto done718;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done722;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done722:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done718;
    if (context == value10) goto done718;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done724;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done724:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done718;
    }
    if (skip == value10) {
        context = skip;
        goto done718;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done728;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done728:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done718;
    }
    if (value3 == value10) {
        context = value3;
        goto done718;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done732;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done732:;
    stream = stream | skip;
done718:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245024u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done734;
    }
    word1 = 0u;
done734:;
    store<U8>(word0, 0, word1);
    store<U8>(6245025u, 0, 0u);
    goto done636;
done658:;
    recordwriters2536(scratch4, 6245028u);
    store<U8>(6245036u, 0, 0u);
    goto done636;
done657:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done735;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done735;
    }
    if (skip == value10) {
        context = skip;
        goto done735;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done739;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done739:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done735;
    if (context == value10) goto done735;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done741;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done741:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done735;
    }
    if (skip == value10) {
        context = skip;
        goto done735;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done745;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done745:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done735;
    }
    if (value3 == value10) {
        context = value3;
        goto done735;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done749;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done749:;
    stream = stream | skip;
done735:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245040u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done751;
    }
    word1 = 0u;
done751:;
    store<U8>(word0, 0, word1);
    store<U8>(6245041u, 0, 0u);
    goto done636;
done656:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done752;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done752;
    }
    if (skip == value10) {
        context = skip;
        goto done752;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done756;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done756:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done752;
    if (context == value10) goto done752;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done758;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done758:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done752;
    }
    if (skip == value10) {
        context = skip;
        goto done752;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done762;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done762:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done752;
    }
    if (value3 == value10) {
        context = value3;
        goto done752;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done766;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done766:;
    stream = stream | skip;
done752:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245042u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done768;
    }
    word1 = 0u;
done768:;
    store<U8>(word0, 0, word1);
    store<U8>(6245043u, 0, 0u);
    goto done636;
done655:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done769;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done769;
    }
    if (skip == value10) {
        context = skip;
        goto done769;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done773;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done773:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done769;
    if (context == value10) goto done769;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done775;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done775:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done769;
    }
    if (skip == value10) {
        context = skip;
        goto done769;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done779;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done779:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done769;
    }
    if (value3 == value10) {
        context = value3;
        goto done769;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done783;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done783:;
    stream = stream | skip;
done769:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245044u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done785;
    }
    word1 = 0u;
done785:;
    store<U8>(word0, 0, word1);
    store<U8>(6245045u, 0, 0u);
    goto done636;
done654:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done786;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done786;
    }
    if (skip == value10) {
        context = skip;
        goto done786;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done790;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done790:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done786;
    if (context == value10) goto done786;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done792;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done792:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done786;
    }
    if (skip == value10) {
        context = skip;
        goto done786;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done796;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done796:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done786;
    }
    if (value3 == value10) {
        context = value3;
        goto done786;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done800;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done800:;
    stream = stream | skip;
done786:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245046u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done802;
    }
    word1 = 0u;
done802:;
    store<U8>(word0, 0, word1);
    store<U8>(6245047u, 0, 0u);
    goto done636;
done653:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done803;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done803;
    }
    if (skip == value10) {
        context = skip;
        goto done803;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done807;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done807:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done803;
    if (context == value10) goto done803;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done809;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done809:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done803;
    }
    if (skip == value10) {
        context = skip;
        goto done803;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done813;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done813:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done803;
    }
    if (value3 == value10) {
        context = value3;
        goto done803;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done817;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done817:;
    stream = stream | skip;
done803:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245048u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done819;
    }
    word1 = 0u;
done819:;
    store<U8>(word0, 0, word1);
    store<U8>(6245049u, 0, 0u);
    goto done636;
done652:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done820;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done820;
    }
    if (skip == value10) {
        context = skip;
        goto done820;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done824;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done824:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done820;
    if (context == value10) goto done820;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done826;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done826:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done820;
    }
    if (skip == value10) {
        context = skip;
        goto done820;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done830;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done830:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done820;
    }
    if (value3 == value10) {
        context = value3;
        goto done820;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done834;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done834:;
    stream = stream | skip;
done820:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245050u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done836;
    }
    word1 = 0u;
done836:;
    store<U8>(word0, 0, word1);
    store<U8>(6245051u, 0, 0u);
    goto done636;
done651:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done837;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done837;
    }
    if (skip == value10) {
        context = skip;
        goto done837;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done841;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done841:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done837;
    if (context == value10) goto done837;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done843;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done843:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done837;
    }
    if (skip == value10) {
        context = skip;
        goto done837;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done847;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done847:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done837;
    }
    if (value3 == value10) {
        context = value3;
        goto done837;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done851;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done851:;
    stream = stream | skip;
done837:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245052u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done853;
    }
    word1 = 0u;
done853:;
    store<U8>(word0, 0, word1);
    store<U8>(6245053u, 0, 0u);
    goto done636;
done650:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done854;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done854;
    }
    if (skip == value10) {
        context = skip;
        goto done854;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done858;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done858:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done854;
    if (context == value10) goto done854;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done860;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done860:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done854;
    }
    if (skip == value10) {
        context = skip;
        goto done854;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done864;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done864:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done854;
    }
    if (value3 == value10) {
        context = value3;
        goto done854;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done868;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done868:;
    stream = stream | skip;
done854:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245054u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done870;
    }
    word1 = 0u;
done870:;
    store<U8>(word0, 0, word1);
    store<U8>(6245055u, 0, 0u);
    goto done636;
done649:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done871;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done871;
    }
    if (skip == value10) {
        context = skip;
        goto done871;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done875;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done875:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done871;
    if (context == value10) goto done871;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done877;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done877:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done871;
    }
    if (skip == value10) {
        context = skip;
        goto done871;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done881;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done881:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done871;
    }
    if (value3 == value10) {
        context = value3;
        goto done871;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done885;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done885:;
    stream = stream | skip;
done871:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245056u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done887;
    }
    word1 = 0u;
done887:;
    store<U8>(word0, 0, word1);
    store<U8>(6245057u, 0, 0u);
    goto done636;
done648:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done888;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done888;
    }
    if (skip == value10) {
        context = skip;
        goto done888;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done892;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done892:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done888;
    if (context == value10) goto done888;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done894;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done894:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done888;
    }
    if (skip == value10) {
        context = skip;
        goto done888;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done898;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done898:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done888;
    }
    if (value3 == value10) {
        context = value3;
        goto done888;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done902;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done902:;
    stream = stream | skip;
done888:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245058u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done904;
    }
    word1 = 0u;
done904:;
    store<U8>(word0, 0, word1);
    store<U8>(6245059u, 0, 0u);
    goto done636;
done647:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done905;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done905;
    }
    if (skip == value10) {
        context = skip;
        goto done905;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done909;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done909:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done905;
    if (context == value10) goto done905;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done911;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done911:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done905;
    }
    if (skip == value10) {
        context = skip;
        goto done905;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done915;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done915:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done905;
    }
    if (value3 == value10) {
        context = value3;
        goto done905;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done919;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done919:;
    stream = stream | skip;
done905:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245060u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done921;
    }
    word1 = 0u;
done921:;
    store<U8>(word0, 0, word1);
    store<U8>(6245061u, 0, 0u);
    goto done636;
done646:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done922;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done922;
    }
    if (skip == value10) {
        context = skip;
        goto done922;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done926;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done926:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done922;
    if (context == value10) goto done922;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done928;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done928:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done922;
    }
    if (skip == value10) {
        context = skip;
        goto done922;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done932;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done932:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done922;
    }
    if (value3 == value10) {
        context = value3;
        goto done922;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done936;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done936:;
    stream = stream | skip;
done922:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245062u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done938;
    }
    word1 = 0u;
done938:;
    store<U8>(word0, 0, word1);
    store<U8>(6245063u, 0, 0u);
    goto done636;
done645:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done939;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done939;
    }
    if (skip == value10) {
        context = skip;
        goto done939;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done943;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done943:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done939;
    if (context == value10) goto done939;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done945;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done945:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done939;
    }
    if (skip == value10) {
        context = skip;
        goto done939;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done949;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done949:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done939;
    }
    if (value3 == value10) {
        context = value3;
        goto done939;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done953;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done953:;
    stream = stream | skip;
done939:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245064u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done955;
    }
    word1 = 0u;
done955:;
    store<U8>(word0, 0, word1);
    store<U8>(6245065u, 0, 0u);
    goto done636;
done644:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done956;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done956;
    }
    if (skip == value10) {
        context = skip;
        goto done956;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done960;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done960:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done956;
    if (context == value10) goto done956;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done962;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done962:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done956;
    }
    if (skip == value10) {
        context = skip;
        goto done956;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done966;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done966:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done956;
    }
    if (value3 == value10) {
        context = value3;
        goto done956;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done970;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done970:;
    stream = stream | skip;
done956:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245066u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done972;
    }
    word1 = 0u;
done972:;
    store<U8>(word0, 0, word1);
    store<U8>(6245067u, 0, 0u);
    goto done636;
done643:;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        stream = 0u;
        goto done973;
    }
    store<U32>(scratch4, 8, skip);
    value3 = load<S8>((context + scratch9), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) {
        context = skip;
        goto done973;
    }
    if (skip == value10) {
        context = skip;
        goto done973;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = skip;
        goto done977;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((skip + scratch9), 0u));
done977:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done973;
    if (context == value10) goto done973;
    value3 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (value10 < word1) {
        skip = context;
        goto done979;
    }
    store<U32>(scratch4, 8, skip);
    value3 = U32(load<U8>((context + scratch9), 0u));
done979:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) {
        context = skip;
        goto done973;
    }
    if (skip == value10) {
        context = skip;
        goto done973;
    }
    context = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = skip;
        goto done983;
    }
    store<U32>(scratch4, 8, value3);
    context = U32(load<U8>((skip + scratch9), 0u));
done983:;
    stream = ((context & 127u) << 21) | stream;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done973;
    }
    if (value3 == value10) {
        context = value3;
        goto done973;
    }
    skip = 0u;
    context = value3 + 1u;
    word1 = context;
    if (value10 < word1) {
        context = value3;
        goto done987;
    }
    store<U32>(scratch4, 8, context);
    skip = U32(load<U8>((value3 + scratch9), 0u)) << 28;
done987:;
    stream = stream | skip;
done973:;
    skip = value10 - context;
    stream = U32(stream > skip) ? skip : stream;
    store<U32>(scratch4, 8, (stream + context));
    word0 = 6245068u;
    if (stream) {
        word1 = U32(load<U8>((context + scratch9), 0u)) & 1u;
        goto done989;
    }
    word1 = 0u;
done989:;
    store<U8>(word0, 0, word1);
    store<U8>(6245069u, 0, 0u);
    goto done636;
done642:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done990;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done990;
    if (stream == value10) goto done990;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done992;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done992:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done990;
    }
    if (context == value10) {
        stream = context;
        goto done990;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done996;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done996:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done990;
    if (stream == value10) goto done990;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done998;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done998:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done990;
    }
    if (context == value10) {
        stream = context;
        goto done990;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1002;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1002:;
    scratch12 = value3 | scratch12;
done990:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245070u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1004;
    }
    word1 = 0u;
done1004:;
    store<U8>(word0, 0, word1);
    store<U8>(6245071u, 0, 0u);
    goto done636;
done641:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done1005;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done1005;
    if (stream == value10) goto done1005;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1007;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1007:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1005;
    }
    if (context == value10) {
        stream = context;
        goto done1005;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1011;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1011:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done1005;
    if (stream == value10) goto done1005;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1013;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1013:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1005;
    }
    if (context == value10) {
        stream = context;
        goto done1005;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1017;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1017:;
    scratch12 = value3 | scratch12;
done1005:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245072u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1019;
    }
    word1 = 0u;
done1019:;
    store<U8>(word0, 0, word1);
    store<U8>(6245073u, 0, 0u);
    goto done636;
done640:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done1020;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done1020;
    if (stream == value10) goto done1020;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1022;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1022:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1020;
    }
    if (context == value10) {
        stream = context;
        goto done1020;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1026;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1026:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done1020;
    if (stream == value10) goto done1020;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1028;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1028:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1020;
    }
    if (context == value10) {
        stream = context;
        goto done1020;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1032;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1032:;
    scratch12 = value3 | scratch12;
done1020:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245074u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1034;
    }
    word1 = 0u;
done1034:;
    store<U8>(word0, 0, word1);
    store<U8>(6245075u, 0, 0u);
    goto done636;
done639:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done1035;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done1035;
    if (stream == value10) goto done1035;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1037;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1037:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1035;
    }
    if (context == value10) {
        stream = context;
        goto done1035;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1041;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1041:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done1035;
    if (stream == value10) goto done1035;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1043;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1043:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1035;
    }
    if (context == value10) {
        stream = context;
        goto done1035;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1047;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1047:;
    scratch12 = value3 | scratch12;
done1035:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245076u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1049;
    }
    word1 = 0u;
done1049:;
    store<U8>(word0, 0, word1);
    store<U8>(6245077u, 0, 0u);
    goto done636;
done638:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done1050;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done1050;
    if (stream == value10) goto done1050;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1052;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1052:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1050;
    }
    if (context == value10) {
        stream = context;
        goto done1050;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1056;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1056:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done1050;
    if (stream == value10) goto done1050;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1058;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1058:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1050;
    }
    if (context == value10) {
        stream = context;
        goto done1050;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1062;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1062:;
    scratch12 = value3 | scratch12;
done1050:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245078u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1064;
    }
    word1 = 0u;
done1064:;
    store<U8>(word0, 0, word1);
    store<U8>(6245079u, 0, 0u);
    goto done636;
done637:;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        scratch12 = 0u;
        goto done1065;
    }
    store<U32>(scratch4, 8, stream);
    skip = load<S8>((context + scratch9), 0u);
    scratch12 = skip & 127u;
    if (S32(skip) >= 0) goto done1065;
    if (stream == value10) goto done1065;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1067;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1067:;
    scratch12 = ((value3 & 127u) << 7) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1065;
    }
    if (context == value10) {
        stream = context;
        goto done1065;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1071;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1071:;
    scratch12 = ((value3 & 127u) << 14) | scratch12;
    if (S32(S8(value3)) >= 0) goto done1065;
    if (stream == value10) goto done1065;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (value10 < word1) {
        context = stream;
        goto done1073;
    }
    store<U32>(scratch4, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1073:;
    scratch12 = ((value3 & 127u) << 21) | scratch12;
    if (S32(S8(value3)) >= 0) {
        stream = context;
        goto done1065;
    }
    if (context == value10) {
        stream = context;
        goto done1065;
    }
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (value10 < word1) {
        stream = context;
        goto done1077;
    }
    store<U32>(scratch4, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u)) << 28;
done1077:;
    scratch12 = value3 | scratch12;
done1065:;
    context = value10 - stream;
    context = U32(context < scratch12) ? context : scratch12;
    store<U32>(scratch4, 8, (context + stream));
    word0 = 6245080u;
    if (context) {
        word1 = U32(load<U8>((stream + scratch9), 0u)) & 1u;
        goto done1079;
    }
    word1 = 0u;
done1079:;
    store<U8>(word0, 0, word1);
    store<U8>(6245081u, 0, 0u);
done636:;
    value10 = load<U32>(scratch4, 4);
    word0 = value10;
    stream = load<U32>(scratch4, 8);
    word1 = stream;
    context = load<U32>(scratch4, 12);
    word2 = context;
    if (word0 != U32(word1 + U32(word2 != 0u))) goto repeat606;
done605:;
    clientmem::popframe(scratch6, 64);
done603:;
    clientmem::popframe(scratch4, 16);
branch602:;
    freeblock(value5);
    goto done3;
done55:;
    store<U64>(frame, 4, 0ull);
    store<U8>(frame, 2, 0u);
    store<U16>(frame, 0, 0u);
    context = 0u;
    scratch9 = clientmem::pushframe(16);
    store<U64>(frame, 4, 0ull);
    stream = load<U32>(value5, 8);
    scratch4 = stream + 1u;
    word0 = scratch4;
    if (word0 > load<U32>(value5, 4)) goto done1080;
    word0 = load<U32>(value5, 0) + stream;
    value3 = U32(load<U8>(word0, 0));
    context = load<U32>(value5, 12);
    stream = context + 1u;
    store<U32>(value5, 12, stream);
    context = (value3 >> (context & 31)) & 1u;
    if (stream != 8u) goto done1080;
    store<U32>(value5, 8, scratch4);
    store<U32>(value5, 12, 0u);
done1080:;
    store<U8>(frame, 0, context);
    recordwriters479((scratch9 + 8u), value5);
    store<U16>(frame, 1, U32(load<U16>(scratch9, 8)));
    scratch6 = load<U32>(value5, 0);
    scratch12 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        scratch4 = 0u;
        store<U32>(value5, 12, 0u);
        value7 = load<U32>(value5, 8);
        context = value7 + 1u;
        store<U32>(value5, 8, context);
        stream = value7 + 2u;
        word0 = stream;
        if (word0 > scratch12) goto done1081;
        store<U32>(value5, 8, stream);
        context = load<S8>((context + scratch6), 0u);
        scratch4 = context & 127u;
        if (S32(context) >= 0) {
            context = stream;
            goto done1081;
        }
        if (stream != scratch12) goto done1082;
        context = stream;
        goto done1081;
    }
    scratch4 = 0u;
    context = load<U32>(value5, 8);
    stream = context + 1u;
    word0 = stream;
    if (word0 > scratch12) goto done1081;
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + scratch6), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1081;
    }
    if (stream == scratch12) {
        context = stream;
        goto done1081;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done1087;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch6), 0u));
done1087:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1081;
    if (context == scratch12) goto done1081;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done1089;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch6), 0u));
done1089:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1081;
    }
    if (stream == scratch12) {
        context = stream;
        goto done1081;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done1093;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch6), 0u));
done1093:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1081;
    }
    if (value3 == scratch12) {
        context = value3;
        goto done1081;
    }
    context = value3 + 1u;
    word1 = context;
    if (scratch12 < word1) {
        context = value3;
        goto done1081;
    }
    store<U32>(value5, 8, context);
    scratch4 = (U32(load<U8>((value3 + scratch6), 0u)) << 28) | scratch4;
    goto done1081;
done1082:;
    value3 = 0u;
    context = value7 + 3u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done1098;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch6), 0u));
done1098:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1081;
    if (context == scratch12) goto done1081;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done1100;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch6), 0u));
done1100:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1081;
    }
    if (stream == scratch12) {
        context = stream;
        goto done1081;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done1104;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch6), 0u));
done1104:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1081;
    }
    if (value3 == scratch12) {
        context = value3;
        goto done1081;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch12 < word1) {
        context = value3;
        goto done1108;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + scratch6), 0u)) << 28;
done1108:;
    scratch4 = stream | scratch4;
done1081:;
    store<U32>(frame, 4, scratch4);
    scratch4 = 0u;
    stream = context + 1u;
    word0 = stream;
    if (word0 > scratch12) goto done1110;
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + scratch6), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) goto done1110;
    if (stream == scratch12) goto done1110;
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch12 < word1) {
        context = stream;
        goto done1111;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch6), 0u));
done1111:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1110;
    if (context == scratch12) goto done1110;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = context;
        goto done1113;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch6), 0u));
done1113:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1110;
    if (stream == scratch12) goto done1110;
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done1115;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch6), 0u));
done1115:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) goto done1110;
    if (value3 == scratch12) goto done1110;
    context = value3 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((value3 + scratch6), 0u)) << 28;
        goto done1117;
    }
    word0 = 0u;
done1117:;
    scratch4 = word0 | scratch4;
done1110:;
    store<U32>(frame, 8, scratch4);
    clientmem::popframe(scratch9, 16);
    if (skip) goto done3;
    if (!load<U8>(5634704u, 0)) {
        owners551(5634544u);
        store<U32>(5634544u, 0, 4424016u);
        store<U32>(5634680u, 0, 0u);
        store<U8>(5634672u, 0, 0u);
        store<U8>(5634616u, 0, 0u);
        store<U32>(5634608u, 0, 0u);
        store<U8>(5634600u, 0, 0u);
        store<U8>(5634592u, 0, 0u);
        store<U8>(5634588u, 0, 0u);
        store<U8>(5634576u, 0, 0u);
        store<U16>(5634568u, 0, 0u);
        store<U8>(5634704u, 0, 1u);
    }
    if (load<U8>(5634672u, 0)) {
        store<U64>(5634656u, 0, load<U64>(frame, 0));
        store<U32>(5634664u, 0, load<U32>(frame, 8));
        if (!load<U8>(5634668u, 0)) {
            store<U8>(5634668u, 0, 1u);
        }
        word0 = 5634648u;
        if (load<U8>(5634624u, 0)) {
            word1 = 0u;
            if (load<U8>(5634648u, 0)) goto done1122;
            goto done1121;
        }
        clientstate::ensurediscovery();
        if (!clientstate::discoveryactive::get()) goto done1126;
        value31 = 1.0f;
        stream = load<U16>(5634616u, 0);
        skip = stream >> 8;
        context = (skip + 2u) & 255u;
        word1 = context;
        if (word1 > 9u) goto done1127;
        stream = (stream & 255u) * 10u;
        do {
            if ((load<U32>((((context + stream) << 2) + 5650824u), 0u))) goto done1126;
            ++context;
            word1 = context;
        } while ((word1 & 255u) != 10u);
        context = (skip + 1u) & 255u;
        word1 = context;
        if (word1 > 8u) goto done1127;
        value29 = F32(((10.0 - (F64((load<U32>((((context + stream) << 2) + 5650824u), 0u))))) / 10.0));
        minimum = __builtin_wasm_min_f32(value29, 1.0f);
        value29 = U32(value29 < 0.0f) ? 0.0f : minimum;
        value31 = U32(value29 < 1.0f) ? value29 : 1.0f;
    done1127:;
        value29 = value31 * (load<F32>(((skip << 2) + 443852u), 0u));
    done1126:;
        if (!load<U8>(frame, 0)) {
            real1 = value29;
            context = load<U32>(frame, 8);
            context = U32(S32(context) < 4) ? context : 4u;
            context = U32(S32(context) > 1) ? context : 1u;
            value29 = (F32(S32((context - 1u)))) * 0.25f;
            minimum2 = __builtin_wasm_min_f32(value29, 1.0f);
            real2 = U32(value29 < 0.0f) ? 0.0f : minimum2;
            value29 = F32(S32(context)) * 0.25f;
            minimum3 = __builtin_wasm_min_f32(value29, 1.0f);
            value29 = real1 * (owners425(real2, (U32(value29 < 0.0f) ? 0.0f : minimum3)));
        }
        store<F64>(5634640u, 0, (load<F64>(5634632u, 0) + F64(value29)));
        if (load<U8>(5634648u, 0)) goto done1121;
        word1 = 1u;
    done1122:;
        store<U8>(word0, 0, word1);
    done1121:;
        recordwriters2474(5634544u);
    }
    store<U32>(((U32(load<U8>(frame, 2)) << 2) + 5401456u), 0u, 0u);
    goto done3;
done54:;
    stream = 0u;
    scratch9 = value3 + 4u;
    word1 = scratch9;
    if (scratch12 >= word1) {
        scratch4 = value3 + 1u;
        store<U32>(value5, 8, scratch4);
        value7 = U32(load<U8>((value3 + scratch8), 0u));
        stream = value3 + 2u;
        store<U32>(value5, 8, stream);
        scratch4 = U32(load<U8>((scratch4 + scratch8), 0u));
        value3 = value3 + 3u;
        store<U32>(value5, 8, value3);
        stream = U32(load<U8>((stream + scratch8), 0u));
        store<U32>(value5, 8, scratch9);
        stream = ((value7 | (scratch4 << 8)) | (stream << 16)) | (U32(load<U8>((value3 + scratch8), 0u)) << 24);
    }
    if (skip) goto done3;
    context = load<U32>(context, 1388);
    store<U32>((context + 25040u), 0u, U32(__builtin_rotateleft32(stream, 15u)));
    if (load<U8>((context + 25044u), 0u)) goto done3;
    store<U8>(context, 25044, 1u);
    goto done3;
done53:;
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U8>(frame, 6, 0u);
    store<U8>(frame, 4, 0u);
    store<U32>(frame, 0, 0u);
    value3 = 0u;
    scratch6 = 0u;
    scratch9 = clientmem::pushframe(16);
    store<U64>(frame, 8, 0ull);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 6, 0u);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 40, 0ull);
    value10 = load<U32>(value5, 0);
    scratch8 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
        scratch4 = load<U32>(value5, 8);
        context = scratch4 + 1u;
        store<U32>(value5, 8, context);
        stream = scratch4 + 2u;
        word0 = stream;
        if (word0 > scratch8) goto done1131;
        store<U32>(value5, 8, stream);
        context = load<S8>((context + value10), 0u);
        scratch6 = context & 127u;
        if (S32(context) >= 0) {
            context = stream;
            goto done1131;
        }
        if (stream != scratch8) goto done1132;
        context = stream;
        goto done1131;
    }
    context = load<U32>(value5, 8);
    stream = context + 1u;
    word0 = stream;
    if (word0 > scratch8) goto done1131;
    store<U32>(value5, 8, stream);
    scratch4 = load<S8>((context + value10), 0u);
    scratch6 = scratch4 & 127u;
    if (S32(scratch4) >= 0) {
        context = stream;
        goto done1131;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1131;
    }
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1137;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1137:;
    scratch6 = ((value3 & 127u) << 7) | scratch6;
    if (S32(S8(value3)) >= 0) goto done1131;
    if (context == scratch8) goto done1131;
    value3 = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1139;
    }
    store<U32>(value5, 8, scratch4);
    value3 = U32(load<U8>((context + value10), 0u));
done1139:;
    scratch6 = ((value3 & 127u) << 14) | scratch6;
    if (S32(S8(value3)) >= 0) {
        context = scratch4;
        goto done1131;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1131;
    }
    context = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = scratch4;
        goto done1143;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1143:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1131;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1131;
    }
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1131;
    }
    store<U32>(value5, 8, context);
    scratch6 = (U32(load<U8>((value3 + value10), 0u)) << 28) | scratch6;
    goto done1131;
done1132:;
    context = scratch4 + 3u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1148;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1148:;
    scratch6 = ((value3 & 127u) << 7) | scratch6;
    if (S32(S8(value3)) >= 0) goto done1131;
    if (context == scratch8) goto done1131;
    value3 = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1150;
    }
    store<U32>(value5, 8, scratch4);
    value3 = U32(load<U8>((context + value10), 0u));
done1150:;
    scratch6 = ((value3 & 127u) << 14) | scratch6;
    if (S32(S8(value3)) >= 0) {
        context = scratch4;
        goto done1131;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1131;
    }
    context = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = scratch4;
        goto done1154;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1154:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1131;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1131;
    }
    scratch4 = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1158;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((value3 + value10), 0u)) << 28;
done1158:;
    scratch6 = scratch4 | scratch6;
done1131:;
    value7 = frame + 8u;
    store<U32>(frame, 0, scratch6);
    value3 = context + 1u;
    word0 = value3;
    if (!(word0 <= scratch8)) goto branch1161;
    stream = U32(load<U8>((context + value10), 0u));
    store<U32>(value5, 12, 1u);
    if (!(!(stream & 1u))) goto branch1162;
    scratch12 = 0u;
    scratch4 = value7;
    scratch6 = 0u;
repeat1163:;
    if (!(scratch12 & 1u)) {
        scratch12 = 0u;
        store<U32>(value5, 12, 0u);
        stream = context + 1u;
        store<U32>(value5, 8, stream);
        value3 = context + 2u;
        word1 = value3;
        if (scratch8 < word1) {
            context = stream;
            goto done1164;
        }
        store<U32>(value5, 8, value3);
        stream = load<S8>((stream + value10), 0u);
        scratch12 = stream & 127u;
        if (S32(stream) >= 0) {
            context = value3;
            goto done1164;
        }
        if (value3 != scratch8) goto done1165;
        context = value3;
        goto done1164;
    }
    scratch12 = 0u;
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1164;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch12 = stream & 127u;
    if (S32(stream) >= 0) {
        context = value3;
        goto done1164;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1164;
    }
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1171;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1171:;
    scratch12 = ((stream & 127u) << 7) | scratch12;
    if (S32(S8(stream)) >= 0) goto done1164;
    if (context == scratch8) goto done1164;
    stream = 0u;
    value3 = context + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = context;
        goto done1173;
    }
    store<U32>(value5, 8, value3);
    stream = U32(load<U8>((context + value10), 0u));
done1173:;
    scratch12 = ((stream & 127u) << 14) | scratch12;
    if (S32(S8(stream)) >= 0) {
        context = value3;
        goto done1164;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1164;
    }
    context = 0u;
    stream = value3 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = value3;
        goto done1177;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((value3 + value10), 0u));
done1177:;
    scratch12 = ((context & 127u) << 21) | scratch12;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1164;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1164;
    }
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1181;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1181:;
    scratch12 = (value3 << 28) | scratch12;
    goto done1164;
done1165:;
    stream = 0u;
    context = context + 3u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1183;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1183:;
    scratch12 = ((stream & 127u) << 7) | scratch12;
    if (S32(S8(stream)) >= 0) goto done1164;
    if (context == scratch8) goto done1164;
    stream = 0u;
    value3 = context + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = context;
        goto done1185;
    }
    store<U32>(value5, 8, value3);
    stream = U32(load<U8>((context + value10), 0u));
done1185:;
    scratch12 = ((stream & 127u) << 14) | scratch12;
    if (S32(S8(stream)) >= 0) {
        context = value3;
        goto done1164;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1164;
    }
    context = 0u;
    stream = value3 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = value3;
        goto done1189;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((value3 + value10), 0u));
done1189:;
    scratch12 = ((context & 127u) << 21) | scratch12;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1164;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1164;
    }
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1193;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1193:;
    scratch12 = (value3 << 28) | scratch12;
done1164:;
    store<U32>(scratch4, 0, scratch12);
    scratch12 = 1u;
    ++scratch6;
    scratch4 = value7 + (scratch6 << 2);
    if (scratch6 != 10u) goto repeat1163;
    goto done1160;
branch1162:;
    store<U8>(frame, 6, 1u);
    store<U16>(scratch9, 8, 0u);
    store<U32>(value5, 8, value3);
    store<U32>(value5, 12, 0u);
    context = scratch8 - value3;
    word0 = context;
    if (word0 <= 1u) {
        stream = scratch9 + 8u;
        word0 = fillmemory((stream + context), 0u, (2u - context));
        word0 = copymemory(stream, (value3 + value10), context);
        word0 = stream;
        goto done1195;
    }
    context = 2u;
    word0 = value3 + value10;
done1195:;
    stream = U32(load<U16>(word0, 0));
    context = context + value3;
    store<U32>(value5, 8, context);
    store<U16>(frame, 4, stream);
branch1161:;
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        scratch4 = 0u;
        goto done1197;
    }
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + value10), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1197;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1197;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1201;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1201:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1197;
    if (context == scratch8) goto done1197;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = context;
        goto done1203;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + value10), 0u));
done1203:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1197;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1197;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = stream;
        goto done1207;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + value10), 0u));
done1207:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1197;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1197;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1211;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1211:;
    scratch4 = (stream << 28) | scratch4;
done1197:;
    store<U32>(value7, 0, scratch4);
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1213;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch6 = stream & 127u;
    if (S32(stream) >= 0) {
        context = value3;
        goto done1213;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1213;
    }
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1216;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1216:;
    scratch6 = ((stream & 127u) << 7) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1213;
    if (context == scratch8) goto done1213;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1218;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + value10), 0u));
done1218:;
    scratch6 = ((stream & 127u) << 14) | scratch6;
    if (S32(S8(stream)) >= 0) {
        context = scratch4;
        goto done1213;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1213;
    }
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = scratch4;
        goto done1222;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1222:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1213;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1213;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1226;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1226:;
    scratch6 = (scratch4 << 28) | scratch6;
done1213:;
    store<U32>(frame, 12, scratch6);
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        scratch4 = 0u;
        goto done1228;
    }
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + value10), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1228;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1228;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1232;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1232:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1228;
    if (context == scratch8) goto done1228;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = context;
        goto done1234;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + value10), 0u));
done1234:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1228;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1228;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = stream;
        goto done1238;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + value10), 0u));
done1238:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1228;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1228;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1242;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1242:;
    scratch4 = (stream << 28) | scratch4;
done1228:;
    store<U32>(frame, 16, scratch4);
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1244;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch6 = stream & 127u;
    if (S32(stream) >= 0) {
        context = value3;
        goto done1244;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1244;
    }
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1247;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1247:;
    scratch6 = ((stream & 127u) << 7) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1244;
    if (context == scratch8) goto done1244;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1249;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + value10), 0u));
done1249:;
    scratch6 = ((stream & 127u) << 14) | scratch6;
    if (S32(S8(stream)) >= 0) {
        context = scratch4;
        goto done1244;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1244;
    }
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = scratch4;
        goto done1253;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1253:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1244;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1244;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1257;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1257:;
    scratch6 = (scratch4 << 28) | scratch6;
done1244:;
    store<U32>(frame, 20, scratch6);
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        scratch4 = 0u;
        goto done1259;
    }
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + value10), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1259;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1259;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1263;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1263:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1259;
    if (context == scratch8) goto done1259;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = context;
        goto done1265;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + value10), 0u));
done1265:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1259;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1259;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = stream;
        goto done1269;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + value10), 0u));
done1269:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1259;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1259;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1273;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1273:;
    scratch4 = (stream << 28) | scratch4;
done1259:;
    store<U32>(frame, 24, scratch4);
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1275;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch6 = stream & 127u;
    if (S32(stream) >= 0) {
        context = value3;
        goto done1275;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1275;
    }
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1278;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1278:;
    scratch6 = ((stream & 127u) << 7) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1275;
    if (context == scratch8) goto done1275;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1280;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + value10), 0u));
done1280:;
    scratch6 = ((stream & 127u) << 14) | scratch6;
    if (S32(S8(stream)) >= 0) {
        context = scratch4;
        goto done1275;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1275;
    }
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = scratch4;
        goto done1284;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1284:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1275;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1275;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1288;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1288:;
    scratch6 = (scratch4 << 28) | scratch6;
done1275:;
    store<U32>(frame, 28, scratch6);
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        scratch4 = 0u;
        goto done1290;
    }
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + value10), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1290;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1290;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1294;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1294:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1290;
    if (context == scratch8) goto done1290;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = context;
        goto done1296;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + value10), 0u));
done1296:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1290;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1290;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = stream;
        goto done1300;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + value10), 0u));
done1300:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1290;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1290;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1304;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1304:;
    scratch4 = (stream << 28) | scratch4;
done1290:;
    store<U32>(frame, 32, scratch4);
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1306;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch6 = stream & 127u;
    if (S32(stream) >= 0) {
        context = value3;
        goto done1306;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1306;
    }
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1309;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1309:;
    scratch6 = ((stream & 127u) << 7) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1306;
    if (context == scratch8) goto done1306;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1311;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + value10), 0u));
done1311:;
    scratch6 = ((stream & 127u) << 14) | scratch6;
    if (S32(S8(stream)) >= 0) {
        context = scratch4;
        goto done1306;
    }
    if (scratch4 == scratch8) {
        context = scratch4;
        goto done1306;
    }
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = scratch4;
        goto done1315;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1315:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1306;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1306;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1319;
    }
    store<U32>(value5, 8, context);
    scratch4 = U32(load<U8>((stream + value10), 0u)) << 28;
done1319:;
    scratch6 = scratch4 | scratch6;
done1306:;
    store<U32>(frame, 36, scratch6);
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        scratch4 = 0u;
        goto done1321;
    }
    store<U32>(value5, 8, stream);
    value3 = load<S8>((context + value10), 0u);
    scratch4 = value3 & 127u;
    if (S32(value3) >= 0) {
        context = stream;
        goto done1321;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1321;
    }
    value3 = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = stream;
        goto done1325;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + value10), 0u));
done1325:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1321;
    if (context == scratch8) goto done1321;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = context;
        goto done1327;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + value10), 0u));
done1327:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) {
        context = stream;
        goto done1321;
    }
    if (stream == scratch8) {
        context = stream;
        goto done1321;
    }
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch8 < word1) {
        value3 = stream;
        goto done1331;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + value10), 0u));
done1331:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) {
        context = value3;
        goto done1321;
    }
    if (value3 == scratch8) {
        context = value3;
        goto done1321;
    }
    stream = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1335;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u)) << 28;
done1335:;
    scratch4 = stream | scratch4;
done1321:;
    store<U32>(frame, 40, scratch4);
    value3 = context + 1u;
    word0 = value3;
    if (word0 > scratch8) goto done1337;
    store<U32>(value5, 8, value3);
    stream = load<S8>((context + value10), 0u);
    scratch6 = stream & 127u;
    if (S32(stream) >= 0) goto done1337;
    if (value3 == scratch8) goto done1337;
    stream = 0u;
    context = context + 2u;
    word1 = context;
    if (scratch8 < word1) {
        context = value3;
        goto done1338;
    }
    store<U32>(value5, 8, context);
    stream = U32(load<U8>((value3 + value10), 0u));
done1338:;
    scratch6 = ((stream & 127u) << 7) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1337;
    if (context == scratch8) goto done1337;
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (scratch8 < word1) {
        scratch4 = context;
        goto done1340;
    }
    store<U32>(value5, 8, scratch4);
    stream = U32(load<U8>((context + value10), 0u));
done1340:;
    scratch6 = ((stream & 127u) << 14) | scratch6;
    if (S32(S8(stream)) >= 0) goto done1337;
    if (scratch4 == scratch8) goto done1337;
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (scratch8 < word1) {
        stream = scratch4;
        goto done1342;
    }
    store<U32>(value5, 8, stream);
    context = U32(load<U8>((scratch4 + value10), 0u));
done1342:;
    scratch6 = ((context & 127u) << 21) | scratch6;
    if (S32(S8(context)) >= 0) goto done1337;
    if (stream == scratch8) goto done1337;
    context = stream + 1u;
    word1 = context;
    if (scratch8 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((stream + value10), 0u)) << 28;
        goto done1344;
    }
    word0 = 0u;
done1344:;
    scratch6 = word0 | scratch6;
done1337:;
    store<U32>(frame, 44, scratch6);
done1160:;
    clientmem::popframe(scratch9, 16);
    if (skip) goto done3;
    skip = 0u;
    scratch4 = load<U32>(frame, 0);
    value25 = U64(scratch4) * 3432918353ull;
    value25 = (value25 >> (32ull & 63)) ^ value25;
    value27 = (value25 & 127ull) * 72340172838076673ull;
    context = U32(value25) >> 7;
    value3 = load<U32>(5401436u, 0);
    stream = load<U32>(5401432u, 0);
    value5 = load<U32>(5401444u, 0);
repeat1346:;
    value7 = context & value5;
    value28 = load<U64>((stream + value7), 0u);
    value25 = value28 ^ value27;
    value26 = ((value25 ^ 18446744073709551615ull) & (value25 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value26)) {
        do {
            context = ((U32(U64(__builtin_ctzg(value26, 64))) >> 3) + value7) & value5;
            scratch9 = value3 + (context * 88u);
            word0 = scratch9;
            if (load<U32>(word0, 0) == scratch4) goto done1347;
            value26 = (value26 - 1ull) & value26;
            wide0 = value26;
        } while (wide0 != 0ull);
    }
    word0 = ((value28 & ((value28 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done1345;
    skip = skip + 8u;
    context = skip + value7;
    goto repeat1346;
done1347:;
    if (context == value5) goto done1345;
    store<U64>(scratch9, 8, load<U64>(frame, 0));
    store<U64>(scratch9, 16, load<U64>(frame, 8));
    store<U64>(scratch9, 24, load<U64>(frame, 16));
    store<U64>(scratch9, 32, load<U64>(frame, 24));
    store<U64>(scratch9, 40, load<U64>(frame, 32));
    store<U64>(scratch9, 48, load<U64>(frame, 40));
    if (load<U8>(scratch9, 56)) goto done1345;
    store<U8>(scratch9, 56, 1u);
done1345:;
    goto done3;
done52:;
    store<U32>(frame, 12, 0u);
    if (!load<U32>(value5, 12)) {
        stream = load<U32>(value5, 8);
        goto done1350;
    }
    store<U32>(value5, 12, 0u);
    stream = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, stream);
done1350:;
    word0 = frame;
    value3 = stream + 4u;
    word1 = value3;
    value7 = load<U32>(value5, 4);
    word2 = value7;
    if (word1 > word2) {
        scratch4 = value3;
        value3 = stream;
        real1 = 0.0f;
        goto done1352;
    }
    word1 = load<U32>(value5, 0) + stream;
    value30 = load<F32>(word1, 0);
    store<U32>(value5, 8, value3);
    scratch4 = stream + 8u;
    magnitude8 = __builtin_fabsf(value30);
    word4 = magnitude8 >= __builtin_inff();
    word3 = magnitude8 < 1.1754944e-38f;
    real1 = word3 ? 0.0f : (U32(value30 == value30) ? (word4 ? 0.0f : value30) : 0.0f);
done1352:;
    store<F32>(word0, 0, real1);
    if (scratch4 > value7) {
        stream = scratch4;
        scratch4 = value3;
        goto done1354;
    }
    word0 = load<U32>(value5, 0) + value3;
    value30 = load<F32>(word0, 0);
    store<U32>(value5, 8, scratch4);
    magnitude9 = __builtin_fabsf(value30);
    word3 = magnitude9 >= __builtin_inff();
    word2 = magnitude9 < 1.1754944e-38f;
    value31 = word2 ? 0.0f : (U32(value30 == value30) ? (word3 ? 0.0f : value30) : 0.0f);
    stream = scratch4 + 4u;
done1354:;
    store<F32>(frame, 4, value31);
    word0 = frame;
    if (stream > value7) {
        value3 = stream;
        stream = scratch4;
        real1 = 0.0f;
        goto done1356;
    }
    word1 = load<U32>(value5, 0) + scratch4;
    value30 = load<F32>(word1, 0);
    store<U32>(value5, 8, stream);
    value3 = stream + 4u;
    magnitude10 = __builtin_fabsf(value30);
    word4 = magnitude10 >= __builtin_inff();
    word3 = magnitude10 < 1.1754944e-38f;
    real1 = word3 ? 0.0f : (U32(value30 == value30) ? (word4 ? 0.0f : value30) : 0.0f);
done1356:;
    store<F32>(word0, 8, real1);
    word0 = frame;
    if (value3 <= value7) {
        word1 = load<U32>(value5, 0) + stream;
        value30 = load<F32>(word1, 0);
        store<U32>(value5, 8, value3);
        magnitude11 = __builtin_fabsf(value30);
        word4 = magnitude11 >= __builtin_inff();
        word3 = magnitude11 < 1.1754944e-38f;
        real1 = word3 ? 0.0f : (U32(value30 == value30) ? (word4 ? 0.0f : value30) : 0.0f);
        goto done1358;
    }
    real1 = 0.0f;
done1358:;
    store<F32>(word0, 12, real1);
    if (skip) goto done3;
    value3 = load<U32>(context, 1388) + 24936u;
    scratch12 = clientmem::pushframe(880);
    value39 = clockms();
    store<U8>(scratch12, 846, 0u);
    store<U32>(scratch12, 816, (scratch12 + 752u));
    value5 = scratch12 + 740u;
    store<U32>(value5, 0, (scratch12 + 708u));
    value7 = scratch12 + 696u;
    scratch6 = scratch12 + 440u;
    store<U32>(value7, 0, scratch6);
    store<U16>(scratch12, 844, 0u);
    store<U32>(scratch12, 840, 4294967295u);
    store<U16>(scratch12, 828, 0u);
    store<U64>(scratch12, 820, 137438953472ull);
    store<U64>(scratch12, 744, 274877906944ull);
    store<U64>(scratch12, 700, 274877906944ull);
    store<U8>(scratch12, 864, 0u);
    store<U8>(scratch12, 860, 0u);
    store<U8>(scratch12, 856, 0u);
    store<U8>(scratch12, 848, 0u);
    store<U64>(scratch12, 832, 4ull);
    store<F64>(scratch12, 432, value39);
    value38 = load<F32>(frame, 8);
    value35 = load<F32>(frame, 12);
    value36 = load<F32>(frame, 0);
    value37 = load<F32>(frame, 4);
    store<U32>(scratch12, 840, 0u);
    store<F32>(scratch12, 4, value37);
    store<F32>(scratch12, 0, value36);
    browserhooks395(value7, scratch12);
    store<U8>(scratch12, 879, 0u);
    browserhooks380(value5, (scratch12 + 879u));
    value39 = F64(value36) - F64(value38);
    decimal0 = value39 * value39;
    value39 = F64(value37) - F64(value35);
    value39 = (__builtin_sqrt((decimal0 + (value39 * value39)))) / 70.0;
    decimal0 = value39;
    if (__builtin_fabs(decimal0) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value39);
        goto done1359;
    }
    word0 = 2147483648u;
done1359:;
    scratch4 = word0;
    if (((U32(load<U8>(scratch12, 844)) - 1u) & 255u) <= 1u) {
        store<U8>(scratch12, 844, 0u);
    }
    store<U32>(scratch12, 832, 4u);
    if (load<U8>(scratch12, 856)) {
        stream = load<U32>(scratch12, 848);
        word0 = stream;
        if (!word0) goto done1363;
        context = load<U32>(stream, 0);
        store<U32>(stream, 0, (context - 1u));
        if (context != 1u) goto done1363;
        indirect371((stream + 4u));
        freeblock(stream);
    done1363:;
        store<U8>(scratch12, 856, 0u);
    }
    if (load<U8>(scratch12, 864)) {
        context = load<U32>(scratch12, 860);
        word0 = context;
        if (word0 != 4294967295u) {
            releasepathid(context);
            store<U32>(scratch12, 860, 4294967295u);
        }
        store<U8>(scratch12, 864, 0u);
    }
    if (scratch4 != 4294967295u) {
        value34 = value35 - value37;
        value33 = value38 - value36;
        value32 = F32((scratch4 + 3u));
        context = 0u;
        do {
            stream = context + 1u;
            value31 = F32(stream) / value32;
            value30 = owners425(0.0f, 1.0f) * 30.0f;
            value29 = F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586));
            store<F32>(scratch12, 4, ((value37 + (value34 * value31)) + (value30 * sinef(value29))));
            store<F32>(scratch12, 0, ((value36 + (value33 * value31)) + (value30 * cosinef(value29))));
            recordwriters387(scratch6);
            browserhooks395(value7, scratch12);
            store<U8>(scratch12, 879, 1u);
            browserhooks380(value5, (scratch12 + 879u));
            store<U32>(scratch12, 836, (load<U32>(scratch12, 836) | 1u));
            if (load<U8>(scratch12, 856)) {
                scratch9 = load<U32>(scratch12, 848);
                word0 = scratch9;
                if (!word0) goto done1369;
                skip = load<U32>(scratch9, 0);
                store<U32>(scratch9, 0, (skip - 1u));
                if (skip != 1u) goto done1369;
                indirect371((scratch9 + 4u));
                freeblock(scratch9);
            done1369:;
                store<U8>(scratch12, 856, 0u);
            }
            if (load<U8>(scratch12, 864)) {
                skip = load<U32>(scratch12, 860);
                word0 = skip;
                if (word0 != 4294967295u) {
                    releasepathid(skip);
                    store<U32>(scratch12, 860, 4294967295u);
                }
                store<U8>(scratch12, 864, 0u);
            }
            skip = U32(context == scratch4);
            context = stream;
        } while (!skip);
    }
    store<F32>(scratch12, 4, value35);
    store<F32>(scratch12, 0, value38);
    recordwriters387(scratch6);
    browserhooks395(value7, scratch12);
    store<U8>(scratch12, 879, 1u);
    browserhooks380(value5, (scratch12 + 879u));
    store<U32>(scratch12, 836, (load<U32>(scratch12, 836) | 1u));
    if (load<U8>(scratch12, 856)) {
        stream = load<U32>(scratch12, 848);
        word0 = stream;
        if (!word0) goto done1373;
        context = load<U32>(stream, 0);
        store<U32>(stream, 0, (context - 1u));
        if (context != 1u) goto done1373;
        indirect371((stream + 4u));
        freeblock(stream);
    done1373:;
        store<U8>(scratch12, 856, 0u);
    }
    if (load<U8>(scratch12, 864)) {
        context = load<U32>(scratch12, 860);
        word0 = context;
        if (word0 != 4294967295u) {
            releasepathid(context);
            store<U32>(scratch12, 860, 4294967295u);
        }
        store<U8>(scratch12, 864, 0u);
    }
    browserhooks403(scratch12, scratch6, 2.5f, 1u, 0u, 30.0f);
    word0 = owners516(scratch6, scratch12);
    if (!load<U8>(scratch12, 424)) goto done1376;
    context = load<U32>(scratch12, 420);
    word0 = context;
    if (word0 == 4294967295u) goto done1376;
    releasepathid(context);
    store<U32>(scratch12, 420, 4294967295u);
done1376:;
    if (!load<U8>(scratch12, 416)) goto done1377;
    stream = load<U32>(scratch12, 408);
    word0 = stream;
    if (!word0) goto done1377;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done1377;
    indirect371((stream + 4u));
    freeblock(stream);
done1377:;
    if (!(U32(load<U8>(scratch12, 384)) & 1u)) goto done1378;
    context = load<U32>(scratch12, 376);
    word0 = context;
    if (!word0) goto done1378;
    freeblock(context);
done1378:;
    if (!(U32(load<U8>(scratch12, 308)) & 1u)) goto done1379;
    context = load<U32>(scratch12, 300);
    word0 = context;
    if (!word0) goto done1379;
    freeblock(context);
done1379:;
    if (!(U32(load<U8>(scratch12, 264)) & 1u)) goto done1380;
    context = load<U32>(scratch12, 256);
    word0 = context;
    if (!word0) goto done1380;
    freeblock(context);
done1380:;
    owners2357((value3 + 164u), (scratch12 + 432u));
    if (!load<U8>(scratch12, 864)) goto done1381;
    context = load<U32>(scratch12, 860);
    word0 = context;
    if (word0 == 4294967295u) goto done1381;
    releasepathid(context);
    store<U32>(scratch12, 860, 4294967295u);
done1381:;
    if (!load<U8>(scratch12, 856)) goto done1382;
    stream = load<U32>(scratch12, 848);
    word0 = stream;
    if (!word0) goto done1382;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done1382;
    indirect371((stream + 4u));
    freeblock(stream);
done1382:;
    if (!(U32(load<U8>(scratch12, 824)) & 1u)) goto done1383;
    context = load<U32>(scratch12, 816);
    word0 = context;
    if (!word0) goto done1383;
    freeblock(context);
done1383:;
    if (!(U32(load<U8>(scratch12, 748)) & 1u)) goto done1384;
    context = load<U32>(scratch12, 740);
    word0 = context;
    if (!word0) goto done1384;
    freeblock(context);
done1384:;
    if (!(U32(load<U8>(scratch12, 704)) & 1u)) goto done1385;
    context = load<U32>(scratch12, 696);
    word0 = context;
    if (!word0) goto done1385;
    freeblock(context);
done1385:;
    clientmem::popframe(scratch12, 880);
    goto done3;
done51:;
    if (skip) goto done3;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U32>(5471216u, 0)) {
        owners1581(load<U32>(5471208u, 0));
    }
    store<U32>(5471212u, 0, 4432160u);
    store<U32>(5471208u, 0, 4432160u);
    store<U32>(5471216u, 0, 0u);
    goto done3;
done50:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    scratch12 = load<U32>(frame, 8);
    if (!(!skip)) goto branch1388;
    context = load<U32>(frame, 0);
    scratch8 = clientmem::pushframe(10704);
    store<U64>(scratch8, 5152, 0ull);
    store<U32>(scratch8, 5148, context);
    store<U32>(scratch8, 5144, scratch12);
    store<U8>((scratch8 + 5136u), 0u, 0u);
    store<U8>((scratch8 + 5104u), 0u, 0u);
    store<U8>(scratch8, 32, 0u);
    store<U8>(scratch8, 5120, 0u);
    store<U64>(scratch8, 5112, 0ull);
    store<U8>(scratch8, 16, 0u);
    store<U8>(scratch8, 12, 0u);
    store<U8>(scratch8, 0, 0u);
    word0 = fillmemory((scratch8 + 40u), 0u, 5061u);
    browserhooks971((scratch8 + 5144u), scratch8);
    context = load<U32>(scratch8, 5152);
    value3 = context + 1u;
    word0 = value3;
    skip = load<U32>(scratch8, 5148);
    word1 = skip;
    if (word0 > word1) goto done1392;
    value7 = load<U32>(scratch8, 5144);
    scratch4 = U32(load<U8>((value7 + context), 0u));
    stream = load<U32>(scratch8, 5156);
    value5 = stream + 1u;
    store<U32>(scratch8, 5156, value5);
    scratch4 = scratch4 & (1u << (stream & 31));
    if (value5 == 8u) {
        store<U32>(scratch8, 5152, value3);
        value5 = 0u;
        store<U32>(scratch8, 5156, 0u);
        if (!(scratch4 & 255u)) {
            context = value3;
            goto done1392;
        }
        stream = context + 2u;
        context = value3;
        goto done1393;
    }
    stream = value3;
    if (!(scratch4 & 255u)) goto done1392;
done1393:;
    store<U8>(scratch8, 24, 0u);
    store<U8>(scratch8, 32, 1u);
    store<U8>(scratch8, 16, 0u);
    if (stream > skip) goto done1391;
    scratch4 = U32(load<U8>((context + value7), 0u));
    value3 = value5 + 1u;
    store<U32>(scratch8, 5156, value3);
    scratch4 = scratch4 & (1u << (value5 & 31));
    if (value3 == 8u) {
        store<U32>(scratch8, 5152, stream);
        value3 = 0u;
        store<U32>(scratch8, 5156, 0u);
        if (!(scratch4 & 255u)) goto done1389;
        store<U8>(scratch8, 24, 1u);
        store<U64>(scratch8, 16, 0ull);
        goto done1397;
    }
    if (!(scratch4 & 255u)) {
        stream = context;
        goto done1389;
    }
    store<U8>(scratch8, 24, 1u);
    store<U64>(scratch8, 16, 0ull);
    if (!value3) {
        stream = context;
        goto done1397;
    }
    store<U32>(scratch8, 5152, stream);
    store<U32>(scratch8, 5156, 0u);
    context = context + 2u;
    word0 = context;
    if (word0 > skip) goto done1396;
    store<U32>(scratch8, 5152, context);
    stream = load<S8>((stream + value7), 0u);
    value25 = U64((stream & 127u));
    if (S32(stream) >= 0) {
        stream = context;
        goto done1396;
    }
    if (context == skip) {
        stream = context;
        goto done1396;
    }
    value26 = 7ull;
    stream = context;
    do {
        context = 0u;
        value3 = stream + 1u;
        word1 = value3;
        if (skip >= word1) {
            store<U32>(scratch8, 5152, value3);
            context = U32(load<U8>((stream + value7), 0u));
            stream = value3;
        }
        value25 = ((U64(context) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(context)) >= 0) goto done1396;
        if (value26 > 56ull) goto done1396;
        value26 = value26 + 7ull;
    } while (stream != skip);
    goto done1396;
done1397:;
    do {
        context = 0u;
        value3 = stream + 1u;
        word1 = value3;
        if (skip >= word1) {
            store<U32>(scratch8, 5152, value3);
            context = U32(load<U8>((stream + value7), 0u));
            stream = value3;
        }
        value25 = ((U64(context) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(context)) >= 0) goto done1396;
        if (value26 > 56ull) goto done1396;
        value26 = value26 + 7ull;
    } while (stream != skip);
done1396:;
    store<U64>(scratch8, 16, value25);
    goto done1390;
done1392:;
    if (!load<U8>(scratch8, 32)) goto done1391;
    store<U8>(scratch8, 32, 0u);
done1391:;
    stream = context;
done1390:;
    value3 = load<U32>(scratch8, 5156);
done1389:;
    scratch4 = load<U32>(scratch8, 5144);
    if (!value3) {
        value26 = 0ull;
        value25 = 0ull;
        do {
            context = 0u;
            value3 = stream + 1u;
            word1 = value3;
            if (skip >= word1) {
                store<U32>(scratch8, 5152, value3);
                context = U32(load<U8>((stream + scratch4), 0u));
                stream = value3;
            }
            value25 = ((U64(context) & 127ull) << (value26 & 63)) | value25;
            if (S32(S8(context)) >= 0) goto done1407;
            if (value26 > 56ull) goto done1407;
            value26 = value26 + 7ull;
        } while (stream != skip);
        goto done1407;
    }
    store<U32>(scratch8, 5156, 0u);
    context = stream + 1u;
    store<U32>(scratch8, 5152, context);
    value25 = 0ull;
    stream = stream + 2u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1407;
    }
    store<U32>(scratch8, 5152, stream);
    context = load<S8>((context + scratch4), 0u);
    value25 = U64((context & 127u));
    if (S32(context) >= 0) goto done1407;
    if (stream == skip) goto done1407;
    value26 = 7ull;
    do {
        context = 0u;
        value3 = stream + 1u;
        word1 = value3;
        if (skip >= word1) {
            store<U32>(scratch8, 5152, value3);
            context = U32(load<U8>((stream + scratch4), 0u));
            stream = value3;
        }
        value25 = ((U64(context) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(context)) >= 0) goto done1407;
        if (value26 > 56ull) goto done1407;
        value26 = value26 + 7ull;
    } while (stream != skip);
done1407:;
    value26 = 0ull;
    store<U64>(scratch8, 40, ((0ull - (value25 & 1ull)) ^ (value25 >> (1ull & 63))));
    value25 = 0ull;
    do {
        context = 0u;
        value3 = stream + 1u;
        word1 = value3;
        if (skip >= word1) {
            store<U32>(scratch8, 5152, value3);
            context = U32(load<U8>((stream + scratch4), 0u));
            stream = value3;
        }
        value25 = ((U64(context) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(context)) >= 0) goto done1416;
        if (value26 > 56ull) goto done1416;
        value26 = value26 + 7ull;
    } while (stream != skip);
done1416:;
    store<U64>(scratch8, 48, ((0ull - (value25 & 1ull)) ^ (value25 >> (1ull & 63))));
    if (stream == skip) {
        value3 = 0u;
        stream = skip;
        goto done1417;
    }
    value5 = scratch8 + 56u;
    value3 = 0u;
    value7 = 0u;
repeat1419:;
    scratch9 = load<U32>(scratch8, 5144);
    if (value3) {
        store<U32>(scratch8, 5156, 0u);
        value3 = 1u;
        scratch4 = stream + 1u;
        store<U32>(scratch8, 5152, scratch4);
        context = stream + 2u;
        word0 = context;
        if (word0 > skip) goto done1420;
        store<U32>(scratch8, 5152, context);
        scratch4 = load<S8>((scratch4 + scratch9), 0u);
        value3 = scratch4 & 127u;
        if (S32(scratch4) >= 0) goto done1421;
        if (context == skip) goto done1421;
        scratch6 = 0u;
        stream = stream + 3u;
        word0 = stream;
        if (word0 <= skip) goto done1423;
        stream = context;
        goto done1422;
    }
    value3 = 1u;
    context = stream + 1u;
    word0 = context;
    if (word0 > skip) goto done1420;
    store<U32>(scratch8, 5152, context);
    scratch4 = load<S8>((stream + scratch9), 0u);
    value3 = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1421;
    if (context == skip) goto done1421;
    scratch6 = 0u;
    stream = stream + 2u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1425;
    }
    store<U32>(scratch8, 5152, stream);
    scratch6 = U32(load<U8>((context + scratch9), 0u));
done1425:;
    value3 = ((scratch6 & 127u) << 7) | value3;
    if (S32(S8(scratch6)) >= 0) {
        context = stream;
        goto done1421;
    }
    if (stream == skip) {
        context = stream;
        goto done1421;
    }
    scratch6 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1429;
    }
    store<U32>(scratch8, 5152, context);
    scratch6 = U32(load<U8>((stream + scratch9), 0u));
done1429:;
    value3 = ((scratch6 & 127u) << 14) | value3;
    if (S32(S8(scratch6)) >= 0) goto done1421;
    if (context == skip) goto done1421;
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1431;
    }
    store<U32>(scratch8, 5152, stream);
    scratch6 = U32(load<U8>((context + scratch9), 0u));
done1431:;
    value3 = ((scratch6 & 127u) << 21) | value3;
    if (S32(S8(scratch6)) >= 0) {
        context = stream;
        goto done1421;
    }
    if (stream == skip) {
        context = stream;
        goto done1421;
    }
    scratch6 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1435;
    }
    store<U32>(scratch8, 5152, context);
    scratch6 = U32(load<U8>((stream + scratch9), 0u));
done1435:;
    value3 = (scratch6 << 28) | value3;
    goto done1421;
done1423:;
    store<U32>(scratch8, 5152, stream);
    scratch6 = U32(load<U8>((context + scratch9), 0u));
done1422:;
    value3 = ((scratch6 & 127u) << 7) | value3;
    if (S32(S8(scratch6)) >= 0) {
        context = stream;
        goto done1421;
    }
    if (stream == skip) {
        context = stream;
        goto done1421;
    }
    scratch6 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1439;
    }
    store<U32>(scratch8, 5152, context);
    scratch6 = U32(load<U8>((stream + scratch9), 0u));
done1439:;
    value3 = ((scratch6 & 127u) << 14) | value3;
    if (S32(S8(scratch6)) >= 0) goto done1421;
    if (context == skip) goto done1421;
    scratch6 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1441;
    }
    store<U32>(scratch8, 5152, stream);
    scratch6 = U32(load<U8>((context + scratch9), 0u));
done1441:;
    value3 = ((scratch6 & 127u) << 21) | value3;
    if (S32(S8(scratch6)) >= 0) {
        context = stream;
        goto done1421;
    }
    if (stream == skip) {
        context = stream;
        goto done1421;
    }
    scratch6 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1445;
    }
    store<U32>(scratch8, 5152, context);
    scratch6 = U32(load<U8>((stream + scratch9), 0u));
done1445:;
    value3 = (scratch6 << 28) | value3;
done1421:;
    value3 = value3 ^ 1u;
    if (value3) goto done1420;
    value3 = 0u;
    stream = context;
    goto done1417;
done1420:;
    value7 = value3 + value7;
    store<U32>((((value7 << 2) + value5) - 4u), 0u, (recordwriters1234((scratch8 + 5144u))));
    skip = load<U32>(scratch8, 5148);
    word0 = skip;
    stream = load<U32>(scratch8, 5152);
    word1 = stream;
    value3 = load<U32>(scratch8, 5156);
    word2 = value3;
    if (word0 != U32(word1 + U32(word2 != 0u))) goto repeat1419;
done1417:;
    if (U32(stream + U32(value3 != 0u)) == skip) {
        context = stream;
        goto done1447;
    }
    scratch6 = scratch8 + 4816u;
    value10 = load<U32>(scratch8, 5144);
    value5 = value3;
    value7 = 0u;
repeat1449:;
    if (value5) {
        store<U32>(scratch8, 5156, 0u);
        context = stream + 1u;
        store<U32>(scratch8, 5152, context);
        scratch4 = stream + 2u;
        word1 = scratch4;
        if (skip < word1) {
            value3 = 0u;
            scratch4 = value7;
            value7 = scratch4 + 1u;
            goto done1450;
        }
        store<U32>(scratch8, 5152, scratch4);
        context = load<S8>((context + value10), 0u);
        value5 = context & 127u;
        value3 = 0u;
        if (S32(context) >= 0) {
            context = scratch4;
            goto done1452;
        }
        if (skip != scratch4) goto done1453;
        context = scratch4;
        goto done1452;
    }
    value5 = 1u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1451;
    }
    store<U32>(scratch8, 5152, context);
    scratch4 = load<S8>((stream + value10), 0u);
    value5 = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1452;
    if (context == skip) goto done1452;
    scratch4 = 0u;
    stream = stream + 2u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1458;
    }
    store<U32>(scratch8, 5152, stream);
    scratch4 = U32(load<U8>((context + value10), 0u));
done1458:;
    value5 = ((scratch4 & 127u) << 7) | value5;
    if (S32(S8(scratch4)) >= 0) {
        context = stream;
        goto done1452;
    }
    if (stream == skip) {
        context = stream;
        goto done1452;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1462;
    }
    store<U32>(scratch8, 5152, context);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1462:;
    value5 = ((scratch4 & 127u) << 14) | value5;
    if (S32(S8(scratch4)) >= 0) goto done1452;
    if (context == skip) goto done1452;
    scratch4 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        goto done1464;
    }
    store<U32>(scratch8, 5152, stream);
    scratch4 = U32(load<U8>((context + value10), 0u));
done1464:;
    value5 = ((scratch4 & 127u) << 21) | value5;
    if (S32(S8(scratch4)) >= 0) {
        context = stream;
        goto done1452;
    }
    if (stream == skip) {
        context = stream;
        goto done1452;
    }
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1468;
    }
    store<U32>(scratch8, 5152, context);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1468:;
    value5 = (scratch4 << 28) | value5;
    goto done1452;
done1453:;
    context = stream + 3u;
    word1 = context;
    if (skip < word1) {
        context = scratch4;
        word0 = 0u;
        goto done1470;
    }
    store<U32>(scratch8, 5152, context);
    word0 = load<U8>((scratch4 + value10), 0u);
done1470:;
    stream = word0;
    value5 = ((word0 & 127u) << 7) | value5;
    if (S32(S8(stream)) >= 0) goto done1452;
    if (context == skip) goto done1452;
    stream = context + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        word0 = 0u;
        goto done1472;
    }
    store<U32>(scratch8, 5152, stream);
    word0 = load<U8>((context + value10), 0u);
done1472:;
    context = word0;
    value5 = ((word0 & 127u) << 14) | value5;
    if (S32(S8(context)) >= 0) {
        context = stream;
        goto done1452;
    }
    if (stream == skip) {
        context = stream;
        goto done1452;
    }
    scratch4 = stream + 1u;
    word1 = scratch4;
    if (skip < word1) {
        scratch4 = stream;
        word0 = 0u;
        goto done1476;
    }
    store<U32>(scratch8, 5152, scratch4);
    word0 = load<U8>((stream + value10), 0u);
done1476:;
    context = word0;
    value5 = ((word0 & 127u) << 21) | value5;
    if (S32(S8(context)) >= 0) {
        context = scratch4;
        goto done1452;
    }
    if (skip == scratch4) {
        context = scratch4;
        goto done1452;
    }
    context = scratch4 + 1u;
    word1 = context;
    if (skip < word1) {
        context = scratch4;
        word0 = 0u;
        goto done1480;
    }
    store<U32>(scratch8, 5152, context);
    word0 = load<U8>((scratch4 + value10), 0u);
done1480:;
    value5 = (word0 << 28) | value5;
done1452:;
    value5 = value5 ^ 1u;
    word0 = value5;
    if (!word0) goto done1447;
done1451:;
    value7 = value5 + value7;
    scratch4 = value7 - 1u;
done1450:;
    value5 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = context;
        word0 = 0u;
        goto done1482;
    }
    store<U32>(scratch8, 5152, stream);
    word0 = load<U8>((context + value10), 0u);
done1482:;
    scratch9 = word0;
    context = scratch6 + (scratch4 << 1);
    store<U8>(context, 1, 1u);
    store<U8>(context, 0, scratch9);
    if (stream != skip) goto repeat1449;
    context = skip;
done1447:;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (skip < word1) {
        stream = value3;
        goto done1485;
    }
    scratch9 = load<U32>(scratch8, 5144);
    value7 = U32(load<U8>((scratch9 + context), 0u));
    stream = value3 + 1u;
    store<U32>(scratch8, 5156, stream);
    value7 = value7 & (1u << (value3 & 31));
    if (stream == 8u) {
        store<U32>(scratch8, 5152, scratch4);
        stream = 0u;
        store<U32>(scratch8, 5156, 0u);
        if (!(value7 & 255u)) {
            context = scratch4;
            goto done1485;
        }
        value3 = context + 2u;
        context = scratch4;
        goto done1487;
    }
    value3 = scratch4;
    if (!(value7 & 255u)) goto done1485;
done1487:;
    store<U8>(scratch8, 5104, 1u);
    scratch6 = 0u;
    store<U32>(scratch8, 5100, 0u);
    if (skip < value3) {
        value7 = value3;
        value3 = context;
        value5 = 0u;
        goto done1490;
    }
    value7 = U32(load<U8>((context + scratch9), 0u));
    scratch4 = stream + 1u;
    store<U32>(scratch8, 5156, scratch4);
    value5 = (value7 >> (stream & 31)) & 1u;
    if (scratch4 != 8u) {
        stream = scratch4;
        value7 = value3;
        value3 = context;
        goto done1490;
    }
    store<U32>(scratch8, 5152, value3);
    stream = 0u;
    store<U32>(scratch8, 5156, 0u);
    value7 = context + 2u;
done1490:;
    store<U8>(scratch8, 5100, value5);
    if (skip < value7) goto done1494;
    scratch4 = U32(load<U8>((value3 + scratch9), 0u));
    context = stream + 1u;
    store<U32>(scratch8, 5156, context);
    scratch6 = (scratch4 >> (stream & 31)) & 1u;
    if (context != 8u) {
        stream = context;
        goto done1494;
    }
    stream = 0u;
    store<U32>(scratch8, 5156, 0u);
    store<U32>(scratch8, 5152, value7);
    value5 = value7 + 1u;
    goto done1493;
done1494:;
    value5 = value7;
    value7 = value3;
done1493:;
    store<U8>(scratch8, 5101, scratch6);
    value3 = 0u;
    if (skip < value5) {
        context = value5;
        value5 = value7;
        scratch6 = 0u;
        goto done1496;
    }
    scratch4 = U32(load<U8>((value7 + scratch9), 0u));
    context = stream + 1u;
    store<U32>(scratch8, 5156, context);
    scratch6 = (scratch4 >> (stream & 31)) & 1u;
    if (context != 8u) {
        stream = context;
        context = value5;
        value5 = value7;
        goto done1496;
    }
    stream = 0u;
    store<U32>(scratch8, 5156, 0u);
    store<U32>(scratch8, 5152, value5);
    context = value5 + 1u;
done1496:;
    store<U8>(scratch8, 5102, scratch6);
    if (context > skip) {
        context = value5;
        goto done1499;
    }
    value3 = U32(load<U8>((value5 + scratch9), 0u));
    scratch4 = stream + 1u;
    store<U32>(scratch8, 5156, scratch4);
    value3 = (value3 >> (stream & 31)) & 1u;
    if (scratch4 != 8u) {
        context = value5;
        stream = scratch4;
        goto done1499;
    }
    store<U32>(scratch8, 5152, context);
    stream = 0u;
    store<U32>(scratch8, 5156, 0u);
done1499:;
    store<U8>((scratch8 + 5103u), 0u, value3);
    goto done1484;
done1485:;
    if (!load<U8>(scratch8, 5104)) goto done1484;
    store<U8>(scratch8, 5104, 0u);
done1484:;
    value7 = load<U32>(scratch8, 5144);
    if (!stream) {
        value26 = 0ull;
        value25 = 0ull;
        do {
            stream = 0u;
            value3 = context + 1u;
            word1 = value3;
            if (skip >= word1) {
                store<U32>(scratch8, 5152, value3);
                stream = U32(load<U8>((context + value7), 0u));
                context = value3;
            }
            value25 = ((U64(stream) & 127ull) << (value26 & 63)) | value25;
            if (S32(S8(stream)) >= 0) goto done1502;
            if (value26 > 56ull) goto done1502;
            value26 = value26 + 7ull;
        } while (context != skip);
        goto done1502;
    }
    store<U32>(scratch8, 5156, 0u);
    stream = context + 1u;
    store<U32>(scratch8, 5152, stream);
    value25 = 0ull;
    context = context + 2u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1502;
    }
    store<U32>(scratch8, 5152, context);
    stream = load<S8>((stream + value7), 0u);
    value25 = U64((stream & 127u));
    if (S32(stream) >= 0) goto done1502;
    if (context == skip) goto done1502;
    value26 = 7ull;
    do {
        stream = 0u;
        value3 = context + 1u;
        word1 = value3;
        if (skip >= word1) {
            store<U32>(scratch8, 5152, value3);
            stream = U32(load<U8>((context + value7), 0u));
            context = value3;
        }
        value25 = ((U64(stream) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(stream)) >= 0) goto done1502;
        if (value26 > 56ull) goto done1502;
        value26 = value26 + 7ull;
    } while (context != skip);
done1502:;
    store<U64>(scratch8, 5112, ((0ull - (value25 & 1ull)) ^ (value25 >> (1ull & 63))));
    stream = context + 1u;
    word0 = stream;
    if (word0 > skip) goto done1509;
    value3 = U32(load<U8>((context + value7), 0u));
    store<U32>(scratch8, 5156, 1u);
    if (!(value3 & 1u)) goto done1509;
    value5 = 0u;
    store<U32>(scratch8, 5156, 0u);
    scratch4 = context + 2u;
    word1 = scratch4;
    if (skip < word1) {
        value3 = 0u;
        goto done1510;
    }
    store<U32>(scratch8, 5152, scratch4);
    stream = load<S8>((stream + value7), 0u);
    value3 = stream & 127u;
    if (S32(stream) >= 0) {
        stream = scratch4;
        goto done1510;
    }
    if (skip == scratch4) {
        stream = scratch4;
        goto done1510;
    }
    scratch6 = 0u;
    stream = context + 3u;
    word1 = stream;
    if (skip < word1) {
        stream = scratch4;
        goto done1514;
    }
    store<U32>(scratch8, 5152, stream);
    scratch6 = U32(load<U8>((scratch4 + value7), 0u));
done1514:;
    value3 = ((scratch6 & 127u) << 7) | value3;
    if (S32(S8(scratch6)) >= 0) goto done1510;
    if (stream == skip) goto done1510;
    scratch4 = 0u;
    context = stream + 1u;
    word1 = context;
    if (skip < word1) {
        context = stream;
        goto done1516;
    }
    store<U32>(scratch8, 5152, context);
    scratch4 = U32(load<U8>((stream + value7), 0u));
done1516:;
    value3 = ((scratch4 & 127u) << 14) | value3;
    if (S32(S8(scratch4)) >= 0) {
        stream = context;
        goto done1510;
    }
    if (context == skip) {
        stream = context;
        goto done1510;
    }
    stream = 0u;
    scratch4 = context + 1u;
    word1 = scratch4;
    if (skip < word1) {
        scratch4 = context;
        goto done1520;
    }
    store<U32>(scratch8, 5152, scratch4);
    stream = U32(load<U8>((context + value7), 0u));
done1520:;
    value3 = ((stream & 127u) << 21) | value3;
    if (S32(S8(stream)) >= 0) {
        stream = scratch4;
        goto done1510;
    }
    if (skip == scratch4) {
        stream = scratch4;
        goto done1510;
    }
    context = 0u;
    stream = scratch4 + 1u;
    word1 = stream;
    if (skip < word1) {
        stream = scratch4;
        goto done1524;
    }
    store<U32>(scratch8, 5152, stream);
    context = U32(load<U8>((scratch4 + value7), 0u)) << 28;
done1524:;
    value3 = context | value3;
done1510:;
    context = skip - stream;
    value3 = U32(context < value3) ? context : value3;
    store<U32>(scratch8, 5152, (value3 + stream));
    context = stream + value7;
    if (!value3) {
        stream = 0u;
        goto done1526;
    }
    skip = 64u;
    do {
        stream = skip;
        skip = stream << 1;
    } while (stream < value3);
    value5 = allocblock(stream);
done1526:;
    context = copymemory(value5, context, value3);
    if (load<U8>(scratch8, 5136)) {
        freeblock((load<U32>((scratch8 + 5132u), 0u)));
    }
    store<U32>((scratch8 + 5132u), 0u, context);
    store<U32>((scratch8 + 5128u), 0u, stream);
    store<U64>(scratch8, 5120, 0ull);
    store<U32>((scratch8 + 5124u), 0u, value3);
    store<U8>(scratch8, 5136, 1u);
done1509:;
    if (!load<U8>(5662554u, 0)) goto done1530;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done1530;
    if (!load<U8>(scratch8, 12)) goto done1533;
    stream = load<U8>(scratch8, 11);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(5650771u, 0)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(5650760u, 0, load<U64>(scratch8, 0));
            store<U32>(5650768u, 0, load<U32>(scratch8, 8));
            goto done1533;
        }
        word1 = load<U32>(scratch8, 0);
        word2 = load<U32>(scratch8, 4);
        word0 = assigninlinetext(5650760u, word1, word2);
        goto done1533;
    }
    word1 = load<U32>(scratch8, 0);
    context = S32(context) < 0;
    word2 = load<U32>(scratch8, 4);
    word0 = assignheaptext(5650760u, (context ? word1 : scratch8), (context ? word2 : stream));
done1533:;
    if (load<U8>(scratch8, 32)) {
        store<U64>(5650776u, 0, load<U64>(scratch8, 16));
        store<U8>(5650784u, 0, U32(load<U8>(scratch8, 24)));
    }
    stream = 0u;
    wide1 = load<U64>(5650800u, 0);
    store<U64>(5650800u, 0, (wide1 + load<U64>(scratch8, 40)));
    wide0 = load<U64>(scratch8, 48);
    mathusers2544((wide0 + load<U64>(5650808u, 0)));
    scratch4 = scratch8 + 56u;
repeat1537:;
    value3 = stream << 2;
    context = value3 + 5650824u;
    word1 = load<U32>(context, 0);
    store<U32>(context, 0, (word1 + (load<U32>((value3 + scratch4), 0u))));
    skip = value3 | 4u;
    context = skip + 5650824u;
    word1 = load<U32>(context, 0);
    store<U32>(context, 0, (word1 + (load<U32>((skip + scratch4), 0u))));
    context = stream | 2u;
    word0 = context;
    if (word0 != 1190u) {
        skip = context << 2;
        context = skip + 5650824u;
        word1 = load<U32>(context, 0);
        store<U32>(context, 0, (word1 + (load<U32>((skip + scratch4), 0u))));
        skip = value3 | 12u;
        context = skip + 5650824u;
        word1 = load<U32>(context, 0);
        store<U32>(context, 0, (word1 + (load<U32>((skip + scratch4), 0u))));
        stream = stream + 4u;
        goto repeat1537;
    }
    value3 = scratch8 + 4816u;
    stream = 0u;
    do {
        context = value3 + (stream << 1);
        word0 = context;
        if (load<U8>(word0, 1)) {
            store<U8>((stream + 5662400u), 0u, U32(load<U8>(context, 0)));
        }
        skip = stream | 1u;
        context = value3 + (skip << 1);
        word0 = context;
        if (load<U8>(word0, 1)) {
            store<U8>((skip + 5662400u), 0u, U32(load<U8>(context, 0)));
        }
        stream = stream + 2u;
        word0 = stream;
    } while (word0 != 142u);
    if (load<U8>(scratch8, 5104)) {
        store<U32>(5662360u, 0, load<U32>(scratch8, 5100));
    }
    context = 0u;
    wide1 = load<U64>(5650816u, 0);
    store<U64>(5650816u, 0, (wide1 + load<U64>(scratch8, 5112)));
    if (!load<U8>(scratch8, 5136)) goto done1543;
    store<U64>(scratch8, 5168, 0ull);
    store<U32>(scratch8, 5160, (load<U32>((scratch8 + 5132u), 0u)));
    stream = load<U32>((scratch8 + 5124u), 0u);
    store<U32>(scratch8, 5164, stream);
    if (!stream) goto done1543;
    value7 = scratch8 + 5184u;
    skip = 0u;
    value5 = 0u;
repeat1544:;
    scratch9 = load<U32>(scratch8, 5160);
    if (skip) {
        store<U32>(scratch8, 5172, 0u);
        value3 = 1u;
        scratch4 = context + 1u;
        store<U32>(scratch8, 5168, scratch4);
        skip = context + 2u;
        word1 = skip;
        if (stream < word1) {
            skip = scratch4;
            goto done1545;
        }
        store<U32>(scratch8, 5168, skip);
        scratch4 = load<S8>((scratch4 + scratch9), 0u);
        value3 = scratch4 & 127u;
        if (S32(scratch4) >= 0) goto done1546;
        if (stream == skip) goto done1546;
        scratch4 = 0u;
        context = context + 3u;
        word0 = context;
        if (word0 <= stream) goto done1548;
        context = skip;
        goto done1547;
    }
    value3 = 1u;
    skip = context + 1u;
    word1 = skip;
    if (stream < word1) {
        skip = context;
        goto done1545;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = load<S8>((context + scratch9), 0u);
    value3 = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1546;
    if (stream == skip) goto done1546;
    scratch4 = 0u;
    context = context + 2u;
    word1 = context;
    if (stream < word1) {
        context = skip;
        goto done1552;
    }
    store<U32>(scratch8, 5168, context);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1552:;
    value3 = ((scratch4 & 127u) << 7) | value3;
    if (S32(S8(scratch4)) >= 0) {
        skip = context;
        goto done1546;
    }
    if (context == stream) {
        skip = context;
        goto done1546;
    }
    scratch4 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (stream < word1) {
        skip = context;
        goto done1556;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((context + scratch9), 0u));
done1556:;
    value3 = ((scratch4 & 127u) << 14) | value3;
    if (S32(S8(scratch4)) >= 0) goto done1546;
    if (stream == skip) goto done1546;
    scratch4 = 0u;
    context = skip + 1u;
    word1 = context;
    if (stream < word1) {
        context = skip;
        goto done1558;
    }
    store<U32>(scratch8, 5168, context);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1558:;
    value3 = ((scratch4 & 127u) << 21) | value3;
    if (S32(S8(scratch4)) >= 0) {
        skip = context;
        goto done1546;
    }
    if (context == stream) {
        skip = context;
        goto done1546;
    }
    scratch4 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (stream < word1) {
        skip = context;
        goto done1562;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((context + scratch9), 0u));
done1562:;
    value3 = (scratch4 << 28) | value3;
    goto done1546;
done1548:;
    store<U32>(scratch8, 5168, context);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1547:;
    value3 = ((scratch4 & 127u) << 7) | value3;
    if (S32(S8(scratch4)) >= 0) {
        skip = context;
        goto done1546;
    }
    if (context == stream) {
        skip = context;
        goto done1546;
    }
    scratch4 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (stream < word1) {
        skip = context;
        goto done1566;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((context + scratch9), 0u));
done1566:;
    value3 = ((scratch4 & 127u) << 14) | value3;
    if (S32(S8(scratch4)) >= 0) goto done1546;
    if (stream == skip) goto done1546;
    scratch4 = 0u;
    context = skip + 1u;
    word1 = context;
    if (stream < word1) {
        context = skip;
        goto done1568;
    }
    store<U32>(scratch8, 5168, context);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1568:;
    value3 = ((scratch4 & 127u) << 21) | value3;
    if (S32(S8(scratch4)) >= 0) {
        skip = context;
        goto done1546;
    }
    if (context == stream) {
        skip = context;
        goto done1546;
    }
    scratch4 = 0u;
    skip = context + 1u;
    word1 = skip;
    if (stream < word1) {
        skip = context;
        goto done1572;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((context + scratch9), 0u));
done1572:;
    value3 = (scratch4 << 28) | value3;
done1546:;
    value3 = value3 ^ 1u;
    word0 = value3;
    if (!word0) goto done1543;
done1545:;
    value5 = value3 + value5;
    switch ((value5 - 1u)) {
        case 0: goto done1589;
        case 1: goto done1588;
        case 2: goto done1587;
        case 3: goto done1574;
        case 4: goto done1586;
        case 5: goto done1585;
        case 6: goto done1584;
        case 7: goto done1583;
        case 8: goto done1582;
        case 9: goto done1581;
        case 10: goto done1580;
        case 11: goto done1579;
        case 12: goto done1578;
        case 13: goto done1577;
        case 14: goto done1576;
        case 15: goto done1575;
        default: goto done1574;
    }
done1589:;
    store<U64>(scratch8, 5182, 0ull);
    store<U64>(scratch8, 5176, 0ull);
    stream = stream - skip;
    word0 = stream;
    if (word0 <= 13u) {
        context = scratch8 + 5176u;
        word0 = fillmemory((context + stream), 0u, (14u - stream));
        word0 = copymemory(context, (skip + scratch9), stream);
        goto done1590;
    }
    context = skip + scratch9;
    store<U64>(scratch8, 5176, load<U64>(context, 0));
    store<U64>(scratch8, 5182, load<U64>(context, 6));
    stream = 14u;
done1590:;
    store<U64>(5655584u, 0, load<U64>(scratch8, 5176));
    store<U64>(5655590u, 0, load<U64>(scratch8, 5182));
    store<U32>(scratch8, 5168, (stream + skip));
    goto done1574;
done1588:;
    context = scratch8 + 5176u;
    buffers2543(context, (scratch8 + 5160u));
    word0 = copymemory(5655600u, context, 5528u);
    goto done1574;
done1587:;
    if ((skip + 1u) > stream) goto done1592;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1592;
    store<U8>(5661137u, 0, 1u);
    goto done1574;
done1592:;
    if (!load<U8>(5661137u, 0)) goto done1574;
    store<U8>(5661137u, 0, 0u);
    goto done1574;
done1586:;
    recordwriters2542((scratch8 + 5176u), (scratch8 + 5160u));
    store<U64>(5661152u, 0, load<U64>(value7, 0));
    store<U64>(5661144u, 0, load<U64>(scratch8, 5176));
    goto done1574;
done1585:;
    store<U16>(scratch8, 5176, 0u);
    word0 = 5661164u;
    stream = stream - skip;
    word1 = stream;
    if (word1 <= 1u) {
        context = scratch8 + 5176u;
        word1 = fillmemory((context + stream), 0u, (2u - stream));
        word1 = copymemory(context, (skip + scratch9), stream);
        word1 = context;
        goto done1593;
    }
    stream = 2u;
    word1 = skip + scratch9;
done1593:;
    store<U16>(word0, 0, U32(load<U16>(word1, 0)));
    store<U32>(scratch8, 5168, (stream + skip));
    goto done1574;
done1584:;
    context = 0u;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1595;
    store<U32>(scratch8, 5168, value3);
    scratch4 = load<S8>((skip + scratch9), 0u);
    context = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1595;
    if (stream == value3) goto done1595;
    scratch4 = 0u;
    skip = skip + 2u;
    word1 = skip;
    if (stream < word1) {
        skip = value3;
        goto done1596;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((value3 + scratch9), 0u));
done1596:;
    context = ((scratch4 & 127u) << 7) | context;
    if (S32(S8(scratch4)) >= 0) goto done1595;
    if (stream == skip) goto done1595;
    scratch4 = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (stream < word1) {
        value3 = skip;
        goto done1598;
    }
    store<U32>(scratch8, 5168, value3);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1598:;
    context = ((scratch4 & 127u) << 14) | context;
    if (S32(S8(scratch4)) >= 0) goto done1595;
    if (stream == value3) goto done1595;
    skip = 0u;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (stream < word1) {
        scratch4 = value3;
        goto done1600;
    }
    store<U32>(scratch8, 5168, scratch4);
    skip = U32(load<U8>((value3 + scratch9), 0u));
done1600:;
    context = ((skip & 127u) << 21) | context;
    if (S32(S8(skip)) >= 0) goto done1595;
    if (stream == scratch4) goto done1595;
    word0 = context;
    skip = scratch4 + 1u;
    word2 = skip;
    if (stream >= word2) {
        store<U32>(scratch8, 5168, skip);
        word1 = load<U8>((scratch4 + scratch9), 0u);
        goto done1602;
    }
    word1 = 0u;
done1602:;
    context = word0 | (word1 << 28);
done1595:;
    store<U32>(5661168u, 0, context);
    goto done1574;
done1583:;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1603;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1603;
    store<U8>(5661184u, 0, 1u);
    store<U64>(5661176u, 0, 0ull);
    store<U32>(scratch8, 5172, 0u);
    store<U32>(scratch8, 5168, value3);
    word0 = 5661176u;
    context = skip + 9u;
    word2 = context;
    if (stream >= word2) {
        value40 = load<F64>((value3 + scratch9), 0u);
        store<U32>(scratch8, 5168, context);
        value39 = __builtin_fabs(value40);
        word4 = value39 >= __builtin_inf();
        word3 = value39 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value40 == value40) ? (word4 ? 0.0 : value40) : 0.0);
        goto done1604;
    }
    decimal1 = 0.0;
done1604:;
    store<F64>(word0, 0, decimal1);
    goto done1574;
done1603:;
    if (!load<U8>(5661184u, 0)) goto done1574;
    store<U8>(5661184u, 0, 0u);
    goto done1574;
done1582:;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1605;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1605;
    store<U8>(5661208u, 0, 1u);
    store<U64>(5661200u, 0, 0ull);
    store<U32>(scratch8, 5172, 0u);
    store<U32>(scratch8, 5168, value3);
    word0 = 5661200u;
    context = skip + 9u;
    word2 = context;
    if (stream >= word2) {
        value40 = load<F64>((value3 + scratch9), 0u);
        store<U32>(scratch8, 5168, context);
        value39 = __builtin_fabs(value40);
        word4 = value39 >= __builtin_inf();
        word3 = value39 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value40 == value40) ? (word4 ? 0.0 : value40) : 0.0);
        goto done1606;
    }
    decimal1 = 0.0;
done1606:;
    store<F64>(word0, 0, decimal1);
    goto done1574;
done1605:;
    if (!load<U8>(5661208u, 0)) goto done1574;
    store<U8>(5661208u, 0, 0u);
    goto done1574;
done1581:;
    recordwriters2540((scratch8 + 5160u), 5661224u);
    goto done1574;
done1580:;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1607;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1607;
    store<U8>(5661264u, 0, 1u);
    store<U64>(5661256u, 0, 0ull);
    store<U32>(scratch8, 5172, 0u);
    store<U32>(scratch8, 5168, value3);
    word0 = 5661256u;
    context = skip + 9u;
    word2 = context;
    if (stream >= word2) {
        value40 = load<F64>((value3 + scratch9), 0u);
        store<U32>(scratch8, 5168, context);
        value39 = __builtin_fabs(value40);
        word4 = value39 >= __builtin_inf();
        word3 = value39 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value40 == value40) ? (word4 ? 0.0 : value40) : 0.0);
        goto done1608;
    }
    decimal1 = 0.0;
done1608:;
    store<F64>(word0, 0, decimal1);
    goto done1574;
done1607:;
    if (!load<U8>(5661264u, 0)) goto done1574;
    store<U8>(5661264u, 0, 0u);
    goto done1574;
done1579:;
    context = 0u;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1609;
    store<U32>(scratch8, 5168, value3);
    scratch4 = load<S8>((skip + scratch9), 0u);
    context = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1609;
    if (stream == value3) goto done1609;
    scratch4 = 0u;
    skip = skip + 2u;
    word1 = skip;
    if (stream < word1) {
        skip = value3;
        goto done1610;
    }
    store<U32>(scratch8, 5168, skip);
    scratch4 = U32(load<U8>((value3 + scratch9), 0u));
done1610:;
    context = ((scratch4 & 127u) << 7) | context;
    if (S32(S8(scratch4)) >= 0) goto done1609;
    if (stream == skip) goto done1609;
    scratch4 = 0u;
    value3 = skip + 1u;
    word1 = value3;
    if (stream < word1) {
        value3 = skip;
        goto done1612;
    }
    store<U32>(scratch8, 5168, value3);
    scratch4 = U32(load<U8>((skip + scratch9), 0u));
done1612:;
    context = ((scratch4 & 127u) << 14) | context;
    if (S32(S8(scratch4)) >= 0) goto done1609;
    if (stream == value3) goto done1609;
    skip = 0u;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (stream < word1) {
        scratch4 = value3;
        goto done1614;
    }
    store<U32>(scratch8, 5168, scratch4);
    skip = U32(load<U8>((value3 + scratch9), 0u));
done1614:;
    context = ((skip & 127u) << 21) | context;
    if (S32(S8(skip)) >= 0) goto done1609;
    if (stream == scratch4) goto done1609;
    word0 = context;
    skip = scratch4 + 1u;
    word2 = skip;
    if (stream >= word2) {
        store<U32>(scratch8, 5168, skip);
        word1 = load<U8>((scratch4 + scratch9), 0u);
        goto done1616;
    }
    word1 = 0u;
done1616:;
    context = word0 | (word1 << 28);
done1609:;
    store<U32>(5661280u, 0, context);
    goto done1574;
done1578:;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1617;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1617;
    store<U8>(5661296u, 0, 1u);
    store<U64>(5661288u, 0, 0ull);
    store<U32>(scratch8, 5172, 0u);
    store<U32>(scratch8, 5168, value3);
    word0 = 5661288u;
    context = skip + 9u;
    word2 = context;
    if (stream >= word2) {
        value40 = load<F64>((value3 + scratch9), 0u);
        store<U32>(scratch8, 5168, context);
        value39 = __builtin_fabs(value40);
        word4 = value39 >= __builtin_inf();
        word3 = value39 < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value40 == value40) ? (word4 ? 0.0 : value40) : 0.0);
        goto done1618;
    }
    decimal1 = 0.0;
done1618:;
    store<F64>(word0, 0, decimal1);
    goto done1574;
done1617:;
    if (!load<U8>(5661296u, 0)) goto done1574;
    store<U8>(5661296u, 0, 0u);
    goto done1574;
done1577:;
    if ((skip + 1u) > stream) goto done1619;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1619;
    store<U64>(5661320u, 0, 0ull);
    store<U64>(5661312u, 0, 0ull);
    store<U8>(5661328u, 0, 1u);
    recordwriters2539((scratch8 + 5176u), (scratch8 + 5160u));
    store<U32>(5661320u, 0, load<U32>(value7, 0));
    store<U64>(5661312u, 0, load<U64>(scratch8, 5176));
    goto done1574;
done1619:;
    if (!load<U8>(5661328u, 0)) goto done1574;
    store<U8>(5661328u, 0, 0u);
    goto done1574;
done1576:;
    context = scratch8 + 5176u;
    recordwriters1281(context, (scratch8 + 5160u));
    word0 = copymemory(5661344u, context, 967u);
    goto done1574;
done1575:;
    value3 = skip + 1u;
    word0 = value3;
    if (word0 > stream) goto done1620;
    context = U32(load<U8>((skip + scratch9), 0u));
    store<U32>(scratch8, 5172, 1u);
    if (!(context & 1u)) goto done1620;
    store<U64>(5662328u, 0, 0ull);
    store<U64>(5662320u, 0, 0ull);
    store<U8>(5662336u, 0, 1u);
    store<U32>(scratch8, 5172, 0u);
    store<U32>(scratch8, 5168, value3);
    value40 = 0.0;
    context = skip + 9u;
    word1 = context;
    if (stream < word1) {
        context = value3;
        goto done1621;
    }
    value40 = load<F64>((value3 + scratch9), 0u);
    store<U32>(scratch8, 5168, context);
    value39 = __builtin_fabs(value40);
    word3 = value39 >= __builtin_inf();
    word2 = value39 < 2.2250738585072014e-308;
    value40 = word2 ? 0.0 : (U32(value40 == value40) ? (word3 ? 0.0 : value40) : 0.0);
done1621:;
    value26 = 0ull;
    value25 = 0ull;
    do {
        skip = 0u;
        value3 = context + 1u;
        word1 = value3;
        if (stream >= word1) {
            store<U32>(scratch8, 5168, value3);
            skip = U32(load<U8>((context + scratch9), 0u));
            context = value3;
        }
        value25 = ((U64(skip) & 127ull) << (value26 & 63)) | value25;
        if (S32(S8(skip)) >= 0) goto done1625;
        if (value26 > 56ull) goto done1625;
        value26 = value26 + 7ull;
    } while (context != stream);
done1625:;
    store<F64>(5662320u, 0, value40);
    store<U64>(5662328u, 0, ((0ull - (value25 & 1ull)) ^ (value25 >> (1ull & 63))));
    goto done1574;
done1620:;
    if (!load<U8>(5662336u, 0)) goto done1574;
    store<U8>(5662336u, 0, 0u);
done1574:;
    stream = load<U32>(scratch8, 5164);
    word0 = stream;
    context = load<U32>(scratch8, 5168);
    word1 = context;
    skip = load<U32>(scratch8, 5172);
    word2 = skip;
    if (word0 != U32(word1 + U32(word2 != 0u))) goto repeat1544;
done1543:;
    indirect2356();
done1530:;
    if (load<U8>(scratch8, 5136)) {
        store<U32>((scratch8 + 5124u), 0u, 0u);
        freeblock((load<U32>((scratch8 + 5132u), 0u)));
    }
    if (!load<U8>(scratch8, 12)) goto done1627;
    textview{scratch8}.release();
done1627:;
    clientmem::popframe(scratch8, 10704);
branch1388:;
    freeblock(scratch12);
    goto done3;
done49:;
    store<U32>(frame, 4, 0u);
    store<U16>(frame, 0, 0u);
    scratch4 = 0u;
    store<U16>(frame, 0, 0u);
    recordwriters479(frame, value5);
    scratch9 = load<U32>(value5, 0);
    scratch6 = load<U32>(value5, 4);
    if (load<U32>(value5, 12)) {
        store<U32>(value5, 12, 0u);
        value7 = load<U32>(value5, 8);
        context = value7 + 1u;
        store<U32>(value5, 8, context);
        stream = value7 + 2u;
        word0 = stream;
        if (word0 > scratch6) goto done1629;
        store<U32>(value5, 8, stream);
        context = load<S8>((context + scratch9), 0u);
        scratch4 = context & 127u;
        if (S32(context) >= 0) goto done1629;
        if (stream == scratch6) goto done1629;
        value3 = 0u;
        context = value7 + 3u;
        word0 = context;
        if (word0 <= scratch6) goto done1631;
        context = stream;
        goto done1630;
    }
    value7 = load<U32>(value5, 8);
    context = value7 + 1u;
    word0 = context;
    if (word0 > scratch6) goto done1629;
    store<U32>(value5, 8, context);
    stream = load<S8>((value7 + scratch9), 0u);
    scratch4 = stream & 127u;
    if (S32(stream) >= 0) goto done1629;
    if (context == scratch6) goto done1629;
    value3 = 0u;
    stream = value7 + 2u;
    word1 = stream;
    if (scratch6 < word1) {
        stream = context;
        goto done1633;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1633:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1629;
    if (stream == scratch6) goto done1629;
    value3 = 0u;
    context = stream + 1u;
    word1 = context;
    if (scratch6 < word1) {
        context = stream;
        goto done1635;
    }
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1635:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1629;
    if (context == scratch6) goto done1629;
    stream = 0u;
    value3 = context + 1u;
    word1 = value3;
    if (scratch6 < word1) {
        value3 = context;
        goto done1637;
    }
    store<U32>(value5, 8, value3);
    stream = U32(load<U8>((context + scratch9), 0u));
done1637:;
    scratch4 = ((stream & 127u) << 21) | scratch4;
    if (S32(S8(stream)) >= 0) goto done1629;
    if (value3 == scratch6) goto done1629;
    word0 = frame;
    context = value3 + 1u;
    word2 = context;
    if (scratch6 >= word2) {
        store<U32>(value5, 8, context);
        word1 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done1639;
    }
    word1 = 0u;
done1639:;
    store<U32>(word0, 4, (word1 | scratch4));
    goto done1628;
done1631:;
    store<U32>(value5, 8, context);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1630:;
    scratch4 = ((value3 & 127u) << 7) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1629;
    if (context == scratch6) goto done1629;
    value3 = 0u;
    stream = context + 1u;
    word1 = stream;
    if (scratch6 < word1) {
        stream = context;
        goto done1640;
    }
    store<U32>(value5, 8, stream);
    value3 = U32(load<U8>((context + scratch9), 0u));
done1640:;
    scratch4 = ((value3 & 127u) << 14) | scratch4;
    if (S32(S8(value3)) >= 0) goto done1629;
    if (stream == scratch6) goto done1629;
    context = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch6 < word1) {
        value3 = stream;
        goto done1642;
    }
    store<U32>(value5, 8, value3);
    context = U32(load<U8>((stream + scratch9), 0u));
done1642:;
    scratch4 = ((context & 127u) << 21) | scratch4;
    if (S32(S8(context)) >= 0) goto done1629;
    if (value3 == scratch6) goto done1629;
    context = value3 + 1u;
    word1 = context;
    if (scratch6 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done1644;
    }
    word0 = 0u;
done1644:;
    scratch4 = word0 | scratch4;
done1629:;
    store<U32>(frame, 4, scratch4);
done1628:;
    if (skip) goto done3;
    scratch17 = clientmem::pushframe(16);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    scratch16 = U32(load<U16>(frame, 0));
    scratch8 = load<U32>(frame, 4);
    if (!load<U32>(5471216u, 0)) {
        context = newblock(16u);
        store<U32>(context, 4, 16777216u);
        store<U32>(context, 0, context);
        store<U32>(5471208u, 0, context);
        store<U32>(5471212u, 0, context);
    }
    scratch14 = scratch16 >> 8;
    scratch9 = scratch16 & 255u;
    value10 = (scratch9 << 2) + 5708540u;
    stream = 5471208u;
repeat1647:;
    skip = 0u;
    value5 = load<U32>(stream, 0);
    context = load<U8>(value5, 6);
    if (context) {
        value7 = value5 + 8u;
        stream = 0u;
        value3 = U32(load<U8>(5709016u, 0));
        skip = context;
        do {
            scratch12 = S32((stream + skip)) >> (1 & 31);
            scratch6 = value7 + (scratch12 << 3);
            if (!(value3 & 1u)) {
                value18 = fillmemory(5708540u, 0u, 476u);
                sortpetals();
                scratch15 = load<U8>(5721065u, 0);
                word0 = scratch15;
                if (!word0) goto done1651;
                value19 = 0u;
                value3 = 0u;
                if ((scratch15 - 1u) >= 3u) {
                    scratch4 = scratch15 & 252u;
                    do {
                        store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value18), 0u, value3);
                        context = value3 | 1u;
                        store<U32>(((U32(load<U8>((context + 5721066u), 0u)) << 2) + value18), 0u, context);
                        context = value3 | 2u;
                        store<U32>(((U32(load<U8>((context + 5721066u), 0u)) << 2) + value18), 0u, context);
                        context = value3 | 3u;
                        store<U32>(((U32(load<U8>((context + 5721066u), 0u)) << 2) + value18), 0u, context);
                        value3 = value3 + 4u;
                        word0 = value3;
                    } while (word0 != scratch4);
                }
                context = scratch15 & 3u;
                word0 = context;
                if (!word0) goto done1651;
                do {
                    store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value18), 0u, value3);
                    ++value3;
                    ++value19;
                    word0 = value19;
                } while (word0 != context);
            done1651:;
                store<U8>(5709016u, 0, 1u);
            }
            value3 = 1u;
            word0 = scratch12 + 1u;
            word1 = stream;
            context = load<U8>(scratch6, 1);
            word3 = context;
            if (scratch14 != word3) {
                word2 = context > scratch14;
                goto done1655;
            }
            scratch4 = load<U8>(scratch6, 0);
            stream = load<U32>(((scratch4 << 2) + 5708540u), 0u);
            word2 = stream;
            context = load<U32>(value10, 0);
            word3 = context;
            if (word2 != word3) {
                word2 = context > stream;
                goto done1655;
            }
            word2 = scratch4 < scratch9;
        done1655:;
            context = word2;
            stream = word2 ? word0 : word1;
            word0 = stream;
            skip = context ? skip : scratch12;
            word1 = skip;
        } while (word0 != word1);
    }
    if (!load<U8>(value5, 7)) {
        stream = (value5 + (skip << 2)) + 256u;
        goto repeat1647;
    }
    value25 = U64(value5) | (U64(skip) << (32ull & 63));
    stream = value5;
    context = skip;
    do {
        if (!(U32(load<U8>(stream, 6)) == context)) goto branch1662;
        context = U32(load<U8>(stream, 4));
        stream = load<U32>(stream, 0);
        word0 = stream;
    } while (!load<U8>(word0, 7));
    goto done1660;
branch1662:;
    if (!load<U8>(5709016u, 0)) {
        word0 = fillmemory(5708540u, 0u, 476u);
        sortpetals();
        scratch9 = load<U8>(5721065u, 0);
        word0 = scratch9;
        if (!word0) goto done1664;
        scratch12 = 0u;
        value3 = 0u;
        if ((scratch9 - 1u) >= 3u) {
            value7 = scratch9 & 252u;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + 5708540u), 0u, value3);
                scratch4 = value3 | 1u;
                store<U32>(((U32(load<U8>((scratch4 + 5721066u), 0u)) << 2) + 5708540u), 0u, scratch4);
                scratch4 = value3 | 2u;
                store<U32>(((U32(load<U8>((scratch4 + 5721066u), 0u)) << 2) + 5708540u), 0u, scratch4);
                scratch4 = value3 | 3u;
                store<U32>(((U32(load<U8>((scratch4 + 5721066u), 0u)) << 2) + 5708540u), 0u, scratch4);
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value7);
        }
        scratch4 = scratch9 & 3u;
        word0 = scratch4;
        if (!word0) goto done1664;
        do {
            store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + 5708540u), 0u, value3);
            ++value3;
            ++scratch12;
            word0 = scratch12;
        } while (word0 != scratch4);
    done1664:;
        store<U8>(5709016u, 0, 1u);
    }
    scratch4 = stream + (context << 3);
    value3 = load<U8>(scratch4, 9);
    word1 = value3;
    if (scratch14 != word1) {
        if (value3 < scratch14) goto done1660;
        goto done1659;
    }
    value7 = load<U32>(value10, 0);
    word0 = value7;
    scratch4 = load<U8>(scratch4, 8);
    value3 = load<U32>(((scratch4 << 2) + 5708540u), 0u);
    word1 = value3;
    if (word0 != word1) {
        if (value3 > value7) goto done1660;
        goto done1659;
    }
    if (scratch4 <= (scratch16 & 255u)) goto done1659;
done1660:;
    store<U64>(scratch17, 8, value25);
    stream = load<U8>(value5, 7);
    if (stream) {
        word0 = load<U8>(value5, 6);
        goto done1671;
    }
    value5 = load<U32>((value5 + (skip << 2)), 256u);
    store<U32>(scratch17, 8, value5);
    stream = load<U8>(value5, 7);
    word0 = stream;
    if (!word0) {
        do {
            word0 = value5 + (U32(load<U8>(value5, 6)) << 2);
            value5 = load<U32>(word0, 256);
            stream = load<U8>(value5, 7);
            word0 = stream;
        } while (!word0);
        store<U32>(scratch17, 8, value5);
    }
    skip = load<U8>(value5, 6);
    store<U32>(scratch17, 12, skip);
    word0 = skip;
done1671:;
    value3 = word0 & 255u;
    word0 = value3;
    context = stream ? stream : 31u;
    word1 = context;
    if (word0 != word1) goto done1670;
    if (value3 <= 30u) {
        context = context << 1;
        context = U32(context < 31u) ? context : 31u;
        value5 = newblock((((context << 3) + 11u) & 504u));
        store<U8>(value5, 7, context);
        value3 = 0u;
        store<U8>(value5, 6, 0u);
        store<U16>(value5, 4, 0u);
        store<U32>(value5, 0, value5);
        store<U32>(scratch17, 8, value5);
        scratch15 = load<U32>(5471208u, 0);
        scratch6 = load<U8>(scratch15, 6);
        if (scratch6) {
            scratch4 = scratch15 + 8u;
            stream = value5 + 8u;
            scratch9 = (scratch6 - 1u) & 536870911u;
            value7 = scratch6 & 7u;
            word0 = value7;
            if (!word0) {
                context = scratch4;
                goto done1679;
            }
            context = scratch4;
            do {
                store<U64>(stream, 0, load<U64>(context, 0));
                stream = stream + 8u;
                context = context + 8u;
                ++value3;
                word0 = value3;
            } while (word0 != value7);
        done1679:;
            if (scratch9 >= 7u) {
                value3 = scratch4 + (scratch6 << 3);
                do {
                    store<U64>(stream, 0, load<U64>(context, 0));
                    store<U64>(stream, 8, load<U64>(context, 8));
                    store<U64>(stream, 16, load<U64>(context, 16));
                    store<U64>(stream, 24, load<U64>(context, 24));
                    store<U64>(stream, 32, load<U64>(context, 32));
                    store<U64>(stream, 40, load<U64>(context, 40));
                    store<U64>(stream, 48, load<U64>(context, 48));
                    store<U64>(stream, 56, load<U64>(context, 56));
                    stream = stream + 64u;
                    context = context + 64u;
                    word0 = context;
                } while (word0 != value3);
            }
            if (!load<U8>(value5, 7)) goto done1677;
        }
        context = U32(load<U8>(scratch15, 6));
        goto done1676;
    done1677:;
        scratch4 = scratch15 + 256u;
        stream = scratch4;
        word0 = stream;
        value7 = value5 + 256u;
        context = value7;
        word0 = context;
        value10 = load<U8>(value5, 6);
        scratch12 = value10 + 1u;
        scratch6 = scratch12 & 3u;
        if (scratch6) {
            value3 = 0u;
            stream = scratch4;
            context = value7;
            do {
                scratch9 = load<U32>(context, 0);
                store<U32>(context, 0, load<U32>(stream, 0));
                store<U32>(stream, 0, scratch9);
                stream = stream + 4u;
                context = context + 4u;
                ++value3;
                word0 = value3;
            } while (word0 != scratch6);
        }
        value3 = 0u;
        if (value10 >= 3u) {
            scratch6 = value7 + (scratch12 << 2);
            do {
                scratch9 = load<U32>(context, 0);
                store<U32>(context, 0, load<U32>(stream, 0));
                store<U32>(stream, 0, scratch9);
                scratch9 = load<U32>(context, 4);
                store<U32>(context, 4, load<U32>(stream, 4));
                store<U32>(stream, 4, scratch9);
                scratch9 = load<U32>(context, 8);
                store<U32>(context, 8, load<U32>(stream, 8));
                store<U32>(stream, 8, scratch9);
                scratch9 = load<U32>(context, 12);
                store<U32>(context, 12, load<U32>(stream, 12));
                store<U32>(stream, 12, scratch9);
                stream = stream + 16u;
                context = context + 16u;
                word0 = context;
            } while (word0 != scratch6);
        }
        do {
            stream = value3;
            context = stream << 2;
            store<U32>((load<U32>((value7 + context), 0u)), 0u, value5);
            store<U32>((load<U32>((context + scratch4), 0u)), 0u, scratch15);
            value3 = stream + 1u;
        } while (stream < U32(load<U8>(value5, 6)));
        context = load<U8>(scratch15, 6);
        word1 = context;
        if (stream >= word1) goto done1676;
        do {
            context = value3 << 2;
            word0 = value7 + context;
            context = load<U32>((context + scratch4), 0u);
            store<U32>(word0, 0, context);
            store<U32>(context, 0, value5);
            store<U8>(context, 4, value3);
            context = load<U8>(scratch15, 6);
            stream = U32(value3 < context);
            ++value3;
        } while (stream);
    done1676:;
        stream = U32(load<U8>(value5, 6));
        store<U8>(value5, 6, context);
        store<U8>(scratch15, 6, stream);
        freeblock(load<U32>(5471208u, 0));
        store<U32>(5471212u, 0, value5);
        store<U32>(5471208u, 0, value5);
        goto done1670;
    }
    owners2355((scratch17 + 8u));
    skip = load<U32>(scratch17, 12);
    value5 = load<U32>(scratch17, 8);
done1670:;
    scratch4 = load<U8>(value5, 6);
    word1 = scratch4;
    if (skip >= word1) goto done1690;
    scratch9 = value5 + 8u;
    value3 = scratch4 - 1u;
    value7 = scratch9 + (value3 << 3);
    store<U64>((scratch9 + (scratch4 << 3)), 0u, load<U64>(value7, 0));
    if (skip >= value3) goto done1690;
    context = scratch4 - 2u;
    if (!(((skip ^ 4294967295u) + scratch4) & 1u)) {
        stream = value3;
        value3 = scratch4;
        goto done1691;
    }
    stream = scratch9 + (context << 3);
    store<U16>(value7, 0, U32(load<U16>(stream, 0)));
    store<U32>(value7, 4, load<U32>(stream, 4));
    stream = context;
done1691:;
    if (context == skip) goto done1690;
    do {
        scratch4 = scratch9 + (stream << 3);
        context = ((value3 << 3) + scratch9) - 16u;
        store<U16>(scratch4, 0, U32(load<U16>(context, 0)));
        store<U32>(scratch4, 4, load<U32>(context, 4));
        value3 = stream - 1u;
        scratch4 = scratch9 + (value3 << 3);
        stream = stream - 2u;
        context = scratch9 + (stream << 3);
        store<U16>(scratch4, 0, U32(load<U16>(context, 0)));
        store<U32>(scratch4, 4, load<U32>(context, 4));
    } while (stream > skip);
done1690:;
    context = value5 + (skip << 3);
    store<U32>(context, 12, 0u);
    store<U16>(context, 8, scratch16);
    context = U32(load<U8>(value5, 6)) + 1u;
    store<U8>(value5, 6, context);
    if (load<U8>(value5, 7)) goto done1694;
    scratch9 = skip + 1u;
    word0 = scratch9;
    context = context & 255u;
    word1 = context;
    if (U32(word0 >= word1) | U32(S32(context) <= S32(scratch9))) goto done1694;
    value5 = value5 + 256u;
    value7 = (context - skip) - 2u;
    scratch4 = ((skip ^ 4294967295u) + context) & 3u;
    word0 = scratch4;
    if (!word0) {
        skip = context;
        goto done1695;
    }
    value3 = 0u;
    do {
        skip = context - 1u;
        stream = load<U32>((value5 + (skip << 2)), 0u);
        store<U32>((value5 + (context << 2)), 0u, stream);
        store<U8>(stream, 4, context);
        context = skip;
        ++value3;
        word0 = value3;
    } while (word0 != scratch4);
done1695:;
    if (value7 < 3u) goto done1694;
    do {
        value3 = skip - 1u;
        stream = value5 + (value3 << 2);
        context = load<U32>(stream, 0);
        store<U32>((value5 + (skip << 2)), 0u, context);
        store<U8>(context, 4, skip);
        word0 = stream;
        scratch4 = skip - 2u;
        stream = value5 + (scratch4 << 2);
        context = load<U32>(stream, 0);
        store<U32>(word0, 0, context);
        store<U8>(context, 4, value3);
        word0 = stream;
        value3 = skip - 3u;
        stream = value5 + (value3 << 2);
        context = load<U32>(stream, 0);
        store<U32>(word0, 0, context);
        store<U8>(context, 4, scratch4);
        skip = skip - 4u;
        context = load<U32>((value5 + (skip << 2)), 0u);
        store<U32>(stream, 0, context);
        store<U8>(context, 4, value3);
    } while (S32(skip) > S32(scratch9));
done1694:;
    store<U32>(5471216u, 0, (load<U32>(5471216u, 0) + 1u));
    stream = load<U32>(scratch17, 8);
    context = load<U32>(scratch17, 12);
done1659:;
    context = stream + (context << 3);
    store<U32>(context, 12, (load<U32>(context, 12) + scratch8));
    clientmem::popframe(scratch17, 16);
    goto done3;
done48:;
    if (skip) goto done3;
    value10 = load<U32>(context, 1388) + 24808u;
    scratch8 = clientmem::pushframe(864);
    if (!(!load<U8>(value10, 16))) goto branch1699;
    store<F64>(value10, 24, clockms());
    clientstate::ensurediscovery();
    value3 = U32(clientstate::discoveryactive::get());
    if (!load<U8>(value10, 16)) goto done1702;
    context = load<U32>(value10, 12);
    store<U32>(value10, 12, 0u);
    if (!context) goto done1702;
    word0 = context;
    word1 = load<U32>(context, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done1702:;
    skip = 1u;
    store<U8>(value10, 16, 1u);
    store<U64>(value10, 0, 1ull);
    store<U64>(value10, 8, 0ull);
    value29 = owners425(0.30000001192092896f, 0.699999988079071f);
    store<F32>(value10, 8, owners425(0.30000001192092896f, 0.699999988079071f));
    store<F32>(value10, 4, value29);
    context = load<U32>(value10, 32);
    stream = context < 2u;
    if (stream) goto done1703;
    if (!value3) goto done1703;
    skip = U32((load<U32>((value3 ? 5650728u : 0u), 11660u)) < 75u);
done1703:;
    store<U8>(value10, 0, skip);
    if (!stream) {
        if (F64(owners425(0.0f, 1.0f)) < 0.1) goto done1707;
        context = load<U32>(value10, 32);
    }
    scratch15 = newblock(1112u);
    store<U64>(scratch15, 4, 0ull);
    store<U32>(scratch15, 0, 4559324u);
    store<U16>(scratch15, 444, 0u);
    store<U8>(scratch15, 422, 0u);
    store<U32>(scratch15, 392, (scratch15 + 328u));
    scratch6 = scratch15 + 316u;
    store<U32>(scratch6, 0, (scratch15 + 284u));
    scratch9 = scratch15 + 272u;
    value5 = scratch15 + 16u;
    store<U32>(scratch9, 0, value5);
    store<U32>(scratch15, 12, 0u);
    store<U16>(scratch15, 420, 0u);
    store<U64>(scratch15, 412, 18446744069414584320ull);
    store<U16>(scratch15, 404, 0u);
    store<U64>(scratch15, 396, 137438953472ull);
    store<U64>(scratch15, 320, 274877906944ull);
    store<U64>(scratch15, 276, 274877906944ull);
    store<U32>(scratch15, 408, 4u);
    store<U8>(scratch15, 424, 0u);
    store<U8>(scratch15, 432, 0u);
    store<U8>(scratch15, 436, 0u);
    store<U8>(scratch15, 440, 0u);
    store<U8>(scratch15, 446, 0u);
    store<U8>(scratch15, 464, 0u);
    store<U8>(scratch15, 456, 0u);
    store<U64>(scratch15, 448, 0ull);
    store<U32>(scratch15, 472, 443412u);
    owners424((scratch15 + 476u));
    store<U32>(scratch15, 911, 0u);
    store<U32>(scratch15, 908, 0u);
    store<U32>((scratch15 + 1096u), 0u, 0u);
    store<U32>((scratch15 + 1048u), 0u, 0u);
    store<U64>((scratch15 + 1040u), 0u, 0ull);
    store<U32>(scratch15, 992, 0u);
    store<U64>(scratch15, 984, 0ull);
    store<U32>(scratch15, 936, 0u);
    store<U64>(scratch15, 928, 0ull);
    store<U32>(scratch15, 920, 4294967295u);
    store<U8>(scratch15, 917, 0u);
    store<U16>(scratch15, 915, 257u);
    store<U32>(scratch15, 1104, 0u);
    store<U16>((scratch15 + 1100u), 0u, 256u);
    store<U32>(scratch15, 472, 4428252u);
    value31 = F32(powerof(0.85, F64(context)));
    store<F32>(scratch15, 1108, (F32((F64(value31) * 0.15))));
    context = (owners511(0u, 7u) & 255u) * 3u;
    store<U8>(scratch15, 446, U32(load<U8>((context + 4423010u), 0u)));
    store<U16>(scratch15, 444, U32(load<U16>((context + 4423008u), 0u)));
    value30 = owners425(0.0f, 1.0f);
    value29 = owners425(0.0f, 1.0f);
    context = load<U32>(scratch15, 8);
    word0 = context;
    value7 = load<U32>(scratch15, 4);
    scratch4 = value7 + 1u;
    word1 = scratch4;
    if (word0 >= word1) {
        context = load<U32>(scratch15, 12);
        goto done1709;
    }
    context = context ? (context << 1) : 8u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < scratch4);
    value3 = load<U32>(scratch15, 12);
    context = allocblock((stream << 3));
    skip = copymemory(context, value3, (value7 << 3));
    freeblock(value3);
    store<U32>(scratch15, 12, skip);
    store<U32>(scratch15, 8, stream);
done1709:;
    context = context + (value7 << 3);
    store<F32>(context, 4, value29);
    store<F32>(context, 0, value30);
    store<U32>(scratch15, 4, scratch4);
    value29 = 10.0f / value31;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done1712;
    }
    word0 = 0u;
done1712:;
    value3 = word0;
    do {
        context = load<U32>(scratch15, 4);
        word1 = context;
        if (!(value3 > word1)) goto branch1715;
        context = (load<U32>(scratch15, 12) + (context << 3)) - 8u;
        value30 = load<F32>(context, 0);
        value34 = load<F32>(scratch15, 1108);
        value29 = owners425(-1.0f, 1.0f);
        value32 = load<F32>(context, 4);
        value33 = load<F32>(scratch15, 1108);
        value31 = owners425(-1.0f, 1.0f);
        value29 = value30 + (value29 * (value34 + value34));
        minimum4 = __builtin_wasm_min_f32(value29, 1.0f);
        value35 = U32(value29 < 0.0f) ? 0.0f : minimum4;
        value25 = load<U64>(context, 0);
        value34 = __builtin_bit_cast(F32, U32(value25));
        value30 = value35 - value34;
        value39 = F64(value30);
        decimal0 = value39 * value39;
        value29 = value32 + (value31 * (value33 + value33));
        minimum5 = __builtin_wasm_min_f32(value29, 1.0f);
        value33 = U32(value29 < 0.0f) ? 0.0f : minimum5;
        value32 = __builtin_bit_cast(F32, (U32((value25 >> (32ull & 63)))));
        value29 = value33 - value32;
        value39 = F64(value29);
        real0 = F32((__builtin_sqrt((decimal0 + (value39 * value39)))));
        value31 = load<F32>(scratch15, 1108);
        if (real0 < (value31 + value31)) goto done1716;
        scratch12 = load<U32>(scratch15, 4);
        word0 = scratch12;
        if (word0 < 2u) goto done1717;
        scratch4 = load<U32>(scratch15, 12);
        value25 = load<U64>(((scratch4 + (scratch12 << 3)) - 16u), 0u);
        real0 = value30 * (value34 - __builtin_bit_cast(F32, U32(value25)));
        word0 = (real0 + (value29 * (value32 - (__builtin_bit_cast(F32, (U32((value25 >> (32ull & 63))))))))) < 0.0f;
        if (word0) goto done1716;
        skip = scratch12 - 2u;
        value44 = F64(value33);
        value45 = F64(value35);
        value46 = F64(value32);
        value40 = F64(value34);
        context = 0u;
        do {
            if (context == skip) goto done1717;
            stream = context + 1u;
            value27 = load<U64>((scratch4 + (stream << 3)), 0u);
            value25 = load<U64>((scratch4 + (context << 3)), 0u);
            value39 = F64(value31) * 0.7;
            store<F64>(scratch8, 32, value39);
            store<F64>(scratch8, 24, value44);
            store<F64>(scratch8, 16, value45);
            store<F64>(scratch8, 8, value46);
            store<F64>(scratch8, 0, value40);
            store<F64>(scratch8, 464, value39);
            store<F64>(scratch8, 432, F64(__builtin_bit_cast(F32, U32(value25))));
            store<F64>(scratch8, 448, F64(__builtin_bit_cast(F32, U32(value27))));
            store<F64>(scratch8, 440, (F64((__builtin_bit_cast(F32, (U32((value25 >> (32ull & 63)))))))));
            store<F64>(scratch8, 456, (F64((__builtin_bit_cast(F32, (U32((value27 >> (32ull & 63)))))))));
            context = stream;
        } while ((buffers2374(scratch8, 2u, (scratch8 + 432u), 2u, 0u, 0u, 1u)) != 0.0);
        goto done1716;
    done1717:;
        context = load<U32>(scratch15, 8);
        word0 = context;
        value7 = scratch12 + 1u;
        word1 = value7;
        if (word0 >= word1) {
            context = load<U32>(scratch15, 12);
            goto done1719;
        }
        context = context ? (context << 1) : 8u;
        do {
            stream = context;
            context = stream << 1;
        } while (stream < value7);
        scratch4 = load<U32>(scratch15, 12);
        context = allocblock((stream << 3));
        skip = copymemory(context, scratch4, (scratch12 << 3));
        freeblock(scratch4);
        store<U32>(scratch15, 12, skip);
        store<U32>(scratch15, 8, stream);
    done1719:;
        context = context + (scratch12 << 3);
        store<F32>(context, 4, value33);
        store<F32>(context, 0, value35);
        store<U32>(scratch15, 4, value7);
    done1716:;
        ++value20;
        word0 = value20;
    } while (word0 != 1000u);
branch1715:;
    word1 = load<U32>(scratch15, 12);
    store<U64>(scratch8, 432, load<U64>(word1, 0));
    context = load<U32>(scratch15, 320);
    word0 = context;
    if (!word0) goto done1723;
    word0 = (context + load<U32>(scratch6, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done1723;
    context = load<U32>(scratch15, 276);
    word0 = context;
    if (!word0) goto done1706;
    word0 = (load<U32>(scratch9, 0) + (context << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(scratch8, 432));
    goto done1722;
done1723:;
    store<U32>(scratch15, 416, load<U32>(scratch15, 276));
    browserhooks395(scratch9, (scratch8 + 432u));
    store<U8>(scratch8, 0, 0u);
    browserhooks380(scratch6, scratch8);
    if (((U32(load<U8>(scratch15, 420)) - 1u) & 255u) <= 1u) {
        store<U8>(scratch15, 420, 0u);
    }
    store<U32>(scratch15, 408, 4u);
done1722:;
    if (load<U8>(scratch15, 432)) {
        stream = load<U32>(scratch15, 424);
        word0 = stream;
        if (!word0) goto done1726;
        context = load<U32>(stream, 0);
        store<U32>(stream, 0, (context - 1u));
        if (context != 1u) goto done1726;
        indirect371((stream + 4u));
        freeblock(stream);
    done1726:;
        store<U8>(scratch15, 432, 0u);
    }
    if (load<U8>(scratch15, 440)) {
        context = load<U32>(scratch15, 436);
        word0 = context;
        if (word0 != 4294967295u) {
            releasepathid(context);
            store<U32>(scratch15, 436, 4294967295u);
        }
        store<U8>(scratch15, 440, 0u);
    }
    if (load<U32>(scratch15, 4) >= 2u) {
        context = 1u;
        do {
            word1 = load<U32>(scratch15, 12) + (context << 3);
            store<U64>(scratch8, 432, load<U64>(word1, 0));
            recordwriters387(value5);
            browserhooks395(scratch9, (scratch8 + 432u));
            store<U8>(scratch8, 0, 1u);
            browserhooks380(scratch6, scratch8);
            store<U32>(scratch15, 412, (load<U32>(scratch15, 412) | 1u));
            if (load<U8>(scratch15, 432)) {
                skip = load<U32>(scratch15, 424);
                word0 = skip;
                if (!word0) goto done1732;
                stream = load<U32>(skip, 0);
                store<U32>(skip, 0, (stream - 1u));
                if (stream != 1u) goto done1732;
                indirect371((skip + 4u));
                freeblock(skip);
            done1732:;
                store<U8>(scratch15, 432, 0u);
            }
            if (load<U8>(scratch15, 440)) {
                stream = load<U32>(scratch15, 436);
                word0 = stream;
                if (word0 != 4294967295u) {
                    releasepathid(stream);
                    store<U32>(scratch15, 436, 4294967295u);
                }
                store<U8>(scratch15, 440, 0u);
            }
            ++context;
            word0 = context;
        } while (word0 < load<U32>(scratch15, 4));
    }
    context = scratch8 + 432u;
    browserhooks403(context, value5, load<F32>(scratch15, 1108), 1u, 1u, 1.0f);
    skip = owners516(value5, context);
    if (!load<U8>(scratch8, 856)) goto done1735;
    context = load<U32>(scratch8, 852);
    word0 = context;
    if (word0 == 4294967295u) goto done1735;
    releasepathid(context);
    store<U32>(scratch8, 852, 4294967295u);
done1735:;
    if (!load<U8>(scratch8, 848)) goto done1736;
    stream = load<U32>(scratch8, 840);
    word0 = stream;
    if (!word0) goto done1736;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done1736;
    indirect371((stream + 4u));
    freeblock(stream);
done1736:;
    if (!(U32(load<U8>(scratch8, 816)) & 1u)) goto done1737;
    context = load<U32>(scratch8, 808);
    word0 = context;
    if (!word0) goto done1737;
    freeblock(context);
done1737:;
    if (!(U32(load<U8>(scratch8, 740)) & 1u)) goto done1738;
    context = load<U32>(scratch8, 732);
    word0 = context;
    if (!word0) goto done1738;
    freeblock(context);
done1738:;
    if (!(U32(load<U8>(scratch8, 696)) & 1u)) goto done1739;
    context = load<U32>(scratch8, 688);
    word0 = context;
    if (!word0) goto done1739;
    freeblock(context);
done1739:;
    store<U8>(scratch8, 838, 0u);
    store<U32>(scratch8, 808, (scratch8 + 744u));
    store<U32>(scratch8, 732, (scratch8 + 700u));
    store<U64>(scratch8, 812, 137438953472ull);
    store<U64>(scratch8, 736, 274877906944ull);
    store<U8>(scratch8, 856, 0u);
    store<U8>(scratch8, 848, 0u);
    store<U16>(scratch8, 836, 0u);
    store<U32>(scratch8, 832, 4294967295u);
    store<U16>(scratch8, 820, 0u);
    store<U64>(scratch8, 692, 274877906944ull);
    store<U8>(scratch8, 852, 0u);
    store<U8>(scratch8, 840, 0u);
    store<U64>(scratch8, 824, 4ull);
    stream = scratch8 + 432u;
    store<U32>(scratch8, 688, stream);
    word1 = load<U32>(scratch15, 12);
    context = (word1 + (load<U32>(scratch15, 4) << 3)) - 8u;
    decimal1 = F64(load<F32>(context, 0));
    decimal2 = F64(load<F32>(context, 4));
    owners677(stream, decimal1, decimal2, ((F64(load<F32>(scratch15, 1108)) * 0.7) * 0.5), 0.0, 6.283185307179586);
    owners768(scratch8, skip, stream);
    word0 = owners516(skip, scratch8);
    if (!load<U8>(scratch8, 424)) goto done1740;
    context = load<U32>(scratch8, 420);
    word0 = context;
    if (word0 == 4294967295u) goto done1740;
    releasepathid(context);
    store<U32>(scratch8, 420, 4294967295u);
done1740:;
    if (!load<U8>(scratch8, 416)) goto done1741;
    stream = load<U32>(scratch8, 408);
    word0 = stream;
    if (!word0) goto done1741;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done1741;
    indirect371((stream + 4u));
    freeblock(stream);
done1741:;
    if (!(U32(load<U8>(scratch8, 384)) & 1u)) goto done1742;
    context = load<U32>(scratch8, 376);
    word0 = context;
    if (!word0) goto done1742;
    freeblock(context);
done1742:;
    if (!(U32(load<U8>(scratch8, 308)) & 1u)) goto done1743;
    context = load<U32>(scratch8, 300);
    word0 = context;
    if (!word0) goto done1743;
    freeblock(context);
done1743:;
    if (!(U32(load<U8>(scratch8, 264)) & 1u)) goto done1744;
    context = load<U32>(scratch8, 256);
    word0 = context;
    if (!word0) goto done1744;
    freeblock(context);
done1744:;
    if (!load<U8>(scratch8, 856)) goto done1745;
    context = load<U32>(scratch8, 852);
    word0 = context;
    if (word0 == 4294967295u) goto done1745;
    releasepathid(context);
    store<U32>(scratch8, 852, 4294967295u);
done1745:;
    if (!load<U8>(scratch8, 848)) goto done1746;
    stream = load<U32>(scratch8, 840);
    word0 = stream;
    if (!word0) goto done1746;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done1746;
    indirect371((stream + 4u));
    freeblock(stream);
done1746:;
    if (!(U32(load<U8>(scratch8, 816)) & 1u)) goto done1747;
    context = load<U32>(scratch8, 808);
    word0 = context;
    if (!word0) goto done1747;
    freeblock(context);
done1747:;
    if (!(U32(load<U8>(scratch8, 740)) & 1u)) goto done1748;
    context = load<U32>(scratch8, 732);
    word0 = context;
    if (!word0) goto done1748;
    freeblock(context);
done1748:;
    if (!(U32(load<U8>(scratch8, 696)) & 1u)) goto done1749;
    context = load<U32>(scratch8, 688);
    word0 = context;
    if (!word0) goto done1749;
    freeblock(context);
done1749:;
    context = load<U32>(value10, 12);
    store<U32>(value10, 12, scratch15);
    if (!context) goto done1704;
    goto done1705;
done1707:;
    skip = newblock(688u);
    context = load<U32>(value10, 32);
    store<U32>(skip, 8, 0u);
    store<U32>(skip, 4, context);
    store<U32>(skip, 0, 4559292u);
    store<U16>(skip, 12, 0u);
    store<U32>(skip, 16, 443412u);
    owners424((skip + 20u));
    store<U32>(skip, 455, 0u);
    store<U32>(skip, 452, 0u);
    store<U32>(skip, 640, 0u);
    store<U32>(skip, 592, 0u);
    store<U64>(skip, 584, 0ull);
    store<U32>(skip, 536, 0u);
    store<U64>(skip, 528, 0ull);
    store<U32>(skip, 480, 0u);
    store<U64>(skip, 472, 0ull);
    store<U32>(skip, 464, 4294967295u);
    store<U8>(skip, 461, 0u);
    store<U16>(skip, 459, 257u);
    store<U16>(skip, 644, 256u);
    store<U32>(skip, 16, 4428360u);
    owners2354((skip + 648u), context);
    stream = owners511(0u, 7u) & 255u;
    context = stream * 3u;
    store<U8>(skip, 10, U32(load<U8>((context + 4423010u), 0u)));
    store<U16>(skip, 8, U32(load<U16>((context + 4423008u), 0u)));
    context = U32(U32(stream < 8u) ? stream : 8u) * 3u;
    store<U16>(skip, 11, U32(load<U16>((context + 4423011u), 0u)));
    store<U8>(skip, 13, U32(load<U8>((context + 4423013u), 0u)));
    context = load<U32>(value10, 12);
    store<U32>(value10, 12, skip);
    if (context) goto done1705;
    goto done1704;
done1706:;
    __builtin_trap();
done1705:;
    word0 = context;
    word1 = load<U32>(context, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done1704:;
    store<U32>(value10, 32, (load<U32>(value10, 32) + 1u));
branch1699:;
    clientmem::popframe(scratch8, 864);
    goto done3;
done47:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    scratch14 = load<U32>(frame, 8);
    if (!(!skip)) goto branch1750;
    context = load<U32>(frame, 0);
    scratch17 = clientmem::pushframe(96);
    store<U64>(scratch17, 56, 0ull);
    store<U32>(scratch17, 52, context);
    store<U32>(scratch17, 48, scratch14);
    clientstate::ensurediscovery();
    strings2545((scratch17 + 48u));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done1755;
    store<U8>(5662554u, 0, 1u);
    indirect2356();
    if (!load<U8>(5650716u, 0)) goto done1755;
    clientstate::ensurediscovery();
    word0 = load<U32>(5650692u, 0);
    context = load<U8>(5650699u, 0);
    value3 = S32((context << 24)) >> (24 & 31);
    value5 = S32(value3) < 0;
    value7 = value5 ? word0 : context;
    word0 = value7;
    word1 = load<U32>(5650740u, 0);
    stream = load<U8>(5650747u, 0);
    word2 = stream;
    stream = S32(S8(stream)) < 0;
    word3 = stream;
    if (word0 != (word3 ? word1 : word2)) goto done1758;
    word0 = load<U32>(5650736u, 0);
    scratch4 = stream ? word0 : 5650736u;
    skip = 5650688u;
    if (!value5) {
        if (!value3) goto done1759;
        do {
            word0 = load<U8>(skip, 0);
            if (word0 != U32(load<U8>(scratch4, 0))) goto done1758;
            ++scratch4;
            ++skip;
            --context;
        } while (context);
        goto done1759;
    }
    if (!value7) goto done1759;
    word0 = load<U32>(5650688u, 0);
    if ((comparebytes((value5 ? word0 : 5650688u), scratch4, value7))) goto done1758;
done1759:;
    value5 = load<U32>(5650764u, 0);
    word0 = value5;
    stream = load<U8>(5650771u, 0);
    word1 = stream;
    scratch4 = S32((stream << 24)) >> (24 & 31);
    word2 = scratch4;
    if (!U32(U32(S32(word2) < 0) ? word0 : word1)) goto done1758;
    if (load<U8>(6370596u, 0)) {
        scratch9 = load<U32>(6370592u, 0);
        goto done1762;
    }
    store<U32>(scratch17, 32, 0u);
    scratch9 = browserint(4632611u, 303300u, (scratch17 + 32u));
    store<U8>(6370596u, 0, 1u);
    store<U32>(6370592u, 0, scratch9);
    value5 = load<U32>(5650764u, 0);
    stream = load<U8>(5650771u, 0);
    scratch4 = stream;
    word0 = scratch4;
done1762:;
    value10 = textlength(scratch9);
    scratch12 = load<U32>(5650760u, 0);
    if (load<U8>(5402656u, 0)) {
        skip = U32(load<U8>(5402655u, 0));
        goto done1764;
    }
    context = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    skip = context != 0u;
    store<U8>(5402655u, 0, skip);
done1764:;
    if (!(skip & 255u)) goto done1758;
    word0 = load<U32>(5650688u, 0);
    skip = load<S8>(5650699u, 0);
    context = S32(skip) < 0;
    value3 = context ? word0 : 5650688u;
    scratch6 = S32(S8(scratch4)) < 0;
    scratch15 = scratch6 ? value5 : stream;
    word0 = load<U32>(5650692u, 0);
    stream = context ? word0 : (skip & 255u);
    if (stream) {
        skip = 64u;
        do {
            context = skip;
            skip = context << 1;
        } while (context < stream);
        word0 = allocblock(context);
        goto done1766;
    }
    word0 = 0u;
done1766:;
    scratch8 = copymemory(word0, value3, stream);
    store<U64>(scratch17, 88, 0ull);
    store<U32>(scratch17, 84, stream);
    store<U32>(scratch17, 80, scratch8);
    buffers992((scratch17 + 64u), (scratch17 + 80u), 0u);
    skip = load<U32>(scratch17, 64);
    context = load<U32>(scratch17, 68);
    scratch4 = load<U8>(scratch17, 75);
    stream = S32((scratch4 << 24)) >> (24 & 31);
    value3 = S32(stream) < 0;
    scratch16 = value3 ? context : scratch4;
    if (!scratch16) goto branch1768;
    value18 = value3 ? skip : (scratch17 + 64u);
    value5 = 0u;
    scratch4 = 0u;
    if (!((scratch16 - 1u) >= 3u)) goto branch1769;
    value7 = scratch16 & 4294967292u;
repeat1770:;
    context = 45u;
    stream = 45u;
    value3 = scratch4 + value18;
    skip = load<U8>(value3, 0);
    switch ((skip - 43u)) {
        case 0: goto done1771;
        case 1: goto done1772;
        case 2: goto done1772;
        case 3: goto done1772;
        case 4: goto done1773;
        default: goto done1772;
    }
done1773:;
    stream = 95u;
    goto done1771;
done1772:;
    stream = skip;
done1771:;
    store<U8>(value3, 0, stream);
    skip = value18 + (scratch4 | 1u);
    stream = load<U8>(skip, 0);
    switch ((stream - 43u)) {
        case 0: goto done1774;
        case 1: goto done1775;
        case 2: goto done1775;
        case 3: goto done1775;
        case 4: goto done1776;
        default: goto done1775;
    }
done1776:;
    context = 95u;
    goto done1774;
done1775:;
    context = stream;
done1774:;
    store<U8>(skip, 0, context);
    context = 45u;
    stream = 45u;
    value3 = value18 + (scratch4 | 2u);
    skip = load<U8>(value3, 0);
    switch ((skip - 43u)) {
        case 0: goto done1777;
        case 1: goto done1778;
        case 2: goto done1778;
        case 3: goto done1778;
        case 4: goto done1779;
        default: goto done1778;
    }
done1779:;
    stream = 95u;
    goto done1777;
done1778:;
    stream = skip;
done1777:;
    store<U8>(value3, 0, stream);
    skip = value18 + (scratch4 | 3u);
    stream = load<U8>(skip, 0);
    switch ((stream - 43u)) {
        case 0: goto done1780;
        case 1: goto done1781;
        case 2: goto done1781;
        case 3: goto done1781;
        case 4: goto done1782;
        default: goto done1781;
    }
done1782:;
    context = 95u;
    goto done1780;
done1781:;
    context = stream;
done1780:;
    store<U8>(skip, 0, context);
    scratch4 = scratch4 + 4u;
    word0 = scratch4;
    if (word0 != value7) goto repeat1770;
branch1769:;
    value3 = scratch16 & 3u;
    if (!value3) goto branch1783;
repeat1784:;
    context = 45u;
    skip = scratch4 + value18;
    stream = load<U8>(skip, 0);
    switch ((stream - 43u)) {
        case 0: goto done1785;
        case 1: goto done1786;
        case 2: goto done1786;
        case 3: goto done1786;
        case 4: goto done1787;
        default: goto done1786;
    }
done1787:;
    context = 95u;
    goto done1785;
done1786:;
    context = stream;
done1785:;
    store<U8>(skip, 0, context);
    ++scratch4;
    ++value5;
    word0 = value5;
    if (word0 != value3) goto repeat1784;
branch1783:;
    scratch4 = load<U8>(scratch17, 75);
    stream = scratch4;
    word0 = stream;
    skip = load<U32>(scratch17, 64);
    context = load<U32>(scratch17, 68);
branch1768:;
    freeblock(scratch8);
    store<U32>(scratch17, 28, scratch15);
    value3 = scratch6 ? scratch12 : 5650760u;
    store<U32>(scratch17, 24, value3);
    store<U32>(scratch17, 20, scratch15);
    store<U32>(scratch17, 16, value3);
    store<U32>(scratch17, 4, value10);
    store<U32>(scratch17, 0, scratch9);
    word1 = context;
    context = S32(S8(stream)) < 0;
    store<U32>(scratch17, 12, (context ? word1 : scratch4));
    store<U32>(scratch17, 8, (context ? skip : (scratch17 + 64u)));
    word0 = browserint(4619999u, 443388u, scratch17);
    textview{scratch17, 64}.release();
done1758:;
    if (!load<U8>(5650716u, 0)) goto done1755;
    store<U32>(5650704u, 0, 0u);
    freeblock(load<U32>(5650712u, 0));
    textview{5650688u}.release();
    store<U32>(5650676u, 0, 0u);
    freeblock(load<U32>(5650684u, 0));
    store<U32>(5650660u, 0, 0u);
    freeblock(load<U32>(5650668u, 0));
    textview{5650644u}.release();
    store<U8>(5650716u, 0, 0u);
done1755:;
    clientmem::popframe(scratch17, 96);
branch1750:;
    freeblock(scratch14);
    goto done3;
done46:;
    word0 = frame;
    if (scratch12 >= (value3 + 1u)) {
        context = U32(load<U8>((value3 + scratch8), 0u));
        store<U32>(value5, 12, 1u);
        word1 = context & 1u;
        goto done1790;
    }
    word1 = 0u;
done1790:;
    store<U8>(word0, 0, word1);
    if (skip) goto done3;
    if (!load<U8>(5704632u, 0)) {
        owners551(5704536u);
        store<U32>(5704536u, 0, 4424084u);
        store<U8>(5704624u, 0, 0u);
        store<U8>(5704600u, 0, 0u);
        store<U32>(5704592u, 0, 0u);
        store<U8>(5704584u, 0, 0u);
        store<U8>(5704576u, 0, 0u);
        store<U16>(5704568u, 0, 0u);
        store<U32>(5704564u, 0, 0u);
        store<U16>(5704560u, 0, 0u);
        store<U8>(5704632u, 0, 1u);
    }
    if (!load<U8>(5704624u, 0)) goto done1792;
    store<U8>(5704616u, 0, U32(load<U8>(frame, 0)));
    if (!load<U8>(5704617u, 0)) {
        store<U8>(5704617u, 0, 1u);
    }
    decimal0 = clockms();
    if (decimal0 < (load<F64>(5704608u, 0) + 5000.0)) goto done1792;
    stream = U32(load<U8>(5704616u, 0));
    if (load<U8>(5704624u, 0)) {
        store<U8>(5704624u, 0, 0u);
    }
    store<U32>(5704564u, 0, 0u);
    context = U32(load<U8>(5704569u, 0));
    if (!stream) {
        if (!context) goto done1792;
        store<U8>(5704569u, 0, 0u);
        goto done1792;
    }
    store<U8>(5704568u, 0, stream);
    if (!context) {
        store<U8>(5704569u, 0, 1u);
    }
    store<U32>(5704592u, 0, 1065353216u);
    store<F64>(5704576u, 0, clockms());
    if (load<U8>(5704584u, 0)) goto done1792;
    store<U8>(5704584u, 0, 1u);
done1792:;
    goto done3;
done45:;
    store<U8>(frame, 24, 0u);
    store<U64>(frame, 33, 0ull);
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 12, 0ull);
    store<U64>(frame, 52, 0ull);
    store<U64>(frame, 60, 0ull);
    store<U64>(frame, 65, 0ull);
    store<U32>(frame, 104, 0u);
    store<U64>(frame, 28, 0ull);
    store<U8>(frame, 0, 0u);
    store<U64>(frame, 84, 0ull);
    store<U64>(frame, 4, 0ull);
    store<U64>(frame, 44, 0ull);
    store<U64>(frame, 96, 0ull);
    store<U32>(frame, 92, 4294967295u);
    value7 = 0u;
    value3 = 0u;
    scratch16 = clientmem::pushframe(160);
    scratch12 = scratch16 + 32u;
    store<U8>(scratch12, 0, 0u);
    store<U64>(scratch16, 41, 0ull);
    store<U8>(scratch16, 88, 0u);
    store<U64>(scratch16, 20, 0ull);
    store<U64>(scratch16, 60, 0ull);
    store<U64>(scratch16, 68, 0ull);
    store<U64>(scratch16, 73, 0ull);
    store<U32>(scratch16, 112, 0u);
    store<U64>(scratch16, 36, 0ull);
    store<U8>(scratch16, 8, 0u);
    store<U64>(scratch16, 92, 0ull);
    store<U64>(scratch16, 12, 0ull);
    store<U64>(scratch16, 52, 0ull);
    store<U64>(scratch16, 104, 0ull);
    store<U32>(scratch16, 100, 4294967295u);
    scratch6 = value5;
    value10 = load<U32>(scratch6, 0);
    scratch9 = load<U32>(value5, 8);
    stream = scratch9 + 1u;
    word0 = stream;
    scratch15 = load<U32>(value5, 4);
    word1 = scratch15;
    if (word0 > word1) {
        value5 = load<U32>(scratch6, 12);
        goto done1801;
    }
    value7 = U32(load<U8>((scratch9 + value10), 0u));
    scratch4 = load<U32>(scratch6, 12);
    value5 = scratch4 + 1u;
    store<U32>(scratch6, 12, value5);
    scratch4 = (1u << (scratch4 & 31)) & value7;
    if (!(value5 == 8u)) {
        value7 = U32(scratch4 != 0u);
    done1801:;
        store<U8>(scratch16, 8, value7);
        value19 = scratch6 + 12u;
        if (!value5) {
            value7 = stream;
            stream = scratch9;
            goto done1799;
        }
        value5 = 0u;
        store<U32>(scratch6, 12, 0u);
        store<U32>(scratch6, 8, stream);
        scratch4 = scratch9 + 2u;
        word0 = scratch4;
        if (word0 > scratch15) goto done1797;
        store<U32>(scratch6, 8, scratch4);
        stream = load<S8>((stream + value10), 0u);
        value5 = stream & 127u;
        if (S32(stream) >= 0) {
            stream = scratch4;
            goto done1797;
        }
        if (scratch4 != scratch15) goto done1798;
        stream = scratch4;
        goto done1797;
    }
    value19 = scratch6 + 12u;
    store<U32>(value19, 0, 0u);
    store<U32>(scratch6, 8, stream);
    store<U8>(scratch16, 8, U32(scratch4 != 0u));
    value7 = scratch9 + 2u;
done1799:;
    value5 = 0u;
    if (value7 > scratch15) goto done1797;
    store<U32>(scratch6, 8, value7);
    stream = load<S8>((stream + value10), 0u);
    value5 = stream & 127u;
    if (S32(stream) >= 0) {
        stream = value7;
        goto done1797;
    }
    if (value7 == scratch15) {
        stream = value7;
        goto done1797;
    }
    scratch4 = 0u;
    stream = value7 + 1u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = value7;
        goto done1807;
    }
    store<U32>(scratch6, 8, stream);
    scratch4 = U32(load<U8>((value7 + value10), 0u));
done1807:;
    value5 = ((scratch4 & 127u) << 7) | value5;
    if (S32(S8(scratch4)) >= 0) goto done1797;
    if (stream == scratch15) goto done1797;
    value7 = 0u;
    scratch4 = stream + 1u;
    word1 = scratch4;
    if (scratch15 < word1) {
        scratch4 = stream;
        goto done1809;
    }
    store<U32>(scratch6, 8, scratch4);
    value7 = U32(load<U8>((stream + value10), 0u));
done1809:;
    value5 = ((value7 & 127u) << 14) | value5;
    if (S32(S8(value7)) >= 0) {
        stream = scratch4;
        goto done1797;
    }
    if (scratch4 == scratch15) {
        stream = scratch4;
        goto done1797;
    }
    stream = 0u;
    value7 = scratch4 + 1u;
    word1 = value7;
    if (scratch15 < word1) {
        value7 = scratch4;
        goto done1813;
    }
    store<U32>(scratch6, 8, value7);
    stream = U32(load<U8>((scratch4 + value10), 0u));
done1813:;
    value5 = ((stream & 127u) << 21) | value5;
    if (S32(S8(stream)) >= 0) {
        stream = value7;
        goto done1797;
    }
    if (value7 == scratch15) {
        stream = value7;
        goto done1797;
    }
    scratch4 = 0u;
    stream = value7 + 1u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = value7;
        goto done1817;
    }
    store<U32>(scratch6, 8, stream);
    scratch4 = U32(load<U8>((value7 + value10), 0u));
done1817:;
    value5 = (scratch4 << 28) | value5;
    goto done1797;
done1798:;
    stream = scratch9 + 3u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = scratch4;
        goto done1819;
    }
    store<U32>(scratch6, 8, stream);
    value3 = U32(load<U8>((scratch4 + value10), 0u));
done1819:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done1797;
    if (stream == scratch15) goto done1797;
    value7 = 0u;
    scratch4 = stream + 1u;
    word1 = scratch4;
    if (scratch15 < word1) {
        scratch4 = stream;
        goto done1821;
    }
    store<U32>(scratch6, 8, scratch4);
    value7 = U32(load<U8>((stream + value10), 0u));
done1821:;
    value5 = ((value7 & 127u) << 14) | value5;
    if (S32(S8(value7)) >= 0) {
        stream = scratch4;
        goto done1797;
    }
    if (scratch4 == scratch15) {
        stream = scratch4;
        goto done1797;
    }
    stream = 0u;
    value7 = scratch4 + 1u;
    word1 = value7;
    if (scratch15 < word1) {
        value7 = scratch4;
        goto done1825;
    }
    store<U32>(scratch6, 8, value7);
    stream = U32(load<U8>((scratch4 + value10), 0u));
done1825:;
    value5 = ((stream & 127u) << 21) | value5;
    if (S32(S8(stream)) >= 0) {
        stream = value7;
        goto done1797;
    }
    if (value7 == scratch15) {
        stream = value7;
        goto done1797;
    }
    scratch4 = 0u;
    stream = value7 + 1u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = value7;
        goto done1829;
    }
    store<U32>(scratch6, 8, stream);
    scratch4 = U32(load<U8>((value7 + value10), 0u));
done1829:;
    value5 = (scratch4 << 28) | value5;
done1797:;
    store<U32>(scratch16, 12, value5);
    scratch8 = scratch16 + 16u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch15 < word1) {
        value3 = stream;
        goto done1833;
    }
    store<U32>(scratch6, 8, value3);
    scratch4 = load<S8>((stream + value10), 0u);
    value5 = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done1835;
    if (value3 == scratch15) goto done1835;
    scratch4 = 0u;
    stream = stream + 2u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = value3;
        goto done1836;
    }
    store<U32>(scratch6, 8, stream);
    scratch4 = U32(load<U8>((value3 + value10), 0u));
done1836:;
    value5 = ((scratch4 & 127u) << 7) | value5;
    if (S32(S8(scratch4)) >= 0) {
        value3 = stream;
        goto done1835;
    }
    if (stream == scratch15) {
        value3 = stream;
        goto done1835;
    }
    scratch4 = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch15 < word1) {
        value3 = stream;
        goto done1840;
    }
    store<U32>(scratch6, 8, value3);
    scratch4 = U32(load<U8>((stream + value10), 0u));
done1840:;
    value5 = ((scratch4 & 127u) << 14) | value5;
    if (S32(S8(scratch4)) >= 0) goto done1835;
    if (value3 == scratch15) goto done1835;
    scratch4 = 0u;
    stream = value3 + 1u;
    word1 = stream;
    if (scratch15 < word1) {
        stream = value3;
        goto done1842;
    }
    store<U32>(scratch6, 8, stream);
    scratch4 = U32(load<U8>((value3 + value10), 0u));
done1842:;
    value5 = ((scratch4 & 127u) << 21) | value5;
    if (S32(S8(scratch4)) >= 0) {
        value3 = stream;
        goto done1835;
    }
    if (stream == scratch15) {
        value3 = stream;
        goto done1835;
    }
    scratch4 = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch15 < word1) {
        value3 = stream;
        goto done1846;
    }
    store<U32>(scratch6, 8, value3);
    scratch4 = U32(load<U8>((stream + value10), 0u)) << 28;
done1846:;
    value5 = scratch4 | value5;
done1835:;
    if (value5 > 1u) goto done1831;
    if (!value5) {
    done1833:;
        store<U32>(scratch16, 120, 0u);
        stream = value3 + value10;
        scratch4 = stream;
        word0 = scratch4;
        if (value3 >= scratch15) goto done1848;
        scratch9 = value10 + scratch15;
        value5 = value3;
        scratch4 = stream;
        do {
            value7 = value5 + 1u;
            store<U32>(scratch6, 8, value7);
            if (!U32(load<U8>((value5 + value10), 0u))) goto done1848;
            ++scratch4;
            value5 = value7;
            word0 = value5;
        } while (word0 != scratch15);
        scratch4 = scratch9;
    done1848:;
        scratch9 = scratch4 - stream;
        word0 = scratch9;
        if (word0 >= 4294967280u) goto done2;
        if (scratch9 <= 10u) {
            store<U8>(scratch16, 147, scratch9);
            value5 = scratch16 + 136u;
            goto done1850;
        }
        value7 = (scratch9 + 16u) & 4294967280u;
        value5 = newblock(value7);
        store<U32>(scratch16, 144, (value7 | 2147483648u));
        store<U32>(scratch16, 136, value5);
        store<U32>(scratch16, 140, scratch9);
    done1850:;
        if (stream == scratch4) goto done1852;
        scratch9 = (scratch4 - (value3 + value10)) & 7u;
        if (scratch9) {
            value7 = 0u;
            do {
                store<U8>(value5, 0, U32(load<U8>(stream, 0)));
                ++value5;
                ++stream;
                ++value7;
                word0 = value7;
            } while (word0 != scratch9);
        }
        if ((((value3 ^ 4294967295u) + scratch4) - value10) < 7u) goto done1852;
        do {
            store<U8>(value5, 0, U32(load<U8>(stream, 0)));
            store<U8>(value5, 1, U32(load<U8>(stream, 1)));
            store<U8>(value5, 2, U32(load<U8>(stream, 2)));
            store<U8>(value5, 3, U32(load<U8>(stream, 3)));
            store<U8>(value5, 4, U32(load<U8>(stream, 4)));
            store<U8>(value5, 5, U32(load<U8>(stream, 5)));
            store<U8>(value5, 6, U32(load<U8>(stream, 6)));
            store<U8>(value5, 7, U32(load<U8>(stream, 7)));
            value5 = value5 + 8u;
            stream = stream + 8u;
            word0 = stream;
        } while (word0 != scratch4);
    done1852:;
        store<U8>(value5, 0, 0u);
        store<U32>(scratch16, 152, load<U32>(scratch16, 140));
        store<U32>(scratch16, 155, load<U32>(scratch16, 143));
        scratch4 = load<U32>(scratch16, 136);
        stream = U32(load<U8>(scratch16, 147));
        value3 = load<U8>(scratch16, 32);
        word0 = value3;
        if (word0 != 255u) {
            if (!value3) {
                textview{scratch16, 16}.release();
                store<U32>(scratch16, 20, load<U32>(scratch16, 152));
                store<U32>(scratch16, 23, load<U32>(scratch16, 155));
                store<U32>(scratch16, 16, scratch4);
                scratch12 = scratch16 + 120u;
                goto done1856;
            }
            store<U64>(scratch16, 136, load<U64>(4521520u, 0));
            word0 = scratch16 + 128u;
            word1 = scratch8;
            word2 = load<U32>(((scratch16 + 136u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U32>(scratch16, 20, load<U32>(scratch16, 152));
        store<U32>(scratch16, 23, load<U32>(scratch16, 155));
        store<U32>(scratch16, 16, scratch4);
        store<U8>(scratch16, 32, 255u);
    done1856:;
        store<U8>(scratch16, 27, stream);
        store<U8>(scratch12, 0, 0u);
        goto done1831;
    }
    stream = 0u;
    store<U32>(scratch16, 148, 0u);
    store<U64>(scratch16, 140, 0ull);
    scratch9 = (scratch16 + 136u) | 4u;
    value7 = load<U32>(scratch6, 8);
    scratch4 = value7 + 1u;
    word0 = scratch4;
    if (word0 > scratch15) goto done1860;
    store<U32>(scratch6, 8, scratch4);
    value3 = load<S8>((value7 + value10), 0u);
    stream = value3 & 127u;
    if (S32(value3) >= 0) goto done1860;
    if (scratch4 == scratch15) goto done1860;
    value3 = 0u;
    value7 = value7 + 2u;
    word1 = value7;
    if (scratch15 < word1) {
        value7 = scratch4;
        goto done1861;
    }
    store<U32>(scratch6, 8, value7);
    value3 = U32(load<U8>((scratch4 + value10), 0u));
done1861:;
    stream = ((value3 & 127u) << 7) | stream;
    if (S32(S8(value3)) >= 0) goto done1860;
    if (value7 == scratch15) goto done1860;
    value3 = 0u;
    value5 = value7 + 1u;
    word1 = value5;
    if (scratch15 < word1) {
        value5 = value7;
        goto done1863;
    }
    store<U32>(scratch6, 8, value5);
    value3 = U32(load<U8>((value7 + value10), 0u));
done1863:;
    stream = ((value3 & 127u) << 14) | stream;
    if (S32(S8(value3)) >= 0) goto done1860;
    if (value5 == scratch15) goto done1860;
    value7 = 0u;
    value3 = value5 + 1u;
    word1 = value3;
    if (scratch15 < word1) {
        value3 = value5;
        goto done1865;
    }
    store<U32>(scratch6, 8, value3);
    value7 = U32(load<U8>((value5 + value10), 0u));
done1865:;
    stream = ((value7 & 127u) << 21) | stream;
    if (S32(S8(value7)) >= 0) goto done1860;
    if (value3 == scratch15) goto done1860;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (scratch15 >= word1) {
        store<U32>(scratch6, 8, scratch4);
        word0 = U32(load<U8>((value3 + value10), 0u)) << 28;
        goto done1867;
    }
    word0 = 0u;
done1867:;
    stream = word0 | stream;
done1860:;
    store<U32>(scratch16, 136, stream);
    owners1538(scratch6, scratch9);
    stream = load<U8>(scratch16, 32);
    word0 = stream;
    if (word0 != 255u) {
        if (stream == 1u) {
            store<U32>(scratch16, 20, 0u);
            store<U32>(scratch16, 16, load<U32>(scratch16, 136));
            freeblock(load<U32>(scratch16, 28));
            store<U32>(scratch16, 20, load<U32>(scratch16, 140));
            store<U64>(scratch16, 24, load<U64>(scratch16, 144));
            goto done1868;
        }
        store<U64>(scratch16, 152, load<U64>(4521520u, 0));
        word0 = scratch16 + 120u;
        word1 = scratch8;
        word2 = load<U32>(((scratch16 + 152u) + (stream << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U64>(scratch16, 24, load<U64>(scratch16, 144));
    store<U64>(scratch16, 16, load<U64>(scratch16, 136));
    store<U8>(scratch16, 32, 1u);
done1868:;
    freeblock(0u);
done1831:;
    scratch15 = scratch16 + 36u;
    scratch9 = load<U32>(scratch6, 0);
    scratch12 = load<U32>(scratch6, 4);
    if (load<U32>(scratch6, 12)) {
        store<U32>(scratch6, 12, 0u);
        scratch4 = load<U32>(scratch6, 8);
        value3 = scratch4 + 1u;
        store<U32>(scratch6, 8, value3);
        stream = scratch4 + 2u;
        word1 = stream;
        if (scratch12 < word1) {
            browserhooks1536(scratch6, scratch15, 0u);
            goto done1871;
        }
        store<U32>(scratch6, 8, stream);
        value3 = load<S8>((value3 + scratch9), 0u);
        value5 = value3 & 127u;
        if (S32(value3) >= 0) goto done1872;
        if (stream == scratch12) goto done1872;
        value3 = 0u;
        value7 = scratch4 + 3u;
        word0 = value7;
        if (word0 <= scratch12) goto done1874;
        value7 = stream;
        goto done1873;
    }
    value7 = load<U32>(scratch6, 8);
    scratch4 = value7 + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        browserhooks1536(scratch6, scratch15, 0u);
        goto done1871;
    }
    store<U32>(scratch6, 8, scratch4);
    stream = load<S8>((value7 + scratch9), 0u);
    value5 = stream & 127u;
    if (S32(stream) >= 0) goto done1872;
    if (scratch4 == scratch12) goto done1872;
    value3 = 0u;
    stream = value7 + 2u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = scratch4;
        goto done1878;
    }
    store<U32>(scratch6, 8, stream);
    value3 = U32(load<U8>((scratch4 + scratch9), 0u));
done1878:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done1872;
    if (stream == scratch12) goto done1872;
    value3 = 0u;
    value7 = stream + 1u;
    word1 = value7;
    if (scratch12 < word1) {
        value7 = stream;
        goto done1880;
    }
    store<U32>(scratch6, 8, value7);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1880:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) goto done1872;
    if (value7 == scratch12) goto done1872;
    stream = 0u;
    value3 = value7 + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = value7;
        goto done1882;
    }
    store<U32>(scratch6, 8, value3);
    stream = U32(load<U8>((value7 + scratch9), 0u));
done1882:;
    value5 = ((stream & 127u) << 21) | value5;
    if (S32(S8(stream)) >= 0) goto done1872;
    if (value3 == scratch12) goto done1872;
    stream = value3 + 1u;
    word1 = stream;
    if (scratch12 >= word1) {
        store<U32>(scratch6, 8, stream);
        word0 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done1884;
    }
    word0 = 0u;
done1884:;
    value5 = word0 | value5;
    goto done1872;
done1874:;
    store<U32>(scratch6, 8, value7);
    value3 = U32(load<U8>((stream + scratch9), 0u));
done1873:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done1872;
    if (value7 == scratch12) goto done1872;
    value3 = 0u;
    stream = value7 + 1u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = value7;
        goto done1885;
    }
    store<U32>(scratch6, 8, stream);
    value3 = U32(load<U8>((value7 + scratch9), 0u));
done1885:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) goto done1872;
    if (stream == scratch12) goto done1872;
    value7 = 0u;
    value3 = stream + 1u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = stream;
        goto done1887;
    }
    store<U32>(scratch6, 8, value3);
    value7 = U32(load<U8>((stream + scratch9), 0u));
done1887:;
    value5 = ((value7 & 127u) << 21) | value5;
    if (S32(S8(value7)) >= 0) goto done1872;
    if (value3 == scratch12) goto done1872;
    stream = value3 + 1u;
    word1 = stream;
    if (scratch12 >= word1) {
        store<U32>(scratch6, 8, stream);
        word0 = U32(load<U8>((value3 + scratch9), 0u)) << 28;
        goto done1889;
    }
    word0 = 0u;
done1889:;
    value5 = word0 | value5;
done1872:;
    if (value5 > 1u) goto done1871;
    browserhooks1536(scratch6, scratch15, value5);
    if (value5 != 1u) goto done1871;
    recordwriters856((scratch16 + 136u), scratch6);
    stream = U32(load<U16>(scratch16, 136));
    value3 = load<U8>(scratch16, 48);
    word0 = value3;
    if (word0 != 255u) {
        if (value3 == 1u) goto done1890;
        store<U64>(scratch16, 136, load<U64>(4521512u, 0));
        word0 = scratch16 + 152u;
        word1 = scratch15;
        word2 = load<U32>(((scratch16 + 136u) + (value3 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch16, 48, 1u);
done1890:;
    store<U16>(scratch16, 36, stream);
done1871:;
    if (!load<U32>(value19, 0)) {
        value3 = load<U32>(scratch6, 8);
        goto done1892;
    }
    store<U32>(value19, 0, 0u);
    value3 = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, value3);
done1892:;
    value10 = load<U32>(scratch6, 0);
    stream = value10 + value3;
    scratch4 = stream;
    word0 = scratch4;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (value3 >= word1) goto done1894;
    scratch9 = value10 + scratch12;
    value5 = value3;
    scratch4 = stream;
    do {
        value7 = value5 + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((value5 + value10), 0u))) goto done1894;
        ++scratch4;
        value5 = value7;
        word0 = value5;
    } while (word0 != scratch12);
    scratch4 = scratch9;
done1894:;
    scratch9 = scratch4 - stream;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch16, 147, scratch9);
        value5 = scratch16 + 136u;
        goto done1896;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    value5 = newblock(value7);
    store<U32>(scratch16, 144, (value7 | 2147483648u));
    store<U32>(scratch16, 136, value5);
    store<U32>(scratch16, 140, scratch9);
done1896:;
    if (stream == scratch4) goto done1898;
    scratch9 = (scratch4 - (value3 + value10)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(value5, 0, U32(load<U8>(stream, 0)));
            ++value5;
            ++stream;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((value3 ^ 4294967295u) + scratch4) - value10) < 7u) goto done1898;
    do {
        store<U8>(value5, 0, U32(load<U8>(stream, 0)));
        store<U8>(value5, 1, U32(load<U8>(stream, 1)));
        store<U8>(value5, 2, U32(load<U8>(stream, 2)));
        store<U8>(value5, 3, U32(load<U8>(stream, 3)));
        store<U8>(value5, 4, U32(load<U8>(stream, 4)));
        store<U8>(value5, 5, U32(load<U8>(stream, 5)));
        store<U8>(value5, 6, U32(load<U8>(stream, 6)));
        store<U8>(value5, 7, U32(load<U8>(stream, 7)));
        value5 = value5 + 8u;
        stream = stream + 8u;
        word0 = stream;
    } while (word0 != scratch4);
done1898:;
    store<U8>(value5, 0, 0u);
    textview{scratch16, 52}.release();
    store<U64>(scratch16, 52, load<U64>(scratch16, 136));
    store<U32>(scratch16, 60, load<U32>(scratch16, 144));
    if (!load<U32>(value19, 0)) {
        stream = load<U32>(scratch6, 8);
        goto done1903;
    }
    store<U32>(value19, 0, 0u);
    stream = load<U32>(scratch6, 8) + 1u;
    store<U32>(scratch6, 8, stream);
done1903:;
    value10 = load<U32>(scratch6, 0);
    value5 = 0u;
    value3 = stream + 4u;
    word0 = value3;
    scratch12 = load<U32>(scratch6, 4);
    word1 = scratch12;
    if (word0 > word1) {
        value3 = stream;
        goto done1905;
    }
    scratch4 = stream + 1u;
    store<U32>(scratch6, 8, scratch4);
    scratch9 = U32(load<U8>((stream + value10), 0u));
    value5 = stream + 2u;
    store<U32>(scratch6, 8, value5);
    value7 = U32(load<U8>((scratch4 + value10), 0u));
    scratch4 = stream + 3u;
    store<U32>(scratch6, 8, scratch4);
    stream = U32(load<U8>((value5 + value10), 0u));
    store<U32>(scratch6, 8, value3);
    value5 = ((scratch9 | (value7 << 8)) | (stream << 16)) | (U32(load<U8>((scratch4 + value10), 0u)) << 24);
done1905:;
    store<U32>(scratch16, 64, U32(__builtin_rotateleft32(value5, 15u)));
    stream = value3 + value10;
    scratch4 = stream;
    word0 = scratch4;
    if (value3 >= scratch12) goto done1907;
    scratch9 = value10 + scratch12;
    value5 = value3;
    scratch4 = stream;
    do {
        value7 = value5 + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((value5 + value10), 0u))) goto done1907;
        ++scratch4;
        value5 = value7;
        word0 = value5;
    } while (word0 != scratch12);
    scratch4 = scratch9;
done1907:;
    scratch9 = scratch4 - stream;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch16, 147, scratch9);
        value5 = scratch16 + 136u;
        goto done1909;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    value5 = newblock(value7);
    store<U32>(scratch16, 144, (value7 | 2147483648u));
    store<U32>(scratch16, 136, value5);
    store<U32>(scratch16, 140, scratch9);
done1909:;
    if (stream == scratch4) goto done1911;
    scratch9 = (scratch4 - (value3 + value10)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(value5, 0, U32(load<U8>(stream, 0)));
            ++value5;
            ++stream;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((value3 ^ 4294967295u) + scratch4) - value10) < 7u) goto done1911;
    do {
        store<U8>(value5, 0, U32(load<U8>(stream, 0)));
        store<U8>(value5, 1, U32(load<U8>(stream, 1)));
        store<U8>(value5, 2, U32(load<U8>(stream, 2)));
        store<U8>(value5, 3, U32(load<U8>(stream, 3)));
        store<U8>(value5, 4, U32(load<U8>(stream, 4)));
        store<U8>(value5, 5, U32(load<U8>(stream, 5)));
        store<U8>(value5, 6, U32(load<U8>(stream, 6)));
        store<U8>(value5, 7, U32(load<U8>(stream, 7)));
        value5 = value5 + 8u;
        stream = stream + 8u;
        word0 = stream;
    } while (word0 != scratch4);
done1911:;
    store<U8>(value5, 0, 0u);
    textview{scratch16, 68}.release();
    store<U64>(scratch16, 68, load<U64>(scratch16, 136));
    store<U32>(scratch16, 76, load<U32>(scratch16, 144));
    value5 = load<U32>(scratch6, 8);
    stream = value5 + 1u;
    word0 = stream;
    value10 = load<U32>(scratch6, 4);
    word1 = value10;
    if (word0 > word1) goto done1918;
    scratch9 = load<U32>(scratch6, 0);
    scratch4 = U32(load<U8>((scratch9 + value5), 0u));
    value3 = load<U32>(scratch6, 12);
    value7 = value3 + 1u;
    store<U32>(scratch6, 12, value7);
    value3 = scratch4 & (1u << (value3 & 31));
    if (value7 == 8u) {
        store<U32>(value19, 0, 0u);
        store<U32>(scratch6, 8, stream);
        if (!(value3 & 255u)) goto done1917;
        store<U8>(scratch16, 88, 1u);
        store<U64>(scratch16, 80, 0ull);
        goto done1920;
    }
    if (!(value3 & 255u)) goto done1918;
    store<U8>(scratch16, 88, 1u);
    store<U64>(scratch16, 80, 0ull);
    if (value7) {
        store<U32>(value19, 0, 0u);
        store<U32>(scratch6, 8, stream);
    done1920:;
        value5 = stream;
    }
    value7 = 0u;
    scratch4 = value5 + 4u;
    word1 = scratch4;
    if (value10 < word1) {
        stream = scratch4;
        scratch4 = value5;
        word0 = 0u;
        goto done1922;
    }
    value30 = load<F32>((value5 + scratch9), 0u);
    store<U32>(scratch6, 8, scratch4);
    stream = value5 + 8u;
    word2 = __builtin_bit_cast(U32, value30);
    magnitude12 = __builtin_fabsf(value30);
    word3 = magnitude12 >= __builtin_inff();
    word1 = word3 ? 0u : word2;
    word2 = magnitude12 < 1.1754944e-38f;
    word0 = word2 ? 0u : U32(U32(value30 == value30) ? word1 : 0u);
done1922:;
    value3 = word0;
    if (stream > value10) {
        stream = scratch4;
        goto done1924;
    }
    value30 = load<F32>((scratch4 + scratch9), 0u);
    store<U32>(scratch6, 8, stream);
    word2 = __builtin_bit_cast(U32, value30);
    magnitude13 = __builtin_fabsf(value30);
    word3 = magnitude13 >= __builtin_inff();
    word1 = word3 ? 0u : word2;
    word2 = magnitude13 < 1.1754944e-38f;
    value7 = U32(word2 ? 0u : U32(U32(value30 == value30) ? word1 : 0u));
done1924:;
    store<U32>(scratch16, 84, value7);
    store<U32>(scratch16, 80, value3);
    goto done1916;
done1918:;
    stream = value5;
done1917:;
    if (!load<U8>(scratch16, 88)) goto done1916;
    store<U8>(scratch16, 88, 0u);
done1916:;
    if (load<U32>(value19, 0)) {
        store<U32>(value19, 0, 0u);
        ++stream;
        store<U32>(scratch6, 8, stream);
    }
    scratch14 = load<U32>(scratch6, 0);
    scratch4 = 0u;
    value5 = stream + 4u;
    word1 = value5;
    if (value10 < word1) {
        value3 = value5;
        value5 = stream;
        value7 = 0u;
        goto done1927;
    }
    value7 = stream + 1u;
    store<U32>(scratch6, 8, value7);
    scratch12 = U32(load<U8>((stream + scratch14), 0u));
    value3 = stream + 2u;
    store<U32>(scratch6, 8, value3);
    scratch9 = U32(load<U8>((value7 + scratch14), 0u));
    value7 = stream + 3u;
    store<U32>(scratch6, 8, value7);
    value3 = U32(load<U8>((value3 + scratch14), 0u));
    store<U32>(scratch6, 8, value5);
    value7 = ((scratch12 | (scratch9 << 8)) | (value3 << 16)) | (U32(load<U8>((value7 + scratch14), 0u)) << 24);
    value3 = stream + 8u;
done1927:;
    store<U32>(scratch16, 92, U32(__builtin_rotateleft32(value7, 15u)));
    if (value3 > value10) {
        value3 = value5;
        goto done1929;
    }
    scratch4 = value5 + 1u;
    store<U32>(scratch6, 8, scratch4);
    scratch9 = U32(load<U8>((value5 + scratch14), 0u));
    stream = value5 + 2u;
    store<U32>(scratch6, 8, stream);
    value7 = U32(load<U8>((scratch4 + scratch14), 0u));
    scratch4 = value5 + 3u;
    store<U32>(scratch6, 8, scratch4);
    stream = U32(load<U8>((stream + scratch14), 0u));
    store<U32>(scratch6, 8, value3);
    scratch4 = ((scratch9 | (value7 << 8)) | (stream << 16)) | (U32(load<U8>((scratch4 + scratch14), 0u)) << 24);
done1929:;
    store<U32>(scratch16, 96, U32(__builtin_rotateleft32(scratch4, 15u)));
    stream = 0u;
    value7 = value3 + 1u;
    word0 = value7;
    if (word0 > value10) goto done1931;
    store<U32>(scratch6, 8, value7);
    scratch4 = load<S8>((value3 + scratch14), 0u);
    stream = scratch4 & 127u;
    if (S32(scratch4) >= 0) {
        value3 = value7;
        goto done1931;
    }
    if (value7 == value10) {
        value3 = value7;
        goto done1931;
    }
    scratch4 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (value10 < word1) {
        value3 = value7;
        goto done1934;
    }
    store<U32>(scratch6, 8, value3);
    scratch4 = U32(load<U8>((value7 + scratch14), 0u));
done1934:;
    stream = ((scratch4 & 127u) << 7) | stream;
    if (S32(S8(scratch4)) >= 0) goto done1931;
    if (value3 == value10) goto done1931;
    scratch4 = 0u;
    value5 = value3 + 1u;
    word1 = value5;
    if (value10 < word1) {
        value5 = value3;
        goto done1936;
    }
    store<U32>(scratch6, 8, value5);
    scratch4 = U32(load<U8>((value3 + scratch14), 0u));
done1936:;
    stream = ((scratch4 & 127u) << 14) | stream;
    if (S32(S8(scratch4)) >= 0) {
        value3 = value5;
        goto done1931;
    }
    if (value5 == value10) {
        value3 = value5;
        goto done1931;
    }
    value7 = 0u;
    scratch4 = value5 + 1u;
    word1 = scratch4;
    if (value10 < word1) {
        scratch4 = value5;
        goto done1940;
    }
    store<U32>(scratch6, 8, scratch4);
    value7 = U32(load<U8>((value5 + scratch14), 0u));
done1940:;
    stream = ((value7 & 127u) << 21) | stream;
    if (S32(S8(value7)) >= 0) {
        value3 = scratch4;
        goto done1931;
    }
    if (scratch4 == value10) {
        value3 = scratch4;
        goto done1931;
    }
    value5 = 0u;
    value3 = scratch4 + 1u;
    word1 = value3;
    if (value10 < word1) {
        value3 = scratch4;
        goto done1944;
    }
    store<U32>(scratch6, 8, value3);
    value5 = U32(load<U8>((scratch4 + scratch14), 0u)) << 28;
done1944:;
    stream = stream | value5;
done1931:;
    store<U32>(scratch16, 100, stream);
    stream = value3 + scratch14;
    scratch4 = stream;
    word0 = scratch4;
    if (value3 >= value10) goto done1946;
    scratch9 = value10 + scratch14;
    value5 = value3;
    scratch4 = stream;
    do {
        value7 = value5 + 1u;
        store<U32>(scratch6, 8, value7);
        if (!U32(load<U8>((value5 + scratch14), 0u))) goto done1946;
        ++scratch4;
        value5 = value7;
        word0 = value5;
    } while (word0 != value10);
    scratch4 = scratch9;
done1946:;
    scratch9 = scratch4 - stream;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done2;
    if (scratch9 <= 10u) {
        store<U8>(scratch16, 147, scratch9);
        value5 = scratch16 + 136u;
        goto done1948;
    }
    value7 = (scratch9 + 16u) & 4294967280u;
    value5 = newblock(value7);
    store<U32>(scratch16, 144, (value7 | 2147483648u));
    store<U32>(scratch16, 136, value5);
    store<U32>(scratch16, 140, scratch9);
done1948:;
    if (stream == scratch4) goto done1950;
    scratch9 = (scratch4 - (value3 + scratch14)) & 7u;
    if (scratch9) {
        value7 = 0u;
        do {
            store<U8>(value5, 0, U32(load<U8>(stream, 0)));
            ++value5;
            ++stream;
            ++value7;
            word0 = value7;
        } while (word0 != scratch9);
    }
    if ((((value3 ^ 4294967295u) + scratch4) - scratch14) < 7u) goto done1950;
    do {
        store<U8>(value5, 0, U32(load<U8>(stream, 0)));
        store<U8>(value5, 1, U32(load<U8>(stream, 1)));
        store<U8>(value5, 2, U32(load<U8>(stream, 2)));
        store<U8>(value5, 3, U32(load<U8>(stream, 3)));
        store<U8>(value5, 4, U32(load<U8>(stream, 4)));
        store<U8>(value5, 5, U32(load<U8>(stream, 5)));
        store<U8>(value5, 6, U32(load<U8>(stream, 6)));
        store<U8>(value5, 7, U32(load<U8>(stream, 7)));
        value5 = value5 + 8u;
        stream = stream + 8u;
        word0 = stream;
    } while (word0 != scratch4);
done1950:;
    store<U8>(value5, 0, 0u);
    textview{scratch16, 104}.release();
    store<U64>(scratch16, 104, load<U64>(scratch16, 136));
    store<U32>(scratch16, 112, load<U32>(scratch16, 144));
    store<U64>(frame, 0, load<U64>(scratch16, 8));
    scratch4 = frame + 8u;
    value3 = U32(load<U8>(scratch16, 32));
    stream = load<U8>(frame, 24);
    word0 = stream;
    if (word0 == 255u) {
        if (value3 == 255u) goto done1955;
        goto done1956;
    }
    if (value3 != 255u) goto done1956;
    store<U64>(scratch16, 136, load<U64>(4521520u, 0));
    word0 = scratch16 + 152u;
    word1 = scratch4;
    word2 = load<U32>(((scratch16 + 136u) + (stream << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(frame, 24, 255u);
    goto done1955;
done1956:;
    store<U32>(scratch16, 152, scratch4);
    store<U64>(scratch16, 136, load<U64>(4557704u, 0));
    word0 = scratch16 + 152u;
    word1 = scratch4;
    word2 = scratch8;
    word3 = load<U32>(((scratch16 + 136u) + (value3 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done1955:;
    scratch4 = frame + 28u;
    value3 = U32(load<U8>(scratch16, 48));
    stream = load<U8>(frame, 40);
    word0 = stream;
    if (word0 == 255u) {
        if (value3 == 255u) goto done1958;
        goto done1959;
    }
    if (value3 != 255u) goto done1959;
    store<U64>(scratch16, 136, load<U64>(4521512u, 0));
    word0 = scratch16 + 152u;
    word1 = scratch4;
    word2 = load<U32>(((scratch16 + 136u) + (stream << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(frame, 40, 255u);
    goto done1958;
done1959:;
    store<U32>(scratch16, 152, scratch4);
    store<U64>(scratch16, 136, load<U64>(4557712u, 0));
    word0 = scratch16 + 152u;
    word1 = scratch4;
    word2 = scratch15;
    word3 = load<U32>(((scratch16 + 136u) + (value3 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done1958:;
    textview{frame, 44}.release();
    store<U64>(frame, 44, load<U64>(scratch16, 52));
    store<U32>(frame, 52, load<U32>(scratch16, 60));
    store<U8>(scratch16, 52, 0u);
    store<U8>(scratch16, 63, 0u);
    store<U32>(frame, 56, load<U32>(scratch16, 64));
    textview{frame, 60}.release();
    store<U64>(frame, 60, load<U64>(scratch16, 68));
    store<U32>(frame, 68, load<U32>(scratch16, 76));
    store<U8>(scratch16, 68, 0u);
    store<U8>(scratch16, 79, 0u);
    store<U64>(frame, 88, load<U64>(scratch16, 96));
    store<U64>(frame, 80, load<U64>(scratch16, 88));
    store<U64>(frame, 72, load<U64>(scratch16, 80));
    if (S32(load<S8>(frame, 107)) < 0) {
        freeblock(load<U32>(frame, 96));
        stream = U32(load<S8>(scratch16, 79));
        store<U32>(frame, 104, load<U32>(scratch16, 112));
        store<U64>(frame, 96, load<U64>(scratch16, 104));
        store<U8>(scratch16, 104, 0u);
        store<U8>(scratch16, 115, 0u);
        if (S32(stream) >= 0) goto done1963;
        freeblock(load<U32>(scratch16, 68));
        goto done1963;
    }
    store<U64>(frame, 96, load<U64>(scratch16, 104));
    store<U32>(frame, 104, load<U32>(scratch16, 112));
    store<U8>(scratch16, 104, 0u);
    store<U8>(scratch16, 115, 0u);
done1963:;
    textview{scratch16, 52}.release();
    stream = load<U8>(scratch16, 48);
    word0 = stream;
    if (word0 != 255u) {
        store<U64>(scratch16, 136, load<U64>(4521512u, 0));
        word0 = scratch16 + 152u;
        word1 = scratch15;
        word2 = load<U32>(((scratch16 + 136u) + (stream << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch16, 48, 255u);
    stream = load<U8>(scratch16, 32);
    word0 = stream;
    if (word0 != 255u) {
        store<U64>(scratch16, 136, load<U64>(4521520u, 0));
        word0 = scratch16 + 152u;
        word1 = scratch8;
        word2 = load<U32>(((scratch16 + 136u) + (stream << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    clientmem::popframe(scratch16, 160);
    if (!(!skip)) goto branch1968;
    stream = load<U32>(context, 1388) + 25376u;
    context = 0u;
    scratch4 = 0u;
    scratch11 = clientmem::pushframe(1088);
    scratch16 = stream - 25376u;
    stream = load<U32>(scratch16, 0);
    word0 = stream;
    if (load<U32>(word0, 576)) {
        word0 = load<U32>(stream, 584);
        context = load<U32>(word0, 0);
    }
    if (load<U32>(stream, 1096)) {
        word0 = load<U32>((stream + 1104u), 0u);
        scratch4 = load<U32>(word0, 0);
    }
    value3 = load<U8>(5818032u, 0);
    word0 = value3;
    if (word0 >= 100u) {
        skip = 5818040u;
        stream = 5819672u;
        word0 = 5818032u;
        value7 = (value3 * 1632u) + 5818040u;
        word1 = value7;
        if (word1 != 5819672u) {
            do {
                indirect1593(skip, stream);
                skip = stream;
                stream = skip + 1632u;
                word1 = stream;
            } while (word1 != value7);
            word1 = load<U8>(5818032u, 0);
            goto done1973;
        }
        word1 = value3;
    done1973:;
        stream = word1 - 1u;
        store<U8>(word0, 0, stream);
        word0 = indirect1255((((stream & 255u) * 1632u) + 5818040u));
        value3 = U32(load<U8>(5818032u, 0));
    }
    value7 = value3 & 255u;
    value5 = value7 * 1632u;
    scratch14 = fillmemory((value5 + 5818040u), 0u, 1632u);
    value39 = clockms();
    value23 = value5 + 5818072u;
    store<U64>(value23, 0, 0ull);
    store<F64>((value5 + 5818064u), 0u, value39);
    store<U32>((value5 + 5818080u), 0u, 0u);
    skip = value5 + 5818088u;
    store<U32>(skip, 0, 443412u);
    stream = value5 + 5818084u;
    store<U32>(stream, 0, 6u);
    owners424((value5 + 5818092u));
    store<U32>((value5 + 5818527u), 0u, 0u);
    store<U32>((value5 + 5818524u), 0u, 0u);
    store<U32>((value5 + 5818712u), 0u, 0u);
    store<U32>((value5 + 5818664u), 0u, 0u);
    store<U64>((value5 + 5818656u), 0u, 0ull);
    store<U32>((value5 + 5818608u), 0u, 0u);
    store<U64>((value5 + 5818600u), 0u, 0ull);
    store<U32>((value5 + 5818552u), 0u, 0u);
    store<U64>((value5 + 5818544u), 0u, 0ull);
    store<U32>((value5 + 5818536u), 0u, 4294967295u);
    store<U8>((value5 + 5818533u), 0u, 0u);
    store<U16>((value5 + 5818531u), 0u, 257u);
    store<U8>((value5 + 5819668u), 0u, 0u);
    value19 = value5 + 5818744u;
    store<U8>(value19, 0, 0u);
    store<U8>((value5 + 5818740u), 0u, 0u);
    value21 = value5 + 5818720u;
    store<U8>(value21, 0, 0u);
    store<U16>((value5 + 5818716u), 0u, 0u);
    store<U32>(skip, 0, 4428252u);
    store<U8>(5818032u, 0, (value3 + 1u));
    store<U32>(stream, 0, load<U32>(frame, 4));
    scratch12 = value5 + 5818057u;
    store<U8>(scratch12, 0, U32(load<U8>(frame, 0)));
    scratch6 = value5 + 5818056u;
    word0 = scratch6;
    if (context) {
        word1 = load<U32>(frame, 56);
        word2 = load<U32>(context, 0);
        word1 = word1 == load<U32>(word2, 28);
        goto done1975;
    }
    word1 = 0u;
done1975:;
    store<U8>(word0, 0, word1);
    stream = 0u;
    if (!scratch4) goto done1976;
    stream = 1u;
    context = load<U32>(frame, 56);
    if (U32(load<U8>(scratch4, 204)) & 1u) {
        if (load<U32>(scratch4, 44) == context) goto done1976;
    }
    if (U32(load<U8>(scratch4, 205)) & 1u) {
        if (load<U32>(scratch4, 48) == context) goto done1976;
    }
    if (U32(load<U8>(scratch4, 206)) & 1u) {
        if (load<U32>(scratch4, 52) == context) goto done1976;
    }
    if (U32(load<U8>(scratch4, 207)) & 1u) {
        if (load<U32>(scratch4, 56) == context) goto done1976;
    }
    stream = 0u;
done1976:;
    context = value7 * 1632u;
    scratch8 = context + 5818060u;
    store<U8>(scratch8, 0, 0u);
    scratch9 = context + 5818058u;
    store<U8>(scratch9, 0, stream);
    value10 = context + 5818061u;
    store<U8>(value10, 0, U32(U32(load<U8>(frame, 40)) == 1u));
    context = load<U32>(scratch16, 0);
    word0 = context;
    if (!load<U8>(word0, 6)) {
        if (load<U32>(frame, 4) == 2u) goto done1982;
    }
    word0 = load<U32>(frame, 48);
    stream = load<U8>(frame, 55);
    scratch4 = S32((stream << 24)) >> (24 & 31);
    value3 = U32(S32(scratch4) < 0) ? word0 : stream;
    word0 = value3;
    if (!word0) goto done1981;
    if (!load<U32>(context, 1028)) goto done1981;
    word0 = load<U32>((context + 1036u), 0u);
    value7 = load<U32>(word0, 0);
    word0 = value7;
    if (!word0) goto done1981;
    word1 = load<U32>((value7 + 5172u), 0u);
    context = load<U8>(value7, 5179);
    word2 = context;
    context = S32(S8(context)) < 0;
    word3 = context;
    if (value3 != (word3 ? word1 : word2)) goto done1981;
    skip = frame + 44u;
    word0 = load<U32>(value7, 5168);
    context = context ? word0 : (value7 + 5168u);
    if (S32(scratch4) >= 0) {
        if (!scratch4) goto done1982;
        do {
            word0 = load<U8>(skip, 0);
            if (word0 != U32(load<U8>(context, 0))) goto done1981;
            ++context;
            ++skip;
            --stream;
        } while (stream);
        goto done1982;
    }
    word0 = load<U32>(skip, 0);
    if (comparebytes(word0, context, value3)) goto done1981;
done1982:;
    store<U8>(scratch8, 0, 1u);
done1981:;
    store<U8>(scratch11, 132, 0u);
    store<U64>(scratch11, 112, 0ull);
    store<U64>(scratch11, 117, 0ull);
    store<U16>(scratch11, 140, 2u);
    store<U32>(scratch11, 136, 0u);
    value18 = scratch14 + 4u;
    indirect488(value18, (scratch11 + 112u));
    context = load<U32>(scratch11, 120);
    skip = load<U32>(scratch11, 112);
    word0 = skip;
    if (!word0) goto done1986;
    value25 = load<U64>(4429136u, 0);
    stream = context;
    if (skip & 1u) {
        stream = load<U8>(context, 52);
        word0 = stream;
        if (word0 != 255u) {
            store<U64>(scratch11, 1016, value25);
            word0 = scratch11 + 960u;
            word1 = context + 4u;
            word2 = load<U32>(((scratch11 + 1016u) + (stream << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(context, 52, 255u);
        stream = context + 56u;
    }
    if (!((skip - 1u) & 536870911u)) goto done1986;
    value3 = context + (skip * 56u);
    do {
        skip = load<U8>(stream, 52);
        word0 = skip;
        if (word0 != 255u) {
            store<U64>(scratch11, 1016, value25);
            word0 = scratch11 + 960u;
            word1 = stream + 4u;
            word2 = load<U32>(((scratch11 + 1016u) + (skip << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(stream, 52, 255u);
        skip = load<U8>(stream, 108);
        word0 = skip;
        if (word0 != 255u) {
            store<U64>(scratch11, 1016, value25);
            word0 = scratch11 + 960u;
            word1 = stream + 60u;
            word2 = load<U32>(((scratch11 + 1016u) + (skip << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(stream, 108, 255u);
        stream = stream + 112u;
        word0 = stream;
    } while (word0 != value3);
done1986:;
    freeblock(context);
    word0 = load<U32>(scratch16, 0);
    if (!load<U8>(word0, 6)) goto done1993;
    context = load<U32>(frame, 92);
    word0 = context;
    if (word0 > 219u) goto done1993;
    store<U32>(scratch11, 96, context);
    context = scratch11 + 960u;
    word0 = recordwriters440(context, 32u, 402431u, (scratch11 + 96u));
    scratch4 = textlength(context);
    store<U8>((scratch11 + 1032u), 0u, 0u);
    store<U8>(scratch11, 1024, 0u);
    store<U8>(scratch11, 1020, 0u);
    store<U8>(scratch11, 1016, 0u);
    store<U8>(scratch11, 114, 255u);
    store<U16>(scratch11, 112, 65535u);
    if (scratch4 >= 4294967280u) goto done1992;
    stream = scratch11 + 1036u;
    if (scratch4 >= 11u) {
        skip = (scratch4 + 16u) & 4294967280u;
        context = newblock(skip);
        store<U32>((scratch11 + 1044u), 0u, (skip | 2147483648u));
        store<U32>((scratch11 + 1040u), 0u, scratch4);
        store<U32>(scratch11, 1036, context);
        goto done1995;
    }
    store<U8>(scratch11, 1047, scratch4);
    context = stream;
    if (scratch4) {
    done1995:;
        word0 = copymemory(context, (scratch11 + 960u), scratch4);
    }
    value3 = 0u;
    store<U8>((context + scratch4), 0u, 0u);
    context = scratch11 + 1056u;
    store<U64>(context, 0, 4710765211269055119ull);
    store<U8>((scratch11 + 1053u), 0u, 0u);
    store<U8>((scratch11 + 1050u), 0u, U32(load<U8>(scratch11, 114)));
    store<U64>(scratch11, 860, (load<U64>((scratch11 + 1024u), 0u)));
    store<U8>(scratch11, 868, U32(load<U8>((scratch11 + 1032u), 0u)));
    store<U16>(scratch11, 1051, 0u);
    store<U16>(scratch11, 1048, U32(load<U16>(scratch11, 112)));
    store<U64>(scratch11, 852, load<U64>(scratch11, 1016));
    store<U32>(scratch11, 880, load<U32>(stream, 8));
    store<U64>(scratch11, 872, load<U64>(stream, 0));
    store<U64>(stream, 0, 0ull);
    store<U32>(stream, 8, 0u);
    store<U8>(scratch11, 900, 0u);
    store<U64>(scratch11, 892, load<U64>(context, 0));
    store<U64>(scratch11, 884, load<U64>(scratch11, 1048));
    skip = (scratch11 + 848u) | 4u;
    context = load<U32>(value18, 0);
    if (context) {
        store<U8>(scratch11, 164, 255u);
        store<U8>(scratch11, 116, 0u);
        --context;
        stream = (scratch11 + 112u) | 4u;
        goto done1998;
    }
    indirect750(value18);
    context = load<U32>(value18, 0);
    store<U8>(scratch11, 164, 255u);
    store<U8>(scratch11, 116, 0u);
    --context;
    stream = (scratch11 + 112u) | 4u;
    value3 = load<U8>(scratch11, 900);
    word0 = value3;
    if (!(word0 == 255u)) {
    done1998:;
        store<U64>(scratch11, 912, load<U64>(4429144u, 0));
        word0 = scratch11 + 1080u;
        word1 = stream;
        word2 = skip;
        word3 = load<U32>(((scratch11 + 912u) + (value3 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch11, 164, U32(load<U8>(scratch11, 900)));
    }
    indirect683(load<U32>(scratch14, 12), context, (scratch11 + 112u));
    context = load<U8>(scratch11, 164);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 912, load<U64>(4429136u, 0));
        word0 = scratch11 + 1080u;
        word1 = stream;
        word2 = load<U32>(((scratch11 + 912u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 900);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 112, load<U64>(4429136u, 0));
        word0 = scratch11 + 912u;
        word1 = skip;
        word2 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch11, 900, 255u);
done1993:;
    if (load<U8>(value10, 0)) goto done2002;
    context = load<U32>(frame, 4);
    word0 = context;
    if (!(word0 == 3u)) goto branch2003;
    if (!load<U8>(5662554u, 0)) goto done2005;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2005;
    word0 = load<U32>(5650764u, 0);
    context = load<U8>(5650771u, 0);
    value3 = S32((context << 24)) >> (24 & 31);
    value7 = S32(value3) < 0;
    scratch4 = value7 ? word0 : context;
    word0 = scratch4;
    word1 = load<U32>(frame, 100);
    stream = load<U8>(frame, 107);
    word2 = stream;
    stream = S32(S8(stream)) < 0;
    word3 = stream;
    if (word0 != (word3 ? word1 : word2)) goto done2005;
    word0 = load<U32>(frame, 96);
    stream = stream ? word0 : (frame + 96u);
    skip = 5650760u;
    if (!value7) {
        if (!value3) goto done2008;
        do {
            word0 = load<U8>(skip, 0);
            if (word0 != U32(load<U8>(stream, 0))) goto done2005;
            ++stream;
            ++skip;
            --context;
        } while (context);
        goto done2008;
    }
    if (!scratch4) goto done2008;
    word0 = load<U32>(5650760u, 0);
    if ((comparebytes((value7 ? word0 : 5650760u), stream, scratch4))) goto done2005;
done2008:;
    if (load<U8>(6484988u, 0)) {
        stream = load<U32>(6484984u, 0);
        goto done2011;
    }
    stream = localization399(85899724798ull);
    store<U8>(6484988u, 0, 1u);
    store<U32>(6484984u, 0, stream);
done2011:;
    formatlabel((scratch11 + 1016u), stream, 0ull, 1u);
    wide1 = load<U64>(scratch11, 1016);
    store<U64>(scratch11, 64, U64(__builtin_rotateleft64(wide1, 32ull)));
    word0 = recordwriters440((scratch11 + 112u), 64u, 427555u, (scratch11 + 64u));
    goto done2004;
done2005:;
    if (load<U8>(6484996u, 0)) {
        skip = load<U32>(6484992u, 0);
        goto done2013;
    }
    skip = localization399(94489662235ull);
    store<U8>(6484996u, 0, 1u);
    store<U32>(6484992u, 0, skip);
done2013:;
    context = load<U32>(frame, 100);
    stream = load<U32>(frame, 96);
    value3 = U32(load<U8>(frame, 107));
    store<U8>(scratch11, 1024, 11u);
    word1 = context;
    context = S32(S8(value3)) < 0;
    store<U32>(scratch11, 1020, (context ? word1 : value3));
    store<U32>(scratch11, 1016, (context ? stream : (frame + 96u)));
    formatlabel((scratch11 + 960u), skip, ((U64((scratch11 + 1016u))) | 4294967296ull), 1u);
    wide1 = load<U64>(scratch11, 960);
    store<U64>(scratch11, 48, U64(__builtin_rotateleft64(wide1, 32ull)));
    word0 = recordwriters440((scratch11 + 112u), 64u, 427555u, (scratch11 + 48u));
done2004:;
    scratch15 = textlength((scratch11 + 112u));
    value25 = U64(load<U32>(frame, 4));
    store<U8>(scratch11, 976, 0u);
    store<U8>(scratch11, 968, 0u);
    store<U8>(scratch11, 964, 0u);
    store<U8>(scratch11, 960, 0u);
    if (scratch15 >= 4294967280u) goto done1992;
    value25 = value25 << (3ull & 63);
    value5 = U32((72057037405552639ull >> (value25 & 63)));
    value7 = U32((71833222377084159ull >> (value25 & 63)));
    scratch4 = U32((71776591505443327ull >> (value25 & 63)));
    stream = scratch11 + 980u;
    if (scratch15 >= 11u) {
        skip = (scratch15 + 16u) & 4294967280u;
        context = newblock(skip);
        store<U32>(scratch11, 988, (skip | 2147483648u));
        store<U32>(scratch11, 984, scratch15);
        store<U32>(scratch11, 980, context);
        goto done2016;
    }
    store<U8>(scratch11, 991, scratch15);
    context = stream;
    if (scratch15) {
    done2016:;
        word0 = copymemory(context, (scratch11 + 112u), scratch15);
    }
    value3 = 0u;
    store<U8>((context + scratch15), 0u, 0u);
    store<U64>(scratch11, 1000, 4710765211269055119ull);
    store<U8>(scratch11, 997, 0u);
    store<U8>(scratch11, 994, scratch4);
    store<U8>(scratch11, 993, value7);
    store<U64>(scratch11, 804, load<U64>(scratch11, 968));
    store<U8>(scratch11, 812, U32(load<U8>(scratch11, 976)));
    store<U16>(scratch11, 995, 0u);
    store<U8>(scratch11, 992, value5);
    store<U64>(scratch11, 796, load<U64>(scratch11, 960));
    store<U32>(scratch11, 824, load<U32>(stream, 8));
    store<U64>(scratch11, 816, load<U64>(stream, 0));
    store<U64>(stream, 0, 0ull);
    store<U32>(stream, 8, 0u);
    store<U8>(scratch11, 844, 0u);
    store<U64>(scratch11, 836, load<U64>(scratch11, 1000));
    store<U64>(scratch11, 828, load<U64>(scratch11, 992));
    stream = (scratch11 + 792u) | 4u;
    context = load<U32>(value18, 0);
    if (context) {
        store<U8>((scratch11 + 1068u), 0u, 255u);
        store<U8>(scratch11, 1020, 0u);
        --context;
        skip = (scratch11 + 1016u) | 4u;
        goto done2019;
    }
    indirect750(value18);
    context = load<U32>(value18, 0);
    store<U8>((scratch11 + 1068u), 0u, 255u);
    store<U8>(scratch11, 1020, 0u);
    --context;
    skip = (scratch11 + 1016u) | 4u;
    value3 = load<U8>(scratch11, 844);
    word0 = value3;
    if (!(word0 == 255u)) {
    done2019:;
        store<U64>(scratch11, 912, load<U64>(4429144u, 0));
        word0 = scratch11 + 1080u;
        word1 = skip;
        word2 = stream;
        word3 = load<U32>(((scratch11 + 912u) + (value3 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch11, 1068, U32(load<U8>(scratch11, 844)));
    }
    indirect683(load<U32>(scratch14, 12), context, (scratch11 + 1016u));
    context = load<U8>(scratch11, 1068);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 912, load<U64>(4429136u, 0));
        word0 = scratch11 + 1080u;
        word1 = skip;
        word2 = load<U32>(((scratch11 + 912u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 844);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 1016, load<U64>(4429136u, 0));
        word0 = scratch11 + 912u;
        word1 = stream;
        word2 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch11, 844, 255u);
    goto done2002;
branch2003:;
    localization2353((scratch11 + 1080u), context);
    wide1 = load<U64>(scratch11, 1080);
    store<U64>(scratch11, 80, U64(__builtin_rotateleft64(wide1, 32ull)));
    context = scratch11 + 112u;
    word0 = recordwriters440(context, 64u, 427555u, (scratch11 + 80u));
    scratch15 = textlength(context);
    value25 = U64(load<U32>(frame, 4));
    store<U8>(scratch11, 976, 0u);
    store<U8>(scratch11, 968, 0u);
    store<U8>(scratch11, 964, 0u);
    store<U8>(scratch11, 960, 0u);
    if (scratch15 >= 4294967280u) goto done1992;
    value25 = value25 << (3ull & 63);
    value5 = U32((72057037405552639ull >> (value25 & 63)));
    value7 = U32((71833222377084159ull >> (value25 & 63)));
    scratch4 = U32((71776591505443327ull >> (value25 & 63)));
    stream = scratch11 + 980u;
    if (scratch15 >= 11u) {
        skip = (scratch15 + 16u) & 4294967280u;
        context = newblock(skip);
        store<U32>(scratch11, 988, (skip | 2147483648u));
        store<U32>(scratch11, 984, scratch15);
        store<U32>(scratch11, 980, context);
        goto done2024;
    }
    store<U8>(scratch11, 991, scratch15);
    context = stream;
    if (scratch15) {
    done2024:;
        word0 = copymemory(context, (scratch11 + 112u), scratch15);
    }
    value3 = 0u;
    store<U8>((context + scratch15), 0u, 0u);
    store<U64>(scratch11, 1000, 4710765211269055119ull);
    store<U8>(scratch11, 997, 0u);
    store<U8>(scratch11, 994, scratch4);
    store<U8>(scratch11, 993, value7);
    store<U64>(scratch11, 748, load<U64>(scratch11, 968));
    store<U8>(scratch11, 756, U32(load<U8>(scratch11, 976)));
    store<U16>(scratch11, 995, 0u);
    store<U8>(scratch11, 992, value5);
    store<U64>(scratch11, 740, load<U64>(scratch11, 960));
    store<U32>(scratch11, 768, load<U32>(stream, 8));
    store<U64>(scratch11, 760, load<U64>(stream, 0));
    store<U64>(stream, 0, 0ull);
    store<U32>(stream, 8, 0u);
    store<U8>(scratch11, 788, 0u);
    store<U64>(scratch11, 780, load<U64>(scratch11, 1000));
    store<U64>(scratch11, 772, load<U64>(scratch11, 992));
    stream = (scratch11 + 736u) | 4u;
    context = load<U32>(value18, 0);
    if (context) {
        store<U8>((scratch11 + 1068u), 0u, 255u);
        store<U8>(scratch11, 1020, 0u);
        --context;
        skip = (scratch11 + 1016u) | 4u;
        goto done2027;
    }
    indirect750(value18);
    context = load<U32>(value18, 0);
    store<U8>((scratch11 + 1068u), 0u, 255u);
    store<U8>(scratch11, 1020, 0u);
    --context;
    skip = (scratch11 + 1016u) | 4u;
    value3 = load<U8>(scratch11, 788);
    word0 = value3;
    if (!(word0 == 255u)) {
    done2027:;
        store<U64>(scratch11, 912, load<U64>(4429144u, 0));
        word0 = scratch11 + 952u;
        word1 = skip;
        word2 = stream;
        word3 = load<U32>(((scratch11 + 912u) + (value3 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch11, 1068, U32(load<U8>(scratch11, 788)));
    }
    indirect683(load<U32>(scratch14, 12), context, (scratch11 + 1016u));
    context = load<U8>(scratch11, 1068);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 912, load<U64>(4429136u, 0));
        word0 = scratch11 + 952u;
        word1 = skip;
        word2 = load<U32>(((scratch11 + 912u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 788);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 1016, load<U64>(4429136u, 0));
        word0 = scratch11 + 912u;
        word1 = stream;
        word2 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch11, 788, 255u);
done2002:;
    if (load<U8>(frame, 0)) {
        context = 0u;
        store<U8>(scratch11, 712, 0u);
        store<U64>(scratch11, 704, 2332106258783682907ull);
        store<U8>(scratch11, 700, 0u);
        store<U8>(scratch11, 692, 0u);
        store<U16>(scratch11, 716, U32(load<U16>(4423334u, 0)));
        store<U8>(scratch11, 718, U32(load<U8>(4423336u, 0)));
        store<U8>(scratch11, 732, 0u);
        store<U64>(scratch11, 724, 4710765211269055119ull);
        store<U8>(scratch11, 721, 0u);
        store<U16>(scratch11, 719, 0u);
        store<U8>(scratch11, 715, 8u);
        store<U8>(scratch11, 688, 0u);
        store<U16>(scratch11, 713, 0u);
        store<U8>(scratch11, 684, 0u);
        scratch4 = (scratch11 + 680u) | 4u;
        stream = load<U32>(value18, 0);
        if (stream) {
            store<U8>(scratch11, 164, 255u);
            store<U8>(scratch11, 116, 0u);
            value3 = stream - 1u;
            skip = (scratch11 + 112u) | 4u;
            goto done2033;
        }
        indirect750(value18);
        context = load<U32>(value18, 0);
        store<U8>(scratch11, 164, 255u);
        store<U8>(scratch11, 116, 0u);
        value3 = context - 1u;
        skip = (scratch11 + 112u) | 4u;
        context = load<U8>(scratch11, 732);
        word0 = context;
        if (!(word0 == 255u)) {
        done2033:;
            store<U64>(scratch11, 1016, load<U64>(4429144u, 0));
            word0 = scratch11 + 960u;
            word1 = skip;
            word2 = scratch4;
            word3 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            store<U8>(scratch11, 164, U32(load<U8>(scratch11, 732)));
        }
        indirect683(load<U32>(scratch14, 12), value3, (scratch11 + 112u));
        context = load<U8>(scratch11, 164);
        word0 = context;
        if (word0 != 255u) {
            store<U64>(scratch11, 1016, load<U64>(4429136u, 0));
            word0 = scratch11 + 960u;
            word1 = skip;
            word2 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        context = load<U8>(scratch11, 732);
        word0 = context;
        if (word0 != 255u) {
            store<U64>(scratch11, 112, load<U64>(4429136u, 0));
            word0 = scratch11 + 1016u;
            word1 = scratch4;
            word2 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(scratch11, 732, 255u);
    }
    browserhooks562((scratch11 + 112u), scratch14, (load<U32>(scratch14, 4) - 1u));
    context = load<U8>(frame, 40);
    word0 = context;
    if (word0 == 255u) goto done2039;
    value32 = load<F32>(scratch11, 112);
    store<U32>(scratch11, 1016, (scratch11 + 960u));
    store<U64>(scratch11, 112, load<U64>(4552896u, 0));
    word0 = scratch11 + 672u;
    word1 = scratch11 + 1016u;
    word2 = frame + 28u;
    word3 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    stream = load<U32>(scratch11, 676);
    word0 = stream;
    if (!word0) {
        store<U32>(scratch11, 32, (load<U32>(frame, 56) & 32767u));
        word0 = recordwriters440(4648784u, 128u, 366782u, (scratch11 + 32u));
        stream = textlength(4648784u);
        word0 = 4648784u;
        goto done2040;
    }
    word0 = load<U32>(scratch11, 672);
done2040:;
    scratch4 = word0;
    if (load<U8>(scratch12, 0)) {
        store<U8>(scratch11, 610, U32(load<U8>(4423336u, 0)));
        store<U16>(scratch11, 608, U32(load<U16>(4423334u, 0)));
        goto done2042;
    }
    if (load<U8>(scratch6, 0)) {
        store<U8>(scratch11, 610, U32(load<U8>(4429858u, 0)));
        store<U16>(scratch11, 608, U32(load<U16>(4429856u, 0)));
        goto done2042;
    }
    if (load<U8>(scratch9, 0)) {
        store<U8>(scratch11, 610, U32(load<U8>(442973u, 0)));
        store<U16>(scratch11, 608, U32(load<U16>(442971u, 0)));
        goto done2042;
    }
    if (load<U8>(scratch8, 0)) {
        store<U8>(scratch11, 610, U32(load<U8>(442970u, 0)));
        store<U16>(scratch11, 608, U32(load<U16>(442968u, 0)));
        goto done2042;
    }
    if (load<U8>(value10, 0)) {
        store<U8>(scratch11, 610, U32(load<U8>(4423346u, 0)));
        store<U16>(scratch11, 608, U32(load<U16>(4423344u, 0)));
        goto done2042;
    }
    store<U8>(scratch11, 610, 187u);
    store<U16>(scratch11, 608, 48059u);
done2042:;
    store<U8>((scratch11 + 1032u), 0u, 0u);
    store<U8>(scratch11, 114, U32(load<U8>(scratch11, 610)));
    store<U16>(scratch11, 112, U32(load<U16>(scratch11, 608)));
    store<U8>(scratch11, 1024, 0u);
    store<U8>(scratch11, 1020, 0u);
    store<U8>(scratch11, 1016, 0u);
    if (stream >= 4294967280u) goto done1992;
    skip = scratch11 + 1036u;
    if (stream >= 11u) {
        value3 = (stream + 16u) & 4294967280u;
        context = newblock(value3);
        store<U32>((scratch11 + 1044u), 0u, (value3 | 2147483648u));
        store<U32>((scratch11 + 1040u), 0u, stream);
        store<U32>(scratch11, 1036, context);
        goto done2049;
    }
    store<U8>(scratch11, 1047, stream);
    context = skip;
    if (stream) {
    done2049:;
        word0 = copymemory(context, scratch4, stream);
    }
    value3 = 0u;
    store<U8>((context + stream), 0u, 0u);
    context = scratch11 + 1056u;
    store<U64>(context, 0, 4710765211269055119ull);
    store<U8>((scratch11 + 1053u), 0u, 0u);
    store<U8>((scratch11 + 1050u), 0u, U32(load<U8>(scratch11, 114)));
    store<U64>(scratch11, 628, (load<U64>((scratch11 + 1024u), 0u)));
    store<U8>(scratch11, 636, U32(load<U8>((scratch11 + 1032u), 0u)));
    store<U16>(scratch11, 1051, 0u);
    store<U16>(scratch11, 1048, U32(load<U16>(scratch11, 112)));
    store<U64>(scratch11, 620, load<U64>(scratch11, 1016));
    store<U32>(scratch11, 648, load<U32>(skip, 8));
    store<U64>(scratch11, 640, load<U64>(skip, 0));
    store<U64>(skip, 0, 0ull);
    store<U32>(skip, 8, 0u);
    store<U8>(scratch11, 668, 0u);
    store<U64>(scratch11, 660, load<U64>(context, 0));
    store<U64>(scratch11, 652, load<U64>(scratch11, 1048));
    stream = (scratch11 + 616u) | 4u;
    context = load<U32>(value18, 0);
    if (context) {
        store<U8>(scratch11, 164, 255u);
        store<U8>(scratch11, 116, 0u);
        --context;
        skip = (scratch11 + 112u) | 4u;
        goto done2052;
    }
    indirect750(value18);
    context = load<U32>(value18, 0);
    store<U8>(scratch11, 164, 255u);
    store<U8>(scratch11, 116, 0u);
    --context;
    skip = (scratch11 + 112u) | 4u;
    value3 = load<U8>(scratch11, 668);
    word0 = value3;
    if (!(word0 == 255u)) {
    done2052:;
        store<U64>(scratch11, 960, load<U64>(4429144u, 0));
        word0 = scratch11 + 912u;
        word1 = skip;
        word2 = stream;
        word3 = load<U32>(((scratch11 + 960u) + (value3 << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch11, 164, U32(load<U8>(scratch11, 668)));
    }
    indirect683(load<U32>(scratch14, 12), context, (scratch11 + 112u));
    context = load<U8>(scratch11, 164);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 960, load<U64>(4429136u, 0));
        word0 = scratch11 + 912u;
        word1 = skip;
        word2 = load<U32>(((scratch11 + 960u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 668);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 112, load<U64>(4429136u, 0));
        word0 = scratch11 + 960u;
        word1 = stream;
        word2 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch11, 668, 255u);
    browserhooks562((scratch11 + 112u), scratch14, (load<U32>(scratch14, 4) - 1u));
    stream = load<U8>(frame, 24);
    word0 = stream;
    if (word0 == 255u) goto done2039;
    value31 = load<F32>(scratch11, 112);
    store<U32>(scratch11, 1016, (scratch11 + 960u));
    context = 0u;
    store<U64>(scratch11, 112, load<U64>(4552904u, 0));
    word0 = scratch11 + 600u;
    word1 = scratch11 + 1016u;
    word2 = frame + 8u;
    word3 = load<U32>(((scratch11 + 112u) + (stream << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U16>(scratch11, 580, 65535u);
    store<U32>(scratch11, 568, 8250u);
    store<U8>(scratch11, 564, 0u);
    store<U8>(scratch11, 556, 0u);
    store<U8>(scratch11, 552, 0u);
    store<U8>(scratch11, 582, 255u);
    store<U8>(scratch11, 596, 0u);
    store<U64>(scratch11, 588, 4710765211269055119ull);
    store<U8>(scratch11, 585, 0u);
    store<U16>(scratch11, 583, 0u);
    store<U8>(scratch11, 579, 2u);
    store<U8>(scratch11, 548, 0u);
    value3 = (scratch11 + 544u) | 4u;
    stream = load<U32>(value18, 0);
    if (stream) {
        store<U8>(scratch11, 164, 255u);
        store<U8>(scratch11, 116, 0u);
        scratch4 = stream - 1u;
        skip = (scratch11 + 112u) | 4u;
        goto done2057;
    }
    indirect750(value18);
    context = load<U32>(value18, 0);
    store<U8>(scratch11, 164, 255u);
    store<U8>(scratch11, 116, 0u);
    scratch4 = context - 1u;
    skip = (scratch11 + 112u) | 4u;
    context = load<U8>(scratch11, 596);
    word0 = context;
    if (!(word0 == 255u)) {
    done2057:;
        store<U64>(scratch11, 1016, load<U64>(4429144u, 0));
        word0 = scratch11 + 960u;
        word1 = skip;
        word2 = value3;
        word3 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch11, 164, U32(load<U8>(scratch11, 596)));
    }
    indirect683(load<U32>(scratch14, 12), scratch4, (scratch11 + 112u));
    context = load<U8>(scratch11, 164);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 1016, load<U64>(4429136u, 0));
        word0 = scratch11 + 960u;
        word1 = skip;
        word2 = load<U32>(((scratch11 + 1016u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 596);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 112, load<U64>(4429136u, 0));
        word0 = scratch11 + 1016u;
        word1 = value3;
        word2 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch11, 596, 255u);
    value25 = load<U64>(scratch11, 600);
    store<U16>(scratch11, 904, 65535u);
    store<U8>(scratch11, 906, 255u);
    store<U32>(scratch11, 948, 1096810496u);
    store<U32>(scratch11, 944, 1039516303u);
    store<U32>(scratch11, 928, scratch14);
    store<U32>(scratch11, 912, scratch14);
    stream = scratch11 + 944u;
    store<U32>(scratch11, 936, stream);
    context = scratch11 + 948u;
    store<U32>(scratch11, 932, context);
    store<U32>(scratch11, 924, stream);
    store<U32>(scratch11, 920, (scratch11 + 904u));
    store<U32>(scratch11, 916, context);
    store<U32>(scratch11, 956, 0u);
    store<U32>(scratch11, 952, 4601969u);
    context = U32(value25);
    stream = U32((value25 >> (32ull & 63)));
    scratch17 = context + stream;
    if (!stream) {
        value26 = (value25 & 4294967295ull) | ((U64((scratch17 - context))) << (32ull & 63));
        goto done2038;
    }
    value27 = load<U64>(4559384u, 0);
    scratch14 = U32((value27 >> (32ull & 63)));
    value25 = load<U64>(4559376u, 0);
    scratch15 = U32((value25 >> (32ull & 63)));
    value28 = load<U64>(4429136u, 0);
    scratch6 = load<U32>(4429144u, 0);
    scratch8 = (scratch11 + 112u) | 4u;
    value10 = scratch11 + 1052u;
    scratch12 = scratch11 + 1040u;
    value24 = (scratch11 + 1016u) | 4u;
    scratch4 = scratch11 + 980u;
    scratch9 = U32(value27);
    value5 = U32(value25);
    stream = context;
repeat2062:;
    value7 = scratch17 - stream;
    word1 = value7;
    if (scratch15 <= word1) {
        value3 = 4559376u;
        if (!scratch15) goto done2064;
        if (!comparebytes(stream, value5, scratch15)) goto done2064;
    }
    skip = 1u;
    if (value7 < scratch14) goto done2063;
    value3 = 4559384u;
    if (!scratch14) goto done2064;
    if (comparebytes(stream, scratch9, scratch14)) goto done2063;
done2064:;
    value22 = stream - context;
    switch (value20) {
        case 0: goto done2068;
        case 1: goto done2067;
        default: goto done2066;
    }
done2068:;
    value18 = load<U32>(scratch11, 912);
    word0 = load<U32>(scratch11, 924);
    value30 = load<F32>(word0, 0);
    word0 = load<U32>(scratch11, 916);
    value29 = load<F32>(word0, 0);
    skip = load<U32>(scratch11, 920);
    store<U8>(scratch11, 114, U32(load<U8>(skip, 2)));
    store<U16>(scratch11, 112, U32(load<U16>(skip, 0)));
    store<U8>(scratch11, 976, 0u);
    store<U8>(scratch11, 968, 0u);
    store<U8>(scratch11, 964, 0u);
    store<U8>(scratch11, 960, 0u);
    if (value22 >= 4294967280u) goto done1992;
    if (value22 >= 11u) {
        value7 = (value22 + 16u) & 4294967280u;
        skip = newblock(value7);
        store<U32>(scratch11, 988, (value7 | 2147483648u));
        store<U32>(scratch11, 980, skip);
        store<U32>(scratch11, 984, value22);
        goto done2070;
    }
    store<U8>(scratch11, 991, value22);
    skip = scratch4;
    if (!(context == stream)) {
    done2070:;
        word0 = copymemory(skip, context, value22);
    }
    store<U8>((skip + value22), 0u, 0u);
    store<U8>(scratch11, 994, U32(load<U8>(scratch11, 114)));
    store<U16>(scratch11, 992, U32(load<U16>(scratch11, 112)));
    store<F32>(scratch11, 1004, value29);
    store<F32>(scratch11, 1000, value30);
    store<U8>(scratch11, 997, 0u);
    store<U8>(scratch11, 996, 0u);
    store<U8>(scratch11, 995, 0u);
    store<U8>(value24, 16, U32(load<U8>(scratch11, 976)));
    store<U64>(value24, 8, load<U64>(scratch11, 968));
    store<U64>(value24, 0, load<U64>(scratch11, 960));
    store<U32>(scratch12, 8, load<U32>(scratch4, 8));
    store<U64>(scratch12, 0, load<U64>(scratch4, 0));
    store<U64>(scratch4, 0, 0ull);
    store<U32>(scratch4, 8, 0u);
    store<U64>(value10, 8, load<U64>(scratch11, 1000));
    store<U64>(value10, 0, load<U64>(scratch11, 992));
    store<U8>(scratch11, 1068, 0u);
    skip = load<U32>(value18, 4);
    word0 = skip;
    if (!word0) {
        indirect750((value18 + 4u));
        skip = load<U32>(value18, 4);
    }
    store<U8>(scratch11, 116, 0u);
    store<U8>(scratch11, 164, 255u);
    word0 = scratch11 + 1080u;
    word1 = scratch8;
    word2 = value24;
    word3 = scratch6;
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U8>(scratch11, 164, U32(load<U8>(scratch11, 1068)));
    indirect683(load<U32>(value18, 12), (skip - 1u), (scratch11 + 112u));
    context = load<U8>(scratch11, 164);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(scratch11, 1080, value28);
        word0 = scratch11 + 1072u;
        word1 = scratch8;
        word2 = load<U32>(((scratch11 + 1080u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    context = load<U8>(scratch11, 1068);
    word0 = context;
    if (word0 == 255u) goto done2066;
    store<U64>(scratch11, 112, value28);
    word0 = scratch11 + 1080u;
    word1 = value24;
    word2 = load<U32>(((scratch11 + 112u) + (context << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done2066;
done2067:;
    store<U64>(scratch11, 952, (U64(context) | (U64(value22) << (32ull & 63))));
done2066:;
    value25 = load<U64>(value3, 0);
    if ((value25 & 18446744069414584320ull) != 8589934592ull) goto done2074;
    context = U32(value25);
    word0 = context;
    if (!comparebytes(word0, 402522u, 2u)) {
        if (!value20) goto done2076;
        store<U32>(scratch11, 120, 0u);
        store<U64>(scratch11, 112, 0ull);
        context = scratch11 + 112u;
        reservetext(context, (load<U32>(scratch11, 956) + 2u));
        word0 = appendcstring(context, 402522u);
        word1 = load<U32>(scratch11, 952);
        word2 = load<U32>(scratch11, 956);
        skip = appendtextbytes(word0, word1, word2);
        word1 = load<U32>(scratch11, 116);
        context = load<U8>(scratch11, 123);
        word2 = context;
        context = S32(S8(context)) < 0;
        wide1 = (U64((context ? word1 : word2))) << (32ull & 63);
        word2 = load<U32>(skip, 0);
        browserhooks1062((scratch11 + 912u), (wide1 | (U64((context ? word2 : skip)))));
        if (S32(load<S8>(scratch11, 123)) >= 0) goto done2076;
        freeblock(load<U32>(skip, 0));
    done2076:;
        store<U32>(scratch11, 956, 0u);
        store<U32>(scratch11, 952, 4601969u);
        value20 = 1u;
        goto done2074;
    }
    if (comparebytes(context, 402451u, 2u)) goto done2074;
    if (value20) {
        value25 = load<U64>(scratch11, 952);
        context = U32((value25 >> (32ull & 63)));
        word0 = context;
        if (word0 < 2u) goto done2080;
        skip = U32(value25);
        word0 = skip;
        if (!comparebytes(word0, 418454u, 2u)) {
            browserhooks2352((scratch11 + 112u), (skip + 2u), (context - 2u));
            if (!load<U8>(scratch11, 112)) goto done2080;
            store<U8>(scratch11, 1020, 1u);
            store<U16>(scratch11, 1016, U32(load<U16>(scratch11, 112)));
            word0 = 1u;
            goto done2079;
        }
        if (!comparebytes(skip, 418444u, 2u)) {
            strings1621((scratch11 + 112u), (skip + 2u), (context - 2u));
            if (!load<U8>(scratch11, 112)) goto done2080;
            store<U8>(scratch11, 1020, 2u);
            store<U16>(scratch11, 1016, U32(load<U16>(scratch11, 112)));
            word0 = 2u;
            goto done2079;
        }
        if (!comparebytes(skip, 418441u, 2u)) {
            store<U32>(scratch11, 116, (context - 2u));
            store<U32>(scratch11, 112, (skip + 2u));
            store<U64>(scratch11, 0, load<U64>(scratch11, 112));
            buffers1615((scratch11 + 960u), scratch11);
            if (!load<U8>(scratch11, 961)) goto done2080;
            store<U8>(scratch11, 1020, 5u);
            store<U8>(scratch11, 1016, U32(load<U8>(scratch11, 960)));
            word0 = 5u;
            goto done2079;
        }
        if (!comparebytes(skip, 418438u, 2u)) {
            store<U32>(scratch11, 116, (context - 2u));
            store<U32>(scratch11, 112, (skip + 2u));
            store<U64>(scratch11, 8, load<U64>(scratch11, 112));
            context = strings2351((scratch11 + 8u));
            word0 = context;
            if (!word0) goto done2080;
            if (!load<U8>(5715636u, 0)) {
                recordwriters561();
                store<U8>(5715636u, 0, 1u);
            }
            if (!U32(load<U8>(U32(U32(U32(U32(context > 111u) ? 0u : context) * 56u) + 5709376u), 0u))) goto done2080;
            store<U8>(scratch11, 1020, 3u);
            store<U8>(scratch11, 1016, context);
            word0 = 3u;
            goto done2079;
        }
        if (comparebytes(skip, 418457u, 2u)) goto done2080;
        store<U32>(scratch11, 16, (scratch11 + 112u));
        if ((recordwriters951(skip, 366776u, (scratch11 + 16u))) != 1u) goto done2080;
        context = load<U32>(scratch11, 112);
        word0 = context;
        if (word0 > 141u) goto done2080;
        if (load<U8>((context + 4429248u), 0u)) goto done2080;
        store<U8>(scratch11, 1020, 4u);
        store<U32>(scratch11, 1016, context);
        word0 = 4u;
        goto done2079;
    done2080:;
        store<U8>(scratch11, 1020, 0u);
        word0 = 0u;
    done2079:;
        context = word0;
        skip = scratch11 + 912u;
        store<U32>(scratch11, 136, skip);
        store<U32>(scratch11, 132, skip);
        store<U32>(scratch11, 128, skip);
        store<U32>(scratch11, 124, skip);
        store<U32>(scratch11, 120, skip);
        store<U32>(scratch11, 116, (scratch11 + 952u));
        store<U32>(scratch11, 112, skip);
        store<U32>(scratch11, 960, (scratch11 + 112u));
        word0 = scratch11 + 960u;
        word1 = scratch11 + 1016u;
        word2 = load<U32>(((context << 2) + 4559348u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2077;
    }
    browserhooks1062((scratch11 + 912u), 8590337043ull);
done2077:;
    value20 = 0u;
done2074:;
    skip = 0u;
    stream = stream + load<U32>(value3, 4);
    context = stream;
    word0 = context;
done2063:;
    stream = stream + skip;
    word0 = stream;
    if (word0 != scratch17) goto repeat2062;
    stream = scratch17 - context;
    value26 = U64(context) | (U64(stream) << (32ull & 63));
    switch (value20) {
        case 0: goto done2038;
        case 1: goto done2086;
        default: goto done2037;
    }
done2086:;
    store<U64>(scratch11, 952, value26);
    store<U32>(scratch11, 120, 0u);
    store<U64>(scratch11, 112, 0ull);
    context = scratch11 + 112u;
    reservetext(context, (stream + 2u));
    word1 = appendcstring(context, 402522u);
    word2 = load<U32>(scratch11, 952);
    word3 = load<U32>(scratch11, 956);
    stream = appendtextbytes(word1, word2, word3);
    word1 = load<U32>(stream, 4);
    context = load<U8>(stream, 11);
    word2 = context;
    context = S32(S8(context)) < 0;
    wide1 = (U64((context ? word1 : word2))) << (32ull & 63);
    word2 = load<U32>(stream, 0);
    browserhooks1062((scratch11 + 912u), (wide1 | (U64((context ? word2 : stream)))));
    if (S32(load<S8>(stream, 11)) >= 0) goto done2037;
    freeblock(load<U32>(stream, 0));
    goto done2037;
done2039:;
    browserhooks413();
    __builtin_trap();
done2038:;
    browserhooks1062((scratch11 + 912u), value26);
done2037:;
    skip = frame + 60u;
    word1 = skip;
    if (value23 == word1) goto done2087;
    stream = load<U8>(frame, 71);
    context = U32(S32((stream << 24)) >> (24 & 31));
    if (S32(load<S8>(value23, 11)) >= 0) {
        if (S32(context) >= 0) {
            store<U64>(value23, 0, load<U64>(skip, 0));
            store<U32>(value23, 8, load<U32>(skip, 8));
            goto done2087;
        }
        word1 = load<U32>(frame, 60);
        word2 = load<U32>((frame + 64u), 0u);
        word0 = assigninlinetext(value23, word1, word2);
        goto done2087;
    }
    word1 = load<U32>(frame, 60);
    context = S32(context) < 0;
    word2 = load<U32>((frame + 64u), 0u);
    word0 = assignheaptext(value23, (context ? word1 : skip), (context ? word2 : stream));
done2087:;
    word0 = load<U32>((frame + 64u), 0u);
    context = load<U8>(frame, 71);
    if (U32(S32(S8(context)) < 0) ? word0 : context) {
        if (!load<U8>(value21, 20)) goto done2091;
        textview{value21}.release();
    done2091:;
        store<U64>(value21, 0, 0ull);
        store<U8>(value21, 20, 1u);
        store<U32>(value21, 16, 0u);
        store<U64>(value21, 8, 0ull);
        value25 = load<U64>(scratch11, 672);
        assigntextbytes(value21, U32(value25), (U32((value25 >> (32ull & 63)))));
        store<F32>(value21, 16, (value31 - value32));
        store<F32>(value21, 12, value32);
    }
    context = load<U32>(scratch16, 0);
    word0 = context;
    if (!load<U32>(word0, 520)) goto done2092;
    word0 = load<U32>(context, 528);
    context = load<U32>(word0, 0);
    word0 = context;
    if (!word0) goto done2092;
    if (!load<U8>(frame, 80)) goto done2092;
    word0 = load<U32>(frame, 84);
    word1 = load<U32>(context, 0);
    if (word0 != load<U32>(word1, 28)) goto done2092;
    if (load<U8>(value19, 924)) {
        owners1573(value19);
        store<U8>(value19, 924, 0u);
    }
    scratch6 = fillmemory(value19, 0u, 912u);
    store<U8>(scratch6, 462, 0u);
    store<U32>(scratch6, 440, 32u);
    store<U32>(scratch6, 432, (scratch6 + 368u));
    store<U32>(scratch6, 356, (scratch6 + 324u));
    store<U32>(scratch6, 320, 64u);
    value5 = scratch6 + 56u;
    store<U32>(scratch6, 312, value5);
    store<U64>(scratch6, 40, 4719772410523796111ull);
    store<U8>(scratch6, 34, 255u);
    store<U16>(scratch6, 32, 65535u);
    store<U32>(scratch6, 456, 4294967295u);
    store<U8>(scratch6, 444, 0u);
    store<U64>(scratch6, 360, 274877906944ull);
    store<U8>(scratch6, 890, 0u);
    store<U32>(scratch6, 868, 32u);
    store<U32>(scratch6, 860, (scratch6 + 796u));
    store<U32>(scratch6, 792, 64u);
    store<U32>(scratch6, 784, (scratch6 + 752u));
    store<U32>(scratch6, 748, 64u);
    value7 = scratch6 + 484u;
    store<U32>(scratch6, 740, value7);
    store<U8>(scratch6, 480, 0u);
    store<U8>(scratch6, 472, 0u);
    store<U64>(scratch6, 448, 4ull);
    store<U64>(scratch6, 880, 18446744069414584320ull);
    store<U8>(scratch6, 872, 0u);
    store<U32>(scratch6, 788, 0u);
    store<U32>(scratch6, 876, 4u);
    store<U32>(scratch6, 912, 0u);
    store<U64>(scratch6, 916, 0ull);
    store<U8>(scratch6, 924, 1u);
    store<U8>(scratch6, 908, 0u);
    store<U8>(scratch6, 900, 0u);
    store<U32>(scratch6, 912, load<U32>(frame, 88));
    value25 = load<U64>(frame, 72);
    store<U64>(scratch6, 916, value25);
    store<U64>(scratch6, 48, value25);
    indirect2350((scratch11 + 1016u), load<U64>(scratch11, 600));
    store<U8>(scratch11, 128, 0u);
    store<U8>(scratch11, 120, 0u);
    store<U8>(scratch11, 116, 0u);
    store<U8>(scratch11, 112, 0u);
    word0 = load<U32>(scratch11, 1020);
    context = load<U8>(scratch11, 1027);
    scratch4 = S32(S8(context)) < 0;
    scratch9 = scratch4 ? word0 : context;
    word0 = scratch9;
    if (word0 >= 4294967280u) goto done1992;
    skip = load<U32>(scratch11, 1016);
    context = scratch11 + 132u;
    if (scratch9 >= 11u) {
        stream = (scratch9 + 16u) & 4294967280u;
        value3 = newblock(stream);
        store<U32>(scratch11, 140, (stream | 2147483648u));
        store<U32>(scratch11, 136, scratch9);
        store<U32>(scratch11, 132, value3);
        goto done2095;
    }
    store<U8>(scratch11, 143, scratch9);
    value3 = context;
    if (scratch9) {
    done2095:;
        word0 = copymemory(value3, (scratch4 ? skip : (scratch11 + 1016u)), scratch9);
    }
    store<U8>((value3 + scratch9), 0u, 0u);
    store<U16>(scratch11, 148, 0u);
    store<U32>(scratch11, 144, 0u);
    store<U64>(scratch11, 152, 4710765210229538816ull);
    store<U8>(scratch6, 16, U32(load<U8>(scratch11, 128)));
    store<U64>(scratch6, 8, load<U64>(scratch11, 120));
    store<U64>(scratch6, 0, load<U64>(scratch11, 112));
    textview{scratch6, 20}.release();
    store<U64>(scratch6, 20, load<U64>(context, 0));
    store<U32>(scratch6, 28, load<U32>(context, 8));
    store<U64>(scratch6, 40, load<U64>(scratch11, 152));
    store<U64>(scratch6, 32, load<U64>(scratch11, 144));
    textview{scratch11, 1016}.release();
    value30 = paths389(scratch6);
    value29 = load<F32>(scratch6, 44);
    value39 = F64(((F32((F64(value29) * 1.4))) + 10.0f));
    word0 = value5;
    decimal1 = 0.0;
    decimal2 = 0.0;
    real3 = value30;
    value29 = value29 * load<F32>(scratch6, 40);
    value29 = value29 + value29;
    if (__builtin_fabsf(value29) < 2147483648.0f) {
        word4 = __builtin_wasm_trunc_s_i32_f32(value29);
        goto done2099;
    }
    word4 = 2147483648u;
done2099:;
    decimal3 = F64(((real3 + (F32(S32((word4 << 1))))) + 10.0f));
    owners1003(word0, decimal1, decimal2, decimal3, value39, 5.0, 5.0, 5.0, 5.0);
    context = scratch11 + 112u;
    browserhooks403(context, value5, 1.0f, 1u, 1u, 1.0f);
    word0 = owners516(value7, context);
    if (!load<U8>(scratch11, 536)) goto done2101;
    context = load<U32>(scratch11, 532);
    word0 = context;
    if (word0 == 4294967295u) goto done2101;
    releasepathid(context);
    store<U32>(scratch11, 532, 4294967295u);
done2101:;
    if (!load<U8>(scratch11, 528)) goto done2102;
    stream = load<U32>(scratch11, 520);
    word0 = stream;
    if (!word0) goto done2102;
    context = load<U32>(stream, 0);
    store<U32>(stream, 0, (context - 1u));
    if (context != 1u) goto done2102;
    indirect371((stream + 4u));
    freeblock(stream);
done2102:;
    if (!(U32(load<U8>(scratch11, 496)) & 1u)) goto done2103;
    context = load<U32>(scratch11, 488);
    word0 = context;
    if (!word0) goto done2103;
    freeblock(context);
done2103:;
    if (!(U32(load<U8>(scratch11, 420)) & 1u)) goto done2104;
    context = load<U32>(scratch11, 412);
    word0 = context;
    if (!word0) goto done2104;
    freeblock(context);
done2104:;
    if (!(U32(load<U8>(scratch11, 376)) & 1u)) goto done2092;
    context = load<U32>(scratch11, 368);
    word0 = context;
    if (!word0) goto done2092;
    freeblock(context);
done2092:;
    clientmem::popframe(scratch11, 1088);
    goto done1969;
done1992:;
    goto done2;
done1969:;
branch1968:;
    textview{frame, 96}.release();
    textview{frame, 60}.release();
    textview{frame, 44}.release();
    context = load<U8>(frame, 40);
    word0 = context;
    if (word0 != 255u) {
        store<U64>(frame, 112, load<U64>(4521512u, 0));
        word0 = frame + 152u;
        word1 = frame + 28u;
        word2 = load<U32>(((frame + 112u) + (context << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(frame, 40, 255u);
    context = load<U8>(frame, 24);
    word0 = context;
    if (word0 == 255u) goto done3;
    store<U64>(frame, 112, load<U64>(4521520u, 0));
    word0 = frame + 152u;
    word1 = frame + 8u;
    word2 = load<U32>(((frame + 112u) + (context << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done3;
done44:;
    stream = 0u;
    context = value3 + 1u;
    word0 = context;
    if (word0 > scratch12) goto done2109;
    store<U32>(value5, 8, context);
    scratch4 = load<S8>((value3 + scratch8), 0u);
    stream = scratch4 & 127u;
    if (S32(scratch4) >= 0) goto done2109;
    if (context == scratch12) goto done2109;
    scratch4 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = context;
        goto done2110;
    }
    store<U32>(value5, 8, value3);
    scratch4 = U32(load<U8>((context + scratch8), 0u));
done2110:;
    stream = ((scratch4 & 127u) << 7) | stream;
    if (S32(S8(scratch4)) >= 0) goto done2109;
    if (value3 == scratch12) goto done2109;
    scratch4 = 0u;
    value7 = value3 + 1u;
    word1 = value7;
    if (scratch12 < word1) {
        value7 = value3;
        goto done2112;
    }
    store<U32>(value5, 8, value7);
    scratch4 = U32(load<U8>((value3 + scratch8), 0u));
done2112:;
    stream = ((scratch4 & 127u) << 14) | stream;
    if (S32(S8(scratch4)) >= 0) goto done2109;
    if (value7 == scratch12) goto done2109;
    value3 = 0u;
    scratch4 = value7 + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = value7;
        goto done2114;
    }
    store<U32>(value5, 8, scratch4);
    value3 = U32(load<U8>((value7 + scratch8), 0u));
done2114:;
    stream = ((value3 & 127u) << 21) | stream;
    if (S32(S8(value3)) >= 0) goto done2109;
    if (scratch4 == scratch12) goto done2109;
    context = scratch4 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((scratch4 + scratch8), 0u)) << 28;
        goto done2116;
    }
    word0 = 0u;
done2116:;
    stream = word0 | stream;
done2109:;
    if (skip) goto done3;
    if (!U32(load<U8>((stream + 4429248u), 0u))) {
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        indirect2452(stream);
    }
    goto done3;
done43:;
    scratch4 = value3 + scratch8;
    if (value3 >= scratch12) {
        value7 = scratch4;
        goto done2119;
    }
    stream = scratch8 + scratch12;
    value7 = scratch4;
    do {
        context = value3 + 1u;
        store<U32>(value5, 8, context);
        if (!U32(load<U8>((value3 + scratch8), 0u))) {
            value3 = context;
            goto done2119;
        }
        ++value7;
        value3 = context;
        word0 = value3;
    } while (word0 != scratch12);
    value3 = scratch12;
    value7 = stream;
done2119:;
    scratch6 = 0u;
    context = value3 + 1u;
    word1 = context;
    if (scratch12 < word1) {
        stream = context;
        context = value3;
        word0 = 0u;
        goto done2123;
    }
    store<U32>(value5, 8, context);
    stream = value3 + 2u;
    word0 = load<U8>((value3 + scratch8), 0u);
done2123:;
    scratch9 = word0;
    if (stream > scratch12) {
        value3 = stream;
        stream = context;
        goto done2125;
    }
    store<U32>(value5, 8, stream);
    value3 = stream + 1u;
    scratch6 = U32(load<U8>((context + scratch8), 0u));
done2125:;
    word0 = frame;
    if (value3 <= scratch12) {
        store<U32>(value5, 8, value3);
        word1 = load<U8>((stream + scratch8), 0u);
        goto done2127;
    }
    word1 = 0u;
done2127:;
    store<U8>(word0, 10, word1);
    store<U8>(frame, 9, scratch6);
    store<U8>(frame, 8, scratch9);
    store<U32>(frame, 0, scratch4);
    store<U32>(frame, 4, (value7 - scratch4));
    if (skip) goto done3;
    buffers521(load<U64>(frame, 0), (frame + 8u));
    goto done3;
done42:;
    if (skip) goto done3;
    browserhooks1539();
    goto done3;
done41:;
    stream = 0u;
    scratch9 = value3 + 4u;
    word1 = scratch9;
    if (scratch12 >= word1) {
        scratch4 = value3 + 1u;
        store<U32>(value5, 8, scratch4);
        value7 = U32(load<U8>((value3 + scratch8), 0u));
        stream = value3 + 2u;
        store<U32>(value5, 8, stream);
        scratch4 = U32(load<U8>((scratch4 + scratch8), 0u));
        value3 = value3 + 3u;
        store<U32>(value5, 8, value3);
        stream = U32(load<U8>((stream + scratch8), 0u));
        store<U32>(value5, 8, scratch9);
        stream = ((value7 | (scratch4 << 8)) | (stream << 16)) | (U32(load<U8>((value3 + scratch8), 0u)) << 24);
    }
    if (skip) goto done3;
    context = load<U32>(context, 1388) + 24896u;
    stream = __builtin_rotateleft32(stream, 15u);
    word0 = stream;
    if (word0 < 32768u) goto done2129;
    word0 = ((load<U32>((context - 24896u), 0u)) + ((stream >> 7) & 252u)) + 1504u;
    context = load<U32>(word0, 0);
    word0 = context;
    if (!word0) goto done2129;
    context = context + ((stream & 511u) * 408u);
    word1 = context;
    if ((stream ^ load<U32>(word1, 28)) > 32767u) goto done2129;
    recordwriters2547(load<U32>(context, 84));
done2129:;
    goto done3;
done40:;
    stream = 0u;
    scratch9 = value3 + 4u;
    word1 = scratch9;
    if (scratch12 >= word1) {
        scratch4 = value3 + 1u;
        store<U32>(value5, 8, scratch4);
        value7 = U32(load<U8>((value3 + scratch8), 0u));
        stream = value3 + 2u;
        store<U32>(value5, 8, stream);
        scratch4 = U32(load<U8>((scratch4 + scratch8), 0u));
        value3 = value3 + 3u;
        store<U32>(value5, 8, value3);
        stream = U32(load<U8>((stream + scratch8), 0u));
        store<U32>(value5, 8, scratch9);
        stream = ((value7 | (scratch4 << 8)) | (stream << 16)) | (U32(load<U8>((value3 + scratch8), 0u)) << 24);
    }
    if (skip) goto done3;
    context = load<U32>(context, 1388) + 24896u;
    stream = __builtin_rotateleft32(stream, 15u);
    word0 = stream;
    if (word0 < 32768u) goto done2131;
    word0 = ((load<U32>((context - 24896u), 0u)) + ((stream >> 7) & 252u)) + 1504u;
    context = load<U32>(word0, 0);
    word0 = context;
    if (!word0) goto done2131;
    context = context + ((stream & 511u) * 408u);
    word1 = context;
    if ((stream ^ load<U32>(word1, 28)) > 32767u) goto done2131;
    context = load<U32>(context, 84);
    word0 = context;
    if (!load<U8>(word0, 200)) {
        value40 = load<F64>(context, 136);
        goto done2132;
    }
    value40 = load<F64>(context, 192);
    if (load<U8>(context, 152)) {
        store<F64>(context, 128, (recordreaders994((context + 128u))));
        store<F64>(context, 144, clockms());
        if (!load<U8>(context, 152)) {
            store<U8>(context, 152, 1u);
        }
        store<F64>(context, 136, value40);
        goto done2134;
    }
    store<F64>(context, 136, value40);
    store<F64>(context, 144, clockms());
    if (!load<U8>(context, 152)) {
        store<U8>(context, 152, 1u);
    }
    value40 = load<F64>(context, 136);
done2134:;
    if (!load<U8>(context, 200)) goto done2132;
    store<U8>(context, 200, 0u);
done2132:;
    store<F64>(context, 128, value40);
done2131:;
    goto done3;
done39:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    value10 = load<U32>(frame, 8);
    if (!(!skip)) goto branch2138;
    scratch9 = load<U32>(context, 1388) + 26840u;
    context = load<U32>(frame, 0);
    value3 = 0u;
    scratch14 = clientmem::pushframe(1024);
    store<U64>(scratch14, 992, 0ull);
    store<U32>(scratch14, 988, context);
    store<U32>(scratch14, 984, value10);
    if (!(load<U8>(6245084u, 0))) goto branch2140;
    recordwriters1281((scratch14 + 16u), (scratch14 + 984u));
    value5 = load<U8>(6244116u, 0);
    word0 = value5;
    if (word0 != U32(load<U8>(scratch14, 16))) goto done2141;
    value7 = (scratch14 + 16u) | 4u;
    skip = 6244120u;
    do {
        scratch6 = value7 + (value3 * 44u);
        context = skip;
        stream = 0u;
        do {
            scratch4 = scratch6 + (stream << 1);
            word0 = load<U8>(scratch4, 0);
            word0 = word0 != U32(load<U8>(context, 0));
            word1 = load<U8>(scratch4, 1);
            scratch4 = word0 | U32(word1 != U32(load<U8>(context, 1)));
            word0 = scratch4;
            if (!(!word0)) goto branch2144;
            context = context + 2u;
            ++stream;
            word0 = stream;
        } while (word0 != 20u);
    branch2144:;
        real1 = load<F32>(scratch6, 40);
        context = scratch4 | U32(real1 != load<F32>(skip, 40));
        word0 = context;
        if (!(!word0)) goto branch2145;
        skip = skip + 44u;
        ++value3;
        word0 = value3;
    } while (word0 != 20u);
branch2145:;
    if (context) goto done2141;
    word0 = load<U8>(scratch14, 924);
    if (word0 != U32(load<U8>(6245024u, 0))) goto done2141;
    stream = U32(load<U8>(6245032u, 0));
    context = load<U8>(scratch14, 932);
    word0 = context;
    if (!word0) goto done2147;
    if (!stream) goto done2147;
    word0 = load<U32>(scratch14, 928);
    if (!(word0 == load<U32>(6245028u, 0))) {
        goto done2141;
    done2147:;
        if (U32(context != 0u) ^ U32(stream != 0u)) goto done2141;
    }
    word0 = load<U8>(scratch14, 940);
    if (word0 != U32(load<U8>(6245040u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 942);
    if (word0 != U32(load<U8>(6245042u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 944);
    if (word0 != U32(load<U8>(6245044u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 946);
    if (word0 != U32(load<U8>(6245046u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 948);
    if (word0 != U32(load<U8>(6245048u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 950);
    if (word0 != U32(load<U8>(6245050u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 952);
    if (word0 != U32(load<U8>(6245052u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 954);
    if (word0 != U32(load<U8>(6245054u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 956);
    if (word0 != U32(load<U8>(6245056u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 958);
    if (word0 != U32(load<U8>(6245058u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 960);
    if (word0 != U32(load<U8>(6245060u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 962);
    if (word0 != U32(load<U8>(6245062u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 964);
    if (word0 != U32(load<U8>(6245064u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 966);
    if (word0 != U32(load<U8>(6245066u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 968);
    if (word0 != U32(load<U8>(6245068u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 970);
    if (word0 != U32(load<U8>(6245070u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 972);
    if (word0 != U32(load<U8>(6245072u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 974);
    if (word0 != U32(load<U8>(6245074u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 976);
    if (word0 != U32(load<U8>(6245076u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 978);
    if (word0 != U32(load<U8>(6245078u, 0))) goto done2141;
    word0 = load<U8>(scratch14, 980);
    if (word0 == U32(load<U8>(6245080u, 0))) goto done2139;
done2141:;
    store<U64>(scratch14, 8, 0ull);
    store<U64>(scratch14, 0, 0ull);
    context = allocblock(64u);
    freeblock(0u);
    store<U32>(scratch14, 12, context);
    store<U32>(scratch14, 8, 64u);
    store<U8>(context, 0, 1u);
    store<U32>(scratch14, 4, 1u);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    if (word0 >= 2u) {
        stream = load<U32>(scratch14, 12);
        goto done2149;
    }
    stream = context ? (context << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (!context);
    skip = load<U32>(scratch14, 12);
    stream = allocblock(context);
    store<U8>(stream, 0, U32(load<U8>(skip, 0)));
    freeblock(skip);
    store<U32>(scratch14, 12, stream);
    store<U32>(scratch14, 8, context);
done2149:;
    store<U8>(stream, 1, value5);
    store<U32>(scratch14, 4, 2u);
    store<U64>(scratch14, 1008, 0ull);
    store<U64>(scratch14, 1000, 0ull);
    context = 0u;
    do {
        stream = context * 44u;
        actions1562((scratch14 + 1000u), (stream + 6244120u));
        value29 = load<F32>((stream + 6244160u), 0u);
        store<U32>(scratch14, 1000, 0u);
        stream = load<U32>(scratch14, 1008);
        word0 = stream;
        value5 = load<U32>(scratch14, 1004);
        scratch4 = value5 + 4u;
        word1 = scratch4;
        if (word0 >= word1) {
            value3 = load<U32>(scratch14, 1012);
            goto done2153;
        }
        stream = stream ? (stream << 1) : 64u;
        do {
            skip = stream;
            stream = skip << 1;
        } while (skip < scratch4);
        value7 = load<U32>(scratch14, 1012);
        value3 = allocblock(skip);
        stream = copymemory(value3, value7, value5);
        freeblock(value7);
        store<U32>(scratch14, 1012, stream);
        store<U32>(scratch14, 1008, skip);
    done2153:;
        store<F32>((value3 + value5), 0u, value29);
        store<U32>(scratch14, 1004, scratch4);
        ++context;
        word0 = context;
    } while (word0 != 20u);
    stream = 0u;
    context = scratch4;
    do {
        skip = context > 127u;
        store<U8>(((scratch14 + 1016u) + stream), 0u, ((context & 127u) | (skip << 7)));
        ++stream;
        context = context >> 7;
    } while (skip);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    scratch6 = load<U32>(scratch14, 4);
    scratch12 = scratch6 + stream;
    word1 = scratch12;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2158;
    }
    context = context ? (context << 1) : 64u;
    do {
        skip = context;
        context = skip << 1;
    } while (skip < scratch12);
    value5 = load<U32>(scratch14, 12);
    context = allocblock(skip);
    value7 = copymemory(context, value5, scratch6);
    freeblock(value5);
    store<U32>(scratch14, 12, value7);
    store<U32>(scratch14, 8, skip);
done2158:;
    word0 = copymemory((context + scratch6), (scratch14 + 1016u), stream);
    store<U32>(scratch14, 4, scratch12);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch4 + scratch12;
    word1 = value5;
    if (word0 >= word1) {
        stream = load<U32>(scratch14, 12);
        goto done2162;
    }
    stream = context ? (context << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < value5);
    value7 = load<U32>(scratch14, 12);
    stream = allocblock(context);
    skip = copymemory(stream, value7, scratch12);
    freeblock(value7);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, context);
done2162:;
    word0 = copymemory((stream + scratch12), value3, scratch4);
    store<U32>(scratch14, 4, value5);
    freeblock(value3);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245024u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = load<U32>(scratch14, 4);
    value5 = value7 + 1u;
    word1 = value5;
    if (word0 >= word1) {
        stream = load<U32>(scratch14, 12);
        goto done2166;
    }
    stream = context ? (context << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < value5);
    scratch4 = load<U32>(scratch14, 12);
    stream = allocblock(context);
    skip = copymemory(stream, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, context);
done2166:;
    store<U8>((stream + value7), 0u, 1u);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = value7 + 2u;
    word1 = value7;
    if (word0 >= word1) {
        stream = load<U32>(scratch14, 12);
        goto done2170;
    }
    stream = context ? (context << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < value7);
    scratch4 = load<U32>(scratch14, 12);
    stream = allocblock(context);
    skip = copymemory(stream, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, context);
done2170:;
    store<U8>((stream + value5), 0u, value3);
    store<U32>(scratch14, 4, value7);
    owners2415(scratch14);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245040u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    scratch6 = load<U32>(scratch14, 4);
    value7 = scratch6 + 1u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2174;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, scratch6);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2174:;
    store<U8>((context + scratch6), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 2u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2178;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2178:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245042u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 3u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2182;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2182:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 4u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2186;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2186:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245044u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 5u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2190;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2190:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 6u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2194;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2194:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245046u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 7u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2198;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2198:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 8u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2202;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2202:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245048u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 9u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2206;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2206:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 10u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2210;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2210:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245050u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 11u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2214;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2214:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 12u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2218;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2218:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245052u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 13u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2222;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2222:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 14u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2226;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2226:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245054u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 15u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2230;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2230:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 16u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2234;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2234:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245056u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 17u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2238;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2238:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 18u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2242;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2242:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245058u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 19u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2246;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2246:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 20u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2250;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2250:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245060u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 21u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2254;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2254:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 22u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2258;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2258:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245062u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 23u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2262;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2262:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 24u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2266;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2266:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245064u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 25u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2270;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2270:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 26u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2274;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2274:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245066u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 27u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2278;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2278:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 28u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2282;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2282:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245068u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 29u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2286;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2286:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 30u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2290;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2290:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245070u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 31u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2294;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2294:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 32u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2298;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2298:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245072u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 33u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2302;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2302:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 34u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2306;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2306:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245074u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 35u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2310;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2310:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 36u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2314;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2314:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245076u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 37u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2318;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2318:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 38u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2322;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2322:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245078u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 39u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2326;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2326:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 40u;
    word1 = value5;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2330;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value5);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2330:;
    store<U8>((context + value7), 0u, value3);
    store<U32>(scratch14, 4, value5);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value3 = U32(load<U8>(6245080u, 0));
    context = load<U32>(scratch14, 8);
    word0 = context;
    value7 = scratch6 + 41u;
    word1 = value7;
    if (word0 >= word1) {
        context = load<U32>(scratch14, 12);
        goto done2334;
    }
    context = context ? (context << 1) : 64u;
    do {
        stream = context;
        context = stream << 1;
    } while (stream < value7);
    scratch4 = load<U32>(scratch14, 12);
    context = allocblock(stream);
    skip = copymemory(context, scratch4, value5);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, stream);
done2334:;
    store<U8>((context + value5), 0u, 1u);
    store<U32>(scratch14, 4, value7);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    context = load<U32>(scratch14, 8);
    word0 = context;
    value5 = scratch6 + 42u;
    word1 = value5;
    if (word0 >= word1) {
        stream = load<U32>(scratch14, 12);
        goto done2338;
    }
    stream = context ? (context << 1) : 64u;
    do {
        context = stream;
        stream = context << 1;
    } while (context < value5);
    scratch4 = load<U32>(scratch14, 12);
    stream = allocblock(context);
    skip = copymemory(stream, scratch4, value7);
    freeblock(scratch4);
    store<U32>(scratch14, 12, skip);
    store<U32>(scratch14, 8, context);
done2338:;
    store<U8>((stream + value7), 0u, value3);
    scratch8 = load<U32>((scratch9 - 26840u), 0u);
    if (load<U32>(scratch14, 0)) {
        store<U32>(scratch14, 0, 0u);
    }
    value7 = load<U32>(scratch14, 12);
    stream = 0u;
    context = scratch14 | 4u;
    store<U32>(context, 8, 0u);
    store<U64>(context, 0, 0ull);
    scratch15 = newblock(28u);
    store<U32>(scratch15, 12, 0u);
    store<U32>(scratch15, 0, 4429636u);
    store<U64>(scratch15, 4, 0ull);
    scratch4 = allocblock(64u);
    store<U32>(scratch15, 24, scratch4);
    store<U32>(scratch15, 20, 64u);
    store<U8>(scratch4, 0, 90u);
    store<U32>(scratch15, 16, 1u);
    context = value5;
    do {
        value3 = stream;
        skip = context > 127u;
        store<U8>((value3 + (scratch14 + 1000u)), 0u, ((context & 127u) | (skip << 7)));
        ++stream;
        context = context >> 7;
    } while (skip);
    skip = value3 + 2u;
    if (value3 < 63u) {
        context = scratch4;
        goto done2343;
    }
    context = 128u;
    do {
        value3 = context;
        context = value3 << 1;
    } while (skip > value3);
    context = allocblock(value3);
    store<U8>(context, 0, U32(load<U8>(scratch4, 0)));
    freeblock(scratch4);
    store<U32>(scratch15, 24, context);
    store<U32>(scratch15, 20, value3);
done2343:;
    word0 = copymemory((context + 1u), (scratch14 + 1000u), stream);
    store<U32>(scratch15, 16, skip);
    if (value5) {
        scratch6 = value5 + value7;
        value3 = value7;
        do {
            scratch9 = U32(load<U8>(value3, 0));
            if (load<U32>(scratch15, 12)) {
                store<U32>(scratch15, 12, 0u);
            }
            context = load<U32>(scratch15, 20);
            word0 = context;
            scratch4 = skip + 1u;
            word1 = scratch4;
            if (word0 >= word1) {
                stream = load<U32>(scratch15, 24);
                goto done2349;
            }
            stream = context ? (context << 1) : 64u;
            do {
                context = stream;
                stream = context << 1;
            } while (context < scratch4);
            scratch12 = load<U32>(scratch15, 24);
            stream = allocblock(context);
            value5 = copymemory(stream, scratch12, skip);
            freeblock(scratch12);
            store<U32>(scratch15, 24, value5);
            store<U32>(scratch15, 20, context);
        done2349:;
            store<U8>((stream + skip), 0u, scratch9);
            store<U32>(scratch15, 16, scratch4);
            skip = scratch4;
            ++value3;
            word0 = value3;
        } while (word0 != scratch6);
    }
    scratch4 = load<U32>(scratch8, 1420);
    store<U32>(scratch8, 1420, (scratch4 + 1u));
    context = load<U32>((scratch8 + 1412u), 0u);
    word0 = context;
    value3 = load<U32>(scratch8, 1408);
    scratch6 = value3 + 1u;
    word1 = scratch6;
    if (word0 < word1) {
        context = context ? (context << 1) : 4u;
        do {
            stream = context;
            context = stream << 1;
        } while (stream < scratch6);
        scratch9 = load<U32>((scratch8 + 1416u), 0u);
        value5 = allocblock((stream << 4));
        if (load<U32>(scratch8, 1408)) {
            skip = 0u;
            do {
                context = skip << 4;
                scratch12 = value5 + context;
                context = context + scratch9;
                store<U32>(scratch12, 0, load<U32>(context, 0));
                store<U32>(scratch12, 4, load<U32>(context, 4));
                store<U32>(scratch12, 8, load<U32>(context, 8));
                store<U64>(context, 4, 0ull);
                store<U8>(scratch12, 12, U32(load<U8>(context, 12)));
                indirect534(context);
                ++skip;
                word0 = skip;
            } while (word0 < load<U32>(scratch8, 1408));
        }
        freeblock(scratch9);
        store<U32>(scratch8, 1416, value5);
        store<U32>(scratch8, 1412, stream);
    }
    context = (load<U32>((scratch8 + 1416u), 0u)) + (value3 << 4);
    store<U32>(context, 4, (scratch15 + 12u));
    store<U32>(context, 0, scratch4);
    store<U8>(context, 12, 1u);
    store<U32>(context, 8, scratch15);
    store<U32>(scratch8, 1408, scratch6);
    freeblock(value7);
    store<U32>(scratch14, 4, 0u);
    freeblock(load<U32>(scratch14, 12));
    goto done2139;
branch2140:;
    recordwriters1281((scratch14 + 16u), (scratch14 + 984u));
    if (load<U8>(6245084u, 0)) {
        word0 = copymemory(6244116u, (scratch14 + 16u), 967u);
        goto done2139;
    }
    word0 = copymemory(6244116u, (scratch14 + 16u), 968u);
    store<U8>(6245084u, 0, 1u);
done2139:;
    clientmem::popframe(scratch14, 1024);
branch2138:;
    freeblock(value10);
    goto done3;
done38:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    scratch6 = clientmem::pushframe(16);
    store<U64>(frame, 0, 0ull);
    store<U32>(frame, 8, 0u);
    if (!load<U32>(value5, 12)) {
        value7 = load<U32>(value5, 8);
        goto done2357;
    }
    store<U32>(value5, 12, 0u);
    value7 = load<U32>(value5, 8) + 1u;
    store<U32>(value5, 8, value7);
done2357:;
    value10 = load<U32>(value5, 0);
    value3 = value10 + value7;
    stream = value3;
    word0 = stream;
    scratch12 = load<U32>(value5, 4);
    word1 = scratch12;
    if (value7 >= word1) goto done2359;
    scratch9 = value10 + scratch12;
    context = value7;
    stream = value3;
    do {
        scratch4 = context + 1u;
        store<U32>(value5, 8, scratch4);
        if (!U32(load<U8>((context + value10), 0u))) goto done2359;
        ++stream;
        context = scratch4;
        word0 = context;
    } while (word0 != scratch12);
    stream = scratch9;
done2359:;
    value5 = stream - value3;
    word0 = value5;
    if (word0 < 4294967280u) {
        if (value5 <= 10u) {
            store<U8>(scratch6, 11, value5);
            context = scratch6;
            goto done2363;
        }
        scratch4 = (value5 + 16u) & 4294967280u;
        context = newblock(scratch4);
        store<U32>(scratch6, 8, (scratch4 | 2147483648u));
        store<U32>(scratch6, 0, context);
        store<U32>(scratch6, 4, value5);
    done2363:;
        if (stream == value3) goto done2365;
        scratch4 = (stream - (value7 + value10)) & 7u;
        if (scratch4) {
            value5 = 0u;
            do {
                store<U8>(context, 0, U32(load<U8>(value3, 0)));
                ++context;
                ++value3;
                ++value5;
                word0 = value5;
            } while (word0 != scratch4);
        }
        if ((((value7 ^ 4294967295u) + stream) - value10) < 7u) goto done2365;
        do {
            store<U8>(context, 0, U32(load<U8>(value3, 0)));
            store<U8>(context, 1, U32(load<U8>(value3, 1)));
            store<U8>(context, 2, U32(load<U8>(value3, 2)));
            store<U8>(context, 3, U32(load<U8>(value3, 3)));
            store<U8>(context, 4, U32(load<U8>(value3, 4)));
            store<U8>(context, 5, U32(load<U8>(value3, 5)));
            store<U8>(context, 6, U32(load<U8>(value3, 6)));
            store<U8>(context, 7, U32(load<U8>(value3, 7)));
            context = context + 8u;
            value3 = value3 + 8u;
            word0 = value3;
        } while (word0 != stream);
    done2365:;
        store<U8>(context, 0, 0u);
        textview{frame}.release();
        store<U64>(frame, 0, load<U64>(scratch6, 0));
        store<U32>(frame, 8, load<U32>(scratch6, 8));
        clientmem::popframe(scratch6, 16);
        goto done2361;
    }
    goto done2;
done2361:;
    if (!skip) {
        word1 = load<U32>(frame, 0);
        word3 = S32(load<S8>(frame, 11)) < 0;
        strings706(399519u, (word3 ? word1 : frame));
    }
    if (S32(load<S8>(frame, 11)) >= 0) goto done3;
    freeblock(load<U32>(frame, 0));
    goto done3;
done37:;
    store<U32>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    owners969(value5, frame);
    value3 = load<U32>(frame, 8);
    if (!skip) {
        value7 = load<U32>(context, 1388) + 24900u;
        context = 0u;
        scratch4 = load<U32>(frame, 0);
        if (scratch4) {
            skip = 64u;
            do {
                context = skip;
                skip = context << 1;
            } while (context < scratch4);
            word0 = allocblock(context);
            goto done2372;
        }
        word0 = 0u;
    done2372:;
        stream = copymemory(word0, value3, scratch4);
        store<U64>(value7, 4, 0ull);
        freeblock(load<U32>(value7, 16));
        store<U8>(value7, 20, 0u);
        store<U32>(value7, 16, stream);
        store<U32>(value7, 12, context);
        store<U32>(value7, 8, scratch4);
        localization1233(value7);
    }
    freeblock(value3);
    goto done3;
done36:;
    stream = value3 + 4u;
    word1 = stream;
    if (scratch12 < word1) {
        stream = value3;
        word0 = 0u;
        goto done2374;
    }
    scratch4 = value3 + 1u;
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
    scratch9 = value3 + 2u;
    store<U32>(value5, 8, scratch9);
    value7 = U32(load<U8>((scratch4 + scratch8), 0u));
    scratch4 = value3 + 3u;
    store<U32>(value5, 8, scratch4);
    value3 = U32(load<U8>((scratch8 + scratch9), 0u));
    store<U32>(value5, 8, stream);
    word0 = ((scratch6 | (value7 << 8)) | (value3 << 16)) | (U32(load<U8>((scratch4 + scratch8), 0u)) << 24);
done2374:;
    scratch4 = word0;
    word0 = frame;
    value3 = stream + 1u;
    word2 = value3;
    if (scratch12 >= word2) {
        store<U32>(value5, 8, value3);
        word1 = load<U8>((stream + scratch8), 0u);
        goto done2376;
    }
    word1 = 0u;
done2376:;
    store<U8>(word0, 4, word1);
    store<U32>(frame, 0, U32(__builtin_rotateleft32(scratch4, 15u)));
    if (skip) goto done3;
    feedback::receivehit(context, frame);
    goto done3;
done35:;
    __builtin_trap();
done34:;
    context = value3 + scratch8;
    if (value3 >= scratch12) {
        scratch4 = context;
        goto done33;
    }
    scratch6 = scratch8 + scratch12;
    scratch4 = context;
    do {
        stream = value3 + 1u;
        store<U32>(value5, 8, stream);
        if (!U32(load<U8>((value3 + scratch8), 0u))) goto done33;
        ++scratch4;
        value3 = stream;
        word0 = value3;
    } while (word0 != scratch12);
    scratch4 = scratch6;
done33:;
    store<U32>(frame, 8, context);
    store<U32>(frame, 12, (scratch4 - context));
    store<U32>(frame, 0, scratch9);
    store<U32>(frame, 4, (value7 - scratch9));
    if (skip) goto done3;
    word0 = load<U32>(5983984u, 0);
    context = load<U8>(5983991u, 0);
    word1 = context;
    context = S32(S8(context)) < 0;
    stream = context ? word0 : word1;
    word0 = stream;
    value25 = load<U64>(frame, 0);
    wide1 = value25;
    if (word0 != (U32((wide1 >> (32ull & 63))))) goto done2389;
    if (stream) {
        word0 = load<U32>(5983980u, 0);
        if ((comparebytes((context ? word0 : 5983980u), U32(value25), stream))) goto done2389;
    }
    value25 = load<U64>(frame, 8);
    assigntextbytes(5983980u, U32(value25), (U32((value25 >> (32ull & 63)))));
done2389:;
    if (load<U32>(frame, 12)) {
        value25 = load<U64>(frame, 8);
        assigntextbytes(5983992u, U32(value25), (U32((value25 >> (32ull & 63)))));
    }
    goto done3;
done4:;
    value7 = 0u;
    store<U8>(frame, 6, 0u);
    store<U16>(frame, 4, 0u);
    scratch9 = frame | 4u;
    context = value3 + 1u;
    word0 = context;
    if (word0 > scratch12) goto done2392;
    store<U32>(value5, 8, context);
    stream = load<S8>((value3 + scratch8), 0u);
    value7 = stream & 127u;
    if (S32(stream) >= 0) goto done2392;
    if (context == scratch12) goto done2392;
    scratch6 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (scratch12 < word1) {
        value3 = context;
        goto done2393;
    }
    store<U32>(value5, 8, value3);
    scratch6 = U32(load<U8>((context + scratch8), 0u));
done2393:;
    value7 = ((scratch6 & 127u) << 7) | value7;
    if (S32(S8(scratch6)) >= 0) goto done2392;
    if (value3 == scratch12) goto done2392;
    scratch6 = 0u;
    scratch4 = value3 + 1u;
    word1 = scratch4;
    if (scratch12 < word1) {
        scratch4 = value3;
        goto done2395;
    }
    store<U32>(value5, 8, scratch4);
    scratch6 = U32(load<U8>((value3 + scratch8), 0u));
done2395:;
    value7 = ((scratch6 & 127u) << 14) | value7;
    if (S32(S8(scratch6)) >= 0) goto done2392;
    if (scratch4 == scratch12) goto done2392;
    value3 = 0u;
    scratch6 = scratch4 + 1u;
    word1 = scratch6;
    if (scratch12 < word1) {
        scratch6 = scratch4;
        goto done2397;
    }
    store<U32>(value5, 8, scratch6);
    value3 = U32(load<U8>((scratch4 + scratch8), 0u));
done2397:;
    value7 = ((value3 & 127u) << 21) | value7;
    if (S32(S8(value3)) >= 0) goto done2392;
    if (scratch6 == scratch12) goto done2392;
    context = scratch6 + 1u;
    word1 = context;
    if (scratch12 >= word1) {
        store<U32>(value5, 8, context);
        word0 = U32(load<U8>((scratch6 + scratch8), 0u)) << 28;
        goto done2399;
    }
    word0 = 0u;
done2399:;
    value7 = word0 | value7;
done2392:;
    store<U32>(frame, 0, value7);
    recordwriters479(scratch9, value5);
    stream = load<U32>(value5, 8) + 1u;
    word0 = stream;
    if (word0 > load<U32>(value5, 4)) goto done2400;
    context = load<U32>(value5, 12) + 1u;
    store<U32>(value5, 12, context);
    if (context != 8u) goto done2400;
    store<U32>(value5, 8, stream);
    store<U32>(value5, 12, 0u);
done2400:;
    if (skip) goto done3;
    skip = U32(load<U8>(frame, 5));
    stream = U32(load<U8>(frame, 4));
    context = load<U32>(frame, 0);
    if (!load<U8>(5217672u, 0)) {
        owners551(5217620u);
        store<U64>(5217648u, 0, 0ull);
        store<U32>(5217644u, 0, 4429200u);
        store<U32>(5217620u, 0, 4423792u);
        store<U8>(5217668u, 0, 0u);
        store<U32>(5217664u, 0, 0u);
        store<U32>(5217656u, 0, 0u);
        store<U8>(5217672u, 0, 1u);
    }
    recordwriters1064(frame, 5217644u, stream, skip);
    word0 = load<U32>(frame, 0);
    word1 = load<U32>(5217644u, 0);
    if (word0 == (word1 + load<U32>(5217656u, 0))) goto done2402;
    word0 = load<U32>(frame, 4);
    if (load<U32>(word0, 4) != context) goto done2402;
    recordwriters684((frame + 112u), 5217644u, load<U64>(frame, 0));
done2402:;
    if (load<U32>(5217652u, 0)) goto done3;
    store<U8>(5217668u, 0, 0u);
done3:;
    clientmem::popframe(frame, 160);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

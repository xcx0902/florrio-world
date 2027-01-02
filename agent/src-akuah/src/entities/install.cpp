#include "functions.hpp"

// 原函式 2372
void installcomponents(U32 entity, U32 mask, U32 flags) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, frame = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest7;
    U32 copydest8;
    U32 copydest9;
    U32 copydest10;
    U32 copydest11;
    U32 copydest12;
    U32 copydest13;
    U32 copydest14;
    U32 value15 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (!(flags & 16u)) {
        value9 = entity + 148u;
        value10 = entity + 136u;
        value15 = entity + 120u;
        goto done3;
    }
    store<U32>(frame, 8, 0u);
    if (!load<U32>(mask, 12)) {
        flags = load<U32>(mask, 8);
        goto done5;
    }
    store<U32>(mask, 12, 0u);
    flags = load<U32>(mask, 8) + 1u;
    store<U32>(mask, 8, flags);
done5:;
    value3 = load<U32>(mask, 4) - flags;
    if (value3 <= 3u) {
        value4 = frame + 8u;
        word0 = fillmemory((value4 + value3), 0u, (4u - value3));
        word1 = load<U32>(mask, 0) + flags;
        word0 = copymemory(value4, word1, value3);
        value8 = U32(load<U8>(frame, 11));
        goto done7;
    }
    word1 = load<U32>(mask, 0) + flags;
    value3 = load<U32>(word1, 0);
    store<U32>(frame, 8, value3);
    value8 = value3 >> 24;
    value3 = 4u;
done7:;
    store<U32>(mask, 8, (flags + value3));
    store<U8>(frame, 11, (value8 & 63u));
    flags = load<U32>(frame, 8);
    if (flags & 1u) {
        word0 = owners1067(entity);
    }
    if (flags & 2u) {
        word0 = owners650(entity);
    }
    if (flags & 4u) {
        word0 = owners1241(entity);
    }
    if (flags & 8u) {
        word0 = owners1240(entity);
    }
    if (flags & 16u) {
        word0 = owners840(entity);
    }
    if (flags & 32u) {
        word0 = owners1239(entity);
    }
    if (flags & 64u) {
        word0 = owners970(entity);
    }
    if (S32(S8(flags)) < 0) {
        word0 = owners1066(entity);
    }
    value3 = flags >> 8;
    if (!(value3 & 1u)) goto done17;
    if ((U32(load<U8>(entity, 58)) & 1u)) goto done17;
    value4 = entities::entityview{entity}.registry();
    store<U8>(value4, 0, 1u);
    mask = load<U32>(value4, 1388);
    store<U32>(mask, 8, entity);
    store<U32>(mask, 16, 0u);
    value4 = load<U32>(value4, 1344);
    store<U64>(mask, 20, 0ull);
    store<U32>(mask, 16, value4);
    store<U64>(mask, 28, 0ull);
    store<U64>(mask, 36, 0ull);
    store<U64>(mask, 42, 0ull);
    store<U64>(mask, 56, 0ull);
    store<U64>((mask + 64u), 0u, 0ull);
    store<U8>(entity, 58, (U32(load<U8>(entity, 58)) | 1u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 384);
    store<U16>(mask, 12, value5);
    value9 = mask + 8u;
    mask = load<U32>(value4, 388);
    word0 = mask;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value8 = load<U32>(value4, 392);
        goto done18;
    }
    value8 = mask ? (mask << 1) : 16u;
    do {
        mask = value8;
        value8 = mask << 1;
    } while (mask < value6);
    value7 = load<U32>(value4, 392);
    value8 = allocblock((mask << 2));
    copydest = copymemory(value8, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 392, copydest);
    store<U32>(value4, 388, mask);
done18:;
    store<U32>((value8 + (value5 << 2)), 0u, value9);
    store<U32>(value4, 384, value6);
done17:;
    if (value3 & 2u) {
        word0 = owners1544(entity);
    }
    if (value3 & 4u) {
        word0 = owners1065(entity);
    }
    if (!(value3 & 8u)) goto done23;
    if ((U32(load<U8>(entity, 58)) & 8u)) goto done23;
    value4 = entities::entityview{entity}.registry();
    store<U8>(value4, 1, 1u);
    mask = load<U32>(value4, 1388);
    store<U32>(mask, 72, entity);
    store<U32>(mask, 80, 0u);
    value4 = load<U32>(value4, 1344);
    store<U64>(mask, 84, 0ull);
    store<U32>(mask, 80, value4);
    store<U64>(mask, 92, 0ull);
    store<U32>(mask, 100, 0u);
    store<U8>(entity, 58, (U32(load<U8>(entity, 58)) | 8u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 532);
    store<U16>(mask, 76, value5);
    value9 = mask + 72u;
    mask = load<U32>(value4, 536);
    word0 = mask;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value8 = load<U32>(value4, 540);
        goto done24;
    }
    value8 = mask ? (mask << 1) : 16u;
    do {
        mask = value8;
        value8 = mask << 1;
    } while (mask < value6);
    value7 = load<U32>(value4, 540);
    value8 = allocblock((mask << 2));
    copydest2 = copymemory(value8, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 540, copydest2);
    store<U32>(value4, 536, mask);
done24:;
    store<U32>((value8 + (value5 << 2)), 0u, value9);
    store<U32>(value4, 532, value6);
done23:;
    if (value3 & 16u) {
        word0 = owners729(entity);
    }
    if (value3 & 32u) {
        word0 = owners900(entity);
    }
    if (value3 & 64u) {
        word0 = owners1238(entity);
    }
    if (S32(S8(value3)) < 0) {
        word0 = owners1542(entity);
    }
    value3 = flags >> 16;
    if (value3 & 1u) {
        word0 = owners1237(entity);
    }
    if (value3 & 2u) {
        word0 = owners783(entity);
    }
    if (value3 & 4u) {
        owners2288(entity);
    }
    if (value3 & 8u) {
        word0 = owners1541(entity);
    }
    if (!(value3 & 16u)) goto done35;
    if ((U32(load<U8>(entity, 59)) & 16u)) goto done35;
    value4 = entities::entityview{entity}.registry();
    store<U8>(value4, 3, 1u);
    mask = load<U32>(value4, 1388);
    store<U32>(mask, 480, entity);
    store<U32>(mask, 488, 0u);
    value4 = load<U32>(value4, 1344);
    store<U32>(mask, 496, 0u);
    store<U8>(mask, 492, 0u);
    store<U32>(mask, 488, value4);
    store<U8>(entity, 59, (U32(load<U8>(entity, 59)) | 16u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 960);
    store<U16>(mask, 484, value5);
    value9 = mask + 480u;
    mask = load<U32>(value4, 964);
    word0 = mask;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value8 = load<U32>(value4, 968);
        goto done36;
    }
    value8 = mask ? (mask << 1) : 16u;
    do {
        mask = value8;
        value8 = mask << 1;
    } while (mask < value6);
    value7 = load<U32>(value4, 968);
    value8 = allocblock((mask << 2));
    copydest3 = copymemory(value8, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 968, copydest3);
    store<U32>(value4, 964, mask);
done36:;
    store<U32>((value8 + (value5 << 2)), 0u, value9);
    store<U32>(value4, 960, value6);
done35:;
    if (value3 & 32u) {
        word0 = owners682(entity);
    }
    if (value3 & 64u) {
        word0 = owners899(entity);
    }
    if (S32(S8(value3)) < 0) {
        word0 = owners1236(entity);
    }
    value4 = flags >> 24;
    if (!(value4 & 1u)) goto done42;
    if ((U32(entities::entityview{entity}.parentflags()) & 1u)) goto done42;
    flags = entities::entityview{entity}.registry();
    store<U8>(flags, 4, 1u);
    mask = load<U32>(flags, 1388);
    store<U32>(mask, 504, entity);
    store<U32>(mask, 512, 0u);
    flags = load<U32>(flags, 1344);
    store<U64>(mask, 516, 0ull);
    store<U32>(mask, 512, flags);
    store<U64>(mask, 524, 0ull);
    store<U64>(mask, 536, 0ull);
    store<U64>(mask, 544, 0ull);
    store<U32>(mask, 552, 0u);
    store<U64>(mask, 560, 0ull);
    store<U64>(mask, 568, 0ull);
    store<U64>(mask, 576, 0ull);
    store<U32>(mask, 584, 0u);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 1u));
    value3 = entities::entityview{entity}.registry();
    value8 = load<U32>(value3, 1152);
    store<U16>(mask, 508, value8);
    value7 = mask + 504u;
    mask = load<U32>((value3 + 1156u), 0u);
    word0 = mask;
    value5 = value8 + 1u;
    if (word0 >= value5) {
        flags = load<U32>((value3 + 1160u), 0u);
        goto done43;
    }
    flags = mask ? (mask << 1) : 16u;
    do {
        mask = flags;
        flags = mask << 1;
    } while (mask < value5);
    value9 = value3 + 1160u;
    value6 = load<U32>(value9, 0);
    flags = allocblock((mask << 2));
    copydest4 = copymemory(flags, value6, (value8 << 2));
    freeblock(value6);
    store<U32>(value9, 0, copydest4);
    store<U32>(value3, 1156, mask);
done43:;
    store<U32>((flags + (value8 << 2)), 0u, value7);
    store<U32>(value3, 1152, value5);
done42:;
    if (!(value4 & 2u)) goto done46;
    if ((U32(entities::entityview{entity}.parentflags()) & 2u)) goto done46;
    flags = entities::entityview{entity}.registry();
    store<U8>(flags, 5, 1u);
    mask = load<U32>(flags, 1388);
    store<U32>((mask + 600u), 0u, 0u);
    value7 = mask + 592u;
    store<U32>(value7, 0, entity);
    flags = load<U32>(flags, 1344);
    store<U64>((mask + 7416u), 0u, 0ull);
    store<U32>(mask, 600, flags);
    store<U64>((mask + 7424u), 0u, 0ull);
    store<U32>((mask + 7432u), 0u, 0u);
    word0 = fillmemory((mask + 604u), 0u, 6810u);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 2u));
    value3 = entities::entityview{entity}.registry();
    value8 = load<U32>(value3, 1164);
    store<U16>(mask, 596, value8);
    mask = load<U32>((value3 + 1168u), 0u);
    word0 = mask;
    value5 = value8 + 1u;
    if (word0 >= value5) {
        flags = load<U32>((value3 + 1172u), 0u);
        goto done47;
    }
    flags = mask ? (mask << 1) : 16u;
    do {
        mask = flags;
        flags = mask << 1;
    } while (mask < value5);
    value9 = value3 + 1172u;
    value6 = load<U32>(value9, 0);
    flags = allocblock((mask << 2));
    copydest5 = copymemory(flags, value6, (value8 << 2));
    freeblock(value6);
    store<U32>(value9, 0, copydest5);
    store<U32>(value3, 1168, mask);
done47:;
    store<U32>((flags + (value8 << 2)), 0u, value7);
    store<U32>(value3, 1164, value5);
done46:;
    if (!(value4 & 4u)) goto done50;
    mask = entities::entityview{entity}.parentflags();
    if ((mask & 4u)) goto done50;
    store<U32>(entity, 128, 0u);
    value7 = entity + 120u;
    store<U32>(value7, 0, entity);
    value3 = entities::entityview{entity}.registry();
    flags = load<U32>(value3, 1344);
    store<U64>(entity, 160, 0ull);
    value8 = entity + 148u;
    store<U32>(entity, 156, value8);
    store<U32>(entity, 152, value8);
    store<U32>(entity, 148, 0u);
    value8 = entity + 136u;
    store<U32>(entity, 144, value8);
    store<U32>(entity, 140, value8);
    store<U64>(entity, 132, 0ull);
    store<U32>(entity, 128, flags);
    entities::entityview{entity}.setparentflags((mask | 4u));
    value8 = load<U32>(value3, 1176);
    store<U16>(entity, 124, value8);
    mask = load<U32>((value3 + 1180u), 0u);
    word0 = mask;
    value5 = value8 + 1u;
    if (word0 >= value5) {
        flags = load<U32>((value3 + 1184u), 0u);
        goto done51;
    }
    flags = mask ? (mask << 1) : 16u;
    do {
        mask = flags;
        flags = mask << 1;
    } while (mask < value5);
    value9 = value3 + 1184u;
    value6 = load<U32>(value9, 0);
    flags = allocblock((mask << 2));
    copydest6 = copymemory(flags, value6, (value8 << 2));
    freeblock(value6);
    store<U32>(value9, 0, copydest6);
    store<U32>(value3, 1180, mask);
done51:;
    store<U32>((flags + (value8 << 2)), 0u, value7);
    store<U32>(value3, 1176, value5);
done50:;
    if (value4 & 8u) {
        word0 = owners1540(entity);
    }
    if (!(value4 & 16u)) goto done55;
    if ((U32(entities::entityview{entity}.parentflags()) & 16u)) goto done55;
    mask = entities::entityview{entity}.registry();
    store<U8>(mask, 6, 1u);
    mask = load<U32>(mask, 1388);
    value7 = owners649((mask + 7440u), entity);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 16u));
    value3 = entities::entityview{entity}.registry();
    value8 = load<U32>(value3, 1232);
    store<U16>((mask + 7444u), 0u, value8);
    mask = load<U32>((value3 + 1236u), 0u);
    word0 = mask;
    value5 = value8 + 1u;
    if (word0 >= value5) {
        flags = load<U32>((value3 + 1240u), 0u);
        goto done56;
    }
    flags = mask ? (mask << 1) : 16u;
    do {
        mask = flags;
        flags = mask << 1;
    } while (mask < value5);
    value9 = value3 + 1240u;
    value6 = load<U32>(value9, 0);
    flags = allocblock((mask << 2));
    copydest7 = copymemory(flags, value6, (value8 << 2));
    freeblock(value6);
    store<U32>(value9, 0, copydest7);
    store<U32>(value3, 1236, mask);
done56:;
    store<U32>((flags + (value8 << 2)), 0u, value7);
    store<U32>(value3, 1232, value5);
done55:;
    if (!(value4 & 32u)) goto done2;
    word0 = owners1235(entity);
    goto done2;
done3:;
repeat59:;
    value7 = load<U32>(mask, 0);
    value6 = load<U32>(mask, 4);
    if (load<U32>(mask, 12)) {
        store<U32>(mask, 12, 0u);
        value3 = 1u;
        flags = load<U32>(mask, 8);
        value5 = flags + 1u;
        store<U32>(mask, 8, value5);
        value4 = flags + 2u;
        if (value4 > value6) goto done60;
        store<U32>(mask, 8, value4);
        value5 = load<S8>((value5 + value7), 0u);
        value3 = value5 & 127u;
        if (S32(value5) >= 0) goto done61;
        if (value4 == value6) goto done61;
        value5 = 0u;
        flags = flags + 3u;
        if (flags <= value6) goto done63;
        flags = value4;
        goto done62;
    }
    value3 = 1u;
    value4 = load<U32>(mask, 8);
    flags = value4 + 1u;
    if (flags > value6) goto done60;
    store<U32>(mask, 8, flags);
    value5 = load<S8>((value4 + value7), 0u);
    value3 = value5 & 127u;
    if (S32(value5) >= 0) goto done61;
    if (flags == value6) goto done61;
    value5 = 0u;
    value4 = value4 + 2u;
    if (value6 < value4) {
        value4 = flags;
        goto done65;
    }
    store<U32>(mask, 8, value4);
    value5 = U32(load<U8>((flags + value7), 0u));
done65:;
    value3 = ((value5 & 127u) << 7) | value3;
    if (S32(S8(value5)) >= 0) goto done61;
    if (value4 == value6) goto done61;
    value5 = 0u;
    flags = value4 + 1u;
    if (value6 < flags) {
        flags = value4;
        goto done67;
    }
    store<U32>(mask, 8, flags);
    value5 = U32(load<U8>((value4 + value7), 0u));
done67:;
    value3 = ((value5 & 127u) << 14) | value3;
    if (S32(S8(value5)) >= 0) goto done61;
    if (flags == value6) goto done61;
    value4 = 0u;
    value5 = flags + 1u;
    if (value6 < value5) {
        value5 = flags;
        goto done69;
    }
    store<U32>(mask, 8, value5);
    value4 = U32(load<U8>((flags + value7), 0u));
done69:;
    value3 = ((value4 & 127u) << 21) | value3;
    if (S32(S8(value4)) >= 0) goto done61;
    if (value5 == value6) goto done61;
    flags = 0u;
    value4 = value5 + 1u;
    if (value6 >= value4) {
        store<U32>(mask, 8, value4);
        word0 = load<U8>((value5 + value7), 0u);
        goto done71;
    }
    word0 = 0u;
done71:;
    value3 = (word0 << 28) | value3;
    goto done61;
done63:;
    store<U32>(mask, 8, flags);
    value5 = U32(load<U8>((value4 + value7), 0u));
done62:;
    value3 = ((value5 & 127u) << 7) | value3;
    if (S32(S8(value5)) >= 0) goto done61;
    if (flags == value6) goto done61;
    value5 = 0u;
    value4 = flags + 1u;
    if (value6 < value4) {
        value4 = flags;
        goto done72;
    }
    store<U32>(mask, 8, value4);
    value5 = U32(load<U8>((flags + value7), 0u));
done72:;
    value3 = ((value5 & 127u) << 14) | value3;
    if (S32(S8(value5)) >= 0) goto done61;
    if (value4 == value6) goto done61;
    flags = 0u;
    value5 = value4 + 1u;
    if (value6 < value5) {
        value5 = value4;
        goto done74;
    }
    store<U32>(mask, 8, value5);
    flags = U32(load<U8>((value4 + value7), 0u));
done74:;
    value3 = ((flags & 127u) << 21) | value3;
    if (S32(S8(flags)) >= 0) goto done61;
    if (value5 == value6) goto done61;
    flags = 0u;
    value4 = value5 + 1u;
    if (value6 >= value4) {
        store<U32>(mask, 8, value4);
        word0 = load<U8>((value5 + value7), 0u);
        goto done76;
    }
    word0 = 0u;
done76:;
    value3 = (word0 << 28) | value3;
done61:;
    value3 = value3 ^ 1u;
    if (!value3) goto done2;
done60:;
    value8 = value3 + value8;
    switch ((value8 - 2u)) {
        case 0: goto done105;
        case 1: goto done104;
        case 2: goto done103;
        case 3: goto done102;
        case 4: goto done101;
        case 5: goto done100;
        case 6: goto done99;
        case 7: goto done98;
        case 8: goto done97;
        case 9: goto done96;
        case 10: goto done95;
        case 11: goto done94;
        case 12: goto done93;
        case 13: goto done92;
        case 14: goto done91;
        case 15: goto done90;
        case 16: goto done89;
        case 17: goto done88;
        case 18: goto done87;
        case 19: goto done86;
        case 20: goto done85;
        case 21: goto done84;
        case 22: goto done83;
        case 23: goto done82;
        case 24: goto done81;
        case 25: goto done80;
        case 26: goto done79;
        case 27: goto done78;
        case 28: goto done77;
        default: goto done106;
    }
done106:;
    word0 = owners1067(entity);
    goto repeat59;
done105:;
    word0 = owners650(entity);
    goto repeat59;
done104:;
    word0 = owners1241(entity);
    goto repeat59;
done103:;
    word0 = owners1240(entity);
    goto repeat59;
done102:;
    word0 = owners840(entity);
    goto repeat59;
done101:;
    word0 = owners1239(entity);
    goto repeat59;
done100:;
    word0 = owners970(entity);
    goto repeat59;
done99:;
    word0 = owners1066(entity);
    goto repeat59;
done98:;
    if ((U32(load<U8>(entity, 58)) & 1u)) goto repeat59;
    value3 = entities::entityview{entity}.registry();
    store<U8>(value3, 0, 1u);
    flags = load<U32>(value3, 1388);
    store<U32>(flags, 8, entity);
    store<U32>(flags, 16, 0u);
    value3 = load<U32>(value3, 1344);
    store<U64>(flags, 20, 0ull);
    store<U32>(flags, 16, value3);
    store<U64>(flags, 28, 0ull);
    store<U64>(flags, 36, 0ull);
    store<U64>(flags, 42, 0ull);
    store<U64>(flags, 56, 0ull);
    store<U64>((flags + 64u), 0u, 0ull);
    store<U8>(entity, 58, (U32(load<U8>(entity, 58)) | 1u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 384);
    store<U16>(flags, 12, value5);
    value11 = flags + 8u;
    flags = load<U32>(value4, 388);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>(value4, 392);
        goto done107;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value7 = load<U32>(value4, 392);
    value3 = allocblock((flags << 2));
    copydest8 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 392, copydest8);
    store<U32>(value4, 388, flags);
done107:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 384, value6);
    goto repeat59;
done97:;
    word0 = owners1544(entity);
    goto repeat59;
done96:;
    word0 = owners1065(entity);
    goto repeat59;
done95:;
    if ((U32(load<U8>(entity, 58)) & 8u)) goto repeat59;
    value3 = entities::entityview{entity}.registry();
    store<U8>(value3, 1, 1u);
    flags = load<U32>(value3, 1388);
    store<U32>(flags, 72, entity);
    store<U32>(flags, 80, 0u);
    value3 = load<U32>(value3, 1344);
    store<U64>(flags, 84, 0ull);
    store<U32>(flags, 80, value3);
    store<U64>(flags, 92, 0ull);
    store<U32>(flags, 100, 0u);
    store<U8>(entity, 58, (U32(load<U8>(entity, 58)) | 8u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 532);
    store<U16>(flags, 76, value5);
    value11 = flags + 72u;
    flags = load<U32>(value4, 536);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>(value4, 540);
        goto done110;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value7 = load<U32>(value4, 540);
    value3 = allocblock((flags << 2));
    copydest9 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 540, copydest9);
    store<U32>(value4, 536, flags);
done110:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 532, value6);
    goto repeat59;
done94:;
    word0 = owners729(entity);
    goto repeat59;
done93:;
    word0 = owners900(entity);
    goto repeat59;
done92:;
    word0 = owners1238(entity);
    goto repeat59;
done91:;
    word0 = owners1542(entity);
    goto repeat59;
done90:;
    word0 = owners1237(entity);
    goto repeat59;
done89:;
    word0 = owners783(entity);
    goto repeat59;
done88:;
    owners2288(entity);
    goto repeat59;
done87:;
    word0 = owners1541(entity);
    goto repeat59;
done86:;
    if ((U32(load<U8>(entity, 59)) & 16u)) goto repeat59;
    value3 = entities::entityview{entity}.registry();
    store<U8>(value3, 3, 1u);
    flags = load<U32>(value3, 1388);
    store<U32>(flags, 480, entity);
    store<U32>(flags, 488, 0u);
    value3 = load<U32>(value3, 1344);
    store<U32>(flags, 496, 0u);
    store<U8>(flags, 492, 0u);
    store<U32>(flags, 488, value3);
    store<U8>(entity, 59, (U32(load<U8>(entity, 59)) | 16u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 960);
    store<U16>(flags, 484, value5);
    value11 = flags + 480u;
    flags = load<U32>(value4, 964);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>(value4, 968);
        goto done113;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value7 = load<U32>(value4, 968);
    value3 = allocblock((flags << 2));
    copydest10 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value4, 968, copydest10);
    store<U32>(value4, 964, flags);
done113:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 960, value6);
    goto repeat59;
done85:;
    word0 = owners682(entity);
    goto repeat59;
done84:;
    word0 = owners899(entity);
    goto repeat59;
done83:;
    word0 = owners1236(entity);
    goto repeat59;
done82:;
    if ((U32(entities::entityview{entity}.parentflags()) & 1u)) goto repeat59;
    value3 = entities::entityview{entity}.registry();
    store<U8>(value3, 4, 1u);
    flags = load<U32>(value3, 1388);
    store<U32>(flags, 504, entity);
    store<U32>(flags, 512, 0u);
    value3 = load<U32>(value3, 1344);
    store<U64>(flags, 516, 0ull);
    store<U32>(flags, 512, value3);
    store<U64>(flags, 524, 0ull);
    store<U64>(flags, 536, 0ull);
    store<U64>(flags, 544, 0ull);
    store<U32>(flags, 552, 0u);
    store<U64>(flags, 560, 0ull);
    store<U64>(flags, 568, 0ull);
    store<U64>(flags, 576, 0ull);
    store<U32>(flags, 584, 0u);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 1u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 1152);
    store<U16>(flags, 508, value5);
    value11 = flags + 504u;
    flags = load<U32>((value4 + 1156u), 0u);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>((value4 + 1160u), 0u);
        goto done116;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value12 = value4 + 1160u;
    value7 = load<U32>(value12, 0);
    value3 = allocblock((flags << 2));
    copydest11 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value12, 0, copydest11);
    store<U32>(value4, 1156, flags);
done116:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 1152, value6);
    goto repeat59;
done81:;
    if ((U32(entities::entityview{entity}.parentflags()) & 2u)) goto repeat59;
    value3 = entities::entityview{entity}.registry();
    store<U8>(value3, 5, 1u);
    flags = load<U32>(value3, 1388);
    store<U32>((flags + 600u), 0u, 0u);
    value11 = flags + 592u;
    store<U32>(value11, 0, entity);
    value3 = load<U32>(value3, 1344);
    store<U64>((flags + 7416u), 0u, 0ull);
    store<U32>(flags, 600, value3);
    store<U64>((flags + 7424u), 0u, 0ull);
    store<U32>((flags + 7432u), 0u, 0u);
    word0 = fillmemory((flags + 604u), 0u, 6810u);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 2u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 1164);
    store<U16>(flags, 596, value5);
    flags = load<U32>((value4 + 1168u), 0u);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>((value4 + 1172u), 0u);
        goto done119;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value12 = value4 + 1172u;
    value7 = load<U32>(value12, 0);
    value3 = allocblock((flags << 2));
    copydest12 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value12, 0, copydest12);
    store<U32>(value4, 1168, flags);
done119:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 1164, value6);
    goto repeat59;
done80:;
    flags = entities::entityview{entity}.parentflags();
    if ((flags & 4u)) goto repeat59;
    store<U32>(entity, 128, 0u);
    store<U32>(entity, 120, entity);
    value4 = entities::entityview{entity}.registry();
    value3 = load<U32>(value4, 1344);
    store<U64>(entity, 160, 0ull);
    store<U32>(entity, 156, value9);
    store<U32>(entity, 152, value9);
    store<U32>(entity, 148, 0u);
    store<U32>(entity, 144, value10);
    store<U32>(entity, 140, value10);
    store<U64>(entity, 132, 0ull);
    store<U32>(entity, 128, value3);
    entities::entityview{entity}.setparentflags((flags | 4u));
    value5 = load<U32>(value4, 1176);
    store<U16>(entity, 124, value5);
    flags = load<U32>((value4 + 1180u), 0u);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>((value4 + 1184u), 0u);
        goto done122;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value11 = value4 + 1184u;
    value7 = load<U32>(value11, 0);
    value3 = allocblock((flags << 2));
    copydest13 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value11, 0, copydest13);
    store<U32>(value4, 1180, flags);
done122:;
    store<U32>((value3 + (value5 << 2)), 0u, value15);
    store<U32>(value4, 1176, value6);
    goto repeat59;
done79:;
    word0 = owners1540(entity);
    goto repeat59;
done78:;
    if ((U32(entities::entityview{entity}.parentflags()) & 16u)) goto repeat59;
    flags = entities::entityview{entity}.registry();
    store<U8>(flags, 6, 1u);
    flags = load<U32>(flags, 1388);
    value11 = owners649((flags + 7440u), entity);
    entities::entityview{entity}.setparentflags((U32(entities::entityview{entity}.parentflags()) | 16u));
    value4 = entities::entityview{entity}.registry();
    value5 = load<U32>(value4, 1232);
    store<U16>((flags + 7444u), 0u, value5);
    flags = load<U32>((value4 + 1236u), 0u);
    word0 = flags;
    value6 = value5 + 1u;
    if (word0 >= value6) {
        value3 = load<U32>((value4 + 1240u), 0u);
        goto done125;
    }
    value3 = flags ? (flags << 1) : 16u;
    do {
        flags = value3;
        value3 = flags << 1;
    } while (flags < value6);
    value12 = value4 + 1240u;
    value7 = load<U32>(value12, 0);
    value3 = allocblock((flags << 2));
    copydest14 = copymemory(value3, value7, (value5 << 2));
    freeblock(value7);
    store<U32>(value12, 0, copydest14);
    store<U32>(value4, 1236, flags);
done125:;
    store<U32>((value3 + (value5 << 2)), 0u, value11);
    store<U32>(value4, 1232, value6);
    goto repeat59;
done77:;
    word0 = owners1235(entity);
    goto repeat59;
done2:;
    clientmem::popframe(frame, 16);
}

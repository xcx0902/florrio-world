#include "functions.hpp"

// 原函式 2421
void processworld2421(U32 arg1, U32 arg2, F64 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, frame = 0, scratch7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, scratch15 = 0, value16 = 0;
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
    U32 copydest15;
    U32 copydest16;
    U32 copydest17;
    U32 copydest18;
    U32 copydest19;
    U32 copydest20;
    U32 copydest21;
    U32 copydest22;
    U32 copydest23;
    U32 copydest24;
    U32 copydest25;
    U32 copydest26;
    U32 copydest27;
    U32 copydest28;
    U32 copydest29;
    U32 copydest30;
    U32 copydest31;
    U32 copydest32;
    U32 copydest33;
    U32 copydest34;
    U32 copydest35;
    U32 copydest36;
    U32 copydest37;
    U32 copydest38;
    U32 copydest39;
    U32 copydest40;
    U32 copydest41;
    U32 copydest42;
    U32 copydest43;
    U32 copydest44;
    U32 copydest45;
    U32 copydest46;
    U32 copydest47;
    U32 copydest48;
    U32 copydest49;
    U32 copydest50;
    U32 copydest51;
    U32 copydest52;
    U32 value17 = 0, scratch18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 allocatedblock;
    U32 value23 = 0, value24 = 0, value25 = 0, word0, word1, word2;
    U32 word3, word5;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F32 value38 = 0, value39 = 0, real1, real0, real2, real3;
    F32 minimum4;
    F32 minimum41;
    F32 minimum44;
    F32 real4, real5;
    F64 value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0, value45 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 time_ms4;
    F64 time_ms5;
    F64 time_ms9;
    F64 decimal0, decimal1, decimal2, decimal3, decimal4;
    F64 maximum;
    F64 maximum2;
    F64 minimum;
    F64 time_ms3;
    F64 minimum2;
    F64 minimum3;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F64 maximum3;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    F64 minimum12;
    F64 minimum13;
    F64 minimum14;
    F64 maximum4;
    F64 minimum15;
    F64 minimum16;
    F64 maximum5;
    F64 maximum6;
    F64 minimum17;
    F64 minimum18;
    F64 minimum19;
    F64 time_ms6;
    F64 minimum20;
    F64 minimum21;
    F64 time_ms7;
    F64 time_ms8;
    F64 minimum22;
    F64 minimum23;
    F64 minimum24;
    F64 maximum7;
    F64 minimum25;
    F64 minimum26;
    F64 minimum27;
    F64 minimum28;
    F64 minimum29;
    F64 minimum30;
    F64 minimum31;
    F64 minimum32;
    F64 minimum33;
    F64 maximum8;
    F64 minimum34;
    F64 minimum35;
    F64 minimum36;
    F64 minimum37;
    F64 minimum38;
    F64 minimum39;
    F64 minimum40;
    F64 time_ms10;
    F64 minimum42;
    F64 minimum43;
    F64 minimum45;
    F64 minimum46;
    F64 minimum47;
    F64 minimum48;
    F64 minimum49;
    F64 minimum50;
    U64 value46 = 0, value47 = 0, value48 = 0, value49 = 0, wide1, wide0;
    frame = clientmem::pushframe(256);
    time_ms = clockms();
    store<U64>(frame, 224, load<U64>(6236056u, 0));
    store<U8>(6236056u, 0, 1u);
    value46 = load<U64>(6236048u, 0);
    store<F64>(6236048u, 0, time_ms);
    store<U64>(frame, 216, value46);
    if (arg2) {
        savecanvas(load<U32>(arg2, 228));
        word0 = copymemory(((frame + 24u) | 4u), arg2, 184u);
    }
    value16 = (load<U32>((arg1 + 1396u), 0u)) + 26840u;
    components2416(value16, F32(arg3), 0u);
    if (!load<U8>(5662554u, 0)) goto done3;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done3;
    if (!load<U8>(6245084u, 0)) goto done3;
    if (!load<U8>(6245082u, 0)) goto done3;
    store<U64>(frame, 240, 0ull);
    store<U64>(frame, 232, 0ull);
    if (load<U8>(6244117u, 0)) {
        value5 = allocblock(64u);
        freeblock(0u);
        store<U32>(frame, 244, value5);
        store<U32>(frame, 240, 64u);
        store<U8>(value5, 0, 0u);
        store<U32>(frame, 236, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value10 = U32(load<U8>(6244116u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        if (word0 >= 2u) {
            value5 = load<U32>(frame, 244);
            goto done8;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (!value8);
        value9 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        store<U8>(value5, 0, U32(load<U8>(value9, 0)));
        freeblock(value9);
        store<U32>(frame, 244, value5);
        store<U32>(frame, 240, value8);
    done8:;
        store<U8>(value5, 1, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        if (word0 >= 3u) {
            value5 = load<U32>(frame, 244);
            goto done12;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < 3u);
        value9 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        store<U16>(value5, 0, U32(load<U16>(value9, 0)));
        freeblock(value9);
        store<U32>(frame, 244, value5);
        store<U32>(frame, 240, value8);
    done12:;
        store<U8>(value5, 2, value10);
        store<U8>(6244117u, 0, 0u);
        value9 = 3u;
        store<U32>(frame, 236, 3u);
        value5 = 1u;
    }
    if (!(load<U8>(6245000u, 0))) goto branch15;
    if (load<U32>(frame, 232)) {
        store<U32>(frame, 232, 0u);
    }
    value12 = (2u - value5) ^ 1u;
    scratch7 = value9 + 1u;
    value5 = load<U32>(frame, 240);
    word1 = value5;
    if (value9 < word1) {
        value8 = load<U32>(frame, 244);
        goto done17;
    }
    value8 = value5 ? (value5 << 1) : 64u;
    do {
        value5 = value8;
        value8 = value5 << 1;
    } while (value5 <= value9);
    value10 = load<U32>(frame, 244);
    value8 = allocblock(value5);
    copydest = copymemory(value8, value10, value9);
    freeblock(value10);
    store<U32>(frame, 244, copydest);
    store<U32>(frame, 240, value5);
done17:;
    store<U8>((value8 + value9), 0u, value12);
    store<U32>(frame, 236, scratch7);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    value10 = 0u;
    value8 = 0u;
    scratch7 = 0u;
    value11 = 0u;
    value9 = 0u;
    do {
        value12 = value11 + 1u;
        value19 = value11 + 6245001u;
        word0 = value19;
        if (load<U8>(word0, 0)) {
            value9 = (value12 - value9) ^ 1u;
            value5 = 0u;
            do {
                value13 = value9 > 127u;
                store<U8>(((frame + 248u) + value5), 0u, ((value9 & 127u) | (value13 << 7)));
                ++value5;
                value9 = value9 >> 7;
            } while (value13);
            value13 = value5 + scratch7;
            word0 = value13;
            if (word0 <= value8) {
                value8 = value10;
                goto done23;
            }
            value8 = value8 ? (value8 << 1) : 64u;
            do {
                value9 = value8;
                value8 = value9 << 1;
            } while (value9 < value13);
            value8 = allocblock(value9);
            copydest2 = copymemory(value8, value10, scratch7);
            freeblock(value10);
            store<U32>(frame, 12, copydest2);
            store<U32>(frame, 8, value9);
        done23:;
            word0 = copymemory((scratch7 + value8), (frame + 248u), value5);
            store<U32>(frame, 4, value13);
            value5 = value11 * 44u;
            actions1562(frame, (value5 + 6244120u));
            value26 = load<F32>((value5 + 6244160u), 0u);
            store<U32>(frame, 0, 0u);
            value8 = load<U32>(frame, 8);
            word0 = value8;
            value5 = load<U32>(frame, 4);
            scratch7 = value5 + 4u;
            word1 = scratch7;
            if (word0 >= word1) {
                value10 = load<U32>(frame, 12);
                goto done26;
            }
            value9 = value8 ? (value8 << 1) : 64u;
            do {
                value8 = value9;
                value9 = value8 << 1;
            } while (scratch7 > value8);
            value9 = load<U32>(frame, 12);
            value10 = allocblock(value8);
            copydest3 = copymemory(value10, value9, value5);
            freeblock(value9);
            store<U32>(frame, 12, copydest3);
            store<U32>(frame, 8, value8);
        done26:;
            store<F32>((value5 + value10), 0u, value26);
            store<U32>(frame, 4, scratch7);
            store<U8>(value19, 0, 0u);
            value9 = value12;
        }
        value11 = value12;
        word0 = value11;
    } while (word0 != 20u);
    value12 = scratch7 + 1u;
    word0 = value12;
    if (word0 <= value8) {
        value5 = value10;
        goto done29;
    }
    value5 = value8 ? (value8 << 1) : 64u;
    do {
        value8 = value5;
        value5 = value8 << 1;
    } while (value8 < value12);
    value5 = allocblock(value8);
    value9 = copymemory(value5, value10, scratch7);
    freeblock(value10);
    store<U32>(frame, 12, value9);
    store<U32>(frame, 8, value8);
done29:;
    store<U8>((value5 + scratch7), 0u, 1u);
    value5 = 0u;
    store<U8>(6245000u, 0, 0u);
    store<U32>(frame, 4, value12);
    value9 = value12;
    do {
        value8 = value9 > 127u;
        store<U8>(((frame + 248u) + value5), 0u, ((value9 & 127u) | (value8 << 7)));
        ++value5;
        value9 = value9 >> 7;
    } while (value8);
    if (load<U32>(frame, 232)) {
        store<U32>(frame, 232, 0u);
    }
    value8 = load<U32>(frame, 240);
    word0 = value8;
    scratch7 = load<U32>(frame, 236);
    value10 = scratch7 + value5;
    word1 = value10;
    if (word0 >= word1) {
        value8 = load<U32>(frame, 244);
        goto done34;
    }
    value8 = value8 ? (value8 << 1) : 64u;
    do {
        value9 = value8;
        value8 = value9 << 1;
    } while (value9 < value10);
    value11 = load<U32>(frame, 244);
    value8 = allocblock(value9);
    copydest4 = copymemory(value8, value11, scratch7);
    freeblock(value11);
    store<U32>(frame, 244, copydest4);
    store<U32>(frame, 240, value9);
done34:;
    word0 = copymemory((scratch7 + value8), (frame + 248u), value5);
    if (load<U32>(frame, 232)) {
        store<U32>(frame, 232, 0u);
    }
    scratch7 = load<U32>(frame, 12);
    value5 = load<U32>(frame, 240);
    word0 = value5;
    value9 = value10 + value12;
    word1 = value9;
    if (word0 >= word1) {
        value8 = load<U32>(frame, 244);
        goto done38;
    }
    value8 = value5 ? (value5 << 1) : 64u;
    do {
        value5 = value8;
        value8 = value5 << 1;
    } while (value5 < value9);
    value11 = load<U32>(frame, 244);
    value8 = allocblock(value5);
    copydest5 = copymemory(value8, value11, value10);
    freeblock(value11);
    store<U32>(frame, 244, copydest5);
    store<U32>(frame, 240, value5);
done38:;
    word0 = copymemory((value8 + value10), scratch7, value12);
    store<U32>(frame, 236, value9);
    freeblock(scratch7);
    value5 = 2u;
branch15:;
    if (load<U8>(6245025u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = value5 ^ 2u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value8 = load<U32>(frame, 244);
            goto done43;
        }
        value8 = value5 ? (value5 << 1) : 64u;
        do {
            value5 = value8;
            value8 = value5 << 1;
        } while (value5 < value10);
        value12 = load<U32>(frame, 244);
        value8 = allocblock(value5);
        copydest6 = copymemory(value8, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest6);
        store<U32>(frame, 240, value5);
    done43:;
        store<U8>((value8 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245024u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value8 = load<U32>(frame, 244);
            goto done47;
        }
        value8 = value5 ? (value5 << 1) : 64u;
        do {
            value5 = value8;
            value8 = value5 << 1;
        } while (value5 < value12);
        scratch7 = load<U32>(frame, 244);
        value8 = allocblock(value5);
        copydest7 = copymemory(value8, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest7);
        store<U32>(frame, 240, value5);
    done47:;
        store<U8>((value8 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value8 = load<U32>(frame, 244);
            goto done51;
        }
        value8 = value5 ? (value5 << 1) : 64u;
        do {
            value5 = value8;
            value8 = value5 << 1;
        } while (value5 < value9);
        value10 = load<U32>(frame, 244);
        value8 = allocblock(value5);
        scratch7 = copymemory(value8, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value5);
    done51:;
        store<U8>((value8 + value12), 0u, value11);
        store<U8>(6245025u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 3u;
    }
    if (load<U8>(6245036u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (4u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value8 = load<U32>(frame, 244);
            goto done56;
        }
        value8 = value5 ? (value5 << 1) : 64u;
        do {
            value5 = value8;
            value8 = value5 << 1;
        } while (value5 < value10);
        value12 = load<U32>(frame, 244);
        value8 = allocblock(value5);
        copydest8 = copymemory(value8, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest8);
        store<U32>(frame, 240, value5);
    done56:;
        store<U8>((value8 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        owners2415((frame + 232u));
        store<U8>(6245036u, 0, 0u);
        value5 = 4u;
    }
    if (load<U8>(6245041u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (5u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done61;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest9 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest9);
        store<U32>(frame, 240, value8);
    done61:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245040u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done65;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest10 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest10);
        store<U32>(frame, 240, value8);
    done65:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done69;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done69:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245041u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 5u;
    }
    if (load<U8>(6245043u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (6u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done74;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest11 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest11);
        store<U32>(frame, 240, value8);
    done74:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245042u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done78;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest12 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest12);
        store<U32>(frame, 240, value8);
    done78:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done82;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done82:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245043u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 6u;
    }
    if (load<U8>(6245045u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = value5 ^ 6u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done87;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest13 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest13);
        store<U32>(frame, 240, value8);
    done87:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245044u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done91;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest14 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest14);
        store<U32>(frame, 240, value8);
    done91:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done95;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done95:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245045u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 7u;
    }
    if (load<U8>(6245047u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (8u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done100;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest15 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest15);
        store<U32>(frame, 240, value8);
    done100:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245046u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done104;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest16 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest16);
        store<U32>(frame, 240, value8);
    done104:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done108;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done108:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245047u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 8u;
    }
    if (load<U8>(6245049u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (9u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done113;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest17 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest17);
        store<U32>(frame, 240, value8);
    done113:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245048u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done117;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest18 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest18);
        store<U32>(frame, 240, value8);
    done117:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done121;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done121:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245049u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 9u;
    }
    if (load<U8>(6245051u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (10u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done126;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest19 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest19);
        store<U32>(frame, 240, value8);
    done126:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245050u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done130;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest20 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest20);
        store<U32>(frame, 240, value8);
    done130:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done134;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done134:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245051u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 10u;
    }
    if (load<U8>(6245053u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (11u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done139;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest21 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest21);
        store<U32>(frame, 240, value8);
    done139:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245052u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done143;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest22 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest22);
        store<U32>(frame, 240, value8);
    done143:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done147;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done147:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245053u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 11u;
    }
    if (load<U8>(6245055u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (12u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done152;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest23 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest23);
        store<U32>(frame, 240, value8);
    done152:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245054u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done156;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest24 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest24);
        store<U32>(frame, 240, value8);
    done156:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done160;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done160:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245055u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 12u;
    }
    if (load<U8>(6245057u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (13u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done165;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest25 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest25);
        store<U32>(frame, 240, value8);
    done165:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245056u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done169;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest26 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest26);
        store<U32>(frame, 240, value8);
    done169:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done173;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done173:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245057u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 13u;
    }
    if (load<U8>(6245059u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (14u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done178;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest27 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest27);
        store<U32>(frame, 240, value8);
    done178:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245058u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done182;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest28 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest28);
        store<U32>(frame, 240, value8);
    done182:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done186;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done186:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245059u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 14u;
    }
    if (load<U8>(6245061u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = value5 ^ 14u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done191;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest29 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest29);
        store<U32>(frame, 240, value8);
    done191:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245060u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done195;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest30 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest30);
        store<U32>(frame, 240, value8);
    done195:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done199;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done199:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245061u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 15u;
    }
    if (load<U8>(6245063u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (16u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done204;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest31 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest31);
        store<U32>(frame, 240, value8);
    done204:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245062u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done208;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest32 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest32);
        store<U32>(frame, 240, value8);
    done208:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done212;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done212:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245063u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 16u;
    }
    if (load<U8>(6245065u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (17u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done217;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest33 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest33);
        store<U32>(frame, 240, value8);
    done217:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245064u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done221;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest34 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest34);
        store<U32>(frame, 240, value8);
    done221:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done225;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done225:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245065u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 17u;
    }
    if (load<U8>(6245067u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (18u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done230;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest35 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest35);
        store<U32>(frame, 240, value8);
    done230:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245066u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done234;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest36 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest36);
        store<U32>(frame, 240, value8);
    done234:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done238;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done238:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245067u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 18u;
    }
    if (load<U8>(6245069u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (19u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done243;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest37 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest37);
        store<U32>(frame, 240, value8);
    done243:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245068u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done247;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest38 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest38);
        store<U32>(frame, 240, value8);
    done247:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done251;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done251:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245069u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 19u;
    }
    if (load<U8>(6245071u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (20u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done256;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest39 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest39);
        store<U32>(frame, 240, value8);
    done256:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245070u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done260;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest40 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest40);
        store<U32>(frame, 240, value8);
    done260:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done264;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done264:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245071u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 20u;
    }
    if (load<U8>(6245073u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (21u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done269;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest41 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest41);
        store<U32>(frame, 240, value8);
    done269:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245072u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done273;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest42 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest42);
        store<U32>(frame, 240, value8);
    done273:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done277;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done277:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245073u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 21u;
    }
    if (load<U8>(6245075u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (22u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done282;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest43 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest43);
        store<U32>(frame, 240, value8);
    done282:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245074u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done286;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest44 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest44);
        store<U32>(frame, 240, value8);
    done286:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done290;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done290:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245075u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 22u;
    }
    if (load<U8>(6245077u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (23u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done295;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest45 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest45);
        store<U32>(frame, 240, value8);
    done295:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245076u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done299;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest46 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest46);
        store<U32>(frame, 240, value8);
    done299:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done303;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done303:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245077u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 23u;
    }
    if (load<U8>(6245079u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (24u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done308;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest47 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest47);
        store<U32>(frame, 240, value8);
    done308:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245078u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done312;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest48 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest48);
        store<U32>(frame, 240, value8);
    done312:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done316;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done316:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245079u, 0, 0u);
        store<U32>(frame, 236, value9);
        value5 = 24u;
    }
    if (load<U8>(6245081u, 0)) {
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        scratch7 = (25u - value5) ^ 1u;
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = load<U32>(frame, 236);
        value10 = value9 + 1u;
        word1 = value10;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done321;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value10);
        value12 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest49 = copymemory(value5, value12, value9);
        freeblock(value12);
        store<U32>(frame, 244, copydest49);
        store<U32>(frame, 240, value8);
    done321:;
        store<U8>((value5 + value9), 0u, scratch7);
        store<U32>(frame, 236, value10);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value11 = U32(load<U8>(6245080u, 0));
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value12 = value9 + 2u;
        word1 = value12;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done325;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value12);
        scratch7 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        copydest50 = copymemory(value5, scratch7, value10);
        freeblock(scratch7);
        store<U32>(frame, 244, copydest50);
        store<U32>(frame, 240, value8);
    done325:;
        store<U8>((value5 + value10), 0u, 1u);
        if (load<U32>(frame, 232)) {
            store<U32>(frame, 232, 0u);
        }
        value5 = load<U32>(frame, 240);
        word0 = value5;
        value9 = value9 + 3u;
        word1 = value9;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 244);
            goto done329;
        }
        value5 = value5 ? (value5 << 1) : 64u;
        do {
            value8 = value5;
            value5 = value8 << 1;
        } while (value8 < value9);
        value10 = load<U32>(frame, 244);
        value5 = allocblock(value8);
        scratch7 = copymemory(value5, value10, value12);
        freeblock(value10);
        store<U32>(frame, 244, scratch7);
        store<U32>(frame, 240, value8);
    done329:;
        store<U8>((value5 + value12), 0u, value11);
        store<U8>(6245081u, 0, 0u);
        store<U32>(frame, 236, value9);
    }
    if (load<U32>(frame, 232)) {
        store<U32>(frame, 232, 0u);
    }
    value5 = load<U32>(frame, 240);
    word0 = value5;
    value9 = load<U32>(frame, 236);
    value10 = value9 + 1u;
    word1 = value10;
    if (word0 >= word1) {
        value5 = load<U32>(frame, 244);
        goto done333;
    }
    value5 = value5 ? (value5 << 1) : 64u;
    do {
        value8 = value5;
        value5 = value8 << 1;
    } while (value8 < value10);
    value12 = load<U32>(frame, 244);
    value5 = allocblock(value8);
    scratch7 = copymemory(value5, value12, value9);
    freeblock(value12);
    store<U32>(frame, 244, scratch7);
    store<U32>(frame, 240, value8);
done333:;
    store<U8>((value5 + value9), 0u, 1u);
    value5 = 0u;
    store<U8>(6245082u, 0, 0u);
    value16 = load<U32>((value16 - 26840u), 0u);
    if (load<U32>(frame, 232)) {
        store<U32>(frame, 232, 0u);
    }
    value11 = load<U32>(frame, 244);
    value8 = (frame + 232u) | 4u;
    store<U32>(value8, 8, 0u);
    store<U64>(value8, 0, 0ull);
    value13 = newblock(28u);
    store<U32>(value13, 12, 0u);
    store<U32>(value13, 0, 4429636u);
    store<U64>(value13, 4, 0ull);
    value12 = allocblock(64u);
    store<U32>(value13, 24, value12);
    store<U32>(value13, 20, 64u);
    store<U8>(value12, 0, 43u);
    store<U32>(value13, 16, 1u);
    value9 = value10;
    do {
        value8 = value5;
        scratch7 = value9 > 127u;
        store<U8>((frame + value8), 0u, ((value9 & 127u) | (scratch7 << 7)));
        ++value5;
        value9 = value9 >> 7;
    } while (scratch7);
    scratch7 = value8 + 2u;
    if (value8 < 63u) {
        value8 = value12;
        goto done338;
    }
    value8 = 128u;
    do {
        value9 = value8;
        value8 = value9 << 1;
    } while (scratch7 > value9);
    value8 = allocblock(value9);
    store<U8>(value8, 0, U32(load<U8>(value12, 0)));
    freeblock(value12);
    store<U32>(value13, 24, value8);
    store<U32>(value13, 20, value9);
done338:;
    word0 = copymemory((value8 + 1u), frame, value5);
    store<U32>(value13, 16, scratch7);
    if (value10) {
        value19 = value10 + value11;
        value8 = value11;
        do {
            scratch15 = U32(load<U8>(value8, 0));
            if (load<U32>(value13, 12)) {
                store<U32>(value13, 12, 0u);
            }
            value5 = load<U32>(value13, 20);
            word0 = value5;
            value9 = scratch7 + 1u;
            word1 = value9;
            if (word0 >= word1) {
                value5 = load<U32>(value13, 24);
                goto done344;
            }
            value5 = value5 ? (value5 << 1) : 64u;
            do {
                value10 = value5;
                value5 = value10 << 1;
            } while (value9 > value10);
            value12 = load<U32>(value13, 24);
            value5 = allocblock(value10);
            value14 = copymemory(value5, value12, scratch7);
            freeblock(value12);
            store<U32>(value13, 24, value14);
            store<U32>(value13, 20, value10);
        done344:;
            store<U8>((value5 + scratch7), 0u, scratch15);
            store<U32>(value13, 16, value9);
            scratch7 = value9;
            ++value8;
            word0 = value8;
        } while (word0 != value19);
    }
    scratch15 = load<U32>(value16, 1420);
    store<U32>(value16, 1420, (scratch15 + 1u));
    value5 = load<U32>((value16 + 1412u), 0u);
    word0 = value5;
    value14 = load<U32>(value16, 1408);
    value10 = value14 + 1u;
    word1 = value10;
    if (word0 < word1) {
        value9 = value5 ? (value5 << 1) : 4u;
        do {
            value5 = value9;
            value9 = value5 << 1;
        } while (value5 < value10);
        value12 = load<U32>((value16 + 1416u), 0u);
        allocatedblock = allocblock((value5 << 4));
        scratch18 = load<U32>(value16, 1408);
        if (scratch18) {
            scratch7 = 0u;
            do {
                value8 = scratch7 << 4;
                value9 = allocatedblock + value8;
                value8 = value8 + value12;
                store<U32>(value9, 0, load<U32>(value8, 0));
                store<U32>(value9, 4, load<U32>(value8, 4));
                store<U32>(value9, 8, load<U32>(value8, 8));
                store<U64>(value8, 4, 0ull);
                store<U8>(value9, 12, U32(load<U8>(value8, 12)));
                ++scratch7;
                word0 = scratch7;
            } while (word0 != scratch18);
        }
        freeblock(value12);
        store<U32>(value16, 1416, allocatedblock);
        store<U32>(value16, 1412, value5);
    }
    value5 = (load<U32>((value16 + 1416u), 0u)) + (value14 << 4);
    store<U32>(value5, 4, (value13 + 12u));
    store<U32>(value5, 0, scratch15);
    store<U8>(value5, 12, 1u);
    store<U32>(value5, 8, value13);
    store<U32>(value16, 1408, value10);
    freeblock(value11);
    freeblock(load<U32>(frame, 244));
done3:;
    value12 = load<U32>(arg1, 1396);
    arg1 = load<U32>(value12, 0);
    value5 = load<U32>(arg1, 328);
    word0 = value5;
    if (!word0) goto done351;
    arg1 = load<U32>(arg1, 336);
    value8 = 0u;
    value9 = 0u;
    if ((value5 - 1u) >= 3u) {
        scratch7 = value5 & 4294967292u;
        do {
            value10 = value9 << 2;
            store<U8>((load<U32>((arg1 + value10), 0u)), 352u, 0u);
            store<U8>((load<U32>((arg1 + (value10 | 4u)), 0u)), 352u, 0u);
            store<U8>((load<U32>((arg1 + (value10 | 8u)), 0u)), 352u, 0u);
            store<U8>((load<U32>((arg1 + (value10 | 12u)), 0u)), 352u, 0u);
            value9 = value9 + 4u;
            word0 = value9;
        } while (word0 != scratch7);
    }
    value5 = value5 & 3u;
    word0 = value5;
    if (!word0) goto done351;
    do {
        store<U8>((load<U32>((arg1 + (value9 << 2)), 0u)), 352u, 0u);
        ++value9;
        ++value8;
        word0 = value8;
    } while (word0 != value5);
done351:;
    store<U32>(frame, 16, arg5);
    store<U32>(frame, 12, arg4);
    store<U32>(frame, 8, arg2);
    store<F64>(frame, 0, arg3);
    value8 = 0u;
    value40 = 0.0;
    value16 = 0u;
    scratch7 = clientmem::pushframe(1728);
    value11 = load<U32>(frame, 8);
    savecanvas(load<U32>(value11, 228));
    value25 = copymemory(((scratch7 + 632u) | 4u), value11, 184u);
    value13 = value12 + 24936u;
    store<U32>(value13, 20, load<U32>(frame, 12));
    store<U32>(value13, 24, load<U32>(frame, 16));
    if (load<U32>(value13, 124)) {
        arg1 = load<U32>(value13, 120);
        if (arg1) {
            do {
                arg4 = load<U32>(arg1, 0);
                freeblock(arg1);
                arg1 = arg4;
            } while (arg1);
        }
        arg1 = 0u;
        store<U32>(value13, 120, 0u);
        arg4 = load<U32>(value13, 116);
        word0 = arg4;
        if (!word0) goto done358;
        if ((arg4 - 1u) >= 3u) {
            value5 = arg4 & 4294967292u;
            do {
                arg5 = arg1 << 2;
                store<U32>((arg5 + load<U32>(value13, 112)), 0u, 0u);
                store<U32>((load<U32>(value13, 112) + (arg5 | 4u)), 0u, 0u);
                store<U32>((load<U32>(value13, 112) + (arg5 | 8u)), 0u, 0u);
                store<U32>((load<U32>(value13, 112) + (arg5 | 12u)), 0u, 0u);
                arg1 = arg1 + 4u;
                word0 = arg1;
            } while (word0 != value5);
        }
        arg5 = arg4 & 3u;
        word0 = arg5;
        if (!word0) goto done358;
        arg4 = 0u;
        do {
            store<U32>((load<U32>(value13, 112) + (arg1 << 2)), 0u, 0u);
            ++arg1;
            ++arg4;
            word0 = arg4;
        } while (word0 != arg5);
    done358:;
        store<U32>(value13, 124, 0u);
    }
    value19 = value13 - 24936u;
    value20 = load<U32>(value19, 0);
    value10 = load<U32>(value20, 1176);
    if (!value10) goto branch374;
    scratch18 = value13 + 120u;
repeat375:;
    word0 = load<U32>(value20, 1184) + (value16 << 2);
    word0 = load<U32>(word0, 0);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!(U32(load<U8>(word0, 60)) & 4u)) goto done376;
    arg4 = load<U32>(arg1, 136);
    word0 = arg4;
    if (!word0) goto done376;
    value14 = newblock(16u);
    store<U32>(value14, 0, 0u);
    store<U64>(value14, 8, (U64(arg4) | (U64(arg1) << (32ull & 63))));
    arg1 = arg4 * 1540483477u;
    arg1 = (((arg1 >> 24) ^ arg1) * 1540483477u) ^ 1866966612u;
    arg1 = ((arg1 >> 13) ^ arg1) * 1540483477u;
    arg5 = (arg1 >> 15) ^ arg1;
    store<U32>(value14, 4, arg5);
    arg1 = load<U32>(value13, 116);
    word1 = arg1;
    value26 = F32((value8 + 1u));
    real2 = value26;
    value27 = load<F32>(value13, 128);
    real3 = value27;
    if (U32(real2 > (real3 * F32(arg1))) ? 0u : word1) goto done377;
    value5 = 2u;
    arg4 = U32(U32((arg1 & (arg1 - 1u)) != 0u) | U32(arg1 < 3u)) | (arg1 << 1);
    word0 = arg4;
    value26 = __builtin_ceilf((value26 / value27));
    real1 = value26;
    if (U32(real1 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done379;
    }
    word1 = 0u;
done379:;
    value8 = word1;
    arg4 = U32(arg4 > value8) ? word0 : word1;
    word0 = arg4;
    if (word0 == 1u) goto done378;
    if (!(arg4 & (arg4 - 1u))) {
        value5 = arg4;
        goto done378;
    }
    value5 = recordreaders843(arg4);
    arg1 = load<U32>(value13, 116);
done378:;
    if (arg1 >= value5) {
        if (arg1 <= value5) goto done377;
        value8 = U32(arg1 < 3u);
        real0 = F32(load<U32>(value13, 124));
        real0 = real0 / load<F32>(value13, 128);
        value26 = __builtin_ceilf(real0);
        real0 = value26;
        if (U32(real0 < 4294967296.0f) & U32(value26 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value26);
            goto done384;
        }
        word0 = 0u;
    done384:;
        arg4 = word0;
        word0 = arg1;
        word1 = value5;
        if (value8) goto done387;
        if (U32(__builtin_popcountg(arg1)) > 1u) goto done387;
        word3 = 1u << ((32u - U32(__builtin_clzg((arg4 - 1u), 32))) & 31);
        word2 = U32(arg4 < 2u) ? arg4 : word3;
        goto done386;
    done387:;
        word2 = recordreaders843(arg4);
    done386:;
        arg4 = word2;
        value5 = U32(arg4 < value5) ? word1 : word2;
        word1 = value5;
        if (word0 <= word1) {
            arg1 = load<U32>(value13, 116);
            goto done377;
        }
        if (!value5) goto done382;
    }
    if (value5 >= 1073741824u) goto done373;
    arg4 = newblock((value5 << 2));
    arg1 = load<U32>(value13, 112);
    store<U32>(value13, 112, arg4);
    if (arg1) {
        freeblock(arg1);
    }
    store<U32>(value13, 116, value5);
    value10 = 0u;
    arg1 = 0u;
    value12 = value5 - 1u;
    word0 = value12;
    if (word0 >= 3u) {
        value8 = value5 & 4294967292u;
        do {
            arg4 = arg1 << 2;
            store<U32>((arg4 + load<U32>(value13, 112)), 0u, 0u);
            store<U32>((load<U32>(value13, 112) + (arg4 | 4u)), 0u, 0u);
            store<U32>((load<U32>(value13, 112) + (arg4 | 8u)), 0u, 0u);
            store<U32>((load<U32>(value13, 112) + (arg4 | 12u)), 0u, 0u);
            arg1 = arg1 + 4u;
            word0 = arg1;
        } while (word0 != value8);
    }
    arg4 = value5 & 3u;
    if (arg4) {
        do {
            store<U32>((load<U32>(value13, 112) + (arg1 << 2)), 0u, 0u);
            ++arg1;
            ++value10;
            word0 = value10;
        } while (word0 != arg4);
    }
    value8 = load<U32>(value13, 120);
    word0 = value8;
    if (!word0) {
        arg1 = value5;
        goto done377;
    }
    value9 = load<U32>(value8, 4);
    if (value5 & value12) {
        if (value5 <= value9) {
            value9 = urem(value9, value5);
        }
        store<U32>((load<U32>(value13, 112) + (value9 << 2)), 0u, scratch18);
        arg4 = load<U32>(value8, 0);
        if (arg4) goto done395;
        arg1 = value5;
        goto done377;
    }
    value9 = value9 & value12;
    store<U32>((load<U32>(value13, 112) + (value9 << 2)), 0u, scratch18);
    arg4 = load<U32>(value8, 0);
    word0 = arg4;
    if (!word0) {
        arg1 = value5;
        goto done377;
    }
    do {
        value10 = load<U32>(arg4, 4) & value12;
        word1 = value10;
        if (value9 == word1) {
            value8 = arg4;
            goto done400;
        }
        arg1 = arg4;
        scratch15 = value10 << 2;
        value17 = scratch15 + load<U32>(value13, 112);
        word0 = value17;
        if (load<U32>(word0, 0)) {
            do {
                value10 = arg1;
                arg1 = load<U32>(value10, 0);
                word0 = arg1;
                if (!word0) {
                    arg1 = 0u;
                    goto done404;
                }
                word0 = load<U32>(arg4, 8);
            } while (word0 == load<U32>(arg1, 8));
        done404:;
            store<U32>(value8, 0, arg1);
            word1 = load<U32>(value13, 112) + scratch15;
            word1 = load<U32>(word1, 0);
            store<U32>(value10, 0, load<U32>(word1, 0));
            word0 = load<U32>(value13, 112) + scratch15;
            store<U32>(load<U32>(word0, 0), 0u, arg4);
            goto done400;
        }
        store<U32>(value17, 0, value8);
        value8 = arg4;
        value9 = value10;
    done400:;
        arg4 = load<U32>(value8, 0);
    } while (arg4);
    arg1 = value5;
    goto done377;
done395:;
    do {
        value10 = load<U32>(arg4, 4);
        word1 = value10;
        if (value5 <= word1) {
            value10 = urem(value10, value5);
        }
        if (value9 == value10) {
            value8 = arg4;
            goto done408;
        }
        arg1 = arg4;
        value12 = value10 << 2;
        scratch15 = value12 + load<U32>(value13, 112);
        word0 = scratch15;
        if (!load<U32>(word0, 0)) {
            store<U32>(scratch15, 0, value8);
            value8 = arg4;
            value9 = value10;
            goto done408;
        }
        do {
            value10 = arg1;
            arg1 = load<U32>(value10, 0);
            word0 = arg1;
            if (!word0) {
                arg1 = 0u;
                goto done412;
            }
            word0 = load<U32>(arg4, 8);
        } while (word0 == load<U32>(arg1, 8));
    done412:;
        store<U32>(value8, 0, arg1);
        word1 = load<U32>(value13, 112) + value12;
        word1 = load<U32>(word1, 0);
        store<U32>(value10, 0, load<U32>(word1, 0));
        word0 = load<U32>(value13, 112) + value12;
        store<U32>(load<U32>(word0, 0), 0u, arg4);
    done408:;
        arg4 = load<U32>(value8, 0);
    } while (arg4);
    arg1 = value5;
    goto done377;
done382:;
    arg1 = load<U32>(value13, 112);
    store<U32>(value13, 112, 0u);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = 0u;
    store<U32>(value13, 116, 0u);
done377:;
    value17 = __builtin_popcountg(arg1);
    word0 = value17;
    if (word0 >= 2u) {
        value12 = arg5;
        word0 = value12;
        if (word0 >= arg1) {
            value12 = urem(arg5, arg1);
        }
        scratch15 = load<U32>(value13, 112);
        arg4 = load<U32>((scratch15 + (value12 << 2)), 0u);
        if (arg4) goto done419;
        arg4 = load<U32>(value14, 4);
        value9 = 0u;
        goto done416;
    }
    scratch15 = load<U32>(value13, 112);
    value5 = arg1 - 1u;
    value12 = value5 & arg5;
    arg4 = load<U32>((scratch15 + (value12 << 2)), 0u);
    word0 = arg4;
    if (!word0) {
        arg4 = load<U32>(value14, 4);
        value9 = 0u;
        goto done417;
    }
    value22 = load<U32>(value14, 8);
    value8 = 0u;
    do {
        value9 = arg4;
        arg4 = load<U32>(value9, 0);
        word0 = arg4;
        if (!word0) goto done418;
        value23 = load<U32>(arg4, 4);
        word0 = value23;
        if ((word0 & value5) != value12) goto done418;
        value10 = 0u;
        if (arg5 == value23) {
            value10 = U32(load<U32>(arg4, 8) == value22);
        }
        value23 = value8 & (value10 ^ 1u);
        value8 = value8 | value10;
    } while (!value23);
    goto done418;
done419:;
    value22 = load<U32>(value14, 8);
    value5 = 0u;
    do {
        value9 = arg4;
        arg4 = load<U32>(value9, 0);
        word0 = arg4;
        if (!word0) goto done418;
        value10 = load<U32>(arg4, 4);
        value8 = value10;
        word0 = value8;
        if (arg1 <= value10) {
            word0 = urem(value10, arg1);
            goto done426;
        }
        word0 = value8;
    done426:;
        if (word0 != value12) goto done418;
        value8 = 0u;
        if (arg5 == value10) {
            value8 = U32(load<U32>(arg4, 8) == value22);
        }
        value10 = value5 & (value8 ^ 1u);
        value5 = value5 | value8;
    } while (value10 != 1u);
done418:;
    arg4 = load<U32>(value14, 4);
    if (value17 > 1u) goto done416;
done417:;
    arg4 = (arg1 - 1u) & arg4;
    goto done415;
done416:;
    if (arg1 > arg4) goto done415;
    arg4 = urem(arg4, arg1);
done415:;
    if (!value9) {
        store<U32>(value14, 0, load<U32>(value13, 120));
        store<U32>(value13, 120, value14);
        store<U32>((scratch15 + (arg4 << 2)), 0u, scratch18);
        arg4 = load<U32>(value14, 0);
        word0 = arg4;
        if (!word0) goto done428;
        value10 = load<U32>(arg4, 4);
        if (value17 <= 1u) {
            value10 = value10 & (arg1 - 1u);
            goto done429;
        }
        if (arg1 > value10) goto done429;
        value10 = urem(value10, arg1);
        goto done429;
    }
    store<U32>(value14, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, value14);
    arg5 = load<U32>(value14, 0);
    word0 = arg5;
    if (!word0) goto done428;
    value10 = load<U32>(arg5, 4);
    if (value17 <= 1u) {
        value10 = value10 & (arg1 - 1u);
        goto done432;
    }
    if (arg1 > value10) goto done432;
    value10 = urem(value10, arg1);
done432:;
    if (arg4 == value10) goto done428;
done429:;
    store<U32>((load<U32>(value13, 112) + (value10 << 2)), 0u, value14);
done428:;
    value8 = load<U32>(value13, 124) + 1u;
    store<U32>(value13, 124, value8);
    value10 = load<U32>(value20, 1176);
done376:;
    ++value16;
    word0 = value16;
    if (word0 < value10) goto repeat375;
branch374:;
    if (load<U32>(value13, 144)) {
        arg1 = load<U32>(value13, 140);
        if (arg1) {
            do {
                arg4 = load<U32>(arg1, 0);
                freeblock(arg1);
                arg1 = arg4;
            } while (arg1);
        }
        arg1 = 0u;
        store<U32>(value13, 140, 0u);
        arg4 = load<U32>(value13, 136);
        word0 = arg4;
        if (!word0) goto done437;
        if ((arg4 - 1u) >= 3u) {
            value5 = arg4 & 4294967292u;
            do {
                arg5 = arg1 << 2;
                store<U32>((arg5 + load<U32>(value13, 132)), 0u, 0u);
                store<U32>((load<U32>(value13, 132) + (arg5 | 4u)), 0u, 0u);
                store<U32>((load<U32>(value13, 132) + (arg5 | 8u)), 0u, 0u);
                store<U32>((load<U32>(value13, 132) + (arg5 | 12u)), 0u, 0u);
                arg1 = arg1 + 4u;
                word0 = arg1;
            } while (word0 != value5);
        }
        arg5 = arg4 & 3u;
        word0 = arg5;
        if (!word0) goto done437;
        arg4 = 0u;
        do {
            store<U32>((load<U32>(value13, 132) + (arg1 << 2)), 0u, 0u);
            ++arg1;
            ++arg4;
            word0 = arg4;
        } while (word0 != arg5);
    done437:;
        store<U32>(value13, 144, 0u);
    }
    scratch18 = load<U32>(value19, 0);
    arg4 = load<U32>(scratch18, 1220);
    if (!arg4) goto branch441;
    value17 = value13 + 140u;
    value8 = 0u;
    value16 = 0u;
repeat442:;
    word0 = load<U32>(scratch18, 1228) + (value16 << 2);
    arg5 = load<U32>(word0, 0);
    arg1 = load<U32>(arg5, 12);
    if (!arg1) goto branch443;
    value14 = newblock(16u);
    store<U32>(value14, 8, arg1);
    store<U32>(value14, 0, 0u);
    store<U32>(value14, 12, arg5);
    arg1 = arg1 * 1540483477u;
    arg1 = (((arg1 >> 24) ^ arg1) * 1540483477u) ^ 1866966612u;
    arg1 = ((arg1 >> 13) ^ arg1) * 1540483477u;
    arg5 = (arg1 >> 15) ^ arg1;
    store<U32>(value14, 4, arg5);
    arg1 = load<U32>(value13, 136);
    word1 = arg1;
    value26 = F32((value8 + 1u));
    real2 = value26;
    value27 = load<F32>(value13, 148);
    real3 = value27;
    if (U32(real2 > (real3 * F32(arg1))) ? 0u : word1) goto done444;
    value5 = 2u;
    arg4 = U32(U32((arg1 & (arg1 - 1u)) != 0u) | U32(arg1 < 3u)) | (arg1 << 1);
    word0 = arg4;
    value26 = __builtin_ceilf((value26 / value27));
    real1 = value26;
    if (U32(real1 < 4294967296.0f) & U32(value26 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value26);
        goto done446;
    }
    word1 = 0u;
done446:;
    value8 = word1;
    arg4 = U32(arg4 > value8) ? word0 : word1;
    word0 = arg4;
    if (word0 == 1u) goto done445;
    if (!(arg4 & (arg4 - 1u))) {
        value5 = arg4;
        goto done445;
    }
    value5 = recordreaders843(arg4);
    arg1 = load<U32>(value13, 136);
done445:;
    if (arg1 >= value5) {
        if (arg1 <= value5) goto done444;
        value8 = U32(arg1 < 3u);
        real0 = F32(load<U32>(value13, 144));
        real0 = real0 / load<F32>(value13, 148);
        value26 = __builtin_ceilf(real0);
        real0 = value26;
        if (U32(real0 < 4294967296.0f) & U32(value26 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value26);
            goto done451;
        }
        word0 = 0u;
    done451:;
        arg4 = word0;
        word0 = arg1;
        word1 = value5;
        if (value8) goto done454;
        if (U32(__builtin_popcountg(arg1)) > 1u) goto done454;
        word3 = 1u << ((32u - U32(__builtin_clzg((arg4 - 1u), 32))) & 31);
        word2 = U32(arg4 < 2u) ? arg4 : word3;
        goto done453;
    done454:;
        word2 = recordreaders843(arg4);
    done453:;
        arg4 = word2;
        value5 = U32(arg4 < value5) ? word1 : word2;
        word1 = value5;
        if (word0 <= word1) {
            arg1 = load<U32>(value13, 136);
            goto done444;
        }
        if (!value5) goto done449;
    }
    if (value5 >= 1073741824u) goto done373;
    arg4 = newblock((value5 << 2));
    arg1 = load<U32>(value13, 132);
    store<U32>(value13, 132, arg4);
    if (arg1) {
        freeblock(arg1);
    }
    store<U32>(value13, 136, value5);
    value10 = 0u;
    arg1 = 0u;
    value12 = value5 - 1u;
    word0 = value12;
    if (word0 >= 3u) {
        value8 = value5 & 4294967292u;
        do {
            arg4 = arg1 << 2;
            store<U32>((arg4 + load<U32>(value13, 132)), 0u, 0u);
            store<U32>((load<U32>(value13, 132) + (arg4 | 4u)), 0u, 0u);
            store<U32>((load<U32>(value13, 132) + (arg4 | 8u)), 0u, 0u);
            store<U32>((load<U32>(value13, 132) + (arg4 | 12u)), 0u, 0u);
            arg1 = arg1 + 4u;
            word0 = arg1;
        } while (word0 != value8);
    }
    arg4 = value5 & 3u;
    if (arg4) {
        do {
            store<U32>((load<U32>(value13, 132) + (arg1 << 2)), 0u, 0u);
            ++arg1;
            ++value10;
            word0 = value10;
        } while (word0 != arg4);
    }
    value8 = load<U32>(value13, 140);
    word0 = value8;
    if (!word0) {
        arg1 = value5;
        goto done444;
    }
    value9 = load<U32>(value8, 4);
    if (value5 & value12) {
        if (value5 <= value9) {
            value9 = urem(value9, value5);
        }
        store<U32>((load<U32>(value13, 132) + (value9 << 2)), 0u, value17);
        arg4 = load<U32>(value8, 0);
        if (arg4) goto done462;
        arg1 = value5;
        goto done444;
    }
    value9 = value9 & value12;
    store<U32>((load<U32>(value13, 132) + (value9 << 2)), 0u, value17);
    arg4 = load<U32>(value8, 0);
    word0 = arg4;
    if (!word0) {
        arg1 = value5;
        goto done444;
    }
    do {
        value10 = load<U32>(arg4, 4) & value12;
        word1 = value10;
        if (value9 == word1) {
            value8 = arg4;
            goto done467;
        }
        arg1 = arg4;
        scratch15 = value10 << 2;
        value20 = scratch15 + load<U32>(value13, 132);
        word0 = value20;
        if (load<U32>(word0, 0)) {
            do {
                value10 = arg1;
                arg1 = load<U32>(value10, 0);
                word0 = arg1;
                if (!word0) {
                    arg1 = 0u;
                    goto done471;
                }
                word0 = load<U32>(arg4, 8);
            } while (word0 == load<U32>(arg1, 8));
        done471:;
            store<U32>(value8, 0, arg1);
            word1 = load<U32>(value13, 132) + scratch15;
            word1 = load<U32>(word1, 0);
            store<U32>(value10, 0, load<U32>(word1, 0));
            word0 = load<U32>(value13, 132) + scratch15;
            store<U32>(load<U32>(word0, 0), 0u, arg4);
            goto done467;
        }
        store<U32>(value20, 0, value8);
        value8 = arg4;
        value9 = value10;
    done467:;
        arg4 = load<U32>(value8, 0);
    } while (arg4);
    arg1 = value5;
    goto done444;
done462:;
    do {
        value10 = load<U32>(arg4, 4);
        word1 = value10;
        if (value5 <= word1) {
            value10 = urem(value10, value5);
        }
        if (value9 == value10) {
            value8 = arg4;
            goto done475;
        }
        arg1 = arg4;
        value12 = value10 << 2;
        scratch15 = value12 + load<U32>(value13, 132);
        word0 = scratch15;
        if (!load<U32>(word0, 0)) {
            store<U32>(scratch15, 0, value8);
            value8 = arg4;
            value9 = value10;
            goto done475;
        }
        do {
            value10 = arg1;
            arg1 = load<U32>(value10, 0);
            word0 = arg1;
            if (!word0) {
                arg1 = 0u;
                goto done479;
            }
            word0 = load<U32>(arg4, 8);
        } while (word0 == load<U32>(arg1, 8));
    done479:;
        store<U32>(value8, 0, arg1);
        word1 = load<U32>(value13, 132) + value12;
        word1 = load<U32>(word1, 0);
        store<U32>(value10, 0, load<U32>(word1, 0));
        word0 = load<U32>(value13, 132) + value12;
        store<U32>(load<U32>(word0, 0), 0u, arg4);
    done475:;
        arg4 = load<U32>(value8, 0);
    } while (arg4);
    arg1 = value5;
    goto done444;
done449:;
    arg1 = load<U32>(value13, 132);
    store<U32>(value13, 132, 0u);
    if (arg1) {
        freeblock(arg1);
    }
    arg1 = 0u;
    store<U32>(value13, 136, 0u);
done444:;
    value20 = __builtin_popcountg(arg1);
    word0 = value20;
    if (word0 >= 2u) {
        value12 = arg5;
        word0 = value12;
        if (word0 >= arg1) {
            value12 = urem(arg5, arg1);
        }
        scratch15 = load<U32>(value13, 132);
        arg4 = load<U32>((scratch15 + (value12 << 2)), 0u);
        if (arg4) goto done486;
        arg4 = load<U32>(value14, 4);
        value9 = 0u;
        goto done483;
    }
    scratch15 = load<U32>(value13, 132);
    value5 = arg1 - 1u;
    value12 = value5 & arg5;
    arg4 = load<U32>((scratch15 + (value12 << 2)), 0u);
    word0 = arg4;
    if (!word0) {
        arg4 = load<U32>(value14, 4);
        value9 = 0u;
        goto done484;
    }
    value22 = load<U32>(value14, 8);
    value8 = 0u;
    do {
        value9 = arg4;
        arg4 = load<U32>(value9, 0);
        word0 = arg4;
        if (!word0) goto done485;
        value23 = load<U32>(arg4, 4);
        word0 = value23;
        if ((word0 & value5) != value12) goto done485;
        value10 = 0u;
        if (arg5 == value23) {
            value10 = U32(load<U32>(arg4, 8) == value22);
        }
        value23 = value8 & (value10 ^ 1u);
        value8 = value8 | value10;
    } while (!value23);
    goto done485;
done486:;
    value22 = load<U32>(value14, 8);
    value5 = 0u;
    do {
        value9 = arg4;
        arg4 = load<U32>(value9, 0);
        word0 = arg4;
        if (!word0) goto done485;
        value10 = load<U32>(arg4, 4);
        value8 = value10;
        word0 = value8;
        if (arg1 <= value10) {
            word0 = urem(value10, arg1);
            goto done493;
        }
        word0 = value8;
    done493:;
        if (word0 != value12) goto done485;
        value8 = 0u;
        if (arg5 == value10) {
            value8 = U32(load<U32>(arg4, 8) == value22);
        }
        value10 = value5 & (value8 ^ 1u);
        value5 = value5 | value8;
    } while (value10 != 1u);
done485:;
    arg4 = load<U32>(value14, 4);
    if (value20 > 1u) goto done483;
done484:;
    arg4 = (arg1 - 1u) & arg4;
    goto done482;
done483:;
    if (arg1 > arg4) goto done482;
    arg4 = urem(arg4, arg1);
done482:;
    if (!value9) {
        store<U32>(value14, 0, load<U32>(value13, 140));
        store<U32>(value13, 140, value14);
        store<U32>((scratch15 + (arg4 << 2)), 0u, value17);
        arg4 = load<U32>(value14, 0);
        word0 = arg4;
        if (!word0) goto done495;
        value10 = load<U32>(arg4, 4);
        if (value20 <= 1u) {
            value10 = value10 & (arg1 - 1u);
            goto done496;
        }
        if (arg1 > value10) goto done496;
        value10 = urem(value10, arg1);
        goto done496;
    }
    store<U32>(value14, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, value14);
    arg5 = load<U32>(value14, 0);
    word0 = arg5;
    if (!word0) goto done495;
    value10 = load<U32>(arg5, 4);
    if (value20 <= 1u) {
        value10 = value10 & (arg1 - 1u);
        goto done499;
    }
    if (arg1 > value10) goto done499;
    value10 = urem(value10, arg1);
done499:;
    if (arg4 == value10) goto done495;
done496:;
    store<U32>((load<U32>(value13, 132) + (value10 << 2)), 0u, value14);
done495:;
    value8 = load<U32>(value13, 144) + 1u;
    store<U32>(value13, 144, value8);
    arg4 = load<U32>(scratch18, 1220);
branch443:;
    ++value16;
    word0 = value16;
    if (word0 < arg4) goto repeat442;
    word0 = load<U32>(value19, 0);
    goto done441;
branch441:;
    word0 = scratch18;
done441:;
    value16 = load<U32>(word0, 1388);
    value5 = load<U32>(value16, 0);
    arg5 = load<U32>(value5, 172);
    if (arg5) {
        arg4 = load<U32>(value5, 180);
        value8 = 0u;
        arg1 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value10 = arg5 & 4294967292u;
            do {
                value9 = arg1 << 2;
                store<U8>((load<U32>((arg4 + value9), 0u)), 48u, 0u);
                store<U8>((load<U32>((arg4 + (value9 | 4u)), 0u)), 48u, 0u);
                store<U8>((load<U32>((arg4 + (value9 | 8u)), 0u)), 48u, 0u);
                store<U8>((load<U32>((arg4 + (value9 | 12u)), 0u)), 48u, 0u);
                arg1 = arg1 + 4u;
                word0 = arg1;
            } while (word0 != value10);
        }
        value9 = arg5 & 3u;
        word0 = value9;
        if (!word0) {
            arg5 = 0u;
            goto done504;
        }
        do {
            arg5 = 0u;
            store<U8>((load<U32>((arg4 + (arg1 << 2)), 0u)), 48u, 0u);
            ++arg1;
            ++value8;
            word0 = value8;
        } while (word0 != value9);
    done504:;
        do {
            word0 = load<U32>(value5, 180) + (arg5 << 2);
            word0 = load<U32>(word0, 0);
            word0 = recordwriters1250(word0);
            ++arg5;
            word0 = arg5;
        } while (word0 < load<U32>(value5, 172));
        word0 = load<U32>(value19, 0);
        value16 = load<U32>(word0, 1388);
    }
    value8 = load<U32>(value16, 0);
    word0 = value8;
    if (!load<U32>(word0, 520)) goto branch508;
    arg4 = 0u;
repeat509:;
    word0 = load<U32>(value8, 528) + (arg4 << 2);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!load<U8>(word0, 56)) goto done511;
    arg5 = load<U32>(arg1, 68);
    value28 = load<F32>(arg5, 12);
    value29 = load<F32>(arg5, 8);
    value26 = load<F32>(arg5, 4);
    value27 = load<F32>(arg5, 0);
    arg5 = arg1 + 24u;
    word0 = mapproperties(arg5);
    if (value27 > 0.0f) goto done511;
    word0 = mapproperties(arg5);
    if (value26 > 0.0f) goto done511;
    value5 = mapproperties(arg5);
    word0 = load<U32>(value5, 116);
    if ((F32((word0 * load<U32>(value5, 124)))) > (value27 + value29)) goto done511;
    arg5 = mapproperties(arg5);
    word0 = load<U32>(arg5, 120);
    if (!(!U32((F32((word0 * load<U32>(arg5, 128)))) > (value26 + value28)))) {
    done511:;
        arg5 = arg1 + 24u;
        word0 = mapproperties(arg5);
        word0 = mapproperties(arg5);
        value5 = mapproperties(arg5);
        value9 = load<U32>(value5, 116);
        value5 = load<U32>(value5, 124);
        arg5 = mapproperties(arg5);
        value10 = load<U32>(arg5, 120);
        value12 = load<U32>(arg5, 128);
        owners982(load<U32>(arg1, 68), (arg1 + 60u));
        arg5 = load<U32>(arg1, 68);
        store<U32>(arg5, 24, 4294967295u);
        store<U64>(arg5, 16, 18446744073709551615ull);
        store<F32>(arg5, 8, (((F32((value5 * value9))) + 500.0f) + 500.0f));
        store<U64>(arg5, 0, 14121599584861552640ull);
        store<F32>(arg5, 12, (((F32((value10 * value12))) + 500.0f) + 500.0f));
    }
    if (!load<U8>(arg1, 56)) goto done513;
    arg5 = load<U32>(arg1, 116);
    value28 = load<F32>(arg5, 12);
    value29 = load<F32>(arg5, 8);
    value26 = load<F32>(arg5, 4);
    value27 = load<F32>(arg5, 0);
    arg5 = arg1 + 24u;
    word0 = mapproperties(arg5);
    if (value27 > 0.0f) goto done513;
    word0 = mapproperties(arg5);
    if (value26 > 0.0f) goto done513;
    value5 = mapproperties(arg5);
    word0 = load<U32>(value5, 116);
    if ((F32((word0 * load<U32>(value5, 124)))) > (value27 + value29)) goto done513;
    arg5 = mapproperties(arg5);
    word0 = load<U32>(arg5, 120);
    if (!(!U32((F32((word0 * load<U32>(arg5, 128)))) > (value26 + value28)))) {
    done513:;
        arg5 = arg1 + 24u;
        word0 = mapproperties(arg5);
        word0 = mapproperties(arg5);
        value5 = mapproperties(arg5);
        value9 = load<U32>(value5, 116);
        value5 = load<U32>(value5, 124);
        arg5 = mapproperties(arg5);
        value10 = load<U32>(arg5, 120);
        value12 = load<U32>(arg5, 128);
        owners981(load<U32>(arg1, 116), (arg1 + 108u));
        arg5 = load<U32>(arg1, 116);
        store<U32>(arg5, 24, 4294967295u);
        store<U64>(arg5, 16, 18446744073709551615ull);
        store<F32>(arg5, 8, (((F32((value5 * value9))) + 500.0f) + 500.0f));
        store<U64>(arg5, 0, 14121599584861552640ull);
        store<F32>(arg5, 12, (((F32((value10 * value12))) + 500.0f) + 500.0f));
    }
    if (!load<U8>(arg1, 56)) goto done515;
    arg5 = load<U32>(arg1, 164);
    value28 = load<F32>(arg5, 12);
    value29 = load<F32>(arg5, 8);
    value26 = load<F32>(arg5, 4);
    value27 = load<F32>(arg5, 0);
    arg5 = arg1 + 24u;
    word0 = mapproperties(arg5);
    if (value27 > 0.0f) goto done515;
    word0 = mapproperties(arg5);
    if (value26 > 0.0f) goto done515;
    value5 = mapproperties(arg5);
    word0 = load<U32>(value5, 116);
    if ((F32((word0 * load<U32>(value5, 124)))) > (value27 + value29)) goto done515;
    arg5 = mapproperties(arg5);
    word0 = load<U32>(arg5, 120);
    if (!(!U32((F32((word0 * load<U32>(arg5, 128)))) > (value26 + value28)))) {
    done515:;
        arg5 = arg1 + 24u;
        word0 = mapproperties(arg5);
        word0 = mapproperties(arg5);
        value5 = mapproperties(arg5);
        value9 = load<U32>(value5, 116);
        value5 = load<U32>(value5, 124);
        arg5 = mapproperties(arg5);
        value10 = load<U32>(arg5, 120);
        value12 = load<U32>(arg5, 128);
        owners980(load<U32>(arg1, 164), (arg1 + 156u));
        arg5 = load<U32>(arg1, 164);
        store<U32>(arg5, 24, 4294967295u);
        store<U64>(arg5, 16, 18446744073709551615ull);
        store<F32>(arg5, 8, (((F32((value5 * value9))) + 500.0f) + 500.0f));
        store<U64>(arg5, 0, 14121599584861552640ull);
        store<F32>(arg5, 12, (((F32((value10 * value12))) + 500.0f) + 500.0f));
    }
    if (!load<U8>(arg1, 56)) goto done517;
    arg5 = load<U32>(arg1, 212);
    value28 = load<F32>(arg5, 12);
    value29 = load<F32>(arg5, 8);
    value26 = load<F32>(arg5, 4);
    value27 = load<F32>(arg5, 0);
    arg5 = arg1 + 24u;
    word0 = mapproperties(arg5);
    if (value27 > 0.0f) goto done517;
    word0 = mapproperties(arg5);
    if (value26 > 0.0f) goto done517;
    value5 = mapproperties(arg5);
    word0 = load<U32>(value5, 116);
    if ((F32((word0 * load<U32>(value5, 124)))) > (value27 + value29)) goto done517;
    arg5 = mapproperties(arg5);
    word0 = load<U32>(arg5, 120);
    if (!(!U32((F32((word0 * load<U32>(arg5, 128)))) > (value26 + value28)))) {
    done517:;
        arg5 = arg1 + 24u;
        word0 = mapproperties(arg5);
        word0 = mapproperties(arg5);
        value5 = mapproperties(arg5);
        value9 = load<U32>(value5, 116);
        value5 = load<U32>(value5, 124);
        arg5 = mapproperties(arg5);
        value10 = load<U32>(arg5, 120);
        value12 = load<U32>(arg5, 128);
        owners979(load<U32>(arg1, 212), (arg1 + 204u));
        arg5 = load<U32>(arg1, 212);
        store<U32>(arg5, 24, 4294967295u);
        store<U64>(arg5, 16, 18446744073709551615ull);
        store<F32>(arg5, 8, (((F32((value5 * value9))) + 500.0f) + 500.0f));
        store<U64>(arg5, 0, 14121599584861552640ull);
        store<F32>(arg5, 12, (((F32((value10 * value12))) + 500.0f) + 500.0f));
    }
    if (!load<U8>(arg1, 56)) goto done519;
    arg5 = load<U32>(arg1, 260);
    value28 = load<F32>(arg5, 12);
    value29 = load<F32>(arg5, 8);
    value26 = load<F32>(arg5, 4);
    value27 = load<F32>(arg5, 0);
    arg5 = arg1 + 24u;
    word0 = mapproperties(arg5);
    if (value27 > 0.0f) goto done519;
    word0 = mapproperties(arg5);
    if (value26 > 0.0f) goto done519;
    value5 = mapproperties(arg5);
    word0 = load<U32>(value5, 116);
    if ((F32((word0 * load<U32>(value5, 124)))) > (value27 + value29)) goto done519;
    arg5 = mapproperties(arg5);
    word0 = load<U32>(arg5, 120);
    if (!(!U32((F32((word0 * load<U32>(arg5, 128)))) > (value26 + value28)))) {
    done519:;
        arg5 = arg1 + 24u;
        word0 = mapproperties(arg5);
        word0 = mapproperties(arg5);
        value5 = mapproperties(arg5);
        value9 = load<U32>(value5, 116);
        value5 = load<U32>(value5, 124);
        arg5 = mapproperties(arg5);
        value10 = load<U32>(arg5, 120);
        value12 = load<U32>(arg5, 128);
        owners978(load<U32>(arg1, 260), (arg1 + 252u));
        arg5 = load<U32>(arg1, 260);
        store<U32>(arg5, 24, 4294967295u);
        store<U64>(arg5, 16, 18446744073709551615ull);
        store<F32>(arg5, 8, (((F32((value5 * value9))) + 500.0f) + 500.0f));
        store<U64>(arg5, 0, 14121599584861552640ull);
        store<F32>(arg5, 12, (((F32((value10 * value12))) + 500.0f) + 500.0f));
    }
    store<U8>(arg1, 56, 1u);
    ++arg4;
    word0 = arg4;
    if (word0 < load<U32>(value8, 520)) goto repeat509;
    value8 = load<U32>(value16, 0);
branch508:;
    if (load<U32>(value8, 172)) {
        value9 = 0u;
        do {
            word0 = load<U32>(value8, 180) + (value9 << 2);
            value5 = load<U32>(word0, 0);
            value12 = load<U32>(value5, 0);
            word0 = load<U32>(value12, 84);
            value10 = resolveparent(word0);
            word0 = value10;
            if (!word0) goto done522;
            scratch15 = value10 + 60u;
            word0 = recordwriters1250(value5);
            arg1 = load<U32>(value10, 68);
            arg4 = load<U32>(value5, 68);
            word0 = arg4;
            if (word0 == 4294967295u) {
                arg5 = arg1;
                goto done523;
            }
            arg5 = arg1 + (arg4 * 28u);
            arg4 = load<U32>(arg5, 20);
            word0 = arg4;
            if (word0 == 4294967295u) goto done523;
            value26 = load<F32>(value5, 52);
            do {
                value27 = load<F32>(arg5, 0);
                real1 = value27;
                if (value26 < real1) goto done526;
                value28 = load<F32>(value5, 56);
                real0 = value28;
                value29 = load<F32>(arg5, 4);
                real1 = value29;
                if (real0 < real1) goto done526;
                real0 = value26 + load<F32>(value5, 60);
                if (real0 >= (value27 + load<F32>(arg5, 8))) goto done526;
                real0 = value28 + load<F32>(value5, 64);
                if (!U32(real0 >= (value29 + load<F32>(arg5, 12)))) goto done523;
            done526:;
                arg5 = arg1 + (arg4 * 28u);
                arg4 = load<U32>(arg5, 20);
                word0 = arg4;
            } while (word0 != 4294967295u);
        done523:;
            word0 = owners2414(arg5, scratch15, value5);
            if (U32(load<U8>(value12, 59)) & 1u) {
                scratch15 = value10 + 156u;
                arg1 = load<U32>(value10, 164);
                arg4 = load<U32>(value5, 76);
                word0 = arg4;
                if (word0 == 4294967295u) {
                    arg5 = arg1;
                    goto done528;
                }
                arg5 = arg1 + (arg4 * 28u);
                arg4 = load<U32>(arg5, 20);
                word0 = arg4;
                if (word0 == 4294967295u) goto done528;
                value26 = load<F32>(value5, 52);
                do {
                    value27 = load<F32>(arg5, 0);
                    real1 = value27;
                    if (value26 < real1) goto done531;
                    value28 = load<F32>(value5, 56);
                    real0 = value28;
                    value29 = load<F32>(arg5, 4);
                    real1 = value29;
                    if (real0 < real1) goto done531;
                    real0 = value26 + load<F32>(value5, 60);
                    if (real0 >= (value27 + load<F32>(arg5, 8))) goto done531;
                    real0 = value28 + load<F32>(value5, 64);
                    if (!U32(real0 >= (value29 + load<F32>(arg5, 12)))) goto done528;
                done531:;
                    arg5 = arg1 + (arg4 * 28u);
                    arg4 = load<U32>(arg5, 20);
                    word0 = arg4;
                } while (word0 != 4294967295u);
            done528:;
                word0 = owners2412(arg5, scratch15, value5);
            }
            arg1 = load<U8>(value12, 57);
            word0 = arg1;
            if (word0 & 4u) {
                scratch15 = value10 + 204u;
                arg1 = load<U32>(value10, 212);
                arg4 = load<U32>(value5, 80);
                word0 = arg4;
                if (word0 == 4294967295u) {
                    arg5 = arg1;
                    goto done533;
                }
                arg5 = arg1 + (arg4 * 28u);
                arg4 = load<U32>(arg5, 20);
                word0 = arg4;
                if (word0 == 4294967295u) goto done533;
                value26 = load<F32>(value5, 52);
                do {
                    value27 = load<F32>(arg5, 0);
                    real1 = value27;
                    if (value26 < real1) goto done536;
                    value28 = load<F32>(value5, 56);
                    real0 = value28;
                    value29 = load<F32>(arg5, 4);
                    real1 = value29;
                    if (real0 < real1) goto done536;
                    real0 = value26 + load<F32>(value5, 60);
                    if (real0 >= (value27 + load<F32>(arg5, 8))) goto done536;
                    real0 = value28 + load<F32>(value5, 64);
                    if (!U32(real0 >= (value29 + load<F32>(arg5, 12)))) goto done533;
                done536:;
                    arg5 = arg1 + (arg4 * 28u);
                    arg4 = load<U32>(arg5, 20);
                    word0 = arg4;
                } while (word0 != 4294967295u);
            done533:;
                word0 = owners2411(arg5, scratch15, value5);
                word0 = load<U8>(value12, 57);
                goto done532;
            }
            word0 = arg1;
        done532:;
            if (S32(S8(word0)) >= 0) goto done522;
            value12 = value10 + 252u;
            arg1 = load<U32>(value10, 260);
            arg4 = load<U32>(value5, 84);
            word0 = arg4;
            if (word0 == 4294967295u) {
                arg5 = arg1;
                goto done537;
            }
            arg5 = arg1 + (arg4 * 28u);
            arg4 = load<U32>(arg5, 20);
            word0 = arg4;
            if (word0 == 4294967295u) goto done537;
            value26 = load<F32>(value5, 52);
            do {
                value27 = load<F32>(arg5, 0);
                real1 = value27;
                if (value26 < real1) goto done540;
                value28 = load<F32>(value5, 56);
                real0 = value28;
                value29 = load<F32>(arg5, 4);
                real1 = value29;
                if (real0 < real1) goto done540;
                real0 = value26 + load<F32>(value5, 60);
                if (real0 >= (value27 + load<F32>(arg5, 8))) goto done540;
                real0 = value28 + load<F32>(value5, 64);
                if (!U32(real0 >= (value29 + load<F32>(arg5, 12)))) goto done537;
            done540:;
                arg5 = arg1 + (arg4 * 28u);
                arg4 = load<U32>(arg5, 20);
                word0 = arg4;
            } while (word0 != 4294967295u);
        done537:;
            word0 = owners2410(arg5, value12, value5);
        done522:;
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(value8, 172));
        value8 = load<U32>(value16, 0);
    }
    if (load<U32>(value8, 520)) {
        arg1 = 0u;
        do {
            word0 = load<U32>(value8, 528) + (arg1 << 2);
            arg4 = load<U32>(word0, 0);
            owners1078(load<U32>(arg4, 68), (arg4 + 60u));
            owners1077(load<U32>(arg4, 116), (arg4 + 108u));
            owners1076(load<U32>(arg4, 164), (arg4 + 156u));
            owners1075(load<U32>(arg4, 212), (arg4 + 204u));
            owners1074(load<U32>(arg4, 260), (arg4 + 252u));
            ++arg1;
            word0 = arg1;
        } while (word0 < load<U32>(value8, 520));
    }
    arg4 = load<U32>(value19, 0);
    word0 = arg4;
    if (!load<U32>(word0, 576)) goto done543;
    word0 = load<U32>(arg4, 584);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done543;
    if (!load<U32>(arg4, 520)) goto done543;
    word0 = load<U32>(arg4, 528);
    arg5 = load<U32>(word0, 0);
    word0 = arg5;
    if (!word0) goto done543;
    arg3 = load<F64>(frame, 0);
    value27 = load<F32>(arg1, 160);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (!(U32(load<U8>(6260152u, 0)) & 1u)) {
        word0 = recordwriters730(6259520u);
        store<U8>(6260152u, 0, 1u);
    }
    word0 = load<U32>(6259968u, 0);
    if (word0 != load<U32>(5438104u, 0)) goto done546;
    if (!load<U8>(6259962u, 0)) goto done546;
    value26 = load<F32>(value13, 16);
    decimal2 = -load<F64>(5773992u, 0);
    store<F32>(value13, 16, (F32((powerof(1.07, decimal2) * F64(value26)))));
done546:;
    value26 = 1.2000000476837158f / value27;
    value28 = load<F32>(value13, 16);
    arg4 = U32(U32(load<U8>(5774515u, 0)) != 0u) | U32(value28 < 1.0f);
    value28 = arg4 ? 1.0f : value28;
    value5 = value26 < value28;
    value28 = value5 ? value26 : value28;
    if (arg4 | value5) {
        store<F32>(value13, 16, value28);
    }
    word0 = 0u;
    arg4 = load<U32>(value19, 0);
    word1 = arg4;
    if (!load<U32>(word1, 576)) goto done548;
    word0 = 0u;
    word1 = load<U32>(arg4, 584);
    arg4 = load<U32>(word1, 0);
    word1 = arg4;
    if (!word1) goto done548;
    word0 = load<U32>(arg4, 12);
done548:;
    arg4 = word0;
    if (load<U8>(5315840u, 0)) {
        word0 = load<U32>(5315836u, 0);
        goto done549;
    }
    store<U8>(5315840u, 0, 1u);
    store<U32>(5315836u, 0, 0u);
    word0 = 0u;
done549:;
    value5 = word0;
    word1 = load<U32>(arg5, 0);
    value8 = load<U32>(word1, 28);
    word1 = value8;
    if (value5 != word1) {
        store<U32>(5315836u, 0, value8);
        store<U32>(value13, 28, 1065353216u);
        store<F32>(arg1, 60, load<F32>(arg1, 56));
        store<F32>(arg1, 140, load<F32>(arg1, 136));
        store<U32>(value13, 80, 1065353216u);
        store<F32>(value13, 12, (load<F32>(value13, 12) * 3.0f));
    }
    if (!load<U8>(arg1, 72)) {
        real0 = load<F32>(arg1, 56);
        goto done552;
    }
    time_ms2 = clockms();
    real0 = load<F32>(arg1, 56);
    value26 = load<F32>(arg1, 60);
    decimal1 = (time_ms2 - (load<F64>((arg1 + 64u), 0u))) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value26))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value26)));
done552:;
    value29 = real0;
    value26 = F32(arg3);
    value27 = value27 * value28;
    if (!load<U8>(arg1, 152)) {
        real0 = load<F32>(arg1, 136);
        goto done554;
    }
    arg3 = clockms();
    real0 = load<F32>(arg1, 136);
    value28 = load<F32>(arg1, 140);
    decimal1 = (arg3 - load<F64>(arg1, 144)) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value28))) * __builtin_wasm_min_f64(maximum2, 1.0)) + F64(value28)));
done554:;
    word1 = load<U32>(value19, 0);
    arg1 = load<U32>(word1, 1388);
    value31 = real0 + (load<F32>((arg1 + 26884u), 0u));
    value30 = value29 + (load<F32>((arg1 + 26880u), 0u));
    word0 = value13;
    if (arg4) {
        value41 = F64(load<F32>(value13, 28));
        arg3 = expmone((F64(value26) * -0.0030775976632530346));
        minimum = __builtin_wasm_min_f64((-arg3), 1.0);
        value42 = U32(arg3 > 0.0) ? 0.0 : minimum;
        arg3 = ((1.0 - value41) * value42) + value41;
        if (!U32(value42 > 0.0)) goto done557;
        if (arg3 != value41) goto done557;
        arg3 = nextfloat(value41, 1.0);
    done557:;
        real1 = F32(arg3);
        goto done556;
    }
    real1 = 0.2f;
done556:;
    store<F32>(word0, 28, real1);
    if (!load<U8>(6245084u, 0)) goto done559;
    if (load<U8>(6245056u, 0)) goto done559;
    value43 = F64(value26);
    arg3 = expmone((value43 * -0.013388613078852581));
    value41 = -arg3;
    goto done558;
done559:;
    if (load<U8>((value13 + 64u), 0u)) {
        time_ms3 = clockms();
        arg1 = (F32((time_ms3 - load<F64>(value13, 56)))) < 200.0f;
        if (arg1) goto done561;
        if (!load<U8>(value13, 64)) goto done561;
        store<U8>(value13, 64, 0u);
    done561:;
        value40 = arg1 ? 1.0 : 0.0;
    }
    value44 = F64(load<F32>(value13, 76));
    value43 = F64(value26);
    arg3 = expmone((value43 * -0.013388613078852581));
    value41 = -arg3;
    minimum2 = __builtin_wasm_min_f64(value41, 1.0);
    value45 = U32(arg3 > 0.0) ? 0.0 : minimum2;
    value42 = ((value40 - value44) * value45) + value44;
    if (!U32(value45 > 0.0)) goto done562;
    if (value42 != value44) goto done562;
    value42 = nextfloat(value44, value40);
done562:;
    store<F32>(value13, 76, F32(value42));
    value40 = F64(load<F32>(value13, 72));
    value42 = expmone((value43 * -0.0030775976632530346));
    minimum3 = __builtin_wasm_min_f64((-value42), 1.0);
    value44 = U32(value42 > 0.0) ? 0.0 : minimum3;
    value42 = ((0.0 - value40) * value44) + value40;
    if (!U32(value44 > 0.0)) goto done563;
    if (value40 != value42) goto done563;
    value42 = nextfloat(value40, 0.0);
done563:;
    store<F32>(value13, 72, F32(value42));
    value44 = clockms();
    if (load<U8>(4648928u, 0)) {
        value42 = load<F64>(4648920u, 0);
        goto done564;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(scratch7, 176, 0u);
        arg1 = browserint(4614215u, 303300u, (scratch7 + 176u));
        store<U8>(4648913u, 0, 1u);
        arg1 = arg1 != 0u;
        store<U8>(4648912u, 0, arg1);
        goto done566;
    }
    arg1 = U32(load<U8>(4648912u, 0));
done566:;
    value42 = browserdouble(((arg1 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value42);
done564:;
    value26 = load<F32>(value13, 72);
    value28 = load<F32>(value13, 76);
    value45 = clockms();
    if (load<U8>(4648928u, 0)) {
        value40 = load<F64>(4648920u, 0);
        goto done568;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(scratch7, 160, 0u);
        arg1 = browserint(4614215u, 303300u, (scratch7 + 160u));
        store<U8>(4648913u, 0, 1u);
        arg1 = arg1 != 0u;
        store<U8>(4648912u, 0, arg1);
        goto done570;
    }
    arg1 = U32(load<U8>(4648912u, 0));
done570:;
    value40 = browserdouble(((arg1 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value40);
done568:;
    value26 = value26 * 50.0f;
    minimum4 = __builtin_wasm_min_f32(value26, 1.0f);
    value26 = (U32(value26 < 0.0f) ? 0.0f : minimum4) * (F32((((trigsine(((value44 - value42) * 0.05))) * 5.0) * F64(value28))));
    value28 = F32(((value45 - value40) * 0.01));
    value31 = value31 + (value26 * sinef(value28));
    value30 = value30 + (value26 * cosinef(value28));
done558:;
    value42 = F64(value27);
    value40 = F64(load<F32>(value13, 12));
    minimum5 = __builtin_wasm_min_f64(value41, 1.0);
    value41 = U32(arg3 > 0.0) ? 0.0 : minimum5;
    arg3 = ((value42 - value40) * value41) + value40;
    if (!U32(value41 > 0.0)) goto done572;
    if (arg3 != value40) goto done572;
    arg3 = nextfloat(value40, value42);
done572:;
    store<F32>(value13, 12, F32(arg3));
    value5 = load<U32>(value13, 24);
    value8 = load<U32>(value13, 20);
    arg1 = mapproperties((arg5 + 24u));
    value32 = load<F32>(value13, 12);
    if (!arg1) goto done573;
    if (load<U8>(arg1, 132)) goto done573;
    value26 = F32(S32(value5));
    real0 = value26;
    value26 = value26 / 1080.0f;
    value27 = F32(S32(value8));
    value28 = value27 / 1920.0f;
    value26 = U32(value26 > value28) ? value26 : value28;
    value28 = real0 / value26;
    word0 = load<U32>(arg1, 116);
    value26 = (value27 / value26) / value32;
    value27 = (F32((word0 * load<U32>(arg1, 124)))) - value26;
    value34 = value26 * 0.5f;
    arg5 = load<U32>(arg1, 120);
    arg1 = load<U32>(arg1, 128);
    value26 = 0.0f;
    do {
        value29 = value27;
        value27 = value26;
        real0 = value27;
        value26 = value29;
        real1 = value26;
    } while (real0 > real1);
    value35 = value28 / value32;
    value26 = (F32((arg1 * arg5))) - value35;
    value28 = 0.0f;
    value33 = __builtin_wasm_max_f32((value30 + (0.0f - value34)), 0.0f);
    do {
        value30 = value26;
        value26 = value28;
        real0 = value26;
        value28 = value30;
        real1 = value28;
    } while (real0 > real1);
    value30 = value34 + (U32(value27 > value33) ? value27 : (U32(value29 < value33) ? value29 : value33));
    value27 = value35 * 0.5f;
    real0 = value27;
    value27 = value31 + (0.0f - value27);
    value31 = real0 + (U32(value26 > value27) ? value26 : (U32(value27 > value28) ? value28 : value27));
done573:;
    arg1 = U32(arg4 != 0u);
    if (!arg4) goto done577;
    if (load<U8>(value13, 0)) goto done577;
    store<U8>(value13, 0, arg1);
    store<U32>(value13, 28, 1065353216u);
    value27 = load<F32>(value13, 4);
    value40 = 1.0;
    value41 = 1.0;
    word0 = 1u;
    goto done576;
done577:;
    store<U8>(value13, 0, arg1);
    value27 = load<F32>(value13, 4);
    value40 = F64(load<F32>(value13, 28));
    if (value40 > 0.99999) {
        value41 = 1.0;
        word0 = 1u;
        goto done576;
    }
    decimal0 = ((recordwriters543((1.0 - value40))) * 0.06) * value43;
    value41 = -expmone(decimal0);
    word0 = 0u;
done576:;
    arg1 = word0;
    arg3 = 1.0;
    value44 = F64(value30);
    value42 = F64(value27);
    minimum6 = __builtin_wasm_min_f64(value41, 1.0);
    value45 = U32(value41 < 0.0) ? 0.0 : minimum6;
    value41 = ((value44 - value42) * value45) + value42;
    if (!U32(value45 > 0.0)) goto done579;
    if (value41 != value42) goto done579;
    value41 = nextfloat(value42, value44);
done579:;
    store<F32>(value13, 4, F32(value41));
    value42 = F64(value31);
    value41 = F64(load<F32>(value13, 8));
    decimal0 = value42 - value41;
    if (!arg1) {
        decimal1 = ((recordwriters543((1.0 - value40))) * 0.06) * value43;
        arg3 = -expmone(decimal1);
    }
    minimum7 = __builtin_wasm_min_f64(arg3, 1.0);
    value40 = U32(arg3 < 0.0) ? 0.0 : minimum7;
    arg3 = (decimal0 * value40) + value41;
    if (!U32(value40 > 0.0)) goto done582;
    if (arg3 != value41) goto done582;
    arg3 = nextfloat(value41, value42);
done582:;
    store<F32>(value13, 8, F32(arg3));
    arg1 = load<U32>(5315844u, 0) + 1u;
    store<U32>(5315844u, 0, arg1);
    if (urem(arg1, 1231u)) goto done543;
    arg4 = load<U32>(value19, 0);
    value5 = newblock(28u);
    store<U32>(value5, 12, 0u);
    store<U32>(value5, 0, 4429636u);
    store<U64>(value5, 4, 0ull);
    arg1 = allocblock(64u);
    store<U32>(value5, 24, arg1);
    store<U32>(value5, 20, 64u);
    store<F32>(arg1, 1, value32);
    store<U8>(arg1, 0, 87u);
    store<U32>(value5, 16, 5u);
    scratch15 = load<U32>(arg4, 1420);
    store<U32>(arg4, 1420, (scratch15 + 1u));
    arg1 = load<U32>((arg4 + 1412u), 0u);
    word0 = arg1;
    value14 = load<U32>(arg4, 1408);
    value9 = value14 + 1u;
    word1 = value9;
    if (word0 < word1) {
        arg5 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg5;
            arg5 = arg1 << 1;
        } while (arg1 < value9);
        value12 = load<U32>((arg4 + 1416u), 0u);
        value16 = allocblock((arg1 << 4));
        if (load<U32>(arg4, 1408)) {
            value10 = 0u;
            do {
                arg5 = value10 << 4;
                value8 = value16 + arg5;
                arg5 = arg5 + value12;
                store<U32>(value8, 0, load<U32>(arg5, 0));
                store<U32>(value8, 4, load<U32>(arg5, 4));
                store<U32>(value8, 8, load<U32>(arg5, 8));
                store<U64>(arg5, 4, 0ull);
                store<U8>(value8, 12, U32(load<U8>(arg5, 12)));
                indirect534(arg5);
                ++value10;
                word0 = value10;
            } while (word0 < load<U32>(arg4, 1408));
        }
        freeblock(value12);
        store<U32>(arg4, 1416, value16);
        store<U32>(arg4, 1412, arg1);
    }
    arg1 = (load<U32>((arg4 + 1416u), 0u)) + (value14 << 4);
    store<U32>(arg1, 4, (value5 + 12u));
    store<U32>(arg1, 0, scratch15);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, value5);
    store<U32>(arg4, 1408, value9);
done543:;
    arg1 = load<U32>(value13, 24);
    value26 = F32(S32(arg1));
    real1 = value26;
    real2 = load<F32>(value13, 12);
    value26 = value26 / 1080.0f;
    arg4 = load<U32>(value13, 20);
    value27 = F32(S32(arg4));
    value28 = value27 / 1920.0f;
    value26 = real2 * (U32(value26 > value28) ? value26 : value28);
    store<F32>(value13, 44, (real1 / value26));
    store<F32>(value13, 40, (value27 / value26));
    store<F32>(value13, 36, (load<F32>(value13, 8) + ((F32((0.0 - (F64(S32(arg1)) * 0.5)))) / value26)));
    store<F32>(value13, 32, (load<F32>(value13, 4) + ((F32((0.0 - (F64(S32(arg4)) * 0.5)))) / value26)));
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 520)) goto done587;
    word0 = load<U32>(arg1, 528);
    arg4 = load<U32>(word0, 0);
    word0 = arg4;
    if (!word0) goto done587;
    arg1 = 0u;
    if (!load<U8>(5317464u, 0)) {
        recordwriters977(5315848u);
        store<U8>(5317464u, 0, 1u);
    }
    store<U8>(scratch7, 948, 0u);
    store<U32>(scratch7, 928, 0u);
    arg5 = load<U32>(arg4, 32);
    value46 = load<U64>(arg4, 24);
    arg4 = load<U32>(arg4, 36);
    word0 = arg4;
    if (!word0) goto done591;
    store<U32>(arg4, 4, (load<U32>(arg4, 4) + 1u));
    arg1 = load<U8>(scratch7, 948);
    word0 = arg1;
    if (!(word0 == 255u)) {
        if (arg1 != 1u) goto done591;
        arg1 = load<U32>(scratch7, 940);
        store<U32>(scratch7, 940, arg4);
        store<U32>(scratch7, 936, arg5);
        store<U64>(scratch7, 928, value46);
        if (!arg1) goto done592;
        arg4 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (arg4 - 1u));
        if (arg4) goto done592;
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(arg1);
    done592:;
        store<U32>(scratch7, 944, 1u);
        word0 = load<U8>(scratch7, 948);
        goto done589;
    done591:;
        word0 = scratch7 + 432u;
        word1 = scratch7 + 928u;
        word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U32>(scratch7, 940, arg4);
    store<U8>(scratch7, 948, 1u);
    store<U32>(scratch7, 944, 1u);
    store<U32>(scratch7, 936, arg5);
    store<U64>(scratch7, 928, value46);
    word0 = 1u;
done589:;
    arg1 = word0;
    arg4 = load<U32>(value13, 20);
    arg5 = load<U32>(value13, 24);
    store<U8>(scratch7, 432, 0u);
    value27 = F32(S32(arg5));
    store<F32>(scratch7, 244, value27);
    value26 = F32(S32(arg4));
    store<F32>(scratch7, 240, value26);
    store<U8>(scratch7, 452, 255u);
    arg1 = arg1 & 255u;
    word0 = arg1;
    if (word0 != 255u) {
        word0 = scratch7 + 856u;
        word1 = scratch7 + 432u;
        word2 = scratch7 + 928u;
        word3 = load<U32>(((arg1 << 2) + 4429420u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch7, 452, U32(load<U8>(scratch7, 948)));
        value27 = F32(S32(load<U32>(value13, 24)));
        value26 = F32(S32(load<U32>(value13, 20)));
    }
    store<U64>(scratch7, 856, load<U64>(value13, 4));
    real5 = load<F32>(value13, 12);
    value27 = value27 / 1080.0f;
    value26 = value26 / 1920.0f;
    word0 = mapusers1073(5315848u, value11, (scratch7 + 240u), (scratch7 + 432u), (scratch7 + 856u), (real5 * (U32(value26 < value27) ? value27 : value26)));
    arg1 = load<U8>(scratch7, 452);
    word0 = arg1;
    if (word0 != 255u) {
        word0 = scratch7 + 856u;
        word1 = scratch7 + 432u;
        word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch7, 452, 255u);
    arg1 = load<U8>(scratch7, 948);
    word0 = arg1;
    if (word0 == 255u) goto done587;
    word0 = scratch7 + 240u;
    word1 = scratch7 + 928u;
    word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done587:;
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) goto done362;
    word1 = load<U32>(arg1, 584);
    arg1 = load<U32>(word1, 0);
    store<U32>(scratch7, 628, arg1);
    if (!arg1) goto done362;
    word0 = scratch7;
    arg1 = load<U32>(value19, 0);
    word1 = arg1;
    if (load<U32>(word1, 520)) {
        word1 = load<U32>(arg1, 528);
        word1 = load<U32>(word1, 0);
        goto done595;
    }
    word1 = 0u;
done595:;
    value22 = word1;
    store<U32>(word0, 624, word1);
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 520)) goto done596;
    word0 = load<U32>(arg1, 528);
    value8 = load<U32>(word0, 0);
    word0 = value8;
    if (!word0) goto done596;
    if (!load<U8>(5319116u, 0)) {
        store<U8>(5319116u, 0, 1u);
        store<U32>(5319112u, 0, 0u);
    }
    arg3 = load<F64>(frame, 0);
    value9 = mapproperties((value8 + 24u));
    arg1 = load<U32>(5319120u, 0) + 1u;
    store<U32>(5319120u, 0, arg1);
    if (!urem(arg1, 3282u)) {
        value10 = U32(load<U8>(value9, 133));
        arg5 = U32(load<U8>(value9, 139));
        value5 = load<U32>(value19, 0);
        word0 = load<U32>(value8, 0);
        value12 = load<U32>(word0, 28);
        arg4 = newblock(28u);
        store<U32>(arg4, 12, 0u);
        store<U32>(arg4, 0, 4429636u);
        store<U64>(arg4, 4, 0ull);
        arg1 = allocblock(64u);
        store<U32>(arg4, 24, arg1);
        store<U32>(arg4, 20, 64u);
        store<U8>(arg1, 0, 68u);
        store<U32>(arg4, 16, 1u);
        if (load<U32>(arg4, 12)) {
            store<U32>(arg4, 12, 0u);
        }
        store<U32>(arg1, 1, U32(__builtin_rotateleft32(value12, 17u)));
        store<U32>(arg4, 16, 5u);
        store<U8>(arg1, 5, arg5);
        store<U64>(arg4, 12, 25769803777ull);
        store<U8>(arg1, 5, (arg5 | (value10 << 1)));
        store<U32>(arg4, 12, 2u);
        scratch18 = load<U32>(value5, 1420);
        store<U32>(value5, 1420, (scratch18 + 1u));
        arg1 = load<U32>((value5 + 1412u), 0u);
        word0 = arg1;
        value17 = load<U32>(value5, 1408);
        value16 = value17 + 1u;
        word1 = value16;
        if (word0 < word1) {
            arg5 = arg1 ? (arg1 << 1) : 4u;
            do {
                arg1 = arg5;
                arg5 = arg1 << 1;
            } while (arg1 < value16);
            scratch15 = load<U32>((value5 + 1416u), 0u);
            value14 = allocblock((arg1 << 4));
            if (load<U32>(value5, 1408)) {
                value10 = 0u;
                do {
                    arg5 = value10 << 4;
                    value12 = value14 + arg5;
                    arg5 = arg5 + scratch15;
                    store<U32>(value12, 0, load<U32>(arg5, 0));
                    store<U32>(value12, 4, load<U32>(arg5, 4));
                    store<U32>(value12, 8, load<U32>(arg5, 8));
                    store<U64>(arg5, 4, 0ull);
                    store<U8>(value12, 12, U32(load<U8>(arg5, 12)));
                    indirect534(arg5);
                    ++value10;
                    word0 = value10;
                } while (word0 < load<U32>(value5, 1408));
            }
            freeblock(scratch15);
            store<U32>(value5, 1416, value14);
            store<U32>(value5, 1412, arg1);
        }
        arg1 = (load<U32>((value5 + 1416u), 0u)) + (value17 << 4);
        store<U32>(arg1, 4, (arg4 + 12u));
        store<U32>(arg1, 0, scratch18);
        store<U8>(arg1, 12, 1u);
        store<U32>(arg1, 8, arg4);
        store<U32>(value5, 1408, value16);
    }
    if (!load<U8>(value9, 139)) {
        if (!load<U32>(5319100u, 0)) goto done596;
        arg1 = load<U32>(5319104u, 0);
        word0 = arg1;
        if (!word0) goto done596;
        store<U32>(5319100u, 0, 0u);
        word0 = load<U32>(5319092u, 0);
        store<U8>(((fillmemory(word0, 128u, (arg1 + 8u))) + arg1), 0u, 255u);
        store<U32>(5319108u, 0, U32(U32(arg1 == 7u) ? 6u : (arg1 - (arg1 >> 3))));
        goto done596;
    }
    word0 = load<U32>(value8, 0);
    arg5 = load<U32>(word0, 28);
    word0 = arg5;
    if (word0 != load<U32>(5319112u, 0)) {
        if (!load<U32>(5319100u, 0)) goto done606;
        arg1 = load<U32>(5319104u, 0);
        word0 = arg1;
        if (!word0) goto done606;
        store<U32>(5319100u, 0, 0u);
        word0 = load<U32>(5319092u, 0);
        store<U8>(((fillmemory(word0, 128u, (arg1 + 8u))) + arg1), 0u, 255u);
        store<U32>(5319108u, 0, U32(U32(arg1 == 7u) ? 6u : (arg1 - (arg1 >> 3))));
        word0 = load<U32>(value8, 0);
        arg5 = load<U32>(word0, 28);
    done606:;
        store<U32>(5319112u, 0, arg5);
    }
    arg1 = load<U32>(5319096u, 0);
    arg5 = load<U32>(5319092u, 0);
    word0 = arg5;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        arg4 = arg5;
        goto done607;
    }
    arg4 = arg5;
    do {
        value46 = load<U64>(arg4, 0);
        wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value5 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        arg1 = arg1 + (value5 * 28u);
        arg4 = arg4 + value5;
        word0 = arg4;
    } while (S32(load<S8>(word0, 0)) < (-1));
done607:;
    value5 = arg5 + load<U32>(5319104u, 0);
    word0 = value5;
    if (word0 != arg4) {
        do {
            store<U8>(arg1, 20, 0u);
            arg1 = arg1 + 28u;
            arg5 = arg4 + 1u;
            if (S32(load<S8>(arg4, 1)) <= (-2)) {
                do {
                    value46 = load<U64>(arg5, 0);
                    wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    arg4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    arg1 = arg1 + (arg4 * 28u);
                    arg5 = arg4 + arg5;
                    word0 = arg5;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            arg4 = arg5;
            word1 = arg4;
        } while (value5 != word1);
    }
    arg1 = load<U32>(value19, 0);
    arg4 = load<U32>(arg1, 328);
    word0 = arg4;
    arg5 = load<U32>(arg1, 284);
    word1 = arg5;
    if (!(U32(arg4 < arg5) ? word0 : word1)) goto branch614;
    value23 = U32(U32(arg4 > arg5) ? (arg1 + 284u) : (arg1 + 328u));
    value10 = 0u;
repeat615:;
    word0 = load<U32>(value23, 8) + (value10 << 2);
    word0 = load<U32>(word0, 0);
    arg1 = load<U32>(word0, 0);
    store<U32>(scratch7, 928, 96u);
    arg4 = U32(load<U8>(arg1, 57));
    store<U8>(scratch7, 435, 0u);
    store<U16>(scratch7, 433, 0u);
    store<U8>(scratch7, 432, (arg4 & 96u));
    if ((comparebytes((scratch7 + 432u), (scratch7 + 928u), 4u))) goto done616;
    value27 = 200.0f;
    value16 = load<U32>(arg1, 84);
    value14 = load<U32>(value16, 0);
    word0 = value14;
    if ((U32(load<U8>(word0, 57)) & 2u)) goto done617;
    arg1 = load<U32>(value14, 100);
    if (arg1) {
        value27 = 150.0f;
        if ((U32(load<U8>(arg1, 14)) & 1u)) goto done617;
    }
    arg1 = load<U32>(value14, 72);
    word0 = arg1;
    if (!word0) goto done619;
    arg1 = load<U16>(arg1, 13);
    word0 = arg1;
    if ((word0 & 255u) != 55u) goto done619;
    value27 = 2000.0f;
    if (arg1 > 2047u) goto done617;
    value27 = F32((((arg1 >> 8) * 100u) + 200u));
    goto done617;
done619:;
    arg1 = load<U32>(value14, 88);
    word0 = arg1;
    if (!word0) goto done620;
    if ((U32(load<U8>(arg1, 12)) & 1u)) goto done620;
    if (load<U8>(arg1, 36)) goto done620;
    value27 = 25.0f;
    goto done617;
done620:;
    value27 = 200.0f;
    if (!(U32(load<U8>(value14, 59)) & 8u)) goto done616;
done617:;
    arg1 = load<U32>(value14, 76);
    if (arg1) {
        real0 = value27;
        if (!load<U8>(arg1, 32)) {
            real1 = load<F32>(arg1, 16);
            goto done622;
        }
        time_ms4 = clockms();
        real1 = load<F32>(arg1, 16);
        value26 = load<F32>(arg1, 20);
        decimal2 = (time_ms4 - load<F64>(arg1, 24)) / 120.0;
        maximum3 = __builtin_wasm_max_f64(decimal2, 0.0);
        real1 = F32((((F64((real1 - value26))) * __builtin_wasm_min_f64(maximum3, 1.0)) + F64(value26)));
    done622:;
        value27 = real0 + (real1 * load<F32>(arg1, 92));
    }
    arg1 = load<U32>(value14, 64);
    if (arg1) {
        if (!load<U8>(arg1, 12)) goto done616;
    }
    arg1 = load<U32>(value14, 28);
    value46 = (U64(((arg1 & 32767u) ^ (arg1 >> 15)))) * 3432918353ull;
    value47 = (value46 >> (32ull & 63)) ^ value46;
    value48 = (value47 & 127ull) * 72340172838076673ull;
    value9 = 0u;
    arg4 = load<U32>(5319096u, 0);
    value12 = load<U32>(5319092u, 0);
    arg5 = load<U32>(5319104u, 0);
    value5 = U32(value47);
    scratch15 = value5 >> 7;
    value8 = scratch15;
    word0 = value8;
repeat626:;
    scratch18 = arg5 & value8;
    value49 = load<U64>((value12 + scratch18), 0u);
    value46 = value49 ^ value48;
    value46 = ((value46 ^ 18446744073709551615ull) & (value46 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value46)) {
        do {
            value17 = ((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + scratch18) & arg5;
            value8 = arg4 + (value17 * 28u);
            word0 = value8;
            if (load<U32>(word0, 0) == arg1) goto done627;
            value46 = (value46 - 1ull) & value46;
            wide0 = value46;
        } while (wide0 != 0ull);
    }
    word0 = ((value49 & ((value49 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done625;
    value9 = value9 + 8u;
    value8 = value9 + scratch18;
    goto repeat626;
done627:;
    if (arg5 == value17) goto done625;
    store<F32>(value8, 12, value27);
    store<U8>(value8, 20, 1u);
    if (!load<U8>(value16, 352)) {
        mathusers452(value16);
    }
    value40 = load<F64>(value16, 360);
    store<F32>(value8, 8, F32(load<F64>(value16, 368)));
    store<F32>(value8, 4, F32(value40));
    goto done616;
done625:;
    if (!load<U8>(value16, 352)) {
        mathusers452(value16);
        arg1 = load<U32>(value14, 28);
        value46 = (U64(((arg1 & 32767u) ^ (arg1 >> 15)))) * 3432918353ull;
        value47 = (value46 >> (32ull & 63)) ^ value46;
        value48 = (value47 & 127ull) * 72340172838076673ull;
        value5 = U32(value47);
        scratch15 = value5 >> 7;
        value12 = load<U32>(5319092u, 0);
        arg5 = load<U32>(5319104u, 0);
        arg4 = load<U32>(5319096u, 0);
    }
    value26 = F32(load<F64>(value16, 368));
    value28 = F32(load<F64>(value16, 360));
    value9 = 0u;
repeat633:;
    value8 = arg5 & scratch15;
    value49 = load<U64>((value12 + value8), 0u);
    value46 = value49 ^ value48;
    value46 = ((value46 ^ 18446744073709551615ull) & (value46 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value46)) {
        do {
            value16 = ((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + value8) & arg5;
            word1 = value16;
            if ((load<U32>((arg4 + (word1 * 28u)), 0u)) == arg1) goto done634;
            value46 = (value46 - 1ull) & value46;
            wide0 = value46;
        } while (wide0 != 0ull);
    }
    word0 = ((value49 & ((value49 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value9 = value9 + 8u;
        scratch15 = value9 + value8;
        goto repeat633;
    done634:;
        if (value16 != 4294967295u) goto done616;
    }
    arg5 = 0u;
    scratch18 = clientmem::pushframe(16);
    value8 = load<U32>(5319092u, 0);
    value9 = load<U32>(5319104u, 0);
    arg4 = value9 & (value5 >> 7);
    value46 = load<U64>((value8 + arg4), 0u);
    value46 = (value46 & ((value46 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value46) {
        do {
            arg5 = arg5 + 8u;
            arg4 = (arg5 + arg4) & value9;
            value46 = load<U64>((value8 + arg4), 0u);
            value46 = (value46 & ((value46 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value46;
        } while (!wide0);
    }
    arg4 = ((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + arg4) & value9;
    arg5 = load<U32>(5319108u, 0);
    if (arg5) goto done639;
    arg5 = 0u;
    if (U32(load<U8>((arg4 + value8), 0u)) == 254u) goto done639;
    arg4 = load<U32>(5319104u, 0);
    word0 = arg4;
    if (!word0) {
        owners2382(1u);
        goto done640;
    }
    word0 = load<U32>(5319100u, 0);
    if (word0 <= U32(U32(arg4 == 7u) ? 3u : ((arg4 - (arg4 >> 3)) >> 1))) {
        value14 = 0u;
        scratch15 = stackptr - 32u;
        word0 = 5319108u;
        arg5 = load<U32>(5319092u, 0);
        value9 = load<U32>(5319104u, 0);
        value8 = arg5 + value9;
        value12 = value8 + 1u;
        word1 = value12;
        if (word1 != arg5) {
            arg4 = arg5;
            value16 = value9 - 7u;
            value17 = ((value16 >> 3) + 1u) & 3u;
            if (value17) {
                do {
                    value46 = load<U64>(arg4, 0) & 9259542123273814144ull;
                    store<U64>(arg4, 0, (((value46 >> (7ull & 63)) + (value46 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                    arg4 = arg4 + 8u;
                    ++value14;
                    word1 = value14;
                } while (word1 != value17);
            }
            if (value16 <= 23u) goto done645;
            do {
                value46 = load<U64>(arg4, 0) & 9259542123273814144ull;
                store<U64>(arg4, 0, (((value46 >> (7ull & 63)) + (value46 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value46 = load<U64>(arg4, 8) & 9259542123273814144ull;
                store<U64>(arg4, 8, (((value46 >> (7ull & 63)) + (value46 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value46 = load<U64>(arg4, 16) & 9259542123273814144ull;
                store<U64>(arg4, 16, (((value46 >> (7ull & 63)) + (value46 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value46 = load<U64>(arg4, 24) & 9259542123273814144ull;
                store<U64>(arg4, 24, (((value46 >> (7ull & 63)) + (value46 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                arg4 = arg4 + 32u;
                word1 = arg4;
            } while (word1 != value12);
        }
        value46 = load<U64>(arg5, 0);
        store<U8>(value8, 0, 255u);
        store<U64>(value8, 1, value46);
        if (!value9) {
            word1 = 0u;
            goto done643;
        done645:;
            value46 = load<U64>(arg5, 0);
            store<U8>(value8, 0, 255u);
            store<U64>(value8, 1, value46);
        }
        value17 = value9 & 7u;
        value16 = 0u;
        value20 = load<U32>(5319096u, 0);
        do {
            value21 = arg5 + value16;
            word1 = value21;
            if (U32(load<U8>(word1, 0)) != 254u) goto done651;
            value12 = value20 + (value16 * 28u);
            arg4 = load<U32>(value12, 0);
            value46 = (U64(((arg4 & 32767u) ^ (arg4 >> 15)))) * 3432918353ull;
            value24 = U32(((value46 >> (32ull & 63)) ^ value46));
            value8 = (value24 >> 7) & value9;
            arg4 = value8;
            word1 = arg4;
            value46 = load<U64>((arg5 + value8), 0u);
            value46 = (value46 & ((value46 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value46) {
                value14 = 0u;
                arg4 = value8;
                do {
                    value14 = value14 + 8u;
                    arg4 = (value14 + arg4) & value9;
                    value46 = load<U64>((arg5 + arg4), 0u);
                    value46 = (value46 & ((value46 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide1 = value46;
                } while (!wide1);
            }
            arg4 = ((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + arg4) & value9;
            word1 = arg4;
            if ((((word1 - value8) ^ (value16 - value8)) & value9) <= 7u) {
                arg4 = value24 & 127u;
                store<U8>(value21, 0, arg4);
                store<U8>((((value9 & (value16 - 8u)) + value17) + arg5), 1u, arg4);
                goto done651;
            }
            value8 = arg4 + arg5;
            value14 = U32(load<U8>(value8, 0));
            word1 = value8;
            value8 = value24 & 127u;
            store<U8>(word1, 0, value8);
            store<U8>((((value9 & (arg4 - 8u)) + value17) + arg5), 1u, value8);
            if (value14 == 128u) {
                arg4 = value20 + (arg4 * 28u);
                store<U64>(arg4, 0, load<U64>(value12, 0));
                store<U32>(arg4, 24, load<U32>(value12, 24));
                store<U64>(arg4, 16, load<U64>(value12, 16));
                store<U64>(arg4, 8, load<U64>(value12, 8));
                store<U8>(value21, 0, 128u);
                store<U8>((((value9 & (value16 - 8u)) + value17) + arg5), 1u, 128u);
                goto done651;
            }
            store<U32>(scratch15, 24, load<U32>(value12, 24));
            store<U64>(scratch15, 16, load<U64>(value12, 16));
            store<U64>(scratch15, 8, load<U64>(value12, 8));
            store<U64>(scratch15, 0, load<U64>(value12, 0));
            arg4 = value20 + (arg4 * 28u);
            store<U32>(value12, 24, load<U32>(arg4, 24));
            store<U64>(value12, 16, load<U64>(arg4, 16));
            store<U64>(value12, 8, load<U64>(arg4, 8));
            store<U64>(value12, 0, load<U64>(arg4, 0));
            store<U32>(arg4, 24, load<U32>(scratch15, 24));
            store<U64>(arg4, 16, load<U64>(scratch15, 16));
            store<U64>(arg4, 8, load<U64>(scratch15, 8));
            store<U64>(arg4, 0, load<U64>(scratch15, 0));
            --value16;
        done651:;
            ++value16;
            word1 = value16;
        } while (word1 != value9);
        word1 = U32(value9 == 7u) ? 6u : (value9 - (value9 >> 3));
    done643:;
        store<U32>(word0, 0, (word1 - load<U32>(5319100u, 0)));
        goto done640;
    }
    owners2382(((arg4 << 1) | 1u));
done640:;
    value8 = load<U32>(5319092u, 0);
    probehashslot((scratch18 + 8u), value8, load<U32>(5319104u, 0), value5);
    arg4 = load<U32>(scratch18, 8);
    arg5 = load<U32>(5319108u, 0);
done639:;
    store<U32>(5319100u, 0, (load<U32>(5319100u, 0) + 1u));
    store<U32>(5319108u, 0, U32(arg5 - U32(U32(load<U8>((arg4 + value8), 0u)) == 128u)));
    clientmem::popframe(scratch18, 16);
    arg5 = load<U32>(5319096u, 0) + (arg4 * 28u);
    store<F32>(arg5, 4, value28);
    store<U32>(arg5, 0, arg1);
    store<U32>(arg5, 24, 0u);
    store<U8>(arg5, 20, 1u);
    store<U32>(arg5, 16, 1065353216u);
    store<F32>(arg5, 12, value27);
    store<F32>(arg5, 8, value26);
    arg1 = load<U32>(5319092u, 0);
    arg5 = U32(value47) & 127u;
    store<U8>((arg4 + arg1), 0u, arg5);
    value5 = load<U32>(5319104u, 0);
    store<U8>((arg1 + ((value5 & (arg4 - 8u)) + (value5 & 7u))), 1u, arg5);
done616:;
    ++value10;
    word0 = value10;
    if (word0 < load<U32>(value23, 0)) goto repeat615;
branch614:;
    value41 = clockms();
    if (load<U8>(4648928u, 0)) {
        value40 = load<F64>(4648920u, 0);
        goto done656;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(scratch7, 144, 0u);
        arg1 = browserint(4614215u, 303300u, (scratch7 + 144u));
        store<U8>(4648913u, 0, 1u);
        arg5 = arg1 != 0u;
        store<U8>(4648912u, 0, arg5);
        goto done658;
    }
    arg5 = U32(load<U8>(4648912u, 0));
done658:;
    value40 = browserdouble(((arg5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value40);
done656:;
    value5 = load<U32>(5319092u, 0);
    arg5 = U32(load<S8>(value5, 0));
    decimal0 = values453(((value41 - value40) * 0.001), 6.283185307179586);
    value40 = trigcosine(decimal0);
    value10 = value5;
    arg4 = load<U32>(5319096u, 0);
    arg1 = arg4;
    word0 = arg1;
    if (S32(arg5) <= (-2)) {
        arg1 = arg4;
        do {
            value46 = load<U64>(value10, 0);
            wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value8 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            arg1 = arg1 + (value8 * 28u);
            value10 = value8 + value10;
            word0 = value10;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value12 = load<U32>(5319104u, 0);
    value8 = value5 + value12;
    word0 = value8;
    if (word0 != value10) {
        value26 = F32((((F64((F32(((value40 * -0.5) + 0.5))))) * 0.1) + 1.0));
        arg3 = expmone((F64(F32(arg3)) * -0.006321630939469577));
        minimum8 = __builtin_wasm_min_f64((-arg3), 1.0);
        value41 = U32(arg3 > 0.0) ? 0.0 : minimum8;
        do {
            word2 = load<U8>(arg1, 20);
            value42 = word2 ? 1.0 : 0.0;
            value40 = F64(load<F32>(arg1, 24));
            arg3 = ((value42 - value40) * value41) + value40;
            if (!U32(value41 > 0.0)) goto done665;
            if (arg3 != value40) goto done665;
            arg3 = nextfloat(value40, value42);
        done665:;
            value27 = F32(arg3);
            store<F32>(arg1, 24, value27);
            store<F32>(arg1, 16, (value26 * value27));
            arg1 = arg1 + 28u;
            arg5 = value10 + 1u;
            if (S32(load<S8>(value10, 1)) <= (-2)) {
                do {
                    value46 = load<U64>(arg5, 0);
                    wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value9 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    arg1 = arg1 + (value9 * 28u);
                    arg5 = arg5 + value9;
                    word0 = arg5;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value10 = arg5;
            word1 = value10;
        } while (value8 != word1);
        word0 = load<U8>(value5, 0);
        goto done663;
    }
    word0 = arg5;
done663:;
    if (S32(S8(word0)) > (-2)) {
        arg5 = value5;
        goto done662;
    }
    arg5 = value5;
    do {
        value46 = load<U64>(arg5, 0);
        wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        arg1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        arg4 = arg4 + (arg1 * 28u);
        arg5 = arg1 + arg5;
        word0 = arg5;
    } while (S32(load<S8>(word0, 0)) < (-1));
done662:;
    if (arg5 == value8) goto done596;
    value16 = value12 & 7u;
    do {
        if (load<U8>(arg4, 20)) goto done672;
        if (!U32(F64(load<F32>(arg4, 24)) < 0.001)) goto done672;
        arg4 = arg4 + 28u;
        arg1 = arg5 + 1u;
        if (S32(load<S8>(arg5, 1)) <= (-2)) {
            do {
                value46 = load<U64>(arg1, 0);
                wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value9 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                arg4 = arg4 + (value9 * 28u);
                arg1 = arg1 + value9;
                word0 = arg1;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
        value9 = 0u;
        store<U32>(5319100u, 0, (load<U32>(5319100u, 0) - 1u));
        value10 = 254u;
        scratch15 = arg5 - value5;
        value14 = (scratch15 - 8u) & value12;
        value46 = load<U64>((value5 + value14), 0u);
        value46 = (value46 & ((value46 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value46) goto done675;
        value47 = load<U64>(arg5, 0);
        value47 = (value47 & ((value47 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value47) goto done675;
        word2 = U32(U64(__builtin_clzg(value46, 64))) >> 3;
        value9 = (word2 + (U32(U64(__builtin_ctzg(value47, 64))) >> 3)) < 8u;
        value10 = value9 ? 4294967168u : 4294967294u;
    done675:;
        store<U8>((value5 + scratch15), 0u, value10);
        store<U8>(((value14 + value16) + value5), 1u, value10);
        store<U32>(5319108u, 0, (load<U32>(5319108u, 0) + value9));
        arg5 = arg1;
        goto done671;
    done672:;
        arg4 = arg4 + 28u;
        arg1 = U32(load<S8>(arg5, 1));
        ++arg5;
        if (S32(arg1) > (-2)) goto done671;
        do {
            value46 = load<U64>(arg5, 0);
            wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            arg1 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            arg4 = arg4 + (arg1 * 28u);
            arg5 = arg1 + arg5;
            word0 = arg5;
        } while (S32(load<S8>(word0, 0)) < (-1));
    done671:;
    } while (arg5 != value8);
done596:;
    if (!value22) goto done369;
    savecanvas(load<U32>(value11, 228));
    value20 = copymemory(((scratch7 + 432u) | 4u), value11, 184u);
    recordwriters797(value13, value11);
    arg3 = load<F64>(frame, 0);
    if (load<U8>(6245084u, 0)) {
        if (browserhooks1560()) goto done370;
    }
    if (load<U8>(5775561u, 0)) {
        arg5 = U32(load<U8>(5775560u, 0));
        goto done678;
    }
    store<U32>(scratch7, 128, 0u);
    arg1 = browserint(4626125u, 303300u, (scratch7 + 128u));
    store<U8>(5775561u, 0, 1u);
    arg5 = arg1 != 0u;
    store<U8>(5775560u, 0, arg5);
done678:;
    if ((arg5 & 255u)) goto done370;
    word0 = load<U8>(5775536u, 0);
    if (word0 | U32(S32(load<U32>(6568132u, 0)) > 0)) {
        if (!load<U8>(5775537u, 0)) goto done370;
    }
    if (load<U8>(6245084u, 0)) {
        if (!load<U8>(6245072u, 0)) goto done370;
    }
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) goto done370;
    word0 = load<U32>(arg1, 584);
    arg5 = load<U32>(word0, 0);
    word0 = arg5;
    if (!word0) goto done370;
    value27 = F32(arg3);
    arg1 = load<U32>(arg5, 12);
    word0 = arg1;
    if (!word0) {
        value26 = load<F32>(5324560u, 0);
        goto done682;
    }
    arg4 = load<U32>(arg1, 84);
    word0 = arg4;
    if (load<U8>(word0, 352)) {
        arg3 = load<F64>(arg4, 360);
        store<F64>(5324576u, 0, load<F64>(arg4, 368));
        store<F64>(5324568u, 0, arg3);
        value26 = load<F32>(5324560u, 0);
        goto done372;
    }
    mathusers452(arg4);
    arg1 = load<U32>(arg5, 12);
    arg3 = load<F64>(arg4, 360);
    store<F64>(5324576u, 0, load<F64>(arg4, 368));
    store<F64>(5324568u, 0, arg3);
    value26 = load<F32>(5324560u, 0);
    if (arg1) goto done372;
done682:;
    decimal0 = 0.0;
    goto done371;
done373:;
    browserhooks413();
    __builtin_trap();
done372:;
    word2 = load<U32>(arg1, 64);
    word2 = load<U8>(word2, 12);
    decimal0 = word2 ? 1.0 : 0.0;
done371:;
    value41 = decimal0;
    value40 = F64(value26);
    value42 = F64(value27);
    arg3 = expmone((value42 * -0.021400496636323946));
    minimum9 = __builtin_wasm_min_f64((-arg3), 1.0);
    value43 = U32(arg3 > 0.0) ? 0.0 : minimum9;
    arg3 = ((decimal0 - value40) * value43) + value40;
    if (!U32(value43 > 0.0)) goto done685;
    if (arg3 != value40) goto done685;
    arg3 = nextfloat(value40, value41);
done685:;
    store<F32>(5324560u, 0, F32(arg3));
    real0 = load<F32>(value13, 4);
    decimal1 = F64(F32(S32(load<U32>(5773976u, 0))));
    arg1 = load<U32>(value13, 20);
    real2 = load<F32>(value13, 12);
    arg4 = load<U32>(value13, 24);
    value26 = F32(S32(arg4)) / 1080.0f;
    value27 = F32(S32(arg1)) / 1920.0f;
    value26 = real2 * (U32(value26 > value27) ? value26 : value27);
    value43 = F64((real0 + ((F32((decimal1 + (F64(S32(arg1)) * -0.5)))) / value26)));
    arg3 = F64(load<F32>(5324584u, 0));
    value40 = expmone((value42 * -0.030649537425959442));
    minimum10 = __builtin_wasm_min_f64((-value40), 1.0);
    value40 = U32(value40 > 0.0) ? 0.0 : minimum10;
    value41 = ((value43 - arg3) * value40) + arg3;
    if (!U32(value40 > 0.0)) goto done686;
    if (arg3 != value41) goto done686;
    value41 = nextfloat(arg3, value43);
done686:;
    store<F32>(5324584u, 0, F32(value41));
    real0 = load<F32>(value13, 8);
    value42 = F64((real0 + ((F32((F64(F32(S32(load<U32>(5773980u, 0)))) + (F64(S32(arg4)) * -0.5)))) / value26)));
    arg3 = F64(load<F32>(5324588u, 0));
    value41 = ((value42 - arg3) * value40) + arg3;
    if (!U32(value40 > 0.0)) goto done687;
    if (arg3 != value41) goto done687;
    value41 = nextfloat(arg3, value42);
done687:;
    store<F32>(5324588u, 0, F32(value41));
    savecanvas(load<U32>(value11, 228));
    arg1 = copymemory(((scratch7 + 928u) | 4u), value11, 184u);
    arg3 = F64(load<F32>(5324560u, 0)) * 0.2;
    if (arg3 != 1.0) {
        arg3 = arg3 * load<F64>(value11, 168);
        minimum11 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum11;
        store<F64>(value11, 168, arg3);
        setopacity(load<U32>(value11, 228), F32(arg3));
    }
    if (load<U32>(value11, 52) != 1u) {
        store<U32>(value11, 52, 1u);
        setlinecap(load<U32>(value11, 228), 1u);
    }
    if (U32(load<U8>(value11, 56)) != 1u) {
        store<U8>(value11, 56, 1u);
        setlinejoin(load<U32>(value11, 228), 1u);
    }
    store<U32>(value11, 60, 1101004800u);
    setlinewidth(load<U32>(value11, 228), 20.0f);
    beginpath(load<U32>(value11, 228));
    value26 = load<F32>(5324560u, 0);
    minimum12 = __builtin_wasm_min_f64(F64(value26), 1.0);
    arg3 = U32(value26 < 0.0f) ? 0.0 : minimum12;
    value41 = (1.0 - arg3) * 0.0;
    value26 = F32((value41 + (arg3 * F64(load<F32>(5324588u, 0)))));
    value42 = F64(value26);
    value40 = load<F64>(5324576u, 0);
    value27 = F32((value41 + (arg3 * F64(load<F32>(5324584u, 0)))));
    value41 = F64(value27);
    arg3 = load<F64>(5324568u, 0);
    value28 = F32((recordreaders1249((value42 - value40), (value41 - arg3))));
    value41 = arg3 - value41;
    decimal1 = value41 * value41;
    value41 = value40 - value42;
    value41 = ((F64((F32((__builtin_sqrt((decimal1 + (value41 * value41)))))))) + -100.0) / 50.0;
    minimum13 = __builtin_wasm_min_f64(value41, 1.0);
    value41 = U32(value41 < 0.0) ? 0.0 : minimum13;
    if (value41 != 1.0) {
        arg3 = value41 * load<F64>(value11, 168);
        minimum14 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum14;
        store<F64>(value11, 168, arg3);
        setopacity(load<U32>(value11, 228), F32(arg3));
        value40 = load<F64>(5324576u, 0);
        arg3 = load<F64>(5324568u, 0);
    }
    applytransform(value11);
    value29 = sinef(value28);
    value30 = cosinef(value28);
    movepath(load<U32>(value11, 228), (F32((arg3 + (F64((value30 * 50.0f)))))), (F32((value40 + (F64((value29 * 50.0f)))))));
    applytransform(value11);
    linepath(load<U32>(value11, 228), value27, value26);
    value29 = load<F32>(5324560u, 0);
    applytransform(value11);
    arg3 = F64(value28);
    value28 = F32((arg3 + 2.5132741228718345));
    value30 = sinef(value28);
    value28 = cosinef(value28);
    linepath(load<U32>(value11, 228), ((value29 * (value28 * 50.0f)) + value27), ((value29 * (value30 * 50.0f)) + value26));
    applytransform(value11);
    linepath(load<U32>(value11, 228), value27, value26);
    value28 = load<F32>(5324560u, 0);
    applytransform(value11);
    value29 = F32((arg3 + -2.5132741228718345));
    value30 = sinef(value29);
    value29 = cosinef(value29);
    linepath(load<U32>(value11, 228), ((value28 * (value29 * 50.0f)) + value27), ((value28 * (value30 * 50.0f)) + value26));
    store<U8>(scratch7, 126, 51u);
    store<U8>(scratch7, 242, 51u);
    store<U16>(scratch7, 240, 13107u);
    store<U16>(scratch7, 124, 13107u);
    setstrokecolor(value11, (scratch7 + 124u));
    applytransform(value11);
    strokepath(load<U32>(value11, 228));
    arg1 = copymemory(value11, arg1, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done370:;
    store<U32>(scratch7, 428, value11);
    word0 = mapproperties((value22 + 24u));
    value22 = load<U8>(word0, 139);
    word0 = value22;
    if (!word0) {
        value16 = 0u;
        goto done692;
    }
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value16 = paths1072(value11);
    savecanvas(load<U32>(value16, 228));
    word0 = copymemory(((scratch7 + 240u) | 4u), value16, 184u);
    recordwriters797(value13, value16);
    store<U32>(scratch7, 428, value16);
done692:;
    arg1 = load<U32>(value19, 0);
    arg4 = load<U32>(arg1, 328);
    word0 = arg4;
    arg5 = load<U32>(arg1, 284);
    word1 = arg5;
    if (U32(arg4 < arg5) ? word0 : word1) {
        value5 = U32(U32(arg4 > arg5) ? (arg1 + 284u) : (arg1 + 328u));
        arg5 = 0u;
        do {
            word0 = load<U32>(value5, 8) + (arg5 << 2);
            word0 = load<U32>(word0, 0);
            arg1 = load<U32>(word0, 0);
            store<U32>(scratch7, 928, 96u);
            arg4 = U32(load<U8>(arg1, 57));
            store<U8>(scratch7, 859, 0u);
            store<U16>(scratch7, 857, 0u);
            store<U8>(scratch7, 856, (arg4 & 96u));
            if ((comparebytes((scratch7 + 856u), (scratch7 + 928u), 4u))) goto done697;
            value12 = load<U32>(arg1, 80);
            arg4 = load<U32>(value12, 0);
            word0 = arg4;
            if (U32(load<U8>(word0, 60)) & 4u) {
                if (load<U32>(arg4, 136)) goto done697;
            }
            word0 = load<U32>(arg1, 84);
            word0 = resolveparent(word0);
            if (word0 != load<U32>(scratch7, 624)) goto done697;
            arg1 = load<U32>(value13, 156);
            word0 = arg1;
            value8 = load<U32>(value13, 152);
            value9 = value8 + 1u;
            word1 = value9;
            if (word0 >= word1) {
                arg4 = load<U32>(value13, 160);
                goto done699;
            }
            arg4 = arg1 ? (arg1 << 1) : 16u;
            do {
                arg1 = arg4;
                arg4 = arg1 << 1;
            } while (arg1 < value9);
            value10 = load<U32>(value13, 160);
            arg4 = allocblock((arg1 << 2));
            copydest51 = copymemory(arg4, value10, (value8 << 2));
            freeblock(value10);
            store<U32>(value13, 160, copydest51);
            store<U32>(value13, 156, arg1);
        done699:;
            store<U32>((arg4 + (value8 << 2)), 0u, value12);
            store<U32>(value13, 152, value9);
        done697:;
            ++arg5;
            word0 = arg5;
        } while (word0 < load<U32>(value5, 0));
    }
    store<U32>(scratch7, 236, 0u);
    if (!load<U8>(5315596u, 0)) {
        store<U32>(5315588u, 0, 0u);
        store<U32>(5315584u, 0, 0u);
        store<U32>(5315592u, 0, 0u);
        store<U8>(5315596u, 0, 1u);
    }
    store<U32>(5315584u, 0, 0u);
    word0 = load<U32>(scratch7, 628);
    arg1 = load<U32>(word0, 12);
    word0 = arg1;
    if (!word0) goto done703;
    store<U32>(scratch7, 236, load<U32>(arg1, 80));
    arg1 = load<U32>(value19, 0);
    arg4 = load<U32>(arg1, 128);
    arg5 = load<U32>(arg1, 284);
    value8 = U32(arg4 < arg5) ? arg4 : arg5;
    word0 = value8;
    if (!word0) goto done703;
    value10 = U32(U32(arg4 > arg5) ? (arg1 + 284u) : (arg1 + 128u));
    arg5 = load<U32>(5315588u, 0);
    value9 = 0u;
    arg1 = 0u;
    do {
        word0 = load<U32>(value10, 8) + (arg1 << 2);
        word0 = load<U32>(word0, 0);
        arg4 = load<U32>(word0, 0);
        store<U32>(scratch7, 928, 36u);
        value5 = U32(load<U8>(arg4, 57));
        store<U8>(scratch7, 859, 0u);
        store<U16>(scratch7, 857, 0u);
        store<U8>(scratch7, 856, (value5 & 36u));
        if ((comparebytes((scratch7 + 856u), (scratch7 + 928u), 4u))) goto done705;
        word0 = load<U32>(scratch7, 628);
        word0 = load<U32>(word0, 12);
        word1 = load<U32>(arg4, 72);
        arg4 = load<U32>(word1, 0);
        word1 = S32((U32(load<U8>(arg4, 60)) << 29)) >> (31 & 31);
        if (word0 != (word1 & load<U32>(arg4, 148))) goto done705;
        value12 = load<U32>(arg4, 80);
        word0 = value12;
        if (!word0) goto done705;
        value5 = value9 + 1u;
        word0 = value5;
        if (word0 <= arg5) {
            arg4 = load<U32>(5315592u, 0);
            goto done706;
        }
        arg4 = arg5 ? (arg5 << 1) : 16u;
        do {
            arg5 = arg4;
            arg4 = arg5 << 1;
        } while (arg5 < value5);
        value8 = load<U32>(5315592u, 0);
        arg4 = allocblock((arg5 << 2));
        copydest52 = copymemory(arg4, value8, (value9 << 2));
        freeblock(value8);
        store<U32>(5315592u, 0, copydest52);
        store<U32>(5315588u, 0, arg5);
        value8 = load<U32>(value10, 0);
    done706:;
        store<U32>((arg4 + (value9 << 2)), 0u, value12);
        store<U32>(5315584u, 0, value5);
        value9 = value5;
    done705:;
        ++arg1;
        word0 = arg1;
    } while (word0 < value8);
done703:;
    store<U32>(scratch7, 232, (scratch7 + 236u));
    arg4 = load<U32>(value13, 160);
    arg5 = load<U32>(value13, 152);
    value5 = arg5 << 2;
    value8 = arg4 + value5;
    store<U32>(scratch7, 928, (scratch7 + 232u));
    arg1 = 0u;
    word0 = arg4;
    word1 = value8;
    word2 = scratch7 + 928u;
    if (value5 >= 5u) {
        do {
            ++arg1;
            arg4 = U32(arg5 > 3u);
            arg5 = arg5 >> 1;
        } while (arg4);
        word3 = arg1 << 1;
        goto done709;
    }
    word3 = 0u;
done709:;
    recordwriters1559(word0, word1, word2, word3);
    word0 = load<U8>(5774226u, 0);
    if (!(word0 | U32(load<U8>(5774230u, 0)))) goto done712;
    arg1 = load<U32>(5438096u, 0);
    word0 = arg1;
    if (word0 == 5981240u) goto done712;
    word1 = load<U32>(value19, 0);
    arg4 = load<U32>(word1, 1388);
    word1 = arg4;
    if (arg1 == (word1 + 25376u)) goto done712;
    if (arg1 == (arg4 + 26208u)) goto done712;
    if (arg1 == 5982024u) goto done712;
    if (arg1 == 5982680u) goto done712;
    if ((U32(load<U8>(5984005u, 0)) & 1u)) goto done712;
    if (arg1) {
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 12);
        if (reinterpret_cast<U32(*)(U32)>(word1)(arg1)) goto done712;
    }
    value10 = load<U32>(value13, 160);
    word0 = 0u;
    arg1 = load<U32>(value13, 152);
    word1 = arg1;
    if (!word1) goto done711;
    value5 = value10 + (arg1 << 2);
    do {
        word0 = load<U32>(value10, 0);
        word0 = load<U32>(word0, 0);
        arg5 = load<U32>(word0, 72);
        word0 = arg5;
        if (!word0) goto done715;
        arg1 = load<U32>(scratch7, 428);
        value8 = load<U32>(arg5, 0);
        arg4 = load<U32>(value8, 84);
        word0 = arg4;
        if (!load<U8>(word0, 352)) {
            mathusers452(arg4);
            value8 = load<U32>(arg5, 0);
        }
        value40 = load<F64>(arg4, 368);
        value41 = load<F64>(arg4, 360);
        arg4 = load<U32>(value8, 64);
        if (arg4) {
            word0 = U32(load<U8>(arg4, 12)) != 0u;
            goto done717;
        }
        word0 = 1u;
    done717:;
        value9 = word0;
        arg4 = load<U32>(value8, 76);
        if (arg4) {
            if (!load<U8>(arg4, 32)) {
                real0 = load<F32>(arg4, 16);
                goto done719;
            }
            arg3 = clockms();
            real0 = load<F32>(arg4, 16);
            value26 = load<F32>(arg4, 20);
            decimal1 = (arg3 - load<F64>(arg4, 24)) / 120.0;
            maximum4 = __builtin_wasm_max_f64(decimal1, 0.0);
            real0 = F32((((F64((real0 - value26))) * __builtin_wasm_min_f64(maximum4, 1.0)) + F64(value26)));
        done719:;
            real0 = (real0 * load<F32>(arg4, 92)) + 10.0f;
            goto done718;
        }
        real0 = 2e+01f;
    done718:;
        value26 = real0;
        if (!value9) goto done715;
        arg3 = load<F64>(arg1, 168);
        value42 = arg3 * 0.3;
        minimum15 = __builtin_wasm_min_f64(value42, 1.0);
        value42 = U32(value42 < 0.0) ? 0.0 : minimum15;
        store<F64>(arg1, 168, value42);
        setopacity(load<U32>(arg1, 228), F32(value42));
        beginpath(load<U32>(arg1, 228));
        applytransform(arg1);
        arcpath(load<U32>(arg1, 228), F32(value41), F32(value40), value26, 0.0f, 6.2831854820251465f, 0u);
        arg4 = U32(load<U8>(arg5, 14)) * 3u;
        store<U8>(scratch7, 122, U32(load<U8>((arg4 + 4423010u), 0u)));
        store<U16>(scratch7, 120, U32(load<U16>((arg4 + 4423008u), 0u)));
        setfillcolor(arg1, (scratch7 + 120u));
        fillpath(load<U32>(arg1, 228));
        minimum16 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum16;
        store<F64>(arg1, 168, arg3);
        setopacity(load<U32>(arg1, 228), F32(arg3));
    done715:;
        value10 = value10 + 4u;
        word0 = value10;
    } while (word0 != value5);
    value10 = load<U32>(value13, 160);
    word0 = 0u;
    arg1 = load<U32>(value13, 152);
    word1 = arg1;
    if (!word1) goto done711;
    value9 = value10 + (arg1 << 2);
    value47 = (U64((scratch7 + 928u))) | 4294967296ull;
    do {
        word0 = load<U32>(value10, 0);
        word0 = load<U32>(word0, 0);
        arg1 = load<U32>(word0, 72);
        word0 = arg1;
        if (!word0) goto done722;
        arg5 = load<U32>(scratch7, 428);
        arg4 = load<U32>(arg1, 0);
        value5 = load<U32>(arg4, 84);
        word0 = value5;
        if (!load<U8>(word0, 352)) {
            mathusers452(value5);
            arg4 = load<U32>(arg1, 0);
        }
        arg3 = load<F64>(value5, 368);
        value40 = load<F64>(value5, 360);
        value5 = load<U32>(arg4, 64);
        if (value5) {
            word0 = U32(load<U8>(value5, 12)) != 0u;
            goto done724;
        }
        word0 = 1u;
    done724:;
        value5 = word0;
        arg4 = load<U32>(arg4, 76);
        if (arg4) {
            if (!load<U8>(arg4, 32)) {
                real0 = load<F32>(arg4, 16);
                goto done726;
            }
            time_ms5 = clockms();
            real0 = load<F32>(arg4, 16);
            value26 = load<F32>(arg4, 20);
            decimal1 = (time_ms5 - load<F64>(arg4, 24)) / 120.0;
            maximum5 = __builtin_wasm_max_f64(decimal1, 0.0);
            real0 = F32((((F64((real0 - value26))) * __builtin_wasm_min_f64(maximum5, 1.0)) + F64(value26)));
        done726:;
            decimal0 = F64((real0 * load<F32>(arg4, 92)));
            goto done725;
        }
        decimal0 = 10.0;
    done725:;
        value41 = decimal0;
        if (!value5) goto done722;
        if (!load<U8>(arg1, 724)) {
            if (load<U8>(6263076u, 0)) {
                arg4 = load<U32>(6263072u, 0);
                goto done729;
            }
            buffers386((scratch7 + 928u), 64424872964ull);
            word0 = 6263072u;
            if (!load<U8>(scratch7, 932)) {
                store<U32>(scratch7, 116, 363524u);
                store<U32>(scratch7, 112, 15u);
                recordwriters381(376503u, (scratch7 + 112u));
                word1 = 0u;
                goto done731;
            }
            word1 = load<U32>(scratch7, 928);
        done731:;
            arg4 = word1;
            store<U32>(word0, 0, word1);
            store<U8>(6263076u, 0, 1u);
        done729:;
            value5 = U32(load<U16>(arg1, 13));
            store<U8>(scratch7, 936, 15u);
            store<U16>(scratch7, 928, value5);
            formatlabel((scratch7 + 856u), arg4, value47, 1u);
            arg4 = (U32(load<U8>(arg1, 14)) * 3u) + 4423008u;
            if (load<U8>(arg1, 724)) {
                textview{arg1, 696}.release();
                store<U8>(arg1, 724, 0u);
            }
            value46 = load<U64>(scratch7, 856);
            store<U8>(scratch7, 826, U32(load<U8>(arg4, 2)));
            store<U16>(scratch7, 824, U32(load<U16>(arg4, 0)));
            store<U8>(arg1, 692, 0u);
            store<U8>(arg1, 684, 0u);
            store<U8>(arg1, 680, 0u);
            store<U8>(arg1, 676, 0u);
            value48 = value46 >> (32ull & 63);
            arg4 = U32(value48);
            word0 = arg4;
            if (word0 >= 4294967280u) goto done368;
            if (arg4 >= 11u) {
                value5 = (arg4 + 16u) & 4294967280u;
                value8 = newblock(value5);
                store<U32>(arg1, 704, (value5 | 2147483648u));
                store<U32>(arg1, 696, value8);
                store<U32>(arg1, 700, arg4);
                goto done736;
            }
            value8 = arg1 + 696u;
            store<U8>(arg1, 707, value48);
            if (arg4) {
            done736:;
                word0 = copymemory(value8, U32(value46), arg4);
            }
            store<U8>((arg4 + value8), 0u, 0u);
            store<U8>(arg1, 710, U32(load<U8>(scratch7, 826)));
            store<U16>(arg1, 708, U32(load<U16>(scratch7, 824)));
            store<U64>(arg1, 716, 4701758012014314127ull);
            store<U8>(arg1, 713, 0u);
            store<U16>(arg1, 711, 0u);
            store<U8>(arg1, 724, 1u);
        }
        arg4 = arg1 + 676u;
        value31 = paths389(arg4);
        value32 = load<F32>(arg1, 716);
        value26 = load<F32>(arg1, 720);
        store<U64>(scratch7, 944, load<U64>(arg5, 16));
        store<U64>(scratch7, 936, load<U64>(arg5, 8));
        store<U64>(scratch7, 928, load<U64>(arg5, 0));
        store<U8>(arg5, 48, 1u);
        value33 = load<F32>(arg5, 16);
        value29 = value33 * 0.0f;
        value27 = load<F32>(arg5, 0);
        value28 = load<F32>(arg5, 8);
        store<F32>(arg5, 0, (value29 + (value27 + (value28 * 0.0f))));
        store<F32>(arg5, 8, (value29 + (value28 + (value27 * 0.0f))));
        value34 = load<F32>(arg5, 20);
        value35 = value34 * 0.0f;
        value29 = load<F32>(arg5, 4);
        value30 = load<F32>(arg5, 12);
        store<F32>(arg5, 4, (value35 + (value29 + (value30 * 0.0f))));
        store<F32>(arg5, 12, (value35 + (value30 + (value29 * 0.0f))));
        real0 = value28;
        value28 = F32(((F64((F32(((arg3 + value41) + 12.0))))) + ((F64((F32((F64(value26) * -1.4))))) * 0.5)));
        value35 = real0 * value28;
        word0 = arg5;
        real1 = value33;
        real2 = value27;
        decimal3 = F64(F32(value40));
        real4 = value31;
        value26 = value26 * value32;
        value26 = value26 + value26;
        real5 = value26;
        if (__builtin_fabsf(real5) < 2147483648.0f) {
            word5 = __builtin_wasm_trunc_s_i32_f32(value26);
            goto done738;
        }
        word5 = 2147483648u;
    done738:;
        value26 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
        store<F32>(word0, 16, (real1 + ((real2 * value26) + value35)));
        store<F32>(arg5, 20, (value34 + ((value29 * value26) + (value30 * value28))));
        paths401(arg4, arg5);
        store<U64>(arg5, 16, load<U64>(scratch7, 944));
        store<U64>(arg5, 8, load<U64>(scratch7, 936));
        store<U64>(arg5, 0, load<U64>(scratch7, 928));
        store<U8>(arg5, 48, 1u);
    done722:;
        value10 = value10 + 4u;
        word0 = value10;
    } while (word0 != value9);
done712:;
    value10 = load<U32>(value13, 160);
    word0 = 0u;
    arg1 = load<U32>(value13, 152);
    word1 = arg1;
    if (!word1) goto done711;
    value12 = value10 + (arg1 << 2);
repeat740:;
    word0 = load<U32>(value10, 0);
    word0 = load<U32>(word0, 0);
    value9 = load<U32>(word0, 72);
    word0 = value9;
    if (!word0) goto done741;
    arg3 = load<F64>(frame, 0);
    arg1 = load<U32>(scratch7, 428);
    arg5 = load<U32>(value9, 0);
    value5 = load<U32>(arg5, 76);
    arg4 = load<U32>(arg5, 84);
    word0 = arg4;
    if (!load<U8>(word0, 352)) {
        mathusers452(arg4);
        arg5 = load<U32>(value9, 0);
    }
    value40 = load<F64>(arg4, 368);
    value41 = load<F64>(arg4, 360);
    arg4 = load<U32>(arg5, 64);
    if (arg4) {
        word0 = U32(load<U8>(arg4, 12)) != 0u;
        goto done743;
    }
    word0 = 1u;
done743:;
    arg4 = word0;
    value8 = load<U8>(value9, 14);
    word0 = value8;
    if (word0 < 8u) goto done741;
    value26 = F32(arg3);
    value27 = load<F32>(value9, 28) - value26;
    store<F32>(value9, 28, value27);
    if (!U32(value27 <= 0.0f)) goto done744;
    if (arg4) {
        scratch15 = value9 + 36u;
        do {
            arg5 = load<U8>(value9, 32);
            word0 = arg5;
            if (word0 > 31u) goto done744;
            store<F32>(value9, 28, (value27 + 50.0f));
            arg4 = scratch15 + (arg5 * 20u);
            store<U64>(arg4, 0, 0ull);
            store<U32>(arg4, 16, 0u);
            store<U64>(arg4, 8, 0ull);
            store<U8>(value9, 32, (arg5 + 1u));
            value27 = owners425(0.0f, 6.2831854820251465f);
            arg5 = U32(load<U8>(value5, 32));
            value28 = sinef(value27);
            word0 = arg4;
            decimal1 = value41;
            value27 = cosinef(value27);
            real2 = value27;
            if (arg5) {
                arg3 = clockms();
                real3 = load<F32>(value5, 16);
                value29 = load<F32>(value5, 20);
                decimal4 = (arg3 - load<F64>(value5, 24)) / 120.0;
                maximum6 = __builtin_wasm_max_f64(decimal4, 0.0);
                real3 = F32((((F64((real3 - value29))) * __builtin_wasm_min_f64(maximum6, 1.0)) + F64(value29)));
                goto done747;
            }
            real3 = load<F32>(value5, 16);
        done747:;
            value29 = real3 * load<F32>(value5, 92);
            store<F32>(word0, 0, (F32((decimal1 + (F64((real2 * value29)))))));
            store<U32>(arg4, 16, 1065353216u);
            store<F32>(arg4, 12, (value28 * 70.0f));
            store<F32>(arg4, 8, (value27 * 70.0f));
            store<F32>(arg4, 4, (F32((value40 + (F64((value28 * value29)))))));
            value27 = load<F32>(value9, 28);
            real0 = value27;
        } while (real0 <= 0.0f);
        goto done744;
    }
    if (U32(load<U8>(value9, 32)) > 31u) goto done744;
    do {
        value27 = value27 + 50.0f;
        real0 = value27;
    } while (real0 <= 0.0f);
    store<F32>(value9, 28, value27);
done744:;
    if (value27 < 0.0f) {
        store<U32>(value9, 28, 0u);
    }
    arg4 = U32(value8 == 8u) ? 4294967295u : 0u;
    store<U8>(scratch7, 110, arg4);
    store<U8>(scratch7, 929, arg4);
    store<U8>(scratch7, 928, arg4);
    store<U8>(scratch7, 930, arg4);
    store<U16>(scratch7, 108, U32(load<U16>(scratch7, 928)));
    setfillcolor(arg1, (scratch7 + 108u));
    arg4 = value9 + 36u;
    value8 = arg4;
    word0 = value8;
    arg5 = load<U8>(value9, 32);
    word0 = arg5;
    if (!word0) goto done751;
    value5 = arg4 + (arg5 * 20u);
    value27 = F32((expmone((F64(value26) * -0.006321630939469577))));
    minimum17 = __builtin_wasm_min_f64(F64((-value27)), 1.0);
    value42 = U32(value27 > 0.0f) ? 0.0 : minimum17;
    value26 = value26 / 1000.0f;
    arg5 = arg4;
    do {
        arg3 = F64(load<F32>(arg5, 16));
        value41 = ((0.0 - arg3) * value42) + arg3;
        value40 = load<F64>(arg1, 168);
        if (!U32(value42 > 0.0)) goto done753;
        if (arg3 != value41) goto done753;
        value41 = nextfloat(arg3, 0.0);
    done753:;
        value27 = F32(value41);
        store<F32>(arg5, 16, value27);
        if (value27 != 1.0f) {
            arg3 = value40 * F64(value27);
            minimum18 = __builtin_wasm_min_f64(arg3, 1.0);
            arg3 = U32(arg3 < 0.0) ? 0.0 : minimum18;
            store<F64>(arg1, 168, arg3);
            setopacity(load<U32>(arg1, 228), F32(arg3));
        }
        real1 = load<F32>(arg5, 8) * value26;
        store<F32>(arg5, 0, (real1 + load<F32>(arg5, 0)));
        real1 = load<F32>(arg5, 12) * value26;
        store<F32>(arg5, 4, (real1 + load<F32>(arg5, 4)));
        beginpath(load<U32>(arg1, 228));
        value27 = load<F32>(arg5, 4);
        value28 = load<F32>(arg5, 0);
        applytransform(arg1);
        arcpath(load<U32>(arg1, 228), value28, value27, 3.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg1, 228));
        minimum19 = __builtin_wasm_min_f64(value40, 1.0);
        arg3 = U32(value40 < 0.0) ? 0.0 : minimum19;
        store<F64>(arg1, 168, arg3);
        setopacity(load<U32>(arg1, 228), F32(arg3));
        arg5 = arg5 + 20u;
        word0 = arg5;
    } while (word0 != value5);
    arg1 = load<U8>(value9, 32);
    value5 = arg4 + (arg1 * 20u);
    arg5 = arg4;
    if (!arg1) goto done755;
    do {
        if (F64(load<F32>(arg5, 16)) <= 0.001) goto done755;
        arg5 = arg5 + 20u;
        word0 = arg5;
    } while (word0 != value5);
    value8 = value5;
    goto done751;
done755:;
    if (arg5 == value5) {
        value8 = arg5;
        goto done751;
    }
    value8 = arg5;
    arg1 = arg5 + 20u;
    word0 = arg1;
    if (word0 == value5) goto done751;
    do {
        if (!U32(F64(load<F32>(arg5, 36)) <= 0.001)) {
            store<U64>(value8, 0, load<U64>(arg1, 0));
            store<U32>(value8, 16, load<U32>(arg1, 16));
            store<U64>(value8, 8, load<U64>(arg1, 8));
            value8 = value8 + 20u;
        }
        arg5 = arg1;
        arg1 = arg5 + 20u;
        word0 = arg1;
    } while (word0 != value5);
done751:;
    store<U8>(value9, 32, (sdiv<S32>((value8 - arg4), 20u)));
done741:;
    value10 = value10 + 4u;
    word0 = value10;
    if (word0 != value12) goto repeat740;
    value10 = load<U32>(value13, 160);
    word0 = load<U32>(value13, 152);
done711:;
    arg1 = word0;
    store<U32>(scratch7, 216, value13);
    store<U32>(scratch7, 212, frame);
    store<U32>(scratch7, 224, (scratch7 + 624u));
    store<U32>(scratch7, 220, (scratch7 + 628u));
    store<U32>(scratch7, 208, (scratch7 + 428u));
    arg5 = 0u;
    if (arg1) {
        value8 = value10 + (arg1 << 2);
        do {
            value5 = load<U32>(value10, 0);
            arg1 = load<U32>(value5, 0);
            arg4 = load<U32>(arg1, 96);
            if (arg4) {
                word0 = 5u;
                if ((U32(load<U8>(arg4, 12)) & 8u)) goto done763;
            }
            word0 = load<U8>(value5, 12);
        done763:;
            arg4 = word0;
            value9 = word0 & 255u;
            word0 = value9;
            if (word0 > (arg5 & 255u)) {
                do {
                    ++arg5;
                    arg1 = arg5 & 255u;
                    worldlayers2409((scratch7 + 208u), arg1);
                } while (arg1 < value9);
                arg5 = arg4;
                arg1 = load<U32>(value5, 0);
            }
            word1 = load<U32>(scratch7, 428);
            drawworldentity(value13, word1, arg1, F32(load<F64>(frame, 0)));
            value10 = value10 + 4u;
            word0 = value10;
        } while (word0 != value8);
        if ((arg5 & 255u) >= 18u) goto done760;
    }
    do {
        arg1 = arg5 + 1u;
        worldlayers2409((scratch7 + 208u), (arg1 & 255u));
        arg4 = arg5 & 255u;
        arg5 = arg1;
    } while (arg4 < 17u);
done760:;
    value8 = load<U32>(scratch7, 428);
    savecanvas(load<U32>(value8, 228));
    value9 = copymemory(((scratch7 + 928u) | 4u), value8, 184u);
    arg1 = load<U32>(value13, 172);
    arg4 = load<U32>(value13, 164);
    word0 = arg4;
    if (!word0) goto done768;
    value5 = arg1 + (arg4 * 440u);
    do {
        arg4 = load<U32>(scratch7, 428);
        arg3 = load<F64>(arg4, 168);
        time_ms6 = clockms();
        value26 = F32(((time_ms6 - load<F64>(arg1, 0)) / 500.0));
        real1 = 1.0f - __builtin_wasm_min_f32(value26, 1.0f);
        value26 = U32(value26 < 0.0f) ? 1.0f : real1;
        real0 = value26;
        if (real0 != 1.0f) {
            arg5 = load<U32>(scratch7, 428);
            value40 = load<F64>(arg5, 168) * F64(value26);
            minimum20 = __builtin_wasm_min_f64(value40, 1.0);
            value40 = U32(value40 < 0.0) ? 0.0 : minimum20;
            store<F64>(arg5, 168, value40);
            setopacity(load<U32>(arg5, 228), F32(value40));
        }
        store<U8>(scratch7, 106, 255u);
        store<U16>(scratch7, 200, 65535u);
        store<U8>(scratch7, 202, 255u);
        store<U16>(scratch7, 104, 65535u);
        setfillcolor(load<U32>(scratch7, 428), (scratch7 + 104u));
        arg5 = load<U32>(scratch7, 428);
        value10 = owners382((arg1 + 8u));
        word0 = value10;
        if (load<U32>(word0, 0) != 4294967295u) {
            applytransform(arg5);
            word0 = load<U32>(arg5, 228);
            word1 = load<U32>(value10, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(arg1, 396)));
        }
        minimum21 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum21;
        store<F64>(arg4, 168, arg3);
        setopacity(load<U32>(arg4, 228), F32(arg3));
        arg1 = arg1 + 440u;
        word0 = arg1;
    } while (word0 != value5);
    arg5 = load<U32>(value13, 172);
    arg1 = load<U32>(value13, 164);
    value5 = arg5 + (arg1 * 440u);
    if (!arg1) goto done772;
    do {
        time_ms7 = clockms();
        value26 = F32(((time_ms7 - load<F64>(arg5, 0)) / 500.0));
        real1 = 1.0f - __builtin_wasm_min_f32(value26, 1.0f);
        if ((U32(value26 < 0.0f) ? 1.0f : real1) <= 0.0f) goto done772;
        arg5 = arg5 + 440u;
        word0 = arg5;
    } while (word0 != value5);
    arg1 = value5;
    goto done768;
done772:;
    if (arg5 == value5) {
        arg1 = arg5;
        goto done768;
    }
    arg4 = arg5 + 440u;
    word1 = arg4;
    if (value5 == word1) {
        arg1 = arg5;
        goto done768;
    }
    arg1 = arg5;
    do {
        time_ms8 = clockms();
        arg3 = load<F64>(arg5, 440);
        value26 = F32(((time_ms8 - arg3) / 500.0));
        real1 = 1.0f - __builtin_wasm_min_f32(value26, 1.0f);
        if (!U32((U32(value26 < 0.0f) ? 1.0f : real1) <= 0.0f)) {
            store<F64>(arg1, 0, arg3);
            word0 = owners516((arg1 + 8u), (arg5 + 448u));
            arg1 = arg1 + 440u;
        }
        arg5 = arg4;
        arg4 = arg5 + 440u;
        word0 = arg4;
    } while (word0 != value5);
done768:;
    value5 = load<U32>(value13, 172);
    value10 = value5 + (load<U32>(value13, 164) * 440u);
    word1 = value10;
    if (arg1 != word1) {
        arg5 = arg1;
        do {
            if (!load<U8>(arg5, 432)) goto done780;
            arg4 = load<U32>(arg5, 428);
            word0 = arg4;
            if (word0 == 4294967295u) goto done780;
            releasepathid(arg4);
            store<U32>(arg5, 428, 4294967295u);
        done780:;
            if (!load<U8>(arg5, 424)) goto done781;
            arg4 = load<U32>(arg5, 416);
            word0 = arg4;
            if (!word0) goto done781;
            value12 = load<U32>(arg4, 0);
            store<U32>(arg4, 0, (value12 - 1u));
            if (value12 != 1u) goto done781;
            indirect371((arg4 + 4u));
            freeblock(arg4);
        done781:;
            if (!(U32(load<U8>(arg5, 392)) & 1u)) goto done782;
            arg4 = load<U32>(arg5, 384);
            word0 = arg4;
            if (!word0) goto done782;
            freeblock(arg4);
        done782:;
            if (!(U32(load<U8>(arg5, 316)) & 1u)) goto done783;
            arg4 = load<U32>(arg5, 308);
            word0 = arg4;
            if (!word0) goto done783;
            freeblock(arg4);
        done783:;
            if (!(U32(load<U8>(arg5, 272)) & 1u)) goto done784;
            arg4 = load<U32>(arg5, 264);
            word0 = arg4;
            if (!word0) goto done784;
            freeblock(arg4);
        done784:;
            arg5 = arg5 + 440u;
            word0 = arg5;
        } while (word0 != value10);
    }
    store<U32>(value13, 164, (sdiv<S32>((arg1 - value5), 440u)));
    arg1 = copymemory(value8, value9, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    arg1 = load<U32>(value13, 152);
    if (!arg1) goto branch785;
    arg5 = load<U32>(value13, 160);
    value23 = arg5 + (arg1 << 2);
repeat786:;
    word0 = load<U32>(arg5, 0);
    word0 = load<U32>(word0, 0);
    value10 = load<U32>(word0, 68);
    word0 = value10;
    if (!word0) goto done787;
    arg4 = load<U32>(value10, 0);
    word0 = load<U32>(arg4, 64);
    if (load<U8>(word0, 12)) goto done787;
    value5 = load<U32>(arg4, 0);
    word0 = value5;
    if (!load<U32>(word0, 576)) goto done787;
    word0 = load<U32>(value5, 584);
    scratch18 = load<U32>(word0, 0);
    word0 = scratch18;
    if (!word0) goto done787;
    if (arg4 == load<U32>(scratch18, 12)) goto done787;
    word0 = load<U32>(arg4, 80);
    if ((U32(load<U8>(word0, 13)) & 1u)) goto done787;
    arg1 = load<U32>(scratch7, 428);
    if (!load<U32>(value5, 1028)) goto done790;
    word0 = load<U32>((value5 + 1036u), 0u);
    value8 = load<U32>(word0, 0);
    word0 = value8;
    if (!word0) goto done790;
    word0 = 0u;
    if (!(U32(load<U8>(arg4, 58)) & 64u)) goto done789;
    value12 = load<U32>(arg4, 28);
    value46 = (U64(((value12 & 32767u) ^ (value12 >> 15)))) * 3432918353ull;
    value46 = (value46 >> (32ull & 63)) ^ value46;
    value47 = (value46 & 127ull) * 72340172838076673ull;
    value9 = U32(value46) >> 7;
    value17 = load<U32>(value5, 668);
    value14 = load<U32>(value5, 676);
    value21 = load<U32>(value5, 664);
    scratch15 = 0u;
repeat791:;
    value9 = value9 & value14;
    value46 = (load<U64>((value21 + value9), 0u)) ^ value47;
    value46 = ((value46 ^ 18446744073709551615ull) & (value46 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value46)) {
        do {
            value24 = value17 + ((((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + value9) & value14) << 3);
            word0 = value24;
            if (load<U32>(word0, 0) == value12) goto done792;
            value46 = (value46 - 1ull) & value46;
            wide0 = value46;
        } while (wide0 != 0ull);
    }
    scratch15 = scratch15 + 8u;
    value9 = scratch15 + value9;
    goto repeat791;
done792:;
    value9 = load<U32>(value24, 4);
    word0 = value9;
    if (!word0) goto done790;
    word0 = 0u;
    word1 = load<U32>(value9, 28);
    value12 = load<U8>(value9, 35);
    scratch15 = S32((value12 << 24)) >> (24 & 31);
    value14 = U32(S32(scratch15) < 0) ? word1 : value12;
    word1 = value14;
    word2 = load<U32>((value8 + 5172u), 0u);
    value17 = load<U8>(value8, 5179);
    word3 = value17;
    value17 = S32((value17 << 24)) >> (24 & 31);
    if (word1 != U32(U32(S32(value17) < 0) ? word2 : word3)) goto done789;
    value9 = value9 + 24u;
    word0 = load<U32>(value8, 5168);
    value8 = U32(U32(S32(value17) < 0) ? word0 : (value8 + 5168u));
    value17 = S32(scratch15) < 0;
    word0 = value17;
    if (!word0) {
        if (!scratch15) goto done795;
        do {
            word0 = load<U8>(value9, 0);
            if (word0 != U32(load<U8>(value8, 0))) goto done790;
            ++value8;
            ++value9;
            --value12;
        } while (value12);
        goto done795;
    }
    if (!value14) goto done795;
    word0 = 0u;
    word1 = load<U32>(value9, 0);
    if ((comparebytes((value17 ? word1 : value9), value8, value14))) goto done789;
done795:;
    value8 = 222u;
    scratch15 = 219u;
    value14 = 31u;
    word0 = 5336024u;
    if (load<U8>(5336072u, 0)) goto done788;
    word0 = scratch7 + 920u;
    if (load<U8>(6263592u, 0)) {
        word1 = load<U32>(6263588u, 0);
        goto done798;
    }
    arg4 = localization399(81604777861ull);
    store<U8>(6263592u, 0, 1u);
    store<U32>(6263588u, 0, arg4);
    word1 = arg4;
done798:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U8>(scratch7, 98, 0u);
    store<U8>(scratch7, 102, U32(load<U8>(442970u, 0)));
    store<U8>(scratch7, 914, 0u);
    store<U16>(scratch7, 912, 0u);
    store<U16>(scratch7, 96, 0u);
    store<U16>(scratch7, 100, U32(load<U16>(442968u, 0)));
    word1 = load<U32>(scratch7, 920);
    word2 = load<U32>(scratch7, 924);
    word0 = browserhooks402(5336024u, word1, word2, 24.0f, (scratch7 + 100u), 0.0f, (scratch7 + 96u));
    store<U8>(5336072u, 0, 1u);
    arg4 = load<U32>(value10, 0);
    value5 = load<U32>(arg4, 0);
    word0 = 5336024u;
    goto done788;
done790:;
    word0 = 0u;
done789:;
    value14 = word0;
    scratch15 = 0u;
    value8 = 0u;
    word0 = 0u;
done788:;
    value9 = word0;
    if (!load<U32>(value5, 1096)) goto done800;
    word0 = load<U32>((value5 + 1104u), 0u);
    value5 = load<U32>(word0, 0);
    word0 = value5;
    if (!word0) goto done800;
    value12 = 0u;
    if (!(U32(load<U8>(value5, 204)) & 1u)) goto done801;
    value17 = load<U32>(value5, 12);
    word0 = value17;
    if (word0 < 32768u) goto done801;
    word0 = load<U32>(value5, 0);
    word0 = (load<U32>(word0, 0) + ((value17 >> 7) & 252u)) + 1504u;
    value21 = load<U32>(word0, 0);
    word0 = value21;
    if (!word0) goto done801;
    value21 = value21 + ((value17 & 511u) * 408u);
    word1 = value21;
    if ((value17 ^ load<U32>(word1, 28)) > 32767u) goto done801;
    value12 = load<U32>(value21, 68);
    value12 = U32(U32(value12 != 0u) & U32(value10 == value12));
done801:;
    if (!(U32(load<U8>(value5, 205)) & 1u)) goto done802;
    value17 = load<U32>(value5, 16);
    word0 = value17;
    if (word0 < 32768u) goto done802;
    word0 = load<U32>(value5, 0);
    word0 = (load<U32>(word0, 0) + ((value17 >> 7) & 252u)) + 1504u;
    value21 = load<U32>(word0, 0);
    word0 = value21;
    if (!word0) goto done802;
    value21 = value21 + ((value17 & 511u) * 408u);
    word1 = value21;
    if ((value17 ^ load<U32>(word1, 28)) > 32767u) goto done802;
    value17 = load<U32>(value21, 68);
    value12 = value17 ? U32(U32(value17 == value10) ? 1u : value12) : value12;
done802:;
    if (!(U32(load<U8>(value5, 206)) & 1u)) goto done803;
    value17 = load<U32>(value5, 20);
    word0 = value17;
    if (word0 < 32768u) goto done803;
    word0 = load<U32>(value5, 0);
    word0 = (load<U32>(word0, 0) + ((value17 >> 7) & 252u)) + 1504u;
    value21 = load<U32>(word0, 0);
    word0 = value21;
    if (!word0) goto done803;
    value21 = value21 + ((value17 & 511u) * 408u);
    word1 = value21;
    if ((value17 ^ load<U32>(word1, 28)) > 32767u) goto done803;
    value17 = load<U32>(value21, 68);
    value12 = value17 ? U32(U32(value17 == value10) ? 1u : value12) : value12;
done803:;
    if (!(U32(load<U8>(value5, 207)) & 1u)) goto done805;
    value17 = load<U32>(value5, 24);
    word0 = value17;
    if (word0 < 32768u) goto done805;
    word0 = load<U32>(value5, 0);
    word0 = (load<U32>(word0, 0) + ((value17 >> 7) & 252u)) + 1504u;
    value5 = load<U32>(word0, 0);
    word0 = value5;
    if (!word0) goto done805;
    value5 = value5 + ((value17 & 511u) * 408u);
    word0 = value5;
    if ((load<U32>(word0, 28) ^ value17) > 32767u) goto done805;
    value5 = load<U32>(value5, 68);
    word0 = value5;
    if (!(U32(word0 != 0u) & U32(value5 == value10))) {
    done805:;
        if (!value12) goto done800;
    }
    value9 = 5336076u;
    value8 = 201u;
    scratch15 = 148u;
    value14 = 255u;
    if (load<U8>(5336124u, 0)) goto done800;
    word0 = scratch7 + 904u;
    if (load<U8>(6263600u, 0)) {
        word1 = load<U32>(6263596u, 0);
        goto done806;
    }
    arg4 = localization399(81604779436ull);
    store<U8>(6263600u, 0, 1u);
    store<U32>(6263596u, 0, arg4);
    word1 = arg4;
done806:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U8>(scratch7, 90, 0u);
    store<U8>(scratch7, 94, U32(load<U8>(442973u, 0)));
    store<U8>(scratch7, 898, 0u);
    store<U16>(scratch7, 896, 0u);
    store<U16>(scratch7, 88, 0u);
    store<U16>(scratch7, 92, U32(load<U16>(442971u, 0)));
    word1 = load<U32>(scratch7, 904);
    word2 = load<U32>(scratch7, 908);
    word0 = browserhooks402(5336076u, word1, word2, 24.0f, (scratch7 + 92u), 0.0f, (scratch7 + 88u));
    store<U8>(5336124u, 0, 1u);
    arg4 = load<U32>(value10, 0);
done800:;
    if (load<U32>(scratch18, 12) == arg4) goto done810;
    value12 = load<U32>(scratch18, 80);
    word0 = value12;
    if (!word0) goto done809;
    value5 = load<U32>(scratch18, 88);
    value12 = value5 + (value12 * 12u);
    do {
        if (load<U32>(value5, 0) == arg4) goto done810;
        value5 = value5 + 12u;
        word1 = value5;
    } while (value12 != word1);
    goto done809;
done810:;
    value14 = 255u;
    scratch15 = 231u;
    value8 = 99u;
    value9 = 5336128u;
    if (load<U8>(5336176u, 0)) goto done808;
    word0 = scratch7 + 888u;
    if (load<U8>(6263608u, 0)) {
        word1 = load<U32>(6263604u, 0);
        goto done812;
    }
    arg4 = localization399(73014811050ull);
    store<U8>(6263608u, 0, 1u);
    store<U32>(6263604u, 0, arg4);
    word1 = arg4;
done812:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U8>(scratch7, 82, 0u);
    store<U8>(scratch7, 86, U32(load<U8>(4429858u, 0)));
    store<U8>(scratch7, 882, 0u);
    store<U16>(scratch7, 880, 0u);
    store<U16>(scratch7, 80, 0u);
    store<U16>(scratch7, 84, U32(load<U16>(4429856u, 0)));
    word1 = load<U32>(scratch7, 888);
    word2 = load<U32>(scratch7, 892);
    word0 = browserhooks402(5336128u, word1, word2, 24.0f, (scratch7 + 84u), 0.0f, (scratch7 + 80u));
    store<U8>(5336176u, 0, 1u);
    goto done808;
done809:;
    if (!value9) goto done787;
done808:;
    store<U64>(scratch7, 872, load<U64>(arg1, 16));
    store<U64>(scratch7, 864, load<U64>(arg1, 8));
    store<U64>(scratch7, 856, load<U64>(arg1, 0));
    value40 = load<F64>(arg1, 168);
    arg3 = value40 * 0.75;
    minimum22 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum22;
    store<F64>(arg1, 168, arg3);
    setopacity(load<U32>(arg1, 228), F32(arg3));
    value12 = load<U32>(value10, 0);
    arg4 = load<U32>(value12, 28);
    value5 = (arg4 & 32767u) ^ (arg4 >> 15);
    arg4 = value5 ? value5 : 1u;
    scratch18 = udiv(arg4, 44488u);
    arg4 = ((scratch18 * 4294922808u) + arg4) * 48271u;
    scratch18 = scratch18 * 3399u;
    arg4 = U32(U32(arg4 < scratch18) ? 2147483647u : 0u) + (arg4 - scratch18);
    scratch18 = udiv(arg4, 44488u);
    value17 = ((scratch18 * 4294922808u) + arg4) * 48271u;
    scratch18 = scratch18 * 3399u;
    decimal0 = (F64(U32((value17 + (scratch18 ^ 4294967295u)) + U32(U32(value17 < scratch18) ? 2147483647u : 0u)))) * 2147483646.0;
    decimal0 = ((decimal0 + (F64((arg4 - 1u)))) / 4.6116860098374533e+18) * 1.5707963267948966;
    value41 = decimal0 + -0.7853981633974483;
    arg4 = load<U32>(value12, 76);
    value42 = clockms();
    if (load<U8>(4648928u, 0)) {
        arg3 = load<F64>(4648920u, 0);
        goto done814;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(scratch7, 64, 0u);
        value12 = browserint(4614215u, 303300u, (scratch7 + 64u));
        store<U8>(4648913u, 0, 1u);
        value12 = value12 != 0u;
        store<U8>(4648912u, 0, value12);
        goto done816;
    }
    value12 = U32(load<U8>(4648912u, 0));
done816:;
    arg3 = browserdouble(((value12 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, arg3);
done814:;
    decimal0 = values453((((value42 - arg3) * 0.003) + F64(value5)), 6.283185307179586);
    arg3 = trigsine(decimal0);
    word0 = load<U32>(value10, 0);
    value5 = load<U32>(word0, 84);
    value10 = U32(load<U8>(value5, 352));
    arg3 = values453(((arg3 * 0.5) + value41), 6.283185307179586);
    if (value10) {
        value43 = load<F64>(value5, 360);
        goto done818;
    }
    mathusers452(value5);
    value43 = load<F64>(value5, 360);
    if (load<U8>(value5, 352)) goto done818;
    mathusers452(value5);
done818:;
    value41 = load<F64>(value5, 368);
    store<U8>(arg1, 48, 1u);
    value28 = load<F32>(arg1, 20);
    value26 = load<F32>(arg1, 4);
    value30 = F32(value43);
    value27 = load<F32>(arg1, 12);
    value31 = F32(value41);
    value32 = value28 + ((value26 * value30) + (value27 * value31));
    value29 = value28 * 0.0f;
    value28 = value29 + (value26 + (value27 * 0.0f));
    value29 = value29 + ((value26 * 0.0f) + value27);
    store<F32>(arg1, 20, (value32 + ((value28 * 0.0f) + (value29 * 0.0f))));
    value33 = load<F32>(arg1, 16);
    value26 = load<F32>(arg1, 0);
    value27 = load<F32>(arg1, 8);
    value34 = value33 + ((value26 * value30) + (value27 * value31));
    value31 = value33 * 0.0f;
    value30 = value31 + (value26 + (value27 * 0.0f));
    value31 = value31 + ((value26 * 0.0f) + value27);
    store<F32>(arg1, 16, (value34 + ((value30 * 0.0f) + (value31 * 0.0f))));
    value32 = value32 * 0.0f;
    value26 = F32(trigcosine(arg3));
    value27 = F32(trigsine(arg3));
    store<F32>(arg1, 12, (value32 + ((value29 * value26) - (value28 * value27))));
    value33 = value34 * 0.0f;
    store<F32>(arg1, 8, (value33 + ((value31 * value26) - (value30 * value27))));
    store<F32>(arg1, 4, (value32 + ((value28 * value26) + (value29 * value27))));
    store<F32>(arg1, 0, (value33 + ((value30 * value26) + (value31 * value27))));
    store<U8>(scratch7, 62, value8);
    store<U8>(scratch7, 849, scratch15);
    store<U8>(scratch7, 848, value14);
    store<U8>(scratch7, 850, value8);
    store<U16>(scratch7, 60, U32(load<U16>(scratch7, 848)));
    setfillcolor(arg1, (scratch7 + 60u));
    beginpath(load<U32>(arg1, 228));
    value26 = load<F32>(arg4, 92);
    value27 = load<F32>(arg4, 16);
    applytransform(arg1);
    arcpath(load<U32>(arg1, 228), 0.0f, 0.0f, ((value27 * value26) + 9.0f), 0.0f, 6.2831854820251465f, 0u);
    value26 = load<F32>(arg4, 92);
    value27 = load<F32>(arg4, 16);
    applytransform(arg1);
    arcpath(load<U32>(arg1, 228), 0.0f, 0.0f, ((value27 * value26) + 6.0f), 0.0f, 6.2831854820251465f, 1u);
    fillpath(load<U32>(arg1, 228));
    store<U64>(scratch7, 840, load<U64>(arg1, 16));
    store<U64>(scratch7, 832, load<U64>(arg1, 8));
    store<U64>(scratch7, 824, load<U64>(arg1, 0));
    value28 = load<F32>(arg4, 92);
    value29 = load<F32>(arg4, 16);
    store<U8>(arg1, 48, 1u);
    value30 = load<F32>(arg1, 20);
    value31 = value30 * 0.0f;
    value32 = load<F32>(arg1, 4);
    value33 = value32 * 0.0f;
    value26 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value31 + (value33 + value26)));
    value34 = load<F32>(arg1, 16);
    value35 = value34 * 0.0f;
    value36 = load<F32>(arg1, 0);
    value37 = value36 * 0.0f;
    value27 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value35 + (value37 + value27)));
    store<F32>(arg1, 4, (value31 + (value32 + (value26 * 0.0f))));
    store<F32>(arg1, 0, (value35 + (value36 + (value27 * 0.0f))));
    real3 = value27;
    value27 = -15.0f - (value29 * value28);
    store<F32>(arg1, 16, (value34 + (value37 + (real3 * value27))));
    store<F32>(arg1, 20, (value30 + (value33 + (value27 * value26))));
    if (!load<U8>(5336608u, 0)) {
        value5 = scratch7 + 928u;
        indirect410(value5, 420962u);
        browserhooks403(5336180u, value5, 7.0f, 1u, 1u, 1.0f);
        owners443(value5);
        store<U8>(5336608u, 0, 1u);
    }
    value5 = owners382(5336180u);
    word0 = value5;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5336568u, 0)));
    }
    store<U64>(arg1, 0, load<U64>(scratch7, 824));
    store<U64>(arg1, 16, load<U64>(scratch7, 840));
    store<U64>(arg1, 8, load<U64>(scratch7, 832));
    store<U8>(arg1, 48, 1u);
    value31 = load<F32>(arg4, 92);
    value32 = load<F32>(arg4, 16);
    value33 = paths389(value9);
    value34 = load<F32>(value9, 40);
    value26 = load<F32>(value9, 44);
    store<U64>(scratch7, 944, load<U64>(arg1, 16));
    store<U64>(scratch7, 936, load<U64>(arg1, 8));
    store<U64>(scratch7, 928, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value35 = load<F32>(arg1, 16);
    value29 = value35 * 0.0f;
    value27 = load<F32>(arg1, 0);
    value28 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value29 + (value27 + (value28 * 0.0f))));
    store<F32>(arg1, 8, (value29 + (value28 + (value27 * 0.0f))));
    value36 = load<F32>(arg1, 20);
    value37 = value36 * 0.0f;
    value29 = load<F32>(arg1, 4);
    value30 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value37 + (value29 + (value30 * 0.0f))));
    store<F32>(arg1, 12, (value37 + (value30 + (value29 * 0.0f))));
    real0 = value28;
    value28 = F32(((F64((-90.0f - (value32 * value31)))) + ((F64((F32((F64(value26) * -1.4))))) * 0.5)));
    value31 = real0 * value28;
    word0 = arg1;
    real1 = value35;
    real2 = value27;
    decimal3 = 0.0;
    real4 = value33;
    value26 = value26 * value34;
    value26 = value26 + value26;
    real5 = value26;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value26);
        goto done822;
    }
    word5 = 2147483648u;
done822:;
    value26 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value26) + value31)));
    store<F32>(arg1, 20, (value36 + ((value29 * value26) + (value30 * value28))));
    paths401(value9, arg1);
    store<U64>(arg1, 16, load<U64>(scratch7, 944));
    store<U64>(arg1, 8, load<U64>(scratch7, 936));
    store<U64>(arg1, 0, load<U64>(scratch7, 928));
    store<U8>(arg1, 48, 1u);
    minimum23 = __builtin_wasm_min_f64(value40, 1.0);
    arg3 = U32(value40 < 0.0) ? 0.0 : minimum23;
    store<F64>(arg1, 168, arg3);
    setopacity(load<U32>(arg1, 228), F32(arg3));
    store<U64>(arg1, 16, load<U64>(scratch7, 872));
    store<U64>(arg1, 8, load<U64>(scratch7, 864));
    store<U64>(arg1, 0, load<U64>(scratch7, 856));
    store<U8>(arg1, 48, 1u);
done787:;
    arg5 = arg5 + 4u;
    word0 = arg5;
    if (word0 != value23) goto repeat786;
branch785:;
    if (value16 == load<U32>(scratch7, 428)) {
        arg5 = 0u;
        if (!load<U8>(5315832u, 0)) {
            store<U32>(scratch7, 928, 1148846080u);
            store<U16>(scratch7, 932, 256u);
            recordwriters1302(5315600u, (scratch7 + 928u));
            store<U8>(5315832u, 0, 1u);
        }
        arg1 = 0u;
        if (load<U32>(value11, 228) != 4294967295u) {
            arg5 = load<U32>(value11, 220);
            arg1 = load<U32>(value11, 224);
        }
        arg1 = U32(U32(S32(arg1) > 1) ? arg1 : 1u);
        arg4 = U32(U32(S32(arg5) > 1) ? arg5 : 1u);
        arg5 = load<U32>(5315828u, 0);
        word0 = arg5;
        if (word0 != 4294967295u) {
            if (arg4 == load<U32>(5315820u, 0)) {
                if (load<U32>(5315824u, 0) == arg1) goto done829;
            }
            resizecanvas(arg5, arg4, arg1);
            store<U32>(5315824u, 0, arg1);
            store<U32>(5315820u, 0, arg4);
            registercanvas(5315600u);
            goto done829;
        }
        newcanvas(5315600u, arg4, arg1);
    done829:;
        resetcanvas(5315600u);
        store<U64>(scratch7, 944, load<U64>(5315616u, 0));
        store<U64>(scratch7, 936, load<U64>(5315608u, 0));
        store<U64>(scratch7, 928, load<U64>(5315600u, 0));
        recordwriters797(value13, 5315600u);
        store<U8>(scratch7, 58, 255u);
        store<U8>(scratch7, 858, 255u);
        store<U16>(scratch7, 856, 65535u);
        store<U16>(scratch7, 56, 65535u);
        setfillcolor(5315600u, (scratch7 + 56u));
        arg1 = load<U32>(5319096u, 0);
        arg5 = load<U32>(5319092u, 0);
        word0 = arg5;
        if (S32(load<S8>(word0, 0)) > (-2)) {
            arg4 = arg5;
            goto done832;
        }
        arg4 = arg5;
        do {
            value46 = load<U64>(arg4, 0);
            wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value5 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            arg1 = arg1 + (value5 * 28u);
            arg4 = arg4 + value5;
            word0 = arg4;
        } while (S32(load<S8>(word0, 0)) < (-1));
    done832:;
        value5 = arg5 + load<U32>(5319104u, 0);
        word0 = value5;
        if (word0 != arg4) {
            do {
                beginpath(load<U32>(5315828u, 0));
                value26 = load<F32>(arg1, 8);
                value27 = load<F32>(arg1, 4);
                value28 = load<F32>(arg1, 16);
                value29 = load<F32>(arg1, 12);
                applytransform(5315600u);
                arcpath(load<U32>(5315828u, 0), value27, value26, (value28 * (value29 + 25.0f)), 0.0f, 6.2831854820251465f, 0u);
                fillpath(load<U32>(5315828u, 0));
                arg1 = arg1 + 28u;
                arg5 = arg4 + 1u;
                if (S32(load<S8>(arg4, 1)) <= (-2)) {
                    do {
                        value46 = load<U64>(arg5, 0);
                        wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                        arg4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                        arg1 = arg1 + (arg4 * 28u);
                        arg5 = arg4 + arg5;
                        word0 = arg5;
                    } while (S32(load<S8>(word0, 0)) < (-1));
                }
                arg4 = arg5;
                word1 = arg4;
            } while (value5 != word1);
        }
        store<U64>(5315600u, 0, load<U64>(scratch7, 928));
        store<U8>(5315648u, 0, 1u);
        store<U64>(5315616u, 0, load<U64>(scratch7, 944));
        store<U64>(5315608u, 0, load<U64>(scratch7, 936));
        store<U64>(value16, 16, 0ull);
        store<U64>(value16, 8, 4575657221408423936ull);
        store<U64>(value16, 0, 1065353216ull);
        store<U8>(value16, 48, 1u);
        if (U32(load<U8>(value16, 177)) != 4u) {
            store<U8>(value16, 177, 4u);
            setcomposite(load<U32>(value16, 228), 4u);
        }
        if (load<U32>(5315828u, 0) != 4294967295u) {
            applytransform(value16);
            word0 = load<U32>(value16, 228);
            drawcanvasorigin(word0, load<U32>(5315828u, 0));
            store<F64>(5315808u, 0, clockms());
        }
        if (load<U8>(value16, 177)) {
            store<U8>(value16, 177, 0u);
            setcomposite(load<U32>(value16, 228), 0u);
        }
        store<U64>(scratch7, 944, load<U64>(value11, 16));
        store<U64>(scratch7, 936, load<U64>(value11, 8));
        store<U64>(scratch7, 928, load<U64>(value11, 0));
        store<U8>(value11, 48, 1u);
        store<U64>(value11, 16, 0ull);
        store<U64>(value11, 8, 4575657221408423936ull);
        store<U64>(value11, 0, 1065353216ull);
        if (load<U32>(value16, 228) != 4294967295u) {
            applytransform(value11);
            word0 = load<U32>(value11, 228);
            drawcanvasorigin(word0, load<U32>(value16, 228));
            store<F64>(value16, 208, clockms());
        }
        store<U32>(scratch7, 428, value11);
        store<U64>(value11, 0, load<U64>(scratch7, 928));
        store<U64>(value11, 16, load<U64>(scratch7, 944));
        store<U64>(value11, 8, load<U64>(scratch7, 936));
        store<U8>(value11, 48, 1u);
        goto done825;
    }
    if (value16) {
    done825:;
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        arg1 = load<U32>(6243820u, 0);
        word0 = arg1;
        arg5 = load<U32>(6243816u, 0);
        value5 = arg5 + 1u;
        word1 = value5;
        if (word0 >= word1) {
            arg1 = load<U32>(6243824u, 0);
            goto done844;
        }
        arg1 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg4 = arg1;
            arg1 = arg4 << 1;
        } while (arg4 < value5);
        value8 = load<U32>(6243824u, 0);
        arg1 = allocblock((arg4 << 2));
        value9 = copymemory(arg1, value8, (arg5 << 2));
        freeblock(value8);
        store<U32>(6243824u, 0, value9);
        store<U32>(6243820u, 0, arg4);
    done844:;
        store<U32>((arg1 + (arg5 << 2)), 0u, value16);
        store<U32>(6243816u, 0, value5);
    }
    arg1 = load<U32>(scratch7, 628);
    word0 = arg1;
    if (!word0) goto done847;
    arg1 = load<U32>(arg1, 12);
    word0 = arg1;
    if (!word0) goto done847;
    arg5 = load<U32>(arg1, 64);
    arg4 = load<U32>(arg1, 84);
    word0 = resolveparent(arg4);
    if (word0 != load<U32>(scratch7, 624)) goto done847;
    arg1 = load<U32>(scratch7, 428);
    store<U64>(scratch7, 944, load<U64>(arg1, 16));
    store<U64>(scratch7, 936, load<U64>(arg1, 8));
    store<U64>(scratch7, 928, load<U64>(arg1, 0));
    if (!load<U8>(arg4, 352)) {
        mathusers452(arg4);
    }
    arg3 = load<F64>(arg4, 360);
    value40 = load<F64>(arg4, 368);
    store<U8>(arg1, 48, 1u);
    value30 = load<F32>(arg1, 20);
    value31 = value30 * 0.0f;
    value26 = load<F32>(arg1, 4);
    value27 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value31 + ((value26 * 0.0f) + value27)));
    value32 = load<F32>(arg1, 16);
    value33 = value32 * 0.0f;
    value28 = load<F32>(arg1, 0);
    value29 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value33 + ((value28 * 0.0f) + value29)));
    real1 = value30;
    value30 = F32(arg3);
    value34 = F32(value40);
    store<F32>(arg1, 20, (real1 + ((value26 * value30) + (value27 * value34))));
    store<F32>(arg1, 16, (value32 + ((value28 * value30) + (value29 * value34))));
    store<F32>(arg1, 4, (value31 + (value26 + (value27 * 0.0f))));
    store<F32>(arg1, 0, (value33 + (value28 + (value29 * 0.0f))));
    word1 = load<U32>(scratch7, 428);
    drawhealthbar(arg5, word1, load<F64>(frame, 0));
    store<U64>(arg1, 16, load<U64>(scratch7, 944));
    store<U64>(arg1, 8, load<U64>(scratch7, 936));
    store<U64>(arg1, 0, load<U64>(scratch7, 928));
    store<U8>(arg1, 48, 1u);
done847:;
    store<U32>(value13, 152, 0u);
    if (value22) {
        arg1 = copymemory(value16, ((scratch7 + 240u) | 4u), 178u);
        beginpath(load<U32>(arg1, 228));
        restorecanvas(load<U32>(arg1, 228));
    }
    arg1 = copymemory(value11, value20, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done369:;
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 520)) goto done850;
    word0 = load<U32>(arg1, 528);
    arg4 = load<U32>(word0, 0);
    word0 = arg4;
    if (!word0) goto done850;
    arg1 = 0u;
    if (!load<U8>(5319088u, 0)) {
        recordwriters977(5317472u);
        store<U8>(5319088u, 0, 1u);
    }
    store<U8>(scratch7, 948, 0u);
    store<U32>(scratch7, 928, 0u);
    arg5 = load<U32>(arg4, 32);
    value46 = load<U64>(arg4, 24);
    arg4 = load<U32>(arg4, 36);
    word0 = arg4;
    if (!word0) goto done854;
    store<U32>(arg4, 4, (load<U32>(arg4, 4) + 1u));
    arg1 = load<U8>(scratch7, 948);
    word0 = arg1;
    if (!(word0 == 255u)) {
        if (arg1 != 1u) goto done854;
        arg1 = load<U32>(scratch7, 940);
        store<U32>(scratch7, 940, arg4);
        store<U32>(scratch7, 936, arg5);
        store<U64>(scratch7, 928, value46);
        if (!arg1) goto done855;
        arg4 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (arg4 - 1u));
        if (arg4) goto done855;
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(arg1);
    done855:;
        store<U32>(scratch7, 944, 0u);
        goto done852;
    done854:;
        word0 = scratch7 + 432u;
        word1 = scratch7 + 928u;
        word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U32>(scratch7, 940, arg4);
    store<U8>(scratch7, 948, 1u);
    store<U32>(scratch7, 944, 0u);
    store<U32>(scratch7, 936, arg5);
    store<U64>(scratch7, 928, value46);
done852:;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    arg5 = paths1072(value11);
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    store<U8>(scratch7, 432, 0u);
    value27 = F32(S32(arg4));
    store<F32>(scratch7, 244, value27);
    value26 = F32(S32(arg1));
    store<F32>(scratch7, 240, value26);
    store<U8>(scratch7, 452, 255u);
    arg1 = load<U8>(scratch7, 948);
    word0 = arg1;
    if (word0 != 255u) {
        word0 = scratch7 + 856u;
        word1 = scratch7 + 432u;
        word2 = scratch7 + 928u;
        word3 = load<U32>(((arg1 << 2) + 4429420u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U8>(scratch7, 452, U32(load<U8>(scratch7, 948)));
        value27 = F32(S32(load<U32>(value13, 24)));
        value26 = F32(S32(load<U32>(value13, 20)));
    }
    store<U64>(scratch7, 856, load<U64>(value13, 4));
    real5 = load<F32>(value13, 12);
    value27 = value27 / 1080.0f;
    value26 = value26 / 1920.0f;
    arg1 = U32(mapusers1073(5317472u, arg5, (scratch7 + 240u), (scratch7 + 432u), (scratch7 + 856u), (real5 * (U32(value26 < value27) ? value27 : value26))));
    arg4 = load<U8>(scratch7, 452);
    word0 = arg4;
    if (word0 != 255u) {
        word0 = scratch7 + 856u;
        word1 = scratch7 + 432u;
        word2 = load<U32>(((arg4 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(scratch7, 452, 255u);
    if (arg1) {
        arg1 = load<U32>(value19, 0);
        word0 = arg1;
        if (!load<U32>(word0, 576)) goto done860;
        word0 = load<U32>(arg1, 584);
        arg1 = load<U32>(word0, 0);
        word0 = arg1;
        if (!word0) goto done860;
        arg4 = load<U32>(arg1, 12);
        word0 = arg4;
        if (!word0) goto done860;
        arg1 = load<U32>(arg4, 76);
        arg4 = load<U32>(arg4, 84);
        if (U32(load<U8>(arg5, 177)) != 5u) {
            store<U8>(arg5, 177, 5u);
            setcomposite(load<U32>(arg5, 228), 5u);
        }
        arg3 = load<F64>(arg5, 168);
        value40 = arg3 * 0.5;
        minimum24 = __builtin_wasm_min_f64(value40, 1.0);
        value40 = U32(value40 < 0.0) ? 0.0 : minimum24;
        store<F64>(arg5, 168, value40);
        setopacity(load<U32>(arg5, 228), F32(value40));
        store<U8>(scratch7, 54, 0u);
        store<U8>(scratch7, 858, 0u);
        store<U16>(scratch7, 856, 0u);
        store<U16>(scratch7, 52, 0u);
        setfillcolor(arg5, (scratch7 + 52u));
        beginpath(load<U32>(arg5, 228));
        if (!load<U8>(arg4, 352)) {
            mathusers452(arg4);
        }
        value5 = load<U32>(value13, 24);
        word0 = value5;
        real1 = F32(load<F64>(arg4, 368));
        real1 = real1 - load<F32>(value13, 8);
        value29 = load<F32>(value13, 12);
        value27 = F32(S32(value5)) / 1080.0f;
        value5 = load<U32>(value13, 20);
        value26 = F32(S32(value5)) / 1920.0f;
        value28 = value29 * (U32(value26 < value27) ? value27 : value26);
        value30 = F32(((F64(S32(word0)) * 0.5) + (F64((real1 * value28)))));
        real1 = F32(load<F64>(arg4, 360));
        value28 = F32(((F64(S32(value5)) * 0.5) + (F64(((real1 - load<F32>(value13, 4)) * value28)))));
        if (!load<U8>(arg1, 32)) {
            value31 = load<F32>(arg1, 16);
            goto done863;
        }
        time_ms9 = clockms();
        real0 = load<F32>(arg1, 16);
        value26 = load<F32>(arg1, 20);
        decimal1 = (time_ms9 - load<F64>(arg1, 24)) / 120.0;
        maximum7 = __builtin_wasm_max_f64(decimal1, 0.0);
        value31 = F32((((F64((real0 - value26))) * __builtin_wasm_min_f64(maximum7, 1.0)) + F64(value26)));
        value27 = F32(S32(load<U32>(value13, 24))) / 1080.0f;
        value26 = F32(S32(load<U32>(value13, 20))) / 1920.0f;
        value29 = load<F32>(value13, 12);
    done863:;
        value32 = load<F32>(arg1, 92);
        applytransform(arg5);
        real3 = ((value31 * value32) + 200.0f) * (value29 * (U32(value26 < value27) ? value27 : value26));
        arcpath(load<U32>(arg5, 228), value28, value30, real3, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg5, 228));
        if (load<U8>(arg5, 177)) {
            store<U8>(arg5, 177, 0u);
            setcomposite(load<U32>(arg5, 228), 0u);
        }
        minimum25 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum25;
        store<F64>(arg5, 168, arg3);
        setopacity(load<U32>(arg5, 228), F32(arg3));
    done860:;
        store<U64>(scratch7, 256, load<U64>(value11, 16));
        store<U64>(scratch7, 248, load<U64>(value11, 8));
        store<U64>(scratch7, 240, load<U64>(value11, 0));
        store<U8>(value11, 48, 1u);
        store<U64>(value11, 16, 0ull);
        store<U64>(value11, 8, 4575657221408423936ull);
        store<U64>(value11, 0, 1065353216ull);
        if (load<U32>(arg5, 228) != 4294967295u) {
            applytransform(value11);
            word0 = load<U32>(value11, 228);
            drawcanvasorigin(word0, load<U32>(arg5, 228));
            store<F64>(arg5, 208, clockms());
        }
        store<U64>(value11, 0, load<U64>(scratch7, 240));
        store<U64>(value11, 16, load<U64>(scratch7, 256));
        store<U64>(value11, 8, load<U64>(scratch7, 248));
        store<U8>(value11, 48, 1u);
    }
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    arg1 = load<U32>(6243820u, 0);
    word0 = arg1;
    value5 = load<U32>(6243816u, 0);
    value8 = value5 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        arg1 = load<U32>(6243824u, 0);
        goto done868;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg4 = arg1;
        arg1 = arg4 << 1;
    } while (arg4 < value8);
    value9 = load<U32>(6243824u, 0);
    arg1 = allocblock((arg4 << 2));
    value10 = copymemory(arg1, value9, (value5 << 2));
    freeblock(value9);
    store<U32>(6243824u, 0, value10);
    store<U32>(6243820u, 0, arg4);
done868:;
    store<U32>((arg1 + (value5 << 2)), 0u, arg5);
    store<U32>(6243816u, 0, value8);
    arg1 = load<U8>(scratch7, 948);
    word0 = arg1;
    if (word0 == 255u) goto done850;
    word0 = scratch7 + 240u;
    word1 = scratch7 + 928u;
    word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done850:;
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 520)) goto done871;
    word0 = load<U32>(arg1, 528);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done871;
    arg1 = mapproperties((arg1 + 24u));
    word0 = arg1;
    if (!load<U8>(word0, 139)) goto done871;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value5 = paths1072(value11);
    value27 = 0.0f;
    value26 = 0.0f;
    if (load<U32>(value11, 228) != 4294967295u) {
        value27 = F32(S32(load<U32>(value11, 220)));
        value26 = F32(S32(load<U32>(value11, 224)));
    }
    arg4 = U32(load<U8>(arg1, 144));
    arg5 = U32(load<U8>(arg1, 143));
    word0 = scratch7;
    value28 = (F32(U32(load<U8>(arg1, 145))) * 0.8999999761581421f) + 25.5f;
    real1 = value28;
    if (U32(real1 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done874;
    }
    word1 = 0u;
done874:;
    arg1 = word1;
    store<U8>(word0, 50, word1);
    word0 = scratch7;
    value28 = (F32(arg5) * 0.8999999761581421f) + 25.5f;
    real1 = value28;
    if (U32(real1 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done876;
    }
    word1 = 0u;
done876:;
    store<U8>(word0, 432, word1);
    word0 = scratch7;
    value28 = (F32(arg4) * 0.8999999761581421f) + 25.5f;
    real1 = value28;
    if (U32(real1 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done878;
    }
    word1 = 0u;
done878:;
    store<U8>(word0, 433, word1);
    store<U8>(scratch7, 434, arg1);
    store<U16>(scratch7, 48, U32(load<U16>(scratch7, 432)));
    setfillcolor(value5, (scratch7 + 48u));
    applytransform(value5);
    fillrect(load<U32>(value5, 228), 0.0f, 0.0f, value27, value26);
    store<U64>(scratch7, 944, load<U64>(value5, 16));
    store<U64>(scratch7, 936, load<U64>(value5, 8));
    store<U64>(scratch7, 928, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    store<U64>(value5, 16, 0ull);
    store<U64>(value5, 8, 4575657221408423936ull);
    store<U64>(value5, 0, 1065353216ull);
    arg3 = load<F64>(value5, 168);
    recordwriters797(value13, value5);
    store<U8>(scratch7, 46, 255u);
    store<U8>(scratch7, 242, 255u);
    store<U16>(scratch7, 240, 65535u);
    store<U16>(scratch7, 44, 65535u);
    setfillcolor(value5, (scratch7 + 44u));
    value40 = load<F64>(value5, 168) * 0.5;
    minimum26 = __builtin_wasm_min_f64(value40, 1.0);
    value40 = U32(value40 < 0.0) ? 0.0 : minimum26;
    store<F64>(value5, 168, value40);
    setopacity(load<U32>(value5, 228), F32(value40));
    arg1 = load<U32>(5319096u, 0);
    arg5 = load<U32>(5319092u, 0);
    word0 = arg5;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        arg4 = arg5;
        goto done880;
    }
    arg4 = arg5;
    do {
        value46 = load<U64>(arg4, 0);
        wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value8 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        arg1 = arg1 + (value8 * 28u);
        arg4 = arg4 + value8;
        word0 = arg4;
    } while (S32(load<S8>(word0, 0)) < (-1));
done880:;
    value8 = arg5 + load<U32>(5319104u, 0);
    word0 = value8;
    if (word0 != arg4) {
        do {
            beginpath(load<U32>(value5, 228));
            value26 = load<F32>(arg1, 8);
            value27 = load<F32>(arg1, 4);
            value28 = load<F32>(arg1, 16);
            value29 = load<F32>(arg1, 12);
            applytransform(value5);
            arcpath(load<U32>(value5, 228), value27, value26, (value29 * value28), 0.0f, 6.2831854820251465f, 0u);
            fillpath(load<U32>(value5, 228));
            beginpath(load<U32>(value5, 228));
            value26 = load<F32>(arg1, 8);
            value27 = load<F32>(arg1, 4);
            value28 = load<F32>(arg1, 16);
            value29 = load<F32>(arg1, 12);
            applytransform(value5);
            arcpath(load<U32>(value5, 228), value27, value26, (value28 * (value29 + 25.0f)), 0.0f, 6.2831854820251465f, 0u);
            fillpath(load<U32>(value5, 228));
            arg1 = arg1 + 28u;
            arg5 = arg4 + 1u;
            if (S32(load<S8>(arg4, 1)) <= (-2)) {
                do {
                    value46 = load<U64>(arg5, 0);
                    wide1 = (((value46 >> (7ull & 63)) & (value46 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    arg4 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    arg1 = arg1 + (arg4 * 28u);
                    arg5 = arg4 + arg5;
                    word0 = arg5;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            arg4 = arg5;
            word1 = arg4;
        } while (value8 != word1);
    }
    minimum27 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum27;
    store<F64>(value5, 168, arg3);
    setopacity(load<U32>(value5, 228), F32(arg3));
    store<U64>(value5, 16, load<U64>(scratch7, 944));
    store<U64>(value5, 8, load<U64>(scratch7, 936));
    store<U64>(value5, 0, load<U64>(scratch7, 928));
    store<U8>(value5, 48, 1u);
    if (U32(load<U8>(value11, 177)) != 10u) {
        store<U8>(value11, 177, 10u);
        setcomposite(load<U32>(value11, 228), 10u);
    }
    if (load<U32>(value5, 228) != 4294967295u) {
        applytransform(value11);
        word0 = load<U32>(value11, 228);
        drawcanvasorigin(word0, load<U32>(value5, 228));
        store<F64>(value5, 208, clockms());
    }
    if (load<U8>(value11, 177)) {
        store<U8>(value11, 177, 0u);
        setcomposite(load<U32>(value11, 228), 0u);
    }
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    arg1 = load<U32>(6243820u, 0);
    word0 = arg1;
    arg5 = load<U32>(6243816u, 0);
    value8 = arg5 + 1u;
    word1 = value8;
    if (word0 >= word1) {
        arg1 = load<U32>(6243824u, 0);
        goto done891;
    }
    arg1 = arg1 ? (arg1 << 1) : 16u;
    do {
        arg4 = arg1;
        arg1 = arg4 << 1;
    } while (arg4 < value8);
    value9 = load<U32>(6243824u, 0);
    arg1 = allocblock((arg4 << 2));
    value10 = copymemory(arg1, value9, (arg5 << 2));
    freeblock(value9);
    store<U32>(6243824u, 0, value10);
    store<U32>(6243820u, 0, arg4);
done891:;
    store<U32>((arg1 + (arg5 << 2)), 0u, value5);
    store<U32>(6243816u, 0, value8);
done871:;
    arg3 = load<F64>(frame, 0);
    store<U32>(scratch7, 824, value11);
    store<F32>(scratch7, 208, F32(arg3));
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (load<U32>(word0, 520)) {
        word0 = load<U32>(arg1, 528);
        arg1 = load<U32>(word0, 0);
        if (arg1) goto done894;
    }
    if (load<U8>(5319152u, 0)) {
        store<U8>(5319152u, 0, 0u);
    }
    if (load<U8>(5319144u, 0)) {
        store<U8>(5319144u, 0, 0u);
    }
    store<U64>(4611016u, 0, 4607182418800017408ull);
    goto done363;
done894:;
    arg4 = arg1 + 24u;
    word0 = mapproperties(arg4);
    arg5 = load<U32>(word0, 84);
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) goto done898;
    word0 = load<U32>(arg1, 584);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done898;
    arg1 = load<U32>(arg1, 12);
    word0 = arg1;
    if (!word0) goto done898;
    arg1 = load<U32>(arg1, 84);
    word0 = arg1;
    if (!load<U8>(word0, 352)) {
        mathusers452(arg1);
    }
    arg3 = load<F64>(arg1, 360);
    value40 = load<F64>(arg1, 368);
    arg1 = mapproperties(arg4);
    value26 = F32(value40);
    store<F32>(scratch7, 244, value26);
    value27 = F32(arg3);
    store<F32>(scratch7, 240, value27);
    store<U32>(scratch7, 856, load<U32>(arg1, 84));
    store<U32>(scratch7, 436, (scratch7 + 856u));
    store<U32>(scratch7, 432, (scratch7 + 240u));
    store<U64>(scratch7, 936, 0ull);
    store<F32>(scratch7, 932, value26);
    store<F32>(scratch7, 928, value27);
    word0 = load<U32>(arg1, 408);
    word0 = recordwriters1071(word0, (arg1 + 400u), (scratch7 + 928u), (scratch7 + 432u));
    arg5 = load<U32>(scratch7, 856);
done898:;
    store<U32>(scratch7, 936, value13);
    store<U32>(scratch7, 932, (scratch7 + 208u));
    store<U32>(scratch7, 928, (scratch7 + 824u));
    if (!load<U8>(5320776u, 0)) {
        recordwriters977(5319160u);
        store<U8>(5320776u, 0, 1u);
    }
    if (!load<U8>(5322400u, 0)) {
        recordwriters977(5320784u);
        store<U8>(5322400u, 0, 1u);
    }
    if (load<U8>(5319152u, 0)) {
        arg1 = load<U32>(5319148u, 0);
        word0 = arg1;
        if (word0 == arg5) goto done364;
        store<U32>(5319136u, 0, arg1);
        store<F64>(5319128u, 0, load<F64>(4611016u, 0));
        if (!load<U8>(5319144u, 0)) {
            store<U8>(5319144u, 0, 1u);
        }
        store<U8>(5319152u, 0, 1u);
        store<U32>(5319148u, 0, arg5);
        arg4 = load<U32>(5319388u, 0);
        word0 = arg4;
        if (word0 == 4294967295u) goto done902;
        arg1 = load<U32>(5319360u, 0);
        if (arg1) {
            store<U32>(arg1, 196, load<U32>(5319356u, 0));
            goto done904;
        }
        if (load<U32>(clientmem::activehead, 0) != 5319160u) goto done904;
        arg5 = load<U32>(5319356u, 0);
        store<U32>(clientmem::activehead, 0, arg5);
        goto done903;
    }
    store<U8>(5319152u, 0, 1u);
    store<U32>(5319148u, 0, arg5);
    value40 = 1.0;
    goto done365;
done904:;
    arg5 = load<U32>(5319356u, 0);
done903:;
    if (arg5) {
        store<U32>(arg5, 200, arg1);
    }
    store<U64>(5319356u, 0, 0ull);
    releasecanvasid(arg4);
    store<U32>(5319388u, 0, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done902:;
    if (load<U32>(5319356u, 0)) goto done368;
    if (load<U32>(5319360u, 0)) goto done368;
    if (load<U32>(clientmem::activehead, 0) == 5319160u) goto done368;
    movecanvas(5319160u, 5320784u);
    browserhooks1248(5319392u, 5321016u);
    browserhooks1248(5319720u, 5321344u);
    browserhooks1248(5320048u, 5321672u);
    browserhooks1248(5320376u, 5322000u);
    store<U32>(5320704u, 0, load<U32>(5322328u, 0));
    arg1 = U32(load<U8>(5322352u, 0));
    arg4 = load<U8>(5320728u, 0);
    word0 = arg4;
    if (word0 == 255u) {
        if (arg1 == 255u) goto done366;
        goto done367;
    }
    if (arg1 != 255u) goto done367;
    word0 = scratch7 + 432u;
    word1 = 5320708u;
    word2 = load<U32>(((arg4 << 2) + 4429408u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(5320728u, 0, 255u);
    goto done366;
done368:;
    abortapp();
    __builtin_trap();
done367:;
    store<U32>(scratch7, 432, 5320708u);
    word0 = scratch7 + 432u;
    word1 = 5320708u;
    word2 = 5322332u;
    word3 = load<U32>(((arg1 << 2) + 4429456u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done366:;
    arg1 = load<U8>(5320768u, 0);
    word0 = arg1;
    if (word0 == U32(load<U8>(5322392u, 0))) {
        value40 = 0.0;
        if (!arg1) goto done365;
        store<U64>(5320744u, 0, load<U64>(5322368u, 0));
        store<U64>(5320736u, 0, load<U64>(5322360u, 0));
        store<U32>(5320752u, 0, 0u);
        freeblock(load<U32>(5320760u, 0));
        store<U32>(5320752u, 0, load<U32>(5322376u, 0));
        store<U64>(5320756u, 0, load<U64>(5322380u, 0));
        store<U64>(5322376u, 0, 0ull);
        store<U32>(5322384u, 0, 0u);
        goto done365;
    }
    if (arg1) {
        store<U32>(5320752u, 0, 0u);
        freeblock(load<U32>(5320760u, 0));
        store<U8>(5320768u, 0, 0u);
        value40 = 0.0;
        goto done365;
    }
    store<U8>(5320768u, 0, 1u);
    store<U64>(5320744u, 0, load<U64>(5322368u, 0));
    store<U64>(5320736u, 0, load<U64>(5322360u, 0));
    store<U32>(5320752u, 0, load<U32>(5322376u, 0));
    value46 = load<U64>(5322380u, 0);
    store<U64>(5322380u, 0, 0ull);
    store<U64>(5320756u, 0, value46);
    store<U32>(5322376u, 0, 0u);
    value40 = 0.0;
done365:;
    store<F64>(4611016u, 0, value40);
done364:;
    if (!load<U8>(5319144u, 0)) goto done912;
    arg4 = load<U32>(5319136u, 0);
    word0 = arg4;
    if (!word0) goto done912;
    value40 = load<F64>(5319128u, 0);
    if (!U32(value40 > 0.001)) goto done912;
    decimal2 = F64(load<F32>(scratch7, 208)) * -0.0030775976632530346;
    arg3 = expmone(decimal2);
    minimum28 = __builtin_wasm_min_f64((-arg3), 1.0);
    value41 = U32(arg3 > 0.0) ? 0.0 : minimum28;
    arg3 = ((0.0 - value40) * value41) + value40;
    if (!U32(value41 > 0.0)) goto done913;
    if (arg3 != value40) goto done913;
    arg3 = nextfloat(value40, 0.0);
done913:;
    store<F64>(5319128u, 0, arg3);
    arg1 = load<U32>(scratch7, 824);
    value40 = load<F64>(arg1, 168);
    word0 = scratch7 + 928u;
    word1 = 5319160u;
    if (arg3 != 1.0) {
        arg3 = arg3 * value40;
        minimum29 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum29;
        store<F64>(arg1, 168, arg3);
        setopacity(load<U32>(arg1, 228), F32(arg3));
        word2 = load<U32>(5319136u, 0);
        goto done914;
    }
    word2 = arg4;
done914:;
    browserhooks2407(word0, word1, word2);
    minimum30 = __builtin_wasm_min_f64(value40, 1.0);
    arg3 = U32(value40 < 0.0) ? 0.0 : minimum30;
    store<F64>(arg1, 168, arg3);
    setopacity(load<U32>(arg1, 228), F32(arg3));
done912:;
    arg4 = load<U32>(5319148u, 0);
    word0 = arg4;
    if (!word0) goto done363;
    arg3 = load<F64>(4611016u, 0);
    decimal2 = F64(load<F32>(scratch7, 208)) * -0.0030775976632530346;
    value40 = expmone(decimal2);
    minimum31 = __builtin_wasm_min_f64((-value40), 1.0);
    value41 = U32(value40 > 0.0) ? 0.0 : minimum31;
    value40 = ((1.0 - arg3) * value41) + arg3;
    if (!U32(value41 > 0.0)) goto done915;
    if (arg3 != value40) goto done915;
    value40 = nextfloat(arg3, 1.0);
done915:;
    store<F64>(4611016u, 0, value40);
    arg1 = load<U32>(scratch7, 824);
    arg3 = load<F64>(arg1, 168);
    word0 = scratch7 + 928u;
    word1 = 5320784u;
    if (value40 != 1.0) {
        value40 = value40 * arg3;
        minimum32 = __builtin_wasm_min_f64(value40, 1.0);
        value40 = U32(value40 < 0.0) ? 0.0 : minimum32;
        store<F64>(arg1, 168, value40);
        setopacity(load<U32>(arg1, 228), F32(value40));
        word2 = load<U32>(5319148u, 0);
        goto done916;
    }
    word2 = arg4;
done916:;
    browserhooks2407(word0, word1, word2);
    minimum33 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum33;
    store<F64>(arg1, 168, arg3);
    setopacity(load<U32>(arg1, 228), F32(arg3));
done363:;
    word0 = load<U8>(5774226u, 0);
    if (!(word0 | U32(load<U8>(5774230u, 0)))) goto branch917;
    if (!load<U8>(5322832u, 0)) {
        indirect410(5322404u, 421392u);
        store<U8>(5322832u, 0, 1u);
    }
    if (!load<U8>(5323264u, 0)) {
        browserhooks403(5322836u, 5322404u, 8.0f, 0u, 0u, 10.0f);
        store<U8>(5323264u, 0, 1u);
    }
    if (!load<U8>(5323696u, 0)) {
        browserhooks403(5323268u, 5322836u, 6.0f, 1u, 1u, 1.0f);
        store<U8>(5323696u, 0, 1u);
    }
    store<U64>(scratch7, 448, load<U64>(value11, 16));
    store<U64>(scratch7, 440, load<U64>(value11, 8));
    store<U64>(scratch7, 432, load<U64>(value11, 0));
    store<U8>(value11, 48, 1u);
    store<U64>(value11, 16, 0ull);
    store<U64>(value11, 8, 4575657221408423936ull);
    store<U64>(value11, 0, 1065353216ull);
    recordwriters797(value13, value11);
    arg1 = load<U32>(value19, 0);
    value8 = arg1 + 84u;
    arg4 = load<U32>(arg1, 84);
    arg5 = load<U32>(arg1, 328);
    word0 = arg5;
    value5 = load<U32>(arg1, 172);
    word1 = value5;
    if (word0 <= word1) {
        word2 = load<U32>(arg1, 688);
        word0 = U32(word2 < U32(U32(arg4 > arg5) ? arg5 : arg4)) ? (arg1 + 688u) : U32(U32(arg4 < arg5) ? value8 : (arg1 + 328u));
        goto done921;
    }
    word2 = load<U32>(arg1, 688);
    word0 = U32(word2 < U32(U32(arg4 > value5) ? value5 : arg4)) ? (arg1 + 688u) : U32(U32(arg4 < value5) ? value8 : (arg1 + 172u));
done921:;
    value17 = word0;
    value8 = load<U32>(word0, 0);
    if (!value8) goto branch923;
    value9 = 0u;
repeat924:;
    word0 = load<U32>(value17, 8) + (value9 << 2);
    word0 = load<U32>(word0, 0);
    arg1 = load<U32>(word0, 0);
    store<U32>(scratch7, 928, 16458u);
    arg4 = load<U32>(arg1, 57);
    store<U16>(scratch7, 242, 0u);
    store<U8>(scratch7, 240, (arg4 & 74u));
    arg4 = (arg4 >> 8) & 64u;
    store<U8>(scratch7, 241, arg4);
    if ((comparebytes((scratch7 + 240u), (scratch7 + 928u), 4u))) goto done925;
    value12 = 0u;
    arg5 = 0u;
    if (arg4) {
        arg4 = load<U32>(arg1, 28);
        value46 = (U64(((arg4 & 32767u) ^ (arg4 >> 15)))) * 3432918353ull;
        value46 = (value46 >> (32ull & 63)) ^ value46;
        value47 = (value46 & 127ull) * 72340172838076673ull;
        arg5 = U32(value46) >> 7;
        value5 = load<U32>(arg1, 0);
        scratch15 = load<U32>(value5, 668);
        value10 = load<U32>(value5, 676);
        value5 = load<U32>(value5, 664);
        value16 = 0u;
    repeat927:;
        arg5 = arg5 & value10;
        value46 = (load<U64>((value5 + arg5), 0u)) ^ value47;
        value46 = ((value46 ^ 18446744073709551615ull) & (value46 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value46)) {
            do {
                value14 = scratch15 + ((((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + arg5) & value10) << 3);
                word0 = value14;
                if (load<U32>(word0, 0) == arg4) goto done928;
                value46 = (value46 - 1ull) & value46;
                wide0 = value46;
            } while (wide0 != 0ull);
        }
        value16 = value16 + 8u;
        arg5 = value16 + arg5;
        goto repeat927;
    done928:;
        arg5 = load<U32>(value14, 4);
    }
    arg4 = load<U32>(arg1, 84);
    value5 = load<U32>(value19, 0);
    word0 = value5;
    if (!load<U32>(word0, 576)) goto done931;
    word0 = load<U32>(value5, 584);
    value5 = load<U32>(word0, 0);
    word0 = value5;
    if (!word0) goto done931;
    value12 = load<U32>(value5, 12);
done931:;
    if (value12 == load<U32>(arg4, 0)) goto done925;
    value10 = load<U32>(arg1, 68);
    arg1 = load<U32>(arg1, 76);
    store<U64>(scratch7, 944, load<U64>(value11, 16));
    store<U64>(scratch7, 936, load<U64>(value11, 8));
    store<U64>(scratch7, 928, load<U64>(value11, 0));
    if (!load<U8>(arg4, 352)) {
        mathusers452(arg4);
    }
    arg3 = load<F64>(arg4, 360);
    value40 = load<F64>(arg4, 368);
    store<U8>(value11, 48, 1u);
    value34 = load<F32>(value11, 20);
    value29 = value34 * 0.0f;
    value28 = load<F32>(value11, 4);
    value31 = load<F32>(value11, 12);
    value27 = value29 + ((value28 * 0.0f) + value31);
    store<F32>(value11, 12, value27);
    value35 = load<F32>(value11, 16);
    value30 = value35 * 0.0f;
    value32 = load<F32>(value11, 0);
    value33 = load<F32>(value11, 8);
    value26 = value30 + ((value32 * 0.0f) + value33);
    store<F32>(value11, 8, value26);
    value29 = value29 + (value28 + (value31 * 0.0f));
    store<F32>(value11, 4, value29);
    value30 = value30 + (value32 + (value33 * 0.0f));
    store<F32>(value11, 0, value30);
    real1 = value34;
    value34 = F32(arg3);
    real3 = value31;
    value31 = F32(value40);
    value28 = real1 + ((value28 * value34) + (real3 * value31));
    store<F32>(value11, 20, value28);
    value31 = value35 + ((value32 * value34) + (value33 * value31));
    store<F32>(value11, 16, value31);
    if (!load<U8>(arg1, 32)) {
        value32 = load<F32>(arg1, 16);
        goto done933;
    }
    arg3 = clockms();
    real0 = load<F32>(arg1, 16);
    value26 = load<F32>(arg1, 20);
    decimal1 = (arg3 - load<F64>(arg1, 24)) / 120.0;
    maximum8 = __builtin_wasm_max_f64(decimal1, 0.0);
    value32 = F32((((F64((real0 - value26))) * __builtin_wasm_min_f64(maximum8, 1.0)) + F64(value26)));
    value28 = load<F32>(value11, 20);
    value27 = load<F32>(value11, 12);
    value29 = load<F32>(value11, 4);
    value31 = load<F32>(value11, 16);
    value26 = load<F32>(value11, 8);
    value30 = load<F32>(value11, 0);
done933:;
    value35 = load<F32>(arg1, 92);
    value36 = value28 * 0.0f;
    value37 = value29 * 0.0f;
    value33 = value36 + (value37 + value27);
    store<F32>(value11, 12, value33);
    value38 = value31 * 0.0f;
    value39 = value30 * 0.0f;
    value34 = value38 + (value39 + value26);
    store<F32>(value11, 8, value34);
    value29 = value36 + (value29 + (value27 * 0.0f));
    store<F32>(value11, 4, value29);
    value30 = value38 + (value30 + (value26 * 0.0f));
    store<F32>(value11, 0, value30);
    real1 = value28;
    value28 = 10.0f - (value32 * value35);
    value27 = real1 + (value37 + (value28 * value27));
    store<F32>(value11, 20, value27);
    value28 = value31 + (value39 + (value26 * value28));
    store<F32>(value11, 16, value28);
    value26 = load<F32>(value13, 12);
    store<U8>(value11, 48, 1u);
    value31 = value29 * 0.0f;
    value32 = value33 * 0.0f;
    value35 = value27 + (value31 + value32);
    value27 = value27 * 0.0f;
    value26 = 1.0f / value26;
    value29 = value27 + ((value29 * value26) + value32);
    value32 = value29 * 0.0f;
    value27 = value27 + (value31 + (value33 * value26));
    store<F32>(value11, 20, (value35 + (value32 + (value27 * -16.0f))));
    value31 = value30 * 0.0f;
    value33 = value34 * 0.0f;
    value36 = value28 + (value31 + value33);
    value28 = value28 * 0.0f;
    value30 = value28 + ((value30 * value26) + value33);
    value33 = value30 * 0.0f;
    value26 = value28 + (value31 + (value34 * value26));
    store<F32>(value11, 16, (value36 + (value33 + (value26 * -16.0f))));
    value28 = value35 * 0.0f;
    store<F32>(value11, 12, (value28 + (value32 + value27)));
    value31 = value36 * 0.0f;
    store<F32>(value11, 8, (value31 + (value33 + value26)));
    store<F32>(value11, 4, (value28 + (value29 + (value27 * 0.0f))));
    store<F32>(value11, 0, (value31 + (value30 + (value26 * 0.0f))));
    store<U8>(scratch7, 242, 187u);
    store<U16>(scratch7, 240, 48059u);
    value16 = 187u;
    arg4 = load<U32>(value10, 0);
    arg1 = load<U32>(arg4, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) {
        value5 = 187u;
        value8 = 187u;
        goto done935;
    }
    value5 = 187u;
    value8 = 187u;
    word0 = load<U32>(arg1, 584);
    scratch18 = load<U32>(word0, 0);
    word0 = scratch18;
    if (!word0) goto done935;
    if (!load<U32>(arg1, 1028)) goto done938;
    word0 = load<U32>((arg1 + 1036u), 0u);
    scratch15 = load<U32>(word0, 0);
    word0 = scratch15;
    if (!word0) goto done938;
    if (!(U32(load<U8>(arg4, 58)) & 64u)) goto done938;
    value14 = load<U32>(arg4, 28);
    value46 = (U64(((value14 & 32767u) ^ (value14 >> 15)))) * 3432918353ull;
    value46 = (value46 >> (32ull & 63)) ^ value46;
    value47 = (value46 & 127ull) * 72340172838076673ull;
    value5 = U32(value46) >> 7;
    value22 = load<U32>(arg1, 668);
    value20 = load<U32>(arg1, 676);
    value23 = load<U32>(arg1, 664);
    value12 = 0u;
repeat939:;
    value5 = value5 & value20;
    value46 = (load<U64>((value23 + value5), 0u)) ^ value47;
    value46 = ((value46 ^ 18446744073709551615ull) & (value46 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value46)) {
        do {
            value21 = value22 + ((((U32(U64(__builtin_ctzg(value46, 64))) >> 3) + value5) & value20) << 3);
            word0 = value21;
            if (load<U32>(word0, 0) == value14) goto done940;
            value46 = (value46 - 1ull) & value46;
            wide0 = value46;
        } while (wide0 != 0ull);
    }
    value12 = value12 + 8u;
    value5 = value12 + value5;
    goto repeat939;
done940:;
    value12 = load<U32>(value21, 4);
    word0 = value12;
    if (!word0) goto done938;
    word0 = load<U32>(value12, 28);
    value5 = load<U8>(value12, 35);
    value23 = S32((value5 << 24)) >> (24 & 31);
    value20 = S32(value23) < 0;
    value22 = value20 ? word0 : value5;
    word0 = value22;
    word1 = load<U32>((scratch15 + 5172u), 0u);
    value14 = load<U8>(scratch15, 5179);
    word2 = value14;
    value14 = S32(S8(value14)) < 0;
    word3 = value14;
    if (word0 != (word3 ? word1 : word2)) goto done938;
    value12 = value12 + 24u;
    word0 = load<U32>(scratch15, 5168);
    value14 = value14 ? word0 : (scratch15 + 5168u);
    if (!value20) {
        if (!value23) goto done943;
        do {
            word0 = load<U8>(value12, 0);
            if (word0 != U32(load<U8>(value14, 0))) goto done938;
            ++value14;
            ++value12;
            --value5;
        } while (value5);
        goto done943;
    }
    if (!value22) goto done943;
    word0 = 187u;
    word1 = load<U32>(value12, 0);
    if ((comparebytes((value20 ? word1 : value12), value14, value22))) goto done937;
done943:;
    store<U8>(scratch7, 242, U32(load<U8>(442970u, 0)));
    store<U16>(scratch7, 240, U32(load<U16>(442968u, 0)));
    value8 = 31u;
    value16 = 222u;
    word0 = 219u;
    goto done937;
done938:;
    word0 = 187u;
done937:;
    value5 = word0;
    if (!load<U32>(arg1, 1096)) goto done946;
    word0 = load<U32>((arg1 + 1104u), 0u);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done946;
    value12 = 0u;
    if (!(U32(load<U8>(arg1, 204)) & 1u)) goto done947;
    scratch15 = load<U32>(arg1, 12);
    word0 = scratch15;
    if (word0 < 32768u) goto done947;
    word0 = load<U32>(arg1, 0);
    word0 = (load<U32>(word0, 0) + ((scratch15 >> 7) & 252u)) + 1504u;
    value14 = load<U32>(word0, 0);
    word0 = value14;
    if (!word0) goto done947;
    value14 = value14 + ((scratch15 & 511u) * 408u);
    word1 = value14;
    if ((scratch15 ^ load<U32>(word1, 28)) > 32767u) goto done947;
    value12 = load<U32>(value14, 68);
    value12 = U32(U32(value12 != 0u) & U32(value10 == value12));
done947:;
    if (!(U32(load<U8>(arg1, 205)) & 1u)) goto done948;
    scratch15 = load<U32>(arg1, 16);
    word0 = scratch15;
    if (word0 < 32768u) goto done948;
    word0 = load<U32>(arg1, 0);
    word0 = (load<U32>(word0, 0) + ((scratch15 >> 7) & 252u)) + 1504u;
    value14 = load<U32>(word0, 0);
    word0 = value14;
    if (!word0) goto done948;
    value14 = value14 + ((scratch15 & 511u) * 408u);
    word1 = value14;
    if ((scratch15 ^ load<U32>(word1, 28)) > 32767u) goto done948;
    scratch15 = load<U32>(value14, 68);
    value12 = scratch15 ? U32(U32(scratch15 == value10) ? 1u : value12) : value12;
done948:;
    if (!(U32(load<U8>(arg1, 206)) & 1u)) goto done949;
    scratch15 = load<U32>(arg1, 20);
    word0 = scratch15;
    if (word0 < 32768u) goto done949;
    word0 = load<U32>(arg1, 0);
    word0 = (load<U32>(word0, 0) + ((scratch15 >> 7) & 252u)) + 1504u;
    value14 = load<U32>(word0, 0);
    word0 = value14;
    if (!word0) goto done949;
    value14 = value14 + ((scratch15 & 511u) * 408u);
    word1 = value14;
    if ((scratch15 ^ load<U32>(word1, 28)) > 32767u) goto done949;
    scratch15 = load<U32>(value14, 68);
    value12 = scratch15 ? U32(U32(scratch15 == value10) ? 1u : value12) : value12;
done949:;
    if (!(U32(load<U8>(arg1, 207)) & 1u)) goto done951;
    scratch15 = load<U32>(arg1, 24);
    word0 = scratch15;
    if (word0 < 32768u) goto done951;
    word0 = load<U32>(arg1, 0);
    word0 = (load<U32>(word0, 0) + ((scratch15 >> 7) & 252u)) + 1504u;
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done951;
    arg1 = arg1 + ((scratch15 & 511u) * 408u);
    word0 = arg1;
    if ((load<U32>(word0, 28) ^ scratch15) > 32767u) goto done951;
    arg1 = load<U32>(arg1, 68);
    word0 = arg1;
    if (!(U32(word0 != 0u) & U32(arg1 == value10))) {
    done951:;
        if (!value12) goto done946;
    }
    store<U8>(scratch7, 242, U32(load<U8>(442973u, 0)));
    store<U16>(scratch7, 240, U32(load<U16>(442971u, 0)));
    value8 = 255u;
    value5 = 148u;
    value16 = 201u;
done946:;
    if (load<U32>(scratch18, 12) == arg4) goto done952;
    value10 = load<U32>(scratch18, 80);
    word0 = value10;
    if (!word0) goto done935;
    arg1 = load<U32>(scratch18, 88);
    value10 = arg1 + (value10 * 12u);
    do {
        if (load<U32>(arg1, 0) == arg4) goto done952;
        arg1 = arg1 + 12u;
        word1 = arg1;
    } while (value10 != word1);
    goto done935;
done952:;
    store<U8>(scratch7, 242, U32(load<U8>(4429858u, 0)));
    store<U16>(scratch7, 240, U32(load<U16>(4429856u, 0)));
    value8 = 255u;
    value5 = 231u;
    value16 = 99u;
done935:;
    word0 = scratch7;
    arg3 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    arg3 = values379(((arg3 * arg3) * 255.0));
    if (U32(arg3 < 4294967296.0) & U32(arg3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(arg3);
        goto done954;
    }
    word1 = 0u;
done954:;
    arg1 = word1;
    store<U8>(word0, 42, word1);
    word0 = scratch7;
    arg3 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    arg3 = values379(((arg3 * arg3) * 255.0));
    if (U32(arg3 < 4294967296.0) & U32(arg3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(arg3);
        goto done956;
    }
    word1 = 0u;
done956:;
    store<U8>(word0, 857, word1);
    word0 = scratch7;
    arg3 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    arg3 = values379(((arg3 * arg3) * 255.0));
    if (U32(arg3 < 4294967296.0) & U32(arg3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(arg3);
        goto done958;
    }
    word1 = 0u;
done958:;
    store<U8>(word0, 856, word1);
    store<U8>(scratch7, 858, arg1);
    store<U16>(scratch7, 40, U32(load<U16>(scratch7, 856)));
    setfillcolor(value11, (scratch7 + 40u));
    arg1 = owners382(5323268u);
    word0 = arg1;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value11);
        word0 = load<U32>(value11, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5323656u, 0)));
    }
    store<U8>(scratch7, 38, U32(load<U8>(scratch7, 242)));
    store<U16>(scratch7, 36, U32(load<U16>(scratch7, 240)));
    setfillcolor(value11, (scratch7 + 36u));
    arg1 = owners382(5322836u);
    word0 = arg1;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value11);
        word0 = load<U32>(value11, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5323224u, 0)));
    }
    arg1 = arg5 + 44u;
    buffers842(arg1, (arg5 + 12u));
    if (load<F32>(arg5, 88) == 30.0f) goto done962;
    store<U32>(arg5, 88, 1106247680u);
    if (load<U8>(arg5, 48)) {
        store<U8>(arg5, 48, 0u);
    }
    if (!load<U8>(arg5, 60)) goto done962;
    store<U8>(arg5, 60, 0u);
done962:;
    value31 = paths389(arg1);
    value32 = load<F32>(arg5, 84);
    value26 = load<F32>(arg5, 88);
    store<U8>(value11, 48, 1u);
    value33 = load<F32>(value11, 20);
    value34 = value33 * 0.0f;
    value27 = load<F32>(value11, 4);
    value28 = load<F32>(value11, 12);
    store<F32>(value11, 12, (value34 + ((value27 * 0.0f) + value28)));
    value35 = load<F32>(value11, 16);
    value36 = value35 * 0.0f;
    value29 = load<F32>(value11, 0);
    value30 = load<F32>(value11, 8);
    store<F32>(value11, 8, (value36 + ((value29 * 0.0f) + value30)));
    store<F32>(value11, 4, (value34 + (value27 + (value28 * 0.0f))));
    store<F32>(value11, 0, (value36 + (value29 + (value30 * 0.0f))));
    real0 = value28;
    value28 = F32((((F64((F32((F64(value26) * -1.4))))) * 0.5) + -40.0));
    value34 = real0 * value28;
    word0 = value11;
    real1 = value33;
    real2 = value27;
    decimal3 = 0.0;
    real4 = value31;
    value26 = value26 * value32;
    value26 = value26 + value26;
    real5 = value26;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value26);
        goto done964;
    }
    word5 = 2147483648u;
done964:;
    value26 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 20, (real1 + ((real2 * value26) + value34)));
    store<F32>(value11, 16, (value35 + ((value29 * value26) + (value30 * value28))));
    paths401(arg1, value11);
    store<U64>(value11, 16, load<U64>(scratch7, 944));
    store<U64>(value11, 8, load<U64>(scratch7, 936));
    store<U64>(value11, 0, load<U64>(scratch7, 928));
    store<U8>(value11, 48, 1u);
    value8 = load<U32>(value17, 0);
done925:;
    ++value9;
    word0 = value9;
    if (word0 < value8) goto repeat924;
branch923:;
    store<U64>(value11, 0, load<U64>(scratch7, 432));
    store<U64>(value11, 16, load<U64>(scratch7, 448));
    store<U64>(value11, 8, load<U64>(scratch7, 440));
    store<U8>(value11, 48, 1u);
branch917:;
    value26 = F32(load<F64>(frame, 0));
    decimal0 = 0.0;
    arg1 = load<U32>(value19, 0);
    word1 = arg1;
    if (!load<U32>(word1, 576)) goto done966;
    decimal0 = 0.0;
    word1 = load<U32>(arg1, 584);
    arg1 = load<U32>(word1, 0);
    word1 = arg1;
    if (!word1) goto done966;
    decimal0 = 0.0;
    arg1 = load<U32>(arg1, 12);
    word1 = arg1;
    if (!word1) goto done966;
    word0 = load<U32>(arg1, 68);
    decimal0 = F64((F32((F64(U32(load<U8>(word0, 24))) / 255.0))));
    word2 = load<U32>(arg1, 64);
    word2 = load<U8>(word2, 12);
    decimal0 = word2 ? decimal0 : 0.0;
done966:;
    value40 = decimal0;
    arg3 = F64(load<F32>(5323700u, 0));
    value41 = expmone((F64(value26) * -0.006321630939469577));
    minimum34 = __builtin_wasm_min_f64((-value41), 1.0);
    value42 = U32(value41 > 0.0) ? 0.0 : minimum34;
    value41 = ((decimal0 - arg3) * value42) + arg3;
    if (!U32(value42 > 0.0)) goto done967;
    if (arg3 != value41) goto done967;
    value41 = nextfloat(arg3, value40);
done967:;
    value27 = F32(value41);
    store<F32>(5323700u, 0, value27);
    if (F64(value27) < 0.001) goto done968;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (U32(load<U8>(6245088u, 0)) < 2u) goto done968;
    value26 = __builtin_wasm_min_f32(value26, 100.0f);
    value41 = F64(value26);
    arg3 = expmone((value41 * -0.0030775976632530346));
    word0 = copymemory((scratch7 + 928u), 5323704u, 800u);
    minimum35 = __builtin_wasm_min_f64((-arg3), 1.0);
    value42 = U32(arg3 > 0.0) ? 0.0 : minimum35;
    value43 = powerof(0.999, value41);
    value44 = (value43 + -1.0) / -0.0010000000000000009;
    arg5 = 0u;
    do {
        arg1 = (scratch7 + 928u) + (arg5 << 3);
        value27 = load<F32>(arg1, 4);
        arg4 = (urem(((arg5 + 99u) & 255u), 100u)) << 3;
        value28 = load<F32>((arg4 + 5323708u), 0u);
        ++arg5;
        value5 = (urem((arg5 & 255u), 100u)) << 3;
        value29 = load<F32>((value5 + 5323708u), 0u);
        value30 = load<F32>((value5 + 5323704u), 0u);
        value31 = load<F32>(arg1, 0);
        value32 = load<F32>((arg4 + 5323704u), 0u);
        decimal2 = ((((F64(owners425(0.0f, 1.0f)) + -0.5) * 0.01) * value41) / 1000.0) + (F64(((value29 + (value28 + (value27 * 5.0f))) / 7.0f)));
        value45 = F64(F32(decimal2));
        value40 = F64((F32(((value44 * value45) + (F64(((value30 + (value31 + value32)) / 3.0f)))))));
        arg3 = ((0.0 - value40) * value42) + value40;
        arg4 = arg1 | 4u;
        if (!U32(value42 > 0.0)) goto done971;
        if (arg3 != value40) goto done971;
        arg3 = nextfloat(value40, 0.0);
    done971:;
        store<F32>(arg1, 0, F32(arg3));
        store<F32>(arg4, 0, (F32((value43 * value45))));
    } while (arg5 != 100u);
    word0 = copymemory(5323704u, (scratch7 + 928u), 800u);
    arg5 = 0u;
    decimal1 = ((F64((value26 * 10.0f))) / 1000.0) + load<F64>(5324504u, 0);
    value40 = values453(decimal1, 6.283185307179586);
    store<F64>(5324504u, 0, value40);
    arg3 = load<F64>(value11, 168);
    store<U64>(scratch7, 448, load<U64>(value11, 16));
    store<U64>(scratch7, 440, load<U64>(value11, 8));
    store<U64>(scratch7, 432, load<U64>(value11, 0));
    value40 = trigcosine(value40);
    decimal0 = F64(load<F32>(5323700u, 0)) * 0.9;
    value40 = (value40 * -0.5) + 0.5;
    minimum36 = __builtin_wasm_min_f64(value40, 1.0);
    value40 = U32(value40 < 0.0) ? 0.0 : minimum36;
    value40 = decimal0 * (F64((F32((((1.0 - value40) * 0.800000011920929) + value40)))));
    if (value40 != 1.0) {
        value40 = arg3 * value40;
        minimum37 = __builtin_wasm_min_f64(value40, 1.0);
        value40 = U32(value40 < 0.0) ? 0.0 : minimum37;
        store<F64>(value11, 168, value40);
        setopacity(load<U32>(value11, 228), F32(value40));
    }
    store<U8>(scratch7, 34, 219u);
    store<U8>(scratch7, 210, 219u);
    store<U16>(scratch7, 208, 30414u);
    store<U16>(scratch7, 32, 30414u);
    setfillcolor(value11, (scratch7 + 32u));
    beginpath(load<U32>(value11, 228));
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    applytransform(value11);
    value30 = 0.0f;
    rectpath(load<U32>(value11, 228), 0.0f, 0.0f, F32(S32(arg1)), F32(S32(arg4)));
    closepath(load<U32>(value11, 228));
    arg1 = 0u;
    if (load<U32>(value11, 228) != 4294967295u) {
        arg5 = load<U32>(value11, 220);
        arg1 = load<U32>(value11, 224);
    }
    value26 = viewscale(arg5, arg1);
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    store<U8>(value11, 48, 1u);
    value32 = load<F32>(value11, 20);
    value33 = value32 * 0.0f;
    value27 = load<F32>(value11, 4);
    value28 = load<F32>(value11, 12);
    store<F32>(value11, 12, (value33 + ((value27 * 0.0f) + value28)));
    value34 = load<F32>(value11, 16);
    value35 = value34 * 0.0f;
    value29 = load<F32>(value11, 0);
    value31 = load<F32>(value11, 8);
    store<F32>(value11, 8, (value35 + ((value29 * 0.0f) + value31)));
    store<F32>(value11, 4, (value33 + (value27 + (value28 * 0.0f))));
    store<F32>(value11, 0, (value35 + (value29 + (value31 * 0.0f))));
    real1 = value32;
    real2 = value27;
    value27 = F32(S32(arg1));
    real3 = value27;
    value32 = F32((F64(S32(arg1)) * 0.7));
    real5 = value27;
    value27 = value26 * -200.0f;
    value33 = real5 + value27;
    value32 = U32(value32 > value33) ? value32 : value33;
    value33 = (real3 - value32) * 0.5f;
    real3 = value28;
    value28 = F32(S32(arg4));
    value35 = F32((F64(S32(arg4)) * 0.7));
    value27 = value27 + value28;
    value27 = U32(value27 < value35) ? value35 : value27;
    value28 = (value28 - value27) * 0.5f;
    store<F32>(value11, 20, (real1 + ((real2 * value33) + (real3 * value28))));
    store<F32>(value11, 16, (value34 + ((value29 * value33) + (value31 * value28))));
    store<U8>((scratch7 + 1334u), 0u, 0u);
    store<U32>((scratch7 + 1304u), 0u, (scratch7 + 1240u));
    store<U32>((scratch7 + 1228u), 0u, (scratch7 + 1196u));
    store<U64>((scratch7 + 1308u), 0u, 137438953472ull);
    store<U64>((scratch7 + 1232u), 0u, 274877906944ull);
    store<U8>((scratch7 + 1352u), 0u, 0u);
    store<U8>((scratch7 + 1344u), 0u, 0u);
    store<U16>(scratch7, 1332, 0u);
    store<U32>(scratch7, 1328, 4294967295u);
    store<U16>(scratch7, 1316, 0u);
    store<U64>(scratch7, 1188, 274877906944ull);
    store<U8>(scratch7, 1348, 0u);
    store<U8>(scratch7, 1336, 0u);
    store<U64>(scratch7, 1320, 4ull);
    arg1 = scratch7 + 928u;
    store<U32>(scratch7, 1184, arg1);
    value40 = F64((value26 * 200.0f));
    owners1003(arg1, 0.0, 0.0, F64(value32), F64(value27), value40, value40, value40, value40);
    owners1285((scratch7 + 824u), arg1, 1u);
    arg1 = load<U32>(scratch7, 828);
    if (arg1) {
        value30 = load<F32>(arg1, 40);
    }
    arg5 = 99u;
    do {
        if (!(recordreaders739(arg1, ((value30 * F32(arg5)) / 100.0f), (scratch7 + 240u), (scratch7 + 856u)))) goto branch976;
        real0 = load<F32>(scratch7, 244);
        real2 = load<F32>(scratch7, 856) * 1000.0f;
        value28 = load<F32>(((arg5 << 3) + 5323704u), 0u);
        value27 = real0 + (value26 * (real2 * value28));
        real0 = load<F32>(scratch7, 240);
        value28 = real0 - (value26 * ((load<F32>(scratch7, 860) * 1000.0f) * value28));
        applytransform(value11);
        arg4 = load<U32>(value11, 228);
        if (arg5 == 99u) {
            movepath(arg4, value28, value27);
            goto done977;
        }
        linepath(arg4, value28, value27);
    done977:;
        --arg5;
        word0 = arg5;
    } while (word0 < 100u);
branch976:;
    closepath(load<U32>(value11, 228));
    fillpath(load<U32>(value11, 228));
    if (!arg1) goto done979;
    arg4 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg4 - 1u));
    if (arg4 != 1u) goto done979;
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done979:;
    arg1 = load<U32>(scratch7, 824);
    store<U32>(scratch7, 824, 0u);
    if (arg1) {
        arg4 = load<U32>(arg1, 48);
        if (arg4) {
            freeblock(arg4);
        }
        arg4 = load<U32>(arg1, 32);
        if (arg4) {
            freeblock(arg4);
        }
        arg4 = load<U32>(arg1, 0);
        word0 = arg4;
        if (!word0) goto done983;
        arg5 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (arg5 - 1u));
        if (arg5 != 1u) goto done983;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done983:;
        freeblock(arg1);
    }
    if (!load<U8>(scratch7, 1352)) goto done984;
    arg1 = load<U32>(scratch7, 1348);
    word0 = arg1;
    if (word0 == 4294967295u) goto done984;
    releasepathid(arg1);
    store<U32>(scratch7, 1348, 4294967295u);
done984:;
    if (!load<U8>(scratch7, 1344)) goto done985;
    arg1 = load<U32>(scratch7, 1336);
    word0 = arg1;
    if (!word0) goto done985;
    arg4 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg4 - 1u));
    if (arg4 != 1u) goto done985;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done985:;
    if (!(U32(load<U8>(scratch7, 1312)) & 1u)) goto done986;
    arg1 = load<U32>(scratch7, 1304);
    word0 = arg1;
    if (!word0) goto done986;
    freeblock(arg1);
done986:;
    if (!(U32(load<U8>(scratch7, 1236)) & 1u)) goto done987;
    arg1 = load<U32>(scratch7, 1228);
    word0 = arg1;
    if (!word0) goto done987;
    freeblock(arg1);
done987:;
    if (!(U32(load<U8>(scratch7, 1192)) & 1u)) goto done988;
    arg1 = load<U32>(scratch7, 1184);
    word0 = arg1;
    if (!word0) goto done988;
    freeblock(arg1);
done988:;
    store<U64>(value11, 0, load<U64>(scratch7, 432));
    store<U64>(value11, 16, load<U64>(scratch7, 448));
    store<U64>(value11, 8, load<U64>(scratch7, 440));
    store<U8>(value11, 48, 1u);
    minimum38 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum38;
    store<F64>(value11, 168, arg3);
    setopacity(load<U32>(value11, 228), F32(arg3));
done968:;
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) goto done990;
    word0 = load<U32>(arg1, 584);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done990;
    arg1 = load<U32>(arg1, 12);
    word0 = arg1;
    if (!word0) goto done990;
    arg1 = load<U32>(arg1, 68);
    word0 = arg1;
    if (!word0) goto done990;
    arg5 = (U32(load<U8>(arg1, 22)) & 2u) >> 1;
    arg1 = U32(load<U8>(5324512u, 0));
    goto done989;
done990:;
    arg1 = load<U8>(5324512u, 0);
    arg5 = U32(arg1 != 0u);
done989:;
    if (!arg5) goto done991;
    if ((arg1 & 255u)) goto done991;
    store<F64>(value13, 88, clockms());
    if (load<U8>(value13, 96)) goto done991;
    store<U8>(value13, 96, 1u);
done991:;
    store<U8>(5324512u, 0, arg5);
    if (!arg5) goto done992;
    arg3 = load<F64>(value11, 168);
    value40 = arg3 * 0.3;
    minimum39 = __builtin_wasm_min_f64(value40, 1.0);
    value40 = U32(value40 < 0.0) ? 0.0 : minimum39;
    store<F64>(value11, 168, value40);
    setopacity(load<U32>(value11, 228), F32(value40));
    if (U32(load<U8>(value11, 177)) != 12u) {
        store<U8>(value11, 177, 12u);
        setcomposite(load<U32>(value11, 228), 12u);
    }
    store<U8>(scratch7, 30, 255u);
    store<U8>(scratch7, 930, 255u);
    store<U16>(scratch7, 928, 65280u);
    store<U16>(scratch7, 28, 65280u);
    setfillcolor(value11, (scratch7 + 28u));
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    applytransform(value11);
    fillrect(load<U32>(value11, 228), 0.0f, 0.0f, F32(S32(arg1)), F32(S32(arg4)));
    if (load<U8>(value11, 177)) {
        store<U8>(value11, 177, 0u);
        setcomposite(load<U32>(value11, 228), 0u);
    }
    minimum40 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum40;
    store<F64>(value11, 168, arg3);
    setopacity(load<U32>(value11, 228), F32(arg3));
    time_ms10 = clockms();
    value26 = F32((((time_ms10 - load<F64>(value13, 88)) + -200.0) / 2000.0));
    minimum41 = __builtin_wasm_min_f32(value26, 1.0f);
    value26 = U32(value26 < 0.0f) ? 0.0f : minimum41;
    real0 = value26;
    if (real0 >= 1.0f) goto done992;
    arg3 = load<F64>(value11, 168);
    value26 = 1.0f - value26;
    real0 = value26;
    if (real0 != 1.0f) {
        value40 = arg3 * F64(value26);
        minimum42 = __builtin_wasm_min_f64(value40, 1.0);
        value40 = U32(value40 < 0.0) ? 0.0 : minimum42;
        store<F64>(value11, 168, value40);
        setopacity(load<U32>(value11, 228), F32(value40));
    }
    if (U32(load<U8>(value11, 177)) != 12u) {
        store<U8>(value11, 177, 12u);
        setcomposite(load<U32>(value11, 228), 12u);
    }
    store<U8>(scratch7, 26, 255u);
    store<U8>(scratch7, 434, 255u);
    store<U16>(scratch7, 432, 65280u);
    store<U16>(scratch7, 24, 65280u);
    setfillcolor(value11, (scratch7 + 24u));
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    applytransform(value11);
    fillrect(load<U32>(value11, 228), 0.0f, 0.0f, F32(S32(arg1)), F32(S32(arg4)));
    if (load<U8>(value11, 177)) {
        store<U8>(value11, 177, 0u);
        setcomposite(load<U32>(value11, 228), 0u);
    }
    store<U8>(scratch7, 22, 0u);
    store<U8>(scratch7, 242, 0u);
    store<U16>(scratch7, 240, 0u);
    store<U16>(scratch7, 20, 0u);
    setfillcolor(value11, (scratch7 + 20u));
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    applytransform(value11);
    fillrect(load<U32>(value11, 228), 0.0f, 0.0f, F32(S32(arg1)), F32(S32(arg4)));
    minimum43 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum43;
    store<F64>(value11, 168, arg3);
    setopacity(load<U32>(value11, 228), F32(arg3));
done992:;
    arg1 = load<U32>(value19, 0);
    word0 = arg1;
    if (!load<U32>(word0, 576)) goto done998;
    word0 = load<U32>(arg1, 584);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (!word0) goto done998;
    arg1 = load<U32>(arg1, 12);
    word0 = arg1;
    if (!word0) goto done998;
    word1 = load<U32>(arg1, 64);
    arg1 = load<U8>(word1, 12);
    value26 = F32((((F64((F32((F64(arg1) / -255.0))))) / 0.4) + 1.0));
    minimum44 = __builtin_wasm_min_f32(value26, 1.0f);
    value41 = F64((U32(value26 < 0.0f) ? 0.0f : minimum44));
    value40 = F64(load<F32>(5324516u, 0));
    decimal2 = F64(F32(load<F64>(frame, 0))) * -0.006321630939469577;
    arg3 = expmone(decimal2);
    minimum45 = __builtin_wasm_min_f64((-arg3), 1.0);
    value42 = U32(arg3 > 0.0) ? 0.0 : minimum45;
    arg3 = ((value41 - value40) * value42) + value40;
    if (!U32(value42 > 0.0)) goto done999;
    if (arg3 != value40) goto done999;
    arg3 = nextfloat(value40, value41);
done999:;
    value26 = F32(arg3);
    store<F32>(5324516u, 0, value26);
    arg3 = F64(value26);
    if (arg3 <= 0.0001) goto done998;
    value27 = F32((arg3 * 0.9));
    if (arg1) {
        arg3 = clockms();
        if (load<U8>(4648928u, 0)) {
            value40 = load<F64>(4648920u, 0);
            goto done1001;
        }
        if (!load<U8>(4648913u, 0)) {
            store<U32>(scratch7, 16, 0u);
            arg1 = browserint(4614215u, 303300u, (scratch7 + 16u));
            store<U8>(4648913u, 0, 1u);
            arg5 = arg1 != 0u;
            store<U8>(4648912u, 0, arg5);
            goto done1003;
        }
        arg5 = U32(load<U8>(4648912u, 0));
    done1003:;
        value40 = browserdouble(((arg5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value40);
    done1001:;
        decimal0 = values453(((arg3 - value40) * 0.0035), 6.283185307179586);
        value27 = F32((((((trigcosine(decimal0) * -0.5) + 0.5) * 0.2) + 0.8) * F64(value27)));
    }
    if (!load<U8>(5324524u, 0)) {
        applytransform(value11);
        word1 = load<U32>(value11, 228);
        arg1 = radialgradient(word1, 1.4142135381698608f);
        store<U32>(5324520u, 0, arg1);
        addgradientstop(arg1, 0.5656854510307312f, 0u, 0u, 0u, 0u);
        addgradientstop(load<U32>(5324520u, 0), 1.0f, 0u, 0u, 0u, 255u);
        store<U8>(5324524u, 0, 1u);
    }
    arg3 = load<F64>(value11, 168);
    if (value27 != 1.0f) {
        value40 = arg3 * F64(value27);
        minimum46 = __builtin_wasm_min_f64(value40, 1.0);
        value40 = U32(value40 < 0.0) ? 0.0 : minimum46;
        store<F64>(value11, 168, value40);
        setopacity(load<U32>(value11, 228), F32(value40));
    }
    store<U64>(scratch7, 944, load<U64>(value11, 16));
    store<U64>(scratch7, 936, load<U64>(value11, 8));
    store<U64>(scratch7, 928, load<U64>(value11, 0));
    store<U8>(value11, 76, 1u);
    word0 = load<U32>(value11, 228);
    setfillgradient(word0, load<U32>(5324520u, 0));
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    value34 = load<F32>(value11, 20);
    value32 = value34 * 0.0f;
    value26 = load<F32>(value11, 4);
    value27 = load<F32>(value11, 12);
    value28 = value32 + ((value26 * 0.0f) + value27);
    store<F32>(value11, 12, value28);
    value35 = load<F32>(value11, 16);
    value33 = value35 * 0.0f;
    value29 = load<F32>(value11, 0);
    value30 = load<F32>(value11, 8);
    value31 = value33 + ((value29 * 0.0f) + value30);
    store<F32>(value11, 8, value31);
    value32 = value32 + (value26 + (value27 * 0.0f));
    store<F32>(value11, 4, value32);
    value33 = value33 + (value29 + (value30 * 0.0f));
    store<F32>(value11, 0, value33);
    real1 = value34;
    value34 = F32((F64(S32(arg1)) * 0.5));
    real3 = value27;
    value27 = F32((F64(S32(arg4)) * 0.5));
    value26 = real1 + ((value26 * value34) + (real3 * value27));
    store<F32>(value11, 20, value26);
    value27 = value35 + ((value29 * value34) + (value30 * value27));
    store<F32>(value11, 16, value27);
    arg1 = load<U32>(value13, 20);
    arg4 = load<U32>(value13, 24);
    store<U8>(value11, 48, 1u);
    value29 = value32 * 0.0f;
    value30 = value28 * 0.0f;
    store<F32>(value11, 20, (value26 + (value29 + value30)));
    value34 = value33 * 0.0f;
    value35 = value31 * 0.0f;
    store<F32>(value11, 16, (value27 + (value34 + value35)));
    value26 = value26 * 0.0f;
    real3 = value28;
    value28 = F32((F64(S32(arg4)) * 0.5));
    store<F32>(value11, 12, (value26 + (value29 + (real3 * value28))));
    value27 = value27 * 0.0f;
    store<F32>(value11, 8, (value27 + (value34 + (value31 * value28))));
    real1 = value26;
    value26 = F32((F64(S32(arg1)) * 0.5));
    store<F32>(value11, 4, (real1 + ((value32 * value26) + value30)));
    store<F32>(value11, 0, (value27 + ((value33 * value26) + value35)));
    applytransform(value11);
    fillrect(load<U32>(value11, 228), -1.0f, -1.0f, 2.0f, 2.0f);
    store<U64>(value11, 16, load<U64>(scratch7, 944));
    store<U64>(value11, 8, load<U64>(scratch7, 936));
    store<U64>(value11, 0, load<U64>(scratch7, 928));
    store<U8>(value11, 48, 1u);
    minimum47 = __builtin_wasm_min_f64(arg3, 1.0);
    arg3 = U32(arg3 < 0.0) ? 0.0 : minimum47;
    store<F64>(value11, 168, arg3);
    setopacity(load<U32>(value11, 228), F32(arg3));
done998:;
    arg3 = F64(load<F32>(value13, 80));
    if (!U32(arg3 > 0.0001)) goto done362;
    value40 = load<F64>(value11, 168);
    decimal2 = load<F64>(frame, 0) * -0.0030775976632530346;
    value41 = expmone(decimal2);
    minimum48 = __builtin_wasm_min_f64((-value41), 1.0);
    value42 = U32(value41 > 0.0) ? 0.0 : minimum48;
    value41 = ((0.0 - arg3) * value42) + arg3;
    if (!U32(value42 > 0.0)) goto done1007;
    if (arg3 != value41) goto done1007;
    value41 = nextfloat(arg3, 0.0);
done1007:;
    value26 = F32(value41);
    store<F32>(value13, 80, value26);
    if (value26 != 1.0f) {
        arg3 = value40 * F64(value26);
        minimum49 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum49;
        store<F64>(value11, 168, arg3);
        setopacity(load<U32>(value11, 228), F32(arg3));
    }
    store<U8>(scratch7, 14, 0u);
    store<U8>(scratch7, 194, 0u);
    store<U16>(scratch7, 192, 0u);
    store<U16>(scratch7, 12, 0u);
    setfillcolor(value11, (scratch7 + 12u));
    arg1 = load<U32>(frame, 12);
    arg4 = load<U32>(frame, 16);
    applytransform(value11);
    fillrect(load<U32>(value11, 228), 0.0f, 0.0f, F32(S32(arg1)), F32(S32(arg4)));
    minimum50 = __builtin_wasm_min_f64(value40, 1.0);
    arg3 = U32(value40 < 0.0) ? 0.0 : minimum50;
    store<F64>(value11, 168, arg3);
    setopacity(load<U32>(value11, 228), F32(arg3));
done362:;
    arg1 = copymemory(value11, value25, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(scratch7, 1728);
    if (arg2) {
        arg1 = copymemory(arg2, ((frame + 24u) | 4u), 178u);
        beginpath(load<U32>(arg1, 228));
        restorecanvas(load<U32>(arg1, 228));
    }
    store<U64>(6236048u, 0, load<U64>(frame, 216));
    store<U8>(6236056u, 0, U32(load<U8>(frame, 224)));
    clientmem::popframe(frame, 256);
}

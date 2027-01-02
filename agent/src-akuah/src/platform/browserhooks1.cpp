#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 380
void browserhooks380(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 allocatedblock;
    F64 value5 = 0;
    F64 magnitude;
    U64 wide0;
    value2 = load<U32>(arg1, 4);
    if (S32(value2) < S32((load<U32>(arg1, 8) >> 1))) {
        word0 = load<U32>(arg1, 0) + value2;
        store<U8>(word0, 0, U32(load<U8>(arg2, 0)));
        goto done5;
    }
    if (!(value2 == 2147483647u)) {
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
            value3 = U32(U32(S64(wide0) < S64(2147483639ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 2147483647u);
        }
        value2 = U32(value3 > 32768u) ? 4095u : 7u;
        word1 = value2;
        value2 = value2 ^ 4294967295u;
        value3 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
        allocatedblock = allocblock(value3);
        if ((allocatedblock ? 0u : value3)) goto done3;
        if (!allocatedblock) goto done2;
        value4 = load<U32>(arg1, 4);
        store<U8>((allocatedblock + value4), 0u, U32(load<U8>(arg2, 0)));
        if (value4) {
            word1 = load<U32>(arg1, 0);
            word0 = copymemory(allocatedblock, word1, value4);
        }
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done11;
        arg2 = load<U32>(arg1, 0);
        if (!arg2) goto done11;
        freeblock(arg2);
    done11:;
        store<U32>(arg1, 0, allocatedblock);
        store<U32>(arg1, 8, U32(U32(U32(U32(value3 < 2147483647u) ? value3 : 2147483647u) << 1) | 1u));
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

// 原函式 395
void browserhooks395(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    U32 allocatedblock;
    F64 value4 = 0;
    F64 magnitude;
    U64 wide0;
    value2 = load<U32>(arg1, 4);
    if (S32(value2) < S32((load<U32>(arg1, 8) >> 1))) {
        word0 = load<U32>(arg1, 0) + (value2 << 3);
        store<U64>(word0, 0, load<U64>(arg2, 0));
        goto done5;
    }
    if (!(S32(value2) >= 536870911)) {
        value3 = value2 + 1u;
        if (S32(value2) >= 0) {
            value4 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value4);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value4);
                goto done8;
            }
            wide0 = 9223372036854775808ull;
        done8:;
            word0 = U32(S64(wide0) < S64(536870903ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 536870911u;
            goto done7;
        }
        word0 = value3;
    done7:;
        value2 = word0 << 3;
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value2 + value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value2 > value3) ? value2 : (word1 & value3);
        allocatedblock = allocblock(value3);
        if ((allocatedblock ? 0u : value3)) goto done3;
        if (!allocatedblock) goto done2;
        word0 = allocatedblock + (load<U32>(arg1, 4) << 3);
        store<U64>(word0, 0, load<U64>(arg2, 0));
        arg2 = load<U32>(arg1, 4) << 3;
        if (arg2) {
            word1 = load<U32>(arg1, 0);
            word0 = copymemory(allocatedblock, word1, arg2);
        }
        arg2 = (value3 >> 2) | 1u;
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done11;
        value3 = load<U32>(arg1, 0);
        if (!value3) goto done11;
        freeblock(value3);
    done11:;
        store<U32>(arg1, 8, arg2);
        store<U32>(arg1, 0, allocatedblock);
    done5:;
        store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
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

// 原函式 398
U32 browserhooks398(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    value1 = load<U32>(input, 8);
    value2 = load<U32>(input, 0);
    if (value2) {
        value3 = value1 + (value2 * 240u);
    repeat4:;
        value4 = load<U32>(value1, 228);
        if (value4 != 4294967295u) {
            value2 = load<U32>(value1, 200);
            if (value2) {
                store<U32>(value2, 196, load<U32>(value1, 196));
                goto done6;
            }
            if (load<U32>(clientmem::activehead, 0) != value1) goto done6;
            store<U32>(clientmem::activehead, 0, load<U32>(value1, 196));
        done6:;
            value5 = load<U32>(value1, 196);
            if (value5) {
                store<U32>(value5, 200, value2);
            }
            store<U64>(value1, 196, 0ull);
            releasecanvasid(value4);
            store<U32>(value1, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(value1, 196)) goto done9;
        if (load<U32>(value1, 200)) goto done9;
        if (load<U32>(clientmem::activehead, 0) == value1) goto done9;
        value1 = value1 + 240u;
        if (!(value1 == value3)) {
            goto repeat4;
        done9:;
            abortapp();
            __builtin_trap();
        }
        value1 = load<U32>(input, 8);
    }
    store<U32>(input, 0, 0u);
    freeblock(value1);
    return input;
}

// 原函式 402
U32 browserhooks402(U32 arg1, U32 arg2, U32 arg3, F32 arg4, U32 arg5, F32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, word0;
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 4, 0u);
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 16, 0u);
    if (arg3 < 4294967280u) {
        if (arg3 >= 11u) {
            value8 = (arg3 + 16u) & 4294967280u;
            value7 = newblock(value8);
            store<U32>(arg1, 28, (value8 | 2147483648u));
            store<U32>(arg1, 20, value7);
            store<U32>(arg1, 24, arg3);
            goto done4;
        }
        value7 = arg1 + 20u;
        store<U8>(arg1, 31, arg3);
        if (arg3) {
        done4:;
            word0 = copymemory(value7, arg2, arg3);
        }
        store<U8>((arg3 + value7), 0u, 0u);
        store<U8>(arg1, 34, U32(load<U8>(arg5, 2)));
        store<U16>(arg1, 32, U32(load<U16>(arg5, 0)));
        store<U16>(arg1, 35, U32(load<U16>(arg7, 0)));
        store<U8>(arg1, 37, U32(load<U8>(arg7, 2)));
        store<F32>(arg1, 44, arg4);
        store<F32>(arg1, 40, arg6);
        return arg1;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 403
void browserhooks403(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, F32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    U32 word0, word1, word2;
    F32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    F32 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    F32 value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0;
    F32 value48 = 0, value49 = 0, real0, real1, real2, real3;
    U64 value50 = 0, value51 = 0, value52 = 0, value53 = 0, value54 = 0, wide1;
    U64 wide0, wide2;
    F64 value55 = 0, value56 = 0, value57 = 0, decimal0, decimal1;
    F64 magnitude;
    frame = clientmem::pushframe(2096);
    arg4 = U32(U32(arg4 < 3u) ? (((arg4 << 2) & 12u) | 64u) : 64u);
    value33 = 4.0f;
    if (arg5 <= 2u) {
        value33 = arg5 ? 4.0f : (U32(arg6 >= 0.0f) ? arg6 : 4.0f);
        arg4 = arg4 | ((arg5 << 4) & 48u);
    }
    value10 = arg2 + 408u;
    if (load<U8>(arg2, 416)) {
        arg5 = load<U32>(value10, 0);
        goto done3;
    }
    owners471((frame + 560u), arg2, 0u);
    if (!load<U8>(arg2, 416)) goto done5;
    value7 = load<U32>(value10, 0);
    if (!value7) goto done5;
    arg5 = load<U32>(value7, 0);
    store<U32>(value7, 0, (arg5 - 1u));
    if (arg5 != 1u) goto done5;
    indirect371((value7 + 4u));
    freeblock(value7);
done5:;
    arg5 = load<U32>(frame, 560);
    store<U32>(frame, 560, 0u);
    store<U32>(arg2, 408, arg5);
    value7 = U32(load<U16>(frame, 564));
    store<U8>(arg2, 416, 1u);
    store<U16>(arg2, 412, value7);
done3:;
    store<U8>(frame, 462, 0u);
    store<U32>(frame, 432, (frame + 368u));
    value14 = frame + 356u;
    store<U32>(value14, 0, (frame + 324u));
    store<U64>(frame, 436, 137438953472ull);
    store<U64>(frame, 360, 274877906944ull);
    store<U16>(frame, 460, 0u);
    store<U32>(frame, 456, 4294967295u);
    store<U16>(frame, 444, 0u);
    store<U64>(frame, 316, 274877906944ull);
    store<U64>(frame, 448, 4ull);
    store<U32>(frame, 312, (frame + 56u));
    if (load<U8>(6563216u, 0)) {
        value8 = load<U32>(6563212u, 0);
        goto done6;
    }
    store<U8>(frame, 576, 0u);
    store<U64>(frame, 40, load<U64>(frame, 568));
    store<U32>(frame, 48, load<U32>(frame, 576));
    store<U8>(frame, 560, 0u);
    store<U64>(frame, 32, load<U64>(frame, 560));
    owners541((frame + 488u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 32u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value8 = load<U32>(frame, 488);
    store<U32>(6563212u, 0, value8);
done6:;
    if (arg5 == value8) {
        store<U8>(frame, 460, 0u);
        store<U32>(frame, 456, 4294967295u);
        store<U16>(frame, 444, 0u);
        store<U32>(frame, 436, 0u);
        store<U32>(frame, 360, 0u);
        store<U32>(frame, 316, 0u);
        store<U64>(frame, 448, 4ull);
        goto done8;
    }
    value30 = U32(arg3 >= 0.0f) ? arg3 : 0.0f;
    value34 = load<F32>(4611560u, 0);
    value31 = load<F32>(4611572u, 0);
    arg6 = (value34 * value34) + (value31 * value31);
    arg3 = arg6 - arg6;
    real0 = arg3;
    if (real0 == arg3) {
        real0 = __builtin_sqrtf(arg6);
        goto done11;
    }
    value55 = F64(value34);
    decimal0 = value55 * value55;
    value55 = F64(value31);
    real0 = F32((__builtin_sqrt((decimal0 + (value55 * value55)))));
done11:;
    value37 = real0;
    real0 = real0 - value37;
    value34 = load<F32>(4611564u, 0);
    value31 = load<F32>(4611576u, 0);
    arg6 = (value34 * value34) + (value31 * value31);
    arg3 = arg6 - arg6;
    real1 = arg3;
    if (real1 == arg3) {
        real1 = __builtin_sqrtf(arg6);
        goto done13;
    }
    value55 = F64(value34);
    decimal1 = value55 * value55;
    value55 = F64(value31);
    real1 = F32((__builtin_sqrt((decimal1 + (value55 * value55)))));
done13:;
    arg6 = real1;
    arg3 = real0 * real1;
    real0 = arg3;
    if (real0 == arg3) {
        arg6 = U32(arg6 > value37) ? arg6 : value37;
        real0 = arg6;
        if (real0 > 0.0f) goto done10;
    }
    arg6 = 1.0f;
done10:;
    store<F32>(frame, 480, value33);
    store<F32>(frame, 476, value30);
    store<F32>(frame, 472, arg6);
    store<U32>(frame, 484, (((arg4 << 12) | (arg4 >> 2)) & 196611u));
    if (load<U8>(6563224u, 0)) {
        arg4 = load<U32>(6563220u, 0);
        goto done16;
    }
    store<U8>(frame, 576, 0u);
    store<U64>(frame, 16, load<U64>(frame, 568));
    store<U32>(frame, 24, load<U32>(frame, 576));
    store<U8>(frame, 560, 0u);
    store<U64>(frame, 8, load<U64>(frame, 560));
    owners541((frame + 488u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    arg4 = load<U32>(frame, 488);
    store<U32>(6563220u, 0, arg4);
done16:;
    if (arg4) {
        store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    }
    store<U16>(frame, 468, 0u);
    store<U32>(frame, 464, arg4);
    value48 = load<F32>(frame, 476);
    if (!(!U32(value48 <= 0.0f))) goto branch23;
    value42 = value48 * 0.5f;
    if (value42 <= 0.0f) goto done19;
    value15 = load<U32>(frame, 484);
    arg5 = value15 >> 16;
    arg3 = load<F32>(frame, 472);
    value33 = load<F32>(frame, 480);
    value8 = U32(load<U8>(arg2, 412));
    value11 = load<U32>(arg2, 408);
    value54 = load<U64>(value11, 36);
    value53 = load<U64>(value11, 52);
    value52 = load<U64>(value11, 44);
    value51 = load<U64>(value11, 68);
    store<U64>(frame, 568, value51);
    value50 = load<U64>(value11, 60);
    store<U64>(frame, 560, value50);
    value7 = U32(load<U8>(value11, 88));
    arg4 = U32(load<U8>(value11, 89));
    store<U64>((frame + 1928u), 0u, value51);
    store<U64>(frame, 1912, value52);
    store<U64>(frame, 1904, value53);
    store<U64>(frame, 1896, value54);
    store<U64>(frame, 1920, value50);
    store<U8>(frame, 1936, value8);
    store<U8>((frame + 1939u), 0u, U32(load<U8>(frame, 490)));
    store<U8>(frame, 1948, 1u);
    store<U8>(frame, 1944, arg4);
    store<U32>(frame, 1940, value7);
    store<U16>(frame, 1937, U32(load<U16>(frame, 488)));
    store<U64>((frame + 1960u), 0u, 0ull);
    store<U64>(frame, 1952, 0ull);
    store<U8>(frame, 2024, 0u);
    if (!(recordwriters1409(value11, (frame + 1952u), (frame + 2024u), (frame + 2016u)))) goto done28;
    if (!load<U8>(frame, 2024)) goto done28;
    store<U8>(frame, 460, 0u);
    store<U32>(frame, 456, 4294967295u);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 360, 0u);
    store<U32>(frame, 316, 0u);
    store<U64>(frame, 448, 4ull);
    arg4 = U32(load<U8>(frame, 2016));
    value31 = load<F32>(frame, 1960);
    value30 = load<F32>(frame, 1952);
    word0 = (value31 - value30) < 0.0f;
    arg6 = load<F32>(frame, 1964);
    real1 = arg6;
    arg3 = load<F32>(frame, 1956);
    real2 = arg3;
    if (word0 != U32((real1 - real2) < 0.0f)) {
        arg4 = U32(load<U8>((arg4 + 4560036u), 0u));
    }
    value8 = arg3 > arg6;
    value38 = value8 ? arg3 : arg6;
    value35 = value42 + value38;
    store<F32>(frame, 500, value35);
    value7 = value30 > value31;
    value37 = value7 ? value30 : value31;
    value43 = value42 + value37;
    store<F32>(frame, 496, value43);
    value34 = value8 ? arg6 : arg3;
    value32 = value34 - value42;
    store<F32>(frame, 492, value32);
    value31 = value7 ? value31 : value30;
    arg3 = value31 - value42;
    store<F32>(frame, 488, arg3);
    switch (U32(U32((arg5 & 255u) ? arg5 : U32(U32(value33 < 1.4142135381698608f) ? 2u : arg5)) & 255u)) {
        case 0: goto done32;
        case 1: goto done30;
        case 2: goto done31;
        default: goto done20;
    }
done32:;
    word0 = recordwriters519((frame + 56u), (frame + 488u), (arg4 & 255u), 0u);
    goto done20;
done31:;
    value7 = frame + 312u;
    if (!(arg4 & 255u)) {
        value30 = value32;
        value46 = value30;
        real0 = value46;
        value33 = value43;
        value47 = value33;
        real0 = value47;
        value40 = value37;
        value43 = value40;
        real0 = value43;
        value44 = value35;
        value41 = value38;
        value32 = value41;
        real0 = value32;
        value39 = arg3;
        value45 = value34;
        value36 = value45;
        real0 = value36;
        arg6 = value31;
        real0 = arg6;
        goto done33;
    }
    arg6 = arg3;
    value40 = arg6;
    real0 = value40;
    value45 = value35;
    value41 = value45;
    real0 = value41;
    value46 = value38;
    value35 = value46;
    real0 = value35;
    value30 = value34;
    value44 = value30;
    real0 = value44;
    value47 = value37;
    arg3 = value47;
    real0 = arg3;
    value33 = value31;
    value39 = value33;
    real0 = value39;
    value36 = value32;
    real0 = value43;
done33:;
    value49 = real0;
    store<F32>(frame, 620, value36);
    store<F32>(frame, 612, value32);
    store<F32>(frame, 604, value44);
    store<F32>(frame, 596, value35);
    store<F32>(frame, 588, value41);
    store<F32>(frame, 580, value45);
    store<F32>(frame, 564, value30);
    store<F32>(frame, 560, arg6);
    store<F32>(frame, 616, value39);
    store<F32>(frame, 608, arg3);
    store<F32>(frame, 600, value49);
    store<F32>(frame, 592, value43);
    store<F32>(frame, 584, value47);
    store<F32>(frame, 576, value33);
    store<F32>(frame, 572, value46);
    store<F32>(frame, 568, value40);
    store<U64>(frame, 2064, load<U64>(frame, 560));
    store<U32>(frame, 456, 0u);
    browserhooks395(value7, (frame + 2064u));
    store<U8>(frame, 2032, 0u);
    browserhooks380(value14, (frame + 2032u));
    if (((U32(load<U8>(frame, 460)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 460, 0u);
    }
    store<U32>(frame, 448, 4u);
    arg5 = frame + 56u;
    recordwriters387(arg5);
    browserhooks1029(arg5, 7u, 7u, 0u);
    value7 = browserhooks421(value7, 7u);
    arg5 = (frame + 560u) | 8u;
    store<U64>(value7, 48, load<U64>(arg5, 48));
    store<U64>(value7, 40, load<U64>(arg5, 40));
    store<U64>(value7, 32, load<U64>(arg5, 32));
    store<U64>(value7, 24, load<U64>(arg5, 24));
    store<U64>(value7, 16, load<U64>(arg5, 16));
    store<U64>(value7, 8, load<U64>(arg5, 8));
    store<U64>(value7, 0, load<U64>(arg5, 0));
    word0 = load<U32>(frame, 364) >> 1;
    arg5 = load<U32>(frame, 360);
    if (S32((word0 - arg5)) >= 7) {
        value8 = load<U32>(frame, 356);
        goto done36;
    }
    if (S32(arg5) >= 2147483641) goto done24;
    value8 = arg5 + 7u;
    if (S32(arg5) >= (-6)) {
        value55 = F64(S32(value8)) * 1.5;
        magnitude = __builtin_fabs(value55);
        if (magnitude < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value55);
            goto done42;
        }
        wide0 = 9223372036854775808ull;
    done42:;
        value50 = wide0;
        value8 = 2147483647u;
        if (S64(value50) > S64(2147483638ull)) goto done40;
        value8 = (U32(value50) + 7u) & 4294967288u;
    }
    if (!value8) {
        value8 = 0u;
        value7 = 0u;
        goto done38;
    }
    word0 = 7u;
    if (!(value8 < 32769u)) {
    done40:;
        word0 = 4095u;
    }
    value7 = word0;
    arg5 = value7 ^ 4294967295u;
    value7 = U32(arg5 < value8) ? value8 : (arg5 & (value7 + value8));
    value8 = allocblock(value7);
    if ((value8 ? 0u : value7)) goto done25;
    if (!value8) goto done26;
    arg5 = load<U32>(frame, 360);
done38:;
    if (arg5) {
        word1 = load<U32>(frame, 356);
        word0 = copymemory(value8, word1, arg5);
    }
    if (!(U32(load<U8>(frame, 364)) & 1u)) goto done46;
    arg5 = load<U32>(frame, 356);
    if (!arg5) goto done46;
    freeblock(arg5);
done46:;
    store<U32>(frame, 356, value8);
    store<U32>(frame, 364, U32(U32(U32(U32(value7 < 2147483647u) ? value7 : 2147483647u) << 1) | 1u));
    arg5 = load<U32>(frame, 360);
done36:;
    store<U32>(frame, 360, (arg5 + 7u));
    arg5 = arg5 + value8;
    store<U32>(arg5, 3, 16843009u);
    store<U32>(arg5, 0, 16843009u);
    store<U32>(frame, 452, (load<U32>(frame, 452) | 1u));
    arg5 = load<U32>(frame, 360);
    if (!arg5) goto done20;
    word0 = (arg5 + load<U32>(frame, 356)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done20;
    recordwriters387((frame + 56u));
    store<U8>(frame, 2064, 5u);
    browserhooks380(value14, (frame + 2064u));
    goto done20;
done30:;
    store<U32>(frame, 608, 0u);
    store<U64>(frame, 600, 0ull);
    store<U64>(frame, 592, 0ull);
    store<U64>(frame, 584, 0ull);
    store<U64>(frame, 576, 0ull);
    arg6 = (((arg3 - arg3) * value32) * value43) * value35;
    real0 = arg6;
    if (real0 != arg6) {
        store<U32>(frame, 608, 0u);
        store<U64>(frame, 600, 0ull);
        store<U64>(frame, 592, 0ull);
        store<U64>(frame, 584, 0ull);
        store<U64>(frame, 576, 0ull);
        store<U64>(frame, 568, 0ull);
        store<U64>(frame, 560, 0ull);
        goto done21;
    }
    value39 = U32(value32 < value35) ? value35 : value32;
    store<F32>(frame, 572, value39);
    value36 = U32(arg3 < value43) ? value43 : arg3;
    store<F32>(frame, 568, value36);
    value32 = U32(value32 > value35) ? value35 : value32;
    store<F32>(frame, 564, value32);
    value33 = U32(arg3 > value43) ? value43 : arg3;
    store<F32>(frame, 560, value33);
    if (!U32(U32(value33 < value36) & U32(value32 < value39))) {
        store<U32>(frame, 608, 0u);
        store<U64>(frame, 600, 0ull);
        store<U64>(frame, 592, 0ull);
        store<U64>(frame, 584, 0ull);
        store<U64>(frame, 576, 0ull);
        goto done21;
    }
    value45 = value36 - value33;
    real0 = value45;
    arg3 = (value42 - value42) * value42;
    arg3 = U32(arg3 == arg3) ? value42 : 0.0f;
    value35 = arg3 + arg3;
    real1 = value35;
    value30 = value39 - value32;
    real2 = value30;
    if (U32(real0 < real1) | U32(value35 > real2)) {
        real0 = arg3;
        arg6 = value30 / value35;
        arg3 = value45 / value35;
        arg3 = real0 * (U32(arg3 > arg6) ? arg6 : arg3);
    }
    if (arg3 <= 0.0f) goto done27;
    store<F32>(frame, 604, arg3);
    store<F32>(frame, 600, arg3);
    store<F32>(frame, 596, arg3);
    store<F32>(frame, 592, arg3);
    store<F32>(frame, 588, arg3);
    store<F32>(frame, 584, arg3);
    store<F32>(frame, 580, arg3);
    store<U32>(frame, 608, 3u);
    store<F32>(frame, 576, arg3);
    if (!U32(arg3 >= (value45 * 0.5f))) goto done21;
    if (!U32(arg3 >= (value30 * 0.5f))) goto done21;
    store<U32>(frame, 608, 2u);
    arg6 = F32(((F64(value39) - F64(value32)) * 0.5));
    store<F32>(frame, 604, arg6);
    arg3 = F32(((F64(value36) - F64(value33)) * 0.5));
    store<F32>(frame, 600, arg3);
    store<F32>(frame, 596, arg6);
    store<F32>(frame, 592, arg3);
    store<F32>(frame, 588, arg6);
    store<F32>(frame, 584, arg3);
    store<F32>(frame, 580, arg6);
    store<F32>(frame, 576, arg3);
    goto done21;
done28:;
    if (S32(value15) >= 0) goto done50;
    value7 = load<U32>(value10, 0);
    if (U32(load<U8>(value7, 89)) != 1u) goto done50;
    arg4 = load<U32>(value7, 56);
    word0 = arg4;
    if (!word0) goto done50;
    word0 = (arg4 + load<U32>(value7, 52)) - 1u;
    if (U32(load<U8>(word0, 0)) != 5u) goto done50;
    value17 = recordwriters1408(value10);
done50:;
    store<U8>((frame + 1062u), 0u, 0u);
    store<U32>((frame + 1032u), 0u, (frame + 968u));
    store<U32>(frame, 956, (frame + 924u));
    value7 = frame + 656u;
    store<U32>(frame, 912, value7);
    store<U16>((frame + 1060u), 0u, 0u);
    store<U64>((frame + 1052u), 0u, 18446744069414584320ull);
    store<U16>((frame + 1044u), 0u, 0u);
    store<U64>((frame + 1036u), 0u, 137438953472ull);
    store<U64>(frame, 960, 274877906944ull);
    store<U64>(frame, 916, 274877906944ull);
    store<U32>((frame + 1048u), 0u, 4u);
    value18 = frame + 1064u;
    store<U32>((frame + 1320u), 0u, value18);
    store<U32>((frame + 1328u), 0u, 64u);
    store<U32>((frame + 1364u), 0u, (frame + 1332u));
    store<U32>((frame + 1372u), 0u, 64u);
    store<U32>((frame + 1440u), 0u, (frame + 1376u));
    store<U32>((frame + 1448u), 0u, 32u);
    store<U16>((frame + 1469u), 0u, 0u);
    store<U8>(frame, 645, value17);
    store<F32>(frame, 568, arg3);
    store<F32>(frame, 560, value42);
    store<U8>((frame + 1468u), 0u, 0u);
    store<U64>((frame + 1460u), 0u, 18446744069414584320ull);
    store<U16>((frame + 1452u), 0u, 0u);
    store<U32>((frame + 1444u), 0u, 0u);
    store<U32>((frame + 1368u), 0u, 0u);
    store<U32>((frame + 1324u), 0u, 0u);
    store<U32>((frame + 1456u), 0u, 4u);
    value25 = frame + 1472u;
    store<U32>((frame + 1728u), 0u, value25);
    store<U32>((frame + 1772u), 0u, (frame + 1740u));
    store<U32>((frame + 1848u), 0u, (frame + 1784u));
    store<U16>((frame + 1877u), 0u, 0u);
    store<U64>((frame + 1732u), 0u, 274877906944ull);
    store<U64>((frame + 1776u), 0u, 274877906944ull);
    store<U64>((frame + 1852u), 0u, 137438953472ull);
    store<U16>((frame + 1860u), 0u, 0u);
    store<U64>((frame + 1868u), 0u, 18446744069414584320ull);
    store<U8>((frame + 1876u), 0u, 0u);
    store<U32>((frame + 1864u), 0u, 4u);
    store<U32>(frame, 564, 0u);
    value19 = value15 & 255u;
    if ((arg5 & 255u)) goto done51;
    arg5 = 2u;
    if (value33 <= 1.0f) goto done51;
    store<F32>(frame, 564, (1.0f / value33));
    arg5 = 0u;
done51:;
    store<U8>(frame, 644, 0u);
    store<U64>(frame, 636, 18446744069414584320ull);
    store<U32>(frame, 648, (load<U32>(((value19 << 2) + 4560040u), 0u)));
    store<U32>(frame, 652, (load<U32>((((arg5 & 255u) << 2) + 4560052u), 0u)));
    word1 = load<U32>(value10, 0);
    arg4 = load<U32>(word1, 40) * 3u;
    browserhooks1029(value18, arg4, arg4, 0u);
    store<U8>(frame, 1453, 1u);
    word1 = load<U32>(value10, 0);
    arg4 = load<U32>(word1, 40);
    browserhooks1029(value7, arg4, arg4, 0u);
    store<U32>(frame, 1884, 0u);
    store<U8>(frame, 1045, 1u);
    arg3 = 1.0f / (arg3 * 4.0f);
    store<F32>(frame, 572, arg3);
    store<F32>(frame, 576, (arg3 * arg3));
    value7 = load<U32>(value10, 0);
    store<U32>(frame, 488, load<U32>(value7, 36));
    arg5 = load<U32>(value7, 56);
    arg4 = load<U32>(value7, 52);
    store<U32>(frame, 492, arg4);
    store<U32>(frame, 496, (arg4 + arg5));
    arg4 = load<U32>(value7, 44);
    store<U64>(frame, 512, 0ull);
    store<U64>(frame, 504, 0ull);
    store<U16>(frame, 552, 0u);
    store<U32>(frame, 500, (arg4 ? (arg4 - 4u) : 0u));
    value26 = frame + 2048u;
    value27 = (frame + 2032u) | 8u;
    value28 = frame + 2080u;
    value29 = (frame + 2064u) | 8u;
    value16 = frame + 544u;
    value12 = frame + 536u;
    value11 = frame + 528u;
    value14 = frame + 520u;
    arg5 = 0u;
repeat52:;
    value7 = arg5;
    arg4 = recordwriters1079((frame + 488u), value14);
    word0 = arg4;
    if (!(word0 != 6u)) goto branch56;
    value8 = U32(load<U8>((arg4 + 4559872u), 0u));
    if (arg4 == 3u) {
        if (value8 > 1u) goto done59;
        goto done22;
    }
    switch (arg4) {
        case 0: goto done63;
        case 1: goto done62;
        case 2: goto done61;
        case 3: goto repeat52;
        case 4: goto done58;
        case 5: goto done57;
        default: goto repeat52;
    }
done63:;
    if (!value8) goto done22;
    if (S32(load<U32>(frame, 640)) > 0) {
        indirect1406((frame + 560u), 0u, 0u);
    }
    store<U32>(frame, 640, 0u);
    value50 = load<U64>(frame, 520);
    store<U64>(frame, 620, value50);
    store<U8>(frame, 1889, 0u);
    store<U64>(frame, 612, value50);
    goto repeat52;
done62:;
    if (value8 <= 1u) goto done22;
    buffers594((frame + 560u), value11, (frame + 488u));
    arg5 = 1u;
    goto repeat52;
done61:;
    if (value8 <= 1u) goto done22;
    if (value8 == 2u) goto done22;
    value52 = load<U64>(frame, 620);
    store<U64>(frame, 2064, value52);
    value51 = load<U64>(frame, 528);
    store<U64>(frame, 2072, value51);
    value50 = load<U64>(frame, 536);
    store<U64>(frame, 2080, value50);
    value34 = __builtin_bit_cast(F32, U32(value50));
    value36 = __builtin_bit_cast(F32, U32(value51));
    value30 = value34 - value36;
    value31 = __builtin_bit_cast(F32, (U32((value50 >> (32ull & 63)))));
    value32 = __builtin_bit_cast(F32, (U32((value51 >> (32ull & 63)))));
    arg6 = value31 - value32;
    arg3 = (value30 - value30) * arg6;
    arg5 = U32(arg3 != arg3) | U32(U32(value30 == 0.0f) & U32(arg6 == 0.0f));
    word0 = arg5;
    value38 = __builtin_bit_cast(F32, U32(value52));
    value33 = value36 - value38;
    value37 = __builtin_bit_cast(F32, (U32((value52 >> (32ull & 63)))));
    value35 = value32 - value37;
    arg3 = (value33 - value33) * value35;
    arg4 = U32(arg3 != arg3) | U32(U32(value33 == 0.0f) & U32(value35 == 0.0f));
    word1 = arg4;
    if ((word0 & word1)) goto done55;
    if ((arg4 | arg5)) goto done67;
    if (recordreaders1917((frame + 2064u))) {
        value30 = ((value38 - value36) - value36) + value34;
        arg6 = ((value37 - value32) - value32) + value31;
        arg3 = (value33 * value30) + (value35 * arg6);
        real0 = arg3;
        if (real0 >= 0.0f) goto done67;
        arg6 = (value30 * value30) + (arg6 * arg6);
        real0 = arg6;
        arg3 = -arg3;
        real1 = arg3;
        if (real0 <= real1) goto done67;
        arg3 = arg3 / arg6;
        real0 = arg3;
        if (real0 == 0.0f) goto done67;
        if (!(arg3 != 1.0f)) {
        done67:;
            buffers594((frame + 560u), value12, 0u);
            arg5 = 2u;
            goto repeat52;
        }
        store<F32>(frame, 2036, ((((value35 + value35) + (((value31 - (value32 + value32)) + value37) * arg3)) * arg3) + value37));
        store<F32>(frame, 2032, ((((value33 + value33) + (((value34 - (value36 + value36)) + value38) * arg3)) * arg3) + value38));
        arg5 = frame + 560u;
        buffers594(arg5, (frame + 2032u), 0u);
        arg4 = load<U32>(frame, 652);
        store<U32>(frame, 652, 429u);
        buffers594(arg5, value12, 0u);
        store<U32>(frame, 652, arg4);
        arg5 = 2u;
        goto repeat52;
    }
    if (!(indirect1167((frame + 560u), value36, value32, (frame + 2024u), (frame + 2016u), 0u))) {
        buffers594((frame + 560u), value12, 0u);
        arg5 = 2u;
        goto repeat52;
    }
    store<U8>(frame, 1888, 0u);
    store<U64>(frame, 1880, 1ull);
    store<U32>(frame, 2000, 1065353216u);
    store<U64>(frame, 1992, 4539628424389459968ull);
    store<U16>(frame, 2004, 0u);
    word0 = recordwriters1166((frame + 560u), (frame + 2064u), (frame + 1952u));
    store<U8>(frame, 1888, 0u);
    store<U64>(frame, 1880, 4294967295ull);
    store<U32>(frame, 2000, 1065353216u);
    store<U64>(frame, 1992, 4539628424389459968ull);
    store<U16>(frame, 2004, 0u);
    word0 = recordwriters1166((frame + 560u), (frame + 2064u), (frame + 1952u));
    arg3 = load<F32>(frame, 568);
    real2 = load<F32>(frame, 2080);
    value56 = F64((arg3 * (real2 - load<F32>(frame, 2072))));
    real3 = load<F32>(frame, 2084);
    value57 = F64((arg3 * (real3 - load<F32>(frame, 2076))));
    value55 = 1.0 / (__builtin_sqrt(((value56 * value56) + (value57 * value57))));
    value30 = F32((value55 * value56));
    arg6 = F32((value55 * value57));
    arg3 = (value30 - value30) * arg6;
    real0 = arg3;
    if (real0 != arg3) goto done70;
    arg3 = load<F32>(frame, 560);
    if (U32(value30 == 0.0f) & U32(arg6 == 0.0f)) goto done70;
    wide0 = U64(U32(__builtin_bit_cast(U32, (arg3 * arg6))));
    real1 = arg3;
    arg3 = -value30;
    value51 = wide0 | ((U64(U32(__builtin_bit_cast(U32, (real1 * arg3))))) << (32ull & 63));
    wide0 = U64(U32(__builtin_bit_cast(U32, arg6)));
    wide0 = wide0 | (U64(U32(__builtin_bit_cast(U32, arg3))) << (32ull & 63));
    goto done69;
done70:;
    value51 = load<U64>(frame, 2024);
    wide0 = load<U64>(frame, 2016);
done69:;
    value50 = wide0;
    store<U64>(frame, 620, load<U64>(frame, 536));
    store<U64>(frame, 604, value50);
    store<U64>(frame, 588, value51);
    store<U8>(frame, 1889, 1u);
    store<U32>(frame, 640, (load<U32>(frame, 640) + 1u));
    arg5 = 2u;
    goto repeat52;
done59:;
    if (value8 == 2u) goto done22;
    word0 = load<U32>(frame, 500);
    arg6 = load<F32>(word0, 0);
    value52 = load<U64>(frame, 620);
    store<U64>(frame, 2064, value52);
    value51 = load<U64>(frame, 528);
    store<U64>(frame, 2072, value51);
    value50 = load<U64>(frame, 536);
    store<U64>(frame, 2080, value50);
    arg3 = arg6 - arg6;
    value38 = U32(arg6 > 0.0f) ? (U32(arg3 == arg3) ? arg6 : 1.0f) : 1.0f;
    store<F32>(frame, 2088, value38);
    value37 = __builtin_bit_cast(F32, U32(value50));
    value36 = __builtin_bit_cast(F32, U32(value51));
    value30 = value37 - value36;
    value34 = __builtin_bit_cast(F32, (U32((value50 >> (32ull & 63)))));
    value32 = __builtin_bit_cast(F32, (U32((value51 >> (32ull & 63)))));
    arg6 = value34 - value32;
    arg3 = (value30 - value30) * arg6;
    arg5 = U32(arg3 != arg3) | U32(U32(value30 == 0.0f) & U32(arg6 == 0.0f));
    word0 = arg5;
    value33 = __builtin_bit_cast(F32, U32(value52));
    value30 = value36 - value33;
    value35 = __builtin_bit_cast(F32, (U32((value52 >> (32ull & 63)))));
    arg6 = value32 - value35;
    arg3 = (value30 - value30) * arg6;
    arg4 = U32(arg3 != arg3) | U32(U32(value30 == 0.0f) & U32(arg6 == 0.0f));
    word1 = arg4;
    if ((word0 & word1)) goto done54;
    if ((arg4 | arg5)) goto done73;
    if (recordreaders1917((frame + 2064u))) {
        value31 = ((value33 - value36) - value36) + value37;
        real0 = value30 * value31;
        value30 = ((value35 - value32) - value32) + value34;
        arg3 = real0 + (arg6 * value30);
        real0 = arg3;
        if (real0 >= 0.0f) goto done73;
        arg6 = 1.0f;
        value30 = (value31 * value31) + (value30 * value30);
        real0 = value30;
        arg3 = -arg3;
        real1 = arg3;
        if (real0 <= real1) goto done72;
        arg6 = arg3 / value30;
        real0 = arg6;
        if (U32(real0 > 0.0f) | U32(arg6 < 0.0f)) goto done72;
    done73:;
        buffers594((frame + 560u), value12, 0u);
        arg5 = 3u;
        goto repeat52;
    done72:;
        value30 = value38 * value32;
        arg3 = value30 - value35;
        real1 = (((arg3 + arg3) + (((value34 - (value30 + value30)) + value35) * arg6)) * arg6) + value35;
        arg3 = value38 + -1.0f;
        arg3 = arg3 + arg3;
        value30 = ((arg3 + ((0.0f - arg3) * arg6)) * arg6) + 1.0f;
        store<F32>(frame, 2036, (real1 / value30));
        value31 = value38 * value36;
        arg3 = value31 - value33;
        store<F32>(frame, 2032, (((((arg3 + arg3) + (((value37 - (value31 + value31)) + value33) * arg6)) * arg6) + value33) / value30));
        arg5 = frame + 560u;
        buffers594(arg5, (frame + 2032u), 0u);
        arg4 = load<U32>(frame, 652);
        store<U32>(frame, 652, 429u);
        buffers594(arg5, value12, 0u);
        store<U32>(frame, 652, arg4);
        arg5 = 3u;
        goto repeat52;
    }
    if (!(indirect1167((frame + 560u), value36, value32, (frame + 2024u), (frame + 2016u), 0u))) {
        buffers594((frame + 560u), value12, 0u);
        arg5 = 3u;
        goto repeat52;
    }
    store<U8>(frame, 1888, 0u);
    store<U64>(frame, 1880, 1ull);
    store<U32>(frame, 2000, 1065353216u);
    store<U64>(frame, 1992, 4539628424389459968ull);
    store<U16>(frame, 2004, 0u);
    word0 = recordwriters1164((frame + 560u), (frame + 2064u), (frame + 1952u));
    store<U8>(frame, 1888, 0u);
    store<U64>(frame, 1880, 4294967295ull);
    store<U32>(frame, 2000, 1065353216u);
    store<U64>(frame, 1992, 4539628424389459968ull);
    store<U16>(frame, 2004, 0u);
    word0 = recordwriters1164((frame + 560u), (frame + 2064u), (frame + 1952u));
    arg3 = load<F32>(frame, 568);
    real2 = load<F32>(frame, 2080);
    value56 = F64((arg3 * (real2 - load<F32>(frame, 2072))));
    real3 = load<F32>(frame, 2084);
    value57 = F64((arg3 * (real3 - load<F32>(frame, 2076))));
    value55 = 1.0 / (__builtin_sqrt(((value56 * value56) + (value57 * value57))));
    value30 = F32((value55 * value56));
    arg6 = F32((value55 * value57));
    arg3 = (value30 - value30) * arg6;
    real0 = arg3;
    if (real0 != arg3) goto done76;
    arg3 = load<F32>(frame, 560);
    if (U32(value30 == 0.0f) & U32(arg6 == 0.0f)) goto done76;
    wide0 = U64(U32(__builtin_bit_cast(U32, (arg3 * arg6))));
    real1 = arg3;
    arg3 = -value30;
    value51 = wide0 | ((U64(U32(__builtin_bit_cast(U32, (real1 * arg3))))) << (32ull & 63));
    wide0 = U64(U32(__builtin_bit_cast(U32, arg6)));
    wide0 = wide0 | (U64(U32(__builtin_bit_cast(U32, arg3))) << (32ull & 63));
    goto done75;
done76:;
    value51 = load<U64>(frame, 2024);
    wide0 = load<U64>(frame, 2016);
done75:;
    value50 = wide0;
    store<U64>(frame, 620, load<U64>(frame, 536));
    store<U64>(frame, 604, value50);
    store<U64>(frame, 588, value51);
    store<U8>(frame, 1889, 1u);
    store<U32>(frame, 640, (load<U32>(frame, 640) + 1u));
    arg5 = 3u;
    goto repeat52;
done58:;
    if (value8 <= 1u) goto done22;
    if (value8 == 2u) goto done22;
    if (value8 <= 3u) goto done22;
    value53 = load<U64>(frame, 620);
    store<U64>(frame, 2064, value53);
    value52 = load<U64>(frame, 528);
    store<U64>(frame, 2072, value52);
    value51 = load<U64>(frame, 536);
    store<U64>(frame, 2080, value51);
    value50 = load<U64>(frame, 544);
    store<U64>(frame, 2088, value50);
    value44 = __builtin_bit_cast(F32, U32(value50));
    value41 = __builtin_bit_cast(F32, U32(value51));
    value37 = value44 - value41;
    value39 = __builtin_bit_cast(F32, (U32((value50 >> (32ull & 63)))));
    value36 = __builtin_bit_cast(F32, (U32((value51 >> (32ull & 63)))));
    arg6 = value39 - value36;
    arg3 = (value37 - value37) * arg6;
    arg5 = U32(arg3 != arg3) | U32(U32(value37 == 0.0f) & U32(arg6 == 0.0f));
    word0 = arg5;
    value34 = __builtin_bit_cast(F32, U32(value52));
    value32 = __builtin_bit_cast(F32, U32(value53));
    value46 = value34 - value32;
    value31 = __builtin_bit_cast(F32, (U32((value52 >> (32ull & 63)))));
    value33 = __builtin_bit_cast(F32, (U32((value53 >> (32ull & 63)))));
    value35 = value31 - value33;
    arg3 = (value46 - value46) * value35;
    real1 = arg3;
    if (real1 != arg3) {
        word1 = 1u;
        goto done80;
    }
    word1 = U32(value46 == 0.0f) & U32(value35 == 0.0f);
done80:;
    value20 = word1;
    value40 = value41 - value34;
    value30 = value36 - value31;
    arg3 = (value40 - value40) * value30;
    arg4 = U32(arg3 != arg3) | U32(U32(value40 == 0.0f) & U32(value30 == 0.0f));
    word2 = arg4;
    if ((word0 & (word1 & word2))) goto done79;
    if (((arg4 + value20) + arg5) == 2u) goto done78;
    arg6 = __builtin_fabsf(arg6);
    arg3 = __builtin_fabsf(value37);
    value38 = U32(arg3 < arg6) ? arg6 : arg3;
    arg6 = __builtin_fabsf((value39 - value31));
    arg3 = __builtin_fabsf((value44 - value34));
    value37 = U32(arg3 < arg6) ? arg6 : arg3;
    arg6 = __builtin_fabsf(value30);
    arg3 = __builtin_fabsf(value40);
    value34 = U32(arg3 < arg6) ? arg6 : arg3;
    arg6 = __builtin_fabsf((value39 - value33));
    arg3 = __builtin_fabsf((value44 - value32));
    value31 = U32(arg3 < arg6) ? arg6 : arg3;
    arg6 = __builtin_fabsf((value36 - value33));
    arg3 = __builtin_fabsf((value41 - value32));
    value30 = U32(arg3 < arg6) ? arg6 : arg3;
    arg6 = __builtin_fabsf(value35);
    arg3 = __builtin_fabsf(value46);
    arg3 = U32(arg3 < arg6) ? arg6 : arg3;
    value7 = arg3 > -1.0f;
    arg3 = value7 ? arg3 : -1.0f;
    arg5 = arg3 < value30;
    arg3 = arg5 ? value30 : arg3;
    arg4 = arg3 < value31;
    arg3 = arg4 ? value31 : arg3;
    value21 = arg3 < value34;
    arg3 = value21 ? value34 : arg3;
    value22 = arg3 < value37;
    arg3 = value22 ? value37 : arg3;
    value9 = arg3 < value38;
    arg3 = value9 ? value38 : arg3;
    value35 = (arg3 * arg3) * 9.999999747378752e-06f;
    value23 = frame + 2064u;
    value13 = value22 ? 3u : (value9 ? 3u : (value21 ? 2u : (arg4 ? 3u : (arg5 ? 2u : value7))));
    value8 = value23 + (value13 << 3);
    value38 = load<F32>(value8, 0);
    value9 = value9 ? 2u : (value21 | value22);
    value7 = (value9 << 3) + value23;
    value41 = load<F32>(value7, 0);
    value32 = value38 - value41;
    arg5 = ((2u >> (value13 & 31)) + 1u) >> (value9 & 31);
    arg4 = (arg5 << 3) + value23;
    arg3 = load<F32>(arg4, 0);
    value34 = arg3 - value41;
    value30 = load<F32>(arg4, 4);
    value39 = load<F32>(value7, 4);
    arg6 = value30 - value39;
    value37 = load<F32>(value8, 4);
    value33 = value37 - value39;
    value31 = (value32 * value32) + (value33 * value33);
    value36 = ((value32 * value34) + (arg6 * value33)) / value31;
    if (!U32(value36 >= 0.0f)) goto done83;
    if (!U32(value36 <= 1.0f)) goto done83;
    arg6 = 1.0f - value36;
    arg3 = ((value38 * value36) + (value41 * arg6)) - arg3;
    real0 = arg3 * arg3;
    arg3 = ((value37 * value36) + (value39 * arg6)) - value30;
    real0 = real0 + (arg3 * arg3);
    goto done82;
done83:;
    real0 = (value34 * value34) + (arg6 * arg6);
done82:;
    if (real0 <= value35) {
        arg4 = (frame + 2064u) + (((value9 ^ value13) ^ arg5) << 3);
        arg3 = load<F32>(arg4, 0);
        value34 = arg3 - value41;
        value30 = load<F32>(arg4, 4);
        arg6 = value30 - value39;
        value31 = ((value32 * value34) + (value33 * arg6)) / value31;
        real0 = value31;
        if (!U32(real0 >= 0.0f)) goto done86;
        if (!U32(value31 <= 1.0f)) goto done86;
        arg6 = 1.0f - value31;
        arg3 = ((value38 * value31) + (value41 * arg6)) - arg3;
        real0 = arg3 * arg3;
        arg3 = ((value37 * value31) + (value39 * arg6)) - value30;
        real0 = real0 + (arg3 * arg3);
        goto done85;
    done86:;
        real0 = (value34 * value34) + (arg6 * arg6);
    done85:;
        if (real0 <= value35) goto done81;
    }
    value24 = value20 ? value28 : value29;
    goto done53;
done81:;
    value8 = mathusers1894((frame + 2064u), (frame + 1952u));
    if (S32(value8) <= 0) goto done78;
    value30 = load<F32>(frame, 2076);
    value39 = load<F32>(frame, 2068);
    value33 = (value30 - value39) * 3.0f;
    value32 = load<F32>(frame, 2072);
    value36 = load<F32>(frame, 2064);
    value35 = (value32 - value36) * 3.0f;
    arg6 = load<F32>(frame, 2084);
    value38 = (value39 + (arg6 - (value30 + value30))) * 3.0f;
    arg3 = load<F32>(frame, 2080);
    value37 = (value36 + (arg3 - (value32 + value32))) * 3.0f;
    value34 = load<F32>(frame, 2092);
    value31 = (value34 + ((value30 - arg6) * 3.0f)) - value39;
    value30 = load<F32>(frame, 2088);
    arg6 = (value30 + ((value32 - arg3) * 3.0f)) - value36;
    arg4 = 0u;
    arg5 = 0u;
    do {
        arg3 = load<F32>(((frame + 1952u) + (arg4 << 2)), 0u);
        real0 = arg3;
        if (real0 <= 0.0f) goto done88;
        if (arg3 >= 1.0f) goto done88;
        value7 = (frame + 2032u) + (arg5 << 3);
        value32 = value36 + ((value35 + ((value37 + (arg6 * arg3)) * arg3)) * arg3);
        wide1 = U64(U32(__builtin_bit_cast(U32, value32)));
        wide2 = (U64(U32(__builtin_bit_cast(U32, (value39 + ((value33 + ((value38 + (value31 * arg3)) * arg3)) * arg3)))))) << (32ull & 63);
        store<U64>(value7, 0, (wide1 | wide2));
        arg3 = load<F32>(value7, 4);
        real1 = arg3;
        if (U32(value32 == value36) & U32(real1 == value39)) goto done88;
        arg5 = U32(arg5 + U32(U32(value30 != value32) | U32(arg3 != value34)));
    done88:;
        ++arg4;
        word0 = arg4;
    } while (word0 != value8);
    if (!arg5) goto done78;
    value7 = arg5 + 2u;
    switch (value7) {
        case 0: goto done79;
        case 1: goto done78;
        default: goto done77;
    }
done79:;
    buffers594((frame + 560u), value16, 0u);
    arg5 = 4u;
    goto repeat52;
done78:;
    buffers594((frame + 560u), value16, 0u);
    arg5 = 4u;
    goto repeat52;
done77:;
    if ((arg5 - 1u) > 2u) goto done53;
    buffers594((frame + 560u), (frame + 2032u), 0u);
    arg4 = load<U32>(frame, 652);
    store<U32>(frame, 652, 429u);
    if (value7 < 4u) goto done89;
    buffers594((frame + 560u), value27, 0u);
    if (value7 != 5u) goto done89;
    buffers594((frame + 560u), value26, 0u);
done89:;
    buffers594((frame + 560u), value16, 0u);
    store<U32>(frame, 652, arg4);
    arg5 = 4u;
    goto repeat52;
done57:;
    if (!value19) goto done90;
    if (!load<U32>(frame, 640)) {
        store<U64>(frame, 1952, load<U64>(frame, 612));
        buffers594((frame + 560u), (frame + 1952u), 0u);
        arg5 = 1u;
        goto repeat52;
    }
    value8 = load<U32>(frame, 916);
    if (S32(value8) < 2) goto done92;
    value9 = load<U32>(frame, 912);
    arg6 = load<F32>(value9, 0);
    real0 = arg6;
    if (real0 != load<F32>(value9, 8)) goto done90;
    arg4 = 1u;
    arg3 = load<F32>(value9, 4);
    real0 = arg3;
    if (real0 != load<F32>(value9, 12)) goto done90;
    do {
        ++arg4;
        word0 = arg4;
        if (word0 == value8) goto done92;
        arg5 = value9 + (arg4 << 3);
        if (!(load<F32>(arg5, 0) == arg6)) goto branch94;
    } while (arg3 == load<F32>(arg5, 4));
branch94:;
    if (S32(arg4) < S32(value8)) goto done90;
done92:;
    arg5 = 1u;
    word0 = load<U32>(frame, 1324);
    arg4 = load<U32>(frame, 636);
    value9 = word0 - arg4;
    if (S32(value9) < 2) goto repeat52;
    value13 = load<U32>(frame, 1320) + (arg4 << 3);
    arg6 = load<F32>(value13, 0);
    real0 = arg6;
    if (real0 != load<F32>(value13, 8)) goto done90;
    arg4 = 1u;
    arg3 = load<F32>(value13, 4);
    real0 = arg3;
    if (real0 != load<F32>(value13, 12)) goto done90;
    do {
        ++arg4;
        word0 = arg4;
        if (word0 == value9) goto repeat52;
        value8 = value13 + (arg4 << 3);
        if (!(load<F32>(value8, 0) == arg6)) goto branch96;
    } while (arg3 == load<F32>(value8, 4));
branch96:;
    if (S32(arg4) >= S32(value9)) goto repeat52;
done90:;
    indirect1406((frame + 560u), 1u, U32((value7 & 255u) == 1u));
    arg5 = value7;
    goto repeat52;
branch56:;
    indirect1406((frame + 560u), 0u, U32((value7 & 255u) == 1u));
    arg4 = browserhooks546((frame + 56u), value18);
    store<U8>(frame, 1468, 0u);
    store<U16>(frame, 1452, 0u);
    store<U32>(frame, 1444, 0u);
    store<U32>(frame, 1368, 0u);
    store<U32>(frame, 1324, 0u);
    store<U64>(frame, 1456, 4ull);
    store<U32>(frame, 1464, 4294967295u);
    if (value17 | U32(S32(value15) >= 0)) goto done97;
    if ((recordreaders1390((frame + 1896u))) == 1u) {
        word1 = load<U32>(value10, 0);
        word0 = recordwriters1880(arg4, word1);
        goto done97;
    }
    word0 = browserhooks937(arg4, value10, 0u);
done97:;
    if (U32(load<U8>(arg2, 412)) & 2u) {
        store<U8>(frame, 444, (U32(load<U8>(frame, 444)) ^ 2u));
    }
    if (!(U32(load<U8>(frame, 1856)) & 1u)) goto done100;
    arg2 = load<U32>(frame, 1848);
    if (!arg2) goto done100;
    freeblock(arg2);
done100:;
    if (!(U32(load<U8>(frame, 1780)) & 1u)) goto done101;
    arg2 = load<U32>(frame, 1772);
    if (!arg2) goto done101;
    freeblock(arg2);
done101:;
    if (!(U32(load<U8>(frame, 1736)) & 1u)) goto done102;
    arg2 = load<U32>(frame, 1728);
    if (!arg2) goto done102;
    freeblock(arg2);
done102:;
    if (!(U32(load<U8>(frame, 1448)) & 1u)) goto done103;
    arg2 = load<U32>(frame, 1440);
    if (!arg2) goto done103;
    freeblock(arg2);
done103:;
    if (!(U32(load<U8>(frame, 1372)) & 1u)) goto done104;
    arg2 = load<U32>(frame, 1364);
    if (!arg2) goto done104;
    freeblock(arg2);
done104:;
    if (!(U32(load<U8>(frame, 1328)) & 1u)) goto done105;
    arg2 = load<U32>(frame, 1320);
    if (!arg2) goto done105;
    freeblock(arg2);
done105:;
    if (!(U32(load<U8>(frame, 1040)) & 1u)) goto done106;
    arg2 = load<U32>(frame, 1032);
    if (!arg2) goto done106;
    freeblock(arg2);
done106:;
    if (!(U32(load<U8>(frame, 964)) & 1u)) goto done107;
    arg2 = load<U32>(frame, 956);
    if (!arg2) goto done107;
    freeblock(arg2);
done107:;
    if (!(U32(load<U8>(frame, 920)) & 1u)) goto done19;
    arg2 = load<U32>(frame, 912);
    if (!arg2) goto done19;
    freeblock(arg2);
    goto done19;
done55:;
    buffers594((frame + 560u), value12, 0u);
    arg5 = 2u;
    goto repeat52;
done54:;
    buffers594((frame + 560u), value12, 0u);
    arg5 = 3u;
    goto repeat52;
done53:;
    real1 = load<F32>(value24, 0);
    real2 = load<F32>(value24, 4);
    if (!(indirect1167((frame + 560u), real1, real2, (frame + 2024u), (frame + 2016u), 0u))) goto branch108;
    arg4 = 0u;
    value30 = 0.0f;
    value33 = load<F32>(frame, 2064);
    value31 = load<F32>(frame, 2080);
    arg6 = load<F32>(frame, 2072);
    value35 = value33 + (value31 - (arg6 + arg6));
    arg3 = load<F32>(frame, 2076);
    value34 = load<F32>(frame, 2084);
    real1 = ((arg3 - value34) * 3.0f) + load<F32>(frame, 2092);
    value32 = load<F32>(frame, 2068);
    value38 = real1 - value32;
    value31 = (((arg6 - value31) * 3.0f) + load<F32>(frame, 2088)) - value33;
    value37 = value32 + (value34 - (arg3 + arg3));
    real0 = (value35 * value38) - (value31 * value37);
    value34 = arg6 - value33;
    real2 = value31;
    value31 = arg3 - value32;
    value7 = recordwriters589(real0, ((value34 * value38) - (real2 * value31)), ((value34 * value37) - (value35 * value31)), (frame + 2008u));
    if (S32(value7) >= 0) {
        do {
            arg6 = 1.0f;
            if (S32(arg4) < S32(value7)) {
                arg6 = load<F32>(((frame + 2008u) + (arg4 << 2)), 0u);
            }
            store<U8>(frame, 1888, 0u);
            store<U64>(frame, 1880, 1ull);
            store<F32>(frame, 2000, arg6);
            store<F32>(frame, 1992, value30);
            store<U16>(frame, 2004, 0u);
            arg3 = (value30 + arg6) * 0.5f;
            store<F32>(frame, 1996, arg3);
            word0 = recordwriters1157((frame + 560u), (frame + 2064u), (frame + 1952u));
            store<U8>(frame, 1888, 0u);
            store<U64>(frame, 1880, 4294967295ull);
            store<F32>(frame, 2000, arg6);
            store<F32>(frame, 1996, arg3);
            store<F32>(frame, 1992, value30);
            store<U16>(frame, 2004, 0u);
            arg5 = U32(arg4 == value7);
            word0 = recordwriters1157((frame + 560u), (frame + 2064u), (frame + 1952u));
            value30 = arg6;
            ++arg4;
        } while (!arg5);
        value32 = load<F32>(frame, 2068);
        arg6 = load<F32>(frame, 2072);
        value33 = load<F32>(frame, 2064);
        arg3 = load<F32>(frame, 2076);
    }
    if (U32(arg6 == value33) & U32(arg3 == value32)) goto done112;
    value35 = load<F32>(frame, 2080);
    value37 = load<F32>(frame, 2088);
    word0 = value35 == value37;
    value34 = load<F32>(frame, 2092);
    real1 = value34;
    value38 = load<F32>(frame, 2084);
    real2 = value38;
    if (word0 & U32(real1 == real2)) goto done112;
    value31 = value37 - value35;
    value30 = value34 - value38;
    word0 = (((value31 * (value32 - value38)) - ((value33 - value35) * value30)) * ((value31 * (arg3 - value38)) - ((arg6 - value35) * value30))) >= 0.0f;
    if (word0) goto done112;
    arg6 = arg6 - value33;
    arg3 = arg3 - value32;
    word0 = (((arg6 * (value38 - value32)) - ((value35 - value33) * arg3)) * ((arg6 * (value34 - value32)) - ((value37 - value33) * arg3))) >= 0.0f;
    if (word0) goto done112;
    arg5 = mathusers1894((frame + 2064u), (frame + 1952u));
    if (S32(arg5) <= 0) goto done112;
    value30 = load<F32>(frame, 2088);
    value33 = load<F32>(frame, 2080);
    arg3 = value30 - value33;
    real0 = arg3 * arg3;
    arg6 = load<F32>(frame, 2092);
    value31 = load<F32>(frame, 2084);
    arg3 = arg6 - value31;
    real0 = real0 + (arg3 * arg3);
    value40 = load<F32>(frame, 2072);
    arg3 = value33 - value40;
    real1 = arg3 * arg3;
    value34 = load<F32>(frame, 2076);
    arg3 = value31 - value34;
    value44 = load<F32>(frame, 2064);
    value41 = value40 - value44;
    value39 = load<F32>(frame, 2068);
    value36 = value34 - value39;
    value35 = (real0 + ((real1 + (arg3 * arg3)) + ((value41 * value41) + (value36 * value36)))) * 1e-08f;
    value38 = (arg6 + ((value34 - value31) * 3.0f)) - value39;
    value37 = (value30 + ((value40 - value33) * 3.0f)) - value44;
    value32 = value39 + (value31 - (value34 + value34));
    value34 = value32 + value32;
    value33 = value44 + (value33 - (value40 + value40));
    value31 = value33 + value33;
    arg4 = 0u;
    do {
        value40 = load<F32>(((frame + 1952u) + (arg4 << 2)), 0u);
        if (value40 <= 0.0f) goto done115;
        if (value40 >= 1.0f) goto done115;
        value30 = value40 * value37;
        arg3 = value41 + (value40 * (value31 + value30));
        real0 = arg3 * arg3;
        arg6 = value40 * value38;
        arg3 = value36 + (value40 * (value34 + arg6));
        real1 = arg3;
        if ((real0 + (real1 * arg3)) < value35) goto done114;
    done115:;
        ++arg4;
        word0 = arg4;
    } while (word0 != arg5);
    goto done112;
done114:;
    if (!U32(value40 > 0.0f)) goto done112;
    value31 = load<F32>(frame, 560);
    real0 = value31;
    if (!U32(real0 >= 0.0f)) goto done112;
    arg6 = value39 + (((value36 * 3.0f) + (((value32 * 3.0f) + arg6) * value40)) * value40);
    store<F32>(frame, 1964, (arg6 + value31));
    arg3 = value44 + (((value41 * 3.0f) + (((value33 * 3.0f) + value30) * value40)) * value40);
    store<F32>(frame, 1960, (arg3 + value31));
    store<F32>(frame, 1956, (arg6 - value31));
    store<F32>(frame, 1952, (arg3 - value31));
    recordwriters1868(value25, (frame + 1952u), 0u, 1u);
done112:;
    value39 = load<F32>(frame, 2092);
    value36 = load<F32>(frame, 2084);
    value30 = value39 - value36;
    value32 = load<F32>(frame, 2088);
    value33 = load<F32>(frame, 2080);
    arg6 = value32 - value33;
    arg5 = 1u;
    value35 = load<F32>(frame, 2072);
    value38 = load<F32>(frame, 2064);
    value41 = value35 - value38;
    value37 = load<F32>(frame, 2076);
    value34 = load<F32>(frame, 2068);
    value31 = value37 - value34;
    arg3 = (value41 - value41) * value31;
    real0 = arg3;
    if (real0 == arg3) {
        arg5 = U32(U32(value41 == 0.0f) & U32(value31 == 0.0f));
    }
    arg3 = (arg6 - arg6) * value30;
    arg4 = U32(arg3 == arg3) ? U32(U32(arg6 == 0.0f) & U32(value30 == 0.0f)) : 1u;
    word1 = arg4;
    if ((arg5 & word1)) goto done119;
    word0 = 0u;
    if (!arg5) goto done120;
    word0 = 1u;
    value38 = value33 - value38;
    value31 = value36 - value34;
    arg3 = (value38 - value38) * value31;
    real1 = arg3;
    if (real1 != arg3) goto done120;
    word0 = U32(value38 == 0.0f) & U32(value31 == 0.0f);
done120:;
    if (arg4) {
        arg6 = value32 - value35;
        value30 = value39 - value37;
        arg3 = (arg6 - arg6) * value30;
        real1 = arg3;
        if (real1 != arg3) goto done119;
        word1 = U32(arg6 == 0.0f) & U32(value30 == 0.0f);
        goto done121;
    }
    word1 = 0u;
done121:;
    if (!((word0 | word1) != 1u)) {
    done119:;
        value30 = load<F32>(frame, 2020);
        arg6 = load<F32>(frame, 2016);
        value47 = load<F32>(frame, 2028);
        value45 = load<F32>(frame, 2024);
        goto done117;
    }
    value56 = F64(arg6);
    value57 = F64(value30);
    value55 = 1.0 / (__builtin_sqrt(((value56 * value56) + (value57 * value57))));
    value34 = F32((value55 * value56));
    arg3 = F32((value55 * value57));
    arg6 = (value34 - value34) * arg3;
    real0 = arg6;
    if (real0 != arg6) {
        arg6 = 0.0f;
        value30 = 0.0f;
        goto done117;
    }
    value31 = load<F32>(frame, 560);
    arg6 = 0.0f;
    if (value34 == 0.0f) {
        value30 = 0.0f;
        if (arg3 == 0.0f) goto done117;
    }
    value45 = value31 * arg3;
    value30 = -value34;
    value47 = value31 * value30;
    arg6 = arg3;
done117:;
    store<U64>(frame, 620, load<U64>(frame, 544));
    store<F32>(frame, 608, value30);
    store<F32>(frame, 604, arg6);
    store<F32>(frame, 592, value47);
    store<F32>(frame, 588, value45);
    store<U8>(frame, 1889, 1u);
    store<U32>(frame, 640, (load<U32>(frame, 640) + 1u));
    goto done108;
branch108:;
    buffers594((frame + 560u), value16, 0u);
done108:;
    arg5 = 4u;
    goto repeat52;
done27:;
    store<U64>(frame, 584, 0ull);
    store<U64>(frame, 592, 0ull);
    store<U64>(frame, 600, 0ull);
    store<U64>(frame, 576, 0ull);
    store<F32>(frame, 572, value39);
    store<F32>(frame, 564, value32);
    store<U32>(frame, 608, 1u);
    goto done21;
done26:;
    recordwriters572();
    __builtin_trap();
done25:;
    abortapp();
    __builtin_trap();
done24:;
    recordwriters593();
    __builtin_trap();
branch23:;
    word0 = recordwriters731((frame + 56u), value10);
    goto done19;
done22:;
    __builtin_trap();
done21:;
    arg5 = arg4 & 255u;
    word0 = recordwriters1856((frame + 56u), (frame + 560u), arg5, (arg5 ? 7u : 6u));
done20:;
    arg6 = value38 - value34;
    real1 = arg6;
    arg3 = value37 - value31;
    real2 = arg3;
    if (!U32(value48 < (U32(arg3 > arg6) ? real1 : real2))) goto done124;
    if (S32(value15) < 0) goto done124;
    store<F32>(frame, 500, (value38 - value42));
    store<F32>(frame, 496, (value37 - value42));
    store<F32>(frame, 492, (value42 + value34));
    store<F32>(frame, 488, (value42 + value31));
    word2 = load<U8>(((arg4 & 255u) + 4560036u), 0u);
    word0 = recordwriters519((frame + 56u), (frame + 488u), word2, 0u);
done124:;
    if (!(U32(load<U8>(arg2, 412)) & 2u)) goto done19;
    store<U8>(frame, 444, (U32(load<U8>(frame, 444)) ^ 2u));
done19:;
    arg2 = load<U32>(frame, 316);
    if (!arg2) goto done125;
    arg4 = load<U32>(frame, 312);
    arg2 = arg4 + (arg2 << 3);
    do {
        arg3 = load<F32>(arg4, 0);
        arg3 = (arg3 - arg3) * load<F32>(arg4, 4);
        real0 = arg3;
        if (!(real0 == arg3)) goto branch127;
        arg4 = arg4 + 8u;
        word0 = arg4;
    } while (word0 != arg2);
branch127:;
    if (arg3 == arg3) goto done125;
    store<U8>(frame, 460, 0u);
    store<U32>(frame, 456, 4294967295u);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 360, 0u);
    store<U32>(frame, 316, 0u);
    store<U64>(frame, 448, 4ull);
done125:;
    arg4 = load<U32>(frame, 464);
    word0 = arg4;
    if (!word0) goto done8;
    arg2 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done8;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done8:;
    owners471((frame + 560u), (frame + 56u), 0u);
    store<U8>(frame, 460, 0u);
    store<U32>(frame, 456, 4294967295u);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 360, 0u);
    store<U32>(frame, 316, 0u);
    store<U64>(frame, 448, 4ull);
    if (!(U32(load<U8>(frame, 440)) & 1u)) goto done128;
    arg2 = load<U32>(frame, 432);
    if (!arg2) goto done128;
    freeblock(arg2);
done128:;
    if (!(U32(load<U8>(frame, 364)) & 1u)) goto done129;
    arg2 = load<U32>(frame, 356);
    if (!arg2) goto done129;
    freeblock(arg2);
done129:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done130;
    arg2 = load<U32>(frame, 312);
    if (!arg2) goto done130;
    freeblock(arg2);
done130:;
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
    arg2 = recordwriters731(arg1, (frame + 560u));
    if (load<U8>(arg1, 416)) {
        if ((frame + 152u) == arg1) goto done133;
        arg4 = load<U32>(frame, 560);
        if (arg4) {
            store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
        }
        arg5 = load<U32>(arg1, 408);
        store<U32>(arg1, 408, arg4);
        if (!arg5) goto done133;
        arg1 = load<U32>(arg5, 0);
        store<U32>(arg5, 0, (arg1 - 1u));
        if (arg1 != 1u) goto done133;
        indirect371((arg5 + 4u));
        freeblock(arg5);
    done133:;
        store<U16>(arg2, 412, U32(load<U16>(frame, 564)));
        goto done131;
    }
    arg4 = load<U32>(frame, 560);
    if (arg4) {
        store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    }
    store<U32>(arg1, 408, arg4);
    store<U16>(arg2, 412, U32(load<U16>(frame, 564)));
    store<U8>(arg1, 416, 1u);
done131:;
    arg2 = load<U32>(frame, 560);
    if (!arg2) goto done136;
    arg1 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg1 - 1u));
    if (arg1 != 1u) goto done136;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done136:;
    clientmem::popframe(frame, 2096);
}

// 原函式 413
void browserhooks413() {
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 421
U32 browserhooks421(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0;
    F64 magnitude;
    U64 wide0;
    word1 = load<U32>(arg1, 8) >> 1;
    value2 = load<U32>(arg1, 4);
    if (S32(arg2) <= S32((word1 - value2))) {
        value3 = load<U32>(arg1, 0);
        goto done6;
    }
    if (!(S32((536870911u - value2)) < S32(arg2))) {
        value3 = arg2 + value2;
        if (S32(value3) >= 536870912) goto done4;
        value4 = 1u;
        if (S32(value3) > 0) {
            value5 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value5);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value5);
                goto done10;
            }
            wide0 = 9223372036854775808ull;
        done10:;
            word0 = U32(S64(wide0) < S64(536870903ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 536870911u;
            goto done9;
        }
        word0 = value3;
    done9:;
        value3 = word0 << 3;
        if (!value3) {
            value3 = 0u;
            goto done8;
        }
        value2 = U32(value3 > 32768u) ? 4095u : 7u;
        word1 = value2;
        value2 = value2 ^ 4294967295u;
        value2 = U32(value2 < value3) ? value3 : ((word1 + value3) & value2);
        value3 = allocblock(value2);
        if ((value3 ? 0u : value2)) goto done3;
        if (!value3) goto done2;
        value4 = (value2 >> 2) | 1u;
        value2 = load<U32>(arg1, 4);
    done8:;
        value2 = value2 << 3;
        if (value2) {
            word1 = load<U32>(arg1, 0);
            word0 = copymemory(value3, word1, value2);
        }
        if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done14;
        value2 = load<U32>(arg1, 0);
        if (!value2) goto done14;
        freeblock(value2);
    done14:;
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 0, value3);
        value2 = load<U32>(arg1, 4);
    done6:;
        store<U32>(arg1, 4, (arg2 + value2));
        return (value3 + (value2 << 3));
    }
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

// 原函式 436
void browserhooks436(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    word0 = values976(4612208u, arg1, arg2);
    recordwriters1631(4612208u);
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 450
U32 browserhooks450(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 allocatedblock;
    value2 = load<U32>(arg2, 0);
    store<U32>(arg1, 0, value2);
    switch ((value2 - 3u)) {
        case 0: goto done7;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done4;
    }
done7:;
    value2 = newblock(12u);
    arg2 = load<U32>(arg2, 8);
    if (S32(load<S8>(arg2, 11)) >= 0) {
        store<U64>(value2, 0, load<U64>(arg2, 0));
        store<U32>(value2, 8, load<U32>(arg2, 8));
        goto done2;
    }
    word1 = load<U32>(arg2, 0);
    initterminatedtext(value2, word1, load<U32>(arg2, 4));
    goto done2;
done6:;
    value2 = newblock(12u);
    value4 = load<U32>(arg2, 8);
    store<U32>(value2, 8, 0u);
    store<U64>(value2, 0, 0ull);
    arg2 = load<U32>(value4, 4);
    word0 = arg2;
    value3 = load<U32>(value4, 0);
    if (word0 != value3) {
        arg2 = arg2 - value3;
        if (S32(arg2) < 0) goto done3;
        value3 = newblock(arg2);
        store<U32>(value2, 0, value3);
        store<U32>(value2, 4, value3);
        store<U32>(value2, 8, (value3 + (U32(S32(arg2) >> (4 & 31)) << 4)));
        arg2 = load<U32>(value4, 0);
        word0 = arg2;
        value4 = load<U32>(value4, 4);
        if (word0 != value4) {
            do {
                value3 = browserhooks450(value3, arg2) + 16u;
                arg2 = arg2 + 16u;
                word0 = arg2;
            } while (word0 != value4);
        }
        store<U32>(value2, 4, value3);
    }
    goto done2;
done5:;
    allocatedblock = newblock(24u);
    word2 = load<U32>(arg2, 8);
    store<U32>(arg1, 8, browserhooks495(allocatedblock, word2));
    return arg1;
done4:;
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    return arg1;
done3:;
    abortapp();
    __builtin_trap();
done2:;
    store<U32>(arg1, 8, value2);
    return arg1;
}

// 原函式 491
void browserhooks491(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0;
    arg3 = (arg2 + arg3) + 13u;
    arg2 = load<U32>(arg1, 12);
    value3 = arg2 & 63u;
    value4 = value3 << 2;
    value5 = load<U32>((value4 + 4559564u), 0u);
    if (value3 >= 46u) {
        value3 = arg2 >> 6;
        goto done2;
    }
    word0 = load<U32>((value4 + 4559568u), 0u);
    value3 = arg2 >> 6;
    if (word0 >= udiv(4294967295u, value3)) goto done2;
    store<U32>(arg1, 12, (((arg2 + 1u) & 63u) | (arg2 & 4294967232u)));
done2:;
    arg2 = value3 * value5;
    arg2 = U32(arg2 < arg3) ? arg3 : arg2;
    word0 = arg2;
    arg3 = U32(arg2 > 32768u) ? 4095u : 15u;
    value3 = arg3 ^ 4294967295u;
    if (word0 > value3) goto done4;
    arg3 = (arg2 + arg3) & value3;
    arg2 = allocblock(arg3);
    if ((arg2 ? 0u : arg3)) goto done4;
    store<U32>(arg1, 4, arg2);
    store<U32>(arg1, 8, (arg2 + arg3));
    store<U32>(arg2, 0, load<U32>(arg1, 0));
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 + 4u));
    store<U32>(arg2, 4, 551u);
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 + 4u));
    store<U8>(arg2, 4, 0u);
    arg2 = load<U32>(arg1, 4) + 1u;
    store<U32>(arg1, 0, arg2);
    store<U32>(arg1, 4, arg2);
    return;
done4:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 495
U32 browserhooks495(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 allocatedblock;
    U32 allocatedblock2;
    U64 value11 = 0, wide1, wide0;
    store<U32>(arg1, 20, 0u);
    store<U32>(arg1, 12, 0u);
    store<U64>(arg1, 4, 0ull);
    store<U32>(arg1, 0, 4428592u);
    owners2508(arg1, load<U32>(arg2, 12));
    value5 = load<U32>(arg2, 4);
    value2 = load<U32>(arg2, 0);
    word0 = value2;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value7 = value2;
        goto done2;
    }
    value7 = value2;
    do {
        value11 = load<U64>(value7, 0);
        wide1 = (((value11 >> (7ull & 63)) & (value11 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value3 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value5 = value5 + (value3 << 5);
        value7 = value3 + value7;
        word0 = value7;
    } while (S32(load<S8>(word0, 0)) < (-1));
done2:;
    value10 = value2 + load<U32>(arg2, 12);
    word0 = value10;
    if (!(word0 != value7)) goto branch6;
repeat7:;
    word0 = load<U32>(value5, 0);
    value3 = load<U8>(value5, 11);
    value2 = S32(S8(value3)) < 0;
    value4 = value2 ? word0 : value5;
    word0 = load<U32>(value5, 4);
    value3 = value2 ? word0 : value3;
    word0 = value3;
    if (word0 < 4u) {
        value2 = value3;
        value6 = value2;
        word0 = value6;
        goto done8;
    }
    value6 = value3 - 4u;
    word0 = value6;
    if (word0 & 4u) {
        value2 = value3;
        goto done10;
    }
    value2 = load<U32>(value4, 0) * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value3 * 1540483477u);
    value4 = value4 + 4u;
    value3 = value6;
done10:;
    if (value6 < 4u) goto done8;
    do {
        value6 = load<U32>(value4, 4) * 1540483477u;
        word0 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value4, 0) * 1540483477u;
        value2 = word0 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value4 = value4 + 8u;
        value3 = value3 - 8u;
        value6 = value3;
        word0 = value6;
    } while (value3 > 3u);
done8:;
    switch ((value6 - 1u)) {
        case 0: goto done14;
        case 1: goto done15;
        case 2: goto done16;
        default: goto done13;
    }
done16:;
    value2 = (U32(load<U8>(value4, 2)) << 16) ^ value2;
done15:;
    value2 = (U32(load<U8>(value4, 1)) << 8) ^ value2;
done14:;
    value2 = (value2 ^ U32(load<U8>(value4, 0))) * 1540483477u;
done13:;
    value8 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 12);
    value2 = ((value2 >> 13) ^ value2) * 1540483477u;
    value11 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value2 = U32(((value11 >> (32ull & 63)) ^ value11));
    value4 = value6 & (value2 >> 7);
    value11 = load<U64>((value8 + value4), 0u);
    value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value11) {
        value3 = 0u;
        do {
            value3 = value3 + 8u;
            value4 = (value3 + value4) & value6;
            value11 = load<U64>((value8 + value4), 0u);
            value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value11;
        } while (!wide0);
    }
    value6 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + value4) & value6;
    value3 = value2 & 127u;
    store<U8>((value8 + value6), 0u, value3);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(arg1, 12);
    store<U8>((word0 + ((value2 & 7u) + ((value6 - 8u) & value2))), 1u, value3);
    value9 = load<U32>(arg1, 4) + (value6 << 5);
    if (S32(load<S8>(value5, 11)) >= 0) {
        store<U64>(value9, 0, load<U64>(value5, 0));
        store<U32>(value9, 8, load<U32>(value5, 8));
        goto done19;
    }
    word1 = load<U32>(value5, 0);
    initterminatedtext(value9, word1, load<U32>(value5, 4));
done19:;
    value2 = load<U32>(value5, 16);
    store<U32>(value9, 16, value2);
    switch ((value2 - 3u)) {
        case 0: goto done25;
        case 1: goto done24;
        case 2: goto done23;
        default: goto done22;
    }
done25:;
    value3 = newblock(12u);
    value2 = load<U32>(value5, 24);
    word0 = value2;
    if (S32(load<S8>(word0, 11)) >= 0) {
        store<U64>(value3, 0, load<U64>(value2, 0));
        store<U32>(value3, 8, load<U32>(value2, 8));
        store<U32>(value9, 24, value3);
        goto done21;
    }
    word1 = load<U32>(value2, 0);
    initterminatedtext(value3, word1, load<U32>(value2, 4));
    store<U32>(value9, 24, value3);
    goto done21;
done24:;
    allocatedblock = newblock(12u);
    value6 = load<U32>(value5, 24);
    store<U32>(allocatedblock, 8, 0u);
    store<U64>(allocatedblock, 0, 0ull);
    value3 = load<U32>(value6, 4);
    word0 = value3;
    value2 = load<U32>(value6, 0);
    if (word0 != value2) {
        value2 = value3 - value2;
        word0 = value2;
        if (S32(word0) < 0) goto done5;
        value3 = newblock(value2);
        store<U32>(allocatedblock, 0, value3);
        store<U32>(allocatedblock, 4, value3);
        store<U32>(allocatedblock, 8, (value3 + (U32(S32(value2) >> (4 & 31)) << 4)));
        value4 = load<U32>(value6, 0);
        word0 = value4;
        value2 = load<U32>(value6, 4);
        if (word0 != value2) {
            do {
                value3 = browserhooks450(value3, value4) + 16u;
                value4 = value4 + 16u;
                word0 = value4;
            } while (word0 != value2);
        }
        store<U32>(allocatedblock, 4, value3);
    }
    store<U32>(value9, 24, allocatedblock);
    goto done21;
done23:;
    allocatedblock2 = newblock(24u);
    word2 = load<U32>(value5, 24);
    store<U32>(value9, 24, browserhooks495(allocatedblock2, word2));
    goto done21;
done22:;
    store<U64>(value9, 24, load<U64>(value5, 24));
done21:;
    value5 = value5 + 32u;
    value4 = value7 + 1u;
    if (S32(load<S8>(value7, 1)) <= (-2)) {
        do {
            value11 = load<U64>(value4, 0);
            wide1 = (((value11 >> (7ull & 63)) & (value11 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value5 = value5 + (value7 << 5);
            value4 = value4 + value7;
            word0 = value4;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value7 = value4;
    if (value10 != value7) goto repeat7;
branch6:;
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    word1 = load<U32>(arg1, 20);
    store<U32>(arg1, 20, (word1 - load<U32>(arg2, 8)));
    return arg1;
done5:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 500
U32 browserhooks500(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    if (arg1 != arg2) {
        store<U32>(arg1, 4, 0u);
        if (U32(load<U8>(arg2, 8)) & 1u) {
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done8;
            value2 = load<U32>(arg1, 0);
            if (!value2) goto done8;
            freeblock(value2);
        done8:;
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, 0u);
            store<U32>(arg1, 0, value2);
            word1 = load<U32>(arg1, 8) & 1u;
            store<U32>(arg1, 8, (word1 | (load<U32>(arg2, 8) & 4294967294u)));
            store<U32>(arg2, 8, (load<U32>(arg2, 8) & 1u));
            store<U32>(arg1, 8, (load<U32>(arg1, 8) | 1u));
            store<U32>(arg1, 4, load<U32>(arg2, 4));
            goto done6;
        }
        word0 = arg1;
        value2 = load<U32>(arg2, 4);
        if (S32(value2) > S32((load<U32>(arg1, 8) >> 1))) {
            if (S32(value2) >= 1073741824) goto done4;
            value2 = value2 << 2;
            if (!value2) {
                value2 = 0u;
                value3 = 1u;
                goto done10;
            }
            value3 = U32(value2 > 32768u) ? 4095u : 7u;
            word2 = value3;
            value3 = value3 ^ 4294967295u;
            value3 = U32(value2 > value3) ? value2 : ((word2 + value2) & value3);
            value2 = allocblock(value3);
            if ((value2 ? 0u : value3)) goto done3;
            if (!value2) goto done2;
            value3 = (value3 >> 1) | 1u;
            value4 = load<U32>(arg1, 4) << 2;
            if (!value4) goto done10;
            word2 = load<U32>(arg1, 0);
            word1 = copymemory(value2, word2, value4);
        done10:;
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done12;
            value4 = load<U32>(arg1, 0);
            if (!value4) goto done12;
            freeblock(value4);
        done12:;
            store<U32>(arg1, 8, value3);
            store<U32>(arg1, 0, value2);
            word1 = load<U32>(arg2, 4);
            goto done9;
        }
        word1 = value2;
    done9:;
        store<U32>(word0, 4, word1);
        value2 = load<U32>(arg2, 4) << 2;
        if (!value2) goto done6;
        word0 = load<U32>(arg1, 0);
        word1 = load<U32>(arg2, 0);
        word0 = copymemory(word0, word1, value2);
    done6:;
        store<U32>(arg2, 4, 0u);
    }
    return arg1;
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

// 原函式 501
U32 browserhooks501(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    if (arg1 != arg2) {
        store<U32>(arg1, 4, 0u);
        if (U32(load<U8>(arg2, 8)) & 1u) {
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done7;
            value2 = load<U32>(arg1, 0);
            if (!value2) goto done7;
            freeblock(value2);
        done7:;
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, 0u);
            store<U32>(arg1, 0, value2);
            word1 = load<U32>(arg1, 8) & 1u;
            store<U32>(arg1, 8, (word1 | (load<U32>(arg2, 8) & 4294967294u)));
            store<U32>(arg2, 8, (load<U32>(arg2, 8) & 1u));
            store<U32>(arg1, 8, (load<U32>(arg1, 8) | 1u));
            store<U32>(arg1, 4, load<U32>(arg2, 4));
            goto done5;
        }
        word0 = arg1;
        value2 = load<U32>(arg2, 4);
        if (S32(value2) > S32((load<U32>(arg1, 8) >> 1))) {
            if (!value2) {
                value2 = 0u;
                goto done9;
            }
            value3 = U32(value2 > 32768u) ? 4095u : 7u;
            word2 = value3;
            value3 = value3 ^ 4294967295u;
            value2 = U32(value2 > value3) ? value2 : ((word2 + value2) & value3);
            value3 = allocblock(value2);
            if ((value3 ? 0u : value2)) goto done3;
            if (!value3) goto done2;
            value4 = load<U32>(arg1, 4);
            if (!value4) goto done9;
            word2 = load<U32>(arg1, 0);
            word1 = copymemory(value3, word2, value4);
        done9:;
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done11;
            value4 = load<U32>(arg1, 0);
            if (!value4) goto done11;
            freeblock(value4);
        done11:;
            store<U32>(arg1, 0, value3);
            store<U32>(arg1, 8, U32(U32(U32(U32(value2 < 2147483647u) ? value2 : 2147483647u) << 1) | 1u));
            word1 = load<U32>(arg2, 4);
            goto done8;
        }
        word1 = value2;
    done8:;
        store<U32>(word0, 4, word1);
        value2 = load<U32>(arg2, 4);
        if (!value2) goto done5;
        word0 = load<U32>(arg1, 0);
        word1 = load<U32>(arg2, 0);
        word0 = copymemory(word0, word1, value2);
    done5:;
        store<U32>(arg2, 4, 0u);
    }
    return arg1;
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 502
U32 browserhooks502(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    if (arg1 != arg2) {
        store<U32>(arg1, 4, 0u);
        if (U32(load<U8>(arg2, 8)) & 1u) {
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done8;
            value2 = load<U32>(arg1, 0);
            if (!value2) goto done8;
            freeblock(value2);
        done8:;
            value2 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, 0u);
            store<U32>(arg1, 0, value2);
            word1 = load<U32>(arg1, 8) & 1u;
            store<U32>(arg1, 8, (word1 | (load<U32>(arg2, 8) & 4294967294u)));
            store<U32>(arg2, 8, (load<U32>(arg2, 8) & 1u));
            store<U32>(arg1, 8, (load<U32>(arg1, 8) | 1u));
            store<U32>(arg1, 4, load<U32>(arg2, 4));
            goto done6;
        }
        word0 = arg1;
        value2 = load<U32>(arg2, 4);
        if (S32(value2) > S32((load<U32>(arg1, 8) >> 1))) {
            if (S32(value2) >= 536870912) goto done4;
            value2 = value2 << 3;
            if (!value2) {
                value2 = 0u;
                value3 = 1u;
                goto done10;
            }
            value3 = U32(value2 > 32768u) ? 4095u : 7u;
            word2 = value3;
            value3 = value3 ^ 4294967295u;
            value3 = U32(value2 > value3) ? value2 : ((word2 + value2) & value3);
            value2 = allocblock(value3);
            if ((value2 ? 0u : value3)) goto done3;
            if (!value2) goto done2;
            value3 = (value3 >> 2) | 1u;
            value4 = load<U32>(arg1, 4) << 3;
            if (!value4) goto done10;
            word2 = load<U32>(arg1, 0);
            word1 = copymemory(value2, word2, value4);
        done10:;
            if (!(U32(load<U8>(arg1, 8)) & 1u)) goto done12;
            value4 = load<U32>(arg1, 0);
            if (!value4) goto done12;
            freeblock(value4);
        done12:;
            store<U32>(arg1, 8, value3);
            store<U32>(arg1, 0, value2);
            word1 = load<U32>(arg2, 4);
            goto done9;
        }
        word1 = value2;
    done9:;
        store<U32>(word0, 4, word1);
        value2 = load<U32>(arg2, 4) << 3;
        if (!value2) goto done6;
        word0 = load<U32>(arg1, 0);
        word1 = load<U32>(arg2, 0);
        word0 = copymemory(word0, word1, value2);
    done6:;
        store<U32>(arg2, 4, 0u);
    }
    return arg1;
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

// 原函式 506
void browserhooks506(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(16);
    if (S32(arg3) <= 0) goto done6;
    value7 = load<U32>(arg1, 12);
    word1 = value7;
    if (!(S32((0u - word1)) > S32(arg3))) {
        value5 = arg3 + value7;
        if (S32(value5) < 0) goto done4;
        if (S32(value5) > S32(load<U32>(arg1, 8))) {
            value4 = 2147483647u;
            if (value5 <= 2147483642u) {
                value4 = ((value5 + 4u) >> 2) + 4u;
                value4 = U32(U32((value5 ^ 2147483647u) > value4) ? (value4 + value5) : 2147483647u);
            }
            word1 = (value4 + 15u) & 4294967280u;
            word2 = value4;
            value4 = load<U32>(arg1, 0);
            value9 = U32(value4 == 1u) ? word1 : word2;
            store<U32>(arg1, 8, value9);
            if ((U32(((U64(value4) * U64(value9)) >> (32ull & 63))))) goto done3;
            value8 = load<U32>(arg1, 4);
            value4 = value4 * value9;
            if (!value4) {
                value4 = 0u;
                if (!value8) goto done9;
                freeblock(value8);
                goto done9;
            }
            value4 = owners778(value8, value4);
            if (!value4) goto done2;
        done9:;
            store<U32>(arg1, 4, value4);
        }
        store<U32>(arg1, 12, value5);
        if (arg2 != value7) {
            value4 = load<U32>(arg1, 4);
            value5 = load<U32>(arg1, 0);
            word0 = buffers447((value4 + (value5 * (arg2 + arg3))), (value4 + (arg2 * value5)), (value5 * (value7 - arg2)));
        }
        if (!arg4) goto done6;
        word0 = load<U32>(arg1, 4);
        arg1 = load<U32>(arg1, 0);
        word0 = buffers447((word0 + (arg1 * arg2)), arg4, (arg1 * arg3));
    done6:;
        clientmem::popframe(frame, 16);
        return;
    }
    recordwriters1396();
    __builtin_trap();
done4:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 425601u);
    store<U32>(arg1, 4, 227u);
    store<U32>(arg1, 0, 380693u);
    recordwriters634(428047u, arg1);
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

// 原函式 507
U32 browserhooks507(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 copydest;
    U32 word2, word3, word4;
    U64 value13 = 0, value14 = 0;
    frame = clientmem::pushframe(240);
    store<U64>(arg1, 0, 0ull);
    if (!(arg3 < 4294967280u)) goto branch2;
    if (arg3 >= 11u) {
        value5 = (arg3 + 16u) & 4294967280u;
        value4 = newblock(value5);
        store<U32>(frame, 80, (value5 | 2147483648u));
        store<U32>(frame, 72, value4);
        store<U32>(frame, 76, arg3);
        goto done4;
    }
    store<U8>(frame, 83, arg3);
    value4 = frame + 72u;
    if (arg3) {
    done4:;
        word0 = copymemory(value4, arg2, arg3);
    }
    store<U8>((arg3 + value4), 0u, 0u);
    value4 = newblock(256u);
    store<U32>(value4, 0, 4554088u);
    store<U64>(value4, 4, 0ull);
    arg2 = fillmemory((value4 + 12u), 0u, 244u);
    store<U64>(value4, 80, 0ull);
    store<U32>(value4, 24, 4554112u);
    store<U64>(value4, 88, 0ull);
    store<U64>(value4, 96, 0ull);
    store<U64>(value4, 101, 0ull);
    arg3 = allocblock(36u);
    store<U8>(value4, 60, 0u);
    store<U64>(value4, 52, 0ull);
    store<U64>(value4, 44, 0ull);
    store<U32>(value4, 140, arg3);
    store<U64>(value4, 132, 4294967297ull);
    store<U64>(arg3, 24, 0ull);
    store<U64>(arg3, 16, 1065353216ull);
    store<U64>(arg3, 8, 0ull);
    store<U64>(arg3, 0, 1065353216ull);
    store<U32>(arg3, 32, 1065353216u);
    store<U8>(value4, 144, 0u);
    arg3 = allocblock(56u);
    store<U32>(value4, 192, 0u);
    store<U64>(value4, 184, 0ull);
    store<U64>(value4, 176, 0ull);
    store<U64>(value4, 168, 0ull);
    store<U64>(value4, 160, 0ull);
    store<U32>(value4, 156, arg3);
    store<U64>(value4, 148, 8589934593ull);
    store<U64>(arg3, 8, 9205357640488583168ull);
    store<U64>(arg3, 0, 9205357640488583168ull);
    store<U32>(arg3, 24, 4294967295u);
    store<U64>(arg3, 16, 18446744073709551615ull);
    store<U8>(value4, 252, 0u);
    store<U32>(value4, 204, 0u);
    store<U64>(value4, 196, 0ull);
    store<U32>(arg1, 0, arg2);
    arg3 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, value4);
    if (!arg3) goto done6;
    arg2 = load<U32>(arg3, 4);
    store<U32>(arg3, 4, (arg2 - 1u));
    if (arg2) goto done6;
    word0 = arg3;
    word1 = load<U32>(arg3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg3);
done6:;
    word0 = load<U32>(frame, 76);
    arg2 = load<U8>(frame, 83);
    word1 = arg2;
    arg2 = S32(S8(arg2)) < 0;
    arg3 = arg2 ? word0 : word1;
    word0 = arg3;
    if (!word0) goto done8;
    word0 = load<U32>(frame, 72);
    value5 = arg2 ? word0 : (frame + 72u);
    value6 = value5 + arg3;
    arg2 = arg3 + value5;
    value7 = load<U32>(arg1, 0);
    value9 = value7 + 196u;
repeat9:;
    arg3 = value5;
    word0 = value6;
repeat19:;
    value4 = U32(load<U8>(arg3, 0)) - 9u;
    word1 = value4;
    if (word1 > 23u) goto done20;
    if (!((1u << (value4 & 31)) & 8388627u)) goto done20;
    ++arg3;
    word1 = arg3;
    if (word1 != value6) goto repeat19;
    arg3 = arg2;
done20:;
    if (arg3 != value6) {
        if (U32(load<U8>(arg3, 0)) == 60u) {
            if (arg3 != value5) {
                store<U32>(frame, 176, value5);
                store<U32>(frame, 180, (arg3 - value5));
                store<U64>(frame, 64, load<U64>(frame, 176));
                indirect2094(value7, (frame + 64u));
            }
            value5 = arg3 + 1u;
            word1 = value5;
            if (word1 == value6) goto done7;
            value8 = arg3 + 2u;
            value4 = load<U8>(arg3, 1);
            word1 = value4;
            if (word1 != 63u) goto done18;
            if (value6 == value8) goto done7;
            value4 = value8;
            arg3 = arg3 + 3u;
            word1 = arg3;
            if (word1 == value6) goto done7;
            do {
                if (U32(load<U8>(value4, 0)) != 63u) goto done25;
                if (U32(load<U8>(arg3, 0)) != 62u) goto done25;
                store<U32>(frame, 144, value8);
                store<U32>(frame, 148, (value4 - value8));
                store<U32>(frame, 232, (frame + 144u));
                arg3 = load<U8>(value7, 240);
                word1 = arg3;
                if (word1 == 255u) goto done17;
                store<U32>(frame, 136, (frame + 232u));
                word1 = frame + 176u;
                word2 = frame + 136u;
                word3 = value9;
                word4 = load<U32>(((arg3 << 2) + 4554328u), 0u);
                reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
                if (!load<U8>(frame, 224)) goto done11;
                value5 = U32(load<U8>(frame, 220));
                arg3 = load<U8>(value7, 240);
                word1 = arg3;
                if (word1 == 255u) {
                    if (value5 == 255u) goto done12;
                    goto done13;
                }
                if (value5 != 255u) goto done13;
                word1 = frame + 136u;
                word2 = value9;
                word3 = load<U32>(((arg3 << 2) + 4554128u), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
                store<U8>(value7, 240, 255u);
                goto done12;
            done25:;
                value4 = arg3;
                arg3 = value4 + 1u;
                word1 = arg3;
            } while (word1 != value6);
            goto done7;
        }
        ++arg3;
        word1 = arg3;
        if (word1 != value6) goto repeat19;
    }
    if (value5 == value6) goto done8;
    store<U32>(frame, 176, value5);
    store<U32>(frame, 180, (value6 - value5));
    store<U64>(frame, 8, load<U64>(frame, 176));
    indirect2094(value7, (frame + 8u));
    goto done8;
done18:;
    if (value6 == value8) goto done27;
    if ((arg3 + 3u) == value6) goto done27;
    if (value4 != 33u) goto done27;
    if (U32(load<U8>(value8, 0)) != 45u) goto done27;
    if (U32(load<U8>(arg3, 3)) != 45u) goto done27;
    value4 = arg3 + 4u;
    word1 = value4;
    if (word1 == value6) goto done7;
    if ((arg3 + 5u) == value6) goto done7;
    value5 = arg3 + 6u;
    word1 = value5;
    if (word1 == value6) goto done7;
    do {
        arg3 = value4;
        word1 = arg3;
        if (U32(load<U8>(word1, 0)) != 45u) goto done29;
        if (U32(load<U8>(arg3, 1)) != 45u) goto done29;
        if (U32(load<U8>(value5, 0)) != 62u) goto done29;
        word1 = arg3 + 3u;
        goto done10;
    done29:;
        value4 = arg3 + 1u;
        value5 = arg3 + 3u;
        word1 = value5;
    } while (word1 != value6);
    goto done7;
done27:;
    do {
        arg3 = U32(load<U8>(value5, 0)) - 9u;
        word1 = arg3;
        if (word1 > 23u) goto done30;
        if (!((1u << (arg3 & 31)) & 8388627u)) goto done30;
        ++value5;
        word1 = value5;
    } while (word1 != value6);
    value5 = arg2;
done30:;
    if (value5 == value6) goto done7;
    if (U32(load<U8>(value5, 0)) == 47u) {
        value8 = value5 + 1u;
        word1 = value8;
        if (word1 == value6) goto done7;
        value4 = arg2 - value5;
        arg3 = 1u;
        do {
            value10 = load<U8>((arg3 + value5), 0u);
            word1 = value10;
            if ((((word1 & 223u) - 65u) & 255u) < 26u) goto done35;
            if (value10 == 58u) goto done35;
            if (value10 == 95u) goto done35;
            if (((value10 - 48u) & 255u) < 10u) goto done35;
            if (((value10 - 45u) & 255u) > 1u) goto done33;
        done35:;
            ++arg3;
            word1 = arg3;
        } while (word1 != value4);
        arg3 = value4;
    done33:;
        if (arg3 == 1u) goto done7;
        value4 = arg3 + value5;
        word1 = value4;
        if (word1 == value6) goto done7;
        do {
            value5 = U32(load<U8>(value4, 0)) - 9u;
            word1 = value5;
            if (word1 > 23u) goto done36;
            if (!((1u << (value5 & 31)) & 8388627u)) goto done36;
            ++value4;
            word1 = value4;
        } while (word1 != value6);
        value4 = arg2;
    done36:;
        if (value4 == value6) goto done7;
        if (U32(load<U8>(value4, 0)) != 62u) goto done7;
        value13 = U64(value8) | ((U64((arg3 - 1u))) << (32ull & 63));
        store<U64>(frame, 16, value13);
        store<U64>(frame, 128, value13);
        indirect2089(value7, (frame + 16u));
        value5 = value4 + 1u;
        word1 = value5;
        if (word1 != value6) goto repeat9;
        goto done8;
    }
    value4 = value5;
    do {
        arg3 = load<U8>(value4, 0);
        word1 = arg3;
        if ((((word1 & 223u) - 65u) & 255u) < 26u) goto done40;
        if (arg3 == 58u) goto done40;
        if (arg3 == 95u) goto done40;
        if (((arg3 - 48u) & 255u) < 10u) goto done40;
        if (((arg3 - 45u) & 255u) > 1u) goto done38;
    done40:;
        ++value4;
        word1 = value4;
    } while (word1 != value6);
    value4 = arg2;
done38:;
    if (value4 == value5) goto done7;
    value13 = U64(value5) | ((U64((value4 - value5))) << (32ull & 63));
    store<U64>(frame, 136, value13);
    value8 = load<U32>(value7, 128);
    arg3 = load<U32>(value7, 120);
    value11 = arg3 * 36u;
    value5 = (value8 + value11) - 36u;
    store<U32>(frame, 208, load<U32>(value5, 32));
    store<U64>(frame, 200, load<U64>(value5, 24));
    store<U64>(frame, 192, load<U64>(value5, 16));
    store<U64>(frame, 184, load<U64>(value5, 8));
    store<U64>(frame, 176, load<U64>(value5, 0));
    value5 = load<U32>(value7, 124);
    word1 = value5;
    value12 = arg3 + 1u;
    if (word1 >= value12) {
        value5 = value8;
        goto done41;
    }
    value5 = value5 ? (value5 << 1) : 1u;
    do {
        arg3 = value5;
        value5 = arg3 << 1;
    } while (arg3 < value12);
    value5 = allocblock((arg3 * 36u));
    copydest = copymemory(value5, value8, value11);
    freeblock(value8);
    store<U32>(value7, 128, copydest);
    store<U32>(value7, 124, arg3);
done41:;
    arg3 = value5 + value11;
    store<U64>(arg3, 0, load<U64>(frame, 176));
    store<U32>(arg3, 32, load<U32>(frame, 208));
    store<U64>(arg3, 24, load<U64>(frame, 200));
    store<U64>(arg3, 16, load<U64>(frame, 192));
    store<U64>(arg3, 8, load<U64>(frame, 184));
    store<U32>(value7, 120, value12);
    store<U32>(frame, 164, value7);
    store<U32>(frame, 152, value7);
    store<U32>(frame, 144, value7);
    arg3 = frame + 136u;
    store<U32>(frame, 172, arg3);
    store<U32>(frame, 168, arg3);
    store<U32>(frame, 160, arg3);
    store<U32>(frame, 156, arg3);
    store<U32>(frame, 148, arg3);
    arg3 = load<U8>(value7, 240);
    word1 = arg3;
    if (word1 == 255u) goto done17;
    store<U32>(frame, 232, (frame + 144u));
    word1 = frame + 176u;
    word2 = frame + 232u;
    word3 = value9;
    word4 = load<U32>(((arg3 << 2) + 4554544u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
    if (!load<U8>(frame, 224)) goto done14;
    value5 = U32(load<U8>(frame, 220));
    arg3 = load<U8>(value7, 240);
    word1 = arg3;
    if (word1 == 255u) {
        if (value5 == 255u) goto done15;
        goto done16;
    }
    if (value5 != 255u) goto done16;
    word1 = frame + 144u;
    word2 = value9;
    word3 = load<U32>(((arg3 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
    store<U8>(value7, 240, 255u);
    goto done15;
done17:;
    browserhooks413();
    __builtin_trap();
done16:;
    store<U32>(frame, 144, value9);
    word1 = frame + 144u;
    word2 = value9;
    word3 = frame + 176u;
    word4 = load<U32>(((value5 << 2) + 4554252u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
done15:;
    if (!load<U8>(frame, 224)) goto done14;
    arg3 = load<U8>(frame, 220);
    word1 = arg3;
    if (word1 == 255u) goto done14;
    word1 = frame + 144u;
    word2 = frame + 176u;
    word3 = load<U32>(((arg3 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
done14:;
    if (value4 == value6) goto done7;
repeat45:;
    arg3 = U32(load<U8>(value4, 0)) - 9u;
    word1 = arg3;
    if (word1 > 23u) goto done46;
    if (!((1u << (arg3 & 31)) & 8388627u)) goto done46;
    ++value4;
    word1 = value4;
    if (word1 != value6) goto repeat45;
    value4 = arg2;
done46:;
    if (value4 == value6) goto done7;
    word1 = value6;
    value5 = load<U8>(value4, 0);
    switch ((value5 - 47u)) {
        case 0: goto done51;
        case 1: goto done50;
        case 2: goto done50;
        case 3: goto done50;
        case 4: goto done50;
        case 5: goto done50;
        case 6: goto done50;
        case 7: goto done50;
        case 8: goto done50;
        case 9: goto done50;
        case 10: goto done50;
        case 11: goto done50;
        case 12: goto done50;
        case 13: goto done50;
        case 14: goto done50;
        case 15: goto done49;
        default: goto done50;
    }
done51:;
    if ((value4 + 1u) == value6) goto done7;
    if (U32(load<U8>(value4, 1)) != 62u) goto done7;
    store<U64>(frame, 56, value13);
    store<U64>(frame, 120, value13);
    indirect2089(value7, (frame + 56u));
    word2 = value4 + 2u;
    goto done48;
done50:;
    arg3 = value4;
repeat53:;
    if ((((value5 & 223u) - 65u) & 255u) < 26u) goto done54;
    value8 = value5 & 255u;
    if (value8 == 58u) goto done54;
    if (value8 == 95u) goto done54;
    if (((value5 - 48u) & 255u) < 10u) goto done54;
    if (!(((value5 - 45u) & 255u) > 1u)) {
    done54:;
        ++arg3;
        word3 = arg3;
        if (value6 != word3) {
            value5 = U32(load<U8>(arg3, 0));
            goto repeat53;
        }
        arg3 = arg2;
    }
    if (arg3 == value4) goto done7;
    value14 = U64(value4) | ((U64((arg3 - value4))) << (32ull & 63));
    word2 = value6;
    if (arg3 == value6) goto done57;
    do {
        value4 = U32(load<U8>(arg3, 0)) - 9u;
        word2 = value4;
        if (word2 > 23u) goto done58;
        if (!((1u << (value4 & 31)) & 8388627u)) goto done58;
        ++arg3;
        word2 = arg3;
    } while (word2 != value6);
    arg3 = arg2;
done58:;
    word2 = value6;
    if (arg3 == value6) goto done57;
    if (!(U32(load<U8>(arg3, 0)) == 61u)) {
        word2 = arg3;
    done57:;
        value4 = word2;
        store<U32>(frame, 108, 0u);
        store<U32>(frame, 104, 4601969u);
        store<U64>(frame, 112, value14);
        store<U64>(frame, 32, value14);
        store<U64>(frame, 24, load<U64>(frame, 104));
        indirect2085(value7, (frame + 32u), (frame + 24u));
        goto done47;
    }
    ++arg3;
    word2 = arg3;
    if (word2 == value6) goto done7;
    do {
        value4 = U32(load<U8>(arg3, 0)) - 9u;
        word2 = value4;
        if (word2 > 23u) goto done60;
        if (!((1u << (value4 & 31)) & 8388627u)) goto done60;
        ++arg3;
        word2 = arg3;
    } while (word2 != value6);
    arg3 = arg2;
done60:;
    if (arg3 == value6) goto done7;
    value5 = load<U8>(arg3, 0);
    switch ((value5 - 34u)) {
        case 0: goto done62;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done63;
        default: goto done7;
    }
done63:;
    value5 = 39u;
done62:;
    value8 = arg3 + 1u;
    arg3 = value8;
    word2 = arg3;
    if (value6 == value8) goto done7;
    do {
        value4 = arg3 + 1u;
        if (U32(load<S8>(arg3, 0)) == value5) {
            store<U32>(frame, 88, value8);
            store<U32>(frame, 92, (arg3 - value8));
            store<U64>(frame, 96, value14);
            store<U64>(frame, 48, value14);
            store<U64>(frame, 40, load<U64>(frame, 88));
            indirect2085(value7, (frame + 48u), (frame + 40u));
            goto done47;
        }
        arg3 = value4;
        word3 = arg3;
    } while (value6 != word3);
    goto done7;
done49:;
    word2 = value4 + 1u;
done48:;
    value5 = word2;
    if (word1 != word2) goto repeat9;
    goto done8;
done47:;
    if (value4 != value6) goto repeat45;
    goto done7;
done13:;
    store<U32>(frame, 136, value9);
    word1 = frame + 136u;
    word2 = value9;
    word3 = frame + 176u;
    word4 = load<U32>(((value5 << 2) + 4554252u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
done12:;
    if (!load<U8>(frame, 224)) goto done11;
    arg3 = load<U8>(frame, 220);
    word1 = arg3;
    if (word1 == 255u) goto done11;
    word1 = frame + 136u;
    word2 = frame + 176u;
    word3 = load<U32>(((arg3 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
done11:;
    word1 = value4 + 2u;
done10:;
    value5 = word1;
    if (word0 != word1) goto repeat9;
done8:;
    word0 = load<U32>(arg1, 0);
    if (U32(load<U8>(word0, 240)) != 12u) goto done7;
    textview{frame, 72}.release();
    clientmem::popframe(frame, 240);
    return arg1;
done7:;
    browserhooks436(378213u, 0u);
    __builtin_trap();
branch2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 532
void browserhooks532(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value7 = load<U32>(arg1, 0);
    value8 = value7 + 1u;
    if (word0 >= value8) {
        value5 = load<U32>(arg1, 8);
        goto done3;
    }
    value2 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value8);
    value9 = load<U32>(arg1, 8);
    value5 = allocblock((value3 * 240u));
    if (value7) {
        do {
            value2 = value6 * 240u;
            value4 = value5 + value2;
            value2 = value2 + value9;
            movecanvas(value4, value2);
            store<U8>(value4, 236, U32(load<U8>(value2, 236)));
            store<U32>(value4, 232, load<U32>(value2, 232));
            value10 = load<U32>(value2, 228);
            if (value10 != 4294967295u) {
                value4 = load<U32>(value2, 200);
                if (value4) {
                    store<U32>(value4, 196, load<U32>(value2, 196));
                    goto done9;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done9;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done9:;
                value11 = load<U32>(value2, 196);
                if (value11) {
                    store<U32>(value11, 200, value4);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value10);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done2;
            if (load<U32>(value2, 200)) goto done2;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done2;
            ++value6;
            word0 = value6;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value9);
    store<U32>(arg1, 8, value5);
    store<U32>(arg1, 4, value3);
done3:;
    value3 = value5 + (value7 * 240u);
    movecanvas(value3, arg2);
    store<U8>(value3, 236, U32(load<U8>(arg2, 236)));
    store<U32>(value3, 232, load<U32>(arg2, 232));
    store<U32>(arg1, 0, value8);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 546
U32 browserhooks546(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    browserhooks1900((arg1 + 256u), (arg2 + 256u));
    if (arg1 == arg2) goto done4;
    store<U32>(arg1, 304, 0u);
    value2 = load<U32>(arg2, 304);
    if (S32(value2) > S32((load<U32>(arg1, 308) >> 1))) {
        if (!value2) {
            value2 = 0u;
            goto done6;
        }
        value3 = U32(value2 > 32768u) ? 4095u : 7u;
        word1 = value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value2 > value3) ? value2 : ((word1 + value2) & value3);
        value2 = allocblock(value3);
        if ((value2 ? 0u : value3)) goto done3;
        if (!value2) goto done2;
        value4 = load<U32>(arg1, 304);
        if (!value4) goto done6;
        word1 = load<U32>(arg1, 300);
        word0 = copymemory(value2, word1, value4);
    done6:;
        if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done8;
        value4 = load<U32>(arg1, 300);
        if (!value4) goto done8;
        freeblock(value4);
    done8:;
        store<U32>(arg1, 300, value2);
        store<U32>(arg1, 308, U32(U32(U32(U32(value3 < 2147483647u) ? value3 : 2147483647u) << 1) | 1u));
        value2 = load<U32>(arg2, 304);
    }
    store<U32>(arg1, 304, value2);
    if (!value2) goto done4;
    value3 = load<U32>(arg2, 300);
    if (!value3) goto done4;
    word0 = load<U32>(arg1, 300);
    word0 = copymemory(word0, value3, value2);
done4:;
    browserhooks1899((arg1 + 376u), (arg2 + 376u));
    store<U32>(arg1, 403, load<U32>(arg2, 403));
    store<U64>(arg1, 396, load<U64>(arg2, 396));
    store<U64>(arg1, 388, load<U64>(arg2, 388));
    return arg1;
done3:;
    abortapp();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 562
void browserhooks562(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3;
    U64 value8 = 0;
    F32 value9 = 0, real1;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    word0 = load<U8>(arg2, 0);
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done3;
    store<U32>(value3, 16, 0u);
    if (!(browserint(4614591u, 303300u, (value3 + 16u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done3;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done3:;
    value4 = word1;
    if (word0 == (word1 & 1u)) {
        value5 = load<U32>(arg2, 12);
        goto done2;
    }
    word0 = arg2;
    word1 = 1u;
    if ((value4 & 1u)) goto done6;
    store<U32>(value3, 0, 0u);
    if (!browserint(4614591u, 303300u, value3)) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    store<U8>(word0, 0, (word1 & 1u));
    value5 = load<U32>(arg2, 12);
    value6 = load<U32>(arg2, 4);
    if (!value6) goto done2;
    arg2 = value5;
    value7 = value6 & 3u;
    if (value7) {
        value4 = 0u;
        do {
            if (load<U8>(arg2, 20)) {
                store<U8>(arg2, 20, 0u);
            }
            arg2 = arg2 + 32u;
            ++value4;
            word0 = value4;
        } while (word0 != value7);
    }
    if (((value6 - 1u) & 134217727u) < 3u) goto done2;
    value4 = value5 + (value6 << 5);
    do {
        if (load<U8>(arg2, 20)) {
            store<U8>(arg2, 20, 0u);
        }
        if (load<U8>(arg2, 52)) {
            store<U8>(arg2, 52, 0u);
        }
        if (load<U8>(arg2, 84)) {
            store<U8>(arg2, 84, 0u);
        }
        if (load<U8>(arg2, 116)) {
            store<U8>(arg2, 116, 0u);
        }
        arg2 = arg2 + 128u;
        word0 = arg2;
    } while (word0 != value4);
done2:;
    arg2 = value5 + (arg3 << 5);
    arg3 = arg2;
    word0 = arg3;
    if (!load<U8>(arg2, 20)) {
        store<U32>(value3, 44, 0u);
        store<F32>(value3, 40, load<F32>(arg2, 24));
        word0 = arg3;
        value5 = load<U32>(arg2, 0);
        if (value5) {
            arg2 = load<U32>(arg2, 8);
            value5 = arg2 + (value5 * 56u);
            value8 = load<U64>(4432016u, 0);
            do {
                value4 = value3 + 40u;
                store<U32>(value3, 36, value4);
                value6 = value3 + 44u;
                store<U32>(value3, 32, value6);
                store<U32>(value3, 28, value4);
                store<U32>(value3, 24, value6);
                value4 = load<U8>(arg2, 52);
                word1 = value4;
                if (word1 == 255u) goto done20;
                store<U32>(value3, 48, (value3 + 24u));
                store<U64>(value3, 56, value8);
                word1 = value3 + 48u;
                word2 = arg2 + 4u;
                word3 = load<U32>(((value3 + 56u) + (value4 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word3)(word1, word2);
                arg2 = arg2 + 56u;
                word2 = arg2;
            } while (value5 != word2);
            goto done18;
        done20:;
            browserhooks413();
            __builtin_trap();
        done18:;
            real1 = load<F32>(value3, 44);
            goto done17;
        }
        real1 = 0.0f;
    done17:;
        store<F32>(word0, 12, real1);
        value9 = load<F32>(value3, 40);
        store<U8>(arg3, 20, 1u);
        store<F32>(arg3, 16, value9);
    }
    store<U64>(arg1, 0, load<U64>(arg3, 12));
    clientmem::popframe(value3, 64);
}

// 原函式 569
void browserhooks569(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(48);
    value2 = strings463(input);
    value4 = load<U32>(value2, 4);
    value3 = U32(load<U8>(value2, 11));
    value2 = strings463(input);
    word0 = load<U32>(value2, 4);
    value2 = load<U8>(value2, 11);
    value2 = U32(U32(S32(S8(value2)) < 0) ? word0 : value2);
    value3 = U32(S32(S8(value3)) < 0) ? value4 : value3;
    word0 = value3;
    if (word0 == load<U32>(input, 640)) {
        if (load<U32>(input, 644) == value2) goto done2;
    }
    value4 = load<U32>(input, 628);
    word0 = value4;
    if (word0 != 4294967295u) {
        store<U32>(frame, 24, value2);
        store<U32>(frame, 20, value3);
        store<U32>(frame, 16, value4);
        word0 = browserint(4622312u, 443518u, (frame + 16u));
    }
    store<U32>(input, 644, value2);
    store<U32>(input, 640, value3);
done2:;
    value4 = load<U32>(input, 628);
    word0 = value4;
    if (word0 != 4294967295u) {
        store<U32>(frame, 0, value4);
        store<U32>(frame, 4, (frame + 44u));
        store<U32>(frame, 8, (frame + 40u));
        word0 = browserint(4622086u, 443514u, frame);
        value3 = load<U32>(frame, 44);
        value2 = load<U32>(frame, 40);
        store<U32>(input, 644, value2);
        store<U32>(input, 640, value3);
    }
    store<U32>(input, 648, value3);
    store<U32>(input, 652, value2);
    clientmem::popframe(frame, 48);
}

// 原函式 586
U32 browserhooks586() {
    U32 frame = 0, value1 = 0;
    frame = clientmem::pushframe(16);
    if (browsercall86((frame + 12u), 4u)) {
        browserhooks413();
        __builtin_trap();
    }
    value1 = load<U32>(frame, 12);
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 588
void browserhooks588() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0;
    U32 allocatedblock;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, word0, word1, word2, word3;
    U64 value20 = 0, value21 = 0, value22 = 0, wide0;
    F32 value23 = 0;
    F32 magnitude;
    frame = clientmem::pushframe(32);
    store<U32>(6245092u, 0, 1065353216u);
    store<U8>(6245088u, 0, 2u);
    store<U64>(6245100u, 0, 0ull);
    store<U32>(6245096u, 0, 4432112u);
    store<U32>(frame, 24, 0u);
    store<U32>(6245116u, 0, 0u);
    store<U32>(6245108u, 0, 0u);
    store<U64>(frame, 16, 0ull);
    rehashtextset(6245096u, 1u);
    if ((findglobaltextslot((frame + 16u), 0u)) != 4294967295u) goto done2;
    value2 = claimtextslot(6245096u, 0u);
    value0 = load<U32>(6245100u, 0) + (value2 * 12u);
    if (S32(load<S8>(frame, 27)) >= 0) {
        store<U64>(value0, 0, load<U64>(frame, 16));
        store<U32>(value0, 8, load<U32>(frame, 24));
        goto done3;
    }
    word1 = load<U32>(frame, 16);
    initterminatedtext(value0, word1, load<U32>(frame, 20));
done3:;
    store<U8>((load<U32>(6245096u, 0) + value2), 0u, 0u);
    word0 = load<U32>(6245096u, 0);
    value0 = load<U32>(6245108u, 0);
    store<U8>((word0 + ((value0 & (value2 - 8u)) + (value0 & 7u))), 1u, 0u);
    textview{frame, 16}.release();
done2:;
    store<U8>(6245120u, 0, 0u);
    strings610((frame + 16u), 375223u);
    if (!load<U8>(frame, 28)) goto done6;
    word1 = load<U32>(frame, 16);
    value2 = load<S8>(frame, 27);
    value0 = S32(value2) < 0;
    word2 = load<U32>(frame, 20);
    owners1083(frame, (value0 ? word1 : (frame + 16u)), (value0 ? word2 : (value2 & 255u)));
    value8 = load<U32>(frame, 12);
    value2 = 0u;
    value6 = load<U32>(frame, 4);
    word0 = value6;
    if (!word0) goto done7;
    value0 = load<S8>(value8, 0);
    value2 = value0 & 127u;
    value1 = 1u;
    if (S32(value0) >= 0) goto done7;
    if (value6 == 1u) goto done7;
    value0 = load<S8>(value8, 1);
    value2 = ((value0 & 127u) << 7) | value2;
    value1 = 2u;
    if (S32(value0) >= 0) goto done7;
    if (value6 == 2u) goto done7;
    if (value6 < 3u) goto done7;
    if (S32(load<S8>(value8, 2)) >= 0) {
        value1 = 3u;
        goto done7;
    }
    if (value6 == 3u) {
        value1 = 3u;
        goto done7;
    }
    value1 = 4u;
    word1 = value1;
    if (value6 < word1) {
        value1 = 3u;
        goto done7;
    }
    if (S32(load<S8>(value8, 3)) >= 0) goto done7;
    if (value6 == 4u) goto done7;
    value1 = U32(U32(value6 < 5u) ? 4u : 5u);
done7:;
    store<U8>(6245088u, 0, value2);
    value4 = value1 + 4u;
    word1 = value4;
    if (value6 < word1) {
        value4 = value1;
        goto done11;
    }
    value23 = load<F32>((value1 + value8), 0u);
    magnitude = __builtin_fabsf(value23);
    word3 = magnitude >= __builtin_inff();
    word2 = magnitude < 1.1754944e-38f;
    value23 = word2 ? 0.0f : (U32(value23 == value23) ? (word3 ? 0.0f : value23) : 0.0f);
done11:;
    store<F32>(6245092u, 0, value23);
    value1 = 0u;
    value2 = load<U32>(6245104u, 0);
    word0 = value2;
    if (!word0) goto done13;
    value1 = value2;
    value2 = load<U32>(6245108u, 0);
    word0 = value2;
    if (!word0) goto done13;
    value3 = load<U32>(6245096u, 0);
    value1 = 0u;
    do {
        if (S32(U32(load<S8>((value1 + value3), 0u))) < 0) goto done15;
        value0 = load<U32>(6245100u, 0) + (value1 * 12u);
        word0 = value0;
        if (S32(load<S8>(word0, 11)) >= 0) goto done15;
        freeblock(load<U32>(value0, 0));
        value3 = load<U32>(6245096u, 0);
        value2 = load<U32>(6245108u, 0);
    done15:;
        ++value1;
        word0 = value1;
    } while (word0 != value2);
    store<U32>(6245104u, 0, 0u);
    word0 = fillmemory(value3, 128u, (value2 + 8u));
    store<U8>((load<U32>(6245096u, 0) + value2), 0u, 255u);
    value2 = load<U32>(6245108u, 0);
    value1 = load<U32>(6245104u, 0);
    store<U32>(6245116u, 0, (U32(U32(value2 == 7u) ? 6u : (value2 - (value2 >> 3))) - value1));
done13:;
    value2 = value4 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value4;
        goto done18;
    }
    value0 = load<S8>((value4 + value8), 0u);
    value3 = value0 & 127u;
    if (S32(value0) >= 0) goto done20;
    if (value2 == value6) goto done20;
    value0 = value4 + 2u;
    word1 = value0;
    if (value6 < word1) {
        value0 = value2;
        goto done21;
    }
    value7 = U32(load<U8>((value2 + value8), 0u));
done21:;
    value3 = ((value7 & 127u) << 7) | value3;
    if (S32(S8(value7)) >= 0) {
        value2 = value0;
        goto done20;
    }
    if (value0 == value6) {
        value2 = value0;
        goto done20;
    }
    value4 = 0u;
    value2 = value0 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value0;
        goto done25;
    }
    value4 = U32(load<U8>((value0 + value8), 0u));
done25:;
    value3 = ((value4 & 127u) << 14) | value3;
    if (S32(S8(value4)) >= 0) goto done20;
    if (value2 == value6) goto done20;
    value4 = 0u;
    value0 = value2 + 1u;
    word1 = value0;
    if (value6 < word1) {
        value0 = value2;
        goto done27;
    }
    value4 = U32(load<U8>((value2 + value8), 0u));
done27:;
    value3 = ((value4 & 127u) << 21) | value3;
    if (S32(S8(value4)) >= 0) {
        value2 = value0;
        goto done20;
    }
    if (value0 == value6) {
        value2 = value0;
        goto done20;
    }
    value4 = 0u;
    value2 = value0 + 1u;
    word1 = value2;
    if (value6 < word1) {
        value2 = value0;
        goto done31;
    }
    value4 = U32(load<U8>((value0 + value8), 0u)) << 28;
done31:;
    value3 = value3 | value4;
done20:;
    value11 = 7u;
    if (value3 != 7u) {
        value11 = value3;
        goto done18;
    }
    value0 = 4294967295u >> (U32(__builtin_clzg(U32(U32(value1 > 8u) ? value1 : 8u), 32)) & 31);
    word0 = value0;
    if (word0 <= load<U32>(6245108u, 0)) goto done17;
    rehashtextset(6245096u, value0);
    goto done17;
done18:;
    resizetextset(6245096u, (value11 + (U32((sdiv<S64>((U64(value11) - 1ull), 7ull))))));
    if (!value11) goto done16;
done17:;
    value17 = value6 + value8;
repeat34:;
    value9 = value2 + value8;
    value3 = value9;
    word0 = value3;
    if (value2 >= value6) goto done35;
    do {
        value0 = value2 + 1u;
        if (!U32(load<U8>((value2 + value8), 0u))) {
            value2 = value0;
            goto done35;
        }
        ++value3;
        value2 = value0;
        word0 = value2;
    } while (word0 != value6);
    value2 = value6;
    value3 = value17;
done35:;
    value7 = value3 - value9;
    value20 = U64(value7) << (32ull & 63);
    value22 = U64(value9);
    value1 = value9;
    value0 = value7;
    value4 = value0;
    word0 = value4;
    if (value0 < 4u) goto done38;
    value3 = value7;
    value0 = value3;
    value4 = value0 - 4u;
    word0 = value4;
    if (!(word0 & 4u)) {
        value1 = value9 + 4u;
        value3 = value4;
        value0 = load<U32>(value9, 0) * 1540483477u;
        value0 = (((value0 >> 24) ^ value0) * 1540483477u) ^ (value7 * 1540483477u);
    }
    if (value4 < 4u) goto done38;
    do {
        value4 = load<U32>(value1, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value1, 0) * 1540483477u;
        value0 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value0 * 1540483477u)) * 1540483477u);
        value1 = value1 + 8u;
        value3 = value3 - 8u;
        value4 = value3;
        word0 = value4;
    } while (value3 > 3u);
done38:;
    value20 = value20 | value22;
    switch ((value4 - 1u)) {
        case 0: goto done42;
        case 1: goto done43;
        case 2: goto done44;
        default: goto done41;
    }
done44:;
    value0 = (U32(load<U8>(value1, 2)) << 16) ^ value0;
done43:;
    value0 = (U32(load<U8>(value1, 1)) << 8) ^ value0;
done42:;
    value0 = (value0 ^ U32(load<U8>(value1, 0))) * 1540483477u;
done41:;
    value0 = ((value0 >> 13) ^ value0) * 1540483477u;
    value22 = (U64(((value0 >> 15) ^ value0))) * 3432918353ull;
    value21 = (value22 >> (32ull & 63)) ^ value22;
    value22 = (value21 & 127ull) * 72340172838076673ull;
    value4 = U32(value21);
    value1 = value4 >> 7;
    value0 = 0u;
    value12 = load<U32>(6245100u, 0);
    value14 = load<U32>(6245096u, 0);
    value3 = load<U32>(6245108u, 0);
    value10 = U32((value20 >> (32ull & 63)));
    if (value10) {
        value18 = U32(value20);
    repeat49:;
        value15 = value1 & value3;
        value21 = load<U64>((value14 + value15), 0u);
        value20 = value21 ^ value22;
        value20 = ((value20 ^ 18446744073709551615ull) & (value20 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value20)) {
            do {
                value16 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value15) & value3;
                value1 = value12 + (value16 * 12u);
                word1 = textview{value1}.size(value13);
                if (value10 == word1) {
                    word0 = load<U32>(value1, 0);
                    if (!(comparebytes((value13 ? word0 : value1), value18, value10))) goto done47;
                }
                value20 = (value20 - 1ull) & value20;
                wide0 = value20;
            } while (wide0 != 0ull);
        }
        word0 = ((value21 & ((value21 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done46;
        value0 = value0 + 8u;
        value1 = value0 + value15;
        goto repeat49;
    }
repeat53:;
    value1 = value1 & value3;
    value21 = load<U64>((value14 + value1), 0u);
    value20 = value21 ^ value22;
    value20 = ((value20 ^ 18446744073709551615ull) & (value20 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value20)) {
        do {
            value16 = ((U32(U64(__builtin_ctzg(value20, 64))) >> 3) + value1) & value3;
            value10 = value12 + (value16 * 12u);
            word0 = !textview{value10}.size();
            if (word0) goto done47;
            value20 = (value20 - 1ull) & value20;
            wide0 = value20;
        } while (!U32(!wide0));
    }
    word0 = ((value21 & ((value21 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done46;
    value0 = value0 + 8u;
    value1 = value0 + value1;
    goto repeat53;
done47:;
    if (!(value16 != 4294967295u)) {
    done46:;
        value3 = claimtextslot(6245096u, value4);
        if (value7 >= 4294967280u) goto done5;
        value1 = load<U32>(6245100u, 0) + (value3 * 12u);
        if (value7 >= 11u) {
            value12 = (value7 + 16u) & 4294967280u;
            allocatedblock = newblock(value12);
            store<U32>(value1, 8, (value12 | 2147483648u));
            store<U32>(value1, 0, allocatedblock);
            store<U32>(value1, 4, value7);
            value1 = allocatedblock;
            goto done57;
        }
        store<U8>(value1, 11, value7);
        if (value7) {
        done57:;
            word0 = copymemory(value1, value9, value7);
        }
        store<U8>((value1 + value7), 0u, 0u);
        value0 = value4 & 127u;
        store<U8>((load<U32>(6245096u, 0) + value3), 0u, value0);
        word0 = load<U32>(6245096u, 0);
        value1 = load<U32>(6245108u, 0);
        store<U8>((word0 + ((value1 & (value3 - 8u)) + (value1 & 7u))), 1u, value0);
    }
    ++value19;
    word0 = value19;
    if (word0 != value11) goto repeat34;
done16:;
    freeblock(load<U32>(frame, 12));
    if (!load<U8>(frame, 28)) goto done6;
    textview{frame, 16}.release();
done6:;
    clientmem::popframe(frame, 32);
    return;
done5:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 624
U32 browserhooks624(U32 arg1, U32 arg2) {
    U32 scratch2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 word0, word1, word2, word3, word4, word5;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F32 value38 = 0, real4, real3, real0, real1;
    F32 magnitude;
    U64 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, wide1;
    U64 wide2;
    F64 value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0, value49 = 0;
    F64 rootvalue;
    F64 value50 = 0, decimal0, decimal1, decimal2;
    frame = clientmem::pushframe(704);
    value5 = load<U32>(arg2, 36);
    word0 = value5;
    if (word0 & 128u) {
        value5 = recordreaders552(arg2);
        store<U32>(arg2, 36, value5);
    }
    if (!(value5 & 15u)) goto done4;
    if (!load<U32>(arg1, 304)) goto done4;
    if ((value5 & 192u) == 128u) {
        word5 = load<F32>(arg2, 32) != 1.0f;
        word4 = load<F32>(arg2, 28) != 0.0f;
        word3 = load<F32>(arg2, 24) != 0.0f;
        value5 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg2, 36, value5);
    }
    if (!(value5 & 8u)) goto branch12;
    owners471((frame + 80u), arg1, 0u);
    store<U8>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U8>(arg1, 389, 0u);
    store<U32>(arg1, 380, 0u);
    store<U32>(arg1, 304, 0u);
    store<U32>(arg1, 260, 0u);
    store<U64>(arg1, 392, 4ull);
    value6 = load<U8>(frame, 84);
    store<U8>(arg1, 388, value6);
    if (load<U8>(6563224u, 0)) {
        value9 = load<U32>(6563220u, 0);
        goto done13;
    }
    store<U8>(frame, 112, 0u);
    store<U64>((frame + 64u), 0u, load<U64>(frame, 104));
    store<U32>(frame, 72, load<U32>(frame, 112));
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 56, load<U64>(frame, 96));
    owners541((frame + 528u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 56u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value9 = load<U32>(frame, 528);
    store<U32>(6563220u, 0, value9);
done13:;
    if (value9) {
        store<U32>(value9, 0, (load<U32>(value9, 0) + 1u));
    }
    value5 = load<U32>(arg2, 36);
    word0 = value5;
    if ((word0 & 192u) == 128u) {
        word5 = load<F32>(arg2, 32) != 1.0f;
        word4 = load<F32>(arg2, 28) != 0.0f;
        word3 = load<F32>(arg2, 24) != 0.0f;
        value5 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg2, 36, value5);
    }
    if (!(value5 & 8u)) goto done7;
    value28 = 1.0f;
    value44 = F64(load<F32>(arg2, 24));
    value45 = F64(load<F32>(arg2, 28));
    rootvalue = __builtin_sqrt(((value44 * value44) + (value45 * value45)));
    if (rootvalue != 0.0) {
        value46 = 1.0 / rootvalue;
        value45 = value46 * value45;
        value44 = value46 * value44;
        value46 = value46 * (F64((load<F32>(arg2, 32) + -6.103515625e-05f)));
        value47 = (value45 * (value44 - value44)) * value46;
        if (value47 != value47) goto done17;
        if (U32(value44 == 0.0) & U32(value45 == 0.0)) goto done17;
        value28 = F32(value46);
        value27 = F32(value44);
        value26 = F32(value45);
    }
    value3 = load<U32>(frame, 80);
    value29 = load<F32>(value3, 60);
    value30 = load<F32>(value3, 68);
    value5 = value27 >= 0.0f;
    value31 = load<F32>((value3 + 64u), 0u);
    value32 = load<F32>(value3, 72);
    value8 = value26 >= 0.0f;
    value33 = value28 + ((value27 * (value5 ? value29 : value30)) + (value26 * (value8 ? value31 : value32)));
    word2 = (value33 * (value28 + ((value27 * (value5 ? value30 : value29)) + (value26 * (value8 ? value32 : value31))))) > 0.0f;
    switch (U32(U32(word2 ? U32(!U32(value33 < 0.0f)) : 2u) - 1u)) {
        case 0: goto done7;
        case 1: goto done19;
        default: goto done17;
    }
done19:;
    store<U64>(frame, 664, 550821167104ull);
    store<U64>(frame, 656, 0ull);
    store<F32>(frame, 648, value26);
    store<F32>(frame, 632, value26);
    value31 = -value26;
    value29 = value28 * value31;
    store<F32>(frame, 652, value29);
    store<F32>(frame, 636, value27);
    value30 = -value27;
    store<F32>(frame, 644, value30);
    value28 = value28 * value30;
    store<F32>(frame, 640, value28);
    value5 = recordreaders552((frame + 632u));
    store<U32>(frame, 668, value5);
    value8 = value5 & 15u;
    if (!value8) {
        store<U64>(frame, 616, load<U64>(frame, 664));
        store<U64>(frame, 608, load<U64>(frame, 656));
        store<U64>(frame, 600, load<U64>(frame, 648));
        store<U64>(frame, 592, load<U64>(frame, 640));
        store<U64>(frame, 584, load<U64>(frame, 632));
        goto done10;
    }
    if (value8 <= 3u) {
        if (value5 & 2u) {
            value26 = 1.0f / value26;
            value27 = (value26 - value26) * value26;
            real0 = value27;
            if (real0 != value27) goto done22;
            value27 = value26 * (-value28);
            value28 = value26 * (-value29);
            value29 = (value27 - value27) * value28;
            real0 = value29;
            if (real0 == value29) goto done21;
            goto done22;
        }
        value26 = (value28 - value28) * value29;
        real0 = value26;
        if (real0 != value26) goto done22;
        store<U32>(frame, 616, 1065353216u);
        store<U64>(frame, 608, 0ull);
        store<U64>(frame, 596, 4575657221408423936ull);
        store<U64>(frame, 584, 1065353216ull);
        store<F32>(frame, 604, (-value29));
        store<F32>(frame, 592, (-value28));
        store<U32>(frame, 620, U32(U32(value28 != 0.0f) ? 17u : U32(U32(value29 != 0.0f) ? 17u : 16u)));
        goto done10;
    }
    value45 = F64(value26);
    decimal0 = 0.0;
    decimal1 = 1.0;
    value8 = value5 & 8u;
    if (value8) {
        value44 = F64(value30);
        value46 = F64(value29);
        decimal2 = (F64(value28) * ((value44 * 0.0) + (value45 * -0.0))) + ((value45 * ((value46 * -0.0) + value45)) + (((value46 * 0.0) - value44) * F64(value27)));
        goto done25;
    }
    decimal2 = (value45 * value45) - (F64(value27) * F64(value30));
done25:;
    magnitude = __builtin_fabsf(F32(decimal2));
    word2 = magnitude <= 1.4551915e-11f;
    value44 = word2 ? decimal0 : (decimal1 / decimal2);
    if (value44 == 0.0) goto done22;
    if (value8) {
        value46 = value44 * (F64(((value28 * value30) + (value29 * value31))));
        value47 = value44 * (F64(((value27 * value29) - (value26 * value28))));
        value32 = value26 * -0.0f;
        value31 = F32((value44 * (F64(((value27 * 0.0f) + value32)))));
        value48 = F64(((value29 * 0.0f) + value27));
        value49 = F64(((value28 * 0.0f) + value30));
        value27 = F32((value44 * (F64(((value26 * value26) + (value27 * value27))))));
        value28 = F32((value44 * (F64((value26 + (value28 * -0.0f))))));
        value26 = F32((value44 * (F64((value26 + (value29 * -0.0f))))));
        real0 = F32((value44 * (F64(((value30 * 0.0f) + value32)))));
        goto done27;
    }
    value49 = F64(value30);
    value47 = F64(value28);
    value50 = F64(value29);
    value46 = ((value49 * value47) - (value45 * value50)) * value44;
    value48 = F64(value27);
    value47 = ((value48 * value50) - (value45 * value47)) * value44;
    value27 = 1.0f;
    value26 = F32((value44 * value45));
    value28 = value26;
    real0 = value28;
    value31 = 0.0f;
    real0 = 0.0f;
done27:;
    value29 = real0;
    value30 = F32((value44 * value49));
    value32 = F32(value47);
    value33 = F32((value44 * value48));
    value34 = F32(value46);
    value35 = ((((((((value26 - value26) * value30) * value32) * value33) * value28) * value34) * value29) * value31) * value27;
    real0 = value35;
    if (!(real0 == value35)) {
    done22:;
        store<U8>(frame, 584, 0u);
        store<U8>(frame, 624, 0u);
        goto done9;
    done21:;
        store<U32>(frame, 616, 1065353216u);
        store<U64>(frame, 608, 0ull);
        store<F32>(frame, 604, value28);
        store<F32>(frame, 600, value26);
        store<U32>(frame, 596, 0u);
        store<F32>(frame, 592, value27);
        store<U32>(frame, 588, 0u);
        store<F32>(frame, 584, value26);
        store<U32>(frame, 620, (value5 | 16u));
        goto done10;
    done17:;
        value5 = load<U32>(6563220u, 0);
        if (value5) {
            store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
        }
        if (!value9) goto done8;
        value3 = load<U32>(value9, 0);
        store<U32>(value9, 0, (value3 - 1u));
        if (value3 != 1u) goto done8;
        indirect371((value9 + 4u));
        freeblock(value9);
        goto done8;
    branch12:;
        if (value5 & 128u) {
            value5 = recordreaders552(arg2);
            store<U32>(arg2, 36, value5);
        }
        if (value5 & 16u) {
            value6 = load<U32>(arg1, 260);
            word0 = value6;
            if (word0 < 2u) goto done31;
            value7 = load<U32>(arg1, 256);
            value26 = load<F32>(value7, 0);
            value10 = 1u;
            value3 = 1u;
            do {
                real0 = value26;
                value8 = value7 + (value3 << 3);
                value26 = load<F32>(value8, 0);
                real1 = value26;
                if (real0 != real1) {
                    real0 = load<F32>((value8 - 4u), 0u);
                    if (real0 != load<F32>(value8, 4)) goto done34;
                }
                ++value3;
                value10 = U32(value3 < value6);
            } while (value3 != value6);
        done34:;
            if (!(value10 & 1u)) goto done31;
        }
        store<U8>(arg1, 404, 0u);
        if (load<U32>(arg1, 392) > 2u) goto done6;
        store<U32>(arg1, 392, 4u);
        goto done6;
    done31:;
        value7 = load<U8>(arg1, 404);
        if (((value7 - 1u) & 255u) > 1u) goto done6;
        value10 = U32(load<U8>(arg1, 406));
        value3 = U32(load<U8>(arg1, 405));
        if (value5 & 128u) {
            value5 = recordreaders552(arg2);
            store<U32>(arg2, 36, value5);
        }
        if (!(value5 & 15u)) goto done37;
        value6 = value7 == 2u;
        value13 = value6 & (value3 & 1u);
        value3 = value3 >> (value6 & 31);
        value27 = load<F32>(arg2, 0);
        real0 = value27;
        if (real0 != 0.0f) {
            value26 = load<F32>(arg2, 16);
            if (value27 > 0.0f) {
                value6 = 0u;
                value8 = 0u;
                word0 = value26 > 0.0f;
                goto done38;
            }
            value8 = 2u;
            value6 = 0u;
            word0 = !U32(value26 > 0.0f);
            goto done38;
        }
        value26 = load<F32>(arg2, 12);
        if (load<F32>(arg2, 4) > 0.0f) {
            value8 = 0u;
            value6 = 1u;
            word0 = value26 > 0.0f;
            goto done38;
        }
        value6 = 1u;
        value8 = 2u;
        word0 = !U32(value26 > 0.0f);
    done38:;
        if (word0 != value6) {
            value10 = U32((value10 & 255u) == 1u);
            value3 = (value3 - (value6 | value8)) & 3u;
            if (value7 != 2u) goto done37;
            value3 = (value3 << 1) | value13;
            goto done37;
        }
        value10 = U32((value10 & 255u) != 1u);
        value3 = (((value6 - value3) + value8) + 2u) & 3u;
        if (value7 != 2u) goto done37;
        value3 = ((value3 << 1) | value13) ^ 1u;
    done37:;
        store<U8>(arg1, 405, value3);
        store<U8>(arg1, 406, value10);
        goto done6;
    }
    store<U32>(frame, 620, value5);
    store<F32>(frame, 616, value27);
    store<F32>(frame, 612, value31);
    store<F32>(frame, 608, value29);
    store<F32>(frame, 604, value34);
    store<F32>(frame, 600, value28);
    store<F32>(frame, 596, value33);
    store<F32>(frame, 592, value32);
    store<F32>(frame, 588, value30);
    store<F32>(frame, 584, value26);
done10:;
    store<U8>(frame, 624, 1u);
    recordwriters2488((frame + 96u), value3, (frame + 584u));
    value16 = load<U32>(frame, 96);
    if (!value16) goto done9;
    value39 = load<U64>(value16, 36);
    value40 = load<U64>(value16, 52);
    value41 = load<U64>(value16, 44);
    value42 = load<U64>(value16, 68);
    store<U64>(frame, 104, value42);
    value43 = load<U64>(value16, 60);
    store<U64>(frame, 96, value43);
    value5 = U32(load<U8>(value16, 88));
    value10 = U32(load<U8>(value16, 89));
    store<U64>(frame, 560, value42);
    store<U8>(frame, 571, U32(load<U8>(frame, 674)));
    store<U64>(frame, 544, value41);
    store<U64>(frame, 536, value40);
    store<U64>(frame, 528, value39);
    store<U64>(frame, 552, value43);
    store<U8>(frame, 568, value6);
    store<U16>(frame, 569, U32(load<U16>(frame, 672)));
    store<U8>(frame, 580, 1u);
    store<U8>(frame, 576, value10);
    store<U32>(frame, 572, value5);
    store<U64>(frame, 520, 9187343237679939583ull);
    store<U64>(frame, 512, 4286578687ull);
    store<U8>(frame, 502, 0u);
    store<U32>(frame, 472, (frame + 408u));
    store<U32>(frame, 396, (frame + 364u));
    store<U64>(frame, 476, 137438953472ull);
    store<U64>(frame, 400, 274877906944ull);
    store<U16>(frame, 500, 0u);
    store<U32>(frame, 496, 4294967295u);
    store<U16>(frame, 484, 0u);
    store<U64>(frame, 356, 274877906944ull);
    store<U64>(frame, 504, 0ull);
    store<U64>(frame, 488, 4ull);
    value17 = frame + 96u;
    store<U32>(frame, 352, value17);
    value11 = frame + 512u;
    scratch2 = clientmem::pushframe(944);
    store<U32>(scratch2, 652, 0u);
    value13 = (scratch2 + 512u) | 4u;
    store<U32>(scratch2, 512, value13);
    value8 = load<U32>(frame, 528);
    store<U32>(scratch2, 484, value8);
    store<U32>(scratch2, 480, value8);
    value12 = load<U32>(frame, 536);
    store<U32>(scratch2, 472, value12);
    value23 = value12 + load<U32>(frame, 540);
    store<U32>(scratch2, 476, value23);
    value5 = load<U32>(frame, 544);
    store<U16>(scratch2, 508, 0u);
    value24 = value5 ? (value5 - 4u) : 0u;
    store<U32>(scratch2, 488, value24);
    store<U8>(scratch2, 12, 0u);
    value20 = scratch2 + 448u;
    value14 = scratch2 + 16u;
    value25 = scratch2 + 492u;
    value5 = value8;
repeat44:;
    if (!(value12 != value23)) goto branch54;
    if ((value15 & 255u)) goto done53;
    value6 = value5;
repeat55:;
    value3 = U32(load<U8>(value12, 0));
    ++value12;
    switch (value3) {
        case 0: goto done57;
        case 1: goto done52;
        case 2: goto done52;
        case 3: goto done52;
        case 4: goto done52;
        case 5: goto done56;
        default: goto done52;
    }
done57:;
    value7 = 1u;
    value8 = value6;
    value5 = value8 + 8u;
    value6 = value5;
    word0 = value6;
done56:;
    if (value12 != value23) goto repeat55;
    store<U8>(scratch2, 509, value7);
    store<U32>(scratch2, 484, value8);
    store<U32>(scratch2, 480, value5);
    store<U32>(scratch2, 472, value23);
branch54:;
    if (!(value15 & 255u)) goto done50;
    value39 = load<U64>((value5 - 8u), 0u);
    store<U64>(scratch2, 492, value39);
    value40 = load<U64>(value8, 0);
    store<U16>(scratch2, 508, 256u);
    store<U64>(scratch2, 500, value40);
    value15 = 0u;
    value7 = 1u;
    value12 = value23;
    goto done48;
done53:;
    value3 = U32(load<U8>(value12, 0));
    ++value12;
    value21 = value7;
    value6 = value5;
    switch (value3) {
        case 0: goto done59;
        case 1: goto done51;
        case 2: goto done51;
        case 3: goto done51;
        case 4: goto done51;
        case 5: goto done58;
        default: goto done51;
    }
done59:;
    store<U32>(scratch2, 472, value12);
    value39 = load<U64>((value5 - 8u), 0u);
    store<U64>(scratch2, 492, value39);
    value40 = load<U64>(value8, 0);
    store<U16>(scratch2, 508, 256u);
    store<U64>(scratch2, 500, value40);
    store<U32>(scratch2, 484, value5);
    value3 = value5 + 8u;
    store<U32>(scratch2, 480, value3);
    value15 = 0u;
    value7 = 1u;
    value8 = value5;
    value5 = value3;
    goto done48;
done58:;
    store<U32>(scratch2, 472, value12);
    value39 = load<U64>((value5 - 8u), 0u);
    store<U64>(scratch2, 492, value39);
    value40 = load<U64>(value8, 0);
    store<U16>(scratch2, 508, 256u);
    store<U64>(scratch2, 500, value40);
    value15 = 0u;
    value7 = 1u;
    goto done48;
done52:;
    store<U32>(scratch2, 484, value8);
    value21 = value7;
done51:;
    store<U32>(scratch2, 472, value12);
    value15 = 1u;
    store<U16>(scratch2, 508, 1u);
    value19 = value3 - 1u;
    value24 = value24 + ((value19 & value3) << 1);
    store<U32>(scratch2, 488, value24);
    value5 = value6 + (((value3 << 2) + 8u) & 2040u);
    store<U32>(scratch2, 480, value5);
    value3 = value6 - 8u;
    value7 = 0u;
    switch (value19) {
        case 0: goto done64;
        case 1: goto done63;
        case 2: goto done62;
        case 3: goto done61;
        default: goto repeat44;
    }
done64:;
    value39 = load<U64>(value3, 0);
    goto done47;
done63:;
    if (!recordwriters1916(scratch2, value3, value11)) goto repeat44;
    goto done46;
done62:;
    value26 = load<F32>(value24, 0);
    real0 = value26;
    if (real0 <= 0.0f) {
        store<U32>(scratch2, 652, 1u);
        value7 = load<U32>(scratch2, 512);
        if (value7 == value13) goto done67;
        if (!value7) goto done67;
        freeblock(value7);
    done67:;
        store<U32>(scratch2, 512, value13);
        store<U64>(scratch2, 516, load<U64>(value3, 0));
        value26 = load<F32>(value6, 8);
        value27 = load<F32>(value3, 0);
        real1 = load<F32>((value6 - 4u), 0u);
        store<F32>(scratch2, 528, ((real1 + load<F32>(value6, 12)) * 0.5f));
        store<F32>(scratch2, 524, ((value27 + value26) * 0.5f));
        store<U64>(scratch2, 532, load<U64>(value6, 8));
        value7 = 0u;
        value3 = value13;
        if (S32(load<U32>(scratch2, 652)) <= 0) goto repeat44;
        goto done65;
    }
    store<U64>(scratch2, 744, load<U64>(value3, 8));
    store<U64>(scratch2, 752, load<U64>(value3, 16));
    store<U64>(scratch2, 736, load<U64>(value3, 0));
    value27 = value26 - value26;
    value26 = U32(value26 > 0.0f) ? (U32(value27 == value27) ? value26 : 1.0f) : 1.0f;
    store<F32>(scratch2, 760, value26);
    value6 = 0u;
    value27 = load<F32>(scratch2, 736);
    value30 = load<F32>(scratch2, 740);
    value28 = load<F32>(scratch2, 744);
    value29 = load<F32>(scratch2, 748);
    value31 = load<F32>(scratch2, 752);
    value32 = load<F32>(scratch2, 756);
    value33 = (((((value27 - value27) * value30) * value28) * value29) * value31) * value32;
    if (value33 != value33) goto done68;
    if (value26 < 0.0f) goto done68;
    value33 = value26 - value26;
    if (value33 != value33) goto done68;
    value26 = value26 + -1.0f;
    value26 = value26 / ((value26 + 2.0f) * 4.0f);
    value27 = value26 * ((value27 - (value28 + value28)) + value31);
    value26 = value26 * ((value30 - (value29 + value29)) + value32);
    value26 = __builtin_sqrtf(((value27 * value27) + (value26 * value26)));
    real0 = value26;
    if (real0 <= 0.25f) goto done68;
    value6 = 1u;
    value26 = value26 * 0.25f;
    real0 = value26;
    if (real0 <= 0.25f) goto done68;
    value6 = 2u;
    value26 = value26 * 0.25f;
    real0 = value26;
    if (real0 <= 0.25f) goto done68;
    value6 = 3u;
    value26 = value26 * 0.25f;
    real0 = value26;
    if (real0 <= 0.25f) goto done68;
    value6 = 4u;
    if ((value26 * 0.25f) <= 0.25f) goto done68;
    value6 = 5u;
done68:;
    store<U32>(scratch2, 652, (1u << (value6 & 31)));
    value7 = (2u << (value6 & 31)) | 1u;
    value3 = load<U32>(scratch2, 512);
    word0 = value3;
    if (word0 == value13) goto done69;
    if (!value3) goto done69;
    freeblock(value3);
done69:;
    value3 = value13;
    if (value7 >= 18u) {
        value3 = allocblock((value7 << 3));
        word0 = value3;
        if (!word0) goto done60;
    }
    store<U32>(scratch2, 512, value3);
    store<U32>(scratch2, 652, (recordwriters1561((scratch2 + 736u), value3, value6)));
done65:;
    value6 = 0u;
    do {
        if (!(!recordwriters1916(scratch2, value3, value11))) {
            recordwriters1914(scratch2, U32((value21 & 255u) != 0u), value17);
        }
        value3 = value3 + 16u;
        value7 = 0u;
        ++value6;
        word0 = value6;
    } while (S32(word0) < S32(load<U32>(scratch2, 652)));
    goto repeat44;
done61:;
    store<U32>(scratch2, 4, value20);
    store<U32>(scratch2, 0, value14);
    recordwriters698((scratch2 + 736u), value3, 4u);
    if (!load<U8>(scratch2, 752)) {
        value30 = 0.0f;
        value28 = 0.0f;
        value29 = 0.0f;
        real0 = 0.0f;
        goto done73;
    }
    value30 = load<F32>(scratch2, 744);
    value28 = load<F32>(scratch2, 740);
    value29 = load<F32>(scratch2, 736);
    real0 = load<F32>(scratch2, 748);
done73:;
    value26 = real0;
    if (!U32(real0 > load<F32>(value11, 4))) goto done49;
    if (!U32(value28 < load<F32>(value11, 12))) goto done49;
    if (value29 < -4194304.0f) goto done76;
    if (value28 < -4194304.0f) goto done76;
    if (value30 > 4194304.0f) goto done76;
    if (!(!U32(value26 > 4194304.0f))) {
    done76:;
        value39 = load<U64>(value3, 0);
        value40 = load<U64>(value6, 16);
        store<U32>(scratch2, 4, value20);
        store<U32>(scratch2, 0, value14);
        store<U64>(scratch2, 664, value40);
        store<U64>(scratch2, 656, value39);
        word3 = load<U8>(scratch2, 12);
        value7 = buffers1913((scratch2 + 656u), value11, (scratch2 + 736u), word3);
        if (S32(value7) <= 0) goto done49;
        value3 = 0u;
        value39 = load<U64>(scratch2, 736);
        value6 = load<U32>(scratch2, 0);
        do {
            value15 = load<U32>(scratch2, 4);
            store<U32>(scratch2, 4, (value15 + 1u));
            ++value3;
            value40 = load<U64>(((scratch2 + 736u) + (value3 << 3)), 0u);
            store<U8>(value15, 0, 1u);
            if (S32(((value6 - value14) + 16u)) >= 440) goto done45;
            store<U64>(value6, 0, value39);
            value6 = load<U32>(scratch2, 0);
            store<U64>(value6, 8, value40);
            value6 = value6 + 16u;
            store<U32>(scratch2, 0, value6);
            value39 = value40;
        } while (value3 != value7);
        goto done49;
    }
    word0 = value3;
    value3 = scratch2 + 656u;
    value26 = load<F32>(value6, 4);
    value28 = load<F32>(value6, 12);
    real4 = load<F32>(value6, 20);
    value27 = load<F32>((value6 - 4u), 0u);
    real3 = ((value26 - value28) * 3.0f) + (real4 - value27);
    value28 = value28 + ((value27 - value26) - value26);
    value19 = recordwriters589(real3, (value28 + value28), (value26 - value27), value3);
    recordwriters1169(word0, (scratch2 + 736u), value3, value19);
    if (S32(value19) <= 0) goto done78;
    value26 = load<F32>(scratch2, 764);
    store<F32>(scratch2, 772, value26);
    store<F32>(scratch2, 756, value26);
    if (value19 != 2u) goto done78;
    value26 = load<F32>(scratch2, 788);
    store<F32>(scratch2, 796, value26);
    store<F32>(scratch2, 780, value26);
done78:;
    value15 = 0u;
    if (S32(value19) < 0) goto done49;
repeat79:;
    value3 = (scratch2 + 736u) + (value15 * 24u);
    value6 = scratch2 + 880u;
    value26 = load<F32>(value3, 8);
    value28 = load<F32>(value3, 16);
    real4 = load<F32>(value3, 24);
    value27 = load<F32>(value3, 0);
    real3 = ((value26 - value28) * 3.0f) + (real4 - value27);
    value28 = value28 + ((value27 - value26) - value26);
    value22 = recordwriters589(real3, (value28 + value28), (value26 - value27), value6);
    recordwriters1169(value3, (scratch2 + 656u), value6, value22);
    if (S32(value22) <= 0) goto done80;
    value26 = load<F32>(scratch2, 680);
    store<F32>(scratch2, 688, value26);
    store<F32>(scratch2, 672, value26);
    if (value22 != 2u) goto done80;
    value26 = load<F32>(scratch2, 704);
    store<F32>(scratch2, 712, value26);
    store<F32>(scratch2, 696, value26);
done80:;
    value3 = 0u;
    if (S32(value22) < 0) goto done81;
repeat83:;
    value6 = value3;
    value3 = (scratch2 + 656u) + (value6 * 24u);
    value34 = load<F32>(value3, 4);
    value35 = load<F32>(value3, 28);
    value7 = value34 > value35;
    if (value7) {
        store<U64>(scratch2, 816, load<U64>(value3, 24));
        store<U64>(scratch2, 824, load<U64>(value3, 16));
        store<U64>(scratch2, 832, load<U64>(value3, 8));
        value39 = load<U64>(value3, 0);
        store<U64>(scratch2, 840, value39);
        real0 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
        goto done84;
    }
    store<U64>(scratch2, 840, load<U64>(value3, 24));
    store<U64>(scratch2, 832, load<U64>(value3, 16));
    store<U64>(scratch2, 816, load<U64>(value3, 0));
    store<U64>(scratch2, 824, load<U64>(value3, 8));
    real0 = load<F32>(scratch2, 844);
done84:;
    value32 = real0;
    value26 = load<F32>(value11, 4);
    real1 = value26;
    if (value32 <= real1) goto done87;
    value31 = load<F32>(scratch2, 820);
    real0 = value31;
    value28 = load<F32>(value11, 12);
    real1 = value28;
    if (real0 >= real1) goto done87;
    if (value26 > value31) {
        if (!(recordwriters1400((scratch2 + 816u), value26, (scratch2 + 880u)))) {
            value33 = value26 - value31;
            value26 = load<F32>(scratch2, 828);
            value36 = (value26 - value31) * 3.0f;
            value27 = load<F32>(scratch2, 836);
            value37 = (value31 + ((value27 - value26) - value26)) * 3.0f;
            value31 = (((value26 - value27) * 3.0f) + value32) - value31;
            value26 = 0.5f;
            value29 = 3.4028235e+38f;
            value30 = 0.0f;
            value28 = 0.25f;
            do {
                value27 = value26 * ((((value31 * value26) + value37) * value26) + value36);
                value38 = __builtin_fabsf((value27 - value33));
                value3 = value29 > value38;
                value30 = value3 ? value26 : value30;
                value29 = value3 ? value38 : value29;
                real0 = value29;
                if (!U32(real0 > 0.25f)) goto done92;
                value27 = value26 + (U32(value27 < value33) ? value28 : (-value28));
                value3 = U32(value26 != value27);
                value28 = value28 * 0.5f;
                value26 = value27;
            } while (value3);
        done92:;
            recordwriters716((scratch2 + 816u), (scratch2 + 880u), value30);
        }
        value28 = load<F32>(scratch2, 916);
        value26 = load<F32>(value11, 4);
        real0 = value26;
        if (!U32(real0 > load<F32>(scratch2, 908))) goto done93;
        if (!U32(value26 > value28)) goto done93;
        if (!U32(load<F32>(scratch2, 924) < value26)) goto done93;
        store<U64>(scratch2, 872, load<U64>(scratch2, 928));
        store<U64>(scratch2, 864, load<U64>(scratch2, 920));
        store<U64>(scratch2, 848, load<U64>(scratch2, 904));
        store<U64>(scratch2, 856, load<U64>(scratch2, 912));
        if (!(recordwriters1400((scratch2 + 848u), value26, (scratch2 + 880u)))) {
            real0 = value26;
            value26 = load<F32>(scratch2, 852);
            value31 = real0 - value26;
            value27 = load<F32>(scratch2, 860);
            value33 = (value27 - value26) * 3.0f;
            value28 = load<F32>(scratch2, 868);
            value36 = (value26 + ((value28 - value27) - value27)) * 3.0f;
            value37 = (((value27 - value28) * 3.0f) + load<F32>(scratch2, 876)) - value26;
            value26 = 0.5f;
            value29 = 3.4028235e+38f;
            value30 = 0.0f;
            value28 = 0.25f;
            do {
                value27 = value26 * ((((value37 * value26) + value36) * value26) + value33);
                value38 = __builtin_fabsf((value27 - value31));
                value3 = value29 > value38;
                value30 = value3 ? value26 : value30;
                value29 = value3 ? value38 : value29;
                real0 = value29;
                if (!U32(real0 > 0.25f)) goto done96;
                value27 = value26 + (U32(value27 < value31) ? value28 : (-value28));
                value3 = U32(value26 != value27);
                value28 = value28 * 0.5f;
                value26 = value27;
            } while (value3);
        done96:;
            recordwriters716((scratch2 + 848u), (scratch2 + 880u), value30);
        }
        value26 = load<F32>(value11, 4);
        value28 = load<F32>(scratch2, 916);
    done93:;
        store<F32>(scratch2, 908, value26);
        if (value26 > value28) {
            store<F32>(scratch2, 916, value26);
        }
        value39 = load<U64>(scratch2, 904);
        store<U64>(scratch2, 816, value39);
        store<U64>(scratch2, 824, load<U64>(scratch2, 912));
        store<U64>(scratch2, 832, load<U64>(scratch2, 920));
        value31 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
        value28 = load<F32>(value11, 12);
    }
    if (!U32(value28 < value32)) {
        real0 = load<F32>(scratch2, 840);
        goto done88;
    }
    if (!(recordwriters1400((scratch2 + 816u), value28, (scratch2 + 880u)))) {
        value33 = value28 - value31;
        value26 = load<F32>(scratch2, 828);
        value36 = (value26 - value31) * 3.0f;
        value27 = load<F32>(scratch2, 836);
        value37 = (value31 + ((value27 - value26) - value26)) * 3.0f;
        value32 = (((value26 - value27) * 3.0f) + value32) - value31;
        value26 = 0.5f;
        value29 = 3.4028235e+38f;
        value30 = 0.0f;
        value28 = 0.25f;
        do {
            value27 = value26 * ((((value32 * value26) + value37) * value26) + value36);
            value38 = __builtin_fabsf((value27 - value33));
            value3 = value29 > value38;
            value30 = value3 ? value26 : value30;
            value29 = value3 ? value38 : value29;
            real0 = value29;
            if (!U32(real0 > 0.25f)) goto done101;
            value27 = value26 + (U32(value27 < value33) ? value28 : (-value28));
            value3 = U32(value26 != value27);
            value28 = value28 * 0.5f;
            value26 = value27;
        } while (value3);
    done101:;
        recordwriters716((scratch2 + 816u), (scratch2 + 880u), value30);
    }
    value26 = load<F32>(value11, 12);
    store<F32>(scratch2, 908, value26);
    if (value26 < load<F32>(scratch2, 900)) {
        store<F32>(scratch2, 900, value26);
    }
    store<U64>(scratch2, 824, load<U64>(scratch2, 888));
    store<U64>(scratch2, 832, load<U64>(scratch2, 896));
    value39 = load<U64>(scratch2, 904);
    store<U64>(scratch2, 840, value39);
    value32 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
    real0 = __builtin_bit_cast(F32, U32(value39));
done88:;
    value33 = real0;
    value26 = load<F32>(scratch2, 816);
    real1 = value26;
    if (value33 < real1) {
        value39 = load<U64>(scratch2, 840);
        value40 = load<U64>(scratch2, 816);
        store<U64>(scratch2, 840, value40);
        store<U64>(scratch2, 816, value39);
        value41 = load<U64>(scratch2, 824);
        store<U64>(scratch2, 824, load<U64>(scratch2, 832));
        store<U64>(scratch2, 832, value41);
        value7 = U32(!U32(value34 > value35));
        value31 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
        value32 = __builtin_bit_cast(F32, (U32((value40 >> (32ull & 63)))));
        value33 = __builtin_bit_cast(F32, U32(value40));
        value26 = __builtin_bit_cast(F32, U32(value39));
    }
    value27 = load<F32>(value11, 0);
    real0 = value27;
    if (real0 >= value33) {
        value3 = load<U32>(scratch2, 4);
        store<U32>(scratch2, 4, (value3 + 1u));
        store<U8>(value3, 0, 1u);
        value3 = load<U32>(scratch2, 0);
        value18 = value3 + 16u;
        if (S32((value18 - value14)) >= 440) goto done86;
        store<F32>(value3, 8, value27);
        store<F32>(value3, 0, value27);
        store<F32>(value3, 12, (value7 ? value31 : value32));
        store<F32>(value3, 4, (value7 ? value32 : value31));
        store<U32>(scratch2, 0, value18);
        goto done87;
    }
    value29 = load<F32>(value11, 8);
    real0 = value29;
    if (real0 <= value26) {
        if (load<U8>(scratch2, 12)) goto done87;
        value3 = load<U32>(scratch2, 4);
        store<U32>(scratch2, 4, (value3 + 1u));
        store<U8>(value3, 0, 1u);
        value3 = load<U32>(scratch2, 0);
        value18 = value3 + 16u;
        if (S32((value18 - value14)) >= 440) goto done86;
        store<F32>(value3, 8, value29);
        store<F32>(value3, 0, value29);
        store<F32>(value3, 12, (value7 ? value31 : value32));
        store<F32>(value3, 4, (value7 ? value32 : value31));
        store<U32>(scratch2, 0, value18);
        goto done87;
    }
    if (value26 < value27) {
        if (!(recordwriters1912((scratch2 + 816u), value27, (scratch2 + 880u)))) {
            value31 = value27 - value26;
            value27 = load<F32>(scratch2, 824);
            value32 = (value27 - value26) * 3.0f;
            value28 = load<F32>(scratch2, 832);
            value34 = (value26 + ((value28 - value27) - value27)) * 3.0f;
            value35 = (((value27 - value28) * 3.0f) + value33) - value26;
            value26 = 0.5f;
            value29 = 3.4028235e+38f;
            value30 = 0.0f;
            value28 = 0.25f;
            do {
                value27 = value26 * ((((value35 * value26) + value34) * value26) + value32);
                value36 = __builtin_fabsf((value27 - value31));
                value3 = value29 > value36;
                value30 = value3 ? value26 : value30;
                value29 = value3 ? value36 : value29;
                real0 = value29;
                if (!U32(real0 > 0.25f)) goto done109;
                value27 = value26 + (U32(value27 < value31) ? value28 : (-value28));
                value3 = U32(value26 != value27);
                value28 = value28 * 0.5f;
                value26 = value27;
            } while (value3);
        done109:;
            recordwriters716((scratch2 + 816u), (scratch2 + 880u), value30);
        }
        value26 = load<F32>(value11, 0);
        value3 = load<U32>(scratch2, 4);
        store<U32>(scratch2, 4, (value3 + 1u));
        value27 = load<F32>(scratch2, 908);
        value28 = load<F32>(scratch2, 884);
        store<U8>(value3, 0, 1u);
        value3 = load<U32>(scratch2, 0);
        value18 = value3 + 16u;
        if (S32((value18 - value14)) >= 440) goto done86;
        store<F32>(value3, 8, value26);
        store<F32>(value3, 0, value26);
        store<F32>(value3, 12, (value7 ? value28 : value27));
        store<F32>(value3, 4, (value7 ? value27 : value28));
        store<F32>(scratch2, 904, value26);
        store<U32>(scratch2, 0, value18);
        if (value26 > load<F32>(scratch2, 912)) {
            store<F32>(scratch2, 912, value26);
        }
        value39 = load<U64>(scratch2, 904);
        store<U64>(scratch2, 816, value39);
        store<U64>(scratch2, 824, load<U64>(scratch2, 912));
        store<U64>(scratch2, 832, load<U64>(scratch2, 920));
        value29 = load<F32>(value11, 8);
        value26 = __builtin_bit_cast(F32, U32(value39));
    }
    if (value29 < value33) {
        if (!(recordwriters1912((scratch2 + 816u), value29, (scratch2 + 880u)))) {
            value31 = value29 - value26;
            value27 = load<F32>(scratch2, 824);
            value32 = (value27 - value26) * 3.0f;
            value28 = load<F32>(scratch2, 832);
            value34 = (value26 + ((value28 - value27) - value27)) * 3.0f;
            value33 = (((value27 - value28) * 3.0f) + value33) - value26;
            value26 = 0.5f;
            value29 = 3.4028235e+38f;
            value30 = 0.0f;
            value28 = 0.25f;
            do {
                value27 = value26 * ((((value33 * value26) + value34) * value26) + value32);
                value35 = __builtin_fabsf((value27 - value31));
                value3 = value29 > value35;
                value30 = value3 ? value26 : value30;
                value29 = value3 ? value35 : value29;
                real0 = value29;
                if (!U32(real0 > 0.25f)) goto done114;
                value27 = value26 + (U32(value27 < value31) ? value28 : (-value28));
                value3 = U32(value26 != value27);
                value28 = value28 * 0.5f;
                value26 = value27;
            } while (value3);
        done114:;
            recordwriters716((scratch2 + 816u), (scratch2 + 880u), value30);
        }
        value26 = load<F32>(value11, 8);
        store<F32>(scratch2, 904, value26);
        if (value26 < load<F32>(scratch2, 896)) {
            store<F32>(scratch2, 896, value26);
        }
        value3 = load<U32>(scratch2, 4);
        store<U32>(scratch2, 4, (value3 + 1u));
        store<U8>(value3, 0, 4u);
        value3 = load<U32>(scratch2, 0);
        word0 = value3;
        if (S32(((word0 - value14) + 32u)) >= 440) goto done82;
        if (value7) {
            value39 = load<U64>(scratch2, 904);
            store<U64>(value3, 0, value39);
            value3 = load<U32>(scratch2, 0);
            store<U64>(value3, 8, load<U64>(scratch2, 896));
            store<U64>(value3, 16, load<U64>(scratch2, 888));
            store<U64>(value3, 24, load<U64>(scratch2, 880));
            real0 = __builtin_bit_cast(F32, (U32((value39 >> (32ull & 63)))));
            goto done116;
        }
        store<U64>(value3, 0, load<U64>(scratch2, 880));
        store<U64>(value3, 8, load<U64>(scratch2, 888));
        store<U64>(value3, 24, load<U64>(scratch2, 904));
        store<U64>(value3, 16, load<U64>(scratch2, 896));
        value3 = load<U32>(scratch2, 0);
        real0 = load<F32>(scratch2, 908);
    done116:;
        value26 = real0;
        store<U32>(scratch2, 0, (value3 + 32u));
        value27 = load<F32>(value11, 8);
        value18 = load<U32>(scratch2, 4);
        store<U32>(scratch2, 4, (value18 + 1u));
        value28 = load<F32>(scratch2, 932);
        store<U8>(value18, 0, 1u);
        value18 = value3 + 48u;
        if (S32((value18 - value14)) >= 440) goto done86;
        store<F32>(value3, 40, value27);
        store<F32>(value3, 32, value27);
        store<F32>(value3, 44, (value7 ? value26 : value28));
        store<F32>(value3, 36, (value7 ? value28 : value26));
        store<U32>(scratch2, 0, value18);
        goto done87;
    }
    value3 = load<U32>(scratch2, 4);
    store<U32>(scratch2, 4, (value3 + 1u));
    store<U8>(value3, 0, 4u);
    value3 = load<U32>(scratch2, 0);
    word0 = value3;
    if (S32(((word0 - value14) + 32u)) >= 440) goto done82;
    if (value7) {
        store<U64>(value3, 0, load<U64>(scratch2, 840));
        value3 = load<U32>(scratch2, 0);
        store<U64>(value3, 8, load<U64>(scratch2, 832));
        store<U64>(value3, 16, load<U64>(scratch2, 824));
        store<U64>(value3, 24, load<U64>(scratch2, 816));
        goto done118;
    }
    store<U64>(value3, 0, load<U64>(scratch2, 816));
    store<U64>(value3, 8, load<U64>(scratch2, 824));
    store<U64>(value3, 24, load<U64>(scratch2, 840));
    store<U64>(value3, 16, load<U64>(scratch2, 832));
    value3 = load<U32>(scratch2, 0);
done118:;
    store<U32>(scratch2, 0, (value3 + 32u));
done87:;
    value3 = value6 + 1u;
    if (value6 == value22) goto done81;
    goto repeat83;
done86:;
    recordwriters1918();
    __builtin_trap();
done82:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 372507u);
    store<U32>(arg1, 4, 498u);
    goto done3;
done81:;
    value3 = U32(value15 == value19);
    ++value15;
    if (!value3) goto repeat79;
    goto done49;
done60:;
    abortapp();
    __builtin_trap();
done50:;
    value5 = load<U32>(scratch2, 512);
    word0 = value5;
    if (word0 == value13) goto done120;
    if (!value5) goto done120;
    freeblock(value5);
done120:;
    clientmem::popframe(scratch2, 944);
    goto done43;
done49:;
    value3 = load<U32>(scratch2, 4);
    store<U32>(scratch2, 8, value3);
    store<U32>(scratch2, 4, value20);
    store<U32>(scratch2, 0, value14);
    value15 = 1u;
    value7 = 0u;
    if (value3 == value20) goto repeat44;
    goto done46;
done48:;
    value21 = 0u;
    value3 = value25;
done47:;
    value40 = load<U64>(value3, 8);
    store<U32>(scratch2, 4, value20);
    store<U32>(scratch2, 0, value14);
    store<U64>(scratch2, 664, value40);
    store<U64>(scratch2, 656, value39);
    word3 = load<U8>(scratch2, 12);
    value19 = buffers1913((scratch2 + 656u), value11, (scratch2 + 736u), word3);
    if (S32(value19) > 0) {
        value3 = 0u;
        value39 = load<U64>(scratch2, 736);
        value6 = load<U32>(scratch2, 0);
        do {
            value22 = load<U32>(scratch2, 4);
            store<U32>(scratch2, 4, (value22 + 1u));
            ++value3;
            value40 = load<U64>(((scratch2 + 736u) + (value3 << 3)), 0u);
            store<U8>(value22, 0, 1u);
            if (S32(((value6 - value14) + 16u)) >= 440) goto done45;
            store<U64>(value6, 0, value39);
            value6 = load<U32>(scratch2, 0);
            store<U64>(value6, 8, value40);
            value6 = value6 + 16u;
            store<U32>(scratch2, 0, value6);
            value39 = value40;
        } while (value3 != value19);
    }
    value3 = load<U32>(scratch2, 4);
    store<U32>(scratch2, 8, value3);
    store<U32>(scratch2, 0, value14);
    store<U32>(scratch2, 4, value20);
    if (value3 == value20) goto repeat44;
done46:;
    recordwriters1914(scratch2, U32((value21 & 255u) != 0u), value17);
    goto repeat44;
done45:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 372585u);
    store<U32>(arg1, 4, 461u);
    goto done3;
done43:;
    store<U8>(frame, 484, U32(load<U8>(frame, 84)));
    owners471((frame + 88u), value17, (frame + 632u));
    store<U8>(value17, 404, 0u);
    store<U32>(value17, 400, 4294967295u);
    store<U16>(value17, 388, 0u);
    store<U32>(value17, 380, 0u);
    store<U32>(value17, 304, 0u);
    store<U32>(value17, 260, 0u);
    store<U64>(value17, 392, 4ull);
    value5 = load<U32>(frame, 88);
    if (load<U8>(6563216u, 0)) {
        value3 = load<U32>(6563212u, 0);
        goto done123;
    }
    store<U8>(frame, 688, 0u);
    store<U64>(frame, 40, load<U64>(frame, 680));
    store<U32>(frame, 48, load<U32>(frame, 688));
    store<U8>(frame, 672, 0u);
    store<U64>(frame, 32, load<U64>(frame, 672));
    owners541((frame + 696u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 32u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value3 = load<U32>(frame, 696);
    store<U32>(6563212u, 0, value3);
done123:;
    value3 = value3 == value5;
    word0 = value3;
    if (!word0) {
        value10 = U32(load<U16>(frame, 92));
        goto done125;
    }
    if (!value5) goto done127;
    value10 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value10 - 1u));
    if (value10 != 1u) goto done127;
    indirect371((value5 + 4u));
    freeblock(value5);
done127:;
    value5 = 0u;
done125:;
    owners708((frame + 96u));
    value6 = load<U32>(value16, 0);
    store<U32>(value16, 0, (value6 - 1u));
    if (value6 == 1u) {
        indirect371((value16 + 4u));
        freeblock(value16);
    }
    if (value3) goto done9;
    if (value5) {
        store<U32>(value5, 0, (load<U32>(value5, 0) + 1u));
    }
    if (!value9) goto done130;
    value3 = load<U32>(value9, 0);
    store<U32>(value9, 0, (value3 - 1u));
    if (value3 != 1u) goto done130;
    indirect371((value9 + 4u));
    freeblock(value9);
done130:;
    if (!value5) {
        value5 = 0u;
        goto done8;
    }
    value3 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value3 - 1u));
    if (value3 != 1u) goto done8;
    indirect371((value5 + 4u));
    freeblock(value5);
    goto done8;
done9:;
    value5 = stackptr + 4294967232u;
    stackptr = value5;
    if (load<U8>(6563224u, 0)) {
        value3 = load<U32>(6563220u, 0);
        goto done132;
    }
    store<U8>(value5, 48, 0u);
    store<U64>(value5, 16, load<U64>(value5, 40));
    store<U32>(value5, 24, load<U32>(value5, 48));
    store<U8>(value5, 32, 0u);
    store<U64>(value5, 8, load<U64>(value5, 32));
    owners541((value5 + 56u), 0u, 0u, 0u, 0u, 0u, 0u, (value5 + 8u), 0u, 0u);
    store<U8>(6563224u, 0, 1u);
    value3 = load<U32>(value5, 56);
    store<U32>(6563220u, 0, value3);
done132:;
    if (value3) {
        store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
    }
    store<U32>(frame, 96, value3);
    clientmem::popframe(value5, 64);
    store<U16>(frame, 100, 0u);
    value5 = load<U32>(frame, 96);
    store<U32>(frame, 96, 0u);
    if (!value9) {
        value10 = U32(load<U16>(frame, 100));
        goto done8;
    }
    value3 = load<U32>(value9, 0);
    store<U32>(value9, 0, (value3 - 1u));
    if (value3 == 1u) {
        indirect371((value9 + 4u));
        freeblock(value9);
    }
    value10 = U32(load<U16>(frame, 100));
    value3 = load<U32>(frame, 96);
    word0 = value3;
    if (!word0) goto done8;
    value6 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value6 - 1u));
    if (value6 != 1u) goto done8;
    indirect371((value3 + 4u));
    freeblock(value3);
done8:;
    value3 = load<U32>(frame, 80);
    store<U32>(frame, 80, value5);
    if (!value3) goto done137;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done137;
    indirect371((value3 + 4u));
    freeblock(value3);
done137:;
    store<U16>(frame, 84, value10);
    value9 = 0u;
done7:;
    value6 = load<U32>(frame, 80);
    value7 = load<U32>(value6, 56);
    value5 = load<U32>(value6, 52);
    value8 = load<U32>(value6, 44);
    value3 = load<U32>(value6, 36);
    if (load<U8>(6563216u, 0)) {
        value10 = load<U32>(6563212u, 0);
        goto done138;
    }
    store<U8>(frame, 112, 0u);
    store<U64>(frame, 16, load<U64>(frame, 104));
    store<U32>(frame, 24, load<U32>(frame, 112));
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 8, load<U64>(frame, 96));
    owners541((frame + 528u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value10 = load<U32>(frame, 528);
    store<U32>(6563212u, 0, value10);
done138:;
    if (value6 == value10) goto done140;
    if (!value7) goto done140;
    value21 = value5 + value7;
    value13 = arg1 + 256u;
    value7 = arg1 + 300u;
repeat141:;
    switch (U32(load<U8>(value5, 0))) {
        case 0: goto done154;
        case 1: goto done153;
        case 2: goto done152;
        case 3: goto done151;
        case 4: goto done150;
        case 5: goto done149;
        default: goto done147;
    }
done154:;
    value39 = load<U64>(value3, 0);
    store<U64>(frame, 96, value39);
    value6 = load<U32>(arg1, 304);
    word0 = value6;
    if (!word0) goto done155;
    word0 = (value6 + load<U32>(value7, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done155;
    value6 = load<U32>(arg1, 260);
    word0 = value6;
    if (!word0) goto done147;
    store<U64>(((load<U32>(value13, 0) + (value6 << 3)) - 8u), 0u, value39);
    goto done148;
done155:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value13, (frame + 96u));
    store<U8>(frame, 528, 0u);
    browserhooks380(value7, (frame + 528u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    goto done148;
done153:;
    store<U64>(frame, 96, load<U64>(value3, 0));
    recordwriters387(arg1);
    browserhooks395(value13, (frame + 96u));
    store<U8>(frame, 528, 1u);
    browserhooks380(value7, (frame + 528u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done148;
done152:;
    wide1 = load<U64>(value3, 0);
    wide2 = load<U64>(value3, 8);
    real3 = recordwriters1907((value3 - 8u), 1.0f, arg2);
    word0 = browserhooks642(arg1, wide1, wide2, real3);
    goto done148;
done151:;
    wide1 = load<U64>(value3, 0);
    wide2 = load<U64>(value3, 8);
    real4 = load<F32>(value8, 0);
    real3 = recordwriters1907((value3 - 8u), real4, arg2);
    word0 = browserhooks642(arg1, wide1, wide2, real3);
    goto done148;
done150:;
    recordwriters1394(arg1, (value3 - 8u), 2u);
    goto done148;
done149:;
    value6 = load<U32>(arg1, 304);
    word0 = value6;
    if (!word0) {
        ++value5;
        goto done144;
    }
    word0 = (value6 + load<U32>(value7, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done148;
    recordwriters387(arg1);
    store<U8>(frame, 96, 5u);
    browserhooks380(value7, (frame + 96u));
done148:;
    value12 = U32(load<U8>(value5, 0));
    value6 = 1u;
    ++value5;
    switch (value12) {
        case 0: goto done143;
        case 1: goto done143;
        case 2: goto done146;
        case 3: goto done145;
        case 4: goto done158;
        case 5: goto done144;
        default: goto done147;
    }
done158:;
    value6 = 3u;
    goto done143;
done147:;
    __builtin_trap();
done146:;
    value6 = 2u;
    goto done143;
done145:;
    value8 = value8 + 4u;
    word0 = value3 + 16u;
    goto done142;
done144:;
    value6 = 0u;
done143:;
    word0 = value3 + (value6 << 3);
done142:;
    value3 = word0;
    if (value5 != value21) goto repeat141;
done140:;
    if (!value9) goto done159;
    value5 = load<U32>(value9, 0);
    store<U32>(value9, 0, (value5 - 1u));
    if (value5 != 1u) goto done159;
    indirect371((value9 + 4u));
    freeblock(value9);
done159:;
    value5 = load<U32>(frame, 80);
    word0 = value5;
    if (!word0) goto done160;
    value3 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value3 - 1u));
    if (value3 != 1u) goto done160;
    indirect371((value5 + 4u));
    freeblock(value5);
done160:;
    value5 = load<U32>(arg2, 36);
done6:;
    value6 = load<U32>(arg1, 260);
    value3 = load<U32>(arg1, 256);
    if (value5 & 128u) {
        value5 = recordreaders552(arg2);
        store<U32>(arg2, 36, value5);
    }
    word0 = arg2;
    word1 = value3;
    word2 = value3;
    word3 = value6;
    word4 = load<U32>((((value5 & 15u) << 2) + 4559888u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
done4:;
    clientmem::popframe(frame, 704);
    return arg1;
done3:;
    store<U32>(arg1, 0, 380774u);
    recordwriters634(428047u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 641
void browserhooks641(U32 arg1, F64 arg2, U32 arg3, F32 arg4, F32 arg5, U32 arg6, U32 arg7) {
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, decimal1, decimal2;
    F64 decimal0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, real0, real1;
    U32 value21 = 0, frame = 0, value23 = 0, value24 = 0, word0, word2;
    U32 word4, word3;
    U64 value25 = 0, value26 = 0;
    frame = clientmem::pushframe(48);
    owners426(arg1, arg3);
    if (load<U8>(arg3, 420)) {
        value21 = load<U32>(arg3, 412);
        goto done2;
    }
    owners471((frame + 40u), (arg3 + 4u), 0u);
    if (!load<U8>(arg3, 420)) goto done4;
    value21 = load<U32>(arg3, 412);
    if (!value21) goto done4;
    value23 = load<U32>(value21, 0);
    store<U32>(value21, 0, (value23 - 1u));
    if (value23 != 1u) goto done4;
    indirect371((value21 + 4u));
    freeblock(value21);
done4:;
    value21 = load<U32>(frame, 40);
    store<U32>(frame, 40, 0u);
    store<U32>(arg3, 412, value21);
    value23 = U32(load<U16>(frame, 44));
    store<U8>(arg3, 420, 1u);
    store<U16>(arg3, 416, value23);
done2:;
    value11 = load<F32>(value21, 68);
    value12 = load<F32>(value21, 72);
    value18 = load<F32>(value21, 60);
    value19 = load<F32>((value21 + 64u), 0u);
    store<F32>(arg1, 684, value19);
    store<F32>(arg1, 680, value18);
    value13 = value12 - value19;
    store<F32>(arg1, 692, value13);
    value14 = value11 - value18;
    store<F32>(arg1, 688, value14);
    store<U64>(arg1, 628, load<U64>(arg7, 0));
    store<U64>(arg1, 636, load<U64>(arg7, 8));
    store<U64>(arg1, 644, load<U64>(arg7, 16));
    store<U32>(arg1, 652, load<U32>(arg7, 24));
    store<F32>(arg1, 700, arg5);
    store<F32>(arg1, 696, arg4);
    value16 = value14;
    value17 = value13;
    if (arg6) {
        if (load<U8>(arg6, 420)) {
            arg3 = load<U32>(arg6, 412);
            goto done6;
        }
        owners471((frame + 40u), (arg6 + 4u), 0u);
        if (!load<U8>(arg6, 420)) goto done8;
        arg3 = load<U32>(arg6, 412);
        if (!arg3) goto done8;
        value21 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value21 - 1u));
        if (value21 != 1u) goto done8;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done8:;
        arg3 = load<U32>(frame, 40);
        store<U32>(frame, 40, 0u);
        store<U32>(arg6, 412, arg3);
        value21 = U32(load<U16>(frame, 44));
        store<U8>(arg6, 420, 1u);
        store<U16>(arg6, 416, value21);
    done6:;
        real0 = load<F32>(arg3, 72);
        value17 = real0 - (load<F32>((arg3 + 64u), 0u));
        real0 = load<F32>(arg3, 68);
        value16 = real0 - load<F32>(arg3, 60);
    }
    word0 = load<U32>(arg1, 448);
    if (word0 != load<U32>(5438104u, 0)) {
        if (load<U8>(arg1, 776)) {
            store<U8>(arg1, 776, 0u);
        }
        store<U64>(arg1, 760, 0ull);
        value23 = arg1 + 568u;
        goto done9;
    }
    value23 = arg1 + 568u;
    if (load<U32>(arg1, 568) < 2u) goto done9;
    value11 = load<F32>(arg1, 756);
    word4 = load<F32>(arg1, 624) != 0.0f;
    store<F32>(arg1, 756, (F32(((powerof(0.98, ((F64((word4 ? 1.0f : 0.0f))) / -20.0))) * F64(value11)))));
    arg3 = load<U32>(5438168u, 0);
    arg3 = arg3 ? arg3 : 5438176u;
    arg6 = arg3 + (load<U32>(5438160u, 0) * 48u);
    value21 = load<U32>(arg1, 576);
    value24 = value21 ? value21 : (arg1 + 584u);
    value25 = load<U64>(value24, 0);
    value21 = arg3;
    do {
        if (load<U64>(value21, 0) == value25) goto done12;
        value21 = value21 + 48u;
        word0 = value21;
    } while (word0 != arg6);
    value21 = 0u;
done12:;
    value25 = load<U64>(value24, 8);
    if (value25 == load<U64>(arg3, 0)) {
        arg6 = arg3;
        goto done14;
    }
    do {
        value26 = load<U64>(arg3, 48);
        arg6 = arg3 + 48u;
        arg3 = arg6;
        word0 = arg3;
    } while (value25 != value26);
done14:;
    value11 = load<F32>(arg6, 12);
    value12 = load<F32>(value21, 12);
    real1 = load<F32>(value21, 8);
    store<F32>(arg1, 740, ((real1 + load<F32>(arg6, 8)) * 0.5f));
    store<F32>(arg1, 744, ((value12 + value11) * 0.5f));
    store<F64>(arg1, 768, clockms());
    if (load<U8>(arg1, 776)) goto done9;
    store<U8>(arg1, 776, 1u);
done9:;
    if (load<U8>(5775561u, 0)) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done17;
    }
    store<U32>(frame, 32, 0u);
    arg3 = browserint(4626125u, 303300u, (frame + 32u));
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done17:;
    arg6 = 1u;
    if ((arg3 & 255u)) goto done19;
    arg6 = 0u;
    if (S32(load<U32>(6568132u, 0)) <= 0) {
        if (!load<U8>(5775536u, 0)) goto done19;
    }
    arg6 = U32(!load<U8>(5775537u, 0));
done19:;
    if (load<U32>(value23, 0) == 1u) {
        if (load<U8>(arg1, 664)) {
            value25 = load<U64>(arg1, 656);
            if (value25 == 18446744073709551615ull) {
                if (!load<U8>(5774001u, 0)) goto done28;
                goto done25;
            }
            value21 = load<U32>(5438160u, 0);
            if (!value21) goto done28;
            arg3 = load<U32>(5438168u, 0);
            arg3 = arg3 ? arg3 : 5438176u;
            value21 = arg3 + (value21 * 48u);
            do {
                if (load<U64>(arg3, 0) == value25) goto done26;
                arg3 = arg3 + 48u;
                word0 = arg3;
            } while (word0 != value21);
        done28:;
            store<U8>(arg1, 664, 0u);
        }
        arg3 = load<U32>(arg1, 576);
        value25 = load<U64>((arg3 ? arg3 : (arg1 + 584u)), 0u);
        store<U8>(arg1, 664, 1u);
        store<U64>(arg1, 656, value25);
        if (value25 == 18446744073709551615ull) {
            if (!load<U8>(5774001u, 0)) {
                value11 = 0.0f;
                goto done31;
            }
            value12 = F32(S32(load<U32>(5773980u, 0)));
            value11 = F32(S32(load<U32>(5773976u, 0)));
            goto done31;
        }
        value11 = 0.0f;
        value21 = load<U32>(5438160u, 0);
        if (!value21) goto done31;
        arg3 = load<U32>(5438168u, 0);
        arg3 = arg3 ? arg3 : 5438176u;
        value21 = arg3 + (value21 * 48u);
        do {
            if (load<U64>(arg3, 0) == value25) goto done34;
            arg3 = arg3 + 48u;
            word0 = arg3;
        } while (word0 != value21);
        goto done31;
    done34:;
        value12 = load<F32>(arg3, 12);
        value11 = load<F32>(arg3, 8);
    done31:;
        store<U64>(arg1, 728, 0ull);
        store<F32>(arg1, 672, value11);
        store<F32>(arg1, 676, value12);
    done26:;
        if (!(value25 != 18446744073709551615ull)) {
            if (!load<U8>(5774001u, 0)) goto done21;
        done25:;
            value12 = F32(S32(load<U32>(5773976u, 0)));
            real0 = F32(S32(load<U32>(5773980u, 0)));
            goto done23;
        }
        value21 = load<U32>(5438160u, 0);
        if (!value21) goto done21;
        arg3 = load<U32>(5438168u, 0);
        arg3 = arg3 ? arg3 : 5438176u;
        value21 = arg3 + (value21 * 48u);
        do {
            if (!(value25 != load<U64>(arg3, 0))) goto branch37;
            arg3 = arg3 + 48u;
            word0 = arg3;
        } while (word0 != value21);
        goto done21;
    branch37:;
        value12 = load<F32>(arg3, 8);
        real0 = load<F32>(arg3, 12);
    done23:;
        value11 = real0;
        real1 = load<F32>(arg1, 748);
        value15 = load<F32>(arg1, 672) - value12;
        store<F32>(arg1, 748, (real1 + value15));
        real1 = load<F32>(arg1, 752);
        value20 = load<F32>(arg1, 676) - value11;
        store<F32>(arg1, 752, (real1 + value20));
        if (arg6) {
            value10 = F64(value15) / arg2;
            value8 = F64(load<F32>(arg1, 728));
            value7 = expmone((arg2 * -0.013388613078852581));
            decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
            value9 = U32(value7 > 0.0) ? 0.0 : decimal2;
            value7 = ((value10 - value8) * value9) + value8;
            arg3 = value9 > 0.0;
            if (!arg3) goto done39;
            if (value7 != value8) goto done39;
            value7 = nextfloat(value8, value10);
        done39:;
            store<F32>(arg1, 728, F32(value7));
            value10 = F64(value20) / arg2;
            value8 = F64(load<F32>(arg1, 732));
            value7 = ((value10 - value8) * value9) + value8;
            if (!arg3) goto done40;
            if (value7 != value8) goto done40;
            value7 = nextfloat(value8, value10);
        done40:;
            store<F32>(arg1, 732, F32(value7));
        }
        store<F32>(arg1, 676, value11);
        store<F32>(arg1, 672, value12);
        store<F64>(arg1, 768, clockms());
        if (load<U8>(arg1, 776)) goto done21;
        store<U8>(arg1, 776, 1u);
        goto done21;
    }
    if (load<U8>(arg1, 664)) {
        store<U8>(arg1, 664, 0u);
    }
    if (!arg6) goto done21;
    value7 = F64(load<F32>(arg1, 728));
    store<F32>(arg1, 748, (F32(((value7 * arg2) + F64(load<F32>(arg1, 748))))));
    value10 = F64(load<F32>(arg1, 732));
    store<F32>(arg1, 752, (F32(((value10 * arg2) + F64(load<F32>(arg1, 752))))));
    value8 = expmone((arg2 * -0.006321630939469577));
    decimal2 = __builtin_wasm_min_f64((-value8), 1.0);
    value8 = U32(value8 > 0.0) ? 0.0 : decimal2;
    value9 = ((0.0 - value7) * value8) + value7;
    arg3 = value8 > 0.0;
    if (!arg3) goto done42;
    if (value7 != value9) goto done42;
    value9 = nextfloat(value7, 0.0);
done42:;
    store<F32>(arg1, 728, F32(value9));
    value8 = ((0.0 - value10) * value8) + value10;
    if (!arg3) goto done43;
    if (value8 != value10) goto done43;
    value8 = nextfloat(value10, 0.0);
done43:;
    store<F32>(arg1, 732, F32(value8));
done21:;
    value11 = load<F32>(arg1, 648);
    real0 = value11;
    switch ((load<U32>(arg7, 0) - 1u)) {
        case 0: goto done46;
        case 1: goto done45;
        default: goto done47;
    }
done47:;
    value12 = value17 / arg5;
    value15 = value16 / arg4;
    real1 = U32(value12 > value15) ? value12 : value15;
    goto done44;
done46:;
    real1 = value16 / arg4;
    goto done44;
done45:;
    real1 = value17 / arg5;
done44:;
    value12 = real1;
    value15 = U32(value11 > value12) ? real0 : real1;
    arg3 = U32(value11 >= 0.0f);
    if (load<U8>(5775561u, 0)) {
        value21 = U32(load<U8>(5775560u, 0));
        goto done48;
    }
    store<U32>(frame, 16, 0u);
    arg6 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    value21 = arg6 != 0u;
    store<U8>(5775560u, 0, value21);
done48:;
    value11 = arg3 ? value15 : value12;
    if (!(value21 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done51;
        if (load<U8>(5775537u, 0)) goto done51;
    }
    if (load<U8>(arg7, 4)) {
        value12 = load<F32>(arg1, 652);
        value15 = U32(value12 >= 0.0f) ? (U32(value11 > value12) ? value12 : value11) : (value11 * 1.5f);
        store<F32>(arg1, 724, value15);
        value12 = load<F32>(arg1, 756);
        if (load<U32>(arg1, 568) > 1u) goto done54;
        if (value12 > value15) {
            value7 = 1.0;
            word2 = load<U8>(arg1, 736);
            value8 = word2 ? 1.0 : 0.2;
            if (!U32(value8 > 0.99999)) {
                decimal0 = ((recordwriters543((1.0 - value8))) * 0.06) * arg2;
                value7 = -expmone(decimal0);
            }
            value9 = F64(value15);
            value8 = F64(value12);
            decimal2 = __builtin_wasm_min_f64(value7, 1.0);
            value10 = U32(value7 < 0.0) ? 0.0 : decimal2;
            value7 = ((value9 - value8) * value10) + value8;
            if (!U32(value10 > 0.0)) goto done57;
            if (value7 != value8) goto done57;
            value7 = nextfloat(value8, value9);
        done57:;
            value12 = F32(value7);
            store<F32>(arg1, 756, value12);
        }
        if (!U32(value11 > value12)) goto done54;
        value7 = 1.0;
        word2 = load<U8>(arg1, 736);
        value8 = word2 ? 1.0 : 0.2;
        if (!U32(value8 > 0.99999)) {
            decimal0 = ((recordwriters543((1.0 - value8))) * 0.06) * arg2;
            value7 = -expmone(decimal0);
        }
        value9 = F64(value11);
        value8 = F64(value12);
        decimal2 = __builtin_wasm_min_f64(value7, 1.0);
        value10 = U32(value7 < 0.0) ? 0.0 : decimal2;
        value7 = ((value9 - value8) * value10) + value8;
        if (!U32(value10 > 0.0)) goto done59;
        if (value7 != value8) goto done59;
        value7 = nextfloat(value8, value9);
    done59:;
        value12 = F32(value7);
        store<F32>(arg1, 756, value12);
    done54:;
        if (value12 > value15) {
            value7 = F64(value15);
            decimal0 = value7;
            decimal1 = __builtin_inf();
            value7 = (F64(value12) + 1.0) - value7;
            decimal2 = __builtin_sqrt(value7);
            decimal2 = __builtin_fabs(decimal2);
            word3 = value7 == (-__builtin_inf());
            value12 = F32(((decimal0 + -1.0) + (word3 ? decimal1 : decimal2)));
        }
        if (value11 > value12) {
            value7 = F64(value11) + 1.0;
            value12 = F32((value7 - (powerof((value7 - F64(value12)), 0.8))));
        }
        value15 = load<F32>(arg1, 720);
        value8 = F64(value15);
        value7 = 1.0;
        word2 = load<U8>(arg1, 736);
        value9 = word2 ? 1.0 : 0.5;
        if (!U32(value9 > 0.99999)) {
            decimal0 = ((recordwriters543((1.0 - value9))) * 0.06) * arg2;
            value7 = -expmone(decimal0);
        }
        value9 = F64(value12);
        decimal2 = __builtin_wasm_min_f64(value7, 1.0);
        value10 = U32(value7 < 0.0) ? 0.0 : decimal2;
        value7 = ((value9 - value8) * value10) + value8;
        if (!U32(value10 > 0.0)) goto done63;
        if (value7 != value8) goto done63;
        value7 = nextfloat(value8, value9);
    done63:;
        value11 = F32(value7);
        store<F32>(arg1, 720, value11);
        real1 = load<F32>(arg1, 704);
        value12 = ((value14 * value11) - (value15 * value14)) * ((load<F32>(arg1, 740) - value18) / value14);
        store<F32>(arg1, 704, (real1 + value12));
        store<F32>(arg1, 748, (value12 + load<F32>(arg1, 748)));
        value12 = ((value13 * value11) - (value15 * value13)) * ((load<F32>(arg1, 744) - value19) / value13);
        store<F32>(arg1, 708, (value12 + load<F32>(arg1, 708)));
        store<F32>(arg1, 752, (value12 + load<F32>(arg1, 752)));
        word0 = 1u;
        goto done50;
    }
    store<F32>(arg1, 720, value11);
    word0 = 1u;
    goto done50;
done51:;
    if (load<U32>(5438092u, 0) != arg1) goto done64;
    word0 = load<U32>(arg1, 448);
    if (word0 == load<U32>(5438104u, 0)) {
        if (load<U8>(arg1, 436)) goto done64;
        if (load<U32>(arg1, 456)) goto done64;
        if (load<U8>(arg1, 438)) goto done64;
    }
    value7 = load<F64>(5773992u, 0);
    value8 = (value7 * 75.0) * F64(load<F32>(arg1, 720));
    if (value7 == 0.0) goto done66;
    store<F64>(arg1, 768, clockms());
    if (load<U8>(arg1, 776)) goto done66;
    store<U8>(arg1, 776, 1u);
done66:;
    value12 = F32(value8);
    if ((value14 / arg4) < (value13 / arg5)) {
        store<F32>(arg1, 748, (load<F32>(arg1, 748) + value12));
        goto done64;
    }
    store<F32>(arg1, 752, (load<F32>(arg1, 752) + value12));
done64:;
    store<F32>(arg1, 724, value11);
    store<F32>(arg1, 720, value11);
    store<F32>(arg1, 756, value11);
    word0 = load<U8>(5775561u, 0);
done50:;
    arg3 = word0;
    store<F32>(arg1, 716, (__builtin_wasm_max_f32(((arg5 * value11) - value17), 0.0f)));
    store<F32>(arg1, 712, (__builtin_wasm_max_f32(((arg4 * value11) - value16), 0.0f)));
    if (arg3 & 1u) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done68;
    }
    store<U32>(frame, 0, 0u);
    arg3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done68:;
    if (!(arg3 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done71;
        if (load<U8>(5775537u, 0)) goto done71;
    }
    value11 = load<F32>(arg1, 748);
    if (load<U8>(arg1, 664)) {
        value12 = load<F32>(arg1, 712);
        arg4 = load<F32>(arg1, 752);
        goto done73;
    }
    value12 = load<F32>(arg1, 712);
    real0 = value12;
    if (real0 < value11) {
        value9 = F64(value12);
        value8 = F64(value11);
        value7 = expmone((arg2 * -0.013388613078852581));
        decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
        value10 = U32(value7 > 0.0) ? 0.0 : decimal2;
        value7 = ((value9 - value8) * value10) + value8;
        if (!U32(value10 > 0.0)) goto done76;
        if (value7 != value8) goto done76;
        value7 = nextfloat(value8, value9);
    done76:;
        value11 = F32(value7);
        store<F32>(arg1, 748, value11);
    }
    arg4 = load<F32>(arg1, 752);
    real0 = arg4;
    arg5 = load<F32>(arg1, 716);
    real1 = arg5;
    if (real0 > real1) {
        value9 = F64(arg5);
        value8 = F64(arg4);
        value7 = expmone((arg2 * -0.013388613078852581));
        decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
        value10 = U32(value7 > 0.0) ? 0.0 : decimal2;
        value7 = ((value9 - value8) * value10) + value8;
        if (!U32(value10 > 0.0)) goto done78;
        if (value7 != value8) goto done78;
        value7 = nextfloat(value8, value9);
    done78:;
        arg4 = F32(value7);
        store<F32>(arg1, 752, arg4);
    }
    if (value11 < 0.0f) {
        value8 = F64(value11);
        value7 = expmone((arg2 * -0.013388613078852581));
        decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
        value9 = U32(value7 > 0.0) ? 0.0 : decimal2;
        value7 = ((0.0 - value8) * value9) + value8;
        if (!U32(value9 > 0.0)) goto done80;
        if (value7 != value8) goto done80;
        value7 = nextfloat(value8, 0.0);
    done80:;
        value11 = F32(value7);
        store<F32>(arg1, 748, value11);
    }
    if (!U32(arg4 < 0.0f)) goto done73;
    value8 = F64(arg4);
    value7 = expmone((arg2 * -0.013388613078852581));
    decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
    value9 = U32(value7 > 0.0) ? 0.0 : decimal2;
    value7 = ((0.0 - value8) * value9) + value8;
    if (!U32(value9 > 0.0)) goto done81;
    if (value7 != value8) goto done81;
    value7 = nextfloat(value8, 0.0);
done81:;
    arg4 = F32(value7);
    store<F32>(arg1, 752, arg4);
done73:;
    if (value11 > value12) {
        value11 = value12 + (recordwriters1059((value11 - value12), 0.800000011920929f));
    }
    arg5 = load<F32>(arg1, 716);
    real0 = arg5;
    if (real0 < arg4) {
        arg4 = arg5 + (recordwriters1059((arg4 - arg5), 0.800000011920929f));
    }
    if (value11 < 0.0f) {
        value11 = -recordwriters1059((-value11), 0.800000011920929f);
    }
    if (!U32(arg4 < 0.0f)) goto done70;
    arg4 = -recordwriters1059((-arg4), 0.800000011920929f);
    goto done70;
done71:;
    value11 = load<F32>(arg1, 748);
    real0 = value11;
    value12 = load<F32>(arg1, 712);
    real1 = value12;
    if (real0 > real1) {
        store<F32>(arg1, 748, value12);
        value11 = value12;
    }
    value13 = load<F32>(arg1, 704);
    real1 = value13;
    if (value12 < real1) {
        store<F32>(arg1, 704, value12);
        value13 = value12;
    }
    arg4 = load<F32>(arg1, 752);
    real0 = arg4;
    arg5 = load<F32>(arg1, 716);
    real1 = arg5;
    if (real0 > real1) {
        store<F32>(arg1, 752, arg5);
        arg4 = arg5;
    }
    value14 = load<F32>(arg1, 708);
    real1 = value14;
    if (arg5 < real1) {
        store<F32>(arg1, 708, arg5);
        value14 = arg5;
    }
    if (value11 < 0.0f) {
        store<U32>(arg1, 748, 0u);
        value11 = 0.0f;
    }
    if (value13 < 0.0f) {
        store<U32>(arg1, 704, 0u);
    }
    if (arg4 < 0.0f) {
        store<U32>(arg1, 752, 0u);
        arg4 = 0.0f;
    }
    if (!U32(value14 < 0.0f)) goto done70;
    store<U32>(arg1, 708, 0u);
done70:;
    word0 = load<U32>(arg1, 448);
    if (word0 != load<U32>(5438104u, 0)) {
        value21 = arg1 + 704u;
        value9 = F64(value11);
        value8 = F64(load<F32>(arg1, 704));
        goto done93;
    }
    if (!load<U8>(arg1, 436)) {
        if (!load<U32>(arg1, 456)) goto done96;
    }
    value21 = arg1 + 704u;
    value9 = F64(value11);
    value8 = F64(load<F32>(arg1, 704));
    goto done95;
done96:;
    value21 = arg1 + 704u;
    value9 = F64(value11);
    value8 = F64(load<F32>(arg1, 704));
    if (!load<U8>(arg1, 438)) goto done93;
done95:;
    value7 = 0.5;
    word0 = 1u;
    goto done92;
done93:;
    word2 = load<U8>((arg1 + 1424u), 0u);
    value7 = word2 ? 0.5 : 0.2;
    word0 = 0u;
done92:;
    arg3 = word0;
    decimal2 = ((recordwriters543((1.0 - value7))) * 0.06) * arg2;
    value7 = expmone(decimal2);
    decimal2 = __builtin_wasm_min_f64((-value7), 1.0);
    value10 = U32(value7 > 0.0) ? 0.0 : decimal2;
    value7 = ((value9 - value8) * value10) + value8;
    if (!U32(value10 > 0.0)) goto done98;
    if (value7 != value8) goto done98;
    value7 = nextfloat(value8, value9);
done98:;
    value13 = F32(value7);
    store<F32>(arg1, 704, value13);
    word3 = load<U8>((arg1 + 2080u), 0u);
    value8 = recordwriters543((arg3 ? 0.5 : (word3 ? 0.5 : 0.8)));
    value9 = F64(arg4);
    value7 = F64(load<F32>(arg1, 708));
    arg2 = expmone(((value8 * 0.06) * arg2));
    decimal2 = __builtin_wasm_min_f64((-arg2), 1.0);
    value8 = U32(arg2 > 0.0) ? 0.0 : decimal2;
    arg2 = ((value9 - value7) * value8) + value7;
    if (!U32(value8 > 0.0)) goto done99;
    if (arg2 != value7) goto done99;
    arg2 = nextfloat(value7, value9);
done99:;
    value14 = F32(arg2);
    store<F32>(arg1, 708, value14);
    value11 = 0.0f;
    switch ((load<U32>(arg7, 0) - 1u)) {
        case 0: goto done102;
        case 1: goto done101;
        default: goto done100;
    }
done102:;
    do {
        arg4 = value12;
        value12 = value11;
        real0 = value12;
        value11 = arg4;
        real1 = value11;
    } while (real0 > real1);
    store<F32>(value21, 0, (U32(value12 > value13) ? value12 : (U32(value11 < value13) ? value11 : value13)));
    goto done100;
done101:;
    do {
        arg4 = arg5;
        arg5 = value11;
        real0 = arg5;
        value11 = arg4;
        real1 = value11;
    } while (real0 > real1);
    store<F32>(arg1, 708, (U32(arg5 > value14) ? arg5 : (U32(value11 < value14) ? value11 : value14)));
done100:;
    store<U8>(arg1, 736, 0u);
    clientmem::popframe(frame, 48);
}

// 原函式 642
U32 browserhooks642(U32 arg1, U64 arg2, U64 arg3, F32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, word0, word1;
    U32 allocatedblock;
    F32 value8 = 0;
    F64 value9 = 0;
    F64 magnitude;
    U64 wide0;
    frame = clientmem::pushframe(32);
    recordwriters387(arg1);
    if (arg4 <= 0.0f) {
        store<U64>(frame, 16, arg3);
        recordwriters387(arg1);
        browserhooks395((arg1 + 256u), (frame + 16u));
        store<U8>(frame, 31, 1u);
        browserhooks380((arg1 + 300u), (frame + 31u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        goto done5;
    }
    value4 = browserhooks421((arg1 + 256u), 2u);
    store<U64>(value4, 8, arg3);
    store<U64>(value4, 0, arg2);
    if (arg4 == 1.0f) {
        store<U8>(frame, 15, 2u);
        browserhooks380((arg1 + 300u), (frame + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
        goto done5;
    }
    value4 = arg1 + 300u;
    value8 = arg4 - arg4;
    if (value8 == value8) {
        store<U8>(frame, 14, 3u);
        browserhooks380(value4, (frame + 14u));
        value4 = load<U32>(arg1, 380);
        if (S32(value4) < S32((load<U32>(arg1, 384) >> 1))) {
            store<F32>((load<U32>(arg1, 376) + (value4 << 2)), 0u, arg4);
            goto done9;
        }
        if (S32(value4) >= 1073741823) goto done4;
        value6 = value4 + 1u;
        if (S32(value4) >= 0) {
            value9 = F64(S32(value6)) * 1.5;
            magnitude = __builtin_fabs(value9);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value9);
                goto done12;
            }
            wide0 = 9223372036854775808ull;
        done12:;
            arg3 = wide0;
            word0 = U32(S64(arg3) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
            goto done11;
        }
        word0 = value6;
    done11:;
        value4 = word0 << 2;
        value6 = U32(value4 > 32768u) ? 4095u : 7u;
        word1 = value4 + value6;
        value6 = value6 ^ 4294967295u;
        value6 = U32(value4 > value6) ? value4 : (word1 & value6);
        allocatedblock = allocblock(value6);
        if ((allocatedblock ? 0u : value6)) goto done3;
        if (!allocatedblock) goto done2;
        value7 = load<U32>(arg1, 380) << 2;
        store<F32>((allocatedblock + value7), 0u, arg4);
        if (value7) {
            word1 = load<U32>(arg1, 376);
            word0 = copymemory(allocatedblock, word1, value7);
        }
        value6 = (value6 >> 1) | 1u;
        if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done15;
        value7 = load<U32>(arg1, 376);
        if (!value7) goto done15;
        freeblock(value7);
    done15:;
        store<U32>(arg1, 384, value6);
        store<U32>(arg1, 376, allocatedblock);
        value4 = load<U32>(arg1, 380);
    done9:;
        store<U32>(arg1, 380, (value4 + 1u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 4u));
        goto done5;
    }
    store<U8>(frame, 13, 1u);
    browserhooks380(value4, (frame + 13u));
    store<U8>(frame, 12, 1u);
    browserhooks380(value4, (frame + 12u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
done5:;
    clientmem::popframe(frame, 32);
    return arg1;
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

// 原函式 665
U32 browserhooks665() {
    U32 value0 = 0, value1 = 0, word0, word1, word2;
    U32 worldactive2;
    U32 worldbase2;
    F64 time_ms;
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    if (load<U8>(5650632u, 0)) goto done4;
    if (load<U8>(4655652u, 0)) goto done4;
    if (U32(load<U8>(5650720u, 0)) == 1u) goto done4;
    value0 = 4294967295u;
    if (!(U32(load<U8>(4655592u, 0)) & 1u)) goto done3;
done4:;
    value0 = 1u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    word0 = worldbase2;
    if (!load<U32>(word0, 584)) goto done3;
    word0 = load<U32>(worldbase2, 592);
    value1 = load<U32>(word0, 0);
    word0 = value1;
    if (!word0) goto done3;
    value0 = 2u;
    if (!load<U8>(5662554u, 0)) goto done3;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done3;
    word0 = load<U32>(5650764u, 0);
    value0 = load<U8>(5650771u, 0);
    word1 = value0;
    if (U32(S32(S8(value0)) < 0) ? word0 : word1) goto done7;
    if (load<U8>(5662361u, 0)) goto done8;
    if (load<U8>(5662362u, 0)) goto done8;
    if (load<U32>(5662388u, 0) < 11u) goto done7;
done8:;
    value0 = 3u;
    if (!load<U8>(6263088u, 0)) goto done3;
    time_ms = clockms();
    word2 = (time_ms - load<F64>(6263080u, 0)) < 2000.0;
    return (word2 ? 4u : 3u);
done7:;
    if (load<U8>(5402656u, 0)) {
        value0 = U32(load<U8>(5402655u, 0));
        goto done9;
    }
    value0 = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    value0 = value0 != 0u;
    store<U8>(5402655u, 0, value0);
done9:;
    if (!(value0 & 255u)) goto done11;
    if (load<U8>(4663825u, 0)) goto done11;
    if (!load<U8>(5662554u, 0)) goto done11;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done11;
    if (load<U32>(5662388u, 0) < 50u) goto done11;
    value0 = 6u;
    if (!load<U8>(5662363u, 0)) goto done3;
done11:;
    word2 = U32(load<U8>(value1, 164)) & 4u;
    value0 = word2 ? 0u : 5u;
done3:;
    return value0;
}

// 原函式 688
U32 browserhooks688(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0;
    U32 word1, word2, word3, word4;
    F64 value25 = 0, value26 = 0, value27 = 0, decimal0, decimal1, decimal3;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F32 real2, real3, real0, real1;
    U64 value34 = 0, wide1;
    frame = clientmem::pushframe(1152);
    store<U32>(frame, 1084, 65536u);
    store<U8>(frame, 52, 0u);
    store<U32>(frame, 48, 437u);
    store<U32>(frame, 1080, (frame + 1072u));
    value2 = (frame + 48u) | 5u;
    store<U32>(frame, 1076, value2);
    store<U32>(frame, 1072, value2);
    value8 = load<U32>(arg1, 84);
    store<U32>(arg1, 84, (value8 + 1u));
    value25 = 0.5;
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 4, arg1);
    if (value8 >= 2u) {
        value6 = U32(S32(value8) >> (1 & 31));
        value2 = value8;
        do {
            value5 = value4;
            value4 = value5 + 1u;
            value25 = value25 * 0.5;
            value7 = U32(value2 > 3u);
            value2 = U32(S32(value2) >> (1 & 31));
        } while (value7);
        value25 = ((value25 + value25) * (F64(S32(((value6 - 1u) & ((4294967294u << (value5 & 31)) ^ 4294967295u)))))) + value25;
    }
    decimal1 = load<F64>(arg1, 0) * (1.0 - value25);
    word3 = load<U32>(arg1, 64);
    value25 = decimal1 + (value25 * load<F64>(word3, 0));
    store<F64>(frame, 16, value25);
    value4 = frame + 1120u;
    word0 = value4;
    value2 = load<U32>(arg1, 32);
    word1 = load<U32>(value2, 164);
    real2 = load<F32>(value2, 184);
    decimal3 = value25;
    word4 = (load<U32>(value2, 196) << 2) + 4561040u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    store<U64>(frame, 32, (load<U64>((frame + 1128u), 0u)));
    store<U64>(frame, 24, load<U64>(frame, 1120));
    word0 = value4;
    word1 = load<U32>(value2, 164);
    real2 = load<F32>(value2, 184);
    decimal3 = load<F64>(frame, 16);
    word4 = (load<U32>(value2, 196) << 2) + 4561020u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    store<U64>(frame, 8, load<U64>(frame, 1120));
    store<U8>(frame, 40, 1u);
    value27 = load<F64>(frame, 24);
    decimal0 = value27;
    value25 = load<F64>(frame, 32);
    if (U32(decimal0 == 0.0) & U32(value25 == 0.0)) goto done8;
    magnitude = __builtin_fabs(value27);
    value9 = U32(U32(!U32(magnitude < __builtin_fabs(value25))) + (value8 & 1u));
    value2 = load<U32>(frame, 4);
    word0 = value2;
    if (!word0) goto done9;
    word0 = load<U32>(value2, 32);
    if (S32(load<U32>(word0, 196)) < 2) goto done9;
    if ((load<F64>(((frame + 24u) + (((value9 ^ 4294967295u) & 1u) << 3)), 0u)) == 0.0) goto done8;
done9:;
    value2 = frame + 8u;
    value12 = value9 & 1u;
    value11 = value12 << 2;
    value14 = value2 + value11;
    value15 = !value12;
    value13 = value15 << 2;
    value17 = value2 + value13;
    value2 = frame + 1104u;
    value18 = value2 + (value12 << 3);
    value20 = (frame + 1096u) | value11;
    value21 = (value15 << 3) + value2;
    value8 = frame;
repeat10:;
    if (!load<U32>(arg2, 244)) goto done11;
    value16 = value9 < 2u;
    word1 = value16;
    value28 = load<F32>(value14, 0);
    real2 = value28;
    value22 = value9 << 2;
    value29 = load<F32>((arg2 + value22), 224u);
    real3 = value29;
    word2 = (__builtin_fabs((F64(value28) - F64(value29)))) < 1.1920928955078125e-07;
    if (word2 ? 0u : U32(word1 != U32(!U32(real2 < real3)))) goto done11;
    value5 = arg2 + 8u;
repeat12:;
    value2 = value5 + 168u;
    value4 = value2 + value13;
    value28 = load<F32>(value4, 0);
    value27 = F64(value28);
    value29 = load<F32>(value4, 8);
    value26 = F64(value29);
    value30 = load<F32>(value17, 0);
    value25 = F64(value30);
    if (value28 <= value29) {
        if (!U32((value27 - value25) < 1.1920928955078125e-07)) goto done13;
        if ((value25 - value26) < 1.1920928955078125e-07) goto done14;
        goto done13;
    }
    if (!U32((value25 - value27) < 1.1920928955078125e-07)) goto done13;
    if (!U32((value26 - value25) < 1.1920928955078125e-07)) goto done13;
done14:;
    value33 = load<F32>(value14, 0);
    value27 = F64(value33);
    value28 = load<F32>((value2 + value22), 0u);
    real2 = value28;
    word2 = (__builtin_fabs((value27 - F64(value28)))) < 1.1920928955078125e-07;
    if (word2 ? 0u : U32(U32(!U32(value33 < real2)) != value16)) goto done13;
    value10 = 0u;
    word0 = load<U32>(value5, 164);
    real1 = load<F32>(value5, 184);
    word4 = ((load<U32>(value5, 196) << 3) | value11) + 4560980u;
    word4 = load<U32>(word4, 0);
    value23 = reinterpret_cast<U32(*)(U32, F32, F32, U32)>(word4)(word0, real1, value30, (frame + 1120u));
    if (S32(value23) <= 0) goto done13;
repeat16:;
    value25 = load<F64>(((frame + 1120u) + (value10 << 3)), 0u);
    word1 = load<U32>(frame, 4);
    if (value5 == load<U32>(word1, 32)) {
        decimal0 = load<F64>(frame, 16) - value25;
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done17;
    }
    if (__builtin_fabs(value25) < 1.1920928955078125e-07) {
        word0 = load<U32>(value5, 164);
        value34 = load<U64>(word0, 0);
        goto done20;
    }
    if ((__builtin_fabs((value25 + -1.0))) < 1.1920928955078125e-07) {
        word0 = load<U32>(value5, 164);
        value2 = load<U32>(value5, 196);
        value34 = load<U64>((word0 + ((value2 - ((value2 + 1u) >> 2)) << 3)), 0u);
        goto done20;
    }
    word0 = frame + 1088u;
    word1 = load<U32>(value5, 164);
    real2 = load<F32>(value5, 184);
    decimal3 = value25;
    word4 = (load<U32>(value5, 196) << 2) + 4561020u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value34 = load<U64>(frame, 1088);
    store<U64>(frame, 1096, value34);
    value2 = U32(value34);
    value29 = __builtin_bit_cast(F32, value2);
    real0 = value29;
    value4 = U32((value34 >> (32ull & 63)));
    value30 = __builtin_bit_cast(F32, value4);
    real1 = value30;
    real2 = load<F32>(frame, 8);
    real3 = load<F32>(frame, 12);
    if (!(!values554(real0, real1, real2, real3))) {
        word0 = 0u;
        word1 = load<U32>(frame, 4);
        if (load<U32>(word1, 32) != value5) goto done19;
        goto done17;
    }
    value28 = load<F32>(value20, 0);
    real2 = value28;
    word2 = (__builtin_fabs((value27 - F64(value28)))) < 1.1920928955078125e-07;
    if (word2 ? 0u : U32(U32(!U32(value33 < real2)) != value16)) goto done17;
    word0 = frame + 1104u;
    word1 = load<U32>(value5, 164);
    real2 = load<F32>(value5, 184);
    decimal3 = value25;
    word4 = (load<U32>(value5, 196) << 2) + 4561040u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    if (load<U32>(value5, 196) != 4u) goto done24;
    word0 = load<U32>(frame, 4);
    if (load<U32>(word0, 32) != value5) goto done24;
    decimal0 = load<F64>(frame, 16) - value25;
    if (!U32(__builtin_fabs(decimal0) < 7.62939453125e-06)) goto done24;
    word0 = __builtin_fabsf(value29) <= 6.103515625e-05f;
    value28 = load<F32>(frame, 8);
    real1 = value28;
    if (word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f)) goto done25;
    value6 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value6;
    value2 = __builtin_bit_cast(U32, value28);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word1 = value2;
    if (U32(S32(word0) < S32((word1 + 256u))) & U32(S32(value2) < S32((value6 + 256u)))) goto done25;
    word0 = __builtin_fabsf(value30) <= 6.103515625e-05f;
    value31 = load<F32>(frame, 12);
    real1 = value31;
    if (word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f)) goto done25;
    value4 = U32(S64(value34) < S64(0ull)) ? (0u - (value4 & 2147483647u)) : value4;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value31);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word1 = value2;
    if (S32(word0) >= S32((word1 + 256u))) goto done24;
    if (S32(value2) >= S32((value4 + 256u))) goto done24;
done25:;
    value26 = F64(value29) - F64(value28);
    decimal0 = value26 * value26;
    value31 = load<F32>(frame, 12);
    value26 = F64(value30) - F64(value31);
    value32 = U32(value28 < value29) ? value28 : value29;
    value32 = U32(value30 < value32) ? value30 : value32;
    value32 = -(U32(value31 < value32) ? value31 : value32);
    value28 = U32(value28 > value29) ? value28 : value29;
    value28 = U32(value28 < value30) ? value30 : value28;
    value28 = U32(value28 < value31) ? value31 : value28;
    value28 = U32(value28 < value32) ? value32 : value28;
    value29 = F32(((__builtin_sqrt((decimal0 + (value26 * value26)))) + F64(value28)));
    word0 = __builtin_fabsf(value28) <= 6.103515625e-05f;
    if (word0 & U32(__builtin_fabsf(value29) <= 6.103515625e-05f)) goto done17;
    value2 = __builtin_bit_cast(U32, value28);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = value4;
    value2 = __builtin_bit_cast(U32, value29);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word1 = value2;
    if (S32(word0) >= S32((word1 + 256u))) goto done24;
    if (S32(value2) < S32((value4 + 256u))) goto done17;
done24:;
    decimal0 = load<F64>(value21, 0) * 10000.0;
    magnitude2 = __builtin_fabs(decimal0);
    decimal1 = load<F64>(value18, 0);
    word0 = magnitude2 > __builtin_fabs(decimal1);
    goto done19;
done20:;
    store<U64>(frame, 1096, value34);
    word0 = 0u;
done19:;
    value6 = word0;
    value2 = value5;
    do {
        value4 = load<U32>(value2, 64);
        value26 = load<F64>(value4, 0);
        if ((__builtin_fabs((value25 - value26))) < 1.1920928955078125e-07) goto done27;
        if (!(!U32(value25 < value26))) goto branch29;
        value2 = value4;
    } while (value26 != 1.0);
    goto done27;
branch29:;
    if (load<U32>(value2, 76)) goto done26;
    if (!load<U32>(value2, 80)) goto done17;
    goto done26;
done27:;
    value2 = 0u;
    value6 = 0u;
done26:;
    value4 = load<U32>(frame, 1076);
    value7 = (0u - value4) & 7u;
    word0 = value7;
    if ((word0 | 48u) > (load<U32>(frame, 1080) - value4)) {
        value4 = load<U32>(frame, 1084);
        value7 = value4 & 63u;
        value19 = value7 << 2;
        value24 = load<U32>((value19 + 4559564u), 0u);
        if (value7 >= 46u) {
            value7 = value4 >> 6;
            goto done31;
        }
        word0 = load<U32>((value19 + 4559568u), 0u);
        value7 = value4 >> 6;
        word2 = value7;
        if (word0 >= udiv(4294967295u, word2)) goto done31;
        store<U32>(frame, 1084, (((value4 + 1u) & 63u) | (value4 & 4294967232u)));
    done31:;
        value4 = value7 * value24;
        value4 = U32(value4 > 69u) ? value4 : 69u;
        word0 = value4;
        value7 = U32(value4 > 32768u) ? 4095u : 15u;
        value19 = value7 ^ 4294967295u;
        word1 = value19;
        if (word0 > word1) goto done7;
        value7 = (value4 + value7) & value19;
        value4 = allocblock(value7);
        if ((value4 ? 0u : value7)) goto done7;
        store<U32>(frame, 1076, value4);
        store<U32>(frame, 1080, (value4 + value7));
        store<U32>(value4, 0, load<U32>(frame, 1072));
        value4 = load<U32>(frame, 1076);
        store<U32>(frame, 1076, (value4 + 4u));
        store<U32>(value4, 4, 551u);
        value4 = load<U32>(frame, 1076);
        store<U32>(frame, 1076, (value4 + 4u));
        store<U8>(value4, 4, 0u);
        value7 = load<U32>(frame, 1076);
        value4 = value7 + 1u;
        store<U32>(frame, 1072, value4);
        value7 = (value7 ^ 4294967295u) & 7u;
    }
    value4 = value4 + value7;
    store<U32>(frame, 1076, (value4 + 48u));
    store<U64>(value4, 8, value34);
    store<U32>(value4, 0, value8);
    store<U64>(value4, 24, load<U64>(frame, 1104));
    store<U64>(value4, 32, (load<U64>((frame + 1112u), 0u)));
    store<U8>(value4, 40, value6);
    store<F64>(value4, 16, value25);
    store<U32>(value4, 4, value2);
    value8 = value4;
done17:;
    ++value10;
    word0 = value10;
    if (word0 != value23) goto repeat16;
done13:;
    value5 = load<U32>(value5, 156);
    if (value5) goto repeat12;
done11:;
    arg2 = load<U32>(arg2, 220);
    if (arg2) goto repeat10;
    store<U64>(frame, 1132, 17179869184ull);
    store<U32>(frame, 1128, (frame + 1120u));
    value2 = 0u;
    if (!value8) goto done33;
    do {
        word0 = frame;
        if (S32(value2) < S32((load<U32>(frame, 1136) >> 1))) {
            store<U32>((load<U32>(frame, 1128) + (value2 << 2)), 0u, value8);
            word1 = value2;
            goto done35;
        }
        if (S32(value2) >= 1073741823) goto done6;
        value25 = (F64(S32((value2 + 1u)))) * 1.5;
        magnitude3 = __builtin_fabs(value25);
        if (magnitude3 < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value25);
            goto done37;
        }
        wide1 = 9223372036854775808ull;
    done37:;
        arg2 = U32(S64(wide1) < S64(1073741815ull)) ? (((U32(wide1) << 2) + 28u) & 4294967264u) : 4294967292u;
        value2 = U32(arg2 > 32768u) ? 4095u : 7u;
        word2 = arg2 + value2;
        value2 = value2 ^ 4294967295u;
        value2 = U32(arg2 > value2) ? arg2 : (word2 & value2);
        arg2 = allocblock(value2);
        if ((arg2 ? 0u : value2)) goto done7;
        if (!arg2) goto done5;
        value4 = load<U32>(frame, 1132) << 2;
        store<U32>((arg2 + value4), 0u, value8);
        if (value4) {
            word2 = load<U32>(frame, 1128);
            word1 = copymemory(arg2, word2, value4);
        }
        if (!(U32(load<U8>(frame, 1136)) & 1u)) goto done40;
        value4 = load<U32>(frame, 1128);
        word1 = value4;
        if (!word1) goto done40;
        freeblock(value4);
    done40:;
        store<U32>(frame, 1128, arg2);
        store<U32>(frame, 1136, ((value2 >> 1) | 1u));
        word1 = load<U32>(frame, 1132);
    done35:;
        value4 = word1;
        value2 = word1 + 1u;
        store<U32>(word0, 1132, value2);
        value8 = load<U32>(value8, 0);
    } while (value8);
    arg2 = 1u;
    if (S32(value4) > 0) {
        arg2 = value2 & 1073741823u;
        word0 = 64u - (U32(__builtin_clzg((arg2 - 2u), 32)) << 1);
        word1 = load<U32>(frame, 1128);
        word2 = arg2;
        arg2 = value9 < 2u;
        indirect1811(word0, word1, word2, (value12 ? (arg2 ? 552u : 553u) : (arg2 ? 554u : 555u)));
        arg2 = value2;
        goto done41;
    }
    value2 = 0u;
    if (S32(value4) < 0) goto done33;
done41:;
    value14 = arg2 - 1u;
    value16 = U32(((value9 + 1u) & 2u) != 0u);
    value15 = value15 << 3;
    value2 = 1u;
    value6 = 0u;
    value5 = 0u;
    value10 = 0u;
    value9 = 0u;
    do {
        value11 = load<U32>(frame, 1132);
        if (S32(value11) <= S32(value5)) goto done4;
        value13 = load<U32>(frame, 1128);
        value8 = load<U32>((value13 + (value5 << 2)), 0u);
        if (!load<U8>(value8, 40)) goto done33;
        value4 = load<U32>(value8, 4);
        word0 = value4;
        if (!word0) goto done33;
        value25 = load<F64>((value8 + value15), 24u);
        value12 = load<U32>(value4, 32);
        value7 = load<U32>(value4, 76);
        word0 = value7;
        if (!word0) {
            if (!load<U32>(value4, 80)) goto done44;
        }
        if (value6) {
            real0 = load<F32>(value6, 0);
            real1 = load<F32>(value6, 4);
            real2 = load<F32>(value8, 8);
            real3 = load<F32>(value8, 12);
            if (values554(real0, real1, real2, real3)) goto done33;
        }
        if (S32(value5) < S32(value14)) {
            value6 = value5 + 1u;
            word1 = value6;
            if (S32(value11) <= S32(word1)) goto done4;
            value6 = load<U32>((value13 + (value6 << 2)), 0u);
            real0 = load<F32>(value6, 8);
            real1 = load<F32>(value6, 12);
            real2 = load<F32>(value8, 8);
            real3 = load<F32>(value8, 12);
            if (values554(real0, real1, real2, real3)) goto done33;
        }
        value13 = load<U32>(value12, 152);
        value11 = load<U8>(value13, 253);
        value2 = value11 ? value9 : value10;
        value6 = value11 ? value10 : value9;
        value17 = !U32(U32(value25 > 0.0) ^ value16);
        if (value17) {
            value7 = 0u - value7;
            word0 = 0u - load<U32>(value4, 80);
            goto done48;
        }
        word0 = load<U32>(value4, 80);
    done48:;
        value10 = word0;
        value7 = value6 + value7;
        word1 = value6;
        word2 = S32(value6) < 0;
        value9 = S32(value6) >> (31 & 31);
        value6 = (value6 ^ value9) - value9;
        value9 = S32(value7) >> (31 & 31);
        value9 = (value7 ^ value9) - value9;
        value9 = U32(U32(U32(value6 == value9) ? word2 : U32(value6 < value9)) ? value7 : word1);
        value18 = load<U32>(value4, 68) != 2147483649u;
        if (!value18) {
            store<U32>(value4, 68, value9);
        }
        value6 = value2 + value10;
        word1 = value2;
        word2 = S32(value2) < 0;
        value10 = S32(value2) >> (31 & 31);
        value2 = (value2 ^ value10) - value10;
        value10 = S32(value6) >> (31 & 31);
        value10 = (value6 ^ value10) - value10;
        value2 = U32(U32(U32(value2 == value10) ? word2 : U32(value2 < value10)) ? value6 : word1);
        if (load<U32>(value4, 72) == 2147483649u) {
            store<U32>(value4, 72, value2);
        }
        if (value18) goto done52;
        word0 = load<U32>(arg1, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        if (U32(load<U8>(word0, 18)) == 3u) {
            store<U32>(value13, 240, value17);
            goto done52;
        }
        word2 = load<U32>(value4, 64);
        word0 = recordwriters1018(value12, value4, word2, value9, value2, 0u);
        word1 = load<U32>(value4, 64);
        word0 = recordwriters1018(value12, word1, value4, value9, value2, 0u);
    done52:;
        word0 = load<U32>(arg1, 32);
        word0 = load<U32>(word0, 152);
        value2 = load<U32>(word0, 0);
        store<U32>(value2, 12, (load<U32>(value2, 12) + 1u));
        value10 = value11 ? value7 : value6;
        value9 = value11 ? value6 : value7;
        value6 = value8 + 8u;
    done44:;
        ++value5;
        value2 = U32(S32(value5) < S32(arg2));
    } while (arg2 != value5);
done33:;
    if (!(U32(load<U8>(frame, 1136)) & 1u)) goto done54;
    arg1 = load<U32>(frame, 1128);
    if (!arg1) goto done54;
    freeblock(arg1);
done54:;
    value10 = value2 ^ 1u;
done8:;
    value2 = load<U32>(frame, 1072);
    if (value2) {
        do {
            arg1 = U32(load<U8>((value2 - 1u), 0u));
            word1 = load<U32>((value2 - 5u), 0u);
            arg2 = reinterpret_cast<U32(*)(U32)>(word1)(value2);
            value2 = arg2 - arg1;
        } while (arg2);
    }
    clientmem::popframe(frame, 1152);
    return (value10 & 1u);
done7:;
    abortapp();
    __builtin_trap();
done6:;
    recordwriters593();
    __builtin_trap();
done5:;
    recordwriters572();
    __builtin_trap();
done4:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 697
U32 browserhooks697(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1, word2;
    U64 value9 = 0, value10 = 0, value11 = 0, wide1, wide2;
    F32 value12 = 0;
    frame = clientmem::pushframe(80);
    if (arg3 == 1u) {
        word1 = load<U32>(arg2, 4);
        word2 = load<U32>(arg2, 12);
        browserhooks1029(arg1, word1, word2, load<U32>(arg2, 20));
        goto done6;
    }
    arg3 = load<U32>(arg1, 260);
    word0 = arg3;
    value9 = U64(load<S32>(arg2, 4)) + U64(S32(arg3));
    value9 = U32(S64(value9) < S64(2147483647ull)) ? value9 : 2147483647ull;
    value9 = U32(S64(value9) > S64(18446744071562067969ull)) ? value9 : 18446744071562067969ull;
    value3 = U32(value9);
    word1 = value3;
    if (S32(word0) >= S32(word1)) goto done8;
    if (S32((load<U32>(arg1, 264) >> 1)) >= S32(value3)) goto done8;
    if (S32(value3) >= 536870912) goto done2;
    if (S64(value9) >= S64(536870912ull)) goto done3;
    value3 = value3 << 3;
    word0 = value3;
    if (!word0) {
        value3 = 0u;
        goto done9;
    }
    arg3 = U32(value3 > 32768u) ? 4095u : 7u;
    word1 = arg3;
    arg3 = arg3 ^ 4294967295u;
    value5 = U32(arg3 < value3) ? value3 : ((word1 + value3) & arg3);
    value3 = allocblock(value5);
    if ((value3 ? 0u : value5)) goto done4;
    if (!value3) goto done5;
    arg3 = load<U32>(arg1, 260);
done9:;
    arg3 = arg3 << 3;
    if (arg3) {
        word1 = load<U32>(arg1, 256);
        word0 = copymemory(value3, word1, arg3);
    }
    if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done12;
    arg3 = load<U32>(arg1, 256);
    word0 = arg3;
    if (!word0) goto done12;
    freeblock(arg3);
done12:;
    store<U32>(arg1, 256, value3);
    store<U32>(arg1, 264, ((value5 >> 2) | 1u));
done8:;
    arg3 = load<U32>(arg1, 304);
    word0 = arg3;
    value9 = U64(load<S32>(arg2, 12)) + U64(S32(arg3));
    value9 = U32(S64(value9) < S64(2147483647ull)) ? value9 : 2147483647ull;
    value3 = U32(U64(U32(S64(value9) > S64(18446744071562067969ull)) ? value9 : 18446744071562067969ull));
    word1 = value3;
    if (S32(word0) >= S32(word1)) goto done13;
    if (S32((load<U32>(arg1, 308) >> 1)) >= S32(value3)) goto done13;
    if (!value3) {
        value5 = 0u;
        value3 = 0u;
        goto done14;
    }
    arg3 = U32(value3 > 32768u) ? 4095u : 7u;
    word1 = arg3;
    arg3 = arg3 ^ 4294967295u;
    value3 = U32(arg3 < value3) ? value3 : ((word1 + value3) & arg3);
    value5 = allocblock(value3);
    if ((value5 ? 0u : value3)) goto done4;
    if (!value5) goto done5;
    arg3 = load<U32>(arg1, 304);
done14:;
    if (arg3) {
        word1 = load<U32>(arg1, 300);
        word0 = copymemory(value5, word1, arg3);
    }
    if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done17;
    arg3 = load<U32>(arg1, 300);
    word0 = arg3;
    if (!word0) goto done17;
    freeblock(arg3);
done17:;
    store<U32>(arg1, 300, value5);
    store<U32>(arg1, 308, U32(U32(U32(U32(value3 < 2147483647u) ? value3 : 2147483647u) << 1) | 1u));
done13:;
    arg3 = load<U32>(arg1, 380);
    word0 = arg3;
    value9 = U64(load<S32>(arg2, 20)) + U64(S32(arg3));
    value9 = U32(S64(value9) < S64(2147483647ull)) ? value9 : 2147483647ull;
    value9 = U32(S64(value9) > S64(18446744071562067969ull)) ? value9 : 18446744071562067969ull;
    value3 = U32(value9);
    word1 = value3;
    if (S32(word0) >= S32(word1)) goto done6;
    if (S32((load<U32>(arg1, 384) >> 1)) >= S32(value3)) goto done6;
    if (S32(value3) >= 1073741824) goto done2;
    if (S64(value9) >= S64(1073741824ull)) goto done3;
    value3 = value3 << 2;
    word0 = value3;
    if (!word0) {
        value3 = 0u;
        value5 = 0u;
        goto done18;
    }
    arg3 = U32(value3 > 32768u) ? 4095u : 7u;
    word1 = arg3;
    arg3 = arg3 ^ 4294967295u;
    value5 = U32(arg3 < value3) ? value3 : ((word1 + value3) & arg3);
    value3 = allocblock(value5);
    if ((value3 ? 0u : value5)) goto done4;
    if (!value3) goto done5;
    arg3 = load<U32>(arg1, 380);
done18:;
    arg3 = arg3 << 2;
    if (arg3) {
        word1 = load<U32>(arg1, 376);
        word0 = copymemory(value3, word1, arg3);
    }
    if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done21;
    arg3 = load<U32>(arg1, 376);
    word0 = arg3;
    if (!word0) goto done21;
    freeblock(arg3);
done21:;
    store<U32>(arg1, 376, value3);
    store<U32>(arg1, 384, ((value5 >> 1) | 1u));
done6:;
    value9 = load<U64>(arg2, 8);
    value10 = load<U64>(arg2, 0);
    value11 = load<U64>(arg2, 16);
    store<U32>(frame, 40, (value11 >> (32ull & 63)));
    store<U32>(frame, 24, (value10 >> (32ull & 63)));
    arg3 = U32((value9 >> (32ull & 63)));
    store<U32>(frame, 32, arg3);
    store<U32>(frame, 36, value11);
    store<U32>(frame, 20, value10);
    store<U32>(frame, 16, 0u);
    store<U32>(frame, 8, 0u);
    value5 = U32(value9);
    store<U32>(frame, 28, value5);
    value3 = 0u;
    if (!arg3) goto done22;
    value3 = arg3;
    arg3 = value3 - 1u;
    word1 = arg3;
    if (load<U8>((value5 + word1), 0u)) goto done22;
    store<U32>(frame, 32, arg3);
    store<U32>(frame, 28, value5);
    value3 = arg3;
done22:;
    value7 = arg1 + 256u;
    value6 = arg1 + 300u;
    value5 = frame + 52u;
    arg3 = 0u;
repeat23:;
    if (!(arg3 < value3)) goto branch28;
    store<U32>(frame, 12, (arg3 + 1u));
    value3 = 0u;
    value12 = -1.0f;
    word0 = load<U32>(frame, 28) + arg3;
    value8 = load<U8>(word0, 0);
    switch (value8) {
        case 0: goto done35;
        case 1: goto done30;
        case 2: goto done34;
        case 3: goto done33;
        case 4: goto done32;
        case 5: goto done31;
        default: goto done29;
    }
done35:;
    arg3 = load<U32>(frame, 8);
    store<U32>(frame, 8, (arg3 + 1u));
    if (load<U32>(frame, 24) <= arg3) goto done24;
    word1 = load<U32>(frame, 20) + (arg3 << 3);
    store<U64>(frame, 52, load<U64>(word1, 0));
    arg3 = value5;
    goto done26;
done34:;
    value3 = 2u;
    goto done29;
done33:;
    arg3 = load<U32>(frame, 16);
    store<U32>(frame, 16, (arg3 + 1u));
    if (load<U32>(frame, 40) <= arg3) goto done24;
    value3 = 2u;
    word0 = load<U32>(frame, 36) + (arg3 << 2);
    value12 = load<F32>(word0, 0);
    goto done29;
done32:;
    value3 = 3u;
    goto done29;
done31:;
    arg3 = load<U32>(frame, 8) - 1u;
    word0 = arg3;
    if (word0 >= load<U32>(frame, 24)) goto done24;
    word1 = load<U32>(frame, 20) + (arg3 << 3);
    store<U64>(frame, 44, load<U64>(word1, 0));
    goto done27;
done30:;
    value3 = 1u;
done29:;
    arg3 = load<U32>(frame, 8);
    store<U32>(frame, 8, (arg3 + value3));
    --arg3;
    word0 = arg3;
    if (word0 >= load<U32>(frame, 24)) goto done24;
    ++value3;
    arg3 = load<U32>(frame, 20) + (arg3 << 3);
    switch (value8) {
        case 0: goto done26;
        case 1: goto done39;
        case 2: goto done38;
        case 3: goto done37;
        case 4: goto done36;
        case 5: goto done27;
        default: goto done25;
    }
done39:;
    if (value3 <= 1u) goto done24;
    store<U64>(frame, 64, load<U64>(arg3, 8));
    recordwriters387(arg1);
    browserhooks395(value7, (frame + 64u));
    store<U8>(frame, 79, 1u);
    browserhooks380(value6, (frame + 79u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done25;
done38:;
    if (value3 <= 1u) goto done24;
    if (value3 == 2u) goto done24;
    value9 = load<U64>(arg3, 8);
    value10 = load<U64>(arg3, 16);
    recordwriters387(arg1);
    arg3 = browserhooks421(value7, 2u);
    store<U64>(arg3, 8, value10);
    store<U64>(arg3, 0, value9);
    store<U8>(frame, 64, 2u);
    browserhooks380(value6, (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done25;
done37:;
    if (value3 <= 1u) goto done24;
    if (value3 == 2u) goto done24;
    wide1 = load<U64>(arg3, 8);
    wide2 = load<U64>(arg3, 16);
    word0 = browserhooks642(arg1, wide1, wide2, value12);
    goto done25;
done36:;
    if (value3 <= 1u) goto done24;
    if (value3 == 2u) goto done24;
    if (value3 <= 3u) goto done24;
    value9 = load<U64>(arg3, 8);
    value10 = load<U64>(arg3, 16);
    value11 = load<U64>(arg3, 24);
    recordwriters387(arg1);
    arg3 = browserhooks421(value7, 3u);
    store<U64>(arg3, 16, value11);
    store<U64>(arg3, 8, value10);
    store<U64>(arg3, 0, value9);
    store<U8>(frame, 64, 4u);
    browserhooks380(value6, (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
    goto done25;
branch28:;
    arg3 = load<U32>(arg2, 12);
    word0 = arg3;
    if (!word0) goto done40;
    word0 = (arg3 + load<U32>(arg2, 8)) - 1u;
    if (load<U8>(word0, 0)) goto done40;
    value3 = load<U32>(arg1, 300);
    arg3 = load<U32>(arg1, 304);
    if (arg3) {
        if (!U32(load<U8>(((arg3 + value3) - 1u), 0u))) goto done40;
    }
    value5 = load<U32>(arg2, 4);
    if (!value5) goto done24;
    word1 = (load<U32>(arg2, 0) + (value5 << 3)) - 8u;
    value9 = load<U64>(word1, 0);
    store<U64>(frame, 8, value9);
    if (!arg3) goto done42;
    if (load<U8>(((arg3 + value3) - 1u), 0u)) goto done42;
    arg2 = load<U32>(arg1, 260);
    if (!arg2) goto done24;
    store<U64>(((load<U32>(value7, 0) + (arg2 << 3)) - 8u), 0u, value9);
    goto done40;
done42:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value7, (frame + 8u));
    store<U8>(frame, 64, 0u);
    browserhooks380(value6, (frame + 64u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
done40:;
    clientmem::popframe(frame, 80);
    return arg1;
done27:;
    arg3 = load<U32>(arg1, 304);
    word0 = arg3;
    if (!word0) goto done25;
    word0 = (arg3 + load<U32>(value6, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done25;
    recordwriters387(arg1);
    store<U8>(frame, 64, 5u);
    browserhooks380(value6, (frame + 64u));
    goto done25;
done26:;
    value9 = load<U64>(arg3, 0);
    store<U64>(frame, 64, value9);
    arg3 = load<U32>(arg1, 304);
    if (arg3) {
        word0 = (arg3 + load<U32>(value6, 0)) - 1u;
        if (!load<U8>(word0, 0)) goto done44;
    }
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value7, (frame + 64u));
    store<U8>(frame, 79, 0u);
    browserhooks380(value6, (frame + 79u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    goto done25;
done44:;
    arg3 = load<U32>(arg1, 260);
    word0 = arg3;
    if (!word0) goto done24;
    store<U64>(((load<U32>(value7, 0) + (arg3 << 3)) - 8u), 0u, value9);
done25:;
    value3 = load<U32>(frame, 32);
    arg3 = load<U32>(frame, 12);
    goto repeat23;
done24:;
    __builtin_trap();
done5:;
    recordwriters572();
    __builtin_trap();
done4:;
    abortapp();
    __builtin_trap();
done3:;
    recordwriters1172();
    __builtin_trap();
done2:;
    recordwriters593();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 723
void browserhooks723(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1, real2;
    U32 frame = 0, value14 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    value14 = arg2 + 724u;
    if (load<U8>(arg2, 796)) goto done2;
    value11 = paths389((arg2 + 4u));
    value12 = load<F32>(arg2, 44);
    value7 = load<F32>(arg2, 48);
    value3 = load<F32>(arg3, 8);
    value4 = load<F32>(arg3, 0);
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
        value5 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    value5 = 50.0f;
done5:;
    store<F32>(arg2, 764, value3);
    store<F32>(arg2, 748, value4);
    value6 = value5 + 0.0f;
    store<F32>(arg2, 792, value6);
    store<F32>(arg2, 784, value6);
    value8 = value5 + 8.0f;
    store<F32>(arg2, 780, value8);
    store<F32>(arg2, 776, value6);
    value9 = (__builtin_wasm_max_f32((value3 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(arg2, 788, value9);
    value10 = (__builtin_wasm_max_f32((value4 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(arg2, 772, value10);
    value5 = F32((F64(value7) * 1.4));
    store<F32>(arg2, 768, value5);
    store<F32>(arg2, 760, value5);
    store<F32>(arg2, 752, value5);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(arg2, 740, (U32(value3 < value9) ? value9 : value3));
    value3 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(arg2, 724, (U32(value3 < value10) ? value10 : value3));
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value3 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg2, 744, value3);
    store<F32>(arg2, 736, value3);
    store<F32>(arg2, 728, value3);
    word0 = arg2;
    real1 = value11;
    value3 = value7 * value12;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value3 = real1 + (F32(S32((word2 << 1))));
    value4 = U32(value3 > value4) ? value3 : value4;
    store<F32>(word0, 756, value4);
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(arg2, 732, (U32(value4 < value8) ? value8 : value4));
    if (load<U8>(arg2, 796)) goto done2;
    store<U8>(arg2, 796, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value14, 0));
    store<U64>(arg1, 16, load<U64>(value14, 16));
    store<U64>(arg1, 8, load<U64>(value14, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 732
void browserhooks732(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0, word1, word2;
    U64 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(32);
    if (!load<U8>(6377656u, 0)) {
        store<U32>(6377636u, 0, 4521632u);
        store<U32>(6377640u, 0, 0u);
        store<U32>(6377644u, 0, 0u);
        store<U32>(6377648u, 0, 0u);
        store<U32>(6377652u, 0, 0u);
        store<U8>(6377656u, 0, 1u);
    }
    strings1577((frame + 24u), input);
    value4 = load<U32>(frame, 24);
    word0 = value4;
    word1 = load<U32>(6377636u, 0);
    if (word0 != (word1 + load<U32>(6377648u, 0))) {
        value1 = load<U32>(frame, 28);
        textview{value1, 12}.release();
        textview{value1}.release();
        store<U32>(6377644u, 0, (load<U32>(6377644u, 0) - 1u));
        value1 = 254u;
        value3 = load<U32>(6377636u, 0);
        value5 = load<U32>(6377648u, 0);
        value6 = value4 - value3;
        value7 = value5 & (value6 - 8u);
        value9 = load<U64>((value3 + value7), 0u);
        value9 = (value9 & ((value9 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value9) goto done6;
        value10 = load<U64>(value4, 0);
        value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value10) goto done6;
        word2 = U32(U64(__builtin_clzg(value9, 64))) >> 3;
        value8 = (word2 + (U32(U64(__builtin_ctzg(value10, 64))) >> 3)) < 8u;
        value1 = value8 ? 4294967168u : 4294967294u;
    done6:;
        store<U8>((value3 + value6), 0u, value1);
        store<U8>(((value7 + (value5 & 7u)) + value3), 1u, value1);
        store<U32>(6377652u, 0, (load<U32>(6377652u, 0) + value8));
    }
    if (load<U8>(5716214u, 0)) {
        value1 = U32(load<U8>(5716213u, 0));
        goto done7;
    }
    store<U32>(frame, 16, 0u);
    value1 = browserint(4632807u, 303300u, (frame + 16u));
    store<U8>(5716214u, 0, 1u);
    value1 = value1 != 0u;
    store<U8>(5716213u, 0, value1);
done7:;
    if (!value1) {
        store<U32>(frame, 0, input);
        word0 = browserint(4624956u, 4609864u, frame);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 774
void browserhooks774(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value2 = strings463(arg1);
    word1 = load<U32>(value2, 4);
    value2 = load<U8>(value2, 11);
    word0 = arg2 >= U32(U32(S32(S8(value2)) < 0) ? word1 : value2);
    if (!(!word0)) {
        arg2 = arg1 + 656u;
        word0 = load<U32>(arg1, 660);
        value2 = load<U8>(arg1, 667);
        word1 = value2;
        value2 = S32((value2 << 24)) >> (24 & 31);
        word2 = value2;
        if (U32(S32(word2) < 0) ? word0 : word1) {
            if (S32(value2) < 0) {
                value2 = load<U32>(arg1, 656);
                store<U32>(arg1, 660, 0u);
                goto done5;
            }
            store<U8>(arg1, 667, 0u);
            value2 = arg2;
        done5:;
            store<U8>(value2, 0, 0u);
        }
        value2 = load<U32>(arg1, 628);
        word0 = value2;
        if (word0 == 4294967295u) goto done2;
        value4 = load<U32>(arg1, 656);
        arg1 = U32(load<S8>(arg1, 667));
        store<U32>(value3, 48, value2);
        store<U32>(value3, 52, U32(U32(S32(arg1) < 0) ? value4 : arg2));
        word0 = browserint(4622025u, 443153u, (value3 + 48u));
        goto done2;
    }
    value2 = load<U32>(arg1, 628);
    word0 = value2;
    if (word0 == 4294967295u) {
        value4 = load<U32>(arg1, 644);
        value2 = load<U32>(arg1, 640);
        goto done7;
    }
    store<U32>(value3, 32, value2);
    store<U32>(value3, 36, (value3 + 60u));
    store<U32>(value3, 40, (value3 + 56u));
    word0 = browserint(4622086u, 443514u, (value3 + 32u));
    value2 = load<U32>(value3, 60);
    value4 = load<U32>(value3, 56);
    store<U32>(arg1, 644, value4);
    store<U32>(arg1, 640, value2);
done7:;
    value6 = arg1 + 656u;
    value5 = strings463(arg1);
    word0 = load<U32>(value5, 0);
    value7 = load<U8>(value5, 11);
    value8 = S32(S8(value7)) < 0;
    value9 = (value8 ? word0 : value5) + arg2;
    word0 = load<U32>(value5, 4);
    value7 = value8 ? word0 : value7;
    value5 = value7 - arg2;
    word0 = value5;
    word1 = textview{arg1, 656}.size(value8);
    if (word0 == word1) {
        if (arg2 == value7) goto done9;
        word0 = load<U32>(arg1, 656);
        if (!(comparebytes((value8 ? word0 : value6), value9, value5))) goto done9;
    }
    assigntextbytes(value6, value9, value5);
done9:;
    value5 = load<U32>(arg1, 628);
    word0 = value5;
    if (word0 != 4294967295u) {
        value9 = load<U32>(arg1, 656);
        value7 = U32(load<S8>(arg1, 667));
        store<U32>(value3, 16, value5);
        store<U32>(value3, 20, U32(U32(S32(value7) < 0) ? value9 : value6));
        word0 = browserint(4622025u, 443153u, (value3 + 16u));
    }
    value6 = value4 - arg2;
    value4 = U32(U32(value4 < value6) ? 0u : value6);
    arg2 = value2 - arg2;
    arg2 = U32(arg2 > value2) ? 0u : arg2;
    word0 = arg2;
    if (word0 == load<U32>(arg1, 640)) {
        if (load<U32>(arg1, 644) == value4) goto done2;
    }
    value2 = load<U32>(arg1, 628);
    word0 = value2;
    if (word0 != 4294967295u) {
        store<U32>(value3, 8, value4);
        store<U32>(value3, 4, arg2);
        store<U32>(value3, 0, value2);
        word0 = browserint(4622312u, 443518u, value3);
    }
    store<U32>(arg1, 644, value4);
    store<U32>(arg1, 640, arg2);
done2:;
    clientmem::popframe(value3, 64);
}

// 原函式 785
void browserhooks785(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 value13 = 0, word0, word1;
    value1 = load<U8>(input, 0);
    if (!value1) goto branch2;
    value8 = input + 4u;
    value11 = value8 + (value1 * 4996u);
repeat3:;
    value1 = load<U8>(value8, 0);
    if (value1) {
        value2 = value8 + 4u;
        value12 = value2 + (value1 * 456u);
        do {
            textview{value2, 312}.release();
            value3 = load<U32>(value2, 260);
            value1 = load<U32>(value2, 252);
            if (value1) {
                value13 = value3 + (value1 * 240u);
            repeat9:;
                value10 = load<U32>(value3, 228);
                if (value10 != 4294967295u) {
                    value1 = load<U32>(value3, 200);
                    if (value1) {
                        store<U32>(value1, 196, load<U32>(value3, 196));
                        goto done11;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done11;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done11:;
                    value4 = load<U32>(value3, 196);
                    if (value4) {
                        store<U32>(value4, 200, value1);
                    }
                    store<U64>(value3, 196, 0ull);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    value1 = clientstate::commandcapacity::get();
                    word0 = value1;
                    value5 = clientstate::commandbytes::get();
                    value7 = value5 + 1u;
                    if (word0 >= value7) {
                        value1 = clientstate::commanddata::get();
                        goto done15;
                    }
                    value1 = value1 ? (value1 << 1) : 64u;
                    do {
                        value4 = value1;
                        value1 = value4 << 1;
                    } while (value4 < value7);
                    value6 = clientstate::commanddata::get();
                    value1 = allocblock(value4);
                    copydest = copymemory(value1, value6, value5);
                    freeblock(value6);
                    clientstate::commanddata::set(copydest);
                    clientstate::commandcapacity::set(value4);
                done15:;
                    store<U8>((value1 + value5), 0u, 1u);
                    clientstate::commandbytes::set(value7);
                    if (clientstate::commandpending::get()) {
                        clientstate::commandpending::set(0u);
                    }
                    value1 = clientstate::commandcapacity::get();
                    word0 = value1;
                    value5 = value5 + 5u;
                    if (word0 >= value5) {
                        value1 = clientstate::commanddata::get();
                        goto done19;
                    }
                    value1 = value1 ? (value1 << 1) : 64u;
                    do {
                        value4 = value1;
                        value1 = value4 << 1;
                    } while (value4 < value5);
                    value6 = clientstate::commanddata::get();
                    value1 = allocblock(value4);
                    copydest2 = copymemory(value1, value6, value7);
                    freeblock(value6);
                    clientstate::commanddata::set(copydest2);
                    clientstate::commandcapacity::set(value4);
                done19:;
                    store<U32>((value1 + value7), 0u, value10);
                    clientstate::commandbytes::set(value5);
                    value1 = clientstate::canvasfreecapacity::get();
                    word0 = value1;
                    value7 = clientstate::canvasfreecount::get();
                    value5 = value7 + 1u;
                    if (word0 >= value5) {
                        value1 = clientstate::canvasfreeids::get();
                        goto done22;
                    }
                    value1 = value1 ? (value1 << 1) : 16u;
                    do {
                        value4 = value1;
                        value1 = value4 << 1;
                    } while (value4 < value5);
                    value6 = clientstate::canvasfreeids::get();
                    value1 = allocblock((value4 << 2));
                    copydest3 = copymemory(value1, value6, (value7 << 2));
                    freeblock(value6);
                    clientstate::canvasfreeids::set(copydest3);
                    clientstate::canvasfreecapacity::set(value4);
                done22:;
                    store<U32>((value1 + (value7 << 2)), 0u, value10);
                    clientstate::canvasfreecount::set(value5);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done25;
                if (load<U32>(value3, 200)) goto done25;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done25;
                value3 = value3 + 240u;
                if (!(value3 == value13)) {
                    goto repeat9;
                done25:;
                    abortapp();
                    __builtin_trap();
                }
                value3 = load<U32>(value2, 260);
            }
            store<U32>(value2, 252, 0u);
            freeblock(value3);
            value1 = load<U32>(value2, 216);
            store<U32>(value2, 216, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value2, 184}.release();
            textview{value2, 132}.release();
            textview{value2, 72}.release();
            value4 = load<U32>(value2, 40);
            if (value4) {
                store<U32>(value4, 0, (load<U32>(value4, 0) - 1u));
                value1 = load<U32>(value2, 48);
                value3 = load<U32>(value2, 44);
                if (value3) {
                    store<U32>(value3, 8, value1);
                    value1 = load<U32>(value2, 48);
                    goto done31;
                }
                store<U32>(value4, 4, value1);
            done31:;
                store<U32>((value1 ? (value1 + 4u) : (value4 + 8u)), 0u, value3);
                store<U32>(value2, 48, 0u);
                store<U64>(value2, 40, 0ull);
            }
            value2 = value2 + 456u;
            word0 = value2;
        } while (word0 != value12);
    }
    store<U8>(value8, 0, 0u);
    value8 = value8 + 4996u;
    if (value8 != value11) goto repeat3;
branch2:;
    store<U8>(input, 0, 0u);
}

// 原函式 786
void browserhooks786() {
    U32 value0 = 0, value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6, word8;
    U32 word9, word10, word12;
    F64 value10 = 0;
    F64 magnitude;
    frame = clientmem::pushframe(224);
    store<U8>(5650632u, 0, 0u);
    store<U8>(5650520u, 0, 0u);
    browserhooks732(416692u);
    strings610((frame + 128u), 416718u);
    if (!load<U8>(frame, 140)) goto done3;
    word1 = load<U32>(frame, 128);
    value4 = load<S8>(frame, 139);
    value0 = S32(value4) < 0;
    word2 = load<U32>(frame, 132);
    owners1083((frame + 112u), (value0 ? word1 : (frame + 128u)), (value0 ? word2 : (value4 & 255u)));
    value6 = load<U32>(frame, 124);
    value4 = value6;
    word0 = value4;
    value8 = load<U32>(frame, 116);
    word0 = value8;
    if (!word0) goto done4;
    value0 = value6 + value8;
    value4 = value6;
    do {
        value2 = value1 + 1u;
        if (!U32(load<U8>((value1 + value6), 0u))) goto done4;
        ++value4;
        value1 = value2;
        word1 = value1;
    } while (value8 != word1);
    value2 = value8;
    value4 = value0;
done4:;
    value0 = value4 - value6;
    word0 = value0;
    if (word0 >= 4294967280u) goto done2;
    if (value0 <= 10u) {
        store<U8>(frame, 219, value0);
        value1 = frame + 208u;
        goto done6;
    }
    value7 = (value0 + 16u) & 4294967280u;
    value1 = newblock(value7);
    store<U32>(frame, 216, (value7 | 2147483648u));
    store<U32>(frame, 208, value1);
    store<U32>(frame, 212, value0);
done6:;
    if (value4 == value6) goto done8;
    value7 = value4 + (value6 ^ 4294967295u);
    value9 = value0 & 7u;
    word0 = value9;
    if (!word0) {
        value0 = value6;
        goto done9;
    }
    value0 = value6;
    do {
        store<U8>(value1, 0, U32(load<U8>(value0, 0)));
        ++value1;
        ++value0;
        ++value5;
        word0 = value5;
    } while (word0 != value9);
done9:;
    if (value7 < 7u) goto done8;
    do {
        store<U8>(value1, 0, U32(load<U8>(value0, 0)));
        store<U8>(value1, 1, U32(load<U8>(value0, 1)));
        store<U8>(value1, 2, U32(load<U8>(value0, 2)));
        store<U8>(value1, 3, U32(load<U8>(value0, 3)));
        store<U8>(value1, 4, U32(load<U8>(value0, 4)));
        store<U8>(value1, 5, U32(load<U8>(value0, 5)));
        store<U8>(value1, 6, U32(load<U8>(value0, 6)));
        store<U8>(value1, 7, U32(load<U8>(value0, 7)));
        value1 = value1 + 8u;
        value0 = value0 + 8u;
        word0 = value0;
    } while (word0 != value4);
done8:;
    store<U8>(value1, 0, 0u);
    value1 = value2 + value6;
    value4 = value1;
    word0 = value4;
    word0 = value2;
    if (value2 >= value8) goto done13;
    value7 = value6 + value8;
    value0 = value2;
    value4 = value1;
    do {
        value5 = value0 + 1u;
        word0 = value5;
        if (!U32(load<U8>((value0 + value6), 0u))) goto done13;
        ++value4;
        value0 = value5;
        word0 = value0;
    } while (word0 != value8);
    value4 = value7;
    word0 = value8;
done13:;
    value7 = word0;
    value5 = value4 - value1;
    word0 = value5;
    if (word0 >= 4294967280u) goto done2;
    if (value5 <= 10u) {
        store<U8>(frame, 203, value5);
        value0 = frame + 192u;
        goto done15;
    }
    value9 = (value5 + 16u) & 4294967280u;
    value0 = newblock(value9);
    store<U32>(frame, 200, (value9 | 2147483648u));
    store<U32>(frame, 192, value0);
    store<U32>(frame, 196, value5);
done15:;
    if (value1 == value4) goto done17;
    value5 = ((value2 ^ 4294967295u) + value4) - value6;
    value9 = (value4 - (value2 + value6)) & 7u;
    if (value9) {
        value2 = 0u;
        do {
            store<U8>(value0, 0, U32(load<U8>(value1, 0)));
            ++value0;
            ++value1;
            ++value2;
            word0 = value2;
        } while (word0 != value9);
    }
    if (value5 < 7u) goto done17;
    do {
        store<U8>(value0, 0, U32(load<U8>(value1, 0)));
        store<U8>(value0, 1, U32(load<U8>(value1, 1)));
        store<U8>(value0, 2, U32(load<U8>(value1, 2)));
        store<U8>(value0, 3, U32(load<U8>(value1, 3)));
        store<U8>(value0, 4, U32(load<U8>(value1, 4)));
        store<U8>(value0, 5, U32(load<U8>(value1, 5)));
        store<U8>(value0, 6, U32(load<U8>(value1, 6)));
        store<U8>(value0, 7, U32(load<U8>(value1, 7)));
        value0 = value0 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value4);
done17:;
    store<U8>(value0, 0, 0u);
    value4 = value7;
    value1 = value4 + value6;
    value2 = value1;
    word0 = value2;
    if (value4 >= value8) goto done21;
    value5 = value6 + value8;
    value0 = value7;
    value2 = value1;
    do {
        value4 = value0 + 1u;
        if (!U32(load<U8>((value0 + value6), 0u))) goto done21;
        ++value2;
        value0 = value4;
        word1 = value0;
    } while (value8 != word1);
    value4 = value8;
    value2 = value5;
done21:;
    value5 = value2 - value1;
    word0 = value5;
    if (word0 >= 4294967280u) goto done2;
    if (value5 <= 10u) {
        store<U8>(frame, 187, value5);
        value0 = frame + 176u;
        goto done23;
    }
    value9 = (value5 + 16u) & 4294967280u;
    value0 = newblock(value9);
    store<U32>(frame, 184, (value9 | 2147483648u));
    store<U32>(frame, 176, value0);
    store<U32>(frame, 180, value5);
done23:;
    if (value1 == value2) goto done25;
    value9 = (value2 - (value6 + value7)) & 7u;
    if (value9) {
        value5 = 0u;
        do {
            store<U8>(value0, 0, U32(load<U8>(value1, 0)));
            ++value0;
            ++value1;
            ++value5;
            word0 = value5;
        } while (word0 != value9);
    }
    if ((((value7 ^ 4294967295u) + value2) - value6) < 7u) goto done25;
    do {
        store<U8>(value0, 0, U32(load<U8>(value1, 0)));
        store<U8>(value0, 1, U32(load<U8>(value1, 1)));
        store<U8>(value0, 2, U32(load<U8>(value1, 2)));
        store<U8>(value0, 3, U32(load<U8>(value1, 3)));
        store<U8>(value0, 4, U32(load<U8>(value1, 4)));
        store<U8>(value0, 5, U32(load<U8>(value1, 5)));
        store<U8>(value0, 6, U32(load<U8>(value1, 6)));
        store<U8>(value0, 7, U32(load<U8>(value1, 7)));
        value0 = value0 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value2);
done25:;
    store<U8>(value0, 0, 0u);
    value1 = value4 + value6;
    value2 = value1;
    word0 = value2;
    word0 = value4;
    if (value4 >= value8) goto done29;
    value7 = value6 + value8;
    value0 = value4;
    value2 = value1;
    do {
        value5 = value0 + 1u;
        word0 = value5;
        if (!U32(load<U8>((value0 + value6), 0u))) goto done29;
        ++value2;
        value0 = value5;
        word0 = value0;
    } while (word0 != value8);
    value2 = value7;
    word0 = value8;
done29:;
    value5 = word0;
    value7 = value2 - value1;
    word0 = value7;
    if (word0 >= 4294967280u) goto done2;
    if (value7 <= 10u) {
        store<U8>(frame, 171, value7);
        value0 = frame + 160u;
        goto done31;
    }
    value9 = (value7 + 16u) & 4294967280u;
    value0 = newblock(value9);
    store<U32>(frame, 168, (value9 | 2147483648u));
    store<U32>(frame, 160, value0);
    store<U32>(frame, 164, value7);
done31:;
    if (value1 == value2) goto done33;
    value7 = ((value4 ^ 4294967295u) + value2) - value6;
    value9 = (value2 - (value4 + value6)) & 7u;
    if (value9) {
        value4 = 0u;
        do {
            store<U8>(value0, 0, U32(load<U8>(value1, 0)));
            ++value0;
            ++value1;
            ++value4;
            word0 = value4;
        } while (word0 != value9);
    }
    if (value7 < 7u) goto done33;
    do {
        store<U8>(value0, 0, U32(load<U8>(value1, 0)));
        store<U8>(value0, 1, U32(load<U8>(value1, 1)));
        store<U8>(value0, 2, U32(load<U8>(value1, 2)));
        store<U8>(value0, 3, U32(load<U8>(value1, 3)));
        store<U8>(value0, 4, U32(load<U8>(value1, 4)));
        store<U8>(value0, 5, U32(load<U8>(value1, 5)));
        store<U8>(value0, 6, U32(load<U8>(value1, 6)));
        store<U8>(value0, 7, U32(load<U8>(value1, 7)));
        value0 = value0 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value2);
done33:;
    store<U8>(value0, 0, 0u);
    value7 = value5 + 8u;
    if (value8 < value7) {
        value7 = value5;
        goto done37;
    }
    value10 = load<F64>((value5 + value6), 0u);
    magnitude = __builtin_fabs(value10);
    word3 = magnitude >= __builtin_inf();
    word2 = magnitude < 2.2250738585072014e-308;
    value10 = word2 ? 0.0 : (U32(value10 == value10) ? (word3 ? 0.0 : value10) : 0.0);
done37:;
    value4 = value7;
    value1 = value4 + value6;
    value2 = value1;
    word0 = value2;
    if (value4 >= value8) goto done39;
    value5 = value6 + value8;
    value0 = value7;
    value2 = value1;
    do {
        value4 = value0 + 1u;
        if (!U32(load<U8>((value0 + value6), 0u))) goto done39;
        ++value2;
        value0 = value4;
        word1 = value0;
    } while (value8 != word1);
    value4 = value8;
    value2 = value5;
done39:;
    value5 = value2 - value1;
    word0 = value5;
    if (word0 >= 4294967280u) goto done2;
    if (value5 <= 10u) {
        store<U8>(frame, 155, value5);
        value0 = frame + 144u;
        goto done41;
    }
    value9 = (value5 + 16u) & 4294967280u;
    value0 = newblock(value9);
    store<U32>(frame, 152, (value9 | 2147483648u));
    store<U32>(frame, 144, value0);
    store<U32>(frame, 148, value5);
done41:;
    if (value1 == value2) goto done43;
    value9 = (value2 - (value6 + value7)) & 7u;
    if (value9) {
        value5 = 0u;
        do {
            store<U8>(value0, 0, U32(load<U8>(value1, 0)));
            ++value0;
            ++value1;
            ++value5;
            word0 = value5;
        } while (word0 != value9);
    }
    if ((((value7 ^ 4294967295u) + value2) - value6) < 7u) goto done43;
    do {
        store<U8>(value0, 0, U32(load<U8>(value1, 0)));
        store<U8>(value0, 1, U32(load<U8>(value1, 1)));
        store<U8>(value0, 2, U32(load<U8>(value1, 2)));
        store<U8>(value0, 3, U32(load<U8>(value1, 3)));
        store<U8>(value0, 4, U32(load<U8>(value1, 4)));
        store<U8>(value0, 5, U32(load<U8>(value1, 5)));
        store<U8>(value0, 6, U32(load<U8>(value1, 6)));
        store<U8>(value0, 7, U32(load<U8>(value1, 7)));
        value0 = value0 + 8u;
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != value2);
done43:;
    store<U8>(value0, 0, 0u);
    word1 = load<U32>(frame, 208);
    value0 = load<U8>(frame, 219);
    value2 = S32(S8(value0)) < 0;
    word1 = value2 ? word1 : (frame + 208u);
    word2 = load<U32>(frame, 212);
    word2 = value2 ? word2 : value0;
    word3 = load<U32>(frame, 192);
    value0 = load<U8>(frame, 203);
    value2 = S32(S8(value0)) < 0;
    word3 = value2 ? word3 : (frame + 192u);
    word4 = load<U32>(frame, 196);
    word4 = value2 ? word4 : value0;
    word5 = load<U32>(frame, 176);
    value0 = load<U8>(frame, 187);
    value2 = S32(S8(value0)) < 0;
    word5 = value2 ? word5 : (frame + 176u);
    word6 = load<U32>(frame, 180);
    word6 = value2 ? word6 : value0;
    word8 = load<U32>(frame, 160);
    value0 = load<U8>(frame, 171);
    value2 = S32(S8(value0)) < 0;
    word8 = value2 ? word8 : (frame + 160u);
    word9 = load<U32>(frame, 164);
    word10 = load<U32>(frame, 144);
    word12 = S32(load<S8>(frame, 155)) < 0;
    word10 = word12 ? word10 : (frame + 144u);
    value2 = strings2496(frame, word1, word2, word3, word4, word5, word6, value10, word8, (value2 ? word9 : value0), word10);
    textview{frame, 144}.release();
    textview{frame, 160}.release();
    textview{frame, 176}.release();
    textview{frame, 192}.release();
    textview{frame, 208}.release();
    if (load<U8>(5650632u, 0)) {
        owners991(5650520u);
        store<U8>(5650632u, 0, 0u);
    }
    store<U64>(5650520u, 0, load<U64>(value2, 0));
    store<U32>(5650528u, 0, load<U32>(value2, 8));
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 8, 0u);
    store<U32>(5650540u, 0, load<U32>(value2, 20));
    store<U64>(5650532u, 0, load<U64>(value2, 12));
    store<U64>(value2, 12, 0ull);
    store<U32>(value2, 20, 0u);
    store<U32>(5650552u, 0, load<U32>(value2, 32));
    store<U64>(5650544u, 0, load<U64>(value2, 24));
    store<U64>(value2, 24, 0ull);
    store<U32>(value2, 32, 0u);
    store<U32>(5650564u, 0, load<U32>(value2, 44));
    store<U64>(5650556u, 0, load<U64>(value2, 36));
    store<U64>(value2, 36, 0ull);
    store<U32>(value2, 44, 0u);
    store<F64>(5650568u, 0, load<F64>(value2, 48));
    store<U64>(5650576u, 0, load<U64>(value2, 56));
    value0 = value2 + 64u;
    store<U32>(5650584u, 0, load<U32>(value0, 0));
    store<U64>(value2, 56, 0ull);
    store<U32>(value0, 0, 0u);
    store<U8>(5650628u, 0, 0u);
    store<U8>(5650588u, 0, 0u);
    if (load<U8>(value2, 108)) {
        store<U64>(5650588u, 0, 0ull);
        store<U64>(5650608u, 0, 0ull);
        store<U64>(5650596u, 0, 18446744069414584320ull);
        store<U64>(5650616u, 0, 0ull);
        store<U8>(5650604u, 0, 0u);
        store<U32>(5650624u, 0, 0u);
        if (S32(load<S8>(value2, 79)) >= 0) {
            store<U64>(5650588u, 0, load<U64>(value2, 68));
            store<U32>(5650596u, 0, load<U32>(value2, 76));
            goto done54;
        }
        word1 = load<U32>(value2, 68);
        word2 = load<U32>(value2, 72);
        word0 = assigninlinetext(5650588u, word1, word2);
    done54:;
        store<U32>(5650600u, 0, load<U32>(value2, 80));
        store<U32>(5650608u, 0, load<U32>(value2, 88));
        store<U32>(5650612u, 0, load<U32>(value2, 92));
        store<U8>(5650604u, 0, U32(load<U8>(value2, 84)));
        store<U32>(value2, 80, 4294967295u);
        store<U8>(5650628u, 0, 1u);
    }
    value0 = 0u;
    store<U8>(5650632u, 0, 1u);
    owners991(value2);
    if (value8 >= (value4 + 4u)) {
        value0 = load<U32>((value4 + value6), 0u);
    }
    if (strings2495() != value0) {
        if (!load<U8>(5650632u, 0)) goto done57;
        owners991(5650520u);
        store<U8>(5650632u, 0, 0u);
        goto done57;
    }
    word0 = load<U32>(5650524u, 0);
    value4 = load<U8>(5650531u, 0);
    word0 = U32(U32(S32(S8(value4)) < 0) ? word0 : value4) != 7u;
    if (word0) goto done57;
    if (comparetextbytes(5650520u, 364244u, 7u)) goto done57;
    if (load<U8>(5650632u, 0)) {
        owners991(5650520u);
        store<U8>(5650632u, 0, 0u);
    }
    browserhooks732(416718u);
done57:;
    freeblock(load<U32>(frame, 124));
    if (!load<U8>(frame, 140)) goto done3;
    textview{frame, 128}.release();
done3:;
    clientmem::popframe(frame, 224);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 824
void browserhooks824(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    if (load<U8>(arg1, 89)) {
        value2 = load<U32>(arg1, 12);
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 20);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, arg2);
        arg2 = load<U32>(arg1, 24);
        word0 = arg2;
        value4 = load<U32>(arg1, 28);
        word1 = value4;
        if (word0 < word1) {
            store<U8>(arg2, 0, value5);
            store<U32>(arg1, 24, (arg2 + 1u));
            return;
        }
        word0 = arg2;
        arg2 = load<U32>(arg1, 20);
        value2 = word0 - arg2;
        value3 = value2 + 1u;
        word0 = value3;
        if (S32(word0) < 0) goto done3;
        word0 = value2;
        value4 = value4 - arg2;
        value6 = value4 << 1;
        value4 = U32(value4 < 1073741823u) ? U32(U32(value3 < value6) ? value6 : value3) : 2147483647u;
        if (value4) {
            word1 = newblock(value4);
            goto done7;
        }
        word1 = 0u;
    done7:;
        value3 = word1;
        value6 = word0 + word1;
        store<U8>(value6, 0, value5);
        if (S32(value2) > 0) {
            word0 = copymemory(value3, arg2, value2);
        }
        store<U32>(arg1, 28, (value3 + value4));
        store<U32>(arg1, 24, (value6 + 1u));
        store<U32>(arg1, 20, value3);
        if (!arg2) goto done4;
        freeblock(arg2);
        return;
    }
    value3 = load<U32>(arg1, 28);
    value2 = load<U32>(arg1, 24);
    if (load<U8>(arg1, 90)) {
        if (value2 < value3) goto done2;
        word0 = value2;
        value2 = load<U32>(arg1, 20);
        value5 = word0 - value2;
        value4 = value5 + 1u;
        word0 = value4;
        if (S32(word0) < 0) goto done3;
        word0 = value5;
        value3 = value3 - value2;
        value6 = value3 << 1;
        value4 = U32(value3 < 1073741823u) ? U32(U32(value4 < value6) ? value6 : value4) : 2147483647u;
        if (value4) {
            word1 = newblock(value4);
            goto done10;
        }
        word1 = 0u;
    done10:;
        value3 = word1;
        value6 = word0 + word1;
        store<U8>(value6, 0, arg2);
        if (S32(value5) > 0) {
            word0 = copymemory(value3, value2, value5);
        }
        store<U32>(arg1, 28, (value3 + value4));
        store<U32>(arg1, 24, (value6 + 1u));
        store<U32>(arg1, 20, value3);
        if (!value2) goto done4;
        freeblock(value2);
        return;
    }
    if (value2 != value3) goto done2;
    value3 = load<U32>(arg1, 20);
    value2 = value2 - value3;
    value5 = value2 + 1u;
    word0 = value5;
    if (S32(word0) < 0) goto done3;
    word0 = value2;
    value4 = value2 << 1;
    value4 = U32(value2 < 1073741823u) ? U32(U32(value4 > value5) ? value4 : value5) : 2147483647u;
    if (value4) {
        word1 = newblock(value4);
        goto done12;
    }
    word1 = 0u;
done12:;
    value5 = word1;
    value6 = word0 + word1;
    store<U8>(value6, 0, arg2);
    if (S32(value2) > 0) {
        word0 = copymemory(value5, value3, value2);
    }
    store<U32>(arg1, 28, (value4 + value5));
    store<U32>(arg1, 24, (value6 + 1u));
    store<U32>(arg1, 20, value5);
    if (!value3) goto done4;
    freeblock(value3);
done4:;
    return;
done3:;
    abortapp();
    __builtin_trap();
done2:;
    store<U8>(value2, 0, arg2);
    store<U32>(arg1, 24, (value2 + 1u));
}

// 原函式 846
void browserhooks846(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, word0;
    U32 allocatedblock;
    U32 allocatedblock2;
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    if (arg3 < 2u) goto done2;
    value4 = 1u;
repeat3:;
    value11 = arg2 + value4;
    value7 = load<U8>(value11, 0);
    value5 = value7 - 9u;
    word0 = value5;
    if (word0 > 23u) goto done5;
    if (!((1u << (value5 & 31)) & 8388635u)) goto done5;
    ++value4;
    goto done4;
done5:;
    value8 = value9 + 1u;
    if (arg4 <= value8) {
        if (arg3 < value4) goto done6;
        arg4 = arg3 - value4;
        arg2 = load<U32>(arg1, 4);
        if (value8 <= arg2) {
            value4 = load<U32>(arg1, 8);
            goto done8;
        }
        value4 = arg2 ? (arg2 << 1) : 8u;
        do {
            arg2 = value4;
            value4 = arg2 << 1;
        } while (arg2 < value8);
        value5 = load<U32>(arg1, 8);
        value4 = allocblock((arg2 << 3));
        arg3 = copymemory(value4, value5, (value9 << 3));
        freeblock(value5);
        store<U32>(arg1, 8, arg3);
        store<U32>(arg1, 4, arg2);
    done8:;
        arg2 = value4 + (value9 << 3);
        store<U32>(arg2, 4, arg4);
        store<U32>(arg2, 0, value11);
        store<U32>(arg1, 0, value8);
        goto done2;
    }
    switch ((value7 - 34u)) {
        case 0: goto done12;
        case 1: goto done11;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done11;
        case 5: goto done12;
        default: goto done11;
    }
done12:;
    value11 = value4 + 1u;
    value5 = value11;
    word0 = value5;
    if (arg3 <= value11) goto done13;
    do {
        if (U32(load<U8>((arg2 + value5), 0u)) == value7) goto done13;
        ++value5;
        word0 = value5;
    } while (word0 != arg3);
    value5 = arg3;
done13:;
    if (arg3 <= value4) goto done6;
    value7 = arg3 - value11;
    value4 = value5 - value11;
    value7 = U32(U32(value4 > value7) ? value7 : value4);
    if (value6 < value8) {
        value4 = value6 ? (value6 << 1) : 8u;
        do {
            value6 = value4;
            value4 = value6 << 1;
        } while (value6 < value8);
        allocatedblock = allocblock((value6 << 3));
        value4 = copymemory(allocatedblock, value10, (value9 << 3));
        freeblock(value10);
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 4, value6);
        value10 = value4;
    }
    value4 = value10 + (value9 << 3);
    store<U32>(value4, 4, value7);
    store<U32>(value4, 0, (arg2 + value11));
    store<U32>(arg1, 0, value8);
    value4 = value5 + 1u;
    value9 = value8;
    goto done4;
done11:;
    value5 = value4;
    if (arg3 <= value4) goto done17;
    do {
        value7 = U32(load<U8>((arg2 + value5), 0u)) - 9u;
        word0 = value7;
        if (((1u << (value7 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u) goto done17;
        ++value5;
        word0 = value5;
    } while (word0 != arg3);
    value5 = arg3;
done17:;
    if (arg3 < value4) goto done6;
    value7 = arg3 - value4;
    value4 = value5 - value4;
    value7 = U32(U32(value4 > value7) ? value7 : value4);
    if (value6 < value8) {
        value4 = value6 ? (value6 << 1) : 8u;
        do {
            value6 = value4;
            value4 = value6 << 1;
        } while (value6 < value8);
        allocatedblock2 = allocblock((value6 << 3));
        value4 = copymemory(allocatedblock2, value10, (value9 << 3));
        freeblock(value10);
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 4, value6);
        value10 = value4;
    }
    value4 = value10 + (value9 << 3);
    store<U32>(value4, 4, value7);
    store<U32>(value4, 0, value11);
    store<U32>(arg1, 0, value8);
    value9 = value8;
    value4 = value5;
    goto done4;
done6:;
    abortapp();
    __builtin_trap();
done4:;
    if (arg3 > value4) goto repeat3;
done2:;
}

// 原函式 851
U32 browserhooks851(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    value4 = load<U32>(arg1, 4);
    if (!(load<U8>(arg1, 12))) goto branch9;
    value5 = 1u;
repeat10:;
    if (!(value2 & 1u)) {
        value5 = 0u;
        store<U8>(arg1, 12, 0u);
        value3 = load<U32>(arg1, 8);
        goto done11;
    }
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    if (word0 == value4) goto done8;
    if (load<U32>(arg1, 8) == 10u) {
        store<U32>(arg1, 16, (load<U32>(arg1, 16) + 1u));
    }
    value3 = U32(load<U8>(value2, 0));
    store<U32>(arg1, 0, (value2 + 1u));
    store<U32>(arg1, 8, value3);
done11:;
    value2 = 1u;
    switch ((value3 + 1u)) {
        case 0: goto done7;
        case 1: goto done14;
        case 2: goto done14;
        case 3: goto done14;
        case 4: goto done14;
        case 5: goto done14;
        case 6: goto done14;
        case 7: goto done14;
        case 8: goto done14;
        case 9: goto done14;
        case 10: goto repeat10;
        case 11: goto repeat10;
        case 12: goto done14;
        case 13: goto done14;
        case 14: goto repeat10;
        case 15: goto done14;
        case 16: goto done14;
        case 17: goto done14;
        case 18: goto done14;
        case 19: goto done14;
        case 20: goto done14;
        case 21: goto done14;
        case 22: goto done14;
        case 23: goto done14;
        case 24: goto done14;
        case 25: goto done14;
        case 26: goto done14;
        case 27: goto done14;
        case 28: goto done14;
        case 29: goto done14;
        case 30: goto done14;
        case 31: goto done14;
        case 32: goto done14;
        case 33: goto repeat10;
        default: goto done14;
    }
done14:;
    if (!value5) goto done6;
    abortapp();
    __builtin_trap();
branch9:;
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    if (word0 == value4) goto done8;
    value3 = load<U32>(arg1, 8);
    do {
        if (value3 == 10u) {
            store<U32>(arg1, 16, (load<U32>(arg1, 16) + 1u));
        }
        value3 = U32(load<U8>(value2, 0));
        ++value2;
        store<U32>(arg1, 0, value2);
        store<U32>(arg1, 8, value3);
        value6 = value3 - 9u;
        if (value6 > 23u) goto done6;
        if (!((1u << (value6 & 31)) & 8388627u)) goto done6;
    } while (value2 != value4);
done8:;
    store<U32>(arg1, 8, 4294967295u);
done7:;
    value3 = 4294967295u;
    if (value5) {
    done6:;
        store<U8>(arg1, 12, 0u);
        goto done4;
    }
    value2 = load<U32>(arg1, 0);
    word1 = value2;
    if (value4 == word1) {
        store<U32>(arg1, 8, 4294967295u);
        goto done3;
    }
    value3 = U32(load<U8>(value2, 0));
    store<U32>(arg1, 0, (value2 + 1u));
    store<U32>(arg1, 8, value3);
done4:;
    value2 = arg2 == value3;
    if (value2) goto done2;
    if (value3 == 4294967295u) goto done2;
    store<U8>(arg1, 12, 1u);
done3:;
    value2 = 0u;
done2:;
    return value2;
}

// 原函式 859
void browserhooks859(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0, word1, word2;
    F32 value9 = 0;
    U64 value10 = 0, value11 = 0, value12 = 0, wide0;
    F64 value13 = 0;
    F64 magnitude;
    frame = clientmem::pushframe(80);
    value8 = input + 844u;
    value3 = load<U32>(value8, 0);
    word0 = value3;
    value4 = load<U32>(input, 840);
    if (word0 == value4) goto done7;
    if (!value4) goto done8;
    if (!value3) goto done8;
    value1 = value4;
    do {
        value1 = load<U32>(value1, 20);
        word1 = value1;
        if (!(value4 != word1)) goto branch10;
    } while (value1 != value3);
branch10:;
    if (value1 != value4) goto done7;
done8:;
    if (!value3) goto done6;
    word0 = frame;
    if (load<U32>(input, 712)) {
        word1 = value3;
        goto done11;
    }
    word2 = load<U32>(input, 848);
    store<U64>(frame, 0, load<U64>(word2, 8));
    store<U32>(input, 808, load<U32>(input, 668));
    browserhooks395((input + 664u), frame);
    store<U8>(frame, 56, 0u);
    browserhooks380((input + 708u), (frame + 56u));
    if (((U32(load<U8>(input, 812)) - 1u) & 255u) <= 1u) {
        store<U8>(input, 812, 0u);
    }
    store<U32>(input, 800, 4u);
    word1 = load<U32>(input, 844);
done11:;
    store<U64>(word0, 0, load<U64>(word1, 8));
    recordwriters387((input + 408u));
    browserhooks395((input + 664u), frame);
    store<U8>(frame, 56, 1u);
    browserhooks380((input + 708u), (frame + 56u));
    store<U32>(input, 804, (load<U32>(input, 804) | 1u));
done7:;
    value3 = load<U32>(input, 712);
    word0 = value3;
    if (!word0) goto done6;
    value5 = input + 408u;
    value6 = load<U32>(input, 844);
    word0 = value6;
    value4 = load<U32>(input, 848);
    if (word0 != value4) {
        if (!value4) goto done14;
        if (!value6) goto done14;
        value1 = value4;
        do {
            value1 = load<U32>(value1, 20);
            value7 = value1 == value4;
            if (!(!value7)) goto branch17;
        } while (value1 != value6);
    branch17:;
        if (value7) goto done14;
    }
    value1 = input + 708u;
    word0 = (value3 + load<U32>(value1, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) != 5u) {
        recordwriters387(value5);
        store<U8>(frame, 0, 5u);
        browserhooks380(value1, frame);
        value3 = load<U32>(input, 712);
    }
    value1 = load<U32>(input, 668);
    value4 = load<U32>(input, 664);
    if (value3 < 2u) goto done19;
    word0 = (value3 + load<U32>(input, 708)) - 1u;
    if (load<U8>(word0, 0)) goto done19;
    if (value1) {
        --value1;
        value3 = value4 + (value1 << 3);
        value9 = load<F32>(value3, 0);
        value9 = (value9 - value9) * load<F32>(value3, 4);
        if (value9 == value9) goto done19;
        store<U8>(frame, 56, 0u);
        goto done13;
    done19:;
        recordwriters698((frame + 56u), value4, value1);
        if (!load<U8>(frame, 72)) goto done13;
        value10 = load<U64>(input, 784);
        value1 = U32(load<U8>(input, 796));
        value4 = load<U32>(input, 800);
        value3 = load<U32>(input, 804);
        value11 = load<U64>(input, 664);
        value12 = load<U64>(input, 708);
        store<U64>(frame, 32, (load<U64>((frame + 64u), 0u)));
        store<U64>(frame, 24, load<U64>(frame, 56));
        store<U8>(frame, 52, 1u);
        store<U8>(frame, 48, value3);
        store<U32>(frame, 44, value4);
        store<U8>(frame, 40, value1);
        store<U64>(frame, 16, value10);
        store<U64>(frame, 8, value12);
        store<U64>(frame, 0, value11);
        word0 = browserhooks697(input, frame, 0u);
        goto done13;
    done14:;
        value1 = input + 828u;
        browserhooks1810(value1, (input + 848u));
        browserhooks1810(value1, value8);
        value1 = load<U32>(input, 820);
        word0 = value1;
        if (S32(word0) < S32((load<U32>(input, 824) >> 1))) {
            browserhooks1901((load<U32>(input, 816) + (value1 * 408u)), value5);
            goto done20;
        }
        if (S32(value1) >= 10526880) goto done4;
        value6 = 1u;
        value3 = value1 + 1u;
        value4 = 0u;
        if (S32(value1) >= 0) {
            value13 = F64(S32(value3)) * 1.5;
            magnitude = __builtin_fabs(value13);
            if (magnitude < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value13);
                goto done23;
            }
            wide0 = 9223372036854775808ull;
        done23:;
            word0 = U32(S64(wide0) < S64(10526872ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 10526880u;
            goto done22;
        }
        word0 = value3;
    done22:;
        value3 = word0 * 408u;
        if (value3) {
            value1 = U32(value3 > 32768u) ? 4095u : 7u;
            word1 = value1;
            value1 = value1 ^ 4294967295u;
            value1 = U32(value1 < value3) ? value3 : ((word1 + value3) & value1);
            value4 = allocblock(value1);
            if ((value4 ? 0u : value1)) goto done3;
            if (!value4) goto done2;
            value6 = (udiv(value1, 408u) << 1) | 1u;
            word0 = load<U32>(input, 820);
            goto done25;
        }
        word0 = value1;
    done25:;
        browserhooks1901(((word0 * 408u) + value4), value5);
        if (S32(load<U32>(input, 820)) > 0) {
            value3 = 0u;
            do {
                value5 = load<U32>(input, 816);
                value8 = value3 * 408u;
                value1 = value4 + value8;
                store<U64>(value1, 260, 274877906944ull);
                store<U32>(value1, 256, value1);
                value5 = value5 + value8;
                word0 = browserhooks502((value1 + 256u), (value5 + 256u));
                store<U64>(value1, 304, 274877906944ull);
                value7 = value1 + 300u;
                store<U32>(value7, 0, (value1 + 268u));
                word0 = browserhooks501(value7, (value5 + 300u));
                store<U64>(value1, 380, 137438953472ull);
                value7 = value1 + 376u;
                store<U32>(value7, 0, (value1 + 312u));
                word0 = browserhooks500(value7, (value5 + 376u));
                store<U32>(value1, 403, load<U32>(value5, 403));
                store<U64>(value1, 396, load<U64>(value5, 396));
                store<U64>(value1, 388, load<U64>(value5, 388));
                value1 = load<U32>(input, 816) + value8;
                word0 = value1;
                if (!(U32(load<U8>(word0, 384)) & 1u)) goto done28;
                value5 = load<U32>(value1, 376);
                if (!value5) goto done28;
                freeblock(value5);
            done28:;
                if (!(U32(load<U8>(value1, 308)) & 1u)) goto done29;
                value5 = load<U32>(value1, 300);
                if (!value5) goto done29;
                freeblock(value5);
            done29:;
                if (!(U32(load<U8>(value1, 264)) & 1u)) goto done30;
                value1 = load<U32>(value1, 256);
                word0 = value1;
                if (!word0) goto done30;
                freeblock(value1);
            done30:;
                ++value3;
                word0 = value3;
            } while (S32(word0) < S32(load<U32>(input, 820)));
        }
        if (!(U32(load<U8>(input, 824)) & 1u)) goto done31;
        value1 = load<U32>(input, 816);
        word0 = value1;
        if (!word0) goto done31;
        freeblock(value1);
    done31:;
        store<U32>(input, 824, value6);
        store<U32>(input, 816, value4);
    done20:;
        store<U32>(input, 820, (load<U32>(input, 820) + 1u));
    done13:;
        store<U32>(input, 712, 0u);
        store<U32>(input, 668, 0u);
        store<U32>(input, 848, 0u);
        store<U64>(input, 840, 0ull);
        store<U8>(input, 812, 0u);
        store<U32>(input, 808, 4294967295u);
        store<U16>(input, 796, 0u);
        store<U32>(input, 788, 0u);
        store<U64>(input, 800, 4ull);
    done6:;
        clientmem::popframe(frame, 80);
        return;
    }
    __builtin_trap();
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

// 原函式 882
U32 browserhooks882(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, word0;
    if (arg3 >= 4294967280u) goto done2;
    if (arg3 >= 11u) {
        value8 = (arg3 + 16u) & 4294967280u;
        value7 = newblock(value8);
        store<U32>(arg1, 8, (value8 | 2147483648u));
        store<U32>(arg1, 0, value7);
        store<U32>(arg1, 4, arg3);
        goto done4;
    }
    store<U8>(arg1, 11, arg3);
    value7 = arg1;
    if (arg3) {
    done4:;
        word0 = copymemory(value7, arg2, arg3);
    }
    store<U8>((arg3 + value7), 0u, 0u);
    if (arg5 >= 4294967280u) goto done2;
    if (arg5 >= 11u) {
        arg2 = (arg5 + 16u) & 4294967280u;
        arg3 = newblock(arg2);
        store<U32>(arg1, 20, (arg2 | 2147483648u));
        store<U32>(arg1, 12, arg3);
        store<U32>(arg1, 16, arg5);
        goto done7;
    }
    arg3 = arg1 + 12u;
    store<U8>(arg1, 23, arg5);
    if (arg5) {
    done7:;
        word0 = copymemory(arg3, arg4, arg5);
    }
    store<U8>((arg3 + arg5), 0u, 0u);
    store<U32>(arg1, 24, arg6);
    store<U8>(arg1, 28, U32(load<U8>(arg7, 0)));
    return arg1;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 884
U32 browserhooks884(U32 arg1, U32 arg2, U32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, word0;
    store<F32>(arg1, 0, arg4);
    if (arg3 < 4294967280u) {
        if (arg3 >= 11u) {
            value5 = (arg3 + 16u) & 4294967280u;
            value4 = newblock(value5);
            store<U32>(arg1, 12, (value5 | 2147483648u));
            store<U32>(arg1, 4, value4);
            store<U32>(arg1, 8, arg3);
            goto done4;
        }
        value4 = arg1 + 4u;
        store<U8>(arg1, 15, arg3);
        if (arg3) {
        done4:;
            word0 = copymemory(value4, arg2, arg3);
        }
        store<U8>((arg3 + value4), 0u, 0u);
        store<U64>(arg1, 24, 0ull);
        store<U64>(arg1, 16, 3212836864ull);
        return arg1;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 895
void browserhooks895(U32 arg1, U64 arg2) {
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
        value8 = (value8 + (F32(S32((value3 << 1))))) + 28.0f;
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

// 原函式 903
U32 browserhooks903(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 value7 = 0, word0, word1, word2;
    U64 value8 = 0, value9 = 0, value10 = 0, wide0;
    frame = clientmem::pushframe(16);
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
    value1 = input * 1540483477u;
    value1 = (((value1 >> 24) ^ value1) * 1540483477u) ^ 1866966612u;
    value1 = ((value1 >> 13) ^ value1) * 1540483477u;
    value8 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value8 = (value8 >> (32ull & 63)) ^ value8;
    value10 = (value8 & 127ull) * 72340172838076673ull;
    value1 = U32(value8) >> 7;
    value4 = load<U32>(6236016u, 0);
    value5 = load<U32>(6236012u, 0);
    value2 = load<U32>(6236024u, 0);
repeat4:;
    value1 = value1 & value2;
    value9 = load<U64>((value5 + value1), 0u);
    value8 = value9 ^ value10;
    value8 = ((value8 ^ 18446744073709551615ull) & (value8 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value8)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value8, 64))) >> 3) + value1) & value2;
            if ((load<U32>((value4 + (value3 << 2)), 0u)) == input) goto done5;
            value8 = (value8 - 1ull) & value8;
            wide0 = value8;
        } while (wide0 != 0ull);
    }
    word0 = ((value9 & ((value9 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done3;
    value7 = value7 + 8u;
    value1 = value7 + value1;
    goto repeat4;
done5:;
    if (value2 == value3) goto done3;
    store<U32>(6236020u, 0, (load<U32>(6236020u, 0) - 1u));
    value4 = value3 + value5;
    value1 = 254u;
    value7 = (value3 - 8u) & value2;
    value8 = load<U64>((value5 + value7), 0u);
    value8 = (value8 & ((value8 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value8) {
        value3 = 0u;
        goto done8;
    }
    value3 = 0u;
    value9 = load<U64>(value4, 0);
    value9 = (value9 & ((value9 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value9) goto done8;
    word2 = U32(U64(__builtin_clzg(value8, 64))) >> 3;
    value3 = (word2 + (U32(U64(__builtin_ctzg(value9, 64))) >> 3)) < 8u;
    value1 = value3 ? 4294967168u : 4294967294u;
done8:;
    store<U8>(value4, 0, value1);
    store<U8>(((value7 + (value2 & 7u)) + value5), 1u, value1);
    store<U32>(6236028u, 0, (load<U32>(6236028u, 0) + value3));
done3:;
    value1 = load<U32>(6236036u, 0);
    store<U8>(load<U32>(6236032u, 0), 0u, 0u);
    allocatedblock2 = newblock(16u);
    store<U8>(allocatedblock2, 12, 1u);
    store<U32>(allocatedblock2, 0, 4424168u);
    store<U64>(allocatedblock2, 4, 0ull);
    store<U32>(6236036u, 0, allocatedblock2);
    store<U32>(6236032u, 0, (allocatedblock2 + 12u));
    if (!value1) goto done10;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done10;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done10:;
    store<U32>(frame, 0, load<U32>(input, 0));
    word0 = browserint(4613265u, 303300u, frame);
    store<U32>(input, 0, 4294967295u);
    value2 = load<U32>(input, 96);
    word0 = value2;
    value1 = input + 80u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done12;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done12:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 72);
    word0 = value2;
    value1 = input + 56u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done15;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done15:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 48);
    word0 = value2;
    value1 = input + 32u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done18;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done18:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 24);
    word0 = value2;
    value1 = input + 8u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done21;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done21:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 915
void browserhooks915(U32 arg1, F32 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, wide1, wide2, wide3;
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, frame = 0, value10 = 0;
    U32 value11 = 0, scratch12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 scratch17 = 0, value18 = 0, word0, word1, word2, word3;
    F32 value19 = 0;
    frame = clientmem::pushframe(48);
    if (!load<U8>(4649482u, 0)) {
        value5 = browserint(4632542u, 4601969u, 0u);
        store<U8>(4649482u, 0, 1u);
        value6 = value5 != 0u;
        store<U8>(4649481u, 0, value6);
        goto done2;
    }
    value6 = U32(load<U8>(4649481u, 0));
done2:;
    word0 = arg1;
    if (!(value6 & 255u)) goto branch5;
    arg1 = 0u;
    if (!load<U8>(4649504u, 0)) {
        store<U32>(4649484u, 0, 4428448u);
        store<U32>(4649488u, 0, 0u);
        store<U32>(4649492u, 0, 0u);
        store<U32>(4649496u, 0, 0u);
        store<U32>(4649500u, 0, 0u);
        store<U8>(4649504u, 0, 1u);
    }
    wide2 = U64(U32(__builtin_bit_cast(U32, arg2))) * 3432918353ull;
    value2 = U32(arg2 == 0.0f) ? 0ull : wide2;
    value2 = (value2 >> (32ull & 63)) ^ value2;
    value4 = (value2 & 127ull) * 72340172838076673ull;
    value13 = load<U32>(4649488u, 0);
    value7 = load<U32>(4649484u, 0);
    value14 = load<U32>(4649496u, 0);
    value18 = U32(value2);
    value11 = value18 >> 7;
    value5 = value11;
    word1 = value5;
repeat8:;
    value8 = value5 & value14;
    value3 = load<U64>((value7 + value8), 0u);
    value2 = value3 ^ value4;
    value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value2)) {
        do {
            value6 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value8) & value14;
            value5 = value13 + (value6 * 12u);
            word1 = value5;
            if (load<F32>(word1, 0) == arg2) goto done9;
            value2 = (value2 - 1ull) & value2;
            wide1 = value2;
        } while (wide1 != 0ull);
    }
    word1 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word1) goto done7;
    arg1 = arg1 + 8u;
    value5 = arg1 + value8;
    goto repeat8;
done9:;
    if (value6 == value14) goto done7;
    word1 = value5 + 4u;
    goto done4;
done7:;
    arg1 = frame + 40u;
    store<U32>(frame, 28, (arg1 | 4u));
    store<F64>(frame, 16, F64(arg2));
    store<U32>(frame, 24, arg1);
    word1 = browserint(4614332u, 442974u, (frame + 16u));
    scratch12 = load<U32>(4649492u, 0);
    word1 = scratch12;
    if (word1 >= 500u) {
        value5 = load<U32>(4649484u, 0);
        do {
            if (S32(load<S8>(value5, 0)) <= (-2)) {
                do {
                    value2 = load<U64>(value5, 0);
                    wide2 = (((value2 >> (7ull & 63)) & (value2 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value5 = value5 + ((U32(U64(__builtin_ctzg(wide2, 64))) + 7u) >> 3);
                    word1 = value5;
                } while (S32(load<S8>(word1, 0)) < (-1));
            }
            scratch12 = owners511(0u, (scratch12 - 1u));
            word1 = scratch12;
            if (S32(word1) > 0) {
                do {
                    value6 = value5 + 1u;
                    if (S32(load<S8>(value5, 1)) <= (-2)) {
                        do {
                            value2 = load<U64>(value6, 0);
                            wide2 = (((value2 >> (7ull & 63)) & (value2 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                            value6 = value6 + ((U32(U64(__builtin_ctzg(wide2, 64))) + 7u) >> 3);
                            word1 = value6;
                        } while (S32(load<S8>(word1, 0)) < (-1));
                    }
                    arg1 = U32(S32(scratch12) > 1);
                    value5 = value6;
                    --scratch12;
                } while (arg1);
            }
            arg1 = value5;
            value14 = 0u;
            scratch12 = load<U32>(4649492u, 0) - 1u;
            store<U32>(4649492u, 0, scratch12);
            value6 = 254u;
            value5 = load<U32>(4649484u, 0);
            value8 = load<U32>(4649496u, 0);
            value13 = arg1 - value5;
            value7 = value8 & (value13 - 8u);
            value2 = load<U64>((value5 + value7), 0u);
            value3 = (value2 & ((value2 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
            if (!value3) goto done20;
            value2 = load<U64>(arg1, 0);
            value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
            if (!value2) goto done20;
            word3 = U32(U64(__builtin_clzg(value3, 64))) >> 3;
            value14 = (word3 + (U32(U64(__builtin_ctzg(value2, 64))) >> 3)) < 8u;
            value6 = value14 ? 4294967168u : 4294967294u;
        done20:;
            store<U8>((value5 + value13), 0u, value6);
            store<U8>(((value7 + (value8 & 7u)) + value5), 1u, value6);
            store<U32>(4649500u, 0, (load<U32>(4649500u, 0) + value14));
        } while (scratch12 > 499u);
    }
    if (load<U8>(4649505u, 0)) goto done21;
    store<U32>(frame, 0, 0u);
    if (!(!browserint(4614591u, 303300u, frame))) {
        store<U8>(4649505u, 0, 1u);
        goto done21;
    }
    word1 = frame + 40u;
    if (!load<U8>(4649505u, 0)) goto done4;
done21:;
    value5 = 0u;
    value7 = load<U32>(4649488u, 0);
    value6 = load<U32>(4649484u, 0);
    value8 = load<U32>(4649496u, 0);
repeat24:;
    value13 = value8 & value11;
    value3 = load<U64>((value6 + value13), 0u);
    value2 = value3 ^ value4;
    value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value2)) {
        do {
            arg1 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value13) & value8;
            if ((load<F32>((value7 + (arg1 * 12u)), 0u)) == arg2) goto done25;
            value2 = (value2 - 1ull) & value2;
            wide1 = value2;
        } while (wide1 != 0ull);
    }
    word1 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word1)) {
        value5 = value5 + 8u;
        value11 = value5 + value13;
        goto repeat24;
    done25:;
        word1 = frame + 40u;
        if (arg1 != 4294967295u) goto done4;
    }
    value5 = 0u;
    scratch17 = clientmem::pushframe(16);
    value6 = load<U32>(4649484u, 0);
    value7 = load<U32>(4649496u, 0);
    arg1 = value7 & (value18 >> 7);
    value2 = load<U64>((value6 + arg1), 0u);
    value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value2) {
        do {
            value5 = value5 + 8u;
            arg1 = (value5 + arg1) & value7;
            value2 = load<U64>((value6 + arg1), 0u);
            value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value2;
        } while (!wide1);
    }
    arg1 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + arg1) & value7;
    value5 = load<U32>(4649500u, 0);
    if (value5) goto done30;
    value5 = 0u;
    if (U32(load<U8>((arg1 + value6), 0u)) == 254u) goto done30;
    value11 = 0u;
    arg1 = load<U32>(4649496u, 0);
    word1 = arg1;
    if (!word1) {
        owners1637(1u);
        goto done31;
    }
    word1 = load<U32>(4649492u, 0);
    if (word1 <= U32(U32(arg1 == 7u) ? 3u : ((arg1 - (arg1 >> 3)) >> 1))) {
        scratch12 = stackptr - 16u;
        word1 = 4649500u;
        value6 = load<U32>(4649484u, 0);
        value10 = load<U32>(4649496u, 0);
        value8 = value6 + value10;
        value13 = value8 + 1u;
        if (value13 != value6) {
            arg1 = value6;
            value7 = value10 - 7u;
            value5 = ((value7 >> 3) + 1u) & 3u;
            if (value5) {
                do {
                    value2 = load<U64>(arg1, 0) & 9259542123273814144ull;
                    store<U64>(arg1, 0, (((value2 >> (7ull & 63)) + (value2 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                    arg1 = arg1 + 8u;
                    ++value11;
                    word2 = value11;
                } while (word2 != value5);
            }
            if (value7 <= 23u) goto done36;
            do {
                value2 = load<U64>(arg1, 0) & 9259542123273814144ull;
                store<U64>(arg1, 0, (((value2 >> (7ull & 63)) + (value2 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = load<U64>(arg1, 8) & 9259542123273814144ull;
                store<U64>(arg1, 8, (((value2 >> (7ull & 63)) + (value2 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = load<U64>(arg1, 16) & 9259542123273814144ull;
                store<U64>(arg1, 16, (((value2 >> (7ull & 63)) + (value2 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = load<U64>(arg1, 24) & 9259542123273814144ull;
                store<U64>(arg1, 24, (((value2 >> (7ull & 63)) + (value2 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                arg1 = arg1 + 32u;
                word2 = arg1;
            } while (word2 != value13);
        }
        value2 = load<U64>(value6, 0);
        store<U8>(value8, 0, 255u);
        store<U64>(value8, 1, value2);
        if (!value10) {
            word2 = 0u;
            goto done34;
        done36:;
            value2 = load<U64>(value6, 0);
            store<U8>(value8, 0, 255u);
            store<U64>(value8, 1, value2);
        }
        value14 = value10 & 7u;
        value8 = load<U32>(4649488u, 0);
        do {
            value13 = value6 + value15;
            if (U32(load<U8>(value13, 0)) != 254u) goto done42;
            value16 = value8 + (value15 * 12u);
            value19 = load<F32>(value16, 0);
            wide3 = U64(U32(__builtin_bit_cast(U32, value19))) * 3432918353ull;
            value2 = U32(value19 == 0.0f) ? 0ull : wide3;
            value7 = U32(((value2 >> (32ull & 63)) ^ value2));
            value5 = (value7 >> 7) & value10;
            arg1 = value5;
            word2 = arg1;
            value2 = load<U64>((value5 + value6), 0u);
            value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value2) {
                value11 = 0u;
                arg1 = value5;
                do {
                    value11 = value11 + 8u;
                    arg1 = (value11 + arg1) & value10;
                    value2 = load<U64>((value6 + arg1), 0u);
                    value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide2 = value2;
                } while (!wide2);
            }
            value11 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + arg1) & value10;
            word2 = value11;
            if ((((word2 - value5) ^ (value15 - value5)) & value10) <= 7u) {
                arg1 = value7 & 127u;
                store<U8>(value13, 0, arg1);
                store<U8>((((value10 & (value15 - 8u)) + value14) + value6), 1u, arg1);
                goto done42;
            }
            arg1 = value6 + value11;
            value5 = U32(load<U8>(arg1, 0));
            word2 = arg1;
            arg1 = value7 & 127u;
            store<U8>(word2, 0, arg1);
            store<U8>((((value10 & (value11 - 8u)) + value14) + value6), 1u, arg1);
            if (value5 == 128u) {
                arg1 = value8 + (value11 * 12u);
                store<U64>(arg1, 0, load<U64>(value16, 0));
                store<U32>(arg1, 8, load<U32>(value16, 8));
                store<U8>(value13, 0, 128u);
                store<U8>((((value10 & (value15 - 8u)) + value14) + value6), 1u, 128u);
                goto done42;
            }
            store<U32>(scratch12, 8, load<U32>(value16, 8));
            store<U64>(scratch12, 0, load<U64>(value16, 0));
            arg1 = value8 + (value11 * 12u);
            store<U32>(value16, 8, load<U32>(arg1, 8));
            store<U64>(value16, 0, load<U64>(arg1, 0));
            store<U32>(arg1, 8, load<U32>(scratch12, 8));
            store<U64>(arg1, 0, load<U64>(scratch12, 0));
            --value15;
        done42:;
            ++value15;
            word2 = value15;
        } while (word2 != value10);
        word2 = U32(value10 == 7u) ? 6u : (value10 - (value10 >> 3));
    done34:;
        store<U32>(word1, 0, (word2 - load<U32>(4649492u, 0)));
        goto done31;
    }
    owners1637(((arg1 << 1) | 1u));
done31:;
    value7 = 0u;
    arg1 = load<U32>(4649484u, 0);
    value5 = load<U32>(4649496u, 0);
    value6 = value5 & (value18 >> 7);
    value2 = load<U64>((arg1 + value6), 0u);
    value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value2) {
        do {
            value7 = value7 + 8u;
            value6 = (value7 + value6) & value5;
            value2 = load<U64>((arg1 + value6), 0u);
            value2 = (value2 & ((value2 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value2;
        } while (!wide1);
    }
    store<U32>(scratch17, 12, value7);
    store<U32>(scratch17, 8, (((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value6) & value5));
    arg1 = load<U32>(scratch17, 8);
    value5 = load<U32>(4649500u, 0);
    value6 = load<U32>(4649484u, 0);
done30:;
    store<U32>(4649492u, 0, (load<U32>(4649492u, 0) + 1u));
    store<U32>(4649500u, 0, U32(value5 - U32(U32(load<U8>((arg1 + value6), 0u)) == 128u)));
    clientmem::popframe(scratch17, 16);
    value5 = load<U32>(4649488u, 0) + (arg1 * 12u);
    store<F32>(value5, 0, arg2);
    store<U64>(value5, 4, load<U64>(frame, 40));
    value7 = load<U32>(4649484u, 0);
    value6 = value18 & 127u;
    store<U8>((arg1 + value7), 0u, value6);
    value5 = load<U32>(4649496u, 0);
    store<U8>((value7 + ((value5 & (arg1 - 8u)) + (value5 & 7u))), 1u, value6);
    word1 = frame + 40u;
    goto done4;
branch5:;
    store<F32>(frame, 44, ((arg2 + arg2) / 10.0f));
    store<F32>(frame, 40, ((arg2 * -9.0f) / 10.0f));
    word1 = frame + 40u;
done4:;
    store<U64>(word0, 0, load<U64>(word1, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 937
U32 browserhooks937(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1, word2;
    U32 word3, word4, word5;
    U64 value12 = 0, value13 = 0, value14 = 0, wide0, wide1, wide2;
    F64 value15 = 0;
    F64 magnitude;
    F64 magnitude2;
    F32 real3, real0;
    frame = clientmem::pushframe(80);
    value8 = load<U32>(arg2, 0);
    value10 = load<U32>(value8, 56);
    if (!value10) goto done7;
    value4 = load<U32>(4611596u, 0);
    value5 = load<U32>(arg1, 304);
    if (!U32(value5 ? U32(U32(!arg3) & U32(value5 < 2u)) : 1u)) goto done8;
    if (value4 & 128u) {
        value4 = recordreaders552(4611560u);
        store<U32>(4611596u, 0, value4);
    }
    if ((value4 & 15u)) goto done8;
    arg3 = U32(load<U8>(arg1, 388));
    word0 = recordwriters731(arg1, arg2);
    store<U8>(arg1, 388, arg3);
    goto done7;
done8:;
    store<U32>(arg1, 392, 4u);
    if (arg3) goto done10;
    if ((value4 & 192u) == 128u) {
        word5 = load<F32>(4611592u, 0) != 1.0f;
        word4 = load<F32>(4611588u, 0) != 0.0f;
        word3 = load<F32>(4611584u, 0) != 0.0f;
        value4 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(4611596u, 0, value4);
    }
    if ((value4 & 8u)) goto done10;
    if (!value5) {
        value5 = 0u;
        goto done12;
    }
    arg3 = value5 - 1u;
    word0 = arg3 + load<U32>(arg1, 300);
    if (load<U8>(word0, 0)) goto done12;
    word0 = load<U32>(arg2, 0);
    if (!load<U32>(word0, 56)) goto done12;
    store<U32>(arg1, 304, arg3);
    value5 = load<U32>(arg1, 260);
    if (!value5) goto done6;
    store<U32>(arg1, 260, (value5 - 1u));
    value5 = arg3;
done12:;
    value8 = load<U32>(arg2, 0);
    value7 = load<U32>(value8, 52);
    arg3 = load<U32>(value8, 56);
    if (!arg3) {
        value4 = 4294967295u;
        goto done14;
    }
    value3 = arg3 + value7;
    value4 = load<U32>(value8, 40) - 1u;
    do {
        --value3;
        value9 = load<U8>(value3, 0);
        if (!value9) goto done14;
        value4 = value4 - U32(load<U8>((value9 + 4559958u), 0u));
    } while (value3 != value7);
done14:;
    store<U32>(arg1, 400, (load<U32>(arg1, 260) + value4));
    word1 = load<U32>(arg1, 396);
    store<U32>(arg1, 396, (word1 | U32(load<U8>(value8, 89))));
    if (!arg3) goto done17;
    store<U8>(arg1, 404, 0u);
    if (S32(arg3) <= S32(((load<U32>(arg1, 308) >> 1) - value5))) {
        value3 = load<U32>(arg1, 300);
        goto done18;
    }
    if (S32((value5 ^ 2147483647u)) < S32(arg3)) goto done5;
    value3 = arg3 + value5;
    word0 = value3;
    if (S32(word0) > 0) {
        value15 = F64(S32(value3)) * 1.5;
        magnitude = __builtin_fabs(value15);
        if (magnitude < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value15);
            goto done24;
        }
        wide0 = 9223372036854775808ull;
    done24:;
        value12 = wide0;
        value3 = 2147483647u;
        if (S64(value12) > S64(2147483638ull)) goto done22;
        value3 = (U32(value12) + 7u) & 4294967288u;
    }
    if (!value3) {
        value3 = 0u;
        value4 = 0u;
        goto done20;
    }
    word0 = 7u;
    if (!(value3 < 32769u)) {
    done22:;
        word0 = 4095u;
    }
    value4 = word0;
    value5 = value4 ^ 4294967295u;
    value4 = U32(value3 > value5) ? value3 : (value5 & (value3 + value4));
    value3 = allocblock(value4);
    if ((value3 ? 0u : value4)) goto done4;
    if (!value3) goto done2;
    value5 = load<U32>(arg1, 304);
done20:;
    if (value5) {
        word1 = load<U32>(arg1, 300);
        word0 = copymemory(value3, word1, value5);
    }
    if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done28;
    value5 = load<U32>(arg1, 300);
    if (!value5) goto done28;
    freeblock(value5);
done28:;
    store<U32>(arg1, 300, value3);
    store<U32>(arg1, 308, U32(U32(U32(U32(value4 < 2147483647u) ? value4 : 2147483647u) << 1) | 1u));
    value5 = load<U32>(arg1, 304);
done18:;
    store<U32>(arg1, 304, (arg3 + value5));
    if (S32(arg3) <= 0) goto done17;
    value5 = value3 + value5;
    value4 = 0u;
    value3 = 0u;
    if ((arg3 - 1u) >= 3u) {
        value8 = arg3 & 4294967292u;
        do {
            store<U8>((value3 + value5), 0u, U32(load<U8>((value3 + value7), 0u)));
            value9 = value3 | 1u;
            store<U8>((value5 + value9), 0u, U32(load<U8>((value7 + value9), 0u)));
            value9 = value3 | 2u;
            store<U8>((value5 + value9), 0u, U32(load<U8>((value7 + value9), 0u)));
            value9 = value3 | 3u;
            store<U8>((value5 + value9), 0u, U32(load<U8>((value7 + value9), 0u)));
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 != value8);
    }
    arg3 = arg3 & 3u;
    if (!arg3) goto done17;
    do {
        store<U8>((value3 + value5), 0u, U32(load<U8>((value3 + value7), 0u)));
        ++value3;
        ++value4;
        word0 = value4;
    } while (word0 != arg3);
done17:;
    value7 = 0u;
    value4 = 0u;
    value3 = load<U32>(arg2, 0);
    arg3 = load<U32>(value3, 40);
    if (arg3) {
        value4 = browserhooks421((arg1 + 256u), arg3);
        value3 = load<U32>(arg2, 0);
    }
    arg3 = load<U32>(value3, 48);
    if (arg3) {
        word1 = load<U32>(arg1, 384) >> 1;
        value7 = load<U32>(arg1, 380);
        if (S32(arg3) <= S32((word1 - value7))) {
            value5 = load<U32>(arg1, 376);
            goto done34;
        }
        if (S32((1073741823u - value7)) < S32(arg3)) goto done5;
        value3 = arg3 + value7;
        word0 = value3;
        if (S32(word0) >= 1073741824) goto done3;
        value8 = 1u;
        if (S32(value3) > 0) {
            value15 = F64(S32(value3)) * 1.5;
            magnitude2 = __builtin_fabs(value15);
            if (magnitude2 < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value15);
                goto done38;
            }
            wide0 = 9223372036854775808ull;
        done38:;
            word0 = U32(S64(wide0) < S64(1073741815ull)) ? ((U32(wide0) + 7u) & 4294967288u) : 1073741823u;
            goto done37;
        }
        word0 = value3;
    done37:;
        value5 = word0 << 2;
        if (!value5) {
            value5 = 0u;
            goto done36;
        }
        value3 = U32(value5 > 32768u) ? 4095u : 7u;
        word1 = value3;
        value3 = value3 ^ 4294967295u;
        value3 = U32(value3 < value5) ? value5 : ((word1 + value5) & value3);
        value5 = allocblock(value3);
        if ((value5 ? 0u : value3)) goto done4;
        if (!value5) goto done2;
        value8 = (value3 >> 1) | 1u;
        value7 = load<U32>(arg1, 380);
    done36:;
        value3 = value7 << 2;
        if (value3) {
            word1 = load<U32>(arg1, 376);
            word0 = copymemory(value5, word1, value3);
        }
        if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done42;
        value3 = load<U32>(arg1, 376);
        word0 = value3;
        if (!word0) goto done42;
        freeblock(value3);
    done42:;
        store<U32>(arg1, 384, value8);
        store<U32>(arg1, 376, value5);
        value7 = load<U32>(arg1, 380);
        value3 = load<U32>(arg2, 0);
    done34:;
        store<U32>(arg1, 380, (arg3 + value7));
        value7 = value5 + (value7 << 2);
    }
    arg3 = load<U32>(value3, 40);
    value5 = load<U32>(value3, 36);
    value3 = load<U32>(4611596u, 0);
    word0 = value3;
    if (word0 & 128u) {
        value3 = recordreaders552(4611560u);
        store<U32>(4611596u, 0, value3);
    }
    word0 = 4611560u;
    word1 = value4;
    word2 = value5;
    word3 = arg3;
    word4 = load<U32>((((value3 & 15u) << 2) + 4559888u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    arg2 = load<U32>(arg2, 0);
    arg3 = load<U32>(arg2, 48);
    if (!arg3) goto done7;
    word1 = load<U32>(arg2, 44);
    word0 = copymemory(value7, word1, (arg3 << 2));
    goto done7;
done10:;
    if (value4 & 128u) {
        value4 = recordreaders552(4611560u);
        store<U32>(4611596u, 0, value4);
    }
    value3 = load<U32>(value8, 52);
    value9 = load<U32>(value8, 44);
    value7 = load<U32>(value8, 36);
    if (load<U8>(6563216u, 0)) {
        arg2 = load<U32>(6563212u, 0);
        goto done45;
    }
    store<U8>(frame, 48, 0u);
    store<U64>(frame, 16, load<U64>(frame, 40));
    store<U32>(frame, 24, load<U32>(frame, 48));
    store<U8>(frame, 32, 0u);
    store<U64>(frame, 8, load<U64>(frame, 32));
    owners541((frame + 64u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    arg2 = load<U32>(frame, 64);
    store<U32>(6563212u, 0, arg2);
done45:;
    if (arg2 == value8) goto done7;
    value11 = value3 + value10;
    value8 = load<U32>((((value4 & 15u) << 2) + 4559888u), 0u);
    value5 = arg1 + 256u;
    arg2 = arg1 + 300u;
    value4 = 1u;
repeat47:;
    switch (U32(load<U8>(value3, 0))) {
        case 0: goto done54;
        case 1: goto done53;
        case 2: goto done52;
        case 3: goto done51;
        case 4: goto done50;
        case 5: goto done49;
        default: goto done6;
    }
done54:;
    word0 = 4611560u;
    word1 = frame + 32u;
    word2 = value7;
    word3 = 1u;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(value8)(word0, word1, word2, word3);
    value10 = load<U32>(arg1, 304);
    if (!U32(U32(arg3 == 1u) & value4)) goto done55;
    if (!value10) goto done55;
    recordwriters387(arg1);
    value4 = load<U32>(arg1, 260);
    word0 = value4;
    if (!word0) goto done56;
    if (S32(value4) <= 0) goto done6;
    value4 = (load<U32>(value5, 0) + (value4 << 3)) - 8u;
    real0 = load<F32>(value4, 0);
    if (real0 != load<F32>(frame, 32)) goto done56;
    real0 = load<F32>(value4, 4);
    if (real0 == load<F32>(frame, 36)) goto done48;
done56:;
    store<U64>(frame, 64, load<U64>(frame, 32));
    recordwriters387(arg1);
    browserhooks395(value5, (frame + 64u));
    store<U8>(frame, 79, 1u);
    browserhooks380(arg2, (frame + 79u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done48;
done55:;
    value12 = load<U64>(frame, 32);
    store<U64>(frame, 64, value12);
    if (!value10) goto done57;
    word0 = (value10 + load<U32>(arg2, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done57;
    value4 = load<U32>(arg1, 260);
    word0 = value4;
    if (!word0) goto done6;
    store<U64>(((load<U32>(value5, 0) + (value4 << 3)) - 8u), 0u, value12);
    goto done48;
done57:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value5, (frame + 64u));
    store<U8>(frame, 79, 0u);
    browserhooks380(arg2, (frame + 79u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    goto done48;
done53:;
    word0 = 4611560u;
    word1 = frame + 32u;
    word2 = value7;
    word3 = 1u;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(value8)(word0, word1, word2, word3);
    store<U64>(frame, 64, load<U64>(frame, 32));
    recordwriters387(arg1);
    browserhooks395(value5, (frame + 64u));
    store<U8>(frame, 79, 1u);
    browserhooks380(arg2, (frame + 79u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done48;
done52:;
    word0 = 4611560u;
    word1 = frame + 32u;
    word2 = value7;
    word3 = 2u;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(value8)(word0, word1, word2, word3);
    value12 = load<U64>(frame, 32);
    value13 = load<U64>(frame, 40);
    recordwriters387(arg1);
    value4 = browserhooks421(value5, 2u);
    store<U64>(value4, 8, value13);
    store<U64>(value4, 0, value12);
    store<U8>(frame, 64, 2u);
    browserhooks380(arg2, (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done48;
done51:;
    word0 = 4611560u;
    word1 = frame + 32u;
    word2 = value7;
    word3 = 2u;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(value8)(word0, word1, word2, word3);
    wide1 = load<U64>(frame, 32);
    wide2 = load<U64>(frame, 40);
    real3 = load<F32>(value9, 0);
    word0 = browserhooks642(arg1, wide1, wide2, real3);
    goto done48;
done50:;
    word0 = 4611560u;
    word1 = frame + 32u;
    word2 = value7;
    word3 = 3u;
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(value8)(word0, word1, word2, word3);
    value12 = load<U64>(frame, 32);
    value13 = load<U64>(frame, 40);
    value14 = load<U64>(frame, 48);
    recordwriters387(arg1);
    value4 = browserhooks421(value5, 3u);
    store<U64>(value4, 16, value14);
    store<U64>(value4, 8, value13);
    store<U64>(value4, 0, value12);
    store<U8>(frame, 64, 4u);
    browserhooks380(arg2, (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
    goto done48;
done49:;
    value4 = load<U32>(arg1, 304);
    word0 = value4;
    if (!word0) goto done48;
    word0 = (value4 + load<U32>(arg2, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done48;
    recordwriters387(arg1);
    store<U8>(frame, 64, 5u);
    browserhooks380(arg2, (frame + 64u));
done48:;
    value4 = 1u;
    switch (U32(load<U8>(value3, 0))) {
        case 0: goto done61;
        case 1: goto done61;
        case 2: goto done62;
        case 3: goto done60;
        case 4: goto done64;
        case 5: goto done63;
        default: goto done6;
    }
done64:;
    value4 = 3u;
    goto done61;
done63:;
    value4 = 0u;
    goto done61;
done62:;
    value4 = 2u;
done61:;
    word0 = value7 + (value4 << 3);
    goto done59;
done60:;
    value9 = value9 + 4u;
    word0 = value7 + 16u;
done59:;
    value7 = word0;
    value4 = 0u;
    ++value3;
    word0 = value3;
    if (word0 != value11) goto repeat47;
done7:;
    clientmem::popframe(frame, 80);
    return arg1;
done6:;
    __builtin_trap();
done5:;
    recordwriters593();
    __builtin_trap();
done4:;
    abortapp();
    __builtin_trap();
done3:;
    recordwriters1172();
    __builtin_trap();
done2:;
    recordwriters572();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 938
void browserhooks938(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 frame = 0, scratch10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0, word1;
    U32 word2, word3, word4, word5;
    F64 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F64 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F64 value37 = 0, decimal0, decimal1, decimal2, decimal3, decimal4;
    F64 magnitude;
    F64 decimal5;
    U64 wide1;
    frame = clientmem::pushframe(1088);
    store<U8>(arg3, 454, 0u);
    store<U8>(arg3, 456, 1u);
    store<U32>(arg3, 448, 0u);
    value4 = load<U32>(arg1, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 60);
    store<U8>(arg3, 455, (reinterpret_cast<U32(*)(U32)>(word2)(value4) + 4u));
    value7 = load<U32>(arg1, 1044);
    value3 = load<U32>(arg2, 1044);
    value4 = indirect1817(arg1, value7, arg2, value3, (frame + 1084u));
    word0 = value4;
    if (!word0) goto done2;
    if (value4 != 2u) goto done3;
    if (load<U32>(frame, 1084) != 2u) goto done3;
    word0 = indirect1814(arg1, arg2, arg3);
    goto done2;
done3:;
    value20 = arg1 + 1028u;
    value5 = load<U32>((arg1 + 1032u), 0u);
    value6 = (0u - value5) & 3u;
    word0 = value6;
    if ((word0 | 8u) > ((load<U32>((arg1 + 1036u), 0u)) - value5)) {
        browserhooks491(value20, 8u, 4u);
        value5 = load<U32>(arg1, 1032);
        value6 = (0u - value5) & 3u;
    }
    value4 = value5 + value6;
    store<U32>(arg1, 1032, (value4 + 8u));
    store<U32>(value4, 0, value3);
    store<U32>(value4, 4, load<U32>(value7, 72));
    store<U32>(value7, 72, value4);
    value23 = arg2 + 1028u;
    value5 = load<U32>((arg2 + 1032u), 0u);
    value6 = (0u - value5) & 3u;
    word0 = value6;
    if ((word0 | 8u) > ((load<U32>((arg2 + 1036u), 0u)) - value5)) {
        browserhooks491(value23, 8u, 4u);
        value5 = load<U32>(arg2, 1032);
        value6 = (0u - value5) & 3u;
    }
    value16 = arg2 + 1044u;
    value14 = arg1 + 1044u;
    value4 = value5 + value6;
    store<U32>(arg2, 1032, (value4 + 8u));
    store<U32>(value4, 0, value7);
    store<U32>(value4, 4, load<U32>(value3, 72));
    store<U32>(value3, 72, value4);
    value11 = frame + 136u;
    value18 = frame + 56u;
    value12 = load<U32>(arg1, 1044);
    value21 = 8u;
repeat6:;
    value3 = load<U32>(value12, 80);
    word0 = value3;
    if (!word0) goto done8;
    value4 = U32(U32(load<U8>(value12, 144)) != 0u);
    value5 = 10000u;
    do {
        --value5;
        word0 = value5;
        if (!word0) {
            store<U8>(arg1, 1062, 1u);
            goto done2;
        }
        value6 = load<U8>(value3, 144);
        word1 = value6;
        if (!(value4 & U32(!word1))) {
            if (value6 != (value4 & 1u)) goto done11;
            decimal0 = load<F64>(value12, 136);
            if (!U32(decimal0 < load<F64>(value3, 136))) goto done11;
        }
        value4 = U32(value6 != 0u);
        value12 = value3;
    done11:;
        value3 = load<U32>(value3, 80);
    } while (value3);
    if (value12) goto done8;
    if (load<U8>(arg1, 1062)) goto done2;
    goto done7;
done8:;
    value7 = load<U32>(value16, 0);
    value3 = load<U32>(value7, 80);
    if (value3) {
        value4 = U32(U32(load<U8>(value7, 144)) != 0u);
        value5 = 10000u;
        do {
            --value5;
            word0 = value5;
            if (!word0) {
                store<U8>(arg2, 1062, 1u);
                goto done2;
            }
            value6 = load<U8>(value3, 144);
            word1 = value6;
            if (!(value4 & U32(!word1))) {
                if (value6 != (value4 & 1u)) goto done20;
                decimal0 = load<F64>(value7, 136);
                if (!U32(decimal0 < load<F64>(value3, 136))) goto done20;
            }
            value4 = U32(value6 != 0u);
            value7 = value3;
        done20:;
            value3 = load<U32>(value3, 80);
        } while (value3);
        if (!value7) goto done16;
    }
    decimal0 = load<F64>(value12, 136);
    if (decimal0 > load<F64>(value7, 136)) goto done16;
    value4 = U32(load<U8>(value7, 144));
    if (!(load<U8>(value12, 144))) {
        if (!value4) goto done14;
    done16:;
        if (load<U8>(arg2, 1062)) goto done2;
        if (load<U8>(value12, 144)) goto done7;
        store<U16>(arg1, 1060, 0u);
        store<U16>(arg2, 1060, 0u);
        value3 = load<U32>(arg1, 1052);
        if (value3) {
            store<U32>(arg1, 1052, load<U32>(value3, 80));
            goto done22;
        }
        value4 = load<U32>(arg1, 0);
        value3 = load<U32>(arg1, 1032);
        value5 = (0u - value3) & 7u;
        word0 = value5;
        if ((word0 | 152u) > (load<U32>(arg1, 1036) - value3)) {
            browserhooks491(value20, 152u, 8u);
            value3 = load<U32>(arg1, 1032);
            value5 = (0u - value3) & 7u;
        }
        value3 = value3 + value5;
        store<U32>(arg1, 1032, (value3 + 152u));
        store<U8>(value3, 32, 0u);
        store<U64>(value3, 24, 13830554455654793216ull);
        store<U64>(value3, 16, 9221120237041090560ull);
        store<U8>((value3 + 64u), 0u, 0u);
        store<U64>(value3, 56, 13830554455654793216ull);
        store<U64>(value3, 8, 9221120237041090560ull);
        store<U64>(value3, 48, 9221120237041090560ull);
        store<U64>(value3, 40, 9221120237041090560ull);
        word3 = load<U32>(value4, 0);
        word3 = load<U32>(word3, 56);
        store<U32>(value3, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value4, value20));
    done22:;
        store<U8>(value3, 148, 0u);
        store<U8>(value3, 145, 0u);
        store<U32>(value3, 72, 0u);
        store<U32>(arg1, 1056, (load<U32>(arg1, 1056) + 1u));
        decimal2 = load<F64>(value12, 120);
        decimal2 = (decimal2 + load<F64>(value12, 128)) * 0.5;
        if (!recordwriters1352(value3, value12, decimal2, value20)) goto done7;
        if (!indirect1140(arg1, value12, arg2)) goto done2;
        if (!indirect1140(arg1, value3, arg2)) goto done2;
        goto done13;
    }
    if (value4) goto done7;
done14:;
    store<U16>(arg1, 1060, 0u);
    store<U16>(arg2, 1060, 0u);
    value3 = load<U32>(arg2, 1052);
    if (value3) {
        store<U32>(arg2, 1052, load<U32>(value3, 80));
        goto done25;
    }
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(arg2, 1032);
    value5 = (0u - value3) & 7u;
    word0 = value5;
    if ((word0 | 152u) > (load<U32>(arg2, 1036) - value3)) {
        browserhooks491(value23, 152u, 8u);
        value3 = load<U32>(arg2, 1032);
        value5 = (0u - value3) & 7u;
    }
    value3 = value3 + value5;
    store<U32>(arg2, 1032, (value3 + 152u));
    store<U8>(value3, 32, 0u);
    store<U64>(value3, 24, 13830554455654793216ull);
    store<U64>(value3, 16, 9221120237041090560ull);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 56, 13830554455654793216ull);
    store<U64>(value3, 8, 9221120237041090560ull);
    store<U64>(value3, 48, 9221120237041090560ull);
    store<U64>(value3, 40, 9221120237041090560ull);
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 56);
    store<U32>(value3, 0, reinterpret_cast<U32(*)(U32, U32)>(word3)(value4, value23));
done25:;
    store<U8>(value3, 148, 0u);
    store<U8>(value3, 145, 0u);
    store<U32>(value3, 72, 0u);
    store<U32>(arg2, 1056, (load<U32>(arg2, 1056) + 1u));
    decimal2 = load<F64>(value7, 120);
    decimal2 = (decimal2 + load<F64>(value7, 128)) * 0.5;
    if (!recordwriters1352(value3, value7, decimal2, value23)) goto done7;
    if (!indirect1140(arg2, value7, arg1)) goto done2;
    if (!indirect1140(arg2, value3, arg1)) goto done2;
done13:;
    if (S32(load<U32>(arg1, 1056)) < 9) goto done28;
    if (S32(load<U32>(arg2, 1056)) < 9) goto done28;
    value7 = load<U32>(value14, 0);
    if (value21 == 8u) {
        value5 = 100000u;
        value4 = value7;
        value3 = load<U32>(value4, 80);
        if (value3) {
            do {
                decimal2 = load<F64>(value3, 128);
                word2 = decimal2 > load<F64>(value4, 128);
                value4 = word2 ? value3 : value4;
                --value5;
                value3 = load<U32>(value3, 80);
            } while (value3);
        }
        value31 = load<F64>(value7, 120);
        value30 = load<F64>(value4, 128);
    }
    value3 = value7;
    word0 = value3;
    if (!word0) goto done2;
repeat33:;
    value6 = 1u;
    value5 = value3;
    value12 = load<U32>(value3, 80);
    word0 = value12;
    if (!word0) goto done34;
    do {
        value4 = value12;
        decimal0 = load<F64>(value4, 120);
        if (decimal0 > load<F64>(value5, 128)) {
            scratch10 = value4;
            value4 = value5;
            goto done35;
        }
        ++value6;
        value5 = value4;
        value12 = load<U32>(value5, 80);
    } while (value12);
    scratch10 = 0u;
done35:;
    if (!(S32(value6) >= 9)) goto branch38;
    indirect1351(arg1, arg2, value3, value4);
repeat40:;
    value5 = 0u;
    value7 = 0u;
    do {
        if (load<U8>(value3, 32)) {
            if (!U32(load<U8>((value3 + 64u), 0u))) goto done45;
            value5 = value5 ? value5 : value3;
            word0 = value3;
            goto done46;
        }
        if (!value5) {
            value5 = 0u;
            goto done48;
        }
        if (load<U8>(value3, 144)) goto done42;
    done48:;
        word0 = 0u;
    done46:;
        value7 = word0;
        if (value3 == value4) goto done43;
        value3 = load<U32>(value3, 80);
    } while (value3);
    goto done41;
done45:;
    if (value7) goto done42;
done43:;
    value7 = value4;
done42:;
    if (!value5) goto done41;
    if (!value7) goto done41;
    value32 = load<F64>(value5, 24);
    value13 = load<U32>(value5, 76);
    value3 = load<U32>(value5, 72);
    word0 = value3;
    if (!word0) {
        value6 = 0u;
        goto done50;
    }
    do {
        value6 = load<U32>(value3, 0);
        decimal0 = load<F64>(value6, 120) - value32;
        if ((decimal0 * (load<F64>(value6, 128) - value32)) <= 0.0) goto done50;
        value3 = load<U32>(value3, 4);
    } while (value3);
    value6 = 0u;
done50:;
    value34 = load<F64>(value5, 56);
    if (!value13) goto done54;
    value33 = load<F64>(value5, 120);
    if (value33 != load<F64>(value13, 128)) goto done54;
    value25 = load<F64>(value13, 120);
    value3 = load<U32>(arg1, 0);
    value17 = 0u;
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 72, 13830554455654793216ull);
    store<U64>(frame, 64, 9221120237041090560ull);
    store<U8>(frame, 112, 0u);
    store<U64>(frame, 104, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 96, 9221120237041090560ull);
    store<U64>(frame, 88, 9221120237041090560ull);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 56);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, value20);
    store<F64>(frame, 176, value33);
    store<U32>(frame, 48, value3);
    word0 = frame;
    value3 = load<U32>(arg1, 0);
    word1 = value3;
    decimal2 = value33;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    value8 = load<U32>(arg2, 0);
    value26 = 0.0;
    decimal0 = value25;
    value25 = value33;
    value37 = decimal0 - value25;
    value29 = value37;
    decimal0 = value29;
repeat56:;
    value27 = value25;
    value12 = 0u;
repeat58:;
    value29 = value29 * 0.5;
    value28 = value27 + value29;
    store<F64>(frame, 168, value28);
    if (value28 != value28) goto done60;
    value27 = load<F64>(frame, 176);
    decimal0 = value27;
    if (decimal0 != value27) goto done60;
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    decimal1 = value28;
    decimal2 = value27;
    word3 = load<U32>(frame, 48);
    word4 = load<U32>(value3, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value3 = load<U32>(frame, 48);
    word0 = value3;
    word1 = value11;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 72, 13830554455654793216ull);
    store<U64>(frame, 64, 9221120237041090560ull);
    store<U8>(frame, 112, 0u);
    store<U64>(frame, 104, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 96, 9221120237041090560ull);
    store<U64>(frame, 88, 9221120237041090560ull);
    decimal1 = load<F64>(frame, 160);
    value28 = decimal1 - load<F64>(frame, 144);
    decimal2 = load<F64>(frame, 152);
    value27 = decimal2 - load<F64>(frame, 136);
    store<F64>(frame, 184, (U32(value27 < value28) ? value28 : value27));
    value3 = load<U32>(frame, 48);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 16);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    store<U8>(frame, 196, 0u);
    store<U8>(frame, 193, 0u);
    store<U8>(frame, 192, value3);
    goto done59;
done60:;
    value3 = U32(load<U8>(frame, 192));
done59:;
    if ((value3 & 255u)) goto done54;
    value3 = load<U32>(frame, 48);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 12);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!(values529(decimal0, decimal1, decimal2, decimal3))) {
        value29 = (value12 & 1u) ? (-value29) : value29;
        value3 = load<U32>(frame, 48);
        word3 = load<U32>(value3, 0);
        word3 = load<U32>(word3, 12);
        value3 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value3, 0u);
        store<U64>(frame, 8, load<U64>(value3, 8));
        store<U64>(frame, 0, load<U64>(value3, 0));
        word1 = load<U32>(arg1, 0);
        indirect604(value18, word1, load<F64>(frame, 168), frame, value8);
        if (load<U8>(frame, 80)) {
            value3 = load<U32>(value16, 0);
            value28 = load<F64>(frame, 72);
            do {
                decimal0 = load<F64>(value3, 120) - value28;
                if ((decimal0 * (load<F64>(value3, 128) - value28)) <= 0.0) goto done61;
                value3 = load<U32>(value3, 80);
            } while (value3);
        }
        value29 = -value29;
        value12 = 1u;
        value27 = load<F64>(frame, 168);
        goto repeat58;
    done61:;
        value27 = load<F64>(frame, 168);
        value35 = load<F64>(frame, 64);
        value36 = load<F64>(frame, 56);
        if (value37 < 0.0) {
            value3 = U32(value25 <= value27);
            value17 = 1u;
            value26 = value28;
            value25 = value27;
            if (!value3) goto repeat56;
            goto done55;
        }
        value3 = U32(value25 >= value27);
        value17 = 1u;
        value26 = value28;
        value25 = value27;
        if (!value3) goto repeat56;
        goto done55;
    }
    if (!(value17 & 1u)) goto done54;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value29 = 0.0;
    value27 = 0.0;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) {
        value3 = load<U32>(arg1, 0);
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 72);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 8);
        value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
        decimal2 = load<F64>(frame, 0);
        decimal3 = load<F64>(frame, 8);
        decimal4 = load<F64>(value3, 0);
        decimal5 = load<F64>(value3, 8);
        word2 = values529(decimal2, decimal3, decimal4, decimal5);
        value27 = word2 ? 1.0 : value25;
    }
    word4 = load<U32>(value8, 0);
    word4 = load<U32>(word4, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value8, 0u);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(value36, value35, decimal2, decimal3)) {
        value29 = 1.0;
        value3 = load<U32>(arg2, 0);
        word4 = load<U32>(value3, 0);
        word4 = load<U32>(word4, 72);
        word3 = reinterpret_cast<U32(*)(U32)>(word4)(value3);
        word4 = load<U32>(value3, 0);
        word4 = load<U32>(word4, 8);
        value3 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value3, word3);
        decimal2 = load<F64>(value3, 0);
        decimal3 = load<F64>(value3, 8);
        if (!values529(value36, value35, decimal2, decimal3)) goto done66;
    }
    value26 = value29;
done66:;
    if (!U32(load<F64>(value13, 120) < value27)) goto done54;
    if (!U32(value27 < value33)) goto done54;
    value3 = load<U32>(value13, 72);
    word0 = value3;
    if (!word0) goto done54;
    do {
        value8 = load<U32>(value3, 0);
        decimal0 = load<F64>(value8, 120) - value26;
        if (!(!U32((decimal0 * (load<F64>(value8, 128) - value26)) <= 0.0))) goto branch69;
        value3 = load<U32>(value3, 4);
    } while (value3);
    goto done54;
branch69:;
    value5 = indirect1818(arg1, value13, value27);
    word0 = value5;
    if (!load<U8>(word0, 32)) {
        store<U64>(value5, 24, 13830554455654793216ull);
    }
    store<U8>(value5, 32, 1u);
    if (!U32(load<U8>((value5 + 64u), 0u))) {
        store<U64>(value5, 56, 13830554455654793216ull);
    }
    store<U8>(value5, 64, 1u);
    if (!U32(load<U8>((value13 + 64u), 0u))) {
        store<U64>(value13, 56, 13830554455654793216ull);
    }
    store<U8>(value13, 64, 1u);
    if (!U32(load<F64>(value8, 120) < value26)) {
        value6 = value8;
        goto done53;
    }
    if (!U32(value26 < load<F64>(value8, 128))) {
        value6 = value8;
        goto done53;
    }
    value6 = indirect1818(arg2, value8, value26);
    if (value32 < value34) {
        if (!U32(load<U8>((value8 + 64u), 0u))) {
            store<U64>(value8, 56, 13830554455654793216ull);
        }
        store<U8>(value8, 64, 1u);
        if (!load<U8>(value6, 32)) {
            store<U64>(value6, 24, 13830554455654793216ull);
        }
        store<U8>(value6, 32, 1u);
        value3 = value6 + 64u;
        word0 = value3;
        if (load<U8>(word0, 0)) goto done75;
        value13 = value6 + 56u;
        goto done76;
    }
    if (!load<U8>(value8, 32)) {
        store<U64>(value8, 24, 13830554455654793216ull);
    }
    store<U8>(value8, 32, 1u);
    if (!U32(load<U8>((value8 + 64u), 0u))) {
        store<U64>(value8, 56, 13830554455654793216ull);
    }
    store<U8>(value8, 64, 1u);
    value3 = value6 + 32u;
    word0 = value3;
    if (load<U8>(word0, 0)) {
        value6 = value8;
        goto done75;
    }
    value13 = value6 + 24u;
    value6 = value8;
done76:;
    store<U64>(value13, 0, 13830554455654793216ull);
done75:;
    store<U8>(value3, 0, 1u);
    goto done53;
done55:;
    value6 = 0u;
done54:;
    if (!value6) goto done2;
done53:;
    value3 = load<U32>(value7, 72);
    word0 = value3;
    if (!word0) {
        value12 = 0u;
        goto done83;
    }
    value25 = load<F64>(value7, 56);
    do {
        value12 = load<U32>(value3, 0);
        decimal0 = load<F64>(value12, 120) - value25;
        if ((decimal0 * (load<F64>(value12, 128) - value25)) <= 0.0) goto done83;
        value3 = load<U32>(value3, 4);
    } while (value3);
    value12 = 0u;
done83:;
    value24 = value32 < value34;
    value15 = value24 ? value6 : value12;
    if (!value15) goto done41;
    value19 = value24 ? value12 : value6;
    if (!value19) goto done41;
    word2 = load<U32>(value7, 80);
    value17 = recordwriters1141(arg1, value5, word2, value15);
    word2 = load<U32>(value19, 80);
    value13 = recordwriters1141(arg2, value15, word2, value5);
    if (value5 != value7) {
        value22 = load<U32>(value7, 80);
        value3 = load<U32>(value5, 80);
        word0 = value3;
        if (!word0) goto done87;
        if (value3 == value22) goto done87;
        value8 = load<U32>(arg1, 1052);
        value12 = load<U32>(arg1, 1056);
        do {
            value6 = load<U32>(value3, 80);
            if (S32(value12) > 0) {
                store<U32>(value3, 80, value8);
                store<U32>(arg1, 1052, value3);
                store<U8>(value3, 148, 1u);
                value8 = value3;
            }
            --value12;
            if (!value6) goto branch90;
            value3 = value6;
            word0 = value3;
        } while (word0 != value22);
    branch90:;
        store<U32>(arg1, 1056, value12);
    done87:;
        if (value22) {
            store<U32>(value22, 76, value5);
        }
        store<U32>(value5, 80, value22);
    }
    if (value15 != value19) {
        value19 = load<U32>(value19, 80);
        value3 = load<U32>(value15, 80);
        word0 = value3;
        if (!word0) goto done93;
        if (value3 == value19) goto done93;
        value8 = load<U32>(arg2, 1052);
        value12 = load<U32>(arg2, 1056);
        do {
            value6 = load<U32>(value3, 80);
            if (S32(value12) > 0) {
                store<U32>(value3, 80, value8);
                store<U32>(arg2, 1052, value3);
                store<U8>(value3, 148, 1u);
                value8 = value3;
            }
            --value12;
            if (!value6) goto branch96;
            value3 = value6;
            word0 = value3;
        } while (word0 != value19);
    branch96:;
        store<U32>(arg2, 1056, value12);
    done93:;
        if (value19) {
            store<U32>(value19, 76, value15);
        }
        store<U32>(value15, 80, value19);
    }
    value25 = load<F64>(value7, 128);
    store<F64>(value5, 128, value25);
    value3 = load<U32>(arg1, 0);
    store<U16>(value5, 146, 0u);
    value27 = load<F64>(value5, 120);
    decimal0 = value27;
    if (decimal0 != value27) goto done98;
    if (value25 != value25) goto done98;
    word0 = value3;
    decimal1 = value27;
    decimal2 = value25;
    word3 = load<U32>(value5, 0);
    word4 = load<U32>(value3, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value3 = load<U32>(value5, 0);
    word0 = value3;
    word1 = value5 + 88u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value5, 32, 0u);
    store<U64>(value5, 24, 13830554455654793216ull);
    store<U64>(value5, 16, 9221120237041090560ull);
    store<U8>((value5 + 64u), 0u, 0u);
    store<U64>(value5, 56, 13830554455654793216ull);
    store<U64>(value5, 8, 9221120237041090560ull);
    store<U64>(value5, 48, 9221120237041090560ull);
    store<U64>(value5, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value5, 112);
    value26 = decimal1 - load<F64>(value5, 96);
    decimal2 = load<F64>(value5, 104);
    value25 = decimal2 - load<F64>(value5, 88);
    store<F64>(value5, 136, (U32(value25 < value26) ? value26 : value25));
    value3 = load<U32>(value5, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 16);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    store<U8>(value5, 148, 0u);
    store<U8>(value5, 145, 0u);
    store<U8>(value5, 144, value3);
    value27 = load<F64>(value5, 120);
    value3 = load<U32>(arg1, 0);
done98:;
    word1 = value3;
    value3 = load<U32>(value5, 0);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 12);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value3, 0u);
    indirect604((value5 + 8u), word1, value27, word3, load<U32>(arg2, 0));
    word1 = load<U32>(arg1, 0);
    decimal2 = load<F64>(value5, 128);
    value3 = load<U32>(value5, 0);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value3);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 12);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value3, word4);
    indirect604((value5 + 40u), word1, decimal2, word3, load<U32>(arg2, 0));
    value27 = load<F64>(value5, 24);
    decimal1 = value27;
    if (!U32(((0.0 - decimal1) * (1.0 - value27)) <= 0.0)) goto done99;
    value25 = load<F64>(value5, 56);
    decimal1 = value25;
    if (!U32(((0.0 - decimal1) * (1.0 - value25)) <= 0.0)) goto done99;
    value26 = value24 ? value25 : value27;
    store<F64>(value15, 128, value26);
    value25 = value24 ? value27 : value25;
    store<F64>(value15, 120, value25);
    value3 = load<U32>(arg2, 0);
    store<U16>(value15, 146, 0u);
    if (value25 != value25) goto done99;
    if (value26 != value26) goto done99;
    word0 = value3;
    decimal1 = value25;
    decimal2 = value26;
    word3 = load<U32>(value15, 0);
    word4 = load<U32>(value3, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value3 = load<U32>(value15, 0);
    word0 = value3;
    word1 = value15 + 88u;
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value15, 32, 0u);
    store<U64>(value15, 24, 13830554455654793216ull);
    store<U64>(value15, 16, 9221120237041090560ull);
    store<U8>((value15 + 64u), 0u, 0u);
    store<U64>(value15, 56, 13830554455654793216ull);
    store<U64>(value15, 8, 9221120237041090560ull);
    store<U64>(value15, 48, 9221120237041090560ull);
    store<U64>(value15, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value15, 112);
    value26 = decimal1 - load<F64>(value15, 96);
    decimal2 = load<F64>(value15, 104);
    value25 = decimal2 - load<F64>(value15, 88);
    store<F64>(value15, 136, (U32(value25 < value26) ? value26 : value25));
    value3 = load<U32>(value15, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 16);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    store<U8>(value15, 148, 0u);
    store<U8>(value15, 145, 0u);
    store<U8>(value15, 144, value3);
done99:;
    value3 = load<U32>(value5, 80);
    value6 = load<U32>(value5, 76);
    if (value6) {
        store<U32>(value6, 80, value3);
        if (!value3) goto done100;
        store<U32>(value3, 76, value6);
        decimal0 = load<F64>(value3, 120);
        if (decimal0 > load<F64>(value3, 128)) goto done2;
        goto done100;
    }
    store<U32>(value14, 0, value3);
    if (!value3) goto done100;
    store<U32>(value3, 76, 0u);
done100:;
    value25 = load<F64>(value5, 24);
    value6 = load<U32>(arg1, 1056);
    store<U32>(arg1, 1056, (value6 - 1u));
    if (((0.0 - value25) * (1.0 - value25)) <= 0.0) {
        store<U32>(value5, 80, load<U32>(arg1, 1048));
        store<U32>(arg1, 1048, value5);
        goto done102;
    }
    if (S32(value6) <= 0) goto done102;
    store<U32>(value5, 80, load<U32>(arg1, 1052));
    store<U32>(arg1, 1052, value5);
    store<U8>(value5, 148, 1u);
done102:;
    value6 = load<U32>(value15, 80);
    value5 = load<U32>(value15, 76);
    if (value5) {
        store<U32>(value5, 80, value6);
        if (!value6) goto done104;
        store<U32>(value6, 76, value5);
        decimal0 = load<F64>(value6, 120);
        if (decimal0 > load<F64>(value6, 128)) goto done2;
        goto done104;
    }
    store<U32>(value16, 0, value6);
    if (!value6) goto done104;
    store<U32>(value6, 76, 0u);
done104:;
    store<U32>(arg2, 1056, (load<U32>(arg2, 1056) - 1u));
    store<U32>(value15, 80, load<U32>(arg2, 1048));
    store<U32>(arg2, 1048, value15);
    if (!(value13 | value17)) goto done106;
    value5 = load<U32>(value14, 0);
    if (value5) {
        value7 = load<U32>(arg1, 1056);
        value13 = load<U32>(arg1, 1052);
        value12 = 1000u;
        do {
            value8 = load<U32>(value5, 80);
            if (!load<U32>(value5, 72)) {
                if (load<F64>(value5, 120) == 0.0) {
                    store<U8>(arg1, 1060, 1u);
                }
                if (load<F64>(value5, 128) == 1.0) {
                    store<U8>(arg1, 1061, 1u);
                }
                value6 = load<U32>(value5, 76);
                if (value6) {
                    store<U32>(value6, 80, value8);
                    if (!value8) goto done113;
                    store<U32>(value8, 76, value6);
                    decimal0 = load<F64>(value8, 120);
                    if (decimal0 > load<F64>(value8, 128)) goto done2;
                    goto done113;
                }
                store<U32>(value14, 0, value8);
                if (!value8) goto done113;
                store<U32>(value8, 76, 0u);
            done113:;
                value6 = value7 - 1u;
                store<U32>(arg1, 1056, value6);
                if (S32(value7) <= 0) goto done2;
                store<U32>(value5, 80, value13);
                store<U32>(arg1, 1052, value5);
                store<U8>(value5, 148, 1u);
                value7 = value6;
                value13 = value5;
                if (!value12) goto done2;
                goto done109;
            }
            if (S32(value12) <= 0) goto done2;
        done109:;
            --value12;
            value5 = value8;
        } while (value5);
    }
    value5 = load<U32>(value16, 0);
    word0 = value5;
    if (!word0) goto done106;
    value7 = load<U32>(arg2, 1056);
    value13 = load<U32>(arg2, 1052);
    value12 = 1000u;
    do {
        value8 = load<U32>(value5, 80);
        if (!load<U32>(value5, 72)) {
            if (load<F64>(value5, 120) == 0.0) {
                store<U8>(arg2, 1060, 1u);
            }
            if (load<F64>(value5, 128) == 1.0) {
                store<U8>(arg2, 1061, 1u);
            }
            value6 = load<U32>(value5, 76);
            if (value6) {
                store<U32>(value6, 80, value8);
                if (!value8) goto done120;
                store<U32>(value8, 76, value6);
                decimal0 = load<F64>(value8, 120);
                if (decimal0 > load<F64>(value8, 128)) goto done2;
                goto done120;
            }
            store<U32>(value16, 0, value8);
            if (!value8) goto done120;
            store<U32>(value8, 76, 0u);
        done120:;
            value6 = value7 - 1u;
            store<U32>(arg2, 1056, value6);
            if (S32(value7) <= 0) goto done2;
            store<U32>(value5, 80, value13);
            store<U32>(arg2, 1052, value5);
            store<U8>(value5, 148, 1u);
            value7 = value6;
            value13 = value5;
            if (!value12) goto done2;
            goto done116;
        }
        if (S32(value12) <= 0) goto done2;
    done116:;
        --value12;
        value5 = value8;
    } while (value5);
done106:;
    if (!value3) goto done41;
    value7 = load<U32>(value14, 0);
    if (load<U8>(value3, 148)) goto done39;
    if (!value7) goto done39;
    if (!load<U32>(value16, 0)) goto done41;
    if (!load<U8>(value4, 148)) goto repeat40;
done41:;
    value7 = load<U32>(value14, 0);
done39:;
    if (!value7) {
        --value21;
        goto done32;
    }
    if (!load<U32>(value16, 0)) goto done34;
    if (!scratch10) goto done34;
    if (load<U8>(scratch10, 148)) goto done34;
branch38:;
    value3 = scratch10;
    if (value3) goto repeat33;
done34:;
    --value21;
    if (value21) goto done32;
    if (!value7) goto done32;
    if (!load<U32>(value16, 0)) goto done32;
    scratch10 = load<U32>(arg1, 1044);
    value4 = scratch10;
    word0 = value4;
    value6 = load<U32>(scratch10, 80);
    word0 = value6;
    if (!word0) goto done123;
    value8 = 100000u;
    value4 = scratch10;
    do {
        decimal2 = load<F64>(value6, 128);
        word2 = decimal2 > load<F64>(value4, 128);
        value4 = word2 ? value6 : value4;
        value3 = load<U32>(value6, 80);
        word0 = value3;
        if (!word0) goto done123;
        value8 = value8 - 2u;
        word0 = value8;
        if (!word0) {
            value4 = 0u;
            goto done123;
        }
        decimal2 = load<F64>(value3, 128);
        word2 = decimal2 > load<F64>(value4, 128);
        value4 = word2 ? value3 : value4;
        value6 = load<U32>(value3, 80);
    } while (value6);
done123:;
    value7 = load<U32>(arg2, 1044);
    value6 = value7;
    word0 = value6;
    value8 = load<U32>(value7, 80);
    word0 = value8;
    if (!word0) goto done127;
    value3 = 100000u;
    value6 = value7;
    do {
        decimal2 = load<F64>(value8, 128);
        word2 = decimal2 > load<F64>(value6, 128);
        value6 = word2 ? value8 : value6;
        value5 = load<U32>(value8, 80);
        word0 = value5;
        if (!word0) goto done127;
        value3 = value3 - 2u;
        word0 = value3;
        if (!word0) goto done126;
        decimal2 = load<F64>(value5, 128);
        word2 = decimal2 > load<F64>(value6, 128);
        value6 = word2 ? value5 : value6;
        value8 = load<U32>(value5, 80);
    } while (value8);
done127:;
    if (!value4) goto done126;
    if (!value6) goto done126;
    word2 = load<U32>(value4, 80);
    value12 = recordwriters1141(arg1, scratch10, word2, value7);
    word2 = load<U32>(value6, 80);
    value13 = recordwriters1141(arg2, value7, word2, scratch10);
    if (value4 != scratch10) {
        value17 = load<U32>(value4, 80);
        value4 = load<U32>(scratch10, 80);
        word0 = value4;
        if (!word0) goto done130;
        if (value4 == value17) goto done130;
        value8 = load<U32>(arg1, 1052);
        value3 = load<U32>(arg1, 1056);
        do {
            value5 = load<U32>(value4, 80);
            if (S32(value3) > 0) {
                store<U32>(value4, 80, value8);
                store<U32>(arg1, 1052, value4);
                store<U8>(value4, 148, 1u);
                value8 = value4;
            }
            --value3;
            if (!value5) goto branch133;
            value4 = value5;
            word0 = value4;
        } while (word0 != value17);
    branch133:;
        store<U32>(arg1, 1056, value3);
    done130:;
        if (value17) {
            store<U32>(value17, 76, scratch10);
        }
        store<U32>(scratch10, 80, value17);
    }
    if (value6 != value7) {
        value6 = load<U32>(value6, 80);
        value4 = load<U32>(value7, 80);
        word0 = value4;
        if (!word0) goto done136;
        if (value4 == value6) goto done136;
        value3 = load<U32>(arg2, 1052);
        value8 = load<U32>(arg2, 1056);
        do {
            value5 = load<U32>(value4, 80);
            if (S32(value8) > 0) {
                store<U32>(value4, 80, value3);
                store<U32>(arg2, 1052, value4);
                store<U8>(value4, 148, 1u);
                value3 = value4;
            }
            --value8;
            if (!value5) goto branch139;
            value4 = value5;
            word0 = value4;
        } while (word0 != value6);
    branch139:;
        store<U32>(arg2, 1056, value8);
    done136:;
        if (value6) {
            store<U32>(value6, 76, value7);
        }
        store<U32>(value7, 80, value6);
    }
    store<F64>(scratch10, 128, value30);
    store<F64>(scratch10, 120, value31);
    value4 = load<U32>(arg1, 0);
    store<U16>(scratch10, 146, 0u);
    if (!U32(U32(value31 != value31) | U32(value30 != value30))) {
        word0 = value4;
        decimal1 = value31;
        decimal2 = value30;
        word3 = load<U32>(scratch10, 0);
        word4 = load<U32>(value4, 0);
        word4 = load<U32>(word4, 84);
        reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
        value4 = load<U32>(scratch10, 0);
        word0 = value4;
        word1 = scratch10 + 88u;
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 80);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U8>(scratch10, 32, 0u);
        store<U64>(scratch10, 24, 13830554455654793216ull);
        store<U64>(scratch10, 16, 9221120237041090560ull);
        store<U8>((scratch10 + 64u), 0u, 0u);
        store<U64>(scratch10, 56, 13830554455654793216ull);
        store<U64>(scratch10, 8, 9221120237041090560ull);
        store<U64>(scratch10, 48, 9221120237041090560ull);
        store<U64>(scratch10, 40, 9221120237041090560ull);
        decimal1 = load<F64>(scratch10, 112);
        value26 = decimal1 - load<F64>(scratch10, 96);
        decimal2 = load<F64>(scratch10, 104);
        value25 = decimal2 - load<F64>(scratch10, 88);
        store<F64>(scratch10, 136, (U32(value25 < value26) ? value26 : value25));
        value4 = load<U32>(scratch10, 0);
        word1 = load<U32>(value4, 0);
        word1 = load<U32>(word1, 16);
        value4 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
        store<U8>(scratch10, 148, 0u);
        store<U8>(scratch10, 145, 0u);
        store<U8>(scratch10, 144, value4);
        value4 = load<U32>(arg1, 0);
    }
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, 0u);
    indirect604((scratch10 + 8u), value4, value31, word3, load<U32>(arg2, 0));
    value4 = load<U32>(arg1, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value4);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, word4);
    indirect604((scratch10 + 40u), value4, value30, word3, load<U32>(arg2, 0));
    value28 = load<F64>(scratch10, 56);
    value26 = U32(value28 == -1.0) ? 1.0 : (U32(value28 < 1.0) ? value28 : 1.0);
    value27 = load<F64>(scratch10, 24);
    value25 = U32(value27 == -1.0) ? 0.0 : (U32(value27 > 0.0) ? value27 : 0.0);
    value4 = value27 < value28;
    value27 = value4 ? value26 : value25;
    store<F64>(value7, 128, value27);
    value25 = value4 ? value25 : value26;
    store<F64>(value7, 120, value25);
    value4 = load<U32>(arg2, 0);
    store<U16>(value7, 146, 0u);
    if (value25 != value25) goto done142;
    if (value27 != value27) goto done142;
    word0 = value4;
    decimal1 = value25;
    decimal2 = value27;
    word3 = load<U32>(value7, 0);
    word4 = load<U32>(value4, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value4 = load<U32>(value7, 0);
    word0 = value4;
    word1 = value7 + 88u;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value7, 32, 0u);
    store<U64>(value7, 24, 13830554455654793216ull);
    store<U64>(value7, 16, 9221120237041090560ull);
    store<U8>((value7 + 64u), 0u, 0u);
    store<U64>(value7, 56, 13830554455654793216ull);
    store<U64>(value7, 8, 9221120237041090560ull);
    store<U64>(value7, 48, 9221120237041090560ull);
    store<U64>(value7, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value7, 112);
    value26 = decimal1 - load<F64>(value7, 96);
    decimal2 = load<F64>(value7, 104);
    value25 = decimal2 - load<F64>(value7, 88);
    store<F64>(value7, 136, (U32(value25 < value26) ? value26 : value25));
    value4 = load<U32>(value7, 0);
    word1 = load<U32>(value4, 0);
    word1 = load<U32>(word1, 16);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
    store<U8>(value7, 148, 0u);
    store<U8>(value7, 145, 0u);
    store<U8>(value7, 144, value4);
done142:;
    value3 = load<U32>(scratch10, 80);
    value4 = load<U32>(scratch10, 76);
    if (value4) {
        store<U32>(value4, 80, value3);
        if (!value3) goto done144;
        store<U32>(value3, 76, value4);
        decimal0 = load<F64>(value3, 120);
        if (!U32(decimal0 > load<F64>(value3, 128))) goto done144;
        goto done143;
    }
    store<U32>(arg1, 1044, value3);
    if (!value3) goto done144;
    store<U32>(value3, 76, 0u);
done144:;
    value25 = load<F64>(scratch10, 24);
    value4 = load<U32>(arg1, 1056);
    store<U32>(arg1, 1056, (value4 - 1u));
    if (((0.0 - value25) * (1.0 - value25)) <= 0.0) {
        store<U32>(scratch10, 80, load<U32>(arg1, 1048));
        store<U32>(arg1, 1048, scratch10);
        goto done143;
    }
    if (S32(value4) <= 0) goto done143;
    store<U32>(scratch10, 80, load<U32>(arg1, 1052));
    store<U32>(arg1, 1052, scratch10);
    store<U8>(scratch10, 148, 1u);
done143:;
    value4 = value12 | value13;
    value5 = load<U32>(value7, 80);
    value3 = load<U32>(value7, 76);
    if (value3) {
        store<U32>(value3, 80, value5);
        if (!value5) goto done148;
        store<U32>(value5, 76, value3);
        decimal0 = load<F64>(value5, 120);
        if (!U32(decimal0 > load<F64>(value5, 128))) goto done148;
        goto done147;
    }
    store<U32>(arg2, 1044, value5);
    if (!value5) goto done148;
    store<U32>(value5, 76, 0u);
done148:;
    store<U32>(arg2, 1056, (load<U32>(arg2, 1056) - 1u));
    store<U32>(value7, 80, load<U32>(arg2, 1048));
    store<U32>(arg2, 1048, value7);
done147:;
    if (!value4) goto done126;
    value4 = load<U32>(arg1, 1044);
    word0 = value4;
    if (!word0) goto done150;
    value5 = load<U32>(arg1, 1056);
    value3 = load<U32>(arg1, 1052);
    value8 = 1000u;
    do {
        value7 = load<U32>(value4, 80);
        if (!load<U32>(value4, 72)) {
            if (load<F64>(value4, 120) == 0.0) {
                store<U8>(arg1, 1060, 1u);
            }
            if (load<F64>(value4, 128) == 1.0) {
                store<U8>(arg1, 1061, 1u);
            }
            value6 = load<U32>(value4, 76);
            if (value6) {
                store<U32>(value6, 80, value7);
                if (!value7) goto done156;
                store<U32>(value7, 76, value6);
                decimal0 = load<F64>(value7, 120);
                if (!U32(decimal0 > load<F64>(value7, 128))) goto done156;
                goto done150;
            }
            store<U32>(arg1, 1044, value7);
            if (!value7) goto done156;
            store<U32>(value7, 76, 0u);
        done156:;
            value6 = value5 - 1u;
            store<U32>(arg1, 1056, value6);
            if (S32(value5) <= 0) goto done150;
            store<U32>(value4, 80, value3);
            store<U32>(arg1, 1052, value4);
            store<U8>(value4, 148, 1u);
            value5 = value6;
            value3 = value4;
            if (value8) goto done152;
            goto done150;
        }
        if (S32(value8) <= 0) goto done150;
    done152:;
        --value8;
        value4 = value7;
    } while (value4);
done150:;
    value4 = load<U32>(arg2, 1044);
    word0 = value4;
    if (!word0) goto done126;
    value5 = load<U32>(arg2, 1056);
    value3 = load<U32>(arg2, 1052);
    value8 = 1000u;
    do {
        value7 = load<U32>(value4, 80);
        if (!load<U32>(value4, 72)) {
            if (load<F64>(value4, 120) == 0.0) {
                store<U8>(arg2, 1060, 1u);
            }
            if (load<F64>(value4, 128) == 1.0) {
                store<U8>(arg2, 1061, 1u);
            }
            value6 = load<U32>(value4, 76);
            if (value6) {
                store<U32>(value6, 80, value7);
                if (!value7) goto done163;
                store<U32>(value7, 76, value6);
                decimal0 = load<F64>(value7, 120);
                if (!U32(decimal0 > load<F64>(value7, 128))) goto done163;
                goto done126;
            }
            store<U32>(arg2, 1044, value7);
            if (!value7) goto done163;
            store<U32>(value7, 76, 0u);
        done163:;
            value6 = value5 - 1u;
            store<U32>(arg2, 1056, value6);
            if (S32(value5) <= 0) goto done126;
            store<U32>(value4, 80, value3);
            store<U32>(arg2, 1052, value4);
            store<U8>(value4, 148, 1u);
            value5 = value6;
            value3 = value4;
            if (value8) goto done159;
            goto done126;
        }
        if (S32(value8) <= 0) goto done126;
    done159:;
        --value8;
        value4 = value7;
    } while (value4);
done126:;
done32:;
    if (S32(load<U32>(arg1, 1056)) < 9) goto done28;
    if (S32(load<U32>(arg2, 1056)) < 9) goto done28;
    value6 = load<U32>(value14, 0);
    word0 = value6;
    if (!word0) goto done2;
    value5 = 100000u;
    value3 = value6;
    value4 = load<U32>(value3, 80);
    word0 = value4;
    if (!word0) goto done165;
    do {
        decimal2 = load<F64>(value4, 128);
        word2 = decimal2 > load<F64>(value3, 128);
        value3 = word2 ? value4 : value3;
        value4 = load<U32>(value4, 80);
        word0 = value4;
        if (!word0) goto done165;
        value5 = value5 - 2u;
        word0 = value5;
        if (!word0) {
            value3 = 0u;
            goto done165;
        }
        decimal2 = load<F64>(value4, 128);
        word2 = decimal2 > load<F64>(value3, 128);
        value3 = word2 ? value4 : value3;
        value4 = load<U32>(value4, 80);
    } while (value4);
done165:;
    indirect1351(arg1, arg2, value6, value3);
    value6 = load<U32>(arg2, 1044);
    word0 = value6;
    if (!word0) goto done2;
    value5 = 100000u;
    value3 = value6;
    value4 = load<U32>(value3, 80);
    word0 = value4;
    if (!word0) goto done168;
    do {
        decimal2 = load<F64>(value4, 128);
        word2 = decimal2 > load<F64>(value3, 128);
        value3 = word2 ? value4 : value3;
        value4 = load<U32>(value4, 80);
        word0 = value4;
        if (!word0) goto done168;
        value5 = value5 - 2u;
        word0 = value5;
        if (!word0) {
            value3 = 0u;
            goto done168;
        }
        decimal2 = load<F64>(value4, 128);
        word2 = decimal2 > load<F64>(value3, 128);
        value3 = word2 ? value4 : value3;
        value4 = load<U32>(value4, 80);
    } while (value4);
done168:;
    indirect1351(arg2, arg1, value6, value3);
    value8 = load<U32>(arg1, 1044);
repeat171:;
    scratch10 = value8;
    value8 = load<U32>(scratch10, 80);
    if (load<F64>(scratch10, 24) < 0.0) goto done172;
    if (load<F64>(scratch10, 56) < 0.0) goto done172;
    value4 = load<U32>(scratch10, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 12);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, 0u);
    value28 = load<F64>(value4, 0);
    value27 = load<F64>(value4, 8);
    value26 = load<F64>(scratch10, 16);
    value25 = load<F64>(scratch10, 8);
    value4 = load<U32>(scratch10, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value4);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 12);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, word1);
    decimal1 = load<F64>(scratch10, 40);
    decimal0 = (value25 - value28) * (decimal1 - load<F64>(value4, 0));
    decimal2 = load<F64>(scratch10, 48);
    if ((decimal0 + ((value26 - value27) * (decimal2 - load<F64>(value4, 8)))) <= 0.0) goto done172;
    value17 = load<U32>(scratch10, 72);
    if (!value17) goto done172;
repeat173:;
    value6 = load<U32>(scratch10, 72);
    value4 = value17;
    value17 = load<U32>(value4, 4);
    value5 = load<U32>(value4, 0);
    word0 = 0u;
    if (!load<U8>(scratch10, 145)) goto done174;
    if (value6) {
        value28 = load<F64>(scratch10, 56);
        value27 = load<F64>(scratch10, 24);
        value7 = 0u;
        value4 = value6;
        value13 = 0u;
        do {
            value3 = load<U32>(value4, 0);
            word1 = value3;
            if (value5 != word1) {
                value26 = load<F64>(value3, 120);
                value25 = load<F64>(value3, 128);
                value13 = U32(value13 | U32(((value26 - value28) * (value25 - value28)) <= 0.0));
                value7 = U32(value7 | U32(((value26 - value27) * (value25 - value27)) <= 0.0));
            }
            value4 = load<U32>(value4, 4);
        } while (value4);
        word0 = 0u;
        if (((value7 & value13) & 1u)) goto done174;
    }
    store<U8>(scratch10, 32, 0u);
    store<U64>(scratch10, 24, 13830554455654793216ull);
    store<U8>(scratch10, 145, 0u);
    store<U64>(scratch10, 16, 9221120237041090560ull);
    store<U8>(scratch10, 64, 0u);
    store<U64>(scratch10, 56, 13830554455654793216ull);
    store<U64>(scratch10, 8, 9221120237041090560ull);
    store<U64>(scratch10, 48, 9221120237041090560ull);
    store<U64>(scratch10, 40, 9221120237041090560ull);
    word0 = 0u;
done174:;
    value4 = word0;
    do {
        value3 = value4;
        value4 = value6;
        word0 = value4;
        if (!word0) goto done178;
        value6 = load<U32>(value4, 4);
    } while (load<U32>(value4, 0) != value5);
    if (value3) {
        store<U32>(value3, 4, value6);
        goto done178;
    }
    store<U32>(scratch10, 72, value6);
    if (value6) goto done178;
    if (load<F64>(scratch10, 120) == 0.0) {
        store<U8>(arg1, 1060, 1u);
    }
    if (load<F64>(scratch10, 128) == 1.0) {
        store<U8>(arg1, 1061, 1u);
    }
    value3 = load<U32>(scratch10, 80);
    value4 = load<U32>(scratch10, 76);
    if (value4) {
        store<U32>(value4, 80, value3);
        if (!value3) goto done183;
        store<U32>(value3, 76, value4);
        decimal0 = load<F64>(value3, 120);
        if (!U32(decimal0 > load<F64>(value3, 128))) goto done183;
        goto done178;
    }
    store<U32>(value14, 0, value3);
    if (!value3) goto done183;
    store<U32>(value3, 76, 0u);
done183:;
    value4 = load<U32>(arg1, 1056);
    store<U32>(arg1, 1056, (value4 - 1u));
    if (S32(value4) <= 0) goto done178;
    store<U32>(scratch10, 80, load<U32>(arg1, 1052));
    store<U32>(arg1, 1052, scratch10);
    store<U8>(scratch10, 148, 1u);
done178:;
    value6 = load<U32>(value5, 72);
    word0 = 0u;
    if (!load<U8>(value5, 145)) goto done185;
    if (value6) {
        value28 = load<F64>(value5, 56);
        value27 = load<F64>(value5, 24);
        value7 = 0u;
        value4 = value6;
        value13 = 0u;
        do {
            value3 = load<U32>(value4, 0);
            word1 = value3;
            if (scratch10 != word1) {
                value26 = load<F64>(value3, 120);
                value25 = load<F64>(value3, 128);
                value13 = U32(value13 | U32(((value26 - value28) * (value25 - value28)) <= 0.0));
                value7 = U32(value7 | U32(((value26 - value27) * (value25 - value27)) <= 0.0));
            }
            value4 = load<U32>(value4, 4);
        } while (value4);
        word0 = 0u;
        if (((value7 & value13) & 1u)) goto done185;
    }
    store<U8>(value5, 145, 0u);
    store<U64>(value5, 8, 9221120237041090560ull);
    store<U64>(value5, 40, 9221120237041090560ull);
    store<U8>(value5, 32, 0u);
    store<U64>(value5, 24, 13830554455654793216ull);
    store<U64>(value5, 16, 9221120237041090560ull);
    store<U8>((value5 + 64u), 0u, 0u);
    store<U64>(value5, 56, 13830554455654793216ull);
    store<U64>(value5, 48, 9221120237041090560ull);
    word0 = 0u;
done185:;
    value4 = word0;
    do {
        value3 = value4;
        value4 = value6;
        word0 = value4;
        if (!word0) goto done189;
        value6 = load<U32>(value4, 4);
    } while (load<U32>(value4, 0) != scratch10);
    if (value3) {
        store<U32>(value3, 4, value6);
        goto done189;
    }
    store<U32>(value5, 72, value6);
    if (value6) goto done189;
    if (load<F64>(value5, 120) == 0.0) {
        store<U8>(arg2, 1060, 1u);
    }
    if (load<F64>(value5, 128) == 1.0) {
        store<U8>(arg2, 1061, 1u);
    }
    value3 = load<U32>(value5, 80);
    value4 = load<U32>(value5, 76);
    if (value4) {
        store<U32>(value4, 80, value3);
        if (!value3) goto done194;
        store<U32>(value3, 76, value4);
        decimal0 = load<F64>(value3, 120);
        if (!U32(decimal0 > load<F64>(value3, 128))) goto done194;
        goto done189;
    }
    store<U32>(value16, 0, value3);
    if (!value3) goto done194;
    store<U32>(value3, 76, 0u);
done194:;
    value4 = load<U32>(arg2, 1056);
    store<U32>(arg2, 1056, (value4 - 1u));
    if (S32(value4) <= 0) goto done189;
    store<U32>(value5, 80, load<U32>(arg2, 1052));
    store<U32>(arg2, 1052, value5);
    store<U8>(value5, 148, 1u);
done189:;
    if (!load<U8>(scratch10, 148)) goto done196;
    value5 = load<U32>(value16, 0);
    word0 = value5;
    if (!word0) goto done196;
    do {
        value4 = load<U32>(value5, 72);
        if (value4) {
            do {
                if (load<U32>(value4, 0) == scratch10) goto done2;
                value4 = load<U32>(value4, 4);
            } while (value4);
        }
        value5 = load<U32>(value5, 80);
    } while (value5);
done196:;
    if (value17) goto repeat173;
done172:;
    if (value8) goto repeat171;
    value4 = 0u;
    value3 = load<U32>(value14, 0);
    if (value3) {
        do {
            value4 = value4 + U32(load<U8>(value3, 144));
            value3 = load<U32>(value3, 80);
        } while (value3);
    }
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 60);
    if (S32(reinterpret_cast<U32(*)(U32)>(word1)(word0)) < S32(value4)) goto done7;
done28:;
    value12 = load<U32>(value14, 0);
    word0 = value12;
    if (!word0) goto done7;
    if (load<U32>(value16, 0)) goto repeat6;
done7:;
    value3 = load<U32>(arg1, 1048);
    if (value3) {
        if (load<U32>(value3, 80)) {
            value26 = 0.0;
            scratch10 = clientmem::pushframe(48);
        repeat204:;
            value7 = 0u;
            value5 = load<U32>(arg1, 1048);
            value4 = value5;
            word0 = value4;
            do {
                if (!value4) goto done205;
                value25 = load<F64>(value4, 120);
                decimal0 = value25;
                if (decimal0 < value26) goto done207;
                if (value7) {
                    if (load<F64>(value7, 128) < value25) goto done207;
                }
                value7 = value4;
            done207:;
                value4 = load<U32>(value4, 80);
            } while (value4);
            if (!value7) goto done205;
            value26 = load<F64>(value7, 128);
            value4 = 0u;
            value8 = 0u;
            value6 = 0u;
            do {
                value3 = value4;
                value4 = value5;
                value25 = load<F64>(value4, 120);
                decimal0 = value25;
                if (decimal0 < value26) goto done210;
                if (value8) {
                    if (load<F64>(value8, 120) < value25) goto done210;
                }
                value8 = value4;
                value6 = value3;
            done210:;
                value5 = load<U32>(value4, 80);
            } while (value5);
            if (!value8) goto repeat204;
            value3 = scratch10 + 32u;
            word0 = value3;
            value4 = load<U32>(arg1, 0);
            word1 = value4;
            value25 = (value26 + load<F64>(value8, 120)) * 0.5;
            decimal2 = value25;
            word3 = load<U32>(value4, 0);
            word3 = load<U32>(word3, 76);
            reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
            store<U8>(scratch10, 24, 0u);
            store<U64>(scratch10, 16, 13830554455654793216ull);
            store<U64>(scratch10, 8, 9221120237041090560ull);
            store<U64>(scratch10, 0, 9221120237041090560ull);
            word1 = load<U32>(arg1, 0);
            indirect604(scratch10, word1, value25, value3, load<U32>(arg2, 0));
            if (!load<U8>(scratch10, 24)) goto repeat204;
            store<F64>(value7, 128, load<F64>(value8, 128));
            store<U8>((value7 + 64u), 0u, U32(load<U8>((value8 + 64u), 0u)));
            store<U64>(value7, 56, load<U64>(value8, 56));
            store<U64>(value7, 48, load<U64>(value8, 48));
            store<U64>(value7, 40, load<U64>(value8, 40));
            value4 = load<U32>(value8, 80);
            if (value6) {
                store<U32>(value6, 80, value4);
                goto repeat204;
            }
            store<U32>(arg1, 1048, value4);
            goto repeat204;
        done205:;
            clientmem::popframe(scratch10, 48);
            value3 = load<U32>(arg1, 1048);
        }
        do {
            if (!value3) goto done2;
            if (!load<U8>(value3, 32)) goto done214;
            if (!U32(load<U8>((value3 + 64u), 0u))) goto done214;
            value26 = load<F64>(value3, 24);
            decimal0 = value26;
            if (decimal0 < 0.0) goto done2;
            value25 = load<F64>(value3, 120);
            value4 = load<U32>(value3, 0);
            word2 = load<U32>(value4, 0);
            word2 = load<U32>(word2, 12);
            value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, 0u);
            if (load<U8>(arg3, 457)) {
                word0 = recordwriters433(arg3, value26, value25, value4);
                goto done215;
            }
            word0 = recordwriters433(arg3, value25, value26, value4);
        done215:;
            value6 = word0;
            value5 = S32(word0) < 0;
            word0 = value5;
            if (!word0) {
                value4 = 1u << (value6 & 31);
                store<U16>(arg3, 448, (value4 | U32(load<U16>(arg3, 448))));
                store<U16>(arg3, 450, (U32(load<U16>(arg3, 450)) | value4));
            }
            value26 = load<F64>(value3, 56);
            value25 = load<F64>(value3, 128);
            value4 = load<U32>(value3, 0);
            word2 = load<U32>(value4, 0);
            word2 = load<U32>(word2, 72);
            word1 = reinterpret_cast<U32(*)(U32)>(word2)(value4);
            word2 = load<U32>(value4, 0);
            word2 = load<U32>(word2, 12);
            value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, word1);
            word0 = arg3;
            if (load<U8>(arg3, 457)) {
                word1 = recordwriters433(arg3, value26, value25, value4);
                goto done219;
            }
            word1 = recordwriters433(arg3, value25, value26, value4);
        done219:;
            value4 = word1;
            if (S32(word1) >= 0) {
                value4 = 1u << (value4 & 31);
                store<U16>(arg3, 448, (value4 | U32(load<U16>(arg3, 448))));
                word1 = U32(load<U16>(arg3, 450)) | value4;
                goto done218;
            }
            if (value5) goto done214;
            value4 = __builtin_rotateleft32(4294967294u, value6);
            store<U16>(arg3, 448, (value4 & U32(load<U16>(arg3, 448))));
            word1 = U32(load<U16>(arg3, 450)) & value4;
        done218:;
            store<U16>(word0, 450, word1);
        done214:;
            value3 = load<U32>(value3, 80);
        } while (value3);
    }
    value13 = indirect1814(arg1, arg2, arg3);
    scratch10 = value13 & 1u;
    if (!load<U8>(arg1, 1060)) goto done222;
    if (scratch10) goto done222;
    store<U8>(frame, 72, 0u);
    store<U64>(frame, 64, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 48, 9221120237041090560ull);
    value4 = load<U32>(arg1, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, 0u);
    indirect604((frame + 48u), value4, 0.0, word3, load<U32>(arg2, 0));
    if (!load<U8>(frame, 72)) goto done222;
    decimal2 = load<F64>(frame, 64);
    word0 = recordwriters433(arg3, 0.0, decimal2, (frame + 48u));
done222:;
    value8 = value13 & 2u;
    if (value8) goto done223;
    if (!load<U8>(arg1, 1061)) goto done223;
    store<U8>(frame, 72, 0u);
    store<U64>(frame, 64, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 48, 9221120237041090560ull);
    value4 = load<U32>(arg1, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value4);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, word4);
    indirect604((frame + 48u), value4, 1.0, word3, load<U32>(arg2, 0));
    if (!load<U8>(frame, 72)) goto done223;
    decimal2 = load<F64>(frame, 64);
    word0 = recordwriters433(arg3, 1.0, decimal2, (frame + 48u));
done223:;
    value7 = value13 & 4u;
    if (value7) goto done224;
    if (!load<U8>(arg2, 1060)) goto done224;
    store<U8>(frame, 72, 0u);
    store<U64>(frame, 64, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 48, 9221120237041090560ull);
    value4 = load<U32>(arg2, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, 0u);
    indirect604((frame + 48u), value4, 0.0, word3, load<U32>(arg1, 0));
    if (!load<U8>(frame, 72)) goto done224;
    decimal1 = load<F64>(frame, 64);
    word0 = recordwriters433(arg3, decimal1, 0.0, (frame + 48u));
done224:;
    if (value13 > 7u) goto done225;
    if (!load<U8>(arg2, 1061)) goto done225;
    store<U8>(frame, 72, 0u);
    store<U64>(frame, 64, 13830554455654793216ull);
    store<U64>(frame, 56, 9221120237041090560ull);
    store<U64>(frame, 48, 9221120237041090560ull);
    value4 = load<U32>(arg2, 0);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value4);
    word5 = load<U32>(value4, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value4, word4);
    indirect604((frame + 48u), value4, 1.0, word3, load<U32>(arg1, 0));
    if (!load<U8>(frame, 72)) goto done225;
    decimal1 = load<F64>(frame, 64);
    word0 = recordwriters433(arg3, decimal1, 1.0, (frame + 48u));
done225:;
    if (!load<U32>(value14, 0)) goto done2;
    if (!load<U32>(value16, 0)) goto done2;
    value4 = load<U32>(arg1, 1052);
    if (value4) {
        do {
            value6 = load<U32>(value4, 80);
            if (load<U8>(value4, 144)) {
                value3 = load<U32>(value14, 0);
                word0 = value3;
                if (!word0) {
                    value5 = value14;
                    goto done230;
                }
                value5 = value14;
                value25 = load<F64>(value4, 120);
                decimal0 = value25;
                if (!U32(decimal0 >= load<F64>(value3, 128))) goto done229;
                do {
                    value5 = value3 + 80u;
                    value3 = load<U32>(value3, 80);
                    word0 = value3;
                    if (!word0) goto done230;
                } while (value25 >= load<F64>(value3, 128));
                goto done229;
            done230:;
                value3 = 0u;
            done229:;
                store<U32>(value4, 80, value3);
                store<U32>(value5, 0, value4);
            }
            value4 = value6;
        } while (value4);
    }
    value4 = load<U32>(arg2, 1052);
    if (value4) {
        do {
            value6 = load<U32>(value4, 80);
            if (load<U8>(value4, 144)) {
                value3 = load<U32>(value16, 0);
                word0 = value3;
                if (!word0) {
                    value5 = value16;
                    goto done237;
                }
                value5 = value16;
                value25 = load<F64>(value4, 120);
                decimal0 = value25;
                if (!U32(decimal0 >= load<F64>(value3, 128))) goto done236;
                do {
                    value5 = value3 + 80u;
                    value3 = load<U32>(value3, 80);
                    word0 = value3;
                    if (!word0) goto done237;
                } while (value25 >= load<F64>(value3, 128));
                goto done236;
            done237:;
                value3 = 0u;
            done236:;
                store<U32>(value4, 80, value3);
                store<U32>(value5, 0, value4);
            }
            value4 = value6;
        } while (value4);
    }
    value4 = load<U32>(value14, 0);
    if (scratch10) goto done240;
    if (!U32(load<F64>(value4, 120) < 1.1920928955078125e-07)) goto done240;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(value4, 72);
    word0 = value3;
    if (!word0) goto done240;
    value25 = indirect1142(value3, value5);
    word0 = frame + 48u;
    value3 = load<U32>(arg2, 0);
    word1 = value3;
    decimal2 = value25;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    decimal0 = load<F64>(frame, 48);
    decimal1 = load<F64>(frame, 56);
    decimal2 = load<F64>(value5, 0);
    decimal3 = load<F64>(value5, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done240;
    word0 = recordwriters433(arg3, 0.0, value25, value5);
done240:;
    if (value7) goto done241;
    value5 = load<U32>(value16, 0);
    word0 = value5;
    if (!U32(load<F64>(word0, 120) < 1.1920928955078125e-07)) goto done241;
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(value5, 72);
    word0 = value3;
    if (!word0) goto done241;
    value25 = indirect1142(value3, value6);
    word0 = frame + 48u;
    value3 = load<U32>(arg1, 0);
    word1 = value3;
    decimal2 = value25;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    decimal0 = load<F64>(frame, 48);
    decimal1 = load<F64>(frame, 56);
    decimal2 = load<F64>(value6, 0);
    decimal3 = load<F64>(value6, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done241;
    word0 = recordwriters433(arg3, value25, 0.0, value6);
done241:;
    if (value8) goto done242;
    value3 = load<U32>(value14, 0);
    value5 = load<U32>(value3, 80);
    if (value5) {
        value6 = 100000u;
        do {
            decimal2 = load<F64>(value5, 128);
            word2 = decimal2 > load<F64>(value3, 128);
            value3 = word2 ? value5 : value3;
            value5 = load<U32>(value5, 80);
            word0 = value5;
            if (!word0) goto done245;
            value6 = value6 - 2u;
            word0 = value6;
            if (!word0) goto done2;
            decimal2 = load<F64>(value5, 128);
            word2 = decimal2 > load<F64>(value3, 128);
            value3 = word2 ? value5 : value3;
            value5 = load<U32>(value5, 80);
        } while (value5);
    done245:;
        if (!value3) goto done2;
    }
    if (!U32(load<F64>(value3, 128) > 0.9999998807907104)) goto done242;
    value5 = load<U32>(arg1, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 8);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    value3 = load<U32>(value3, 72);
    word0 = value3;
    if (!word0) goto done242;
    value25 = indirect1142(value3, value5);
    word0 = frame + 48u;
    value3 = load<U32>(arg2, 0);
    word1 = value3;
    decimal2 = value25;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    decimal0 = load<F64>(frame, 48);
    decimal1 = load<F64>(frame, 56);
    decimal2 = load<F64>(value5, 0);
    decimal3 = load<F64>(value5, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done242;
    word0 = recordwriters433(arg3, 1.0, value25, value5);
done242:;
    if (value13 > 7u) goto done246;
    value3 = load<U32>(value16, 0);
    value5 = load<U32>(value3, 80);
    if (value5) {
        value6 = 100000u;
        do {
            decimal2 = load<F64>(value5, 128);
            word2 = decimal2 > load<F64>(value3, 128);
            value3 = word2 ? value5 : value3;
            value5 = load<U32>(value5, 80);
            word0 = value5;
            if (!word0) goto done249;
            value6 = value6 - 2u;
            word0 = value6;
            if (!word0) goto done2;
            decimal2 = load<F64>(value5, 128);
            word2 = decimal2 > load<F64>(value3, 128);
            value3 = word2 ? value5 : value3;
            value5 = load<U32>(value5, 80);
        } while (value5);
    done249:;
        if (!value3) goto done2;
    }
    if (!U32(load<F64>(value3, 128) > 0.9999998807907104)) goto done246;
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 8);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    value3 = load<U32>(value3, 72);
    word0 = value3;
    if (!word0) goto done246;
    value25 = indirect1142(value3, value5);
    word0 = frame + 48u;
    value3 = load<U32>(arg1, 0);
    word1 = value3;
    decimal2 = value25;
    word3 = load<U32>(value3, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    decimal0 = load<F64>(frame, 48);
    decimal1 = load<F64>(frame, 56);
    decimal2 = load<F64>(value5, 0);
    decimal3 = load<F64>(value5, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done246;
    word0 = recordwriters433(arg3, value25, 1.0, value5);
done246:;
    store<U32>(frame, 1072, 0u);
    store<U64>(frame, 1060, 154618822656ull);
    store<U32>(frame, 1056, (frame + 48u));
    scratch10 = frame + 1056u;
    store<U64>(browserhooks1813(scratch10), 40u, 5183643170566569984ull);
repeat251:;
    if (!value4) goto done252;
    do {
        if (!load<U8>(value4, 32)) goto done254;
        if (!U32(load<U8>((value4 + 64u), 0u))) goto done254;
        value4 = load<U32>(value4, 80);
    } while (value4);
    goto done252;
done254:;
    value5 = load<U32>(value16, 0);
    if (!value5) goto branch255;
repeat256:;
    value8 = load<U32>(frame, 1072);
    word0 = value8;
    if (S32(word0) < 0) goto done250;
    if (S32(load<U32>(frame, 1060)) <= S32(value8)) goto done250;
    value13 = load<U32>(value5, 0);
    value3 = load<U32>(frame, 1056);
    value14 = load<U32>(value4, 0);
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, 0u);
    word2 = load<U32>(value13, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value13, 0u);
    value11 = value3 + (value8 * 56u);
    decimal0 = load<F64>(value7, 0);
    decimal1 = load<F64>(value7, 8);
    decimal2 = load<F64>(value6, 0);
    decimal3 = load<F64>(value6, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done257;
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, 0u);
    word2 = load<U32>(value13, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value13, 0u);
    decimal0 = load<F64>(value6, 0);
    value25 = decimal0 - load<F64>(value3, 0);
    decimal0 = value25 * value25;
    decimal1 = load<F64>(value6, 8);
    value25 = decimal1 - load<F64>(value3, 8);
    value26 = decimal0 + (value25 * value25);
    decimal0 = value26;
    if (decimal0 > load<F64>(value11, 40)) goto done257;
    store<U32>(value11, 0, value4);
    store<U32>(value11, 4, value5);
    store<F64>(value11, 8, load<F64>(value4, 120));
    store<F64>(value11, 16, load<F64>(value4, 128));
    store<F64>(value11, 24, load<F64>(value5, 120));
    value25 = load<F64>(value5, 128);
    store<U64>(value11, 48, 0ull);
    store<F64>(value11, 32, value25);
    store<F64>(value11, 40, value26);
done257:;
    value3 = load<U32>(value5, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 72);
    value8 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    value14 = load<U32>(value5, 0);
    value7 = load<U32>(value4, 0);
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, 0u);
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, value8);
    decimal0 = load<F64>(value6, 0);
    decimal1 = load<F64>(value6, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done258;
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, 0u);
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, value8);
    decimal0 = load<F64>(value6, 0);
    value25 = decimal0 - load<F64>(value3, 0);
    decimal0 = value25 * value25;
    decimal1 = load<F64>(value6, 8);
    value25 = decimal1 - load<F64>(value3, 8);
    value26 = decimal0 + (value25 * value25);
    decimal0 = value26;
    if (decimal0 > load<F64>(value11, 40)) goto done258;
    store<U32>(value11, 0, value4);
    store<U32>(value11, 4, value5);
    store<F64>(value11, 8, load<F64>(value4, 120));
    store<F64>(value11, 16, load<F64>(value4, 128));
    store<F64>(value11, 24, load<F64>(value5, 120));
    value25 = load<F64>(value5, 128);
    store<U32>(value11, 52, value8);
    store<U32>(value11, 48, 0u);
    store<F64>(value11, 32, value25);
    store<F64>(value11, 40, value26);
done258:;
    value3 = load<U32>(value4, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 72);
    value8 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    value14 = load<U32>(value5, 0);
    value7 = load<U32>(value4, 0);
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, value8);
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, 0u);
    decimal0 = load<F64>(value6, 0);
    decimal1 = load<F64>(value6, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done259;
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, value8);
    word2 = load<U32>(value14, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value14, 0u);
    decimal0 = load<F64>(value6, 0);
    value25 = decimal0 - load<F64>(value3, 0);
    decimal0 = value25 * value25;
    decimal1 = load<F64>(value6, 8);
    value25 = decimal1 - load<F64>(value3, 8);
    value26 = decimal0 + (value25 * value25);
    decimal0 = value26;
    if (decimal0 > load<F64>(value11, 40)) goto done259;
    store<U32>(value11, 0, value4);
    store<U32>(value11, 4, value5);
    store<F64>(value11, 8, load<F64>(value4, 120));
    store<F64>(value11, 16, load<F64>(value4, 128));
    store<F64>(value11, 24, load<F64>(value5, 120));
    value25 = load<F64>(value5, 128);
    store<U32>(value11, 52, 0u);
    store<U32>(value11, 48, value8);
    store<F64>(value11, 32, value25);
    store<F64>(value11, 40, value26);
done259:;
    value3 = load<U32>(value4, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 72);
    value14 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    value3 = load<U32>(value5, 0);
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 72);
    value8 = reinterpret_cast<U32(*)(U32)>(word1)(value3);
    value13 = load<U32>(value5, 0);
    value7 = load<U32>(value4, 0);
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, value14);
    word2 = load<U32>(value13, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value13, value8);
    decimal0 = load<F64>(value6, 0);
    decimal1 = load<F64>(value6, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) {
        value27 = load<F64>(value11, 40);
        goto done260;
    }
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 8);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, value14);
    word2 = load<U32>(value13, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value13, value8);
    value27 = load<F64>(value11, 40);
    decimal0 = value27;
    decimal1 = load<F64>(value6, 0);
    value25 = decimal1 - load<F64>(value3, 0);
    decimal1 = value25 * value25;
    decimal2 = load<F64>(value6, 8);
    value25 = decimal2 - load<F64>(value3, 8);
    value25 = decimal1 + (value25 * value25);
    decimal1 = value25;
    if (decimal0 < decimal1) goto done260;
    store<U32>(value11, 0, value4);
    store<U32>(value11, 4, value5);
    store<F64>(value11, 8, load<F64>(value4, 120));
    store<F64>(value11, 16, load<F64>(value4, 128));
    store<F64>(value11, 24, load<F64>(value5, 120));
    value26 = load<F64>(value5, 128);
    store<U32>(value11, 52, value8);
    store<U32>(value11, 48, value14);
    store<F64>(value11, 32, value26);
    store<F64>(value11, 40, value25);
    value27 = value25;
done260:;
    if (value27 != 3.4028234663852886e+38) {
        value17 = load<U32>(frame, 1072);
        if (S32(value17) > 0) {
            value13 = value11 + 40u;
            value12 = 0u;
            value3 = load<U32>(frame, 1060);
            value8 = U32(U32(S32(value3) > 0) ? value3 : 0u);
            value6 = load<U32>(frame, 1056);
            do {
                if (value8 == value12) goto done250;
                value18 = value6 + (value12 * 56u);
                value3 = load<U32>(value18, 0);
                word0 = value3;
                value7 = load<U32>(value11, 0);
                word1 = value7;
                if (word0 == word1) {
                    value7 = value3;
                    goto done267;
                }
                decimal0 = load<F64>(value3, 128);
                if (decimal0 == load<F64>(value7, 120)) goto done267;
                decimal0 = load<F64>(value3, 120);
                if (decimal0 == load<F64>(value7, 128)) goto done267;
                value14 = load<U32>(value18, 4);
                word0 = value14;
                value3 = load<U32>(value11, 4);
                word1 = value3;
                if (word0 == word1) goto done267;
                decimal0 = load<F64>(value14, 128);
                if (decimal0 == load<F64>(value3, 120)) goto done267;
                decimal0 = load<F64>(value14, 120);
                if (!(decimal0 != load<F64>(value3, 128))) {
                done267:;
                    if (value27 < load<F64>(value18, 40)) {
                        store<U32>(value18, 0, value7);
                        store<U32>(value18, 4, load<U32>(value11, 4));
                        store<F64>(value18, 40, value27);
                        store<U32>(value18, 48, load<U32>(value11, 48));
                        store<U32>(value18, 52, load<U32>(value11, 52));
                    }
                    value26 = load<F64>(value11, 8);
                    value25 = load<F64>(value18, 8);
                    store<F64>(value18, 8, (U32(value25 > value26) ? value26 : value25));
                    value26 = load<F64>(value11, 16);
                    value25 = load<F64>(value18, 16);
                    store<F64>(value18, 16, (U32(value25 < value26) ? value26 : value25));
                    value26 = load<F64>(value11, 24);
                    value25 = load<F64>(value18, 24);
                    store<F64>(value18, 24, (U32(value25 > value26) ? value26 : value25));
                    value26 = load<F64>(value11, 32);
                    value25 = load<F64>(value18, 32);
                    store<F64>(value18, 32, (U32(value25 < value26) ? value26 : value25));
                    goto done263;
                }
                ++value12;
                word0 = value12;
            } while (word0 != value17);
        }
        store<U32>(frame, 1072, (value17 + 1u));
        value13 = browserhooks1813(scratch10) + 40u;
    done263:;
        store<U64>(value13, 0, 5183643170566569984ull);
    }
    value5 = load<U32>(value5, 80);
    if (value5) goto repeat256;
branch255:;
    value4 = load<U32>(value4, 80);
    if (value4) goto repeat251;
done252:;
    value5 = arg3;
    value7 = 0u;
    value6 = 0u;
    scratch10 = clientmem::pushframe(128);
    store<U64>(scratch10, 116, 240518168576ull);
    store<U32>(scratch10, 112, scratch10);
    value8 = frame + 48u;
    value4 = load<U32>(value8, 1024);
    word0 = value4;
    if (S32(word0) <= 0) goto done272;
repeat276:;
    if (S32(load<U32>(value8, 1012)) <= S32(value6)) goto done271;
    value3 = load<U32>(value8, 1008) + (value6 * 56u);
    word0 = scratch10;
    if (S32(value7) < S32((load<U32>(scratch10, 120) >> 1))) {
        store<U32>((load<U32>(scratch10, 112) + (value7 << 2)), 0u, value3);
        word1 = value7;
        goto done278;
    }
    if (!(S32(value7) >= 1073741823)) {
        value25 = (F64(S32((value7 + 1u)))) * 1.5;
        magnitude = __builtin_fabs(value25);
        if (magnitude < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value25);
            goto done280;
        }
        wide1 = 9223372036854775808ull;
    done280:;
        value4 = U32(S64(wide1) < S64(1073741815ull)) ? (((U32(wide1) << 2) + 28u) & 4294967264u) : 4294967292u;
        arg3 = U32(value4 > 32768u) ? 4095u : 7u;
        word2 = value4 + arg3;
        arg3 = arg3 ^ 4294967295u;
        value4 = U32(arg3 < value4) ? value4 : (word2 & arg3);
        value7 = allocblock(value4);
        if ((value7 ? 0u : value4)) goto done275;
        if (!value7) goto done274;
        arg3 = load<U32>(scratch10, 116) << 2;
        store<U32>((value7 + arg3), 0u, value3);
        if (arg3) {
            word2 = load<U32>(scratch10, 112);
            word1 = copymemory(value7, word2, arg3);
        }
        if (!(U32(load<U8>(scratch10, 120)) & 1u)) goto done283;
        arg3 = load<U32>(scratch10, 112);
        if (!arg3) goto done283;
        freeblock(arg3);
    done283:;
        store<U32>(scratch10, 112, value7);
        store<U32>(scratch10, 120, ((value4 >> 1) | 1u));
        value4 = load<U32>(value8, 1024);
        word1 = load<U32>(scratch10, 116);
    done278:;
        arg3 = word1;
        value7 = word1 + 1u;
        store<U32>(word0, 116, value7);
        ++value6;
        word0 = value6;
        if (S32(word0) >= S32(value4)) goto done273;
        goto repeat276;
    }
    recordwriters593();
    __builtin_trap();
done275:;
    abortapp();
    __builtin_trap();
done274:;
    recordwriters572();
    __builtin_trap();
done273:;
    if (S32(arg3) > 0) {
        arg3 = value7 & 1073741823u;
        word0 = 64u - (U32(__builtin_clzg((arg3 - 2u), 32)) << 1);
        recordwriters1812(word0, load<U32>(scratch10, 112), arg3);
        value4 = load<U32>(value8, 1024);
    }
    value7 = 0u;
    if (S32(value4) <= 0) goto done272;
    do {
        if (S32(load<U32>(scratch10, 116)) <= S32(value7)) goto done271;
        word1 = load<U32>(scratch10, 112) + (value7 << 2);
        value3 = load<U32>(word1, 0);
        arg3 = load<U32>(value3, 0);
        value4 = load<U32>(value3, 48);
        decimal1 = load<F64>((arg3 + (value4 ? 128u : 120u)), 0u);
        word2 = load<U32>(value3, 4);
        word5 = load<U32>(value3, 52);
        decimal2 = load<F64>((word2 + (word5 ? 128u : 120u)), 0u);
        arg3 = load<U32>(arg3, 0);
        word5 = load<U32>(arg3, 0);
        word5 = load<U32>(word5, 8);
        word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(arg3, value4);
        word0 = recordwriters433(value5, decimal1, decimal2, word3);
        ++value7;
        word0 = value7;
    } while (S32(word0) < S32(load<U32>(value8, 1024)));
done272:;
    if (!(U32(load<U8>(scratch10, 120)) & 1u)) goto done286;
    arg3 = load<U32>(scratch10, 112);
    if (!arg3) goto done286;
    freeblock(arg3);
done286:;
    clientmem::popframe(scratch10, 128);
    goto done270;
done271:;
    __builtin_trap();
done270:;
    scratch10 = value5 + 240u;
    value7 = U32(load<U8>(value5, 454)) - 1u;
    value3 = 0u;
repeat287:;
    value8 = U32(U32(S32(value3) < S32(value7)) ? value7 : value3);
    do {
        arg3 = value3;
        if (value8 == arg3) {
            if (!(U32(load<U8>(frame, 1064)) & 1u)) goto done2;
            arg1 = load<U32>(frame, 1056);
            if (!arg1) goto done2;
            freeblock(arg1);
            goto done2;
        }
        value6 = 1u << (arg3 & 31);
        word0 = value6;
        value4 = load<U16>(value5, 448);
        word1 = value4;
        value3 = arg3 + 1u;
        word3 = value3;
    } while ((((value4 >> (word3 & 31)) & 1u) ? (word0 & word1) : 0u));
    value8 = frame + 32u;
    word0 = value8;
    value4 = load<U32>(arg1, 0);
    word1 = value4;
    decimal2 = load<F64>((scratch10 + (arg3 << 3)), 0u);
    value25 = (decimal2 + (load<F64>((scratch10 + (value3 << 3)), 0u))) * 0.5;
    decimal2 = value25;
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    store<U8>(frame, 24, 0u);
    store<U64>(frame, 16, 13830554455654793216ull);
    store<U64>(frame, 8, 9221120237041090560ull);
    store<U64>(frame, 0, 9221120237041090560ull);
    word1 = load<U32>(arg1, 0);
    indirect604(frame, word1, value25, value8, load<U32>(arg2, 0));
    if (!load<U8>(frame, 24)) goto repeat287;
    value8 = load<U16>(value5, 448);
    word1 = value8;
    if (value6 & word1) {
        recordwriters1873(value5, arg3);
        goto done291;
    }
    value4 = 1u << (value3 & 31);
    word0 = value4;
    if (word0 & value8) {
        recordwriters1873(value5, value3);
        goto done291;
    }
    store<U16>(value5, 448, (value6 | value8));
    store<U16>(value5, 450, (U32(load<U16>(value5, 450)) | value6));
    value6 = value4;
    goto done290;
done291:;
    --value7;
    value3 = arg3;
done290:;
    store<U16>(value5, 448, (U32(load<U16>(value5, 448)) | value6));
    store<U16>(value5, 450, (U32(load<U16>(value5, 450)) | value6));
    goto repeat287;
done250:;
    __builtin_trap();
done2:;
    clientmem::popframe(frame, 1088);
}

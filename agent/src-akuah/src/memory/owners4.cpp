#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "statearrays.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 1967
void owners1967(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U32 copydest;
    U32 copydest2;
    value7 = U32(load<U8>(arg1, 0));
    if (load<U32>(arg2, 0)) {
        store<U32>(arg2, 0, 0u);
    }
    value2 = load<U32>(arg2, 8);
    word0 = value2;
    value4 = load<U32>(arg2, 4);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        value2 = load<U32>(arg2, 12);
        goto done3;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 12);
    value2 = allocblock(value3);
    copydest = copymemory(value2, value6, value4);
    freeblock(value6);
    store<U32>(arg2, 12, copydest);
    store<U32>(arg2, 8, value3);
done3:;
    store<U8>((value2 + value4), 0u, value7);
    store<U32>(arg2, 4, value5);
    owners493((arg1 + 1u), arg2);
    value7 = U32(load<U8>(arg1, 3));
    if (load<U32>(arg2, 0)) {
        store<U32>(arg2, 0, 0u);
    }
    value2 = load<U32>(arg2, 8);
    word0 = value2;
    value4 = load<U32>(arg2, 4);
    value5 = value4 + 1u;
    if (word0 >= value5) {
        value2 = load<U32>(arg2, 12);
        goto done7;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(arg2, 12);
    value2 = allocblock(value3);
    copydest2 = copymemory(value2, value6, value4);
    freeblock(value6);
    store<U32>(arg2, 12, copydest2);
    store<U32>(arg2, 8, value3);
done7:;
    store<U8>((value2 + value4), 0u, value7);
    store<U32>(arg2, 4, value5);
    owners493((arg1 + 4u), arg2);
}

// 原函式 1968
void owners1968(U32 arg1, U32 arg2) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 allocatedblock3;
    const U32 allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    const U32 allocatedblock2 = allocblock(64u);
    store<U32>(allocatedblock, 24, allocatedblock2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(allocatedblock2, 0, 31u);
    store<U32>(allocatedblock, 16, 1u);
    value9 = allocatedblock + 12u;
    owners1967(arg2, value9);
    value10 = load<U32>(arg1, 1420);
    store<U32>(arg1, 1420, (value10 + 1u));
    arg2 = load<U32>((arg1 + 1412u), 0u);
    word0 = arg2;
    value11 = load<U32>(arg1, 1408);
    value6 = value11 + 1u;
    if (word0 < value6) {
        arg2 = arg2 ? (arg2 << 1) : 4u;
        do {
            value3 = arg2;
            arg2 = value3 << 1;
        } while (value3 < value6);
        value7 = load<U32>((arg1 + 1416u), 0u);
        allocatedblock3 = allocblock((value3 << 4));
        value12 = load<U32>(arg1, 1408);
        if (value12) {
            do {
                arg2 = value4 << 4;
                value5 = allocatedblock3 + arg2;
                arg2 = arg2 + value7;
                store<U32>(value5, 0, load<U32>(arg2, 0));
                store<U32>(value5, 4, load<U32>(arg2, 4));
                store<U32>(value5, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(arg2, 12)));
                ++value4;
                word0 = value4;
            } while (word0 != value12);
        }
        freeblock(value7);
        store<U32>(arg1, 1416, allocatedblock3);
        store<U32>(arg1, 1412, value3);
    }
    arg2 = (load<U32>((arg1 + 1416u), 0u)) + (value11 << 4);
    store<U32>(arg2, 4, value9);
    store<U32>(arg2, 0, value10);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, allocatedblock);
    store<U32>(arg1, 1408, value6);
}

// 原函式 1979
void owners1979(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value5 = 0, word0, word1;
    const U32 allocatedblock = newblock(56u);
    word0 = load<U32>(arg1, 36);
    value5 = load<U32>(word0, 4);
    store<U32>(allocatedblock, 0, 4553092u);
    store<U32>(allocatedblock, 4, value5);
    value5 = load<U32>(arg2, 0);
    store<U32>((allocatedblock + 8u), 0u, value5);
    store<U32>(value5, 4, (load<U32>(value5, 4) + 1u));
    store<U64>(allocatedblock, 12, load<U64>(arg2, 4));
    store<U64>(allocatedblock, 20, load<U64>(arg2, 12));
    store<U64>(allocatedblock, 28, load<U64>(arg2, 20));
    store<U32>(allocatedblock, 36, load<U32>(arg2, 28));
    value5 = load<U32>(arg2, 32);
    store<U32>(allocatedblock, 40, value5);
    if (value5) {
        store<U32>(value5, 4, (load<U32>(value5, 4) + 1u));
    }
    arg2 = load<U32>(arg2, 36);
    store<U8>(allocatedblock, 52, arg3);
    store<U32>(allocatedblock, 48, arg4);
    store<U32>(allocatedblock, 44, arg2);
    store<U32>(load<U32>(arg1, 36), 4u, allocatedblock);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
}

// 原函式 1986
void owners1986(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value9 = 0;
    const U32 allocatedblock = newblock(8u);
    value6 = load<U32>(arg1, 36);
    value7 = load<U32>(value6, 4);
    store<U32>(allocatedblock, 0, 4552972u);
    store<U32>(allocatedblock, 4, value7);
    store<U32>(value6, 4, 0u);
    const U32 allocatedblock2 = newblock(36u);
    value7 = load<U32>(arg1, 20);
    value9 = load<U32>(arg4, 4);
    store<U32>(allocatedblock2, 8, allocatedblock);
    store<U32>(allocatedblock2, 4, value9);
    store<U8>(allocatedblock2, 32, 0u);
    store<U32>(allocatedblock2, 28, arg6);
    store<U32>(allocatedblock2, 24, arg5);
    store<U32>(allocatedblock2, 20, value7);
    store<U32>(allocatedblock2, 16, arg3);
    store<U32>(allocatedblock2, 12, arg2);
    store<U32>(allocatedblock2, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg2 = newblock(8u);
    store<U32>(arg2, 0, 4553404u);
    store<U32>(arg2, 4, allocatedblock2);
    store<U32>(load<U32>(arg1, 36), 4u, arg2);
    store<U32>(arg1, 36, load<U32>(allocatedblock2, 8));
    store<U32>(arg4, 4, allocatedblock2);
    store<U32>(arg1, 20, (value7 + 1u));
}

// 原函式 1989
U32 owners1989(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    frame = clientmem::pushframe(16);
    if (S32((arg3 - arg2)) < 2) goto done3;
    value7 = arg3 - 1u;
    word0 = value7;
    if (word0 == arg2) goto done3;
    value4 = arg2;
    do {
        value8 = U32(load<U8>(value4, 0));
        do {
            value6 = value4 + 1u;
            if (value8 != 46u) goto done5;
            value8 = load<U8>(value6, 0);
            word0 = value8;
            if (!(word0 != 93u)) goto branch7;
            value4 = value6;
            word0 = value4;
        } while (word0 != value7);
        goto done3;
    branch7:;
        if (arg3 == value4) goto done3;
        browserhooks1990(frame, arg1, arg2, value4);
        textview{arg4}.release();
        store<U64>(arg4, 0, load<U64>(frame, 0));
        store<U32>(arg4, 8, load<U32>(frame, 8));
        word0 = load<U32>(arg4, 4);
        arg1 = load<U8>(arg4, 11);
        word0 = U32(U32(U32(S32(S8(arg1)) < 0) ? word0 : arg1) - 1u) >= 2u;
        if (word0) goto done2;
        clientmem::popframe(frame, 16);
        return (value4 + 2u);
    done5:;
        value4 = value6;
        word0 = value4;
    } while (word0 != value7);
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1992
U32 owners1992(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 word1;
    if (arg2 == arg3) goto done3;
    value6 = load<U8>(arg2, 0);
    word0 = value6;
    if (word0 == 42u) {
        value6 = newblock(8u);
        arg3 = load<U32>(arg1, 36);
        value9 = load<U32>(arg3, 4);
        store<U32>(value6, 0, 4552972u);
        store<U32>(value6, 4, value9);
        store<U32>(arg3, 4, 0u);
        arg3 = newblock(36u);
        value9 = load<U32>(arg1, 20);
        value7 = load<U32>(arg4, 4);
        store<U32>(arg3, 8, value6);
        store<U32>(arg3, 4, value7);
        store<U8>(arg3, 32, 1u);
        store<U32>(arg3, 28, arg6);
        store<U32>(arg3, 24, arg5);
        store<U32>(arg3, 20, value9);
        store<U64>(arg3, 12, 18446744069414584320ull);
        store<U32>(arg3, 0, 4553356u);
        store<U32>(arg4, 4, 0u);
        arg5 = newblock(8u);
        store<U32>(arg5, 0, 4553404u);
        store<U32>(arg5, 4, arg3);
        store<U32>(load<U32>(arg1, 36), 4u, arg5);
        store<U32>(arg1, 36, load<U32>(arg3, 8));
        store<U32>(arg4, 4, arg3);
        store<U32>(arg1, 20, (value9 + 1u));
        return (arg2 + 1u);
    }
    if ((arg2 + 1u) == arg3) goto done3;
    if (value6 != 92u) goto done3;
    value6 = U32(U32(load<U8>(arg2, 1)) == 123u) << 1;
    word0 = value6;
    if (!word0) goto done3;
    value6 = arg2 + value6;
    word0 = value6;
    if (word0 == arg3) goto done2;
    arg2 = load<U8>(value6, 0);
    word0 = arg2;
    if (U32((word0 & 248u) != 48u) & U32((arg2 & 254u) != 56u)) goto done2;
    value9 = arg2 - 48u;
    arg2 = value6 + 1u;
    word1 = arg2;
    if (arg3 != word1) {
        do {
            value7 = load<U8>(arg2, 0);
            if (U32((value7 & 248u) != 48u) & U32((value7 & 254u) != 56u)) goto done5;
            if (S32(value9) >= 214748364) goto done2;
            value9 = ((value9 * 10u) + value7) - 48u;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg3);
    }
    arg2 = arg3;
done5:;
    if (arg2 == value6) goto done2;
    if (arg2 == arg3) goto done9;
    value6 = arg2 + 1u;
    value7 = load<U8>(arg2, 0);
    if (value7 != 44u) {
        if (arg3 == value6) goto done9;
        if (value7 != 92u) goto done9;
        value8 = U32(U32(load<U8>(arg2, 1)) == 125u) << 1;
        if (!value8) goto done9;
        value6 = newblock(8u);
        arg3 = load<U32>(arg1, 36);
        value7 = load<U32>(arg3, 4);
        store<U32>(value6, 0, 4552972u);
        store<U32>(value6, 4, value7);
        store<U32>(arg3, 4, 0u);
        arg3 = newblock(36u);
        value7 = load<U32>(arg1, 20);
        value10 = load<U32>(arg4, 4);
        store<U32>(arg3, 8, value6);
        store<U32>(arg3, 4, value10);
        store<U8>(arg3, 32, 1u);
        store<U32>(arg3, 28, arg6);
        store<U32>(arg3, 24, arg5);
        store<U32>(arg3, 20, value7);
        store<U32>(arg3, 16, value9);
        store<U32>(arg3, 12, value9);
        store<U32>(arg3, 0, 4553356u);
        store<U32>(arg4, 4, 0u);
        arg5 = newblock(8u);
        store<U32>(arg5, 0, 4553404u);
        store<U32>(arg5, 4, arg3);
        store<U32>(load<U32>(arg1, 36), 4u, arg5);
        store<U32>(arg1, 36, load<U32>(arg3, 8));
        store<U32>(arg4, 4, arg3);
        store<U32>(arg1, 20, (value7 + 1u));
        return (arg2 + value8);
    }
    if (arg3 == value6) goto done9;
    value8 = load<U8>(value6, 0);
    if ((value8 & 248u) == 48u) goto done12;
    if ((value8 & 254u) == 56u) goto done12;
    value7 = 4294967295u;
    goto done11;
done12:;
    value6 = arg2 + 2u;
    word0 = value6;
    if (word0 == arg3) goto done9;
    value7 = value8 - 48u;
    do {
        value8 = load<U8>(value6, 0);
        if (U32((value8 & 248u) != 48u) & U32((value8 & 254u) != 56u)) goto done11;
        if (S32(value7) >= 214748364) goto done2;
        value7 = ((value7 * 10u) + value8) - 48u;
        ++value6;
        word1 = value6;
    } while (arg3 != word1);
    goto done9;
done11:;
    if (arg3 == value6) goto done9;
    if ((value6 + 1u) == arg3) goto done9;
    if (value8 != 92u) goto done9;
    arg2 = U32(U32(load<U8>(value6, 1)) == 125u) << 1;
    if (!arg2) {
    done9:;
        browserhooks413();
        __builtin_trap();
    }
    arg2 = arg2 + value6;
    if (value7 == 4294967295u) {
        value6 = newblock(8u);
        arg3 = load<U32>(arg1, 36);
        value7 = load<U32>(arg3, 4);
        store<U32>(value6, 0, 4552972u);
        store<U32>(value6, 4, value7);
        store<U32>(arg3, 4, 0u);
        arg3 = newblock(36u);
        value7 = load<U32>(arg1, 20);
        value8 = load<U32>(arg4, 4);
        store<U32>(arg3, 8, value6);
        store<U32>(arg3, 4, value8);
        store<U8>(arg3, 32, 1u);
        store<U32>(arg3, 28, arg6);
        store<U32>(arg3, 24, arg5);
        store<U32>(arg3, 20, value7);
        store<U32>(arg3, 16, 4294967295u);
        store<U32>(arg3, 12, value9);
        store<U32>(arg3, 0, 4553356u);
        store<U32>(arg4, 4, 0u);
        arg5 = newblock(8u);
        store<U32>(arg5, 0, 4553404u);
        store<U32>(arg5, 4, arg3);
        store<U32>(load<U32>(arg1, 36), 4u, arg5);
        store<U32>(arg1, 36, load<U32>(arg3, 8));
        store<U32>(arg4, 4, arg3);
        store<U32>(arg1, 20, (value7 + 1u));
        return arg2;
    }
    if (S32(value7) < S32(value9)) goto done2;
    value6 = newblock(8u);
    arg3 = load<U32>(arg1, 36);
    value8 = load<U32>(arg3, 4);
    store<U32>(value6, 0, 4552972u);
    store<U32>(value6, 4, value8);
    store<U32>(arg3, 4, 0u);
    arg3 = newblock(36u);
    value8 = load<U32>(arg1, 20);
    value10 = load<U32>(arg4, 4);
    store<U32>(arg3, 8, value6);
    store<U32>(arg3, 4, value10);
    store<U8>(arg3, 32, 1u);
    store<U32>(arg3, 28, arg6);
    store<U32>(arg3, 24, arg5);
    store<U32>(arg3, 20, value8);
    store<U32>(arg3, 16, value7);
    store<U32>(arg3, 12, value9);
    store<U32>(arg3, 0, 4553356u);
    store<U32>(arg4, 4, 0u);
    arg5 = newblock(8u);
    store<U32>(arg5, 0, 4553404u);
    store<U32>(arg5, 4, arg3);
    store<U32>(load<U32>(arg1, 36), 4u, arg5);
    store<U32>(arg1, 36, load<U32>(arg3, 8));
    store<U32>(arg4, 4, arg3);
    store<U32>(arg1, 20, (value8 + 1u));
done3:;
    return arg2;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1993
U32 owners1993(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 allocatedblock;
    U32 word1, word5;
    if (arg2 != arg3) {
        value4 = arg2 + 1u;
        word0 = arg3 == value4;
        value3 = load<U8>(arg2, 0);
        if (word0 & U32(value3 == 36u)) goto done5;
        if ((value3 - 91u) < 2u) goto done5;
        if (value3 == 46u) goto done5;
        indirect556(arg1, U32(S32((value3 << 24)) >> (24 & 31)));
        return value4;
    done5:;
        value3 = recordreaders1981(arg1, arg2, arg3);
        if (value3 != arg2) goto done2;
        if (U32(load<U8>(arg2, 0)) != 46u) goto done3;
        arg2 = newblock(8u);
        arg3 = load<U32>(arg1, 36);
        value3 = load<U32>(arg3, 4);
        store<U32>(arg2, 0, 4553476u);
        store<U32>(arg2, 4, value3);
        store<U32>(arg3, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
        return value4;
    }
    value3 = recordreaders1981(arg1, arg2, arg2);
    if (value3 != arg2) goto done2;
done3:;
    value3 = strings1433(arg1, arg2, arg3);
done2:;
    if (arg2 != value3) goto done8;
    if (arg3 == value3) goto done8;
    if (arg3 == (arg2 + 1u)) {
        return arg2;
    }
    if (U32(load<U8>(arg2, 0)) != 92u) {
        return arg2;
    }
    value3 = load<U8>(arg2, 1);
    value5 = U32(value3 == 40u) << 1;
    if (value5) {
        if (U32(load<U8>(arg1, 12)) & 2u) {
            value4 = load<U32>(arg1, 16);
            goto done12;
        }
        allocatedblock = newblock(12u);
        value4 = load<U32>(arg1, 16) + 1u;
        store<U32>(arg1, 16, value4);
        value6 = load<U32>(arg1, 36);
        value7 = load<U32>(value6, 4);
        store<U32>(allocatedblock, 8, value4);
        store<U32>(allocatedblock, 0, 4553308u);
        store<U32>(allocatedblock, 4, value7);
        store<U32>(value6, 4, allocatedblock);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    done12:;
        value3 = arg2 + value5;
        do {
            arg2 = value3;
            if (arg2 == arg3) goto done7;
            value3 = load<U32>(arg1, 16);
            value5 = load<U32>(arg1, 36);
            value6 = owners1993(arg1, arg2, arg3);
            if (!(arg2 != value6)) goto branch15;
            word5 = load<U32>(arg1, 16) + 1u;
            value3 = owners1992(arg1, value6, arg3, value5, (value3 + 1u), word5);
            word0 = value3;
        } while (word0 != arg2);
    branch15:;
        if ((arg2 + 1u) == arg3) goto done7;
        if (U32(load<U8>(arg2, 0)) != 92u) goto done7;
        arg3 = U32(U32(load<U8>(arg2, 1)) == 41u) << 1;
        if (!arg3) goto done7;
        value3 = arg2 + arg3;
        if ((U32(load<U8>(arg1, 12)) & 2u)) goto done8;
        arg2 = newblock(12u);
        arg3 = load<U32>(arg1, 36);
        value5 = load<U32>(arg3, 4);
        store<U32>(arg2, 8, value4);
        store<U32>(arg2, 0, 4553332u);
        store<U32>(arg2, 4, value5);
        store<U32>(arg3, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
        return value3;
    }
    if ((value3 & 248u) == 48u) goto done16;
    if ((value3 & 254u) == 56u) goto done16;
    return arg2;
done16:;
    if ((value3 - 49u) > 8u) {
        return arg2;
    }
    arg3 = value3 - 48u;
    if (!(arg3 > load<U32>(arg1, 16))) {
        owners1430(arg1, arg3);
        value3 = arg2 + 2u;
    done8:;
        return value3;
    done7:;
        browserhooks413();
        __builtin_trap();
    }
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1994
U32 owners1994(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 allocatedblock5;
    U32 allocatedblock6;
    U32 word2;
    if (arg2 == arg3) {
        return arg2;
    }
    value3 = arg2;
    value4 = load<S8>(arg2, 0);
    switch ((value4 - 36u)) {
        case 0: goto done6;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done9;
        case 5: goto done6;
        case 6: goto done8;
        case 7: goto done8;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done12;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done7;
        case 14: goto done7;
        case 15: goto done7;
        case 16: goto done7;
        case 17: goto done7;
        case 18: goto done7;
        case 19: goto done7;
        case 20: goto done7;
        case 21: goto done7;
        case 22: goto done7;
        case 23: goto done7;
        case 24: goto done7;
        case 25: goto done7;
        case 26: goto done7;
        case 27: goto done8;
        case 28: goto done7;
        case 29: goto done7;
        case 30: goto done7;
        case 31: goto done7;
        case 32: goto done7;
        case 33: goto done7;
        case 34: goto done7;
        case 35: goto done7;
        case 36: goto done7;
        case 37: goto done7;
        case 38: goto done7;
        case 39: goto done7;
        case 40: goto done7;
        case 41: goto done7;
        case 42: goto done7;
        case 43: goto done7;
        case 44: goto done7;
        case 45: goto done7;
        case 46: goto done7;
        case 47: goto done7;
        case 48: goto done7;
        case 49: goto done7;
        case 50: goto done7;
        case 51: goto done7;
        case 52: goto done7;
        case 53: goto done7;
        case 54: goto done7;
        case 55: goto done10;
        case 56: goto done11;
        case 57: goto done6;
        case 58: goto done6;
        case 59: goto done7;
        case 60: goto done7;
        case 61: goto done7;
        case 62: goto done7;
        case 63: goto done7;
        case 64: goto done7;
        case 65: goto done7;
        case 66: goto done7;
        case 67: goto done7;
        case 68: goto done7;
        case 69: goto done7;
        case 70: goto done7;
        case 71: goto done7;
        case 72: goto done7;
        case 73: goto done7;
        case 74: goto done7;
        case 75: goto done7;
        case 76: goto done7;
        case 77: goto done7;
        case 78: goto done7;
        case 79: goto done7;
        case 80: goto done7;
        case 81: goto done7;
        case 82: goto done7;
        case 83: goto done7;
        case 84: goto done7;
        case 85: goto done7;
        case 86: goto done7;
        case 87: goto done8;
        case 88: goto done6;
        case 89: goto done6;
        default: goto done7;
    }
done12:;
    arg3 = newblock(8u);
    value3 = load<U32>(arg1, 36);
    value4 = load<U32>(value3, 4);
    store<U32>(arg3, 0, 4553116u);
    store<U32>(arg3, 4, value4);
    store<U32>(value3, 4, arg3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
    return (arg2 + 1u);
done11:;
    if (value4 != 92u) {
        return arg2;
    }
    value5 = arg2 + 1u;
    if (value5 == arg3) goto done5;
    value3 = load<U8>(value5, 0);
    word0 = value3;
    if (word0 == 48u) {
        indirect556(arg1, 0u);
        return (arg2 + 2u);
    }
    if (((value3 - 49u) & 255u) <= 8u) {
        value4 = value3 - 48u;
        value3 = arg2 + 2u;
        word1 = value3;
        if (arg3 != word1) {
            do {
                value6 = load<U8>(value3, 0);
                if (((value6 - 48u) & 255u) > 9u) goto done16;
                if (value4 >= 429496729u) goto done4;
                value4 = ((value4 * 10u) + value6) - 48u;
                ++value3;
                word0 = value3;
            } while (word0 != arg3);
        }
        value3 = arg3;
    done16:;
        if (!value4) goto done4;
        if (value4 > load<U32>(arg1, 16)) goto done4;
        owners1430(arg1, value4);
        if (value3 != value5) goto done6;
    }
    switch ((U32(load<S8>(value5, 0)) - 68u)) {
        case 0: goto done25;
        case 1: goto done19;
        case 2: goto done19;
        case 3: goto done19;
        case 4: goto done19;
        case 5: goto done19;
        case 6: goto done19;
        case 7: goto done19;
        case 8: goto done19;
        case 9: goto done19;
        case 10: goto done19;
        case 11: goto done19;
        case 12: goto done19;
        case 13: goto done19;
        case 14: goto done19;
        case 15: goto done23;
        case 16: goto done19;
        case 17: goto done19;
        case 18: goto done19;
        case 19: goto done21;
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
        case 32: goto done26;
        case 33: goto done19;
        case 34: goto done19;
        case 35: goto done19;
        case 36: goto done19;
        case 37: goto done19;
        case 38: goto done19;
        case 39: goto done19;
        case 40: goto done19;
        case 41: goto done19;
        case 42: goto done19;
        case 43: goto done19;
        case 44: goto done19;
        case 45: goto done19;
        case 46: goto done19;
        case 47: goto done24;
        case 48: goto done19;
        case 49: goto done19;
        case 50: goto done19;
        case 51: goto done22;
        default: goto done19;
    }
done26:;
    allocatedblock = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock, arg1, word2, 0u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 64u));
    goto done20;
done25:;
    allocatedblock2 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock2, arg1, word2, 1u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 64u));
    goto done20;
done24:;
    allocatedblock3 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock3, arg1, word2, 0u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 1u));
    goto done20;
done23:;
    allocatedblock4 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock4, arg1, word2, 1u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 1u));
    goto done20;
done22:;
    allocatedblock5 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock5, arg1, word2, 0u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 96u));
    browserhooks824(arg3, 95u);
    goto done20;
done21:;
    allocatedblock6 = newblock(92u);
    word2 = load<U32>(arg1, 36);
    word2 = load<U32>(word2, 4);
    arg3 = load<U32>(arg1, 12);
    arg3 = indirect874(allocatedblock6, arg1, word2, 1u, (arg3 & 1u), ((arg3 & 8u) >> 3));
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    store<U32>(arg1, 36, arg3);
    store<U32>(arg3, 80, (load<U32>(arg3, 80) | 96u));
    browserhooks824(arg3, 95u);
done20:;
    return (arg2 + 2u);
done19:;
    arg1 = recordreaders1985(arg1, value5, arg3, 0u);
    return U32(U32(arg1 == value5) ? arg2 : arg1);
done10:;
    return strings1433(arg1, arg2, arg3);
done9:;
    value3 = arg2 + 1u;
    word0 = value3;
    if (word0 == arg3) goto done3;
    if ((arg2 + 2u) == arg3) goto done27;
    if (U32(load<U8>(value3, 0)) != 63u) goto done27;
    if (U32(load<U8>(arg2, 2)) != 58u) goto done27;
    store<U32>(arg1, 24, (load<U32>(arg1, 24) + 1u));
    arg2 = owners1438(arg1, (arg2 + 3u), arg3);
    word0 = arg2;
    if (word0 == arg3) goto done3;
    if (U32(load<U8>(arg2, 0)) != 41u) goto done3;
    store<U32>(arg1, 24, (load<U32>(arg1, 24) - 1u));
    return (arg2 + 1u);
done27:;
    if (U32(load<U8>(arg1, 12)) & 2u) {
        value4 = load<U32>(arg1, 16);
        goto done28;
    }
    arg2 = newblock(12u);
    value4 = load<U32>(arg1, 16) + 1u;
    store<U32>(arg1, 16, value4);
    value5 = load<U32>(arg1, 36);
    value6 = load<U32>(value5, 4);
    store<U32>(arg2, 8, value4);
    store<U32>(arg2, 0, 4553308u);
    store<U32>(arg2, 4, value6);
    store<U32>(value5, 4, arg2);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
done28:;
    store<U32>(arg1, 24, (load<U32>(arg1, 24) + 1u));
    word0 = arg3;
    arg3 = owners1438(arg1, value3, arg3);
    if (word0 == arg3) goto done3;
    if (U32(load<U8>(arg3, 0)) != 41u) goto done3;
    if (!(U32(load<U8>(arg1, 12)) & 2u)) {
        arg2 = newblock(12u);
        value3 = load<U32>(arg1, 36);
        value5 = load<U32>(value3, 4);
        store<U32>(arg2, 8, value4);
        store<U32>(arg2, 0, 4553332u);
        store<U32>(arg2, 4, value5);
        store<U32>(value3, 4, arg2);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
    }
    store<U32>(arg1, 24, (load<U32>(arg1, 24) - 1u));
    return (arg3 + 1u);
done8:;
    browserhooks413();
    __builtin_trap();
done7:;
    indirect556(arg1, value4);
    value3 = arg2 + 1u;
done6:;
    return value3;
done5:;
    browserhooks413();
    __builtin_trap();
done4:;
    browserhooks413();
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1995
U32 owners1995(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    if (arg2 == arg3) goto done3;
    value3 = load<S8>(arg2, 0);
    switch ((value3 - 36u)) {
        case 0: goto done6;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done4;
        default: goto done7;
    }
done7:;
    switch ((value3 - 92u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done8;
        default: goto done3;
    }
done8:;
    arg3 = newblock(12u);
    value3 = load<U32>(arg1, 12);
    value4 = load<U32>(arg1, 36);
    value6 = load<U32>(value4, 4);
    store<U32>(arg3, 0, 4553020u);
    store<U32>(arg3, 4, value6);
    store<U8>(arg3, 8, U32((value3 & 2032u) == 1536u));
    store<U32>(value4, 4, arg3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
    ++arg2;
    goto done3;
done6:;
    arg3 = newblock(12u);
    value3 = load<U32>(arg1, 12);
    value4 = load<U32>(arg1, 36);
    value6 = load<U32>(value4, 4);
    store<U32>(arg3, 0, 4553044u);
    store<U32>(arg3, 4, value6);
    store<U8>(arg3, 8, U32((value3 & 2032u) == 1536u));
    store<U32>(value4, 4, arg3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
    ++arg2;
    goto done3;
done5:;
    if ((arg2 + 1u) == arg3) goto done3;
    arg3 = load<U8>(arg2, 1);
    if (arg3 != 66u) {
        if (arg3 != 98u) goto done3;
        arg3 = newblock(24u);
        word0 = load<U32>(arg1, 36);
        value3 = load<U32>(word0, 4);
        store<U32>(arg3, 0, 4553068u);
        store<U32>(arg3, 4, value3);
        value3 = load<U32>(arg1, 0);
        store<U32>((arg3 + 8u), 0u, value3);
        store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
        value7 = load<U64>(arg1, 4);
        store<U8>(arg3, 20, 0u);
        store<U64>(arg3, 12, value7);
        store<U32>(load<U32>(arg1, 36), 4u, arg3);
        word1 = load<U32>(arg1, 36);
        store<U32>(arg1, 36, load<U32>(word1, 4));
        arg2 = arg2 + 2u;
        goto done3;
    }
    arg3 = newblock(24u);
    word0 = load<U32>(arg1, 36);
    value3 = load<U32>(word0, 4);
    store<U32>(arg3, 0, 4553068u);
    store<U32>(arg3, 4, value3);
    value3 = load<U32>(arg1, 0);
    store<U32>((arg3 + 8u), 0u, value3);
    store<U32>(value3, 4, (load<U32>(value3, 4) + 1u));
    value7 = load<U64>(arg1, 4);
    store<U8>(arg3, 20, 1u);
    store<U64>(arg3, 12, value7);
    store<U32>(load<U32>(arg1, 36), 4u, arg3);
    word1 = load<U32>(arg1, 36);
    store<U32>(arg1, 36, load<U32>(word1, 4));
    arg2 = arg2 + 2u;
    goto done3;
done4:;
    if ((arg2 + 1u) == arg3) goto done3;
    if (U32(load<U8>(arg2, 1)) != 63u) goto done3;
    if ((arg2 + 2u) == arg3) goto done3;
    value3 = load<S8>(arg2, 2);
    if (value3 != 33u) {
        if (value3 != 61u) goto done3;
        value3 = recordwriters1980((frame + 8u));
        store<U32>(value3, 12, load<U32>(arg1, 12));
        arg2 = indirect1440(value3, (arg2 + 3u), arg3);
        value4 = load<U32>(value3, 16);
        owners1979(arg1, value3, 0u, load<U32>(arg1, 16));
        store<U32>(arg1, 16, (value4 + load<U32>(arg1, 16)));
        if (arg2 == arg3) goto done2;
        if (U32(load<U8>(arg2, 0)) != 41u) goto done2;
        indirect1978(value3);
        ++arg2;
        goto done3;
    }
    value3 = recordwriters1980((frame + 8u));
    store<U32>(value3, 12, load<U32>(arg1, 12));
    arg2 = indirect1440(value3, (arg2 + 3u), arg3);
    value4 = load<U32>(value3, 16);
    owners1979(arg1, value3, 1u, load<U32>(arg1, 16));
    store<U32>(arg1, 16, (value4 + load<U32>(arg1, 16)));
    if (arg2 == arg3) goto done2;
    if (U32(load<U8>(arg2, 0)) != 41u) goto done2;
    indirect1978(value3);
    ++arg2;
done3:;
    clientmem::popframe(frame, 48);
    return arg2;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1996
void clearstateblocks(U32 base) {
    using queue = statearrays::blockqueue_layout;
    U32 first = 0, item = 0, end = 0, index = 0, slot = 0, offset = 0;
    U32 countfield, check, pairdata, recorddata, stop, bytes, start;

    end = load<U32>(base, queue::endslot);
    check = end;
    first = load<U32>(base, queue::firstslot);
    if (check == first) {
        countfield = base + queue::recordcount;
        end = first;
        goto reset;
    }
    countfield = base + queue::recordcount;
    offset = load<U32>(base, queue::startoffset);
    index = udiv(offset, statearrays::perblock);
    slot = first + (index << 2);
    item = load<U32>(slot, 0) +
           ((offset - index * statearrays::perblock) * statearrays::statesize);
    check = item;
    offset = load<U32>(base, queue::recordcount) + offset;
    index = udiv(offset, statearrays::perblock);
    stop = load<U32>(first + (index << 2), 0) +
           ((offset - index * statearrays::perblock) * statearrays::statesize);
    if (check == stop) goto reset;
    do {
        pairdata = load<U32>(item, 28);
        if (pairdata) {
            store<U32>(item, 32, pairdata);
            freeblock(pairdata);
        }
        recorddata = load<U32>(item, 16);
        if (recorddata) {
            store<U32>(item, 20, recorddata);
            freeblock(recorddata);
        }
        item = item + statearrays::statesize;
        if ((item - load<U32>(slot, 0)) == statearrays::blockbytes) {
            item = load<U32>(slot, 4);
            slot = slot + 4u;
        }
    } while (item != stop);
    first = load<U32>(base, queue::firstslot);
    end = load<U32>(base, queue::endslot);
reset:;
    store<U32>(countfield, 0, 0u);
    bytes = end - first;
    if (bytes > 8u) {
        do {
            freeblock(load<U32>(first, 0));
            first = load<U32>(base, queue::firstslot) + 4u;
            store<U32>(base, queue::firstslot, first);
            bytes = load<U32>(base, queue::endslot) - first;
            check = bytes;
        } while (check > 8u);
    }
    start = statearrays::perblock / 2u;
    switch (((bytes >> 2) - 1u)) {
        case 0: goto setoffset;
        case 1: goto two;
        default: goto finished;
    }
two:;
    start = statearrays::perblock;
setoffset:;
    store<U32>(base, queue::startoffset, start);
finished:;
}

// 原函式 1997
void extendstateblocks(U32 base) {
    using queue = statearrays::blockqueue_layout;
    U32 end = 0, first = 0, dest = 0, cursor = 0, frame = 0, buffer = 0;
    U32 allocation;
    U32 oldslot = 0, used = 0, limit = 0, bytes = 0, prefix = 0;
    U32 larger;
    U32 check;
    frame = clientmem::pushframe(32);
    end = load<U32>(base, queue::startoffset);
    // 前端有完整的閒置區塊，直接移到尾端。
    if (end >= statearrays::perblock) {
        store<U32>(base, queue::startoffset, end - statearrays::perblock);
        if (!statearrays::rotateblock(base)) goto overflow;
        goto finish;
    }
    cursor = load<U32>(base, queue::endslot);
    first = S32(cursor - load<U32>(base, queue::firstslot)) >> 2;
    check = first;
    end = load<U32>(base, queue::tablelimit);
    dest = load<U32>(base, queue::blocktable);
    buffer = end - dest;
    // 指標表還有空槽。若空槽都在前端，先插入再輪轉。
    if (check < U32(S32(buffer) >> (2 & 31))) {
        if (end != cursor) {
            store<U32>(frame, 8, newblock(statearrays::blockbytes));
            pushblockback(base, (frame + 8u));
            goto finish;
        }
        store<U32>(frame, 8, newblock(statearrays::blockbytes));
        pushblockfront(base, (frame + 8u));
        if (!statearrays::rotateblock(base)) goto overflow;
        goto finish;
    }
    // 在堆疊上建立新表，先放新區塊，再由尾向前搬移舊區塊的位址。
    store<U32>(frame, 24, base + queue::tablelimit);
    end = U32(end == dest) ? 1u : U32(S32(buffer) >> (1 & 31));
    if (end >= 1073741824u) goto overflow;
    cursor = end << 2;
    allocation = newblock(cursor);
    store<U32>(frame, 8, allocation);
    first = allocation + (first << 2);
    store<U32>(frame, 16, first);
    store<U32>(frame, 20, (allocation + cursor));
    store<U32>(frame, 12, first);
    store<U32>(frame, 4, newblock(statearrays::blockbytes));
    pushblockback((frame + 8u), (frame + 4u));
    cursor = load<U32>(frame, 12);
    oldslot = load<U32>(base, queue::endslot);
        if (oldslot == load<U32>(base, queue::firstslot)) goto install;
    do {
        if (load<U32>(frame, 8) != cursor) {
            buffer = cursor;
            goto prepend;
        }
        first = load<U32>(frame, 16);
        check = first;
        end = load<U32>(frame, 20);
        if (check < end) {
            end = statearrays::halfshift(end - first, 2u);
            buffer = first + end;
            if (first == cursor) {
                first = cursor;
                goto shifted;
            }
            dest = first - cursor;
            buffer = buffer - dest;
            check = buffers447(buffer, cursor, dest);
        shifted:;
            store<U32>(frame, 12, buffer);
            store<U32>(frame, 16, (end + first));
            goto prepend;
        }
        end = U32(end == cursor) ? 1u : U32(S32((end - cursor)) >> (1 & 31));
        if (end >= 1073741824u) goto overflow;
        dest = end << 2;
        larger = newblock(dest);
        limit = larger + dest;
        buffer = larger + ((end + 3u) & 4294967292u);
        dest = buffer;
        check = dest;
        if (first == cursor) goto installlarger;
        used = first - cursor;
        bytes = used & 4294967292u;
        dest = 0u;
        first = buffer;
        end = cursor;
        used = used - 4u;
        prefix = ((used >> 2) + 1u) & 7u;
        if (prefix) {
            do {
                store<U32>(first, 0, load<U32>(end, 0));
                end = end + 4u;
                first = first + 4u;
                ++dest;
                check = dest;
            } while (check != prefix);
        }
        dest = buffer + bytes;
        if (used < 28u) goto installlarger;
        do {
            statearrays::copyeight(first, end);
            end = end + 32u;
            first = first + 32u;
            check = first;
        } while (check != dest);
    installlarger:;
        store<U32>(frame, 20, limit);
        store<U32>(frame, 16, dest);
        store<U32>(frame, 12, buffer);
        store<U32>(frame, 8, larger);
        if (!cursor) goto prepend;
        freeblock(cursor);
    prepend:;
        oldslot = oldslot - 4u;
        store<U32>((buffer - 4u), 0u, load<U32>(oldslot, 0));
        cursor = load<U32>(frame, 12) - 4u;
        store<U32>(frame, 12, cursor);
    } while (oldslot != load<U32>(base, queue::firstslot));
    goto install;
overflow:;
    browserhooks413();
    __builtin_trap();
install:;
    first = load<U32>(frame, 8);
    store<U32>(base, queue::firstslot, cursor);
    end = load<U32>(base, queue::blocktable);
    store<U32>(base, queue::blocktable, first);
    store<U32>(base, queue::endslot, load<U32>(frame, 16));
    store<U32>(base, queue::tablelimit, load<U32>(frame, 20));
    if (!end) goto finish;
    freeblock(end);
finish:;
    clientmem::popframe(frame, 32);
}

// 原函式 2013
void owners2013(U32 input) {
    U32 word0;
    textview{input, 660}.release();
    word0 = owners370((input + 8u));
}

// 原函式 2018
U32 owners2018(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    frame = clientmem::pushframe(464);
    store<U8>(frame, 444, 0u);
    store<U8>(frame, 16, 0u);
    if (load<U8>(5440140u, 0)) {
        store<U8>(frame, 422, 0u);
        store<U32>(frame, 392, (frame + 328u));
        store<U32>(frame, 316, (frame + 284u));
        store<U64>(frame, 396, 137438953472ull);
        store<U64>(frame, 320, 274877906944ull);
        store<U8>(frame, 440, 0u);
        store<U8>(frame, 432, 0u);
        store<U16>(frame, 420, 0u);
        store<U32>(frame, 416, 4294967295u);
        store<U16>(frame, 404, 0u);
        store<U64>(frame, 276, 274877906944ull);
        store<U8>(frame, 436, 0u);
        store<U8>(frame, 424, 0u);
        store<U64>(frame, 408, 4ull);
        value3 = frame + 16u;
        store<U32>(frame, 272, value3);
        value5 = browserhooks546(value3, 5439712u);
        value6 = frame + 424u;
        value3 = load<U8>(frame, 432);
        if (value3 == U32(load<U8>(5440128u, 0))) {
            if (!value3) goto done7;
            value4 = load<U32>(5440120u, 0);
            if (value4) {
                store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
            }
            value3 = load<U32>(frame, 424);
            store<U32>(frame, 424, value4);
            if (!value3) goto done10;
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value4 - 1u));
            if (value4 != 1u) goto done10;
            indirect371((value3 + 4u));
            freeblock(value3);
        done10:;
            store<U16>(value5, 412, U32(load<U16>(5440124u, 0)));
            store<U8>(frame, 444, 1u);
            if (load<U8>(frame, 432)) goto done4;
            goto done5;
        }
        if (value3) {
            value3 = load<U32>(frame, 424);
            if (!value3) goto done11;
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value4 - 1u));
            if (value4 != 1u) goto done11;
            indirect371((value3 + 4u));
            freeblock(value3);
        done11:;
            store<U8>(frame, 432, 0u);
        done7:;
            store<U8>(frame, 444, 1u);
            goto done5;
        }
        value3 = load<U32>(5440120u, 0);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        }
        store<U32>(frame, 424, value3);
        store<U16>(value5, 412, U32(load<U16>(5440124u, 0)));
        store<U8>(frame, 444, 1u);
        store<U8>(frame, 432, 1u);
        goto done4;
    done5:;
        owners471((frame + 456u), value5, 0u);
        if (!load<U8>(frame, 432)) goto done13;
        value3 = load<U32>(frame, 424);
        if (!value3) goto done13;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done13;
        indirect371((value3 + 4u));
        freeblock(value3);
    done13:;
        store<U32>(frame, 424, load<U32>(frame, 456));
        store<U32>(frame, 456, 0u);
        store<U16>(value5, 412, U32(load<U16>(frame, 460)));
        store<U8>(frame, 432, 1u);
    done4:;
        store<F32>(frame, 448, load<F32>(arg1, 0));
        store<F32>(frame, 452, load<F32>(arg1, 4));
        store<U64>(frame, 8, load<U64>(frame, 448));
        word0 = 0u;
        if (!(browserhooks949(value6, (frame + 8u)))) goto done2;
    }
    word0 = 1u;
done2:;
    value5 = word0;
    if (!load<U8>(frame, 444)) goto done14;
    if (!load<U8>(frame, 440)) goto done15;
    value3 = load<U32>(frame, 436);
    if (value3 == 4294967295u) goto done15;
    releasepathid(value3);
    store<U32>(frame, 436, 4294967295u);
done15:;
    if (!load<U8>(frame, 432)) goto done16;
    value3 = load<U32>(frame, 424);
    if (!value3) goto done16;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done16;
    indirect371((value3 + 4u));
    freeblock(value3);
done16:;
    if (!(U32(load<U8>(frame, 400)) & 1u)) goto done17;
    value3 = load<U32>(frame, 392);
    if (!value3) goto done17;
    freeblock(value3);
done17:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done18;
    value3 = load<U32>(frame, 316);
    if (!value3) goto done18;
    freeblock(value3);
done18:;
    if (!(U32(load<U8>(frame, 280)) & 1u)) goto done14;
    value3 = load<U32>(frame, 272);
    if (!value3) goto done14;
    freeblock(value3);
done14:;
    value3 = 0u;
    if (value5) {
        value5 = arg2 + 412u;
        if (!load<U8>(arg2, 420)) {
            owners471((frame + 16u), (arg2 + 4u), 0u);
            if (!load<U8>(arg2, 420)) goto done21;
            value3 = load<U32>(value5, 0);
            if (!value3) goto done21;
            value4 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value4 - 1u));
            if (value4 != 1u) goto done21;
            indirect371((value3 + 4u));
            freeblock(value3);
        done21:;
            value3 = load<U32>(frame, 16);
            store<U32>(frame, 16, 0u);
            store<U32>(arg2, 412, value3);
            value3 = U32(load<U16>(frame, 20));
            store<U8>(arg2, 420, 1u);
            store<U16>(arg2, 416, value3);
        }
        store<F32>(frame, 16, load<F32>(arg1, 0));
        store<F32>(frame, 20, load<F32>(arg1, 4));
        store<U64>(frame, 0, load<U64>(frame, 16));
        value3 = browserhooks949(value5, frame);
    }
    clientmem::popframe(frame, 464);
    return value3;
}

// 原函式 2020
void owners2020(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word2;
    U32 copydest;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, real0, real1, real2, real3;
    frame = clientmem::pushframe(256);
    if (load<U8>(arg1, 208)) goto done2;
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    store<U32>(frame, 52, 4294967295u);
    value2 = frame + 64u;
    store<U32>(frame, 44, value2);
    store<U32>(frame, 40, (frame + 8u));
    store<U32>(frame, 36, value2);
    store<U32>(frame, 32, (frame + 52u));
    store<U32>(frame, 56, (frame + 32u));
    recordwriters1446((frame + 56u), arg1, (arg1 + 52u));
    word0 = copymemory((arg1 + 64u), value2, 144u);
    if (load<U8>(arg1, 208)) goto done2;
    store<U8>(arg1, 208, 1u);
done2:;
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value3, 16));
    store<U64>(frame, 16, load<U64>(value3, 8));
    store<U64>(frame, 8, load<U64>(value3, 0));
    value19 = load<F32>(arg1, 68);
    value2 = load<U32>(arg1, 60);
    switch ((value2 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value14 = load<F32>(arg1, 108);
    real0 = 0.0f;
    goto done3;
done5:;
    value14 = load<F32>(arg1, 108);
    real0 = (value19 * 0.5f) - (value14 * 0.5f);
    goto done3;
done4:;
    value14 = load<F32>(arg1, 108);
    real0 = value19 - value14;
done3:;
    value11 = real0;
    value16 = load<F32>(arg2, 28);
    real0 = value16;
    value15 = load<F32>(arg1, 104);
    value12 = load<F32>(arg1, 88);
    real1 = U32(value12 > value15) ? value15 : value12;
    value12 = load<F32>(arg2, 44) + 0.0f;
    real2 = value12;
    if (real0 > (real1 + real2)) goto done7;
    if ((value16 + load<F32>(arg2, 36)) < value12) goto done7;
    value16 = load<F32>(arg2, 32);
    real0 = value16;
    value12 = value11 + load<F32>(arg2, 48);
    real1 = value12;
    value13 = load<F32>(arg1, 92);
    real3 = value13;
    if (real0 > (real1 + (U32(value13 > value14) ? value14 : real3))) goto done7;
    if ((value16 + load<F32>(arg2, 40)) < value12) goto done7;
    value13 = load<F32>(value3, 20);
    value18 = value13 * 0.0f;
    value20 = load<F32>(value3, 4);
    value17 = value20 * 0.0f;
    value15 = load<F32>(value3, 12);
    value14 = value18 + (value17 + value15);
    store<F32>(value3, 12, value14);
    value21 = load<F32>(value3, 16);
    value22 = value21 * 0.0f;
    value23 = load<F32>(value3, 0);
    value24 = value23 * 0.0f;
    value16 = load<F32>(value3, 8);
    value12 = value22 + (value24 + value16);
    store<F32>(value3, 8, value12);
    value13 = value13 + (value17 + (value11 * value15));
    store<F32>(value3, 20, value13);
    value17 = value21 + (value24 + (value11 * value16));
    store<F32>(value3, 16, value17);
    value15 = value18 + (value20 + (value15 * 0.0f));
    store<F32>(value3, 4, value15);
    value16 = value22 + (value23 + (value16 * 0.0f));
    store<F32>(value3, 0, value16);
    store<U64>(frame, 80, load<U64>(value3, 16));
    store<U64>(frame, 72, load<U64>(value3, 8));
    store<U64>(frame, 64, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value18 = value15 * 0.0f;
    value20 = value14 * 0.0f;
    store<F32>(value3, 20, (value13 + (value18 + value20)));
    value21 = value16 * 0.0f;
    value22 = value12 * 0.0f;
    store<F32>(value3, 16, (value17 + (value21 + value22)));
    value13 = value13 * 0.0f;
    store<F32>(value3, 12, (value13 + (value18 + value14)));
    value14 = value17 * 0.0f;
    store<F32>(value3, 8, (value14 + (value21 + value12)));
    store<F32>(value3, 4, (value13 + (value15 + value20)));
    store<F32>(value3, 0, (value14 + (value16 + value22)));
    paths401(arg1, value3);
    store<U64>(value3, 16, load<U64>(frame, 80));
    store<U64>(value3, 8, load<U64>(frame, 72));
    store<U64>(value3, 0, load<U64>(frame, 64));
    store<U8>(value3, 48, 1u);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value13 = load<F32>(value2, 16);
    value15 = load<F32>(value2, 0);
    value14 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value13 + ((value15 * -0.0f) - (value14 * value11))));
    value17 = load<F32>(value2, 20);
    value18 = value17 * 0.0f;
    value16 = load<F32>(value2, 4);
    value12 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value18 + ((value16 * 0.0f) + value12)));
    value13 = value13 * 0.0f;
    store<F32>(value2, 8, (value13 + (value14 + (value15 * 0.0f))));
    store<F32>(value2, 0, (value13 + (value15 + (value14 * 0.0f))));
    store<F32>(value2, 20, (value17 + ((value16 * -0.0f) - (value12 * value11))));
    store<F32>(value2, 4, (value18 + (value16 + (value12 * 0.0f))));
    value2 = load<U32>(arg1, 60);
    value15 = load<F32>(arg1, 104);
done7:;
    value16 = value15 + 0.0f;
    switch ((value2 - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done11;
    }
done11:;
    value11 = load<F32>(arg1, 148);
    real0 = 0.0f;
    goto done8;
done10:;
    value11 = load<F32>(arg1, 148);
    real0 = (value19 * 0.5f) - (value11 * 0.5f);
    goto done8;
done9:;
    value11 = load<F32>(arg1, 148);
    real0 = value19 - value11;
done8:;
    value15 = real0;
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    value14 = load<F32>(arg1, 144);
    value13 = load<F32>(arg1, 128);
    real1 = U32(value13 > value14) ? value14 : value13;
    value13 = load<F32>(arg2, 44) + value16;
    real2 = value13;
    if (real0 > (real1 + real2)) goto done12;
    if ((value12 + load<F32>(arg2, 36)) < value13) goto done12;
    value12 = load<F32>(arg2, 32);
    real0 = value12;
    value13 = value15 + load<F32>(arg2, 48);
    real1 = value13;
    value17 = load<F32>(arg1, 132);
    real3 = value17;
    if (real0 > (real1 + (U32(value11 < value17) ? value11 : real3))) goto done12;
    if ((value12 + load<F32>(arg2, 40)) < value13) goto done12;
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value17 = load<F32>(value2, 16);
    value11 = load<F32>(value2, 0);
    value14 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value17 + ((value11 * value16) + (value15 * value14))));
    value18 = load<F32>(value2, 20);
    value20 = value18 * 0.0f;
    value12 = load<F32>(value2, 4);
    value13 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value20 + ((value12 * 0.0f) + value13)));
    value17 = value17 * 0.0f;
    store<F32>(value2, 8, (value17 + (value14 + (value11 * 0.0f))));
    store<F32>(value2, 0, (value17 + (value11 + (value14 * 0.0f))));
    store<F32>(value2, 20, (value18 + ((value12 * value16) + (value15 * value13))));
    store<F32>(value2, 4, (value20 + (value12 + (value13 * 0.0f))));
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value17 = load<F32>(value2, 16);
    value11 = load<F32>(value2, 0);
    value18 = -value16;
    value14 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value17 + ((value11 * value18) - (value14 * value15))));
    value20 = load<F32>(value2, 20);
    value21 = value20 * 0.0f;
    value12 = load<F32>(value2, 4);
    value13 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value21 + ((value12 * 0.0f) + value13)));
    value17 = value17 * 0.0f;
    store<F32>(value2, 8, (value17 + (value14 + (value11 * 0.0f))));
    store<F32>(value2, 0, (value17 + (value11 + (value14 * 0.0f))));
    store<F32>(value2, 20, (value20 + ((value12 * value18) - (value13 * value15))));
    store<F32>(value2, 4, (value21 + (value12 + (value13 * 0.0f))));
    value2 = load<U32>(arg1, 60);
    value14 = load<F32>(arg1, 144);
done12:;
    value16 = value14 + value16;
    switch ((value2 - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        default: goto done16;
    }
done16:;
    value11 = load<F32>(arg1, 188);
    real0 = 0.0f;
    goto done13;
done15:;
    value11 = load<F32>(arg1, 188);
    real0 = (value19 * 0.5f) - (value11 * 0.5f);
    goto done13;
done14:;
    value11 = load<F32>(arg1, 188);
    real0 = value19 - value11;
done13:;
    value14 = real0;
    value19 = load<F32>(arg2, 28);
    real0 = value19;
    value12 = load<F32>(arg2, 44) + value16;
    real1 = value12;
    value13 = load<F32>(arg1, 184);
    real2 = value13;
    value15 = load<F32>(arg1, 168);
    real3 = value15;
    if (real0 > (real1 + (U32(value13 < value15) ? real2 : real3))) goto done17;
    if ((value19 + load<F32>(arg2, 36)) < value12) goto done17;
    value12 = load<F32>(arg2, 32);
    real0 = value12;
    value13 = value14 + load<F32>(arg2, 48);
    real1 = value13;
    value19 = load<F32>(arg1, 172);
    real3 = value19;
    if (real0 > (real1 + (U32(value11 < value19) ? value11 : real3))) goto done17;
    if ((value12 + load<F32>(arg2, 40)) < value13) goto done17;
    value5 = load<U32>(arg1, 52);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value18 = load<F32>(value2, 16);
    value11 = load<F32>(value2, 0);
    value12 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value18 + ((value11 * value16) + (value14 * value12))));
    value20 = load<F32>(value2, 20);
    value21 = value20 * 0.0f;
    value13 = load<F32>(value2, 4);
    value17 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value21 + ((value13 * 0.0f) + value17)));
    value18 = value18 * 0.0f;
    store<F32>(value2, 8, (value18 + (value12 + (value11 * 0.0f))));
    store<F32>(value2, 0, (value18 + (value11 + (value12 * 0.0f))));
    store<F32>(value2, 20, (value20 + ((value13 * value16) + (value14 * value17))));
    store<F32>(value2, 4, (value21 + (value13 + (value17 * 0.0f))));
    value11 = value15;
    if (load<U8>(value5, 4)) goto done19;
    value12 = load<F32>(value5, 2808);
    value11 = (value12 + 5.0f) + 5.0f;
    if (load<U8>(value5, 5)) {
        value6 = load<U32>(value5, 652);
        if (!value6) goto done20;
        arg1 = load<U32>(value5, 660);
        value7 = arg1 + (value6 * 52u);
        value13 = F32((F64(value12) * 0.65));
        do {
            if (load<F32>(arg1, 44) == value13) goto done23;
            store<F32>(arg1, 44, value13);
            if (load<U8>(arg1, 4)) {
                store<U8>(arg1, 4, 0u);
            }
            if (!load<U8>(arg1, 16)) goto done23;
            store<U8>(arg1, 16, 0u);
        done23:;
            real0 = value12;
            real1 = paths389(arg1);
            real2 = load<F32>(arg1, 44);
            value18 = real2 * load<F32>(arg1, 40);
            value18 = value18 + value18;
            real2 = value18;
            if (__builtin_fabsf(real2) < 2147483648.0f) {
                word2 = __builtin_wasm_trunc_s_i32_f32(value18);
                goto done25;
            }
            word2 = 2147483648u;
        done25:;
            value17 = ((real0 + (real1 + (F32(S32((word2 << 1)))))) + 5.0f) + 5.0f;
            value11 = U32(value11 < value17) ? value17 : value11;
            arg1 = arg1 + 52u;
            word0 = arg1;
        } while (word0 != value7);
        goto done20;
    }
    arg1 = load<U32>(value5, 640);
    if (arg1 >= load<U32>(value5, 652)) goto done20;
    value12 = F32((F64(value12) * 0.65));
    real0 = value12;
    arg1 = load<U32>(value5, 660) + (arg1 * 52u);
    if (real0 == load<F32>(arg1, 44)) goto done27;
    store<F32>(arg1, 44, value12);
    if (load<U8>(arg1, 4)) {
        store<U8>(arg1, 4, 0u);
    }
    if (!load<U8>(arg1, 16)) goto done27;
    store<U8>(arg1, 16, 0u);
done27:;
    real0 = value11;
    real1 = paths389(arg1);
    real2 = load<F32>(arg1, 44);
    value13 = real2 * load<F32>(arg1, 40);
    value13 = value13 + value13;
    real2 = value13;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done29;
    }
    word2 = 2147483648u;
done29:;
    value11 = real0 + (real1 + (F32(S32((word2 << 1)))));
done20:;
    if (!U32(value11 > value15)) goto done19;
    savecanvas(load<U32>(value2, 228));
    arg1 = copymemory(((frame + 64u) | 4u), value2, 184u);
    beginpath(load<U32>(value2, 228));
    value11 = load<F32>(value5, 2808);
    applytransform(value2);
    word0 = load<U32>(value2, 228);
    rectpath(word0, 0.0f, 0.0f, value15, (U32(value11 < value19) ? value11 : value19));
    clippath(load<U32>(value2, 228));
    paths2019((value5 + 8u), value2, value15, load<F32>(value5, 2808));
    arg1 = copymemory(value2, arg1, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    goto done18;
done19:;
    paths2019((value5 + 8u), value2, value11, load<F32>(value5, 2808));
done18:;
    arg1 = load<U32>(5438096u, 0);
    if (arg1 == (value5 + 8u)) goto done32;
    if (arg1 == (value5 + 664u)) goto done32;
    if (arg1 == (value5 + 1448u)) goto done32;
    if (!(arg1 != (value5 + 2104u))) {
    done32:;
        value11 = load<F32>(value2, 16);
        value19 = load<F32>(value2, 0);
        value12 = load<F32>(value2, 8);
        real1 = load<F32>(value2, 20);
        real2 = load<F32>(value2, 4) * 0.0f;
        value13 = real1 + (real2 + (load<F32>(value2, 12) * 0.0f));
        store<F32>((value5 + 2788u), 0u, value13);
        value11 = value11 + ((value19 * 0.0f) + (value12 * 0.0f));
        store<F32>(value5, 2784, value11);
        value19 = load<F32>(value2, 16);
        value12 = load<F32>(value2, 8);
        value17 = load<F32>(value2, 0);
        value18 = load<F32>(value2, 20);
        value20 = load<F32>(value2, 12);
        value21 = load<F32>(value2, 4);
        store<F32>(value5, 2800, value15);
        store<F32>((value5 + 2796u), 0u, ((value18 + (value21 + value20)) - value13));
        store<F32>(value5, 2792, ((value19 + (value17 + value12)) - value11));
        value6 = load<U32>(value5, 2804);
        arg1 = load<U32>(value6, 4);
        word0 = arg1;
        value7 = load<U32>(value6, 0);
        value8 = value7 + 1u;
        if (word0 >= value8) {
            value2 = load<U32>(value6, 8);
            goto done33;
        }
        value2 = arg1 ? (arg1 << 1) : 16u;
        do {
            arg1 = value2;
            value2 = arg1 << 1;
        } while (arg1 < value8);
        value9 = load<U32>(value6, 8);
        value2 = allocblock((arg1 << 2));
        copydest = copymemory(value2, value9, (value7 << 2));
        freeblock(value9);
        store<U32>(value6, 8, copydest);
        store<U32>(value6, 4, arg1);
    done33:;
        store<U32>((value2 + (value7 << 2)), 0u, value5);
        store<U32>(value6, 0, value8);
    }
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value12 = load<F32>(arg1, 16);
    value11 = load<F32>(arg1, 0);
    value13 = -value16;
    value15 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value12 + ((value11 * value13) - (value15 * value14))));
    value17 = load<F32>(arg1, 20);
    value18 = value17 * 0.0f;
    value19 = load<F32>(arg1, 4);
    value16 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value18 + ((value19 * 0.0f) + value16)));
    value12 = value12 * 0.0f;
    store<F32>(arg1, 8, (value12 + (value15 + (value11 * 0.0f))));
    store<F32>(arg1, 0, (value12 + (value11 + (value15 * 0.0f))));
    store<F32>(arg1, 20, (value17 + ((value19 * value13) - (value16 * value14))));
    store<F32>(arg1, 4, (value18 + (value19 + (value16 * 0.0f))));
done17:;
    store<U64>(value3, 0, load<U64>(frame, 8));
    store<U64>(value3, 16, load<U64>(frame, 24));
    store<U64>(value3, 8, load<U64>(frame, 16));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 256);
}

// 原函式 2035
void owners2035(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, real0, real1;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 value23 = 0, word0, word1;
    U32 allocatedblock;
    value21 = load<U32>(arg2, 0);
    if (!value21) {
        goto done4;
    }
    value12 = load<F32>(arg3, 12);
    value15 = load<F32>(arg3, 8);
    value13 = load<F32>(arg3, 4);
    value14 = load<F32>(arg3, 0);
    do {
        if (value17 >= value18) {
            arg3 = value18 ? (value18 << 1) : 1u;
            do {
                value18 = arg3;
                arg3 = value18 << 1;
            } while (value17 >= value18);
            allocatedblock = allocblock((value18 * 40u));
            arg3 = copymemory(allocatedblock, value19, (value17 * 40u));
            freeblock(value19);
            value19 = arg3;
        }
        arg3 = value19 + (value17 * 40u);
        store<U64>(arg3, 0, 0ull);
        store<U64>(arg3, 32, 0ull);
        store<U64>(arg3, 24, 0ull);
        store<U64>(arg3, 16, 0ull);
        store<U64>(arg3, 8, 0ull);
        arg3 = value17 + 1u;
        value17 = arg3;
        word0 = value17;
    } while (arg3 != value21);
    arg3 = load<U32>(arg2, 0);
    if (!arg3) {
    done4:;
        goto done2;
    }
    value20 = load<U32>(arg2, 8);
    value23 = value20 + (arg3 << 5);
    value22 = 4294967295u;
    do {
        ++value22;
        arg2 = value19 + (value22 * 40u);
        store<F32>(arg2, 12, value12);
        store<F32>(arg2, 8, value15);
        store<F32>(arg2, 4, value13);
        store<F32>(arg2, 0, value14);
        owners789(value20, value14);
        value3 = 0.0f;
        value4 = 0.0f;
        value17 = load<U32>(value20, 20);
        if (value17) {
            arg3 = load<U32>(value20, 28);
            value17 = arg3 + (value17 * 48u);
            do {
                real0 = paths389(arg3);
                value16 = load<F32>(arg3, 44);
                value8 = value16 * load<F32>(arg3, 40);
                value8 = value8 + value8;
                real1 = value8;
                if (__builtin_fabsf(real1) < 2147483648.0f) {
                    word1 = __builtin_wasm_trunc_s_i32_f32(value8);
                    goto done12;
                }
                word1 = 2147483648u;
            done12:;
                value8 = real0 + (F32(S32((word1 << 1))));
                value3 = U32(value3 < value8) ? value8 : value3;
                value4 = value4 + (F32((F64(value16) * 1.4)));
                arg3 = arg3 + 48u;
                word0 = arg3;
            } while (word0 != value17);
        }
        store<F32>(arg2, 16, value3);
        store<F32>(arg2, 36, value4);
        store<F32>(arg2, 32, value3);
        store<F32>(arg2, 28, value4);
        store<F32>(arg2, 24, value3);
        store<F32>(arg2, 20, value4);
        value5 = U32(value3 > value5) ? value3 : value5;
        value6 = U32(value3 > value6) ? value3 : value6;
        value7 = U32(value3 > value7) ? value3 : value7;
        value10 = value4 + value10;
        value11 = value4 + value11;
        value9 = value4 + value9;
        value12 = __builtin_wasm_max_f32((value12 - value4), 0.0f);
        value13 = __builtin_wasm_max_f32((value13 - value4), 0.0f);
        value20 = value20 + 32u;
        word0 = value20;
    } while (word0 != value23);
done2:;
    store<U32>(arg1, 24, value21);
    store<F32>(arg1, 20, value11);
    store<F32>(arg1, 16, value6);
    store<F32>(arg1, 12, value10);
    store<F32>(arg1, 8, value5);
    store<F32>(arg1, 4, value9);
    store<F32>(arg1, 0, value7);
    store<U32>(arg1, 32, value19);
    store<U32>(arg1, 28, value18);
}

// 原函式 2045
void owners2045(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (load<U32>(arg1, 0) != value4) {
        value8 = load<U8>(value4, 4);
        if (!value8) goto done6;
        value2 = load<U32>((((value8 << 2) + value3) + 2884u), 0u);
        value6 = load<U8>(value2, 6);
        if (value6 > 2u) goto done6;
        value5 = load<U32>(arg2, 4);
        word0 = value5;
        value5 = ((3u - value6) & 255u) >> (U32(S32(value5) < 3) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) < S32(value5)) & U32((value5 + value6) > 2u)) goto done6;
        recordwriters2062(value2, value5, value4);
        arg1 = load<U32>(arg2, 4) - value5;
        store<U32>(arg2, 4, arg1);
        if (S32(arg1) >= 0) goto done2;
        word0 = (arg1 + U32(load<U8>(value2, 6))) + 1u;
        goto done3;
    done6:;
        value9 = load<U8>(value3, 6);
        if (value8 >= value9) goto done7;
        value2 = load<U32>((((value8 << 2) + value3) + 2892u), 0u);
        value5 = load<U8>(value2, 6);
        if (value5 > 2u) goto done7;
        value6 = load<U32>(arg2, 4);
        word0 = value6;
        value6 = ((3u - value5) & 255u) >> (U32(S32(value6) > 0) & 31);
        value6 = U32(value6 > 1u) ? value6 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value4, 6)) - value6))) & U32((value5 + value6) > 2u)) goto done7;
        recordwriters2061(value4, value6, value2);
        arg1 = load<U32>(arg2, 4);
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = arg1 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value9 != 3u) goto done4;
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, value3);
        owners2045(arg1, (frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(2904u);
    store<U32>(allocatedblock, 2888, value4);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value3);
    store<U32>(value4, 0, allocatedblock);
    store<U8>(value4, 4, 0u);
    store<U32>(arg1, 0, allocatedblock);
    value3 = allocatedblock;
done4:;
    value4 = load<U32>(arg2, 0);
    if (load<U8>(value4, 7)) {
        value2 = newblock(2888u);
        store<U32>(value2, 4, 50331648u);
        store<U32>(value2, 0, value3);
        recordwriters2044(value4, load<U32>(arg2, 4), value2);
        word0 = load<U32>(arg1, 4);
        if (word0 != load<U32>(arg2, 0)) goto done8;
        store<U32>(arg1, 4, value2);
        goto done8;
    }
    value2 = newblock(2904u);
    store<U32>(value2, 4, 0u);
    store<U32>(value2, 0, value3);
    recordwriters2044(value4, load<U32>(arg2, 4), value2);
done8:;
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = arg1 + (value3 ^ 4294967295u);
done3:;
    arg1 = word0;
    store<U32>(arg2, 0, value2);
    store<U32>(arg2, 4, arg1);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2047
void owners2047(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (load<U32>(arg1, 0) != value4) {
        value8 = load<U8>(value4, 4);
        if (!value8) goto done6;
        value2 = load<U32>((((value8 << 2) + value3) + 28612u), 0u);
        value6 = load<U8>(value2, 6);
        if (value6 > 2u) goto done6;
        value5 = load<U32>(arg2, 4);
        word0 = value5;
        value5 = ((3u - value6) & 255u) >> (U32(S32(value5) < 3) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) < S32(value5)) & U32((value5 + value6) > 2u)) goto done6;
        recordwriters2056(value2, value5, value4);
        arg1 = load<U32>(arg2, 4) - value5;
        store<U32>(arg2, 4, arg1);
        if (S32(arg1) >= 0) goto done2;
        word0 = (arg1 + U32(load<U8>(value2, 6))) + 1u;
        goto done3;
    done6:;
        value9 = load<U8>(value3, 6);
        if (value8 >= value9) goto done7;
        value2 = load<U32>((((value8 << 2) + value3) + 28620u), 0u);
        value5 = load<U8>(value2, 6);
        if (value5 > 2u) goto done7;
        value6 = load<U32>(arg2, 4);
        word0 = value6;
        value6 = ((3u - value5) & 255u) >> (U32(S32(value6) > 0) & 31);
        value6 = U32(value6 > 1u) ? value6 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value4, 6)) - value6))) & U32((value5 + value6) > 2u)) goto done7;
        recordwriters2055(value4, value6, value2);
        arg1 = load<U32>(arg2, 4);
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = arg1 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value9 != 3u) goto done4;
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, value3);
        owners2047(arg1, (frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(28632u);
    store<U32>(allocatedblock, 28616, value4);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value3);
    store<U32>(value4, 0, allocatedblock);
    store<U8>(value4, 4, 0u);
    store<U32>(arg1, 0, allocatedblock);
    value3 = allocatedblock;
done4:;
    value4 = load<U32>(arg2, 0);
    if (load<U8>(value4, 7)) {
        value2 = newblock(28616u);
        store<U32>(value2, 4, 50331648u);
        store<U32>(value2, 0, value3);
        recordwriters2046(value4, load<U32>(arg2, 4), value2);
        word0 = load<U32>(arg1, 4);
        if (word0 != load<U32>(arg2, 0)) goto done8;
        store<U32>(arg1, 4, value2);
        goto done8;
    }
    value2 = newblock(28632u);
    store<U32>(value2, 4, 0u);
    store<U32>(value2, 0, value3);
    recordwriters2046(value4, load<U32>(arg2, 4), value2);
done8:;
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = arg1 + (value3 ^ 4294967295u);
done3:;
    arg1 = word0;
    store<U32>(arg2, 0, value2);
    store<U32>(arg2, 4, arg1);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2049
void owners2049(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, frame = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 allocatedblock;
    U32 copydest2;
    U32 word1, word2;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, real1;
    frame = clientmem::pushframe(16);
    if (!(!load<U8>(arg2, 60))) goto branch2;
    value26 = load<F32>(arg3, 12);
    value28 = load<F32>(arg3, 8);
    value27 = load<F32>(arg3, 4);
    value29 = load<F32>(arg3, 0);
    store<U32>(arg2, 64, 0u);
    value16 = load<U32>(arg2, 12);
    if (value16) {
        do {
            if (value3 >= value9) {
                value4 = value9 ? (value9 << 1) : 1u;
                do {
                    value9 = value4;
                    value4 = value9 << 1;
                } while (value3 >= value9);
                allocatedblock = allocblock((value9 * 40u));
                copydest = copymemory(allocatedblock, value11, (value3 * 40u));
                freeblock(value11);
                value11 = copydest;
            }
            value4 = value11 + (value3 * 40u);
            store<U64>(value4, 0, 0ull);
            store<U64>(value4, 32, 0ull);
            store<U64>(value4, 24, 0ull);
            store<U64>(value4, 16, 0ull);
            store<U64>(value4, 8, 0ull);
            ++value3;
            word0 = value3;
        } while (word0 != value16);
    }
    value12 = load<U32>(arg2, 8);
    value13 = U32(load<U8>(value12, 6));
    word2 = load<U32>(arg2, 4);
    value4 = load<U32>(word2, 0);
    word1 = value12 == value4;
    if ((value13 ? 0u : word1)) goto done7;
repeat8:;
    value7 = value15;
    value21 = 0.0f;
    value23 = 0.0f;
repeat11:;
    value22 = value23;
    value3 = value11 + (value7 * 40u);
    store<F32>(value3, 12, value26);
    store<F32>(value3, 8, value28);
    store<F32>(value3, 4, value27);
    store<F32>(value3, 0, value29);
    value5 = load<U16>((value4 + (value6 * 960u)), 16u);
    store<U16>(frame, 6, value5);
    store<U16>(frame, 8, value5);
    word0 = value3;
    if (!(matchessearch((frame + 6u)))) goto done13;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done13;
    value8 = value5 >> 8;
    value10 = load<U32>((((value8 + ((value5 & 255u) * 10u)) << 2) + 5650824u), 0u);
    if (S32(value10) <= 0) goto done13;
    real1 = 7e+01f;
    if (!(S32((value10 - equippedcount(value5, value8))) > 0)) {
    done13:;
        real1 = 0.0f;
    }
    value20 = real1;
    store<F32>(word0, 16, real1);
    store<F32>(value3, 36, value20);
    store<F32>(value3, 32, value20);
    store<F32>(value3, 28, value20);
    store<F32>(value3, 24, value20);
    store<F32>(value3, 20, value20);
    value3 = value7 == value15;
    value23 = value22 + (value3 ? value20 : (value20 + 0.0f));
    if (value3) goto done16;
    if (!U32(value23 > load<F32>(arg3, 0))) goto done16;
    value10 = value7 - 1u;
    if (load<U8>(value4, 7)) {
        value8 = value6 - 1u;
        value3 = value4;
        if (S32(value6) > 0) {
            value5 = value4;
            goto done9;
        }
        do {
            value5 = load<U32>(value3, 0);
            if (!(!load<U8>(value5, 7))) goto branch20;
            value6 = value3;
            value3 = value5;
            value6 = load<U8>(value6, 4);
            word0 = value6;
        } while (!word0);
        goto done10;
    branch20:;
        value5 = value4;
        goto done9;
    }
    value5 = load<U32>(((value4 + (value6 << 2)) + 2888u), 0u);
    if (!load<U8>(value5, 7)) {
        do {
            word0 = (value5 + (U32(load<U8>(value5, 6)) << 2)) + 2888u;
            value5 = load<U32>(word0, 0);
            word0 = value5;
        } while (!load<U8>(word0, 7));
    }
    value8 = U32(load<U8>(value5, 6)) - 1u;
    goto done9;
done16:;
    value10 = U32(value20 > value21);
    value5 = value6 + 1u;
    if (load<U8>(value4, 7)) {
        value3 = value4;
        word0 = value3;
        if (U32(load<U8>(word0, 6)) != value5) {
            value6 = value5;
            goto done23;
        }
        do {
            value8 = load<U32>(value3, 0);
            if (!(!load<U8>(value8, 7))) goto branch28;
            value6 = load<U8>(value3, 4);
            word0 = value6;
            value3 = value8;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done24;
    branch28:;
        value6 = value5;
        goto done23;
    }
    value3 = (value4 + (value5 << 2)) + 2888u;
    do {
        value4 = load<U32>(value3, 0);
        value3 = value4 + 2888u;
    } while (!load<U8>(value4, 7));
    value6 = 0u;
    goto done23;
done24:;
    value4 = value3;
done23:;
    value21 = value10 ? value20 : value21;
    ++value7;
    if (value4 != value12) goto repeat11;
    if (value6 != value13) goto repeat11;
    value8 = value13;
    value5 = value12;
    value10 = value7;
    value22 = value23;
    goto done9;
done10:;
    value8 = value6 - 1u;
done9:;
    value3 = load<U32>(arg2, 68);
    word0 = value3;
    value6 = load<U32>(arg2, 64);
    value17 = value6 + 1u;
    if (word0 >= value17) {
        value3 = load<U32>(arg2, 72);
        goto done30;
    }
    value3 = value3 ? (value3 << 1) : 4u;
    do {
        value4 = value3;
        value3 = value4 << 1;
    } while (value4 < value17);
    value18 = load<U32>(arg2, 72);
    value3 = allocblock((value4 << 4));
    copydest2 = copymemory(value3, value18, (value6 << 4));
    freeblock(value18);
    store<U32>(arg2, 72, copydest2);
    store<U32>(arg2, 68, value4);
done30:;
    value3 = value3 + (value6 << 4);
    store<F32>(value3, 12, value21);
    store<F32>(value3, 8, value22);
    store<U32>(value3, 4, value7);
    store<U32>(value3, 0, value15);
    store<U32>(arg2, 64, value17);
    value24 = U32(value22 > value24) ? value22 : value24;
    value25 = value25 + value21;
    if (U32(value5 == value12) & U32(value8 == value13)) goto done7;
    value22 = value26 - value21;
    value23 = value27 - value21;
    value7 = value8 + 1u;
    if (load<U8>(value5, 7)) {
        value3 = value5;
        word1 = value3;
        if (value7 != U32(load<U8>(word1, 6))) goto done34;
        do {
            value4 = load<U32>(value3, 0);
            if (load<U8>(value4, 7)) goto done34;
            value6 = load<U8>(value3, 4);
            word0 = value6;
            value3 = value4;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done33;
    }
    value3 = (value5 + (value7 << 2)) + 2888u;
    do {
        value4 = load<U32>(value3, 0);
        value3 = value4 + 2888u;
    } while (!load<U8>(value4, 7));
    value6 = 0u;
    goto done33;
done34:;
    value6 = value7;
    value4 = value5;
done33:;
    value26 = __builtin_wasm_max_f32(value22, 0.0f);
    value27 = __builtin_wasm_max_f32(value23, 0.0f);
    value15 = value10 + 1u;
    if (value4 != value12) goto repeat8;
    if (value6 != value13) goto repeat8;
done7:;
    store<F32>(arg2, 44, value25);
    store<F32>(arg2, 40, value24);
    store<F32>(arg2, 36, value25);
    store<F32>(arg2, 32, value24);
    store<F32>(arg2, 28, value25);
    store<F32>(arg2, 24, value24);
    if (load<U8>(arg2, 60)) {
        store<U32>(arg2, 48, 0u);
        freeblock(load<U32>(arg2, 56));
        goto done38;
    }
    store<U8>(arg2, 60, 1u);
done38:;
    store<U32>(arg2, 56, value11);
    store<U32>(arg2, 52, value9);
    store<U32>(arg2, 48, value16);
branch2:;
    store<U64>(arg1, 0, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 40));
    store<U64>(arg1, 8, load<U64>(arg2, 32));
    clientmem::popframe(frame, 16);
}

// 原函式 2057
void owners2057(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1, word2;
    value4 = arg2 + 8u;
    value3 = value4 + (U32(load<U8>(arg2, 6)) * 9536u);
    word1 = load<U32>(arg2, 0);
    value5 = word1 + (U32(load<U8>(arg2, 4)) * 9536u);
    store<U8>(value3, 0, U32(load<U8>(value5, 8)));
    recordwriters566((value3 + 8u), (value5 + 16u));
    word0 = arg3;
    word1 = 0u;
    value5 = load<U8>(arg3, 6);
    if (value5) {
        value3 = arg3 + 8u;
        value5 = value3 + (value5 * 9536u);
        value4 = ((U32(load<U8>(arg2, 6)) * 9536u) + value4) + 9536u;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            recordwriters566((value4 + 8u), (value3 + 8u));
            value4 = value4 + 9536u;
            value3 = value3 + 9536u;
            word2 = value3;
        } while (word2 != value5);
        word2 = load<U8>(arg3, 6);
        goto done2;
    }
    word2 = 0u;
done2:;
    actions877(word0, word1, word2);
    if (load<U8>(arg2, 7)) {
        value6 = U32(load<U8>(arg3, 6));
        goto done4;
    }
    value7 = arg2 + 28616u;
    value8 = arg3 + 28616u;
    value3 = 0u;
    do {
        value4 = value3 + 1u;
        value6 = value4 + U32(load<U8>(arg2, 6));
        value5 = load<U32>((value8 + (value3 << 2)), 0u);
        store<U32>((value7 + (value6 << 2)), 0u, value5);
        store<U32>(value5, 0, arg2);
        store<U8>(value5, 4, value6);
        value6 = load<U8>(arg3, 6);
        value5 = U32(value3 < value6);
        value3 = value4;
    } while (value5);
done4:;
    store<U8>(arg2, 6, ((value6 + U32(load<U8>(arg2, 6))) + 1u));
    store<U8>(arg3, 6, 0u);
    value8 = U32(load<U8>(arg2, 4));
    value7 = load<U32>(arg2, 0);
    value6 = U32(load<U8>(value7, 6));
    if (load<U8>(value7, 7)) {
        value4 = value8 + 1u;
        goto done7;
    }
    value4 = value8 + 1u;
    if (value4 >= value6) goto done7;
    value9 = value7 + 28616u;
    value3 = value4;
    do {
        value5 = value3 + 1u;
        value6 = load<U32>((value9 + (value5 << 2)), 0u);
        store<U32>((value9 + (value3 << 2)), 0u, value6);
        store<U8>(value6, 4, value3);
        value6 = load<U8>(value7, 6);
        word0 = value6;
        value3 = value5;
        word1 = value3;
    } while (word0 > word1);
done7:;
    value3 = value7 + 8u;
    recordwriters1034((value3 + (value4 * 9536u)), (value3 + (value6 * 9536u)), (value3 + (value8 * 9536u)));
    actions877(value7, (U32(load<U8>(value7, 6)) - 1u), 1u);
    store<U8>(value7, 6, (U32(load<U8>(value7, 6)) - 1u));
    if (!load<U8>(arg3, 7)) goto done10;
    if (load<U32>(arg1, 4) != arg3) goto done10;
    store<U32>(arg1, 4, arg2);
done10:;
    recordreaders1033(arg3);
    freeblock(arg3);
}

// 原函式 2058
void owners2058(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0;
    frame = clientmem::pushframe(9584);
    store<U8>(frame, 32, arg5);
    recordwriters566((frame + 40u), arg6);
    if (!load<U32>(arg2, 8)) goto branch4;
    arg5 = load<U32>(arg2, 4);
    word1 = arg5;
    if (arg3 == word1) {
        if (U32(load<U8>(arg5, 6)) == arg4) goto done10;
    }
    value9 = arg3 + (arg4 * 9536u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        word0 = arg5;
        if (!word0) goto done13;
        arg6 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value10 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
                value8 = arg6 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg6 = arg6 + 4u;
                word0 = arg6;
            } while (word0 != value10);
        }
        arg5 = arg5 & 3u;
        word0 = arg5;
        if (!word0) goto done13;
        do {
            store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
            ++arg6;
            ++value7;
            word0 = value7;
        } while (word0 != arg5);
    done13:;
        store<U8>(5708536u, 0, 1u);
    }
    value10 = load<U8>(frame, 32);
    arg5 = load<U8>(value9, 8);
    word0 = value10 < arg5;
    value9 = load<U32>(((value10 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    word1 = value9 < arg6;
    value7 = arg6 == value9;
    word2 = value7;
    if (!((word2 ? word0 : word1) != 1u)) {
    done10:;
        word2 = load<U32>(arg2, 0);
        word1 = arg3 == load<U32>(word2, 0);
        if ((arg4 ? 0u : word1)) goto done6;
        if (!load<U8>(arg3, 7)) goto done8;
        arg5 = arg3;
        value7 = arg4;
        if (S32(arg4) > 0) goto done7;
        arg6 = arg3;
        do {
            arg5 = load<U32>(arg6, 0);
            word0 = arg5;
            if (load<U8>(word0, 7)) {
                arg5 = arg3;
                value7 = arg4;
                goto done7;
            }
            value7 = arg6;
            arg6 = arg5;
            value7 = load<U8>(value7, 4);
            word0 = value7;
        } while (!word0);
        goto done7;
    }
    if (U32(value7 ? U32(arg5 < value10) : U32(arg6 < value9)) != 1u) goto done2;
    value7 = arg4 + 1u;
    if (load<U8>(arg3, 7)) {
        if (value7 != U32(load<U8>(arg3, 6))) goto done20;
        arg5 = arg3;
        do {
            arg4 = load<U32>(arg5, 0);
            word0 = arg4;
            if (load<U8>(word0, 7)) goto done20;
            arg6 = load<U8>(arg5, 4);
            word0 = arg6;
            arg5 = arg4;
            word1 = arg5;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done19;
    }
    arg5 = (arg3 + (value7 << 2)) + 28616u;
    do {
        arg4 = load<U32>(arg5, 0);
        arg5 = arg4 + 28616u;
    } while (!load<U8>(arg4, 7));
    arg6 = 0u;
    goto done19;
done20:;
    arg4 = arg3;
    arg6 = value7;
done19:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 == arg4) {
        if (arg6 == U32(load<U8>(arg3, 6))) goto done24;
    }
    arg3 = load<U8>((arg4 + (arg6 * 9536u)), 8u);
    word0 = value10 < arg3;
    arg3 = load<U32>(((arg3 << 2) + 5708060u), 0u);
    word1 = value9 < arg3;
    if (U32(U32(arg3 == value9) ? word0 : word1) != 1u) goto done5;
done24:;
    store<U32>(frame, 9572, arg6);
    store<U32>(frame, 9568, arg4);
    store<U64>(frame, 24, load<U64>(frame, 9568));
    owners1454((frame + 9576u), arg2, (frame + 24u), (frame + 32u));
    value15 = load<U64>(frame, 9576);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
    goto done2;
done8:;
    arg5 = load<U32>(((arg3 + (arg4 << 2)) + 28616u), 0u);
    word0 = arg5;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = (arg5 + (U32(load<U8>(arg5, 6)) << 2)) + 28616u;
            arg5 = load<U32>(word0, 0);
            word0 = arg5;
        } while (!load<U8>(word0, 7));
    }
    value7 = U32(load<U8>(arg5, 6));
done7:;
    value9 = ((value7 * 9536u) + arg5) - 9528u;
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        word0 = arg5;
        if (!word0) goto done29;
        value7 = 0u;
        arg6 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value10 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
                value8 = arg6 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg6 = arg6 + 4u;
                word0 = arg6;
            } while (word0 != value10);
        }
        arg5 = arg5 & 3u;
        word0 = arg5;
        if (!word0) goto done29;
        do {
            store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
            ++arg6;
            ++value7;
            word0 = value7;
        } while (word0 != arg5);
    done29:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(value9, 0);
    arg6 = load<U8>(frame, 32);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done5;
done6:;
    store<U32>(frame, 9572, arg4);
    store<U32>(frame, 9568, arg3);
    store<U64>(frame, 16, load<U64>(frame, 9568));
    owners1454((frame + 9576u), arg2, (frame + 16u), (frame + 32u));
    value15 = load<U64>(frame, 9576);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
    goto done2;
done5:;
    arg4 = arg2;
    word0 = arg4;
    if (!(load<U32>(word0, 8))) {
    branch4:;
        arg3 = newblock(9544u);
        store<U32>(arg3, 4, 16777216u);
        store<U32>(arg3, 0, arg3);
        store<U32>(arg2, 0, arg3);
        store<U32>(arg2, 4, arg3);
        arg4 = arg2;
    }
repeat33:;
    arg3 = load<U32>(arg4, 0);
    arg4 = load<U8>(arg3, 6);
    word0 = arg4;
    if (!word0) {
        arg4 = 0u;
        goto done34;
    }
    value12 = arg3 + 8u;
    value7 = U32(load<U8>(5708536u, 0));
    arg5 = 0u;
    do {
        value10 = S32((arg4 + arg5)) >> (1 & 31);
        value13 = value12 + (value10 * 9536u);
        if (!(value7 & 1u)) {
            arg6 = fillmemory(5708060u, 0u, 476u);
            sortpetals();
            value9 = load<U8>(5721065u, 0);
            word0 = value9;
            if (!word0) goto done38;
            value8 = 0u;
            value7 = 0u;
            if ((value9 - 1u) >= 3u) {
                value14 = value9 & 252u;
                do {
                    store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg6), 0u, value7);
                    value11 = value7 | 1u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg6), 0u, value11);
                    value11 = value7 | 2u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg6), 0u, value11);
                    value11 = value7 | 3u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg6), 0u, value11);
                    value7 = value7 + 4u;
                    word0 = value7;
                } while (word0 != value14);
            }
            value9 = value9 & 3u;
            word0 = value9;
            if (!word0) goto done38;
            do {
                store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg6), 0u, value7);
                ++value7;
                ++value8;
                word0 = value8;
            } while (word0 != value9);
        done38:;
            store<U8>(5708536u, 0, 1u);
        }
        value7 = 1u;
        word1 = arg5;
        arg5 = load<U8>(value13, 0);
        arg6 = load<U8>(frame, 32);
        word2 = arg5 < arg6;
        arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
        arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
        arg6 = U32(arg5 == arg6) ? word2 : U32(arg5 < arg6);
        arg5 = arg6 ? (value10 + 1u) : word1;
        word0 = arg5;
        arg4 = arg6 ? arg4 : value10;
        word1 = arg4;
    } while (word0 != word1);
done34:;
    if (!load<U8>(arg3, 7)) {
        arg4 = (arg3 + (arg4 << 2)) + 28616u;
        goto repeat33;
    }
    value15 = U64(arg3) | (U64(arg4) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg3, 6)) == arg4)) goto branch45;
        arg4 = U32(load<U8>(arg3, 4));
        arg3 = load<U32>(arg3, 0);
        word0 = arg3;
    } while (!load<U8>(word0, 7));
    goto done43;
branch45:;
    value9 = arg3 + (arg4 * 9536u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg5 = load<U8>(5721065u, 0);
        word0 = arg5;
        if (!word0) goto done47;
        value7 = 0u;
        arg6 = 0u;
        if ((arg5 - 1u) >= 3u) {
            value10 = arg5 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
                value8 = arg6 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg6 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg6 = arg6 + 4u;
                word0 = arg6;
            } while (word0 != value10);
        }
        arg5 = arg5 & 3u;
        word0 = arg5;
        if (!word0) goto done47;
        do {
            store<U32>(((U32(load<U8>((arg6 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg6);
            ++arg6;
            ++value7;
            word0 = value7;
        } while (word0 != arg5);
    done47:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(frame, 32);
    arg6 = load<U8>(value9, 8);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done2;
done43:;
    store<U64>(frame, 9568, value15);
    store<U64>(frame, 8, value15);
    owners1454((frame + 9576u), arg2, (frame + 8u), (frame + 32u));
    value15 = load<U64>(frame, 9576);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
done2:;
    store<U64>(arg1, 0, (U64(arg3) | (U64(arg4) << (32ull & 63))));
    word0 = indirect384((frame + 8640u));
    word0 = indirect384((frame + 7688u));
    word0 = indirect384((frame + 6736u));
    word0 = indirect384((frame + 5784u));
    word0 = indirect384((frame + 4832u));
    word0 = indirect384((frame + 3880u));
    word0 = indirect384((frame + 2928u));
    word0 = indirect384((frame + 1976u));
    word0 = indirect384((frame + 1024u));
    word0 = indirect384((frame + 72u));
    clientmem::popframe(frame, 9584);
}

// 原函式 2063
void owners2063(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    value6 = arg2 + 8u;
    value3 = value6 + (U32(load<U8>(arg2, 6)) * 960u);
    word1 = load<U32>(arg2, 0);
    value4 = word1 + (U32(load<U8>(arg2, 4)) * 960u);
    store<U8>(value3, 0, U32(load<U8>(value4, 8)));
    store<U16>(value3, 8, U32(load<U16>(value4, 16)));
    store<U16>(value3, 32, U32(load<U16>(value4, 40)));
    store<U8>(value3, 34, U32(load<U8>(value4, 42)));
    store<U32>((recordwriters367((value3 + 40u), (value4 + 48u))), 0u, 4428252u);
    store<U16>(value3, 668, U32(load<U16>(value4, 676)));
    recordwriters432((value3 + 672u), (value4 + 680u));
    store<F64>(value3, 952, load<F64>(value4, 960));
    value8 = arg3 + 8u;
    value3 = load<U8>(arg3, 6);
    word0 = value3;
    if (!word0) goto done2;
    value5 = value8 + (value3 * 960u);
    value3 = ((U32(load<U8>(arg2, 6)) * 960u) + value6) + 960u;
    value4 = value8;
    do {
        store<U8>(value3, 0, U32(load<U8>(value4, 0)));
        store<U16>(value3, 8, U32(load<U16>(value4, 8)));
        store<U16>(value3, 32, U32(load<U16>(value4, 32)));
        store<U8>(value3, 34, U32(load<U8>(value4, 34)));
        store<U32>((recordwriters367((value3 + 40u), (value4 + 40u))), 0u, 4428252u);
        store<U16>(value3, 668, U32(load<U16>(value4, 668)));
        recordwriters432((value3 + 672u), (value4 + 672u));
        store<F64>(value3, 952, load<F64>(value4, 952));
        value3 = value3 + 960u;
        value4 = value4 + 960u;
        word0 = value4;
    } while (word0 != value5);
    value4 = load<U8>(arg3, 6);
    if (!value4) goto done2;
    value3 = 0u;
    do {
        word0 = indirect384(((value8 + (value3 * 960u)) + 32u));
        ++value3;
        word0 = value3;
    } while (word0 != value4);
done2:;
    if (load<U8>(arg2, 7)) {
        value5 = U32(load<U8>(arg3, 6));
        goto done5;
    }
    value7 = arg2 + 2888u;
    value9 = arg3 + 2888u;
    value3 = 0u;
    do {
        value4 = value3 + 1u;
        value5 = value4 + U32(load<U8>(arg2, 6));
        value6 = load<U32>((value9 + (value3 << 2)), 0u);
        store<U32>((value7 + (value5 << 2)), 0u, value6);
        store<U32>(value6, 0, arg2);
        store<U8>(value6, 4, value5);
        value5 = load<U8>(arg3, 6);
        value6 = U32(value3 < value5);
        value3 = value4;
    } while (value6);
done5:;
    store<U8>(arg2, 6, ((value5 + U32(load<U8>(arg2, 6))) + 1u));
    store<U8>(arg3, 6, 0u);
    value9 = U32(load<U8>(arg2, 4));
    value7 = load<U32>(arg2, 0);
    value5 = U32(load<U8>(value7, 6));
    if (load<U8>(value7, 7)) {
        value4 = value9 + 1u;
        goto done8;
    }
    value4 = value9 + 1u;
    if (value4 >= value5) goto done8;
    value10 = value7 + 2888u;
    value3 = value4;
    do {
        value6 = value3 + 1u;
        value5 = load<U32>((value10 + (value6 << 2)), 0u);
        store<U32>((value10 + (value3 << 2)), 0u, value5);
        store<U8>(value5, 4, value3);
        value5 = load<U8>(value7, 6);
        word0 = value5;
        value3 = value6;
        word1 = value3;
    } while (word0 > word1);
done8:;
    value6 = value7 + 8u;
    word0 = value6;
    if (value4 != value5) {
        value5 = value6 + (value5 * 960u);
        value3 = value6 + (value4 * 960u);
        value4 = value6 + (value9 * 960u);
        do {
            value6 = indirect384((value4 + 32u));
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U16>(value4, 8, U32(load<U16>(value3, 8)));
            store<U8>(value6, 2, U32(load<U8>(value3, 34)));
            store<U16>(value6, 0, U32(load<U16>(value3, 32)));
            store<U32>((recordwriters367((value4 + 40u), (value3 + 40u))), 0u, 4428252u);
            store<U16>(value4, 668, U32(load<U16>(value3, 668)));
            recordwriters432((value4 + 672u), (value3 + 672u));
            store<F64>(value4, 952, load<F64>(value3, 952));
            value4 = value4 + 960u;
            value3 = value3 + 960u;
            word1 = value3;
        } while (word1 != value5);
        word1 = load<U8>(value7, 6);
        goto done11;
    }
    word1 = value5;
done11:;
    word0 = indirect384(((word0 + (word1 * 960u)) - 928u));
    store<U8>(value7, 6, (U32(load<U8>(value7, 6)) - 1u));
    if (load<U8>(arg3, 7)) {
        if (arg3 == load<U32>(arg1, 4)) {
            store<U32>(arg1, 4, arg2);
        }
        if (!load<U8>(arg3, 6)) goto done13;
        value3 = 0u;
        do {
            word0 = indirect384(((value8 + (value3 * 960u)) + 32u));
            ++value3;
            word0 = value3;
        } while (word0 < U32(load<U8>(arg3, 6)));
        goto done13;
    }
    if (!load<U8>(arg3, 6)) goto done13;
    value3 = 0u;
    do {
        word0 = indirect384(((value8 + (value3 * 960u)) + 32u));
        ++value3;
        word0 = value3;
    } while (word0 < U32(load<U8>(arg3, 6)));
done13:;
    freeblock(arg3);
}

// 原函式 2064
void owners2064(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    U32 word2;
    U64 value16 = 0;
    frame = clientmem::pushframe(1008);
    store<U8>(frame, 32, arg5);
    store<U16>(frame, 40, U32(load<U16>(arg6, 0)));
    value12 = frame + 64u;
    store<U16>(value12, 0, U32(load<U16>(arg6, 24)));
    store<U8>(frame, 66, U32(load<U8>(arg6, 26)));
    store<U32>((recordwriters367((frame + 72u), (arg6 + 32u))), 0u, 4428252u);
    store<U16>(frame, 700, U32(load<U16>(arg6, 660)));
    store<U64>(frame, 704, load<U64>(arg6, 664));
    store<U64>(frame, 712, load<U64>(arg6, 672));
    store<U64>(frame, 720, load<U64>(arg6, 680));
    store<U32>(frame, 728, load<U32>(arg6, 688));
    store<U8>(frame, 732, U32(load<U8>(arg6, 692)));
    value8 = frame + 736u;
    arg5 = load<U32>(arg6, 696);
    store<U32>(value8, 0, arg5);
    value10 = load<U32>(arg6, 704);
    store<U32>(frame, 744, value10);
    value7 = load<U32>(arg6, 700);
    store<U32>(frame, 740, value7);
    if (value10) {
        store<U32>(value10, 4, value8);
        value7 = load<U32>(frame, 740);
    }
    if (value7) {
        store<U32>(value7, 8, value8);
    }
    if (!arg5) goto done4;
    value7 = arg6 + 696u;
    word0 = value7;
    if (word0 == load<U32>(arg5, 4)) {
        store<U32>(arg5, 4, value8);
    }
    if (load<U32>(arg5, 8) != value7) goto done4;
    store<U32>(arg5, 8, value8);
done4:;
    store<U32>(arg6, 704, 0u);
    store<U64>(arg6, 696, 0ull);
    store<U64>(frame, 748, load<U64>(arg6, 708));
    store<U8>(frame, 764, U32(load<U8>(arg6, 724)));
    store<U64>(frame, 756, load<U64>(arg6, 716));
    store<U32>(frame, 776, (load<U32>((arg6 + 736u), 0u)));
    store<U64>(frame, 768, load<U64>(arg6, 728));
    store<U32>(arg6, 736, 0u);
    store<U64>(arg6, 728, 0ull);
    store<U64>(frame, 788, load<U64>(arg6, 748));
    store<U64>(frame, 780, load<U64>(arg6, 740));
    store<U64>(frame, 796, load<U64>(arg6, 756));
    store<U32>(frame, 804, load<U32>(arg6, 764));
    store<U64>(frame, 808, load<U64>(arg6, 768));
    store<U64>(frame, 816, load<U64>(arg6, 776));
    store<U8>(frame, 824, U32(load<U8>(arg6, 784)));
    store<U64>(frame, 828, load<U64>(arg6, 788));
    store<U32>(frame, 836, (load<U32>((arg6 + 796u), 0u)));
    store<U32>(arg6, 796, 0u);
    store<U64>(arg6, 788, 0ull);
    store<U64>(frame, 848, load<U64>(arg6, 808));
    store<U64>(frame, 840, load<U64>(arg6, 800));
    store<F32>(frame, 856, load<F32>(arg6, 816));
    store<U8>(frame, 876, U32(load<U8>(arg6, 836)));
    store<U64>(frame, 868, load<U64>(arg6, 828));
    store<U64>(frame, 860, load<U64>(arg6, 820));
    store<U32>(frame, 888, (load<U32>((arg6 + 848u), 0u)));
    store<U64>(frame, 880, load<U64>(arg6, 840));
    store<U64>(arg6, 840, 0ull);
    store<U32>(arg6, 848, 0u);
    store<U64>(frame, 900, load<U64>(arg6, 860));
    store<U64>(frame, 892, load<U64>(arg6, 852));
    store<F32>(frame, 908, load<F32>(arg6, 868));
    arg5 = load<U32>(arg6, 872);
    store<U32>(arg6, 872, 0u);
    store<U32>(frame, 912, arg5);
    store<U64>(frame, 916, load<U64>(arg6, 876));
    store<U64>(frame, 924, load<U64>(arg6, 884));
    store<U64>(frame, 932, load<U64>(arg6, 892));
    store<U64>(frame, 937, load<U64>(arg6, 897));
    store<U32>(frame, 948, load<U32>(arg6, 908));
    store<U32>(frame, 952, load<U32>(arg6, 912));
    store<U32>(frame, 956, load<U32>(arg6, 916));
    store<U32>(arg6, 916, 0u);
    store<U64>(arg6, 908, 0ull);
    store<U16>(frame, 976, U32(load<U16>(arg6, 936)));
    store<U64>(frame, 968, load<U64>(arg6, 928));
    store<U64>(frame, 960, load<U64>(arg6, 920));
    store<F64>(frame, 984, load<F64>(arg6, 944));
    if (!load<U32>(arg2, 8)) goto branch8;
    arg5 = load<U32>(arg2, 4);
    word1 = arg5;
    if (arg3 == word1) {
        if (U32(load<U8>(arg5, 6)) == arg4) goto done14;
    }
    value8 = arg3 + (arg4 * 960u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done17;
        value7 = 0u;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value9 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done17;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done17:;
        store<U8>(5708536u, 0, 1u);
    }
    value10 = load<U8>(frame, 32);
    arg5 = load<U8>(value8, 8);
    word0 = value10 < arg5;
    value8 = load<U32>(((value10 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    word1 = value8 < arg6;
    value7 = arg6 == value8;
    word2 = value7;
    if (!((word2 ? word0 : word1) != 1u)) {
    done14:;
        word2 = load<U32>(arg2, 0);
        word1 = arg3 == load<U32>(word2, 0);
        if ((arg4 ? 0u : word1)) goto done10;
        if (!load<U8>(arg3, 7)) goto done12;
        arg6 = arg3;
        value7 = arg4;
        word0 = value7;
        if (S32(word0) > 0) goto done11;
        arg5 = arg3;
        do {
            arg6 = load<U32>(arg5, 0);
            word0 = arg6;
            if (load<U8>(word0, 7)) {
                arg6 = arg3;
                value7 = arg4;
                goto done11;
            }
            value7 = arg5;
            arg5 = arg6;
            value7 = load<U8>(value7, 4);
            word0 = value7;
        } while (!word0);
        goto done11;
    }
    if (U32(value7 ? U32(arg5 < value10) : U32(arg6 < value8)) != 1u) goto done6;
    value7 = arg4 + 1u;
    if (load<U8>(arg3, 7)) {
        if (value7 != U32(load<U8>(arg3, 6))) goto done24;
        arg6 = arg3;
        do {
            arg4 = load<U32>(arg6, 0);
            word0 = arg4;
            if (load<U8>(word0, 7)) goto done24;
            arg5 = load<U8>(arg6, 4);
            word0 = arg5;
            arg6 = arg4;
            word1 = arg6;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done23;
    }
    arg6 = (arg3 + (value7 << 2)) + 2888u;
    do {
        arg4 = load<U32>(arg6, 0);
        arg6 = arg4 + 2888u;
    } while (!load<U8>(arg4, 7));
    arg5 = 0u;
    goto done23;
done24:;
    arg4 = arg3;
    arg5 = value7;
done23:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 == arg4) {
        if (arg5 == U32(load<U8>(arg3, 6))) goto done28;
    }
    arg3 = load<U8>((arg4 + (arg5 * 960u)), 8u);
    word0 = value10 < arg3;
    arg3 = load<U32>(((arg3 << 2) + 5708060u), 0u);
    word1 = value8 < arg3;
    if (U32(U32(arg3 == value8) ? word0 : word1) != 1u) goto done9;
done28:;
    store<U32>(frame, 996, arg5);
    store<U32>(frame, 992, arg4);
    store<U64>(frame, 24, load<U64>(frame, 992));
    owners1455((frame + 1000u), arg2, (frame + 24u), (frame + 32u));
    value16 = load<U64>(frame, 1000);
    arg4 = U32((value16 >> (32ull & 63)));
    arg3 = U32(value16);
    goto done6;
done12:;
    arg6 = load<U32>(((arg3 + (arg4 << 2)) + 2888u), 0u);
    word0 = arg6;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = (arg6 + (U32(load<U8>(arg6, 6)) << 2)) + 2888u;
            arg6 = load<U32>(word0, 0);
            word0 = arg6;
        } while (!load<U8>(word0, 7));
    }
    value7 = U32(load<U8>(arg6, 6));
done11:;
    value8 = ((value7 * 960u) + arg6) - 952u;
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done33;
        value7 = 0u;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value9 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done33;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done33:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(value8, 0);
    arg6 = load<U8>(frame, 32);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done9;
done10:;
    store<U32>(frame, 996, arg4);
    store<U32>(frame, 992, arg3);
    store<U64>(frame, 16, load<U64>(frame, 992));
    owners1455((frame + 1000u), arg2, (frame + 16u), (frame + 32u));
    value16 = load<U64>(frame, 1000);
    arg4 = U32((value16 >> (32ull & 63)));
    arg3 = U32(value16);
    goto done6;
done9:;
    arg4 = arg2;
    word0 = arg4;
    if (!(load<U32>(word0, 8))) {
    branch8:;
        arg3 = newblock(968u);
        store<U32>(arg3, 4, 16777216u);
        store<U32>(arg3, 0, arg3);
        store<U32>(arg2, 0, arg3);
        store<U32>(arg2, 4, arg3);
        arg4 = arg2;
    }
repeat37:;
    arg3 = load<U32>(arg4, 0);
    arg4 = load<U8>(arg3, 6);
    word0 = arg4;
    if (!word0) {
        arg4 = 0u;
        goto done38;
    }
    value13 = arg3 + 8u;
    value7 = U32(load<U8>(5708536u, 0));
    arg6 = 0u;
    do {
        value10 = S32((arg4 + arg6)) >> (1 & 31);
        value14 = value13 + (value10 * 960u);
        if (!(value7 & 1u)) {
            arg5 = fillmemory(5708060u, 0u, 476u);
            sortpetals();
            value8 = load<U8>(5721065u, 0);
            word0 = value8;
            if (!word0) goto done42;
            value9 = 0u;
            value7 = 0u;
            if ((value8 - 1u) >= 3u) {
                value15 = value8 & 252u;
                do {
                    store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg5), 0u, value7);
                    value11 = value7 | 1u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value11 = value7 | 2u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value11 = value7 | 3u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value7 = value7 + 4u;
                    word0 = value7;
                } while (word0 != value15);
            }
            value8 = value8 & 3u;
            word0 = value8;
            if (!word0) goto done42;
            do {
                store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg5), 0u, value7);
                ++value7;
                ++value9;
                word0 = value9;
            } while (word0 != value8);
        done42:;
            store<U8>(5708536u, 0, 1u);
        }
        value7 = 1u;
        word1 = arg6;
        arg5 = load<U8>(value14, 0);
        arg6 = load<U8>(frame, 32);
        word2 = arg5 < arg6;
        arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
        arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
        arg5 = U32(arg5 == arg6) ? word2 : U32(arg5 < arg6);
        arg6 = arg5 ? (value10 + 1u) : word1;
        word0 = arg6;
        arg4 = arg5 ? arg4 : value10;
        word1 = arg4;
    } while (word0 != word1);
done38:;
    if (!load<U8>(arg3, 7)) {
        arg4 = (arg3 + (arg4 << 2)) + 2888u;
        goto repeat37;
    }
    value16 = U64(arg3) | (U64(arg4) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg3, 6)) == arg4)) goto branch49;
        arg4 = U32(load<U8>(arg3, 4));
        arg3 = load<U32>(arg3, 0);
        word0 = arg3;
    } while (!load<U8>(word0, 7));
    goto done47;
branch49:;
    value8 = arg3 + (arg4 * 960u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done51;
        value7 = 0u;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value9 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                value9 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value9 + 5721066u), 0u)) << 2) + 5708060u), 0u, value9);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done51;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done51:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(frame, 32);
    arg6 = load<U8>(value8, 8);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done6;
done47:;
    store<U64>(frame, 992, value16);
    store<U64>(frame, 8, value16);
    owners1455((frame + 1000u), arg2, (frame + 8u), (frame + 32u));
    value16 = load<U64>(frame, 1000);
    arg4 = U32((value16 >> (32ull & 63)));
    arg3 = U32(value16);
done6:;
    store<U64>(arg1, 0, (U64(arg3) | (U64(arg4) << (32ull & 63))));
    word0 = indirect384(value12);
    clientmem::popframe(frame, 1008);
}

// 原函式 2065
void owners2065(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    if (!load<U8>(input, 7)) {
        value2 = input + 2888u;
        do {
            owners2065((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = load<U8>(input, 6);
            value4 = U32(value1 < value3);
            ++value1;
        } while (value4);
        if (!value3) goto done2;
        value2 = input + 8u;
        value1 = 0u;
        do {
            word0 = indirect384(((value2 + (value1 * 960u)) + 32u));
            ++value1;
            word0 = value1;
        } while (word0 < U32(load<U8>(input, 6)));
        goto done2;
    }
    if (!load<U8>(input, 6)) goto done2;
    value2 = input + 8u;
    do {
        word0 = indirect384(((value2 + (value1 * 960u)) + 32u));
        ++value1;
        word0 = value1;
    } while (word0 < U32(load<U8>(input, 6)));
done2:;
    freeblock(input);
}

// 原函式 2066
void owners2066(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    if (!load<U8>(input, 7)) {
        value2 = input + 28616u;
        do {
            owners2066((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = U32(value1 < U32(load<U8>(input, 6)));
            ++value1;
        } while (value3);
    }
    recordreaders1033(input);
    freeblock(input);
}

// 原函式 2070
void owners2070(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (load<U32>(arg1, 0) != value4) {
        value8 = load<U8>(value4, 4);
        if (!value8) goto done6;
        value2 = load<U32>((((value8 << 2) + value3) + 37372u), 0u);
        value6 = load<U8>(value2, 6);
        if (value6 > 2u) goto done6;
        value5 = load<U32>(arg2, 4);
        word0 = value5;
        value5 = ((3u - value6) & 255u) >> (U32(S32(value5) < 3) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) < S32(value5)) & U32((value5 + value6) > 2u)) goto done6;
        recordwriters2076(value2, value5, value4);
        arg1 = load<U32>(arg2, 4) - value5;
        store<U32>(arg2, 4, arg1);
        if (S32(arg1) >= 0) goto done2;
        word0 = (arg1 + U32(load<U8>(value2, 6))) + 1u;
        goto done3;
    done6:;
        value9 = load<U8>(value3, 6);
        if (value8 >= value9) goto done7;
        value2 = load<U32>((((value8 << 2) + value3) + 37380u), 0u);
        value5 = load<U8>(value2, 6);
        if (value5 > 2u) goto done7;
        value6 = load<U32>(arg2, 4);
        word0 = value6;
        value6 = ((3u - value5) & 255u) >> (U32(S32(value6) > 0) & 31);
        value6 = U32(value6 > 1u) ? value6 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value4, 6)) - value6))) & U32((value5 + value6) > 2u)) goto done7;
        recordwriters2075(value4, value6, value2);
        arg1 = load<U32>(arg2, 4);
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = arg1 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value9 != 3u) goto done4;
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, value3);
        owners2070(arg1, (frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(37392u);
    store<U32>(allocatedblock, 37376, value4);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value3);
    store<U32>(value4, 0, allocatedblock);
    store<U8>(value4, 4, 0u);
    store<U32>(arg1, 0, allocatedblock);
    value3 = allocatedblock;
done4:;
    value4 = load<U32>(arg2, 0);
    if (load<U8>(value4, 7)) {
        value2 = newblock(37376u);
        store<U32>(value2, 4, 50331648u);
        store<U32>(value2, 0, value3);
        recordwriters2069(value4, load<U32>(arg2, 4), value2);
        word0 = load<U32>(arg1, 4);
        if (word0 != load<U32>(arg2, 0)) goto done8;
        store<U32>(arg1, 4, value2);
        goto done8;
    }
    value2 = newblock(37392u);
    store<U32>(value2, 4, 0u);
    store<U32>(value2, 0, value3);
    recordwriters2069(value4, load<U32>(arg2, 4), value2);
done8:;
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = arg1 + (value3 ^ 4294967295u);
done3:;
    arg1 = word0;
    store<U32>(arg2, 0, value2);
    store<U32>(arg2, 4, arg1);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2077
void owners2077(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1;
    value3 = arg2 + 8u;
    value5 = value3 + (U32(load<U8>(arg2, 6)) * 12456u);
    word1 = load<U32>(arg2, 0);
    value4 = word1 + (U32(load<U8>(arg2, 4)) * 12456u);
    store<U8>(value5, 0, U32(load<U8>(value4, 8)));
    store<U8>(value5, 8, U32(load<U8>(value4, 16)));
    store<U8>(value5, 24, U32(load<U8>(value4, 32)));
    word0 = buffers524((value5 + 40u), (value4 + 48u));
    word0 = buffers523((value5 + 6160u), (value4 + 6168u));
    value5 = arg3 + 8u;
    value4 = load<U8>(arg3, 6);
    if (!value4) goto done2;
    value6 = value5 + (value4 * 12456u);
    value3 = ((U32(load<U8>(arg2, 6)) * 12456u) + value3) + 12456u;
    value4 = value5;
    do {
        store<U8>(value3, 0, U32(load<U8>(value4, 0)));
        store<U8>(value3, 8, U32(load<U8>(value4, 8)));
        store<U8>(value3, 24, U32(load<U8>(value4, 24)));
        word0 = buffers524((value3 + 40u), (value4 + 40u));
        word0 = buffers523((value3 + 6160u), (value4 + 6160u));
        value3 = value3 + 12456u;
        value4 = value4 + 12456u;
        word0 = value4;
    } while (word0 != value6);
    value6 = load<U8>(arg3, 6);
    if (!value6) goto done2;
    value3 = 0u;
    do {
        value4 = value5 + (value3 * 12456u);
        word0 = owners515((value4 + 6160u));
        word0 = owners514((value4 + 40u));
        ++value3;
        word0 = value3;
    } while (word0 != value6);
done2:;
    if (load<U8>(arg2, 7)) {
        value7 = U32(load<U8>(arg3, 6));
        goto done5;
    }
    value8 = arg2 + 37376u;
    value9 = arg3 + 37376u;
    value3 = 0u;
    do {
        value4 = value3 + 1u;
        value6 = value4 + U32(load<U8>(arg2, 6));
        value7 = load<U32>((value9 + (value3 << 2)), 0u);
        store<U32>((value8 + (value6 << 2)), 0u, value7);
        store<U32>(value7, 0, arg2);
        store<U8>(value7, 4, value6);
        value7 = load<U8>(arg3, 6);
        value6 = U32(value3 < value7);
        value3 = value4;
    } while (value6);
done5:;
    store<U8>(arg2, 6, ((value7 + U32(load<U8>(arg2, 6))) + 1u));
    value3 = 0u;
    store<U8>(arg3, 6, 0u);
    word0 = load<U32>(arg2, 0);
    recordwriters2078(word0, U32(load<U8>(arg2, 4)));
    if (load<U8>(arg3, 7)) {
        if (arg3 == load<U32>(arg1, 4)) {
            store<U32>(arg1, 4, arg2);
        }
        if (!load<U8>(arg3, 6)) goto done8;
        do {
            arg1 = value5 + (value3 * 12456u);
            word0 = owners515((arg1 + 6160u));
            word0 = owners514((arg1 + 40u));
            ++value3;
            word0 = value3;
        } while (word0 < U32(load<U8>(arg3, 6)));
        goto done8;
    }
    if (!load<U8>(arg3, 6)) goto done8;
    do {
        arg1 = value5 + (value3 * 12456u);
        word0 = owners515((arg1 + 6160u));
        word0 = owners514((arg1 + 40u));
        ++value3;
        word0 = value3;
    } while (word0 < U32(load<U8>(arg3, 6)));
done8:;
    freeblock(arg3);
}

// 原函式 2079
void owners2079(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, word0, word1, word2;
    U64 value13 = 0;
    frame = clientmem::pushframe(12496);
    store<U8>(frame, 24, arg5);
    store<U8>(frame, 32, U32(load<U8>(arg6, 0)));
    store<U8>(frame, 48, U32(load<U8>(arg6, 16)));
    value11 = buffers524((frame + 64u), (arg6 + 32u));
    value12 = buffers523((frame + 6184u), (arg6 + 6152u));
    if (load<U32>(arg2, 8)) {
        arg5 = load<U32>(arg2, 4);
        word1 = arg5;
        if (arg3 == word1) {
            if (U32(load<U8>(arg5, 6)) == arg4) goto done10;
        }
        arg5 = arg3 + (arg4 * 12456u);
        if (!load<U8>(5709360u, 0)) {
            buffers952();
            store<U8>(5709360u, 0, 1u);
        }
        value9 = load<U8>(frame, 24);
        arg5 = load<U8>(arg5, 8);
        word0 = value9 < arg5;
        value8 = load<U32>(((value9 << 2) + 5709020u), 0u);
        arg6 = load<U32>(((arg5 << 2) + 5709020u), 0u);
        word1 = value8 < arg6;
        value7 = arg6 == value8;
        word2 = value7;
        if (!((word2 ? word0 : word1) != 1u)) {
        done10:;
            word2 = load<U32>(arg2, 0);
            word1 = arg3 == load<U32>(word2, 0);
            if ((arg4 ? 0u : word1)) goto done6;
            if (!load<U8>(arg3, 7)) goto done8;
            arg6 = arg3;
            value7 = arg4;
            if (S32(arg4) > 0) goto done7;
            arg5 = arg3;
            do {
                arg6 = load<U32>(arg5, 0);
                word0 = arg6;
                if (load<U8>(word0, 7)) {
                    arg6 = arg3;
                    value7 = arg4;
                    goto done7;
                }
                value7 = arg5;
                arg5 = arg6;
                value7 = load<U8>(value7, 4);
                word0 = value7;
            } while (!word0);
            goto done7;
        }
        if (U32(value7 ? U32(arg5 < value9) : U32(arg6 < value8)) != 1u) goto done2;
        value7 = arg4 + 1u;
        if (load<U8>(arg3, 7)) {
            if (value7 != U32(load<U8>(arg3, 6))) goto done16;
            arg6 = arg3;
            do {
                arg4 = load<U32>(arg6, 0);
                word0 = arg4;
                if (load<U8>(word0, 7)) goto done16;
                arg5 = arg6;
                arg6 = arg4;
                arg5 = load<U8>(arg5, 4);
                word0 = arg5;
            } while (word0 == U32(load<U8>(arg4, 6)));
            goto done15;
        }
        arg6 = (arg3 + (value7 << 2)) + 37376u;
        do {
            arg4 = load<U32>(arg6, 0);
            arg6 = arg4 + 37376u;
        } while (!load<U8>(arg4, 7));
        arg5 = 0u;
        goto done15;
    done16:;
        arg4 = arg3;
        arg5 = value7;
    done15:;
        arg3 = load<U32>(arg2, 4);
        word0 = arg3;
        if (word0 == arg4) {
            if (arg5 == U32(load<U8>(arg3, 6))) goto done20;
        }
        arg3 = load<U8>((arg4 + (arg5 * 12456u)), 8u);
        word0 = value9 < arg3;
        arg3 = load<U32>(((arg3 << 2) + 5709020u), 0u);
        word1 = value8 < arg3;
        if (U32(U32(arg3 == value8) ? word0 : word1) != 1u) goto done5;
    done20:;
        store<U32>(frame, 12484, arg5);
        store<U32>(frame, 12480, arg4);
        store<U64>(frame, 16, load<U64>(frame, 12480));
        owners1462((frame + 12488u), arg2, (frame + 16u), (frame + 24u));
        value13 = load<U64>(frame, 12488);
        arg4 = U32((value13 >> (32ull & 63)));
        arg3 = U32(value13);
        goto done2;
    done8:;
        arg6 = load<U32>(((arg3 + (arg4 << 2)) + 37376u), 0u);
        word0 = arg6;
        if (!load<U8>(word0, 7)) {
            do {
                word0 = (arg6 + (U32(load<U8>(arg6, 6)) << 2)) + 37376u;
                arg6 = load<U32>(word0, 0);
                word0 = arg6;
            } while (!load<U8>(word0, 7));
        }
        value7 = U32(load<U8>(arg6, 6));
    done7:;
        if (!load<U8>(5709360u, 0)) {
            buffers952();
            store<U8>(5709360u, 0, 1u);
        }
        arg5 = load<U8>((((value7 * 12456u) + arg6) - 12448u), 0u);
        arg6 = load<U8>(frame, 24);
        word0 = arg5 < arg6;
        arg5 = load<U32>(((arg5 << 2) + 5709020u), 0u);
        arg6 = load<U32>(((arg6 << 2) + 5709020u), 0u);
        word1 = arg5 < arg6;
        if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done5;
    done6:;
        store<U32>(frame, 12484, arg4);
        store<U32>(frame, 12480, arg3);
        store<U64>(frame, 8, load<U64>(frame, 12480));
        owners1462((frame + 12488u), arg2, (frame + 8u), (frame + 24u));
        value13 = load<U64>(frame, 12488);
        arg4 = U32((value13 >> (32ull & 63)));
        arg3 = U32(value13);
        goto done2;
    done5:;
        arg4 = arg2;
        word0 = arg4;
        if (load<U32>(word0, 8)) goto done3;
    }
    arg3 = newblock(12464u);
    store<U32>(arg3, 4, 16777216u);
    store<U32>(arg3, 0, arg3);
    store<U32>(arg2, 0, arg3);
    store<U32>(arg2, 4, arg3);
    arg4 = arg2;
done3:;
repeat25:;
    arg3 = load<U32>(arg4, 0);
    arg4 = load<U8>(arg3, 6);
    word0 = arg4;
    if (!word0) {
        arg4 = 0u;
        goto done26;
    }
    value9 = arg3 + 8u;
    value7 = arg4 >> 1;
    arg5 = value9 + (value7 * 12456u);
    if (!load<U8>(5709360u, 0)) {
        buffers952();
        store<U8>(5709360u, 0, 1u);
    }
    arg5 = load<U8>(arg5, 0);
    value8 = load<U8>(frame, 24);
    word2 = arg5 < value8;
    arg6 = load<U32>(((arg5 << 2) + 5709020u), 0u);
    arg5 = load<U32>(((value8 << 2) + 5709020u), 0u);
    value10 = U32(arg5 == arg6) ? word2 : U32(arg6 < arg5);
    arg6 = value10 ? (value7 + 1u) : 0u;
    word0 = arg6;
    arg4 = value10 ? arg4 : value7;
    word1 = arg4;
    if (word0 == word1) goto done26;
    do {
        value7 = S32((arg4 + arg6)) >> (1 & 31);
        word1 = arg6;
        arg6 = load<U8>((value9 + (value7 * 12456u)), 0u);
        word2 = arg6;
        arg6 = load<U32>(((arg6 << 2) + 5709020u), 0u);
        value10 = U32(arg5 == arg6) ? U32(word2 < value8) : U32(arg6 < arg5);
        arg6 = value10 ? (value7 + 1u) : word1;
        word0 = arg6;
        arg4 = value10 ? arg4 : value7;
        word1 = arg4;
    } while (word0 != word1);
done26:;
    if (!load<U8>(arg3, 7)) {
        arg4 = (arg3 + (arg4 << 2)) + 37376u;
        goto repeat25;
    }
    value13 = U64(arg3) | (U64(arg4) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg3, 6)) == arg4)) goto branch33;
        arg4 = U32(load<U8>(arg3, 4));
        arg3 = load<U32>(arg3, 0);
        word0 = arg3;
    } while (!load<U8>(word0, 7));
    goto done31;
branch33:;
    arg5 = arg3 + (arg4 * 12456u);
    if (!load<U8>(5709360u, 0)) {
        buffers952();
        store<U8>(5709360u, 0, 1u);
    }
    arg6 = load<U8>(frame, 24);
    arg5 = load<U8>(arg5, 8);
    word0 = arg6 < arg5;
    arg6 = load<U32>(((arg6 << 2) + 5709020u), 0u);
    arg5 = load<U32>(((arg5 << 2) + 5709020u), 0u);
    word1 = arg6 < arg5;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done2;
done31:;
    store<U64>(frame, 12480, value13);
    store<U64>(frame, 0, value13);
    owners1462((frame + 12488u), arg2, frame, (frame + 24u));
    value13 = load<U64>(frame, 12488);
    arg4 = U32((value13 >> (32ull & 63)));
    arg3 = U32(value13);
done2:;
    store<U64>(arg1, 0, (U64(arg3) | (U64(arg4) << (32ull & 63))));
    word0 = owners515(value12);
    word0 = owners514(value11);
    clientmem::popframe(frame, 12496);
}

// 原函式 2080
void owners2080(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    U32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    U32 value38 = 0, value39 = 0, value40 = 0, value41 = 0, word0;
    U64 value42 = 0;
    frame = clientmem::pushframe(79360);
    owners635((frame + 22984u), arg2);
    value19 = arg2 | 256u;
    owners635((frame + 22264u), value19);
    value20 = arg2 | 512u;
    owners635((frame + 21544u), value20);
    value21 = arg2 | 768u;
    owners635((frame + 20824u), value21);
    value22 = arg2 | 1024u;
    owners635((frame + 20104u), value22);
    value23 = arg2 | 1280u;
    owners635((frame + 19384u), value23);
    value24 = arg2 | 1536u;
    owners635((frame + 18664u), value24);
    value25 = arg2 | 1792u;
    owners635((frame + 17944u), value25);
    store<U16>(frame, 23704, U32(load<U16>(frame, 22984)));
    value29 = frame + 23000u;
    store<U32>((recordwriters367((frame + 23720u), value29)), 0u, 4428252u);
    store<U64>((frame + 24360u), 0u, (load<U64>((frame + 23640u), 0u)));
    store<U32>((frame + 24368u), 0u, (load<U32>((frame + 23648u), 0u)));
    store<U64>((frame + 24380u), 0u, (load<U64>((frame + 23660u), 0u)));
    store<U8>((frame + 24388u), 0u, U32(load<U8>((frame + 23668u), 0u)));
    value3 = frame + 23680u;
    store<U32>((frame + 24400u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 24348, U32(load<U16>(frame, 23628)));
    store<U64>(frame, 24352, load<U64>(frame, 23632));
    store<U64>(frame, 24372, load<U64>(frame, 23652));
    store<U64>(frame, 24392, load<U64>(frame, 23672));
    store<U64>(frame, 23672, 0ull);
    store<U64>((frame + 24412u), 0u, (load<U64>((frame + 23692u), 0u)));
    store<U64>(frame, 24404, load<U64>(frame, 23684));
    store<F32>(frame, 24420, load<F32>(frame, 23700));
    store<U16>(frame, 24424, U32(load<U16>(frame, 22264)));
    value30 = frame + 22280u;
    store<U32>((recordwriters367((frame + 24440u), value30)), 0u, 4428252u);
    store<U64>((frame + 25080u), 0u, (load<U64>((frame + 22920u), 0u)));
    store<U32>((frame + 25088u), 0u, (load<U32>((frame + 22928u), 0u)));
    store<U64>((frame + 25100u), 0u, (load<U64>((frame + 22940u), 0u)));
    store<U8>((frame + 25108u), 0u, U32(load<U8>((frame + 22948u), 0u)));
    value3 = frame + 22960u;
    store<U32>((frame + 25120u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 25068, U32(load<U16>(frame, 22908)));
    store<U64>(frame, 25072, load<U64>(frame, 22912));
    store<U64>(frame, 25092, load<U64>(frame, 22932));
    store<U64>(frame, 25112, load<U64>(frame, 22952));
    store<U64>(frame, 22952, 0ull);
    store<U64>((frame + 25132u), 0u, (load<U64>((frame + 22972u), 0u)));
    store<U64>(frame, 25124, load<U64>(frame, 22964));
    store<F32>(frame, 25140, load<F32>(frame, 22980));
    store<U16>(frame, 25144, U32(load<U16>(frame, 21544)));
    value31 = frame + 21560u;
    store<U32>((recordwriters367((frame + 25160u), value31)), 0u, 4428252u);
    store<U64>((frame + 25800u), 0u, (load<U64>((frame + 22200u), 0u)));
    store<U32>((frame + 25808u), 0u, (load<U32>((frame + 22208u), 0u)));
    store<U64>((frame + 25820u), 0u, (load<U64>((frame + 22220u), 0u)));
    store<U8>((frame + 25828u), 0u, U32(load<U8>((frame + 22228u), 0u)));
    value3 = frame + 22240u;
    store<U32>((frame + 25840u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 25788, U32(load<U16>(frame, 22188)));
    store<U64>(frame, 25792, load<U64>(frame, 22192));
    store<U64>(frame, 25812, load<U64>(frame, 22212));
    store<U64>(frame, 25832, load<U64>(frame, 22232));
    store<U64>(frame, 22232, 0ull);
    store<U64>((frame + 25852u), 0u, (load<U64>((frame + 22252u), 0u)));
    store<U64>(frame, 25844, load<U64>(frame, 22244));
    store<F32>(frame, 25860, load<F32>(frame, 22260));
    store<U16>(frame, 25864, U32(load<U16>(frame, 20824)));
    value32 = frame + 20840u;
    store<U32>((recordwriters367((frame + 25880u), value32)), 0u, 4428252u);
    store<U64>((frame + 26520u), 0u, (load<U64>((frame + 21480u), 0u)));
    store<U32>((frame + 26528u), 0u, (load<U32>((frame + 21488u), 0u)));
    store<U64>((frame + 26540u), 0u, (load<U64>((frame + 21500u), 0u)));
    store<U8>((frame + 26548u), 0u, U32(load<U8>((frame + 21508u), 0u)));
    value3 = frame + 21520u;
    store<U32>((frame + 26560u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 26508, U32(load<U16>(frame, 21468)));
    store<U64>(frame, 26512, load<U64>(frame, 21472));
    store<U64>(frame, 26532, load<U64>(frame, 21492));
    store<U64>(frame, 26552, load<U64>(frame, 21512));
    store<U64>(frame, 21512, 0ull);
    store<U64>((frame + 26572u), 0u, (load<U64>((frame + 21532u), 0u)));
    store<U64>(frame, 26564, load<U64>(frame, 21524));
    store<F32>(frame, 26580, load<F32>(frame, 21540));
    store<U16>(frame, 26584, U32(load<U16>(frame, 20104)));
    value33 = frame + 20120u;
    store<U32>((recordwriters367((frame + 26600u), value33)), 0u, 4428252u);
    store<U64>((frame + 27240u), 0u, (load<U64>((frame + 20760u), 0u)));
    store<U32>((frame + 27248u), 0u, (load<U32>((frame + 20768u), 0u)));
    store<U64>((frame + 27260u), 0u, (load<U64>((frame + 20780u), 0u)));
    store<U8>((frame + 27268u), 0u, U32(load<U8>((frame + 20788u), 0u)));
    value3 = frame + 20800u;
    store<U32>((frame + 27280u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 27228, U32(load<U16>(frame, 20748)));
    store<U64>(frame, 27232, load<U64>(frame, 20752));
    store<U64>(frame, 27252, load<U64>(frame, 20772));
    store<U64>(frame, 27272, load<U64>(frame, 20792));
    store<U64>(frame, 20792, 0ull);
    store<U64>((frame + 27292u), 0u, (load<U64>((frame + 20812u), 0u)));
    store<U64>(frame, 27284, load<U64>(frame, 20804));
    store<F32>(frame, 27300, load<F32>(frame, 20820));
    store<U16>(frame, 27304, U32(load<U16>(frame, 19384)));
    value34 = frame + 19400u;
    store<U32>((recordwriters367((frame + 27320u), value34)), 0u, 4428252u);
    store<U64>((frame + 27960u), 0u, (load<U64>((frame + 20040u), 0u)));
    store<U32>((frame + 27968u), 0u, (load<U32>((frame + 20048u), 0u)));
    store<U64>((frame + 27980u), 0u, (load<U64>((frame + 20060u), 0u)));
    store<U8>((frame + 27988u), 0u, U32(load<U8>((frame + 20068u), 0u)));
    value3 = frame + 20080u;
    store<U32>((frame + 28000u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 27948, U32(load<U16>(frame, 20028)));
    store<U64>(frame, 27952, load<U64>(frame, 20032));
    store<U64>(frame, 27972, load<U64>(frame, 20052));
    store<U64>(frame, 27992, load<U64>(frame, 20072));
    store<U64>(frame, 20072, 0ull);
    store<U64>((frame + 28012u), 0u, (load<U64>((frame + 20092u), 0u)));
    store<U64>(frame, 28004, load<U64>(frame, 20084));
    store<F32>(frame, 28020, load<F32>(frame, 20100));
    store<U16>(frame, 28024, U32(load<U16>(frame, 18664)));
    value35 = frame + 18680u;
    store<U32>((recordwriters367((frame + 28040u), value35)), 0u, 4428252u);
    store<U64>((frame + 28680u), 0u, (load<U64>((frame + 19320u), 0u)));
    store<U32>((frame + 28688u), 0u, (load<U32>((frame + 19328u), 0u)));
    store<U64>((frame + 28700u), 0u, (load<U64>((frame + 19340u), 0u)));
    store<U8>((frame + 28708u), 0u, U32(load<U8>((frame + 19348u), 0u)));
    value3 = frame + 19360u;
    store<U32>((frame + 28720u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 28668, U32(load<U16>(frame, 19308)));
    store<U64>(frame, 28672, load<U64>(frame, 19312));
    store<U64>(frame, 28692, load<U64>(frame, 19332));
    store<U64>(frame, 28712, load<U64>(frame, 19352));
    store<U64>(frame, 19352, 0ull);
    store<U64>((frame + 28732u), 0u, (load<U64>((frame + 19372u), 0u)));
    store<U64>(frame, 28724, load<U64>(frame, 19364));
    store<F32>(frame, 28740, load<F32>(frame, 19380));
    store<U16>(frame, 28744, U32(load<U16>(frame, 17944)));
    value36 = frame + 17960u;
    store<U32>((recordwriters367((frame + 28760u), value36)), 0u, 4428252u);
    store<U64>((frame + 29400u), 0u, (load<U64>((frame + 18600u), 0u)));
    store<U32>((frame + 29408u), 0u, (load<U32>((frame + 18608u), 0u)));
    store<U64>((frame + 29420u), 0u, (load<U64>((frame + 18620u), 0u)));
    store<U8>((frame + 29428u), 0u, U32(load<U8>((frame + 18628u), 0u)));
    value3 = frame + 18640u;
    store<U32>((frame + 29440u), 0u, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 29388, U32(load<U16>(frame, 18588)));
    store<U64>(frame, 29392, load<U64>(frame, 18592));
    store<U64>(frame, 29412, load<U64>(frame, 18612));
    store<U64>(frame, 29432, load<U64>(frame, 18632));
    store<U64>(frame, 18632, 0ull);
    store<U64>((frame + 29452u), 0u, (load<U64>((frame + 18652u), 0u)));
    store<U32>(frame, 29468, 1u);
    store<U8>(frame, 29816, 0u);
    store<U8>(frame, 29472, 0u);
    store<U64>(frame, 29444, load<U64>(frame, 18644));
    store<F32>(frame, 29460, load<F32>(frame, 18660));
    owners635((frame + 10192u), arg2);
    store<U16>(frame, 54496, U32(load<U16>(frame, 10192)));
    value26 = frame + 54512u;
    value37 = frame + 10208u;
    value6 = recordwriters367(value26, value37);
    store<U32>(value6, 0, 4428252u);
    value8 = frame + 55152u;
    store<U64>(value8, 0, (load<U64>((frame + 10848u), 0u)));
    value7 = frame + 55160u;
    store<U32>(value7, 0, (load<U32>((frame + 10856u), 0u)));
    value9 = frame + 55172u;
    store<U64>(value9, 0, (load<U64>((frame + 10868u), 0u)));
    value10 = frame + 55180u;
    store<U8>(value10, 0, U32(load<U8>((frame + 10876u), 0u)));
    value3 = frame + 55192u;
    value4 = frame + 10888u;
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 10836)));
    store<U64>(frame, 55144, load<U64>(frame, 10840));
    store<U64>(frame, 55164, load<U64>(frame, 10860));
    store<U64>(frame, 55184, load<U64>(frame, 10880));
    store<U64>(frame, 10880, 0ull);
    value11 = frame + 55204u;
    store<U64>(value11, 0, (load<U64>((frame + 10900u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 10892));
    store<F32>(frame, 55212, load<F32>(frame, 10908));
    store<U8>(frame, 10912, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value17 = frame + 66944u;
    value5 = recordwriters367(value17, value6);
    store<U32>(value5, 0, 4428252u);
    value12 = frame + 67584u;
    store<U64>(value12, 0, load<U64>(value8, 0));
    value13 = frame + 67592u;
    store<U32>(value13, 0, load<U32>(value7, 0));
    value14 = frame + 67604u;
    store<U64>(value14, 0, load<U64>(value9, 0));
    value15 = frame + 67612u;
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    value4 = frame + 67624u;
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    value16 = frame + 67636u;
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 10928, U32(load<U16>(frame, 66928)));
    value28 = recordwriters367((frame + 10944u), value5);
    store<U32>(value28, 0, 4428252u);
    store<U64>((frame + 11584u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 11592u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 11604u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 11612u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 11624u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 11572, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 11576, load<U64>(frame, 67576));
    store<U64>(frame, 11596, load<U64>(frame, 67596));
    store<U64>(frame, 11616, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 11636u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 11628, load<U64>(frame, 67628));
    store<F32>(frame, 11644, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 8736u), value19);
    store<U16>(frame, 54496, U32(load<U16>(frame, 8736)));
    word0 = value26;
    value26 = frame + 8752u;
    value6 = recordwriters367(word0, value26);
    store<U32>(value6, 0, 4428252u);
    store<U64>(value8, 0, (load<U64>((frame + 9392u), 0u)));
    store<U32>(value7, 0, (load<U32>((frame + 9400u), 0u)));
    store<U64>(value9, 0, (load<U64>((frame + 9412u), 0u)));
    store<U8>(value10, 0, U32(load<U8>((frame + 9420u), 0u)));
    value5 = frame + 9432u;
    store<U32>(value3, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 9380)));
    store<U64>(frame, 55144, load<U64>(frame, 9384));
    store<U64>(frame, 55164, load<U64>(frame, 9404));
    store<U64>(frame, 55184, load<U64>(frame, 9424));
    store<U64>(frame, 9424, 0ull);
    store<U64>(value11, 0, (load<U64>((frame + 9444u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 9436));
    store<F32>(frame, 55212, load<F32>(frame, 9452));
    store<U8>(frame, 9456, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value5 = recordwriters367(value17, value6);
    store<U32>(value5, 0, 4428252u);
    store<U64>(value12, 0, load<U64>(value8, 0));
    store<U32>(value13, 0, load<U32>(value7, 0));
    store<U64>(value14, 0, load<U64>(value9, 0));
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 9472, U32(load<U16>(frame, 66928)));
    value19 = recordwriters367((frame + 9488u), value5);
    store<U32>(value19, 0, 4428252u);
    store<U64>((frame + 10128u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 10136u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 10148u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 10156u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 10168u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 10116, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 10120, load<U64>(frame, 67576));
    store<U64>(frame, 10140, load<U64>(frame, 67596));
    store<U64>(frame, 10160, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 10180u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 10172, load<U64>(frame, 67628));
    store<F32>(frame, 10188, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 7280u), value20);
    store<U16>(frame, 54496, U32(load<U16>(frame, 7280)));
    value17 = frame + 54512u;
    value38 = frame + 7296u;
    value6 = recordwriters367(value17, value38);
    store<U32>(value6, 0, 4428252u);
    value8 = frame + 55152u;
    store<U64>(value8, 0, (load<U64>((frame + 7936u), 0u)));
    value7 = frame + 55160u;
    store<U32>(value7, 0, (load<U32>((frame + 7944u), 0u)));
    value9 = frame + 55172u;
    store<U64>(value9, 0, (load<U64>((frame + 7956u), 0u)));
    value10 = frame + 55180u;
    store<U8>(value10, 0, U32(load<U8>((frame + 7964u), 0u)));
    value3 = frame + 55192u;
    value4 = frame + 7976u;
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 7924)));
    store<U64>(frame, 55144, load<U64>(frame, 7928));
    store<U64>(frame, 55164, load<U64>(frame, 7948));
    store<U64>(frame, 55184, load<U64>(frame, 7968));
    store<U64>(frame, 7968, 0ull);
    value11 = frame + 55204u;
    store<U64>(value11, 0, (load<U64>((frame + 7988u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 7980));
    store<F32>(frame, 55212, load<F32>(frame, 7996));
    store<U8>(frame, 8000, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value18 = frame + 66944u;
    value5 = recordwriters367(value18, value6);
    store<U32>(value5, 0, 4428252u);
    value12 = frame + 67584u;
    store<U64>(value12, 0, load<U64>(value8, 0));
    value13 = frame + 67592u;
    store<U32>(value13, 0, load<U32>(value7, 0));
    value14 = frame + 67604u;
    store<U64>(value14, 0, load<U64>(value9, 0));
    value15 = frame + 67612u;
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    value4 = frame + 67624u;
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    value16 = frame + 67636u;
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 8016, U32(load<U16>(frame, 66928)));
    value20 = recordwriters367((frame + 8032u), value5);
    store<U32>(value20, 0, 4428252u);
    store<U64>((frame + 8672u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 8680u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 8692u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 8700u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 8712u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 8660, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 8664, load<U64>(frame, 67576));
    store<U64>(frame, 8684, load<U64>(frame, 67596));
    store<U64>(frame, 8704, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 8724u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 8716, load<U64>(frame, 67628));
    store<F32>(frame, 8732, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 5824u), value21);
    store<U16>(frame, 54496, U32(load<U16>(frame, 5824)));
    word0 = value17;
    value17 = frame + 5840u;
    value6 = recordwriters367(word0, value17);
    store<U32>(value6, 0, 4428252u);
    store<U64>(value8, 0, (load<U64>((frame + 6480u), 0u)));
    store<U32>(value7, 0, (load<U32>((frame + 6488u), 0u)));
    store<U64>(value9, 0, (load<U64>((frame + 6500u), 0u)));
    store<U8>(value10, 0, U32(load<U8>((frame + 6508u), 0u)));
    value5 = frame + 6520u;
    store<U32>(value3, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 6468)));
    store<U64>(frame, 55144, load<U64>(frame, 6472));
    store<U64>(frame, 55164, load<U64>(frame, 6492));
    store<U64>(frame, 55184, load<U64>(frame, 6512));
    store<U64>(frame, 6512, 0ull);
    store<U64>(value11, 0, (load<U64>((frame + 6532u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 6524));
    store<F32>(frame, 55212, load<F32>(frame, 6540));
    store<U8>(frame, 6544, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value5 = recordwriters367(value18, value6);
    store<U32>(value5, 0, 4428252u);
    store<U64>(value12, 0, load<U64>(value8, 0));
    store<U32>(value13, 0, load<U32>(value7, 0));
    store<U64>(value14, 0, load<U64>(value9, 0));
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 6560, U32(load<U16>(frame, 66928)));
    value21 = recordwriters367((frame + 6576u), value5);
    store<U32>(value21, 0, 4428252u);
    store<U64>((frame + 7216u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 7224u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 7236u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 7244u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 7256u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 7204, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 7208, load<U64>(frame, 67576));
    store<U64>(frame, 7228, load<U64>(frame, 67596));
    store<U64>(frame, 7248, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 7268u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 7260, load<U64>(frame, 67628));
    store<F32>(frame, 7276, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 4368u), value22);
    store<U16>(frame, 54496, U32(load<U16>(frame, 4368)));
    value18 = frame + 54512u;
    value39 = frame + 4384u;
    value6 = recordwriters367(value18, value39);
    store<U32>(value6, 0, 4428252u);
    value8 = frame + 55152u;
    store<U64>(value8, 0, (load<U64>((frame + 5024u), 0u)));
    value7 = frame + 55160u;
    store<U32>(value7, 0, (load<U32>((frame + 5032u), 0u)));
    value9 = frame + 55172u;
    store<U64>(value9, 0, (load<U64>((frame + 5044u), 0u)));
    value10 = frame + 55180u;
    store<U8>(value10, 0, U32(load<U8>((frame + 5052u), 0u)));
    value3 = frame + 55192u;
    value4 = frame + 5064u;
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 5012)));
    store<U64>(frame, 55144, load<U64>(frame, 5016));
    store<U64>(frame, 55164, load<U64>(frame, 5036));
    store<U64>(frame, 55184, load<U64>(frame, 5056));
    store<U64>(frame, 5056, 0ull);
    value11 = frame + 55204u;
    store<U64>(value11, 0, (load<U64>((frame + 5076u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 5068));
    store<F32>(frame, 55212, load<F32>(frame, 5084));
    store<U8>(frame, 5088, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value27 = frame + 66944u;
    value5 = recordwriters367(value27, value6);
    store<U32>(value5, 0, 4428252u);
    value12 = frame + 67584u;
    store<U64>(value12, 0, load<U64>(value8, 0));
    value13 = frame + 67592u;
    store<U32>(value13, 0, load<U32>(value7, 0));
    value14 = frame + 67604u;
    store<U64>(value14, 0, load<U64>(value9, 0));
    value15 = frame + 67612u;
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    value4 = frame + 67624u;
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    value16 = frame + 67636u;
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 5104, U32(load<U16>(frame, 66928)));
    value22 = recordwriters367((frame + 5120u), value5);
    store<U32>(value22, 0, 4428252u);
    store<U64>((frame + 5760u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 5768u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 5780u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 5788u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 5800u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 5748, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 5752, load<U64>(frame, 67576));
    store<U64>(frame, 5772, load<U64>(frame, 67596));
    store<U64>(frame, 5792, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 5812u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 5804, load<U64>(frame, 67628));
    store<F32>(frame, 5820, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 2912u), value23);
    store<U16>(frame, 54496, U32(load<U16>(frame, 2912)));
    word0 = value18;
    value18 = frame + 2928u;
    value6 = recordwriters367(word0, value18);
    store<U32>(value6, 0, 4428252u);
    store<U64>(value8, 0, (load<U64>((frame + 3568u), 0u)));
    store<U32>(value7, 0, (load<U32>((frame + 3576u), 0u)));
    store<U64>(value9, 0, (load<U64>((frame + 3588u), 0u)));
    store<U8>(value10, 0, U32(load<U8>((frame + 3596u), 0u)));
    value5 = frame + 3608u;
    store<U32>(value3, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 3556)));
    store<U64>(frame, 55144, load<U64>(frame, 3560));
    store<U64>(frame, 55164, load<U64>(frame, 3580));
    store<U64>(frame, 55184, load<U64>(frame, 3600));
    store<U64>(frame, 3600, 0ull);
    store<U64>(value11, 0, (load<U64>((frame + 3620u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 3612));
    store<F32>(frame, 55212, load<F32>(frame, 3628));
    store<U8>(frame, 3632, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value5 = recordwriters367(value27, value6);
    store<U32>(value5, 0, 4428252u);
    store<U64>(value12, 0, load<U64>(value8, 0));
    store<U32>(value13, 0, load<U32>(value7, 0));
    store<U64>(value14, 0, load<U64>(value9, 0));
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 3648, U32(load<U16>(frame, 66928)));
    value23 = recordwriters367((frame + 3664u), value5);
    store<U32>(value23, 0, 4428252u);
    store<U64>((frame + 4304u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 4312u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 4324u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 4332u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 4344u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 4292, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 4296, load<U64>(frame, 67576));
    store<U64>(frame, 4316, load<U64>(frame, 67596));
    store<U64>(frame, 4336, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 4356u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 4348, load<U64>(frame, 67628));
    store<F32>(frame, 4364, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635((frame + 1456u), value24);
    store<U16>(frame, 54496, U32(load<U16>(frame, 1456)));
    value27 = frame + 54512u;
    value40 = frame + 1472u;
    value6 = recordwriters367(value27, value40);
    store<U32>(value6, 0, 4428252u);
    value8 = frame + 55152u;
    store<U64>(value8, 0, (load<U64>((frame + 2112u), 0u)));
    value7 = frame + 55160u;
    store<U32>(value7, 0, (load<U32>((frame + 2120u), 0u)));
    value9 = frame + 55172u;
    store<U64>(value9, 0, (load<U64>((frame + 2132u), 0u)));
    value10 = frame + 55180u;
    store<U8>(value10, 0, U32(load<U8>((frame + 2140u), 0u)));
    value3 = frame + 55192u;
    value4 = frame + 2152u;
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 2100)));
    store<U64>(frame, 55144, load<U64>(frame, 2104));
    store<U64>(frame, 55164, load<U64>(frame, 2124));
    store<U64>(frame, 55184, load<U64>(frame, 2144));
    store<U64>(frame, 2144, 0ull);
    value11 = frame + 55204u;
    store<U64>(value11, 0, (load<U64>((frame + 2164u), 0u)));
    store<U64>(frame, 55196, load<U64>(frame, 2156));
    store<F32>(frame, 55212, load<F32>(frame, 2172));
    store<U8>(frame, 2176, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value41 = frame + 66944u;
    value5 = recordwriters367(value41, value6);
    store<U32>(value5, 0, 4428252u);
    value12 = frame + 67584u;
    store<U64>(value12, 0, load<U64>(value8, 0));
    value13 = frame + 67592u;
    store<U32>(value13, 0, load<U32>(value7, 0));
    value14 = frame + 67604u;
    store<U64>(value14, 0, load<U64>(value9, 0));
    value15 = frame + 67612u;
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    value4 = frame + 67624u;
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    value16 = frame + 67636u;
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 2192, U32(load<U16>(frame, 66928)));
    value24 = recordwriters367((frame + 2208u), value5);
    store<U32>(value24, 0, 4428252u);
    store<U64>((frame + 2848u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 2856u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 2868u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 2876u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 2888u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 2836, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 2840, load<U64>(frame, 67576));
    store<U64>(frame, 2860, load<U64>(frame, 67596));
    store<U64>(frame, 2880, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 2900u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 2892, load<U64>(frame, 67628));
    store<F32>(frame, 2908, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    owners635(frame, value25);
    store<U16>(frame, 54496, U32(load<U16>(frame, 0)));
    value25 = frame + 16u;
    value6 = recordwriters367(value27, value25);
    store<U32>(value6, 0, 4428252u);
    store<U64>(value8, 0, load<U64>(frame, 656));
    store<U32>(value7, 0, load<U32>(frame, 664));
    store<U64>(value9, 0, load<U64>(frame, 676));
    store<U8>(value10, 0, U32(load<U8>(frame, 684)));
    store<U32>(value3, 0, load<U32>(frame, 696));
    store<U32>(frame, 696, 0u);
    store<U16>(frame, 55140, U32(load<U16>(frame, 644)));
    store<U64>(frame, 55144, load<U64>(frame, 648));
    store<U64>(frame, 55164, load<U64>(frame, 668));
    store<U64>(frame, 55184, load<U64>(frame, 688));
    store<U64>(frame, 688, 0ull);
    store<U64>(value11, 0, load<U64>(frame, 708));
    store<U64>(frame, 55196, load<U64>(frame, 700));
    store<F32>(frame, 55212, load<F32>(frame, 716));
    store<U8>(frame, 720, arg2);
    store<U16>(frame, 66928, U32(load<U16>(frame, 54496)));
    value5 = recordwriters367(value41, value6);
    store<U32>(value5, 0, 4428252u);
    store<U64>(value12, 0, load<U64>(value8, 0));
    store<U32>(value13, 0, load<U32>(value7, 0));
    store<U64>(value14, 0, load<U64>(value9, 0));
    store<U8>(value15, 0, U32(load<U8>(value10, 0)));
    store<U32>(value4, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 67572, U32(load<U16>(frame, 55140)));
    store<U64>(frame, 67576, load<U64>(frame, 55144));
    store<U64>(frame, 67596, load<U64>(frame, 55164));
    store<U64>(frame, 67616, load<U64>(frame, 55184));
    store<U64>(frame, 55184, 0ull);
    store<U64>(value16, 0, load<U64>(value11, 0));
    store<U64>(frame, 67628, load<U64>(frame, 55196));
    store<F32>(frame, 67644, load<F32>(frame, 55212));
    store<U16>(frame, 736, U32(load<U16>(frame, 66928)));
    value8 = recordwriters367((frame + 752u), value5);
    store<U32>(value8, 0, 4428252u);
    store<U64>((frame + 1392u), 0u, load<U64>(value12, 0));
    store<U32>((frame + 1400u), 0u, load<U32>(value13, 0));
    store<U64>((frame + 1412u), 0u, load<U64>(value14, 0));
    store<U8>((frame + 1420u), 0u, U32(load<U8>(value15, 0)));
    store<U32>((frame + 1432u), 0u, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U16>(frame, 1380, U32(load<U16>(frame, 67572)));
    store<U64>(frame, 1384, load<U64>(frame, 67576));
    store<U64>(frame, 1404, load<U64>(frame, 67596));
    store<U64>(frame, 1424, load<U64>(frame, 67616));
    store<U64>(frame, 67616, 0ull);
    store<U64>((frame + 1444u), 0u, load<U64>(value16, 0));
    store<U64>(frame, 1436, load<U64>(frame, 67628));
    store<F32>(frame, 1452, load<F32>(frame, 67644));
    word0 = owners370(value5);
    textview{frame, 55184}.release();
    word0 = owners370(value6);
    store<U8>(frame, 11656, U32(load<U8>(frame, 10912)));
    store<U16>(frame, 11672, U32(load<U16>(frame, 10928)));
    store<U32>((recordwriters367((frame + 11688u), value28)), 0u, 4428252u);
    store<U16>(frame, 12316, U32(load<U16>(frame, 11572)));
    value3 = frame + 11576u;
    store<U32>((frame + 12336u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 12328u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 12320, load<U64>(value3, 0));
    value3 = frame + 11596u;
    store<U8>((frame + 12356u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 12348u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 12340, load<U64>(value3, 0));
    value3 = frame + 11616u;
    store<U32>((frame + 12368u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 12360, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 11628u;
    store<U64>((frame + 12380u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 12392, U32(load<U8>(frame, 9456)));
    store<U16>(frame, 12408, U32(load<U16>(frame, 9472)));
    store<F32>(frame, 12388, load<F32>(frame, 11644));
    store<U64>(frame, 12372, value42);
    store<U32>((recordwriters367((frame + 12424u), value19)), 0u, 4428252u);
    store<U16>(frame, 13052, U32(load<U16>(frame, 10116)));
    value3 = frame + 10120u;
    store<U32>((frame + 13072u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 13064u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 13056, load<U64>(value3, 0));
    value3 = frame + 10140u;
    store<U8>((frame + 13092u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 13084u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 13076, load<U64>(value3, 0));
    value3 = frame + 10160u;
    store<U32>((frame + 13104u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 13096, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 10172u;
    store<U64>((frame + 13116u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 13128, U32(load<U8>(frame, 8000)));
    store<U16>(frame, 13144, U32(load<U16>(frame, 8016)));
    store<F32>(frame, 13124, load<F32>(frame, 10188));
    store<U64>(frame, 13108, value42);
    store<U32>((recordwriters367((frame + 13160u), value20)), 0u, 4428252u);
    store<U16>(frame, 13788, U32(load<U16>(frame, 8660)));
    value3 = frame + 8664u;
    store<U32>((frame + 13808u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 13800u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 13792, load<U64>(value3, 0));
    value3 = frame + 8684u;
    store<U8>((frame + 13828u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 13820u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 13812, load<U64>(value3, 0));
    value3 = frame + 8704u;
    store<U32>((frame + 13840u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 13832, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 8716u;
    store<U64>((frame + 13852u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 13864, U32(load<U8>(frame, 6544)));
    store<U16>(frame, 13880, U32(load<U16>(frame, 6560)));
    store<F32>(frame, 13860, load<F32>(frame, 8732));
    store<U64>(frame, 13844, value42);
    store<U32>((recordwriters367((frame + 13896u), value21)), 0u, 4428252u);
    store<U16>(frame, 14524, U32(load<U16>(frame, 7204)));
    value3 = frame + 7208u;
    store<U32>((frame + 14544u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 14536u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 14528, load<U64>(value3, 0));
    value3 = frame + 7228u;
    store<U8>((frame + 14564u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 14556u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 14548, load<U64>(value3, 0));
    value3 = frame + 7248u;
    store<U32>((frame + 14576u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 14568, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 7260u;
    store<U64>((frame + 14588u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 14600, U32(load<U8>(frame, 5088)));
    store<U16>(frame, 14616, U32(load<U16>(frame, 5104)));
    store<F32>(frame, 14596, load<F32>(frame, 7276));
    store<U64>(frame, 14580, value42);
    store<U32>((recordwriters367((frame + 14632u), value22)), 0u, 4428252u);
    store<U16>(frame, 15260, U32(load<U16>(frame, 5748)));
    value3 = frame + 5752u;
    store<U32>((frame + 15280u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 15272u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 15264, load<U64>(value3, 0));
    value3 = frame + 5772u;
    store<U8>((frame + 15300u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 15292u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 15284, load<U64>(value3, 0));
    value3 = frame + 5792u;
    store<U32>((frame + 15312u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 15304, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 5804u;
    store<U64>((frame + 15324u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 15336, U32(load<U8>(frame, 3632)));
    store<U16>(frame, 15352, U32(load<U16>(frame, 3648)));
    store<F32>(frame, 15332, load<F32>(frame, 5820));
    store<U64>(frame, 15316, value42);
    store<U32>((recordwriters367((frame + 15368u), value23)), 0u, 4428252u);
    store<U16>(frame, 15996, U32(load<U16>(frame, 4292)));
    value3 = frame + 4296u;
    store<U32>((frame + 16016u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 16008u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 16000, load<U64>(value3, 0));
    value3 = frame + 4316u;
    store<U8>((frame + 16036u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 16028u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 16020, load<U64>(value3, 0));
    value3 = frame + 4336u;
    store<U32>((frame + 16048u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 16040, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 4348u;
    store<U64>((frame + 16060u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 16072, U32(load<U8>(frame, 2176)));
    store<U16>(frame, 16088, U32(load<U16>(frame, 2192)));
    store<F32>(frame, 16068, load<F32>(frame, 4364));
    store<U64>(frame, 16052, value42);
    store<U32>((recordwriters367((frame + 16104u), value24)), 0u, 4428252u);
    store<U16>(frame, 16732, U32(load<U16>(frame, 2836)));
    value3 = frame + 2840u;
    store<U32>((frame + 16752u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 16744u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 16736, load<U64>(value3, 0));
    value3 = frame + 2860u;
    store<U8>((frame + 16772u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 16764u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 16756, load<U64>(value3, 0));
    value3 = frame + 2880u;
    store<U32>((frame + 16784u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 16776, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 2892u;
    store<U64>((frame + 16796u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 16808, U32(load<U8>(frame, 720)));
    store<U16>(frame, 16824, U32(load<U16>(frame, 736)));
    store<F32>(frame, 16804, load<F32>(frame, 2908));
    store<U64>(frame, 16788, value42);
    store<U32>((recordwriters367((frame + 16840u), value8)), 0u, 4428252u);
    store<U16>(frame, 17468, U32(load<U16>(frame, 1380)));
    value3 = frame + 1384u;
    store<U32>((frame + 17488u), 0u, load<U32>(value3, 16));
    store<U64>((frame + 17480u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 17472, load<U64>(value3, 0));
    value3 = frame + 1404u;
    store<U8>((frame + 17508u), 0u, U32(load<U8>(value3, 16)));
    store<U64>((frame + 17500u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 17492, load<U64>(value3, 0));
    value3 = frame + 1424u;
    store<U32>((frame + 17520u), 0u, load<U32>(value3, 8));
    store<U64>(frame, 17512, load<U64>(value3, 0));
    store<U32>(value3, 8, 0u);
    store<U64>(value3, 0, 0ull);
    value3 = frame + 1436u;
    store<U64>((frame + 17532u), 0u, load<U64>(value3, 8));
    value42 = load<U64>(value3, 0);
    store<U8>(frame, 17552, 0u);
    store<U8>(frame, 17936, 0u);
    store<F32>(frame, 17540, load<F32>(frame, 1452));
    store<U32>(frame, 17548, 1u);
    store<U64>(frame, 17524, value42);
    value3 = buffers524((frame + 42256u), (frame + 23704u));
    value12 = frame + 11648u;
    value4 = buffers523((frame + 54496u), value12);
    store<U8>(frame, 29824, arg2);
    value7 = buffers524((frame + 48376u), value3);
    value9 = buffers523((frame + 66928u), value4);
    value10 = buffers524((frame + 29840u), value7);
    value11 = buffers523((frame + 35960u), value9);
    word0 = owners515(value9);
    word0 = owners514(value7);
    word0 = owners515(value4);
    word0 = owners514(value3);
    store<U8>(frame, 54496, U32(load<U8>(frame, 29824)));
    value3 = buffers524((frame + 54512u), value10);
    value4 = buffers523((frame + 60632u), value11);
    store<U8>(arg1, 0, arg2);
    store<U8>(frame, 66928, U32(load<U8>(frame, 54496)));
    arg2 = buffers524((frame + 66944u), value3);
    value7 = buffers523((frame + 73064u), value4);
    store<U8>(arg1, 16, U32(load<U8>(frame, 66928)));
    word0 = buffers524((arg1 + 32u), arg2);
    word0 = buffers523((arg1 + 6152u), value7);
    word0 = owners515(value7);
    word0 = owners514(arg2);
    word0 = owners515(value4);
    word0 = owners514(value3);
    word0 = owners515(value11);
    word0 = owners514(value10);
    word0 = owners515(value12);
    textview{frame, 1424}.release();
    word0 = owners370(value8);
    textview{frame, 688}.release();
    word0 = owners370(value25);
    textview{frame, 2880}.release();
    word0 = owners370(value24);
    textview{frame, 2144}.release();
    word0 = owners370(value40);
    textview{frame, 4336}.release();
    word0 = owners370(value23);
    textview{frame, 3600}.release();
    word0 = owners370(value18);
    textview{frame, 5792}.release();
    word0 = owners370(value22);
    textview{frame, 5056}.release();
    word0 = owners370(value39);
    textview{frame, 7248}.release();
    word0 = owners370(value21);
    textview{frame, 6512}.release();
    word0 = owners370(value17);
    textview{frame, 8704}.release();
    word0 = owners370(value20);
    textview{frame, 7968}.release();
    word0 = owners370(value38);
    textview{frame, 10160}.release();
    word0 = owners370(value19);
    textview{frame, 9424}.release();
    word0 = owners370(value26);
    textview{frame, 11616}.release();
    word0 = owners370(value28);
    textview{frame, 10880}.release();
    word0 = owners370(value37);
    word0 = owners514((frame + 23704u));
    textview{frame, 18632}.release();
    word0 = owners370(value36);
    textview{frame, 19352}.release();
    word0 = owners370(value35);
    textview{frame, 20072}.release();
    word0 = owners370(value34);
    textview{frame, 20792}.release();
    word0 = owners370(value33);
    textview{frame, 21512}.release();
    word0 = owners370(value32);
    textview{frame, 22232}.release();
    word0 = owners370(value31);
    textview{frame, 22952}.release();
    word0 = owners370(value30);
    textview{frame, 23672}.release();
    word0 = owners370(value29);
    clientmem::popframe(frame, 79360);
}

// 原函式 2081
void owners2081(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    if (!load<U8>(input, 7)) {
        value2 = input + 37376u;
        do {
            owners2081((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = load<U8>(input, 6);
            value4 = U32(value1 < value3);
            ++value1;
        } while (value4);
        if (!value3) goto done2;
        value2 = input + 8u;
        value1 = 0u;
        do {
            value3 = value2 + (value1 * 12456u);
            word0 = owners515((value3 + 6160u));
            word0 = owners514((value3 + 40u));
            ++value1;
            word0 = value1;
        } while (word0 < U32(load<U8>(input, 6)));
        goto done2;
    }
    if (!load<U8>(input, 6)) goto done2;
    value2 = input + 8u;
    do {
        value3 = value2 + (value1 * 12456u);
        word0 = owners515((value3 + 6160u));
        word0 = owners514((value3 + 40u));
        ++value1;
        word0 = value1;
    } while (word0 < U32(load<U8>(input, 6)));
done2:;
    freeblock(input);
}

// 原函式 2087
void owners2087(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock2;
    U32 frame = 0, word0, word1, word3;
    U32 allocatedblock;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    word3 = clientstate::discoveryactive::get();
    word0 = (U32(load<U8>(((input >> 3) + (word3 ? 5655584u : 6490601u)), 0u)) >> ((input & 7u) & 31)) & 1u;
    if (!(!word0)) {
        if (!load<U8>(5715636u, 0)) {
            recordwriters561();
            store<U8>(5715636u, 0, 1u);
        }
        value2 = U32(U32(input > 111u) ? 0u : input) * 56u;
        value5 = value2 + 5709404u;
        value1 = value2 + 5709416u;
        word0 = value1;
        if (load<U8>(word0, 0)) {
            value3 = load<U32>(value5, 0);
            value6 = load<U32>(value5, 8);
            goto done6;
        }
        store<U32>(value5, 0, 0u);
        value10 = value2 + 5709408u;
        store<U64>(value10, 0, 0ull);
        store<U8>(value1, 0, 1u);
        value11 = value2 + 5709368u;
        value12 = value2 + 5709412u;
        value2 = 0u;
        do {
            value1 = value8 * 56u;
            value4 = load<U8>((value1 + 5709392u), 0u);
            if (!value4) goto done9;
            value1 = value1 + 5709393u;
            value9 = value4 + value1;
            value4 = U32(load<U8>(value11, 0));
            do {
                if (!(value4 != U32(load<U8>(value1, 0)))) goto branch11;
                ++value1;
                word1 = value1;
            } while (value9 != word1);
            goto done9;
        branch11:;
            value4 = value3 + 1u;
            if (value4 > value2) {
                value1 = value2 ? (value2 << 1) : 64u;
                do {
                    value2 = value1;
                    value1 = value2 << 1;
                } while (value2 < value4);
                allocatedblock = allocblock(value2);
                value1 = copymemory(allocatedblock, value6, value3);
                freeblock(value6);
                store<U32>(value10, 0, value2);
                store<U32>(value12, 0, value1);
                value6 = value1;
            }
            store<U8>((value3 + value6), 0u, value8);
            store<U32>(value5, 0, value4);
            value3 = value4;
        done9:;
            ++value8;
            word0 = value8;
        } while (word0 != 112u);
    done6:;
        if (value3) {
            value1 = value3 + value6;
            do {
                owners2087(U32(load<U8>(value6, 0)));
                ++value6;
                word0 = value6;
            } while (word0 != value1);
        }
        value1 = 0u;
        value9 = U32(load<U8>(clientmem::worldactive, 0));
        value7 = newblock(28u);
        store<U64>(value7, 12, 0ull);
        store<U32>(value7, 0, 4429636u);
        store<U64>(value7, 4, 0ull);
        value4 = allocblock(64u);
        store<U32>(value7, 24, value4);
        store<U32>(value7, 20, 64u);
        store<U8>(value4, 0, 41u);
        do {
            value2 = value1;
            value3 = input > 127u;
            store<U8>((value2 + (frame + 8u)), 0u, ((input & 127u) | (value3 << 7)));
            value1 = value2 + 1u;
            input = input >> 7;
        } while (value3);
        value3 = value2 + 2u;
        if (value2 < 63u) {
            value2 = value4;
            goto done17;
        }
        value2 = 128u;
        do {
            input = value2;
            value2 = input << 1;
        } while (input < value3);
        value2 = allocblock(input);
        store<U8>(value2, 0, 41u);
        freeblock(value4);
        store<U32>(value7, 24, value2);
        store<U32>(value7, 20, input);
    done17:;
        word0 = copymemory((value2 + 1u), (frame + 8u), value1);
        store<U32>(value7, 16, value3);
        value5 = (value9 & 1u) ? clientmem::worldbase : 0u;
        value6 = load<U32>(value5, 1428);
        store<U32>(value5, 1428, (value6 + 1u));
        input = load<U32>(value5, 1420);
        word0 = input;
        value3 = load<U32>(value5, 1416);
        value11 = value3 + 1u;
        if (word0 < value11) {
            value1 = input ? (input << 1) : 4u;
            do {
                input = value1;
                value1 = input << 1;
            } while (input < value11);
            value8 = 0u;
            value4 = (value9 & 1u) ? clientmem::worldbase : 0u;
            value12 = load<U32>(value4, 1424);
            allocatedblock2 = allocblock((input << 4));
            value2 = load<U32>(value5, 1416);
            if (value2) {
                do {
                    value1 = value8 << 4;
                    value10 = allocatedblock2 + value1;
                    value1 = value1 + value12;
                    store<U32>(value10, 0, load<U32>(value1, 0));
                    store<U32>(value10, 4, load<U32>(value1, 4));
                    store<U32>(value10, 8, load<U32>(value1, 8));
                    store<U64>(value1, 4, 0ull);
                    store<U8>(value10, 12, U32(load<U8>(value1, 12)));
                    ++value8;
                    word0 = value8;
                } while (word0 != value2);
            }
            freeblock(value12);
            store<U32>(value5, 1420, input);
            store<U32>(value4, 1424, allocatedblock2);
        }
        input = load<U32>(value5, 1424) + (value3 << 4);
        store<U32>(input, 4, (value7 + 12u));
        store<U32>(input, 0, value6);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, value7);
        store<U32>(value5, 1416, value11);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2088
void owners2088(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 frame = 0, value8 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock;
    U32 value13 = 0, word0, word3;
    frame = clientmem::pushframe(16);
    clientstate::ensurediscovery();
    word3 = clientstate::discoveryactive::get();
    word0 = !((U32(load<U8>(((input >> 3) + (word3 ? 5655584u : 6490601u)), 0u)) >> ((input & 7u) & 31)) & 1u);
    if (!(!word0)) {
        if (!load<U8>(5715636u, 0)) {
            recordwriters561();
            store<U8>(5715636u, 0, 1u);
        }
        value1 = U32(U32(input > 111u) ? 0u : input) * 56u;
        value2 = load<U8>((value1 + 5709392u), 0u);
        if (value2) {
            value1 = value1 + 5709393u;
            value2 = value1 + value2;
            do {
                owners2088(U32(load<U8>(value1, 0)));
                ++value1;
                word0 = value1;
            } while (word0 != value2);
        }
        value5 = U32(load<U8>(clientmem::worldactive, 0));
        value3 = newblock(28u);
        store<U64>(value3, 12, 0ull);
        store<U32>(value3, 0, 4429636u);
        store<U64>(value3, 4, 0ull);
        value2 = allocblock(64u);
        store<U32>(value3, 24, value2);
        store<U32>(value3, 20, 64u);
        store<U8>(value2, 0, 4u);
        do {
            value1 = value6;
            value4 = input > 127u;
            store<U8>((value1 + (frame + 8u)), 0u, ((input & 127u) | (value4 << 7)));
            value6 = value1 + 1u;
            input = input >> 7;
        } while (value4);
        value4 = value1 + 2u;
        if (value1 < 63u) {
            value1 = value2;
            goto done9;
        }
        value1 = 128u;
        do {
            input = value1;
            value1 = input << 1;
        } while (input < value4);
        value1 = allocblock(input);
        store<U8>(value1, 0, 4u);
        freeblock(value2);
        store<U32>(value3, 24, value1);
        store<U32>(value3, 20, input);
    done9:;
        word0 = copymemory((value1 + 1u), (frame + 8u), value6);
        store<U32>(value3, 16, value4);
        value2 = (value5 & 1u) ? clientmem::worldbase : 0u;
        value10 = load<U32>(value2, 1428);
        store<U32>(value2, 1428, (value10 + 1u));
        input = load<U32>(value2, 1420);
        word0 = input;
        value11 = load<U32>(value2, 1416);
        value4 = value11 + 1u;
        if (word0 < value4) {
            input = input ? (input << 1) : 4u;
            do {
                value1 = input;
                input = value1 << 1;
            } while (value1 < value4);
            value6 = 0u;
            value12 = (value5 & 1u) ? clientmem::worldbase : 0u;
            value8 = load<U32>(value12, 1424);
            allocatedblock = allocblock((value1 << 4));
            value13 = load<U32>(value2, 1416);
            if (value13) {
                do {
                    input = value6 << 4;
                    value5 = allocatedblock + input;
                    input = input + value8;
                    store<U32>(value5, 0, load<U32>(input, 0));
                    store<U32>(value5, 4, load<U32>(input, 4));
                    store<U32>(value5, 8, load<U32>(input, 8));
                    store<U64>(input, 4, 0ull);
                    store<U8>(value5, 12, U32(load<U8>(input, 12)));
                    ++value6;
                    word0 = value6;
                } while (word0 != value13);
            }
            freeblock(value8);
            store<U32>(value2, 1420, value1);
            store<U32>(value12, 1424, allocatedblock);
        }
        input = load<U32>(value2, 1424) + (value11 << 4);
        store<U32>(input, 4, (value3 + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, value3);
        store<U32>(value2, 1416, value4);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2091
void owners2091(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    value2 = load<U8>(arg1, 428);
    if (value2 == U32(load<U8>(arg2, 428))) {
        if (!value2) goto done2;
        owners2489(arg1, arg2);
        return;
    }
    if (value2) {
        if (!load<U8>(arg1, 424)) goto done5;
        arg2 = load<U32>(arg1, 420);
        if (arg2 == 4294967295u) goto done5;
        releasepathid(arg2);
        store<U32>(arg1, 420, 4294967295u);
    done5:;
        if (!load<U8>(arg1, 416)) goto done6;
        arg2 = load<U32>(arg1, 408);
        if (!arg2) goto done6;
        value2 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value2 - 1u));
        if (value2 != 1u) goto done6;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done6:;
        if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done7;
        arg2 = load<U32>(arg1, 376);
        if (!arg2) goto done7;
        freeblock(arg2);
    done7:;
        if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done8;
        arg2 = load<U32>(arg1, 300);
        if (!arg2) goto done8;
        freeblock(arg2);
    done8:;
        if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done9;
        arg2 = load<U32>(arg1, 256);
        if (!arg2) goto done9;
        freeblock(arg2);
    done9:;
        store<U8>(arg1, 428, 0u);
        return;
    }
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
    value4 = browserhooks546(arg1, arg2);
    value2 = load<U8>(arg1, 416);
    if (value2 == U32(load<U8>(arg2, 416))) {
        if (!value2) goto done10;
        if (arg2 == value4) goto done12;
        value3 = load<U32>(arg2, 408);
        if (value3) {
            store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
        }
        value2 = load<U32>(arg1, 408);
        store<U32>(arg1, 408, value3);
        if (!value2) goto done12;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done12;
        indirect371((value2 + 4u));
        freeblock(value2);
    done12:;
        store<U16>(value4, 412, U32(load<U16>(arg2, 412)));
        goto done10;
    }
    if (value2) {
        arg2 = load<U32>(arg1, 408);
        if (!arg2) goto done15;
        value2 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value2 - 1u));
        if (value2 != 1u) goto done15;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done15:;
        store<U8>(arg1, 416, 0u);
        goto done10;
    }
    value2 = load<U32>(arg2, 408);
    if (value2) {
        store<U32>(value2, 0, (load<U32>(value2, 0) + 1u));
    }
    store<U32>(arg1, 408, value2);
    store<U16>(value4, 412, U32(load<U16>(arg2, 412)));
    store<U8>(arg1, 416, 1u);
done10:;
    store<U8>(arg1, 428, 1u);
done2:;
}

// 原函式 2102
void owners2102(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    beginpath(load<U32>(value3, 228));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    roundedrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8, 5.0f, 5.0f, 5.0f, 5.0f);
    fillpath(load<U32>(value3, 228));
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg1 = load<U32>(frame, 432);
    if (arg1 == 4294967295u) goto done3;
    releasepathid(arg1);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg1 = load<U32>(frame, 420);
    if (!arg1) goto done4;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done4;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg1 = load<U32>(frame, 388);
    if (!arg1) goto done5;
    freeblock(arg1);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg1 = load<U32>(frame, 312);
    if (!arg1) goto done6;
    freeblock(arg1);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg1 = load<U32>(frame, 268);
    if (!arg1) goto done7;
    freeblock(arg1);
done7:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2131
void owners2131(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg1 = load<U32>(frame, 432);
    if (arg1 == 4294967295u) goto done3;
    releasepathid(arg1);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg1 = load<U32>(frame, 420);
    if (!arg1) goto done4;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done4;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg1 = load<U32>(frame, 388);
    if (!arg1) goto done5;
    freeblock(arg1);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg1 = load<U32>(frame, 312);
    if (!arg1) goto done6;
    freeblock(arg1);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg1 = load<U32>(frame, 268);
    if (!arg1) goto done7;
    freeblock(arg1);
done7:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2133
void owners2133(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg2 = load<U32>(frame, 432);
    if (arg2 == 4294967295u) goto done3;
    releasepathid(arg2);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg2 = load<U32>(frame, 420);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 388);
    if (!arg2) goto done5;
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg2 = load<U32>(frame, 312);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg2 = load<U32>(frame, 268);
    if (!arg2) goto done7;
    freeblock(arg2);
done7:;
    word0 = load<U32>(arg1, 456);
    if (word0 != load<U32>(5438104u, 0)) goto done8;
    if (!load<U8>(arg1, 448)) {
        if (!load<U32>(arg1, 520)) goto done8;
    }
    store<U8>(5354106u, 0, 0u);
done8:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2135
void owners2135(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg2 = load<U32>(frame, 432);
    if (arg2 == 4294967295u) goto done3;
    releasepathid(arg2);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg2 = load<U32>(frame, 420);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 388);
    if (!arg2) goto done5;
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg2 = load<U32>(frame, 312);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg2 = load<U32>(frame, 268);
    if (!arg2) goto done7;
    freeblock(arg2);
done7:;
    word0 = load<U32>(arg1, 456);
    if (word0 != load<U32>(5438104u, 0)) goto done8;
    word0 = load<U8>(arg1, 448);
    if (!(word0 | load<U32>(arg1, 520))) goto done8;
    if (!load<U8>(6277119u, 0)) goto done8;
    store<U8>(6277119u, 0, 0u);
done8:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2138
void owners2138(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg2 = load<U32>(frame, 432);
    if (arg2 == 4294967295u) goto done3;
    releasepathid(arg2);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg2 = load<U32>(frame, 420);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 388);
    if (!arg2) goto done5;
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg2 = load<U32>(frame, 312);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg2 = load<U32>(frame, 268);
    if (!arg2) goto done7;
    freeblock(arg2);
done7:;
    word0 = load<U32>(arg1, 456);
    if (word0 != load<U32>(5438104u, 0)) goto done8;
    if (!load<U8>(arg1, 448)) {
        if (!load<U32>(arg1, 520)) goto done8;
    }
    store<U8>(5338786u, 0, 0u);
done8:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2139
void owners2139(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 allocatedblock;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    value6 = load<U32>(arg2, 0);
    if (!value6) {
        arg3 = 0u;
        goto done4;
    }
    value16 = load<F32>(arg3, 12);
    value14 = load<F32>(arg3, 8);
    value17 = load<F32>(arg3, 4);
    value15 = load<F32>(arg3, 0);
    arg3 = 0u;
    do {
        if (arg3 <= value4) {
            value3 = arg3 ? (arg3 << 1) : 1u;
            do {
                arg3 = value3;
                value3 = arg3 << 1;
            } while (arg3 <= value4);
            allocatedblock = allocblock((arg3 * 40u));
            value3 = copymemory(allocatedblock, value5, (value4 * 40u));
            freeblock(value5);
            value5 = value3;
        }
        value3 = value5 + (value4 * 40u);
        store<U64>(value3, 0, 0ull);
        store<U64>(value3, 32, 0ull);
        store<U64>(value3, 24, 0ull);
        store<U64>(value3, 16, 0ull);
        store<U64>(value3, 8, 0ull);
        value3 = value4 + 1u;
        value4 = value3;
        word0 = value4;
    } while (value3 != value6);
    value3 = load<U32>(arg2, 0);
    if (!value3) {
    done4:;
        goto done2;
    }
    value4 = load<U32>(arg2, 8);
    value7 = value4 + (value3 * 744u);
    value3 = 4294967295u;
    do {
        ++value3;
        arg2 = value5 + (value3 * 40u);
        store<U64>(arg2, 16, 4751297607997587456ull);
        store<F32>(arg2, 12, value16);
        store<F32>(arg2, 8, value14);
        store<F32>(arg2, 4, value17);
        store<F32>(arg2, 0, value15);
        store<U64>(arg2, 32, 4751297607997587456ull);
        store<U64>(arg2, 24, 4751297607997587456ull);
        value9 = value9 + 110.0f;
        value11 = value11 + 110.0f;
        value13 = value13 + 110.0f;
        value10 = __builtin_wasm_max_f32(value10, 30.0f);
        value12 = __builtin_wasm_max_f32(value12, 30.0f);
        value8 = __builtin_wasm_max_f32(value8, 30.0f);
        value14 = __builtin_wasm_max_f32((value14 + -110.0f), 0.0f);
        value15 = __builtin_wasm_max_f32((value15 + -110.0f), 0.0f);
        value4 = value4 + 744u;
        word0 = value4;
    } while (word0 != value7);
done2:;
    store<U32>(arg1, 24, value6);
    store<F32>(arg1, 20, value12);
    store<F32>(arg1, 16, value11);
    store<F32>(arg1, 12, value10);
    store<F32>(arg1, 8, value9);
    store<F32>(arg1, 4, value8);
    store<F32>(arg1, 0, value13);
    store<U32>(arg1, 32, value5);
    store<U32>(arg1, 28, arg3);
}

// 原函式 2166
void owners2166(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F64 value6 = 0, value7 = 0;
    F64 minimum;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(448);
    value3 = load<U32>(arg2, 24);
    value6 = load<F64>(value3, 168);
    value7 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value7 != 1.0) {
        value7 = value6 * value7;
        minimum = __builtin_wasm_min_f64(value7, 1.0);
        value7 = U32(value7 < 0.0) ? 0.0 : minimum;
        store<F64>(value3, 168, value7);
        setopacity(load<U32>(value3, 228), F32(value7));
    }
    value4 = U32(load<U16>(arg1, 0));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 6, value5);
    store<U8>(frame, 442, value5);
    store<U16>(frame, 440, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value3, (frame + 4u));
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 8u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 436)) goto done3;
    arg2 = load<U32>(frame, 432);
    if (arg2 == 4294967295u) goto done3;
    releasepathid(arg2);
    store<U32>(frame, 432, 4294967295u);
done3:;
    if (!load<U8>(frame, 428)) goto done4;
    arg2 = load<U32>(frame, 420);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    if (!(U32(load<U8>(frame, 396)) & 1u)) goto done5;
    arg2 = load<U32>(frame, 388);
    if (!arg2) goto done5;
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>(frame, 320)) & 1u)) goto done6;
    arg2 = load<U32>(frame, 312);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>(frame, 276)) & 1u)) goto done7;
    arg2 = load<U32>(frame, 268);
    if (!arg2) goto done7;
    freeblock(arg2);
done7:;
    word0 = load<U32>(arg1, 456);
    if (word0 != load<U32>(5438104u, 0)) goto done8;
    if (!load<U8>(arg1, 448)) {
        if (!load<U32>(arg1, 520)) goto done8;
    }
    store<U8>(5990576u, 0, 0u);
done8:;
    const F64 minimum2 = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum2;
    store<F64>(value3, 168, value6);
    setopacity(load<U32>(value3, 228), F32(value6));
    clientmem::popframe(frame, 448);
}

// 原函式 2173
void owners2173() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 copydest;
    U32 allocatedblock;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    value9 = fillmemory(6474616u, 0u, 120u);
    do {
        if (!U32(load<U8>((value4 + 4429248u), 0u))) {
            value2 = U32(load<U8>((value4 + 4521328u), 0u)) * 12u;
            value10 = value2 + 6474620u;
            value0 = load<U32>(value10, 0);
            word0 = value0;
            value3 = value2 + value9;
            value6 = load<U32>(value3, 0);
            value7 = value6 + 1u;
            if (word0 >= value7) {
                value1 = load<U32>((value2 + 6474624u), 0u);
                goto done4;
            }
            value1 = value0 ? (value0 << 1) : 16u;
            do {
                value0 = value1;
                value1 = value0 << 1;
            } while (value0 < value7);
            value5 = value2 + 6474624u;
            value8 = load<U32>(value5, 0);
            value1 = allocblock((value0 << 2));
            copydest = copymemory(value1, value8, (value6 << 2));
            freeblock(value8);
            store<U32>(value10, 0, value0);
            store<U32>(value5, 0, copydest);
        done4:;
            store<U32>((value1 + (value6 << 2)), 0u, value4);
            store<U32>(value3, 0, value7);
        }
        ++value4;
        word0 = value4;
    } while (word0 != 142u);
    value1 = 6474616u;
    do {
        value5 = load<U32>(value1, 8);
        value3 = load<U32>(value1, 0);
        value0 = value3 << 2;
        value2 = value5 + value0;
        if (S32(value3) <= 128) {
            recordwriters956(value5, value2, value3, 0u, 0u);
            goto done8;
        }
        allocatedblock = newblock(value0);
        recordwriters956(value5, value2, value3, allocatedblock, value3);
        freeblock(allocatedblock);
    done8:;
        value1 = value1 + 12u;
        word0 = value1;
    } while (word0 != 6474736u);
}

// 原函式 2174
void owners2174(U32 input) {
    U32 word0;
    textview{input, 1620}.release();
    word0 = owners370((input + 960u));
    textview{input, 804}.release();
    textview{input, 756}.release();
    textview{input, 72}.release();
    textview{input, 24}.release();
}

// 原函式 2176
void owners2176(U32 input) {
    U32 word0;
    textview{input, 912}.release();
    word0 = owners370((input + 248u));
    textview{input, 76}.release();
    textview{input, 28}.release();
}

// 原函式 2181
void owners2181(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, real0, real1;
    U64 value19 = 0, value20 = 0;
    frame = clientmem::pushframe(80);
    if (load<U8>(arg2, 264)) goto done2;
    value15 = load<F32>((arg3 + 8u), 0u);
    value9 = load<F32>(arg3, 4);
    value7 = load<F32>(arg3, 12);
    value6 = load<F32>(arg3, 0);
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    value8 = paths389(arg2);
    value11 = load<F32>(arg2, 40);
    value5 = load<F32>(arg2, 44);
    store<F32>(frame, 32, (__builtin_wasm_max_f32((value15 + -20.0f), 0.0f)));
    store<F32>(frame, 24, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    real1 = value7;
    value7 = F32((F64(value5) * 1.4));
    value17 = __builtin_wasm_max_f32((real1 - value7), 0.0f);
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value17 + -20.0f), 0.0f)));
    value18 = __builtin_wasm_max_f32((value9 - value7), 0.0f);
    store<F32>(frame, 28, (__builtin_wasm_max_f32((value18 + -20.0f), 0.0f)));
    real0 = value8;
    value5 = value5 * value11;
    value5 = value5 + value5;
    real1 = value5;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word1 = 2147483648u;
done3:;
    value9 = real0 + (F32(S32((word1 << 1))));
    value5 = U32(value9 > 0.0f) ? value9 : 0.0f;
    if (!load<U8>(arg2, 104)) {
        owners2035((frame + 40u), (arg2 + 52u), (frame + 24u));
        value4 = U32(load<U8>(arg2, 104));
        arg3 = arg2 + 68u;
        store<U64>(arg3, 16, load<U64>(frame, 56));
        store<U64>(arg3, 8, load<U64>(frame, 48));
        store<U64>(arg3, 0, load<U64>(frame, 40));
        if (value4) {
            if (arg3 == (frame + 40u)) {
                word0 = load<U32>(arg2, 100);
                goto done6;
            }
            store<U32>(arg2, 92, 0u);
            freeblock(load<U32>(arg2, 100));
            store<U32>(arg2, 92, load<U32>(frame, 64));
            store<U32>(arg2, 96, load<U32>(frame, 68));
            store<U32>(arg2, 100, load<U32>(frame, 72));
            store<U64>(frame, 68, 0ull);
            word0 = 0u;
            goto done6;
        }
        store<U32>(arg2, 92, load<U32>(frame, 64));
        store<U32>(arg2, 96, load<U32>(frame, 68));
        store<U32>(arg2, 100, load<U32>(frame, 72));
        store<U64>(frame, 68, 0ull);
        store<U8>(arg2, 104, 1u);
        word0 = 0u;
    done6:;
        arg3 = word0;
        store<U32>(frame, 64, 0u);
        freeblock(arg3);
    }
    value12 = load<F32>(arg2, 68);
    value13 = load<F32>(arg2, 76);
    value14 = load<F32>(arg2, 84);
    value10 = load<F32>(arg2, 72);
    value16 = load<F32>(arg2, 80);
    value8 = value7 + 0.0f;
    value11 = load<F32>(arg2, 88) + 20.0f;
    store<F32>(arg2, 140, ((value8 + value11) + 20.0f));
    value16 = value16 + 20.0f;
    store<F32>(arg2, 132, ((value8 + value16) + 20.0f));
    real1 = value8;
    value8 = value10 + 20.0f;
    store<F32>(arg2, 124, ((real1 + value8) + 20.0f));
    value14 = value14 + 20.0f;
    value10 = U32(value5 < value14) ? value14 : value5;
    store<F32>(arg2, 136, (U32(value6 > value10) ? value6 : value10));
    value13 = value13 + 20.0f;
    value10 = U32(value5 < value13) ? value13 : value5;
    store<F32>(arg2, 128, (U32(value6 > value10) ? value6 : value10));
    value12 = value12 + 20.0f;
    value5 = U32(value5 < value12) ? value12 : value5;
    store<F32>(arg2, 120, (U32(value5 < value6) ? value6 : value5));
    value19 = load<U64>(frame, 16);
    value20 = load<U64>(frame, 8);
    store<U32>(arg2, 244, 1101004800u);
    store<U32>(arg2, 252, 1101004800u);
    store<F32>(arg2, 160, value9);
    store<F32>(arg2, 164, value7);
    store<F32>(arg2, 168, value9);
    store<F32>(arg2, 172, value7);
    store<F32>(arg2, 176, value9);
    store<F32>(arg2, 180, value7);
    store<F32>(arg2, 184, value6);
    store<F32>(arg2, 188, value18);
    store<F32>(arg2, 192, value15);
    store<F32>(arg2, 196, value17);
    store<F32>(arg2, 200, value12);
    store<F32>(arg2, 204, value8);
    store<F32>(arg2, 208, value13);
    store<F32>(arg2, 212, value16);
    store<F32>(arg2, 216, value14);
    store<F32>(arg2, 220, value11);
    store<F32>(arg2, 224, value6);
    store<F32>(arg2, 228, (__builtin_wasm_max_f32((value18 - value8), 0.0f)));
    store<F32>(arg2, 232, value15);
    store<F32>(arg2, 236, (__builtin_wasm_max_f32((value17 - value11), 0.0f)));
    store<F32>(arg2, 240, value6);
    store<F32>(arg2, 248, value6);
    store<F32>(arg2, 256, value6);
    store<U32>(arg2, 260, 1101004800u);
    store<U64>(arg2, 144, value20);
    store<U64>(arg2, 152, value19);
    if (load<U8>(arg2, 264)) goto done2;
    store<U8>(arg2, 264, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 120));
    store<U64>(arg1, 16, load<U64>(arg2, 136));
    store<U64>(arg1, 8, load<U64>(arg2, 128));
    clientmem::popframe(frame, 80);
}

// 原函式 2182
void owners2182(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 value9 = 0, word0;
    U32 allocatedblock;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, real1;
    frame = clientmem::pushframe(48);
    if (!load<U8>(arg2, 52)) {
        store<U64>(frame, 16, load<U64>(arg3, 8));
        store<U64>(frame, 8, load<U64>(arg3, 0));
        arg3 = 0u;
        value7 = load<U32>(arg2, 0);
        if (!value7) {
            goto done5;
        }
        do {
            if (arg3 <= value5) {
                value4 = arg3 ? (arg3 << 1) : 1u;
                do {
                    arg3 = value4;
                    value4 = arg3 << 1;
                } while (arg3 <= value5);
                allocatedblock = allocblock((arg3 * 40u));
                copydest = copymemory(allocatedblock, value6, (value5 * 40u));
                freeblock(value6);
                value6 = copydest;
            }
            value4 = value6 + (value5 * 40u);
            store<U64>(value4, 0, 0ull);
            store<U64>(value4, 32, 0ull);
            store<U64>(value4, 24, 0ull);
            store<U64>(value4, 16, 0ull);
            store<U64>(value4, 8, 0ull);
            value4 = value5 + 1u;
            value5 = value4;
            word0 = value5;
        } while (value4 != value7);
        value4 = load<U32>(arg2, 0);
        if (!value4) {
        done5:;
            goto done3;
        }
        value5 = load<U32>(arg2, 8);
        value9 = value5 + (value4 * 268u);
        value8 = 4294967295u;
        do {
            ++value8;
            value4 = value6 + (value8 * 40u);
            store<U64>(value4, 0, load<U64>(frame, 8));
            store<U64>(value4, 8, load<U64>(frame, 16));
            owners2181((frame + 24u), value5, (frame + 8u));
            store<U64>(value4, 32, load<U64>(frame, 40));
            store<U64>(value4, 24, load<U64>(frame, 32));
            store<U64>(value4, 16, load<U64>(frame, 24));
            real1 = load<F32>(frame, 12);
            value17 = load<F32>(frame, 28);
            store<F32>(frame, 12, (__builtin_wasm_max_f32((real1 - value17), 0.0f)));
            real1 = load<F32>(frame, 20);
            value18 = load<F32>(frame, 44);
            store<F32>(frame, 20, (__builtin_wasm_max_f32((real1 - value18), 0.0f)));
            value13 = load<F32>(frame, 32);
            value11 = U32(value11 < value13) ? value13 : value11;
            value13 = load<F32>(frame, 40);
            value12 = U32(value12 < value13) ? value13 : value12;
            value13 = load<F32>(frame, 24);
            value10 = U32(value10 < value13) ? value13 : value10;
            value15 = value15 + load<F32>(frame, 36);
            value16 = value16 + value18;
            value14 = value14 + value17;
            value5 = value5 + 268u;
            word0 = value5;
        } while (word0 != value9);
    done3:;
        store<F32>(arg2, 36, value16);
        store<F32>(arg2, 32, value12);
        store<F32>(arg2, 28, value15);
        store<F32>(arg2, 24, value11);
        store<F32>(arg2, 20, value14);
        store<F32>(arg2, 16, value10);
        if (load<U8>(arg2, 52)) {
            store<U32>(arg2, 40, 0u);
            freeblock(load<U32>(arg2, 48));
            goto done11;
        }
        store<U8>(arg2, 52, 1u);
    done11:;
        store<U32>(arg2, 48, value6);
        store<U32>(arg2, 44, arg3);
        store<U32>(arg2, 40, value7);
    }
    store<U64>(arg1, 0, load<U64>(arg2, 16));
    store<U64>(arg1, 16, load<U64>(arg2, 32));
    store<U64>(arg1, 8, load<U64>(arg2, 24));
    clientmem::popframe(frame, 48);
}

// 原函式 2187
void owners2187(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>(input, 8);
    value2 = load<U32>(input, 0);
    if (value2) {
        value2 = value1 + (value2 << 5);
        do {
            textview{value1, 12}.release();
            textview{value1}.release();
            value1 = value1 + 32u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 8);
    }
    store<U32>(input, 0, 0u);
    freeblock(value1);
}

// 原函式 2189
U32 owners2189(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    store<U64>(arg1, 4, 0ull);
    if (arg3) {
        value4 = 2u;
        do {
            value3 = value4;
            value4 = value3 << 1;
        } while (arg3 > value3);
        value8 = allocblock((value3 << 5));
        store<U32>(arg1, 8, value8);
        store<U32>(arg1, 4, value3);
        store<U32>(arg1, 0, arg3);
        do {
            value3 = value5 << 5;
            value4 = value8 + value3;
            value3 = arg2 + value3;
            if (S32(load<S8>(value3, 11)) >= 0) {
                store<U64>(value4, 0, load<U64>(value3, 0));
                store<U32>(value4, 8, load<U32>(value3, 8));
                goto done6;
            }
            word1 = load<U32>(value3, 0);
            initterminatedtext(value4, word1, load<U32>(value3, 4));
        done6:;
            value6 = value3 + 12u;
            value7 = value4 + 12u;
            if (S32(load<S8>(value3, 23)) >= 0) {
                store<U64>(value7, 0, load<U64>(value6, 0));
                store<U32>(value7, 8, load<U32>(value6, 8));
                goto done8;
            }
            word1 = load<U32>(value6, 0);
            initterminatedtext(value7, word1, load<U32>(value3, 16));
        done8:;
            store<U32>(value4, 24, load<U32>(value3, 24));
            store<U8>(value4, 28, U32(load<U8>(value3, 28)));
            ++value5;
            word0 = value5;
        } while (word0 != arg3);
        goto done2;
    }
    store<U32>(arg1, 0, 0u);
done2:;
    return arg1;
}

// 原函式 2190
void owners2190(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    textview{input, 584}.release();
    textview{input, 536}.release();
    textview{input, 488}.release();
    textview{input, 440}.release();
    textview{input, 392}.release();
    textview{input, 344}.release();
    textview{input, 296}.release();
    textview{input, 248}.release();
    textview{input, 200}.release();
    textview{input, 152}.release();
    textview{input, 104}.release();
    textview{input, 56}.release();
    value1 = load<U32>(input, 28);
    value2 = load<U32>(input, 20);
    if (value2) {
        value2 = value1 + (value2 * 48u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 48u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 28);
    }
    store<U32>(input, 20, 0u);
    freeblock(value1);
    textview{input, 4}.release();
}

// 原函式 2192
void owners2192(U32 input) {
    U32 word0;
    textview{input, 1576}.release();
    word0 = owners370((input + 896u));
    textview{input, 688}.release();
    word0 = owners370((input + 8u));
}

// 原函式 2193
void owners2193(U32 arg1, U32 arg2) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    frame = clientmem::pushframe(2016);
    store<U32>(frame, 0, load<U32>(arg2, 0));
    value5 = recordwriters367((frame + 8u), (arg2 + 8u));
    store<U32>(value5, 0, 4428252u);
    store<U16>(frame, 636, U32(load<U16>(arg2, 636)));
    store<U64>(frame, 648, load<U64>(arg2, 648));
    store<U64>(frame, 656, load<U64>(arg2, 656));
    store<U64>(frame, 640, load<U64>(arg2, 640));
    store<U8>(frame, 664, U32(load<U8>(arg2, 664)));
    store<U8>(frame, 684, U32(load<U8>(arg2, 684)));
    store<U64>(frame, 676, load<U64>(arg2, 676));
    store<U64>(frame, 668, load<U64>(arg2, 668));
    store<U32>(frame, 696, load<U32>(arg2, 696));
    store<U64>(frame, 688, load<U64>(arg2, 688));
    store<U32>(arg2, 696, 0u);
    store<U64>(arg2, 688, 0ull);
    store<U64>(frame, 708, load<U64>(arg2, 708));
    store<U64>(frame, 700, load<U64>(arg2, 700));
    store<U32>(frame, 724, load<U32>(arg2, 724));
    const U32 copydest = copymemory((frame + 728u), (arg2 + 728u), 148u);
    store<U8>(frame, 880, U32(load<U8>(arg2, 880)));
    store<U32>(frame, 892, load<U32>(arg2, 892));
    const U32 copydest2 = copymemory((frame + 896u), (arg2 + 896u), 108u);
    store<U32>(frame, 1008, load<U32>(frame, 0));
    arg2 = recordwriters367((frame + 1016u), value5);
    store<U32>(arg2, 0, 4428252u);
    value7 = frame + 1644u;
    store<U16>(value7, 0, U32(load<U16>(frame, 636)));
    value8 = frame + 1656u;
    store<U64>(value8, 0, load<U64>(frame, 648));
    value9 = frame + 1664u;
    store<U64>(value9, 0, load<U64>(frame, 656));
    value10 = frame + 1684u;
    store<U64>(value10, 0, load<U64>(frame, 676));
    value11 = frame + 1692u;
    store<U8>(value11, 0, U32(load<U8>(frame, 684)));
    value6 = frame + 1704u;
    store<U32>(value6, 0, load<U32>(frame, 696));
    store<U64>(frame, 1648, load<U64>(frame, 640));
    store<U8>(frame, 1672, U32(load<U8>(frame, 664)));
    store<U64>(frame, 1676, load<U64>(frame, 668));
    store<U64>(frame, 1696, load<U64>(frame, 688));
    store<U32>(frame, 696, 0u);
    value12 = frame + 1716u;
    store<U64>(value12, 0, load<U64>(frame, 708));
    store<U64>(frame, 688, 0ull);
    store<U64>(frame, 1708, load<U64>(frame, 700));
    store<U32>(frame, 1732, load<U32>(frame, 724));
    const U32 copydest3 = copymemory((frame + 1736u), copydest, 148u);
    store<U8>(frame, 1888, U32(load<U8>(frame, 880)));
    store<U32>(frame, 1900, load<U32>(frame, 892));
    const U32 copydest4 = copymemory((frame + 1904u), copydest2, 108u);
    store<U32>(arg1, 8, load<U32>(frame, 1008));
    store<U32>((recordwriters367((arg1 + 16u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(value7, 0)));
    store<U64>(arg1, 648, load<U64>(frame, 1648));
    store<U64>(arg1, 656, load<U64>(value8, 0));
    store<U64>(arg1, 664, load<U64>(value9, 0));
    store<U8>(arg1, 672, U32(load<U8>(frame, 1672)));
    store<U8>(arg1, 692, U32(load<U8>(value11, 0)));
    store<U64>(arg1, 684, load<U64>(value10, 0));
    store<U64>(arg1, 676, load<U64>(frame, 1676));
    store<U32>(arg1, 704, load<U32>(value6, 0));
    store<U64>(arg1, 696, load<U64>(frame, 1696));
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 1696, 0ull);
    store<U64>(arg1, 716, load<U64>(value12, 0));
    store<U64>(arg1, 708, load<U64>(frame, 1708));
    store<U32>(arg1, 732, load<U32>(frame, 1732));
    word0 = copymemory((arg1 + 736u), copydest3, 148u);
    store<U8>(arg1, 888, U32(load<U8>(frame, 1888)));
    store<U32>(arg1, 900, load<U32>(frame, 1900));
    word0 = copymemory((arg1 + 904u), copydest4, 108u);
    word0 = owners370(arg2);
    textview{frame, 688}.release();
    word0 = owners370(value5);
    clientmem::popframe(frame, 2016);
}

// 原函式 2194
U32 owners2194(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    store<U32>(input, 656, 4428312u);
    store<U32>(input, 0, 443532u);
    word0 = owners370((input + 2096u));
    word0 = owners370((input + 1440u));
    word0 = owners370((input + 656u));
    value1 = load<U32>(input, 652);
    value2 = load<U32>(input, 644);
    if (value2) {
        value2 = value1 + (value2 * 52u);
        do {
            textview{value1, 20}.release();
            value1 = value1 + 52u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 652);
    }
    store<U32>(input, 644, 0u);
    freeblock(value1);
    return owners370(input);
}

// 原函式 2204
void owners2204(U32 input) {
    U32 value1 = 0, value2 = 0;
    if (input == 5440120u) goto done2;
    value1 = load<U32>(5440120u, 0);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) + 1u));
    }
    value2 = load<U32>(input, 0);
    store<U32>(input, 0, value1);
    if (!value2) goto done2;
    value1 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value1 - 1u));
    if (value1 != 1u) goto done2;
    indirect371((value2 + 4u));
    freeblock(value2);
done2:;
    store<U16>(input, 4, U32(load<U16>(5440124u, 0)));
}

// 原函式 2220
void owners2220() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1, word2;
    frame = clientmem::pushframe(12464);
    if (load<U8>(5736296u, 0)) {
        store<U8>(5736296u, 0, 0u);
    }
    if (load<U8>(5733972u, 0)) {
        store<U8>(5733972u, 0, 0u);
    }
    if (load<U8>(5734044u, 0)) {
        store<U8>(5734044u, 0, 0u);
    }
    value6 = load<U32>(5733992u, 0);
    word0 = value6;
    if (load<U8>(word0, 52)) {
        store<U32>(value6, 40, 0u);
        freeblock(load<U32>(value6, 48));
        store<U8>(value6, 52, 0u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done8;
    store<U32>(frame, 4, 0u);
    store<U32>(frame, 0, 5650728u);
    word0 = recordwriters1196(frame);
    value0 = load<U32>(word0, 0);
    word0 = load<U32>(value6, 0);
    value2 = load<U32>(word0, 0);
    value3 = load<U32>(frame, 4);
    store<U32>(frame, 12460, value3);
    store<U32>(frame, 12456, value0);
    if (value3 == 85u) goto done8;
    value12 = frame + 32u;
    value13 = frame + 6152u;
    value3 = 0u;
repeat9:;
    value0 = load<U32>(value6, 4);
    word0 = value0;
    if (word0 == value2) {
        if (value3 == U32(load<U8>(value0, 6))) goto done15;
    }
    value0 = recordwriters953((frame + 12456u));
    if (!load<U8>(5709360u, 0)) {
        buffers952();
        store<U8>(5709360u, 0, 1u);
    }
    value1 = value0 & 255u;
    value0 = (value2 + (value3 * 12456u)) + 8u;
    value4 = load<U8>(value0, 0);
    word0 = value1 < value4;
    value1 = load<U32>(((value1 << 2) + 5709020u), 0u);
    value4 = load<U32>(((value4 << 2) + 5709020u), 0u);
    word1 = value1 < value4;
    if (U32(U32(value1 == value4) ? word0 : word1) == 1u) {
        value0 = recordwriters953((frame + 12456u));
        owners2080(frame, ((recordwriters953((frame + 12456u))) & 255u));
        owners2079((frame + 12448u), value6, value2, value3, value0, frame);
        value2 = load<U32>(frame, 12448);
        value0 = load<U32>(frame, 12452);
        word0 = owners515(value13);
        word0 = owners514(value12);
        value3 = value0 + 1u;
        if (load<U8>(value2, 7)) {
            value0 = value2;
            word1 = value0;
            if (value3 != U32(load<U8>(word1, 6))) goto done19;
            do {
                value1 = load<U32>(value0, 0);
                word0 = value1;
                if (load<U8>(word0, 7)) goto done19;
                value4 = load<U8>(value0, 4);
                word0 = value4;
                value0 = value1;
                word1 = value0;
            } while (word0 == U32(load<U8>(word1, 6)));
            value2 = value0;
            value3 = value4;
            goto done19;
        }
        value3 = (value2 + (value3 << 2)) + 37376u;
        do {
            value2 = load<U32>(value3, 0);
            value3 = value2 + 37376u;
        } while (!load<U8>(value2, 7));
        value3 = 0u;
    done19:;
        word0 = recordwriters1196((frame + 12456u));
        goto done10;
    }
    value1 = recordwriters953((frame + 12456u));
    if (!load<U8>(5709360u, 0)) {
        buffers952();
        store<U8>(5709360u, 0, 1u);
    }
    value10 = U32(load<U8>(value2, 7));
    value4 = load<U8>(value0, 0);
    value1 = value1 & 255u;
    word0 = value4 < value1;
    value4 = load<U32>(((value4 << 2) + 5709020u), 0u);
    value1 = load<U32>(((value1 << 2) + 5709020u), 0u);
    word1 = value4 < value1;
    if (!(U32(U32(value1 == value4) ? word0 : word1) != 1u)) {
        if (!value10) {
            value2 = load<U32>(((value2 + (value3 << 2)) + 37376u), 0u);
            word0 = value2;
            if (!load<U8>(word0, 7)) {
                do {
                    word0 = (value2 + (U32(load<U8>(value2, 6)) << 2)) + 37376u;
                    value2 = load<U32>(word0, 0);
                    word0 = value2;
                } while (!load<U8>(word0, 7));
            }
            value3 = U32(load<U8>(value2, 6));
            value4 = owners515((value0 + 6160u));
            value8 = owners514((value0 + 40u));
            --value3;
            value1 = value2 + (value3 * 12456u);
            store<U8>(value0, 0, U32(load<U8>(value1, 8)));
            store<U8>(value0, 8, U32(load<U8>(value1, 16)));
            store<U8>(value0, 24, U32(load<U8>(value1, 32)));
            word0 = buffers524(value8, (value1 + 48u));
            word0 = buffers523(value4, (value1 + 6168u));
        }
        recordwriters2078(value2, value3);
        store<U32>(value6, 8, (load<U32>(value6, 8) - 1u));
        value8 = 1u;
        value4 = value3;
        value0 = value2;
        word0 = value0;
        if (word0 == load<U32>(value6, 0)) goto done13;
        do {
            if (load<U8>(value0, 6)) goto done12;
            value7 = load<U32>(value0, 0);
            value9 = load<U8>(value0, 4);
            if (value9) {
                value1 = load<U32>((((value9 << 2) + value7) + 37372u), 0u);
                value11 = load<U8>(value1, 6);
                word0 = value11;
                if (word0 > 2u) goto done32;
                owners2077(value6, value1, value0);
                value4 = (value4 + value11) + 1u;
                goto done28;
            }
            value9 = 0u;
            if (!(load<U8>(value7, 6))) {
                goto done29;
            done32:;
                if (value9 >= U32(load<U8>(value7, 6))) goto done30;
            }
            value1 = load<U32>((((value9 << 2) + value7) + 37380u), 0u);
            value7 = load<U8>(value1, 6);
            word0 = value7;
            if (word0 <= 2u) {
                owners2077(value6, value0, value1);
                value1 = value0;
                goto done28;
            }
            value9 = value7 - 1u;
            value7 = value7 >> 1;
            recordwriters2076(value0, U32(U32(S32(value7) > S32(value9)) ? value9 : value7), value1);
            goto done29;
        done30:;
            word0 = value1;
            value1 = value11 - 1u;
            value7 = value11 >> 1;
            value1 = U32(S32(value1) < S32(value7)) ? value1 : value7;
            recordwriters2075(word0, value1, value0);
            value4 = value1 + value4;
        done29:;
            value2 = value8 ? value0 : value2;
            value3 = value8 ? value4 : value3;
            goto done12;
        done28:;
            value2 = value8 ? value1 : value2;
            value3 = value8 ? value4 : value3;
            value4 = U32(load<U8>(value1, 4));
            value8 = 0u;
            value0 = load<U32>(value1, 0);
            word0 = value0;
        } while (word0 != load<U32>(value6, 0));
        goto done13;
    done15:;
        value0 = frame + 32u;
        value2 = frame + 6152u;
        do {
            value3 = load<U32>(value6, 4);
            value1 = U32(load<U8>(value3, 6));
            value4 = frame + 12456u;
            value8 = recordwriters953(value4);
            owners2080(frame, (recordwriters953(value4) & 255u));
            owners2079((frame + 12448u), value6, value3, value1, value8, frame);
            word0 = owners515(value2);
            word0 = owners514(value0);
            word0 = recordwriters1196(value4);
        } while (load<U32>(frame, 12460) != 85u);
        goto done8;
    }
    value1 = value3 + 1u;
    if (value10) {
        value0 = value2;
        word0 = value0;
        if (U32(load<U8>(word0, 6)) != value1) {
            value3 = value1;
            goto done36;
        }
        do {
            value4 = load<U32>(value0, 0);
            word0 = value4;
            if (!(!load<U8>(word0, 7))) goto branch41;
            value3 = load<U8>(value0, 4);
            word0 = value3;
            value0 = value4;
            word1 = value0;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done37;
    branch41:;
        value3 = value1;
        goto done36;
    }
    value3 = (value2 + (value1 << 2)) + 37376u;
    do {
        value2 = load<U32>(value3, 0);
        value3 = value2 + 37376u;
    } while (!load<U8>(value2, 7));
    value3 = 0u;
    goto done36;
done37:;
    value2 = value0;
done36:;
    word0 = recordwriters1196((frame + 12456u));
    goto done10;
done13:;
    if (load<U8>(value0, 6)) goto done43;
    if (load<U8>(value0, 7)) {
        freeblock(value0);
        store<U32>(value6, 4, 4552608u);
        store<U32>(value6, 0, 4552608u);
        goto done43;
    }
    value4 = load<U32>(value0, 37376);
    word1 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(word1, 0));
    value1 = load<U32>(value6, 0);
    word0 = value1;
    if (load<U8>(word0, 6)) {
        value8 = value1 + 8u;
        value0 = 0u;
        do {
            value7 = value8 + (value0 * 12456u);
            word0 = owners515((value7 + 6160u));
            word0 = owners514((value7 + 40u));
            ++value0;
            word0 = value0;
        } while (word0 < U32(load<U8>(value1, 6)));
    }
    freeblock(value1);
    store<U32>(value6, 0, value4);
done43:;
    if (load<U32>(value6, 8)) goto done12;
    value0 = load<U32>(value6, 4);
    value4 = U32(load<U8>(value0, 6));
    goto done11;
done12:;
    if (value3 != U32(load<U8>(value2, 6))) goto done47;
    value1 = value2;
    if (load<U8>(value2, 7)) {
        do {
            value0 = load<U32>(value1, 0);
            word0 = value0;
            if (load<U8>(word0, 7)) goto done47;
            value4 = value1;
            value1 = value0;
            value4 = load<U8>(value4, 4);
            word0 = value4;
        } while (word0 == U32(load<U8>(value0, 6)));
        goto done11;
    }
    value2 = (value2 + (value3 << 2)) + 37376u;
    do {
        value0 = load<U32>(value2, 0);
        value2 = value0 + 37376u;
    } while (!load<U8>(value0, 7));
    value4 = 0u;
    goto done11;
done47:;
    value0 = value2;
    value4 = value3;
done11:;
    if (value10) {
        value2 = value0;
        value3 = value4;
        goto done10;
    }
    ++value4;
    if (load<U8>(value0, 7)) {
        value1 = value0;
        if (value4 != U32(load<U8>(value0, 6))) goto done52;
        do {
            value2 = load<U32>(value1, 0);
            word0 = value2;
            if (load<U8>(word0, 7)) goto done52;
            value3 = value1;
            value1 = value2;
            value3 = load<U8>(value3, 4);
            word0 = value3;
        } while (word0 == U32(load<U8>(value2, 6)));
        goto done10;
    }
    value3 = (value0 + (value4 << 2)) + 37376u;
    do {
        value2 = load<U32>(value3, 0);
        value3 = value2 + 37376u;
    } while (!load<U8>(value2, 7));
    value3 = 0u;
    goto done10;
done52:;
    value2 = value0;
    value3 = value4;
done10:;
    if (load<U32>(frame, 12460) != 85u) goto repeat9;
done8:;
    value8 = load<U32>(value6, 4);
    value7 = U32(load<U8>(value8, 6));
    value1 = 0u;
    word2 = load<U32>(value6, 0);
    value2 = load<U32>(word2, 0);
    word1 = value8 == value2;
    if (!(value7 ? 0u : word1)) {
    repeat57:;
        value3 = value2 + (value1 * 12456u);
        value0 = value3 + 8u;
        if (load<U8>((value3 + 6160u), 0u)) {
            store<U8>(value0, 6152, 0u);
        }
        if (load<U8>(value0, 12448)) {
            store<U8>(value0, 12448, 0u);
        }
        value0 = value1 + 1u;
        if (load<U8>(value2, 7)) {
            if (U32(load<U8>(value2, 6)) != value0) {
                value1 = value0;
                goto done60;
            }
            value3 = value2;
            do {
                value4 = load<U32>(value3, 0);
                word0 = value4;
                if (load<U8>(word0, 7)) {
                    value1 = value0;
                    goto done60;
                }
                value1 = load<U8>(value3, 4);
                word0 = value1;
                value3 = value4;
                word1 = value3;
            } while (word0 == U32(load<U8>(word1, 6)));
            value2 = value3;
            goto done60;
        }
        value3 = (value2 + (value0 << 2)) + 37376u;
        do {
            value2 = load<U32>(value3, 0);
            value3 = value2 + 37376u;
        } while (!load<U8>(value2, 7));
        value1 = 0u;
    done60:;
        if (value2 != value8) goto repeat57;
        if (value1 != value7) goto repeat57;
    }
    clientmem::popframe(frame, 12464);
}

// 原函式 2221
void owners2221(U32 input) {
    U32 word0;
    word0 = owners370((input + 80u));
    textview{input, 32}.release();
}

// 原函式 2222
void owners2222(U32 arg1, U32 arg2) {
    U32 frame = 0, value4 = 0, word0;
    U64 value5 = 0;
    frame = clientmem::pushframe(1600);
    store<U8>(frame, 20, U32(load<U8>(arg2, 20)));
    store<U64>(frame, 12, load<U64>(arg2, 12));
    store<U64>(frame, 4, load<U64>(arg2, 4));
    store<U32>(frame, 32, load<U32>(arg2, 32));
    store<U64>(frame, 24, load<U64>(arg2, 24));
    store<U64>(arg2, 24, 0ull);
    store<U32>(arg2, 32, 0u);
    store<U64>(frame, 44, load<U64>(arg2, 44));
    store<U64>(frame, 36, load<U64>(arg2, 36));
    value4 = recordwriters367((frame + 72u), (arg2 + 72u));
    store<U32>(value4, 0, 4428252u);
    store<U16>(frame, 700, U32(load<U16>(arg2, 700)));
    store<U32>(frame, 716, load<U32>(arg2, 716));
    store<U32>(frame, 720, load<U32>(arg2, 720));
    const U32 copydest = copymemory((frame + 724u), (arg2 + 724u), 76u);
    store<U8>(frame, 820, U32(load<U8>(frame, 20)));
    store<U64>(frame, 812, load<U64>(frame, 12));
    value5 = load<U64>(frame, 24);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 824, value5);
    arg2 = load<U32>(frame, 32);
    store<U32>(frame, 32, 0u);
    store<U32>(frame, 832, arg2);
    store<U64>(frame, 836, load<U64>(frame, 36));
    store<U64>(frame, 844, load<U64>(frame, 44));
    store<U64>(frame, 804, load<U64>(frame, 4));
    arg2 = recordwriters367((frame + 872u), value4);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(frame, 1500, U32(load<U16>(frame, 700)));
    store<U64>(frame, 1516, load<U64>(frame, 716));
    const U32 copydest2 = copymemory((frame + 1524u), copydest, 76u);
    store<U8>(arg1, 28, U32(load<U8>(frame, 820)));
    store<U64>(arg1, 20, load<U64>(frame, 812));
    store<U64>(arg1, 12, load<U64>(frame, 804));
    store<U32>(arg1, 40, load<U32>(frame, 832));
    store<U64>(arg1, 32, load<U64>(frame, 824));
    store<U64>(frame, 824, 0ull);
    store<U32>(frame, 832, 0u);
    store<U64>(arg1, 52, load<U64>(frame, 844));
    store<U64>(arg1, 44, load<U64>(frame, 836));
    store<U32>((recordwriters367((arg1 + 80u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 708, U32(load<U16>(frame, 1500)));
    store<U32>(arg1, 724, load<U32>(frame, 1516));
    store<U32>(arg1, 728, load<U32>(frame, 1520));
    word0 = copymemory((arg1 + 732u), copydest2, 76u);
    word0 = owners370(arg2);
    textview{frame, 824}.release();
    word0 = owners370(value4);
    textview{frame, 24}.release();
    clientmem::popframe(frame, 1600);
}

// 原函式 2228
void owners2228(U32 input) {
    U32 word0;
    textview{input, 704}.release();
    word0 = owners370((input + 24u));
}

// 原函式 2249
void owners2249(U64 arg1, U64 arg2, U64 arg3) {
    if (!load<U8>(4655652u, 0)) goto done2;
    textview{4655640u}.release();
    textview{4655628u}.release();
    textview{4655616u}.release();
    textview{4655604u}.release();
done2:;
    store<U64>(4655644u, 0, 0ull);
    store<U64>(4655636u, 0, 0ull);
    store<U64>(4655628u, 0, 0ull);
    store<U64>(4655620u, 0, 0ull);
    store<U64>(4655612u, 0, 0ull);
    store<U64>(4655604u, 0, 0ull);
    store<U8>(4655652u, 0, 1u);
    assigntextbytes(4655604u, U32(arg1), (U32((arg1 >> (32ull & 63)))));
    assigntextbytes(4655616u, U32(arg2), (U32((arg2 >> (32ull & 63)))));
    assigntextbytes(4655628u, U32(arg3), (U32((arg3 >> (32ull & 63)))));
    assigntextbytes(4655640u, 4601969u, 0u);
}

// 原函式 2253
void owners2253(U32 input) {
    U64 value1 = 0, wide0;
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    value6 = load<U32>(5401444u, 0);
    value8 = load<U32>(5401436u, 0);
    value7 = load<U32>(5401432u, 0);
    value3 = (input + 12u) & 4294967292u;
    const U32 allocatedblock = newblock((value3 + (input * 88u)));
    store<U32>(5401432u, 0, allocatedblock);
    value9 = allocatedblock + value3;
    store<U32>(5401436u, 0, value9);
    value2 = fillmemory(allocatedblock, 128u, (input + 8u));
    store<U8>((value2 + input), 0u, 255u);
    store<U32>(5401444u, 0, input);
    store<U32>(5401448u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(5401440u, 0)));
    if (value6) {
        value10 = (input & 7u) + 1u;
        value3 = 0u;
        do {
            if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
                value11 = value8 + (value3 * 88u);
                value1 = U64(load<U32>(value11, 0)) * 3432918353ull;
                value12 = U32(((value1 >> (32ull & 63)) ^ value1));
                value4 = (value12 >> 7) & input;
                value1 = load<U64>((value2 + value4), 0u);
                value1 = (value1 & ((value1 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value1) {
                    value5 = 0u;
                    do {
                        value5 = value5 + 8u;
                        value4 = (value5 + value4) & input;
                        value1 = load<U64>((value2 + value4), 0u);
                        value1 = (value1 & ((value1 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value1;
                    } while (!wide0);
                }
                value4 = ((U32(U64(__builtin_ctzg(value1, 64))) >> 3) + value4) & input;
                value5 = value12 & 127u;
                store<U8>((value2 + value4), 0u, value5);
                store<U8>((value2 + (value10 + ((value4 - 8u) & input))), 0u, value5);
                word0 = copymemory((value9 + (value4 * 88u)), value11, 88u);
            }
            ++value3;
            word0 = value3;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2258
void owners2258(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, word0, word1;
    U32 allocatedblock;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 real0, real1;
    frame = clientmem::pushframe(48);
    if (!load<U8>(arg2, 52)) {
        store<U64>(frame, 16, load<U64>(arg3, 8));
        store<U64>(frame, 8, load<U64>(arg3, 0));
        arg3 = 0u;
        value9 = load<U32>(arg2, 8);
        if (!value9) {
            goto done3;
        }
        do {
            if (arg3 <= value4) {
                value5 = arg3 ? (arg3 << 1) : 1u;
                do {
                    arg3 = value5;
                    value5 = arg3 << 1;
                } while (arg3 <= value4);
                allocatedblock = allocblock((arg3 * 40u));
                copydest = copymemory(allocatedblock, value6, (value4 * 40u));
                freeblock(value6);
                value6 = copydest;
            }
            value5 = value6 + (value4 * 40u);
            store<U64>(value5, 0, 0ull);
            store<U64>(value5, 32, 0ull);
            store<U64>(value5, 24, 0ull);
            store<U64>(value5, 16, 0ull);
            store<U64>(value5, 8, 0ull);
            ++value4;
            word0 = value4;
        } while (word0 != value9);
    done3:;
        value10 = load<U32>(arg2, 4);
        value11 = U32(load<U8>(value10, 6));
        word1 = load<U32>(arg2, 0);
        value5 = load<U32>(word1, 0);
        if (value10 == value5) {
            if (!value11) goto done8;
        }
        value12 = 4294967295u;
    repeat10:;
        ++value12;
        value4 = value6 + (value12 * 40u);
        store<U64>(value4, 0, load<U64>(frame, 8));
        store<U64>(value4, 8, load<U64>(frame, 16));
        value8 = (value5 + (value7 * 8384u)) + 16u;
        if (!(!recordwriters2257(value8))) {
            indirect2256((frame + 24u), (value8 + 16u), (frame + 8u));
            value27 = load<F32>(frame, 36);
            value23 = load<F32>(frame, 28);
            value24 = load<F32>(frame, 32);
            value25 = load<F32>(frame, 40);
            value26 = load<F32>(frame, 24);
            real0 = load<F32>(frame, 44);
            goto done11;
        }
        store<U64>(frame, 40, 0ull);
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 0ull);
        value27 = 0.0f;
        value23 = 0.0f;
        value24 = 0.0f;
        value25 = 0.0f;
        value26 = 0.0f;
        real0 = 0.0f;
    done11:;
        value28 = real0;
        store<U64>(value4, 16, load<U64>(frame, 24));
        store<U64>(value4, 32, load<U64>(frame, 40));
        store<U64>(value4, 24, load<U64>(frame, 32));
        real1 = load<F32>(frame, 12) - value23;
        store<F32>(frame, 12, __builtin_wasm_max_f32(real1, 0.0f));
        real1 = load<F32>(frame, 20) - value28;
        store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
        value13 = U32(value18 < value24);
        value14 = U32(value19 < value25);
        value15 = U32(value17 < value26);
        value8 = value7 + 1u;
        if (load<U8>(value5, 7)) {
            value4 = value5;
            word0 = value4;
            if (U32(load<U8>(word0, 6)) != value8) {
                value7 = value8;
                goto done13;
            }
            do {
                value16 = load<U32>(value4, 0);
                if (!(!load<U8>(value16, 7))) goto branch18;
                value7 = load<U8>(value4, 4);
                word0 = value7;
                value4 = value16;
                word1 = value4;
            } while (word0 == U32(load<U8>(word1, 6)));
            goto done14;
        branch18:;
            value7 = value8;
            goto done13;
        }
        value4 = (value5 + (value8 << 2)) + 25160u;
        do {
            value5 = load<U32>(value4, 0);
            value4 = value5 + 25160u;
        } while (!load<U8>(value5, 7));
        value7 = 0u;
        goto done13;
    done14:;
        value5 = value4;
    done13:;
        value18 = value13 ? value24 : value18;
        value19 = value14 ? value25 : value19;
        value17 = value15 ? value26 : value17;
        value21 = value21 + value27;
        value22 = value22 + value28;
        value20 = value20 + value23;
        if (value5 != value10) goto repeat10;
        if (value7 != value11) goto repeat10;
    done8:;
        store<F32>(arg2, 36, value22);
        store<F32>(arg2, 32, value19);
        store<F32>(arg2, 28, value21);
        store<F32>(arg2, 24, value18);
        store<F32>(arg2, 20, value20);
        store<F32>(arg2, 16, value17);
        if (load<U8>(arg2, 52)) {
            store<U32>(arg2, 40, 0u);
            freeblock(load<U32>(arg2, 48));
            goto done20;
        }
        store<U8>(arg2, 52, 1u);
    done20:;
        store<U32>(arg2, 48, value6);
        store<U32>(arg2, 44, arg3);
        store<U32>(arg2, 40, value9);
    }
    store<U64>(arg1, 0, load<U64>(arg2, 16));
    store<U64>(arg1, 16, load<U64>(arg2, 32));
    store<U64>(arg1, 8, load<U64>(arg2, 24));
    clientmem::popframe(frame, 48);
}

// 原函式 2260
void owners2260(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (load<U32>(arg1, 0) != value4) {
        value8 = load<U8>(value4, 4);
        if (!value8) goto done6;
        value2 = load<U32>((((value8 << 2) + value3) + 25156u), 0u);
        value6 = load<U8>(value2, 6);
        if (value6 > 2u) goto done6;
        value5 = load<U32>(arg2, 4);
        word0 = value5;
        value5 = ((3u - value6) & 255u) >> (U32(S32(value5) < 3) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) < S32(value5)) & U32((value5 + value6) > 2u)) goto done6;
        recordwriters2262(value2, value5, value4);
        arg1 = load<U32>(arg2, 4) - value5;
        store<U32>(arg2, 4, arg1);
        if (S32(arg1) >= 0) goto done2;
        word0 = (arg1 + U32(load<U8>(value2, 6))) + 1u;
        goto done3;
    done6:;
        value9 = load<U8>(value3, 6);
        if (value8 >= value9) goto done7;
        value2 = load<U32>((((value8 << 2) + value3) + 25164u), 0u);
        value5 = load<U8>(value2, 6);
        if (value5 > 2u) goto done7;
        value6 = load<U32>(arg2, 4);
        word0 = value6;
        value6 = ((3u - value5) & 255u) >> (U32(S32(value6) > 0) & 31);
        value6 = U32(value6 > 1u) ? value6 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value4, 6)) - value6))) & U32((value5 + value6) > 2u)) goto done7;
        recordwriters2261(value4, value6, value2);
        arg1 = load<U32>(arg2, 4);
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = arg1 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value9 != 3u) goto done4;
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, value3);
        owners2260(arg1, (frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(25176u);
    store<U32>(allocatedblock, 25160, value4);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value3);
    store<U32>(value4, 0, allocatedblock);
    store<U8>(value4, 4, 0u);
    store<U32>(arg1, 0, allocatedblock);
    value3 = allocatedblock;
done4:;
    value4 = load<U32>(arg2, 0);
    if (load<U8>(value4, 7)) {
        value2 = newblock(25160u);
        store<U32>(value2, 4, 50331648u);
        store<U32>(value2, 0, value3);
        recordwriters2259(value4, load<U32>(arg2, 4), value2);
        word0 = load<U32>(arg1, 4);
        if (word0 != load<U32>(arg2, 0)) goto done8;
        store<U32>(arg1, 4, value2);
        goto done8;
    }
    value2 = newblock(25176u);
    store<U32>(value2, 4, 0u);
    store<U32>(value2, 0, value3);
    recordwriters2259(value4, load<U32>(arg2, 4), value2);
done8:;
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = arg1 + (value3 ^ 4294967295u);
done3:;
    arg1 = word0;
    store<U32>(arg2, 0, value2);
    store<U32>(arg2, 4, arg1);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2263
void owners2263(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1, word2;
    value7 = arg2 + 8u;
    value3 = value7 + (U32(load<U8>(arg2, 6)) * 8384u);
    word1 = load<U32>(arg2, 0);
    value4 = word1 + (U32(load<U8>(arg2, 4)) * 8384u);
    store<U8>(value3, 0, U32(load<U8>(value4, 8)));
    store<U8>(value3, 8, U32(load<U8>(value4, 16)));
    word0 = buffers550((value3 + 24u), (value4 + 32u));
    word0 = arg3;
    word1 = 0u;
    value4 = load<U8>(arg3, 6);
    if (value4) {
        value3 = arg3 + 8u;
        value5 = value3 + (value4 * 8384u);
        value4 = ((U32(load<U8>(arg2, 6)) * 8384u) + value7) + 8384u;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word2 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 + 8384u;
            value3 = value3 + 8384u;
            word2 = value3;
        } while (word2 != value5);
        word2 = load<U8>(arg3, 6);
        goto done2;
    }
    word2 = 0u;
done2:;
    actions893(word0, word1, word2);
    if (load<U8>(arg2, 7)) {
        value6 = U32(load<U8>(arg3, 6));
        goto done4;
    }
    value5 = arg2 + 25160u;
    value8 = arg3 + 25160u;
    value3 = 0u;
    do {
        value4 = value3 + 1u;
        value6 = value4 + U32(load<U8>(arg2, 6));
        value7 = load<U32>((value8 + (value3 << 2)), 0u);
        store<U32>((value5 + (value6 << 2)), 0u, value7);
        store<U32>(value7, 0, arg2);
        store<U8>(value7, 4, value6);
        value6 = load<U8>(arg3, 6);
        value7 = U32(value3 < value6);
        value3 = value4;
    } while (value7);
done4:;
    store<U8>(arg2, 6, ((value6 + U32(load<U8>(arg2, 6))) + 1u));
    store<U8>(arg3, 6, 0u);
    value8 = U32(load<U8>(arg2, 4));
    value5 = load<U32>(arg2, 0);
    value6 = U32(load<U8>(value5, 6));
    if (load<U8>(value5, 7)) {
        value4 = value8 + 1u;
        goto done7;
    }
    value4 = value8 + 1u;
    if (value4 >= value6) goto done7;
    value9 = value5 + 25160u;
    value3 = value4;
    do {
        value7 = value3 + 1u;
        value6 = load<U32>((value9 + (value7 << 2)), 0u);
        store<U32>((value9 + (value3 << 2)), 0u, value6);
        store<U8>(value6, 4, value3);
        value6 = load<U8>(value5, 6);
        word0 = value6;
        value3 = value7;
        word1 = value3;
    } while (word0 > word1);
done7:;
    value3 = value5 + 8u;
    recordwriters1056((value3 + (value4 * 8384u)), (value3 + (value6 * 8384u)), (value3 + (value8 * 8384u)));
    actions893(value5, (U32(load<U8>(value5, 6)) - 1u), 1u);
    store<U8>(value5, 6, (U32(load<U8>(value5, 6)) - 1u));
    if (!load<U8>(arg3, 7)) goto done10;
    if (load<U32>(arg1, 4) != arg3) goto done10;
    store<U32>(arg1, 4, arg2);
done10:;
    recordreaders1055(arg3);
    freeblock(arg3);
}

// 原函式 2264
void owners2264(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, word0, word1, word2;
    U64 value15 = 0;
    frame = clientmem::pushframe(8432);
    store<U8>(frame, 32, arg5);
    store<U8>(frame, 40, U32(load<U8>(arg6, 0)));
    word0 = buffers550((frame + 56u), (arg6 + 16u));
    if (!load<U32>(arg2, 8)) goto branch4;
    arg5 = load<U32>(arg2, 4);
    word1 = arg5;
    if (arg3 == word1) {
        if (U32(load<U8>(arg5, 6)) == arg4) goto done10;
    }
    value9 = arg3 + (arg4 * 8384u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done13;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value8 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done13;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done13:;
        store<U8>(5708536u, 0, 1u);
    }
    value10 = load<U8>(frame, 32);
    arg5 = load<U8>(value9, 8);
    word0 = value10 < arg5;
    value9 = load<U32>(((value10 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    word1 = value9 < arg6;
    value7 = arg6 == value9;
    word2 = value7;
    if (!((word2 ? word0 : word1) != 1u)) {
    done10:;
        word2 = load<U32>(arg2, 0);
        word1 = arg3 == load<U32>(word2, 0);
        if ((arg4 ? 0u : word1)) goto done6;
        if (!load<U8>(arg3, 7)) goto done8;
        arg6 = arg3;
        value7 = arg4;
        if (S32(arg4) > 0) goto done7;
        arg5 = arg3;
        do {
            arg6 = load<U32>(arg5, 0);
            word0 = arg6;
            if (load<U8>(word0, 7)) {
                arg6 = arg3;
                value7 = arg4;
                goto done7;
            }
            value7 = arg5;
            arg5 = arg6;
            value7 = load<U8>(value7, 4);
            word0 = value7;
        } while (!word0);
        goto done7;
    }
    if (U32(value7 ? U32(arg5 < value10) : U32(arg6 < value9)) != 1u) goto done2;
    value7 = arg4 + 1u;
    if (load<U8>(arg3, 7)) {
        if (value7 != U32(load<U8>(arg3, 6))) goto done20;
        arg6 = arg3;
        do {
            arg4 = load<U32>(arg6, 0);
            word0 = arg4;
            if (load<U8>(word0, 7)) goto done20;
            arg5 = load<U8>(arg6, 4);
            word0 = arg5;
            arg6 = arg4;
            word1 = arg6;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done19;
    }
    arg6 = (arg3 + (value7 << 2)) + 25160u;
    do {
        arg4 = load<U32>(arg6, 0);
        arg6 = arg4 + 25160u;
    } while (!load<U8>(arg4, 7));
    arg5 = 0u;
    goto done19;
done20:;
    arg4 = arg3;
    arg5 = value7;
done19:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 == arg4) {
        if (arg5 == U32(load<U8>(arg3, 6))) goto done24;
    }
    arg3 = load<U8>((arg4 + (arg5 * 8384u)), 8u);
    word0 = value10 < arg3;
    arg3 = load<U32>(((arg3 << 2) + 5708060u), 0u);
    word1 = value9 < arg3;
    if (U32(U32(arg3 == value9) ? word0 : word1) != 1u) goto done5;
done24:;
    store<U32>(frame, 8420, arg5);
    store<U32>(frame, 8416, arg4);
    store<U64>(frame, 24, load<U64>(frame, 8416));
    owners1507((frame + 8424u), arg2, (frame + 24u), (frame + 32u));
    value15 = load<U64>(frame, 8424);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
    goto done2;
done8:;
    arg6 = load<U32>(((arg3 + (arg4 << 2)) + 25160u), 0u);
    word0 = arg6;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = (arg6 + (U32(load<U8>(arg6, 6)) << 2)) + 25160u;
            arg6 = load<U32>(word0, 0);
            word0 = arg6;
        } while (!load<U8>(word0, 7));
    }
    value7 = U32(load<U8>(arg6, 6));
done7:;
    value9 = ((value7 * 8384u) + arg6) - 8376u;
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done29;
        value7 = 0u;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value8 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done29;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done29:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(value9, 0);
    arg6 = load<U8>(frame, 32);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done5;
done6:;
    store<U32>(frame, 8420, arg4);
    store<U32>(frame, 8416, arg3);
    store<U64>(frame, 16, load<U64>(frame, 8416));
    owners1507((frame + 8424u), arg2, (frame + 16u), (frame + 32u));
    value15 = load<U64>(frame, 8424);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
    goto done2;
done5:;
    arg4 = arg2;
    word0 = arg4;
    if (!(load<U32>(word0, 8))) {
    branch4:;
        arg3 = newblock(8392u);
        store<U32>(arg3, 4, 16777216u);
        store<U32>(arg3, 0, arg3);
        store<U32>(arg2, 0, arg3);
        store<U32>(arg2, 4, arg3);
        arg4 = arg2;
    }
repeat33:;
    arg3 = load<U32>(arg4, 0);
    arg4 = load<U8>(arg3, 6);
    word0 = arg4;
    if (!word0) {
        arg4 = 0u;
        goto done34;
    }
    value12 = arg3 + 8u;
    value7 = U32(load<U8>(5708536u, 0));
    arg6 = 0u;
    do {
        value10 = S32((arg4 + arg6)) >> (1 & 31);
        value13 = value12 + (value10 * 8384u);
        if (!(value7 & 1u)) {
            arg5 = fillmemory(5708060u, 0u, 476u);
            sortpetals();
            value9 = load<U8>(5721065u, 0);
            word0 = value9;
            if (!word0) goto done38;
            value8 = 0u;
            value7 = 0u;
            if ((value9 - 1u) >= 3u) {
                value14 = value9 & 252u;
                do {
                    store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg5), 0u, value7);
                    value11 = value7 | 1u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value11 = value7 | 2u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value11 = value7 | 3u;
                    store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + arg5), 0u, value11);
                    value7 = value7 + 4u;
                    word0 = value7;
                } while (word0 != value14);
            }
            value9 = value9 & 3u;
            word0 = value9;
            if (!word0) goto done38;
            do {
                store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + arg5), 0u, value7);
                ++value7;
                ++value8;
                word0 = value8;
            } while (word0 != value9);
        done38:;
            store<U8>(5708536u, 0, 1u);
        }
        value7 = 1u;
        word1 = arg6;
        arg5 = load<U8>(value13, 0);
        arg6 = load<U8>(frame, 32);
        word2 = arg5 < arg6;
        arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
        arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
        arg5 = U32(arg5 == arg6) ? word2 : U32(arg5 < arg6);
        arg6 = arg5 ? (value10 + 1u) : word1;
        word0 = arg6;
        arg4 = arg5 ? arg4 : value10;
        word1 = arg4;
    } while (word0 != word1);
done34:;
    if (!load<U8>(arg3, 7)) {
        arg4 = (arg3 + (arg4 << 2)) + 25160u;
        goto repeat33;
    }
    value15 = U64(arg3) | (U64(arg4) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg3, 6)) == arg4)) goto branch45;
        arg4 = U32(load<U8>(arg3, 4));
        arg3 = load<U32>(arg3, 0);
        word0 = arg3;
    } while (!load<U8>(word0, 7));
    goto done43;
branch45:;
    value9 = arg3 + (arg4 * 8384u);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done47;
        value7 = 0u;
        arg5 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
                value8 = arg5 | 1u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 2u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                value8 = arg5 | 3u;
                store<U32>(((U32(load<U8>((value8 + 5721066u), 0u)) << 2) + 5708060u), 0u, value8);
                arg5 = arg5 + 4u;
                word0 = arg5;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done47;
        do {
            store<U32>(((U32(load<U8>((arg5 + 5721066u), 0u)) << 2) + 5708060u), 0u, arg5);
            ++arg5;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done47:;
        store<U8>(5708536u, 0, 1u);
    }
    arg5 = load<U8>(frame, 32);
    arg6 = load<U8>(value9, 8);
    word0 = arg5 < arg6;
    arg5 = load<U32>(((arg5 << 2) + 5708060u), 0u);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done2;
done43:;
    store<U64>(frame, 8416, value15);
    store<U64>(frame, 8, value15);
    owners1507((frame + 8424u), arg2, (frame + 8u), (frame + 32u));
    value15 = load<U64>(frame, 8424);
    arg4 = U32((value15 >> (32ull & 63)));
    arg3 = U32(value15);
done2:;
    store<U64>(arg1, 0, (U64(arg3) | (U64(arg4) << (32ull & 63))));
    word0 = indirect384((frame + 7080u));
    word0 = indirect384((frame + 6080u));
    word0 = indirect384((frame + 5080u));
    word0 = indirect384((frame + 4080u));
    word0 = indirect384((frame + 3080u));
    word0 = indirect384((frame + 2080u));
    word0 = indirect384((frame + 1080u));
    word0 = indirect384((frame + 80u));
    clientmem::popframe(frame, 8432);
}

// 原函式 2265
void owners2265(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, word0, word1, word2;
    frame = clientmem::pushframe(8400);
    if (load<U8>((input + 64u), 0u)) {
        store<U8>(input, 64, 0u);
    }
    value8 = load<U32>(input, 12);
    word0 = value8;
    if (load<U8>(word0, 52)) {
        store<U32>(value8, 40, 0u);
        freeblock(load<U32>(value8, 48));
        store<U8>(value8, 52, 0u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done6;
    store<U32>(frame, 12, 0u);
    store<U32>(frame, 8, 5650728u);
    word0 = recordwriters833((frame + 8u));
    value1 = load<U32>(word0, 0);
    word0 = load<U32>(value8, 0);
    input = load<U32>(word0, 0);
    value4 = load<U32>(frame, 12);
    store<U32>(frame, 8396, value4);
    store<U32>(frame, 8392, value1);
    if (value4 == 119u) goto done6;
    value12 = frame + 48u;
    value13 = frame + 1048u;
    value14 = frame + 2048u;
    value15 = frame + 3048u;
    value16 = frame + 4048u;
    value17 = frame + 5048u;
    value18 = frame + 6048u;
    value19 = frame + 7048u;
    value4 = 0u;
repeat7:;
    value1 = load<U32>(value8, 4);
    word0 = value1;
    if (word0 == input) {
        if (value4 == U32(load<U8>(value1, 6))) goto done13;
    }
    sortpetals();
    word0 = load<U32>(frame, 8396) + 5721065u;
    value7 = U32(load<U8>(word0, 0));
    if (!load<U8>(5708536u, 0)) {
        value1 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value2 = load<U8>(5721065u, 0);
        word0 = value2;
        if (!word0) goto done16;
        value6 = 0u;
        value3 = 0u;
        if ((value2 - 1u) >= 3u) {
            value9 = value2 & 252u;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value1), 0u, value3);
                value10 = value3 | 1u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + value1), 0u, value10);
                value10 = value3 | 2u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + value1), 0u, value10);
                value10 = value3 | 3u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + value1), 0u, value10);
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value9);
        }
        value2 = value2 & 3u;
        word0 = value2;
        if (!word0) goto done16;
        do {
            store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value1), 0u, value3);
            ++value3;
            ++value6;
            word0 = value6;
        } while (word0 != value2);
    done16:;
        store<U8>(5708536u, 0, 1u);
    }
    value1 = (input + (value4 * 8384u)) + 8u;
    value2 = load<U8>(value1, 0);
    word0 = value7 < value2;
    value3 = load<U32>(((value7 << 2) + 5708060u), 0u);
    value2 = load<U32>(((value2 << 2) + 5708060u), 0u);
    word1 = value3 < value2;
    if (U32(U32(value2 == value3) ? word0 : word1) == 1u) {
        sortpetals();
        word0 = load<U32>(frame, 8396) + 5721065u;
        value1 = U32(load<U8>(word0, 0));
        sortpetals();
        value2 = frame + 8u;
        word1 = load<U32>(frame, 8396) + 5721065u;
        recordwriters2271(value2, U32(load<U8>(word1, 0)));
        owners2264((frame + 8384u), value8, input, value4, value1, value2);
        input = load<U32>(frame, 8384);
        value1 = load<U32>(frame, 8388);
        word0 = indirect384(value19);
        word0 = indirect384(value18);
        word0 = indirect384(value17);
        word0 = indirect384(value16);
        word0 = indirect384(value15);
        word0 = indirect384(value14);
        word0 = indirect384(value13);
        word0 = indirect384(value12);
        value4 = value1 + 1u;
        if (load<U8>(input, 7)) {
            value1 = input;
            word1 = value1;
            if (value4 != U32(load<U8>(word1, 6))) goto done21;
            do {
                value2 = load<U32>(value1, 0);
                word0 = value2;
                if (load<U8>(word0, 7)) goto done21;
                value3 = load<U8>(value1, 4);
                word0 = value3;
                value1 = value2;
                word1 = value1;
            } while (word0 == U32(load<U8>(word1, 6)));
            input = value1;
            value4 = value3;
            goto done21;
        }
        value4 = (input + (value4 << 2)) + 25160u;
        do {
            input = load<U32>(value4, 0);
            value4 = input + 25160u;
        } while (!load<U8>(input, 7));
        value4 = 0u;
    done21:;
        word0 = recordwriters833((frame + 8392u));
        goto done8;
    }
    sortpetals();
    word0 = load<U32>(frame, 8396) + 5721065u;
    value9 = U32(load<U8>(word0, 0));
    if (!load<U8>(5708536u, 0)) {
        value2 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value7 = load<U8>(5721065u, 0);
        word0 = value7;
        if (!word0) goto done26;
        value6 = 0u;
        value3 = 0u;
        if ((value7 - 1u) >= 3u) {
            value10 = value7 & 252u;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value2), 0u, value3);
                value11 = value3 | 1u;
                store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value2), 0u, value11);
                value11 = value3 | 2u;
                store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value2), 0u, value11);
                value11 = value3 | 3u;
                store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value2), 0u, value11);
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value10);
        }
        value7 = value7 & 3u;
        word0 = value7;
        if (!word0) goto done26;
        do {
            store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value2), 0u, value3);
            ++value3;
            ++value6;
            word0 = value6;
        } while (word0 != value7);
    done26:;
        store<U8>(5708536u, 0, 1u);
    }
    value10 = U32(load<U8>(input, 7));
    value2 = load<U8>(value1, 0);
    word0 = value2;
    value2 = load<U32>(((value2 << 2) + 5708060u), 0u);
    value3 = load<U32>(((value9 << 2) + 5708060u), 0u);
    word1 = value2 < value3;
    if (!(U32(U32(value2 == value3) ? U32(word0 < value9) : word1) != 1u)) {
        if (value10) {
            value3 = input + 6u;
            value6 = U32(load<U8>(value3, 0));
            value7 = value4 + 1u;
            goto done30;
        }
        input = load<U32>(((input + (value4 << 2)) + 25160u), 0u);
        word0 = input;
        if (!load<U8>(word0, 7)) {
            do {
                word0 = (input + (U32(load<U8>(input, 6)) << 2)) + 25160u;
                input = load<U32>(word0, 0);
                word0 = input;
            } while (!load<U8>(word0, 7));
        }
        value3 = input + 6u;
        value7 = U32(load<U8>(value3, 0));
        word0 = indirect384((value1 + 7048u));
        word0 = indirect384((value1 + 6048u));
        word0 = indirect384((value1 + 5048u));
        word0 = indirect384((value1 + 4048u));
        word0 = indirect384((value1 + 3048u));
        word0 = indirect384((value1 + 2048u));
        word0 = indirect384((value1 + 1048u));
        word0 = indirect384((value1 + 48u));
        value4 = value7 - 1u;
        value2 = input + (value4 * 8384u);
        store<U8>(value1, 0, U32(load<U8>(value2, 8)));
        store<U8>(value1, 8, U32(load<U8>(value2, 16)));
        word0 = buffers550((value1 + 24u), (value2 + 32u));
        value6 = U32(load<U8>(input, 6));
        if (load<U8>(input, 7)) {
            value7 = value4 + 1u;
            goto done30;
        }
        if (value7 >= (value6 & 255u)) goto done30;
        value9 = input + 25160u;
        value1 = value7;
        do {
            value2 = value1 + 1u;
            value6 = load<U32>((value9 + (value2 << 2)), 0u);
            store<U32>((value9 + (value1 << 2)), 0u, value6);
            store<U8>(value6, 4, value1);
            value6 = load<U8>(input, 6);
            word0 = value6;
            value1 = value2;
            word1 = value1;
        } while (word0 > word1);
    done30:;
        value1 = input + 8u;
        recordwriters1056((value1 + (value7 * 8384u)), (value1 + ((value6 & 255u) * 8384u)), (value1 + (value4 * 8384u)));
        value7 = 1u;
        actions893(input, (U32(load<U8>(value3, 0)) - 1u), 1u);
        store<U8>(value3, 0, (U32(load<U8>(value3, 0)) - 1u));
        store<U32>(value8, 8, (load<U32>(value8, 8) - 1u));
        value6 = value4;
        value1 = input;
        word0 = value1;
        if (word0 == load<U32>(value8, 0)) goto done11;
        do {
            if (load<U8>(value1, 6)) goto done10;
            value9 = load<U32>(value1, 0);
            value3 = load<U8>(value1, 4);
            if (value3) {
                value2 = load<U32>((((value3 << 2) + value9) + 25156u), 0u);
                value11 = load<U8>(value2, 6);
                word0 = value11;
                if (word0 > 2u) goto done41;
                owners2263(value8, value2, value1);
                value6 = (value6 + value11) + 1u;
                goto done37;
            }
            value3 = 0u;
            if (!(load<U8>(value9, 6))) {
                goto done38;
            done41:;
                if (value3 >= U32(load<U8>(value9, 6))) goto done39;
            }
            value2 = load<U32>((((value3 << 2) + value9) + 25164u), 0u);
            value3 = load<U8>(value2, 6);
            word0 = value3;
            if (word0 <= 2u) {
                owners2263(value8, value1, value2);
                value2 = value1;
                goto done37;
            }
            value9 = value3 - 1u;
            value3 = value3 >> 1;
            recordwriters2262(value1, U32(U32(S32(value3) > S32(value9)) ? value9 : value3), value2);
            goto done38;
        done39:;
            word0 = value2;
            value2 = value11 - 1u;
            value3 = value11 >> 1;
            value2 = U32(S32(value2) < S32(value3)) ? value2 : value3;
            recordwriters2261(word0, value2, value1);
            value6 = value2 + value6;
        done38:;
            word0 = value1;
            value1 = value7 & 1u;
            input = value1 ? word0 : input;
            value4 = value1 ? value6 : value4;
            goto done10;
        done37:;
            value1 = value7 & 1u;
            input = value1 ? value2 : input;
            value4 = value1 ? value6 : value4;
            value6 = U32(load<U8>(value2, 4));
            value7 = 0u;
            value1 = load<U32>(value2, 0);
            word0 = value1;
        } while (word0 != load<U32>(value8, 0));
        goto done11;
    done13:;
        input = frame + 48u;
        value1 = frame + 1048u;
        value4 = frame + 2048u;
        value2 = frame + 3048u;
        value3 = frame + 4048u;
        value6 = frame + 5048u;
        value7 = frame + 6048u;
        value9 = frame + 7048u;
        do {
            value10 = load<U32>(value8, 4);
            value11 = U32(load<U8>(value10, 6));
            sortpetals();
            word0 = load<U32>(frame, 8396) + 5721065u;
            value12 = U32(load<U8>(word0, 0));
            sortpetals();
            value13 = frame + 8u;
            word1 = load<U32>(frame, 8396) + 5721065u;
            recordwriters2271(value13, U32(load<U8>(word1, 0)));
            owners2264((frame + 8384u), value8, value10, value11, value12, value13);
            word0 = indirect384(value9);
            word0 = indirect384(value7);
            word0 = indirect384(value6);
            word0 = indirect384(value3);
            word0 = indirect384(value2);
            word0 = indirect384(value4);
            word0 = indirect384(value1);
            word0 = indirect384(input);
            word0 = recordwriters833((frame + 8392u));
        } while (load<U32>(frame, 8396) != 119u);
        goto done6;
    }
    value2 = value4 + 1u;
    if (value10) {
        value1 = input;
        word0 = value1;
        if (U32(load<U8>(word0, 6)) != value2) {
            value4 = value2;
            goto done45;
        }
        do {
            value3 = load<U32>(value1, 0);
            word0 = value3;
            if (!(!load<U8>(word0, 7))) goto branch50;
            value4 = load<U8>(value1, 4);
            word0 = value4;
            value1 = value3;
            word1 = value1;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done46;
    branch50:;
        value4 = value2;
        goto done45;
    }
    value4 = (input + (value2 << 2)) + 25160u;
    do {
        input = load<U32>(value4, 0);
        value4 = input + 25160u;
    } while (!load<U8>(input, 7));
    value4 = 0u;
    goto done45;
done46:;
    input = value1;
done45:;
    word0 = recordwriters833((frame + 8392u));
    goto done8;
done11:;
    if (load<U8>(value1, 6)) goto done52;
    if (load<U8>(value1, 7)) {
        recordreaders1055(value1);
        freeblock(value1);
        store<U32>(value8, 4, 4428296u);
        store<U32>(value8, 0, 4428296u);
        goto done52;
    }
    value1 = load<U32>(value1, 25160);
    word1 = load<U32>(value1, 0);
    store<U32>(value1, 0, load<U32>(word1, 0));
    value2 = load<U32>(value8, 0);
    recordreaders1055(value2);
    freeblock(value2);
    store<U32>(value8, 0, value1);
done52:;
    if (load<U32>(value8, 8)) goto done10;
    value1 = load<U32>(value8, 4);
    value3 = U32(load<U8>(value1, 6));
    goto done9;
done10:;
    if (value4 != U32(load<U8>(input, 6))) goto done54;
    value2 = input;
    if (load<U8>(input, 7)) {
        do {
            value1 = load<U32>(value2, 0);
            word0 = value1;
            if (load<U8>(word0, 7)) goto done54;
            value3 = value2;
            value2 = value1;
            value3 = load<U8>(value3, 4);
            word0 = value3;
        } while (word0 == U32(load<U8>(value1, 6)));
        goto done9;
    }
    input = (input + (value4 << 2)) + 25160u;
    do {
        value1 = load<U32>(input, 0);
        input = value1 + 25160u;
    } while (!load<U8>(value1, 7));
    value3 = 0u;
    goto done9;
done54:;
    value1 = input;
    value3 = value4;
done9:;
    if (value10) {
        input = value1;
        value4 = value3;
        goto done8;
    }
    ++value3;
    if (load<U8>(value1, 7)) {
        value2 = value1;
        if (value3 != U32(load<U8>(value1, 6))) goto done59;
        do {
            input = load<U32>(value2, 0);
            word0 = input;
            if (load<U8>(word0, 7)) goto done59;
            value4 = value2;
            value2 = input;
            value4 = load<U8>(value4, 4);
            word0 = value4;
        } while (word0 == U32(load<U8>(input, 6)));
        goto done8;
    }
    value4 = (value1 + (value3 << 2)) + 25160u;
    do {
        input = load<U32>(value4, 0);
        value4 = input + 25160u;
    } while (!load<U8>(input, 7));
    value4 = 0u;
    goto done8;
done59:;
    input = value1;
    value4 = value3;
done8:;
    if (load<U32>(frame, 8396) != 119u) goto repeat7;
done6:;
    value6 = load<U32>(value8, 4);
    value7 = U32(load<U8>(value6, 6));
    value2 = 0u;
    word2 = load<U32>(value8, 0);
    input = load<U32>(word2, 0);
    word1 = value6 == input;
    if (!(value7 ? 0u : word1)) {
    repeat64:;
        value4 = input + (value2 * 8384u);
        value1 = value4 + 16u;
        if (load<U8>((value4 + 8384u), 0u)) {
            store<U8>(value1, 8368, 0u);
        }
        indirect780((value1 + 16u));
        indirect780((value1 + 1016u));
        indirect780((value1 + 2016u));
        indirect780((value1 + 3016u));
        indirect780((value1 + 4016u));
        indirect780((value1 + 5016u));
        indirect780((value1 + 6016u));
        indirect780((value1 + 7016u));
        value1 = value2 + 1u;
        if (load<U8>(input, 7)) {
            if (U32(load<U8>(input, 6)) != value1) {
                value2 = value1;
                goto done66;
            }
            value4 = input;
            do {
                value3 = load<U32>(value4, 0);
                word0 = value3;
                if (load<U8>(word0, 7)) {
                    value2 = value1;
                    goto done66;
                }
                value2 = load<U8>(value4, 4);
                word0 = value2;
                value4 = value3;
                word1 = value4;
            } while (word0 == U32(load<U8>(word1, 6)));
            input = value4;
            goto done66;
        }
        value4 = (input + (value1 << 2)) + 25160u;
        do {
            input = load<U32>(value4, 0);
            value4 = input + 25160u;
        } while (!load<U8>(input, 7));
        value2 = 0u;
    done66:;
        if (input != value6) goto repeat64;
        if (value2 != value7) goto repeat64;
    }
    clientmem::popframe(frame, 8400);
}

// 原函式 2266
void owners2266(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 word0, word1, word2;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 real1, real2, real4, real0;
    F64 value32 = 0, value33 = 0;
    frame = clientmem::pushframe(1824);
    value7 = load<U32>(arg2, 24);
    value4 = value7;
    store<U64>(frame, 88, load<U64>(value4, 16));
    store<U64>(frame, 80, load<U64>(value7, 8));
    store<U64>(frame, 72, load<U64>(value7, 0));
    store<U8>(value7, 48, 1u);
    value21 = load<F32>(value4, 16);
    value20 = load<F32>(value7, 0);
    value22 = load<F32>(value7, 8);
    store<F32>(value4, 16, (value21 + ((value20 * 10.0f) + (value22 * 10.0f))));
    value21 = value21 * 0.0f;
    store<F32>(value7, 8, (value21 + (value22 + (value20 * 0.0f))));
    store<F32>(value7, 0, (value21 + (value20 + (value22 * 0.0f))));
    value21 = load<F32>(value7, 20);
    value23 = value21 * 0.0f;
    value20 = load<F32>(value7, 4);
    value22 = load<F32>(value7, 12);
    store<F32>(value7, 4, (value23 + (value20 + (value22 * 0.0f))));
    store<F32>(value7, 12, (value23 + (value22 + (value20 * 0.0f))));
    store<F32>(value7, 20, (value21 + ((value20 * 10.0f) + (value22 * 10.0f))));
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg2, 56));
    store<U64>(frame, 56, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 40));
    store<U64>(frame, 40, load<U64>(arg2, 32));
    store<U64>(frame, 32, load<U64>(arg2, 24));
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value20 = load<F32>(arg2, 8);
    value22 = load<F32>(arg2, 12);
    value21 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    value23 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(value4, 0, value23);
    value21 = __builtin_wasm_max_f32((value21 + -20.0f), 0.0f);
    store<F32>(frame, 60, value21);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value20 + -20.0f), 0.0f)));
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value22 + -20.0f), 0.0f)));
    store<F32>(frame, 12, value23);
    store<F32>(frame, 8, value21);
    store<F32>(frame, 52, (load<F32>(frame, 52) + 10.0f));
    store<F32>(frame, 56, (load<F32>(frame, 56) + 10.0f));
    value5 = load<U32>(frame, 32);
    recordwriters1222((frame + 1152u), (arg1 + 8u), (frame + 8u));
    real4 = load<F32>(arg1, 32);
    owners418((frame + 288u), value5, 0.0f, 0.0f, real4, load<F32>(arg1, 36));
    value22 = load<F32>(arg1, 60);
    value20 = load<F32>(arg1, 56);
    value21 = load<F32>(arg1, 96);
    real0 = value21;
    if (!U32(real0 >= 0.0f)) goto done2;
    value23 = value21 * load<F32>(arg1, 32);
    arg2 = load<U32>(arg1, 68);
    value20 = U32(arg2 < 2u) ? (U32(value20 > value23) ? value23 : value20) : value20;
    switch (arg2) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done3;
        default: goto done2;
    }
done3:;
    value21 = value21 * load<F32>(arg1, 36);
    value22 = U32(value21 < value22) ? value21 : value22;
done2:;
    value32 = load<F64>(frame, 24);
    arg2 = frame + 1152u;
    real4 = load<F32>(arg1, 16);
    owners418(arg2, value5, 0.0f, 0.0f, real4, load<F32>(arg1, 20));
    value18 = arg1 + 104u;
    browserhooks641(value18, value32, arg2, value20, value22, (frame + 288u), (arg1 + 68u));
    if (!U32(load<U8>((frame + 1580u), 0u))) goto done4;
    arg2 = load<U32>(frame, 1576);
    if (arg2 == 4294967295u) goto done4;
    releasepathid(arg2);
    store<U32>(frame, 1576, 4294967295u);
done4:;
    if (!U32(load<U8>((frame + 1572u), 0u))) goto done5;
    arg2 = load<U32>((frame + 1564u), 0u);
    if (!arg2) goto done5;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done5;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>((frame + 1540u), 0u)) & 1u)) goto done6;
    arg2 = load<U32>((frame + 1532u), 0u);
    if (!arg2) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>((frame + 1464u), 0u)) & 1u)) goto done7;
    arg2 = load<U32>((frame + 1456u), 0u);
    if (!arg2) goto done7;
    freeblock(arg2);
done7:;
    if (!(U32(load<U8>((frame + 1420u), 0u)) & 1u)) goto done8;
    arg2 = load<U32>((frame + 1412u), 0u);
    if (!arg2) goto done8;
    freeblock(arg2);
done8:;
    savecanvas(load<U32>(value5, 228));
    value19 = copymemory(((frame + 96u) | 4u), value5, 184u);
    beginpath(load<U32>(value5, 228));
    value20 = load<F32>(arg1, 20);
    value22 = load<F32>(arg1, 16);
    applytransform(value5);
    rectpath(load<U32>(value5, 228), 0.0f, 0.0f, value22, value20);
    clippath(load<U32>(value5, 228));
    value32 = load<F64>(frame, 24);
    store<U8>(frame, 1580, 0u);
    store<U8>(frame, 1152, 0u);
    if (load<U8>(5440140u, 0)) {
        store<U8>((frame + 1558u), 0u, 0u);
        store<U32>((frame + 1528u), 0u, (frame + 1464u));
        store<U32>((frame + 1452u), 0u, (frame + 1420u));
        store<U64>((frame + 1532u), 0u, 137438953472ull);
        store<U64>((frame + 1456u), 0u, 274877906944ull);
        store<U8>((frame + 1576u), 0u, 0u);
        arg2 = frame + 1568u;
        store<U8>(arg2, 0, 0u);
        store<U16>(frame, 1556, 0u);
        store<U32>(frame, 1552, 4294967295u);
        store<U16>(frame, 1540, 0u);
        store<U64>(frame, 1412, 274877906944ull);
        store<U8>(frame, 1572, 0u);
        store<U8>(frame, 1560, 0u);
        store<U64>(frame, 1544, 4ull);
        value4 = frame + 1152u;
        store<U32>(frame, 1408, value4);
        value6 = browserhooks546(value4, 5439712u);
        arg2 = load<U8>(arg2, 0);
        if (arg2 == U32(load<U8>(5440128u, 0))) {
            if (!arg2) goto done10;
            value4 = load<U32>(5440120u, 0);
            if (value4) {
                store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
            }
            arg2 = load<U32>(frame, 1560);
            store<U32>(frame, 1560, value4);
            if (!arg2) goto done13;
            value4 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (value4 - 1u));
            if (value4 != 1u) goto done13;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done13:;
            store<U16>(value6, 412, U32(load<U16>(5440124u, 0)));
            goto done10;
        }
        if (arg2) {
            arg2 = load<U32>(frame, 1560);
            if (!arg2) goto done15;
            value4 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (value4 - 1u));
            if (value4 != 1u) goto done15;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done15:;
            store<U8>(frame, 1568, 0u);
            goto done10;
        }
        arg2 = load<U32>(5440120u, 0);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(frame, 1560, arg2);
        store<U16>(value6, 412, U32(load<U16>(5440124u, 0)));
        store<U8>(frame, 1568, 1u);
    done10:;
        store<U8>(frame, 1580, 1u);
    }
    store<U8>((frame + 1126u), 0u, 0u);
    store<U32>((frame + 1096u), 0u, (frame + 1032u));
    store<U32>(frame, 1020, (frame + 988u));
    store<U64>((frame + 1100u), 0u, 137438953472ull);
    store<U64>((frame + 1024u), 0u, 274877906944ull);
    store<U8>((frame + 1144u), 0u, 0u);
    arg2 = frame + 1136u;
    store<U8>(arg2, 0, 0u);
    store<U16>(frame, 1124, 0u);
    store<U32>(frame, 1120, 4294967295u);
    store<U16>(frame, 1108, 0u);
    store<U64>(frame, 980, 274877906944ull);
    store<U8>(frame, 1140, 0u);
    store<U8>(frame, 1128, 0u);
    store<U64>(frame, 1112, 4ull);
    value4 = frame + 720u;
    store<U32>(frame, 976, value4);
    value22 = load<F32>(arg1, 792);
    value20 = load<F32>(arg1, 784);
    value21 = load<F32>(arg1, 788);
    store<F32>(frame, 1732, (value21 + load<F32>(arg1, 796)));
    store<F32>(frame, 1728, (value20 + value22));
    store<F32>(frame, 1724, value21);
    store<F32>(frame, 1720, value20);
    value4 = recordwriters519(value4, (frame + 1720u), 0u, 0u);
    if (load<U8>(arg2, 0)) {
        arg2 = load<U32>(frame, 1128);
        if (!arg2) goto done18;
        value6 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value6 - 1u));
        if (value6 != 1u) goto done18;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done18:;
        store<U8>(frame, 1136, 0u);
    }
    if (load<U8>(frame, 1144)) {
        arg2 = load<U32>(frame, 1140);
        if (arg2 != 4294967295u) {
            releasepathid(arg2);
            store<U32>(frame, 1140, 4294967295u);
        }
        store<U8>(frame, 1144, 0u);
    }
    owners640(value4);
    store<U64>(value5, 16, 0ull);
    store<U64>(value5, 8, 4575657221408423936ull);
    store<U64>(value5, 0, 1065353216ull);
    value20 = load<F32>(arg1, 808);
    value22 = load<F32>(arg1, 812);
    value21 = load<F32>(arg1, 784);
    value23 = load<F32>(arg1, 788);
    store<U64>(value5, 8, 4575657221408423936ull);
    store<U64>(value5, 0, 1065353216ull);
    value21 = value21 - value20;
    value22 = value23 - value22;
    value20 = ((value21 * 0.0f) + value22) + 0.0f;
    store<F32>(value5, 20, value20);
    value22 = (value21 + (value22 * 0.0f)) + 0.0f;
    store<F32>(value5, 16, value22);
    value21 = load<F32>(arg1, 824);
    store<U8>(value5, 48, 1u);
    store<F32>(value5, 20, value20);
    store<F32>(value5, 16, value22);
    value20 = value20 * 0.0f;
    value23 = value21 + 0.0f;
    store<F32>(value5, 12, (value20 + value23));
    value22 = value22 * 0.0f;
    store<F32>(value5, 0, (value22 + value23));
    real1 = value22;
    value22 = (value21 * 0.0f) + 0.0f;
    store<F32>(value5, 8, (real1 + value22));
    store<F32>(value5, 4, (value20 + value22));
    real0 = load<F32>(arg1, 812);
    value20 = load<F32>(arg1, 824);
    value25 = real0 / value20;
    value27 = load<F32>(arg1, 808) / value20;
    value26 = load<F32>(arg1, 796) / value20;
    value28 = load<F32>(arg1, 792) / value20;
    value22 = __builtin_inff();
    value13 = load<U32>(frame, 68);
    value3 = load<U32>(frame, 32);
    value33 = load<F64>(frame, 24);
    value23 = __builtin_inff();
    value24 = __builtin_inff();
    value21 = __builtin_inff();
    value20 = load<F32>(arg1, 96);
    real0 = value20;
    if (!U32(real0 >= 0.0f)) goto done21;
    arg2 = load<U32>(arg1, 68);
    if (arg2 <= 1u) {
        real1 = load<F32>(frame, 16);
        real2 = load<F32>(arg1, 748);
        value21 = load<F32>(arg1, 740) * 0.5f;
        value21 = real2 + (value21 + (value21 + load<F32>(arg1, 744)));
        value23 = value20 * (real1 - value21);
        value21 = value20 * (load<F32>(frame, 8) - value21);
    }
    switch (arg2) {
        case 0: goto done23;
        case 1: goto done21;
        case 2: goto done23;
        default: goto done21;
    }
done23:;
    real1 = load<F32>(frame, 20);
    real2 = load<F32>(arg1, 748);
    value22 = load<F32>(arg1, 740) * 0.5f;
    value24 = real2 + (value22 + (value22 + load<F32>(arg1, 744)));
    value22 = (value20 * (real1 - value24)) + -10.0f;
    value24 = (value20 * (load<F32>(frame, 12) - value24)) + -10.0f;
done21:;
    store<U64>((frame + 1664u), 0u, load<U64>(value3, 16));
    store<U64>((frame + 1656u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 1648, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value30 = load<F32>(value3, 16);
    value29 = value30 * 0.0f;
    value31 = load<F32>(value3, 0);
    value20 = load<F32>(value3, 8);
    store<F32>(value3, 0, (value29 + (value31 + (value20 * 0.0f))));
    real1 = value29;
    value29 = value31 * 0.0f;
    store<F32>(value3, 8, (real1 + (value20 + value29)));
    store<F32>(value3, 16, (value30 + (value29 + (value20 * 5.0f))));
    value30 = load<F32>(value3, 20);
    value29 = value30 * 0.0f;
    value31 = load<F32>(value3, 4);
    value20 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value29 + (value31 + (value20 * 0.0f))));
    real1 = value29;
    value29 = value31 * 0.0f;
    store<F32>(value3, 12, (real1 + (value20 + value29)));
    store<F32>(value3, 20, (value30 + (value29 + (value20 * 5.0f))));
    value10 = load<U32>(arg1, 12);
    store<U32>(frame, 1644, value13);
    store<F32>(frame, 1624, value26);
    store<F32>(frame, 1620, value28);
    store<F32>(frame, 1616, value25);
    store<F32>(frame, 1612, value27);
    store<U32>(frame, 1608, value3);
    store<F64>(frame, 1600, value33);
    value20 = __builtin_wasm_max_f32(value24, 0.0f);
    store<F32>(frame, 1640, value20);
    value21 = __builtin_wasm_max_f32(value21, 0.0f);
    store<F32>(frame, 1636, value21);
    store<F32>(frame, 1596, __builtin_wasm_max_f32(value22, 0.0f));
    store<F32>(frame, 1592, __builtin_wasm_max_f32(value23, 0.0f));
    store<F32>(frame, 1588, value20);
    store<F32>(frame, 1584, value21);
    store<U64>(frame, 1628, 4656722014701092864ull);
    owners2258((frame + 1720u), value10, (frame + 1584u));
    value14 = load<U32>(value10, 4);
    value15 = U32(load<U8>(value14, 6));
    value23 = load<F32>(value10, 16);
    word2 = load<U32>(value10, 0);
    arg1 = load<U32>(word2, 0);
    word1 = value14 == arg1;
    if (!(!(value15 ? 0u : word1))) goto branch24;
    value30 = value23 * 0.5f;
    value4 = 0u;
    value16 = 4294967295u;
    value20 = 0.0f;
repeat25:;
    ++value16;
    value8 = load<U32>(value10, 48) + (value16 * 40u);
    arg2 = value8;
    word0 = arg2;
    switch ((load<U32>(value10, 12) - 1u)) {
        case 0: goto done28;
        case 1: goto done27;
        default: goto done29;
    }
done29:;
    value21 = load<F32>(arg2, 16);
    real0 = 0.0f;
    goto done26;
done28:;
    value21 = load<F32>(arg2, 16);
    real0 = value30 + (value21 * -0.5f);
    goto done26;
done27:;
    value21 = load<F32>(arg2, 16);
    real0 = value23 - value21;
done26:;
    value22 = real0;
    arg2 = frame + 1712u;
    store<U32>(arg2, 0, (load<U32>((frame + 1624u), 0u)));
    value6 = frame + 1704u;
    store<U64>(value6, 0, (load<U64>((frame + 1616u), 0u)));
    value9 = frame + 1696u;
    store<U64>(value9, 0, (load<U64>((frame + 1608u), 0u)));
    value12 = frame + 1688u;
    store<U64>(value12, 0, (load<U64>((frame + 1600u), 0u)));
    value11 = frame + 1680u;
    store<U64>(value11, 0, (load<U64>((frame + 1592u), 0u)));
    store<U64>(frame, 1672, load<U64>(frame, 1584));
    store<U64>(value11, 0, load<U64>(value8, 8));
    store<U64>(frame, 1672, load<U64>(value8, 0));
    value24 = load<F32>(value8, 20);
    value25 = load<F32>(value8, 0);
    value27 = load<F32>(value8, 4);
    store<U32>((frame + 1760u), 0u, load<U32>(arg2, 0));
    store<U64>((frame + 1752u), 0u, load<U64>(value6, 0));
    store<U64>((frame + 1744u), 0u, load<U64>(value9, 0));
    store<U64>((frame + 1736u), 0u, load<U64>(value12, 0));
    store<U64>((frame + 1728u), 0u, load<U64>(value11, 0));
    store<U32>(frame, 1780, value13);
    value26 = value20 + 5.0f;
    store<F32>(frame, 1768, value26);
    value28 = value22 + 0.0f;
    store<F32>(frame, 1764, value28);
    store<U64>(frame, 1720, load<U64>(frame, 1672));
    value24 = U32(value24 < value27) ? value24 : value27;
    store<F32>(frame, 1776, value24);
    value21 = U32(value21 < value25) ? value21 : value25;
    store<F32>(frame, 1772, value21);
    value25 = load<F32>(frame, 1748);
    real0 = value25;
    if (real0 > (value28 + value21)) goto done30;
    if ((value25 + load<F32>(frame, 1756)) < value28) goto done30;
    value21 = load<F32>(frame, 1752);
    real0 = value21;
    if (real0 > (value26 + value24)) goto done30;
    if ((value21 + load<F32>(frame, 1760)) < value26) goto done30;
    store<U8>(value3, 48, 1u);
    value26 = load<F32>(value3, 20);
    value21 = load<F32>(value3, 4);
    value24 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value26 + ((value21 * value22) + (value20 * value24))));
    value28 = load<F32>(value3, 16);
    value25 = load<F32>(value3, 0);
    value27 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value28 + ((value25 * value22) + (value20 * value27))));
    value26 = value26 * 0.0f;
    store<F32>(value3, 12, (value26 + (value24 + (value21 * 0.0f))));
    value28 = value28 * 0.0f;
    store<F32>(value3, 8, (value28 + (value27 + (value25 * 0.0f))));
    store<F32>(value3, 4, (value26 + (value21 + (value24 * 0.0f))));
    store<F32>(value3, 0, (value28 + (value25 + (value27 * 0.0f))));
    arg2 = (arg1 + (value4 * 8384u)) + 16u;
    if (!(!recordwriters2257(arg2))) {
        value17 = arg2 + 16u;
        value6 = frame + 1720u;
        indirect2256((frame + 1672u), value17, value6);
        value9 = load<U32>(frame, 1744);
        store<U64>(value11, 0, load<U64>(value9, 8));
        store<U64>(value12, 0, load<U64>(value9, 16));
        store<U64>(frame, 1672, load<U64>(value9, 0));
        store<F32>(frame, 1820, load<F32>(arg2, 8028));
        store<F32>(frame, 1816, load<F32>(arg2, 8024));
        store<U32>(frame, 1812, 4294967295u);
        store<U32>(frame, 1796, value17);
        store<U32>(frame, 1788, (arg2 + 8024u));
        store<U32>(frame, 1804, value6);
        store<U32>(frame, 1800, (frame + 1820u));
        store<U32>(frame, 1792, (frame + 1816u));
        store<U32>(frame, 1784, (frame + 1812u));
        value6 = frame + 1784u;
        recordwriters832(value6, (arg2 + 7016u));
        recordwriters832(value6, (arg2 + 6016u));
        recordwriters832(value6, (arg2 + 5016u));
        recordwriters832(value6, (arg2 + 4016u));
        recordwriters832(value6, (arg2 + 3016u));
        recordwriters832(value6, (arg2 + 2016u));
        recordwriters832(value6, (arg2 + 1016u));
        recordwriters832(value6, value17);
        store<U64>(value9, 16, load<U64>(value12, 0));
        store<U64>(value9, 8, load<U64>(value11, 0));
        store<U64>(value9, 0, load<U64>(frame, 1672));
        store<U8>(value9, 48, 1u);
    }
    store<U8>(value3, 48, 1u);
    value27 = load<F32>(value3, 20);
    value21 = load<F32>(value3, 4);
    value25 = -value22;
    value22 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value27 + ((value21 * value25) - (value22 * value20))));
    value26 = load<F32>(value3, 16);
    value24 = load<F32>(value3, 0);
    real2 = value24 * value25;
    value25 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value26 + (real2 - (value25 * value20))));
    value27 = value27 * 0.0f;
    store<F32>(value3, 12, (value27 + (value22 + (value21 * 0.0f))));
    value26 = value26 * 0.0f;
    store<F32>(value3, 8, (value26 + (value25 + (value24 * 0.0f))));
    store<F32>(value3, 4, (value27 + (value21 + (value22 * 0.0f))));
    store<F32>(value3, 0, (value26 + (value24 + (value25 * 0.0f))));
done30:;
    value6 = value4 + 1u;
    value22 = load<F32>(value8, 20);
    if (load<U8>(arg1, 7)) {
        arg2 = arg1;
        if (U32(load<U8>(arg1, 6)) != value6) {
            value4 = value6;
            goto done32;
        }
        do {
            value8 = load<U32>(arg2, 0);
            if (!(!load<U8>(value8, 7))) goto branch37;
            value4 = load<U8>(arg2, 4);
            word0 = value4;
            arg2 = value8;
            word1 = arg2;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done33;
    branch37:;
        value4 = value6;
        goto done32;
    }
    arg2 = (arg1 + (value6 << 2)) + 25160u;
    do {
        arg1 = load<U32>(arg2, 0);
        arg2 = arg1 + 25160u;
    } while (!load<U8>(arg1, 7));
    value4 = 0u;
    goto done32;
done33:;
    arg1 = arg2;
done32:;
    value20 = value20 + value22;
    if (arg1 != value14) goto repeat25;
    if (value4 != value15) goto repeat25;
branch24:;
    store<U64>(value3, 0, load<U64>(frame, 1648));
    store<U64>(value3, 16, (load<U64>((frame + 1664u), 0u)));
    store<U64>(value3, 8, (load<U64>((frame + 1656u), 0u)));
    store<U8>(value3, 48, 1u);
    store<U64>(value5, 16, 0ull);
    store<U64>(value5, 8, 4575657221408423936ull);
    store<U64>(value5, 0, 1065353216ull);
    store<U8>(value5, 48, 1u);
    paths639(value18, value5, value32);
    owners530((frame + 1152u));
    if (!load<U8>(frame, 1144)) goto done39;
    arg1 = load<U32>(frame, 1140);
    if (arg1 == 4294967295u) goto done39;
    releasepathid(arg1);
    store<U32>(frame, 1140, 4294967295u);
done39:;
    if (!load<U8>(frame, 1136)) goto done40;
    arg1 = load<U32>(frame, 1128);
    if (!arg1) goto done40;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done40;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done40:;
    if (!(U32(load<U8>(frame, 1104)) & 1u)) goto done41;
    arg1 = load<U32>(frame, 1096);
    if (!arg1) goto done41;
    freeblock(arg1);
done41:;
    if (!(U32(load<U8>(frame, 1028)) & 1u)) goto done42;
    arg1 = load<U32>(frame, 1020);
    if (!arg1) goto done42;
    freeblock(arg1);
done42:;
    if (!(U32(load<U8>(frame, 984)) & 1u)) goto done43;
    arg1 = load<U32>(frame, 976);
    if (!arg1) goto done43;
    freeblock(arg1);
done43:;
    if (!load<U8>(frame, 1580)) goto done44;
    if (!U32(load<U8>((frame + 1576u), 0u))) goto done45;
    arg1 = load<U32>(frame, 1572);
    if (arg1 == 4294967295u) goto done45;
    releasepathid(arg1);
    store<U32>(frame, 1572, 4294967295u);
done45:;
    if (!U32(load<U8>((frame + 1568u), 0u))) goto done46;
    arg1 = load<U32>(frame, 1560);
    if (!arg1) goto done46;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done46;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done46:;
    if (!(U32(load<U8>((frame + 1536u), 0u)) & 1u)) goto done47;
    arg1 = load<U32>((frame + 1528u), 0u);
    if (!arg1) goto done47;
    freeblock(arg1);
done47:;
    if (!(U32(load<U8>((frame + 1460u), 0u)) & 1u)) goto done48;
    arg1 = load<U32>((frame + 1452u), 0u);
    if (!arg1) goto done48;
    freeblock(arg1);
done48:;
    if (!(U32(load<U8>(frame, 1416)) & 1u)) goto done44;
    arg1 = load<U32>(frame, 1408);
    if (!arg1) goto done44;
    freeblock(arg1);
done44:;
    arg1 = copymemory(value5, value19, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    if (!load<U8>(frame, 716)) goto done49;
    arg1 = load<U32>(frame, 712);
    if (arg1 == 4294967295u) goto done49;
    releasepathid(arg1);
    store<U32>(frame, 712, 4294967295u);
done49:;
    if (!load<U8>(frame, 708)) goto done50;
    arg1 = load<U32>(frame, 700);
    if (!arg1) goto done50;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done50;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done50:;
    if (!(U32(load<U8>(frame, 676)) & 1u)) goto done51;
    arg1 = load<U32>(frame, 668);
    if (!arg1) goto done51;
    freeblock(arg1);
done51:;
    if (!(U32(load<U8>(frame, 600)) & 1u)) goto done52;
    arg1 = load<U32>(frame, 592);
    if (!arg1) goto done52;
    freeblock(arg1);
done52:;
    if (!(U32(load<U8>(frame, 556)) & 1u)) goto done53;
    arg1 = load<U32>(frame, 548);
    if (!arg1) goto done53;
    freeblock(arg1);
done53:;
    store<U64>(value7, 0, load<U64>(frame, 72));
    store<U64>(value7, 16, load<U64>(frame, 88));
    store<U64>(value7, 8, load<U64>(frame, 80));
    store<U8>(value7, 48, 1u);
    clientmem::popframe(frame, 1824);
}

// 原函式 2270
void owners2270(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0;
    if (!load<U8>(input, 7)) {
        value2 = input + 25160u;
        do {
            owners2270((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = U32(value1 < U32(load<U8>(input, 6)));
            ++value1;
        } while (value3);
    }
    recordreaders1055(input);
    freeblock(input);
}

// 原函式 2278
void owners2278(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value5 = load<U32>(arg1, 0);
    value8 = value5 + 1u;
    if (word0 >= value8) {
        value4 = load<U32>(arg1, 8);
        goto done2;
    }
    value3 = value2 ? (value2 << 1) : 16u;
    do {
        value6 = value3;
        value3 = value6 << 1;
    } while (value6 < value8);
    value9 = load<U32>(arg1, 8);
    value4 = allocblock((value6 << 2));
    if (value5) {
        value3 = 0u;
        value2 = value5;
        do {
            value11 = value3 << 2;
            value10 = value9 + value11;
            value7 = load<U32>(value10, 0);
            store<U32>(value10, 0, 0u);
            store<U32>((value4 + value11), 0u, value7);
            value7 = load<U32>(value10, 0);
            if (value7) {
                freeblock(indirect681(value7));
                value2 = load<U32>(arg1, 0);
            }
            ++value3;
            word0 = value3;
        } while (word0 < value2);
    }
    freeblock(value9);
    store<U32>(arg1, 8, value4);
    store<U32>(arg1, 4, value6);
done2:;
    value2 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    store<U32>((value4 + (value5 << 2)), 0u, value2);
    store<U32>(arg1, 0, value8);
}

// 原函式 2283
void rehashfoldedpairs(U32 base, U32 mask) {
    flatset::rehash<flatset::layout::foldedpair>(base, mask);
}

// 原函式 2285
void owners2285(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, wide0;
    value8 = load<U32>(arg1, 12);
    value10 = load<U32>(arg1, 4);
    value9 = load<U32>(arg1, 0);
    value5 = (arg2 + 12u) & 4294967292u;
    allocatedblock = newblock((value5 + (arg2 << 4)));
    store<U32>(arg1, 0, allocatedblock);
    store<U32>(arg1, 4, (allocatedblock + value5));
    store<U8>(((fillmemory(allocatedblock, 128u, (arg2 + 8u))) + arg2), 0u, 255u);
    store<U32>(arg1, 12, arg2);
    store<U32>(arg1, 20, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(arg1, 8)));
    if (value8) {
        value5 = 0u;
        do {
            if (S32(U32(load<S8>((value5 + value9), 0u))) >= 0) {
                value3 = load<U32>(arg1, 0);
                value4 = load<U32>(arg1, 12);
                value2 = value10 + (value5 << 4);
                arg2 = load<U32>(value2, 0);
                value11 = (U64(((arg2 & 32767u) ^ (arg2 >> 15)))) * 3432918353ull;
                value7 = U32(((value11 >> (32ull & 63)) ^ value11));
                arg2 = value4 & (value7 >> 7);
                value11 = load<U64>((value3 + arg2), 0u);
                value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value11) {
                    value6 = 0u;
                    do {
                        value6 = value6 + 8u;
                        arg2 = (value6 + arg2) & value4;
                        value11 = load<U64>((value3 + arg2), 0u);
                        value11 = (value11 & ((value11 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value11;
                    } while (!wide0);
                }
                arg2 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg2) & value4;
                word0 = value3 + arg2;
                value3 = value7 & 127u;
                store<U8>(word0, 0, value3);
                word0 = load<U32>(arg1, 0);
                value4 = load<U32>(arg1, 12);
                store<U8>((word0 + ((value4 & 7u) + ((arg2 - 8u) & value4))), 1u, value3);
                value3 = load<U32>(value2, 0);
                arg2 = load<U32>(arg1, 4) + (arg2 << 4);
                store<U32>(arg2, 4, 0u);
                store<U32>(arg2, 0, value3);
                value4 = arg2 + 12u;
                value3 = arg2 + 4u;
                store<U32>(value4, 0, value3);
                store<U32>(arg2, 8, value3);
                value6 = load<U32>(value2, 8);
                store<U32>(arg2, 4, load<U32>(value2, 4));
                value7 = value2 + 4u;
                if (value7 == value6) {
                    store<U32>(arg2, 8, value3);
                    goto done7;
                }
                store<U32>(arg2, 8, value6);
                store<U32>(arg2, 12, load<U32>(value2, 12));
                store<U32>(load<U32>(value2, 8), 8u, value3);
                value4 = load<U32>(value2, 12) + 4u;
            done7:;
                store<U32>(value4, 0, value3);
                store<U32>(value2, 12, value7);
                store<U32>(value2, 4, 0u);
                store<U32>(value2, 8, value7);
            }
            ++value5;
            word0 = value5;
        } while (word0 != value8);
        freeblock(value9);
    }
}

// 原函式 2286
void owners2286(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    value2 = load<U8>(arg1, 12);
    if (value2 == U32(load<U8>(arg2, 12))) {
        if (arg1 == arg2) goto done2;
        if (!value2) goto done2;
        value3 = load<U8>(arg2, 11);
        value2 = U32(S32((value3 << 24)) >> (24 & 31));
        if (S32(load<S8>(arg1, 11)) >= 0) {
            if (S32(value2) >= 0) {
                store<U64>(arg1, 0, load<U64>(arg2, 0));
                store<U32>(arg1, 8, load<U32>(arg2, 8));
                return;
            }
            word1 = load<U32>(arg2, 0);
            word2 = load<U32>(arg2, 4);
            word0 = assigninlinetext(arg1, word1, word2);
            return;
        }
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        arg1 = S32(value2) < 0;
        word2 = load<U32>(arg2, 4);
        word0 = assignheaptext(word0, (arg1 ? word1 : arg2), (arg1 ? word2 : value3));
        return;
    }
    if (value2) {
        textview{arg1}.release();
        store<U8>(arg1, 12, 0u);
        return;
    }
    if (S32(load<S8>(arg2, 11)) >= 0) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        goto done8;
    }
    word1 = load<U32>(arg2, 0);
    initterminatedtext(arg1, word1, load<U32>(arg2, 4));
done8:;
    store<U8>(arg1, 12, 1u);
done2:;
}

// 原函式 2288
void owners2288(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    if (!(!(U32(load<U8>(input, 59)) & 4u))) goto branch2;
    ensurefoldedpair(frame, (load<U32>(input, 0) + 856u), (input + 28u));
    value11 = load<U32>(frame, 4);
    value4 = load<U32>(input, 0);
    value5 = load<U32>(value4, 840);
    if (value5) {
        value2 = 1u;
        value6 = load<U32>(value4, 848);
        value1 = load<U32>(value6, 0);
        if (S32(value5) <= 1) {
            store<U32>(value4, 840, (value5 - 1u));
            goto done3;
        }
        value3 = (value6 + (value5 << 2)) - 4u;
        store<U32>(value6, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value1);
        word0 = value4;
        value8 = value5 - 1u;
        if (value8 >= 2u) {
            value3 = value6 + 4u;
            value2 = load<U32>(value6, 4);
            if (value8 == 2u) {
                word1 = 1u;
                goto done7;
            }
            value9 = load<U32>(value6, 8);
            value7 = value2 < value9;
            value3 = value7 ? (value6 + 8u) : value3;
            value2 = value7 ? value9 : value2;
            word1 = value7 ? 2u : 1u;
        done7:;
            value4 = word1;
            value9 = load<U32>(value6, 0);
            word1 = value9;
            if (word1 <= value2) {
                value12 = (value5 - 3u) >> 1;
                value5 = value6;
                do {
                    value7 = value3;
                    store<U32>(value5, 0, value2);
                    if (S32(value4) > S32(value12)) goto done10;
                    value5 = value4 << 1;
                    value4 = value5 | 1u;
                    value3 = value6 + (value4 << 2);
                    value2 = load<U32>(value3, 0);
                    value13 = value5 + 2u;
                    word2 = value13;
                    if (S32(value8) > S32(word2)) {
                        value14 = load<U32>(value3, 4);
                        value5 = value2 < value14;
                        value3 = value5 ? (value3 + 4u) : value3;
                        value4 = value5 ? value13 : value4;
                        value2 = value5 ? value14 : value2;
                    }
                    value5 = value7;
                } while (value2 >= value9);
            done10:;
                store<U32>(value7, 0, value9);
            }
            word1 = value8;
            goto done6;
        }
        word1 = 1u;
    done6:;
        store<U32>(word0, 840, word1);
        goto done3;
    }
    value2 = load<U32>(value4, 824);
    word0 = value2;
    if (word0 <= 127u) {
        word0 = load<U32>(value4, 836);
        word0 = (word0 + (load<U32>(value4, 828) << 2)) - 4u;
        value3 = load<U32>(word0, 0);
        store<U32>(value4, 824, (value2 + 1u));
        value1 = value3 + (value2 * 184u);
        goto done3;
    }
    value1 = allocblock(23552u);
    value2 = load<U32>(value4, 832);
    word0 = value2;
    value5 = load<U32>(value4, 828);
    value7 = value5 + 1u;
    if (word0 >= value7) {
        value3 = load<U32>(value4, 836);
        goto done13;
    }
    value3 = value2 ? (value2 << 1) : 16u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value7);
    value6 = load<U32>(value4, 836);
    value3 = allocblock((value2 << 2));
    copydest = copymemory(value3, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value4, 836, copydest);
    store<U32>(value4, 832, value2);
done13:;
    store<U32>((value3 + (value5 << 2)), 0u, value1);
    store<U32>(value4, 824, 1u);
    store<U32>(value4, 828, value7);
done3:;
    store<U32>(value11, 4, value1);
    store<U32>(value1, 8, 0u);
    store<U32>(value1, 0, input);
    word0 = load<U32>(input, 0);
    value2 = load<U32>(word0, 1344);
    store<U8>(value1, 71, 0u);
    store<U8>(value1, 56, 0u);
    store<U8>(value1, 48, 0u);
    store<U8>(value1, 44, 0u);
    store<U32>(value1, 8, value2);
    store<U8>(value1, 60, 0u);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 24, 0ull);
    store<U64>(value1, 32, 0ull);
    store<U8>(value1, 40, 0u);
    store<U8>(value1, 119, 0u);
    store<U8>(value1, 104, 0u);
    store<U8>(value1, 96, 0u);
    store<U8>(value1, 92, 0u);
    store<U8>(value1, 88, 0u);
    store<U64>(value1, 80, 4710765211269055119ull);
    store<U16>(value1, 76, 0u);
    store<U32>(value1, 72, 16777215u);
    store<U8>(value1, 167, 0u);
    store<U8>(value1, 152, 0u);
    store<U8>(value1, 144, 0u);
    store<U8>(value1, 140, 0u);
    store<U8>(value1, 136, 0u);
    store<U64>(value1, 128, 4710765211269055119ull);
    store<U16>(value1, 124, 0u);
    store<U32>(value1, 120, 16777215u);
    store<U8>(value1, 108, 0u);
    store<U64>(value1, 176, 4710765211269055119ull);
    store<U32>(value1, 168, 16777215u);
    store<U16>(value1, 172, 0u);
    store<U8>(value1, 156, 0u);
    store<U8>(input, 59, (U32(load<U8>(input, 59)) | 4u));
    value3 = load<U32>(input, 0);
    value5 = load<U32>(value3, 880);
    store<U16>(value1, 4, value5);
    input = load<U32>(value3, 884);
    word0 = input;
    value7 = value5 + 1u;
    if (word0 >= value7) {
        value2 = load<U32>(value3, 888);
        goto done16;
    }
    value2 = input ? (input << 1) : 16u;
    do {
        input = value2;
        value2 = input << 1;
    } while (input < value7);
    value6 = load<U32>(value3, 888);
    value2 = allocblock((input << 2));
    copydest2 = copymemory(value2, value6, (value5 << 2));
    freeblock(value6);
    store<U32>(value3, 888, copydest2);
    store<U32>(value3, 884, input);
done16:;
    store<U32>((value2 + (value5 << 2)), 0u, value1);
    store<U32>(value3, 880, value7);
branch2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2290
void rehashbytekeypairs(U32 base, U32 mask) {
    flatset::rehash<flatset::layout::bytekeys>(base, mask);
}

// 原函式 2291
void owners2291(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word2;
    U64 value10 = 0, wide0;
    value6 = load<U32>(5215224u, 0);
    value8 = load<U32>(5215216u, 0);
    value7 = load<U32>(5215212u, 0);
    value2 = (input + 16u) & 4294967288u;
    const U32 allocatedblock = newblock((value2 + (input * 928u)));
    store<U32>(5215212u, 0, allocatedblock);
    store<U32>(5215216u, 0, (allocatedblock + value2));
    store<U8>(((fillmemory(allocatedblock, 128u, (input + 8u))) + input), 0u, 255u);
    store<U32>(5215224u, 0, input);
    store<U32>(5215228u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(5215220u, 0)));
    if (value6) {
        do {
            if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) {
                value3 = 0u;
                value5 = load<U32>(5215212u, 0);
                value2 = load<U32>(5215224u, 0);
                value1 = value8 + (value4 * 928u);
                input = load<U8>(value1, 0);
                word2 = __builtin_rotateleft32(((((input * 3432918353u) >> 17) | (input * 380141568u)) * 461845907u), 13u);
                input = load<U8>(value1, 1);
                word2 = ((word2 * 5u) - 430675100u) ^ ((((input * 3432918353u) >> 17) | (input * 380141568u)) * 461845907u);
                value10 = (U64(((U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value9 = U32(((value10 >> (32ull & 63)) ^ value10));
                input = value2 & (value9 >> 7);
                value10 = load<U64>((value5 + input), 0u);
                value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value10) {
                    do {
                        value3 = value3 + 8u;
                        input = (value3 + input) & value2;
                        value10 = load<U64>((value5 + input), 0u);
                        value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide0 = value10;
                    } while (!wide0);
                }
                input = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + input) & value2;
                value3 = value9 & 127u;
                store<U8>((value5 + input), 0u, value3);
                store<U8>((((value2 & 7u) + ((input - 8u) & value2)) + value5), 1u, value3);
                input = load<U32>(5215216u, 0) + (input * 928u);
                store<U16>(input, 0, U32(load<U16>(value1, 0)));
                value2 = value1 + 8u;
                recordwriters432((input + 8u), value2);
                store<F32>(input, 284, load<F32>(value1, 284));
                store<U32>((recordwriters367((input + 288u), (value1 + 288u))), 0u, 4428252u);
                store<U16>(input, 916, U32(load<U16>(value1, 916)));
                store<U64>(input, 920, load<U64>(value1, 920));
                indirect538(value2);
            }
            ++value4;
            word0 = value4;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2298
void owners2298(U32 arg1, U32 arg2) {
    U32 value2 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0;
    U32 allocatedblock3;
    const U32 allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    const U32 allocatedblock2 = allocblock(64u);
    store<U32>(allocatedblock, 24, allocatedblock2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(allocatedblock2, 0, 84u);
    store<U8>(allocatedblock2, 1, U32(load<U8>(arg2, 0)));
    store<U32>(allocatedblock, 16, 2u);
    value9 = load<U32>(arg1, 1420);
    store<U32>(arg1, 1420, (value9 + 1u));
    arg2 = load<U32>((arg1 + 1412u), 0u);
    word0 = arg2;
    value10 = load<U32>(arg1, 1408);
    value6 = value10 + 1u;
    if (word0 < value6) {
        value2 = arg2 ? (arg2 << 1) : 4u;
        do {
            arg2 = value2;
            value2 = arg2 << 1;
        } while (arg2 < value6);
        value7 = load<U32>((arg1 + 1416u), 0u);
        allocatedblock3 = allocblock((arg2 << 4));
        value11 = load<U32>(arg1, 1408);
        if (value11) {
            do {
                value2 = value4 << 4;
                value5 = allocatedblock3 + value2;
                value2 = value2 + value7;
                store<U32>(value5, 0, load<U32>(value2, 0));
                store<U32>(value5, 4, load<U32>(value2, 4));
                store<U32>(value5, 8, load<U32>(value2, 8));
                store<U64>(value2, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(value2, 12)));
                ++value4;
                word0 = value4;
            } while (word0 != value11);
        }
        freeblock(value7);
        store<U32>(arg1, 1416, allocatedblock3);
        store<U32>(arg1, 1412, arg2);
    }
    arg2 = (load<U32>((arg1 + 1416u), 0u)) + (value10 << 4);
    store<U32>(arg2, 4, (allocatedblock + 12u));
    store<U32>(arg2, 0, value9);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, allocatedblock);
    store<U32>(arg1, 1408, value6);
}

// 原函式 2304
void owners2304(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 copydest;
    U32 copydest2;
    U64 value12 = 0, wide0;
    value7 = stackptr + 4294967232u;
    stackptr = value7;
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    if (load<U8>(word0, 0)) {
        store<U8>(value3, 0, 0u);
        word0 = load<U32>(arg1, 4);
        store<U64>(word0, 0, load<U64>(arg2, 0));
        goto done2;
    }
    store<U8>(load<U32>(arg1, 8), 0u, 1u);
    value9 = load<U32>(arg2, 0);
    value10 = load<U32>(arg2, 4);
    value8 = value9 + value10;
    value2 = value8;
    word0 = value2;
    if (!value10) goto done8;
    value3 = value9;
    do {
        value5 = load<U8>(value3, 0);
        if (value5 != 48u) goto done9;
        ++value3;
        word0 = value3;
    } while (word0 != value8);
    value2 = value8;
    goto done8;
done9:;
    value2 = value8;
    if (value2 == value3) goto done8;
    if (!(((value5 - 48u) & 255u) < 10u)) {
        value2 = value3;
    done8:;
        if (value2 == value9) goto done5;
        goto done6;
    }
    value4 = 10u;
    do {
        value6 = U32(load<U8>(value3, 0)) - 48u;
        word0 = value6;
        if ((word0 & 255u) >= 10u) {
            value6 = load<U32>(((value7 + 16u) + (value4 << 2)), 0u);
            goto done12;
        }
        --value4;
        store<U32>(((value7 + 16u) + (value4 << 2)), 0u, value6);
        ++value3;
        word0 = value3;
        if (word0 == value8) goto done12;
    } while (value4);
done12:;
    if (S32(value4) > 7) goto done14;
    value2 = value4 + 1u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 10u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 2u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 100u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 3u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 1000u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 4u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 10000u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 5u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 100000u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 6u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 1000000u) + value6;
    if (value2 == 8u) goto done14;
    value2 = value4 + 7u;
    value6 = ((load<U32>(((value7 + 16u) + (value2 << 2)), 0u)) * 10000000u) + value6;
    if (value2 == 8u) goto done14;
    value6 = ((load<U32>(((value4 << 2) + value7), 48u)) * 100000000u) + value6;
done14:;
    wide0 = load<U32>(value7, 52);
    value12 = wide0 * U64(load<U32>((((0u - value4) << 2) + 4610164u), 0u));
    value5 = U32(value12);
    value2 = value3 - U32((U32((value12 >> (32ull & 63)))) != 0u);
    if (value8 != value2) {
        if (((U32(load<U8>(value2, 0)) - 48u) & 255u) < 10u) goto done5;
    }
    if (value5 > (value6 ^ 4294967295u)) goto done5;
    value6 = value5 + value6;
done6:;
    store<U32>(arg2, 0, value2);
    value9 = value2 - value9;
    value3 = value10 - value9;
    if (value9 == value10) {
        value9 = load<U32>(arg1, 12);
        if (value6 >= load<U32>(value9, 4)) goto done4;
        value10 = load<U32>(value9, 0) + (value6 << 4);
        value5 = load<U32>(arg1, 16);
        arg1 = load<U32>(value5, 4);
        word0 = arg1;
        value2 = load<U32>(value5, 0);
        value8 = value2 + 1u;
        if (word0 >= value8) {
            arg2 = load<U32>(value5, 8);
            goto done17;
        }
        arg2 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg2;
            arg2 = arg1 << 1;
        } while (arg1 < value8);
        value9 = load<U32>(value5, 8);
        arg2 = allocblock((arg1 << 4));
        value3 = copymemory(arg2, value9, (value2 << 4));
        freeblock(value9);
        store<U32>(value5, 8, value3);
        store<U32>(value5, 4, arg1);
    done17:;
        arg1 = arg2 + (value2 << 4);
        store<U64>(arg1, 0, load<U64>(value10, 0));
        store<U64>(arg1, 8, load<U64>(value10, 8));
        store<U32>(value5, 0, value8);
        goto done2;
    }
    if (U32(load<U8>(value2, 0)) != 45u) goto done4;
    value10 = value2 + 1u;
    store<U32>(arg2, 0, value10);
    value9 = value3 - 1u;
    if (value9) {
        value3 = value10;
        do {
            value2 = load<U8>(value3, 0);
            if (value2 != 48u) goto done23;
            ++value3;
            word0 = value3;
        } while (word0 != value8);
        value3 = value8;
        goto done22;
    }
    value3 = load<U32>(arg1, 12);
    word1 = value3;
    if (value6 >= load<U32>(word1, 4)) goto done2;
    do {
        value5 = load<U32>(value3, 0) + (value6 << 4);
        value4 = load<U32>(arg1, 16);
        arg2 = load<U32>(value4, 4);
        word0 = arg2;
        value10 = load<U32>(value4, 0);
        value2 = value10 + 1u;
        if (word0 >= value2) {
            arg2 = load<U32>(value4, 8);
            goto done27;
        }
        arg2 = arg2 ? (arg2 << 1) : 4u;
        do {
            value3 = arg2;
            arg2 = value3 << 1;
        } while (value2 > value3);
        value8 = load<U32>(value4, 8);
        arg2 = allocblock((value3 << 4));
        copydest = copymemory(arg2, value8, (value10 << 4));
        freeblock(value8);
        store<U32>(value4, 8, copydest);
        store<U32>(value4, 4, value3);
    done27:;
        arg2 = arg2 + (value10 << 4);
        store<U64>(arg2, 0, load<U64>(value5, 0));
        store<U64>(arg2, 8, load<U64>(value5, 8));
        store<U32>(value4, 0, value2);
        ++value6;
        word0 = value6;
        value3 = load<U32>(arg1, 12);
        word1 = value3;
    } while (word0 < load<U32>(word1, 4));
    goto done2;
done23:;
    if (value3 == value8) {
        value3 = value8;
        goto done22;
    }
    if (!(((value2 - 48u) & 255u) < 10u)) {
    done22:;
        word0 = 0u;
        if (value3 != value10) goto done20;
        value3 = value9;
        goto done4;
    }
    value4 = 10u;
    do {
        value2 = U32(load<U8>(value3, 0)) - 48u;
        if ((value2 & 255u) >= 10u) {
            value2 = load<U32>(((value7 + 16u) + (value4 << 2)), 0u);
            goto done32;
        }
        --value4;
        store<U32>(((value7 + 16u) + (value4 << 2)), 0u, value2);
        ++value3;
        word0 = value3;
        if (word0 == value8) goto done32;
    } while (value4);
done32:;
    if (S32(value4) > 7) goto done34;
    value5 = value4 + 1u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 10u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 2u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 100u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 3u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 1000u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 4u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 10000u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 5u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 100000u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 6u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 1000000u) + value2;
    if (value5 == 8u) goto done34;
    value5 = value4 + 7u;
    value2 = ((load<U32>(((value7 + 16u) + (value5 << 2)), 0u)) * 10000000u) + value2;
    if (value5 == 8u) goto done34;
    value2 = ((load<U32>(((value4 << 2) + value7), 48u)) * 100000000u) + value2;
done34:;
    wide0 = load<U32>(value7, 52);
    value12 = wide0 * U64(load<U32>((((0u - value4) << 2) + 4610164u), 0u));
    value5 = U32(value12);
    value3 = value3 - U32((U32((value12 >> (32ull & 63)))) != 0u);
    word1 = value3;
    if (value8 != word1) {
        if (((U32(load<U8>(value3, 0)) - 48u) & 255u) < 10u) goto done36;
        if (value5 > (value2 ^ 4294967295u)) goto done36;
        goto done35;
    }
    if (value5 <= (value2 ^ 4294967295u)) goto done35;
    value3 = value9;
    goto done4;
done36:;
    do {
        if (((U32(load<U8>(value3, 0)) - 48u) & 255u) > 9u) {
            value3 = value9;
            goto done4;
        }
        ++value3;
        word0 = value3;
    } while (word0 != value8);
    value3 = value9;
    goto done4;
done35:;
    word0 = value2 + value5;
done20:;
    value4 = word0;
    store<U32>(arg2, 0, value3);
    value8 = value3 - value10;
    value3 = value9 - value8;
    store<U32>(arg2, 4, value3);
    if (value8 != value9) goto done4;
    if (value4 < value6) goto done2;
    do {
        arg2 = load<U32>(arg1, 12);
        if (load<U32>(arg2, 4) > value6) {
            value5 = load<U32>(arg2, 0) + (value6 << 4);
            value11 = load<U32>(arg1, 16);
            arg2 = load<U32>(value11, 4);
            word0 = arg2;
            value10 = load<U32>(value11, 0);
            value2 = value10 + 1u;
            if (word0 >= value2) {
                arg2 = load<U32>(value11, 8);
                goto done42;
            }
            arg2 = arg2 ? (arg2 << 1) : 4u;
            do {
                value3 = arg2;
                arg2 = value3 << 1;
            } while (value2 > value3);
            value8 = load<U32>(value11, 8);
            arg2 = allocblock((value3 << 4));
            copydest2 = copymemory(arg2, value8, (value10 << 4));
            freeblock(value8);
            store<U32>(value11, 8, copydest2);
            store<U32>(value11, 4, value3);
        done42:;
            arg2 = arg2 + (value10 << 4);
            store<U64>(arg2, 0, load<U64>(value5, 0));
            store<U64>(arg2, 8, load<U64>(value5, 8));
            store<U32>(value11, 0, value2);
        }
        ++value6;
        word0 = value6;
    } while (word0 <= value4);
    goto done2;
done5:;
    value3 = value10;
done4:;
    word0 = load<U32>(arg1, 20);
    value12 = load<U64>(word0, 0);
    store<U32>(value7, 4, load<U32>(arg2, 0));
    store<U32>(value7, 0, value3);
    store<U64>(value7, 8, U64(__builtin_rotateleft64(value12, 32ull)));
    recordwriters381(376310u, value7);
done2:;
    clientmem::popframe(value7, 64);
}

// 原函式 2315
void owners2315(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(880);
    owners1595((frame + 440u), arg2, 6275308u);
    if (load<U8>(6275724u, 0)) {
        arg2 = load<U32>(6275716u, 0);
        goto done2;
    }
    owners471((frame + 872u), 6275308u, 0u);
    if (!load<U8>(6275724u, 0)) goto done4;
    arg2 = load<U32>(6275716u, 0);
    if (!arg2) goto done4;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done4;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done4:;
    arg2 = load<U32>(frame, 872);
    store<U32>(6275716u, 0, arg2);
    store<U8>(6275724u, 0, 1u);
    store<U16>(6275720u, 0, U32(load<U16>(frame, 876)));
done2:;
    value7 = load<F32>((arg2 + 64u), 0u);
    value8 = load<F32>(arg2, 60);
    if (load<U8>(frame, 856)) {
        arg2 = load<U32>(frame, 848);
        goto done5;
    }
    owners471((frame + 872u), (frame + 440u), 0u);
    if (!load<U8>(frame, 856)) goto done7;
    arg2 = load<U32>(frame, 848);
    if (!arg2) goto done7;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done7;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done7:;
    store<U16>(frame, 852, U32(load<U16>(frame, 876)));
    arg2 = load<U32>(frame, 872);
    store<U32>(frame, 848, arg2);
    store<U8>(frame, 856, 1u);
done5:;
    value9 = load<F32>((arg2 + 64u), 0u);
    value10 = load<F32>(arg2, 60);
    store<U64>(frame, 268, 274877906944ull);
    store<U32>(frame, 264, (frame + 8u));
    arg2 = browserhooks502((frame + 264u), (frame + 696u));
    store<U64>(frame, 312, 274877906944ull);
    value4 = frame + 308u;
    store<U32>(value4, 0, (frame + 276u));
    value4 = browserhooks501(value4, (frame + 740u));
    store<U64>(frame, 388, 137438953472ull);
    value5 = frame + 384u;
    store<U32>(value5, 0, (frame + 320u));
    value5 = browserhooks500(value5, (frame + 816u));
    store<U8>(frame, 424, 0u);
    store<U32>(frame, 411, load<U32>(frame, 843));
    store<U64>(frame, 404, load<U64>(frame, 836));
    store<U8>(frame, 416, 0u);
    store<U64>(frame, 396, load<U64>(frame, 828));
    if (load<U8>(frame, 856)) {
        store<U16>(frame, 420, U32(load<U16>(frame, 852)));
        store<U32>(frame, 416, load<U32>(frame, 848));
        store<U32>(frame, 848, 0u);
        store<U8>(frame, 424, 1u);
    }
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 428, 0u);
    if (load<U8>(frame, 864)) {
        store<U32>(frame, 428, load<U32>(frame, 860));
        store<U32>(frame, 860, 4294967295u);
        store<U8>(frame, 432, 1u);
    }
    store<F32>(arg1, 0, (((value10 / value8) + (value9 / value7)) * 0.5f));
    store<U64>(arg1, 264, 274877906944ull);
    value3 = arg1 + 260u;
    store<U32>(value3, 0, (arg1 + 4u));
    word0 = browserhooks502(value3, arg2);
    store<U64>(arg1, 308, 274877906944ull);
    value3 = arg1 + 304u;
    store<U32>(value3, 0, (arg1 + 272u));
    word0 = browserhooks501(value3, value4);
    store<U64>(arg1, 384, 137438953472ull);
    value3 = arg1 + 380u;
    store<U32>(value3, 0, (arg1 + 316u));
    word0 = browserhooks500(value3, value5);
    store<U32>(arg1, 407, load<U32>(frame, 411));
    store<U64>(arg1, 400, load<U64>(frame, 404));
    store<U64>(arg1, 392, load<U64>(frame, 396));
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 412, 0u);
    value3 = load<U8>(frame, 424);
    if (value3) {
        value6 = load<U32>(frame, 416);
        store<U32>(frame, 416, 0u);
        store<U32>(arg1, 412, value6);
        value6 = U32(load<U16>(frame, 420));
        store<U8>(arg1, 420, 1u);
        store<U16>(arg1, 416, value6);
    }
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 424, 0u);
    if (load<U8>(frame, 432)) {
        store<U32>(arg1, 424, load<U32>(frame, 428));
        store<U32>(frame, 428, 4294967295u);
        store<U8>(arg1, 428, 1u);
    }
    if (!value3) goto done12;
    arg1 = load<U32>(frame, 416);
    if (!arg1) goto done12;
    value3 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (value3 - 1u));
    if (value3 != 1u) goto done12;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done12:;
    if (!(U32(load<U8>(frame, 392)) & 1u)) goto done13;
    arg1 = load<U32>(value5, 0);
    if (!arg1) goto done13;
    freeblock(arg1);
done13:;
    if (!(U32(load<U8>(frame, 316)) & 1u)) goto done14;
    arg1 = load<U32>(value4, 0);
    if (!arg1) goto done14;
    freeblock(arg1);
done14:;
    if (!(U32(load<U8>(frame, 272)) & 1u)) goto done15;
    arg1 = load<U32>(arg2, 0);
    if (!arg1) goto done15;
    freeblock(arg1);
done15:;
    if (!load<U8>(frame, 864)) goto done16;
    arg1 = load<U32>(frame, 860);
    if (arg1 == 4294967295u) goto done16;
    releasepathid(arg1);
    store<U32>(frame, 860, 4294967295u);
done16:;
    if (!load<U8>(frame, 856)) goto done17;
    arg1 = load<U32>(frame, 848);
    if (!arg1) goto done17;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done17;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done17:;
    if (!(U32(load<U8>(frame, 824)) & 1u)) goto done18;
    arg1 = load<U32>(frame, 816);
    if (!arg1) goto done18;
    freeblock(arg1);
done18:;
    if (!(U32(load<U8>(frame, 748)) & 1u)) goto done19;
    arg1 = load<U32>(frame, 740);
    if (!arg1) goto done19;
    freeblock(arg1);
done19:;
    if (!(U32(load<U8>(frame, 704)) & 1u)) goto done20;
    arg1 = load<U32>(frame, 696);
    if (!arg1) goto done20;
    freeblock(arg1);
done20:;
    clientmem::popframe(frame, 880);
}

// 原函式 2316
void rehashslices(U32 base, U32 mask) {
    U32 hash = 0, left = 0, tail = 0, i = 0, oldmask = 0, previous = 0;
    U32 allocatedblock;
    U32 src = 0, current = 0, data = 0, part;
    U64 key = 0, found;
    oldmask = load<U32>(base, 12);
    data = load<U32>(base, 4);
    previous = load<U32>(base, 0);
    hash = (mask + 12u) & ~3u;
    allocatedblock = newblock((hash + (mask * 12u)));
    store<U32>(base, 0, allocatedblock);
    store<U32>(base, 4, (hash + allocatedblock));
    store<U8>(((fillmemory(allocatedblock, flatset::empty, (mask + 8u))) + mask), 0u, flatset::sentinel);
    store<U32>(base, 12, mask);
    store<U32>(base, 20, U32(U32(U32(mask == 7u) ? 6u : (mask - (mask >> 3))) - load<U32>(base, 8)));
    if (!oldmask) goto finish;
scan:;
    if (!(S32(U32(load<S8>((i + previous), 0u))) >= 0)) goto next;
    src = data + (i * 12u);
    // 鍵的低半部是位址，高半部是長度。mask 改作資料游標。
    key = load<U64>(src, 0);
    mask = U32(key);
    left = U32((key >> 32));
    if (left < 4u) {
        hash = left;
        tail = hash;
        part = tail;
        goto remaining;
    }
    tail = left - 4u;
    if (tail & 4u) {
        hash = left;
        goto pairs;
    }
    hash = load<U32>(mask, 0) * flatset::mixer;
    hash = (((hash >> 24) ^ hash) * flatset::mixer) ^ (left * flatset::mixer);
    mask = mask + 4u;
    left = tail;
pairs:;
    if (tail < 4u) goto remaining;
    do {
        tail = load<U32>(mask, 4) * flatset::mixer;
        part = ((tail >> 24) ^ tail) * flatset::mixer;
        tail = load<U32>(mask, 0) * flatset::mixer;
        hash = part ^ (((((tail >> 24) ^ tail) * flatset::mixer) ^ (hash * flatset::mixer)) * flatset::mixer);
        mask = mask + 8u;
        left = left - 8u;
        tail = left;
        part = tail;
    } while (left > 3u);
remaining:;
    switch ((tail - 1u)) {
        case 0: goto one;
        case 1: goto two;
        case 2: goto three;
        default: goto mixed;
    }
three:;
    hash = (U32(load<U8>(mask, 2)) << 16) ^ hash;
two:;
    hash = (U32(load<U8>(mask, 1)) << 8) ^ hash;
one:;
    hash = (hash ^ U32(load<U8>(mask, 0))) * flatset::mixer;
mixed:;
    // tail 改指向控制區，mask 為探測位置，left 為步長。
    tail = load<U32>(base, 0);
    current = load<U32>(base, 12);
    hash = flatset::finishhash(hash);
    mask = current & (hash >> 7);
    key = load<U64>((tail + mask), 0u);
    key = (key & (~key << 7)) & flatset::highs;
    if (!key) {
        left = 0u;
        do {
            left = left + 8u;
            mask = (left + mask) & current;
            key = load<U64>((tail + mask), 0u);
            key = (key & (~key << 7)) & flatset::highs;
            found = key;
        } while (!found);
    }
    mask = ((flatset::firstlane(key)) + mask) & current;
    flatset::mark(base, tail, mask, hash & 127u);
    // 記錄只借用片段；原位址、長度及附加欄位都保留。
    mask = load<U32>(base, 4) + (mask * 12u);
    slotmaps::copyslice(mask, src);
next:;
    ++i;
    part = i;
    if (part != oldmask) goto scan;
    freeblock(previous);
finish:;
}

// 原函式 2319
void rehashwordtriples(U32 base, U32 mask) {
    flatset::rehash<flatset::layout::triple>(base, mask);
}

// 原函式 2322
U32 owners2322(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 frame = 0, value8 = 0, value9 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 allocatedblock;
    U32 value13 = 0, word0, word1, word2;
    F64 time_ms;
    frame = clientmem::pushframe(16);
    value1 = load<U8>(clientmem::worldactive, 0);
    word2 = value1;
    if (!(load<U32>((word2 ? clientmem::worldbase : 0u), 584u))) goto done2;
    word0 = load<U32>((value1 ? clientmem::worldbase : 0u), 592u);
    value1 = load<U32>(word0, 0);
    word0 = value1;
    if (!word0) goto done2;
    value1 = load<U32>(value1, 12);
    word0 = value1;
    if (!word0) goto done2;
    word0 = load<U32>(value1, 64);
    if (!load<U8>(word0, 12)) goto done2;
    if (load<U8>(input, 80)) goto done2;
    value2 = load<U32>(value1, 96);
    if (!load<U8>(value2, 16)) goto done2;
    value1 = U32(load<U8>(value2, 15));
    value4 = U32(load<U8>(value2, 14));
    if (!recordwriters2321(input)) goto done2;
    if (load<U8>(input, 80)) {
        store<U8>(input, 80, 0u);
    }
    value2 = input + 64u;
    store<U64>(value2, 0, 0ull);
    store<U64>(value2, 8, 0ull);
    time_ms = clockms();
    store<U8>(input, 80, 1u);
    store<F64>(input, 72, time_ms);
    store<U8>(input, 65, value1);
    store<U8>(input, 64, value4);
    value5 = load<U32>(input, 60);
    store<U32>(input, 68, value5);
    input = 0u;
    value8 = U32(load<U8>(clientmem::worldactive, 0));
    value3 = newblock(28u);
    store<U32>(value3, 12, 0u);
    store<U32>(value3, 0, 4429636u);
    store<U64>(value3, 4, 0ull);
    value2 = allocblock(64u);
    store<U32>(value3, 24, value2);
    store<U32>(value3, 20, 64u);
    store<U8>(value2, 0, 29u);
    store<U32>(value3, 16, 1u);
    store<U8>(value2, 1, value4);
    store<U32>(value3, 16, 2u);
    do {
        value4 = input;
        value6 = value1 > 127u;
        store<U8>((value4 + (frame + 8u)), 0u, ((value1 & 127u) | (value6 << 7)));
        ++input;
        value1 = value1 >> 7;
    } while (value6);
    value6 = value4 + 3u;
    if (value4 < 62u) {
        value1 = value2;
        goto done5;
    }
    value1 = 128u;
    do {
        value4 = value1;
        value1 = value4 << 1;
    } while (value4 < value6);
    value1 = allocblock(value4);
    store<U16>(value1, 0, U32(load<U16>(value2, 0)));
    freeblock(value2);
    store<U32>(value3, 24, value1);
    store<U32>(value3, 20, value4);
done5:;
    word0 = copymemory((value1 + 2u), (frame + 8u), input);
    store<U32>(value3, 16, value6);
    value1 = 0u;
    do {
        input = value5 > 127u;
        store<U8>(((frame + 8u) + value1), 0u, ((value5 & 127u) | (input << 7)));
        ++value1;
        value5 = value5 >> 7;
    } while (input);
    if (load<U32>(value3, 12)) {
        store<U32>(value3, 12, 0u);
    }
    input = load<U32>(value3, 20);
    word0 = input;
    value4 = value1 + value6;
    word1 = value4;
    if (word0 >= word1) {
        input = load<U32>(value3, 24);
        goto done10;
    }
    input = input ? (input << 1) : 64u;
    do {
        value2 = input;
        input = value2 << 1;
    } while (value2 < value4);
    value5 = load<U32>(value3, 24);
    input = allocblock(value2);
    copydest = copymemory(input, value5, value6);
    freeblock(value5);
    store<U32>(value3, 24, copydest);
    store<U32>(value3, 20, value2);
done10:;
    word0 = copymemory((input + value6), (frame + 8u), value1);
    store<U32>(value3, 16, value4);
    value5 = 1u;
    value2 = (value8 & 1u) ? clientmem::worldbase : 0u;
    value11 = load<U32>(value2, 1428);
    store<U32>(value2, 1428, (value11 + 1u));
    input = load<U32>(value2, 1420);
    word0 = input;
    value12 = load<U32>(value2, 1416);
    value9 = value12 + 1u;
    if (word0 < value9) {
        value1 = input ? (input << 1) : 4u;
        do {
            input = value1;
            value1 = input << 1;
        } while (input < value9);
        value4 = 0u;
        value13 = (value8 & 1u) ? clientmem::worldbase : 0u;
        value8 = load<U32>(value13, 1424);
        allocatedblock = allocblock((input << 4));
        if (load<U32>(value2, 1416)) {
            do {
                value1 = value4 << 4;
                value6 = allocatedblock + value1;
                value1 = value1 + value8;
                store<U32>(value6, 0, load<U32>(value1, 0));
                store<U32>(value6, 4, load<U32>(value1, 4));
                store<U32>(value6, 8, load<U32>(value1, 8));
                store<U64>(value1, 4, 0ull);
                store<U8>(value6, 12, U32(load<U8>(value1, 12)));
                indirect534(value1);
                ++value4;
                word0 = value4;
            } while (word0 < load<U32>(value2, 1416));
        }
        freeblock(value8);
        store<U32>(value2, 1420, input);
        store<U32>(value13, 1424, allocatedblock);
    }
    input = load<U32>(value2, 1424) + (value12 << 4);
    store<U32>(input, 4, (value3 + 12u));
    store<U32>(input, 0, value11);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value3);
    store<U32>(value2, 1416, value9);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 2331
void owners2331(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 allocatedblock;
    U32 value8 = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value3 = load<U32>(value4, 0);
    if (load<U32>(arg1, 0) != value4) {
        value8 = load<U8>(value4, 4);
        if (!value8) goto done6;
        value2 = load<U32>(((value8 << 2) + value3), 244u);
        value6 = load<U8>(value2, 6);
        if (value6 > 14u) goto done6;
        value5 = load<U32>(arg2, 4);
        word0 = value5;
        value5 = ((15u - value6) & 255u) >> (U32(S32(value5) < 15) & 31);
        value5 = U32(value5 > 1u) ? value5 : 1u;
        if (U32(S32(word0) < S32(value5)) & U32((value5 + value6) > 14u)) goto done6;
        indirect2333(value2, value5, value4);
        arg1 = load<U32>(arg2, 4) - value5;
        store<U32>(arg2, 4, arg1);
        if (S32(arg1) >= 0) goto done2;
        word0 = (arg1 + U32(load<U8>(value2, 6))) + 1u;
        goto done3;
    done6:;
        value9 = load<U8>(value3, 6);
        if (value8 >= value9) goto done7;
        value2 = load<U32>(((value8 << 2) + value3), 252u);
        value5 = load<U8>(value2, 6);
        if (value5 > 14u) goto done7;
        value6 = load<U32>(arg2, 4);
        word0 = value6;
        value6 = ((15u - value5) & 255u) >> (U32(S32(value6) > 0) & 31);
        value6 = U32(value6 > 1u) ? value6 : 1u;
        if (U32(S32(word0) > S32((U32(load<U8>(value4, 6)) - value6))) & U32((value5 + value6) > 14u)) goto done7;
        indirect2332(value4, value6, value2);
        arg1 = load<U32>(arg2, 4);
        word0 = arg1;
        word1 = load<U32>(arg2, 0);
        value3 = load<U8>(word1, 6);
        if (S32(word0) <= S32(value3)) goto done2;
        word0 = arg1 + (value3 ^ 4294967295u);
        goto done3;
    done7:;
        if (value9 != 15u) goto done4;
        store<U32>(frame, 12, value8);
        store<U32>(frame, 8, value3);
        owners2331(arg1, (frame + 8u));
        goto done4;
    }
    allocatedblock = newblock(312u);
    store<U32>(allocatedblock, 248, value4);
    store<U32>(allocatedblock, 4, 0u);
    store<U32>(allocatedblock, 0, value3);
    store<U32>(value4, 0, allocatedblock);
    store<U8>(value4, 4, 0u);
    store<U32>(arg1, 0, allocatedblock);
    value3 = allocatedblock;
done4:;
    value4 = load<U32>(arg2, 0);
    if (load<U8>(value4, 7)) {
        value2 = newblock(248u);
        store<U32>(value2, 4, 251658240u);
        store<U32>(value2, 0, value3);
        indirect2330(value4, load<U32>(arg2, 4), value2);
        word0 = load<U32>(arg1, 4);
        if (word0 != load<U32>(arg2, 0)) goto done8;
        store<U32>(arg1, 4, value2);
        goto done8;
    }
    value2 = newblock(312u);
    store<U32>(value2, 4, 0u);
    store<U32>(value2, 0, value3);
    indirect2330(value4, load<U32>(arg2, 4), value2);
done8:;
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg2, 0);
    value3 = load<U8>(word1, 6);
    if (S32(word0) <= S32(value3)) goto done2;
    word0 = arg1 + (value3 ^ 4294967295u);
done3:;
    arg1 = word0;
    store<U32>(arg2, 0, value2);
    store<U32>(arg2, 4, arg1);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2336
U32 owners2336(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0;
    U64 value24 = 0, value25 = 0, value26 = 0;
    frame = clientmem::pushframe(4016);
    recordwriters781((frame + 8u), input);
    store<U16>(frame, 1008, U32(load<U16>(frame, 8)));
    store<U16>(frame, 1032, U32(load<U16>(frame, 32)));
    value4 = recordwriters367((frame + 1040u), (frame + 40u));
    store<U32>(value4, 0, 4428252u);
    store<U64>((frame + 1680u), 0u, load<U64>(frame, 680));
    store<U64>((frame + 1688u), 0u, load<U64>(frame, 688));
    store<U32>((frame + 1696u), 0u, load<U32>(frame, 696));
    store<U16>(frame, 1668, U32(load<U16>(frame, 668)));
    store<U64>(frame, 1672, load<U64>(frame, 672));
    store<U8>(frame, 1700, U32(load<U8>(frame, 700)));
    value2 = load<U32>(frame, 704);
    store<U32>(frame, 1704, value2);
    value3 = load<U32>(frame, 712);
    store<U32>(frame, 1712, value3);
    input = load<U32>(frame, 708);
    store<U32>(frame, 1708, input);
    value5 = frame + 1704u;
    if (value3) {
        store<U32>(value3, 4, value5);
        input = load<U32>(frame, 1708);
    }
    if (input) {
        store<U32>(input, 8, value5);
    }
    input = frame + 1672u;
    if (!value2) goto done4;
    value3 = frame + 704u;
    if (value3 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value5);
    }
    if (load<U32>(value2, 8) != value3) goto done4;
    store<U32>(value2, 8, value5);
done4:;
    store<U64>((frame + 1724u), 0u, load<U64>(frame, 724));
    store<U8>((frame + 1732u), 0u, U32(load<U8>(frame, 732)));
    value2 = load<U32>(frame, 744);
    store<U32>(frame, 744, 0u);
    store<U32>((frame + 1744u), 0u, value2);
    store<U64>((frame + 1756u), 0u, load<U64>(frame, 756));
    store<U32>(frame, 712, 0u);
    store<U64>(frame, 704, 0ull);
    store<U64>(frame, 1716, load<U64>(frame, 716));
    value24 = load<U64>(frame, 736);
    store<U64>(frame, 736, 0ull);
    store<U64>(frame, 1736, value24);
    store<U64>(frame, 1748, load<U64>(frame, 748));
    store<U32>((frame + 1772u), 0u, load<U32>(frame, 772));
    store<U64>(frame, 1764, load<U64>(frame, 764));
    store<U8>((frame + 1792u), 0u, U32(load<U8>(frame, 792)));
    store<U64>((frame + 1784u), 0u, load<U64>(frame, 784));
    store<U64>(frame, 1776, load<U64>(frame, 776));
    store<U32>((frame + 1804u), 0u, load<U32>(frame, 804));
    store<U64>(frame, 1796, load<U64>(frame, 796));
    store<U32>(frame, 804, 0u);
    store<U64>(frame, 796, 0ull);
    store<U64>((frame + 1816u), 0u, load<U64>(frame, 816));
    store<U64>(frame, 1808, load<U64>(frame, 808));
    store<F32>(frame, 1824, load<F32>(frame, 824));
    store<U8>((frame + 1844u), 0u, U32(load<U8>(frame, 844)));
    store<U64>((frame + 1836u), 0u, load<U64>(frame, 836));
    store<U64>(frame, 1828, load<U64>(frame, 828));
    store<U32>((frame + 1856u), 0u, load<U32>(frame, 856));
    store<U64>(frame, 1848, load<U64>(frame, 848));
    store<U32>(frame, 856, 0u);
    store<U64>(frame, 848, 0ull);
    store<U64>((frame + 1868u), 0u, load<U64>(frame, 868));
    store<U64>(frame, 1860, load<U64>(frame, 860));
    store<F32>(frame, 1876, load<F32>(frame, 876));
    value2 = load<U32>(frame, 880);
    store<U32>(frame, 880, 0u);
    store<U32>(frame, 1880, value2);
    store<U64>((frame + 1905u), 0u, load<U64>(frame, 905));
    store<U64>((frame + 1900u), 0u, load<U64>(frame, 900));
    store<U64>((frame + 1892u), 0u, load<U64>(frame, 892));
    store<U64>(frame, 1884, load<U64>(frame, 884));
    store<U32>(frame, 1916, load<U32>(frame, 916));
    store<U32>(frame, 1920, load<U32>(frame, 920));
    store<U32>(frame, 916, 0u);
    store<U32>(frame, 920, 0u);
    value2 = load<U32>(frame, 924);
    store<U32>(frame, 924, 0u);
    store<U32>(frame, 1924, value2);
    store<U16>((frame + 1944u), 0u, U32(load<U16>(frame, 944)));
    store<U64>((frame + 1936u), 0u, load<U64>(frame, 936));
    store<U64>(frame, 1928, load<U64>(frame, 928));
    store<U64>((frame + 1968u), 0u, load<U64>(frame, 968));
    store<U64>((frame + 1960u), 0u, load<U64>(frame, 960));
    store<U64>(frame, 1952, load<U64>(frame, 952));
    store<U16>(frame, 1976, U32(load<U16>(frame, 976)));
    store<U64>((frame + 1992u), 0u, load<U64>(frame, 992));
    store<U64>((frame + 1986u), 0u, load<U64>(frame, 986));
    store<U64>(frame, 1978, load<U64>(frame, 978));
    store<U16>(frame, 3016, U32(load<U16>(frame, 1008)));
    store<U16>(frame, 3040, U32(load<U16>(frame, 1032)));
    value18 = recordwriters367((frame + 3048u), value4);
    store<U32>(value18, 0, 4428252u);
    store<U16>(frame, 3676, U32(load<U16>(frame, 1668)));
    store<U64>((frame + 3688u), 0u, load<U64>(input, 8));
    store<U64>((frame + 3696u), 0u, load<U64>(input, 16));
    store<U32>((frame + 3704u), 0u, load<U32>(input, 24));
    value24 = load<U64>(input, 0);
    input = load<U32>(frame, 1708);
    store<U32>(frame, 3716, input);
    value4 = load<U32>(frame, 1712);
    store<U32>(frame, 3720, value4);
    value3 = load<U32>(frame, 1704);
    store<U32>(frame, 3712, value3);
    store<U8>(frame, 3708, U32(load<U8>(frame, 1700)));
    store<U64>(frame, 3680, value24);
    value2 = frame + 3712u;
    if (value4) {
        store<U32>(value4, 4, value2);
        input = load<U32>(frame, 3716);
    }
    if (input) {
        store<U32>(input, 8, value2);
    }
    input = frame + 3680u;
    value9 = frame + 1978u;
    value10 = frame + 1952u;
    value11 = frame + 1928u;
    value4 = frame + 1884u;
    value19 = frame + 1860u;
    value6 = frame + 1848u;
    value12 = frame + 1828u;
    value16 = frame + 1808u;
    value7 = frame + 1796u;
    value13 = frame + 1776u;
    value17 = frame + 1764u;
    value15 = frame + 1748u;
    value8 = frame + 1736u;
    value14 = frame + 1716u;
    if (!value3) goto done8;
    if (value5 == load<U32>(value3, 4)) {
        store<U32>(value3, 4, value2);
    }
    if (load<U32>(value3, 8) != value5) goto done8;
    store<U32>(value3, 8, value2);
done8:;
    store<U32>(frame, 1712, 0u);
    store<U64>(frame, 1704, 0ull);
    store<U64>((frame + 3732u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 3740u), 0u, U32(load<U8>(value14, 16)));
    store<U64>(frame, 3724, load<U64>(value14, 0));
    store<U32>((frame + 3752u), 0u, load<U32>(value8, 8));
    store<U64>(frame, 3744, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>((frame + 3764u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 3756, load<U64>(value15, 0));
    store<U32>((frame + 3780u), 0u, load<U32>(value17, 8));
    store<U64>(frame, 3772, load<U64>(value17, 0));
    store<U8>((frame + 3800u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 3792u), 0u, load<U64>(value13, 8));
    store<U64>(frame, 3784, load<U64>(value13, 0));
    store<U32>((frame + 3812u), 0u, load<U32>(value7, 8));
    store<U64>(frame, 3804, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 3824u), 0u, load<U64>(value16, 8));
    value24 = load<U64>(value16, 0);
    store<F32>(frame, 3832, load<F32>(frame, 1824));
    store<U64>(frame, 3816, value24);
    store<U64>((frame + 3844u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 3852u), 0u, U32(load<U8>(value12, 16)));
    store<U64>(frame, 3836, load<U64>(value12, 0));
    store<U32>((frame + 3864u), 0u, load<U32>(value6, 8));
    store<U64>(frame, 3856, load<U64>(value6, 0));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((frame + 3876u), 0u, load<U64>(value19, 8));
    value24 = load<U64>(value19, 0);
    store<F32>(frame, 3884, load<F32>(frame, 1876));
    store<U64>(frame, 3868, value24);
    value5 = load<U32>(frame, 1880);
    store<U32>(frame, 1880, 0u);
    store<U32>(frame, 3888, value5);
    store<U64>((frame + 3900u), 0u, load<U64>(value4, 8));
    store<U64>((frame + 3908u), 0u, load<U64>(value4, 16));
    store<U64>((frame + 3913u), 0u, load<U64>(value4, 21));
    store<U64>(frame, 3892, load<U64>(value4, 0));
    store<U32>(frame, 3924, load<U32>(frame, 1916));
    store<U32>(frame, 3928, load<U32>(frame, 1920));
    store<U32>(frame, 1916, 0u);
    store<U32>(frame, 1920, 0u);
    store<U32>(frame, 3932, load<U32>(frame, 1924));
    store<U32>(frame, 1924, 0u);
    store<U16>((frame + 3952u), 0u, U32(load<U16>(value11, 16)));
    store<U64>((frame + 3944u), 0u, load<U64>(value11, 8));
    store<U64>(frame, 3936, load<U64>(value11, 0));
    store<U64>((frame + 3976u), 0u, load<U64>(value10, 16));
    store<U64>((frame + 3968u), 0u, load<U64>(value10, 8));
    store<U64>(frame, 3960, load<U64>(value10, 0));
    store<U16>(frame, 3984, U32(load<U16>(frame, 1976)));
    store<U64>((frame + 4000u), 0u, load<U64>(value9, 14));
    store<U64>((frame + 3994u), 0u, load<U64>(value9, 8));
    store<U64>(frame, 3986, load<U64>(value9, 0));
    store<U32>(frame, 2008, 4553848u);
    store<U16>(frame, 2016, U32(load<U16>(frame, 3016)));
    value21 = frame + 2040u;
    store<U16>(value21, 0, U32(load<U16>(frame, 3040)));
    value22 = recordwriters367((frame + 2048u), value18);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 2676u), 0u, U32(load<U16>(frame, 3676)));
    value7 = load<U32>(input, 24);
    value24 = load<U64>(input, 16);
    value25 = load<U64>(input, 8);
    value26 = load<U64>(input, 0);
    input = load<U32>(frame, 3716);
    store<U32>((frame + 2716u), 0u, input);
    value6 = load<U32>(frame, 3720);
    store<U32>((frame + 2720u), 0u, value6);
    value5 = frame + 2712u;
    value3 = load<U32>(frame, 3712);
    store<U32>(value5, 0, value3);
    store<U8>((frame + 2708u), 0u, U32(load<U8>(frame, 3708)));
    value4 = frame + 2680u;
    store<U64>(value4, 0, value26);
    store<U64>((frame + 2688u), 0u, value25);
    store<U64>((frame + 2696u), 0u, value24);
    store<U32>((frame + 2704u), 0u, value7);
    if (value6) {
        store<U32>(value6, 4, value5);
        input = load<U32>(frame, 2716);
    }
    if (input) {
        store<U32>(input, 8, value5);
    }
    value23 = frame + 3040u;
    value9 = frame + 3986u;
    value10 = frame + 3960u;
    value11 = frame + 3936u;
    input = frame + 3892u;
    value16 = frame + 3868u;
    value6 = frame + 3856u;
    value12 = frame + 3836u;
    value17 = frame + 3816u;
    value7 = frame + 3804u;
    value13 = frame + 3784u;
    value15 = frame + 3772u;
    value18 = frame + 3756u;
    value8 = frame + 3744u;
    value14 = frame + 3724u;
    if (!value3) goto done12;
    if (value2 == load<U32>(value3, 4)) {
        store<U32>(value3, 4, value5);
    }
    if (load<U32>(value3, 8) != value2) goto done12;
    store<U32>(value3, 8, value5);
done12:;
    store<U32>(frame, 3720, 0u);
    store<U64>(frame, 3712, 0ull);
    value19 = frame + 2724u;
    store<U64>(value19, 0, load<U64>(value14, 0));
    store<U64>((frame + 2732u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 2740u), 0u, U32(load<U8>(value14, 16)));
    store<U32>((frame + 2752u), 0u, load<U32>(value8, 8));
    value3 = frame + 2744u;
    store<U64>(value3, 0, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>((frame + 2764u), 0u, load<U64>(value18, 8));
    value20 = frame + 2756u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U32>((frame + 2780u), 0u, load<U32>(value15, 8));
    value18 = frame + 2772u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U8>((frame + 2800u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 2792u), 0u, load<U64>(value13, 8));
    value14 = frame + 2784u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    store<U32>((frame + 2812u), 0u, load<U32>(value7, 8));
    value8 = frame + 2804u;
    store<U64>(value8, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value24 = load<U64>(value17, 8);
    value25 = load<U64>(value17, 0);
    store<F32>((frame + 2832u), 0u, load<F32>(frame, 3832));
    store<U64>((frame + 2824u), 0u, value24);
    value17 = frame + 2816u;
    store<U64>(value17, 0, value25);
    value13 = frame + 2836u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    store<U64>((frame + 2844u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 2852u), 0u, U32(load<U8>(value12, 16)));
    value7 = frame + 2856u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U32>((frame + 2864u), 0u, load<U32>(value6, 8));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value24 = load<U64>(value16, 8);
    value25 = load<U64>(value16, 0);
    store<F32>((frame + 2884u), 0u, load<F32>(frame, 3884));
    store<U64>((frame + 2876u), 0u, value24);
    value16 = frame + 2868u;
    store<U64>(value16, 0, value25);
    store<U32>((frame + 2888u), 0u, load<U32>(frame, 3888));
    store<U32>(frame, 3888, 0u);
    value6 = frame + 2892u;
    store<U64>(value6, 0, load<U64>(input, 0));
    store<U64>((frame + 2900u), 0u, load<U64>(input, 8));
    store<U64>((frame + 2908u), 0u, load<U64>(input, 16));
    store<U64>((frame + 2913u), 0u, load<U64>(input, 21));
    store<U32>((frame + 2924u), 0u, load<U32>(frame, 3924));
    store<U32>((frame + 2928u), 0u, load<U32>(frame, 3928));
    store<U32>((frame + 2932u), 0u, load<U32>(frame, 3932));
    store<U32>(frame, 3924, 0u);
    store<U32>(frame, 3928, 0u);
    store<U32>(frame, 3932, 0u);
    store<U16>((frame + 2952u), 0u, U32(load<U16>(value11, 16)));
    store<U64>((frame + 2944u), 0u, load<U64>(value11, 8));
    value12 = frame + 2936u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    store<U64>((frame + 2976u), 0u, load<U64>(value10, 16));
    store<U64>((frame + 2968u), 0u, load<U64>(value10, 8));
    value11 = frame + 2960u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U16>((frame + 2984u), 0u, U32(load<U16>(frame, 3984)));
    store<U64>((frame + 3000u), 0u, load<U64>(value9, 14));
    store<U64>((frame + 2994u), 0u, load<U64>(value9, 8));
    value10 = frame + 2986u;
    store<U64>(value10, 0, load<U64>(value9, 0));
    word0 = indirect384(value23);
    input = newblock(1008u);
    store<U32>(input, 0, 4553848u);
    store<U16>(input, 8, U32(load<U16>(frame, 2016)));
    store<U16>(input, 32, U32(load<U16>(frame, 2040)));
    store<U32>((recordwriters367((input + 40u), value22)), 0u, 4428252u);
    store<U16>(input, 668, U32(load<U16>(frame, 2676)));
    store<U64>(input, 672, load<U64>(value4, 0));
    store<U64>(input, 680, load<U64>(value4, 8));
    store<U64>(input, 688, load<U64>(value4, 16));
    store<U32>(input, 696, load<U32>(value4, 24));
    store<U8>(input, 700, U32(load<U8>(frame, 2708)));
    value4 = input + 704u;
    value2 = load<U32>(frame, 2712);
    store<U32>(value4, 0, value2);
    value15 = load<U32>(frame, 2720);
    store<U32>(input, 712, value15);
    value9 = load<U32>(frame, 2716);
    store<U32>(input, 708, value9);
    if (value15) {
        store<U32>(value15, 4, value4);
        value9 = load<U32>(input, 708);
    }
    if (value9) {
        store<U32>(value9, 8, value4);
    }
    value9 = frame + 32u;
    value15 = frame + 1032u;
    if (!value2) goto done16;
    if (value5 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value4);
    }
    if (load<U32>(value2, 8) != value5) goto done16;
    store<U32>(value2, 8, value4);
done16:;
    store<U32>(frame, 2720, 0u);
    store<U64>(frame, 2712, 0ull);
    store<U8>(input, 732, U32(load<U8>(value19, 16)));
    store<U64>(input, 724, load<U64>(value19, 8));
    store<U64>(input, 716, load<U64>(value19, 0));
    store<U32>(input, 744, load<U32>(value3, 8));
    store<U64>(input, 736, load<U64>(value3, 0));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>(input, 756, load<U64>(value20, 8));
    store<U64>(input, 748, load<U64>(value20, 0));
    store<U32>(input, 772, load<U32>(value18, 8));
    store<U64>(input, 764, load<U64>(value18, 0));
    store<U8>(input, 792, U32(load<U8>(value14, 16)));
    store<U64>(input, 784, load<U64>(value14, 8));
    store<U64>(input, 776, load<U64>(value14, 0));
    store<U32>(input, 804, load<U32>(value8, 8));
    store<U64>(input, 796, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>(input, 816, load<U64>(value17, 8));
    store<U64>(input, 808, load<U64>(value17, 0));
    store<F32>(input, 824, load<F32>(frame, 2832));
    store<U8>(input, 844, U32(load<U8>(value13, 16)));
    store<U64>(input, 836, load<U64>(value13, 8));
    store<U64>(input, 828, load<U64>(value13, 0));
    store<U32>(input, 856, load<U32>(value7, 8));
    store<U64>(input, 848, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>(input, 868, load<U64>(value16, 8));
    store<U64>(input, 860, load<U64>(value16, 0));
    store<F32>(input, 876, load<F32>(frame, 2884));
    value5 = load<U32>(frame, 2888);
    store<U32>(frame, 2888, 0u);
    store<U32>(input, 880, value5);
    store<U64>(input, 884, load<U64>(value6, 0));
    store<U64>(input, 892, load<U64>(value6, 8));
    store<U64>(input, 900, load<U64>(value6, 16));
    store<U64>(input, 905, load<U64>(value6, 21));
    store<U32>(input, 916, load<U32>(frame, 2924));
    store<U32>(input, 920, load<U32>(frame, 2928));
    store<U32>(input, 924, load<U32>(frame, 2932));
    store<U32>(frame, 2932, 0u);
    store<U64>(frame, 2924, 0ull);
    store<U16>(input, 944, U32(load<U16>(value12, 16)));
    store<U64>(input, 936, load<U64>(value12, 8));
    store<U64>(input, 928, load<U64>(value12, 0));
    store<U64>(input, 952, load<U64>(value11, 0));
    store<U64>(input, 960, load<U64>(value11, 8));
    store<U64>(input, 968, load<U64>(value11, 16));
    store<U16>(input, 976, U32(load<U16>(frame, 2984)));
    store<U64>(input, 986, load<U64>(value10, 8));
    store<U64>(input, 992, load<U64>(value10, 14));
    store<U64>(input, 978, load<U64>(value10, 0));
    store<U32>(frame, 2008, 4553848u);
    word0 = indirect384(value21);
    word0 = indirect384(value15);
    word0 = indirect384(value9);
    clientmem::popframe(frame, 4016);
    return input;
}

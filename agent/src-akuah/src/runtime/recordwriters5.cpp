#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 1829
void recordwriters1829(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3;
    F32 value8 = 0, value9 = 0, value10 = 0, real0, real1, real2;
    F32 real3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value4 = arg1;
                arg1 = value4 - 1u;
                value5 = load<U32>((arg2 + (arg1 << 2)), 0u);
                value6 = arg1;
                value3 = value4 << 1;
                word0 = value3;
                if (word0 > arg3) goto done8;
                value8 = load<F32>(value5, 228);
                do {
                    --value4;
                    if (arg3 > value3) {
                        value6 = arg2 + (value3 << 2);
                        value7 = load<U32>((value6 - 4u), 0u);
                        real1 = load<F32>(value7, 224);
                        value6 = load<U32>(value6, 0);
                        word1 = real1 < load<F32>(value6, 224);
                        value9 = load<F32>(value7, 228);
                        value10 = load<F32>(value6, 228);
                        value3 = U32(value3 | U32(U32(value9 == value10) ? word1 : U32(value9 < value10)));
                    }
                    real0 = load<F32>(value5, 224);
                    value6 = value3 - 1u;
                    value7 = load<U32>((arg2 + (value6 << 2)), 0u);
                    word0 = real0 < load<F32>(value7, 224);
                    value9 = load<F32>(value7, 228);
                    if (U32(U32(value8 == value9) ? word0 : U32(value8 < value9)) != 1u) {
                        value6 = value4;
                        goto done8;
                    }
                    store<U32>((arg2 + (value4 << 2)), 0u, value7);
                    value4 = value3;
                    value3 = value4 << 1;
                    word0 = value3;
                } while (word0 <= arg3);
            done8:;
                store<U32>((arg2 + (value6 << 2)), 0u, value5);
            } while (arg1);
            goto done5;
        }
        value3 = arg2 + (((arg3 << 1) - 2u) & 4294967292u);
        value6 = load<U32>(value3, 0);
        value4 = (arg2 + (arg3 << 2)) - 4u;
        store<U32>(value3, 0, load<U32>(value4, 0));
        store<U32>(value4, 0, value6);
        --arg1;
        if (arg2 >= value4) {
            value5 = arg2;
            goto done12;
        }
        value8 = load<F32>(value6, 228);
        value5 = arg2;
        value3 = value5;
        word0 = value3;
        do {
            value7 = load<U32>(value3, 0);
            real0 = load<F32>(value7, 224);
            word0 = real0 < load<F32>(value6, 224);
            value9 = load<F32>(value7, 228);
            if (U32(U32(value8 == value9) ? word0 : U32(value9 < value8)) == 1u) {
                store<U32>(value3, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value7);
                value5 = value5 + 4u;
            }
            value3 = value3 + 4u;
            word0 = value3;
        } while (word0 < value4);
        value6 = load<U32>(value4, 0);
    done12:;
        value3 = load<U32>(value5, 0);
        store<U32>(value5, 0, value6);
        store<U32>(value4, 0, value3);
        value3 = S32((value5 - arg2)) >> (2 & 31);
        recordwriters1829(arg1, arg2, value3);
        ++value3;
        arg2 = arg2 + (value3 << 2);
        arg3 = arg3 - value3;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    value5 = arg3 - 1u;
    word0 = value5;
    if (!word0) goto done2;
repeat16:;
    arg1 = load<U32>(arg2, 0);
    arg3 = arg2 + (value5 << 2);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, arg1);
    if (value5 == 1u) goto done2;
    value6 = load<U32>(arg2, 0);
    value4 = 2u;
    arg3 = 1u;
    do {
        word0 = ((arg3 << 2) + arg2) - 4u;
        word1 = arg2;
        if (value4 >= value5) {
            word2 = value4;
            goto done18;
        }
        arg1 = arg2 + (value4 << 2);
        value3 = load<U32>((arg1 - 4u), 0u);
        real3 = load<F32>(value3, 224);
        arg1 = load<U32>(arg1, 0);
        word3 = real3 < load<F32>(arg1, 224);
        value8 = load<F32>(value3, 228);
        value9 = load<F32>(arg1, 228);
        word2 = value4 | U32(U32(value8 == value9) ? word3 : U32(value8 < value9));
    done18:;
        value3 = word2;
        arg1 = word2 - 1u;
        store<U32>(word0, 0, (load<U32>((word1 + (arg1 << 2)), 0u)));
        arg3 = value3;
        value4 = value3 << 1;
        word0 = value4;
    } while (word0 <= value5);
    if (value3 < 2u) goto done19;
    value8 = load<F32>(value6, 228);
    do {
        arg3 = value3 - 1u;
        value4 = value3 >> 1;
        arg1 = value4 - 1u;
        value7 = load<U32>((arg2 + (arg1 << 2)), 0u);
        real0 = load<F32>(value7, 224);
        word0 = real0 < load<F32>(value6, 224);
        value9 = load<F32>(value7, 228);
        if (U32(U32(value8 == value9) ? word0 : U32(value9 < value8)) != 1u) {
            arg1 = arg3;
            goto done19;
        }
        store<U32>((arg2 + (arg3 << 2)), 0u, value7);
        arg3 = U32(value3 > 3u);
        value3 = value4;
    } while (arg3);
done19:;
    store<U32>((arg2 + (arg1 << 2)), 0u, value6);
    --value5;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value6 = ((arg3 << 2) + arg2) - 4u;
    value3 = arg2 + 4u;
    value4 = arg2;
    do {
        arg1 = value3;
        value5 = load<U32>(value4, 4);
        real0 = load<F32>(value5, 224);
        arg3 = load<U32>(value4, 0);
        word0 = real0 < load<F32>(arg3, 224);
        value8 = load<F32>(value5, 228);
        real1 = value8;
        value9 = load<F32>(arg3, 228);
        if (U32(U32(value8 == value9) ? word0 : U32(real1 < value9)) == 1u) {
            do {
                arg3 = value3 - 4u;
                store<U32>(value3, 0, load<U32>(arg3, 0));
                if (arg2 >= arg3) goto done25;
                value4 = value3 - 8u;
                value3 = arg3;
                real0 = load<F32>(value5, 224);
                value4 = load<U32>(value4, 0);
                word0 = real0 < load<F32>(value4, 224);
                value9 = load<F32>(value4, 228);
                real2 = value9;
            } while (U32(value8 == value9) ? word0 : U32(value8 < real2));
        done25:;
            store<U32>(arg3, 0, value5);
        }
        value4 = arg1;
        value3 = value4 + 4u;
        word0 = value3;
    } while (word0 <= value6);
done2:;
}

// 原函式 1831
U32 recordwriters1831(U32 arg1, F64 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word2, word3;
    F64 decimal2;
    word3 = load<F64>(arg1, 0) < arg2;
    value6 = load<U32>((arg1 + (word3 ? 60u : 40u)), 0u);
    if (!value6) {
        store<U32>(arg3, 0, 2147483649u);
        return 0u;
    }
    arg1 = value6;
    do {
        arg1 = load<U32>(arg1, 200);
        word0 = arg1;
        if (!word0) {
            return 0u;
        }
        if (load<U8>(arg1, 226)) {
            value6 = arg1;
            word0 = 1u;
            goto done7;
        }
        value5 = arg1 == value6;
        word0 = value5;
        if (word0 & value4) {
            word0 = 0u;
        done7:;
            value8 = word0;
            value5 = 2147483649u;
            value4 = value6;
            do {
                arg1 = load<U32>(value4, 208);
                value7 = load<U32>(value4, 212);
                decimal2 = load<F64>(arg1, 0);
                word2 = decimal2 < load<F64>(value7, 0);
                value7 = word2 ? arg1 : value7;
                arg1 = load<U32>(value7, 68);
                word0 = arg1;
                if (word0 == 2147483649u) {
                    word0 = load<U32>(value7, 32);
                    word0 = load<U32>(word0, 152);
                    word0 = load<U32>(word0, 0);
                    value9 = load<U32>(word0, 8);
                    arg1 = 0u;
                    do {
                        if (!(!browserhooks688(value7, value9))) goto branch13;
                        value10 = U32(arg1 < 9u);
                        ++arg1;
                    } while (value10);
                branch13:;
                    arg1 = load<U32>(value7, 68);
                    word0 = arg1;
                    if (word0 == 2147483649u) goto done10;
                }
                value5 = arg1;
            done10:;
                value4 = load<U32>(value4, 200);
                word0 = value4;
            } while (word0 != value6);
            arg1 = value6;
            goto done3;
        }
        value4 = value4 | value5;
        value5 = load<U32>(arg1, 208);
        value8 = load<U32>(arg1, 212);
        decimal2 = load<F64>(value5, 0);
        word2 = decimal2 < load<F64>(value8, 0);
        value5 = load<U32>((word2 ? value5 : value8), 68u);
        word0 = value5;
    } while (word0 == 2147483649u);
    value8 = 0u;
done3:;
    store<U8>(arg4, 0, U32(!value8));
    store<U32>(arg3, 0, value5);
    return arg1;
}

// 原函式 1832
void recordwriters1832(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F64 decimal0;
    value3 = load<U32>(arg2, 44);
    value2 = load<U32>(arg2, 64);
    store<U32>(value3, 64, value2);
    store<U32>(value2, 44, value3);
    value2 = load<U32>(arg2, 32);
    if (load<U8>(arg2, 88)) {
        store<U32>(value2, 192, (load<U32>(value2, 192) - 1u));
    }
    store<U32>(value2, 188, (load<U32>(value2, 188) - 1u));
    word0 = load<U32>(value2, 152);
    word0 = load<U32>(word0, 0);
    value2 = load<U32>(word0, 4);
    if (value2) {
        recordwriters1021(value2, arg2, arg1);
    }
    store<U8>(arg2, 24, 1u);
    value3 = load<U32>(arg1, 16);
    value2 = arg2;
    do {
        if (arg2 == load<U32>(value2, 16)) {
            store<U32>(value2, 16, value3);
        }
        value2 = load<U32>(value2, 20);
        word0 = value2;
    } while (word0 != arg2);
    value2 = arg1;
    do {
        value2 = load<U32>(value2, 20);
        if (!(arg1 != value2)) goto branch7;
    } while (arg2 != value2);
branch7:;
    if (arg1 == value2) {
        value4 = load<U32>(arg2, 20);
        store<U32>(arg2, 20, load<U32>(arg1, 20));
        store<U32>(arg1, 20, arg2);
        if (arg2 != value4) {
            value3 = load<U32>(arg2, 20);
            do {
                value5 = load<U32>(value4, 20);
                if (arg2 != value3) {
                    value6 = load<U32>(value4, 16);
                    value2 = value3;
                    do {
                        value2 = load<U32>(value2, 20);
                        if (value6 == load<U32>(value2, 16)) {
                            decimal0 = load<F64>(value2, 0);
                            if (decimal0 == load<F64>(value4, 0)) goto done11;
                        }
                    } while (arg2 != value2);
                }
                store<U32>(value4, 20, value3);
                store<U32>(arg2, 20, value4);
                value3 = value4;
            done11:;
                value4 = value5;
                word0 = value4;
            } while (word0 != arg2);
        }
        word1 = load<U32>(arg1, 48);
        store<U32>(arg1, 48, (word1 + load<U32>(arg2, 48)));
    }
}

// 原函式 1839
U32 recordwriters1839(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, frame = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, word0, word1, word2;
    U32 word3, word4;
    F64 value18 = 0, value19 = 0, decimal3, decimal4, decimal2, decimal0;
    F64 decimal1;
    frame = clientmem::pushframe(16);
    value5 = 2147483648u;
    decimal3 = load<F64>(arg2, 0);
    word3 = decimal3 < load<F64>(arg1, 0);
    value14 = load<U32>((arg2 + (word3 ? 60u : 40u)), 0u);
    word0 = value14;
    if (!word0) goto done2;
    value3 = load<U32>(value14, 200);
    word0 = value3;
    if (!word0) goto done2;
    do {
        value5 = value3;
        value3 = load<U32>(value5, 200);
        word0 = value3;
    } while (word0 != value14);
    value15 = U32(S32(arg3) < 2);
    value3 = value14;
repeat4:;
    value9 = value4;
    value8 = value7;
    value6 = value3;
    value3 = load<U32>(value6, 200);
    if (load<U8>(value5, 226)) goto done7;
    if (load<U8>(value6, 226)) goto done7;
    if (load<U8>(value3, 226)) goto done7;
    word0 = 1u;
    value7 = value6;
    value12 = load<U32>(value7, 208);
    word1 = value12;
    value5 = load<U32>(value6, 212);
    word2 = value5;
    decimal3 = load<F64>(value12, 0);
    word3 = decimal3 < load<F64>(value5, 0);
    if (!((load<U32>((word3 ? word1 : word2), 68u)) != 2147483649u)) {
        if (!value8) goto done7;
        value16 = load<U32>(value8, 208);
        value12 = load<U32>(value16, 32);
        value10 = load<U32>(value8, 212);
        value19 = load<F64>(value16, 0);
        value18 = load<F64>(value10, 0);
        value11 = U32(value19 < value18) ? value16 : value10;
        value5 = load<U32>(value11, 68);
        word0 = value5;
        if (word0 == 2147483649u) {
            word0 = load<U32>(value11, 32);
            word0 = load<U32>(word0, 152);
            word0 = load<U32>(word0, 0);
            value7 = load<U32>(word0, 8);
            value5 = 0u;
            do {
                if (!(!browserhooks688(value11, value7))) goto branch11;
                value4 = U32(value5 < 9u);
                ++value5;
            } while (value4);
        branch11:;
            word0 = 2147483649u;
            value5 = load<U32>(value11, 68);
            word1 = value5;
            if (word1 == 2147483649u) goto done8;
            value19 = load<F64>(value16, 0);
            value18 = load<F64>(value10, 0);
        }
        if (value18 > value19) {
            word0 = 0u - load<U32>(value16, 76);
            goto done12;
        }
        word0 = load<U32>(value10, 76);
    done12:;
        value7 = word0;
        word0 = 0u;
        if (!value5) goto done8;
        value7 = value5 - value7;
        word0 = value7;
        word2 = S32(value7) < 0;
        value4 = S32(value7) >> (31 & 31);
        value7 = (value7 ^ value4) - value4;
        value4 = S32(value5) >> (31 & 31);
        value4 = (value5 ^ value4) - value4;
        word0 = U32(value5 != 2147483647u) ? U32(U32(U32(value4 == value7) ? word2 : U32(value7 < value4)) ? word0 : value5) : value5;
    done8:;
        value7 = word0;
        if (!value15) {
            value11 = load<U32>(value8, 208);
            value8 = load<U32>(value8, 212);
            decimal2 = load<F64>(value11, 0);
            value4 = decimal2 < load<F64>(value8, 0);
            value5 = load<U32>((value4 ? value11 : value8), 72u);
            if (value4) {
                word0 = 0u - load<U32>(value11, 80);
                goto done17;
            }
            word0 = load<U32>(value8, 80);
        done17:;
            value4 = word0;
            if (!(!word0)) {
                value8 = value5 - value4;
                word0 = value8;
                word2 = S32(value8) < 0;
                value4 = S32(value8) >> (31 & 31);
                value8 = (value8 ^ value4) - value4;
                value4 = S32(value5) >> (31 & 31);
                value4 = (value5 ^ value4) - value4;
                value5 = U32(U32(value5 != 2147483647u) ? U32(U32(U32(value4 == value8) ? word2 : U32(value8 < value4)) ? word0 : value5) : value5);
            }
            value17 = load<U32>(value6, 208);
            value11 = load<U32>(value17, 32);
            word0 = load<U32>(value12, 152);
            value4 = U32(load<U8>(word0, 253));
            store<U32>(frame, 8, 0u);
            value12 = value4 ? value5 : value7;
            value8 = value4 ? value7 : value5;
            word2 = load<U32>(value11, 152);
            value4 = load<U8>(word2, 253);
            value5 = value4 ? value12 : value8;
            value12 = value4 ? value8 : value12;
            word0 = value12;
            decimal1 = load<F64>(value17, 0);
            value16 = load<U32>(value6, 212);
            word2 = value16;
            if (decimal1 < load<F64>(word2, 0)) {
                value10 = 0u - load<U32>(value17, 80);
                word1 = 0u - load<U32>(value17, 76);
                goto done20;
            }
            value10 = load<U32>(value16, 80);
            word1 = load<U32>(value16, 76);
        done20:;
            value8 = word0 - word1;
            if (value10) {
                value7 = value5 - value10;
                word1 = value5;
                word2 = S32(value5) < 0;
                value4 = S32(value5) >> (31 & 31);
                value4 = (value5 ^ value4) - value4;
                value5 = S32(value7) >> (31 & 31);
                value5 = (value7 ^ value5) - value5;
                value5 = U32(U32(U32(value4 == value5) ? word2 : U32(value4 < value5)) ? value7 : word1);
            }
            value4 = S32(value12) >> (31 & 31);
            value7 = (value12 ^ value4) - value4;
            value4 = S32(value8) >> (31 & 31);
            value4 = (value8 ^ value4) - value4;
            word3 = U32(U32(value4 == value7) ? U32(S32(value12) < 0) : U32(value7 < value4)) ? value8 : value12;
            if ((recordwriters1018(value11, value17, value16, word3, value5, (frame + 8u)))) goto done15;
            goto done14;
        }
        store<U32>(frame, 8, 0u);
        value8 = load<U32>(value6, 208);
        decimal0 = load<F64>(value8, 0);
        value4 = load<U32>(value6, 212);
        word1 = value4;
        if (decimal0 < load<F64>(word1, 0)) {
            word0 = 0u - load<U32>(value8, 76);
            goto done23;
        }
        word0 = load<U32>(value4, 76);
    done23:;
        value5 = word0;
        word0 = value8;
        word1 = value4;
        value8 = value7 - value5;
        value5 = S32(value7) >> (31 & 31);
        value4 = (value7 ^ value5) - value5;
        value5 = S32(value8) >> (31 & 31);
        value5 = (value8 ^ value5) - value5;
        word0 = recordwriters1356(word0, word1, U32(U32(U32(value4 == value5) ? U32(S32(value7) < 0) : U32(value4 < value5)) ? value8 : value7), (frame + 8u));
        if (!word0) goto done14;
    done15:;
        store<U32>(value6, 204, load<U32>(frame, 8));
    done14:;
        value4 = load<U32>(value6, 208);
        value5 = load<U32>(value6, 212);
        decimal4 = load<F64>(value4, 0);
        word4 = decimal4 < load<F64>(value5, 0);
        word2 = (load<U32>((word4 ? value4 : value5), 68u)) == 2147483649u;
        word0 = word2 ? 0u : value6;
        goto done6;
    done7:;
        word0 = 0u;
    done6:;
        value7 = word0;
        word0 = value9;
    }
    value4 = word0;
    value5 = value6;
    if (value3 != value14) goto repeat4;
    if (value7) {
        value5 = load<U32>(value14, 208);
        value3 = load<U32>(value14, 212);
        decimal2 = load<F64>(value5, 0);
        word2 = decimal2 < load<F64>(value3, 0);
        value3 = (load<U32>((word2 ? value5 : value3), 68u)) == 2147483649u;
        word0 = value3;
        if (!((word0 | value4) & 1u)) goto done25;
        value14 = value3 ? value7 : value14;
        goto done26;
    }
    if (!(value4 & 1u)) goto done25;
done26:;
    value12 = U32(S32(arg3) < 2);
    value3 = 0u;
    value5 = value14;
repeat28:;
    value6 = value3;
    arg3 = value5;
    value9 = load<U32>(arg3, 200);
    value3 = value9;
    word0 = value3;
    do {
        value5 = value3;
        value3 = load<U32>(value5, 200);
        word0 = value3;
    } while (word0 != arg3);
    value3 = 0u;
    if (load<U8>(value5, 226)) goto done30;
    if (load<U8>(arg3, 226)) goto done30;
    if (load<U8>(value9, 226)) goto done30;
    value4 = load<U32>(arg3, 208);
    word0 = value4;
    value9 = load<U32>(arg3, 212);
    word1 = value9;
    decimal2 = load<F64>(value4, 0);
    word2 = decimal2 < load<F64>(value9, 0);
    if ((load<U32>((word2 ? word0 : word1), 68u)) != 2147483649u) {
        value3 = arg3;
        goto done30;
    }
    if (!value6) goto done30;
    value10 = load<U32>(value6, 208);
    value8 = load<U32>(value10, 32);
    value11 = load<U32>(value6, 212);
    value19 = load<F64>(value11, 0);
    value18 = load<F64>(value10, 0);
    value15 = U32(value19 < value18) ? value11 : value10;
    value3 = load<U32>(value15, 68);
    word0 = value3;
    if (word0 == 2147483649u) {
        word0 = load<U32>(value15, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        value4 = load<U32>(word0, 8);
        value3 = 0u;
        do {
            if (!(!browserhooks688(value15, value4))) goto branch35;
            value9 = U32(value3 < 9u);
            ++value3;
        } while (value9);
    branch35:;
        word0 = 2147483649u;
        value3 = load<U32>(value15, 68);
        word1 = value3;
        if (word1 == 2147483649u) goto done32;
        value19 = load<F64>(value11, 0);
        value18 = load<F64>(value10, 0);
    }
    if (value18 > value19) {
        word0 = 0u - load<U32>(value11, 76);
        goto done36;
    }
    word0 = load<U32>(value10, 76);
done36:;
    value7 = word0;
    word0 = 0u;
    if (!value3) goto done32;
    value4 = value3 - value7;
    word0 = value4;
    word2 = S32(value4) < 0;
    value9 = S32(value4) >> (31 & 31);
    value4 = (value4 ^ value9) - value9;
    value9 = S32(value3) >> (31 & 31);
    value9 = (value3 ^ value9) - value9;
    word0 = U32(value3 != 2147483647u) ? U32(U32(U32(value4 == value9) ? word2 : U32(value4 < value9)) ? word0 : value3) : value3;
done32:;
    value7 = word0;
    if (!value12) {
        value4 = load<U32>(value6, 212);
        value9 = load<U32>(value6, 208);
        decimal2 = load<F64>(value4, 0);
        value6 = decimal2 < load<F64>(value9, 0);
        value3 = load<U32>((value6 ? value4 : value9), 72u);
        if (value6) {
            word0 = 0u - load<U32>(value4, 80);
            goto done41;
        }
        word0 = load<U32>(value9, 80);
    done41:;
        value4 = word0;
        if (!(!word0)) {
            value9 = value3 - value4;
            word0 = value9;
            word2 = S32(value9) < 0;
            value6 = S32(value9) >> (31 & 31);
            value9 = (value9 ^ value6) - value6;
            value6 = S32(value3) >> (31 & 31);
            value6 = (value3 ^ value6) - value6;
            value3 = U32(U32(value3 != 2147483647u) ? U32(U32(U32(value6 == value9) ? word2 : U32(value9 < value6)) ? word0 : value3) : value3);
        }
        value10 = load<U32>(arg3, 208);
        value15 = load<U32>(value10, 32);
        word0 = load<U32>(value8, 152);
        value6 = U32(load<U8>(word0, 253));
        store<U32>(frame, 12, 0u);
        value8 = value6 ? value3 : value7;
        value4 = value6 ? value7 : value3;
        word2 = load<U32>(value15, 152);
        value6 = load<U8>(word2, 253);
        value3 = value6 ? value8 : value4;
        value8 = value6 ? value4 : value8;
        word0 = value8;
        value11 = load<U32>(arg3, 212);
        decimal1 = load<F64>(value11, 0);
        if (decimal1 < load<F64>(value10, 0)) {
            value7 = 0u - load<U32>(value11, 80);
            word1 = 0u - load<U32>(value11, 76);
            goto done44;
        }
        value7 = load<U32>(value10, 80);
        word1 = load<U32>(value10, 76);
    done44:;
        value4 = word0 - word1;
        if (value7) {
            value9 = value3 - value7;
            word1 = value3;
            word2 = S32(value3) < 0;
            value6 = S32(value3) >> (31 & 31);
            value6 = (value3 ^ value6) - value6;
            value3 = S32(value9) >> (31 & 31);
            value3 = (value9 ^ value3) - value3;
            value3 = U32(U32(U32(value3 == value6) ? word2 : U32(value6 < value3)) ? value9 : word1);
        }
        value6 = S32(value8) >> (31 & 31);
        value9 = (value8 ^ value6) - value6;
        value6 = S32(value4) >> (31 & 31);
        value6 = (value4 ^ value6) - value6;
        word3 = U32(U32(value6 == value9) ? U32(S32(value8) < 0) : U32(value9 < value6)) ? value4 : value8;
        if ((recordwriters1018(value15, value10, value11, word3, value3, (frame + 12u)))) goto done39;
        goto done38;
    }
    store<U32>(frame, 12, 0u);
    value9 = load<U32>(arg3, 212);
    decimal0 = load<F64>(value9, 0);
    value6 = load<U32>(arg3, 208);
    word1 = value6;
    if (decimal0 < load<F64>(word1, 0)) {
        word0 = 0u - load<U32>(value9, 76);
        goto done47;
    }
    word0 = load<U32>(value6, 76);
done47:;
    value3 = word0;
    word0 = value6;
    word1 = value9;
    value9 = value7 - value3;
    value3 = S32(value7) >> (31 & 31);
    value6 = (value7 ^ value3) - value3;
    value3 = S32(value9) >> (31 & 31);
    value3 = (value9 ^ value3) - value3;
    word0 = recordwriters1356(word0, word1, U32(U32(U32(value3 == value6) ? U32(S32(value7) < 0) : U32(value6 < value3)) ? value9 : value7), (frame + 12u));
    if (!word0) goto done38;
done39:;
    store<U32>(arg3, 204, load<U32>(frame, 12));
done38:;
    word1 = arg3;
    value3 = load<U32>(arg3, 208);
    arg3 = load<U32>(arg3, 212);
    decimal4 = load<F64>(value3, 0);
    word4 = decimal4 < load<F64>(arg3, 0);
    word2 = (load<U32>((word4 ? value3 : arg3), 68u)) == 2147483649u;
    value3 = word2 ? 0u : word1;
done30:;
    if (value5 != value14) goto repeat28;
done25:;
    decimal2 = load<F64>(arg1, 0);
    word2 = decimal2 < load<F64>(arg2, 0);
    value5 = load<U32>((word2 ? arg1 : arg2), 68u);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 1840
void recordwriters1840(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, decimal0, decimal1;
    value5 = F64(load<F32>(arg2, 4));
    value6 = F64(load<F32>(arg2, 0));
    decimal0 = value6;
    if (arg4 == 0.0) goto done2;
    value4 = F64(load<F32>(arg2, 28));
    value8 = F64(load<F32>(arg2, 24));
    if (arg4 == 1.0) {
        value5 = value4;
        decimal0 = value8;
        goto done2;
    }
    value7 = arg4 * arg4;
    value9 = value7 * arg4;
    decimal0 = value9 * value4;
    value4 = 1.0 - arg4;
    value10 = value7 * (value4 * 3.0);
    decimal1 = value10 * F64(load<F32>(arg2, 20));
    value7 = value4 * value4;
    value4 = value4 * value7;
    arg4 = (value7 * 3.0) * arg4;
    value5 = decimal0 + (decimal1 + ((value4 * value5) + (arg4 * F64(load<F32>(arg2, 12)))));
    decimal1 = value10 * F64(load<F32>(arg2, 16));
    decimal0 = (value9 * value8) + (decimal1 + ((value4 * value6) + (arg4 * F64(load<F32>(arg2, 8)))));
done2:;
    value6 = decimal0;
    store<F32>(arg1, 4, F32(value5));
    store<F32>(arg1, 0, F32(value6));
}

// 原函式 1841
void recordwriters1841(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    value6 = F64(load<F32>(arg2, 4));
    value7 = F64(load<F32>(arg2, 0));
    decimal0 = value7;
    if (arg4 == 0.0) goto done2;
    value4 = F64(load<F32>(arg2, 20));
    value5 = F64(load<F32>(arg2, 16));
    if (arg4 == 1.0) {
        value6 = value4;
        decimal0 = value5;
        goto done2;
    }
    decimal0 = value4;
    value8 = F64(arg3);
    value4 = F64(load<F32>(arg2, 12)) * value8;
    decimal0 = ((decimal0 - (value4 + value4)) + value6) * arg4;
    value4 = value4 - value6;
    decimal0 = ((decimal0 + (value4 + value4)) * arg4) + value6;
    arg3 = arg3 + -1.0f;
    value4 = F64((arg3 + arg3));
    value4 = ((value4 - (value4 * arg4)) * arg4) + 1.0;
    value6 = decimal0 / value4;
    decimal0 = value5;
    value5 = F64(load<F32>(arg2, 8)) * value8;
    decimal0 = ((decimal0 - (value5 + value5)) + value7) * arg4;
    value5 = value5 - value7;
    decimal0 = (((decimal0 + (value5 + value5)) * arg4) + value7) / value4;
done2:;
    value7 = decimal0;
    store<F32>(arg1, 4, F32(value6));
    store<F32>(arg1, 0, F32(value7));
}

// 原函式 1842
void recordwriters1842(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 decimal0;
    value4 = F64(load<F32>(arg2, 4));
    value6 = F64(load<F32>(arg2, 0));
    decimal0 = value6;
    if (arg4 == 0.0) goto done2;
    value5 = F64(load<F32>(arg2, 20));
    value8 = F64(load<F32>(arg2, 16));
    if (arg4 == 1.0) {
        value4 = value5;
        decimal0 = value8;
        goto done2;
    }
    value9 = arg4 * arg4;
    decimal0 = value9 * value5;
    value7 = 1.0 - arg4;
    value5 = value7 * value7;
    arg4 = (value7 + value7) * arg4;
    value4 = decimal0 + ((value5 * value4) + (arg4 * F64(load<F32>(arg2, 12))));
    decimal0 = (value9 * value8) + ((value5 * value6) + (arg4 * F64(load<F32>(arg2, 8))));
done2:;
    value6 = decimal0;
    store<F32>(arg1, 4, F32(value4));
    store<F32>(arg1, 0, F32(value6));
}

// 原函式 1843
void recordwriters1843(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    value4 = F64(load<F32>(arg2, 4));
    value5 = F64(load<F32>(arg2, 0));
    decimal0 = value5;
    if (arg4 == 0.0) goto done2;
    value6 = F64(load<F32>(arg2, 12));
    value7 = F64(load<F32>(arg2, 8));
    if (arg4 == 1.0) {
        value4 = value6;
        decimal0 = value7;
        goto done2;
    }
    value8 = 1.0 - arg4;
    value4 = (value8 * value4) + (value6 * arg4);
    decimal0 = (value8 * value5) + (value7 * arg4);
done2:;
    value5 = decimal0;
    store<F32>(arg1, 4, F32(value4));
    store<F32>(arg1, 0, F32(value5));
}

// 原函式 1844
void recordwriters1844(U32 arg1, U32 arg2, F64 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0, decimal0, decimal1, decimal2;
    F32 value18 = 0, value19 = 0;
    if (arg3 == 0.0) {
        value7 = load<F64>(arg2, 40);
        value8 = load<F64>(arg2, 32);
        value10 = 1.0;
        value6 = load<F64>(arg2, 8);
        value11 = value6;
        decimal0 = value11;
        value5 = load<F64>(arg2, 0);
        decimal0 = value5;
        goto done2;
    }
    value10 = 1.0;
    if (arg3 != 1.0) {
        value18 = load<F32>(arg2, 48);
        value19 = value18 + -1.0f;
        value6 = F64((value19 + value19));
        value10 = ((value6 - (value6 * arg3)) * arg3) + 1.0;
        value6 = load<F64>(arg2, 8);
        value7 = load<F64>(arg2, 40);
        value4 = F64(value18);
        value5 = load<F64>(arg2, 24) * value4;
        decimal0 = (value6 + (value7 - (value5 + value5))) * arg3;
        value5 = value5 - value6;
        value11 = ((decimal0 + (value5 + value5)) * arg3) + value6;
        value5 = load<F64>(arg2, 0);
        value8 = load<F64>(arg2, 32);
        value4 = load<F64>(arg2, 16) * value4;
        decimal0 = (value5 + (value8 - (value4 + value4))) * arg3;
        value4 = value4 - value5;
        decimal0 = ((decimal0 + (value4 + value4)) * arg3) + value5;
        goto done2;
    }
    value6 = load<F64>(arg2, 8);
    value5 = load<F64>(arg2, 0);
    value7 = load<F64>(arg2, 40);
    value11 = value7;
    decimal0 = value11;
    value8 = load<F64>(arg2, 32);
    decimal0 = value8;
done2:;
    value12 = decimal0;
    decimal2 = load<F64>(arg2, 24);
    value18 = load<F32>(arg2, 48);
    value9 = F64(value18);
    value4 = decimal2 * value9;
    value13 = value6 + (value7 - (value4 + value4));
    value9 = load<F64>(arg2, 16) * value9;
    value14 = value5 + (value8 - (value9 + value9));
    value18 = value18 + -1.0f;
    value15 = F64((value18 + value18));
    value16 = -value15;
    value4 = value4 - value6;
    value17 = value4 + value4;
    value4 = value9 - value5;
    value9 = value4 + value4;
    decimal0 = 1.0;
    if (arg4 == 1.0) goto done5;
    value8 = value5;
    value7 = value6;
    decimal0 = 1.0;
    if (arg4 == 0.0) goto done5;
    value7 = (((value13 * arg4) + value17) * arg4) + value6;
    value8 = (((value14 * arg4) + value9) * arg4) + value5;
    decimal0 = (((value16 * arg4) + value15) * arg4) + 1.0;
done5:;
    value4 = decimal0;
    store<F64>(arg1, 40, (value7 / value4));
    store<F64>(arg1, 32, (value8 / value4));
    store<F64>(arg1, 8, (value11 / value10));
    store<F64>(arg1, 0, (value12 / value10));
    arg3 = (arg3 + arg4) * 0.5;
    arg4 = (((value13 * arg3) + value17) * arg3) + value6;
    decimal1 = (arg4 + arg4) + ((value11 + value7) * -0.5);
    arg4 = (((value16 * arg3) + value15) * arg3) + 1.0;
    arg4 = (arg4 + arg4) + ((value10 + value4) * -0.5);
    arg4 = U32(arg4 != 0.0) ? arg4 : 1.0;
    store<F64>(arg1, 24, (decimal1 / arg4));
    arg3 = (((value14 * arg3) + value9) * arg3) + value5;
    store<F64>(arg1, 16, (((arg3 + arg3) + ((value12 + value8) * -0.5)) / arg4));
    store<F32>(arg1, 48, (F32((arg4 / (__builtin_sqrt((value10 * value4)))))));
}

// 原函式 1845
void recordwriters1845(U32 arg1, U32 arg2, F64 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    F64 decimal1, decimal2;
    U32 word0;
    if (arg3 != 0.0) goto done2;
    if (arg4 != 1.0) goto done2;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    return;
done2:;
    if (arg3 != 0.0) {
        if (arg3 == 1.0) {
            value8 = load<F64>(arg2, 32);
            decimal0 = load<F64>(arg2, 40);
            goto done3;
        }
        decimal0 = load<F64>(arg2, 32);
        value5 = load<F64>(arg2, 16);
        decimal0 = ((decimal0 - value5) * arg3) + value5;
        decimal1 = value5;
        value5 = load<F64>(arg2, 0);
        value5 = ((decimal1 - value5) * arg3) + value5;
        value8 = ((decimal0 - value5) * arg3) + value5;
        decimal0 = load<F64>(arg2, 40);
        value5 = load<F64>(arg2, 24);
        decimal0 = ((decimal0 - value5) * arg3) + value5;
        decimal1 = value5;
        value5 = load<F64>(arg2, 8);
        value5 = ((decimal1 - value5) * arg3) + value5;
        decimal0 = ((decimal0 - value5) * arg3) + value5;
        goto done3;
    }
    value8 = load<F64>(arg2, 0);
    decimal0 = load<F64>(arg2, 8);
done3:;
    value5 = decimal0;
    arg3 = (arg3 + arg4) * 0.5;
    if (arg3 != 0.0) {
        if (arg3 == 1.0) {
            value6 = load<F64>(arg2, 32);
            decimal0 = load<F64>(arg2, 40);
            goto done6;
        }
        decimal0 = load<F64>(arg2, 32);
        value6 = load<F64>(arg2, 16);
        decimal0 = ((decimal0 - value6) * arg3) + value6;
        decimal1 = value6;
        value6 = load<F64>(arg2, 0);
        value6 = ((decimal1 - value6) * arg3) + value6;
        value6 = ((decimal0 - value6) * arg3) + value6;
        decimal0 = load<F64>(arg2, 40);
        value4 = load<F64>(arg2, 24);
        decimal0 = ((decimal0 - value4) * arg3) + value4;
        decimal1 = value4;
        value4 = load<F64>(arg2, 8);
        value4 = ((decimal1 - value4) * arg3) + value4;
        decimal0 = ((decimal0 - value4) * arg3) + value4;
        goto done6;
    }
    value6 = load<F64>(arg2, 0);
    decimal0 = load<F64>(arg2, 8);
done6:;
    arg3 = decimal0;
    word0 = arg1;
    if (arg4 != 0.0) {
        if (arg4 == 1.0) {
            value4 = load<F64>(arg2, 32);
            decimal1 = load<F64>(arg2, 40);
            goto done9;
        }
        decimal1 = load<F64>(arg2, 32);
        value4 = load<F64>(arg2, 16);
        decimal1 = ((decimal1 - value4) * arg4) + value4;
        decimal2 = value4;
        value4 = load<F64>(arg2, 0);
        value4 = ((decimal2 - value4) * arg4) + value4;
        value4 = ((decimal1 - value4) * arg4) + value4;
        decimal1 = load<F64>(arg2, 40);
        value7 = load<F64>(arg2, 24);
        decimal1 = ((decimal1 - value7) * arg4) + value7;
        decimal2 = value7;
        value7 = load<F64>(arg2, 8);
        value7 = ((decimal2 - value7) * arg4) + value7;
        decimal1 = ((decimal1 - value7) * arg4) + value7;
        goto done9;
    }
    value4 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
done9:;
    arg4 = decimal1;
    store<F64>(word0, 40, decimal1);
    store<F64>(arg1, 32, value4);
    store<F64>(arg1, 8, value5);
    store<F64>(arg1, 0, value8);
    store<F64>(arg1, 24, ((arg3 + arg3) + ((value5 + arg4) * -0.5)));
    store<F64>(arg1, 16, ((value6 + value6) + ((value8 + value4) * -0.5)));
}

// 原函式 1846
U32 recordwriters1846(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0, word3;
    F64 value7 = 0;
    value7 = load<F64>(arg1, 0);
    value4 = value7 == 1.0;
    if (value4) goto done6;
    value5 = value4 ? 0u : arg1;
    if (!load<U32>(value5, 76)) {
        if (!load<U32>(value5, 80)) goto done6;
    }
    value4 = load<U32>(value5, 64);
    if (!load<U32>(arg3, 0)) {
        store<U32>(arg2, 0, arg1);
        store<U32>(arg3, 0, value4);
    }
    if (load<U8>(value5, 88)) goto done6;
    if (load<U32>(value5, 68) != 2147483649u) goto done5;
    store<U8>(arg4, 0, 0u);
done6:;
    value4 = load<U32>(arg1, 44);
    if (!value4) goto done4;
    if (!load<U32>(value4, 76)) {
        if (!load<U32>(value4, 80)) goto done4;
    }
    if (!load<U32>(arg3, 0)) {
        store<U32>(arg2, 0, arg1);
        store<U32>(arg3, 0, value4);
    }
    if (load<U8>(value4, 88)) goto done4;
    if (load<U32>(value4, 68) != 2147483649u) goto done5;
    store<U8>(arg4, 0, 0u);
    goto done4;
done5:;
    word3 = value7 < load<F64>(value4, 0);
    value5 = load<U32>((arg1 + (word3 ? 60u : 40u)), 0u);
    if (value5) goto done3;
done4:;
    value5 = 0u;
    word0 = load<U32>(arg1, 20);
    arg1 = load<U32>(word0, 16);
    value7 = load<F64>(arg1, 0);
    value4 = value7 == 1.0;
    if (value4) goto done11;
    value4 = value4 ? 0u : arg1;
    if (!load<U32>(value4, 76)) {
        if (!load<U32>(value4, 80)) goto done11;
    }
    value6 = load<U32>(value4, 64);
    if (!load<U32>(arg3, 0)) {
        store<U32>(arg2, 0, arg1);
        store<U32>(arg3, 0, value6);
    }
    if (load<U8>(value4, 88)) goto done11;
    if (!(load<U32>(value4, 68) != 2147483649u)) {
        store<U8>(arg4, 0, 0u);
    done11:;
        value4 = load<U32>(arg1, 44);
        if (!value4) goto done3;
        if (!load<U32>(value4, 76)) {
            if (!load<U32>(value4, 80)) goto done3;
        }
        if (!load<U32>(arg3, 0)) {
            store<U32>(arg2, 0, arg1);
            store<U32>(arg3, 0, value4);
        }
        if (load<U8>(value4, 88)) goto done3;
        if (load<U32>(value4, 68) != 2147483649u) {
            word3 = value7 < load<F64>(value4, 0);
            return (load<U32>((arg1 + (word3 ? 60u : 40u)), 0u));
        }
        store<U8>(arg4, 0, 0u);
    done3:;
        return value5;
    }
    word3 = value7 < load<F64>(value6, 0);
    return (load<U32>((arg1 + (word3 ? 60u : 40u)), 0u));
}

// 原函式 1847
void recordwriters1847(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word2;
    F32 value6 = 0, value7 = 0, real1, real3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value3 = arg1;
                arg1 = value3 - 1u;
                value6 = load<F32>((arg2 + (arg1 << 2)), 0u);
                value5 = arg1;
                value4 = value3 << 1;
                if (value4 > arg3) goto done8;
                do {
                    --value3;
                    if (arg3 > value4) {
                        value5 = arg2 + (value4 << 2);
                        real1 = load<F32>((value5 - 4u), 0u);
                        value4 = U32(value4 | U32(real1 < load<F32>(value5, 0)));
                    }
                    value5 = value4 - 1u;
                    value7 = load<F32>((arg2 + (value5 << 2)), 0u);
                    if (!U32(value6 < value7)) {
                        value5 = value3;
                        goto done8;
                    }
                    store<F32>((arg2 + (value3 << 2)), 0u, value7);
                    value3 = value4;
                    value4 = value3 << 1;
                    word0 = value4;
                } while (word0 <= arg3);
            done8:;
                store<F32>((arg2 + (value5 << 2)), 0u, value6);
            } while (arg1);
            goto done5;
        }
        value3 = arg2 + (((arg3 << 1) - 2u) & 4294967292u);
        value6 = load<F32>(value3, 0);
        value5 = (arg2 + (arg3 << 2)) - 4u;
        store<F32>(value3, 0, load<F32>(value5, 0));
        store<F32>(value5, 0, value6);
        --arg1;
        value3 = arg2;
        value4 = value3;
        word0 = value4;
        if (arg2 >= value5) {
            goto done12;
        }
        do {
            value7 = load<F32>(value4, 0);
            if (value6 > value7) {
                store<F32>(value4, 0, load<F32>(value3, 0));
                store<F32>(value3, 0, value7);
                value3 = value3 + 4u;
            }
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 < value5);
        value6 = load<F32>(value5, 0);
    done12:;
        value7 = load<F32>(value3, 0);
        store<F32>(value3, 0, value6);
        store<F32>(value5, 0, value7);
        value3 = S32((value3 - arg2)) >> (2 & 31);
        recordwriters1847(arg1, arg2, value3);
        ++value3;
        arg2 = arg2 + (value3 << 2);
        arg3 = arg3 - value3;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    --arg3;
    word0 = arg3;
    if (!word0) goto done2;
repeat16:;
    value6 = load<F32>(arg2, 0);
    arg1 = arg2 + (arg3 << 2);
    store<F32>(arg2, 0, load<F32>(arg1, 0));
    store<F32>(arg1, 0, value6);
    if (arg3 == 1u) goto done2;
    value6 = load<F32>(arg2, 0);
    value3 = 2u;
    value5 = 1u;
    do {
        word0 = ((value5 << 2) + arg2) - 4u;
        word1 = arg2;
        if (arg3 <= value3) {
            word2 = value3;
            goto done18;
        }
        arg1 = arg2 + (value3 << 2);
        real3 = load<F32>((arg1 - 4u), 0u);
        word2 = value3 | U32(real3 < load<F32>(arg1, 0));
    done18:;
        value4 = word2;
        arg1 = word2 - 1u;
        store<F32>(word0, 0, (load<F32>((word1 + (arg1 << 2)), 0u)));
        value5 = value4;
        value3 = value4 << 1;
        word0 = value3;
    } while (word0 <= arg3);
    if (value4 < 2u) goto done19;
    do {
        value3 = value4 - 1u;
        value5 = value4 >> 1;
        arg1 = value5 - 1u;
        value7 = load<F32>((arg2 + (arg1 << 2)), 0u);
        if (!U32(value7 < value6)) {
            arg1 = value3;
            goto done19;
        }
        store<F32>((arg2 + (value3 << 2)), 0u, value7);
        value3 = U32(value4 > 3u);
        value4 = value5;
    } while (value3);
done19:;
    store<F32>((arg2 + (arg1 << 2)), 0u, value6);
    --arg3;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value5 = ((arg3 << 2) + arg2) - 4u;
    value4 = arg2 + 4u;
    value3 = arg2;
    do {
        arg1 = value4;
        value6 = load<F32>(value3, 4);
        if (value6 < load<F32>(value3, 0)) {
            do {
                arg3 = value4 - 4u;
                store<F32>(value4, 0, load<F32>(arg3, 0));
                if (arg2 >= arg3) goto done25;
                value3 = value4 - 8u;
                value4 = arg3;
            } while (value6 < load<F32>(value3, 0));
        done25:;
            store<F32>(arg3, 0, value6);
        }
        value3 = arg1;
        value4 = value3 + 4u;
        word0 = value4;
    } while (word0 <= value5);
done2:;
}

// 原函式 1848
void recordwriters1848(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 value15 = 0, value16 = 0, decimal1, decimal0;
    U32 value17 = 0, frame = 0, value19 = 0, value20 = 0;
    frame = stackptr - 16u;
    value3 = load<F64>(arg3, 0);
    store<F64>(arg1, 0, value3);
    store<F64>(arg1, 16, value3);
    value4 = load<F64>(arg3, 8);
    store<F64>(arg1, 8, value4);
    store<F64>(arg1, 24, value4);
    value5 = load<F64>(arg3, 32);
    value6 = U32(value3 > value5) ? value5 : value3;
    store<F64>(arg1, 0, value6);
    value5 = load<F64>(arg3, 40);
    value7 = U32(value4 > value5) ? value5 : value4;
    store<F64>(arg1, 8, value7);
    value5 = load<F64>(arg3, 32);
    value8 = U32(value3 < value5) ? value5 : value3;
    store<F64>(arg1, 16, value8);
    value9 = load<F64>(arg3, 40);
    value10 = U32(value4 < value9) ? value9 : value4;
    store<F64>(arg1, 24, value10);
    decimal0 = value3;
    value3 = load<F64>(arg3, 16);
    decimal1 = value3;
    if (((decimal0 - decimal1) * (value5 - value3)) <= 0.0) goto done2;
    value5 = load<F64>(arg3, 0) - value3;
    value19 = value5 < 0.0;
    value11 = value19 ? (-value5) : value5;
    decimal0 = value11;
    value3 = load<F64>(arg3, 32) + (value5 - value3);
    value3 = value19 ? (-value3) : value3;
    decimal1 = value3;
    if (decimal0 >= decimal1) goto done2;
    if (value11 == 0.0) goto done2;
    if (value3 == 0.0) goto done2;
    value3 = value11 / value3;
    decimal0 = value3;
    if (decimal0 == 0.0) goto done2;
    store<F64>(frame, 0, value3);
    value17 = 1u;
done2:;
    value3 = load<F64>(arg3, 24);
    decimal1 = value3;
    if (!U32(((value4 - decimal1) * (value9 - value3)) <= 0.0)) {
        value19 = 0u;
        value4 = load<F64>(arg3, 8) - value3;
        value20 = value4 < 0.0;
        value5 = value20 ? (-value4) : value4;
        decimal0 = value5;
        value3 = load<F64>(arg3, 40) + (value4 - value3);
        value3 = value20 ? (-value3) : value3;
        decimal1 = value3;
        if (decimal0 >= decimal1) goto done4;
        if (value5 == 0.0) goto done4;
        if (value3 == 0.0) goto done4;
        value3 = value5 / value3;
        decimal0 = value3;
        if (decimal0 == 0.0) goto done4;
        store<F64>((frame + (value17 << 3)), 0u, value3);
        value19 = 1u;
    done4:;
        value17 = value17 + value19;
    }
    if (S32(value17) <= 0) goto done5;
    value5 = load<F64>(arg2, 40);
    value9 = load<F64>(arg2, 24);
    value11 = load<F64>(arg2, 8);
    value13 = load<F64>(arg2, 32);
    value14 = load<F64>(arg2, 16);
    value15 = load<F64>(arg2, 0);
    value3 = load<F64>(frame, 0) + 0.0;
    decimal0 = value3;
    if (decimal0 == 0.0) {
        value3 = load<F64>(arg2, 8);
        decimal0 = load<F64>(arg2, 0);
        goto done6;
    }
    if (value3 == 1.0) {
        value3 = load<F64>(arg2, 40);
        decimal0 = load<F64>(arg2, 32);
        goto done6;
    }
    value12 = value3 * value3;
    value4 = 1.0 - value3;
    value16 = value4 * value4;
    value4 = (value4 + value4) * value3;
    value3 = (value12 * value5) + ((value16 * value11) + (value4 * value9));
    decimal0 = (value12 * value13) + ((value16 * value15) + (value4 * value14));
done6:;
    value4 = decimal0;
    value10 = U32(value3 > value10) ? value3 : value10;
    store<F64>(arg1, 24, value10);
    value8 = U32(value4 > value8) ? value4 : value8;
    store<F64>(arg1, 16, value8);
    value7 = U32(value3 < value7) ? value3 : value7;
    store<F64>(arg1, 8, value7);
    value6 = U32(value4 < value6) ? value4 : value6;
    store<F64>(arg1, 0, value6);
    if (value17 == 1u) goto done5;
    value3 = load<F64>(frame, 8) + 0.0;
    decimal0 = value3;
    if (decimal0 != 0.0) {
        if (value3 != 1.0) {
            value12 = value3 * value3;
            decimal0 = value12 * value5;
            value4 = 1.0 - value3;
            value5 = value4 * value4;
            value4 = (value4 + value4) * value3;
            value3 = decimal0 + ((value5 * value11) + (value4 * value9));
            decimal0 = (value12 * value13) + ((value5 * value15) + (value4 * value14));
            goto done9;
        }
        value3 = load<F64>(arg2, 40);
        decimal0 = load<F64>(arg2, 32);
        goto done9;
    }
    value3 = load<F64>(arg2, 8);
    decimal0 = load<F64>(arg2, 0);
done9:;
    value4 = decimal0;
    store<F64>(arg1, 24, (U32(value3 > value10) ? value3 : value10));
    store<F64>(arg1, 16, (U32(value4 > value8) ? value4 : value8));
    store<F64>(arg1, 8, (U32(value3 < value7) ? value3 : value7));
    store<F64>(arg1, 0, (U32(value4 < value6) ? value4 : value6));
done5:;
}

// 原函式 1850
void recordwriters1850(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, decimal1;
    F64 decimal2, decimal0;
    U32 value20 = 0, frame = 0, word0;
    frame = clientmem::pushframe(32);
    value3 = load<F64>(arg3, 0);
    store<F64>(arg1, 0, value3);
    store<F64>(arg1, 16, value3);
    value4 = load<F64>(arg3, 8);
    store<F64>(arg1, 8, value4);
    store<F64>(arg1, 24, value4);
    value5 = load<F64>(arg3, 48);
    value8 = U32(value3 > value5) ? value5 : value3;
    store<F64>(arg1, 0, value8);
    value5 = load<F64>((arg3 + 56u), 0u);
    value9 = U32(value4 > value5) ? value5 : value4;
    store<F64>(arg1, 8, value9);
    value6 = load<F64>(arg3, 48);
    value10 = U32(value3 < value6) ? value6 : value3;
    store<F64>(arg1, 16, value10);
    value7 = load<F64>(arg3, 56);
    value11 = U32(value4 < value7) ? value7 : value4;
    store<F64>(arg1, 24, value11);
    value5 = load<F64>(arg3, 16);
    if (value3 <= value6) {
        if (!U32((value3 - value5) < 8.881784197001252e-16)) goto done3;
        if (!U32((value5 - value6) < 8.881784197001252e-16)) goto done3;
        decimal0 = value3;
        value3 = load<F64>(arg3, 32);
        decimal1 = value3;
        if (!U32((decimal0 - decimal1) < 8.881784197001252e-16)) goto done3;
        if (!U32((value3 - value6) < 8.881784197001252e-16)) goto done3;
        goto done2;
    }
    if (!U32((value5 - value3) < 8.881784197001252e-16)) goto done3;
    if (!U32((value6 - value5) < 8.881784197001252e-16)) goto done3;
    value12 = load<F64>(arg3, 32);
    if (!U32((value12 - value3) < 8.881784197001252e-16)) goto done3;
    if ((value6 - value12) < 8.881784197001252e-16) goto done2;
done3:;
    value6 = load<F64>(arg3, 32);
    decimal1 = load<F64>(arg3, 48);
    value3 = load<F64>(arg3, 0);
    decimal0 = ((value5 - value6) * 3.0) + (decimal1 - value3);
    value6 = value6 + ((value3 - value5) - value5);
    value20 = recordwriters573(decimal0, (value6 + value6), (value5 - value3), frame);
done2:;
    value3 = load<F64>(arg3, 24);
    if (value4 <= value7) {
        if (!U32((value4 - value3) < 8.881784197001252e-16)) goto done6;
        if (!U32((value3 - value7) < 8.881784197001252e-16)) goto done6;
        decimal0 = value4;
        value4 = load<F64>(arg3, 40);
        decimal1 = value4;
        if (!U32((decimal0 - decimal1) < 8.881784197001252e-16)) goto done6;
        if (!U32((value4 - value7) < 8.881784197001252e-16)) goto done6;
        goto done5;
    }
    if (!U32((value3 - value4) < 8.881784197001252e-16)) goto done6;
    if (!U32((value7 - value3) < 8.881784197001252e-16)) goto done6;
    value5 = load<F64>(arg3, 40);
    decimal0 = value5;
    if (!U32((decimal0 - value4) < 8.881784197001252e-16)) goto done6;
    if ((value7 - value5) < 8.881784197001252e-16) goto done5;
done6:;
    value5 = load<F64>(arg3, 40);
    decimal1 = load<F64>(arg3, 56);
    value4 = load<F64>(arg3, 8);
    decimal0 = ((value3 - value5) * 3.0) + (decimal1 - value4);
    value5 = value5 + ((value4 - value3) - value3);
    value20 = (recordwriters573(decimal0, (value5 + value5), (value3 - value4), (frame + (value20 << 3)))) + value20;
done5:;
    if (S32(value20) > 0) {
        value5 = load<F64>(arg2, 56);
        value6 = load<F64>(arg2, 40);
        value7 = load<F64>(arg2, 24);
        value12 = load<F64>(arg2, 8);
        value13 = load<F64>(arg2, 48);
        value14 = load<F64>(arg2, 32);
        value15 = load<F64>(arg2, 16);
        value16 = load<F64>(arg2, 0);
        arg3 = 0u;
        do {
            value3 = (load<F64>((frame + (arg3 << 3)), 0u)) + 0.0;
            decimal0 = value3;
            if (decimal0 == 0.0) {
                value3 = load<F64>(arg2, 8);
                decimal0 = load<F64>(arg2, 0);
                goto done10;
            }
            if (value3 == 1.0) {
                value3 = load<F64>(arg2, 56);
                decimal0 = load<F64>(arg2, 48);
                goto done10;
            }
            value4 = value3 * value3;
            value17 = value4 * value3;
            decimal1 = value4;
            value4 = 1.0 - value3;
            value18 = decimal1 * (value4 * 3.0);
            decimal2 = value4;
            value4 = value4 * value4;
            value19 = decimal2 * value4;
            value4 = (value4 * 3.0) * value3;
            value3 = (value17 * value5) + ((value18 * value6) + ((value19 * value12) + (value4 * value7)));
            decimal0 = (value17 * value13) + ((value18 * value14) + ((value19 * value16) + (value4 * value15)));
        done10:;
            value4 = decimal0;
            value11 = U32(value3 > value11) ? value3 : value11;
            store<F64>(arg1, 24, value11);
            value10 = U32(value4 > value10) ? value4 : value10;
            store<F64>(arg1, 16, value10);
            value9 = U32(value3 < value9) ? value3 : value9;
            store<F64>(arg1, 8, value9);
            value8 = U32(value4 < value8) ? value4 : value8;
            store<F64>(arg1, 0, value8);
            ++arg3;
            word0 = arg3;
        } while (word0 != value20);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 1852
void recordwriters1852(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 decimal1, decimal2, decimal3, decimal0;
    U32 frame = 0, value16 = 0, word0;
    F32 value18 = 0, value19 = 0;
    frame = clientmem::pushframe(32);
    value3 = load<F64>(arg3, 0);
    store<F64>(arg1, 0, value3);
    store<F64>(arg1, 16, value3);
    value4 = load<F64>(arg3, 8);
    store<F64>(arg1, 8, value4);
    store<F64>(arg1, 24, value4);
    value5 = load<F64>(arg3, 32);
    value9 = U32(value3 > value5) ? value5 : value3;
    store<F64>(arg1, 0, value9);
    value5 = load<F64>(arg3, 40);
    value10 = U32(value4 > value5) ? value5 : value4;
    store<F64>(arg1, 8, value10);
    value5 = load<F64>(arg3, 32);
    value11 = U32(value3 < value5) ? value5 : value3;
    store<F64>(arg1, 16, value11);
    value7 = load<F64>(arg3, 40);
    value12 = U32(value4 < value7) ? value7 : value4;
    store<F64>(arg1, 24, value12);
    word0 = 0u;
    decimal1 = value3;
    value3 = load<F64>(arg3, 16);
    decimal2 = value3;
    if (((decimal1 - decimal2) * (value5 - value3)) <= 0.0) goto done2;
    word0 = 0u;
    value8 = F64(load<F32>(arg3, 48));
    decimal1 = value8;
    decimal2 = load<F64>(arg3, 32);
    value6 = load<F64>(arg3, 0);
    value5 = decimal2 - value6;
    decimal2 = value5;
    value3 = (value3 - value6) * value8;
    decimal3 = value3;
    if ((recordwriters573(((decimal1 * decimal2) - value5), (value5 - (decimal3 + value3)), value3, (frame + 16u))) != 1u) goto done2;
    store<F64>(frame, 0, load<F64>(frame, 16));
    word0 = 1u;
done2:;
    value16 = word0;
    value3 = load<F64>(arg3, 24);
    decimal1 = value3;
    if (!U32(((value4 - decimal1) * (value7 - value3)) <= 0.0)) {
        value5 = F64(load<F32>(arg3, 48));
        decimal0 = value5;
        decimal1 = load<F64>(arg3, 40);
        value7 = load<F64>(arg3, 8);
        value4 = decimal1 - value7;
        decimal1 = value4;
        value3 = (value3 - value7) * value5;
        decimal2 = value3;
        if ((recordwriters573(((decimal0 * decimal1) - value4), (value4 - (decimal2 + value3)), value3, (frame + 16u))) == 1u) {
            store<F64>((frame | (value16 << 3)), 0u, load<F64>(frame, 16));
            word0 = 1u;
            goto done4;
        }
        word0 = 0u;
    done4:;
        value16 = word0 + value16;
    }
    if (S32(value16) <= 0) goto done5;
    value18 = load<F32>(arg2, 48);
    value19 = value18 + -1.0f;
    value7 = F64((value19 + value19));
    value8 = -value7;
    value5 = F64(value18);
    value4 = load<F64>(frame, 0) + 0.0;
    decimal0 = value4;
    if (decimal0 == 0.0) {
        value3 = load<F64>(arg2, 8);
        decimal0 = load<F64>(arg2, 0);
        goto done6;
    }
    if (value4 == 1.0) {
        value3 = load<F64>(arg2, 40);
        decimal0 = load<F64>(arg2, 32);
        goto done6;
    }
    value3 = load<F64>(arg2, 8);
    decimal1 = load<F64>(arg2, 40);
    value6 = load<F64>(arg2, 24) * value5;
    decimal0 = (value3 + (decimal1 - (value6 + value6))) * value4;
    value6 = value6 - value3;
    value14 = (((value8 * value4) + value7) * value4) + 1.0;
    value3 = (((decimal0 + (value6 + value6)) * value4) + value3) / value14;
    value6 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 32);
    value13 = load<F64>(arg2, 16) * value5;
    decimal0 = (value6 + (decimal1 - (value13 + value13))) * value4;
    value13 = value13 - value6;
    decimal0 = (((decimal0 + (value13 + value13)) * value4) + value6) / value14;
done6:;
    value4 = decimal0;
    value12 = U32(value3 > value12) ? value3 : value12;
    store<F64>(arg1, 24, value12);
    value11 = U32(value4 > value11) ? value4 : value11;
    store<F64>(arg1, 16, value11);
    value10 = U32(value3 < value10) ? value3 : value10;
    store<F64>(arg1, 8, value10);
    value9 = U32(value4 < value9) ? value4 : value9;
    store<F64>(arg1, 0, value9);
    if (value16 == 1u) goto done5;
    value4 = load<F64>(frame, 8) + 0.0;
    decimal0 = value4;
    if (decimal0 != 0.0) {
        if (value4 != 1.0) {
            value3 = load<F64>(arg2, 8);
            decimal1 = load<F64>(arg2, 40);
            value6 = load<F64>(arg2, 24) * value5;
            decimal0 = (value3 + (decimal1 - (value6 + value6))) * value4;
            value6 = value6 - value3;
            value8 = (((value8 * value4) + value7) * value4) + 1.0;
            value3 = (((decimal0 + (value6 + value6)) * value4) + value3) / value8;
            value7 = load<F64>(arg2, 0);
            decimal1 = load<F64>(arg2, 32);
            value5 = load<F64>(arg2, 16) * value5;
            decimal0 = (value7 + (decimal1 - (value5 + value5))) * value4;
            value5 = value5 - value7;
            decimal0 = (((decimal0 + (value5 + value5)) * value4) + value7) / value8;
            goto done9;
        }
        value3 = load<F64>(arg2, 40);
        decimal0 = load<F64>(arg2, 32);
        goto done9;
    }
    value3 = load<F64>(arg2, 8);
    decimal0 = load<F64>(arg2, 0);
done9:;
    value4 = decimal0;
    store<F64>(arg1, 24, (U32(value3 > value12) ? value3 : value12));
    store<F64>(arg1, 16, (U32(value4 > value11) ? value4 : value11));
    store<F64>(arg1, 8, (U32(value3 < value10) ? value3 : value10));
    store<F64>(arg1, 0, (U32(value4 < value9) ? value4 : value9));
done5:;
    clientmem::popframe(frame, 32);
}

// 原函式 1853
U32 recordwriters1853(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2;
    F64 decimal2;
    value6 = load<U32>(arg1, 56);
    value4 = value6;
    word0 = value4;
    do {
        if (load<U32>(value4, 32) == arg2) goto done3;
        value4 = load<U32>(value4, 56);
        word0 = value4;
    } while (word0 != arg1);
    value4 = arg1;
    do {
        value4 = load<U32>(value4, 20);
        word0 = value4;
        if (word0 == arg1) goto done3;
        value5 = load<U32>(value4, 16);
        word0 = value5;
    } while (load<U32>(word0, 32) != arg2);
    if (!arg4) {
        arg3 = 0u;
        arg4 = load<U32>(arg1, 64);
        value4 = load<U32>(arg4, 20);
        word0 = value4;
        if (word0 == arg4) goto done2;
        do {
            if (load<U8>(value4, 24)) goto done9;
            value7 = load<U32>(value4, 16);
            if (load<U32>(value7, 32) != arg2) goto done9;
            if (value4 != value7) goto done9;
            decimal2 = load<F64>(value5, 0);
            word2 = decimal2 < load<F64>(value4, 0);
            value5 = load<U32>((word2 ? value5 : value4), 16u);
            word0 = value5;
            if (load<F64>(word0, 0) != 1.0) goto done6;
            goto done2;
        done9:;
            value4 = load<U32>(value4, 20);
            word0 = value4;
        } while (word0 != arg4);
        goto done2;
    }
    if (arg3) {
        value5 = load<U32>(value5, 44);
        if (value5) goto done6;
        return 0u;
    }
    arg3 = 0u;
    if (load<F64>(value5, 0) == 1.0) goto done2;
done6:;
    value4 = arg1;
    do {
        value4 = load<U32>(value4, 56);
        word1 = value4;
        if (!(arg1 != word1)) goto branch12;
    } while (value4 != value5);
branch12:;
    if (arg1 != value4) goto done3;
    arg2 = load<U32>(value5, 56);
    store<U32>(value5, 56, value6);
    store<U32>(arg1, 56, arg2);
done3:;
    arg3 = 1u;
done2:;
    return arg3;
}

// 原函式 1854
U32 recordwriters1854(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    F64 value13 = 0, value14 = 0;
    if (!input) {
        return 1u;
    }
    do {
        value9 = 0u;
        word0 = load<U32>(input, 4);
        value2 = load<U32>(word0, 16);
        if (load<F64>(value2, 0) == 1.0) goto done4;
        if (load<U8>(value2, 24)) goto done4;
        value1 = load<U32>(input, 16);
        value7 = load<U32>(value1, 16);
        word0 = value7;
        if (load<U8>(word0, 24)) goto done4;
        value4 = load<U32>(input, 12);
        value5 = load<U32>(value4, 16);
        value13 = load<F64>(value4, 0);
        value8 = value13 > load<F64>(value1, 0);
        value6 = value8 ? value7 : value5;
        if (load<F64>(value6, 0) == 1.0) goto done4;
        word0 = load<U32>(input, 8);
        value4 = load<U32>(word0, 16);
        value3 = value2;
        do {
            value3 = load<U32>(value3, 56);
            if (!(value2 != value3)) goto branch6;
        } while (value3 != value6);
    branch6:;
        value1 = value4;
        if (value2 == value3) {
            value1 = load<U32>(value6, 56);
            store<U32>(value6, 56, load<U32>(value2, 56));
            store<U32>(value2, 56, value1);
            value1 = value4;
        }
        value7 = value8 ? value5 : value7;
        do {
            value1 = load<U32>(value1, 36);
            if (!(value4 != value1)) goto branch9;
        } while (value1 != value7);
    branch9:;
        if (value1 == value4) {
            value1 = load<U32>(value7, 36);
            store<U32>(value7, 36, load<U32>(value4, 36));
            store<U32>(value4, 36, value1);
        }
        value10 = load<U32>(value6, 32);
        value11 = load<U32>(value2, 32);
        value3 = load<U32>(value2, 64);
        if (value3 == value4) goto done12;
        value12 = load<U32>(value5, 32);
    repeat13:;
        value1 = load<U32>(value3, 20);
        if (value1 == value3) goto done4;
        do {
            if (load<U8>(value1, 24)) goto done15;
            value5 = load<U32>(value1, 16);
            word0 = value5;
            if (load<U32>(word0, 32) != value12) goto done15;
            if (value1 != value5) goto done15;
            value5 = 0u;
            value14 = load<F64>(value1, 0);
            if (value8 == U32(!U32(value13 > value14))) goto done11;
            if (value3 == value4) goto done12;
            if (load<F64>(value3, 0) == 1.0) goto done11;
            value3 = load<U32>(value3, 64);
            value13 = value14;
            goto repeat13;
        done15:;
            value1 = load<U32>(value1, 20);
            word0 = value1;
        } while (word0 != value3);
        goto done4;
    done12:;
        value5 = 1u;
    done11:;
        do {
            value2 = load<U32>(value2, 64);
            if (!(value4 != value2)) goto branch17;
            if (load<F64>(value2, 0) == 1.0) goto done4;
        } while (recordwriters1853(value2, value10, value8, value5));
        goto done4;
    branch17:;
        do {
            value6 = load<U32>(value6, 64);
            if (!(value7 != value6)) goto branch19;
            if (load<F64>(value6, 0) == 1.0) goto done4;
        } while (recordwriters1853(value6, value11, value8, value5));
        goto done4;
    branch19:;
        value9 = 1u;
        input = load<U32>(input, 0);
    } while (input);
done4:;
    return value9;
}

// 原函式 1856
U32 recordwriters1856(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(160);
    switch (load<U32>(arg2, 48)) {
        case 0: goto done5;
        case 1: goto done5;
        case 2: goto done4;
        default: goto done3;
    }
done5:;
    word0 = recordwriters519(arg1, arg2, arg3, ((arg4 + 1u) >> 1));
    goto done2;
done4:;
    recordwriters1868(arg1, arg2, arg3, 3u);
    goto done2;
done3:;
    switch (load<U32>(arg1, 304)) {
        case 0: goto done7;
        case 1: goto done9;
        default: goto done8;
    }
done9:;
    word0 = load<U32>(arg1, 300);
    value5 = U32(load<U8>(word0, 0));
    word1 = recordwriters1165(frame, arg2, arg3, arg4);
    word0 = browserhooks697(arg1, word1, 1u);
    if (value5) {
        goto done2;
    done8:;
        word1 = recordwriters1165(frame, arg2, arg3, arg4);
        word0 = browserhooks697(arg1, word1, 1u);
        goto done2;
    done7:;
        word1 = recordwriters1165(frame, arg2, arg3, arg4);
        word0 = browserhooks697(arg1, word1, 1u);
    }
    store<U8>(arg1, 404, 2u);
    store<U8>(arg1, 406, arg3);
    store<U8>(arg1, 405, (arg4 & 7u));
    switch (arg3) {
        case 0: goto done10;
        case 1: goto done11;
        default: goto done12;
    }
done12:;
    __builtin_trap();
done11:;
    arg3 = 1u;
done10:;
    store<U32>(arg1, 392, arg3);
done2:;
    clientmem::popframe(frame, 160);
    return arg1;
}

// 原函式 1858
U32 recordwriters1858(U32 arg1, U32 arg2, U32 arg3, F64 arg4, F64 arg5, F64 arg6, F64 arg7, U32 arg8) {
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, decimal0, decimal1;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, word0, word1, word2;
    F32 value21 = 0, value22 = 0, real0;
    value15 = load<U32>(arg2, 196);
    word0 = value15;
    value12 = load<U32>(arg3, 196);
    if (S32(word0) < S32(value12)) {
        value13 = arg2;
        value14 = arg3;
        goto done2;
    }
    do {
        value14 = arg2;
        arg2 = arg3;
        value9 = arg6;
        value8 = arg7;
        arg3 = value15;
        word0 = arg3;
        value15 = value12;
        if (S32(word0) > S32(value15)) goto done6;
        value18 = (arg3 - U32(S32((arg3 + 1u)) >> (2 & 31))) << 1;
        value16 = value18 + 2u;
        if (S32(value16) <= 0) goto done5;
        value13 = load<U32>(value14, 164);
        arg3 = load<U32>(arg2, 164);
        value12 = 0u;
        value17 = 1u;
    repeat8:;
        value21 = load<F32>(value13, 0);
        real0 = value21;
        value22 = load<F32>(arg3, 0);
        if (real0 < value22) goto done5;
        if (!(value21 > value22)) {
            value21 = load<F32>(value13, 4);
            real0 = value21;
            value22 = load<F32>(arg3, 4);
            if (real0 < value22) goto done5;
            if (!U32(value21 > value22)) {
                arg3 = arg3 + 8u;
                value13 = value13 + 8u;
                value19 = value12 + 2u;
                value17 = U32(S32(value19) < S32(value16));
                value20 = U32(value12 == value18);
                value12 = value19;
                if (value20) goto done5;
                goto repeat8;
            }
            if (S32((value12 | 1u)) >= S32(value16)) goto done5;
            goto done6;
        }
        if (!value17) goto done5;
    done6:;
        arg3 = value8 > value9;
        arg7 = arg3 ? arg5 : arg4;
        arg6 = arg3 ? arg4 : arg5;
        arg5 = arg3 ? value8 : value9;
        arg4 = arg3 ? value9 : value8;
        value13 = arg2;
        arg3 = value14;
        value12 = load<U32>(arg3, 196);
        word1 = value12;
    } while (S32(value15) >= S32(word1));
    goto done2;
done5:;
    value13 = value14;
    value14 = arg2;
    arg6 = value9;
    arg7 = value8;
done2:;
    arg2 = arg6 > arg7;
    value9 = arg2 ? arg6 : arg7;
    arg6 = arg2 ? arg7 : arg6;
    if (arg2) {
        do {
            arg3 = load<U32>(arg1, 4);
            word0 = load<U32>(arg3, 16);
            if (load<U32>(word0, 32) != value13) goto done14;
            value12 = load<U32>(arg1, 12);
            word0 = load<U32>(value12, 16);
            if (load<U32>(word0, 32) != value14) goto done14;
            arg2 = 0u;
            arg7 = load<F64>(value12, 0);
            decimal0 = arg7;
            word1 = load<U32>(arg1, 16);
            value8 = load<F64>(word1, 0);
            decimal1 = value8;
            if (decimal0 <= decimal1) goto done10;
            value10 = load<F64>(arg3, 0);
            decimal1 = value10;
            word2 = load<U32>(arg1, 8);
            value11 = load<F64>(word2, 0);
            if (U32(value11 < arg4) ? 1u : U32(decimal1 > arg5)) {
                if (value8 > value9) goto done14;
                if (arg6 > arg7) goto done14;
            }
            if (!U32(arg5 <= value11)) goto done16;
            if (!U32(arg4 >= value10)) goto done16;
            if (!U32(arg7 >= value9)) goto done16;
            if (arg6 >= value8) goto done10;
        done16:;
            arg2 = load<U32>(arg8, 12);
            if (S32(arg2) < S32(load<U32>(arg8, 8))) {
                arg3 = arg2 + 1u;
                store<U32>(arg8, 12, arg3);
                goto done17;
            }
            browserhooks506(arg8, arg2, 1u, 0u);
            arg3 = load<U32>(arg8, 12);
        done17:;
            store<U32>(((load<U32>(arg8, 4) + (arg3 << 2)) - 4u), 0u, arg1);
        done14:;
            arg1 = load<U32>(arg1, 0);
        } while (arg1);
        goto done11;
    }
    do {
        arg2 = load<U32>(arg1, 4);
        word0 = load<U32>(arg2, 16);
        if (load<U32>(word0, 32) != value13) goto done20;
        arg3 = load<U32>(arg1, 12);
        word0 = load<U32>(arg3, 16);
        if (load<U32>(word0, 32) != value14) goto done20;
        arg7 = load<F64>(arg3, 0);
        word0 = load<U32>(arg1, 16);
        value8 = load<F64>(word0, 0);
        value10 = load<F64>(arg2, 0);
        decimal1 = value10;
        word2 = load<U32>(arg1, 8);
        value11 = load<F64>(word2, 0);
        if (U32(value11 < arg4) ? 1u : U32(decimal1 > arg5)) {
            if (arg7 > value9) goto done20;
            if (arg6 > value8) goto done20;
        }
        if (!U32(arg5 <= value11)) goto done22;
        if (!U32(arg4 >= value10)) goto done22;
        if (!U32(value8 >= value9)) goto done22;
        if (!U32(arg6 >= arg7)) goto done22;
        return 0u;
    done22:;
        arg2 = load<U32>(arg8, 12);
        if (S32(arg2) < S32(load<U32>(arg8, 8))) {
            arg3 = arg2 + 1u;
            store<U32>(arg8, 12, arg3);
            goto done23;
        }
        browserhooks506(arg8, arg2, 1u, 0u);
        arg3 = load<U32>(arg8, 12);
    done23:;
        store<U32>(((load<U32>(arg8, 4) + (arg3 << 2)) - 4u), 0u, arg1);
    done20:;
        arg1 = load<U32>(arg1, 0);
    } while (arg1);
done11:;
    arg2 = 1u;
done10:;
    return arg2;
}

// 原函式 1860
U32 recordwriters1860(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F64 value5 = 0, value6 = 0, decimal0;
    U32 value7 = 0, value8 = 0, word0, word1;
    word0 = load<U32>(arg1, 4);
    decimal0 = load<F64>(word0, 0);
    if (decimal0 > load<F64>(arg2, 0)) goto done3;
    value5 = load<F64>(arg4, 0);
    value8 = load<U32>(arg1, 12);
    value6 = load<F64>(value8, 0);
    decimal0 = value6;
    word1 = load<U32>(arg1, 16);
    if (decimal0 > load<F64>(word1, 0)) {
        if (value5 > value6) goto done3;
        goto done2;
    }
    if (!U32(value5 < value6)) goto done2;
done3:;
    store<U32>(arg1, 4, arg2);
    value7 = 1u;
    store<U8>(arg2, 26, 1u);
    store<U32>(arg1, 12, arg4);
    store<U8>(arg4, 26, 1u);
    value8 = arg4;
done2:;
    word0 = load<U32>(arg1, 8);
    decimal0 = load<F64>(word0, 0);
    if (decimal0 < load<F64>(arg3, 0)) goto done6;
    value5 = load<F64>(arg5, 0);
    word0 = load<U32>(arg1, 16);
    value6 = load<F64>(word0, 0);
    if (value6 < load<F64>(value8, 0)) {
        if (value5 < value6) goto done6;
        goto done5;
    }
    if (!U32(value5 > value6)) goto done5;
done6:;
    store<U32>(arg1, 8, arg3);
    value7 = 1u;
    store<U8>(arg3, 26, 1u);
    store<U32>(arg1, 16, arg5);
    store<U8>(arg5, 26, 1u);
done5:;
    return value7;
}

// 原函式 1862
void recordwriters1862(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 magnitude;
    F64 magnitude2;
    F64 value8 = 0, value9 = 0, value10 = 0, decimal1, decimal0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    U32 word2;
    F32 value15 = 0, value16 = 0, real1, real2;
    store<U8>(arg1, 97, 1u);
    decimal1 = load<F64>(arg1, 16);
    value3 = load<F64>(arg1, 0);
    value8 = decimal1 - value3;
    store<F64>(arg1, 64, value8);
    decimal1 = load<F64>(arg1, 24);
    value5 = load<F64>(arg1, 8);
    value9 = decimal1 - value5;
    store<F64>(arg1, 72, value9);
    value11 = arg1 + 64u;
    if (arg2 == 1u) {
        store<U64>(arg1, 80, load<U64>(value11, 0));
        store<U64>(arg1, 88, load<U64>(value11, 8));
        store<U8>(arg1, 96, 0u);
        return;
    }
    value7 = load<F64>(arg1, 32) - value3;
    store<F64>(arg1, 80, value7);
    value6 = load<F64>(arg1, 40) - value5;
    store<F64>(arg1, 88, value6);
    value12 = arg2 + 1u;
    value13 = S32(value12) >> (2 & 31);
    if (S32(arg2) >= S32(value13)) {
        value13 = value12 - value13;
        value12 = 0u;
        do {
            value14 = arg1 + (value12 << 4);
            value4 = load<F64>(value14, 8);
            value10 = U32(value4 < 0.0) ? (-value4) : value4;
            value4 = load<F64>(value14, 0);
            value4 = U32(value4 < 0.0) ? (-value4) : value4;
            value4 = U32(value4 < value10) ? value10 : value4;
            value2 = U32(value2 < value4) ? value4 : value2;
            ++value12;
            word0 = value12;
        } while (word0 != value13);
        value2 = value2 * 7.62939453125e-06;
    }
    if (arg2 != 4u) {
        magnitude = __builtin_fabs(value2);
        word2 = magnitude > __builtin_fabs(value8);
        if (word2 ? 0u : U32(value8 != 0.0)) goto done5;
        word2 = __builtin_fabs(value9) < magnitude;
        if (word2 ? 0u : U32(value9 != 0.0)) goto done5;
        store<U64>(value11, 0, load<U64>(arg1, 80));
        store<U64>(value11, 8, load<U64>(arg1, 88));
        goto done5;
    }
    value3 = load<F64>(arg1, 48) - value3;
    value5 = load<F64>(arg1, 56) - value5;
    if (value8 != 0.0) goto done8;
    if (value9 != 0.0) goto done8;
    store<U64>(value11, 0, load<U64>(arg1, 80));
    store<U64>(value11, 8, load<U64>(arg1, 88));
    store<F64>(arg1, 88, value5);
    store<F64>(arg1, 80, value3);
    value6 = load<F64>(arg1, 64);
    decimal1 = value6;
    magnitude2 = __builtin_fabs(value2);
    word2 = magnitude2 > __builtin_fabs(value6);
    if (word2 ? 0u : U32(decimal1 != 0.0)) goto done7;
    value6 = load<F64>(arg1, 72);
    decimal1 = value6;
    word2 = __builtin_fabs(value6) < magnitude2;
    if (word2 ? 0u : U32(decimal1 != 0.0)) goto done7;
    store<U64>(value11, 0, load<U64>(arg1, 80));
    store<U64>(value11, 8, load<U64>(arg1, 88));
    store<U64>(arg1, 24, load<U64>(arg1, 56));
    store<U64>(arg1, 16, load<U64>(arg1, 48));
    goto done7;
done8:;
    value4 = value8 * value5;
    value15 = F32(value4);
    word0 = __builtin_fabsf(value15) <= 9.5367431640625e-07f;
    value2 = value3 * value9;
    value16 = F32(value2);
    real1 = value16;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done10;
    arg2 = __builtin_bit_cast(U32, value15);
    value12 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word0 = value12;
    arg2 = __builtin_bit_cast(U32, value16);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word0) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value12 + 16u)))) goto done10;
    decimal0 = value4 - value2;
    goto done9;
done10:;
    decimal0 = 0.0;
done9:;
    value10 = value3 * value6;
    value15 = F32(value10);
    word1 = __builtin_fabsf(value15) <= 9.5367431640625e-07f;
    value2 = value5 * value7;
    value16 = F32(value2);
    real2 = value16;
    if (word1 & U32(__builtin_fabsf(real2) <= 9.5367431640625e-07f)) goto done12;
    arg2 = __builtin_bit_cast(U32, value15);
    value12 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word1 = value12;
    arg2 = __builtin_bit_cast(U32, value16);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word1) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value12 + 16u)))) goto done12;
    decimal1 = value10 - value2;
    goto done11;
done12:;
    decimal1 = 0.0;
done11:;
    value2 = decimal1;
    if ((decimal0 * decimal1) >= 0.0) goto done5;
    decimal0 = value2;
    value7 = value7 * value9;
    value15 = F32(value7);
    word1 = __builtin_fabsf(value15) <= 9.5367431640625e-07f;
    value6 = value6 * value8;
    value16 = F32(value6);
    real2 = value16;
    if (word1 & U32(__builtin_fabsf(real2) <= 9.5367431640625e-07f)) goto done14;
    arg2 = __builtin_bit_cast(U32, value15);
    value12 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word1 = value12;
    arg2 = __builtin_bit_cast(U32, value16);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word1) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value12 + 16u)))) goto done14;
    decimal1 = value7 - value6;
    goto done13;
done14:;
    decimal1 = 0.0;
done13:;
    if ((decimal0 * decimal1) < 0.0) {
        store<U64>(value11, 0, load<U64>(arg1, 80));
        store<U64>(value11, 8, load<U64>(arg1, 88));
        store<U8>(arg1, 97, 0u);
    }
    store<F64>(arg1, 88, value5);
    store<F64>(arg1, 80, value3);
done7:;
    value7 = value3;
    value6 = value5;
done5:;
    word0 = arg1;
    value5 = load<F64>(arg1, 64) * value6;
    value15 = F32(value5);
    word1 = __builtin_fabsf(value15) <= 9.5367431640625e-07f;
    value3 = load<F64>(arg1, 72) * value7;
    value16 = F32(value3);
    real2 = value16;
    if (word1 & U32(__builtin_fabsf(real2) <= 9.5367431640625e-07f)) goto done17;
    arg2 = __builtin_bit_cast(U32, value15);
    value11 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word1 = value11;
    arg2 = __builtin_bit_cast(U32, value16);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word1) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value11 + 16u)))) goto done17;
    decimal1 = value5 - value3;
    goto done16;
done17:;
    decimal1 = 0.0;
done16:;
    store<U8>(word0, 96, U32(decimal1 != 0.0));
}

// 原函式 1863
void recordwriters1863(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, decimal0, decimal1;
    value5 = F64(load<F32>(arg2, 4));
    value6 = F64(load<F32>(arg2, 0));
    decimal0 = value6;
    if (arg4 == 0.0) goto done2;
    value4 = F64(load<F32>(arg2, 28));
    value8 = F64(load<F32>(arg2, 24));
    if (arg4 == 1.0) {
        value5 = value4;
        decimal0 = value8;
        goto done2;
    }
    value7 = arg4 * arg4;
    value9 = value7 * arg4;
    decimal0 = value9 * value4;
    value4 = 1.0 - arg4;
    value10 = value7 * (value4 * 3.0);
    decimal1 = value10 * F64(load<F32>(arg2, 20));
    value7 = value4 * value4;
    value4 = value4 * value7;
    arg4 = (value7 * 3.0) * arg4;
    value5 = decimal0 + (decimal1 + ((value4 * value5) + (arg4 * F64(load<F32>(arg2, 12)))));
    decimal1 = value10 * F64(load<F32>(arg2, 16));
    decimal0 = (value9 * value8) + (decimal1 + ((value4 * value6) + (arg4 * F64(load<F32>(arg2, 8)))));
done2:;
    value6 = decimal0;
    store<F64>(arg1, 8, value5);
    store<F64>(arg1, 0, value6);
}

// 原函式 1864
void recordwriters1864(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    value6 = F64(load<F32>(arg2, 4));
    value7 = F64(load<F32>(arg2, 0));
    decimal0 = value7;
    if (arg4 == 0.0) goto done2;
    value4 = F64(load<F32>(arg2, 20));
    value5 = F64(load<F32>(arg2, 16));
    if (arg4 == 1.0) {
        value6 = value4;
        decimal0 = value5;
        goto done2;
    }
    decimal0 = value4;
    value8 = F64(arg3);
    value4 = F64(load<F32>(arg2, 12)) * value8;
    decimal0 = ((decimal0 - (value4 + value4)) + value6) * arg4;
    value4 = value4 - value6;
    decimal0 = ((decimal0 + (value4 + value4)) * arg4) + value6;
    arg3 = arg3 + -1.0f;
    value4 = F64((arg3 + arg3));
    value4 = ((value4 - (value4 * arg4)) * arg4) + 1.0;
    value6 = decimal0 / value4;
    decimal0 = value5;
    value5 = F64(load<F32>(arg2, 8)) * value8;
    decimal0 = ((decimal0 - (value5 + value5)) + value7) * arg4;
    value5 = value5 - value7;
    decimal0 = (((decimal0 + (value5 + value5)) * arg4) + value7) / value4;
done2:;
    value7 = decimal0;
    store<F64>(arg1, 8, value6);
    store<F64>(arg1, 0, value7);
}

// 原函式 1865
void recordwriters1865(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 decimal0;
    value4 = F64(load<F32>(arg2, 4));
    value6 = F64(load<F32>(arg2, 0));
    decimal0 = value6;
    if (arg4 == 0.0) goto done2;
    value5 = F64(load<F32>(arg2, 20));
    value8 = F64(load<F32>(arg2, 16));
    if (arg4 == 1.0) {
        value4 = value5;
        decimal0 = value8;
        goto done2;
    }
    value9 = arg4 * arg4;
    decimal0 = value9 * value5;
    value7 = 1.0 - arg4;
    value5 = value7 * value7;
    arg4 = (value7 + value7) * arg4;
    value4 = decimal0 + ((value5 * value4) + (arg4 * F64(load<F32>(arg2, 12))));
    decimal0 = (value9 * value8) + ((value5 * value6) + (arg4 * F64(load<F32>(arg2, 8))));
done2:;
    value6 = decimal0;
    store<F64>(arg1, 8, value4);
    store<F64>(arg1, 0, value6);
}

// 原函式 1866
void recordwriters1866(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0;
    value4 = F64(load<F32>(arg2, 4));
    value5 = F64(load<F32>(arg2, 0));
    decimal0 = value5;
    if (arg4 == 0.0) goto done2;
    value6 = F64(load<F32>(arg2, 12));
    value7 = F64(load<F32>(arg2, 8));
    if (arg4 == 1.0) {
        value4 = value6;
        decimal0 = value7;
        goto done2;
    }
    value8 = 1.0 - arg4;
    value4 = (value8 * value4) + (value6 * arg4);
    decimal0 = (value8 * value5) + (value7 * arg4);
done2:;
    value5 = decimal0;
    store<F64>(arg1, 8, value4);
    store<F64>(arg1, 0, value5);
}

// 原函式 1868
void recordwriters1868(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0;
    frame = clientmem::pushframe(128);
    switch (load<U32>(arg1, 304)) {
        case 0: goto done4;
        case 1: goto done6;
        default: goto done5;
    }
done6:;
    word0 = load<U32>(arg1, 300);
    value5 = U32(load<U8>(word0, 0));
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    recordwriters1025(frame, (frame + 52u), arg2, arg3, arg4);
    word0 = browserhooks697(arg1, frame, 1u);
    if (value5) {
        goto done2;
    done5:;
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 0ull);
        store<U64>(frame, 16, 0ull);
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 0, 0ull);
        recordwriters1025(frame, (frame + 52u), arg2, arg3, arg4);
        word0 = browserhooks697(arg1, frame, 1u);
        goto done2;
    done4:;
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 0ull);
        store<U64>(frame, 16, 0ull);
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 0, 0ull);
        recordwriters1025(frame, (frame + 52u), arg2, arg3, arg4);
        word0 = browserhooks697(arg1, frame, 1u);
    }
    store<U8>(arg1, 404, 1u);
    store<U8>(arg1, 406, arg3);
    store<U8>(arg1, 405, (arg4 & 3u));
    switch (arg3) {
        case 0: goto done7;
        case 1: goto done8;
        default: goto done9;
    }
done9:;
    __builtin_trap();
done8:;
    arg3 = 1u;
done7:;
    store<U32>(arg1, 392, arg3);
done2:;
    clientmem::popframe(frame, 128);
}

// 原函式 1870
U32 recordwriters1870(U32 arg1, U32 arg2, F64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, decimal0;
    F64 magnitude;
    F64 decimal1;
    F32 value13 = 0, value14 = 0;
    if (arg3 != 0.0) {
        value8 = load<F64>(arg1, 128);
        value10 = load<F64>(arg2, 128);
        value9 = load<F64>(arg1, 136);
        value11 = load<F64>(arg2, 136);
        value12 = (value8 * value10) + (value9 * value11);
        if (value12 == 0.0) {
            return 1u;
        }
        arg3 = arg3 / value12;
        value9 = (__builtin_sqrt(((value8 * value8) + (value9 * value9)))) * arg3;
        magnitude = __builtin_fabs(value9);
        value8 = (__builtin_sqrt(((value10 * value10) + (value11 * value11)))) * arg3;
        decimal1 = value8;
        if (magnitude < __builtin_fabs(decimal1)) {
            arg3 = 0.0;
            word0 = load<U32>(arg1, 208);
            arg2 = load<U32>(word0, 32);
            value3 = load<U32>(arg2, 196);
            value5 = value3 - U32(S32((value3 + 1u)) >> (2 & 31));
            word0 = value5;
            if (S32(word0) <= 0) goto done5;
            value6 = load<U32>(arg2, 164);
            do {
                arg2 = value4;
                value4 = value6 + (arg2 << 3);
                value13 = load<F32>(value4, 4);
                value14 = load<F32>(value4, 0);
                value4 = arg2 + 1u;
                word0 = value4;
                if (!U32(U32(U32(U32(S32(value4) > S32(value5)) ? word0 : value5) - arg2) & 1u)) {
                    word0 = value4;
                    goto done8;
                }
                value3 = value6 + (value4 << 3);
                value8 = F64((load<F32>(value3, 0) - value14));
                decimal0 = value8 * value8;
                value8 = F64((load<F32>(value3, 4) - value13));
                value8 = decimal0 + (value8 * value8);
                arg3 = U32(arg3 < value8) ? value8 : arg3;
                word0 = arg2 + 2u;
            done8:;
                value3 = word0;
                if (S32(value4) < S32(value5)) {
                    do {
                        arg2 = value3 + 1u;
                        value7 = value6 + (arg2 << 3);
                        value8 = F64((load<F32>(value7, 0) - value14));
                        decimal0 = value8 * value8;
                        value8 = F64((load<F32>(value7, 4) - value13));
                        value8 = decimal0 + (value8 * value8);
                        value7 = value6 + (value3 << 3);
                        value10 = F64((load<F32>(value7, 0) - value14));
                        decimal1 = value10 * value10;
                        value10 = F64((load<F32>(value7, 4) - value13));
                        value10 = decimal1 + (value10 * value10);
                        arg3 = U32(arg3 < value10) ? value10 : arg3;
                        arg3 = U32(arg3 < value8) ? value8 : arg3;
                        value3 = value3 + 2u;
                    } while (S32(arg2) < S32(value5));
                }
            } while (value4 != value5);
            goto done5;
        }
        arg3 = 0.0;
        word0 = load<U32>(arg2, 208);
        arg2 = load<U32>(word0, 32);
        value3 = load<U32>(arg2, 196);
        value5 = value3 - U32(S32((value3 + 1u)) >> (2 & 31));
        word0 = value5;
        if (S32(word0) <= 0) goto done4;
        value6 = load<U32>(arg2, 164);
        do {
            arg2 = value4;
            value4 = value6 + (arg2 << 3);
            value13 = load<F32>(value4, 4);
            value14 = load<F32>(value4, 0);
            value4 = arg2 + 1u;
            word0 = value4;
            if (!U32(U32(U32(U32(S32(value4) > S32(value5)) ? word0 : value5) - arg2) & 1u)) {
                word0 = value4;
                goto done13;
            }
            value3 = value6 + (value4 << 3);
            value9 = F64((load<F32>(value3, 0) - value14));
            decimal0 = value9 * value9;
            value9 = F64((load<F32>(value3, 4) - value13));
            value9 = decimal0 + (value9 * value9);
            arg3 = U32(arg3 < value9) ? value9 : arg3;
            word0 = arg2 + 2u;
        done13:;
            value3 = word0;
            if (S32(value4) < S32(value5)) {
                do {
                    arg2 = value3 + 1u;
                    value7 = value6 + (arg2 << 3);
                    value9 = F64((load<F32>(value7, 0) - value14));
                    decimal0 = value9 * value9;
                    value9 = F64((load<F32>(value7, 4) - value13));
                    value9 = decimal0 + (value9 * value9);
                    value7 = value6 + (value3 << 3);
                    value10 = F64((load<F32>(value7, 0) - value14));
                    decimal1 = value10 * value10;
                    value10 = F64((load<F32>(value7, 4) - value13));
                    value10 = decimal1 + (value10 * value10);
                    arg3 = U32(arg3 < value10) ? value10 : arg3;
                    arg3 = U32(arg3 < value9) ? value9 : arg3;
                    value3 = value3 + 2u;
                } while (S32(arg2) < S32(value5));
            }
        } while (value4 != value5);
        goto done4;
    done5:;
        value8 = value9;
    done4:;
        decimal1 = __builtin_sqrt(arg3) / value8;
        arg3 = __builtin_fabs(decimal1);
        store<U8>(arg1, 230, U32(U32(arg3 >= 50.0) & U32(arg3 < 200.0)));
        word0 = arg3 < 50.0;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 1871
void recordwriters1871(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, real2;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F64 decimal0, decimal1;
    value5 = load<U32>(arg3, 0);
    if (S32(value5) < 0) goto done2;
    if (load<U8>(arg1, 160)) goto done2;
    if (load<U8>(arg2, 160)) goto done2;
    value11 = load<F64>(arg2, 64);
    value12 = load<F64>(arg2, 0);
    word0 = value11 == value12;
    value13 = load<F64>(arg2, 72);
    decimal1 = value13;
    value14 = load<F64>(arg2, 8);
    if (word0 & U32(decimal1 == value14)) goto done2;
    word0 = load<U32>(arg1, 208);
    word0 = load<U32>(word0, 32);
    value3 = load<U32>(word0, 196);
    word0 = value3;
    ++value3;
    value4 = S32(value3) >> (2 & 31);
    if (S32(word0) <= S32(value4)) goto done2;
    value6 = arg1 + 64u;
    value15 = load<F64>(arg2, 16) - value12;
    value16 = load<F64>(arg2, 24) - value14;
    value17 = load<F64>(arg2, 88) - value13;
    value18 = load<F64>(arg2, 80) - value11;
    value3 = value3 - value4;
    arg1 = 1u;
repeat3:;
    arg2 = value6 + (arg1 << 4);
    value9 = load<F64>(arg2, 0);
    value19 = value16 * (value9 - value11);
    value7 = F32(value19);
    value10 = load<F64>(arg2, 8);
    value20 = value15 * (value10 - value13);
    value8 = F32(value20);
    word0 = __builtin_fabsf(value8) <= 9.5367431640625e-07f;
    if (word0 & U32(__builtin_fabsf(value7) <= 9.5367431640625e-07f)) goto done5;
    arg2 = __builtin_bit_cast(U32, value8);
    value4 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word0 = value4;
    arg2 = __builtin_bit_cast(U32, value7);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word0) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value4 + 16u)))) goto done5;
    decimal0 = value20 - value19;
    goto done4;
done5:;
    decimal0 = 0.0;
done4:;
    value10 = value18 * (value10 - value14);
    value8 = F32(value10);
    word1 = __builtin_fabsf(value8) <= 9.5367431640625e-07f;
    value9 = value17 * (value9 - value12);
    value7 = F32(value9);
    real2 = value7;
    if (word1 & U32(__builtin_fabsf(real2) <= 9.5367431640625e-07f)) goto done7;
    arg2 = __builtin_bit_cast(U32, value8);
    value4 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word1 = value4;
    arg2 = __builtin_bit_cast(U32, value7);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word1) < S32((arg2 + 16u))) & U32(S32(arg2) < S32((value4 + 16u)))) goto done7;
    decimal1 = value10 - value9;
    goto done6;
done7:;
    decimal1 = 0.0;
done6:;
    if (!U32((decimal0 * decimal1) < 0.0)) {
        ++arg1;
        word0 = arg1;
        if (word0 == value3) goto done2;
        goto repeat3;
    }
    store<U32>(arg3, 0, (value5 ^ 1u));
done2:;
}

// 原函式 1872
U32 recordwriters1872(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word3, word4;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg2, 200);
    store<U64>(arg1, 64, load<U64>(arg1, 0));
    store<U64>(arg1, 120, load<U64>(arg1, 56));
    store<U64>(arg1, 112, load<U64>(arg1, 48));
    store<U64>(arg1, 104, load<U64>(arg1, 40));
    store<U64>(arg1, 96, load<U64>(arg1, 32));
    store<U64>(arg1, 88, load<U64>(arg1, 24));
    store<U64>(arg1, 80, load<U64>(arg1, 16));
    store<U64>(arg1, 72, load<U64>(arg1, 8));
    store<U64>(arg2, 120, load<U64>(arg2, 56));
    store<U64>(arg2, 112, load<U64>(arg2, 48));
    store<U64>(arg2, 104, load<U64>(arg2, 40));
    store<U64>(arg2, 96, load<U64>(arg2, 32));
    store<U64>(arg2, 88, load<U64>(arg2, 24));
    store<U64>(arg2, 80, load<U64>(arg2, 16));
    store<U64>(arg2, 72, load<U64>(arg2, 8));
    store<U64>(arg2, 64, load<U64>(arg2, 0));
    store<U64>(arg2, 64, load<U64>(arg1, 64));
    store<U64>(arg2, 72, load<U64>(arg1, 72));
    store<U64>(value2, 120, load<U64>(value2, 56));
    store<U64>(value2, 112, load<U64>(value2, 48));
    store<U64>(value2, 104, load<U64>(value2, 40));
    store<U64>(value2, 96, load<U64>(value2, 32));
    store<U64>(value2, 88, load<U64>(value2, 24));
    store<U64>(value2, 80, load<U64>(value2, 16));
    store<U64>(value2, 72, load<U64>(value2, 8));
    store<U64>(value2, 64, load<U64>(value2, 0));
    store<U64>(value2, 64, load<U64>(arg1, 64));
    store<U64>(value2, 72, load<U64>(arg1, 72));
    if (load<U8>(arg2, 227)) {
        word0 = 1u;
        if (!recordwriters1374(arg2)) goto done2;
    }
    if (load<U8>(arg1, 227)) {
        word0 = 1u;
        if (!recordwriters1374(arg1)) goto done2;
    }
    if (load<U8>(value2, 227)) {
        word0 = 1u;
        if (!recordwriters1374(value2)) goto done2;
    }
    value5 = load<U32>(arg1, 220);
    value4 = load<U32>(value2, 220);
    value3 = load<U32>(arg2, 220);
    value7 = value5 & (value4 | value3);
    if (!(value3 & value4)) {
        if (value7) goto done7;
        arg1 = load<S8>(arg1, 224);
        value2 = load<S8>(value2, 224);
        arg2 = load<S8>(arg2, 225);
        word0 = U32(S32(arg1) > S32(value2)) ^ U32(U32(S32(arg2) > S32(value2)) ^ U32(S32(arg1) > S32(arg2)));
        goto done2;
    }
    value4 = indirect1373(arg2, value2);
    if (!U32(U32(!value7) & U32(S32(value4) >= 0))) {
        value5 = load<U32>(arg1, 220);
        value3 = load<U32>(arg2, 220);
        goto done6;
    }
    word0 = !value4;
    goto done2;
done7:;
    word3 = load<U8>(value2, 224);
    value4 = (word3 - U32(load<U8>(arg2, 224))) & 31u;
    value4 = U32(U32(value4 > 20u) ? 0u : U32(U32(value4 > 11u) ? 4294967295u : 1u));
done6:;
    if (value3 & value5) {
        value3 = indirect1373(arg2, arg1);
        value5 = load<U32>(arg1, 220);
        goto done10;
    }
    word3 = load<U8>(arg1, 224);
    value3 = (word3 - U32(load<U8>(arg2, 224))) & 31u;
    value3 = U32(U32(value3 > 20u) ? 0u : U32(U32(value3 > 11u) ? 4294967295u : 1u));
done10:;
    store<U32>(frame, 12, value3);
    word0 = frame;
    if (value5 & load<U32>(value2, 220)) {
        word1 = indirect1373(arg1, value2);
        goto done12;
    }
    word4 = load<U8>(value2, 224);
    value3 = (word4 - U32(load<U8>(arg1, 224))) & 31u;
    word1 = U32(value3 > 20u) ? 0u : U32(U32(value3 > 11u) ? 4294967295u : 1u);
done12:;
    store<U32>(word0, 8, word1);
    recordwriters1871(arg1, arg2, (frame + 12u));
    recordwriters1871(arg1, value2, (frame + 8u));
    value5 = load<U32>(frame, 8);
    value3 = load<U32>(frame, 12);
    if (S32(value4) < 0) goto done14;
    if (S32(value3) < 0) goto done14;
    if (S32(value5) < 0) goto done14;
    word0 = (value4 ? (value3 & value5) : (value3 | value5)) != 0u;
    goto done2;
done14:;
    if (!(value3 | value4)) {
        word0 = load<S8>(arg1, 224);
        arg1 = word0 - U32(load<S8>(arg2, 224));
        word0 = arg1;
        arg1 = S32(arg1) >> (31 & 31);
        word0 = ((word0 ^ arg1) - arg1) > 7u;
        goto done2;
    }
    if (value3 != 1u) goto done16;
    if (value5) goto done16;
    word0 = load<S8>(value2, 224);
    arg1 = word0 - U32(load<S8>(arg1, 224));
    word0 = arg1;
    arg1 = S32(arg1) >> (31 & 31);
    word0 = ((word0 ^ arg1) - arg1) > 7u;
    goto done2;
done16:;
    if (value4 != 1u) goto done17;
    if (value5 != 1u) goto done17;
    word0 = load<S8>(value2, 224);
    arg1 = word0 - U32(load<S8>(arg2, 224));
    word0 = arg1;
    arg1 = S32(arg1) >> (31 & 31);
    word0 = ((word0 ^ arg1) - arg1) > 7u;
    goto done2;
done17:;
    if (load<U8>(arg1, 226)) goto done20;
    if (load<U8>(arg2, 226)) goto done20;
    if (!load<U8>(value2, 226)) goto done18;
    if (!(!load<U8>(arg1, 160))) {
        goto done18;
    done20:;
        if (load<U8>(arg1, 160)) goto done18;
    }
    if (load<U8>(arg2, 160)) goto done18;
    if (load<U8>(value2, 160)) goto done18;
    value9 = load<F64>(arg2, 0);
    value10 = load<F64>(value2, 0);
    value11 = load<F64>(arg2, 8);
    value12 = load<F64>(value2, 8);
    value7 = U32(value9 == value10) & U32(value11 == value12);
    value13 = load<F64>(arg1, 0);
    word1 = value9 == value13;
    value9 = load<F64>(arg1, 8);
    word0 = value7 + U32(word1 & U32(value11 == value9));
    value8 = U32(value10 == value13) & U32(value9 == value12);
    if ((word0 + value8) != 1u) goto done18;
    if (value7) {
        arg2 = recordwriters935(arg2, arg1);
        if ((arg2 ^ recordwriters935(value2, arg1)) != 1u) goto done18;
        word0 = arg2 != 0u;
        goto done2;
    }
    if (value8) {
        word0 = recordwriters935(arg1, arg2);
        arg1 = recordwriters935(value2, arg2);
        if ((word0 ^ arg1) != 1u) goto done18;
        word0 = arg1 != 0u;
        goto done2;
    }
    arg1 = recordwriters935(value2, arg1);
    if ((arg1 ^ recordwriters935(arg2, value2)) != 1u) goto done18;
    word0 = arg1 != 0u;
    goto done2;
done18:;
    word0 = !value4;
    if (S32(value4) >= 0) goto done2;
    word0 = value5 != 0u;
    if (S32(value3) < 0) goto done2;
    word0 = value3 != 0u;
done2:;
    value3 = word0;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 1873
void recordwriters1873(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    value2 = U32(load<U8>(arg1, 454)) - 1u;
    store<U8>(arg1, 454, value2);
    value2 = (value2 & 255u) - arg2;
    if (S32(value2) > 0) {
        value3 = arg2 + 1u;
        word0 = buffers447((arg1 + (arg2 << 4)), (arg1 + (value3 << 4)), (value2 << 4));
        value4 = arg1 + 240u;
        value5 = arg2 << 3;
        value3 = value3 << 3;
        value2 = value2 << 3;
        word0 = buffers447((value4 + value5), (value4 + value3), value2);
        value4 = arg1 + 344u;
        word0 = buffers447((value4 + value5), (value3 + value4), value2);
        value2 = load<U16>(arg1, 448);
        arg2 = 1u << (arg2 & 31);
        value3 = 0u - arg2;
        arg2 = arg2 & value2;
        store<U16>(arg1, 448, (value2 - ((value3 & (value2 >> 1)) + arg2)));
        word0 = arg1;
        arg1 = load<U16>(arg1, 450);
        store<U16>(word0, 450, (arg1 - (((arg1 >> 1) & value3) + arg2)));
    }
}

// 原函式 1875
U32 recordwriters1875(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal0;
    F64 decimal1, decimal2;
    U32 frame = 0, value9 = 0, value10 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, arg2);
    store<U8>(arg1, 455, 4u);
    value10 = arg1 + 240u;
    arg3 = recordwriters1380(frame, value10);
    store<U8>(arg1, 454, arg3);
    if (!(arg3 & 255u)) {
        goto done2;
    }
    arg3 = 0u;
    do {
        value4 = load<F64>((value10 + (arg3 << 3)), 0u);
        if (value4 == 0.0) {
            value4 = load<F64>(arg2, 8);
            decimal0 = load<F64>(arg2, 0);
            goto done5;
        }
        if (value4 == 1.0) {
            value4 = load<F64>(arg2, 56);
            decimal0 = load<F64>(arg2, 48);
            goto done5;
        }
        value3 = value4 * value4;
        value5 = value3 * value4;
        decimal0 = value5 * load<F64>(arg2, 56);
        decimal1 = value3;
        value3 = 1.0 - value4;
        value6 = decimal1 * (value3 * 3.0);
        decimal1 = value6 * load<F64>(arg2, 40);
        decimal2 = value3;
        value3 = value3 * value3;
        value7 = decimal2 * value3;
        decimal2 = value7 * load<F64>(arg2, 8);
        value3 = (value3 * 3.0) * value4;
        value4 = decimal0 + (decimal1 + (decimal2 + (value3 * load<F64>(arg2, 24))));
        decimal0 = value5 * load<F64>(arg2, 48);
        decimal1 = value6 * load<F64>(arg2, 32);
        decimal2 = value7 * load<F64>(arg2, 0);
        decimal0 = decimal0 + (decimal1 + (decimal2 + (value3 * load<F64>(arg2, 16))));
    done5:;
        value3 = decimal0;
        value9 = arg1 + (arg3 << 4);
        store<F64>(value9, 8, value4);
        store<F64>(value9, 0, value3);
        ++arg3;
        word0 = arg3;
        value9 = load<U8>(arg1, 454);
        word1 = value9;
    } while (word0 < word1);
done2:;
    clientmem::popframe(frame, 16);
    return value9;
}

// 原函式 1880
U32 recordwriters1880(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, wide1, wide2;
    F32 real3;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(arg2, 56);
    if (!(S32(value3) > 0)) goto branch3;
    value7 = arg1 + 256u;
    value4 = arg1 + 300u;
    value10 = load<U32>(arg2, 52);
    value8 = value10 + value3;
    word0 = load<U32>(arg2, 36);
    value3 = word0 + (load<U32>(arg2, 40) << 3);
    word0 = load<U32>(arg2, 44);
    value9 = word0 + (load<U32>(arg2, 48) << 2);
    arg2 = 0u;
    value5 = 1u;
repeat4:;
    --value8;
    value6 = U32(load<U8>(value8, 0));
    if (!value5) goto done5;
    value3 = value3 - 8u;
    store<U64>(frame, 0, load<U64>(value3, 0));
    value5 = load<U32>(arg1, 304);
    if (!value5) goto done6;
    word0 = (value5 + load<U32>(value4, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done6;
    value5 = load<U32>(arg1, 260);
    if (!value5) goto done2;
    word0 = (load<U32>(value7, 0) + (value5 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(frame, 0));
    goto done5;
done6:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value7, frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(value4, (frame + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
done5:;
    value3 = value3 - (U32(load<U8>((value6 + 4559958u), 0u)) << 3);
    value5 = 0u;
    switch (value6) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done12;
        case 3: goto done11;
        case 4: goto done10;
        case 5: goto done9;
        default: goto done8;
    }
done14:;
    if (!arg2) goto done15;
    arg2 = load<U32>(arg1, 304);
    if (!arg2) goto done15;
    word0 = (arg2 + load<U32>(value4, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done15;
    recordwriters387(arg1);
    store<U8>(frame, 0, 5u);
    browserhooks380(value4, frame);
done15:;
    value3 = value3 + 8u;
    arg2 = 0u;
    value5 = 1u;
    goto done8;
done13:;
    store<U64>(frame, 0, load<U64>(value3, 0));
    recordwriters387(arg1);
    browserhooks395(value7, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value4, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done8;
done12:;
    value11 = load<U64>(value3, 8);
    value12 = load<U64>(value3, 0);
    recordwriters387(arg1);
    value6 = browserhooks421(value7, 2u);
    store<U64>(value6, 8, value12);
    store<U64>(value6, 0, value11);
    store<U8>(frame, 0, 2u);
    browserhooks380(value4, frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done8;
done11:;
    wide1 = load<U64>(value3, 8);
    wide2 = load<U64>(value3, 0);
    value9 = value9 - 4u;
    real3 = load<F32>(value9, 0);
    word0 = browserhooks642(arg1, wide1, wide2, real3);
    goto done8;
done10:;
    value11 = load<U64>(value3, 16);
    value12 = load<U64>(value3, 8);
    value13 = load<U64>(value3, 0);
    recordwriters387(arg1);
    value6 = browserhooks421(value7, 3u);
    store<U64>(value6, 16, value13);
    store<U64>(value6, 8, value12);
    store<U64>(value6, 0, value11);
    store<U8>(frame, 0, 4u);
    browserhooks380(value4, frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
    goto done8;
done9:;
    arg2 = 1u;
done8:;
    if (value8 > value10) goto repeat4;
branch3:;
    clientmem::popframe(frame, 16);
    return arg1;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1882
U32 recordwriters1882(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal0, decimal1, decimal2;
    F64 magnitude;
    F64 rootvalue;
    U32 value11 = 0, frame = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, word0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, real0;
    frame = clientmem::pushframe(80);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, arg2);
    store<U8>(arg1, 455, 4u);
    value13 = load<U8>(arg1, 456);
    store<U8>(frame, 12, value13);
    value5 = load<F64>(arg2, 8);
    value4 = load<F64>(arg3, 8);
    value8 = load<F64>(arg2, 0);
    decimal0 = value8;
    value3 = load<F64>(arg3, 0);
    decimal1 = value3;
    if (decimal0 == decimal1) {
        if (value4 == value5) goto done3;
    }
    if (value8 != load<F64>(arg3, 16)) goto done2;
    value6 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done2;
done3:;
    word0 = recordwriters433(arg1, 0.0, value6, arg2);
    value4 = load<F64>(arg3, 8);
    value3 = load<F64>(arg3, 0);
done2:;
    value5 = load<F64>(arg2, 56);
    value11 = arg2 + 48u;
    value6 = load<F64>(value11, 0);
    decimal1 = value6;
    if (value3 == decimal1) {
        value3 = 0.0;
        if (value4 == value5) goto done6;
    }
    if (value6 != load<F64>(arg3, 16)) goto done5;
    value3 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done5;
done6:;
    word0 = recordwriters433(arg1, 1.0, value3, value11);
done5:;
    if (value13) {
        value13 = load<U8>(arg1, 454);
        if (value13) {
            if (load<F64>(arg1, 240) == 0.0) goto done11;
        }
        decimal1 = load<F64>(arg2, 0);
        decimal2 = load<F64>(arg2, 8);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (!U32(decimal0 < 0.0)) {
            word0 = recordwriters433(arg1, 0.0, value3, arg2);
            value13 = U32(load<U8>(arg1, 454));
        }
        if (value13) {
        done11:;
            if ((load<F64>(((value13 << 3) + arg1), 232u)) == 1.0) goto done9;
        }
        decimal1 = load<F64>(arg2, 48);
        decimal2 = load<F64>(arg2, 56);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (decimal0 < 0.0) goto done9;
        word0 = recordwriters433(arg1, 1.0, value3, value11);
    done9:;
        recordreaders1384(frame);
    }
    value14 = recordwriters1380(frame, (frame + 48u));
    if (!(S32(value14) > 0)) goto branch14;
    value13 = 0u;
    do {
        value3 = load<F64>(((frame + 48u) + (value13 << 3)), 0u);
        store<F64>(frame, 40, value3);
        arg2 = load<U32>(frame, 0);
        if (value3 == 0.0) {
            value3 = load<F64>(arg2, 8);
            decimal0 = load<F64>(arg2, 0);
            goto done16;
        }
        if (value3 == 1.0) {
            value3 = load<F64>(arg2, 56);
            decimal0 = load<F64>(arg2, 48);
            goto done16;
        }
        value4 = value3 * value3;
        value5 = value4 * value3;
        decimal0 = value5 * load<F64>(arg2, 56);
        decimal1 = value4;
        value4 = 1.0 - value3;
        value6 = decimal1 * (value4 * 3.0);
        decimal1 = value6 * load<F64>(arg2, 40);
        decimal2 = value4;
        value4 = value4 * value4;
        value8 = decimal2 * value4;
        decimal2 = value8 * load<F64>(arg2, 8);
        value4 = (value4 * 3.0) * value3;
        value3 = decimal0 + (decimal1 + (decimal2 + (value4 * load<F64>(arg2, 24))));
        decimal0 = value5 * load<F64>(arg2, 48);
        decimal1 = value6 * load<F64>(arg2, 32);
        decimal2 = value8 * load<F64>(arg2, 0);
        decimal0 = decimal0 + (decimal1 + (decimal2 + (value4 * load<F64>(arg2, 16))));
    done16:;
        value4 = decimal0;
        word0 = frame;
        arg1 = load<U32>(frame, 4);
        decimal1 = load<F64>(arg1, 16);
        value5 = load<F64>(arg1, 0);
        value6 = decimal1 - value5;
        magnitude = __builtin_fabs(value6);
        decimal2 = load<F64>(arg1, 24);
        value8 = load<F64>(arg1, 8);
        value7 = decimal2 - value8;
        decimal2 = value7;
        if (magnitude > __builtin_fabs(decimal2)) {
            decimal1 = (value4 - value5) / value6;
            goto done19;
        }
        decimal1 = (value3 - value8) / value7;
    done19:;
        store<F64>(word0, 32, decimal1);
        if (!(recordwriters1383(frame, (frame + 40u), (frame + 32u), (frame + 16u), 0u))) goto done21;
        value8 = load<F64>(frame, 40);
        arg3 = load<U32>(frame, 8);
        if (load<U8>(arg3, 454)) {
            arg1 = 0u;
            value5 = load<F64>(frame, 24);
            value20 = F32(value5);
            value11 = __builtin_bit_cast(U32, value20);
            value15 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
            value16 = value15 + 256u;
            value6 = load<F64>(frame, 16);
            value21 = F32(value6);
            value11 = __builtin_bit_cast(U32, value21);
            value17 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
            value18 = value17 + 256u;
            value22 = __builtin_fabsf(value20);
            value21 = __builtin_fabsf(value21);
            do {
                value11 = arg3 + (arg1 << 4);
                if (load<F64>(value11, 0) != value6) goto done24;
                if (load<F64>(value11, 8) != value5) goto done24;
                value3 = load<F64>((arg3 + (arg1 << 3)), 240u);
                decimal0 = value3;
                if (decimal0 == value8) goto done21;
                value3 = (value8 + value3) * 0.5;
                decimal0 = value3;
                if (decimal0 == 0.0) {
                    value4 = load<F64>(arg2, 8);
                    decimal0 = load<F64>(arg2, 0);
                    goto done25;
                }
                if (value3 == 1.0) {
                    value4 = load<F64>(arg2, 56);
                    decimal0 = load<F64>(arg2, 48);
                    goto done25;
                }
                value4 = value3 * value3;
                value7 = value4 * value3;
                decimal0 = value7 * load<F64>(arg2, 56);
                decimal1 = value4;
                value4 = 1.0 - value3;
                value9 = decimal1 * (value4 * 3.0);
                decimal1 = value9 * load<F64>(arg2, 40);
                decimal2 = value4;
                value4 = value4 * value4;
                value10 = decimal2 * value4;
                decimal2 = value10 * load<F64>(arg2, 8);
                value3 = (value4 * 3.0) * value3;
                value4 = decimal0 + (decimal1 + (decimal2 + (value3 * load<F64>(arg2, 24))));
                decimal0 = value7 * load<F64>(arg2, 48);
                decimal1 = value9 * load<F64>(arg2, 32);
                decimal2 = value10 * load<F64>(arg2, 0);
                decimal0 = decimal0 + (decimal1 + (decimal2 + (value3 * load<F64>(arg2, 16))));
            done25:;
                value3 = decimal0;
                value7 = decimal0 - value6;
                word0 = __builtin_fabs(value7) < 1.1920928955078125e-07;
                if (word0 & U32((__builtin_fabs((value4 - value5))) < 1.1920928955078125e-07)) goto done21;
                value20 = F32(value3);
                real0 = value20;
                if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value21 <= 6.103515625e-05f))) {
                    value11 = __builtin_bit_cast(U32, value20);
                    value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                    if (S32(value11) >= S32(value18)) goto done24;
                    if (S32(value17) >= S32((value11 + 256u))) goto done24;
                }
                value20 = F32(value4);
                real0 = value20;
                if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value22 <= 6.103515625e-05f))) {
                    value11 = __builtin_bit_cast(U32, value20);
                    value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                    if (S32(value11) >= S32(value16)) goto done24;
                    if (S32(value15) >= S32((value11 + 256u))) goto done24;
                }
                decimal0 = value7 * value7;
                value7 = value4 - value5;
                rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
                value7 = U32(value3 > value6) ? value6 : value3;
                value7 = U32(value4 < value7) ? value4 : value7;
                value7 = -(U32(value5 < value7) ? value5 : value7);
                value3 = U32(value3 < value6) ? value6 : value3;
                value3 = U32(value3 < value4) ? value4 : value3;
                value3 = U32(value3 < value5) ? value5 : value3;
                value3 = U32(value3 < value7) ? value7 : value3;
                value20 = F32((rootvalue + value3));
                value23 = F32(value3);
                word0 = __builtin_fabsf(value23) <= 4.76837158203125e-07f;
                if (word0 & U32(__builtin_fabsf(value20) <= 4.76837158203125e-07f)) goto done21;
                value11 = __builtin_bit_cast(U32, value23);
                value19 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                word0 = value19;
                value11 = __builtin_bit_cast(U32, value20);
                value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                if (S32(word0) >= S32((value11 + 8u))) goto done24;
                if (S32(value11) < S32((value19 + 8u))) goto done21;
            done24:;
                ++arg1;
                word0 = arg1;
            } while (word0 < U32(load<U8>(arg3, 454)));
        }
        decimal2 = load<F64>(frame, 32);
        word0 = recordwriters433(arg3, value8, decimal2, (frame + 16u));
    done21:;
        ++value13;
        word0 = value13;
    } while (word0 != value14);
    arg1 = load<U32>(frame, 8);
branch14:;
    recordwriters1382(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 80);
    return arg1;
}

// 原函式 1883
U32 recordwriters1883(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal0, decimal1, decimal2;
    F64 magnitude;
    F64 rootvalue;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, value19 = 0, word0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, real0;
    value12 = stackptr + 4294967232u;
    stackptr = value12;
    store<U32>(value12, 8, arg1);
    store<U32>(value12, 4, arg3);
    store<U32>(value12, 0, arg2);
    store<U8>(arg1, 455, 4u);
    value13 = load<U8>(arg1, 456);
    store<U8>(value12, 12, value13);
    value5 = load<F64>(arg2, 8);
    value4 = load<F64>(arg3, 8);
    value8 = load<F64>(arg2, 0);
    decimal0 = value8;
    value3 = load<F64>(arg3, 0);
    decimal1 = value3;
    if (decimal0 == decimal1) {
        if (value4 == value5) goto done3;
    }
    if (value8 != load<F64>(arg3, 16)) goto done2;
    value6 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done2;
done3:;
    word0 = recordwriters433(arg1, 0.0, value6, arg2);
    value4 = load<F64>(arg3, 8);
    value3 = load<F64>(arg3, 0);
done2:;
    value5 = load<F64>(arg2, 40);
    value11 = arg2 + 32u;
    value6 = load<F64>(value11, 0);
    decimal1 = value6;
    if (value3 == decimal1) {
        value3 = 0.0;
        if (value4 == value5) goto done6;
    }
    if (value6 != load<F64>(arg3, 16)) goto done5;
    value3 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done5;
done6:;
    word0 = recordwriters433(arg1, 1.0, value3, value11);
done5:;
    if (value13) {
        value13 = load<U8>(arg1, 454);
        if (value13) {
            if (load<F64>(arg1, 240) == 0.0) goto done11;
        }
        decimal1 = load<F64>(arg2, 0);
        decimal2 = load<F64>(arg2, 8);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (!U32(decimal0 < 0.0)) {
            word0 = recordwriters433(arg1, 0.0, value3, arg2);
            value13 = U32(load<U8>(arg1, 454));
        }
        if (value13) {
        done11:;
            if ((load<F64>(((value13 << 3) + arg1), 232u)) == 1.0) goto done9;
        }
        decimal1 = load<F64>(arg2, 32);
        decimal2 = load<F64>(arg2, 40);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (decimal0 < 0.0) goto done9;
        word0 = recordwriters433(arg1, 1.0, value3, value11);
    done9:;
        recordreaders1388(value12);
    }
    decimal0 = load<F64>(arg2, 40);
    value3 = load<F64>(arg3, 8);
    decimal1 = load<F64>(arg3, 16);
    value4 = load<F64>(arg3, 0);
    value5 = decimal1 - value4;
    value6 = load<F64>(arg3, 24) - value3;
    decimal0 = ((decimal0 - value3) * value5) - (value6 * (load<F64>(arg2, 32) - value4));
    decimal1 = (load<F64>(arg2, 8) - value3) * value5;
    value8 = decimal1 - (value6 * (load<F64>(arg2, 0) - value4));
    decimal2 = (load<F64>(arg2, 24) - value3) * value5;
    decimal2 = decimal2 - (value6 * (load<F64>(arg2, 16) - value4));
    value3 = F64(load<F32>(arg2, 48));
    value3 = ((decimal2 * value3) + (value3 * -0.0)) + 0.0;
    decimal0 = decimal0 + (value8 - (value3 + value3));
    value3 = value3 - value8;
    value14 = recordwriters573(decimal0, (value3 + value3), value8, (value12 + 48u));
    if (!(S32(value14) > 0)) goto branch14;
    value13 = 0u;
repeat15:;
    value3 = load<F64>(((value12 + 48u) + (value13 << 3)), 0u);
    store<F64>(value12, 40, value3);
    arg1 = load<U32>(value12, 0);
    if (value3 == 0.0) {
        value4 = load<F64>(arg1, 8);
        decimal0 = load<F64>(arg1, 0);
        goto done16;
    }
    if (value3 == 1.0) {
        value4 = load<F64>(arg1, 40);
        decimal0 = load<F64>(arg1, 32);
        goto done16;
    }
    value4 = load<F64>(arg1, 8);
    decimal1 = load<F64>(arg1, 40);
    decimal2 = load<F64>(arg1, 24);
    value20 = load<F32>(arg1, 48);
    value6 = F64(value20);
    value5 = decimal2 * value6;
    decimal0 = (value4 + (decimal1 - (value5 + value5))) * value3;
    value5 = value5 - value4;
    decimal0 = ((decimal0 + (value5 + value5)) * value3) + value4;
    value20 = value20 + -1.0f;
    value4 = F64((value20 + value20));
    value8 = ((value4 - (value4 * value3)) * value3) + 1.0;
    value4 = decimal0 / value8;
    value5 = load<F64>(arg1, 0);
    decimal1 = load<F64>(arg1, 32);
    value6 = load<F64>(arg1, 16) * value6;
    decimal0 = (value5 + (decimal1 - (value6 + value6))) * value3;
    value6 = value6 - value5;
    decimal0 = (((decimal0 + (value6 + value6)) * value3) + value5) / value8;
done16:;
    value3 = decimal0;
    word0 = value12;
    arg2 = load<U32>(value12, 4);
    decimal1 = load<F64>(arg2, 16);
    value5 = load<F64>(arg2, 0);
    value6 = decimal1 - value5;
    magnitude = __builtin_fabs(value6);
    decimal2 = load<F64>(arg2, 24);
    value8 = load<F64>(arg2, 8);
    value7 = decimal2 - value8;
    decimal2 = value7;
    if (magnitude > __builtin_fabs(decimal2)) {
        decimal1 = (value3 - value5) / value6;
        goto done19;
    }
    decimal1 = (value4 - value8) / value7;
done19:;
    store<F64>(word0, 32, decimal1);
    if (!(recordwriters1387(value12, (value12 + 40u), (value12 + 32u), (value12 + 16u), 0u))) goto done21;
    value8 = load<F64>(value12, 40);
    arg3 = load<U32>(value12, 8);
    if (load<U8>(arg3, 454)) {
        arg2 = 0u;
        value5 = load<F64>(value12, 24);
        value20 = F32(value5);
        value11 = __builtin_bit_cast(U32, value20);
        value15 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
        value16 = value15 + 256u;
        value6 = load<F64>(value12, 16);
        value21 = F32(value6);
        value11 = __builtin_bit_cast(U32, value21);
        value17 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
        value18 = value17 + 256u;
        value22 = __builtin_fabsf(value20);
        value21 = __builtin_fabsf(value21);
        do {
            value11 = arg3 + (arg2 << 4);
            if (load<F64>(value11, 0) != value6) goto done24;
            if (load<F64>(value11, 8) != value5) goto done24;
            value3 = load<F64>((arg3 + (arg2 << 3)), 240u);
            decimal0 = value3;
            if (decimal0 == value8) goto done21;
            value3 = (value8 + value3) * 0.5;
            decimal0 = value3;
            if (decimal0 == 0.0) {
                value4 = load<F64>(arg1, 8);
                decimal0 = load<F64>(arg1, 0);
                goto done25;
            }
            if (value3 == 1.0) {
                value4 = load<F64>(arg1, 40);
                decimal0 = load<F64>(arg1, 32);
                goto done25;
            }
            value4 = load<F64>(arg1, 8);
            decimal1 = load<F64>(arg1, 40);
            decimal2 = load<F64>(arg1, 24);
            value20 = load<F32>(arg1, 48);
            value9 = F64(value20);
            value7 = decimal2 * value9;
            decimal0 = (value4 + (decimal1 - (value7 + value7))) * value3;
            value7 = value7 - value4;
            decimal0 = ((decimal0 + (value7 + value7)) * value3) + value4;
            value20 = value20 + -1.0f;
            value4 = F64((value20 + value20));
            value10 = ((value4 - (value4 * value3)) * value3) + 1.0;
            value4 = decimal0 / value10;
            value7 = load<F64>(arg1, 0);
            decimal1 = load<F64>(arg1, 32);
            value9 = load<F64>(arg1, 16) * value9;
            decimal0 = (value7 + (decimal1 - (value9 + value9))) * value3;
            value9 = value9 - value7;
            decimal0 = (((decimal0 + (value9 + value9)) * value3) + value7) / value10;
        done25:;
            value3 = decimal0;
            value7 = decimal0 - value6;
            word0 = __builtin_fabs(value7) < 1.1920928955078125e-07;
            if (word0 & U32((__builtin_fabs((value4 - value5))) < 1.1920928955078125e-07)) goto done21;
            value20 = F32(value3);
            real0 = value20;
            if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value21 <= 6.103515625e-05f))) {
                value11 = __builtin_bit_cast(U32, value20);
                value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                if (S32(value11) >= S32(value18)) goto done24;
                if (S32(value17) >= S32((value11 + 256u))) goto done24;
            }
            value20 = F32(value4);
            real0 = value20;
            if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value22 <= 6.103515625e-05f))) {
                value11 = __builtin_bit_cast(U32, value20);
                value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
                if (S32(value11) >= S32(value16)) goto done24;
                if (S32(value15) >= S32((value11 + 256u))) goto done24;
            }
            decimal0 = value7 * value7;
            value7 = value4 - value5;
            rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
            value7 = U32(value3 > value6) ? value6 : value3;
            value7 = U32(value4 < value7) ? value4 : value7;
            value7 = -(U32(value5 < value7) ? value5 : value7);
            value3 = U32(value3 < value6) ? value6 : value3;
            value3 = U32(value3 < value4) ? value4 : value3;
            value3 = U32(value3 < value5) ? value5 : value3;
            value3 = U32(value3 < value7) ? value7 : value3;
            value20 = F32((rootvalue + value3));
            value23 = F32(value3);
            word0 = __builtin_fabsf(value23) <= 4.76837158203125e-07f;
            if (word0 & U32(__builtin_fabsf(value20) <= 4.76837158203125e-07f)) goto done21;
            value11 = __builtin_bit_cast(U32, value23);
            value19 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
            word0 = value19;
            value11 = __builtin_bit_cast(U32, value20);
            value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
            if (S32(word0) >= S32((value11 + 8u))) goto done24;
            if (S32(value11) < S32((value19 + 8u))) goto done21;
        done24:;
            ++arg2;
            word0 = arg2;
        } while (word0 < U32(load<U8>(arg3, 454)));
    }
    decimal2 = load<F64>(value12, 32);
    word0 = recordwriters433(arg3, value8, decimal2, (value12 + 16u));
done21:;
    ++value13;
    word0 = value13;
    if (word0 != value14) goto repeat15;
    arg1 = load<U32>(value12, 8);
branch14:;
    recordwriters1386(value12);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(value12, 64);
    return arg1;
}

// 原函式 1884
U32 recordwriters1884(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, decimal0, decimal1, decimal2;
    F64 magnitude;
    F64 rootvalue;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, word0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, real0;
    value11 = stackptr + 4294967232u;
    stackptr = value11;
    store<U32>(value11, 8, arg1);
    store<U32>(value11, 4, arg3);
    store<U32>(value11, 0, arg2);
    store<U8>(arg1, 455, 5u);
    value12 = load<U8>(arg1, 456);
    store<U8>(value11, 12, value12);
    value5 = load<F64>(arg2, 8);
    value4 = load<F64>(arg3, 8);
    value8 = load<F64>(arg2, 0);
    decimal0 = value8;
    value3 = load<F64>(arg3, 0);
    decimal1 = value3;
    if (decimal0 == decimal1) {
        if (value4 == value5) goto done3;
    }
    if (value8 != load<F64>(arg3, 16)) goto done2;
    value6 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done2;
done3:;
    word0 = recordwriters433(arg1, 0.0, value6, arg2);
    value4 = load<F64>(arg3, 8);
    value3 = load<F64>(arg3, 0);
done2:;
    value5 = load<F64>(arg2, 40);
    value10 = arg2 + 32u;
    value6 = load<F64>(value10, 0);
    decimal1 = value6;
    if (value3 == decimal1) {
        value3 = 0.0;
        if (value4 == value5) goto done6;
    }
    if (value6 != load<F64>(arg3, 16)) goto done5;
    value3 = 1.0;
    if (value5 != load<F64>(arg3, 24)) goto done5;
done6:;
    word0 = recordwriters433(arg1, 1.0, value3, value10);
done5:;
    if (value12) {
        value12 = load<U8>(arg1, 454);
        if (value12) {
            if (load<F64>(arg1, 240) == 0.0) goto done11;
        }
        decimal1 = load<F64>(arg2, 0);
        decimal2 = load<F64>(arg2, 8);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (!U32(decimal0 < 0.0)) {
            word0 = recordwriters433(arg1, 0.0, value3, arg2);
            value12 = U32(load<U8>(arg1, 454));
        }
        if (value12) {
        done11:;
            if ((load<F64>(((value12 << 3) + arg1), 232u)) == 1.0) goto done9;
        }
        decimal1 = load<F64>(arg2, 32);
        decimal2 = load<F64>(arg2, 40);
        value3 = recordwriters620(arg3, decimal1, decimal2, 0u);
        decimal0 = value3;
        if (decimal0 < 0.0) goto done9;
        word0 = recordwriters433(arg1, 1.0, value3, value10);
    done9:;
        recordreaders1378(value11);
    }
    decimal0 = load<F64>(arg2, 8);
    value3 = load<F64>(arg3, 8);
    decimal1 = load<F64>(arg3, 16);
    value4 = load<F64>(arg3, 0);
    value5 = decimal1 - value4;
    value6 = load<F64>(arg3, 24) - value3;
    value8 = ((decimal0 - value3) * value5) - (value6 * (load<F64>(arg2, 0) - value4));
    decimal1 = (load<F64>(arg2, 24) - value3) * value5;
    value7 = decimal1 - (value6 * (load<F64>(arg2, 16) - value4));
    decimal1 = (load<F64>(arg2, 40) - value3) * value5;
    decimal0 = (value8 - (value7 + value7)) + (decimal1 - (value6 * (load<F64>(arg2, 32) - value4)));
    value3 = value7 - value8;
    value13 = recordwriters573(decimal0, (value3 + value3), value8, (value11 + 48u));
    if (S32(value13) > 0) {
        value12 = 0u;
        do {
            value3 = load<F64>(((value11 + 48u) + (value12 << 3)), 0u);
            store<F64>(value11, 40, value3);
            arg1 = load<U32>(value11, 0);
            if (value3 == 0.0) {
                value3 = load<F64>(arg1, 8);
                decimal0 = load<F64>(arg1, 0);
                goto done16;
            }
            if (value3 == 1.0) {
                value3 = load<F64>(arg1, 40);
                decimal0 = load<F64>(arg1, 32);
                goto done16;
            }
            value5 = value3 * value3;
            decimal0 = value5 * load<F64>(arg1, 40);
            value4 = 1.0 - value3;
            value6 = value4 * value4;
            decimal1 = value6 * load<F64>(arg1, 8);
            value4 = (value4 + value4) * value3;
            value3 = decimal0 + (decimal1 + (value4 * load<F64>(arg1, 24)));
            decimal0 = value5 * load<F64>(arg1, 32);
            decimal1 = value6 * load<F64>(arg1, 0);
            decimal0 = decimal0 + (decimal1 + (value4 * load<F64>(arg1, 16)));
        done16:;
            value4 = decimal0;
            word0 = value11;
            arg2 = load<U32>(value11, 4);
            decimal1 = load<F64>(arg2, 16);
            value5 = load<F64>(arg2, 0);
            value6 = decimal1 - value5;
            magnitude = __builtin_fabs(value6);
            decimal2 = load<F64>(arg2, 24);
            value8 = load<F64>(arg2, 8);
            value7 = decimal2 - value8;
            decimal2 = value7;
            if (magnitude > __builtin_fabs(decimal2)) {
                decimal1 = (value4 - value5) / value6;
                goto done19;
            }
            decimal1 = (value3 - value8) / value7;
        done19:;
            store<F64>(word0, 32, decimal1);
            if (!(recordwriters1377(value11, (value11 + 40u), (value11 + 32u), (value11 + 16u), 0u))) goto done21;
            value8 = load<F64>(value11, 40);
            arg3 = load<U32>(value11, 8);
            if (load<U8>(arg3, 454)) {
                arg2 = 0u;
                value5 = load<F64>(value11, 24);
                value19 = F32(value5);
                value10 = __builtin_bit_cast(U32, value19);
                value14 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                value15 = value14 + 256u;
                value6 = load<F64>(value11, 16);
                value20 = F32(value6);
                value10 = __builtin_bit_cast(U32, value20);
                value16 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                value17 = value16 + 256u;
                value21 = __builtin_fabsf(value19);
                value20 = __builtin_fabsf(value20);
                do {
                    value10 = arg3 + (arg2 << 4);
                    if (load<F64>(value10, 0) != value6) goto done24;
                    if (load<F64>(value10, 8) != value5) goto done24;
                    value3 = load<F64>((arg3 + (arg2 << 3)), 240u);
                    decimal0 = value3;
                    if (decimal0 == value8) goto done21;
                    value3 = (value8 + value3) * 0.5;
                    decimal0 = value3;
                    if (decimal0 == 0.0) {
                        value4 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done25;
                    }
                    if (value3 == 1.0) {
                        value4 = load<F64>(arg1, 40);
                        decimal0 = load<F64>(arg1, 32);
                        goto done25;
                    }
                    value7 = value3 * value3;
                    decimal0 = value7 * load<F64>(arg1, 40);
                    value4 = 1.0 - value3;
                    value9 = value4 * value4;
                    decimal1 = value9 * load<F64>(arg1, 8);
                    value3 = (value4 + value4) * value3;
                    value4 = decimal0 + (decimal1 + (value3 * load<F64>(arg1, 24)));
                    decimal0 = value7 * load<F64>(arg1, 32);
                    decimal1 = value9 * load<F64>(arg1, 0);
                    decimal0 = decimal0 + (decimal1 + (value3 * load<F64>(arg1, 16)));
                done25:;
                    value3 = decimal0;
                    value7 = decimal0 - value6;
                    word0 = __builtin_fabs(value7) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((value4 - value5))) < 1.1920928955078125e-07)) goto done21;
                    value19 = F32(value3);
                    real0 = value19;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value20 <= 6.103515625e-05f))) {
                        value10 = __builtin_bit_cast(U32, value19);
                        value10 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                        if (S32(value10) >= S32(value17)) goto done24;
                        if (S32(value16) >= S32((value10 + 256u))) goto done24;
                    }
                    value19 = F32(value4);
                    real0 = value19;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value21 <= 6.103515625e-05f))) {
                        value10 = __builtin_bit_cast(U32, value19);
                        value10 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                        if (S32(value10) >= S32(value15)) goto done24;
                        if (S32(value14) >= S32((value10 + 256u))) goto done24;
                    }
                    decimal0 = value7 * value7;
                    value7 = value4 - value5;
                    rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
                    value7 = U32(value3 > value6) ? value6 : value3;
                    value7 = U32(value4 < value7) ? value4 : value7;
                    value7 = -(U32(value5 < value7) ? value5 : value7);
                    value3 = U32(value3 < value6) ? value6 : value3;
                    value3 = U32(value3 < value4) ? value4 : value3;
                    value3 = U32(value3 < value5) ? value5 : value3;
                    value3 = U32(value3 < value7) ? value7 : value3;
                    value19 = F32((rootvalue + value3));
                    value22 = F32(value3);
                    word0 = __builtin_fabsf(value22) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value19) <= 4.76837158203125e-07f)) goto done21;
                    value10 = __builtin_bit_cast(U32, value22);
                    value18 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                    word0 = value18;
                    value10 = __builtin_bit_cast(U32, value19);
                    value10 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
                    if (S32(word0) >= S32((value10 + 8u))) goto done24;
                    if (S32(value10) < S32((value18 + 8u))) goto done21;
                done24:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(arg3, 454)));
            }
            decimal2 = load<F64>(value11, 32);
            word0 = recordwriters433(arg3, value8, decimal2, (value11 + 16u));
        done21:;
            ++value12;
            word0 = value12;
        } while (word0 != value13);
        arg1 = load<U32>(value11, 8);
    }
    recordwriters1376(value11);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(value11, 64);
    return arg1;
}

// 原函式 1885
U32 recordwriters1885(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0, decimal1, decimal0, decimal2, decimal3;
    F64 rootvalue;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0, word1;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, real0;
    frame = clientmem::pushframe(112);
    store<F64>(frame, 40, arg4);
    store<F64>(frame, 32, arg5);
    store<F64>(frame, 24, arg3);
    store<F64>(frame, 16, arg5);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 4u);
    if (load<F64>(arg2, 0) != arg5) goto done2;
    value8 = load<F64>(arg2, 8);
    decimal1 = value8;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value8) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value6, arg2);
done2:;
    value17 = arg2 + 48u;
    if (load<F64>(arg2, 48) != arg5) goto done4;
    value6 = 0.0;
    value8 = load<F64>(arg2, 56);
    decimal1 = value8;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value8) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value6, value17);
done4:;
    value16 = load<U8>(arg1, 454);
    if (value16) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value6 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value6, arg2);
        value16 = U32(load<U8>(arg1, 454));
    }
    if (value16) {
    done8:;
        if ((load<F64>(((value16 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 48);
    decimal1 = load<F64>(arg2, 56);
    value6 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value6, value17);
done6:;
    recordreaders1384(frame);
    value19 = recordreaders1876(arg2, arg5, (frame + 80u));
    if (S32(value19) > 0) {
        value11 = arg4 - arg3;
        value17 = 0u;
        do {
            arg4 = load<F64>(((frame + 80u) + (value17 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            store<F64>(frame, 56, arg5);
            arg1 = load<U32>(frame, 0);
            word0 = frame;
            if (arg4 == 0.0) {
                decimal1 = load<F64>(arg1, 8);
                goto done13;
            }
            if (arg4 == 1.0) {
                decimal1 = load<F64>(arg1, 56);
                goto done13;
            }
            value6 = arg4 * arg4;
            decimal1 = (value6 * arg4) * load<F64>(arg1, 56);
            decimal2 = value6;
            value6 = 1.0 - arg4;
            decimal2 = (decimal2 * (value6 * 3.0)) * load<F64>(arg1, 40);
            decimal3 = value6;
            value6 = value6 * value6;
            decimal3 = (decimal3 * value6) * load<F64>(arg1, 8);
            decimal1 = decimal1 + (decimal2 + (decimal3 + (((value6 * 3.0) * arg4) * load<F64>(arg1, 24))));
        done13:;
            arg4 = decimal1;
            store<F64>(word0, 64, decimal1);
            store<F64>(frame, 48, ((arg4 - arg3) / value11));
            if (!(recordwriters1383(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value10 = load<F64>(frame, 72);
            value16 = load<U32>(frame, 8);
            if (load<U8>(value16, 454)) {
                arg2 = 0u;
                value8 = load<F64>(frame, 64);
                value24 = F32(value8);
                value15 = __builtin_bit_cast(U32, value24);
                value18 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                value20 = value18 + 256u;
                value9 = load<F64>(frame, 56);
                value25 = F32(value9);
                value15 = __builtin_bit_cast(U32, value25);
                value21 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                value22 = value21 + 256u;
                value26 = __builtin_fabsf(value24);
                value25 = __builtin_fabsf(value25);
                do {
                    value15 = value16 + (arg2 << 4);
                    word0 = value15;
                    if (load<F64>(word0, 0) != value9) goto done19;
                    if (load<F64>(value15, 8) != value8) goto done19;
                    arg4 = load<F64>((value16 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value10) goto done16;
                    arg4 = (value10 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        arg4 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        arg4 = load<F64>(arg1, 56);
                        decimal0 = load<F64>(arg1, 48);
                        goto done20;
                    }
                    value6 = arg4 * arg4;
                    value7 = value6 * arg4;
                    decimal0 = value7 * load<F64>(arg1, 56);
                    decimal1 = value6;
                    value6 = 1.0 - arg4;
                    value12 = decimal1 * (value6 * 3.0);
                    decimal1 = value12 * load<F64>(arg1, 40);
                    decimal2 = value6;
                    value6 = value6 * value6;
                    value13 = decimal2 * value6;
                    decimal2 = value13 * load<F64>(arg1, 8);
                    value6 = (value6 * 3.0) * arg4;
                    arg4 = decimal0 + (decimal1 + (decimal2 + (value6 * load<F64>(arg1, 24))));
                    decimal0 = value7 * load<F64>(arg1, 48);
                    decimal1 = value12 * load<F64>(arg1, 32);
                    decimal2 = value13 * load<F64>(arg1, 0);
                    decimal0 = decimal0 + (decimal1 + (decimal2 + (value6 * load<F64>(arg1, 16))));
                done20:;
                    value6 = decimal0;
                    value7 = decimal0 - value9;
                    word0 = __builtin_fabs(value7) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((arg4 - value8))) < 1.1920928955078125e-07)) goto done16;
                    value24 = F32(value6);
                    real0 = value24;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value25 <= 6.103515625e-05f))) {
                        value15 = __builtin_bit_cast(U32, value24);
                        value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                        word0 = value15;
                        if (S32(word0) >= S32(value22)) goto done19;
                        if (S32(value21) >= S32((value15 + 256u))) goto done19;
                    }
                    value24 = F32(arg4);
                    real0 = value24;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value26 <= 6.103515625e-05f))) {
                        value15 = __builtin_bit_cast(U32, value24);
                        value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                        word0 = value15;
                        if (S32(word0) >= S32(value20)) goto done19;
                        if (S32(value18) >= S32((value15 + 256u))) goto done19;
                    }
                    decimal0 = value7 * value7;
                    value7 = arg4 - value8;
                    rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
                    value7 = U32(value6 > value9) ? value9 : value6;
                    value7 = U32(arg4 < value7) ? arg4 : value7;
                    value7 = -(U32(value7 > value8) ? value8 : value7);
                    value6 = U32(value6 < value9) ? value9 : value6;
                    arg4 = U32(arg4 > value6) ? arg4 : value6;
                    arg4 = U32(arg4 < value8) ? value8 : arg4;
                    arg4 = U32(arg4 < value7) ? value7 : arg4;
                    value24 = F32((rootvalue + arg4));
                    value27 = F32(arg4);
                    word0 = __builtin_fabsf(value27) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value24) <= 4.76837158203125e-07f)) goto done16;
                    value15 = __builtin_bit_cast(U32, value27);
                    value23 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                    word0 = value23;
                    value15 = __builtin_bit_cast(U32, value24);
                    value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                    word1 = value15;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value15) < S32((value23 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value16, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value16, value10, decimal2, (frame + 56u));
        done16:;
            ++value17;
            word0 = value17;
        } while (word0 != value19);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value16 = load<U8>(arg1, 454);
    if (!value16) goto done25;
    value15 = 0u;
    arg2 = 0u;
    if ((value16 - 1u) >= 3u) {
        value19 = value16 & 252u;
        arg6 = arg1 + 344u;
        do {
            value17 = arg2 << 3;
            value18 = arg6 + value17;
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value18 = arg6 + (value17 | 8u);
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value18 = arg6 + (value17 | 16u);
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value17 = arg6 + (value17 | 24u);
            store<F64>(value17, 0, (1.0 - load<F64>(value17, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value19);
    }
    arg6 = value16 & 3u;
    if (!arg6) goto done25;
    do {
        value16 = arg1 + (arg2 << 3);
        store<F64>((value16 + 344u), 0u, (1.0 - load<F64>(value16, 344)));
        ++arg2;
        ++value15;
        word0 = value15;
    } while (word0 != arg6);
done25:;
    recordwriters1382(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 112);
    return arg1;
}

// 原函式 1886
U32 recordwriters1886(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 value22 = 0, decimal1, decimal0, decimal2, decimal3;
    F64 rootvalue;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, real0;
    frame = clientmem::pushframe(96);
    store<F64>(frame, 40, arg4);
    store<F64>(frame, 32, arg5);
    store<F64>(frame, 24, arg3);
    store<F64>(frame, 16, arg5);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 4u);
    if (load<F64>(arg2, 0) != arg5) goto done2;
    value17 = load<F64>(arg2, 8);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value16, arg2);
done2:;
    value9 = arg2 + 32u;
    if (load<F64>(arg2, 32) != arg5) goto done4;
    value16 = 0.0;
    value17 = load<F64>(arg2, 40);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value16, value9);
done4:;
    value8 = load<U8>(arg1, 454);
    if (value8) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value16 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value16, arg2);
        value8 = U32(load<U8>(arg1, 454));
    }
    if (value8) {
    done8:;
        if ((load<F64>(((value8 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 32);
    decimal1 = load<F64>(arg2, 40);
    value16 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value16, value9);
done6:;
    recordreaders1388(frame);
    decimal0 = load<F64>(arg2, 32);
    value16 = load<F64>(arg2, 0);
    decimal2 = load<F64>(arg2, 16);
    value17 = F64(load<F32>(arg2, 48));
    value17 = ((decimal2 * value17) - (value17 * arg5)) + arg5;
    decimal0 = decimal0 + (value16 - (value17 + value17));
    value17 = value17 - value16;
    value11 = recordwriters573(decimal0, (value17 + value17), (value16 - arg5), (frame + 80u));
    if (S32(value11) > 0) {
        value21 = arg4 - arg3;
        value9 = 0u;
        do {
            arg4 = load<F64>(((frame + 80u) + (value9 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            arg1 = load<U32>(frame, 0);
            if (arg4 == 0.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 8));
                store<U64>(frame, 56, load<U64>(arg1, 0));
                goto done13;
            }
            if (arg4 == 1.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 40));
                store<U64>(frame, 56, load<U64>(arg1, 32));
                goto done13;
            }
            arg5 = load<F64>(arg1, 0);
            value20 = load<F64>(arg1, 32);
            value18 = load<F64>(arg1, 16);
            value16 = load<F64>(arg1, 8);
            decimal2 = load<F64>(arg1, 40);
            decimal3 = load<F64>(arg1, 24);
            value23 = load<F32>(arg1, 48);
            value19 = F64(value23);
            value17 = decimal3 * value19;
            decimal1 = (value16 + (decimal2 - (value17 + value17))) * arg4;
            value17 = value17 - value16;
            decimal1 = ((decimal1 + (value17 + value17)) * arg4) + value16;
            value23 = value23 + -1.0f;
            value16 = F64((value23 + value23));
            value17 = ((value16 - (value16 * arg4)) * arg4) + 1.0;
            store<F64>(frame, 64, (decimal1 / value17));
            decimal1 = arg5;
            value16 = value18 * value19;
            decimal2 = (arg5 + (value20 - (value16 + value16))) * arg4;
            arg5 = value16 - arg5;
            store<F64>(frame, 56, ((decimal1 + ((decimal2 + (arg5 + arg5)) * arg4)) / value17));
        done13:;
            store<F64>(frame, 48, ((load<F64>(frame, 64) - arg3) / value21));
            if (!(recordwriters1387(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value20 = load<F64>(frame, 72);
            value8 = load<U32>(frame, 8);
            if (load<U8>(value8, 454)) {
                arg2 = 0u;
                arg5 = load<F64>(frame, 64);
                value23 = F32(arg5);
                value7 = __builtin_bit_cast(U32, value23);
                value10 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value12 = value10 + 256u;
                value17 = load<F64>(frame, 56);
                value24 = F32(value17);
                value7 = __builtin_bit_cast(U32, value24);
                value13 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value14 = value13 + 256u;
                value25 = __builtin_fabsf(value23);
                value24 = __builtin_fabsf(value24);
                do {
                    value7 = value8 + (arg2 << 4);
                    word0 = value7;
                    if (load<F64>(word0, 0) != value17) goto done19;
                    if (load<F64>(value7, 8) != arg5) goto done19;
                    arg4 = load<F64>((value8 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value20) goto done16;
                    arg4 = (value20 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        value16 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        value16 = load<F64>(arg1, 40);
                        decimal0 = load<F64>(arg1, 32);
                        goto done20;
                    }
                    value16 = load<F64>(arg1, 8);
                    decimal1 = load<F64>(arg1, 40);
                    decimal2 = load<F64>(arg1, 24);
                    value23 = load<F32>(arg1, 48);
                    value19 = F64(value23);
                    value18 = decimal2 * value19;
                    decimal0 = (value16 + (decimal1 - (value18 + value18))) * arg4;
                    value18 = value18 - value16;
                    decimal0 = ((decimal0 + (value18 + value18)) * arg4) + value16;
                    value23 = value23 + -1.0f;
                    value16 = F64((value23 + value23));
                    value22 = ((value16 - (value16 * arg4)) * arg4) + 1.0;
                    value16 = decimal0 / value22;
                    value18 = load<F64>(arg1, 0);
                    decimal1 = load<F64>(arg1, 32);
                    value19 = load<F64>(arg1, 16) * value19;
                    decimal0 = (value18 + (decimal1 - (value19 + value19))) * arg4;
                    value19 = value19 - value18;
                    decimal0 = (((decimal0 + (value19 + value19)) * arg4) + value18) / value22;
                done20:;
                    arg4 = decimal0;
                    value18 = decimal0 - value17;
                    word0 = __builtin_fabs(value18) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((value16 - arg5))) < 1.1920928955078125e-07)) goto done16;
                    value23 = F32(arg4);
                    real0 = value23;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value24 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value23);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value14)) goto done19;
                        if (S32(value13) >= S32((value7 + 256u))) goto done19;
                    }
                    value23 = F32(value16);
                    real0 = value23;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value25 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value23);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value12)) goto done19;
                        if (S32(value10) >= S32((value7 + 256u))) goto done19;
                    }
                    decimal0 = value18 * value18;
                    value18 = value16 - arg5;
                    rootvalue = __builtin_sqrt((decimal0 + (value18 * value18)));
                    value18 = U32(arg4 > value17) ? value17 : arg4;
                    value18 = U32(value16 < value18) ? value16 : value18;
                    value18 = -(U32(arg5 < value18) ? arg5 : value18);
                    arg4 = U32(arg4 < value17) ? value17 : arg4;
                    arg4 = U32(arg4 < value16) ? value16 : arg4;
                    arg4 = U32(arg4 < arg5) ? arg5 : arg4;
                    arg4 = U32(arg4 < value18) ? value18 : arg4;
                    value23 = F32((rootvalue + arg4));
                    value26 = F32(arg4);
                    word0 = __builtin_fabsf(value26) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value23) <= 4.76837158203125e-07f)) goto done16;
                    value7 = __builtin_bit_cast(U32, value26);
                    value15 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word0 = value15;
                    value7 = __builtin_bit_cast(U32, value23);
                    value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word1 = value7;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value7) < S32((value15 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value8, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value8, value20, decimal2, (frame + 56u));
        done16:;
            ++value9;
            word0 = value9;
        } while (word0 != value11);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value8 = load<U8>(arg1, 454);
    if (!value8) goto done25;
    value7 = 0u;
    arg2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value11 = value8 & 252u;
        arg6 = arg1 + 344u;
        do {
            value9 = arg2 << 3;
            value10 = arg6 + value9;
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 8u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 16u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value9 = arg6 + (value9 | 24u);
            store<F64>(value9, 0, (1.0 - load<F64>(value9, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value11);
    }
    arg6 = value8 & 3u;
    if (!arg6) goto done25;
    do {
        value8 = arg1 + (arg2 << 3);
        store<F64>((value8 + 344u), 0u, (1.0 - load<F64>(value8, 344)));
        ++arg2;
        ++value7;
        word0 = value7;
    } while (word0 != arg6);
done25:;
    recordwriters1386(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 1887
U32 recordwriters1887(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 decimal1, decimal0, decimal2;
    F64 rootvalue;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, real0;
    frame = clientmem::pushframe(96);
    store<F64>(frame, 40, arg4);
    store<F64>(frame, 32, arg5);
    store<F64>(frame, 24, arg3);
    store<F64>(frame, 16, arg5);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 5u);
    if (load<F64>(arg2, 0) != arg5) goto done2;
    value17 = load<F64>(arg2, 8);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value16, arg2);
done2:;
    value9 = arg2 + 32u;
    if (load<F64>(arg2, 32) != arg5) goto done4;
    value16 = 0.0;
    value17 = load<F64>(arg2, 40);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value16, value9);
done4:;
    value8 = load<U8>(arg1, 454);
    if (value8) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value16 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value16, arg2);
        value8 = U32(load<U8>(arg1, 454));
    }
    if (value8) {
    done8:;
        if ((load<F64>(((value8 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 32);
    decimal1 = load<F64>(arg2, 40);
    value16 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value16, value9);
done6:;
    recordreaders1378(frame);
    decimal0 = load<F64>(arg2, 32);
    value16 = load<F64>(arg2, 0);
    value17 = load<F64>(arg2, 16);
    decimal0 = decimal0 + (value16 - (value17 + value17));
    value17 = value17 - value16;
    value11 = recordwriters573(decimal0, (value17 + value17), (value16 - arg5), (frame + 80u));
    if (S32(value11) > 0) {
        value21 = arg4 - arg3;
        value9 = 0u;
        do {
            arg4 = load<F64>(((frame + 80u) + (value9 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            arg1 = load<U32>(frame, 0);
            if (arg4 == 0.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 8));
                store<U64>(frame, 56, load<U64>(arg1, 0));
                goto done13;
            }
            if (arg4 == 1.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 40));
                store<U64>(frame, 56, load<U64>(arg1, 32));
                goto done13;
            }
            value16 = load<F64>(arg1, 32);
            value17 = load<F64>(arg1, 16);
            value19 = load<F64>(arg1, 0);
            value18 = arg4 * arg4;
            decimal1 = value18 * load<F64>(arg1, 40);
            arg5 = 1.0 - arg4;
            value20 = arg5 * arg5;
            decimal2 = value20 * load<F64>(arg1, 8);
            arg4 = (arg5 + arg5) * arg4;
            store<F64>(frame, 64, (decimal1 + (decimal2 + (arg4 * load<F64>(arg1, 24)))));
            store<F64>(frame, 56, ((value18 * value16) + ((value20 * value19) + (arg4 * value17))));
        done13:;
            store<F64>(frame, 48, ((load<F64>(frame, 64) - arg3) / value21));
            if (!(recordwriters1377(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value19 = load<F64>(frame, 72);
            value8 = load<U32>(frame, 8);
            if (load<U8>(value8, 454)) {
                arg2 = 0u;
                arg5 = load<F64>(frame, 64);
                value22 = F32(arg5);
                value7 = __builtin_bit_cast(U32, value22);
                value10 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value12 = value10 + 256u;
                value17 = load<F64>(frame, 56);
                value23 = F32(value17);
                value7 = __builtin_bit_cast(U32, value23);
                value13 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value14 = value13 + 256u;
                value24 = __builtin_fabsf(value22);
                value23 = __builtin_fabsf(value23);
                do {
                    value7 = value8 + (arg2 << 4);
                    word0 = value7;
                    if (load<F64>(word0, 0) != value17) goto done19;
                    if (load<F64>(value7, 8) != arg5) goto done19;
                    arg4 = load<F64>((value8 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value19) goto done16;
                    arg4 = (value19 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        value16 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        value16 = load<F64>(arg1, 40);
                        decimal0 = load<F64>(arg1, 32);
                        goto done20;
                    }
                    value18 = arg4 * arg4;
                    decimal0 = value18 * load<F64>(arg1, 40);
                    value16 = 1.0 - arg4;
                    value20 = value16 * value16;
                    decimal1 = value20 * load<F64>(arg1, 8);
                    arg4 = (value16 + value16) * arg4;
                    value16 = decimal0 + (decimal1 + (arg4 * load<F64>(arg1, 24)));
                    decimal0 = value18 * load<F64>(arg1, 32);
                    decimal1 = value20 * load<F64>(arg1, 0);
                    decimal0 = decimal0 + (decimal1 + (arg4 * load<F64>(arg1, 16)));
                done20:;
                    arg4 = decimal0;
                    value18 = decimal0 - value17;
                    word0 = __builtin_fabs(value18) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((value16 - arg5))) < 1.1920928955078125e-07)) goto done16;
                    value22 = F32(arg4);
                    real0 = value22;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value23 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value22);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value14)) goto done19;
                        if (S32(value13) >= S32((value7 + 256u))) goto done19;
                    }
                    value22 = F32(value16);
                    real0 = value22;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value24 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value22);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value12)) goto done19;
                        if (S32(value10) >= S32((value7 + 256u))) goto done19;
                    }
                    decimal0 = value18 * value18;
                    value18 = value16 - arg5;
                    rootvalue = __builtin_sqrt((decimal0 + (value18 * value18)));
                    value18 = U32(arg4 > value17) ? value17 : arg4;
                    value18 = U32(value16 < value18) ? value16 : value18;
                    value18 = -(U32(arg5 < value18) ? arg5 : value18);
                    arg4 = U32(arg4 < value17) ? value17 : arg4;
                    arg4 = U32(arg4 < value16) ? value16 : arg4;
                    arg4 = U32(arg4 < arg5) ? arg5 : arg4;
                    arg4 = U32(arg4 < value18) ? value18 : arg4;
                    value22 = F32((rootvalue + arg4));
                    value25 = F32(arg4);
                    word0 = __builtin_fabsf(value25) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value22) <= 4.76837158203125e-07f)) goto done16;
                    value7 = __builtin_bit_cast(U32, value25);
                    value15 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word0 = value15;
                    value7 = __builtin_bit_cast(U32, value22);
                    value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word1 = value7;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value7) < S32((value15 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value8, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value8, value19, decimal2, (frame + 56u));
        done16:;
            ++value9;
            word0 = value9;
        } while (word0 != value11);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value8 = load<U8>(arg1, 454);
    if (!value8) goto done25;
    value7 = 0u;
    arg2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value11 = value8 & 252u;
        arg6 = arg1 + 344u;
        do {
            value9 = arg2 << 3;
            value10 = arg6 + value9;
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 8u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 16u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value9 = arg6 + (value9 | 24u);
            store<F64>(value9, 0, (1.0 - load<F64>(value9, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value11);
    }
    arg6 = value8 & 3u;
    if (!arg6) goto done25;
    do {
        value8 = arg1 + (arg2 << 3);
        store<F64>((value8 + 344u), 0u, (1.0 - load<F64>(value8, 344)));
        ++arg2;
        ++value7;
        word0 = value7;
    } while (word0 != arg6);
done25:;
    recordwriters1376(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 1888
U32 recordwriters1888(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, decimal1, decimal0;
    F64 decimal2;
    U32 frame = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 word0, word3;
    F32 value16 = 0, value17 = 0, real1;
    frame = clientmem::pushframe(32);
    store<U8>(arg1, 455, 3u);
    store<F64>(frame, 24, arg3);
    store<F64>(frame, 16, arg5);
    if (arg5 == load<F64>(arg2, 0)) {
        if (load<F64>(arg2, 8) == arg3) goto done3;
    }
    if (load<F64>(arg2, 16) != arg5) goto done2;
    value6 = 1.0;
    if (load<F64>(arg2, 24) != arg3) goto done2;
done3:;
    word0 = recordwriters433(arg1, value6, F64(arg6), (frame + 16u));
done2:;
    value13 = arg3 == arg4;
    if (value13) goto done5;
    store<F64>(frame, 8, arg4);
    store<F64>(frame, 0, arg5);
    value6 = load<F64>(arg2, 0);
    decimal1 = value6;
    if (arg5 == decimal1) {
        if (load<F64>(arg2, 8) == arg4) goto done7;
    }
    if (load<F64>(arg2, 16) != arg5) goto done6;
    value7 = 1.0;
    if (load<F64>(arg2, 24) != arg4) goto done6;
done7:;
    word0 = recordwriters433(arg1, value7, (F64((arg6 ^ 1u))), frame);
    value6 = load<F64>(arg2, 0);
done6:;
    if (arg5 != value6) goto done9;
    value6 = 0.0;
    value7 = load<F64>(arg2, 8);
    decimal1 = value7;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value7) goto done9;
    }
    word0 = recordwriters433(arg1, 0.0, (arg6 ? (1.0 - value6) : value6), arg2);
done9:;
    if (load<F64>(arg2, 16) != arg5) goto done5;
    value6 = 0.0;
    value7 = load<F64>(arg2, 24);
    decimal1 = value7;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value7) goto done5;
    }
    word0 = recordwriters433(arg1, 1.0, (arg6 ? (1.0 - value6) : value6), (arg2 + 16u));
done5:;
    value14 = arg2 + 16u;
    value7 = load<F64>(value14, 0);
    value6 = load<F64>(arg2, 0);
    value12 = value6 > value7;
    value8 = value12 ? value7 : value6;
    decimal0 = value8;
    value9 = value12 ? value6 : value7;
    if (decimal0 <= value9) {
        if (!U32((value8 - arg5) < 8.881784197001252e-16)) goto done14;
        if ((arg5 - value9) < 8.881784197001252e-16) goto done15;
        goto done14;
    }
    if (!U32((arg5 - value8) < 8.881784197001252e-16)) goto done14;
    if (!U32((value9 - arg5) < 8.881784197001252e-16)) goto done14;
done15:;
    value12 = 1u;
    value16 = F32(value8);
    word0 = __builtin_fabsf(value16) <= 9.5367431640625e-07f;
    value17 = F32(value9);
    real1 = value17;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done13;
    value11 = __builtin_bit_cast(U32, value16);
    value15 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
    word0 = value15;
    value11 = __builtin_bit_cast(U32, value17);
    value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
    if (U32(S32(word0) < S32((value11 + 16u))) & U32(S32(value11) < S32((value15 + 16u)))) goto done13;
    if (load<U8>(arg1, 454)) goto done14;
    value6 = (arg5 - value6) / (value7 - value6);
    word3 = value6 < 8.881784197001252e-16;
    value6 = word3 ? 0.0 : (U32(value6 > 0.9999999999999991) ? 1.0 : value6);
    store<F64>(arg1, 240, value6);
    decimal1 = value6;
    decimal2 = load<F64>(arg2, 24);
    value6 = load<F64>(arg2, 8);
    value6 = (decimal1 * (decimal2 - value6)) + value6;
    decimal1 = value6;
    if (!U32(((arg3 - decimal1) * (arg4 - value6)) <= 0.0)) goto done14;
    store<U8>(arg1, 454, 1u);
    store<F64>(arg1, 8, value6);
    store<F64>(arg1, 0, arg5);
    value6 = (value6 - arg3) / (arg4 - arg3);
    store<F64>(arg1, 344, (arg6 ? (1.0 - value6) : value6));
done14:;
    value12 = 0u;
    if (!load<U8>(arg1, 456)) goto done12;
done13:;
    value6 = recordwriters620(arg2, arg5, arg3, 0u);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, value6, F64(arg6), (frame + 16u));
    }
    if (value13) goto done12;
    store<F64>(frame, 8, arg4);
    store<F64>(frame, 0, arg5);
    value6 = recordwriters620(arg2, arg5, arg4, 0u);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, value6, (F64((arg6 ^ 1u))), frame);
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value6 = values818(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, 0.0, (arg6 ? (1.0 - value6) : value6), arg2);
    }
    decimal0 = load<F64>(arg2, 16);
    decimal1 = load<F64>(arg2, 24);
    arg3 = values818(decimal0, decimal1, arg3, arg4, arg5);
    if (!U32(arg3 >= 0.0)) goto done12;
    word0 = recordwriters433(arg1, 1.0, (arg6 ? (1.0 - arg3) : arg3), value14);
done12:;
    recordwriters1389(arg1, value12);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 1889
U32 recordwriters1889(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0, decimal1, decimal0, decimal2;
    F64 rootvalue;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0, word1;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, real0;
    frame = clientmem::pushframe(112);
    store<F64>(frame, 40, arg5);
    store<F64>(frame, 32, arg4);
    store<F64>(frame, 24, arg5);
    store<F64>(frame, 16, arg3);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 4u);
    if (load<F64>(arg2, 8) != arg5) goto done2;
    value8 = load<F64>(arg2, 0);
    decimal1 = value8;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value8) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value6, arg2);
done2:;
    if (load<F64>(arg2, 56) != arg5) goto done4;
    value6 = 0.0;
    value8 = load<F64>(arg2, 48);
    decimal1 = value8;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value8) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value6, (arg2 + 48u));
done4:;
    value16 = load<U8>(arg1, 454);
    if (value16) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value6 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value6, arg2);
        value16 = U32(load<U8>(arg1, 454));
    }
    if (value16) {
    done8:;
        if ((load<F64>(((value16 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 48);
    decimal1 = load<F64>(arg2, 56);
    value6 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value6, (arg2 + 48u));
done6:;
    recordreaders1384(frame);
    value19 = recordreaders1877(arg2, arg5, (frame + 80u));
    if (S32(value19) > 0) {
        value11 = arg4 - arg3;
        do {
            arg4 = load<F64>(((frame + 80u) + (value17 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            arg1 = load<U32>(frame, 0);
            if (arg4 == 0.0) {
                decimal0 = load<F64>(arg1, 0);
                goto done13;
            }
            if (arg4 == 1.0) {
                decimal0 = load<F64>(arg1, 48);
                goto done13;
            }
            value6 = arg4 * arg4;
            decimal0 = (value6 * arg4) * load<F64>(arg1, 48);
            decimal1 = value6;
            value6 = 1.0 - arg4;
            decimal1 = (decimal1 * (value6 * 3.0)) * load<F64>(arg1, 32);
            decimal2 = value6;
            value6 = value6 * value6;
            decimal2 = (decimal2 * value6) * load<F64>(arg1, 0);
            decimal0 = decimal0 + (decimal1 + (decimal2 + (((value6 * 3.0) * arg4) * load<F64>(arg1, 16))));
        done13:;
            arg4 = decimal0;
            store<F64>(frame, 64, arg5);
            store<F64>(frame, 56, arg4);
            store<F64>(frame, 48, ((arg4 - arg3) / value11));
            if (!(recordwriters1383(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value10 = load<F64>(frame, 72);
            value16 = load<U32>(frame, 8);
            if (load<U8>(value16, 454)) {
                arg2 = 0u;
                value8 = load<F64>(frame, 64);
                value24 = F32(value8);
                value15 = __builtin_bit_cast(U32, value24);
                value18 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                value20 = value18 + 256u;
                value9 = load<F64>(frame, 56);
                value25 = F32(value9);
                value15 = __builtin_bit_cast(U32, value25);
                value21 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                value22 = value21 + 256u;
                value26 = __builtin_fabsf(value24);
                value25 = __builtin_fabsf(value25);
                do {
                    value15 = value16 + (arg2 << 4);
                    word0 = value15;
                    if (load<F64>(word0, 0) != value9) goto done19;
                    if (load<F64>(value15, 8) != value8) goto done19;
                    arg4 = load<F64>((value16 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value10) goto done16;
                    arg4 = (value10 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        arg4 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        arg4 = load<F64>(arg1, 56);
                        decimal0 = load<F64>(arg1, 48);
                        goto done20;
                    }
                    value6 = arg4 * arg4;
                    value7 = value6 * arg4;
                    decimal0 = value7 * load<F64>(arg1, 56);
                    decimal1 = value6;
                    value6 = 1.0 - arg4;
                    value12 = decimal1 * (value6 * 3.0);
                    decimal1 = value12 * load<F64>(arg1, 40);
                    decimal2 = value6;
                    value6 = value6 * value6;
                    value13 = decimal2 * value6;
                    decimal2 = value13 * load<F64>(arg1, 8);
                    value6 = (value6 * 3.0) * arg4;
                    arg4 = decimal0 + (decimal1 + (decimal2 + (value6 * load<F64>(arg1, 24))));
                    decimal0 = value7 * load<F64>(arg1, 48);
                    decimal1 = value12 * load<F64>(arg1, 32);
                    decimal2 = value13 * load<F64>(arg1, 0);
                    decimal0 = decimal0 + (decimal1 + (decimal2 + (value6 * load<F64>(arg1, 16))));
                done20:;
                    value6 = decimal0;
                    value7 = decimal0 - value9;
                    word0 = __builtin_fabs(value7) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((arg4 - value8))) < 1.1920928955078125e-07)) goto done16;
                    value24 = F32(value6);
                    real0 = value24;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value25 <= 6.103515625e-05f))) {
                        value15 = __builtin_bit_cast(U32, value24);
                        value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                        word0 = value15;
                        if (S32(word0) >= S32(value22)) goto done19;
                        if (S32(value21) >= S32((value15 + 256u))) goto done19;
                    }
                    value24 = F32(arg4);
                    real0 = value24;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value26 <= 6.103515625e-05f))) {
                        value15 = __builtin_bit_cast(U32, value24);
                        value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                        word0 = value15;
                        if (S32(word0) >= S32(value20)) goto done19;
                        if (S32(value18) >= S32((value15 + 256u))) goto done19;
                    }
                    decimal0 = value7 * value7;
                    value7 = arg4 - value8;
                    rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
                    value7 = U32(value6 > value9) ? value9 : value6;
                    value7 = U32(arg4 < value7) ? arg4 : value7;
                    value7 = -(U32(value7 > value8) ? value8 : value7);
                    value6 = U32(value6 < value9) ? value9 : value6;
                    arg4 = U32(arg4 > value6) ? arg4 : value6;
                    arg4 = U32(arg4 < value8) ? value8 : arg4;
                    arg4 = U32(arg4 < value7) ? value7 : arg4;
                    value24 = F32((rootvalue + arg4));
                    value27 = F32(arg4);
                    word0 = __builtin_fabsf(value27) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value24) <= 4.76837158203125e-07f)) goto done16;
                    value15 = __builtin_bit_cast(U32, value27);
                    value23 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                    word0 = value23;
                    value15 = __builtin_bit_cast(U32, value24);
                    value15 = U32(S32(value15) < 0) ? (0u - (value15 & 2147483647u)) : value15;
                    word1 = value15;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value15) < S32((value23 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value16, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value16, value10, decimal2, (frame + 56u));
        done16:;
            ++value17;
            word0 = value17;
        } while (word0 != value19);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value16 = load<U8>(arg1, 454);
    if (!value16) goto done25;
    value15 = 0u;
    arg2 = 0u;
    if ((value16 - 1u) >= 3u) {
        value19 = value16 & 252u;
        arg6 = arg1 + 344u;
        do {
            value17 = arg2 << 3;
            value18 = arg6 + value17;
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value18 = arg6 + (value17 | 8u);
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value18 = arg6 + (value17 | 16u);
            store<F64>(value18, 0, (1.0 - load<F64>(value18, 0)));
            value17 = arg6 + (value17 | 24u);
            store<F64>(value17, 0, (1.0 - load<F64>(value17, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value19);
    }
    arg6 = value16 & 3u;
    if (!arg6) goto done25;
    do {
        value16 = arg1 + (arg2 << 3);
        store<F64>((value16 + 344u), 0u, (1.0 - load<F64>(value16, 344)));
        ++arg2;
        ++value15;
        word0 = value15;
    } while (word0 != arg6);
done25:;
    recordwriters1382(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 112);
    return arg1;
}

// 原函式 1890
U32 recordwriters1890(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 value22 = 0, decimal1, decimal0, decimal2, decimal3;
    F64 rootvalue;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, real0;
    frame = clientmem::pushframe(96);
    store<F64>(frame, 40, arg5);
    store<F64>(frame, 32, arg4);
    store<F64>(frame, 24, arg5);
    store<F64>(frame, 16, arg3);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 4u);
    if (load<F64>(arg2, 8) != arg5) goto done2;
    value17 = load<F64>(arg2, 0);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value16, arg2);
done2:;
    if (load<F64>(arg2, 40) != arg5) goto done4;
    value16 = 0.0;
    value17 = load<F64>(arg2, 32);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value16, (arg2 + 32u));
done4:;
    value8 = load<U8>(arg1, 454);
    if (value8) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value16 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value16, arg2);
        value8 = U32(load<U8>(arg1, 454));
    }
    if (value8) {
    done8:;
        if ((load<F64>(((value8 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 32);
    decimal1 = load<F64>(arg2, 40);
    value16 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value16, (arg2 + 32u));
done6:;
    recordreaders1388(frame);
    decimal0 = load<F64>(arg2, 40);
    value16 = load<F64>(arg2, 8);
    decimal2 = load<F64>(arg2, 24);
    value17 = F64(load<F32>(arg2, 48));
    value17 = ((decimal2 * value17) - (value17 * arg5)) + arg5;
    decimal0 = decimal0 + (value16 - (value17 + value17));
    value17 = value17 - value16;
    value11 = recordwriters573(decimal0, (value17 + value17), (value16 - arg5), (frame + 80u));
    if (S32(value11) > 0) {
        value21 = arg4 - arg3;
        do {
            arg4 = load<F64>(((frame + 80u) + (value9 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            arg1 = load<U32>(frame, 0);
            if (arg4 == 0.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 8));
                store<U64>(frame, 56, load<U64>(arg1, 0));
                goto done13;
            }
            if (arg4 == 1.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 40));
                store<U64>(frame, 56, load<U64>(arg1, 32));
                goto done13;
            }
            arg5 = load<F64>(arg1, 0);
            value20 = load<F64>(arg1, 32);
            value18 = load<F64>(arg1, 16);
            value16 = load<F64>(arg1, 8);
            decimal2 = load<F64>(arg1, 40);
            decimal3 = load<F64>(arg1, 24);
            value23 = load<F32>(arg1, 48);
            value19 = F64(value23);
            value17 = decimal3 * value19;
            decimal1 = (value16 + (decimal2 - (value17 + value17))) * arg4;
            value17 = value17 - value16;
            decimal1 = ((decimal1 + (value17 + value17)) * arg4) + value16;
            value23 = value23 + -1.0f;
            value16 = F64((value23 + value23));
            value17 = ((value16 - (value16 * arg4)) * arg4) + 1.0;
            store<F64>(frame, 64, (decimal1 / value17));
            decimal1 = arg5;
            value16 = value18 * value19;
            decimal2 = (arg5 + (value20 - (value16 + value16))) * arg4;
            arg5 = value16 - arg5;
            store<F64>(frame, 56, ((decimal1 + ((decimal2 + (arg5 + arg5)) * arg4)) / value17));
        done13:;
            store<F64>(frame, 48, ((load<F64>(frame, 56) - arg3) / value21));
            if (!(recordwriters1387(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value20 = load<F64>(frame, 72);
            value8 = load<U32>(frame, 8);
            if (load<U8>(value8, 454)) {
                arg2 = 0u;
                arg5 = load<F64>(frame, 64);
                value23 = F32(arg5);
                value7 = __builtin_bit_cast(U32, value23);
                value10 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value12 = value10 + 256u;
                value17 = load<F64>(frame, 56);
                value24 = F32(value17);
                value7 = __builtin_bit_cast(U32, value24);
                value13 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value14 = value13 + 256u;
                value25 = __builtin_fabsf(value23);
                value24 = __builtin_fabsf(value24);
                do {
                    value7 = value8 + (arg2 << 4);
                    word0 = value7;
                    if (load<F64>(word0, 0) != value17) goto done19;
                    if (load<F64>(value7, 8) != arg5) goto done19;
                    arg4 = load<F64>((value8 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value20) goto done16;
                    arg4 = (value20 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        value16 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        value16 = load<F64>(arg1, 40);
                        decimal0 = load<F64>(arg1, 32);
                        goto done20;
                    }
                    value16 = load<F64>(arg1, 8);
                    decimal1 = load<F64>(arg1, 40);
                    decimal2 = load<F64>(arg1, 24);
                    value23 = load<F32>(arg1, 48);
                    value19 = F64(value23);
                    value18 = decimal2 * value19;
                    decimal0 = (value16 + (decimal1 - (value18 + value18))) * arg4;
                    value18 = value18 - value16;
                    decimal0 = ((decimal0 + (value18 + value18)) * arg4) + value16;
                    value23 = value23 + -1.0f;
                    value16 = F64((value23 + value23));
                    value22 = ((value16 - (value16 * arg4)) * arg4) + 1.0;
                    value16 = decimal0 / value22;
                    value18 = load<F64>(arg1, 0);
                    decimal1 = load<F64>(arg1, 32);
                    value19 = load<F64>(arg1, 16) * value19;
                    decimal0 = (value18 + (decimal1 - (value19 + value19))) * arg4;
                    value19 = value19 - value18;
                    decimal0 = (((decimal0 + (value19 + value19)) * arg4) + value18) / value22;
                done20:;
                    arg4 = decimal0;
                    value18 = decimal0 - value17;
                    word0 = __builtin_fabs(value18) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((value16 - arg5))) < 1.1920928955078125e-07)) goto done16;
                    value23 = F32(arg4);
                    real0 = value23;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value24 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value23);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value14)) goto done19;
                        if (S32(value13) >= S32((value7 + 256u))) goto done19;
                    }
                    value23 = F32(value16);
                    real0 = value23;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value25 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value23);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value12)) goto done19;
                        if (S32(value10) >= S32((value7 + 256u))) goto done19;
                    }
                    decimal0 = value18 * value18;
                    value18 = value16 - arg5;
                    rootvalue = __builtin_sqrt((decimal0 + (value18 * value18)));
                    value18 = U32(arg4 > value17) ? value17 : arg4;
                    value18 = U32(value16 < value18) ? value16 : value18;
                    value18 = -(U32(arg5 < value18) ? arg5 : value18);
                    arg4 = U32(arg4 < value17) ? value17 : arg4;
                    arg4 = U32(arg4 < value16) ? value16 : arg4;
                    arg4 = U32(arg4 < arg5) ? arg5 : arg4;
                    arg4 = U32(arg4 < value18) ? value18 : arg4;
                    value23 = F32((rootvalue + arg4));
                    value26 = F32(arg4);
                    word0 = __builtin_fabsf(value26) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value23) <= 4.76837158203125e-07f)) goto done16;
                    value7 = __builtin_bit_cast(U32, value26);
                    value15 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word0 = value15;
                    value7 = __builtin_bit_cast(U32, value23);
                    value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word1 = value7;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value7) < S32((value15 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value8, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value8, value20, decimal2, (frame + 56u));
        done16:;
            ++value9;
            word0 = value9;
        } while (word0 != value11);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value8 = load<U8>(arg1, 454);
    if (!value8) goto done25;
    value7 = 0u;
    arg2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value11 = value8 & 252u;
        arg6 = arg1 + 344u;
        do {
            value9 = arg2 << 3;
            value10 = arg6 + value9;
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 8u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 16u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value9 = arg6 + (value9 | 24u);
            store<F64>(value9, 0, (1.0 - load<F64>(value9, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value11);
    }
    arg6 = value8 & 3u;
    if (!arg6) goto done25;
    do {
        value8 = arg1 + (arg2 << 3);
        store<F64>((value8 + 344u), 0u, (1.0 - load<F64>(value8, 344)));
        ++arg2;
        ++value7;
        word0 = value7;
    } while (word0 != arg6);
done25:;
    recordwriters1386(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 1891
U32 recordwriters1891(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 decimal1, decimal0, decimal2;
    F64 rootvalue;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, real0;
    frame = clientmem::pushframe(96);
    store<F64>(frame, 40, arg5);
    store<F64>(frame, 32, arg4);
    store<F64>(frame, 24, arg5);
    store<F64>(frame, 16, arg3);
    store<U8>(frame, 12, 1u);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, arg2);
    store<U32>(frame, 4, (frame + 16u));
    store<U8>(arg1, 455, 5u);
    if (load<F64>(arg2, 8) != arg5) goto done2;
    value17 = load<F64>(arg2, 0);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done2;
    }
    word0 = recordwriters433(arg1, 0.0, value16, arg2);
done2:;
    if (load<F64>(arg2, 40) != arg5) goto done4;
    value16 = 0.0;
    value17 = load<F64>(arg2, 32);
    decimal1 = value17;
    if (arg3 != decimal1) {
        value16 = 1.0;
        if (arg4 != value17) goto done4;
    }
    word0 = recordwriters433(arg1, 1.0, value16, (arg2 + 32u));
done4:;
    value8 = load<U8>(arg1, 454);
    if (value8) {
        if (load<F64>(arg1, 240) == 0.0) goto done8;
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value16 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (!U32(decimal0 < 0.0)) {
        word0 = recordwriters433(arg1, 0.0, value16, arg2);
        value8 = U32(load<U8>(arg1, 454));
    }
    if (value8) {
    done8:;
        if ((load<F64>(((value8 << 3) + arg1), 232u)) == 1.0) goto done6;
    }
    decimal0 = load<F64>(arg2, 32);
    decimal1 = load<F64>(arg2, 40);
    value16 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value16;
    if (decimal0 < 0.0) goto done6;
    word0 = recordwriters433(arg1, 1.0, value16, (arg2 + 32u));
done6:;
    recordreaders1378(frame);
    decimal0 = load<F64>(arg2, 40);
    value16 = load<F64>(arg2, 8);
    value17 = load<F64>(arg2, 24);
    decimal0 = decimal0 + (value16 - (value17 + value17));
    value17 = value17 - value16;
    value11 = recordwriters573(decimal0, (value17 + value17), (value16 - arg5), (frame + 80u));
    if (S32(value11) > 0) {
        value21 = arg4 - arg3;
        do {
            arg4 = load<F64>(((frame + 80u) + (value9 << 3)), 0u);
            store<F64>(frame, 72, arg4);
            arg1 = load<U32>(frame, 0);
            if (arg4 == 0.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 8));
                store<U64>(frame, 56, load<U64>(arg1, 0));
                goto done13;
            }
            if (arg4 == 1.0) {
                store<U64>((frame + 64u), 0u, load<U64>(arg1, 40));
                store<U64>(frame, 56, load<U64>(arg1, 32));
                goto done13;
            }
            value16 = load<F64>(arg1, 32);
            value17 = load<F64>(arg1, 16);
            value19 = load<F64>(arg1, 0);
            value18 = arg4 * arg4;
            decimal1 = value18 * load<F64>(arg1, 40);
            arg5 = 1.0 - arg4;
            value20 = arg5 * arg5;
            decimal2 = value20 * load<F64>(arg1, 8);
            arg4 = (arg5 + arg5) * arg4;
            store<F64>(frame, 64, (decimal1 + (decimal2 + (arg4 * load<F64>(arg1, 24)))));
            store<F64>(frame, 56, ((value18 * value16) + ((value20 * value19) + (arg4 * value17))));
        done13:;
            store<F64>(frame, 48, ((load<F64>(frame, 56) - arg3) / value21));
            if (!(recordwriters1377(frame, (frame + 72u), (frame + 48u), (frame + 56u), 1u))) goto done16;
            value19 = load<F64>(frame, 72);
            value8 = load<U32>(frame, 8);
            if (load<U8>(value8, 454)) {
                arg2 = 0u;
                arg5 = load<F64>(frame, 64);
                value22 = F32(arg5);
                value7 = __builtin_bit_cast(U32, value22);
                value10 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value12 = value10 + 256u;
                value17 = load<F64>(frame, 56);
                value23 = F32(value17);
                value7 = __builtin_bit_cast(U32, value23);
                value13 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                value14 = value13 + 256u;
                value24 = __builtin_fabsf(value22);
                value23 = __builtin_fabsf(value23);
                do {
                    value7 = value8 + (arg2 << 4);
                    word0 = value7;
                    if (load<F64>(word0, 0) != value17) goto done19;
                    if (load<F64>(value7, 8) != arg5) goto done19;
                    arg4 = load<F64>((value8 + (arg2 << 3)), 240u);
                    decimal0 = arg4;
                    if (decimal0 == value19) goto done16;
                    arg4 = (value19 + arg4) * 0.5;
                    decimal0 = arg4;
                    if (decimal0 == 0.0) {
                        value16 = load<F64>(arg1, 8);
                        decimal0 = load<F64>(arg1, 0);
                        goto done20;
                    }
                    if (arg4 == 1.0) {
                        value16 = load<F64>(arg1, 40);
                        decimal0 = load<F64>(arg1, 32);
                        goto done20;
                    }
                    value18 = arg4 * arg4;
                    decimal0 = value18 * load<F64>(arg1, 40);
                    value16 = 1.0 - arg4;
                    value20 = value16 * value16;
                    decimal1 = value20 * load<F64>(arg1, 8);
                    arg4 = (value16 + value16) * arg4;
                    value16 = decimal0 + (decimal1 + (arg4 * load<F64>(arg1, 24)));
                    decimal0 = value18 * load<F64>(arg1, 32);
                    decimal1 = value20 * load<F64>(arg1, 0);
                    decimal0 = decimal0 + (decimal1 + (arg4 * load<F64>(arg1, 16)));
                done20:;
                    arg4 = decimal0;
                    value18 = decimal0 - value17;
                    word0 = __builtin_fabs(value18) < 1.1920928955078125e-07;
                    if (word0 & U32((__builtin_fabs((value16 - arg5))) < 1.1920928955078125e-07)) goto done16;
                    value22 = F32(arg4);
                    real0 = value22;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value23 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value22);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value14)) goto done19;
                        if (S32(value13) >= S32((value7 + 256u))) goto done19;
                    }
                    value22 = F32(value16);
                    real0 = value22;
                    if (!U32(U32(__builtin_fabsf(real0) <= 6.103515625e-05f) & U32(value24 <= 6.103515625e-05f))) {
                        value7 = __builtin_bit_cast(U32, value22);
                        value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                        word0 = value7;
                        if (S32(word0) >= S32(value12)) goto done19;
                        if (S32(value10) >= S32((value7 + 256u))) goto done19;
                    }
                    decimal0 = value18 * value18;
                    value18 = value16 - arg5;
                    rootvalue = __builtin_sqrt((decimal0 + (value18 * value18)));
                    value18 = U32(arg4 > value17) ? value17 : arg4;
                    value18 = U32(value16 < value18) ? value16 : value18;
                    value18 = -(U32(arg5 < value18) ? arg5 : value18);
                    arg4 = U32(arg4 < value17) ? value17 : arg4;
                    arg4 = U32(arg4 < value16) ? value16 : arg4;
                    arg4 = U32(arg4 < arg5) ? arg5 : arg4;
                    arg4 = U32(arg4 < value18) ? value18 : arg4;
                    value22 = F32((rootvalue + arg4));
                    value25 = F32(arg4);
                    word0 = __builtin_fabsf(value25) <= 4.76837158203125e-07f;
                    if (word0 & U32(__builtin_fabsf(value22) <= 4.76837158203125e-07f)) goto done16;
                    value7 = __builtin_bit_cast(U32, value25);
                    value15 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word0 = value15;
                    value7 = __builtin_bit_cast(U32, value22);
                    value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
                    word1 = value7;
                    if (S32(word0) >= S32((word1 + 8u))) goto done19;
                    if (S32(value7) < S32((value15 + 8u))) goto done16;
                done19:;
                    ++arg2;
                    word0 = arg2;
                } while (word0 < U32(load<U8>(value8, 454)));
            }
            decimal2 = load<F64>(frame, 48);
            word0 = recordwriters433(value8, value19, decimal2, (frame + 56u));
        done16:;
            ++value9;
            word0 = value9;
        } while (word0 != value11);
    }
    arg1 = load<U32>(frame, 8);
    if (!arg6) goto done25;
    value8 = load<U8>(arg1, 454);
    if (!value8) goto done25;
    value7 = 0u;
    arg2 = 0u;
    if ((value8 - 1u) >= 3u) {
        value11 = value8 & 252u;
        arg6 = arg1 + 344u;
        do {
            value9 = arg2 << 3;
            value10 = arg6 + value9;
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 8u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value10 = arg6 + (value9 | 16u);
            store<F64>(value10, 0, (1.0 - load<F64>(value10, 0)));
            value9 = arg6 + (value9 | 24u);
            store<F64>(value9, 0, (1.0 - load<F64>(value9, 0)));
            arg2 = arg2 + 4u;
            word0 = arg2;
        } while (word0 != value11);
    }
    arg6 = value8 & 3u;
    if (!arg6) goto done25;
    do {
        value8 = arg1 + (arg2 << 3);
        store<F64>((value8 + 344u), 0u, (1.0 - load<F64>(value8, 344)));
        ++arg2;
        ++value7;
        word0 = value7;
    } while (word0 != arg6);
done25:;
    recordwriters1376(frame);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 1892
U32 recordwriters1892(U32 arg1, U32 arg2, F64 arg3, F64 arg4, F64 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, decimal1, decimal0;
    F64 decimal2;
    U32 value10 = 0, frame = 0, value12 = 0, value13 = 0, word0;
    U32 word3;
    F32 value14 = 0, value15 = 0, real1;
    frame = clientmem::pushframe(32);
    store<U8>(arg1, 455, 3u);
    store<F64>(frame, 24, arg5);
    store<F64>(frame, 16, arg3);
    if (arg3 == load<F64>(arg2, 0)) {
        if (load<F64>(arg2, 8) == arg5) goto done3;
    }
    if (load<F64>(arg2, 16) != arg3) goto done2;
    value6 = 1.0;
    if (load<F64>(arg2, 24) != arg5) goto done2;
done3:;
    word0 = recordwriters433(arg1, value6, F64(arg6), (frame + 16u));
done2:;
    value12 = arg3 == arg4;
    if (value12) goto done5;
    store<F64>(frame, 8, arg5);
    store<F64>(frame, 0, arg4);
    value6 = load<F64>(arg2, 8);
    if (arg4 == load<F64>(arg2, 0)) {
        if (arg5 == value6) goto done7;
    }
    if (load<F64>(arg2, 16) != arg4) goto done6;
    value7 = 1.0;
    if (load<F64>(arg2, 24) != arg5) goto done6;
done7:;
    word0 = recordwriters433(arg1, value7, (F64((arg6 ^ 1u))), frame);
    value6 = load<F64>(arg2, 8);
done6:;
    if (arg5 != value6) goto done9;
    value6 = 0.0;
    value7 = load<F64>(arg2, 0);
    decimal1 = value7;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value7) goto done9;
    }
    word0 = recordwriters433(arg1, 0.0, (arg6 ? (1.0 - value6) : value6), arg2);
done9:;
    if (load<F64>(arg2, 24) != arg5) goto done5;
    value6 = 0.0;
    value10 = arg2 + 16u;
    value7 = load<F64>(value10, 0);
    decimal1 = value7;
    if (arg3 != decimal1) {
        value6 = 1.0;
        if (arg4 != value7) goto done5;
    }
    word0 = recordwriters433(arg1, 1.0, (arg6 ? (1.0 - value6) : value6), value10);
done5:;
    value7 = load<F64>(arg2, 24);
    value6 = load<F64>(arg2, 8);
    value10 = value6 > value7;
    value8 = value10 ? value7 : value6;
    if (value8 > arg5) goto done14;
    value9 = value10 ? value6 : value7;
    if (value9 < arg5) goto done14;
    value14 = F32(value8);
    word0 = __builtin_fabsf(value14) <= 9.5367431640625e-07f;
    value15 = F32(value9);
    real1 = value15;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f))) {
        value10 = __builtin_bit_cast(U32, value14);
        value13 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
        word0 = value13;
        value10 = __builtin_bit_cast(U32, value15);
        value10 = U32(S32(value10) < 0) ? (0u - (value10 & 2147483647u)) : value10;
        if (S32(word0) >= S32((value10 + 16u))) goto done15;
        if (S32(value10) >= S32((value13 + 16u))) goto done15;
    }
    value10 = 1u;
    decimal0 = load<F64>(arg2, 0);
    decimal0 = decimal0 - load<F64>(arg2, 16);
    if (!(__builtin_fabs(decimal0) > (value9 - value8))) {
    done15:;
        if (load<U8>(arg1, 454)) goto done14;
        value6 = (arg5 - value6) / (value7 - value6);
        word3 = value6 < 8.881784197001252e-16;
        value6 = word3 ? 0.0 : (U32(value6 > 0.9999999999999991) ? 1.0 : value6);
        store<F64>(arg1, 240, value6);
        decimal1 = value6;
        decimal2 = load<F64>(arg2, 16);
        value6 = load<F64>(arg2, 0);
        value6 = (decimal1 * (decimal2 - value6)) + value6;
        decimal1 = value6;
        if (!U32(((arg3 - decimal1) * (arg4 - value6)) <= 0.0)) goto done14;
        store<U8>(arg1, 454, 1u);
        store<F64>(arg1, 8, arg5);
        store<F64>(arg1, 0, value6);
        value6 = (value6 - arg3) / (arg4 - arg3);
        store<F64>(arg1, 344, (arg6 ? (1.0 - value6) : value6));
    done14:;
        value10 = 0u;
        if (!load<U8>(arg1, 456)) goto done12;
    }
    value6 = recordwriters620(arg2, arg3, arg5, 0u);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, value6, F64(arg6), (frame + 16u));
    }
    if (value12) goto done12;
    store<F64>(frame, 8, arg5);
    store<F64>(frame, 0, arg4);
    value6 = recordwriters620(arg2, arg4, arg5, 0u);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, value6, (F64((arg6 ^ 1u))), frame);
    }
    decimal0 = load<F64>(arg2, 0);
    decimal1 = load<F64>(arg2, 8);
    value6 = values819(decimal0, decimal1, arg3, arg4, arg5);
    decimal0 = value6;
    if (decimal0 >= 0.0) {
        word0 = recordwriters433(arg1, 0.0, (arg6 ? (1.0 - value6) : value6), arg2);
    }
    decimal0 = load<F64>(arg2, 16);
    decimal1 = load<F64>(arg2, 24);
    arg3 = values819(decimal0, decimal1, arg3, arg4, arg5);
    if (!U32(arg3 >= 0.0)) goto done12;
    word0 = recordwriters433(arg1, 1.0, (arg6 ? (1.0 - arg3) : arg3), (arg2 + 16u));
done12:;
    recordwriters1389(arg1, value10);
    arg1 = U32(load<U8>(arg1, 454));
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 1895
void recordwriters1895(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    F32 value13 = 0;
    frame = clientmem::pushframe(48);
    if (arg5) {
        if (load<U8>(arg4, 0)) goto done4;
        value11 = 1u;
        if (arg5 < 2u) {
            goto done6;
        }
        value12 = 1u;
        do {
            value8 = load<U8>((arg4 + value12), 0u);
            if (value8 > 5u) goto done4;
            if (!((value8 | value9) & 255u)) goto done4;
            if (value8 ? U32((value9 & 255u) == 5u) : 0u) goto done4;
            value10 = U32(value10 + U32(value8 == 3u));
            value11 = value11 + U32(load<U8>((value8 + 4559952u), 0u));
            value9 = value8;
            ++value12;
            word0 = value12;
        } while (word0 != arg5);
    done6:;
        if (arg3 != value11) goto done4;
        if (arg7 != value10) goto done4;
        if (!arg7) goto done3;
        value9 = arg6 + (arg7 << 2);
        value8 = arg6;
        do {
            value13 = load<F32>(value8, 0);
            if (!U32(value13 >= 0.0f)) goto done4;
            value13 = value13 - value13;
            if (value13 != value13) goto done4;
            value8 = value8 + 4u;
            word1 = value8;
        } while (value9 != word1);
        goto done3;
    }
    if (!(arg3 | arg7)) goto done3;
done4:;
    store<U32>(arg1, 0, 0u);
    goto done2;
done3:;
    store<U8>(frame, 40, 0u);
    store<U64>(frame, 8, load<U64>(frame, 32));
    store<U32>(frame, 16, load<U32>(frame, 40));
    store<U8>(frame, 24, 0u);
    store<U64>(frame, 0, load<U64>(frame, 24));
    owners541(arg1, arg2, arg3, arg4, arg5, arg6, arg7, frame, 0u, 0u);
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 1896
void recordwriters1896() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 417205u);
    store<U32>(frame, 4, 40u);
    store<U32>(frame, 0, 380863u);
    recordwriters634(428047u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1897
U32 recordwriters1897(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, real0;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1, word2, word4;
    frame = clientmem::pushframe(32);
    value9 = load<U32>(arg1, 40);
    word0 = value9;
    if (!word0) {
        store<U64>(arg1, 60, 0ull);
        store<U8>(arg1, 89, 0u);
        store<U64>(arg1, 68, 0ull);
        word0 = 1u;
        goto done2;
    }
    if ((arg4 & 255u)) goto done4;
    arg3 = load<U32>(arg1, 56);
    if (!arg3) {
        arg3 = 0u;
        goto done4;
    }
    arg4 = load<U32>(arg1, 52);
    value10 = arg3 & 3u;
    if ((arg3 - 1u) < 3u) {
        arg3 = 0u;
        goto done6;
    }
    value13 = arg3 & 4294967292u;
    arg3 = 0u;
    do {
        word0 = U32(load<U8>(arg4, 3)) + 4559965u;
        word0 = load<U8>(word0, 0);
        word1 = U32(load<U8>(arg4, 2)) + 4559965u;
        word1 = load<U8>(word1, 0);
        word2 = U32(load<U8>(arg4, 1)) + 4559965u;
        word2 = load<U8>(word2, 0);
        word4 = U32(load<U8>(arg4, 0)) + 4559965u;
        arg3 = word0 | (word1 | (word2 | (arg3 | U32(load<U8>(word4, 0)))));
        arg4 = arg4 + 4u;
        value12 = value12 + 4u;
        word0 = value12;
    } while (word0 != value13);
done6:;
    if (!value10) goto done4;
    do {
        word1 = U32(load<U8>(arg4, 0)) + 4559965u;
        arg3 = arg3 | U32(load<U8>(word1, 0));
        ++arg4;
        ++value11;
        word0 = value11;
    } while (word0 != value10);
done4:;
    store<U8>(arg1, 89, arg3);
    if (load<U8>(arg2, 16)) {
        value4 = load<F32>(arg2, 0);
        value5 = load<F32>(arg2, 8);
        value6 = load<F32>(arg2, 12);
        value7 = load<F32>(arg2, 4);
        store<F32>(arg1, 72, (U32(value6 > value7) ? value6 : value7));
        store<F32>(arg1, 68, (U32(value4 < value5) ? value5 : value4));
        store<F32>((arg1 + 64u), 0u, (U32(value6 < value7) ? value6 : value7));
        store<F32>(arg1, 60, (U32(value4 > value5) ? value5 : value4));
        word0 = 1u;
        goto done2;
    }
    arg2 = load<U32>(arg1, 36);
    arg3 = load<U32>(arg1, 56);
    if (arg3 < 2u) goto done12;
    word0 = (arg3 + load<U32>(arg1, 52)) - 1u;
    if (load<U8>(word0, 0)) goto done12;
    --value9;
    arg3 = arg2 + (value9 << 3);
    value4 = load<F32>(arg3, 0);
    value4 = (value4 - value4) * load<F32>(arg3, 4);
    real0 = value4;
    if (real0 != value4) goto done11;
done12:;
    recordwriters698((frame + 8u), arg2, value9);
    if (!load<U8>(frame, 24)) goto done11;
    store<U64>(arg1, 60, load<U64>(frame, 8));
    store<U64>(arg1, 68, load<U64>(frame, 16));
    word0 = 1u;
    goto done2;
done11:;
    word0 = 0u;
done2:;
    arg4 = word0;
    clientmem::popframe(frame, 32);
    return arg4;
}

// 原函式 1903
U32 recordwriters1903(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 real0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    U32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    U32 word0, word1;
    U64 value34 = 0;
    value27 = load<U32>(arg2, 0);
    value23 = load<U32>(arg2, 4);
    if (!value23) {
        goto done2;
    }
    value19 = value23;
    do {
        value16 = value19;
        if (!value16) {
            value16 = 0u;
            goto done2;
        }
        value19 = value16 - 1u;
        word1 = value19;
    } while (!U32(load<U8>((value27 + word1), 0u)));
done2:;
    if (value16 != value23) {
        store<U32>(arg1, 4, (load<U32>(arg1, 4) + (value16 - value23)));
        store<U32>(arg2, 4, value16);
        store<U32>(arg2, 0, value27);
        value23 = value16;
    }
    if (!value23) {
        return 2u;
    }
    value18 = stackptr + 4294967232u;
    value24 = load<U32>(arg1, 0);
    value28 = load<U32>(arg1, 4);
    if (S32(value28) < 4) goto done10;
    value16 = value24 + 8u;
    value17 = value24 + (value28 << 3);
    value34 = load<U64>(value24, 0);
    value10 = __builtin_bit_cast(F32, (U32((value34 >> (32ull & 63)))));
    value5 = load<F32>(value24, 4);
    value4 = load<F32>(value24, 0);
    value11 = __builtin_bit_cast(F32, U32(value34));
    value29 = 2u;
    arg1 = 2u;
    value19 = 0u;
    do {
        value7 = load<F32>(value16, 0);
        value4 = value7 - value4;
        real0 = value4;
        value6 = load<F32>(value16, 4);
        value5 = value6 - value5;
        if (!U32(U32(real0 == 0.0f) & U32(value5 == 0.0f))) {
            value8 = (value4 - value4) * value5;
            if (value8 != value8) {
                return 3u;
            }
            arg2 = 3u;
            value22 = value4 < 0.0f;
            value19 = value19 + U32(arg1 != value22);
            if (S32(value19) > 3) goto done9;
            value25 = value5 < 0.0f;
            value26 = U32(value29 != value25);
            arg1 = value22;
            value29 = value25;
            value21 = value21 + value26;
            if (S32(value21) > 3) goto done9;
        }
        value5 = value6;
        value4 = value7;
        value16 = value16 + 8u;
        word0 = value16;
    } while (word0 != value17);
    value7 = value11 - value4;
    real0 = value7;
    value6 = value10 - value5;
    if (U32(real0 == 0.0f) & U32(value6 == 0.0f)) goto done10;
    value4 = (value7 - value7) * value6;
    if (value4 != value4) {
        return 3u;
    }
    arg2 = 3u;
    if (S32(U32(value19 + U32(arg1 != U32(value7 < 0.0f)))) > 3) goto done9;
    if (S32(U32(value21 + U32(value29 != U32(value6 < 0.0f)))) > 3) goto done9;
done10:;
    store<U32>(value18, 40, arg4);
    store<U32>(value18, 32, value23);
    store<U32>(value18, 24, value28);
    store<U32>(value18, 36, arg3);
    store<U32>(value18, 20, value24);
    store<U32>(value18, 16, 0u);
    store<U32>(value18, 8, 0u);
    store<U32>(value18, 28, value27);
    arg1 = value23 - 1u;
    word1 = arg1;
    if (!U32(load<U8>((value27 + word1), 0u))) {
        store<U32>(value18, 32, arg1);
        store<U32>(value18, 28, value27);
        value23 = arg1;
    }
    value32 = value18 + 52u;
    value33 = value18 + 44u;
    arg1 = 0u;
    value16 = 0u;
    value30 = 2u;
    value17 = 5u;
    value6 = 0.0f;
    value7 = 0.0f;
    value4 = 0.0f;
    value5 = 0.0f;
    value10 = 0.0f;
    value11 = 0.0f;
    value25 = 0u;
    value19 = 0u;
repeat16:;
    if (!(value16 != value23)) goto branch18;
    value22 = value16 + 1u;
    store<U32>(value18, 12, value22);
    arg2 = 0u;
    value21 = load<U8>((value16 + value27), 0u);
    switch (value21) {
        case 0: goto done26;
        case 1: goto done21;
        case 2: goto done25;
        case 3: goto done24;
        case 4: goto done23;
        case 5: goto done22;
        default: goto done20;
    }
done26:;
    arg2 = arg1 + 1u;
    store<U32>(value18, 8, arg2);
    if (arg1 >= value28) goto done8;
    store<U64>(value18, 52, (load<U64>((value24 + (arg1 << 3)), 0u)));
    value21 = 0u;
    arg1 = arg2;
    value26 = value32;
    word0 = 1u;
    goto done19;
done25:;
    arg2 = 2u;
    goto done20;
done24:;
    arg3 = value31 + 1u;
    store<U32>(value18, 16, arg3);
    value16 = U32(arg4 > value31);
    arg2 = 2u;
    value31 = arg3;
    if (value16) goto done20;
    goto done8;
done23:;
    arg2 = 3u;
    goto done20;
done22:;
    arg2 = arg1 - 1u;
    if (value28 <= arg2) goto done8;
    store<U64>(value18, 44, (load<U64>((value24 + (arg2 << 3)), 0u)));
    value21 = 5u;
    value26 = value33;
    word0 = 2u;
    goto done19;
done21:;
    arg2 = 1u;
done20:;
    arg3 = arg1 + arg2;
    store<U32>(value18, 8, arg3);
    --arg1;
    word1 = arg1;
    if (value28 <= word1) goto done8;
    value26 = value24 + (arg1 << 3);
    arg1 = arg3;
    word0 = arg2 + 1u;
done19:;
    value29 = word0;
    arg3 = value25;
    switch (value19) {
        case 0: goto done28;
        case 1: goto done27;
        default: goto done17;
    }
done28:;
    arg3 = 1u;
    if (value21) goto done27;
    value19 = 0u;
    value16 = value22;
    value17 = 5u;
    value4 = load<F32>(value26, 4);
    value12 = value4;
    real0 = value12;
    value5 = load<F32>(value26, 0);
    value13 = value5;
    real0 = value13;
    goto repeat16;
done27:;
    switch (value21) {
        case 0: goto done30;
        case 1: goto done29;
        case 2: goto done29;
        case 3: goto done29;
        case 4: goto done29;
        case 5: goto done30;
        default: goto done29;
    }
done30:;
    if (value5 != value13) goto done32;
    if (value4 != value12) goto done32;
    value8 = value6;
    value9 = value7;
    goto done31;
done32:;
    arg2 = 3u;
    value8 = value12 - value4;
    value9 = value13 - value5;
    value4 = (value7 * value8) - (value9 * value6);
    value5 = value4 - value4;
    if (value5 != value5) goto done9;
    if (value4 == 0.0f) {
        if (((value7 * value9) + (value6 * value8)) < 0.0f) goto done34;
        value8 = value6;
        value9 = value7;
        goto done33;
    }
    value16 = value4 > 0.0f;
    arg3 = value16 ? 2u : 1u;
    if (value17 == 5u) {
        value30 = U32(!value16);
        value17 = arg3;
        goto done33;
    }
    value4 = value12;
    value5 = value13;
    if (arg3 == value17) goto done31;
    goto done9;
done34:;
    if (S32(value20) > 1) goto done9;
    ++value20;
done33:;
    value4 = value12;
    value5 = value13;
done31:;
    arg2 = 3u;
    value6 = (value9 * value10) - (value11 * value8);
    value7 = value6 - value6;
    if (value7 != value7) goto done9;
    if (value6 == 0.0f) {
        value19 = 2u;
        value25 = 0u;
        value16 = value22;
        value7 = value9;
        real0 = value7;
        value6 = value8;
        if (!U32(((real0 * value11) + (value10 * value6)) < 0.0f)) goto repeat16;
        arg3 = U32(S32(value20) < 2);
        ++value20;
        value6 = value10;
        value7 = value11;
        if (arg3) goto repeat16;
        goto done9;
    }
    value16 = value6 > 0.0f;
    arg3 = value16 ? 2u : 1u;
    if (value17 == 5u) {
        value30 = U32(!value16);
        value19 = 2u;
        value25 = 0u;
        value16 = value22;
        value17 = arg3;
        value6 = value10;
        value7 = value11;
        goto repeat16;
    }
    value19 = 2u;
    value25 = 0u;
    value16 = value22;
    value6 = value10;
    value7 = value11;
    if (arg3 == value17) goto repeat16;
    goto done9;
done29:;
    value19 = 1u;
    value16 = value22;
    value25 = arg3;
    value21 = load<U8>((value21 + 4559958u), 0u);
    if (!value21) goto repeat16;
    arg2 = 1u;
    do {
        arg3 = arg2;
        if (arg3 == value29) goto done8;
        arg2 = value26 + (arg3 << 3);
        value8 = load<F32>(arg2, 4);
        value9 = load<F32>(arg2, 0);
        if (U32(value9 == value5) & U32(value4 == value8)) goto done40;
        if (value5 != value13) goto done41;
        if (value4 != value12) goto done41;
        if (value17 != 5u) goto done41;
        if (value7 != 0.0f) goto done41;
        if (value6 != 0.0f) goto done41;
        value6 = value8 - value4;
        value7 = value9 - value5;
        value17 = 5u;
        value4 = value8;
        value5 = value9;
        value10 = value6;
        value11 = value7;
        goto done40;
    done41:;
        arg2 = 3u;
        value4 = value8 - value4;
        value5 = value9 - value5;
        value14 = (value7 * value4) - (value5 * value6);
        value15 = value14 - value14;
        if (value15 != value15) goto done9;
        if (value14 == 0.0f) {
            if (!U32(((value7 * value5) + (value6 * value4)) < 0.0f)) goto done42;
            if (S32(value20) > 1) goto done9;
            ++value20;
            goto done43;
        }
        value19 = value14 > 0.0f;
        value22 = value19 ? 2u : 1u;
        if (value17 == 5u) {
            value30 = U32(!value19);
            value17 = value22;
            goto done43;
        }
        value6 = value4;
        value7 = value5;
        value4 = value8;
        value5 = value9;
        if (value17 != value22) goto done9;
        goto done40;
    done43:;
        value6 = value4;
        value7 = value5;
    done42:;
        value4 = value8;
        value5 = value9;
    done40:;
        value19 = 1u;
        arg2 = arg3 + 1u;
    } while (arg3 != value21);
    goto repeat16;
branch18:;
    if (!(value25 & 1u)) goto done46;
    if (U32(value5 == value13) & U32(value4 == value12)) goto done48;
    arg2 = 3u;
    value4 = value12 - value4;
    value8 = value13 - value5;
    value5 = (value7 * value4) - (value8 * value6);
    value9 = value5 - value5;
    if (value9 != value9) goto done9;
    if (value5 == 0.0f) {
        if (!U32(((value7 * value8) + (value6 * value4)) < 0.0f)) goto done48;
        if (S32(value20) > 1) goto done9;
        ++value20;
        goto done47;
    }
    arg1 = U32(U32(value5 > 0.0f) ? 2u : 1u);
    if (value17 == 5u) {
        value30 = U32(!U32(value5 > 0.0f));
        value17 = arg1;
        goto done47;
    }
    if (arg1 != value17) goto done9;
    goto done47;
done48:;
    value4 = value6;
    value8 = value7;
done47:;
    arg2 = 3u;
    value6 = (value8 * value10) - (value11 * value4);
    value7 = value6 - value6;
    if (value7 != value7) goto done9;
    if (value6 == 0.0f) {
        if (!U32(((value8 * value11) + (value10 * value4)) < 0.0f)) goto done46;
        if (S32(value20) > 1) goto done9;
        ++value20;
        goto done46;
    }
    if (value17 == 5u) {
        return U32(!U32(value6 > 0.0f));
    }
    if (U32(U32(value6 > 0.0f) ? 2u : 1u) != value17) goto done9;
done46:;
    arg2 = value30;
    if (arg2 != 2u) goto done9;
    arg2 = U32(U32(S32(value20) > 2) ? 3u : 2u);
    goto done9;
done17:;
    value16 = value22;
    if (!value21) goto repeat16;
    return 3u;
done9:;
    return arg2;
done8:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1905
U32 recordwriters1905(U32 arg1, F32 arg2, F32 arg3) {
    U32 frame = 0, value4 = 0, word3, word4, word5;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg1, 36);
    if ((value4 & 192u) == 128u) {
        word5 = load<F32>(arg1, 32) != 1.0f;
        word4 = load<F32>(arg1, 28) != 0.0f;
        word3 = load<F32>(arg1, 24) != 0.0f;
        value4 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg1, 36, value4);
    }
    if (value4 & 8u) {
        store<U32>(frame, 40, 1065353216u);
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 20, 4575657221408423936ull);
        store<U64>(frame, 8, 1065353216ull);
        store<F32>(frame, 28, arg3);
        store<F32>(frame, 16, arg2);
        value4 = U32(arg2 != 0.0f) ? 17u : U32(U32(arg3 != 0.0f) ? 17u : 16u);
        store<U32>(frame, 44, value4);
        if (!(value4 & 1u)) goto done3;
        recordwriters1570(arg1, (frame + 8u), arg1);
        goto done3;
    }
    arg2 = load<F32>(arg1, 8) + arg2;
    store<F32>(arg1, 8, arg2);
    arg3 = load<F32>(arg1, 20) + arg3;
    store<F32>(arg1, 20, arg3);
    store<U32>(arg1, 36, U32((value4 & 4294967294u) | U32(U32(arg2 != 0.0f) | U32(arg3 != 0.0f))));
done3:;
    clientmem::popframe(frame, 48);
    return arg1;
}

// 原函式 1907
F32 recordwriters1907(U32 arg1, F32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word3, word4, word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, real1;
    U64 value16 = 0;
    F64 value17 = 0, decimal0, decimal1;
    frame = clientmem::pushframe(96);
    value4 = load<U32>(arg3, 36);
    if ((value4 & 192u) == 128u) {
        word5 = load<F32>(arg3, 32) != 1.0f;
        word4 = load<F32>(arg3, 28) != 0.0f;
        word3 = load<F32>(arg3, 24) != 0.0f;
        value4 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg3, 36, value4);
    }
    if (value4 & 8u) {
        value16 = load<U64>(arg1, 0);
        store<U32>(frame, 56, 1065353216u);
        store<U64>(frame, 48, value16);
        value7 = load<F32>(arg1, 12);
        value8 = load<F32>(arg1, 8);
        store<F32>(frame, 68, arg2);
        store<F32>((frame + 64u), 0u, (value7 * arg2));
        store<F32>(frame, 60, (value8 * arg2));
        value16 = load<U64>(arg1, 16);
        store<U32>(frame, 80, 1065353216u);
        store<U64>(frame, 72, value16);
        if (value4 & 128u) {
            value4 = recordreaders552(arg3);
            store<U32>(arg3, 36, value4);
        }
        if (!(value4 & 15u)) {
            store<U32>(frame, 32, load<U32>(frame, 80));
            store<U64>(frame, 24, load<U64>(frame, 72));
            store<U64>(frame, 16, (load<U64>((frame + 64u), 0u)));
            store<U64>(frame, 8, load<U64>(frame, 56));
            store<U64>(frame, 0, load<U64>(frame, 48));
            goto done5;
        }
        arg2 = load<F32>(arg3, 8);
        value7 = load<F32>(arg3, 0);
        value8 = load<F32>(arg3, 4);
        value11 = load<F32>(arg3, 20);
        value12 = load<F32>(arg3, 12);
        value13 = load<F32>(arg3, 16);
        value5 = load<F32>(frame, 56);
        value9 = load<F32>(arg3, 32);
        value6 = load<F32>(frame, 48);
        value14 = load<F32>(arg3, 24);
        value10 = load<F32>(frame, 52);
        value15 = load<F32>(arg3, 28);
        store<F32>(frame, 8, ((value5 * value9) + ((value6 * value14) + (value10 * value15))));
        store<F32>(frame, 4, ((value5 * value11) + ((value6 * value12) + (value10 * value13))));
        store<F32>(frame, 0, ((value5 * arg2) + ((value6 * value7) + (value10 * value8))));
        value5 = load<F32>(frame, 68);
        value6 = load<F32>(frame, 60);
        value10 = load<F32>(frame, 64);
        store<F32>(frame, 20, ((value9 * value5) + ((value14 * value6) + (value15 * value10))));
        store<F32>(frame, 16, ((value5 * value11) + ((value6 * value12) + (value10 * value13))));
        store<F32>(frame, 12, ((value5 * arg2) + ((value6 * value7) + (value10 * value8))));
        value5 = load<F32>(frame, 80);
        real1 = value9 * value5;
        value9 = load<F32>(frame, 72);
        value6 = load<F32>(frame, 76);
        store<F32>(frame, 32, (real1 + ((value14 * value9) + (value15 * value6))));
        store<F32>(frame, 28, ((value5 * value11) + ((value9 * value12) + (value6 * value13))));
        store<F32>(frame, 24, ((value5 * arg2) + ((value9 * value7) + (value6 * value8))));
    done5:;
        value17 = F64(load<F32>(frame, 20));
        decimal1 = F64(load<F32>(frame, 8));
        decimal0 = (value17 * value17) / (decimal1 * F64(load<F32>(frame, 32)));
        arg2 = F32(__builtin_sqrt(decimal0));
    }
    clientmem::popframe(frame, 96);
    return arg2;
}

// 原函式 1911
void recordwriters1911(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, real2;
    F32 real3;
    U64 value21 = 0, value22 = 0, value23 = 0, value24 = 0, wide2, wide1;
    U32 word0, word1;
    word0 = arg2;
    if (arg4 == 1.0f) {
        recordwriters716(arg1, arg2, arg3);
        value21 = load<U64>(arg1, 24);
        store<U64>(arg2, 72, value21);
        value22 = value21;
        word1 = 8u;
        goto done2;
    }
    value23 = load<U64>(arg1, 8);
    value21 = load<U64>(arg1, 24);
    value24 = load<U64>(arg1, 16);
    value22 = load<U64>(arg1, 0);
    store<U64>(arg2, 0, value22);
    real2 = __builtin_bit_cast(F32, U32(value21));
    value11 = __builtin_bit_cast(F32, U32(value24));
    value9 = real2 - value11;
    value12 = (value9 * arg4) + value11;
    wide2 = U64(U32(__builtin_bit_cast(U32, value12)));
    real3 = __builtin_bit_cast(F32, (U32((value21 >> (32ull & 63)))));
    value13 = __builtin_bit_cast(F32, (U32((value24 >> (32ull & 63)))));
    value19 = real3 - value13;
    value8 = (value19 * arg4) + value13;
    store<U64>(arg2, 64, (wide2 | (U64(U32(__builtin_bit_cast(U32, value8))) << (32ull & 63))));
    value14 = __builtin_bit_cast(F32, U32(value23));
    value5 = __builtin_bit_cast(F32, U32(value22));
    value4 = value14 - value5;
    value6 = (value4 * arg3) + value5;
    wide2 = U64(U32(__builtin_bit_cast(U32, value6)));
    value15 = __builtin_bit_cast(F32, (U32((value23 >> (32ull & 63)))));
    value16 = __builtin_bit_cast(F32, (U32((value22 >> (32ull & 63)))));
    value7 = value15 - value16;
    value17 = (value7 * arg3) + value16;
    store<U64>(arg2, 8, (wide2 | (U64(U32(__builtin_bit_cast(U32, value17))) << (32ull & 63))));
    value5 = (value4 * arg4) + value5;
    value4 = value11 - value14;
    value10 = (value4 * arg4) + value14;
    value18 = value5 + ((value10 - value5) * arg4);
    value20 = value10 + ((value12 - value10) * arg4);
    value10 = value20 - value18;
    store<F32>(arg2, 40, (value18 + (value10 * arg3)));
    value4 = (value4 * arg3) + value14;
    value6 = value6 + ((value4 - value6) * arg3);
    value12 = (value4 + ((((value9 * arg3) + value11) - value4) * arg3)) - value6;
    store<F32>(arg2, 32, (value6 + (value12 * arg4)));
    value5 = (value7 * arg4) + value16;
    value4 = value13 - value15;
    value7 = (value4 * arg4) + value15;
    value9 = value5 + ((value7 - value5) * arg4);
    value7 = value7 + ((value8 - value7) * arg4);
    value5 = value7 - value9;
    store<F32>(arg2, 44, (value9 + (value5 * arg3)));
    value4 = (value4 * arg3) + value15;
    value8 = value17 + ((value4 - value17) * arg3);
    value4 = (value4 + ((((value19 * arg3) + value13) - value4) * arg3)) - value8;
    store<F32>(arg2, 36, (value8 + (value4 * arg4)));
    wide2 = U64(U32(__builtin_bit_cast(U32, value6)));
    store<U64>(arg2, 16, (wide2 | (U64(U32(__builtin_bit_cast(U32, value8))) << (32ull & 63))));
    wide2 = U64(U32(__builtin_bit_cast(U32, (value18 + (value10 * arg4)))));
    store<U64>(arg2, 48, (wide2 | ((U64(U32(__builtin_bit_cast(U32, (value9 + (value5 * arg4)))))) << (32ull & 63))));
    wide2 = U64(U32(__builtin_bit_cast(U32, (value6 + (value12 * arg3)))));
    store<U64>(arg2, 24, (wide2 | ((U64(U32(__builtin_bit_cast(U32, (value8 + (value4 * arg3)))))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, value20)));
    value22 = wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63));
    word1 = 9u;
done2:;
    store<U64>((word0 + (word1 << 3)), 0u, value21);
    store<U64>(arg2, 56, value22);
}

// 原函式 1912
U32 recordwriters1912(U32 arg1, F32 arg2, U32 arg3) {
    U32 frame = 0;
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    frame = clientmem::pushframe(80);
    value13 = load<F32>(arg1, 0);
    value7 = F64(value13);
    store<F64>(frame, 16, value7);
    value14 = load<F32>(arg1, 4);
    value8 = F64(value14);
    store<F64>(frame, 24, value8);
    value5 = F64(load<F32>(arg1, 8));
    store<F64>(frame, 32, value5);
    value6 = F64(load<F32>(arg1, 12));
    store<F64>(frame, 40, value6);
    value9 = F64(load<F32>(arg1, 16));
    store<F64>(frame, 48, value9);
    value10 = F64(load<F32>(arg1, 20));
    store<F64>(frame, 56, value10);
    value15 = load<F32>(arg1, 24);
    value11 = F64(value15);
    store<F64>(frame, 64, value11);
    value16 = load<F32>(arg1, 28);
    value12 = F64(value16);
    store<F64>(frame, 72, value12);
    store<U64>(frame, 8, 0ull);
    arg1 = mathusers1910((frame + 16u), 0u, F64(arg2), (frame + 8u));
    if (arg1) {
        value4 = load<F64>(frame, 8);
        store<F32>(arg3, 48, value15);
        store<F32>(arg3, 4, value14);
        store<F32>(arg3, 0, value13);
        store<F32>(arg3, 52, value16);
        value12 = (value4 * (value12 - value10)) + value10;
        store<F32>(arg3, 44, F32(value12));
        value11 = (value4 * (value11 - value9)) + value9;
        store<F32>(arg3, 40, F32(value11));
        value8 = (value4 * (value6 - value8)) + value8;
        store<F32>(arg3, 12, F32(value8));
        value7 = (value4 * (value5 - value7)) + value7;
        store<F32>(arg3, 8, F32(value7));
        value6 = (value4 * (value10 - value6)) + value6;
        value10 = (value4 * (value12 - value6)) + value6;
        store<F32>(arg3, 36, F32(value10));
        value5 = (value4 * (value9 - value5)) + value5;
        value9 = (value4 * (value11 - value5)) + value5;
        store<F32>(arg3, 32, F32(value9));
        value6 = (value4 * (value6 - value8)) + value8;
        store<F32>(arg3, 20, F32(value6));
        value5 = (value4 * (value5 - value7)) + value7;
        store<F32>(arg3, 16, F32(value5));
        store<F32>(arg3, 28, (F32(((value4 * (value10 - value6)) + value6))));
        store<F32>(arg3, 24, (F32(((value4 * (value9 - value5)) + value5))));
    }
    clientmem::popframe(frame, 80);
    return arg1;
}

// 原函式 1914
void recordwriters1914(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0;
    frame = clientmem::pushframe(16);
    value5 = arg3 + 256u;
    value6 = arg3 + 300u;
    value7 = arg1 + 16u;
repeat7:;
    value4 = load<U32>(arg1, 4);
    if (!(value4 < load<U32>(arg1, 8))) goto branch8;
    store<U32>(arg1, 4, (value4 + 1u));
    value8 = U32(load<U8>(value4, 0)) - 1u;
    switch (value8) {
        case 0: goto done13;
        case 1: goto done12;
        case 2: goto done9;
        case 3: goto done11;
        default: goto done9;
    }
done13:;
    value4 = load<U32>(arg1, 0);
    if (S32(((value4 - value7) + 16u)) >= 440) goto done6;
    word0 = 2u;
    goto done10;
done12:;
    value4 = load<U32>(arg1, 0);
    if (S32(((value4 - value7) + 24u)) >= 440) goto done5;
    value11 = load<U64>(value4, 16);
    word0 = 3u;
    goto done10;
done11:;
    value4 = load<U32>(arg1, 0);
    if (S32(((value4 - value7) + 32u)) >= 440) goto done4;
    value13 = load<U64>(value4, 24);
    value11 = load<U64>(value4, 16);
    word0 = 4u;
done10:;
    value9 = word0;
    value12 = load<U64>(value4, 8);
    value14 = load<F32>(value4, 4);
    value15 = load<F32>(value4, 0);
    store<U32>(arg1, 0, (value4 + (value9 << 3)));
done9:;
    if (arg2 & 1u) {
        store<F32>(frame, 4, value14);
        store<F32>(frame, 0, value15);
        arg2 = load<U32>(arg3, 304);
        if (!arg2) goto done16;
        word0 = (arg2 + load<U32>(value6, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done16;
        arg2 = load<U32>(arg3, 260);
        if (!arg2) goto done3;
        word0 = (load<U32>(value5, 0) + (arg2 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(frame, 0));
        goto done15;
    done16:;
        store<U32>(arg3, 400, load<U32>(arg3, 260));
        browserhooks395(value5, frame);
        store<U8>(frame, 15, 0u);
        browserhooks380(value6, (frame + 15u));
        if (((U32(load<U8>(arg3, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg3, 404, 0u);
        }
        store<U32>(arg3, 392, 4u);
    done15:;
        store<F32>(arg3, 412, value14);
        store<F32>(arg3, 408, value15);
    }
    if (value10) goto done19;
    if (value15 != load<F32>(arg3, 408)) goto done19;
    if (!(value14 == load<F32>(arg3, 412))) {
    done19:;
        store<F32>(frame, 4, value14);
        store<F32>(frame, 0, value15);
        recordwriters387(arg3);
        browserhooks395(value5, frame);
        store<U8>(frame, 15, 1u);
        browserhooks380(value6, (frame + 15u));
        store<U32>(arg3, 396, (load<U32>(arg3, 396) | 1u));
    }
    value10 = 1u;
    arg2 = 0u;
    switch (value8) {
        case 0: goto done22;
        case 1: goto done21;
        case 2: goto repeat7;
        case 3: goto done20;
        default: goto repeat7;
    }
done22:;
    store<U64>(frame, 0, value12);
    recordwriters387(arg3);
    browserhooks395(value5, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380(value6, (frame + 15u));
    store<U32>(arg3, 396, (load<U32>(arg3, 396) | 1u));
    store<U64>(arg3, 408, value12);
    goto repeat7;
done21:;
    recordwriters387(arg3);
    value4 = browserhooks421(value5, 2u);
    store<U64>(value4, 8, value11);
    store<U64>(value4, 0, value12);
    store<U8>(frame, 0, 2u);
    browserhooks380(value6, frame);
    store<U32>(arg3, 396, (load<U32>(arg3, 396) | 2u));
    store<U64>(arg3, 408, value11);
    goto repeat7;
done20:;
    recordwriters387(arg3);
    value4 = browserhooks421(value5, 3u);
    store<U64>(value4, 16, value13);
    store<U64>(value4, 8, value11);
    store<U64>(value4, 0, value12);
    store<U8>(frame, 0, 4u);
    browserhooks380(value6, frame);
    store<U32>(arg3, 396, (load<U32>(arg3, 396) | 8u));
    store<U64>(arg3, 408, value13);
    goto repeat7;
branch8:;
    clientmem::popframe(frame, 16);
    return;
done6:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 372585u);
    store<U32>(arg1, 4, 518u);
    goto done2;
done5:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 372546u);
    store<U32>(arg1, 4, 523u);
    goto done2;
done4:;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, 372507u);
    store<U32>(arg1, 4, 528u);
    goto done2;
done3:;
    __builtin_trap();
done2:;
    store<U32>(arg1, 0, 380774u);
    recordwriters634(428047u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1915
U32 recordwriters1915(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, real0, real1;
    F32 magnitude;
    U32 value9 = 0, word0, word2;
    U64 wide1;
    value3 = load<F32>(arg1, 12);
    value5 = load<F32>(arg1, 20);
    value7 = value3 - value5;
    value8 = load<F32>(arg1, 4);
    value4 = value8 - value3;
    value9 = U32(value4 < 0.0f);
    if (!U32(U32((value9 ? (-value7) : value7) < 0.0f) ? 0u : U32(value4 != 0.0f))) {
        value2 = value9 ? (-value4) : value4;
        real0 = value2;
        value6 = value5 + (value4 - value3);
        value6 = value9 ? (-value6) : value6;
        real1 = value6;
        if (real0 >= real1) goto done5;
        if (value2 == 0.0f) goto done5;
        if (value6 == 0.0f) goto done5;
        value2 = value2 / value6;
        if (U32(value2 > 0.0f) | U32(value2 < 0.0f)) goto done3;
    done5:;
        magnitude = __builtin_fabsf(value4);
        word2 = magnitude < __builtin_fabsf(value7);
        value3 = word2 ? value8 : value5;
    }
    value2 = load<F32>(arg1, 0);
    store<F32>(arg2, 4, value8);
    store<F32>(arg2, 0, value2);
    value2 = load<F32>(arg1, 8);
    store<F32>(arg2, 12, value3);
    store<F32>(arg2, 8, value2);
    store<F32>(arg2, 16, load<F32>(arg1, 16));
    value9 = 2u;
    word0 = 0u;
    goto done2;
done3:;
    value9 = load<U32>(arg1, 0);
    value4 = load<F32>(arg1, 8);
    arg1 = load<U32>(arg1, 16);
    value7 = value4 + (value2 * (__builtin_bit_cast(F32, arg1) - value4));
    wide1 = U64(U32(__builtin_bit_cast(U32, value7)));
    value6 = value3 + (value2 * (value5 - value3));
    store<U64>(arg2, 24, (wide1 | (U64(U32(__builtin_bit_cast(U32, value6))) << (32ull & 63))));
    store<U64>(arg2, 0, (U64(value9) | (U64(U32(__builtin_bit_cast(U32, value8))) << (32ull & 63))));
    store<U64>(arg2, 32, (U64(arg1) | (U64(U32(__builtin_bit_cast(U32, value5))) << (32ull & 63))));
    value5 = __builtin_bit_cast(F32, value9);
    value4 = (value2 * (value4 - value5)) + value5;
    wide1 = U64(U32(__builtin_bit_cast(U32, value4)));
    value3 = (value2 * (value3 - value8)) + value8;
    store<U64>(arg2, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value3))) << (32ull & 63))));
    value5 = value3 + (value2 * (value6 - value3));
    store<F32>(arg2, 28, value5);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value4 + (value2 * (value7 - value4))))));
    store<U64>(arg2, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value5))) << (32ull & 63))));
    value9 = 1u;
    word0 = 1u;
done2:;
    arg1 = word0;
    store<F32>((arg2 + (value9 << 3)), 4u, value5);
    return arg1;
}

// 原函式 1916
U32 recordwriters1916(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word2, word3;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, real0, real1, real2;
    U64 value23 = 0, value24 = 0, wide1, wide0;
    frame = clientmem::pushframe(160);
    value10 = arg1 + 448u;
    store<U32>(arg1, 4, value10);
    value6 = arg1 + 16u;
    store<U32>(arg1, 0, value6);
    recordwriters698((frame + 72u), arg2, 3u);
    real0 = load<F32>(arg3, 12);
    real1 = load<F32>(frame, 76);
    value5 = load<U8>(frame, 88);
    word3 = value5;
    if (!U32(real0 <= (word3 ? real1 : 0.0f))) {
        real0 = load<F32>(arg3, 4);
        real1 = load<F32>(frame, 84);
        if (!U32(real0 >= (value5 ? real1 : 0.0f))) goto done3;
    }
    value5 = load<U32>(arg1, 4);
    goto done2;
done3:;
    value12 = recordwriters1915(arg2, (frame + 72u));
repeat8:;
    arg2 = (frame + 72u) + (value8 << 4);
    value17 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    value15 = value17 - value14;
    value5 = U32(value15 < 0.0f);
    value19 = load<F32>(arg2, 16);
    value18 = value14 - value19;
    real2 = value18;
    if (!U32(U32((value5 ? (-real2) : value18) < 0.0f) ? 0u : U32(value15 != 0.0f))) {
        value16 = value5 ? (-value15) : value15;
        real0 = value16;
        value20 = value19 + (value15 - value14);
        value20 = value5 ? (-value20) : value20;
        real1 = value20;
        if (real0 >= real1) goto done12;
        if (value16 == 0.0f) goto done12;
        if (value20 == 0.0f) goto done12;
        value16 = value16 / value20;
        real0 = value16;
        if (U32(real0 > 0.0f) | U32(value16 < 0.0f)) goto done10;
    done12:;
        real2 = __builtin_fabsf(value15);
        word2 = real2 < __builtin_fabsf(value18);
        value14 = word2 ? value17 : value19;
    }
    store<F32>(frame, 32, value17);
    store<F32>(frame, 36, (load<F32>(((frame + 72u) + (value8 << 4)), 4u)));
    store<F32>(frame, 44, load<F32>(arg2, 12));
    store<F32>(frame, 40, value14);
    store<F32>(frame, 52, load<F32>(arg2, 20));
    store<F32>(frame, 48, value19);
    word0 = 0u;
    goto done9;
done10:;
    value5 = load<U32>(arg2, 20);
    value15 = (value16 * (value14 - value17)) + value17;
    wide1 = U64(U32(__builtin_bit_cast(U32, value15)));
    value18 = load<F32>(arg2, 12);
    arg2 = load<U32>(arg2, 4);
    value20 = __builtin_bit_cast(F32, arg2);
    value20 = (value16 * (value18 - value20)) + value20;
    store<U64>(frame, 40, (wide1 | (U64(U32(__builtin_bit_cast(U32, value20))) << (32ull & 63))));
    value14 = value14 + (value16 * (value19 - value14));
    wide1 = U64(U32(__builtin_bit_cast(U32, value14)));
    value18 = value18 + (value16 * (__builtin_bit_cast(F32, value5) - value18));
    store<U64>(frame, 56, (wide1 | (U64(U32(__builtin_bit_cast(U32, value18))) << (32ull & 63))));
    store<U64>(frame, 32, (U64(U32(__builtin_bit_cast(U32, value17))) | (U64(arg2) << (32ull & 63))));
    store<U64>(frame, 64, (U64(U32(__builtin_bit_cast(U32, value19))) | (U64(value5) << (32ull & 63))));
    value14 = value15 + (value16 * (value14 - value15));
    store<F32>(frame, 40, value14);
    store<F32>(frame, 56, value14);
    wide1 = U64(U32(__builtin_bit_cast(U32, value14)));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value20 + (value16 * (value18 - value20))))))) << (32ull & 63));
    store<U64>(frame, 48, wide1);
    word0 = 1u;
done9:;
    value13 = word0;
    value9 = 0u;
repeat14:;
    arg2 = (frame + 32u) + (value9 << 4);
    value21 = load<F32>(arg2, 4);
    value22 = load<F32>(arg2, 20);
    value5 = value21 > value22;
    if (value5) {
        store<U64>(frame, 144, load<U64>(arg2, 16));
        value18 = load<F32>(arg2, 12);
        value19 = load<F32>(arg2, 8);
        value23 = load<U64>(arg2, 0);
        store<U64>(frame, 128, value23);
        arg2 = U32((value23 >> (32ull & 63)));
        value14 = __builtin_bit_cast(F32, arg2);
        goto done15;
    }
    store<U64>(frame, 144, load<U64>(arg2, 0));
    value18 = load<F32>(arg2, 12);
    value19 = load<F32>(arg2, 8);
    store<U64>(frame, 128, load<U64>(arg2, 16));
    value14 = load<F32>(frame, 132);
    arg2 = U32(__builtin_bit_cast(U32, value14));
done15:;
    value15 = load<F32>(arg3, 4);
    real1 = value15;
    if (value14 <= real1) goto done17;
    value17 = load<F32>(frame, 148);
    real0 = value17;
    value16 = load<F32>(arg3, 12);
    real1 = value16;
    if (real0 >= real1) goto done17;
    if (!U32(value15 > value17)) {
        value4 = U32(__builtin_bit_cast(U32, value17));
        goto done18;
    }
    value20 = value18 - value17;
    real1 = value20;
    if (!(recordwriters589((value14 + ((value17 - value18) - value18)), (real1 + value20), (value17 - value15), (frame + 152u)))) {
        store<F32>(frame, 148, value15);
        value18 = U32(value15 > value18) ? value15 : value18;
        value4 = U32(__builtin_bit_cast(U32, value15));
        if (!U32(value14 < value15)) goto done20;
        store<F32>(frame, 132, value15);
        arg2 = U32(__builtin_bit_cast(U32, value15));
        value14 = value15;
        goto done20;
    }
    value20 = load<F32>(frame, 144);
    value17 = load<F32>(frame, 152);
    value20 = ((value19 - value20) * value17) + value20;
    value19 = value19 + ((load<F32>(frame, 128) - value19) * value17);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value20 + ((value19 - value20) * value17)))));
    value4 = __builtin_bit_cast(U32, value15);
    store<U64>(frame, 144, (wide1 | (U64(value4) << (32ull & 63))));
    value17 = value18 + (value17 * (__builtin_bit_cast(F32, arg2) - value18));
    value18 = U32(value15 > value17) ? value15 : value17;
done20:;
    value17 = value15;
done18:;
    value7 = value14 > value16;
    word0 = value7;
    if (!word0) goto done24;
    value15 = value18 - value17;
    real1 = value15;
    if (!(recordwriters589((value14 + ((value17 - value18) - value18)), (real1 + value15), (value17 - value16), (frame + 152u)))) {
        if (value16 < value17) {
            store<F32>(frame, 148, value16);
            value4 = U32(__builtin_bit_cast(U32, value16));
            value17 = value16;
        }
        value18 = U32(value16 < value18) ? value16 : value18;
        if (!value7) goto done24;
        store<F32>(frame, 132, value16);
        arg2 = U32(__builtin_bit_cast(U32, value16));
        goto done23;
    }
    value15 = load<F32>(frame, 144);
    value14 = load<F32>(frame, 152);
    value15 = ((value19 - value15) * value14) + value15;
    real1 = value15 + (((value19 + ((load<F32>(frame, 128) - value19) * value14)) - value15) * value14);
    wide1 = U64(U32(__builtin_bit_cast(U32, real1)));
    arg2 = __builtin_bit_cast(U32, value16);
    store<U64>(frame, 128, (wide1 | (U64(arg2) << (32ull & 63))));
    value14 = (value14 * (value18 - value17)) + value17;
    value18 = U32(value14 > value16) ? value16 : value14;
    goto done22;
done24:;
    value16 = value14;
done23:;
    value15 = value19;
done22:;
    value14 = load<F32>(frame, 144);
    real0 = value14;
    value20 = load<F32>(frame, 128);
    real1 = value20;
    if (!U32(real0 > real1)) {
        value11 = U32(__builtin_bit_cast(U32, value20));
        value7 = U32(__builtin_bit_cast(U32, value14));
        goto done27;
    }
    value23 = load<U64>(frame, 144);
    value24 = load<U64>(frame, 128);
    store<U64>(frame, 144, value24);
    store<U64>(frame, 128, value23);
    value5 = U32(!U32(value21 > value22));
    value4 = U32((value24 >> (32ull & 63)));
    value17 = __builtin_bit_cast(F32, value4);
    arg2 = U32((value23 >> (32ull & 63)));
    value16 = __builtin_bit_cast(F32, arg2);
    value7 = U32(value24);
    value14 = __builtin_bit_cast(F32, value7);
    value11 = U32(value23);
    value20 = __builtin_bit_cast(F32, value11);
done27:;
    value19 = load<F32>(arg3, 0);
    real0 = value19;
    if (real0 >= value20) {
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (arg2 + 1u));
        store<U8>(arg2, 0, 1u);
        arg2 = load<U32>(arg1, 0);
        value4 = arg2 + 16u;
        word0 = value4;
        if (S32((word0 - value6)) >= 440) goto done7;
        store<F32>(arg2, 8, value19);
        store<F32>(arg2, 0, value19);
        store<F32>(arg2, 12, (value5 ? value17 : value16));
        store<F32>(arg2, 4, (value5 ? value16 : value17));
        store<U32>(arg1, 0, value4);
        goto done17;
    }
    value21 = load<F32>(arg3, 8);
    real0 = value21;
    if (real0 <= value14) {
        if (load<U8>(arg1, 12)) goto done17;
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (arg2 + 1u));
        store<U8>(arg2, 0, 1u);
        arg2 = load<U32>(arg1, 0);
        value4 = arg2 + 16u;
        word0 = value4;
        if (S32((word0 - value6)) >= 440) goto done7;
        store<F32>(arg2, 8, value21);
        store<F32>(arg2, 0, value21);
        store<F32>(arg2, 12, (value5 ? value17 : value16));
        store<F32>(arg2, 4, (value5 ? value16 : value17));
        store<U32>(arg1, 0, value4);
        goto done17;
    }
    if (value14 < value19) {
        value22 = value15 - value14;
        real1 = value22;
        if (!(recordwriters589((value20 + ((value14 - value15) - value15)), (real1 + value22), (value14 - value19), (frame + 152u)))) goto done36;
        value16 = __builtin_bit_cast(F32, value4);
        value14 = load<F32>(frame, 152);
        value17 = ((value18 - value16) * value14) + value16;
        value18 = value18 + ((__builtin_bit_cast(F32, arg2) - value18) * value14);
        value17 = value17 + ((value18 - value17) * value14);
        wide1 = U64(U32(__builtin_bit_cast(U32, value17))) << (32ull & 63);
        value22 = __builtin_bit_cast(F32, value7);
        value22 = ((value15 - value22) * value14) + value22;
        value15 = value15 + ((__builtin_bit_cast(F32, value11) - value15) * value14);
        store<U64>(frame, 112, (wide1 | (U64(U32(__builtin_bit_cast(U32, (value22 + ((value15 - value22) * value14))))))));
        value4 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (value4 + 1u));
        store<U8>(value4, 0, 1u);
        value4 = load<U32>(arg1, 0);
        value7 = value4 + 16u;
        word0 = value7;
        if (S32((word0 - value6)) >= 440) goto done7;
        store<F32>(value4, 8, value19);
        store<F32>(value4, 0, value19);
        store<F32>(value4, 12, (value5 ? value16 : value17));
        store<F32>(value4, 4, (value5 ? value17 : value16));
        store<U32>(arg1, 0, value7);
        store<F32>(frame, 112, value19);
        value23 = load<U64>(frame, 112);
        store<U64>(frame, 144, value23);
        value15 = U32(value15 < value19) ? value19 : value15;
        value4 = U32((value23 >> (32ull & 63)));
        value7 = U32(value23);
        value14 = __builtin_bit_cast(F32, value7);
    }
    if (!(!U32(value20 > value21))) {
        value16 = value15 - value14;
        real1 = value16;
        if (recordwriters589((value20 + ((value14 - value15) - value15)), (real1 + value16), (value14 - value21), (frame + 152u))) {
            value16 = __builtin_bit_cast(F32, value4);
            value14 = load<F32>(frame, 152);
            value17 = ((value18 - value16) * value14) + value16;
            value19 = __builtin_bit_cast(F32, arg2);
            wide1 = (U64(U32(__builtin_bit_cast(U32, (value17 + (((value18 + ((value19 - value18) * value14)) - value17) * value14)))))) << (32ull & 63);
            value16 = __builtin_bit_cast(F32, value7);
            value16 = ((value15 - value16) * value14) + value16;
            real2 = value16 + (((value15 + ((__builtin_bit_cast(F32, value11) - value15) * value14)) - value16) * value14);
            store<U64>(frame, 112, (wide1 | U64(U32(__builtin_bit_cast(U32, real2)))));
            store<F32>(frame, 112, value21);
            arg2 = load<U32>(arg1, 4);
            store<U32>(arg1, 4, (arg2 + 1u));
            store<U8>(arg2, 0, 2u);
            arg2 = load<U32>(arg1, 0);
            word0 = arg2;
            if (S32(((word0 - value6) + 24u)) >= 440) goto done6;
            value14 = U32(value16 > value21) ? value21 : value16;
            value23 = U64(value7) | (U64(value4) << (32ull & 63));
            if (value5) {
                value24 = load<U64>(frame, 112);
                store<U64>(arg2, 0, value24);
                goto done34;
            done36:;
                arg2 = load<U32>(arg1, 4);
                store<U32>(arg1, 4, (arg2 + 1u));
                store<U8>(arg2, 0, 1u);
                value4 = load<U32>(arg1, 0);
                arg2 = value4 + 16u;
                word0 = arg2;
                if (S32((word0 - value6)) >= 440) goto done7;
                store<F32>(value4, 8, value19);
                store<F32>(value4, 0, value19);
                store<F32>(value4, 12, (value5 ? value17 : value16));
                store<F32>(value4, 4, (value5 ? value16 : value17));
                goto done31;
            }
            store<U64>(arg2, 0, value23);
            value24 = load<U64>(frame, 112);
            value23 = value24;
            wide0 = value23;
        done34:;
            store<U64>(load<U32>(arg1, 0), 16u, value23);
            arg2 = load<U32>(arg1, 0);
            store<F32>(arg2, 8, value14);
            store<F32>(arg2, 12, value17);
            value4 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, (value4 + 24u));
            value14 = load<F32>(arg3, 8);
            arg2 = load<U32>(arg1, 4);
            store<U32>(arg1, 4, (arg2 + 1u));
            store<U8>(arg2, 0, 1u);
            arg2 = value4 + 40u;
            word0 = arg2;
            if (S32((word0 - value6)) >= 440) goto done7;
            store<F32>(value4, 32, value14);
            store<F32>(value4, 24, value14);
            value14 = __builtin_bit_cast(F32, (U32((value24 >> (32ull & 63)))));
            store<F32>(value4, 36, (value5 ? value14 : value19));
            store<F32>(value4, 28, (value5 ? value19 : value14));
            goto done31;
        }
        value14 = load<F32>(arg3, 8);
        store<F32>(frame, 128, (U32(value14 < value20) ? value14 : value20));
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, (arg2 + 1u));
        store<U8>(arg2, 0, 2u);
        arg2 = load<U32>(arg1, 0);
        word0 = arg2;
        if (S32(((word0 - value6) + 24u)) >= 440) goto done6;
        value23 = load<U64>(frame, 128);
        value24 = load<U64>(frame, 144);
        store<U64>(arg2, 0, (value5 ? value23 : value24));
        word0 = load<U32>(arg1, 0);
        store<U64>(word0, 16, (value5 ? value24 : value23));
        arg2 = load<U32>(arg1, 0);
        store<F32>(arg2, 8, (U32(value14 < value15) ? value14 : value15));
        store<F32>(arg2, 12, value18);
        arg2 = load<U32>(arg1, 0) + 24u;
        goto done31;
    }
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (arg2 + 1u));
    store<U8>(arg2, 0, 2u);
    arg2 = load<U32>(arg1, 0);
    word0 = arg2;
    if (S32(((word0 - value6) + 24u)) >= 440) goto done6;
    value23 = load<U64>(frame, 128);
    value24 = load<U64>(frame, 144);
    store<U64>(arg2, 0, (value5 ? value23 : value24));
    word0 = load<U32>(arg1, 0);
    store<U64>(word0, 16, (value5 ? value24 : value23));
    arg2 = load<U32>(arg1, 0);
    store<F32>(arg2, 8, value15);
    store<F32>(arg2, 12, value18);
    arg2 = load<U32>(arg1, 0) + 24u;
done31:;
    store<U32>(arg1, 0, arg2);
done17:;
    value5 = load<U32>(arg1, 4);
    word0 = value5;
    if (!(S32((word0 - value10)) >= 18)) {
        if (!(S32((load<U32>(arg1, 0) - value6)) >= 440)) {
            arg2 = U32(value9 != value13);
            ++value9;
            if (arg2) goto repeat14;
            arg2 = U32(value8 == value12);
            ++value8;
            if (arg2) goto done2;
            goto repeat8;
        }
        store<U32>(frame, 8, 372472u);
        store<U32>(frame, 4, 243u);
        store<U32>(frame, 0, 380774u);
        recordwriters634(428047u, frame);
        __builtin_trap();
    done7:;
        recordwriters1918();
        __builtin_trap();
    done6:;
        arg1 = clientmem::pushframe(16);
        store<U32>(arg1, 8, 372546u);
        store<U32>(arg1, 4, 483u);
        store<U32>(arg1, 0, 380774u);
        recordwriters634(428047u, arg1);
        __builtin_trap();
    }
    store<U32>(frame, 24, 376115u);
    store<U32>(frame, 20, 242u);
    store<U32>(frame, 16, 380774u);
    recordwriters634(428047u, (frame + 16u));
    __builtin_trap();
done2:;
    store<U32>(arg1, 4, value10);
    store<U32>(arg1, 0, value6);
    store<U32>(arg1, 8, value5);
    clientmem::popframe(frame, 160);
    return U32(value5 != value10);
}

// 原函式 1918
void recordwriters1918() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 372585u);
    store<U32>(frame, 4, 474u);
    store<U32>(frame, 0, 380774u);
    recordwriters634(428047u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1919
void recordwriters1919(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5) {
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, real0, real1;
    F32 real2;
    F64 value9 = 0, value10 = 0, value11 = 0;
    U32 frame = 0;
    U64 value13 = 0;
    frame = clientmem::pushframe(32);
    switch (arg2) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done3;
        case 3: goto done4;
        default: goto done2;
    }
done6:;
    if (arg4) {
        value6 = load<F32>(arg1, 12);
        value5 = load<F32>(arg1, 4);
        real1 = load<F32>(arg1, 8);
        value7 = load<F32>(arg1, 0);
        store<F32>(arg4, 0, (((real1 - value7) * arg3) + value7));
        store<F32>(arg4, 4, (value5 + ((value6 - value5) * arg3)));
    }
    if (!arg5) goto done2;
    real1 = load<F32>(arg1, 8);
    value9 = F64((real1 - load<F32>(arg1, 0)));
    real2 = load<F32>(arg1, 12);
    value10 = F64((real2 - load<F32>(arg1, 4)));
    value11 = 1.0 / (__builtin_sqrt(((value9 * value9) + (value10 * value10))));
    arg3 = F32((value11 * value9));
    value5 = F32((value11 * value10));
    value6 = (arg3 - arg3) * value5;
    if (value6 != value6) {
        value5 = 0.0f;
        real0 = 0.0f;
        goto done8;
    }
    arg1 = U32(arg3 == 0.0f) & U32(value5 == 0.0f);
    value5 = arg1 ? 0.0f : value5;
    real0 = arg1 ? 0.0f : arg3;
done8:;
    arg3 = real0;
    store<F32>(arg5, 4, value5);
    store<F32>(arg5, 0, arg3);
    goto done2;
done5:;
    recordwriters1171(arg1, arg3, arg4, arg5);
    if (!arg5) goto done2;
    value9 = F64(load<F32>(arg5, 0));
    value10 = F64(load<F32>(arg5, 4));
    value11 = 1.0 / (__builtin_sqrt(((value9 * value9) + (value10 * value10))));
    arg3 = F32((value11 * value9));
    value5 = F32((value11 * value10));
    value6 = (arg3 - arg3) * value5;
    if (value6 != value6) {
        value5 = 0.0f;
        real0 = 0.0f;
        goto done10;
    }
    arg1 = U32(arg3 == 0.0f) & U32(value5 == 0.0f);
    value5 = arg1 ? 0.0f : value5;
    real0 = arg1 ? 0.0f : arg3;
done10:;
    arg3 = real0;
    store<F32>(arg5, 4, value5);
    store<F32>(arg5, 0, arg3);
    goto done2;
done4:;
    value5 = load<F32>(arg1, 8);
    store<U64>(frame, 0, load<U64>(arg1, 0));
    store<U64>(frame, 8, load<U64>(arg1, 16));
    value13 = load<U64>(arg1, 24);
    value7 = value5 - value5;
    store<F32>(frame, 24, (U32(value5 > 0.0f) ? (U32(value7 == value7) ? value5 : 1.0f) : 1.0f));
    store<U64>(frame, 16, value13);
    recordwriters1170(frame, arg3, arg4, arg5);
    if (!arg5) goto done2;
    value5 = 0.0f;
    value9 = F64(load<F32>(arg5, 0));
    value10 = F64(load<F32>(arg5, 4));
    value11 = 1.0 / (__builtin_sqrt(((value9 * value9) + (value10 * value10))));
    arg3 = F32((value11 * value9));
    value7 = F32((value11 * value10));
    value8 = (arg3 - arg3) * value7;
    if (value8 == value8) {
        arg1 = U32(arg3 == 0.0f) & U32(value7 == 0.0f);
        value5 = arg1 ? 0.0f : value7;
        value6 = arg1 ? 0.0f : arg3;
    }
    store<F32>(arg5, 4, value5);
    store<F32>(arg5, 0, value6);
    goto done2;
done3:;
    recordwriters1401(arg1, arg3, arg4, arg5);
    if (!arg5) goto done2;
    value9 = F64(load<F32>(arg5, 0));
    value10 = F64(load<F32>(arg5, 4));
    value11 = 1.0 / (__builtin_sqrt(((value9 * value9) + (value10 * value10))));
    arg3 = F32((value11 * value9));
    value5 = F32((value11 * value10));
    value6 = (arg3 - arg3) * value5;
    if (value6 != value6) {
        value5 = 0.0f;
        real0 = 0.0f;
        goto done13;
    }
    arg1 = U32(arg3 == 0.0f) & U32(value5 == 0.0f);
    value5 = arg1 ? 0.0f : value5;
    real0 = arg1 ? 0.0f : arg3;
done13:;
    arg3 = real0;
    store<F32>(arg5, 4, value5);
    store<F32>(arg5, 0, arg3);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1921
void recordwriters1921(U32 arg1, U32 arg2) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    actions1756(4612208u, arg1, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 1929
U32 recordwriters1929(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    value10 = 1u;
    switch (U32(S32((arg2 - arg1)) >> (2 & 31))) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done7;
        case 3: goto done6;
        case 4: goto done5;
        case 5: goto done4;
        default: goto done3;
    }
done7:;
    value2 = load<U32>(arg1, 0);
    word0 = load<U32>(value2, 4);
    arg2 = arg2 - 4u;
    value3 = load<U32>(arg2, 0);
    if (S32(word0) >= S32(load<U32>(value3, 4))) goto done2;
    store<U32>(arg1, 0, value3);
    store<U32>(arg2, 0, value2);
    goto done2;
done6:;
    arg2 = arg2 - 4u;
    value3 = load<U32>(arg2, 0);
    value4 = load<U32>(value3, 4);
    value2 = load<U32>(arg1, 0);
    value7 = load<U32>(value2, 4);
    word0 = value7;
    value6 = load<U32>(arg1, 4);
    value5 = load<U32>(value6, 4);
    word1 = value5;
    if (S32(word0) >= S32(word1)) {
        if (S32(value4) <= S32(value5)) goto done2;
        store<U32>(arg1, 4, value3);
        store<U32>(arg2, 0, value6);
        arg2 = load<U32>(arg1, 0);
        word0 = load<U32>(arg2, 4);
        value2 = load<U32>(arg1, 4);
        if (S32(word0) >= S32(load<U32>(value2, 4))) goto done2;
        store<U32>(arg1, 4, arg2);
        store<U32>(arg1, 0, value2);
        goto done2;
    }
    if (S32(value4) > S32(value5)) {
        store<U32>(arg1, 0, value3);
        store<U32>(arg2, 0, value2);
        goto done2;
    }
    store<U32>(arg1, 4, value2);
    store<U32>(arg1, 0, value6);
    value3 = load<U32>(arg2, 0);
    if (S32(value7) >= S32(load<U32>(value3, 4))) goto done2;
    store<U32>(arg1, 4, value3);
    store<U32>(arg2, 0, value2);
    goto done2;
done5:;
    value12 = arg2 - 4u;
    arg2 = arg1 + 8u;
    value6 = arg1 + 4u;
    value5 = load<U32>(arg1, 8);
    value9 = load<U32>(value5, 4);
    value7 = load<U32>(arg1, 0);
    value13 = load<U32>(value7, 4);
    word0 = value13;
    value11 = load<U32>(arg1, 4);
    value14 = load<U32>(value11, 4);
    if (S32(word0) >= S32(value14)) {
        if (S32(value9) > S32(value14)) goto done12;
        value2 = value5;
        goto done10;
    }
    value3 = arg1;
    value4 = arg2;
    value2 = value7;
    if (S32(value9) > S32(value14)) goto done11;
    store<U32>(arg1, 4, value7);
    store<U32>(arg1, 0, value11);
    value3 = value6;
    if (S32(value9) > S32(value13)) goto done11;
    value2 = value5;
    goto done10;
done12:;
    store<U32>(value6, 0, value5);
    store<U32>(arg2, 0, value11);
    value3 = arg1;
    value4 = value6;
    value2 = value11;
    if (S32(value9) <= S32(value13)) goto done10;
done11:;
    store<U32>(value3, 0, value5);
    store<U32>(value4, 0, value7);
done10:;
    word0 = load<U32>(value2, 4);
    value3 = load<U32>(value12, 0);
    if (S32(word0) >= S32(load<U32>(value3, 4))) goto done2;
    store<U32>(arg2, 0, value3);
    store<U32>(value12, 0, value2);
    arg2 = load<U32>(arg2, 0);
    value2 = load<U32>(arg2, 4);
    word0 = value2;
    value3 = load<U32>(value6, 0);
    if (S32(word0) <= S32(load<U32>(value3, 4))) goto done2;
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, arg2);
    word0 = value2;
    value2 = load<U32>(arg1, 0);
    if (S32(word0) <= S32(load<U32>(value2, 4))) goto done2;
    store<U32>(arg1, 4, value2);
    store<U32>(arg1, 0, arg2);
    goto done2;
done4:;
    word0 = recordwriters1410(arg1, (arg1 + 4u), (arg1 + 8u), (arg1 + 12u), (arg2 - 4u));
    goto done2;
done3:;
    value6 = arg1 + 4u;
    value2 = arg1 + 8u;
    value7 = load<U32>(arg1, 8);
    value5 = load<U32>(value7, 4);
    value11 = load<U32>(arg1, 0);
    value9 = load<U32>(value11, 4);
    word0 = value9;
    value12 = load<U32>(arg1, 4);
    value13 = load<U32>(value12, 4);
    if (S32(word0) >= S32(value13)) {
        if (S32(value5) <= S32(value13)) goto done14;
        store<U32>(value6, 0, value7);
        store<U32>(value2, 0, value12);
        value3 = arg1;
        value4 = value6;
        if (S32(value5) > S32(value9)) goto done15;
        goto done14;
    }
    value3 = arg1;
    value4 = value2;
    if (S32(value5) > S32(value13)) goto done15;
    store<U32>(arg1, 4, value11);
    store<U32>(arg1, 0, value12);
    value3 = value6;
    if (S32(value5) <= S32(value9)) goto done14;
done15:;
    store<U32>(value3, 0, value7);
    store<U32>(value4, 0, value11);
done14:;
    value3 = arg1 + 12u;
    if (value3 == arg2) goto done2;
    value5 = 0u;
    do {
        word0 = load<U32>(value2, 0);
        word0 = load<U32>(word0, 4);
        value4 = value3;
        value3 = load<U32>(value4, 0);
        if (S32(word0) < S32(load<U32>(value3, 4))) {
            store<U32>(value4, 0, 0u);
            store<U32>(frame, 8, value3);
            value10 = load<U32>(value2, 0);
            value6 = value4;
            do {
                value3 = value2;
                store<U32>(value3, 0, 0u);
                owners700(value6, value10);
                if (arg1 == value2) {
                    value7 = load<U32>(frame, 8);
                    value3 = arg1;
                    goto done20;
                }
                value6 = value3;
                value2 = value3 - 4u;
                value10 = load<U32>(value2, 0);
                word0 = load<U32>(value10, 4);
                value7 = load<U32>(frame, 8);
                word1 = value7;
            } while (S32(word0) < S32(load<U32>(word1, 4)));
        done20:;
            store<U32>(frame, 8, 0u);
            owners700(value3, value7);
            ++value5;
            word0 = value5;
            if (word0 == 8u) {
                owners700((frame + 8u), 0u);
                value10 = U32((value4 + 4u) == arg2);
                goto done2;
            }
            owners700((frame + 8u), 0u);
        }
        value2 = value4;
        value3 = value2 + 4u;
        word0 = value3;
    } while (word0 != arg2);
    value10 = 1u;
done2:;
    clientmem::popframe(frame, 16);
    return value10;
}

// 原函式 1930
void recordwriters1930(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 value9 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (S32(arg2) < 2) goto done2;
    value9 = (arg2 - 2u) >> 1;
    word0 = value9;
    value4 = arg3 - arg1;
    if (S32(word0) < S32(U32(S32(value4) >> (2 & 31)))) goto done2;
    value4 = S32(value4) >> (1 & 31);
    value6 = value4 | 1u;
    value3 = arg1 + (value6 << 2);
    value4 = value4 + 2u;
    if (S32(arg2) <= S32(value4)) {
        word0 = load<U32>(value3, 0);
        goto done3;
    }
    word0 = value4;
    value5 = load<U32>(value3, 4);
    word2 = load<U32>(value5, 4);
    value8 = load<U32>(value3, 0);
    value4 = S32(word2) < S32(load<U32>(value8, 4));
    value6 = value4 ? word0 : value6;
    value3 = value4 ? (value3 + 4u) : value3;
    word0 = value4 ? value5 : value8;
done3:;
    value5 = word0;
    value4 = load<U32>(arg3, 0);
    word0 = load<U32>(value4, 4);
    if (S32(word0) < S32(load<U32>(value5, 4))) goto done2;
    store<U32>(arg3, 0, 0u);
    store<U32>(frame, 8, value4);
    value5 = load<U32>(value3, 0);
    do {
        value4 = value3;
        store<U32>(value4, 0, 0u);
        owners700(arg3, value5);
        if (S32(value6) > S32(value9)) {
            value8 = load<U32>(frame, 8);
            goto done6;
        }
        arg3 = value6 << 1;
        value6 = arg3 | 1u;
        value3 = arg1 + (value6 << 2);
        arg3 = arg3 + 2u;
        if (S32(arg2) <= S32(arg3)) {
            word0 = load<U32>(value3, 0);
            goto done8;
        }
        word0 = arg3;
        value5 = load<U32>(value3, 4);
        word2 = load<U32>(value5, 4);
        value8 = load<U32>(value3, 0);
        arg3 = S32(word2) < S32(load<U32>(value8, 4));
        value6 = arg3 ? word0 : value6;
        value3 = arg3 ? (value3 + 4u) : value3;
        word0 = arg3 ? value5 : value8;
    done8:;
        value5 = word0;
        arg3 = value4;
        value8 = load<U32>(frame, 8);
        word0 = load<U32>(value8, 4);
    } while (S32(word0) >= S32(load<U32>(value5, 4)));
done6:;
    store<U32>(frame, 8, 0u);
    owners700(value4, value8);
    owners700((frame + 8u), 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1933
U32 recordwriters1933(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1;
    F32 value10 = 0, value11 = 0, value12 = 0, real0;
    switch (U32(S32((arg2 - arg1)) >> (2 & 31))) {
        case 0: goto done3;
        case 1: goto done3;
        case 2: goto done8;
        case 3: goto done7;
        case 4: goto done6;
        case 5: goto done5;
        default: goto done4;
    }
done8:;
    arg2 = arg2 - 4u;
    value2 = load<U32>(arg2, 0);
    real0 = load<F32>(value2, 60);
    value3 = load<U32>(arg1, 0);
    if (!U32(real0 < load<F32>(value3, 60))) goto done3;
    store<U32>(arg1, 0, value2);
    store<U32>(arg2, 0, value3);
    return 1u;
done7:;
    arg2 = arg2 - 4u;
    value3 = load<U32>(arg2, 0);
    value10 = load<F32>(value3, 60);
    value4 = load<U32>(arg1, 4);
    value11 = load<F32>(value4, 60);
    real0 = value11;
    value2 = load<U32>(arg1, 0);
    value12 = load<F32>(value2, 60);
    if (!U32(real0 < value12)) {
        if (!U32(value10 < value11)) goto done3;
        store<U32>(arg1, 4, value3);
        store<U32>(arg2, 0, value4);
        arg2 = load<U32>(arg1, 4);
        real0 = load<F32>(arg2, 60);
        value2 = load<U32>(arg1, 0);
        if (!U32(real0 < load<F32>(value2, 60))) goto done3;
        goto done2;
    }
    if (value10 < value11) {
        store<U32>(arg1, 0, value3);
        store<U32>(arg2, 0, value2);
        return 1u;
    }
    store<U32>(arg1, 4, value2);
    store<U32>(arg1, 0, value4);
    value3 = load<U32>(arg2, 0);
    if (!U32(load<F32>(value3, 60) < value12)) goto done3;
    store<U32>(arg1, 4, value3);
    store<U32>(arg2, 0, value2);
    return 1u;
done6:;
    value9 = arg2 - 4u;
    value4 = arg1 + 8u;
    value5 = arg1 + 4u;
    value6 = load<U32>(arg1, 8);
    value10 = load<F32>(value6, 60);
    value8 = load<U32>(arg1, 4);
    value11 = load<F32>(value8, 60);
    real0 = value11;
    value7 = load<U32>(arg1, 0);
    value12 = load<F32>(value7, 60);
    if (!U32(real0 < value12)) {
        if (value10 < value11) goto done13;
        value2 = value6;
        goto done11;
    }
    value3 = arg1;
    arg2 = value4;
    value2 = value7;
    if (value10 < value11) goto done12;
    store<U32>(arg1, 4, value7);
    store<U32>(arg1, 0, value8);
    value3 = value5;
    if (value10 < value12) goto done12;
    value2 = value6;
    goto done11;
done13:;
    store<U32>(value5, 0, value6);
    store<U32>(value4, 0, value8);
    value3 = arg1;
    arg2 = value5;
    value2 = value8;
    if (!U32(value10 < value12)) goto done11;
done12:;
    store<U32>(value3, 0, value6);
    store<U32>(arg2, 0, value7);
done11:;
    arg2 = load<U32>(value9, 0);
    real0 = load<F32>(arg2, 60);
    if (!U32(real0 < load<F32>(value2, 60))) goto done3;
    store<U32>(value4, 0, arg2);
    store<U32>(value9, 0, value2);
    arg2 = load<U32>(value4, 0);
    value10 = load<F32>(arg2, 60);
    real0 = value10;
    value2 = load<U32>(value5, 0);
    if (!U32(real0 < load<F32>(value2, 60))) goto done3;
    store<U32>(arg1, 8, value2);
    store<U32>(arg1, 4, arg2);
    value2 = load<U32>(arg1, 0);
    if (!U32(value10 < load<F32>(value2, 60))) goto done3;
    goto done2;
done5:;
    word0 = recordwriters1417(arg1, (arg1 + 4u), (arg1 + 8u), (arg1 + 12u), (arg2 - 4u));
    return 1u;
done4:;
    value5 = arg1 + 4u;
    value2 = arg1 + 8u;
    value6 = load<U32>(arg1, 8);
    value10 = load<F32>(value6, 60);
    value7 = load<U32>(arg1, 4);
    value11 = load<F32>(value7, 60);
    real0 = value11;
    value8 = load<U32>(arg1, 0);
    value12 = load<F32>(value8, 60);
    if (!U32(real0 < value12)) {
        if (!U32(value10 < value11)) goto done15;
        store<U32>(value5, 0, value6);
        store<U32>(value2, 0, value7);
        value4 = arg1;
        value3 = value5;
        if (value10 < value12) goto done16;
        goto done15;
    }
    value4 = arg1;
    value3 = value2;
    if (value10 < value11) goto done16;
    store<U32>(arg1, 4, value8);
    store<U32>(arg1, 0, value7);
    value4 = value5;
    if (!U32(value10 < value12)) goto done15;
done16:;
    store<U32>(value4, 0, value6);
    store<U32>(value3, 0, value8);
done15:;
    value3 = arg1 + 12u;
    if (value3 == arg2) goto done3;
    value4 = 0u;
    do {
        value5 = value3;
        value7 = load<U32>(value3, 0);
        value10 = load<F32>(value7, 60);
        real0 = value10;
        value6 = load<U32>(value2, 0);
        if (!U32(real0 < load<F32>(value6, 60))) goto done19;
        do {
            store<U32>(value3, 0, value6);
            value3 = value2;
            if (arg1 == value3) {
                value3 = arg1;
                goto done21;
            }
            value2 = value3 - 4u;
            value6 = load<U32>(value2, 0);
            word1 = value6;
        } while (value10 < load<F32>(word1, 60));
    done21:;
        store<U32>(value3, 0, value7);
        ++value4;
        word0 = value4;
        if (word0 != 8u) goto done19;
        return U32((value5 + 4u) == arg2);
    done19:;
        value2 = value5;
        value3 = value2 + 4u;
        word0 = value3;
    } while (word0 != arg2);
done3:;
    return 1u;
done2:;
    store<U32>(arg1, 4, value2);
    store<U32>(arg1, 0, arg2);
    return 1u;
}

// 原函式 1935
void recordwriters1935(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    if (!load<U8>(5485264u, 0)) {
        value2 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        value3 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 12);
        store<U8>(5485264u, 0, 1u);
        store<U32>(5485260u, 0, 1101004800u);
        store<U32>(5485252u, 0, 1101004800u);
        store<U32>(5485244u, 0, 1101004800u);
        store<F32>(5485236u, 0, value5);
        store<F32>(5485228u, 0, value3);
        store<U64>(5485216u, 0, 1101004800ull);
        store<U64>(5485208u, 0, 1101004800ull);
        store<U64>(5485200u, 0, 1101004800ull);
        store<F32>(5485196u, 0, value5);
        store<F32>(5485188u, 0, value3);
        store<U32>(5485180u, 0, 1101004800u);
        store<U32>(5485172u, 0, 1101004800u);
        store<U32>(5485164u, 0, 1101004800u);
        store<F32>(5485156u, 0, value5);
        store<F32>(5485152u, 0, value4);
        store<F32>(5485148u, 0, value3);
        store<F32>(5485144u, 0, value2);
        store<U32>(5485140u, 0, 1101004800u);
        store<U32>(5485132u, 0, 1101004800u);
        store<U32>(5485124u, 0, 1101004800u);
        value3 = load<F32>(5483688u, 0);
        arg2 = value3 < 0.0f;
        value5 = arg2 ? value4 : value3;
        store<F32>(5485176u, 0, value5);
        value3 = arg2 ? value2 : value3;
        store<F32>(5485168u, 0, value3);
        store<F32>(5485160u, 0, value3);
        value4 = __builtin_wasm_max_f32((value4 - value5), 0.0f);
        store<F32>(5485192u, 0, value4);
        value2 = __builtin_wasm_max_f32((value2 - value3), 0.0f);
        store<F32>(5485184u, 0, value2);
        value4 = __builtin_wasm_max_f32((value4 + -20.0f), 0.0f);
        store<F32>(5485232u, 0, value4);
        value6 = __builtin_wasm_max_f32((value2 + -20.0f), 0.0f);
        store<F32>(5485224u, 0, value6);
        value2 = load<F32>(5484408u, 0);
        arg2 = value2 < 0.0f;
        value4 = arg2 ? value4 : value2;
        store<F32>(5485256u, 0, value4);
        value2 = arg2 ? value6 : value2;
        store<F32>(5485248u, 0, value2);
        store<F32>(5485240u, 0, value2);
        store<F32>(5485136u, 0, (((value5 + 0.0f) + 20.0f) + value4));
        value2 = ((value3 + 0.0f) + 20.0f) + value2;
        store<F32>(5485128u, 0, value2);
        store<F32>(5485120u, 0, value2);
    }
    store<U64>(arg1, 16, load<U64>(5485136u, 0));
    store<U64>(arg1, 8, load<U64>(5485128u, 0));
    store<U64>(arg1, 0, load<U64>(5485120u, 0));
}

// 原函式 1940
void recordwriters1940(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    switch (arg2) {
        case 0: goto done4;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done2;
        default: goto done3;
    }
done4:;
    value3 = U32(load<U8>(arg1, 6)) - 1u;
    goto done2;
done3:;
    value3 = U32(load<U8>(arg1, 6)) >> 1;
done2:;
    store<U8>(arg3, 6, value3);
    arg2 = U32(load<U8>(arg1, 6)) - value3;
    store<U8>(arg1, 6, arg2);
    value9 = arg1 + 8u;
    value4 = load<U8>(arg3, 6);
    if (!value4) goto done5;
    value3 = value9 + ((arg2 & 255u) * 960u);
    value4 = value3 + (value4 * 960u);
    arg2 = arg3 + 8u;
    do {
        store<U16>(arg2, 0, U32(load<U16>(value3, 0)));
        store<U32>((recordwriters367((arg2 + 24u), (value3 + 24u))), 0u, 4428252u);
        store<U16>(arg2, 652, U32(load<U16>(value3, 652)));
        recordwriters432((arg2 + 656u), (value3 + 656u));
        store<U16>(arg2, 936, U32(load<U16>(value3, 936)));
        store<U64>(arg2, 938, load<U64>(value3, 938));
        store<U64>(arg2, 946, load<U64>(value3, 946));
        store<U64>(arg2, 952, load<U64>(value3, 952));
        arg2 = arg2 + 960u;
        value3 = value3 + 960u;
        word0 = value3;
    } while (word0 != value4);
    arg2 = U32(load<U8>(arg1, 6));
    value4 = load<U8>(arg3, 6);
    if (!value4) goto done5;
    value3 = 0u;
    do {
        word0 = indirect510(((value9 + ((arg2 + value3) * 960u)) + 24u));
        ++value3;
        word0 = value3;
    } while (word0 != value4);
    arg2 = U32(load<U8>(arg1, 6));
done5:;
    value10 = arg2 - 1u;
    store<U8>(arg1, 6, value10);
    value4 = load<U32>(arg1, 0);
    arg2 = load<U8>(value4, 6);
    word0 = arg2;
    value5 = load<U8>(arg1, 4);
    word1 = value5;
    if (word0 > word1) {
        value6 = value4 + 8u;
        arg2 = value6 + (arg2 * 960u);
        value3 = arg2 - 960u;
        store<U16>(arg2, 0, U32(load<U16>(value3, 0)));
        store<U32>((recordwriters367((arg2 + 24u), (arg2 - 936u))), 0u, 4428252u);
        store<U16>(arg2, 652, U32(load<U16>(value3, 652)));
        recordwriters432((arg2 + 656u), (arg2 - 304u));
        store<U64>(arg2, 952, load<U64>(value3, 952));
        store<U64>(arg2, 946, load<U64>(value3, 946));
        store<U64>(arg2, 938, load<U64>(value3, 938));
        store<U16>(arg2, 936, U32(load<U16>(value3, 936)));
        arg2 = load<U8>(value4, 6);
        value3 = arg2 - 1u;
        word1 = value3;
        if (value5 < word1) {
            do {
                value7 = value6 + (value3 * 960u);
                value11 = indirect510((value7 + 24u));
                value8 = (arg2 * 960u) + value6;
                arg2 = value8 - 1920u;
                store<U16>(value7, 0, U32(load<U16>(arg2, 0)));
                store<U32>((recordwriters367(value11, (value8 - 1896u))), 0u, 4428252u);
                store<U16>(value7, 652, U32(load<U16>(arg2, 652)));
                recordwriters432((value7 + 656u), (value8 - 1264u));
                store<U16>(value7, 936, U32(load<U16>(arg2, 936)));
                store<U64>(value7, 938, load<U64>(arg2, 938));
                store<U64>(value7, 946, load<U64>(arg2, 946));
                store<U64>(value7, 952, load<U64>(arg2, 952));
                arg2 = value3;
                value3 = arg2 - 1u;
                word0 = value3;
            } while (word0 > value5);
        }
        word0 = indirect510(((value6 + (value5 * 960u)) + 24u));
    }
    arg2 = value4 + (value5 * 960u);
    value3 = value9 + ((value10 & 255u) * 960u);
    store<U16>(arg2, 8, U32(load<U16>(value3, 0)));
    store<U32>((recordwriters367((arg2 + 32u), (value3 + 24u))), 0u, 4428252u);
    store<U16>(arg2, 660, U32(load<U16>(value3, 652)));
    recordwriters432((arg2 + 664u), (value3 + 656u));
    store<U16>(arg2, 944, U32(load<U16>(value3, 936)));
    store<U64>(arg2, 946, load<U64>(value3, 938));
    store<U64>(arg2, 954, load<U64>(value3, 946));
    store<U64>(arg2, 960, load<U64>(value3, 952));
    arg2 = U32(load<U8>(value4, 6)) + 1u;
    store<U8>(value4, 6, arg2);
    if (load<U8>(value4, 7)) goto done11;
    value7 = value5 + 1u;
    word0 = value7;
    arg2 = arg2 & 255u;
    if (word0 >= arg2) goto done11;
    value4 = value4 + 2888u;
    value6 = (arg2 - value5) - 2u;
    value8 = ((value5 ^ 4294967295u) + arg2) & 3u;
    if (!value8) {
        value3 = arg2;
        goto done12;
    }
    value5 = 0u;
    do {
        value3 = arg2 - 1u;
        value10 = load<U32>((value4 + (value3 << 2)), 0u);
        store<U32>((value4 + (arg2 << 2)), 0u, value10);
        store<U8>(value10, 4, arg2);
        arg2 = value3;
        ++value5;
        word0 = value5;
    } while (word0 != value8);
done12:;
    if (value6 < 3u) goto done11;
    do {
        arg2 = value3 - 1u;
        value5 = value4 + (arg2 << 2);
        value6 = load<U32>(value5, 0);
        store<U32>((value4 + (value3 << 2)), 0u, value6);
        store<U8>(value6, 4, value3);
        word0 = value5;
        value5 = value3 - 2u;
        value6 = value4 + (value5 << 2);
        value8 = load<U32>(value6, 0);
        store<U32>(word0, 0, value8);
        store<U8>(value8, 4, arg2);
        word0 = value6;
        arg2 = value3 - 3u;
        value6 = value4 + (arg2 << 2);
        value8 = load<U32>(value6, 0);
        store<U32>(word0, 0, value8);
        store<U8>(value8, 4, value5);
        value3 = value3 - 4u;
        value5 = load<U32>((value4 + (value3 << 2)), 0u);
        store<U32>(value6, 0, value5);
        store<U8>(value5, 4, arg2);
    } while (S32(value3) > S32(value7));
done11:;
    word0 = (value9 + (U32(load<U8>(arg1, 6)) * 960u)) + 24u;
    word0 = indirect510(word0);
    arg2 = load<U32>(arg1, 0);
    value3 = U32(load<U8>(arg1, 4)) + 1u;
    store<U32>(((arg2 + (value3 << 2)) + 2888u), 0u, arg3);
    store<U32>(arg3, 0, arg2);
    store<U8>(arg3, 4, value3);
    if (!load<U8>(arg1, 7)) {
        value5 = arg3 + 2888u;
        value7 = arg1 + 2888u;
        value3 = 0u;
        do {
            arg2 = value3 + 1u;
            word1 = value7 + ((arg2 + U32(load<U8>(arg1, 6))) << 2);
            value4 = load<U32>(word1, 0);
            store<U32>((value5 + (value3 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value3);
            value4 = U32(value3 < U32(load<U8>(arg3, 6)));
            value3 = arg2;
        } while (value4);
    }
}

// 原函式 1943
void recordwriters1943(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, real0, real1, real2;
    F32 real3;
    U32 frame = 0, value18 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(5474616u, 0)) goto done2;
    store<U64>(frame, 16, 9187343241974906880ull);
    store<U64>(frame, 8, 9187343241974906880ull);
    value2 = load<F32>(5474648u, 0);
    real0 = value2;
    if (!U32(real0 >= 0.0f)) goto done3;
    value18 = load<U32>(5474620u, 0);
    if (value18 <= 1u) {
        real2 = load<F32>(arg2, 0);
        real3 = load<F32>(5475300u, 0);
        value3 = load<F32>(5475292u, 0) * 0.5f;
        value3 = real3 + (value3 + (value3 + load<F32>(5475296u, 0)));
        store<F32>(frame, 8, (value2 * (real2 - value3)));
        store<F32>(frame, 16, (value2 * (load<F32>(arg2, 8) - value3)));
    }
    switch (value18) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    real2 = load<F32>(arg2, 4);
    real3 = load<F32>(5475300u, 0);
    value3 = load<F32>(5475292u, 0) * 0.5f;
    value3 = real3 + (value3 + (value3 + load<F32>(5475296u, 0)));
    store<F32>(frame, 12, (value2 * (real2 - value3)));
    store<F32>(frame, 20, (value2 * (load<F32>(arg2, 12) - value3)));
done3:;
    owners1942((frame + 24u), (frame + 8u));
    value6 = load<F32>(frame, 44);
    value4 = load<F32>(frame, 40);
    value11 = load<F32>(frame, 36);
    value12 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 28);
    value8 = load<F32>(frame, 24);
    if (!U32(load<F32>(5474648u, 0) >= 0.0f)) goto done6;
    value18 = load<U32>(5474620u, 0);
    if (value18 <= 1u) {
        real1 = load<F32>(5475300u, 0);
        value2 = load<F32>(5475292u, 0) * 0.5f;
        value2 = real1 + (value2 + (value2 + load<F32>(5475296u, 0)));
        value12 = value12 + value2;
        value8 = value8 + value2;
        value4 = value4 + value2;
    }
    switch (value18) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>(5475300u, 0);
    value2 = load<F32>(5475292u, 0) * 0.5f;
    value2 = real1 + (value2 + (value2 + load<F32>(5475296u, 0)));
    value11 = value11 + value2;
    value6 = value6 + value2;
    value7 = value7 + value2;
done6:;
    value9 = load<F32>(arg2, 0);
    value3 = 0.0f;
    do {
        value13 = value9;
        value9 = value3;
        real0 = value9;
        value3 = value13;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg2, 4);
    do {
        value14 = value3;
        value3 = value5;
        real0 = value3;
        value5 = value14;
        real1 = value5;
    } while (real0 > real1);
    value5 = load<F32>(arg2, 8);
    value2 = 0.0f;
    do {
        value15 = value5;
        value5 = value2;
        real0 = value5;
        value2 = value15;
        real1 = value2;
    } while (real0 > real1);
    value2 = load<F32>(arg2, 12);
    do {
        value16 = value2;
        value2 = value10;
        real0 = value2;
        value10 = value16;
        real1 = value10;
    } while (real0 > real1);
    store<F32>(5474612u, 0, value6);
    store<F32>(5474608u, 0, value4);
    store<F32>(5474604u, 0, value11);
    store<F32>(5474600u, 0, value12);
    store<F32>(5474596u, 0, value7);
    store<F32>(5474592u, 0, value8);
    store<U64>(5474576u, 0, 0ull);
    store<F32>(5474588u, 0, (U32(value2 > value6) ? value2 : (U32(value6 > value10) ? value10 : value6)));
    store<F32>(5474584u, 0, (U32(value4 < value5) ? value5 : (U32(value4 > value15) ? value15 : value4)));
    store<F32>(5474572u, 0, (U32(value3 > value7) ? value3 : (U32(value7 > value14) ? value14 : value7)));
    store<F32>(5474568u, 0, (U32(value8 < value9) ? value9 : (U32(value8 > value13) ? value13 : value8)));
    if (load<U8>(5474616u, 0)) goto done2;
    store<U8>(5474616u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5474584u, 0));
    store<U64>(arg1, 8, load<U64>(5474576u, 0));
    store<U64>(arg1, 0, load<U64>(5474568u, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 1945
void recordwriters1945(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    value3 = load<U8>(arg3, 6);
    if (S32(arg2) <= S32(value3)) {
        value5 = arg3 + 8u;
        value4 = value5 + (value3 * 960u);
        value3 = value5 + ((value3 - arg2) * 960u);
        value6 = value3 + (arg2 * 960u);
        do {
            store<U16>(value4, 0, U32(load<U16>(value3, 0)));
            store<U32>((recordwriters367((value4 + 24u), (value3 + 24u))), 0u, 4428252u);
            store<U16>(value4, 652, U32(load<U16>(value3, 652)));
            recordwriters432((value4 + 656u), (value3 + 656u));
            store<U16>(value4, 936, U32(load<U16>(value3, 936)));
            store<U64>(value4, 938, load<U64>(value3, 938));
            store<U64>(value4, 946, load<U64>(value3, 946));
            store<U64>(value4, 952, load<U64>(value3, 952));
            value4 = value4 + 960u;
            value3 = value3 + 960u;
            word0 = value3;
        } while (word0 != value6);
        value3 = load<U8>(arg3, 6);
        if (S32(value3) <= S32(arg2)) goto done5;
        value4 = value3 + (arg2 ^ 4294967295u);
        word0 = value4;
        if (S32(word0) < 0) goto done5;
        value4 = value5 + (value4 * 960u);
        value3 = ((value3 * 960u) + value5) - 960u;
        do {
            value6 = indirect510((value3 + 24u));
            store<U16>(value3, 0, U32(load<U16>(value4, 0)));
            store<U32>((recordwriters367(value6, (value4 + 24u))), 0u, 4428252u);
            store<U16>(value3, 652, U32(load<U16>(value4, 652)));
            recordwriters432((value3 + 656u), (value4 + 656u));
            store<U16>(value3, 936, U32(load<U16>(value4, 936)));
            store<U64>(value3, 938, load<U64>(value4, 938));
            store<U64>(value3, 946, load<U64>(value4, 946));
            store<U64>(value3, 952, load<U64>(value4, 952));
            value3 = value3 - 960u;
            value4 = value4 - 960u;
            word0 = value4;
        } while (word0 >= value5);
    done5:;
        value6 = U32(load<U8>(arg1, 4));
        value3 = load<U32>(arg1, 0);
        value10 = arg2 - 1u;
        value7 = value5 + (value10 * 960u);
        value4 = indirect510((value7 + 24u));
        value3 = value3 + (value6 * 960u);
        store<U16>(value7, 0, U32(load<U16>(value3, 8)));
        store<U32>((recordwriters367(value4, (value3 + 32u))), 0u, 4428252u);
        store<U16>(value7, 652, U32(load<U16>(value3, 660)));
        recordwriters432((value7 + 656u), (value3 + 664u));
        store<U16>(value7, 936, U32(load<U16>(value3, 944)));
        store<U64>(value7, 952, load<U64>(value3, 960));
        store<U64>(value7, 946, load<U64>(value3, 954));
        store<U64>(value7, 938, load<U64>(value3, 946));
        if (!value10) goto done2;
        value3 = arg1 + 8u;
        value4 = load<U8>(arg1, 6);
        value6 = value3 + (value4 * 960u);
        value4 = value3 + ((value4 - value10) * 960u);
        do {
            value3 = indirect510((value5 + 24u));
            store<U16>(value5, 0, U32(load<U16>(value4, 0)));
            store<U32>((recordwriters367(value3, (value4 + 24u))), 0u, 4428252u);
            store<U16>(value5, 652, U32(load<U16>(value4, 652)));
            recordwriters432((value5 + 656u), (value4 + 656u));
            store<U16>(value5, 936, U32(load<U16>(value4, 936)));
            store<U64>(value5, 938, load<U64>(value4, 938));
            store<U64>(value5, 946, load<U64>(value4, 946));
            store<U64>(value5, 952, load<U64>(value4, 952));
            value5 = value5 + 960u;
            value4 = value4 + 960u;
            word0 = value4;
        } while (word0 != value6);
        goto done2;
    }
    value4 = arg3 + 8u;
    if (value3) {
        value6 = value4 + (value3 * 960u);
        value3 = value4 + (arg2 * 960u);
        value5 = value4;
        do {
            store<U16>(value3, 0, U32(load<U16>(value5, 0)));
            store<U32>((recordwriters367((value3 + 24u), (value5 + 24u))), 0u, 4428252u);
            store<U16>(value3, 652, U32(load<U16>(value5, 652)));
            recordwriters432((value3 + 656u), (value5 + 656u));
            store<U16>(value3, 936, U32(load<U16>(value5, 936)));
            store<U64>(value3, 938, load<U64>(value5, 938));
            store<U64>(value3, 946, load<U64>(value5, 946));
            store<U64>(value3, 952, load<U64>(value5, 952));
            value3 = value3 + 960u;
            value5 = value5 + 960u;
            word0 = value5;
        } while (word0 != value6);
    }
    value10 = arg2 - 1u;
    value3 = value4 + (value10 * 960u);
    word1 = load<U32>(arg1, 0);
    value5 = word1 + (U32(load<U8>(arg1, 4)) * 960u);
    store<U16>(value3, 0, U32(load<U16>(value5, 8)));
    store<U32>((recordwriters367((value3 + 24u), (value5 + 32u))), 0u, 4428252u);
    store<U16>(value3, 652, U32(load<U16>(value5, 660)));
    recordwriters432((value3 + 656u), (value5 + 664u));
    store<U16>(value3, 936, U32(load<U16>(value5, 944)));
    store<U64>(value3, 952, load<U64>(value5, 960));
    store<U64>(value3, 946, load<U64>(value5, 954));
    store<U64>(value3, 938, load<U64>(value5, 946));
    value5 = load<U8>(arg1, 6);
    value7 = load<U8>(arg3, 6);
    value9 = (value7 ^ 4294967295u) + arg2;
    value3 = value5 - value9;
    value11 = arg1 + 8u;
    if (value9) {
        value3 = value11 + (value3 * 960u);
        value6 = value3 + (value9 * 960u);
        value5 = value4 + (value7 * 960u);
        do {
            store<U16>(value5, 0, U32(load<U16>(value3, 0)));
            store<U32>((recordwriters367((value5 + 24u), (value3 + 24u))), 0u, 4428252u);
            store<U16>(value5, 652, U32(load<U16>(value3, 652)));
            recordwriters432((value5 + 656u), (value3 + 656u));
            store<U16>(value5, 936, U32(load<U16>(value3, 936)));
            store<U64>(value5, 938, load<U64>(value3, 938));
            store<U64>(value5, 946, load<U64>(value3, 946));
            store<U64>(value5, 952, load<U64>(value3, 952));
            value5 = value5 + 960u;
            value3 = value3 + 960u;
            word0 = value3;
        } while (word0 != value6);
        value5 = load<U8>(arg1, 6);
        value3 = value5 - value9;
    }
    if (!value7) goto done2;
    value6 = value11 + (value3 * 960u);
    value3 = value11 + ((value5 - value10) * 960u);
    do {
        value5 = indirect510((value4 + 24u));
        store<U16>(value4, 0, U32(load<U16>(value3, 0)));
        store<U32>((recordwriters367(value5, (value3 + 24u))), 0u, 4428252u);
        store<U16>(value4, 652, U32(load<U16>(value3, 652)));
        recordwriters432((value4 + 656u), (value3 + 656u));
        store<U16>(value4, 936, U32(load<U16>(value3, 936)));
        store<U64>(value4, 938, load<U64>(value3, 938));
        store<U64>(value4, 946, load<U64>(value3, 946));
        store<U64>(value4, 952, load<U64>(value3, 952));
        value4 = value4 + 960u;
        value3 = value3 + 960u;
        word0 = value3;
    } while (word0 != value6);
done2:;
    value4 = U32(load<U8>(arg1, 6));
    word0 = load<U32>(arg1, 0);
    value6 = word0 + (U32(load<U8>(arg1, 4)) * 960u);
    value5 = indirect510((value6 + 32u));
    value3 = arg1 + 8u;
    value4 = value3 + ((value4 - arg2) * 960u);
    store<U16>(value6, 8, U32(load<U16>(value4, 0)));
    store<U32>((recordwriters367(value5, (value4 + 24u))), 0u, 4428252u);
    store<U16>(value6, 660, U32(load<U16>(value4, 652)));
    recordwriters432((value6 + 664u), (value4 + 656u));
    store<U16>(value6, 944, U32(load<U16>(value4, 936)));
    store<U64>(value6, 960, load<U64>(value4, 952));
    store<U64>(value6, 954, load<U64>(value4, 946));
    store<U64>(value6, 946, load<U64>(value4, 938));
    value5 = U32(load<U8>(arg1, 6)) - arg2;
    value4 = 0u;
    do {
        word0 = indirect510(((value3 + ((value4 + value5) * 960u)) + 24u));
        ++value4;
        word0 = value4;
    } while (word0 != arg2);
    if (load<U8>(arg1, 7)) goto done14;
    value8 = arg3 + 2888u;
    value5 = load<U8>(arg3, 6);
    if (value5 & 1u) {
        word0 = value5;
        goto done15;
    }
    value4 = arg2 + value5;
    value3 = load<U32>((value8 + (value5 << 2)), 0u);
    store<U32>((value8 + (value4 << 2)), 0u, value3);
    store<U32>(value3, 0, arg3);
    store<U8>(value3, 4, value4);
    word0 = value5 - 1u;
done15:;
    value3 = word0;
    if (value5) {
        do {
            value5 = arg2 + value3;
            value4 = load<U32>((value8 + (value3 << 2)), 0u);
            store<U32>((value8 + (value5 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value5);
            value6 = value3 - 1u;
            value5 = value6 + arg2;
            value4 = load<U32>((value8 + (value6 << 2)), 0u);
            store<U32>((value8 + (value5 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value5);
            value3 = value3 - 2u;
        } while (value6);
    }
    value3 = 1u;
    value9 = arg1 + 2888u;
    if (arg2 != 1u) {
        value10 = arg2 & 1u;
        value6 = arg2 & 4294967294u;
        value11 = 0u;
        do {
            value4 = value3 - 1u;
            value5 = value3 - arg2;
            word1 = value9 + ((value5 + U32(load<U8>(arg1, 6))) << 2);
            value7 = load<U32>(word1, 0);
            store<U32>((value8 + (value4 << 2)), 0u, value7);
            store<U32>(value7, 0, arg3);
            store<U8>(value7, 4, value4);
            word1 = ((value5 + U32(load<U8>(arg1, 6))) << 2) + value9;
            value5 = load<U32>(word1, 4);
            store<U32>((value8 + (value3 << 2)), 0u, value5);
            store<U32>(value5, 0, arg3);
            store<U8>(value5, 4, value3);
            value3 = value3 + 2u;
            value11 = value11 + 2u;
            word0 = value11;
        } while (word0 != value6);
        if (!value10) goto done14;
    }
    value5 = value3 - 1u;
    word1 = value9 + ((U32(load<U8>(arg1, 6)) + (value3 - arg2)) << 2);
    value4 = load<U32>(word1, 0);
    store<U32>((value8 + (value5 << 2)), 0u, value4);
    store<U32>(value4, 0, arg3);
    store<U8>(value4, 4, value5);
done14:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) - arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) + arg2));
}

// 原函式 1946
void recordwriters1946(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    value3 = arg1 + 8u;
    value4 = value3 + (U32(load<U8>(arg1, 6)) * 960u);
    word1 = load<U32>(arg1, 0);
    value5 = word1 + (U32(load<U8>(arg1, 4)) * 960u);
    store<U16>(value4, 0, U32(load<U16>(value5, 8)));
    store<U32>((recordwriters367((value4 + 24u), (value5 + 32u))), 0u, 4428252u);
    store<U16>(value4, 652, U32(load<U16>(value5, 660)));
    recordwriters432((value4 + 656u), (value5 + 664u));
    store<U16>(value4, 936, U32(load<U16>(value5, 944)));
    store<U64>(value4, 938, load<U64>(value5, 946));
    store<U64>(value4, 946, load<U64>(value5, 954));
    store<U64>(value4, 952, load<U64>(value5, 960));
    value5 = arg3 + 8u;
    value7 = arg2 - 1u;
    value6 = value5 + (value7 * 960u);
    if (value7) {
        value3 = ((U32(load<U8>(arg1, 6)) * 960u) + value3) + 960u;
        value4 = value5;
        do {
            store<U16>(value3, 0, U32(load<U16>(value4, 0)));
            store<U32>((recordwriters367((value3 + 24u), (value4 + 24u))), 0u, 4428252u);
            store<U16>(value3, 652, U32(load<U16>(value4, 652)));
            recordwriters432((value3 + 656u), (value4 + 656u));
            store<U16>(value3, 936, U32(load<U16>(value4, 936)));
            store<U64>(value3, 938, load<U64>(value4, 938));
            store<U64>(value3, 946, load<U64>(value4, 946));
            store<U64>(value3, 952, load<U64>(value4, 952));
            value3 = value3 + 960u;
            value4 = value4 + 960u;
            word0 = value4;
        } while (word0 != value6);
    }
    word0 = load<U32>(arg1, 0);
    value4 = word0 + (U32(load<U8>(arg1, 4)) * 960u);
    value3 = indirect510((value4 + 32u));
    store<U16>(value4, 8, U32(load<U16>(value6, 0)));
    store<U32>((recordwriters367(value3, (value6 + 24u))), 0u, 4428252u);
    store<U16>(value4, 660, U32(load<U16>(value6, 652)));
    recordwriters432((value4 + 664u), (value6 + 656u));
    store<U16>(value4, 944, U32(load<U16>(value6, 936)));
    store<U64>(value4, 960, load<U64>(value6, 952));
    store<U64>(value4, 954, load<U64>(value6, 946));
    store<U64>(value4, 946, load<U64>(value6, 938));
    value4 = load<U8>(arg3, 6);
    word0 = value4;
    value3 = arg2;
    word1 = value3;
    if (word0 != word1) {
        value6 = value5 + (value4 * 960u);
        value3 = value5 + (arg2 * 960u);
        value4 = value5;
        do {
            value8 = indirect510((value4 + 24u));
            store<U16>(value4, 0, U32(load<U16>(value3, 0)));
            store<U32>((recordwriters367(value8, (value3 + 24u))), 0u, 4428252u);
            store<U16>(value4, 652, U32(load<U16>(value3, 652)));
            recordwriters432((value4 + 656u), (value3 + 656u));
            store<U16>(value4, 936, U32(load<U16>(value3, 936)));
            store<U64>(value4, 938, load<U64>(value3, 938));
            store<U64>(value4, 946, load<U64>(value3, 946));
            store<U64>(value4, 952, load<U64>(value3, 952));
            value4 = value4 + 960u;
            value3 = value3 + 960u;
            word0 = value3;
        } while (word0 != value6);
        word0 = load<U8>(arg3, 6);
        goto done4;
    }
    word0 = value3;
done4:;
    value4 = word0 - arg2;
    value3 = 0u;
    do {
        word0 = indirect510(((value5 + ((value3 + value4) * 960u)) + 24u));
        ++value3;
        word0 = value3;
    } while (word0 != arg2);
    if (load<U8>(arg1, 7)) goto done7;
    value5 = arg1 + 2888u;
    value4 = arg3 + 2888u;
    if (!value7) {
        value3 = 0u;
        goto done9;
    }
    value7 = arg2 & 1u;
    value8 = arg2 & 4294967294u;
    value3 = 0u;
    do {
        value10 = value3 | 1u;
        value9 = value10 + U32(load<U8>(arg1, 6));
        value6 = load<U32>((value4 + (value3 << 2)), 0u);
        store<U32>((value5 + (value9 << 2)), 0u, value6);
        store<U32>(value6, 0, arg1);
        store<U8>(value6, 4, value9);
        value3 = value3 + 2u;
        value9 = value3 + U32(load<U8>(arg1, 6));
        value6 = load<U32>((value4 + (value10 << 2)), 0u);
        store<U32>((value5 + (value9 << 2)), 0u, value6);
        store<U32>(value6, 0, arg1);
        store<U8>(value6, 4, value9);
    } while (value3 != value8);
    if (value7) {
    done9:;
        value6 = (value3 + U32(load<U8>(arg1, 6))) + 1u;
        word0 = value5 + (value6 << 2);
        value5 = load<U32>((value4 + (value3 << 2)), 0u);
        store<U32>(word0, 0, value5);
        store<U32>(value5, 0, arg1);
        store<U8>(value5, 4, value6);
    }
    if (S32(U32(load<U8>(arg3, 6))) < S32(arg2)) goto done7;
    value3 = 0u;
    do {
        value5 = load<U32>((value4 + ((arg2 + value3) << 2)), 0u);
        store<U32>((value4 + (value3 << 2)), 0u, value5);
        store<U32>(value5, 0, arg3);
        store<U8>(value5, 4, value3);
        value5 = U32(S32(value3) < S32((U32(load<U8>(arg3, 6)) - arg2)));
        ++value3;
    } while (value5);
done7:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) + arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) - arg2));
}

// 原函式 1949
void recordwriters1949(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0;
    U64 value25 = 0, value26 = 0, value27 = 0;
    frame = clientmem::pushframe(4576);
    store<U32>(frame, 0, 443412u);
    owners424((frame | 4u));
    store<U32>(frame, 439, 0u);
    store<U32>(frame, 576, 0u);
    store<U32>(frame, 520, 0u);
    store<U32>(frame, 464, 0u);
    store<U8>(frame, 660, 1u);
    store<U32>(frame, 656, 4294967295u);
    store<U8>(frame, 652, 0u);
    store<U8>(frame, 648, 0u);
    store<U8>(frame, 644, 0u);
    store<U64>(frame, 636, 3212836864ull);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 624, 0u);
    store<U64>(frame, 568, 0ull);
    store<U64>(frame, 512, 0ull);
    store<U64>(frame, 456, 0ull);
    store<U32>(frame, 448, 4294967295u);
    store<U8>(frame, 445, 0u);
    store<U16>(frame, 443, 257u);
    store<U16>(frame, 632, 257u);
    store<U16>(frame, 628, 256u);
    store<U32>(frame, 0, 4428252u);
    value5 = frame + 664u;
    store<U32>(value5, 0, 5989544u);
    store<U32>(frame, 672, 0u);
    value3 = load<U32>(5989552u, 0);
    store<U32>(frame, 668, value3);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value5);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    store<U32>(5989552u, 0, value5);
    store<U8>(frame, 692, 0u);
    store<U8>(frame, 684, 0u);
    store<U8>(frame, 680, 0u);
    store<U8>(frame, 676, 0u);
    store<U8>(frame, 752, 0u);
    store<U8>(frame, 744, 0u);
    store<U8>(frame, 740, 0u);
    store<U8>(frame, 736, 0u);
    store<U32>(frame, 732, 0u);
    store<U64>(frame, 724, 4294967296ull);
    store<U64>(frame, 716, 4719772410523796111ull);
    store<U16>(frame, 712, 0u);
    store<U32>(frame, 708, 16777215u);
    store<U8>(frame, 696, 0u);
    store<U16>(frame, 756, 30770u);
    store<U8>(frame, 788, 0u);
    store<U8>(frame, 792, 0u);
    store<U8>(frame, 796, 0u);
    store<U8>(frame, 804, 0u);
    store<U32>(frame, 768, 16777215u);
    store<U16>(frame, 772, 0u);
    store<U64>(frame, 776, 4719772410523796111ull);
    store<U32>(frame, 784, 0u);
    store<U8>(frame, 707, 0u);
    store<U8>(frame, 767, 2u);
    store<U8>(frame, 758, 0u);
    store<U8>(frame, 819, 0u);
    store<U8>(frame, 872, 0u);
    store<U32>(frame, 868, 0u);
    store<U64>(frame, 828, 4719772410523796111ull);
    store<U16>(frame, 824, 0u);
    store<U32>(frame, 820, 16777215u);
    store<U8>(frame, 808, 0u);
    store<U64>(frame, 848, 0ull);
    store<U64>(frame, 856, 0ull);
    store<U8>(frame, 864, 0u);
    store<U64>(frame, 876, 0ull);
    store<U64>(frame, 884, 0ull);
    store<U64>(frame, 892, 0ull);
    store<U64>(frame, 897, 0ull);
    store<U64>(frame, 836, 0ull);
    store<U16>(frame, 844, 0u);
    if (U32(load<U8>(frame, 640)) == (arg2 & 255u)) {
        if (U32(load<U8>(frame, 641)) == ((arg2 & 65280u) >> 8)) goto done4;
    }
    store<U8>(frame, 660, 1u);
    store<U16>(frame, 640, arg2);
    store<U32>(frame, 636, 3212836864u);
done4:;
    store<U8>(frame, 660, 1u);
    store<U32>(frame, 636, 1112014848u);
    if (arg2 & 255u) {
        store<U32>(frame, 780, 1096111445u);
    }
    value3 = recordwriters367((frame + 3656u), frame);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 628)));
    store<U64>(value3, 632, load<U64>(frame, 632));
    store<U64>(value3, 640, load<U64>(frame, 640));
    store<U64>(value3, 648, load<U64>(frame, 648));
    store<U32>(value3, 656, load<U32>(frame, 656));
    store<U8>(value3, 660, U32(load<U8>(frame, 660)));
    value8 = value3 + 664u;
    value7 = load<U32>(frame, 664);
    store<U32>(value8, 0, value7);
    value6 = load<U32>(frame, 672);
    store<U32>(value3, 672, value6);
    value4 = load<U32>(frame, 668);
    store<U32>(value3, 668, value4);
    if (value6) {
        store<U32>(value6, 4, value8);
        value4 = load<U32>(value3, 668);
    }
    if (value4) {
        store<U32>(value4, 8, value8);
    }
    if (!value7) goto done9;
    if (value5 == load<U32>(value7, 4)) {
        store<U32>(value7, 4, value8);
    }
    if (load<U32>(value7, 8) != value5) goto done9;
    store<U32>(value7, 8, value8);
done9:;
    store<U32>(frame, 672, 0u);
    store<U64>(frame, 664, 0ull);
    store<U8>(value3, 692, U32(load<U8>(frame, 692)));
    store<U64>(value3, 684, load<U64>(frame, 684));
    store<U64>(value3, 676, load<U64>(frame, 676));
    store<U32>(value3, 704, load<U32>(frame, 704));
    store<U64>(value3, 696, load<U64>(frame, 696));
    store<U64>(frame, 696, 0ull);
    store<U32>(frame, 704, 0u);
    store<U64>(value3, 716, load<U64>(frame, 716));
    store<U64>(value3, 708, load<U64>(frame, 708));
    store<U32>(value3, 732, load<U32>(frame, 732));
    store<U64>(value3, 724, load<U64>(frame, 724));
    store<U8>(value3, 752, U32(load<U8>(frame, 752)));
    store<U64>(value3, 744, load<U64>(frame, 744));
    store<U64>(value3, 736, load<U64>(frame, 736));
    store<U32>(value3, 764, load<U32>(frame, 764));
    store<U64>(value3, 756, load<U64>(frame, 756));
    store<U64>(frame, 756, 0ull);
    store<U32>(frame, 764, 0u);
    store<U64>(value3, 776, load<U64>(frame, 776));
    store<U64>(value3, 768, load<U64>(frame, 768));
    store<F32>(value3, 784, load<F32>(frame, 784));
    store<U8>(value3, 804, U32(load<U8>(frame, 804)));
    store<U64>(value3, 796, load<U64>(frame, 796));
    store<U64>(value3, 788, load<U64>(frame, 788));
    store<U32>(value3, 816, load<U32>(frame, 816));
    store<U64>(value3, 808, load<U64>(frame, 808));
    store<U64>(frame, 808, 0ull);
    store<U32>(frame, 816, 0u);
    store<U64>(value3, 828, load<U64>(frame, 828));
    store<U64>(value3, 820, load<U64>(frame, 820));
    store<F32>(value3, 836, load<F32>(frame, 836));
    value5 = load<U32>(frame, 840);
    store<U32>(frame, 840, 0u);
    store<U32>(value3, 840, value5);
    store<U64>(value3, 844, load<U64>(frame, 844));
    store<U64>(value3, 852, load<U64>(frame, 852));
    store<U64>(value3, 860, load<U64>(frame, 860));
    store<U64>(value3, 865, load<U64>(frame, 865));
    store<U32>(value3, 876, load<U32>(frame, 876));
    store<U32>(value3, 880, load<U32>(frame, 880));
    store<U32>(value3, 884, load<U32>(frame, 884));
    store<U32>(frame, 884, 0u);
    store<U64>(frame, 876, 0ull);
    store<U16>(value3, 904, U32(load<U16>(frame, 904)));
    store<U64>(value3, 896, load<U64>(frame, 896));
    store<U64>(value3, 888, load<U64>(frame, 888));
    value5 = recordwriters367((frame + 912u), value3);
    store<U32>(value5, 0, 4428252u);
    store<U16>(value5, 628, U32(load<U16>(value3, 628)));
    store<U64>(value5, 632, load<U64>(value3, 632));
    store<U64>(value5, 640, load<U64>(value3, 640));
    store<U64>(value5, 648, load<U64>(value3, 648));
    store<U32>(value5, 656, load<U32>(value3, 656));
    store<U8>(value5, 660, U32(load<U8>(value3, 660)));
    value7 = value5 + 664u;
    value6 = load<U32>(value3, 664);
    store<U32>(value7, 0, value6);
    value9 = load<U32>(value3, 672);
    store<U32>(value5, 672, value9);
    value4 = load<U32>(value3, 668);
    store<U32>(value5, 668, value4);
    if (value9) {
        store<U32>(value9, 4, value7);
        value4 = load<U32>(value5, 668);
    }
    if (value4) {
        store<U32>(value4, 8, value7);
    }
    if (!value6) goto done13;
    if (value8 == load<U32>(value6, 4)) {
        store<U32>(value6, 4, value7);
    }
    if (load<U32>(value6, 8) != value8) goto done13;
    store<U32>(value6, 8, value7);
done13:;
    store<U32>(value3, 672, 0u);
    store<U64>(value3, 664, 0ull);
    store<U8>(value5, 692, U32(load<U8>(value3, 692)));
    store<U64>(value5, 684, load<U64>(value3, 684));
    store<U64>(value5, 676, load<U64>(value3, 676));
    store<U32>(value5, 704, load<U32>(value3, 704));
    store<U64>(value5, 696, load<U64>(value3, 696));
    store<U64>(value3, 696, 0ull);
    store<U32>(value3, 704, 0u);
    store<U64>(value5, 716, load<U64>(value3, 716));
    store<U64>(value5, 708, load<U64>(value3, 708));
    store<U32>(value5, 732, load<U32>(value3, 732));
    store<U64>(value5, 724, load<U64>(value3, 724));
    store<U8>(value5, 752, U32(load<U8>(value3, 752)));
    store<U64>(value5, 744, load<U64>(value3, 744));
    store<U64>(value5, 736, load<U64>(value3, 736));
    store<U32>(value5, 764, load<U32>(value3, 764));
    store<U64>(value5, 756, load<U64>(value3, 756));
    store<U64>(value3, 756, 0ull);
    store<U32>(value3, 764, 0u);
    store<U64>(value5, 776, load<U64>(value3, 776));
    store<U64>(value5, 768, load<U64>(value3, 768));
    store<F32>(value5, 784, load<F32>(value3, 784));
    store<U8>(value5, 804, U32(load<U8>(value3, 804)));
    store<U64>(value5, 796, load<U64>(value3, 796));
    store<U64>(value5, 788, load<U64>(value3, 788));
    store<U32>(value5, 816, load<U32>(value3, 816));
    store<U64>(value5, 808, load<U64>(value3, 808));
    store<U64>(value3, 808, 0ull);
    store<U32>(value3, 816, 0u);
    store<U64>(value5, 828, load<U64>(value3, 828));
    store<U64>(value5, 820, load<U64>(value3, 820));
    store<F32>(value5, 836, load<F32>(value3, 836));
    value4 = load<U32>(value3, 840);
    store<U32>(value3, 840, 0u);
    store<U32>(value5, 840, value4);
    store<U64>(value5, 844, load<U64>(value3, 844));
    store<U64>(value5, 852, load<U64>(value3, 852));
    store<U64>(value5, 860, load<U64>(value3, 860));
    store<U64>(value5, 865, load<U64>(value3, 865));
    store<U32>(value5, 876, load<U32>(value3, 876));
    store<U32>(value5, 880, load<U32>(value3, 880));
    store<U32>(value5, 884, load<U32>(value3, 884));
    store<U32>(value3, 884, 0u);
    store<U64>(value3, 876, 0ull);
    store<U16>(value5, 904, U32(load<U16>(value3, 904)));
    store<U64>(value5, 896, load<U64>(value3, 896));
    store<U64>(value5, 888, load<U64>(value3, 888));
    word0 = indirect510(value3);
    value3 = recordwriters367((frame + 2744u), value5);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value5, 628)));
    store<U64>(value3, 632, load<U64>(value5, 632));
    store<U64>(value3, 640, load<U64>(value5, 640));
    store<U64>(value3, 648, load<U64>(value5, 648));
    store<U32>(value3, 656, load<U32>(value5, 656));
    store<U8>(value3, 660, U32(load<U8>(value5, 660)));
    value6 = value3 + 664u;
    value4 = load<U32>(value5, 664);
    store<U32>(value6, 0, value4);
    value9 = load<U32>(value5, 672);
    store<U32>(value3, 672, value9);
    value8 = load<U32>(value5, 668);
    store<U32>(value3, 668, value8);
    if (value9) {
        store<U32>(value9, 4, value6);
        value8 = load<U32>(value3, 668);
    }
    if (value8) {
        store<U32>(value8, 8, value6);
    }
    if (!value4) goto done17;
    if (value7 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value6);
    }
    if (load<U32>(value4, 8) != value7) goto done17;
    store<U32>(value4, 8, value6);
done17:;
    store<U32>(value5, 672, 0u);
    store<U64>(value5, 664, 0ull);
    store<U8>(value3, 692, U32(load<U8>(value5, 692)));
    store<U64>(value3, 684, load<U64>(value5, 684));
    store<U64>(value3, 676, load<U64>(value5, 676));
    store<U32>(value3, 704, load<U32>(value5, 704));
    store<U64>(value3, 696, load<U64>(value5, 696));
    store<U64>(value5, 696, 0ull);
    store<U32>(value5, 704, 0u);
    store<U64>(value3, 716, load<U64>(value5, 716));
    store<U64>(value3, 708, load<U64>(value5, 708));
    store<U32>(value3, 732, load<U32>(value5, 732));
    store<U64>(value3, 724, load<U64>(value5, 724));
    store<U8>(value3, 752, U32(load<U8>(value5, 752)));
    store<U64>(value3, 744, load<U64>(value5, 744));
    store<U64>(value3, 736, load<U64>(value5, 736));
    store<U32>(value3, 764, load<U32>(value5, 764));
    store<U64>(value3, 756, load<U64>(value5, 756));
    store<U64>(value5, 756, 0ull);
    store<U32>(value5, 764, 0u);
    store<U64>(value3, 776, load<U64>(value5, 776));
    store<U64>(value3, 768, load<U64>(value5, 768));
    store<F32>(value3, 784, load<F32>(value5, 784));
    store<U8>(value3, 804, U32(load<U8>(value5, 804)));
    store<U64>(value3, 796, load<U64>(value5, 796));
    store<U64>(value3, 788, load<U64>(value5, 788));
    store<U32>(value3, 816, load<U32>(value5, 816));
    store<U64>(value3, 808, load<U64>(value5, 808));
    store<U64>(value5, 808, 0ull);
    store<U32>(value5, 816, 0u);
    store<U64>(value3, 828, load<U64>(value5, 828));
    store<U64>(value3, 820, load<U64>(value5, 820));
    store<F32>(value3, 836, load<F32>(value5, 836));
    value4 = load<U32>(value5, 840);
    store<U32>(value5, 840, 0u);
    store<U32>(value3, 840, value4);
    store<U64>(value3, 844, load<U64>(value5, 844));
    store<U64>(value3, 852, load<U64>(value5, 852));
    store<U64>(value3, 860, load<U64>(value5, 860));
    store<U64>(value3, 865, load<U64>(value5, 865));
    store<U32>(value3, 876, load<U32>(value5, 876));
    store<U32>(value3, 880, load<U32>(value5, 880));
    store<U32>(value3, 884, load<U32>(value5, 884));
    store<U32>(value5, 884, 0u);
    store<U64>(value5, 876, 0ull);
    store<U16>(value3, 904, U32(load<U16>(value5, 904)));
    store<U64>(value3, 896, load<U64>(value5, 896));
    store<U64>(value3, 888, load<U64>(value5, 888));
    value4 = recordwriters367((frame + 3656u), value3);
    store<U32>(value4, 0, 4428252u);
    store<U16>(value4, 628, U32(load<U16>(value3, 628)));
    store<U64>(value4, 632, load<U64>(value3, 632));
    store<U64>(value4, 640, load<U64>(value3, 640));
    store<U64>(value4, 648, load<U64>(value3, 648));
    store<U32>(value4, 656, load<U32>(value3, 656));
    store<U8>(value4, 660, U32(load<U8>(value3, 660)));
    value7 = value4 + 664u;
    value9 = load<U32>(value3, 664);
    store<U32>(value7, 0, value9);
    value10 = load<U32>(value3, 672);
    store<U32>(value4, 672, value10);
    value8 = load<U32>(value3, 668);
    store<U32>(value4, 668, value8);
    if (value10) {
        store<U32>(value10, 4, value7);
        value8 = load<U32>(value4, 668);
    }
    if (value8) {
        store<U32>(value8, 8, value7);
    }
    if (!value9) goto done21;
    if (value6 == load<U32>(value9, 4)) {
        store<U32>(value9, 4, value7);
    }
    if (load<U32>(value9, 8) != value6) goto done21;
    store<U32>(value9, 8, value7);
done21:;
    store<U32>(value3, 672, 0u);
    store<U64>(value3, 664, 0ull);
    store<U8>(value4, 692, U32(load<U8>(value3, 692)));
    store<U64>(value4, 684, load<U64>(value3, 684));
    store<U64>(value4, 676, load<U64>(value3, 676));
    store<U32>(value4, 704, load<U32>(value3, 704));
    store<U64>(value4, 696, load<U64>(value3, 696));
    store<U64>(value3, 696, 0ull);
    store<U32>(value3, 704, 0u);
    store<U64>(value4, 716, load<U64>(value3, 716));
    store<U64>(value4, 708, load<U64>(value3, 708));
    store<U32>(value4, 732, load<U32>(value3, 732));
    store<U64>(value4, 724, load<U64>(value3, 724));
    store<U8>(value4, 752, U32(load<U8>(value3, 752)));
    store<U64>(value4, 744, load<U64>(value3, 744));
    store<U64>(value4, 736, load<U64>(value3, 736));
    store<U32>(value4, 764, load<U32>(value3, 764));
    store<U64>(value4, 756, load<U64>(value3, 756));
    store<U64>(value3, 756, 0ull);
    store<U32>(value3, 764, 0u);
    store<U64>(value4, 776, load<U64>(value3, 776));
    store<U64>(value4, 768, load<U64>(value3, 768));
    store<F32>(value4, 784, load<F32>(value3, 784));
    store<U8>(value4, 804, U32(load<U8>(value3, 804)));
    store<U64>(value4, 796, load<U64>(value3, 796));
    store<U64>(value4, 788, load<U64>(value3, 788));
    store<U32>(value4, 816, load<U32>(value3, 816));
    store<U64>(value4, 808, load<U64>(value3, 808));
    store<U64>(value3, 808, 0ull);
    store<U32>(value3, 816, 0u);
    store<U64>(value4, 828, load<U64>(value3, 828));
    store<U64>(value4, 820, load<U64>(value3, 820));
    store<F32>(value4, 836, load<F32>(value3, 836));
    value8 = load<U32>(value3, 840);
    store<U32>(value3, 840, 0u);
    store<U32>(value4, 840, value8);
    store<U64>(value4, 844, load<U64>(value3, 844));
    store<U64>(value4, 852, load<U64>(value3, 852));
    store<U64>(value4, 860, load<U64>(value3, 860));
    store<U64>(value4, 865, load<U64>(value3, 865));
    store<U32>(value4, 876, load<U32>(value3, 876));
    store<U32>(value4, 880, load<U32>(value3, 880));
    store<U32>(value4, 884, load<U32>(value3, 884));
    store<U32>(value3, 884, 0u);
    store<U64>(value3, 876, 0ull);
    store<U16>(value4, 904, U32(load<U16>(value3, 904)));
    store<U64>(value4, 896, load<U64>(value3, 896));
    store<U64>(value4, 888, load<U64>(value3, 888));
    value21 = recordwriters367((frame + 1832u), value4);
    store<U32>(value21, 0, 4428252u);
    store<U16>((frame + 2460u), 0u, U32(load<U16>(value4, 628)));
    value9 = frame + 2464u;
    store<U64>(value9, 0, load<U64>(value4, 632));
    store<U64>((frame + 2472u), 0u, load<U64>(value4, 640));
    store<U64>((frame + 2480u), 0u, load<U64>(value4, 648));
    store<U32>((frame + 2488u), 0u, load<U32>(value4, 656));
    store<U8>((frame + 2492u), 0u, U32(load<U8>(value4, 660)));
    value8 = frame + 2496u;
    value6 = load<U32>(value4, 664);
    store<U32>(value8, 0, value6);
    value11 = load<U32>(value4, 672);
    store<U32>((frame + 2504u), 0u, value11);
    value10 = load<U32>(value4, 668);
    store<U32>((frame + 2500u), 0u, value10);
    if (value11) {
        store<U32>(value11, 4, value8);
        value10 = load<U32>(frame, 2500);
    }
    if (value10) {
        store<U32>(value10, 8, value8);
    }
    if (!value6) goto done25;
    if (value7 == load<U32>(value6, 4)) {
        store<U32>(value6, 4, value8);
    }
    if (load<U32>(value6, 8) != value7) goto done25;
    store<U32>(value6, 8, value8);
done25:;
    store<U32>(value4, 672, 0u);
    store<U64>(value4, 664, 0ull);
    store<U8>((frame + 2524u), 0u, U32(load<U8>(value4, 692)));
    store<U64>((frame + 2516u), 0u, load<U64>(value4, 684));
    value12 = frame + 2508u;
    store<U64>(value12, 0, load<U64>(value4, 676));
    store<U32>((frame + 2536u), 0u, load<U32>(value4, 704));
    value7 = frame + 2528u;
    store<U64>(value7, 0, load<U64>(value4, 696));
    store<U64>(value4, 696, 0ull);
    store<U32>(value4, 704, 0u);
    store<U64>((frame + 2548u), 0u, load<U64>(value4, 716));
    value17 = frame + 2540u;
    store<U64>(value17, 0, load<U64>(value4, 708));
    store<U32>((frame + 2564u), 0u, load<U32>(value4, 732));
    value18 = frame + 2556u;
    store<U64>(value18, 0, load<U64>(value4, 724));
    store<U8>((frame + 2584u), 0u, U32(load<U8>(value4, 752)));
    store<U64>((frame + 2576u), 0u, load<U64>(value4, 744));
    value13 = frame + 2568u;
    store<U64>(value13, 0, load<U64>(value4, 736));
    store<U32>((frame + 2596u), 0u, load<U32>(value4, 764));
    value6 = frame + 2588u;
    store<U64>(value6, 0, load<U64>(value4, 756));
    store<U64>(value4, 756, 0ull);
    store<U32>(value4, 764, 0u);
    store<U64>((frame + 2608u), 0u, load<U64>(value4, 776));
    value19 = frame + 2600u;
    store<U64>(value19, 0, load<U64>(value4, 768));
    store<F32>((frame + 2616u), 0u, load<F32>(value4, 784));
    store<U8>((frame + 2636u), 0u, U32(load<U8>(value4, 804)));
    store<U64>((frame + 2628u), 0u, load<U64>(value4, 796));
    value14 = frame + 2620u;
    store<U64>(value14, 0, load<U64>(value4, 788));
    store<U32>((frame + 2648u), 0u, load<U32>(value4, 816));
    value10 = frame + 2640u;
    store<U64>(value10, 0, load<U64>(value4, 808));
    store<U64>(value4, 808, 0ull);
    store<U32>(value4, 816, 0u);
    store<U64>((frame + 2660u), 0u, load<U64>(value4, 828));
    value22 = frame + 2652u;
    store<U64>(value22, 0, load<U64>(value4, 820));
    store<F32>((frame + 2668u), 0u, load<F32>(value4, 836));
    value11 = load<U32>(value4, 840);
    store<U32>(value4, 840, 0u);
    store<U32>((frame + 2672u), 0u, value11);
    value11 = frame + 2676u;
    store<U64>(value11, 0, load<U64>(value4, 844));
    store<U64>((frame + 2684u), 0u, load<U64>(value4, 852));
    store<U64>((frame + 2692u), 0u, load<U64>(value4, 860));
    store<U64>((frame + 2697u), 0u, load<U64>(value4, 865));
    store<U32>((frame + 2708u), 0u, load<U32>(value4, 876));
    store<U32>((frame + 2712u), 0u, load<U32>(value4, 880));
    store<U32>((frame + 2716u), 0u, load<U32>(value4, 884));
    store<U32>(value4, 884, 0u);
    store<U64>(value4, 876, 0ull);
    store<U16>((frame + 2736u), 0u, U32(load<U16>(value4, 904)));
    store<U64>((frame + 2728u), 0u, load<U64>(value4, 896));
    value16 = frame + 2720u;
    store<U64>(value16, 0, load<U64>(value4, 888));
    word0 = indirect510(value4);
    word0 = indirect510(value3);
    value23 = recordwriters367((frame + 3664u), value21);
    store<U32>(value23, 0, 4428252u);
    store<U16>((frame + 4292u), 0u, U32(load<U16>(frame, 2460)));
    value24 = load<U32>(value9, 24);
    value25 = load<U64>(value9, 16);
    value26 = load<U64>(value9, 8);
    value27 = load<U64>(value9, 0);
    value15 = load<U32>(frame, 2500);
    store<U32>((frame + 4332u), 0u, value15);
    value20 = load<U32>(frame, 2504);
    store<U32>((frame + 4336u), 0u, value20);
    value3 = frame + 4328u;
    value4 = load<U32>(frame, 2496);
    store<U32>(value3, 0, value4);
    store<U8>((frame + 4324u), 0u, U32(load<U8>(frame, 2492)));
    value9 = frame + 4296u;
    store<U64>(value9, 0, value27);
    store<U64>((frame + 4304u), 0u, value26);
    store<U64>((frame + 4312u), 0u, value25);
    store<U32>((frame + 4320u), 0u, value24);
    if (value20) {
        store<U32>(value20, 4, value3);
        value15 = load<U32>(frame, 4332);
    }
    if (value15) {
        store<U32>(value15, 8, value3);
    }
    if (!value4) goto done29;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value3);
    }
    if (load<U32>(value4, 8) != value8) goto done29;
    store<U32>(value4, 8, value3);
done29:;
    store<U32>(frame, 2504, 0u);
    store<U64>(frame, 2496, 0ull);
    value15 = frame + 4340u;
    store<U64>(value15, 0, load<U64>(value12, 0));
    store<U64>((frame + 4348u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 4356u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 4368u), 0u, load<U32>(value7, 8));
    value8 = frame + 4360u;
    store<U64>(value8, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>((frame + 4380u), 0u, load<U64>(value17, 8));
    value20 = frame + 4372u;
    store<U64>(value20, 0, load<U64>(value17, 0));
    store<U32>((frame + 4396u), 0u, load<U32>(value18, 8));
    value17 = frame + 4388u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    store<U8>((frame + 4416u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 4408u), 0u, load<U64>(value13, 8));
    value12 = frame + 4400u;
    store<U64>(value12, 0, load<U64>(value13, 0));
    store<U32>((frame + 4428u), 0u, load<U32>(value6, 8));
    value7 = frame + 4420u;
    store<U64>(value7, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    value25 = load<U64>(value19, 8);
    value26 = load<U64>(value19, 0);
    store<F32>((frame + 4448u), 0u, load<F32>(frame, 2616));
    store<U64>((frame + 4440u), 0u, value25);
    value18 = frame + 4432u;
    store<U64>(value18, 0, value26);
    value13 = frame + 4452u;
    store<U64>(value13, 0, load<U64>(value14, 0));
    store<U64>((frame + 4460u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 4468u), 0u, U32(load<U8>(value14, 16)));
    value6 = frame + 4472u;
    store<U64>(value6, 0, load<U64>(value10, 0));
    store<U32>((frame + 4480u), 0u, load<U32>(value10, 8));
    store<U32>(value10, 8, 0u);
    store<U64>(value10, 0, 0ull);
    value25 = load<U64>(value22, 8);
    value26 = load<U64>(value22, 0);
    store<F32>((frame + 4500u), 0u, load<F32>(frame, 2668));
    store<U64>((frame + 4492u), 0u, value25);
    value19 = frame + 4484u;
    store<U64>(value19, 0, value26);
    store<U32>((frame + 4504u), 0u, load<U32>(frame, 2672));
    store<U32>(frame, 2672, 0u);
    value10 = frame + 4508u;
    store<U64>(value10, 0, load<U64>(value11, 0));
    store<U64>((frame + 4516u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 4524u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 4529u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 4540u), 0u, load<U32>(frame, 2708));
    store<U32>((frame + 4544u), 0u, load<U32>(frame, 2712));
    store<U32>((frame + 4548u), 0u, load<U32>(frame, 2716));
    store<U32>(frame, 2708, 0u);
    store<U32>(frame, 2712, 0u);
    store<U32>(frame, 2716, 0u);
    store<U16>((frame + 4568u), 0u, U32(load<U16>(value16, 16)));
    store<U64>((frame + 4560u), 0u, load<U64>(value16, 8));
    value11 = frame + 4552u;
    store<U64>(value11, 0, load<U64>(value16, 0));
    store<U32>((recordwriters367((arg1 + 16u), value23)), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(frame, 4292)));
    store<U64>(arg1, 648, load<U64>(value9, 0));
    store<U64>(arg1, 656, load<U64>(value9, 8));
    store<U64>(arg1, 664, load<U64>(value9, 16));
    store<U32>(arg1, 672, load<U32>(value9, 24));
    store<U8>(arg1, 676, U32(load<U8>(frame, 4324)));
    value9 = arg1 + 680u;
    value4 = load<U32>(frame, 4328);
    store<U32>(value9, 0, value4);
    value16 = load<U32>(frame, 4336);
    store<U32>(arg1, 688, value16);
    value14 = load<U32>(frame, 4332);
    store<U32>(arg1, 684, value14);
    if (value16) {
        store<U32>(value16, 4, value9);
        value14 = load<U32>(arg1, 684);
    }
    if (value14) {
        store<U32>(value14, 8, value9);
    }
    if (!value4) goto done33;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value9);
    }
    if (load<U32>(value4, 8) != value3) goto done33;
    store<U32>(value4, 8, value9);
done33:;
    store<U32>(frame, 4336, 0u);
    store<U64>(frame, 4328, 0ull);
    store<U8>(arg1, 708, U32(load<U8>(value15, 16)));
    store<U64>(arg1, 700, load<U64>(value15, 8));
    store<U64>(arg1, 692, load<U64>(value15, 0));
    store<U32>(arg1, 720, load<U32>(value8, 8));
    store<U64>(arg1, 712, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>(arg1, 732, load<U64>(value20, 8));
    store<U64>(arg1, 724, load<U64>(value20, 0));
    store<U32>(arg1, 748, load<U32>(value17, 8));
    store<U64>(arg1, 740, load<U64>(value17, 0));
    store<U8>(arg1, 768, U32(load<U8>(value12, 16)));
    store<U64>(arg1, 760, load<U64>(value12, 8));
    store<U64>(arg1, 752, load<U64>(value12, 0));
    store<U32>(arg1, 780, load<U32>(value7, 8));
    store<U64>(arg1, 772, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>(arg1, 792, load<U64>(value18, 8));
    store<U64>(arg1, 784, load<U64>(value18, 0));
    store<F32>(arg1, 800, load<F32>(frame, 4448));
    store<U8>(arg1, 820, U32(load<U8>(value13, 16)));
    store<U64>(arg1, 812, load<U64>(value13, 8));
    store<U64>(arg1, 804, load<U64>(value13, 0));
    store<U32>(arg1, 832, load<U32>(value6, 8));
    store<U64>(arg1, 824, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>(arg1, 844, load<U64>(value19, 8));
    store<U64>(arg1, 836, load<U64>(value19, 0));
    store<F32>(arg1, 852, load<F32>(frame, 4500));
    value3 = load<U32>(frame, 4504);
    store<U32>(frame, 4504, 0u);
    store<U32>(arg1, 856, value3);
    store<U64>(arg1, 860, load<U64>(value10, 0));
    store<U64>(arg1, 868, load<U64>(value10, 8));
    store<U64>(arg1, 876, load<U64>(value10, 16));
    store<U64>(arg1, 881, load<U64>(value10, 21));
    store<U32>(arg1, 892, load<U32>(frame, 4540));
    store<U32>(arg1, 896, load<U32>(frame, 4544));
    store<U32>(arg1, 900, load<U32>(frame, 4548));
    store<U32>(frame, 4548, 0u);
    store<U64>(frame, 4540, 0ull);
    store<U16>(arg1, 920, U32(load<U16>(value11, 16)));
    store<U64>(arg1, 912, load<U64>(value11, 8));
    store<U64>(arg1, 904, load<U64>(value11, 0));
    word0 = indirect510(value23);
    store<U64>(arg1, 932, 0ull);
    store<U8>(arg1, 930, 1u);
    store<U16>(arg1, 928, arg2);
    store<F64>(arg1, 944, clockms());
    word0 = indirect510(value21);
    word0 = indirect510(value5);
    word0 = indirect510(frame);
    clientmem::popframe(frame, 4576);
}

// 原函式 1950
U32 recordwriters1950(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    U64 value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, real0;
    switch ((sdiv<S32>((arg2 - arg1), 12u))) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done7;
        case 3: goto done6;
        case 4: goto done5;
        case 5: goto done4;
        default: goto done3;
    }
done7:;
    real0 = load<F32>((arg2 - 4u), 0u);
    if (!U32(real0 < load<F32>(arg1, 8))) goto done2;
    value2 = load<U32>(arg1, 0);
    arg2 = arg2 - 12u;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, value2);
    value9 = load<U64>(arg1, 4);
    store<U64>(arg1, 4, load<U64>(arg2, 4));
    store<U64>(arg2, 4, value9);
    return 1u;
done6:;
    value3 = arg2 - 12u;
    value12 = load<F32>((value3 + 8u), 0u);
    value11 = load<F32>(arg1, 20);
    if (!U32(value11 < load<F32>(arg1, 8))) {
        if (!U32(value11 > value12)) goto done2;
        value2 = load<U32>(arg1, 12);
        store<U32>(arg1, 12, load<U32>(value3, 0));
        store<U32>(value3, 0, value2);
        value4 = arg1 + 16u;
        value9 = load<U64>(value4, 0);
        arg2 = arg2 - 8u;
        store<U64>(arg1, 16, load<U64>(arg2, 0));
        store<U64>(arg2, 0, value9);
        real0 = load<F32>(arg1, 20);
        if (!U32(real0 < load<F32>(arg1, 8))) goto done2;
        arg2 = load<U32>(arg1, 12);
        store<U32>(arg1, 12, load<U32>(arg1, 0));
        store<U32>(arg1, 0, arg2);
        value5 = arg1 + 4u;
        goto done8;
    }
    value4 = load<U32>(arg1, 0);
    if (value11 > value12) {
        store<U32>(arg1, 0, load<U32>(value3, 0));
        store<U32>(value3, 0, value4);
        value4 = arg2 - 8u;
        value5 = arg1 + 4u;
        goto done8;
    }
    value2 = load<U32>(arg1, 12);
    store<U32>(arg1, 12, value4);
    store<U32>(arg1, 0, value2);
    value9 = load<U64>(arg1, 4);
    value5 = arg1 + 16u;
    store<U64>(arg1, 4, load<U64>(value5, 0));
    store<U64>(arg1, 16, value9);
    real0 = load<F32>(value3, 8);
    if (!U32(real0 < (__builtin_bit_cast(F32, (U32((value9 >> (32ull & 63)))))))) goto done2;
    store<U32>(arg1, 12, load<U32>(value3, 0));
    store<U32>(value3, 0, value4);
    value4 = arg2 - 8u;
done8:;
    value9 = load<U64>(value5, 0);
    store<U64>(value5, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, value9);
    return 1u;
done5:;
    word0 = recordwriters1421(arg1, (arg1 + 12u), (arg1 + 24u), (arg2 - 12u));
    return 1u;
done4:;
    word0 = recordwriters1422(arg1, (arg1 + 12u), (arg1 + 24u), (arg1 + 36u), (arg2 - 12u));
    return 1u;
done3:;
    value13 = load<F32>(arg1, 32);
    value12 = load<F32>(arg1, 20);
    real0 = value12;
    value11 = load<F32>(arg1, 8);
    if (!U32(real0 < value11)) {
        if (!U32(value12 > value13)) goto done11;
        value2 = load<U32>(arg1, 24);
        store<U32>(arg1, 24, load<U32>(arg1, 12));
        store<U32>(arg1, 12, value2);
        value4 = arg1 + 16u;
        value10 = load<U64>(value4, 0);
        value9 = load<U64>(arg1, 28);
        store<U64>(arg1, 16, value9);
        store<U64>(arg1, 28, value10);
        if (!U32(value11 > (__builtin_bit_cast(F32, (U32((value9 >> (32ull & 63)))))))) goto done11;
        store<U32>(arg1, 12, load<U32>(arg1, 0));
        store<U32>(arg1, 0, value2);
        value5 = arg1 + 4u;
        goto done12;
    }
    value3 = load<U32>(arg1, 0);
    if (value12 > value13) {
        value2 = load<U32>(arg1, 24);
        store<U32>(arg1, 24, value3);
        store<U32>(arg1, 0, value2);
        value4 = arg1 + 28u;
        value5 = arg1 + 4u;
        goto done12;
    }
    value2 = load<U32>(arg1, 12);
    store<U32>(arg1, 12, value3);
    store<U32>(arg1, 0, value2);
    value9 = load<U64>(arg1, 4);
    value5 = arg1 + 16u;
    store<U64>(arg1, 4, load<U64>(value5, 0));
    store<U64>(arg1, 16, value9);
    if (!U32(value13 < (__builtin_bit_cast(F32, (U32((value9 >> (32ull & 63)))))))) goto done11;
    value2 = load<U32>(arg1, 24);
    store<U32>(arg1, 24, value3);
    store<U32>(arg1, 12, value2);
    value4 = arg1 + 28u;
done12:;
    value9 = load<U64>(value5, 0);
    store<U64>(value5, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, value9);
done11:;
    value3 = arg1 + 36u;
    if (value3 == arg2) goto done2;
    value5 = arg1 + 24u;
    do {
        value11 = load<F32>(value3, 8);
        if (!U32(value11 < load<F32>(value5, 8))) goto done16;
        value7 = load<U32>(value3, 4);
        value8 = load<U32>(value3, 0);
        value4 = value3;
        do {
            value2 = value5;
            store<U32>(value4, 0, load<U32>(value2, 0));
            store<U64>(value4, 4, load<U64>(value2, 4));
            if (arg1 == value2) {
                value2 = arg1;
                goto done18;
            }
            value4 = value2;
            value5 = value2 - 12u;
            word1 = value5;
        } while (value11 < load<F32>(word1, 8));
    done18:;
        store<U32>(value2, 4, value7);
        store<U32>(value2, 0, value8);
        store<F32>(value2, 8, value11);
        ++value6;
        word0 = value6;
        if (word0 != 8u) goto done16;
        return U32((value3 + 12u) == arg2);
    done16:;
        value5 = value3;
        value2 = value5 + 12u;
        value3 = value2;
        word0 = value3;
    } while (arg2 != value2);
done2:;
    return 1u;
}

// 原函式 1953
void recordwriters1953(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 3, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 1958
void recordwriters1958(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    F32 value6 = 0, value7 = 0, real1;
    frame = clientmem::pushframe(32);
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value5 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value5, 8));
    store<U64>(value1, 24, load<U64>(value5, 0));
    value5 = frame + 8u;
    buffers1957(value5, load<U32>(value2, 8));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, load<U64>(frame, 24));
    store<U64>(value1, 48, load<U64>(frame, 16));
    store<U64>(value1, 40, load<U64>(frame, 8));
    value1 = load<U32>(value2, 12);
    value6 = load<F32>(frame, 12);
    value7 = load<F32>(value1, 4);
    store<F32>(value1, 4, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 28);
    value7 = load<F32>(value1, 20);
    store<F32>(value1, 20, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 20);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 8);
    store<F32>(value1, 0, (value6 + load<F32>(value1, 0)));
    value7 = load<F32>(frame, 24);
    store<F32>(value1, 16, (value7 + load<F32>(value1, 16)));
    real1 = load<F32>(frame, 16);
    store<F32>(value1, 8, (real1 + load<F32>(value1, 8)));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) - value6;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) - value7;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, 1090519040ull);
    store<U64>(value1, 48, 1090519040ull);
    store<U64>(value1, 40, 1090519040ull);
    value1 = load<U32>(value2, 12);
    real1 = load<F32>(value1, 4);
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 20);
    store<F32>(value1, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12);
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value1, 0, (load<F32>(value1, 0) + 8.0f));
    store<F32>(value1, 16, (load<F32>(value1, 16) + 8.0f));
    store<F32>(value1, 8, (load<F32>(value1, 8) + 8.0f));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) + -8.0f;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) + -8.0f;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    buffers944(value5, 5986624u, load<U32>(value2, 8));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, load<U64>(frame, 24));
    store<U64>(value1, 48, load<U64>(frame, 16));
    store<U64>(value1, 40, load<U64>(frame, 8));
    value1 = load<U32>(value2, 12);
    value6 = load<F32>(frame, 12);
    value7 = load<F32>(value1, 4);
    store<F32>(value1, 4, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 28);
    value7 = load<F32>(value1, 20);
    store<F32>(value1, 20, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 20);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 8);
    store<F32>(value1, 0, (value6 + load<F32>(value1, 0)));
    value7 = load<F32>(frame, 24);
    store<F32>(value1, 16, (value7 + load<F32>(value1, 16)));
    real1 = load<F32>(frame, 16);
    store<F32>(value1, 8, (real1 + load<F32>(value1, 8)));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) - value6;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) - value7;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, 1090519040ull);
    store<U64>(value1, 48, 1090519040ull);
    store<U64>(value1, 40, 1090519040ull);
    value1 = load<U32>(value2, 12);
    real1 = load<F32>(value1, 4);
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 20);
    store<F32>(value1, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12);
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value1, 0, (load<F32>(value1, 0) + 8.0f));
    store<F32>(value1, 16, (load<F32>(value1, 16) + 8.0f));
    store<F32>(value1, 8, (load<F32>(value1, 8) + 8.0f));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) + -8.0f;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) + -8.0f;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    buffers944(value5, 5987480u, load<U32>(value2, 8));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, load<U64>(frame, 24));
    store<U64>(value1, 48, load<U64>(frame, 16));
    store<U64>(value1, 40, load<U64>(frame, 8));
    value1 = load<U32>(value2, 12);
    value6 = load<F32>(frame, 12);
    value7 = load<F32>(value1, 4);
    store<F32>(value1, 4, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 28);
    value7 = load<F32>(value1, 20);
    store<F32>(value1, 20, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 20);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 8);
    store<F32>(value1, 0, (value6 + load<F32>(value1, 0)));
    value7 = load<F32>(frame, 24);
    store<F32>(value1, 16, (value7 + load<F32>(value1, 16)));
    real1 = load<F32>(frame, 16);
    store<F32>(value1, 8, (real1 + load<F32>(value1, 8)));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) - value6;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) - value7;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(input, 0);
    value1 = load<U32>(value2, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value2, 4) + (value1 * 40u);
    value4 = load<U32>(value2, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, 1090519040ull);
    store<U64>(value1, 48, 1090519040ull);
    store<U64>(value1, 40, 1090519040ull);
    value1 = load<U32>(value2, 12);
    real1 = load<F32>(value1, 4);
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 20);
    store<F32>(value1, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12);
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value1, 0, (load<F32>(value1, 0) + 8.0f));
    store<F32>(value1, 16, (load<F32>(value1, 16) + 8.0f));
    store<F32>(value1, 8, (load<F32>(value1, 8) + 8.0f));
    value1 = load<U32>(value2, 8);
    real1 = load<F32>(value1, 0) + -8.0f;
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8) + -8.0f;
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value1 = load<U32>(input, 0);
    input = load<U32>(value1, 0);
    word0 = input;
    input = load<U32>(input, 0) + 1u;
    store<U32>(word0, 0, input);
    input = load<U32>(value1, 4) + (input * 40u);
    value2 = load<U32>(value1, 8);
    store<U64>(input, 32, load<U64>(value2, 8));
    store<U64>(input, 24, load<U64>(value2, 0));
    buffers944(value5, 5988336u, load<U32>(value1, 8));
    word0 = load<U32>(value1, 4);
    word1 = load<U32>(value1, 0);
    input = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(input, 56, load<U64>(frame, 24));
    store<U64>(input, 48, load<U64>(frame, 16));
    store<U64>(input, 40, load<U64>(frame, 8));
    input = load<U32>(value1, 12);
    value6 = load<F32>(frame, 12);
    value7 = load<F32>(input, 4);
    store<F32>(input, 4, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 28);
    value7 = load<F32>(input, 20);
    store<F32>(input, 20, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 20);
    value7 = load<F32>(input, 12);
    store<F32>(input, 12, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(frame, 8);
    store<F32>(input, 0, (value6 + load<F32>(input, 0)));
    value7 = load<F32>(frame, 24);
    store<F32>(input, 16, (value7 + load<F32>(input, 16)));
    real1 = load<F32>(frame, 16);
    store<F32>(input, 8, (real1 + load<F32>(input, 8)));
    input = load<U32>(value1, 8);
    real1 = load<F32>(input, 0) - value6;
    store<F32>(input, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(input, 8) - value7;
    store<F32>(input, 8, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 32);
}

// 原函式 1964
void recordwriters1964(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    U64 wide1;
    arg1 = clientmem::pushframe(16);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 108);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg1, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377046u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1976
void recordwriters1976(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, real0, real1, real2;
    F32 real3;
    value4 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 0);
    value3 = load<U32>(value2, 0) + 1u;
    store<U32>(value2, 0, value3);
    value6 = load<U32>(arg1, 4);
    value5 = value6 + (value3 * 40u);
    value2 = value5;
    word0 = value2;
    switch ((load<U32>(value4, 1532) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value7 = load<F32>(value2, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value7 = load<F32>(value2, 40);
    real0 = real0 - (value7 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value7 = load<F32>(value2, 40);
    real0 = real0 - value7;
done2:;
    value12 = real0;
    value4 = value6 + (value3 * 40u);
    value9 = load<F32>((value4 + 44u), 0u);
    value3 = load<U32>(arg1, 20);
    value10 = load<F32>(value3, 0);
    value2 = load<U32>(arg1, 16);
    value8 = load<F32>(value2, 28);
    real0 = value8;
    value11 = value12 + load<F32>(value2, 44);
    real1 = value11;
    value13 = load<F32>(value5, 24);
    real3 = value13;
    if (real0 > (real1 + (U32(value7 < value13) ? value7 : real3))) goto done6;
    if ((value8 + load<F32>(value2, 36)) < value11) goto done6;
    value7 = load<F32>(value2, 32);
    real0 = value7;
    value8 = load<F32>(value5, 28);
    real1 = U32(value8 > value9) ? value9 : value8;
    value8 = load<F32>(value2, 48) + value10;
    real2 = value8;
    if (real0 > (real1 + real2)) goto done6;
    if ((value7 + load<F32>(value2, 40)) < value8) goto done6;
    value2 = load<U32>(value2, 24);
    store<U8>(value2, 48, 1u);
    value13 = load<F32>(value2, 16);
    value7 = load<F32>(value2, 0);
    value9 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value13 + ((value7 * value12) + (value10 * value9))));
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value8 = load<F32>(value2, 4);
    value11 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value8 * 0.0f) + value11)));
    value13 = value13 * 0.0f;
    store<F32>(value2, 8, (value13 + (value9 + (value7 * 0.0f))));
    store<F32>(value2, 0, (value13 + (value7 + (value9 * 0.0f))));
    store<F32>(value2, 20, (value14 + ((value8 * value12) + (value10 * value11))));
    store<F32>(value2, 4, (value15 + (value8 + (value11 * 0.0f))));
    indirect612(arg2, value2, 0.0f, 0.0f);
    word0 = load<U32>(arg1, 20);
    value10 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value13 = -value12;
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value7 * value13) - (value10 * value12))));
    value14 = load<F32>(arg2, 20);
    value15 = value14 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value15 + ((value9 * 0.0f) + value8)));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + (value12 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value11 + (value7 + (value12 * 0.0f))));
    store<F32>(arg2, 20, (value14 + ((value9 * value13) - (value8 * value10))));
    store<F32>(arg2, 4, (value15 + (value9 + (value8 * 0.0f))));
    value9 = load<F32>(value4, 44);
    value3 = load<U32>(arg1, 20);
    value10 = load<F32>(value3, 0);
done6:;
    store<F32>(value3, 0, (value9 + value10));
}

// 原函式 1977
void recordwriters1977(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum2;
    F32 maximum4;
    F32 maximum6;
    F32 maximum7;
    F32 maximum8;
    F32 maximum9;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 maximum;
    F32 maximum3;
    F32 maximum5;
    F32 value15 = 0, value16 = 0, value17 = 0, real1;
    U32 frame = 0, value19 = 0, value20 = 0, value21 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    value19 = arg2 + 1536u;
    if (load<U8>(arg2, 1920)) goto done2;
    value5 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 8);
    value7 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 0);
    value15 = paths389(arg2);
    value12 = load<F32>(arg2, 772);
    value13 = load<F32>(arg2, 768);
    value16 = load<F32>(arg2, 40);
    value11 = load<F32>(arg2, 44);
    value20 = load<U32>(arg2, 784);
    if (value20) {
        value21 = arg2 + 780u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 8u), value21, arg3);
            value6 = load<F32>(frame, 8);
            value9 = U32(value6 > value9) ? value6 : value9;
            value10 = value10 + load<F32>(frame, 12);
            ++arg3;
            word0 = arg3;
        } while (word0 != value20);
    }
    value6 = 0.0f;
    value20 = load<U32>(arg2, 804);
    if (value20) {
        value21 = arg2 + 800u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 8u), value21, arg3);
            value14 = load<F32>(frame, 8);
            value8 = U32(value8 < value14) ? value14 : value8;
            value6 = value6 + load<F32>(frame, 12);
            ++arg3;
            word0 = arg3;
        } while (word0 != value20);
    }
    store<F32>(arg2, 1888, value3);
    store<F32>(arg2, 1880, value4);
    store<U64>(arg2, 1872, 4715268809856909312ull);
    store<U64>(arg2, 1864, 4715268809856909312ull);
    store<U64>(arg2, 1856, 4715268809856909312ull);
    store<F32>(arg2, 1848, value3);
    store<F32>(arg2, 1840, value4);
    store<F32>(arg2, 1836, value6);
    store<F32>(arg2, 1832, value8);
    store<F32>(arg2, 1828, value6);
    store<F32>(arg2, 1824, value8);
    store<F32>(arg2, 1820, value6);
    store<F32>(arg2, 1816, value8);
    store<F32>(arg2, 1808, value3);
    store<F32>(arg2, 1800, value4);
    store<U64>(arg2, 1792, 4665729213955833856ull);
    store<U64>(arg2, 1784, 4665729213955833856ull);
    store<U64>(arg2, 1776, 4665729213955833856ull);
    store<F32>(arg2, 1768, value3);
    store<F32>(arg2, 1760, value4);
    store<F32>(arg2, 1756, value10);
    store<F32>(arg2, 1752, value9);
    store<F32>(arg2, 1748, value10);
    store<F32>(arg2, 1744, value9);
    store<F32>(arg2, 1740, value10);
    store<F32>(arg2, 1736, value9);
    store<F32>(arg2, 1728, value3);
    store<F32>(arg2, 1720, value4);
    store<U64>(arg2, 1712, 4665729213955833856ull);
    store<U64>(arg2, 1704, 4665729213955833856ull);
    store<U64>(arg2, 1696, 4665729213955833856ull);
    store<F32>(arg2, 1688, value3);
    store<F32>(arg2, 1680, value4);
    store<F32>(arg2, 1648, value3);
    store<F32>(arg2, 1640, value4);
    store<U64>(arg2, 1632, 4665729213955833856ull);
    store<U64>(arg2, 1624, 4665729213955833856ull);
    store<U64>(arg2, 1616, 4665729213955833856ull);
    store<F32>(arg2, 1608, value3);
    store<F32>(arg2, 1600, value4);
    store<F32>(arg2, 1572, value5);
    store<F32>(arg2, 1568, value3);
    store<F32>(arg2, 1564, value7);
    store<F32>(arg2, 1560, value4);
    value3 = value12 + 10.0f;
    store<F32>(arg2, 1676, value3);
    value12 = value13 + 10.0f;
    store<F32>(arg2, 1672, value12);
    store<F32>(arg2, 1668, value3);
    store<F32>(arg2, 1664, value12);
    store<F32>(arg2, 1660, value3);
    store<F32>(arg2, 1656, value12);
    value14 = (load<F32>((arg2 + 1524u), 0u)) + 10.0f;
    store<F32>(arg2, 1916, value14);
    value13 = (load<F32>((arg2 + 1520u), 0u)) + 10.0f;
    store<F32>(arg2, 1912, value13);
    store<F32>(arg2, 1908, value14);
    store<F32>(arg2, 1904, value13);
    store<F32>(arg2, 1900, value14);
    store<F32>(arg2, 1896, value13);
    value4 = F32((F64(value11) * 1.4));
    store<F32>(arg2, 1596, value4);
    store<F32>(arg2, 1588, value4);
    store<F32>(arg2, 1580, value4);
    value17 = __builtin_wasm_max_f32((value5 - value4), 0.0f);
    store<F32>(arg2, 1612, value17);
    value7 = __builtin_wasm_max_f32((value7 - value4), 0.0f);
    store<F32>(arg2, 1604, value7);
    word0 = arg2;
    real1 = value15;
    value5 = value11 * value16;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 1592, value5);
    store<F32>(arg2, 1584, value5);
    store<F32>(arg2, 1576, value5);
    maximum = __builtin_wasm_max_f32((value17 + -6.0f), 0.0f);
    store<F32>(arg2, 1652, maximum);
    maximum2 = __builtin_wasm_max_f32((value7 + -6.0f), 0.0f);
    store<F32>(arg2, 1644, maximum2);
    maximum3 = __builtin_wasm_max_f32((maximum - value3), 0.0f);
    store<F32>(arg2, 1692, maximum3);
    maximum4 = __builtin_wasm_max_f32((maximum2 - value3), 0.0f);
    store<F32>(arg2, 1684, maximum4);
    maximum5 = __builtin_wasm_max_f32((maximum3 + -6.0f), 0.0f);
    store<F32>(arg2, 1732, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 + -6.0f), 0.0f);
    store<F32>(arg2, 1724, maximum6);
    value3 = ((((((value3 + ((value4 + 0.0f) + 6.0f)) + 6.0f) + value10) + 6.0f) + value6) + 15.0f) + value14;
    store<F32>(arg2, 1556, value3);
    store<F32>(arg2, 1548, value3);
    store<F32>(arg2, 1540, value3);
    value3 = __builtin_wasm_max_f32((maximum5 - value10), 0.0f);
    store<F32>(arg2, 1772, value3);
    maximum7 = __builtin_wasm_max_f32((maximum6 - value10), 0.0f);
    store<F32>(arg2, 1764, maximum7);
    value3 = __builtin_wasm_max_f32((value3 + -6.0f), 0.0f);
    store<F32>(arg2, 1812, value3);
    maximum8 = __builtin_wasm_max_f32((maximum7 + -6.0f), 0.0f);
    store<F32>(arg2, 1804, maximum8);
    value3 = __builtin_wasm_max_f32((value3 - value6), 0.0f);
    store<F32>(arg2, 1852, value3);
    maximum9 = __builtin_wasm_max_f32((maximum8 - value6), 0.0f);
    store<F32>(arg2, 1844, maximum9);
    store<F32>(arg2, 1892, (__builtin_wasm_max_f32((value3 + -15.0f), 0.0f)));
    store<F32>(arg2, 1884, (__builtin_wasm_max_f32((maximum9 + -15.0f), 0.0f)));
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value12) ? value12 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value9) ? value9 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value8) ? value8 : value3), 0.0f);
    value3 = U32(value3 < value13) ? value13 : value3;
    store<F32>(arg2, 1552, value3);
    store<F32>(arg2, 1544, value3);
    store<F32>(arg2, 1536, value3);
    if (load<U8>(arg2, 1920)) goto done2;
    store<U8>(arg2, 1920, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value19, 0));
    store<U64>(arg1, 16, load<U64>(value19, 16));
    store<U64>(arg1, 8, load<U64>(value19, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 1980
U32 recordwriters1980(U32 input) {
    U32 value1 = 0, word0, word1;
    input = recordwriters1190(input);
    word1 = load<U32>(input, 0);
    store<U32>(input, 4, recordreaders638(word1, 6579936u));
    word0 = load<U32>(input, 0);
    value1 = recordreaders638(word0, 6579732u);
    store<U64>(input, 16, 0ull);
    store<U32>(input, 12, 512u);
    store<U32>(input, 8, value1);
    store<U64>(input, 24, 0ull);
    store<U64>(input, 32, 0ull);
    return input;
}

// 原函式 1991
void recordwriters1991(U32 arg1, U32 arg2) {
    store<U32>(arg2, 0, 4294966302u);
    store<U32>(arg2, 40, load<U32>(arg1, 4));
}

// 原函式 2001
void recordwriters2001(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 1228) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 2004
void recordwriters2004(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    if (!load<U8>(arg2, 912)) {
        value5 = load<F32>(arg3, 0);
        value6 = load<F32>(arg3, 8);
        value3 = load<F32>(arg3, 4);
        value4 = load<F32>(arg3, 12);
        store<U8>(arg2, 912, 1u);
        store<U64>(arg2, 904, 4776067405951598592ull);
        store<U64>(arg2, 896, 4776067405951598592ull);
        store<U64>(arg2, 888, 4776067405951598592ull);
        store<F32>(arg2, 884, value4);
        store<F32>(arg2, 876, value3);
        store<U64>(arg2, 864, 1097859072ull);
        store<U64>(arg2, 856, 1097859072ull);
        store<U64>(arg2, 848, 1097859072ull);
        store<F32>(arg2, 844, value4);
        store<F32>(arg2, 836, value3);
        store<U64>(arg2, 824, 4776067405962117120ull);
        store<U64>(arg2, 816, 4776067405962117120ull);
        store<U64>(arg2, 808, 4776067405962117120ull);
        store<F32>(arg2, 804, value4);
        store<F32>(arg2, 796, value3);
        store<U64>(arg2, 784, 1112014848ull);
        store<U64>(arg2, 776, 1112014848ull);
        store<U64>(arg2, 768, 1112014848ull);
        store<F32>(arg2, 764, value4);
        store<F32>(arg2, 760, value6);
        store<F32>(arg2, 756, value3);
        store<F32>(arg2, 752, value5);
        store<U64>(arg2, 744, 4776067405968130048ull);
        store<U64>(arg2, 736, 4776067405968130048ull);
        store<U64>(arg2, 728, 4776067405968130048ull);
        maximum = __builtin_wasm_max_f32((value6 + -50.0f), 0.0f);
        store<F32>(arg2, 800, maximum);
        maximum2 = __builtin_wasm_max_f32((value5 + -50.0f), 0.0f);
        store<F32>(arg2, 792, maximum2);
        maximum3 = __builtin_wasm_max_f32((maximum + -355.0f), 0.0f);
        store<F32>(arg2, 840, maximum3);
        maximum4 = __builtin_wasm_max_f32((maximum2 + -355.0f), 0.0f);
        store<F32>(arg2, 832, maximum4);
        store<F32>(arg2, 880, (__builtin_wasm_max_f32((maximum3 + -15.0f), 0.0f)));
        store<F32>(arg2, 872, (__builtin_wasm_max_f32((maximum4 + -15.0f), 0.0f)));
    }
    arg2 = arg2 + 728u;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
}

// 原函式 2005
void recordwriters2005(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 maximum5;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 real0, real1, real2;
    U64 value35 = 0, value36 = 0;
    frame = clientmem::pushframe(208);
    value4 = arg2 + 1232u;
    if (load<U8>(arg2, 1656)) goto done2;
    store<U64>(frame, 176, load<U64>(arg3, 8));
    store<U64>(frame, 168, load<U64>(arg3, 0));
    store<U64>(frame, 160, load<U64>(arg3, 8));
    store<U64>(frame, 152, load<U64>(arg3, 0));
    value7 = paths389(arg2);
    value8 = load<F32>(arg2, 40);
    real1 = load<F32>(frame, 180);
    value9 = load<F32>(arg2, 44);
    value18 = F32((F64(value9) * 1.4));
    value6 = __builtin_wasm_max_f32((real1 - value18), 0.0f);
    store<F32>(frame, 180, value6);
    store<U64>(frame, 144, load<U64>(frame, 176));
    value6 = __builtin_wasm_max_f32((value6 + -2.0f), 0.0f);
    store<F32>(frame, 180, value6);
    store<U64>(frame, 128, load<U64>(frame, 176));
    real1 = load<F32>(frame, 172) - value18;
    value5 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 136, load<U64>(frame, 168));
    value5 = __builtin_wasm_max_f32((value5 + -2.0f), 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 120, load<U64>(frame, 168));
    recordwriters2004((frame + 184u), (arg2 + 56u), (frame + 168u));
    store<U64>(frame, 112, load<U64>(frame, 200));
    store<U64>(frame, 104, load<U64>(frame, 192));
    value16 = load<F32>(frame, 204);
    value6 = __builtin_wasm_max_f32((value6 - value16), 0.0f);
    store<F32>(frame, 180, value6);
    store<U64>(frame, 88, load<U64>(frame, 176));
    store<U64>(frame, 96, load<U64>(frame, 184));
    value10 = load<F32>(frame, 188);
    value5 = __builtin_wasm_max_f32((value5 - value10), 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 80, load<U64>(frame, 168));
    value5 = __builtin_wasm_max_f32((value5 + -4.0f), 0.0f);
    store<F32>(frame, 172, value5);
    maximum = __builtin_wasm_max_f32((value6 + -4.0f), 0.0f);
    store<F32>(frame, 180, maximum);
    value11 = load<F32>(frame, 192);
    value6 = load<F32>(frame, 200);
    value21 = load<F32>(frame, 184);
    value17 = load<F32>(frame, 196);
    store<U64>(frame, 192, load<U64>(frame, 176));
    store<U64>(frame, 184, load<U64>(frame, 168));
    value19 = paths389((arg2 + 980u));
    value22 = load<F32>(arg2, 1020);
    real1 = maximum;
    value23 = load<F32>(arg2, 1024);
    value12 = F32((F64(value23) * 1.4));
    maximum2 = __builtin_wasm_max_f32((real1 - value12), 0.0f);
    store<F32>(frame, 180, maximum2);
    store<U64>(frame, 72, load<U64>(frame, 176));
    value5 = __builtin_wasm_max_f32((value5 - value12), 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 64, load<U64>(frame, 168));
    value24 = paths389((arg2 + 1028u));
    value25 = load<F32>(arg2, 1068);
    real1 = maximum2;
    value26 = load<F32>(arg2, 1072);
    value13 = F32((F64(value26) * 1.4));
    maximum3 = __builtin_wasm_max_f32((real1 - value13), 0.0f);
    store<F32>(frame, 180, maximum3);
    store<U64>(frame, 56, load<U64>(frame, 176));
    value5 = __builtin_wasm_max_f32((value5 - value13), 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 48, load<U64>(frame, 168));
    value27 = paths389((arg2 + 1076u));
    value28 = load<F32>(arg2, 1116);
    real1 = maximum3;
    value29 = load<F32>(arg2, 1120);
    value14 = F32((F64(value29) * 1.4));
    maximum4 = __builtin_wasm_max_f32((real1 - value14), 0.0f);
    store<F32>(frame, 180, maximum4);
    store<U64>(frame, 40, load<U64>(frame, 176));
    value5 = __builtin_wasm_max_f32((value5 - value14), 0.0f);
    store<F32>(frame, 172, value5);
    store<U64>(frame, 32, load<U64>(frame, 168));
    value30 = paths389((arg2 + 1124u));
    value31 = load<F32>(arg2, 1164);
    real1 = maximum4;
    value32 = load<F32>(arg2, 1168);
    value15 = F32((F64(value32) * 1.4));
    maximum5 = __builtin_wasm_max_f32((real1 - value15), 0.0f);
    store<F32>(frame, 180, maximum5);
    store<U64>(frame, 24, load<U64>(frame, 176));
    store<F32>(frame, 180, (__builtin_wasm_max_f32((maximum5 + -4.0f), 0.0f)));
    store<U64>(frame, 8, load<U64>(frame, 176));
    value5 = __builtin_wasm_max_f32((value5 - value15), 0.0f);
    store<F32>(frame, 172, value5);
    value35 = load<U64>(frame, 168);
    store<F32>(frame, 172, (__builtin_wasm_max_f32((value5 + -4.0f), 0.0f)));
    store<U64>(frame, 16, value35);
    store<U64>(frame, 0, load<U64>(frame, 168));
    arg3 = arg2 + 1176u;
    buffers1999(arg3);
    value20 = paths389(arg3);
    value33 = load<F32>(arg2, 1216);
    value5 = (value18 + 0.0f) + 2.0f;
    real1 = ((((((value16 + value5) + 4.0f) + value12) + value13) + value14) + value15) + 4.0f;
    value34 = load<F32>(arg2, 1220);
    value16 = F32((F64(value34) * 1.4));
    store<F32>(arg2, 1252, (real1 + value16));
    store<F32>(arg2, 1244, ((((((((value5 + value17) + 4.0f) + value12) + value13) + value14) + value15) + 4.0f) + value16));
    store<F32>(arg2, 1236, ((((((((value5 + value10) + 4.0f) + value12) + value13) + value14) + value15) + 4.0f) + value16));
    real0 = value6;
    real1 = value7;
    value5 = value9 * value8;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value17 = real1 + (F32(S32((word2 << 1))));
    value10 = U32(value17 > 0.0f) ? value17 : 0.0f;
    value5 = __builtin_wasm_max_f32((U32(value6 > value10) ? real0 : value10), 0.0f);
    real0 = value19;
    value6 = value23 * value22;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done5;
    }
    word1 = 2147483648u;
done5:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = U32(value5 < value6) ? value6 : value5;
    real0 = value24;
    value5 = value26 * value25;
    value5 = value5 + value5;
    real1 = value5;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done7;
    }
    word1 = 2147483648u;
done7:;
    value5 = real0 + (F32(S32((word1 << 1))));
    value8 = U32(value5 > value7) ? value5 : value7;
    real0 = value27;
    value7 = value29 * value28;
    value7 = value7 + value7;
    real1 = value7;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done9;
    }
    word1 = 2147483648u;
done9:;
    value7 = real0 + (F32(S32((word1 << 1))));
    value9 = U32(value7 > value8) ? value7 : value8;
    real0 = value30;
    value8 = value32 * value31;
    value8 = value8 + value8;
    real1 = value8;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value8);
        goto done11;
    }
    word1 = 2147483648u;
done11:;
    value8 = real0 + (F32(S32((word1 << 1))));
    value19 = __builtin_wasm_max_f32((U32(value8 > value9) ? value8 : value9), 0.0f);
    word0 = arg2;
    real1 = value20;
    value9 = value34 * value33;
    value9 = value9 + value9;
    real2 = value9;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value9);
        goto done13;
    }
    word2 = 2147483648u;
done13:;
    value9 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 1248, (U32(value9 > value19) ? value9 : value19));
    value11 = __builtin_wasm_max_f32((U32(value10 < value11) ? value11 : value10), 0.0f);
    value11 = U32(value6 > value11) ? value6 : value11;
    value11 = U32(value5 > value11) ? value5 : value11;
    value11 = U32(value7 > value11) ? value7 : value11;
    value11 = __builtin_wasm_max_f32((U32(value8 > value11) ? value8 : value11), 0.0f);
    store<F32>(arg2, 1240, (U32(value9 > value11) ? value9 : value11));
    value10 = __builtin_wasm_max_f32((U32(value10 < value21) ? value21 : value10), 0.0f);
    value10 = U32(value6 > value10) ? value6 : value10;
    value10 = U32(value5 > value10) ? value5 : value10;
    value10 = U32(value7 > value10) ? value7 : value10;
    value10 = __builtin_wasm_max_f32((U32(value8 > value10) ? value8 : value10), 0.0f);
    store<F32>(arg2, 1232, (U32(value9 > value10) ? value9 : value10));
    value35 = load<U64>(frame, 160);
    value36 = load<U64>(frame, 152);
    store<F32>(arg2, 1292, value18);
    store<F32>(arg2, 1288, value17);
    store<F32>(arg2, 1284, value18);
    store<F32>(arg2, 1280, value17);
    store<F32>(arg2, 1276, value18);
    store<F32>(arg2, 1272, value17);
    store<U64>(arg2, 1256, value36);
    store<U64>((arg2 + 1264u), 0u, value35);
    store<U64>(arg2, 1296, load<U64>(frame, 136));
    store<U64>((arg2 + 1304u), 0u, load<U64>(frame, 144));
    store<U64>(arg2, 1328, 4611686018427387904ull);
    store<U64>(arg2, 1320, 4611686018427387904ull);
    store<U64>(arg2, 1312, 4611686018427387904ull);
    store<U64>((arg2 + 1344u), 0u, load<U64>(frame, 128));
    store<U64>(arg2, 1336, load<U64>(frame, 120));
    store<U64>((arg2 + 1368u), 0u, load<U64>(frame, 112));
    store<U64>((arg2 + 1360u), 0u, load<U64>(frame, 104));
    store<U64>(arg2, 1352, load<U64>(frame, 96));
    store<U64>(arg2, 1376, load<U64>(frame, 80));
    store<U64>((arg2 + 1384u), 0u, load<U64>(frame, 88));
    store<U64>(arg2, 1392, 4647714815446351872ull);
    store<U64>(arg2, 1400, 4647714815446351872ull);
    store<U64>(arg2, 1408, 4647714815446351872ull);
    value35 = load<U64>(frame, 192);
    value36 = load<U64>(frame, 184);
    store<F32>(arg2, 1432, value6);
    store<F32>(arg2, 1436, value12);
    store<F32>(arg2, 1440, value6);
    store<F32>(arg2, 1444, value12);
    store<F32>(arg2, 1448, value6);
    store<F32>(arg2, 1452, value12);
    store<U64>(arg2, 1416, value36);
    store<U64>((arg2 + 1424u), 0u, value35);
    store<U64>(arg2, 1456, load<U64>(frame, 64));
    store<U64>((arg2 + 1464u), 0u, load<U64>(frame, 72));
    store<F32>(arg2, 1472, value5);
    store<F32>(arg2, 1476, value13);
    store<F32>(arg2, 1480, value5);
    store<F32>(arg2, 1484, value13);
    store<F32>(arg2, 1488, value5);
    store<F32>(arg2, 1492, value13);
    value35 = load<U64>(frame, 56);
    value36 = load<U64>(frame, 48);
    store<F32>(arg2, 1512, value7);
    store<F32>(arg2, 1516, value14);
    store<F32>(arg2, 1520, value7);
    store<F32>(arg2, 1524, value14);
    store<F32>(arg2, 1528, value7);
    store<F32>(arg2, 1532, value14);
    store<U64>((arg2 + 1504u), 0u, value35);
    store<U64>(arg2, 1496, value36);
    store<U64>((arg2 + 1544u), 0u, load<U64>(frame, 40));
    store<U64>(arg2, 1536, load<U64>(frame, 32));
    store<F32>(arg2, 1552, value8);
    store<F32>(arg2, 1556, value15);
    store<F32>(arg2, 1560, value8);
    store<F32>(arg2, 1564, value15);
    store<F32>(arg2, 1568, value8);
    store<F32>(arg2, 1572, value15);
    value35 = load<U64>(frame, 24);
    value36 = load<U64>(frame, 16);
    store<U64>(arg2, 1592, 4647714815446351872ull);
    store<U64>(arg2, 1600, 4647714815446351872ull);
    store<U64>(arg2, 1608, 4647714815446351872ull);
    store<U64>((arg2 + 1584u), 0u, value35);
    store<U64>(arg2, 1576, value36);
    store<U64>((arg2 + 1624u), 0u, load<U64>(frame, 8));
    store<U64>(arg2, 1616, load<U64>(frame, 0));
    store<F32>(arg2, 1632, value9);
    store<F32>(arg2, 1636, value16);
    store<F32>(arg2, 1640, value9);
    store<F32>(arg2, 1644, value16);
    store<F32>(arg2, 1648, value9);
    store<F32>(arg2, 1652, value16);
    if (load<U8>(arg2, 1656)) goto done2;
    store<U8>(arg2, 1656, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 208);
}

// 原函式 2006
void recordwriters2006(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1, real2;
    value3 = load<U32>(arg1, 0);
    value2 = load<U32>(value3, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(value3, 4) + (value2 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value2, 32, load<U64>(value4, 8));
    store<U64>(value2, 24, load<U64>(value4, 0));
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value2, 56, 4728779608739020800ull);
    store<U64>(value2, 48, 4728779608739020800ull);
    store<U64>(value2, 40, 4728779608739020800ull);
    value2 = load<U32>(value3, 12);
    real1 = load<F32>(value2, 0);
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 16);
    store<F32>(value2, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8);
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value2, 4, (load<F32>(value2, 4) + 20.0f));
    store<F32>(value2, 20, (load<F32>(value2, 20) + 20.0f));
    store<F32>(value2, 12, (load<F32>(value2, 12) + 20.0f));
    value2 = load<U32>(value3, 8);
    real1 = load<F32>(value2, 4) + -20.0f;
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 12) + -20.0f;
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(value2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(value2, 4) + (arg1 * 40u);
    value3 = load<U32>(value2, 8);
    store<U64>(arg1, 32, load<U64>(value3, 8));
    store<U64>(arg1, 24, load<U64>(value3, 0));
    value6 = paths389(arg2);
    value5 = load<F32>(arg2, 40);
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    value3 = word0 + (load<U32>(word1, 0) * 40u);
    value8 = load<F32>(arg2, 44);
    value7 = F32((F64(value8) * 1.4));
    store<F32>(value3, 60, value7);
    store<F32>(value3, 52, value7);
    store<F32>(value3, 44, value7);
    word0 = value3;
    real1 = value6;
    value5 = value8 * value5;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value6 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value6);
    store<F32>(value3, 48, value6);
    store<F32>(value3, 40, value6);
    arg1 = load<U32>(value2, 12);
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + value7));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + value7));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + value7));
    value5 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value5 < value6) ? value6 : value5));
    value5 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value5 < value6) ? value6 : value5));
    value5 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value5 < value6) ? value6 : value5));
    arg1 = load<U32>(value2, 8);
    real1 = load<F32>(arg1, 4) - value7;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value7;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 2008
void recordwriters2008(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 frame = 0, value15 = 0, value16 = 0;
    frame = clientmem::pushframe(48);
    value15 = arg2 + 28u;
    if (load<U8>(arg2, 132)) goto done2;
    value16 = load<U32>(arg2, 12);
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 8);
    value9 = load<F32>(arg3, 4);
    value3 = load<F32>(5636012u, 0);
    value11 = load<F32>(arg3, 12);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value11 + -10.0f), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value9 + -10.0f), 0.0f)));
    value6 = __builtin_wasm_max_f32((value5 + -10.0f), 0.0f);
    value3 = (value3 + 10.0f) * 3.0f;
    store<F32>(frame, 40, (U32(value3 > value6) ? value6 : value3));
    value6 = __builtin_wasm_max_f32((value4 + -10.0f), 0.0f);
    store<F32>(frame, 32, (U32(value3 > value6) ? value6 : value3));
    buffers1443((frame + 8u), value16, (frame + 32u));
    value6 = load<F32>(frame, 8);
    value12 = load<F32>(frame, 16);
    value13 = load<F32>(frame, 24);
    value7 = load<F32>(frame, 12);
    value10 = load<F32>(frame, 20);
    value8 = load<F32>(frame, 28);
    store<U64>(arg2, 124, 4728779608739020800ull);
    store<U64>(arg2, 116, 4728779608739020800ull);
    store<U64>(arg2, 108, 4728779608739020800ull);
    store<F32>(arg2, 100, value5);
    store<F32>(arg2, 92, value4);
    value8 = value8 + 10.0f;
    store<F32>(arg2, 88, value8);
    value10 = value10 + 10.0f;
    store<F32>(arg2, 80, value10);
    value7 = value7 + 10.0f;
    store<F32>(arg2, 72, value7);
    store<F32>(arg2, 64, value11);
    store<F32>(arg2, 60, value5);
    store<F32>(arg2, 56, value9);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 104, (__builtin_wasm_max_f32((value11 - value8), 0.0f)));
    store<F32>(arg2, 96, (__builtin_wasm_max_f32((value9 - value7), 0.0f)));
    value4 = (U32(value3 > value13) ? value13 : value3) + 10.0f;
    store<F32>(arg2, 84, value4);
    value5 = (U32(value3 > value12) ? value12 : value3) + 10.0f;
    store<F32>(arg2, 76, value5);
    value3 = (U32(value3 > value6) ? value6 : value3) + 10.0f;
    store<F32>(arg2, 68, value3);
    store<F32>(arg2, 48, ((value8 + 0.0f) + 20.0f));
    store<F32>(arg2, 40, ((value10 + 0.0f) + 20.0f));
    store<F32>(arg2, 32, ((value7 + 0.0f) + 20.0f));
    store<F32>(arg2, 44, (U32(value4 > 0.0f) ? value4 : 0.0f));
    store<F32>(arg2, 36, (U32(value5 > 0.0f) ? value5 : 0.0f));
    store<F32>(arg2, 28, (U32(value3 > 0.0f) ? value3 : 0.0f));
    if (load<U8>(arg2, 132)) goto done2;
    store<U8>(arg2, 132, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value15, 0));
    store<U64>(arg1, 16, load<U64>(value15, 16));
    store<U64>(arg1, 8, load<U64>(value15, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 2009
U32 recordwriters2009() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    F64 value4 = 0;
    clientstate::ensurediscovery();
    value1 = clientstate::discoveryactive::get();
    if (value1) {
        worldactive2 = load<U8>(clientmem::worldactive, 0);
        worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
        value2 = load<U8>(worldbase2, 12);
        if (!value2) {
            return 0u;
        }
        value3 = load<U32>(worldbase2, 1396);
        recordwriters480();
        value0 = 0u;
        if ((U32(load<U8>(5661164u, 0)) & 1u)) goto done6;
        recordwriters480();
        if ((U32(load<U8>(5661164u, 0)) & 2u)) goto done6;
        recordwriters480();
        if ((U32(load<U8>(5661164u, 0)) & 4u)) goto done6;
        recordwriters480();
        if ((U32(load<U8>(5661164u, 0)) & 8u)) goto done6;
        recordwriters480();
        if ((U32(load<U8>(5661164u, 0)) & 16u)) goto done6;
        recordwriters480();
        return 0u;
    done6:;
        value4 = load<F64>((value2 ? (value3 + 504u) : 0u), 32u);
        recordwriters480();
        value3 = recordreaders2007((value1 ? 5650728u : 0u), value4, 0u);
        recordwriters480();
        if (load<U8>(5661296u, 0)) {
            if (load<F64>(5661288u, 0) > value4) goto done7;
        }
        recordwriters480();
        value0 = (U32(load<U8>(5661164u, 0)) >> 1) & 1u;
    done7:;
        recordwriters480();
        value1 = 0u;
        if (load<U8>(5661296u, 0)) {
            if (load<F64>(5661288u, 0) > value4) goto done9;
        }
        recordwriters480();
        value1 = (U32(load<U8>(5661164u, 0)) >> 2) & 1u;
    done9:;
        recordwriters480();
        value2 = 0u;
        if (load<U8>(5661296u, 0)) {
            if (load<F64>(5661288u, 0) > value4) goto done11;
        }
        recordwriters480();
        value2 = (U32(load<U8>(5661164u, 0)) >> 3) & 1u;
    done11:;
        recordwriters480();
        if (load<U8>(5661296u, 0)) {
            word0 = 1u;
            if (load<F64>(5661288u, 0) > value4) goto done13;
        }
        recordwriters480();
        word0 = (U32(load<U8>(5661164u, 0)) >> 4) & 1u;
    done13:;
        value0 = U32((word0 + (((value0 + value3) + value1) + value2)) > 1u);
        recordwriters480();
    }
    return value0;
}

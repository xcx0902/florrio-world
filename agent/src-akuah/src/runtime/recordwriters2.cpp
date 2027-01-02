#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 934
void recordwriters934(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F64 value8 = 0;
    value4 = load<U32>(arg1, 0);
    if (value4) {
        do {
            value5 = load<U32>(value4, 8);
            value2 = value5;
            word0 = value2;
            value6 = load<U32>(value4, 4);
            if (value6 != arg2) goto done7;
            do {
                value2 = load<U32>(value2, 20);
                if (!(value5 != value2)) goto branch9;
            } while (arg2 != value2);
        branch9:;
            if (value2 == value5) goto done7;
            value3 = value5;
            goto done6;
        done7:;
            value2 = value6;
            if (arg2 == value5) {
                do {
                    value2 = load<U32>(value2, 20);
                    if (!(value6 != value2)) goto branch12;
                } while (arg2 != value2);
            branch12:;
                value3 = arg2;
                if (value2 != value6) goto done6;
            }
            value7 = load<U32>(value4, 16);
            value2 = value7;
            word0 = value2;
            value3 = load<U32>(value4, 12);
            if (value3 != arg2) goto done13;
            do {
                value2 = load<U32>(value2, 20);
                if (!(value7 != value2)) goto branch15;
            } while (arg2 != value2);
        branch15:;
            if (value2 == value7) goto done13;
            value3 = value5;
            goto done6;
        done13:;
            value2 = value3;
            if (arg2 != value7) goto done5;
            do {
                value2 = load<U32>(value2, 20);
                value7 = value2 == value3;
                if (!(!value7)) goto branch17;
            } while (arg2 != value2);
        branch17:;
            value3 = value5;
            if (value7) goto done5;
        done6:;
            value8 = load<F64>(value6, 0);
            if (U32(value8 != 0.0) & U32(value8 != 1.0)) goto done18;
            value8 = load<F64>(value3, 0);
            if (U32(value8 != 0.0) & U32(value8 != 1.0)) goto done18;
            word0 = load<U32>(value6, 16);
            value3 = load<U32>(word0, 32);
            value2 = value3;
            word0 = value2;
            do {
                if (!load<U8>(value2, 88)) {
                    store<U8>(value2, 88, 1u);
                    store<U32>(value3, 192, (load<U32>(value3, 192) + 1u));
                }
                value2 = load<U32>(value2, 64);
                word0 = value2;
            } while (load<F64>(word0, 0) != 1.0);
        done18:;
            value3 = load<U32>(value4, 12);
            value8 = load<F64>(value3, 0);
            if (U32(value8 != 0.0) & U32(value8 != 1.0)) goto done21;
            word0 = load<U32>(value4, 16);
            value8 = load<F64>(word0, 0);
            if (U32(value8 != 0.0) & U32(value8 != 1.0)) goto done21;
            word0 = load<U32>(value3, 16);
            value3 = load<U32>(word0, 32);
            value2 = value3;
            word0 = value2;
            do {
                if (!load<U8>(value2, 88)) {
                    store<U8>(value2, 88, 1u);
                    store<U32>(value3, 192, (load<U32>(value3, 192) + 1u));
                }
                value2 = load<U32>(value2, 64);
                word0 = value2;
            } while (load<F64>(word0, 0) != 1.0);
        done21:;
            value2 = load<U32>(value4, 0);
            store<U32>(arg1, 0, value2);
            goto done4;
        done5:;
            value2 = load<U32>(value4, 0);
            arg1 = value4;
        done4:;
            value4 = value2;
        } while (value4);
    }
}

// 原函式 935
U32 recordwriters935(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, value10 = 0, decimal0, decimal1;
    U32 value11 = 0, value12 = 0, word0;
    F32 value13 = 0, value14 = 0, real1;
    decimal0 = load<F64>(arg1, 24);
    value2 = load<F64>(arg1, 8);
    value5 = decimal0 - value2;
    decimal1 = load<F64>(arg2, 0);
    value4 = load<F64>(arg1, 0);
    value8 = decimal1 - value4;
    value3 = value5 * value8;
    value13 = F32(value3);
    value6 = load<F64>(arg1, 16) - value4;
    value9 = load<F64>(arg2, 8) - value2;
    value7 = value6 * value9;
    value14 = F32(value7);
    word0 = __builtin_fabsf(value14) <= 1.1920928955078125e-07f;
    if (word0 & U32(__builtin_fabsf(value13) <= 1.1920928955078125e-07f)) goto done3;
    value11 = __builtin_bit_cast(U32, value14);
    value12 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
    word0 = value12;
    value11 = __builtin_bit_cast(U32, value13);
    value11 = U32(S32(value11) < 0) ? (0u - (value11 & 2147483647u)) : value11;
    if (U32(S32(word0) < S32((value11 + 2u))) & U32(S32(value11) < S32((value12 + 2u)))) goto done3;
    decimal0 = value7 - value3;
    goto done2;
done3:;
    decimal0 = 0.0;
done2:;
    value3 = decimal0;
    value10 = load<F64>(arg2, 24) - value2;
    value2 = value6 * value10;
    value14 = F32(value2);
    word0 = __builtin_fabsf(value14) <= 1.1920928955078125e-07f;
    value4 = load<F64>(arg2, 16) - value4;
    value7 = value5 * value4;
    value13 = F32(value7);
    real1 = value13;
    if (word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f)) goto done5;
    arg2 = __builtin_bit_cast(U32, value14);
    value11 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    word0 = value11;
    arg2 = __builtin_bit_cast(U32, value13);
    arg2 = U32(S32(arg2) < 0) ? (0u - (arg2 & 2147483647u)) : arg2;
    if (U32(S32(word0) < S32((arg2 + 2u))) & U32(S32(arg2) < S32((value11 + 2u)))) goto done5;
    decimal0 = value2 - value7;
    goto done4;
done5:;
    decimal0 = 0.0;
done4:;
    value2 = decimal0;
    arg2 = 4294967295u;
    if ((value3 * value2) < 0.0) goto done6;
    if (value3 != 0.0) {
        return U32(value3 < 0.0);
    }
    if (value2 != 0.0) {
        return U32(value2 < 0.0);
    }
    arg2 = 2u;
    value2 = (value6 * value8) + (value5 * value9);
    decimal0 = value2;
    value3 = (value6 * value4) + (value5 * value10);
    if (U32(decimal0 == 0.0) & U32(value3 < 0.0)) goto done6;
    if (U32(value3 == 0.0) & U32(value2 < 0.0)) goto done6;
    store<U8>(arg1, 226, 1u);
    arg2 = 4294967295u;
done6:;
    return arg2;
}

// 原函式 939
void recordwriters939(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, word0;
    F32 value7 = 0, value8 = 0, value9 = 0, real1, real0, real2;
    F64 value10 = 0, value11 = 0, value12 = 0;
    value6 = stackptr + 4294967232u;
    stackptr = value6;
    recordwriters1401(arg2, arg3, arg4, (value6 + 56u));
    value7 = load<F32>(value6, 60);
    value8 = load<F32>(value6, 56);
    if (value8 != 0.0f) goto done2;
    if (value7 != 0.0f) goto done2;
    word0 = value6;
    if (__builtin_fabsf(arg3) <= 0.000244140625f) {
        arg3 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        real2 = load<F32>(arg2, 16);
        value8 = real2 - load<F32>(arg2, 0);
        store<F32>(value6, 56, value8);
        real1 = arg3 - value7;
        goto done4;
    }
    if ((__builtin_fabsf((1.0f - arg3))) <= 0.000244140625f) {
        arg3 = load<F32>(arg2, 12);
        value7 = load<F32>(arg2, 28);
        real2 = load<F32>(arg2, 24);
        value8 = real2 - load<F32>(arg2, 8);
        store<F32>(value6, 56, value8);
        real1 = value7 - arg3;
        goto done4;
    }
    recordwriters716(arg2, value6, arg3);
    arg3 = load<F32>(value6, 28);
    value7 = arg3 - load<F32>(value6, 20);
    store<F32>(value6, 60, value7);
    value9 = load<F32>(value6, 24);
    value8 = value9 - load<F32>(value6, 16);
    store<F32>(value6, 56, value8);
    if (value8 != 0.0f) goto done3;
    if (value7 != 0.0f) goto done3;
    value8 = value9 - load<F32>(value6, 8);
    store<F32>(value6, 56, value8);
    arg2 = value6;
    real1 = arg3 - load<F32>(value6, 12);
done4:;
    value7 = real1;
    store<F32>(word0, 60, real1);
done3:;
    if (value8 != 0.0f) goto done2;
    if (value7 != 0.0f) goto done2;
    real0 = load<F32>(arg2, 24);
    value8 = real0 - load<F32>(arg2, 0);
    real0 = load<F32>(arg2, 28);
    value7 = real0 - load<F32>(arg2, 4);
done2:;
    arg3 = load<F32>(arg1, 0);
    value10 = F64(value8);
    value11 = F64(value7);
    value12 = F64(arg3) / (__builtin_sqrt(((value10 * value10) + (value11 * value11))));
    value7 = F32((value12 * value10));
    value8 = F32((value12 * value11));
    value9 = (value7 - value7) * value8;
    if (value9 == value9) {
        if (value7 != 0.0f) goto done7;
        if (value8 != 0.0f) goto done7;
    }
    value8 = 0.0f;
    value7 = arg3;
done7:;
    store<F32>(value6, 56, value7);
    store<F32>(value6, 60, value8);
    arg3 = F32(S32(load<U32>(arg1, 1320)));
    store<F32>(arg5, 0, ((arg3 * value8) + load<F32>(arg4, 0)));
    store<F32>(arg5, 4, (load<F32>(arg4, 4) - (arg3 * value7)));
    if (arg6) {
        store<U64>(arg6, 0, load<U64>(value6, 56));
    }
    clientmem::popframe(value6, 64);
}

// 原函式 940
void recordwriters940(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, real0, real1, real2;
    F32 real3, real4;
    U32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    U32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, word0;
    U32 word2, word4;
    U64 value28 = 0, wide1;
    value18 = stackptr + 4294967232u;
    stackptr = value18;
    if (U32(load<U8>(arg2, 89)) == 1u) {
        store<U64>(arg1, 0, load<U64>(arg2, 60));
        store<U64>(arg1, 8, load<U64>(arg2, 68));
        goto done3;
    }
    value17 = load<U32>(arg2, 56);
    if (!value17) {
        store<U64>(arg1, 0, 0ull);
        store<U64>(arg1, 8, 0ull);
        goto done3;
    }
    if (!load<U32>(arg2, 40)) goto done2;
    value24 = load<U32>(arg2, 44);
    value22 = load<U32>(arg2, 52);
    value25 = value22 + value17;
    value17 = load<U32>(arg2, 36);
    value10 = load<F32>(value17, 0);
    value8 = value10;
    real0 = value8;
    value11 = load<F32>(value17, 4);
    value9 = value11;
    real0 = value9;
repeat6:;
    switch (U32(load<U8>(value22, 0))) {
        case 0: goto done21;
        case 1: goto done20;
        case 2: goto done19;
        case 3: goto done18;
        case 4: goto done17;
        case 5: goto done15;
        default: goto done2;
    }
done21:;
    store<U64>(value18, 0, load<U64>(value17, 0));
    value19 = 0u;
    goto done13;
done20:;
    store<U64>(value18, 0, load<U64>(value17, 0));
    value19 = 0u;
    goto done13;
done19:;
    value19 = 0u;
    word0 = 0u;
    arg2 = value17 - 8u;
    real1 = load<F32>(arg2, 0);
    value4 = load<F32>(value17, 0);
    value2 = real1 - value4;
    value20 = value2 < 0.0f;
    value3 = value20 ? (-value2) : value2;
    real1 = value3;
    value2 = (value2 - value4) + load<F32>(value17, 8);
    value2 = value20 ? (-value2) : value2;
    real2 = value2;
    if (real1 >= real2) goto done22;
    word0 = 0u;
    if (value3 == 0.0f) goto done22;
    word0 = 0u;
    if (value2 == 0.0f) goto done22;
    word0 = 0u;
    value2 = value3 / value2;
    real1 = value2;
    if (!U32(U32(real1 > 0.0f) | U32(value2 < 0.0f))) goto done22;
    store<F32>(value18, 48, value2);
    word0 = 1u;
done22:;
    value20 = word0;
    value21 = value17 - 4u;
    real0 = load<F32>(value21, 0);
    value4 = load<F32>(value17, 4);
    value2 = real0 - value4;
    value23 = value2 < 0.0f;
    value3 = value23 ? (-value2) : value2;
    real0 = value3;
    value2 = (value2 - value4) + load<F32>(value17, 12);
    value2 = value23 ? (-value2) : value2;
    real1 = value2;
    if (real0 >= real1) goto done23;
    if (value3 == 0.0f) goto done23;
    if (value2 == 0.0f) goto done23;
    value2 = value3 / value2;
    real0 = value2;
    if (!U32(U32(real0 > 0.0f) | U32(value2 < 0.0f))) goto done23;
    store<F32>(((value18 + 48u) | (value20 << 2)), 0u, value2);
    value19 = 1u;
done23:;
    value19 = value19 + value20;
    if (!value19) goto done24;
    value4 = load<F32>(value21, 0);
    value5 = load<F32>(value17, 12);
    value2 = load<F32>(value17, 4);
    real1 = load<F32>(arg2, 0);
    value3 = load<F32>(value17, 0);
    value28 = load<U64>(arg2, 0);
    value7 = __builtin_bit_cast(F32, U32(value28));
    value6 = value3 - value7;
    real3 = (load<F32>(value17, 8) - (value3 + value3)) + value7;
    value3 = load<F32>(value18, 48);
    store<F32>(value18, 0, (real1 + (((value6 + value6) + (real3 * value3)) * value3)));
    real1 = value4;
    value4 = __builtin_bit_cast(F32, (U32((value28 >> (32ull & 63)))));
    value7 = value2 - value4;
    store<F32>(value18, 4, (real1 + (value3 * ((value7 + value7) + (value3 * ((value5 - (value2 + value2)) + value4))))));
    if (value19 == 1u) goto done24;
    value4 = load<F32>(value21, 0);
    value5 = load<F32>(value17, 12);
    value2 = load<F32>(value17, 4);
    real1 = load<F32>(arg2, 0);
    value3 = load<F32>(value17, 0);
    value28 = load<U64>(arg2, 0);
    value7 = __builtin_bit_cast(F32, U32(value28));
    value6 = value3 - value7;
    real3 = (load<F32>(value17, 8) - (value3 + value3)) + value7;
    value3 = load<F32>(value18, 52);
    store<F32>(value18, 8, (real1 + (((value6 + value6) + (real3 * value3)) * value3)));
    real1 = value4;
    value4 = __builtin_bit_cast(F32, (U32((value28 >> (32ull & 63)))));
    value7 = value2 - value4;
    store<F32>(value18, 12, (real1 + (value3 * ((value7 + value7) + (value3 * ((value5 - (value2 + value2)) + value4))))));
done24:;
    store<U64>((value18 + (value19 << 3)), 0u, load<U64>(value17, 8));
    goto done16;
done18:;
    value5 = load<F32>(value17, 12);
    arg2 = value17 - 8u;
    value2 = load<F32>(arg2, 4);
    value7 = load<F32>(value17, 4);
    value3 = load<F32>(value24, 0);
    value4 = value3 - value3;
    value3 = U32(value3 > 0.0f) ? (U32(value4 == value4) ? value3 : 1.0f) : 1.0f;
    value13 = load<F32>(value17, 8);
    value4 = load<F32>(arg2, 0);
    value6 = value13 - value4;
    real0 = (value3 * value6) - value6;
    real1 = value6;
    value12 = load<F32>(value17, 0);
    value6 = value3 * (value12 - value4);
    arg2 = recordwriters589(real0, (real1 - (value6 + value6)), value6, (value18 + 48u));
    word0 = arg2;
    if (word0 == 1u) {
        store<F32>(value18, 40, load<F32>(value18, 48));
    }
    arg2 = U32(arg2 == 1u);
    value6 = value5 - value2;
    real0 = (value3 * value6) - value6;
    real1 = value6;
    value6 = value3 * (value7 - value2);
    value19 = recordwriters589(real0, (real1 - (value6 + value6)), value6, (value18 + 48u));
    if (value19 == 1u) {
        store<F32>(((value18 + 40u) | (arg2 << 2)), 0u, load<F32>(value18, 48));
    }
    value19 = U32(value19 == 1u) + arg2;
    if (!value19) goto done27;
    value7 = value7 * value3;
    value6 = value7 - value2;
    value6 = value6 + value6;
    value14 = value2 + (value5 - (value7 + value7));
    value5 = load<F32>(value18, 40);
    value7 = value3 + -1.0f;
    value7 = value7 + value7;
    value15 = 0.0f - value7;
    value16 = ((value7 + (value15 * value5)) * value5) + 1.0f;
    store<F32>(value18, 4, ((value2 + ((value6 + (value14 * value5)) * value5)) / value16));
    value3 = value12 * value3;
    value12 = value3 - value4;
    value12 = value12 + value12;
    value3 = value4 + (value13 - (value3 + value3));
    store<F32>(value18, 0, ((value4 + (value5 * (value12 + (value5 * value3)))) / value16));
    if (value19 == 1u) goto done27;
    real1 = value2;
    value2 = load<F32>(value18, 44);
    value5 = ((value7 + (value15 * value2)) * value2) + 1.0f;
    store<F32>(value18, 12, ((real1 + ((value6 + (value14 * value2)) * value2)) / value5));
    store<F32>(value18, 8, ((value4 + (value2 * (value12 + (value3 * value2)))) / value5));
done27:;
    store<U64>((value18 + (value19 << 3)), 0u, load<U64>(value17, 8));
    goto done16;
done17:;
    value2 = load<F32>(value17, 0);
    value4 = load<F32>(value17, 8);
    real1 = load<F32>(value17, 16);
    value20 = value17 - 8u;
    value3 = load<F32>(value20, 0);
    real0 = ((value2 - value4) * 3.0f) + (real1 - value3);
    value4 = ((value3 - value2) - value2) + value4;
    value21 = value18 + 48u;
    value19 = recordwriters589(real0, (value4 + value4), (value2 - value3), value21);
    arg2 = 0u;
    value2 = load<F32>(value17, 4);
    value4 = load<F32>(value17, 12);
    real1 = load<F32>(value17, 20);
    value3 = load<F32>(value20, 4);
    real0 = ((value2 - value4) * 3.0f) + (real1 - value3);
    value4 = ((value3 - value2) - value2) + value4;
    value19 = (recordwriters589(real0, (value4 + value4), (value2 - value3), ((value19 << 2) + value21))) + value19;
    if (S32(value19) > 0) {
        do {
            value2 = load<F32>(value20, 4);
            real1 = value2;
            value3 = load<F32>(value17, 4);
            real2 = (value3 - value2) * 3.0f;
            value4 = load<F32>(value17, 12);
            real3 = (value2 + (value4 - (value3 + value3))) * 3.0f;
            real4 = (load<F32>(value17, 20) + ((value3 - value4) * 3.0f)) - value2;
            value2 = load<F32>(((value18 + 48u) + (arg2 << 2)), 0u);
            wide1 = (U64(U32(__builtin_bit_cast(U32, (real1 + ((real2 + ((real3 + (real4 * value2)) * value2)) * value2)))))) << (32ull & 63);
            value3 = load<F32>(value20, 0);
            value4 = load<F32>(value17, 0);
            value5 = load<F32>(value17, 8);
            real4 = (((value3 + (value5 - (value4 + value4))) * 3.0f) + (((load<F32>(value17, 16) + ((value4 - value5) * 3.0f)) - value3) * value2)) * value2;
            wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, (value3 + ((((value4 - value3) * 3.0f) + real4) * value2))))));
            store<U64>((value18 + (arg2 << 3)), 0u, wide1);
            ++arg2;
            word0 = arg2;
        } while (word0 != value19);
    }
    store<U64>((value18 + (value19 << 3)), 0u, load<U64>(value17, 16));
    if (S32(value19) < 0) goto done12;
done16:;
    if (!value19) {
        value19 = 0u;
        goto done13;
    done15:;
        ++value22;
        goto done11;
    }
    arg2 = value19 + 1u;
    value20 = arg2 & 1u;
    value19 = arg2 & 4294967294u;
    arg2 = 0u;
    do {
        value21 = arg2 << 3;
        value23 = value18 + (value21 | 8u);
        value4 = load<F32>(value23, 0);
        value21 = value18 + value21;
        value5 = load<F32>(value21, 0);
        value2 = load<F32>(value23, 4);
        value3 = load<F32>(value21, 4);
        real3 = __builtin_wasm_max_f32(value3, value9);
        word4 = (U32(__builtin_bit_cast(U32, value9)) & 2147483647u) > 2139095040u;
        real2 = word4 ? value3 : real3;
        value21 = (U32(__builtin_bit_cast(U32, value3)) & 2147483647u) <= 2139095040u;
        value9 = value21 ? real2 : value9;
        real1 = __builtin_wasm_max_f32(value2, value9);
        word2 = (U32(__builtin_bit_cast(U32, value9)) & 2147483647u) > 2139095040u;
        real0 = word2 ? value2 : real1;
        value23 = (U32(__builtin_bit_cast(U32, value2)) & 2147483647u) <= 2139095040u;
        value9 = value23 ? real0 : value9;
        real3 = __builtin_wasm_max_f32(value5, value8);
        word4 = (U32(__builtin_bit_cast(U32, value8)) & 2147483647u) > 2139095040u;
        real2 = word4 ? value5 : real3;
        value26 = (U32(__builtin_bit_cast(U32, value5)) & 2147483647u) <= 2139095040u;
        value8 = value26 ? real2 : value8;
        real1 = __builtin_wasm_max_f32(value4, value8);
        word2 = (U32(__builtin_bit_cast(U32, value8)) & 2147483647u) > 2139095040u;
        real0 = word2 ? value4 : real1;
        value27 = (U32(__builtin_bit_cast(U32, value4)) & 2147483647u) <= 2139095040u;
        value8 = value27 ? real0 : value8;
        real3 = __builtin_wasm_min_f32(value3, value11);
        word4 = (U32(__builtin_bit_cast(U32, value11)) & 2147483647u) > 2139095040u;
        value3 = value21 ? (word4 ? value3 : real3) : value11;
        real1 = __builtin_wasm_min_f32(value2, value3);
        word2 = (U32(__builtin_bit_cast(U32, value3)) & 2147483647u) > 2139095040u;
        value11 = value23 ? (word2 ? value2 : real1) : value3;
        real3 = __builtin_wasm_min_f32(value5, value10);
        word4 = (U32(__builtin_bit_cast(U32, value10)) & 2147483647u) > 2139095040u;
        value2 = value26 ? (word4 ? value5 : real3) : value10;
        real1 = __builtin_wasm_min_f32(value4, value2);
        word2 = (U32(__builtin_bit_cast(U32, value2)) & 2147483647u) > 2139095040u;
        value10 = value27 ? (word2 ? value4 : real1) : value2;
        arg2 = arg2 + 2u;
        word0 = arg2;
    } while (word0 != value19);
    if (!value20) goto done12;
done13:;
    arg2 = value18 + (value19 << 3);
    value3 = load<F32>(arg2, 0);
    value2 = load<F32>(arg2, 4);
    real1 = __builtin_wasm_max_f32(value2, value9);
    word2 = (U32(__builtin_bit_cast(U32, value9)) & 2147483647u) > 2139095040u;
    real0 = word2 ? value2 : real1;
    arg2 = (U32(__builtin_bit_cast(U32, value2)) & 2147483647u) <= 2139095040u;
    value9 = arg2 ? real0 : value9;
    real1 = __builtin_wasm_max_f32(value3, value8);
    word2 = (U32(__builtin_bit_cast(U32, value8)) & 2147483647u) > 2139095040u;
    real0 = word2 ? value3 : real1;
    value19 = (U32(__builtin_bit_cast(U32, value3)) & 2147483647u) <= 2139095040u;
    value8 = value19 ? real0 : value8;
    real1 = __builtin_wasm_min_f32(value2, value11);
    word2 = (U32(__builtin_bit_cast(U32, value11)) & 2147483647u) > 2139095040u;
    value11 = arg2 ? (word2 ? value2 : real1) : value11;
    real1 = __builtin_wasm_min_f32(value3, value10);
    word2 = (U32(__builtin_bit_cast(U32, value10)) & 2147483647u) > 2139095040u;
    value10 = value19 ? (word2 ? value3 : real1) : value10;
done12:;
    value19 = U32(load<U8>(value22, 0));
    arg2 = 1u;
    ++value22;
    switch (value19) {
        case 0: goto done9;
        case 1: goto done9;
        case 2: goto done10;
        case 3: goto done8;
        case 4: goto done31;
        case 5: goto done11;
        default: goto done2;
    }
done31:;
    arg2 = 3u;
    goto done9;
done11:;
    arg2 = 0u;
    goto done9;
done10:;
    arg2 = 2u;
done9:;
    word0 = value17 + (arg2 << 3);
    goto done7;
done8:;
    value24 = value24 + 4u;
    word0 = value17 + 16u;
done7:;
    value17 = word0;
    if (value22 != value25) goto repeat6;
    store<F32>(arg1, 12, value9);
    store<F32>(arg1, 8, value8);
    store<F32>(arg1, 4, value11);
    store<F32>(arg1, 0, value10);
done3:;
    clientmem::popframe(value18, 64);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 941
U32 recordwriters941(U32 input) {
    store<U8>(input, 31, 0u);
    store<U8>(input, 8, 0u);
    store<U8>(input, 4, 0u);
    store<U8>(input, 0, 0u);
    store<U64>(input, 40, 4724276010151166607ull);
    store<U32>(input, 32, 16777215u);
    store<U8>(input, 20, 0u);
    store<U8>(input, 48, 0u);
    store<U8>(input, 79, 0u);
    store<U8>(input, 16, 0u);
    store<U16>(input, 36, 0u);
    store<U16>(input, 80, U32(load<U16>(442968u, 0)));
    store<U8>(input, 82, U32(load<U8>(442970u, 0)));
    store<U8>(input, 52, 0u);
    store<U8>(input, 56, 0u);
    store<U8>((input + 64u), 0u, 0u);
    store<U64>(input, 88, 4719772410523796111ull);
    store<U8>(input, 85, 0u);
    store<U16>(input, 83, 0u);
    store<U8>(input, 68, 0u);
    store<U64>(input, 96, 0ull);
    store<U64>(input, 104, 0ull);
    store<U64>(input, 112, 0ull);
    store<U64>(input, 120, 0ull);
    store<U64>(input, 128, 0ull);
    store<U64>(input, 136, 0ull);
    store<U64>(input, 144, 0ull);
    store<U32>(input, 232, 0u);
    store<U64>(input, 224, 4740038607807447040ull);
    store<U8>(input, 236, 0u);
    store<U32>(input, 216, 0u);
    store<U8>(input, 208, 0u);
    store<U8>(input, 160, 0u);
    store<U8>(input, 152, 1u);
    store<U64>(input, 244, 0ull);
    store<U32>(input, 252, 0u);
    store<U8>(input, 319, 0u);
    store<U8>(input, 304, 0u);
    store<U8>(input, 296, 0u);
    store<U8>(input, 292, 0u);
    store<U8>(input, 256, 1u);
    store<U32>(input, 238, 0u);
    store<U8>(input, 308, 0u);
    store<U64>(input, 260, 0ull);
    store<U64>(input, 268, 0ull);
    store<U64>(input, 276, 0ull);
    store<U64>(input, 281, 0ull);
    store<U8>(input, 367, 0u);
    store<U8>(input, 352, 0u);
    store<U8>(input, 344, 0u);
    store<U8>(input, 340, 0u);
    store<U8>(input, 336, 0u);
    store<U64>(input, 328, 4719772410523796111ull);
    store<U16>(input, 324, 0u);
    store<U32>(input, 320, 16777215u);
    store<U8>(input, 237, (U32(load<U8>(input, 237)) & 192u));
    store<U8>(input, 415, 0u);
    store<U8>(input, 400, 0u);
    store<U8>(input, 392, 0u);
    store<U8>(input, 388, 0u);
    store<U8>(input, 384, 0u);
    store<U64>(input, 376, 4710765211269055119ull);
    store<U16>(input, 372, 0u);
    store<U32>(input, 368, 16777215u);
    store<U8>(input, 356, 0u);
    store<U32>(input, 536, 443412u);
    store<U64>(input, 528, 0ull);
    store<U32>(input, 520, 0u);
    store<U8>(input, 516, 0u);
    store<U8>(input, 464, 0u);
    store<U32>(input, 460, 0u);
    store<U16>(input, 457, 0u);
    store<U8>(input, 456, 1u);
    store<U64>(input, 448, 281480381071360ull);
    store<U64>(input, 440, 4795207704335351808ull);
    store<U64>(input, 432, 1065353216ull);
    store<U64>(input, 424, 4710765211269055119ull);
    store<U16>(input, 420, 0u);
    store<U32>(input, 416, 16777215u);
    store<U8>(input, 404, 0u);
    owners424((input + 540u));
    store<U32>(input, 975, 0u);
    store<U32>(input, 972, 0u);
    store<U32>((input + 1160u), 0u, 0u);
    store<U32>((input + 1112u), 0u, 0u);
    store<U64>((input + 1104u), 0u, 0ull);
    store<U32>((input + 1056u), 0u, 0u);
    store<U64>((input + 1048u), 0u, 0ull);
    store<U32>(input, 1000, 0u);
    store<U64>(input, 992, 0ull);
    store<U32>(input, 984, 4294967295u);
    store<U8>(input, 981, 0u);
    store<U16>(input, 979, 257u);
    store<U16>((input + 1164u), 0u, 256u);
    store<U32>(input, 536, 4428252u);
    return input;
}

// 原函式 942
void recordwriters942(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    store<U64>(arg1, 0, load<U64>(word1, 0));
}

// 原函式 943
void recordwriters943(U32 arg1, U32 arg2) {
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
    store<U64>(value2, 56, 4728779609840025600ull);
    store<U64>(value2, 48, 4728779609840025600ull);
    store<U64>(value2, 40, 4728779609840025600ull);
    value2 = load<U32>(value3, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 20.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 20.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 20.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 20.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 20.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 20.0f));
    value2 = load<U32>(value3, 8);
    real1 = load<F32>(value2, 0) + -20.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -20.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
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
    store<F32>(arg1, 0, (value6 + load<F32>(arg1, 0)));
    store<F32>(arg1, 16, (value6 + load<F32>(arg1, 16)));
    store<F32>(arg1, 8, (value6 + load<F32>(arg1, 8)));
    value5 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value5 < value7) ? value7 : value5));
    arg1 = load<U32>(value2, 8);
    real1 = load<F32>(arg1, 0) - value6;
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8) - value6;
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 948
void recordwriters948(U32 input) {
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
    switch ((load<U32>(value3, 4020) - 1u)) {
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

// 原函式 951
U32 recordwriters951(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg3);
    arg1 = owners1341(arg1, arg2, arg3);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 953
U32 recordwriters953(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    if (!load<U8>(5582816u, 0)) {
        store<U8>(5582800u, 0, 1u);
        store<U32>(5582804u, 0, 5989544u);
        value1 = load<U32>(5989552u, 0);
        store<U32>(5582808u, 0, value1);
        store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
        store<U32>(5582812u, 0, 0u);
        if (!load<U32>(5989548u, 0)) {
            store<U32>(5989548u, 0, 5582804u);
        }
        if (value1) {
            store<U32>(value1, 8, 5582804u);
        }
        store<U32>(5989552u, 0, 5582804u);
        store<U8>(5582816u, 0, 1u);
    }
    if (!load<U8>(5582903u, 0)) {
        store<U8>(5582817u, 0, 0u);
        store<U8>(5582903u, 0, 1u);
    }
    value1 = 0u;
    if (load<U8>(5582800u, 0)) {
        store<U8>(5582800u, 0, 0u);
        value2 = 1u;
        do {
            store<U8>((value1 + 5582818u), 0u, value2);
            store<U8>((value1 + 5582819u), 0u, (value2 + 1u));
            store<U8>((value1 + 5582820u), 0u, (value2 + 2u));
            store<U8>((value1 + 5582821u), 0u, (value2 + 3u));
            store<U8>((value1 + 5582822u), 0u, (value2 + 4u));
            store<U8>((value1 + 5582823u), 0u, (value2 + 5u));
            store<U8>((value1 + 5582824u), 0u, (value2 + 6u));
            value2 = value2 + 7u;
            value1 = value1 + 7u;
            word0 = value1;
        } while (word0 != 84u);
        store<U8>(5582817u, 0, 84u);
        recordwriters1035(5582818u, 5582902u, 12u);
    }
    word0 = load<U32>(input, 4) + 5582817u;
    return U32(load<U8>(word0, 0));
}

// 原函式 954
U32 recordwriters954(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word3;
    clientstate::ensurediscovery();
    word3 = clientstate::discoveryactive::get();
    word0 = (U32(load<U8>(((input >> 3) + (word3 ? 5655584u : 6490601u)), 0u)) >> ((input & 7u) & 31)) & 1u;
    if (word0) goto done4;
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    input = U32(U32(input > 111u) ? 0u : input) * 56u;
    value1 = load<U32>((input + 5709380u), 0u);
    value2 = load<U8>((input + 5709392u), 0u);
    if (!value2) goto done4;
    input = input + 5709393u;
    value2 = input + value2;
    do {
        word0 = load<U8>(input, 0);
        value1 = recordwriters954(word0) + value1;
        ++input;
        word0 = input;
    } while (word0 != value2);
done4:;
    return value1;
}

// 原函式 955
void recordwriters955(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 maximum5;
    F32 maximum6;
    F32 real0;
    U32 frame = 0, word0;
    frame = clientmem::pushframe(32);
    value5 = load<F32>(arg3, 12);
    value6 = load<F32>(arg3, 4);
    value3 = load<F32>(arg3, 8);
    value4 = load<F32>(arg3, 0);
    indirect828(frame);
    if (!load<U8>(frame, 30)) goto done3;
    word0 = frame + (load<U32>(arg2, 8) * 3u);
    arg3 = U32(load<U16>(word0, 0)) & 255u;
    if (!arg3) goto done3;
    initpetals();
    if (arg3 > 118u) goto done3;
    initpetals();
    if (load<U8>((arg2 + 2072u), 0u)) {
        value4 = (load<F32>((arg2 + 1940u), 0u)) + 20.0f;
        value5 = (load<F32>((arg2 + 1936u), 0u)) + 20.0f;
        value6 = (load<F32>((arg2 + 1948u), 0u)) + 20.0f;
        value7 = (load<F32>((arg2 + 1944u), 0u)) + 20.0f;
        value8 = (load<F32>((arg2 + 1932u), 0u)) + 20.0f;
        real0 = load<F32>(arg2, 1928) + 20.0f;
        goto done2;
    }
    store<U8>(arg2, 2072, 1u);
    store<U64>(arg2, 1928, 4823355202034204672ull);
    store<U64>((arg2 + 2064u), 0u, 4751297607996276736ull);
    store<U64>((arg2 + 2056u), 0u, 4751297607996276736ull);
    store<U64>((arg2 + 2048u), 0u, 4751297607996276736ull);
    maximum = __builtin_wasm_max_f32((value3 + -20.0f), 0.0f);
    store<F32>((arg2 + 2040u), 0u, maximum);
    maximum2 = __builtin_wasm_max_f32((value4 + -20.0f), 0.0f);
    store<F32>((arg2 + 2032u), 0u, maximum2);
    store<U64>((arg2 + 2024u), 0u, 4692750811720056832ull);
    store<U64>((arg2 + 2016u), 0u, 4692750811720056832ull);
    store<U64>((arg2 + 2008u), 0u, 4692750811720056832ull);
    store<F32>((arg2 + 2000u), 0u, maximum);
    store<F32>((arg2 + 1992u), 0u, maximum2);
    store<U64>((arg2 + 1984u), 0u, 4800837203894730752ull);
    store<U64>((arg2 + 1976u), 0u, 4800837203894730752ull);
    store<U64>((arg2 + 1968u), 0u, 4800837203894730752ull);
    maximum3 = __builtin_wasm_max_f32((value5 + -20.0f), 0.0f);
    store<F32>((arg2 + 1964u), 0u, maximum3);
    store<F32>((arg2 + 1960u), 0u, maximum);
    maximum4 = __builtin_wasm_max_f32((value6 + -20.0f), 0.0f);
    store<F32>((arg2 + 1956u), 0u, maximum4);
    store<F32>((arg2 + 1952u), 0u, maximum2);
    store<U64>((arg2 + 1944u), 0u, 4823355202034204672ull);
    store<U64>((arg2 + 1936u), 0u, 4823355202034204672ull);
    maximum5 = __builtin_wasm_max_f32((maximum3 + -80.0f), 0.0f);
    store<F32>((arg2 + 2004u), 0u, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 + -80.0f), 0.0f);
    store<F32>((arg2 + 1996u), 0u, maximum6);
    store<F32>((arg2 + 2044u), 0u, (__builtin_wasm_max_f32((maximum5 + -10.0f), 0.0f)));
    store<F32>((arg2 + 2036u), 0u, (__builtin_wasm_max_f32((maximum6 + -10.0f), 0.0f)));
done3:;
    value7 = 120.0f;
    value6 = 140.0f;
    value4 = 140.0f;
    value5 = 120.0f;
    value8 = 140.0f;
    real0 = 1.2e+02f;
done2:;
    value3 = real0;
    store<F32>(arg1, 20, value6);
    store<F32>(arg1, 16, value7);
    store<F32>(arg1, 12, value4);
    store<F32>(arg1, 8, value5);
    store<F32>(arg1, 4, value8);
    store<F32>(arg1, 0, value3);
    clientmem::popframe(frame, 32);
}

// 原函式 956
void recordwriters956(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0, word1, word2;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done3;
    }
done4:;
    arg2 = arg2 - 4u;
    word0 = load<U32>(arg2, 0);
    word1 = load<U32>(arg1, 0);
    if (!localization705(word0, word1)) goto done2;
    arg3 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, arg3);
    goto done2;
done3:;
    if (S32(arg3) <= 128) {
        if (arg1 == arg2) goto done2;
        arg5 = arg1 + 4u;
        if (arg5 == arg2) goto done2;
        do {
            value5 = load<U32>(arg5, 0);
            word0 = arg1;
            arg3 = arg5;
            if (arg3 == arg1) goto done7;
            do {
                word0 = arg3;
                arg4 = arg3 - 4u;
                word2 = load<U32>(arg4, 0);
                if (!localization705(value5, word2)) goto done7;
                store<U32>(arg3, 0, load<U32>(arg4, 0));
                arg3 = arg4;
                word0 = arg3;
            } while (word0 != arg1);
            word0 = arg1;
        done7:;
            store<U32>(word0, 0, value5);
            arg5 = arg5 + 4u;
            word1 = arg5;
        } while (arg2 != word1);
        goto done2;
    }
    value5 = arg3 >> 1;
    value7 = value5 << 2;
    value6 = arg1 + value7;
    if (S32(arg3) <= S32(arg5)) {
        recordwriters2167(arg1, value6, value5, arg4);
        word1 = arg2;
        arg2 = arg4 + value7;
        recordwriters2167(value6, word1, (arg3 - value5), arg2);
        arg5 = arg4 + (arg3 << 2);
        arg3 = arg2;
        do {
            if (arg3 == arg5) {
                if (arg2 == arg4) goto done2;
                do {
                    store<U32>(arg1, 0, load<U32>(arg4, 0));
                    arg1 = arg1 + 4u;
                    arg4 = arg4 + 4u;
                    word0 = arg4;
                } while (word0 != arg2);
                goto done2;
            }
            word0 = load<U32>(arg3, 0);
            word1 = load<U32>(arg4, 0);
            if (!(!localization705(word0, word1))) {
                store<U32>(arg1, 0, load<U32>(arg3, 0));
                arg3 = arg3 + 4u;
                goto done14;
            }
            store<U32>(arg1, 0, load<U32>(arg4, 0));
            arg4 = arg4 + 4u;
        done14:;
            arg1 = arg1 + 4u;
        } while (arg2 != arg4);
        goto done9;
    }
    recordwriters956(arg1, value6, value5, arg4, arg5);
    arg3 = arg3 - value5;
    recordwriters956(value6, arg2, arg3, arg4, arg5);
    recordwriters1483(arg1, value6, arg2, value5, arg3, arg4, arg5);
    return;
done9:;
    if (arg3 == arg5) goto done2;
    do {
        store<U32>(arg1, 0, load<U32>(arg3, 0));
        arg1 = arg1 + 4u;
        arg3 = arg3 + 4u;
        word0 = arg3;
    } while (word0 != arg5);
done2:;
}

// 原函式 962
U32 recordwriters962(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, value4 = 0;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>((recordwriters367((arg1 + 8u), (arg2 + 8u))), 0u, 4428252u);
    store<U16>(arg1, 636, U32(load<U16>(arg2, 636)));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U64>(arg1, 640, load<U64>(arg2, 640));
    store<U8>(arg1, 680, U32(load<U8>(arg3, 16)));
    store<U64>(arg1, 672, load<U64>(arg3, 8));
    store<U64>(arg1, 664, load<U64>(arg3, 0));
    store<U32>(arg1, 692, load<U32>(arg3, 28));
    store<U64>(arg1, 684, load<U64>(arg3, 20));
    store<U32>(arg3, 28, 0u);
    store<U64>(arg3, 20, 0ull);
    value3 = load<U64>(arg3, 40);
    value4 = load<U64>(arg3, 32);
    store<U32>(arg1, 716, 1u);
    store<U8>(arg1, 720, 0u);
    store<U8>(arg1, 824, 0u);
    store<U64>(arg1, 704, value3);
    store<U64>(arg1, 696, value4);
    return arg1;
}

// 原函式 965
void recordwriters965(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1;
    F64 value9 = 0, decimal0;
    switch (arg4) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done3;
    }
done4:;
    word0 = load<U32>(arg3, 0);
    arg3 = load<U32>(word0, 0) + 10824u;
    arg2 = arg2 - 4u;
    arg4 = load<U32>(arg2, 0);
    decimal0 = load<F64>((arg3 + (arg4 << 3)), 0u);
    arg5 = load<U32>(arg1, 0);
    if (!U32(decimal0 < (load<F64>((arg3 + (arg5 << 3)), 0u)))) goto done2;
    store<U32>(arg1, 0, arg4);
    store<U32>(arg2, 0, arg5);
    goto done2;
done3:;
    if (S32(arg4) <= 128) {
        if (arg1 == arg2) goto done2;
        arg4 = arg1 + 4u;
        if (arg4 == arg2) goto done2;
        value6 = load<U32>(arg3, 0);
        do {
            arg6 = load<U32>(arg4, 0);
            arg5 = arg1;
            if (arg1 == arg4) goto done7;
            value7 = load<U32>(value6, 0) + 10824u;
            value9 = load<F64>((value7 + (arg6 << 3)), 0u);
            arg5 = arg4;
            do {
                arg3 = arg5 - 4u;
                value8 = load<U32>(arg3, 0);
                if (!U32(value9 < (load<F64>((value7 + (value8 << 3)), 0u)))) goto done7;
                store<U32>(arg5, 0, value8);
                arg5 = arg3;
                word0 = arg5;
            } while (word0 != arg1);
            arg5 = arg1;
        done7:;
            store<U32>(arg5, 0, arg6);
            arg4 = arg4 + 4u;
            word1 = arg4;
        } while (arg2 != word1);
        goto done2;
    }
    value6 = arg4 >> 1;
    value8 = value6 << 2;
    value7 = arg1 + value8;
    if (S32(arg4) <= S32(arg6)) {
        recordwriters2212(arg1, value7, arg3, value6, arg5);
        word1 = arg2;
        arg2 = arg5 + value8;
        recordwriters2212(value7, word1, arg3, (arg4 - value6), arg2);
        arg6 = arg5 + (arg4 << 2);
        arg3 = load<U32>(arg3, 0);
        arg4 = arg2;
        do {
            if (arg4 == arg6) {
                if (arg2 == arg5) goto done2;
                do {
                    store<U32>(arg1, 0, load<U32>(arg5, 0));
                    arg1 = arg1 + 4u;
                    arg5 = arg5 + 4u;
                    word0 = arg5;
                } while (word0 != arg2);
                goto done2;
            }
            value6 = load<U32>(arg3, 0) + 10824u;
            value7 = load<U32>(arg4, 0);
            decimal0 = load<F64>((value6 + (value7 << 3)), 0u);
            value8 = load<U32>(arg5, 0);
            if (decimal0 < (load<F64>((value6 + (value8 << 3)), 0u))) {
                store<U32>(arg1, 0, value7);
                arg4 = arg4 + 4u;
                goto done14;
            }
            store<U32>(arg1, 0, value8);
            arg5 = arg5 + 4u;
        done14:;
            arg1 = arg1 + 4u;
        } while (arg2 != arg5);
        goto done9;
    }
    recordwriters965(arg1, value7, arg3, value6, arg5, arg6);
    arg4 = arg4 - value6;
    recordwriters965(value7, arg2, arg3, arg4, arg5, arg6);
    recordwriters1492(arg1, value7, arg2, arg3, value6, arg4, arg5, arg6);
    return;
done9:;
    if (arg4 == arg6) goto done2;
    do {
        store<U32>(arg1, 0, load<U32>(arg4, 0));
        arg1 = arg1 + 4u;
        arg4 = arg4 + 4u;
        word0 = arg4;
    } while (word0 != arg6);
done2:;
}

// 原函式 972
U32 recordwriters972(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    value9 = load<U32>(arg3, 16);
    value7 = load<U32>(arg2, 16);
    value8 = load<U32>(arg3, 12);
    value5 = load<U32>(arg2, 12);
    value10 = U32(U32(value5 == value8) ? U32(value9 > value7) : U32(value8 < value5));
    value6 = load<U32>(arg1, 16);
    word0 = value7 > value6;
    value4 = load<U32>(arg1, 12);
    word1 = value5 < value4;
    if (!U32(U32(value4 == value5) ? word0 : word1)) {
        word0 = 0u;
        if (!value10) goto done2;
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value4);
        value4 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, load<U32>(arg3, 4));
        store<U32>(arg3, 4, value4);
        value4 = load<U32>(arg2, 8);
        store<U32>(arg2, 8, load<U32>(arg3, 8));
        store<U32>(arg3, 8, value4);
        store<U32>(arg2, 12, value8);
        store<U32>(arg3, 12, value5);
        store<U32>(arg2, 16, value9);
        store<U32>(arg3, 16, value7);
        word0 = 1u;
        value5 = load<U32>(arg2, 16);
        value6 = load<U32>(arg1, 16);
        word1 = value5 > value6;
        arg3 = load<U32>(arg2, 12);
        value4 = load<U32>(arg1, 12);
        word2 = arg3 < value4;
        if (U32(U32(arg3 == value4) ? word1 : word2) != 1u) goto done2;
        value3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, value3);
        value3 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, load<U32>(arg2, 4));
        store<U32>(arg2, 4, value3);
        value3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        store<U32>(arg2, 8, value3);
        store<U32>(arg1, 12, arg3);
        store<U32>(arg2, 12, value4);
        store<U32>(arg1, 16, value5);
        store<U32>(arg2, 16, value6);
        goto done3;
    }
    value3 = load<U32>(arg1, 0);
    if (value10) {
        store<U32>(arg1, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value3);
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, load<U32>(arg3, 4));
        store<U32>(arg3, 4, arg2);
        arg2 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, load<U32>(arg3, 8));
        store<U32>(arg3, 8, arg2);
        store<U32>(arg1, 12, value8);
        store<U32>(arg3, 12, value4);
        store<U32>(arg1, 16, value9);
        store<U32>(arg3, 16, value6);
        return 1u;
    }
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, value3);
    value3 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, load<U32>(arg2, 4));
    store<U32>(arg2, 4, value3);
    value3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, load<U32>(arg2, 8));
    store<U32>(arg2, 8, value3);
    store<U32>(arg1, 12, value5);
    store<U32>(arg2, 12, value4);
    store<U32>(arg1, 16, value7);
    store<U32>(arg2, 16, value6);
    word0 = 1u;
    value5 = load<U32>(arg3, 16);
    word1 = value5;
    arg1 = load<U32>(arg3, 12);
    word2 = arg1;
    if (U32(U32(arg1 == value4) ? U32(word1 > value6) : U32(word2 < value4)) != 1u) goto done2;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, value3);
    value3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, load<U32>(arg3, 4));
    store<U32>(arg3, 4, value3);
    value3 = load<U32>(arg2, 8);
    store<U32>(arg2, 8, load<U32>(arg3, 8));
    store<U32>(arg3, 8, value3);
    store<U32>(arg2, 12, arg1);
    store<U32>(arg3, 12, value4);
    store<U32>(arg2, 16, value5);
    store<U32>(arg3, 16, value6);
done3:;
    word0 = 2u;
done2:;
    return word0;
}

// 原函式 974
void recordwriters974(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    U64 value3 = 0, wide1, wide2;
    frame = clientmem::pushframe(16);
    word0 = arg1;
    if (!arg2) {
        wide1 = 0ull;
        goto done2;
    }
    wide2 = U64(arg2);
    arg2 = __builtin_clzg(arg2, 32);
    recordwriters613(frame, wide2, 0ull, (arg2 + 81u));
    value3 = (load<U64>(frame, 8) ^ 281474976710656ull) + ((U64((16414u - arg2))) << (48ull & 63));
    wide1 = load<U64>(frame, 0);
done2:;
    store<U64>(word0, 0, wide1);
    store<U64>(arg1, 8, value3);
    clientmem::popframe(frame, 16);
}

// 原函式 975
U32 recordwriters975(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1, word2, word3;
    word0 = load<U32>(arg4, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg2, 0);
    word2 = load<U32>(arg1, 0);
    value4 = recordreaders531(word0, word1, word2);
    word0 = load<U32>(arg4, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg3, 0);
    word2 = load<U32>(arg2, 0);
    value5 = recordreaders531(word0, word1, word2);
    if (!value4) {
        word0 = 0u;
        if (!value5) goto done2;
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value4);
        word0 = 1u;
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 0);
        word2 = load<U32>(arg2, 0);
        word3 = load<U32>(arg1, 0);
        if (!recordreaders531(word1, word2, word3)) goto done2;
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        goto done3;
    }
    value4 = load<U32>(arg1, 0);
    if (value5) {
        store<U32>(arg1, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value4);
        return 1u;
    }
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, value4);
    word0 = 1u;
    word1 = load<U32>(arg4, 0);
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(arg3, 0);
    if (!recordreaders531(word1, word2, value4)) goto done2;
    arg1 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, arg1);
done3:;
    word0 = 2u;
done2:;
    return word0;
}

// 原函式 977
void recordwriters977(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    F64 time_ms2;
    F64 time_ms3;
    store<U64>(input, 60, 1065353216ull);
    store<U8>(input, 56, 0u);
    store<U32>(input, 52, 0u);
    store<U8>(input, 48, 1u);
    store<U64>(input, 24, 1065353216ull);
    store<U64>(input, 16, 0ull);
    store<U64>(input, 8, 4575657221408423936ull);
    store<U64>(input, 0, 1065353216ull);
    store<U64>(input, 104, 1065353216ull);
    store<U64>(input, 80, 1065353216ull);
    store<U16>(input, 76, 0u);
    store<U32>(input, 72, 1092616192u);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 32, 4575657221408423936ull);
    store<U16>(input, 68, 0u);
    store<U64>(input, 112, 4575657221408423936ull);
    store<U64>(input, 96, 0ull);
    store<U64>(input, 88, 4575657221408423936ull);
    store<U64>(input, 128, 0ull);
    store<U64>(input, 120, 0ull);
    store<U32>(input, 184, 1148846080u);
    store<U64>(input, 136, 18446744073709551615ull);
    store<U64>(input, 196, 0ull);
    store<U16>(input, 188, 256u);
    store<U8>(input, 192, 0u);
    store<U8>(input, 177, 0u);
    store<U64>(input, 168, 4607182418800017408ull);
    store<U32>(input, 160, 0u);
    store<U8>(input, 156, 0u);
    store<U8>(input, 148, 0u);
    store<U8>(input, 144, 0u);
    const F64 time_ms = clockms();
    store<U64>(input, 224, 18446744069414584321ull);
    store<U64>(input, 216, 4294967296ull);
    store<F64>(input, 208, time_ms);
    value3 = input + 232u;
    do {
        value1 = value3 + (value2 * 328u);
        store<U64>(value1, 60, 1065353216ull);
        store<U8>(value1, 56, 0u);
        store<U32>(value1, 52, 0u);
        store<U8>(value1, 48, 1u);
        store<U64>(value1, 24, 1065353216ull);
        store<U64>(value1, 16, 0ull);
        store<U64>(value1, 8, 4575657221408423936ull);
        store<U64>(value1, 0, 1065353216ull);
        store<U64>(value1, 104, 1065353216ull);
        store<U64>(value1, 80, 1065353216ull);
        store<U16>(value1, 76, 0u);
        store<U32>(value1, 72, 1092616192u);
        store<U64>(value1, 40, 0ull);
        store<U64>(value1, 32, 4575657221408423936ull);
        store<U16>(value1, 68, 0u);
        store<U64>(value1, 112, 4575657221408423936ull);
        store<U64>(value1, 96, 0ull);
        store<U64>(value1, 88, 4575657221408423936ull);
        store<U64>(value1, 128, 0ull);
        store<U64>(value1, 120, 0ull);
        store<U32>(value1, 184, 1148846080u);
        store<U64>(value1, 136, 18446744073709551615ull);
        store<U64>(value1, 196, 0ull);
        store<U16>(value1, 188, 256u);
        store<U8>(value1, 192, 0u);
        store<U8>(value1, 177, 0u);
        store<U64>(value1, 168, 4607182418800017408ull);
        store<U32>(value1, 160, 0u);
        store<U8>(value1, 156, 0u);
        store<U8>(value1, 148, 0u);
        store<U8>(value1, 144, 0u);
        time_ms2 = clockms();
        store<U64>(value1, 232, 0ull);
        store<U64>(value1, 224, 18446744069414584321ull);
        store<U64>(value1, 216, 4294967296ull);
        store<F64>(value1, 208, time_ms2);
        time_ms3 = clockms();
        store<U64>(value1, 248, 0ull);
        store<F64>(value1, 240, time_ms3);
        store<U64>(value1, 256, 0ull);
        store<U32>(value1, 264, 0u);
        store<U64>(value1, 288, 0ull);
        store<U32>(value1, 280, 0u);
        store<U64>(value1, 272, 0ull);
        store<U32>(value1, 268, 4429392u);
        store<U64>(value1, 296, 0ull);
        store<U32>(value1, 324, 0u);
        store<U32>(value1, 316, 0u);
        store<U64>(value1, 308, 0ull);
        store<U32>(value1, 304, 4429392u);
        ++value2;
        word0 = value2;
    } while (word0 != 4u);
    store<U8>(input, 1576, 0u);
    store<U64>(input, 1544, 0ull);
    store<U8>((input + 1608u), 0u, 0u);
    store<U8>((input + 1568u), 0u, 0u);
}

// 原函式 986
void recordwriters986(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0;
    U32 frame = 0, value10 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    if (!load<U8>(5704032u, 0)) {
        indirect410(5703604u, 355539u);
        store<U8>(5704032u, 0, 1u);
    }
    if (!load<U8>(5704464u, 0)) {
        browserhooks403(5704036u, 5703604u, 25.0f, 1u, 1u, 1.0f);
        store<U8>(5704464u, 0, 1u);
    }
    store<U64>(frame, 24, load<U64>(arg1, 16));
    store<U64>(frame, 16, load<U64>(arg1, 8));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value2 = load<F32>(arg1, 16);
    value4 = load<F32>(arg1, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg1, 8);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.00390625f) + value3);
    value2 = value2 + (value5 + (value6 * 0.00390625f));
    store<F32>(arg1, 0, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(arg1, 8, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(arg1, 16, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    value2 = load<F32>(arg1, 20);
    value4 = load<F32>(arg1, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg1, 12);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.00390625f) + value3);
    value2 = value2 + (value5 + (value6 * 0.00390625f));
    store<F32>(arg1, 4, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(arg1, 12, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(arg1, 20, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    if (arg2) {
        value10 = 5704424u;
        arg2 = owners382(5704036u);
        if (load<U32>(arg2, 0) != 4294967295u) goto done5;
        goto done4;
    }
    value10 = 5703992u;
    arg2 = owners382(5703604u);
    if (load<U32>(arg2, 0) == 4294967295u) goto done4;
done5:;
    applytransform(arg1);
    word0 = load<U32>(arg1, 228);
    word1 = load<U32>(arg2, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(value10, 0)));
done4:;
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U64>(arg1, 16, load<U64>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 988
U32 recordwriters988(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, word0, word2;
    if (arg2 != arg3) {
        value11 = (arg3 - arg2) + 1u;
        if (!value11) {
            arg3 = load<U32>(arg1, 0);
            do {
                arg2 = udiv(arg3, 44488u);
                arg3 = ((arg2 * 4294922808u) + arg3) * 48271u;
                arg2 = arg2 * 3399u;
                arg3 = U32(U32(arg3 < arg2) ? 2147483647u : 0u) + (arg3 - arg2);
                arg2 = arg3 - 1u;
                word0 = arg2;
            } while (word0 > 2147418111u);
            do {
                word2 = arg3;
                arg3 = udiv(arg3, 44488u);
                value4 = (word2 + (arg3 * 4294922808u)) * 48271u;
                arg3 = arg3 * 3399u;
                arg3 = U32(U32(value4 < arg3) ? 2147483647u : 0u) + (value4 - arg3);
                value4 = arg3 - 1u;
                word0 = value4;
            } while (word0 > 2147418111u);
            store<U32>(arg1, 0, arg3);
            return ((value4 & 65535u) | (arg2 << 16));
        }
        arg3 = __builtin_clzg(value11, 32);
        arg3 = (((value11 << (arg3 & 31)) & 2147483647u) ? 32u : 31u) - arg3;
        value4 = udiv(arg3, 30u);
        value5 = value4 + U32((0u - arg3) != (value4 * 4294967266u));
        value3 = udiv(arg3, value5);
        value7 = U32(value3 < 32u) ? ((4294967295u << (value3 & 31)) & 2147483646u) : 0u;
        if ((value7 ^ 2147483646u) > udiv(value7, value5)) {
            ++value5;
            value3 = udiv(arg3, value5);
            if (value3 > 31u) goto done8;
            value7 = (4294967295u << (value3 & 31)) & 2147483646u;
        }
        value4 = value5 - urem(arg3, value5);
        word0 = value4;
        if (!(value3 >= 31u)) {
            value12 = value3 ? (4294967295u >> ((32u - value3) & 31)) : 0u;
            value13 = 4294967295u >> ((31u - value3) & 31);
            word0 = (4294967294u << (value3 & 31)) & 2147483646u;
            goto done6;
        done8:;
            value7 = 0u;
            word0 = ((value3 * value5) - arg3) + value5;
        }
        value4 = word0;
        value13 = 4294967295u;
        value12 = 4294967295u >> ((32u - value3) & 31);
        word0 = 0u;
    done6:;
        value10 = word0;
        value15 = value3 + 1u;
        arg3 = load<U32>(arg1, 0);
        if (!value4) {
            value7 = 0u;
            if (value4 >= value5) {
                goto done10;
            }
            value4 = U32(value3 < 31u);
        repeat14:;
            word2 = arg3;
            arg3 = udiv(arg3, 44488u);
            value3 = (word2 + (arg3 * 4294922808u)) * 48271u;
            arg3 = arg3 * 3399u;
            arg3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
            value3 = arg3 - 1u;
            if (value3 >= value10) goto repeat14;
            value9 = (value3 & value13) + (value4 ? (value7 << (value15 & 31)) : 0u);
            value7 = value9;
            word0 = value7;
            ++value6;
            word0 = value6;
            if (word0 != value5) goto repeat14;
            value7 = 0u;
            value6 = 0u;
            if (value9 >= value11) goto repeat14;
            goto done11;
        }
        if (value4 < value5) {
            value16 = U32(value3 < 32u);
            value17 = U32(value3 < 31u);
        repeat16:;
            word2 = arg3;
            arg3 = udiv(arg3, 44488u);
            value6 = (word2 + (arg3 * 4294922808u)) * 48271u;
            arg3 = arg3 * 3399u;
            arg3 = U32(U32(value6 < arg3) ? 2147483647u : 0u) + (value6 - arg3);
            value6 = arg3 - 1u;
            word0 = value6;
            if (word0 >= value7) goto repeat16;
            value8 = (value6 & value12) + (value16 ? (value8 << (value3 & 31)) : 0u);
            value9 = value8;
            word0 = value9;
            value6 = value4;
            ++value14;
            word0 = value14;
            if (word0 != value4) goto repeat16;
        repeat17:;
            word2 = arg3;
            arg3 = udiv(arg3, 44488u);
            value8 = (word2 + (arg3 * 4294922808u)) * 48271u;
            arg3 = arg3 * 3399u;
            arg3 = U32(U32(value8 < arg3) ? 2147483647u : 0u) + (value8 - arg3);
            value8 = arg3 - 1u;
            if (value8 >= value10) goto repeat17;
            value9 = (value8 & value13) + (value17 ? (value9 << (value15 & 31)) : 0u);
            ++value6;
            word0 = value6;
            if (word0 != value5) goto repeat17;
            value8 = 0u;
            value14 = 0u;
            if (value9 >= value11) goto repeat16;
            goto done11;
        }
        value6 = U32(value3 < 32u);
        value10 = 0u;
    repeat18:;
        word2 = arg3;
        arg3 = udiv(arg3, 44488u);
        value5 = (word2 + (arg3 * 4294922808u)) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value5 < arg3) ? 2147483647u : 0u) + (value5 - arg3);
        value5 = arg3 - 1u;
        word0 = value5;
        if (word0 >= value7) goto repeat18;
        value9 = (value5 & value12) + (value6 ? (value8 << (value3 & 31)) : 0u);
        value8 = value9;
        word0 = value8;
        ++value10;
        word0 = value10;
        if (word0 != value4) goto repeat18;
        value8 = 0u;
        value10 = 0u;
        if (value9 >= value11) goto repeat18;
    done11:;
        store<U32>(arg1, 0, arg3);
    done10:;
        word0 = arg2 + value9;
        goto done2;
    }
    word0 = arg3;
done2:;
    return word0;
}

// 原函式 996
void recordwriters996(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    F64 value9 = 0, decimal0;
    U64 value10 = 0;
    frame = clientmem::pushframe(16);
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done3;
    }
done4:;
    decimal0 = load<F64>((arg2 - 8u), 0u);
    if (!U32(decimal0 > load<F64>(arg1, 8))) goto done2;
    store<U64>(frame, 8, (load<U64>((arg1 + 8u), 0u)));
    store<U64>(frame, 0, load<U64>(arg1, 0));
    arg2 = arg2 - 16u;
    store<U64>(arg1, 8, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg2, 8, load<U64>(frame, 8));
    store<U64>(arg2, 0, load<U64>(frame, 0));
    goto done2;
done3:;
    if (S32(arg3) <= 128) {
        if (arg1 == arg2) goto done2;
        arg4 = arg1 + 16u;
        if (arg4 == arg2) goto done2;
        arg5 = arg1;
        do {
            value9 = load<F64>(arg5, 24);
            value10 = load<U64>(arg5, 16);
            word0 = arg1;
            arg5 = arg4;
            if (arg5 == arg1) goto done7;
            do {
                word0 = arg4;
                if (!U32(value9 > (load<F64>((arg4 - 8u), 0u)))) goto done7;
                arg3 = arg4 - 16u;
                store<U64>(arg4, 0, load<U64>(arg3, 0));
                store<U64>(arg4, 8, load<U64>(arg3, 8));
                arg4 = arg3;
                word0 = arg4;
            } while (word0 != arg1);
            word0 = arg1;
        done7:;
            arg3 = word0;
            store<F64>(word0, 8, value9);
            store<U64>(arg3, 0, value10);
            arg4 = arg5 + 16u;
            word1 = arg4;
        } while (arg2 != word1);
        goto done2;
    }
    value6 = arg3 >> 1;
    value8 = value6 << 4;
    value7 = arg1 + value8;
    if (S32(arg3) <= S32(arg5)) {
        recordwriters2519(arg1, value7, value6, arg4);
        word1 = arg2;
        arg2 = arg4 + value8;
        recordwriters2519(value7, word1, (arg3 - value6), arg2);
        arg5 = arg4 + (arg3 << 4);
        arg3 = arg2;
        do {
            if (arg3 == arg5) {
                if (arg2 == arg4) goto done2;
                do {
                    store<U64>(arg1, 0, load<U64>(arg4, 0));
                    store<U64>(arg1, 8, load<U64>(arg4, 8));
                    arg1 = arg1 + 16u;
                    arg4 = arg4 + 16u;
                    word0 = arg4;
                } while (word0 != arg2);
                goto done2;
            }
            decimal0 = load<F64>(arg3, 8);
            if (decimal0 > load<F64>(arg4, 8)) {
                store<U64>(arg1, 0, load<U64>(arg3, 0));
                store<U64>(arg1, 8, load<U64>(arg3, 8));
                arg3 = arg3 + 16u;
                goto done14;
            }
            store<U64>(arg1, 0, load<U64>(arg4, 0));
            store<U64>(arg1, 8, load<U64>(arg4, 8));
            arg4 = arg4 + 16u;
        done14:;
            arg1 = arg1 + 16u;
        } while (arg2 != arg4);
        goto done9;
    }
    recordwriters996(arg1, value7, value6, arg4, arg5);
    arg3 = arg3 - value6;
    recordwriters996(value7, arg2, arg3, arg4, arg5);
    recordwriters1599(arg1, value7, arg2, value6, arg3, arg4, arg5);
    goto done2;
done9:;
    if (arg3 == arg5) goto done2;
    do {
        store<U64>(arg1, 0, load<U64>(arg3, 0));
        store<U64>(arg1, 8, load<U64>(arg3, 8));
        arg1 = arg1 + 16u;
        arg3 = arg3 + 16u;
        word0 = arg3;
    } while (word0 != arg5);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1000
U32 recordwriters1000(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U64 value9 = 0, value10 = 0, value11 = 0, wide1, wide2;
    F32 real3;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 56);
    word0 = value4;
    if (S32(word0) <= 0) goto done2;
    value5 = arg1 + 300u;
    value6 = arg1 + 256u;
    value8 = load<U32>(arg2, 52);
    value4 = value8 + value4;
    word0 = load<U32>(arg2, 44);
    value7 = word0 + (load<U32>(arg2, 48) << 2);
    word0 = load<U32>(arg2, 36);
    arg2 = (word0 + (load<U32>(arg2, 40) << 3)) - 8u;
repeat3:;
    --value4;
    value3 = load<U8>(value4, 0);
    arg2 = arg2 - (U32(load<U8>((value3 + 4559958u), 0u)) << 3);
    switch (value3) {
        case 0: goto done2;
        case 1: goto done8;
        case 2: goto done7;
        case 3: goto done6;
        case 4: goto done5;
        default: goto done4;
    }
done8:;
    store<U64>(frame, 0, load<U64>(arg2, 0));
    recordwriters387(arg1);
    browserhooks395(value6, frame);
    store<U8>(frame, 13, 1u);
    browserhooks380(value5, (frame + 13u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done4;
done7:;
    value9 = load<U64>(arg2, 8);
    value10 = load<U64>(arg2, 0);
    recordwriters387(arg1);
    value3 = browserhooks421(value6, 2u);
    store<U64>(value3, 8, value10);
    store<U64>(value3, 0, value9);
    store<U8>(frame, 14, 2u);
    browserhooks380(value5, (frame + 14u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done4;
done6:;
    wide1 = load<U64>(arg2, 8);
    wide2 = load<U64>(arg2, 0);
    value7 = value7 - 4u;
    real3 = load<F32>(value7, 0);
    word0 = browserhooks642(arg1, wide1, wide2, real3);
    goto done4;
done5:;
    value9 = load<U64>(arg2, 16);
    value10 = load<U64>(arg2, 8);
    value11 = load<U64>(arg2, 0);
    recordwriters387(arg1);
    value3 = browserhooks421(value6, 3u);
    store<U64>(value3, 16, value11);
    store<U64>(value3, 8, value10);
    store<U64>(value3, 0, value9);
    store<U8>(frame, 15, 4u);
    browserhooks380(value5, (frame + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
done4:;
    if (value4 > value8) goto repeat3;
done2:;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1007
U32 recordwriters1007(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    store<U32>(arg5, 0, arg3);
    return 3u;
}

// 原函式 1018
U32 recordwriters1018(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word3, word4;
    F64 decimal3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    word2 = arg3;
    decimal3 = load<F64>(arg2, 0);
    arg3 = decimal3 < load<F64>(arg3, 0);
    arg2 = arg3 ? arg2 : word2;
    store<U32>(frame, 8, arg2);
    store<U32>(frame, 4, (arg3 ? 1u : 4294967295u));
    arg3 = load<U8>(arg2, 88);
    if (arg3) goto done2;
    value7 = load<U32>(arg2, 68);
    if (value7 == 2147483649u) goto done4;
    if (arg4 == value7) goto done4;
    word0 = load<U32>(arg2, 32);
    word0 = load<U32>(word0, 152);
    store<U8>(load<U32>(word0, 0), 17u, 1u);
    goto done3;
done4:;
    store<U32>(arg2, 68, arg4);
done3:;
    value7 = load<U32>(arg2, 72);
    if (value7 == 2147483649u) goto done5;
    if (arg5 == value7) goto done5;
    word0 = load<U32>(arg2, 32);
    word0 = load<U32>(word0, 152);
    store<U8>(load<U32>(word0, 0), 17u, 1u);
    goto done2;
done5:;
    store<U32>(arg2, 72, arg5);
done2:;
    arg2 = U32(!arg3);
    store<U32>(frame, 0, 0u);
    arg3 = 1000u;
repeat6:;
    value8 = recordwriters751((frame + 12u), (frame + 4u), (frame + 8u), frame);
    if (!value8) goto done9;
    --arg3;
    word0 = arg3;
    if (!word0) {
        arg3 = 0u;
        goto done7;
    }
    value7 = load<U32>(frame, 8);
    value9 = load<U32>(value7, 68);
    if (!(value9 == 2147483649u)) {
        arg3 = 0u;
        arg1 = load<U32>(arg1, 152);
        word0 = U32(load<U8>(arg1, 253)) != 0u;
        word1 = load<U32>(value8, 152);
        if (!U32(word0 ^ U32(U32(load<U8>(word1, 253)) != 0u))) {
            if (arg4 == value9) {
                if (load<U32>(value7, 72) == arg5) goto done9;
            }
            arg3 = 1u;
            store<U8>(load<U32>(arg1, 0), 17u, 1u);
            goto done7;
        }
        if (arg5 != value9) goto done7;
        if (load<U32>(value7, 72) != arg4) goto done7;
    done9:;
        if (arg6) {
            store<U32>(arg6, 0, load<U32>(frame, 0));
        }
        arg3 = arg2;
        goto done7;
    }
    if (load<U8>(value7, 88)) goto repeat6;
    word3 = load<U32>(arg1, 152);
    word3 = U32(load<U8>(word3, 253)) != 0u;
    word4 = load<U32>(value8, 152);
    value8 = word3 ^ U32(U32(load<U8>(word4, 253)) != 0u);
    store<U32>(value7, 68, (value8 ? arg5 : arg4));
    value8 = value8 ? arg4 : arg5;
    value9 = load<U32>(value7, 72);
    if (value9 == 2147483649u) goto done14;
    if (value8 == value9) goto done14;
    word0 = load<U32>(value7, 32);
    word0 = load<U32>(word0, 152);
    store<U8>(load<U32>(word0, 0), 17u, 1u);
    goto repeat6;
done14:;
    store<U32>(value7, 72, value8);
    goto repeat6;
done7:;
    clientmem::popframe(frame, 16);
    return arg3;
}

// 原函式 1019
void recordwriters1019(U32 arg1, U32 arg2, U32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1, word2;
    F32 real1, real2;
    if (arg2 == 1u) {
        word0 = arg1;
        if (load<U8>(arg1, 20)) {
            real1 = load<F32>(arg1, 4);
            if (real1 != load<F32>(arg3, 8)) goto done5;
            real1 = load<F32>(arg1, 8);
            if (real1 != load<F32>(arg3, 12)) goto done5;
            real1 = load<F32>(arg1, 12);
            if (real1 != load<F32>(arg3, 0)) goto done5;
            word1 = 0u;
            real2 = load<F32>(arg1, 16);
            if (real2 == load<F32>(arg3, 4)) goto done3;
        done5:;
            word2 = load<U32>(arg1, 0);
            word2 = load<U32>(word2, 0);
            value5 = load<U32>(word2, 0);
            arg2 = load<U32>(value5, 4);
            value4 = (0u - arg2) & 3u;
            if ((value4 | 16u) > (load<U32>(value5, 8) - arg2)) {
                browserhooks491(value5, 16u, 4u);
                arg2 = load<U32>(value5, 4);
                value4 = (0u - arg2) & 3u;
            }
            arg2 = arg2 + value4;
            store<U32>(value5, 4, (arg2 + 16u));
            value5 = arg1 + 4u;
            store<U64>(arg2, 8, load<U64>(value5, 8));
            store<U64>(arg2, 0, load<U64>(value5, 0));
            buffers633(load<U32>(arg1, 0), arg2);
            store<U8>(arg1, 20, 0u);
        }
        store<U64>(arg1, 4, load<U64>(arg3, 0));
        store<U64>(arg1, 12, load<U64>(arg3, 8));
        word1 = 1u;
    done3:;
        store<U8>(word0, 20, word1);
        return;
    }
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    value4 = load<U32>(word0, 0);
    switch ((arg2 - 2u)) {
        case 0: goto done10;
        case 1: goto done9;
        case 2: goto done8;
        default: goto done7;
    }
done10:;
    arg2 = load<U32>(value4, 4);
    value5 = (0u - arg2) & 3u;
    if ((value5 | 24u) > (load<U32>(value4, 8) - arg2)) {
        browserhooks491(value4, 24u, 4u);
        arg2 = load<U32>(value4, 4);
        value5 = (0u - arg2) & 3u;
    }
    word0 = value4;
    value4 = arg2 + value5;
    store<U32>(word0, 4, (value4 + 24u));
    store<U64>(value4, 16, load<U64>(arg3, 16));
    store<U64>(value4, 8, load<U64>(arg3, 8));
    store<U64>(value4, 0, load<U64>(arg3, 0));
    if (load<U8>(arg1, 20)) {
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 0);
        arg3 = load<U32>(word1, 0);
        arg2 = load<U32>(arg3, 4);
        value5 = (0u - arg2) & 3u;
        if ((value5 | 16u) > (load<U32>(arg3, 8) - arg2)) {
            browserhooks491(arg3, 16u, 4u);
            arg2 = load<U32>(arg3, 4);
            value5 = (0u - arg2) & 3u;
        }
        arg2 = arg2 + value5;
        store<U32>(arg3, 4, (arg2 + 16u));
        store<U64>(arg2, 8, load<U64>(arg1, 12));
        store<U64>(arg2, 0, load<U64>(arg1, 4));
        buffers633(load<U32>(arg1, 0), arg2);
        store<U8>(arg1, 20, 0u);
    }
    buffers1849(load<U32>(arg1, 0), value4);
    return;
done9:;
    arg2 = load<U32>(value4, 4);
    value5 = (0u - arg2) & 3u;
    if ((value5 | 24u) > (load<U32>(value4, 8) - arg2)) {
        browserhooks491(value4, 24u, 4u);
        arg2 = load<U32>(value4, 4);
        value5 = (0u - arg2) & 3u;
    }
    word0 = value4;
    value4 = arg2 + value5;
    store<U32>(word0, 4, (value4 + 24u));
    store<U64>(value4, 16, load<U64>(arg3, 16));
    store<U64>(value4, 8, load<U64>(arg3, 8));
    store<U64>(value4, 0, load<U64>(arg3, 0));
    if (load<U8>(arg1, 20)) {
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 0);
        arg3 = load<U32>(word1, 0);
        arg2 = load<U32>(arg3, 4);
        value5 = (0u - arg2) & 3u;
        if ((value5 | 16u) > (load<U32>(arg3, 8) - arg2)) {
            browserhooks491(arg3, 16u, 4u);
            arg2 = load<U32>(arg3, 4);
            value5 = (0u - arg2) & 3u;
        }
        arg2 = arg2 + value5;
        store<U32>(arg3, 4, (arg2 + 16u));
        store<U64>(arg2, 8, load<U64>(arg1, 12));
        store<U64>(arg2, 0, load<U64>(arg1, 4));
        buffers633(load<U32>(arg1, 0), arg2);
        store<U8>(arg1, 20, 0u);
    }
    buffers1363(load<U32>(arg1, 0), value4, arg4);
    return;
done8:;
    arg2 = load<U32>(value4, 4);
    value5 = (0u - arg2) & 3u;
    if ((value5 | 32u) > (load<U32>(value4, 8) - arg2)) {
        browserhooks491(value4, 32u, 4u);
        arg2 = load<U32>(value4, 4);
        value5 = (0u - arg2) & 3u;
    }
    word0 = value4;
    value4 = arg2 + value5;
    store<U32>(word0, 4, (value4 + 32u));
    store<U64>(value4, 24, load<U64>(arg3, 24));
    store<U64>(value4, 16, load<U64>(arg3, 16));
    store<U64>(value4, 8, load<U64>(arg3, 8));
    store<U64>(value4, 0, load<U64>(arg3, 0));
    if (load<U8>(arg1, 20)) {
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 0);
        arg3 = load<U32>(word1, 0);
        arg2 = load<U32>(arg3, 4);
        value5 = (0u - arg2) & 3u;
        if ((value5 | 16u) > (load<U32>(arg3, 8) - arg2)) {
            browserhooks491(arg3, 16u, 4u);
            arg2 = load<U32>(arg3, 4);
            value5 = (0u - arg2) & 3u;
        }
        arg2 = arg2 + value5;
        store<U32>(arg3, 4, (arg2 + 16u));
        store<U64>(arg2, 8, load<U64>(arg1, 12));
        store<U64>(arg2, 0, load<U64>(arg1, 4));
        buffers633(load<U32>(arg1, 0), arg2);
        store<U8>(arg1, 20, 0u);
    }
    buffers1851(load<U32>(arg1, 0), value4);
done7:;
}

// 原函式 1020
void recordwriters1020(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    if (load<U8>(input, 20)) {
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 0);
        value1 = load<U32>(word1, 0);
        value2 = load<U32>(value1, 4);
        value3 = (0u - value2) & 3u;
        if ((value3 | 16u) > (load<U32>(value1, 8) - value2)) {
            browserhooks491(value1, 16u, 4u);
            value2 = load<U32>(value1, 4);
            value3 = (0u - value2) & 3u;
        }
        word0 = value1;
        value1 = value2 + value3;
        store<U32>(word0, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 12));
        store<U64>(value1, 0, load<U64>(input, 4));
        buffers633(load<U32>(input, 0), value1);
        store<U8>(input, 20, 0u);
    }
}

// 原函式 1021
void recordwriters1021(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    value3 = load<U32>(arg1, 0);
    if (value3) {
        value5 = arg1;
        do {
            value4 = value3;
            value6 = load<U32>(value4, 8);
            value3 = load<U32>(value4, 4);
            if (arg2 == value3) {
                word0 = load<U32>(value6, 16);
                if (word0 == load<U32>(arg3, 16)) goto done5;
                store<U32>(value4, 4, arg3);
                store<U8>(arg3, 26, 1u);
                value3 = arg3;
            }
            if (arg2 == value6) {
                word0 = load<U32>(value3, 16);
                if (word0 == load<U32>(arg3, 16)) goto done5;
                store<U32>(value4, 8, arg3);
                store<U8>(arg3, 26, 1u);
            }
            value6 = load<U32>(value4, 16);
            value3 = load<U32>(value4, 12);
            if (arg2 == value3) {
                word0 = load<U32>(value6, 16);
                if (word0 == load<U32>(arg3, 16)) goto done5;
                store<U32>(value4, 12, arg3);
                store<U8>(arg3, 26, 1u);
                value3 = arg3;
            }
            if (arg2 == value6) {
                word0 = load<U32>(value3, 16);
                if (word0 == load<U32>(arg3, 16)) goto done5;
                store<U32>(value4, 16, arg3);
                store<U8>(arg3, 26, 1u);
            }
            value3 = load<U32>(value4, 0);
            value5 = value4;
            goto done4;
        done5:;
            value3 = load<U32>(value4, 0);
            store<U32>(value5, 0, value3);
        done4:;
        } while (value3);
    }
    value3 = load<U32>(arg1, 4);
    if (value3) {
        value5 = arg1 + 4u;
        do {
            arg1 = value3;
            value4 = load<U32>(arg1, 8);
            value3 = load<U32>(arg1, 4);
            if (arg2 == value3) {
                word0 = load<U32>(value4, 16);
                if (word0 == load<U32>(arg3, 16)) goto done13;
                store<U32>(arg1, 4, arg3);
                store<U8>(arg3, 26, 1u);
                value3 = arg3;
            }
            if (arg2 == value4) {
                word0 = load<U32>(value3, 16);
                if (word0 == load<U32>(arg3, 16)) goto done13;
                store<U32>(arg1, 8, arg3);
                store<U8>(arg3, 26, 1u);
            }
            value4 = load<U32>(arg1, 16);
            value3 = load<U32>(arg1, 12);
            if (arg2 == value3) {
                word0 = load<U32>(value4, 16);
                if (word0 == load<U32>(arg3, 16)) goto done13;
                store<U32>(arg1, 12, arg3);
                store<U8>(arg3, 26, 1u);
                value3 = arg3;
            }
            if (arg2 == value4) {
                word0 = load<U32>(value3, 16);
                if (word0 == load<U32>(arg3, 16)) goto done13;
                store<U32>(arg1, 16, arg3);
                store<U8>(arg3, 26, 1u);
            }
            value3 = load<U32>(arg1, 0);
            value5 = arg1;
            goto done12;
        done13:;
            value3 = load<U32>(arg1, 0);
            store<U32>(value5, 0, value3);
        done12:;
        } while (value3);
    }
}

// 原函式 1022
U32 recordwriters1022(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    value5 = load<U32>(arg2, 200);
    if (!value5) {
        value3 = arg2;
        goto done3;
    }
    value2 = arg1;
    do {
        value6 = value3;
        value2 = load<U32>(value2, 200);
        if (!value2) goto done6;
        value3 = value6 + 1u;
    } while (arg1 != value2);
done6:;
    value2 = arg2;
    do {
        value3 = value4;
        value2 = load<U32>(value2, 200);
        if (!value2) goto done8;
        value4 = value3 + 1u;
    } while (arg2 != value2);
done8:;
    if (value3 <= value6) {
        value2 = arg2;
        do {
            if (arg1 == value2) {
                return 1u;
            }
            value2 = load<U32>(value2, 200);
            word0 = value2;
        } while (word0 != arg2);
        value2 = arg2;
        do {
            value3 = load<U32>(value2, 200);
            value5 = 0u;
            store<U32>(value2, 200, 0u);
            word0 = recordwriters1022(arg1, value2);
            value2 = value3;
            word0 = value2;
        } while (word0 != arg2);
        goto done2;
    }
    if (!load<U32>(arg1, 200)) {
        value3 = arg1;
        arg1 = arg2;
        goto done3;
    }
    value2 = arg1;
    do {
        if (arg2 == value2) {
            return 1u;
        }
        value2 = load<U32>(value2, 200);
        word0 = value2;
    } while (word0 != arg1);
    value2 = arg1;
    do {
        value3 = load<U32>(value2, 200);
        value5 = 0u;
        store<U32>(value2, 200, 0u);
        word0 = recordwriters1022(arg2, value2);
        value2 = value3;
        word0 = value2;
    } while (word0 != arg1);
    goto done2;
done3:;
    value4 = arg1 + 200u;
    value5 = U32(value5 != 0u);
    arg2 = load<U32>(arg1, 200);
    word0 = arg2;
    if (!word0) {
        store<U32>(arg1, 200, arg1);
        goto done17;
    }
    if (arg1 != load<U32>(arg2, 200)) {
        value6 = arg1;
        value4 = 0u;
    repeat20:;
        value2 = arg2;
        word0 = recordwriters1872(value3, value6);
        if (word0 != U32(value4 & U32(U32(load<U8>(value3, 230)) != 0u))) {
            value4 = value6 + 200u;
            arg1 = value2;
            goto done17;
        }
        if (arg1 != value2) goto done22;
        if (((value4 ^ 1u) & 1u)) goto done22;
        return value5;
    done22:;
        value4 = U32(U32(arg1 == value2) | value4);
        arg2 = load<U32>(value2, 200);
        value6 = value2;
        goto repeat20;
    }
    value2 = recordwriters1872(value3, arg1);
    arg1 = value2 ? arg2 : arg1;
    value4 = value2 ? value4 : (arg2 + 200u);
done17:;
    store<U32>(value4, 0, value3);
    store<U32>(value3, 200, arg1);
done2:;
    return (value5 | 1u);
}

// 原函式 1023
void recordwriters1023(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    F64 value7 = 0, value8 = 0, value10 = 0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    F32 value12 = 0, value13 = 0, real0, real1;
    value1 = load<U32>(input, 208);
    word0 = value1;
    if (!word0) {
        store<U8>(input, 226, 1u);
        return;
    }
    value8 = load<F64>(input, 136);
    magnitude = __builtin_fabs(value8);
    value10 = load<F64>(input, 128);
    magnitude2 = __builtin_fabs(value10);
    word0 = load<U32>(value1, 32);
    value2 = load<U32>(word0, 196);
    word0 = value2;
    if (word0 == 1u) goto done4;
    value12 = F32(magnitude2);
    real0 = value12;
    value13 = F32(magnitude);
    real1 = value13;
    if (U32(real0 <= 9.5367431640625e-07f) & U32(real1 <= 9.5367431640625e-07f)) goto done3;
    value1 = __builtin_bit_cast(U32, value12);
    value3 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
    word0 = value3;
    value1 = __builtin_bit_cast(U32, value13);
    value1 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
    word1 = value1;
    if (S32(word0) >= S32((word1 + 16u))) goto done4;
    if (S32(value1) < S32((value3 + 16u))) goto done3;
done4:;
    value7 = magnitude2 - magnitude;
done3:;
    word1 = U32(U32(U32(value7 > 0.0) + U32(value7 >= 0.0)) * 36u) + U32(U32(U32(value8 > 0.0) + U32(value8 >= 0.0)) * 12u);
    value1 = load<U32>(U32(U32(word1 + U32(U32(U32(value10 > 0.0) + U32(value10 >= 0.0)) << 2)) + 4560176u), 0u);
    value3 = (value1 << 1) | 1u;
    store<U8>(input, 224, value3);
    if (!(value1 & 64u)) {
        if (!load<U8>(input, 160)) {
            store<U8>(input, 225, value3);
            store<U32>(input, 220, (1u << (value3 & 31)));
            return;
        }
        value8 = load<F64>(input, 152);
        magnitude3 = __builtin_fabs(value8);
        value10 = load<F64>(input, 144);
        magnitude4 = __builtin_fabs(value10);
        if (value2 == 1u) goto done9;
        value7 = 0.0;
        value12 = F32(magnitude4);
        real0 = value12;
        value13 = F32(magnitude3);
        real1 = value13;
        if (U32(real0 <= 9.5367431640625e-07f) & U32(real1 <= 9.5367431640625e-07f)) goto done8;
        value1 = __builtin_bit_cast(U32, value12);
        value2 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
        word0 = value2;
        value1 = __builtin_bit_cast(U32, value13);
        value1 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
        word1 = value1;
        if (S32(word0) >= S32((word1 + 16u))) goto done9;
        if (S32(value1) < S32((value2 + 16u))) goto done8;
    done9:;
        value7 = magnitude4 - magnitude3;
    done8:;
        word1 = U32(U32(U32(value7 > 0.0) + U32(value7 >= 0.0)) * 36u) + U32(U32(U32(value8 > 0.0) + U32(value8 >= 0.0)) * 12u);
        value1 = load<U32>(U32(U32(word1 + U32(U32(U32(value10 > 0.0) + U32(value10 >= 0.0)) << 2)) + 4560176u), 0u);
        value2 = (value1 << 1) | 1u;
        store<U8>(input, 225, value2);
        if (!(value1 & 64u)) goto done5;
    }
    store<U16>(input, 224, 65535u);
    store<U8>(input, 227, 1u);
    store<U32>(input, 220, 0u);
    return;
done5:;
    value5 = value3 & 3u;
    value4 = value2 & 255u;
    word0 = value4;
    value1 = S32((value3 << 24)) >> (24 & 31);
    word1 = value1;
    if (word0 != word1) goto done10;
    if (value5 == 3u) goto done10;
    store<U32>(input, 220, (1u << (value4 & 31)));
    return;
done10:;
    value4 = S32((value2 << 24)) >> (24 & 31);
    value6 = S32(value1) > S32(value4);
    value4 = U32(U32(S32(((value6 ? value1 : value4) - (value6 ? value4 : value1))) > 16) ^ U32(S32(value1) <= S32(value4)));
    if (value5 == 3u) {
        value1 = ((value4 ? 1u : 31u) + value3) & 30u;
        store<U8>(input, 224, value1);
    }
    if ((value2 & 3u) == 3u) {
        value2 = ((value4 ? 31u : 1u) + value2) & 30u;
        store<U8>(input, 225, value2);
    }
    value2 = S32((value2 << 24)) >> (24 & 31);
    value4 = S32(value1) > S32(value2);
    value3 = value4 ? value1 : value2;
    word0 = value3;
    value1 = value4 ? value2 : value1;
    word1 = value1;
    if (S32((word0 - word1)) <= 16) {
        store<U32>(input, 220, ((4294967295u >> (((value1 - value3) + 31u) & 31)) << (value1 & 31)));
        return;
    }
    store<U32>(input, 220, ((4294967295u << (value3 & 31)) | (4294967295u >> ((31u - value1) & 31))));
}

// 原函式 1024
void recordwriters1024(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word2;
    U32 word3;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F64 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F64 value34 = 0, value35 = 0, value36 = 0, value37 = 0, decimal1, decimal2;
    F64 magnitude;
    F64 decimal0;
    F32 value38 = 0, value39 = 0, value40 = 0, value41 = 0, real0;
    U64 value42 = 0;
    frame = clientmem::pushframe(32);
    store<U32>(input, 204, 0u);
    store<U8>(input, 226, 0u);
    value2 = load<U32>(input, 208);
    word0 = value2;
    if (!word0) {
        store<U8>(input, 226, 1u);
        goto done2;
    }
    value1 = load<U32>(value2, 32);
    value3 = load<U32>(value1, 164);
    value7 = input + 64u;
    buffers1151(value1, value2, load<U32>(input, 212), value7);
    store<U64>(input, 56, load<U64>(input, 120));
    store<U64>(input, 48, load<U64>(input, 112));
    store<U64>(input, 40, load<U64>(input, 104));
    store<U64>(input, 32, load<U64>(input, 96));
    store<U64>(input, 24, load<U64>(input, 88));
    store<U64>(input, 16, load<U64>(input, 80));
    store<U64>(input, 8, load<U64>(input, 72));
    store<U64>(input, 0, load<U64>(input, 64));
    value2 = load<U32>(value1, 196);
    recordwriters1862(value7, value2);
    if (!(value2 != 1u)) goto branch6;
    if (!load<U8>(input, 160)) {
        value1 = value7 + ((value2 - ((value2 + 1u) >> 2)) << 4);
        store<U64>(input, 80, load<U64>(value1, 0));
        store<U64>(input, 88, load<U64>(value1, 8));
        value42 = load<U64>(value1, 0);
        store<U64>(input, 24, load<U64>(value1, 8));
        store<U64>(input, 16, value42);
        store<U64>(input, 168, 0ull);
        value14 = F64(F32(load<F64>(input, 80)));
        value13 = F64(F32(load<F64>(input, 64)));
        store<F64>(input, 184, (value14 - value13));
        value11 = F64(F32(load<F64>(input, 72)));
        value10 = F64(F32(load<F64>(input, 88)));
        store<F64>(input, 176, (value11 - value10));
        store<F64>(input, 192, ((value13 * value10) - (value11 * value14)));
    }
    switch ((value2 - 2u)) {
        case 0: goto done5;
        case 1: goto done5;
        case 2: goto done4;
        default: goto done2;
    }
branch6:;
    value2 = load<U32>(input, 208);
    decimal1 = load<F64>(value2, 0);
    word2 = load<U32>(input, 212);
    value1 = value3 + U32(U32(decimal1 < load<F64>(word2, 0)) << 3);
    value40 = load<F32>(value1, 4);
    value41 = load<F32>(value2, 12);
    value39 = load<F32>(value1, 0);
    value38 = load<F32>(value2, 8);
    store<U64>(input, 168, 0ull);
    value14 = F64(value39);
    value13 = F64(value38);
    store<F64>(input, 184, (value14 - value13));
    value11 = F64(value41);
    value10 = F64(value40);
    store<F64>(input, 176, (value11 - value10));
    store<F64>(input, 192, ((value13 * value10) - (value11 * value14)));
    goto done2;
done5:;
    value13 = load<F64>(input, 64);
    value11 = load<F64>(input, 88);
    value15 = load<F64>(input, 72);
    value10 = load<F64>(input, 80);
    value14 = (value13 * value11) - (value15 * value10);
    value18 = value10 - value13;
    value12 = value15 - value11;
    decimal0 = value12;
    if (decimal0 != 0.0) {
        value16 = load<F64>(input, 104);
        goto done8;
    }
    if (value18 == 0.0) {
        value16 = load<F64>(input, 104);
        value10 = load<F64>(input, 96);
        value14 = (value13 * value16) - (value15 * value10);
        value18 = value10 - value13;
        value12 = value15 - value16;
        goto done8;
    }
    decimal1 = 2.220446049250313e-16;
    value16 = load<F64>(input, 104);
    value12 = U32(value18 < 0.0) ? value12 : (U32(value15 > value16) ? decimal1 : value12);
done8:;
    store<F64>(input, 168, (-(value14 + ((value12 * load<F64>(input, 96)) + (value18 * value16)))));
    goto done2;
done4:;
    value12 = load<F64>(input, 64);
    value11 = load<F64>(input, 88);
    value15 = load<F64>(input, 72);
    value10 = load<F64>(input, 80);
    value14 = (value12 * value11) - (value15 * value10);
    value10 = value10 - value12;
    value17 = value15 - value11;
    decimal0 = value17;
    if (decimal0 != 0.0) {
        value11 = value10;
        goto done11;
    }
    if (value10 != 0.0) {
        value11 = value10;
        word0 = 2u;
        goto done14;
    }
    value13 = load<F64>(input, 104);
    value11 = load<F64>(input, 96);
    value14 = (value12 * value13) - (value15 * value11);
    value11 = value11 - value12;
    value17 = value15 - value13;
    decimal0 = value17;
    if (decimal0 != 0.0) goto done11;
    if (!(value11 == 0.0)) {
        word0 = 3u;
    done14:;
        value1 = word0;
        if (value11 < 0.0) goto done11;
        value13 = load<F64>((value7 + (value1 << 4)), 8u);
        value39 = F32(value13);
        value38 = F32(value15);
        real0 = value38;
        if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
            word0 = 0u;
            if (__builtin_fabsf(value39) <= 9.5367431640625e-07f) goto done16;
        }
        value1 = __builtin_bit_cast(U32, value38);
        value2 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
        value1 = __builtin_bit_cast(U32, value39);
        value1 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
        word0 = U32(S32(value2) >= S32((value1 + 16u))) | U32(S32(value1) >= S32((value2 + 16u)));
    done16:;
        if (!(!word0)) {
            if (!U32(value13 < value15)) goto done11;
            value17 = 2.220446049250313e-16;
            goto done11;
        }
        decimal1 = 2.220446049250313e-16;
        word3 = value15 > load<F64>(input, 120);
        value17 = U32(value10 == 0.0) ? value17 : (word3 ? decimal1 : value17);
        goto done11;
    }
    value13 = load<F64>(input, 120);
    value10 = load<F64>(input, 112);
    value14 = (value12 * value13) - (value15 * value10);
    value11 = value10 - value12;
    value17 = value15 - value13;
done11:;
    decimal2 = value17 * load<F64>(input, 112);
    store<F64>(input, 168, (-(value14 + (decimal2 + (value11 * load<F64>(input, 120))))));
    value10 = F64(load<F32>(value3, 16));
    value16 = F64(load<F32>(value3, 8));
    value21 = F64(load<F32>(value3, 0));
    value12 = (value10 - (value16 + value16)) + value21;
    value19 = F64(load<F32>(value3, 12));
    value11 = F64(load<F32>(value3, 20));
    decimal1 = ((value19 - value11) * 3.0) + F64(load<F32>(value3, 28));
    value15 = F64(load<F32>(value3, 4));
    value14 = decimal1 - value15;
    value10 = (((value16 - value10) * 3.0) + F64(load<F32>(value3, 24))) - value21;
    value13 = (value11 - (value19 + value19)) + value15;
    decimal0 = (value12 * value14) - (value10 * value13);
    value11 = value16 - value21;
    decimal2 = value10;
    value10 = value19 - value15;
    value5 = recordwriters573(decimal0, ((value11 * value14) - (decimal2 * value10)), ((value11 * value13) - (value12 * value10)), frame);
    word0 = load<U32>(input, 212);
    value13 = load<F64>(word0, 0);
    word0 = load<U32>(input, 208);
    value11 = load<F64>(word0, 0);
    if (S32(value5) <= 0) goto done19;
    value2 = 0u;
    if (value5 != 1u) {
        value8 = value5 & 1u;
        value9 = value5 & 4294967294u;
        do {
            value6 = value2 << 3;
            value1 = frame + value6;
            value10 = load<F64>(value1, 0);
            decimal1 = value10;
            if (!U32(((value11 - decimal1) * (value13 - value10)) <= 0.0)) {
                store<U64>(value1, 0, 13830554455654793216ull);
            }
            value1 = frame + (value6 | 8u);
            value10 = load<F64>(value1, 0);
            decimal1 = value10;
            if (!U32(((value11 - decimal1) * (value13 - value10)) <= 0.0)) {
                store<U64>(value1, 0, 13830554455654793216ull);
            }
            value2 = value2 + 2u;
            word0 = value2;
        } while (word0 != value9);
        if (!value8) goto done19;
    }
    value1 = frame + (value2 << 3);
    value10 = load<F64>(value1, 0);
    decimal1 = value10;
    if (((value11 - decimal1) * (value13 - value10)) <= 0.0) goto done19;
    store<U64>(value1, 0, 13830554455654793216ull);
done19:;
    value1 = frame + (value5 << 3);
    store<F64>(value1, 0, value11);
    store<F64>(value1, 8, value13);
    value6 = value5 + 2u;
    value2 = 0u;
    if (S32(value5) >= 0) {
        value1 = value6 & 536870911u;
        recordwriters1367((64u - (U32(__builtin_clzg((value1 - 2u), 32)) << 1)), frame, value1);
    }
    do {
        value1 = value2;
        value2 = value1 + 1u;
    } while ((load<F64>((frame + (value1 << 3)), 0u)) < 0.0);
    value2 = value1 << 1;
    word0 = value2;
    value8 = (value6 << 1) - 1u;
    if (S32(word0) < S32(value8)) {
        value16 = load<F64>(input, 64);
        value23 = load<F64>(input, 120);
        value20 = load<F64>(input, 72);
        value12 = load<F64>(input, 112);
        value30 = (value16 * value23) - (value20 * value12);
        value14 = load<F64>(input, 88);
        value13 = load<F64>(input, 80);
        value21 = (value16 * value14) - (value20 * value13);
        value11 = load<F64>(input, 104);
        value10 = load<F64>(input, 96);
        value24 = (value16 * value11) - (value20 * value10);
        value38 = F32(value20);
        value1 = __builtin_bit_cast(U32, value38);
        value9 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
        value6 = value9 + 16u;
        value31 = value12 - value16;
        value32 = value20 - value23;
        value19 = value13 - value16;
        value15 = value20 - value14;
        value25 = value10 - value16;
        value22 = value20 - value11;
        value26 = F64(load<F32>(value3, 28));
        value27 = F64(load<F32>(value3, 24));
        value33 = F64(load<F32>(value3, 20));
        value34 = F64(load<F32>(value3, 16));
        value35 = F64(load<F32>(value3, 12));
        value36 = F64(load<F32>(value3, 8));
        value28 = F64(load<F32>(value3, 4));
        value29 = F64(load<F32>(value3, 0));
        value39 = __builtin_fabsf(value38);
        do {
            value1 = U32(S32(value2) >> (1 & 31)) << 3;
            value12 = load<F64>((frame + value1), 0u);
            value17 = value28;
            if (value2 & 1u) {
                value12 = (value12 + (load<F64>((value1 + frame), 8u))) * 0.5;
            }
            decimal0 = value29;
            if (value12 == 0.0) goto done28;
            value17 = value26;
            decimal0 = value27;
            if (value12 == 1.0) goto done28;
            value10 = value12 * value12;
            value14 = value10 * value12;
            decimal1 = value10;
            value10 = 1.0 - value12;
            value13 = decimal1 * (value10 * 3.0);
            decimal2 = value10;
            value10 = value10 * value10;
            value11 = decimal2 * value10;
            value10 = (value10 * 3.0) * value12;
            value17 = (value14 * value26) + ((value13 * value33) + ((value11 * value28) + (value10 * value35)));
            decimal0 = (value14 * value27) + ((value13 * value34) + ((value11 * value29) + (value10 * value36)));
        done28:;
            value37 = decimal0;
            value12 = value21;
            value14 = value19;
            value16 = value15;
            if (value16 != 0.0) goto done30;
            if (value19 != 0.0) {
                value1 = 2u;
                value10 = value21;
                value11 = value19;
                value13 = value15;
                goto done31;
            }
            value1 = value22 != 0.0;
            value16 = value1 ? value22 : value32;
            value14 = value1 ? value25 : value31;
            value12 = value1 ? value24 : value30;
            if (value1) goto done30;
            value1 = 3u;
            value10 = value24;
            value13 = value22;
            value11 = value25;
            if (value11 == 0.0) goto done30;
        done31:;
            if (value11 < 0.0) goto done33;
            value14 = load<F64>((value7 + (value1 << 4)), 8u);
            value38 = F32(value14);
            word0 = U32(value39 <= 9.5367431640625e-07f) & U32(__builtin_fabsf(value38) <= 9.5367431640625e-07f);
            if (word0) goto done35;
            value1 = __builtin_bit_cast(U32, value38);
            value1 = U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1;
            if (U32(S32((value1 + 16u)) > S32(value9)) & U32(S32(value1) < S32(value6))) goto done35;
            if (!U32(value14 < value20)) goto done33;
            decimal0 = 2.220446049250313e-16;
            goto done34;
        done35:;
            decimal1 = 2.220446049250313e-16;
            decimal0 = U32(value19 == 0.0) ? value13 : (U32(value20 > value23) ? decimal1 : value13);
        done34:;
            value16 = decimal0;
            value12 = value10;
            value14 = value11;
            goto done30;
        done33:;
            value12 = value10;
            value14 = value11;
            value16 = value13;
        done30:;
            value10 = value12 + ((value16 * value37) + (value14 * value17));
            magnitude = __builtin_fabs(value18);
            word2 = magnitude < __builtin_fabs(value10);
            value18 = word2 ? value10 : value18;
            ++value2;
            word0 = value2;
        } while (S32(word0) < S32(value8));
    }
    store<F64>(input, 168, (-value18));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1025
void recordwriters1025(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    frame = stackptr - 80u;
    store<U32>(arg1, 16, 4559984u);
    store<U32>(arg1, 8, 4559976u);
    store<U32>(arg1, 4, 9u);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg1, 20, 4u);
    store<U32>(arg1, 12, 6u);
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U8>(arg1, 40, 0u);
    value6 = arg4;
    switch (arg4) {
        case 0: goto done2;
        case 1: goto done3;
        default: goto done4;
    }
done4:;
    __builtin_trap();
done3:;
    value6 = 1u;
done2:;
    store<U8>(arg1, 48, 4u);
    store<U32>(arg1, 44, value6);
    value7 = load<F32>(arg3, 8);
    value8 = load<F32>(arg3, 0);
    value9 = load<F32>(arg3, 4);
    value10 = load<F32>(arg3, 12);
    store<F32>(frame, 60, value10);
    value11 = F32(((F64(value9) + F64(value10)) * 0.5));
    store<F32>(frame, 68, value11);
    store<F32>(frame, 52, value11);
    store<F32>(frame, 64, value8);
    store<F32>(frame, 48, value7);
    store<F32>(frame, 44, value9);
    value11 = F32(((F64(value8) + F64(value7)) * 0.5));
    store<F32>(frame, 56, value11);
    store<F32>(frame, 40, value11);
    store<F32>(frame, 28, value10);
    store<F32>(frame, 20, value10);
    store<F32>(frame, 12, value9);
    store<F32>(frame, 24, value8);
    store<F32>(frame, 16, value7);
    store<F32>(frame, 8, value7);
    store<F32>(frame, 4, value9);
    store<F32>(frame, 0, value8);
    value6 = frame + 40u;
    store<U64>(arg2, 0, (load<U64>((value6 + ((arg5 & 3u) << 3)), 0u)));
    arg1 = arg4 ? 3u : 1u;
    arg3 = arg1 + U32(U32(arg4 != 0u) + arg5);
    store<U64>(arg2, 8, (load<U64>((frame + ((arg3 & 3u) << 3)), 0u)));
    arg4 = arg1 + arg5;
    store<U64>(arg2, 16, (load<U64>((((arg4 & 3u) << 3) + value6), 0u)));
    arg3 = arg1 + arg3;
    store<U64>(arg2, 24, (load<U64>((frame + ((arg3 & 3u) << 3)), 0u)));
    arg4 = arg1 + arg4;
    store<U64>(arg2, 32, (load<U64>((((arg4 & 3u) << 3) + value6), 0u)));
    arg3 = arg1 + arg3;
    store<U64>(arg2, 40, (load<U64>((frame + ((arg3 & 3u) << 3)), 0u)));
    arg4 = arg1 + arg4;
    store<U64>(arg2, 48, (load<U64>(((frame + 40u) + ((arg4 & 3u) << 3)), 0u)));
    store<U64>(arg2, 56, (load<U64>((frame + (((arg1 + arg3) & 3u) << 3)), 0u)));
    store<U64>(arg2, 64, (load<U64>(((((arg1 + arg4) & 3u) << 3) + value6), 0u)));
}

// 原函式 1031
void recordwriters1031(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 real0, real1, real2, real3;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 0);
    value4 = load<U32>(value2, 0) + 1u;
    store<U32>(value2, 0, value4);
    value7 = load<U32>(arg1, 4);
    value6 = value7 + (value4 * 40u);
    value2 = value6;
    word0 = value2;
    switch ((load<U32>(value5, 1228) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>(value2, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value8 = load<F32>(value2, 40);
    real0 = real0 - (value8 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value8 = load<F32>(value2, 40);
    real0 = real0 - value8;
done2:;
    value15 = real0;
    value5 = value7 + (value4 * 40u);
    value9 = load<F32>((value5 + 44u), 0u);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
    value2 = load<U32>(arg1, 16);
    value11 = load<F32>(value2, 28);
    real0 = value11;
    value12 = value15 + load<F32>(value2, 44);
    real1 = value12;
    value13 = load<F32>(value6, 24);
    real3 = value13;
    if (real0 > (real1 + (U32(value8 < value13) ? value8 : real3))) goto done6;
    if ((value11 + load<F32>(value2, 36)) < value12) goto done6;
    value8 = load<F32>(value2, 32);
    real0 = value8;
    value11 = load<F32>(value6, 28);
    real1 = U32(value9 < value11) ? value9 : value11;
    value11 = load<F32>(value2, 48) + value10;
    real2 = value11;
    if (real0 > (real1 + real2)) goto done6;
    if ((value8 + load<F32>(value2, 40)) < value11) goto done6;
    value2 = load<U32>(value2, 24);
    value14 = load<F32>(value2, 20);
    value17 = value14 * 0.0f;
    value8 = load<F32>(value2, 4);
    value9 = load<F32>(value2, 12);
    value11 = value17 + ((value8 * 0.0f) + value9);
    store<F32>((value2 + 12u), 0u, value11);
    value18 = load<F32>(value2, 16);
    value19 = value18 * 0.0f;
    value12 = load<F32>(value2, 0);
    value13 = load<F32>(value2, 8);
    value16 = value19 + ((value12 * 0.0f) + value13);
    store<F32>(value2, 8, value16);
    value14 = value14 + ((value8 * value15) + (value10 * value9));
    store<F32>(value2, 20, value14);
    value10 = value18 + ((value12 * value15) + (value10 * value13));
    store<F32>(value2, 16, value10);
    value8 = value17 + (value8 + (value9 * 0.0f));
    store<F32>(value2, 4, value8);
    value9 = value19 + (value12 + (value13 * 0.0f));
    store<F32>(value2, 0, value9);
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value12 = value8 * 0.0f;
    value13 = value11 * 0.0f;
    store<F32>(value2, 20, (value14 + (value12 + value13)));
    value17 = value9 * 0.0f;
    value18 = value16 * 0.0f;
    store<F32>(value2, 16, (value10 + (value17 + value18)));
    value14 = value14 * 0.0f;
    store<F32>(value2, 12, (value14 + (value12 + value11)));
    value10 = value10 * 0.0f;
    store<F32>(value2, 8, (value10 + (value17 + value16)));
    store<F32>(value2, 4, (value14 + (value8 + value13)));
    store<F32>(value2, 0, (value10 + (value9 + value18)));
    paths401(arg2, value2);
    store<U64>(value2, 16, load<U64>(frame, 24));
    store<U64>(value2, 8, load<U64>(frame, 16));
    store<U64>(value2, 0, load<U64>(frame, 8));
    store<U8>(value2, 48, 1u);
    word0 = load<U32>(arg1, 20);
    value10 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value13 = -value15;
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value8 * value13) - (value10 * value15))));
    value16 = load<F32>(arg2, 20);
    value14 = value16 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value14 + ((value9 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value15 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value8 + (value15 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value9 * value13) - (value11 * value10))));
    store<F32>(arg2, 4, (value14 + (value9 + (value11 * 0.0f))));
    value9 = load<F32>(value5, 44);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value9 + value10));
    clientmem::popframe(frame, 32);
}

// 原函式 1034
void recordwriters1034(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    if (arg1 != arg2) {
        do {
            word0 = indirect384((arg3 + 8608u));
            word0 = indirect384((arg3 + 7656u));
            word0 = indirect384((arg3 + 6704u));
            word0 = indirect384((arg3 + 5752u));
            word0 = indirect384((arg3 + 4800u));
            word0 = indirect384((arg3 + 3848u));
            word0 = indirect384((arg3 + 2896u));
            word0 = indirect384((arg3 + 1944u));
            word0 = indirect384((arg3 + 992u));
            word0 = indirect384((arg3 + 40u));
            store<U8>(arg3, 0, U32(load<U8>(arg1, 0)));
            recordwriters566((arg3 + 8u), (arg1 + 8u));
            arg3 = arg3 + 9536u;
            arg1 = arg1 + 9536u;
            word0 = arg1;
        } while (word0 != arg2);
    }
}

// 原函式 1035
void recordwriters1035(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1;
repeat2:;
    value6 = arg2 - 1u;
repeat3:;
    value3 = arg1;
    arg1 = arg2 - value3;
    switch (arg1) {
        case 0: goto done4;
        case 1: goto done4;
        case 2: goto done11;
        case 3: goto done7;
        case 4: goto done10;
        case 5: goto done9;
        default: goto done8;
    }
done11:;
    word0 = load<U8>(value6, 0);
    word1 = load<U8>(value3, 0);
    if (!localization512(word0, word1)) goto done4;
    arg1 = U32(load<U8>(value3, 0));
    store<U8>(value3, 0, U32(load<U8>(value6, 0)));
    store<U8>(value6, 0, arg1);
    return;
done10:;
    word0 = recordwriters826(value3, (value3 + 1u), (value3 + 2u));
    word0 = load<U8>(value6, 0);
    word1 = load<U8>(value3, 2);
    if (!localization512(word0, word1)) goto done4;
    arg1 = U32(load<U8>(value3, 2));
    store<U8>(value3, 2, U32(load<U8>(value6, 0)));
    store<U8>(value6, 0, arg1);
    word0 = load<U8>(value3, 2);
    word1 = load<U8>(value3, 1);
    if (!localization512(word0, word1)) goto done4;
    arg1 = U32(load<U8>(value3, 2));
    store<U8>(value3, 2, U32(load<U8>(value3, 1)));
    store<U8>(value3, 1, arg1);
    word1 = load<U8>(value3, 0);
    if (!localization512(arg1, word1)) goto done4;
    arg1 = U32(load<U8>(value3, 1));
    store<U8>(value3, 1, U32(load<U8>(value3, 0)));
    store<U8>(value3, 0, arg1);
    return;
done9:;
    word0 = recordwriters1461(value3, (value3 + 1u), (value3 + 2u), (value3 + 3u), value6);
    return;
done8:;
    if (S32(arg1) <= 30) {
        value5 = value3 + 2u;
        word0 = recordwriters826(value3, (value3 + 1u), value5);
        arg1 = value3 + 3u;
        word0 = arg1;
        if (word0 == arg2) goto done4;
        do {
            arg3 = arg1;
            word0 = load<U8>(arg3, 0);
            word1 = load<U8>(value5, 0);
            if (!(!localization512(word0, word1))) {
                value6 = U32(load<U8>(arg3, 0));
                value4 = arg3;
                do {
                    arg1 = value5;
                    store<U8>(value4, 0, U32(load<U8>(arg1, 0)));
                    if (arg1 == value3) {
                        arg1 = value3;
                        goto done16;
                    }
                    value4 = arg1;
                    value5 = arg1 - 1u;
                    word1 = load<U8>(value5, 0);
                } while (localization512(value6, word1));
            done16:;
                store<U8>(arg1, 0, value6);
            }
            value5 = arg3;
            arg1 = value5 + 1u;
            word0 = arg1;
        } while (word0 != arg2);
        goto done4;
    }
    if (!arg3) {
        if (arg2 == value3) goto done4;
        value4 = (arg1 - 2u) >> 1;
        do {
            arg3 = value4;
            recordwriters2068(value3, arg1, (value3 + arg3));
            --value4;
        } while (arg3);
        do {
            arg3 = U32(load<U8>(value3, 0));
            --arg2;
            store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
            store<U8>(arg2, 0, arg3);
            arg3 = arg1 - 1u;
            recordwriters2068(value3, arg3, value3);
            value4 = U32(arg1 > 2u);
            arg1 = arg3;
        } while (value4);
        goto done4;
    }
    value5 = value3 + (arg1 >> 1);
    if (arg1 >= 1000u) {
        arg1 = arg1 >> 2;
        word0 = recordwriters1461(value3, (value3 + arg1), value5, (arg1 + value5), value6);
        goto done21;
    }
    word0 = recordwriters826(value3, value5, value6);
done21:;
    value8 = word0;
    --arg3;
    arg1 = value6;
    word0 = load<U8>(value3, 0);
    word1 = load<U8>(value5, 0);
    if (!(!localization512(word0, word1))) {
        goto done23;
    }
    do {
        --arg1;
        word0 = arg1;
        if (word0 == value3) {
            value4 = value3 + 1u;
            word0 = load<U8>(value3, 0);
            word1 = load<U8>(value6, 0);
            if (localization512(word0, word1)) goto done5;
            if (value4 == value6) goto done4;
            do {
                word0 = load<U8>(value3, 0);
                word1 = load<U8>(value4, 0);
                if (!(!localization512(word0, word1))) {
                    arg1 = U32(load<U8>(value4, 0));
                    store<U8>(value4, 0, U32(load<U8>(value6, 0)));
                    store<U8>(value6, 0, arg1);
                    ++value4;
                    goto done5;
                }
                ++value4;
                word0 = value4;
            } while (word0 != value6);
            goto done4;
        }
        word0 = load<U8>(arg1, 0);
        word1 = load<U8>(value5, 0);
    } while (!localization512(word0, word1));
    value4 = U32(load<U8>(value3, 0));
    store<U8>(value3, 0, U32(load<U8>(arg1, 0)));
    store<U8>(arg1, 0, value4);
    ++value8;
done23:;
    value4 = value3 + 1u;
    word0 = value4;
    if (word0 >= arg1) goto done6;
repeat29:;
    value7 = value4;
    value4 = value7 + 1u;
    word0 = load<U8>(value7, 0);
    word1 = load<U8>(value5, 0);
    if (localization512(word0, word1)) goto repeat29;
    do {
        --arg1;
        word0 = load<U8>(arg1, 0);
        word1 = load<U8>(value5, 0);
    } while (!localization512(word0, word1));
    if (arg1 < value7) {
        value4 = value7;
        goto done6;
    }
    value9 = U32(load<U8>(value7, 0));
    store<U8>(value7, 0, U32(load<U8>(arg1, 0)));
    store<U8>(arg1, 0, value9);
    value5 = U32(U32(value5 == value7) ? arg1 : value5);
    ++value8;
    goto repeat29;
done7:;
    word0 = recordwriters826(value3, (value3 + 1u), value6);
    goto done4;
done6:;
    if (value4 == value5) goto done32;
    word0 = load<U8>(value5, 0);
    word1 = load<U8>(value4, 0);
    if (!localization512(word0, word1)) goto done32;
    arg1 = U32(load<U8>(value4, 0));
    store<U8>(value4, 0, U32(load<U8>(value5, 0)));
    store<U8>(value5, 0, arg1);
    ++value8;
done32:;
    if (!value8) {
        value5 = recordwriters2067(value3, value4);
        arg1 = value4 + 1u;
        word0 = arg1;
        if (!(!recordwriters2067(word0, arg2))) {
            arg1 = value3;
            arg2 = value4;
            if (!value5) goto repeat2;
            goto done4;
        }
        if (value5) goto repeat3;
    }
    if ((value4 - value3) < (arg2 - value4)) {
        recordwriters1035(value3, value4, arg3);
        arg1 = value4 + 1u;
        goto repeat3;
    }
    recordwriters1035((value4 + 1u), arg2, arg3);
    arg1 = value3;
    arg2 = value4;
    goto repeat2;
done5:;
    value5 = value6;
    word1 = value5;
    if (value4 == word1) goto done4;
repeat36:;
    arg1 = value4;
    value4 = arg1 + 1u;
    word0 = load<U8>(value3, 0);
    word1 = load<U8>(arg1, 0);
    if (!localization512(word0, word1)) goto repeat36;
    do {
        word0 = load<U8>(value3, 0);
        --value5;
        word1 = load<U8>(value5, 0);
    } while (localization512(word0, word1));
    if (arg1 >= value5) goto repeat3;
    value7 = U32(load<U8>(arg1, 0));
    store<U8>(arg1, 0, U32(load<U8>(value5, 0)));
    store<U8>(value5, 0, value7);
    goto repeat36;
done4:;
}

// 原函式 1037
void recordwriters1037(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    F32 maximum4;
    U32 frame = 0, value14 = 0, value15 = 0, value16 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    value14 = arg2 + 912u;
    if (load<U8>(arg2, 1136)) goto done2;
    value7 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 8);
    value8 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 0);
    value10 = paths389(arg2);
    value11 = load<F32>(arg2, 40);
    value9 = load<F32>(arg2, 44);
    value15 = load<U32>(arg2, 56);
    if (value15) {
        value16 = arg2 + 52u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 8u), value16, arg3);
            value12 = load<F32>(frame, 8);
            value6 = U32(value6 < value12) ? value12 : value6;
            value5 = value5 + load<F32>(frame, 12);
            ++arg3;
            word0 = arg3;
        } while (word0 != value15);
    }
    store<U64>(arg2, 1128, 4751297607996276736ull);
    store<U64>(arg2, 1120, 4751297607996276736ull);
    store<U64>(arg2, 1112, 4751297607996276736ull);
    store<F32>(arg2, 1104, value3);
    store<F32>(arg2, 1096, value4);
    store<U64>(arg2, 1088, 4728779608739020800ull);
    store<U64>(arg2, 1080, 4728779608739020800ull);
    store<U64>(arg2, 1072, 4728779608739020800ull);
    store<F32>(arg2, 1064, value3);
    store<F32>(arg2, 1056, value4);
    store<F32>(arg2, 1052, value5);
    store<F32>(arg2, 1048, value6);
    store<F32>(arg2, 1044, value5);
    store<F32>(arg2, 1040, value6);
    store<F32>(arg2, 1036, value5);
    store<F32>(arg2, 1032, value6);
    store<F32>(arg2, 1024, value3);
    store<F32>(arg2, 1016, value4);
    store<U64>(arg2, 1008, 4728779608739020800ull);
    store<U64>(arg2, 1000, 4728779608739020800ull);
    store<U64>(arg2, 992, 4728779608739020800ull);
    store<F32>(arg2, 984, value3);
    store<F32>(arg2, 976, value4);
    store<F32>(arg2, 948, value7);
    store<F32>(arg2, 944, value3);
    store<F32>(arg2, 940, value8);
    store<F32>(arg2, 936, value4);
    value3 = F32((F64(value9) * 1.4));
    store<F32>(arg2, 972, value3);
    store<F32>(arg2, 964, value3);
    store<F32>(arg2, 956, value3);
    value7 = __builtin_wasm_max_f32((value7 - value3), 0.0f);
    store<F32>(arg2, 988, value7);
    value8 = __builtin_wasm_max_f32((value8 - value3), 0.0f);
    store<F32>(arg2, 980, value8);
    word0 = arg2;
    real1 = value10;
    value4 = value9 * value11;
    value4 = value4 + value4;
    if (__builtin_fabsf(value4) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 968, value4);
    store<F32>(arg2, 960, value4);
    store<F32>(arg2, 952, value4);
    maximum = __builtin_wasm_max_f32((value7 + -20.0f), 0.0f);
    store<F32>(arg2, 1028, maximum);
    maximum2 = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(arg2, 1020, maximum2);
    value3 = ((((value3 + 0.0f) + 20.0f) + value5) + 20.0f) + 30.0f;
    store<F32>(arg2, 932, value3);
    store<F32>(arg2, 924, value3);
    store<F32>(arg2, 916, value3);
    maximum3 = __builtin_wasm_max_f32((maximum - value5), 0.0f);
    store<F32>(arg2, 1068, maximum3);
    value5 = __builtin_wasm_max_f32((maximum2 - value5), 0.0f);
    store<F32>(arg2, 1060, value5);
    store<F32>(arg2, 1108, (__builtin_wasm_max_f32((maximum3 + -20.0f), 0.0f)));
    store<F32>(arg2, 1100, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    value5 = U32(value4 > 0.0f) ? value4 : 0.0f;
    maximum4 = __builtin_wasm_max_f32((U32(value5 < value6) ? value6 : value5), 0.0f);
    value6 = __builtin_wasm_max_f32(maximum4, 100.0f);
    store<F32>(arg2, 928, value6);
    store<F32>(arg2, 920, value6);
    store<F32>(arg2, 912, value6);
    if (load<U8>(arg2, 1136)) goto done2;
    store<U8>(arg2, 1136, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value14, 0));
    store<U64>(arg1, 16, load<U64>(value14, 16));
    store<U64>(arg1, 8, load<U64>(value14, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 1038
void recordwriters1038(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real1;
    F32 maximum2;
    F32 real2;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    value15 = arg2 + 792u;
    if (load<U8>(arg2, 1016)) goto done2;
    value8 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 8);
    value9 = load<F32>(arg3, 4);
    value7 = load<F32>(arg3, 0);
    value12 = paths389(arg2);
    value13 = load<F32>(arg2, 40);
    value10 = load<F32>(arg2, 44);
    value16 = load<U32>(arg2, 56);
    if (value16) {
        value17 = arg2 + 52u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 8u), value17, arg3);
            value6 = load<F32>(frame, 8);
            value4 = U32(value4 < value6) ? value6 : value4;
            value5 = value5 + load<F32>(frame, 12);
            ++arg3;
            word0 = arg3;
        } while (word0 != value16);
    }
    store<U32>(arg2, 1012, 1105199104u);
    store<U32>(arg2, 1004, 1105199104u);
    store<U32>(arg2, 996, 1105199104u);
    store<F32>(arg2, 984, value3);
    store<F32>(arg2, 976, value7);
    store<U64>(arg2, 968, 4728779608739020800ull);
    store<U64>(arg2, 960, 4728779608739020800ull);
    store<U64>(arg2, 952, 4728779608739020800ull);
    store<F32>(arg2, 944, value3);
    store<F32>(arg2, 936, value7);
    store<F32>(arg2, 932, value5);
    store<F32>(arg2, 928, value4);
    store<F32>(arg2, 924, value5);
    store<F32>(arg2, 920, value4);
    store<F32>(arg2, 916, value5);
    store<F32>(arg2, 912, value4);
    store<F32>(arg2, 904, value3);
    store<F32>(arg2, 896, value7);
    store<U64>(arg2, 888, 4728779608739020800ull);
    store<U64>(arg2, 880, 4728779608739020800ull);
    store<U64>(arg2, 872, 4728779608739020800ull);
    store<F32>(arg2, 864, value3);
    store<F32>(arg2, 856, value7);
    store<F32>(arg2, 828, value8);
    store<F32>(arg2, 824, value3);
    store<F32>(arg2, 820, value9);
    store<F32>(arg2, 816, value7);
    value6 = F32((F64(value10) * 1.4));
    store<F32>(arg2, 852, value6);
    store<F32>(arg2, 844, value6);
    store<F32>(arg2, 836, value6);
    real1 = value3;
    value3 = load<F32>(arg2, 80);
    arg3 = value3 < 0.0f;
    value11 = arg3 ? real1 : value3;
    store<F32>(arg2, 1008, value11);
    value7 = arg3 ? value7 : value3;
    store<F32>(arg2, 1000, value7);
    store<F32>(arg2, 992, value7);
    value8 = __builtin_wasm_max_f32((value8 - value6), 0.0f);
    store<F32>(arg2, 868, value8);
    value9 = __builtin_wasm_max_f32((value9 - value6), 0.0f);
    store<F32>(arg2, 860, value9);
    word0 = arg2;
    real1 = value12;
    value3 = value10 * value13;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 848, value3);
    store<F32>(arg2, 840, value3);
    store<F32>(arg2, 832, value3);
    maximum = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(arg2, 908, maximum);
    maximum2 = __builtin_wasm_max_f32((value9 + -20.0f), 0.0f);
    store<F32>(arg2, 900, maximum2);
    value6 = ((((value6 + 0.0f) + 20.0f) + value5) + 20.0f) + 28.0f;
    store<F32>(arg2, 812, value6);
    store<F32>(arg2, 804, value6);
    store<F32>(arg2, 796, value6);
    value6 = __builtin_wasm_max_f32((maximum - value5), 0.0f);
    store<F32>(arg2, 948, value6);
    value5 = __builtin_wasm_max_f32((maximum2 - value5), 0.0f);
    store<F32>(arg2, 940, value5);
    store<F32>(arg2, 988, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(arg2, 980, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    value5 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value4 = __builtin_wasm_max_f32((U32(value4 > value5) ? value4 : value5), 0.0f);
    store<F32>(arg2, 808, (U32(value4 < value11) ? value11 : value4));
    value4 = U32(value4 < value7) ? value7 : value4;
    store<F32>(arg2, 800, value4);
    store<F32>(arg2, 792, value4);
    if (load<U8>(arg2, 1016)) goto done2;
    store<U8>(arg2, 1016, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value15, 0));
    store<U64>(arg1, 16, load<U64>(value15, 16));
    store<U64>(arg1, 8, load<U64>(value15, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 1039
void recordwriters1039(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word2;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 real1;
    F32 maximum;
    U64 value19 = 0;
    frame = clientmem::pushframe(160);
    value4 = arg2 + 2680u;
    if (load<U8>(arg2, 2984)) goto done2;
    store<U64>(frame, 80, (load<U64>((arg3 + 8u), 0u)));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    store<U64>(frame, 128, load<U64>(arg3, 8));
    store<U64>(frame, 120, load<U64>(arg3, 0));
    value11 = paths389(arg2);
    value12 = load<F32>(arg2, 40);
    real1 = load<F32>(frame, 84);
    value15 = load<F32>(arg2, 44);
    value10 = F32((F64(value15) * 1.4));
    value7 = __builtin_wasm_max_f32((real1 - value10), 0.0f);
    store<F32>(frame, 84, value7);
    store<U64>(frame, 112, load<U64>(frame, 80));
    value8 = __builtin_wasm_max_f32((value7 + -20.0f), 0.0f);
    store<F32>(frame, 84, value8);
    store<U64>(frame, 96, load<U64>(frame, 80));
    real1 = load<F32>(frame, 76) - value10;
    value7 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 76, value7);
    value19 = load<U64>(frame, 72);
    value13 = __builtin_wasm_max_f32((value7 + -20.0f), 0.0f);
    store<F32>(frame, 76, value13);
    store<U64>(frame, 104, value19);
    store<U64>(frame, 88, load<U64>(frame, 72));
    value7 = 0.0f;
    value5 = load<U32>(arg2, 56);
    if (value5) {
        value6 = arg2 + 52u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 136u), value6, arg3);
            value14 = load<F32>(frame, 136);
            value7 = U32(value7 < value14) ? value14 : value7;
            value9 = value9 + load<F32>(frame, 140);
            ++arg3;
            word0 = arg3;
        } while (word0 != value5);
    }
    value8 = __builtin_wasm_max_f32((value8 - value9), 0.0f);
    store<F32>(frame, 84, value8);
    value5 = frame + 64u;
    store<U64>(value5, 0, load<U64>(frame, 80));
    value8 = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(frame, 84, value8);
    store<U64>(frame, 48, load<U64>(frame, 80));
    value8 = __builtin_wasm_max_f32((value8 + -80.0f), 0.0f);
    store<F32>(frame, 84, value8);
    store<U64>(frame, 32, load<U64>(frame, 80));
    store<F32>(frame, 84, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    value8 = __builtin_wasm_max_f32((value13 - value9), 0.0f);
    store<F32>(frame, 76, value8);
    store<U64>(frame, 56, load<U64>(frame, 72));
    value8 = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(frame, 76, value8);
    store<U64>(frame, 40, load<U64>(frame, 72));
    value8 = __builtin_wasm_max_f32((value8 + -80.0f), 0.0f);
    store<F32>(frame, 76, value8);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 80));
    store<U64>(frame, 8, load<U64>(frame, 72));
    recordwriters2134((frame + 136u), (arg2 + 1008u), (frame + 72u));
    store<U64>((arg2 + 2976u), 0u, load<U64>(frame, 152));
    store<U64>((arg2 + 2968u), 0u, load<U64>(frame, 144));
    store<U64>(arg2, 2960, load<U64>(frame, 136));
    value8 = load<F32>(frame, 144);
    value13 = load<F32>(frame, 152);
    value14 = load<F32>(frame, 136);
    value16 = load<F32>(frame, 140);
    value17 = load<F32>(frame, 148);
    value18 = load<F32>(frame, 156);
    store<U64>((arg2 + 2712u), 0u, load<U64>(frame, 128));
    store<U64>(arg2, 2704, load<U64>(frame, 120));
    store<U64>((arg2 + 2752u), 0u, load<U64>(frame, 112));
    store<U64>(arg2, 2744, load<U64>(frame, 104));
    store<U64>(arg2, 2784, load<U64>(frame, 88));
    store<U64>((arg2 + 2792u), 0u, load<U64>(frame, 96));
    store<F32>(arg2, 2820, value9);
    store<F32>(arg2, 2816, value7);
    store<F32>(arg2, 2812, value9);
    store<F32>(arg2, 2808, value7);
    store<F32>(arg2, 2804, value9);
    store<F32>(arg2, 2800, value7);
    store<U64>(arg2, 2776, 4728779608739020800ull);
    store<U64>(arg2, 2768, 4728779608739020800ull);
    store<U64>(arg2, 2760, 4728779608739020800ull);
    store<F32>(arg2, 2740, value10);
    word0 = arg2;
    real1 = value11;
    value12 = value15 * value12;
    value12 = value12 + value12;
    if (__builtin_fabsf(value12) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value11 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 2736, value11);
    store<F32>(arg2, 2732, value10);
    store<F32>(arg2, 2728, value11);
    store<F32>(arg2, 2724, value10);
    store<F32>(arg2, 2720, value11);
    value9 = (((((value10 + 0.0f) + 20.0f) + value9) + 20.0f) + 80.0f) + 20.0f;
    store<F32>(arg2, 2700, (value9 + value18));
    value10 = U32(value11 > 0.0f) ? value11 : 0.0f;
    maximum = __builtin_wasm_max_f32((U32(value7 > value10) ? value7 : value10), 0.0f);
    value7 = __builtin_wasm_max_f32(maximum, 80.0f);
    store<F32>(arg2, 2696, (U32(value7 < value13) ? value13 : value7));
    store<F32>(arg2, 2692, (value9 + value17));
    store<F32>(arg2, 2688, (U32(value7 < value8) ? value8 : value7));
    store<F32>(arg2, 2684, (value9 + value16));
    store<F32>(arg2, 2680, (U32(value7 < value14) ? value14 : value7));
    arg3 = U32(load<U8>(arg2, 2984));
    store<U64>((arg2 + 2832u), 0u, load<U64>(value5, 0));
    store<U64>(arg2, 2824, load<U64>(frame, 56));
    store<U64>(arg2, 2840, 4728779608739020800ull);
    store<U64>(arg2, 2848, 4728779608739020800ull);
    store<U64>(arg2, 2856, 4728779608739020800ull);
    store<U64>(arg2, 2864, load<U64>(frame, 40));
    store<U64>((arg2 + 2872u), 0u, load<U64>(frame, 48));
    store<U64>(arg2, 2880, 4800837203894730752ull);
    store<U64>(arg2, 2888, 4800837203894730752ull);
    store<U64>(arg2, 2896, 4800837203894730752ull);
    store<U64>(arg2, 2904, load<U64>(frame, 24));
    store<U64>((arg2 + 2912u), 0u, load<U64>(frame, 32));
    store<U64>(arg2, 2920, 4728779608739020800ull);
    store<U64>(arg2, 2928, 4728779608739020800ull);
    store<U64>(arg2, 2936, 4728779608739020800ull);
    store<U64>(arg2, 2944, load<U64>(frame, 8));
    store<U64>((arg2 + 2952u), 0u, load<U64>(frame, 16));
    if (arg3) goto done2;
    store<U8>(arg2, 2984, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 160);
}

// 原函式 1040
void recordwriters1040(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 real1;
    U32 frame = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value11 = load<U32>(arg1, 0);
    value10 = load<U32>(value11, 0);
    word0 = value10;
    value10 = load<U32>(value10, 0) + 1u;
    store<U32>(word0, 0, value10);
    value10 = load<U32>(value11, 4) + (value10 * 40u);
    value12 = load<U32>(value11, 8);
    store<U64>(value10, 32, load<U64>(value12, 8));
    store<U64>(value10, 24, load<U64>(value12, 0));
    value4 = load<F32>(arg2, 0);
    word0 = load<U32>(value11, 4);
    word1 = load<U32>(value11, 0);
    value10 = word0 + (load<U32>(word1, 0) * 40u);
    value3 = load<F32>(arg2, 4);
    store<F32>(value10, 60, value3);
    store<F32>(value10, 56, value4);
    store<F32>(value10, 52, value3);
    store<F32>(value10, 48, value4);
    store<F32>(value10, 44, value3);
    store<F32>(value10, 40, value4);
    arg2 = load<U32>(value11, 12);
    store<F32>(arg2, 4, (value3 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value3 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value3 + load<F32>(arg2, 12)));
    value5 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value4 > value5) ? value4 : value5));
    arg2 = load<U32>(value11, 8);
    real1 = load<F32>(arg2, 4) - value3;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value3;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    value11 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(value11, 8));
    store<U64>(arg1, 24, load<U64>(value11, 0));
    arg1 = load<U32>(arg2, 8);
    value4 = load<F32>(arg1, 0);
    value3 = load<F32>(arg1, 4);
    value5 = load<F32>(arg1, 8);
    real1 = load<F32>(arg1, 12) + -6.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value5 + -6.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value3 + -6.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -6.0f), 0.0f)));
    browserhooks2142((frame + 24u), (arg3 + 32u), (arg3 + 4u), (frame + 8u));
    value6 = load<F32>(frame, 24);
    value8 = load<F32>(frame, 28);
    value5 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value3 = load<F32>(frame, 40);
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value4 = load<F32>(frame, 44) + 6.0f;
    store<F32>(arg1, 60, value4);
    value3 = value3 + 6.0f;
    store<F32>(arg1, 56, value3);
    value7 = value7 + 6.0f;
    store<F32>(arg1, 52, value7);
    value5 = value5 + 6.0f;
    store<F32>(arg1, 48, value5);
    value8 = value8 + 6.0f;
    store<F32>(arg1, 44, value8);
    value6 = value6 + 6.0f;
    store<F32>(arg1, 40, value6);
    arg1 = load<U32>(arg2, 12);
    store<F32>(arg1, 4, (value8 + load<F32>(arg1, 4)));
    store<F32>(arg1, 20, (value4 + load<F32>(arg1, 20)));
    store<F32>(arg1, 12, (value7 + load<F32>(arg1, 12)));
    value7 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value6 > value7) ? value6 : value7));
    value6 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value3 > value6) ? value3 : value6));
    value3 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < value5) ? value5 : value3));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) - value8;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value4;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 1048
void recordwriters1048(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0;
    frame = clientmem::pushframe(112);
    value1 = load<U32>(input, 8);
    value3 = load<U32>(input, 0);
    word0 = value3;
    value3 = load<U32>(value3, 0) + 1u;
    store<U32>(word0, 0, value3);
    value3 = load<U32>(input, 4) + (value3 * 40u);
    switch ((load<U32>(value1, 1412) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value3, 44);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value3, 44);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value3, 44);
    real0 = real0 - value6;
done2:;
    value13 = real0;
    value1 = load<U32>(input, 16);
    store<U32>(frame, 40, load<U32>(value1, 40));
    store<U64>(frame, 32, load<U64>(value1, 32));
    store<U64>(frame, 24, load<U64>(value1, 24));
    store<U64>(frame, 16, load<U64>(value1, 16));
    store<U64>(frame, 8, load<U64>(value1, 8));
    store<U64>(frame, 0, load<U64>(value1, 0));
    value12 = load<F32>(value1, 44);
    value8 = load<F32>(value1, 48);
    value5 = load<U32>(value1, 60);
    store<U64>(frame, 8, load<U64>(value3, 32));
    store<U64>(frame, 0, load<U64>(value3, 24));
    value9 = load<F32>(value3, 24);
    value10 = load<F32>(value3, 40);
    value4 = load<U32>(input, 20);
    value11 = load<F32>(value4, 0);
    value7 = load<F32>(value3, 28);
    store<U32>(frame, 88, load<U32>(frame, 40));
    store<U64>(frame, 80, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 24));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    store<U64>(frame, 56, load<U64>(frame, 8));
    store<U32>(frame, 108, value5);
    value8 = value13 + value8;
    store<F32>(frame, 96, value8);
    store<U64>(frame, 48, load<U64>(frame, 0));
    value7 = U32(value6 < value7) ? value6 : value7;
    store<F32>(frame, 104, value7);
    value6 = value12 + value11;
    store<F32>(frame, 92, value6);
    value9 = U32(value9 > value10) ? value10 : value9;
    store<F32>(frame, 100, value9);
    value12 = load<F32>(frame, 76);
    if (value12 > (value6 + value9)) goto done6;
    if ((value12 + load<F32>(frame, 84)) < value6) goto done6;
    value6 = load<F32>(frame, 80);
    real0 = value6;
    if (real0 > (value8 + value7)) goto done6;
    if ((value6 + load<F32>(frame, 88)) < value8) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value8 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value10 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value8 + ((value6 * value11) + (value13 * value10))));
    value12 = load<F32>(value1, 20);
    value14 = value12 * 0.0f;
    value9 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value9 * 0.0f) + value7)));
    value8 = value8 * 0.0f;
    store<F32>(value1, 8, (value8 + (value10 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value8 + (value6 + (value10 * 0.0f))));
    store<F32>(value1, 20, (value12 + ((value9 * value11) + (value13 * value7))));
    store<F32>(value1, 4, (value14 + (value9 + (value7 * 0.0f))));
    paths2198((frame + 48u));
    word0 = load<U32>(input, 20);
    value6 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value7 = load<F32>(value1, 16);
    value11 = load<F32>(value1, 0);
    value8 = -value6;
    value6 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value7 + ((value11 * value8) - (value6 * value13))));
    value12 = load<F32>(value1, 20);
    value14 = value12 * 0.0f;
    value10 = load<F32>(value1, 4);
    value9 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value10 * 0.0f) + value9)));
    value7 = value7 * 0.0f;
    store<F32>(value1, 8, (value7 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 0, (value7 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 20, (value12 + ((value10 * value8) - (value9 * value13))));
    store<F32>(value1, 4, (value14 + (value10 + (value9 * 0.0f))));
    value10 = load<F32>(value3, 40);
    value4 = load<U32>(input, 20);
    value11 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value10 + value11));
    clientmem::popframe(frame, 112);
}

// 原函式 1049
void recordwriters1049(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0;
    frame = clientmem::pushframe(112);
    value1 = load<U32>(input, 8);
    value3 = load<U32>(input, 0);
    word0 = value3;
    value3 = load<U32>(value3, 0) + 1u;
    store<U32>(word0, 0, value3);
    value3 = load<U32>(input, 4) + (value3 * 40u);
    switch ((load<U32>(value1, 304) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value3, 44);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value3, 44);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value3, 44);
    real0 = real0 - value6;
done2:;
    value13 = real0;
    value1 = load<U32>(input, 16);
    store<U32>(frame, 40, load<U32>(value1, 40));
    store<U64>(frame, 32, load<U64>(value1, 32));
    store<U64>(frame, 24, load<U64>(value1, 24));
    store<U64>(frame, 16, load<U64>(value1, 16));
    store<U64>(frame, 8, load<U64>(value1, 8));
    store<U64>(frame, 0, load<U64>(value1, 0));
    value12 = load<F32>(value1, 44);
    value8 = load<F32>(value1, 48);
    value5 = load<U32>(value1, 60);
    store<U64>(frame, 8, load<U64>(value3, 32));
    store<U64>(frame, 0, load<U64>(value3, 24));
    value9 = load<F32>(value3, 24);
    value10 = load<F32>(value3, 40);
    value4 = load<U32>(input, 20);
    value11 = load<F32>(value4, 0);
    value7 = load<F32>(value3, 28);
    store<U32>(frame, 88, load<U32>(frame, 40));
    store<U64>(frame, 80, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 24));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    store<U64>(frame, 56, load<U64>(frame, 8));
    store<U32>(frame, 108, value5);
    value8 = value13 + value8;
    store<F32>(frame, 96, value8);
    store<U64>(frame, 48, load<U64>(frame, 0));
    value7 = U32(value6 < value7) ? value6 : value7;
    store<F32>(frame, 104, value7);
    value6 = value12 + value11;
    store<F32>(frame, 92, value6);
    value9 = U32(value9 > value10) ? value10 : value9;
    store<F32>(frame, 100, value9);
    value12 = load<F32>(frame, 76);
    if (value12 > (value6 + value9)) goto done6;
    if ((value12 + load<F32>(frame, 84)) < value6) goto done6;
    value6 = load<F32>(frame, 80);
    real0 = value6;
    if (real0 > (value8 + value7)) goto done6;
    if ((value6 + load<F32>(frame, 88)) < value8) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value8 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value10 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value8 + ((value6 * value11) + (value13 * value10))));
    value12 = load<F32>(value1, 20);
    value14 = value12 * 0.0f;
    value9 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value9 * 0.0f) + value7)));
    value8 = value8 * 0.0f;
    store<F32>(value1, 8, (value8 + (value10 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value8 + (value6 + (value10 * 0.0f))));
    store<F32>(value1, 20, (value12 + ((value9 * value11) + (value13 * value7))));
    store<F32>(value1, 4, (value14 + (value9 + (value7 * 0.0f))));
    paths2198((frame + 48u));
    word0 = load<U32>(input, 20);
    value6 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value7 = load<F32>(value1, 16);
    value11 = load<F32>(value1, 0);
    value8 = -value6;
    value6 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value7 + ((value11 * value8) - (value6 * value13))));
    value12 = load<F32>(value1, 20);
    value14 = value12 * 0.0f;
    value10 = load<F32>(value1, 4);
    value9 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value10 * 0.0f) + value9)));
    value7 = value7 * 0.0f;
    store<F32>(value1, 8, (value7 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 0, (value7 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 20, (value12 + ((value10 * value8) - (value9 * value13))));
    store<F32>(value1, 4, (value14 + (value10 + (value9 * 0.0f))));
    value10 = load<F32>(value3, 40);
    value4 = load<U32>(input, 20);
    value11 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value10 + value11));
    clientmem::popframe(frame, 112);
}

// 原函式 1052
void recordwriters1052(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0;
    frame = clientmem::pushframe(640);
    store<U32>(frame, 0, load<U32>(arg2, 0));
    store<U8>(frame, 4, U32(load<U8>(arg2, 4)));
    value3 = recordwriters367((frame + 8u), (arg2 + 8u));
    store<U32>(value3, 0, 4428360u);
    store<U16>(frame, 636, U32(load<U16>(arg2, 636)));
    store<U8>(arg1, 12, U32(load<U8>(frame, 4)));
    store<U32>(arg1, 8, load<U32>(frame, 0));
    store<U32>((recordwriters367((arg1 + 16u), value3)), 0u, 4428360u);
    store<U16>(arg1, 644, U32(load<U16>(frame, 636)));
    word0 = owners370(value3);
    store<U32>(arg1, 652, 0u);
    store<U8>(arg1, 648, 1u);
    store<F64>(arg1, 656, clockms());
    clientmem::popframe(frame, 640);
}

// 原函式 1053
void recordwriters1053(U32 arg1, U32 arg2) {
    store<U8>(arg1, 0, 1u);
    store<U32>(arg1, 8, 443412u);
    owners424((arg1 + 12u));
    store<U32>(arg1, 447, 0u);
    store<U32>(arg1, 444, 0u);
    store<U8>(arg1, 696, 0u);
    store<U8>(arg1, 692, 0u);
    store<U8>(arg1, 684, 0u);
    store<U8>(arg1, 680, 0u);
    store<U8>(arg1, 642, 0u);
    store<U16>(arg1, 640, 0u);
    store<U64>(arg1, 632, 18446744069414584320ull);
    store<U32>(arg1, 584, 0u);
    store<U64>(arg1, 576, 0ull);
    store<U32>(arg1, 528, 0u);
    store<U64>(arg1, 520, 0ull);
    store<U32>(arg1, 472, 0u);
    store<U64>(arg1, 464, 0ull);
    store<U32>(arg1, 456, 4294967295u);
    store<U8>(arg1, 453, 0u);
    store<U16>(arg1, 451, 257u);
    store<U64>(arg1, 669, 0ull);
    store<U64>(arg1, 664, 0ull);
    store<U64>(arg1, 656, 0ull);
    store<U64>(arg1, 648, 0ull);
    store<U32>(arg1, 707, 0u);
    store<U32>(arg1, 710, 0u);
    store<U8>(arg1, 755, 0u);
    store<U8>(arg1, 740, 0u);
    store<U8>(arg1, 732, 0u);
    store<U8>(arg1, 728, 0u);
    store<U8>(arg1, 724, 0u);
    store<U32>(arg1, 720, 1098907648u);
    store<U32>(arg1, 756, 16777215u);
    store<U16>(arg1, 760, 0u);
    store<U8>(arg1, 792, 0u);
    store<U8>(arg1, 788, 0u);
    store<U8>(arg1, 780, 0u);
    store<U8>(arg1, 776, 0u);
    store<U8>(arg1, 772, 0u);
    store<U32>(arg1, 768, 1098907648u);
    store<U8>(arg1, 744, 0u);
    store<U32>(arg1, 806, 0u);
    store<U32>(arg1, 803, 0u);
    store<U64>(arg1, 820, 0ull);
    store<U32>(arg1, 828, 1143087650u);
    store<U16>(arg1, 832, 17476u);
    store<U64>(arg1, 812, 4719772409484279808ull);
    store<U32>(arg1, 8, 4429512u);
    store<U32>(arg1, 764, 0u);
    store<U32>(arg1, 716, 0u);
    store<U32>(arg1, 644, arg2);
}

// 原函式 1056
void recordwriters1056(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    if (arg1 != arg2) {
        do {
            word0 = indirect384((arg3 + 7048u));
            word0 = indirect384((arg3 + 6048u));
            word0 = indirect384((arg3 + 5048u));
            word0 = indirect384((arg3 + 4048u));
            word0 = indirect384((arg3 + 3048u));
            word0 = indirect384((arg3 + 2048u));
            word0 = indirect384((arg3 + 1048u));
            word0 = indirect384((arg3 + 48u));
            store<U8>(arg3, 0, U32(load<U8>(arg1, 0)));
            store<U8>(arg3, 8, U32(load<U8>(arg1, 8)));
            word0 = buffers550((arg3 + 24u), (arg1 + 24u));
            arg3 = arg3 + 8384u;
            arg1 = arg1 + 8384u;
            word0 = arg1;
        } while (word0 != arg2);
    }
}

// 原函式 1057
U32 recordwriters1057(U32 arg1, U32 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, wide0, wide1;
    U32 value6 = 0, value7 = 0, value8 = 0, word0;
    U32 worldactive2;
    F64 value9 = 0, decimal1;
    F64 magnitude;
    F64 magnitude2;
    value6 = arg2 & 255u;
    value7 = value6 - 94u;
    if (((1u << (value7 & 31)) & 16794625u) ? U32(value7 <= 24u) : 0u) goto done2;
    switch ((value6 - 1u)) {
        case 0: goto done2;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done2;
        default: goto done3;
    }
done3:;
    if ((arg2 & 65535u) > 2047u) goto done2;
    if ((arg2 & 65024u) == 2048u) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive2 ? clientmem::worldbase : 0u), 12u))) goto done2;
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    value9 = load<F64>(word0, 536);
    value4 = recordreaders1516(arg1);
    arg1 = arg2 & 255u;
    value6 = arg1 - 94u;
    if (((1u << (value6 & 31)) & 16793601u) ? U32(value6 <= 24u) : 0u) goto done2;
    switch ((arg1 - 1u)) {
        case 0: goto done2;
        case 1: goto done6;
        case 2: goto done6;
        case 3: goto done2;
        default: goto done6;
    }
done6:;
    value2 = load<U64>(5650808u, 0);
    if (load<U8>(5662336u, 0)) {
        value3 = load<U64>(5662328u, 0);
        wide0 = value2;
        decimal1 = (value9 - load<F64>(5662320u, 0)) / -43200.0;
        value9 = recordwriters1081(decimal1) * F64(S64(value3));
        magnitude = __builtin_fabs(value9);
        if (magnitude < 9.223372036854776e+18) {
            wide1 = __builtin_wasm_trunc_s_i64_f64(value9);
            goto done9;
        }
        wide1 = 9223372036854775808ull;
    done9:;
        value3 = wide1;
        wide0 = wide0 - wide1;
        goto done8;
    }
    wide0 = value2;
done8:;
    value9 = F64(S64(wide0)) * 0.05;
    magnitude2 = __builtin_fabs(value9);
    if (magnitude2 < 9.223372036854776e+18) {
        wide0 = __builtin_wasm_trunc_s_i64_f64(value9);
        goto done7;
    }
    wide0 = 9223372036854775808ull;
done7:;
    value2 = wide0;
    value2 = U64(U32(S64(value2) > S64(1ull)) ? wide0 : 1ull) - value3;
    value2 = U64(U64(U32(S64(value2) > S64(0ull)) ? value2 : 0ull) - value4);
    arg1 = arg2 & 255u;
    value6 = arg1 - 94u;
    if (((1u << (value6 & 31)) & 16793601u) ? U32(value6 <= 24u) : 0u) goto done12;
    switch ((arg1 - 1u)) {
        case 0: goto done12;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done12;
        default: goto done13;
    }
done13:;
    value5 = load<U64>(((((arg2 & 65280u) >> 8) << 3) + 443216u), 0u);
done12:;
    value8 = U32(sdiv<S64>(value2, value5));
done2:;
    return value8;
}

// 原函式 1059
F32 recordwriters1059(F32 arg1, F32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word2;
    F64 value6 = 0, value7 = 0, decimal0, decimal1, decimal2;
    F32 value8 = 0, real0, real1, real2;
    U64 value9 = 0, wide1;
    value4 = __builtin_bit_cast(U32, arg2);
    frame = U32(((value4 << 1) + 16777216u) < 16777217u);
    value3 = __builtin_bit_cast(U32, arg1);
    if ((value3 - 2139095040u) >= 2164260864u) {
        if (frame) goto done5;
        goto done3;
    }
    if (frame) {
    done5:;
        value8 = 1.0f;
        if (value3 == 1065353216u) goto done2;
        frame = value4 << 1;
        if (!frame) goto done2;
        word0 = frame < 4278190081u;
        frame = value3 << 1;
        if (!U32(word0 & U32(frame <= 4278190080u))) {
            return (arg1 + arg2);
        }
        if (frame == 2130706432u) goto done2;
        return (U32(U32(frame > 2130706431u) ^ U32(S32(value4) >= 0)) ? 0.0f : (arg2 * arg2));
    }
    if (((value3 << 1) + 16777216u) < 16777217u) {
        value8 = arg1 * arg1;
        if (S32(value3) < 0) {
            word2 = values1648(value4) == 1u;
            value8 = word2 ? (-value8) : value8;
        }
        if (S32(value4) >= 0) goto done2;
        frame = stackptr - 16u;
        store<F32>(frame, 12, (1.0f / value8));
        return load<F32>(frame, 12);
    }
    if (S32(value3) < 0) {
        frame = values1648(value4);
        if (!frame) {
            arg1 = arg1 - arg1;
            return (arg1 / arg1);
        }
        value3 = value3 & 2147483647u;
        value5 = U32(U32(frame == 1u) << 16);
    }
    if (value3 > 8388607u) goto done3;
    value3 = (U32(__builtin_bit_cast(U32, (arg1 * 8388608.0f))) & 2147483647u) - 192937984u;
done3:;
    value4 = value3 - 1060306944u;
    decimal0 = F64((__builtin_bit_cast(F32, (value3 - (value4 & 4286578688u)))));
    frame = (value4 >> 15) & 240u;
    value6 = (decimal0 * (load<F64>((frame + 4610712u), 0u))) + -1.0;
    value7 = value6 * value6;
    decimal0 = ((value6 * 0.288457581109214) + -0.36092606229713164) * (value7 * value7);
    decimal2 = (value6 * 1.4426950408774342) + ((load<F64>((frame + 4610720u), 0u)) + (F64(S32(U32(S32(value4) >> (23 & 31))))));
    value7 = (decimal0 + ((((value6 * 0.480898481472577) + -0.7213474675006291) * value7) + decimal2)) * F64(arg2);
    word0 = (U64(__builtin_bit_cast(U64, value7)) & 9223231299366420480ull) < 4638426141214900225ull;
    if (word0) goto done12;
    if (value7 > 127.99999995700433) {
        frame = stackptr - 16u;
        real1 = (-1.5845633e+29f);
        real2 = 1.5845633e+29f;
        store<F32>(frame, 12, (value5 ? real1 : real2));
        real0 = load<F32>(frame, 12);
        return (real0 * 1.5845633e+29f);
    }
    if (!U32(value7 <= -150.0)) goto done12;
    frame = stackptr - 16u;
    real1 = (-2.524355e-29f);
    real2 = 2.524355e-29f;
    store<F32>(frame, 12, (value5 ? real1 : real2));
    real0 = load<F32>(frame, 12);
    return (real0 * 2.524355e-29f);
done12:;
    decimal0 = load<F64>(7720u, 0);
    decimal1 = value7;
    value6 = load<F64>(7712u, 0);
    value7 = value6 + value7;
    value6 = decimal1 - (value7 - value6);
    decimal0 = ((decimal0 * value6) + load<F64>(7728u, 0)) * (value6 * value6);
    decimal0 = decimal0 + ((load<F64>(7736u, 0) * value6) + 1.0);
    value9 = __builtin_bit_cast(U64, value7);
    wide1 = ((value9 + U64(value5)) << (47ull & 63)) + (load<U64>((((U32(value9) & 31u) << 3) + 7456u), 0u));
    value8 = F32((decimal0 * __builtin_bit_cast(F64, wide1)));
done2:;
    return value8;
}

// 原函式 1064
void recordwriters1064(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U64 value4 = 0, value5 = 0, value6 = 0, wide0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    value8 = arg3 & 255u;
    word0 = __builtin_rotateleft32(((((value8 * 3432918353u) >> 17) | (value8 * 380141568u)) * 461845907u), 13u);
    arg4 = arg4 & 255u;
    word0 = ((word0 * 5u) - 430675100u) ^ ((((arg4 * 3432918353u) >> 17) | (arg4 * 380141568u)) * 461845907u);
    value4 = (U64(((U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value4 = (value4 >> (32ull & 63)) ^ value4;
    value6 = (value4 & 127ull) * 72340172838076673ull;
    value7 = U32(value4) >> 7;
    value11 = load<U32>(arg2, 4);
    arg3 = load<U32>(arg2, 0);
    arg2 = load<U32>(arg2, 12);
repeat3:;
    value7 = arg2 & value7;
    value5 = load<U64>((arg3 + value7), 0u);
    value4 = value5 ^ value6;
    value4 = ((value4 ^ 18446744073709551615ull) & (value4 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value4)) {
        do {
            value12 = ((U32(U64(__builtin_ctzg(value4, 64))) >> 3) + value7) & arg2;
            value10 = value11 + (value12 << 3);
            if (value8 == U32(load<U8>(value10, 0))) {
                if (U32(load<U8>(value10, 1)) == arg4) goto done4;
            }
            value4 = (value4 - 1ull) & value4;
            wide0 = value4;
        } while (wide0 != 0ull);
    }
    word0 = ((value5 & ((value5 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value9 = value9 + 8u;
        value7 = value9 + value7;
        goto repeat3;
    done4:;
        store<U32>(arg1, 4, value10);
        store<U32>(arg1, 0, (arg3 + value12));
        return;
    }
    store<U32>(arg1, 0, (arg2 + arg3));
}

// 原函式 1071
U32 recordwriters1071(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 real0, real2;
    F64 decimal0;
    value4 = load<U32>(arg1, 24);
    if (value4 == 4294967295u) goto done5;
    value4 = load<U32>(arg2, 32) + (value4 * 12u);
    value6 = load<U32>(value4, 0);
    if (!value6) goto done5;
    value5 = load<U32>(value4, 8);
    value6 = value5 + (value6 << 2);
    value15 = load<F32>(arg3, 4);
    value16 = value15 + load<F32>(arg3, 12);
    value17 = load<F32>(arg3, 0);
    value18 = value17 + load<F32>(arg3, 8);
    value7 = load<U32>(arg4, 0);
    do {
        value4 = load<U32>(value5, 0);
        value8 = load<F32>(value4, 0);
        if (value17 > (value8 + load<F32>(value4, 8))) goto done7;
        if (value8 > value18) goto done7;
        value8 = load<F32>(value4, 4);
        if (value15 > (value8 + load<F32>(value4, 12))) goto done7;
        if (value8 > value16) goto done7;
        value8 = load<F32>(value7, 0);
        value9 = load<F32>(value4, 24);
        value11 = load<F32>(value4, 20);
        value10 = load<F32>(value4, 28);
        value12 = load<F32>(value7, 4);
        value13 = load<F32>(value4, 16);
        value19 = ((value8 - value9) * (value11 - value10)) - ((value12 - value10) * (value13 - value9));
        value14 = load<F32>(value4, 32);
        real2 = value10;
        value10 = load<F32>(value4, 36);
        value9 = ((value8 - value14) * (real2 - value10)) - ((value12 - value10) * (value9 - value14));
        word0 = U32(value19 < 0.0f) | U32(value9 < 0.0f);
        value8 = ((value8 - value13) * (value10 - value11)) - ((value12 - value11) * (value14 - value13));
        if (!U32(word0 | U32(value8 < 0.0f))) goto done4;
        if (!U32(U32(U32(value19 > 0.0f) | U32(value9 > 0.0f)) | U32(value8 > 0.0f))) goto done4;
    done7:;
        value5 = value5 + 4u;
        word0 = value5;
    } while (word0 != value6);
done5:;
    value4 = 0u;
    value5 = load<U32>(arg1, 16);
    if (value5 == 4294967295u) goto done2;
    decimal0 = F64(load<F32>(arg1, 12)) * 0.5;
    value8 = F32((decimal0 + F64(load<F32>(arg1, 4))));
    decimal0 = F64(load<F32>(arg1, 8)) * 0.5;
    value11 = F32((decimal0 + F64(load<F32>(arg1, 0))));
    if (!U32(value11 > load<F32>(arg3, 0))) goto done8;
    value9 = load<F32>(arg3, 4);
    if (value8 > value9) {
        word0 = load<U32>(arg2, 8) + (value5 * 28u);
        if (recordwriters1071(word0, arg2, arg3, arg4)) goto done3;
        real0 = load<F32>(arg3, 4);
        goto done9;
    }
    real0 = value9;
done9:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value8)) goto done8;
    word0 = load<U32>(arg2, 8);
    word0 = (word0 + (load<U32>(arg1, 16) * 28u)) + 56u;
    if (recordwriters1071(word0, arg2, arg3, arg4)) goto done3;
done8:;
    real0 = load<F32>(arg3, 0);
    if (!U32((real0 + load<F32>(arg3, 8)) >= value11)) goto done2;
    value9 = load<F32>(arg3, 4);
    if (value8 > value9) {
        word0 = load<U32>(arg2, 8);
        word0 = (word0 + (load<U32>(arg1, 16) * 28u)) + 28u;
        if (recordwriters1071(word0, arg2, arg3, arg4)) goto done3;
        real0 = load<F32>(arg3, 4);
        goto done10;
    }
    real0 = value9;
done10:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value8)) goto done2;
    word0 = load<U32>(arg2, 8);
    word0 = (word0 + (load<U32>(arg1, 16) * 28u)) + 84u;
    if (!recordwriters1071(word0, arg2, arg3, arg4)) goto done2;
    goto done3;
done4:;
    word0 = load<U32>(arg4, 4);
    store<U32>(word0, 0, load<U32>(value4, 40));
done3:;
    value4 = 1u;
done2:;
    return value4;
}

// 原函式 1079
U32 recordwriters1079(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, real1;
    U64 value11 = 0;
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value5 = load<U32>(arg1, 8);
    if (word0 == value5) {
        if (!load<U8>(arg1, 65)) {
            return 6u;
        }
        value7 = load<F32>(arg1, 24);
        value8 = load<F32>(arg1, 16);
        word0 = value7 == value8;
        value9 = load<F32>(arg1, 20);
        real1 = value9;
        value10 = load<F32>(arg1, 28);
        if (!U32(word0 & U32(real1 == value10))) {
            if (value7 != value7) goto done5;
            if (value10 != value10) goto done5;
            if (value8 != value8) goto done5;
            if (value9 != value9) goto done5;
            goto done2;
        }
        store<U64>(arg2, 0, load<U64>(arg1, 16));
    done5:;
        store<U8>(arg1, 65, 0u);
        return 5u;
    }
    value6 = value3 + 1u;
    store<U32>(arg1, 4, value6);
    value2 = load<U32>(arg1, 0);
    value4 = load<U8>(value3, 0);
    switch (value4) {
        case 0: goto done13;
        case 1: goto done12;
        case 2: goto done10;
        case 3: goto done11;
        case 4: goto done9;
        case 5: goto done8;
        default: goto done7;
    }
done13:;
    if (load<U8>(arg1, 65)) {
        store<U32>(arg1, 4, value3);
        value7 = load<F32>(arg1, 24);
        value8 = load<F32>(arg1, 16);
        word0 = value7 == value8;
        value9 = load<F32>(arg1, 20);
        real1 = value9;
        value10 = load<F32>(arg1, 28);
        if (!U32(word0 & U32(real1 == value10))) {
            if (value7 != value7) goto done15;
            if (value10 != value10) goto done15;
            if (value8 != value8) goto done15;
            if (value9 != value9) goto done15;
            goto done2;
        }
        store<U64>(arg2, 0, load<U64>(arg1, 16));
    done15:;
        store<U8>(arg1, 65, 0u);
        return 5u;
    }
    if (value5 == value6) {
        return 6u;
    }
    store<U64>(arg1, 16, load<U64>(value2, 0));
    store<U64>(arg2, 0, load<U64>(value2, 0));
    store<U64>(arg1, 24, load<U64>(arg1, 16));
    store<U8>(arg1, 65, U32(load<U8>(arg1, 64)));
    store<U32>(arg1, 0, (value2 + 8u));
    return 0u;
done12:;
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U64>(arg2, 8, load<U64>(value2, 0));
    value11 = load<U64>(value2, 0);
    store<U8>(arg1, 66, 0u);
    store<U64>(arg1, 24, value11);
    store<U32>(arg1, 0, (value2 + 8u));
    return 1u;
done11:;
    store<U32>(arg1, 12, (load<U32>(arg1, 12) + 4u));
done10:;
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U64>(arg2, 8, load<U64>(value2, 0));
    store<U64>(arg2, 16, load<U64>(value2, 8));
    store<U64>(arg1, 24, load<U64>(value2, 8));
    store<U32>(arg1, 0, (value2 + 16u));
    return value4;
done9:;
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U64>(arg2, 8, load<U64>(value2, 0));
    store<U64>(arg2, 16, load<U64>(value2, 8));
    store<U64>(arg2, 24, load<U64>(value2, 16));
    store<U64>(arg1, 24, load<U64>(value2, 16));
    store<U32>(arg1, 0, (value2 + 24u));
    return 4u;
done8:;
    value7 = load<F32>(arg1, 24);
    value8 = load<F32>(arg1, 16);
    word0 = value7 == value8;
    value9 = load<F32>(arg1, 20);
    real1 = value9;
    value10 = load<F32>(arg1, 28);
    if (!U32(word0 & U32(real1 == value10))) {
        if (value7 != value7) goto done19;
        if (value10 != value10) goto done19;
        if (value8 != value8) goto done19;
        if (value9 != value9) goto done19;
        store<U64>(arg2, 0, load<U64>(arg1, 24));
        store<U64>(arg2, 8, load<U64>(arg1, 16));
        store<U8>(arg1, 66, 1u);
        store<U32>(arg1, 4, (load<U32>(arg1, 4) - 1u));
        value11 = load<U64>(arg1, 16);
        word0 = 1u;
        goto done18;
    }
    store<U64>(arg2, 0, load<U64>(arg1, 16));
done19:;
    store<U8>(arg1, 65, 0u);
    value11 = load<U64>(arg1, 16);
    word0 = 5u;
done18:;
    value4 = word0;
    store<U64>(arg1, 24, value11);
done7:;
    store<U32>(arg1, 0, value2);
    return value4;
done2:;
    store<U64>(arg2, 0, load<U64>(arg1, 24));
    store<U64>(arg2, 8, load<U64>(arg1, 16));
    store<U8>(arg1, 66, 1u);
    store<U64>(arg1, 24, load<U64>(arg1, 16));
    return 1u;
}

// 原函式 1080
void recordwriters1080(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word2;
    if (arg3 <= 19u) {
        value5 = arg2 + 52u;
        value3 = load<U16>((value5 + (arg3 << 1)), 0u);
        store<U16>(arg1, 0, value3);
        if ((value3 & 255u) != 93u) goto done2;
        word0 = 10u;
        value4 = load<U8>(arg2, 34);
        value6 = value4 & 8u;
        if (value6) goto done4;
        word0 = 9u;
        if ((value4 & 4u)) goto done4;
        word0 = 8u;
        if ((value4 & 2u)) goto done4;
        word0 = 7u;
        if ((value4 & 1u)) goto done4;
        word2 = S32(load<S8>(arg2, 33)) >= 0;
        word0 = word2 ? 5u : 6u;
    done4:;
        if (word0 <= arg3) goto done2;
        value3 = arg3 ? arg3 : 10u;
        if (arg3) goto done5;
        if (value6) goto done5;
        value3 = 9u;
        if ((value4 & 4u)) goto done5;
        value3 = 8u;
        if ((value4 & 2u)) goto done5;
        value3 = 7u;
        if ((value4 & 1u)) goto done5;
        word2 = S32(load<S8>(arg2, 33)) >= 0;
        value3 = word2 ? 5u : 6u;
    done5:;
        arg2 = load<U8>((((value3 << 1) + value5) - 2u), 0u);
        store<U8>(arg1, 0, arg2);
        if (!arg2) goto done2;
        initpetals();
        if (arg2 > 118u) goto done2;
        initpetals();
        if (load<U8>(((arg2 * 40u) + 5716280u), 0u)) goto done2;
    }
    store<U16>(arg1, 0, 0u);
done2:;
}

// 原函式 1081
F64 recordwriters1081(F64 input) {
    U32 frame = 0, value2 = 0;
    F64 value3 = 0, value4 = 0, value5 = 0, decimal0, decimal1, decimal2;
    U64 value6 = 0, value7 = 0;
    value6 = __builtin_bit_cast(U64, input);
    frame = (U32((value6 >> (52ull & 63)))) & 2047u;
    if ((frame - 969u) >= 63u) {
        if (frame <= 968u) {
            return (input + 1.0);
        }
        if (frame < 1033u) goto done5;
        decimal0 = 0.0;
        if (value6 == 18442240474082181120ull) goto done2;
        if (frame == 2047u) {
            return (input + 1.0);
        }
        if (S64(value6) >= S64(0ull)) {
            frame = stackptr - 16u;
            store<F64>(frame, 8, 3.105036184601418e+231);
            decimal0 = load<F64>(frame, 8);
            return (decimal0 * 3.105036184601418e+231);
        }
        if (value6 < 13875814752300564480ull) goto done5;
        frame = stackptr - 16u;
        store<F64>(frame, 8, 1.2882297539194267e-231);
        decimal0 = load<F64>(frame, 8);
        return (decimal0 * 1.2882297539194267e-231);
    done5:;
        frame = U32(U32((value6 << (1ull & 63)) > 9302747980287180800ull) ? 0u : frame);
    }
    value3 = load<F64>(7848u, 0);
    value4 = value3 + input;
    input = input - (value4 - value3);
    value3 = input * input;
    decimal1 = input * load<F64>(7888u, 0);
    decimal0 = (value3 * value3) * (decimal1 + load<F64>(7880u, 0));
    decimal2 = input * load<F64>(7872u, 0);
    decimal1 = value3 * (decimal2 + load<F64>(7864u, 0));
    decimal2 = input * load<F64>(7856u, 0);
    value7 = __builtin_bit_cast(U64, value4);
    value2 = (U32(value7) << 4) & 2032u;
    input = decimal0 + (decimal1 + (decimal2 + (load<F64>((value2 + 7896u), 0u))));
    value6 = (load<U64>((value2 + 7904u), 0u)) + (value7 << (45ull & 63));
    if (!frame) {
        if (!(value7 & 2147483648ull)) {
            value3 = __builtin_bit_cast(F64, (value6 - 4503599627370496ull));
            input = (value3 * input) + value3;
            decimal0 = input + input;
            goto done9;
        }
        frame = stackptr - 16u;
        value3 = __builtin_bit_cast(F64, (value6 + 4602678819172646912ull));
        value4 = value3 * input;
        input = value4 + value3;
        decimal0 = input;
        if (decimal0 < 1.0) {
            store<U64>(frame, 8, 4503599627370496ull);
            decimal1 = load<F64>(frame, 8);
            store<F64>(frame, 8, (decimal1 * 2.2250738585072014e-308));
            value5 = input + 1.0;
            input = (value5 + ((value4 + (value3 - input)) + (input + (1.0 - value5)))) + -1.0;
            decimal0 = U32(input == 0.0) ? 0.0 : input;
            goto done11;
        }
        decimal0 = input;
    done11:;
        decimal0 = decimal0 * 2.2250738585072014e-308;
    done9:;
        return decimal0;
    }
    value3 = __builtin_bit_cast(F64, value6);
    decimal0 = (value3 * input) + value3;
done2:;
    return decimal0;
}

// 原函式 1099
U32 recordwriters1099(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, real1, real2;
    F32 real0;
    U64 value16 = 0;
    frame = clientmem::pushframe(192);
    word0 = load<U32>(input, 4);
    value2 = load<U32>(word0, 0);
    if (load<U8>(6563216u, 0)) {
        value3 = load<U32>(6563212u, 0);
        goto done2;
    }
    store<U8>(frame, 96, 0u);
    store<U64>(frame, 16, load<U64>(frame, 88));
    store<U32>(frame, 24, load<U32>(frame, 96));
    store<U8>(frame, 80, 0u);
    store<U64>(frame, 8, load<U64>(frame, 80));
    owners541((frame + 144u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value3 = load<U32>(frame, 144);
    store<U32>(6563212u, 0, value3);
done2:;
    if (value2 == value3) {
        store<U8>(input, 98, 1u);
        word0 = 0u;
        goto done4;
    }
    word0 = load<U32>(input, 4);
    value2 = load<U32>(word0, 0);
    word0 = value2;
    if (word0 == value3) goto done6;
    value3 = load<U32>(value2, 56);
    word0 = value3;
    if (!word0) goto done6;
    value5 = load<U32>(value2, 52);
    value9 = value5 + value3;
    value10 = input + 24u;
    value7 = input + 8u;
    value8 = input + 40u;
    value11 = (frame + 32u) | 8u;
    value3 = load<U32>(value2, 36);
    value6 = load<U32>(value2, 44);
repeat7:;
    switch (U32(load<U8>(value5, 0))) {
        case 0: goto done20;
        case 1: goto done19;
        case 2: goto done18;
        case 3: goto done17;
        case 4: goto done15;
        case 5: goto done16;
        default: goto done12;
    }
done20:;
    if (load<U8>(input, 97)) goto done21;
    if (((value4 ^ 1u) & 1u)) goto done21;
    real1 = load<F32>(frame, 32);
    recordwriters1361(input, real1, load<F32>(frame, 36), (frame + 72u));
done21:;
    value2 = load<U32>(input, 52);
    word0 = value2;
    if (S32(word0) < S32(load<U32>(input, 48))) {
        ++value2;
        store<U32>(input, 52, value2);
        goto done22;
    }
    browserhooks506(value8, value2, 1u, 0u);
    value2 = load<U32>(input, 52);
done22:;
    store<U8>(((load<U32>(input, 44) + value2) - 1u), 0u, 0u);
    value12 = load<F32>(value3, 4);
    real2 = load<F32>(value3, 0);
    value16 = load<U64>(value3, 0);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 32, (word3 ? 0.0f : real2));
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 36, (word3 ? 0.0f : value12));
    value2 = load<U32>(input, 20);
    word0 = value2;
    if (S32(word0) < S32(load<U32>(input, 16))) {
        ++value2;
        store<U32>(input, 20, value2);
        goto done24;
    }
    browserhooks506(value7, value2, 1u, 0u);
    value2 = load<U32>(input, 20);
done24:;
    word0 = (load<U32>(input, 12) + (value2 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 32));
    value4 = 0u;
    goto done13;
done19:;
    value12 = load<F32>(value3, 4);
    real2 = load<F32>(value3, 0);
    value16 = load<U64>(value3, 0);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    value14 = word3 ? 0.0f : real2;
    store<F32>(frame, 40, value14);
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    value12 = word3 ? 0.0f : value12;
    store<F32>(frame, 44, value12);
    value2 = 1u;
    real0 = load<F32>(frame, 32);
    real1 = load<F32>(frame, 36);
    if (!values554(real0, real1, value14, value12)) goto done14;
    value2 = load<U32>(input, 52);
    word0 = value2;
    if (!word0) goto done12;
    word0 = (value2 + load<U32>(input, 44)) - 1u;
    if (U32(load<U8>(word0, 0)) < 2u) goto done13;
    value16 = load<U64>(frame, 40);
    store<U64>(frame, 32, value16);
    value2 = load<U32>(input, 20);
    word0 = value2;
    if (!word0) goto done12;
    store<U64>(((load<U32>(input, 12) + (value2 << 3)) - 8u), 0u, value16);
    goto done13;
done18:;
    value12 = load<F32>(value3, 4);
    real2 = load<F32>(value3, 0);
    value16 = load<U64>(value3, 0);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    value14 = word3 ? 0.0f : real2;
    store<F32>(frame, 40, value14);
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    value12 = word3 ? 0.0f : value12;
    store<F32>(frame, 44, value12);
    value13 = load<F32>(value3, 8);
    real2 = load<F32>(value3, 12);
    value16 = load<U64>(value3, 8);
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    value15 = word3 ? 0.0f : real2;
    store<F32>(frame, 52, value15);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    value13 = word3 ? 0.0f : value13;
    store<F32>(frame, 48, value13);
    store<F64>(frame, 144, F64(load<F32>(frame, 32)));
    store<F64>(frame, 184, F64(value15));
    store<F64>(frame, 176, F64(value13));
    store<F64>(frame, 168, F64(value12));
    store<F64>(frame, 160, F64(value14));
    store<F64>(frame, 152, F64(load<F32>(frame, 36)));
    value2 = recordwriters933((frame + 80u), (frame + 144u));
    word0 = value2;
    if (word0 == 2u) {
        store<F32>(frame, 36, F32(load<F64>(frame, 88)));
        store<F32>(frame, 32, F32(load<F64>(frame, 80)));
        store<F32>(frame, 44, F32(load<F64>(frame, 104)));
        store<F32>(frame, 40, F32(load<F64>(frame, 96)));
        value2 = 1u;
        goto done14;
    }
    --value2;
    word0 = value2;
    if (!word0) goto done13;
    value2 = U32(S32((1u << (value2 & 31))) >> (1 & 31));
    goto done14;
done17:;
    value12 = load<F32>(value3, 4);
    real2 = load<F32>(value3, 0);
    value16 = load<U64>(value3, 0);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    value14 = word3 ? 0.0f : real2;
    store<F32>(frame, 40, value14);
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    value12 = word3 ? 0.0f : value12;
    store<F32>(frame, 44, value12);
    value13 = load<F32>(value3, 8);
    real2 = load<F32>(value3, 12);
    value16 = load<U64>(value3, 8);
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    value15 = word3 ? 0.0f : real2;
    store<F32>(frame, 52, value15);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    value13 = word3 ? 0.0f : value13;
    store<F32>(frame, 48, value13);
    store<F64>(frame, 144, F64(load<F32>(frame, 32)));
    store<F64>(frame, 184, F64(value15));
    store<F64>(frame, 176, F64(value13));
    store<F64>(frame, 168, F64(value12));
    store<F64>(frame, 160, F64(value14));
    store<F64>(frame, 152, F64(load<F32>(frame, 36)));
    value2 = recordwriters933((frame + 80u), (frame + 144u));
    word0 = value2;
    if (word0 == 2u) {
        store<F32>(frame, 36, F32(load<F64>(frame, 88)));
        store<F32>(frame, 32, F32(load<F64>(frame, 80)));
        store<F32>(frame, 44, F32(load<F64>(frame, 104)));
        store<F32>(frame, 40, F32(load<F64>(frame, 96)));
    }
    value2 = S32((1u << ((value2 - 1u) & 31))) >> (1 & 31);
    switch (value2) {
        case 0: goto done13;
        case 1: goto done14;
        case 2: goto done28;
        default: goto done14;
    }
done28:;
    value2 = 3u;
    if (load<F32>(value6, 0) != 1.0f) goto done14;
    value2 = 2u;
    goto done14;
done16:;
    real1 = load<F32>(frame, 32);
    recordwriters1361(input, real1, load<F32>(frame, 36), (frame + 72u));
    value4 = 0u;
    goto done13;
done15:;
    value12 = load<F32>(value3, 4);
    real2 = load<F32>(value3, 0);
    value16 = load<U64>(value3, 0);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 40, (word3 ? 0.0f : real2));
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 44, (word3 ? 0.0f : value12));
    value12 = load<F32>(value3, 12);
    real2 = load<F32>(value3, 8);
    value16 = load<U64>(value3, 8);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 48, (word3 ? 0.0f : real2));
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 52, (word3 ? 0.0f : value12));
    value12 = load<F32>(value3, 20);
    real2 = load<F32>(value3, 16);
    value16 = load<U64>(value3, 16);
    word3 = (__builtin_bit_cast(F32, (U32(value16) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 56, (word3 ? 0.0f : real2));
    word3 = (__builtin_bit_cast(F32, ((U32((value16 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
    store<F32>(frame, 60, (word3 ? 0.0f : value12));
    value2 = frame + 32u;
    value2 = recordwriters1360(value2, value2);
    word0 = value2;
    if (!word0) goto done13;
done14:;
    value4 = load<U32>(input, 52);
    word0 = value4;
    if (S32(word0) < S32(load<U32>(input, 48))) {
        ++value4;
        store<U32>(input, 52, value4);
        goto done29;
    }
    browserhooks506(value8, value4, 1u, 0u);
    value4 = load<U32>(input, 52);
done29:;
    store<U8>(((load<U32>(input, 44) + value4) - 1u), 0u, value2);
    value4 = value2 - ((value2 + 1u) >> 2);
    browserhooks506(value7, load<U32>(input, 20), value4, value11);
    if (value2 == 3u) {
        value12 = load<F32>(value6, 0);
        value2 = load<U32>(input, 36);
        word0 = value2;
        if (S32(word0) < S32(load<U32>(input, 32))) {
            ++value2;
            store<U32>(input, 36, value2);
            goto done32;
        }
        browserhooks506(value10, value2, 1u, 0u);
        value2 = load<U32>(input, 36);
    done32:;
        store<F32>(((load<U32>(input, 28) + (value2 << 2)) - 4u), 0u, value12);
    }
    store<U64>(frame, 32, (load<U64>(((frame + 32u) + (value4 << 3)), 0u)));
    value4 = 1u;
done13:;
    value2 = 1u;
    switch (U32(load<U8>(value5, 0))) {
        case 0: goto done10;
        case 1: goto done10;
        case 2: goto done11;
        case 3: goto done9;
        case 4: goto done35;
        case 5: goto done34;
        default: goto done12;
    }
done35:;
    value2 = 3u;
    goto done10;
done34:;
    value2 = 0u;
    goto done10;
done12:;
    __builtin_trap();
done11:;
    value2 = 2u;
done10:;
    word0 = value3 + (value2 << 3);
    goto done8;
done9:;
    value6 = value6 + 4u;
    word0 = value3 + 16u;
done8:;
    value3 = word0;
    ++value5;
    word0 = value5;
    if (word0 != value9) goto repeat7;
    if (load<U8>(input, 97)) goto done6;
    if (((value4 ^ 1u) & 1u)) goto done6;
    real1 = load<F32>(frame, 32);
    recordwriters1361(input, real1, load<F32>(frame, 36), (frame + 72u));
done6:;
    value3 = load<U32>(input, 52);
    word0 = value3;
    if (S32(word0) < S32(load<U32>(input, 48))) {
        ++value3;
        store<U32>(input, 52, value3);
        goto done36;
    }
    browserhooks506((input + 40u), value3, 1u, 0u);
    value3 = load<U32>(input, 52);
done36:;
    store<U8>(((load<U32>(input, 44) + value3) - 1u), 0u, 6u);
    word0 = load<U32>(input, 52) - 1u;
done4:;
    value3 = word0;
    clientmem::popframe(frame, 192);
    return value3;
}

// 原函式 1100
void recordwriters1100(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 1u);
    store<U32>(arg1, 0, 1093664768u);
}

// 原函式 1110
void copyinittext(U32 dest, U32 src) {
    if (!textview{src}.external()) {
        store<U64>(dest, 0, load<U64>(src, 0));
        store<U32>(dest, 8, load<U32>(src, 8));
        return;
    }
    const U32 data = load<U32>(src, 0);
    initterminatedtext(dest, data, load<U32>(src, 4));
}

// 原函式 1114
U32 recordwriters1114(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    if (arg3 & 2048u) {
        store<U8>(arg1, 0, 43u);
        ++arg1;
    }
    if (arg3 & 1024u) {
        store<U8>(arg1, 0, 35u);
        ++arg1;
    }
    value3 = arg3 & 260u;
    if (value3 != 260u) {
        store<U16>(arg1, 0, 10798u);
        arg1 = arg1 + 2u;
    }
    arg3 = arg3 & 16384u;
repeat5:;
    value4 = load<U8>(arg2, 0);
    if (value4) {
        store<U8>(arg1, 0, value4);
        ++arg1;
        ++arg2;
        goto repeat5;
    }
    word0 = arg1;
    if (value3 != 256u) {
        if (value3 != 4u) goto done8;
        word1 = arg3 ? 70u : 102u;
        goto done7;
    }
    word1 = arg3 ? 69u : 101u;
    goto done7;
done8:;
    word1 = arg3 ? 65u : 97u;
    if (value3 == 260u) goto done7;
    word1 = arg3 ? 71u : 103u;
done7:;
    store<U8>(word0, 0, word1);
    return U32(value3 != 260u);
}

// 原函式 1117
void recordwriters1117(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    if (arg1 == arg2) goto done2;
repeat3:;
    arg2 = arg2 - 4u;
    if (arg1 >= arg2) goto done2;
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, value2);
    arg1 = arg1 + 4u;
    goto repeat3;
done2:;
}

// 原函式 1119
U32 recordwriters1119(U32 input) {
    U32 word0;
    store<U32>(input, 64, 4598328u);
    store<U32>(input, 0, 4598288u);
    store<U32>(input, 8, 4598308u);
    word0 = recordwriters1327((input + 12u));
    actions685((input + 64u));
    return input;
}

// 原函式 1120
U32 recordwriters1120(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0;
    U32 word0;
    frame = clientmem::pushframe(16);
    value5 = arg4 ? arg4 : 6579116u;
    arg4 = load<U32>(value5, 0);
    if (!arg2) {
        if (arg4) goto done4;
        goto done2;
    }
    value4 = 4294967294u;
    if (!arg3) goto done2;
    value6 = arg1 ? arg1 : (frame + 12u);
    if (arg4) {
        arg1 = arg3;
        goto done6;
    }
    arg1 = load<U8>(arg2, 0);
    arg4 = S32((arg1 << 24)) >> (24 & 31);
    if (S32(arg4) >= 0) {
        store<U32>(value6, 0, arg1);
        value4 = U32(arg4 != 0u);
        goto done2;
    }
    word0 = load<U32>(6568924u, 0);
    if (!load<U32>(word0, 0)) {
        store<U32>(value6, 0, (arg4 & 57343u));
        value4 = 1u;
        goto done2;
    }
    arg1 = arg1 - 194u;
    word0 = arg1;
    if (word0 > 50u) goto done4;
    arg4 = load<U32>(((arg1 << 2) + 4601728u), 0u);
    arg1 = arg3 - 1u;
    word0 = arg1;
    if (!word0) goto done3;
    ++arg2;
done6:;
    value8 = load<U8>(arg2, 0);
    value9 = value8 >> 3;
    if (((value9 - 16u) | (U32(S32(arg4) >> (26 & 31)) + value9)) > 7u) goto done4;
    do {
        --arg1;
        arg4 = (value8 - 128u) | (arg4 << 6);
        if (S32(arg4) >= 0) {
            store<U32>(value5, 0, 0u);
            store<U32>(value6, 0, arg4);
            value4 = arg3 - arg1;
            goto done2;
        }
        if (!arg1) goto done3;
        ++arg2;
        value8 = load<U8>(arg2, 0);
        word0 = value8;
    } while ((word0 & 192u) == 128u);
done4:;
    store<U32>(value5, 0, 0u);
    store<U32>(6568180u, 0, 25u);
    value4 = 4294967295u;
    goto done2;
done3:;
    store<U32>(value5, 0, arg4);
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 1121
U64 recordwriters1121(U32 arg1, U32 arg2, U32 arg3, U64 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0, value9 = 0;
    U32 value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, wide0;
    frame = clientmem::pushframe(16);
    value5 = load<U8>(arg1, 0);
    if (!value5) {
        value4 = arg1;
        goto done2;
    }
    value4 = arg1;
    do {
        value6 = S32((value5 << 24)) >> (24 & 31);
        if (!U32(U32(value6 == 32u) | U32((value6 - 9u) < 5u))) goto done4;
        value5 = U32(load<U8>(value4, 1));
        ++value4;
    } while (value5);
    goto done2;
done4:;
    value5 = value5 & 255u;
    switch ((value5 - 43u)) {
        case 0: goto done6;
        case 1: goto done2;
        case 2: goto done6;
        default: goto done2;
    }
done6:;
    value7 = U32(U32(value5 == 45u) ? 4294967295u : 0u);
    ++value4;
done2:;
    if ((arg3 | 16u) != 16u) goto done8;
    if (U32(load<U8>(value4, 0)) != 48u) goto done8;
    value9 = 1u;
    if ((U32(load<U8>(value4, 1)) & 223u) == 88u) {
        value4 = value4 + 2u;
        word0 = 16u;
        goto done7;
    }
    ++value4;
    word0 = arg3 ? arg3 : 8u;
    goto done7;
done8:;
    word0 = arg3 ? arg3 : 10u;
done7:;
    value10 = word0;
    value12 = U64(word0);
    arg3 = 0u;
repeat10:;
    value5 = 4294967248u;
    value6 = load<S8>(value4, 0);
    if (((value6 - 48u) & 255u) < 10u) goto done12;
    value5 = 4294967209u;
    if (((value6 - 97u) & 255u) < 26u) goto done12;
    value5 = 4294967241u;
    if (((value6 - 65u) & 255u) > 25u) goto done11;
done12:;
    value6 = value5 + value6;
    if (S32(value6) >= S32(value10)) goto done11;
    recordwriters587(frame, value12, 0ull, value11, 0ull);
    value5 = 1u;
    if (load<U64>(frame, 8) != 0ull) goto done13;
    value13 = value11 * value12;
    wide0 = value13;
    value14 = U64(value6);
    if (wide0 > (value14 ^ 18446744073709551615ull)) goto done13;
    value11 = value13 + value14;
    value9 = 1u;
    value5 = arg3;
done13:;
    ++value4;
    arg3 = value5;
    goto repeat10;
done11:;
    if (arg2) {
        store<U32>(arg2, 0, (value9 ? value4 : arg1));
    }
    if (arg3) {
        store<U32>(6568180u, 0, 68u);
        value12 = arg4 & 1ull;
        value7 = U32(!value12) ? value7 : 0u;
        value11 = arg4;
        goto done17;
    }
    if (arg4 > value11) goto done16;
    value12 = arg4 & 1ull;
done17:;
    if (value12) goto done19;
    if (value7) goto done19;
    store<U32>(6568180u, 0, 68u);
    arg4 = arg4 - 1ull;
    goto done15;
done19:;
    if (arg4 >= value11) goto done16;
    store<U32>(6568180u, 0, 68u);
    goto done15;
done16:;
    arg4 = U64(S32(value7));
    arg4 = (value11 ^ arg4) - arg4;
done15:;
    clientmem::popframe(frame, 16);
    return arg4;
}

// 原函式 1123
void recordwriters1123(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    if (arg2 <= 31u) {
        value2 = load<U32>(arg1, 0);
        word0 = arg1 + 4u;
        goto done2;
    }
    arg2 = arg2 - 32u;
    word0 = arg1;
done2:;
    value3 = load<U32>(word0, 0);
    store<U32>(arg1, 0, (value2 << (arg2 & 31)));
    store<U32>(arg1, 4, ((value3 << (arg2 & 31)) | (value2 >> ((32u - arg2) & 31))));
}

// 原函式 1124
void recordwriters1124(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    frame = clientmem::pushframe(240);
    store<U32>(frame, 236, arg3);
    store<U32>(frame, 232, arg2);
    store<U32>(frame, 0, arg1);
    if (arg2 != 1u) {
        value8 = arg1;
        value9 = 1u;
        goto done5;
    }
    value8 = arg1;
    value9 = 1u;
    if (arg3) goto done5;
    value7 = arg1;
    goto done4;
done5:;
repeat7:;
    value7 = value8 - (load<U32>((arg6 + (arg4 << 2)), 0u));
    if (S32(recordreaders925(value7, arg1)) <= 0) {
        value7 = value8;
        goto done4;
    }
    if (arg5) goto done10;
    if (S32(arg4) < 2) goto done10;
    arg5 = value8 - 20u;
    if (S32(recordreaders925(arg5, value7)) >= 0) goto done9;
    word0 = arg5 - (load<U32>((((arg4 << 2) + arg6) - 8u), 0u));
    if (S32(recordreaders925(word0, value7)) >= 0) goto done9;
done10:;
    store<U32>((frame + (value9 << 2)), 0u, value7);
    arg2 = recordreaders1752(arg2, arg3);
    recordwriters1125((frame + 232u), arg2);
    ++value9;
    arg4 = arg2 + arg4;
    arg5 = 0u;
    arg3 = load<U32>(frame, 236);
    value8 = value7;
    arg2 = load<U32>(frame, 232);
    if (arg2 != 1u) goto repeat7;
    if (arg3) goto repeat7;
    goto done3;
done9:;
    value7 = value8;
    goto done3;
done4:;
    if (!arg5) {
    done3:;
        buffers1751(frame, value9);
        recordwriters1333(value7, arg4, arg6);
    }
    clientmem::popframe(frame, 240);
}

// 原函式 1125
void recordwriters1125(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    if (arg2 <= 31u) {
        value2 = load<U32>(arg1, 4);
        word0 = arg1;
        goto done2;
    }
    arg2 = arg2 - 32u;
    word0 = arg1 + 4u;
done2:;
    value3 = load<U32>(word0, 0);
    store<U32>(arg1, 4, (value2 >> (arg2 & 31)));
    store<U32>(arg1, 0, ((value2 << ((32u - arg2) & 31)) | (value3 >> (arg2 & 31))));
}

// 原函式 1128
void recordwriters1128(U32 arg1, F64 arg2, F64 arg3, F64 arg4) {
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
    owners677(arg1, arg2, arg3, arg4, 0.0, 6.283185307179586);
}

// 原函式 1129
void recordwriters1129(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value5 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value6 = sdiv<S32>(word0, value1);
    if (value1) {
        value9 = sdiv<S32>(value5, 2u);
        value4 = sdiv<S32>(value6, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value10 = value4 >> 16;
                value11 = load<U32>(input, 0);
                value2 = value1;
                value3 = value9;
                do {
                    word2 = (value11 + (load<U32>(input, 12) * value10)) + ((value3 >> 14) & 262140u);
                    value8 = load<U32>(word2, 0);
                    store<U32>(value2, 0, ((((value8 << 16) & 16711680u) | (value8 & 65280u)) | ((value8 >> 16) & 255u)));
                    value2 = value2 + 4u;
                    value3 = value3 + value5;
                    --value7;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value3 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value4 = value4 + value6;
            value1 = value1 + load<U32>(input, 32);
        } while (value3);
        store<U32>(input, 20, value1);
    }
}

// 原函式 1130
void recordwriters1130(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    word0 = load<U32>(arg1, 36);
    value4 = sdiv<S32>(word0, 4u);
    value5 = load<U32>(arg1, 28);
    word0 = value5;
    if (!word0) goto done2;
    value7 = load<U32>(arg1, 16);
    value6 = load<U32>(arg1, 24);
    value8 = value6 & 7u;
    value6 = sdiv<S32>((value6 + 7u), 8u);
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 20);
    value9 = value4 << 2;
repeat3:;
    --value5;
    value4 = value6;
    switch ((value8 - 1u)) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done9;
        case 3: goto done8;
        case 4: goto done7;
        case 5: goto done6;
        case 6: goto done5;
        default: goto done12;
    }
done12:;
    word0 = 0u;
    goto done4;
done11:;
    word0 = 7u;
    goto done4;
done10:;
    word0 = 6u;
    goto done4;
done9:;
    word0 = 5u;
    goto done4;
done8:;
    word0 = 4u;
    goto done4;
done7:;
    word0 = 3u;
    goto done4;
done6:;
    word0 = 2u;
    goto done4;
done5:;
    word0 = 1u;
done4:;
    value3 = word0;
repeat13:;
    switch (value3) {
        case 0: goto done21;
        case 1: goto done20;
        case 2: goto done19;
        case 3: goto done18;
        case 4: goto done17;
        case 5: goto done16;
        case 6: goto done15;
        default: goto done14;
    }
done21:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 1u;
    goto repeat13;
done20:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 2u;
    goto repeat13;
done19:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 3u;
    goto repeat13;
done18:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 4u;
    goto repeat13;
done17:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 5u;
    goto repeat13;
done16:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 6u;
    goto repeat13;
done15:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    value3 = 7u;
    goto repeat13;
done14:;
    word1 = arg2 + (U32(load<U8>(value2, 1)) << 3);
    word1 = load<U32>(word1, 4);
    word2 = arg2 + (U32(load<U8>(value2, 0)) << 3);
    store<U32>(arg1, 0, (word1 + load<U32>(word2, 0)));
    value3 = value4 - 1u;
    value2 = value2 + 2u;
    arg1 = arg1 + 4u;
    if (S32(value4) > 1) {
        value4 = value3;
        goto done22;
    }
    value2 = value2 + value7;
    arg1 = arg1 + value9;
    if (value5) goto repeat3;
    goto done2;
done22:;
    value3 = 0u;
    goto repeat13;
done2:;
}

// 原函式 1141
U32 recordwriters1141(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, word0;
    U32 word1;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    value7 = arg2;
    do {
        value10 = 0u;
        value11 = load<U32>(value7, 72);
        if (value11) {
            do {
                value4 = load<U32>(value11, 0);
                value6 = load<U32>(value4, 72);
                value13 = 0u;
                word0 = 0u;
                if (!load<U8>(value4, 145)) goto done5;
                if (value6) {
                    value15 = load<F64>(value4, 56);
                    value16 = load<F64>(value4, 24);
                    value8 = 0u;
                    value5 = value6;
                    value12 = 0u;
                    do {
                        value14 = load<U32>(value5, 0);
                        if (value7 != value14) {
                            value17 = load<F64>(value14, 120);
                            value18 = load<F64>(value14, 128);
                            value12 = U32(value12 | U32(((value17 - value15) * (value18 - value15)) <= 0.0));
                            value8 = U32(value8 | U32(((value17 - value16) * (value18 - value16)) <= 0.0));
                        }
                        value5 = load<U32>(value5, 4);
                    } while (value5);
                    word0 = 0u;
                    if (((value8 & value12) & 1u)) goto done5;
                }
                store<U8>(value4, 145, 0u);
                store<U64>(value4, 8, 9221120237041090560ull);
                store<U64>(value4, 40, 9221120237041090560ull);
                store<U8>(value4, 32, 0u);
                store<U64>(value4, 24, 13830554455654793216ull);
                store<U64>(value4, 16, 9221120237041090560ull);
                store<U8>((value4 + 64u), 0u, 0u);
                store<U64>(value4, 56, 13830554455654793216ull);
                store<U64>(value4, 48, 9221120237041090560ull);
                word0 = 0u;
            done5:;
                value5 = word0;
                do {
                    value8 = value5;
                    value5 = value6;
                    if (!value5) goto done9;
                    value6 = load<U32>(value5, 4);
                } while (load<U32>(value5, 0) != value7);
                if (value8) {
                    store<U32>(value8, 4, value6);
                    goto done9;
                }
                store<U32>(value4, 72, value6);
                value13 = U32(!value6);
            done9:;
                value10 = value10 | value13;
                value11 = load<U32>(value11, 4);
            } while (value11);
        }
        value9 = value9 | value10;
        value7 = load<U32>(value7, 80);
        word1 = value7;
    } while (value7 ? U32(arg3 != word1) : 0u);
    value6 = 0u;
    store<U32>(arg2, 72, 0u);
    value5 = load<U32>((arg1 + 1032u), 0u);
    value7 = (0u - value5) & 3u;
    if ((value7 | 8u) > ((load<U32>((arg1 + 1036u), 0u)) - value5)) {
        browserhooks491((arg1 + 1028u), 8u, 4u);
        value5 = load<U32>(arg1, 1032);
        value7 = (0u - value5) & 3u;
        value6 = load<U32>(arg2, 72);
    }
    word0 = arg1;
    arg1 = value5 + value7;
    store<U32>(word0, 1032, (arg1 + 8u));
    store<U32>(arg1, 4, value6);
    store<U32>(arg1, 0, arg4);
    store<U32>(arg2, 72, arg1);
    return (value9 & 1u);
}

// 原函式 1145
void recordwriters1145(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
}

// 原函式 1146
U32 recordwriters1146(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 decimal0, decimal1;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 word0, word1;
    value10 = load<U32>(arg1, 0);
    store<U8>(arg2, 0, 0u);
    if (!value10) goto done3;
    store<U32>(arg1, 0, 0u);
    store<U32>(arg1, 4, value10);
    do {
        value17 = load<U32>(value10, 4);
        word0 = value17;
        if (load<U8>(word0, 24)) goto done2;
        word0 = load<U32>(value17, 16);
        value18 = load<U32>(word0, 32);
        word0 = load<U32>(value18, 192);
        if (word0 == load<U32>(value18, 188)) goto done2;
        value19 = load<U32>(value10, 12);
        word0 = value19;
        if (load<U8>(word0, 24)) goto done3;
        value8 = load<U32>(value10, 0);
        if (!value8) goto branch5;
        word0 = load<U32>(value19, 16);
        value16 = load<U32>(word0, 32);
        do {
            value11 = load<U32>(value8, 4);
            word0 = value11;
            if (load<U8>(word0, 24)) goto done2;
            word0 = load<U32>(value11, 16);
            value9 = load<U32>(word0, 32);
            word0 = load<U32>(value9, 192);
            if (word0 == load<U32>(value9, 188)) goto done2;
            value12 = load<U32>(value8, 12);
            word0 = value12;
            if (load<U8>(word0, 24)) goto done2;
            word0 = load<U32>(value12, 16);
            value13 = load<U32>(word0, 32);
            if (value9 == value18) {
                value9 = load<U32>(value10, 8);
                word0 = value9;
                if (load<U8>(word0, 24)) goto done3;
                value12 = load<U32>(value8, 8);
                word0 = value12;
                if (load<U8>(word0, 24)) goto done2;
                if (value13 == value16) goto done7;
                value2 = load<F64>(value12, 0);
                value3 = load<F64>(value11, 0);
                value4 = U32(value2 < value3) ? value2 : value3;
                value5 = load<F64>(value9, 0);
                value6 = load<F64>(value17, 0);
                value7 = U32(value5 < value6) ? value5 : value6;
                value4 = U32(value4 > value7) ? value4 : value7;
                decimal0 = value4;
                value14 = value2 > value3;
                value2 = value14 ? value2 : value3;
                value15 = value5 > value6;
                value3 = value15 ? value5 : value6;
                value2 = U32(value2 < value3) ? value2 : value3;
                decimal1 = value2;
                if (!U32(decimal0 < decimal1)) goto done7;
                word1 = load<U32>((value15 ? value17 : value9), 16u);
                if ((recordreaders1147(arg1, word1, (value14 ? value11 : value12), value4, value2, value16, value13, arg2))) goto done7;
                goto done2;
            }
            if (value13 == value18) {
                value11 = load<U32>(value10, 8);
                word0 = value11;
                if (load<U8>(word0, 24)) goto done2;
                value13 = load<U32>(value8, 16);
                word0 = value13;
                if (load<U8>(word0, 24)) goto done2;
                if (value9 == value16) goto done7;
                value2 = load<F64>(value13, 0);
                value3 = load<F64>(value12, 0);
                value4 = U32(value2 < value3) ? value2 : value3;
                value5 = load<F64>(value11, 0);
                value6 = load<F64>(value17, 0);
                value7 = U32(value5 < value6) ? value5 : value6;
                value4 = U32(value4 > value7) ? value4 : value7;
                decimal0 = value4;
                value14 = value2 > value3;
                value2 = value14 ? value2 : value3;
                value15 = value5 > value6;
                value3 = value15 ? value5 : value6;
                value2 = U32(value2 < value3) ? value2 : value3;
                decimal1 = value2;
                if (!U32(decimal0 < decimal1)) goto done7;
                word1 = load<U32>((value15 ? value17 : value11), 16u);
                if ((recordreaders1147(arg1, word1, (value14 ? value12 : value13), value4, value2, value16, value9, arg2))) goto done7;
                goto done2;
            }
            if (value9 == value16) {
                value9 = load<U32>(value10, 16);
                word0 = value9;
                if (load<U8>(word0, 24)) goto done2;
                value12 = load<U32>(value8, 8);
                word0 = value12;
                if (load<U8>(word0, 24)) goto done2;
                value2 = load<F64>(value12, 0);
                value3 = load<F64>(value11, 0);
                value4 = U32(value2 < value3) ? value2 : value3;
                value5 = load<F64>(value9, 0);
                value6 = load<F64>(value19, 0);
                value7 = U32(value5 < value6) ? value5 : value6;
                value4 = U32(value4 > value7) ? value4 : value7;
                decimal0 = value4;
                value14 = value2 > value3;
                value2 = value14 ? value2 : value3;
                value15 = value5 > value6;
                value3 = value15 ? value5 : value6;
                value2 = U32(value2 < value3) ? value2 : value3;
                decimal1 = value2;
                if (!U32(decimal0 < decimal1)) goto done7;
                word1 = load<U32>((value15 ? value19 : value9), 16u);
                if ((recordreaders1147(arg1, word1, (value14 ? value11 : value12), value4, value2, value18, value13, arg2))) goto done7;
                goto done2;
            }
            if (value13 != value16) goto done7;
            value11 = load<U32>(value10, 16);
            word0 = value11;
            if (load<U8>(word0, 24)) goto done2;
            value13 = load<U32>(value8, 16);
            word0 = value13;
            if (load<U8>(word0, 24)) goto done3;
            value2 = load<F64>(value13, 0);
            value3 = load<F64>(value12, 0);
            value4 = U32(value2 < value3) ? value2 : value3;
            value5 = load<F64>(value11, 0);
            value6 = load<F64>(value19, 0);
            value7 = U32(value5 < value6) ? value5 : value6;
            value4 = U32(value4 > value7) ? value4 : value7;
            decimal0 = value4;
            value14 = value2 > value3;
            value2 = value14 ? value2 : value3;
            value15 = value5 > value6;
            value3 = value15 ? value5 : value6;
            value2 = U32(value2 < value3) ? value2 : value3;
            decimal1 = value2;
            if (!U32(decimal0 < decimal1)) goto done7;
            word1 = load<U32>((value15 ? value19 : value11), 16u);
            if ((recordreaders1147(arg1, word1, (value14 ? value12 : value13), value4, value2, value18, value9, arg2))) goto done7;
            goto done2;
        done7:;
            value8 = load<U32>(value8, 0);
        } while (value8);
        value10 = load<U32>(value10, 0);
    } while (value10);
branch5:;
    value8 = arg1;
    do {
        arg2 = value8;
        value8 = load<U32>(arg2, 0);
    } while (value8);
    store<U32>(arg2, 0, load<U32>(arg1, 4));
    store<U32>(arg1, 4, 0u);
    value8 = load<U32>(arg1, 0);
    if (!value8) goto done3;
    do {
        word0 = load<U32>(value8, 4);
        word0 = load<U32>(word0, 16);
        arg2 = load<U32>(word0, 32);
        word0 = load<U32>(arg2, 192);
        if (word0 != load<U32>(arg2, 188)) {
            word0 = load<U32>(value8, 12);
            word0 = load<U32>(word0, 16);
            arg2 = load<U32>(word0, 32);
            word0 = load<U32>(arg2, 192);
            if (word0 != load<U32>(arg2, 188)) goto done14;
        }
        arg2 = load<U32>(value8, 0);
        store<U32>(arg1, 0, arg2);
        goto done13;
    done14:;
        arg2 = load<U32>(value8, 0);
        arg1 = value8;
    done13:;
        value8 = arg2;
    } while (value8);
done3:;
    return 1u;
done2:;
    return 0u;
}

// 原函式 1148
U32 recordwriters1148(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(16);
    if (!input) goto branch3;
repeat4:;
    value2 = load<U32>(input, 12);
    value16 = load<F64>(value2, 0);
    value6 = load<U32>(input, 4);
    value17 = load<F64>(value6, 0);
    value1 = value6;
    do {
        value1 = load<U32>(value1, 20);
        value3 = value1 == value6;
        if (!(!value3)) goto branch6;
    } while (value1 != value2);
branch6:;
    value5 = 0u;
    if (value3) goto done2;
    value8 = load<U32>(input, 16);
    value10 = load<U32>(value8, 16);
    if (load<U8>(value10, 24)) goto done2;
    value11 = load<U32>(value6, 16);
    word0 = value11;
    if (load<F64>(word0, 0) == 1.0) goto done2;
    value9 = load<U32>(value2, 16);
    value14 = load<U32>(input, 8);
    value3 = load<U32>(value14, 16);
    value2 = load<U32>(value11, 64);
    if (!U32(value16 > load<F64>(value8, 0))) {
        if (load<F64>(value9, 0) == 1.0) goto done2;
        word0 = value9 + 64u;
        goto done7;
    }
    word0 = value9 + 44u;
done7:;
    value4 = load<U32>(word0, 0);
    word0 = value4;
    if (!word0) goto done2;
    value12 = load<U32>(value9, 32);
    value15 = load<U32>(value11, 32);
    if (!U32(U32(value2 == value3) & U32(value4 == value10))) {
    repeat10:;
        value6 = 0u;
        value1 = load<U32>(value2, 20);
        word0 = value1;
        if (word0 == value2) goto done11;
        do {
            word0 = load<U32>(value1, 16);
            if (load<U32>(word0, 32) != value12) goto done13;
            if (load<U8>(value1, 24)) goto done13;
            value6 = value1;
            goto done11;
        done13:;
            value1 = load<U32>(value1, 20);
            word0 = value1;
        } while (word0 != value2);
    done11:;
        value1 = load<U32>(value4, 20);
        word1 = value1;
        if (value4 != word1) {
            do {
                word1 = load<U32>(value1, 16);
                if (value15 == load<U32>(word1, 32)) {
                    if (!load<U8>(value1, 24)) goto done16;
                }
                value1 = load<U32>(value1, 20);
                word0 = value1;
            } while (word0 != value4);
        }
        value13 = 0u;
        value5 = U32(value6 != 0u);
        value1 = 0u;
        goto done15;
    done16:;
        value13 = U32(value1 != 0u);
        value5 = U32(value6 != 0u);
        if (!value6) goto done15;
        if (!value1) {
        done15:;
            value3 = value2;
            value8 = value5 | value13;
            if (value8) {
                value3 = value5 ? value2 : value1;
                value1 = value5 ? value6 : value4;
                goto done20;
            }
            do {
                value5 = 0u;
                if (load<F64>(value3, 0) == 1.0) goto done2;
                value3 = load<U32>(value3, 64);
                value1 = load<U32>(value3, 20);
                word0 = value1;
                if (word0 != value3) {
                    do {
                        word1 = load<U32>(value1, 16);
                        if (value12 == load<U32>(word1, 32)) {
                            if (!load<U8>(value1, 24)) goto done20;
                        }
                        value1 = load<U32>(value1, 20);
                        word0 = value1;
                    } while (word0 != value3);
                }
            } while (value3 != load<U32>(value14, 16));
            goto done2;
        done20:;
            value5 = 0u;
            value18 = load<F64>(value3, 0) - value17;
            if (value18 == 0.0) goto done2;
            value19 = load<F64>(value1, 0) - value16;
            if (value19 == 0.0) goto done2;
            value20 = (load<F64>(value2, 0) - value17) / value18;
            decimal0 = value20;
            value21 = (load<F64>(value4, 0) - value16) / value19;
            if (decimal0 == value21) goto done2;
            store<U8>(frame, 15, 0u);
            if (U32(value8 ? value13 : U32(value20 < value21)) == 1u) {
                if ((indirect1857(value12, ((value19 * value20) + value16), value2, (frame + 15u)))) goto done26;
                goto done2;
            }
            if (!(indirect1857(value15, ((value18 * value21) + value17), value4, (frame + 15u)))) goto done2;
        done26:;
            value1 = load<U8>(frame, 15);
            value2 = value1 ? value11 : value2;
            value4 = value1 ? value9 : value4;
            value8 = load<U32>(input, 16);
            value10 = load<U32>(value8, 16);
            value14 = load<U32>(input, 8);
            value3 = load<U32>(value14, 16);
        }
        if (value2 != value3) {
            value17 = load<F64>(value2, 0);
            if (value17 == 1.0) {
                value5 = 0u;
                goto done2;
            }
            value2 = load<U32>(value2, 64);
        }
        if (value4 == value10) goto done30;
        value16 = load<F64>(value4, 0);
        word0 = load<U32>(input, 12);
        decimal0 = load<F64>(word0, 0);
        if (decimal0 > load<F64>(value8, 0)) {
            word0 = value4 + 44u;
            goto done31;
        }
        if (value16 == 1.0) {
            value5 = 0u;
            goto done2;
        }
        word0 = value4 + 64u;
    done31:;
        value4 = load<U32>(word0, 0);
        if (value4) goto done30;
        value5 = 0u;
        goto done2;
    done30:;
        if (value2 != value3) goto repeat10;
        if (value4 != value10) goto repeat10;
    }
    input = load<U32>(input, 0);
    if (input) goto repeat4;
branch3:;
    value5 = 1u;
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 1150
U32 recordwriters1150(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    value3 = load<U32>(arg2, 20);
    if (value3 == arg1) goto done3;
    do {
        value2 = load<U32>(value3, 20);
        if (!(arg2 != value2)) goto branch5;
        value3 = value2;
        word0 = value3;
    } while (word0 != arg1);
    goto done3;
branch5:;
    word0 = 0u;
    if (!(!recordwriters1160(arg1, arg2))) {
        value2 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, arg2);
        store<U32>(value3, 20, value2);
        word0 = load<U32>(arg1, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        arg2 = load<U32>(word0, 4);
        word0 = load<U32>(arg2, 0);
        if (!(word0 | load<U32>(arg2, 4))) goto done3;
        value3 = arg2 + 4u;
        value2 = arg1;
        do {
            if (load<U8>(value2, 26)) {
                recordwriters934(arg2, value2);
                recordwriters934(value3, value2);
            }
            value2 = load<U32>(value2, 20);
            word0 = value2;
        } while (word0 != arg1);
        value2 = load<U32>(arg2, 0);
        if (value2) {
            do {
                arg1 = load<U32>(value2, 0);
                word0 = load<U32>(value2, 4);
                if (load<U8>(word0, 24)) {
                    store<U32>(arg2, 0, arg1);
                    word0 = arg2;
                    goto done10;
                }
                word0 = value2;
            done10:;
                arg2 = word0;
                value2 = arg1;
            } while (value2);
        }
        value2 = load<U32>(value3, 0);
        if (!value2) goto done3;
        do {
            arg1 = load<U32>(value2, 0);
            word0 = load<U32>(value2, 4);
            if (load<U8>(word0, 24)) {
                store<U32>(value3, 0, arg1);
                word0 = value3;
                goto done12;
            }
            word0 = value2;
        done12:;
            value3 = word0;
            value2 = arg1;
        } while (value2);
    done3:;
        word0 = 1u;
    }
    return word0;
}

// 原函式 1152
void recordwriters1152(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    U32 value4 = 0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<F64>(value4, 0, F64(load<F32>(arg2, 0)));
    store<F64>(value4, 8, F64(load<F32>(arg2, 4)));
    store<F64>(value4, 16, F64(load<F32>(arg2, 8)));
    store<F64>(value4, 24, F64(load<F32>(arg2, 12)));
    store<F64>(value4, 32, F64(load<F32>(arg2, 16)));
    store<F64>(value4, 40, F64(load<F32>(arg2, 20)));
    store<F64>(value4, 48, F64(load<F32>(arg2, 24)));
    store<F64>(value4, 56, F64(load<F32>(arg2, 28)));
    recordwriters1368(arg1, value4, arg4);
    clientmem::popframe(value4, 64);
}

// 原函式 1153
void recordwriters1153(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal2;
    F64 decimal4;
    F32 value9 = 0, value10 = 0, value11 = 0;
    value9 = load<F32>(arg2, 12);
    value10 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value4 = F64(arg3);
    decimal4 = F64(load<F32>(arg2, 16));
    value5 = F64(load<F32>(arg2, 0));
    value6 = decimal4 - value5;
    value5 = (F64(load<F32>(arg2, 8)) - value5) * value4;
    value7 = (arg4 * ((arg4 * ((value4 * value6) - value6)) + (value6 - (value5 + value5)))) + value5;
    store<F64>(arg1, 0, value7);
    value8 = F64(value11);
    value5 = F64(value10) - value8;
    decimal2 = arg4 * ((value4 * value5) - value5);
    value4 = (F64(value9) - value8) * value4;
    value4 = (arg4 * (decimal2 + (value5 - (value4 + value4)))) + value4;
    store<F64>(arg1, 8, value4);
    if (value7 != 0.0) goto done2;
    if (value4 != 0.0) goto done2;
    if (!U32(U32(arg4 != 0.0) & U32(arg4 != 1.0))) {
        store<F64>(arg1, 8, value5);
        store<F64>(arg1, 0, value6);
        return;
    }
    recordwriters868(387094u);
done2:;
}

// 原函式 1154
void recordwriters1154(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 decimal2;
    F32 value10 = 0, value11 = 0;
    arg3 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 12);
    value11 = load<F32>(arg2, 4);
    value6 = F64(load<F32>(arg2, 16));
    value4 = arg4 + -1.0;
    value7 = F64(load<F32>(arg2, 0));
    value5 = 1.0 - (arg4 + arg4);
    value8 = (arg4 * value6) + ((value4 * value7) + (value5 * F64(load<F32>(arg2, 8))));
    store<F64>(arg1, 0, value8);
    value9 = F64(arg3);
    decimal2 = value4;
    value4 = F64(value11);
    value5 = (arg4 * value9) + ((decimal2 * value4) + (value5 * F64(value10)));
    store<F64>(arg1, 8, value5);
    if (value8 != 0.0) goto done2;
    if (value5 != 0.0) goto done2;
    if (!U32(U32(arg4 != 0.0) & U32(arg4 != 1.0))) {
        store<F64>(arg1, 8, (value9 - value4));
        store<F64>(arg1, 0, (value6 - value7));
        return;
    }
    recordwriters868(380623u);
done2:;
}

// 原函式 1155
void recordwriters1155(U32 arg1, U32 arg2, F32 arg3, F64 arg4) {
    F32 value4 = 0;
    F64 decimal1;
    arg3 = load<F32>(arg2, 12);
    value4 = load<F32>(arg2, 4);
    decimal1 = F64(load<F32>(arg2, 8));
    store<F64>(arg1, 0, (decimal1 - F64(load<F32>(arg2, 0))));
    store<F64>(arg1, 8, (F64(arg3) - F64(value4)));
}

// 原函式 1156
U32 recordwriters1156(F64 arg1, F64 arg2, F64 arg3, F64 arg4, U32 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, decimal1;
    U32 frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 word1;
    F32 value13 = 0, value14 = 0;
    frame = stackptr - 32u;
    word0 = load<U32>(arg5, 208);
    word0 = load<U32>(word0, 32);
    value9 = load<U32>(word0, 196);
    word0 = value9;
    value10 = value9 + 1u;
    value11 = S32(value10) >> (2 & 31);
    if (S32(word0) > S32(value11)) {
        value12 = arg6 ? arg5 : (arg5 + 64u);
        value10 = value10 - value11;
        arg5 = 1u;
        do {
            arg6 = value12 + (arg5 << 4);
            value6 = (load<F64>(arg6, 0) - arg1) * arg4;
            value13 = F32(value6);
            word0 = frame + (arg5 << 3);
            value7 = (load<F64>(arg6, 8) - arg2) * arg3;
            value14 = F32(value7);
            word1 = __builtin_fabsf(value14) <= 1.1920928955078125e-07f;
            if (word1 & U32(__builtin_fabsf(value13) <= 1.1920928955078125e-07f)) goto done5;
            arg6 = __builtin_bit_cast(U32, value14);
            value11 = U32(S32(arg6) < 0) ? (0u - (arg6 & 2147483647u)) : arg6;
            word1 = value11;
            arg6 = __builtin_bit_cast(U32, value13);
            arg6 = U32(S32(arg6) < 0) ? (0u - (arg6 & 2147483647u)) : arg6;
            if (U32(S32(word1) < S32((arg6 + 2u))) & U32(S32(arg6) < S32((value11 + 2u)))) goto done5;
            decimal1 = value7 - value6;
            goto done4;
        done5:;
            decimal1 = 0.0;
        done4:;
            store<F64>(word0, 0, decimal1);
            ++arg5;
            word0 = arg5;
        } while (word0 != value10);
        value7 = load<F64>(frame, 16);
        value6 = load<F64>(frame, 8);
    }
    arg5 = 4294967295u;
    if ((value6 * value7) < 0.0) goto done6;
    if (value9 == 4u) {
        arg1 = load<F64>(frame, 24);
        if ((value6 * arg1) < 0.0) goto done6;
        if ((value7 * arg1) < 0.0) goto done6;
    }
    if (value6 != 0.0) {
        return U32(value6 < 0.0);
    }
    if (value7 != 0.0) {
        return U32(value7 < 0.0);
    }
    arg5 = 4294967294u;
    if (value9 != 4u) goto done6;
    arg1 = load<F64>(frame, 24);
    if (arg1 == 0.0) goto done6;
    arg5 = U32(arg1 < 0.0);
done6:;
    return arg5;
}

// 原函式 1157
U32 recordwriters1157(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, real0, real1;
    U64 value16 = 0, value17 = 0;
    frame = clientmem::pushframe(80);
    if (load<U8>(arg1, 1328)) goto done4;
    if (!load<U8>(arg3, 52)) {
        recordwriters939(arg1, arg2, load<F32>(arg3, 40), frame, arg3, (arg3 + 24u));
        store<U8>(arg3, 52, 1u);
    }
    if (!load<U8>(arg3, 53)) {
        recordwriters939(arg1, arg2, load<F32>(arg3, 48), frame, (arg3 + 16u), (arg3 + 32u));
        store<U8>(arg3, 53, 1u);
    }
    real0 = load<F32>(arg1, 16);
    switch ((recordwriters1161(real0, arg3, 1u) - 1u)) {
        case 0: goto done9;
        case 1: goto done7;
        default: goto done10;
    }
done10:;
    real0 = load<F32>(arg3, 0);
    value6 = real0 - load<F32>(arg3, 16);
    real0 = value6 * value6;
    real1 = load<F32>(arg3, 4);
    value6 = real1 - load<F32>(arg3, 20);
    real0 = real0 + (value6 * value6);
    value6 = load<F32>(arg1, 12);
    if (!U32(real0 <= (value6 * value6))) goto done8;
done9:;
    recordwriters939(arg1, arg2, load<F32>(arg3, 44), frame, (frame + 64u), 0u);
    value12 = load<F32>(arg3, 16);
    value7 = load<F32>(arg3, 0);
    value6 = value12 - value7;
    value13 = load<F32>(frame, 64);
    value8 = value13 - value7;
    value14 = load<F32>(frame, 68);
    value9 = load<F32>(arg3, 4);
    value10 = value14 - value9;
    value15 = load<F32>(arg3, 20);
    value11 = value15 - value9;
    value6 = ((value6 * value8) + (value10 * value11)) / ((value6 * value6) + (value11 * value11));
    if (!U32(value6 >= 0.0f)) goto done12;
    if (!U32(value6 <= 1.0f)) goto done12;
    real1 = value7;
    value7 = 1.0f - value6;
    value8 = ((value12 * value6) + (real1 * value7)) - value13;
    value6 = ((value15 * value6) + (value9 * value7)) - value14;
    real0 = (value8 * value8) + (value6 * value6);
    goto done11;
done12:;
    real0 = (value8 * value8) + (value10 * value10);
done11:;
    if (!U32(real0 < load<F32>(arg1, 16))) goto done8;
    arg2 = load<U32>(arg1, 1320);
    store<U64>(frame, 0, load<U64>(arg3, 16));
    value4 = 1u;
    arg1 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), frame);
    store<U8>(frame, 64, 1u);
    browserhooks380((arg1 + 300u), (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done2;
done8:;
    if (!load<U8>(arg1, 1328)) goto done3;
    goto done4;
done7:;
    store<U8>(arg1, 1328, 1u);
done4:;
    if (!load<U8>(arg3, 52)) {
        recordwriters939(arg1, arg2, load<F32>(arg3, 40), frame, arg3, (arg3 + 24u));
        store<U8>(arg3, 52, 1u);
    }
    if (!load<U8>(arg3, 53)) {
        recordwriters939(arg1, arg2, load<F32>(arg3, 48), frame, (arg3 + 16u), (arg3 + 32u));
        store<U8>(arg3, 53, 1u);
    }
    real0 = load<F32>(arg1, 16);
    value4 = recordwriters1161(real0, arg3, 0u);
    if (value4 == 2u) {
        recordwriters939(arg1, arg2, load<F32>(arg3, 44), (frame | 8u), frame, 0u);
        real0 = load<F32>(arg1, 12);
        word0 = recordwriters1391(real0, arg3, frame, arg3);
        goto done17;
    }
    word0 = value4;
done17:;
    switch ((word0 - 1u)) {
        case 0: goto done15;
        case 1: goto done16;
        default: goto done3;
    }
done16:;
    value4 = 1u;
    value16 = load<U64>(arg3, 8);
    value17 = load<U64>(arg3, 16);
    word3 = load<U32>(arg1, 1320) == 1u;
    arg1 = arg1 + (word3 ? 504u : 96u);
    recordwriters387(arg1);
    arg2 = browserhooks421((arg1 + 256u), 2u);
    store<U64>(arg2, 8, value17);
    store<U64>(arg2, 0, value16);
    store<U8>(frame, 0, 2u);
    browserhooks380((arg1 + 300u), frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done2;
done15:;
    if (load<U8>(arg3, 54)) goto done3;
    arg2 = load<U32>(arg1, 1320);
    store<U64>(frame, 0, load<U64>(arg3, 16));
    value4 = 1u;
    arg1 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), frame);
    store<U8>(frame, 64, 1u);
    browserhooks380((arg1 + 300u), (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done2;
done3:;
    value6 = load<F32>(arg3, 16);
    value6 = (value6 - value6) * load<F32>(arg3, 20);
    if (value6 != value6) {
        value4 = 0u;
        goto done2;
    }
    value4 = 1u;
    value5 = load<U32>(arg1, 1324);
    store<U32>(arg1, 1324, (value5 + 1u));
    word0 = (U32(load<U8>(arg1, 1328)) << 2) + 4560020u;
    if (S32(load<U32>(word0, 0)) <= S32(value5)) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 0, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), frame);
        store<U8>(frame, 64, 1u);
        browserhooks380((arg2 + 300u), (frame + 64u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
        goto done2;
    }
    value6 = load<F32>(arg3, 40);
    value7 = load<F32>(arg3, 44);
    store<U8>(frame, 53, 0u);
    store<F32>(frame, 48, value7);
    store<F32>(frame, 40, value6);
    value8 = (value6 + value7) * 0.5f;
    store<F32>(frame, 44, value8);
    if (!U32(U32(value6 < value8) & U32(value7 > value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done20;
    }
    store<U64>(frame, 0, load<U64>(arg3, 0));
    value16 = load<U64>(arg3, 24);
    store<U8>(frame, 52, 1u);
    store<U64>(frame, 24, value16);
    value4 = 0u;
    if (!recordwriters1157(arg1, arg2, frame)) goto done2;
    value6 = load<F32>(arg3, 44);
    value7 = load<F32>(arg3, 48);
    store<F32>(frame, 48, value7);
    store<F32>(frame, 40, value6);
    store<U16>(frame, 52, 0u);
    value8 = (value6 + value7) * 0.5f;
    store<F32>(frame, 44, value8);
    if (!U32(U32(value6 < value8) & U32(value7 > value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done20;
    }
    store<U64>(frame, 16, load<U64>(arg3, 16));
    value16 = load<U64>(arg3, 32);
    store<U8>(frame, 53, 1u);
    store<U64>(frame, 32, value16);
    if (!recordwriters1157(arg1, arg2, frame)) goto done2;
done20:;
    store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
    value4 = 1u;
done2:;
    clientmem::popframe(frame, 80);
    return value4;
}

// 原函式 1159
void recordwriters1159(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1;
    F32 value11 = 0, value12 = 0, real0;
    F64 decimal2;
repeat2:;
    value9 = load<U32>(arg2, 16);
    value7 = load<U32>(value9, 32);
    value5 = load<U32>(value7, 196);
    word0 = value5;
    value10 = load<U32>(arg4, 16);
    value6 = load<U32>(value10, 32);
    value8 = load<U32>(value6, 196);
    if (S32(word0) < S32(value8)) goto done3;
    if (S32(value5) > S32(value8)) goto done4;
    value8 = ((value5 - U32(S32((value5 + 1u)) >> (2 & 31))) << 1) + 2u;
    if (S32(value8) <= 0) goto done3;
    value5 = load<U32>(value7, 164);
    value11 = load<F32>(value5, 0);
    real0 = value11;
    value7 = load<U32>(value6, 164);
    value12 = load<F32>(value7, 0);
    if (real0 < value12) goto done3;
    value6 = 0u;
    if (value11 > value12) goto done4;
    do {
        ++value6;
        word0 = value6;
        if (word0 == value8) goto done3;
        value11 = load<F32>(value5, 4);
        real0 = value11;
        value12 = load<F32>(value7, 4);
        if (real0 < value12) goto done3;
        value7 = value7 + 4u;
        value5 = value5 + 4u;
    } while (!U32(value11 > value12));
    if (S32(value6) >= S32(value8)) goto done3;
done4:;
    decimal2 = load<F64>(arg4, 0);
    value6 = decimal2 < load<F64>(arg5, 0);
    value5 = value6 ? arg3 : arg2;
    value7 = value6 ? arg2 : arg3;
    arg3 = value6 ? arg5 : arg4;
    arg2 = value6 ? arg4 : arg5;
    arg4 = value7;
    arg5 = value5;
    goto repeat2;
done3:;
    arg4 = load<U32>(arg5, 16);
    arg5 = load<U32>(arg3, 16);
    word1 = load<U32>(arg1, 8);
    arg3 = load<U32>(word1, 0);
    value5 = load<U32>(arg3, 4);
    arg2 = (0u - value5) & 3u;
    word0 = arg2;
    if ((word0 | 20u) > (load<U32>(arg3, 8) - value5)) {
        browserhooks491(arg3, 20u, 4u);
        value5 = load<U32>(arg3, 4);
        arg2 = (0u - value5) & 3u;
    }
    arg2 = arg2 + value5;
    store<U32>(arg3, 4, (arg2 + 20u));
    store<U32>(arg2, 16, 0u);
    store<U64>(arg2, 8, 0ull);
    store<U64>(arg2, 0, 0ull);
    arg3 = load<U32>(arg1, 0);
    store<U32>(arg2, 4, value9);
    store<U32>(arg2, 0, arg3);
    store<U8>(value9, 26, 1u);
    store<U32>(arg2, 12, value10);
    store<U8>(value10, 26, 1u);
    store<U32>(arg2, 8, arg5);
    store<U8>(arg5, 26, 1u);
    store<U32>(arg2, 16, arg4);
    store<U8>(arg4, 26, 1u);
    store<U32>(arg1, 0, arg2);
}

// 原函式 1160
U32 recordwriters1160(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    F64 value12 = 0;
    value8 = 1000000u;
    value9 = arg1;
    do {
        --value8;
        word0 = value8;
        if (!word0) goto done2;
        value6 = value9;
        value9 = load<U32>(value6, 20);
        if (load<U8>(value6, 24)) goto done4;
        value2 = arg2;
        value5 = load<U32>(value6, 16);
        value4 = load<U32>(value5, 32);
        value7 = load<U32>(value4, 192);
        word0 = value7;
        value11 = load<U32>(value4, 188);
        if (word0 == value11) goto done4;
        do {
            value3 = load<U32>(value2, 16);
            if (load<U32>(value3, 32) != value4) goto done7;
            if (load<U8>(value2, 24)) goto done7;
            value12 = load<F64>(value2, 0);
            if (value12 == 0.0) goto done8;
            if (value12 == 1.0) goto done8;
            value2 = load<U32>(value3, 44);
            value10 = load<U32>(value3, 64);
            store<U32>(value2, 64, value10);
            store<U32>(value10, 44, value2);
            if (load<U8>(value3, 88)) {
                store<U32>(value4, 192, (value7 - 1u));
            }
            store<U32>(value4, 188, (value11 - 1u));
            word0 = load<U32>(value4, 152);
            word0 = load<U32>(word0, 0);
            value2 = load<U32>(word0, 4);
            if (value2) {
                recordwriters1021(value2, value3, value6);
                value5 = load<U32>(value6, 16);
            }
            store<U8>(value3, 24, 1u);
            value2 = value3;
            do {
                if (value3 == load<U32>(value2, 16)) {
                    store<U32>(value2, 16, value5);
                }
                value2 = load<U32>(value2, 20);
                word0 = value2;
            } while (word0 != value3);
            goto done4;
        done8:;
            value12 = load<F64>(value6, 0);
            if (value12 == 0.0) goto done6;
            if (value12 == 1.0) goto done6;
            value6 = load<U32>(value5, 44);
            value10 = load<U32>(value5, 64);
            store<U32>(value6, 64, value10);
            store<U32>(value10, 44, value6);
            if (load<U8>(value5, 88)) {
                store<U32>(value4, 192, (value7 - 1u));
            }
            store<U32>(value4, 188, (value11 - 1u));
            word0 = load<U32>(value4, 152);
            word0 = load<U32>(word0, 0);
            value4 = load<U32>(word0, 4);
            if (value4) {
                recordwriters1021(value4, value5, value2);
                value3 = load<U32>(value2, 16);
            }
            store<U8>(value5, 24, 1u);
            value2 = value5;
            do {
                if (value5 == load<U32>(value2, 16)) {
                    store<U32>(value2, 16, value3);
                }
                value2 = load<U32>(value2, 20);
                word0 = value2;
            } while (word0 != value5);
            goto done4;
        done7:;
            value2 = load<U32>(value2, 20);
            word0 = value2;
        } while (word0 != arg2);
        goto done4;
    done6:;
        value3 = value4;
        do {
            if (!load<U8>(value3, 88)) {
                store<U8>(value3, 88, 1u);
                ++value7;
                store<U32>(value4, 192, value7);
            }
            value3 = load<U32>(value3, 64);
            word0 = value3;
        } while (load<F64>(word0, 0) != 1.0);
        store<U8>(value6, 24, 1u);
        store<U8>(value2, 24, 1u);
    done4:;
    } while (arg1 != value9);
    word0 = load<U32>(arg1, 32);
    word0 = load<U32>(word0, 152);
    word0 = load<U32>(word0, 0);
    value3 = load<U32>(word0, 4);
    word0 = load<U32>(value3, 0);
    if (!(word0 | load<U32>(value3, 4))) goto done2;
    arg2 = value3 + 4u;
    value2 = arg1;
    do {
        if (load<U8>(value2, 26)) {
            recordwriters934(value3, value2);
            recordwriters934(arg2, value2);
        }
        value2 = load<U32>(value2, 20);
        word0 = value2;
    } while (word0 != arg1);
    value2 = load<U32>(value3, 0);
    if (value2) {
        do {
            arg1 = load<U32>(value2, 0);
            word0 = load<U32>(value2, 4);
            if (load<U8>(word0, 24)) {
                store<U32>(value3, 0, arg1);
                word0 = value3;
                goto done23;
            }
            word0 = value2;
        done23:;
            value3 = word0;
            value2 = arg1;
        } while (value2);
    }
    value2 = load<U32>(arg2, 0);
    if (!value2) goto done2;
    do {
        arg1 = load<U32>(value2, 0);
        word0 = load<U32>(value2, 4);
        if (load<U8>(word0, 24)) {
            store<U32>(arg2, 0, arg1);
            word0 = arg2;
            goto done25;
        }
        word0 = value2;
    done25:;
        arg2 = word0;
        value2 = arg1;
    } while (value2);
done2:;
    return U32(value8 != 0u);
}

// 原函式 1161
U32 recordwriters1161(F32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 real0;
    U32 word0;
    value3 = load<F32>(arg2, 24);
    value5 = load<F32>(arg2, 36);
    value4 = load<F32>(arg2, 32);
    value6 = load<F32>(arg2, 28);
    value7 = (value3 * value5) - (value4 * value6);
    real0 = value7;
    if (real0 != 0.0f) {
        value10 = value7 - value7;
        real0 = value10;
        if (real0 == value10) goto done4;
    }
    goto done3;
done4:;
    store<U8>(arg2, 54, 0u);
    value10 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 20);
    value8 = value10 - value12;
    value11 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 16);
    value9 = value11 - value13;
    value14 = (value4 * value8) - (value9 * value5);
    real0 = value14;
    if (U32(!U32(real0 >= 0.0f)) != U32(((value3 * value8) + (value9 * (-value6))) >= 0.0f)) {
        value7 = ((value4 * value9) + (value8 * value5)) / ((value4 * value4) + (value5 * value5));
        real0 = value7;
        if (!U32(real0 >= 0.0f)) goto done8;
        if (!U32(value7 <= 1.0f)) goto done8;
        value4 = (value13 + (value4 * value7)) - value11;
        value5 = (value12 + (value5 * value7)) - value10;
        real0 = (value4 * value4) + (value5 * value5);
        goto done7;
    done8:;
        real0 = (value9 * value9) + (value8 * value8);
    done7:;
        value5 = real0;
        value8 = value13 - value11;
        value9 = value12 - value10;
        value4 = ((value3 * value8) + (value9 * value6)) / ((value3 * value3) + (value6 * value6));
        real0 = value4;
        if (!U32(real0 >= 0.0f)) goto done10;
        if (!U32(value4 <= 1.0f)) goto done10;
        value3 = (value11 + (value3 * value4)) - value13;
        real0 = value3 * value3;
        value3 = (value10 + (value6 * value4)) - value12;
        real0 = real0 + (value3 * value3);
        goto done9;
    done10:;
        real0 = (value8 * value8) + (value9 * value9);
    done9:;
        value3 = real0;
        return U32((U32(value3 > value5) ? real0 : value5) <= arg1);
    }
    arg1 = value14 / value7;
    real0 = arg1;
    if (real0 > (arg1 + -1.0f)) {
        word0 = 2u;
        if (arg3) goto done2;
        store<F32>(arg2, 12, (value10 + (arg1 * value6)));
        store<F32>(arg2, 8, (value11 + (arg1 * value3)));
        return 2u;
    }
done3:;
    store<U8>(arg2, 54, U32(((value3 * value4) + (value6 * value5)) < 0.0f));
    word0 = 1u;
done2:;
    return word0;
}

// 原函式 1164
U32 recordwriters1164(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, real1;
    F32 real0;
    F64 value11 = 0, value12 = 0, value13 = 0;
    U64 value14 = 0, value15 = 0;
    frame = clientmem::pushframe(80);
    if (!load<U8>(arg3, 52)) {
        recordwriters1170(arg2, load<F32>(arg3, 40), (frame + 64u), frame);
        value6 = load<F32>(frame, 4);
        value7 = load<F32>(frame, 0);
        if (value7 != 0.0f) goto done3;
        if (value6 != 0.0f) goto done3;
        real0 = load<F32>(arg2, 16);
        value7 = real0 - load<F32>(arg2, 0);
        real0 = load<F32>(arg2, 20);
        value6 = real0 - load<F32>(arg2, 4);
    done3:;
        value8 = load<F32>(arg1, 0);
        value11 = F64(value7);
        value12 = F64(value6);
        value13 = F64(value8) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value6 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value9 = (value6 - value6) * value7;
        if (value9 == value9) {
            if (value6 != 0.0f) goto done4;
            if (value7 != 0.0f) goto done4;
        }
        value7 = 0.0f;
        value6 = value8;
    done4:;
        store<F32>(frame, 0, value6);
        store<F32>(frame, 4, value7);
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(arg3, 0, ((value8 * value7) + load<F32>(frame, 64)));
        store<F32>(arg3, 4, (load<F32>(frame, 68) - (value8 * value6)));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        store<U8>(arg3, 52, 1u);
    }
    if (!load<U8>(arg3, 53)) {
        recordwriters1170(arg2, load<F32>(arg3, 48), (frame + 64u), frame);
        value6 = load<F32>(frame, 4);
        value7 = load<F32>(frame, 0);
        if (value7 != 0.0f) goto done7;
        if (value6 != 0.0f) goto done7;
        real0 = load<F32>(arg2, 16);
        value7 = real0 - load<F32>(arg2, 0);
        real0 = load<F32>(arg2, 20);
        value6 = real0 - load<F32>(arg2, 4);
    done7:;
        value8 = load<F32>(arg1, 0);
        value11 = F64(value7);
        value12 = F64(value6);
        value13 = F64(value8) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value6 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value9 = (value6 - value6) * value7;
        if (value9 == value9) {
            if (value6 != 0.0f) goto done8;
            if (value7 != 0.0f) goto done8;
        }
        value7 = 0.0f;
        value6 = value8;
    done8:;
        store<F32>(frame, 0, value6);
        store<F32>(frame, 4, value7);
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(arg3, 16, ((value8 * value7) + load<F32>(frame, 64)));
        store<F32>(arg3, 20, (load<F32>(frame, 68) - (value8 * value6)));
        store<U64>(arg3, 32, load<U64>(frame, 0));
        store<U8>(arg3, 53, 1u);
    }
    real0 = load<F32>(arg1, 16);
    value4 = recordwriters1161(real0, arg3, 0u);
    if (value4 == 2u) {
        recordwriters1170(arg2, load<F32>(arg3, 44), (frame | 8u), (frame + 64u));
        value9 = 0.0f;
        value7 = load<F32>(frame, 68);
        value8 = load<F32>(frame, 64);
        real0 = value8;
        if (real0 != 0.0f) goto done15;
        if (value7 != 0.0f) goto done15;
        value6 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        real1 = load<F32>(arg2, 16);
        value8 = real1 - load<F32>(arg2, 0);
        store<F32>(frame, 64, value8);
        value7 = value6 - value7;
    done15:;
        value6 = load<F32>(arg1, 0);
        value11 = F64(value8);
        value12 = F64(value7);
        value13 = F64(value6) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value8 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value10 = (value8 - value8) * value7;
        if (value10 == value10) {
            value4 = U32(value8 == 0.0f) & U32(value7 == 0.0f);
            value9 = value4 ? 0.0f : value7;
            value6 = value4 ? value6 : value8;
        }
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(frame, 0, ((value8 * value9) + load<F32>(frame, 8)));
        store<F32>(frame, 4, (load<F32>(frame, 12) - (value8 * value6)));
        real0 = load<F32>(arg1, 12);
        word0 = recordwriters1391(real0, arg3, frame, arg3);
        goto done14;
    }
    word0 = value4;
done14:;
    switch ((word0 - 1u)) {
        case 0: goto done12;
        case 1: goto done13;
        default: goto done11;
    }
done13:;
    value4 = 1u;
    value14 = load<U64>(arg3, 8);
    value15 = load<U64>(arg3, 16);
    word3 = load<U32>(arg1, 1320) == 1u;
    arg1 = arg1 + (word3 ? 504u : 96u);
    recordwriters387(arg1);
    arg2 = browserhooks421((arg1 + 256u), 2u);
    store<U64>(arg2, 8, value15);
    store<U64>(arg2, 0, value14);
    store<U8>(frame, 0, 2u);
    browserhooks380((arg1 + 300u), frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done10;
done12:;
    arg2 = load<U32>(arg1, 1320);
    store<U64>(frame, 0, load<U64>(arg3, 16));
    value4 = 1u;
    arg1 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), frame);
    store<U8>(frame, 64, 1u);
    browserhooks380((arg1 + 300u), (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done10;
done11:;
    value6 = load<F32>(arg3, 16);
    value6 = (value6 - value6) * load<F32>(arg3, 20);
    real0 = value6;
    if (real0 != value6) {
        value4 = 0u;
        goto done10;
    }
    value4 = 1u;
    value5 = load<U32>(arg1, 1324);
    store<U32>(arg1, 1324, (value5 + 1u));
    if (S32(value5) >= 16) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 0, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), frame);
        store<U8>(frame, 64, 1u);
        browserhooks380((arg2 + 300u), (frame + 64u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
        goto done10;
    }
    value6 = load<F32>(arg3, 40);
    value8 = load<F32>(arg3, 44);
    store<U8>(frame, 53, 0u);
    store<F32>(frame, 48, value8);
    store<F32>(frame, 40, value6);
    value7 = (value6 + value8) * 0.5f;
    store<F32>(frame, 44, value7);
    if (!U32(U32(value6 < value7) & U32(value7 < value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done19;
    }
    store<U64>(frame, 0, load<U64>(arg3, 0));
    value14 = load<U64>(arg3, 24);
    store<U8>(frame, 52, 1u);
    store<U64>(frame, 24, value14);
    value4 = 0u;
    if (!recordwriters1164(arg1, arg2, frame)) goto done10;
    value6 = load<F32>(arg3, 44);
    value8 = load<F32>(arg3, 48);
    store<F32>(frame, 48, value8);
    store<F32>(frame, 40, value6);
    store<U16>(frame, 52, 0u);
    value7 = (value6 + value8) * 0.5f;
    store<F32>(frame, 44, value7);
    if (!U32(U32(value6 < value7) & U32(value7 < value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done19;
    }
    store<U64>(frame, 16, load<U64>(arg3, 16));
    value14 = load<U64>(arg3, 32);
    store<U8>(frame, 53, 1u);
    store<U64>(frame, 32, value14);
    if (!recordwriters1164(arg1, arg2, frame)) goto done10;
done19:;
    store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
    value4 = 1u;
done10:;
    clientmem::popframe(frame, 80);
    return value4;
}

// 原函式 1165
U32 recordwriters1165(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U64 value22 = 0;
    frame = clientmem::pushframe(112);
    store<U64>(arg1, 0, 0ull);
    store<U64>(arg1, 32, 0ull);
    store<U64>(arg1, 24, 0ull);
    store<U64>(arg1, 16, 0ull);
    store<U64>(arg1, 8, 0ull);
    switch (load<U32>(arg2, 48)) {
        case 0: goto done8;
        case 1: goto done8;
        case 2: goto done7;
        default: goto done6;
    }
done8:;
    store<U32>(arg1, 8, 4559971u);
    store<U32>(arg1, 4, 4u);
    store<U32>(arg1, 20, 0u);
    store<U64>(arg1, 12, 5ull);
    store<U32>(arg1, 0, (arg1 + 52u));
    store<U64>(arg1, 24, load<U64>(arg2, 0));
    store<U64>(arg1, 32, load<U64>(arg2, 8));
    store<U8>(arg1, 40, 0u);
    value5 = arg3;
    switch (arg3) {
        case 0: goto done9;
        case 1: goto done10;
        default: goto done5;
    }
done10:;
    value5 = 1u;
done9:;
    store<U8>(arg1, 48, 1u);
    store<U32>(arg1, 44, value5);
    value5 = load<U32>(arg2, 0);
    value8 = load<U32>(arg2, 4);
    store<U32>(frame, 44, value8);
    store<U32>(frame, 40, value5);
    value7 = load<U32>(arg2, 8);
    store<U32>(frame, 52, value8);
    store<U32>(frame, 48, value7);
    arg2 = load<U32>(arg2, 12);
    store<U32>(frame, 68, arg2);
    store<U32>(frame, 60, arg2);
    store<U32>(frame, 64, value5);
    store<U32>(frame, 56, value7);
    value5 = frame + 40u;
    arg2 = (arg4 + 1u) >> 1;
    store<U64>(arg1, 52, (load<U64>((value5 + ((arg2 & 3u) << 3)), 0u)));
    word1 = arg2;
    arg2 = arg3 ? 3u : 1u;
    arg3 = word1 + arg2;
    store<U64>(arg1, 60, (load<U64>((((arg3 & 3u) << 3) + value5), 0u)));
    arg3 = arg2 + arg3;
    store<U64>(arg1, 68, (load<U64>((((arg3 & 3u) << 3) + value5), 0u)));
    store<U64>(arg1, 76, (load<U64>(((((arg2 + arg3) & 3u) << 3) + value5), 0u)));
    goto done2;
done7:;
    recordwriters1025(arg1, (arg1 + 52u), arg2, arg3, (arg4 >> 1));
    goto done2;
done6:;
    store<U32>(arg1, 16, 4559984u);
    store<U32>(arg1, 20, 4u);
    value9 = arg1 + 52u;
    store<U32>(arg1, 0, value9);
    value7 = U32(!arg3) ^ U32(!(arg4 & 1u));
    store<U32>(arg1, 12, (value7 ? 9u : 10u));
    store<U32>(arg1, 8, (value7 ? 4560000u : 4560009u));
    store<U32>(arg1, 4, (value7 ? 12u : 13u));
    store<U64>(arg1, 24, load<U64>(arg2, 0));
    store<U64>(arg1, 32, load<U64>(arg2, 8));
    store<U8>(arg1, 40, 0u);
    value5 = arg3;
    switch (arg3) {
        case 0: goto done3;
        case 1: goto done4;
        default: goto done5;
    }
done5:;
    __builtin_trap();
done4:;
    value5 = 1u;
done3:;
    store<U8>(arg1, 48, 5u);
    store<U32>(arg1, 44, value5);
    value5 = arg3 ? 7u : 1u;
    store<U32>(frame, 108, value5);
    value8 = arg4 & 7u;
    store<U32>(frame, 104, value8);
    value12 = load<F32>(arg2, 12);
    value13 = load<F32>(arg2, 8);
    value11 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 4);
    store<F32>(frame, 44, value15);
    store<F32>(frame, 40, (value14 + value11));
    value11 = load<F32>(arg2, 24);
    store<F32>(frame, 52, value15);
    store<F32>(frame, 48, (value13 - value11));
    store<F32>(frame, 60, (value15 + load<F32>(arg2, 28)));
    store<F32>(frame, 56, value13);
    store<F32>(frame, 68, (value12 - load<F32>(arg2, 36)));
    store<F32>(frame, 64, value13);
    value11 = load<F32>(arg2, 32);
    store<F32>(frame, 76, value12);
    store<F32>(frame, 72, (value13 - value11));
    value11 = load<F32>(arg2, 40);
    store<F32>(frame, 84, value12);
    store<F32>(frame, 80, (value14 + value11));
    store<F32>(frame, 92, (value12 - load<F32>(arg2, 44)));
    store<F32>(frame, 88, value14);
    store<F32>(frame, 100, (value15 + load<F32>(arg2, 20)));
    store<F32>(frame, 96, value14);
    store<F32>(frame, 28, value12);
    store<F32>(frame, 20, value12);
    store<F32>(frame, 12, value15);
    store<F32>(frame, 24, value14);
    store<F32>(frame, 16, value13);
    store<F32>(frame, 8, value13);
    store<F32>(frame, 4, value15);
    store<F32>(frame, 0, value14);
    arg2 = arg3 ? 3u : 1u;
    store<U32>(frame, 36, arg2);
    store<U64>(arg1, 52, (load<U64>(((frame + 40u) + (value8 << 3)), 0u)));
    arg3 = U32((arg4 >> 1) + U32(arg3 != 0u));
    if (value7) {
        arg3 = arg2 + arg3;
        store<U64>(arg1, 60, (load<U64>((frame + ((arg3 & 3u) << 3)), 0u)));
        value6 = frame + 40u;
        arg4 = value5 + value8;
        store<U64>(arg1, 68, (load<U64>((value6 + ((arg4 & 7u) << 3)), 0u)));
        arg4 = (arg4 + value5) & 7u;
        store<U64>(arg1, 76, (load<U64>(((arg4 << 3) + value6), 0u)));
        word1 = arg2;
        word2 = arg2;
        arg2 = (arg2 + arg3) & 3u;
        arg3 = word2 + arg2;
        value16 = load<U64>((frame + (((word1 + arg3) & 3u) << 3)), 0u);
        arg4 = arg4 + value5;
        value7 = (arg4 + value5) & 7u;
        value8 = value7 + value5;
        value17 = load<U64>((((value8 & 7u) << 3) + value6), 0u);
        value18 = load<U64>((frame + ((arg3 & 3u) << 3)), 0u);
        value19 = load<U64>(((value7 << 3) + value6), 0u);
        value20 = load<U64>((((arg4 & 7u) << 3) + value6), 0u);
        value21 = load<U64>((frame + (arg2 << 3)), 0u);
        arg3 = value5 + value8;
        value22 = load<U64>((((arg3 & 7u) << 3) + value6), 0u);
        word0 = 11u;
        goto done11;
    }
    value6 = frame + 40u;
    arg4 = value5 + value8;
    store<U64>(arg1, 60, (load<U64>((value6 + ((arg4 & 7u) << 3)), 0u)));
    arg3 = arg2 + arg3;
    store<U64>(arg1, 68, (load<U64>((frame + ((arg3 & 3u) << 3)), 0u)));
    arg4 = (arg4 + value5) & 7u;
    store<U64>(arg1, 76, (load<U64>(((arg4 << 3) + value6), 0u)));
    arg3 = arg2 + arg3;
    value7 = arg3 + arg2;
    value17 = load<U64>((frame + ((value7 & 3u) << 3)), 0u);
    arg4 = arg4 + value5;
    value8 = (arg4 + value5) & 7u;
    value10 = value8 + value5;
    value18 = load<U64>((((value10 & 7u) << 3) + value6), 0u);
    value19 = load<U64>(((value8 << 3) + value6), 0u);
    value20 = load<U64>((frame + ((arg3 & 3u) << 3)), 0u);
    value21 = load<U64>((((arg4 & 7u) << 3) + value6), 0u);
    arg3 = (value5 + value10) & 7u;
    value22 = load<U64>(((arg3 << 3) + value6), 0u);
    arg3 = arg3 + value5;
    value16 = load<U64>((((arg3 & 7u) << 3) + value6), 0u);
    store<U64>(arg1, 140, (load<U64>((frame + (((arg2 + value7) & 3u) << 3)), 0u)));
    word0 = 12u;
done11:;
    arg2 = word0;
    store<U64>(arg1, 132, value16);
    store<U64>(arg1, 124, value22);
    store<U64>(arg1, 116, value17);
    store<U64>(arg1, 108, value18);
    store<U64>(arg1, 100, value19);
    store<U64>(arg1, 92, value20);
    store<U64>(arg1, 84, value21);
    store<U64>((value9 + (arg2 << 3)), 0u, (load<U64>(((frame + 40u) + (((arg3 + value5) & 7u) << 3)), 0u)));
done2:;
    clientmem::popframe(frame, 112);
    return arg1;
}

// 原函式 1166
U32 recordwriters1166(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, real1;
    F32 real0;
    F64 value11 = 0, value12 = 0, value13 = 0;
    U64 value14 = 0, value15 = 0;
    frame = clientmem::pushframe(80);
    if (!load<U8>(arg3, 52)) {
        recordwriters1171(arg2, load<F32>(arg3, 40), (frame + 64u), frame);
        value6 = load<F32>(frame, 4);
        value7 = load<F32>(frame, 0);
        if (value7 != 0.0f) goto done3;
        if (value6 != 0.0f) goto done3;
        real0 = load<F32>(arg2, 16);
        value7 = real0 - load<F32>(arg2, 0);
        real0 = load<F32>(arg2, 20);
        value6 = real0 - load<F32>(arg2, 4);
    done3:;
        value8 = load<F32>(arg1, 0);
        value11 = F64(value7);
        value12 = F64(value6);
        value13 = F64(value8) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value6 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value9 = (value6 - value6) * value7;
        if (value9 == value9) {
            if (value6 != 0.0f) goto done4;
            if (value7 != 0.0f) goto done4;
        }
        value7 = 0.0f;
        value6 = value8;
    done4:;
        store<F32>(frame, 0, value6);
        store<F32>(frame, 4, value7);
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(arg3, 0, ((value8 * value7) + load<F32>(frame, 64)));
        store<F32>(arg3, 4, (load<F32>(frame, 68) - (value8 * value6)));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        store<U8>(arg3, 52, 1u);
    }
    if (!load<U8>(arg3, 53)) {
        recordwriters1171(arg2, load<F32>(arg3, 48), (frame + 64u), frame);
        value6 = load<F32>(frame, 4);
        value7 = load<F32>(frame, 0);
        if (value7 != 0.0f) goto done7;
        if (value6 != 0.0f) goto done7;
        real0 = load<F32>(arg2, 16);
        value7 = real0 - load<F32>(arg2, 0);
        real0 = load<F32>(arg2, 20);
        value6 = real0 - load<F32>(arg2, 4);
    done7:;
        value8 = load<F32>(arg1, 0);
        value11 = F64(value7);
        value12 = F64(value6);
        value13 = F64(value8) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value6 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value9 = (value6 - value6) * value7;
        if (value9 == value9) {
            if (value6 != 0.0f) goto done8;
            if (value7 != 0.0f) goto done8;
        }
        value7 = 0.0f;
        value6 = value8;
    done8:;
        store<F32>(frame, 0, value6);
        store<F32>(frame, 4, value7);
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(arg3, 16, ((value8 * value7) + load<F32>(frame, 64)));
        store<F32>(arg3, 20, (load<F32>(frame, 68) - (value8 * value6)));
        store<U64>(arg3, 32, load<U64>(frame, 0));
        store<U8>(arg3, 53, 1u);
    }
    real0 = load<F32>(arg1, 16);
    value4 = recordwriters1161(real0, arg3, 0u);
    if (value4 == 2u) {
        recordwriters1171(arg2, load<F32>(arg3, 44), (frame | 8u), (frame + 64u));
        value9 = 0.0f;
        value7 = load<F32>(frame, 68);
        value8 = load<F32>(frame, 64);
        real0 = value8;
        if (real0 != 0.0f) goto done15;
        if (value7 != 0.0f) goto done15;
        value6 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        real1 = load<F32>(arg2, 16);
        value8 = real1 - load<F32>(arg2, 0);
        store<F32>(frame, 64, value8);
        value7 = value6 - value7;
    done15:;
        value6 = load<F32>(arg1, 0);
        value11 = F64(value8);
        value12 = F64(value7);
        value13 = F64(value6) / (__builtin_sqrt(((value11 * value11) + (value12 * value12))));
        value8 = F32((value13 * value11));
        value7 = F32((value13 * value12));
        value10 = (value8 - value8) * value7;
        if (value10 == value10) {
            value4 = U32(value8 == 0.0f) & U32(value7 == 0.0f);
            value9 = value4 ? 0.0f : value7;
            value6 = value4 ? value6 : value8;
        }
        value8 = F32(S32(load<U32>(arg1, 1320)));
        store<F32>(frame, 0, ((value8 * value9) + load<F32>(frame, 8)));
        store<F32>(frame, 4, (load<F32>(frame, 12) - (value8 * value6)));
        real0 = load<F32>(arg1, 12);
        word0 = recordwriters1391(real0, arg3, frame, arg3);
        goto done14;
    }
    word0 = value4;
done14:;
    switch ((word0 - 1u)) {
        case 0: goto done12;
        case 1: goto done13;
        default: goto done11;
    }
done13:;
    value4 = 1u;
    value14 = load<U64>(arg3, 8);
    value15 = load<U64>(arg3, 16);
    word3 = load<U32>(arg1, 1320) == 1u;
    arg1 = arg1 + (word3 ? 504u : 96u);
    recordwriters387(arg1);
    arg2 = browserhooks421((arg1 + 256u), 2u);
    store<U64>(arg2, 8, value15);
    store<U64>(arg2, 0, value14);
    store<U8>(frame, 0, 2u);
    browserhooks380((arg1 + 300u), frame);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    goto done10;
done12:;
    arg2 = load<U32>(arg1, 1320);
    store<U64>(frame, 0, load<U64>(arg3, 16));
    value4 = 1u;
    arg1 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), frame);
    store<U8>(frame, 64, 1u);
    browserhooks380((arg1 + 300u), (frame + 64u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done10;
done11:;
    value6 = load<F32>(arg3, 16);
    value6 = (value6 - value6) * load<F32>(arg3, 20);
    real0 = value6;
    if (real0 != value6) {
        value4 = 0u;
        goto done10;
    }
    value4 = 1u;
    value5 = load<U32>(arg1, 1324);
    store<U32>(arg1, 1324, (value5 + 1u));
    if (S32(value5) >= 16) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 0, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), frame);
        store<U8>(frame, 64, 1u);
        browserhooks380((arg2 + 300u), (frame + 64u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
        goto done10;
    }
    value6 = load<F32>(arg3, 40);
    value8 = load<F32>(arg3, 44);
    store<U8>(frame, 53, 0u);
    store<F32>(frame, 48, value8);
    store<F32>(frame, 40, value6);
    value7 = (value6 + value8) * 0.5f;
    store<F32>(frame, 44, value7);
    if (!U32(U32(value6 < value7) & U32(value7 < value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done19;
    }
    store<U64>(frame, 0, load<U64>(arg3, 0));
    value14 = load<U64>(arg3, 24);
    store<U8>(frame, 52, 1u);
    store<U64>(frame, 24, value14);
    value4 = 0u;
    if (!recordwriters1166(arg1, arg2, frame)) goto done10;
    value6 = load<F32>(arg3, 44);
    value8 = load<F32>(arg3, 48);
    store<F32>(frame, 48, value8);
    store<F32>(frame, 40, value6);
    store<U16>(frame, 52, 0u);
    value7 = (value6 + value8) * 0.5f;
    store<F32>(frame, 44, value7);
    if (!U32(U32(value6 < value7) & U32(value7 < value8))) {
        arg2 = load<U32>(arg1, 1320);
        store<U64>(frame, 64, load<U64>(arg3, 16));
        arg2 = arg1 + U32(U32(arg2 == 1u) ? 504u : 96u);
        recordwriters387(arg2);
        browserhooks395((arg2 + 256u), (frame + 64u));
        store<U8>(frame, 79, 1u);
        browserhooks380((arg2 + 300u), (frame + 79u));
        store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
        goto done19;
    }
    store<U64>(frame, 16, load<U64>(arg3, 16));
    value14 = load<U64>(arg3, 32);
    store<U8>(frame, 53, 1u);
    store<U64>(frame, 32, value14);
    if (!recordwriters1166(arg1, arg2, frame)) goto done10;
done19:;
    store<U32>(arg1, 1324, (load<U32>(arg1, 1324) - 1u));
    value4 = 1u;
done10:;
    clientmem::popframe(frame, 80);
    return value4;
}

// 原函式 1168
U32 recordwriters1168(F64 arg1, F64 arg2, F64 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, decimal1, decimal0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 decimal4, decimal5;
    U32 value7 = 0, word0, word2, word3;
    U64 wide3, wide4;
    magnitude = __builtin_fabs((arg2 / arg1));
    word2 = magnitude >= 1e+16;
    if (!U32(word2 ? 0u : U32(arg1 != 0.0))) {
        word2 = __builtin_fabs(arg2) < 1.1920928955078125e-07;
        if (!U32(word2 ? 0u : U32(arg2 != 0.0))) {
            store<U64>(arg4, 0, 0ull);
            return U32(U32(arg3 == 0.0) | U32(__builtin_fabs(arg3) < 1.1920928955078125e-07));
        }
        arg1 = (-arg3) / arg2;
        store<F64>(arg4, 0, arg1);
        magnitude2 = __builtin_fabs(arg1);
        return U32(magnitude2 < __builtin_inf());
    }
    value6 = arg2 * -0.5;
    value4 = value6 * value6;
    value5 = arg1 * arg3;
    arg2 = value4 - value5;
    decimal0 = arg2;
    if (!U32((__builtin_fabs(decimal0) * 3.0) >= (value4 + value5))) {
        value5 = recordwriters621(arg1, arg3, (-value5));
        arg2 = arg2 + (recordwriters621(value6, value6, (-value4)) - value5);
    }
    if (arg2 == 0.0) {
        value4 = value6 / arg1;
        decimal0 = value4;
        goto done4;
    }
    value4 = __builtin_bit_cast(F64, 9221120237041090560ull);
    decimal0 = __builtin_bit_cast(F64, 9221120237041090560ull);
    if (!U32(arg2 > 0.0)) goto done4;
    decimal0 = arg3;
    arg3 = __builtin_sqrt(arg2);
    arg3 = value6 + (U32(value6 > 0.0) ? arg3 : (-arg3));
    value4 = decimal0 / arg3;
    decimal0 = arg3 / arg1;
done4:;
    value5 = decimal0;
    arg1 = __builtin_fabs(arg2);
    word0 = arg1 > __builtin_inf();
    if (!U32(word0 | U32(arg1 < __builtin_inf()))) goto done7;
    if (arg2 < 0.0) goto done7;
    word3 = __builtin_fabs(value5) < 1.1920928955078125e-07;
    arg2 = U32(value5 == 0.0) ? 0.0 : (word3 ? 0.0 : value5);
    arg1 = __builtin_fabs(arg2);
    word0 = arg1 > __builtin_inf();
    if (word0 | U32(arg1 < __builtin_inf())) {
        store<F64>(arg4, 0, arg2);
        word0 = 1u;
        goto done8;
    }
    word0 = 0u;
done8:;
    value7 = word0;
    word3 = __builtin_fabs(value4) < 1.1920928955078125e-07;
    arg2 = U32(value4 == 0.0) ? 0.0 : (word3 ? 0.0 : value4);
    arg3 = __builtin_fabs(arg2);
    word0 = arg3 > __builtin_inf();
    if (!U32(word0 | U32(arg3 < __builtin_inf()))) goto done7;
    store<F64>((arg4 + (value7 << 3)), 0u, arg2);
    value7 = 1u;
    word0 = arg1 < __builtin_inf();
    if (!U32(word0 | U32(arg1 > __builtin_inf()))) goto done7;
    arg1 = load<F64>(arg4, 0);
    decimal0 = arg1;
    arg2 = load<F64>(arg4, 8);
    decimal1 = arg2;
    if (decimal0 == decimal1) goto done7;
    magnitude3 = __builtin_fabs((arg2 - arg1));
    wide3 = U64(__builtin_bit_cast(U64, arg2)) & 9218868437227405312ull;
    arg2 = __builtin_bit_cast(F64, wide3);
    wide4 = U64(__builtin_bit_cast(U64, arg1)) & 9218868437227405312ull;
    decimal4 = __builtin_bit_cast(F64, wide4);
    decimal5 = 2.2250738585072014e-308;
    arg1 = __builtin_wasm_max_f64(decimal4, decimal5);
    word2 = magnitude3 < ((U32(arg1 < arg2) ? arg2 : arg1) * 3.774758283725532e-15);
    value7 = word2 ? 1u : 2u;
done7:;
    return value7;
}

// 原函式 1169
void recordwriters1169(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, real2, real3, real0;
    F32 minimum;
    F32 minimum2;
    F32 minimum3;
    U32 value7 = 0, value8 = 0, word0;
    if (!arg2) goto done3;
    if (arg4) {
        value7 = 2u;
        if (S32(arg4) >= 2) {
            real2 = load<F32>(arg3, 0);
            recordwriters1911(arg1, arg2, real2, load<F32>(arg3, 4));
            arg2 = arg2 + 48u;
            if (arg4 <= 3u) goto done6;
            value8 = arg4 - 1u;
            do {
                arg1 = value7;
                value7 = arg3 + (arg1 << 2);
                real2 = load<F32>(value7, 0);
                value4 = load<F32>((value7 - 4u), 0u);
                value5 = 1.0f - value4;
                minimum = __builtin_wasm_min_f32(((real2 - value4) / value5), 1.0f);
                real3 = (load<F32>(value7, 4) - value4) / value5;
                minimum2 = __builtin_wasm_min_f32(real3, 1.0f);
                recordwriters1911(arg2, arg2, (U32(minimum > 0.0f) ? minimum : 0.0f), (U32(minimum2 > 0.0f) ? minimum2 : 0.0f));
                arg2 = arg2 + 48u;
                value7 = arg1 + 2u;
                word0 = value7;
            } while (S32(word0) < S32(value8));
            if (S32(arg4) <= S32(value7)) goto done3;
            value7 = arg3 + (value7 << 2);
            word0 = arg1 | 1u;
            goto done5;
        }
        if (arg4 != 1u) goto done3;
        value4 = load<F32>(arg3, 0);
        goto done4;
    done6:;
        if (arg4 != 3u) goto done3;
        value7 = arg3 + 8u;
        word0 = 1u;
    done5:;
        arg1 = word0;
        real0 = load<F32>(value7, 0);
        value4 = load<F32>((arg3 + (arg1 << 2)), 0u);
        minimum3 = __builtin_wasm_min_f32(((real0 - value4) / (1.0f - value4)), 1.0f);
        value4 = U32(minimum3 > 0.0f) ? minimum3 : 0.0f;
        arg1 = arg2;
    done4:;
        recordwriters716(arg1, arg2, value4);
    done3:;
        return;
    }
    store<U64>(arg2, 0, load<U64>(arg1, 0));
    store<U64>(arg2, 24, load<U64>(arg1, 24));
    store<U64>(arg2, 16, load<U64>(arg1, 16));
    store<U64>(arg2, 8, load<U64>(arg1, 8));
}

// 原函式 1170
void recordwriters1170(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, real0, real1, real2;
    if (arg3) {
        value8 = load<F32>(arg1, 20);
        value9 = load<F32>(arg1, 12);
        value5 = load<F32>(arg1, 4);
        value4 = load<F32>(arg1, 0);
        real2 = load<F32>(arg1, 8);
        value7 = load<F32>(arg1, 24);
        value6 = real2 * value7;
        value10 = value6 - value4;
        real1 = value4 + (((value10 + value10) + ((value4 + (load<F32>(arg1, 16) - (value6 + value6))) * arg2)) * arg2);
        value4 = value7 + -1.0f;
        value4 = value4 + value4;
        value6 = ((value4 + ((0.0f - value4) * arg2)) * arg2) + 1.0f;
        store<F32>(arg3, 0, (real1 / value6));
        value4 = value9 * value7;
        value7 = value4 - value5;
        store<F32>(arg3, 4, ((value5 + (((value7 + value7) + ((value5 + (value8 - (value4 + value4))) * arg2)) * arg2)) / value6));
    }
    if (arg4) {
        if (arg2 != 0.0f) goto done7;
        value4 = load<F32>(arg1, 0);
        if (value4 != load<F32>(arg1, 8)) goto done7;
        value6 = load<F32>(arg1, 4);
        if (value6 != load<F32>(arg1, 12)) goto done7;
        value5 = load<F32>(arg1, 20);
        value7 = load<F32>(arg1, 16);
        goto done6;
    done7:;
        if (arg2 != 1.0f) {
            value5 = load<F32>(arg1, 20);
            value4 = load<F32>(arg1, 12);
            value7 = load<F32>(arg1, 16);
            value6 = load<F32>(arg1, 8);
            goto done5;
        }
        value5 = load<F32>(arg1, 20);
        value4 = load<F32>(arg1, 12);
        value6 = load<F32>(arg1, 8);
        real0 = value6;
        value7 = load<F32>(arg1, 16);
        if (real0 != value7) goto done5;
        if (value4 != value5) goto done5;
        value6 = load<F32>(arg1, 4);
        value4 = load<F32>(arg1, 0);
    done6:;
        value5 = value5 - value6;
        real0 = value7 - value4;
        goto done4;
    done5:;
        value9 = load<F32>(arg1, 4);
        real0 = value4 - value9;
        value4 = load<F32>(arg1, 24);
        value8 = real0 * value4;
        value5 = value5 - value9;
        value5 = value8 + (((((value4 * value5) - value5) * arg2) + ((value5 - value8) - value8)) * arg2);
        value8 = load<F32>(arg1, 0);
        value6 = (value6 - value8) * value4;
        value7 = value7 - value8;
        real0 = value6 + (((((value7 * value4) - value7) * arg2) + ((value7 - value6) - value6)) * arg2);
    done4:;
        arg2 = real0;
        store<F32>(arg4, 4, value5);
        store<F32>(arg4, 0, arg2);
    }
}

// 原函式 1171
void recordwriters1171(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real0, real1;
    U64 value10 = 0;
    if (arg3) {
        value6 = load<F32>(arg1, 20);
        value4 = load<F32>(arg1, 12);
        value7 = load<F32>(arg1, 4);
        real1 = load<F32>(arg1, 0);
        value5 = load<F32>(arg1, 8);
        value10 = load<U64>(arg1, 0);
        value8 = __builtin_bit_cast(F32, U32(value10));
        value9 = value5 - value8;
        store<F32>(arg3, 0, (real1 + (((value9 + value9) + (((load<F32>(arg1, 16) - (value5 + value5)) + value8) * arg2)) * arg2)));
        real1 = value7;
        value5 = __builtin_bit_cast(F32, (U32((value10 >> (32ull & 63)))));
        value7 = value4 - value5;
        store<F32>(arg3, 4, (real1 + (((value7 + value7) + (((value6 - (value4 + value4)) + value5) * arg2)) * arg2)));
    }
    if (arg4) {
        if (arg2 != 0.0f) goto done7;
        value5 = load<F32>(arg1, 0);
        if (value5 != load<F32>(arg1, 8)) goto done7;
        value6 = load<F32>(arg1, 4);
        if (value6 != load<F32>(arg1, 12)) goto done7;
        value4 = load<F32>(arg1, 20);
        value7 = load<F32>(arg1, 16);
        goto done6;
    done7:;
        if (arg2 != 1.0f) {
            value4 = load<F32>(arg1, 20);
            value5 = load<F32>(arg1, 12);
            value7 = load<F32>(arg1, 16);
            value6 = load<F32>(arg1, 8);
            goto done5;
        }
        value4 = load<F32>(arg1, 20);
        value5 = load<F32>(arg1, 12);
        value6 = load<F32>(arg1, 8);
        real0 = value6;
        value7 = load<F32>(arg1, 16);
        if (real0 != value7) goto done5;
        if (value4 != value5) goto done5;
        value6 = load<F32>(arg1, 4);
        value5 = load<F32>(arg1, 0);
    done6:;
        value4 = value4 - value6;
        real0 = value7 - value5;
        goto done4;
    done5:;
        value8 = value5 - load<F32>(arg1, 4);
        value4 = value8 + (((value4 - value5) - value8) * arg2);
        value4 = value4 + value4;
        value5 = value6 - load<F32>(arg1, 0);
        arg2 = value5 + (((value7 - value6) - value5) * arg2);
        real0 = arg2 + arg2;
    done4:;
        arg2 = real0;
        store<F32>(arg4, 4, value4);
        store<F32>(arg4, 0, arg2);
    }
}

// 原函式 1172
void recordwriters1172() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 363625u);
    store<U32>(frame, 4, 17u);
    store<U32>(frame, 0, 380732u);
    recordwriters634(428047u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1176
void recordwriters1176(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real0, real1, real2;
    U32 value16 = 0, word0, word1, word2;
    if (load<U8>(arg2, 344)) goto done2;
    value11 = load<F32>(arg3, 12);
    value4 = load<F32>(arg3, 8);
    value12 = load<F32>(arg3, 4);
    value3 = load<F32>(arg3, 0);
    value14 = paths389(arg2);
    value15 = load<F32>(arg2, 40);
    value13 = load<F32>(arg2, 44);
    word0 = load<U32>(arg2, 48) + 4552464u;
    if (load<U8>(word0, 0)) goto done3;
    owners789((arg2 + 56u), value3);
    value16 = load<U32>(arg2, 76);
    if (!value16) goto done3;
    arg3 = load<U32>(arg2, 84);
    value16 = arg3 + (value16 * 48u);
    do {
        real0 = paths389(arg3);
        value5 = load<F32>(arg3, 44);
        value7 = value5 * load<F32>(arg3, 40);
        value7 = value7 + value7;
        real1 = value7;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value7);
            goto done5;
        }
        word1 = 2147483648u;
    done5:;
        value7 = real0 + (F32(S32((word1 << 1))));
        value6 = U32(value6 < value7) ? value7 : value6;
        value8 = value8 + (F32((F64(value5) * 1.4)));
        arg3 = arg3 + 48u;
        word0 = arg3;
    } while (word0 != value16);
done3:;
    word0 = arg2;
    if (!load<U8>(arg2, 92)) {
        value5 = 0.0f;
        value7 = 0.0f;
        real1 = 0.0f;
        goto done7;
    }
    arg3 = load<U32>(arg2, 88);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        value5 = 0.0f;
        value7 = 0.0f;
        real1 = 0.0f;
        if (U32(load<U8>((arg3 + 5662400u), 0u)) > 99u) goto done7;
    }
    strings1175((arg2 + 140u));
    real1 = paths389((arg2 + 144u));
    value10 = load<F32>(arg2, 188);
    value5 = value10 * load<F32>(arg2, 184);
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done12;
    }
    word2 = 2147483648u;
done12:;
    value5 = real1 + (F32(S32((word2 << 1))));
    value9 = __builtin_wasm_max_f32(value3, 0.0f);
    value5 = (U32(value5 > value9) ? value5 : value9) + 0.0f;
    value7 = __builtin_wasm_max_f32(value4, 0.0f) + 0.0f;
    value9 = value9 + 0.0f;
    real1 = (F32((F64(value10) * 1.4))) + 10.0f;
done7:;
    value10 = real1;
    store<F32>(word0, 340, real1);
    store<F32>(arg2, 336, value7);
    store<F32>(arg2, 332, value10);
    store<F32>(arg2, 328, value5);
    store<F32>(arg2, 324, value10);
    store<F32>(arg2, 320, value9);
    store<F32>(arg2, 312, value4);
    store<F32>(arg2, 304, value3);
    store<F32>(arg2, 300, value8);
    store<F32>(arg2, 296, value6);
    store<F32>(arg2, 292, value8);
    store<F32>(arg2, 288, value6);
    store<F32>(arg2, 284, value8);
    store<F32>(arg2, 280, value6);
    store<F32>(arg2, 272, value4);
    store<F32>(arg2, 264, value3);
    store<F32>(arg2, 236, value11);
    store<F32>(arg2, 232, value4);
    store<F32>(arg2, 228, value12);
    store<F32>(arg2, 224, value3);
    value3 = F32((F64(value13) * 1.4));
    store<F32>(arg2, 260, value3);
    store<F32>(arg2, 252, value3);
    store<F32>(arg2, 244, value3);
    value11 = __builtin_wasm_max_f32((value11 - value3), 0.0f);
    store<F32>(arg2, 276, value11);
    value12 = __builtin_wasm_max_f32((value12 - value3), 0.0f);
    store<F32>(arg2, 268, value12);
    word0 = arg2;
    real1 = value14;
    value4 = value13 * value15;
    value4 = value4 + value4;
    if (__builtin_fabsf(value4) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done14;
    }
    word2 = 2147483648u;
done14:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 256, value4);
    store<F32>(arg2, 248, value4);
    store<F32>(arg2, 240, value4);
    value3 = ((value3 + 0.0f) + value8) + value10;
    store<F32>(arg2, 220, value3);
    store<F32>(arg2, 212, value3);
    store<F32>(arg2, 204, value3);
    store<F32>(arg2, 316, (__builtin_wasm_max_f32((value11 - value8), 0.0f)));
    store<F32>(arg2, 308, (__builtin_wasm_max_f32((value12 - value8), 0.0f)));
    value8 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value6 = U32(value6 > value8) ? value6 : value8;
    store<F32>(arg2, 216, (U32(value6 < value7) ? value7 : value6));
    store<F32>(arg2, 208, (U32(value5 > value6) ? value5 : value6));
    store<F32>(arg2, 200, (U32(value6 < value9) ? value9 : value6));
    if (load<U8>(arg2, 344)) goto done2;
    store<U8>(arg2, 344, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 200));
    store<U64>(arg1, 16, load<U64>(arg2, 216));
    store<U64>(arg1, 8, load<U64>(arg2, 208));
}

// 原函式 1177
void recordwriters1177(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1, word2, word3;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 maximum;
    F32 value10 = 0, value11 = 0, value12 = 0, real0, real1;
    F32 maximum2;
    F32 real2, real3;
    U64 value14 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(5485464u, 0)) goto done2;
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    value8 = paths389(5483624u);
    real1 = load<F32>(frame, 84);
    value5 = load<F32>(5483668u, 0);
    value9 = F32((F64(value5) * 1.4));
    maximum = __builtin_wasm_max_f32((real1 - value9), 0.0f);
    store<F32>(frame, 84, maximum);
    store<U64>(frame, 48, load<U64>(frame, 80));
    real1 = load<F32>(frame, 76) - value9;
    value4 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 76, value4);
    store<U64>(frame, 40, load<U64>(frame, 72));
    value7 = load<F32>(5483664u, 0);
    arg2 = load<U32>(5483672u, 0);
    value10 = paths389(arg2);
    value11 = load<F32>(arg2, 40);
    value12 = load<F32>(arg2, 44);
    real1 = maximum;
    word2 = load<U32>(5483672u, 0);
    value6 = F32((F64(load<F32>(word2, 44)) * 1.4));
    maximum2 = __builtin_wasm_max_f32((real1 - value6), 0.0f);
    store<F32>(frame, 84, maximum2);
    store<U64>(frame, 32, load<U64>(frame, 80));
    store<F32>(frame, 84, (__builtin_wasm_max_f32((maximum2 + -10.0f), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 80));
    value4 = __builtin_wasm_max_f32((value4 - value6), 0.0f);
    store<F32>(frame, 76, value4);
    value14 = load<U64>(frame, 72);
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value4 + -10.0f), 0.0f)));
    store<U64>(frame, 24, value14);
    store<U64>(frame, 8, load<U64>(frame, 72));
    recordwriters1935((frame + 88u), (frame + 72u));
    store<U64>(5485456u, 0, load<U64>(frame, 104));
    store<U64>(5485448u, 0, load<U64>(frame, 96));
    store<U64>(5485440u, 0, load<U64>(frame, 88));
    value4 = ((value9 + 0.0f) + value6) + 10.0f;
    store<F32>(5485300u, 0, (value4 + load<F32>(frame, 108)));
    store<F32>(5485292u, 0, (value4 + load<F32>(frame, 100)));
    store<F32>(5485284u, 0, (value4 + load<F32>(frame, 92)));
    real0 = value8;
    value4 = value5 * value7;
    value4 = value4 + value4;
    real1 = value4;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done3;
    }
    word1 = 2147483648u;
done3:;
    value8 = real0 + (F32(S32((word1 << 1))));
    value4 = U32(value8 > 0.0f) ? value8 : 0.0f;
    word0 = 5485296u;
    value7 = load<F32>(frame, 104);
    real1 = value7;
    real2 = value10;
    value5 = value12 * value11;
    value5 = value5 + value5;
    real3 = value5;
    if (__builtin_fabsf(real3) < 2147483648.0f) {
        word3 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done5;
    }
    word3 = 2147483648u;
done5:;
    value5 = real2 + (F32(S32((word3 << 1))));
    value4 = __builtin_wasm_max_f32((U32(value4 < value5) ? value5 : value4), 0.0f);
    store<F32>(word0, 0, (U32(value4 < value7) ? real1 : value4));
    value7 = load<F32>(frame, 96);
    store<F32>(5485288u, 0, (U32(value4 < value7) ? value7 : value4));
    value7 = load<F32>(frame, 88);
    store<F32>(5485280u, 0, (U32(value4 < value7) ? value7 : value4));
    arg2 = U32(load<U8>(5485464u, 0));
    store<U64>(5485312u, 0, load<U64>(value3, 0));
    store<U64>(5485304u, 0, load<U64>(frame, 56));
    store<F32>(5485340u, 0, value9);
    store<F32>(5485336u, 0, value8);
    store<F32>(5485332u, 0, value9);
    store<F32>(5485328u, 0, value8);
    store<F32>(5485324u, 0, value9);
    store<F32>(5485320u, 0, value8);
    store<U64>(5485352u, 0, load<U64>(frame, 48));
    store<U64>(5485344u, 0, load<U64>(frame, 40));
    store<F32>(5485380u, 0, value6);
    store<F32>(5485376u, 0, value5);
    store<F32>(5485372u, 0, value6);
    store<F32>(5485368u, 0, value5);
    store<F32>(5485364u, 0, value6);
    store<F32>(5485360u, 0, value5);
    store<U64>(5485392u, 0, load<U64>(frame, 32));
    store<U64>(5485384u, 0, load<U64>(frame, 24));
    store<U64>(5485416u, 0, 4692750811720056832ull);
    store<U64>(5485408u, 0, 4692750811720056832ull);
    store<U64>(5485400u, 0, 4692750811720056832ull);
    store<U64>(5485432u, 0, load<U64>(frame, 16));
    store<U64>(5485424u, 0, load<U64>(frame, 8));
    if (arg2) goto done2;
    store<U8>(5485464u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5485296u, 0));
    store<U64>(arg1, 8, load<U64>(5485288u, 0));
    store<U64>(arg1, 0, load<U64>(5485280u, 0));
    clientmem::popframe(frame, 112);
}

// 原函式 1179
void recordwriters1179(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 maximum3;
    F32 maximum4;
    F32 maximum6;
    F32 value15 = 0, value16 = 0, value18 = 0, value20 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum5;
    F32 real0, real1, real2;
    U32 value21 = 0, word0, word2;
    value21 = arg2 + 2936u;
    if (load<U8>(arg2, 3320)) goto done2;
    value9 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 8);
    value14 = paths389((arg2 + 4u));
    value12 = load<F32>(arg2, 44);
    value10 = load<F32>(arg2, 48);
    real0 = paths389((arg2 + 720u));
    value11 = load<F32>(arg2, 764);
    real0 = paths389((arg2 + 1440u));
    value15 = load<F32>(arg2, 1484);
    real0 = paths389((arg2 + 2160u));
    value16 = load<F32>(arg2, 2204);
    real0 = paths389((arg2 + 2880u));
    value6 = __builtin_wasm_max_f32((value4 + -12.0f), 0.0f);
    value8 = value6 + 12.0f;
    store<F32>(arg2, 3312, value8);
    value7 = __builtin_wasm_max_f32((value3 + -12.0f), 0.0f);
    value6 = (U32(value6 > value7) ? value6 : value7) + 12.0f;
    store<F32>(arg2, 3304, value6);
    value7 = value7 + 12.0f;
    store<F32>(arg2, 3296, value7);
    store<F32>(arg2, 3288, value4);
    store<F32>(arg2, 3280, value3);
    store<U64>(arg2, 3272, 4629700416936869888ull);
    store<U64>(arg2, 3264, 4629700416936869888ull);
    store<U64>(arg2, 3256, 4629700416936869888ull);
    store<F32>(arg2, 3248, value4);
    store<F32>(arg2, 3240, value3);
    store<F32>(arg2, 3232, value8);
    store<F32>(arg2, 3224, value6);
    store<F32>(arg2, 3216, value7);
    store<F32>(arg2, 3208, value4);
    store<F32>(arg2, 3200, value3);
    store<U64>(arg2, 3192, 4629700416936869888ull);
    store<U64>(arg2, 3184, 4629700416936869888ull);
    store<U64>(arg2, 3176, 4629700416936869888ull);
    store<F32>(arg2, 3168, value4);
    store<F32>(arg2, 3160, value3);
    store<F32>(arg2, 3152, value8);
    store<F32>(arg2, 3144, value6);
    store<F32>(arg2, 3136, value7);
    store<F32>(arg2, 3128, value4);
    store<F32>(arg2, 3120, value3);
    store<U64>(arg2, 3112, 4629700416936869888ull);
    store<U64>(arg2, 3104, 4629700416936869888ull);
    store<U64>(arg2, 3096, 4629700416936869888ull);
    store<F32>(arg2, 3088, value4);
    store<F32>(arg2, 3080, value3);
    value11 = (F32((F64(value11) * 1.4))) + 6.0f;
    store<F32>(arg2, 3076, value11);
    store<F32>(arg2, 3072, value8);
    store<F32>(arg2, 3068, value11);
    store<F32>(arg2, 3064, value6);
    store<F32>(arg2, 3060, value11);
    store<F32>(arg2, 3056, value7);
    value13 = F32((F64(value10) * 1.4));
    maximum = __builtin_wasm_max_f32((value5 - value13), 0.0f);
    value18 = __builtin_wasm_max_f32((maximum + -10.0f), 0.0f);
    store<F32>(arg2, 3052, value18);
    store<F32>(arg2, 3048, value4);
    maximum2 = __builtin_wasm_max_f32((value9 - value13), 0.0f);
    value20 = __builtin_wasm_max_f32((maximum2 + -10.0f), 0.0f);
    store<F32>(arg2, 3044, value20);
    store<F32>(arg2, 3040, value3);
    store<U64>(arg2, 3032, 4692750811720056832ull);
    store<U64>(arg2, 3024, 4692750811720056832ull);
    store<U64>(arg2, 3016, 4692750811720056832ull);
    store<F32>(arg2, 3012, maximum);
    store<F32>(arg2, 3008, value4);
    store<F32>(arg2, 3004, maximum2);
    store<F32>(arg2, 3000, value3);
    store<F32>(arg2, 2996, value13);
    store<F32>(arg2, 2992, value4);
    store<F32>(arg2, 2988, value13);
    store<F32>(arg2, 2980, value13);
    store<F32>(arg2, 2976, value3);
    store<F32>(arg2, 2972, value5);
    store<F32>(arg2, 2968, value4);
    store<F32>(arg2, 2964, value9);
    store<F32>(arg2, 2960, value3);
    value9 = (F32((F64(value15) * 1.4))) + 6.0f;
    store<F32>(arg2, 3156, value9);
    store<F32>(arg2, 3148, value9);
    store<F32>(arg2, 3140, value9);
    word0 = arg2;
    real1 = value14;
    value5 = value10 * value12;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value5 = real1 + (F32(S32((word2 << 1))));
    value14 = U32(value3 < value5) ? value5 : value3;
    store<F32>(word0, 2984, value14);
    maximum3 = __builtin_wasm_max_f32((value18 - value11), 0.0f);
    store<F32>(arg2, 3092, maximum3);
    maximum4 = __builtin_wasm_max_f32((value20 - value11), 0.0f);
    store<F32>(arg2, 3084, maximum4);
    value5 = (F32((F64(value16) * 1.4))) + 6.0f;
    store<F32>(arg2, 3236, value5);
    store<F32>(arg2, 3228, value5);
    store<F32>(arg2, 3220, value5);
    maximum5 = __builtin_wasm_max_f32((maximum3 + -3.0f), 0.0f);
    store<F32>(arg2, 3132, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 + -3.0f), 0.0f);
    store<F32>(arg2, 3124, maximum6);
    value10 = (F32((F64(load<F32>(arg2, 2924)) * 1.4))) + 6.0f;
    store<F32>(arg2, 3316, value10);
    store<F32>(arg2, 3308, value10);
    store<F32>(arg2, 3300, value10);
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value4 = __builtin_wasm_max_f32((U32(value4 < value8) ? value8 : value4), 0.0f);
    value4 = __builtin_wasm_max_f32((U32(value4 < value8) ? value8 : value4), 0.0f);
    value4 = __builtin_wasm_max_f32((U32(value4 < value8) ? value8 : value4), 0.0f);
    store<F32>(arg2, 2952, (U32(value4 < value8) ? value8 : value4));
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value7) ? value7 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value7) ? value7 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value7) ? value7 : value3), 0.0f);
    store<F32>(arg2, 2936, (U32(value3 < value7) ? value7 : value3));
    value4 = __builtin_wasm_max_f32((maximum5 - value9), 0.0f);
    store<F32>(arg2, 3172, value4);
    value8 = __builtin_wasm_max_f32((maximum6 - value9), 0.0f);
    store<F32>(arg2, 3164, value8);
    value3 = value10 + ((value5 + ((value9 + ((((value13 + 0.0f) + 10.0f) + value11) + 3.0f)) + 3.0f)) + 3.0f);
    store<F32>(arg2, 2956, value3);
    store<F32>(arg2, 2948, value3);
    store<F32>(arg2, 2940, value3);
    value3 = __builtin_wasm_max_f32((value4 + -3.0f), 0.0f);
    store<F32>(arg2, 3212, value3);
    value4 = __builtin_wasm_max_f32((value8 + -3.0f), 0.0f);
    store<F32>(arg2, 3204, value4);
    value3 = __builtin_wasm_max_f32((value3 - value5), 0.0f);
    store<F32>(arg2, 3252, value3);
    value4 = __builtin_wasm_max_f32((value4 - value5), 0.0f);
    store<F32>(arg2, 3244, value4);
    store<F32>(arg2, 3292, (__builtin_wasm_max_f32((value3 + -3.0f), 0.0f)));
    store<F32>(arg2, 3284, (__builtin_wasm_max_f32((value4 + -3.0f), 0.0f)));
    value3 = U32(value14 > 0.0f) ? value14 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value6) ? value6 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value6) ? value6 : value3), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value6) ? value6 : value3), 0.0f);
    store<F32>(arg2, 2944, (U32(value3 < value6) ? value6 : value3));
    if (load<U8>(arg2, 3320)) goto done2;
    store<U8>(arg2, 3320, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value21, 0));
    store<U64>(arg1, 16, load<U64>(value21, 16));
    store<U64>(arg1, 8, load<U64>(value21, 8));
}

// 原函式 1180
void recordwriters1180(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0;
    F64 value5 = 0, value6 = 0;
    F64 minimum;
    F32 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg2, 24);
    value5 = load<F64>(value2, 168);
    value6 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value6 != 1.0) {
        value6 = value5 * value6;
        minimum = __builtin_wasm_min_f64(value6, 1.0);
        value6 = U32(value6 < 0.0) ? 0.0 : minimum;
        store<F64>(value2, 168, value6);
        setopacity(load<U32>(value2, 228), F32(value6));
    }
    value4 = U32(load<U16>(arg1, 0));
    arg1 = load<U8>(arg1, 2);
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 8, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value2, (frame + 4u));
    beginpath(load<U32>(value2, 228));
    value7 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 0);
    applytransform(value2);
    roundedrect(load<U32>(value2, 228), 0.0f, 0.0f, value8, value7, 3.0f, 3.0f, 3.0f, 3.0f);
    fillpath(load<U32>(value2, 228));
    const F64 minimum2 = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum2;
    store<F64>(value2, 168, value5);
    setopacity(load<U32>(value2, 228), F32(value5));
    clientmem::popframe(frame, 16);
}

// 原函式 1190
U32 recordwriters1190(U32 input) {
    U32 value1 = 0, word0, word1, word2;
    word0 = input;
    if (load<U8>(6579920u, 0)) {
        word1 = load<U32>(6579916u, 0);
        goto done2;
    }
    word1 = 6579912u;
    if (load<U8>(6579908u, 0)) {
        word2 = load<U32>(6579904u, 0);
        goto done4;
    }
    store<U32>(6581548u, 0, 0u);
    store<U32>(6581544u, 0, 4610352u);
    store<U32>(6581544u, 0, 4603664u);
    store<U32>(6581544u, 0, 4602184u);
    store<U64>(6581552u, 0, 0ull);
    store<U32>(6581560u, 0, 0u);
    store<U8>(6581688u, 0, 0u);
    if (recordwriters1674() <= 29u) {
        actions630();
        __builtin_trap();
    }
    value1 = recordwriters1673(6581568u, 30u);
    store<U32>(6581552u, 0, value1);
    store<U32>(6581556u, 0, value1);
    store<U32>(6581560u, 0, (value1 + 120u));
    recordwriters1675(6581552u, 30u);
    strings858(6581696u, 418148u);
    store<U32>(6581556u, 0, load<U32>(6581552u, 0));
    store<U32>(6581220u, 0, 0u);
    store<U32>(6581216u, 0, 4610352u);
    store<U32>(6581216u, 0, 4603664u);
    store<U32>(6581216u, 0, 4604772u);
    indirect527(6581544u, 6581216u, recordwriters525(6579732u));
    store<U32>(6581228u, 0, 0u);
    store<U32>(6581224u, 0, 4610352u);
    store<U32>(6581224u, 0, 4603664u);
    store<U32>(6581224u, 0, 4604804u);
    indirect527(6581544u, 6581224u, recordwriters525(6579740u));
    store<U32>(6581236u, 0, 0u);
    store<U32>(6581232u, 0, 4610352u);
    store<U32>(6581232u, 0, 4603664u);
    store<U8>(6581244u, 0, 0u);
    store<U32>(6581240u, 0, 0u);
    store<U32>(6581232u, 0, 4602204u);
    store<U32>(6581240u, 0, 4602256u);
    indirect527(6581544u, 6581232u, recordwriters525(6579936u));
    store<U32>(6581252u, 0, 0u);
    store<U32>(6581248u, 0, 4610352u);
    store<U32>(6581248u, 0, 4603664u);
    store<U32>(6581248u, 0, 4603720u);
    indirect527(6581544u, 6581248u, recordwriters525(6579928u));
    store<U32>(6581260u, 0, 0u);
    store<U32>(6581256u, 0, 4610352u);
    store<U32>(6581256u, 0, 4603664u);
    store<U32>(6581256u, 0, 4603868u);
    indirect527(6581544u, 6581256u, recordwriters525(6579944u));
    store<U32>(6581268u, 0, 0u);
    store<U32>(6581264u, 0, 4610352u);
    store<U32>(6581264u, 0, 4603664u);
    store<U32>(6581264u, 0, 4603288u);
    store<U32>(6581272u, 0, owners505());
    indirect527(6581544u, 6581264u, recordwriters525(6579952u));
    store<U32>(6581284u, 0, 0u);
    store<U32>(6581280u, 0, 4610352u);
    store<U32>(6581280u, 0, 4603664u);
    store<U32>(6581280u, 0, 4604016u);
    indirect527(6581544u, 6581280u, recordwriters525(6579960u));
    store<U32>(6581292u, 0, 0u);
    store<U32>(6581288u, 0, 4610352u);
    store<U32>(6581288u, 0, 4603664u);
    store<U32>(6581288u, 0, 4604248u);
    indirect527(6581544u, 6581288u, recordwriters525(6579976u));
    store<U32>(6581300u, 0, 0u);
    store<U32>(6581296u, 0, 4610352u);
    store<U32>(6581296u, 0, 4603664u);
    store<U32>(6581296u, 0, 4604132u);
    indirect527(6581544u, 6581296u, recordwriters525(6579968u));
    store<U32>(6581308u, 0, 0u);
    store<U32>(6581304u, 0, 4610352u);
    store<U32>(6581304u, 0, 4603664u);
    store<U32>(6581304u, 0, 4604364u);
    indirect527(6581544u, 6581304u, recordwriters525(6579984u));
    store<U32>(6581316u, 0, 0u);
    store<U32>(6581312u, 0, 4610352u);
    store<U32>(6581312u, 0, 4603664u);
    store<U16>(6581320u, 0, 11310u);
    store<U32>(6581312u, 0, 4603336u);
    word2 = zerothreewords(6581324u);
    indirect527(6581544u, 6581312u, recordwriters525(6579992u));
    store<U32>(6581340u, 0, 0u);
    store<U32>(6581336u, 0, 4610352u);
    store<U32>(6581336u, 0, 4603664u);
    store<U64>(6581344u, 0, 188978561070ull);
    store<U32>(6581336u, 0, 4603376u);
    word2 = zerothreewords(6581352u);
    indirect527(6581544u, 6581336u, recordwriters525(6580000u));
    store<U32>(6581372u, 0, 0u);
    store<U32>(6581368u, 0, 4610352u);
    store<U32>(6581368u, 0, 4603664u);
    store<U32>(6581368u, 0, 4604836u);
    indirect527(6581544u, 6581368u, recordwriters525(6579748u));
    store<U32>(6581380u, 0, 0u);
    store<U32>(6581376u, 0, 4610352u);
    store<U32>(6581376u, 0, 4603664u);
    store<U32>(6581376u, 0, 4605080u);
    indirect527(6581544u, 6581376u, recordwriters525(6579756u));
    store<U32>(6581388u, 0, 0u);
    store<U32>(6581384u, 0, 4610352u);
    store<U32>(6581384u, 0, 4603664u);
    store<U32>(6581384u, 0, 4605292u);
    indirect527(6581544u, 6581384u, recordwriters525(6579764u));
    store<U32>(6581396u, 0, 0u);
    store<U32>(6581392u, 0, 4610352u);
    store<U32>(6581392u, 0, 4603664u);
    store<U32>(6581392u, 0, 4605524u);
    indirect527(6581544u, 6581392u, recordwriters525(6579772u));
    store<U32>(6581404u, 0, 0u);
    store<U32>(6581400u, 0, 4610352u);
    store<U32>(6581400u, 0, 4603664u);
    store<U32>(6581400u, 0, 4606508u);
    indirect527(6581544u, 6581400u, recordwriters525(6579812u));
    store<U32>(6581412u, 0, 0u);
    store<U32>(6581408u, 0, 4610352u);
    store<U32>(6581408u, 0, 4603664u);
    store<U32>(6581408u, 0, 4606656u);
    indirect527(6581544u, 6581408u, recordwriters525(6579820u));
    store<U32>(6581420u, 0, 0u);
    store<U32>(6581416u, 0, 4610352u);
    store<U32>(6581416u, 0, 4603664u);
    store<U32>(6581416u, 0, 4606772u);
    indirect527(6581544u, 6581416u, recordwriters525(6579828u));
    store<U32>(6581428u, 0, 0u);
    store<U32>(6581424u, 0, 4610352u);
    store<U32>(6581424u, 0, 4603664u);
    store<U32>(6581424u, 0, 4606888u);
    indirect527(6581544u, 6581424u, recordwriters525(6579836u));
    store<U32>(6581436u, 0, 0u);
    store<U32>(6581432u, 0, 4610352u);
    store<U32>(6581432u, 0, 4603664u);
    store<U32>(6581432u, 0, 4607004u);
    indirect527(6581544u, 6581432u, recordwriters525(6579844u));
    store<U32>(6581444u, 0, 0u);
    store<U32>(6581440u, 0, 4610352u);
    store<U32>(6581440u, 0, 4603664u);
    store<U32>(6581440u, 0, 4607168u);
    indirect527(6581544u, 6581440u, recordwriters525(6579852u));
    store<U32>(6581452u, 0, 0u);
    store<U32>(6581448u, 0, 4610352u);
    store<U32>(6581448u, 0, 4603664u);
    store<U32>(6581448u, 0, 4607332u);
    indirect527(6581544u, 6581448u, recordwriters525(6579860u));
    store<U32>(6581460u, 0, 0u);
    store<U32>(6581456u, 0, 4610352u);
    store<U32>(6581456u, 0, 4603664u);
    store<U32>(6581456u, 0, 4607496u);
    indirect527(6581544u, 6581456u, recordwriters525(6579868u));
    store<U32>(6581468u, 0, 0u);
    store<U32>(6581464u, 0, 4610352u);
    store<U32>(6581464u, 0, 4603664u);
    store<U32>(6581472u, 0, 4608752u);
    store<U32>(6581472u, 0, 4605772u);
    store<U32>(6581464u, 0, 4605724u);
    indirect527(6581544u, 6581464u, recordwriters525(6579780u));
    store<U32>(6581484u, 0, 0u);
    store<U32>(6581480u, 0, 4610352u);
    store<U32>(6581480u, 0, 4603664u);
    store<U32>(6581488u, 0, 4608788u);
    store<U32>(6581488u, 0, 4606036u);
    store<U32>(6581480u, 0, 4605988u);
    indirect527(6581544u, 6581480u, recordwriters525(6579788u));
    store<U32>(6581500u, 0, 0u);
    store<U32>(6581496u, 0, 4610352u);
    store<U32>(6581496u, 0, 4603664u);
    recordwriters1671(6581504u);
    store<U32>(6581496u, 0, 4606224u);
    indirect527(6581544u, 6581496u, recordwriters525(6579796u));
    store<U32>(6581516u, 0, 0u);
    store<U32>(6581512u, 0, 4610352u);
    store<U32>(6581512u, 0, 4603664u);
    recordwriters1671(6581520u);
    store<U32>(6581512u, 0, 4606380u);
    indirect527(6581544u, 6581512u, recordwriters525(6579804u));
    store<U32>(6581532u, 0, 0u);
    store<U32>(6581528u, 0, 4610352u);
    store<U32>(6581528u, 0, 4603664u);
    store<U32>(6581528u, 0, 4607660u);
    indirect527(6581544u, 6581528u, recordwriters525(6579876u));
    store<U32>(6581540u, 0, 0u);
    store<U32>(6581536u, 0, 4610352u);
    store<U32>(6581536u, 0, 4603664u);
    store<U32>(6581536u, 0, 4607780u);
    indirect527(6581544u, 6581536u, recordwriters525(6579884u));
    store<U32>(6579900u, 0, 6581544u);
    store<U8>(6579908u, 0, 1u);
    store<U32>(6579904u, 0, 6579900u);
    word2 = 6579900u;
done4:;
    value1 = load<U32>(word2, 0);
    store<U32>(word1, 0, value1);
    store<U32>(value1, 4, (load<U32>(value1, 4) + 1u));
    store<U8>(6579920u, 0, 1u);
    store<U32>(6579916u, 0, 6579912u);
    word1 = 6579912u;
done2:;
    value1 = load<U32>(word1, 0);
    store<U32>(word0, 0, value1);
    store<U32>(value1, 4, (load<U32>(value1, 4) + 1u));
    return input;
}

// 原函式 1192
void recordwriters1192(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, real1, real0;
    U32 value6 = 0, value7 = 0, word0, word1;
    value6 = load<U32>(arg1, 0);
    word0 = value6;
    value6 = load<U32>(value6, 0) + 1u;
    store<U32>(word0, 0, value6);
    value6 = load<U32>(arg1, 4) + (value6 * 40u);
    value7 = load<U32>(arg1, 8);
    store<U64>(value6, 32, load<U64>(value7, 8));
    store<U64>(value6, 24, load<U64>(value7, 0));
    word1 = load<U32>(arg1, 8);
    owners789(arg2, load<F32>(word1, 0));
    value6 = load<U32>(arg2, 20);
    if (value6) {
        arg2 = load<U32>(arg2, 28);
        value7 = arg2 + (value6 * 48u);
        do {
            real0 = paths389(arg2);
            value5 = load<F32>(arg2, 44);
            value4 = value5 * load<F32>(arg2, 40);
            value4 = value4 + value4;
            real1 = value4;
            if (__builtin_fabsf(real1) < 2147483648.0f) {
                word1 = __builtin_wasm_trunc_s_i32_f32(value4);
                goto done4;
            }
            word1 = 2147483648u;
        done4:;
            value4 = real0 + (F32(S32((word1 << 1))));
            value2 = U32(value2 < value4) ? value4 : value2;
            value3 = value3 + (F32((F64(value5) * 1.4)));
            arg2 = arg2 + 48u;
            word0 = arg2;
        } while (word0 != value7);
    }
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<F32>(arg2, 60, value3);
    store<F32>(arg2, 56, value2);
    store<F32>(arg2, 52, value3);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 44, value3);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(arg1, 12);
    store<F32>(arg2, 4, (value3 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value3 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value3 + load<F32>(arg2, 12)));
    value4 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value4) ? value2 : value4));
    value4 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value4) ? value2 : value4));
    value4 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value4) ? value2 : value4));
    arg1 = load<U32>(arg1, 8);
    real1 = load<F32>(arg1, 4) - value3;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value3;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 1193
void recordwriters1193(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, real0;
    frame = clientmem::pushframe(112);
    value6 = load<U32>(arg1, 8);
    value3 = load<U32>(arg1, 0);
    value4 = load<U32>(value3, 0) + 1u;
    store<U32>(value3, 0, value4);
    value7 = load<U32>(arg1, 4);
    value5 = value7 + (value4 * 40u);
    value3 = value5;
    word0 = value3;
    switch ((load<U32>(value6, 3268) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>(value3, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value8 = load<F32>(value3, 40);
    real0 = real0 - (value8 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value8 = load<F32>(value3, 40);
    real0 = real0 - value8;
done2:;
    value14 = real0;
    value3 = load<U32>(arg1, 16);
    store<U32>(frame, 40, load<U32>(value3, 40));
    store<U64>(frame, 32, load<U64>(value3, 32));
    store<U64>(frame, 24, load<U64>(value3, 24));
    store<U64>(frame, 16, load<U64>(value3, 16));
    store<U64>(frame, 8, load<U64>(value3, 8));
    store<U64>(frame, 0, load<U64>(value3, 0));
    value15 = load<F32>(value3, 48);
    value10 = load<F32>(value3, 44);
    value6 = load<U32>(value3, 60);
    store<U64>(frame, 8, load<U64>(value5, 32));
    store<U64>(frame, 0, load<U64>(value5, 24));
    value7 = value7 + (value4 * 40u);
    value11 = load<F32>((value7 + 44u), 0u);
    value12 = load<F32>(value5, 24);
    value4 = load<U32>(arg1, 20);
    value13 = load<F32>(value4, 0);
    value9 = load<F32>(value5, 28);
    store<U32>(frame, 88, load<U32>(frame, 40));
    store<U64>(frame, 80, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 24));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    store<U64>(frame, 56, load<U64>(frame, 8));
    store<U32>(frame, 108, value6);
    value10 = value14 + value10;
    store<F32>(frame, 92, value10);
    store<U64>(frame, 48, load<U64>(frame, 0));
    value16 = U32(value9 > value11) ? value11 : value9;
    store<F32>(frame, 104, value16);
    value9 = value15 + value13;
    store<F32>(frame, 96, value9);
    value8 = U32(value8 < value12) ? value8 : value12;
    store<F32>(frame, 100, value8);
    value12 = load<F32>(frame, 76);
    real0 = value12;
    if (real0 > (value10 + value8)) goto done6;
    if ((value12 + load<F32>(frame, 84)) < value10) goto done6;
    value8 = load<F32>(frame, 80);
    real0 = value8;
    if (real0 > (value9 + value16)) goto done6;
    if ((value8 + load<F32>(frame, 88)) < value9) goto done6;
    value3 = load<U32>(value3, 24);
    store<U8>(value3, 48, 1u);
    value10 = load<F32>(value3, 16);
    value8 = load<F32>(value3, 0);
    value11 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value10 + ((value8 * value14) + (value13 * value11))));
    value15 = load<F32>(value3, 20);
    value16 = value15 * 0.0f;
    value12 = load<F32>(value3, 4);
    value9 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value16 + ((value12 * 0.0f) + value9)));
    value10 = value10 * 0.0f;
    store<F32>(value3, 8, (value10 + (value11 + (value8 * 0.0f))));
    store<F32>(value3, 0, (value10 + (value8 + (value11 * 0.0f))));
    store<F32>(value3, 20, (value15 + ((value12 * value14) + (value13 * value9))));
    store<F32>(value3, 4, (value16 + (value12 + (value9 * 0.0f))));
    recordwriters848(arg2, (frame + 48u));
    word0 = load<U32>(arg1, 20);
    value13 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value10 = -value14;
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value8 * value10) - (value13 * value14))));
    value15 = load<F32>(arg2, 20);
    value16 = value15 * 0.0f;
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value16 + ((value11 * 0.0f) + value12)));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + (value14 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value8 + (value14 * 0.0f))));
    store<F32>(arg2, 20, (value15 + ((value11 * value10) - (value12 * value13))));
    store<F32>(arg2, 4, (value16 + (value11 + (value12 * 0.0f))));
    value11 = load<F32>(value7, 44);
    value4 = load<U32>(arg1, 20);
    value13 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value11 + value13));
    clientmem::popframe(frame, 112);
}

// 原函式 1196
U32 recordwriters1196(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    value1 = load<U32>(input, 4) + 1u;
    store<U32>(input, 4, value1);
    if (value1 > 84u) goto done2;
    do {
        value3 = load<U32>(input, 0);
        if (!load<U8>(5582816u, 0)) {
            store<U8>(5582800u, 0, 1u);
            store<U32>(5582804u, 0, 5989544u);
            value1 = load<U32>(5989552u, 0);
            store<U32>(5582808u, 0, value1);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5582812u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5582804u);
            }
            if (value1) {
                store<U32>(value1, 8, 5582804u);
            }
            store<U32>(5989552u, 0, 5582804u);
            store<U8>(5582816u, 0, 1u);
        }
        if (!load<U8>(5582903u, 0)) {
            store<U8>(5582817u, 0, 0u);
            store<U8>(5582903u, 0, 1u);
        }
        if (load<U8>(5582800u, 0)) {
            value1 = 0u;
            store<U8>(5582800u, 0, 0u);
            value2 = 1u;
            do {
                store<U8>((value1 + 5582818u), 0u, value2);
                store<U8>((value1 + 5582819u), 0u, (value2 + 1u));
                store<U8>((value1 + 5582820u), 0u, (value2 + 2u));
                store<U8>((value1 + 5582821u), 0u, (value2 + 3u));
                store<U8>((value1 + 5582822u), 0u, (value2 + 4u));
                store<U8>((value1 + 5582823u), 0u, (value2 + 5u));
                store<U8>((value1 + 5582824u), 0u, (value2 + 6u));
                value2 = value2 + 7u;
                value1 = value1 + 7u;
                word0 = value1;
            } while (word0 != 84u);
            store<U8>(5582817u, 0, 84u);
            recordwriters1035(5582818u, 5582902u, 12u);
        }
        value1 = load<U32>(input, 4);
        value2 = load<U8>((value1 + 5582817u), 0u);
        if (value2) {
            if (load<U8>(((value2 + value3) + 4872u), 0u)) goto done2;
        }
        ++value1;
        store<U32>(input, 4, value1);
    } while (value1 < 85u);
done2:;
    return input;
}

// 原函式 1197
void recordwriters1197(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real0, real1;
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(arg1, 4) + (value2 * 40u);
    value3 = load<U32>(arg1, 8);
    store<U64>(value2, 32, load<U64>(value3, 8));
    store<U64>(value2, 24, load<U64>(value3, 0));
    if (load<U8>(arg2, 6032)) {
        value4 = load<F32>(arg2, 5944);
        value9 = load<F32>(arg2, 5940);
        value5 = load<F32>(arg2, 5936);
        value6 = load<F32>(arg2, 5932);
        value7 = load<F32>(arg2, 5928);
        real0 = load<F32>(arg2, 5948);
        goto done2;
    }
    value2 = load<U32>(arg1, 8);
    value8 = load<F32>(value2, 0);
    value4 = load<F32>(value2, 8);
    value5 = load<F32>(value2, 4);
    value6 = load<F32>(value2, 12);
    store<U8>(arg2, 6032, 1u);
    store<U64>(arg2, 6024, 4836866000929161216ull);
    store<U64>(arg2, 6016, 4836866000929161216ull);
    store<U64>(arg2, 6008, 4836866000929161216ull);
    store<F32>(arg2, 6004, value6);
    store<F32>(arg2, 5996, value5);
    store<U64>(arg2, 5984, 4836866000929161216ull);
    store<U64>(arg2, 5976, 4836866000929161216ull);
    store<U64>(arg2, 5968, 4836866000929161216ull);
    store<F32>(arg2, 5964, value6);
    store<F32>(arg2, 5960, value4);
    store<F32>(arg2, 5956, value5);
    store<F32>(arg2, 5952, value8);
    store<U64>(arg2, 5944, 4836866000937549824ull);
    store<U64>(arg2, 5936, 4836866000937549824ull);
    store<U64>(arg2, 5928, 4836866000937549824ull);
    store<F32>(arg2, 6000, (__builtin_wasm_max_f32((value4 + -280.0f), 0.0f)));
    store<F32>(arg2, 5992, (__builtin_wasm_max_f32((value8 + -280.0f), 0.0f)));
    value4 = 560.0f;
    value9 = 160.0f;
    value5 = 560.0f;
    value6 = 160.0f;
    value7 = 560.0f;
    real0 = 1.6e+02f;
done2:;
    value8 = real0;
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<F32>(arg2, 60, value8);
    store<F32>(arg2, 56, value4);
    store<F32>(arg2, 52, value9);
    store<F32>(arg2, 48, value5);
    store<F32>(arg2, 44, value6);
    store<F32>(arg2, 40, value7);
    arg2 = load<U32>(arg1, 12);
    store<F32>(arg2, 4, (value6 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value8 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value9 + load<F32>(arg2, 12)));
    value9 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value7 > value9) ? value7 : value9));
    value7 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value4 > value7) ? value4 : value7));
    value4 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value4 < value5) ? value5 : value4));
    arg1 = load<U32>(arg1, 8);
    real1 = load<F32>(arg1, 4) - value6;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value8;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 1199
void recordwriters1199(U32 input) {
    U32 value1 = 0, value2 = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value1 = load<U32>(input, 24);
    store<U64>(value2, 24, (load<U64>((value1 + 16u), 0u)));
    store<U64>(value2, 16, load<U64>(value1, 8));
    store<U64>(value2, 8, load<U64>(value1, 0));
    store<U8>(value1, 48, 1u);
    value3 = load<F32>(value1, 16);
    value4 = load<F32>(value1, 0);
    value5 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value3 + ((value4 * 3.0f) + (value5 * 3.0f))));
    value3 = value3 * 0.0f;
    store<F32>(value1, 8, (value3 + (value5 + (value4 * 0.0f))));
    store<F32>(value1, 0, (value3 + (value4 + (value5 * 0.0f))));
    value3 = load<F32>(value1, 20);
    value6 = value3 * 0.0f;
    value4 = load<F32>(value1, 4);
    value5 = load<F32>(value1, 12);
    store<F32>(value1, 4, (value6 + (value4 + (value5 * 0.0f))));
    store<F32>(value1, 12, (value6 + (value5 + (value4 * 0.0f))));
    store<F32>(value1, 20, (value3 + ((value4 * 3.0f) + (value5 * 3.0f))));
    value4 = load<F32>(input, 4);
    value3 = load<F32>(input, 0);
    input = load<U32>(input, 24);
    store<U64>(value2, 56, (load<U64>((input + 16u), 0u)));
    store<U64>(value2, 48, load<U64>(input, 8));
    store<U64>(value2, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value6 = load<F32>(input, 16);
    value5 = load<F32>(input, 0);
    value4 = __builtin_wasm_max_f32((value4 + -6.0f), 0.0f);
    value3 = __builtin_wasm_max_f32((value3 + -6.0f), 0.0f);
    value4 = (U32(value3 > value4) ? value4 : value3) * 0.5f;
    value3 = load<F32>(input, 8);
    value7 = value6 + ((value5 * value4) + (value3 * value4));
    value8 = value7 * 0.0f;
    value6 = value6 * 0.0f;
    value9 = value6 + (value5 + (value3 * 0.0f));
    value5 = value6 + ((value5 * 0.0f) + value3);
    value3 = value5 * 0.0f;
    store<F32>(input, 0, (value8 + ((value9 * value4) + value3)));
    value6 = value9 * 0.0f;
    store<F32>(input, 8, (value8 + (value6 + (value4 * value5))));
    store<F32>(input, 16, (value7 + (value6 + value3)));
    value6 = load<F32>(input, 20);
    value5 = load<F32>(input, 4);
    value3 = load<F32>(input, 12);
    value7 = value6 + ((value5 * value4) + (value4 * value3));
    value8 = value7 * 0.0f;
    value6 = value6 * 0.0f;
    value9 = value6 + (value5 + (value3 * 0.0f));
    value5 = value6 + ((value5 * 0.0f) + value3);
    value3 = value5 * 0.0f;
    store<F32>(input, 4, (value8 + ((value9 * value4) + value3)));
    value6 = value9 * 0.0f;
    store<F32>(input, 12, (value8 + (value6 + (value4 * value5))));
    store<F32>(input, 20, (value7 + (value6 + value3)));
    store<U8>(value2, 6, 255u);
    store<U8>(value2, 34, 255u);
    store<U16>(value2, 32, 65535u);
    store<U16>(value2, 4, 65535u);
    setfillcolor(input, (value2 + 4u));
    recordwriters986(input, 0u);
    store<U64>(input, 16, load<U64>(value2, 56));
    store<U64>(input, 8, load<U64>(value2, 48));
    store<U64>(input, 0, load<U64>(value2, 40));
    store<U8>(input, 48, 1u);
    store<U64>(value1, 16, load<U64>(value2, 24));
    store<U64>(value1, 8, load<U64>(value2, 16));
    store<U64>(value1, 0, load<U64>(value2, 8));
    store<U8>(value1, 48, 1u);
    clientmem::popframe(value2, 64);
}

// 原函式 1200
void recordwriters1200(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 maximum;
    F32 maximum2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 maximum3;
    F32 value17 = 0, value18 = 0, real0, real1, real2, real3;
    U64 value19 = 0, value20 = 0;
    frame = clientmem::pushframe(128);
    value4 = arg2 + 1720u;
    if (load<U8>(arg2, 1944)) goto done2;
    store<U64>(frame, 96, load<U64>(arg3, 8));
    store<U64>(frame, 88, load<U64>(arg3, 0));
    store<U64>(frame, 80, load<U64>(arg3, 8));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    value5 = paths389(arg2);
    value6 = load<F32>(arg2, 40);
    real1 = load<F32>(frame, 100);
    value7 = load<F32>(arg2, 44);
    value10 = F32((F64(value7) * 1.4));
    maximum = __builtin_wasm_max_f32((real1 - value10), 0.0f);
    store<F32>(frame, 100, maximum);
    arg3 = frame + 64u;
    store<U64>(arg3, 0, load<U64>(frame, 96));
    maximum2 = __builtin_wasm_max_f32((maximum + -20.0f), 0.0f);
    store<F32>(frame, 100, maximum2);
    store<U64>(frame, 48, load<U64>(frame, 96));
    real1 = load<F32>(frame, 92) - value10;
    value9 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 92, value9);
    store<U64>(frame, 56, load<U64>(frame, 88));
    value9 = __builtin_wasm_max_f32((value9 + -20.0f), 0.0f);
    store<F32>(frame, 92, value9);
    store<U64>(frame, 40, load<U64>(frame, 88));
    value14 = paths389((arg2 + 52u));
    value15 = load<F32>(arg2, 92);
    real1 = maximum2;
    value16 = load<F32>(arg2, 96);
    value8 = F32((F64(value16) * 1.4));
    maximum3 = __builtin_wasm_max_f32((real1 - value8), 0.0f);
    store<F32>(frame, 100, maximum3);
    store<U64>(frame, 32, load<U64>(frame, 96));
    store<F32>(frame, 100, (__builtin_wasm_max_f32((maximum3 + -20.0f), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 96));
    value9 = __builtin_wasm_max_f32((value9 - value8), 0.0f);
    store<F32>(frame, 92, value9);
    value19 = load<U64>(frame, 88);
    store<F32>(frame, 92, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<U64>(frame, 24, value19);
    store<U64>(frame, 8, load<U64>(frame, 88));
    recordwriters2163((frame + 104u), (arg2 + 104u), (frame + 88u));
    store<U64>((arg2 + 1936u), 0u, load<U64>(frame, 120));
    store<U64>((arg2 + 1928u), 0u, load<U64>(frame, 112));
    store<U64>(arg2, 1920, load<U64>(frame, 104));
    value9 = load<F32>(frame, 112);
    value11 = load<F32>(frame, 120);
    value12 = load<F32>(frame, 104);
    value17 = load<F32>(frame, 108);
    value18 = load<F32>(frame, 116);
    value13 = (((value10 + 0.0f) + 20.0f) + value8) + 20.0f;
    store<F32>(arg2, 1740, (value13 + load<F32>(frame, 124)));
    real0 = value5;
    value6 = value7 * value6;
    value6 = value6 + value6;
    real1 = value6;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done3;
    }
    word1 = 2147483648u;
done3:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value5 = U32(value6 > 0.0f) ? value6 : 0.0f;
    word0 = arg2;
    real1 = value11;
    real2 = value14;
    value7 = value16 * value15;
    value7 = value7 + value7;
    real3 = value7;
    if (__builtin_fabsf(real3) < 2147483648.0f) {
        word3 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done5;
    }
    word3 = 2147483648u;
done5:;
    value7 = real2 + (F32(S32((word3 << 1))));
    value5 = __builtin_wasm_max_f32((U32(value5 < value7) ? value7 : value5), 0.0f);
    store<F32>(word0, 1736, (U32(value5 < value11) ? real1 : value5));
    store<F32>(arg2, 1732, (value13 + value18));
    store<F32>(arg2, 1728, (U32(value5 < value9) ? value9 : value5));
    store<F32>(arg2, 1724, (value13 + value17));
    store<F32>(arg2, 1720, (U32(value5 < value12) ? value12 : value5));
    value19 = load<U64>(frame, 80);
    value20 = load<U64>(frame, 72);
    store<F32>(arg2, 1780, value10);
    store<F32>(arg2, 1776, value6);
    store<F32>(arg2, 1772, value10);
    store<F32>(arg2, 1768, value6);
    store<F32>(arg2, 1764, value10);
    store<F32>(arg2, 1760, value6);
    store<U64>(arg2, 1744, value20);
    store<U64>((arg2 + 1752u), 0u, value19);
    value19 = load<U64>(arg3, 0);
    value20 = load<U64>(frame, 56);
    store<U64>(arg2, 1816, 4728779608739020800ull);
    store<U64>(arg2, 1808, 4728779608739020800ull);
    store<U64>(arg2, 1800, 4728779608739020800ull);
    store<U64>(arg2, 1784, value20);
    store<U64>((arg2 + 1792u), 0u, value19);
    value19 = load<U64>(frame, 48);
    value20 = load<U64>(frame, 40);
    store<F32>(arg2, 1840, value7);
    store<F32>(arg2, 1844, value8);
    store<F32>(arg2, 1848, value7);
    store<F32>(arg2, 1852, value8);
    store<F32>(arg2, 1856, value7);
    store<F32>(arg2, 1860, value8);
    store<U64>(arg2, 1824, value20);
    store<U64>((arg2 + 1832u), 0u, value19);
    value19 = load<U64>(frame, 32);
    value20 = load<U64>(frame, 24);
    store<U64>(arg2, 1880, 4728779608739020800ull);
    store<U64>(arg2, 1888, 4728779608739020800ull);
    store<U64>(arg2, 1896, 4728779608739020800ull);
    store<U64>((arg2 + 1872u), 0u, value19);
    store<U64>(arg2, 1864, value20);
    store<U64>((arg2 + 1912u), 0u, load<U64>(frame, 16));
    store<U64>(arg2, 1904, load<U64>(frame, 8));
    if (load<U8>(arg2, 1944)) goto done2;
    store<U8>(arg2, 1944, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 128);
}

// 原函式 1201
void recordwriters1201(U32 arg1, U32 arg2) {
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
    store<U64>(value2, 56, 4759178907331854336ull);
    store<U64>(value2, 48, 4759178907331854336ull);
    store<U64>(value2, 40, 4759178907331854336ull);
    value2 = load<U32>(value3, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 35.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 35.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 35.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 35.0f));
    value2 = load<U32>(value3, 8);
    real1 = load<F32>(value2, 0) + -35.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -35.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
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
    store<F32>(arg1, 0, (value6 + load<F32>(arg1, 0)));
    store<F32>(arg1, 16, (value6 + load<F32>(arg1, 16)));
    store<F32>(arg1, 8, (value6 + load<F32>(arg1, 8)));
    value5 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value5 < value7) ? value7 : value5));
    arg1 = load<U32>(value2, 8);
    real1 = load<F32>(arg1, 0) - value6;
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8) - value6;
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 1208
void recordwriters1208(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(1280);
    store<U32>(frame, 8, 443412u);
    store<U32>(frame, 0, 1677721600u);
    owners424((frame + 12u));
    store<U32>(frame, 447, 0u);
    store<U32>(frame, 444, 0u);
    store<U32>(frame, 632, 0u);
    store<U32>(frame, 584, 0u);
    store<U64>(frame, 576, 0ull);
    store<U32>(frame, 528, 0u);
    store<U64>(frame, 520, 0ull);
    store<U32>(frame, 472, 0u);
    store<U64>(frame, 464, 0ull);
    store<U32>(frame, 456, 4294967295u);
    store<U8>(frame, 453, 0u);
    store<U16>(frame, 451, 257u);
    store<U16>(frame, 636, 0u);
    store<U32>(frame, 8, 4428360u);
    store<U8>(frame, 644, U32(load<U8>(frame, 4)));
    store<U32>(frame, 640, load<U32>(frame, 0));
    value3 = frame + 8u;
    value2 = recordwriters367((frame + 648u), value3);
    store<U32>(value2, 0, 4428360u);
    value4 = frame + 1276u;
    store<U16>(value4, 0, U32(load<U16>(frame, 636)));
    store<U8>(input, 4, U32(load<U8>(frame, 644)));
    store<U32>(input, 0, load<U32>(frame, 640));
    store<U32>((recordwriters367((input + 8u), value2)), 0u, 4428360u);
    store<U16>(input, 636, U32(load<U16>(value4, 0)));
    word0 = owners370(value2);
    word0 = owners370(value3);
    clientmem::popframe(frame, 1280);
}

// 原函式 1211
void recordwriters1211(U32 input) {
    U32 value1 = 0, word0;
    value1 = input + 104u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1544u));
    word0 = owners370((input + 888u));
    word0 = owners370(value1);
}

// 原函式 1212
void recordwriters1212(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 maximum;
    F32 maximum2;
    F32 value15 = 0, value16 = 0, real1, real2;
    U32 frame = 0, value18 = 0, word0, word2;
    frame = clientmem::pushframe(48);
    value18 = arg2 + 1048u;
    if (load<U8>(arg2, 1152)) goto done2;
    value9 = load<F32>(arg3, 4);
    value10 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 8);
    value11 = paths389((arg2 + 4u));
    value12 = load<F32>(arg2, 44);
    value5 = load<F32>(arg2, 48);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value4 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value3 + -40.0f), 0.0f)));
    value6 = F32((F64(value5) * 1.4));
    maximum = __builtin_wasm_max_f32((value10 - value6), 0.0f);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((maximum + -20.0f), 0.0f)));
    maximum2 = __builtin_wasm_max_f32((value9 - value6), 0.0f);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((maximum2 + -20.0f), 0.0f)));
    recordwriters2054((frame + 24u), (arg2 + 72u), (frame + 8u));
    value8 = load<F32>(frame, 28);
    value7 = load<F32>(frame, 36);
    value15 = load<F32>(frame, 44) + 20.0f;
    store<F32>(arg2, 1148, value15);
    store<F32>(arg2, 1144, value4);
    value16 = value7 + 20.0f;
    store<F32>(arg2, 1140, value16);
    value7 = U32(value3 < value4) ? value4 : value3;
    store<F32>(arg2, 1136, value7);
    value8 = value8 + 20.0f;
    store<F32>(arg2, 1132, value8);
    store<F32>(arg2, 1128, value3);
    store<F32>(arg2, 1124, maximum);
    store<F32>(arg2, 1120, value4);
    store<F32>(arg2, 1116, maximum2);
    store<F32>(arg2, 1112, value3);
    store<F32>(arg2, 1108, value6);
    store<F32>(arg2, 1104, value4);
    store<F32>(arg2, 1100, value6);
    word0 = arg2;
    real1 = value11;
    value5 = value5 * value12;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value5 = real1 + (F32(S32((word2 << 1))));
    value5 = U32(value3 < value5) ? value5 : value3;
    store<F32>(word0, 1096, value5);
    store<F32>(arg2, 1092, value6);
    store<F32>(arg2, 1088, value3);
    store<F32>(arg2, 1084, value10);
    store<F32>(arg2, 1080, value4);
    store<F32>(arg2, 1076, value9);
    store<F32>(arg2, 1072, value3);
    value6 = value6 + 0.0f;
    store<F32>(arg2, 1068, (value6 + value15));
    store<F32>(arg2, 1064, (U32(value4 > 0.0f) ? value4 : 0.0f));
    store<F32>(arg2, 1060, (value6 + value16));
    value4 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(arg2, 1056, (U32(value4 < value7) ? value7 : value4));
    store<F32>(arg2, 1052, (value6 + value8));
    store<F32>(arg2, 1048, (U32(value3 > 0.0f) ? value3 : 0.0f));
    if (load<U8>(arg2, 1152)) goto done2;
    store<U8>(arg2, 1152, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value18, 0));
    store<U64>(arg1, 16, load<U64>(value18, 16));
    store<U64>(arg1, 8, load<U64>(value18, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1214
void recordwriters1214(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1;
    U64 value7 = 0;
    frame = clientmem::pushframe(80);
    if (load<U8>(4662952u, 0)) goto done2;
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    value7 = load<U64>(arg2, 0);
    real1 = load<F32>(frame, 52);
    value4 = load<F32>(4662832u, 0);
    store<F32>(frame, 52, (__builtin_wasm_max_f32((real1 - value4), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 48));
    real1 = load<F32>(frame, 44) - value4;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 24, value7);
    store<U64>(frame, 8, load<U64>(frame, 40));
    value5 = load<F32>(4662828u, 0);
    recordwriters1215((frame + 56u), load<U32>(4662836u, 0), (frame + 40u));
    store<U64>(4662944u, 0, load<U64>(frame, 72));
    arg2 = frame + 64u;
    store<U64>(4662936u, 0, load<U64>(arg2, 0));
    store<U64>(4662928u, 0, load<U64>(frame, 56));
    value3 = value4 + 0.0f;
    store<F32>(4662868u, 0, (value3 + load<F32>(frame, 76)));
    store<F32>(4662860u, 0, (value3 + load<F32>(frame, 68)));
    store<F32>(4662852u, 0, (value3 + load<F32>(frame, 60)));
    value6 = load<F32>(frame, 72);
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(4662864u, 0, (U32(value3 < value6) ? value6 : value3));
    value6 = load<F32>(arg2, 0);
    store<F32>(4662856u, 0, (U32(value3 < value6) ? value6 : value3));
    value6 = load<F32>(frame, 56);
    store<F32>(4662848u, 0, (U32(value3 < value6) ? value6 : value3));
    arg2 = U32(load<U8>(4662952u, 0));
    store<U64>(4662880u, 0, load<U64>(frame, 32));
    store<U64>(4662872u, 0, load<U64>(frame, 24));
    store<F32>(4662908u, 0, value4);
    store<F32>(4662904u, 0, value5);
    store<F32>(4662900u, 0, value4);
    store<F32>(4662896u, 0, value5);
    store<F32>(4662892u, 0, value4);
    store<F32>(4662888u, 0, value5);
    store<U64>(4662920u, 0, load<U64>(frame, 16));
    store<U64>(4662912u, 0, load<U64>(frame, 8));
    if (arg2) goto done2;
    store<U8>(4662952u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(4662864u, 0));
    store<U64>(arg1, 8, load<U64>(4662856u, 0));
    store<U64>(arg1, 0, load<U64>(4662848u, 0));
    clientmem::popframe(frame, 80);
}

// 原函式 1215
void recordwriters1215(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    frame = clientmem::pushframe(48);
    value4 = arg2 + 4608u;
    if (load<U8>(arg2, 4672)) goto done2;
    value10 = load<F32>(arg3, 0);
    value11 = load<F32>(arg3, 4);
    value12 = load<F32>(arg3, 8);
    value14 = load<F32>(arg3, 12);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value14 + -40.0f), 0.0f)));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value12 + -40.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value11 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value10 + -40.0f), 0.0f)));
    browserhooks2043((frame + 24u), (arg2 + 8u), (frame + 8u));
    value7 = load<F32>(frame, 24);
    value5 = load<F32>(frame, 28);
    value8 = load<F32>(frame, 32);
    value6 = load<F32>(frame, 36);
    value9 = load<F32>(frame, 40);
    value13 = load<F32>(frame, 44) + 40.0f;
    store<F32>(arg2, 4668, value13);
    value9 = value9 + 40.0f;
    store<F32>(arg2, 4664, value9);
    value6 = value6 + 40.0f;
    store<F32>(arg2, 4660, value6);
    value8 = value8 + 40.0f;
    store<F32>(arg2, 4656, value8);
    value5 = value5 + 40.0f;
    store<F32>(arg2, 4652, value5);
    value7 = value7 + 40.0f;
    store<F32>(arg2, 4648, value7);
    store<F32>(arg2, 4644, value14);
    store<F32>(arg2, 4640, value12);
    store<F32>(arg2, 4636, value11);
    store<F32>(arg2, 4632, value10);
    store<F32>(arg2, 4624, (value9 + 0.0f));
    store<F32>(arg2, 4616, (value8 + 0.0f));
    store<F32>(arg2, 4608, (value7 + 0.0f));
    store<F32>(arg2, 4628, (U32(value13 > 0.0f) ? value13 : 0.0f));
    store<F32>(arg2, 4620, (U32(value6 > 0.0f) ? value6 : 0.0f));
    store<F32>(arg2, 4612, (U32(value5 > 0.0f) ? value5 : 0.0f));
    if (load<U8>(arg2, 4672)) goto done2;
    store<U8>(arg2, 4672, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1217
void recordwriters1217(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0;
    F64 value5 = 0, value6 = 0;
    F64 minimum;
    F32 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg2, 24);
    value5 = load<F64>(value2, 168);
    value6 = F64(U32(load<U8>(arg1, 3))) / 255.0;
    if (value6 != 1.0) {
        value6 = value5 * value6;
        minimum = __builtin_wasm_min_f64(value6, 1.0);
        value6 = U32(value6 < 0.0) ? 0.0 : minimum;
        store<F64>(value2, 168, value6);
        setopacity(load<U32>(value2, 228), F32(value6));
    }
    value4 = U32(load<U16>(arg1, 0));
    arg1 = load<U8>(arg1, 2);
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 8, value4);
    store<U16>(frame, 4, value4);
    setfillcolor(value2, (frame + 4u));
    beginpath(load<U32>(value2, 228));
    value7 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 0);
    applytransform(value2);
    roundedrect(load<U32>(value2, 228), 0.0f, 0.0f, value8, value7, 5.0f, 5.0f, 5.0f, 5.0f);
    fillpath(load<U32>(value2, 228));
    const F64 minimum2 = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum2;
    store<F64>(value2, 168, value5);
    setopacity(load<U32>(value2, 228), F32(value5));
    clientmem::popframe(frame, 16);
}

// 原函式 1218
void recordwriters1218(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, word0, word1;
    F32 value4 = 0, value5 = 0, value6 = 0, real1;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(input, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(input, 4) + (value1 * 40u);
    value3 = load<U32>(input, 8);
    store<U64>(value1, 32, load<U64>(value3, 8));
    store<U64>(value1, 24, load<U64>(value3, 0));
    value3 = load<U32>(5457344u, 0);
    if (value3) {
        value1 = 0u;
        do {
            browserhooks562((frame + 8u), 5457340u, value1);
            value6 = load<F32>(frame, 8);
            value4 = U32(value4 < value6) ? value6 : value4;
            value5 = value5 + load<F32>(frame, 12);
            ++value1;
            word0 = value1;
        } while (word0 != value3);
    }
    word0 = load<U32>(input, 4);
    word1 = load<U32>(input, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<F32>(value1, 60, value5);
    store<F32>(value1, 56, value4);
    store<F32>(value1, 52, value5);
    store<F32>(value1, 48, value4);
    store<F32>(value1, 44, value5);
    store<F32>(value1, 40, value4);
    value1 = load<U32>(input, 12);
    store<F32>(value1, 4, (value5 + load<F32>(value1, 4)));
    store<F32>(value1, 20, (value5 + load<F32>(value1, 20)));
    store<F32>(value1, 12, (value5 + load<F32>(value1, 12)));
    value6 = load<F32>(value1, 0);
    store<F32>(value1, 0, (U32(value4 > value6) ? value4 : value6));
    value6 = load<F32>(value1, 16);
    store<F32>(value1, 16, (U32(value4 > value6) ? value4 : value6));
    value6 = load<F32>(value1, 8);
    store<F32>(value1, 8, (U32(value4 > value6) ? value4 : value6));
    input = load<U32>(input, 8);
    real1 = load<F32>(input, 4) - value5;
    store<F32>(input, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(input, 12) - value5;
    store<F32>(input, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 16);
}

// 原函式 1219
void recordwriters1219(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    F32 real2;
    U32 word0, word2;
    if (load<U8>(5664920u, 0)) goto done2;
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 12);
    value4 = load<F32>(arg2, 0);
    value3 = load<F32>(arg2, 8);
    value7 = paths389(5663872u);
    value2 = load<F32>(5663912u, 0);
    value10 = load<F32>(5663916u, 0);
    localization2235();
    value12 = paths389(5663924u);
    store<U32>(5664916u, 0, 1105199104u);
    store<U32>(5664908u, 0, 1105199104u);
    store<U32>(5664900u, 0, 1105199104u);
    store<F32>(5664888u, 0, value3);
    store<F32>(5664880u, 0, value4);
    store<U64>(5664872u, 0, 4728779608739020800ull);
    store<U64>(5664864u, 0, 4728779608739020800ull);
    store<U64>(5664856u, 0, 4728779608739020800ull);
    store<F32>(5664848u, 0, value3);
    store<F32>(5664840u, 0, value4);
    store<F32>(5664808u, 0, value3);
    store<F32>(5664800u, 0, value4);
    store<U64>(5664792u, 0, 4715268809856909312ull);
    store<U64>(5664784u, 0, 4715268809856909312ull);
    store<U64>(5664776u, 0, 4715268809856909312ull);
    store<F32>(5664768u, 0, value3);
    store<F32>(5664760u, 0, value4);
    store<F32>(5664732u, 0, value6);
    store<F32>(5664728u, 0, value3);
    store<F32>(5664724u, 0, value5);
    store<F32>(5664720u, 0, value4);
    value8 = F32((F64(value10) * 1.4));
    store<F32>(5664756u, 0, value8);
    store<F32>(5664748u, 0, value8);
    store<F32>(5664740u, 0, value8);
    real1 = value3;
    value3 = load<F32>(5663984u, 0);
    arg2 = value3 < 0.0f;
    value11 = arg2 ? real1 : value3;
    store<F32>(5664912u, 0, value11);
    value4 = arg2 ? value4 : value3;
    store<F32>(5664904u, 0, value4);
    store<F32>(5664896u, 0, value4);
    value3 = __builtin_wasm_max_f32((value6 - value8), 0.0f);
    store<F32>(5664772u, 0, value3);
    value6 = __builtin_wasm_max_f32((value5 - value8), 0.0f);
    store<F32>(5664764u, 0, value6);
    value5 = load<F32>(5663968u, 0);
    value9 = F32((F64(value5) * 1.4));
    store<F32>(5664836u, 0, value9);
    store<F32>(5664828u, 0, value9);
    store<F32>(5664820u, 0, value9);
    word0 = 5664752u;
    real1 = value7;
    value2 = value10 * value2;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value7 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value7);
    store<F32>(5664744u, 0, value7);
    store<F32>(5664736u, 0, value7);
    value3 = __builtin_wasm_max_f32((value3 + -15.0f), 0.0f);
    store<F32>(5664812u, 0, value3);
    value2 = __builtin_wasm_max_f32((value6 + -15.0f), 0.0f);
    store<F32>(5664804u, 0, value2);
    value6 = __builtin_wasm_max_f32((value3 - value9), 0.0f);
    store<F32>(5664852u, 0, value6);
    value3 = __builtin_wasm_max_f32((value2 - value9), 0.0f);
    store<F32>(5664844u, 0, value3);
    word0 = 5664832u;
    real1 = value12;
    value2 = value5 * load<F32>(5663964u, 0);
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value5);
    store<F32>(5664824u, 0, value5);
    store<F32>(5664816u, 0, value5);
    value2 = ((((value8 + 0.0f) + 15.0f) + value9) + 20.0f) + 28.0f;
    store<F32>(5664716u, 0, value2);
    store<F32>(5664708u, 0, value2);
    store<F32>(5664700u, 0, value2);
    store<F32>(5664892u, 0, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(5664884u, 0, (__builtin_wasm_max_f32((value3 + -20.0f), 0.0f)));
    value2 = U32(value7 > 0.0f) ? value7 : 0.0f;
    value2 = __builtin_wasm_max_f32((U32(value2 < value5) ? value5 : value2), 0.0f);
    store<F32>(5664712u, 0, (U32(value2 < value11) ? value11 : value2));
    value2 = U32(value2 < value4) ? value4 : value2;
    store<F32>(5664704u, 0, value2);
    store<F32>(5664696u, 0, value2);
    if (load<U8>(5664920u, 0)) goto done2;
    store<U8>(5664920u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5664712u, 0));
    store<U64>(arg1, 8, load<U64>(5664704u, 0));
    store<U64>(arg1, 0, load<U64>(5664696u, 0));
}

// 原函式 1221
U32 recordwriters1221(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1;
    U64 value8 = 0, wide1;
    word0 = 0u;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    word0 = 0u;
    if (!clientstate::discoveryactive::get()) goto done2;
    value5 = (input >> 8) & 255u;
    value3 = load<U32>((((value5 + ((input & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = equippedcount(input, value5);
    value6 = word0 + (load<U32>(((value5 << 2) + 5401456u), 0u));
    value1 = load<U32>(5401436u, 0);
    value4 = load<U32>(5401432u, 0);
    if (S32(load<S8>(value4, 0)) > (-2)) {
        value2 = value4;
        goto done5;
    }
    value2 = value4;
    do {
        value8 = load<U64>(value2, 0);
        wide1 = (((value8 >> (7ull & 63)) & (value8 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
        value1 = value1 + (value7 * 88u);
        value2 = value2 + value7;
        word0 = value2;
    } while (S32(load<S8>(word0, 0)) < (-1));
done5:;
    value3 = value3 - value6;
    value4 = value4 + load<U32>(5401444u, 0);
    if (value4 != value2) {
        value6 = input & 255u;
        value7 = value5 << 2;
        do {
            if (load<U8>(value1, 56)) {
                word0 = value3 - (load<U32>((value1 + value7), 16u));
                goto done10;
            }
            word1 = U32(load<U8>(value1, 4)) == value6;
            word0 = value3 - U32(word1 & U32(U32(load<U8>(value1, 5)) == value5));
        done10:;
            value3 = word0;
            value1 = value1 + 88u;
            input = value2 + 1u;
            if (S32(load<S8>(value2, 1)) <= (-2)) {
                do {
                    value8 = load<U64>(input, 0);
                    wide1 = (((value8 >> (7ull & 63)) & (value8 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                    value2 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                    value1 = value1 + (value2 * 88u);
                    input = input + value2;
                    word0 = input;
                } while (S32(load<S8>(word0, 0)) < (-1));
            }
            value2 = input;
            word1 = value2;
        } while (value4 != word1);
    }
    word0 = U32(S32(value3) > 0) ? value3 : 0u;
done2:;
    return word0;
}

// 原函式 1222
void recordwriters1222(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, real0, real1, real2;
    U32 frame = 0, value19 = 0, value20 = 0;
    frame = clientmem::pushframe(48);
    value20 = arg2 + 8u;
    if (load<U8>(arg2, 56)) goto done2;
    value6 = __builtin_inff();
    value5 = __builtin_inff();
    value4 = __builtin_inff();
    value3 = __builtin_inff();
    value8 = load<F32>(arg2, 88);
    if (!U32(value8 >= 0.0f)) goto done3;
    value19 = load<U32>(arg2, 60);
    if (value19 <= 1u) {
        real1 = load<F32>(arg3, 8);
        real2 = load<F32>(arg2, 740);
        value3 = load<F32>(arg2, 732) * 0.5f;
        value3 = real2 + (value3 + (value3 + load<F32>(arg2, 736)));
        value5 = value8 * (real1 - value3);
        value3 = value8 * (load<F32>(arg3, 0) - value3);
    }
    switch (value19) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    real1 = load<F32>(arg3, 12);
    real2 = load<F32>(arg2, 740);
    value4 = load<F32>(arg2, 732) * 0.5f;
    value4 = real2 + (value4 + (value4 + load<F32>(arg2, 736)));
    value6 = (value8 * (real1 - value4)) + -10.0f;
    value4 = (value8 * (load<F32>(arg3, 4) - value4)) + -10.0f;
done3:;
    value19 = load<U32>(arg2, 4);
    store<F32>(frame, 20, __builtin_wasm_max_f32(value6, 0.0f));
    store<F32>(frame, 16, __builtin_wasm_max_f32(value5, 0.0f));
    store<F32>(frame, 12, __builtin_wasm_max_f32(value4, 0.0f));
    store<F32>(frame, 8, __builtin_wasm_max_f32(value3, 0.0f));
    owners2258((frame + 24u), value19, (frame + 8u));
    value13 = load<F32>(frame, 36) + 10.0f;
    value14 = load<F32>(frame, 32) + 0.0f;
    value9 = load<F32>(frame, 44) + 10.0f;
    value7 = load<F32>(frame, 40) + 0.0f;
    value10 = load<F32>(frame, 28) + 10.0f;
    value11 = load<F32>(frame, 24) + 0.0f;
    if (!U32(load<F32>(arg2, 88) >= 0.0f)) goto done6;
    value19 = load<U32>(arg2, 60);
    if (value19 <= 1u) {
        real1 = load<F32>(arg2, 740);
        value3 = load<F32>(arg2, 732) * 0.5f;
        value3 = real1 + (value3 + (value3 + load<F32>(arg2, 736)));
        value14 = value14 + value3;
        value11 = value11 + value3;
        value7 = value7 + value3;
    }
    switch (value19) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>(arg2, 740);
    value3 = load<F32>(arg2, 732) * 0.5f;
    value3 = real1 + (value3 + (value3 + load<F32>(arg2, 736)));
    value13 = value13 + value3;
    value9 = value9 + value3;
    value10 = value10 + value3;
done6:;
    value6 = load<F32>(arg3, 0);
    value4 = 0.0f;
    do {
        value15 = value6;
        value6 = value4;
        real0 = value6;
        value4 = value15;
        real1 = value4;
    } while (real0 > real1);
    value4 = load<F32>(arg3, 4);
    value5 = 0.0f;
    do {
        value16 = value4;
        value4 = value5;
        real0 = value4;
        value5 = value16;
        real1 = value5;
    } while (real0 > real1);
    value5 = load<F32>(arg3, 8);
    value3 = 0.0f;
    do {
        value17 = value5;
        value5 = value3;
        real0 = value5;
        value3 = value17;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg3, 12);
    do {
        value8 = value3;
        value3 = value12;
        real0 = value3;
        value12 = value8;
        real1 = value12;
    } while (real0 > real1);
    store<F32>(arg2, 52, value9);
    store<F32>(arg2, 48, value7);
    store<F32>(arg2, 44, value13);
    store<F32>(arg2, 40, value14);
    store<F32>(arg2, 36, value10);
    store<F32>(arg2, 32, value11);
    store<U64>(arg2, 16, 0ull);
    store<F32>(arg2, 28, (U32(value3 > value9) ? value3 : (U32(value9 > value12) ? value12 : value9)));
    store<F32>(arg2, 24, (U32(value5 > value7) ? value5 : (U32(value7 > value17) ? value17 : value7)));
    store<F32>(arg2, 12, (U32(value4 > value10) ? value4 : (U32(value10 > value16) ? value16 : value10)));
    store<F32>(arg2, 8, (U32(value6 > value11) ? value6 : (U32(value11 > value15) ? value15 : value11)));
    if (load<U8>(arg2, 56)) goto done2;
    store<U8>(arg2, 56, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value20, 0));
    store<U64>(arg1, 16, load<U64>(value20, 16));
    store<U64>(arg1, 8, load<U64>(value20, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1223
void recordwriters1223(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(1280);
    store<U32>(frame, 8, 443412u);
    owners424((frame + 12u));
    store<U32>(frame, 447, 0u);
    store<U32>(frame, 444, 0u);
    store<U32>(frame, 632, 0u);
    store<U32>(frame, 584, 0u);
    store<U64>(frame, 576, 0ull);
    store<U32>(frame, 528, 0u);
    store<U64>(frame, 520, 0ull);
    store<U32>(frame, 472, 0u);
    store<U64>(frame, 464, 0ull);
    store<U32>(frame, 456, 4294967295u);
    store<U8>(frame, 453, 0u);
    store<U16>(frame, 451, 257u);
    store<U16>(frame, 636, 256u);
    store<U32>(frame, 8, 4428360u);
    store<U16>(frame, 640, U32(load<U16>(frame, 0)));
    value3 = frame + 8u;
    value2 = recordwriters367((frame + 648u), value3);
    store<U32>(value2, 0, 4428360u);
    value4 = frame + 1276u;
    store<U16>(value4, 0, U32(load<U16>(frame, 636)));
    store<U16>(input, 0, U32(load<U16>(frame, 640)));
    store<U32>((recordwriters367((input + 8u), value2)), 0u, 4428360u);
    store<U16>(input, 636, U32(load<U16>(value4, 0)));
    word0 = owners370(value2);
    word0 = owners370(value3);
    clientmem::popframe(frame, 1280);
}

// 原函式 1226
void recordwriters1226(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    store<U16>(arg1, 0, U32(load<U16>(arg2, 0)));
    value2 = arg2 + 8u;
    recordwriters432((arg1 + 8u), value2);
    store<F32>(arg1, 284, load<F32>(arg2, 284));
    store<U32>((recordwriters367((arg1 + 288u), (arg2 + 288u))), 0u, 4428252u);
    store<U16>(arg1, 916, U32(load<U16>(arg2, 916)));
    store<U64>(arg1, 920, load<U64>(arg2, 920));
    indirect538(value2);
}

// 原函式 1228
U32 recordwriters1228(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0;
    store<U32>(arg3, 0, 4294967295u);
    if (!arg2) {
        return 0u;
    }
    value4 = load<S8>(arg1, 0);
    value3 = value4 & 255u;
    word0 = 1u;
    if (S32(value4) >= 0) goto done4;
    value5 = 4294967293u;
    if ((value3 - 245u) < 4294967245u) goto done3;
    arg2 = U32(U32(S32(arg2) < 0) ? 4u : arg2);
    if (value4 <= 4294967263u) {
        if (arg2 < 2u) goto done3;
        arg1 = load<U8>(arg1, 1);
        if ((arg1 & 192u) != 128u) goto done3;
        value3 = (arg1 & 63u) | ((value3 << 6) & 1984u);
        word0 = 2u;
        goto done4;
    }
    if (value4 <= 4294967279u) {
        if (arg2 < 3u) goto done3;
        arg2 = load<U8>(arg1, 1);
        if ((arg2 & 192u) != 128u) goto done3;
        arg1 = load<U8>(arg1, 2);
        if ((arg1 & 192u) != 128u) goto done3;
        if (U32(value4 == 4294967277u) & U32(arg2 > 159u)) goto done3;
        word0 = 3u;
        value3 = (arg1 & 63u) | (((value3 << 12) & 61440u) | ((arg2 & 63u) << 6));
        if (value3 >= 2048u) goto done4;
        goto done3;
    }
    if (arg2 < 4u) goto done3;
    arg2 = load<U8>(arg1, 1);
    if ((arg2 & 192u) != 128u) goto done3;
    value4 = load<U8>(arg1, 2);
    if ((value4 & 192u) != 128u) goto done3;
    arg1 = load<U8>(arg1, 3);
    if ((arg1 & 192u) != 128u) goto done3;
    switch ((value3 - 240u)) {
        case 0: goto done9;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done8;
        default: goto done7;
    }
done9:;
    if (arg2 >= 144u) goto done7;
    goto done3;
done8:;
    if (arg2 > 143u) goto done3;
done7:;
    value3 = (arg1 & 63u) | ((((value3 << 18) & 1835008u) | ((arg2 & 63u) << 12)) | ((value4 & 63u) << 6));
    word0 = 4u;
done4:;
    arg2 = word0;
    store<U32>(arg3, 0, value3);
    value5 = arg2;
done3:;
    return value5;
}

// 原函式 1232
void recordwriters1232(U32 input) {
    U32 word0;
    store<U32>(input, 96, 4428312u);
    word0 = owners370((input + 1536u));
    word0 = owners370((input + 880u));
    word0 = owners370((input + 96u));
}

// 原函式 1234
U32 recordwriters1234(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0;
    value6 = load<U32>(input, 0);
    value5 = load<U32>(input, 4);
    if (load<U32>(input, 12)) {
        store<U32>(input, 12, 0u);
        value2 = load<U32>(input, 8);
        value1 = value2 + 1u;
        store<U32>(input, 8, value1);
        value3 = value2 + 2u;
        if (value3 > value5) goto done2;
        store<U32>(input, 8, value3);
        value1 = load<S8>((value1 + value6), 0u);
        value4 = value1 & 127u;
        if (S32(value1) >= 0) goto done2;
        if (value3 == value5) goto done2;
        value1 = 0u;
        value2 = value2 + 3u;
        if (value2 <= value5) goto done4;
        value2 = value3;
        goto done3;
    }
    value3 = load<U32>(input, 8);
    value2 = value3 + 1u;
    if (value2 > value5) goto done2;
    store<U32>(input, 8, value2);
    value1 = load<S8>((value3 + value6), 0u);
    value4 = value1 & 127u;
    if (S32(value1) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value1 = 0u;
    value3 = value3 + 2u;
    if (value5 < value3) {
        value3 = value2;
        goto done6;
    }
    store<U32>(input, 8, value3);
    value1 = U32(load<U8>((value2 + value6), 0u));
done6:;
    value4 = ((value1 & 127u) << 7) | value4;
    if (S32(S8(value1)) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value1 = 0u;
    value2 = value3 + 1u;
    if (value5 < value2) {
        value2 = value3;
        goto done8;
    }
    store<U32>(input, 8, value2);
    value1 = U32(load<U8>((value3 + value6), 0u));
done8:;
    value4 = ((value1 & 127u) << 14) | value4;
    if (S32(S8(value1)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value3 = 0u;
    value1 = value2 + 1u;
    if (value5 < value1) {
        value1 = value2;
        goto done10;
    }
    store<U32>(input, 8, value1);
    value3 = U32(load<U8>((value2 + value6), 0u));
done10:;
    value4 = ((value3 & 127u) << 21) | value4;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value1 == value5) goto done2;
    value2 = 0u;
    value3 = value1 + 1u;
    if (value5 >= value3) {
        store<U32>(input, 8, value3);
        word0 = U32(load<U8>((value1 + value6), 0u)) << 28;
        goto done12;
    }
    word0 = 0u;
done12:;
    value4 = word0 | value4;
    goto done2;
done4:;
    store<U32>(input, 8, value2);
    value1 = U32(load<U8>((value3 + value6), 0u));
done3:;
    value4 = ((value1 & 127u) << 7) | value4;
    if (S32(S8(value1)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value1 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done13;
    }
    store<U32>(input, 8, value3);
    value1 = U32(load<U8>((value2 + value6), 0u));
done13:;
    value4 = ((value1 & 127u) << 14) | value4;
    if (S32(S8(value1)) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value2 = 0u;
    value1 = value3 + 1u;
    if (value5 < value1) {
        value1 = value3;
        goto done15;
    }
    store<U32>(input, 8, value1);
    value2 = U32(load<U8>((value3 + value6), 0u));
done15:;
    value4 = ((value2 & 127u) << 21) | value4;
    if (S32(S8(value2)) >= 0) goto done2;
    if (value1 == value5) goto done2;
    value2 = 0u;
    value3 = value1 + 1u;
    if (value5 >= value3) {
        store<U32>(input, 8, value3);
        word0 = U32(load<U8>((value1 + value6), 0u)) << 28;
        goto done17;
    }
    word0 = 0u;
done17:;
    value4 = word0 | value4;
done2:;
    return ((0u - (value4 & 1u)) ^ (value4 >> 1));
}

// 原函式 1243
void recordwriters1243(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0;
    F64 decimal0;
repeat2:;
    value4 = load<U32>(arg1, 24);
    if (value4 == 4294967295u) goto done3;
    value4 = load<U32>(arg2, 32) + (value4 * 12u);
    value5 = load<U32>(value4, 0);
    if (!value5) goto done3;
    value4 = load<U32>(value4, 8);
    value6 = value4 + (value5 << 2);
    value8 = load<F32>(arg3, 4);
    value9 = value8 + load<F32>(arg3, 12);
    value10 = load<F32>(arg3, 0);
    value12 = value10 + load<F32>(arg3, 8);
    value7 = load<U32>(arg4, 0);
    do {
        value5 = load<U32>(value4, 0);
        value11 = load<F32>(value5, 4);
        if (value10 > (value11 + load<F32>(value5, 12))) goto done5;
        if (value11 > value12) goto done5;
        value11 = load<F32>(value5, 8);
        if (value8 > (value11 + load<F32>(value5, 16))) goto done5;
        if (value9 < value11) goto done5;
        store<U8>(load<U32>(value7, 0), 0u, 1u);
    done5:;
        value4 = value4 + 4u;
        word0 = value4;
    } while (word0 != value6);
done3:;
    value4 = load<U32>(arg1, 16);
    if (value4 == 4294967295u) goto done6;
    decimal0 = F64(load<F32>(arg1, 12)) * 0.5;
    value8 = F32((decimal0 + F64(load<F32>(arg1, 4))));
    decimal0 = F64(load<F32>(arg1, 8)) * 0.5;
    value10 = F32((decimal0 + F64(load<F32>(arg1, 0))));
    if (!U32(value10 > load<F32>(arg3, 0))) goto done7;
    value9 = load<F32>(arg3, 4);
    if (value8 > value9) {
        recordwriters1243((load<U32>(arg2, 8) + (value4 * 28u)), arg2, arg3, arg4);
        real0 = load<F32>(arg3, 4);
        goto done8;
    }
    real0 = value9;
done8:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value8)) goto done7;
    word0 = load<U32>(arg2, 8);
    recordwriters1243(((word0 + (load<U32>(arg1, 16) * 28u)) + 56u), arg2, arg3, arg4);
done7:;
    real0 = load<F32>(arg3, 0);
    if (!U32((real0 + load<F32>(arg3, 8)) >= value10)) goto done6;
    value9 = load<F32>(arg3, 4);
    if (value8 > value9) {
        word0 = load<U32>(arg2, 8);
        recordwriters1243(((word0 + (load<U32>(arg1, 16) * 28u)) + 28u), arg2, arg3, arg4);
        real0 = load<F32>(arg3, 4);
        goto done9;
    }
    real0 = value9;
done9:;
    if (!U32((real0 + load<F32>(arg3, 12)) >= value8)) goto done6;
    word0 = load<U32>(arg2, 8);
    arg1 = (word0 + (load<U32>(arg1, 16) * 28u)) + 84u;
    goto repeat2;
done6:;
}

// 原函式 1250
U32 recordwriters1250(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, real0;
    F64 value15 = 0, value16 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    if (load<U8>(input, 48)) goto done2;
    store<U8>(input, 48, 1u);
    word0 = entities::radiusview{input}.owner();
    value1 = entities::entityview{word0}.pose();
    if (!entities::radiusview{input}.interpolating()) {
        real0 = entities::radiusview{input}.target();
        goto done3;
    }
    time_ms = clockms();
    real0 = entities::radiusview{input}.target();
    value7 = entities::radiusview{input}.start();
    decimal1 = (time_ms - entities::radiusview{input}.starttime()) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value7))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value7)));
done3:;
    value7 = real0;
    value8 = entities::radiusview{input}.scale();
    if (!entities::poseview{value1}.ready()) {
        mathusers452(value1);
    }
    value15 = entities::poseview{value1}.worldx();
    value16 = entities::poseview{value1}.worldy();
    value7 = value7 * value8;
    value8 = value7 + value7;
    store<F32>((input + 64u), 0u, value8);
    store<F32>(input, 60, value8);
    store<F32>(input, 56, (F32(value16) - value7));
    store<F32>(input, 52, (F32(value15) - value7));
    value6 = entities::radiusview{input}.owner();
    word0 = entities::entityview{value6}.registry();
    value1 = load<U32>(word0, 1388);
    value3 = load<U32>((value1 + 25052u), 0u);
    word0 = value3;
    if (!word0) goto done2;
    value2 = value6 * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ 1866966612u;
    value2 = ((value2 >> 13) ^ value2) * 1540483477u;
    value2 = (value2 >> 15) ^ value2;
    word0 = load<U32>(value1, 25048);
    word1 = value2 & (value3 - 1u);
    value5 = __builtin_popcountg(value3);
    if (value5 <= 1u) goto done6;
    word1 = value2;
    if (value2 < value3) goto done6;
    word1 = urem(value2, value3);
done6:;
    value4 = word1;
    value1 = load<U32>((word0 + (word1 << 2)), 0u);
    if (!value1) goto done2;
    value1 = load<U32>(value1, 0);
    if (!value1) goto done2;
    if (value5 <= 1u) {
        --value3;
        do {
            value5 = load<U32>(value1, 4);
            if (value2 != value5) {
                if ((value3 & value5) == value4) goto done10;
                goto done2;
            }
            if (load<U32>(value1, 8) == value6) goto done7;
        done10:;
            value1 = load<U32>(value1, 0);
        } while (value1);
        goto done2;
    }
    do {
        value5 = load<U32>(value1, 4);
        if (value2 != value5) {
            if (value3 <= value5) {
                word0 = urem(value5, value3);
                goto done15;
            }
            word0 = value5;
        done15:;
            if (word0 == value4) goto done13;
            goto done2;
        }
        if (load<U32>(value1, 8) == value6) goto done7;
    done13:;
        value1 = load<U32>(value1, 0);
    } while (value1);
    goto done2;
done7:;
    value2 = value1;
    do {
        value2 = load<U32>(value2, 0);
        if (!value2) {
            value2 = 0u;
            goto done17;
        }
    } while (load<U32>(value2, 8) == value6);
done17:;
    if (value1 == value2) goto done2;
    do {
        word0 = load<U32>(value1, 12);
        value4 = load<U32>(word0, 76);
        if (value4) {
            value4 = recordwriters1250(value4);
            value11 = load<F32>(value4, 8);
            value12 = load<F32>(value4, 12);
            value7 = load<F32>(value4, 0);
            value8 = load<F32>(value4, 4);
            value9 = load<F32>(input, 56);
            value13 = U32(value8 < value9) ? value8 : value9;
            store<F32>(input, 56, value13);
            value10 = load<F32>(input, 52);
            value14 = U32(value7 < value10) ? value7 : value10;
            store<F32>(input, 52, value14);
            value8 = value8 + value12;
            value9 = value9 + load<F32>(input, 64);
            store<F32>(input, 64, ((U32(value8 > value9) ? value8 : value9) - value13));
            value7 = value7 + value11;
            value8 = value10 + load<F32>(input, 60);
            store<F32>(input, 60, ((U32(value7 > value8) ? value7 : value8) - value14));
        }
        value1 = load<U32>(value1, 0);
        word0 = value1;
    } while (word0 != value2);
done2:;
    return (input + 52u);
}

// 原函式 1256
F64 recordwriters1256(F64 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, decimal0, decimal1, decimal2;
    U32 frame = 0, value5 = 0;
    U64 value6 = 0, value7 = 0;
    value6 = __builtin_bit_cast(U64, input);
    value5 = (U32((value6 >> (52ull & 63)))) & 2047u;
    if ((value5 - 969u) < 63u) {
        frame = value5;
        goto done3;
    }
    if (value5 <= 968u) {
        return (input + 1.0);
    }
    if (value5 < 1033u) goto done3;
    decimal0 = 0.0;
    if (!(value6 == 18442240474082181120ull)) {
        if (value5 == 2047u) {
            return (input + 1.0);
        }
        if (S64(value6) < S64(0ull)) {
            frame = stackptr - 16u;
            store<F64>(frame, 8, 1.2882297539194267e-231);
            decimal0 = load<F64>(frame, 8);
            return (decimal0 * 1.2882297539194267e-231);
        }
        frame = stackptr - 16u;
        store<F64>(frame, 8, 3.105036184601418e+231);
        decimal0 = load<F64>(frame, 8);
        return (decimal0 * 3.105036184601418e+231);
    done3:;
        decimal0 = load<F64>(7784u, 0) * input;
        value1 = load<F64>(7792u, 0);
        value2 = decimal0 + value1;
        value1 = value2 - value1;
        decimal0 = value1 * load<F64>(7808u, 0);
        value1 = decimal0 + ((value1 * load<F64>(7800u, 0)) + input);
        input = value1 * value1;
        decimal1 = value1 * load<F64>(7840u, 0);
        decimal0 = (input * input) * (decimal1 + load<F64>(7832u, 0));
        decimal2 = value1 * load<F64>(7824u, 0);
        decimal1 = input * (decimal2 + load<F64>(7816u, 0));
        value6 = __builtin_bit_cast(U64, value2);
        value5 = (U32(value6) << 4) & 2032u;
        value1 = decimal0 + (decimal1 + ((load<F64>((value5 + 7896u), 0u)) + value1));
        value7 = (load<U64>((value5 + 7904u), 0u)) + (value6 << (45ull & 63));
        if (!frame) {
            if (!(value6 & 2147483648ull)) {
                input = __builtin_bit_cast(F64, (value7 - 4544132024016830464ull));
                decimal0 = ((input * value1) + input) * 5.486124068793689e+303;
                goto done9;
            }
            frame = stackptr - 16u;
            value2 = __builtin_bit_cast(F64, (value7 + 4602678819172646912ull));
            value1 = value2 * value1;
            value3 = value1 + value2;
            if (value3 < 1.0) {
                store<U64>(frame, 8, 4503599627370496ull);
                decimal1 = load<F64>(frame, 8);
                store<F64>(frame, 8, (decimal1 * 2.2250738585072014e-308));
                input = value3 + 1.0;
                input = (input + ((value1 + (value2 - value3)) + (value3 + (1.0 - input)))) + -1.0;
                decimal0 = U32(input == 0.0) ? 0.0 : input;
                goto done11;
            }
            decimal0 = value3;
        done11:;
            decimal0 = decimal0 * 2.2250738585072014e-308;
        done9:;
            return decimal0;
        }
        input = __builtin_bit_cast(F64, value7);
        decimal0 = (input * value1) + input;
    }
    return decimal0;
}

// 原函式 1260
U64 recordwriters1260(U32 input) {
    U64 value1 = 0, wide0, wide1;
    U32 value2 = 0, value3 = 0, word1;
    value1 = 0ull - (U64(load<U8>(6245720u, 0)) & 1ull);
    if (value1 == 18446744073709551615ull) {
        value2 = load<U32>(input, 2496);
        value3 = input + (value2 << 3);
        word1 = input + ((urem((value2 + 156u), 312u)) << 3);
        wide1 = load<U64>(word1, 0);
        value2 = urem((value2 + 1u), 312u);
        value1 = load<U64>((input + (value2 << 3)), 0u);
        wide1 = wide1 ^ (((value1 & 2147483646ull) | (load<U64>(value3, 0) & 18446744071562067968ull)) >> (1ull & 63));
        value1 = wide1 ^ ((0ull - (value1 & 1ull)) & 13043109905998158313ull);
        store<U64>(value3, 0, value1);
        store<U32>(input, 2496, value2);
        value1 = ((value1 >> (29ull & 63)) & 22906492245ull) ^ value1;
        value1 = ((value1 << (17ull & 63)) & 8202884508482404352ull) ^ value1;
        value1 = ((value1 << (37ull & 63)) & 18444473444759240704ull) ^ value1;
        wide0 = (value1 >> (43ull & 63)) ^ value1;
        goto done2;
    }
    wide0 = value1;
done2:;
    return wide0;
}

// 原函式 1263
void recordwriters1263(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 value9 = 0, value10 = 0, real1;
    U32 value11 = 0, word0, word2;
    value11 = arg2 + 16u;
    if (load<U8>(arg2, 120)) goto done2;
    value5 = load<F32>(arg3, 0);
    value6 = load<F32>(arg3, 8);
    value3 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 12);
    arg3 = load<U32>(arg2, 0);
    value7 = paths389(arg3);
    value8 = load<F32>(arg3, 40);
    value9 = load<F32>(arg3, 44);
    word0 = load<U32>(arg2, 0);
    value10 = load<F32>(word0, 44);
    store<U64>(arg2, 112, 4715268810954768384ull);
    store<U64>(arg2, 104, 4715268810954768384ull);
    store<U64>(arg2, 96, 4715268810954768384ull);
    store<F32>(arg2, 92, value4);
    store<F32>(arg2, 84, value3);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 48, value6);
    store<F32>(arg2, 44, value3);
    store<F32>(arg2, 40, value5);
    value4 = F32((F64(value10) * 1.4));
    store<F32>(arg2, 76, value4);
    store<F32>(arg2, 68, value4);
    store<F32>(arg2, 60, value4);
    word0 = arg2;
    real1 = value7;
    value3 = value9 * value8;
    value3 = value3 + value3;
    if (__builtin_fabsf(value3) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 72, value3);
    store<F32>(arg2, 64, value3);
    store<F32>(arg2, 56, value3);
    maximum = __builtin_wasm_max_f32((U32(value4 > 0.0f) ? value4 : 0.0f), 15.0f);
    store<F32>(arg2, 36, maximum);
    store<F32>(arg2, 28, maximum);
    store<F32>(arg2, 20, maximum);
    store<F32>(arg2, 88, (__builtin_wasm_max_f32((value6 - value3), 0.0f)));
    store<F32>(arg2, 80, (__builtin_wasm_max_f32((value5 - value3), 0.0f)));
    value3 = (value3 + 0.0f) + 15.0f;
    store<F32>(arg2, 32, value3);
    store<F32>(arg2, 24, value3);
    store<F32>(arg2, 16, value3);
    if (load<U8>(arg2, 120)) goto done2;
    store<U8>(arg2, 120, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value11, 0));
    store<U64>(arg1, 16, load<U64>(value11, 16));
    store<U64>(arg1, 8, load<U64>(value11, 8));
}

// 原函式 1267
void erasetextrange(U32 dest, U32 pos, U32 count) {
    const U32 frame = clientmem::pushframe(16);
    store<U32>(frame, 12, count);
    if (count) {
        const U32 ptr = load<U32>(dest, 0);
        const U32 tag = load<U8>(dest, 11);
        const U32 data = (tag & 128u) >> 7 ? ptr : dest;
        const U32 stored = load<U32>(dest, 4);
        const U32 size = (tag & 128u) >> 7 ? stored : tag;
        // 呼叫端保證 pos 在範圍內；只截短刪除數量。
        const U32 remaining = size - pos;
        store<U32>(frame, 8, remaining);
        const U32 available = frame + 8u;
        const U32 requested = frame + 12u;
        const U32 limit = load<U32>(available, 0);
        U32 removed = load<U32>(limit < load<U32>(requested, 0) ? available : requested, 0);
        store<U32>(frame, 12, removed);
        if (removed == remaining) {
            // 保留原版刪除至結尾時使用 remaining 的路徑。
            removed = remaining;
        } else {
            const U32 start = pos + data;
            moveifnonempty(start, start + removed, remaining - removed);
        }
        finishtextwrite(dest, data, size - removed);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1270
void recordwriters1270(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real0, real1;
    frame = clientmem::pushframe(96);
    value4 = arg2 + 1720u;
    if (load<U8>(arg2, 1824)) goto done2;
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    store<U64>((frame + 64u), 0u, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    if (!load<U8>(arg2, 408)) {
        arg3 = load<U32>(arg2, 412);
        clientstate::ensurediscovery();
        if (clientstate::discoveryactive::get()) {
            if (U32(load<U8>((arg3 + 5662400u), 0u)) > 99u) goto done4;
        }
        word0 = load<U8>((arg3 + 4552464u), 0u);
        if ((word0 | U32(load<U8>(arg2, 416)))) goto done4;
    }
    recordwriters2482((frame + 72u), (arg2 + 432u), (frame + 40u));
    value15 = load<F32>(frame, 80) + 0.0f;
    value8 = load<F32>(frame, 72);
    value9 = load<F32>(frame, 84);
    value6 = load<F32>(frame, 92);
    value10 = load<F32>(frame, 76);
    real0 = load<F32>(frame, 88);
    goto done3;
done4:;
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    real0 = 0.0f;
done3:;
    value11 = real0;
    real1 = load<F32>(frame, 48) - value11;
    value5 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 48, value5);
    store<U64>(frame, 32, load<U64>(frame, 88));
    store<U64>(frame, 24, load<U64>(frame, 80));
    store<U64>(frame, 8, load<U64>(frame, 48));
    real1 = load<F32>(frame, 40) - value8;
    value7 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 40, value7);
    store<U64>(frame, 16, load<U64>(frame, 72));
    store<U64>(frame, 0, load<U64>(frame, 40));
    recordwriters2479((frame + 72u), (arg2 + 4u), (frame + 40u));
    store<F32>(frame, 88, value5);
    value16 = U32(value5 > value7) ? value5 : value7;
    store<F32>(frame, 80, value16);
    store<F32>(frame, 72, value7);
    store<U64>((arg2 + 1816u), 0u, load<U64>(frame, 88));
    store<U64>((arg2 + 1808u), 0u, load<U64>(frame, 80));
    store<U64>(arg2, 1800, load<U64>(frame, 72));
    value12 = load<F32>(frame, 76);
    value13 = load<F32>(frame, 84);
    value14 = load<F32>(frame, 92);
    store<U64>((arg2 + 1752u), 0u, (load<U64>((frame + 64u), 0u)));
    store<U64>(arg2, 1744, load<U64>(frame, 56));
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 1740, (U32(value6 < value14) ? value14 : value6));
    store<F32>(arg2, 1736, ((value11 + 0.0f) + value5));
    value5 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(arg2, 1732, (U32(value5 < value13) ? value13 : value5));
    store<F32>(arg2, 1728, (value15 + value16));
    value5 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 1724, (U32(value5 < value12) ? value12 : value5));
    store<F32>(arg2, 1720, ((value8 + 0.0f) + value7));
    store<U64>(arg2, 1760, load<U64>(frame, 16));
    store<U64>((arg2 + 1768u), 0u, load<U64>(frame, 24));
    store<U64>((arg2 + 1776u), 0u, load<U64>(frame, 32));
    store<U64>((arg2 + 1792u), 0u, load<U64>(frame, 8));
    store<U64>(arg2, 1784, load<U64>(frame, 0));
    if (load<U8>(arg2, 1824)) goto done2;
    store<U8>(arg2, 1824, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 96);
}

// 原函式 1272
U32 recordwriters1272(U32 input) {
    U32 word0;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) {
        return 1u;
    }
    word0 = load<U32>(input, 1276) + 5662400u;
    return U32(U32(load<U8>(word0, 0)) < 100u);
}

// 原函式 1279
void drawantsegment(U32 arg1, F32 arg2, F32 arg3) {
    F64 value3 = 0, decimal0;
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    value5 = load<U32>(arg1, 4);
    decimal0 = F64(U32(load<U8>(value5, 2))) / 255.0;
    value3 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done2;
    }
    word0 = 0u;
done2:;
    value6 = word0;
    word0 = load<U32>(arg1, 0);
    value7 = load<U32>(word0, 0);
    value8 = U32(load<U8>(value5, 0));
    value5 = U32(load<U8>(value5, 1));
    store<U8>(frame, 6, value6);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, value6);
    store<U16>(frame, 4, U32(load<U16>(frame, 8)));
    setfillcolor(value7, (frame + 4u));
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    applytransform(value5);
    arcpath(load<U32>(value5, 228), arg2, 0.0f, (arg3 + 3.5f), 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(arg1, 4);
    store<U8>(frame, 2, U32(load<U8>(value6, 2)));
    store<U16>(frame, 0, U32(load<U16>(value6, 0)));
    setfillcolor(value5, frame);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    applytransform(value5);
    arcpath(load<U32>(value5, 228), arg2, 0.0f, (arg3 + -3.5f), 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    clientmem::popframe(frame, 16);
}

// 原函式 1280
void recordwriters1280(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value3 = load<U32>(arg1, 8);
        value2 = value3 + 1u;
        store<U32>(arg1, 8, value2);
        value4 = value3 + 2u;
        if (value4 > value6) goto done5;
        store<U32>(arg1, 8, value4);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) goto done6;
        if (value4 == value6) goto done6;
        value2 = 0u;
        value3 = value3 + 3u;
        if (value3 <= value6) goto done8;
        value3 = value4;
        goto done7;
    }
    value4 = load<U32>(arg1, 8);
    value3 = value4 + 1u;
    if (value3 > value6) goto done5;
    store<U32>(arg1, 8, value3);
    value2 = load<S8>((value4 + value7), 0u);
    value5 = value2 & 127u;
    if (S32(value2) >= 0) goto done6;
    if (value3 == value6) goto done6;
    value2 = 0u;
    value4 = value4 + 2u;
    if (value6 < value4) {
        value4 = value3;
        goto done10;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done10:;
    value5 = ((value2 & 127u) << 7) | value5;
    if (S32(S8(value2)) >= 0) goto done6;
    if (value4 == value6) goto done6;
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done12;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done12:;
    value5 = ((value2 & 127u) << 14) | value5;
    if (S32(S8(value2)) >= 0) goto done6;
    if (value3 == value6) goto done6;
    value4 = 0u;
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done14;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done14:;
    value5 = ((value4 & 127u) << 21) | value5;
    if (S32(S8(value4)) >= 0) goto done6;
    if (value2 == value6) goto done6;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 >= value4) {
        store<U32>(arg1, 8, value4);
        word0 = U32(load<U8>((value2 + value7), 0u)) << 28;
        goto done16;
    }
    word0 = 0u;
done16:;
    value5 = word0 | value5;
    goto done6;
done8:;
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done7:;
    value5 = ((value2 & 127u) << 7) | value5;
    if (S32(S8(value2)) >= 0) goto done6;
    if (value3 == value6) goto done6;
    value2 = 0u;
    value4 = value3 + 1u;
    if (value6 < value4) {
        value4 = value3;
        goto done17;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done17:;
    value5 = ((value2 & 127u) << 14) | value5;
    if (S32(S8(value2)) >= 0) goto done6;
    if (value4 == value6) goto done6;
    value3 = 0u;
    value2 = value4 + 1u;
    if (value6 < value2) {
        value2 = value4;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done19:;
    value5 = ((value3 & 127u) << 21) | value5;
    if (S32(S8(value3)) >= 0) goto done6;
    if (value2 == value6) goto done6;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 >= value4) {
        store<U32>(arg1, 8, value4);
        word0 = U32(load<U8>((value2 + value7), 0u)) << 28;
        goto done21;
    }
    word0 = 0u;
done21:;
    value5 = word0 | value5;
done6:;
    if (value5 > 2u) goto done2;
    switch (value5) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done3;
        default: goto done2;
    }
done5:;
    if (!load<U8>(arg2, 2)) goto done2;
    store<U8>(arg2, 2, 0u);
    goto done2;
done4:;
    recordwriters856(frame, arg1);
    store<U16>(arg2, 0, U32(load<U16>(frame, 0)));
    if (U32(load<U8>(arg2, 2)) == 1u) goto done2;
    store<U8>(arg2, 2, 1u);
    goto done2;
done3:;
    recordwriters856((frame + 8u), arg1);
    store<U16>(arg2, 0, U32(load<U16>(frame, 8)));
    if (U32(load<U8>(arg2, 2)) == 2u) goto done2;
    store<U8>(arg2, 2, 2u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1281
void recordwriters1281(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, word0, word1, word3, word4;
    F32 value15 = 0, real1;
    F32 magnitude;
    value10 = stackptr + 4294967232u;
    stackptr = value10;
    store<U16>(arg1, 0, 1u);
    store<U64>(arg1, 4, 0ull);
    store<U64>(arg1, 884, 0ull);
    store<U64>(arg1, 892, 0ull);
    store<U64>(arg1, 897, 0ull);
    store<U64>(arg1, 840, 0ull);
    store<U64>(arg1, 848, 0ull);
    store<U64>(arg1, 856, 0ull);
    store<U64>(arg1, 864, 0ull);
    store<U64>(arg1, 872, 0ull);
    store<U64>(arg1, 12, 0ull);
    store<U64>(arg1, 20, 0ull);
    store<U64>(arg1, 28, 0ull);
    store<U64>(arg1, 36, 0ull);
    store<U32>(arg1, 44, 1065353216u);
    store<U64>(arg1, 48, 0ull);
    store<U64>(arg1, 56, 0ull);
    store<U64>((arg1 + 64u), 0u, 0ull);
    store<U64>(arg1, 72, 0ull);
    store<U64>(arg1, 80, 0ull);
    store<U64>(arg1, 124, 0ull);
    store<U64>(arg1, 116, 0ull);
    store<U64>(arg1, 108, 0ull);
    store<U64>(arg1, 100, 0ull);
    store<U64>(arg1, 92, 0ull);
    store<U32>(arg1, 88, 1065353216u);
    store<U32>(arg1, 132, 1065353216u);
    store<U64>(arg1, 168, 0ull);
    store<U64>(arg1, 160, 0ull);
    store<U64>(arg1, 152, 0ull);
    store<U64>(arg1, 144, 0ull);
    store<U64>(arg1, 136, 0ull);
    store<U32>(arg1, 176, 1065353216u);
    store<U64>(arg1, 212, 0ull);
    store<U64>(arg1, 204, 0ull);
    store<U64>(arg1, 196, 0ull);
    store<U64>(arg1, 188, 0ull);
    store<U64>(arg1, 180, 0ull);
    store<U64>(arg1, 224, 0ull);
    store<U32>(arg1, 220, 1065353216u);
    store<U64>(arg1, 232, 0ull);
    store<U64>(arg1, 240, 0ull);
    store<U64>(arg1, 248, 0ull);
    store<U64>(arg1, 256, 0ull);
    store<U32>(arg1, 264, 1065353216u);
    store<U64>(arg1, 268, 0ull);
    store<U64>(arg1, 276, 0ull);
    store<U64>(arg1, 284, 0ull);
    store<U64>(arg1, 292, 0ull);
    store<U64>(arg1, 300, 0ull);
    store<U32>(arg1, 308, 1065353216u);
    store<U64>(arg1, 312, 0ull);
    store<U64>(arg1, 320, 0ull);
    store<U64>(arg1, 328, 0ull);
    store<U64>(arg1, 336, 0ull);
    store<U64>(arg1, 344, 0ull);
    store<U64>(arg1, 356, 0ull);
    store<U32>(arg1, 352, 1065353216u);
    store<U64>(arg1, 364, 0ull);
    store<U64>(arg1, 372, 0ull);
    store<U64>(arg1, 380, 0ull);
    store<U64>(arg1, 388, 0ull);
    store<U64>(arg1, 400, 0ull);
    store<U32>(arg1, 396, 1065353216u);
    store<U64>(arg1, 408, 0ull);
    store<U64>(arg1, 416, 0ull);
    store<U64>(arg1, 424, 0ull);
    store<U64>(arg1, 432, 0ull);
    store<U64>(arg1, 444, 0ull);
    store<U32>(arg1, 440, 1065353216u);
    store<U64>(arg1, 452, 0ull);
    store<U64>(arg1, 460, 0ull);
    store<U64>(arg1, 468, 0ull);
    store<U64>(arg1, 476, 0ull);
    store<U32>(arg1, 484, 1065353216u);
    store<U64>(arg1, 520, 0ull);
    store<U64>(arg1, 512, 0ull);
    store<U64>(arg1, 504, 0ull);
    store<U64>(arg1, 496, 0ull);
    store<U64>(arg1, 488, 0ull);
    store<U32>(arg1, 528, 1065353216u);
    store<U64>(arg1, 564, 0ull);
    store<U64>(arg1, 556, 0ull);
    store<U64>(arg1, 548, 0ull);
    store<U64>(arg1, 540, 0ull);
    store<U64>(arg1, 532, 0ull);
    store<U32>(arg1, 572, 1065353216u);
    store<U64>(arg1, 608, 0ull);
    store<U64>(arg1, 600, 0ull);
    store<U64>(arg1, 592, 0ull);
    store<U64>(arg1, 584, 0ull);
    store<U64>(arg1, 576, 0ull);
    store<U32>(arg1, 616, 1065353216u);
    store<U64>(arg1, 652, 0ull);
    store<U64>(arg1, 644, 0ull);
    store<U64>(arg1, 636, 0ull);
    store<U64>(arg1, 628, 0ull);
    store<U64>(arg1, 620, 0ull);
    store<U32>(arg1, 660, 1065353216u);
    store<U64>(arg1, 696, 0ull);
    store<U64>(arg1, 688, 0ull);
    store<U64>(arg1, 680, 0ull);
    store<U64>(arg1, 672, 0ull);
    store<U64>(arg1, 664, 0ull);
    store<U32>(arg1, 704, 1065353216u);
    store<U64>(arg1, 740, 0ull);
    store<U64>(arg1, 732, 0ull);
    store<U64>(arg1, 724, 0ull);
    store<U64>(arg1, 716, 0ull);
    store<U64>(arg1, 708, 0ull);
    store<U32>(arg1, 748, 1065353216u);
    store<U64>(arg1, 784, 0ull);
    store<U64>(arg1, 776, 0ull);
    store<U64>(arg1, 768, 0ull);
    store<U64>(arg1, 760, 0ull);
    store<U64>(arg1, 752, 0ull);
    store<U32>(arg1, 792, 1065353216u);
    store<U64>(arg1, 828, 0ull);
    store<U64>(arg1, 820, 0ull);
    store<U64>(arg1, 812, 0ull);
    store<U64>(arg1, 804, 0ull);
    store<U64>(arg1, 796, 0ull);
    store<U8>(arg1, 930, 1u);
    store<U16>(arg1, 928, 1u);
    store<U32>(arg1, 924, 65537u);
    store<U8>(arg1, 920, 0u);
    store<U8>(arg1, 916, 0u);
    store<U8>(arg1, 912, 0u);
    store<U16>(arg1, 908, 1u);
    store<U32>(arg1, 880, 1065353216u);
    store<U32>(arg1, 836, 1065353216u);
    store<U8>(arg1, 939, 0u);
    store<U64>(arg1, 931, 0ull);
    store<U8>(arg1, 944, 1u);
    store<U32>(arg1, 940, 65537u);
    store<U8>(arg1, 949, 0u);
    store<U32>(arg1, 945, 0u);
    store<U8>(arg1, 956, 1u);
    store<U16>(arg1, 954, 1u);
    store<U32>(arg1, 950, 1u);
    store<U8>(arg1, 961, 0u);
    store<U32>(arg1, 957, 0u);
    store<U8>(arg1, 966, 0u);
    store<U32>(arg1, 962, 65537u);
    value6 = load<U32>(arg2, 0);
    value8 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value5 = load<U32>(arg2, 8);
        value2 = value5 + 1u;
        value4 = value5 + 2u;
        word0 = value4;
        if (word0 > value8) goto done2;
        store<U32>(arg2, 8, value4);
        value2 = load<S8>((value2 + value6), 0u);
        value3 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done2;
        }
        if (value4 != value8) goto done3;
        value2 = value4;
        goto done2;
    }
    value2 = load<U32>(arg2, 8);
    value5 = value2 + 1u;
    if (value5 > value8) goto done2;
    store<U32>(arg2, 8, value5);
    value4 = load<S8>((value2 + value6), 0u);
    value3 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value5;
        goto done2;
    }
    if (value5 == value8) {
        value2 = value5;
        goto done2;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value8 < word1) {
        value2 = value5;
        goto done8;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value5 + value6), 0u));
done8:;
    value3 = ((value4 & 127u) << 7) | value3;
    if (S32(S8(value4)) >= 0) goto done2;
    if (value2 == value8) goto done2;
    value4 = 0u;
    value5 = value2 + 1u;
    if (value8 < value5) {
        value5 = value2;
        goto done10;
    }
    store<U32>(arg2, 8, value5);
    value4 = U32(load<U8>((value2 + value6), 0u));
done10:;
    value3 = ((value4 & 127u) << 14) | value3;
    if (S32(S8(value4)) >= 0) {
        value2 = value5;
        goto done2;
    }
    if (value5 == value8) {
        value2 = value5;
        goto done2;
    }
    value2 = 0u;
    value4 = value5 + 1u;
    word1 = value4;
    if (value8 < word1) {
        value4 = value5;
        goto done14;
    }
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value5 + value6), 0u));
done14:;
    value3 = ((value2 & 127u) << 21) | value3;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value8) {
        value2 = value4;
        goto done2;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value8 < word1) {
        value2 = value4;
        goto done18;
    }
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value4 + value6), 0u));
done18:;
    value3 = (value5 << 28) | value3;
    goto done2;
done3:;
    value2 = value5 + 3u;
    word1 = value2;
    if (value8 < word1) {
        value2 = value4;
        goto done20;
    }
    store<U32>(arg2, 8, value2);
    value9 = U32(load<U8>((value4 + value6), 0u));
done20:;
    value3 = ((value9 & 127u) << 7) | value3;
    if (S32(S8(value9)) >= 0) goto done2;
    if (value2 == value8) goto done2;
    value4 = 0u;
    value5 = value2 + 1u;
    if (value8 < value5) {
        value5 = value2;
        goto done22;
    }
    store<U32>(arg2, 8, value5);
    value4 = U32(load<U8>((value2 + value6), 0u));
done22:;
    value3 = ((value4 & 127u) << 14) | value3;
    if (S32(S8(value4)) >= 0) {
        value2 = value5;
        goto done2;
    }
    if (value5 == value8) {
        value2 = value5;
        goto done2;
    }
    value2 = 0u;
    value4 = value5 + 1u;
    word1 = value4;
    if (value8 < word1) {
        value4 = value5;
        goto done26;
    }
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value5 + value6), 0u));
done26:;
    value3 = ((value2 & 127u) << 21) | value3;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value8) {
        value2 = value4;
        goto done2;
    }
    value5 = 0u;
    value2 = value4 + 1u;
    word1 = value2;
    if (value8 < word1) {
        value2 = value4;
        goto done30;
    }
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value4 + value6), 0u));
done30:;
    value3 = (value5 << 28) | value3;
done2:;
    value4 = value8 - value2;
    value4 = U32(value3 > value4) ? value4 : value3;
    value3 = value4 + value2;
    store<U32>(arg2, 8, value3);
    word0 = arg1;
    if (value4) {
        word1 = U32(load<U8>((value2 + value6), 0u)) & 1u;
        goto done32;
    }
    word1 = 0u;
done32:;
    store<U8>(word0, 0, word1);
    if (value3 == value8) goto done33;
    value5 = value3 + 1u;
    if (value8 < value5) {
        value2 = 0u;
        goto done34;
    }
    store<U32>(arg2, 8, value5);
    value4 = load<S8>((value3 + value6), 0u);
    value2 = value4 & 127u;
    if (S32(value4) >= 0) {
        value3 = value5;
        goto done34;
    }
    if (value5 == value8) {
        value3 = value5;
        goto done34;
    }
    value4 = 0u;
    value3 = value3 + 2u;
    word1 = value3;
    if (value8 < word1) {
        value3 = value5;
        goto done38;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value5 + value6), 0u));
done38:;
    value2 = ((value4 & 127u) << 7) | value2;
    if (S32(S8(value4)) >= 0) goto done34;
    if (value3 == value8) goto done34;
    value4 = 0u;
    value5 = value3 + 1u;
    if (value8 < value5) {
        value5 = value3;
        goto done40;
    }
    store<U32>(arg2, 8, value5);
    value4 = U32(load<U8>((value3 + value6), 0u));
done40:;
    value2 = ((value4 & 127u) << 14) | value2;
    if (S32(S8(value4)) >= 0) {
        value3 = value5;
        goto done34;
    }
    if (value5 == value8) {
        value3 = value5;
        goto done34;
    }
    value3 = 0u;
    value4 = value5 + 1u;
    word1 = value4;
    if (value8 < word1) {
        value4 = value5;
        goto done44;
    }
    store<U32>(arg2, 8, value4);
    value3 = U32(load<U8>((value5 + value6), 0u));
done44:;
    value2 = ((value3 & 127u) << 21) | value2;
    if (S32(S8(value3)) >= 0) {
        value3 = value4;
        goto done34;
    }
    if (value4 == value8) {
        value3 = value4;
        goto done34;
    }
    value5 = 0u;
    value3 = value4 + 1u;
    word1 = value3;
    if (value8 < word1) {
        value3 = value4;
        goto done48;
    }
    store<U32>(arg2, 8, value3);
    value5 = U32(load<U8>((value4 + value6), 0u)) << 28;
done48:;
    value2 = value2 | value5;
done34:;
    store<U64>(value10, 8, 0ull);
    store<U32>(value10, 0, (value3 + value6));
    value4 = value8 - value3;
    value2 = U32(value2 > value4) ? value4 : value2;
    store<U32>(value10, 4, value2);
    store<U32>(arg2, 8, (value2 + value3));
    value5 = arg1 + 4u;
    value4 = value5;
    word0 = value4;
    value2 = 0u;
    do {
        store<U64>(value10, 48, 0ull);
        store<U64>(value10, 40, 0ull);
        store<U64>(value10, 32, 0ull);
        store<U64>(value10, 24, 0ull);
        store<U64>(value10, 16, 0ull);
        recordwriters2537(value10, (value10 + 16u));
        if (!load<U32>(value10, 12)) {
            value3 = load<U32>(value10, 8);
            goto done51;
        }
        store<U32>(value10, 12, 0u);
        value3 = load<U32>(value10, 8) + 1u;
        store<U32>(value10, 8, value3);
    done51:;
        value15 = 0.0f;
        word0 = value10;
        value9 = value3 + 4u;
        if (value9 <= load<U32>(value10, 4)) {
            word1 = load<U32>(value10, 0) + value3;
            value15 = load<F32>(word1, 0);
            store<U32>(value10, 8, value9);
            magnitude = __builtin_fabsf(value15);
            word4 = magnitude >= __builtin_inff();
            word3 = magnitude < 1.1754944e-38f;
            real1 = word3 ? 0.0f : (U32(value15 == value15) ? (word4 ? 0.0f : value15) : 0.0f);
            goto done53;
        }
        real1 = 0.0f;
    done53:;
        store<F32>(word0, 56, real1);
        store<U64>(value4, 32, load<U64>(value10, 48));
        store<U64>(value4, 24, load<U64>(value10, 40));
        store<U64>(value4, 16, load<U64>(value10, 32));
        store<U64>(value4, 8, load<U64>(value10, 24));
        store<U64>(value4, 0, load<U64>(value10, 16));
        store<U32>(value4, 40, load<U32>(value10, 56));
        ++value2;
        value4 = value5 + (value2 * 44u);
    } while (value2 != 20u);
    value8 = load<U32>(arg2, 8);
    value7 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value7 == value8) goto done33;
        value5 = load<U32>(arg2, 0);
        value6 = 0u;
        value3 = value8 + 1u;
        word0 = value3;
        if (word0 <= value7) goto done56;
        value3 = value8;
        goto done54;
    }
    if ((value7 + (value8 ^ 4294967295u)) < 2u) goto done33;
    value6 = 0u;
    store<U32>(arg2, 12, 0u);
    value3 = value8 + 1u;
    value5 = load<U32>(arg2, 0);
    value2 = value8 + 2u;
    word0 = value2;
    if (word0 > value7) goto done54;
    store<U32>(arg2, 8, value2);
    value3 = load<S8>((value3 + value5), 0u);
    value6 = value3 & 127u;
    if (S32(value3) >= 0) {
        value3 = value2;
        goto done54;
    }
    if (!(value2 != value7)) {
        value3 = value2;
        goto done54;
    done56:;
        store<U32>(arg2, 8, value3);
        value2 = load<S8>((value5 + value8), 0u);
        value6 = value2 & 127u;
        if (S32(value2) >= 0) goto done54;
        if (value3 == value7) goto done54;
        value4 = 0u;
        value2 = value8 + 2u;
        word1 = value2;
        if (value7 < word1) {
            value2 = value3;
            goto done59;
        }
        store<U32>(arg2, 8, value2);
        value4 = U32(load<U8>((value3 + value5), 0u));
    done59:;
        value6 = ((value4 & 127u) << 7) | value6;
        if (S32(S8(value4)) >= 0) {
            value3 = value2;
            goto done54;
        }
        if (value2 == value7) {
            value3 = value2;
            goto done54;
        }
        value4 = 0u;
        value3 = value2 + 1u;
        word1 = value3;
        if (value7 < word1) {
            value3 = value2;
            goto done63;
        }
        store<U32>(arg2, 8, value3);
        value4 = U32(load<U8>((value2 + value5), 0u));
    done63:;
        value6 = ((value4 & 127u) << 14) | value6;
        if (S32(S8(value4)) >= 0) goto done54;
        if (value3 == value7) goto done54;
        value4 = 0u;
        value2 = value3 + 1u;
        word1 = value2;
        if (value7 < word1) {
            value2 = value3;
            goto done65;
        }
        store<U32>(arg2, 8, value2);
        value4 = U32(load<U8>((value3 + value5), 0u));
    done65:;
        value6 = ((value4 & 127u) << 21) | value6;
        if (S32(S8(value4)) >= 0) {
            value3 = value2;
            goto done54;
        }
        if (value2 == value7) {
            value3 = value2;
            goto done54;
        }
        value4 = 0u;
        value3 = value2 + 1u;
        word1 = value3;
        if (value7 < word1) {
            value3 = value2;
            goto done69;
        }
        store<U32>(arg2, 8, value3);
        value4 = U32(load<U8>((value2 + value5), 0u));
    done69:;
        value6 = (value4 << 28) | value6;
        goto done54;
    }
    value9 = 0u;
    value3 = value8 + 3u;
    word1 = value3;
    if (value7 < word1) {
        value3 = value2;
        goto done71;
    }
    store<U32>(arg2, 8, value3);
    value9 = U32(load<U8>((value2 + value5), 0u));
done71:;
    value6 = ((value9 & 127u) << 7) | value6;
    if (S32(S8(value9)) >= 0) goto done54;
    if (value3 == value7) goto done54;
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value7 < word1) {
        value2 = value3;
        goto done73;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value5), 0u));
done73:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) {
        value3 = value2;
        goto done54;
    }
    if (value2 == value7) {
        value3 = value2;
        goto done54;
    }
    value3 = 0u;
    value4 = value2 + 1u;
    word1 = value4;
    if (value7 < word1) {
        value4 = value2;
        goto done77;
    }
    store<U32>(arg2, 8, value4);
    value3 = U32(load<U8>((value2 + value5), 0u));
done77:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) {
        value3 = value4;
        goto done54;
    }
    if (value4 == value7) {
        value3 = value4;
        goto done54;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    word1 = value3;
    if (value7 < word1) {
        value3 = value4;
        goto done81;
    }
    store<U32>(arg2, 8, value3);
    value2 = U32(load<U8>((value4 + value5), 0u));
done81:;
    value6 = (value2 << 28) | value6;
done54:;
    value2 = value7 - value3;
    value2 = U32(value2 < value6) ? value2 : value6;
    value4 = value2 + value3;
    store<U32>(arg2, 8, value4);
    word0 = arg1;
    if (value2) {
        word1 = U32(load<U8>((value3 + value5), 0u)) & 1u;
        goto done83;
    }
    word1 = 0u;
done83:;
    store<U8>(word0, 908, word1);
    if (value4 == value7) goto done33;
    recordwriters2536(arg2, (arg1 + 912u));
    value8 = load<U32>(arg2, 8);
    value7 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value7 == value8) goto done33;
        value5 = load<U32>(arg2, 0);
        value6 = 0u;
        value3 = value8 + 1u;
        word0 = value3;
        if (word0 <= value7) goto done86;
        value3 = value8;
        goto done84;
    }
    if ((value7 + (value8 ^ 4294967295u)) < 2u) goto done33;
    value6 = 0u;
    store<U32>(arg2, 12, 0u);
    value3 = value8 + 1u;
    value5 = load<U32>(arg2, 0);
    value2 = value8 + 2u;
    word0 = value2;
    if (word0 > value7) goto done84;
    store<U32>(arg2, 8, value2);
    value3 = load<S8>((value3 + value5), 0u);
    value6 = value3 & 127u;
    if (S32(value3) >= 0) {
        value3 = value2;
        goto done84;
    }
    if (!(value2 != value7)) {
        value3 = value2;
        goto done84;
    done86:;
        store<U32>(arg2, 8, value3);
        value2 = load<S8>((value5 + value8), 0u);
        value6 = value2 & 127u;
        if (S32(value2) >= 0) goto done84;
        if (value3 == value7) goto done84;
        value4 = 0u;
        value2 = value8 + 2u;
        word1 = value2;
        if (value7 < word1) {
            value2 = value3;
            goto done89;
        }
        store<U32>(arg2, 8, value2);
        value4 = U32(load<U8>((value3 + value5), 0u));
    done89:;
        value6 = ((value4 & 127u) << 7) | value6;
        if (S32(S8(value4)) >= 0) {
            value3 = value2;
            goto done84;
        }
        if (value2 == value7) {
            value3 = value2;
            goto done84;
        }
        value4 = 0u;
        value3 = value2 + 1u;
        word1 = value3;
        if (value7 < word1) {
            value3 = value2;
            goto done93;
        }
        store<U32>(arg2, 8, value3);
        value4 = U32(load<U8>((value2 + value5), 0u));
    done93:;
        value6 = ((value4 & 127u) << 14) | value6;
        if (S32(S8(value4)) >= 0) goto done84;
        if (value3 == value7) goto done84;
        value4 = 0u;
        value2 = value3 + 1u;
        word1 = value2;
        if (value7 < word1) {
            value2 = value3;
            goto done95;
        }
        store<U32>(arg2, 8, value2);
        value4 = U32(load<U8>((value3 + value5), 0u));
    done95:;
        value6 = ((value4 & 127u) << 21) | value6;
        if (S32(S8(value4)) >= 0) {
            value3 = value2;
            goto done84;
        }
        if (value2 == value7) {
            value3 = value2;
            goto done84;
        }
        value4 = 0u;
        value3 = value2 + 1u;
        word1 = value3;
        if (value7 < word1) {
            value3 = value2;
            goto done99;
        }
        store<U32>(arg2, 8, value3);
        value4 = U32(load<U8>((value2 + value5), 0u));
    done99:;
        value6 = (value4 << 28) | value6;
        goto done84;
    }
    value9 = 0u;
    value3 = value8 + 3u;
    word1 = value3;
    if (value7 < word1) {
        value3 = value2;
        goto done101;
    }
    store<U32>(arg2, 8, value3);
    value9 = U32(load<U8>((value2 + value5), 0u));
done101:;
    value6 = ((value9 & 127u) << 7) | value6;
    if (S32(S8(value9)) >= 0) goto done84;
    if (value3 == value7) goto done84;
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value7 < word1) {
        value2 = value3;
        goto done103;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value5), 0u));
done103:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) {
        value3 = value2;
        goto done84;
    }
    if (value2 == value7) {
        value3 = value2;
        goto done84;
    }
    value3 = 0u;
    value4 = value2 + 1u;
    word1 = value4;
    if (value7 < word1) {
        value4 = value2;
        goto done107;
    }
    store<U32>(arg2, 8, value4);
    value3 = U32(load<U8>((value2 + value5), 0u));
done107:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) {
        value3 = value4;
        goto done84;
    }
    if (value4 == value7) {
        value3 = value4;
        goto done84;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    word1 = value3;
    if (value7 < word1) {
        value3 = value4;
        goto done111;
    }
    store<U32>(arg2, 8, value3);
    value2 = U32(load<U8>((value4 + value5), 0u));
done111:;
    value6 = (value2 << 28) | value6;
done84:;
    value2 = value7 - value3;
    value4 = U32(value2 < value6) ? value2 : value6;
    value2 = value4 + value3;
    store<U32>(arg2, 8, value2);
    word0 = arg1;
    if (value4) {
        word1 = U32(load<U8>((value3 + value5), 0u)) & 1u;
        goto done113;
    }
    word1 = 0u;
done113:;
    store<U8>(word0, 924, word1);
    if (value2 == value7) goto done33;
    value6 = 0u;
    value4 = value2 + 1u;
    word1 = value4;
    if (value7 < word1) {
        value3 = 0u;
        goto done114;
    }
    store<U32>(arg2, 8, value4);
    value9 = load<S8>((value2 + value5), 0u);
    value3 = value9 & 127u;
    if (S32(value9) >= 0) {
        value2 = value4;
        goto done114;
    }
    if (value4 == value7) {
        value2 = value4;
        goto done114;
    }
    value9 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value7 < word1) {
        value2 = value4;
        goto done118;
    }
    store<U32>(arg2, 8, value2);
    value9 = U32(load<U8>((value4 + value5), 0u));
done118:;
    value3 = ((value9 & 127u) << 7) | value3;
    if (S32(S8(value9)) >= 0) goto done114;
    if (value2 == value7) goto done114;
    value9 = 0u;
    value4 = value2 + 1u;
    word1 = value4;
    if (value7 < word1) {
        value4 = value2;
        goto done120;
    }
    store<U32>(arg2, 8, value4);
    value9 = U32(load<U8>((value2 + value5), 0u));
done120:;
    value3 = ((value9 & 127u) << 14) | value3;
    if (S32(S8(value9)) >= 0) {
        value2 = value4;
        goto done114;
    }
    if (value4 == value7) {
        value2 = value4;
        goto done114;
    }
    value2 = 0u;
    value9 = value4 + 1u;
    if (value7 < value9) {
        value9 = value4;
        goto done124;
    }
    store<U32>(arg2, 8, value9);
    value2 = U32(load<U8>((value4 + value5), 0u));
done124:;
    value3 = ((value2 & 127u) << 21) | value3;
    if (S32(S8(value2)) >= 0) {
        value2 = value9;
        goto done114;
    }
    if (value7 == value9) {
        value2 = value9;
        goto done114;
    }
    value4 = 0u;
    value2 = value9 + 1u;
    word1 = value2;
    if (value7 < word1) {
        value2 = value9;
        goto done128;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value5 + value9), 0u));
done128:;
    value3 = (value4 << 28) | value3;
done114:;
    value4 = value7 - value2;
    value3 = U32(value3 > value4) ? value4 : value3;
    value4 = value3 + value2;
    store<U32>(arg2, 8, value4);
    word0 = arg1;
    if (value3) {
        word1 = U32(load<U8>((value2 + value5), 0u)) & 1u;
        goto done130;
    }
    word1 = 0u;
done130:;
    store<U8>(word0, 926, word1);
    if (value4 == value7) goto done33;
    value4 = arg1 + 964u;
    value5 = arg1 + 962u;
    value9 = arg1 + 956u;
    value8 = arg1 + 954u;
    value6 = arg1 + 952u;
    value7 = arg1 + 950u;
    value11 = arg1 + 944u;
    value12 = arg1 + 942u;
    value13 = arg1 + 940u;
    value14 = arg1 + 930u;
    recordwriters597(arg2, (arg1 + 928u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done131;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done131:;
    recordwriters597(arg2, value14);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done133;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done133:;
    recordwriters597(arg2, (arg1 + 932u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done135;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done135:;
    recordwriters597(arg2, (arg1 + 934u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done137;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done137:;
    recordwriters597(arg2, (arg1 + 936u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done139;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done139:;
    recordwriters597(arg2, (arg1 + 938u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done141;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done141:;
    recordwriters597(arg2, value13);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done143;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done143:;
    recordwriters597(arg2, value12);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done145;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done145:;
    recordwriters597(arg2, value11);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done147;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done147:;
    recordwriters597(arg2, (arg1 + 946u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done149;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done149:;
    recordwriters597(arg2, (arg1 + 948u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done151;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done151:;
    recordwriters597(arg2, value7);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done153;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done153:;
    recordwriters597(arg2, value6);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done155;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done155:;
    recordwriters597(arg2, value8);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done157;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done157:;
    recordwriters597(arg2, value9);
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done159;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done159:;
    recordwriters597(arg2, (arg1 + 958u));
    value2 = load<U32>(arg2, 8);
    value3 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (value2 != value3) goto done161;
        goto done33;
    }
    if ((value3 + (value2 ^ 4294967295u)) < 2u) goto done33;
done161:;
    recordwriters597(arg2, (arg1 + 960u));
    arg1 = load<U32>(arg2, 8);
    value2 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (arg1 != value2) goto done163;
        goto done33;
    }
    if ((value2 + (arg1 ^ 4294967295u)) < 2u) goto done33;
done163:;
    recordwriters597(arg2, value5);
    arg1 = load<U32>(arg2, 8);
    value2 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 12)) {
        if (arg1 != value2) goto done165;
        goto done33;
    }
    if ((value2 + (arg1 ^ 4294967295u)) < 2u) goto done33;
done165:;
    recordwriters597(arg2, value4);
done33:;
    clientmem::popframe(value10, 64);
}

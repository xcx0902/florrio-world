#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 379
F64 values379(F64 input) {
    F64 value1 = 0, decimal0;
    U64 value2 = 0;
    U32 value3 = 0;
    value2 = __builtin_bit_cast(U64, input);
    value3 = (U32((value2 >> (52ull & 63)))) & 2047u;
    if (value3 <= 1074u) {
        if (value3 <= 1021u) {
            return (input * 0.0);
        }
        input = U32(S64(value2) >= S64(0ull)) ? input : (-input);
        decimal0 = input + 4503599627370496.0;
        value1 = (decimal0 + (-4503599627370496.0)) - input;
        if (value1 > 0.5) {
            decimal0 = (input + value1) + -1.0;
            goto done4;
        }
        input = input + value1;
        decimal0 = input;
        if (!U32(value1 <= -0.5)) goto done4;
        decimal0 = input + 1.0;
    done4:;
        input = decimal0;
        decimal0 = U32(S64(value2) >= S64(0ull)) ? decimal0 : (-input);
        goto done2;
    }
    decimal0 = input;
done2:;
    return decimal0;
}

// 原函式 388
F64 nextfloat(F64 arg1, F64 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, wide0;
    U32 word0;
    word0 = (U64(__builtin_bit_cast(U64, arg2)) & 9223372036854775807ull) < 9218868437227405313ull;
    word0 = !U32(word0 & U32((U64(__builtin_bit_cast(U64, arg1)) & 9223372036854775807ull) <= 9218868437227405312ull));
    if (!(!word0)) {
        return (arg1 + arg2);
    }
    value2 = __builtin_bit_cast(U64, arg1);
    wide0 = value2;
    value3 = __builtin_bit_cast(U64, arg2);
    if (wide0 == value3) goto done3;
    value4 = value3 & 9223372036854775807ull;
    value5 = value2 & 9223372036854775807ull;
    wide0 = value5;
    if (!wide0) {
        if (!value4) goto done3;
        wide0 = (value3 & 9223372036854775808ull) | 1ull;
        goto done4;
    }
    wide0 = value2 - 1ull;
    if (!U32(U32(S64((value2 ^ value3)) >= S64(0ull)) & U32(value4 >= value5))) goto done4;
    wide0 = value2 + 1ull;
done4:;
    arg2 = __builtin_bit_cast(F64, wide0);
done3:;
    return arg2;
}

// 原函式 434
U32 values434(U32 input) {
    return 0u;
}

// 原函式 453
F64 values453(F64 arg1, F64 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, wide0;
    U32 value6 = 0, value7 = 0, word0;
    value4 = __builtin_bit_cast(U64, arg2);
    value3 = value4 << (1ull & 63);
    if (!value3) goto done3;
    if ((value4 & 9223372036854775807ull) > 9218868437227405312ull) goto done3;
    value5 = __builtin_bit_cast(U64, arg1);
    value6 = (U32((value5 >> (52ull & 63)))) & 2047u;
    word0 = value6;
    if (!(word0 != 2047u)) {
    done3:;
        arg1 = arg1 * arg2;
        return (arg1 / arg1);
    }
    value2 = value5 << (1ull & 63);
    if (value3 >= value2) {
        return (U32(value2 == value3) ? (arg1 * 0.0) : arg1);
    }
    value7 = (U32((value4 >> (52ull & 63)))) & 2047u;
    if (!value6) {
        value6 = 0u;
        value2 = value5 << (12ull & 63);
        if (S64(value2) >= S64(0ull)) {
            do {
                --value6;
                value2 = value2 << (1ull & 63);
                wide0 = value2;
            } while (S64(wide0) >= S64(0ull));
        }
        wide0 = value5 << ((U64((1u - value6))) & 63);
        goto done5;
    }
    wide0 = (value5 & 4503599627370495ull) | 4503599627370496ull;
done5:;
    value2 = wide0;
    if (!value7) {
        value7 = 0u;
        value3 = value4 << (12ull & 63);
        if (S64(value3) >= S64(0ull)) {
            do {
                --value7;
                value3 = value3 << (1ull & 63);
                wide0 = value3;
            } while (S64(wide0) >= S64(0ull));
        }
        wide0 = value4 << ((U64((1u - value7))) & 63);
        goto done9;
    }
    wide0 = (value4 & 4503599627370495ull) | 4503599627370496ull;
done9:;
    value4 = wide0;
    if (S32(value6) > S32(value7)) {
        do {
            value3 = value2 - value4;
            if (S64(value3) < S64(0ull)) goto done15;
            value2 = value3;
            if (value2 != 0ull) goto done15;
            return (arg1 * 0.0);
        done15:;
            value2 = value2 << (1ull & 63);
            --value6;
            word0 = value6;
        } while (S32(word0) > S32(value7));
        value6 = value7;
    }
    value3 = value2 - value4;
    if (S64(value3) < S64(0ull)) goto done16;
    value2 = value3;
    if (value2 != 0ull) goto done16;
    return (arg1 * 0.0);
done16:;
    if (value2 > 4503599627370495ull) {
        value3 = value2;
        goto done17;
    }
    do {
        --value6;
        value7 = U32(value2 < 2251799813685248ull);
        value3 = value2 << (1ull & 63);
        value2 = value3;
        wide0 = value2;
    } while (value7);
done17:;
    value2 = value5 & 9223372036854775808ull;
    if (S32(value6) > 0) {
        wide0 = (value3 - 4503599627370496ull) | (U64(value6) << (52ull & 63));
        goto done20;
    }
    wide0 = value3 >> ((U64((1u - value6))) & 63);
done20:;
    return (__builtin_bit_cast(F64, (wide0 | value2)));
}

// 原函式 460
F64 values460(U32 input) {
    return recordreaders667(input, 0u);
}

// 原函式 461
U32 values461(U32 input) {
    return 1u;
}

// 原函式 494
U32 values494(U32 arg1, U32 arg2, U32 arg3) {
    return 0u;
}

// 原函式 529
U32 values529(F64 arg1, F64 arg2, F64 arg3, F64 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    F64 value7 = 0, decimal0;
    F64 rootvalue;
    F32 value8 = 0, value9 = 0, real0, real1;
    value7 = arg1 - arg3;
    decimal0 = value7;
    if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) {
        value5 = 1u;
        if ((__builtin_fabs((arg2 - arg4))) < 1.1920928955078125e-07) goto done2;
    }
    value9 = F32(arg1);
    word0 = __builtin_fabsf(value9) <= 6.103515625e-05f;
    value8 = F32(arg3);
    real1 = value8;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, value9);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, value8);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    value9 = F32(arg2);
    word0 = __builtin_fabsf(value9) <= 6.103515625e-05f;
    value8 = F32(arg4);
    real1 = value8;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, value9);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, value8);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    decimal0 = value7 * value7;
    value7 = arg2 - arg4;
    rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
    value7 = U32(arg1 > arg3) ? arg3 : arg1;
    value7 = U32(arg2 < value7) ? arg2 : value7;
    value7 = -(U32(arg4 < value7) ? arg4 : value7);
    arg1 = U32(arg1 < arg3) ? arg3 : arg1;
    arg1 = U32(arg1 < arg2) ? arg2 : arg1;
    arg1 = U32(arg1 < arg4) ? arg4 : arg1;
    arg1 = U32(arg1 < value7) ? value7 : arg1;
    value8 = F32((rootvalue + arg1));
    value9 = F32(arg1);
    real0 = value9;
    if (__builtin_fabsf(real0) <= 4.76837158203125e-07f) {
        value5 = 1u;
        if (__builtin_fabsf(value8) <= 4.76837158203125e-07f) goto done2;
    }
    value5 = __builtin_bit_cast(U32, value9);
    value4 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = __builtin_bit_cast(U32, value8);
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = U32(U32(S32(value4) < S32((value5 + 8u))) & U32(S32(value5) < S32((value4 + 8u))));
done2:;
    return value5;
}

// 原函式 537
U32 values537(U32 arg1, U32 arg2) {
    return 0u;
}

// 原函式 553
U32 values553(U32 arg1, U32 arg2) {
    return values1730(arg1, arg2);
}

// 原函式 554
U32 values554(F32 arg1, F32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, decimal0;
    F64 magnitude;
    F32 value11 = 0;
    value7 = F64(arg1) - F64(arg3);
    decimal0 = value7;
    if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) {
        value5 = 1u;
        if ((__builtin_fabs((F64(arg2) - F64(arg4)))) < 1.1920928955078125e-07) goto done2;
    }
    word0 = __builtin_fabsf(arg1) <= 6.103515625e-05f;
    if (!U32(word0 & U32(__builtin_fabsf(arg3) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, arg1);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, arg3);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    word0 = __builtin_fabsf(arg2) <= 6.103515625e-05f;
    if (!U32(word0 & U32(__builtin_fabsf(arg4) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, arg2);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, arg4);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    decimal0 = value7 * value7;
    value7 = F64(arg2) - F64(arg4);
    value11 = U32(arg1 > arg3) ? arg3 : arg1;
    value11 = U32(arg2 < value11) ? arg2 : value11;
    value11 = -(U32(arg4 < value11) ? arg4 : value11);
    arg1 = U32(arg1 < arg3) ? arg3 : arg1;
    arg1 = U32(arg1 < arg2) ? arg2 : arg1;
    arg1 = U32(arg1 < arg4) ? arg4 : arg1;
    arg1 = U32(arg1 < value11) ? value11 : arg1;
    value8 = F64(arg1);
    value9 = (__builtin_sqrt((decimal0 + (value7 * value7)))) + value8;
    value7 = __builtin_fabs(value9);
    value10 = __builtin_fabs(value8);
    decimal0 = value10;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done6;
    if (!U32(value7 < 3.4028234663852886e+38)) goto done6;
    value5 = __builtin_bit_cast(U32, arg1);
    value4 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = __builtin_bit_cast(U32, F32(value9));
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    return U32(U32(S32(value4) < S32((value5 + 16u))) & U32(S32(value5) < S32((value4 + 16u))));
done6:;
    magnitude = __builtin_fabs((value8 - value9));
    value5 = U32((magnitude / (U32(value7 > value10) ? value7 : value10)) < 1.9073486328125e-06);
done2:;
    return value5;
}

// 原函式 564
U32 values564(U32 arg1, U32 arg2) {
    return values1724(arg1, arg2);
}

// 原函式 584
U32 values584(U32 arg1, U32 arg2) {
    return 1u;
}

// 原函式 590
F32 values590(U32 input) {
    return 2500.0f;
}

// 原函式 602
U32 values602(U32 arg1, U32 arg2) {
    return (values1730(arg1, arg2) ^ 1u);
}

// 原函式 617
U32 values617(U32 arg1, U32 arg2) {
    return (values1724(arg1, arg2) ^ 1u);
}

// 原函式 618
U32 values618(U32 input) {
    return recordreaders638(input, 6579936u);
}

// 原函式 631
U32 values631(U32 input) {
    return recordreaders638(input, 6579928u);
}

// 原函式 645
F32 values645(U32 input) {
    return 1500.0f;
}

// 原函式 654
F32 values654(U32 input) {
    return 50.0f;
}

// 原函式 656
F32 values656(U32 input) {
    return 10.0f;
}

// 原函式 670
F32 values670(U32 input) {
    return 25.0f;
}

// 原函式 671
F32 values671(U32 input) {
    return 500.0f;
}

// 原函式 687
F32 values687(U32 input) {
    return 30.0f;
}

// 原函式 690
F32 values690(U32 input) {
    return 1000.0f;
}

// 原函式 692
U32 values692(U32 arg1, U32 arg2) {
    return arg2;
}

// 原函式 711
F32 values711(F64 input) {
    F64 value1 = 0, decimal0;
    input = input * input;
    value1 = input * input;
    decimal0 = (input * value1) * ((input * 2.439044879627741e-05) + -0.001388676377460993);
    return (F32((decimal0 + ((value1 * 0.04166662332373906) + ((input * -0.499999997251031) + 1.0)))));
}

// 原函式 712
F32 values712(F64 input) {
    F64 value1 = 0, value2 = 0, decimal0;
    value1 = input * input;
    value2 = value1 * input;
    decimal0 = (value2 * (value1 * value1)) * ((value1 * 2.718311493989822e-06) + -0.00019839334836096632);
    return (F32((decimal0 + ((value2 * ((value1 * 0.008333329385889463) + -0.16666666641626524)) + input))));
}

// 原函式 722
F32 values722(U32 input) {
    return 0.0f;
}

// 原函式 740
F32 values740(U32 input) {
    return 100.0f;
}

// 原函式 742
U32 values742(U32 input) {
    return 4u;
}

// 原函式 748
U32 values748(U32 input) {
    input = input & 74u;
    if (input) {
        if (input == 64u) {
            return 8u;
        }
        if (input != 8u) goto done2;
        return 16u;
    }
    return 0u;
done2:;
    return 10u;
}

// 原函式 749
F32 values749(U32 input) {
    return 2000.0f;
}

// 原函式 798
F32 values798(U32 input) {
    return 20.0f;
}

// 原函式 799
F64 values799(F64 arg1, U32 arg2) {
    if (S32(arg2) >= 1024) {
        arg1 = arg1 * 8.98846567431158e+307;
        if (arg2 < 2047u) {
            arg2 = arg2 - 1023u;
            goto done2;
        }
        arg1 = arg1 * 8.98846567431158e+307;
        arg2 = U32(U32(U32(S32(arg2) < 3069) ? arg2 : 3069u) - 2046u);
        goto done2;
    }
    if (S32(arg2) > (-1023)) goto done2;
    arg1 = arg1 * 2.004168360008973e-292;
    if (arg2 > 4294965304u) {
        arg2 = arg2 + 969u;
        goto done2;
    }
    arg1 = arg1 * 2.004168360008973e-292;
    arg2 = U32(U32(U32(S32(arg2) > (-2960)) ? arg2 : 4294964336u) + 1938u);
done2:;
    return (arg1 * (__builtin_bit_cast(F64, ((U64((arg2 + 1023u))) << (52ull & 63)))));
}

// 原函式 812
U32 values812(U32 input) {
    return recordreaders638(input, 6579764u);
}

// 原函式 818
F64 values818(F64 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5) {
    U32 value5 = 0, value6 = 0, word0, word4;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F64 decimal1, decimal2;
    F32 value13 = 0, value14 = 0, value15 = 0, real1;
    value14 = F32(arg1);
    word0 = __builtin_fabsf(value14) <= 1.1920928955078125e-07f;
    value13 = F32(arg5);
    real1 = value13;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        value9 = -1.0;
        value5 = __builtin_bit_cast(U32, value14);
        value6 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word0 = value6;
        value5 = __builtin_bit_cast(U32, value13);
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        if (S32(word0) >= S32((value5 + 2u))) goto done2;
        if (S32(value5) >= S32((value6 + 2u))) goto done2;
    }
    value9 = -1.0;
    if (!values1143(F32(arg3), F32(arg2), F32(arg4))) goto done2;
    value7 = arg4 - arg3;
    value8 = __builtin_fabs(value7);
    value10 = __builtin_fabs((arg5 - arg5));
    value10 = (U32(value8 > value10) ? value8 : value10) * 0.001;
    value7 = (arg2 - arg3) / value7;
    word4 = value7 < 8.881784197001252e-16;
    value7 = word4 ? 0.0 : (U32(value7 > 0.9999999999999991) ? 1.0 : value7);
    value12 = 1.0 - value7;
    value11 = __builtin_fabs(arg3);
    value8 = __builtin_fabs(arg5);
    decimal1 = value12 * (U32(value8 < value11) ? value11 : value8);
    value11 = __builtin_fabs(arg4);
    value8 = decimal1 + ((U32(value8 < value11) ? value11 : value8) * value7);
    value8 = U32(value8 < value10) ? value10 : value8;
    value13 = F32(value8);
    arg1 = arg1 - arg5;
    decimal2 = arg1 * arg1;
    arg1 = arg2 - ((value12 * arg3) + (value7 * arg4));
    value14 = F32((value8 + (__builtin_sqrt((decimal2 + (arg1 * arg1))))));
    value15 = (value13 - value13) * value14;
    if (value15 != value15) goto done2;
    if (!U32(__builtin_fabsf(value13) <= 9.5367431640625e-07f)) goto done4;
    if (!U32(__builtin_fabsf(value14) <= 9.5367431640625e-07f)) goto done4;
    return value7;
done4:;
    value5 = __builtin_bit_cast(U32, value14);
    value6 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = __builtin_bit_cast(U32, value13);
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value9 = U32(S32(value5) < S32((value6 + 16u))) ? (U32(S32(value6) < S32((value5 + 16u))) ? value7 : -1.0) : -1.0;
done2:;
    return value9;
}

// 原函式 819
F64 values819(F64 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5) {
    U32 value5 = 0, value6 = 0, word0, word4;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F64 decimal1;
    F32 value13 = 0, value14 = 0, value15 = 0, real1;
    value14 = F32(arg2);
    word0 = __builtin_fabsf(value14) <= 1.1920928955078125e-07f;
    value13 = F32(arg5);
    real1 = value13;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f))) {
        value9 = -1.0;
        value5 = __builtin_bit_cast(U32, value14);
        value6 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word0 = value6;
        value5 = __builtin_bit_cast(U32, value13);
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        if (S32(word0) >= S32((value5 + 2u))) goto done2;
        if (S32(value5) >= S32((value6 + 2u))) goto done2;
    }
    value9 = -1.0;
    if (!values1143(F32(arg3), F32(arg1), F32(arg4))) goto done2;
    value7 = __builtin_fabs((arg5 - arg5));
    value8 = arg4 - arg3;
    value10 = __builtin_fabs(value8);
    value10 = (U32(value7 > value10) ? value7 : value10) * 0.001;
    value7 = (arg1 - arg3) / value8;
    word4 = value7 < 8.881784197001252e-16;
    value7 = word4 ? 0.0 : (U32(value7 > 0.9999999999999991) ? 1.0 : value7);
    value12 = 1.0 - value7;
    value8 = __builtin_fabs(arg5);
    value11 = __builtin_fabs(arg3);
    decimal1 = value12 * (U32(value8 > value11) ? value8 : value11);
    value11 = __builtin_fabs(arg4);
    value8 = decimal1 + ((U32(value8 > value11) ? value8 : value11) * value7);
    value8 = U32(value8 < value10) ? value10 : value8;
    value13 = F32(value8);
    arg2 = arg2 - arg5;
    arg1 = arg1 - ((value12 * arg3) + (value7 * arg4));
    value14 = F32((value8 + (__builtin_sqrt(((arg2 * arg2) + (arg1 * arg1))))));
    value15 = (value13 - value13) * value14;
    if (value15 != value15) goto done2;
    if (!U32(__builtin_fabsf(value13) <= 9.5367431640625e-07f)) goto done4;
    if (!U32(__builtin_fabsf(value14) <= 9.5367431640625e-07f)) goto done4;
    return value7;
done4:;
    value5 = __builtin_bit_cast(U32, value14);
    value6 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = __builtin_bit_cast(U32, value13);
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value9 = U32(S32(value5) < S32((value6 + 16u))) ? (U32(S32(value6) < S32((value5 + 16u))) ? value7 : -1.0) : -1.0;
done2:;
    return value9;
}

// 原函式 823
F32 values823(U32 arg1, U32 arg2) {
    return 0.20000000298023224f;
}

// 原函式 905
F32 values905(F32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value6 = __builtin_bit_cast(U32, arg2);
    value4 = value6 << 1;
    if (!value4) goto done3;
    if ((value6 & 2147483647u) > 2139095040u) goto done3;
    value7 = __builtin_bit_cast(U32, arg1);
    value3 = (value7 >> 23) & 255u;
    word0 = value3;
    if (!(word0 != 255u)) {
    done3:;
        arg1 = arg1 * arg2;
        return (arg1 / arg1);
    }
    value2 = value7 << 1;
    if (value4 >= value2) {
        return (U32(value2 == value4) ? (arg1 * 0.0f) : arg1);
    }
    value5 = (value6 >> 23) & 255u;
    if (!value3) {
        value3 = 0u;
        value2 = value7 << 9;
        if (S32(value2) >= 0) {
            do {
                --value3;
                value2 = value2 << 1;
                word0 = value2;
            } while (S32(word0) >= 0);
        }
        word0 = value7 << ((1u - value3) & 31);
        goto done5;
    }
    word0 = (value7 & 8388607u) | 8388608u;
done5:;
    value2 = word0;
    if (!value5) {
        value5 = 0u;
        value4 = value6 << 9;
        if (S32(value4) >= 0) {
            do {
                --value5;
                value4 = value4 << 1;
                word0 = value4;
            } while (S32(word0) >= 0);
        }
        word0 = value6 << ((1u - value5) & 31);
        goto done9;
    }
    word0 = (value6 & 8388607u) | 8388608u;
done9:;
    value6 = word0;
    if (S32(value3) > S32(value5)) {
        do {
            value4 = value2 - value6;
            if (S32(value4) < 0) goto done15;
            value2 = value4;
            if (value2) goto done15;
            return (arg1 * 0.0f);
        done15:;
            value2 = value2 << 1;
            --value3;
            word0 = value3;
        } while (S32(word0) > S32(value5));
        value3 = value5;
    }
    value4 = value2 - value6;
    if (S32(value4) < 0) goto done16;
    value2 = value4;
    if (value2) goto done16;
    return (arg1 * 0.0f);
done16:;
    if (value2 > 8388607u) {
        value4 = value2;
        goto done17;
    }
    do {
        --value3;
        value5 = U32(value2 < 4194304u);
        value4 = value2 << 1;
        value2 = value4;
        word0 = value2;
    } while (value5);
done17:;
    value2 = value7 & 2147483648u;
    if (S32(value3) > 0) {
        word0 = (value4 - 8388608u) | (value3 << 23);
        goto done20;
    }
    word0 = value4 >> ((1u - value3) & 31);
done20:;
    return (__builtin_bit_cast(F32, (word0 | value2)));
}

// 原函式 910
U32 values910(U64 arg1, U64 arg2, U64 arg3, U64 arg4) {
    U32 value4 = 0, word0;
    U64 value5 = 0, value6 = 0;
    value4 = 1u;
    value5 = arg2 & 9223372036854775807ull;
    word0 = U32(value5 == 9223090561878065152ull) ? U32(arg1 != 0ull) : U32(value5 > 9223090561878065152ull);
    if (word0) goto done2;
    value6 = arg4 & 9223372036854775807ull;
    word0 = U32(value6 == 9223090561878065152ull) ? U32(arg3 != 0ull) : U32(value6 > 9223090561878065152ull);
    if (word0) goto done2;
    if (!((arg1 | arg3) | (value5 | value6))) {
        return 0u;
    }
    if (S64((arg2 & arg4)) >= S64(0ull)) {
        value4 = 4294967295u;
        if (U32(arg2 == arg4) ? U32(arg1 < arg3) : U32(S64(arg2) < S64(arg4))) goto done2;
        return U32(((arg1 ^ arg3) | (arg2 ^ arg4)) != 0ull);
    }
    value4 = 4294967295u;
    if (U32(arg2 == arg4) ? U32(arg1 > arg3) : U32(S64(arg2) > S64(arg4))) goto done2;
    value4 = U32(((arg1 ^ arg3) | (arg2 ^ arg4)) != 0ull);
done2:;
    return value4;
}

// 原函式 916
U32 values916(U32 input) {
    return 3u;
}

// 原函式 920
U32 values920(U32 input) {
    return recordreaders638(input, 6580000u);
}

// 原函式 922
U32 values922(U32 input) {
    return recordreaders638(input, 6579992u);
}

// 原函式 924
F32 values924(F64 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, decimal1, decimal2;
    value2 = arg1 * arg1;
    value3 = value2 * arg1;
    value4 = value2 * value2;
    decimal2 = value4 * ((value2 * 0.009465647849436732) + 0.002974357433599673);
    decimal1 = (value3 * value4) * (decimal2 + ((value2 * 0.024528318116654728) + 0.05338123784456704));
    arg1 = decimal1 + ((value3 * ((value2 * 0.13339200271297674) + 0.3333313950307914)) + arg1);
    return (F32((arg2 ? (-1.0 / arg1) : arg1)));
}

// 原函式 932
U32 values932(U32 arg1, U32 arg2) {
    return ((arg1 + (arg2 << 4)) + 8u);
}

// 原函式 976
U32 values976(U32 arg1, U32 arg2, U32 arg3) {
    return indirect1741(arg1, arg2, arg3, 220u, 221u);
}

// 原函式 993
F32 values993(U32 input) {
    return 5.0f;
}

// 原函式 995
F32 values995(U32 input) {
    return 40.0f;
}

// 原函式 1001
F32 values1001(U32 input) {
    return 4000.0f;
}

// 原函式 1002
F32 values1002(U32 input) {
    return 5000.0f;
}

// 原函式 1004
F32 values1004(U32 input) {
    return 10000.0f;
}

// 原函式 1005
F64 values1005(F64 arg1, F64 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, decimal1, decimal2, decimal4;
    F64 decimal6;
    value2 = arg1 * arg1;
    value3 = value2 * 0.5;
    value4 = 1.0 - value3;
    decimal1 = (1.0 - value4) - value3;
    value3 = value2 * value2;
    decimal6 = value2 * (-1.1359647557788195e-11);
    decimal4 = (value3 * value3) * ((value2 * (decimal6 + 2.087572321298175e-09)) + -2.7557314351390663e-07);
    decimal2 = value2 * ((value2 * ((value2 * ((value2 * 2.480158728947673e-05) + -0.001388888888887411)) + 0.0416666666666666)) + decimal4);
    return (value4 + (decimal1 + (decimal2 - (arg1 * arg2))));
}

// 原函式 1006
F64 values1006(F64 arg1, F64 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal0;
    value3 = arg1 * arg1;
    decimal0 = (value3 * (value3 * value3)) * ((value3 * 1.58969099521155e-10) + -2.5050760253406863e-08);
    value5 = decimal0 + ((value3 * ((value3 * 2.7557313707070068e-06) + -0.0001984126982985795)) + 0.00833333333332249);
    value4 = value3 * arg1;
    if (!arg3) {
        return ((value4 * ((value3 * value5) + -0.16666666666666632)) + arg1);
    }
    return (arg1 - (((value3 * ((arg2 * 0.5) - (value5 * value4))) - arg2) + (value4 * 0.16666666666666632)));
}

// 原函式 1042
U32 values1042(U32 input) {
    return 2u;
}

// 原函式 1088
F32 values1088(U32 input) {
    return 3500.0f;
}

// 原函式 1089
F32 values1089(U32 input) {
    return 15.0f;
}

// 原函式 1109
U32 values1109(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    value3 = arg2 - arg1;
    if (arg1 != arg2) {
        word0 = buffers447(arg3, arg1, value3);
    }
    return (arg3 + value3);
}

// 原函式 1111
U32 values1111(U32 input) {
    return 2147483647u;
}

// 原函式 1112
U32 values1112(U32 input) {
    return 127u;
}

// 原函式 1143
U32 values1143(F32 arg1, F32 arg2, F32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    F32 magnitude;
    F32 magnitude2;
    if (arg1 <= arg3) {
        magnitude = __builtin_fabsf(arg2);
        if (!U32(__builtin_fabsf(arg1) <= 1.1920928955078125e-07f)) goto done5;
        if (!U32(magnitude <= 1.1920928955078125e-07f)) goto done5;
        if (!((arg2 + 2.384185791015625e-07f) > arg1)) {
            goto done2;
        done5:;
            value4 = __builtin_bit_cast(U32, arg2);
            word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 2u;
            value4 = __builtin_bit_cast(U32, arg1);
            if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
        }
        if (!U32(magnitude <= 1.1920928955078125e-07f)) goto done6;
        if (!U32(__builtin_fabsf(arg3) <= 1.1920928955078125e-07f)) goto done6;
        return U32((arg3 + 2.384185791015625e-07f) > arg2);
    done6:;
        value3 = __builtin_bit_cast(U32, arg3);
        word0 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3) + 2u;
        value3 = __builtin_bit_cast(U32, arg2);
        return U32(S32(word0) > S32(U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3)));
    }
    magnitude2 = __builtin_fabsf(arg2);
    if (!U32(magnitude2 <= 1.1920928955078125e-07f)) goto done8;
    if (!U32(__builtin_fabsf(arg1) <= 1.1920928955078125e-07f)) goto done8;
    if (!((arg1 + 2.384185791015625e-07f) > arg2)) {
        goto done2;
    done8:;
        value4 = __builtin_bit_cast(U32, arg1);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 2u;
        value4 = __builtin_bit_cast(U32, arg2);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
    }
    if (!U32(__builtin_fabsf(arg3) <= 1.1920928955078125e-07f)) goto done9;
    if (!U32(magnitude2 <= 1.1920928955078125e-07f)) goto done9;
    return U32((arg2 + 2.384185791015625e-07f) > arg3);
done9:;
    value3 = __builtin_bit_cast(U32, arg2);
    word0 = U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3) + 2u;
    value3 = __builtin_bit_cast(U32, arg3);
    value3 = U32(S32(word0) > S32(U32(U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3)));
done2:;
    return value3;
}

// 原函式 1162
U32 values1162(F32 arg1, F32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, real0, real1;
    if (arg2 < 0.0f) goto done2;
    if (arg1 < 0.0f) goto done2;
    if (arg3 > arg4) goto done2;
    value8 = arg4 - arg2;
    value9 = arg1 + arg3;
    arg1 = arg1 + arg2;
    real0 = arg1;
    arg2 = arg4 - arg3;
    real1 = arg2;
    if (real0 <= real1) goto done3;
    if ((__builtin_fabsf((arg1 - arg2))) <= 0.000244140625f) goto done3;
    value7 = 1u;
    value4 = __builtin_bit_cast(U32, arg1);
    if ((value4 & 8388607u) ? U32((value4 & 2139095040u) == 2139095040u) : 0u) goto done3;
    value5 = __builtin_bit_cast(U32, arg2);
    if ((value5 & 8388607u) ? U32((value5 & 2139095040u) == 2139095040u) : 0u) goto done3;
    value7 = U32(S32(value5) < 0) ? (0u - value5) : (value5 | 2147483648u);
    value4 = U32(S32(value4) < 0) ? (0u - value4) : (value4 | 2147483648u);
    value7 = U32(U32(U32(value4 < value7) ? (value7 - value4) : (value4 - value7)) > 4u);
done3:;
    if (value8 >= value9) goto done4;
    if ((__builtin_fabsf((value9 - value8))) <= 0.000244140625f) goto done4;
    value4 = 0u;
    value5 = __builtin_bit_cast(U32, value9);
    if ((value5 & 8388607u) ? U32((value5 & 2139095040u) == 2139095040u) : 0u) goto done2;
    value6 = __builtin_bit_cast(U32, value8);
    if ((value6 & 8388607u) ? U32((value6 & 2139095040u) == 2139095040u) : 0u) goto done2;
    value4 = U32(S32(value6) < 0) ? (0u - value6) : (value6 | 2147483648u);
    value5 = U32(S32(value5) < 0) ? (0u - value5) : (value5 | 2147483648u);
    value6 = U32(U32(U32(value4 > value5) ? (value4 - value5) : (value5 - value4)) > 4u);
done4:;
    value4 = 0u;
    if ((value6 | value7)) goto done2;
    value4 = U32(U32(arg3 <= value8) & U32(arg4 >= value9));
done2:;
    return value4;
}

// 原函式 1163
F32 values1163(F32 input) {
    U32 value1 = 0;
    F32 real0;
    if ((U32(__builtin_bit_cast(U32, input)) & 2147483647u) > 2139095040u) {
        return (input + 0.0f);
    }
    value1 = __builtin_bit_cast(U32, input);
    if ((value1 | 2147483648u) != 2147483648u) {
        real0 = __builtin_bit_cast(F32, (value1 - 1u));
        goto done3;
    }
    real0 = 0.0f;
done3:;
    return real0;
}

// 原函式 1187
U32 values1187(U32 input) {
    return U32(recordwriters1121(input, 0u, 16u, 4294967295ull));
}

// 原函式 1207
F32 values1207(U32 arg1, U32 arg2) {
    return 0.0f;
}

// 原函式 1277
F32 values1277(U32 input) {
    return 35.0f;
}

// 原函式 1303
F32 values1303(U32 input) {
    return 3000.0f;
}

// 原函式 1304
F32 values1304(U32 input) {
    return 1800.0f;
}

// 原函式 1311
U32 writeuptoeightdigits(U32 dest, U32 value) {
    if (value <= 9999u) return writeuptofourdigits(dest, value);
    const U32 high = udiv(value, 10000u);
    dest = writeuptofourdigits(dest, high);
    return writefourdigits(dest, value - high * 10000u);
}

// 原函式 1324
U64 values1324(U32 arg1, U32 arg2, U32 arg3) {
    return recordwriters1121(arg1, arg2, arg3, 18446744073709551615ull);
}

// 原函式 1328
U32 values1328(U32 input) {
    actions685((input + 8u));
    return input;
}

// 原函式 1335
F64 values1335(F64 input) {
    F64 decimal0, decimal2;
    decimal2 = input * ((input * ((input * 3.479331075960212e-05) + 0.0007915349942898145)) + -0.04005553450067941);
    decimal0 = ((input * ((input * (decimal2 + 0.20121253213486293)) + -0.3255658186224009)) + 0.16666666666666666) * input;
    decimal2 = (input * ((input * ((input * 0.07703815055590194) + -0.6882839716054533)) + 2.0209457602335057)) + -2.403394911734414;
    return (decimal0 / ((input * decimal2) + 1.0));
}

// 原函式 1338
U32 values1338(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    value5 = 287310080u;
    switch ((arg1 - 1u)) {
        case 0: goto done2;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done12;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done11;
        case 8: goto done3;
        case 9: goto done3;
        case 10: goto done3;
        case 11: goto done10;
        case 12: goto done3;
        case 13: goto done3;
        case 14: goto done9;
        case 15: goto done8;
        case 16: goto done3;
        case 17: goto done3;
        case 18: goto done3;
        case 19: goto done3;
        case 20: goto done3;
        case 21: goto done3;
        case 22: goto done3;
        case 23: goto done6;
        case 24: goto done3;
        case 25: goto done3;
        case 26: goto done3;
        case 27: goto done3;
        case 28: goto done3;
        case 29: goto done3;
        case 30: goto done3;
        case 31: goto done5;
        default: goto done3;
    }
done12:;
    return 304088064u;
done11:;
    if (!arg2) {
        return 318769153u;
    }
    if (arg2 != 224u) goto done3;
    if (arg3 != 28u) goto done3;
    if (arg4 != 3u) goto done3;
    value5 = 336660481u;
    if (arg5) goto done3;
    goto done2;
done10:;
    value5 = 353504258u;
    if (!arg2) goto done2;
    if (arg2 != 3840u) goto done14;
    if (arg3 != 240u) goto done14;
    if (arg4 != 15u) goto done14;
    if (!arg5) goto done2;
done14:;
    if (arg2 != 15u) goto done3;
    if (arg3 != 240u) goto done3;
    if (arg4 != 3840u) goto done3;
    value5 = 357698562u;
    if (arg5) goto done3;
    goto done2;
done9:;
    if (arg2) goto done7;
    return 353570562u;
done8:;
    if (arg2) goto done7;
    return 353701890u;
done7:;
    arg1 = arg3 == 992u;
    value6 = U32(arg1 & U32(arg2 == 31744u)) & U32(arg4 == 31u);
    if (value6) {
        value5 = 353570562u;
        if (!arg5) goto done2;
    }
    arg1 = U32(U32(arg2 == 31u) & arg1) & U32(arg4 == 31744u);
    if (arg1) {
        value5 = 357764866u;
        if (!arg5) goto done2;
    }
    if (arg2 != 3840u) goto done17;
    if (arg3 != 240u) goto done17;
    if (arg4 != 15u) goto done17;
    value5 = 355602434u;
    if (arg5 == 61440u) goto done2;
done17:;
    if (arg2 != 61440u) goto done18;
    if (arg3 != 3840u) goto done18;
    if (arg4 != 240u) goto done18;
    value5 = 356651010u;
    if (arg5 == 15u) goto done2;
done18:;
    if (arg2 != 15u) goto done19;
    if (arg3 != 240u) goto done19;
    if (arg4 != 3840u) goto done19;
    value5 = 359796738u;
    if (arg5 == 61440u) goto done2;
done19:;
    if (arg2 != 240u) goto done20;
    if (arg3 != 3840u) goto done20;
    if (arg4 != 61440u) goto done20;
    value5 = 360845314u;
    if (arg5 == 15u) goto done2;
done20:;
    value5 = 355667970u;
    if (value6 & U32(arg5 == 32768u)) goto done2;
    if (arg2 != 63488u) goto done21;
    if (arg3 != 1984u) goto done21;
    if (arg4 != 62u) goto done21;
    value5 = 356782082u;
    if (arg5 == 1u) goto done2;
done21:;
    value5 = 359862274u;
    if (arg1 & U32(arg5 == 32768u)) goto done2;
    if (arg2 != 62u) goto done22;
    if (arg3 != 1984u) goto done22;
    if (arg4 != 63488u) goto done22;
    value5 = 360976386u;
    if (arg5 == 1u) goto done2;
done22:;
    value5 = 353701890u;
    if (arg2 != 63488u) goto done23;
    if (arg3 != 2016u) goto done23;
    if (arg4 != 31u) goto done23;
    if (!arg5) goto done2;
done23:;
    if (arg2 != 31u) goto done24;
    if (arg3 != 2016u) goto done24;
    if (arg4 != 63488u) goto done24;
    value5 = 357896194u;
    if (!arg5) goto done2;
done24:;
    if (arg2 != 63u) goto done3;
    if (arg3 != 1984u) goto done3;
    if (arg4 != 63488u) goto done3;
    value5 = 353701890u;
    if (arg5) goto done3;
    goto done2;
done6:;
    value5 = 390076419u;
    if (!arg2) goto done2;
    if (arg2 == 16711680u) goto done2;
    if (arg2 != 255u) goto done4;
    return 386930691u;
done5:;
    if (arg2) goto done4;
    return 370546692u;
done4:;
    arg1 = U32(U32(arg2 == 16711680u) & U32(arg3 == 65280u)) & U32(arg4 == 255u);
    if (arg1) {
        value5 = 370546692u;
        if (!arg5) goto done2;
    }
    value6 = U32(U32(arg2 == 4278190080u) & U32(arg3 == 16711680u)) & U32(arg4 == 65280u);
    if (value6) {
        value5 = 371595268u;
        if (!arg5) goto done2;
    }
    value7 = U32(U32(arg2 == 255u) & U32(arg3 == 65280u)) & U32(arg4 == 16711680u);
    if (value7) {
        value5 = 374740996u;
        if (!arg5) goto done2;
    }
    value8 = U32(U32(arg2 == 65280u) & U32(arg3 == 16711680u)) & U32(arg4 == 4278190080u);
    if (value8) {
        value5 = 375789572u;
        if (!arg5) goto done2;
    }
    value5 = 372645892u;
    if (arg1 & U32(arg5 == 4278190080u)) goto done2;
    value5 = 373694468u;
    if (value6 & U32(arg5 == 255u)) goto done2;
    value5 = 376840196u;
    if (value7 & U32(arg5 == 4278190080u)) goto done2;
    value5 = 377888772u;
    if (value8 & U32(arg5 == 255u)) goto done2;
    if (arg2 != 1072693248u) goto done3;
    if (arg3 != 1047552u) goto done3;
    if (arg4 != 1023u) goto done3;
    value5 = 372711428u;
    if (arg5 == 3221225472u) goto done2;
done3:;
    value5 = 0u;
done2:;
    return value5;
}

// 原函式 1350
U32 values1350(U32 arg1, U32 arg2, U32 arg3) {
    return 4294967295u;
}

// 原函式 1354
U32 values1354(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1827(arg2, (arg1 + 8u), arg3));
}

// 原函式 1546
U32 values1546(U32 arg1, U32 arg2) {
    return 4294967295u;
}

// 原函式 1603
F32 values1603(U32 input) {
    return 26.5f;
}

// 原函式 1605
F32 values1605(U32 input) {
    return 75.0f;
}

// 原函式 1606
F32 values1606(U32 input) {
    return 3.0f;
}

// 原函式 1642
F32 values1642(U32 input) {
    return 30000.0f;
}

// 原函式 1647
F32 values1647(U32 input) {
    return 800.0f;
}

// 原函式 1648
U32 values1648(U32 input) {
    U32 value1 = 0, word0;
    word0 = 0u;
    value1 = (input >> 23) & 255u;
    if (value1 < 127u) goto done2;
    word0 = 2u;
    if (value1 > 150u) goto done2;
    word0 = 0u;
    value1 = 1u << ((150u - value1) & 31);
    if (((value1 - 1u) & input)) goto done2;
    word0 = (input & value1) ? 1u : 2u;
done2:;
    return word0;
}

// 原函式 1652
U32 moveifnonempty(U32 dest, U32 src, U32 length) {
    if (length) buffers447(dest, src, length);
    return dest;
}

// 原函式 1681
U32 values1681(U32 input) {
    return recordreaders638(input, 6579828u);
}

// 原函式 1682
U32 values1682(U32 input) {
    return recordreaders638(input, 6579836u);
}

// 原函式 1686
U32 values1686(U32 input) {
    return recordreaders638(input, 6579812u);
}

// 原函式 1687
U32 values1687(U32 input) {
    return recordreaders638(input, 6579820u);
}

// 原函式 1715
U64 values1715(U32 arg1, U32 arg2, U32 arg3) {
    return values1745(arg1, arg2, arg3);
}

// 原函式 1724
U32 values1724(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = indirect1723(arg1);
    return ((word0 ^ indirect1723(arg2)) ^ 1u);
}

// 原函式 1730
U32 values1730(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = indirect1727(arg1);
    return ((word0 ^ indirect1727(arg2)) ^ 1u);
}

// 原函式 1737
U32 values1737(U32 arg1, U32 arg2) {
    if (!arg1) {
        return 0u;
    }
    return recordwriters1330(arg1, arg2);
}

// 原函式 1745
U64 values1745(U32 arg1, U32 arg2, U32 arg3) {
    return recordwriters1121(arg1, arg2, arg3, 9223372036854775808ull);
}

// 原函式 1750
U32 values1750(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = recordreaders492(arg1, 0u, arg2);
    return (value2 ? (value2 - arg1) : arg2);
}

// 原函式 1794
U32 values1794(U32 arg1, U32 arg2) {
    return U32(recordwriters1121(arg1, arg2, 0u, 2147483648ull));
}

// 原函式 1822
U32 values1822(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1355((arg1 + 8u), arg2, 3u, arg3));
}

// 原函式 1826
U32 values1826(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1355(arg2, (arg1 + 8u), 3u, arg3));
}

// 原函式 1838
U32 values1838(F64 arg1, F64 arg2, F64 arg3, F64 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    F64 value7 = 0, decimal0;
    F64 rootvalue;
    F64 magnitude;
    F32 value8 = 0, value9 = 0, real1;
    value7 = arg1 - arg3;
    decimal0 = value7;
    if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) {
        value5 = 1u;
        if ((__builtin_fabs((arg2 - arg4))) < 1.1920928955078125e-07) goto done2;
    }
    value8 = F32(arg1);
    word0 = __builtin_fabsf(value8) <= 6.103515625e-05f;
    value9 = F32(arg3);
    real1 = value9;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, value8);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, value9);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    value8 = F32(arg2);
    word0 = __builtin_fabsf(value8) <= 6.103515625e-05f;
    value9 = F32(arg4);
    real1 = value9;
    if (!U32(word0 & U32(__builtin_fabsf(real1) <= 6.103515625e-05f))) {
        value5 = 0u;
        value4 = __builtin_bit_cast(U32, value8);
        value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        word0 = value6;
        value4 = __builtin_bit_cast(U32, value9);
        value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
        if (S32(word0) >= S32((value4 + 256u))) goto done2;
        if (S32(value4) >= S32((value6 + 256u))) goto done2;
    }
    decimal0 = value7 * value7;
    value7 = arg2 - arg4;
    rootvalue = __builtin_sqrt((decimal0 + (value7 * value7)));
    value7 = U32(arg1 > arg3) ? arg3 : arg1;
    value7 = U32(arg2 < value7) ? arg2 : value7;
    value7 = -(U32(arg4 < value7) ? arg4 : value7);
    arg1 = U32(arg1 < arg3) ? arg3 : arg1;
    arg1 = U32(arg1 < arg2) ? arg2 : arg1;
    arg1 = U32(arg1 < arg4) ? arg4 : arg1;
    arg1 = U32(arg1 < value7) ? value7 : arg1;
    arg3 = rootvalue + arg1;
    arg2 = __builtin_fabs(arg3);
    arg4 = __builtin_fabs(arg1);
    decimal0 = arg4;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done6;
    if (!U32(arg2 < 3.4028234663852886e+38)) goto done6;
    value5 = __builtin_bit_cast(U32, F32(arg1));
    value4 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    value5 = __builtin_bit_cast(U32, F32(arg3));
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    return U32(U32(S32(value4) < S32((value5 + 16u))) & U32(S32(value5) < S32((value4 + 16u))));
done6:;
    magnitude = __builtin_fabs((arg1 - arg3));
    value5 = U32((magnitude / (U32(arg2 > arg4) ? arg2 : arg4)) < 1.9073486328125e-06);
done2:;
    return value5;
}

// 原函式 1908
F64 values1908(F64 input) {
    F64 value1 = 0, value2 = 0, decimal0;
    U32 value3 = 0, value4 = 0;
    U64 value5 = 0, wide0;
    value5 = __builtin_bit_cast(U64, input);
    value3 = (U32((value5 >> (32ull & 63)))) & 2147483647u;
    if (value3 >= 2146435072u) {
        return (input + input);
    }
    value4 = 715094163u;
    if (value3 <= 1048575u) {
        value4 = 696219795u;
        decimal0 = input * 1.8014398509481984e+16;
        value5 = __builtin_bit_cast(U64, decimal0);
        value3 = (U32((value5 >> (32ull & 63)))) & 2147483647u;
        if (!value3) goto done3;
    }
    wide0 = (value5 & 9223372036854775808ull) | ((U64((udiv(value3, 3u) + value4))) << (32ull & 63));
    value2 = __builtin_bit_cast(F64, wide0);
    value1 = (value2 * value2) * (value2 / input);
    decimal0 = (value1 * (value1 * value1)) * ((value1 * 0.14599619288661245) + -0.758397934778766);
    decimal0 = (decimal0 + ((value1 * ((value1 * 1.6214297201053545) + -1.8849797954337717)) + 1.87595182427177)) * value2;
    wide0 = (U64(__builtin_bit_cast(U64, decimal0)) + 2147483648ull) & 18446744072635809792ull;
    value1 = __builtin_bit_cast(F64, wide0);
    input = input / (value1 * value1);
    input = (value1 * ((input - value1) / ((value1 + value1) + input))) + value1;
done3:;
    return input;
}

// 原函式 1909
F64 values1909(F64 input) {
    F64 value1 = 0, decimal0, decimal1, decimal2;
    U64 value2 = 0, wide2;
    U32 value3 = 0;
    value2 = __builtin_bit_cast(U64, input);
    value3 = (U32((value2 >> (32ull & 63)))) & 2147483647u;
    if (value3 >= 1072693248u) {
        if (!(U32(value2) | (value3 - 1072693248u))) {
            return (U32(S64(value2) >= S64(0ull)) ? 0.0 : 3.141592653589793);
        }
        return (0.0 / (input - input));
    }
    if (value3 <= 1071644671u) {
        decimal0 = 1.5707963267948966;
        if (value3 < 1012924417u) goto done4;
        decimal0 = 6.123233995736766e-17;
        return (((decimal0 - (input * (values1335((input * input))))) - input) + 1.5707963267948966);
    }
    if (S64(value2) < S64(0ull)) {
        input = (input + 1.0) * 0.5;
        value1 = __builtin_sqrt(input);
        decimal2 = value1 * values1335(input);
        input = 1.5707963267948966 - (value1 + (decimal2 + (-6.123233995736766e-17)));
        return (input + input);
    }
    input = (1.0 - input) * 0.5;
    value1 = __builtin_sqrt(input);
    decimal0 = value1 * values1335(input);
    decimal1 = input;
    wide2 = U64(__builtin_bit_cast(U64, value1)) & 18446744069414584320ull;
    input = __builtin_bit_cast(F64, wide2);
    input = (decimal0 + ((decimal1 - (input * input)) / (value1 + input))) + input;
    decimal0 = input + input;
done4:;
    return decimal0;
}

// 原函式 1939
F32 values1939(F32 input) {
    F32 value1 = 0, real0;
    U32 value2 = 0, value3 = 0;
    value2 = __builtin_bit_cast(U32, input);
    value3 = (value2 >> 23) & 255u;
    if (value3 <= 149u) {
        if (value3 <= 125u) {
            return (input * 0.0f);
        }
        input = U32(S32(value2) >= 0) ? input : (-input);
        value1 = ((input + 8388608.0f) + -8388608.0f) - input;
        if (value1 > 0.5f) {
            real0 = (input + value1) + -1.0f;
            goto done4;
        }
        input = input + value1;
        real0 = input;
        if (!U32(value1 <= -0.5f)) goto done4;
        real0 = input + 1.0f;
    done4:;
        input = real0;
        real0 = U32(S32(value2) >= 0) ? real0 : (-input);
        goto done2;
    }
    real0 = input;
done2:;
    return real0;
}

// 原函式 2447
U32 values2447(U64 input) {
    U32 value1 = 0, word0;
    U64 value2 = 0;
    word0 = 0u;
    value1 = (U32((input >> (52ull & 63)))) & 2047u;
    if (value1 < 1023u) goto done2;
    word0 = 2u;
    if (value1 > 1075u) goto done2;
    word0 = 0u;
    value2 = 1ull << ((U64((1075u - value1))) & 63);
    if (((value2 - 1ull) & input) != 0ull) goto done2;
    word0 = U32(!(input & value2)) ? 2u : 1u;
done2:;
    return word0;
}

// 原函式 2511
U32 values2511(U64 arg1, U64 arg2, U64 arg3) {
    U32 value3 = 0, word0;
    U64 value4 = 0, value5 = 0;
    value3 = 4294967295u;
    value4 = arg2 & 9223372036854775807ull;
    word0 = U32(value4 == 9223090561878065152ull) ? U32(arg1 != 0ull) : U32(value4 > 9223090561878065152ull);
    if (word0) goto done2;
    value5 = arg3 & 9223372036854775807ull;
    if (U32(value5 == 9223090561878065152ull) ? 0u : U32(value5 > 9223090561878065152ull)) goto done2;
    if (!(arg1 | (value4 | value5))) {
        return 0u;
    }
    if (S64((arg2 & arg3)) >= S64(0ull)) {
        if (U32(arg2 == arg3) ? 0u : U32(S64(arg2) < S64(arg3))) goto done2;
        return U32((arg1 | (arg2 ^ arg3)) != 0ull);
    }
    if (U32(arg2 == arg3) ? U32(arg1 != 0ull) : U32(S64(arg2) > S64(arg3))) goto done2;
    value3 = U32((arg1 | (arg2 ^ arg3)) != 0ull);
done2:;
    return value3;
}

// 原函式 2534
F32 values2534(U32 input) {
    return 150.0f;
}

// 原函式 2598
F32 values2598(U32 input) {
    return 100000.0f;
}

// 原函式 2635
F32 values2635(U32 input) {
    return 200.0f;
}

// 原函式 2684
F32 values2684(U32 input) {
    return 8000.0f;
}

// 原函式 2774
U32 values2774(U32 input) {
    owners805((input + 60u));
    return input;
}

// 原函式 2782
F32 values2782(U32 input) {
    return 2800.0f;
}

// 原函式 2820
U32 values2820(U32 arg1, U32 arg2) {
    return recordreaders492(arg1, 32u, arg2);
}

// 原函式 2826
U32 values2826(U32 arg1, U32 arg2, U32 arg3) {
    return U32(U32(S32(arg2) < 0) ? arg3 : arg2);
}

// 原函式 2835
U32 values2835(U32 arg1, U32 arg2, U32 arg3) {
    return U32(S32(U32(U32(U32(arg2 < 128u) ? arg2 : arg3) << 24)) >> (24 & 31));
}

// 原函式 2981
U32 values2981(U32 input) {
    return (recordwriters1119((input - 8u)));
}

// 原函式 2988
U32 values2988(U32 arg1, U32 arg2) {
    return (((arg2 & 128u) >> 7) ? arg1 : (arg2 & 255u));
}

// 原函式 2997
U32 values2997(U32 input) {
    return 4294967295u;
}

// 原函式 3001
U32 values3001(U32 arg1, U32 arg2, U32 arg3) {
    return arg1;
}

// 原函式 3011
U64 values3011(U32 arg1, U64 arg2, U32 arg3) {
    return 0ull;
}

// 原函式 3012
U32 values3012(U32 input) {
    return 10u;
}

// 原函式 3260
U32 values3260(U32 arg1, U32 arg2) {
    return owners778(arg1, arg2);
}

// 原函式 3261
U32 values3261(U32 arg1, U32 arg2) {
    return owners1517(arg1, arg2);
}

// 原函式 3285
U32 values3285(U32 arg1, U32 arg2) {
    sdlerror(399742u, 0u);
    return 4294967295u;
}

// 原函式 3328
U32 values3328(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1375(arg2, (arg1 + 8u), arg3));
}

// 原函式 3333
U32 values3333(U32 input) {
    return 9u;
}

// 原函式 3337
U32 values3337(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1355(arg2, (arg1 + 8u), 4u, arg3));
}

// 原函式 3344
U32 values3344(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1875(arg2, (arg1 + 8u), arg3));
}

// 原函式 3355
U32 values3355(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1827((arg1 + 8u), arg2, arg3));
}

// 原函式 3356
U32 values3356(U32 arg1, U32 arg2, U32 arg3) {
    return (recordwriters1385(arg2, (arg1 + 8u), arg3));
}

// 原函式 3371
U32 values3371(U32 input) {
    return 416743u;
}

// 原函式 3372
U32 values3372(U32 input) {
    return 1401u;
}

// 原函式 3382
U32 values3382(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    return 0u;
}

// 原函式 3383
U32 values3383(U32 input) {
    return 6u;
}

// 原函式 3519
U32 values3519(U32 arg1, U32 arg2) {
    return 4294967294u;
}

// 原函式 3532
U32 values3532(U32 input) {
    return (input + 3352u);
}

// 原函式 3533
U32 values3533(U32 arg1, F32 arg2) {
    return 1u;
}

// 原函式 5389
U32 values5389(U32 arg1, U32 arg2, U32 arg3) {
    return 1u;
}

// 原函式 7138
U32 values7138(U32 input) {
    return 370556u;
}

// 原函式 7142
U32 values7142(U32 input) {
    return 370151u;
}

// 原函式 7144
U32 values7144(U32 input) {
    return 423051u;
}

// 原函式 7146
U32 values7146(U32 input) {
    return 422556u;
}

// 原函式 7148
U32 values7148(U32 input) {
    return 421621u;
}

// 原函式 7150
U32 values7150(U32 input) {
    return 421198u;
}

// 原函式 7152
U32 values7152(U32 input) {
    return 419964u;
}

// 原函式 7154
U32 values7154(U32 input) {
    return 419271u;
}

// 原函式 7156
U32 values7156(U32 input) {
    return 418936u;
}

// 原函式 7167
U32 values7167(U32 input) {
    return 394306u;
}

// 原函式 7177
U32 values7177(U32 input) {
    return 418716u;
}

// 原函式 7237
F32 values7237(U32 input) {
    return 7000.0f;
}

// 原函式 7326
F32 values7326(U32 input) {
    return 60000.0f;
}

// 原函式 7369
F32 values7369(U32 input) {
    return 47.619049072265625f;
}

// 原函式 7381
F32 values7381(U32 input) {
    return 33.5f;
}

// 原函式 7396
F32 values7396(U32 input) {
    return 27.0f;
}

// 原函式 7399
F32 values7399(U32 input) {
    return 1.0f;
}

// 原函式 7400
F32 values7400(U32 input) {
    return 27.5f;
}

// 原函式 7414
F32 values7414(U32 input) {
    return 350.0f;
}

// 原函式 7415
F32 values7415(U32 input) {
    return 37.0f;
}

// 原函式 7421
F32 values7421(U32 input) {
    return 12.5f;
}

// 原函式 7427
F32 values7427(U32 input) {
    return 17.5f;
}

// 原函式 7444
F32 values7444(U32 input) {
    return 14.0f;
}

// 原函式 7448
F32 values7448(U32 input) {
    return 45.0f;
}

// 原函式 7452
F32 values7452(U32 input) {
    return 750.0f;
}

// 原函式 7478
F32 values7478(U32 input) {
    return 1000000000.0f;
}

// 原函式 7487
F32 values7487(U32 input) {
    return 38.5f;
}

// 原函式 7507
F32 values7507(U32 input) {
    return 21.0f;
}

// 原函式 7533
F32 values7533(U32 input) {
    return 60.0f;
}

// 原函式 7534
F32 values7534(U32 input) {
    return 17.0f;
}

// 原函式 7575
F32 values7575(U32 input) {
    return 90.0f;
}

// 原函式 7610
F32 values7610(U32 input) {
    return 12.109999656677246f;
}

// 原函式 7631
F32 values7631(U32 input) {
    return 4.0f;
}

// 原函式 7666
F32 values7666(U32 input) {
    return 250.0f;
}

// 原函式 7876
F32 values7876(U32 input) {
    return 7500.0f;
}

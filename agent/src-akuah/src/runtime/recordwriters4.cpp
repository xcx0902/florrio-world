#include "functions.hpp"
#include "textdigits.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 1468
void recordwriters1468(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, real1, real2, real0;
    F32 real3;
    value1 = load<U32>(input, 12);
    value2 = load<U32>(input, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value3 = load<U32>(input, 8);
    real1 = load<F32>(value3, 0);
    value2 = load<U32>(input, 4) + (value2 * 40u);
    value9 = real1 - (load<F32>((value2 + 44u), 0u));
    store<F32>(value3, 0, value9);
    switch ((load<U32>(value1, 836) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value4 = load<F32>(value2, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 16);
    real0 = load<F32>(word0, 0) * 0.5f;
    value4 = load<F32>(value2, 40);
    real0 = real0 - (value4 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 16);
    real0 = load<F32>(word0, 0);
    value4 = load<F32>(value2, 40);
    real0 = real0 - value4;
done2:;
    value8 = real0;
    value1 = load<U32>(input, 20);
    value6 = load<F32>(value1, 28);
    real0 = value6;
    value7 = value8 + load<F32>(value1, 44);
    real1 = value7;
    value5 = load<F32>(value2, 24);
    real3 = value5;
    if (real0 > (real1 + (U32(value4 < value5) ? value4 : real3))) goto done6;
    if ((value6 + load<F32>(value1, 36)) < value7) goto done6;
    value4 = load<F32>(value1, 32);
    real0 = value4;
    value6 = value9 + load<F32>(value1, 48);
    real1 = value6;
    value7 = load<F32>(value2, 44);
    real2 = value7;
    value5 = load<F32>(value2, 28);
    real3 = value5;
    if (real0 > (real1 + (U32(value5 > value7) ? real2 : real3))) goto done6;
    if ((value4 + load<F32>(value1, 40)) < value6) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value4 = load<F32>(value1, 0);
    value6 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value4 * value8) + (value9 * value6))));
    value11 = load<F32>(value1, 20);
    value12 = value11 * 0.0f;
    value7 = load<F32>(value1, 4);
    value5 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value12 + ((value7 * 0.0f) + value5)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value6 + (value4 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value4 + (value6 * 0.0f))));
    store<F32>(value1, 20, (value11 + ((value7 * value8) + (value9 * value5))));
    store<F32>(value1, 4, (value12 + (value7 + (value5 * 0.0f))));
    word0 = load<U32>(input, 8);
    value4 = load<F32>(word0, 0);
    word0 = load<U32>(input, 20);
    input = load<U32>(word0, 24);
    store<U8>(input, 48, 1u);
    value5 = load<F32>(input, 16);
    value9 = load<F32>(input, 0);
    value10 = -value8;
    value8 = load<F32>(input, 8);
    store<F32>(input, 16, (value5 + ((value9 * value10) - (value4 * value8))));
    value11 = load<F32>(input, 20);
    value12 = value11 * 0.0f;
    value6 = load<F32>(input, 4);
    value7 = load<F32>(input, 12);
    store<F32>(input, 12, (value12 + ((value6 * 0.0f) + value7)));
    value5 = value5 * 0.0f;
    store<F32>(input, 8, (value5 + (value8 + (value9 * 0.0f))));
    store<F32>(input, 0, (value5 + (value9 + (value8 * 0.0f))));
    store<F32>(input, 20, (value11 + ((value6 * value10) - (value7 * value4))));
    store<F32>(input, 4, (value12 + (value6 + (value7 * 0.0f))));
done6:;
}

// 原函式 1469
void recordwriters1469(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 real1, real2;
    U32 value15 = 0, word0, word2;
    value15 = arg2 + 1288u;
    if (load<U8>(arg2, 1432)) goto done2;
    value4 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 8);
    value10 = paths389(arg2);
    value11 = load<F32>(arg2, 40);
    value9 = load<F32>(arg2, 44);
    value12 = paths389((arg2 + 48u));
    store<F32>(arg2, 1400, value5);
    store<F32>(arg2, 1392, value3);
    store<F32>(arg2, 1360, value5);
    store<F32>(arg2, 1352, value3);
    store<F32>(arg2, 1324, value6);
    store<F32>(arg2, 1320, value5);
    store<F32>(arg2, 1316, value4);
    store<F32>(arg2, 1312, value3);
    value8 = load<F32>((arg2 + 1276u), 0u);
    store<F32>(arg2, 1428, value8);
    value7 = load<F32>((arg2 + 1272u), 0u);
    store<F32>(arg2, 1424, value7);
    store<F32>(arg2, 1420, value8);
    store<F32>(arg2, 1416, value7);
    store<F32>(arg2, 1412, value8);
    store<F32>(arg2, 1408, value7);
    value3 = F32((F64(value9) * 1.4));
    store<F32>(arg2, 1348, value3);
    store<F32>(arg2, 1340, value3);
    store<F32>(arg2, 1332, value3);
    value13 = load<F32>(arg2, 92);
    value5 = F32((F64(value13) * 1.4));
    store<F32>(arg2, 1388, value5);
    store<F32>(arg2, 1380, value5);
    store<F32>(arg2, 1372, value5);
    value6 = __builtin_wasm_max_f32((value6 - value3), 0.0f);
    store<F32>(arg2, 1364, value6);
    value14 = __builtin_wasm_max_f32((value4 - value3), 0.0f);
    store<F32>(arg2, 1356, value14);
    word0 = arg2;
    real1 = value10;
    value4 = value9 * value11;
    value4 = value4 + value4;
    if (__builtin_fabsf(value4) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 1344, value4);
    store<F32>(arg2, 1336, value4);
    store<F32>(arg2, 1328, value4);
    store<F32>(arg2, 1404, (__builtin_wasm_max_f32((value6 - value5), 0.0f)));
    store<F32>(arg2, 1396, (__builtin_wasm_max_f32((value14 - value5), 0.0f)));
    value3 = value8 + ((value3 + 0.0f) + value5);
    store<F32>(arg2, 1308, value3);
    store<F32>(arg2, 1300, value3);
    store<F32>(arg2, 1292, value3);
    word0 = arg2;
    real1 = value12;
    value3 = value13 * load<F32>(arg2, 88);
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 1384, value3);
    store<F32>(arg2, 1376, value3);
    store<F32>(arg2, 1368, value3);
    value5 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value3 = U32(value3 > value5) ? value3 : value5;
    value3 = U32(value3 < value7) ? value7 : value3;
    store<F32>(arg2, 1304, value3);
    store<F32>(arg2, 1296, value3);
    store<F32>(arg2, 1288, value3);
    if (load<U8>(arg2, 1432)) goto done2;
    store<U8>(arg2, 1432, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value15, 0));
    store<U64>(arg1, 16, load<U64>(value15, 16));
    store<U64>(arg1, 8, load<U64>(value15, 8));
}

// 原函式 1470
void recordwriters1470(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1, real2;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    value8 = load<U32>(arg1, 0);
    value7 = load<U32>(value8, 0);
    word0 = value7;
    value7 = load<U32>(value7, 0) + 1u;
    store<U32>(word0, 0, value7);
    value7 = load<U32>(value8, 4) + (value7 * 40u);
    value9 = load<U32>(value8, 8);
    store<U64>(value7, 32, load<U64>(value9, 8));
    store<U64>(value7, 24, load<U64>(value9, 0));
    value4 = paths389(arg2);
    value3 = load<F32>(arg2, 40);
    word0 = load<U32>(value8, 4);
    word1 = load<U32>(value8, 0);
    value7 = word0 + (load<U32>(word1, 0) * 40u);
    value6 = load<F32>(arg2, 44);
    value5 = F32((F64(value6) * 1.4));
    store<F32>(value7, 60, value5);
    store<F32>(value7, 52, value5);
    store<F32>(value7, 44, value5);
    word0 = value7;
    real1 = value4;
    value3 = value6 * value3;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value4);
    store<F32>(value7, 48, value4);
    store<F32>(value7, 40, value4);
    arg2 = load<U32>(value8, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value5));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value5));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value5));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value3 < value4) ? value4 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value3 < value4) ? value4 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value3 < value4) ? value4 : value3));
    arg2 = load<U32>(value8, 8);
    real1 = load<F32>(arg2, 4) - value5;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value5;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    value8 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(value8, 8));
    store<U64>(arg1, 24, load<U64>(value8, 0));
    value4 = paths389(arg3);
    value3 = load<F32>(arg3, 40);
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value6 = load<F32>(arg3, 44);
    value5 = F32((F64(value6) * 1.4));
    store<F32>(arg1, 60, value5);
    store<F32>(arg1, 52, value5);
    store<F32>(arg1, 44, value5);
    word0 = arg1;
    real1 = value4;
    value3 = value6 * value3;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done4;
    }
    word2 = 2147483648u;
done4:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value4);
    store<F32>(arg1, 48, value4);
    store<F32>(arg1, 40, value4);
    arg1 = load<U32>(arg2, 12);
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + value5));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + value5));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + value5));
    value3 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value3 < value4) ? value4 : value3));
    value3 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value3 < value4) ? value4 : value3));
    value3 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value3 < value4) ? value4 : value3));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) - value5;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value5;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 1471
void recordwriters1471(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, real1;
    U32 value8 = 0, word0, word2;
    value8 = arg2 + 60u;
    if (load<U8>(arg2, 164)) goto done2;
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 12);
    arg3 = arg2 + 4u;
    strings2120(arg3);
    value7 = paths389(arg3);
    store<F32>(arg2, 136, value6);
    store<F32>(arg2, 132, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(arg2, 128, value4);
    store<F32>(arg2, 124, (__builtin_wasm_max_f32((value3 + -20.0f), 0.0f)));
    store<U64>(arg2, 116, 4728779609840025600ull);
    store<U64>(arg2, 108, 4728779609840025600ull);
    store<U64>(arg2, 100, 4728779609840025600ull);
    store<F32>(arg2, 96, value6);
    store<F32>(arg2, 92, value5);
    store<F32>(arg2, 88, value4);
    store<F32>(arg2, 84, value3);
    value4 = load<F32>(arg2, 48);
    value3 = F32((F64(value4) * 1.4));
    store<F32>(arg2, 160, value3);
    store<F32>(arg2, 152, value3);
    store<F32>(arg2, 144, value3);
    value3 = U32(value3 > 20.0f) ? value3 : 20.0f;
    store<F32>(arg2, 80, value3);
    store<F32>(arg2, 72, value3);
    store<F32>(arg2, 64, value3);
    word0 = arg2;
    real1 = value7;
    value3 = value4 * load<F32>(arg2, 44);
    value3 = value3 + value3;
    if (__builtin_fabsf(value3) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 156, value3);
    store<F32>(arg2, 148, value3);
    store<F32>(arg2, 140, value3);
    value3 = value3 + 20.0f;
    store<F32>(arg2, 76, value3);
    store<F32>(arg2, 68, value3);
    store<F32>(arg2, 60, value3);
    if (load<U8>(arg2, 164)) goto done2;
    store<U8>(arg2, 164, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value8, 0));
    store<U64>(arg1, 16, load<U64>(value8, 16));
    store<U64>(arg1, 8, load<U64>(value8, 8));
}

// 原函式 1473
void recordwriters1473(U32 input) {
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
    switch ((load<U32>(value3, 2676) - 1u)) {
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

// 原函式 1474
void recordwriters1474(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 real1, real2;
    U32 value15 = 0, word0, word2;
    value15 = arg2 + 824u;
    if (load<U8>(arg2, 1008)) goto done2;
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 8);
    value11 = paths389(arg2);
    value12 = load<F32>(arg2, 40);
    value8 = load<F32>(arg2, 44);
    value13 = paths389((arg2 + 48u));
    store<U32>(arg2, 1004, 1106247680u);
    store<U32>(arg2, 996, 1106247680u);
    store<U32>(arg2, 988, 1106247680u);
    store<F32>(arg2, 976, value4);
    store<F32>(arg2, 968, value3);
    store<U64>(arg2, 960, 4728779608739020800ull);
    store<U64>(arg2, 952, 4728779608739020800ull);
    store<U64>(arg2, 944, 4728779608739020800ull);
    store<F32>(arg2, 936, value4);
    store<F32>(arg2, 928, value3);
    store<F32>(arg2, 896, value4);
    store<F32>(arg2, 888, value3);
    store<F32>(arg2, 860, value6);
    store<F32>(arg2, 856, value4);
    store<F32>(arg2, 852, value5);
    store<F32>(arg2, 848, value3);
    value7 = F32((F64(value8) * 1.4));
    store<F32>(arg2, 884, value7);
    store<F32>(arg2, 876, value7);
    store<F32>(arg2, 868, value7);
    real1 = value4;
    value4 = load<F32>(arg2, 112);
    arg3 = value4 < 0.0f;
    value10 = arg3 ? real1 : value4;
    store<F32>(arg2, 1000, value10);
    value9 = arg3 ? value3 : value4;
    store<F32>(arg2, 992, value9);
    store<F32>(arg2, 984, value9);
    value14 = load<F32>(arg2, 92);
    value3 = F32((F64(value14) * 1.4));
    store<F32>(arg2, 924, value3);
    store<F32>(arg2, 916, value3);
    store<F32>(arg2, 908, value3);
    value6 = __builtin_wasm_max_f32((value6 - value7), 0.0f);
    store<F32>(arg2, 900, value6);
    value5 = __builtin_wasm_max_f32((value5 - value7), 0.0f);
    store<F32>(arg2, 892, value5);
    word0 = arg2;
    real1 = value11;
    value4 = value8 * value12;
    value4 = value4 + value4;
    real2 = value4;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 880, value4);
    store<F32>(arg2, 872, value4);
    store<F32>(arg2, 864, value4);
    value6 = __builtin_wasm_max_f32((value6 - value3), 0.0f);
    store<F32>(arg2, 940, value6);
    value8 = __builtin_wasm_max_f32((value5 - value3), 0.0f);
    store<F32>(arg2, 932, value8);
    word0 = arg2;
    real1 = value13;
    value5 = value14 * load<F32>(arg2, 88);
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 920, value5);
    store<F32>(arg2, 912, value5);
    store<F32>(arg2, 904, value5);
    value3 = (((value7 + 0.0f) + value3) + 20.0f) + 30.0f;
    store<F32>(arg2, 844, value3);
    store<F32>(arg2, 836, value3);
    store<F32>(arg2, 828, value3);
    store<F32>(arg2, 980, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(arg2, 972, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    value3 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 < value5) ? value5 : value3), 0.0f);
    store<F32>(arg2, 840, (U32(value3 < value10) ? value10 : value3));
    value3 = U32(value3 < value9) ? value9 : value3;
    store<F32>(arg2, 832, value3);
    store<F32>(arg2, 824, value3);
    if (load<U8>(arg2, 1008)) goto done2;
    store<U8>(arg2, 1008, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value15, 0));
    store<U64>(arg1, 16, load<U64>(value15, 16));
    store<U64>(arg1, 8, load<U64>(value15, 8));
}

// 原函式 1477
void recordwriters1477(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1;
    frame = clientmem::pushframe(48);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done5;
    if (load<U8>(5662361u, 0)) goto done6;
    if (load<U8>(5662362u, 0)) goto done6;
    if (!load<U8>(5662363u, 0)) goto done5;
done6:;
    recordwriters2137(arg1, (arg2 + 1680u), arg3);
    goto done4;
done5:;
    value4 = load<F32>(arg3, 0);
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 8);
    real1 = load<F32>(arg3, 12) + -40.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value6 + -40.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value5 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value4 + -40.0f), 0.0f)));
    recordwriters1474((frame + 24u), (arg2 + 664u), (frame + 8u));
    value4 = load<F32>(frame, 24);
    value5 = load<F32>(frame, 28);
    value6 = load<F32>(frame, 32);
    value7 = load<F32>(frame, 36);
    value8 = load<F32>(frame, 40);
    store<F32>(arg1, 20, (load<F32>(frame, 44) + 40.0f));
    store<F32>(arg1, 16, (value8 + 40.0f));
    store<F32>(arg1, 12, (value7 + 40.0f));
    store<F32>(arg1, 8, (value6 + 40.0f));
    store<F32>(arg1, 4, (value5 + 40.0f));
    store<F32>(arg1, 0, (value4 + 40.0f));
done4:;
    clientmem::popframe(frame, 48);
}

// 原函式 1478
void recordwriters1478(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, real1;
    frame = clientmem::pushframe(96);
    value4 = arg2 + 21368u;
    if (load<U8>(arg2, 21472)) goto done2;
    value5 = frame + 64u;
    store<U64>(value5, 0, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    arg3 = frame + 72u;
    value6 = frame + 56u;
    recordwriters1465(arg3, arg2, value6);
    store<U64>(frame, 32, load<U64>(frame, 88));
    store<U64>(frame, 24, load<U64>(frame, 80));
    real1 = load<F32>(frame, 68);
    value13 = load<F32>(frame, 92);
    store<F32>(frame, 68, (__builtin_wasm_max_f32((real1 - value13), 0.0f)));
    store<U64>(frame, 8, load<U64>(value5, 0));
    real1 = load<F32>(frame, 60);
    value14 = load<F32>(frame, 76);
    store<F32>(frame, 60, (__builtin_wasm_max_f32((real1 - value14), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 72));
    store<U64>(frame, 0, load<U64>(frame, 56));
    value7 = load<F32>(frame, 80);
    value8 = load<F32>(frame, 88);
    value9 = load<F32>(frame, 72);
    value15 = load<F32>(frame, 84);
    recordwriters1465(arg3, (arg2 + 10680u), value6);
    store<U64>((arg2 + 21464u), 0u, load<U64>(frame, 88));
    store<U64>((arg2 + 21456u), 0u, load<U64>(frame, 80));
    store<U64>(arg2, 21448, load<U64>(frame, 72));
    value10 = load<F32>(frame, 80);
    value11 = load<F32>(frame, 88);
    value12 = load<F32>(frame, 72);
    value16 = load<F32>(frame, 76);
    value17 = load<F32>(frame, 84);
    store<F32>(arg2, 21388, ((value13 + 0.0f) + load<F32>(frame, 92)));
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 21384, (U32(value8 < value11) ? value11 : value8));
    store<F32>(arg2, 21380, (value17 + (value15 + 0.0f)));
    value7 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 21376, (U32(value7 < value10) ? value10 : value7));
    store<F32>(arg2, 21372, (value16 + (value14 + 0.0f)));
    value7 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(arg2, 21368, (U32(value7 < value12) ? value12 : value7));
    store<U64>((arg2 + 21400u), 0u, load<U64>(frame, 48));
    store<U64>(arg2, 21392, load<U64>(frame, 40));
    store<U64>(arg2, 21408, load<U64>(frame, 16));
    store<U64>((arg2 + 21416u), 0u, load<U64>(frame, 24));
    store<U64>((arg2 + 21424u), 0u, load<U64>(frame, 32));
    store<U64>((arg2 + 21440u), 0u, load<U64>(frame, 8));
    store<U64>(arg2, 21432, load<U64>(frame, 0));
    if (load<U8>(arg2, 21472)) goto done2;
    store<U8>(arg2, 21472, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 96);
}

// 原函式 1480
void recordwriters1480(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, real0, real1, real2;
    F32 real3;
    U32 frame = 0, value19 = 0, value20 = 0, value21 = 0;
    frame = clientmem::pushframe(48);
    value19 = arg2 + 4u;
    if (load<U8>(arg2, 52)) goto done2;
    value20 = load<U32>(arg2, 0);
    store<U64>(frame, 16, 9187343241974906880ull);
    store<U64>(frame, 8, 9187343241974906880ull);
    value3 = load<F32>(arg2, 84);
    real0 = value3;
    if (!U32(real0 >= 0.0f)) goto done3;
    value21 = load<U32>(arg2, 56);
    if (value21 <= 1u) {
        real2 = load<F32>(arg3, 0);
        real3 = load<F32>(arg2, 732);
        value4 = load<F32>(arg2, 724) * 0.5f;
        value4 = real3 + (value4 + (value4 + load<F32>(arg2, 728)));
        store<F32>(frame, 8, (value3 * (real2 - value4)));
        store<F32>(frame, 16, (value3 * (load<F32>(arg3, 8) - value4)));
    }
    switch (value21) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    real2 = load<F32>(arg3, 4);
    real3 = load<F32>(arg2, 732);
    value4 = load<F32>(arg2, 724) * 0.5f;
    value4 = real3 + (value4 + (value4 + load<F32>(arg2, 728)));
    store<F32>(frame, 12, (value3 * (real2 - value4)));
    store<F32>(frame, 20, (value3 * (load<F32>(arg3, 12) - value4)));
done3:;
    buffers2150((frame + 24u), value20, (frame + 8u));
    value7 = load<F32>(frame, 44);
    value5 = load<F32>(frame, 40);
    value12 = load<F32>(frame, 36);
    value13 = load<F32>(frame, 32);
    value8 = load<F32>(frame, 28);
    value9 = load<F32>(frame, 24);
    if (!U32(load<F32>(arg2, 84) >= 0.0f)) goto done6;
    value20 = load<U32>(arg2, 56);
    if (value20 <= 1u) {
        real1 = load<F32>(arg2, 732);
        value3 = load<F32>(arg2, 724) * 0.5f;
        value3 = real1 + (value3 + (value3 + load<F32>(arg2, 728)));
        value13 = value13 + value3;
        value9 = value9 + value3;
        value5 = value5 + value3;
    }
    switch (value20) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>(arg2, 732);
    value3 = load<F32>(arg2, 724) * 0.5f;
    value3 = real1 + (value3 + (value3 + load<F32>(arg2, 728)));
    value12 = value12 + value3;
    value7 = value7 + value3;
    value8 = value8 + value3;
done6:;
    value10 = load<F32>(arg3, 0);
    value4 = 0.0f;
    do {
        value14 = value10;
        value10 = value4;
        real0 = value10;
        value4 = value14;
        real1 = value4;
    } while (real0 > real1);
    value4 = load<F32>(arg3, 4);
    do {
        value15 = value4;
        value4 = value6;
        real0 = value4;
        value6 = value15;
        real1 = value6;
    } while (real0 > real1);
    value6 = load<F32>(arg3, 8);
    value3 = 0.0f;
    do {
        value16 = value6;
        value6 = value3;
        real0 = value6;
        value3 = value16;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg3, 12);
    do {
        value17 = value3;
        value3 = value11;
        real0 = value3;
        value11 = value17;
        real1 = value11;
    } while (real0 > real1);
    store<F32>(arg2, 48, value7);
    store<F32>(arg2, 44, value5);
    store<F32>(arg2, 40, value12);
    store<F32>(arg2, 36, value13);
    store<F32>(arg2, 32, value8);
    store<F32>(arg2, 28, value9);
    store<U64>(arg2, 12, 0ull);
    store<F32>(arg2, 24, (U32(value3 > value7) ? value3 : (U32(value7 > value11) ? value11 : value7)));
    store<F32>(arg2, 20, (U32(value5 < value6) ? value6 : (U32(value5 > value16) ? value16 : value5)));
    store<F32>(arg2, 8, (U32(value4 > value8) ? value4 : (U32(value8 > value15) ? value15 : value8)));
    store<F32>(arg2, 4, (U32(value9 < value10) ? value10 : (U32(value9 > value14) ? value14 : value9)));
    if (load<U8>(arg2, 52)) goto done2;
    store<U8>(arg2, 52, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value19, 0));
    store<U64>(arg1, 16, load<U64>(value19, 16));
    store<U64>(arg1, 8, load<U64>(value19, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1481
void recordwriters1481(U32 arg1, U32 arg2) {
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
    switch ((load<U32>(value5, 4612) - 1u)) {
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
    arg2 = load<U32>(arg2, 0);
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

// 原函式 1482
void recordwriters1482(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 worldactive2;
    U32 word4;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 maximum5;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 value30 = 0, value31 = 0, real0, real1, real2, real3;
    F32 real4;
    U64 value32 = 0;
    frame = clientmem::pushframe(192);
    value4 = arg2 + 4616u;
    if (load<U8>(arg2, 4960)) goto done2;
    store<U64>(frame, 80, (load<U64>((arg3 + 8u), 0u)));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    store<U64>(frame, 144, load<U64>(arg3, 8));
    store<U64>(frame, 136, load<U64>(arg3, 0));
    arg3 = load<U32>(arg2, 0);
    value13 = paths389(arg3);
    value14 = load<F32>(arg3, 40);
    value23 = load<F32>(arg3, 44);
    real1 = load<F32>(frame, 84);
    word2 = load<U32>(arg2, 0);
    value7 = F32((F64(load<F32>(word2, 44)) * 1.4));
    value6 = __builtin_wasm_max_f32((real1 - value7), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 128, load<U64>(frame, 80));
    real1 = load<F32>(frame, 76) - value7;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 76, maximum);
    store<U64>(frame, 120, load<U64>(frame, 72));
    arg3 = load<U32>(arg2, 4);
    value8 = paths389(arg3);
    value15 = load<F32>(arg3, 40);
    value24 = load<F32>(arg3, 44);
    word2 = load<U32>(arg2, 4);
    value9 = F32((F64(load<F32>(word2, 44)) * 1.4));
    value6 = __builtin_wasm_max_f32((value6 - value9), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 112, load<U64>(frame, 80));
    value6 = __builtin_wasm_max_f32((value6 + -20.0f), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 96, load<U64>(frame, 80));
    maximum2 = __builtin_wasm_max_f32((maximum - value9), 0.0f);
    store<F32>(frame, 76, maximum2);
    value32 = load<U64>(frame, 72);
    value11 = __builtin_wasm_max_f32((maximum2 + -20.0f), 0.0f);
    store<F32>(frame, 76, value11);
    store<U64>(frame, 104, value32);
    store<U64>(frame, 88, load<U64>(frame, 72));
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1044u);
    arg3 = load<U32>(word0, 0);
    word0 = load<U32>((arg3 + 2948u), 0u);
    arg3 = load<U8>(arg3, 2955);
    word1 = arg3;
    if (U32(S32(S8(arg3)) < 0) ? word0 : word1) {
        recordwriters2153((frame + 168u), (arg2 + 24u), (frame + 72u));
        value22 = load<F32>(frame, 180);
        value19 = load<F32>(frame, 172);
        value20 = load<F32>(frame, 176);
        value16 = load<F32>(frame, 184);
        value21 = load<F32>(frame, 168);
        real0 = load<F32>(frame, 188);
        goto done3;
    }
    store<U64>(frame, 184, 0ull);
    store<U64>(frame, 176, 0ull);
    store<U64>(frame, 168, 0ull);
    real0 = 0.0f;
done3:;
    value12 = real0;
    value5 = frame + 64u;
    store<U64>(value5, 0, load<U64>(frame, 184));
    store<U64>(frame, 56, load<U64>(frame, 176));
    value6 = __builtin_wasm_max_f32((value6 - value12), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 40, load<U64>(frame, 80));
    store<U64>(frame, 48, load<U64>(frame, 168));
    maximum3 = __builtin_wasm_max_f32((value11 - value19), 0.0f);
    store<F32>(frame, 76, maximum3);
    store<U64>(frame, 32, load<U64>(frame, 72));
    arg3 = load<U32>(arg2, 2376);
    value25 = paths389(arg3);
    value26 = load<F32>(arg3, 40);
    value27 = load<F32>(arg3, 44);
    word2 = load<U32>(arg2, 2376);
    value11 = F32((F64(load<F32>(word2, 44)) * 1.4));
    value6 = __builtin_wasm_max_f32((value6 - value11), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 24, load<U64>(frame, 80));
    value6 = __builtin_wasm_max_f32((value6 + -5.0f), 0.0f);
    store<F32>(frame, 84, value6);
    store<U64>(frame, 8, load<U64>(frame, 80));
    maximum4 = __builtin_wasm_max_f32((maximum3 - value11), 0.0f);
    store<F32>(frame, 76, maximum4);
    store<U64>(frame, 16, load<U64>(frame, 72));
    maximum5 = __builtin_wasm_max_f32((maximum4 + -5.0f), 0.0f);
    store<F32>(frame, 76, maximum5);
    store<U64>(frame, 0, load<U64>(frame, 72));
    value17 = load<F32>(frame, 80);
    value18 = load<F32>(frame, 72);
    store<F32>(frame, 164, (__builtin_wasm_max_f32(((U32(value6 < 300.0f) ? value6 : 300.0f) + -20.0f), 0.0f)));
    store<F32>(frame, 160, (__builtin_wasm_max_f32((value17 + -20.0f), 0.0f)));
    store<F32>(frame, 156, (__builtin_wasm_max_f32(((U32(maximum5 < 300.0f) ? maximum5 : 300.0f) + -20.0f), 0.0f)));
    store<F32>(frame, 152, (__builtin_wasm_max_f32((value18 + -20.0f), 0.0f)));
    recordwriters1480((frame + 168u), (arg2 + 2408u), (frame + 152u));
    real1 = value6;
    value6 = load<F32>(frame, 188) + 20.0f;
    value17 = U32(value6 < 300.0f) ? value6 : 300.0f;
    store<F32>(frame, 84, (__builtin_wasm_max_f32((real1 - value17), 0.0f)));
    value6 = load<F32>(frame, 172) + 20.0f;
    value18 = U32(value6 < 300.0f) ? value6 : 300.0f;
    store<F32>(frame, 76, (__builtin_wasm_max_f32((maximum5 - value18), 0.0f)));
    value28 = load<F32>(frame, 168);
    value29 = load<F32>(frame, 176);
    value30 = load<F32>(frame, 180);
    value31 = load<F32>(frame, 184);
    store<U64>((arg2 + 4648u), 0u, load<U64>(frame, 144));
    store<U64>(arg2, 4640, load<U64>(frame, 136));
    store<U64>((arg2 + 4688u), 0u, load<U64>(frame, 128));
    store<U64>(arg2, 4680, load<U64>(frame, 120));
    store<U64>((arg2 + 4728u), 0u, load<U64>(frame, 112));
    store<U64>(arg2, 4720, load<U64>(frame, 104));
    store<U64>((arg2 + 4768u), 0u, load<U64>(frame, 96));
    store<U64>(arg2, 4760, load<U64>(frame, 88));
    store<U64>(arg2, 4920, load<U64>(frame, 72));
    store<U64>((arg2 + 4928u), 0u, load<U64>(frame, 80));
    value6 = load<F32>(arg2, 4600);
    value10 = load<F32>(arg2, 4604);
    store<U64>(arg2, 4752, 4728779608739020800ull);
    store<U64>(arg2, 4744, 4728779608739020800ull);
    store<U64>(arg2, 4736, 4728779608739020800ull);
    store<F32>(arg2, 4716, value9);
    word0 = arg2;
    real1 = value8;
    value15 = value24 * value15;
    value15 = value15 + value15;
    real2 = value15;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value8 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4712, value8);
    store<F32>(arg2, 4708, value9);
    store<F32>(arg2, 4704, value8);
    store<F32>(arg2, 4700, value9);
    store<F32>(arg2, 4696, value8);
    store<F32>(arg2, 4676, value7);
    word0 = arg2;
    real1 = value13;
    value14 = value23 * value14;
    value14 = value14 + value14;
    real2 = value14;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value13 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4672, value13);
    store<F32>(arg2, 4668, value7);
    store<F32>(arg2, 4664, value13);
    store<F32>(arg2, 4660, value7);
    store<F32>(arg2, 4656, value13);
    value14 = ((value7 + 0.0f) + value9) + 20.0f;
    store<F32>(arg2, 4636, (((((value14 + value12) + value11) + 5.0f) + value17) + value10));
    value7 = U32(value13 > 0.0f) ? value13 : 0.0f;
    value9 = __builtin_wasm_max_f32((U32(value7 < value8) ? value8 : value7), 0.0f);
    value8 = U32(value9 < value16) ? value16 : value9;
    word0 = arg2;
    real1 = value6;
    value13 = value31 + 20.0f;
    real2 = value13;
    real3 = value25;
    value7 = value27 * value26;
    value7 = value7 + value7;
    real4 = value7;
    if (__builtin_fabsf(real4) < 2147483648.0f) {
        word4 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done9;
    }
    word4 = 2147483648u;
done9:;
    value7 = real3 + (F32(S32((word4 << 1))));
    value8 = __builtin_wasm_max_f32((U32(value7 > value8) ? value7 : value8), 0.0f);
    value8 = U32(value8 < value13) ? real2 : value8;
    store<F32>(word0, 4632, (U32(value6 > value8) ? real1 : value8));
    value8 = value30 + 20.0f;
    value16 = U32(value8 < 300.0f) ? value8 : 300.0f;
    store<F32>(arg2, 4628, (((((value14 + value22) + value11) + 5.0f) + value16) + value10));
    value8 = value29 + 20.0f;
    value12 = U32(value9 < value20) ? value20 : value9;
    value12 = __builtin_wasm_max_f32((U32(value7 > value12) ? value7 : value12), 0.0f);
    value12 = U32(value8 > value12) ? value8 : value12;
    store<F32>(arg2, 4624, (U32(value6 > value12) ? value6 : value12));
    store<F32>(arg2, 4620, (((((value14 + value19) + value11) + 5.0f) + value18) + value10));
    value12 = value28 + 20.0f;
    value9 = U32(value9 < value21) ? value21 : value9;
    value9 = __builtin_wasm_max_f32((U32(value7 > value9) ? value7 : value9), 0.0f);
    value9 = U32(value9 < value12) ? value12 : value9;
    store<F32>(arg2, 4616, (U32(value6 > value9) ? value6 : value9));
    arg3 = U32(load<U8>(arg2, 4960));
    store<U64>((arg2 + 4792u), 0u, load<U64>(value5, 0));
    store<U64>((arg2 + 4784u), 0u, load<U64>(frame, 56));
    store<U64>(arg2, 4776, load<U64>(frame, 48));
    store<U64>(arg2, 4800, load<U64>(frame, 32));
    store<U64>((arg2 + 4808u), 0u, load<U64>(frame, 40));
    store<F32>(arg2, 4816, value7);
    store<F32>(arg2, 4820, value11);
    store<F32>(arg2, 4824, value7);
    store<F32>(arg2, 4828, value11);
    store<F32>(arg2, 4832, value7);
    store<F32>(arg2, 4836, value11);
    store<U64>(arg2, 4840, load<U64>(frame, 16));
    store<U64>((arg2 + 4848u), 0u, load<U64>(frame, 24));
    store<U64>(arg2, 4856, 4656722014701092864ull);
    store<U64>(arg2, 4864, 4656722014701092864ull);
    store<U64>(arg2, 4872, 4656722014701092864ull);
    store<U64>(arg2, 4880, load<U64>(frame, 0));
    store<U64>((arg2 + 4888u), 0u, load<U64>(frame, 8));
    store<F32>(arg2, 4896, value12);
    store<F32>(arg2, 4900, value18);
    store<F32>(arg2, 4904, value8);
    store<F32>(arg2, 4908, value16);
    store<F32>(arg2, 4912, value13);
    store<F32>(arg2, 4916, value17);
    store<F32>(arg2, 4936, value6);
    store<F32>(arg2, 4940, value10);
    store<F32>(arg2, 4944, value6);
    store<F32>(arg2, 4948, value10);
    store<F32>(arg2, 4952, value6);
    store<F32>(arg2, 4956, value10);
    if (arg3) goto done2;
    store<U8>(arg2, 4960, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 192);
}

// 原函式 1483
void recordwriters1483(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2, word3, word4;
    if (!arg5) goto done2;
repeat3:;
    if (S32(arg4) <= S32(arg7)) goto done6;
    if (S32(arg5) <= S32(arg7)) goto done6;
    if (!arg4) goto done2;
    do {
        word0 = load<U32>(arg2, 0);
        word1 = load<U32>(arg1, 0);
        if (localization705(word0, word1)) goto done5;
        arg1 = arg1 + 4u;
        --arg4;
    } while (arg4);
    goto done2;
done6:;
    if (S32(arg4) > S32(arg5)) goto done4;
    if (arg1 == arg2) goto done2;
    value8 = arg6;
    value7 = arg1;
    do {
        arg4 = value8;
        store<U32>(arg4, 0, load<U32>(value7, 0));
        value8 = value8 + 4u;
        value7 = value7 + 4u;
        word0 = value7;
    } while (word0 != arg2);
    if (arg6 == value8) goto done2;
    do {
        if (arg2 == arg3) {
            do {
                store<U32>(arg1, 0, load<U32>(arg6, 0));
                arg1 = arg1 + 4u;
                arg2 = U32(arg4 == arg6);
                arg6 = arg6 + 4u;
            } while (!arg2);
            goto done2;
        }
        word0 = load<U32>(arg2, 0);
        word1 = load<U32>(arg6, 0);
        if (!(!localization705(word0, word1))) {
            store<U32>(arg1, 0, load<U32>(arg2, 0));
            arg2 = arg2 + 4u;
            goto done12;
        }
        store<U32>(arg1, 0, load<U32>(arg6, 0));
        arg6 = arg6 + 4u;
    done12:;
        arg1 = arg1 + 4u;
    } while (arg6 != value8);
    goto done2;
done5:;
    if (S32(arg4) < S32(arg5)) {
        value13 = sdiv<S32>(arg5, 2u);
        value11 = arg2 + (value13 << 2);
        if (arg1 == arg2) {
            value9 = arg2;
            word0 = value9;
            goto done16;
        }
        value7 = U32(S32((arg2 - arg1)) >> (2 & 31));
        value9 = arg1;
        do {
            word0 = value9;
            value8 = value7 >> 1;
            value9 = value9 + (value8 << 2);
            word2 = load<U32>(value11, 0);
            word3 = load<U32>(value9, 0);
            value10 = localization705(word2, word3);
            value9 = value10 ? word0 : (value9 + 4u);
            value7 = value10 ? value8 : (value7 + (value8 ^ 4294967295u));
        } while (value7);
        word0 = arg1;
    done16:;
        value7 = word0;
        value14 = U32(S32((value9 - value7)) >> (2 & 31));
        goto done14;
    }
    if (arg4 == 1u) {
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        return;
    }
    value14 = sdiv<S32>(arg4, 2u);
    value9 = arg1 + (value14 << 2);
    if (arg2 == arg3) {
        value11 = arg3;
        word0 = value11;
        goto done20;
    }
    value7 = U32(S32((arg3 - arg2)) >> (2 & 31));
    value11 = arg2;
    do {
        value8 = value7 >> 1;
        value10 = value11 + (value8 << 2);
        word0 = value10;
        word2 = load<U32>(value10, 0);
        word3 = load<U32>(value9, 0);
        value10 = localization705(word2, word3);
        value11 = value10 ? (word0 + 4u) : value11;
        value7 = value10 ? (value7 + (value8 ^ 4294967295u)) : value8;
    } while (value7);
    word0 = arg2;
done20:;
    value7 = word0;
    value13 = U32(S32((value11 - value7)) >> (2 & 31));
done14:;
    arg5 = arg5 - value13;
    arg4 = arg4 - value14;
    value7 = value11;
    if (arg2 == value9) goto done23;
    value7 = value9;
    if (arg2 == value11) goto done23;
    if (arg2 == (value9 + 4u)) {
        value8 = load<U32>(value9, 0);
        word1 = arg2;
        arg2 = ((value11 - value9) - 4u) & 4294967292u;
        value7 = buffers447(value9, word1, arg2) + arg2;
        store<U32>(value7, 0, value8);
        goto done23;
    }
    if (value11 == (arg2 + 4u)) {
        arg2 = value11 - 4u;
        value8 = load<U32>(arg2, 0);
        value7 = value11;
        if (arg2 != value9) {
            do {
                value7 = value7 - 4u;
                arg2 = arg2 - 4u;
                store<U32>(value7, 0, load<U32>(arg2, 0));
            } while (arg2 != value9);
        }
        store<U32>(value9, 0, value8);
        goto done23;
    }
    value8 = arg2;
    value16 = S32((value11 - arg2)) >> (2 & 31);
    value10 = value16;
    word0 = value10;
    value15 = S32((arg2 - value9)) >> (2 & 31);
    value12 = value15;
    word0 = value12;
    if (value15 == value16) {
        do {
            value10 = load<U32>(value7, 0);
            store<U32>(value7, 0, load<U32>(value8, 0));
            store<U32>(value8, 0, value10);
            value8 = value8 + 4u;
            value7 = value7 + 4u;
            word0 = value7;
        } while (word0 != arg2);
        value7 = arg2;
        goto done23;
    }
    do {
        arg2 = value10;
        value10 = srem<S32>(value12, arg2);
        value12 = arg2;
    } while (value10);
    if (value12) {
        value10 = value9 + (value12 << 2);
        do {
            value10 = value10 - 4u;
            arg2 = value15 << 2;
            value8 = value10 + arg2;
            value12 = load<U32>(value10, 0);
            value7 = value10;
            do {
                word0 = value7;
                value7 = value8;
                store<U32>(word0, 0, load<U32>(value7, 0));
                value8 = S32((value11 - value7)) >> (2 & 31);
                value8 = U32(S32(value8) > S32(value15)) ? (arg2 + value7) : (value9 + ((value15 - value8) << 2));
                word0 = value8;
            } while (word0 != value10);
            store<U32>(value7, 0, value12);
        } while (value9 != value10);
    }
    value7 = value9 + (value16 << 2);
done23:;
    if (S32((value13 + value14)) < S32((arg4 + arg5))) {
        recordwriters1483(arg1, value9, value7, value14, value13, arg6, arg7);
        arg1 = value7;
        word0 = value11;
        goto done34;
    }
    recordwriters1483(value7, value11, arg3, arg4, arg5, arg6, arg7);
    arg5 = value13;
    arg4 = value14;
    arg3 = value7;
    word0 = value9;
done34:;
    arg2 = word0;
    if (arg5) goto repeat3;
    goto done2;
done4:;
    if (arg2 == arg3) goto done2;
    value7 = arg6;
    value8 = arg2;
    do {
        store<U32>(value7, 0, load<U32>(value8, 0));
        value7 = value7 + 4u;
        value8 = value8 + 4u;
        word0 = value8;
    } while (word0 != arg3);
    if (arg6 == value7) goto done2;
    do {
        if (arg1 == arg2) {
            do {
                arg3 = arg3 - 4u;
                value7 = value7 - 4u;
                store<U32>(arg3, 0, load<U32>(value7, 0));
            } while (arg6 != value7);
            goto done2;
        }
        arg3 = arg3 - 4u;
        arg4 = arg2 - 4u;
        arg5 = value7 - 4u;
        word3 = load<U32>(arg5, 0);
        word4 = load<U32>(arg4, 0);
        arg7 = localization705(word3, word4);
        store<U32>(arg3, 0, (load<U32>((arg7 ? arg4 : arg5), 0u)));
        arg2 = arg7 ? arg4 : arg2;
        value7 = arg7 ? value7 : arg5;
        word0 = value7;
    } while (word0 != arg6);
done2:;
}

// 原函式 1491
void recordwriters1491(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real0, real1, real2, real3, real4;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 16, (load<U64>((value4 + 16u), 0u)));
    store<U64>(frame, 8, load<U64>(value4, 8));
    store<U64>(frame, 0, load<U64>(value4, 0));
    value2 = load<U32>(arg1, 0);
    value11 = paths389(value2);
    value12 = load<F32>(value2, 40);
    value13 = load<F32>(arg2, 0);
    value5 = load<F32>(value2, 44);
    value10 = load<F32>(arg2, 4);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value14 = load<F32>(value2, 20);
    value15 = value14 * 0.0f;
    value6 = load<F32>(value2, 4);
    value7 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value6 * 0.0f) + value7)));
    value16 = load<F32>(value2, 16);
    value17 = value16 * 0.0f;
    value8 = load<F32>(value2, 0);
    value9 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value17 + ((value8 * 0.0f) + value9)));
    store<F32>(value2, 0, (value17 + (value8 + (value9 * 0.0f))));
    store<F32>(value2, 4, (value15 + (value6 + (value7 * 0.0f))));
    real0 = value7;
    value7 = (value10 * 0.5f) + ((F32((F64(value5) * -1.4))) * 0.5f);
    value10 = real0 * value7;
    word0 = value2;
    real1 = value14;
    real2 = value6;
    real3 = value13 * 0.5f;
    real4 = value11;
    value5 = value5 * value12;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word5 = 2147483648u;
done2:;
    value5 = real3 - ((real4 + (F32(S32((word5 << 1))))) * 0.5f);
    store<F32>(word0, 20, (real1 + ((real2 * value5) + value10)));
    store<F32>(value2, 16, (value16 + ((value8 * value5) + (value9 * value7))));
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 24);
    store<U64>(frame, 40, (load<U64>((arg1 + 16u), 0u)));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value5 = load<F32>(arg1, 16);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg1, 0);
    value8 = load<F32>(arg1, 8);
    value9 = value8 * 0.0f;
    store<F32>(arg1, 0, (value6 + (value7 + value9)));
    real1 = value6;
    value6 = value7 * 0.0f;
    store<F32>(arg1, 8, (real1 + (value8 + value6)));
    store<F32>(arg1, 16, (value5 + (value6 + value9)));
    value5 = load<F32>(arg1, 20);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg1, 4);
    value8 = load<F32>(arg1, 12);
    value9 = value8 * 0.0f;
    store<F32>(arg1, 4, (value6 + (value7 + value9)));
    real1 = value6;
    value6 = value7 * 0.0f;
    store<F32>(arg1, 12, (real1 + (value8 + value6)));
    store<F32>(arg1, 20, (value5 + (value6 + value9)));
    paths401(value2, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 16));
    store<U64>(value4, 8, load<U64>(frame, 8));
    store<U64>(value4, 0, load<U64>(frame, 0));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 1492
void recordwriters1492(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0, word1;
    U32 word2, word3;
    F64 value18 = 0, decimal0, decimal3;
    if (!arg6) goto done2;
repeat3:;
    if (S32(arg5) <= S32(arg8)) goto done6;
    if (S32(arg6) <= S32(arg8)) goto done6;
    if (!arg5) goto done2;
    word0 = load<U32>(arg4, 0);
    value8 = load<U32>(word0, 0) + 10824u;
    value10 = load<U32>(arg2, 0);
    value18 = load<F64>((value8 + (value10 << 3)), 0u);
    do {
        value11 = load<U32>(arg1, 0);
        if (value18 < (load<F64>((value8 + (value11 << 3)), 0u))) goto done5;
        arg1 = arg1 + 4u;
        --arg5;
    } while (arg5);
    goto done2;
done6:;
    if (S32(arg5) > S32(arg6)) goto done4;
    if (arg1 == arg2) goto done2;
    value9 = arg7;
    value8 = arg1;
    do {
        arg5 = value9;
        store<U32>(arg5, 0, load<U32>(value8, 0));
        value9 = value9 + 4u;
        value8 = value8 + 4u;
        word0 = value8;
    } while (word0 != arg2);
    if (arg7 == value9) goto done2;
    arg4 = load<U32>(arg4, 0);
    do {
        if (arg2 == arg3) {
            do {
                store<U32>(arg1, 0, load<U32>(arg7, 0));
                arg1 = arg1 + 4u;
                arg2 = U32(arg5 == arg7);
                arg7 = arg7 + 4u;
            } while (!arg2);
            goto done2;
        }
        arg6 = load<U32>(arg4, 0) + 10824u;
        arg8 = load<U32>(arg2, 0);
        decimal0 = load<F64>((arg6 + (arg8 << 3)), 0u);
        value8 = load<U32>(arg7, 0);
        word2 = value8;
        if (decimal0 < (load<F64>((arg6 + (word2 << 3)), 0u))) {
            store<U32>(arg1, 0, arg8);
            arg2 = arg2 + 4u;
            goto done12;
        }
        store<U32>(arg1, 0, value8);
        arg7 = arg7 + 4u;
    done12:;
        arg1 = arg1 + 4u;
    } while (arg7 != value9);
    goto done2;
done5:;
    if (S32(arg5) < S32(arg6)) {
        value13 = sdiv<S32>(arg6, 2u);
        value11 = arg2 + (value13 << 2);
        if (arg1 == arg2) {
            value10 = arg2;
            word0 = value10;
            goto done16;
        }
        value9 = U32(S32((arg2 - arg1)) >> (2 & 31));
        word0 = value8 + (load<U32>(value11, 0) << 3);
        value18 = load<F64>(word0, 0);
        value10 = arg1;
        do {
            word0 = value10;
            value12 = value9 >> 1;
            value10 = value10 + (value12 << 2);
            word3 = value8 + (load<U32>(value10, 0) << 3);
            value14 = value18 < load<F64>(word3, 0);
            value10 = value14 ? word0 : (value10 + 4u);
            value9 = value14 ? value12 : (value9 + (value12 ^ 4294967295u));
        } while (value9);
        word0 = arg1;
    done16:;
        value8 = word0;
        value14 = U32(S32((value10 - value8)) >> (2 & 31));
        goto done14;
    }
    if (arg5 == 1u) {
        store<U32>(arg1, 0, value10);
        store<U32>(arg2, 0, value11);
        return;
    }
    value14 = sdiv<S32>(arg5, 2u);
    value10 = arg1 + (value14 << 2);
    if (arg2 == arg3) {
        value11 = arg3;
        word0 = value11;
        goto done20;
    }
    value9 = U32(S32((arg3 - arg2)) >> (2 & 31));
    word0 = value8 + (load<U32>(value10, 0) << 3);
    value18 = load<F64>(word0, 0);
    value11 = arg2;
    do {
        value12 = value9 >> 1;
        value13 = value11 + (value12 << 2);
        word0 = value13;
        word2 = value8 + (load<U32>(value13, 0) << 3);
        value13 = load<F64>(word2, 0) < value18;
        value11 = value13 ? (word0 + 4u) : value11;
        value9 = value13 ? (value9 + (value12 ^ 4294967295u)) : value12;
    } while (value9);
    word0 = arg2;
done20:;
    value8 = word0;
    value13 = U32(S32((value11 - value8)) >> (2 & 31));
done14:;
    arg6 = arg6 - value13;
    arg5 = arg5 - value14;
    value8 = value11;
    if (arg2 == value10) goto done23;
    value8 = value10;
    if (arg2 == value11) goto done23;
    if (arg2 == (value10 + 4u)) {
        value9 = load<U32>(value10, 0);
        word1 = arg2;
        arg2 = ((value11 - value10) - 4u) & 4294967292u;
        value8 = buffers447(value10, word1, arg2) + arg2;
        store<U32>(value8, 0, value9);
        goto done23;
    }
    if (value11 == (arg2 + 4u)) {
        value9 = value11 - 4u;
        arg2 = load<U32>(value9, 0);
        value8 = value11;
        if (value9 != value10) {
            do {
                value8 = value8 - 4u;
                value9 = value9 - 4u;
                store<U32>(value8, 0, load<U32>(value9, 0));
            } while (value9 != value10);
        }
        store<U32>(value10, 0, arg2);
        goto done23;
    }
    value8 = arg2;
    value12 = value10;
    value17 = S32((value11 - arg2)) >> (2 & 31);
    value9 = value17;
    word0 = value9;
    value16 = S32((arg2 - value10)) >> (2 & 31);
    value15 = value16;
    word0 = value15;
    if (value16 == value17) {
        do {
            value9 = load<U32>(value12, 0);
            store<U32>(value12, 0, load<U32>(value8, 0));
            store<U32>(value8, 0, value9);
            value8 = value8 + 4u;
            value12 = value12 + 4u;
            word0 = value12;
        } while (word0 != arg2);
        value8 = arg2;
        goto done23;
    }
    do {
        arg2 = value9;
        value9 = srem<S32>(value15, arg2);
        value15 = arg2;
    } while (value9);
    if (value15) {
        arg2 = value10 + (value15 << 2);
        do {
            arg2 = arg2 - 4u;
            value8 = value16 << 2;
            value12 = arg2 + value8;
            value15 = load<U32>(arg2, 0);
            value9 = arg2;
            do {
                word0 = value9;
                value9 = value12;
                store<U32>(word0, 0, load<U32>(value9, 0));
                value12 = S32((value11 - value9)) >> (2 & 31);
                value12 = U32(S32(value12) > S32(value16)) ? (value8 + value9) : (value10 + ((value16 - value12) << 2));
                word0 = value12;
            } while (word0 != arg2);
            store<U32>(value9, 0, value15);
        } while (arg2 != value10);
    }
    value8 = value10 + (value17 << 2);
done23:;
    if (S32((value13 + value14)) < S32((arg5 + arg6))) {
        recordwriters1492(arg1, value10, value8, arg4, value14, value13, arg7, arg8);
        arg1 = value8;
        word0 = value11;
        goto done34;
    }
    recordwriters1492(value8, value11, arg3, arg4, arg5, arg6, arg7, arg8);
    arg6 = value13;
    arg5 = value14;
    arg3 = value8;
    word0 = value10;
done34:;
    arg2 = word0;
    if (arg6) goto repeat3;
    goto done2;
done4:;
    if (arg2 == arg3) goto done2;
    value8 = arg7;
    value9 = arg2;
    do {
        store<U32>(value8, 0, load<U32>(value9, 0));
        value8 = value8 + 4u;
        value9 = value9 + 4u;
        word0 = value9;
    } while (word0 != arg3);
    if (arg7 == value8) goto done2;
    do {
        if (arg1 == arg2) {
            do {
                arg3 = arg3 - 4u;
                value8 = value8 - 4u;
                store<U32>(arg3, 0, load<U32>(value8, 0));
            } while (arg7 != value8);
            goto done2;
        }
        arg3 = arg3 - 4u;
        arg6 = arg2 - 4u;
        arg5 = load<U32>(arg6, 0);
        word1 = arg5;
        arg8 = value8 - 4u;
        value10 = load<U32>(arg8, 0);
        word3 = load<U32>(arg4, 0);
        value11 = load<U32>(word3, 0) + 10824u;
        decimal3 = load<F64>((value11 + (value10 << 3)), 0u);
        arg5 = decimal3 < (load<F64>((value11 + (arg5 << 3)), 0u));
        store<U32>(arg3, 0, (arg5 ? word1 : value10));
        arg2 = arg5 ? arg6 : arg2;
        value8 = arg5 ? value8 : arg8;
        word0 = value8;
    } while (word0 != arg7);
done2:;
}

// 原函式 1494
void recordwriters1494(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0;
    U32 frame = 0, value17 = 0;
    frame = clientmem::pushframe(48);
    value6 = load<F32>(5309336u, 0);
    value17 = load<U32>(5310040u, 0);
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 4);
    value2 = load<F32>(arg2, 8);
    value8 = load<F32>(arg2, 12);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value2 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    value11 = __builtin_wasm_max_f32((value3 + -20.0f), 0.0f);
    store<F32>(frame, 8, value11);
    browserhooks723((frame + 24u), (value17 + 8u), (frame + 8u));
    value12 = load<F32>(frame, 28);
    value13 = load<F32>(frame, 44);
    value14 = load<F32>(frame, 32);
    value9 = load<F32>(frame, 24);
    value10 = load<F32>(frame, 40);
    value5 = load<F32>(frame, 36) + 20.0f;
    value7 = ((__builtin_wasm_max_f32((value4 + -6.0f), 0.0f)) + 0.0f) + 6.0f;
    value7 = U32(value7 > 0.0f) ? value7 : 0.0f;
    value15 = __builtin_wasm_max_f32(value7, 48.0f);
    store<F32>(arg1, 12, (U32(value5 > value15) ? value5 : value15));
    value10 = value10 + 20.0f;
    value5 = ((__builtin_wasm_max_f32((value2 + -6.0f), 0.0f)) + 0.0f) + 6.0f;
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value2 = U32(value2 > value5) ? value2 : value5;
    store<F32>(arg1, 16, (U32(value2 < value10) ? value10 : value2));
    value9 = value9 + 20.0f;
    value2 = ((__builtin_wasm_max_f32((value3 + -6.0f), 0.0f)) + 0.0f) + 6.0f;
    value2 = U32(value2 > 0.0f) ? value2 : 0.0f;
    value3 = U32(value2 < value3) ? value3 : value2;
    store<F32>(arg1, 0, (U32(value3 < value9) ? value9 : value3));
    value3 = value14 + 20.0f;
    value6 = (U32(value6 < 0.0f) ? value11 : value6) + 20.0f;
    value2 = U32(value2 < value6) ? value6 : value2;
    store<F32>(arg1, 8, (U32(value2 < value3) ? value3 : value2));
    value3 = value13 + 20.0f;
    value2 = ((__builtin_wasm_max_f32((value8 + -6.0f), 0.0f)) + 0.0f) + 6.0f;
    value2 = U32(value2 > 0.0f) ? value2 : 0.0f;
    value2 = U32(value2 < value8) ? value8 : value2;
    store<F32>(arg1, 20, (U32(value2 < value3) ? value3 : value2));
    value3 = value12 + 20.0f;
    value4 = U32(value4 > value7) ? value4 : value7;
    store<F32>(arg1, 4, (U32(value3 > value4) ? value3 : value4));
    clientmem::popframe(frame, 48);
}

// 原函式 1496
void recordwriters1496(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 maximum3;
    F32 maximum4;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 maximum;
    F32 maximum2;
    frame = clientmem::pushframe(48);
    if (load<U8>(5736296u, 0)) goto done2;
    value4 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 8);
    value7 = load<F32>(arg2, 12);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    maximum = __builtin_wasm_max_f32((value6 + -20.0f), 0.0f);
    store<F32>(frame, 16, maximum);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    maximum2 = __builtin_wasm_max_f32((value4 + -20.0f), 0.0f);
    store<F32>(frame, 8, maximum2);
    arg2 = frame + 24u;
    value3 = frame + 8u;
    browserhooks2074(arg2, value3);
    value12 = load<F32>(frame, 24);
    value13 = load<F32>(frame, 32);
    value15 = load<F32>(frame, 36);
    value14 = load<F32>(frame, 40);
    value8 = load<F32>(frame, 28);
    value9 = load<F32>(frame, 44);
    store<F32>(frame, 16, maximum);
    store<F32>(frame, 8, maximum2);
    value10 = value9 + 20.0f;
    maximum3 = __builtin_wasm_max_f32((value7 - value10), 0.0f);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((maximum3 + -20.0f), 0.0f)));
    value11 = value8 + 20.0f;
    maximum4 = __builtin_wasm_max_f32((value5 - value11), 0.0f);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((maximum4 + -20.0f), 0.0f)));
    recordwriters2073(arg2, value3);
    store<F32>(5736268u, 0, maximum3);
    store<F32>(5736264u, 0, value6);
    store<F32>(5736260u, 0, maximum4);
    store<F32>(5736256u, 0, value4);
    store<F32>(5736252u, 0, value10);
    value14 = value14 + 20.0f;
    store<F32>(5736248u, 0, value14);
    value15 = value15 + 20.0f;
    store<F32>(5736244u, 0, value15);
    value13 = value13 + 20.0f;
    store<F32>(5736240u, 0, value13);
    store<F32>(5736236u, 0, value11);
    value12 = value12 + 20.0f;
    store<F32>(5736232u, 0, value12);
    store<F32>(5736228u, 0, value7);
    store<F32>(5736224u, 0, value6);
    store<F32>(5736220u, 0, value5);
    store<F32>(5736216u, 0, value4);
    value7 = load<F32>(frame, 44) + 20.0f;
    store<F32>(5736292u, 0, value7);
    value4 = load<F32>(frame, 40) + 20.0f;
    store<F32>(5736288u, 0, value4);
    value8 = load<F32>(frame, 36) + 20.0f;
    store<F32>(5736284u, 0, value8);
    value5 = load<F32>(frame, 32) + 20.0f;
    store<F32>(5736280u, 0, value5);
    value9 = load<F32>(frame, 28) + 20.0f;
    store<F32>(5736276u, 0, value9);
    value6 = load<F32>(frame, 24) + 20.0f;
    store<F32>(5736272u, 0, value6);
    store<F32>(5736212u, 0, ((value10 + 0.0f) + value7));
    store<F32>(5736204u, 0, ((value15 + 0.0f) + value8));
    store<F32>(5736196u, 0, ((value11 + 0.0f) + value9));
    value7 = U32(value14 > 0.0f) ? value14 : 0.0f;
    store<F32>(5736208u, 0, (U32(value4 > value7) ? value4 : value7));
    value4 = U32(value13 > 0.0f) ? value13 : 0.0f;
    store<F32>(5736200u, 0, (U32(value4 < value5) ? value5 : value4));
    value4 = U32(value12 > 0.0f) ? value12 : 0.0f;
    store<F32>(5736192u, 0, (U32(value4 < value6) ? value6 : value4));
    if (load<U8>(5736296u, 0)) goto done2;
    store<U8>(5736296u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5736208u, 0));
    store<U64>(arg1, 8, load<U64>(5736200u, 0));
    store<U64>(arg1, 0, load<U64>(5736192u, 0));
    clientmem::popframe(frame, 48);
}

// 原函式 1497
void recordwriters1497(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, real1;
    F32 maximum;
    frame = clientmem::pushframe(128);
    if (load<U8>(5693120u, 0)) goto done2;
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    arg2 = load<U32>(5692960u, 0);
    value8 = load<F32>(frame, 84);
    store<F32>(frame, 28, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    real1 = load<F32>(frame, 80) + -20.0f;
    value9 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 24, value9);
    value10 = load<F32>(frame, 76);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    real1 = load<F32>(frame, 72) + -20.0f;
    store<F32>(frame, 16, __builtin_wasm_max_f32(real1, 0.0f));
    value3 = frame + 104u;
    browserhooks723(value3, (arg2 + 8u), (frame + 16u));
    real1 = value8;
    value8 = load<F32>(frame, 124) + 20.0f;
    value5 = __builtin_wasm_max_f32((real1 - value8), 0.0f);
    store<F32>(frame, 84, value5);
    store<U64>(frame, 48, load<U64>(frame, 80));
    real1 = value10;
    value10 = load<F32>(frame, 108) + 20.0f;
    value6 = __builtin_wasm_max_f32((real1 - value10), 0.0f);
    store<F32>(frame, 76, value6);
    store<U64>(frame, 40, load<U64>(frame, 72));
    value11 = load<F32>(frame, 104);
    value12 = load<F32>(frame, 112);
    value13 = load<F32>(frame, 120);
    value15 = load<F32>(frame, 116);
    recordwriters1212(value3, load<U32>(5692964u, 0), (frame + 72u));
    store<U64>(frame, 32, load<U64>(frame, 120));
    store<U64>(frame, 24, load<U64>(frame, 112));
    value16 = load<F32>(frame, 124);
    maximum = __builtin_wasm_max_f32((value5 - value16), 0.0f);
    store<F32>(frame, 84, maximum);
    store<U64>(frame, 8, load<U64>(frame, 80));
    store<U64>(frame, 16, load<U64>(frame, 104));
    value18 = load<F32>(frame, 108);
    value7 = __builtin_wasm_max_f32((value6 - value18), 0.0f);
    store<F32>(frame, 76, value7);
    store<U64>(frame, 0, load<U64>(frame, 72));
    value5 = load<F32>(frame, 112);
    value6 = load<F32>(frame, 120);
    value14 = load<F32>(frame, 104);
    value19 = load<F32>(frame, 116);
    arg2 = load<U32>(5692968u, 0);
    store<F32>(frame, 100, (__builtin_wasm_max_f32((maximum + -20.0f), 0.0f)));
    store<F32>(frame, 96, value9);
    store<F32>(frame, 92, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    real1 = load<F32>(frame, 72) + -20.0f;
    store<F32>(frame, 88, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1459(value3, (arg2 + 8u), (frame + 88u));
    store<U64>(5693000u, 0, load<U64>(frame, 56));
    store<U64>(5693008u, 0, load<U64>(value4, 0));
    real1 = value16 + (value8 + 0.0f);
    value16 = load<F32>(frame, 124) + 20.0f;
    store<F32>(5692996u, 0, (real1 + value16));
    value15 = value15 + 20.0f;
    value17 = load<F32>(frame, 116) + 20.0f;
    store<F32>(5692988u, 0, ((value19 + (value15 + 0.0f)) + value17));
    real1 = value18 + (value10 + 0.0f);
    value18 = load<F32>(frame, 108) + 20.0f;
    store<F32>(5692980u, 0, (real1 + value18));
    value9 = load<F32>(frame, 120) + 20.0f;
    value13 = value13 + 20.0f;
    value7 = U32(value13 > 0.0f) ? value13 : 0.0f;
    value6 = U32(value6 > value7) ? value6 : value7;
    store<F32>(5692992u, 0, (U32(value6 < value9) ? value9 : value6));
    value6 = load<F32>(frame, 112) + 20.0f;
    value12 = value12 + 20.0f;
    value7 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value5 = U32(value5 > value7) ? value5 : value7;
    store<F32>(5692984u, 0, (U32(value5 < value6) ? value6 : value5));
    value5 = load<F32>(frame, 104) + 20.0f;
    value11 = value11 + 20.0f;
    value7 = U32(value11 > 0.0f) ? value11 : 0.0f;
    value14 = U32(value7 < value14) ? value14 : value7;
    store<F32>(5692976u, 0, (U32(value5 > value14) ? value5 : value14));
    arg2 = U32(load<U8>(5693120u, 0));
    store<F32>(5693036u, 0, value8);
    store<F32>(5693032u, 0, value13);
    store<F32>(5693028u, 0, value15);
    store<F32>(5693024u, 0, value12);
    store<F32>(5693020u, 0, value10);
    store<F32>(5693016u, 0, value11);
    store<U64>(5693048u, 0, load<U64>(frame, 48));
    store<U64>(5693040u, 0, load<U64>(frame, 40));
    store<U64>(5693072u, 0, load<U64>(frame, 32));
    store<U64>(5693064u, 0, load<U64>(frame, 24));
    store<U64>(5693056u, 0, load<U64>(frame, 16));
    store<U64>(5693088u, 0, load<U64>(frame, 8));
    store<U64>(5693080u, 0, load<U64>(frame, 0));
    store<F32>(5693116u, 0, value16);
    store<F32>(5693112u, 0, value9);
    store<F32>(5693108u, 0, value17);
    store<F32>(5693104u, 0, value6);
    store<F32>(5693100u, 0, value18);
    store<F32>(5693096u, 0, value5);
    if (arg2) goto done2;
    store<U8>(5693120u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5692992u, 0));
    store<U64>(arg1, 8, load<U64>(5692984u, 0));
    store<U64>(arg1, 0, load<U64>(5692976u, 0));
    clientmem::popframe(frame, 128);
}

// 原函式 1498
void recordwriters1498(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, real1;
    U64 value12 = 0;
    frame = clientmem::pushframe(80);
    if (load<U8>(4662160u, 0)) goto done2;
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    value12 = load<U64>(arg2, 0);
    real1 = load<F32>(frame, 52);
    value4 = load<F32>(4662040u, 0);
    value3 = __builtin_wasm_max_f32((real1 - value4), 0.0f);
    store<F32>(frame, 52, value3);
    store<U64>(frame, 16, load<U64>(frame, 48));
    real1 = load<F32>(frame, 44) - value4;
    value6 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 44, value6);
    store<U64>(frame, 24, value12);
    store<U64>(frame, 8, load<U64>(frame, 40));
    value5 = load<F32>(4662036u, 0);
    recordwriters1215((frame + 56u), load<U32>(4662044u, 0), (frame + 40u));
    value10 = load<F32>(frame, 48);
    store<F32>(frame, 72, value10);
    arg2 = frame + 64u;
    value7 = load<F32>(arg2, 0);
    value8 = load<F32>(frame, 40);
    value7 = U32(value7 > value8) ? value7 : value8;
    store<F32>(arg2, 0, value7);
    store<F32>(frame, 60, value6);
    store<F32>(frame, 56, value8);
    store<U64>(4662136u, 0, load<U64>(frame, 56));
    store<F32>(frame, 76, value3);
    store<U64>(4662152u, 0, load<U64>(frame, 72));
    value9 = load<F32>(frame, 68);
    value11 = U32(value6 < value9) ? value9 : value6;
    store<F32>(frame, 68, value11);
    store<U64>(4662144u, 0, load<U64>(arg2, 0));
    arg2 = U32(load<U8>(4662160u, 0));
    value9 = value4 + 0.0f;
    store<F32>(4662076u, 0, (value9 + value3));
    value3 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(4662072u, 0, (U32(value3 < value10) ? value10 : value3));
    store<F32>(4662068u, 0, (value9 + value11));
    store<F32>(4662064u, 0, (U32(value3 < value7) ? value7 : value3));
    store<F32>(4662060u, 0, (value9 + value6));
    store<F32>(4662056u, 0, (U32(value3 < value8) ? value8 : value3));
    store<U64>(4662088u, 0, load<U64>(frame, 32));
    store<U64>(4662080u, 0, load<U64>(frame, 24));
    store<F32>(4662116u, 0, value4);
    store<F32>(4662112u, 0, value5);
    store<F32>(4662108u, 0, value4);
    store<F32>(4662104u, 0, value5);
    store<F32>(4662100u, 0, value4);
    store<F32>(4662096u, 0, value5);
    store<U64>(4662128u, 0, load<U64>(frame, 16));
    store<U64>(4662120u, 0, load<U64>(frame, 8));
    if (arg2) goto done2;
    store<U8>(4662160u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(4662072u, 0));
    store<U64>(arg1, 8, load<U64>(4662064u, 0));
    store<U64>(arg1, 0, load<U64>(4662056u, 0));
    clientmem::popframe(frame, 80);
}

// 原函式 1502
void recordwriters1502(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, real1;
    U64 value13 = 0, value14 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(5188728u, 0)) goto done2;
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U32>(frame, 80, load<U32>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    store<U32>(frame, 84, 1110704128u);
    store<U32>(frame, 76, 1110704128u);
    arg2 = frame + 88u;
    recordwriters2208(arg2, (frame + 72u));
    store<U32>(frame, 100, 1110704128u);
    store<U64>(frame, 24, load<U64>(frame, 96));
    store<U32>(frame, 108, 1110704128u);
    store<U64>(frame, 32, load<U64>(frame, 104));
    store<U32>(frame, 92, 1110704128u);
    store<U64>(frame, 16, load<U64>(frame, 88));
    real1 = load<F32>(frame, 60) + -45.0f;
    value4 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 60, value4);
    real1 = load<F32>(frame, 68) + -45.0f;
    value7 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 68, value7);
    value5 = load<F32>(frame, 96);
    value6 = load<F32>(frame, 104);
    value8 = load<F32>(frame, 88);
    store<U64>(frame, 80, load<U64>(value3, 0));
    store<F32>(frame, 68, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<U64>(frame, 72, load<U64>(frame, 56));
    store<F32>(frame, 60, (__builtin_wasm_max_f32((value4 + -20.0f), 0.0f)));
    value4 = load<F32>(frame, 56);
    store<U64>(frame, 8, load<U64>(value3, 0));
    store<U64>(frame, 0, load<U64>(frame, 56));
    recordwriters2207(arg2, (frame + 56u));
    store<U64>(5188720u, 0, load<U64>(frame, 104));
    store<U64>(5188712u, 0, load<U64>(frame, 96));
    store<U64>(5188704u, 0, load<U64>(frame, 88));
    value7 = load<F32>(frame, 96);
    value9 = load<F32>(frame, 104);
    value10 = load<F32>(frame, 88);
    value11 = load<F32>(frame, 92);
    value12 = load<F32>(frame, 100);
    store<F32>(5188604u, 0, (load<F32>(frame, 108) + 65.0f));
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    value6 = U32(value4 > value6) ? value4 : value6;
    store<F32>(5188600u, 0, (U32(value6 < value9) ? value9 : value6));
    store<F32>(5188596u, 0, (value12 + 65.0f));
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value5 = U32(value4 > value5) ? value4 : value5;
    store<F32>(5188592u, 0, (U32(value5 < value7) ? value7 : value5));
    store<F32>(5188588u, 0, (value11 + 65.0f));
    value5 = U32(value8 > 0.0f) ? value8 : 0.0f;
    value5 = U32(value4 > value5) ? value4 : value5;
    store<F32>(5188584u, 0, (U32(value5 < value10) ? value10 : value5));
    store<U64>(5188616u, 0, load<U64>(frame, 48));
    store<U64>(5188608u, 0, load<U64>(frame, 40));
    store<U64>(5188624u, 0, load<U64>(frame, 16));
    store<U64>(5188632u, 0, load<U64>(frame, 24));
    store<U64>(5188640u, 0, load<U64>(frame, 32));
    value13 = load<U64>(frame, 80);
    value14 = load<U64>(frame, 72);
    store<U32>(5188668u, 0, 1101004800u);
    store<U32>(5188676u, 0, 1101004800u);
    store<U32>(5188684u, 0, 1101004800u);
    store<F32>(5188680u, 0, value4);
    store<F32>(5188672u, 0, value4);
    store<F32>(5188664u, 0, value4);
    store<U64>(5188648u, 0, value14);
    store<U64>(5188656u, 0, value13);
    store<U64>(5188688u, 0, load<U64>(frame, 0));
    store<U64>(5188696u, 0, load<U64>(frame, 8));
    if (load<U8>(5188728u, 0)) goto done2;
    store<U8>(5188728u, 0, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(5188584u, 0));
    store<U64>(arg1, 16, load<U64>(5188600u, 0));
    store<U64>(arg1, 8, load<U64>(5188592u, 0));
    clientmem::popframe(frame, 112);
}

// 原函式 1503
void recordwriters1503(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, real0, real1;
    frame = clientmem::pushframe(80);
    if (load<U8>(5189008u, 0)) goto done2;
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    value5 = paths389(5184756u);
    real1 = load<F32>(frame, 52);
    value6 = load<F32>(5184800u, 0);
    value7 = F32((F64(value6) * 1.4));
    store<F32>(frame, 52, (__builtin_wasm_max_f32((real1 - value7), 0.0f)));
    store<U64>(frame, 16, load<U64>(frame, 48));
    real1 = load<F32>(frame, 44) - value7;
    store<F32>(frame, 44, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 8, load<U64>(frame, 40));
    value10 = load<F32>(5184796u, 0);
    value9 = load<F32>(frame, 48);
    value8 = load<F32>(frame, 40);
    recordwriters2236((frame + 56u), (frame + 40u));
    store<U64>(5189000u, 0, load<U64>(frame, 72));
    value3 = frame + 64u;
    store<U64>(5188992u, 0, load<U64>(value3, 0));
    store<U64>(5188984u, 0, load<U64>(frame, 56));
    value4 = value7 + 0.0f;
    store<F32>(5188924u, 0, (value4 + load<F32>(frame, 76)));
    store<F32>(5188916u, 0, (value4 + load<F32>(frame, 68)));
    store<F32>(5188908u, 0, (value4 + load<F32>(frame, 60)));
    value4 = load<F32>(frame, 72);
    value11 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(5188920u, 0, (U32(value4 > value11) ? value4 : value11));
    value4 = value6 * value10;
    value4 = value4 + value4;
    real0 = value4;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done3;
    }
    word0 = 2147483648u;
done3:;
    arg2 = word0;
    value6 = load<F32>(value3, 0);
    value4 = value5 + (F32(S32((arg2 << 1))));
    value4 = U32(value4 > value8) ? value4 : value8;
    value5 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(5188912u, 0, (U32(value5 < value6) ? value6 : value5));
    value5 = load<F32>(frame, 56);
    value6 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(5188904u, 0, (U32(value5 > value6) ? value5 : value6));
    arg2 = U32(load<U8>(5189008u, 0));
    store<U64>(5188936u, 0, load<U64>(frame, 32));
    store<U64>(5188928u, 0, load<U64>(frame, 24));
    store<F32>(5188964u, 0, value7);
    store<F32>(5188960u, 0, value9);
    store<F32>(5188956u, 0, value7);
    store<F32>(5188952u, 0, value4);
    store<F32>(5188948u, 0, value7);
    store<F32>(5188944u, 0, value8);
    store<U64>(5188976u, 0, load<U64>(frame, 16));
    store<U64>(5188968u, 0, load<U64>(frame, 8));
    if (arg2) goto done2;
    store<U8>(5189008u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5188920u, 0));
    store<U64>(arg1, 8, load<U64>(5188912u, 0));
    store<U64>(arg1, 0, load<U64>(5188904u, 0));
    clientmem::popframe(frame, 80);
}

// 原函式 1504
void recordwriters1504(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 maximum3;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value19 = 0;
    F32 maximum;
    F32 value21 = 0, real1, real2;
    F32 maximum2;
    U32 word0, word2;
    if (load<U8>(5708020u, 0)) goto done2;
    value4 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    value2 = load<F32>(arg2, 0);
    value3 = load<F32>(arg2, 8);
    value10 = paths389(5707548u);
    value11 = load<F32>(5707588u, 0);
    value5 = load<F32>(5707592u, 0);
    value13 = paths389(5707596u);
    value14 = load<F32>(5707636u, 0);
    value8 = load<F32>(5707640u, 0);
    localization2245();
    value15 = paths389(5707648u);
    value16 = load<F32>(5707688u, 0);
    value12 = load<F32>(5707692u, 0);
    localization2244();
    value17 = paths389(5707700u);
    store<F32>(5707988u, 0, value3);
    store<F32>(5707980u, 0, value2);
    store<U64>(5707972u, 0, 4751297606875873280ull);
    store<U64>(5707964u, 0, 4751297606875873280ull);
    store<U64>(5707956u, 0, 4751297606875873280ull);
    store<F32>(5707948u, 0, value3);
    store<F32>(5707940u, 0, value2);
    store<F32>(5707908u, 0, value3);
    store<F32>(5707900u, 0, value2);
    store<U64>(5707892u, 0, 4751297606875873280ull);
    store<U64>(5707884u, 0, 4751297606875873280ull);
    store<U64>(5707876u, 0, 4751297606875873280ull);
    value6 = F32((F64(value5) * 1.4));
    maximum = __builtin_wasm_max_f32((value7 - value6), 0.0f);
    value9 = F32((F64(value8) * 1.4));
    value19 = __builtin_wasm_max_f32((maximum - value9), 0.0f);
    store<F32>(5707872u, 0, value19);
    store<F32>(5707868u, 0, value3);
    maximum2 = __builtin_wasm_max_f32((value4 - value6), 0.0f);
    value21 = __builtin_wasm_max_f32((maximum2 - value9), 0.0f);
    store<F32>(5707864u, 0, value21);
    store<F32>(5707860u, 0, value2);
    store<F32>(5707856u, 0, value9);
    store<F32>(5707848u, 0, value9);
    store<F32>(5707840u, 0, value9);
    store<F32>(5707832u, 0, maximum);
    store<F32>(5707828u, 0, value3);
    store<F32>(5707824u, 0, maximum2);
    store<F32>(5707820u, 0, value2);
    store<F32>(5707816u, 0, value6);
    word0 = 5707812u;
    real1 = value10;
    value5 = value5 * value11;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value5);
    store<F32>(5707808u, 0, value6);
    store<F32>(5707804u, 0, value5);
    store<F32>(5707800u, 0, value6);
    store<F32>(5707796u, 0, value5);
    store<F32>(5707792u, 0, value7);
    store<F32>(5707788u, 0, value3);
    store<F32>(5707784u, 0, value4);
    store<F32>(5707780u, 0, value2);
    value2 = F32((F64(value12) * 1.4));
    store<F32>(5707936u, 0, value2);
    store<F32>(5707928u, 0, value2);
    store<F32>(5707920u, 0, value2);
    word0 = 5707852u;
    real1 = value13;
    value3 = value8 * value14;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done5;
    }
    word2 = 2147483648u;
done5:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value3);
    store<F32>(5707844u, 0, value3);
    store<F32>(5707836u, 0, value3);
    value4 = __builtin_wasm_max_f32((value19 + -30.0f), 0.0f);
    store<F32>(5707912u, 0, value4);
    maximum3 = __builtin_wasm_max_f32((value21 + -30.0f), 0.0f);
    store<F32>(5707904u, 0, maximum3);
    value10 = load<F32>(5707744u, 0);
    value7 = F32((F64(value10) * 1.4));
    store<F32>(5708016u, 0, value7);
    store<F32>(5708008u, 0, value7);
    store<F32>(5708000u, 0, value7);
    value11 = __builtin_wasm_max_f32((value4 - value2), 0.0f);
    store<F32>(5707952u, 0, value11);
    value8 = __builtin_wasm_max_f32((maximum3 - value2), 0.0f);
    store<F32>(5707944u, 0, value8);
    word0 = 5707932u;
    real1 = value15;
    value4 = value12 * value16;
    value4 = value4 + value4;
    real2 = value4;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value4);
    store<F32>(5707924u, 0, value4);
    store<F32>(5707916u, 0, value4);
    value2 = (((((value6 + 0.0f) + value9) + 30.0f) + value2) + 30.0f) + value7;
    store<F32>(5707776u, 0, value2);
    store<F32>(5707768u, 0, value2);
    store<F32>(5707760u, 0, value2);
    store<F32>(5707992u, 0, (__builtin_wasm_max_f32((value11 + -30.0f), 0.0f)));
    store<F32>(5707984u, 0, (__builtin_wasm_max_f32((value8 + -30.0f), 0.0f)));
    word0 = 5708012u;
    real1 = value17;
    value2 = value10 * load<F32>(5707740u, 0);
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done9;
    }
    word2 = 2147483648u;
done9:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value2);
    store<F32>(5708004u, 0, value2);
    store<F32>(5707996u, 0, value2);
    value6 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value3 = __builtin_wasm_max_f32((U32(value3 > value6) ? value3 : value6), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 < value4) ? value4 : value3), 0.0f);
    value2 = U32(value2 > value3) ? value2 : value3;
    store<F32>(5707772u, 0, value2);
    store<F32>(5707764u, 0, value2);
    store<F32>(5707756u, 0, value2);
    if (load<U8>(5708020u, 0)) goto done2;
    store<U8>(5708020u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5707772u, 0));
    store<U64>(arg1, 8, load<U64>(5707764u, 0));
    store<U64>(arg1, 0, load<U64>(5707756u, 0));
}

// 原函式 1505
void recordwriters1505(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0;
    U64 value5 = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 maximum;
    F32 maximum2;
    F32 real1;
    frame = clientmem::pushframe(80);
    value4 = arg2 + 15424u;
    if (load<U8>(arg2, 15568)) goto done2;
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    store<U64>(frame, 32, load<U64>(arg3, 8));
    value5 = load<U64>(arg3, 0);
    real1 = load<F32>(frame, 52) + -380.0f;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 52, maximum);
    store<U64>(frame, 16, load<U64>(frame, 48));
    store<U64>(frame, 24, value5);
    real1 = load<F32>(frame, 44) + -380.0f;
    maximum2 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 44, maximum2);
    store<U64>(frame, 8, load<U64>(frame, 40));
    buffers2255((frame + 56u), (arg2 + 72u), (frame + 40u));
    store<U64>((arg2 + 15520u), 0u, load<U64>(frame, 72));
    arg3 = frame + 64u;
    store<U64>((arg2 + 15512u), 0u, load<U64>(arg3, 0));
    store<U64>(arg2, 15504, load<U64>(frame, 56));
    value10 = load<F32>(frame, 60);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((maximum2 - value10), 0.0f)));
    value11 = load<F32>(frame, 76);
    store<F32>(frame, 52, (__builtin_wasm_max_f32((maximum - value11), 0.0f)));
    value7 = load<F32>(arg3, 0);
    value8 = load<F32>(frame, 72);
    value9 = load<F32>(frame, 56);
    value12 = load<F32>(frame, 68);
    store<U64>((arg2 + 15536u), 0u, load<U64>(frame, 48));
    store<U64>(arg2, 15528, load<U64>(frame, 40));
    store<F32>(arg2, 15444, ((value11 + 380.0f) + 10.0f));
    store<F32>(arg2, 15440, (__builtin_wasm_max_f32((U32(value8 > 510.0f) ? value8 : 510.0f), 0.0f)));
    store<F32>(arg2, 15436, ((value12 + 380.0f) + 10.0f));
    store<F32>(arg2, 15432, (__builtin_wasm_max_f32((U32(value7 > 510.0f) ? value7 : 510.0f), 0.0f)));
    store<F32>(arg2, 15428, ((value10 + 380.0f) + 10.0f));
    store<F32>(arg2, 15424, (__builtin_wasm_max_f32((U32(value9 > 510.0f) ? value9 : 510.0f), 0.0f)));
    value5 = load<U64>(frame, 32);
    value6 = load<U64>(frame, 24);
    store<U64>(arg2, 15464, 4881339047256981504ull);
    store<U64>(arg2, 15472, 4881339047256981504ull);
    store<U64>(arg2, 15480, 4881339047256981504ull);
    store<U64>(arg2, 15448, value6);
    store<U64>((arg2 + 15456u), 0u, value5);
    value5 = load<U64>(frame, 16);
    value6 = load<U64>(frame, 8);
    store<U64>(arg2, 15560, 4692750811720056832ull);
    store<U64>(arg2, 15552, 4692750811720056832ull);
    store<U64>(arg2, 15544, 4692750811720056832ull);
    store<U64>(arg2, 15488, value6);
    store<U64>((arg2 + 15496u), 0u, value5);
    if (load<U8>(arg2, 15568)) goto done2;
    store<U8>(arg2, 15568, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 80);
}

// 原函式 1511
void recordwriters1511(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1, real2;
    frame = clientmem::pushframe(48);
    if (load<U8>(arg2, 916)) goto done2;
    value4 = arg2 + 4u;
    indirect1510(value4);
    value15 = paths389(value4);
    value16 = load<F32>(arg2, 44);
    value5 = load<F32>(arg2, 48);
    value7 = load<F32>(arg3, 0);
    value8 = load<F32>(arg3, 8);
    browserhooks1509((frame + 24u), (arg2 + 64u), arg3);
    value9 = load<F32>(arg3, 0);
    store<F32>(frame, 24, value9);
    value10 = load<F32>(arg3, 8);
    store<F32>(frame, 40, value10);
    store<U64>(frame, 8, load<U64>(frame, 32));
    store<U64>(frame, 16, load<U64>(frame, 40));
    store<U64>(frame, 0, load<U64>(frame, 24));
    value11 = load<F32>(frame, 32);
    value12 = load<F32>(frame, 28);
    value13 = load<F32>(frame, 36);
    value14 = load<F32>(frame, 44);
    value6 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 888, value6);
    store<F32>(arg2, 884, value8);
    store<F32>(arg2, 880, value6);
    word0 = arg2;
    real1 = value15;
    value5 = value5 * value16;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value5 = real1 + (F32(S32((word2 << 1))));
    value5 = U32(value5 > value7) ? value5 : value7;
    store<F32>(word0, 876, value5);
    store<F32>(arg2, 872, value6);
    store<F32>(arg2, 868, value7);
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 864, (U32(value6 < value14) ? value14 : value6));
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 860, (U32(value8 < value10) ? value10 : value8));
    store<F32>(arg2, 856, (U32(value6 < value13) ? value13 : value6));
    store<F32>(arg2, 848, (U32(value6 < value12) ? value12 : value6));
    value7 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 844, (U32(value7 < value9) ? value9 : value7));
    value7 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(arg2, 852, (U32(value7 < value11) ? value11 : value7));
    store<U64>(arg2, 892, load<U64>(frame, 0));
    store<U64>(arg2, 900, load<U64>(frame, 8));
    store<U64>(arg2, 908, load<U64>(frame, 16));
    if (load<U8>(arg2, 916)) goto done2;
    store<U8>(arg2, 916, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 844));
    store<U64>(arg1, 16, load<U64>(arg2, 860));
    store<U64>(arg1, 8, load<U64>(arg2, 852));
    clientmem::popframe(frame, 48);
}

// 原函式 1512
void recordwriters1512(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word2;
    value4 = load<U32>(arg2, 4);
    if (value4) {
        value5 = load<U32>(arg2, 0);
        value7 = value4 - 1u;
        value6 = value4 & 3u;
        if (!value6) {
            value3 = value4;
            word0 = value5;
            goto done4;
        }
        value3 = value4;
        value2 = value5;
        do {
            word2 = (U32(load<U8>(value2, 0)) & 253u) == 60u;
            value3 = word2 ? (value3 + 3u) : value3;
            ++value2;
            ++value8;
            word0 = value8;
        } while (word0 != value6);
        word0 = value5 + value6;
    done4:;
        value2 = word0;
        value6 = value4 + value5;
        if (value7 > 2u) {
            do {
                word2 = (U32(load<U8>(value2, 0)) & 253u) == 60u;
                value3 = word2 ? (value3 + 3u) : value3;
                word2 = (U32(load<U8>(value2, 1)) & 253u) == 60u;
                value3 = word2 ? (value3 + 3u) : value3;
                word2 = (U32(load<U8>(value2, 2)) & 253u) == 60u;
                value3 = word2 ? (value3 + 3u) : value3;
                word2 = (U32(load<U8>(value2, 3)) & 253u) == 60u;
                value3 = word2 ? (value3 + 3u) : value3;
                value2 = value2 + 4u;
                word0 = value2;
            } while (word0 != value6);
        }
        if (value3 != value4) goto done2;
    }
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    return;
done2:;
    arg2 = 5402720u;
    if (value3 >= 16384u) {
        if (!load<U8>(5419116u, 0)) {
            store<U64>(5419104u, 0, 0ull);
            store<U32>(5419112u, 0, 0u);
            store<U8>(5419116u, 0, 1u);
        }
        resizetextzeroed(5419104u, value3);
        word0 = load<U32>(5419104u, 0);
        word2 = S32(load<S8>(5419115u, 0)) < 0;
        arg2 = word2 ? word0 : 5419104u;
    }
    if (!(value4 & 1u)) {
        value2 = arg2;
        goto done11;
    }
    value2 = load<U8>(value5, 0);
    switch ((value2 - 60u)) {
        case 0: goto done15;
        case 1: goto done14;
        case 2: goto done16;
        default: goto done14;
    }
done16:;
    store<U32>(arg2, 0, 997484326u);
    word0 = arg2 + 4u;
    goto done13;
done15:;
    store<U32>(arg2, 0, 997485606u);
    word0 = arg2 + 4u;
    goto done13;
done14:;
    store<U8>(arg2, 0, value2);
    word0 = arg2 + 1u;
done13:;
    value2 = word0;
    ++value5;
done11:;
    if (!value7) goto branch17;
repeat18:;
    value4 = load<U8>(value5, 0);
    switch ((value4 - 60u)) {
        case 0: goto done22;
        case 1: goto done20;
        case 2: goto done21;
        default: goto done20;
    }
done22:;
    store<U32>(value2, 0, 997485606u);
    word0 = value2 + 4u;
    goto done19;
done21:;
    store<U32>(value2, 0, 997484326u);
    word0 = value2 + 4u;
    goto done19;
done20:;
    store<U8>(value2, 0, value4);
    word0 = value2 + 1u;
done19:;
    value2 = word0;
    value4 = load<U8>(value5, 1);
    switch ((value4 - 60u)) {
        case 0: goto done25;
        case 1: goto done24;
        case 2: goto done26;
        default: goto done24;
    }
done26:;
    store<U32>(value2, 0, 997484326u);
    word0 = value2 + 4u;
    goto done23;
done25:;
    store<U32>(value2, 0, 997485606u);
    word0 = value2 + 4u;
    goto done23;
done24:;
    store<U8>(value2, 0, value4);
    word0 = value2 + 1u;
done23:;
    value2 = word0;
    value5 = value5 + 2u;
    word0 = value5;
    if (word0 != value6) goto repeat18;
branch17:;
    store<U32>(arg1, 4, value3);
    store<U32>(arg1, 0, arg2);
}

// 原函式 1518
U32 recordwriters1518(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    value3 = arg1;
    word1 = value3;
    if ((arg2 ^ word1) & 3u) {
        value2 = U32(load<U8>(arg2, 0));
        goto done3;
    }
    if (arg2 & 3u) {
        do {
            value2 = load<U8>(arg2, 0);
            store<U8>(value3, 0, value2);
            if (!value2) goto done2;
            ++value3;
            ++arg2;
            word0 = arg2;
        } while ((word0 & 3u));
    }
    value2 = load<U32>(arg2, 0);
    if ((((value2 ^ 4294967295u) & (value2 - 16843009u)) & 2155905152u)) goto done3;
    do {
        store<U32>(value3, 0, value2);
        value2 = load<U32>(arg2, 4);
        value3 = value3 + 4u;
        arg2 = arg2 + 4u;
    } while (!(((value2 - 16843009u) & (value2 ^ 4294967295u)) & 2155905152u));
done3:;
    store<U8>(value3, 0, value2);
    if (!(value2 & 255u)) goto done2;
    do {
        value2 = load<U8>(arg2, 1);
        store<U8>(value3, 1, value2);
        ++value3;
        ++arg2;
    } while (value2);
done2:;
    return arg1;
}

// 原函式 1519
void recordwriters1519() {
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
}

// 原函式 1521
void recordwriters1521(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 maximum;
    F32 maximum3;
    F32 real1;
    F32 maximum2;
    U32 value10 = 0, word0, word2;
    value10 = arg2 + 60u;
    if (load<U8>(arg2, 204)) goto done2;
    value5 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 8);
    arg3 = arg2 + 4u;
    localization2320(arg3);
    value7 = paths389(arg3);
    store<U64>(arg2, 196, 4751297606875873280ull);
    store<U64>(arg2, 188, 4751297606875873280ull);
    store<U64>(arg2, 180, 4751297606875873280ull);
    store<F32>(arg2, 172, value4);
    store<F32>(arg2, 164, value3);
    maximum = __builtin_wasm_max_f32((value6 + -250.0f), 0.0f);
    store<F32>(arg2, 136, maximum);
    store<F32>(arg2, 132, value4);
    maximum2 = __builtin_wasm_max_f32((value5 + -250.0f), 0.0f);
    store<F32>(arg2, 128, maximum2);
    store<F32>(arg2, 124, value3);
    store<U64>(arg2, 116, 4862198748840329216ull);
    store<U64>(arg2, 108, 4862198748840329216ull);
    store<U64>(arg2, 100, 4862198748840329216ull);
    store<F32>(arg2, 96, value6);
    store<F32>(arg2, 92, value4);
    store<F32>(arg2, 88, value5);
    store<F32>(arg2, 84, value3);
    value4 = load<F32>(arg2, 48);
    value3 = F32((F64(value4) * 1.4));
    store<F32>(arg2, 160, value3);
    store<F32>(arg2, 152, value3);
    store<F32>(arg2, 144, value3);
    store<F32>(arg2, 176, (__builtin_wasm_max_f32((maximum - value3), 0.0f)));
    store<F32>(arg2, 168, (__builtin_wasm_max_f32((maximum2 - value3), 0.0f)));
    value3 = (value3 + 250.0f) + 30.0f;
    store<F32>(arg2, 80, value3);
    store<F32>(arg2, 72, value3);
    store<F32>(arg2, 64, value3);
    word0 = arg2;
    real1 = value7;
    value3 = value4 * load<F32>(arg2, 44);
    value3 = value3 + value3;
    if (__builtin_fabsf(value3) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 156, value3);
    store<F32>(arg2, 148, value3);
    store<F32>(arg2, 140, value3);
    maximum3 = __builtin_wasm_max_f32((U32(value3 > 500.0f) ? value3 : 500.0f), 0.0f);
    store<F32>(arg2, 76, maximum3);
    store<F32>(arg2, 68, maximum3);
    store<F32>(arg2, 60, maximum3);
    if (load<U8>(arg2, 204)) goto done2;
    store<U8>(arg2, 204, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value10, 0));
    store<U64>(arg1, 16, load<U64>(value10, 16));
    store<U64>(arg1, 8, load<U64>(value10, 8));
}

// 原函式 1522
void recordwriters1522() {
    owners551(5338616u);
    store<U64>(5338672u, 0, 4294967296ull);
    store<U32>(5338616u, 0, 4423928u);
    store<U8>(5338696u, 0, 0u);
    store<U8>(5338680u, 0, 0u);
    store<U8>(5338664u, 0, 0u);
    store<U8>(5338656u, 0, 0u);
    store<U8>(5338648u, 0, 0u);
    store<U8>(5338640u, 0, 0u);
}

// 原函式 1523
U32 recordwriters1523(U32 arg1, U32 arg2) {
    U32 word0;
    arg1 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        word0 = load<U32>((((((arg1 & 255u) * 10u) + ((arg1 & 65280u) >> 8)) << 2) + 5650824u), 0u);
        goto done4;
    }
    word0 = 0u;
done4:;
    return word0;
}

// 原函式 1526
void recordwriters1526(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value2 = arg1 == arg2;
    store<U8>(arg2, 12, value2);
    if (value2) goto done2;
    do {
        value2 = load<U32>(arg2, 8);
        if (load<U8>(value2, 12)) goto done2;
        value3 = load<U32>(value2, 8);
        value4 = load<U32>(value3, 0);
        if (value2 == value4) {
            value4 = load<U32>(value3, 4);
            if (!value4) goto done6;
            if (load<U8>(value4, 12)) goto done6;
            goto done4;
        done6:;
            if (arg2 == load<U32>(value2, 0)) {
                arg2 = value2;
                goto done7;
            }
            arg2 = load<U32>(value2, 4);
            arg1 = load<U32>(arg2, 0);
            store<U32>(value2, 4, arg1);
            word0 = arg2;
            if (arg1) {
                store<U32>(arg1, 8, value2);
                word1 = load<U32>(value2, 8);
                goto done9;
            }
            word1 = value3;
        done9:;
            store<U32>(word0, 8, word1);
            arg1 = load<U32>(value2, 8);
            store<U32>(U32(arg1 + U32(U32(load<U32>(arg1, 0) != value2) << 2)), 0u, arg2);
            store<U32>(arg2, 0, value2);
            store<U32>(value2, 8, arg2);
            value3 = load<U32>(arg2, 8);
            value2 = load<U32>(value3, 0);
        done7:;
            store<U8>(arg2, 12, 1u);
            store<U8>(value3, 12, 0u);
            arg1 = load<U32>(value2, 4);
            store<U32>(value3, 0, arg1);
            if (arg1) {
                store<U32>(arg1, 8, value3);
            }
            store<U32>(value2, 8, load<U32>(value3, 8));
            arg1 = load<U32>(value3, 8);
            store<U32>(U32(arg1 + U32(U32(load<U32>(arg1, 0) != value3) << 2)), 0u, value2);
            store<U32>(value2, 4, value3);
            store<U32>(value3, 8, value2);
            return;
        }
        if (!value4) goto done11;
        if (load<U8>(value4, 12)) goto done11;
        goto done4;
    done11:;
        if (arg2 != load<U32>(value2, 0)) {
            arg2 = value2;
            goto done12;
        }
        arg1 = load<U32>(arg2, 4);
        store<U32>(value2, 0, arg1);
        word0 = arg2;
        if (arg1) {
            store<U32>(arg1, 8, value2);
            word1 = load<U32>(value2, 8);
            goto done14;
        }
        word1 = value3;
    done14:;
        store<U32>(word0, 8, word1);
        arg1 = load<U32>(value2, 8);
        store<U32>(U32(arg1 + U32(U32(load<U32>(arg1, 0) != value2) << 2)), 0u, arg2);
        store<U32>(arg2, 4, value2);
        store<U32>(value2, 8, arg2);
        value3 = load<U32>(arg2, 8);
    done12:;
        store<U8>(arg2, 12, 1u);
        store<U8>(value3, 12, 0u);
        arg1 = load<U32>(value3, 4);
        arg2 = load<U32>(arg1, 0);
        store<U32>(value3, 4, arg2);
        if (arg2) {
            store<U32>(arg2, 8, value3);
        }
        store<U32>(arg1, 8, load<U32>(value3, 8));
        arg2 = load<U32>(value3, 8);
        store<U32>(U32(arg2 + U32(U32(load<U32>(arg2, 0) != value3) << 2)), 0u, arg1);
        store<U32>(arg1, 0, value3);
        store<U32>(value3, 8, arg1);
        goto done2;
    done4:;
        arg2 = value4 + 12u;
        store<U8>(value2, 12, 1u);
        store<U8>(value3, 12, U32(arg1 == value3));
        store<U8>(arg2, 0, 1u);
        arg2 = value3;
        word0 = arg2;
    } while (word0 != arg1);
done2:;
}

// 原函式 1529
void recordwriters1529(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word3;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 maximum;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, real1, real2, real3;
    U64 value18 = 0, value19 = 0;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (load<U8>(arg2, 404)) goto done2;
    value10 = load<F32>(arg3, 8);
    value11 = load<F32>(arg3, 0);
    value12 = load<F32>(arg3, 4);
    value13 = load<F32>(arg3, 12);
    store<U64>(value3, 32, load<U64>(arg3, 8));
    store<U64>(value3, 24, load<U64>(arg3, 0));
    arg3 = arg2 + 4u;
    localization2340(arg3);
    value14 = paths389(arg3);
    value15 = load<F32>(arg2, 44);
    value4 = load<F32>(arg2, 48);
    recordwriters2339((value3 + 40u), (arg2 + 56u));
    store<U64>(value3, 16, load<U64>(value3, 56));
    store<U64>(value3, 8, load<U64>(value3, 48));
    store<U64>(value3, 0, load<U64>(value3, 40));
    value7 = load<F32>(value3, 48);
    value8 = load<F32>(value3, 56);
    value9 = load<F32>(value3, 40);
    value16 = load<F32>(value3, 44);
    value17 = load<F32>(value3, 52);
    value6 = F32((F64(value4) * 1.4));
    value5 = (value6 + 250.0f) + 10.0f;
    store<F32>(arg2, 240, (value5 + load<F32>(value3, 60)));
    store<F32>(arg2, 232, (value5 + value17));
    store<F32>(arg2, 224, (value5 + value16));
    word0 = arg2;
    real1 = value8;
    real2 = value14;
    value4 = value4 * value15;
    value4 = value4 + value4;
    real3 = value4;
    if (__builtin_fabsf(real3) < 2147483648.0f) {
        word3 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done3;
    }
    word3 = 2147483648u;
done3:;
    value5 = real2 + (F32(S32((word3 << 1))));
    value4 = __builtin_wasm_max_f32((U32(value5 > 500.0f) ? value5 : 500.0f), 0.0f);
    store<F32>(word0, 236, (U32(value4 < value8) ? real1 : value4));
    store<F32>(arg2, 228, (U32(value4 < value7) ? value7 : value4));
    store<F32>(arg2, 220, (U32(value4 < value9) ? value9 : value4));
    value18 = load<U64>(value3, 32);
    value19 = load<U64>(value3, 24);
    store<U64>(arg2, 356, 4692750811720056832ull);
    store<U64>(arg2, 348, 4692750811720056832ull);
    store<U64>(arg2, 340, 4692750811720056832ull);
    store<U64>(arg2, 276, 4862198748840329216ull);
    store<U64>(arg2, 268, 4862198748840329216ull);
    store<U64>(arg2, 260, 4862198748840329216ull);
    value4 = __builtin_wasm_max_f32((value13 + -250.0f), 0.0f);
    value7 = __builtin_wasm_max_f32((value4 - value6), 0.0f);
    store<F32>(arg2, 376, (__builtin_wasm_max_f32((value7 + -10.0f), 0.0f)));
    store<F32>(arg2, 372, value10);
    maximum = __builtin_wasm_max_f32((value12 + -250.0f), 0.0f);
    value9 = __builtin_wasm_max_f32((maximum - value6), 0.0f);
    store<F32>(arg2, 368, (__builtin_wasm_max_f32((value9 + -10.0f), 0.0f)));
    store<F32>(arg2, 364, value11);
    store<F32>(arg2, 336, value7);
    store<F32>(arg2, 332, value10);
    store<F32>(arg2, 328, value9);
    store<F32>(arg2, 324, value11);
    store<F32>(arg2, 320, value6);
    store<F32>(arg2, 316, value5);
    store<F32>(arg2, 312, value6);
    store<F32>(arg2, 308, value5);
    store<F32>(arg2, 304, value6);
    store<F32>(arg2, 300, value5);
    store<F32>(arg2, 296, value4);
    store<F32>(arg2, 292, value10);
    store<F32>(arg2, 288, maximum);
    store<F32>(arg2, 284, value11);
    store<U64>(arg2, 244, value19);
    store<U64>(arg2, 252, value18);
    arg3 = U32(load<U8>(arg2, 404));
    store<U64>(arg2, 396, load<U64>(value3, 16));
    store<U64>(arg2, 388, load<U64>(value3, 8));
    store<U64>(arg2, 380, load<U64>(value3, 0));
    if (arg3) goto done2;
    store<U8>(arg2, 404, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 220));
    store<U64>(arg1, 16, load<U64>(arg2, 236));
    store<U64>(arg1, 8, load<U64>(arg2, 228));
    clientmem::popframe(value3, 64);
}

// 原函式 1530
void recordwriters1530() {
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
}

// 原函式 1532
void recordwriters1532(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word1, word2;
    arg2 = load<U32>(arg3, 0);
    word1 = load<U32>(arg3, 4);
    value3 = load<U8>(arg3, 11);
    word2 = value3;
    value3 = S32(S8(value3)) < 0;
    store<U32>(arg1, 4, (value3 ? word1 : word2));
    store<U32>(arg1, 0, (value3 ? arg2 : arg3));
}

// 原函式 1543
void recordwriters1543(U64 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    frame = clientmem::pushframe(48);
    store<U32>(frame, 24, arg2);
    value3 = U32((arg1 >> (32ull & 63)));
    word0 = value3;
    if (!word0) goto done2;
    value4 = U32(arg1);
    do {
        if (S32(value3) <= 0) goto done5;
        value5 = value3 + value4;
        arg2 = value3;
        value6 = value4;
        do {
            arg2 = recordreaders492(value6, 10u, arg2);
            word0 = arg2;
            if (!word0) goto done5;
            if (!(U32(load<U8>(arg2, 0)) != 10u)) goto branch7;
            value6 = arg2 + 1u;
            arg2 = value5 - value6;
            word0 = arg2;
        } while (S32(word0) > 0);
        goto done5;
    branch7:;
        if (arg2 == value5) goto done5;
        arg2 = arg2 - value4;
        word0 = arg2;
        if (!(word0 != 4294967295u)) {
        done5:;
            store<U32>(frame, 44, value3);
            store<U32>(frame, 40, value4);
            store<U64>(frame, 8, load<U64>(frame, 40));
            localization2502((frame + 24u), (frame + 8u));
            goto done2;
        }
        store<U32>(frame, 36, U32(U32(arg2 > value3) ? value3 : arg2));
        store<U32>(frame, 32, value4);
        store<U64>(frame, 16, load<U64>(frame, 32));
        ++arg2;
        value4 = value4 + arg2;
        localization2502((frame + 24u), (frame + 16u));
        value3 = value3 - arg2;
    } while (value3);
done2:;
    clientmem::popframe(frame, 48);
}

// 原函式 1545
void recordwriters1545(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    if (!load<U32>(arg1, 12)) {
        value2 = load<U32>(arg1, 8);
        goto done2;
    }
    store<U32>(arg1, 12, 0u);
    value2 = load<U32>(arg1, 8) + 1u;
    store<U32>(arg1, 8, value2);
done2:;
    word0 = arg2;
    value3 = value2 + 1u;
    if (value3 <= load<U32>(arg1, 4)) {
        store<U32>(arg1, 8, value3);
        word1 = load<U32>(arg1, 0) + value2;
        word1 = load<U8>(word1, 0);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 0, word1);
    value7 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value2 = load<U32>(arg1, 8);
        value5 = value2 + 1u;
        store<U32>(arg1, 8, value5);
        value3 = value2 + 2u;
        if (value3 > value4) goto done5;
        store<U32>(arg1, 8, value3);
        value5 = load<S8>((value5 + value7), 0u);
        value6 = value5 & 127u;
        if (S32(value5) >= 0) goto done5;
        if (value3 == value4) goto done5;
        value5 = 0u;
        value2 = value2 + 3u;
        word0 = value2;
        if (word0 <= value4) goto done7;
        value2 = value3;
        goto done6;
    }
    value2 = load<U32>(arg1, 8);
    value3 = value2 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    value5 = load<S8>((value2 + value7), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done5;
    if (value3 == value4) goto done5;
    value5 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value4 < word1) {
        value2 = value3;
        goto done9;
    }
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done9:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) goto done5;
    if (value2 == value4) goto done5;
    value3 = value2 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done5;
    if (value3 == value4) goto done5;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done5;
    if (value2 == value4) goto done5;
    ++value2;
    word0 = value2;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, value2);
    store<U8>(arg2, 1, value6);
    return;
done7:;
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done6:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) goto done5;
    if (value2 == value4) goto done5;
    value3 = value2 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done5;
    if (value3 == value4) goto done5;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done5;
    if (value2 == value4) goto done5;
    ++value2;
    word0 = value2;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, value2);
done5:;
    store<U8>(arg2, 1, value6);
}

// 原函式 1547
void recordwriters1547(U32 arg1, U32 arg2) {
    U32 word0;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U32>(arg1, 32, load<U32>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U32>(arg1, 44, 0u);
    store<U64>(arg1, 36, 0ull);
    store<U32>(arg1, 36, load<U32>(arg2, 36));
    store<U32>(arg1, 40, load<U32>(arg2, 40));
    store<U32>(arg1, 44, load<U32>(arg2, 44));
    store<U32>(arg2, 44, 0u);
    store<U64>(arg2, 36, 0ull);
    store<U16>((arg1 + 64u), 0u, U32(load<U16>((arg2 + 64u), 0u)));
    store<U64>(arg1, 56, load<U64>(arg2, 56));
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    word0 = browserhooks398((arg2 + 36u));
}

// 原函式 1548
U32 recordwriters1548(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1;
    value9 = recordwriters1549(arg1, arg2, arg3, arg4);
    value6 = load<U32>(arg5, 16);
    value8 = load<U32>(arg4, 16);
    word0 = value6 > value8;
    value7 = load<U32>(arg5, 12);
    value5 = load<U32>(arg4, 12);
    word1 = value7 < value5;
    if (U32(U32(value5 == value7) ? word0 : word1) == 1u) {
        value10 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, load<U32>(arg5, 0));
        store<U32>(arg5, 0, value10);
        value10 = load<U32>(arg4, 4);
        store<U32>(arg4, 4, load<U32>(arg5, 4));
        store<U32>(arg5, 4, value10);
        value10 = load<U32>(arg4, 8);
        store<U32>(arg4, 8, load<U32>(arg5, 8));
        store<U32>(arg5, 8, value10);
        store<U32>(arg4, 12, value7);
        store<U32>(arg5, 12, value5);
        store<U32>(arg4, 16, value6);
        store<U32>(arg5, 16, value8);
        value5 = load<U32>(arg4, 16);
        value6 = load<U32>(arg3, 16);
        word0 = value5 > value6;
        arg5 = load<U32>(arg4, 12);
        value7 = load<U32>(arg3, 12);
        word1 = arg5 < value7;
        if (U32(U32(arg5 == value7) ? word0 : word1) != 1u) {
            return (value9 + 1u);
        }
        value8 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, value8);
        value8 = load<U32>(arg3, 4);
        store<U32>(arg3, 4, load<U32>(arg4, 4));
        store<U32>(arg4, 4, value8);
        value8 = load<U32>(arg3, 8);
        store<U32>(arg3, 8, load<U32>(arg4, 8));
        store<U32>(arg4, 8, value8);
        store<U32>(arg3, 12, arg5);
        store<U32>(arg4, 12, value7);
        store<U32>(arg3, 16, value5);
        store<U32>(arg4, 16, value6);
        value7 = load<U32>(arg3, 16);
        value5 = load<U32>(arg2, 16);
        word0 = value7 > value5;
        arg4 = load<U32>(arg3, 12);
        arg5 = load<U32>(arg2, 12);
        word1 = arg4 < arg5;
        if (U32(U32(arg4 == arg5) ? word0 : word1) != 1u) {
            return (value9 + 2u);
        }
        value6 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value6);
        value6 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, load<U32>(arg3, 4));
        store<U32>(arg3, 4, value6);
        value6 = load<U32>(arg2, 8);
        store<U32>(arg2, 8, load<U32>(arg3, 8));
        store<U32>(arg3, 8, value6);
        store<U32>(arg2, 12, arg4);
        store<U32>(arg3, 12, arg5);
        store<U32>(arg2, 16, value7);
        store<U32>(arg3, 16, value5);
        arg5 = load<U32>(arg2, 16);
        value7 = load<U32>(arg1, 16);
        word0 = arg5 > value7;
        arg3 = load<U32>(arg2, 12);
        arg4 = load<U32>(arg1, 12);
        word1 = arg3 < arg4;
        if (U32(U32(arg3 == arg4) ? word0 : word1) != 1u) {
            return (value9 + 3u);
        }
        value5 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, value5);
        value5 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, load<U32>(arg2, 4));
        store<U32>(arg2, 4, value5);
        value5 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        store<U32>(arg2, 8, value5);
        store<U32>(arg1, 12, arg3);
        store<U32>(arg2, 12, arg4);
        store<U32>(arg1, 16, arg5);
        store<U32>(arg2, 16, value7);
        word0 = value9 + 4u;
        goto done2;
    }
    word0 = value9;
done2:;
    return word0;
}

// 原函式 1549
U32 recordwriters1549(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1;
    value9 = recordwriters972(arg1, arg2, arg3);
    value4 = load<U32>(arg4, 16);
    value5 = load<U32>(arg3, 16);
    word0 = value4 > value5;
    value6 = load<U32>(arg4, 12);
    value7 = load<U32>(arg3, 12);
    word1 = value6 < value7;
    if (U32(U32(value6 == value7) ? word0 : word1) == 1u) {
        value8 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, value8);
        value8 = load<U32>(arg3, 4);
        store<U32>(arg3, 4, load<U32>(arg4, 4));
        store<U32>(arg4, 4, value8);
        value8 = load<U32>(arg3, 8);
        store<U32>(arg3, 8, load<U32>(arg4, 8));
        store<U32>(arg4, 8, value8);
        store<U32>(arg3, 12, value6);
        store<U32>(arg4, 12, value7);
        store<U32>(arg3, 16, value4);
        store<U32>(arg4, 16, value5);
        value7 = load<U32>(arg3, 16);
        value4 = load<U32>(arg2, 16);
        word0 = value7 > value4;
        arg4 = load<U32>(arg3, 12);
        value6 = load<U32>(arg2, 12);
        word1 = arg4 < value6;
        if (U32(U32(arg4 == value6) ? word0 : word1) != 1u) {
            return (value9 + 1u);
        }
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value5);
        value5 = load<U32>(arg2, 4);
        store<U32>(arg2, 4, load<U32>(arg3, 4));
        store<U32>(arg3, 4, value5);
        value5 = load<U32>(arg2, 8);
        store<U32>(arg2, 8, load<U32>(arg3, 8));
        store<U32>(arg3, 8, value5);
        store<U32>(arg2, 12, arg4);
        store<U32>(arg3, 12, value6);
        store<U32>(arg2, 16, value7);
        store<U32>(arg3, 16, value4);
        value6 = load<U32>(arg2, 16);
        value7 = load<U32>(arg1, 16);
        word0 = value6 > value7;
        arg3 = load<U32>(arg2, 12);
        arg4 = load<U32>(arg1, 12);
        word1 = arg3 < arg4;
        if (U32(U32(arg3 == arg4) ? word0 : word1) != 1u) {
            return (value9 + 2u);
        }
        value4 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, value4);
        value4 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, load<U32>(arg2, 4));
        store<U32>(arg2, 4, value4);
        value4 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, load<U32>(arg2, 8));
        store<U32>(arg2, 8, value4);
        store<U32>(arg1, 12, arg3);
        store<U32>(arg2, 12, arg4);
        store<U32>(arg1, 16, value6);
        store<U32>(arg2, 16, value7);
        word0 = value9 + 3u;
        goto done2;
    }
    word0 = value9;
done2:;
    return word0;
}

// 原函式 1555
void recordwriters1555(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0, word1;
repeat2:;
    value13 = arg2 - 12u;
    value14 = arg2 - 16u;
    value15 = arg2 - 4u;
    value16 = arg2 - 8u;
    value9 = arg2 - 20u;
repeat3:;
    value4 = arg1;
    value6 = arg2 - value4;
    value5 = sdiv<S32>(value6, 20u);
    switch (value5) {
        case 0: goto done4;
        case 1: goto done4;
        case 2: goto done11;
        case 3: goto done7;
        case 4: goto done10;
        case 5: goto done9;
        default: goto done8;
    }
done11:;
    arg3 = load<U32>(value15, 0);
    value3 = load<U32>(value4, 16);
    word0 = arg3 > value3;
    arg1 = load<U32>(value16, 0);
    arg2 = load<U32>(value4, 12);
    word1 = arg1 < arg2;
    if (U32(U32(arg1 == arg2) ? word0 : word1) != 1u) goto done4;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, value5);
    value5 = load<U32>(value4, 4);
    store<U32>(value4, 4, load<U32>(value14, 0));
    store<U32>(value14, 0, value5);
    value5 = load<U32>(value4, 8);
    store<U32>(value4, 8, load<U32>(value13, 0));
    store<U32>(value13, 0, value5);
    store<U32>(value4, 12, arg1);
    store<U32>(value16, 0, arg2);
    store<U32>(value4, 16, arg3);
    store<U32>(value15, 0, value3);
    return;
done10:;
    word0 = recordwriters1549(value4, (value4 + 20u), (value4 + 40u), value9);
    return;
done9:;
    word0 = recordwriters1548(value4, (value4 + 20u), (value4 + 40u), (value4 + 60u), value9);
    return;
done8:;
    if (S32(value6) <= 139) {
        value5 = value4 + 40u;
        word0 = recordwriters972(value4, (value4 + 20u), value5);
        value3 = value4 + 60u;
        word0 = value3;
        if (word0 == arg2) goto done4;
        do {
            value9 = load<U32>(value3, 16);
            word0 = value9 > load<U32>(value5, 16);
            arg3 = load<U32>(value3, 12);
            arg1 = load<U32>(value5, 12);
            word1 = arg3 < arg1;
            if (U32(U32(arg1 == arg3) ? word0 : word1) == 1u) {
                value7 = load<U32>(value3, 8);
                value8 = load<U32>(value3, 4);
                value10 = load<U32>(value3, 0);
                arg1 = value3;
                do {
                    value6 = value5;
                    store<U32>(arg1, 0, load<U32>(value6, 0));
                    store<U32>(arg1, 4, load<U32>(value5, 4));
                    store<U32>(arg1, 8, load<U32>(value5, 8));
                    store<U32>(arg1, 12, load<U32>(value5, 12));
                    store<U32>(arg1, 16, load<U32>(value5, 16));
                    if (value4 == value5) {
                        value6 = value4;
                        goto done16;
                    }
                    arg1 = value6;
                    value5 = arg1 - 20u;
                    word0 = value9 > load<U32>(value5, 16);
                    value13 = load<U32>(value5, 12);
                    word1 = arg3 < value13;
                } while (U32(arg3 == value13) ? word0 : word1);
            done16:;
                store<U32>(value6, 16, value9);
                store<U32>(value6, 12, arg3);
                store<U32>(value6, 8, value7);
                store<U32>(value6, 4, value8);
                store<U32>(value6, 0, value10);
            }
            value5 = value3;
            arg1 = value5 + 20u;
            value3 = arg1;
            word0 = value3;
        } while (arg1 != arg2);
        goto done4;
    }
    if (!arg3) {
        if (arg2 == value4) goto done4;
        value3 = (value5 - 2u) >> 1;
        do {
            arg1 = value3;
            recordwriters2388(value4, value5, (value4 + (arg1 * 20u)));
            value3 = arg1 - 1u;
        } while (arg1);
        value6 = udiv(value6, 20u);
        do {
            arg1 = load<U32>(value4, 0);
            arg2 = arg2 - 20u;
            store<U32>(value4, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, arg1);
            arg1 = load<U32>(value4, 4);
            store<U32>(value4, 4, (load<U32>((arg2 + 4u), 0u)));
            store<U32>(arg2, 4, arg1);
            arg1 = load<U32>(value4, 8);
            store<U32>(value4, 8, (load<U32>((arg2 + 8u), 0u)));
            store<U32>(arg2, 8, arg1);
            arg1 = load<U32>(value4, 12);
            store<U32>(value4, 12, (load<U32>((arg2 + 12u), 0u)));
            store<U32>(arg2, 12, arg1);
            arg1 = load<U32>(value4, 16);
            store<U32>(value4, 16, (load<U32>((arg2 + 16u), 0u)));
            store<U32>(arg2, 16, arg1);
            arg1 = value6 - 1u;
            recordwriters2388(value4, arg1, value4);
            arg3 = U32(value6 > 2u);
            value6 = arg1;
        } while (arg3);
        goto done4;
    }
    value7 = value4 + ((value5 >> 1) * 20u);
    if (value5 >= 1000u) {
        arg1 = (value5 >> 2) * 20u;
        word0 = recordwriters1548(value4, (value4 + arg1), value7, (arg1 + value7), value9);
        goto done21;
    }
    word0 = recordwriters972(value4, value7, value9);
done21:;
    value8 = word0;
    --arg3;
    value6 = value9;
    value11 = load<U32>(value4, 16);
    value17 = load<U32>(value7, 16);
    word0 = value11 > value17;
    value10 = load<U32>(value4, 12);
    value3 = load<U32>(value7, 12);
    word1 = value10 < value3;
    if (U32(value3 == value10) ? word0 : word1) {
        value5 = value9;
        goto done23;
    }
    do {
        value5 = value6 - 20u;
        word0 = value5;
        if (word0 == value4) {
            value3 = value4 + 20u;
            value6 = load<U32>(value15, 0);
            word0 = value11 > value6;
            arg1 = load<U32>(value16, 0);
            word1 = value10 < arg1;
            if (U32(arg1 == value10) ? word0 : word1) goto done5;
            if (value3 == value9) goto done4;
            do {
                value7 = load<U32>((value3 + 16u), 0u);
                word0 = value11 > value7;
                value5 = load<U32>((value3 + 12u), 0u);
                word1 = value10 < value5;
                if (U32(U32(value5 == value10) ? word0 : word1) == 1u) {
                    value8 = load<U32>(value3, 0);
                    store<U32>(value3, 0, load<U32>(value9, 0));
                    store<U32>(value9, 0, value8);
                    value8 = load<U32>(value3, 4);
                    store<U32>(value3, 4, load<U32>(value14, 0));
                    store<U32>(value14, 0, value8);
                    value8 = load<U32>(value3, 8);
                    store<U32>(value3, 8, load<U32>(value13, 0));
                    store<U32>(value13, 0, value8);
                    store<U32>(value3, 12, arg1);
                    store<U32>(value16, 0, value5);
                    store<U32>(value3, 16, value6);
                    store<U32>(value15, 0, value7);
                    value3 = value3 + 20u;
                    goto done5;
                }
                value3 = value3 + 20u;
                word0 = value3;
            } while (word0 != value9);
            goto done4;
        }
        arg1 = value6 - 20u;
        value6 = value5;
        value18 = load<U32>(arg1, 16);
        word0 = value18;
        value12 = load<U32>(arg1, 12);
        word1 = value12;
    } while (U32(U32(value3 == value12) ? U32(word0 > value17) : U32(word1 < value3)) != 1u);
    value3 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, value3);
    value3 = load<U32>(value4, 4);
    store<U32>(value4, 4, load<U32>(arg1, 4));
    store<U32>(arg1, 4, value3);
    value3 = load<U32>(value4, 8);
    store<U32>(value4, 8, load<U32>(arg1, 8));
    store<U32>(arg1, 8, value3);
    store<U32>(value4, 12, value12);
    store<U32>(arg1, 12, value10);
    store<U32>(value4, 16, value18);
    store<U32>(arg1, 16, value11);
    ++value8;
done23:;
    value3 = value4 + 20u;
    word0 = value3;
    if (word0 >= value5) goto done6;
repeat29:;
    value10 = load<U32>(value7, 16);
    value6 = load<U32>(value7, 12);
    do {
        arg1 = value3;
        value3 = arg1 + 20u;
        value17 = load<U32>(arg1, 16);
        word0 = value17;
        value11 = load<U32>(arg1, 12);
        word1 = value11;
    } while (U32(value6 == value11) ? U32(word0 > value10) : U32(word1 < value6));
    do {
        value5 = value5 - 20u;
        value18 = load<U32>((value5 + 16u), 0u);
        word0 = value18;
        value12 = load<U32>((value5 + 12u), 0u);
        word1 = value12;
    } while (U32(U32(value6 == value12) ? U32(word0 > value10) : U32(word1 < value6)) != 1u);
    if (arg1 > value5) {
        value3 = arg1;
        goto done6;
    }
    value6 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, value6);
    value6 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (load<U32>((value5 + 4u), 0u)));
    store<U32>(value5, 4, value6);
    value6 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (load<U32>((value5 + 8u), 0u)));
    store<U32>(value5, 8, value6);
    store<U32>(arg1, 12, value12);
    store<U32>(value5, 12, value11);
    store<U32>(arg1, 16, value18);
    store<U32>(value5, 16, value17);
    value7 = U32(U32(arg1 == value7) ? value5 : value7);
    ++value8;
    goto repeat29;
done7:;
    word0 = recordwriters972(value4, (value4 + 20u), value9);
    goto done4;
done6:;
    if (value3 == value7) goto done33;
    arg1 = value7;
    value7 = load<U32>((arg1 + 16u), 0u);
    value10 = load<U32>((value3 + 16u), 0u);
    word0 = value7 > value10;
    value5 = load<U32>((arg1 + 12u), 0u);
    value6 = load<U32>((value3 + 12u), 0u);
    word1 = value5 < value6;
    if (U32(U32(value5 == value6) ? word0 : word1) != 1u) goto done33;
    value11 = load<U32>(value3, 0);
    store<U32>(value3, 0, load<U32>(arg1, 0));
    store<U32>(arg1, 0, value11);
    value11 = load<U32>(value3, 4);
    store<U32>(value3, 4, load<U32>(arg1, 4));
    store<U32>(arg1, 4, value11);
    value11 = load<U32>(value3, 8);
    store<U32>(value3, 8, load<U32>(arg1, 8));
    store<U32>(arg1, 8, value11);
    store<U32>(value3, 12, value5);
    store<U32>(arg1, 12, value6);
    store<U32>(value3, 16, value7);
    store<U32>(arg1, 16, value10);
    ++value8;
done33:;
    if (!value8) {
        value5 = recordwriters2387(value4, value3);
        arg1 = value3 + 20u;
        word0 = arg1;
        if (!(!recordwriters2387(word0, arg2))) {
            arg1 = value4;
            arg2 = value3;
            if (!value5) goto repeat2;
            goto done4;
        }
        if (value5) goto repeat3;
    }
    word0 = sdiv<S32>((value3 - value4), 20u);
    if (word0 < (sdiv<S32>((arg2 - value3), 20u))) {
        recordwriters1555(value4, value3, arg3);
        arg1 = value3 + 20u;
        goto repeat3;
    }
    recordwriters1555((value3 + 20u), arg2, arg3);
    arg1 = value4;
    arg2 = value3;
    goto repeat2;
done5:;
    value5 = value9;
    word1 = value5;
    if (value3 == word1) goto done4;
repeat37:;
    value7 = load<U32>(value4, 16);
    value6 = load<U32>(value4, 12);
    do {
        arg1 = value3;
        value3 = arg1 + 20u;
        value11 = load<U32>((arg1 + 16u), 0u);
        word0 = value7 > value11;
        value8 = load<U32>((arg1 + 12u), 0u);
        word1 = value6 < value8;
    } while (U32(U32(value6 == value8) ? word0 : word1) != 1u);
    do {
        value5 = value5 - 20u;
        value12 = load<U32>((value5 + 16u), 0u);
        word0 = value7 > value12;
        value10 = load<U32>((value5 + 12u), 0u);
        word1 = value6 < value10;
    } while (U32(value6 == value10) ? word0 : word1);
    if (arg1 >= value5) goto repeat3;
    value6 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, value6);
    value6 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (load<U32>((value5 + 4u), 0u)));
    store<U32>(value5, 4, value6);
    value6 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (load<U32>((value5 + 8u), 0u)));
    store<U32>(value5, 8, value6);
    store<U32>(arg1, 12, value10);
    store<U32>(value5, 12, value8);
    store<U32>(arg1, 16, value12);
    store<U32>(value5, 16, value11);
    goto repeat37;
done4:;
}

// 原函式 1556
U32 recordwriters1556(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    value6 = recordwriters1557(arg1, arg2, arg3, arg4, arg6);
    word0 = load<U32>(arg6, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg5, 0);
    word2 = load<U32>(arg4, 0);
    if (!(!recordreaders531(word0, word1, word2))) {
        value7 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, load<U32>(arg5, 0));
        store<U32>(arg5, 0, value7);
        word0 = load<U32>(arg6, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg4, 0);
        word2 = load<U32>(arg3, 0);
        if (!recordreaders531(word0, word1, word2)) {
            return (value6 + 1u);
        }
        arg5 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, arg5);
        word0 = load<U32>(arg6, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg3, 0);
        word2 = load<U32>(arg2, 0);
        if (!recordreaders531(word0, word1, word2)) {
            return (value6 + 2u);
        }
        arg4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, arg4);
        word0 = load<U32>(arg6, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg1, 0);
        if (!recordreaders531(word0, word1, word2)) {
            return (value6 + 3u);
        }
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        word0 = value6 + 4u;
        goto done2;
    }
    word0 = value6;
done2:;
    return word0;
}

// 原函式 1557
U32 recordwriters1557(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, word0, word1, word2;
    value5 = recordwriters975(arg1, arg2, arg3, arg5);
    word0 = load<U32>(arg5, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg4, 0);
    word2 = load<U32>(arg3, 0);
    if (!(!recordreaders531(word0, word1, word2))) {
        value6 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, value6);
        word0 = load<U32>(arg5, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg3, 0);
        word2 = load<U32>(arg2, 0);
        if (!recordreaders531(word0, word1, word2)) {
            return (value5 + 1u);
        }
        arg4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, arg4);
        word0 = load<U32>(arg5, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg1, 0);
        if (!recordreaders531(word0, word1, word2)) {
            return (value5 + 2u);
        }
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        word0 = value5 + 3u;
        goto done2;
    }
    word0 = value5;
done2:;
    return word0;
}

// 原函式 1559
void recordwriters1559(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
repeat2:;
    value7 = arg2 - 4u;
repeat3:;
    value4 = arg1;
    value8 = arg2 - value4;
    value5 = S32(value8) >> (2 & 31);
    switch (value5) {
        case 0: goto done4;
        case 1: goto done4;
        case 2: goto done11;
        case 3: goto done7;
        case 4: goto done10;
        case 5: goto done9;
        default: goto done8;
    }
done11:;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value7, 0);
    word2 = load<U32>(value4, 0);
    if (!recordreaders531(word0, word1, word2)) goto done4;
    arg1 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, arg1);
    return;
done10:;
    word0 = recordwriters1557(value4, (value4 + 4u), (value4 + 8u), value7, arg3);
    return;
done9:;
    word0 = recordwriters1556(value4, (value4 + 4u), (value4 + 8u), (value4 + 12u), value7, arg3);
    return;
done8:;
    if (S32(value8) <= 123) {
        value6 = value4 + 8u;
        word0 = recordwriters975(value4, (value4 + 4u), value6, arg3);
        arg1 = value4 + 12u;
        word0 = arg1;
        if (word0 == arg2) goto done4;
        do {
            word0 = load<U32>(arg3, 0);
            word0 = load<U32>(word0, 0);
            arg4 = arg1;
            word1 = load<U32>(arg4, 0);
            word2 = load<U32>(value6, 0);
            if (!(!recordreaders531(word0, word1, word2))) {
                value7 = load<U32>(arg4, 0);
                value5 = arg4;
                do {
                    arg1 = value6;
                    store<U32>(value5, 0, load<U32>(arg1, 0));
                    if (arg1 == value4) {
                        arg1 = value4;
                        goto done16;
                    }
                    value5 = arg1;
                    word0 = load<U32>(arg3, 0);
                    word0 = load<U32>(word0, 0);
                    value6 = arg1 - 4u;
                    word2 = load<U32>(value6, 0);
                } while (recordreaders531(word0, value7, word2));
            done16:;
                store<U32>(arg1, 0, value7);
            }
            value6 = arg4;
            arg1 = value6 + 4u;
            word0 = arg1;
        } while (word0 != arg2);
        goto done4;
    }
    if (!arg4) {
        if (arg2 == value4) goto done4;
        value6 = (value5 - 2u) >> 1;
        do {
            arg1 = value6;
            recordwriters2405(value4, arg3, value5, (value4 + (arg1 << 2)));
            value6 = arg1 - 1u;
        } while (arg1);
        arg1 = value8 >> 2;
        do {
            arg4 = load<U32>(value4, 0);
            arg2 = arg2 - 4u;
            store<U32>(value4, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, arg4);
            arg4 = arg1 - 1u;
            recordwriters2405(value4, arg3, arg4, value4);
            value6 = U32(arg1 > 2u);
            arg1 = arg4;
        } while (value6);
        goto done4;
    }
    arg1 = value5 >> 1;
    if (value8 >= 3997u) {
        value6 = value5 & 4294967292u;
        value5 = value4 + (arg1 << 2);
        word0 = recordwriters1556(value4, (value4 + value6), value5, (value5 + value6), value7, arg3);
        goto done21;
    }
    value5 = value4 + ((arg1 & 32767u) << 2);
    word0 = recordwriters975(value4, value5, value7, arg3);
done21:;
    value9 = word0;
    --arg4;
    arg1 = value7;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value4, 0);
    word2 = load<U32>(value5, 0);
    if (!(!recordreaders531(word0, word1, word2))) {
        goto done23;
    }
    do {
        arg1 = arg1 - 4u;
        word0 = arg1;
        if (word0 == value4) {
            value5 = value4 + 4u;
            word0 = load<U32>(arg3, 0);
            word0 = load<U32>(word0, 0);
            word1 = load<U32>(value4, 0);
            word2 = load<U32>(value7, 0);
            if (recordreaders531(word0, word1, word2)) goto done5;
            if (value5 == value7) goto done4;
            do {
                word0 = load<U32>(arg3, 0);
                word0 = load<U32>(word0, 0);
                word1 = load<U32>(value4, 0);
                word2 = load<U32>(value5, 0);
                if (!(!recordreaders531(word0, word1, word2))) {
                    arg1 = load<U32>(value5, 0);
                    store<U32>(value5, 0, load<U32>(value7, 0));
                    store<U32>(value7, 0, arg1);
                    value5 = value5 + 4u;
                    goto done5;
                }
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != value7);
            goto done4;
        }
        word0 = load<U32>(arg3, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(arg1, 0);
        word2 = load<U32>(value5, 0);
    } while (!recordreaders531(word0, word1, word2));
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(arg1, 0));
    store<U32>(arg1, 0, value6);
    ++value9;
done23:;
    value6 = value4 + 4u;
    if (value6 >= arg1) goto done6;
repeat29:;
    value8 = value6;
    value6 = value8 + 4u;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value8, 0);
    word2 = load<U32>(value5, 0);
    if (recordreaders531(word0, word1, word2)) goto repeat29;
    do {
        word0 = load<U32>(arg3, 0);
        word0 = load<U32>(word0, 0);
        arg1 = arg1 - 4u;
        word1 = load<U32>(arg1, 0);
        word2 = load<U32>(value5, 0);
    } while (!recordreaders531(word0, word1, word2));
    if (arg1 < value8) {
        value6 = value8;
        goto done6;
    }
    value10 = load<U32>(value8, 0);
    store<U32>(value8, 0, load<U32>(arg1, 0));
    store<U32>(arg1, 0, value10);
    value5 = U32(U32(value5 == value8) ? arg1 : value5);
    ++value9;
    goto repeat29;
done7:;
    word0 = recordwriters975(value4, (value4 + 4u), value7, arg3);
    goto done4;
done6:;
    if (value5 == value6) goto done32;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value5, 0);
    word2 = load<U32>(value6, 0);
    if (!recordreaders531(word0, word1, word2)) goto done32;
    arg1 = load<U32>(value6, 0);
    store<U32>(value6, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, arg1);
    ++value9;
done32:;
    if (!value9) {
        value5 = recordwriters2404(value4, value6, arg3);
        arg1 = value6 + 4u;
        word0 = arg1;
        if (!(!recordwriters2404(word0, arg2, arg3))) {
            arg1 = value4;
            arg2 = value6;
            if (!value5) goto repeat2;
            goto done4;
        }
        if (value5) goto repeat3;
    }
    if ((value6 - value4) < (arg2 - value6)) {
        recordwriters1559(value4, value6, arg3, arg4);
        arg1 = value6 + 4u;
        goto repeat3;
    }
    recordwriters1559((value6 + 4u), arg2, arg3, arg4);
    arg1 = value4;
    arg2 = value6;
    goto repeat2;
done5:;
    value6 = value7;
    if (value5 == value6) goto done4;
repeat36:;
    arg1 = value5;
    value5 = arg1 + 4u;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value4, 0);
    word2 = load<U32>(arg1, 0);
    if (!recordreaders531(word0, word1, word2)) goto repeat36;
    do {
        word0 = load<U32>(arg3, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(value4, 0);
        value6 = value6 - 4u;
        word2 = load<U32>(value6, 0);
    } while (recordreaders531(word0, word1, word2));
    if (arg1 >= value6) goto repeat3;
    value8 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value6, 0));
    store<U32>(value6, 0, value8);
    goto repeat36;
done4:;
}

// 原函式 1561
U32 recordwriters1561(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, real0;
    F32 real2;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 word0;
    U64 value20 = 0, value21 = 0;
    value3 = load<F32>(arg1, 24);
    value20 = load<U64>(arg1, 0);
    store<U64>(arg2, 0, value20);
    value4 = value3 - value3;
    value17 = U32(value3 < 0.0f) ? 0u : U32(U32(value4 != value4) ? 0u : arg3);
    if (value17 != 5u) goto done3;
    value21 = load<U64>(arg1, 16);
    real0 = load<F32>(arg1, 0);
    value4 = load<F32>(arg1, 24);
    value3 = 1.0f / (value4 + 1.0f);
    value5 = real0 * value3;
    value6 = value4 * value3;
    value7 = load<F32>(arg1, 8) * value6;
    value4 = value5 + value7;
    value10 = value3 * load<F32>(arg1, 16);
    value11 = ((value5 * 0.5f) + value7) + (value10 * 0.5f);
    value8 = value4 - value11;
    value9 = load<F32>(arg1, 4) * value3;
    value6 = value6 * load<F32>(arg1, 12);
    value5 = value9 + value6;
    real2 = (value9 * 0.5f) + value6;
    value9 = value3 * load<F32>(arg1, 20);
    value12 = real2 + (value9 * 0.5f);
    value3 = value5 - value12;
    value13 = (value8 - value8) * value3;
    if (value13 == value13) {
        if (value8 != 0.0f) goto done3;
        if (value3 != 0.0f) goto done3;
    }
    value3 = value11 - (value7 + value10);
    value7 = value12 - (value6 + value9);
    value8 = (value3 - value3) * value7;
    if (value8 == value8) {
        if (value3 != 0.0f) goto done3;
        if (value7 != 0.0f) goto done3;
    }
    store<F32>(arg2, 24, value4);
    store<F32>(arg2, 16, value4);
    store<U64>(arg2, 32, value21);
    store<F32>(arg2, 8, value4);
    store<F32>(arg2, 28, value5);
    store<F32>(arg2, 20, value5);
    store<F32>(arg2, 12, value5);
    value17 = 1u;
    real0 = __builtin_bit_cast(F32, U32(value20));
    goto done2;
done3:;
    word0 = recordwriters1399(arg1, (arg2 + 8u), value17);
    real0 = load<F32>(arg2, 0);
done2:;
    value3 = real0;
    value14 = 4u << (value17 & 31);
    value3 = value3 - value3;
    value16 = 1u;
    do {
        arg3 = arg2 + (value16 << 2);
        real0 = value3 * load<F32>(arg3, 0);
        real0 = real0 * load<F32>(arg3, 4);
        real0 = real0 * load<F32>(arg3, 8);
        value3 = real0 * load<F32>(arg3, 12);
        value16 = value16 + 4u;
        value15 = value15 + 4u;
        word0 = value15;
    } while (word0 != value14);
    value3 = value3 * (load<F32>((arg2 + ((value14 << 2) | 4u)), 0u));
    if (value3 != value3) {
        value14 = 2u << (value17 & 31);
        value15 = value14 - 1u;
        value18 = value15 & 3u;
        value16 = 0u;
        arg3 = 1u;
        if ((value14 - 2u) >= 3u) {
            value19 = value15 & 4294967292u;
            value15 = 0u;
            do {
                value14 = arg2 + (arg3 << 3);
                store<U64>(value14, 0, load<U64>(arg1, 8));
                store<U64>(value14, 8, load<U64>(arg1, 8));
                store<U64>(value14, 16, load<U64>(arg1, 8));
                store<U64>(value14, 24, load<U64>(arg1, 8));
                arg3 = arg3 + 4u;
                value15 = value15 + 4u;
                word0 = value15;
            } while (word0 != value19);
        }
        do {
            store<U64>((arg2 + (arg3 << 3)), 0u, load<U64>(arg1, 8));
            ++arg3;
            ++value16;
            word0 = value16;
        } while (word0 != value18);
    }
    return (1u << (value17 & 31));
}

// 原函式 1563
void recordwriters1563(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, scratch5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, frame = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, word0, word1, word2;
    U64 value17 = 0, value18 = 0, value19 = 0, wide0, wide1;
    value4 = load<U32>(arg3, 0);
    value17 = (U64(((value4 & 32767u) ^ (value4 >> 15)))) * 3432918353ull;
    value17 = (value17 >> (32ull & 63)) ^ value17;
    value19 = (value17 & 127ull) * 72340172838076673ull;
    value12 = U32(value17);
    value3 = value12 >> 7;
    value8 = load<U32>(arg2, 4);
    scratch5 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 12);
repeat5:;
    value7 = value3 & value6;
    value18 = load<U64>((scratch5 + value7), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value9 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value7) & value6;
            value3 = value8 + (value9 << 4);
            word0 = value3;
            if (load<U32>(word0, 0) == value4) goto done6;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (wide0 != 0ull);
    }
    word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        frame = frame + 8u;
        value3 = frame + value7;
        goto repeat5;
    done6:;
        if (value9 != 4294967295u) goto done3;
    }
    value4 = 0u;
    frame = clientmem::pushframe(16);
    scratch5 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 12);
    value3 = value6 & (value12 >> 7);
    value17 = load<U64>((scratch5 + value3), 0u);
    value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value17) {
        do {
            value4 = value4 + 8u;
            value3 = (value4 + value3) & value6;
            value17 = load<U64>((scratch5 + value3), 0u);
            value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value17;
        } while (!wide0);
    }
    value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value3) & value6;
    value4 = load<U32>(arg2, 20);
    if (value4) goto done11;
    value4 = 0u;
    if (U32(load<U8>((value3 + scratch5), 0u)) == 254u) goto done11;
    value8 = 0u;
    value3 = load<U32>(arg2, 12);
    word0 = value3;
    if (!word0) {
        owners2285(arg2, 1u);
        goto done12;
    }
    word0 = load<U32>(arg2, 8);
    if (!(word0 <= U32(U32(value3 == 7u) ? 3u : ((value3 - (value3 >> 3)) >> 1)))) goto branch14;
    scratch5 = clientmem::pushframe(16);
    value4 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 12);
    value6 = value4 + value7;
    value9 = value6 + 1u;
    word0 = value9;
    if (word0 == value4) goto done15;
    value3 = value4;
    value7 = value7 - 7u;
    value11 = ((value7 >> 3) + 1u) & 3u;
    if (value11) {
        do {
            value17 = load<U64>(value3, 0) & 9259542123273814144ull;
            store<U64>(value3, 0, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value3 = value3 + 8u;
            ++value8;
            word0 = value8;
        } while (word0 != value11);
    }
    if (value7 < 24u) goto done15;
    do {
        value17 = load<U64>(value3, 0) & 9259542123273814144ull;
        store<U64>(value3, 0, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value17 = load<U64>(value3, 8) & 9259542123273814144ull;
        store<U64>(value3, 8, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value17 = load<U64>(value3, 16) & 9259542123273814144ull;
        store<U64>(value3, 16, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value17 = load<U64>(value3, 24) & 9259542123273814144ull;
        store<U64>(value3, 24, (((value17 >> (7ull & 63)) + (value17 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value3 = value3 + 32u;
        word0 = value3;
    } while (word0 != value9);
done15:;
    value17 = load<U64>(value4, 0);
    store<U8>(value6, 0, 255u);
    store<U64>(value6, 1, value17);
    word0 = arg2;
    value7 = load<U32>(arg2, 12);
    if (value7) {
        value15 = scratch5 + 12u;
        value9 = scratch5 | 4u;
        value6 = 0u;
        do {
            value11 = load<U32>(arg2, 0);
            value16 = value11 + value6;
            if (U32(load<U8>(value16, 0)) != 254u) goto done21;
            value13 = value6 << 4;
            word1 = value13 + load<U32>(arg2, 4);
            value3 = load<U32>(word1, 0);
            value17 = (U64(((value3 & 32767u) ^ (value3 >> 15)))) * 3432918353ull;
            value14 = U32(((value17 >> (32ull & 63)) ^ value17));
            value4 = (value14 >> 7) & value7;
            value3 = value4;
            word1 = value3;
            value17 = load<U64>((value4 + value11), 0u);
            value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value17) {
                value8 = 0u;
                value3 = value4;
                do {
                    value8 = value8 + 8u;
                    value3 = (value8 + value3) & value7;
                    value17 = load<U64>((value11 + value3), 0u);
                    value17 = (value17 & ((value17 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide1 = value17;
                } while (!wide1);
            }
            value8 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value3) & value7;
            word2 = value8;
            if ((value7 & ((word2 - value4) ^ (value6 - value4))) <= 7u) {
                value3 = value14 & 127u;
                store<U8>(value16, 0, value3);
                word1 = load<U32>(arg2, 0);
                value4 = load<U32>(arg2, 12);
                store<U8>((word1 + ((value4 & (value6 - 8u)) + (value4 & 7u))), 1u, value3);
                goto done21;
            }
            value3 = value8 + value11;
            value4 = U32(load<U8>(value3, 0));
            word1 = value3;
            value3 = value14 & 127u;
            store<U8>(word1, 0, value3);
            word1 = load<U32>(arg2, 0);
            value7 = load<U32>(arg2, 12);
            store<U8>((word1 + ((value7 & (value8 - 8u)) + (value7 & 7u))), 1u, value3);
            value3 = load<U32>(arg2, 4);
            if (value4 == 128u) {
                recordwriters2284((value3 + (value8 << 4)), (value3 + value13));
                store<U8>((load<U32>(arg2, 0) + value6), 0u, 128u);
                word1 = load<U32>(arg2, 0);
                value3 = load<U32>(arg2, 12);
                store<U8>((word1 + ((value3 & (value6 - 8u)) + (value3 & 7u))), 1u, 128u);
                goto done21;
            }
            value3 = value3 + value13;
            value4 = load<U32>(value3, 0);
            store<U32>(scratch5, 12, value9);
            store<U32>(scratch5, 8, value9);
            store<U32>(scratch5, 4, 0u);
            store<U32>(scratch5, 0, value4);
            value4 = load<U32>(value3, 8);
            store<U32>(scratch5, 4, load<U32>(value3, 4));
            value7 = value3 + 4u;
            if (value7 == value4) {
                store<U32>(scratch5, 8, value9);
                word1 = value15;
                goto done26;
            }
            store<U32>(scratch5, 8, value4);
            store<U32>(scratch5, 12, load<U32>(value3, 12));
            store<U32>(load<U32>(value3, 8), 8u, value9);
            word1 = load<U32>(value3, 12) + 4u;
        done26:;
            store<U32>(word1, 0, value9);
            store<U32>(value3, 12, value7);
            store<U32>(value3, 4, 0u);
            store<U32>(value3, 8, value7);
            value3 = load<U32>(arg2, 4);
            value4 = value8 << 4;
            recordwriters2284((value3 + value13), (value3 + value4));
            value7 = load<U32>(scratch5, 0);
            value3 = load<U32>(arg2, 4) + value4;
            store<U32>(value3, 4, 0u);
            store<U32>(value3, 0, value7);
            value7 = value3 + 12u;
            value4 = value3 + 4u;
            store<U32>(value7, 0, value4);
            store<U32>(value3, 8, value4);
            value8 = load<U32>(scratch5, 8);
            store<U32>(value3, 4, load<U32>(scratch5, 4));
            if (value8 == value9) {
                store<U32>(value3, 8, value4);
                goto done28;
            }
            store<U32>(value3, 8, value8);
            store<U32>(value3, 12, load<U32>(scratch5, 12));
            store<U32>(load<U32>(scratch5, 8), 8u, value4);
            value7 = load<U32>(scratch5, 12) + 4u;
        done28:;
            store<U32>(value7, 0, value4);
            store<U32>(scratch5, 12, value9);
            store<U32>(scratch5, 4, 0u);
            store<U32>(scratch5, 8, value9);
            --value6;
        done21:;
            ++value6;
            word1 = value6;
            value7 = load<U32>(arg2, 12);
            word2 = value7;
        } while (word1 != word2);
        word1 = U32(value6 == 7u) ? 6u : (value6 - (value6 >> 3));
        goto done19;
    }
    word1 = 0u;
done19:;
    store<U32>(word0, 20, (word1 - load<U32>(arg2, 8)));
    clientmem::popframe(scratch5, 16);
    goto done12;
branch14:;
    owners2285(arg2, ((value3 << 1) | 1u));
done12:;
    scratch5 = load<U32>(arg2, 0);
    probehashslot((frame + 8u), scratch5, load<U32>(arg2, 12), value12);
    value3 = load<U32>(frame, 8);
    value4 = load<U32>(arg2, 20);
done11:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U32>(arg2, 20, U32(value4 - U32(U32(load<U8>((value3 + scratch5), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    scratch5 = load<U32>(arg3, 0);
    value4 = value3;
    value3 = value4 << 4;
    arg3 = value3 + load<U32>(arg2, 4);
    store<U32>(arg3, 4, 0u);
    store<U32>(arg3, 0, scratch5);
    scratch5 = arg3 + 4u;
    store<U32>(arg3, 12, scratch5);
    store<U32>(arg3, 8, scratch5);
    scratch5 = value12 & 127u;
    store<U8>((value4 + load<U32>(arg2, 0)), 0u, scratch5);
    arg3 = 1u;
    word0 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 12);
    store<U8>((word0 + ((value6 & (value4 - 8u)) + (value6 & 7u))), 1u, scratch5);
    value3 = load<U32>(arg2, 4) + value3;
    word0 = value4 + load<U32>(arg2, 0);
    goto done2;
done3:;
    arg3 = 0u;
    word0 = scratch5 + value9;
done2:;
    arg2 = word0;
    store<U8>(arg1, 8, arg3);
    store<U32>(arg1, 4, value3);
    store<U32>(arg1, 0, arg2);
}

// 原函式 1570
void recordwriters1570(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 real1, real2;
    U32 value21 = 0, value22 = 0, word0, word1;
    F64 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F64 value29 = 0, decimal2, decimal1;
    value21 = load<U32>(arg2, 36);
    if (value21 & 128u) {
        value21 = recordreaders552(arg2);
        store<U32>(arg2, 36, value21);
    }
    value22 = load<U32>(arg3, 36);
    if (value22 & 128u) {
        value22 = recordreaders552(arg3);
        store<U32>(arg3, 36, value22);
        word0 = load<U32>(arg2, 36);
        goto done3;
    }
    word0 = value21;
done3:;
    if (!(word0 & 143u)) {
        store<U64>(arg1, 0, load<U64>(arg3, 0));
        store<U64>(arg1, 32, load<U64>(arg3, 32));
        store<U64>(arg1, 24, load<U64>(arg3, 24));
        store<U64>(arg1, 16, load<U64>(arg3, 16));
        store<U64>(arg1, 8, load<U64>(arg3, 8));
        return;
    }
    if (!(value22 & 143u)) {
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg1, 32, load<U64>(arg2, 32));
        store<U64>(arg1, 24, load<U64>(arg2, 24));
        store<U64>(arg1, 16, load<U64>(arg2, 16));
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        return;
    }
    value21 = value21 | value22;
    if (!(value21 & 12u)) {
        value8 = load<F32>(arg2, 8);
        value9 = load<F32>(arg3, 8);
        value10 = load<F32>(arg2, 20);
        value4 = load<F32>(arg3, 20);
        value5 = load<F32>(arg3, 0);
        value3 = load<F32>(arg2, 0);
        value6 = load<F32>(arg3, 16);
        value7 = load<F32>(arg2, 16);
        store<U32>(arg1, 32, 1065353216u);
        store<U64>(arg1, 24, 0ull);
        store<U32>(arg1, 12, 0u);
        store<U32>(arg1, 4, 0u);
        value6 = value7 * value6;
        store<F32>(arg1, 16, value6);
        value5 = value3 * value5;
        store<F32>(arg1, 0, value5);
        value7 = value10 + (value7 * value4);
        store<F32>(arg1, 20, value7);
        value3 = value8 + (value3 * value9);
        store<F32>(arg1, 8, value3);
        word0 = arg1;
        arg1 = U32(U32(value3 != 0.0f) | U32(value7 != 0.0f)) | U32(U32(value5 != 1.0f) ? 2u : U32(U32(value6 != 1.0f) << 1));
        store<U32>(word0, 36, U32(U32(U32(value5 != 0.0f) ? U32(U32(value6 != 0.0f) ? (arg1 | 16u) : arg1) : arg1) & 255u));
        return;
    }
    value3 = load<F32>(arg3, 0);
    value7 = load<F32>(arg2, 0);
    word0 = arg1;
    if (value21 & 8u) {
        value6 = load<F32>(arg2, 32);
        value5 = load<F32>(arg3, 32);
        value8 = load<F32>(arg2, 24);
        value9 = load<F32>(arg3, 8);
        value10 = load<F32>(arg3, 20);
        value4 = load<F32>(arg2, 28);
        value12 = (value6 * value5) + ((value8 * value9) + (value10 * value4));
        value13 = load<F32>(arg3, 28);
        value14 = load<F32>(arg3, 4);
        value15 = load<F32>(arg3, 16);
        value19 = (value6 * value13) + ((value8 * value14) + (value15 * value4));
        real1 = value6;
        value6 = load<F32>(arg3, 24);
        real2 = value8 * value3;
        value8 = load<F32>(arg3, 12);
        value20 = (real1 * value6) + (real2 + (value8 * value4));
        value4 = load<F32>(arg2, 20);
        value11 = load<F32>(arg2, 12);
        value16 = load<F32>(arg2, 16);
        value17 = (value4 * value5) + ((value11 * value9) + (value10 * value16));
        value18 = (value4 * value13) + ((value11 * value14) + (value15 * value16));
        value4 = (value4 * value6) + ((value11 * value3) + (value8 * value16));
        value11 = load<F32>(arg2, 8);
        real1 = value11 * value5;
        value5 = load<F32>(arg2, 4);
        value9 = real1 + ((value7 * value9) + (value5 * value10));
        value10 = (value11 * value13) + ((value7 * value14) + (value5 * value15));
        value3 = (value11 * value6) + ((value7 * value3) + (value5 * value8));
        word1 = 128u;
        goto done7;
    }
    real1 = load<F32>(arg2, 20);
    value23 = F64(load<F32>(arg2, 12));
    value24 = F64(load<F32>(arg3, 8));
    value25 = F64(load<F32>(arg3, 20));
    value26 = F64(load<F32>(arg2, 16));
    value17 = real1 + (F32(((value23 * value24) + (value25 * value26))));
    real1 = load<F32>(arg2, 8);
    value27 = F64(value7);
    decimal2 = value27 * value24;
    value24 = F64(load<F32>(arg2, 4));
    value9 = real1 + (F32((decimal2 + (value24 * value25))));
    value25 = F64(load<F32>(arg3, 4));
    value28 = F64(load<F32>(arg3, 16));
    value18 = F32(((value23 * value25) + (value28 * value26)));
    decimal1 = value23;
    value23 = F64(value3);
    value29 = F64(load<F32>(arg3, 12));
    value4 = F32(((decimal1 * value23) + (value29 * value26)));
    value10 = F32(((value27 * value25) + (value24 * value28)));
    value3 = F32(((value27 * value23) + (value24 * value29)));
    value12 = 1.0f;
    word1 = 192u;
done7:;
    store<U32>(word0, 36, word1);
    store<F32>(arg1, 32, value12);
    store<F32>(arg1, 28, value19);
    store<F32>(arg1, 24, value20);
    store<F32>(arg1, 20, value17);
    store<F32>(arg1, 16, value18);
    store<F32>(arg1, 12, value4);
    store<F32>(arg1, 8, value9);
    store<F32>(arg1, 4, value10);
    store<F32>(arg1, 0, value3);
}

// 原函式 1572
void recordwriters1572(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    value2 = load<U8>(arg1, 28);
    if (value2) {
        arg1 = arg1 + 29u;
        value3 = arg1 + value2;
        do {
            value2 = load<U8>(arg1, 0);
            value4 = 1u << ((value2 & 7u) & 31);
            word0 = value4;
            value2 = arg2 + (value2 >> 3);
            value5 = load<U8>(value2, 0);
            if (!(word0 & value5)) {
                store<U8>(value2, 0, (value4 | value5));
                value2 = U32(load<U8>(arg1, 0));
                if (!load<U8>(5715636u, 0)) {
                    recordwriters561();
                    store<U8>(5715636u, 0, 1u);
                }
                recordwriters1572(U32(U32(U32(U32(U32(value2 > 111u) ? 0u : value2) & 255u) * 56u) + 5709364u), arg2);
            }
            ++arg1;
            word0 = arg1;
        } while (word0 != value3);
    }
}

// 原函式 1579
void recordwriters1579(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    recordwriters652(frame, arg2, arg3, arg4, (arg5 ^ 9223372036854775808ull));
    arg2 = load<U64>(frame, 0);
    store<U64>(arg1, 8, load<U64>(frame, 8));
    store<U64>(arg1, 0, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 1586
void recordwriters1586(U32 arg1, U32 arg2) {
    U32 word0;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U32>(arg1, 40, 0u);
    store<U64>(arg1, 32, 0ull);
    store<U32>(arg1, 32, load<U32>(arg2, 32));
    store<U32>(arg1, 36, load<U32>(arg2, 36));
    store<U32>(arg1, 40, load<U32>(arg2, 40));
    store<U32>(arg2, 40, 0u);
    store<U64>(arg2, 32, 0ull);
    store<U16>(arg1, 60, U32(load<U16>(arg2, 60)));
    store<U64>(arg1, 52, load<U64>(arg2, 52));
    store<U64>(arg1, 44, load<U64>(arg2, 44));
    word0 = browserhooks398((arg2 + 32u));
}

// 原函式 1587
void recordwriters1587(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, real0, real1, real2;
    U64 value27 = 0, value28 = 0;
    frame = clientmem::pushframe(208);
    if (load<U8>(arg2, 704)) goto done2;
    store<U64>(frame, 104, load<U64>(arg3, 8));
    store<U64>(frame, 96, load<U64>(arg3, 0));
    store<U64>(frame, 176, load<U64>(arg3, 8));
    store<U64>(frame, 168, load<U64>(arg3, 0));
    arg3 = arg2 + 88u;
    real0 = 0.0f;
    word1 = load<U32>(arg2, 0);
    if (load<U8>(word1, 5)) goto done3;
    if (load<U8>(arg2, 80)) {
        value14 = load<F32>(arg2, 36);
        value13 = load<F32>(arg2, 32);
        value12 = load<F32>(arg2, 28);
        value17 = load<F32>(arg2, 24);
        value11 = load<F32>(arg2, 20);
        real0 = load<F32>(arg2, 16);
        goto done3;
    }
    value27 = load<U64>(frame, 96);
    value28 = load<U64>(frame, 104);
    store<U8>(arg2, 80, 1u);
    store<U64>(arg2, 72, 4715268810954768384ull);
    store<U64>(arg2, 64, 4715268810954768384ull);
    store<U64>(arg2, 56, 4715268810954768384ull);
    store<U64>(arg2, 48, value28);
    store<U64>(arg2, 40, value27);
    store<U64>(arg2, 32, 4715268810954768384ull);
    store<U64>(arg2, 24, 4715268810954768384ull);
    store<U64>(arg2, 16, 4715268810954768384ull);
    value11 = 15.0f;
    value17 = 15.0f;
    value12 = 15.0f;
    value13 = 15.0f;
    value14 = 15.0f;
    real0 = 15.0f;
done3:;
    value18 = real0;
    value4 = arg2 + 256u;
    real1 = load<F32>(frame, 104) - value13;
    value8 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 104, value8);
    store<U64>(frame, 160, load<U64>(frame, 104));
    real1 = load<F32>(frame, 96) - value18;
    value10 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 96, value10);
    store<U64>(frame, 152, load<U64>(frame, 96));
    buffers845((frame + 184u), arg3);
    value5 = arg2 + 348u;
    word0 = frame;
    real1 = value8;
    word2 = load<U32>(frame, 184);
    word3 = load<U32>(5189020u, 0);
    if (word2 == (word3 + load<U32>(5189032u, 0))) goto done6;
    word2 = load<U32>(frame, 188);
    arg3 = load<U32>(word2, 40);
    word2 = !textview{arg3, 92}.size();
    if (word2) goto done6;
    recordwriters1263((frame + 184u), (arg2 + 132u), (frame + 96u));
    value22 = load<F32>(frame, 192);
    value19 = load<F32>(frame, 184);
    value20 = load<F32>(frame, 196);
    value9 = load<F32>(frame, 204);
    value21 = load<F32>(frame, 188);
    real2 = load<F32>(frame, 200);
    goto done5;
done6:;
    store<U64>(frame, 200, 0ull);
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, 0ull);
    real2 = 0.0f;
done5:;
    value7 = real2;
    value15 = __builtin_wasm_max_f32((real1 - real2), 0.0f);
    store<F32>(word0, 104, value15);
    store<U64>(frame, 144, load<U64>(frame, 200));
    store<U64>(frame, 136, load<U64>(frame, 192));
    store<U64>(frame, 120, load<U64>(frame, 104));
    value10 = __builtin_wasm_max_f32((value10 - value19), 0.0f);
    store<F32>(frame, 96, value10);
    store<U64>(frame, 128, load<U64>(frame, 184));
    store<U64>(frame, 112, load<U64>(frame, 96));
    buffers845((frame + 184u), value4);
    word0 = load<U32>(frame, 184);
    word1 = load<U32>(5189020u, 0);
    if (word0 != (word1 + load<U32>(5189032u, 0))) {
        word0 = load<U32>(frame, 188);
        arg3 = load<U32>(word0, 40);
        word0 = load<U32>(arg3, 96);
        value4 = load<U8>(arg3, 103);
        word1 = value4;
        if (U32(S32(S8(value4)) < 0) ? word0 : word1) goto done8;
    }
    real0 = 0.0f;
    goto done7;
done8:;
    word0 = !textview{arg3, 44}.size();
    if (!(!word0)) {
        real0 = 0.0f;
        goto done7;
    }
    real0 = paths389((arg2 + 300u));
    value16 = load<F32>(arg2, 344);
    value6 = value16 * load<F32>(arg2, 340);
    value6 = value6 + value6;
    if (__builtin_fabsf(value6) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done11;
    }
    word1 = 2147483648u;
done11:;
    value6 = real0 + (F32(S32((word1 << 1))));
    real0 = F32((F64(value16) * 1.4));
done7:;
    value8 = real0;
    store<F32>(frame, 104, (__builtin_wasm_max_f32((value15 - value6), 0.0f)));
    store<F32>(frame, 96, (__builtin_wasm_max_f32((value10 - value6), 0.0f)));
    buffers845((frame + 184u), value5);
    word0 = load<U32>(frame, 184);
    word1 = load<U32>(5189020u, 0);
    if (word0 == (word1 + load<U32>(5189032u, 0))) goto done14;
    word0 = load<U32>(frame, 188);
    arg3 = load<U32>(word0, 40);
    word0 = !textview{arg3, 44}.size();
    if (word0) goto done14;
    recordwriters1263((frame + 184u), (arg2 + 392u), (frame + 96u));
    value23 = load<F32>(frame, 192);
    value24 = load<F32>(frame, 200);
    value25 = load<F32>(frame, 184);
    value15 = load<F32>(frame, 204);
    value16 = load<F32>(frame, 188);
    real0 = load<F32>(frame, 196);
    goto done13;
done14:;
    store<U64>(frame, 200, 0ull);
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, 0ull);
    value15 = 0.0f;
    value16 = 0.0f;
    real0 = 0.0f;
done13:;
    value10 = real0;
    store<U64>(frame, 16, load<U64>(frame, 200));
    store<U64>(frame, 8, load<U64>(frame, 192));
    store<U64>(frame, 88, load<U64>(frame, 176));
    store<U64>(frame, 72, load<U64>(frame, 160));
    store<U64>(frame, 48, load<U64>(frame, 136));
    store<U64>(frame, 56, load<U64>(frame, 144));
    store<U64>(frame, 0, load<U64>(frame, 184));
    store<U64>(frame, 80, load<U64>(frame, 168));
    store<U64>(frame, 64, load<U64>(frame, 152));
    store<U64>(frame, 40, load<U64>(frame, 128));
    store<U64>(frame, 192, load<U64>(frame, 120));
    store<U64>(frame, 184, load<U64>(frame, 112));
    store<U64>(frame, 32, load<U64>(frame, 104));
    store<U64>(frame, 24, load<U64>(frame, 96));
    value26 = U32(value14 > 0.0f) ? value14 : 0.0f;
    value9 = U32(value9 > value26) ? value9 : value26;
    value9 = U32(value8 > value9) ? value8 : value9;
    store<F32>(arg2, 540, (U32(value9 < value15) ? value15 : value9));
    store<F32>(arg2, 536, ((((value13 + 0.0f) + value7) + value6) + value24));
    value7 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value7 = U32(value7 < value20) ? value20 : value7;
    value7 = U32(value7 < value8) ? value8 : value7;
    store<F32>(arg2, 532, (U32(value7 < value10) ? value10 : value7));
    store<F32>(arg2, 528, ((((value17 + 0.0f) + value22) + value6) + value23));
    value7 = U32(value11 > 0.0f) ? value11 : 0.0f;
    value7 = U32(value7 < value21) ? value21 : value7;
    value7 = U32(value7 < value8) ? value8 : value7;
    store<F32>(arg2, 524, (U32(value7 < value16) ? value16 : value7));
    store<F32>(arg2, 520, ((((value18 + 0.0f) + value19) + value6) + value25));
    arg3 = U32(load<U8>(arg2, 704));
    store<U64>(arg2, 544, load<U64>(frame, 80));
    store<U64>(arg2, 552, load<U64>(frame, 88));
    store<F32>(arg2, 580, value14);
    store<F32>(arg2, 576, value13);
    store<F32>(arg2, 572, value12);
    store<F32>(arg2, 568, value17);
    store<F32>(arg2, 564, value11);
    store<F32>(arg2, 560, value18);
    store<U64>(arg2, 592, load<U64>(frame, 72));
    store<U64>(arg2, 584, load<U64>(frame, 64));
    store<U64>(arg2, 616, load<U64>(frame, 56));
    store<U64>(arg2, 608, load<U64>(frame, 48));
    store<U64>(arg2, 600, load<U64>(frame, 40));
    value27 = load<U64>(frame, 192);
    value28 = load<U64>(frame, 184);
    store<F32>(arg2, 660, value8);
    store<F32>(arg2, 656, value6);
    store<F32>(arg2, 652, value8);
    store<F32>(arg2, 648, value6);
    store<F32>(arg2, 644, value8);
    store<F32>(arg2, 640, value6);
    store<U64>(arg2, 624, value28);
    store<U64>(arg2, 632, value27);
    store<U64>(arg2, 664, load<U64>(frame, 24));
    store<U64>(arg2, 672, load<U64>(frame, 32));
    store<U64>(arg2, 680, load<U64>(frame, 0));
    store<U64>(arg2, 688, load<U64>(frame, 8));
    store<U64>(arg2, 696, load<U64>(frame, 16));
    if (arg3) goto done2;
    store<U8>(arg2, 704, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 520));
    store<U64>(arg1, 16, load<U64>(arg2, 536));
    store<U64>(arg1, 8, load<U64>(arg2, 528));
    clientmem::popframe(frame, 208);
}

// 原函式 1589
void recordwriters1589(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, word0, word1;
    store<U64>(arg2, 2, load<U64>(arg1, 33));
    store<U64>(arg2, 8, load<U64>(arg1, 39));
    value4 = U32(load<U8>(arg2, 13));
    if (U32(load<U8>(arg4, 1)) >= 8u) {
        arg3 = U32(!arg3) & ((value4 & 16u) >> 4);
        store<U8>(arg2, 16, arg3);
        if (!arg3) goto done2;
        word0 = arg2 + 16u;
        goto done3;
    }
    arg3 = U32(!arg3) & ((value4 & 8u) >> 3);
    store<U8>(arg2, 16, arg3);
    if (!arg3) goto done2;
    word0 = arg2 + 16u;
done3:;
    arg3 = word0;
    arg4 = load<U8>(arg4, 0);
    if (!arg4) goto done2;
    initpetals();
    if (arg4 > 118u) goto done2;
    initpetals();
    value4 = arg4 * 40u;
    if (!U32(load<U8>((value4 + 5716260u), 0u))) {
        if (load<U8>((value4 + 5716261u), 0u)) goto done2;
        if (arg4 == 93u) goto done2;
    }
    store<U8>(arg3, 0, 0u);
done2:;
    arg1 = load<U32>(arg1, 0);
    if (arg1) {
        word1 = load<U32>(arg1, 96);
        store<F32>(arg2, 20, load<F32>(word1, 408));
        arg1 = load<U32>(arg1, 0);
        if (!load<U8>(arg1, 3)) goto done6;
        arg1 = arg1 + 1388u;
        goto done7;
    }
    if (!load<U8>(clientmem::worldactive, 0)) goto done6;
    arg1 = 5441732u;
    if (!load<U8>(5440347u, 0)) goto done6;
done7:;
    word1 = load<U32>(arg1, 0);
    store<U8>(arg2, 24, (U32(load<U8>(word1, 492)) & 1u));
done6:;
}

// 原函式 1592
void recordwriters1592(U32 arg1, U32 arg2) {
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
    roundedrect(load<U32>(value2, 228), 0.0f, 0.0f, value8, value7, 10.0f, 10.0f, 10.0f, 10.0f);
    fillpath(load<U32>(value2, 228));
    const F64 minimum2 = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum2;
    store<F64>(value2, 168, value5);
    setopacity(load<U32>(value2, 228), F32(value5));
    clientmem::popframe(frame, 16);
}

// 原函式 1599
void recordwriters1599(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    F64 value18 = 0, decimal0, decimal3;
    frame = clientmem::pushframe(16);
    if (!arg5) goto done2;
repeat3:;
    if (S32(arg4) <= S32(arg7)) goto done6;
    if (S32(arg5) <= S32(arg7)) goto done6;
    if (!arg4) goto done2;
    value18 = load<F64>(arg2, 8);
    do {
        if (value18 > load<F64>(arg1, 8)) goto done5;
        arg1 = arg1 + 16u;
        --arg4;
    } while (arg4);
    goto done2;
done6:;
    if (S32(arg4) > S32(arg5)) goto done4;
    if (arg1 == arg2) goto done2;
    arg4 = arg6;
    value7 = arg1;
    do {
        arg5 = arg4;
        store<U64>(arg5, 0, load<U64>(value7, 0));
        store<U64>(arg4, 8, load<U64>(value7, 8));
        arg4 = arg4 + 16u;
        value7 = value7 + 16u;
        word0 = value7;
    } while (word0 != arg2);
    if (arg4 == arg6) goto done2;
    do {
        if (arg2 == arg3) {
            do {
                store<U64>(arg1, 0, load<U64>(arg6, 0));
                store<U64>(arg1, 8, load<U64>(arg6, 8));
                arg1 = arg1 + 16u;
                arg2 = U32(arg5 == arg6);
                arg6 = arg6 + 16u;
            } while (!arg2);
            goto done2;
        }
        decimal0 = load<F64>(arg2, 8);
        if (decimal0 > load<F64>(arg6, 8)) {
            store<U64>(arg1, 0, load<U64>(arg2, 0));
            store<U64>(arg1, 8, load<U64>(arg2, 8));
            arg2 = arg2 + 16u;
            goto done12;
        }
        store<U64>(arg1, 0, load<U64>(arg6, 0));
        store<U64>(arg1, 8, load<U64>(arg6, 8));
        arg6 = arg6 + 16u;
    done12:;
        arg1 = arg1 + 16u;
    } while (arg4 != arg6);
    goto done2;
done5:;
    if (S32(arg4) < S32(arg5)) {
        value14 = sdiv<S32>(arg5, 2u);
        value11 = value14 << 4;
        if (arg1 == arg2) {
            value8 = arg2;
            word0 = value8;
            goto done16;
        }
        value7 = U32(S32((arg2 - arg1)) >> (4 & 31));
        value18 = load<F64>((arg2 + value11), 8u);
        value8 = arg1;
        do {
            word0 = value8;
            value9 = value7 >> 1;
            value8 = value8 + (value9 << 4);
            value12 = value18 > load<F64>(value8, 8);
            value8 = value12 ? word0 : (value8 + 16u);
            value7 = value12 ? value9 : (value7 + (value9 ^ 4294967295u));
        } while (value7);
        word0 = arg1;
    done16:;
        value7 = word0;
        value11 = arg2 + value11;
        value15 = U32(S32((value8 - value7)) >> (4 & 31));
        goto done14;
    }
    if (arg4 == 1u) {
        store<U64>(frame, 8, (load<U64>((arg1 + 8u), 0u)));
        store<U64>(frame, 0, load<U64>(arg1, 0));
        store<U64>(arg1, 8, (load<U64>((arg2 + 8u), 0u)));
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        store<U64>(arg2, 8, load<U64>(frame, 8));
        store<U64>(arg2, 0, load<U64>(frame, 0));
        goto done2;
    }
    value15 = sdiv<S32>(arg4, 2u);
    value8 = value15 << 4;
    value11 = arg3;
    if (value11 != arg2) {
        value7 = U32(S32((arg3 - arg2)) >> (4 & 31));
        value18 = load<F64>((arg1 + value8), 8u);
        value11 = arg2;
        do {
            value9 = value7 >> 1;
            value12 = value11 + (value9 << 4);
            word0 = value12;
            value12 = load<F64>(value12, 8) > value18;
            value11 = value12 ? (word0 + 16u) : value11;
            value7 = value12 ? (value7 + (value9 ^ 4294967295u)) : value9;
        } while (value7);
    }
    value8 = arg1 + value8;
    value14 = U32(S32((value11 - arg2)) >> (4 & 31));
done14:;
    arg5 = arg5 - value14;
    arg4 = arg4 - value15;
    value7 = value11;
    if (arg2 == value8) goto done22;
    value7 = value8;
    if (arg2 == value11) goto done22;
    if (arg2 == (value8 + 16u)) {
        store<U64>(frame, 8, load<U64>(value8, 8));
        store<U64>(frame, 0, load<U64>(value8, 0));
        word1 = arg2;
        arg2 = ((value11 - value8) - 16u) & 4294967280u;
        value7 = buffers447(value8, word1, arg2) + arg2;
        store<U64>(value7, 8, load<U64>(frame, 8));
        store<U64>(value7, 0, load<U64>(frame, 0));
        goto done22;
    }
    if (value11 == (arg2 + 16u)) {
        value9 = value11 - 16u;
        store<U64>(frame, 8, load<U64>(value9, 8));
        store<U64>(frame, 0, load<U64>(value9, 0));
        value7 = value11;
        if (value8 != value9) {
            do {
                value7 = value7 - 16u;
                value9 = value9 - 16u;
                store<U64>(value7, 0, load<U64>(value9, 0));
                store<U64>(value7, 8, load<U64>(value9, 8));
            } while (value8 != value9);
        }
        store<U64>(value8, 0, load<U64>(frame, 0));
        store<U64>(value8, 8, load<U64>(frame, 8));
        goto done22;
    }
    value7 = arg2;
    value9 = value8;
    value17 = S32((value11 - arg2)) >> (4 & 31);
    value12 = value17;
    word0 = value12;
    value16 = S32((arg2 - value8)) >> (4 & 31);
    value13 = value16;
    word0 = value13;
    if (value16 == value17) {
        do {
            store<U64>(frame, 8, (load<U64>((value9 + 8u), 0u)));
            store<U64>(frame, 0, load<U64>(value9, 0));
            store<U64>(value9, 8, (load<U64>((value7 + 8u), 0u)));
            store<U64>(value9, 0, load<U64>(value7, 0));
            store<U64>(value7, 8, load<U64>(frame, 8));
            store<U64>(value7, 0, load<U64>(frame, 0));
            value7 = value7 + 16u;
            value9 = value9 + 16u;
            word0 = value9;
        } while (word0 != arg2);
        value7 = arg2;
        goto done22;
    }
    do {
        arg2 = value12;
        value12 = srem<S32>(value13, arg2);
        value13 = arg2;
    } while (value12);
    if (value13) {
        value12 = value8 + (value13 << 4);
        do {
            value12 = value12 - 16u;
            store<U64>(frame, 8, load<U64>(value12, 8));
            store<U64>(frame, 0, load<U64>(value12, 0));
            value13 = value16 << 4;
            arg2 = value12 + value13;
            value9 = value12;
            do {
                value7 = arg2;
                store<U64>(value9, 0, load<U64>(value7, 0));
                store<U64>(value9, 8, load<U64>(arg2, 8));
                value9 = arg2;
                arg2 = S32((value11 - arg2)) >> (4 & 31);
                arg2 = U32(S32(arg2) > S32(value16)) ? (value9 + value13) : (value8 + ((value16 - arg2) << 4));
                word0 = arg2;
            } while (word0 != value12);
            store<U64>(value7, 0, load<U64>(frame, 0));
            store<U64>(value7, 8, load<U64>(frame, 8));
        } while (value8 != value12);
    }
    value7 = value8 + (value17 << 4);
done22:;
    if (S32((value14 + value15)) < S32((arg4 + arg5))) {
        recordwriters1599(arg1, value8, value7, value15, value14, arg6, arg7);
        arg1 = value7;
        word0 = value11;
        goto done33;
    }
    recordwriters1599(value7, value11, arg3, arg4, arg5, arg6, arg7);
    arg5 = value14;
    arg4 = value15;
    arg3 = value7;
    word0 = value8;
done33:;
    arg2 = word0;
    if (arg5) goto repeat3;
    goto done2;
done4:;
    if (arg2 == arg3) goto done2;
    value7 = arg6;
    value9 = arg2;
    do {
        store<U64>(value7, 0, load<U64>(value9, 0));
        store<U64>(value7, 8, load<U64>(value9, 8));
        value7 = value7 + 16u;
        value9 = value9 + 16u;
        word0 = value9;
    } while (word0 != arg3);
    if (arg6 == value7) goto done2;
    do {
        if (arg1 == arg2) {
            do {
                arg3 = arg3 - 16u;
                value7 = value7 - 16u;
                store<U64>(arg3, 0, load<U64>(value7, 0));
                store<U64>(arg3, 8, load<U64>(value7, 8));
            } while (arg6 != value7);
            goto done2;
        }
        arg3 = arg3 - 16u;
        arg4 = arg2 - 16u;
        arg5 = value7 - 16u;
        decimal3 = load<F64>(arg5, 8);
        arg7 = decimal3 > load<F64>(arg4, 8);
        value8 = arg7 ? arg4 : arg5;
        store<U64>(arg3, 0, load<U64>(value8, 0));
        store<U64>(arg3, 8, load<U64>(value8, 8));
        arg2 = arg7 ? arg4 : arg2;
        value7 = arg7 ? value7 : arg5;
        word0 = value7;
    } while (word0 != arg6);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1608
void recordwriters1608(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value9 = 0, value10 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    do {
        recordwriters479((frame + 8u), arg1);
        value10 = arg2 + (value9 * 3u);
        store<U16>(value10, 0, U32(load<U16>(frame, 8)));
        value6 = load<U32>(arg1, 0);
        value4 = load<U32>(arg1, 4);
        if (load<U32>(arg1, 12)) {
            value7 = 0u;
            store<U32>(arg1, 12, 0u);
            value2 = load<U32>(arg1, 8);
            value5 = value2 + 1u;
            store<U32>(arg1, 8, value5);
            value3 = value2 + 2u;
            if (value3 > value4) goto done3;
            store<U32>(arg1, 8, value3);
            value5 = load<S8>((value5 + value6), 0u);
            value7 = value5 & 127u;
            if (S32(value5) >= 0) goto done3;
            if (value3 == value4) goto done3;
            value5 = 0u;
            value2 = value2 + 3u;
            word0 = value2;
            if (word0 <= value4) goto done5;
            value2 = value3;
            goto done4;
        }
        value7 = 0u;
        value2 = load<U32>(arg1, 8);
        value3 = value2 + 1u;
        if (value3 > value4) goto done3;
        store<U32>(arg1, 8, value3);
        value5 = load<S8>((value2 + value6), 0u);
        value7 = value5 & 127u;
        if (S32(value5) >= 0) goto done3;
        if (value3 == value4) goto done3;
        value5 = 0u;
        value2 = value2 + 2u;
        word1 = value2;
        if (value4 < word1) {
            value2 = value3;
            goto done7;
        }
        store<U32>(arg1, 8, value2);
        value5 = U32(load<U8>((value3 + value6), 0u));
    done7:;
        value7 = ((value5 & 127u) << 7) | value7;
        if (S32(S8(value5)) >= 0) goto done3;
        if (value2 == value4) goto done3;
        value3 = value2 + 1u;
        if (value3 > value4) goto done3;
        store<U32>(arg1, 8, value3);
        if (S32(U32(load<S8>((value2 + value6), 0u))) >= 0) goto done3;
        if (value3 == value4) goto done3;
        value2 = value3 + 1u;
        word0 = value2;
        if (word0 > value4) goto done3;
        store<U32>(arg1, 8, value2);
        if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) goto done3;
        if (value2 == value4) goto done3;
        ++value2;
        word0 = value2;
        if (word0 > value4) goto done3;
        store<U32>(arg1, 8, value2);
        goto done3;
    done5:;
        store<U32>(arg1, 8, value2);
        value5 = U32(load<U8>((value3 + value6), 0u));
    done4:;
        value7 = ((value5 & 127u) << 7) | value7;
        if (S32(S8(value5)) >= 0) goto done3;
        if (value2 == value4) goto done3;
        value3 = value2 + 1u;
        if (value3 > value4) goto done3;
        store<U32>(arg1, 8, value3);
        if (S32(U32(load<S8>((value2 + value6), 0u))) >= 0) goto done3;
        if (value3 == value4) goto done3;
        value2 = value3 + 1u;
        word0 = value2;
        if (word0 > value4) goto done3;
        store<U32>(arg1, 8, value2);
        if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) goto done3;
        if (value2 == value4) goto done3;
        ++value2;
        word0 = value2;
        if (word0 > value4) goto done3;
        store<U32>(arg1, 8, value2);
    done3:;
        store<U8>(value10, 2, value7);
        ++value9;
        word0 = value9;
    } while (word0 != 10u);
    clientmem::popframe(frame, 16);
}

// 原函式 1622
U32 recordwriters1622(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, word0, word1;
    value7 = stackptr + 4294967232u;
    store<U64>(value7, 48, 0ull);
    store<U64>(value7, 56, 0ull);
    store<U64>(value7, 32, 0ull);
    store<U64>(value7, 40, 0ull);
    if (arg3) {
        if ((arg3 - 1u) >= 3u) {
            value9 = arg3 & 4294967292u;
            do {
                value11 = value7 + 32u;
                value12 = value8 << 1;
                value6 = value11 + (U32(load<U16>((arg2 + value12), 0u)) << 1);
                store<U16>(value6, 0, (U32(load<U16>(value6, 0)) + 1u));
                value6 = (U32(load<U16>((arg2 + (value12 | 2u)), 0u)) << 1) + value11;
                store<U16>(value6, 0, (U32(load<U16>(value6, 0)) + 1u));
                value6 = (U32(load<U16>((arg2 + (value12 | 4u)), 0u)) << 1) + value11;
                store<U16>(value6, 0, (U32(load<U16>(value6, 0)) + 1u));
                value6 = (U32(load<U16>((arg2 + (value12 | 6u)), 0u)) << 1) + value11;
                store<U16>(value6, 0, (U32(load<U16>(value6, 0)) + 1u));
                value8 = value8 + 4u;
                word0 = value8;
            } while (word0 != value9);
        }
        value9 = arg3 & 3u;
        if (value9) {
            do {
                value6 = (value7 + 32u) + (U32(load<U16>((arg2 + (value8 << 1)), 0u)) << 1);
                store<U16>(value6, 0, (U32(load<U16>(value6, 0)) + 1u));
                ++value8;
                ++value10;
                word0 = value10;
            } while (word0 != value9);
        }
        value8 = load<U32>(arg5, 0);
        value11 = 15u;
        value9 = load<U16>(value7, 62);
        if (value9) goto done5;
        if (!load<U16>(value7, 60)) goto done6;
        value11 = 14u;
        value9 = 0u;
        goto done5;
    }
    value8 = load<U32>(arg5, 0);
done6:;
    value11 = 13u;
    value9 = 0u;
    if (load<U16>(value7, 58)) goto done5;
    value11 = 12u;
    if (load<U16>(value7, 56)) goto done5;
    value11 = 11u;
    if (load<U16>(value7, 54)) goto done5;
    value11 = 10u;
    if (load<U16>(value7, 52)) goto done5;
    value11 = 9u;
    if (load<U16>(value7, 50)) goto done5;
    value11 = 8u;
    if (load<U16>(value7, 48)) goto done5;
    value11 = 7u;
    if (load<U16>(value7, 46)) goto done5;
    value11 = 6u;
    if (load<U16>(value7, 44)) goto done5;
    value11 = 5u;
    if (load<U16>(value7, 42)) goto done5;
    value11 = 4u;
    if (load<U16>(value7, 40)) goto done5;
    value11 = 3u;
    if (load<U16>(value7, 38)) goto done5;
    value11 = 2u;
    if (load<U16>(value7, 36)) goto done5;
    value12 = load<U16>(value7, 34);
    if (!value12) {
        arg1 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (arg1 + 4u));
        store<U32>(arg1, 0, 320u);
        arg1 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (arg1 + 4u));
        store<U32>(arg1, 0, 320u);
        value13 = 1u;
        goto done3;
    }
    value14 = U32(value8 != 0u);
    value11 = 1u;
    value8 = 1u;
    word0 = 0u;
    goto done4;
done5:;
    value14 = U32(U32(value8 < value11) ? value8 : value11);
    value8 = 1u;
    do {
        if (load<U16>(((value7 + 32u) + (value8 << 1)), 0u)) goto done13;
        ++value8;
        word0 = value8;
    } while (word0 != value11);
    value8 = value11;
done13:;
    value12 = U32(load<U16>(value7, 34));
    word0 = 1u;
done4:;
    value17 = word0;
    value10 = 4294967295u;
    value6 = value12 & 65535u;
    if (value6 > 2u) goto done2;
    value15 = load<U16>(value7, 36);
    value6 = 4u - (value15 + (value6 << 1));
    if (S32(value6) < 0) goto done2;
    value16 = load<U16>(value7, 38);
    value6 = (value6 << 1) - value16;
    if (S32(value6) < 0) goto done2;
    value18 = load<U16>(value7, 40);
    value6 = (value6 << 1) - value18;
    if (S32(value6) < 0) goto done2;
    value19 = load<U16>(value7, 42);
    value6 = (value6 << 1) - value19;
    if (S32(value6) < 0) goto done2;
    value20 = load<U16>(value7, 44);
    value6 = (value6 << 1) - value20;
    if (S32(value6) < 0) goto done2;
    value21 = load<U16>(value7, 46);
    value6 = (value6 << 1) - value21;
    if (S32(value6) < 0) goto done2;
    value22 = load<U16>(value7, 48);
    value6 = (value6 << 1) - value22;
    if (S32(value6) < 0) goto done2;
    value23 = load<U16>(value7, 50);
    value6 = (value6 << 1) - value23;
    if (S32(value6) < 0) goto done2;
    value25 = load<U16>(value7, 52);
    value6 = (value6 << 1) - value25;
    if (S32(value6) < 0) goto done2;
    value26 = load<U16>(value7, 54);
    value6 = (value6 << 1) - value26;
    if (S32(value6) < 0) goto done2;
    value27 = load<U16>(value7, 56);
    value6 = (value6 << 1) - value27;
    if (S32(value6) < 0) goto done2;
    value13 = load<U16>(value7, 58);
    value6 = (value6 << 1) - value13;
    if (S32(value6) < 0) goto done2;
    value24 = load<U16>(value7, 60);
    value6 = (value6 << 1) - value24;
    if (S32(value6) < 0) goto done2;
    value6 = value6 << 1;
    if (value6 < value9) goto done2;
    if ((U32(!arg1) | value17) ? U32(value6 != value9) : 0u) goto done2;
    value17 = U32(value8 < value14);
    value10 = 0u;
    store<U16>(value7, 2, 0u);
    store<U16>(value7, 4, value12);
    value6 = value12 + value15;
    store<U16>(value7, 6, value6);
    value6 = value6 + value16;
    store<U16>(value7, 8, value6);
    value6 = value6 + value18;
    store<U16>(value7, 10, value6);
    value6 = value6 + value19;
    store<U16>(value7, 12, value6);
    value6 = value6 + value20;
    store<U16>(value7, 14, value6);
    value6 = value6 + value21;
    store<U16>(value7, 16, value6);
    value6 = value6 + value22;
    store<U16>(value7, 18, value6);
    value6 = value6 + value23;
    store<U16>(value7, 20, value6);
    value6 = value6 + value25;
    store<U16>(value7, 22, value6);
    value6 = value6 + value26;
    store<U16>(value7, 24, value6);
    value6 = value6 + value27;
    store<U16>(value7, 26, value6);
    value6 = value6 + value13;
    store<U16>(value7, 28, value6);
    store<U16>(value7, 30, (value6 + value24));
    if (!arg3) goto done15;
    if (arg3 != 1u) {
        value12 = arg3 & 1u;
        value9 = arg3 & 4294967294u;
        do {
            arg3 = load<U16>((arg2 + (value10 << 1)), 0u);
            if (arg3) {
                arg3 = value7 + (arg3 << 1);
                word0 = arg3;
                arg3 = load<U16>(arg3, 0);
                store<U16>(word0, 0, (arg3 + 1u));
                store<U16>((arg6 + (arg3 << 1)), 0u, value10);
            }
            value6 = value10 | 1u;
            arg3 = load<U16>((arg2 + (value6 << 1)), 0u);
            if (arg3) {
                arg3 = value7 + (arg3 << 1);
                word0 = arg3;
                arg3 = load<U16>(arg3, 0);
                store<U16>(word0, 0, (arg3 + 1u));
                store<U16>((arg6 + (arg3 << 1)), 0u, value6);
            }
            value10 = value10 + 2u;
            word0 = value10;
        } while (word0 != value9);
        if (!value12) goto done15;
    }
    arg3 = load<U16>((arg2 + (value10 << 1)), 0u);
    if (!arg3) goto done15;
    arg3 = value7 + (arg3 << 1);
    word0 = arg3;
    arg3 = load<U16>(arg3, 0);
    store<U16>(word0, 0, (arg3 + 1u));
    store<U16>((arg6 + (arg3 << 1)), 0u, value10);
done15:;
    value13 = value17 ? value14 : value8;
    value16 = 20u;
    value22 = 0u;
    value6 = arg6;
    value24 = value6;
    word0 = value24;
    value18 = 0u;
    switch (arg1) {
        case 0: goto done20;
        case 1: goto done22;
        default: goto done21;
    }
done22:;
    value10 = 1u;
    if (value13 > 9u) goto done2;
    value16 = 257u;
    value24 = 4593248u;
    value6 = 4593184u;
    value18 = 1u;
    goto done20;
done21:;
    value22 = U32(arg1 == 2u);
    value16 = 0u;
    value24 = 4593376u;
    value6 = 4593312u;
    if (arg1 != 2u) {
        goto done20;
    }
    value10 = 1u;
    if (value13 > 9u) goto done2;
done20:;
    value19 = 1u << (value13 & 31);
    value26 = value19 - 1u;
    value20 = load<U32>(arg4, 0);
    value21 = 0u;
    value9 = value13;
    value14 = 0u;
    value15 = 0u;
    arg3 = 4294967295u;
repeat24:;
    value17 = 1u << (value9 & 31);
repeat26:;
    value23 = value8 - value14;
    word0 = 0u;
    value9 = load<U16>((arg6 + (value21 << 1)), 0u);
    word1 = value9;
    if ((word1 + 1u) < value16) goto done27;
    if (value9 < value16) {
        value9 = 0u;
        word0 = 96u;
        goto done27;
    }
    arg1 = (value9 - value16) << 1;
    value9 = U32(load<U16>((value6 + arg1), 0u));
    word0 = load<U8>((arg1 + value24), 0u);
done27:;
    arg1 = word0;
    value27 = value15 >> (value14 & 31);
    value12 = 4294967295u << (value23 & 31);
    value10 = value17;
    do {
        value10 = value10 + value12;
        value25 = value20 + ((value10 + value27) << 2);
        store<U16>(value25, 2, value9);
        store<U8>(value25, 1, value23);
        store<U8>(value25, 0, arg1);
    } while (value10);
    value12 = 1u << ((value8 - 1u) & 31);
    do {
        arg1 = value12;
        value12 = arg1 >> 1;
    } while ((arg1 & value15));
    value9 = (value7 + 32u) + (value8 << 1);
    word0 = value9;
    value9 = U32(load<U16>(value9, 0)) - 1u;
    store<U16>(word0, 0, value9);
    value15 = arg1 ? (((arg1 - 1u) & value15) + arg1) : 0u;
    ++value21;
    if (!(value9 & 65535u)) {
        if (value8 == value11) goto done25;
        word0 = arg2 + (U32(load<U16>((arg6 + (value21 << 1)), 0u)) << 1);
        value8 = U32(load<U16>(word0, 0));
    }
    if (value8 <= value13) goto repeat26;
    arg1 = value15 & value26;
    if (arg1 == arg3) goto repeat26;
    value14 = value14 ? value14 : value13;
    value9 = value8 - value14;
    arg3 = 1u << (value9 & 31);
    if (value8 < value11) {
        value12 = value11 - value14;
        value10 = value8;
        do {
            arg3 = arg3 - U32(load<U16>(((value7 + 32u) + (value10 << 1)), 0u));
            if (S32(arg3) <= 0) goto done33;
            arg3 = arg3 << 1;
            ++value9;
            value10 = value9 + value14;
            word0 = value10;
        } while (word0 < value11);
        value9 = value12;
    done33:;
        arg3 = 1u << (value9 & 31);
    }
    value10 = 1u;
    value19 = arg3 + value19;
    if (value18 & U32(value19 > 852u)) goto done2;
    if (value22 & U32(value19 > 592u)) goto done2;
    arg3 = load<U32>(arg4, 0);
    value10 = arg3 + (arg1 << 2);
    store<U8>(value10, 1, value13);
    store<U8>(value10, 0, value9);
    value20 = value20 + (value17 << 2);
    store<U16>(value10, 2, ((value20 - arg3) >> 2));
    arg3 = arg1;
    goto repeat24;
done25:;
    if (value15) {
        arg1 = value20 + (value15 << 2);
        store<U16>(arg1, 2, 0u);
        store<U8>(arg1, 1, value23);
        store<U8>(arg1, 0, 64u);
    }
    store<U32>(arg4, 0, (load<U32>(arg4, 0) + (value19 << 2)));
done3:;
    store<U32>(arg5, 0, value13);
    value10 = 0u;
done2:;
    return value10;
}

// 原函式 1625
void recordwriters1625(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0;
    frame = clientmem::pushframe(112);
    store<U32>(frame, 104, 1u);
    store<U8>(frame, 100, 0u);
    store<U32>(frame, 96, 4294967295u);
    store<U32>(frame, 92, arg3);
    store<U32>(frame, 88, arg2);
    arg1 = browserhooks1617(arg1, (frame + 88u));
    if (!arg4) goto done2;
    if (arg1) goto done2;
    store<U32>(frame, 0, load<U32>(frame, 104));
    arg1 = frame + 16u;
    word0 = recordwriters440(arg1, 64u, 427584u, frame);
    assignterminatedtext(arg4, arg1);
    arg1 = U32(!load<U8>(frame, 100));
    arg2 = load<U32>(frame, 88);
    arg3 = load<U32>(frame, 96);
    value5 = load<U32>(frame, 92);
repeat3:;
    if (arg1 & 1u) {
        if (arg2 == value5) goto done2;
        arg3 = U32(load<U8>(arg2, 0));
        ++arg2;
    }
    switch ((arg3 + 1u)) {
        case 0: goto done2;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done5;
        case 6: goto done5;
        case 7: goto done5;
        case 8: goto done5;
        case 9: goto done5;
        case 10: goto done5;
        case 11: goto done2;
        default: goto done5;
    }
done5:;
    arg1 = 1u;
    if (S32(arg3) < 32) goto repeat3;
    appendtextbyte(arg4, U32(S32((arg3 << 24)) >> (24 & 31)));
    goto repeat3;
done2:;
    clientmem::popframe(frame, 112);
}

// 原函式 1631
void recordwriters1631(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>(input, 76);
    if (S32(value1) >= 0) {
        if (!value1) goto done2;
        if (load<U32>(6568852u, 0) != (value1 & 3221225471u)) goto done2;
    }
    if (load<U32>(input, 80) == 10u) goto done4;
    value1 = load<U32>(input, 20);
    if (value1 == load<U32>(input, 16)) goto done4;
    store<U32>(input, 20, (value1 + 1u));
    store<U8>(value1, 0, 10u);
    return;
done4:;
    indirect1632(input);
    return;
done2:;
    value1 = load<U32>(input, 76);
    store<U32>(input, 76, (value1 ? value1 : 1073741823u));
    value1 = input + 76u;
    if (load<U32>(input, 80) == 10u) goto done6;
    value2 = load<U32>(input, 20);
    if (value2 == load<U32>(input, 16)) goto done6;
    store<U32>(input, 20, (value2 + 1u));
    store<U8>(value2, 0, 10u);
    goto done5;
done6:;
    indirect1632(input);
done5:;
    word0 = load<U32>(value1, 0);
    store<U32>(value1, 0, 0u);
}

// 原函式 1634
void recordwriters1634(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    value4 = U32(load<U8>(arg2, 428));
    store<U64>(arg1, 260, 274877906944ull);
    store<U32>(arg1, 256, arg1);
    value3 = arg1 + 256u;
    if (value4) {
        word0 = browserhooks502(value3, (arg2 + 256u));
        store<U64>(arg1, 304, 274877906944ull);
        arg3 = arg1 + 300u;
        store<U32>(arg3, 0, (arg1 + 268u));
        word0 = browserhooks501(arg3, (arg2 + 300u));
        store<U64>(arg1, 380, 137438953472ull);
        arg3 = arg1 + 376u;
        store<U32>(arg3, 0, (arg1 + 312u));
        word0 = browserhooks500(arg3, (arg2 + 376u));
        store<U32>(arg1, 403, load<U32>(arg2, 403));
        store<U64>(arg1, 396, load<U64>(arg2, 396));
        store<U64>(arg1, 388, load<U64>(arg2, 388));
        store<U8>(arg1, 416, 0u);
        store<U8>(arg1, 408, 0u);
        if (load<U8>(arg2, 416)) {
            arg3 = load<U32>(arg2, 408);
            store<U32>(arg2, 408, 0u);
            store<U32>(arg1, 408, arg3);
            arg3 = U32(load<U16>(arg2, 412));
            store<U8>(arg1, 416, 1u);
            store<U16>(arg1, 412, arg3);
        }
        store<U8>(arg1, 420, 0u);
        value3 = arg1 + 424u;
        store<U8>(value3, 0, 0u);
        if (!load<U8>(arg2, 424)) goto done2;
        word0 = arg1 + 420u;
        goto done3;
    }
    word0 = browserhooks502(value3, (arg3 + 256u));
    store<U64>(arg1, 304, 274877906944ull);
    arg2 = arg1 + 300u;
    store<U32>(arg2, 0, (arg1 + 268u));
    word0 = browserhooks501(arg2, (arg3 + 300u));
    store<U64>(arg1, 380, 137438953472ull);
    arg2 = arg1 + 376u;
    store<U32>(arg2, 0, (arg1 + 312u));
    word0 = browserhooks500(arg2, (arg3 + 376u));
    store<U32>(arg1, 403, load<U32>(arg3, 403));
    store<U64>(arg1, 396, load<U64>(arg3, 396));
    store<U64>(arg1, 388, load<U64>(arg3, 388));
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    if (load<U8>(arg3, 416)) {
        arg2 = load<U32>(arg3, 408);
        store<U32>(arg3, 408, 0u);
        store<U32>(arg1, 408, arg2);
        arg2 = U32(load<U16>(arg3, 412));
        store<U8>(arg1, 416, 1u);
        store<U16>(arg1, 412, arg2);
    }
    store<U8>(arg1, 420, 0u);
    value3 = arg1 + 424u;
    store<U8>(value3, 0, 0u);
    if (!load<U8>(arg3, 424)) goto done2;
    arg2 = arg3;
    word0 = arg1 + 420u;
done3:;
    store<U32>(word0, 0, load<U32>(arg2, 420));
    store<U32>(arg2, 420, 4294967295u);
    store<U8>(value3, 0, 1u);
done2:;
}

// 原函式 1641
F32 recordwriters1641(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0;
    U64 value7 = 0, wide0;
    value4 = load<U32>(input, 104);
    if (S32(value4) <= 22) {
        value5 = value4 + 1u;
        value4 = load<U32>(input, 96);
        value2 = load<U32>(input, 100);
        goto done2;
    }
    value3 = load<U32>(input, 96);
    value2 = load<U32>(input, 100);
    value7 = 200ull;
    do {
        value6 = input + (value2 << 2);
        word0 = input + ((urem((value2 + 14u), 24u)) << 2);
        value1 = load<U32>(word0, 0);
        if (!value3) {
            value5 = load<U32>(value6, 0);
            word0 = value1 < value5;
            goto done5;
        }
        value5 = load<U32>(value6, 0);
        word0 = U32(!value1) | U32(value1 <= value5);
    done5:;
        value4 = word0;
        store<U32>(value6, 0, ((value1 - (value3 + value5)) & 16777215u));
        store<U32>(input, 96, value4);
        value5 = 1u;
        value2 = urem((value2 + 1u), 24u);
        value3 = value4;
        value7 = value7 - 1ull;
        wide0 = value7;
    } while (wide0 != 0ull);
done2:;
    store<U32>(input, 104, value5);
    value3 = input + (value2 << 2);
    word0 = input + ((urem((value2 + 14u), 24u)) << 2);
    value1 = load<U32>(word0, 0);
    if (!value4) {
        value6 = load<U32>(value3, 0);
        word0 = value1 < value6;
        goto done7;
    }
    value6 = load<U32>(value3, 0);
    word0 = U32(!value1) | U32(value1 <= value6);
done7:;
    value5 = word0;
    store<U32>(value3, 0, ((value1 - (value4 + value6)) & 16777215u));
    store<U32>(input, 100, (urem((value2 + 1u), 24u)));
    store<U32>(input, 96, value5);
    return (F32(load<U32>(value3, 0)) * 5.960464477539063e-08f);
}

// 原函式 1644
void recordwriters1644(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real0, real1, real2;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, word0, word1;
    F64 value25 = 0, value26 = 0, value27 = 0, value28 = 0, decimal0, decimal1;
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 8);
    value6 = load<F32>(arg2, 12);
    value7 = (((value3 - value3) * value4) * value5) * value6;
    if (value7 != value7) {
        goto done3;
    }
    value11 = U32(value4 < value6) ? value6 : value4;
    store<F32>(arg1, 12, value11);
    value12 = U32(value3 < value5) ? value5 : value3;
    store<F32>(arg1, 8, value12);
    value14 = U32(value4 > value6) ? value6 : value4;
    store<F32>(arg1, 4, value14);
    value13 = U32(value3 > value5) ? value5 : value3;
    store<F32>(arg1, 0, value13);
    if (!U32(U32(value12 > value13) & U32(value11 > value14))) {
        store<U64>(arg1, 16, 0ull);
        store<U32>(arg1, 48, 0u);
        store<U64>(arg1, 40, 0ull);
        store<U64>(arg1, 32, 0ull);
        store<U64>(arg1, 24, 0ull);
        return;
    }
    value3 = load<F32>(arg3, 0);
    real0 = (value3 - value3) * load<F32>(arg3, 4);
    real0 = real0 * load<F32>(arg3, 8);
    real0 = real0 * load<F32>(arg3, 12);
    real0 = real0 * load<F32>(arg3, 16);
    real0 = real0 * load<F32>(arg3, 20);
    real0 = real0 * load<F32>(arg3, 24);
    value3 = real0 * load<F32>(arg3, 28);
    real0 = value3;
    if (real0 != value3) {
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 8);
        value6 = load<F32>(arg2, 12);
        value7 = (((value3 - value3) * value4) * value5) * value6;
        if (value7 != value7) {
            goto done3;
        }
        value7 = U32(value4 < value6) ? value6 : value4;
        store<F32>(arg1, 12, value7);
        value8 = U32(value3 < value5) ? value5 : value3;
        store<F32>(arg1, 8, value8);
        value4 = U32(value4 > value6) ? value6 : value4;
        store<F32>(arg1, 4, value4);
        value3 = U32(value3 > value5) ? value5 : value3;
        store<F32>(arg1, 0, value3);
        arg2 = arg1 + 16u;
        if (!U32(U32(value3 < value8) & U32(value4 < value7))) {
            store<U64>(arg2, 0, 0ull);
            store<U32>(arg2, 32, 0u);
            store<U64>(arg2, 24, 0ull);
            store<U64>(arg2, 16, 0ull);
            store<U64>(arg2, 8, 0ull);
            return;
        }
        store<U64>(arg2, 0, 0ull);
        store<U64>(arg2, 24, 0ull);
        store<U64>(arg2, 16, 0ull);
        store<U64>(arg2, 8, 0ull);
        store<U32>(arg1, 48, 1u);
        return;
    }
    store<U64>(arg1, 16, load<U64>(arg3, 0));
    store<U64>(arg1, 40, load<U64>(arg3, 24));
    store<U64>(arg1, 32, load<U64>(arg3, 16));
    value18 = arg1 + 24u;
    store<U64>(value18, 0, load<U64>(arg3, 8));
    value16 = arg1 + 16u;
    value21 = arg1 + 20u;
    value9 = load<F32>(value21, 0);
    value3 = load<F32>(arg1, 16);
    arg3 = U32(!U32(value9 <= 0.0f)) & U32(U32(value3 <= 0.0f) ^ 4294967295u);
    if (!arg3) {
        store<U32>(value16, 0, 0u);
        store<U32>(value21, 0, 0u);
        value9 = 0.0f;
        value3 = 0.0f;
    }
    value19 = arg1 + 28u;
    value4 = load<F32>(value18, 0);
    real0 = value4;
    if (!U32(real0 <= 0.0f)) {
        word0 = 0u;
        value10 = load<F32>(value19, 0);
        if (!U32(value10 <= 0.0f)) goto done10;
    }
    store<U32>(value18, 0, 0u);
    store<U32>(value19, 0, 0u);
    value10 = 0.0f;
    value4 = 0.0f;
    word0 = !arg3;
done10:;
    value17 = word0;
    value20 = arg1 + 36u;
    value22 = arg1 + 32u;
    value5 = load<F32>(value22, 0);
    real0 = value5;
    if (!U32(real0 <= 0.0f)) {
        word0 = 0u;
        value6 = load<F32>(value20, 0);
        real1 = value6;
        if (!U32(real1 <= 0.0f)) goto done12;
    }
    store<U32>(value22, 0, 0u);
    store<U32>(value20, 0, 0u);
    value5 = 0.0f;
    value6 = 0.0f;
    word0 = value17;
done12:;
    arg3 = word0;
    value17 = arg1 + 44u;
    value23 = arg1 + 40u;
    value7 = load<F32>(value23, 0);
    if (!U32(value7 <= 0.0f)) {
        value8 = load<F32>(value17, 0);
        if (!U32(value8 <= 0.0f)) goto done14;
    }
    store<U32>(value23, 0, 0u);
    store<U32>(value17, 0, 0u);
    value8 = 0.0f;
    value7 = 0.0f;
    if (!arg3) goto done14;
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 8);
    value6 = load<F32>(arg2, 12);
    value7 = (((value3 - value3) * value4) * value5) * value6;
    if (value7 != value7) {
        goto done3;
    }
    value7 = U32(value4 < value6) ? value6 : value4;
    store<F32>(arg1, 12, value7);
    value8 = U32(value3 < value5) ? value5 : value3;
    store<F32>(arg1, 8, value8);
    value4 = U32(value4 > value6) ? value6 : value4;
    store<F32>(arg1, 4, value4);
    value3 = U32(value3 > value5) ? value5 : value3;
    store<F32>(arg1, 0, value3);
    if (!U32(U32(value3 < value8) & U32(value4 < value7))) {
        goto done2;
    }
    store<U64>(value16, 0, 0ull);
    store<U64>(value16, 24, 0ull);
    store<U64>(value16, 16, 0ull);
    store<U64>(value16, 8, 0ull);
    store<U32>(arg1, 48, 1u);
    return;
done14:;
    value25 = 1.0;
    value26 = F64(value3) + F64(value4);
    decimal0 = value26;
    value27 = F64(value12) - F64(value13);
    if (decimal0 > value27) {
        value25 = value27 / value26;
        value25 = U32(value25 < 1.0) ? value25 : 1.0;
    }
    value28 = F64(value10) + F64(value6);
    decimal0 = value28;
    value26 = F64(value11) - F64(value14);
    if (decimal0 > value26) {
        value28 = value26 / value28;
        value25 = U32(value25 > value28) ? value28 : value25;
    }
    value28 = F64(value5) + F64(value7);
    decimal1 = value28;
    if (value27 < decimal1) {
        value28 = value27 / value28;
        value25 = U32(value25 > value28) ? value28 : value25;
    }
    value28 = F64(value8) + F64(value9);
    decimal1 = value28;
    if (value26 < decimal1) {
        value28 = value26 / value28;
        value25 = U32(value25 > value28) ? value28 : value25;
    }
    arg3 = value18;
    value15 = value3 + value4;
    if (value3 != value15) {
        arg3 = value16;
        if (value4 != value15) goto done22;
    }
    store<U32>(arg3, 0, 0u);
done22:;
    arg3 = value20;
    value3 = value10 + value6;
    real1 = value3;
    if (value10 != real1) {
        arg3 = value19;
        if (value3 != value6) goto done24;
    }
    store<U32>(arg3, 0, 0u);
done24:;
    arg3 = value23;
    value3 = value5 + value7;
    real1 = value3;
    if (value5 != real1) {
        arg3 = value22;
        if (value3 != value7) goto done26;
    }
    store<U32>(arg3, 0, 0u);
done26:;
    arg3 = value21;
    value3 = value8 + value9;
    real1 = value3;
    if (value8 != real1) {
        arg3 = value17;
        if (value3 != value9) goto done28;
    }
    store<U32>(arg3, 0, 0u);
done28:;
    if (!U32(value25 < 1.0)) goto done30;
    value3 = F32((value25 * F64(load<F32>(value16, 0))));
    store<F32>(value16, 0, value3);
    value4 = F32((value25 * F64(load<F32>(value18, 0))));
    store<F32>(value18, 0, value4);
    if ((F64((value3 + value4))) > value27) {
        arg3 = value3 > value4;
        value24 = arg3 ? value16 : value18;
        value4 = arg3 ? value4 : value3;
        real0 = value4;
        value3 = F32((value27 - F64(value4)));
        real1 = value3;
        if ((F64((real0 + real1))) > value27) {
            do {
                value3 = values1163(value3);
                real2 = value3;
            } while (value27 < (F64((value4 + real2))));
        }
        store<F32>(value24, 0, value3);
    }
    value3 = F32((value25 * F64(load<F32>(value19, 0))));
    store<F32>(value19, 0, value3);
    value4 = F32((value25 * F64(load<F32>(value20, 0))));
    store<F32>(value20, 0, value4);
    if ((F64((value3 + value4))) > value26) {
        arg3 = value3 > value4;
        value24 = arg3 ? value19 : value20;
        value4 = arg3 ? value4 : value3;
        real0 = value4;
        value3 = F32((value26 - F64(value4)));
        real1 = value3;
        if ((F64((real0 + real1))) > value26) {
            do {
                value3 = values1163(value3);
                real2 = value3;
            } while (value26 < (F64((value4 + real2))));
        }
        store<F32>(value24, 0, value3);
    }
    value3 = F32((value25 * F64(load<F32>(value22, 0))));
    store<F32>(value22, 0, value3);
    value4 = F32((value25 * F64(load<F32>(value23, 0))));
    store<F32>(value23, 0, value4);
    if ((F64((value3 + value4))) > value27) {
        arg3 = value3 > value4;
        value24 = arg3 ? value22 : value23;
        value4 = arg3 ? value4 : value3;
        real0 = value4;
        value3 = F32((value27 - F64(value4)));
        real1 = value3;
        if ((F64((real0 + real1))) > value27) {
            do {
                value3 = values1163(value3);
                real2 = value3;
            } while (value27 < (F64((value4 + real2))));
        }
        store<F32>(value24, 0, value3);
    }
    value3 = F32((value25 * F64(load<F32>(value17, 0))));
    store<F32>(value17, 0, value3);
    value4 = F32((value25 * F64(load<F32>(value21, 0))));
    store<F32>(value21, 0, value4);
    if (!U32(value26 < (F64((value3 + value4))))) goto done30;
    arg3 = value3 > value4;
    value24 = arg3 ? value17 : value21;
    value4 = arg3 ? value4 : value3;
    real0 = value4;
    value3 = F32((value26 - F64(value4)));
    real1 = value3;
    if ((F64((real0 + real1))) > value26) {
        do {
            value3 = values1163(value3);
            real2 = value3;
        } while (value26 < (F64((value4 + real2))));
    }
    store<F32>(value24, 0, value3);
done30:;
    value4 = load<F32>(value16, 0);
    real0 = value4;
    if (!U32(real0 <= 0.0f)) {
        value6 = load<F32>(value21, 0);
        real0 = value6;
        if (!U32(real0 <= 0.0f)) goto done42;
    }
    store<U32>(value16, 0, 0u);
    store<U32>(value21, 0, 0u);
    value6 = 0.0f;
    value4 = 0.0f;
done42:;
    value5 = load<F32>(value18, 0);
    real0 = value5;
    if (!U32(real0 <= 0.0f)) {
        value7 = load<F32>(value19, 0);
        if (!U32(value7 <= 0.0f)) goto done44;
    }
    store<U32>(value18, 0, 0u);
    store<U32>(value19, 0, 0u);
    value7 = 0.0f;
    value5 = 0.0f;
done44:;
    value3 = load<F32>(value22, 0);
    real0 = value3;
    if (!U32(real0 <= 0.0f)) {
        value8 = load<F32>(value20, 0);
        if (!U32(value8 <= 0.0f)) goto done46;
    }
    store<U32>(value22, 0, 0u);
    store<U32>(value20, 0, 0u);
    value8 = 0.0f;
    value3 = 0.0f;
done46:;
    value10 = load<F32>(value23, 0);
    if (!U32(value10 <= 0.0f)) {
        value9 = load<F32>(value17, 0);
        if (!U32(value9 <= 0.0f)) goto done48;
    }
    store<U32>(value23, 0, 0u);
    store<U32>(value17, 0, 0u);
    value9 = 0.0f;
    value10 = 0.0f;
done48:;
    arg3 = U32(U32(value3 == 0.0f) | U32(value8 == 0.0f));
    value18 = U32(U32(value5 == 0.0f) | U32(value7 == 0.0f));
    value19 = U32(U32(value4 == 0.0f) | U32(value6 == 0.0f));
    if (value3 != value5) goto done51;
    if (value7 != value8) goto done51;
    word0 = U32(value4 == value5) & U32(value6 == value7);
    goto done50;
done51:;
    word0 = 0u;
done50:;
    value17 = word0;
    arg3 = U32(U32(U32(U32(U32(value10 == 0.0f) | U32(value9 == 0.0f)) & arg3) & value18) & value19);
    if (value3 != value10) goto done56;
    if (value8 != value9) goto done56;
    if (!arg3) {
        if (!value17) goto done53;
        if (!U32(value4 >= ((value12 - value13) * 0.5f))) goto done54;
        if (!U32(value6 >= ((value11 - value14) * 0.5f))) goto done54;
        store<U32>(arg1, 48, 2u);
        value3 = F32((value26 * 0.5));
        store<F32>(arg1, 44, value3);
        value4 = F32((value27 * 0.5));
        store<F32>(arg1, 40, value4);
        store<F32>(arg1, 36, value3);
        store<F32>(arg1, 32, value4);
        store<F32>(arg1, 28, value3);
        store<F32>(arg1, 24, value4);
        store<F32>(arg1, 20, value3);
        store<F32>(arg1, 16, value4);
        goto done52;
    done56:;
        if (!arg3) goto done53;
    }
    store<U32>(arg1, 48, 1u);
    goto done52;
done54:;
    store<U32>(arg1, 48, 3u);
    goto done52;
done53:;
    word1 = U32(value4 == value10) ? U32(U32(value6 == value7) ? U32(U32(value3 == value5) ? U32(U32(value8 == value9) ? 4u : 5u) : 5u) : 5u) : 5u;
    store<U32>(arg1, 48, word1);
    if (recordreaders1393(arg1)) goto done52;
    value3 = value11 * (value12 * ((value13 - value13) * value14));
    real0 = value3;
    if (real0 != value3) {
        store<U64>(arg1, 0, 0ull);
        store<U32>(arg1, 48, 0u);
        store<U64>(arg1, 40, 0ull);
        store<U64>(arg1, 32, 0ull);
        store<U64>(arg1, 24, 0ull);
        store<U64>(arg1, 16, 0ull);
        store<U64>(arg1, 8, 0ull);
        goto done52;
    }
    value3 = U32(value11 < value14) ? value11 : value14;
    store<F32>(arg1, 4, value3);
    value4 = U32(value12 < value13) ? value12 : value13;
    store<F32>(arg1, 0, value4);
    if (!U32(U32(value4 < value12) & U32(value3 < value11))) {
        store<U64>(value16, 0, 0ull);
        store<U32>(value16, 32, 0u);
        store<U64>(value16, 24, 0ull);
        store<U64>(value16, 16, 0ull);
        store<U64>(value16, 8, 0ull);
        goto done52;
    }
    store<U64>(value16, 0, 0ull);
    store<U64>(value16, 24, 0ull);
    store<U64>(value16, 16, 0ull);
    store<U64>(value16, 8, 0ull);
    store<U32>(arg1, 48, 1u);
done52:;
    if (!recordreaders1393(arg1)) {
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 8);
        value6 = load<F32>(arg2, 12);
        value7 = (((value3 - value3) * value4) * value5) * value6;
        if (value7 != value7) {
            goto done3;
        }
        value7 = U32(value4 < value6) ? value6 : value4;
        store<F32>(arg1, 12, value7);
        value8 = U32(value3 < value5) ? value5 : value3;
        store<F32>(arg1, 8, value8);
        value4 = U32(value4 > value6) ? value6 : value4;
        store<F32>(arg1, 4, value4);
        value3 = U32(value3 > value5) ? value5 : value3;
        store<F32>(arg1, 0, value3);
        if (!U32(U32(value3 < value8) & U32(value4 < value7))) {
            goto done2;
        }
        store<U64>(value16, 0, 0ull);
        store<U64>(value16, 24, 0ull);
        store<U64>(value16, 16, 0ull);
        store<U64>(value16, 8, 0ull);
        store<U32>(arg1, 48, 1u);
    }
    return;
done3:;
    store<U64>(arg1, 0, 0ull);
    store<U32>(arg1, 48, 0u);
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 32, 0ull);
    store<U64>(arg1, 24, 0ull);
    store<U64>(arg1, 16, 0ull);
    store<U64>(arg1, 8, 0ull);
    return;
done2:;
    store<U64>(value16, 0, 0ull);
    store<U32>(value16, 32, 0u);
    store<U64>(value16, 24, 0ull);
    store<U64>(value16, 16, 0ull);
    store<U64>(value16, 8, 0ull);
}

// 原函式 1645
void recordwriters1645(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0;
    if (!(U32(load<U8>(6462892u, 0)) & 1u)) {
        store<U8>(6462684u, 0, 3u);
        store<U64>(6462644u, 0, 4647714816528482304ull);
        store<U64>(6462636u, 0, 13871086855530741760ull);
        store<U8>(6462632u, 0, 2u);
        store<U64>(6462584u, 0, 0ull);
        store<U8>(6462580u, 0, 1u);
        store<U8>(6462736u, 0, 4u);
        store<U64>(6462688u, 0, load<U64>(4542256u, 0));
        store<U64>(6462696u, 0, load<U64>(4542264u, 0));
        store<U64>(6462704u, 0, load<U64>(4542272u, 0));
        store<U64>(6462740u, 0, load<U64>(4542280u, 0));
        store<U64>(6462748u, 0, load<U64>(4542288u, 0));
        store<U64>(6462756u, 0, load<U64>(4542296u, 0));
        store<U64>(6462764u, 0, load<U64>(4542304u, 0));
        store<U8>(6462528u, 0, 0u);
        store<U8>(6462788u, 0, 5u);
        store<U8>(6462840u, 0, 6u);
        store<U64>(6462792u, 0, load<U64>(4542312u, 0));
        store<U64>(6462800u, 0, load<U64>(4542320u, 0));
        store<U64>(6462808u, 0, load<U64>(4542328u, 0));
        store<U64>(6462816u, 0, load<U64>(4542336u, 0));
        store<U64>(6462824u, 0, load<U64>(4542344u, 0));
        store<U64>(6462844u, 0, load<U64>(4542352u, 0));
        store<U64>(6462852u, 0, load<U64>(4542360u, 0));
        store<U64>(6462860u, 0, load<U64>(4542368u, 0));
        store<U64>(6462868u, 0, load<U64>(4542376u, 0));
        store<U64>(6462876u, 0, load<U64>(4542384u, 0));
        store<U64>(6462884u, 0, load<U64>(4542392u, 0));
        store<U8>(6462892u, 0, 1u);
    }
    arg2 = arg2 * 52u;
    value2 = load<U8>((arg2 + 6462528u), 0u);
    if (value2) {
        arg2 = arg2 + 6462532u;
        value2 = arg2 + (value2 << 3);
        do {
            word0 = load<U32>(arg1, 0);
            word0 = load<U32>(word0, 0);
            beginpath(load<U32>(word0, 228));
            value4 = load<F32>(arg2, 4);
            value5 = load<F32>(arg2, 0);
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            arcpath(load<U32>(value3, 228), value5, value4, 2.200000047683716f, 0.0f, 6.2831854820251465f, 0u);
            word0 = load<U32>(arg1, 0);
            word0 = load<U32>(word0, 0);
            fillpath(load<U32>(word0, 228));
            arg2 = arg2 + 8u;
            word0 = arg2;
        } while (word0 != value2);
    }
}

// 原函式 1650
void formatunsigneddecimal(U32 result, U32 begin, U32 end, U32 value) {
    const U32 room = end - begin;
    U32 cursor, high, rest, middle, error;
    if (S32(room) <= 9) {
        error = 61u;
        if (S32(room) < S32(decimaldigits(value))) goto finish;
    }
    if (value <= 99999999u) {
        cursor = writeuptoeightdigits(begin, value);
        goto success;
    }
    high = udiv(value, 100000000u);
    cursor = writeuptotwodigits(begin, high);
    rest = value - high * 100000000u;
    middle = udiv(rest, 10000u);
    cursor = writefourdigits(cursor, middle);
    cursor = writefourdigits(cursor, rest - middle * 10000u);
success:
    end = cursor;
    error = 0u;
finish:
    store<U32>(result, 4, error);
    store<U32>(result, 0, end);
}

// 原函式 1653
U32 writeuptotwodigits(U32 dest, U32 value) {
    if (value <= 9u) {
        store<U8>(dest, 0, value + '0');
        return dest + 1u;
    }
    store<U16>(dest, 0, decimalpair(value));
    return dest + 2u;
}

// 原函式 1657
U32 recordwriters1657(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    store<U32>(arg5, 0, arg3);
    store<U32>(arg8, 0, arg6);
    return 3u;
}

// 原函式 1658
U32 recordwriters1658(U32 input) {
    U32 frame = 0, value2 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    input = recordwriters713((frame + 8u), input);
    word2 = load<U32>(6568924u, 0);
    word2 = load<U32>(word2, 0);
    value2 = word2 ? 4u : 1u;
    input = load<U32>(input, 0);
    if (input) {
        word0 = load<U32>(6568924u, 0);
        if (input) {
            store<U32>(6568924u, 0, U32(U32(input == 4294967295u) ? 6579704u : input));
        }
    }
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 1659
U32 recordwriters1659(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    arg5 = recordwriters713((frame + 8u), arg5);
    arg2 = recordwriters1120(arg1, arg2, arg3, arg4);
    arg1 = load<U32>(arg5, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 1660
U32 recordwriters1660(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4603288u);
    word0 = load<U32>(input, 8);
    if (word0 != owners505()) {
        owners1719(load<U32>(input, 8));
    }
    return input;
}

// 原函式 1662
U32 recordwriters1662(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
repeat6:;
    arg2 = load<U32>(arg1, 12);
    if (arg2 >= arg4) goto done7;
    if (arg6 >= arg7) goto done7;
    value8 = load<S8>(arg2, 0);
    arg3 = value8 & 255u;
    word0 = arg1;
    if (S32(value8) >= 0) {
        store<U16>(arg6, 0, arg3);
        word1 = arg2 + 1u;
        goto done8;
    }
    value10 = 2u;
    if (value8 < 4294967234u) goto done3;
    if (value8 <= 4294967263u) {
        if (S32((arg4 - arg2)) < 2) goto done4;
        value8 = load<U8>(arg2, 1);
        if ((value8 & 192u) != 128u) goto done5;
        store<U16>(arg6, 0, ((value8 & 63u) | ((arg3 << 6) & 1984u)));
        word1 = arg2 + 2u;
        goto done8;
    }
    if (value8 <= 4294967279u) {
        if (S32((arg4 - arg2)) < 3) goto done4;
        value9 = U32(load<U8>(arg2, 2));
        value8 = U32(load<U8>(arg2, 1));
        if (arg3 != 237u) {
            if (arg3 != 224u) goto done13;
            if ((value8 & 224u) == 160u) goto done12;
            goto done5;
        }
        if ((value8 & 224u) == 128u) goto done12;
        goto done5;
    done13:;
        if ((value8 & 192u) != 128u) goto done5;
    done12:;
        if ((value9 & 192u) != 128u) goto done5;
        store<U16>(arg6, 0, ((value9 & 63u) | (((value8 & 63u) << 6) | (arg3 << 12))));
        word1 = arg2 + 3u;
        goto done8;
    }
    if (value8 > 4294967284u) goto done3;
    value10 = 1u;
    if (S32((arg4 - arg2)) < 4) goto done5;
    value9 = U32(load<U8>(arg2, 3));
    value8 = U32(load<U8>(arg2, 2));
    arg2 = U32(load<U8>(arg2, 1));
    switch ((arg3 - 240u)) {
        case 0: goto done18;
        case 1: goto done16;
        case 2: goto done16;
        case 3: goto done16;
        case 4: goto done17;
        default: goto done16;
    }
done18:;
    if (((arg2 + 112u) & 255u) >= 48u) goto done3;
    goto done15;
done17:;
    if ((arg2 & 240u) != 128u) goto done3;
    goto done15;
done16:;
    if ((arg2 & 192u) != 128u) goto done3;
done15:;
    if ((value8 & 192u) != 128u) goto done3;
    if ((value9 & 192u) != 128u) goto done3;
    if (S32((arg7 - arg6)) < 4) goto done5;
    value10 = 2u;
    arg3 = arg3 & 7u;
    if ((((arg2 << 12) & 196608u) | (arg3 << 18)) > 1114111u) goto done5;
    arg2 = arg2 << 2;
    word2 = ((((value8 >> 4) & 3u) | (((arg2 & 192u) | (arg3 << 8)) | (arg2 & 60u))) + 16320u) | 55296u;
    store<U16>(arg6, 0, word2);
    store<U32>(arg1, 8, (arg6 + 2u));
    store<U16>(arg6, 2, ((((value8 << 6) & 960u) | (value9 & 63u)) | 56320u));
    word1 = load<U32>(arg1, 12) + 4u;
done8:;
    store<U32>(word0, 12, word1);
    arg6 = load<U32>(arg1, 8) + 2u;
    store<U32>(arg1, 8, arg6);
    goto repeat6;
done7:;
    value10 = U32(arg2 < arg4);
done5:;
    word0 = value10;
    goto done2;
done4:;
    word0 = 1u;
    goto done2;
done3:;
    word0 = 2u;
done2:;
    arg2 = word0;
    store<U32>(arg5, 0, load<U32>(arg1, 12));
    store<U32>(arg8, 0, load<U32>(arg1, 8));
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 1663
U32 recordwriters1663(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, word0;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    arg3 = load<U32>(arg1, 12);
repeat4:;
    if (arg3 >= arg4) {
        arg6 = 0u;
        goto done3;
    }
    arg2 = load<U16>(arg3, 0);
    if (arg2 <= 127u) {
        arg6 = 1u;
        arg3 = load<U32>(arg1, 8);
        if (S32((arg7 - arg3)) <= 0) goto done3;
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, arg2);
        goto done7;
    }
    if (arg2 <= 2047u) {
        arg3 = load<U32>(arg1, 8);
        if (S32((arg7 - arg3)) < 2) goto done6;
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 >> 6) | 192u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
        goto done7;
    }
    if (arg2 <= 55295u) {
        arg3 = load<U32>(arg1, 8);
        if (S32((arg7 - arg3)) < 3) goto done6;
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 >> 12) | 224u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, (((arg2 >> 6) & 63u) | 128u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
        goto done7;
    }
    if (arg2 <= 56319u) {
        arg6 = 1u;
        if (S32((arg4 - arg3)) < 4) goto done3;
        value8 = load<U16>(arg3, 2);
        if ((value8 & 64512u) != 56320u) goto done12;
        if (S32((arg7 - load<U32>(arg1, 8))) < 4) goto done3;
        store<U32>(arg1, 12, (arg3 + 2u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        word0 = arg3;
        arg3 = ((arg2 >> 6) & 15u) + 1u;
        store<U8>(word0, 0, ((arg3 >> 2) | 240u));
        arg6 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg6 + 1u));
        store<U8>(arg6, 0, ((((arg3 << 4) & 48u) | ((arg2 >> 2) & 15u)) | 128u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((((value8 >> 6) & 15u) | ((arg2 << 4) & 48u)) | 128u));
        arg2 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg2 + 1u));
        store<U8>(arg2, 0, ((value8 & 63u) | 128u));
        goto done7;
    }
    if (!(arg2 >= 57344u)) {
    done12:;
        word0 = 2u;
        goto done2;
    }
    arg3 = load<U32>(arg1, 8);
    if (S32((arg7 - arg3)) < 3) goto done6;
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, ((arg2 >> 12) | 224u));
    arg3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, (((arg2 >> 6) & 63u) | 128u));
    arg3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
done7:;
    arg3 = load<U32>(arg1, 12) + 2u;
    store<U32>(arg1, 12, arg3);
    goto repeat4;
done6:;
    word0 = 1u;
    goto done2;
done3:;
    word0 = arg6;
done2:;
    arg2 = word0;
    store<U32>(arg5, 0, load<U32>(arg1, 12));
    store<U32>(arg8, 0, load<U32>(arg1, 8));
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 1665
U32 recordwriters1665(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
repeat5:;
    arg2 = load<U32>(arg1, 12);
    if (arg2 >= arg4) goto done6;
    if (arg6 >= arg7) goto done6;
    value8 = load<S8>(arg2, 0);
    arg3 = value8 & 255u;
    if (S32(value8) >= 0) {
        value8 = 1u;
        goto done7;
    }
    value10 = 2u;
    if (value8 < 4294967234u) goto done4;
    if (value8 <= 4294967263u) {
        if (S32((arg4 - arg2)) < 2) goto done3;
        value8 = load<U8>(arg2, 1);
        if ((value8 & 192u) != 128u) goto done4;
        arg3 = (value8 & 63u) | ((arg3 << 6) & 1984u);
        value8 = 2u;
        goto done7;
    }
    if (value8 <= 4294967279u) {
        if (S32((arg4 - arg2)) < 3) goto done3;
        value9 = U32(load<U8>(arg2, 2));
        value8 = U32(load<U8>(arg2, 1));
        if (arg3 != 237u) {
            if (arg3 != 224u) goto done12;
            if ((value8 & 224u) == 160u) goto done11;
            goto done4;
        }
        if ((value8 & 224u) == 128u) goto done11;
        goto done4;
    done12:;
        if ((value8 & 192u) != 128u) goto done4;
    done11:;
        if ((value9 & 192u) != 128u) goto done4;
        arg3 = (value9 & 63u) | (((arg3 << 12) & 61440u) | ((value8 & 63u) << 6));
        value8 = 3u;
        goto done7;
    }
    if (value8 > 4294967284u) goto done4;
    if (S32((arg4 - arg2)) < 4) goto done3;
    value11 = U32(load<U8>(arg2, 3));
    value12 = U32(load<U8>(arg2, 2));
    value9 = U32(load<U8>(arg2, 1));
    switch ((arg3 - 240u)) {
        case 0: goto done17;
        case 1: goto done15;
        case 2: goto done15;
        case 3: goto done15;
        case 4: goto done16;
        default: goto done15;
    }
done17:;
    if (((value9 + 112u) & 255u) < 48u) goto done14;
    goto done4;
done16:;
    if ((value9 & 240u) == 128u) goto done14;
    goto done4;
done15:;
    if ((value9 & 192u) != 128u) goto done4;
done14:;
    if ((value12 & 192u) != 128u) goto done4;
    if ((value11 & 192u) != 128u) goto done4;
    value8 = 4u;
    arg3 = (value11 & 63u) | (((value12 << 6) & 4032u) | (((arg3 << 18) & 1835008u) | ((value9 & 63u) << 12)));
    if (arg3 > 1114111u) goto done4;
done7:;
    store<U32>(arg6, 0, arg3);
    store<U32>(arg1, 12, (arg2 + value8));
    arg6 = load<U32>(arg1, 8) + 4u;
    store<U32>(arg1, 8, arg6);
    goto repeat5;
done6:;
    value10 = U32(arg2 < arg4);
done4:;
    word0 = value10;
    goto done2;
done3:;
    word0 = 1u;
done2:;
    arg2 = word0;
    store<U32>(arg5, 0, load<U32>(arg1, 12));
    store<U32>(arg8, 0, load<U32>(arg1, 8));
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 1666
U32 recordwriters1666(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 word0;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    store<U32>(arg1, 12, arg3);
    store<U32>(arg1, 8, arg6);
    arg2 = load<U32>(arg1, 12);
repeat4:;
    if (arg2 >= arg4) {
        arg3 = 0u;
        goto done3;
    }
    arg3 = 2u;
    arg2 = load<U32>(arg2, 0);
    if (arg2 > 1114111u) goto done3;
    if ((arg2 & 4294965248u) == 55296u) goto done3;
    if (arg2 <= 127u) {
        arg3 = 1u;
        arg6 = load<U32>(arg1, 8);
        if (S32((arg7 - arg6)) <= 0) goto done3;
        store<U32>(arg1, 8, (arg6 + 1u));
        store<U8>(arg6, 0, arg2);
        goto done7;
    }
    if (arg2 <= 2047u) {
        arg3 = load<U32>(arg1, 8);
        if (S32((arg7 - arg3)) < 2) goto done6;
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 >> 6) | 192u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
        goto done7;
    }
    arg3 = load<U32>(arg1, 8);
    arg6 = arg7 - arg3;
    if (arg2 <= 65535u) {
        if (S32(arg6) < 3) goto done6;
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 >> 12) | 224u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, (((arg2 >> 6) & 63u) | 128u));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, (arg3 + 1u));
        store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
        goto done7;
    }
    if (S32(arg6) < 4) goto done6;
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, ((arg2 >> 18) | 240u));
    arg3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, (((arg2 >> 12) & 63u) | 128u));
    arg3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, (((arg2 >> 6) & 63u) | 128u));
    arg3 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, (arg3 + 1u));
    store<U8>(arg3, 0, ((arg2 & 63u) | 128u));
done7:;
    arg2 = load<U32>(arg1, 12) + 4u;
    store<U32>(arg1, 12, arg2);
    goto repeat4;
done6:;
    word0 = 1u;
    goto done2;
done3:;
    word0 = arg3;
done2:;
    arg2 = word0;
    store<U32>(arg5, 0, load<U32>(arg1, 12));
    store<U32>(arg8, 0, load<U32>(arg1, 8));
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 1667
U32 recordwriters1667(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4603336u);
    word0 = releasetextbuffer((input + 12u));
    return input;
}

// 原函式 1669
U32 recordwriters1669(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4603376u);
    word0 = releasetextbuffer((input + 16u));
    return input;
}

// 原函式 1671
void recordwriters1671(U32 input) {
    store<U32>(input, 0, owners505());
}

// 原函式 1673
U32 recordwriters1673(U32 arg1, U32 arg2) {
    U32 word0;
    if (arg2 > 30u) goto done3;
    if (load<U8>(arg1, 120)) goto done3;
    store<U8>(arg1, 120, 1u);
    word0 = arg1;
    goto done2;
done3:;
    word0 = owners863(arg2);
done2:;
    return word0;
}

// 原函式 1674
U32 recordwriters1674() {
    U32 frame = 0, value1 = 0, value2 = 0, word2;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, 1073741823u);
    store<U32>(frame, 8, 2147483647u);
    value1 = frame + 8u;
    value2 = frame + 12u;
    word2 = load<U32>(value1, 0);
    word2 = word2 < load<U32>(value2, 0);
    value1 = load<U32>((word2 ? value1 : value2), 0u);
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 1675
void recordwriters1675(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 0, arg1);
    arg1 = load<U32>(arg1, 4);
    store<U32>(frame, 4, arg1);
    store<U32>(frame, 8, (arg1 + (arg2 << 2)));
    arg2 = load<U32>(frame, 4);
    arg1 = load<U32>(frame, 8);
repeat2:;
    if (arg1 == arg2) {
        word0 = load<U32>(frame, 0);
        store<U32>(word0, 4, load<U32>(frame, 4));
        clientmem::popframe(frame, 16);
        goto done3;
    }
    store<U32>(arg2, 0, 0u);
    arg2 = arg2 + 4u;
    store<U32>(frame, 4, arg2);
    goto repeat2;
done3:;
}

// 原函式 1683
void recordwriters1683(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    word0 = load<U32>(arg2, 0);
    value2 = indirect1722(word0);
    store<U32>(arg1, 4, load<U32>(arg2, 0));
    store<U32>(arg1, 0, value2);
}

// 原函式 1689
void recordwriters1689(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    word0 = load<U32>(arg2, 0);
    value2 = U32(S32((indirect1728(word0) << 24)) >> (24 & 31));
    store<U32>(arg1, 4, load<U32>(arg2, 0));
    store<U8>(arg1, 0, value2);
}

// 原函式 1693
void recordwriters1693(U32 arg1, U32 arg2) {
    store<U8>(arg1, 11, 1u);
    store<U8>(fillbytecount(arg1, 1u, 45u), 1u, 0u);
}

// 原函式 1695
void recordwriters1695(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word1;
    arg2 = indirect745(arg2, arg3, arg4, arg5, 4u);
    if (!(U32(load<U8>(arg4, 0)) & 4u)) {
        word1 = U32(U32(S32(arg2) < 69) ? (arg2 + 2000u) : U32(U32(S32(arg2) < 100) ? (arg2 + 1900u) : arg2)) - 1900u;
        store<U32>(arg1, 0, word1);
    }
}

// 原函式 1698
void recordwriters1698(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word1;
    arg2 = indirect746(arg2, arg3, arg4, arg5, 4u);
    if (!(U32(load<U8>(arg4, 0)) & 4u)) {
        word1 = U32(U32(S32(arg2) < 69) ? (arg2 + 2000u) : U32(U32(S32(arg2) < 100) ? (arg2 + 1900u) : arg2)) - 1900u;
        store<U32>(arg1, 0, word1);
    }
}

// 原函式 1702
U32 recordwriters1702(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    value4 = arg1;
    if (arg2 < 1073741808u) {
        if (arg2 < 2u) {
            store<U8>(value4, 11, arg2);
            goto done4;
        }
        word0 = value4;
        if (arg2 >= 2u) {
            value3 = (arg2 + 4u) & 4294967292u;
            word1 = value3;
            --value3;
            word1 = U32(value3 == 2u) ? word1 : value3;
            goto done6;
        }
        word1 = 1u;
    done6:;
        value5 = word1 + 1u;
        value3 = owners863(value5);
        store<U32>(word0, 0, value3);
        store<U32>(value4, 8, (value5 | 2147483648u));
        store<U32>(value4, 4, arg2);
        value4 = value3;
    done4:;
        value3 = arg2;
        value5 = value4;
        do {
            store<U32>(value5, 0, arg3);
            value5 = value5 + 4u;
            --value3;
        } while (value3);
        store<U32>(((arg2 << 2) + value4), 0u, 0u);
        goto done2;
    }
    actions630();
    __builtin_trap();
done2:;
    return arg1;
}

// 原函式 1706
U32 recordwriters1706(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word2;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg3);
    arg2 = recordwriters713((frame + 8u), arg2);
    word2 = load<U32>(frame, 12);
    arg3 = owners1341(arg1, 381411u, word2);
    arg1 = load<U32>(arg2, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(frame, 16);
    return arg3;
}

// 原函式 1707
void recordwriters1707(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U64 value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value12 = 0, word0;
    U32 framebase;
    U32 framebase2;
    U32 framebase3;
    frame = clientmem::pushframe(32);
    if (arg2 != arg3) {
        value12 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        framebase = clientmem::pushframe(16);
        word0 = owners505();
        framebase2 = clientmem::pushframe(16);
        framebase3 = clientmem::pushframe(16);
        recordwriters1332(framebase3, arg2, (frame + 28u), 2u);
        value4 = load<U64>(framebase3, 0);
        store<U64>(framebase2, 8, load<U64>(framebase3, 8));
        store<U64>(framebase2, 0, value4);
        clientmem::popframe(framebase3, 16);
        value4 = load<U64>(framebase2, 0);
        store<U64>(framebase, 8, load<U64>(framebase2, 8));
        store<U64>(framebase, 0, value4);
        clientmem::popframe(framebase2, 16);
        value4 = load<U64>(framebase, 0);
        store<U64>(frame, 16, load<U64>(framebase, 8));
        store<U64>(frame, 8, value4);
        clientmem::popframe(framebase, 16);
        value4 = load<U64>(frame, 16);
        value5 = load<U64>(frame, 8);
        arg2 = load<U32>(6568180u, 0);
        if (!arg2) goto done4;
        if (load<U32>(frame, 28) != arg3) goto done3;
        value6 = value5;
        value7 = value4;
        if (arg2 != 68u) goto done2;
        goto done3;
    }
    store<U32>(arg4, 0, 4u);
    goto done2;
done4:;
    store<U32>(6568180u, 0, value12);
    if (load<U32>(frame, 28) == arg3) goto done2;
done3:;
    store<U32>(arg4, 0, 4u);
    value5 = value6;
    value4 = value7;
done2:;
    store<U64>(arg1, 0, value5);
    store<U64>(arg1, 8, value4);
    clientmem::popframe(frame, 32);
}

// 原函式 1708
F64 recordwriters1708(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F64 value5 = 0, value6 = 0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value4 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value5 = recordreaders667(arg1, (frame + 12u));
        arg1 = load<U32>(6568180u, 0);
        if (!arg1) goto done4;
        if (load<U32>(frame, 12) != arg2) goto done3;
        value6 = value5;
        if (arg1 != 68u) goto done2;
        goto done3;
    }
    store<U32>(arg3, 0, 4u);
    goto done2;
done4:;
    store<U32>(6568180u, 0, value4);
    if (load<U32>(frame, 12) == arg2) goto done2;
done3:;
    store<U32>(arg3, 0, 4u);
    value5 = value6;
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 1709
F32 recordwriters1709(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    U32 frame = 0, value7 = 0, word0;
    U32 framebase;
    U64 wide0, wide1;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value7 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        framebase = clientmem::pushframe(16);
        recordwriters1332(framebase, arg1, (frame + 12u), 0u);
        wide0 = load<U64>(framebase, 0);
        wide1 = load<U64>(framebase, 8);
        value3 = recordreaders2384(wide0, wide1);
        clientmem::popframe(framebase, 16);
        arg1 = load<U32>(6568180u, 0);
        if (!arg1) goto done4;
        if (load<U32>(frame, 12) != arg2) goto done3;
        value4 = value3;
        if (arg1 != 68u) goto done2;
        goto done3;
    }
    store<U32>(arg3, 0, 4u);
    goto done2;
done4:;
    store<U32>(6568180u, 0, value7);
    if (load<U32>(frame, 12) == arg2) goto done2;
done3:;
    store<U32>(arg3, 0, 4u);
    value3 = value4;
done2:;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 1710
U64 recordwriters1710(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0, wide0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value5 = load<U8>(arg1, 0);
        if (value5 != 45u) goto done5;
        ++arg1;
        word0 = arg1;
        if (word0 != arg2) goto done5;
        goto done4;
    done5:;
        value6 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value7 = values1324(arg1, (frame + 12u), arg4);
        arg1 = load<U32>(6568180u, 0);
        if (arg1) {
            if (load<U32>(frame, 12) != arg2) goto done4;
            if (arg1 != 68u) goto done6;
            store<U32>(arg3, 0, 4u);
            wide0 = 18446744073709551615ull;
            goto done2;
        }
        store<U32>(6568180u, 0, value6);
        if (load<U32>(frame, 12) == arg2) goto done6;
        goto done4;
    done6:;
        wide0 = U32(value5 == 45u) ? (0ull - value7) : value7;
        goto done2;
    done4:;
    }
    store<U32>(arg3, 0, 4u);
    wide0 = 0ull;
done2:;
    value7 = wide0;
    clientmem::popframe(frame, 16);
    return value7;
}

// 原函式 1711
U32 recordwriters1711(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value5 = load<U8>(arg1, 0);
        if (value5 != 45u) goto done6;
        ++arg1;
        word0 = arg1;
        if (word0 != arg2) goto done6;
        goto done5;
    done6:;
        value6 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value7 = values1324(arg1, (frame + 12u), arg4);
        arg1 = load<U32>(6568180u, 0);
        if (arg1) {
            if (load<U32>(frame, 12) != arg2) goto done5;
            if (arg1 == 68u) goto done7;
            if (value7 > 4294967295ull) goto done7;
            goto done3;
        }
        store<U32>(6568180u, 0, value6);
        if (!(load<U32>(frame, 12) == arg2)) {
            goto done5;
        }
        if (value7 < 4294967296ull) goto done3;
    done7:;
        store<U32>(arg3, 0, 4u);
        word0 = 4294967295u;
        goto done2;
    done5:;
    }
    store<U32>(arg3, 0, 4u);
    word0 = 0u;
    goto done2;
done3:;
    arg1 = U32(value7);
    word0 = U32(value5 == 45u) ? (0u - arg1) : arg1;
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1713
U32 recordwriters1713(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value5 = load<U8>(arg1, 0);
        if (value5 != 45u) goto done6;
        ++arg1;
        word0 = arg1;
        if (word0 != arg2) goto done6;
        goto done5;
    done6:;
        value6 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value7 = values1324(arg1, (frame + 12u), arg4);
        arg1 = load<U32>(6568180u, 0);
        if (arg1) {
            if (load<U32>(frame, 12) != arg2) goto done5;
            if (arg1 == 68u) goto done7;
            if (value7 > 65535ull) goto done7;
            goto done3;
        }
        store<U32>(6568180u, 0, value6);
        if (!(load<U32>(frame, 12) == arg2)) {
            goto done5;
        }
        if (value7 < 65536ull) goto done3;
    done7:;
        store<U32>(arg3, 0, 4u);
        word0 = 65535u;
        goto done2;
    done5:;
    }
    store<U32>(arg3, 0, 4u);
    word0 = 0u;
    goto done2;
done3:;
    arg1 = U32(value7);
    word0 = U32(value5 == 45u) ? (0u - arg1) : arg1;
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return (arg1 & 65535u);
}

// 原函式 1714
U64 recordwriters1714(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value5 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value6 = values1715(arg1, (frame + 12u), arg4);
        arg1 = load<U32>(6568180u, 0);
        if (arg1) {
            if (load<U32>(frame, 12) != arg2) goto done4;
            if (arg1 != 68u) goto done2;
            store<U32>(arg3, 0, 4u);
            value6 = U64(U32(S64(value6) > S64(0ull)) ? 9223372036854775807ull : 9223372036854775808ull);
            goto done2;
        }
        store<U32>(6568180u, 0, value5);
        if (load<U32>(frame, 12) == arg2) goto done2;
    done4:;
    }
    store<U32>(arg3, 0, 4u);
    value6 = 0ull;
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 1716
U32 recordwriters1716(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    if (arg1 != arg2) {
        value5 = load<U32>(6568180u, 0);
        store<U32>(6568180u, 0, 0u);
        word0 = owners505();
        value6 = values1715(arg1, (frame + 12u), arg4);
        arg1 = load<U32>(6568180u, 0);
        if (arg1) {
            if (load<U32>(frame, 12) != arg2) goto done5;
            if (arg1 != 68u) goto done6;
            store<U32>(arg3, 0, 4u);
            word0 = 2147483647u;
            if (S64(value6) > S64(0ull)) goto done2;
            goto done3;
        }
        store<U32>(6568180u, 0, value5);
        if (load<U32>(frame, 12) == arg2) goto done6;
        goto done5;
    done6:;
        if (S64(value6) <= S64(18446744071562067967ull)) {
            store<U32>(arg3, 0, 4u);
            goto done3;
        }
        if (S64(value6) >= S64(2147483648ull)) {
            store<U32>(arg3, 0, 4u);
            word0 = 2147483647u;
            goto done2;
        }
        word0 = U32(value6);
        goto done2;
    done5:;
    }
    store<U32>(arg3, 0, 4u);
    word0 = 0u;
    goto done2;
done3:;
    word0 = 2147483648u;
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1717
U32 recordwriters1717(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    value3 = arg1;
    value4 = S32((arg3 - arg2)) >> (2 & 31);
    if (value4 < 1073741808u) {
        if (value4 < 2u) {
            store<U8>(value3, 11, value4);
            goto done4;
        }
        word0 = value3;
        if (value4 >= 2u) {
            value5 = (value4 + 4u) & 4294967292u;
            word1 = value5;
            --value5;
            word1 = U32(value5 == 2u) ? word1 : value5;
            goto done6;
        }
        word1 = 1u;
    done6:;
        value6 = word1 + 1u;
        value5 = owners863(value6);
        store<U32>(word0, 0, value5);
        store<U32>(value3, 8, (value6 | 2147483648u));
        store<U32>(value3, 4, value4);
        value3 = value5;
    done4:;
    repeat7:;
        if (arg2 != arg3) {
            store<U32>(value3, 0, load<U32>(arg2, 0));
            value3 = value3 + 4u;
            arg2 = arg2 + 4u;
            goto repeat7;
        }
        store<U32>(value3, 0, 0u);
        goto done2;
    }
    actions630();
    __builtin_trap();
done2:;
    return arg1;
}

// 原函式 1725
void recordwriters1725(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = load<U32>(arg1, 0);
    if (!value2) goto done2;
    if (indirect1726(value2, arg2) != 4294967295u) goto done2;
    store<U32>(arg1, 0, 0u);
done2:;
}

// 原函式 1733
U32 recordwriters1733(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(16);
    arg2 = U32(S32((arg2 - arg1)) >> (2 & 31));
repeat2:;
    if (arg2) {
        store<U32>(frame, 12, arg1);
        value5 = arg2 >> 1;
        store<U32>(frame, 12, (load<U32>(frame, 12) + (value5 << 2)));
        value4 = load<U32>(frame, 12);
        word0 = value4;
        value4 = arg3 > load<U32>(value4, 0);
        arg1 = value4 ? (word0 + 4u) : arg1;
        arg2 = value4 ? (arg2 + (value5 ^ 4294967295u)) : value5;
        goto repeat2;
    }
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1734
void recordwriters1734(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word3;
    value5 = arg1 + arg2;
    value2 = load<U32>(arg1, 4);
    if ((value2 & 1u)) goto done3;
    if (!(value2 & 3u)) goto done2;
    value2 = load<U32>(arg1, 0);
    arg2 = value2 + arg2;
    arg1 = arg1 - value2;
    if (arg1 != load<U32>(6579140u, 0)) {
        if (value2 <= 255u) {
            value4 = load<U32>(arg1, 8);
            value2 = value2 >> 3;
            word0 = value4 == ((value2 << 3) + 6579160u);
            value3 = load<U32>(arg1, 12);
            if (value3 != value4) goto done4;
            word1 = load<U32>(6579120u, 0);
            store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value2))));
            goto done3;
        }
        value6 = load<U32>(arg1, 24);
        value2 = load<U32>(arg1, 12);
        if (arg1 != value2) {
            value3 = load<U32>(arg1, 8);
            word0 = value3 < load<U32>(6579136u, 0);
            store<U32>(value3, 12, value2);
            store<U32>(value2, 8, value3);
            goto done7;
        }
        value4 = arg1 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done9;
        value4 = arg1 + 16u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done9;
        value2 = 0u;
        goto done7;
    done9:;
    repeat10:;
        value7 = value4;
        value2 = value3;
        value4 = value2 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto repeat10;
        value4 = value2 + 16u;
        value3 = load<U32>(value2, 16);
        if (value3) goto repeat10;
        store<U32>(value7, 0, 0u);
    done7:;
        if (!value6) goto done3;
        value4 = load<U32>(arg1, 28);
        value3 = (value4 << 2) + 6579424u;
        if (load<U32>(value3, 0) == arg1) {
            store<U32>(value3, 0, value2);
            if (value2) goto done11;
            word1 = load<U32>(6579124u, 0);
            store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value4))));
            goto done3;
        }
        word3 = load<U32>(value6, 16) == arg1;
        store<U32>((value6 + (word3 ? 16u : 20u)), 0u, value2);
        if (!value2) goto done3;
    done11:;
        store<U32>(value2, 24, value6);
        value3 = load<U32>(arg1, 16);
        if (value3) {
            store<U32>(value2, 16, value3);
            store<U32>(value3, 24, value2);
        }
        value3 = load<U32>(arg1, 20);
        if (!value3) goto done3;
        store<U32>(value2, 20, value3);
        store<U32>(value3, 24, value2);
        goto done3;
    }
    value2 = load<U32>(value5, 4);
    if ((value2 & 3u) != 3u) goto done3;
    store<U32>(6579128u, 0, arg2);
    store<U32>(value5, 4, (value2 & 4294967294u));
    store<U32>(arg1, 4, (arg2 | 1u));
    store<U32>(value5, 0, arg2);
    return;
done4:;
    store<U32>(value4, 12, value3);
    store<U32>(value3, 8, value4);
done3:;
    value2 = load<U32>(value5, 4);
    if (!(value2 & 2u)) {
        if (load<U32>(6579144u, 0) == value5) {
            store<U32>(6579144u, 0, arg1);
            arg2 = load<U32>(6579132u, 0) + arg2;
            store<U32>(6579132u, 0, arg2);
            store<U32>(arg1, 4, (arg2 | 1u));
            if (arg1 != load<U32>(6579140u, 0)) goto done2;
            store<U32>(6579128u, 0, 0u);
            store<U32>(6579140u, 0, 0u);
            return;
        }
        if (load<U32>(6579140u, 0) == value5) {
            store<U32>(6579140u, 0, arg1);
            arg2 = load<U32>(6579128u, 0) + arg2;
            store<U32>(6579128u, 0, arg2);
            store<U32>(arg1, 4, (arg2 | 1u));
            store<U32>((arg1 + arg2), 0u, arg2);
            return;
        }
        arg2 = (value2 & 4294967288u) + arg2;
        if (value2 <= 255u) {
            value4 = load<U32>(value5, 8);
            value2 = value2 >> 3;
            word0 = value4 == ((value2 << 3) + 6579160u);
            value3 = load<U32>(value5, 12);
            if (value4 == value3) {
                word1 = load<U32>(6579120u, 0);
                store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value2))));
                goto done18;
            }
            store<U32>(value4, 12, value3);
            store<U32>(value3, 8, value4);
            goto done18;
        }
        value6 = load<U32>(value5, 24);
        value2 = load<U32>(value5, 12);
        if (value5 != value2) {
            value3 = load<U32>(value5, 8);
            word0 = value3 < load<U32>(6579136u, 0);
            store<U32>(value3, 12, value2);
            store<U32>(value2, 8, value3);
            goto done21;
        }
        value3 = value5 + 20u;
        value4 = load<U32>(value3, 0);
        if (value4) goto done23;
        value3 = value5 + 16u;
        value4 = load<U32>(value3, 0);
        if (value4) goto done23;
        value2 = 0u;
        goto done21;
    done23:;
    repeat24:;
        value7 = value3;
        value2 = value4;
        value3 = value2 + 20u;
        value4 = load<U32>(value3, 0);
        if (value4) goto repeat24;
        value3 = value2 + 16u;
        value4 = load<U32>(value2, 16);
        if (value4) goto repeat24;
        store<U32>(value7, 0, 0u);
    done21:;
        if (!value6) goto done18;
        value4 = load<U32>(value5, 28);
        value3 = (value4 << 2) + 6579424u;
        if (load<U32>(value3, 0) == value5) {
            store<U32>(value3, 0, value2);
            if (value2) goto done25;
            word1 = load<U32>(6579124u, 0);
            store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value4))));
            goto done18;
        }
        word3 = load<U32>(value6, 16) == value5;
        store<U32>((value6 + (word3 ? 16u : 20u)), 0u, value2);
        if (!value2) goto done18;
    done25:;
        store<U32>(value2, 24, value6);
        value3 = load<U32>(value5, 16);
        if (value3) {
            store<U32>(value2, 16, value3);
            store<U32>(value3, 24, value2);
        }
        value3 = load<U32>(value5, 20);
        if (!value3) goto done18;
        store<U32>(value2, 20, value3);
        store<U32>(value3, 24, value2);
    done18:;
        store<U32>(arg1, 4, (arg2 | 1u));
        store<U32>((arg1 + arg2), 0u, arg2);
        if (arg1 != load<U32>(6579140u, 0)) goto done14;
        store<U32>(6579128u, 0, arg2);
        return;
    }
    store<U32>(value5, 4, (value2 & 4294967294u));
    store<U32>(arg1, 4, (arg2 | 1u));
    store<U32>((arg1 + arg2), 0u, arg2);
done14:;
    if (arg2 <= 255u) {
        value2 = (arg2 & 4294967288u) + 6579160u;
        value3 = load<U32>(6579120u, 0);
        word0 = value3;
        arg2 = 1u << ((arg2 >> 3) & 31);
        if (!(word0 & arg2)) {
            store<U32>(6579120u, 0, (arg2 | value3));
            word0 = value2;
            goto done29;
        }
        word0 = load<U32>(value2, 8);
    done29:;
        arg2 = word0;
        store<U32>(value2, 8, arg1);
        store<U32>(arg2, 12, arg1);
        store<U32>(arg1, 12, value2);
        store<U32>(arg1, 8, arg2);
        return;
    }
    value4 = 31u;
    if (arg2 <= 16777215u) {
        value2 = arg2 >> 8;
        value4 = ((value2 + 1048320u) >> 16) & 8u;
        value3 = value2 << (value4 & 31);
        value2 = ((value3 + 520192u) >> 16) & 4u;
        word1 = value2;
        value3 = value3 << (value2 & 31);
        value2 = ((value3 + 245760u) >> 16) & 2u;
        value2 = (((word1 | value4) | value2) ^ 14u) + ((value3 << (value2 & 31)) >> 15);
        value4 = ((arg2 >> ((value2 + 7u) & 31)) & 1u) | (value2 << 1);
    }
    store<U32>(arg1, 28, value4);
    store<U64>(arg1, 16, 0ull);
    value7 = (value4 << 2) + 6579424u;
    value3 = load<U32>(6579124u, 0);
    word0 = value3;
    value2 = 1u << (value4 & 31);
    if (!(word0 & value2)) {
        store<U32>(6579124u, 0, (value2 | value3));
        store<U32>(value7, 0, arg1);
        store<U32>(arg1, 24, value7);
        goto done33;
    }
    value4 = U32(arg2 << (U32(U32(value4 == 31u) ? 0u : (25u - (value4 >> 1))) & 31));
    value2 = load<U32>(value7, 0);
    do {
        value3 = value2;
        if ((load<U32>(value3, 4) & 4294967288u) == arg2) goto done32;
        value2 = value4 >> 29;
        value4 = value4 << 1;
        value7 = value3 + (value2 & 4u);
        value2 = load<U32>((value7 + 16u), 0u);
    } while (value2);
    store<U32>(value7, 16, arg1);
    store<U32>(arg1, 24, value3);
done33:;
    store<U32>(arg1, 12, arg1);
    store<U32>(arg1, 8, arg1);
    return;
done32:;
    arg2 = load<U32>(value3, 8);
    store<U32>(arg2, 12, arg1);
    store<U32>(value3, 8, arg1);
    store<U32>(arg1, 24, 0u);
    store<U32>(arg1, 12, value3);
    store<U32>(arg1, 8, arg2);
done2:;
}

// 原函式 1736
void recordwriters1736(U32 arg1, U32 arg2, U64 arg3) {
    if (!arg1) goto done2;
    switch ((arg2 + 2u)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done4;
        case 3: goto done4;
        case 4: goto done2;
        case 5: goto done3;
        default: goto done2;
    }
done6:;
    store<U8>(arg1, 0, arg3);
    return;
done5:;
    store<U16>(arg1, 0, arg3);
    return;
done4:;
    store<U32>(arg1, 0, arg3);
    return;
done3:;
    store<U64>(arg1, 0, arg3);
done2:;
}

// 原函式 1739
U32 recordwriters1739(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    value2 = load<U32>(input, 0);
repeat2:;
    value3 = load<S8>(value2, 0);
    if ((value3 - 48u) < 10u) {
        ++value2;
        store<U32>(input, 0, value2);
        if (value1 <= 214748364u) {
            value3 = value3 - 48u;
            value1 = value1 * 10u;
            word0 = U32(S32(value3) > S32((value1 ^ 2147483647u))) ? 4294967295u : (value3 + value1);
            goto done4;
        }
        word0 = 4294967295u;
    done4:;
        value1 = word0;
        goto repeat2;
    }
    return value1;
}

// 原函式 1742
F64 recordwriters1742(F64 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    U64 value3 = 0;
    F64 decimal0, decimal1;
    value3 = __builtin_bit_cast(U64, arg1);
    value2 = (U32((value3 >> (52ull & 63)))) & 2047u;
    if (value2 != 2047u) {
        if (!value2) {
            word0 = arg2;
            if (arg1 == 0.0) {
                word1 = 0u;
                goto done4;
            }
            decimal1 = arg1 * 1.8446744073709552e+19;
            arg1 = recordwriters1742(decimal1, arg2);
            word1 = load<U32>(arg2, 0) + 4294967232u;
        done4:;
            store<U32>(word0, 0, word1);
            return arg1;
        }
        store<U32>(arg2, 0, (value2 - 1022u));
        decimal0 = __builtin_bit_cast(F64, ((value3 & 9227875636482146303ull) | 4602678819172646912ull));
        goto done2;
    }
    decimal0 = arg1;
done2:;
    return decimal0;
}

// 原函式 1743
U32 recordwriters1743(F64 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, decimal1;
    U32 value6 = 0, frame = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 word1;
    U64 value11 = 0;
    frame = clientmem::pushframe(48);
    value11 = __builtin_bit_cast(U64, arg1);
    value6 = U32((value11 >> (32ull & 63)));
    value8 = value6 & 2147483647u;
    if (value8 <= 1074752122u) {
        if ((value6 & 1048575u) == 598523u) goto done4;
        if (value8 <= 1073928572u) {
            if (S64(value11) >= S64(0ull)) {
                arg1 = arg1 + -1.5707963267341256;
                value2 = arg1 + (-6.077100506506192e-11);
                store<F64>(arg2, 0, value2);
                store<F64>(arg2, 8, ((arg1 - value2) + (-6.077100506506192e-11)));
                value6 = 1u;
                goto done2;
            }
            arg1 = arg1 + 1.5707963267341256;
            value2 = arg1 + 6.077100506506192e-11;
            store<F64>(arg2, 0, value2);
            store<F64>(arg2, 8, ((arg1 - value2) + 6.077100506506192e-11));
            value6 = 4294967295u;
            goto done2;
        }
        if (S64(value11) >= S64(0ull)) {
            arg1 = arg1 + -3.1415926534682512;
            value2 = arg1 + (-1.2154201013012384e-10);
            store<F64>(arg2, 0, value2);
            store<F64>(arg2, 8, ((arg1 - value2) + (-1.2154201013012384e-10)));
            value6 = 2u;
            goto done2;
        }
        arg1 = arg1 + 3.1415926534682512;
        value2 = arg1 + 1.2154201013012384e-10;
        store<F64>(arg2, 0, value2);
        store<F64>(arg2, 8, ((arg1 - value2) + 1.2154201013012384e-10));
        value6 = 4294967294u;
        goto done2;
    }
    if (value8 <= 1075594811u) {
        if (value8 <= 1075183036u) {
            if (value8 == 1074977148u) goto done4;
            if (S64(value11) >= S64(0ull)) {
                arg1 = arg1 + -4.712388980202377;
                value2 = arg1 + (-1.8231301519518578e-10);
                store<F64>(arg2, 0, value2);
                store<F64>(arg2, 8, ((arg1 - value2) + (-1.8231301519518578e-10)));
                value6 = 3u;
                goto done2;
            }
            arg1 = arg1 + 4.712388980202377;
            value2 = arg1 + 1.8231301519518578e-10;
            store<F64>(arg2, 0, value2);
            store<F64>(arg2, 8, ((arg1 - value2) + 1.8231301519518578e-10));
            value6 = 4294967293u;
            goto done2;
        }
        if (value8 == 1075388923u) goto done4;
        if (S64(value11) >= S64(0ull)) {
            arg1 = arg1 + -6.2831853069365025;
            value2 = arg1 + (-2.430840202602477e-10);
            store<F64>(arg2, 0, value2);
            store<F64>(arg2, 8, ((arg1 - value2) + (-2.430840202602477e-10)));
            value6 = 4u;
            goto done2;
        }
        arg1 = arg1 + 6.2831853069365025;
        value2 = arg1 + 2.430840202602477e-10;
        store<F64>(arg2, 0, value2);
        store<F64>(arg2, 8, ((arg1 - value2) + 2.430840202602477e-10));
        value6 = 4294967292u;
        goto done2;
    }
    if (!(value8 > 1094263290u)) {
    done4:;
        decimal1 = (arg1 * 0.6366197723675814) + 6755399441055744.0;
        value3 = decimal1 + (-6755399441055744.0);
        value2 = arg1 + (value3 * -1.5707963267341256);
        value4 = value3 * 6.077100506506192e-11;
        value5 = value2 - value4;
        value9 = U32(value5 < -0.7853981633974483);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done13;
        }
        word0 = 2147483648u;
    done13:;
        value6 = word0;
        if (value9) {
            --value6;
            value3 = value3 + -1.0;
            value4 = value3 * 6.077100506506192e-11;
            value2 = arg1 + (value3 * -1.5707963267341256);
            goto done15;
        }
        if (!U32(value5 > 0.7853981633974483)) goto done15;
        ++value6;
        value3 = value3 + 1.0;
        value4 = value3 * 6.077100506506192e-11;
        value2 = arg1 + (value3 * -1.5707963267341256);
    done15:;
        arg1 = value2 - value4;
        store<F64>(arg2, 0, arg1);
        value9 = value8 >> 20;
        word0 = S32((value9 - ((U32((U64(__builtin_bit_cast(U64, arg1)) >> (52ull & 63)))) & 2047u))) < 17;
        if (word0) goto done17;
        arg1 = value3 * 6.077100506303966e-11;
        value5 = value2 - arg1;
        value4 = (value3 * 2.0222662487959506e-21) - ((value2 - value5) - arg1);
        arg1 = value5 - value4;
        store<F64>(arg2, 0, arg1);
        word0 = S32((value9 - ((U32((U64(__builtin_bit_cast(U64, arg1)) >> (52ull & 63)))) & 2047u))) < 50;
        if (!(!word0)) {
            value2 = value5;
            goto done17;
        }
        arg1 = value3 * 2.0222662487111665e-21;
        value2 = value5 - arg1;
        value4 = (value3 * 8.4784276603689e-32) - ((value5 - value2) - arg1);
        arg1 = value2 - value4;
        store<F64>(arg2, 0, arg1);
    done17:;
        store<F64>(arg2, 8, ((value2 - arg1) - value4));
        goto done2;
    }
    if (value8 >= 2146435072u) {
        arg1 = arg1 - arg1;
        store<F64>(arg2, 0, arg1);
        store<F64>(arg2, 8, arg1);
        value6 = 0u;
        goto done2;
    }
    arg1 = __builtin_bit_cast(F64, ((value11 & 4503599627370495ull) | 4710765210229538816ull));
    value6 = 0u;
    value9 = 1u;
    do {
        word0 = (frame + 16u) + (value6 << 3);
        if (__builtin_fabs(arg1) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(arg1);
            goto done21;
        }
        word1 = 2147483648u;
    done21:;
        value2 = F64(S32(word1));
        store<F64>(word0, 0, value2);
        arg1 = (arg1 - value2) * 16777216.0;
        value6 = 1u;
        value10 = value9;
        value9 = 0u;
    } while (value10);
    store<F64>(frame, 32, arg1);
    value6 = 2u;
    do {
        value9 = value6;
        value6 = value9 - 1u;
    } while ((load<F64>(((frame + 16u) + (value9 << 3)), 0u)) == 0.0);
    value6 = recordwriters1744((frame + 16u), frame, ((value8 >> 20) - 1046u), (value9 + 1u), 1u);
    arg1 = load<F64>(frame, 0);
    if (S64(value11) < S64(0ull)) {
        store<F64>(arg2, 0, (-arg1));
        store<F64>(arg2, 8, (-load<F64>(frame, 8)));
        value6 = 0u - value6;
        goto done2;
    }
    store<F64>(arg2, 0, arg1);
    store<F64>(arg2, 8, load<F64>(frame, 8));
done2:;
    clientmem::popframe(frame, 48);
    return value6;
}

// 原函式 1744
U32 recordwriters1744(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F64 value5 = 0, value6 = 0, value7 = 0, decimal1, decimal0;
    U32 value8 = 0, frame = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(560);
    value8 = sdiv<S32>((arg3 - 3u), 24u);
    value18 = U32(S32(value8) > 0) ? value8 : 0u;
    value12 = arg3 + (value18 * 4294967272u);
    value15 = load<U32>(((arg5 << 2) + 4593744u), 0u);
    word0 = value15;
    value11 = arg4 - 1u;
    if (S32((word0 + value11)) >= 0) {
        value8 = arg4 + value15;
        arg3 = value18 - value11;
        do {
            word0 = (frame + 320u) + (value10 << 3);
            if (S32(arg3) < 0) {
                decimal1 = 0.0;
                goto done4;
            }
            decimal1 = F64(S32((load<U32>(((arg3 << 2) + 4593760u), 0u))));
        done4:;
            store<F64>(word0, 0, decimal1);
            ++arg3;
            ++value10;
            word0 = value10;
        } while (word0 != value8);
    }
    value16 = value12 - 24u;
    value8 = 0u;
    value17 = U32(U32(S32(value15) > 0) ? value15 : 0u);
    value10 = U32(S32(arg4) <= 0);
    do {
        if (value10) {
            value5 = 0.0;
            goto done6;
        }
        value14 = value8 + value11;
        arg3 = 0u;
        value5 = 0.0;
        do {
            decimal0 = load<F64>((arg1 + (arg3 << 3)), 0u);
            value5 = (decimal0 * (load<F64>(((frame + 320u) + ((value14 - arg3) << 3)), 0u))) + value5;
            ++arg3;
            word0 = arg3;
        } while (word0 != arg4);
    done6:;
        store<F64>((frame + (value8 << 3)), 0u, value5);
        arg3 = U32(value8 == value17);
        ++value8;
    } while (!arg3);
    value21 = 47u - value12;
    value19 = 48u - value12;
    value22 = value12 - 25u;
    value8 = value15;
repeat10:;
    value5 = load<F64>((frame + (value8 << 3)), 0u);
    arg3 = 0u;
    value10 = value8;
    value13 = S32(value8) <= 0;
    if (!value13) {
        do {
            word0 = (frame + 480u) + (arg3 << 2);
            value6 = value5 * 5.960464477539063e-08;
            if (__builtin_fabs(value6) < 2147483648.0) {
                word1 = __builtin_wasm_trunc_s_i32_f64(value6);
                goto done14;
            }
            word1 = 2147483648u;
        done14:;
            value6 = F64(S32(word1));
            value5 = (value6 * -16777216.0) + value5;
            if (__builtin_fabs(value5) < 2147483648.0) {
                word1 = __builtin_wasm_trunc_s_i32_f64(value5);
                goto done13;
            }
            word1 = 2147483648u;
        done13:;
            store<U32>(word0, 0, word1);
            --value10;
            value5 = (load<F64>((frame + (value10 << 3)), 0u)) + value6;
            ++arg3;
            word0 = arg3;
        } while (word0 != value8);
    }
    value5 = values799(value5, value16);
    value5 = value5 + ((__builtin_floor((value5 * 0.125))) * -8.0);
    if (__builtin_fabs(value5) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value5);
        goto done17;
    }
    word0 = 2147483648u;
done17:;
    value14 = word0;
    value5 = value5 - F64(S32(value14));
    value23 = S32(value16) <= 0;
    if (!value23) {
        arg3 = (value8 << 2) + frame;
        word0 = arg3;
        arg3 = load<U32>(arg3, 476);
        word1 = arg3;
        arg3 = S32(arg3) >> (S32(value19) & 31);
        value10 = word1 - (arg3 << (value19 & 31));
        store<U32>(word0, 476, value10);
        value14 = arg3 + value14;
        word0 = S32(value10) >> (S32(value21) & 31);
        goto done22;
    }
    if (!value16) {
        word0 = S32((load<U32>(((value8 << 2) + frame), 476u))) >> (23 & 31);
    done22:;
        value11 = word0;
        if (S32(word0) <= 0) goto done19;
        goto done20;
    }
    value11 = 2u;
    if (value5 >= 0.5) goto done20;
    value11 = 0u;
    goto done19;
done20:;
    arg3 = 0u;
    value10 = 0u;
    if (!value13) {
        do {
            value24 = (frame + 480u) + (arg3 << 2);
            value20 = load<U32>(value24, 0);
            value13 = 16777215u;
            if (value10) goto done27;
            value13 = 16777216u;
            if (value20) goto done27;
            word0 = 0u;
            goto done26;
        done27:;
            store<U32>(value24, 0, (value13 - value20));
            word0 = 1u;
        done26:;
            value10 = word0;
            ++arg3;
            word0 = arg3;
        } while (word0 != value8);
    }
    if (value23) goto done28;
    arg3 = 8388607u;
    switch (value22) {
        case 0: goto done29;
        case 1: goto done30;
        default: goto done28;
    }
done30:;
    arg3 = 4194303u;
done29:;
    value13 = (value8 << 2) + frame;
    store<U32>(value13, 476, (load<U32>(value13, 476) & arg3));
done28:;
    ++value14;
    if (value11 != 2u) goto done19;
    value5 = 1.0 - value5;
    value11 = 2u;
    if (!value10) goto done19;
    value5 = value5 - values799(1.0, value16);
done19:;
    if (value5 == 0.0) {
        arg3 = 1u;
        value13 = 0u;
        value10 = value8;
        if (S32(value8) <= S32(value15)) goto done32;
        do {
            --value10;
            value13 = (load<U32>(((frame + 480u) + (value10 << 2)), 0u)) | value13;
        } while (S32(value10) > S32(value15));
        if (!value13) goto done32;
        value12 = value16;
        do {
            value12 = value12 - 24u;
            --value8;
            word1 = value8;
        } while (!(load<U32>(((frame + 480u) + (word1 << 2)), 0u)));
        goto done9;
    done32:;
        do {
            value10 = arg3;
            arg3 = value10 + 1u;
        } while (!(load<U32>(((frame + 480u) + ((value15 - value10) << 2)), 0u)));
        value10 = value8 + value10;
        do {
            value11 = arg4 + value8;
            word0 = (frame + 320u) + (value11 << 3);
            ++value8;
            store<F64>(word0, 0, (F64(S32((load<U32>((((value8 + value18) << 2) + 4593760u), 0u))))));
            arg3 = 0u;
            value5 = 0.0;
            if (S32(arg4) > 0) {
                do {
                    decimal0 = load<F64>((arg1 + (arg3 << 3)), 0u);
                    value5 = (decimal0 * (load<F64>(((frame + 320u) + ((value11 - arg3) << 3)), 0u))) + value5;
                    ++arg3;
                    word0 = arg3;
                } while (word0 != arg4);
            }
            store<F64>((frame + (value8 << 3)), 0u, value5);
        } while (S32(value8) < S32(value10));
        value8 = value10;
        goto repeat10;
    }
    value5 = values799(value5, (24u - value12));
    if (value5 >= 16777216.0) {
        word0 = (frame + 480u) + (value8 << 2);
        value6 = value5 * 5.960464477539063e-08;
        if (__builtin_fabs(value6) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(value6);
            goto done42;
        }
        word1 = 2147483648u;
    done42:;
        arg3 = word1;
        value5 = (F64(S32(word1)) * -16777216.0) + value5;
        if (__builtin_fabs(value5) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(value5);
            goto done41;
        }
        word1 = 2147483648u;
    done41:;
        store<U32>(word0, 0, word1);
        ++value8;
        goto done39;
    }
    if (__builtin_fabs(value5) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value5);
        goto done45;
    }
    word0 = 2147483648u;
done45:;
    arg3 = word0;
    value12 = value16;
done39:;
    store<U32>(((frame + 480u) + (value8 << 2)), 0u, arg3);
done9:;
    value5 = values799(1.0, value12);
    if (S32(value8) >= 0) {
        arg4 = value8;
        do {
            arg1 = arg4;
            word0 = frame + (arg1 << 3);
            store<F64>(word0, 0, (value5 * (F64(S32((load<U32>(((frame + 480u) + (arg1 << 2)), 0u)))))));
            arg4 = arg1 - 1u;
            value5 = value5 * 5.960464477539063e-08;
        } while (arg1);
        arg1 = 0u;
        value10 = value8;
        do {
            arg4 = U32(U32(arg1 > value17) ? value17 : arg1);
            arg3 = 0u;
            value5 = 0.0;
            do {
                decimal0 = load<F64>(((arg3 << 3) + 4596528u), 0u);
                value5 = (decimal0 * (load<F64>((frame + ((arg3 + value10) << 3)), 0u))) + value5;
                value12 = U32(arg3 != arg4);
                ++arg3;
            } while (value12);
            store<F64>(((frame + 160u) + ((value8 - value10) << 3)), 0u, value5);
            --value10;
            arg3 = U32(arg1 != value8);
            ++arg1;
        } while (arg3);
    }
    switch (arg5) {
        case 0: goto done54;
        case 1: goto done53;
        case 2: goto done53;
        case 3: goto done55;
        default: goto done51;
    }
done55:;
    value6 = 0.0;
    if (S32(value8) <= 0) goto done56;
    arg4 = (frame + 160u) + (value8 << 3);
    value5 = load<F64>(arg4, 0);
    arg3 = value8;
    do {
        arg5 = frame + 160u;
        word0 = arg5;
        decimal1 = value5;
        arg1 = arg3 - 1u;
        arg5 = arg5 + (arg1 << 3);
        value7 = load<F64>(arg5, 0);
        value5 = value7 + value5;
        store<F64>((word0 + (arg3 << 3)), 0u, (decimal1 + (value7 - value5)));
        store<F64>(arg5, 0, value5);
        arg5 = U32(arg3 > 1u);
        arg3 = arg1;
    } while (arg5);
    if (S32(value8) < 2) goto done56;
    value5 = load<F64>(arg4, 0);
    arg3 = value8;
    do {
        arg4 = frame + 160u;
        word0 = arg4;
        decimal1 = value5;
        arg1 = arg3 - 1u;
        arg4 = arg4 + (arg1 << 3);
        value6 = load<F64>(arg4, 0);
        value5 = value6 + value5;
        store<F64>((word0 + (arg3 << 3)), 0u, (decimal1 + (value6 - value5)));
        store<F64>(arg4, 0, value5);
        arg4 = U32(arg3 > 2u);
        arg3 = arg1;
    } while (arg4);
    value6 = 0.0;
    do {
        value6 = value6 + (load<F64>(((frame + 160u) + (value8 << 3)), 0u));
        arg1 = U32(S32(value8) > 2);
        --value8;
    } while (arg1);
done56:;
    value5 = load<F64>(frame, 160);
    if (!value11) {
        store<F64>(arg2, 0, value5);
        value5 = load<F64>(frame, 168);
        store<F64>(arg2, 16, value6);
        store<F64>(arg2, 8, value5);
        goto done51;
    done54:;
        value5 = 0.0;
        if (S32(value8) >= 0) {
            do {
                arg1 = value8;
                value8 = arg1 - 1u;
                value5 = value5 + (load<F64>(((frame + 160u) + (arg1 << 3)), 0u));
            } while (arg1);
        }
        store<F64>(arg2, 0, (value11 ? (-value5) : value5));
        goto done51;
    done53:;
        value5 = 0.0;
        if (S32(value8) >= 0) {
            arg4 = value8;
            do {
                arg1 = arg4;
                arg4 = arg1 - 1u;
                value5 = value5 + (load<F64>(((frame + 160u) + (arg1 << 3)), 0u));
            } while (arg1);
        }
        store<F64>(arg2, 0, (value11 ? (-value5) : value5));
        value5 = load<F64>(frame, 160) - value5;
        arg3 = 1u;
        if (S32(value8) > 0) {
            do {
                value5 = value5 + (load<F64>(((frame + 160u) + (arg3 << 3)), 0u));
                arg1 = U32(arg3 != value8);
                ++arg3;
            } while (arg1);
        }
        store<F64>(arg2, 8, (value11 ? (-value5) : value5));
        goto done51;
    }
    store<F64>(arg2, 0, (-value5));
    value5 = load<F64>(frame, 168);
    store<F64>(arg2, 16, (-value6));
    store<F64>(arg2, 8, (-value5));
done51:;
    clientmem::popframe(frame, 560);
    return (value14 & 7u);
}

// 原函式 1746
U64 recordwriters1746(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U64 value6 = 0;
    value2 = load<U32>(arg1, 4);
    if (value2 != load<U32>(arg1, 104)) {
        store<U32>(arg1, 4, (value2 + 1u));
        word0 = load<U8>(value2, 0);
        goto done9;
    }
    word0 = indirect498(arg1);
done9:;
    value2 = word0;
    switch ((word0 - 43u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done8;
        default: goto done7;
    }
done8:;
    value5 = U32(value2 == 45u);
    value3 = load<U32>(arg1, 4);
    if (value3 != load<U32>(arg1, 104)) {
        store<U32>(arg1, 4, (value3 + 1u));
        word0 = load<U8>(value3, 0);
        goto done11;
    }
    word0 = indirect498(arg1);
done11:;
    value3 = word0;
    value4 = word0 - 58u;
    if (!arg2) goto done6;
    if (value4 > 4294967285u) goto done6;
    if (!(S64(load<U64>(arg1, 112)) >= S64(0ull))) {
        goto done2;
    done7:;
        value4 = value2 - 58u;
        value3 = value2;
    done6:;
        if (value4 < 4294967286u) goto done4;
        value4 = value3 - 48u;
        if (value4 < 10u) {
            value2 = 0u;
            do {
                arg2 = value3 + (value2 * 10u);
                value2 = load<U32>(arg1, 4);
                if (value2 != load<U32>(arg1, 104)) {
                    store<U32>(arg1, 4, (value2 + 1u));
                    word0 = load<U8>(value2, 0);
                    goto done15;
                }
                word0 = indirect498(arg1);
            done15:;
                value3 = word0;
                value4 = word0 - 48u;
                word0 = value4;
                value2 = arg2 - 48u;
                word1 = value2;
            } while (U32(word0 <= 9u) & U32(S32(word1) < 214748364));
            value6 = U64(S32(value2));
        }
        if (value4 >= 10u) goto done17;
        do {
            value6 = (U64(value3) + (value6 * 10ull)) - 48ull;
            arg2 = load<U32>(arg1, 4);
            if (arg2 != load<U32>(arg1, 104)) {
                store<U32>(arg1, 4, (arg2 + 1u));
                word0 = load<U8>(arg2, 0);
                goto done19;
            }
            word0 = indirect498(arg1);
        done19:;
            value3 = word0;
            value4 = word0 - 48u;
            if (value4 > 9u) goto done17;
        } while (S64(value6) < S64(92233720368547758ull));
    done17:;
        if (value4 < 10u) {
            do {
                arg2 = load<U32>(arg1, 4);
                if (arg2 != load<U32>(arg1, 104)) {
                    store<U32>(arg1, 4, (arg2 + 1u));
                    word0 = load<U8>(arg2, 0);
                    goto done23;
                }
                word0 = indirect498(arg1);
            done23:;
            } while ((word0 - 48u) < 10u);
        }
        if (S64(load<U64>(arg1, 112)) >= S64(0ull)) {
            store<U32>(arg1, 4, (load<U32>(arg1, 4) - 1u));
        }
        return (value5 ? (0ull - value6) : value6);
    }
    store<U32>(arg1, 4, (load<U32>(arg1, 4) - 1u));
    goto done3;
done4:;
    if (S64(load<U64>(arg1, 112)) < S64(0ull)) goto done2;
done3:;
    store<U32>(arg1, 4, (load<U32>(arg1, 4) - 1u));
done2:;
    return 9223372036854775808ull;
}

// 原函式 1747
void recordwriters1747(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 scratch4 = 0, scratch5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 frame = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, word0;
    U32 word1, word2, word3;
    U64 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    U64 value27 = 0, wide0, wide1, wide2, wide3, wide4;
    U64 wide5;
    F64 value28 = 0;
    F32 real0;
    frame = clientmem::pushframe(48);
    if (!(arg3 <= 2u)) goto branch3;
    arg3 = arg3 << 2;
    value18 = load<U32>((arg3 + 4593724u), 0u);
    value12 = load<U32>((arg3 + 4593712u), 0u);
    do {
        arg3 = load<U32>(arg2, 4);
        word0 = arg3;
        if (word0 != load<U32>(arg2, 104)) {
            store<U32>(arg2, 4, (arg3 + 1u));
            word0 = load<U8>(arg3, 0);
            goto done5;
        }
        word0 = indirect498(arg2);
    done5:;
        arg3 = word0;
    } while (U32(word0 == 32u) | U32((arg3 - 9u) < 5u));
    value8 = 1u;
    switch ((arg3 - 43u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done8;
        default: goto done7;
    }
done8:;
    value8 = U32(U32(arg3 == 45u) ? 4294967295u : 1u);
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg3 + 1u));
        arg3 = U32(load<U8>(arg3, 0));
        goto done7;
    }
    arg3 = indirect498(arg2);
done7:;
    do {
        if (!(U32(load<S8>((value6 + 363554u), 0u)) == (arg3 | 32u))) goto branch13;
        if (value6 > 6u) goto done14;
        arg3 = load<U32>(arg2, 4);
        word0 = arg3;
        if (word0 != load<U32>(arg2, 104)) {
            store<U32>(arg2, 4, (arg3 + 1u));
            arg3 = U32(load<U8>(arg3, 0));
            goto done14;
        }
        arg3 = indirect498(arg2);
    done14:;
        ++value6;
        word0 = value6;
    } while (word0 != 8u);
    goto done11;
branch13:;
    if (value6 != 3u) {
        if (value6 == 8u) goto done11;
        if (!arg4) goto done10;
        if (value6 < 4u) goto done10;
        if (value6 == 8u) goto done11;
    }
    value21 = load<U64>(arg2, 112);
    wide0 = value21;
    if (S64(wide0) >= S64(0ull)) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
    }
    if (!arg4) goto done11;
    if (value6 < 4u) goto done11;
    arg3 = U32(S64(value21) < S64(0ull));
    do {
        if (!arg3) {
            store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
        }
        --value6;
        word0 = value6;
    } while (word0 > 3u);
done11:;
    value21 = 0ull;
    arg4 = clientmem::pushframe(16);
    real0 = F32(S32(value8)) * __builtin_inff();
    arg3 = __builtin_bit_cast(U32, real0);
    arg2 = arg3 & 2147483647u;
    if ((arg2 - 8388608u) <= 2130706431u) {
        wide0 = (U64(arg2) << (25ull & 63)) + 4575657221408423936ull;
        goto done20;
    }
    wide0 = (U64(arg3) << (25ull & 63)) | 9223090561878065152ull;
    if (arg2 >= 2139095040u) goto done20;
    wide0 = 0ull;
    if (!arg2) goto done20;
    wide1 = U64(arg2);
    arg2 = __builtin_clzg(arg2, 32);
    recordwriters613(arg4, wide1, 0ull, (arg2 + 81u));
    value21 = load<U64>(arg4, 0);
    wide0 = (load<U64>(arg4, 8) ^ 281474976710656ull) | ((U64((16265u - arg2))) << (48ull & 63));
done20:;
    value22 = wide0;
    store<U64>(frame, 0, value21);
    store<U64>(frame, 8, (value22 | ((U64((arg3 & 2147483648u))) << (32ull & 63))));
    clientmem::popframe(arg4, 16);
    value21 = load<U64>(frame, 8);
    value22 = load<U64>(frame, 0);
    goto done2;
done10:;
    if (value6) goto done24;
    value6 = 0u;
    do {
        if (U32(load<S8>((value6 + 384352u), 0u)) != (arg3 | 32u)) goto done24;
        if (value6 > 1u) goto done26;
        arg3 = load<U32>(arg2, 4);
        word0 = arg3;
        if (word0 != load<U32>(arg2, 104)) {
            store<U32>(arg2, 4, (arg3 + 1u));
            arg3 = U32(load<U8>(arg3, 0));
            goto done26;
        }
        arg3 = indirect498(arg2);
    done26:;
        ++value6;
        word0 = value6;
    } while (word0 != 3u);
    goto done23;
done24:;
    switch (value6) {
        case 0: goto done29;
        case 1: goto done28;
        case 2: goto done28;
        case 3: goto done23;
        default: goto done28;
    }
done29:;
    if (arg3 != 48u) goto done30;
    value10 = load<U32>(arg2, 4);
    if (value10 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (value10 + 1u));
        word0 = load<U8>(value10, 0);
        goto done31;
    }
    word0 = indirect498(arg2);
done31:;
    if (!((word0 & 4294967263u) == 88u)) goto branch33;
    value10 = value12;
    value12 = arg4;
    arg3 = 0u;
    scratch5 = clientmem::pushframe(432);
    arg4 = load<U32>(arg2, 4);
    if (arg4 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg4 + 1u));
        arg3 = U32(load<U8>(arg4, 0));
        goto done35;
    }
    word0 = 0u;
    goto done34;
done35:;
    word0 = 1u;
done34:;
    arg4 = word0;
repeat37:;
    if (!arg4) {
        word0 = indirect498(arg2);
        goto done45;
    }
    if (arg3 != 48u) {
        value22 = 4611404543450677248ull;
        if (arg3 == 46u) goto done43;
        wide0 = 0ull;
        goto done42;
    }
    arg4 = load<U32>(arg2, 4);
    if (!(arg4 == load<U32>(arg2, 104))) {
        value9 = 1u;
        store<U32>(arg2, 4, (arg4 + 1u));
        word0 = load<U8>(arg4, 0);
    done45:;
        arg3 = word0;
        arg4 = 1u;
        goto repeat37;
    }
    value9 = 1u;
    goto done39;
done43:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg3 + 1u));
        word0 = load<U8>(arg3, 0);
        goto done48;
    }
    word0 = indirect498(arg2);
done48:;
    arg3 = word0;
    if (!(word0 == 48u)) {
        value14 = 1u;
        wide0 = 0ull;
    done42:;
        value25 = wide0;
        goto done40;
    }
    do {
        value24 = value24 - 1ull;
        value14 = 1u;
        arg3 = load<U32>(arg2, 4);
        word0 = arg3;
        if (word0 != load<U32>(arg2, 104)) {
            store<U32>(arg2, 4, (arg3 + 1u));
            word0 = load<U8>(arg3, 0);
            goto done51;
        }
        word0 = indirect498(arg2);
    done51:;
        arg3 = word0;
    } while (word0 == 48u);
    value9 = 1u;
done40:;
repeat53:;
    value7 = arg3 | 32u;
    value17 = arg3 - 48u;
    if (value17 < 10u) goto done55;
    if ((value7 - 97u) < 6u) goto done56;
    if (arg3 == 46u) goto done56;
    arg4 = arg3;
    goto done38;
done56:;
    arg4 = 46u;
    if (arg3 != 46u) goto done55;
    if (value14) goto done38;
    value14 = 1u;
    value24 = value21;
    goto done54;
done55:;
    arg3 = U32(U32(S32(arg3) > 57) ? (value7 - 87u) : value17);
    if (S64(value21) <= S64(7ull)) {
        value15 = arg3 + (value15 << 4);
        goto done57;
    }
    if (value21 <= 28ull) {
        recordwriters668((scratch5 + 48u), arg3);
        recordwriters520((scratch5 + 32u), value26, value22, 0ull, 4610278643543834624ull);
        wide1 = load<U64>(scratch5, 48);
        wide2 = load<U64>(scratch5, 56);
        value26 = load<U64>(scratch5, 32);
        value22 = load<U64>(scratch5, 40);
        recordwriters520((scratch5 + 16u), wide1, wide2, value26, value22);
        wide1 = load<U64>(scratch5, 16);
        recordwriters652(scratch5, wide1, load<U64>(scratch5, 24), value23, value25);
        value25 = load<U64>(scratch5, 8);
        value23 = load<U64>(scratch5, 0);
        goto done57;
    }
    if (!arg3) goto done57;
    if (value11) goto done57;
    recordwriters520((scratch5 + 80u), value26, value22, 0ull, 4611123068473966592ull);
    wide1 = load<U64>(scratch5, 80);
    recordwriters652((scratch5 + 64u), wide1, load<U64>(scratch5, 88), value23, value25);
    value25 = load<U64>(scratch5, 72);
    value11 = 1u;
    value23 = load<U64>(scratch5, 64);
done57:;
    value21 = value21 + 1ull;
    value9 = 1u;
done54:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg3 + 1u));
        word0 = load<U8>(arg3, 0);
        goto done60;
    }
    word0 = indirect498(arg2);
done60:;
    arg3 = word0;
    goto repeat53;
done39:;
    arg4 = 0u;
    goto repeat37;
done38:;
    if (!value9) {
        if (S64(load<U64>(arg2, 112)) >= S64(0ull)) {
            arg3 = load<U32>(arg2, 4);
            store<U32>(arg2, 4, (arg3 - 1u));
            if (!value12) goto done64;
            store<U32>(arg2, 4, (arg3 - 2u));
            if (!value14) goto done63;
            store<U32>(arg2, 4, (arg3 - 3u));
            goto done63;
        }
        if (value12) goto done63;
    done64:;
        recordwriters714(arg2, 0ull);
    done63:;
        recordwriters762((scratch5 + 96u), (F64(S32(value8)) * 0.0));
        value23 = load<U64>(scratch5, 96);
        wide0 = load<U64>(scratch5, 104);
        goto done61;
    }
    if (S64(value21) <= S64(7ull)) {
        value22 = value21;
        do {
            value15 = value15 << 4;
            value22 = value22 + 1ull;
            wide0 = value22;
        } while (wide0 != 8ull);
    }
    if ((arg4 & 4294967263u) == 80u) {
        value22 = recordwriters1746(arg2, value12);
        wide0 = value22;
        if (wide0 != 9223372036854775808ull) goto done68;
        if (value12) {
            if (S64(load<U64>(arg2, 112)) >= S64(0ull)) goto done70;
            goto done69;
        }
        value23 = 0ull;
        recordwriters714(arg2, 0ull);
        wide0 = 0ull;
        goto done61;
    }
    value22 = 0ull;
    if (S64(load<U64>(arg2, 112)) < S64(0ull)) goto done68;
done70:;
    store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
done69:;
    value22 = 0ull;
done68:;
    if (!value15) {
        recordwriters762((scratch5 + 112u), (F64(S32(value8)) * 0.0));
        value23 = load<U64>(scratch5, 112);
        wide0 = load<U64>(scratch5, 120);
        goto done61;
    }
    value21 = (((value14 ? value24 : value21) << (2ull & 63)) + value22) - 32ull;
    wide0 = value21;
    if (S64(wide0) > S64((U64((0u - value18))))) {
        store<U32>(6568180u, 0, 68u);
        recordwriters668((scratch5 + 160u), value8);
        wide1 = load<U64>(scratch5, 160);
        recordwriters520((scratch5 + 144u), wide1, load<U64>(scratch5, 168), 18446744073709551615ull, 9223090561878065151ull);
        wide1 = load<U64>(scratch5, 144);
        recordwriters520((scratch5 + 128u), wide1, load<U64>(scratch5, 152), 18446744073709551615ull, 9223090561878065151ull);
        value23 = load<U64>(scratch5, 128);
        wide0 = load<U64>(scratch5, 136);
        goto done61;
    }
    if (S64((U64(S32((value18 - 226u))))) <= S64(value21)) {
        if (S32(value15) >= 0) {
            do {
                recordwriters652((scratch5 + 416u), value23, value25, 0ull, 13834776580305453056ull);
                arg3 = values2511(value23, value25, 4611123068473966592ull);
                wide4 = load<U64>(scratch5, 416);
                arg2 = S32(arg3) < 0;
                wide5 = load<U64>(scratch5, 424);
                recordwriters652((scratch5 + 400u), value23, value25, (arg2 ? value23 : wide4), (arg2 ? value25 : wide5));
                value21 = value21 - 1ull;
                value25 = load<U64>(scratch5, 408);
                value23 = load<U64>(scratch5, 400);
                value15 = (value15 << 1) | U32(S32(arg3) >= 0);
                word0 = value15;
            } while (S32(word0) >= 0);
        }
        value22 = (value21 - U64(S32(value18))) + 32ull;
        arg2 = U32(value22);
        arg2 = U32(S64(value22) < S64(U64(value10))) ? U32(U32(S32(arg2) > 0) ? arg2 : 0u) : value10;
        if (S32(arg2) >= 113) {
            recordwriters668((scratch5 + 384u), value8);
            value24 = load<U64>(scratch5, 392);
            value26 = load<U64>(scratch5, 384);
            wide0 = 0ull;
            goto done78;
        }
        recordwriters762((scratch5 + 352u), (values799(1.0, (144u - arg2))));
        recordwriters668((scratch5 + 336u), value8);
        wide1 = load<U64>(scratch5, 352);
        wide2 = load<U64>(scratch5, 360);
        value26 = load<U64>(scratch5, 336);
        value24 = load<U64>(scratch5, 344);
        recordwriters1749((scratch5 + 368u), wide1, wide2, value26, value24);
        value27 = load<U64>(scratch5, 376);
        wide0 = load<U64>(scratch5, 368);
    done78:;
        value22 = wide0;
        arg2 = U32(!(value15 & 1u)) & U32(U32(values910(value23, value25, 0ull, 0ull) != 0u) & U32(S32(arg2) < 32));
        recordwriters974((scratch5 + 320u), (value15 + arg2));
        wide3 = load<U64>(scratch5, 320);
        recordwriters520((scratch5 + 304u), value26, value24, wide3, load<U64>(scratch5, 328));
        wide1 = load<U64>(scratch5, 304);
        recordwriters652((scratch5 + 272u), wide1, load<U64>(scratch5, 312), value22, value27);
        recordwriters520((scratch5 + 288u), value26, value24, (arg2 ? 0ull : value23), (arg2 ? 0ull : value25));
        wide1 = load<U64>(scratch5, 288);
        wide2 = load<U64>(scratch5, 296);
        wide3 = load<U64>(scratch5, 272);
        recordwriters652((scratch5 + 256u), wide1, wide2, wide3, load<U64>(scratch5, 280));
        wide1 = load<U64>(scratch5, 256);
        recordwriters1579((scratch5 + 240u), wide1, load<U64>(scratch5, 264), value22, value27);
        value24 = load<U64>(scratch5, 240);
        wide0 = value24;
        value22 = load<U64>(scratch5, 248);
        wide1 = value22;
        if (!values910(wide0, wide1, 0ull, 0ull)) {
            store<U32>(6568180u, 0, 68u);
        }
        recordwriters1748((scratch5 + 224u), value24, value22, U32(value21));
        value23 = load<U64>(scratch5, 224);
        wide0 = load<U64>(scratch5, 232);
        goto done61;
    }
    store<U32>(6568180u, 0, 68u);
    recordwriters668((scratch5 + 208u), value8);
    wide1 = load<U64>(scratch5, 208);
    recordwriters520((scratch5 + 192u), wide1, load<U64>(scratch5, 216), 0ull, 281474976710656ull);
    wide1 = load<U64>(scratch5, 192);
    recordwriters520((scratch5 + 176u), wide1, load<U64>(scratch5, 200), 0ull, 281474976710656ull);
    value23 = load<U64>(scratch5, 176);
    wide0 = load<U64>(scratch5, 184);
done61:;
    value21 = wide0;
    store<U64>(frame, 16, value23);
    store<U64>(frame, 24, value21);
    clientmem::popframe(scratch5, 432);
    value21 = load<U64>(frame, 24);
    value22 = load<U64>(frame, 16);
    goto done2;
branch33:;
    if (S64(load<U64>(arg2, 112)) < S64(0ull)) goto done30;
    store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
done30:;
    value7 = arg2;
    value17 = value8;
    value10 = arg4;
    arg4 = 0u;
    value8 = 0u;
    scratch4 = clientmem::pushframe(8976);
    value20 = value12 + value18;
    scratch5 = 0u - value20;
repeat83:;
    if (arg3 != 48u) {
        if (arg3 != 46u) goto done81;
        arg2 = load<U32>(value7, 4);
        if (!(arg2 == load<U32>(value7, 104))) {
            store<U32>(value7, 4, (arg2 + 1u));
            word0 = load<U8>(arg2, 0);
            goto done82;
        }
        goto done84;
    }
    arg2 = load<U32>(value7, 4);
    if (arg2 != load<U32>(value7, 104)) {
        arg4 = 1u;
        store<U32>(value7, 4, (arg2 + 1u));
        word0 = load<U8>(arg2, 0);
        goto done86;
    }
    arg4 = 1u;
    word0 = indirect498(value7);
done86:;
    arg3 = word0;
    goto repeat83;
done84:;
    word0 = indirect498(value7);
done82:;
    arg3 = word0;
    value9 = 1u;
    if (arg3 != 48u) goto done81;
    do {
        value21 = value21 - 1ull;
        arg2 = load<U32>(value7, 4);
        if (arg2 != load<U32>(value7, 104)) {
            store<U32>(value7, 4, (arg2 + 1u));
            word0 = load<U8>(arg2, 0);
            goto done88;
        }
        word0 = indirect498(value7);
    done88:;
        arg3 = word0;
    } while (word0 == 48u);
    arg4 = 1u;
done81:;
    store<U32>(scratch4, 784, 0u);
    value13 = arg3 - 48u;
    word0 = frame;
    arg2 = arg3 == 46u;
    if (arg2) goto done97;
    if (value13 <= 9u) goto done97;
    goto done96;
done97:;
repeat98:;
    if (arg2 & 1u) {
        if (!value9) {
            value21 = value22;
            value9 = 1u;
            goto done99;
        }
        arg2 = U32(!arg4);
        goto done95;
    }
    value22 = value22 + 1ull;
    if (S32(value8) <= 2044) {
        value14 = U32(U32(arg3 == 48u) ? value14 : U32(value22));
        arg2 = (scratch4 + 784u) + (value8 << 2);
        word1 = arg2;
        if (value11) {
            word2 = (arg3 + (load<U32>(arg2, 0) * 10u)) - 48u;
            goto done103;
        }
        word2 = value13;
    done103:;
        store<U32>(word1, 0, word2);
        arg4 = 1u;
        arg2 = value11 + 1u;
        word2 = arg2;
        arg2 = arg2 == 9u;
        value11 = arg2 ? 0u : word2;
        value8 = arg2 + value8;
        goto done99;
    }
    if (arg3 == 48u) goto done99;
    store<U32>(scratch4, 8960, (load<U32>(scratch4, 8960) | 1u));
    value14 = 18396u;
done99:;
    arg2 = load<U32>(value7, 4);
    if (arg2 != load<U32>(value7, 104)) {
        store<U32>(value7, 4, (arg2 + 1u));
        word1 = load<U8>(arg2, 0);
        goto done104;
    }
    word1 = indirect498(value7);
done104:;
    arg3 = word1;
    value13 = word1 - 48u;
    arg2 = arg3 == 46u;
    if (arg2) goto repeat98;
    if (value13 < 10u) goto repeat98;
done96:;
    value21 = value9 ? value21 : value22;
    if (!arg4) goto done106;
    if ((arg3 & 4294967263u) != 69u) goto done106;
    value23 = recordwriters1746(value7, value10);
    wide1 = value23;
    if (wide1 != 9223372036854775808ull) goto done107;
    if (value10) {
        value23 = 0ull;
        if (S64(load<U64>(value7, 112)) < S64(0ull)) goto done107;
        store<U32>(value7, 4, (load<U32>(value7, 4) - 1u));
    done107:;
        if (arg4) {
            value21 = value21 + value23;
            goto done91;
        done106:;
            arg2 = U32(!arg4);
            if (S32(arg3) < 0) goto done94;
        done95:;
            if (S64(load<U64>(value7, 112)) < S64(0ull)) goto done94;
            store<U32>(value7, 4, (load<U32>(value7, 4) - 1u));
        done94:;
            if (!arg2) goto done91;
        }
        store<U32>(6568180u, 0, 28u);
    }
    value22 = 0ull;
    recordwriters714(value7, 0ull);
    wide1 = 0ull;
    goto done90;
done91:;
    arg2 = load<U32>(scratch4, 784);
    if (!arg2) {
        recordwriters762(scratch4, (F64(S32(value17)) * 0.0));
        value22 = load<U64>(scratch4, 0);
        wide1 = load<U64>(scratch4, 8);
        goto done90;
    }
    if (S64(value22) > S64(9ull)) goto done109;
    if (value21 != value22) goto done109;
    if ((arg2 >> (value12 & 31)) ? U32(S32(value12) <= 30) : 0u) goto done109;
    recordwriters668((scratch4 + 48u), value17);
    recordwriters974((scratch4 + 32u), arg2);
    wide2 = load<U64>(scratch4, 48);
    wide3 = load<U64>(scratch4, 56);
    wide4 = load<U64>(scratch4, 32);
    recordwriters520((scratch4 + 16u), wide2, wide3, wide4, load<U64>(scratch4, 40));
    value22 = load<U64>(scratch4, 16);
    wide1 = load<U64>(scratch4, 24);
    goto done90;
done109:;
    if (S64(U64(sdiv<S32>(value18, 4294967294u))) < S64(value21)) {
        store<U32>(6568180u, 0, 68u);
        recordwriters668((scratch4 + 96u), value17);
        wide2 = load<U64>(scratch4, 96);
        recordwriters520((scratch4 + 80u), wide2, load<U64>(scratch4, 104), 18446744073709551615ull, 9223090561878065151ull);
        wide2 = load<U64>(scratch4, 80);
        recordwriters520((scratch4 + 64u), wide2, load<U64>(scratch4, 88), 18446744073709551615ull, 9223090561878065151ull);
        value22 = load<U64>(scratch4, 64);
        wide1 = load<U64>(scratch4, 72);
        goto done90;
    }
    if (S64((U64(S32((value18 - 226u))))) > S64(value21)) {
        store<U32>(6568180u, 0, 68u);
        recordwriters668((scratch4 + 144u), value17);
        wide2 = load<U64>(scratch4, 144);
        recordwriters520((scratch4 + 128u), wide2, load<U64>(scratch4, 152), 0ull, 281474976710656ull);
        wide2 = load<U64>(scratch4, 128);
        recordwriters520((scratch4 + 112u), wide2, load<U64>(scratch4, 136), 0ull, 281474976710656ull);
        value22 = load<U64>(scratch4, 112);
        wide1 = load<U64>(scratch4, 120);
        goto done90;
    }
    if (value11) {
        if (S32(value11) <= 8) {
            arg2 = (scratch4 + 784u) + (value8 << 2);
            value6 = load<U32>(arg2, 0);
            do {
                value6 = value6 * 10u;
                ++value11;
                word1 = value11;
            } while (word1 != 9u);
            store<U32>(arg2, 0, value6);
        }
        ++value8;
    }
    value9 = U32(value21);
    if (S32(value14) > 8) goto done115;
    if (S32(value9) < S32(value14)) goto done115;
    if (S32(value9) > 17) goto done115;
    if (value9 == 9u) {
        recordwriters668((scratch4 + 192u), value17);
        recordwriters974((scratch4 + 176u), load<U32>(scratch4, 784));
        wide2 = load<U64>(scratch4, 192);
        wide3 = load<U64>(scratch4, 200);
        wide4 = load<U64>(scratch4, 176);
        recordwriters520((scratch4 + 160u), wide2, wide3, wide4, load<U64>(scratch4, 184));
        value22 = load<U64>(scratch4, 160);
        wide1 = load<U64>(scratch4, 168);
        goto done90;
    }
    if (S32(value9) <= 8) {
        recordwriters668((scratch4 + 272u), value17);
        recordwriters974((scratch4 + 256u), load<U32>(scratch4, 784));
        wide2 = load<U64>(scratch4, 272);
        wide3 = load<U64>(scratch4, 280);
        wide4 = load<U64>(scratch4, 256);
        recordwriters520((scratch4 + 240u), wide2, wide3, wide4, load<U64>(scratch4, 264));
        recordwriters668((scratch4 + 224u), (load<U32>((((0u - value9) << 2) + 4593712u), 0u)));
        wide2 = load<U64>(scratch4, 240);
        wide3 = load<U64>(scratch4, 248);
        wide4 = load<U64>(scratch4, 224);
        recordwriters2492((scratch4 + 208u), wide2, wide3, wide4, load<U64>(scratch4, 232));
        value22 = load<U64>(scratch4, 208);
        wide1 = load<U64>(scratch4, 216);
        goto done90;
    }
    arg3 = (value12 + (value9 * 4294967293u)) + 27u;
    word1 = arg3;
    arg2 = load<U32>(scratch4, 784);
    if ((arg2 >> (arg3 & 31)) ? U32(S32(word1) <= 30) : 0u) goto done115;
    recordwriters668((scratch4 + 352u), value17);
    recordwriters974((scratch4 + 336u), arg2);
    wide2 = load<U64>(scratch4, 352);
    wide3 = load<U64>(scratch4, 360);
    wide4 = load<U64>(scratch4, 336);
    recordwriters520((scratch4 + 320u), wide2, wide3, wide4, load<U64>(scratch4, 344));
    recordwriters668((scratch4 + 304u), (load<U32>(((value9 << 2) + 4593640u), 0u)));
    wide2 = load<U64>(scratch4, 320);
    wide3 = load<U64>(scratch4, 328);
    wide4 = load<U64>(scratch4, 304);
    recordwriters520((scratch4 + 288u), wide2, wide3, wide4, load<U64>(scratch4, 312));
    value22 = load<U64>(scratch4, 288);
    wide1 = load<U64>(scratch4, 296);
    goto done90;
done115:;
    do {
        arg3 = value8;
        value8 = arg3 - 1u;
        word2 = value8;
    } while (!(load<U32>(((scratch4 + 784u) + (word2 << 2)), 0u)));
    arg2 = srem<S32>(value9, 9u);
    if (!arg2) {
        value11 = 0u;
        arg2 = 0u;
        goto done119;
    }
    value11 = 0u;
    value15 = U32(U32(S32(value9) < 0) ? (arg2 + 9u) : arg2);
    if (!arg3) {
        arg2 = 0u;
        arg3 = 0u;
        goto done121;
    }
    value14 = load<U32>((((0u - value15) << 2) + 4593712u), 0u);
    value7 = sdiv<S32>(1000000000u, value14);
    value13 = 0u;
    value6 = 0u;
    arg2 = 0u;
    do {
        arg4 = (scratch4 + 784u) + (value6 << 2);
        word1 = arg4;
        value10 = load<U32>(arg4, 0);
        value8 = udiv(value10, value14);
        arg4 = value13 + value8;
        store<U32>(word1, 0, arg4);
        arg4 = U32(!arg4) & U32(arg2 == value6);
        arg2 = arg4 ? ((arg2 + 1u) & 2047u) : arg2;
        value9 = arg4 ? (value9 - 9u) : value9;
        value13 = value7 * (value10 - (value8 * value14));
        ++value6;
        word1 = value6;
    } while (word1 != arg3);
    if (!value13) goto done121;
    store<U32>(((scratch4 + 784u) + (arg3 << 2)), 0u, value13);
    ++arg3;
done121:;
    value9 = (value9 - value15) + 9u;
done119:;
repeat124:;
    value10 = (scratch4 + 784u) + (arg2 << 2);
    value8 = U32(S32(value9) < 36);
    do {
        if (value8) goto done127;
        if (value9 != 36u) goto done125;
        if (load<U32>(value10, 0) <= 10384592u) goto done127;
        value9 = 36u;
        goto done125;
    done127:;
        arg4 = arg3 + 2047u;
        value13 = 0u;
        do {
            value7 = arg4 & 2047u;
            arg4 = (scratch4 + 784u) + (value7 << 2);
            value21 = U64(value13) + (U64(load<U32>(arg4, 0)) << (29ull & 63));
            wide1 = value21;
            if (wide1 < 1000000001ull) {
                word1 = 0u;
                goto done129;
            }
            value22 = udiv(value21, 1000000000ull);
            value21 = (value22 * 18446744072709551616ull) + value21;
            word1 = U32(value22);
        done129:;
            value13 = word1;
            word1 = arg4;
            arg4 = U32(value21);
            store<U32>(word1, 0, arg4);
            arg3 = U32(U32(value7 != ((arg3 - 1u) & 2047u)) ? arg3 : U32(U32(arg2 == value7) ? arg3 : (arg4 ? arg3 : value7)));
            arg4 = value7 - 1u;
        } while (arg2 != value7);
        value11 = value11 - 29u;
    } while (!value13);
    arg2 = (arg2 - 1u) & 2047u;
    if (arg3 == arg2) {
        value8 = scratch4 + 784u;
        arg4 = value8 + (((arg3 + 2046u) & 2047u) << 2);
        word2 = load<U32>(arg4, 0);
        arg3 = (arg3 - 1u) & 2047u;
        store<U32>(arg4, 0, (word2 | (load<U32>(((arg3 << 2) + value8), 0u))));
    }
    value9 = value9 + 9u;
    store<U32>(((scratch4 + 784u) + (arg2 << 2)), 0u, value13);
    goto repeat124;
done125:;
repeat132:;
    value8 = (arg3 + 1u) & 2047u;
    value13 = (scratch4 + 784u) + (((arg3 - 1u) & 2047u) << 2);
repeat133:;
    value19 = U32(U32(S32(value9) > 45) ? 9u : 1u);
    do {
        arg4 = arg2;
        value6 = 0u;
        do {
            arg2 = (arg4 + value6) & 2047u;
            if (arg2 == arg3) goto done138;
            value10 = load<U32>(((scratch4 + 784u) + (arg2 << 2)), 0u);
            word1 = value10;
            arg2 = load<U32>(((value6 << 2) + 4593664u), 0u);
            if (word1 < arg2) goto done138;
            if (arg2 < value10) goto done136;
            ++value6;
            word1 = value6;
        } while (word1 != 4u);
    done138:;
        if (value9 != 36u) goto done136;
        value21 = 0ull;
        value6 = 0u;
        value22 = 0ull;
        do {
            arg2 = (arg4 + value6) & 2047u;
            if (arg3 == arg2) {
                arg3 = (arg3 + 1u) & 2047u;
                store<U32>(((arg3 << 2) + scratch4), 780u, 0u);
            }
            recordwriters974((scratch4 + 768u), (load<U32>(((scratch4 + 784u) + (arg2 << 2)), 0u)));
            recordwriters520((scratch4 + 752u), value21, value22, 0ull, 4619810130798575616ull);
            wide2 = load<U64>(scratch4, 752);
            wide3 = load<U64>(scratch4, 760);
            wide4 = load<U64>(scratch4, 768);
            recordwriters652((scratch4 + 736u), wide2, wide3, wide4, load<U64>(scratch4, 776));
            value22 = load<U64>(scratch4, 744);
            value21 = load<U64>(scratch4, 736);
            ++value6;
            word1 = value6;
        } while (word1 != 4u);
        recordwriters668((scratch4 + 720u), value17);
        wide4 = load<U64>(scratch4, 720);
        recordwriters520((scratch4 + 704u), value21, value22, wide4, load<U64>(scratch4, 728));
        value22 = load<U64>(scratch4, 712);
        value21 = 0ull;
        value23 = load<U64>(scratch4, 704);
        value8 = value11 + 113u;
        value18 = value8 - value18;
        value10 = S32(value12) > S32(value18);
        value12 = value10 ? U32(U32(S32(value18) > 0) ? value18 : 0u) : value12;
        if (S32(value12) <= 112) goto done134;
        goto done131;
    done136:;
        value11 = value11 + value19;
        arg2 = arg3;
        word2 = arg2;
    } while (arg4 == word2);
    value15 = 1000000000u >> (value19 & 31);
    value14 = (4294967295u << (value19 & 31)) ^ 4294967295u;
    value6 = 0u;
    arg2 = arg4;
    do {
        value10 = (scratch4 + 784u) + (arg4 << 2);
        word1 = value10;
        value7 = load<U32>(value10, 0);
        value10 = value6 + (value7 >> (value19 & 31));
        store<U32>(word1, 0, value10);
        value10 = U32(!value10) & U32(arg2 == arg4);
        arg2 = value10 ? ((arg2 + 1u) & 2047u) : arg2;
        value9 = value10 ? (value9 - 9u) : value9;
        value6 = (value7 & value14) * value15;
        arg4 = (arg4 + 1u) & 2047u;
        word1 = arg4;
    } while (word1 != arg3);
    if (!value6) goto repeat133;
    if (arg2 != value8) {
        store<U32>(((scratch4 + 784u) + (arg3 << 2)), 0u, value6);
        arg3 = value8;
        goto repeat132;
    }
    store<U32>(value13, 0, (load<U32>(value13, 0) | 1u));
    goto repeat133;
done134:;
    recordwriters762((scratch4 + 656u), (values799(1.0, (225u - value12))));
    wide2 = load<U64>(scratch4, 656);
    recordwriters1749((scratch4 + 688u), wide2, load<U64>(scratch4, 664), value23, value22);
    value26 = load<U64>(scratch4, 696);
    value25 = load<U64>(scratch4, 688);
    recordwriters762((scratch4 + 640u), (values799(1.0, (113u - value12))));
    wide4 = load<U64>(scratch4, 640);
    recordwriters2529((scratch4 + 672u), value23, value22, wide4, load<U64>(scratch4, 648));
    value21 = load<U64>(scratch4, 672);
    value24 = load<U64>(scratch4, 680);
    recordwriters1579((scratch4 + 624u), value23, value22, value21, value24);
    wide4 = load<U64>(scratch4, 624);
    recordwriters652((scratch4 + 608u), value25, value26, wide4, load<U64>(scratch4, 632));
    value22 = load<U64>(scratch4, 616);
    value23 = load<U64>(scratch4, 608);
done131:;
    arg2 = (arg4 + 4u) & 2047u;
    if (arg2 == arg3) goto done143;
    arg2 = load<U32>(((scratch4 + 784u) + (arg2 << 2)), 0u);
    if (arg2 <= 499999999u) {
        if (U32(!arg2) & U32(((arg4 + 5u) & 2047u) == arg3)) goto done144;
        recordwriters762((scratch4 + 496u), (F64(S32(value17)) * 0.25));
        wide4 = load<U64>(scratch4, 496);
        recordwriters652((scratch4 + 480u), value21, value24, wide4, load<U64>(scratch4, 504));
        value24 = load<U64>(scratch4, 488);
        value21 = load<U64>(scratch4, 480);
        goto done144;
    }
    if (arg2 != 500000000u) {
        recordwriters762((scratch4 + 592u), (F64(S32(value17)) * 0.75));
        wide4 = load<U64>(scratch4, 592);
        recordwriters652((scratch4 + 576u), value21, value24, wide4, load<U64>(scratch4, 600));
        value24 = load<U64>(scratch4, 584);
        value21 = load<U64>(scratch4, 576);
        goto done144;
    }
    value28 = F64(S32(value17));
    if (arg3 == ((arg4 + 5u) & 2047u)) {
        recordwriters762((scratch4 + 528u), (value28 * 0.5));
        wide4 = load<U64>(scratch4, 528);
        recordwriters652((scratch4 + 512u), value21, value24, wide4, load<U64>(scratch4, 536));
        value24 = load<U64>(scratch4, 520);
        value21 = load<U64>(scratch4, 512);
        goto done144;
    }
    recordwriters762((scratch4 + 560u), (value28 * 0.75));
    wide4 = load<U64>(scratch4, 560);
    recordwriters652((scratch4 + 544u), value21, value24, wide4, load<U64>(scratch4, 568));
    value24 = load<U64>(scratch4, 552);
    value21 = load<U64>(scratch4, 544);
done144:;
    if (S32(value12) > 111) goto done143;
    recordwriters2529((scratch4 + 464u), value21, value24, 0ull, 4611404543450677248ull);
    wide1 = load<U64>(scratch4, 464);
    wide2 = load<U64>(scratch4, 472);
    if (values910(wide1, wide2, 0ull, 0ull)) goto done143;
    recordwriters652((scratch4 + 448u), value21, value24, 0ull, 4611404543450677248ull);
    value24 = load<U64>(scratch4, 456);
    value21 = load<U64>(scratch4, 448);
done143:;
    recordwriters652((scratch4 + 432u), value23, value22, value21, value24);
    wide2 = load<U64>(scratch4, 432);
    recordwriters1579((scratch4 + 416u), wide2, load<U64>(scratch4, 440), value25, value26);
    value22 = load<U64>(scratch4, 424);
    value23 = load<U64>(scratch4, 416);
    if (S32((4294967294u - value20)) >= S32((value8 & 2147483647u))) goto done148;
    store<U64>(scratch4, 408, (value22 & 9223372036854775807ull));
    store<U64>(scratch4, 400, value23);
    recordwriters520((scratch4 + 384u), value23, value22, 0ull, 4611123068473966592ull);
    wide1 = load<U64>(scratch4, 400);
    wide2 = load<U64>(scratch4, 408);
    arg3 = values2511(wide1, wide2, 4643211215818981376ull);
    wide2 = load<U64>(scratch4, 392);
    arg2 = S32(arg3) < 0;
    value22 = arg2 ? value22 : wide2;
    wide2 = load<U64>(scratch4, 384);
    value23 = arg2 ? value23 : wide2;
    value11 = value11 + U32(S32(arg3) >= 0);
    word2 = S32(scratch5) >= S32((value11 + 110u));
    word3 = values910(value21, value24, 0ull, 0ull) != 0u;
    if (U32(word3 & U32(arg2 ? value10 : U32(value10 & U32(value12 != value18)))) ? 0u : word2) goto done148;
    store<U32>(6568180u, 0, 68u);
done148:;
    recordwriters1748((scratch4 + 368u), value23, value22, value11);
    value22 = load<U64>(scratch4, 368);
    wide1 = load<U64>(scratch4, 376);
done90:;
    store<U64>(word0, 40, wide1);
    store<U64>(frame, 32, value22);
    clientmem::popframe(scratch4, 8976);
    value21 = load<U64>(frame, 40);
    value22 = load<U64>(frame, 32);
    goto done2;
done28:;
    if (S64(load<U64>(arg2, 112)) >= S64(0ull)) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
    }
    goto done22;
done23:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg3 + 1u));
        word0 = load<U8>(arg3, 0);
        goto done151;
    }
    word0 = indirect498(arg2);
done151:;
    if (word0 == 40u) {
        value6 = 1u;
        goto done150;
    }
    value21 = 9223231299366420480ull;
    if (S64(load<U64>(arg2, 112)) < S64(0ull)) goto done2;
    store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
    goto done2;
done150:;
repeat154:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 != load<U32>(arg2, 104)) {
        store<U32>(arg2, 4, (arg3 + 1u));
        word0 = load<U8>(arg3, 0);
        goto done155;
    }
    word0 = indirect498(arg2);
done155:;
    value8 = word0;
    arg3 = word0 - 65u;
    if ((value8 - 48u) < 10u) goto done158;
    if (arg3 < 26u) goto done158;
    if (value8 == 95u) goto done158;
    if (!((value8 - 97u) >= 26u)) {
    done158:;
        ++value6;
        goto repeat154;
    }
    value21 = 9223231299366420480ull;
    if (value8 == 41u) goto done2;
    value24 = load<U64>(arg2, 112);
    wide0 = value24;
    if (S64(wide0) >= S64(0ull)) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
    }
    if (arg4) {
        if (value6) goto done160;
        goto done2;
    }
    goto done22;
done160:;
    do {
        --value6;
        if (S64(value24) >= S64(0ull)) {
            store<U32>(arg2, 4, (load<U32>(arg2, 4) - 1u));
        }
    } while (value6);
    goto done2;
done22:;
    store<U32>(6568180u, 0, 28u);
    recordwriters714(arg2, 0ull);
branch3:;
    value21 = 0ull;
done2:;
    store<U64>(arg1, 0, value22);
    store<U64>(arg1, 8, value21);
    clientmem::popframe(frame, 48);
}

// 原函式 1748
void recordwriters1748(U32 arg1, U64 arg2, U64 arg3, U32 arg4) {
    U32 frame = 0;
    frame = clientmem::pushframe(80);
    if (S32(arg4) >= 16384) {
        recordwriters520((frame + 32u), arg2, arg3, 0ull, 9222809086901354496ull);
        arg3 = load<U64>(frame, 40);
        arg2 = load<U64>(frame, 32);
        if (arg4 < 32767u) {
            arg4 = arg4 - 16383u;
            goto done2;
        }
        recordwriters520((frame + 16u), arg2, arg3, 0ull, 9222809086901354496ull);
        arg4 = U32(U32(U32(S32(arg4) < 49149) ? arg4 : 49149u) - 32766u);
        arg3 = load<U64>(frame, 24);
        arg2 = load<U64>(frame, 16);
        goto done2;
    }
    if (S32(arg4) > (-16383)) goto done2;
    recordwriters520((frame + 64u), arg2, arg3, 0ull, 32088147345014784ull);
    arg3 = load<U64>(frame, 72);
    arg2 = load<U64>(frame, 64);
    if (arg4 > 4294934644u) {
        arg4 = arg4 + 16269u;
        goto done2;
    }
    recordwriters520((frame + 48u), arg2, arg3, 0ull, 32088147345014784ull);
    arg4 = U32(U32(U32(S32(arg4) > (-48920)) ? arg4 : 4294918376u) + 32538u);
    arg3 = load<U64>(frame, 56);
    arg2 = load<U64>(frame, 48);
done2:;
    recordwriters520(frame, arg2, arg3, 0ull, ((U64((arg4 + 16383u))) << (48ull & 63)));
    store<U64>(arg1, 8, load<U64>(frame, 8));
    store<U64>(arg1, 0, load<U64>(frame, 0));
    clientmem::popframe(frame, 80);
}

// 原函式 1749
void recordwriters1749(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U64 wide2;
    store<U64>(arg1, 0, arg2);
    wide2 = (U64((((U32((arg5 >> (48ull & 63)))) & 32768u) | ((U32((arg3 >> (48ull & 63)))) & 32767u)))) << (48ull & 63);
    store<U64>(arg1, 8, ((arg3 & 281474976710655ull) | wide2));
}

// 原函式 1757
void recordwriters1757(U32 input) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 0, input);
    input = stackptr - 16u;
    stackptr = input;
    store<U32>(input, 12, frame);
    owners3017(381376u, frame);
    stackptr = (input + 16u);
    clientmem::popframe(frame, 16);
}

// 原函式 1761
void recordwriters1761(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(208);
    store<U64>(frame, 8, 1ull);
    value6 = arg2 * 20u;
    if (!value6) goto done2;
    store<U64>(frame, 16, 85899345940ull);
    arg2 = 20u;
    value4 = 20u;
    value3 = 2u;
    do {
        value5 = arg2;
        arg2 = (value4 + value5) + 20u;
        store<U32>(((frame + 16u) + (value3 << 2)), 0u, arg2);
        ++value3;
        value4 = value5;
    } while (arg2 < value6);
    value5 = (arg1 + value6) - 20u;
    if (arg1 >= value5) {
        value4 = 0u;
        value3 = 1u;
        value6 = 0u;
        arg2 = 1u;
        word0 = 0u;
        goto done4;
    }
    value3 = 1u;
    arg2 = 1u;
    do {
        if ((value3 & 3u) == 3u) {
            recordwriters1333(arg1, arg2, (frame + 16u));
            recordwriters1125((frame + 8u), 2u);
            word0 = arg2 + 2u;
            goto done7;
        }
        value4 = arg2 - 1u;
        if ((load<U32>(((frame + 16u) + (value4 << 2)), 0u)) >= (value5 - arg1)) {
            recordwriters1124(arg1, value3, load<U32>(frame, 12), arg2, 0u, (frame + 16u));
            goto done9;
        }
        recordwriters1333(arg1, arg2, (frame + 16u));
    done9:;
        if (arg2 == 1u) {
            recordwriters1123((frame + 8u), 1u);
            word0 = 0u;
            goto done7;
        }
        recordwriters1123((frame + 8u), value4);
        word0 = 1u;
    done7:;
        arg2 = word0;
        value6 = load<U32>(frame, 8);
        value3 = value6 | 1u;
        store<U32>(frame, 8, value3);
        arg1 = arg1 + 20u;
        word0 = arg1;
    } while (word0 < value5);
    value6 = U32(value6 > 1u);
    value4 = load<U32>(frame, 12);
    word0 = value4 != 0u;
done4:;
    value5 = word0;
    recordwriters1124(arg1, value3, value4, arg2, 0u, (frame + 16u));
    if (arg2 != 1u) goto done12;
    if (value6) goto done12;
    if (!value5) goto done2;
done12:;
repeat13:;
    if (S32(arg2) <= 1) {
        value5 = recordreaders1752(value3, value4);
        recordwriters1125((frame + 8u), value5);
        value4 = load<U32>(frame, 12);
        value3 = load<U32>(frame, 8);
        word0 = arg2 + value5;
        goto done14;
    }
    value3 = frame + 8u;
    recordwriters1123(value3, 2u);
    store<U32>(frame, 8, (load<U32>(frame, 8) ^ 7u));
    recordwriters1125(value3, 1u);
    value4 = arg1 - 20u;
    value6 = frame + 16u;
    value5 = arg2 - 2u;
    word0 = value4 - (load<U32>((value6 + (value5 << 2)), 0u));
    word1 = load<U32>(frame, 8);
    recordwriters1124(word0, word1, load<U32>(frame, 12), (arg2 - 1u), 1u, value6);
    recordwriters1123(value3, 1u);
    value3 = load<U32>(frame, 8) | 1u;
    store<U32>(frame, 8, value3);
    word0 = value4;
    value4 = load<U32>(frame, 12);
    recordwriters1124(word0, value3, value4, value5, 1u, value6);
    word0 = value5;
done14:;
    arg2 = word0;
    arg1 = arg1 - 20u;
    if (arg2 != 1u) goto repeat13;
    if (value3 != 1u) goto repeat13;
    if (value4) goto repeat13;
done2:;
    clientmem::popframe(frame, 208);
}

// 原函式 1770
void recordwriters1770(U32 input) {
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
                    store<U32>(value2, 0, ((((value8 >> 8) & 65280u) | (value8 >> 24)) | ((value8 << 8) & 16711680u)));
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

// 原函式 1771
void recordwriters1771(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value4 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value6 = sdiv<S32>(value10, 2u);
        value11 = sdiv<S32>(value4, 2u);
        value12 = value11 + value4;
        value13 = (value11 >> 14) & 262140u;
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value5 = load<U32>(input, 24);
            if (value5) {
                value7 = value6 >> 16;
                value8 = load<U32>(input, 0);
                value9 = value5;
                value2 = value3;
                value1 = value11;
                if (value5 & 1u) {
                    word2 = (value8 + value13) + (load<U32>(input, 12) * value7);
                    store<U32>(value3, 0, (load<U32>(word2, 0) >> 8));
                    value2 = value3 + 4u;
                    value9 = value5 - 1u;
                    value1 = value12;
                }
                if (value5 != 1u) {
                    do {
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 0, (load<U32>(word2, 0) >> 8));
                        value1 = value1 + value4;
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 4, (load<U32>(word2, 0) >> 8));
                        value2 = value2 + 8u;
                        value1 = value1 + value4;
                        value9 = value9 - 2u;
                    } while (value9);
                }
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 1772
void recordwriters1772(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value4 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value6 = sdiv<S32>(value10, 2u);
        value11 = sdiv<S32>(value4, 2u);
        value12 = value11 + value4;
        value13 = (value11 >> 14) & 262140u;
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value5 = load<U32>(input, 24);
            if (value5) {
                value7 = value6 >> 16;
                value8 = load<U32>(input, 0);
                value9 = value5;
                value2 = value3;
                value1 = value11;
                if (value5 & 1u) {
                    word2 = (value8 + value13) + (load<U32>(input, 12) * value7);
                    store<U32>(value3, 0, (load<U32>(word2, 0) & 16777215u));
                    value2 = value3 + 4u;
                    value9 = value5 - 1u;
                    value1 = value12;
                }
                if (value5 != 1u) {
                    do {
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 0, (load<U32>(word2, 0) & 16777215u));
                        value1 = value1 + value4;
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 4, (load<U32>(word2, 0) & 16777215u));
                        value2 = value2 + 8u;
                        value1 = value1 + value4;
                        value9 = value9 - 2u;
                    } while (value9);
                }
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 1773
void recordwriters1773(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value8 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value9 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value8, 2u);
        value5 = sdiv<S32>(value9, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value16 = value5 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value10 = value3 & 255u;
                    value7 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value6;
                    word1 = value2;
                    if (value14) {
                        value3 = udiv((value3 * value11), 255u);
                        value7 = udiv((value7 * value12), 255u);
                        word2 = udiv((value10 * value13), 255u);
                        goto done6;
                    }
                    word2 = value10;
                done6:;
                    store<U32>(word1, 0, (word2 | ((value7 << 8) | (value3 << 16))));
                    value2 = value2 + 4u;
                    value4 = value4 + value8;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value9;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 1774
void recordwriters1774(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 & 255u;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value8 = udiv((value8 * value10), 255u);
                        value7 = udiv((value7 * value11), 255u);
                        value1 = udiv((value1 * value9), 255u);
                    }
                    store<U32>(value5, 0, (((value8 << 8) | value7) | (value1 << 16)));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 1775
void recordwriters1775(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value9, 2u);
        value6 = sdiv<S32>(value10, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value16 = value6 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value5 = value3 & 255u;
                    value8 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value7;
                    if (value14) {
                        value3 = udiv((value3 * value11), 255u);
                        value8 = udiv((value8 * value12), 255u);
                        value5 = udiv((value5 * value13), 255u);
                    }
                    store<U32>(value2, 0, (((value8 << 8) | value3) | (value5 << 16)));
                    value2 = value2 + 4u;
                    value4 = value4 + value9;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 1776
void recordwriters1776(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 & 255u;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    word1 = value5;
                    if (value12) {
                        value8 = udiv((value8 * value10), 255u);
                        value7 = udiv((value7 * value11), 255u);
                        word2 = udiv((value1 * value9), 255u);
                        goto done6;
                    }
                    word2 = value1;
                done6:;
                    store<U32>(word1, 0, (word2 | ((value8 << 8) | (value7 << 16))));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 1777
void recordwriters1777(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value9 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value9, 2u);
        value6 = sdiv<S32>(value10, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value7 = load<U32>(input, 24);
            if (value7) {
                value16 = value6 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value5 = value3 & 255u;
                    value8 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value7;
                    if (value14) {
                        value8 = udiv((value8 * value12), 255u);
                        value3 = udiv((value3 * value13), 255u);
                        value5 = udiv((value5 * value11), 255u);
                    }
                    store<U32>(value2, 0, (((value8 << 8) | (value5 << 16)) | value3));
                    value2 = value2 + 4u;
                    value4 = value4 + value9;
                } while (value7);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 1778
void recordwriters1778(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1, word2;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 & 255u;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    word1 = value5;
                    if (value12) {
                        value7 = udiv((value7 * value9), 255u);
                        value8 = udiv((value8 * value10), 255u);
                        word2 = udiv((value1 * value11), 255u);
                        goto done6;
                    }
                    word2 = value1;
                done6:;
                    store<U32>(word1, 0, ((word2 | (value8 << 8)) | (value7 << 16)));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 1780
void recordwriters1780(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value8 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value9 = sdiv<S32>(word0, value1);
    if (value1) {
        value11 = U32(load<U8>(input, 62));
        value12 = U32(load<U8>(input, 61));
        value13 = U32(load<U8>(input, 60));
        value14 = load<U32>(input, 52) & 1u;
        value15 = sdiv<S32>(value8, 2u);
        value5 = sdiv<S32>(value9, 2u);
        value1 = load<U32>(input, 20);
        do {
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                value16 = value5 >> 16;
                value17 = load<U32>(input, 0);
                value2 = value1;
                value4 = value15;
                do {
                    word1 = (value17 + (load<U32>(input, 12) * value16)) + ((value4 >> 14) & 262140u);
                    value3 = load<U32>(word1, 0);
                    value10 = value3 & 255u;
                    value7 = (value3 >> 8) & 255u;
                    value3 = (value3 >> 16) & 255u;
                    --value6;
                    word1 = value2;
                    if (value14) {
                        value7 = udiv((value7 * value12), 255u);
                        value3 = udiv((value3 * value13), 255u);
                        word2 = udiv((value10 * value11), 255u);
                        goto done6;
                    }
                    word2 = value10;
                done6:;
                    store<U32>(word1, 0, ((word2 | (value7 << 8)) | (value3 << 16)));
                    value2 = value2 + 4u;
                    value4 = value4 + value8;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value4 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value5 = value5 + value9;
            value1 = value1 + load<U32>(input, 32);
        } while (value4);
        store<U32>(input, 20, value1);
    }
}

// 原函式 1781
void recordwriters1781(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    value2 = load<U32>(input, 28);
    value1 = value2 - 1u;
    store<U32>(input, 28, value1);
    if (value2) {
        value9 = U32(load<U8>(input, 62));
        value10 = U32(load<U8>(input, 61));
        value11 = U32(load<U8>(input, 60));
        value12 = load<U32>(input, 52) & 1u;
        value3 = load<U32>(input, 20);
        value4 = load<U32>(input, 0);
        do {
            value5 = value3;
            value2 = value4;
            word0 = input;
            value6 = load<U32>(input, 24);
            if (value6) {
                do {
                    --value6;
                    value1 = load<U32>(value2, 0);
                    value7 = value1 & 255u;
                    value8 = (value1 >> 8) & 255u;
                    value1 = (value1 >> 16) & 255u;
                    if (value12) {
                        value7 = udiv((value7 * value9), 255u);
                        value8 = udiv((value8 * value10), 255u);
                        value1 = udiv((value1 * value11), 255u);
                    }
                    store<U32>(value5, 0, (((value8 << 8) | (value1 << 16)) | value7));
                    value5 = value5 + 4u;
                    value2 = value2 + 4u;
                } while (value6);
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value1;
        done4:;
            value2 = word1;
            value1 = word1 - 1u;
            store<U32>(word0, 28, value1);
            value3 = value3 + load<U32>(input, 32);
            value4 = value4 + load<U32>(input, 12);
        } while (value2);
        store<U32>(input, 20, value3);
        store<U32>(input, 0, value4);
    }
}

// 原函式 1784
void recordwriters1784(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1;
    value8 = load<U32>(arg1, 28);
    if (value8) {
        value9 = load<U32>(arg1, 24);
        value10 = value9 - 1u;
        value6 = arg2 ^ 4294967295u;
        value7 = arg2 * 65537u;
        value11 = value7 ^ 4294967295u;
        value3 = load<U32>(arg1, 0);
        value2 = load<U32>(arg1, 20);
        value12 = U32(S32(load<U32>(arg1, 36)) >> (1 & 31)) << 1;
        value13 = S32(load<U32>(arg1, 16)) >> (1 & 31);
        value14 = (value13 - 1u) << 1;
        do {
            --value8;
            if ((value2 ^ value3) & 2u) {
                if (value2 & 2u) {
                    arg1 = load<U16>(value3, 0);
                    value4 = load<U16>(value2, 0);
                    store<U16>(value2, 0, ((((arg1 & arg2) + (value4 & arg2)) >> 1) + ((value4 & value6) & arg1)));
                    value3 = value3 + 2u;
                    value2 = value2 + 2u;
                    word0 = value10;
                    goto done6;
                }
                word0 = value9;
            done6:;
                value4 = word0;
                arg1 = value3 + 2u;
                value3 = load<U32>((value3 - 2u), 0u);
                if (S32(value4) >= 2) {
                    do {
                        word1 = value3 >> 16;
                        value3 = load<U32>(arg1, 0);
                        value5 = word1 | (value3 << 16);
                        value15 = load<U32>(value2, 0);
                        store<U32>(value2, 0, ((((value5 & value7) >> 1) + ((value15 & value7) >> 1)) + ((value11 & value15) & value5)));
                        arg1 = arg1 + 4u;
                        value2 = value2 + 4u;
                        value5 = U32(value4 > 3u);
                        value4 = value4 - 2u;
                    } while (value5);
                }
                if (value4) {
                    value4 = load<U16>(value2, 0);
                    value3 = value3 >> 16;
                    store<U16>(value2, 0, ((((value4 & arg2) + (value3 & arg2)) >> 1) + ((value3 & value6) & value4)));
                    value2 = value2 + 2u;
                    word0 = arg1 + 2u;
                    goto done9;
                }
                word0 = arg1;
            done9:;
                word0 = word0 + value14;
                goto done4;
            }
            if (value3 & 2u) {
                arg1 = load<U16>(value3, 0);
                value4 = load<U16>(value2, 0);
                store<U16>(value2, 0, ((((arg1 & arg2) + (value4 & arg2)) >> 1) + ((value4 & value6) & arg1)));
                value2 = value2 + 2u;
                value3 = value3 + 2u;
                word0 = value10;
                goto done10;
            }
            word0 = value9;
        done10:;
            arg1 = word0;
            if (S32(word0) >= 2) {
                do {
                    value4 = load<U32>(value2, 0);
                    value5 = load<U32>(value3, 0);
                    store<U32>(value2, 0, ((((value4 & value7) >> 1) + ((value5 & value7) >> 1)) + ((value5 & value11) & value4)));
                    value2 = value2 + 4u;
                    value3 = value3 + 4u;
                    value4 = U32(arg1 > 3u);
                    arg1 = arg1 - 2u;
                } while (value4);
            }
            if (arg1) {
                arg1 = load<U16>(value3, 0);
                value4 = load<U16>(value2, 0);
                store<U16>(value2, 0, ((((arg1 & arg2) + (value4 & arg2)) >> 1) + ((value4 & value6) & arg1)));
                value3 = value3 + 2u;
                value2 = value2 + 2u;
            }
            word0 = value3 + (value13 << 1);
        done4:;
            value3 = word0;
            value2 = value2 + value12;
        } while (value8);
    }
}

// 原函式 1791
void recordwriters1791(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    value6 = stackptr + 4294967232u;
    stackptr = value6;
    if (S32(load<U32>(arg1, 36)) <= S32(arg2)) goto done2;
    value5 = load<U32>(arg1, 40);
    value4 = value5 + (arg2 * 24u);
    if (load<U32>(value4, 8)) {
        if (load<U32>(value4, 12)) goto done4;
        if (((U32(load<U16>(value4, 0)) - 32767u) & 65535u) > 2u) goto done4;
        value3 = S32((arg3 << 16)) >> (31 & 31);
        if ((((arg3 ^ value3) - value3) & 65535u) > 8190u) goto done4;
    }
    value7 = value4 + 8u;
    store<U16>(value4, 0, arg3);
    store<U16>(value4, 4, arg3);
    store<U16>(value4, 2, arg3);
    value3 = arg3;
    goto done3;
done4:;
    value7 = value4 + 12u;
    value8 = value5 + (arg2 * 24u);
    value3 = load<U16>(value8, 2);
    if (value3 != (arg3 & 65535u)) goto done3;
    value3 = arg3;
    if (!load<U32>(value8, 20)) goto done2;
done3:;
    store<U32>(value7, 0, 1u);
    value7 = value5 + (arg2 * 24u);
    if (!load<U32>(value7, 16)) {
        value3 = arg3 - U32(S32((value3 << 16)) >> (16 & 31));
        word0 = value3;
        value3 = S32(value3) >> (31 & 31);
        if (((word0 ^ value3) - value3) < 410u) goto done2;
        store<U32>(value7, 16, 1u);
        value3 = value5 + (arg2 * 24u);
        store<U32>(value3, 20, 1u);
        recordwriters1791(arg1, arg2, U32(load<S16>(value4, 0)));
        store<U32>(value3, 20, 0u);
    }
    if (load<U8>(6564636u, 0)) goto done7;
    value3 = load<U32>(6568176u, 0);
    if (!value3) goto done7;
    if (!load<U32>(value3, 380)) goto done7;
    if (load<U32>(6564640u, 0)) goto done7;
    value3 = value5 + (arg2 * 24u);
    if (load<U32>(value3, 20)) goto done2;
    value3 = load<S16>(value3, 4);
    if (S32(arg3) > S32(value3)) {
        if (S32(U32(load<S16>((value5 + (arg2 * 24u)), 2u))) <= S32(arg3)) goto done2;
    }
    if (S32(arg3) >= S32(value3)) goto done7;
    if (S32(U32(load<S16>((value5 + (arg2 * 24u)), 2u))) >= S32(arg3)) goto done2;
done7:;
    store<U16>((value5 + (arg2 * 24u)), 2u, arg3);
    value3 = load<U32>(6563528u, 0);
    if (value3) {
        if ((U32(load<U8>(value3, 0)) & 1u)) goto done2;
    }
    store<U32>(value6, 8, 1536u);
    arg1 = load<U32>(arg1, 0);
    store<U16>(value6, 24, arg3);
    store<U8>(value6, 20, arg2);
    store<U32>(value6, 16, arg1);
    word0 = pushevent((value6 + 8u));
done2:;
    clientmem::popframe(value6, 64);
}

// 原函式 1792
void recordwriters1792(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (arg2 == 2u) {
        arg2 = load<U32>(6563528u, 0);
        if (arg2) {
            if ((U32(load<U8>(arg2, 10)) & 1u)) goto done2;
        }
        store<U32>(value3, 8, 1616u);
        word0 = load<U32>(arg1, 0);
        arg1 = load<U32>(word0, 0);
        store<U16>(value3, 24, 0u);
        store<U8>(value3, 20, arg3);
        store<U32>(value3, 16, arg1);
        word0 = pushevent((value3 + 8u));
        goto done2;
    }
    if (arg3 == 4294967295u) goto done2;
    store<U32>(value3, 8, 1618u);
    if (arg3 == 5u) {
        value4 = recordwriters772();
        arg2 = load<U32>(arg1, 0);
        if (S32(((load<U32>(arg1, 28) - value4) + 250u)) > 0) {
            store<U32>(arg2, 120, 1u);
            goto done2;
        }
        store<U32>(arg2, 120, 0u);
    }
    arg2 = load<U32>(6563528u, 0);
    if (arg2) {
        if ((U32(load<U8>(arg2, 10)) & 4u)) goto done2;
    }
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    store<U8>(value3, 21, 0u);
    store<U8>(value3, 20, arg3);
    store<U32>(value3, 16, arg1);
    word0 = pushevent((value3 + 8u));
done2:;
    clientmem::popframe(value3, 64);
}

// 原函式 1793
void recordwriters1793(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (arg2 == 4294967295u) goto done2;
    value5 = 1617u;
    switch (arg3) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    value5 = 1618u;
done3:;
    store<U32>(value3, 8, value5);
    if (arg2 != 5u) goto done5;
    value4 = recordwriters772();
    if (arg3 == 1u) {
        store<U32>(arg1, 28, value4);
        word0 = load<U32>(arg1, 0);
        if (!load<U32>(word0, 120)) goto done5;
        goto done2;
    }
    value6 = load<U32>(arg1, 0);
    if (S32(((load<U32>(arg1, 28) - value4) + 250u)) > 0) {
        store<U32>(value6, 120, 1u);
        goto done2;
    }
    store<U32>(value6, 120, 0u);
done5:;
    value4 = load<U32>(6563528u, 0);
    if (value4) {
        if (((load<U32>(value4, 8) >> ((value5 & 19u) & 31)) & 1u)) goto done2;
    }
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    store<U8>(value3, 21, arg3);
    store<U8>(value3, 20, arg2);
    store<U32>(value3, 16, arg1);
    word0 = pushevent((value3 + 8u));
done2:;
    clientmem::popframe(value3, 64);
}

// 原函式 1799
void recordwriters1799(U32 arg1, U32 arg2) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    indirect1789(4u, 6u, arg1, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 1809
void recordwriters1809(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1, word2, word3, word4;
    F64 value10 = 0, decimal0, decimal1, decimal3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value4 = arg1;
                arg1 = value4 - 1u;
                value8 = load<U32>((arg2 + (arg1 << 2)), 0u);
                value6 = arg1;
                value5 = value4 << 1;
                if (value5 > arg3) goto done8;
                value7 = load<U32>(arg4, 0);
                value10 = load<F64>((value7 + (value8 << 3)), 0u);
                do {
                    --value4;
                    if (arg3 > value5) {
                        value6 = arg2 + (value5 << 2);
                        word1 = value7 + ((load<U32>((value6 - 4u), 0u)) << 3);
                        decimal1 = load<F64>(word1, 0);
                        word2 = value7 + (load<U32>(value6, 0) << 3);
                        value5 = U32(value5 | U32(decimal1 < load<F64>(word2, 0)));
                    }
                    value6 = value5 - 1u;
                    value9 = load<U32>((arg2 + (value6 << 2)), 0u);
                    if (!U32(value10 < (load<F64>((value7 + (value9 << 3)), 0u)))) {
                        value6 = value4;
                        goto done8;
                    }
                    store<U32>((arg2 + (value4 << 2)), 0u, value9);
                    value4 = value5;
                    value5 = value4 << 1;
                    word0 = value5;
                } while (word0 <= arg3);
            done8:;
                store<U32>((arg2 + (value6 << 2)), 0u, value8);
            } while (arg1);
            goto done5;
        }
        value4 = arg2 + (((arg3 << 1) - 2u) & 4294967292u);
        value5 = load<U32>(value4, 0);
        value6 = (arg2 + (arg3 << 2)) - 4u;
        store<U32>(value4, 0, load<U32>(value6, 0));
        store<U32>(value6, 0, value5);
        --arg1;
        if (arg2 >= value6) {
            value4 = arg2;
            goto done12;
        }
        value7 = load<U32>(arg4, 0);
        value10 = load<F64>((value7 + (value5 << 3)), 0u);
        value4 = arg2;
        value5 = value4;
        word0 = value5;
        do {
            value8 = load<U32>(value5, 0);
            if (value10 > (load<F64>((value7 + (value8 << 3)), 0u))) {
                store<U32>(value5, 0, load<U32>(value4, 0));
                store<U32>(value4, 0, value8);
                value4 = value4 + 4u;
            }
            value5 = value5 + 4u;
            word0 = value5;
        } while (word0 < value6);
        value5 = load<U32>(value6, 0);
    done12:;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, value5);
        store<U32>(value6, 0, value7);
        value4 = S32((value4 - arg2)) >> (2 & 31);
        recordwriters1809(arg1, arg2, value4, arg4);
        ++value4;
        arg2 = arg2 + (value4 << 2);
        arg3 = arg3 - value4;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    value6 = arg3 - 1u;
    word0 = value6;
    if (!word0) goto done2;
    value7 = load<U32>(arg4, 0);
repeat16:;
    arg1 = load<U32>(arg2, 0);
    arg3 = arg2 + (value6 << 2);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, arg1);
    if (value6 == 1u) goto done2;
    value8 = load<U32>(arg2, 0);
    value9 = load<U32>(arg4, 0);
    arg3 = 1u;
    value4 = 2u;
    do {
        word0 = ((arg3 << 2) + arg2) - 4u;
        word1 = arg2;
        if (value4 >= value6) {
            word2 = value4;
            goto done18;
        }
        arg1 = arg2 + (value4 << 2);
        word3 = value9 + ((load<U32>((arg1 - 4u), 0u)) << 3);
        decimal3 = load<F64>(word3, 0);
        word4 = value9 + (load<U32>(arg1, 0) << 3);
        word2 = value4 | U32(decimal3 < load<F64>(word4, 0));
    done18:;
        value5 = word2;
        arg1 = word2 - 1u;
        store<U32>(word0, 0, (load<U32>((word1 + (arg1 << 2)), 0u)));
        arg3 = value5;
        value4 = value5 << 1;
        word0 = value4;
    } while (word0 <= value6);
    if (value5 < 2u) goto done19;
    value10 = load<F64>((value7 + (value8 << 3)), 0u);
    do {
        arg3 = value5 - 1u;
        value4 = value5 >> 1;
        arg1 = value4 - 1u;
        value9 = load<U32>((arg2 + (arg1 << 2)), 0u);
        if (!U32((load<F64>((value7 + (value9 << 3)), 0u)) < value10)) {
            arg1 = arg3;
            goto done19;
        }
        store<U32>((arg2 + (arg3 << 2)), 0u, value9);
        arg3 = U32(value5 > 3u);
        value5 = value4;
    } while (arg3);
done19:;
    store<U32>((arg2 + (arg1 << 2)), 0u, value8);
    --value6;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value6 = ((arg3 << 2) + arg2) - 4u;
    value5 = arg2 + 4u;
    arg4 = load<U32>(arg4, 0);
    value4 = arg2;
    do {
        arg1 = value5;
        value7 = load<U32>(value4, 4);
        value10 = load<F64>((arg4 + (value7 << 3)), 0u);
        decimal0 = value10;
        word1 = arg4 + (load<U32>(value4, 0) << 3);
        if (decimal0 < load<F64>(word1, 0)) {
            do {
                arg3 = value5 - 4u;
                store<U32>(value5, 0, load<U32>(arg3, 0));
                if (arg2 >= arg3) goto done25;
                value4 = value5 - 8u;
                value5 = arg3;
                word1 = arg4 + (load<U32>(value4, 0) << 3);
            } while (value10 < load<F64>(word1, 0));
        done25:;
            store<U32>(arg3, 0, value7);
        }
        value4 = arg1;
        value5 = value4 + 4u;
        word0 = value5;
    } while (word0 <= value6);
done2:;
}

// 原函式 1812
void recordwriters1812(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3, word4;
    F64 value8 = 0, decimal0, decimal1, decimal3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value3 = arg1;
                arg1 = value3 - 1u;
                value6 = load<U32>((arg2 + (arg1 << 2)), 0u);
                value5 = arg1;
                value4 = value3 << 1;
                if (value4 > arg3) goto done8;
                value8 = load<F64>(value6, 40);
                do {
                    --value3;
                    if (arg3 > value4) {
                        value5 = arg2 + (value4 << 2);
                        word1 = load<U32>((value5 - 4u), 0u);
                        decimal1 = load<F64>(word1, 40);
                        word2 = load<U32>(value5, 0);
                        value4 = U32(value4 | U32(decimal1 < load<F64>(word2, 40)));
                    }
                    value5 = value4 - 1u;
                    value7 = load<U32>((arg2 + (value5 << 2)), 0u);
                    if (!U32(value8 < load<F64>(value7, 40))) {
                        value5 = value3;
                        goto done8;
                    }
                    store<U32>((arg2 + (value3 << 2)), 0u, value7);
                    value3 = value4;
                    value4 = value3 << 1;
                    word0 = value4;
                } while (word0 <= arg3);
            done8:;
                store<U32>((arg2 + (value5 << 2)), 0u, value6);
            } while (arg1);
            goto done5;
        }
        value3 = arg2 + (((arg3 << 1) - 2u) & 4294967292u);
        value4 = load<U32>(value3, 0);
        value5 = (arg2 + (arg3 << 2)) - 4u;
        store<U32>(value3, 0, load<U32>(value5, 0));
        store<U32>(value5, 0, value4);
        --arg1;
        if (arg2 >= value5) {
            value3 = arg2;
            goto done12;
        }
        value8 = load<F64>(value4, 40);
        value3 = arg2;
        value4 = value3;
        word0 = value4;
        do {
            value6 = load<U32>(value4, 0);
            word1 = value6;
            if (value8 > load<F64>(word1, 40)) {
                store<U32>(value4, 0, load<U32>(value3, 0));
                store<U32>(value3, 0, value6);
                value3 = value3 + 4u;
            }
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 < value5);
        value4 = load<U32>(value5, 0);
    done12:;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, value4);
        store<U32>(value5, 0, value6);
        value3 = S32((value3 - arg2)) >> (2 & 31);
        recordwriters1812(arg1, arg2, value3);
        ++value3;
        arg2 = arg2 + (value3 << 2);
        arg3 = arg3 - value3;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    value6 = arg3 - 1u;
    word0 = value6;
    if (!word0) goto done2;
repeat16:;
    arg1 = load<U32>(arg2, 0);
    arg3 = arg2 + (value6 << 2);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, arg1);
    if (value6 == 1u) goto done2;
    value7 = load<U32>(arg2, 0);
    value3 = 2u;
    arg3 = 1u;
    do {
        word0 = ((arg3 << 2) + arg2) - 4u;
        word1 = arg2;
        if (value3 >= value6) {
            word2 = value3;
            goto done18;
        }
        arg1 = arg2 + (value3 << 2);
        word3 = load<U32>((arg1 - 4u), 0u);
        decimal3 = load<F64>(word3, 40);
        word4 = load<U32>(arg1, 0);
        word2 = value3 | U32(decimal3 < load<F64>(word4, 40));
    done18:;
        value4 = word2;
        value5 = word2 - 1u;
        store<U32>(word0, 0, (load<U32>((word1 + (value5 << 2)), 0u)));
        arg3 = value4;
        value3 = value4 << 1;
        word0 = value3;
    } while (word0 <= value6);
    if (value4 < 2u) goto done19;
    value8 = load<F64>(value7, 40);
    do {
        arg1 = value4 - 1u;
        arg3 = value4 >> 1;
        value5 = arg3 - 1u;
        value3 = load<U32>((arg2 + (value5 << 2)), 0u);
        word0 = value3;
        if (!U32(load<F64>(word0, 40) < value8)) {
            value5 = arg1;
            goto done19;
        }
        store<U32>((arg2 + (arg1 << 2)), 0u, value3);
        arg1 = U32(value4 > 3u);
        value4 = arg3;
    } while (arg1);
done19:;
    store<U32>((arg2 + (value5 << 2)), 0u, value7);
    --value6;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value5 = ((arg3 << 2) + arg2) - 4u;
    value4 = arg2 + 4u;
    value3 = arg2;
    do {
        arg1 = value4;
        value6 = load<U32>(value3, 4);
        value8 = load<F64>(value6, 40);
        decimal0 = value8;
        word1 = load<U32>(value3, 0);
        if (decimal0 < load<F64>(word1, 40)) {
            do {
                arg3 = value4 - 4u;
                store<U32>(value4, 0, load<U32>(arg3, 0));
                if (arg2 >= arg3) goto done25;
                value3 = value4 - 8u;
                value4 = arg3;
                word1 = load<U32>(value3, 0);
            } while (value8 < load<F64>(word1, 40));
        done25:;
            store<U32>(arg3, 0, value6);
        }
        value3 = arg1;
        value4 = value3 + 4u;
        word0 = value4;
    } while (word0 <= value5);
done2:;
}

// 原函式 1815
void recordwriters1815(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, decimal0;
    value9 = load<U32>(arg2, 72);
    if (value9) {
        do {
            value4 = load<U32>(value9, 0);
            value9 = load<U32>(value9, 4);
            if (arg1 == value4) goto done4;
            if (load<U8>(value4, 148)) goto done4;
            value5 = load<U32>(arg2, 72);
            word0 = 0u;
            if (!load<U8>(arg2, 145)) goto done5;
            if (value5) {
                value10 = load<F64>(arg2, 56);
                value11 = load<F64>(arg2, 24);
                value6 = 0u;
                value3 = value5;
                value7 = 0u;
                do {
                    value8 = load<U32>(value3, 0);
                    if (value4 != value8) {
                        value12 = load<F64>(value8, 120);
                        value13 = load<F64>(value8, 128);
                        value7 = U32(value7 | U32(((value12 - value10) * (value13 - value10)) <= 0.0));
                        value6 = U32(value6 | U32(((value12 - value11) * (value13 - value11)) <= 0.0));
                    }
                    value3 = load<U32>(value3, 4);
                } while (value3);
                word0 = 0u;
                if (((value6 & value7) & 1u)) goto done5;
            }
            store<U8>(arg2, 32, 0u);
            store<U64>(arg2, 24, 13830554455654793216ull);
            store<U8>(arg2, 145, 0u);
            store<U64>(arg2, 16, 9221120237041090560ull);
            store<U8>(arg2, 64, 0u);
            store<U64>(arg2, 56, 13830554455654793216ull);
            store<U64>(arg2, 8, 9221120237041090560ull);
            store<U64>(arg2, 48, 9221120237041090560ull);
            store<U64>(arg2, 40, 9221120237041090560ull);
            word0 = 0u;
        done5:;
            value3 = word0;
            do {
                value6 = value3;
                value3 = value5;
                if (!value3) goto done9;
                value5 = load<U32>(value3, 4);
            } while (load<U32>(value3, 0) != value4);
            if (value6) {
                store<U32>(value6, 4, value5);
                goto done9;
            }
            store<U32>(arg2, 72, value5);
        done9:;
            value5 = load<U32>(value4, 72);
            word0 = 0u;
            if (!load<U8>(value4, 145)) goto done12;
            if (value5) {
                value10 = load<F64>(value4, 56);
                value11 = load<F64>(value4, 24);
                value6 = 0u;
                value3 = value5;
                value7 = 0u;
                do {
                    value8 = load<U32>(value3, 0);
                    if (arg2 != value8) {
                        value12 = load<F64>(value8, 120);
                        value13 = load<F64>(value8, 128);
                        value7 = U32(value7 | U32(((value12 - value10) * (value13 - value10)) <= 0.0));
                        value6 = U32(value6 | U32(((value12 - value11) * (value13 - value11)) <= 0.0));
                    }
                    value3 = load<U32>(value3, 4);
                } while (value3);
                word0 = 0u;
                if (((value6 & value7) & 1u)) goto done12;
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
        done12:;
            value3 = word0;
            do {
                value6 = value3;
                value3 = value5;
                if (!value3) goto done4;
                value5 = load<U32>(value3, 4);
            } while (load<U32>(value3, 0) != arg2);
            if (value6) {
                store<U32>(value6, 4, value5);
                goto done4;
            }
            store<U32>(value4, 72, value5);
            if (value5) goto done4;
            if (load<F64>(value4, 120) == 0.0) {
                store<U8>(arg3, 1060, 1u);
            }
            if (load<F64>(value4, 128) == 1.0) {
                store<U8>(arg3, 1061, 1u);
            }
            value3 = load<U32>(value4, 80);
            value5 = load<U32>(value4, 76);
            if (value5) {
                store<U32>(value5, 80, value3);
                if (!value3) goto done20;
                store<U32>(value3, 76, value5);
                decimal0 = load<F64>(value3, 120);
                if (!U32(decimal0 > load<F64>(value3, 128))) goto done20;
                goto done4;
            }
            store<U32>(arg3, 1044, value3);
            if (!value3) goto done20;
            store<U32>(value3, 76, 0u);
        done20:;
            value3 = load<U32>(arg3, 1056);
            store<U32>(arg3, 1056, (value3 - 1u));
            if (S32(value3) <= 0) goto done4;
            store<U32>(value4, 80, load<U32>(arg3, 1052));
            store<U32>(arg3, 1052, value4);
            store<U8>(value4, 148, 1u);
        done4:;
        } while (value9);
    }
}

// 原函式 1823
void recordwriters1823(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0;
    arg1 = arg1 + 8u;
    value3 = (arg2 ^ 2u) - arg2;
    store<U32>(arg3, 4, (arg1 + ((value3 & ((value3 ^ 4294967295u) >> 2)) << 4)));
    arg2 = (arg2 ^ 1u) - arg2;
    store<U32>(arg3, 0, (arg1 + ((arg2 & ((arg2 ^ 4294967295u) >> 2)) << 4)));
}

// 原函式 1827
U32 recordwriters1827(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, decimal0, decimal1;
    F64 magnitude3;
    F64 magnitude6;
    F64 magnitude9;
    F64 decimal2;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude4;
    F64 magnitude5;
    F64 magnitude7;
    F64 magnitude8;
    U32 value19 = 0, word1, word2;
    value3 = load<F64>(arg1, 8);
    value4 = load<F64>(arg1, 24);
    value13 = value3 - value4;
    value11 = load<F64>(arg1, 32);
    value5 = load<F64>(arg1, 16);
    value7 = value11 - value5;
    value16 = value13 * value7;
    value14 = load<F64>(arg1, 40);
    value8 = value14 - value4;
    value6 = load<F64>(arg1, 0);
    value15 = value6 - value5;
    value18 = value8 * value15;
    value10 = value16 - value18;
    value19 = __builtin_fabs(value10) < 1.1920928955078125e-07;
    if (value19) goto done3;
    decimal2 = (load<F64>(arg2, 8) - value4) * value7;
    value12 = decimal2 - (value8 * (load<F64>(arg2, 0) - value5));
    word1 = (value10 * value12) > 0.0;
    magnitude = __builtin_fabs(value12);
    word2 = magnitude < 8.881784197001252e-16;
    if ((word2 ? 0u : word1)) goto done3;
    decimal2 = (load<F64>(arg2, 24) - value4) * value7;
    value12 = decimal2 - (value8 * (load<F64>(arg2, 16) - value5));
    word1 = (value10 * value12) > 0.0;
    magnitude2 = __builtin_fabs(value12);
    word2 = magnitude2 < 8.881784197001252e-16;
    if ((word2 ? 0u : word1)) goto done3;
    arg1 = 0u;
    decimal1 = (load<F64>(arg2, 40) - value4) * value7;
    value7 = decimal1 - (value8 * (load<F64>(arg2, 32) - value5));
    if (!U32((value10 * value7) > 0.0)) goto done2;
    magnitude3 = __builtin_fabs(value7);
    if (magnitude3 < 8.881784197001252e-16) goto done2;
done3:;
    value10 = value4 - value3;
    value7 = value11 - value6;
    value8 = value14 - value3;
    value12 = value5 - value6;
    value9 = (value10 * value7) - (value8 * value12);
    if (__builtin_fabs(value9) < 1.1920928955078125e-07) goto done4;
    value19 = 0u;
    decimal2 = (load<F64>(arg2, 8) - value3) * value7;
    value17 = decimal2 - (value8 * (load<F64>(arg2, 0) - value6));
    word1 = (value9 * value17) > 0.0;
    magnitude4 = __builtin_fabs(value17);
    word2 = magnitude4 < 8.881784197001252e-16;
    if ((word2 ? 0u : word1)) goto done4;
    decimal2 = (load<F64>(arg2, 24) - value3) * value7;
    value17 = decimal2 - (value8 * (load<F64>(arg2, 16) - value6));
    word1 = (value9 * value17) > 0.0;
    magnitude5 = __builtin_fabs(value17);
    word2 = magnitude5 < 8.881784197001252e-16;
    if ((word2 ? 0u : word1)) goto done4;
    decimal0 = value9;
    decimal1 = (load<F64>(arg2, 40) - value3) * value7;
    value9 = decimal1 - (value8 * (load<F64>(arg2, 32) - value6));
    if (!U32((decimal0 * value9) > 0.0)) {
        return 0u;
    }
    arg1 = 0u;
    magnitude6 = __builtin_fabs(value9);
    if (magnitude6 < 8.881784197001252e-16) goto done2;
done4:;
    value9 = value18 - value16;
    if (!U32(__builtin_fabs(value9) < 1.1920928955078125e-07)) {
        arg1 = 0u;
        decimal2 = (load<F64>(arg2, 8) - value4) * value15;
        value3 = decimal2 - (value13 * (load<F64>(arg2, 0) - value5));
        word1 = (value9 * value3) > 0.0;
        magnitude7 = __builtin_fabs(value3);
        word2 = magnitude7 < 8.881784197001252e-16;
        if ((word2 ? 0u : word1)) goto done6;
        decimal2 = (load<F64>(arg2, 24) - value4) * value15;
        value3 = decimal2 - (value13 * (load<F64>(arg2, 16) - value5));
        word1 = (value9 * value3) > 0.0;
        magnitude8 = __builtin_fabs(value3);
        word2 = magnitude8 < 8.881784197001252e-16;
        if ((word2 ? 0u : word1)) goto done6;
        decimal1 = (load<F64>(arg2, 40) - value4) * value15;
        value3 = decimal1 - (value13 * (load<F64>(arg2, 32) - value5));
        if (!U32((value9 * value3) > 0.0)) goto done2;
        magnitude9 = __builtin_fabs(value3);
        if (!U32(magnitude9 < 8.881784197001252e-16)) goto done6;
        goto done2;
    }
    arg1 = 0u;
    if (!value19) goto done6;
    arg1 = 1u;
    value5 = load<F64>(arg2, 0);
    decimal0 = value5;
    value4 = load<F64>(arg2, 8);
    if (U32(decimal0 == value6) & U32(value4 == value3)) goto done6;
    if (U32(value5 == value11) & U32(value4 == value14)) goto done6;
    value9 = load<F64>(arg2, 32);
    decimal0 = value9;
    value15 = load<F64>(arg2, 40);
    if (U32(decimal0 == value6) & U32(value15 == value3)) goto done6;
    if (U32(value9 == value11) & U32(value14 == value15)) goto done6;
    value14 = (value7 * value7) + (value8 * value8);
    value5 = value5 - value6;
    value4 = value4 - value3;
    value11 = (value12 * value5) + (value4 * value10);
    value4 = (value7 * value5) + (value4 * value8);
    value5 = (value7 * value12) + (value8 * value10);
    value13 = (value14 * value11) - (value4 * value5);
    value16 = (value12 * value12) + (value10 * value10);
    value11 = (value16 * value4) - (value11 * value5);
    value4 = (value14 * value16) - (value5 * value5);
    if (value4 >= 0.0) {
        if (!U32(value11 >= 0.0)) goto done9;
        if (!U32(value13 >= 0.0)) goto done9;
        if (!U32((value11 + value13) < value4)) goto done9;
        goto done8;
    }
    if (!U32(value11 <= 0.0)) goto done9;
    if (!U32(value13 <= 0.0)) goto done9;
    if ((value11 + value13) > value4) goto done8;
done9:;
    value6 = value9 - value6;
    value3 = value15 - value3;
    value10 = (value12 * value6) + (value3 * value10);
    value6 = (value7 * value6) + (value3 * value8);
    value5 = -value5;
    value3 = (value14 * value10) + (value6 * value5);
    value6 = (value16 * value6) + (value10 * value5);
    if (value4 >= 0.0) {
        if (!U32(value6 >= 0.0)) goto done6;
        if (!U32(value3 >= 0.0)) goto done6;
        if ((value6 + value3) < value4) goto done8;
        goto done6;
    }
    if (!U32(value6 <= 0.0)) goto done6;
    if (!U32(value3 <= 0.0)) goto done6;
    if (!U32((value6 + value3) > value4)) goto done6;
done8:;
    arg1 = 0u;
done6:;
    store<U8>(arg3, 0, arg1);
    arg1 = 1u;
done2:;
    return arg1;
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2209
void recordwriters2209(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, real1, real2;
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    value6 = load<U32>(arg1, 0);
    value7 = load<U32>(value6, 0);
    word0 = value7;
    value7 = load<U32>(value7, 0) + 1u;
    store<U32>(word0, 0, value7);
    value7 = load<U32>(value6, 4) + (value7 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(value7, 32, load<U64>(value8, 8));
    store<U64>(value7, 24, load<U64>(value8, 0));
    value2 = paths389(arg2);
    value3 = load<F32>(arg2, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    value7 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(arg2, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(value7, 60, value4);
    store<F32>(value7, 52, value4);
    store<F32>(value7, 44, value4);
    word0 = value7;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(value7, 48, value2);
    store<F32>(value7, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184872u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done4;
    }
    word2 = 2147483648u;
done4:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184876u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done6;
    }
    word2 = 2147483648u;
done6:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184880u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done8;
    }
    word2 = 2147483648u;
done8:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184884u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done10;
    }
    word2 = 2147483648u;
done10:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184888u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done12;
    }
    word2 = 2147483648u;
done12:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184892u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done14;
    }
    word2 = 2147483648u;
done14:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(5184896u, 0);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value6, 4) + (arg2 * 40u);
    value8 = load<U32>(value6, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    value2 = paths389(value7);
    value3 = load<F32>(value7, 40);
    word0 = load<U32>(value6, 4);
    word1 = load<U32>(value6, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value7, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg2, 60, value4);
    store<F32>(arg2, 52, value4);
    store<F32>(arg2, 44, value4);
    word0 = arg2;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done16;
    }
    word2 = 2147483648u;
done16:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg2, 48, value2);
    store<F32>(arg2, 40, value2);
    arg2 = load<U32>(value6, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value4));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value4));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value4));
    value3 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value2 > value3) ? value2 : value3));
    arg2 = load<U32>(value6, 8);
    real1 = load<F32>(arg2, 4) - value4;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value4;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value6 = load<U32>(5184900u, 0);
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    value7 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(value7, 8));
    store<U64>(arg1, 24, load<U64>(value7, 0));
    value2 = paths389(value6);
    value3 = load<F32>(value6, 40);
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value5 = load<F32>(value6, 44);
    value4 = F32((F64(value5) * 1.4));
    store<F32>(arg1, 60, value4);
    store<F32>(arg1, 52, value4);
    store<F32>(arg1, 44, value4);
    word0 = arg1;
    real1 = value2;
    value2 = value5 * value3;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done18;
    }
    word2 = 2147483648u;
done18:;
    value2 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value2);
    store<F32>(arg1, 48, value2);
    store<F32>(arg1, 40, value2);
    arg1 = load<U32>(arg2, 12);
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + value4));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + value4));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + value4));
    value3 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value2 > value3) ? value2 : value3));
    value3 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value2 > value3) ? value2 : value3));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) - value4;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value4;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 2212
void recordwriters2212(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 word3;
    F64 decimal0, decimal1, decimal3;
    if (arg4 != 2u) {
        if (S32(arg4) <= 8) {
            if (arg1 == arg2) goto done2;
            arg3 = load<U32>(arg3, 0);
            store<U32>(arg5, 0, load<U32>(arg1, 0));
            value5 = arg1 + 4u;
            word0 = value5;
            if (word0 == arg2) goto done2;
            value6 = load<U32>(arg3, 0) + 10824u;
            arg1 = arg5;
            do {
                arg3 = arg1 + 4u;
                arg4 = load<U32>(value5, 0);
                decimal0 = load<F64>((value6 + (arg4 << 3)), 0u);
                value7 = load<U32>(arg1, 0);
                if (decimal0 < (load<F64>((value6 + (value7 << 3)), 0u))) {
                    store<U32>(arg1, 4, value7);
                    word0 = arg5;
                    if (arg1 == arg5) goto done9;
                    do {
                        word0 = arg1;
                        word1 = value6 + (load<U32>(value5, 0) << 3);
                        decimal1 = load<F64>(word1, 0);
                        arg4 = arg1 - 4u;
                        value7 = load<U32>(arg4, 0);
                        if (!U32(decimal1 < (load<F64>((value6 + (value7 << 3)), 0u)))) goto done9;
                        store<U32>(arg1, 0, value7);
                        arg1 = arg4;
                        word0 = arg1;
                    } while (word0 != arg5);
                    word0 = arg5;
                done9:;
                    store<U32>(word0, 0, load<U32>(value5, 0));
                    goto done7;
                }
                store<U32>(arg3, 0, arg4);
            done7:;
                arg1 = arg3;
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != arg2);
            goto done2;
        }
        value6 = arg4 >> 1;
        value7 = value6 << 2;
        value5 = arg1 + value7;
        recordwriters965(arg1, value5, arg3, value6, arg5, value6);
        arg4 = arg4 - value6;
        recordwriters965(value5, arg2, arg3, arg4, (arg5 + value7), arg4);
        arg3 = load<U32>(arg3, 0);
        arg4 = value5;
        do {
            if (arg2 == arg4) {
                if (arg1 == value5) goto done2;
                do {
                    store<U32>(arg5, 0, load<U32>(arg1, 0));
                    arg5 = arg5 + 4u;
                    arg1 = arg1 + 4u;
                    word0 = arg1;
                } while (word0 != value5);
                goto done2;
            }
            value6 = load<U32>(arg3, 0) + 10824u;
            value7 = load<U32>(arg4, 0);
            decimal0 = load<F64>((value6 + (value7 << 3)), 0u);
            value8 = load<U32>(arg1, 0);
            if (decimal0 < (load<F64>((value6 + (value8 << 3)), 0u))) {
                store<U32>(arg5, 0, value7);
                arg4 = arg4 + 4u;
                goto done14;
            }
            store<U32>(arg5, 0, value8);
            arg1 = arg1 + 4u;
        done14:;
            arg5 = arg5 + 4u;
        } while (arg1 != value5);
        goto done3;
    }
    arg2 = arg2 - 4u;
    arg4 = load<U32>(arg2, 0);
    value5 = load<U32>(arg1, 0);
    word3 = load<U32>(arg3, 0);
    arg3 = load<U32>(word3, 0) + 10824u;
    decimal3 = load<F64>((arg3 + (arg4 << 3)), 0u);
    arg3 = decimal3 < (load<F64>((arg3 + (value5 << 3)), 0u));
    store<U32>(arg5, 0, (arg3 ? arg4 : value5));
    store<U32>(arg5, 4, (load<U32>((arg3 ? arg1 : arg2), 0u)));
    goto done2;
done3:;
    if (arg2 == arg4) goto done2;
    do {
        store<U32>(arg5, 0, load<U32>(arg4, 0));
        arg5 = arg5 + 4u;
        arg4 = arg4 + 4u;
        word0 = arg4;
    } while (word0 != arg2);
done2:;
}

// 原函式 2214
void recordwriters2214(U32 input) {
    U32 value1 = 0, word0;
    value1 = input + 120u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1560u));
    word0 = owners370((input + 904u));
    word0 = owners370(value1);
}

// 原函式 2215
void recordwriters2215(U32 input) {
    U32 word0;
    store<U32>(input, 88, 4428312u);
    word0 = owners370((input + 1528u));
    word0 = owners370((input + 872u));
    word0 = owners370((input + 88u));
}

// 原函式 2216
void recordwriters2216(U32 input) {
    U32 value1 = 0, word0;
    value1 = input + 96u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1536u));
    word0 = owners370((input + 880u));
    word0 = owners370(value1);
}

// 原函式 2217
void recordwriters2217(U32 input) {
    U32 value1 = 0, word0;
    value1 = input + 112u;
    store<U32>(value1, 0, 4428312u);
    word0 = owners370((input + 1552u));
    word0 = owners370((input + 896u));
    word0 = owners370(value1);
}

// 原函式 2226
void recordwriters2226(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    if (load<U8>(5692300u, 0)) goto done2;
    value3 = load<U32>(5692136u, 0);
    value5 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 8);
    value13 = load<F32>(arg2, 12);
    store<F32>(value2, 12, (__builtin_wasm_max_f32((value13 + -20.0f), 0.0f)));
    value10 = __builtin_wasm_max_f32((value6 + -20.0f), 0.0f);
    store<F32>(value2, 8, value10);
    store<F32>(value2, 4, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    maximum = __builtin_wasm_max_f32((value5 + -20.0f), 0.0f);
    store<F32>(value2, 0, maximum);
    value4 = value2 + 40u;
    browserhooks723(value4, (value3 + 8u), value2);
    value19 = load<F32>(value2, 40);
    value20 = load<F32>(value2, 48);
    value15 = load<F32>(value2, 52);
    value21 = load<F32>(value2, 56);
    value7 = load<F32>(value2, 44);
    arg2 = load<U32>(5692144u, 0);
    value9 = load<F32>(value2, 60) + 20.0f;
    maximum2 = __builtin_wasm_max_f32((value13 - value9), 0.0f);
    store<F32>(value2, 36, maximum2);
    value16 = value7 + 20.0f;
    maximum3 = __builtin_wasm_max_f32((value8 - value16), 0.0f);
    store<F32>(value2, 28, maximum3);
    store<F32>(value2, 32, (U32(value6 < 400.0f) ? value6 : 400.0f));
    store<F32>(value2, 24, (U32(value5 < 400.0f) ? value5 : 400.0f));
    value3 = value2 + 24u;
    recordwriters1212(value4, arg2, value3);
    store<F32>(value2, 56, value6);
    value7 = load<F32>(value2, 48);
    value7 = U32(value7 < 400.0f) ? value7 : 400.0f;
    value17 = U32(value5 < value7) ? value7 : value5;
    store<F32>(value2, 48, value17);
    store<U64>(value2, 16, load<U64>(value2, 56));
    store<U64>(value2, 8, load<U64>(value2, 48));
    store<F32>(value2, 40, value5);
    store<U64>(value2, 0, load<U64>(value2, 40));
    value22 = load<F32>(value2, 52);
    value18 = load<F32>(value2, 44);
    arg2 = load<U32>(5692148u, 0);
    value23 = load<F32>(value2, 60);
    value7 = __builtin_wasm_max_f32((maximum2 - value23), 0.0f);
    store<F32>(value2, 36, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<F32>(value2, 32, value10);
    value10 = __builtin_wasm_max_f32((maximum3 - value18), 0.0f);
    store<F32>(value2, 28, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    store<F32>(value2, 24, maximum);
    recordwriters1459(value4, (arg2 + 8u), value3);
    store<F32>(5692232u, 0, maximum2);
    store<F32>(5692228u, 0, value6);
    store<F32>(5692224u, 0, maximum3);
    store<F32>(5692220u, 0, value5);
    store<F32>(5692216u, 0, value9);
    value11 = value21 + 20.0f;
    store<F32>(5692212u, 0, value11);
    value15 = value15 + 20.0f;
    store<F32>(5692208u, 0, value15);
    value12 = value20 + 20.0f;
    store<F32>(5692204u, 0, value12);
    store<F32>(5692200u, 0, value16);
    value14 = value19 + 20.0f;
    store<F32>(5692196u, 0, value14);
    store<F32>(5692192u, 0, value13);
    store<F32>(5692188u, 0, value6);
    store<F32>(5692184u, 0, value8);
    store<F32>(5692180u, 0, value5);
    store<F32>(5692176u, 0, ((value23 + (value9 + 0.0f)) + value7));
    value8 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(5692172u, 0, (U32(value6 > value8) ? value6 : value8));
    value13 = U32(value7 > value10) ? value7 : value10;
    store<F32>(5692168u, 0, ((value22 + (value15 + 0.0f)) + value13));
    value8 = U32(value5 < value6) ? value6 : value5;
    value9 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value9 = U32(value9 < value17) ? value17 : value9;
    store<F32>(5692164u, 0, (U32(value8 > value9) ? value8 : value9));
    store<F32>(5692160u, 0, ((value18 + (value16 + 0.0f)) + value10));
    value9 = U32(value14 > 0.0f) ? value14 : 0.0f;
    store<F32>(5692156u, 0, (U32(value5 > value9) ? value5 : value9));
    arg2 = U32(load<U8>(5692300u, 0));
    store<F32>(5692260u, 0, value5);
    store<F32>(5692264u, 0, value10);
    store<F32>(5692268u, 0, value6);
    store<F32>(5692272u, 0, value7);
    store<F32>(5692276u, 0, value5);
    store<F32>(5692280u, 0, value10);
    store<F32>(5692284u, 0, value8);
    store<F32>(5692288u, 0, value13);
    store<F32>(5692292u, 0, value6);
    store<F32>(5692296u, 0, value7);
    store<U64>(5692252u, 0, load<U64>(value2, 16));
    store<U64>(5692244u, 0, load<U64>(value2, 8));
    store<U64>(5692236u, 0, load<U64>(value2, 0));
    if (arg2) goto done2;
    store<U8>(5692300u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5692172u, 0));
    store<U64>(arg1, 8, load<U64>(5692164u, 0));
    store<U64>(arg1, 0, load<U64>(5692156u, 0));
    clientmem::popframe(value2, 64);
}

// 原函式 2236
void recordwriters2236(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 maximum;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, real1;
    F32 maximum2;
    U64 value14 = 0;
    frame = clientmem::pushframe(128);
    if (load<U8>(5188888u, 0)) goto done2;
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    arg2 = frame + 104u;
    buffers2211(arg2, (frame + 72u));
    real1 = load<F32>(frame, 80);
    value7 = load<F32>(frame, 120);
    value4 = __builtin_wasm_max_f32((real1 - value7), 0.0f);
    store<F32>(frame, 80, value4);
    store<U64>(frame, 48, load<U64>(frame, 120));
    store<U64>(frame, 40, load<U64>(frame, 112));
    value14 = load<U64>(frame, 80);
    maximum = __builtin_wasm_max_f32((value4 + -10.0f), 0.0f);
    store<F32>(frame, 80, maximum);
    store<U64>(frame, 24, value14);
    store<U64>(frame, 32, load<U64>(frame, 104));
    real1 = load<F32>(frame, 72);
    value9 = load<F32>(frame, 104);
    value4 = __builtin_wasm_max_f32((real1 - value9), 0.0f);
    store<F32>(frame, 72, value4);
    store<U64>(frame, 16, load<U64>(frame, 72));
    maximum2 = __builtin_wasm_max_f32((value4 + -10.0f), 0.0f);
    store<F32>(frame, 72, maximum2);
    value11 = load<F32>(frame, 112);
    value4 = load<F32>(frame, 108);
    value5 = load<F32>(frame, 116);
    value6 = load<F32>(frame, 124);
    store<U64>(frame, 8, load<U64>(frame, 80));
    store<U64>(frame, 0, load<U64>(frame, 72));
    value12 = load<F32>(frame, 76);
    value13 = load<F32>(frame, 84);
    real1 = (__builtin_wasm_max_f32((maximum + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 96, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((maximum2 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 88, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value13 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 100, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value12 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 92, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1502(arg2, (frame + 88u));
    store<U64>(5188768u, 0, load<U64>(frame, 56));
    store<U64>(5188776u, 0, load<U64>(value3, 0));
    value8 = (load<F32>(frame, 120) + 20.0f) + 10.0f;
    store<F32>(5188760u, 0, (((value7 + 0.0f) + 10.0f) + value8));
    value10 = (load<F32>(frame, 112) + 20.0f) + 10.0f;
    store<F32>(5188752u, 0, (((value11 + 0.0f) + 10.0f) + value10));
    real1 = (value9 + 0.0f) + 10.0f;
    value9 = (load<F32>(frame, 104) + 20.0f) + 10.0f;
    store<F32>(5188744u, 0, (real1 + value9));
    value7 = (load<F32>(frame, 124) + 20.0f) + 10.0f;
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(5188764u, 0, (U32(value6 < value7) ? value7 : value6));
    value6 = (load<F32>(frame, 116) + 20.0f) + 10.0f;
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(5188756u, 0, (U32(value5 < value6) ? value6 : value5));
    value5 = (load<F32>(frame, 108) + 20.0f) + 10.0f;
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(5188748u, 0, (U32(value4 < value5) ? value5 : value4));
    arg2 = U32(load<U8>(5188888u, 0));
    store<U64>(5188800u, 0, load<U64>(frame, 48));
    store<U64>(5188792u, 0, load<U64>(frame, 40));
    store<U64>(5188784u, 0, load<U64>(frame, 32));
    store<U64>(5188816u, 0, load<U64>(frame, 24));
    store<U64>(5188808u, 0, load<U64>(frame, 16));
    store<U64>(5188840u, 0, 1092616192ull);
    store<U64>(5188832u, 0, 1092616192ull);
    store<U64>(5188824u, 0, 1092616192ull);
    store<U64>(5188856u, 0, load<U64>(frame, 8));
    store<U64>(5188848u, 0, load<U64>(frame, 0));
    store<F32>(5188884u, 0, value7);
    store<F32>(5188880u, 0, value8);
    store<F32>(5188876u, 0, value6);
    store<F32>(5188872u, 0, value10);
    store<F32>(5188868u, 0, value5);
    store<F32>(5188864u, 0, value9);
    if (arg2) goto done2;
    store<U8>(5188888u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5188760u, 0));
    store<U64>(arg1, 8, load<U64>(5188752u, 0));
    store<U64>(arg1, 0, load<U64>(5188744u, 0));
    clientmem::popframe(frame, 128);
}

// 原函式 2241
void recordwriters2241(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, word0, word1;
    F64 value4 = 0, value5 = 0;
    frame = clientmem::pushframe(32);
    word1 = load<U32>(input, 0);
    value1 = load<U32>(word1, 0);
    store<U64>(frame, 24, (load<U64>((value1 + 16u), 0u)));
    store<U64>(frame, 16, load<U64>(value1, 8));
    store<U64>(frame, 8, load<U64>(value1, 0));
    store<U8>(value1, 48, 1u);
    store<U64>(value1, 16, 0ull);
    store<U64>(value1, 8, 4575657221408423936ull);
    store<U64>(value1, 0, 1065353216ull);
    value4 = load<F64>(value1, 168);
    word0 = load<U32>(input, 0);
    value3 = load<U32>(word0, 0);
    value5 = load<F64>(value3, 168) * 0.85;
    const F64 minimum = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum;
    store<F64>(value3, 168, value5);
    setopacity(load<U32>(value3, 228), F32(value5));
    word0 = load<U32>(input, 4);
    value3 = load<U32>(word0, 0);
    if (load<U32>(value3, 228) != 4294967295u) {
        word0 = load<U32>(input, 0);
        input = load<U32>(word0, 0);
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasorigin(word0, load<U32>(value3, 228));
        store<F64>(value3, 208, clockms());
    }
    const F64 minimum2 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum2;
    store<F64>(value1, 168, value4);
    setopacity(load<U32>(value1, 228), F32(value4));
    store<U64>(value1, 16, load<U64>(frame, 24));
    store<U64>(value1, 8, load<U64>(frame, 16));
    store<U64>(value1, 0, load<U64>(frame, 8));
    store<U8>(value1, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2246
void recordwriters2246(U32 input) {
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
    switch ((load<U32>(value3, 204) - 1u)) {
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

// 原函式 2247
void recordwriters2247(U32 arg1, U32 arg2) {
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
    switch ((load<U32>(value5, 204) - 1u)) {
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

// 原函式 2254
void recordwriters2254(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 real1;
    U32 value9 = 0, value10 = 0, word0;
    value9 = arg2 + 1720u;
    if (load<U8>(arg2, 1864)) goto done2;
    value5 = load<F32>(arg3, 12);
    value4 = load<F32>(arg3, 8);
    value8 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 0);
    arg3 = 1u;
    value7 = load<F32>(arg2, 964);
    if (!U32(F64(value7) < 0.0001)) {
        word0 = (U32(load<U8>(arg2, 960)) << 8) | 75u;
        word0 = recordwriters1221(word0);
        value3 = value7 * 60.0f;
        arg3 = U32(!load<U8>(arg2, 1864));
    }
    store<U32>(arg2, 1860, 1103101952u);
    store<U32>(arg2, 1852, 1103101952u);
    store<U32>(arg2, 1844, 1103101952u);
    store<F32>(arg2, 1832, value4);
    store<F32>(arg2, 1824, value6);
    store<U64>(arg2, 1816, 4656722014701092864ull);
    store<U64>(arg2, 1808, 4656722014701092864ull);
    store<U64>(arg2, 1800, 4656722014701092864ull);
    store<F32>(arg2, 1792, value4);
    store<F32>(arg2, 1784, value6);
    store<U64>(arg2, 1776, 4795207704359206912ull);
    store<F32>(arg2, 1756, value5);
    store<F32>(arg2, 1752, value4);
    store<F32>(arg2, 1748, value8);
    store<F32>(arg2, 1744, value6);
    store<U32>(arg2, 1740, 1120272384u);
    maximum = __builtin_wasm_max_f32((value5 + -70.0f), 0.0f);
    store<F32>(arg2, 1796, maximum);
    value3 = (U32(value3 > 60.0f) ? value3 : 60.0f) + 10.0f;
    store<F32>(arg2, 1772, value3);
    store<F32>(arg2, 1768, value3);
    store<F32>(arg2, 1764, value3);
    store<F32>(arg2, 1760, value3);
    real1 = value4;
    value4 = load<F32>(arg2, 1008);
    value10 = value4 < 0.0f;
    value5 = value10 ? real1 : value4;
    store<F32>(arg2, 1856, value5);
    value4 = value10 ? value6 : value4;
    store<F32>(arg2, 1848, value4);
    store<F32>(arg2, 1840, value4);
    store<F32>(arg2, 1836, (__builtin_wasm_max_f32((maximum + -5.0f), 0.0f)));
    value6 = __builtin_wasm_max_f32((value8 - value3), 0.0f);
    store<F32>(arg2, 1788, value6);
    store<F32>(arg2, 1736, (U32(value5 > 70.0f) ? value5 : 70.0f));
    value5 = ((value3 + 0.0f) + 5.0f) + 24.0f;
    store<F32>(arg2, 1732, value5);
    store<F32>(arg2, 1724, value5);
    store<F32>(arg2, 1828, (__builtin_wasm_max_f32((value6 + -5.0f), 0.0f)));
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value3 < value4) ? value4 : value3;
    store<F32>(arg2, 1728, value3);
    store<F32>(arg2, 1720, value3);
    if (!arg3) goto done2;
    store<U8>(arg2, 1864, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value9, 0));
    store<U64>(arg1, 16, load<U64>(value9, 16));
    store<U64>(arg1, 8, load<U64>(value9, 8));
}

// 原函式 2257
U32 recordwriters2257(U32 input) {
    U32 value1 = 0, value2 = 0;
    value1 = 1u;
    value2 = load<U8>(input, 0);
    if (load<U8>((value2 + 4643888u), 0u)) goto done3;
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value2 * 40u) + 5650824u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done7;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done7;
    strings394();
    clientstate::discoveryloaded::set(1u);
done7:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650828u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done9;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done9;
    strings394();
    clientstate::discoveryloaded::set(1u);
done9:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650832u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done11;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done11;
    strings394();
    clientstate::discoveryloaded::set(1u);
done11:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650836u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done13;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done13;
    strings394();
    clientstate::discoveryloaded::set(1u);
done13:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650840u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done15;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done15;
    strings394();
    clientstate::discoveryloaded::set(1u);
done15:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650844u), 0u))) goto done2;
    }
    value1 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done17;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done17;
    strings394();
    clientstate::discoveryloaded::set(1u);
done17:;
    if (clientstate::discoveryactive::get()) {
        if ((load<U32>(((value1 * 40u) + 5650848u), 0u))) goto done2;
    }
    value2 = U32(load<U8>(input, 0));
    if (clientstate::discoveryinit::get()) goto done19;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done19;
    strings394();
    clientstate::discoveryloaded::set(1u);
done19:;
    value1 = 0u;
    if (!clientstate::discoveryactive::get()) goto done3;
    if ((load<U32>(((value2 * 40u) + 5650852u), 0u))) goto done2;
done3:;
    return value1;
done2:;
    store<U8>((U32(load<U8>(input, 0)) + 4643888u), 0u, 1u);
    return 1u;
}

// 原函式 2259
void recordwriters2259(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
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
    value3 = arg2 & 255u;
    word0 = arg1;
    arg2 = load<U8>(arg3, 6);
    if (arg2) {
        value3 = value9 + (value3 * 8384u);
        arg2 = value3 + (arg2 * 8384u);
        value4 = arg3 + 8u;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word1 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 + 8384u;
            value3 = value3 + 8384u;
            word1 = value3;
        } while (word1 != arg2);
        value4 = U32(load<U8>(arg3, 6));
        word1 = load<U8>(arg1, 6);
        goto done5;
    }
    word1 = value3;
done5:;
    actions893(word0, word1, value4);
    value7 = U32(load<U8>(arg1, 6)) - 1u;
    store<U8>(arg1, 6, value7);
    value5 = load<U32>(arg1, 0);
    arg2 = load<U8>(value5, 6);
    word0 = arg2;
    value6 = load<U8>(arg1, 4);
    if (word0 > value6) {
        value8 = value5 + 8u;
        arg2 = value8 + (arg2 * 8384u);
        value3 = arg2 - 8384u;
        store<U8>(arg2, 0, U32(load<U8>(value3, 0)));
        store<U8>(arg2, 8, U32(load<U8>(value3, 8)));
        word0 = buffers550((arg2 + 24u), (arg2 - 8360u));
        value4 = load<U8>(value5, 6);
        value3 = value4 - 1u;
        if (value6 < value3) {
            do {
                arg2 = value8 + (value3 * 8384u);
                word0 = indirect384((arg2 + 7048u));
                word0 = indirect384((arg2 + 6048u));
                word0 = indirect384((arg2 + 5048u));
                word0 = indirect384((arg2 + 4048u));
                word0 = indirect384((arg2 + 3048u));
                word0 = indirect384((arg2 + 2048u));
                word0 = indirect384((arg2 + 1048u));
                word0 = indirect384((arg2 + 48u));
                value4 = (value4 * 8384u) + value8;
                value10 = value4 - 16768u;
                store<U8>(arg2, 0, U32(load<U8>(value10, 0)));
                store<U8>(arg2, 8, U32(load<U8>(value10, 8)));
                word0 = buffers550((arg2 + 24u), (value4 - 16744u));
                value4 = value3;
                value3 = value4 - 1u;
                word0 = value3;
            } while (word0 > value6);
        }
        arg2 = value8 + (value6 * 8384u);
        word0 = indirect384((arg2 + 7048u));
        word0 = indirect384((arg2 + 6048u));
        word0 = indirect384((arg2 + 5048u));
        word0 = indirect384((arg2 + 4048u));
        word0 = indirect384((arg2 + 3048u));
        word0 = indirect384((arg2 + 2048u));
        word0 = indirect384((arg2 + 1048u));
        word0 = indirect384((arg2 + 48u));
    }
    arg2 = value5 + (value6 * 8384u);
    value3 = value9 + ((value7 & 255u) * 8384u);
    store<U8>(arg2, 8, U32(load<U8>(value3, 0)));
    store<U8>(arg2, 16, U32(load<U8>(value3, 8)));
    word0 = buffers550((arg2 + 32u), (value3 + 24u));
    arg2 = U32(load<U8>(value5, 6)) + 1u;
    store<U8>(value5, 6, arg2);
    if (load<U8>(value5, 7)) goto done10;
    value8 = value6 + 1u;
    word0 = value8;
    arg2 = arg2 & 255u;
    if (word0 >= arg2) goto done10;
    value5 = value5 + 25160u;
    value7 = (arg2 - value6) - 2u;
    value6 = ((value6 ^ 4294967295u) + arg2) & 3u;
    if (!value6) {
        value3 = arg2;
        goto done11;
    }
    value4 = 0u;
    do {
        value3 = arg2 - 1u;
        value10 = load<U32>((value5 + (value3 << 2)), 0u);
        store<U32>((value5 + (arg2 << 2)), 0u, value10);
        store<U8>(value10, 4, arg2);
        arg2 = value3;
        ++value4;
        word0 = value4;
    } while (word0 != value6);
done11:;
    if (value7 < 3u) goto done10;
    do {
        arg2 = value3 - 1u;
        value4 = value5 + (arg2 << 2);
        value6 = load<U32>(value4, 0);
        store<U32>((value5 + (value3 << 2)), 0u, value6);
        store<U8>(value6, 4, value3);
        word0 = value4;
        value4 = value3 - 2u;
        value6 = value5 + (value4 << 2);
        value7 = load<U32>(value6, 0);
        store<U32>(word0, 0, value7);
        store<U8>(value7, 4, arg2);
        word0 = value6;
        arg2 = value3 - 3u;
        value6 = value5 + (arg2 << 2);
        value7 = load<U32>(value6, 0);
        store<U32>(word0, 0, value7);
        store<U8>(value7, 4, value4);
        value3 = value3 - 4u;
        value4 = load<U32>((value5 + (value3 << 2)), 0u);
        store<U32>(value6, 0, value4);
        store<U8>(value4, 4, arg2);
    } while (S32(value3) > S32(value8));
done10:;
    arg2 = value9 + (U32(load<U8>(arg1, 6)) * 8384u);
    word0 = indirect384((arg2 + 7048u));
    word0 = indirect384((arg2 + 6048u));
    word0 = indirect384((arg2 + 5048u));
    word0 = indirect384((arg2 + 4048u));
    word0 = indirect384((arg2 + 3048u));
    word0 = indirect384((arg2 + 2048u));
    word0 = indirect384((arg2 + 1048u));
    word0 = indirect384((arg2 + 48u));
    arg2 = load<U32>(arg1, 0);
    value3 = U32(load<U8>(arg1, 4)) + 1u;
    store<U32>(((arg2 + (value3 << 2)) + 25160u), 0u, arg3);
    store<U32>(arg3, 0, arg2);
    store<U8>(arg3, 4, value3);
    if (!load<U8>(arg1, 7)) {
        value5 = arg3 + 25160u;
        value6 = arg1 + 25160u;
        value3 = 0u;
        do {
            arg2 = value3 + 1u;
            word1 = value6 + ((arg2 + U32(load<U8>(arg1, 6))) << 2);
            value4 = load<U32>(word1, 0);
            store<U32>((value5 + (value3 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value3);
            value4 = U32(value3 < U32(load<U8>(arg3, 6)));
            value3 = arg2;
        } while (value4);
    }
}

// 原函式 2261
void recordwriters2261(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    value3 = load<U8>(arg3, 6);
    if (S32(arg2) <= S32(value3)) {
        value5 = arg3 + 8u;
        value4 = value5 + (value3 * 8384u);
        value3 = value5 + ((value3 - arg2) * 8384u);
        value6 = value3 + (arg2 * 8384u);
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word0 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 + 8384u;
            value3 = value3 + 8384u;
            word0 = value3;
        } while (word0 != value6);
        value4 = load<U8>(arg3, 6);
        if (S32(value4) <= S32(arg2)) goto done5;
        value3 = value4 + (arg2 ^ 4294967295u);
        if (S32(value3) < 0) goto done5;
        value3 = value5 + (value3 * 8384u);
        value4 = ((value4 * 8384u) + value5) - 8384u;
        do {
            word0 = indirect384((value4 + 7048u));
            word0 = indirect384((value4 + 6048u));
            word0 = indirect384((value4 + 5048u));
            word0 = indirect384((value4 + 4048u));
            word0 = indirect384((value4 + 3048u));
            word0 = indirect384((value4 + 2048u));
            word0 = indirect384((value4 + 1048u));
            word0 = indirect384((value4 + 48u));
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word0 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 - 8384u;
            value3 = value3 - 8384u;
            word0 = value3;
        } while (word0 >= value5);
    done5:;
        value4 = U32(load<U8>(arg1, 4));
        value6 = load<U32>(arg1, 0);
        value7 = arg2 - 1u;
        value3 = value5 + (value7 * 8384u);
        word0 = indirect384((value3 + 7048u));
        word0 = indirect384((value3 + 6048u));
        word0 = indirect384((value3 + 5048u));
        word0 = indirect384((value3 + 4048u));
        word0 = indirect384((value3 + 3048u));
        word0 = indirect384((value3 + 2048u));
        word0 = indirect384((value3 + 1048u));
        word0 = indirect384((value3 + 48u));
        value4 = value6 + (value4 * 8384u);
        store<U8>(value3, 0, U32(load<U8>(value4, 8)));
        store<U8>(value3, 8, U32(load<U8>(value4, 16)));
        word0 = buffers550((value3 + 24u), (value4 + 32u));
        value3 = arg1 + 8u;
        value4 = load<U8>(arg1, 6);
        recordwriters1056((value3 + ((value4 - value7) * 8384u)), (value3 + (value4 * 8384u)), value5);
        goto done2;
    }
    value5 = arg3 + 8u;
    if (value3) {
        value6 = value5 + (value3 * 8384u);
        value4 = value5 + (arg2 * 8384u);
        value3 = value5;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word0 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 + 8384u;
            value3 = value3 + 8384u;
            word0 = value3;
        } while (word0 != value6);
    }
    value8 = arg2 - 1u;
    value3 = value5 + (value8 * 8384u);
    word1 = load<U32>(arg1, 0);
    value4 = word1 + (U32(load<U8>(arg1, 4)) * 8384u);
    store<U8>(value3, 0, U32(load<U8>(value4, 8)));
    store<U8>(value3, 8, U32(load<U8>(value4, 16)));
    word0 = buffers550((value3 + 24u), (value4 + 32u));
    value3 = load<U8>(arg1, 6);
    value9 = load<U8>(arg3, 6);
    value6 = (value9 ^ 4294967295u) + arg2;
    value4 = value3 - value6;
    value7 = arg1 + 8u;
    if (value6) {
        value4 = value7 + (value4 * 8384u);
        value10 = value4 + (value6 * 8384u);
        value3 = value5 + (value9 * 8384u);
        do {
            store<U8>(value3, 0, U32(load<U8>(value4, 0)));
            store<U8>(value3, 8, U32(load<U8>(value4, 8)));
            word0 = buffers550((value3 + 24u), (value4 + 24u));
            value3 = value3 + 8384u;
            value4 = value4 + 8384u;
            word0 = value4;
        } while (word0 != value10);
        value3 = load<U8>(arg1, 6);
        value4 = value3 - value6;
    }
    recordwriters1056((value7 + ((value3 - value8) * 8384u)), (value7 + (value4 * 8384u)), value5);
done2:;
    value5 = U32(load<U8>(arg1, 6));
    word0 = load<U32>(arg1, 0);
    value3 = word0 + (U32(load<U8>(arg1, 4)) * 8384u);
    word0 = indirect384((value3 + 7056u));
    word0 = indirect384((value3 + 6056u));
    word0 = indirect384((value3 + 5056u));
    word0 = indirect384((value3 + 4056u));
    word0 = indirect384((value3 + 3056u));
    word0 = indirect384((value3 + 2056u));
    word0 = indirect384((value3 + 1056u));
    word0 = indirect384((value3 + 56u));
    value5 = arg1 + ((value5 - arg2) * 8384u);
    store<U8>(value3, 8, U32(load<U8>(value5, 8)));
    store<U8>(value3, 16, U32(load<U8>(value5, 16)));
    word0 = buffers550((value3 + 32u), (value5 + 32u));
    actions893(arg1, (U32(load<U8>(arg1, 6)) - arg2), arg2);
    if (load<U8>(arg1, 7)) goto done11;
    value4 = arg3 + 25160u;
    value5 = load<U8>(arg3, 6);
    if (value5 & 1u) {
        word0 = value5;
        goto done12;
    }
    value6 = arg2 + value5;
    value3 = load<U32>((value4 + (value5 << 2)), 0u);
    store<U32>((value4 + (value6 << 2)), 0u, value3);
    store<U32>(value3, 0, arg3);
    store<U8>(value3, 4, value6);
    word0 = value5 - 1u;
done12:;
    value3 = word0;
    if (value5) {
        do {
            value6 = arg2 + value3;
            value5 = load<U32>((value4 + (value3 << 2)), 0u);
            store<U32>((value4 + (value6 << 2)), 0u, value5);
            store<U32>(value5, 0, arg3);
            store<U8>(value5, 4, value6);
            value5 = value3 - 1u;
            value7 = value5 + arg2;
            value6 = load<U32>((value4 + (value5 << 2)), 0u);
            store<U32>((value4 + (value7 << 2)), 0u, value6);
            store<U32>(value6, 0, arg3);
            store<U8>(value6, 4, value7);
            value3 = value3 - 2u;
        } while (value5);
    }
    value3 = 1u;
    value5 = arg1 + 25160u;
    if (arg2 != 1u) {
        value8 = arg2 & 1u;
        value9 = arg2 & 4294967294u;
        value6 = 0u;
        do {
            value10 = value3 - 1u;
            value11 = value3 - arg2;
            word1 = value5 + ((value11 + U32(load<U8>(arg1, 6))) << 2);
            value7 = load<U32>(word1, 0);
            store<U32>((value4 + (value10 << 2)), 0u, value7);
            store<U32>(value7, 0, arg3);
            store<U8>(value7, 4, value10);
            word1 = ((value11 + U32(load<U8>(arg1, 6))) << 2) + value5;
            value7 = load<U32>(word1, 4);
            store<U32>((value4 + (value3 << 2)), 0u, value7);
            store<U32>(value7, 0, arg3);
            store<U8>(value7, 4, value3);
            value3 = value3 + 2u;
            value6 = value6 + 2u;
            word0 = value6;
        } while (word0 != value9);
        if (!value8) goto done11;
    }
    value6 = value3 - 1u;
    word1 = value5 + ((U32(load<U8>(arg1, 6)) + (value3 - arg2)) << 2);
    value3 = load<U32>(word1, 0);
    store<U32>((value4 + (value6 << 2)), 0u, value3);
    store<U32>(value3, 0, arg3);
    store<U8>(value3, 4, value6);
done11:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) - arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) + arg2));
}

// 原函式 2262
void recordwriters2262(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    value4 = arg1 + 8u;
    value3 = value4 + (U32(load<U8>(arg1, 6)) * 8384u);
    word1 = load<U32>(arg1, 0);
    value5 = word1 + (U32(load<U8>(arg1, 4)) * 8384u);
    store<U8>(value3, 0, U32(load<U8>(value5, 8)));
    store<U8>(value3, 8, U32(load<U8>(value5, 16)));
    word0 = buffers550((value3 + 24u), (value5 + 32u));
    value5 = arg3 + 8u;
    value7 = arg2 - 1u;
    value6 = value5 + (value7 * 8384u);
    if (value7) {
        value4 = ((U32(load<U8>(arg1, 6)) * 8384u) + value4) + 8384u;
        value3 = value5;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 8, U32(load<U8>(value3, 8)));
            word0 = buffers550((value4 + 24u), (value3 + 24u));
            value4 = value4 + 8384u;
            value3 = value3 + 8384u;
            word0 = value3;
        } while (word0 != value6);
    }
    word0 = load<U32>(arg1, 0);
    value3 = word0 + (U32(load<U8>(arg1, 4)) * 8384u);
    word0 = indirect384((value3 + 7056u));
    word0 = indirect384((value3 + 6056u));
    word0 = indirect384((value3 + 5056u));
    word0 = indirect384((value3 + 4056u));
    word0 = indirect384((value3 + 3056u));
    word0 = indirect384((value3 + 2056u));
    word0 = indirect384((value3 + 1056u));
    word0 = indirect384((value3 + 56u));
    store<U8>(value3, 8, U32(load<U8>(value6, 0)));
    store<U8>(value3, 16, U32(load<U8>(value6, 8)));
    word0 = buffers550((value3 + 32u), (value6 + 24u));
    recordwriters1056((value5 + (arg2 * 8384u)), (value5 + (U32(load<U8>(arg3, 6)) * 8384u)), value5);
    actions893(arg3, (U32(load<U8>(arg3, 6)) - arg2), arg2);
    if (load<U8>(arg1, 7)) goto done4;
    value5 = arg1 + 25160u;
    value3 = arg3 + 25160u;
    if (!value7) {
        value4 = 0u;
        goto done6;
    }
    value7 = arg2 & 1u;
    value9 = arg2 & 4294967294u;
    value4 = 0u;
    do {
        value10 = value4 | 1u;
        value8 = value10 + U32(load<U8>(arg1, 6));
        value6 = load<U32>((value3 + (value4 << 2)), 0u);
        store<U32>((value5 + (value8 << 2)), 0u, value6);
        store<U32>(value6, 0, arg1);
        store<U8>(value6, 4, value8);
        value4 = value4 + 2u;
        value8 = value4 + U32(load<U8>(arg1, 6));
        value6 = load<U32>((value3 + (value10 << 2)), 0u);
        store<U32>((value5 + (value8 << 2)), 0u, value6);
        store<U32>(value6, 0, arg1);
        store<U8>(value6, 4, value8);
    } while (value4 != value9);
    if (value7) {
    done6:;
        value6 = (value4 + U32(load<U8>(arg1, 6))) + 1u;
        word0 = value5 + (value6 << 2);
        value5 = load<U32>((value3 + (value4 << 2)), 0u);
        store<U32>(word0, 0, value5);
        store<U32>(value5, 0, arg1);
        store<U8>(value5, 4, value6);
    }
    if (S32(U32(load<U8>(arg3, 6))) < S32(arg2)) goto done4;
    value4 = 0u;
    do {
        value5 = load<U32>((value3 + ((arg2 + value4) << 2)), 0u);
        store<U32>((value3 + (value4 << 2)), 0u, value5);
        store<U32>(value5, 0, arg3);
        store<U8>(value5, 4, value4);
        value5 = U32(S32(value4) < S32((U32(load<U8>(arg3, 6)) - arg2)));
        ++value4;
    } while (value5);
done4:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) + arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) - arg2));
}

// 原函式 2271
void recordwriters2271(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, word0;
    U64 value22 = 0;
    frame = clientmem::pushframe(33088);
    recordwriters781((frame + 7008u), arg2);
    recordwriters781((frame + 6008u), (arg2 | 256u));
    recordwriters781((frame + 5008u), (arg2 | 512u));
    recordwriters781((frame + 4008u), (arg2 | 768u));
    recordwriters781((frame + 3008u), (arg2 | 1024u));
    recordwriters781((frame + 2008u), (arg2 | 1280u));
    recordwriters781((frame + 1008u), (arg2 | 1536u));
    recordwriters781((frame + 8u), (arg2 | 1792u));
    store<U16>(frame, 8008, U32(load<U16>(frame, 7008)));
    store<U16>(frame, 8032, U32(load<U16>(frame, 7032)));
    store<U32>((recordwriters367((frame + 8040u), (frame + 7040u))), 0u, 4428252u);
    store<U64>((frame + 8680u), 0u, (load<U64>((frame + 7680u), 0u)));
    store<U64>((frame + 8688u), 0u, (load<U64>((frame + 7688u), 0u)));
    store<U32>((frame + 8696u), 0u, (load<U32>((frame + 7696u), 0u)));
    store<U16>(frame, 8668, U32(load<U16>(frame, 7668)));
    store<U64>(frame, 8672, load<U64>(frame, 7672));
    store<U8>(frame, 8700, U32(load<U8>(frame, 7700)));
    value4 = load<U32>(frame, 7704);
    store<U32>(frame, 8704, value4);
    value6 = load<U32>(frame, 7712);
    store<U32>(frame, 8712, value6);
    value3 = load<U32>(frame, 7708);
    store<U32>(frame, 8708, value3);
    value5 = frame + 8704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 8708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done4;
    value3 = frame + 7704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done4;
    store<U32>(value4, 8, value5);
done4:;
    store<U64>((frame + 8724u), 0u, (load<U64>((frame + 7724u), 0u)));
    store<U8>((frame + 8732u), 0u, U32(load<U8>((frame + 7732u), 0u)));
    value3 = frame + 7744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 8744u), 0u, value4);
    store<U64>((frame + 8756u), 0u, (load<U64>((frame + 7756u), 0u)));
    store<U32>(frame, 7712, 0u);
    store<U64>(frame, 7704, 0ull);
    store<U64>(frame, 8716, load<U64>(frame, 7716));
    value22 = load<U64>(frame, 7736);
    store<U64>(frame, 7736, 0ull);
    store<U64>(frame, 8736, value22);
    store<U64>(frame, 8748, load<U64>(frame, 7748));
    store<U32>((frame + 8772u), 0u, (load<U32>((frame + 7772u), 0u)));
    store<U64>(frame, 8764, load<U64>(frame, 7764));
    store<U8>((frame + 8792u), 0u, U32(load<U8>((frame + 7792u), 0u)));
    store<U64>((frame + 8784u), 0u, (load<U64>((frame + 7784u), 0u)));
    store<U64>(frame, 8776, load<U64>(frame, 7776));
    value3 = frame + 7804u;
    store<U32>((frame + 8804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 8796, load<U64>(frame, 7796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 7796, 0ull);
    store<U64>((frame + 8816u), 0u, (load<U64>((frame + 7816u), 0u)));
    store<U64>(frame, 8808, load<U64>(frame, 7808));
    store<F32>(frame, 8824, load<F32>(frame, 7824));
    store<U8>((frame + 8844u), 0u, U32(load<U8>((frame + 7844u), 0u)));
    store<U64>((frame + 8836u), 0u, (load<U64>((frame + 7836u), 0u)));
    store<U64>(frame, 8828, load<U64>(frame, 7828));
    value3 = frame + 7856u;
    store<U32>((frame + 8856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 8848, load<U64>(frame, 7848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 7848, 0ull);
    store<U64>((frame + 8868u), 0u, (load<U64>((frame + 7868u), 0u)));
    store<U64>(frame, 8860, load<U64>(frame, 7860));
    store<F32>(frame, 8876, load<F32>(frame, 7876));
    value3 = load<U32>(frame, 7880);
    store<U32>(frame, 7880, 0u);
    store<U32>(frame, 8880, value3);
    store<U64>((frame + 8905u), 0u, (load<U64>((frame + 7905u), 0u)));
    store<U64>((frame + 8900u), 0u, (load<U64>((frame + 7900u), 0u)));
    store<U64>((frame + 8892u), 0u, (load<U64>((frame + 7892u), 0u)));
    store<U64>(frame, 8884, load<U64>(frame, 7884));
    store<U32>(frame, 8916, load<U32>(frame, 7916));
    store<U32>(frame, 8920, load<U32>(frame, 7920));
    store<U32>(frame, 7916, 0u);
    store<U32>(frame, 7920, 0u);
    value3 = load<U32>(frame, 7924);
    store<U32>(frame, 7924, 0u);
    store<U32>(frame, 8924, value3);
    store<U16>((frame + 8944u), 0u, U32(load<U16>((frame + 7944u), 0u)));
    store<U64>((frame + 8936u), 0u, (load<U64>((frame + 7936u), 0u)));
    store<U64>(frame, 8928, load<U64>(frame, 7928));
    store<U64>((frame + 8968u), 0u, (load<U64>((frame + 7968u), 0u)));
    store<U64>((frame + 8960u), 0u, (load<U64>((frame + 7960u), 0u)));
    store<U64>(frame, 8952, load<U64>(frame, 7952));
    store<U16>(frame, 8976, U32(load<U16>(frame, 7976)));
    store<U64>((frame + 8992u), 0u, (load<U64>((frame + 7992u), 0u)));
    store<U64>((frame + 8986u), 0u, (load<U64>((frame + 7986u), 0u)));
    store<U64>(frame, 8978, load<U64>(frame, 7978));
    store<U16>(frame, 9008, U32(load<U16>(frame, 6008)));
    store<U16>(frame, 9032, U32(load<U16>(frame, 6032)));
    store<U32>((recordwriters367((frame + 9040u), (frame + 6040u))), 0u, 4428252u);
    store<U64>((frame + 9680u), 0u, (load<U64>((frame + 6680u), 0u)));
    store<U64>((frame + 9688u), 0u, (load<U64>((frame + 6688u), 0u)));
    store<U32>((frame + 9696u), 0u, (load<U32>((frame + 6696u), 0u)));
    store<U16>(frame, 9668, U32(load<U16>(frame, 6668)));
    store<U64>(frame, 9672, load<U64>(frame, 6672));
    store<U8>(frame, 9700, U32(load<U8>(frame, 6700)));
    value4 = load<U32>(frame, 6704);
    store<U32>(frame, 9704, value4);
    value6 = load<U32>(frame, 6712);
    store<U32>(frame, 9712, value6);
    value3 = load<U32>(frame, 6708);
    store<U32>(frame, 9708, value3);
    value5 = frame + 9704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 9708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done8;
    value3 = frame + 6704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done8;
    store<U32>(value4, 8, value5);
done8:;
    store<U64>((frame + 9724u), 0u, (load<U64>((frame + 6724u), 0u)));
    store<U8>((frame + 9732u), 0u, U32(load<U8>((frame + 6732u), 0u)));
    value3 = frame + 6744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 9744u), 0u, value4);
    store<U64>((frame + 9756u), 0u, (load<U64>((frame + 6756u), 0u)));
    store<U32>(frame, 6712, 0u);
    store<U64>(frame, 6704, 0ull);
    store<U64>(frame, 9716, load<U64>(frame, 6716));
    value22 = load<U64>(frame, 6736);
    store<U64>(frame, 6736, 0ull);
    store<U64>(frame, 9736, value22);
    store<U64>(frame, 9748, load<U64>(frame, 6748));
    store<U32>((frame + 9772u), 0u, (load<U32>((frame + 6772u), 0u)));
    store<U64>(frame, 9764, load<U64>(frame, 6764));
    store<U8>((frame + 9792u), 0u, U32(load<U8>((frame + 6792u), 0u)));
    store<U64>((frame + 9784u), 0u, (load<U64>((frame + 6784u), 0u)));
    store<U64>(frame, 9776, load<U64>(frame, 6776));
    value3 = frame + 6804u;
    store<U32>((frame + 9804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 9796, load<U64>(frame, 6796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 6796, 0ull);
    store<U64>((frame + 9816u), 0u, (load<U64>((frame + 6816u), 0u)));
    store<U64>(frame, 9808, load<U64>(frame, 6808));
    store<F32>(frame, 9824, load<F32>(frame, 6824));
    store<U8>((frame + 9844u), 0u, U32(load<U8>((frame + 6844u), 0u)));
    store<U64>((frame + 9836u), 0u, (load<U64>((frame + 6836u), 0u)));
    store<U64>(frame, 9828, load<U64>(frame, 6828));
    value3 = frame + 6856u;
    store<U32>((frame + 9856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 9848, load<U64>(frame, 6848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 6848, 0ull);
    store<U64>((frame + 9868u), 0u, (load<U64>((frame + 6868u), 0u)));
    store<U64>(frame, 9860, load<U64>(frame, 6860));
    store<F32>(frame, 9876, load<F32>(frame, 6876));
    value3 = load<U32>(frame, 6880);
    store<U32>(frame, 6880, 0u);
    store<U32>(frame, 9880, value3);
    store<U64>((frame + 9905u), 0u, (load<U64>((frame + 6905u), 0u)));
    store<U64>((frame + 9900u), 0u, (load<U64>((frame + 6900u), 0u)));
    store<U64>((frame + 9892u), 0u, (load<U64>((frame + 6892u), 0u)));
    store<U64>(frame, 9884, load<U64>(frame, 6884));
    store<U32>(frame, 9916, load<U32>(frame, 6916));
    store<U32>(frame, 9920, load<U32>(frame, 6920));
    store<U32>(frame, 6916, 0u);
    store<U32>(frame, 6920, 0u);
    value3 = load<U32>(frame, 6924);
    store<U32>(frame, 6924, 0u);
    store<U32>(frame, 9924, value3);
    store<U16>((frame + 9944u), 0u, U32(load<U16>((frame + 6944u), 0u)));
    store<U64>((frame + 9936u), 0u, (load<U64>((frame + 6936u), 0u)));
    store<U64>(frame, 9928, load<U64>(frame, 6928));
    store<U64>((frame + 9968u), 0u, (load<U64>((frame + 6968u), 0u)));
    store<U64>((frame + 9960u), 0u, (load<U64>((frame + 6960u), 0u)));
    store<U64>(frame, 9952, load<U64>(frame, 6952));
    store<U16>(frame, 9976, U32(load<U16>(frame, 6976)));
    store<U64>((frame + 9992u), 0u, (load<U64>((frame + 6992u), 0u)));
    store<U64>((frame + 9986u), 0u, (load<U64>((frame + 6986u), 0u)));
    store<U64>(frame, 9978, load<U64>(frame, 6978));
    store<U16>(frame, 10008, U32(load<U16>(frame, 5008)));
    store<U16>(frame, 10032, U32(load<U16>(frame, 5032)));
    store<U32>((recordwriters367((frame + 10040u), (frame + 5040u))), 0u, 4428252u);
    store<U64>((frame + 10680u), 0u, (load<U64>((frame + 5680u), 0u)));
    store<U64>((frame + 10688u), 0u, (load<U64>((frame + 5688u), 0u)));
    store<U32>((frame + 10696u), 0u, (load<U32>((frame + 5696u), 0u)));
    store<U16>(frame, 10668, U32(load<U16>(frame, 5668)));
    store<U64>(frame, 10672, load<U64>(frame, 5672));
    store<U8>(frame, 10700, U32(load<U8>(frame, 5700)));
    value4 = load<U32>(frame, 5704);
    store<U32>(frame, 10704, value4);
    value6 = load<U32>(frame, 5712);
    store<U32>(frame, 10712, value6);
    value3 = load<U32>(frame, 5708);
    store<U32>(frame, 10708, value3);
    value5 = frame + 10704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 10708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done12;
    value3 = frame + 5704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done12;
    store<U32>(value4, 8, value5);
done12:;
    store<U64>((frame + 10724u), 0u, (load<U64>((frame + 5724u), 0u)));
    store<U8>((frame + 10732u), 0u, U32(load<U8>((frame + 5732u), 0u)));
    value3 = frame + 5744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 10744u), 0u, value4);
    store<U64>((frame + 10756u), 0u, (load<U64>((frame + 5756u), 0u)));
    store<U32>(frame, 5712, 0u);
    store<U64>(frame, 5704, 0ull);
    store<U64>(frame, 10716, load<U64>(frame, 5716));
    value22 = load<U64>(frame, 5736);
    store<U64>(frame, 5736, 0ull);
    store<U64>(frame, 10736, value22);
    store<U64>(frame, 10748, load<U64>(frame, 5748));
    store<U32>((frame + 10772u), 0u, (load<U32>((frame + 5772u), 0u)));
    store<U64>(frame, 10764, load<U64>(frame, 5764));
    store<U8>((frame + 10792u), 0u, U32(load<U8>((frame + 5792u), 0u)));
    store<U64>((frame + 10784u), 0u, (load<U64>((frame + 5784u), 0u)));
    store<U64>(frame, 10776, load<U64>(frame, 5776));
    value3 = frame + 5804u;
    store<U32>((frame + 10804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 10796, load<U64>(frame, 5796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 5796, 0ull);
    store<U64>((frame + 10816u), 0u, (load<U64>((frame + 5816u), 0u)));
    store<U64>(frame, 10808, load<U64>(frame, 5808));
    store<F32>(frame, 10824, load<F32>(frame, 5824));
    store<U8>((frame + 10844u), 0u, U32(load<U8>((frame + 5844u), 0u)));
    store<U64>((frame + 10836u), 0u, (load<U64>((frame + 5836u), 0u)));
    store<U64>(frame, 10828, load<U64>(frame, 5828));
    value3 = frame + 5856u;
    store<U32>((frame + 10856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 10848, load<U64>(frame, 5848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 5848, 0ull);
    store<U64>((frame + 10868u), 0u, (load<U64>((frame + 5868u), 0u)));
    store<U64>(frame, 10860, load<U64>(frame, 5860));
    store<F32>(frame, 10876, load<F32>(frame, 5876));
    value3 = load<U32>(frame, 5880);
    store<U32>(frame, 5880, 0u);
    store<U32>(frame, 10880, value3);
    store<U64>((frame + 10905u), 0u, (load<U64>((frame + 5905u), 0u)));
    store<U64>((frame + 10900u), 0u, (load<U64>((frame + 5900u), 0u)));
    store<U64>((frame + 10892u), 0u, (load<U64>((frame + 5892u), 0u)));
    store<U64>(frame, 10884, load<U64>(frame, 5884));
    store<U32>(frame, 10916, load<U32>(frame, 5916));
    store<U32>(frame, 10920, load<U32>(frame, 5920));
    store<U32>(frame, 5916, 0u);
    store<U32>(frame, 5920, 0u);
    value3 = load<U32>(frame, 5924);
    store<U32>(frame, 5924, 0u);
    store<U32>(frame, 10924, value3);
    store<U16>((frame + 10944u), 0u, U32(load<U16>((frame + 5944u), 0u)));
    store<U64>((frame + 10936u), 0u, (load<U64>((frame + 5936u), 0u)));
    store<U64>(frame, 10928, load<U64>(frame, 5928));
    store<U64>((frame + 10968u), 0u, (load<U64>((frame + 5968u), 0u)));
    store<U64>((frame + 10960u), 0u, (load<U64>((frame + 5960u), 0u)));
    store<U64>(frame, 10952, load<U64>(frame, 5952));
    store<U16>(frame, 10976, U32(load<U16>(frame, 5976)));
    store<U64>((frame + 10992u), 0u, (load<U64>((frame + 5992u), 0u)));
    store<U64>((frame + 10986u), 0u, (load<U64>((frame + 5986u), 0u)));
    store<U64>(frame, 10978, load<U64>(frame, 5978));
    store<U16>(frame, 11008, U32(load<U16>(frame, 4008)));
    store<U16>(frame, 11032, U32(load<U16>(frame, 4032)));
    store<U32>((recordwriters367((frame + 11040u), (frame + 4040u))), 0u, 4428252u);
    store<U64>((frame + 11680u), 0u, (load<U64>((frame + 4680u), 0u)));
    store<U64>((frame + 11688u), 0u, (load<U64>((frame + 4688u), 0u)));
    store<U32>((frame + 11696u), 0u, (load<U32>((frame + 4696u), 0u)));
    store<U16>(frame, 11668, U32(load<U16>(frame, 4668)));
    store<U64>(frame, 11672, load<U64>(frame, 4672));
    store<U8>(frame, 11700, U32(load<U8>(frame, 4700)));
    value4 = load<U32>(frame, 4704);
    store<U32>(frame, 11704, value4);
    value6 = load<U32>(frame, 4712);
    store<U32>(frame, 11712, value6);
    value3 = load<U32>(frame, 4708);
    store<U32>(frame, 11708, value3);
    value5 = frame + 11704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 11708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done16;
    value3 = frame + 4704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done16;
    store<U32>(value4, 8, value5);
done16:;
    store<U64>((frame + 11724u), 0u, (load<U64>((frame + 4724u), 0u)));
    store<U8>((frame + 11732u), 0u, U32(load<U8>((frame + 4732u), 0u)));
    value3 = frame + 4744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 11744u), 0u, value4);
    store<U64>((frame + 11756u), 0u, (load<U64>((frame + 4756u), 0u)));
    store<U32>(frame, 4712, 0u);
    store<U64>(frame, 4704, 0ull);
    store<U64>(frame, 11716, load<U64>(frame, 4716));
    value22 = load<U64>(frame, 4736);
    store<U64>(frame, 4736, 0ull);
    store<U64>(frame, 11736, value22);
    store<U64>(frame, 11748, load<U64>(frame, 4748));
    store<U32>((frame + 11772u), 0u, (load<U32>((frame + 4772u), 0u)));
    store<U64>(frame, 11764, load<U64>(frame, 4764));
    store<U8>((frame + 11792u), 0u, U32(load<U8>((frame + 4792u), 0u)));
    store<U64>((frame + 11784u), 0u, (load<U64>((frame + 4784u), 0u)));
    store<U64>(frame, 11776, load<U64>(frame, 4776));
    value3 = frame + 4804u;
    store<U32>((frame + 11804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 11796, load<U64>(frame, 4796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 4796, 0ull);
    store<U64>((frame + 11816u), 0u, (load<U64>((frame + 4816u), 0u)));
    store<U64>(frame, 11808, load<U64>(frame, 4808));
    store<F32>(frame, 11824, load<F32>(frame, 4824));
    store<U8>((frame + 11844u), 0u, U32(load<U8>((frame + 4844u), 0u)));
    store<U64>((frame + 11836u), 0u, (load<U64>((frame + 4836u), 0u)));
    store<U64>(frame, 11828, load<U64>(frame, 4828));
    value3 = frame + 4856u;
    store<U32>((frame + 11856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 11848, load<U64>(frame, 4848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 4848, 0ull);
    store<U64>((frame + 11868u), 0u, (load<U64>((frame + 4868u), 0u)));
    store<U64>(frame, 11860, load<U64>(frame, 4860));
    store<F32>(frame, 11876, load<F32>(frame, 4876));
    value3 = load<U32>(frame, 4880);
    store<U32>(frame, 4880, 0u);
    store<U32>(frame, 11880, value3);
    store<U64>((frame + 11905u), 0u, (load<U64>((frame + 4905u), 0u)));
    store<U64>((frame + 11900u), 0u, (load<U64>((frame + 4900u), 0u)));
    store<U64>((frame + 11892u), 0u, (load<U64>((frame + 4892u), 0u)));
    store<U64>(frame, 11884, load<U64>(frame, 4884));
    store<U32>(frame, 11916, load<U32>(frame, 4916));
    store<U32>(frame, 11920, load<U32>(frame, 4920));
    store<U32>(frame, 4916, 0u);
    store<U32>(frame, 4920, 0u);
    value3 = load<U32>(frame, 4924);
    store<U32>(frame, 4924, 0u);
    store<U32>(frame, 11924, value3);
    store<U16>((frame + 11944u), 0u, U32(load<U16>((frame + 4944u), 0u)));
    store<U64>((frame + 11936u), 0u, (load<U64>((frame + 4936u), 0u)));
    store<U64>(frame, 11928, load<U64>(frame, 4928));
    store<U64>((frame + 11968u), 0u, (load<U64>((frame + 4968u), 0u)));
    store<U64>((frame + 11960u), 0u, (load<U64>((frame + 4960u), 0u)));
    store<U64>(frame, 11952, load<U64>(frame, 4952));
    store<U16>(frame, 11976, U32(load<U16>(frame, 4976)));
    store<U64>((frame + 11992u), 0u, (load<U64>((frame + 4992u), 0u)));
    store<U64>((frame + 11986u), 0u, (load<U64>((frame + 4986u), 0u)));
    store<U64>(frame, 11978, load<U64>(frame, 4978));
    store<U16>(frame, 12008, U32(load<U16>(frame, 3008)));
    store<U16>(frame, 12032, U32(load<U16>(frame, 3032)));
    store<U32>((recordwriters367((frame + 12040u), (frame + 3040u))), 0u, 4428252u);
    store<U64>((frame + 12680u), 0u, (load<U64>((frame + 3680u), 0u)));
    store<U64>((frame + 12688u), 0u, (load<U64>((frame + 3688u), 0u)));
    store<U32>((frame + 12696u), 0u, (load<U32>((frame + 3696u), 0u)));
    store<U16>(frame, 12668, U32(load<U16>(frame, 3668)));
    store<U64>(frame, 12672, load<U64>(frame, 3672));
    store<U8>(frame, 12700, U32(load<U8>(frame, 3700)));
    value4 = load<U32>(frame, 3704);
    store<U32>(frame, 12704, value4);
    value6 = load<U32>(frame, 3712);
    store<U32>(frame, 12712, value6);
    value3 = load<U32>(frame, 3708);
    store<U32>(frame, 12708, value3);
    value5 = frame + 12704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 12708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done20;
    value3 = frame + 3704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done20;
    store<U32>(value4, 8, value5);
done20:;
    store<U64>((frame + 12724u), 0u, (load<U64>((frame + 3724u), 0u)));
    store<U8>((frame + 12732u), 0u, U32(load<U8>((frame + 3732u), 0u)));
    value3 = frame + 3744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 12744u), 0u, value4);
    store<U64>((frame + 12756u), 0u, (load<U64>((frame + 3756u), 0u)));
    store<U32>(frame, 3712, 0u);
    store<U64>(frame, 3704, 0ull);
    store<U64>(frame, 12716, load<U64>(frame, 3716));
    value22 = load<U64>(frame, 3736);
    store<U64>(frame, 3736, 0ull);
    store<U64>(frame, 12736, value22);
    store<U64>(frame, 12748, load<U64>(frame, 3748));
    store<U32>((frame + 12772u), 0u, (load<U32>((frame + 3772u), 0u)));
    store<U64>(frame, 12764, load<U64>(frame, 3764));
    store<U8>((frame + 12792u), 0u, U32(load<U8>((frame + 3792u), 0u)));
    store<U64>((frame + 12784u), 0u, (load<U64>((frame + 3784u), 0u)));
    store<U64>(frame, 12776, load<U64>(frame, 3776));
    value3 = frame + 3804u;
    store<U32>((frame + 12804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 12796, load<U64>(frame, 3796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 3796, 0ull);
    store<U64>((frame + 12816u), 0u, (load<U64>((frame + 3816u), 0u)));
    store<U64>(frame, 12808, load<U64>(frame, 3808));
    store<F32>(frame, 12824, load<F32>(frame, 3824));
    store<U8>((frame + 12844u), 0u, U32(load<U8>((frame + 3844u), 0u)));
    store<U64>((frame + 12836u), 0u, (load<U64>((frame + 3836u), 0u)));
    store<U64>(frame, 12828, load<U64>(frame, 3828));
    value3 = frame + 3856u;
    store<U32>((frame + 12856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 12848, load<U64>(frame, 3848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 3848, 0ull);
    store<U64>((frame + 12868u), 0u, (load<U64>((frame + 3868u), 0u)));
    store<U64>(frame, 12860, load<U64>(frame, 3860));
    store<F32>(frame, 12876, load<F32>(frame, 3876));
    value3 = load<U32>(frame, 3880);
    store<U32>(frame, 3880, 0u);
    store<U32>(frame, 12880, value3);
    store<U64>((frame + 12905u), 0u, (load<U64>((frame + 3905u), 0u)));
    store<U64>((frame + 12900u), 0u, (load<U64>((frame + 3900u), 0u)));
    store<U64>((frame + 12892u), 0u, (load<U64>((frame + 3892u), 0u)));
    store<U64>(frame, 12884, load<U64>(frame, 3884));
    store<U32>(frame, 12916, load<U32>(frame, 3916));
    store<U32>(frame, 12920, load<U32>(frame, 3920));
    store<U32>(frame, 3916, 0u);
    store<U32>(frame, 3920, 0u);
    value3 = load<U32>(frame, 3924);
    store<U32>(frame, 3924, 0u);
    store<U32>(frame, 12924, value3);
    store<U16>((frame + 12944u), 0u, U32(load<U16>((frame + 3944u), 0u)));
    store<U64>((frame + 12936u), 0u, (load<U64>((frame + 3936u), 0u)));
    store<U64>(frame, 12928, load<U64>(frame, 3928));
    store<U64>((frame + 12968u), 0u, (load<U64>((frame + 3968u), 0u)));
    store<U64>((frame + 12960u), 0u, (load<U64>((frame + 3960u), 0u)));
    store<U64>(frame, 12952, load<U64>(frame, 3952));
    store<U16>(frame, 12976, U32(load<U16>(frame, 3976)));
    store<U64>((frame + 12992u), 0u, (load<U64>((frame + 3992u), 0u)));
    store<U64>((frame + 12986u), 0u, (load<U64>((frame + 3986u), 0u)));
    store<U64>(frame, 12978, load<U64>(frame, 3978));
    store<U16>(frame, 13008, U32(load<U16>(frame, 2008)));
    store<U16>(frame, 13032, U32(load<U16>(frame, 2032)));
    store<U32>((recordwriters367((frame + 13040u), (frame + 2040u))), 0u, 4428252u);
    store<U64>((frame + 13680u), 0u, (load<U64>((frame + 2680u), 0u)));
    store<U64>((frame + 13688u), 0u, (load<U64>((frame + 2688u), 0u)));
    store<U32>((frame + 13696u), 0u, (load<U32>((frame + 2696u), 0u)));
    store<U16>(frame, 13668, U32(load<U16>(frame, 2668)));
    store<U64>(frame, 13672, load<U64>(frame, 2672));
    store<U8>(frame, 13700, U32(load<U8>(frame, 2700)));
    value4 = load<U32>(frame, 2704);
    store<U32>(frame, 13704, value4);
    value6 = load<U32>(frame, 2712);
    store<U32>(frame, 13712, value6);
    value3 = load<U32>(frame, 2708);
    store<U32>(frame, 13708, value3);
    value5 = frame + 13704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 13708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done24;
    value3 = frame + 2704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done24;
    store<U32>(value4, 8, value5);
done24:;
    store<U64>((frame + 13724u), 0u, (load<U64>((frame + 2724u), 0u)));
    store<U8>((frame + 13732u), 0u, U32(load<U8>((frame + 2732u), 0u)));
    value3 = frame + 2744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 13744u), 0u, value4);
    store<U64>((frame + 13756u), 0u, (load<U64>((frame + 2756u), 0u)));
    store<U32>(frame, 2712, 0u);
    store<U64>(frame, 2704, 0ull);
    store<U64>(frame, 13716, load<U64>(frame, 2716));
    value22 = load<U64>(frame, 2736);
    store<U64>(frame, 2736, 0ull);
    store<U64>(frame, 13736, value22);
    store<U64>(frame, 13748, load<U64>(frame, 2748));
    store<U32>((frame + 13772u), 0u, (load<U32>((frame + 2772u), 0u)));
    store<U64>(frame, 13764, load<U64>(frame, 2764));
    store<U8>((frame + 13792u), 0u, U32(load<U8>((frame + 2792u), 0u)));
    store<U64>((frame + 13784u), 0u, (load<U64>((frame + 2784u), 0u)));
    store<U64>(frame, 13776, load<U64>(frame, 2776));
    value3 = frame + 2804u;
    store<U32>((frame + 13804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 13796, load<U64>(frame, 2796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 2796, 0ull);
    store<U64>((frame + 13816u), 0u, (load<U64>((frame + 2816u), 0u)));
    store<U64>(frame, 13808, load<U64>(frame, 2808));
    store<F32>(frame, 13824, load<F32>(frame, 2824));
    store<U8>((frame + 13844u), 0u, U32(load<U8>((frame + 2844u), 0u)));
    store<U64>((frame + 13836u), 0u, (load<U64>((frame + 2836u), 0u)));
    store<U64>(frame, 13828, load<U64>(frame, 2828));
    value3 = frame + 2856u;
    store<U32>((frame + 13856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 13848, load<U64>(frame, 2848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 2848, 0ull);
    store<U64>((frame + 13868u), 0u, (load<U64>((frame + 2868u), 0u)));
    store<U64>(frame, 13860, load<U64>(frame, 2860));
    store<F32>(frame, 13876, load<F32>(frame, 2876));
    value3 = load<U32>(frame, 2880);
    store<U32>(frame, 2880, 0u);
    store<U32>(frame, 13880, value3);
    store<U64>((frame + 13905u), 0u, (load<U64>((frame + 2905u), 0u)));
    store<U64>((frame + 13900u), 0u, (load<U64>((frame + 2900u), 0u)));
    store<U64>((frame + 13892u), 0u, (load<U64>((frame + 2892u), 0u)));
    store<U64>(frame, 13884, load<U64>(frame, 2884));
    store<U32>(frame, 13916, load<U32>(frame, 2916));
    store<U32>(frame, 13920, load<U32>(frame, 2920));
    store<U32>(frame, 2916, 0u);
    store<U32>(frame, 2920, 0u);
    value3 = load<U32>(frame, 2924);
    store<U32>(frame, 2924, 0u);
    store<U32>(frame, 13924, value3);
    store<U16>((frame + 13944u), 0u, U32(load<U16>((frame + 2944u), 0u)));
    store<U64>((frame + 13936u), 0u, (load<U64>((frame + 2936u), 0u)));
    store<U64>(frame, 13928, load<U64>(frame, 2928));
    store<U64>((frame + 13968u), 0u, (load<U64>((frame + 2968u), 0u)));
    store<U64>((frame + 13960u), 0u, (load<U64>((frame + 2960u), 0u)));
    store<U64>(frame, 13952, load<U64>(frame, 2952));
    store<U16>(frame, 13976, U32(load<U16>(frame, 2976)));
    store<U64>((frame + 13992u), 0u, (load<U64>((frame + 2992u), 0u)));
    store<U64>((frame + 13986u), 0u, (load<U64>((frame + 2986u), 0u)));
    store<U64>(frame, 13978, load<U64>(frame, 2978));
    store<U16>(frame, 14008, U32(load<U16>(frame, 1008)));
    store<U16>(frame, 14032, U32(load<U16>(frame, 1032)));
    store<U32>((recordwriters367((frame + 14040u), (frame + 1040u))), 0u, 4428252u);
    store<U64>((frame + 14680u), 0u, (load<U64>((frame + 1680u), 0u)));
    store<U64>((frame + 14688u), 0u, (load<U64>((frame + 1688u), 0u)));
    store<U32>((frame + 14696u), 0u, (load<U32>((frame + 1696u), 0u)));
    store<U16>(frame, 14668, U32(load<U16>(frame, 1668)));
    store<U64>(frame, 14672, load<U64>(frame, 1672));
    store<U8>(frame, 14700, U32(load<U8>(frame, 1700)));
    value4 = load<U32>(frame, 1704);
    store<U32>(frame, 14704, value4);
    value6 = load<U32>(frame, 1712);
    store<U32>(frame, 14712, value6);
    value3 = load<U32>(frame, 1708);
    store<U32>(frame, 14708, value3);
    value5 = frame + 14704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 14708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    if (!value4) goto done28;
    value3 = frame + 1704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done28;
    store<U32>(value4, 8, value5);
done28:;
    store<U64>((frame + 14724u), 0u, (load<U64>((frame + 1724u), 0u)));
    store<U8>((frame + 14732u), 0u, U32(load<U8>((frame + 1732u), 0u)));
    value3 = frame + 1744u;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    store<U32>((frame + 14744u), 0u, value4);
    store<U64>((frame + 14756u), 0u, (load<U64>((frame + 1756u), 0u)));
    store<U32>(frame, 1712, 0u);
    store<U64>(frame, 1704, 0ull);
    store<U64>(frame, 14716, load<U64>(frame, 1716));
    value22 = load<U64>(frame, 1736);
    store<U64>(frame, 1736, 0ull);
    store<U64>(frame, 14736, value22);
    store<U64>(frame, 14748, load<U64>(frame, 1748));
    store<U32>((frame + 14772u), 0u, (load<U32>((frame + 1772u), 0u)));
    store<U64>(frame, 14764, load<U64>(frame, 1764));
    store<U8>((frame + 14792u), 0u, U32(load<U8>((frame + 1792u), 0u)));
    store<U64>((frame + 14784u), 0u, (load<U64>((frame + 1784u), 0u)));
    store<U64>(frame, 14776, load<U64>(frame, 1776));
    value3 = frame + 1804u;
    store<U32>((frame + 14804u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 14796, load<U64>(frame, 1796));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 1796, 0ull);
    store<U64>((frame + 14816u), 0u, (load<U64>((frame + 1816u), 0u)));
    store<U64>(frame, 14808, load<U64>(frame, 1808));
    store<F32>(frame, 14824, load<F32>(frame, 1824));
    store<U8>((frame + 14844u), 0u, U32(load<U8>((frame + 1844u), 0u)));
    store<U64>((frame + 14836u), 0u, (load<U64>((frame + 1836u), 0u)));
    store<U64>(frame, 14828, load<U64>(frame, 1828));
    value3 = frame + 1856u;
    store<U32>((frame + 14856u), 0u, load<U32>(value3, 0));
    store<U64>(frame, 14848, load<U64>(frame, 1848));
    store<U32>(value3, 0, 0u);
    store<U64>(frame, 1848, 0ull);
    store<U64>((frame + 14868u), 0u, (load<U64>((frame + 1868u), 0u)));
    store<U64>(frame, 14860, load<U64>(frame, 1860));
    store<F32>(frame, 14876, load<F32>(frame, 1876));
    value3 = load<U32>(frame, 1880);
    store<U32>(frame, 1880, 0u);
    store<U32>(frame, 14880, value3);
    store<U64>((frame + 14905u), 0u, (load<U64>((frame + 1905u), 0u)));
    store<U64>((frame + 14900u), 0u, (load<U64>((frame + 1900u), 0u)));
    store<U64>((frame + 14892u), 0u, (load<U64>((frame + 1892u), 0u)));
    store<U64>(frame, 14884, load<U64>(frame, 1884));
    store<U32>(frame, 14916, load<U32>(frame, 1916));
    store<U32>(frame, 14920, load<U32>(frame, 1920));
    store<U32>(frame, 1916, 0u);
    store<U32>(frame, 1920, 0u);
    value3 = load<U32>(frame, 1924);
    store<U32>(frame, 1924, 0u);
    store<U32>(frame, 14924, value3);
    store<U16>((frame + 14944u), 0u, U32(load<U16>((frame + 1944u), 0u)));
    store<U64>((frame + 14936u), 0u, (load<U64>((frame + 1936u), 0u)));
    store<U64>(frame, 14928, load<U64>(frame, 1928));
    store<U64>((frame + 14968u), 0u, (load<U64>((frame + 1968u), 0u)));
    store<U64>((frame + 14960u), 0u, (load<U64>((frame + 1960u), 0u)));
    store<U64>(frame, 14952, load<U64>(frame, 1952));
    store<U16>(frame, 14976, U32(load<U16>(frame, 1976)));
    store<U64>((frame + 14992u), 0u, (load<U64>((frame + 1992u), 0u)));
    store<U64>((frame + 14986u), 0u, (load<U64>((frame + 1986u), 0u)));
    store<U64>(frame, 14978, load<U64>(frame, 1978));
    store<U16>(frame, 15008, U32(load<U16>(frame, 8)));
    store<U16>(frame, 15032, U32(load<U16>(frame, 32)));
    store<U32>((recordwriters367((frame + 15040u), (frame + 40u))), 0u, 4428252u);
    store<U64>((frame + 15680u), 0u, load<U64>(frame, 680));
    store<U64>((frame + 15688u), 0u, load<U64>(frame, 688));
    store<U32>((frame + 15696u), 0u, load<U32>(frame, 696));
    store<U16>(frame, 15668, U32(load<U16>(frame, 668)));
    store<U64>(frame, 15672, load<U64>(frame, 672));
    store<U8>(frame, 15700, U32(load<U8>(frame, 700)));
    value4 = load<U32>(frame, 704);
    store<U32>(frame, 15704, value4);
    value6 = load<U32>(frame, 712);
    store<U32>(frame, 15712, value6);
    value3 = load<U32>(frame, 708);
    store<U32>(frame, 15708, value3);
    value5 = frame + 15704u;
    if (value6) {
        store<U32>(value6, 4, value5);
        value3 = load<U32>(frame, 15708);
    }
    if (value3) {
        store<U32>(value3, 8, value5);
    }
    value6 = frame + 7032u;
    value7 = frame + 8032u;
    value8 = frame + 6032u;
    value9 = frame + 9032u;
    value10 = frame + 5032u;
    value11 = frame + 10032u;
    value12 = frame + 4032u;
    value13 = frame + 11032u;
    value14 = frame + 3032u;
    value15 = frame + 12032u;
    value16 = frame + 2032u;
    value17 = frame + 13032u;
    value18 = frame + 1032u;
    value19 = frame + 14032u;
    value20 = frame + 32u;
    value21 = frame + 15032u;
    if (!value4) goto done32;
    value3 = frame + 704u;
    if (value3 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value3) goto done32;
    store<U32>(value4, 8, value5);
done32:;
    store<U64>((frame + 15724u), 0u, load<U64>(frame, 724));
    store<U8>((frame + 15732u), 0u, U32(load<U8>(frame, 732)));
    value3 = load<U32>(frame, 744);
    store<U32>(frame, 744, 0u);
    store<U32>((frame + 15744u), 0u, value3);
    store<U64>((frame + 15756u), 0u, load<U64>(frame, 756));
    store<U32>(frame, 712, 0u);
    store<U64>(frame, 704, 0ull);
    store<U64>(frame, 15716, load<U64>(frame, 716));
    value22 = load<U64>(frame, 736);
    store<U64>(frame, 736, 0ull);
    store<U64>(frame, 15736, value22);
    store<U64>(frame, 15748, load<U64>(frame, 748));
    store<U32>((frame + 15772u), 0u, load<U32>(frame, 772));
    store<U64>(frame, 15764, load<U64>(frame, 764));
    store<U8>((frame + 15792u), 0u, U32(load<U8>(frame, 792)));
    store<U64>((frame + 15784u), 0u, load<U64>(frame, 784));
    store<U64>(frame, 15776, load<U64>(frame, 776));
    store<U32>((frame + 15804u), 0u, load<U32>(frame, 804));
    store<U64>(frame, 15796, load<U64>(frame, 796));
    store<U32>(frame, 804, 0u);
    store<U64>(frame, 796, 0ull);
    store<U64>((frame + 15816u), 0u, load<U64>(frame, 816));
    store<U64>(frame, 15808, load<U64>(frame, 808));
    store<F32>(frame, 15824, load<F32>(frame, 824));
    store<U8>((frame + 15844u), 0u, U32(load<U8>(frame, 844)));
    store<U64>((frame + 15836u), 0u, load<U64>(frame, 836));
    store<U64>(frame, 15828, load<U64>(frame, 828));
    store<U32>((frame + 15856u), 0u, load<U32>(frame, 856));
    store<U64>(frame, 15848, load<U64>(frame, 848));
    store<U32>(frame, 856, 0u);
    store<U64>(frame, 848, 0ull);
    store<U64>((frame + 15868u), 0u, load<U64>(frame, 868));
    store<U64>(frame, 15860, load<U64>(frame, 860));
    store<F32>(frame, 15876, load<F32>(frame, 876));
    value3 = load<U32>(frame, 880);
    store<U32>(frame, 880, 0u);
    store<U32>(frame, 15880, value3);
    store<U64>((frame + 15905u), 0u, load<U64>(frame, 905));
    store<U64>((frame + 15900u), 0u, load<U64>(frame, 900));
    store<U64>((frame + 15892u), 0u, load<U64>(frame, 892));
    store<U64>(frame, 15884, load<U64>(frame, 884));
    store<U32>(frame, 15916, load<U32>(frame, 916));
    store<U32>(frame, 15920, load<U32>(frame, 920));
    store<U32>(frame, 916, 0u);
    store<U32>(frame, 920, 0u);
    value3 = load<U32>(frame, 924);
    store<U32>(frame, 924, 0u);
    store<U32>(frame, 15924, value3);
    store<U16>((frame + 15944u), 0u, U32(load<U16>(frame, 944)));
    store<U64>((frame + 15936u), 0u, load<U64>(frame, 936));
    store<U64>(frame, 15928, load<U64>(frame, 928));
    store<U64>((frame + 15968u), 0u, load<U64>(frame, 968));
    store<U64>((frame + 15960u), 0u, load<U64>(frame, 960));
    store<U64>(frame, 15952, load<U64>(frame, 952));
    store<U16>(frame, 15976, U32(load<U16>(frame, 976)));
    store<U64>((frame + 15992u), 0u, load<U64>(frame, 992));
    store<U64>((frame + 15986u), 0u, load<U64>(frame, 986));
    store<U64>(frame, 15978, load<U64>(frame, 978));
    store<U8>(frame, 16360, 0u);
    store<U8>(frame, 16016, 0u);
    store<U32>(frame, 16012, 1u);
    value3 = buffers550((frame + 16368u), (frame + 8008u));
    store<U8>(arg1, 0, arg2);
    word0 = arg1 + 16u;
    arg1 = buffers550((frame + 24728u), value3);
    word0 = buffers550(word0, arg1);
    word0 = indirect384((arg1 + 7024u));
    word0 = indirect384((arg1 + 6024u));
    word0 = indirect384((arg1 + 5024u));
    word0 = indirect384((arg1 + 4024u));
    word0 = indirect384((arg1 + 3024u));
    word0 = indirect384((arg1 + 2024u));
    word0 = indirect384((arg1 + 1024u));
    word0 = indirect384((arg1 + 24u));
    word0 = indirect384((value3 + 7024u));
    word0 = indirect384((value3 + 6024u));
    word0 = indirect384((value3 + 5024u));
    word0 = indirect384((value3 + 4024u));
    word0 = indirect384((value3 + 3024u));
    word0 = indirect384((value3 + 2024u));
    word0 = indirect384((value3 + 1024u));
    word0 = indirect384((value3 + 24u));
    word0 = indirect384(value21);
    word0 = indirect384(value19);
    word0 = indirect384(value17);
    word0 = indirect384(value15);
    word0 = indirect384(value13);
    word0 = indirect384(value11);
    word0 = indirect384(value9);
    word0 = indirect384(value7);
    word0 = indirect384(value20);
    word0 = indirect384(value18);
    word0 = indirect384(value16);
    word0 = indirect384(value14);
    word0 = indirect384(value12);
    word0 = indirect384(value10);
    word0 = indirect384(value8);
    word0 = indirect384(value6);
    clientmem::popframe(frame, 33088);
}

// 原函式 2272
void recordwriters2272() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    U64 value4 = 0;
    do {
        store<U8>((value0 + 5583009u), 0u, value0);
        store<U8>((value0 + 5583010u), 0u, (value0 + 1u));
        store<U8>((value0 + 5583011u), 0u, (value0 + 2u));
        store<U8>((value0 + 5583012u), 0u, (value0 + 3u));
        store<U8>((value0 + 5583013u), 0u, (value0 + 4u));
        value0 = value0 + 5u;
        word0 = value0;
    } while (word0 != 100u);
    value0 = 99u;
    if (value0) {
        value4 = 2746670462ull;
        do {
            value2 = value0 + 5583009u;
            value3 = U32(load<U8>(value2, 0));
            word0 = value2;
            value4 = urem(((value4 * 103225ull) + 910ull), 2147483521ull);
            value2 = (urem(U32(value4), (value0 + 1u))) + 5583009u;
            store<U8>(word0, 0, U32(load<U8>(value2, 0)));
            store<U8>(value2, 0, value3);
            --value0;
        } while (value0);
    }
    do {
        value2 = value1 + 5583009u;
        if (U32(load<U8>(value2, 0)) == 3u) goto done6;
        value2 = (value1 | 1u) + 5583009u;
        if (U32(load<U8>(value2, 0)) == 3u) goto done6;
        value2 = (value1 | 2u) + 5583009u;
        if (U32(load<U8>(value2, 0)) == 3u) goto done6;
        value2 = (value1 | 3u) + 5583009u;
        word0 = U32(load<U8>(value2, 0)) == 3u;
        if ((value1 ? word0 : 0u)) goto done6;
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 != 100u);
    word0 = 0u;
    goto done5;
done6:;
    store<U8>(value2, 0, U32(load<U8>(5583012u, 0)));
    store<U8>(5583012u, 0, 3u);
    word0 = 0u;
done5:;
    value0 = word0;
    do {
        value1 = value0 + 5583009u;
        if (U32(load<U8>(value1, 0)) == 66u) goto done9;
        value1 = (value0 | 1u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 66u) goto done9;
        value2 = value0 | 2u;
        value1 = value2 + 5583009u;
        if (U32(U32(load<U8>(value1, 0)) == 66u) & U32(value2 != 66u)) goto done9;
        value1 = (value0 | 3u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 66u) goto done9;
        value0 = value0 + 4u;
        word0 = value0;
    } while (word0 != 100u);
    word0 = 0u;
    goto done8;
done9:;
    store<U8>(value1, 0, U32(load<U8>(5583075u, 0)));
    store<U8>(5583075u, 0, 66u);
    word0 = 0u;
done8:;
    value0 = word0;
    do {
        value1 = value0 + 5583009u;
        if (U32(U32(load<U8>(value1, 0)) == 64u) & U32(value0 != 64u)) goto done12;
        value1 = (value0 | 1u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 64u) goto done12;
        value1 = (value0 | 2u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 64u) goto done12;
        value1 = (value0 | 3u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 64u) goto done12;
        value0 = value0 + 4u;
        word0 = value0;
    } while (word0 != 100u);
    word0 = 0u;
    goto done11;
done12:;
    store<U8>(value1, 0, U32(load<U8>(5583073u, 0)));
    store<U8>(5583073u, 0, 64u);
    word0 = 0u;
done11:;
    value0 = word0;
    do {
        value1 = value0 + 5583009u;
        if (U32(load<U8>(value1, 0)) == 65u) goto done15;
        value2 = value0 | 1u;
        value1 = value2 + 5583009u;
        if (U32(U32(load<U8>(value1, 0)) == 65u) & U32(value2 != 65u)) goto done15;
        value1 = (value0 | 2u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 65u) goto done15;
        value1 = (value0 | 3u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 65u) goto done15;
        value0 = value0 + 4u;
        word0 = value0;
    } while (word0 != 100u);
    word0 = 0u;
    goto done14;
done15:;
    store<U8>(value1, 0, U32(load<U8>(5583074u, 0)));
    store<U8>(5583074u, 0, 65u);
    word0 = 0u;
done14:;
    value0 = word0;
    do {
        value1 = value0 + 5583009u;
        if (U32(load<U8>(value1, 0)) == 67u) goto done18;
        value1 = (value0 | 1u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 67u) goto done18;
        value1 = (value0 | 2u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 67u) goto done18;
        value2 = value0 | 3u;
        value1 = value2 + 5583009u;
        if (U32(U32(load<U8>(value1, 0)) == 67u) & U32(value2 != 67u)) goto done18;
        value0 = value0 + 4u;
        word0 = value0;
    } while (word0 != 100u);
    word0 = 0u;
    goto done17;
done18:;
    store<U8>(value1, 0, U32(load<U8>(5583076u, 0)));
    store<U8>(5583076u, 0, 67u);
    word0 = 0u;
done17:;
    value0 = word0;
    do {
        value1 = value0 + 5583009u;
        if (U32(U32(load<U8>(value1, 0)) == 48u) & U32(value0 != 48u)) goto done20;
        value1 = (value0 | 1u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 48u) goto done20;
        value1 = (value0 | 2u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 48u) goto done20;
        value1 = (value0 | 3u) + 5583009u;
        if (U32(load<U8>(value1, 0)) == 48u) goto done20;
        value0 = value0 + 4u;
        word0 = value0;
    } while (word0 != 100u);
    return;
done20:;
    store<U8>(value1, 0, U32(load<U8>(5583057u, 0)));
    store<U8>(5583057u, 0, 48u);
}

// 原函式 2275
U32 recordwriters2275(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 0u);
    do {
        if (S32(arg2) <= S32(value4)) goto done3;
        value8 = recordwriters1228((arg1 + value4), (arg2 - value4), (frame + 12u));
        value6 = load<U32>(frame, 12);
        if (S32(value6) < 0) {
            value6 = 4294967293u;
            goto done2;
        }
        value6 = recordwriters2301(value6, (arg3 + (value5 << 2)), U32(U32(S32(arg4) > S32(value5)) ? (arg4 - value5) : 0u), 13358u, (frame + 8u));
        if (S32(value6) < 0) goto done2;
        value4 = value4 + value8;
        value5 = value5 + value6;
        word0 = value5;
    } while (word0 < 268435456u);
    value6 = 4294967294u;
    goto done2;
done3:;
    if (S32(arg4) < S32(value5)) goto done6;
    if (value5 < 2u) goto done6;
    value8 = value5 - 1u;
    value4 = 0u;
    do {
        word0 = value8;
        arg1 = value4 + 1u;
        value6 = arg3 + (arg1 << 2);
        value9 = load<U32>(value6, 0);
        word1 = ((value9 & 255u) + U32(load<U16>(((U32(S32(value9) >> (8 & 31)) << 1) + 275344u), 0u))) << 1;
        word1 = (U32(load<U16>((word1 + 192912u), 0u)) * 24u) + 25010u;
        arg4 = load<S16>(word1, 0);
        word1 = arg4;
        arg2 = arg3 + (value4 << 2);
        value10 = load<U32>(arg2, 0);
        word2 = (value10 & 255u) + U32(load<U16>(((U32(S32(value10) >> (8 & 31)) << 1) + 275344u), 0u));
        word2 = (U32(load<U16>(((word2 << 1) + 192912u), 0u)) * 24u) + 25010u;
        if (S32(word1) >= S32(load<S16>(word2, 0))) {
            word1 = arg1;
            goto done8;
        }
        word1 = arg1;
        if (S32(arg4) <= 0) goto done8;
        store<U32>(arg2, 0, value9);
        store<U32>(value6, 0, value10);
        word1 = U32(S32(value4) > 0) ? (value4 - 1u) : arg1;
    done8:;
        value4 = word1;
    } while (S32(word0) > S32(word1));
done6:;
    value6 = value5;
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 2284
void recordwriters2284(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    value2 = load<U32>(arg2, 0);
    value4 = arg1 + 12u;
    value3 = arg1 + 4u;
    store<U32>(value4, 0, value3);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, 0u);
    store<U32>(arg1, 0, value2);
    value2 = load<U32>(arg2, 8);
    store<U32>(arg1, 4, load<U32>(arg2, 4));
    value5 = arg2 + 4u;
    if (value5 == value2) {
        store<U32>(arg1, 8, value3);
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    store<U32>(arg1, 12, load<U32>(arg2, 12));
    store<U32>(load<U32>(arg2, 8), 8u, value3);
    value4 = load<U32>(arg2, 12) + 4u;
done2:;
    store<U32>(value4, 0, value3);
    store<U32>(arg2, 12, value5);
    store<U32>(arg2, 4, 0u);
    store<U32>(arg2, 8, value5);
}

// 原函式 2287
void recordwriters2287(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    if (arg1 == arg2) goto done2;
    value3 = load<U8>(arg2, 11);
    value2 = U32(S32((value3 << 24)) >> (24 & 31));
    if (S32(load<S8>(arg1, 11)) >= 0) {
        if (S32(value2) >= 0) {
            store<U64>(arg1, 0, load<U64>(arg2, 0));
            store<U32>(arg1, 8, load<U32>(arg2, 8));
            goto done2;
        }
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg2, 4);
        word0 = assigninlinetext(arg1, word1, word2);
        goto done2;
    }
    word1 = load<U32>(arg2, 0);
    value2 = S32(value2) < 0;
    word2 = load<U32>(arg2, 4);
    word0 = assignheaptext(arg1, (value2 ? word1 : arg2), (value2 ? word2 : value3));
done2:;
    value2 = arg1 + 12u;
    if (value2 == arg2) goto done5;
    value4 = load<U8>(arg2, 11);
    value3 = U32(S32((value4 << 24)) >> (24 & 31));
    if (S32(load<S8>(arg1, 23)) >= 0) {
        if (S32(value3) >= 0) {
            store<U64>(value2, 0, load<U64>(arg2, 0));
            store<U32>(value2, 8, load<U32>(arg2, 8));
            goto done5;
        }
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg2, 4);
        word0 = assigninlinetext(value2, word1, word2);
        goto done5;
    }
    word0 = value2;
    word1 = load<U32>(arg2, 0);
    value2 = S32(value3) < 0;
    word2 = load<U32>(arg2, 4);
    word0 = assignheaptext(word0, (value2 ? word1 : arg2), (value2 ? word2 : value4));
done5:;
    value2 = arg1 + 24u;
    if (value2 == arg2) goto done8;
    value4 = load<U8>(arg2, 11);
    value3 = U32(S32((value4 << 24)) >> (24 & 31));
    if (S32(load<S8>(arg1, 35)) >= 0) {
        if (S32(value3) >= 0) {
            store<U64>(value2, 0, load<U64>(arg2, 0));
            store<U32>(value2, 8, load<U32>(arg2, 8));
            goto done8;
        }
        word1 = load<U32>(arg2, 0);
        word2 = load<U32>(arg2, 4);
        word0 = assigninlinetext(value2, word1, word2);
        goto done8;
    }
    word0 = value2;
    word1 = load<U32>(arg2, 0);
    value2 = S32(value3) < 0;
    word2 = load<U32>(arg2, 4);
    word0 = assignheaptext(word0, (value2 ? word1 : arg2), (value2 ? word2 : value4));
done8:;
    value2 = arg1 + 36u;
    word1 = value2;
    if (arg2 != word1) {
        value4 = load<U8>(arg2, 11);
        value3 = U32(S32((value4 << 24)) >> (24 & 31));
        if (S32(load<S8>(arg1, 47)) >= 0) {
            if (S32(value3) >= 0) {
                store<U64>(value2, 0, load<U64>(arg2, 0));
                store<U32>(value2, 8, load<U32>(arg2, 8));
                return;
            }
            word1 = load<U32>(arg2, 0);
            word2 = load<U32>(arg2, 4);
            word0 = assigninlinetext(value2, word1, word2);
            return;
        }
        word1 = load<U32>(arg2, 0);
        arg1 = S32(value3) < 0;
        word2 = load<U32>(arg2, 4);
        word0 = assignheaptext(value2, (arg1 ? word1 : arg2), (arg1 ? word2 : value4));
    }
}

// 原函式 2292
void recordwriters2292(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, real1;
    if (!load<U8>(arg2, 952)) {
        value5 = load<F32>(arg3, 0);
        value6 = load<F32>(arg3, 8);
        value3 = load<F32>(arg3, 4);
        value4 = load<F32>(arg3, 12);
        store<U8>(arg2, 952, 1u);
        store<U32>(arg2, 948, 1105199104u);
        store<U32>(arg2, 940, 1105199104u);
        store<U32>(arg2, 932, 1105199104u);
        store<F32>(arg2, 924, value4);
        store<F32>(arg2, 916, value3);
        store<U64>(arg2, 904, 1109393408ull);
        store<U64>(arg2, 896, 1109393408ull);
        store<U64>(arg2, 888, 1109393408ull);
        store<F32>(arg2, 884, value4);
        store<F32>(arg2, 876, value3);
        store<U64>(arg2, 864, 4798022454126968832ull);
        store<U64>(arg2, 856, 4798022454126968832ull);
        store<U64>(arg2, 848, 4798022454126968832ull);
        store<F32>(arg2, 844, value4);
        store<F32>(arg2, 840, value6);
        store<F32>(arg2, 836, value3);
        store<F32>(arg2, 832, value5);
        store<U32>(arg2, 828, 1117126656u);
        store<U32>(arg2, 820, 1117126656u);
        store<U32>(arg2, 812, 1117126656u);
        value3 = __builtin_wasm_max_f32((value6 + -75.0f), 0.0f);
        store<F32>(arg2, 880, value3);
        value4 = __builtin_wasm_max_f32((value5 + -75.0f), 0.0f);
        store<F32>(arg2, 872, value4);
        value3 = __builtin_wasm_max_f32((value3 + -40.0f), 0.0f);
        store<F32>(arg2, 920, value3);
        value4 = __builtin_wasm_max_f32((value4 + -40.0f), 0.0f);
        store<F32>(arg2, 912, value4);
        real1 = value3;
        value3 = load<F32>(arg2, 96);
        arg3 = value3 < 0.0f;
        value5 = arg3 ? real1 : value3;
        store<F32>(arg2, 944, value5);
        value3 = arg3 ? value4 : value3;
        store<F32>(arg2, 936, value3);
        store<F32>(arg2, 928, value3);
        store<F32>(arg2, 824, (value5 + 115.0f));
        value3 = value3 + 115.0f;
        store<F32>(arg2, 816, value3);
        store<F32>(arg2, 808, value3);
    }
    arg2 = arg2 + 808u;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
}

// 原函式 2293
void recordwriters2293(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    frame = clientmem::pushframe(48);
    value4 = arg2 + 1840u;
    if (load<U8>(arg2, 1944)) goto done2;
    value10 = load<F32>(arg3, 0);
    value11 = load<F32>(arg3, 4);
    value12 = load<F32>(arg3, 8);
    value14 = load<F32>(arg3, 12);
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value14 + -40.0f), 0.0f)));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value12 + -40.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value11 + -40.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value10 + -40.0f), 0.0f)));
    recordwriters2292((frame + 24u), (arg2 + 8u), (frame + 8u));
    value5 = load<F32>(frame, 24);
    value6 = load<F32>(frame, 28);
    value7 = load<F32>(frame, 32);
    value13 = load<F32>(frame, 36);
    value8 = load<F32>(frame, 40);
    value9 = load<F32>(frame, 44);
    store<U64>(arg2, 1936, 4751297608011087872ull);
    store<U64>(arg2, 1928, 4751297608011087872ull);
    store<U64>(arg2, 1920, 4751297608011087872ull);
    store<F32>(arg2, 1912, value12);
    store<F32>(arg2, 1904, value10);
    value9 = value9 + 40.0f;
    store<F32>(arg2, 1900, value9);
    value8 = value8 + 40.0f;
    store<F32>(arg2, 1896, value8);
    value13 = value13 + 40.0f;
    store<F32>(arg2, 1892, value13);
    value7 = value7 + 40.0f;
    store<F32>(arg2, 1888, value7);
    value6 = value6 + 40.0f;
    store<F32>(arg2, 1884, value6);
    value5 = value5 + 40.0f;
    store<F32>(arg2, 1880, value5);
    store<F32>(arg2, 1876, value14);
    store<F32>(arg2, 1872, value12);
    store<F32>(arg2, 1868, value11);
    store<F32>(arg2, 1864, value10);
    store<F32>(arg2, 1916, (__builtin_wasm_max_f32((value14 - value9), 0.0f)));
    store<F32>(arg2, 1908, (__builtin_wasm_max_f32((value11 - value6), 0.0f)));
    store<F32>(arg2, 1860, ((value9 + 0.0f) + 30.0f));
    store<F32>(arg2, 1852, ((value13 + 0.0f) + 30.0f));
    store<F32>(arg2, 1844, ((value6 + 0.0f) + 30.0f));
    store<F32>(arg2, 1856, (__builtin_wasm_max_f32((U32(value8 > 0.0f) ? value8 : 0.0f), 340.0f)));
    store<F32>(arg2, 1848, (__builtin_wasm_max_f32((U32(value7 > 0.0f) ? value7 : 0.0f), 340.0f)));
    store<F32>(arg2, 1840, (__builtin_wasm_max_f32((U32(value5 > 0.0f) ? value5 : 0.0f), 340.0f)));
    if (load<U8>(arg2, 1944)) goto done2;
    store<U8>(arg2, 1944, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 2294
void recordwriters2294(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 maximum;
    F32 value11 = 0, value12 = 0, real1;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value4 = arg2 + 1968u;
    if (load<U8>(arg2, 2112)) goto done2;
    store<U64>(value3, 32, load<U64>(arg3, 8));
    store<U64>(value3, 24, load<U64>(arg3, 0));
    store<U64>(value3, 16, load<U64>(arg3, 8));
    store<U64>(value3, 8, load<U64>(arg3, 0));
    recordwriters2293((value3 + 40u), arg2, (value3 + 24u));
    store<U64>((arg2 + 2024u), 0u, load<U64>(value3, 56));
    store<U64>((arg2 + 2016u), 0u, load<U64>(value3, 48));
    store<U64>(arg2, 2008, load<U64>(value3, 40));
    real1 = load<F32>(value3, 32);
    value5 = load<F32>(value3, 56);
    value6 = __builtin_wasm_max_f32((real1 - value5), 0.0f);
    store<F32>(value3, 32, value6);
    real1 = load<F32>(value3, 24);
    value11 = load<F32>(value3, 40);
    maximum = __builtin_wasm_max_f32((real1 - value11), 0.0f);
    store<F32>(value3, 24, maximum);
    value12 = load<F32>(value3, 48);
    value7 = load<F32>(value3, 44);
    value8 = load<F32>(value3, 52);
    value9 = load<F32>(value3, 60);
    store<U64>((arg2 + 2040u), 0u, load<U64>(value3, 32));
    store<U64>(arg2, 2032, load<U64>(value3, 24));
    store<F32>(value3, 32, (__builtin_wasm_max_f32((value6 + -10.0f), 0.0f)));
    value6 = __builtin_wasm_max_f32((maximum + -10.0f), 0.0f);
    store<F32>(value3, 24, value6);
    value10 = load<F32>(value3, 28);
    store<U64>((arg2 + 2080u), 0u, load<U64>(value3, 32));
    store<U64>(arg2, 2072, load<U64>(value3, 24));
    real1 = (value5 + 0.0f) + 10.0f;
    value5 = value10 / 170.0f;
    value6 = value6 / 120.0f;
    value5 = __builtin_wasm_min_f32((U32(value5 < value6) ? value5 : value6), 1.399999976158142f);
    value6 = value5 * 120.0f;
    store<F32>(arg2, 1984, (real1 + value6));
    store<F32>(arg2, 1976, (((value12 + 0.0f) + 10.0f) + value6));
    store<F32>(arg2, 1968, (((value11 + 0.0f) + 10.0f) + value6));
    value5 = value5 * 170.0f;
    value9 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(arg2, 1988, (U32(value5 > value9) ? value5 : value9));
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 1980, (U32(value5 > value8) ? value5 : value8));
    value7 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 1972, (U32(value5 > value7) ? value5 : value7));
    arg3 = U32(load<U8>(arg2, 2112));
    store<U64>(arg2, 1992, load<U64>(value3, 8));
    store<U64>((arg2 + 2000u), 0u, load<U64>(value3, 16));
    store<F32>(arg2, 2108, value5);
    store<F32>(arg2, 2104, value6);
    store<F32>(arg2, 2100, value5);
    store<F32>(arg2, 2096, value6);
    store<F32>(arg2, 2092, value5);
    store<F32>(arg2, 2088, value6);
    store<U64>(arg2, 2064, 1092616192ull);
    store<U64>(arg2, 2056, 1092616192ull);
    store<U64>(arg2, 2048, 1092616192ull);
    if (arg3) goto done2;
    store<U8>(arg2, 2112, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(value3, 64);
}

// 原函式 2295
void recordwriters2295(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 maximum;
    F32 value14 = 0, value15 = 0, value16 = 0, real0;
    frame = clientmem::pushframe(112);
    value4 = arg2 + 2160u;
    if (load<U8>(arg2, 2344)) goto done2;
    store<U64>(frame, 8, (load<U64>((arg3 + 8u), 0u)));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    store<U64>(frame, 80, load<U64>(arg3, 8));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    value8 = load<F32>(frame, 4);
    real0 = value8;
    if (real0 < 0.0f) {
        store<U32>(frame, 4, 0u);
        value8 = 0.0f;
    }
    value9 = load<F32>(frame, 12);
    if (value9 < 0.0f) {
        store<U32>(frame, 12, 0u);
        value9 = 0.0f;
    }
    value5 = frame + 64u;
    store<U64>(value5, 0, load<U64>(frame, 8));
    store<U64>(frame, 56, load<U64>(frame, 0));
    recordwriters2294((frame + 88u), (arg2 + 8u), frame);
    store<U64>(frame, 48, load<U64>(frame, 104));
    store<U64>(frame, 40, load<U64>(frame, 96));
    value13 = load<F32>(frame, 108);
    maximum = __builtin_wasm_max_f32((value9 - value13), 0.0f);
    store<F32>(frame, 12, maximum);
    store<U64>(frame, 24, load<U64>(frame, 8));
    store<U64>(frame, 32, load<U64>(frame, 88));
    value14 = load<F32>(frame, 92);
    value8 = __builtin_wasm_max_f32((value8 - value14), 0.0f);
    store<F32>(frame, 4, value8);
    store<U64>(frame, 16, load<U64>(frame, 0));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((maximum + -15.0f), 0.0f)));
    store<F32>(frame, 4, (__builtin_wasm_max_f32((value8 + -15.0f), 0.0f)));
    value10 = load<F32>(frame, 104);
    value11 = load<F32>(frame, 96);
    value12 = load<F32>(frame, 88);
    value15 = load<F32>(frame, 100);
    value8 = 0.0f;
    value9 = 0.0f;
    value6 = load<U32>(arg2, 2136);
    if (value6) {
        value7 = arg2 + 2132u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 88u), value7, arg3);
            value16 = load<F32>(frame, 88);
            value8 = U32(value8 < value16) ? value16 : value8;
            value9 = value9 + load<F32>(frame, 92);
            ++arg3;
            word0 = arg3;
        } while (word0 != value6);
    }
    store<U64>(arg2, 2184, load<U64>(frame, 72));
    store<U64>((arg2 + 2192u), 0u, load<U64>(frame, 80));
    store<U64>((arg2 + 2232u), 0u, load<U64>(value5, 0));
    store<U64>(arg2, 2224, load<U64>(frame, 56));
    store<U64>((arg2 + 2256u), 0u, load<U64>(frame, 48));
    store<U64>((arg2 + 2248u), 0u, load<U64>(frame, 40));
    store<U64>(arg2, 2240, load<U64>(frame, 32));
    store<U64>((arg2 + 2272u), 0u, load<U64>(frame, 24));
    store<U64>(arg2, 2264, load<U64>(frame, 16));
    store<U64>((arg2 + 2312u), 0u, load<U64>(frame, 8));
    store<U64>(arg2, 2304, load<U64>(frame, 0));
    store<U64>(arg2, 2200, 0ull);
    store<F32>(arg2, 2180, (((value13 + 0.0f) + 15.0f) + value9));
    value10 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 2176, (U32(value8 > value10) ? value8 : value10));
    store<F32>(arg2, 2172, (((value15 + 0.0f) + 15.0f) + value9));
    value10 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(arg2, 2168, (U32(value8 > value10) ? value8 : value10));
    store<F32>(arg2, 2164, (((value14 + 0.0f) + 15.0f) + value9));
    value10 = U32(value12 > 0.0f) ? value12 : 0.0f;
    store<F32>(arg2, 2160, (U32(value8 > value10) ? value8 : value10));
    store<U64>((arg2 + 2208u), 0u, 0ull);
    store<U64>((arg2 + 2216u), 0u, 0ull);
    store<F32>(arg2, 2340, value9);
    store<F32>(arg2, 2336, value8);
    store<F32>(arg2, 2332, value9);
    store<F32>(arg2, 2328, value8);
    store<F32>(arg2, 2324, value9);
    store<F32>(arg2, 2320, value8);
    store<U64>(arg2, 2296, 4715268809856909312ull);
    store<U64>(arg2, 2288, 4715268809856909312ull);
    store<U64>(arg2, 2280, 4715268809856909312ull);
    if (load<U8>(arg2, 2344)) goto done2;
    store<U8>(arg2, 2344, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 112);
}

// 原函式 2296
void recordwriters2296(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
    U64 value8 = 0, value9 = 0;
    frame = clientmem::pushframe(16);
    recordwriters1064((frame + 8u), arg1, arg2, arg3);
    word0 = load<U32>(frame, 8);
    arg3 = load<U32>(arg1, 0);
    word1 = arg3;
    value4 = load<U32>(arg1, 12);
    if (word0 != (word1 + value4)) {
        value5 = load<U32>(frame, 8);
        store<U32>(arg1, 8, (load<U32>(arg1, 8) - 1u));
        arg2 = 254u;
        word1 = value4;
        value4 = value5 - arg3;
        value7 = value4 - 8u;
        value8 = load<U64>((arg3 + (word1 & value7)), 0u);
        value8 = (value8 & ((value8 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value8) goto done3;
        value9 = load<U64>(value5, 0);
        value9 = (value9 & ((value9 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value9) goto done3;
        word2 = U32(U64(__builtin_clzg(value8, 64))) >> 3;
        value6 = (word2 + (U32(U64(__builtin_ctzg(value9, 64))) >> 3)) < 8u;
        arg2 = value6 ? 4294967168u : 4294967294u;
    done3:;
        store<U8>((arg3 + value4), 0u, arg2);
        word0 = load<U32>(arg1, 0);
        arg3 = load<U32>(arg1, 12);
        store<U8>((word0 + ((arg3 & value7) + (arg3 & 7u))), 1u, arg2);
        store<U32>(arg1, 20, (load<U32>(arg1, 20) + value6));
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2301
U32 recordwriters2301(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, word0, word1, word2;
    value8 = 4294967292u;
    if (arg1 > 1114111u) goto done2;
    value5 = arg1 - 44032u;
    word0 = value5;
    value12 = arg4 & 24u;
    if (!(!U32(value12 ? U32(word0 <= 11171u) : 0u))) goto branch3;
    value10 = arg4 & 4294963199u;
    value7 = U32(load<U16>((((arg1 >> 7) & 33554430u) + 275344u), 0u)) + (arg1 & 255u);
repeat4:;
    value5 = arg1;
    value6 = arg4;
    word1 = value6;
    value11 = load<U16>(((value7 << 1) + 192912u), 0u);
    arg1 = value11 * 24u;
    value9 = load<U16>((arg1 + 25008u), 0u);
    if ((value9 ? 0u : (word1 & 64u))) goto done2;
    if (!(value6 & 32u)) goto done5;
    if (!(U32(load<U8>((arg1 + 25028u), 0u)) & 4u)) goto done5;
    return 0u;
done5:;
    if (!(value6 & 4096u)) goto done6;
    value7 = 32u;
    arg1 = 32u;
    arg4 = value10;
    if (value9 == 23u) goto repeat4;
    value7 = 39u;
    arg1 = 39u;
    switch ((value5 - 700u)) {
        case 0: goto repeat4;
        case 1: goto done7;
        case 2: goto done7;
        case 3: goto done7;
        case 4: goto done7;
        case 5: goto done7;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto repeat4;
        default: goto done8;
    }
done8:;
    if ((value5 - 8216u) < 2u) goto repeat4;
done7:;
    value7 = 45u;
    arg1 = 45u;
    if (value5 == 8722u) goto repeat4;
    if (value9 == 13u) goto repeat4;
    value7 = 47u;
    if (!(S32(value5) <= 8724)) goto branch16;
    arg1 = 47u;
    switch ((value5 - 8248u)) {
        case 0: goto done15;
        case 1: goto done12;
        case 2: goto done11;
        case 3: goto done9;
        case 4: goto done9;
        case 5: goto done9;
        case 6: goto done9;
        case 7: goto done9;
        case 8: goto done9;
        case 9: goto done9;
        case 10: goto done9;
        case 11: goto done9;
        case 12: goto repeat4;
        default: goto done17;
    }
done17:;
    switch ((value5 - 708u)) {
        case 0: goto done15;
        case 1: goto done9;
        case 2: goto done15;
        default: goto done9;
    }
branch16:;
    if (S32(value5) > 9000) goto done14;
    arg1 = 47u;
    switch ((value5 - 8725u)) {
        case 0: goto repeat4;
        case 1: goto done10;
        default: goto done18;
    }
done18:;
    if (value5 == 8758u) goto done13;
    if (value5 != 8963u) goto done9;
done15:;
    value7 = 94u;
    arg1 = 94u;
    goto repeat4;
done14:;
    switch ((value5 - 9001u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done19;
    }
done19:;
    switch ((value5 - 12296u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done9;
    }
done13:;
    value7 = 58u;
    arg1 = 58u;
    goto repeat4;
done12:;
    value7 = 60u;
    arg1 = 60u;
    goto repeat4;
done11:;
    value7 = 62u;
    arg1 = 62u;
    goto repeat4;
done10:;
    value7 = 92u;
    arg1 = 92u;
    goto repeat4;
done9:;
    value7 = 95u;
    arg1 = 95u;
    if (value5 == 717u) goto repeat4;
    if (value9 == 12u) goto repeat4;
    value7 = 96u;
    arg1 = 96u;
    if (value5 == 715u) goto repeat4;
    if (value5 != 8764u) {
        if (value5 != 8739u) goto done20;
        value7 = 124u;
        arg1 = 124u;
        goto repeat4;
    }
    value7 = 126u;
    arg1 = 126u;
    goto repeat4;
done20:;
    if ((value6 & 384u) != 384u) goto done6;
    value7 = 10u;
    arg1 = 10u;
    if ((value9 & 65534u) == 24u) goto repeat4;
done6:;
    value8 = 0u;
    if (((value9 - 6u) & 65535u) < 3u) goto done2;
    if (!(value6 & 1024u)) goto done22;
    arg1 = load<U16>(((value11 * 24u) + 25018u), 0u);
    if (arg1 == 65535u) goto done22;
    return recordreaders2280(arg1, arg2, arg3, value6, arg5);
done22:;
    if (!value12) goto done23;
    arg1 = value11 * 24u;
    arg4 = load<U16>((arg1 + 25016u), 0u);
    if (arg4 == 65535u) goto done23;
    if (!(value6 & 4u)) {
        if (load<U16>((arg1 + 25014u), 0u)) goto done23;
    }
    return recordreaders2280(arg4, arg2, arg3, value6, arg5);
done23:;
    if (!(value6 & 2048u)) goto done25;
    value6 = load<U32>(arg5, 0);
    arg4 = U32(load<U8>(((value11 * 24u) + 25029u), 0u));
    if (arg5) {
        arg1 = load<U32>(arg5, 0);
        if (arg1) goto done27;
    }
    arg1 = value6;
    if (arg1) goto done27;
    value6 = 1u;
    goto done26;
done27:;
    if (U32(arg4 == 3u) & U32(arg1 == 2u)) goto done29;
    value6 = 1u;
    if ((arg4 - 2u) < 3u) goto done26;
    if ((arg1 - 2u) < 3u) goto done26;
    switch ((arg1 - 6u)) {
        case 0: goto done31;
        case 1: goto done32;
        case 2: goto done30;
        case 3: goto done32;
        default: goto done30;
    }
done32:;
    if ((arg4 - 7u) >= 2u) goto done30;
    goto done29;
done31:;
    value6 = arg4 - 6u;
    if (value6 >= 5u) goto done30;
    if (((27u >> (value6 & 31)) & 1u)) goto done29;
done30:;
    if (arg1 == 13u) goto done29;
    if (U32(arg4 == 8u) & U32((arg1 & 4294967293u) == 8u)) goto done29;
    if (((1u << (arg4 & 31)) & 20512u) ? U32(arg4 <= 14u) : 0u) goto done29;
    if (arg4 == 19u) {
        value6 = 0u;
        if (arg1 == 20u) goto done26;
    }
    value6 = U32(U32(arg4 != 11u) | U32(arg1 != 11u));
    goto done26;
done29:;
    value6 = 0u;
done26:;
    if (!arg5) goto branch34;
    value10 = load<U32>(arg5, 0);
    if (arg4 == 11u) {
        arg1 = 1u;
        if (value10 == 11u) goto done35;
    }
    arg1 = 19u;
    if (value10 != 19u) goto done37;
    switch ((arg4 - 5u)) {
        case 0: goto done35;
        case 1: goto done37;
        case 2: goto done37;
        case 3: goto done37;
        case 4: goto done37;
        case 5: goto done37;
        case 6: goto done37;
        case 7: goto done37;
        case 8: goto done37;
        case 9: goto done38;
        default: goto done37;
    }
done38:;
    arg1 = 20u;
    goto done35;
done37:;
    arg1 = arg4;
done35:;
    store<U32>(arg5, 0, arg1);
branch34:;
    if (!value6) goto done25;
    value8 = 2u;
    if (S32(arg3) <= 0) goto done2;
    store<U32>(arg2, 0, 65535u);
    if (arg3 == 1u) goto done2;
    store<U32>(arg2, 4, value5);
    return 2u;
done25:;
    value8 = 1u;
    if (S32(arg3) <= 0) goto done2;
    store<U32>(arg2, 0, value5);
    goto done2;
branch3:;
    if (S32(arg3) > 0) {
        arg1 = value5 & 65535u;
        arg4 = udiv(arg1, 588u);
        store<U32>(arg2, 0, (arg4 | 4352u));
        if (arg3 == 1u) goto done40;
        store<U32>(arg2, 4, ((udiv((((arg4 * 4294966708u) + value5) & 65535u), 28u)) + 4449u));
    }
    arg1 = urem((value5 & 65535u), 28u);
    if (!arg1) {
        return 2u;
    done40:;
        word2 = urem(arg1, 28u);
        return (word2 ? 3u : 2u);
    }
    value8 = 3u;
    if (S32(arg3) < 3) goto done2;
    store<U32>(arg2, 8, (arg1 + 4519u));
    return 3u;
done2:;
    return value8;
}

// 原函式 2305
void recordwriters2305(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, real1;
    U32 value8 = 0, word0, word2;
    value8 = arg2 + 56u;
    if (load<U8>(arg2, 160)) goto done2;
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 12);
    arg3 = arg2 + 4u;
    localization2303(arg3);
    value7 = paths389(arg3);
    store<F32>(arg2, 132, (__builtin_wasm_max_f32((value6 + -250.0f), 0.0f)));
    store<F32>(arg2, 128, value5);
    store<F32>(arg2, 124, (__builtin_wasm_max_f32((value4 + -250.0f), 0.0f)));
    store<F32>(arg2, 120, value3);
    store<U64>(arg2, 112, 4862198748840329216ull);
    store<U64>(arg2, 104, 4862198748840329216ull);
    store<U64>(arg2, 96, 4862198748840329216ull);
    store<F32>(arg2, 92, value6);
    store<F32>(arg2, 88, value5);
    store<F32>(arg2, 84, value4);
    store<F32>(arg2, 80, value3);
    value4 = load<F32>(arg2, 48);
    value3 = F32((F64(value4) * 1.4));
    store<F32>(arg2, 156, value3);
    store<F32>(arg2, 148, value3);
    store<F32>(arg2, 140, value3);
    value3 = value3 + 250.0f;
    store<F32>(arg2, 76, value3);
    store<F32>(arg2, 68, value3);
    store<F32>(arg2, 60, value3);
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
    store<F32>(word0, 152, value3);
    store<F32>(arg2, 144, value3);
    store<F32>(arg2, 136, value3);
    value3 = U32(value3 > 500.0f) ? value3 : 500.0f;
    store<F32>(arg2, 72, value3);
    store<F32>(arg2, 64, value3);
    store<F32>(arg2, 56, value3);
    if (load<U8>(arg2, 160)) goto done2;
    store<U8>(arg2, 160, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value8, 0));
    store<U64>(arg1, 16, load<U64>(value8, 16));
    store<U64>(arg1, 8, load<U64>(value8, 8));
}

// 原函式 2309
void recordwriters2309(U32 input) {
    if (load<U8>(input, 164)) {
        store<U8>(input, 164, 0u);
    }
}

// 原函式 2310
void recordwriters2310(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, real1;
    U32 value8 = 0, word0, word2;
    value8 = arg2 + 56u;
    if (load<U8>(arg2, 160)) goto done2;
    value3 = load<F32>(arg3, 0);
    value4 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 12);
    arg3 = arg2 + 4u;
    localization2308(arg3);
    value7 = paths389(arg3);
    store<F32>(arg2, 132, (__builtin_wasm_max_f32((value6 + -250.0f), 0.0f)));
    store<F32>(arg2, 128, value5);
    store<F32>(arg2, 124, (__builtin_wasm_max_f32((value4 + -250.0f), 0.0f)));
    store<F32>(arg2, 120, value3);
    store<U64>(arg2, 112, 4862198748840329216ull);
    store<U64>(arg2, 104, 4862198748840329216ull);
    store<U64>(arg2, 96, 4862198748840329216ull);
    store<F32>(arg2, 92, value6);
    store<F32>(arg2, 88, value5);
    store<F32>(arg2, 84, value4);
    store<F32>(arg2, 80, value3);
    value4 = load<F32>(arg2, 48);
    value3 = F32((F64(value4) * 1.4));
    store<F32>(arg2, 156, value3);
    store<F32>(arg2, 148, value3);
    store<F32>(arg2, 140, value3);
    value3 = value3 + 250.0f;
    store<F32>(arg2, 76, value3);
    store<F32>(arg2, 68, value3);
    store<F32>(arg2, 60, value3);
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
    store<F32>(word0, 152, value3);
    store<F32>(arg2, 144, value3);
    store<F32>(arg2, 136, value3);
    value3 = U32(value3 > 500.0f) ? value3 : 500.0f;
    store<F32>(arg2, 72, value3);
    store<F32>(arg2, 64, value3);
    store<F32>(arg2, 56, value3);
    if (load<U8>(arg2, 160)) goto done2;
    store<U8>(arg2, 160, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value8, 0));
    store<U64>(arg1, 16, load<U64>(value8, 16));
    store<U64>(arg1, 8, load<U64>(value8, 8));
}

// 原函式 2312
U32 recordwriters2312(U32 arg1, U32 arg2) {
    U32 word0;
    arg1 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    arg2 = (arg1 & 65280u) >> 8;
    if (clientstate::discoveryactive::get()) {
        word0 = load<U32>((((((arg1 & 255u) * 10u) + arg2) << 2) + 5650824u), 0u);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0 - equippedcount(arg1, arg2);
    return U32(U32(S32(arg1) > 0) ? arg1 : 0u);
}

// 原函式 2321
U32 recordwriters2321(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 worldactive2;
    U32 value7 = 0, word0;
    frame = clientmem::pushframe(16);
    if (load<U8>(input, 80)) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!(load<U32>((worldactive2 ? clientmem::worldbase : 0u), 584u))) goto done2;
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 592u);
    value1 = load<U32>(word0, 0);
    if (!value1) goto done2;
    value1 = load<U32>(value1, 12);
    if (!value1) goto done2;
    word0 = load<U32>(value1, 64);
    if (!load<U8>(word0, 12)) goto done2;
    value1 = load<U32>(value1, 96);
    if (!load<U8>(value1, 16)) goto done2;
    value6 = U32(load<U8>(value1, 15));
    value1 = U32(load<U8>(value1, 14));
    recordwriters761((frame + 8u));
    if (load<U32>(frame, 12) <= value1) goto done2;
    recordwriters761((frame + 8u));
    value4 = load<U32>(frame, 8);
    if (!value4) goto done2;
    value2 = value4 + (value1 * 88u);
    value1 = load<U8>(value2, 0);
    if (!value1) {
        value2 = 1u;
        goto done2;
    }
    value2 = value2 + 4u;
    value7 = value2 + (value1 << 3);
    value1 = U32(clientstate::discoveryinit::get());
    do {
        value5 = U32(load<U8>(value2, 0));
        if (!(value1 & 1u)) {
            clientstate::discoveryinit::set(1u);
        }
        value1 = 1u;
        if (!clientstate::discoveryloaded::get()) {
            strings394();
            clientstate::discoveryloaded::set(1u);
            value1 = U32(clientstate::discoveryinit::get());
        }
        value4 = 0u;
        if (clientstate::discoveryactive::get()) {
            value4 = load<U32>(((((value5 * 10u) + value6) << 2) + 5650824u), 0u);
        }
        word0 = load<U32>(input, 60);
        value5 = word0 * load<U32>(value2, 4);
        if (!(value5 <= value4)) goto branch10;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value7);
branch10:;
    value2 = U32(value4 >= value5);
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2324
void recordwriters2324(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    word0 = arg3;
    word1 = 0u;
    if (arg2 == 31u) goto done2;
    if (!arg2) {
        word1 = U32(load<U8>(arg1, 6)) - 1u;
        goto done2;
    }
    word1 = U32(load<U8>(arg1, 6)) >> 1;
done2:;
    arg2 = word1;
    store<U8>(word0, 6, word1);
    arg2 = U32(load<U8>(arg1, 6)) - arg2;
    store<U8>(arg1, 6, arg2);
    value7 = arg1 + 8u;
    word0 = arg1;
    value6 = load<U8>(arg3, 6);
    if (value6) {
        value5 = value7 + ((arg2 & 255u) << 3);
        arg2 = arg3 + 8u;
        value10 = (value6 - 1u) & 536870911u;
        value8 = value6 & 7u;
        if (!value8) {
            value3 = value5;
            goto done5;
        }
        value3 = value5;
        do {
            store<U64>(arg2, 0, load<U64>(value3, 0));
            arg2 = arg2 + 8u;
            value3 = value3 + 8u;
            ++value4;
            word1 = value4;
        } while (word1 != value8);
    done5:;
        if (value10 >= 7u) {
            value4 = value5 + (value6 << 3);
            do {
                store<U64>(arg2, 0, load<U64>(value3, 0));
                store<U64>(arg2, 8, load<U64>(value3, 8));
                store<U64>(arg2, 16, load<U64>(value3, 16));
                store<U64>(arg2, 24, load<U64>(value3, 24));
                store<U64>(arg2, 32, load<U64>(value3, 32));
                store<U64>(arg2, 40, load<U64>(value3, 40));
                store<U64>(arg2, 48, load<U64>(value3, 48));
                store<U64>(arg2, 56, load<U64>(value3, 56));
                arg2 = arg2 + 64u;
                value3 = value3 + 64u;
                word1 = value3;
            } while (word1 != value4);
        }
        word1 = load<U8>(arg1, 6);
        goto done4;
    }
    word1 = arg2;
done4:;
    arg2 = word1 - 1u;
    store<U8>(word0, 6, arg2);
    value8 = value7 + ((arg2 & 255u) << 3);
    value6 = load<U32>(arg1, 0);
    value3 = load<U8>(value6, 6);
    word0 = value3;
    value9 = load<U8>(arg1, 4);
    if (word0 <= value9) goto done10;
    value7 = value6 + 8u;
    value4 = value3 - 1u;
    value10 = value7 + (value4 << 3);
    store<U64>((value7 + (value3 << 3)), 0u, load<U64>(value10, 0));
    if (value4 <= value9) goto done10;
    value5 = value3 - 2u;
    if (!(((value9 ^ 4294967295u) + value3) & 1u)) {
        arg2 = value4;
        value4 = value3;
        goto done11;
    }
    arg2 = value7 + (value5 << 3);
    store<U16>(value10, 0, U32(load<U16>(arg2, 0)));
    store<U32>(value10, 4, load<U32>(arg2, 4));
    arg2 = value5;
done11:;
    if (value5 == value9) goto done10;
    do {
        value5 = value7 + (arg2 << 3);
        value4 = ((value4 << 3) + value7) - 16u;
        store<U16>(value5, 0, U32(load<U16>(value4, 0)));
        store<U32>(value5, 4, load<U32>(value4, 4));
        value4 = arg2 - 1u;
        value3 = value7 + (value4 << 3);
        arg2 = arg2 - 2u;
        value5 = value7 + (arg2 << 3);
        store<U16>(value3, 0, U32(load<U16>(value5, 0)));
        store<U32>(value3, 4, load<U32>(value5, 4));
    } while (arg2 > value9);
    value3 = U32(load<U8>(value6, 6));
done10:;
    store<U64>((value6 + (value9 << 3)), 8u, load<U64>(value8, 0));
    arg2 = value3 + 1u;
    store<U8>(value6, 6, arg2);
    if (load<U8>(value6, 7)) goto done14;
    value7 = value9 + 1u;
    word0 = value7;
    value4 = arg2 & 255u;
    word1 = value4;
    if (word0 >= word1) goto done14;
    value6 = value6 + 256u;
    value10 = (value4 - value9) - 2u;
    value8 = ((value9 ^ 4294967295u) + value4) & 3u;
    if (!value8) {
        arg2 = value4;
        goto done15;
    }
    value3 = 0u;
    do {
        arg2 = value4 - 1u;
        value5 = load<U32>((value6 + (arg2 << 2)), 0u);
        store<U32>((value6 + (value4 << 2)), 0u, value5);
        store<U8>(value5, 4, value4);
        value4 = arg2;
        ++value3;
        word0 = value3;
    } while (word0 != value8);
done15:;
    if (value10 < 3u) goto done14;
    do {
        value3 = arg2 - 1u;
        value5 = value6 + (value3 << 2);
        value4 = load<U32>(value5, 0);
        store<U32>((value6 + (arg2 << 2)), 0u, value4);
        store<U8>(value4, 4, arg2);
        word0 = value5;
        value8 = arg2 - 2u;
        value5 = value6 + (value8 << 2);
        value4 = load<U32>(value5, 0);
        store<U32>(word0, 0, value4);
        store<U8>(value4, 4, value3);
        word0 = value5;
        value3 = arg2 - 3u;
        value5 = value6 + (value3 << 2);
        value4 = load<U32>(value5, 0);
        store<U32>(word0, 0, value4);
        store<U8>(value4, 4, value8);
        arg2 = arg2 - 4u;
        value4 = load<U32>((value6 + (arg2 << 2)), 0u);
        store<U32>(value5, 0, value4);
        store<U8>(value4, 4, value3);
    } while (S32(arg2) > S32(value7));
done14:;
    value4 = load<U32>(arg1, 0);
    arg2 = U32(load<U8>(arg1, 4)) + 1u;
    store<U32>((value4 + (arg2 << 2)), 256u, arg3);
    store<U32>(arg3, 0, value4);
    store<U8>(arg3, 4, arg2);
    if (!load<U8>(arg1, 7)) {
        value8 = arg3 + 256u;
        value3 = arg1 + 256u;
        arg2 = 0u;
        do {
            value4 = arg2 + 1u;
            word1 = value3 + ((value4 + U32(load<U8>(arg1, 6))) << 2);
            value5 = load<U32>(word1, 0);
            store<U32>((value8 + (arg2 << 2)), 0u, value5);
            store<U32>(value5, 0, arg3);
            store<U8>(value5, 4, arg2);
            value5 = U32(arg2 < U32(load<U8>(arg3, 6)));
            arg2 = value4;
        } while (value5);
    }
}

// 原函式 2337
void recordwriters2337(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, real0, real1, real2;
    U32 frame = 0, value19 = 0, value20 = 0;
    frame = clientmem::pushframe(48);
    value20 = arg2 + 12u;
    if (load<U8>(arg2, 60)) goto done2;
    value7 = __builtin_inff();
    value6 = __builtin_inff();
    value3 = __builtin_inff();
    value4 = __builtin_inff();
    value5 = load<F32>(arg2, 92);
    real0 = value5;
    if (!U32(real0 >= 0.0f)) goto done3;
    value19 = load<U32>(arg2, 64);
    if (value19 <= 1u) {
        real1 = load<F32>(arg3, 8);
        real2 = load<F32>(arg2, 740);
        value3 = load<F32>(arg2, 732) * 0.5f;
        value3 = real2 + (value3 + (value3 + load<F32>(arg2, 736)));
        value6 = value5 * (real1 - value3);
        value4 = value5 * (load<F32>(arg3, 0) - value3);
    }
    value3 = __builtin_inff();
    switch (value19) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    real1 = load<F32>(arg3, 12);
    real2 = load<F32>(arg2, 740);
    value3 = load<F32>(arg2, 732) * 0.5f;
    value3 = real2 + (value3 + (value3 + load<F32>(arg2, 736)));
    value7 = (value5 * (real1 - value3)) + -10.0f;
    value3 = (value5 * (load<F32>(arg3, 4) - value3)) + -10.0f;
done3:;
    value19 = load<U32>(arg2, 8);
    store<F32>(frame, 20, __builtin_wasm_max_f32(value7, 0.0f));
    store<F32>(frame, 16, __builtin_wasm_max_f32(value6, 0.0f));
    store<F32>(frame, 12, __builtin_wasm_max_f32(value3, 0.0f));
    store<F32>(frame, 8, __builtin_wasm_max_f32(value4, 0.0f));
    indirect1528((frame + 24u), value19, (frame + 8u));
    value3 = load<F32>(frame, 32) + 0.0f;
    value12 = U32(value3 > value4) ? value3 : value4;
    value13 = load<F32>(frame, 36) + 10.0f;
    value9 = load<F32>(frame, 44) + 10.0f;
    value10 = load<F32>(frame, 28) + 10.0f;
    if (!U32(load<F32>(arg2, 92) >= 0.0f)) goto done6;
    value19 = load<U32>(arg2, 64);
    if (value19 <= 1u) {
        real1 = load<F32>(arg2, 740);
        value3 = load<F32>(arg2, 732) * 0.5f;
        value3 = real1 + (value3 + (value3 + load<F32>(arg2, 736)));
        value12 = value12 + value3;
        value6 = value6 + value3;
        value4 = value4 + value3;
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
    value7 = load<F32>(arg3, 0);
    value3 = 0.0f;
    do {
        value14 = value7;
        value7 = value3;
        real0 = value7;
        value3 = value14;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg3, 4);
    do {
        value15 = value3;
        value3 = value8;
        real0 = value3;
        value8 = value15;
        real1 = value8;
    } while (real0 > real1);
    value8 = load<F32>(arg3, 8);
    value5 = 0.0f;
    do {
        value16 = value8;
        value8 = value5;
        real0 = value8;
        value5 = value16;
        real1 = value5;
    } while (real0 > real1);
    value5 = load<F32>(arg3, 12);
    do {
        value17 = value5;
        value5 = value11;
        real0 = value5;
        value11 = value17;
        real1 = value11;
    } while (real0 > real1);
    store<F32>(arg2, 56, value9);
    store<F32>(arg2, 52, value6);
    store<F32>(arg2, 48, value13);
    store<F32>(arg2, 44, value12);
    store<F32>(arg2, 40, value10);
    store<F32>(arg2, 36, value4);
    store<U64>(arg2, 20, 0ull);
    store<F32>(arg2, 32, (U32(value5 > value9) ? value5 : (U32(value9 > value11) ? value11 : value9)));
    store<F32>(arg2, 28, (U32(value6 < value8) ? value8 : (U32(value6 > value16) ? value16 : value6)));
    store<F32>(arg2, 16, (U32(value3 > value10) ? value3 : (U32(value10 > value15) ? value15 : value10)));
    store<F32>(arg2, 12, (U32(value4 < value7) ? value7 : (U32(value4 > value14) ? value14 : value4)));
    if (load<U8>(arg2, 60)) goto done2;
    store<U8>(arg2, 60, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value20, 0));
    store<U64>(arg1, 16, load<U64>(value20, 16));
    store<U64>(arg1, 8, load<U64>(value20, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 2339
void recordwriters2339(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, real1, real2;
    U32 value6 = 0, value7 = 0, frame = 0, value9 = 0, word0, word1;
    U32 word2;
    U32 worldactive2;
    F64 decimal2;
    frame = clientmem::pushframe(16);
    if (load<U8>(arg2, 156)) goto done2;
    value7 = load<U32>(arg2, 8);
    if (value7) {
        value9 = arg2 + 4u;
        do {
            browserhooks562((frame + 8u), value9, value6);
            value2 = load<F32>(frame, 8);
            value3 = U32(value2 > value3) ? value2 : value3;
            value4 = value4 + load<F32>(frame, 12);
            ++value6;
            word0 = value6;
        } while (word0 != value7);
    }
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
    value2 = 0.0f;
    word0 = arg2;
    real1 = 0.0f;
    if (load<U8>(5704624u, 0)) goto done6;
    real1 = 0.0f;
    value6 = load<U8>(5704560u, 0);
    word2 = value6;
    if (!word2) goto done6;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word1 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    value7 = load<U32>(word1, 0);
    if (!load<U8>(value7, 4)) goto done7;
    if (!load<U8>(value7, 7)) goto done7;
    if (value6 > 118u) goto done7;
    real1 = 0.0f;
    value7 = load<U32>(value7, 1388);
    decimal2 = load<F64>(value7, 536);
    if (decimal2 >= (F64((load<U64>(((value7 + (value6 << 3)) + 23360u), 0u))))) goto done6;
done7:;
    value6 = arg2 + 24u;
    localization2338(value6);
    real1 = paths389(value6);
    value5 = load<F32>(arg2, 68);
    value2 = value5 * load<F32>(arg2, 64);
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done8;
    }
    word2 = 2147483648u;
done8:;
    value2 = real1 + (F32(S32((word2 << 1))));
    real1 = F32((F64(value5) * 1.4));
done6:;
    value5 = real1;
    store<F32>(word0, 152, real1);
    store<F32>(arg2, 148, value2);
    store<F32>(arg2, 144, value5);
    store<F32>(arg2, 140, value2);
    store<F32>(arg2, 136, value5);
    store<F32>(arg2, 132, value2);
    store<F32>(arg2, 128, value4);
    store<F32>(arg2, 124, value3);
    store<F32>(arg2, 120, value4);
    store<F32>(arg2, 116, value3);
    store<F32>(arg2, 112, value4);
    store<F32>(arg2, 108, value3);
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value4 = U32(value4 < value5) ? value5 : value4;
    store<F32>(arg2, 104, value4);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value3 = U32(value2 > value3) ? value2 : value3;
    store<F32>(arg2, 100, value3);
    store<F32>(arg2, 96, value4);
    store<F32>(arg2, 92, value3);
    store<F32>(arg2, 88, value4);
    store<F32>(arg2, 84, value3);
    if (load<U8>(arg2, 156)) goto done2;
    store<U8>(arg2, 156, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 84));
    store<U64>(arg1, 16, load<U64>(arg2, 100));
    store<U64>(arg1, 8, load<U64>(arg2, 92));
    clientmem::popframe(frame, 16);
}

// 原函式 2341
void recordwriters2341(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 real1, real0;
    U64 value19 = 0, value20 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(arg2, 584)) goto done2;
    store<U64>(frame, 24, load<U64>(arg3, 8));
    store<U64>(frame, 16, load<U64>(arg3, 0));
    store<U64>((frame + 64u), 0u, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    recordwriters1529((frame + 88u), (arg2 + 4u), (frame + 16u));
    value9 = load<F32>(frame, 24);
    store<F32>(frame, 104, value9);
    value7 = load<F32>(frame, 96);
    value10 = load<F32>(frame, 16);
    value14 = U32(value7 > value10) ? value7 : value10;
    store<F32>(frame, 96, value14);
    store<U64>(frame, 48, load<U64>(frame, 104));
    store<U64>(frame, 40, load<U64>(frame, 96));
    store<F32>(frame, 88, value10);
    store<U64>(frame, 32, load<U64>(frame, 88));
    real1 = load<F32>(frame, 20);
    value16 = load<F32>(frame, 92);
    value7 = __builtin_wasm_max_f32((real1 - value16), 0.0f);
    store<F32>(frame, 20, value7);
    real1 = load<F32>(frame, 28);
    value17 = load<F32>(frame, 108);
    value8 = __builtin_wasm_max_f32((real1 - value17), 0.0f);
    store<F32>(frame, 28, value8);
    value18 = load<F32>(frame, 100);
    value4 = 1u;
    arg3 = 1u;
    do {
        value5 = arg3 & 255u;
        value6 = value5 - 104u;
        if (((1u << (value6 & 31)) & 16401u) ? U32(value6 <= 14u) : 0u) goto done5;
        if (!value5) goto done5;
        clientstate::ensurediscovery();
        if (!clientstate::discoveryactive::get()) goto done5;
        if ((load<U32>(((arg3 * 40u) + 5650852u), 0u))) goto done4;
    done5:;
        value4 = U32(arg3 < 118u);
        ++arg3;
        word0 = arg3;
    } while (word0 != 119u);
done4:;
    if (value4) {
        arg3 = load<U32>(arg2, 468);
        store<F32>(frame, 84, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
        store<F32>(frame, 80, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
        store<F32>(frame, 76, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
        store<F32>(frame, 72, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
        recordwriters2337((frame + 88u), (arg3 + 8u), (frame + 72u));
        value13 = load<F32>(frame, 100) + 20.0f;
        value11 = load<F32>(frame, 96) + 20.0f;
        value8 = load<F32>(frame, 104) + 20.0f;
        value12 = load<F32>(frame, 92) + 20.0f;
        value7 = load<F32>(frame, 88) + 20.0f;
        real0 = load<F32>(frame, 108) + 20.0f;
        goto done8;
    }
    real0 = paths389((arg2 + 420u));
    value8 = load<F32>(arg2, 464);
    value7 = value8 * load<F32>(arg2, 460);
    value7 = value7 + value7;
    real1 = value7;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done10;
    }
    word1 = 2147483648u;
done10:;
    value7 = (real0 + (F32(S32((word1 << 1))))) + 80.0f;
    value11 = value7;
    real0 = value11;
    value12 = (F32((F64(value8) * 1.4))) + 80.0f;
    value13 = value12;
    real0 = value13;
    value8 = value7;
    real0 = value12;
done8:;
    value15 = real0;
    store<U64>(frame, 80, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 96, load<U64>(frame, 40));
    store<U64>(frame, 104, load<U64>(frame, 48));
    store<U64>(frame, 8, load<U64>(frame, 24));
    store<U64>(frame, 72, load<U64>(frame, 56));
    store<U64>(frame, 88, load<U64>(frame, 32));
    store<U64>(frame, 0, load<U64>(frame, 16));
    store<F32>(arg2, 500, ((value17 + 0.0f) + value15));
    value9 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(arg2, 496, (U32(value8 > value9) ? value8 : value9));
    store<F32>(arg2, 492, ((value18 + 0.0f) + value13));
    value9 = U32(value14 > 0.0f) ? value14 : 0.0f;
    store<F32>(arg2, 488, (U32(value9 < value11) ? value11 : value9));
    store<F32>(arg2, 484, ((value16 + 0.0f) + value12));
    value10 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 480, (U32(value7 > value10) ? value7 : value10));
    arg3 = U32(load<U8>(arg2, 584));
    store<U64>(arg2, 512, load<U64>(frame, 80));
    store<U64>(arg2, 504, load<U64>(frame, 72));
    store<U64>(arg2, 520, load<U64>(frame, 88));
    store<U64>(arg2, 528, load<U64>(frame, 96));
    store<U64>(arg2, 536, load<U64>(frame, 104));
    value19 = load<U64>(frame, 8);
    value20 = load<U64>(frame, 0);
    store<F32>(arg2, 560, value7);
    store<U64>(arg2, 552, value19);
    store<F32>(arg2, 564, value12);
    store<F32>(arg2, 568, value11);
    store<F32>(arg2, 572, value13);
    store<F32>(arg2, 576, value8);
    store<F32>(arg2, 580, value15);
    store<U64>(arg2, 544, value20);
    if (arg3) goto done2;
    store<U8>(arg2, 584, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 480));
    store<U64>(arg1, 16, load<U64>(arg2, 496));
    store<U64>(arg1, 8, load<U64>(arg2, 488));
    clientmem::popframe(frame, 112);
}

// 原函式 2344
void recordwriters2344(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, scratch11 = 0;
    U32 frame = 0, value13 = 0, value14 = 0, value15 = 0, word0, word1;
    U32 word2;
    U64 value16 = 0, value17 = 0, value18 = 0, wide0, wide1;
    value6 = arg4 >> 7;
    value18 = (U64((arg4 & 127u))) * 72340172838076673ull;
    frame = load<U32>(arg2, 4);
    value7 = load<U32>(arg2, 0);
    value8 = load<U32>(arg2, 12);
repeat5:;
    value9 = value6 & value8;
    value17 = load<U64>((value7 + value9), 0u);
    value16 = value17 ^ value18;
    value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value16)) {
        do {
            scratch11 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value9) & value8;
            value6 = frame + (scratch11 * 12u);
            word0 = value6;
            if (load<U32>(word0, 0) == arg3) goto done6;
            value16 = (value16 - 1ull) & value16;
            wide0 = value16;
        } while (wide0 != 0ull);
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value10 = value10 + 8u;
        value6 = value10 + value9;
        goto repeat5;
    done6:;
        if (scratch11 != 4294967295u) goto done3;
    }
    value6 = 0u;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(arg2, 0);
    value8 = load<U32>(arg2, 12);
    arg3 = value8 & (arg4 >> 7);
    value16 = load<U64>((value7 + arg3), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value6 = value6 + 8u;
            arg3 = (value6 + arg3) & value8;
            value16 = load<U64>((value7 + arg3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value16;
        } while (!wide0);
    }
    arg3 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + arg3) & value8;
    value6 = load<U32>(arg2, 20);
    if (value6) goto done11;
    value6 = 0u;
    if (U32(load<U8>((arg3 + value7), 0u)) == 254u) goto done11;
    value7 = 0u;
    value8 = 0u;
    arg3 = load<U32>(arg2, 12);
    word0 = arg3;
    if (!word0) {
        rehashwordtriples(arg2, 1u);
        goto done12;
    }
    word0 = load<U32>(arg2, 8);
    if (word0 <= U32(U32(arg3 == 7u) ? 3u : ((arg3 - (arg3 >> 3)) >> 1))) {
        scratch11 = stackptr - 16u;
        value6 = load<U32>(arg2, 0);
        value10 = load<U32>(arg2, 12);
        value9 = value6 + value10;
        value13 = value9 + 1u;
        word0 = value13;
        if (word0 == value6) goto done15;
        arg3 = value6;
        value10 = value10 - 7u;
        value14 = ((value10 >> 3) + 1u) & 3u;
        if (value14) {
            do {
                value16 = load<U64>(arg3, 0) & 9259542123273814144ull;
                store<U64>(arg3, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                arg3 = arg3 + 8u;
                ++value8;
                word0 = value8;
            } while (word0 != value14);
        }
        if (value10 < 24u) goto done15;
        do {
            value16 = load<U64>(arg3, 0) & 9259542123273814144ull;
            store<U64>(arg3, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(arg3, 8) & 9259542123273814144ull;
            store<U64>(arg3, 8, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(arg3, 16) & 9259542123273814144ull;
            store<U64>(arg3, 16, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value16 = load<U64>(arg3, 24) & 9259542123273814144ull;
            store<U64>(arg3, 24, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            arg3 = arg3 + 32u;
            word0 = arg3;
        } while (word0 != value13);
    done15:;
        value16 = load<U64>(value6, 0);
        store<U8>(value9, 0, 255u);
        store<U64>(value9, 1, value16);
        word0 = arg2;
        value9 = load<U32>(arg2, 12);
        if (value9) {
            do {
                value10 = load<U32>(arg2, 0);
                value15 = value10 + value7;
                if (U32(load<U8>(value15, 0)) != 254u) goto done21;
                value13 = value7 * 12u;
                word1 = value13 + load<U32>(arg2, 4);
                value16 = U64(load<U32>(word1, 0)) * 3432918353ull;
                value14 = U32(((value16 >> (32ull & 63)) ^ value16));
                value6 = (value14 >> 7) & value9;
                arg3 = value6;
                word1 = arg3;
                value16 = load<U64>((value6 + value10), 0u);
                value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value16) {
                    value8 = 0u;
                    arg3 = value6;
                    do {
                        value8 = value8 + 8u;
                        arg3 = (value8 + arg3) & value9;
                        value16 = load<U64>((value10 + arg3), 0u);
                        value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value16;
                    } while (!wide1);
                }
                arg3 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + arg3) & value9;
                if ((value9 & ((arg3 - value6) ^ (value7 - value6))) <= 7u) {
                    arg3 = value14 & 127u;
                    store<U8>(value15, 0, arg3);
                    word1 = load<U32>(arg2, 0);
                    value6 = load<U32>(arg2, 12);
                    store<U8>((word1 + ((value6 & (value7 - 8u)) + (value6 & 7u))), 1u, arg3);
                    goto done21;
                }
                value6 = arg3 + value10;
                value8 = U32(load<U8>(value6, 0));
                word1 = value6;
                value6 = value14 & 127u;
                store<U8>(word1, 0, value6);
                word1 = load<U32>(arg2, 0);
                value9 = load<U32>(arg2, 12);
                store<U8>((word1 + ((value9 & (arg3 - 8u)) + (value9 & 7u))), 1u, value6);
                value6 = load<U32>(arg2, 4);
                if (value8 == 128u) {
                    arg3 = value6 + (arg3 * 12u);
                    value6 = value6 + value13;
                    store<U64>(arg3, 0, load<U64>(value6, 0));
                    store<U32>(arg3, 8, load<U32>(value6, 8));
                    store<U8>((load<U32>(arg2, 0) + value7), 0u, 128u);
                    word1 = load<U32>(arg2, 0);
                    arg3 = load<U32>(arg2, 12);
                    store<U8>((word1 + ((arg3 & (value7 - 8u)) + (arg3 & 7u))), 1u, 128u);
                    goto done21;
                }
                value8 = value6 + value13;
                store<U32>(scratch11, 8, load<U32>(value8, 8));
                store<U64>(scratch11, 0, load<U64>(value8, 0));
                arg3 = arg3 * 12u;
                value6 = value6 + arg3;
                store<U64>(value8, 0, load<U64>(value6, 0));
                store<U32>(value8, 8, load<U32>(value6, 8));
                arg3 = load<U32>(arg2, 4) + arg3;
                store<U64>(arg3, 0, load<U64>(scratch11, 0));
                store<U32>(arg3, 8, load<U32>(scratch11, 8));
                --value7;
            done21:;
                ++value7;
                word1 = value7;
                value9 = load<U32>(arg2, 12);
                word2 = value9;
            } while (word1 != word2);
            word1 = U32(value7 == 7u) ? 6u : (value7 - (value7 >> 3));
            goto done19;
        }
        word1 = 0u;
    done19:;
        store<U32>(word0, 20, (word1 - load<U32>(arg2, 8)));
        goto done12;
    }
    rehashwordtriples(arg2, ((arg3 << 1) | 1u));
done12:;
    value7 = load<U32>(arg2, 0);
    probehashslot((frame + 8u), value7, load<U32>(arg2, 12), arg4);
    arg3 = load<U32>(frame, 8);
    value6 = load<U32>(arg2, 20);
done11:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U32>(arg2, 20, U32(value6 - U32(U32(load<U8>((arg3 + value7), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    arg6 = load<U32>(arg6, 0);
    value6 = arg3 * 12u;
    value7 = value6 + load<U32>(arg2, 4);
    word1 = load<U32>(arg5, 0);
    store<U32>(value7, 0, load<U32>(word1, 0));
    store<U64>(value7, 4, load<U64>(arg6, 0));
    arg5 = arg4 & 127u;
    store<U8>((arg3 + load<U32>(arg2, 0)), 0u, arg5);
    arg4 = 1u;
    word0 = load<U32>(arg2, 0);
    arg6 = load<U32>(arg2, 12);
    store<U8>((word0 + ((arg6 & (arg3 - 8u)) + (arg6 & 7u))), 1u, arg5);
    value6 = load<U32>(arg2, 4) + value6;
    word0 = arg3 + load<U32>(arg2, 0);
    goto done2;
done3:;
    arg4 = 0u;
    word0 = value7 + scratch11;
done2:;
    arg2 = word0;
    store<U8>(arg1, 8, arg4);
    store<U32>(arg1, 4, value6);
    store<U32>(arg1, 0, arg2);
}

// 原函式 2349
void recordwriters2349() {
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    if (load<U8>(5650632u, 0)) {
        owners991(5650520u);
        store<U8>(5650632u, 0, 0u);
    }
    browserhooks732(416718u);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        indirect1284();
        clientstate::discoveryactive::set(0u);
    }
}

// 原函式 2359
void recordwriters2359(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    word0 = frame;
    value6 = frame + 37u;
    value5 = frame + 16u;
    value2 = value6 - value5;
    if (S32(value2) <= 19) {
        word1 = 61u;
        value3 = S32(((64u - (U32(U64(__builtin_clzg((arg2 | 1ull), 64))))) * 1233u)) >> (12 & 31);
        if (S32(value2) < S32(U32(value3 + U32((load<U64>(((value3 << 3) + 4610176u), 0u)) <= arg2)))) goto done2;
    }
    if (arg2 <= 99999999ull) {
        word1 = writeuptoeightdigits(value5, U32(arg2));
        goto done4;
    }
    if (arg2 <= 9999999999999999ull) {
        value7 = udiv(arg2, 100000000ull);
        word1 = writeuptoeightdigits(value5, U32(value7));
        value2 = U32(((value7 * 4194967296ull) + arg2));
        value3 = udiv(value2, 10000u);
        word1 = writefourdigits(word1, value3);
        word1 = writefourdigits(word1, ((value3 * 4294957296u) + value2));
        goto done4;
    }
    value7 = udiv(arg2, 10000000000000000ull);
    word1 = writeuptofourdigits(value5, U32(value7));
    value7 = (value7 * 18436744073709551616ull) + arg2;
    arg2 = udiv(value7, 100000000ull);
    value2 = U32(arg2);
    value3 = udiv(value2, 10000u);
    word1 = writefourdigits(word1, value3);
    word1 = writefourdigits(word1, ((value3 * 4294957296u) + value2));
    value2 = U32(((arg2 * 4194967296ull) + value7));
    value3 = udiv(value2, 10000u);
    word1 = writefourdigits(word1, value3);
    word1 = writefourdigits(word1, ((value3 * 4294957296u) + value2));
done4:;
    value6 = word1;
    word1 = 0u;
done2:;
    store<U32>(word0, 12, word1);
    store<U32>(frame, 8, value6);
    word2 = load<U32>(frame, 8);
    word0 = inittextrange(arg1, value5, word2);
    clientmem::popframe(frame, 48);
}

// 原函式 2361
void recordwriters2361(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(16);
    recordwriters596(frame, arg2, (arg2 + arg3), (frame + 12u));
    word0 = arg1;
    arg2 = load<U32>(frame, 4);
    if (!U32(U32(arg2 != 68u) & U32(arg2 != 28u))) {
        store<U8>(arg1, 0, 0u);
        word1 = 0u;
        goto done2;
    }
    store<U32>(arg1, 0, load<U32>(frame, 12));
    word1 = 1u;
done2:;
    store<U8>(word0, 4, word1);
    clientmem::popframe(frame, 16);
}

// 原函式 2362
void initsignedtext(U32 dest, U32 value) {
    const U32 frame = clientmem::pushframe(32);
    const U32 begin = frame + 21u;
    const U32 end = frame + 32u;
    U32 digits = begin;
    if (begin != end && S32(value) < 0) {
        store<U8>(digits, 0, '-');
        ++digits;
        value = 0u - value;
    }
    formatunsigneddecimal(frame + 8u, digits, end, value);
    inittextrange(dest, begin, load<U32>(frame, 8));
    stackptr = end;
}

// 原函式 2365
void recordwriters2365(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, value9 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U8>(arg1, 4, 0u);
    store<U16>(arg1, 0, 0u);
    store<U32>(arg1, 12, 0u);
    value9 = U32(load<U8>(arg1, 9)) & 4294967294u;
    store<U8>(arg1, 9, value9);
    value7 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value3 = load<U32>(arg2, 8);
        value4 = value3 + 1u;
        store<U32>(arg2, 8, value4);
        value2 = value3 + 2u;
        word0 = value2;
        if (word0 > value5) goto done7;
        store<U32>(arg2, 8, value2);
        value4 = load<S8>((value4 + value7), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done8;
        if (value2 == value5) goto done8;
        value4 = 0u;
        value3 = value3 + 3u;
        if (value3 <= value5) goto done10;
        value3 = value2;
        goto done9;
    }
    value3 = load<U32>(arg2, 8);
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done7;
    store<U32>(arg2, 8, value2);
    value4 = load<S8>((value3 + value7), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done8;
    if (value2 == value5) goto done8;
    value4 = 0u;
    value3 = value3 + 2u;
    if (value5 < value3) {
        value3 = value2;
        goto done12;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done12:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done8;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done8;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done16;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done16:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done8;
    if (value2 == value5) goto done8;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done18;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done18:;
    value6 = ((value4 & 127u) << 21) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done8;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done8;
    }
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done8;
    }
    store<U32>(arg2, 8, value2);
    value6 = (U32(load<U8>((value3 + value7), 0u)) << 28) | value6;
    goto done8;
done10:;
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done9:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done8;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done8;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done25;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done25:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done8;
    if (value2 == value5) goto done8;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done27;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done27:;
    value6 = ((value4 & 127u) << 21) | value6;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done8;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done8;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done31;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u)) << 28;
done31:;
    value6 = value4 | value6;
done8:;
    if (value6 > 3u) goto done2;
    switch (value6) {
        case 0: goto done7;
        case 1: goto done6;
        case 2: goto done5;
        case 3: goto done4;
        default: goto done3;
    }
done7:;
    recordwriters479(frame, arg2);
    store<U16>(arg1, 0, U32(load<U16>(frame, 0)));
    goto done3;
done6:;
    recordwriters856((frame + 8u), arg2);
    value2 = U32(load<U16>(frame, 8));
    store<U8>(arg1, 4, 1u);
    store<U16>(arg1, 0, value2);
    goto done3;
done5:;
    value6 = 0u;
    value3 = value2 + 1u;
    if (value3 > value5) goto done33;
    store<U32>(arg2, 8, value3);
    value4 = load<S8>((value2 + value7), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done33;
    if (value3 == value5) goto done33;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done34;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done34:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done33;
    if (value2 == value5) goto done33;
    value3 = value2 + 1u;
    if (value3 > value5) goto done33;
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done33;
    if (value3 == value5) goto done33;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done33;
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done33;
    if (value2 == value5) goto done33;
    ++value2;
    word0 = value2;
    if (word0 > value5) goto done33;
    store<U32>(arg2, 8, value2);
done33:;
    store<U8>(arg1, 4, 2u);
    store<U8>(arg1, 0, value6);
    goto done3;
done4:;
    value6 = 0u;
    value3 = value2 + 1u;
    if (value3 > value5) goto done36;
    store<U32>(arg2, 8, value3);
    value4 = load<S8>((value2 + value7), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done36;
    if (value3 == value5) goto done36;
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done37;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done37:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done36;
    if (value2 == value5) goto done36;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done39;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done39:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done36;
    if (value3 == value5) goto done36;
    value2 = 0u;
    value4 = value3 + 1u;
    if (value5 < value4) {
        value4 = value3;
        goto done41;
    }
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done41:;
    value6 = ((value2 & 127u) << 21) | value6;
    if (S32(S8(value2)) >= 0) goto done36;
    if (value4 == value5) goto done36;
    value2 = 0u;
    value3 = value4 + 1u;
    if (value5 >= value3) {
        store<U32>(arg2, 8, value3);
        word0 = U32(load<U8>((value4 + value7), 0u)) << 28;
        goto done43;
    }
    word0 = 0u;
done43:;
    value6 = word0 | value6;
done36:;
    store<U8>(arg1, 4, 3u);
    store<U32>(arg1, 0, value6);
done3:;
    if (!load<U32>(arg2, 12)) {
        value2 = load<U32>(arg2, 8);
        goto done2;
    }
    store<U32>(arg2, 12, 0u);
    value2 = load<U32>(arg2, 8) + 1u;
    store<U32>(arg2, 8, value2);
done2:;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value4 <= load<U32>(arg2, 4)) {
        store<U32>(arg2, 8, value4);
        word0 = load<U32>(arg2, 0) + value2;
        value3 = U32(load<U8>(word0, 0));
    }
    store<U8>(arg1, 9, (value9 | ((value3 & 128u) >> 7)));
    value2 = value3 << 1;
    store<U8>(arg1, 8, U32(U32((value2 & 254u) == 254u) ? 4294967295u : value2));
    store<U32>(arg1, 12, recordwriters1234(arg2));
    clientmem::popframe(frame, 16);
}

// 原函式 2369
void recordwriters2369(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1;
    value8 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4);
    if (!(!load<U32>(arg1, 12))) goto branch3;
    value2 = load<U32>(arg1, 8);
    value3 = value2 + 1u;
    if (value5 < value3) {
        goto done4;
    }
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value8), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done4;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done4;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done8;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value8), 0u));
done8:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done4;
    if (value2 == value5) goto done4;
    value3 = value2 + 1u;
    if (value3 > value5) goto done4;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) {
        value2 = value3;
        goto done4;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done4;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done4;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value8), 0u))) >= 0) {
        value2 = value4;
        goto done4;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done4;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done4;
    }
    store<U32>(arg1, 8, value2);
done4:;
    store<U8>(arg2, 0, value6);
    value3 = value2 + 1u;
    if (value3 > value5) goto done16;
    value6 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value6), 0u);
    value7 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done16;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done16;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value6), 0u));
done19:;
    value7 = ((value4 & 127u) << 7) | value7;
    if (S32(S8(value4)) >= 0) goto done16;
    if (value2 == value5) goto done16;
    value3 = value2 + 1u;
    if (value3 > value5) goto done16;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value6), 0u))) >= 0) {
        value2 = value3;
        goto done16;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done16;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done16;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) {
        value2 = value4;
        goto done16;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done16;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done16;
    }
    store<U32>(arg1, 8, value2);
done16:;
    store<U8>(arg2, 1, value7);
    value7 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value6 = 0u;
        goto done27;
    }
    value8 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value8), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done27;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done27;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done31;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value8), 0u));
done31:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done27;
    if (value2 == value5) goto done27;
    value3 = value2 + 1u;
    if (value3 > value5) goto done27;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) {
        value2 = value3;
        goto done27;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done27;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done27;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value8), 0u))) >= 0) {
        value2 = value4;
        goto done27;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done27;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done27;
    }
    store<U32>(arg1, 8, value2);
done27:;
    store<U8>(arg2, 2, value6);
    value3 = value2 + 1u;
    if (value3 > value5) goto done2;
    value4 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value6 = load<S8>((value2 + value4), 0u);
    value7 = value6 & 127u;
    if (S32(value6) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value6 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done39;
    }
    store<U32>(arg1, 8, value2);
    value6 = U32(load<U8>((value3 + value4), 0u));
done39:;
    value7 = ((value6 & 127u) << 7) | value7;
    if (S32(S8(value6)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value3 = value2 + 1u;
    if (value3 > value5) goto done2;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value4), 0u))) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done2;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value4), 0u))) >= 0) goto done2;
    if (value2 == value5) goto done2;
    ++value2;
    word0 = value2;
    if (word0 > value5) goto done2;
    store<U32>(arg1, 8, value2);
    goto done2;
branch3:;
    store<U32>(arg1, 12, 0u);
    value9 = load<U32>(arg1, 8);
    value2 = value9 + 1u;
    store<U32>(arg1, 8, value2);
    value3 = value9 + 2u;
    if (value5 < value3) {
        goto done41;
    }
    store<U32>(arg1, 8, value3);
    value2 = load<S8>((value2 + value8), 0u);
    value6 = value2 & 127u;
    if (S32(value2) >= 0) {
        value2 = value3;
        goto done41;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done41;
    }
    value2 = value9 + 3u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done45;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value8), 0u));
done45:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done41;
    if (value2 == value5) goto done41;
    value3 = value2 + 1u;
    if (value3 > value5) goto done41;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) {
        value2 = value3;
        goto done41;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done41;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done41;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value8), 0u))) >= 0) {
        value2 = value4;
        goto done41;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done41;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done41;
    }
    store<U32>(arg1, 8, value2);
done41:;
    store<U8>(arg2, 0, value6);
    value3 = value2 + 1u;
    if (value3 > value5) goto done53;
    value6 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value6), 0u);
    value7 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done53;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done53;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done56;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value6), 0u));
done56:;
    value7 = ((value4 & 127u) << 7) | value7;
    if (S32(S8(value4)) >= 0) goto done53;
    if (value2 == value5) goto done53;
    value3 = value2 + 1u;
    if (value3 > value5) goto done53;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value6), 0u))) >= 0) {
        value2 = value3;
        goto done53;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done53;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done53;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) {
        value2 = value4;
        goto done53;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done53;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done53;
    }
    store<U32>(arg1, 8, value2);
done53:;
    store<U8>(arg2, 1, value7);
    value7 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value6 = 0u;
        goto done64;
    }
    value8 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value8), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done64;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done64;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done68;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value8), 0u));
done68:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done64;
    if (value2 == value5) goto done64;
    value3 = value2 + 1u;
    if (value3 > value5) goto done64;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value8), 0u))) >= 0) {
        value2 = value3;
        goto done64;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done64;
    }
    value4 = value3 + 1u;
    if (value5 < value4) {
        value2 = value3;
        goto done64;
    }
    store<U32>(arg1, 8, value4);
    if (S32(U32(load<S8>((value3 + value8), 0u))) >= 0) {
        value2 = value4;
        goto done64;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done64;
    }
    value2 = value4 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done64;
    }
    store<U32>(arg1, 8, value2);
done64:;
    store<U8>(arg2, 2, value6);
    value3 = value2 + 1u;
    if (value3 > value5) goto done2;
    value4 = load<U32>(arg1, 0);
    store<U32>(arg1, 8, value3);
    value6 = load<S8>((value2 + value4), 0u);
    value7 = value6 & 127u;
    if (S32(value6) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value6 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done76;
    }
    store<U32>(arg1, 8, value2);
    value6 = U32(load<U8>((value3 + value4), 0u));
done76:;
    value7 = ((value6 & 127u) << 7) | value7;
    if (S32(S8(value6)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value3 = value2 + 1u;
    if (value3 > value5) goto done2;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value4), 0u))) >= 0) goto done2;
    if (value3 == value5) goto done2;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done2;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value4), 0u))) >= 0) goto done2;
    if (value2 == value5) goto done2;
    ++value2;
    word0 = value2;
    if (word0 > value5) goto done2;
    store<U32>(arg1, 8, value2);
    store<U8>(arg2, 3, value7);
    return;
done2:;
    store<U8>(arg2, 3, value7);
}

// 原函式 2370
void recordwriters2370(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value3 = load<U32>(arg2, 8);
        value2 = value3 + 1u;
        store<U32>(arg2, 8, value2);
        value4 = value3 + 2u;
        if (value4 > value5) goto done2;
        store<U32>(arg2, 8, value4);
        value2 = load<S8>((value2 + value7), 0u);
        value8 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done2;
        }
        if (value4 != value5) goto done4;
        value2 = value4;
        goto done2;
    }
    value2 = load<U32>(arg2, 8);
    value4 = value2 + 1u;
    if (value4 > value5) goto done2;
    store<U32>(arg2, 8, value4);
    value3 = load<S8>((value2 + value7), 0u);
    value8 = value3 & 127u;
    if (S32(value3) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value2 + 2u;
    if (value5 < value2) {
        value2 = value4;
        goto done9;
    }
    store<U32>(arg2, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done9:;
    value8 = ((value3 & 127u) << 7) | value8;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value5 < value4) {
        value4 = value2;
        goto done11;
    }
    store<U32>(arg2, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done11:;
    value8 = ((value3 & 127u) << 14) | value8;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done2;
    }
    value3 = value4 + 1u;
    if (value5 < value3) {
        value2 = value4;
        goto done2;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done2;
    }
    value2 = value3 + 1u;
    if (value2 <= value5) goto done3;
    value2 = value3;
    goto done2;
done4:;
    value2 = value3 + 3u;
    if (value5 < value2) {
        value2 = value4;
        goto done18;
    }
    store<U32>(arg2, 8, value2);
    value6 = U32(load<U8>((value4 + value7), 0u));
done18:;
    value8 = ((value6 & 127u) << 7) | value8;
    if (S32(S8(value6)) >= 0) goto done2;
    if (value2 == value5) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value5 < value4) {
        value4 = value2;
        goto done20;
    }
    store<U32>(arg2, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done20:;
    value8 = ((value3 & 127u) << 14) | value8;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value5) {
        value2 = value4;
        goto done2;
    }
    value3 = value4 + 1u;
    if (value5 < value3) {
        value2 = value4;
        goto done2;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value4 + value7), 0u))) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value5) {
        value2 = value3;
        goto done2;
    }
    value2 = value3 + 1u;
    if (value2 <= value5) goto done3;
    value2 = value3;
    goto done2;
done3:;
    store<U32>(arg2, 8, value2);
done2:;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value3 > value5) goto done27;
    store<U32>(arg2, 8, value3);
    value6 = load<S8>((value2 + value7), 0u);
    value4 = value6 & 127u;
    if (S32(value6) >= 0) goto done27;
    if (value3 == value5) goto done27;
    value6 = 0u;
    value2 = value2 + 2u;
    if (value5 < value2) {
        value2 = value3;
        goto done28;
    }
    store<U32>(arg2, 8, value2);
    value6 = U32(load<U8>((value3 + value7), 0u));
done28:;
    value4 = ((value6 & 127u) << 7) | value4;
    if (S32(S8(value6)) >= 0) goto done27;
    if (value2 == value5) goto done27;
    value6 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done30;
    }
    store<U32>(arg2, 8, value3);
    value6 = U32(load<U8>((value2 + value7), 0u));
done30:;
    value4 = ((value6 & 127u) << 14) | value4;
    if (S32(S8(value6)) >= 0) goto done27;
    if (value3 == value5) goto done27;
    value2 = 0u;
    value6 = value3 + 1u;
    if (value5 < value6) {
        value6 = value3;
        goto done32;
    }
    store<U32>(arg2, 8, value6);
    value2 = U32(load<U8>((value3 + value7), 0u));
done32:;
    value4 = ((value2 & 127u) << 21) | value4;
    if (S32(S8(value2)) >= 0) goto done27;
    if (value5 == value6) goto done27;
    value2 = 0u;
    value3 = value6 + 1u;
    if (value5 >= value3) {
        store<U32>(arg2, 8, value3);
        word0 = U32(load<U8>((value6 + value7), 0u)) << 28;
        goto done34;
    }
    word0 = 0u;
done34:;
    value4 = word0 | value4;
done27:;
    store<U64>(arg1, 8, 0ull);
    store<U32>(arg1, 4, value4);
    store<U16>(arg1, 0, value8);
}

// 原函式 2371
void recordwriters2371(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(16);
    switch (arg3) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    recordwriters479((frame + 8u), arg1);
    store<U16>(arg2, 0, U32(load<U16>(frame, 8)));
    if (!load<U8>(arg2, 2)) goto done2;
    store<U8>(arg2, 2, 0u);
    goto done2;
done3:;
    value6 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        arg3 = load<U32>(arg1, 8);
        value5 = arg3 + 1u;
        store<U32>(arg1, 8, value5);
        value3 = arg3 + 2u;
        if (value3 > value4) goto done5;
        store<U32>(arg1, 8, value3);
        value5 = load<S8>((value5 + value6), 0u);
        value7 = value5 & 127u;
        if (S32(value5) >= 0) goto done5;
        if (value3 == value4) goto done5;
        value5 = 0u;
        arg3 = arg3 + 3u;
        word0 = arg3;
        if (word0 <= value4) goto done7;
        arg3 = value3;
        goto done6;
    }
    arg3 = load<U32>(arg1, 8);
    value3 = arg3 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    value5 = load<S8>((arg3 + value6), 0u);
    value7 = value5 & 127u;
    if (S32(value5) >= 0) goto done5;
    if (value3 == value4) goto done5;
    value5 = 0u;
    arg3 = arg3 + 2u;
    word1 = arg3;
    if (value4 < word1) {
        arg3 = value3;
        goto done9;
    }
    store<U32>(arg1, 8, arg3);
    value5 = U32(load<U8>((value3 + value6), 0u));
done9:;
    value7 = ((value5 & 127u) << 7) | value7;
    if (S32(S8(value5)) >= 0) goto done5;
    if (arg3 == value4) goto done5;
    value3 = arg3 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((arg3 + value6), 0u))) >= 0) goto done5;
    if (value3 == value4) goto done5;
    arg3 = value3 + 1u;
    word0 = arg3;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, arg3);
    if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) goto done5;
    if (arg3 == value4) goto done5;
    ++arg3;
    word0 = arg3;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, arg3);
    goto done5;
done7:;
    store<U32>(arg1, 8, arg3);
    value5 = U32(load<U8>((value3 + value6), 0u));
done6:;
    value7 = ((value5 & 127u) << 7) | value7;
    if (S32(S8(value5)) >= 0) goto done5;
    if (arg3 == value4) goto done5;
    value3 = arg3 + 1u;
    if (value3 > value4) goto done5;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((arg3 + value6), 0u))) >= 0) goto done5;
    if (value3 == value4) goto done5;
    arg3 = value3 + 1u;
    word0 = arg3;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, arg3);
    if (S32(U32(load<S8>((value3 + value6), 0u))) >= 0) goto done5;
    if (arg3 == value4) goto done5;
    ++arg3;
    word0 = arg3;
    if (word0 > value4) goto done5;
    store<U32>(arg1, 8, arg3);
done5:;
    store<U8>(arg2, 0, value7);
    if (U32(load<U8>(arg2, 2)) == 1u) goto done2;
    store<U8>(arg2, 2, 1u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2376
void recordwriters2376(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, decimal0;
    U32 value13 = 0, value14 = 0, word0;
    arg1 = load<U32>(arg1, 0);
    value13 = load<U32>(arg1, 8);
    value8 = load<F64>(value13, 16);
    value2 = load<F64>(arg2, 0);
    value6 = load<F64>(value13, 0);
    value4 = load<F64>(arg2, 16);
    value14 = load<U32>(arg1, 0);
    value5 = load<F64>(value14, 0);
    value11 = load<F64>(arg2, 8);
    value3 = load<F64>(value13, 8);
    word0 = load<U32>(arg1, 4);
    value7 = load<F64>(word0, 0);
    value9 = load<F64>(arg2, 24);
    value10 = load<F64>(value14, 8);
    arg1 = load<U32>(arg1, 12);
    store<U32>(arg1, 0, 0u);
    value12 = F64((-F32(value5)));
    decimal0 = value2 + value12;
    value2 = F64(F32(value7));
    value5 = decimal0 * value2;
    value4 = (value4 + value12) * value2;
    value7 = U32(value4 > value6) ? value6 : value4;
    value7 = (U32(value5 > value7) ? value5 : value7) - value6;
    value10 = F64((-F32(value10)));
    value11 = (value11 + value10) * value2;
    value2 = (value9 + value10) * value2;
    value9 = U32(value2 > value3) ? value3 : value2;
    value9 = (U32(value9 < value11) ? value11 : value9) - value3;
    value10 = (value7 * value7) + (value9 * value9);
    if (value10 < (value8 * value8)) {
        if (value10 != 0.0) {
            store<U32>(arg1, 0, 1u);
            decimal0 = value8;
            value8 = F64(__builtin_sqrtf(F32(value10)));
            value2 = decimal0 - value8;
            decimal0 = value3;
            value4 = 1.0 / value8;
            value3 = value9 * value4;
            value5 = decimal0 + (value3 * value8);
            decimal0 = value6;
            value6 = value7 * value4;
            value4 = decimal0 + (value6 * value8);
            goto done3;
        }
        store<U32>(arg1, 0, 1u);
        decimal0 = value3;
        value7 = value6 - ((value5 + value4) * 0.5);
        arg2 = value7 < 0.0;
        value9 = arg2 ? 1.0 : -1.0;
        value3 = value3 - ((value11 + value2) * 0.5);
        value13 = value3 < 0.0;
        value10 = value13 ? 1.0 : -1.0;
        value5 = ((value4 - value5) * 0.5) - (arg2 ? (-value7) : value7);
        value2 = ((value2 - value11) * 0.5) - (value13 ? (-value3) : value3);
        arg2 = value5 < value2;
        value3 = arg2 ? (value9 * 0.0) : value10;
        value2 = arg2 ? value5 : value2;
        value5 = decimal0 - (value3 * value2);
        decimal0 = value6;
        value6 = arg2 ? value9 : (value10 * 0.0);
        value4 = decimal0 - (value6 * value2);
        value2 = value8 + value2;
    done3:;
        store<F64>(arg1, 56, value6);
        store<F64>(arg1, 24, value4);
        store<F64>(arg1, 8, value2);
        store<F64>((arg1 + 64u), 0u, value3);
        store<F64>(arg1, 32, value5);
    }
}

// 原函式 2385
U32 recordwriters2385(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, scratch4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0, word0;
    U32 word1, word2, word3, word5;
    U64 value13 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    scratch4 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 12);
    value2 = value5 & (arg2 >> 7);
    value13 = load<U64>((scratch4 + value2), 0u);
    value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value13) {
        do {
            value3 = value3 + 8u;
            value2 = (value3 + value2) & value5;
            value13 = load<U64>((scratch4 + value2), 0u);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value13;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value2) & value5;
    value3 = load<U32>(arg1, 20);
    if (value3) goto done4;
    value3 = 0u;
    if (U32(load<U8>((value2 + scratch4), 0u)) == 254u) goto done4;
    value2 = load<U32>(arg1, 12);
    if (!value2) {
        owners2383(arg1, 1u);
        goto done5;
    }
    word0 = load<U32>(arg1, 8);
    if (word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1))) {
        scratch4 = clientmem::pushframe(80);
        value3 = load<U32>(arg1, 0);
        value6 = load<U32>(arg1, 12);
        value5 = value3 + value6;
        value7 = value5 + 1u;
        if (value7 == value3) goto done8;
        value2 = value3;
        value8 = value6 - 7u;
        value9 = ((value8 >> 3) + 1u) & 3u;
        if (value9) {
            value6 = 0u;
            do {
                value13 = load<U64>(value2, 0) & 9259542123273814144ull;
                store<U64>(value2, 0, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = value2 + 8u;
                ++value6;
                word0 = value6;
            } while (word0 != value9);
        }
        if (value8 < 24u) goto done8;
        do {
            value13 = load<U64>(value2, 0) & 9259542123273814144ull;
            store<U64>(value2, 0, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 8) & 9259542123273814144ull;
            store<U64>(value2, 8, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 16) & 9259542123273814144ull;
            store<U64>(value2, 16, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 24) & 9259542123273814144ull;
            store<U64>(value2, 24, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value7);
    done8:;
        value13 = load<U64>(value3, 0);
        store<U8>(value5, 0, 255u);
        store<U64>(value5, 1, value13);
        word0 = arg1;
        value7 = load<U32>(arg1, 12);
        if (value7) {
            value5 = 0u;
            do {
                value8 = load<U32>(arg1, 0);
                value12 = value8 + value5;
                if (U32(load<U8>(value12, 0)) != 254u) goto done14;
                value9 = value5 * 68u;
                value2 = value9 + load<U32>(arg1, 4);
                value3 = load<U8>(value2, 0);
                word1 = __builtin_rotateleft32(((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u), 13u);
                value3 = load<U8>(value2, 1);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u);
                value3 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                word1 = __builtin_rotateleft32(((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u), 13u);
                word2 = load<U8>(value2, 4);
                word3 = load<U8>(value2, 5);
                word5 = load<U8>(value2, 20);
                value3 = recordreaders686(word2, word3, (value2 + 6u), word5);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                value2 = load<U32>(value2, 32);
                word1 = word1 ^ ((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u);
                value13 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value11 = U32(((value13 >> (32ull & 63)) ^ value13));
                value3 = (value11 >> 7) & value7;
                value2 = value3;
                word1 = value2;
                value13 = load<U64>((value3 + value8), 0u);
                value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value13) {
                    value6 = 0u;
                    value2 = value3;
                    do {
                        value6 = value6 + 8u;
                        value2 = (value6 + value2) & value7;
                        value13 = load<U64>((value8 + value2), 0u);
                        value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value13;
                    } while (!wide1);
                }
                value6 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value2) & value7;
                word1 = value6;
                if ((((word1 - value3) ^ (value5 - value3)) & value7) <= 7u) {
                    value2 = value11 & 127u;
                    store<U8>(value12, 0, value2);
                    word1 = load<U32>(arg1, 0);
                    value3 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value3 & (value5 - 8u)) + (value3 & 7u))), 1u, value2);
                    goto done14;
                }
                value2 = value6 + value8;
                value3 = U32(load<U8>(value2, 0));
                word1 = value2;
                value2 = value11 & 127u;
                store<U8>(word1, 0, value2);
                word1 = load<U32>(arg1, 0);
                value7 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value7 & (value6 - 8u)) + (value7 & 7u))), 1u, value2);
                value2 = load<U32>(arg1, 4);
                if (value3 == 128u) {
                    recordwriters1547((value2 + (value6 * 68u)), (value2 + value9));
                    store<U8>((load<U32>(arg1, 0) + value5), 0u, 128u);
                    word1 = load<U32>(arg1, 0);
                    value2 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value2 & (value5 - 8u)) + (value2 & 7u))), 1u, 128u);
                    goto done14;
                }
                value2 = value2 + value9;
                store<U32>(scratch4, 40, load<U32>(value2, 32));
                store<U64>(scratch4, 32, load<U64>(value2, 24));
                store<U64>(scratch4, 24, load<U64>(value2, 16));
                store<U64>(scratch4, 16, load<U64>(value2, 8));
                store<U64>(scratch4, 8, load<U64>(value2, 0));
                store<U32>(scratch4, 52, 0u);
                store<U64>(scratch4, 44, 0ull);
                store<U32>(scratch4, 44, load<U32>(value2, 36));
                store<U32>(scratch4, 48, load<U32>(value2, 40));
                store<U32>(scratch4, 52, load<U32>(value2, 44));
                store<U32>(value2, 44, 0u);
                store<U64>(value2, 36, 0ull);
                store<U16>(scratch4, 72, U32(load<U16>((value2 + 64u), 0u)));
                store<U64>(scratch4, 64, load<U64>(value2, 56));
                store<U64>(scratch4, 56, load<U64>(value2, 48));
                word1 = browserhooks398((value2 + 36u));
                value2 = load<U32>(arg1, 4);
                value3 = value6 * 68u;
                recordwriters1547((value2 + value9), (value2 + value3));
                recordwriters1547((load<U32>(arg1, 4) + value3), (scratch4 + 8u));
                --value5;
            done14:;
                ++value5;
                word1 = value5;
                value7 = load<U32>(arg1, 12);
                word2 = value7;
            } while (word1 != word2);
            word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
            goto done12;
        }
        word1 = 0u;
    done12:;
        store<U32>(word0, 20, (word1 - load<U32>(arg1, 8)));
        clientmem::popframe(scratch4, 80);
        goto done5;
    }
    owners2383(arg1, ((value2 << 1) | 1u));
done5:;
    scratch4 = load<U32>(arg1, 0);
    probehashslot((frame + 8u), scratch4, load<U32>(arg1, 12), arg2);
    value2 = load<U32>(frame, 8);
    value3 = load<U32>(arg1, 20);
done4:;
    store<U32>(arg1, 8, (load<U32>(arg1, 8) + 1u));
    store<U32>(arg1, 20, U32(value3 - U32(U32(load<U8>((value2 + scratch4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2387
U32 recordwriters2387(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    U32 word1;
    switch ((sdiv<S32>((arg2 - arg1), 20u))) {
        case 0: goto done2;
        case 1: goto done2;
        case 2: goto done7;
        case 3: goto done6;
        case 4: goto done5;
        case 5: goto done4;
        default: goto done3;
    }
done7:;
    value3 = arg2 - 20u;
    value5 = load<U32>((value3 + 16u), 0u);
    value2 = load<U32>(arg1, 16);
    word0 = value5 > value2;
    value6 = load<U32>(value3, 12);
    value4 = load<U32>(arg1, 12);
    word1 = value6 < value4;
    if (U32(U32(value4 == value6) ? word0 : word1) != 1u) goto done2;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, arg2);
    arg2 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, load<U32>(value3, 4));
    store<U32>(value3, 4, arg2);
    arg2 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, load<U32>(value3, 8));
    store<U32>(value3, 8, arg2);
    store<U32>(arg1, 12, value6);
    store<U32>(value3, 12, value4);
    store<U32>(arg1, 16, value5);
    store<U32>(value3, 16, value2);
    return 1u;
done6:;
    word0 = recordwriters972(arg1, (arg1 + 20u), (arg2 - 20u));
    return 1u;
done5:;
    word0 = recordwriters1549(arg1, (arg1 + 20u), (arg1 + 40u), (arg2 - 20u));
    return 1u;
done4:;
    word0 = recordwriters1548(arg1, (arg1 + 20u), (arg1 + 40u), (arg1 + 60u), (arg2 - 20u));
    return 1u;
done3:;
    value3 = arg1 + 40u;
    word0 = recordwriters972(arg1, (arg1 + 20u), value3);
    value4 = arg1 + 60u;
    word0 = value4;
    if (word0 == arg2) goto done2;
    do {
        value9 = load<U32>(value4, 16);
        word0 = value9 > load<U32>(value3, 16);
        value7 = load<U32>(value4, 12);
        value2 = load<U32>(value3, 12);
        word1 = value7 < value2;
        if (U32(U32(value2 == value7) ? word0 : word1) != 1u) goto done9;
        value10 = load<U32>(value4, 8);
        value11 = load<U32>(value4, 4);
        value12 = load<U32>(value4, 0);
        value5 = value4;
        do {
            value2 = value3;
            store<U32>(value5, 0, load<U32>(value2, 0));
            store<U32>(value5, 4, load<U32>(value2, 4));
            store<U32>(value5, 8, load<U32>(value2, 8));
            store<U32>(value5, 12, load<U32>(value2, 12));
            store<U32>(value5, 16, load<U32>(value2, 16));
            if (arg1 == value2) {
                value2 = arg1;
                goto done11;
            }
            value5 = value2;
            value3 = value2 - 20u;
            word0 = value9 > load<U32>(value3, 16);
            value6 = load<U32>(value3, 12);
            word1 = value7 < value6;
        } while (U32(value6 == value7) ? word0 : word1);
    done11:;
        store<U32>(value2, 16, value9);
        store<U32>(value2, 12, value7);
        store<U32>(value2, 8, value10);
        store<U32>(value2, 4, value11);
        store<U32>(value2, 0, value12);
        ++value8;
        word0 = value8;
        if (word0 != 8u) goto done9;
        return U32((value4 + 20u) == arg2);
    done9:;
        value3 = value4;
        value2 = value3 + 20u;
        value4 = value2;
        word0 = value4;
    } while (arg2 != value2);
done2:;
    return 1u;
}

// 原函式 2388
void recordwriters2388(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1, word2;
    value4 = sdiv<S32>((arg3 - arg1), 20u);
    if (S32(arg2) < 2) goto done2;
    value10 = (arg2 - 2u) >> 1;
    word0 = value10;
    if (S32(word0) < S32(value4)) goto done2;
    value4 = value4 << 1;
    value5 = value4 | 1u;
    value3 = arg1 + (value5 * 20u);
    value4 = value4 + 2u;
    word1 = value4;
    if (S32(arg2) > S32(word1)) {
        word0 = value4;
        word1 = value5;
        word2 = load<U32>(value3, 16);
        word2 = word2 > load<U32>(value3, 36);
        value4 = load<U32>(value3, 12);
        value5 = load<U32>(value3, 32);
        value4 = U32(value4 == value5) ? word2 : U32(value4 < value5);
        value5 = value4 ? word0 : word1;
        value3 = value4 ? (value3 + 20u) : value3;
    }
    value8 = load<U32>(value3, 16);
    value9 = load<U32>(arg3, 16);
    word0 = value8 > value9;
    value6 = load<U32>(value3, 12);
    value7 = load<U32>(arg3, 12);
    word1 = value6 < value7;
    if (U32(value6 == value7) ? word0 : word1) goto done2;
    value11 = load<U32>(arg3, 8);
    value12 = load<U32>(arg3, 4);
    value13 = load<U32>(arg3, 0);
    do {
        value4 = value3;
        store<U32>(arg3, 0, load<U32>(value4, 0));
        store<U32>(arg3, 4, load<U32>(value3, 4));
        value3 = load<U32>(value3, 8);
        store<U32>(arg3, 16, value8);
        store<U32>(arg3, 12, value6);
        store<U32>(arg3, 8, value3);
        if (S32(value5) > S32(value10)) goto done5;
        arg3 = value5 << 1;
        value5 = arg3 | 1u;
        value3 = arg1 + (value5 * 20u);
        arg3 = arg3 + 2u;
        word1 = arg3;
        if (S32(arg2) > S32(word1)) {
            word0 = arg3;
            word1 = value5;
            word2 = load<U32>(value3, 16);
            word2 = word2 > load<U32>(value3, 36);
            arg3 = load<U32>(value3, 12);
            value5 = load<U32>(value3, 32);
            arg3 = U32(arg3 == value5) ? word2 : U32(arg3 < value5);
            value5 = arg3 ? word0 : word1;
            value3 = arg3 ? (value3 + 20u) : value3;
        }
        arg3 = value4;
        value8 = load<U32>(value3, 16);
        word0 = value8;
        value6 = load<U32>(value3, 12);
        word1 = value6;
    } while (U32(U32(value6 == value7) ? U32(word0 > value9) : U32(word1 < value7)) != 1u);
done5:;
    store<U32>(value4, 16, value9);
    store<U32>(value4, 12, value7);
    store<U32>(value4, 8, value11);
    store<U32>(value4, 4, value12);
    store<U32>(value4, 0, value13);
done2:;
}

// 原函式 2389
void recordwriters2389(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, decimal0;
    frame = clientmem::pushframe(464);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (!(U32(load<U8>(6553844u, 0)) & 1u)) {
        value3 = frame + 32u;
        indirect410(value3, 423474u);
        browserhooks403(6553416u, value3, 7.0f, 1u, 1u, 1.0f);
        owners443(value3);
        store<U8>(6553844u, 0, 1u);
    }
    beginpath(load<U32>(arg2, 228));
    value3 = load<U32>(arg1, 0);
    store<U8>(frame, 22, U32(load<U8>(value3, 2)));
    store<U16>(frame, 20, U32(load<U16>(value3, 0)));
    setfillcolor(arg2, (frame + 20u));
    value3 = owners382(6553416u);
    if (load<U32>(value3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6553804u, 0)));
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 10.5f, 0.0f, 6.2831854820251465f, 0u);
    value3 = load<U32>(arg1, 4);
    decimal0 = F64(U32(load<U8>(value3, 2))) / 255.0;
    value6 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value6 = values379(((value6 * value6) * 255.0));
    if (U32(value6 < 4294967296.0) & U32(value6 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value6);
        goto done6;
    }
    word0 = 0u;
done6:;
    value4 = word0;
    value5 = U32(load<U8>(value3, 0));
    value3 = U32(load<U8>(value3, 1));
    store<U8>(frame, 18, value4);
    word0 = frame;
    value6 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value6 = values379(((value6 * value6) * 255.0));
    if (U32(value6 < 4294967296.0) & U32(value6 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value6);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value6 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value6 = values379(((value6 * value6) * 255.0));
    if (U32(value6 < 4294967296.0) & U32(value6 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value6);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value4);
    store<U16>(frame, 16, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 16u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 7.5f, 0.0f, 6.2831854820251465f, 0u);
    arg1 = load<U32>(arg1, 4);
    store<U8>(frame, 14, U32(load<U8>(arg1, 2)));
    store<U16>(frame, 12, U32(load<U16>(arg1, 0)));
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(frame, 464);
}

// 原函式 2390
void recordwriters2390(U32 arg1, U32 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, wide0;
    U32 value5 = 0, frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, word0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(4655564u, 0)) {
        owners902();
        store<U8>(4655564u, 0, 1u);
    }
    value2 = U64(arg2) * 3432918353ull;
    value2 = (value2 >> (32ull & 63)) ^ value2;
    value4 = (value2 & 127ull) * 72340172838076673ull;
    value5 = U32(value2) >> 7;
    value8 = load<U32>(4655544u, 0);
    value9 = load<U32>(4655540u, 0);
    value7 = load<U32>(4655552u, 0);
repeat6:;
    value5 = value5 & value7;
    value3 = load<U64>((value9 + value5), 0u);
    value2 = value3 ^ value4;
    value2 = ((value2 ^ 18446744073709551615ull) & (value2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value2)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value2, 64))) >> 3) + value5) & value7;
            value11 = value8 + (value10 * 12u);
            word0 = value11;
            if (load<U32>(word0, 0) == arg2) goto done7;
            value2 = (value2 - 1ull) & value2;
            wide0 = value2;
        } while (wide0 != 0ull);
    }
    word0 = ((value3 & ((value3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value12 = value12 + 8u;
        value5 = value12 + value5;
        goto repeat6;
    done7:;
        if (value7 != value10) goto done4;
    }
    store<U32>(frame, 0, arg2);
    recordwriters381(366908u, frame);
    store<U32>(arg1, 4, 0u);
    store<U32>(arg1, 0, 4601969u);
    goto done3;
done4:;
    store<U64>(arg1, 0, load<U64>(value11, 4));
done3:;
    clientmem::popframe(frame, 16);
}

// 原函式 2392
void recordwriters2392(U32 arg1, U32 arg2, U32 arg3) {
    store<U32>(arg2, 0, load<U32>(arg3, 0));
}

// 原函式 2394
U32 recordwriters2394(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0;
    U64 value13 = 0, wide0;
    value9 = load<U32>(input, 16);
    word0 = value9;
    if (!word0) {
        goto done2;
    }
    value1 = load<U32>(input, 0);
    value7 = load<U32>(value1, 96);
    value3 = load<U32>(value1, 100);
    value11 = load<U32>(input, 8);
    value12 = U32(value11 < 32u);
repeat4:;
    value13 = 200ull;
    value2 = load<U32>(value1, 104);
    if (S32(value2) <= 22) {
        value5 = value2 + 1u;
        value2 = value7;
        goto done5;
    }
    do {
        value6 = value1 + (value3 << 2);
        word0 = value1 + ((urem((value3 + 14u), 24u)) << 2);
        value4 = load<U32>(word0, 0);
        if (!value7) {
            value5 = load<U32>(value6, 0);
            word0 = value4 < value5;
            goto done8;
        }
        value5 = load<U32>(value6, 0);
        word0 = U32(!value4) | U32(value4 <= value5);
    done8:;
        value2 = word0;
        store<U32>(value6, 0, ((value4 - (value5 + value7)) & 16777215u));
        store<U32>(value1, 96, value2);
        value5 = 1u;
        value3 = urem((value3 + 1u), 24u);
        value7 = value2;
        value13 = value13 - 1ull;
        wide0 = value13;
    } while (wide0 != 0ull);
done5:;
    store<U32>(value1, 104, value5);
    value4 = value1 + (value3 << 2);
    word0 = value1 + ((urem((value3 + 14u), 24u)) << 2);
    value6 = load<U32>(word0, 0);
    if (!value2) {
        value5 = load<U32>(value4, 0);
        word0 = value6 < value5;
        goto done10;
    }
    value5 = load<U32>(value4, 0);
    word0 = U32(!value6) | U32(value6 <= value5);
done10:;
    value7 = word0;
    store<U32>(value4, 0, ((value6 - (value2 + value5)) & 16777215u));
    store<U32>(value1, 96, value7);
    value3 = urem((value3 + 1u), 24u);
    value2 = load<U32>(value4, 0);
    if (value2 >= load<U32>(input, 20)) goto repeat4;
    word0 = load<U32>(input, 28) & value2;
    value8 = word0 + (value12 ? (value8 << (value11 & 31)) : 0u);
    ++value10;
    word0 = value10;
    if (word0 != value9) goto repeat4;
    store<U32>(value1, 100, value3);
done2:;
    value10 = load<U32>(input, 12);
    word0 = value10;
    if (word0 > value9) {
        value2 = load<U32>(input, 8);
        value11 = value2 + 1u;
        value1 = load<U32>(input, 0);
        value7 = load<U32>(value1, 96);
        value3 = load<U32>(value1, 100);
        value12 = U32(value2 < 31u);
    repeat13:;
        value13 = 200ull;
        value2 = load<U32>(value1, 104);
        if (S32(value2) <= 22) {
            value5 = value2 + 1u;
            value2 = value7;
            goto done14;
        }
        do {
            value6 = value1 + (value3 << 2);
            word0 = value1 + ((urem((value3 + 14u), 24u)) << 2);
            value4 = load<U32>(word0, 0);
            if (!value7) {
                value5 = load<U32>(value6, 0);
                word0 = value4 < value5;
                goto done17;
            }
            value5 = load<U32>(value6, 0);
            word0 = U32(!value4) | U32(value4 <= value5);
        done17:;
            value2 = word0;
            store<U32>(value6, 0, ((value4 - (value5 + value7)) & 16777215u));
            store<U32>(value1, 96, value2);
            value5 = 1u;
            value3 = urem((value3 + 1u), 24u);
            value7 = value2;
            value13 = value13 - 1ull;
            wide0 = value13;
        } while (wide0 != 0ull);
    done14:;
        store<U32>(value1, 104, value5);
        value4 = value1 + (value3 << 2);
        word0 = value1 + ((urem((value3 + 14u), 24u)) << 2);
        value6 = load<U32>(word0, 0);
        if (!value2) {
            value5 = load<U32>(value4, 0);
            word0 = value6 < value5;
            goto done19;
        }
        value5 = load<U32>(value4, 0);
        word0 = U32(!value6) | U32(value6 <= value5);
    done19:;
        value7 = word0;
        store<U32>(value4, 0, ((value6 - (value2 + value5)) & 16777215u));
        store<U32>(value1, 96, value7);
        value3 = urem((value3 + 1u), 24u);
        value2 = load<U32>(value4, 0);
        if (value2 >= load<U32>(input, 24)) goto repeat13;
        word0 = load<U32>(input, 32) & value2;
        value8 = word0 + (value12 ? (value8 << (value11 & 31)) : 0u);
        ++value9;
        word0 = value9;
        if (word0 != value10) goto repeat13;
        store<U32>(value1, 100, value3);
    }
    return value8;
}

// 原函式 2395
void recordwriters2395(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, real1;
    U32 frame = 0, value19 = 0;
    frame = clientmem::pushframe(32);
    value19 = load<U32>(arg2, 0);
    if (!U32(load<U8>((value19 + 64u), 0u))) {
        browserhooks436(396467u, 0u);
        __builtin_trap();
    }
    value16 = load<F32>(value19, 56);
    value17 = load<F32>(value19, 60);
    store<U64>(frame, 24, load<U64>(arg3, 16));
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    value4 = load<F32>(arg4, 0);
    value7 = load<F32>(arg4, 4);
    value12 = load<F32>(arg3, 16);
    value8 = value12 * 0.0f;
    value5 = load<F32>(arg3, 0);
    value6 = load<F32>(arg3, 8);
    value14 = value8 + (value5 + (value6 * 0.0f));
    store<F32>(arg3, 0, value14);
    value13 = load<F32>(arg3, 20);
    value9 = value13 * 0.0f;
    value10 = load<F32>(arg3, 4);
    value11 = load<F32>(arg3, 12);
    value15 = value9 + (value10 + (value11 * 0.0f));
    store<F32>(arg3, 4, value15);
    value8 = value8 + (value6 + (value5 * 0.0f));
    store<F32>(arg3, 8, value8);
    value9 = value9 + (value11 + (value10 * 0.0f));
    store<F32>(arg3, 12, value9);
    value5 = value12 + ((value5 * value4) + (value7 * value6));
    store<F32>(arg3, 16, value5);
    value4 = value13 + ((value10 * value4) + (value7 * value11));
    store<F32>(arg3, 20, value4);
    value7 = load<F32>(arg4, 8);
    value6 = load<F32>(arg4, 12);
    store<U8>(arg3, 48, 1u);
    value10 = value15 * 0.0f;
    value11 = value9 * 0.0f;
    store<F32>(arg3, 20, (value4 + (value10 + value11)));
    value12 = value14 * 0.0f;
    value13 = value8 * 0.0f;
    store<F32>(arg3, 16, (value5 + (value12 + value13)));
    value4 = value4 * 0.0f;
    value6 = value6 / value17;
    store<F32>(arg3, 12, (value4 + (value10 + (value9 * value6))));
    value5 = value5 * 0.0f;
    store<F32>(arg3, 8, (value5 + (value12 + (value8 * value6))));
    real1 = value4;
    value4 = value7 / value16;
    store<F32>(arg3, 4, (real1 + ((value15 * value4) + value11)));
    store<F32>(arg3, 0, (value5 + ((value14 * value4) + value13)));
    indirect678(load<U32>(arg2, 0), arg3);
    arg1 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (load<U32>(arg1, 0) + 1u));
    store<U64>(arg3, 16, load<U64>(frame, 24));
    store<U64>(arg3, 8, load<U64>(frame, 16));
    store<U64>(arg3, 0, load<U64>(frame, 8));
    store<U8>(arg3, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2400
U32 recordwriters2400(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, frame = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2;
    U64 value12 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 12);
    value2 = value5 & (arg2 >> 7);
    value12 = load<U64>((value4 + value2), 0u);
    value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value12) {
        do {
            value3 = value3 + 8u;
            value2 = (value3 + value2) & value5;
            value12 = load<U64>((value4 + value2), 0u);
            value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value12;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value2) & value5;
    value3 = load<U32>(arg1, 20);
    if (value3) goto done4;
    value3 = 0u;
    if (U32(load<U8>((value2 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(arg1, 12);
    if (!value2) {
        rehashwordpairs(arg1, 1u);
        goto done5;
    }
    word0 = load<U32>(arg1, 8);
    if (word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1))) {
        value3 = load<U32>(arg1, 0);
        value5 = load<U32>(arg1, 12);
        value4 = value3 + value5;
        value6 = value4 + 1u;
        if (value6 == value3) goto done8;
        value2 = value3;
        value7 = value5 - 7u;
        value8 = ((value7 >> 3) + 1u) & 3u;
        if (value8) {
            value5 = 0u;
            do {
                value12 = load<U64>(value2, 0) & 9259542123273814144ull;
                store<U64>(value2, 0, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = value2 + 8u;
                ++value5;
                word0 = value5;
            } while (word0 != value8);
        }
        if (value7 < 24u) goto done8;
        do {
            value12 = load<U64>(value2, 0) & 9259542123273814144ull;
            store<U64>(value2, 0, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 8) & 9259542123273814144ull;
            store<U64>(value2, 8, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 16) & 9259542123273814144ull;
            store<U64>(value2, 16, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value12 = load<U64>(value2, 24) & 9259542123273814144ull;
            store<U64>(value2, 24, (((value12 >> (7ull & 63)) + (value12 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value6);
    done8:;
        value12 = load<U64>(value3, 0);
        store<U8>(value4, 0, 255u);
        store<U64>(value4, 1, value12);
        word0 = arg1;
        value6 = load<U32>(arg1, 12);
        if (value6) {
            value4 = 0u;
            do {
                value7 = load<U32>(arg1, 0);
                value11 = value7 + value4;
                if (U32(load<U8>(value11, 0)) != 254u) goto done14;
                value8 = value4 << 3;
                value2 = value8 + load<U32>(arg1, 4);
                value3 = load<U32>(value2, 4);
                word1 = ((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u) ^ load<U32>(value2, 0);
                value12 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value10 = U32(((value12 >> (32ull & 63)) ^ value12));
                value3 = (value10 >> 7) & value6;
                value2 = value3;
                word1 = value2;
                value12 = load<U64>((value3 + value7), 0u);
                value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value12) {
                    value5 = 0u;
                    value2 = value3;
                    do {
                        value5 = value5 + 8u;
                        value2 = (value5 + value2) & value6;
                        value12 = load<U64>((value7 + value2), 0u);
                        value12 = (value12 & ((value12 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value12;
                    } while (!wide1);
                }
                value2 = ((U32(U64(__builtin_ctzg(value12, 64))) >> 3) + value2) & value6;
                if ((((value2 - value3) ^ (value4 - value3)) & value6) <= 7u) {
                    value2 = value10 & 127u;
                    store<U8>(value11, 0, value2);
                    word1 = load<U32>(arg1, 0);
                    value3 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, value2);
                    goto done14;
                }
                value3 = value2 + value7;
                value5 = U32(load<U8>(value3, 0));
                word1 = value3;
                value3 = value10 & 127u;
                store<U8>(word1, 0, value3);
                word1 = load<U32>(arg1, 0);
                value6 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value6 & (value2 - 8u)) + (value6 & 7u))), 1u, value3);
                value3 = load<U32>(arg1, 4);
                if (value5 == 128u) {
                    store<U64>((value3 + (value2 << 3)), 0u, (load<U64>((value3 + value8), 0u)));
                    store<U8>((load<U32>(arg1, 0) + value4), 0u, 128u);
                    word1 = load<U32>(arg1, 0);
                    value2 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value2 & (value4 - 8u)) + (value2 & 7u))), 1u, 128u);
                    goto done14;
                }
                value5 = value3 + value8;
                value12 = load<U64>(value5, 0);
                value2 = value2 << 3;
                store<U64>(value5, 0, (load<U64>((value3 + value2), 0u)));
                store<U64>((load<U32>(arg1, 4) + value2), 0u, value12);
                --value4;
            done14:;
                ++value4;
                word1 = value4;
                value6 = load<U32>(arg1, 12);
                word2 = value6;
            } while (word1 != word2);
            word1 = U32(value4 == 7u) ? 6u : (value4 - (value4 >> 3));
            goto done12;
        }
        word1 = 0u;
    done12:;
        store<U32>(word0, 20, (word1 - load<U32>(arg1, 8)));
        goto done5;
    }
    rehashwordpairs(arg1, ((value2 << 1) | 1u));
done5:;
    value4 = load<U32>(arg1, 0);
    probehashslot((frame + 8u), value4, load<U32>(arg1, 12), arg2);
    value2 = load<U32>(frame, 8);
    value3 = load<U32>(arg1, 20);
done4:;
    store<U32>(arg1, 8, (load<U32>(arg1, 8) + 1u));
    store<U32>(arg1, 20, U32(value3 - U32(U32(load<U8>((value2 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2401
void recordwriters2401(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U64 value4 = 0, value5 = 0, value6 = 0, wide1;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1, word2;
    word0 = __builtin_rotateleft32(((((arg4 * 380141568u) | ((arg4 * 3432918353u) >> 17)) * 461845907u) ^ arg3), 13u);
    value4 = (U64(((word0 * 5u) - 430675100u))) * 3432918353ull;
    value4 = (value4 >> (32ull & 63)) ^ value4;
    value6 = (value4 & 127ull) * 72340172838076673ull;
    value11 = U32(value4);
    value7 = value11 >> 7;
    value8 = load<U32>(arg2, 0);
    value9 = load<U32>(value8, 4);
    value10 = load<U32>(value8, 0);
    value12 = load<U32>(value8, 12);
    word0 = arg1;
repeat4:;
    value14 = value7 & value12;
    value5 = load<U64>((value10 + value14), 0u);
    value4 = value5 ^ value6;
    value4 = ((value4 ^ 18446744073709551615ull) & (value4 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value4)) {
        do {
            value7 = ((U32(U64(__builtin_ctzg(value4, 64))) >> 3) + value14) & value12;
            value15 = value9 + (value7 << 3);
            if (arg3 == load<U32>(value15, 0)) {
                if (load<U32>(value15, 4) == arg4) goto done5;
            }
            value4 = (value4 - 1ull) & value4;
            wide1 = value4;
        } while (wide1 != 0ull);
    }
    word1 = ((value5 & ((value5 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word1)) {
        value13 = value13 + 8u;
        value7 = value13 + value14;
        goto repeat4;
    done5:;
        word1 = 0u;
        if (value7 != 4294967295u) goto done2;
    }
    value7 = recordwriters2400(value8, value11);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 4) + (value7 << 3);
    word2 = load<U32>(arg2, 4);
    store<U64>(word1, 0, load<U64>(word2, 0));
    arg3 = load<U32>(arg2, 0);
    value8 = value11 & 127u;
    store<U8>((value7 + load<U32>(arg3, 0)), 0u, value8);
    word1 = load<U32>(arg3, 0);
    arg3 = load<U32>(arg3, 12);
    store<U8>((word1 + ((arg3 & (value7 - 8u)) + (arg3 & 7u))), 1u, value8);
    arg2 = load<U32>(arg2, 0);
    value9 = load<U32>(arg2, 4);
    value10 = load<U32>(arg2, 0);
    word1 = 1u;
done2:;
    store<U8>(word0, 8, word1);
    store<U32>(arg1, 0, (value7 + value10));
    store<U32>(arg1, 4, (value9 + (value7 << 3)));
}

// 原函式 2404
U32 recordwriters2404(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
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
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    arg2 = arg2 - 4u;
    word1 = load<U32>(arg2, 0);
    word2 = load<U32>(arg1, 0);
    if (!recordreaders531(word0, word1, word2)) goto done2;
    arg3 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, arg3);
    return 1u;
done6:;
    word0 = recordwriters975(arg1, (arg1 + 4u), (arg2 - 4u), arg3);
    return 1u;
done5:;
    word0 = recordwriters1557(arg1, (arg1 + 4u), (arg1 + 8u), (arg2 - 4u), arg3);
    return 1u;
done4:;
    word0 = recordwriters1556(arg1, (arg1 + 4u), (arg1 + 8u), (arg1 + 12u), (arg2 - 4u), arg3);
    return 1u;
done3:;
    value4 = arg1 + 8u;
    word0 = recordwriters975(arg1, (arg1 + 4u), value4, arg3);
    value3 = arg1 + 12u;
    if (value3 == arg2) goto done2;
    do {
        word0 = load<U32>(arg3, 0);
        word0 = load<U32>(word0, 0);
        value5 = value3;
        word1 = load<U32>(value5, 0);
        word2 = load<U32>(value4, 0);
        if (!recordreaders531(word0, word1, word2)) goto done9;
        value7 = load<U32>(value5, 0);
        do {
            word0 = value3;
            value3 = value4;
            store<U32>(word0, 0, load<U32>(value3, 0));
            if (arg1 == value3) {
                value3 = arg1;
                goto done11;
            }
            word0 = load<U32>(arg3, 0);
            word0 = load<U32>(word0, 0);
            value4 = value3 - 4u;
            word2 = load<U32>(value4, 0);
        } while (recordreaders531(word0, value7, word2));
    done11:;
        store<U32>(value3, 0, value7);
        ++value6;
        word0 = value6;
        if (word0 != 8u) goto done9;
        return U32((value5 + 4u) == arg2);
    done9:;
        value4 = value5;
        value3 = value4 + 4u;
        word0 = value3;
    } while (word0 != arg2);
done2:;
    return 1u;
}

// 原函式 2405
void recordwriters2405(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2, word3, word4;
    if (S32(arg3) < 2) goto done2;
    value8 = (arg3 - 2u) >> 1;
    word0 = value8;
    value4 = arg4 - arg1;
    if (S32(word0) < S32(U32(S32(value4) >> (2 & 31)))) goto done2;
    value5 = S32(value4) >> (1 & 31);
    value6 = value5 | 1u;
    value4 = arg1 + (value6 << 2);
    value5 = value5 + 2u;
    if (S32(arg3) > S32(value5)) {
        word0 = value5;
        word2 = load<U32>(arg2, 0);
        word2 = load<U32>(word2, 0);
        word3 = load<U32>(value4, 0);
        word4 = load<U32>(value4, 4);
        value5 = recordreaders531(word2, word3, word4);
        value6 = value5 ? word0 : value6;
        value4 = value5 ? (value4 + 4u) : value4;
    }
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(value4, 0);
    word2 = load<U32>(arg4, 0);
    if (recordreaders531(word0, word1, word2)) goto done2;
    value5 = load<U32>(arg4, 0);
    do {
        word0 = arg4;
        arg4 = value4;
        store<U32>(word0, 0, load<U32>(arg4, 0));
        if (S32(value6) > S32(value8)) goto done5;
        value7 = value6 << 1;
        value6 = value7 | 1u;
        value4 = arg1 + (value6 << 2);
        value7 = value7 + 2u;
        if (S32(arg3) > S32(value7)) {
            word0 = value7;
            word2 = load<U32>(arg2, 0);
            word2 = load<U32>(word2, 0);
            word3 = load<U32>(value4, 0);
            word4 = load<U32>(value4, 4);
            value7 = recordreaders531(word2, word3, word4);
            value6 = value7 ? word0 : value6;
            value4 = value7 ? (value4 + 4u) : value4;
        }
        word0 = load<U32>(arg2, 0);
        word0 = load<U32>(word0, 0);
        word1 = load<U32>(value4, 0);
    } while (!recordreaders531(word0, word1, value5));
done5:;
    store<U32>(arg4, 0, value5);
done2:;
}

// 原函式 2419
void recordwriters2419(U32 arg1, U32 arg2, U64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word2;
    U64 value8 = 0, wide1;
    value5 = U32(arg3);
    value3 = value5 + 1u;
    store<U32>(arg1, 0, value3);
    value4 = U32((arg3 >> (32ull & 63)));
    value6 = value4 + 16u;
    store<U32>(arg1, 4, value6);
    if (S32(load<S8>(value5, 1)) <= (-2)) {
        do {
            arg3 = load<U64>(value3, 0);
            wide1 = (((arg3 >> (7ull & 63)) & (arg3 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value6 = value6 + (value7 << 4);
            value3 = value3 + value7;
            word0 = value3;
        } while (S32(load<S8>(word0, 0)) < (-1));
        store<U32>(arg1, 4, value6);
        store<U32>(arg1, 0, value3);
    }
    arg1 = load<U32>(value4, 8);
    store<U32>(arg1, 8, load<U32>(value4, 12));
    store<U32>(load<U32>(value4, 12), 4u, arg1);
    store<U32>(arg2, 8, (load<U32>(arg2, 8) - 1u));
    value3 = 254u;
    arg1 = 0u;
    value4 = load<U32>(arg2, 0);
    value6 = value5 - value4;
    value7 = value6 - 8u;
    word0 = value4 + (value7 & load<U32>(arg2, 12));
    arg3 = load<U64>(word0, 0);
    arg3 = (arg3 & ((arg3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!arg3) goto done4;
    value8 = load<U64>(value5, 0);
    value8 = (value8 & ((value8 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value8) goto done4;
    word2 = U32(U64(__builtin_clzg(arg3, 64))) >> 3;
    arg1 = (word2 + (U32(U64(__builtin_ctzg(value8, 64))) >> 3)) < 8u;
    value3 = arg1 ? 4294967168u : 4294967294u;
done4:;
    store<U8>((value4 + value6), 0u, value3);
    word0 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 12);
    store<U8>((word0 + ((value5 & value7) + (value5 & 7u))), 1u, value3);
    store<U32>(arg2, 20, (load<U32>(arg2, 20) + arg1));
}

// 原函式 2425
void recordwriters2425(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, real0;
    U32 value12 = 0, word0;
    value12 = arg2 + 344u;
    if (load<U8>(arg2, 448)) goto done2;
    value8 = load<F32>(arg3, 12);
    value9 = load<F32>(arg3, 8);
    value10 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 0);
    value3 = paths389((arg2 + 288u));
    value6 = load<F32>(arg2, 332);
    value5 = value6 * load<F32>(arg2, 328);
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word0 = 2147483648u;
done3:;
    arg3 = word0;
    value6 = F32((F64(value6) * 1.4));
    value5 = value6;
    real0 = value5;
    value3 = value3 + (F32(S32((arg3 << 1))));
    value7 = value3;
    real0 = value7;
    value11 = U32(value4 < 50.0f) ? value4 : 50.0f;
    if (value11 < value3) {
        value7 = value11 / value3;
        value5 = value7 * value6;
        value7 = value3 * value7;
    }
    store<F32>(arg2, 444, value6);
    store<F32>(arg2, 436, value6);
    store<F32>(arg2, 428, value5);
    store<F32>(arg2, 416, value9);
    store<F32>(arg2, 408, value4);
    store<U64>(arg2, 400, 4776067405938425856ull);
    store<U64>(arg2, 392, 4776067405938425856ull);
    store<U64>(arg2, 384, 4776067405938425856ull);
    store<F32>(arg2, 380, value8);
    store<F32>(arg2, 376, value9);
    store<F32>(arg2, 372, value10);
    store<F32>(arg2, 368, value4);
    value4 = value6 + 50.0f;
    store<F32>(arg2, 364, value4);
    store<F32>(arg2, 356, value4);
    store<F32>(arg2, 348, (value5 + 50.0f));
    value3 = U32(value3 < 50.0f) ? value3 : 50.0f;
    store<F32>(arg2, 440, value3);
    store<F32>(arg2, 432, value3);
    value4 = U32(value7 < 50.0f) ? value7 : 50.0f;
    store<F32>(arg2, 424, value4);
    store<F32>(arg2, 420, (__builtin_wasm_max_f32((value8 + -50.0f), 0.0f)));
    store<F32>(arg2, 412, (__builtin_wasm_max_f32((value10 + -50.0f), 0.0f)));
    value3 = U32(value3 > 50.0f) ? value3 : 50.0f;
    store<F32>(arg2, 360, value3);
    store<F32>(arg2, 352, value3);
    store<F32>(arg2, 344, (U32(value4 > 50.0f) ? value4 : 50.0f));
    if (load<U8>(arg2, 448)) goto done2;
    store<U8>(arg2, 448, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value12, 0));
    store<U64>(arg1, 16, load<U64>(value12, 16));
    store<U64>(arg1, 8, load<U64>(value12, 8));
}

// 原函式 2428
void recordwriters2428(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0;
    U64 value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    frame = clientmem::pushframe(96);
    value4 = arg2 + 40336u;
    if (load<U8>(arg2, 40440)) goto done2;
    value5 = frame + 64u;
    store<U64>(value5, 0, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    store<U64>(frame, 48, load<U64>(arg3, 8));
    value6 = load<U64>(arg3, 0);
    real1 = load<F32>(frame, 68) + -10.0f;
    store<F32>(frame, 68, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 32, load<U64>(value5, 0));
    real1 = load<F32>(frame, 60) + -10.0f;
    store<F32>(frame, 60, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 40, value6);
    store<U64>(frame, 24, load<U64>(frame, 56));
    buffers2427((frame + 72u), (arg2 + 4u), (frame + 56u));
    store<U64>(frame, 16, load<U64>(frame, 88));
    store<U64>(frame, 8, load<U64>(frame, 80));
    store<U64>(frame, 0, load<U64>(frame, 72));
    value8 = load<F32>(frame, 80);
    value9 = load<F32>(frame, 88);
    value10 = load<F32>(frame, 72);
    value11 = load<F32>(frame, 76);
    value12 = load<F32>(frame, 84);
    store<F32>(arg2, 40356, (load<F32>(frame, 92) + 10.0f));
    store<F32>(arg2, 40352, (U32(value9 > 0.0f) ? value9 : 0.0f));
    store<F32>(arg2, 40348, (value12 + 10.0f));
    store<F32>(arg2, 40344, (U32(value8 > 0.0f) ? value8 : 0.0f));
    store<F32>(arg2, 40340, (value11 + 10.0f));
    store<F32>(arg2, 40336, (U32(value10 > 0.0f) ? value10 : 0.0f));
    value6 = load<U64>(frame, 48);
    value7 = load<U64>(frame, 40);
    store<U64>(arg2, 40392, 4692750811720056832ull);
    store<U64>(arg2, 40384, 4692750811720056832ull);
    store<U64>(arg2, 40376, 4692750811720056832ull);
    store<U64>(arg2, 40360, value7);
    store<U64>((arg2 + 40368u), 0u, value6);
    arg3 = U32(load<U8>(arg2, 40440));
    store<U64>(arg2, 40400, load<U64>(frame, 24));
    store<U64>((arg2 + 40408u), 0u, load<U64>(frame, 32));
    store<U64>(arg2, 40416, load<U64>(frame, 0));
    store<U64>((arg2 + 40424u), 0u, load<U64>(frame, 8));
    store<U64>((arg2 + 40432u), 0u, load<U64>(frame, 16));
    if (arg3) goto done2;
    store<U8>(arg2, 40440, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 96);
}

// 原函式 2437
void recordwriters2437(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 8, load<U64>(arg3, 0));
    store<U32>(arg1, 0, 6u);
}

// 原函式 2439
void recordwriters2439(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2, word3;
    frame = clientmem::pushframe(16);
    appendtextbyte(arg2, 34u);
    word0 = load<U32>(arg1, 4);
    value2 = load<U8>(arg1, 11);
    word1 = value2;
    value2 = S32(S8(value2)) < 0;
    word2 = value2;
    if (!(word2 ? word0 : word1)) goto branch2;
    word0 = load<U32>(arg1, 0);
    value4 = value2 ? word0 : arg1;
repeat3:;
    value2 = load<S8>(value4, 0);
    switch ((value2 - 8u)) {
        case 0: goto done12;
        case 1: goto done8;
        case 2: goto done10;
        case 3: goto done6;
        case 4: goto done11;
        case 5: goto done9;
        case 6: goto done6;
        case 7: goto done6;
        case 8: goto done6;
        case 9: goto done6;
        case 10: goto done6;
        case 11: goto done6;
        case 12: goto done6;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done6;
        case 17: goto done6;
        case 18: goto done6;
        case 19: goto done6;
        case 20: goto done6;
        case 21: goto done6;
        case 22: goto done6;
        case 23: goto done6;
        case 24: goto done6;
        case 25: goto done6;
        case 26: goto done14;
        case 27: goto done6;
        case 28: goto done6;
        case 29: goto done6;
        case 30: goto done6;
        case 31: goto done6;
        case 32: goto done6;
        case 33: goto done6;
        case 34: goto done6;
        case 35: goto done6;
        case 36: goto done6;
        case 37: goto done6;
        case 38: goto done6;
        case 39: goto done13;
        default: goto done7;
    }
done14:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 34u);
    goto done4;
done13:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 47u);
    goto done4;
done12:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 98u);
    goto done4;
done11:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 102u);
    goto done4;
done10:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 110u);
    goto done4;
done9:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 114u);
    goto done4;
done8:;
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 116u);
    goto done4;
done7:;
    if (!(value2 == 92u)) {
    done6:;
        if (!U32(U32(value2 != 127u) & U32(value2 >= 32u))) {
            store<U32>(frame, 0, (value2 & 255u));
            word0 = recordwriters440((frame + 9u), 7u, 365014u, frame);
            appendtextbyte(arg2, U32(load<S8>(frame, 9)));
            appendtextbyte(arg2, U32(load<S8>(frame, 10)));
            appendtextbyte(arg2, U32(load<S8>(frame, 11)));
            appendtextbyte(arg2, U32(load<S8>(frame, 12)));
            appendtextbyte(arg2, U32(load<S8>(frame, 13)));
            appendtextbyte(arg2, U32(load<S8>(frame, 14)));
            goto done4;
        }
        appendtextbyte(arg2, value2);
        goto done4;
    }
    appendtextbyte(arg2, 92u);
    appendtextbyte(arg2, 92u);
done4:;
    ++value4;
    word0 = value4;
    word1 = load<U32>(arg1, 0);
    value2 = load<U8>(arg1, 11);
    value5 = S32(S8(value2)) < 0;
    word3 = value5;
    word2 = load<U32>(arg1, 4);
    if (word0 != ((word3 ? word1 : arg1) + (value5 ? word2 : value2))) goto repeat3;
branch2:;
    appendtextbyte(arg2, 34u);
    clientmem::popframe(frame, 16);
}

// 原函式 2444
void recordwriters2444(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    if (input == load<U32>(5438088u, 0)) {
        store<U32>(5438088u, 0, 0u);
    }
    if (input == load<U32>(5438096u, 0)) {
        store<U32>(5438096u, 0, 0u);
    }
    if (input == load<U32>(5438100u, 0)) {
        store<U32>(5438100u, 0, 0u);
    }
    if (input == load<U32>(5438092u, 0)) {
        store<U32>(5438092u, 0, 0u);
    }
    value3 = load<U32>(5438124u, 0);
    if (!value3) goto done6;
    value2 = load<U32>(5438132u, 0);
    value4 = value2 + (value3 << 2);
    value1 = value2;
    do {
        if (input == load<U32>(value1, 0)) {
            value5 = value1 + 4u;
            if (value4 != value5) {
                word0 = buffers447(value1, value5, ((((value2 + (value3 << 2)) - value1) - 4u) & 4294967292u));
            }
            store<U32>(5438124u, 0, (value3 - 1u));
            goto done6;
        }
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 != value4);
done6:;
    value3 = load<U32>(5438136u, 0);
    if (!value3) goto done10;
    value2 = load<U32>(5438144u, 0);
    value4 = value2 + (value3 << 2);
    value1 = value2;
    do {
        if (input == load<U32>(value1, 0)) {
            value5 = value1 + 4u;
            if (value4 != value5) {
                word0 = buffers447(value1, value5, ((((value2 + (value3 << 2)) - value1) - 4u) & 4294967292u));
            }
            store<U32>(5438136u, 0, (value3 - 1u));
            goto done10;
        }
        value1 = value1 + 4u;
        word0 = value1;
    } while (word0 != value4);
done10:;
    value3 = load<U32>(5438160u, 0);
    if (!value3) goto done14;
    value1 = load<U32>(5438168u, 0);
    value2 = value1 ? value1 : 5438176u;
    value1 = value2;
    word0 = value1;
    value3 = value3 * 48u;
    value4 = value3 - 48u;
    if (!(udiv(value4, 48u) & 1u)) {
        if (input == load<U32>(value2, 28)) {
            store<U32>(value2, 28, 0u);
        }
        if (input == load<U32>(value2, 32)) {
            store<U32>(value2, 32, 0u);
        }
        value1 = value2 + 48u;
    }
    if (value4 <= 47u) goto done14;
    value2 = value2 + value3;
    do {
        if (input == load<U32>(value1, 28)) {
            store<U32>(value1, 28, 0u);
        }
        if (input == load<U32>(value1, 32)) {
            store<U32>(value1, 32, 0u);
        }
        if (input == load<U32>(value1, 76)) {
            store<U32>(value1, 76, 0u);
        }
        if (input == load<U32>(value1, 80)) {
            store<U32>(value1, 80, 0u);
        }
        value1 = value1 + 96u;
        word0 = value1;
    } while (word0 != value2);
done14:;
}

// 原函式 2448
void recordwriters2448(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0;
    frame = clientmem::pushframe(48);
    if (!load<U8>(5450216u, 0)) {
        store<U8>(frame, 6, 255u);
        store<U8>(frame, 10, 255u);
        store<U16>(frame, 8, 65535u);
        store<U16>(frame, 4, 65535u);
        browserhooks1257(5449752u, 8985071895872ull, (frame + 4u));
        store<U8>(5450216u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    store<U64>(frame, 24, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value2 = load<F32>(input, 16);
    value4 = load<F32>(input, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 8);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 0, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 8, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 16, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    value2 = load<F32>(input, 20);
    value4 = load<F32>(input, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 12);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 4, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 12, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 20, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    store<U32>(frame, 20, 5449752u);
    store<U32>(frame, 16, 5450180u);
    paths787(5450184u, input, (frame + 16u));
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2449
void recordwriters2449(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0;
    frame = clientmem::pushframe(48);
    if (!load<U8>(5451980u, 0)) {
        store<U8>(frame, 6, 255u);
        store<U8>(frame, 10, 255u);
        store<U16>(frame, 8, 65535u);
        store<U16>(frame, 4, 65535u);
        browserhooks1257(5451516u, 2546915939878ull, (frame + 4u));
        store<U8>(5451980u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    store<U64>(frame, 24, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value2 = load<F32>(input, 16);
    value4 = load<F32>(input, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 8);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 0, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 8, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 16, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    value2 = load<F32>(input, 20);
    value4 = load<F32>(input, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 12);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 4, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 12, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 20, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    store<U32>(frame, 20, 5451516u);
    store<U32>(frame, 16, 5451944u);
    paths787(5451948u, input, (frame + 16u));
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2451
void recordwriters2451(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1, word2;
    value2 = load<U32>(arg2, 0);
    if (load<U32>(value2, 4) >= 2u) {
        arg1 = 1u;
        do {
            value2 = load<U32>(value2, 0) + arg1;
            word1 = load<U8>(value2, 0);
            word2 = load<U32>(arg2, 4) + (arg1 & 3u);
            store<U8>(value2, 0, (word1 ^ U32(load<U8>(word2, 0))));
            ++arg1;
            word0 = arg1;
            value2 = load<U32>(arg2, 0);
            word1 = value2;
        } while (word0 < load<U32>(word1, 4));
    }
}

// 原函式 2454
void recordwriters2454(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, input);
    word0 = values976(4612360u, 401080u, input);
    recordwriters1631(4612360u);
    clientmem::popframe(frame, 16);
}

// 原函式 2460
U32 recordwriters2460(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, scratch7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, frame = 0, value13 = 0;
    U32 word0, word1, word2, word3, word4;
    U64 value14 = 0, wide0, wide1;
    F32 value15 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(arg1, 0);
    value2 = load<U32>(arg1, 12);
    value8 = value2 & (arg2 >> 7);
    value14 = load<U64>((value3 + value8), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value4 = value4 + 8u;
            value8 = (value4 + value8) & value2;
            value14 = load<U64>((value3 + value8), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    value8 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value8) & value2;
    value4 = load<U32>(arg1, 20);
    if (value4) goto done4;
    value4 = 0u;
    if (U32(load<U8>((value3 + value8), 0u)) == 254u) goto done4;
    value2 = load<U32>(arg1, 12);
    if (!value2) {
        owners2459(arg1, 1u);
        goto done5;
    }
    word0 = load<U32>(arg1, 8);
    if (!(word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch7;
    scratch7 = clientmem::pushframe(48);
    value2 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 12);
    value5 = value2 + value4;
    value10 = value5 + 1u;
    if (value10 == value2) goto done8;
    value3 = value2;
    value8 = value4 - 7u;
    value4 = ((value8 >> 3) + 1u) & 3u;
    if (value4) {
        do {
            value14 = load<U64>(value3, 0) & 9259542123273814144ull;
            store<U64>(value3, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value3 = value3 + 8u;
            ++value9;
            word0 = value9;
        } while (word0 != value4);
    }
    if (value8 < 24u) goto done8;
    do {
        value14 = load<U64>(value3, 0) & 9259542123273814144ull;
        store<U64>(value3, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value14 = load<U64>(value3, 8) & 9259542123273814144ull;
        store<U64>(value3, 8, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value14 = load<U64>(value3, 16) & 9259542123273814144ull;
        store<U64>(value3, 16, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value14 = load<U64>(value3, 24) & 9259542123273814144ull;
        store<U64>(value3, 24, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value3 = value3 + 32u;
        word0 = value3;
    } while (word0 != value10);
done8:;
    value14 = load<U64>(value2, 0);
    store<U8>(value5, 0, 255u);
    store<U64>(value5, 1, value14);
    word0 = arg1;
    value11 = load<U32>(arg1, 12);
    if (value11) {
        value8 = scratch7 + 40u;
        do {
            value13 = load<U32>(arg1, 0);
            value4 = value13 + value6;
            if (U32(load<U8>(value4, 0)) != 254u) goto done14;
            value9 = 0u;
            value5 = value6 * 44u;
            value3 = value5 + load<U32>(arg1, 4);
            word1 = load<U8>(value3, 0);
            word2 = load<U8>(value3, 1);
            word4 = load<U8>(value3, 16);
            value2 = recordreaders686(word1, word2, (value3 + 2u), word4);
            word1 = __builtin_rotateleft32(((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u), 13u);
            value2 = load<U32>(value3, 28);
            word1 = ((word1 * 5u) - 430675100u) ^ ((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u);
            word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
            value2 = load<U8>(value3, 32);
            word1 = word1 ^ ((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u);
            word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
            value15 = load<F32>(value3, 36);
            word3 = __builtin_bit_cast(U32, value15);
            value2 = U32(value15 == 0.0f) ? 0u : word3;
            word1 = word1 ^ ((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u);
            value14 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
            value10 = U32(((value14 >> (32ull & 63)) ^ value14));
            value2 = (value10 >> 7) & value11;
            value3 = value2;
            word1 = value3;
            value14 = load<U64>((value2 + value13), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value14) {
                do {
                    value9 = value9 + 8u;
                    value3 = (value9 + value3) & value11;
                    value14 = load<U64>((value13 + value3), 0u);
                    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide1 = value14;
                } while (!wide1);
            }
            value9 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value3) & value11;
            word2 = value9;
            if ((value11 & ((word2 - value2) ^ (value6 - value2))) <= 7u) {
                value3 = value10 & 127u;
                store<U8>(value4, 0, value3);
                word1 = load<U32>(arg1, 0);
                value2 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value2 & (value6 - 8u)) + (value2 & 7u))), 1u, value3);
                goto done14;
            }
            value2 = value9 + value13;
            value4 = U32(load<U8>(value2, 0));
            value3 = value10 & 127u;
            store<U8>(value2, 0, value3);
            word1 = load<U32>(arg1, 0);
            value2 = load<U32>(arg1, 12);
            store<U8>((word1 + ((value2 & (value9 - 8u)) + (value2 & 7u))), 1u, value3);
            value2 = load<U32>(arg1, 4);
            if (value4 == 128u) {
                value3 = value2 + (value9 * 44u);
                value4 = value2 + value5;
                store<U64>(value3, 0, load<U64>(value4, 0));
                store<U64>(value3, 32, load<U64>(value4, 32));
                store<U64>(value3, 24, load<U64>(value4, 24));
                store<U64>(value3, 16, load<U64>(value4, 16));
                store<U64>(value3, 8, load<U64>(value4, 8));
                value2 = load<U32>(value4, 40);
                store<U32>(value4, 40, 0u);
                store<U32>(value3, 40, value2);
                indirect766((value4 + 40u), 0u);
                store<U8>((load<U32>(arg1, 0) + value6), 0u, 128u);
                word1 = load<U32>(arg1, 0);
                value2 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value2 & (value6 - 8u)) + (value2 & 7u))), 1u, 128u);
                goto done14;
            }
            value2 = value2 + value5;
            store<U64>(scratch7, 32, load<U64>(value2, 32));
            store<U64>(scratch7, 24, load<U64>(value2, 24));
            store<U64>(scratch7, 16, load<U64>(value2, 16));
            store<U64>(scratch7, 8, load<U64>(value2, 8));
            store<U64>(scratch7, 0, load<U64>(value2, 0));
            value4 = load<U32>(value2, 40);
            store<U32>(value2, 40, 0u);
            indirect766((value2 + 40u), 0u);
            value2 = load<U32>(arg1, 4);
            value10 = value2 + value5;
            value3 = value9 * 44u;
            value5 = value2 + value3;
            store<U64>(value10, 0, load<U64>(value5, 0));
            store<U64>(value10, 32, load<U64>(value5, 32));
            store<U64>(value10, 24, load<U64>(value5, 24));
            store<U64>(value10, 16, load<U64>(value5, 16));
            store<U64>(value10, 8, load<U64>(value5, 8));
            value2 = load<U32>(value5, 40);
            store<U32>(value5, 40, 0u);
            store<U32>(value10, 40, value2);
            indirect766((value5 + 40u), 0u);
            value2 = load<U32>(arg1, 4) + value3;
            store<U64>(value2, 0, load<U64>(scratch7, 0));
            store<U64>(value2, 32, load<U64>(scratch7, 32));
            store<U64>(value2, 24, load<U64>(scratch7, 24));
            store<U64>(value2, 16, load<U64>(scratch7, 16));
            store<U64>(value2, 8, load<U64>(scratch7, 8));
            store<U32>(scratch7, 40, 0u);
            store<U32>(value2, 40, value4);
            indirect766(value8, 0u);
            --value6;
        done14:;
            ++value6;
            word1 = value6;
            value11 = load<U32>(arg1, 12);
            word2 = value11;
        } while (word1 != word2);
        word1 = U32(value6 == 7u) ? 6u : (value6 - (value6 >> 3));
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U32>(word0, 20, (word1 - load<U32>(arg1, 8)));
    clientmem::popframe(scratch7, 48);
    goto done5;
branch7:;
    owners2459(arg1, ((value2 << 1) | 1u));
done5:;
    value3 = load<U32>(arg1, 0);
    probehashslot((frame + 8u), value3, load<U32>(arg1, 12), arg2);
    value8 = load<U32>(frame, 8);
    value4 = load<U32>(arg1, 20);
done4:;
    store<U32>(arg1, 8, (load<U32>(arg1, 8) + 1u));
    store<U32>(arg1, 20, U32(value4 - U32(U32(load<U8>((value3 + value8), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value8;
}

// 原函式 2462
U32 recordwriters2462(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word2, word3;
    U32 word4, word5;
    U64 value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0;
    word2 = load<U8>(input, 0);
    word3 = load<U8>(input, 1);
    word5 = load<U8>(input, 16);
    value1 = recordreaders686(word2, word3, (input + 2u), word5);
    word2 = __builtin_rotateleft32(((((value1 * 3432918353u) >> 17) | (value1 * 380141568u)) * 461845907u), 13u);
    value1 = load<U32>(input, 28);
    word2 = ((word2 * 5u) - 430675100u) ^ ((((value1 * 3432918353u) >> 17) | (value1 * 380141568u)) * 461845907u);
    word2 = (U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u;
    value1 = load<U8>(input, 32);
    word2 = word2 ^ ((((value1 * 3432918353u) >> 17) | (value1 * 380141568u)) * 461845907u);
    word2 = (U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u;
    value8 = load<F32>(input, 36);
    word4 = __builtin_bit_cast(U32, value8);
    value1 = U32(value8 == 0.0f) ? 0u : word4;
    word2 = word2 ^ ((((value1 * 3432918353u) >> 17) | (value1 * 380141568u)) * 461845907u);
    value4 = (U64(((U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value3 = U32(((value4 >> (32ull & 63)) ^ value4));
    value1 = buffers2461(5189020u, input, value3);
    if (value1 == 4294967295u) {
        value1 = recordwriters2460(5189020u, value3);
        value2 = load<U32>(5189024u, 0) + (value1 * 44u);
        store<U64>(value2, 0, load<U64>(input, 0));
        value4 = load<U64>(input, 8);
        value5 = load<U64>(input, 16);
        value6 = load<U64>(input, 24);
        value7 = load<U64>(input, 32);
        store<U32>(value2, 40, 0u);
        store<U64>(value2, 32, value7);
        store<U64>(value2, 24, value6);
        store<U64>(value2, 16, value5);
        store<U64>(value2, 8, value4);
        input = value3 & 127u;
        store<U8>((value1 + load<U32>(5189020u, 0)), 0u, input);
        word0 = load<U32>(5189020u, 0);
        value2 = load<U32>(5189032u, 0);
        store<U8>((word0 + ((value2 & (value1 - 8u)) + (value2 & 7u))), 1u, input);
    }
    return ((load<U32>(5189024u, 0) + (value1 * 44u)) + 40u);
}

// 原函式 2463
void recordwriters2463(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, word0, word1;
    U64 value7 = 0, wide0;
    frame = stackptr - 48u;
    value6 = arg2 + arg3;
    if (!arg3) goto done5;
    arg3 = arg2;
    do {
        value3 = load<U8>(arg3, 0);
        word0 = value3;
        if (!(word0 == 48u)) goto branch7;
        ++arg3;
        word0 = arg3;
    } while (word0 != value6);
    goto done5;
branch7:;
    if (arg3 == value6) goto done5;
    if (!(((value3 - 48u) & 255u) < 10u)) {
        value6 = arg3;
    done5:;
        arg3 = 0u;
        if (arg2 == value6) goto done2;
        goto done3;
    }
    value3 = 10u;
    do {
        arg2 = U32(load<U8>(arg3, 0)) - 48u;
        if ((arg2 & 255u) >= 10u) {
            arg2 = load<U32>((frame + (value3 << 2)), 0u);
            goto done9;
        }
        --value3;
        store<U32>((frame + (value3 << 2)), 0u, arg2);
        ++arg3;
        word0 = arg3;
        if (word0 == value6) goto done9;
    } while (value3);
done9:;
    if (S32(value3) > 7) goto done11;
    value4 = value3 + 1u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 2u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 100u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 3u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 1000u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 4u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10000u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 5u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 100000u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 6u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 1000000u) + arg2;
    if (value4 == 8u) goto done11;
    value4 = value3 + 7u;
    arg2 = ((load<U32>((frame + (value4 << 2)), 0u)) * 10000000u) + arg2;
    if (value4 == 8u) goto done11;
    arg2 = ((load<U32>(((value3 << 2) + frame), 32u)) * 100000000u) + arg2;
done11:;
    wide0 = load<U32>(frame, 36);
    value7 = wide0 * U64(load<U32>((((0u - value3) << 2) + 4610164u), 0u));
    value3 = U32(value7);
    arg3 = arg3 - U32((U32((value7 >> (32ull & 63)))) != 0u);
    word1 = arg3;
    if (value6 != word1) {
        if (((U32(load<U8>(arg3, 0)) - 48u) & 255u) < 10u) goto done2;
        if (value3 <= (arg2 ^ 4294967295u)) goto done12;
        goto done2;
    }
    if (value3 > (arg2 ^ 4294967295u)) goto done2;
done12:;
    arg3 = arg2 + value3;
done3:;
    store<U32>(arg1, 0, arg3);
    store<U8>(arg1, 4, 1u);
    return;
done2:;
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 4, 0u);
}

// 原函式 2466
U32 recordwriters2466(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0, word0;
    U32 word1, word2, word3, word5;
    U64 value13 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 12);
    value2 = value5 & (arg2 >> 7);
    value13 = load<U64>((value4 + value2), 0u);
    value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value13) {
        do {
            value3 = value3 + 8u;
            value2 = (value3 + value2) & value5;
            value13 = load<U64>((value4 + value2), 0u);
            value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value13;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value2) & value5;
    value3 = load<U32>(arg1, 20);
    if (value3) goto done4;
    value3 = 0u;
    if (U32(load<U8>((value2 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(arg1, 12);
    if (!value2) {
        owners2458(arg1, 1u);
        goto done5;
    }
    word0 = load<U32>(arg1, 8);
    if (word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1))) {
        value4 = stackptr + 4294967232u;
        stackptr = value4;
        value3 = load<U32>(arg1, 0);
        value6 = load<U32>(arg1, 12);
        value5 = value3 + value6;
        value7 = value5 + 1u;
        if (value7 == value3) goto done8;
        value2 = value3;
        value8 = value6 - 7u;
        value9 = ((value8 >> 3) + 1u) & 3u;
        if (value9) {
            value6 = 0u;
            do {
                value13 = load<U64>(value2, 0) & 9259542123273814144ull;
                store<U64>(value2, 0, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = value2 + 8u;
                ++value6;
                word0 = value6;
            } while (word0 != value9);
        }
        if (value8 < 24u) goto done8;
        do {
            value13 = load<U64>(value2, 0) & 9259542123273814144ull;
            store<U64>(value2, 0, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 8) & 9259542123273814144ull;
            store<U64>(value2, 8, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 16) & 9259542123273814144ull;
            store<U64>(value2, 16, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value13 = load<U64>(value2, 24) & 9259542123273814144ull;
            store<U64>(value2, 24, (((value13 >> (7ull & 63)) + (value13 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value2 = value2 + 32u;
            word0 = value2;
        } while (word0 != value7);
    done8:;
        value13 = load<U64>(value3, 0);
        store<U8>(value5, 0, 255u);
        store<U64>(value5, 1, value13);
        word0 = arg1;
        value7 = load<U32>(arg1, 12);
        if (value7) {
            value5 = 0u;
            do {
                value8 = load<U32>(arg1, 0);
                value12 = value8 + value5;
                if (U32(load<U8>(value12, 0)) != 254u) goto done14;
                value9 = value5 << 6;
                value2 = value9 + load<U32>(arg1, 4);
                value3 = load<U8>(value2, 0);
                word1 = __builtin_rotateleft32(((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u), 13u);
                value3 = load<U8>(value2, 1);
                word1 = ((word1 * 5u) - 430675100u) ^ ((((value3 * 3432918353u) >> 17) | (value3 * 380141568u)) * 461845907u);
                word1 = (U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u;
                word2 = load<U8>(value2, 4);
                word3 = load<U8>(value2, 5);
                word5 = load<U8>(value2, 20);
                value2 = recordreaders686(word2, word3, (value2 + 6u), word5);
                word1 = word1 ^ ((((value2 * 3432918353u) >> 17) | (value2 * 380141568u)) * 461845907u);
                value13 = (U64(((U32(__builtin_rotateleft32(word1, 13u)) * 5u) - 430675100u))) * 3432918353ull;
                value11 = U32(((value13 >> (32ull & 63)) ^ value13));
                value3 = (value11 >> 7) & value7;
                value2 = value3;
                word1 = value2;
                value13 = load<U64>((value3 + value8), 0u);
                value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                if (!value13) {
                    value6 = 0u;
                    value2 = value3;
                    do {
                        value6 = value6 + 8u;
                        value2 = (value6 + value2) & value7;
                        value13 = load<U64>((value8 + value2), 0u);
                        value13 = (value13 & ((value13 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                        wide1 = value13;
                    } while (!wide1);
                }
                value6 = ((U32(U64(__builtin_ctzg(value13, 64))) >> 3) + value2) & value7;
                word1 = value6;
                if ((((word1 - value3) ^ (value5 - value3)) & value7) <= 7u) {
                    value2 = value11 & 127u;
                    store<U8>(value12, 0, value2);
                    word1 = load<U32>(arg1, 0);
                    value3 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value3 & (value5 - 8u)) + (value3 & 7u))), 1u, value2);
                    goto done14;
                }
                value2 = value6 + value8;
                value3 = U32(load<U8>(value2, 0));
                word1 = value2;
                value2 = value11 & 127u;
                store<U8>(word1, 0, value2);
                word1 = load<U32>(arg1, 0);
                value7 = load<U32>(arg1, 12);
                store<U8>((word1 + ((value7 & (value6 - 8u)) + (value7 & 7u))), 1u, value2);
                value2 = load<U32>(arg1, 4);
                if (value3 == 128u) {
                    recordwriters1586((value2 + (value6 << 6)), (value2 + value9));
                    store<U8>((load<U32>(arg1, 0) + value5), 0u, 128u);
                    word1 = load<U32>(arg1, 0);
                    value2 = load<U32>(arg1, 12);
                    store<U8>((word1 + ((value2 & (value5 - 8u)) + (value2 & 7u))), 1u, 128u);
                    goto done14;
                }
                value2 = value2 + value9;
                store<U64>(value4, 24, load<U64>(value2, 24));
                store<U64>(value4, 16, load<U64>(value2, 16));
                store<U64>(value4, 8, load<U64>(value2, 8));
                store<U64>(value4, 0, load<U64>(value2, 0));
                store<U32>(value4, 40, 0u);
                store<U64>(value4, 32, 0ull);
                store<U32>(value4, 32, load<U32>(value2, 32));
                store<U32>(value4, 36, load<U32>(value2, 36));
                store<U32>(value4, 40, load<U32>(value2, 40));
                store<U32>(value2, 40, 0u);
                store<U64>(value2, 32, 0ull);
                store<U16>(value4, 60, U32(load<U16>(value2, 60)));
                store<U64>(value4, 52, load<U64>(value2, 52));
                store<U64>(value4, 44, load<U64>(value2, 44));
                word1 = browserhooks398((value2 + 32u));
                value2 = load<U32>(arg1, 4);
                value3 = value6 << 6;
                recordwriters1586((value2 + value9), (value2 + value3));
                recordwriters1586((load<U32>(arg1, 4) + value3), value4);
                --value5;
            done14:;
                ++value5;
                word1 = value5;
                value7 = load<U32>(arg1, 12);
                word2 = value7;
            } while (word1 != word2);
            word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
            goto done12;
        }
        word1 = 0u;
    done12:;
        store<U32>(word0, 20, (word1 - load<U32>(arg1, 8)));
        clientmem::popframe(value4, 64);
        goto done5;
    }
    owners2458(arg1, ((value2 << 1) | 1u));
done5:;
    value4 = load<U32>(arg1, 0);
    probehashslot((frame + 8u), value4, load<U32>(arg1, 12), arg2);
    value2 = load<U32>(frame, 8);
    value3 = load<U32>(arg1, 20);
done4:;
    store<U32>(arg1, 8, (load<U32>(arg1, 8) + 1u));
    store<U32>(arg1, 20, U32(value3 - U32(U32(load<U8>((value2 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2471
void recordwriters2471(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 maximum2;
    F32 real1, real2;
    U32 value15 = 0, value16 = 0, word0, word2;
    if (load<U8>(arg2, 344)) goto done2;
    value5 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 8);
    value6 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 0);
    arg3 = arg2 + 4u;
    localization2470(arg3);
    value10 = paths389(arg3);
    value11 = load<F32>(arg2, 44);
    value8 = load<F32>(arg2, 48);
    if (!load<U8>(5634568u, 0)) goto done4;
    arg3 = U32(load<U16>(5634568u, 0));
    clientstate::ensurediscovery();
    if (U32((arg3 & 255u) == 4u) & U32(arg3 <= 2047u)) goto done4;
    arg3 = arg2 + 56u;
    localization2469(arg3);
    value15 = 100u;
    word0 = 96u;
    goto done3;
done4:;
    arg3 = arg2 + 104u;
    value15 = 148u;
    word0 = 144u;
done3:;
    value16 = word0;
    value12 = paths389(arg3);
    value13 = load<F32>((arg2 + value16), 0u);
    value9 = load<F32>((arg2 + value15), 0u);
    store<F32>(arg2, 312, value3);
    store<F32>(arg2, 304, value4);
    store<U64>(arg2, 296, 4629700416936869888ull);
    store<U64>(arg2, 288, 4629700416936869888ull);
    store<U64>(arg2, 280, 4629700416936869888ull);
    store<F32>(arg2, 272, value3);
    store<F32>(arg2, 264, value4);
    maximum = __builtin_wasm_max_f32((value5 + -250.0f), 0.0f);
    store<F32>(arg2, 236, maximum);
    store<F32>(arg2, 232, value3);
    maximum2 = __builtin_wasm_max_f32((value6 + -250.0f), 0.0f);
    store<F32>(arg2, 228, maximum2);
    store<F32>(arg2, 224, value4);
    store<U64>(arg2, 216, 4862198748840329216ull);
    store<U64>(arg2, 208, 4862198748840329216ull);
    store<U64>(arg2, 200, 4862198748840329216ull);
    store<F32>(arg2, 196, value5);
    store<F32>(arg2, 192, value3);
    store<F32>(arg2, 188, value6);
    store<F32>(arg2, 184, value4);
    value3 = F32((F64(value8) * 1.4));
    store<F32>(arg2, 260, value3);
    store<F32>(arg2, 252, value3);
    store<F32>(arg2, 244, value3);
    value5 = F32((F64(value9) * 1.4));
    store<F32>(arg2, 340, value5);
    store<F32>(arg2, 332, value5);
    store<F32>(arg2, 324, value5);
    value6 = __builtin_wasm_max_f32((maximum - value3), 0.0f);
    store<F32>(arg2, 276, value6);
    value7 = __builtin_wasm_max_f32((maximum2 - value3), 0.0f);
    store<F32>(arg2, 268, value7);
    word0 = arg2;
    real1 = value10;
    value4 = value8 * value11;
    value4 = value4 + value4;
    real2 = value4;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 256, value4);
    store<F32>(arg2, 248, value4);
    store<F32>(arg2, 240, value4);
    value3 = ((value3 + 250.0f) + 3.0f) + value5;
    store<F32>(arg2, 180, value3);
    store<F32>(arg2, 172, value3);
    store<F32>(arg2, 164, value3);
    store<F32>(arg2, 316, (__builtin_wasm_max_f32((value6 + -3.0f), 0.0f)));
    store<F32>(arg2, 308, (__builtin_wasm_max_f32((value7 + -3.0f), 0.0f)));
    word0 = arg2;
    real1 = value12;
    value3 = value9 * value13;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done9;
    }
    word2 = 2147483648u;
done9:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 336, value3);
    store<F32>(arg2, 328, value3);
    store<F32>(arg2, 320, value3);
    value4 = __builtin_wasm_max_f32((U32(value4 > 500.0f) ? value4 : 500.0f), 0.0f);
    value3 = U32(value3 > value4) ? value3 : value4;
    store<F32>(arg2, 176, value3);
    store<F32>(arg2, 168, value3);
    store<F32>(arg2, 160, value3);
    if (load<U8>(arg2, 344)) goto done2;
    store<U8>(arg2, 344, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 160));
    store<U64>(arg1, 16, load<U64>(arg2, 176));
    store<U64>(arg1, 8, load<U64>(arg2, 168));
}

// 原函式 2474
void recordwriters2474(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 128)) goto done2;
    if (!load<U8>(input, 124)) goto done2;
    if (!load<U8>(input, 104)) {
        value2 = U32(load<U8>(input, 112));
        value6 = load<U32>(input, 76);
        store<U8>(frame, 14, U32(load<U8>(input, 115)));
        store<U16>(frame, 12, U32(load<U16>(input, 113)));
        value3 = load<U32>(input, 120);
        value4 = load<U32>(input, 116);
        goto done4;
    }
    time_ms = clockms();
    if (time_ms < load<F64>(input, 96)) goto done2;
    value5 = U32(load<U8>(input, 128));
    value2 = U32(load<U8>(input, 112));
    value6 = load<U32>(input, 76);
    store<U8>(frame, 14, U32(load<U8>(input, 115)));
    store<U16>(frame, 12, U32(load<U16>(input, 113)));
    value3 = load<U32>(input, 120);
    value4 = load<U32>(input, 116);
    if (value5) {
    done4:;
        store<U8>(input, 128, 0u);
    }
    if (value2) goto done6;
    if (value3) goto done6;
    if (!load<U8>(input, 44)) goto done2;
    store<U8>(input, 44, 0u);
    goto done2;
done6:;
    store<U8>(input, 32, value2);
    value2 = U32(load<U8>(frame, 14));
    value5 = U32(load<U16>(frame, 12));
    store<U32>(input, 40, value3);
    store<U32>(input, 36, value4);
    store<U16>(input, 33, value5);
    store<U8>(input, 35, value2);
    if (!load<U8>(input, 44)) {
        store<U8>(input, 44, 1u);
    }
    store<U32>(input, 64, 1065353216u);
    store<F64>(input, 48, clockms());
    if (!load<U8>(input, 56)) {
        store<U8>(input, 56, 1u);
    }
    store<U32>(input, 136, 0u);
    store<U32>(input, 28, (value4 ? 0u : (value6 - value3)));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2479
void recordwriters2479(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real0, real1, real2;
    U32 value16 = 0, word0, word1, word2;
    if (load<U8>(arg2, 396)) goto done2;
    value10 = load<F32>(arg3, 12);
    value5 = load<F32>(arg3, 8);
    value11 = load<F32>(arg3, 4);
    value4 = load<F32>(arg3, 0);
    value14 = paths389(arg2);
    arg3 = load<U32>(arg2, 48);
    value15 = load<F32>(arg2, 40);
    value13 = load<F32>(arg2, 44);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        if (U32(load<U8>((arg3 + 5662400u), 0u)) > 99u) goto done6;
    }
    word0 = load<U32>(arg2, 48) + 4552464u;
    if (!load<U8>(word0, 0)) goto done6;
    if (load<U8>(arg2, 52)) goto done6;
    real0 = paths389((arg2 + 92u));
    value7 = load<F32>(arg2, 136);
    value3 = value7 * load<F32>(arg2, 132);
    value3 = value3 + value3;
    real1 = value3;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done8;
    }
    word1 = 2147483648u;
done8:;
    value3 = real0 + (F32(S32((word1 << 1))));
    value7 = F32((F64(value7) * 1.4));
    goto done5;
done6:;
    owners789((arg2 + 60u), value4);
    value16 = load<U32>(arg2, 80);
    if (!value16) goto done5;
    arg3 = load<U32>(arg2, 88);
    value16 = arg3 + (value16 * 48u);
    do {
        real0 = paths389(arg3);
        value6 = load<F32>(arg3, 44);
        value8 = value6 * load<F32>(arg3, 40);
        value8 = value8 + value8;
        real1 = value8;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value8);
            goto done11;
        }
        word1 = 2147483648u;
    done11:;
        value8 = real0 + (F32(S32((word1 << 1))));
        value3 = U32(value3 < value8) ? value8 : value3;
        value7 = value7 + (F32((F64(value6) * 1.4)));
        arg3 = arg3 + 48u;
        word0 = arg3;
    } while (word0 != value16);
done5:;
    value6 = 0.0f;
    value8 = 0.0f;
    word0 = arg2;
    real1 = 0.0f;
    if (!load<U8>(arg2, 144)) goto done13;
    arg3 = load<U32>(arg2, 140);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        real1 = 0.0f;
        if (U32(load<U8>((arg3 + 5662400u), 0u)) > 99u) goto done13;
    }
    strings1269((arg2 + 192u));
    real1 = paths389((arg2 + 196u));
    value9 = load<F32>(arg2, 240);
    value6 = value9 * load<F32>(arg2, 236);
    value6 = value6 + value6;
    real2 = value6;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done17;
    }
    word2 = 2147483648u;
done17:;
    value8 = real1 + (F32(S32((word2 << 1))));
    value6 = __builtin_wasm_max_f32(value4, 0.0f);
    value8 = (U32(value6 < value8) ? value8 : value6) + 0.0f;
    value12 = __builtin_wasm_max_f32(value5, 0.0f) + 0.0f;
    value6 = value6 + 0.0f;
    real1 = (F32((F64(value9) * 1.4))) + 10.0f;
done13:;
    value9 = real1;
    store<F32>(word0, 392, real1);
    store<F32>(arg2, 388, value12);
    store<F32>(arg2, 384, value9);
    store<F32>(arg2, 380, value8);
    store<F32>(arg2, 376, value9);
    store<F32>(arg2, 372, value6);
    store<F32>(arg2, 364, value5);
    store<F32>(arg2, 356, value4);
    store<F32>(arg2, 352, value7);
    store<F32>(arg2, 348, value3);
    store<F32>(arg2, 344, value7);
    store<F32>(arg2, 340, value3);
    store<F32>(arg2, 336, value7);
    store<F32>(arg2, 332, value3);
    store<F32>(arg2, 324, value5);
    store<F32>(arg2, 316, value4);
    store<F32>(arg2, 288, value10);
    store<F32>(arg2, 284, value5);
    store<F32>(arg2, 280, value11);
    store<F32>(arg2, 276, value4);
    value4 = F32((F64(value13) * 1.4));
    store<F32>(arg2, 312, value4);
    store<F32>(arg2, 304, value4);
    store<F32>(arg2, 296, value4);
    value10 = __builtin_wasm_max_f32((value10 - value4), 0.0f);
    store<F32>(arg2, 328, value10);
    value11 = __builtin_wasm_max_f32((value11 - value4), 0.0f);
    store<F32>(arg2, 320, value11);
    word0 = arg2;
    real1 = value14;
    value5 = value13 * value15;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done19;
    }
    word2 = 2147483648u;
done19:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 308, value5);
    store<F32>(arg2, 300, value5);
    store<F32>(arg2, 292, value5);
    value4 = ((value4 + 0.0f) + value7) + value9;
    store<F32>(arg2, 272, value4);
    store<F32>(arg2, 264, value4);
    store<F32>(arg2, 256, value4);
    store<F32>(arg2, 368, (__builtin_wasm_max_f32((value10 - value7), 0.0f)));
    store<F32>(arg2, 360, (__builtin_wasm_max_f32((value11 - value7), 0.0f)));
    value7 = U32(value5 > 0.0f) ? value5 : 0.0f;
    value3 = U32(value3 > value7) ? value3 : value7;
    store<F32>(arg2, 268, (U32(value3 < value12) ? value12 : value3));
    store<F32>(arg2, 260, (U32(value3 < value8) ? value8 : value3));
    store<F32>(arg2, 252, (U32(value3 < value6) ? value6 : value3));
    if (load<U8>(arg2, 396)) goto done2;
    store<U8>(arg2, 396, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 252));
    store<U64>(arg1, 16, load<U64>(arg2, 268));
    store<U64>(arg1, 8, load<U64>(arg2, 260));
}

// 原函式 2480
void recordwriters2480(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real0, real1;
    F32 real2;
    U32 value13 = 0, word0, word1, word2;
    value13 = arg2 + 68u;
    if (load<U8>(arg2, 172)) goto done2;
    value6 = load<F32>(arg3, 12);
    value5 = load<F32>(arg3, 8);
    value7 = load<F32>(arg3, 4);
    value8 = load<F32>(arg3, 0);
    arg3 = load<U32>(arg2, 0);
    value9 = paths389(arg3);
    value10 = load<F32>(arg3, 40);
    value11 = load<F32>(arg3, 44);
    word0 = load<U32>(arg2, 0);
    value12 = load<F32>(word0, 44);
    if (load<U8>(arg2, 4)) {
        real0 = paths389((arg2 + 12u));
        value3 = load<F32>(arg2, 56);
        value4 = value3 * load<F32>(arg2, 52);
        value4 = value4 + value4;
        real1 = value4;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value4);
            goto done4;
        }
        word1 = 2147483648u;
    done4:;
        value4 = real0 + (F32(S32((word1 << 1))));
        value3 = F32((F64(value3) * 1.4));
    }
    store<F32>(arg2, 168, value3);
    store<F32>(arg2, 164, value4);
    store<F32>(arg2, 160, value3);
    store<F32>(arg2, 156, value4);
    store<F32>(arg2, 152, value3);
    store<F32>(arg2, 148, value4);
    store<F32>(arg2, 140, value5);
    store<F32>(arg2, 132, value8);
    store<F32>(arg2, 104, value6);
    store<F32>(arg2, 100, value5);
    store<F32>(arg2, 96, value7);
    store<F32>(arg2, 92, value8);
    value5 = F32((F64(value12) * 1.4));
    store<F32>(arg2, 128, value5);
    store<F32>(arg2, 120, value5);
    store<F32>(arg2, 112, value5);
    store<F32>(arg2, 144, (__builtin_wasm_max_f32((value6 - value5), 0.0f)));
    store<F32>(arg2, 136, (__builtin_wasm_max_f32((value7 - value5), 0.0f)));
    value3 = (value5 + 0.0f) + value3;
    store<F32>(arg2, 88, value3);
    store<F32>(arg2, 80, value3);
    store<F32>(arg2, 72, value3);
    word0 = arg2;
    real1 = value9;
    value3 = value11 * value10;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done6;
    }
    word2 = 2147483648u;
done6:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 124, value3);
    store<F32>(arg2, 116, value3);
    store<F32>(arg2, 108, value3);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value4 = U32(value3 < value4) ? value4 : value3;
    store<F32>(arg2, 84, value4);
    store<F32>(arg2, 76, value4);
    store<F32>(arg2, 68, value4);
    if (load<U8>(arg2, 172)) goto done2;
    store<U8>(arg2, 172, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value13, 0));
    store<U64>(arg1, 16, load<U64>(value13, 16));
    store<U64>(arg1, 8, load<U64>(value13, 8));
}

// 原函式 2481
void recordwriters2481(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word1, word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real0, real1;
    U64 value18 = 0, value19 = 0;
    frame = clientmem::pushframe(112);
    value4 = arg2 + 1044u;
    if (load<U8>(arg2, 1148)) goto done2;
    store<U64>(frame, 40, load<U64>(arg3, 8));
    store<U64>(frame, 32, load<U64>(arg3, 0));
    store<U64>(frame, 80, load<U64>(arg3, 8));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    if (load<U8>(arg2, 0)) {
        recordwriters2480((frame + 88u), (arg2 + 8u), (frame + 32u));
        value17 = load<F32>(frame, 100) + 0.0f;
        value8 = load<F32>(frame, 92);
        value9 = load<F32>(frame, 96);
        value10 = load<F32>(frame, 104);
        value14 = load<F32>(frame, 88);
        real0 = load<F32>(frame, 108);
        goto done3;
    }
    store<U64>(frame, 104, 0ull);
    store<U64>(frame, 96, 0ull);
    store<U64>(frame, 88, 0ull);
    real0 = 0.0f;
done3:;
    value15 = real0;
    store<U64>((frame + 64u), 0u, load<U64>(frame, 104));
    store<U64>(frame, 56, load<U64>(frame, 96));
    store<U64>(frame, 48, load<U64>(frame, 88));
    real1 = load<F32>(frame, 36) - value8;
    value7 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 36, value7);
    real1 = load<F32>(frame, 44) - value15;
    value16 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 44, value16);
    arg3 = load<U32>(arg2, 184);
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        real0 = 0.0f;
        if (U32(load<U8>((arg3 + 5662400u), 0u)) > 99u) goto done7;
    }
    real0 = 0.0f;
    word1 = load<U8>((arg3 + 4552464u), 0u);
    if ((word1 | U32(load<U8>(arg2, 188)))) goto done7;
    if (load<U8>(arg2, 1036)) {
        value11 = load<F32>(arg2, 948);
        value6 = load<F32>(arg2, 944);
        value12 = load<F32>(arg2, 940);
        value5 = load<F32>(arg2, 936);
        value13 = load<F32>(arg2, 932);
        real0 = load<F32>(arg2, 952);
        goto done7;
    }
    value5 = load<F32>(frame, 32);
    value6 = load<F32>(frame, 40);
    store<U8>(arg2, 1036, 1u);
    store<U64>(arg2, 1028, 4737786809111543808ull);
    store<U64>(arg2, 1020, 4737786809111543808ull);
    store<U64>(arg2, 1012, 4737786809111543808ull);
    store<F32>(arg2, 1004, value6);
    store<F32>(arg2, 996, value5);
    store<U32>(arg2, 988, 0u);
    store<U32>(arg2, 980, 0u);
    store<U32>(arg2, 972, 0u);
    store<F32>(arg2, 968, value16);
    store<F32>(arg2, 964, value6);
    store<F32>(arg2, 960, value7);
    store<F32>(arg2, 956, value5);
    store<U32>(arg2, 948, 1117782016u);
    store<U32>(arg2, 940, 1117782016u);
    store<U32>(arg2, 932, 1117782016u);
    word3 = load<U8>(arg2, 200);
    value5 = word3 ? 10.0f : 0.0f;
    store<F32>(arg2, 992, value5);
    store<F32>(arg2, 984, value5);
    store<F32>(arg2, 976, value5);
    store<F32>(arg2, 1008, (__builtin_wasm_max_f32((value16 - value5), 0.0f)));
    store<F32>(arg2, 1000, (__builtin_wasm_max_f32((value7 - value5), 0.0f)));
    value5 = (value5 + 0.0f) + 24.0f;
    store<F32>(arg2, 952, value5);
    store<F32>(arg2, 944, value5);
    store<F32>(arg2, 936, value5);
    value13 = 80.0f;
    value12 = 80.0f;
    value11 = 80.0f;
    value6 = value5;
    real0 = value6;
done7:;
    value7 = real0;
    store<U64>(frame, 24, load<U64>(frame, 80));
    store<U64>(frame, 96, load<U64>(frame, 56));
    store<U64>(frame, 104, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<U64>(frame, 16, load<U64>(frame, 72));
    store<U64>(frame, 88, load<U64>(frame, 48));
    store<U64>(frame, 0, load<U64>(frame, 32));
    store<F32>(arg2, 1064, ((value15 + 0.0f) + value7));
    value10 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 1060, (U32(value10 < value11) ? value11 : value10));
    store<F32>(arg2, 1056, (value17 + value6));
    value9 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(arg2, 1052, (U32(value9 < value12) ? value12 : value9));
    store<F32>(arg2, 1048, ((value8 + 0.0f) + value5));
    value8 = U32(value14 > 0.0f) ? value14 : 0.0f;
    store<F32>(arg2, 1044, (U32(value8 < value13) ? value13 : value8));
    arg3 = U32(load<U8>(arg2, 1148));
    store<U64>((arg2 + 1076u), 0u, load<U64>(frame, 24));
    store<U64>(arg2, 1068, load<U64>(frame, 16));
    store<U64>(arg2, 1084, load<U64>(frame, 88));
    store<U64>((arg2 + 1092u), 0u, load<U64>(frame, 96));
    store<U64>((arg2 + 1100u), 0u, load<U64>(frame, 104));
    value18 = load<U64>(frame, 8);
    value19 = load<U64>(frame, 0);
    store<F32>(arg2, 1124, value13);
    store<U64>((arg2 + 1116u), 0u, value18);
    store<F32>(arg2, 1128, value5);
    store<F32>(arg2, 1132, value12);
    store<F32>(arg2, 1136, value6);
    store<F32>(arg2, 1140, value11);
    store<F32>(arg2, 1144, value7);
    store<U64>(arg2, 1108, value19);
    if (arg3) goto done2;
    store<U8>(arg2, 1148, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 112);
}

// 原函式 2482
void recordwriters2482(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0;
    U64 value5 = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real1;
    frame = clientmem::pushframe(80);
    value4 = arg2 + 1168u;
    if (load<U8>(arg2, 1272)) goto done2;
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    value5 = load<U64>(arg3, 8);
    value6 = load<U64>(arg3, 0);
    real1 = load<F32>(frame, 48) + -10.0f;
    store<F32>(frame, 48, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 32, value5);
    store<U64>(frame, 16, load<U64>(frame, 48));
    real1 = load<F32>(frame, 40) + -10.0f;
    store<F32>(frame, 40, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 24, value6);
    store<U64>(frame, 8, load<U64>(frame, 40));
    recordwriters2481((frame + 56u), (arg2 + 8u), (frame + 40u));
    store<U64>((arg2 + 1264u), 0u, load<U64>(frame, 72));
    arg3 = frame + 64u;
    store<U64>((arg2 + 1256u), 0u, load<U64>(arg3, 0));
    store<U64>(arg2, 1248, load<U64>(frame, 56));
    value9 = load<F32>(arg3, 0);
    value10 = load<F32>(frame, 72);
    value11 = load<F32>(frame, 56);
    value7 = load<F32>(frame, 60);
    value8 = load<F32>(frame, 68);
    value12 = load<F32>(frame, 76);
    store<F32>(arg2, 1188, (U32(value12 > 0.0f) ? value12 : 0.0f));
    store<F32>(arg2, 1184, (value10 + 10.0f));
    store<F32>(arg2, 1180, (U32(value8 > 0.0f) ? value8 : 0.0f));
    store<F32>(arg2, 1176, (value9 + 10.0f));
    store<F32>(arg2, 1172, (U32(value7 > 0.0f) ? value7 : 0.0f));
    store<F32>(arg2, 1168, (value11 + 10.0f));
    value5 = load<U64>(frame, 32);
    value6 = load<U64>(frame, 24);
    store<U64>(arg2, 1224, 1092616192ull);
    store<U64>(arg2, 1216, 1092616192ull);
    store<U64>(arg2, 1208, 1092616192ull);
    store<U64>(arg2, 1192, value6);
    store<U64>((arg2 + 1200u), 0u, value5);
    store<U64>(arg2, 1232, load<U64>(frame, 8));
    store<U64>((arg2 + 1240u), 0u, load<U64>(frame, 16));
    if (load<U8>(arg2, 1272)) goto done2;
    store<U8>(arg2, 1272, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 80);
}

// 原函式 2484
void recordwriters2484(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg1, 16));
    store<U64>(frame, 16, load<U64>(arg1, 8));
    store<U64>(frame, 8, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 16);
    value6 = load<F32>(arg1, 0);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg1, 8);
    value5 = value8 * 0.0f;
    value9 = value4 + (value7 + value5);
    value10 = value9 * 0.0f;
    value4 = value4 * 0.0f;
    value5 = value4 + ((value6 * 0.001953125f) + value5);
    value4 = value4 + (value7 + (value8 * 0.001953125f));
    store<F32>(arg1, 0, (value10 + (value5 + (value4 * 0.0f))));
    store<F32>(arg1, 8, (value10 + ((value5 * 0.0f) + value4)));
    store<F32>(arg1, 16, (value9 + ((value5 * -256.0f) + (value4 * -256.0f))));
    value4 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 4);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg1, 12);
    value5 = value8 * 0.0f;
    value9 = value4 + (value7 + value5);
    value10 = value9 * 0.0f;
    value4 = value4 * 0.0f;
    value5 = value4 + ((value6 * 0.001953125f) + value5);
    value4 = value4 + (value7 + (value8 * 0.001953125f));
    store<F32>(arg1, 4, (value10 + (value5 + (value4 * 0.0f))));
    store<F32>(arg1, 12, (value10 + ((value5 * 0.0f) + value4)));
    store<F32>(arg1, 20, (value9 + ((value5 * -256.0f) + (value4 * -256.0f))));
    if (!load<U8>(5450648u, 0)) {
        indirect410(5450220u, 362027u);
        store<U8>(5450648u, 0, 1u);
    }
    if (!load<U8>(5451080u, 0)) {
        browserhooks403(5450652u, 5450220u, 50.0f, 1u, 1u, 1.0f);
        store<U8>(5451080u, 0, 1u);
    }
    if (!load<U8>(5451512u, 0)) {
        browserhooks403(5451084u, 5450220u, 100.0f, 1u, 1u, 1.0f);
        store<U8>(5451512u, 0, 1u);
    }
    if (U32(load<U8>(arg1, 56)) != 1u) {
        store<U8>(arg1, 56, 1u);
        setlinejoin(load<U32>(arg1, 228), 1u);
    }
    if (load<U32>(arg1, 52) != 1u) {
        store<U32>(arg1, 52, 1u);
        setlinecap(load<U32>(arg1, 228), 1u);
    }
    store<U8>(frame, 6, U32(load<U8>(arg3, 2)));
    store<U16>(frame, 4, U32(load<U16>(arg3, 0)));
    setfillcolor(arg1, (frame + 4u));
    arg3 = owners382(5450220u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5450608u, 0)));
    }
    arg3 = owners382(5451084u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5451472u, 0)));
    }
    store<U8>(frame, 2, U32(load<U8>(arg2, 2)));
    store<U16>(frame, 0, U32(load<U16>(arg2, 0)));
    setfillcolor(arg1, frame);
    arg2 = owners382(5450220u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5450608u, 0)));
    }
    arg2 = owners382(5450652u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5451040u, 0)));
    }
    store<U64>(arg1, 0, load<U64>(frame, 8));
    store<U64>(arg1, 16, load<U64>(frame, 24));
    store<U64>(arg1, 8, load<U64>(frame, 16));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2488
void recordwriters2488(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, real1;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    value3 = load<U32>(arg3, 36);
    word0 = value3;
    if (word0 & 128u) {
        value3 = recordreaders552(arg3);
        store<U32>(arg3, 36, value3);
    }
    if (!(value3 & 15u)) {
        store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        store<U32>(arg1, 0, arg2);
        goto done4;
    }
    store<U32>(value4, 0, load<U32>(arg2, 36));
    store<U32>(value4, 4, load<U32>(arg2, 40));
    store<U32>(value4, 8, load<U32>(arg2, 52));
    store<U32>(value4, 12, load<U32>(arg2, 56));
    store<U32>(value4, 16, load<U32>(arg2, 44));
    store<U32>(value4, 20, load<U32>(arg2, 48));
    store<U64>(value4, 32, load<U64>(arg2, 68));
    store<U64>(value4, 24, load<U64>(arg2, 60));
    value3 = 0u;
    store<U8>(value4, 40, 0u);
    store<U32>(value4, 44, U32(load<U8>(arg2, 88)));
    store<U8>(value4, 48, U32(load<U8>(arg2, 89)));
    indirect1898((value4 + 56u), value4, arg3);
    word0 = arg1;
    arg1 = load<U32>(value4, 56);
    if (arg1) {
        value8 = load<U8>(arg2, 90);
        if (!value8) goto done7;
        value7 = load<U32>(arg3, 36);
        if (value7 & 128u) {
            value7 = recordreaders552(arg3);
            store<U32>(arg3, 36, value7);
        }
        if (!(value7 & 16u)) goto done7;
        value5 = load<U32>(arg2, 40);
        if (value5 >= 2u) {
            value9 = load<U32>(arg2, 36);
            value11 = load<F32>(value9, 0);
            value6 = 1u;
            value3 = 1u;
            do {
                real1 = value11;
                value10 = value9 + (value3 << 3);
                value11 = load<F32>(value10, 0);
                if (real1 != value11) {
                    real1 = load<F32>((value10 - 4u), 0u);
                    if (real1 != load<F32>(value10, 4)) goto done11;
                }
                ++value3;
                value6 = U32(value3 < value5);
            } while (value3 != value5);
        done11:;
            if (value6) goto done7;
        }
        real1 = load<F32>(arg1, 60);
        if (!U32(real1 < load<F32>(arg1, 68))) goto done7;
        real1 = load<F32>((arg1 + 64u), 0u);
        if (!U32(real1 < load<F32>(arg1, 72))) goto done7;
        value3 = U32(load<U8>(arg2, 92));
        arg2 = U32(load<U8>(arg2, 91));
        if (value7 & 128u) {
            value7 = recordreaders552(arg3);
            store<U32>(arg3, 36, value7);
        }
        if (value7 & 15u) {
            value10 = value8 == 2u;
            value9 = value10 & (arg2 & 1u);
            arg2 = arg2 >> (value10 & 31);
            value11 = load<F32>(arg3, 0);
            if (value11 != 0.0f) {
                value12 = load<F32>(arg3, 16);
                if (value11 > 0.0f) {
                    value6 = U32(value12 > 0.0f);
                    value5 = 0u;
                    word1 = 0u;
                    goto done16;
                }
                value6 = U32(!U32(value12 > 0.0f));
                value5 = 2u;
                word1 = 0u;
                goto done16;
            }
            value11 = load<F32>(arg3, 12);
            if (load<F32>(arg3, 4) > 0.0f) {
                value6 = U32(value11 > 0.0f);
                value5 = 0u;
                word1 = 1u;
                goto done16;
            }
            value6 = U32(!U32(value11 > 0.0f));
            value5 = 2u;
            word1 = 1u;
        done16:;
            arg3 = word1;
            if (word1 != value6) {
                value3 = U32((value3 & 255u) == 1u);
                arg2 = (arg2 - (arg3 | value5)) & 3u;
                if (value8 != 2u) goto done14;
                arg2 = (arg2 << 1) | value9;
                goto done14;
            }
            value3 = U32((value3 & 255u) != 1u);
            arg2 = (((arg3 - arg2) + value5) + 2u) & 3u;
            if (value8 != 2u) goto done14;
            arg2 = ((arg2 << 1) | value9) ^ 1u;
            goto done14;
        }
        if ((value3 & 255u) >= 2u) goto done3;
    done14:;
        store<U8>(arg1, 90, value8);
        store<U8>(arg1, 88, value3);
        store<U8>(arg1, 91, arg2);
        store<U8>(arg1, 92, value3);
    done7:;
        word1 = arg1;
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U32>(word0, 0, word1);
done4:;
    clientmem::popframe(value4, 64);
    return;
done3:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2490
void recordwriters2490(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 frame = 0;
    F64 value5 = 0, value6 = 0;
    frame = clientmem::pushframe(16);
    value5 = load<F64>(arg1, 168);
    value6 = value5 * 0.5;
    const F64 minimum = __builtin_wasm_min_f64(value6, 1.0);
    value6 = U32(value6 < 0.0) ? 0.0 : minimum;
    store<F64>(arg1, 168, value6);
    setopacity(load<U32>(arg1, 228), F32(value6));
    beginpath(load<U32>(arg1, 228));
    applytransform(arg1);
    roundedrect(load<U32>(arg1, 228), -10.0f, -7.0f, (arg2 + 20.0f), (arg3 + 14.0f), 5.0f, 5.0f, 5.0f, 5.0f);
    store<U8>(frame, 6, 0u);
    store<U8>(frame, 10, 0u);
    store<U16>(frame, 8, 0u);
    store<U16>(frame, 4, 0u);
    setfillcolor(arg1, (frame + 4u));
    fillpath(load<U32>(arg1, 228));
    const F64 minimum2 = __builtin_wasm_min_f64(value5, 1.0);
    value5 = U32(value5 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg1, 168, value5);
    setopacity(load<U32>(arg1, 228), F32(value5));
    indirect612(arg4, arg1, 0.0f, 0.0f);
    clientmem::popframe(frame, 16);
}

// 原函式 2492
void recordwriters2492(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word4, word3;
    U64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U64 value22 = 0, value23 = 0, wide0, wide1, wide2, wide3;
    U64 wide4;
    frame = clientmem::pushframe(336);
    value10 = arg5 & 281474976710655ull;
    value12 = arg3 & 281474976710655ull;
    value13 = (arg3 ^ arg5) & 9223372036854775808ull;
    value8 = (U32((arg5 >> (48ull & 63)))) & 32767u;
    value9 = (U32((arg3 >> (48ull & 63)))) & 32767u;
    if ((value9 - 32767u) >= 4294934530u) {
        if ((value8 - 32767u) > 4294934529u) goto done3;
    }
    value15 = arg3 & 9223372036854775807ull;
    word0 = !U32(U32(value15 == 9223090561878065152ull) ? U32(!arg2) : U32(value15 < 9223090561878065152ull));
    if (!(!word0)) {
        value13 = arg3 | 140737488355328ull;
        goto done2;
    }
    arg3 = arg5 & 9223372036854775807ull;
    if (!U32(U32(arg3 == 9223090561878065152ull) ? U32(!arg4) : U32(arg3 < 9223090561878065152ull))) {
        value13 = arg5 | 140737488355328ull;
        arg2 = arg4;
        goto done2;
    }
    if (!(arg2 | (value15 ^ 9223090561878065152ull))) {
        if (!(arg4 | (arg3 ^ 9223090561878065152ull))) {
            arg2 = 0ull;
            value13 = 9223231299366420480ull;
            goto done2;
        }
        value13 = value13 | 9223090561878065152ull;
        arg2 = 0ull;
        goto done2;
    }
    if (!(arg4 | (arg3 ^ 9223090561878065152ull))) {
        arg2 = 0ull;
        goto done2;
    }
    if (!(arg2 | value15)) {
        value13 = U32(!(arg3 | arg4)) ? 9223231299366420480ull : value13;
        arg2 = 0ull;
        goto done2;
    }
    if (!(arg3 | arg4)) {
        value13 = value13 | 9223090561878065152ull;
        arg2 = 0ull;
        goto done2;
    }
    if (value15 <= 281474976710655ull) {
        value6 = !value12;
        value6 = U32((U64(__builtin_clzg((value6 ? arg2 : value12), 64)) + (U64((value6 << 6)))));
        recordwriters613((frame + 320u), arg2, value12, (value6 - 15u));
        value6 = 16u - value6;
        value12 = load<U64>(frame, 328);
        arg2 = load<U64>(frame, 320);
    }
    if (arg3 > 281474976710655ull) goto done3;
    value7 = !value10;
    value7 = U32((U64(__builtin_clzg((value7 ? arg4 : value10), 64)) + (U64((value7 << 6)))));
    recordwriters613((frame + 304u), arg4, value10, (value7 - 15u));
    value6 = (value6 + value7) - 16u;
    value10 = load<U64>(frame, 312);
    arg4 = load<U64>(frame, 304);
done3:;
    value18 = value10 | 281474976710656ull;
    arg3 = (value18 << (15ull & 63)) | (arg4 >> (49ull & 63));
    arg5 = 8432131802713292800ull - arg3;
    recordwriters587((frame + 288u), arg3, 0ull, arg5, 0ull);
    recordwriters587((frame + 272u), (0ull - load<U64>(frame, 296)), 0ull, arg5, 0ull);
    wide1 = load<U64>(frame, 280) << (1ull & 63);
    arg5 = wide1 | (load<U64>(frame, 272) >> (63ull & 63));
    recordwriters587((frame + 256u), arg5, 0ull, arg3, 0ull);
    recordwriters587((frame + 240u), arg5, 0ull, (0ull - load<U64>(frame, 264)), 0ull);
    wide1 = load<U64>(frame, 248) << (1ull & 63);
    arg5 = wide1 | (load<U64>(frame, 240) >> (63ull & 63));
    recordwriters587((frame + 224u), arg5, 0ull, arg3, 0ull);
    recordwriters587((frame + 208u), arg5, 0ull, (0ull - load<U64>(frame, 232)), 0ull);
    wide1 = load<U64>(frame, 216) << (1ull & 63);
    arg5 = wide1 | (load<U64>(frame, 208) >> (63ull & 63));
    recordwriters587((frame + 192u), arg5, 0ull, arg3, 0ull);
    recordwriters587((frame + 176u), arg5, 0ull, (0ull - load<U64>(frame, 200)), 0ull);
    wide1 = arg3;
    wide3 = load<U64>(frame, 184) << (1ull & 63);
    arg3 = (wide3 | (load<U64>(frame, 176) >> (63ull & 63))) - 1ull;
    recordwriters587((frame + 160u), wide1, 0ull, arg3, 0ull);
    recordwriters587((frame + 144u), (arg4 << (15ull & 63)), 0ull, arg3, 0ull);
    wide4 = load<U64>(frame, 168);
    value15 = load<U64>(frame, 160);
    arg5 = value15 + load<U64>(frame, 152);
    wide3 = 0ull - U64(U64(wide4 + U64(U64(U32(arg5 < value15)))) + U64(U64(U32(arg5 > 1ull))));
    recordwriters587((frame + 112u), arg3, 0ull, wide3, 0ull);
    recordwriters587((frame + 128u), (1ull - arg5), 0ull, arg3, 0ull);
    value6 = value6 + (value9 - value8);
    value16 = load<U64>(frame, 112);
    value20 = value16 << (1ull & 63);
    value14 = load<U64>(frame, 136);
    value11 = value20 + ((value14 << (1ull & 63)) | (load<U64>(frame, 128) >> (63ull & 63)));
    value21 = value11 - 13927ull;
    arg3 = value21 >> (32ull & 63);
    value22 = value12 | 281474976710656ull;
    value12 = (value22 << (1ull & 63)) | (arg2 >> (63ull & 63));
    arg5 = value12 >> (32ull & 63);
    value17 = arg3 * arg5;
    value15 = arg2 << (1ull & 63);
    value10 = value15 >> (32ull & 63);
    wide2 = U64(U32(value11 > value21));
    wide3 = U64(U32(value11 < value20));
    wide2 = wide2 + (wide3 + (((load<U64>(frame, 120) << (1ull & 63)) | (value16 >> (63ull & 63))) + (value14 >> (63ull & 63))));
    value16 = wide2 - 1ull;
    value11 = value16 >> (32ull & 63);
    value14 = value17 + (value10 * value11);
    wide0 = value14;
    wide1 = value14;
    value16 = value16 & 4294967295ull;
    value20 = value12 & 4294967295ull;
    value14 = value14 + (value16 * value20);
    wide0 = U64(U64(U64(U32(wide0 < value17))) + U64(U64(U32(wide1 > value14)))) + (arg5 * value11);
    value19 = arg5 * value16;
    value17 = value19 + (value11 * value20);
    wide0 = wide0 + U64(U64(U64(U64(U32(value17 < value19))) << (32ull & 63)) | (value17 >> (32ull & 63)));
    wide1 = value14;
    value14 = value14 + (value17 << (32ull & 63));
    wide0 = wide0 + U64(U64(U32(wide1 > value14)));
    wide1 = value14;
    value21 = value21 & 4294967295ull;
    value19 = value21 * value20;
    value17 = value19 + (arg3 * value10);
    wide3 = U64(U32(value17 < value19));
    wide4 = value17;
    value19 = value15 & 4294967294ull;
    value17 = value17 + (value16 * value19);
    value14 = value14 + U64(wide3 + U64(U64(U32(wide4 > value17))));
    value23 = arg5 * value21;
    arg5 = value23 + (value11 * value19);
    value11 = arg5 + (arg3 * value20);
    value16 = value11 + (value10 * value16);
    wide3 = U64(U64(U64(U32(value11 > value16))) + U64(U64(U64(U32(arg5 < value23))) + U64(U64(U32(arg5 > value11))))) << (32ull & 63);
    arg5 = value14 + ((value16 >> (32ull & 63)) | wide3);
    arg3 = arg3 * value19;
    value10 = arg3 + (value10 * value21);
    arg3 = value17 + U64((value10 >> (32ull & 63)) | U64(U64(U64(U32(arg3 > value10))) << (32ull & 63)));
    arg3 = arg5 + U64(U64(U64(U32(arg3 < value17))) + U64(U64(U32((arg3 + (value16 << (32ull & 63))) < arg3))));
    arg5 = U64(U64(wide0 + U64(U64(U32(wide1 > value14)))) + U64(U64(U32(arg5 < value14)))) + U64(U64(U32(arg3 < arg5)));
    if (arg5 <= 562949953421311ull) {
        recordwriters587((frame + 80u), arg3, arg5, arg4, value18);
        wide0 = (arg2 << (49ull & 63)) - load<U64>(frame, 88);
        arg2 = load<U64>(frame, 80);
        value11 = U64(wide0 - U64(U64(U32(arg2 != 0ull))));
        value10 = 0ull - arg2;
        word0 = value6 + 16382u;
        goto done13;
    }
    arg3 = (arg5 << (63ull & 63)) | (arg3 >> (1ull & 63));
    arg5 = arg5 >> (1ull & 63);
    recordwriters587((frame + 96u), arg3, arg5, arg4, value18);
    wide0 = (arg2 << (48ull & 63)) - load<U64>(frame, 104);
    value12 = load<U64>(frame, 96);
    value11 = U64(wide0 - U64(U64(U32(value12 != 0ull))));
    value10 = 0ull - value12;
    value15 = arg2;
    value12 = value22;
    word0 = value6 + 16383u;
done13:;
    value6 = word0;
    if (S32(word0) >= 32767) {
        value13 = value13 | 9223090561878065152ull;
        arg2 = 0ull;
        goto done2;
    }
    if (S32(value6) > 0) {
        value11 = (value11 << (1ull & 63)) | (value10 >> (63ull & 63));
        value12 = (arg5 & 281474976710655ull) | (U64(value6) << (48ull & 63));
        wide0 = value10 << (1ull & 63);
        goto done16;
    }
    if (S32(value6) <= (-113)) {
        arg2 = 0ull;
        goto done2;
    }
    recordwriters907((frame + 64u), arg3, arg5, (1u - value6));
    recordwriters613((frame + 48u), value15, value12, (value6 + 112u));
    arg3 = load<U64>(frame, 64);
    value12 = load<U64>(frame, 72);
    recordwriters587((frame + 32u), arg4, value18, arg3, value12);
    wide0 = load<U64>(frame, 56);
    wide1 = load<U64>(frame, 40) << (1ull & 63);
    arg2 = load<U64>(frame, 32);
    wide0 = wide0 - (wide1 | (arg2 >> (63ull & 63)));
    arg5 = load<U64>(frame, 48);
    arg2 = arg2 << (1ull & 63);
    value11 = U64(wide0 - U64(U64(U32(arg5 < arg2))));
    wide0 = arg5 - arg2;
done16:;
    arg5 = wide0;
    recordwriters587((frame + 16u), arg4, value18, 3ull, 0ull);
    recordwriters587(frame, arg4, value18, 5ull, 0ull);
    wide1 = arg3;
    wide3 = arg4;
    arg2 = arg3 & 1ull;
    arg4 = arg2 + arg5;
    arg2 = value11 + U64(U64(U32(arg2 > arg4)));
    arg3 = arg3 + U64(U64(U32(U32(arg2 == value18) ? U32(wide3 < arg4) : U32(arg2 > value18))));
    arg5 = value12 + U64(U64(U32(wide1 > arg3)));
    wide0 = arg5;
    wide1 = arg3;
    word3 = arg5 < 9223090561878065152ull;
    word4 = arg4 > load<U64>(frame, 16);
    arg5 = load<U64>(frame, 24);
    arg3 = arg3 + U64(U64(U32(word3 & U32(U32(arg2 == arg5) ? word4 : U32(arg2 > arg5)))));
    arg5 = wide0 + U64(U64(U32(wide1 > arg3)));
    word3 = arg4 > load<U64>(frame, 0);
    arg4 = load<U64>(frame, 8);
    arg2 = arg3 + U64(U64(U32(U32(arg5 < 9223090561878065152ull) & U32(U32(arg2 == arg4) ? word3 : U32(arg2 > arg4)))));
    value13 = U64(U64(arg5 + U64(U64(U32(arg2 < arg3)))) | value13);
done2:;
    store<U64>(arg1, 0, arg2);
    store<U64>(arg1, 8, value13);
    clientmem::popframe(frame, 336);
}

// 原函式 2499
U32 recordwriters2499(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, scratch11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1;
    U64 value14 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(4655492u, 0);
    value2 = load<U32>(4655504u, 0);
    value4 = value2 & (input >> 7);
    value14 = load<U64>((value3 + value4), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value1 = value1 + 8u;
            value4 = (value1 + value4) & value2;
            value14 = load<U64>((value3 + value4), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    value4 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value4) & value2;
    value1 = load<U32>(4655508u, 0);
    if (value1) goto done4;
    value1 = 0u;
    if (U32(load<U8>((value3 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(4655504u, 0);
    word0 = value2;
    if (!word0) {
        owners2498(1u);
        goto done5;
    }
    word0 = load<U32>(4655500u, 0);
    if (!(word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch7;
    value2 = 0u;
    scratch11 = stackptr - 16u;
    word0 = 4655508u;
    value6 = load<U32>(4655492u, 0);
    value5 = load<U32>(4655504u, 0);
    value8 = value6 + value5;
    value12 = value8 + 1u;
    if (value12 != value6) {
        value1 = value6;
        value4 = value5 - 7u;
        value3 = ((value4 >> 3) + 1u) & 3u;
        if (value3) {
            do {
                value14 = load<U64>(value1, 0) & 9259542123273814144ull;
                store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value1 = value1 + 8u;
                ++value2;
                word1 = value2;
            } while (word1 != value3);
        }
        if (value4 <= 23u) goto done10;
        do {
            value14 = load<U64>(value1, 0) & 9259542123273814144ull;
            store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 8) & 9259542123273814144ull;
            store<U64>(value1, 8, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 16) & 9259542123273814144ull;
            store<U64>(value1, 16, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 24) & 9259542123273814144ull;
            store<U64>(value1, 24, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value1 = value1 + 32u;
            word1 = value1;
        } while (word1 != value12);
    }
    value14 = load<U64>(value6, 0);
    store<U8>(value8, 0, 255u);
    store<U64>(value8, 1, value14);
    if (!value5) {
        word1 = 0u;
        goto done8;
    done10:;
        value14 = load<U64>(value6, 0);
        store<U8>(value8, 0, 255u);
        store<U64>(value8, 1, value14);
    }
    value13 = value5 & 7u;
    value8 = load<U32>(4655496u, 0);
repeat15:;
    value12 = value6 + value7;
    if (U32(load<U8>(value12, 0)) != 254u) goto done16;
    value9 = value8 + (value7 << 4);
    value14 = load<U64>(value9, 0);
    value1 = U32(value14);
    value2 = U32((value14 >> (32ull & 63)));
    word1 = value2;
    if (word1 < 4u) {
        value3 = value2;
        value4 = value3;
        word1 = value4;
        goto done17;
    }
    value4 = value2 - 4u;
    if (value4 & 4u) {
        value3 = value2;
        goto done19;
    }
    value3 = load<U32>(value1, 0) * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u);
    value1 = value1 + 4u;
    value2 = value4;
done19:;
    if (value4 < 4u) goto done17;
    do {
        value4 = load<U32>(value1, 4) * 1540483477u;
        word1 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value1, 0) * 1540483477u;
        value3 = word1 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value1 = value1 + 8u;
        value2 = value2 - 8u;
        value4 = value2;
        word1 = value4;
    } while (value2 > 3u);
done17:;
    switch ((value4 - 1u)) {
        case 0: goto done23;
        case 1: goto done24;
        case 2: goto done25;
        default: goto done22;
    }
done25:;
    value3 = (U32(load<U8>(value1, 2)) << 16) ^ value3;
done24:;
    value3 = (U32(load<U8>(value1, 1)) << 8) ^ value3;
done23:;
    value3 = (value3 ^ U32(load<U8>(value1, 0))) * 1540483477u;
done22:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value14 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value4 = U32(((value14 >> (32ull & 63)) ^ value14));
    value3 = (value4 >> 7) & value5;
    value1 = value3;
    word1 = value1;
    value14 = load<U64>((value3 + value6), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        value2 = 0u;
        value1 = value3;
        do {
            value2 = value2 + 8u;
            value1 = (value2 + value1) & value5;
            value14 = load<U64>((value6 + value1), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value14;
        } while (!wide1);
    }
    value1 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value1) & value5;
    if ((((value1 - value3) ^ (value7 - value3)) & value5) <= 7u) {
        value2 = value4 & 127u;
        store<U8>(value12, 0, value2);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, value2);
        goto done16;
    }
    value2 = value1 + value6;
    value3 = U32(load<U8>(value2, 0));
    word1 = value2;
    value2 = value4 & 127u;
    store<U8>(word1, 0, value2);
    store<U8>((((value5 & (value1 - 8u)) + value13) + value6), 1u, value2);
    if (value3 == 128u) {
        value2 = value8 + (value1 << 4);
        store<U64>(value2, 0, load<U64>(value9, 0));
        store<U64>(value2, 8, load<U64>(value9, 8));
        store<U8>(value12, 0, 128u);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, 128u);
        goto done16;
    }
    store<U64>(scratch11, 8, load<U64>(value9, 8));
    store<U64>(scratch11, 0, load<U64>(value9, 0));
    value2 = value8 + (value1 << 4);
    store<U64>(value9, 8, load<U64>(value2, 8));
    store<U64>(value9, 0, load<U64>(value2, 0));
    store<U64>(value2, 8, load<U64>(scratch11, 8));
    store<U64>(value2, 0, load<U64>(scratch11, 0));
    --value7;
done16:;
    ++value7;
    word1 = value7;
    if (word1 != value5) goto repeat15;
    word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
done8:;
    store<U32>(word0, 0, (word1 - load<U32>(4655500u, 0)));
    goto done5;
branch7:;
    owners2498(((value2 << 1) | 1u));
done5:;
    value4 = 0u;
    value2 = load<U32>(4655492u, 0);
    value3 = load<U32>(4655504u, 0);
    input = value3 & (input >> 7);
    value14 = load<U64>((value2 + input), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value4 = value4 + 8u;
            input = (value4 + input) & value3;
            value14 = load<U64>((value2 + input), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    store<U32>(frame, 12, value4);
    store<U32>(frame, 8, (((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + input) & value3));
    value4 = load<U32>(frame, 8);
    value1 = load<U32>(4655508u, 0);
    value3 = load<U32>(4655492u, 0);
done4:;
    store<U32>(4655500u, 0, (load<U32>(4655500u, 0) + 1u));
    store<U32>(4655508u, 0, U32(value1 - U32(U32(load<U8>((value3 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 2503
void recordwriters2503(U32 arg1, U32 arg2, U32 arg3) {
    store<U8>(arg1, 4, 1u);
    store<U32>(arg1, 0, 1092616192u);
}

// 原函式 2509
U32 recordwriters2509(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0;
    value3 = load<U32>(input, 4);
    if (!load<U8>(input, 12)) {
        value1 = load<U32>(input, 0);
        if (value1 == value3) goto done2;
        if (load<U32>(input, 8) == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value2 = U32(load<U8>(value1, 0));
        value5 = value1 + 1u;
        store<U32>(input, 0, value5);
        store<U32>(input, 8, value2);
        value6 = value2 - 48u;
        if (value6 < 10u) goto done6;
        if ((value2 - 65u) >= 6u) {
            if ((value2 - 97u) > 5u) goto done3;
            value6 = value2 - 87u;
            goto done6;
        }
        value6 = value2 - 55u;
    done6:;
        if (value3 == value5) goto done2;
        if (value2 == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value2 = U32(load<U8>(value1, 1));
        value4 = value1 + 2u;
        store<U32>(input, 0, value4);
        store<U32>(input, 8, value2);
        value5 = value2 - 48u;
        if (value5 < 10u) goto done9;
        if ((value2 - 65u) >= 6u) {
            if ((value2 - 97u) > 5u) goto done3;
            value5 = value2 - 87u;
            goto done9;
        }
        value5 = value2 - 55u;
    done9:;
        if (value3 == value4) goto done2;
        if (value2 == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value2 = U32(load<U8>(value1, 2));
        value7 = value1 + 3u;
        store<U32>(input, 0, value7);
        store<U32>(input, 8, value2);
        value4 = value2 - 48u;
        if (value4 < 10u) goto done12;
        if ((value2 - 65u) >= 6u) {
            if ((value2 - 97u) > 5u) goto done3;
            value4 = value2 - 87u;
            goto done12;
        }
        value4 = value2 - 55u;
    done12:;
        if (value3 == value7) goto done2;
        if (value2 == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value3 = U32(load<U8>(value1, 3));
        store<U32>(input, 0, (value1 + 4u));
        store<U32>(input, 8, value3);
        value1 = value3 - 48u;
        if (value1 < 10u) goto done15;
        if ((value3 - 65u) >= 6u) {
            if ((value3 - 97u) > 5u) goto done3;
            value1 = value3 - 87u;
            goto done15;
        }
        value1 = value3 - 55u;
    done15:;
        return (value1 + ((value4 + ((value5 + (value6 << 4)) << 4)) << 4));
    }
    store<U8>(input, 12, 0u);
    value2 = 4294967295u;
    value1 = load<U32>(input, 8);
    if (value1 != 4294967295u) {
        value6 = value1 - 48u;
        if (value6 < 10u) goto done18;
        if ((value1 - 65u) <= 5u) {
            value6 = value1 - 55u;
            goto done18;
        }
        if ((value1 - 97u) > 5u) goto done3;
        value6 = value1 - 87u;
    done18:;
        value2 = load<U32>(input, 0);
        if (value2 == value3) goto done2;
        value1 = U32(load<U8>(value2, 0));
        value4 = value2 + 1u;
        store<U32>(input, 0, value4);
        store<U32>(input, 8, value1);
        value5 = value1 - 48u;
        if (value5 < 10u) goto done20;
        if ((value1 - 65u) >= 6u) {
            if ((value1 - 97u) > 5u) goto done3;
            value5 = value1 - 87u;
            goto done20;
        }
        value5 = value1 - 55u;
    done20:;
        if (value3 == value4) goto done2;
        if (value1 == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value1 = U32(load<U8>(value2, 1));
        value7 = value2 + 2u;
        store<U32>(input, 0, value7);
        store<U32>(input, 8, value1);
        value4 = value1 - 48u;
        if (value4 < 10u) goto done23;
        if ((value1 - 65u) >= 6u) {
            if ((value1 - 97u) > 5u) goto done3;
            value4 = value1 - 87u;
            goto done23;
        }
        value4 = value1 - 55u;
    done23:;
        if (value3 == value7) goto done2;
        if (value1 == 10u) {
            store<U32>(input, 16, (load<U32>(input, 16) + 1u));
        }
        value3 = U32(load<U8>(value2, 2));
        store<U32>(input, 0, (value2 + 3u));
        store<U32>(input, 8, value3);
        value1 = value3 - 48u;
        if (value1 < 10u) goto done26;
        if ((value3 - 65u) >= 6u) {
            if ((value3 - 97u) > 5u) goto done3;
            value1 = value3 - 87u;
            goto done26;
        }
        value1 = value3 - 55u;
    done26:;
        word0 = value1 + ((value4 + ((value5 + (value6 << 4)) << 4)) << 4);
        goto done17;
    }
    word0 = 4294967295u;
done17:;
    return word0;
done3:;
    store<U8>(input, 12, 1u);
    return 4294967295u;
done2:;
    store<U32>(input, 8, 4294967295u);
    return 4294967295u;
}

// 原函式 2510
U32 recordwriters2510(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
repeat3:;
    if (load<U8>(arg2, 12)) {
        store<U8>(arg2, 12, 0u);
        value2 = load<U32>(arg2, 8);
        goto done4;
    }
    value3 = load<U32>(arg2, 0);
    word0 = value3;
    if (word0 == load<U32>(arg2, 4)) {
        goto done2;
    }
    if (load<U32>(arg2, 8) == 10u) {
        store<U32>(arg2, 16, (load<U32>(arg2, 16) + 1u));
    }
    value2 = U32(load<U8>(value3, 0));
    store<U32>(arg2, 0, (value3 + 1u));
    store<U32>(arg2, 8, value2);
done4:;
    if (S32(value2) <= 31) {
        if (value2 == 4294967295u) goto done8;
        store<U8>(arg2, 12, 1u);
        return 0u;
    }
    if (value2 != 92u) {
        if (value2 != 34u) goto done10;
        return 1u;
    }
    value3 = load<U32>(arg2, 0);
    word0 = value3;
    if (word0 == load<U32>(arg2, 4)) {
        goto done2;
    }
    value2 = U32(load<U8>(value3, 0));
    store<U32>(arg2, 0, (value3 + 1u));
    store<U32>(arg2, 8, value2);
    switch ((value2 - 34u)) {
        case 0: goto done10;
        case 1: goto done8;
        case 2: goto done8;
        case 3: goto done8;
        case 4: goto done8;
        case 5: goto done8;
        case 6: goto done8;
        case 7: goto done8;
        case 8: goto done8;
        case 9: goto done8;
        case 10: goto done8;
        case 11: goto done8;
        case 12: goto done8;
        case 13: goto done10;
        case 14: goto done8;
        case 15: goto done8;
        case 16: goto done8;
        case 17: goto done8;
        case 18: goto done8;
        case 19: goto done8;
        case 20: goto done8;
        case 21: goto done8;
        case 22: goto done8;
        case 23: goto done8;
        case 24: goto done8;
        case 25: goto done8;
        case 26: goto done8;
        case 27: goto done8;
        case 28: goto done8;
        case 29: goto done8;
        case 30: goto done8;
        case 31: goto done8;
        case 32: goto done8;
        case 33: goto done8;
        case 34: goto done8;
        case 35: goto done8;
        case 36: goto done8;
        case 37: goto done8;
        case 38: goto done8;
        case 39: goto done8;
        case 40: goto done8;
        case 41: goto done8;
        case 42: goto done8;
        case 43: goto done8;
        case 44: goto done8;
        case 45: goto done8;
        case 46: goto done8;
        case 47: goto done8;
        case 48: goto done8;
        case 49: goto done8;
        case 50: goto done8;
        case 51: goto done8;
        case 52: goto done8;
        case 53: goto done8;
        case 54: goto done8;
        case 55: goto done8;
        case 56: goto done8;
        case 57: goto done8;
        case 58: goto done10;
        case 59: goto done8;
        case 60: goto done8;
        case 61: goto done8;
        case 62: goto done8;
        case 63: goto done8;
        case 64: goto done18;
        case 65: goto done8;
        case 66: goto done8;
        case 67: goto done8;
        case 68: goto done17;
        case 69: goto done8;
        case 70: goto done8;
        case 71: goto done8;
        case 72: goto done8;
        case 73: goto done8;
        case 74: goto done8;
        case 75: goto done8;
        case 76: goto done16;
        case 77: goto done8;
        case 78: goto done8;
        case 79: goto done8;
        case 80: goto done15;
        case 81: goto done8;
        case 82: goto done14;
        case 83: goto done13;
        default: goto done8;
    }
done18:;
    value2 = 8u;
    goto done10;
done17:;
    value2 = 12u;
    goto done10;
done16:;
    value2 = 10u;
    goto done10;
done15:;
    value2 = 13u;
    goto done10;
done14:;
    value2 = 9u;
    goto done10;
done13:;
    value2 = recordwriters2509(arg2);
    word0 = value2;
    if (word0 == 4294967295u) goto done8;
    word0 = arg1;
    word1 = arg1;
    if ((value2 & 4294965248u) == 55296u) {
        if (value2 > 56319u) goto done8;
        if (load<U8>(arg2, 12)) {
            store<U8>(arg2, 12, 0u);
            value3 = load<U32>(arg2, 8);
            goto done23;
        }
        value4 = load<U32>(arg2, 0);
        word2 = value4;
        if (word2 == load<U32>(arg2, 4)) {
            goto done2;
        }
        if (load<U32>(arg2, 8) == 10u) {
            store<U32>(arg2, 16, (load<U32>(arg2, 16) + 1u));
        }
        value3 = U32(load<U8>(value4, 0));
        store<U32>(arg2, 0, (value4 + 1u));
        store<U32>(arg2, 8, value3);
    done23:;
        if (value3 != 92u) {
            if (value3 == 4294967295u) goto done8;
            goto done28;
        }
        value3 = load<U32>(arg2, 0);
        word2 = value3;
        if (word2 == load<U32>(arg2, 4)) {
            store<U32>(arg2, 8, 4294967295u);
            goto done8;
        }
        value4 = U32(load<U8>(value3, 0));
        store<U32>(arg2, 0, (value3 + 1u));
        store<U32>(arg2, 8, value4);
        if (!(value4 == 117u)) {
        done28:;
            store<U8>(arg2, 12, 1u);
            return 0u;
        }
        value3 = recordwriters2509(arg2);
        word2 = value3;
        if ((word2 & 4294966272u) != 56320u) goto done8;
        value2 = ((value3 & 1023u) | (value2 << 10)) - 56557568u;
        goto done21;
    }
    if (S32(value2) <= 127) goto done10;
    word2 = (value2 >> 6) | 4294967232u;
    word3 = value2 <= 2047u;
    if (word3) { word1 = word2; goto done19; }
    if (value2 > 65535u) goto done21;
    word2 = (value2 >> 12) | 4294967264u;
    goto done20;
done21:;
    appendtextbyte(arg1, ((value2 >> 18) | 4294967280u));
    word2 = ((value2 >> 12) & 63u) | 4294967168u;
done20:;
    appendtextbyte(word1, word2);
    word1 = ((value2 >> 6) & 63u) | 4294967168u;
done19:;
    appendtextbyte(word0, word1);
    value2 = (value2 & 63u) | 4294967168u;
done10:;
    appendtextbyte(arg1, U32(S32((value2 << 24)) >> (24 & 31)));
    goto repeat3;
done8:;
    return 0u;
done2:;
    store<U32>(arg2, 8, 4294967295u);
    return 0u;
}

// 原函式 2518
U32 recordwriters2518(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, scratch11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1;
    U64 value14 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(5582776u, 0);
    value2 = load<U32>(5582788u, 0);
    value4 = value2 & (input >> 7);
    value14 = load<U64>((value3 + value4), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value1 = value1 + 8u;
            value4 = (value1 + value4) & value2;
            value14 = load<U64>((value3 + value4), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    value4 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value4) & value2;
    value1 = load<U32>(5582792u, 0);
    if (value1) goto done4;
    value1 = 0u;
    if (U32(load<U8>((value3 + value4), 0u)) == 254u) goto done4;
    value2 = load<U32>(5582788u, 0);
    word0 = value2;
    if (!word0) {
        owners1598(1u);
        goto done5;
    }
    word0 = load<U32>(5582784u, 0);
    if (!(word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1)))) goto branch7;
    value2 = 0u;
    scratch11 = stackptr - 16u;
    word0 = 5582792u;
    value6 = load<U32>(5582776u, 0);
    value5 = load<U32>(5582788u, 0);
    value8 = value6 + value5;
    value12 = value8 + 1u;
    if (value12 != value6) {
        value1 = value6;
        value4 = value5 - 7u;
        value3 = ((value4 >> 3) + 1u) & 3u;
        if (value3) {
            do {
                value14 = load<U64>(value1, 0) & 9259542123273814144ull;
                store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value1 = value1 + 8u;
                ++value2;
                word1 = value2;
            } while (word1 != value3);
        }
        if (value4 <= 23u) goto done10;
        do {
            value14 = load<U64>(value1, 0) & 9259542123273814144ull;
            store<U64>(value1, 0, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 8) & 9259542123273814144ull;
            store<U64>(value1, 8, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 16) & 9259542123273814144ull;
            store<U64>(value1, 16, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value14 = load<U64>(value1, 24) & 9259542123273814144ull;
            store<U64>(value1, 24, (((value14 >> (7ull & 63)) + (value14 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value1 = value1 + 32u;
            word1 = value1;
        } while (word1 != value12);
    }
    value14 = load<U64>(value6, 0);
    store<U8>(value8, 0, 255u);
    store<U64>(value8, 1, value14);
    if (!value5) {
        word1 = 0u;
        goto done8;
    done10:;
        value14 = load<U64>(value6, 0);
        store<U8>(value8, 0, 255u);
        store<U64>(value8, 1, value14);
    }
    value13 = value5 & 7u;
    value8 = load<U32>(5582780u, 0);
repeat15:;
    value12 = value6 + value7;
    if (U32(load<U8>(value12, 0)) != 254u) goto done16;
    value9 = value8 + (value7 * 12u);
    value14 = load<U64>(value9, 0);
    value1 = U32(value14);
    value2 = U32((value14 >> (32ull & 63)));
    word1 = value2;
    if (word1 < 4u) {
        value3 = value2;
        value4 = value3;
        word1 = value4;
        goto done17;
    }
    value4 = value2 - 4u;
    if (value4 & 4u) {
        value3 = value2;
        goto done19;
    }
    value3 = load<U32>(value1, 0) * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value2 * 1540483477u);
    value1 = value1 + 4u;
    value2 = value4;
done19:;
    if (value4 < 4u) goto done17;
    do {
        value4 = load<U32>(value1, 4) * 1540483477u;
        word1 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value1, 0) * 1540483477u;
        value3 = word1 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value1 = value1 + 8u;
        value2 = value2 - 8u;
        value4 = value2;
        word1 = value4;
    } while (value2 > 3u);
done17:;
    switch ((value4 - 1u)) {
        case 0: goto done23;
        case 1: goto done24;
        case 2: goto done25;
        default: goto done22;
    }
done25:;
    value3 = (U32(load<U8>(value1, 2)) << 16) ^ value3;
done24:;
    value3 = (U32(load<U8>(value1, 1)) << 8) ^ value3;
done23:;
    value3 = (value3 ^ U32(load<U8>(value1, 0))) * 1540483477u;
done22:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value14 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value4 = U32(((value14 >> (32ull & 63)) ^ value14));
    value3 = (value4 >> 7) & value5;
    value1 = value3;
    word1 = value1;
    value14 = load<U64>((value3 + value6), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        value2 = 0u;
        value1 = value3;
        do {
            value2 = value2 + 8u;
            value1 = (value2 + value1) & value5;
            value14 = load<U64>((value6 + value1), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value14;
        } while (!wide1);
    }
    value1 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + value1) & value5;
    if ((((value1 - value3) ^ (value7 - value3)) & value5) <= 7u) {
        value2 = value4 & 127u;
        store<U8>(value12, 0, value2);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, value2);
        goto done16;
    }
    value2 = value1 + value6;
    value3 = U32(load<U8>(value2, 0));
    word1 = value2;
    value2 = value4 & 127u;
    store<U8>(word1, 0, value2);
    store<U8>((((value5 & (value1 - 8u)) + value13) + value6), 1u, value2);
    if (value3 == 128u) {
        value2 = value8 + (value1 * 12u);
        store<U64>(value2, 0, load<U64>(value9, 0));
        store<U32>(value2, 8, load<U32>(value9, 8));
        store<U8>(value12, 0, 128u);
        store<U8>((((value5 & (value7 - 8u)) + value13) + value6), 1u, 128u);
        goto done16;
    }
    store<U32>(scratch11, 8, load<U32>(value9, 8));
    store<U64>(scratch11, 0, load<U64>(value9, 0));
    value2 = value8 + (value1 * 12u);
    store<U32>(value9, 8, load<U32>(value2, 8));
    store<U64>(value9, 0, load<U64>(value2, 0));
    store<U32>(value2, 8, load<U32>(scratch11, 8));
    store<U64>(value2, 0, load<U64>(scratch11, 0));
    --value7;
done16:;
    ++value7;
    word1 = value7;
    if (word1 != value5) goto repeat15;
    word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
done8:;
    store<U32>(word0, 0, (word1 - load<U32>(5582784u, 0)));
    goto done5;
branch7:;
    owners1598(((value2 << 1) | 1u));
done5:;
    value4 = 0u;
    value2 = load<U32>(5582776u, 0);
    value3 = load<U32>(5582788u, 0);
    input = value3 & (input >> 7);
    value14 = load<U64>((value2 + input), 0u);
    value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value14) {
        do {
            value4 = value4 + 8u;
            input = (value4 + input) & value3;
            value14 = load<U64>((value2 + input), 0u);
            value14 = (value14 & ((value14 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value14;
        } while (!wide0);
    }
    store<U32>(frame, 12, value4);
    store<U32>(frame, 8, (((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + input) & value3));
    value4 = load<U32>(frame, 8);
    value1 = load<U32>(5582792u, 0);
    value3 = load<U32>(5582776u, 0);
done4:;
    store<U32>(5582784u, 0, (load<U32>(5582784u, 0) + 1u));
    store<U32>(5582792u, 0, U32(value1 - U32(U32(load<U8>((value3 + value4), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 2519
void recordwriters2519(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    F64 decimal3, decimal0;
    if (arg3 == 2u) {
        arg2 = arg2 - 16u;
        decimal3 = load<F64>(arg2, 8);
        arg3 = decimal3 > load<F64>(arg1, 8);
        value4 = arg3 ? arg2 : arg1;
        store<U64>(arg4, 0, load<U64>(value4, 0));
        store<U64>(arg4, 8, load<U64>(value4, 8));
        arg1 = arg3 ? arg1 : arg2;
        store<U64>(arg4, 16, load<U64>(arg1, 0));
        store<U64>(arg4, 24, load<U64>(arg1, 8));
        return;
    }
    if (S32(arg3) <= 8) {
        if (arg1 == arg2) goto done3;
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        store<U64>(arg4, 8, load<U64>(arg1, 8));
        arg3 = arg1 + 16u;
        if (arg3 == arg2) goto done3;
        value5 = arg4;
        do {
            value6 = arg1;
            arg1 = arg3;
            arg3 = value5;
            value5 = arg3 + 16u;
            value4 = value5;
            word0 = value4;
            decimal0 = load<F64>(value6, 24);
            if (!U32(decimal0 > load<F64>(arg3, 8))) goto done6;
            store<U64>(value5, 0, load<U64>(arg3, 0));
            store<U64>(value5, 8, load<U64>(arg3, 8));
            value4 = arg4;
            if (arg3 == arg4) goto done6;
            do {
                decimal0 = load<F64>(value6, 24);
                if (!U32(decimal0 > (load<F64>((arg3 - 8u), 0u)))) {
                    value4 = arg3;
                    goto done6;
                }
                value4 = arg3 - 16u;
                store<U64>(arg3, 0, load<U64>(value4, 0));
                store<U64>(arg3, 8, load<U64>(value4, 8));
                arg3 = value4;
                word0 = arg3;
            } while (word0 != arg4);
            value4 = arg4;
        done6:;
            store<U64>(value4, 0, load<U64>(arg1, 0));
            store<U64>(value4, 8, load<U64>(arg1, 8));
            arg3 = arg1 + 16u;
            word0 = arg3;
        } while (word0 != arg2);
        goto done3;
    }
    value5 = arg3 >> 1;
    value6 = value5 << 4;
    value4 = arg1 + value6;
    recordwriters996(arg1, value4, value5, arg4, value5);
    arg3 = arg3 - value5;
    recordwriters996(value4, arg2, arg3, (arg4 + value6), arg3);
    arg3 = value4;
    do {
        if (arg2 == arg3) {
            if (arg1 == value4) goto done3;
            do {
                store<U64>(arg4, 0, load<U64>(arg1, 0));
                store<U64>(arg4, 8, load<U64>(arg1, 8));
                arg4 = arg4 + 16u;
                arg1 = arg1 + 16u;
                word0 = arg1;
            } while (word0 != value4);
            goto done3;
        }
        decimal0 = load<F64>(arg3, 8);
        if (decimal0 > load<F64>(arg1, 8)) {
            store<U64>(arg4, 0, load<U64>(arg3, 0));
            store<U64>(arg4, 8, load<U64>(arg3, 8));
            arg3 = arg3 + 16u;
            goto done12;
        }
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        store<U64>(arg4, 8, load<U64>(arg1, 8));
        arg1 = arg1 + 16u;
    done12:;
        arg4 = arg4 + 16u;
    } while (arg1 != value4);
    if (arg2 == arg3) goto done3;
    do {
        store<U64>(arg4, 0, load<U64>(arg3, 0));
        store<U64>(arg4, 8, load<U64>(arg3, 8));
        arg4 = arg4 + 16u;
        arg3 = arg3 + 16u;
        word0 = arg3;
    } while (word0 != arg2);
done3:;
}

// 原函式 2529
void recordwriters2529(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U64 value9 = 0, value10 = 0, value11 = 0, wide0, wide1, wide2;
    frame = clientmem::pushframe(128);
    if (!values910(arg4, arg5, 0ull, 0ull)) goto done4;
    value9 = arg5 & 281474976710655ull;
    value6 = (U32((arg5 >> (48ull & 63)))) & 32767u;
    word0 = value6;
    if (word0 != 32767u) {
        word0 = 4u;
        if (value6) goto done6;
        word0 = U32(!(arg4 | value9)) ? 2u : 3u;
        goto done5;
    }
    word0 = !(arg4 | value9);
done6:;
done5:;
    value7 = word0;
    value8 = U32((arg3 >> (48ull & 63)));
    value6 = value8 & 32767u;
    word0 = value6;
    if (word0 == 32767u) goto done4;
    if (!value7) {
    done4:;
        recordwriters520((frame + 16u), arg2, arg3, arg4, arg5);
        arg2 = load<U64>(frame, 16);
        arg3 = load<U64>(frame, 24);
        recordwriters2492(frame, arg2, arg3, arg2, arg3);
        arg3 = load<U64>(frame, 8);
        arg5 = load<U64>(frame, 0);
        goto done2;
    }
    value10 = (arg3 & 281474976710655ull) | (U64(value6) << (48ull & 63));
    wide1 = value10;
    value7 = (U32((arg5 >> (48ull & 63)))) & 32767u;
    value9 = (arg5 & 281474976710655ull) | (U64(value7) << (48ull & 63));
    if (S32(values910(arg2, wide1, arg4, value9)) <= 0) {
        if (!(!values910(arg2, value10, arg4, value9))) {
            arg5 = arg2;
            goto done2;
        }
        recordwriters520((frame + 112u), arg2, arg3, 0ull, 0ull);
        arg3 = load<U64>(frame, 120);
        arg5 = load<U64>(frame, 112);
        goto done2;
    }
    if (value6) {
        wide0 = arg2;
        goto done10;
    }
    recordwriters520((frame + 96u), arg2, value10, 0ull, 4645181540655955968ull);
    value10 = load<U64>(frame, 104);
    value6 = (U32((value10 >> (48ull & 63)))) - 120u;
    wide0 = load<U64>(frame, 96);
done10:;
    arg5 = wide0;
    if (!value7) {
        recordwriters520((frame + 80u), arg4, value9, 0ull, 4645181540655955968ull);
        value9 = load<U64>(frame, 88);
        value7 = (U32((value9 >> (48ull & 63)))) - 120u;
        arg4 = load<U64>(frame, 80);
    }
    value9 = (value9 & 281474976710655ull) | 281474976710656ull;
    value10 = (value10 & 281474976710655ull) | 281474976710656ull;
    if (S32(value6) > S32(value7)) {
        do {
            value11 = (value10 - value9) - U64(U64(U32(arg4 > arg5)));
            if (S64(value11) >= S64(0ull)) {
                arg5 = arg5 - arg4;
                if (!(value11 | arg5)) {
                    recordwriters520((frame + 32u), arg2, arg3, 0ull, 0ull);
                    arg3 = load<U64>(frame, 40);
                    arg5 = load<U64>(frame, 32);
                    goto done2;
                }
                wide0 = (value11 << (1ull & 63)) | (arg5 >> (63ull & 63));
                goto done14;
            }
            wide0 = (value10 << (1ull & 63)) | (arg5 >> (63ull & 63));
        done14:;
            value10 = wide0;
            arg5 = arg5 << (1ull & 63);
            --value6;
            word0 = value6;
        } while (S32(word0) > S32(value7));
        value6 = value7;
    }
    value9 = (value10 - value9) - U64(U64(U32(arg4 > arg5)));
    if (S64(value9) < S64(0ull)) {
        value9 = value10;
        goto done17;
    }
    arg5 = arg5 - arg4;
    if ((value9 | arg5) != 0ull) goto done17;
    recordwriters520((frame + 48u), arg2, arg3, 0ull, 0ull);
    arg3 = load<U64>(frame, 56);
    arg5 = load<U64>(frame, 48);
    goto done2;
done17:;
    if (value9 <= 281474976710655ull) {
        do {
            arg2 = arg5 >> (63ull & 63);
            --value6;
            arg5 = arg5 << (1ull & 63);
            value9 = arg2 | (value9 << (1ull & 63));
            wide0 = value9;
        } while (wide0 < 281474976710656ull);
    }
    value7 = value8 & 32768u;
    if (S32(value6) <= 0) {
        wide2 = (value9 & 281474976710655ull) | ((U64(((value6 + 120u) | value7))) << (48ull & 63));
        recordwriters520((frame + 64u), arg5, wide2, 0ull, 4577627546245398528ull);
        arg3 = load<U64>(frame, 72);
        arg5 = load<U64>(frame, 64);
        goto done2;
    }
    arg3 = (value9 & 281474976710655ull) | ((U64((value6 | value7))) << (48ull & 63));
done2:;
    store<U64>(arg1, 0, arg5);
    store<U64>(arg1, 8, arg3);
    clientmem::popframe(frame, 128);
}

// 原函式 2536
void recordwriters2536(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value3 = load<U32>(arg1, 8);
        value2 = value3 + 1u;
        value4 = value3 + 2u;
        if (value4 > value6) goto done2;
        store<U32>(arg1, 8, value4);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done2;
        }
        if (value4 != value6) goto done3;
        value2 = value4;
        goto done2;
    }
    value2 = load<U32>(arg1, 8);
    value4 = value2 + 1u;
    if (value4 > value6) goto done2;
    store<U32>(arg1, 8, value4);
    value3 = load<S8>((value2 + value7), 0u);
    value5 = value3 & 127u;
    if (S32(value3) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value4;
        goto done8;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done8:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done10;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done10:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done14;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done14:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    value5 = (U32(load<U8>((value3 + value7), 0u)) << 28) | value5;
    goto done2;
done3:;
    value2 = value3 + 3u;
    if (value6 < value2) {
        value2 = value4;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value8 = U32(load<U8>((value4 + value7), 0u));
done19:;
    value5 = ((value8 & 127u) << 7) | value5;
    if (S32(S8(value8)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done21;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done25;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done25:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u)) << 28;
done29:;
    value5 = value4 | value5;
done2:;
    word0 = arg1;
    arg1 = value6 - value2;
    value3 = U32(arg1 < value5) ? arg1 : value5;
    store<U32>(word0, 8, (value3 + value2));
    if (!value3) goto done31;
    value4 = value2 + value7;
    if (!(U32(load<U8>(value4, 0)) & 1u)) goto done31;
    store<U8>(arg2, 4, 1u);
    arg1 = 0u;
    store<U32>(arg2, 0, 0u);
    if (value3 < 2u) goto done32;
    value2 = load<S8>(value4, 1);
    arg1 = value2 & 127u;
    if (S32(value2) >= 0) goto done32;
    if (value3 == 2u) goto done32;
    value2 = load<S8>(value4, 2);
    arg1 = ((value2 & 127u) << 7) | arg1;
    if (S32(value2) >= 0) goto done32;
    if (value3 == 3u) goto done32;
    value2 = load<S8>(value4, 3);
    arg1 = ((value2 & 127u) << 14) | arg1;
    if (S32(value2) >= 0) goto done32;
    if (value3 == 4u) goto done32;
    value2 = load<S8>(value4, 4);
    arg1 = ((value2 & 127u) << 21) | arg1;
    if (S32(value2) >= 0) goto done32;
    if (value3 == 5u) goto done32;
    arg1 = (U32(load<U8>(value4, 5)) << 28) | arg1;
done32:;
    store<U32>(arg2, 0, arg1);
    return;
done31:;
    if (load<U8>(arg2, 4)) {
        store<U8>(arg2, 4, 0u);
    }
}

// 原函式 2537
void recordwriters2537(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0;
    frame = clientmem::pushframe(16);
    value3 = frame + 8u;
    recordwriters479(value3, arg1);
    store<U16>(arg2, 0, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 2, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 4, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 6, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 8, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 10, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 12, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 14, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 16, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 18, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 20, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 22, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 24, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 26, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 28, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 30, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 32, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 34, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 36, U32(load<U16>(frame, 8)));
    recordwriters479(value3, arg1);
    store<U16>(arg2, 38, U32(load<U16>(frame, 8)));
    clientmem::popframe(frame, 16);
}

// 原函式 2538
void recordwriters2538(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U64 value4 = 0, value5 = 0, value6 = 0, wide0, wide1, wide2;
    U32 value7 = 0, value8 = 0, word0;
    value7 = sdiv<S32>(arg2, 16u);
    value6 = U64(arg3);
    if (S32(arg2) <= 15) {
        value5 = value6;
        goto done2;
    }
    arg3 = 0u;
    value5 = value6;
    do {
        wide0 = value6;
        value8 = arg1 + (arg3 << 4);
        value6 = load<U64>(value8, 0);
        wide1 = (((value6 * 9782798678568883157ull) >> (33ull & 63)) | (value6 * 9845196347555184640ull)) * 5545529020109919103ull;
        value6 = ((U64(__builtin_rotateleft64((wide0 ^ wide1), 27ull)) + value5) * 5ull) + 1390208809ull;
        wide1 = value5;
        value5 = load<U64>(value8, 8);
        wide2 = (((value5 * 5545529020109919103ull) >> (31ull & 63)) | (value5 * 5659660229084708864ull)) * 9782798678568883157ull;
        value5 = ((value6 + U64(__builtin_rotateleft64((wide1 ^ wide2), 31ull))) * 5ull) + 944331445ull;
        ++arg3;
        word0 = arg3;
    } while (word0 != value7);
done2:;
    arg1 = arg1 + (value7 << 4);
    switch (((arg2 & 15u) - 1u)) {
        case 0: goto done6;
        case 1: goto done7;
        case 2: goto done8;
        case 3: goto done9;
        case 4: goto done10;
        case 5: goto done11;
        case 6: goto done12;
        case 7: goto done13;
        case 8: goto done14;
        case 9: goto done15;
        case 10: goto done16;
        case 11: goto done17;
        case 12: goto done18;
        case 13: goto done19;
        case 14: goto done20;
        default: goto done5;
    }
done20:;
    value4 = U64(load<U8>(arg1, 14)) << (48ull & 63);
done19:;
    value4 = (U64(load<U8>(arg1, 13)) << (40ull & 63)) | value4;
done18:;
    value4 = (U64(load<U8>(arg1, 12)) << (32ull & 63)) ^ value4;
done17:;
    value4 = (U64(load<U8>(arg1, 11)) << (24ull & 63)) ^ value4;
done16:;
    value4 = (U64(load<U8>(arg1, 10)) << (16ull & 63)) ^ value4;
done15:;
    value4 = (U64(load<U8>(arg1, 9)) << (8ull & 63)) ^ value4;
done14:;
    wide0 = value5;
    value5 = value4 ^ U64(load<U8>(arg1, 8));
    wide1 = (((value5 * 5545529020109919103ull) >> (31ull & 63)) | (value5 * 5659660229084708864ull)) * 9782798678568883157ull;
    value5 = wide0 ^ wide1;
done13:;
    value4 = U64(load<U8>(arg1, 7)) << (56ull & 63);
done12:;
    value4 = (U64(load<U8>(arg1, 6)) << (48ull & 63)) | value4;
done11:;
    value4 = (U64(load<U8>(arg1, 5)) << (40ull & 63)) ^ value4;
done10:;
    value4 = (U64(load<U8>(arg1, 4)) << (32ull & 63)) ^ value4;
done9:;
    value4 = (U64(load<U8>(arg1, 3)) << (24ull & 63)) ^ value4;
done8:;
    value4 = (U64(load<U8>(arg1, 2)) << (16ull & 63)) ^ value4;
done7:;
    value4 = (U64(load<U8>(arg1, 1)) << (8ull & 63)) ^ value4;
done6:;
    wide0 = value6;
    value6 = value4 ^ U64(load<U8>(arg1, 0));
    wide1 = (((value6 * 9782798678568883157ull) >> (33ull & 63)) | (value6 * 9845196347555184640ull)) * 5545529020109919103ull;
    value6 = wide0 ^ wide1;
done5:;
    value4 = U64(S32(arg2));
    value5 = value4 ^ value5;
    value6 = (value6 ^ value4) + value5;
    value5 = value6 + value5;
    value5 = ((value5 >> (33ull & 63)) ^ value5) * 18397679294719823053ull;
    value5 = ((value5 >> (33ull & 63)) ^ value5) * 14181476777654086739ull;
    value5 = (value5 >> (33ull & 63)) ^ value5;
    value6 = ((value6 >> (33ull & 63)) ^ value6) * 18397679294719823053ull;
    value6 = ((value6 >> (33ull & 63)) ^ value6) * 14181476777654086739ull;
    value6 = value5 + ((value6 >> (33ull & 63)) ^ value6);
    store<U64>(arg4, 0, value6);
    store<U64>(arg4, 8, (value5 + value6));
}

// 原函式 2539
void recordwriters2539(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U64 value8 = 0, value9 = 0;
    value7 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value2 = load<U32>(arg2, 8);
        value3 = value2 + 1u;
        store<U32>(arg2, 8, value3);
        value2 = value2 + 2u;
        if (value5 < value2) {
            value2 = value3;
            goto done2;
        }
        store<U32>(arg2, 8, value2);
        value3 = load<S8>((value3 + value7), 0u);
        value9 = U64((value3 & 127u));
        if (S32(value3) >= 0) goto done2;
        if (value2 == value5) goto done2;
        value8 = 7ull;
        do {
            value4 = 0u;
            value3 = value2 + 1u;
            if (value5 >= value3) {
                store<U32>(arg2, 8, value3);
                value4 = U32(load<U8>((value2 + value7), 0u));
                value2 = value3;
            }
            value9 = ((U64(value4) & 127ull) << (value8 & 63)) | value9;
            if (S32(S8(value4)) >= 0) goto done2;
            if (value8 > 56ull) goto done2;
            value8 = value8 + 7ull;
        } while (value2 != value5);
        goto done2;
    }
    value2 = load<U32>(arg2, 8);
    do {
        value4 = 0u;
        value3 = value2 + 1u;
        if (value5 >= value3) {
            store<U32>(arg2, 8, value3);
            value4 = U32(load<U8>((value2 + value7), 0u));
            value2 = value3;
        }
        value9 = ((U64(value4) & 127ull) << (value8 & 63)) | value9;
        if (S32(S8(value4)) >= 0) goto done2;
        if (value8 > 56ull) goto done2;
        value8 = value8 + 7ull;
    } while (value2 != value5);
done2:;
    store<U64>(arg1, 0, value9);
    value4 = 0u;
    value3 = value2 + 1u;
    if (value3 > value5) goto done9;
    store<U32>(arg2, 8, value3);
    value6 = load<S8>((value2 + value7), 0u);
    value4 = value6 & 127u;
    if (S32(value6) >= 0) goto done9;
    if (value3 == value5) goto done9;
    value6 = 0u;
    value2 = value2 + 2u;
    if (value5 < value2) {
        value2 = value3;
        goto done10;
    }
    store<U32>(arg2, 8, value2);
    value6 = U32(load<U8>((value3 + value7), 0u));
done10:;
    value4 = ((value6 & 127u) << 7) | value4;
    if (S32(S8(value6)) >= 0) goto done9;
    if (value2 == value5) goto done9;
    value6 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done12;
    }
    store<U32>(arg2, 8, value3);
    value6 = U32(load<U8>((value2 + value7), 0u));
done12:;
    value4 = ((value6 & 127u) << 14) | value4;
    if (S32(S8(value6)) >= 0) goto done9;
    if (value3 == value5) goto done9;
    value2 = 0u;
    value6 = value3 + 1u;
    if (value5 < value6) {
        value6 = value3;
        goto done14;
    }
    store<U32>(arg2, 8, value6);
    value2 = U32(load<U8>((value3 + value7), 0u));
done14:;
    value4 = ((value2 & 127u) << 21) | value4;
    if (S32(S8(value2)) >= 0) goto done9;
    if (value5 == value6) goto done9;
    value2 = 0u;
    value3 = value6 + 1u;
    if (value5 >= value3) {
        store<U32>(arg2, 8, value3);
        word0 = U32(load<U8>((value6 + value7), 0u)) << 28;
        goto done16;
    }
    word0 = 0u;
done16:;
    value4 = word0 | value4;
done9:;
    store<U32>(arg1, 8, value4);
}

// 原函式 2540
void recordwriters2540(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    frame = clientmem::pushframe(32);
    value8 = load<U32>(arg1, 0);
    value7 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value4 = load<U32>(arg1, 8);
        value2 = value4 + 1u;
        store<U32>(arg1, 8, value2);
        value5 = value4 + 2u;
        if (value5 > value7) goto done4;
        store<U32>(arg1, 8, value5);
        value2 = load<S8>((value2 + value8), 0u);
        value6 = value2 & 127u;
        if (S32(value2) >= 0) goto done5;
        if (value5 == value7) goto done5;
        value2 = 0u;
        value4 = value4 + 3u;
        if (value4 <= value7) goto done7;
        value4 = value5;
        goto done6;
    }
    value5 = load<U32>(arg1, 8);
    value4 = value5 + 1u;
    if (value4 > value7) goto done4;
    store<U32>(arg1, 8, value4);
    value2 = load<S8>((value5 + value8), 0u);
    value6 = value2 & 127u;
    if (S32(value2) >= 0) goto done5;
    if (value4 == value7) goto done5;
    value2 = 0u;
    value5 = value5 + 2u;
    if (value7 < value5) {
        value5 = value4;
        goto done9;
    }
    store<U32>(arg1, 8, value5);
    value2 = U32(load<U8>((value4 + value8), 0u));
done9:;
    value6 = ((value2 & 127u) << 7) | value6;
    if (S32(S8(value2)) >= 0) goto done5;
    if (value5 == value7) goto done5;
    value2 = 0u;
    value4 = value5 + 1u;
    if (value7 < value4) {
        value4 = value5;
        goto done11;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value5 + value8), 0u));
done11:;
    value6 = ((value2 & 127u) << 14) | value6;
    if (S32(S8(value2)) >= 0) goto done5;
    if (value4 == value7) goto done5;
    value5 = 0u;
    value2 = value4 + 1u;
    if (value7 < value2) {
        value2 = value4;
        goto done13;
    }
    store<U32>(arg1, 8, value2);
    value5 = U32(load<U8>((value4 + value8), 0u));
done13:;
    value6 = ((value5 & 127u) << 21) | value6;
    if (S32(S8(value5)) >= 0) goto done5;
    if (value2 == value7) goto done5;
    value4 = 0u;
    value5 = value2 + 1u;
    if (value7 >= value5) {
        store<U32>(arg1, 8, value5);
        word0 = U32(load<U8>((value2 + value8), 0u)) << 28;
        goto done15;
    }
    word0 = 0u;
done15:;
    value6 = word0 | value6;
    goto done5;
done7:;
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value5 + value8), 0u));
done6:;
    value6 = ((value2 & 127u) << 7) | value6;
    if (S32(S8(value2)) >= 0) goto done5;
    if (value4 == value7) goto done5;
    value2 = 0u;
    value5 = value4 + 1u;
    if (value7 < value5) {
        value5 = value4;
        goto done16;
    }
    store<U32>(arg1, 8, value5);
    value2 = U32(load<U8>((value4 + value8), 0u));
done16:;
    value6 = ((value2 & 127u) << 14) | value6;
    if (S32(S8(value2)) >= 0) goto done5;
    if (value5 == value7) goto done5;
    value4 = 0u;
    value2 = value5 + 1u;
    if (value7 < value2) {
        value2 = value5;
        goto done18;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value5 + value8), 0u));
done18:;
    value6 = ((value4 & 127u) << 21) | value6;
    if (S32(S8(value4)) >= 0) goto done5;
    if (value2 == value7) goto done5;
    value4 = 0u;
    value5 = value2 + 1u;
    if (value7 >= value5) {
        store<U32>(arg1, 8, value5);
        word0 = U32(load<U8>((value2 + value8), 0u)) << 28;
        goto done20;
    }
    word0 = 0u;
done20:;
    value6 = word0 | value6;
done5:;
    if (value6 > 1u) goto done2;
    switch (value6) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    if (!load<U8>(arg2, 30)) goto done2;
    store<U8>(arg2, 30, 0u);
    goto done2;
done3:;
    store<U64>(frame, 22, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    recordwriters1608(arg1, frame);
    if (U32(load<U8>(arg2, 30)) == 1u) {
        store<U16>(arg2, 0, U32(load<U16>(frame, 0)));
        store<U8>(arg2, 2, U32(load<U8>(frame, 2)));
        store<U16>(arg2, 3, U32(load<U16>(frame, 3)));
        store<U8>(arg2, 5, U32(load<U8>(frame, 5)));
        store<U16>(arg2, 6, U32(load<U16>(frame, 6)));
        store<U8>(arg2, 8, U32(load<U8>(frame, 8)));
        store<U16>(arg2, 9, U32(load<U16>(frame, 9)));
        store<U8>(arg2, 11, U32(load<U8>(frame, 11)));
        store<U16>(arg2, 12, U32(load<U16>(frame, 12)));
        store<U8>(arg2, 14, U32(load<U8>(frame, 14)));
        store<U16>(arg2, 15, U32(load<U16>(frame, 15)));
        store<U8>(arg2, 17, U32(load<U8>(frame, 17)));
        store<U16>(arg2, 18, U32(load<U16>(frame, 18)));
        store<U8>(arg2, 20, U32(load<U8>(frame, 20)));
        store<U16>(arg2, 21, U32(load<U16>(frame, 21)));
        store<U8>(arg2, 23, U32(load<U8>(frame, 23)));
        store<U16>(arg2, 24, U32(load<U16>(frame, 24)));
        store<U8>(arg2, 26, U32(load<U8>(frame, 26)));
        store<U16>(arg2, 27, U32(load<U16>(frame, 27)));
        store<U8>(arg2, 29, U32(load<U8>(frame, 29)));
        goto done2;
    }
    store<U64>(arg2, 0, load<U64>(frame, 0));
    store<U64>(arg2, 22, load<U64>(frame, 22));
    store<U64>(arg2, 16, load<U64>(frame, 16));
    store<U64>(arg2, 8, load<U64>(frame, 8));
    store<U8>(arg2, 30, 1u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2541
void recordwriters2541(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value8 = load<U32>(arg1, 8);
        value2 = value8 + 1u;
        value4 = value8 + 2u;
        if (value4 > value6) goto done2;
        store<U32>(arg1, 8, value4);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done2;
        }
        if (value4 != value6) goto done3;
        value2 = value4;
        goto done2;
    }
    value2 = load<U32>(arg1, 8);
    value4 = value2 + 1u;
    if (value4 > value6) goto done2;
    store<U32>(arg1, 8, value4);
    value3 = load<S8>((value2 + value7), 0u);
    value5 = value3 & 127u;
    if (S32(value3) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value4;
        goto done8;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done8:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done10;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done10:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done14;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done14:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    value5 = (U32(load<U8>((value3 + value7), 0u)) << 28) | value5;
    goto done2;
done3:;
    value2 = value8 + 3u;
    if (value6 < value2) {
        value2 = value4;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done19:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done21;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done25;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done25:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u)) << 28;
done29:;
    value5 = value4 | value5;
done2:;
    word0 = arg1;
    arg1 = value6 - value2;
    value3 = U32(arg1 < value5) ? arg1 : value5;
    store<U32>(word0, 8, (value3 + value2));
    if (!value3) {
        store<U32>(arg2, 0, 0u);
        return;
    }
    value6 = value2 + value7;
    value2 = load<S8>(value6, 0);
    arg1 = value2 & 127u;
    if (S32(value2) >= 0) goto done32;
    if (value3 == 1u) goto done32;
    value2 = load<S8>(value6, 1);
    arg1 = ((value2 & 127u) << 7) | arg1;
    if (S32(value2) >= 0) goto done32;
    value2 = 2u;
    if (value3 == 2u) goto done32;
    value5 = 0u;
    if (value3 >= 3u) {
        value5 = U32(load<U8>(value6, 2));
        value2 = 3u;
    }
    arg1 = ((value5 & 127u) << 14) | arg1;
    if (S32(S8(value5)) >= 0) goto done32;
    if (value2 == value3) goto done32;
    value5 = 0u;
    value4 = value2 + 1u;
    if (value3 < value4) {
        value4 = value2;
        goto done34;
    }
    value5 = U32(load<U8>((value2 + value6), 0u));
done34:;
    arg1 = ((value5 & 127u) << 21) | arg1;
    if (S32(S8(value5)) >= 0) goto done32;
    if (value3 == value4) goto done32;
    value2 = 0u;
    if (value3 >= (value4 + 1u)) {
        word0 = U32(load<U8>((value4 + value6), 0u)) << 28;
        goto done36;
    }
    word0 = 0u;
done36:;
    arg1 = word0 | arg1;
done32:;
    store<U32>(arg2, 0, arg1);
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 7927
void mathusers7927(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0, decimal1;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    store<U64>(value3, 56, load<U64>(arg2, 16));
    store<U64>(value3, 48, load<U64>(arg2, 8));
    store<U64>(value3, 40, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value6 * -0.0998334139585495f) + (value7 * 0.9950041770935059f))));
        store<F32>(arg2, 0, (value8 + ((value6 * 0.9950041770935059f) + (value7 * 0.0998334139585495f))));
        value8 = load<F32>(arg2, 20);
        value6 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 12, (value8 + ((value6 * -0.0998334139585495f) + (value7 * 0.9950041770935059f))));
        store<F32>(arg2, 4, (value8 + ((value6 * 0.9950041770935059f) + (value7 * 0.0998334139585495f))));
        goto done2;
    }
    value6 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value7 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value7 + ((value10 * 0.0f) + (value12 * 0.0f))));
    value16 = F64(value6);
    value17 = trigsine(value16);
    value13 = value7 * 0.0f;
    value6 = F32(trigcosine(value16));
    value7 = F32(value17);
    store<F32>(arg2, 12, (value13 + ((value12 * value6) - (value10 * value7))));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + ((value9 * value6) - (value8 * value7))));
    store<F32>(arg2, 4, (value13 + ((value10 * value6) + (value12 * value7))));
    store<F32>(arg2, 0, (value11 + ((value8 * value6) + (value9 * value7))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = value3;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = ((value6 * 0.2235294133424759f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    store<U8>(value3, 34, arg1);
    word0 = value3;
    value7 = ((value6 * 0.9607843160629272f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done6;
    }
    word1 = 0u;
done6:;
    value5 = word1;
    store<U8>(word0, 32, word1);
    word0 = value3;
    value6 = ((value6 * 0.7490196228027344f) + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done8;
    }
    word1 = 0u;
done8:;
    value4 = word1;
    store<U8>(word0, 33, word1);
    store<U16>(value3, 12, U32(load<U16>(value3, 32)));
    setfillcolor(arg2, (value3 + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 14.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    word0 = value3;
    value16 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done10;
    }
    word1 = 0u;
done10:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = value3;
    value16 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 25, word1);
    word0 = value3;
    value16 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 24, word1);
    store<U8>(value3, 26, arg1);
    store<U16>(value3, 8, U32(load<U16>(value3, 24)));
    setfillcolor(arg2, (value3 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 11.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    if (!(U32(load<U8>(6430560u, 0)) & 1u)) {
        indirect410(6430132u, 323003u);
        store<U8>(6430560u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 9));
    value4 = U32(load<U8>(arg3, 8));
    word0 = value3;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = ((value6 * 0.5137255191802979f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done17;
    }
    word1 = 0u;
done17:;
    arg3 = word1;
    store<U8>(word0, 6, word1);
    word0 = value3;
    value7 = (value6 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done19;
    }
    word1 = 0u;
done19:;
    store<U8>(word0, 16, word1);
    word0 = value3;
    value6 = ((value6 * 0.9058823585510254f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done21;
    }
    word1 = 0u;
done21:;
    store<U8>(word0, 17, word1);
    store<U8>(value3, 18, arg3);
    store<U16>(value3, 4, U32(load<U16>(value3, 16)));
    setfillcolor(arg2, (value3 + 4u));
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value8 = value7 * 0.0f;
    value9 = load<F32>(arg2, 12);
    value10 = value9 * 0.0f;
    value12 = value6 + (value8 + value10);
    value11 = value6 * 0.0f;
    value6 = value11 + ((value7 * 0.033203125f) + value10);
    value7 = value11 + (value8 + (value9 * 0.033203125f));
    store<F32>(arg2, 20, (value12 + ((value6 * -256.0f) + (value7 * -256.0f))));
    value8 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value10 = value9 * 0.0f;
    value11 = load<F32>(arg2, 8);
    value13 = value11 * 0.0f;
    value14 = value8 + (value10 + value13);
    value15 = value8 * 0.0f;
    value8 = value15 + ((value9 * 0.033203125f) + value13);
    value9 = value15 + (value10 + (value11 * 0.033203125f));
    store<F32>(arg2, 16, (value14 + ((value8 * -256.0f) + (value9 * -256.0f))));
    value10 = value12 * 0.0f;
    store<F32>(arg2, 12, (value10 + ((value6 * 0.0f) + value7)));
    value12 = value14 * 0.0f;
    store<F32>(arg2, 8, (value12 + ((value8 * 0.0f) + value9)));
    store<F32>(arg2, 4, (value10 + (value6 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value8 + (value9 * 0.0f))));
    arg1 = owners382(6430132u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6430520u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(value3, 40));
    store<U64>(arg2, 16, load<U64>(value3, 56));
    store<U64>(arg2, 8, load<U64>(value3, 48));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value3, 64);
}

// 原函式 7929
void mathusers7929(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, real1, real0;
    F64 value17 = 0, value18 = 0, decimal1;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<U64>(value4, 56, load<U64>(arg2, 16));
    store<U64>(value4, 48, load<U64>(arg2, 8));
    store<U64>(value4, 40, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 16);
        value10 = load<F32>(arg2, 0);
        value9 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value11 + ((value10 * 0.0f) + (value9 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + ((value10 * -0.8414709568023682f) + (value9 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value11 + ((value10 * 0.5403022766113281f) + (value9 * 0.8414709568023682f))));
        value11 = load<F32>(arg2, 20);
        value10 = load<F32>(arg2, 4);
        value9 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value11 + ((value10 * 0.0f) + (value9 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 12, (value11 + ((value10 * -0.8414709568023682f) + (value9 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value11 + ((value10 * 0.5403022766113281f) + (value9 * 0.8414709568023682f))));
        goto done2;
    }
    value10 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value13 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value9 = load<F32>(arg2, 20);
    value14 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value9 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value17 = F64(value10);
    value18 = trigsine(value17);
    value16 = value9 * 0.0f;
    value10 = F32(trigcosine(value17));
    value9 = F32(value18);
    store<F32>(arg2, 12, (value16 + ((value15 * value10) - (value14 * value9))));
    value13 = value13 * 0.0f;
    store<F32>(arg2, 8, (value13 + ((value12 * value10) - (value11 * value9))));
    store<F32>(arg2, 4, (value16 + ((value14 * value10) + (value15 * value9))));
    store<F32>(arg2, 0, (value13 + ((value11 * value10) + (value12 * value9))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value10 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    arg1 = load<U8>(arg1, 5);
    value7 = U32(arg1 < 9u) ? arg1 : 9u;
    arg1 = value7 * 3u;
    real0 = value10 * (F32(((F64(U32(load<U8>((arg1 + 4536770u), 0u)))) / 255.0)));
    value9 = (real0 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done5;
    }
    word0 = 0u;
done5:;
    value6 = word0;
    value17 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done4;
    }
    word0 = 0u;
done4:;
    value3 = word0;
    value5 = U32(load<U8>(arg3, 9));
    value8 = U32(load<U8>(arg3, 8));
    store<U8>(value4, 14, value3);
    word0 = value4;
    value9 = ((value10 * (F32(((F64(U32(load<U8>((arg1 + 4536769u), 0u)))) / 255.0)))) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done9;
    }
    word1 = 0u;
done9:;
    value5 = word1;
    value17 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 33, word1);
    word0 = value4;
    value10 = ((value10 * (F32(((F64(U32(load<U8>((arg1 + 4536768u), 0u)))) / 255.0)))) + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done13;
    }
    word1 = 0u;
done13:;
    arg1 = word1;
    value17 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 32, word1);
    store<U8>(value4, 34, value3);
    store<U16>(value4, 12, U32(load<U16>(value4, 32)));
    setfillcolor(arg2, (value4 + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 14.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U8>(value4, 10, value6);
    store<U8>(value4, 25, value5);
    store<U8>(value4, 24, arg1);
    store<U8>(value4, 26, value6);
    store<U16>(value4, 8, U32(load<U16>(value4, 24)));
    setfillcolor(arg2, (value4 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 11.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    if (!(!(U32(load<U8>(6431000u, 0)) & 1u))) goto branch16;
    value6 = 0u;
    arg1 = clientmem::pushframe(16);
    store<U32>(6430948u, 0, 6430884u);
    store<U32>(6430872u, 0, 6430840u);
    store<U32>(6430828u, 0, 6430572u);
    store<U32>(6430972u, 0, 4294967295u);
    store<U64>(6430952u, 0, 137438953472ull);
    store<U64>(6430876u, 0, 274877906944ull);
    store<U64>(6430832u, 0, 274877906944ull);
    store<U64>(6430964u, 0, 4ull);
    store<U8>(6430978u, 0, 0u);
    store<U16>(6430976u, 0, 0u);
    store<U16>(6430960u, 0, 0u);
    store<U8>(6430996u, 0, 0u);
    store<U8>(6430992u, 0, 0u);
    store<U8>(6430988u, 0, 0u);
    store<U8>(6430980u, 0, 0u);
repeat19:;
    value9 = F32(((F64(S32(value6)) * 6.283185307179586) / 6.0));
    value11 = sinef(value9);
    value12 = value11 * 13.0f;
    value14 = F32((F64(value9) + 1.5707963267948966));
    value10 = sinef(value14) * 3.0f;
    store<F32>(arg1, 4, (value12 + value10));
    value15 = cosinef(value9);
    value13 = value15 * 13.0f;
    value9 = cosinef(value14) * 3.0f;
    store<F32>(arg1, 0, (value13 + value9));
    value3 = load<U32>(6430876u, 0);
    if (!value3) goto done21;
    word0 = (value3 + load<U32>(6430872u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done21;
    value3 = load<U32>(6430832u, 0);
    if (!value3) goto done18;
    word0 = (load<U32>(6430828u, 0) + (value3 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(arg1, 0));
    goto done20;
done21:;
    store<U32>(6430972u, 0, load<U32>(6430832u, 0));
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 0u);
    browserhooks380(6430872u, (arg1 + 15u));
    if (((U32(load<U8>(6430976u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6430976u, 0, 0u);
    }
    store<U32>(6430964u, 0, 4u);
done20:;
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done24;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done24;
        indirect371((value3 + 4u));
        freeblock(value3);
    done24:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    store<F32>(arg1, 4, (value12 - value10));
    store<F32>(arg1, 0, (value13 - value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done28;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done28;
        indirect371((value3 + 4u));
        freeblock(value3);
    done28:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    value11 = value11 * 10.0f;
    store<F32>(arg1, 4, (value11 - value10));
    value12 = value15 * 10.0f;
    store<F32>(arg1, 0, (value12 - value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done32;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done32;
        indirect371((value3 + 4u));
        freeblock(value3);
    done32:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    store<F32>(arg1, 4, (value11 + value10));
    store<F32>(arg1, 0, (value12 + value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done36;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done36;
        indirect371((value3 + 4u));
        freeblock(value3);
    done36:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    value3 = load<U32>(6430876u, 0);
    if (!value3) goto done39;
    word0 = (value3 + load<U32>(6430872u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done39;
    recordwriters387(6430572u);
    store<U8>(arg1, 0, 5u);
    browserhooks380(6430872u, arg1);
done39:;
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done41;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done41;
        indirect371((value3 + 4u));
        freeblock(value3);
    done41:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    ++value6;
    word0 = value6;
    if (word0 != 6u) goto repeat19;
    value6 = 0u;
repeat44:;
    value9 = F32(((F64(S32(value6)) * 6.283185307179586) / 12.0));
    value11 = sinef(value9);
    value12 = value11 * 8.5f;
    value14 = F32((F64(value9) + 1.5707963267948966));
    value10 = sinef(value14) * 1.2000000476837158f;
    store<F32>(arg1, 4, (value12 + value10));
    value15 = cosinef(value9);
    value13 = value15 * 8.5f;
    value9 = cosinef(value14) * 1.2000000476837158f;
    store<F32>(arg1, 0, (value13 + value9));
    value3 = load<U32>(6430876u, 0);
    if (!value3) goto done46;
    word0 = (value3 + load<U32>(6430872u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done46;
    value3 = load<U32>(6430832u, 0);
    if (!value3) goto done18;
    word0 = (load<U32>(6430828u, 0) + (value3 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(arg1, 0));
    goto done45;
done46:;
    store<U32>(6430972u, 0, load<U32>(6430832u, 0));
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 0u);
    browserhooks380(6430872u, (arg1 + 15u));
    if (((U32(load<U8>(6430976u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6430976u, 0, 0u);
    }
    store<U32>(6430964u, 0, 4u);
done45:;
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done49;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done49;
        indirect371((value3 + 4u));
        freeblock(value3);
    done49:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    store<F32>(arg1, 4, (value12 - value10));
    store<F32>(arg1, 0, (value13 - value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done53;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done53;
        indirect371((value3 + 4u));
        freeblock(value3);
    done53:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    value11 = value11 * 7.5f;
    store<F32>(arg1, 4, (value11 - value10));
    value12 = value15 * 7.5f;
    store<F32>(arg1, 0, (value12 - value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done57;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done57;
        indirect371((value3 + 4u));
        freeblock(value3);
    done57:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    store<F32>(arg1, 4, (value11 + value10));
    store<F32>(arg1, 0, (value12 + value9));
    recordwriters387(6430572u);
    browserhooks395(6430828u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6430872u, (arg1 + 15u));
    store<U32>(6430968u, 0, (load<U32>(6430968u, 0) | 1u));
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done61;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done61;
        indirect371((value3 + 4u));
        freeblock(value3);
    done61:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    value3 = load<U32>(6430876u, 0);
    if (!value3) goto done64;
    word0 = (value3 + load<U32>(6430872u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done64;
    recordwriters387(6430572u);
    store<U8>(arg1, 0, 5u);
    browserhooks380(6430872u, arg1);
done64:;
    if (load<U8>(6430988u, 0)) {
        value3 = load<U32>(6430980u, 0);
        if (!value3) goto done66;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done66;
        indirect371((value3 + 4u));
        freeblock(value3);
    done66:;
        store<U8>(6430988u, 0, 0u);
    }
    if (load<U8>(6430996u, 0)) {
        value3 = load<U32>(6430992u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6430992u, 0, 4294967295u);
        }
        store<U8>(6430996u, 0, 0u);
    }
    ++value6;
    word0 = value6;
    if (word0 != 12u) goto repeat44;
    clientmem::popframe(arg1, 16);
    goto done17;
done18:;
    __builtin_trap();
done17:;
    store<U8>(6431000u, 0, 1u);
branch16:;
    value6 = U32(load<U8>(arg3, 8));
    value3 = U32(load<U8>(arg3, 9));
    word0 = value4;
    value10 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    arg1 = value7 * 3u;
    real1 = value10 * (F32(((F64(U32(load<U8>((arg1 + 4536802u), 0u)))) / 255.0)));
    value9 = (real1 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done69;
    }
    word1 = 0u;
done69:;
    arg3 = word1;
    store<U8>(word0, 6, word1);
    word0 = value4;
    value9 = ((value10 * (F32(((F64(U32(load<U8>((arg1 + 4536801u), 0u)))) / 255.0)))) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done71;
    }
    word1 = 0u;
done71:;
    store<U8>(word0, 17, word1);
    word0 = value4;
    value10 = ((value10 * (F32(((F64(U32(load<U8>((arg1 + 4536800u), 0u)))) / 255.0)))) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done73;
    }
    word1 = 0u;
done73:;
    store<U8>(word0, 16, word1);
    store<U8>(value4, 18, arg3);
    store<U16>(value4, 4, U32(load<U16>(value4, 16)));
    setfillcolor(arg2, (value4 + 4u));
    arg1 = owners382(6430572u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6430960u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(value4, 40));
    store<U64>(arg2, 16, load<U64>(value4, 56));
    store<U64>(arg2, 8, load<U64>(value4, 48));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value4, 64);
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 2780
void mathusers2780(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 frame = 0, value16 = 0, word0;
    F64 value17 = 0, decimal1;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value16 = load<U32>(arg2, 216);
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) >= 2u) {
            value7 = load<F32>(arg2, 20);
            value8 = load<F32>(arg2, 12);
            value5 = load<F32>(arg2, 4);
            value10 = load<F32>(arg2, 16);
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value6 = load<F32>(arg2, 16);
        value10 = value6 + ((value4 * 0.0f) + (value3 * 0.0f));
        store<F32>(arg2, 16, value10);
        value7 = value6 * 0.0f;
        value6 = value7 + ((value4 * -0.5403022766113281f) + (value3 * 0.8414709568023682f));
        store<F32>(arg2, 8, value6);
        value4 = value7 + ((value4 * 0.8414709568023682f) + (value3 * 0.5403022766113281f));
        store<F32>(arg2, 0, value4);
        value8 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 12);
        value7 = value8 + ((value3 * 0.0f) + (value5 * 0.0f));
        store<F32>(arg2, 20, value7);
        value9 = value8 * 0.0f;
        value8 = value9 + ((value3 * -0.5403022766113281f) + (value5 * 0.8414709568023682f));
        store<F32>(arg2, 12, value8);
        value5 = value9 + ((value3 * 0.8414709568023682f) + (value5 * 0.5403022766113281f));
        store<F32>(arg2, 4, value5);
        value3 = value6;
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    value7 = value6 + ((value5 * 0.0f) + (value9 * 0.0f));
    store<F32>(arg2, 20, value7);
    value12 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    value10 = value12 + ((value11 * 0.0f) + (value13 * 0.0f));
    store<F32>(arg2, 16, value10);
    value14 = value6 * 0.0f;
    value17 = F64(value3);
    value6 = F32(trigcosine(value17));
    value4 = F32(trigsine(value17));
    value8 = value14 + ((value9 * value6) - (value5 * value4));
    store<F32>(arg2, 12, value8);
    value12 = value12 * 0.0f;
    value3 = value12 + ((value13 * value6) - (value11 * value4));
    store<F32>(arg2, 8, value3);
    value5 = value14 + ((value5 * value6) + (value9 * value4));
    store<F32>(arg2, 4, value5);
    value4 = value12 + ((value11 * value6) + (value13 * value4));
    store<F32>(arg2, 0, value4);
done2:;
    arg1 = load<U32>(arg3, 8);
    store<U8>(arg2, 48, 1u);
    store<U32>(arg2, 216, arg1);
    value9 = value5 * 0.0f;
    value6 = value8 * 0.0f;
    value11 = value7 + (value9 + value6);
    value7 = value7 * 0.0f;
    value6 = value7 + ((value5 * 0.800000011920929f) + value6);
    value7 = value7 + (value9 + (value8 * 0.800000011920929f));
    store<F32>(arg2, 20, (value11 + ((value6 * -55.0f) + (value7 * -55.0f))));
    value8 = value4 * 0.0f;
    value5 = value3 * 0.0f;
    value9 = value10 + (value8 + value5);
    value10 = value10 * 0.0f;
    value4 = value10 + ((value4 * 0.800000011920929f) + value5);
    value3 = value10 + (value8 + (value3 * 0.800000011920929f));
    store<F32>(arg2, 16, (value9 + ((value4 * -55.0f) + (value3 * -55.0f))));
    value8 = value11 * 0.0f;
    store<F32>(arg2, 12, (value8 + ((value6 * 0.0f) + value7)));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value4 * 0.0f) + value3)));
    store<F32>(arg2, 4, (value8 + (value6 + (value7 * 0.0f))));
    store<F32>(arg2, 0, (value5 + (value4 + (value3 * 0.0f))));
    if (!(U32(load<U8>(6471684u, 0)) & 1u)) {
        word0 = browserhooks507(6471676u, 428145u, 985u);
        store<U8>(6471684u, 0, 1u);
    }
    indirect678(load<U32>(6471676u, 0), arg2);
    store<U32>(arg2, 216, value16);
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2786
void mathusers2786(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * 0.8414709568023682f) + (value3 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.5403022766113281f) + (value3 * -0.8414709568023682f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * 0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * -0.8414709568023682f))));
            goto done2;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + (value4 + (value3 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) - value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 - value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + (value3 + (value4 * 6.123234e-17f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value7 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value4 * 0.0f;
    value14 = F64(value3);
    value3 = F32(trigcosine(value14));
    value4 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value10 + ((value6 * value3) - (value5 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value9 * value3) - (value8 * value4))));
    store<F32>(arg2, 4, (value10 + ((value5 * value3) + (value6 * value4))));
    store<F32>(arg2, 0, (value7 + ((value8 * value3) + (value9 * value4))));
done2:;
    store<U8>(arg2, 48, 1u);
    if (!(U32(load<U8>(6472124u, 0)) & 1u)) {
        indirect410(6471696u, 413675u);
        store<U8>(6472124u, 0, 1u);
    }
    if (!(U32(load<U8>(6472556u, 0)) & 1u)) {
        browserhooks403(6472128u, 6471696u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6472556u, 0, 1u);
    }
    value12 = U32(load<U8>(arg3, 9));
    value13 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.25882354378700256f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg1 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value4 = ((value3 * 0.7843137383460999f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word1 = 0u;
done9:;
    arg3 = word1;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value3 = ((value3 * 0.9607843160629272f) + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word1 = 0u;
done11:;
    value12 = word1;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value13 = owners382(6471696u);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6472084u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6472128u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6472516u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 3070
void mathusers3070(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0;
    F64 value22 = 0, value23 = 0, decimal1;
    frame = clientmem::pushframe(672);
    savecanvas(load<U32>(arg2, 228));
    value9 = copymemory(((frame + 480u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value15 = load<F32>(arg2, 16);
        value14 = load<F32>(arg2, 0);
        value16 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value15 + ((value14 * 0.0f) + (value16 * 0.0f))));
        value15 = value15 * 0.0f;
        store<F32>(arg2, 8, (value15 + ((value14 * -0.8414709568023682f) + (value16 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value15 + ((value14 * 0.5403022766113281f) + (value16 * 0.8414709568023682f))));
        value15 = load<F32>(arg2, 20);
        value14 = load<F32>(arg2, 4);
        value16 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value15 + ((value14 * 0.0f) + (value16 * 0.0f))));
        value15 = value15 * 0.0f;
        store<F32>(arg2, 12, (value15 + ((value14 * -0.8414709568023682f) + (value16 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value15 + ((value14 * 0.5403022766113281f) + (value16 * 0.8414709568023682f))));
        goto done2;
    }
    value14 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value19 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value19 + ((value15 * 0.0f) + (value18 * 0.0f))));
    value16 = load<F32>(arg2, 20);
    value17 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value16 + ((value17 * 0.0f) + (value20 * 0.0f))));
    value22 = F64(value14);
    value23 = trigsine(value22);
    value21 = value16 * 0.0f;
    value14 = F32(trigcosine(value22));
    value16 = F32(value23);
    store<F32>(arg2, 12, (value21 + ((value20 * value14) - (value17 * value16))));
    value19 = value19 * 0.0f;
    store<F32>(arg2, 8, (value19 + ((value18 * value14) - (value15 * value16))));
    store<F32>(arg2, 4, (value21 + ((value17 * value14) + (value20 * value16))));
    store<F32>(arg2, 0, (value19 + ((value15 * value14) + (value18 * value16))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value14 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value16 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value15 = (value14 + value16) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done4;
    }
    word0 = 0u;
done4:;
    value10 = word0;
    value15 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value18 = ((value14 * 0.20000000298023224f) + value15) * 255.0f;
    if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done6;
    }
    word0 = 0u;
done6:;
    value4 = word0;
    value18 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value17 = ((value14 * 0.33725491166114807f) + value18) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done8;
    }
    word0 = 0u;
done8:;
    value11 = word0;
    value17 = ((value14 * 0.40392157435417175f) + value16) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done10;
    }
    word0 = 0u;
done10:;
    value12 = word0;
    value17 = ((value14 * 0.8901960849761963f) + value15) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done12;
    }
    word0 = 0u;
done12:;
    value5 = word0;
    value17 = ((value14 * 0.9411764740943909f) + value18) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done14;
    }
    word0 = 0u;
done14:;
    value13 = word0;
    value15 = ((value14 * 0.7098039388656616f) + value15) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done16;
    }
    word0 = 0u;
done16:;
    arg1 = word0;
    value15 = ((value14 * 0.8509804010391235f) + value18) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done18;
    }
    word0 = 0u;
done18:;
    value6 = word0;
    value14 = ((value14 * 0.9607843160629272f) + value16) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done20;
    }
    word0 = 0u;
done20:;
    value7 = word0;
    arg3 = load<U32>(arg3, 4);
    if (arg3) {
        word0 = load<U32>(arg3, 72);
        value8 = U32(!(U32(load<U8>(word0, 12)) & 1u));
    }
    if (!(U32(load<U8>(6473060u, 0)) & 1u)) {
        indirect410(6472632u, 410689u);
        store<U8>(6473060u, 0, 1u);
    }
    if (!(U32(load<U8>(6473492u, 0)) & 1u)) {
        arg3 = frame + 48u;
        recordwriters1128(arg3, -5.5, 0.0, 5.0);
        owners585(6473064u, arg3, 6472632u);
        owners443(arg3);
        store<U8>(6473492u, 0, 1u);
    }
    if (!(U32(load<U8>(6473924u, 0)) & 1u)) {
        arg3 = frame + 48u;
        recordwriters1128(arg3, -5.5, 0.0, 3.5);
        owners585(6473496u, arg3, 6472632u);
        owners443(arg3);
        store<U8>(6473924u, 0, 1u);
    }
    if (!(U32(load<U8>(6474356u, 0)) & 1u)) {
        browserhooks403(6473928u, 6472632u, 2.5f, 1u, 1u, 1.0f);
        store<U8>(6474356u, 0, 1u);
    }
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 41, value6);
    store<U8>(frame, 40, value7);
    store<U8>(frame, 42, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(6472632u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6473020u, 0)));
    }
    if (value8) goto done28;
    store<U8>(frame, 10, value4);
    store<U8>(frame, 33, value11);
    store<U8>(frame, 32, value12);
    store<U8>(frame, 34, value4);
    store<U16>(frame, 8, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382(6473064u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6473452u, 0)));
    }
    store<U8>(frame, 6, value5);
    store<U8>(frame, 25, value13);
    store<U8>(frame, 24, value10);
    store<U8>(frame, 26, value5);
    store<U16>(frame, 4, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 4u));
    arg3 = owners382(6473496u);
    if (load<U32>(arg3, 0) == 4294967295u) goto done28;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg3, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6473884u, 0)));
done28:;
    word0 = frame;
    value22 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done30;
    }
    word1 = 0u;
done30:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done32;
    }
    word1 = 0u;
done32:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done34;
    }
    word1 = 0u;
done34:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6473928u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6474316u, 0)));
    }
    arg1 = copymemory(arg2, value9, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 672);
}

// 原函式 3504
void mathusers3504(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, decimal2;
    F64 minimum;
    U32 value7 = 0, value8 = 0, word0, word2;
    U64 value9 = 0;
    arg2 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 56);
    if (load<U32>(value7, 4) == 4294967295u) goto done3;
    value8 = load<U32>(arg2, 60);
    word0 = load<U8>(value8, 0);
    if (word0 == U32(load<U8>(value7, 0))) {
        word0 = load<U8>(value8, 1);
        if (word0 == U32(load<U8>(value7, 1))) goto done3;
    }
    value9 = load<U64>(arg3, 16);
    arg3 = 1u;
    store<U8>(arg1, 12, 1u);
    store<U64>(arg1, 4, value9);
    store<U32>(arg1, 0, 0u);
    word0 = arg1 + 56u;
    goto done2;
done3:;
    word2 = load<U8>(arg3, 44);
    value5 = word2 ? 1.0 : 0.0;
    value4 = F64(load<F32>(arg3, 48));
    word2 = load<U32>(arg2, 64);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value6 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((value5 - value4) * value6) + value4;
    if (!U32(value6 > 0.0)) goto done5;
    if (value3 != value4) goto done5;
    value3 = nextfloat(value4, value5);
done5:;
    store<F32>(arg3, 48, F32(value3));
    arg3 = 0u;
    word0 = arg1;
done2:;
    store<U8>(word0, 0, 0u);
    store<U8>(arg1, 64, arg3);
}

// 原函式 3505
void mathusers3505(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 minimum;
    U32 value6 = 0, value7 = 0, word0, word2;
    F32 value8 = 0;
    arg2 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 44);
    word0 = load<U8>(value6, 0);
    value7 = load<U32>(arg2, 48);
    if (word0 == U32(load<U8>(value7, 0))) {
        word0 = load<U8>(value6, 1);
        if (word0 == U32(load<U8>(value7, 1))) goto done2;
    }
    store<U8>(arg1, 56, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, 0u);
    store<U8>(arg1, 64, 1u);
    return;
done2:;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 52);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done4;
    if (value3 != value4) goto done4;
    value3 = nextfloat(value4, 1.0);
done4:;
    value8 = F32(value3);
    store<F32>(arg3, 0, value8);
    if (F64(value8) >= 0.9999) {
        store<U8>(arg1, 56, 5u);
        store<U32>(arg1, 0, 1045220557u);
        store<U8>(arg1, 64, 1u);
        return;
    }
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 64, 0u);
}

// 原函式 3507
void mathusers3507(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 minimum;
    U32 value6 = 0, value7 = 0, word0, word2;
    arg2 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 24);
    if (load<U32>(value6, 4) == 4294967295u) {
        store<U8>(arg1, 12, 0u);
        store<U8>(arg1, 4, 0u);
        store<U32>(arg1, 0, 0u);
        arg3 = 1u;
        word0 = arg1 + 56u;
        goto done2;
    }
    value7 = load<U32>(arg2, 28);
    word0 = load<U8>(value7, 0);
    if (word0 == U32(load<U8>(value6, 0))) {
        word0 = load<U8>(value7, 1);
        if (word0 == U32(load<U8>(value6, 1))) goto done4;
    }
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, 0u);
    arg3 = 1u;
    word0 = arg1 + 56u;
    goto done2;
done4:;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 32);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done6;
    if (value3 != value4) goto done6;
    value3 = nextfloat(value4, 1.0);
done6:;
    store<F32>(arg3, 0, F32(value3));
    arg3 = 0u;
    word0 = arg1;
done2:;
    store<U8>(word0, 0, 0u);
    store<U8>(arg1, 64, arg3);
}

// 原函式 3508
void mathusers3508(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 minimum;
    U32 value6 = 0, value7 = 0, word0, word2;
    F32 value8 = 0;
    arg2 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 12);
    word0 = load<U8>(value6, 0);
    value7 = load<U32>(arg2, 16);
    if (word0 == U32(load<U8>(value7, 0))) {
        word0 = load<U8>(value6, 1);
        if (word0 == U32(load<U8>(value7, 1))) goto done2;
    }
    store<U8>(arg1, 56, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, 0u);
    store<U8>(arg1, 64, 1u);
    return;
done2:;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 20);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done4;
    if (value3 != value4) goto done4;
    value3 = nextfloat(value4, 1.0);
done4:;
    value8 = F32(value3);
    store<F32>(arg3, 0, value8);
    if (F64(value8) >= 0.9999) {
        store<U8>(arg1, 56, 5u);
        store<U32>(arg1, 0, 1045220557u);
        store<U8>(arg1, 64, 1u);
        return;
    }
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 64, 0u);
}

// 原函式 3509
void mathusers3509(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 time_ms;
    F64 minimum;
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word2;
    arg2 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 0);
    value7 = load<U8>(value6, 0);
    word0 = value7;
    value8 = load<U32>(arg2, 4);
    if (word0 != U32(load<U8>(value8, 0))) goto done2;
    word0 = load<U8>(value6, 1);
    if (word0 != U32(load<U8>(value8, 1))) goto done2;
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 56, 4u);
    store<U32>(arg1, 0, arg2);
    store<U8>(arg1, 64, 1u);
    return;
done2:;
    word0 = load<U8>(arg3, 4);
    if (value7 ? word0 : 1u) {
        time_ms = clockms();
        if (time_ms < load<F64>(arg3, 8)) goto done3;
    }
    store<U8>(arg1, 56, 0u);
    store<U8>(arg1, 12, 0u);
    store<U8>(arg1, 4, 0u);
    store<U32>(arg1, 0, 0u);
    store<U8>(arg1, 64, 1u);
    return;
done3:;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 8);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done5;
    if (value3 != value4) goto done5;
    value3 = nextfloat(value4, 1.0);
done5:;
    store<F32>(arg3, 0, F32(value3));
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 64, 0u);
}

// 原函式 3510
void mathusers3510(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 minimum;
    U32 word2;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 80);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done2;
    if (value3 != value4) goto done2;
    value3 = nextfloat(value4, 1.0);
done2:;
    store<F32>(arg3, 0, F32(value3));
    store<U8>(arg1, 64, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3511
void mathusers3511(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 time_ms;
    F64 minimum;
    U32 value6 = 0, value7 = 0, word0, word2;
    arg2 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 68);
    word0 = load<U8>(value6, 0);
    value7 = load<U32>(arg2, 72);
    if (word0 == U32(load<U8>(value7, 0))) {
        word0 = load<U8>(value6, 1);
        if (word0 == U32(load<U8>(value7, 1))) goto done3;
    }
    store<U64>(arg1, 0, load<U64>(arg3, 0));
    store<U64>(arg1, 8, load<U64>(arg3, 8));
    arg3 = arg1 + 56u;
    word0 = 1u;
    goto done2;
done3:;
    time_ms = clockms();
    if (!U32(time_ms < load<F64>(arg3, 16))) {
        store<U64>(arg1, 0, load<U64>(arg3, 0));
        store<U64>(arg1, 8, load<U64>(arg3, 8));
        arg3 = arg1 + 56u;
        word0 = 1u;
        goto done2;
    }
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 76);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done6;
    if (value3 != value4) goto done6;
    value3 = nextfloat(value4, 1.0);
done6:;
    store<F32>(arg3, 0, F32(value3));
    arg3 = arg1;
    word0 = 0u;
done2:;
    arg2 = word0;
    store<U8>(arg3, 0, 0u);
    store<U8>(arg1, 64, arg2);
}

// 原函式 3512
void mathusers3512(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal2;
    F64 minimum;
    U32 word2;
    value4 = F64(load<F32>(arg3, 0));
    word2 = load<U32>(arg2, 0);
    word2 = load<U32>(word2, 84);
    decimal2 = F64(load<F32>(word2, 0)) * -0.013388613078852581;
    value3 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum;
    value3 = ((1.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done2;
    if (value3 != value4) goto done2;
    value3 = nextfloat(value4, 1.0);
done2:;
    store<F32>(arg3, 0, F32(value3));
    store<U8>(arg1, 64, 0u);
    store<U8>(arg1, 0, 0u);
}

// 原函式 3778
void mathusers3778(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    F64 minimum12;
    F64 time_ms;
    F64 minimum13;
    F64 minimum14;
    F64 minimum15;
    F64 minimum16;
    U32 value4 = 0, value5 = 0, word0;
    F32 value6 = 0;
    value4 = load<U32>(input, 4);
    if (load<U8>(value4, 2352)) {
        store<U8>(value4, 2352, 0u);
    }
    if (load<U8>(value4, 10832)) {
        store<U8>(value4, 10832, 0u);
    }
    if (load<U8>(value4, 9952)) {
        store<U8>(value4, 9952, 0u);
    }
    if (load<U8>(value4, 5608)) {
        store<U8>(value4, 5608, 0u);
    }
    if (load<U8>(value4, 8192)) {
        store<U8>(value4, 8192, 0u);
    }
    if (load<U8>(value4, 9032)) {
        store<U8>(value4, 9032, 0u);
    }
    value5 = U32(load<U8>(5338785u, 0));
    value1 = clockms();
    value2 = load<F64>(value4, 10856);
    store<F64>(value4, 10856, value1);
    if (load<U8>(value4, 10840)) {
        store<U8>(value4, 10840, 0u);
        value6 = F32(value5);
        store<F32>(value4, 10848, value6);
        store<F32>(value4, 10844, value6);
        goto done8;
    }
    value6 = F32((value1 - value2));
    if (value5) {
        value2 = F64(load<F32>(value4, 10844));
        if (value2 > 0.9999) {
            store<U32>(value4, 10844, 1065353216u);
            value2 = F64(load<F32>(value4, 10848));
            value1 = expmone((F64(value6) * -0.0549774474887281));
            minimum = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done12;
            if (value1 != value2) goto done12;
            value1 = nextfloat(value2, 1.0);
        done12:;
            store<F32>(value4, 10848, F32(value1));
            goto done8;
        }
        value1 = expmone((F64(value6) * -0.08939183985000877));
        minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done13;
        if (value1 != value2) goto done13;
        value1 = nextfloat(value2, 1.0);
    done13:;
        store<F32>(value4, 10844, F32(value1));
        goto done8;
    }
    value2 = F64(load<F32>(value4, 10848));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value6) * -0.0549774474887281));
        minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done15;
        if (value1 != value2) goto done15;
        value1 = nextfloat(value2, 0.0);
    done15:;
        store<F32>(value4, 10848, F32(value1));
        goto done8;
    }
    store<U32>(value4, 10848, 0u);
    value2 = F64(load<F32>(value4, 10844));
    value1 = expmone((F64(value6) * -0.08939183985000877));
    minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done16;
    if (value1 != value2) goto done16;
    value1 = nextfloat(value2, 0.0);
done16:;
    store<F32>(value4, 10844, F32(value1));
done8:;
    value4 = load<U32>(input, 8);
    if (load<U8>(value4, 4320)) {
        store<U8>(value4, 4320, 0u);
    }
    if (load<U8>(value4, 4000)) {
        store<U8>(value4, 4000, 0u);
    }
    if (load<U8>(value4, 3124)) {
        store<U8>(value4, 3124, 0u);
    }
    value5 = U32(load<U8>(5349687u, 0));
    value1 = clockms();
    value2 = load<F64>(value4, 4344);
    store<F64>(value4, 4344, value1);
    if (load<U8>(value4, 4328)) {
        store<U8>(value4, 4328, 0u);
        value6 = F32(value5);
        store<F32>(value4, 4336, value6);
        store<F32>(value4, 4332, value6);
        goto done20;
    }
    value6 = F32((value1 - value2));
    if (value5) {
        value2 = F64(load<F32>(value4, 4332));
        if (value2 > 0.9999) {
            store<U32>(value4, 4332, 1065353216u);
            value2 = F64(load<F32>(value4, 4336));
            value1 = expmone((F64(value6) * -0.0549774474887281));
            minimum5 = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum5;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done24;
            if (value1 != value2) goto done24;
            value1 = nextfloat(value2, 1.0);
        done24:;
            store<F32>(value4, 4336, F32(value1));
            goto done20;
        }
        value1 = expmone((F64(value6) * -0.08939183985000877));
        minimum6 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum6;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done25;
        if (value1 != value2) goto done25;
        value1 = nextfloat(value2, 1.0);
    done25:;
        store<F32>(value4, 4332, F32(value1));
        goto done20;
    }
    value2 = F64(load<F32>(value4, 4336));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value6) * -0.0549774474887281));
        minimum7 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum7;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done27;
        if (value1 != value2) goto done27;
        value1 = nextfloat(value2, 0.0);
    done27:;
        store<F32>(value4, 4336, F32(value1));
        goto done20;
    }
    store<U32>(value4, 4336, 0u);
    value2 = F64(load<F32>(value4, 4332));
    value1 = expmone((F64(value6) * -0.08939183985000877));
    minimum8 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum8;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done28;
    if (value1 != value2) goto done28;
    value1 = nextfloat(value2, 0.0);
done28:;
    store<F32>(value4, 4332, F32(value1));
done20:;
    value4 = load<U32>(input, 12);
    if (load<U8>(value4, 2352)) {
        store<U8>(value4, 2352, 0u);
    }
    value5 = U32(load<U8>(5354105u, 0));
    value1 = clockms();
    value2 = load<F64>(value4, 2376);
    store<F64>(value4, 2376, value1);
    if (load<U8>(value4, 2360)) {
        store<U8>(value4, 2360, 0u);
        value6 = F32(value5);
        store<F32>(value4, 2368, value6);
        store<F32>(value4, 2364, value6);
        goto done30;
    }
    value6 = F32((value1 - value2));
    if (value5) {
        value2 = F64(load<F32>(value4, 2364));
        if (value2 > 0.9999) {
            store<U32>(value4, 2364, 1065353216u);
            value2 = F64(load<F32>(value4, 2368));
            value1 = expmone((F64(value6) * -0.0549774474887281));
            minimum9 = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum9;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done34;
            if (value1 != value2) goto done34;
            value1 = nextfloat(value2, 1.0);
        done34:;
            store<F32>(value4, 2368, F32(value1));
            goto done30;
        }
        value1 = expmone((F64(value6) * -0.08939183985000877));
        minimum10 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum10;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done35;
        if (value1 != value2) goto done35;
        value1 = nextfloat(value2, 1.0);
    done35:;
        store<F32>(value4, 2364, F32(value1));
        goto done30;
    }
    value2 = F64(load<F32>(value4, 2368));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value6) * -0.0549774474887281));
        minimum11 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum11;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done37;
        if (value1 != value2) goto done37;
        value1 = nextfloat(value2, 0.0);
    done37:;
        store<F32>(value4, 2368, F32(value1));
        goto done30;
    }
    store<U32>(value4, 2368, 0u);
    value2 = F64(load<F32>(value4, 2364));
    value1 = expmone((F64(value6) * -0.08939183985000877));
    minimum12 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum12;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done38;
    if (value1 != value2) goto done38;
    value1 = nextfloat(value2, 0.0);
done38:;
    store<F32>(value4, 2364, F32(value1));
done30:;
    input = load<U32>(input, 16);
    if (load<U8>(input, 2472)) {
        store<U8>(input, 2472, 0u);
    }
    if (load<U8>(input, 2232)) {
        store<U8>(input, 2232, 0u);
    }
    word0 = 0u;
    if (!load<U8>(5662554u, 0)) goto done41;
    clientstate::ensurediscovery();
    word0 = 0u;
    if (!clientstate::discoveryactive::get()) goto done41;
    word0 = S64(load<U64>(5650816u, 0)) > S64(0ull);
done41:;
    value4 = word0;
    time_ms = clockms();
    value2 = load<F64>(input, 2496);
    store<F64>(input, 2496, time_ms);
    if (load<U8>(input, 2480)) {
        store<U8>(input, 2480, 0u);
        value6 = F32(value4);
        store<F32>(input, 2488, value6);
        store<F32>(input, 2484, value6);
        return;
    }
    value6 = F32((time_ms - value2));
    if (value4) {
        value2 = F64(load<F32>(input, 2484));
        if (value2 > 0.9999) {
            store<U32>(input, 2484, 1065353216u);
            value2 = F64(load<F32>(input, 2488));
            value1 = expmone((F64(value6) * -0.0549774474887281));
            minimum13 = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum13;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done47;
            if (value1 != value2) goto done47;
            value1 = nextfloat(value2, 1.0);
        done47:;
            store<F32>(input, 2488, F32(value1));
            return;
        }
        value1 = expmone((F64(value6) * -0.08939183985000877));
        minimum14 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum14;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done48;
        if (value1 != value2) goto done48;
        value1 = nextfloat(value2, 1.0);
    done48:;
        store<F32>(input, 2484, F32(value1));
        return;
    }
    value2 = F64(load<F32>(input, 2488));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value6) * -0.0549774474887281));
        minimum15 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum15;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done50;
        if (value1 != value2) goto done50;
        value1 = nextfloat(value2, 0.0);
    done50:;
        store<F32>(input, 2488, F32(value1));
        return;
    }
    store<U32>(input, 2488, 0u);
    value2 = F64(load<F32>(input, 2484));
    value1 = expmone((F64(value6) * -0.08939183985000877));
    minimum16 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum16;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done51;
    if (value1 != value2) goto done51;
    value1 = nextfloat(value2, 0.0);
done51:;
    store<F32>(input, 2484, F32(value1));
}

// 原函式 3980
void mathusers3980(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F32 value4 = 0;
    U32 value5 = 0, value6 = 0, word0;
    if (load<U8>((input + 15592u), 0u)) {
        store<U8>(input, 15592, 0u);
    }
    if (load<U8>((input + 15428u), 0u)) {
        store<U8>(input, 15428, 0u);
    }
    value5 = load<U8>(input, 96);
    if (value5) {
        input = input + 104u;
        value6 = input + (value5 * 1872u);
        do {
            if (load<U8>(input, 1864)) {
                store<U8>(input, 1864, 0u);
            }
            word0 = (U32(load<U8>(input, 960)) << 8) | 75u;
            value5 = recordwriters1221(word0);
            value1 = clockms();
            value2 = load<F64>((input + 976u), 0u);
            store<F64>(input, 976, value1);
            if (load<U8>(input, 961)) {
                store<U8>(input, 961, 0u);
                value4 = value5 ? 1.0f : 0.0f;
                store<F32>(input, 968, value4);
                store<F32>(input, 964, value4);
                goto done7;
            }
            value4 = F32((value1 - value2));
            if (value5) {
                value2 = F64(load<F32>(input, 964));
                if (value2 > 0.9999) {
                    store<U32>(input, 964, 1065353216u);
                    value2 = F64(load<F32>(input, 968));
                    value1 = expmone((F64(value4) * -0.013388613302370003));
                    minimum = __builtin_wasm_min_f64((-value1), 1.0);
                    value3 = U32(value1 > 0.0) ? 0.0 : minimum;
                    value1 = ((1.0 - value2) * value3) + value2;
                    if (!U32(value3 > 0.0)) goto done11;
                    if (value1 != value2) goto done11;
                    value1 = nextfloat(value2, 1.0);
                done11:;
                    store<F32>(input, 968, F32(value1));
                    goto done7;
                }
                value1 = expmone((F64(value4) * -0.03556701546178197));
                minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
                value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
                value1 = ((1.0 - value2) * value3) + value2;
                if (!U32(value3 > 0.0)) goto done12;
                if (value1 != value2) goto done12;
                value1 = nextfloat(value2, 1.0);
            done12:;
                store<F32>(input, 964, F32(value1));
                goto done7;
            }
            value2 = F64(load<F32>(input, 968));
            if (value2 > 0.0001) {
                value1 = expmone((F64(value4) * -0.013388613302370003));
                minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
                value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
                value1 = ((0.0 - value2) * value3) + value2;
                if (!U32(value3 > 0.0)) goto done14;
                if (value1 != value2) goto done14;
                value1 = nextfloat(value2, 0.0);
            done14:;
                store<F32>(input, 968, F32(value1));
                goto done7;
            }
            store<U32>(input, 968, 0u);
            value2 = F64(load<F32>(input, 964));
            value1 = expmone((F64(value4) * -0.03556701546178197));
            minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
            value1 = ((0.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done15;
            if (value1 != value2) goto done15;
            value1 = nextfloat(value2, 0.0);
        done15:;
            store<F32>(input, 964, F32(value1));
        done7:;
            input = input + 1872u;
            word0 = input;
        } while (word0 != value6);
    }
}

// 原函式 5367
void mathusers5367(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, word0, word1;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, decimal1;
    F64 minimum;
    F64 time_ms;
    F64 maximum;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, real0;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    value8 = F64(load<F32>(arg1, 4));
    value10 = F64(arg3);
    value9 = expmone((value10 * -0.013388613078852581));
    minimum = __builtin_wasm_min_f64((-value9), 1.0);
    value11 = U32(value9 > 0.0) ? 0.0 : minimum;
    value9 = ((1.0 - value8) * value11) + value8;
    if (!U32(value11 > 0.0)) goto done2;
    if (value8 != value9) goto done2;
    value9 = nextfloat(value8, 1.0);
done2:;
    arg3 = F32(value9);
    store<F32>(arg1, 4, arg3);
    value8 = load<F64>(arg1, 8) + value10;
    store<F64>(arg1, 8, value8);
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        value13 = load<F32>(arg4, 16);
        goto done3;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    value13 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
    value8 = load<F64>(arg1, 8);
    arg3 = load<F32>(arg1, 4);
done3:;
    value15 = load<F32>(arg2, 16);
    value12 = load<F32>(arg2, 0);
    value16 = value12 * 0.0f;
    value18 = load<F32>(arg2, 8);
    value21 = value18 * 0.0f;
    value17 = value15 + (value16 + value21);
    store<F32>(arg2, 16, value17);
    value19 = load<F32>(arg2, 20);
    value22 = load<F32>(arg2, 4);
    value20 = value22 * 0.0f;
    value23 = load<F32>(arg2, 12);
    value24 = value23 * 0.0f;
    value14 = value19 + (value20 + value24);
    store<F32>(arg2, 20, value14);
    value19 = value19 * 0.0f;
    arg3 = F32(((F64(value13) * F64(arg3)) * (((trigsine((value8 * 0.01))) * 0.1) + 1.0)));
    value13 = value19 + (value20 + (value23 * arg3));
    store<F32>(arg2, 12, value13);
    value20 = value15 * 0.0f;
    value15 = value20 + (value16 + (value18 * arg3));
    store<F32>(arg2, 8, value15);
    value16 = value19 + ((value22 * arg3) + value24);
    store<F32>(arg2, 4, value16);
    arg3 = value20 + ((value12 * arg3) + value21);
    store<F32>(arg2, 0, arg3);
    value8 = load<F64>(arg1, 8);
    value12 = load<F32>(arg1, 4);
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value14 + ((value16 * 0.0f) + (value13 * 0.0f))));
    store<F32>(arg2, 16, (value17 + ((arg3 * 0.0f) + (value15 * 0.0f))));
    value8 = (F64(value12) * 6.283185307179586) + (values453((value8 * 0.001), 6.283185307179586));
    value9 = trigsine(value8);
    value18 = value14 * 0.0f;
    value14 = F32(trigcosine(value8));
    value12 = F32(value9);
    store<F32>(arg2, 12, (value18 + ((value13 * value14) - (value16 * value12))));
    value17 = value17 * 0.0f;
    store<F32>(arg2, 8, (value17 + ((value15 * value14) - (arg3 * value12))));
    store<F32>(arg2, 4, (value18 + ((value16 * value14) + (value13 * value12))));
    store<F32>(arg2, 0, (value17 + ((arg3 * value14) + (value15 * value12))));
    if (!(!(U32(load<U8>(6554276u, 0)) & 1u))) goto branch5;
    arg1 = clientmem::pushframe(912);
    store<U32>(arg1, 896, 0u);
    store<U64>(arg1, 888, 0ull);
    store<U64>(arg1, 880, 17179869185ull);
    store<U64>(arg1, 872, 0ull);
    store<U8>(arg1, 414, 0u);
    store<U32>(arg1, 384, (arg1 + 320u));
    store<U32>(arg1, 308, (arg1 + 276u));
    store<U64>(arg1, 388, 137438953472ull);
    store<U64>(arg1, 312, 274877906944ull);
    store<U8>(arg1, 432, 0u);
    store<U8>(arg1, 424, 0u);
    store<U16>(arg1, 412, 0u);
    store<U32>(arg1, 408, 4294967295u);
    store<U16>(arg1, 396, 0u);
    store<U64>(arg1, 268, 274877906944ull);
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 416, 0u);
    store<U64>(arg1, 400, 4ull);
    arg4 = arg1 + 8u;
    store<U32>(arg1, 264, arg4);
    store<U64>(arg1, 448, 4584664421730615296ull);
    store<U64>(arg1, 440, 13808036460732874752ull);
    word0 = arg4;
    arg4 = arg1 + 440u;
    word0 = mathusers483(word0, arg4, 0.0f, 180.0f);
    value5 = mathusers483(word0, arg4, 180.0f, 180.0f);
    if (load<U8>(arg1, 424)) {
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done7;
        value4 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value4 - 1u));
        if (value4 != 1u) goto done7;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done7:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        arg4 = load<U32>(arg1, 428);
        if (arg4 != 4294967295u) {
            releasepathid(arg4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 448, 4581061541168886579ull);
    store<U64>(arg1, 440, 13804433580171146035ull);
    arg4 = arg1 + 440u;
    word0 = mathusers483(value5, arg4, 0.0f, -180.0f);
    value5 = mathusers483(word0, arg4, -180.0f, -180.0f);
    if (load<U8>(arg1, 424)) {
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done11;
        value4 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value4 - 1u));
        if (value4 != 1u) goto done11;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done11:;
        store<U8>(arg1, 424, 0u);
    }
    value4 = arg1 + 416u;
    if (!load<U8>(arg1, 432)) goto done13;
    arg4 = load<U32>(arg1, 428);
    if (arg4 == 4294967295u) {
        store<U8>(arg1, 432, 0u);
        goto done13;
    }
    releasepathid(arg4);
    store<U32>(arg1, 428, 4294967295u);
    store<U8>(arg1, 432, 0u);
    if (!(load<U8>(arg1, 424))) {
    done13:;
        owners471((arg1 + 440u), value5, 0u);
        if (!load<U8>(arg1, 424)) goto done15;
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done15;
        value6 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value6 - 1u));
        if (value6 != 1u) goto done15;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done15:;
        store<U32>(arg1, 416, load<U32>(arg1, 440));
        store<U32>(arg1, 440, 0u);
        store<U16>(value5, 412, U32(load<U16>(arg1, 444)));
        store<U8>(arg1, 424, 1u);
    }
    owners860((arg1 + 872u), value4, 2u);
    if (!load<U8>(arg1, 432)) goto done16;
    arg4 = load<U32>(arg1, 428);
    if (arg4 == 4294967295u) goto done16;
    releasepathid(arg4);
    store<U32>(arg1, 428, 4294967295u);
done16:;
    if (!load<U8>(arg1, 424)) goto done17;
    arg4 = load<U32>(arg1, 416);
    if (!arg4) goto done17;
    value5 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (value5 - 1u));
    if (value5 != 1u) goto done17;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done17:;
    if (!(U32(load<U8>(arg1, 392)) & 1u)) goto done18;
    arg4 = load<U32>(arg1, 384);
    if (!arg4) goto done18;
    freeblock(arg4);
done18:;
    if (!(U32(load<U8>(arg1, 316)) & 1u)) goto done19;
    arg4 = load<U32>(arg1, 308);
    if (!arg4) goto done19;
    freeblock(arg4);
done19:;
    if (!(U32(load<U8>(arg1, 272)) & 1u)) goto done20;
    arg4 = load<U32>(arg1, 264);
    if (!arg4) goto done20;
    freeblock(arg4);
done20:;
    store<U8>(arg1, 414, 0u);
    store<U32>(arg1, 384, (arg1 + 320u));
    store<U32>(arg1, 308, (arg1 + 276u));
    store<U64>(arg1, 388, 137438953472ull);
    store<U64>(arg1, 312, 274877906944ull);
    store<U8>(arg1, 432, 0u);
    store<U8>(arg1, 424, 0u);
    store<U16>(arg1, 412, 0u);
    store<U32>(arg1, 408, 4294967295u);
    store<U16>(arg1, 396, 0u);
    store<U64>(arg1, 268, 274877906944ull);
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 416, 0u);
    store<U64>(arg1, 400, 4ull);
    arg4 = arg1 + 8u;
    store<U32>(arg1, 264, arg4);
    store<U64>(arg1, 448, 4577458660607157862ull);
    store<U64>(arg1, 440, 13800830699609417318ull);
    word0 = arg4;
    arg4 = arg1 + 440u;
    word0 = mathusers483(word0, arg4, 0.0f, 180.0f);
    value5 = mathusers483(word0, arg4, 180.0f, 180.0f);
    if (load<U8>(arg1, 424)) {
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done22;
        value4 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value4 - 1u));
        if (value4 != 1u) goto done22;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done22:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        arg4 = load<U32>(arg1, 428);
        if (arg4 != 4294967295u) {
            releasepathid(arg4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 448, 4572054341912048435ull);
    store<U64>(arg1, 440, 13795426380914307891ull);
    arg4 = arg1 + 440u;
    word0 = mathusers483(value5, arg4, 0.0f, -180.0f);
    value5 = mathusers483(word0, arg4, -180.0f, -180.0f);
    if (load<U8>(arg1, 424)) {
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done26;
        value4 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value4 - 1u));
        if (value4 != 1u) goto done26;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done26:;
        store<U8>(arg1, 424, 0u);
    }
    value4 = arg1 + 416u;
    if (!load<U8>(arg1, 432)) goto done28;
    arg4 = load<U32>(arg1, 428);
    if (arg4 == 4294967295u) {
        store<U8>(arg1, 432, 0u);
        goto done28;
    }
    releasepathid(arg4);
    store<U32>(arg1, 428, 4294967295u);
    store<U8>(arg1, 432, 0u);
    if (!(load<U8>(arg1, 424))) {
    done28:;
        owners471((arg1 + 440u), value5, 0u);
        if (!load<U8>(arg1, 424)) goto done30;
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done30;
        value6 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value6 - 1u));
        if (value6 != 1u) goto done30;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done30:;
        store<U32>(arg1, 416, load<U32>(arg1, 440));
        store<U32>(arg1, 440, 0u);
        store<U16>(value5, 412, U32(load<U16>(arg1, 444)));
        store<U8>(arg1, 424, 1u);
    }
    owners860((arg1 + 872u), value4, 2u);
    if (!load<U8>(arg1, 432)) goto done31;
    arg4 = load<U32>(arg1, 428);
    if (arg4 == 4294967295u) goto done31;
    releasepathid(arg4);
    store<U32>(arg1, 428, 4294967295u);
done31:;
    if (!load<U8>(arg1, 424)) goto done32;
    arg4 = load<U32>(arg1, 416);
    if (!arg4) goto done32;
    value5 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (value5 - 1u));
    if (value5 != 1u) goto done32;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done32:;
    if (!(U32(load<U8>(arg1, 392)) & 1u)) goto done33;
    arg4 = load<U32>(arg1, 384);
    if (!arg4) goto done33;
    freeblock(arg4);
done33:;
    if (!(U32(load<U8>(arg1, 316)) & 1u)) goto done34;
    arg4 = load<U32>(arg1, 308);
    if (!arg4) goto done34;
    freeblock(arg4);
done34:;
    if (!(U32(load<U8>(arg1, 272)) & 1u)) goto done35;
    arg4 = load<U32>(arg1, 264);
    if (!arg4) goto done35;
    freeblock(arg4);
done35:;
    store<U8>(arg1, 414, 0u);
    store<U32>(arg1, 384, (arg1 + 320u));
    arg4 = arg1 + 308u;
    store<U32>(arg4, 0, (arg1 + 276u));
    store<U64>(arg1, 388, 137438953472ull);
    store<U64>(arg1, 312, 274877906944ull);
    store<U8>(arg1, 432, 0u);
    store<U8>(arg1, 424, 0u);
    store<U64>(arg1, 400, 4ull);
    store<U16>(arg1, 396, 0u);
    store<U64>(arg1, 268, 274877906944ull);
    store<U16>(arg1, 412, 0u);
    store<U8>(arg1, 428, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 408, 4294967295u);
    store<U32>(arg1, 408, 0u);
    store<U32>(arg1, 264, (arg1 + 8u));
    store<U64>(arg1, 440, 1065353216ull);
    value5 = arg1 + 264u;
    browserhooks395(value5, (arg1 + 440u));
    store<U8>(arg1, 904, 0u);
    browserhooks380(arg4, (arg1 + 904u));
    if (((U32(load<U8>(arg1, 412)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 412, 0u);
    }
    store<U32>(arg1, 400, 4u);
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 416);
        if (!value4) goto done38;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done38;
        indirect371((value4 + 4u));
        freeblock(value4);
    done38:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        value4 = load<U32>(arg1, 428);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 440, 4545954016777935806ull);
    recordwriters387((arg1 + 8u));
    browserhooks395(value5, (arg1 + 440u));
    store<U8>(arg1, 904, 1u);
    browserhooks380(arg4, (arg1 + 904u));
    store<U32>(arg1, 404, (load<U32>(arg1, 404) | 1u));
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 416);
        if (!value4) goto done42;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done42;
        indirect371((value4 + 4u));
        freeblock(value4);
    done42:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        value4 = load<U32>(arg1, 428);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 440, 13795502507048187774ull);
    recordwriters387((arg1 + 8u));
    browserhooks395(value5, (arg1 + 440u));
    store<U8>(arg1, 904, 1u);
    browserhooks380(arg4, (arg1 + 904u));
    store<U32>(arg1, 404, (load<U32>(arg1, 404) | 1u));
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 416);
        if (!value4) goto done46;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done46;
        indirect371((value4 + 4u));
        freeblock(value4);
    done46:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        value4 = load<U32>(arg1, 428);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 440, 4572130474488379257ull);
    recordwriters387((arg1 + 8u));
    browserhooks395(value5, (arg1 + 440u));
    store<U8>(arg1, 904, 1u);
    browserhooks380(arg4, (arg1 + 904u));
    store<U32>(arg1, 404, (load<U32>(arg1, 404) | 1u));
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 416);
        if (!value4) goto done50;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done50;
        indirect371((value4 + 4u));
        freeblock(value4);
    done50:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        value4 = load<U32>(arg1, 428);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    store<U64>(arg1, 440, 13769326066517613500ull);
    recordwriters387((arg1 + 8u));
    browserhooks395(value5, (arg1 + 440u));
    store<U8>(arg1, 904, 1u);
    browserhooks380(arg4, (arg1 + 904u));
    store<U32>(arg1, 404, (load<U32>(arg1, 404) | 1u));
    if (load<U8>(arg1, 424)) {
        value5 = load<U32>(arg1, 416);
        if (!value5) goto done54;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done54;
        indirect371((value5 + 4u));
        freeblock(value5);
    done54:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        value5 = load<U32>(arg1, 428);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    value5 = load<U32>(arg1, 312);
    if (!value5) goto done57;
    word0 = (value5 + load<U32>(arg1, 308)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done57;
    recordwriters387((arg1 + 8u));
    store<U8>(arg1, 440, 5u);
    browserhooks380(arg4, (arg1 + 440u));
done57:;
    if (load<U8>(arg1, 424)) {
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done59;
        value5 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value5 - 1u));
        if (value5 != 1u) goto done59;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done59:;
        store<U8>(arg1, 424, 0u);
    }
    if (load<U8>(arg1, 432)) {
        arg4 = load<U32>(arg1, 428);
        if (arg4 != 4294967295u) {
            releasepathid(arg4);
            store<U32>(arg1, 428, 4294967295u);
        }
        store<U8>(arg1, 432, 0u);
    }
    browserhooks403((arg1 + 440u), (arg1 + 8u), 0.10000000149011612f, 1u, 1u, 1.0f);
    if (!load<U8>(arg1, 856)) {
        owners471((arg1 + 904u), (arg1 + 440u), 0u);
        if (!load<U8>(arg1, 856)) goto done63;
        arg4 = load<U32>(arg1, 848);
        if (!arg4) goto done63;
        value5 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value5 - 1u));
        if (value5 != 1u) goto done63;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done63:;
        store<U16>(arg1, 852, U32(load<U16>(arg1, 908)));
        store<U32>(arg1, 848, load<U32>(arg1, 904));
        store<U8>(arg1, 856, 1u);
    }
    owners860((arg1 + 872u), (arg1 + 848u), 2u);
    if (!load<U8>(arg1, 864)) goto done64;
    arg4 = load<U32>(arg1, 860);
    if (arg4 == 4294967295u) goto done64;
    releasepathid(arg4);
    store<U32>(arg1, 860, 4294967295u);
done64:;
    if (!load<U8>(arg1, 856)) goto done65;
    arg4 = load<U32>(arg1, 848);
    if (!arg4) goto done65;
    value5 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (value5 - 1u));
    if (value5 != 1u) goto done65;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done65:;
    if (!(U32(load<U8>(arg1, 824)) & 1u)) goto done66;
    arg4 = load<U32>(arg1, 816);
    if (!arg4) goto done66;
    freeblock(arg4);
done66:;
    if (!(U32(load<U8>(arg1, 748)) & 1u)) goto done67;
    arg4 = load<U32>(arg1, 740);
    if (!arg4) goto done67;
    freeblock(arg4);
done67:;
    if (!(U32(load<U8>(arg1, 704)) & 1u)) goto done68;
    arg4 = load<U32>(arg1, 696);
    if (!arg4) goto done68;
    freeblock(arg4);
done68:;
    if (!load<U8>(arg1, 432)) goto done69;
    arg4 = load<U32>(arg1, 428);
    if (arg4 == 4294967295u) goto done69;
    releasepathid(arg4);
    store<U32>(arg1, 428, 4294967295u);
done69:;
    if (!load<U8>(arg1, 424)) goto done70;
    arg4 = load<U32>(arg1, 416);
    if (!arg4) goto done70;
    value5 = load<U32>(arg4, 0);
    store<U32>(arg4, 0, (value5 - 1u));
    if (value5 != 1u) goto done70;
    indirect371((arg4 + 4u));
    freeblock(arg4);
done70:;
    if (!(U32(load<U8>(arg1, 392)) & 1u)) goto done71;
    arg4 = load<U32>(arg1, 384);
    if (!arg4) goto done71;
    freeblock(arg4);
done71:;
    if (!(U32(load<U8>(arg1, 316)) & 1u)) goto done72;
    arg4 = load<U32>(arg1, 308);
    if (!arg4) goto done72;
    freeblock(arg4);
done72:;
    if (!(U32(load<U8>(arg1, 272)) & 1u)) goto done73;
    arg4 = load<U32>(arg1, 264);
    if (!arg4) goto done73;
    freeblock(arg4);
done73:;
    indirect1297((arg1 + 8u), (arg1 + 872u));
    if (load<U8>(arg1, 436)) {
        store<U64>(6554108u, 0, 274877906944ull);
        store<U32>(6554104u, 0, 6553848u);
        word0 = browserhooks502(6554104u, (arg1 + 264u));
        store<U64>(6554152u, 0, 274877906944ull);
        store<U32>(6554148u, 0, 6554116u);
        word0 = browserhooks501(6554148u, (arg1 + 308u));
        store<U64>(6554228u, 0, 137438953472ull);
        store<U32>(6554224u, 0, 6554160u);
        word0 = browserhooks500(6554224u, (arg1 + 384u));
        store<U32>(6554251u, 0, load<U32>(arg1, 411));
        store<U64>(6554244u, 0, load<U64>(arg1, 404));
        store<U64>(6554236u, 0, load<U64>(arg1, 396));
        store<U8>(6554264u, 0, 0u);
        store<U8>(6554256u, 0, 0u);
        arg4 = load<U8>(arg1, 424);
        if (arg4) {
            store<U32>(6554256u, 0, load<U32>(arg1, 416));
            store<U8>(6554264u, 0, 1u);
            store<U16>(6554260u, 0, U32(load<U16>(arg1, 420)));
            store<U32>(arg1, 416, 0u);
        }
        store<U8>(6554272u, 0, 0u);
        store<U8>(6554268u, 0, 0u);
        if (!load<U8>(arg1, 432)) {
            if (load<U8>(arg1, 436)) goto done78;
            goto done77;
        }
        store<U32>(6554268u, 0, load<U32>(arg1, 428));
        store<U8>(6554272u, 0, 1u);
        store<U32>(arg1, 428, 4294967295u);
        if (!load<U8>(arg1, 436)) goto done77;
    done78:;
        if (!arg4) goto done80;
        arg4 = load<U32>(arg1, 416);
        if (!arg4) goto done80;
        value5 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, (value5 - 1u));
        if (value5 != 1u) goto done80;
        indirect371((arg4 + 4u));
        freeblock(arg4);
    done80:;
        if (!(U32(load<U8>(arg1, 392)) & 1u)) goto done81;
        arg4 = load<U32>(arg1, 384);
        if (!arg4) goto done81;
        freeblock(arg4);
    done81:;
        if (!(U32(load<U8>(arg1, 316)) & 1u)) goto done82;
        arg4 = load<U32>(arg1, 308);
        if (!arg4) goto done82;
        freeblock(arg4);
    done82:;
        if (!(U32(load<U8>(arg1, 272)) & 1u)) goto done77;
        arg4 = load<U32>(arg1, 264);
        if (!arg4) goto done77;
        freeblock(arg4);
    done77:;
        arg4 = load<U32>(arg1, 888);
        if (arg4) {
            freeblock(arg4);
        }
        arg4 = load<U32>(arg1, 876);
        if (arg4) {
            value5 = load<U32>(arg1, 872);
            value4 = value5 + (arg4 << 3);
            do {
                arg4 = load<U32>(value5, 0);
                if (!arg4) goto done86;
                value6 = load<U32>(arg4, 0);
                store<U32>(arg4, 0, (value6 - 1u));
                if (value6 != 1u) goto done86;
                indirect371((arg4 + 4u));
                freeblock(arg4);
            done86:;
                value5 = value5 + 8u;
                word0 = value5;
            } while (word0 < value4);
        }
        if (!(U32(load<U8>(arg1, 880)) & 1u)) goto done87;
        arg4 = load<U32>(arg1, 872);
        if (!arg4) goto done87;
        freeblock(arg4);
    done87:;
        clientmem::popframe(arg1, 912);
        goto done74;
    }
    browserhooks413();
    __builtin_trap();
done74:;
    store<U8>(6554276u, 0, 1u);
branch5:;
    store<U8>(frame, 14, 51u);
    store<U8>(frame, 18, 51u);
    store<U16>(frame, 16, 13311u);
    store<U16>(frame, 12, 13311u);
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6553848u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6554236u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7187
void mathusers7187(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0, word1, word5;
    F64 value15 = 0, decimal1;
    F32 value16 = 0, value17 = 0;
    frame = clientmem::pushframe(656);
    savecanvas(load<U32>(arg2, 228));
    value13 = copymemory(((frame + 464u) | 4u), arg2, 184u);
    value16 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.46666666865348816f;
    value17 = (value16 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done2;
    }
    word0 = 0u;
done2:;
    value9 = word0;
    value17 = (value16 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done4;
    }
    word0 = 0u;
done4:;
    value11 = word0;
    value16 = (value16 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    value7 = arg1 + 56u;
    if (load<U8>(arg1, 912)) goto done9;
    owners1103(value7);
    store<U8>(arg1, 462, 0u);
    store<U32>(arg1, 432, (arg1 + 368u));
    value5 = arg1 + 356u;
    store<U32>(value5, 0, (arg1 + 324u));
    value10 = arg1 + 312u;
    store<U32>(value10, 0, value7);
    store<U16>(arg1, 460, 0u);
    store<U32>(arg1, 456, 4294967295u);
    store<U16>(arg1, 444, 0u);
    store<U64>(arg1, 436, 137438953472ull);
    store<U64>(arg1, 360, 274877906944ull);
    store<U64>(arg1, 316, 274877906944ull);
    store<U16>(arg1, 889, 0u);
    store<U32>(arg1, 868, 32u);
    store<U32>(arg1, 860, (arg1 + 796u));
    store<U32>(arg1, 792, 64u);
    store<U32>(arg1, 784, (arg1 + 752u));
    store<U32>(arg1, 748, 64u);
    value14 = arg1 + 484u;
    store<U32>(arg1, 740, value14);
    store<U8>(arg1, 480, 0u);
    store<U8>(arg1, 476, 0u);
    store<U8>(arg1, 472, 0u);
    store<U8>(arg1, 464, 0u);
    store<U64>(arg1, 448, 4ull);
    store<U8>(arg1, 888, 0u);
    store<U64>(arg1, 880, 18446744069414584320ull);
    store<U16>(arg1, 872, 0u);
    store<U32>(arg1, 864, 0u);
    store<U32>(arg1, 788, 0u);
    store<U32>(arg1, 744, 0u);
    store<U32>(arg1, 876, 4u);
    store<U8>(arg1, 912, 1u);
    store<U8>(arg1, 908, 0u);
    store<U8>(arg1, 904, 0u);
    store<U8>(arg1, 900, 0u);
    store<U8>(arg1, 892, 0u);
    word5 = load<U32>(arg1, 916);
    word5 = word5 + (U32(load<U8>(arg3, 16)) * 2873u);
    arg3 = urem(word5, 2147483647u);
    arg3 = arg3 ? arg3 : 1u;
    value3 = udiv(arg3, 44488u);
    arg3 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    arg3 = U32(U32(arg3 < value3) ? 2147483647u : 0u) + (arg3 - value3);
    value3 = udiv(arg3, 44488u);
    value6 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    value3 = U32(U32(value6 < value3) ? 2147483647u : 0u) + (value6 - value3);
    decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 14.0))));
    arg3 = udiv(value3, 44488u);
    value3 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
    arg3 = udiv(value3, 44488u);
    value6 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    arg3 = U32(U32(value6 < arg3) ? 2147483647u : 0u) + (value6 - arg3);
    decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 0.0))));
    value3 = load<U32>(arg1, 360);
    if (!value3) goto done11;
    word0 = (value3 + load<U32>(value5, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done11;
    value3 = load<U32>(arg1, 316);
    if (!value3) goto done8;
    word0 = (load<U32>(value10, 0) + (value3 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(frame, 32));
    goto done10;
done11:;
    store<U32>(arg1, 456, load<U32>(arg1, 316));
    browserhooks395(value10, (frame + 32u));
    store<U8>(frame, 655, 0u);
    browserhooks380(value5, (frame + 655u));
    if (((U32(load<U8>(arg1, 460)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 460, 0u);
    }
    store<U32>(arg1, 448, 4u);
done10:;
    if (load<U8>(arg1, 472)) {
        value3 = load<U32>(arg1, 464);
        if (!value3) goto done14;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done14;
        indirect371((value3 + 4u));
        freeblock(value3);
    done14:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        value3 = load<U32>(arg1, 476);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    value6 = 1u;
    do {
        value3 = udiv(arg3, 44488u);
        arg3 = (arg3 + (value3 * 4294922808u)) * 48271u;
        value3 = value3 * 3399u;
        arg3 = U32(U32(arg3 < value3) ? 2147483647u : 0u) + (arg3 - value3);
        value3 = udiv(arg3, 44488u);
        value8 = ((value3 * 4294922808u) + arg3) * 48271u;
        value3 = value3 * 3399u;
        value3 = U32(U32(value8 < value3) ? 2147483647u : 0u) + (value8 - value3);
        decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
        value16 = F32(((F64(value6) * 6.283185307179586) / 5.0));
        store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((cosinef(value16) * 14.0f)))))));
        arg3 = udiv(value3, 44488u);
        value3 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
        arg3 = udiv(value3, 44488u);
        value8 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value8 < arg3) ? 2147483647u : 0u) + (value8 - arg3);
        decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((sinef(value16) * 14.0f)))))));
        recordwriters387(value7);
        browserhooks395(value10, (frame + 32u));
        store<U8>(frame, 655, 1u);
        browserhooks380(value5, (frame + 655u));
        store<U32>(arg1, 452, (load<U32>(arg1, 452) | 1u));
        if (load<U8>(arg1, 472)) {
            value3 = load<U32>(arg1, 464);
            if (!value3) goto done19;
            value8 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value8 - 1u));
            if (value8 != 1u) goto done19;
            indirect371((value3 + 4u));
            freeblock(value3);
        done19:;
            store<U8>(arg1, 472, 0u);
        }
        if (load<U8>(arg1, 480)) {
            value3 = load<U32>(arg1, 476);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 476, 4294967295u);
            }
            store<U8>(arg1, 480, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != 5u);
    arg3 = load<U32>(arg1, 360);
    if (!arg3) goto done22;
    word0 = (arg3 + load<U32>(value5, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done22;
    recordwriters387(value7);
    store<U8>(frame, 32, 5u);
    browserhooks380(value5, (frame + 32u));
done22:;
    if (load<U8>(arg1, 472)) {
        arg3 = load<U32>(arg1, 464);
        if (!arg3) goto done24;
        value5 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value5 - 1u));
        if (value5 != 1u) goto done24;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done24:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        arg3 = load<U32>(arg1, 476);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    arg3 = frame + 32u;
    browserhooks403(arg3, value7, 3.0f, 1u, 1u, 1.0f);
    word0 = owners516(value14, arg3);
    if (!load<U8>(frame, 456)) goto done27;
    arg3 = load<U32>(frame, 452);
    if (arg3 == 4294967295u) goto done27;
    releasepathid(arg3);
    store<U32>(frame, 452, 4294967295u);
done27:;
    if (!load<U8>(frame, 448)) goto done28;
    arg3 = load<U32>(frame, 440);
    if (!arg3) goto done28;
    value5 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value5 - 1u));
    if (value5 != 1u) goto done28;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done28:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done29;
    arg3 = load<U32>(frame, 408);
    if (!arg3) goto done29;
    freeblock(arg3);
done29:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done30;
    arg3 = load<U32>(frame, 332);
    if (!arg3) goto done30;
    freeblock(arg3);
done30:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done9;
    arg3 = load<U32>(frame, 288);
    if (!arg3) goto done9;
    freeblock(arg3);
done9:;
    store<U8>(frame, 14, value9);
    store<U8>(frame, 25, value11);
    store<U8>(frame, 24, value12);
    store<U8>(frame, 26, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(value7);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 444)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done32;
    }
    word1 = 0u;
done32:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done34;
    }
    word1 = 0u;
done34:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done36;
    }
    word1 = 0u;
done36:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382((arg1 + 484u));
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 872)));
    }
    arg1 = copymemory(arg2, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 656);
    return;
done8:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7201
void mathusers7201(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, real1;
    F64 value16 = 0, value17 = 0, decimal1;
    frame = clientmem::pushframe(240);
    savecanvas(load<U32>(arg2, 228));
    value7 = copymemory(((frame + 48u) | 4u), arg2, 184u);
    if (!load<U8>(arg3, 12)) {
        value8 = load<F32>(arg1, 56);
        store<U8>(arg2, 48, 1u);
        value10 = load<F32>(arg2, 16);
        value11 = load<F32>(arg2, 0);
        value12 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value10 + ((value11 * 0.0f) + (value12 * 0.0f))));
        value9 = load<F32>(arg2, 20);
        value13 = load<F32>(arg2, 4);
        value14 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value9 + ((value13 * 0.0f) + (value14 * 0.0f))));
        value16 = F64(value8);
        value17 = trigsine(value16);
        value15 = value9 * 0.0f;
        value8 = F32(trigcosine(value16));
        value9 = F32(value17);
        store<F32>(arg2, 12, (value15 + ((value14 * value8) - (value13 * value9))));
        value10 = value10 * 0.0f;
        store<F32>(arg2, 8, (value10 + ((value12 * value8) - (value11 * value9))));
        store<F32>(arg2, 4, (value15 + ((value13 * value8) + (value14 * value9))));
        store<F32>(arg2, 0, (value10 + ((value11 * value8) + (value12 * value9))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 0.7) / 1000.0;
        store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    }
    if (!(U32(load<U8>(6378176u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6378148u, 0, 4294967295u);
        store<U32>(6378124u, 0, 6378060u);
        store<U32>(6378048u, 0, 6378016u);
        store<U32>(6378004u, 0, 6377748u);
        store<U64>(6378140u, 0, 4ull);
        store<U64>(6378128u, 0, 137438953472ull);
        store<U64>(6378052u, 0, 274877906944ull);
        store<U64>(6378008u, 0, 274877906944ull);
        store<U8>(6378154u, 0, 0u);
        store<U16>(6378136u, 0, 0u);
        store<U16>(6378152u, 0, 0u);
        store<U8>(6378172u, 0, 0u);
        store<U8>(6378168u, 0, 0u);
        store<U8>(6378164u, 0, 0u);
        store<U8>(6378156u, 0, 0u);
        store<U32>(6378148u, 0, 0u);
        store<U64>(arg1, 0, 1097859072ull);
        browserhooks395(6378004u, arg1);
        store<U8>(arg1, 13, 0u);
        browserhooks380(6378048u, (arg1 + 13u));
        if (((U32(load<U8>(6378152u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6378152u, 0, 0u);
        }
        store<U32>(6378140u, 0, 4u);
        if (load<U8>(6378164u, 0)) {
            value3 = load<U32>(6378156u, 0);
            word0 = value3;
            if (!word0) goto done6;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done6;
            indirect371((value3 + 4u));
            freeblock(value3);
        done6:;
            store<U8>(6378164u, 0, 0u);
        }
        value3 = 1u;
        if (load<U8>(6378172u, 0)) {
            value5 = load<U32>(6378168u, 0);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6378168u, 0, 4294967295u);
            }
            store<U8>(6378172u, 0, 0u);
        }
        do {
            recordwriters387(6377748u);
            value5 = browserhooks421(6378004u, 2u);
            value8 = F32(((F64(value3) * 6.283185307179586) * 0.125));
            value9 = sinef(value8) * 15.0f;
            store<F32>(value5, 12, value9);
            value8 = cosinef(value8) * 15.0f;
            store<F32>(value5, 8, value8);
            real1 = value9;
            value9 = F32((((F64((value3 - 1u))) * 6.283185307179586) * 0.125));
            store<F32>(value5, 4, (F32(((F64((real1 + (sinef(value9) * 15.0f)))) * 0.4))));
            store<F32>(value5, 0, (F32(((F64((value8 + (cosinef(value9) * 15.0f)))) * 0.4))));
            store<U8>(arg1, 15, 2u);
            browserhooks380(6378048u, (arg1 + 15u));
            store<U32>(6378144u, 0, (load<U32>(6378144u, 0) | 2u));
            if (load<U8>(6378164u, 0)) {
                value5 = load<U32>(6378156u, 0);
                if (!value5) goto done11;
                value6 = load<U32>(value5, 0);
                store<U32>(value5, 0, (value6 - 1u));
                if (value6 != 1u) goto done11;
                indirect371((value5 + 4u));
                freeblock(value5);
            done11:;
                store<U8>(6378164u, 0, 0u);
            }
            if (load<U8>(6378172u, 0)) {
                value5 = load<U32>(6378168u, 0);
                if (value5 != 4294967295u) {
                    releasepathid(value5);
                    store<U32>(6378168u, 0, 4294967295u);
                }
                store<U8>(6378172u, 0, 0u);
            }
            ++value3;
            word0 = value3;
        } while (word0 != 9u);
        value3 = load<U32>(6378052u, 0);
        word0 = value3;
        if (!word0) goto done14;
        word0 = (value3 + load<U32>(6378048u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done14;
        recordwriters387(6377748u);
        store<U8>(arg1, 14, 5u);
        browserhooks380(6378048u, (arg1 + 14u));
    done14:;
        if (load<U8>(6378164u, 0)) {
            value3 = load<U32>(6378156u, 0);
            word0 = value3;
            if (!word0) goto done16;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done16;
            indirect371((value3 + 4u));
            freeblock(value3);
        done16:;
            store<U8>(6378164u, 0, 0u);
        }
        if (load<U8>(6378172u, 0)) {
            value3 = load<U32>(6378168u, 0);
            word0 = value3;
            if (word0 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6378168u, 0, 4294967295u);
            }
            store<U8>(6378172u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6378176u, 0, 1u);
    }
    if (!(U32(load<U8>(6378608u, 0)) & 1u)) {
        browserhooks403(6378180u, 6377748u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6378608u, 0, 1u);
    }
    value3 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value8 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value9 = ((value8 * 0.37254902720451355f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done20;
    }
    word1 = 0u;
done20:;
    arg1 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value9 = ((value8 * 0.7803921699523926f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done22;
    }
    word1 = 0u;
done22:;
    value3 = word1;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value8 = ((value8 * 0.21960784494876862f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done24;
    }
    word1 = 0u;
done24:;
    value5 = word1;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, arg1);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 20u));
    value6 = owners382(6377748u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6378136u, 0)));
    }
    word0 = frame;
    value16 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done27;
    }
    word1 = 0u;
done27:;
    arg1 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6378180u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6378568u, 0)));
    }
    arg1 = U32(load<U8>(arg3, 8));
    value3 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 10));
    arg3 = U32(load<U8>(arg3, 11));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 8.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = frame;
    value8 = 1.0f - (F32((F64(arg3) / 255.0)));
    value9 = ((value8 * 0.5607843399047852f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done34;
    }
    word1 = 0u;
done34:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value9 = ((value8 * 0.8392156958580017f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done36;
    }
    word1 = 0u;
done36:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value8 = ((value8 * 0.45490196347236633f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done38;
    }
    word1 = 0u;
done38:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value7, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 240);
}

// 原函式 7222
void mathusers7222(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    F64 value7 = 0;
    F32 value8 = 0, value9 = 0;
    arg1 = clientmem::pushframe(32);
    if (!(U32(load<U8>(6381280u, 0)) & 1u)) {
        frame = clientmem::pushframe(16);
        store<U32>(6381252u, 0, 4294967295u);
        store<U32>(6381228u, 0, 6381164u);
        store<U32>(6381152u, 0, 6381120u);
        store<U32>(6381108u, 0, 6380852u);
        store<U64>(6381244u, 0, 4ull);
        store<U64>(6381232u, 0, 137438953472ull);
        store<U64>(6381156u, 0, 274877906944ull);
        store<U64>(6381112u, 0, 274877906944ull);
        store<U8>(6381258u, 0, 0u);
        store<U16>(6381240u, 0, 0u);
        store<U16>(6381256u, 0, 0u);
        store<U8>(6381276u, 0, 0u);
        store<U8>(6381272u, 0, 0u);
        store<U8>(6381268u, 0, 0u);
        store<U8>(6381260u, 0, 0u);
        store<U32>(6381252u, 0, 0u);
        store<U64>(frame, 0, 1093664768ull);
        browserhooks395(6381108u, frame);
        store<U8>(frame, 13, 0u);
        browserhooks380(6381152u, (frame + 13u));
        if (((U32(load<U8>(6381256u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6381256u, 0, 0u);
        }
        store<U32>(6381244u, 0, 4u);
        if (load<U8>(6381268u, 0)) {
            value3 = load<U32>(6381260u, 0);
            if (!value3) goto done5;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done5;
            indirect371((value3 + 4u));
            freeblock(value3);
        done5:;
            store<U8>(6381268u, 0, 0u);
        }
        value5 = 1u;
        if (load<U8>(6381276u, 0)) {
            value3 = load<U32>(6381272u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6381272u, 0, 4294967295u);
            }
            store<U8>(6381276u, 0, 0u);
        }
        do {
            recordwriters387(6380852u);
            value3 = browserhooks421(6381108u, 2u);
            value7 = F64(S32(value5));
            value8 = F32(((value7 * 6.283185307179586) / 6.0));
            store<F32>(value3, 12, (sinef(value8) * 11.0f));
            store<F32>(value3, 8, (cosinef(value8) * 11.0f));
            value8 = F32((((value7 + -0.5) * 6.283185307179586) / 6.0));
            store<F32>(value3, 4, (sinef(value8) * 11.550000190734863f));
            store<F32>(value3, 0, (cosinef(value8) * 11.550000190734863f));
            store<U8>(frame, 15, 2u);
            browserhooks380(6381152u, (frame + 15u));
            store<U32>(6381248u, 0, (load<U32>(6381248u, 0) | 2u));
            if (load<U8>(6381268u, 0)) {
                value3 = load<U32>(6381260u, 0);
                if (!value3) goto done10;
                value6 = load<U32>(value3, 0);
                store<U32>(value3, 0, (value6 - 1u));
                if (value6 != 1u) goto done10;
                indirect371((value3 + 4u));
                freeblock(value3);
            done10:;
                store<U8>(6381268u, 0, 0u);
            }
            if (load<U8>(6381276u, 0)) {
                value3 = load<U32>(6381272u, 0);
                if (value3 != 4294967295u) {
                    releasepathid(value3);
                    store<U32>(6381272u, 0, 4294967295u);
                }
                store<U8>(6381276u, 0, 0u);
            }
            ++value5;
            word0 = value5;
        } while (word0 != 7u);
        value3 = load<U32>(6381156u, 0);
        if (!value3) goto done13;
        word0 = (value3 + load<U32>(6381152u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done13;
        recordwriters387(6380852u);
        store<U8>(frame, 14, 5u);
        browserhooks380(6381152u, (frame + 14u));
    done13:;
        if (load<U8>(6381268u, 0)) {
            value3 = load<U32>(6381260u, 0);
            if (!value3) goto done15;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done15;
            indirect371((value3 + 4u));
            freeblock(value3);
        done15:;
            store<U8>(6381268u, 0, 0u);
        }
        if (load<U8>(6381276u, 0)) {
            value3 = load<U32>(6381272u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6381272u, 0, 4294967295u);
            }
            store<U8>(6381276u, 0, 0u);
        }
        clientmem::popframe(frame, 16);
        store<U8>(6381280u, 0, 1u);
    }
    if (!(U32(load<U8>(6381712u, 0)) & 1u)) {
        browserhooks403(6381284u, 6380852u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6381712u, 0, 1u);
    }
    frame = U32(load<U8>(arg3, 9));
    value3 = U32(load<U8>(arg3, 8));
    word0 = arg1;
    value8 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value9 = ((value8 * 0.18431372940540314f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done19;
    }
    word1 = 0u;
done19:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value9 = ((value8 * 0.8117647171020508f) + (F32((F64(frame) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done21;
    }
    word1 = 0u;
done21:;
    frame = word1;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value8 = ((value8 * 0.9686274528503418f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done23;
    }
    word1 = 0u;
done23:;
    value3 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    value5 = owners382(6380852u);
    word0 = value5;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6381240u, 0)));
    }
    word0 = arg1;
    value7 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done26;
    }
    word1 = 0u;
done26:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = arg1;
    value7 = (__builtin_sqrt((F64(frame) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 17, word1);
    word0 = arg1;
    value7 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done30;
    }
    word1 = 0u;
done30:;
    store<U8>(word0, 16, word1);
    store<U8>(arg1, 18, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    arg3 = owners382(6381284u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6381672u, 0)));
    }
    clientmem::popframe(arg1, 32);
}

// 原函式 7226
void mathusers7226(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0, word1, word5;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0;
    F64 value23 = 0, decimal1;
    frame = clientmem::pushframe(656);
    savecanvas(load<U32>(arg2, 228));
    value13 = copymemory(((frame + 464u) | 4u), arg2, 184u);
    value15 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value16 = (value15 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done2;
    }
    word0 = 0u;
done2:;
    value9 = word0;
    value16 = (value15 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done4;
    }
    word0 = 0u;
done4:;
    value11 = word0;
    value15 = (value15 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done8;
        value17 = load<F32>(arg2, 16);
        value15 = load<F32>(arg2, 0);
        value16 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value17 + ((value15 * 0.0f) + (value16 * 0.0f))));
        value17 = value17 * 0.0f;
        store<F32>(arg2, 8, (value17 + ((value15 * -0.6442176699638367f) + (value16 * 0.7648422122001648f))));
        store<F32>(arg2, 0, (value17 + ((value15 * 0.7648422122001648f) + (value16 * 0.6442176699638367f))));
        value17 = load<F32>(arg2, 20);
        value15 = load<F32>(arg2, 4);
        value16 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value17 + ((value15 * 0.0f) + (value16 * 0.0f))));
        value17 = value17 * 0.0f;
        store<F32>(arg2, 12, (value17 + ((value15 * -0.6442176699638367f) + (value16 * 0.7648422122001648f))));
        store<F32>(arg2, 4, (value17 + ((value15 * 0.7648422122001648f) + (value16 * 0.6442176699638367f))));
        goto done9;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value15 = F32((decimal1 + F64(load<F32>(arg1, 920))));
    store<F32>(arg1, 920, value15);
    value16 = load<F32>(arg2, 20);
    value17 = load<F32>(arg2, 4);
    value19 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value16 + ((value17 * 0.0f) + (value19 * 0.0f))));
    value18 = load<F32>(arg2, 16);
    value20 = load<F32>(arg2, 0);
    value21 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value18 + ((value20 * 0.0f) + (value21 * 0.0f))));
    value22 = value16 * 0.0f;
    value23 = F64(value15);
    value15 = F32(trigcosine(value23));
    value16 = F32(trigsine(value23));
    store<F32>(arg2, 12, (value22 + ((value19 * value15) - (value17 * value16))));
    value18 = value18 * 0.0f;
    store<F32>(arg2, 8, (value18 + ((value21 * value15) - (value20 * value16))));
    store<F32>(arg2, 4, (value22 + ((value17 * value15) + (value19 * value16))));
    store<F32>(arg2, 0, (value18 + ((value20 * value15) + (value21 * value16))));
done9:;
    store<U8>(arg2, 48, 1u);
done8:;
    value7 = arg1 + 56u;
    if (load<U8>(arg1, 912)) goto done12;
    owners1103(value7);
    store<U8>(arg1, 462, 0u);
    store<U32>(arg1, 432, (arg1 + 368u));
    value5 = arg1 + 356u;
    store<U32>(value5, 0, (arg1 + 324u));
    value10 = arg1 + 312u;
    store<U32>(value10, 0, value7);
    store<U16>(arg1, 460, 0u);
    store<U32>(arg1, 456, 4294967295u);
    store<U16>(arg1, 444, 0u);
    store<U64>(arg1, 436, 137438953472ull);
    store<U64>(arg1, 360, 274877906944ull);
    store<U64>(arg1, 316, 274877906944ull);
    store<U16>(arg1, 889, 0u);
    store<U32>(arg1, 868, 32u);
    store<U32>(arg1, 860, (arg1 + 796u));
    store<U32>(arg1, 792, 64u);
    store<U32>(arg1, 784, (arg1 + 752u));
    store<U32>(arg1, 748, 64u);
    value14 = arg1 + 484u;
    store<U32>(arg1, 740, value14);
    store<U8>(arg1, 480, 0u);
    store<U8>(arg1, 476, 0u);
    store<U8>(arg1, 472, 0u);
    store<U8>(arg1, 464, 0u);
    store<U64>(arg1, 448, 4ull);
    store<U8>(arg1, 888, 0u);
    store<U64>(arg1, 880, 18446744069414584320ull);
    store<U16>(arg1, 872, 0u);
    store<U32>(arg1, 864, 0u);
    store<U32>(arg1, 788, 0u);
    store<U32>(arg1, 744, 0u);
    store<U32>(arg1, 876, 4u);
    store<U8>(arg1, 912, 1u);
    store<U8>(arg1, 908, 0u);
    store<U8>(arg1, 904, 0u);
    store<U8>(arg1, 900, 0u);
    store<U8>(arg1, 892, 0u);
    word5 = load<U32>(arg1, 916);
    arg3 = urem(word5, 2147483647u);
    arg3 = arg3 ? arg3 : 1u;
    value3 = udiv(arg3, 44488u);
    arg3 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    arg3 = U32(U32(arg3 < value3) ? 2147483647u : 0u) + (arg3 - value3);
    value3 = udiv(arg3, 44488u);
    value6 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    value3 = U32(U32(value6 < value3) ? 2147483647u : 0u) + (value6 - value3);
    decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 12.0))));
    arg3 = udiv(value3, 44488u);
    value3 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
    arg3 = udiv(value3, 44488u);
    value6 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    arg3 = U32(U32(value6 < arg3) ? 2147483647u : 0u) + (value6 - arg3);
    decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 0.0))));
    value3 = load<U32>(arg1, 360);
    if (!value3) goto done14;
    word0 = (value3 + load<U32>(value5, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done14;
    value3 = load<U32>(arg1, 316);
    if (!value3) goto done11;
    word0 = (load<U32>(value10, 0) + (value3 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(frame, 32));
    goto done13;
done14:;
    store<U32>(arg1, 456, load<U32>(arg1, 316));
    browserhooks395(value10, (frame + 32u));
    store<U8>(frame, 655, 0u);
    browserhooks380(value5, (frame + 655u));
    if (((U32(load<U8>(arg1, 460)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 460, 0u);
    }
    store<U32>(arg1, 448, 4u);
done13:;
    if (load<U8>(arg1, 472)) {
        value3 = load<U32>(arg1, 464);
        if (!value3) goto done17;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done17;
        indirect371((value3 + 4u));
        freeblock(value3);
    done17:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        value3 = load<U32>(arg1, 476);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    value6 = 1u;
    do {
        value3 = udiv(arg3, 44488u);
        arg3 = (arg3 + (value3 * 4294922808u)) * 48271u;
        value3 = value3 * 3399u;
        arg3 = U32(U32(arg3 < value3) ? 2147483647u : 0u) + (arg3 - value3);
        value3 = udiv(arg3, 44488u);
        value8 = ((value3 * 4294922808u) + arg3) * 48271u;
        value3 = value3 * 3399u;
        value3 = U32(U32(value8 < value3) ? 2147483647u : 0u) + (value8 - value3);
        decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
        value15 = F32(((F64(value6) * 6.283185307179586) / 7.0));
        store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((cosinef(value15) * 12.0f)))))));
        arg3 = udiv(value3, 44488u);
        value3 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
        arg3 = udiv(value3, 44488u);
        value8 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value8 < arg3) ? 2147483647u : 0u) + (value8 - arg3);
        decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((sinef(value15) * 12.0f)))))));
        recordwriters387(value7);
        browserhooks395(value10, (frame + 32u));
        store<U8>(frame, 655, 1u);
        browserhooks380(value5, (frame + 655u));
        store<U32>(arg1, 452, (load<U32>(arg1, 452) | 1u));
        if (load<U8>(arg1, 472)) {
            value3 = load<U32>(arg1, 464);
            if (!value3) goto done22;
            value8 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value8 - 1u));
            if (value8 != 1u) goto done22;
            indirect371((value3 + 4u));
            freeblock(value3);
        done22:;
            store<U8>(arg1, 472, 0u);
        }
        if (load<U8>(arg1, 480)) {
            value3 = load<U32>(arg1, 476);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 476, 4294967295u);
            }
            store<U8>(arg1, 480, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != 7u);
    arg3 = load<U32>(arg1, 360);
    if (!arg3) goto done25;
    word0 = (arg3 + load<U32>(value5, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done25;
    recordwriters387(value7);
    store<U8>(frame, 32, 5u);
    browserhooks380(value5, (frame + 32u));
done25:;
    if (load<U8>(arg1, 472)) {
        arg3 = load<U32>(arg1, 464);
        if (!arg3) goto done27;
        value5 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value5 - 1u));
        if (value5 != 1u) goto done27;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done27:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        arg3 = load<U32>(arg1, 476);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    arg3 = frame + 32u;
    browserhooks403(arg3, value7, 3.0f, 1u, 1u, 1.0f);
    word0 = owners516(value14, arg3);
    if (!load<U8>(frame, 456)) goto done30;
    arg3 = load<U32>(frame, 452);
    if (arg3 == 4294967295u) goto done30;
    releasepathid(arg3);
    store<U32>(frame, 452, 4294967295u);
done30:;
    if (!load<U8>(frame, 448)) goto done31;
    arg3 = load<U32>(frame, 440);
    if (!arg3) goto done31;
    value5 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value5 - 1u));
    if (value5 != 1u) goto done31;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done31:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done32;
    arg3 = load<U32>(frame, 408);
    if (!arg3) goto done32;
    freeblock(arg3);
done32:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done33;
    arg3 = load<U32>(frame, 332);
    if (!arg3) goto done33;
    freeblock(arg3);
done33:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done12;
    arg3 = load<U32>(frame, 288);
    if (!arg3) goto done12;
    freeblock(arg3);
done12:;
    store<U8>(frame, 14, value9);
    store<U8>(frame, 25, value11);
    store<U8>(frame, 24, value12);
    store<U8>(frame, 26, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(value7);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 444)));
    }
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done35;
    }
    word1 = 0u;
done35:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done39;
    }
    word1 = 0u;
done39:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382((arg1 + 484u));
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 872)));
    }
    arg1 = copymemory(arg2, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 656);
    return;
done11:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7233
void mathusers7233(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    F64 value17 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value16 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done2;
    }
    word0 = 0u;
done2:;
    value12 = word0;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    value14 = word0;
    value3 = (value3 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value15 = word0;
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * -0.6442176699638367f) + (value3 * 0.7648422122001648f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.7648422122001648f) + (value3 * 0.6442176699638367f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * -0.6442176699638367f) + (value4 * 0.7648422122001648f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.7648422122001648f) + (value4 * 0.6442176699638367f))));
            goto done8;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * 6.123234e-17f) - value4)));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) + value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 + value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + ((value4 * 6.123234e-17f) - value3)));
        goto done8;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value7 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value4 * 0.0f;
    value17 = F64(value3);
    value3 = F32(trigcosine(value17));
    value4 = F32(trigsine(value17));
    store<F32>(arg2, 12, (value10 + ((value6 * value3) - (value5 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value9 * value3) - (value8 * value4))));
    store<F32>(arg2, 4, (value10 + ((value5 * value3) + (value6 * value4))));
    store<F32>(arg2, 0, (value7 + ((value8 * value3) + (value9 * value4))));
done8:;
    store<U8>(arg2, 48, 1u);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (!(U32(load<U8>(6384752u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6384724u, 0, 4294967295u);
        store<U32>(6384700u, 0, 6384636u);
        store<U32>(6384624u, 0, 6384592u);
        store<U32>(6384580u, 0, 6384324u);
        store<U64>(6384716u, 0, 4ull);
        store<U64>(6384704u, 0, 137438953472ull);
        store<U64>(6384628u, 0, 274877906944ull);
        store<U64>(6384584u, 0, 274877906944ull);
        store<U8>(6384730u, 0, 0u);
        store<U16>(6384712u, 0, 0u);
        store<U16>(6384728u, 0, 0u);
        store<U8>(6384748u, 0, 0u);
        store<U8>(6384744u, 0, 0u);
        store<U8>(6384740u, 0, 0u);
        store<U8>(6384732u, 0, 0u);
        store<U32>(6384724u, 0, 0u);
        store<U64>(arg1, 0, 3238002688ull);
        browserhooks395(6384580u, arg1);
        store<U8>(arg1, 14, 0u);
        browserhooks380(6384624u, (arg1 + 14u));
        if (((U32(load<U8>(6384728u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6384728u, 0, 0u);
        }
        store<U32>(6384716u, 0, 4u);
        if (load<U8>(6384740u, 0)) {
            arg3 = load<U32>(6384732u, 0);
            if (!arg3) goto done15;
            value13 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value13 - 1u));
            if (value13 != 1u) goto done15;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done15:;
            store<U8>(6384740u, 0, 0u);
        }
        if (load<U8>(6384748u, 0)) {
            arg3 = load<U32>(6384744u, 0);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6384744u, 0, 4294967295u);
            }
            store<U8>(6384748u, 0, 0u);
        }
        recordwriters387(6384324u);
        arg3 = browserhooks421(6384580u, 2u);
        store<U64>(arg3, 8, 1090519040ull);
        store<U64>(arg3, 0, 13853072453791645696ull);
        store<U8>(arg1, 15, 2u);
        browserhooks380(6384624u, (arg1 + 15u));
        store<U32>(6384720u, 0, (load<U32>(6384720u, 0) | 2u));
        if (load<U8>(6384740u, 0)) {
            arg3 = load<U32>(6384732u, 0);
            if (!arg3) goto done19;
            value13 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value13 - 1u));
            if (value13 != 1u) goto done19;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done19:;
            store<U8>(6384740u, 0, 0u);
        }
        if (load<U8>(6384748u, 0)) {
            arg3 = load<U32>(6384744u, 0);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6384744u, 0, 4294967295u);
            }
            store<U8>(6384748u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6384752u, 0, 1u);
    }
    if (!(U32(load<U8>(6385184u, 0)) & 1u)) {
        browserhooks403(6384756u, 6384324u, 10.0f, 1u, 1u, 1.0f);
        store<U8>(6385184u, 0, 1u);
    }
    if (!(U32(load<U8>(6385616u, 0)) & 1u)) {
        browserhooks403(6385188u, 6384324u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6385616u, 0, 1u);
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done24;
    }
    word1 = 0u;
done24:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done26;
    }
    word1 = 0u;
done26:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6384756u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6385144u, 0)));
    }
    store<U8>(frame, 10, value12);
    store<U8>(frame, 17, value14);
    store<U8>(frame, 16, value15);
    store<U8>(frame, 18, value12);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6385188u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6385576u, 0)));
    }
    arg1 = copymemory(arg2, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7236
void mathusers7236(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 frame = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1;
    F64 value21 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value20 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value3 = (value4 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done2;
    }
    word0 = 0u;
done2:;
    value18 = word0;
    value3 = ((value4 * 0.09803921729326248f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    value17 = word0;
    value4 = ((value4 * 0.8941176533699036f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value19 = word0;
    if (load<U8>(arg3, 12)) {
        value4 = load<F32>(arg2, 8);
        value3 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) >= 2u) {
            value6 = load<F32>(arg2, 20);
            value7 = load<F32>(arg2, 12);
            value5 = load<F32>(arg2, 4);
            value12 = load<F32>(arg2, 16);
            goto done8;
        }
        value6 = load<F32>(arg2, 16);
        value12 = value6 + ((value3 * 0.0f) + (value4 * 0.0f));
        value9 = value3 * -0.6442176699638367f;
        value10 = value6 * 0.0f;
        value3 = value10 + ((value3 * 0.7648422122001648f) + (value4 * 0.6442176699638367f));
        value7 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 12);
        value6 = value7 + ((value5 * 0.0f) + (value8 * 0.0f));
        value11 = value7 * 0.0f;
        value7 = value11 + ((value5 * -0.6442176699638367f) + (value8 * 0.7648422122001648f));
        value5 = value11 + ((value5 * 0.7648422122001648f) + (value8 * 0.6442176699638367f));
        value4 = value10 + (value9 + (value4 * 0.7648422122001648f));
        goto done8;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value4 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value4);
    value3 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    value6 = value3 + ((value5 * 0.0f) + (value9 * 0.0f));
    value13 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value11 = load<F32>(arg2, 8);
    value12 = value13 + ((value10 * 0.0f) + (value11 * 0.0f));
    value14 = value3 * 0.0f;
    value21 = F64(value4);
    value3 = F32(trigcosine(value21));
    value8 = F32(trigsine(value21));
    value7 = value14 + ((value9 * value3) - (value5 * value8));
    value13 = value13 * 0.0f;
    value4 = value13 + ((value11 * value3) - (value10 * value8));
    value5 = value14 + ((value5 * value3) + (value9 * value8));
    value3 = value13 + ((value10 * value3) + (value11 * value8));
done8:;
    store<U8>(arg2, 48, 1u);
    value8 = value5 * 0.0f;
    value9 = value7 * 0.0f;
    store<F32>(arg2, 20, (value6 + (value8 + value9)));
    value10 = value3 * 0.0f;
    value11 = value4 * 0.0f;
    store<F32>(arg2, 16, (value12 + (value10 + value11)));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value8 + (value7 * 1.7000000476837158f))));
    value7 = value12 * 0.0f;
    store<F32>(arg2, 8, (value7 + (value10 + (value4 * 1.7000000476837158f))));
    store<F32>(arg2, 4, (value6 + ((value5 * 1.7000000476837158f) + value9)));
    store<F32>(arg2, 0, (value7 + ((value3 * 1.7000000476837158f) + value11)));
    if (!(!(U32(load<U8>(6386048u, 0)) & 1u))) goto branch11;
    arg1 = clientmem::pushframe(16);
    store<U32>(6386020u, 0, 4294967295u);
    store<U32>(6385996u, 0, 6385932u);
    store<U32>(6385920u, 0, 6385888u);
    store<U32>(6385876u, 0, 6385620u);
    store<U64>(6386012u, 0, 4ull);
    store<U64>(6386000u, 0, 137438953472ull);
    store<U64>(6385924u, 0, 274877906944ull);
    store<U64>(6385880u, 0, 274877906944ull);
    store<U8>(6386026u, 0, 0u);
    store<U16>(6386008u, 0, 0u);
    store<U16>(6386024u, 0, 0u);
    store<U8>(6386044u, 0, 0u);
    store<U8>(6386040u, 0, 0u);
    store<U8>(6386036u, 0, 0u);
    store<U8>(6386028u, 0, 0u);
    store<U32>(6386020u, 0, 0u);
    store<U64>(arg1, 0, 4683743615697027072ull);
    browserhooks395(6385876u, arg1);
    store<U8>(arg1, 11, 0u);
    browserhooks380(6385920u, (arg1 + 11u));
    if (((U32(load<U8>(6386024u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6386024u, 0, 0u);
    }
    store<U32>(6386012u, 0, 4u);
    if (load<U8>(6386036u, 0)) {
        arg3 = load<U32>(6386028u, 0);
        if (!arg3) goto done14;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 - 1u));
        if (value16 != 1u) goto done14;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done14:;
        store<U8>(6386036u, 0, 0u);
    }
    if (load<U8>(6386044u, 0)) {
        arg3 = load<U32>(6386040u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6386040u, 0, 4294967295u);
        }
        store<U8>(6386044u, 0, 0u);
    }
    recordwriters387(6385620u);
    arg3 = browserhooks421(6385876u, 2u);
    store<U64>(arg3, 8, 13907115649320091648ull);
    store<U64>(arg3, 0, 13907115652565434368ull);
    store<U8>(arg1, 12, 2u);
    browserhooks380(6385920u, (arg1 + 12u));
    store<U32>(6386016u, 0, (load<U32>(6386016u, 0) | 2u));
    if (load<U8>(6386036u, 0)) {
        arg3 = load<U32>(6386028u, 0);
        if (!arg3) goto done18;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 - 1u));
        if (value16 != 1u) goto done18;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done18:;
        store<U8>(6386036u, 0, 0u);
    }
    if (load<U8>(6386044u, 0)) {
        arg3 = load<U32>(6386040u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6386040u, 0, 4294967295u);
        }
        store<U8>(6386044u, 0, 0u);
    }
    recordwriters387(6385620u);
    arg3 = browserhooks421(6385876u, 2u);
    store<U64>(arg3, 8, 4683743613549543424ull);
    store<U64>(arg3, 0, 13907115650417950720ull);
    store<U8>(arg1, 13, 2u);
    browserhooks380(6385920u, (arg1 + 13u));
    store<U32>(6386016u, 0, (load<U32>(6386016u, 0) | 2u));
    if (load<U8>(6386036u, 0)) {
        arg3 = load<U32>(6386028u, 0);
        if (!arg3) goto done22;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 - 1u));
        if (value16 != 1u) goto done22;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done22:;
        store<U8>(6386036u, 0, 0u);
    }
    if (load<U8>(6386044u, 0)) {
        arg3 = load<U32>(6386040u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6386040u, 0, 4294967295u);
        }
        store<U8>(6386044u, 0, 0u);
    }
    recordwriters387(6385620u);
    arg3 = browserhooks421(6385876u, 2u);
    store<U64>(arg3, 8, 4683743615697027072ull);
    store<U64>(arg3, 0, 4611686018427387904ull);
    store<U8>(arg1, 14, 2u);
    browserhooks380(6385920u, (arg1 + 14u));
    store<U32>(6386016u, 0, (load<U32>(6386016u, 0) | 2u));
    if (load<U8>(6386036u, 0)) {
        arg3 = load<U32>(6386028u, 0);
        if (!arg3) goto done26;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 - 1u));
        if (value16 != 1u) goto done26;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done26:;
        store<U8>(6386036u, 0, 0u);
    }
    if (load<U8>(6386044u, 0)) {
        arg3 = load<U32>(6386040u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6386040u, 0, 4294967295u);
        }
        store<U8>(6386044u, 0, 0u);
    }
    arg3 = load<U32>(6385924u, 0);
    if (!arg3) goto done29;
    word0 = (arg3 + load<U32>(6385920u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done29;
    recordwriters387(6385620u);
    store<U8>(arg1, 15, 5u);
    browserhooks380(6385920u, (arg1 + 15u));
done29:;
    if (load<U8>(6386036u, 0)) {
        arg3 = load<U32>(6386028u, 0);
        if (!arg3) goto done31;
        value16 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value16 - 1u));
        if (value16 != 1u) goto done31;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done31:;
        store<U8>(6386036u, 0, 0u);
    }
    if (load<U8>(6386044u, 0)) {
        arg3 = load<U32>(6386040u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6386040u, 0, 4294967295u);
        }
        store<U8>(6386044u, 0, 0u);
    }
    clientmem::popframe(arg1, 16);
    store<U8>(6386048u, 0, 1u);
branch11:;
    if (!(U32(load<U8>(6386480u, 0)) & 1u)) {
        browserhooks403(6386052u, 6385620u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6386480u, 0, 1u);
    }
    store<U8>(frame, 14, value17);
    store<U8>(frame, 25, value19);
    store<U8>(frame, 24, value18);
    store<U8>(frame, 26, value17);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6385620u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6386008u, 0)));
    }
    word0 = frame;
    value21 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value21 = values379(((value21 * value21) * 255.0));
    if (U32(value21 < 4294967296.0) & U32(value21 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value21);
        goto done36;
    }
    word1 = 0u;
done36:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value21 = (__builtin_sqrt((F64(value19) / 255.0))) * 0.8999999985098839;
    value21 = values379(((value21 * value21) * 255.0));
    if (U32(value21 < 4294967296.0) & U32(value21 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value21);
        goto done38;
    }
    word1 = 0u;
done38:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value21 = (__builtin_sqrt((F64(value18) / 255.0))) * 0.8999999985098839;
    value21 = values379(((value21 * value21) * 255.0));
    if (U32(value21 < 4294967296.0) & U32(value21 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value21);
        goto done40;
    }
    word1 = 0u;
done40:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6386052u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6386440u, 0)));
    }
    arg1 = copymemory(arg2, value20, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7261
void mathusers7261(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    F64 value15 = 0, value16 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value13 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * -0.0998334139585495f) + (value3 * 0.9950041770935059f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.9950041770935059f) + (value3 * 0.0998334139585495f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * 6.123234e-17f) - value4)));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) + value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 + value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + ((value4 * 6.123234e-17f) - value3)));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value7 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value15 = F64(value3);
    value16 = trigsine(value15);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value15));
    value4 = F32(value16);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value6 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value7 + ((value5 * value3) + (value6 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.12941177189350128f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done5;
    }
    word0 = 0u;
done5:;
    arg1 = word0;
    value4 = ((value3 * 0.14901961386203766f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word0 = 0u;
done7:;
    value12 = word0;
    value3 = ((value3 * 0.3019607961177826f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word0 = 0u;
done9:;
    arg3 = word0;
    if (!(U32(load<U8>(6390112u, 0)) & 1u)) {
        indirect410(6389684u, 411288u);
        store<U8>(6390112u, 0, 1u);
    }
    if (!(U32(load<U8>(6390544u, 0)) & 1u)) {
        browserhooks403(6390116u, 6389684u, 4.0f, 1u, 1u, 1.0f);
        store<U8>(6390544u, 0, 1u);
    }
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 25, value12);
    store<U8>(frame, 24, arg3);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value14 = owners382(6389684u);
    if (load<U32>(value14, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value14, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6390072u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6390116u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6390504u, 0)));
    }
    arg1 = copymemory(arg2, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7278
void mathusers7278(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    F64 value11 = 0, value12 = 0, decimal3, decimal4, decimal1;
    U32 frame = 0, scratch14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 framebase;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value16 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value7 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value11 = F64(value3);
    value12 = trigsine(value11);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value11));
    value4 = F32(value12);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value6 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value7 + ((value5 * value3) + (value6 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6391880u, 0)) & 1u)) {
        arg1 = 0u;
        framebase = clientmem::pushframe(16);
        store<U32>(6391828u, 0, 6391764u);
        store<U32>(6391752u, 0, 6391720u);
        store<U32>(6391708u, 0, 6391452u);
        store<U32>(6391852u, 0, 4294967295u);
        store<U64>(6391832u, 0, 137438953472ull);
        store<U64>(6391756u, 0, 274877906944ull);
        store<U64>(6391712u, 0, 274877906944ull);
        store<U64>(6391844u, 0, 4ull);
        store<U8>(6391858u, 0, 0u);
        store<U16>(6391856u, 0, 0u);
        store<U16>(6391840u, 0, 0u);
        store<U8>(6391876u, 0, 0u);
        store<U8>(6391872u, 0, 0u);
        store<U8>(6391868u, 0, 0u);
        store<U8>(6391860u, 0, 0u);
        do {
            value3 = F32(((F64(arg1) * 6.283185307179586) / 7.0));
            value5 = sinef(value3);
            ++arg1;
            value4 = F32(((F64(arg1) * 6.283185307179586) / 7.0));
            value6 = sinef(value4);
            value3 = cosinef(value3) * 12.0f;
            value4 = cosinef(value4) * 12.0f;
            decimal1 = F64(((value3 + value4) * 0.5f));
            value5 = value5 * 12.0f;
            value6 = value6 * 12.0f;
            value11 = F64(value3) - F64(value4);
            decimal3 = value11 * value11;
            value11 = F64(value5) - F64(value6);
            decimal3 = (__builtin_sqrt((decimal3 + (value11 * value11)))) * 0.5;
            decimal4 = F64((recordreaders651((value5 - value6), (value3 - value4))));
            owners677(6391452u, decimal1, (F64(((value5 + value6) * 0.5f))), decimal3, decimal4, (F64((recordreaders651((value6 - value5), (value4 - value3))))));
        } while (arg1 != 7u);
        arg1 = load<U32>(6391756u, 0);
        word0 = arg1;
        if (!word0) goto done6;
        word0 = (arg1 + load<U32>(6391752u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done6;
        recordwriters387(6391452u);
        store<U8>(framebase, 15, 5u);
        browserhooks380(6391752u, (framebase + 15u));
    done6:;
        if (load<U8>(6391868u, 0)) {
            arg1 = load<U32>(6391860u, 0);
            word0 = arg1;
            if (!word0) goto done8;
            value15 = load<U32>(arg1, 0);
            store<U32>(arg1, 0, (value15 - 1u));
            if (value15 != 1u) goto done8;
            indirect371((arg1 + 4u));
            freeblock(arg1);
        done8:;
            store<U8>(6391868u, 0, 0u);
        }
        if (load<U8>(6391876u, 0)) {
            arg1 = load<U32>(6391872u, 0);
            word0 = arg1;
            if (word0 != 4294967295u) {
                releasepathid(arg1);
                store<U32>(6391872u, 0, 4294967295u);
            }
            store<U8>(6391876u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6391880u, 0, 1u);
    }
    if (!(U32(load<U8>(6392312u, 0)) & 1u)) {
        browserhooks403(6391884u, 6391452u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6392312u, 0, 1u);
    }
    scratch14 = U32(load<U8>(arg3, 9));
    value15 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.6039215922355652f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done12;
    }
    word1 = 0u;
done12:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value4 = ((value3 * 0.7882353067398071f) + (F32((F64(scratch14) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg3 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value3 * 0.9372549057006836f) + (F32((F64(value15) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done16;
    }
    word1 = 0u;
done16:;
    scratch14 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value15 = owners382(6391452u);
    if (load<U32>(value15, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value15, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6391840u, 0)));
    }
    word0 = frame;
    value11 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done19;
    }
    word1 = 0u;
done19:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done21;
    }
    word1 = 0u;
done21:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(scratch14) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6391884u);
    word0 = arg1;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6392272u, 0)));
    }
    arg1 = copymemory(arg2, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7282
void mathusers7282(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F64 value7 = 0, value8 = 0, decimal1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value6 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (!load<U8>(arg3, 12)) {
        value9 = load<F32>(arg1, 56);
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 16);
        value12 = load<F32>(arg2, 0);
        value13 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value11 + ((value12 * 0.0f) + (value13 * 0.0f))));
        value10 = load<F32>(arg2, 20);
        value14 = load<F32>(arg2, 4);
        value15 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value10 + ((value14 * 0.0f) + (value15 * 0.0f))));
        value7 = F64(value9);
        value8 = trigsine(value7);
        value16 = value10 * 0.0f;
        value9 = F32(trigcosine(value7));
        value10 = F32(value8);
        store<F32>(arg2, 12, (value16 + ((value15 * value9) - (value14 * value10))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + ((value13 * value9) - (value12 * value10))));
        store<F32>(arg2, 4, (value16 + ((value14 * value9) + (value15 * value10))));
        store<F32>(arg2, 0, (value11 + ((value12 * value9) + (value13 * value10))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 0.7) / 1000.0;
        store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    }
    if (!(U32(load<U8>(6392760u, 0)) & 1u)) {
        indirect410(6392332u, 413640u);
        store<U8>(6392760u, 0, 1u);
    }
    if (!(U32(load<U8>(6393192u, 0)) & 1u)) {
        browserhooks403(6392764u, 6392332u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6393192u, 0, 1u);
    }
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value9 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value10 = ((value9 * 0.0941176488995552f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done5;
    }
    word1 = 0u;
done5:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value10 = ((value9 * 0.3176470696926117f) + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg3 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value9 = ((value9 * 0.4117647111415863f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done9;
    }
    word1 = 0u;
done9:;
    value4 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value5 = owners382(6392332u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6392720u, 0)));
    }
    word0 = frame;
    value7 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done12;
    }
    word1 = 0u;
done12:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value7 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value7 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6392764u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6393152u, 0)));
    }
    arg1 = copymemory(arg2, value6, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7287
void mathusers7287(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, real2;
    F64 value15 = 0, value16 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value6 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        value7 = load<F32>(arg2, 8);
        value8 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            value9 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value9 + ((value8 * 0.0f) + (value7 * 0.0f))));
            value9 = value9 * 0.0f;
            store<F32>(arg2, 8, (value9 + ((value8 * -0.8414709568023682f) + (value7 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value9 + ((value8 * 0.5403022766113281f) + (value7 * 0.8414709568023682f))));
            value9 = load<F32>(arg2, 20);
            value7 = load<F32>(arg2, 4);
            value8 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value9 + ((value7 * 0.0f) + (value8 * 0.0f))));
            value9 = value9 * 0.0f;
            store<F32>(arg2, 12, (value9 + ((value7 * -0.8414709568023682f) + (value8 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value9 + ((value7 * 0.5403022766113281f) + (value8 * 0.8414709568023682f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value9 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value9 + ((value8 * 0.0f) + (value7 * 0.0f))));
        value9 = value9 * 0.0f;
        store<F32>(arg2, 8, (value9 + ((value7 * 6.123234e-17f) - value8)));
        store<F32>(arg2, 0, (value9 + ((value8 * 6.123234e-17f) + value7)));
        value9 = load<F32>(arg2, 20);
        value10 = value9 * 0.0f;
        value7 = load<F32>(arg2, 4);
        real2 = value7 * 6.123234e-17f;
        value8 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value10 + (real2 + value8)));
        store<F32>(arg2, 20, (value9 + ((value7 * 0.0f) + (value8 * 0.0f))));
        store<F32>(arg2, 12, (value10 + ((value8 * 6.123234e-17f) - value7)));
        goto done2;
    }
    value7 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
    value8 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value8 + ((value12 * 0.0f) + (value13 * 0.0f))));
    value15 = F64(value7);
    value16 = trigsine(value15);
    value14 = value8 * 0.0f;
    value7 = F32(trigcosine(value15));
    value8 = F32(value16);
    store<F32>(arg2, 12, (value14 + ((value13 * value7) - (value12 * value8))));
    value11 = value11 * 0.0f;
    store<F32>(arg2, 8, (value11 + ((value10 * value7) - (value9 * value8))));
    store<F32>(arg2, 4, (value14 + ((value12 * value7) + (value13 * value8))));
    store<F32>(arg2, 0, (value11 + ((value9 * value7) + (value10 * value8))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.7) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6393632u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(32);
        store<U32>(6393604u, 0, 4294967295u);
        store<U32>(6393580u, 0, 6393516u);
        store<U32>(6393504u, 0, 6393472u);
        store<U32>(6393460u, 0, 6393204u);
        store<U64>(6393596u, 0, 4ull);
        store<U64>(6393584u, 0, 137438953472ull);
        store<U64>(6393508u, 0, 274877906944ull);
        store<U64>(6393464u, 0, 274877906944ull);
        store<U8>(6393610u, 0, 0u);
        store<U16>(6393592u, 0, 0u);
        store<U16>(6393608u, 0, 0u);
        store<U8>(6393628u, 0, 0u);
        store<U8>(6393624u, 0, 0u);
        store<U8>(6393620u, 0, 0u);
        store<U8>(6393612u, 0, 0u);
        store<U32>(6393604u, 0, 0u);
        store<U64>(arg1, 8, 1095761920ull);
        browserhooks395(6393460u, (arg1 + 8u));
        store<U8>(arg1, 31, 0u);
        browserhooks380(6393504u, (arg1 + 31u));
        if (((U32(load<U8>(6393608u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6393608u, 0, 0u);
        }
        store<U32>(6393596u, 0, 4u);
        if (load<U8>(6393620u, 0)) {
            value3 = load<U32>(6393612u, 0);
            if (!value3) goto done8;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done8;
            indirect371((value3 + 4u));
            freeblock(value3);
        done8:;
            store<U8>(6393620u, 0, 0u);
        }
        if (load<U8>(6393628u, 0)) {
            value3 = load<U32>(6393624u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6393624u, 0, 4294967295u);
            }
            store<U8>(6393628u, 0, 0u);
        }
        store<U64>(arg1, 16, 4674736414298996736ull);
        store<U64>(arg1, 8, 13898108453301256192ull);
        word0 = mathusers483(6393204u, (arg1 + 8u), 45.0f, 90.0f);
        if (load<U8>(6393620u, 0)) {
            value3 = load<U32>(6393612u, 0);
            if (!value3) goto done12;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done12;
            indirect371((value3 + 4u));
            freeblock(value3);
        done12:;
            store<U8>(6393620u, 0, 0u);
        }
        if (load<U8>(6393628u, 0)) {
            value3 = load<U32>(6393624u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6393624u, 0, 4294967295u);
            }
            store<U8>(6393628u, 0, 0u);
        }
        store<U64>(arg1, 8, 3243245568ull);
        recordwriters387(6393204u);
        browserhooks395(6393460u, (arg1 + 8u));
        store<U8>(arg1, 31, 1u);
        browserhooks380(6393504u, (arg1 + 31u));
        store<U32>(6393600u, 0, (load<U32>(6393600u, 0) | 1u));
        if (load<U8>(6393620u, 0)) {
            value3 = load<U32>(6393612u, 0);
            if (!value3) goto done16;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done16;
            indirect371((value3 + 4u));
            freeblock(value3);
        done16:;
            store<U8>(6393620u, 0, 0u);
        }
        if (load<U8>(6393628u, 0)) {
            value3 = load<U32>(6393624u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6393624u, 0, 4294967295u);
            }
            store<U8>(6393628u, 0, 0u);
        }
        store<U64>(arg1, 16, 4674736414298996736ull);
        store<U64>(arg1, 8, 13898108453301256192ull);
        word0 = mathusers483(6393204u, (arg1 + 8u), 225.0f, 90.0f);
        if (load<U8>(6393620u, 0)) {
            value3 = load<U32>(6393612u, 0);
            if (!value3) goto done20;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done20;
            indirect371((value3 + 4u));
            freeblock(value3);
        done20:;
            store<U8>(6393620u, 0, 0u);
        }
        if (load<U8>(6393628u, 0)) {
            value3 = load<U32>(6393624u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6393624u, 0, 4294967295u);
            }
            store<U8>(6393628u, 0, 0u);
        }
        value3 = load<U32>(6393508u, 0);
        if (!value3) goto done23;
        word0 = (value3 + load<U32>(6393504u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done23;
        recordwriters387(6393204u);
        store<U8>(arg1, 8, 5u);
        browserhooks380(6393504u, (arg1 + 8u));
    done23:;
        if (load<U8>(6393620u, 0)) {
            value3 = load<U32>(6393612u, 0);
            if (!value3) goto done25;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done25;
            indirect371((value3 + 4u));
            freeblock(value3);
        done25:;
            store<U8>(6393620u, 0, 0u);
        }
        if (load<U8>(6393628u, 0)) {
            value3 = load<U32>(6393624u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6393624u, 0, 4294967295u);
            }
            store<U8>(6393628u, 0, 0u);
        }
        clientmem::popframe(arg1, 32);
        store<U8>(6393632u, 0, 1u);
    }
    if (!(U32(load<U8>(6394064u, 0)) & 1u)) {
        browserhooks403(6393636u, 6393204u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6394064u, 0, 1u);
    }
    value3 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value8 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value9 = value8 * 0.062745101749897f;
    value7 = (value9 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done29;
    }
    word1 = 0u;
done29:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value7 = (value9 + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done31;
    }
    word1 = 0u;
done31:;
    arg3 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value7 = ((value8 * 0.6117647290229797f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done33;
    }
    word1 = 0u;
done33:;
    value3 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value5 = owners382(6393204u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6393592u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done36;
    }
    word1 = 0u;
done36:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done38;
    }
    word1 = 0u;
done38:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done40;
    }
    word1 = 0u;
done40:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6393636u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6394024u, 0)));
    }
    arg1 = copymemory(arg2, value6, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7297
void mathusers7297(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    F64 value15 = 0, value16 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value14 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value15 = F64(value3);
    value16 = trigsine(value15);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value15));
    value4 = F32(value16);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6395832u, 0)) & 1u)) {
        indirect410(6395404u, 423279u);
        store<U8>(6395832u, 0, 1u);
    }
    if (!(U32(load<U8>(6396264u, 0)) & 1u)) {
        browserhooks403(6395836u, 6395404u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6396264u, 0, 1u);
    }
    if (!(U32(load<U8>(6396696u, 0)) & 1u)) {
        browserhooks403(6396268u, 6395404u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6396696u, 0, 1u);
    }
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.12156862765550613f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg1 = word0;
    value15 = (__builtin_sqrt((F64(word0) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done7;
    }
    word0 = 0u;
done7:;
    value12 = word0;
    value13 = U32(load<U8>(arg3, 9));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(frame, 14, value12);
    word0 = frame;
    value4 = ((value3 * 0.35686275362968445f) + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done12;
    }
    word1 = 0u;
done12:;
    value13 = word1;
    value15 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done11;
    }
    word1 = 0u;
done11:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value3 * 0.4901960790157318f) + (F32((F64(arg3) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done16;
    }
    word1 = 0u;
done16:;
    arg3 = word1;
    value15 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value12);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value12 = owners382(6395836u);
    if (load<U32>(value12, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value12, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6396224u, 0)));
    }
    store<U8>(frame, 10, arg1);
    store<U8>(frame, 17, value13);
    store<U8>(frame, 16, arg3);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6396268u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6396656u, 0)));
    }
    arg1 = copymemory(arg2, value14, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7308
void mathusers7308(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value15 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value17 = F64(value3);
    value18 = trigsine(value17);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value17));
    value4 = F32(value18);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 1.5) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    arg1 = load<U8>(arg1, 5);
    if (arg1 <= 3u) {
        if (!(U32(load<U8>(6397144u, 0)) & 1u)) {
            mathusers1274(6396716u, 3u);
            store<U8>(6397144u, 0, 1u);
        }
        if (U32(load<U8>(6397576u, 0)) & 1u) {
            arg1 = 6397148u;
            value12 = 6396716u;
            goto done4;
        }
        value12 = 6396716u;
        arg1 = 6397148u;
        browserhooks403(6397148u, 6396716u, 2.0f, 1u, 1u, 1.0f);
        word0 = 6397576u;
        goto done5;
    }
    if (arg1 == 4u) {
        if (!(U32(load<U8>(6398008u, 0)) & 1u)) {
            mathusers1274(6397580u, 4u);
            store<U8>(6398008u, 0, 1u);
        }
        if (U32(load<U8>(6398440u, 0)) & 1u) {
            arg1 = 6398012u;
            value12 = 6397580u;
            goto done4;
        }
        value12 = 6397580u;
        arg1 = 6398012u;
        browserhooks403(6398012u, 6397580u, 2.0f, 1u, 1u, 1.0f);
        word0 = 6398440u;
        goto done5;
    }
    if (arg1 <= 5u) {
        if (!(U32(load<U8>(6398872u, 0)) & 1u)) {
            mathusers1274(6398444u, 5u);
            store<U8>(6398872u, 0, 1u);
        }
        if (U32(load<U8>(6399304u, 0)) & 1u) {
            arg1 = 6398876u;
            value12 = 6398444u;
            goto done4;
        }
        value12 = 6398444u;
        arg1 = 6398876u;
        browserhooks403(6398876u, 6398444u, 2.0f, 1u, 1u, 1.0f);
        word0 = 6399304u;
        goto done5;
    }
    if (!(U32(load<U8>(6399736u, 0)) & 1u)) {
        mathusers1274(6399308u, 6u);
        store<U8>(6399736u, 0, 1u);
    }
    if (U32(load<U8>(6400168u, 0)) & 1u) {
        arg1 = 6399740u;
        value12 = 6399308u;
        goto done4;
    }
    value12 = 6399308u;
    arg1 = 6399740u;
    browserhooks403(6399740u, 6399308u, 2.0f, 1u, 1u, 1.0f);
    word0 = 6400168u;
done5:;
    store<U8>(word0, 0, 1u);
done4:;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.29019609093666077f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done17;
    }
    word0 = 0u;
done17:;
    value13 = word0;
    value4 = ((value3 * 0.7098039388656616f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done19;
    }
    word0 = 0u;
done19:;
    value14 = word0;
    value3 = ((value3 * 0.2235294133424759f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done21;
    }
    word0 = 0u;
done21:;
    arg3 = word0;
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    store<U8>(frame, 14, value13);
    store<U8>(frame, 25, value14);
    store<U8>(frame, 24, arg3);
    store<U8>(frame, 26, value13);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value16 = owners382(value12);
    if (load<U32>(value16, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value16, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(value12, 388)));
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done26;
    }
    word1 = 0u;
done26:;
    value12 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done30;
    }
    word1 = 0u;
done30:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value12);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382(arg1);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 388)));
    }
    arg1 = copymemory(arg2, value15, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7310
void mathusers7310(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1, real0;
    U32 frame = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    F64 value18 = 0, value19 = 0, decimal1;
    frame = clientmem::pushframe(208);
    savecanvas(load<U32>(arg2, 228));
    value15 = copymemory(((frame + 16u) | 4u), arg2, 184u);
    value16 = U32(load<U8>(arg3, 9));
    value17 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.9333333373069763f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done2;
    }
    word1 = 0u;
done2:;
    value14 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value4 = (value3 + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(value17) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, value14);
    store<U16>(frame, 4, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, (frame + 4u));
    if (!load<U8>(arg3, 12)) {
        decimal1 = F64(load<F32>(arg3, 0)) / 1000.0;
        real1 = F32((decimal1 + F64(load<F32>(arg1, 56))));
        store<F32>(arg1, 56, values905(real1, 1.0f));
        value3 = load<F32>(arg1, 60);
        store<U8>(arg2, 48, 1u);
        value18 = F64(value3);
        value19 = trigsine(value18);
        value3 = load<F32>(arg2, 8);
        value18 = trigcosine(value18);
        value9 = load<F32>(arg2, 16);
        value10 = value9 * 0.0f;
        value6 = load<F32>(arg2, 0);
        value4 = F32(value18);
        value5 = F32(value19);
        store<F32>(arg2, 0, (value10 + ((value6 * value4) + (value3 * value5))));
        value11 = load<F32>(arg2, 20);
        value12 = value11 * 0.0f;
        value7 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value12 + ((value7 * value4) + (value8 * value5))));
        store<F32>(arg2, 8, (value10 + ((value3 * value4) - (value6 * value5))));
        store<F32>(arg2, 12, (value12 + ((value8 * value4) - (value7 * value5))));
        store<F32>(arg2, 16, (value9 + ((value6 * 0.0f) + (value3 * 0.0f))));
        store<F32>(arg2, 20, (value11 + ((value7 * 0.0f) + (value8 * 0.0f))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 1.5) / 1000.0;
        store<F32>(arg1, 60, (F32((decimal1 + F64(load<F32>(arg1, 60))))));
    }
    arg3 = 4531120u;
    value14 = 0u;
    do {
        value3 = load<F32>(arg3, 4);
        value4 = load<F32>(arg3, 0);
        value5 = load<F32>(arg1, 56);
        beginpath(load<U32>(arg2, 228));
        applytransform(arg2);
        real0 = value3;
        value3 = values905((value5 + (F32(value14) / 15.0f)), 1.0f);
        value18 = trigcosine(((F64((value3 + value3))) * 3.141592653589793));
        value3 = real0 + (F32(((value18 + value18) * 3.141592653589793)));
        value5 = sinef(value3);
        value3 = cosinef(value3);
        real1 = value3;
        value3 = value4 * (F32((value18 * 10.0)));
        arcpath(load<U32>(arg2, 228), (real1 * value3), (value3 * value5), 4.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(arg2, 228));
        ++value14;
        arg3 = arg3 + 8u;
        word0 = arg3;
    } while (word0 != 4531240u);
    arg1 = copymemory(arg2, value15, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 208);
}

// 原函式 7343
void mathusers7343(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, value15 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value7 * 0.0f) + (value8 * 0.0f))));
    value14 = F64(value3);
    value15 = trigsine(value14);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value14));
    value4 = F32(value15);
    store<F32>(arg2, 12, (value10 + ((value8 * value3) - (value7 * value4))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value6 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value7 * value3) + (value8 * value4))));
    store<F32>(arg2, 0, (value9 + ((value5 * value3) + (value6 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.8588235378265381f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value4 = ((value3 * 0.4627451002597809f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    value3 = ((value3 * 0.8078431487083435f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg3 = word0;
    if (!(U32(load<U8>(6406312u, 0)) & 1u)) {
        indirect410(6405884u, 317830u);
        store<U8>(6406312u, 0, 1u);
    }
    if (!(U32(load<U8>(6406744u, 0)) & 1u)) {
        browserhooks403(6406316u, 6405884u, 40.0f, 1u, 1u, 1.0f);
        store<U8>(6406744u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value3 = value3 * 0.0f;
    value4 = value3 + ((value4 * 15.0f) + value7);
    value7 = value4 * 0.0f;
    value5 = value3 + (value5 + (value6 * 15.0f));
    value3 = value5 * 0.0f;
    value6 = value8 + (value7 + value3);
    value8 = value8 * 0.0f;
    value3 = value8 + ((value4 * 0.00390625f) + value3);
    value4 = value8 + (value7 + (value5 * 0.00390625f));
    store<F32>(arg2, 16, (value6 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value5 = value6 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 0, (value5 + (value3 + (value4 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    value8 = value3 + (value5 + value7);
    value3 = value3 * 0.0f;
    value4 = value3 + ((value4 * 15.0f) + value7);
    value7 = value4 * 0.0f;
    value5 = value3 + (value5 + (value6 * 15.0f));
    value3 = value5 * 0.0f;
    value6 = value8 + (value7 + value3);
    value8 = value8 * 0.0f;
    value3 = value8 + ((value4 * 0.00390625f) + value3);
    value4 = value8 + (value7 + (value5 * 0.00390625f));
    store<F32>(arg2, 20, (value6 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value5 = value6 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 4, (value5 + (value3 + (value4 * 0.0f))));
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 17, value12);
    store<U8>(frame, 16, arg3);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value13 = owners382(6405884u);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6406272u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done13;
    }
    word1 = 0u;
done13:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6406316u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6406704u, 0)));
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 256.0f, 256.0f, 40.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7356
void mathusers7356(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    frame = clientmem::pushframe(16);
    value2 = 8u;
    value5 = load<U32>(arg2, 8);
    arg1 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 12);
    value3 = load<U32>(arg1, 8);
    arg2 = load<U32>(arg2, 0);
    store<U64>(frame, 4, 0ull);
    if (arg2) {
        do {
            arg1 = value2;
            value2 = arg1 << 1;
        } while (arg1 < arg2);
        value2 = allocblock((arg1 << 3));
        store<U32>(frame, 8, value2);
        store<U32>(frame, 4, arg1);
        store<U32>(frame, 0, arg2);
        arg1 = arg2 << 3;
        value5 = copymemory(value2, value5, arg1) + arg1;
        value7 = load<U32>(value3, 24);
        value8 = load<U32>(value3, 20);
        value9 = load<U32>(value3, 8);
        value10 = load<U32>(value3, 4);
        value11 = load<U32>(value3, 0);
        arg1 = load<U32>(value3, 16);
        arg2 = load<U32>(value3, 12);
        value3 = U32(load<U8>(arg2, 6));
        value12 = U32(load<U8>(arg2, 4));
        arg2 = U32(load<U8>(arg2, 5));
        do {
            value14 = load<F32>(value2, 4);
            value13 = load<F32>(value2, 0);
            value15 = load<F32>(value11, 0);
            if (value15 == 0.0f) {
                value16 = value14;
                goto done6;
            }
            value17 = cosinef(value15);
            value15 = sinef(value15);
            value16 = (value13 * value15) + (value17 * value14);
            store<F32>(value2, 4, value16);
            value13 = (value13 * value17) - (value15 * value14);
            store<F32>(value2, 0, value13);
        done6:;
            value15 = value13 * load<F32>(value10, 0);
            store<F32>(value2, 0, value15);
            value13 = value16 * load<F32>(value9, 0);
            store<F32>(value2, 4, value13);
            if (!value3) {
                value14 = value13;
                value13 = value15;
                goto done8;
            }
            store<F32>(value2, 4, value15);
            store<F32>(value2, 0, value13);
            value14 = value15;
        done8:;
            if (value12) {
                value13 = F32(load<U32>(arg1, 124)) - value13;
                store<F32>(value2, 0, value13);
            }
            if (arg2) {
                value14 = F32(load<U32>(arg1, 128)) - value14;
                store<F32>(value2, 4, value14);
            }
            store<F32>(value2, 0, (value13 + load<F32>(value8, 0)));
            store<F32>(value2, 4, (value14 + load<F32>(value7, 0)));
            value2 = value2 + 8u;
            word0 = value2;
        } while (word0 != value5);
        goto done2;
    }
    store<U32>(frame, 0, 0u);
done2:;
    owners2579((value6 + 236u), frame);
    freeblock(load<U32>(frame, 8));
    clientmem::popframe(frame, 16);
}

// 原函式 7360
void mathusers7360(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, real0, real2;
    U32 frame = 0, value17 = 0, value18 = 0;
    U64 value19 = 0, value20 = 0;
    F64 value21 = 0, value22 = 0;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value3 = load<F32>(arg1, 24);
    value5 = load<F32>(arg1, 20);
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value4 = value12 * 0.0f;
    value8 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    value6 = value4 + (value8 + (value10 * 0.0f));
    store<F32>(arg2, 0, value6);
    value13 = load<F32>(arg2, 20);
    value2 = value13 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    value7 = value2 + (value9 + (value11 * 0.0f));
    store<F32>(arg2, 4, value7);
    value4 = value4 + (value10 + (value8 * 0.0f));
    store<F32>(arg2, 8, value4);
    value2 = value2 + (value11 + (value9 * 0.0f));
    store<F32>(arg2, 12, value2);
    value8 = value12 + ((value8 * value5) + (value3 * value10));
    store<F32>(arg2, 16, value8);
    value3 = value13 + ((value9 * value5) + (value3 * value11));
    store<F32>(arg2, 20, value3);
    if (load<F32>(arg1, 44) != 0.0f) {
        value9 = load<F32>(arg1, 32);
        value11 = value3 * 0.0f;
        value12 = value7 * 0.0f;
        value5 = value11 + (value12 + value2);
        store<F32>(arg2, 12, value5);
        value13 = value8 * 0.0f;
        value14 = value6 * 0.0f;
        value10 = value13 + (value14 + value4);
        store<F32>(arg2, 8, value10);
        value7 = value11 + (value7 + (value2 * 0.0f));
        store<F32>(arg2, 4, value7);
        value6 = value13 + (value6 + (value4 * 0.0f));
        store<F32>(arg2, 0, value6);
        value2 = value3 + (value12 + (value2 * value9));
        store<F32>(arg2, 20, value2);
        value3 = value8 + (value14 + (value4 * value9));
        store<F32>(arg2, 16, value3);
        value4 = load<F32>(arg1, 44);
        value11 = ((value7 * 0.0f) + (value5 * 0.0f)) + value2;
        store<F32>(arg2, 20, value11);
        value12 = ((value6 * 0.0f) + (value10 * 0.0f)) + value3;
        store<F32>(arg2, 16, value12);
        value21 = F64(value4);
        value22 = trigsine(value21);
        value13 = value2 * 0.0f;
        value4 = F32(trigcosine(value21));
        value2 = F32(value22);
        value8 = value13 + ((value5 * value4) - (value7 * value2));
        store<F32>(arg2, 12, value8);
        value3 = value3 * 0.0f;
        value9 = value3 + ((value10 * value4) - (value6 * value2));
        store<F32>(arg2, 8, value9);
        value7 = value13 + ((value7 * value4) + (value5 * value2));
        store<F32>(arg2, 4, value7);
        value6 = value3 + ((value6 * value4) + (value10 * value2));
        store<F32>(arg2, 0, value6);
        value5 = load<F32>(arg1, 32);
        value3 = value11 * 0.0f;
        value10 = value7 * 0.0f;
        value2 = value3 + (value10 + value8);
        store<F32>(arg2, 12, value2);
        value13 = value12 * 0.0f;
        value14 = value6 * 0.0f;
        value4 = value13 + (value14 + value9);
        store<F32>(arg2, 8, value4);
        value7 = value3 + (value7 + (value8 * 0.0f));
        store<F32>(arg2, 4, value7);
        value6 = value13 + (value6 + (value9 * 0.0f));
        store<F32>(arg2, 0, value6);
        value3 = value11 + (value10 - (value8 * value5));
        store<F32>(arg2, 20, value3);
        value8 = value12 + (value14 - (value9 * value5));
        store<F32>(arg2, 16, value8);
    }
    if (load<U8>(arg1, 41)) {
        value5 = load<F32>(arg1, 32);
        store<U8>(arg2, 48, 1u);
        value10 = value7 * 0.0f;
        value9 = value3 + (value10 + (value5 * value2));
        value3 = value3 * 0.0f;
        value7 = value3 + (value7 + (value2 * 0.0f));
        value11 = value7 * 0.0f;
        value2 = value3 + (value10 + value2);
        value10 = value2 * 0.0f;
        value3 = value9 + (value11 + value10);
        store<F32>(arg2, 20, value3);
        value12 = value6 * 0.0f;
        value5 = value8 + (value12 + (value5 * value4));
        value8 = value8 * 0.0f;
        value6 = value8 + (value6 + (value4 * 0.0f));
        value13 = value6 * 0.0f;
        value4 = value8 + (value12 + value4);
        value12 = value4 * 0.0f;
        value8 = value5 + (value13 + value12);
        store<F32>(arg2, 16, value8);
        value9 = value9 * 0.0f;
        value2 = value9 + (value11 - value2);
        store<F32>(arg2, 12, value2);
        value5 = value5 * 0.0f;
        value4 = value5 + (value13 - value4);
        store<F32>(arg2, 8, value4);
        value7 = value9 + (value7 + value10);
        store<F32>(arg2, 4, value7);
        value6 = value5 + (value6 + value12);
        store<F32>(arg2, 0, value6);
    }
    if (load<U8>(arg1, 40)) {
        value5 = load<F32>(arg1, 28);
        store<U8>(arg2, 48, 1u);
        value10 = value2 * 0.0f;
        value9 = value3 + ((value7 * value5) + value10);
        value3 = value3 * 0.0f;
        value10 = value3 + (value7 + value10);
        value11 = value10 * 0.0f;
        value2 = value3 + ((value7 * 0.0f) + value2);
        value7 = value2 * 0.0f;
        value3 = value9 + (value11 + value7);
        store<F32>(arg2, 20, value3);
        real2 = value6 * value5;
        value5 = value4 * 0.0f;
        value12 = value8 + (real2 + value5);
        value8 = value8 * 0.0f;
        value5 = value8 + (value6 + value5);
        value13 = value5 * 0.0f;
        value4 = value8 + ((value6 * 0.0f) + value4);
        value6 = value4 * 0.0f;
        value8 = value12 + (value13 + value6);
        store<F32>(arg2, 16, value8);
        value9 = value9 * 0.0f;
        value2 = value9 + (value11 + value2);
        store<F32>(arg2, 12, value2);
        value11 = value12 * 0.0f;
        store<F32>(arg2, 8, (value11 + (value13 + value4)));
        value7 = value9 + (value7 - value10);
        store<F32>(arg2, 4, value7);
        store<F32>(arg2, 0, (value11 + (value6 - value5)));
    }
    if (!load<U8>(arg1, 42)) {
        value6 = load<F32>(arg2, 0);
        real0 = load<F32>(arg2, 8);
        goto done5;
    }
    store<U8>(arg2, 48, 1u);
    value19 = load<U64>(arg2, 0);
    value20 = load<U64>(arg2, 8);
    store<U64>(arg2, 0, value20);
    store<U64>(arg2, 8, value19);
    value2 = __builtin_bit_cast(F32, (U32((value19 >> (32ull & 63)))));
    value7 = __builtin_bit_cast(F32, (U32((value20 >> (32ull & 63)))));
    value6 = __builtin_bit_cast(F32, U32(value20));
    real0 = __builtin_bit_cast(F32, U32(value19));
done5:;
    value4 = real0;
    value5 = load<F32>(arg1, 28);
    value17 = load<U32>(arg1, 36);
    value18 = load<U32>(value17, 896);
    value10 = load<F32>(value18, 56);
    value9 = load<F32>(arg1, 32);
    value11 = load<F32>(value18, 60);
    store<U8>(arg2, 48, 1u);
    value12 = value7 * 0.0f;
    value13 = value2 * 0.0f;
    store<F32>(arg2, 20, (value3 + (value12 + value13)));
    value14 = value6 * 0.0f;
    value15 = value4 * 0.0f;
    store<F32>(arg2, 16, (value8 + (value14 + value15)));
    value3 = value3 * 0.0f;
    value9 = value9 / value11;
    store<F32>(arg2, 12, (value3 + (value12 + (value9 * value2))));
    value2 = value8 * 0.0f;
    store<F32>(arg2, 8, (value2 + (value14 + (value9 * value4))));
    value4 = value5 / value10;
    store<F32>(arg2, 4, (value3 + ((value7 * value4) + value13)));
    store<F32>(arg2, 0, (value2 + ((value6 * value4) + value15)));
    indirect678(load<U32>(value17, 896), arg2);
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 7679
void mathusers7679(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F64 value17 = 0, value18 = 0, value19 = 0, decimal0, decimal2;
    F64 minimum;
    frame = clientmem::pushframe(48);
    if (load<U8>(arg2, 28)) {
        decimal0 = load<F64>(6370800u, 0);
        value17 = decimal0 + (load<F64>(arg2, 0) / 1000.0);
        goto done2;
    }
    value18 = load<F64>(6370800u, 0);
    decimal2 = load<F64>(arg2, 0) * -0.013388613078852581;
    value17 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value17), 1.0);
    value19 = U32(value17 > 0.0) ? 0.0 : minimum;
    value17 = ((0.0 - value18) * value19) + value18;
    if (!U32(value19 > 0.0)) goto done2;
    if (value17 != value18) goto done2;
    value17 = nextfloat(value18, 0.0);
done2:;
    store<F64>(6370800u, 0, value17);
    value5 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value7 = load<F32>(arg1, 20);
    value8 = load<F32>(arg1, 4);
    value6 = value8 * 0.0f;
    value9 = load<F32>(arg1, 12);
    value10 = value9 * 0.0f;
    store<F32>(arg1, 20, (value7 + (value6 + value10)));
    value11 = load<F32>(arg1, 16);
    value12 = load<F32>(arg1, 0);
    value13 = value12 * 0.0f;
    value14 = load<F32>(arg1, 8);
    value15 = value14 * 0.0f;
    store<F32>(arg1, 16, (value11 + (value13 + value15)));
    value7 = value7 * 0.0f;
    value5 = F32(((F64(value5) * 2.55) / 60.0));
    store<F32>(arg1, 12, (value7 + (value6 + (value9 * value5))));
    value6 = value11 * 0.0f;
    store<F32>(arg1, 8, (value6 + (value13 + (value14 * value5))));
    store<F32>(arg1, 4, (value7 + ((value8 * value5) + value10)));
    store<F32>(arg1, 0, (value6 + ((value12 * value5) + value15)));
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 18, 255u);
    store<U16>(frame, 16, 65535u);
    store<U16>(frame, 12, 65535u);
    setfillcolor(arg1, (frame + 12u));
    value17 = load<F64>(6370800u, 0);
    store<U8>(arg1, 48, 1u);
    value5 = load<F32>(arg1, 20);
    value8 = load<F32>(arg1, 4);
    value12 = load<F32>(arg1, 12);
    value9 = value5 + ((value8 * 0.0f) + (value12 * 0.0f));
    store<F32>(arg1, 20, value9);
    value7 = load<F32>(arg1, 16);
    value13 = load<F32>(arg1, 0);
    value14 = load<F32>(arg1, 8);
    value10 = value7 + ((value13 * 0.0f) + (value14 * 0.0f));
    store<F32>(arg1, 16, value10);
    value18 = trigsine(value17);
    value15 = value5 * 0.0f;
    value6 = F32(trigcosine(value17));
    value11 = F32(value18);
    value5 = value15 + ((value12 * value6) - (value8 * value11));
    store<F32>(arg1, 12, value5);
    value16 = value7 * 0.0f;
    value7 = value16 + ((value14 * value6) - (value13 * value11));
    store<F32>(arg1, 8, value7);
    value8 = value15 + ((value8 * value6) + (value12 * value11));
    store<F32>(arg1, 4, value8);
    value6 = value16 + ((value13 * value6) + (value14 * value11));
    store<F32>(arg1, 0, value6);
    if (!(!load<U8>(5449280u, 0))) goto branch4;
    arg2 = clientmem::pushframe(16);
    store<U32>(5449252u, 0, 4294967295u);
    store<U32>(5449228u, 0, 5449164u);
    store<U32>(5449152u, 0, 5449120u);
    store<U32>(5449108u, 0, 5448852u);
    store<U64>(5449244u, 0, 4ull);
    store<U64>(5449232u, 0, 137438953472ull);
    store<U64>(5449156u, 0, 274877906944ull);
    store<U64>(5449112u, 0, 274877906944ull);
    store<U8>(5449258u, 0, 0u);
    store<U16>(5449240u, 0, 0u);
    store<U16>(5449256u, 0, 0u);
    store<U8>(5449276u, 0, 0u);
    store<U8>(5449272u, 0, 0u);
    store<U8>(5449268u, 0, 0u);
    store<U8>(5449260u, 0, 0u);
    store<U32>(5449252u, 0, 0u);
    store<U64>(arg2, 0, 4665729215053692928ull);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 0u);
    browserhooks380(5449152u, (arg2 + 15u));
    if (((U32(load<U8>(5449256u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5449256u, 0, 0u);
    }
    store<U32>(5449244u, 0, 4u);
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done7;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done7;
        indirect371((value2 + 4u));
        freeblock(value2);
    done7:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4665729215052284690ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done11;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done11;
        indirect371((value2 + 4u));
        freeblock(value2);
    done11:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4660460003144407974ull);
    store<U64>(value2, 8, 4662180378064721019ull);
    store<U64>(value2, 0, 4663936783465668674ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done15;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done15;
        indirect371((value2 + 4u));
        freeblock(value2);
    done15:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4651894159024968434ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done19;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done19;
        indirect371((value2 + 4u));
        freeblock(value2);
    done19:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4630601137100542706ull);
    store<U64>(value2, 8, 4637644767502275707ull);
    store<U64>(value2, 0, 4648372341677233275ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done23;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done23;
        indirect371((value2 + 4u));
        freeblock(value2);
    done23:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4598571538748224307ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done27;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done27;
        indirect371((value2 + 4u));
        freeblock(value2);
    done27:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4598571538746741621ull);
    store<U64>(value2, 8, 4584484277944505598ull);
    store<U64>(value2, 0, 4584484277945168298ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done31;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done31;
        indirect371((value2 + 4u));
        freeblock(value2);
    done31:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4622260469521538089ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done35;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done35;
        indirect371((value2 + 4u));
        freeblock(value2);
    done35:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4617864957040525312ull);
    store<U64>(value2, 8, 4619143981121613595ull);
    store<U64>(value2, 0, 4620603144721026515ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done39;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done39;
        indirect371((value2 + 4u));
        freeblock(value2);
    done39:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4575657222501040128ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done43;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done43;
        indirect371((value2 + 4u));
        freeblock(value2);
    done43:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 1091567616ull);
    store<U64>(value2, 8, 1092146430ull);
    store<U64>(value2, 0, 4532134437694996480ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done47;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done47;
        indirect371((value2 + 4u));
        freeblock(value2);
    done47:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 1088421888ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done51;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done51;
        indirect371((value2 + 4u));
        freeblock(value2);
    done51:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4575657222494748672ull);
    store<U64>(value2, 8, 4532134437688705024ull);
    store<U64>(value2, 0, 1087264260ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done55;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done55;
        indirect371((value2 + 4u));
        freeblock(value2);
    done55:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4617864957034233856ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done59;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done59;
        indirect371((value2 + 4u));
        freeblock(value2);
    done59:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4622260469513406382ull);
    store<U64>(value2, 8, 4620603144713495642ull);
    store<U64>(value2, 0, 4619143981114696139ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done63;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done63;
        indirect371((value2 + 4u));
        freeblock(value2);
    done63:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4598571538735618327ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done67;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done67;
        indirect371((value2 + 4u));
        freeblock(value2);
    done67:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4598571538730660659ull);
    store<U64>(value2, 8, 4584484277929654616ull);
    store<U64>(value2, 0, 4584484277932152324ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done71;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done71;
        indirect371((value2 + 4u));
        freeblock(value2);
    done71:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4630601137074038899ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done75;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done75;
        indirect371((value2 + 4u));
        freeblock(value2);
    done75:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4651894158998464627ull);
    store<U64>(value2, 8, 4648372341647039529ull);
    store<U64>(value2, 0, 4637644767472081961ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done79;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done79;
        indirect371((value2 + 4u));
        freeblock(value2);
    done79:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4660460003124416872ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done83;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done83;
        indirect371((value2 + 4u));
        freeblock(value2);
    done83:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4665729215031014326ull);
    store<U64>(value2, 8, 4663936783444770554ull);
    store<U64>(value2, 0, 4662180378044247572ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done87;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done87;
        indirect371((value2 + 4u));
        freeblock(value2);
    done87:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4665729215021187072ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done91;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done91;
        indirect371((value2 + 4u));
        freeblock(value2);
    done91:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4674736413210574848ull);
    store<U64>(value2, 8, 4669764438809640960ull);
    store<U64>(value2, 0, 4665729215011053634ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done95;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done95;
        indirect371((value2 + 4u));
        freeblock(value2);
    done95:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4688247212092686336ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done99;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done99;
        indirect371((value2 + 4u));
        freeblock(value2);
    done99:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4692750812785410048ull);
    store<U64>(value2, 8, 4692750812775276610ull);
    store<U64>(value2, 0, 4690733199293153280ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done103;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done103;
        indirect371((value2 + 4u));
        freeblock(value2);
    done103:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4692750812795237302ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done107;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done107;
        indirect371((value2 + 4u));
        freeblock(value2);
    done107:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4695380913329377640ull);
    store<U64>(value2, 8, 4694525231289576980ull);
    store<U64>(value2, 0, 4693647030736289530ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done111;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done111;
        indirect371((value2 + 4u));
        freeblock(value2);
    done111:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4699663837531564147ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done115;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done115;
        indirect371((value2 + 4u));
        freeblock(value2);
    done115:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4706031929706768499ull);
    store<U64>(value2, 8, 4704271018881932329ull);
    store<U64>(value2, 0, 4701424744054873129ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done119;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done119;
        indirect371((value2 + 4u));
        freeblock(value2);
    done119:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4712400017594463027ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done123;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done123;
        indirect371((value2 + 4u));
        freeblock(value2);
    done123:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4712400017599420695ull);
    store<U64>(value2, 8, 4714160924125189636ull);
    store<U64>(value2, 0, 4714160924122691928ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done127;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done127;
        indirect371((value2 + 4u));
        freeblock(value2);
    done127:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4708117093393713070ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done131;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done131;
        indirect371((value2 + 4u));
        freeblock(value2);
    done131:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4709220474788249600ull);
    store<U64>(value2, 8, 4708900723062579659ull);
    store<U64>(value2, 0, 4708535930014884954ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done135;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done135;
        indirect371((value2 + 4u));
        freeblock(value2);
    done135:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4715268810943234048ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done139;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done139;
        indirect371((value2 + 4u));
        freeblock(value2);
    done139:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4719772410572701696ull);
    store<U64>(value2, 8, 4719772410571544068ull);
    store<U64>(value2, 0, 4717754798143700992ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done143;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done143;
        indirect371((value2 + 4u));
        freeblock(value2);
    done143:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4719772410575847424ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done147;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done147;
        indirect371((value2 + 4u));
        freeblock(value2);
    done147:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4715268810949525504ull);
    store<U64>(value2, 8, 4717754798149992448ull);
    store<U64>(value2, 0, 4719772410576426238ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done151;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done151;
        indirect371((value2 + 4u));
        freeblock(value2);
    done151:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4709220474794541056ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done155;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done155;
        indirect371((value2 + 4u));
        freeblock(value2);
    done155:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4708121598822537232ull);
    store<U64>(value2, 8, 4708535930022415827ull);
    store<U64>(value2, 0, 4708900723069497115ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done159;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done159;
        indirect371((value2 + 4u));
        freeblock(value2);
    done159:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4712404523031236444ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done163;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done163;
        indirect371((value2 + 4u));
        freeblock(value2);
    done163:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4712404523032719131ull);
    store<U64>(value2, 8, 4714165429558898065ull);
    store<U64>(value2, 0, 4714165429558235365ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done167;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done167;
        indirect371((value2 + 4u));
        freeblock(value2);
    done167:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4706036430858997465ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done171;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done171;
        indirect371((value2 + 4u));
        freeblock(value2);
    done171:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4699668342978760409ull);
    store<U64>(value2, 8, 4701429249505759330ull);
    store<U64>(value2, 0, 4704275524332818530ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done175;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done175;
        indirect371((value2 + 4u));
        freeblock(value2);
    done175:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4695385418770061197ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done179;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done179;
        indirect371((value2 + 4u));
        freeblock(value2);
    done179:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4692755318237200122ull);
    store<U64>(value2, 8, 4693647030757186601ull);
    store<U64>(value2, 0, 4694525231310049378ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done183;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done183;
        indirect371((value2 + 4u));
        freeblock(value2);
    done183:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4692755318238609408ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done187;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done187;
        indirect371((value2 + 4u));
        freeblock(value2);
    done187:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4688251718612287488ull);
    store<U64>(value2, 8, 4690737705812754432ull);
    store<U64>(value2, 0, 4692755318239188222ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done191;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done191;
        indirect371((value2 + 4u));
        freeblock(value2);
    done191:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4674736414309482496ull);
    recordwriters387(5448852u);
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 1u);
    browserhooks380(5449152u, (arg2 + 15u));
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 1u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done195;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done195;
        indirect371((value2 + 4u));
        freeblock(value2);
    done195:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4665729215053692928ull);
    store<U64>(value2, 8, 4665729215054271742ull);
    store<U64>(value2, 0, 4669764439908548608ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done199;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done199;
        indirect371((value2 + 4u));
        freeblock(value2);
    done199:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    value2 = load<U32>(5449156u, 0);
    if (!value2) goto done202;
    word0 = (value2 + load<U32>(5449152u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done202;
    recordwriters387(5448852u);
    store<U8>(arg2, 0, 5u);
    browserhooks380(5449152u, arg2);
done202:;
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done204;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done204;
        indirect371((value2 + 4u));
        freeblock(value2);
    done204:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    store<U64>(arg2, 0, 4683743613551640576ull);
    value2 = load<U32>(5449156u, 0);
    if (!value2) goto done210;
    word0 = (value2 + load<U32>(5449152u, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done210;
    value2 = load<U32>(5449112u, 0);
    if (!value2) goto done208;
    word0 = (load<U32>(5449108u, 0) + (value2 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(arg2, 0));
    goto done209;
done210:;
    store<U32>(5449252u, 0, load<U32>(5449112u, 0));
    browserhooks395(5449108u, arg2);
    store<U8>(arg2, 15, 0u);
    browserhooks380(5449152u, (arg2 + 15u));
    if (((U32(load<U8>(5449256u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(5449256u, 0, 0u);
    }
    store<U32>(5449244u, 0, 4u);
done209:;
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done213;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done213;
        indirect371((value2 + 4u));
        freeblock(value2);
    done213:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4665729215046352896ull);
    store<U64>(value2, 8, 4665729215044039737ull);
    store<U64>(value2, 0, 4673808671296192512ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done217;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done217;
        indirect371((value2 + 4u));
        freeblock(value2);
    done217:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4683743613557932032ull);
    store<U64>(value2, 8, 4673808671302483968ull);
    store<U64>(value2, 0, 4665729215047509475ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done221;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done221;
        indirect371((value2 + 4u));
        freeblock(value2);
    done221:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4692750812810575872ull);
    store<U64>(value2, 8, 4692750812811732451ull);
    store<U64>(value2, 0, 4688711082538172416ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done225;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done225;
        indirect371((value2 + 4u));
        freeblock(value2);
    done225:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    recordwriters387(5448852u);
    value2 = browserhooks421(5449108u, 3u);
    store<U64>(value2, 16, 4683743613551640576ull);
    store<U64>(value2, 8, 4688711082531880960ull);
    store<U64>(value2, 0, 4692750812808262713ull);
    store<U8>(arg2, 0, 4u);
    browserhooks380(5449152u, arg2);
    store<U32>(5449248u, 0, (load<U32>(5449248u, 0) | 8u));
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done229;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done229;
        indirect371((value2 + 4u));
        freeblock(value2);
    done229:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    value2 = load<U32>(5449156u, 0);
    if (!value2) goto done232;
    word0 = (value2 + load<U32>(5449152u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done232;
    recordwriters387(5448852u);
    store<U8>(arg2, 0, 5u);
    browserhooks380(5449152u, arg2);
done232:;
    if (load<U8>(5449268u, 0)) {
        value2 = load<U32>(5449260u, 0);
        if (!value2) goto done234;
        value3 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value3 - 1u));
        if (value3 != 1u) goto done234;
        indirect371((value2 + 4u));
        freeblock(value2);
    done234:;
        store<U8>(5449268u, 0, 0u);
    }
    if (load<U8>(5449276u, 0)) {
        value2 = load<U32>(5449272u, 0);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(5449272u, 0, 4294967295u);
        }
        store<U8>(5449276u, 0, 0u);
    }
    clientmem::popframe(arg2, 16);
    goto done207;
done208:;
    __builtin_trap();
done207:;
    store<U8>(5449280u, 0, 1u);
    value9 = load<F32>(arg1, 20);
    value8 = load<F32>(arg1, 4);
    value10 = load<F32>(arg1, 16);
    value7 = load<F32>(arg1, 8);
    value6 = load<F32>(arg1, 0);
    value5 = load<F32>(arg1, 12);
branch4:;
    store<U64>(frame, 40, load<U64>(arg1, 16));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    store<F32>(arg1, 20, (value9 + ((value8 * -8.0f) + (value5 * -8.0f))));
    store<F32>(arg1, 16, (value10 + ((value6 * -8.0f) + (value7 * -8.0f))));
    value9 = value9 * 0.0f;
    store<F32>(arg1, 12, (value9 + ((value8 * 0.0f) + value5)));
    value10 = value10 * 0.0f;
    store<F32>(arg1, 8, (value10 + ((value6 * 0.0f) + value7)));
    store<F32>(arg1, 4, (value9 + (value8 + (value5 * 0.0f))));
    store<F32>(arg1, 0, (value10 + (value6 + (value7 * 0.0f))));
    arg2 = owners382(5448852u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5449240u, 0)));
    }
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7839
void mathusers7839(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, value15 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value8 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value7 * 0.0f) + (value9 * 0.0f))));
    value14 = F64(value3);
    value15 = trigsine(value14);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value14));
    value4 = F32(value15);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value7 * value4))));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + ((value6 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value7 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value8 + ((value5 * value3) + (value6 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.9333333373069763f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    value3 = (value3 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg3 = word0;
    if (!(U32(load<U8>(6409344u, 0)) & 1u)) {
        indirect410(6408916u, 422942u);
        store<U8>(6409344u, 0, 1u);
    }
    if (!(U32(load<U8>(6409776u, 0)) & 1u)) {
        browserhooks403(6409348u, 6408916u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6409776u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 8);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 16, (value3 + (value5 + value7)));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 8, (value3 + (value5 + (value6 * 0.800000011920929f))));
    store<F32>(arg2, 0, (value3 + ((value4 * 0.800000011920929f) + value7)));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 20, (value3 + (value5 + value7)));
    value3 = value3 * 0.0f;
    store<F32>(arg2, 12, (value3 + (value5 + (value6 * 0.800000011920929f))));
    store<F32>(arg2, 4, (value3 + ((value4 * 0.800000011920929f) + value7)));
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 17, value12);
    store<U8>(frame, 16, arg3);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value13 = owners382(6408916u);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6409304u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done13;
    }
    word1 = 0u;
done13:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6409348u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6409736u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7848
void mathusers7848(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    F64 value14 = 0, value15 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value6 * -0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value8 + ((value6 * 0.5403022766113281f) + (value7 * 0.8414709568023682f))));
        value8 = load<F32>(arg2, 20);
        value6 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 12, (value8 + ((value6 * -0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value8 + ((value6 * 0.5403022766113281f) + (value7 * 0.8414709568023682f))));
        goto done2;
    }
    value6 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value8 * 0.0f) + (value10 * 0.0f))));
    value7 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value7 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value14 = F64(value6);
    value15 = trigsine(value14);
    value13 = value7 * 0.0f;
    value6 = F32(trigcosine(value14));
    value7 = F32(value15);
    store<F32>(arg2, 12, (value13 + ((value12 * value6) - (value11 * value7))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value10 * value6) - (value8 * value7))));
    store<F32>(arg2, 4, (value13 + ((value11 * value6) + (value12 * value7))));
    store<F32>(arg2, 0, (value9 + ((value8 * value6) + (value10 * value7))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = (value6 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value7 = (value6 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done6;
    }
    word0 = 0u;
done6:;
    value5 = word0;
    value6 = (value6 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg3 = word0;
    if (!(U32(load<U8>(6411936u, 0)) & 1u)) {
        indirect410(6411508u, 330069u);
        store<U8>(6411936u, 0, 1u);
    }
    if (!(U32(load<U8>(6412368u, 0)) & 1u)) {
        browserhooks403(6411940u, 6411508u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6412368u, 0, 1u);
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done12;
    }
    word1 = 0u;
done12:;
    value4 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value4);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value4 = owners382(6411940u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6412328u, 0)));
    }
    store<U8>(frame, 2, arg1);
    store<U8>(frame, 9, value5);
    store<U8>(frame, 8, arg3);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6411508u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6411896u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7853
void mathusers7853(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(496);
    store<U64>(frame, 488, load<U64>(arg2, 16));
    store<U64>(frame, 480, load<U64>(arg2, 8));
    store<U64>(frame, 472, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 16);
        value9 = load<F32>(arg2, 0);
        value10 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + ((value9 * -0.7833269238471985f) + (value10 * 0.6216099858283997f))));
        store<F32>(arg2, 0, (value11 + ((value9 * 0.6216099858283997f) + (value10 * 0.7833269238471985f))));
        value11 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 12, (value11 + ((value9 * -0.7833269238471985f) + (value10 * 0.6216099858283997f))));
        store<F32>(arg2, 4, (value11 + ((value9 * 0.6216099858283997f) + (value10 * 0.7833269238471985f))));
        goto done2;
    }
    value9 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value11 * 0.0f) + (value13 * 0.0f))));
    value10 = load<F32>(arg2, 20);
    value14 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value10 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value17 = F64(value9);
    value18 = trigsine(value17);
    value16 = value10 * 0.0f;
    value9 = F32(trigcosine(value17));
    value10 = F32(value18);
    store<F32>(arg2, 12, (value16 + ((value15 * value9) - (value14 * value10))));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + ((value13 * value9) - (value11 * value10))));
    store<F32>(arg2, 4, (value16 + ((value14 * value9) + (value15 * value10))));
    store<F32>(arg2, 0, (value12 + ((value11 * value9) + (value13 * value10))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value9 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value10 = ((value9 * 0.19607843458652496f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value10 = ((value9 * 0.42352941632270813f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done6;
    }
    word0 = 0u;
done6:;
    value4 = word0;
    value9 = ((value9 * 0.7215686440467834f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done8;
    }
    word0 = 0u;
done8:;
    value5 = word0;
    if (!(U32(load<U8>(6412800u, 0)) & 1u)) {
        indirect410(6412372u, 356163u);
        store<U8>(6412800u, 0, 1u);
    }
    if (!(U32(load<U8>(6413232u, 0)) & 1u)) {
        browserhooks403(6412804u, 6412372u, 4.0f, 1u, 1u, 1.0f);
        store<U8>(6413232u, 0, 1u);
    }
    if (!(U32(load<U8>(6413664u, 0)) & 1u)) {
        arg3 = frame + 40u;
        indirect410(arg3, 419866u);
        browserhooks403(6413236u, arg3, 1.5f, 1u, 1u, 1.0f);
        owners443(arg3);
        store<U8>(6413664u, 0, 1u);
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done13;
    }
    word1 = 0u;
done13:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done15;
    }
    word1 = 0u;
done15:;
    value6 = word1;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done17;
    }
    word1 = 0u;
done17:;
    value7 = word1;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    value8 = owners382(6412804u);
    if (load<U32>(value8, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value8, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6413192u, 0)));
    }
    store<U8>(frame, 10, arg1);
    store<U8>(frame, 25, value4);
    store<U8>(frame, 24, value5);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6412372u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6412760u, 0)));
    }
    store<U8>(frame, 6, arg3);
    store<U8>(frame, 17, value6);
    store<U8>(frame, 16, value7);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6413236u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6413624u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 472));
    store<U64>(arg2, 16, load<U64>(frame, 488));
    store<U64>(arg2, 8, load<U64>(frame, 480));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 496);
}

// 原函式 7858
void mathusers7858(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, real1, real0;
    U32 frame = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, word0, word1;
    F64 value23 = 0, value24 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(80);
    store<U64>(frame, 72, load<U64>(arg2, 16));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value3 = load<F32>(arg2, 16);
        value5 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value3 + ((value5 * 0.0f) + (value4 * 0.0f))));
        value3 = value3 * 0.0f;
        store<F32>(arg2, 8, (value3 + ((value5 * 0.4794255495071411f) + (value4 * 0.8775825500488281f))));
        store<F32>(arg2, 0, (value3 + ((value5 * 0.8775825500488281f) + (value4 * -0.4794255495071411f))));
        value3 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value3 + ((value5 * 0.0f) + (value4 * 0.0f))));
        value3 = value3 * 0.0f;
        store<F32>(arg2, 12, (value3 + ((value5 * 0.4794255495071411f) + (value4 * 0.8775825500488281f))));
        store<F32>(arg2, 4, (value3 + ((value5 * 0.8775825500488281f) + (value4 * -0.4794255495071411f))));
        goto done2;
    }
    value4 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value5 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value5 + ((value8 * 0.0f) + (value12 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value6 * 0.0f) + (value7 * 0.0f))));
    value24 = F64(value4);
    value23 = trigsine(value24);
    value4 = value3 * 0.0f;
    value10 = F32(trigcosine(value24));
    value11 = F32(value23);
    store<F32>(arg2, 12, (value4 + ((value7 * value10) - (value6 * value11))));
    value3 = value5 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value12 * value10) - (value8 * value11))));
    store<F32>(arg2, 4, (value4 + ((value6 * value10) + (value7 * value11))));
    store<F32>(arg2, 0, (value3 + ((value8 * value10) + (value12 * value11))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value3 = ((value6 * 0.29019609093666077f) + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    value17 = word0;
    value5 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value3 = ((value6 * 0.7098039388656616f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value19 = word0;
    value4 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value3 = ((value6 * 0.2235294133424759f) + value4) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value20 = word0;
    value3 = value6 * 0.1764705926179886f;
    value7 = (value3 + value7) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done10;
    }
    word0 = 0u;
done10:;
    value18 = word0;
    value3 = (value3 + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done12;
    }
    word0 = 0u;
done12:;
    value21 = word0;
    value3 = ((value6 * 0.929411768913269f) + value4) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done14;
    }
    word0 = 0u;
done14:;
    value22 = word0;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    arg1 = load<U32>(arg3, 4);
    if (!arg1) {
        value13 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 12);
        value6 = load<F32>(arg2, 4);
        value14 = load<F32>(arg2, 16);
        value8 = load<F32>(arg2, 8);
        real0 = load<F32>(arg2, 0);
        goto done18;
    }
    arg1 = load<U32>(arg1, 76);
    if (!load<U8>(arg1, 32)) {
        real0 = load<F32>(arg1, 16);
        goto done20;
    }
    time_ms = clockms();
    real0 = load<F32>(arg1, 16);
    value3 = load<F32>(arg1, 20);
    decimal1 = (time_ms - load<F64>(arg1, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value3)));
done20:;
    value9 = real0;
    value15 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value11 = value10 * 0.0f;
    value8 = load<F32>(arg2, 8);
    value12 = value8 * 0.0f;
    value14 = value15 + (value11 + value12);
    value4 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value7 = value6 * 0.0f;
    value3 = load<F32>(arg2, 12);
    value5 = value3 * 0.0f;
    value13 = value4 + (value7 + value5);
    value4 = value4 * 0.0f;
    real1 = value7;
    value7 = (value9 * load<F32>(arg1, 92)) / 18.0f;
    value9 = value4 + (real1 + (value7 * value3));
    value3 = value15 * 0.0f;
    value8 = value3 + (value11 + (value8 * value7));
    value6 = value4 + ((value6 * value7) + value5);
    real0 = value3 + ((value10 * value7) + value12);
done18:;
    value5 = real0;
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value13 + ((value6 * -18.0f) + (value9 * -18.0f))));
    store<F32>(arg2, 16, (value14 + ((value5 * -18.0f) + (value8 * -18.0f))));
    value4 = value13 * 0.0f;
    store<F32>(arg2, 12, (value4 + ((value6 * 0.0f) + value9)));
    value3 = value14 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value5 * 0.0f) + value8)));
    store<F32>(arg2, 4, (value4 + (value6 + (value9 * 0.0f))));
    store<F32>(arg2, 0, (value3 + (value5 + (value8 * 0.0f))));
    if (!(U32(load<U8>(6414112u, 0)) & 1u)) {
        indirect410(6413684u, 325354u);
        store<U8>(6414112u, 0, 1u);
    }
    if (!(U32(load<U8>(6414544u, 0)) & 1u)) {
        browserhooks403(6414116u, 6413684u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6414544u, 0, 1u);
    }
    store<U8>(frame, 22, value18);
    store<U8>(frame, 49, value21);
    store<U8>(frame, 48, value22);
    store<U8>(frame, 50, value18);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 20u));
    arg1 = owners382(6413684u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6414072u, 0)));
    }
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value18) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done25;
    }
    word1 = 0u;
done25:;
    arg1 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value21) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done27;
    }
    word1 = 0u;
done27:;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value22) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, arg1);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6414116u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6414504u, 0)));
    }
    if (!(U32(load<U8>(6414976u, 0)) & 1u)) {
        indirect410(6414548u, 356597u);
        store<U8>(6414976u, 0, 1u);
    }
    if (!(U32(load<U8>(6415408u, 0)) & 1u)) {
        browserhooks403(6414980u, 6414548u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6415408u, 0, 1u);
    }
    store<U8>(frame, 14, value17);
    store<U8>(frame, 33, value19);
    store<U8>(frame, 32, value20);
    store<U8>(frame, 34, value17);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6414548u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6414936u, 0)));
    }
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done35;
    }
    word1 = 0u;
done35:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value19) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value20) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done39;
    }
    word1 = 0u;
done39:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6414980u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6415368u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 56));
    store<U64>(arg2, 16, load<U64>(frame, 72));
    store<U64>(arg2, 8, (load<U64>((frame + 64u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 80);
}

// 原函式 7869
void mathusers7869(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value6 * 0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value8 + ((value6 * 0.5403022766113281f) + (value7 * -0.8414709568023682f))));
        value8 = load<F32>(arg2, 20);
        value6 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 12, (value8 + ((value6 * 0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value8 + ((value6 * 0.5403022766113281f) + (value7 * -0.8414709568023682f))));
        goto done3;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value6 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value6);
    value7 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value7 + ((value8 * 0.0f) + (value10 * 0.0f))));
    value9 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value13 = value7 * 0.0f;
    value14 = F64(value6);
    value6 = F32(trigcosine(value14));
    value7 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value13 + ((value10 * value6) - (value8 * value7))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value12 * value6) - (value11 * value7))));
    store<F32>(arg2, 4, (value13 + ((value8 * value6) + (value10 * value7))));
    store<F32>(arg2, 0, (value9 + ((value11 * value6) + (value12 * value7))));
done3:;
    store<U8>(arg2, 48, 1u);
done2:;
    if (!(U32(load<U8>(6417152u, 0)) & 1u)) {
        indirect410(6416724u, 418755u);
        store<U8>(6417152u, 0, 1u);
    }
    if (!(U32(load<U8>(6417584u, 0)) & 1u)) {
        browserhooks403(6417156u, 6416724u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6417584u, 0, 1u);
    }
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value6 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.9333333373069763f;
    value7 = (value6 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg1 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value7 = (value6 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done9;
    }
    word1 = 0u;
done9:;
    arg3 = word1;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value6 = (value6 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done11;
    }
    word1 = 0u;
done11:;
    value4 = word1;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value5 = owners382(6416724u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6417112u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6417156u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6417544u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7874
void mathusers7874(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value16 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) < 4u) goto done2;
        store<U8>(arg2, 48, 1u);
        value6 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value6 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value9 = load<F32>(arg2, 20);
        value7 = value9 * 0.0f;
        value5 = load<F32>(arg2, 4);
        real2 = value5 * (-1.2246469e-16f);
        value8 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value7 + (real2 - value8)));
        value6 = value6 * 0.0f;
        store<F32>(arg2, 8, (value6 + ((value3 * (-1.2246469e-16f)) - value4)));
        store<F32>(arg2, 0, (value6 + ((value4 * 1.2246469e-16f) - value3)));
        store<F32>(arg2, 20, (value9 + ((value5 * 0.0f) + (value8 * 0.0f))));
        store<F32>(arg2, 4, (value7 + ((value8 * 1.2246469e-16f) - value5)));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value7 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value5 * 0.0f) + (value8 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value6 * 0.0f) + (value9 * 0.0f))));
    value17 = F64(value3);
    value18 = trigsine(value17);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value17));
    value4 = F32(value18);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value6 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value8 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value6 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value7 + ((value5 * value3) + (value8 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = value4 * 0.062745101749897f;
    value3 = (value5 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    value13 = word0;
    value3 = (value5 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value14 = word0;
    value3 = ((value4 * 0.6117647290229797f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value15 = word0;
    if (!(!(U32(load<U8>(6418024u, 0)) & 1u))) goto branch10;
    arg1 = clientmem::pushframe(16);
    store<U32>(6417996u, 0, 4294967295u);
    store<U32>(6417972u, 0, 6417908u);
    store<U32>(6417896u, 0, 6417864u);
    store<U32>(6417852u, 0, 6417596u);
    store<U64>(6417988u, 0, 4ull);
    store<U64>(6417976u, 0, 137438953472ull);
    store<U64>(6417900u, 0, 274877906944ull);
    store<U64>(6417856u, 0, 274877906944ull);
    store<U8>(6418002u, 0, 0u);
    store<U16>(6417984u, 0, 0u);
    store<U16>(6418000u, 0, 0u);
    store<U8>(6418020u, 0, 0u);
    store<U8>(6418016u, 0, 0u);
    store<U8>(6418012u, 0, 0u);
    store<U8>(6418004u, 0, 0u);
    store<U32>(6417996u, 0, 0u);
    store<U64>(arg1, 0, 1088421888ull);
    browserhooks395(6417852u, arg1);
    store<U8>(arg1, 11, 0u);
    browserhooks380(6417896u, (arg1 + 11u));
    if (((U32(load<U8>(6418000u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6418000u, 0, 0u);
    }
    store<U32>(6417988u, 0, 4u);
    if (load<U8>(6418012u, 0)) {
        arg3 = load<U32>(6418004u, 0);
        if (!arg3) goto done13;
        value12 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value12 - 1u));
        if (value12 != 1u) goto done13;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done13:;
        store<U8>(6418012u, 0, 0u);
    }
    if (load<U8>(6418020u, 0)) {
        arg3 = load<U32>(6418016u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6418016u, 0, 4294967295u);
        }
        store<U8>(6418020u, 0, 0u);
    }
    recordwriters387(6417596u);
    arg3 = browserhooks421(6417852u, 2u);
    store<U64>(arg3, 8, 4666289263738880002ull);
    store<U64>(arg3, 0, 4619339814426325810ull);
    store<U8>(arg1, 12, 2u);
    browserhooks380(6417896u, (arg1 + 12u));
    store<U32>(6417992u, 0, (load<U32>(6417992u, 0) | 2u));
    if (load<U8>(6418012u, 0)) {
        arg3 = load<U32>(6418004u, 0);
        if (!arg3) goto done17;
        value12 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value12 - 1u));
        if (value12 != 1u) goto done17;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done17:;
        store<U8>(6418012u, 0, 0u);
    }
    if (load<U8>(6418020u, 0)) {
        arg3 = load<U32>(6418016u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6418016u, 0, 4294967295u);
        }
        store<U8>(6418020u, 0, 0u);
    }
    recordwriters387(6417596u);
    arg3 = browserhooks421(6417852u, 2u);
    store<U64>(arg3, 8, 13889661304888623101ull);
    store<U64>(arg3, 0, 12991984209121981235ull);
    store<U8>(arg1, 13, 2u);
    browserhooks380(6417896u, (arg1 + 13u));
    store<U32>(6417992u, 0, (load<U32>(6417992u, 0) | 2u));
    if (load<U8>(6418012u, 0)) {
        arg3 = load<U32>(6418004u, 0);
        if (!arg3) goto done21;
        value12 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value12 - 1u));
        if (value12 != 1u) goto done21;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done21:;
        store<U8>(6418012u, 0, 0u);
    }
    if (load<U8>(6418020u, 0)) {
        arg3 = load<U32>(6418016u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6418016u, 0, 4294967295u);
        }
        store<U8>(6418020u, 0, 0u);
    }
    recordwriters387(6417596u);
    arg3 = browserhooks421(6417852u, 2u);
    store<U64>(arg3, 8, 1088421888ull);
    store<U64>(arg3, 0, 13842711855576068918ull);
    store<U8>(arg1, 14, 2u);
    browserhooks380(6417896u, (arg1 + 14u));
    store<U32>(6417992u, 0, (load<U32>(6417992u, 0) | 2u));
    if (load<U8>(6418012u, 0)) {
        arg3 = load<U32>(6418004u, 0);
        if (!arg3) goto done25;
        value12 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value12 - 1u));
        if (value12 != 1u) goto done25;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done25:;
        store<U8>(6418012u, 0, 0u);
    }
    if (load<U8>(6418020u, 0)) {
        arg3 = load<U32>(6418016u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6418016u, 0, 4294967295u);
        }
        store<U8>(6418020u, 0, 0u);
    }
    arg3 = load<U32>(6417900u, 0);
    if (!arg3) goto done28;
    word0 = (arg3 + load<U32>(6417896u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done28;
    recordwriters387(6417596u);
    store<U8>(arg1, 15, 5u);
    browserhooks380(6417896u, (arg1 + 15u));
done28:;
    if (load<U8>(6418012u, 0)) {
        arg3 = load<U32>(6418004u, 0);
        if (!arg3) goto done30;
        value12 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value12 - 1u));
        if (value12 != 1u) goto done30;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done30:;
        store<U8>(6418012u, 0, 0u);
    }
    if (load<U8>(6418020u, 0)) {
        arg3 = load<U32>(6418016u, 0);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(6418016u, 0, 4294967295u);
        }
        store<U8>(6418020u, 0, 0u);
    }
    clientmem::popframe(arg1, 16);
    store<U8>(6418024u, 0, 1u);
branch10:;
    if (!(U32(load<U8>(6418456u, 0)) & 1u)) {
        browserhooks403(6418028u, 6417596u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6418456u, 0, 1u);
    }
    store<U8>(frame, 14, value13);
    store<U8>(frame, 25, value14);
    store<U8>(frame, 24, value15);
    store<U8>(frame, 26, value13);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6417596u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6417984u, 0)));
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done35;
    }
    word1 = 0u;
done35:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done39;
    }
    word1 = 0u;
done39:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6418028u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6418416u, 0)));
    }
    arg1 = copymemory(arg2, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7879
void mathusers7879(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, decimal3, decimal4, decimal1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0;
    U32 frame = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value18 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (!load<U8>(arg3, 12)) {
        value5 = load<F32>(arg1, 56);
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 16);
        value7 = load<F32>(arg2, 0);
        value8 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value11 + ((value7 * 0.0f) + (value8 * 0.0f))));
        value6 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value6 + ((value9 * 0.0f) + (value10 * 0.0f))));
        value3 = F64(value5);
        value4 = trigsine(value3);
        value12 = value6 * 0.0f;
        value5 = F32(trigcosine(value3));
        value6 = F32(value4);
        store<F32>(arg2, 12, (value12 + ((value10 * value5) - (value9 * value6))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + ((value8 * value5) - (value7 * value6))));
        store<F32>(arg2, 4, (value12 + ((value9 * value5) + (value10 * value6))));
        store<F32>(arg2, 0, (value11 + ((value7 * value5) + (value8 * value6))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
        store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    }
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = value6 * 0.062745101749897f;
    value5 = (value7 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done3;
    }
    word0 = 0u;
done3:;
    value14 = word0;
    value5 = (value7 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done5;
    }
    word0 = 0u;
done5:;
    value16 = word0;
    value5 = ((value6 * 0.6117647290229797f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done7;
    }
    word0 = 0u;
done7:;
    value17 = word0;
    if (!(U32(load<U8>(6418904u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6418876u, 0, 4294967295u);
        store<U32>(6418852u, 0, 6418788u);
        store<U32>(6418776u, 0, 6418744u);
        store<U32>(6418732u, 0, 6418476u);
        store<U64>(6418868u, 0, 4ull);
        store<U64>(6418856u, 0, 137438953472ull);
        store<U64>(6418780u, 0, 274877906944ull);
        store<U64>(6418736u, 0, 274877906944ull);
        store<U8>(6418882u, 0, 0u);
        store<U16>(6418864u, 0, 0u);
        store<U16>(6418880u, 0, 0u);
        store<U8>(6418900u, 0, 0u);
        store<U8>(6418896u, 0, 0u);
        store<U8>(6418892u, 0, 0u);
        store<U8>(6418884u, 0, 0u);
        store<U32>(6418876u, 0, 0u);
        store<U64>(arg1, 0, 1091567616ull);
        browserhooks395(6418732u, arg1);
        store<U8>(arg1, 14, 0u);
        browserhooks380(6418776u, (arg1 + 14u));
        if (((U32(load<U8>(6418880u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6418880u, 0, 0u);
        }
        store<U32>(6418868u, 0, 4u);
        if (load<U8>(6418892u, 0)) {
            arg3 = load<U32>(6418884u, 0);
            word0 = arg3;
            if (!word0) goto done12;
            value15 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value15 - 1u));
            if (value15 != 1u) goto done12;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done12:;
            store<U8>(6418892u, 0, 0u);
        }
        if (load<U8>(6418900u, 0)) {
            arg3 = load<U32>(6418896u, 0);
            word0 = arg3;
            if (word0 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6418896u, 0, 4294967295u);
            }
            store<U8>(6418900u, 0, 0u);
        }
        owners677(6418476u, 8.397113800048828, 2.25, 2.329371416312716, -1.3089966773986816, 1.8325955867767334);
        arg3 = 1u;
        do {
            value5 = F32(((F64(arg3) * 6.283185307179586) / 12.0));
            value8 = sinef(value5);
            ++arg3;
            value6 = F32(((F64(arg3) * 6.283185307179586) / 12.0));
            value9 = sinef(value6);
            value5 = cosinef(value5) * 9.0f;
            value6 = cosinef(value6) * 9.0f;
            value7 = (value5 + value6) * 0.5f;
            value8 = value8 * 9.0f;
            value9 = value9 * 9.0f;
            value10 = (value8 + value9) * 0.5f;
            value3 = F64(value5) - F64(value6);
            decimal3 = value3 * value3;
            value3 = F64(value8) - F64(value9);
            decimal3 = (__builtin_sqrt((decimal3 + (value3 * value3)))) * 0.5;
            decimal4 = F64((recordreaders651((value8 - value10), (value5 - value7))));
            owners677(6418476u, F64(value7), F64(value10), decimal3, decimal4, (F64((recordreaders651((value9 - value10), (value6 - value7))))));
        } while (arg3 != 12u);
        arg3 = load<U32>(6418780u, 0);
        word0 = arg3;
        if (!word0) goto done16;
        word0 = (arg3 + load<U32>(6418776u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done16;
        recordwriters387(6418476u);
        store<U8>(arg1, 15, 5u);
        browserhooks380(6418776u, (arg1 + 15u));
    done16:;
        if (load<U8>(6418892u, 0)) {
            arg3 = load<U32>(6418884u, 0);
            word0 = arg3;
            if (!word0) goto done18;
            value15 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value15 - 1u));
            if (value15 != 1u) goto done18;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done18:;
            store<U8>(6418892u, 0, 0u);
        }
        if (load<U8>(6418900u, 0)) {
            arg3 = load<U32>(6418896u, 0);
            word0 = arg3;
            if (word0 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6418896u, 0, 4294967295u);
            }
            store<U8>(6418900u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6418904u, 0, 1u);
    }
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done21;
    }
    word1 = 0u;
done21:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done25;
    }
    word1 = 0u;
done25:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6418476u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6418864u, 0)));
    }
    store<U8>(frame, 10, value14);
    store<U8>(frame, 17, value16);
    store<U8>(frame, 16, value17);
    store<U8>(frame, 18, value14);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 6.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value18, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7884
void mathusers7884(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value4 = load<F32>(arg2, 8);
        value3 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value3 * 0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value5 + ((value3 * 0.5403022766113281f) + (value4 * -0.8414709568023682f))));
            value5 = load<F32>(arg2, 20);
            value4 = load<F32>(arg2, 4);
            value3 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value4 * 0.8414709568023682f) + (value3 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value5 + ((value4 * 0.5403022766113281f) + (value3 * -0.8414709568023682f))));
            goto done2;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        value3 = value3 * 0.7071067690849304f;
        store<F32>(arg2, 8, (value5 + (value3 + (value4 * 0.7071067690849304f))));
        store<F32>(arg2, 0, (value5 + (value3 + (value4 * -0.7071067690849304f))));
        value3 = load<F32>(arg2, 20);
        value5 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value3 + ((value5 * 0.0f) + (value4 * 0.0f))));
        value3 = value3 * 0.0f;
        value5 = value5 * 0.7071067690849304f;
        store<F32>(arg2, 12, (value3 + (value5 + (value4 * 0.7071067690849304f))));
        store<F32>(arg2, 4, (value3 + (value5 + (value4 * -0.7071067690849304f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value4 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value4);
    value3 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value6 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value3 * 0.0f;
    value14 = F64(value4);
    value4 = F32(trigcosine(value14));
    value3 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value10 + ((value7 * value4) - (value5 * value3))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value9 * value4) - (value8 * value3))));
    store<F32>(arg2, 4, (value10 + ((value5 * value4) + (value7 * value3))));
    store<F32>(arg2, 0, (value6 + ((value8 * value4) + (value9 * value3))));
done2:;
    store<U8>(arg2, 48, 1u);
    if (!(U32(load<U8>(6419360u, 0)) & 1u)) {
        indirect410(6418932u, 327429u);
        store<U8>(6419360u, 0, 1u);
    }
    if (!(U32(load<U8>(6419792u, 0)) & 1u)) {
        browserhooks403(6419364u, 6418932u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6419792u, 0, 1u);
    }
    value12 = U32(load<U8>(arg3, 9));
    value13 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value3 = ((value4 * 0.19607843458652496f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg1 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value3 = ((value4 * 0.42352941632270813f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word1 = 0u;
done9:;
    arg3 = word1;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value4 = ((value4 * 0.7215686440467834f) + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done11;
    }
    word1 = 0u;
done11:;
    value12 = word1;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value13 = owners382(6418932u);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6419320u, 0)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6419364u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6419752u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7893
void mathusers7893(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    F64 value11 = 0, value12 = 0, value13 = 0, decimal1, decimal2;
    F64 minimum;
    F64 minimum2;
    U32 value14 = 0, frame = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, word0, word1;
    value14 = stackptr + 4294967232u;
    stackptr = value14;
    store<U64>(value14, 56, load<U64>(arg2, 16));
    store<U64>(value14, 48, load<U64>(arg2, 8));
    store<U64>(value14, 40, load<U64>(arg2, 0));
    if (load<U8>(arg3, 13)) {
        value12 = F64(load<F32>(arg1, 60));
        decimal2 = F64(load<F32>(arg3, 0)) * -0.013388613078852581;
        value11 = expmone(decimal2);
        minimum = __builtin_wasm_min_f64((-value11), 1.0);
        value13 = U32(value11 > 0.0) ? 0.0 : minimum;
        value11 = ((0.0 - value12) * value13) + value12;
        if (!U32(value13 > 0.0)) goto done4;
        if (value11 != value12) goto done4;
        value11 = nextfloat(value12, 0.0);
    done4:;
        value8 = F32(value11);
        store<F32>(arg1, 60, value8);
        value4 = load<F32>(arg2, 8);
        value5 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) >= 2u) {
            value9 = load<F32>(arg2, 20);
            value6 = load<F32>(arg2, 12);
            value7 = load<F32>(arg2, 4);
            value10 = load<F32>(arg2, 16);
            goto done5;
        }
        value3 = load<F32>(arg2, 16);
        value10 = value3 + ((value5 * 0.0f) + (value4 * 0.0f));
        store<F32>(arg2, 16, value10);
        value6 = value3 * 0.0f;
        value3 = value6 + ((value5 * -0.7833269238471985f) + (value4 * 0.6216099858283997f));
        store<F32>(arg2, 8, value3);
        value5 = value6 + ((value5 * 0.6216099858283997f) + (value4 * 0.7833269238471985f));
        store<F32>(arg2, 0, value5);
        value6 = load<F32>(arg2, 20);
        value4 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        value9 = value6 + ((value4 * 0.0f) + (value7 * 0.0f));
        store<F32>(arg2, 20, value9);
        value8 = value6 * 0.0f;
        value6 = value8 + ((value4 * -0.7833269238471985f) + (value7 * 0.6216099858283997f));
        store<F32>(arg2, 12, value6);
        value7 = value8 + ((value4 * 0.6216099858283997f) + (value7 * 0.7833269238471985f));
        store<F32>(arg2, 4, value7);
        value8 = load<F32>(arg1, 60);
        value4 = value3;
    done5:;
        store<U8>(arg2, 48, 1u);
        store<F32>(arg2, 20, (value9 + ((value7 * 0.0f) + (value6 * 0.0f))));
        store<F32>(arg2, 16, (value10 + ((value5 * 0.0f) + (value4 * 0.0f))));
        value11 = F64(value8);
        value12 = trigsine(value11);
        value8 = value9 * 0.0f;
        value3 = F32(trigcosine(value11));
        value9 = F32(value12);
        store<F32>(arg2, 12, (value8 + ((value6 * value3) - (value7 * value9))));
        value10 = value10 * 0.0f;
        store<F32>(arg2, 8, (value10 + ((value4 * value3) - (value5 * value9))));
        store<F32>(arg2, 4, (value8 + ((value7 * value3) + (value6 * value9))));
        store<F32>(arg2, 0, (value10 + ((value5 * value3) + (value4 * value9))));
        goto done2;
    }
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value3 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value4 * -0.7833269238471985f) + (value3 * 0.6216099858283997f))));
        store<F32>(arg2, 0, (value5 + ((value4 * 0.6216099858283997f) + (value3 * 0.7833269238471985f))));
        value5 = load<F32>(arg2, 20);
        value4 = load<F32>(arg2, 4);
        value3 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value4 * -0.7833269238471985f) + (value3 * 0.6216099858283997f))));
        store<F32>(arg2, 4, (value5 + ((value4 * 0.6216099858283997f) + (value3 * 0.7833269238471985f))));
        goto done2;
    }
    value12 = F64(load<F32>(arg1, 60));
    decimal2 = F64(load<F32>(arg3, 0)) * -0.013388613078852581;
    value11 = expmone(decimal2);
    minimum2 = __builtin_wasm_min_f64((-value11), 1.0);
    value13 = U32(value11 > 0.0) ? 0.0 : minimum2;
    value11 = ((0.0 - value12) * value13) + value12;
    if (!U32(value13 > 0.0)) goto done8;
    if (value11 != value12) goto done8;
    value11 = nextfloat(value12, 0.0);
done8:;
    value4 = F32(value11);
    store<F32>(arg1, 60, value4);
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value10 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value10 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value8 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value8 + ((value7 * 0.0f) + (value9 * 0.0f))));
    value11 = F64((value3 + value4));
    value12 = trigsine(value11);
    value10 = value10 * 0.0f;
    value4 = F32(trigcosine(value11));
    value3 = F32(value12);
    store<F32>(arg2, 0, (value10 + ((value5 * value4) + (value6 * value3))));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 4, (value8 + ((value7 * value4) + (value9 * value3))));
    store<F32>(arg2, 8, (value10 + ((value6 * value4) - (value5 * value3))));
    store<F32>(arg2, 12, (value8 + ((value9 * value4) - (value7 * value3))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value3 = (value4 + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word0 = 0u;
done9:;
    value17 = word0;
    value6 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value3 = (value4 + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word0 = 0u;
done11:;
    value18 = word0;
    value7 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value3 = (value4 + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done13;
    }
    word0 = 0u;
done13:;
    value19 = word0;
    value4 = value4 * 0.46666666865348816f;
    value3 = (value4 + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done15;
    }
    word0 = 0u;
done15:;
    value20 = word0;
    value3 = (value4 + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done17;
    }
    word0 = 0u;
done17:;
    value21 = word0;
    value4 = (value4 + value7) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done19;
    }
    word0 = 0u;
done19:;
    value22 = word0;
    if (!(U32(load<U8>(6421088u, 0)) & 1u)) {
        frame = clientmem::pushframe(16);
        store<U32>(6421036u, 0, 6420972u);
        store<U32>(6420960u, 0, 6420928u);
        store<U32>(6420916u, 0, 6420660u);
        store<U32>(6421060u, 0, 4294967295u);
        store<U64>(6421040u, 0, 137438953472ull);
        store<U64>(6420964u, 0, 274877906944ull);
        store<U64>(6420920u, 0, 274877906944ull);
        store<U64>(6421052u, 0, 4ull);
        store<U8>(6421066u, 0, 0u);
        store<U16>(6421064u, 0, 0u);
        store<U16>(6421048u, 0, 0u);
        store<U8>(6421084u, 0, 0u);
        store<U8>(6421080u, 0, 0u);
        store<U8>(6421076u, 0, 0u);
        store<U8>(6421068u, 0, 0u);
        store<U64>(frame, 8, 4692750812812673024ull);
        store<U64>(frame, 0, 13916122851814932480ull);
        word0 = recordwriters519(6420660u, frame, 0u, 0u);
        if (load<U8>(6421076u, 0)) {
            value16 = load<U32>(6421068u, 0);
            if (!value16) goto done23;
            value23 = load<U32>(value16, 0);
            store<U32>(value16, 0, (value23 - 1u));
            if (value23 != 1u) goto done23;
            indirect371((value16 + 4u));
            freeblock(value16);
        done23:;
            store<U8>(6421076u, 0, 0u);
        }
        if (load<U8>(6421084u, 0)) {
            value16 = load<U32>(6421080u, 0);
            if (value16 != 4294967295u) {
                releasepathid(value16);
                store<U32>(6421080u, 0, 4294967295u);
            }
            store<U8>(6421084u, 0, 0u);
        }
        clientmem::popframe(frame, 16);
        store<U8>(6421088u, 0, 1u);
    }
    if (!(U32(load<U8>(6421520u, 0)) & 1u)) {
        browserhooks403(6421092u, 6420660u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6421520u, 0, 1u);
    }
    if (!(U32(load<U8>(6421848u, 0)) & 1u)) {
        store<U8>(6421640u, 0, 3u);
        store<U64>(6421600u, 0, 4647714816528482304ull);
        store<U64>(6421592u, 0, 13871086855530741760ull);
        store<U8>(6421588u, 0, 2u);
        store<U64>(6421540u, 0, 0ull);
        store<U8>(6421536u, 0, 1u);
        store<U8>(6421692u, 0, 4u);
        store<U64>(6421644u, 0, load<U64>(4542256u, 0));
        store<U64>(6421652u, 0, load<U64>(4542264u, 0));
        store<U64>(6421660u, 0, load<U64>(4542272u, 0));
        store<U64>(6421696u, 0, load<U64>(4542280u, 0));
        store<U64>(6421704u, 0, load<U64>(4542288u, 0));
        store<U64>(6421712u, 0, load<U64>(4542296u, 0));
        store<U64>(6421720u, 0, load<U64>(4542304u, 0));
        store<U8>(6421744u, 0, 5u);
        store<U8>(6421796u, 0, 6u);
        store<U64>(6421748u, 0, load<U64>(4542312u, 0));
        store<U64>(6421756u, 0, load<U64>(4542320u, 0));
        store<U64>(6421764u, 0, load<U64>(4542328u, 0));
        store<U64>(6421772u, 0, load<U64>(4542336u, 0));
        store<U64>(6421780u, 0, load<U64>(4542344u, 0));
        store<U64>(6421800u, 0, load<U64>(4535168u, 0));
        store<U64>(6421808u, 0, load<U64>(4535176u, 0));
        store<U64>(6421816u, 0, load<U64>(4535184u, 0));
        store<U64>(6421824u, 0, load<U64>(4535192u, 0));
        store<U64>(6421832u, 0, load<U64>(4535200u, 0));
        store<U64>(6421840u, 0, load<U64>(4535208u, 0));
        store<U8>(6421848u, 0, 1u);
    }
    value11 = clockms();
    if (!load<U8>(arg3, 12)) goto done29;
    if (load<U8>(arg3, 13)) goto done29;
    store<U8>(arg1, 80, 4u);
    goto done28;
done29:;
    if (load<U8>(arg1, 72)) {
        if (value11 < load<F64>(arg1, 64)) goto done28;
        goto done30;
    }
    store<U8>(arg1, 72, 1u);
done30:;
    store<F64>(arg1, 64, (value11 + 700.0));
    arg3 = owners511(0u, 5u);
    if (arg3 == U32(load<U8>(arg1, 80))) goto done28;
    store<U32>(arg1, 60, 1086918619u);
    store<U8>(arg1, 80, arg3);
done28:;
    store<U8>(value14, 14, value17);
    store<U8>(value14, 33, value18);
    store<U8>(value14, 32, value19);
    store<U8>(value14, 34, value17);
    store<U16>(value14, 12, U32(load<U16>(value14, 32)));
    setfillcolor(arg2, (value14 + 12u));
    arg3 = owners382(6420660u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6421048u, 0)));
    }
    word0 = value14;
    value11 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done33;
    }
    word1 = 0u;
done33:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = value14;
    value11 = (__builtin_sqrt((F64(value18) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 25, word1);
    word0 = value14;
    value11 = (__builtin_sqrt((F64(value19) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done37;
    }
    word1 = 0u;
done37:;
    store<U8>(word0, 24, word1);
    store<U8>(value14, 26, arg3);
    store<U16>(value14, 8, U32(load<U16>(value14, 24)));
    setfillcolor(arg2, (value14 + 8u));
    arg3 = owners382(6421092u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6421480u, 0)));
    }
    store<U8>(value14, 6, value20);
    store<U8>(value14, 17, value21);
    store<U8>(value14, 16, value22);
    store<U8>(value14, 18, value20);
    store<U16>(value14, 4, U32(load<U16>(value14, 16)));
    setfillcolor(arg2, (value14 + 4u));
    arg1 = U32(load<U8>(arg1, 80)) * 52u;
    frame = load<U8>((arg1 + 6421536u), 0u);
    if (frame) {
        arg3 = arg1 + 6421540u;
        arg1 = arg3 + (frame << 3);
        do {
            beginpath(load<U32>(arg2, 228));
            value4 = load<F32>(arg3, 4);
            value3 = load<F32>(arg3, 0);
            applytransform(arg2);
            arcpath(load<U32>(arg2, 228), value3, value4, 2.200000047683716f, 0.0f, 6.2831854820251465f, 0u);
            fillpath(load<U32>(arg2, 228));
            arg3 = arg3 + 8u;
            word0 = arg3;
        } while (word0 != arg1);
    }
    store<U64>(arg2, 0, load<U64>(value14, 40));
    store<U64>(arg2, 16, load<U64>(value14, 56));
    store<U64>(arg2, 8, load<U64>(value14, 48));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value14, 64);
}

// 原函式 7896
void mathusers7896(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    F64 value14 = 0, value15 = 0, decimal1;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<U64>(value4, 56, load<U64>(arg2, 16));
    store<U64>(value4, 48, load<U64>(arg2, 8));
    store<U64>(value4, 40, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value6 * -0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value8 + ((value6 * 0.5403022766113281f) + (value7 * 0.8414709568023682f))));
        value8 = load<F32>(arg2, 20);
        value6 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 12, (value8 + ((value6 * -0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value8 + ((value6 * 0.5403022766113281f) + (value7 * 0.8414709568023682f))));
        goto done2;
    }
    value6 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value8 * 0.0f) + (value10 * 0.0f))));
    value7 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value7 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value14 = F64(value6);
    value15 = trigsine(value14);
    value13 = value7 * 0.0f;
    value6 = F32(trigcosine(value14));
    value7 = F32(value15);
    store<F32>(arg2, 12, (value13 + ((value12 * value6) - (value11 * value7))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value10 * value6) - (value8 * value7))));
    store<F32>(arg2, 4, (value13 + ((value11 * value6) + (value12 * value7))));
    store<F32>(arg2, 0, (value9 + ((value8 * value6) + (value10 * value7))));
    decimal1 = F64(load<F32>(arg1, 56));
    store<F32>(arg1, 56, (F32((decimal1 + ((F64(load<F32>(arg3, 0)) * -1.5) / 1000.0)))));
done2:;
    if (!(!(U32(load<U8>(6422288u, 0)) & 1u))) goto branch4;
    arg1 = clientmem::pushframe(16);
    store<U32>(6422260u, 0, 4294967295u);
    store<U32>(6422236u, 0, 6422172u);
    store<U32>(6422160u, 0, 6422128u);
    store<U32>(6422116u, 0, 6421860u);
    store<U64>(6422252u, 0, 4ull);
    store<U64>(6422240u, 0, 137438953472ull);
    store<U64>(6422164u, 0, 274877906944ull);
    store<U64>(6422120u, 0, 274877906944ull);
    store<U8>(6422266u, 0, 0u);
    store<U16>(6422248u, 0, 0u);
    store<U16>(6422264u, 0, 0u);
    store<U8>(6422284u, 0, 0u);
    store<U8>(6422280u, 0, 0u);
    store<U8>(6422276u, 0, 0u);
    store<U8>(6422268u, 0, 0u);
    store<U32>(6422260u, 0, 0u);
    store<U64>(arg1, 0, 1085066444ull);
    browserhooks395(6422116u, arg1);
    store<U8>(arg1, 15, 0u);
    browserhooks380(6422160u, (arg1 + 15u));
    if (((U32(load<U8>(6422264u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6422264u, 0, 0u);
    }
    store<U32>(6422252u, 0, 4u);
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done7;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done7;
        indirect371((value3 + 4u));
        freeblock(value3);
    done7:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    recordwriters387(6421860u);
    value3 = browserhooks421(6422116u, 3u);
    store<U64>(value3, 16, 4696857735697373595ull);
    store<U64>(value3, 8, 4685584170246836245ull);
    store<U64>(value3, 0, 4613538958606203595ull);
    store<U8>(arg1, 0, 4u);
    browserhooks380(6422160u, arg1);
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 8u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done11;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done11;
        indirect371((value3 + 4u));
        freeblock(value3);
    done11:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    store<U64>(arg1, 0, 4653808518270078157ull);
    recordwriters387(6421860u);
    browserhooks395(6422116u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6422160u, (arg1 + 15u));
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 1u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done15;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done15;
        indirect371((value3 + 4u));
        freeblock(value3);
    done15:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    recordwriters387(6421860u);
    value3 = browserhooks421(6422116u, 3u);
    store<U64>(value3, 16, 13920229776847116695ull);
    store<U64>(value3, 8, 4576885963252623270ull);
    store<U64>(value3, 0, 4683135478396895612ull);
    store<U8>(arg1, 0, 4u);
    browserhooks380(6422160u, arg1);
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 8u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done19;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done19;
        indirect371((value3 + 4u));
        freeblock(value3);
    done19:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    store<U64>(arg1, 0, 13877180559419821258ull);
    recordwriters387(6421860u);
    browserhooks395(6422116u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6422160u, (arg1 + 15u));
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 1u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done23;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done23;
        indirect371((value3 + 4u));
        freeblock(value3);
    done23:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    recordwriters387(6421860u);
    value3 = browserhooks421(6422116u, 3u);
    store<U64>(value3, 16, 3896695791486081433ull);
    store<U64>(value3, 8, 13913613394755731256ull);
    store<U64>(value3, 0, 13916282018994808877ull);
    store<U8>(arg1, 0, 4u);
    browserhooks380(6422160u, arg1);
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 8u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done27;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done27;
        indirect371((value3 + 4u));
        freeblock(value3);
    done27:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    store<U64>(arg1, 0, 3854362850049707212ull);
    recordwriters387(6421860u);
    browserhooks395(6422116u, arg1);
    store<U8>(arg1, 15, 1u);
    browserhooks380(6422160u, (arg1 + 15u));
    store<U32>(6422256u, 0, (load<U32>(6422256u, 0) | 1u));
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done31;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done31;
        indirect371((value3 + 4u));
        freeblock(value3);
    done31:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    value3 = load<U32>(6422164u, 0);
    if (!value3) goto done34;
    word0 = (value3 + load<U32>(6422160u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done34;
    recordwriters387(6421860u);
    store<U8>(arg1, 0, 5u);
    browserhooks380(6422160u, arg1);
done34:;
    if (load<U8>(6422276u, 0)) {
        value3 = load<U32>(6422268u, 0);
        if (!value3) goto done36;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done36;
        indirect371((value3 + 4u));
        freeblock(value3);
    done36:;
        store<U8>(6422276u, 0, 0u);
    }
    if (load<U8>(6422284u, 0)) {
        value3 = load<U32>(6422280u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6422280u, 0, 4294967295u);
        }
        store<U8>(6422284u, 0, 0u);
    }
    clientmem::popframe(arg1, 16);
    store<U8>(6422288u, 0, 1u);
branch4:;
    if (!(U32(load<U8>(6422720u, 0)) & 1u)) {
        browserhooks403(6422292u, 6421860u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6422720u, 0, 1u);
    }
    value3 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = value4;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = ((value6 * 0.1411764770746231f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done40;
    }
    word1 = 0u;
done40:;
    arg1 = word1;
    store<U8>(word0, 14, word1);
    word0 = value4;
    value7 = (value6 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done42;
    }
    word1 = 0u;
done42:;
    arg3 = word1;
    store<U8>(word0, 32, word1);
    word0 = value4;
    value6 = ((value6 * 0.9725490212440491f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done44;
    }
    word1 = 0u;
done44:;
    value3 = word1;
    store<U8>(word0, 33, word1);
    store<U8>(value4, 34, arg1);
    store<U16>(value4, 12, U32(load<U16>(value4, 32)));
    setfillcolor(arg2, (value4 + 12u));
    value5 = owners382(6421860u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6422248u, 0)));
    }
    word0 = value4;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done47;
    }
    word1 = 0u;
done47:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = value4;
    value14 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done49;
    }
    word1 = 0u;
done49:;
    store<U8>(word0, 25, word1);
    word0 = value4;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done51;
    }
    word1 = 0u;
done51:;
    store<U8>(word0, 24, word1);
    store<U8>(value4, 26, arg1);
    store<U16>(value4, 8, U32(load<U16>(value4, 24)));
    setfillcolor(arg2, (value4 + 8u));
    arg1 = owners382(6422292u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6422680u, 0)));
    }
    store<U8>(value4, 6, 55u);
    store<U8>(value4, 18, 55u);
    store<U16>(value4, 16, 53047u);
    store<U16>(value4, 4, 53047u);
    setfillcolor(arg2, (value4 + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 3.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U64>(arg2, 16, load<U64>(value4, 56));
    store<U64>(arg2, 8, load<U64>(value4, 48));
    store<U64>(arg2, 0, load<U64>(value4, 40));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value4, 64);
}

// 原函式 7904
void mathusers7904(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, real2;
    F64 value13 = 0, value14 = 0, decimal1;
    frame = clientmem::pushframe(96);
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value5 = load<F32>(arg2, 8);
        value6 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            value7 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value7 + ((value6 * 0.0f) + (value5 * 0.0f))));
            value7 = value7 * 0.0f;
            store<F32>(arg2, 8, (value7 + ((value6 * -0.8414709568023682f) + (value5 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value7 + ((value6 * 0.5403022766113281f) + (value5 * 0.8414709568023682f))));
            value7 = load<F32>(arg2, 20);
            value5 = load<F32>(arg2, 4);
            value6 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value7 + ((value5 * 0.0f) + (value6 * 0.0f))));
            value7 = value7 * 0.0f;
            store<F32>(arg2, 12, (value7 + ((value5 * -0.8414709568023682f) + (value6 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value7 + ((value5 * 0.5403022766113281f) + (value6 * 0.8414709568023682f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value7 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value7 + ((value6 * 0.0f) + (value5 * 0.0f))));
        value7 = value7 * 0.0f;
        store<F32>(arg2, 8, (value7 + ((value5 * 6.123234e-17f) - value6)));
        store<F32>(arg2, 0, (value7 + ((value6 * 6.123234e-17f) + value5)));
        value7 = load<F32>(arg2, 20);
        value8 = value7 * 0.0f;
        value5 = load<F32>(arg2, 4);
        real2 = value5 * 6.123234e-17f;
        value6 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value8 + (real2 + value6)));
        store<F32>(arg2, 20, (value7 + ((value5 * 0.0f) + (value6 * 0.0f))));
        store<F32>(arg2, 12, (value8 + ((value6 * 6.123234e-17f) - value5)));
        goto done2;
    }
    value5 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value7 * 0.0f) + (value8 * 0.0f))));
    value6 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value6 + ((value10 * 0.0f) + (value11 * 0.0f))));
    value13 = F64(value5);
    value14 = trigsine(value13);
    value12 = value6 * 0.0f;
    value5 = F32(trigcosine(value13));
    value6 = F32(value14);
    store<F32>(arg2, 12, (value12 + ((value11 * value5) - (value10 * value6))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value8 * value5) - (value7 * value6))));
    store<F32>(arg2, 4, (value12 + ((value10 * value5) + (value11 * value6))));
    store<F32>(arg2, 0, (value9 + ((value7 * value5) + (value8 * value6))));
    decimal1 = F64(load<F32>(arg1, 56));
    store<F32>(arg1, 56, (F32((decimal1 + ((F64(load<F32>(arg3, 0)) * -1.5) / 1000.0)))));
done2:;
    if (!(U32(load<U8>(6423176u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6423124u, 0, 6423060u);
        store<U32>(6423048u, 0, 6423016u);
        store<U32>(6423004u, 0, 6422748u);
        store<U32>(6423148u, 0, 4294967295u);
        store<U64>(6423128u, 0, 137438953472ull);
        store<U64>(6423052u, 0, 274877906944ull);
        store<U64>(6423008u, 0, 274877906944ull);
        store<U64>(6423140u, 0, 4ull);
        store<U8>(6423154u, 0, 0u);
        store<U16>(6423152u, 0, 0u);
        store<U16>(6423136u, 0, 0u);
        store<U8>(6423172u, 0, 0u);
        store<U8>(6423168u, 0, 0u);
        store<U8>(6423164u, 0, 0u);
        store<U8>(6423156u, 0, 0u);
        store<U64>(arg1, 8, 4679240013932658688ull);
        store<U64>(arg1, 0, 13902612052918140928ull);
        word0 = recordwriters519(6422748u, arg1, 0u, 0u);
        if (load<U8>(6423164u, 0)) {
            arg3 = load<U32>(6423156u, 0);
            if (!arg3) goto done7;
            value4 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value4 - 1u));
            if (value4 != 1u) goto done7;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done7:;
            store<U8>(6423164u, 0, 0u);
        }
        if (load<U8>(6423172u, 0)) {
            arg3 = load<U32>(6423168u, 0);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6423168u, 0, 4294967295u);
            }
            store<U8>(6423172u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6423176u, 0, 1u);
    }
    if (!(U32(load<U8>(6423608u, 0)) & 1u)) {
        browserhooks403(6423180u, 6422748u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6423608u, 0, 1u);
    }
    store<U8>(frame, 22, 51u);
    store<U8>(frame, 66, 51u);
    store<U16>(frame, 64, 13107u);
    store<U16>(frame, 20, 13107u);
    setfillcolor(arg2, (frame + 20u));
    arg1 = owners382(6422748u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6423136u, 0)));
    }
    store<U8>(frame, 18, 41u);
    store<U8>(frame, 58, 41u);
    store<U16>(frame, 56, 10537u);
    store<U16>(frame, 16, 10537u);
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6423180u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6423568u, 0)));
    }
    if (!(U32(load<U8>(6424040u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6423988u, 0, 6423924u);
        store<U32>(6423912u, 0, 6423880u);
        store<U32>(6423868u, 0, 6423612u);
        store<U32>(6424012u, 0, 4294967295u);
        store<U64>(6423992u, 0, 137438953472ull);
        store<U64>(6423916u, 0, 274877906944ull);
        store<U64>(6423872u, 0, 274877906944ull);
        store<U64>(6424004u, 0, 4ull);
        store<U8>(6424018u, 0, 0u);
        store<U16>(6424016u, 0, 0u);
        store<U16>(6424000u, 0, 0u);
        store<U8>(6424036u, 0, 0u);
        store<U8>(6424032u, 0, 0u);
        store<U8>(6424028u, 0, 0u);
        store<U8>(6424020u, 0, 0u);
        store<U64>(arg1, 8, 4620693220921704448ull);
        store<U64>(arg1, 0, 13844065257781723136ull);
        word0 = recordwriters519(6423612u, arg1, 0u, 0u);
        if (load<U8>(6424028u, 0)) {
            arg3 = load<U32>(6424020u, 0);
            if (!arg3) goto done15;
            value4 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value4 - 1u));
            if (value4 != 1u) goto done15;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done15:;
            store<U8>(6424028u, 0, 0u);
        }
        if (load<U8>(6424036u, 0)) {
            arg3 = load<U32>(6424032u, 0);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6424032u, 0, 4294967295u);
            }
            store<U8>(6424036u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6424040u, 0, 1u);
    }
    if (!(U32(load<U8>(6424472u, 0)) & 1u)) {
        browserhooks403(6424044u, 6423612u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6424472u, 0, 1u);
    }
    store<U8>(frame, 14, 170u);
    store<U8>(frame, 50, 170u);
    store<U16>(frame, 48, 43690u);
    store<U16>(frame, 12, 43690u);
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6423612u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6424000u, 0)));
    }
    store<U8>(frame, 10, 170u);
    store<U8>(frame, 42, 170u);
    store<U16>(frame, 40, 43690u);
    store<U16>(frame, 8, 43690u);
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6424044u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6424432u, 0)));
    }
    if (!(U32(load<U8>(6424904u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6424852u, 0, 6424788u);
        store<U32>(6424776u, 0, 6424744u);
        store<U32>(6424732u, 0, 6424476u);
        store<U32>(6424876u, 0, 4294967295u);
        store<U64>(6424856u, 0, 137438953472ull);
        store<U64>(6424780u, 0, 274877906944ull);
        store<U64>(6424736u, 0, 274877906944ull);
        store<U64>(6424868u, 0, 4ull);
        store<U8>(6424882u, 0, 0u);
        store<U16>(6424880u, 0, 0u);
        store<U16>(6424864u, 0, 0u);
        store<U8>(6424900u, 0, 0u);
        store<U8>(6424896u, 0, 0u);
        store<U8>(6424892u, 0, 0u);
        store<U8>(6424884u, 0, 0u);
        store<U64>(arg1, 8, 4679240016063365120ull);
        store<U64>(arg1, 0, 13902612052934918144ull);
        word0 = recordwriters519(6424476u, arg1, 0u, 0u);
        if (load<U8>(6424892u, 0)) {
            arg3 = load<U32>(6424884u, 0);
            if (!arg3) goto done23;
            value4 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value4 - 1u));
            if (value4 != 1u) goto done23;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done23:;
            store<U8>(6424892u, 0, 0u);
        }
        if (load<U8>(6424900u, 0)) {
            arg3 = load<U32>(6424896u, 0);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(6424896u, 0, 4294967295u);
            }
            store<U8>(6424900u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6424904u, 0, 1u);
    }
    if (!(U32(load<U8>(6425336u, 0)) & 1u)) {
        browserhooks403(6424908u, 6424476u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6425336u, 0, 1u);
    }
    store<U8>(frame, 6, 90u);
    store<U8>(frame, 34, 90u);
    store<U16>(frame, 32, 35528u);
    store<U16>(frame, 4, 35528u);
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6424476u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6424864u, 0)));
    }
    store<U8>(frame, 2, 73u);
    store<U8>(frame, 26, 73u);
    store<U16>(frame, 24, 28834u);
    store<U16>(frame, 0, 28834u);
    setfillcolor(arg2, frame);
    arg1 = owners382(6424908u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6425296u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

// 原函式 7910
void mathusers7910(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        value8 = load<F32>(arg2, 16);
        value6 = load<F32>(arg2, 0);
        value7 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 8, (value8 + ((value6 * 0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value8 + ((value6 * 0.5403022766113281f) + (value7 * -0.8414709568023682f))));
        value8 = load<F32>(arg2, 20);
        value6 = load<F32>(arg2, 4);
        value7 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
        value8 = value8 * 0.0f;
        store<F32>(arg2, 12, (value8 + ((value6 * 0.8414709568023682f) + (value7 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value8 + ((value6 * 0.5403022766113281f) + (value7 * -0.8414709568023682f))));
        goto done3;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.003;
    value6 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value6);
    value7 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value7 + ((value8 * 0.0f) + (value10 * 0.0f))));
    value9 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value13 = value7 * 0.0f;
    value14 = F64(value6);
    value6 = F32(trigcosine(value14));
    value7 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value13 + ((value10 * value6) - (value8 * value7))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value12 * value6) - (value11 * value7))));
    store<F32>(arg2, 4, (value13 + ((value8 * value6) + (value10 * value7))));
    store<F32>(arg2, 0, (value9 + ((value11 * value6) + (value12 * value7))));
done3:;
    store<U8>(arg2, 48, 1u);
done2:;
    if (!(U32(load<U8>(6425776u, 0)) & 1u)) {
        mathusers2589(6425348u, 6u, 10.0f);
        store<U8>(6425776u, 0, 1u);
    }
    if (!(U32(load<U8>(6426208u, 0)) & 1u)) {
        mathusers2589(6425780u, 5u, 4.0f);
        store<U8>(6426208u, 0, 1u);
    }
    if (!(U32(load<U8>(6426640u, 0)) & 1u)) {
        browserhooks403(6426212u, 6425348u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6426640u, 0, 1u);
    }
    if (!(U32(load<U8>(6427072u, 0)) & 1u)) {
        browserhooks403(6426644u, 6425780u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6427072u, 0, 1u);
    }
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value6 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value7 = ((value6 * 0.7882353067398071f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done9;
    }
    word1 = 0u;
done9:;
    arg1 = word1;
    store<U8>(word0, 6, word1);
    store<U8>(frame, 18, arg1);
    word0 = frame;
    value7 = ((value6 * 0.5803921818733215f) + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done11;
    }
    word1 = 0u;
done11:;
    arg3 = word1;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value6 = (value6 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done13;
    }
    word1 = 0u;
done13:;
    value4 = word1;
    store<U8>(word0, 16, word1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done15;
    }
    word0 = 0u;
done15:;
    arg1 = word0;
    value14 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done17;
    }
    word0 = 0u;
done17:;
    value4 = word0;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done19;
    }
    word0 = 0u;
done19:;
    arg3 = word0;
    value5 = owners382(6425348u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6425736u, 0)));
    }
    store<U8>(frame, 2, arg1);
    store<U8>(frame, 9, arg3);
    store<U8>(frame, 8, value4);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6426212u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6426600u, 0)));
    }
    arg1 = owners382(6425780u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6426168u, 0)));
    }
    arg1 = owners382(6426644u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6427032u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7924
void mathusers7924(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0, word1;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, real2;
    F64 value12 = 0, value13 = 0, decimal1;
    frame = clientmem::pushframe(96);
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value4 = load<F32>(arg2, 8);
        value5 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            value6 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value4 * 0.0f))));
            value6 = value6 * 0.0f;
            store<F32>(arg2, 8, (value6 + ((value5 * 0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value6 + ((value5 * 0.5403022766113281f) + (value4 * -0.8414709568023682f))));
            value6 = load<F32>(arg2, 20);
            value4 = load<F32>(arg2, 4);
            value5 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value6 + ((value4 * 0.0f) + (value5 * 0.0f))));
            value6 = value6 * 0.0f;
            store<F32>(arg2, 12, (value6 + ((value4 * 0.8414709568023682f) + (value5 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value6 + ((value4 * 0.5403022766113281f) + (value5 * -0.8414709568023682f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value6 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value4 * 0.0f))));
        value6 = value6 * 0.0f;
        store<F32>(arg2, 8, (value6 + (value5 + (value4 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value6 + ((value5 * 6.123234e-17f) - value4)));
        value6 = load<F32>(arg2, 20);
        value7 = value6 * 0.0f;
        value4 = load<F32>(arg2, 4);
        real2 = value4 * 6.123234e-17f;
        value5 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value7 + (real2 - value5)));
        store<F32>(arg2, 20, (value6 + ((value4 * 0.0f) + (value5 * 0.0f))));
        store<F32>(arg2, 12, (value7 + (value4 + (value5 * 6.123234e-17f))));
        goto done2;
    }
    value4 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value8 + ((value6 * 0.0f) + (value7 * 0.0f))));
    value5 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value5 + ((value9 * 0.0f) + (value10 * 0.0f))));
    value12 = F64(value4);
    value13 = trigsine(value12);
    value11 = value5 * 0.0f;
    value4 = F32(trigcosine(value12));
    value5 = F32(value13);
    store<F32>(arg2, 12, (value11 + ((value10 * value4) - (value9 * value5))));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + ((value7 * value4) - (value6 * value5))));
    store<F32>(arg2, 4, (value11 + ((value9 * value4) + (value10 * value5))));
    store<F32>(arg2, 0, (value8 + ((value6 * value4) + (value7 * value5))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6427968u, 0)) & 1u)) {
        indirect410(6427540u, 411374u);
        store<U8>(6427968u, 0, 1u);
    }
    if (!(U32(load<U8>(6428400u, 0)) & 1u)) {
        browserhooks403(6427972u, 6427540u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6428400u, 0, 1u);
    }
    store<U8>(frame, 22, 31u);
    store<U8>(frame, 66, 31u);
    store<U16>(frame, 64, 23421u);
    store<U16>(frame, 20, 23421u);
    setfillcolor(arg2, (frame + 20u));
    arg1 = owners382(6427540u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6427928u, 0)));
    }
    store<U8>(frame, 18, 25u);
    store<U8>(frame, 58, 25u);
    store<U16>(frame, 56, 19045u);
    store<U16>(frame, 16, 19045u);
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6427972u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6428360u, 0)));
    }
    if (!(U32(load<U8>(6428832u, 0)) & 1u)) {
        indirect410(6428404u, 403550u);
        store<U8>(6428832u, 0, 1u);
    }
    if (!(U32(load<U8>(6429264u, 0)) & 1u)) {
        browserhooks403(6428836u, 6428404u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6429264u, 0, 1u);
    }
    store<U8>(frame, 14, 85u);
    store<U8>(frame, 50, 85u);
    store<U16>(frame, 48, 21845u);
    store<U16>(frame, 12, 21845u);
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6428404u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6428792u, 0)));
    }
    store<U8>(frame, 10, 69u);
    store<U8>(frame, 42, 69u);
    store<U16>(frame, 40, 17733u);
    store<U16>(frame, 8, 17733u);
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6428836u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6429224u, 0)));
    }
    if (!(U32(load<U8>(6429696u, 0)) & 1u)) {
        indirect410(6429268u, 411265u);
        store<U8>(6429696u, 0, 1u);
    }
    if (!(U32(load<U8>(6430128u, 0)) & 1u)) {
        browserhooks403(6429700u, 6429268u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6430128u, 0, 1u);
    }
    store<U8>(frame, 6, 85u);
    store<U8>(frame, 34, 85u);
    store<U16>(frame, 32, 21845u);
    store<U16>(frame, 4, 21845u);
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6429268u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6429656u, 0)));
    }
    store<U8>(frame, 2, 69u);
    store<U8>(frame, 26, 69u);
    store<U16>(frame, 24, 17733u);
    store<U16>(frame, 0, 17733u);
    setfillcolor(arg2, frame);
    arg1 = owners382(6429700u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6430088u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

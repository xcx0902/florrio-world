#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 452
void mathusers452(U32 input) {
    U32 value1 = 0, frame = 0, word3;
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal0;
    F64 magnitude;
    frame = clientmem::pushframe(16);
    entities::poseview{input}.setready(1u);
    value1 = entities::poseview{input}.owner();
    if (!(U32(entities::entityview{value1}.parentflags()) & 4u)) {
        decimal0 = 0.0;
        goto done2;
    }
    decimal0 = 0.0;
    value1 = entities::entityview{value1}.parent();
    if (!value1) goto done2;
    value1 = entities::entityview{value1}.pose();
    if (!entities::poseview{value1}.ready()) {
        mathusers452(value1);
    }
    value3 = entities::poseview{value1}.worldangle();
    value6 = entities::poseview{value1}.worldx();
    decimal0 = entities::poseview{value1}.worldy();
done2:;
    value9 = decimal0;
    recordwriters2548(frame, input);
    value4 = load<F64>(frame, 8);
    value5 = load<F64>(frame, 0);
    magnitude = __builtin_fabs(value3);
    if (!U32(magnitude >= 2.220446049250313e-16)) {
        value7 = value4;
        goto done5;
    }
    value8 = trigcosine(value3);
    value10 = trigsine(value3);
    value7 = (value5 * value10) + (value8 * value4);
    value5 = (value5 * value8) - (value10 * value4);
done5:;
    entities::poseview{input}.setworldy((value9 + value7));
    entities::poseview{input}.setworldx((value6 + value5));
    value4 = recordreaders994((input + 128u));
    word3 = load<U32>(input, 384) & 1u;
    entities::poseview{input}.setworldangle(((word3 ? -0.0 : value3) + F64(F32(value4))));
    clientmem::popframe(frame, 16);
}

// 原函式 483
U32 mathusers483(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2, word3, word4;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 magnitude;
    F32 value20 = 0, real0, real1, real2, real3;
    U64 wide1, wide2;
    frame = clientmem::pushframe(208);
    value12 = load<F32>(arg2, 8);
    value19 = load<F32>(arg2, 0);
    value11 = value12 - value19;
    if (value11 < 0.0f) goto done2;
    value13 = load<F32>(arg2, 12);
    value10 = load<F32>(arg2, 4);
    value14 = value13 - value10;
    if (value14 < 0.0f) goto done2;
    arg2 = load<U32>(arg1, 304);
    arg3 = values905(arg3, 360.0f);
    if (arg4 != 0.0f) goto done5;
    if (U32(arg3 != 0.0f) & U32(arg3 != 360.0f)) goto done5;
    value10 = F32(((F64(value13) + F64(value10)) * 0.5));
    goto done4;
done5:;
    if (value11 != 0.0f) goto done3;
    if (value14 != 0.0f) goto done3;
done4:;
    value6 = arg1 + 300u;
    value5 = U32(__builtin_bit_cast(U32, value10));
    value7 = U32(__builtin_bit_cast(U32, value12));
    if (!arg2) {
        store<U64>(frame, 8, (U64(value7) | (U64(value5) << (32ull & 63))));
        store<U32>(arg1, 400, load<U32>(arg1, 260));
        browserhooks395((arg1 + 256u), (frame + 8u));
        store<U8>(frame, 168, 0u);
        browserhooks380(value6, (frame + 168u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
        goto done2;
    }
    store<U64>(frame, 8, (U64(value7) | (U64(value5) << (32ull & 63))));
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), (frame + 8u));
    store<U8>(frame, 168, 1u);
    browserhooks380(value6, (frame + 168u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    goto done2;
done3:;
    value8 = arg3 * 0.01745329238474369f;
    value9 = cosinef(value8);
    word3 = __builtin_fabsf(value9) <= 1.52587890625e-05f;
    value15 = word3 ? 0.0f : value9;
    store<F32>(frame, 160, value15);
    value8 = sinef(value8);
    word3 = __builtin_fabsf(value8) <= 1.52587890625e-05f;
    value16 = word3 ? 0.0f : value8;
    store<F32>(frame, 164, value16);
    arg3 = (arg3 + arg4) * 0.01745329238474369f;
    value17 = cosinef(arg3);
    value20 = sinef(arg3);
    word2 = __builtin_fabsf(value20) <= 1.52587890625e-05f;
    value8 = word2 ? 0.0f : value20;
    word3 = __builtin_fabsf(value17) <= 1.52587890625e-05f;
    value9 = word3 ? 0.0f : value17;
    if (value15 != value9) goto done8;
    if (value8 != value16) goto done8;
    magnitude = __builtin_fabsf(arg4);
    if (!U32(magnitude < 360.0f)) goto done8;
    if (!U32(magnitude > 359.0f)) goto done8;
    value18 = __builtin_copysignf(0.001953125f, arg4);
    do {
        arg3 = arg3 - value18;
        value8 = sinef(arg3);
        word2 = __builtin_fabsf(value8) <= 1.52587890625e-05f;
        value8 = word2 ? 0.0f : value8;
        value9 = cosinef(arg3);
        word3 = __builtin_fabsf(value9) <= 1.52587890625e-05f;
        value9 = word3 ? 0.0f : value9;
        if (value15 != value9) goto done8;
    } while (value8 == value16);
done8:;
    value6 = U32(!arg2);
    if (value9 != value15) goto done10;
    if (value8 != value16) goto done10;
    store<F32>(frame, 156, (((value14 * 0.5f) * value20) + (F32(((F64(value13) + F64(value10)) * 0.5)))));
    store<F32>(frame, 152, (((value11 * 0.5f) * value17) + (F32(((F64(value12) + F64(value19)) * 0.5)))));
    recordwriters1395(value6, arg1, (frame + 152u));
    goto done2;
done10:;
    store<U64>(frame, 196, 4575657221408423936ull);
    store<U64>(frame, 188, 0ull);
    store<U64>(frame, 172, 0ull);
    arg3 = value11 * 0.5f;
    store<F32>(frame, 168, arg3);
    value11 = value14 * 0.5f;
    store<F32>(frame, 184, value11);
    arg2 = 0u;
    store<U32>(frame, 180, 0u);
    value5 = U32(arg3 == 0.0f) ? 0u : U32(U32(value11 != 0.0f) << 4);
    word1 = value5;
    value5 = value5 | 2u;
    store<U32>(frame, 204, U32(U32(arg3 == 1.0f) ? U32(U32(value11 == 1.0f) ? word1 : value5) : value5));
    value7 = recordwriters1905((frame + 168u), (F32(((F64(value19) + F64(value12)) * 0.5))), (F32(((F64(value10) + F64(value13)) * 0.5))));
    value5 = indirect1906((frame + 160u), value9, value8, U32(!U32(arg4 > 0.0f)), value7, (frame + 8u));
    word0 = value5;
    if (!word0) {
        arg3 = load<F32>(value7, 0);
        arg4 = load<F32>(frame, 172);
        arg2 = load<U32>(frame, 204);
        word0 = arg2;
        if ((word0 & 192u) == 128u) {
            word4 = load<F32>(frame, 200) != 1.0f;
            word3 = load<F32>(frame, 196) != 0.0f;
            word2 = load<F32>(frame, 192) != 0.0f;
            word0 = word2 ? 15u : (word3 ? 15u : (word4 ? 15u : 192u));
            goto done14;
        }
        word0 = arg2;
    done14:;
        if (!(word0 & 8u)) goto done12;
        real0 = load<F32>(frame, 188);
        real1 = value9 * load<F32>(frame, 180);
        real0 = real0 + (real1 + (value8 * load<F32>(frame, 184)));
        real2 = load<F32>(frame, 200);
        real3 = value9 * load<F32>(frame, 192);
        value10 = real2 + (real3 + (value8 * load<F32>(frame, 196)));
        value12 = U32(value10 != 0.0f) ? (1.0f / value10) : value10;
        value10 = real0 * value12;
        real0 = (load<F32>(frame, 176) + ((value9 * arg3) + (value8 * arg4))) * value12;
        goto done11;
    }
    value7 = (value5 << 1) | 1u;
    browserhooks1029(arg1, value7, value7, 0u);
    recordwriters1395(value6, arg1, (frame + 8u));
    if (S32(value5) <= 0) goto done2;
    do {
        value6 = (frame + 8u) + (arg2 * 28u);
        wide1 = load<U64>(value6, 8);
        wide2 = load<U64>(value6, 16);
        real3 = load<F32>(value6, 24);
        word0 = browserhooks642(arg1, wide1, wide2, real3);
        ++arg2;
        word0 = arg2;
    } while (word0 != value5);
    goto done2;
done12:;
    real0 = load<F32>(frame, 188);
    real1 = value9 * load<F32>(frame, 180);
    value10 = real0 + (real1 + (load<F32>(frame, 184) * value8));
    real0 = load<F32>(frame, 176) + ((value9 * arg3) + (arg4 * value8));
done11:;
    arg3 = real0;
    store<F32>(frame, 156, value10);
    store<F32>(frame, 152, arg3);
    recordwriters1395(value6, arg1, (frame + 152u));
done2:;
    clientmem::popframe(frame, 208);
    return arg1;
}

// 原函式 878
void mathusers878(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 worldactive2;
    U32 worldactive3;
    U32 worldactive4;
    U32 worldactive5;
    U32 worldactive6;
    U32 worldactive7;
    U32 worldactive8;
    U32 worldactive9;
    U32 word1, word2, word5;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 real0, real1, real2, real4;
    F64 value19 = 0, value20 = 0, decimal1, decimal0, decimal3;
    frame = clientmem::pushframe(48);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    store<U8>(frame, 6, 88u);
    store<U8>(frame, 18, 88u);
    store<U16>(frame, 16, 49766u);
    store<U16>(frame, 4, 49766u);
    setfillcolor(value2, (frame + 4u));
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    value4 = (arg2 * 428u) + 6283632u;
    value5 = owners382(value4);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(value2);
        word0 = load<U32>(value2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(value4, 388)));
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done8;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive2 ? clientmem::worldbase : 0u), 12u))) goto done8;
    word0 = 0u;
    if (!load<U8>(5661264u, 0)) goto done9;
    word0 = 0u;
    decimal1 = (load<F64>(5661256u, 0) + 82800.0) + 82800.0;
    word2 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal1 - load<F64>(word2, 536)) <= 0.0) goto done9;
    word0 = load<U32>(5661280u, 0);
    word0 = urem(word0, 7u);
done9:;
    if (word0 != arg2) goto done8;
    if (clientstate::discoveryinit::get()) goto done10;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done10;
    strings394();
    clientstate::discoveryloaded::set(1u);
done10:;
    if (!clientstate::discoveryactive::get()) goto done8;
    worldactive3 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive3 ? clientmem::worldbase : 0u), 12u))) goto done8;
    if (!load<U8>(5661264u, 0)) goto done7;
    decimal0 = load<F64>(5661256u, 0) + 82800.0;
    word1 = load<U32>((worldactive3 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal0 - load<F64>(word1, 536)) <= 0.0) goto done7;
done8:;
    if (clientstate::discoveryinit::get()) goto done11;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done11;
    strings394();
    clientstate::discoveryloaded::set(1u);
done11:;
    if (!clientstate::discoveryactive::get()) goto done12;
    worldactive4 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive4 ? clientmem::worldbase : 0u), 12u))) goto done12;
    if (!load<U8>(5661264u, 0)) goto done12;
    decimal0 = load<F64>(5661256u, 0) + 3600.0;
    word1 = load<U32>((worldactive4 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal0 - load<F64>(word1, 536)) <= 0.0) goto done12;
    if (clientstate::discoveryinit::get()) goto done13;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done13;
    strings394();
    clientstate::discoveryloaded::set(1u);
done13:;
    if (!clientstate::discoveryactive::get()) goto done12;
    worldactive5 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive5 ? clientmem::worldbase : 0u), 12u))) goto done12;
    if (!load<U8>(5661264u, 0)) goto done12;
    decimal0 = (load<F64>(5661256u, 0) + 82800.0) + 82800.0;
    word1 = load<U32>((worldactive5 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal0 - load<F64>(word1, 536)) <= 0.0) goto done12;
    word0 = load<U32>(5661280u, 0);
    if (urem(word0, 7u) > arg2) goto done7;
done12:;
    if (clientstate::discoveryinit::get()) goto done14;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done14;
    strings394();
    clientstate::discoveryloaded::set(1u);
done14:;
    if (!clientstate::discoveryactive::get()) goto done6;
    worldactive6 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive6 ? clientmem::worldbase : 0u), 12u))) goto done6;
    if (!load<U8>(5661264u, 0)) goto done6;
    value19 = load<F64>(5661256u, 0);
    decimal0 = value19;
    word1 = load<U32>((worldactive6 ? clientmem::worldbase : 0u), 1396u);
    value20 = load<F64>(word1, 536);
    if (((decimal0 + 3600.0) - value20) <= 0.0) goto done6;
    if ((((value19 + 82800.0) + 82800.0) - value20) <= 0.0) goto done7;
    word0 = load<U32>(5661280u, 0);
    if (urem(word0, 7u)) goto done6;
done7:;
    if (clientstate::discoveryinit::get()) goto done15;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done15;
    strings394();
    clientstate::discoveryloaded::set(1u);
done15:;
    if (!clientstate::discoveryactive::get()) goto done18;
    worldactive7 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive7 ? clientmem::worldbase : 0u), 12u))) goto done18;
    if (!load<U8>(5661264u, 0)) goto done18;
    decimal0 = 0.3;
    decimal1 = load<F64>(5661256u, 0) + 3600.0;
    word2 = load<U32>((worldactive7 ? clientmem::worldbase : 0u), 1396u);
    if (!(!U32((decimal1 - load<F64>(word2, 536)) <= 0.0))) {
    done18:;
        decimal0 = 0.2;
    }
    decimal1 = (F64(arg2) * -0.9) + load<F64>(6287048u, 0);
    value9 = F32((decimal0 * ((trigcosine(decimal1) * -0.5) + 0.5)));
    value7 = value9 * 255.0f;
    value9 = 1.0f - value9;
    value8 = value7 + (value9 * 99.0f);
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done16;
    }
    word0 = 0u;
done16:;
    value2 = word0;
    value8 = value7 + (value9 * 231.0f);
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done20;
    }
    word0 = 0u;
done20:;
    value5 = word0;
    value7 = value7 + (value9 * 255.0f);
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        value4 = U32(__builtin_wasm_trunc_u_i32_f32(value7));
        goto done5;
    }
    value4 = 0u;
    goto done5;
done6:;
    if (clientstate::discoveryinit::get()) goto done23;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done23;
    strings394();
    clientstate::discoveryloaded::set(1u);
done23:;
    if (!clientstate::discoveryactive::get()) goto done24;
    worldactive8 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive8 ? clientmem::worldbase : 0u), 12u))) goto done24;
    if (!load<U8>(5661264u, 0)) goto done24;
    decimal0 = (load<F64>(5661256u, 0) + 82800.0) + 82800.0;
    word1 = load<U32>((worldactive8 ? clientmem::worldbase : 0u), 1396u);
    if ((decimal0 - load<F64>(word1, 536)) <= 0.0) goto done24;
    word0 = load<U32>(5661280u, 0);
    if (urem(word0, 7u) <= arg2) goto done24;
    value2 = 80u;
    value5 = 187u;
    value4 = 207u;
    goto done5;
done24:;
    if (clientstate::discoveryinit::get()) goto done25;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done25;
    strings394();
    clientstate::discoveryloaded::set(1u);
done25:;
    if (!clientstate::discoveryactive::get()) goto done26;
    worldactive9 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive9 ? clientmem::worldbase : 0u), 12u))) goto done26;
    if (!load<U8>(5661264u, 0)) goto done26;
    value19 = load<F64>(5661256u, 0) + 82800.0;
    decimal0 = value19;
    word1 = load<U32>((worldactive9 ? clientmem::worldbase : 0u), 1396u);
    value20 = load<F64>(word1, 536);
    if ((decimal0 - value20) <= 0.0) goto done26;
    value2 = 80u;
    value5 = 187u;
    value4 = 207u;
    if (((value19 + 82800.0) - value20) <= 0.0) goto done5;
    word0 = load<U32>(5661280u, 0);
    if (!urem(word0, 7u)) goto done5;
done26:;
    value4 = 183u;
    value5 = 183u;
    value2 = 183u;
done5:;
    word0 = load<U32>(arg1, 0);
    value6 = load<U32>(word0, 0);
    store<U8>(frame, 2, value2);
    store<U8>(frame, 9, value5);
    store<U8>(frame, 8, value4);
    store<U8>(frame, 10, value2);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(value6, frame);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    value4 = (arg2 * 428u) + 6280624u;
    value5 = owners382(value4);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(value2);
        word0 = load<U32>(value2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(value4, 388)));
    }
    value2 = arg2 << 3;
    value13 = load<F32>((value2 + 6286632u), 0u);
    value11 = load<F32>((value2 + 6286636u), 0u);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    arg2 = arg2 * 48u;
    value2 = arg2 + 6286704u;
    value14 = paths389(value2);
    value15 = load<F32>((arg2 + 6286744u), 0u);
    value7 = load<F32>((arg2 + 6286748u), 0u);
    store<U64>(frame, 40, load<U64>(arg1, 16));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value16 = load<F32>(arg1, 16);
    value10 = value16 * 0.0f;
    value9 = load<F32>(arg1, 0);
    value8 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value10 + (value9 + (value8 * 0.0f))));
    store<F32>(arg1, 8, (value10 + (value8 + (value9 * 0.0f))));
    value17 = load<F32>(arg1, 20);
    value18 = value17 * 0.0f;
    value10 = load<F32>(arg1, 4);
    value12 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value18 + (value10 + (value12 * 0.0f))));
    store<F32>(arg1, 12, (value18 + (value12 + (value10 * 0.0f))));
    real0 = value8;
    value8 = F32((F64(value11) + ((F64((F32((F64(value7) * -1.4))))) * 0.5)));
    value11 = real0 * value8;
    word0 = arg1;
    real1 = value16;
    real2 = value9;
    decimal3 = F64(value13);
    real4 = value14;
    value7 = value7 * value15;
    value7 = value7 + value7;
    if (__builtin_fabsf(value7) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done28;
    }
    word5 = 2147483648u;
done28:;
    value7 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value7) + value11)));
    store<F32>(arg1, 20, (value17 + ((value10 * value7) + (value12 * value8))));
    paths401(value2, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 987
void mathusers987(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5) {
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, real0, real1;
    F32 real2, real3, real4;
    U32 frame = 0, word0, word5, word4;
    F64 value16 = 0, value17 = 0, decimal3;
    frame = clientmem::pushframe(32);
    value11 = paths389(arg1);
    value10 = load<F32>(arg1, 40);
    value5 = load<F32>(arg1, 44);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value7 = value12 * 0.0f;
    value6 = load<F32>(arg2, 0);
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value7 + (value6 + (value8 * 0.0f))));
    store<F32>(arg2, 8, (value7 + (value8 + (value6 * 0.0f))));
    value13 = load<F32>(arg2, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value14 + (value7 + (value9 * 0.0f))));
    store<F32>(arg2, 12, (value14 + (value9 + (value7 * 0.0f))));
    arg4 = F32((F64(arg4) + ((F64((F32((F64(value5) * -1.4))))) * 0.5)));
    value8 = value8 * arg4;
    word0 = arg2;
    real1 = value12;
    real2 = value6;
    decimal3 = F64(arg3);
    real4 = value11;
    value5 = value5 * value10;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word5 = 2147483648u;
done2:;
    arg3 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * arg3) + value8)));
    store<F32>(arg2, 20, (value13 + ((value7 * arg3) + (value9 * arg4))));
    if (__builtin_fabsf(arg5) > 1.1920928955078125e-07f) {
        value11 = paths389(arg1);
        value10 = load<F32>(arg1, 40);
        value6 = load<F32>(arg1, 44);
        store<U8>(arg2, 48, 1u);
        value8 = load<F32>(arg2, 20);
        arg3 = load<F32>(arg2, 12);
        arg4 = load<F32>(arg2, 4);
        value16 = F64(arg5);
        value17 = trigsine(value16);
        value5 = value8 * 0.0f;
        value7 = value5 + (arg3 + (arg4 * 0.0f));
        arg5 = F32(trigcosine(value16));
        value9 = value5 + (arg4 + (arg3 * 0.0f));
        value5 = F32(value17);
        value12 = (value7 * arg5) - (value9 * value5);
        real0 = arg3;
        arg3 = (F32((F64(value6) * 1.4))) * 0.5f;
        value13 = real0 * arg3;
        word0 = arg2;
        real1 = value8;
        real2 = arg4;
        real3 = value11;
        value6 = value6 * value10;
        value6 = value6 + value6;
        if (__builtin_fabsf(value6) < 2147483648.0f) {
            word4 = __builtin_wasm_trunc_s_i32_f32(value6);
            goto done5;
        }
        word4 = 2147483648u;
    done5:;
        arg4 = (real3 + (F32(S32((word4 << 1))))) * 0.5f;
        value6 = real1 + ((real2 * arg4) + value13);
        value13 = value6 + ((value9 * 0.0f) + (value7 * 0.0f));
        value8 = value6 * 0.0f;
        value6 = value8 + ((value9 * arg5) + (value7 * value5));
        value14 = -arg4;
        value8 = value8 + value12;
        store<F32>(word0, 20, (value13 + ((value6 * value14) - (value8 * arg3))));
        value12 = load<F32>(arg2, 16);
        value10 = value12 * 0.0f;
        value7 = load<F32>(arg2, 0);
        value9 = load<F32>(arg2, 8);
        value11 = value10 + (value7 + (value9 * 0.0f));
        value10 = value10 + ((value7 * 0.0f) + value9);
        arg4 = value12 + ((value7 * arg4) + (value9 * arg3));
        value7 = ((value11 * 0.0f) + (value10 * 0.0f)) + arg4;
        value9 = arg4 * 0.0f;
        arg4 = value9 + ((value11 * arg5) + (value10 * value5));
        arg5 = value9 + ((value10 * arg5) - (value11 * value5));
        store<F32>(arg2, 16, (value7 + ((arg4 * value14) - (arg5 * arg3))));
        arg3 = value13 * 0.0f;
        store<F32>(arg2, 12, (arg3 + ((value6 * 0.0f) + value8)));
        value5 = value7 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((arg4 * 0.0f) + arg5)));
        store<F32>(arg2, 4, (arg3 + (value6 + (value8 * 0.0f))));
        store<F32>(arg2, 0, (value5 + (arg4 + (arg5 * 0.0f))));
    }
    paths401(arg1, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 1104
void mathusers1104(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, real1, real2;
    F64 value17 = 0, decimal1;
    frame = clientmem::pushframe(1376);
    store<U64>((frame + 1368u), 0u, load<U64>(arg2, 16));
    store<U64>((frame + 1360u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 1352, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value9 = load<F32>(arg2, 8);
        value10 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value11 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value11 + ((value10 * 0.0f) + (value9 * 0.0f))));
            value11 = value11 * 0.0f;
            store<F32>(arg2, 8, (value11 + ((value10 * 0.8414709568023682f) + (value9 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value11 + ((value10 * 0.5403022766113281f) + (value9 * -0.8414709568023682f))));
            value11 = load<F32>(arg2, 20);
            value9 = load<F32>(arg2, 4);
            value10 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
            value11 = value11 * 0.0f;
            store<F32>(arg2, 12, (value11 + ((value9 * 0.8414709568023682f) + (value10 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value11 + ((value9 * 0.5403022766113281f) + (value10 * -0.8414709568023682f))));
            goto done2;
        }
        value11 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value11 + ((value10 * 0.0f) + (value9 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + (value10 + (value9 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value11 + ((value10 * 6.123234e-17f) - value9)));
        value11 = load<F32>(arg2, 20);
        value12 = value11 * 0.0f;
        value9 = load<F32>(arg2, 4);
        real2 = value9 * 6.123234e-17f;
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value12 + (real2 - value10)));
        store<F32>(arg2, 20, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
        store<F32>(arg2, 12, (value12 + (value9 + (value10 * 6.123234e-17f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value9 = F32((decimal1 + F64(load<F32>(arg1, 0))));
    store<F32>(arg1, 0, value9);
    value10 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value10 + ((value11 * 0.0f) + (value12 * 0.0f))));
    value13 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value13 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value16 = value10 * 0.0f;
    value17 = F64(value9);
    value9 = F32(trigcosine(value17));
    value10 = F32(trigsine(value17));
    store<F32>(arg2, 12, (value16 + ((value12 * value9) - (value11 * value10))));
    value13 = value13 * 0.0f;
    store<F32>(arg2, 8, (value13 + ((value15 * value9) - (value14 * value10))));
    store<F32>(arg2, 4, (value16 + ((value11 * value9) + (value12 * value10))));
    store<F32>(arg2, 0, (value13 + ((value14 * value9) + (value15 * value10))));
done2:;
    store<U8>(arg2, 48, 1u);
    arg1 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 8));
    word0 = arg4;
    value9 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    real1 = value9 * (F32((F64(U32(load<U8>(arg4, 2))) / 255.0)));
    value10 = (real1 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done5;
    }
    word1 = 0u;
done5:;
    arg3 = word1;
    store<U8>(word0, 2, word1);
    word0 = arg4;
    value10 = ((value9 * (F32((F64(U32(load<U8>(arg4, 1))) / 255.0)))) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done7;
    }
    word1 = 0u;
done7:;
    value7 = word1;
    store<U8>(word0, 1, word1);
    word0 = arg4;
    value9 = ((value9 * (F32((F64(U32(load<U8>(arg4, 0))) / 255.0)))) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done9;
    }
    word1 = 0u;
done9:;
    value6 = word1;
    store<U8>(word0, 0, word1);
    if (!(U32(load<U8>(6382152u, 0)) & 1u)) {
        arg1 = frame + 920u;
        indirect410(arg1, 423461u);
        browserhooks403(6381724u, arg1, 3.0f, 1u, 1u, 1.0f);
        owners443(arg1);
        store<U8>(6382152u, 0, 1u);
    }
    word0 = frame;
    value17 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done12;
    }
    word1 = 0u;
done12:;
    arg1 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg3 = word1;
    store<U8>(word0, 913, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done16;
    }
    word1 = 0u;
done16:;
    value6 = word1;
    store<U8>(word0, 912, word1);
    store<U8>(frame, 914, arg1);
    store<U16>(frame, 20, U32(load<U16>(frame, 912)));
    setfillcolor(arg2, (frame + 20u));
    value7 = owners382(6381724u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6382112u, 0)));
    }
    if (!(U32(load<U8>(6382584u, 0)) & 1u)) {
        indirect410(6382156u, 413583u);
        store<U8>(6382584u, 0, 1u);
    }
    if (arg5) {
        if (!(U32(load<U8>(6383016u, 0)) & 1u)) {
            arg5 = frame + 480u;
            recordwriters1128(arg5, 5.0, 7.5, 2.5);
            value7 = frame + 48u;
            recordwriters1128(value7, -8.5, -7.4, 3.0);
            value8 = frame + 920u;
            owners563(value8, arg5, value7);
            owners768(6382588u, 6382156u, value8);
            owners443(value8);
            owners443(value7);
            owners443(arg5);
            store<U8>(6383016u, 0, 1u);
        }
        if (!(U32(load<U8>(6383448u, 0)) & 1u)) {
            browserhooks403(6383020u, 6382588u, 3.0f, 1u, 1u, 1.0f);
            store<U8>(6383448u, 0, 1u);
        }
        store<U8>(frame, 10, U32(load<U8>(arg4, 2)));
        store<U16>(frame, 8, U32(load<U16>(arg4, 0)));
        setfillcolor(arg2, (frame + 8u));
        arg4 = owners382(6382588u);
        if (load<U32>(arg4, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(arg4, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6382976u, 0)));
        }
        store<U8>(frame, 6, arg1);
        store<U8>(frame, 41, arg3);
        store<U8>(frame, 40, value6);
        store<U8>(frame, 42, arg1);
        store<U16>(frame, 4, U32(load<U16>(frame, 40)));
        setfillcolor(arg2, (frame + 4u));
        arg4 = 6383408u;
        arg5 = owners382(6383020u);
        if (load<U32>(arg5, 0) != 4294967295u) goto done21;
        goto done20;
    }
    if (!(U32(load<U8>(6383880u, 0)) & 1u)) {
        browserhooks403(6383452u, 6382156u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6383880u, 0, 1u);
    }
    store<U8>(frame, 18, U32(load<U8>(arg4, 2)));
    store<U16>(frame, 16, U32(load<U16>(arg4, 0)));
    setfillcolor(arg2, (frame + 16u));
    arg4 = owners382(6382156u);
    if (load<U32>(arg4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6382544u, 0)));
    }
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 33, arg3);
    store<U8>(frame, 32, value6);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    arg4 = 6383840u;
    arg5 = owners382(6383452u);
    if (load<U32>(arg5, 0) == 4294967295u) goto done20;
done21:;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg5, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(arg4, 0)));
done20:;
    if (!(U32(load<U8>(6384312u, 0)) & 1u)) {
        arg4 = frame + 920u;
        indirect410(arg4, 423441u);
        browserhooks403(6383884u, arg4, 3.0f, 1u, 1u, 1.0f);
        owners443(arg4);
        store<U8>(6384312u, 0, 1u);
    }
    store<U8>(frame, 2, arg1);
    store<U8>(frame, 25, arg3);
    store<U8>(frame, 24, value6);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6383884u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6384272u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 1352));
    store<U64>(arg2, 16, (load<U64>((frame + 1368u), 0u)));
    store<U64>(arg2, 8, (load<U64>((frame + 1360u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 1376);
}

// 原函式 1158
U32 mathusers1158(F64 arg1, F64 arg2, F64 arg3, F64 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, frame = 0, value9 = 0, word0;
    U32 word1, word2;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, decimal0, decimal2;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    F64 magnitude5;
    F64 magnitude6;
    F64 magnitude7;
    F64 magnitude8;
    frame = clientmem::pushframe(32);
    value10 = __builtin_fabs(arg1);
    decimal0 = value10;
    if (!U32(decimal0 < 1.1920928955078125e-07)) goto done3;
    value6 = arg1 == 0.0;
    word1 = value6;
    word2 = value10 < (__builtin_fabs((arg2 * 1.1920928955078125e-07)));
    if (!(word2 ? 1u : word1)) goto done3;
    word2 = value10 < (__builtin_fabs((arg3 * 1.1920928955078125e-07)));
    if (!(word2 ? 1u : value6)) goto done3;
    word2 = value10 < (__builtin_fabs((arg4 * 1.1920928955078125e-07)));
    if (word2 ? 0u : U32(arg1 != 0.0)) goto done3;
    value5 = recordwriters1353(arg2, arg3, arg4, frame);
    goto done2;
done3:;
    value6 = arg4 == 0.0;
    word1 = value6;
    value10 = __builtin_fabs(arg4);
    word2 = value10 < (__builtin_fabs((arg1 * 1.1920928955078125e-07)));
    if (!(word2 ? 1u : word1)) goto done4;
    word2 = value10 < (__builtin_fabs((arg2 * 1.1920928955078125e-07)));
    if (!(word2 ? 1u : value6)) goto done4;
    word2 = value10 < (__builtin_fabs((arg3 * 1.1920928955078125e-07)));
    if (word2 ? 0u : U32(arg4 != 0.0)) goto done4;
    value5 = recordwriters1353(arg1, arg2, arg3, frame);
    word0 = value5;
    if (!word0) goto done5;
    decimal0 = load<F64>(frame, 0);
    if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done2;
    if (value5 == 1u) goto done5;
    decimal0 = load<F64>(frame, 8);
    if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done2;
done5:;
    store<U64>((frame + (value5 << 3)), 0u, 0ull);
    ++value5;
    goto done2;
done4:;
    value10 = arg1 + arg2;
    decimal0 = value10;
    if ((__builtin_fabs(((decimal0 + arg3) + arg4))) < 1.1920928955078125e-07) {
        value5 = recordwriters1353(arg1, value10, (-arg4), frame);
        word0 = value5;
        if (!word0) goto done6;
        arg1 = load<F64>(frame, 0);
        arg2 = __builtin_fabs(arg1);
        decimal0 = arg2;
        if (!U32(decimal0 < 3.4028234663852886e+38)) goto done8;
        value6 = __builtin_bit_cast(U32, F32(arg1));
        word0 = U32(U32(U32(S32(value6) < 0) ? (0u - (value6 & 2147483647u)) : value6) - 1065353201u) >= 31u;
        if (word0) goto done7;
        goto done2;
    }
    value10 = 1.0 / arg1;
    arg1 = value10 * arg2;
    arg2 = arg1 / 3.0;
    decimal0 = (value10 * arg4) * 27.0;
    arg4 = arg1 * arg1;
    arg3 = value10 * arg3;
    arg1 = (decimal0 + (((arg4 + arg4) * arg1) + ((arg1 * -9.0) * arg3))) / 54.0;
    value11 = arg1 * arg1;
    arg3 = (arg4 - (arg3 * 3.0)) / 9.0;
    value10 = arg3 * (arg3 * arg3);
    value12 = value11 - value10;
    if (value12 < 0.0) {
        value11 = __builtin_sqrt(arg3) * -2.0;
        decimal2 = arg1 / __builtin_sqrt(value10);
        arg1 = __builtin_wasm_min_f64(decimal2, 1.0);
        value12 = values1909((U32(arg1 > -1.0) ? arg1 : -1.0));
        arg3 = (value11 * (trigcosine((value12 / 3.0)))) - arg2;
        store<F64>(frame, 0, arg3);
        arg4 = (value11 * (trigcosine(((value12 + 6.283185307179586) / 3.0)))) - arg2;
        arg1 = __builtin_fabs(arg4);
        value6 = frame | 8u;
        arg2 = -arg2;
        value10 = __builtin_fabs(arg3);
        decimal0 = value10;
        if (!U32(decimal0 < 3.4028234663852886e+38)) goto done14;
        if (!U32(arg1 < 3.4028234663852886e+38)) goto done14;
        value5 = __builtin_bit_cast(U32, F32(arg3));
        value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word0 = value7;
        value5 = __builtin_bit_cast(U32, F32(arg4));
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word1 = value5;
        if (S32(word0) >= S32((word1 + 16u))) goto done13;
        if (S32(value5) >= S32((value7 + 16u))) goto done13;
        goto done12;
    done14:;
        magnitude = __builtin_fabs((arg3 - arg4));
        if ((magnitude / (U32(arg1 > value10) ? arg1 : value10)) < 1.9073486328125e-06) goto done12;
    done13:;
        store<F64>(frame, 8, arg4);
        value6 = frame + 16u;
    done12:;
        value11 = (value11 * (trigcosine(((value12 + -6.283185307179586) / 3.0)))) + arg2;
        arg2 = __builtin_fabs(value11);
        if (!U32(value10 < 3.4028234663852886e+38)) goto done16;
        if (!U32(arg2 < 3.4028234663852886e+38)) goto done16;
        value5 = __builtin_bit_cast(U32, F32(arg3));
        value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word0 = value7;
        value5 = __builtin_bit_cast(U32, F32(value11));
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word1 = value5;
        if (S32(word0) >= S32((word1 + 16u))) goto done15;
        if (S32(value5) >= S32((value7 + 16u))) goto done15;
        goto done10;
    done16:;
        magnitude2 = __builtin_fabs((arg3 - value11));
        if ((magnitude2 / (U32(arg2 > value10) ? arg2 : value10)) < 1.9073486328125e-06) goto done10;
    done15:;
        if ((value6 - frame) == 8u) goto done17;
        if (!U32(arg1 < 3.4028234663852886e+38)) goto done18;
        if (!U32(arg2 < 3.4028234663852886e+38)) goto done18;
        value5 = __builtin_bit_cast(U32, F32(arg4));
        value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word0 = value7;
        value5 = __builtin_bit_cast(U32, F32(value11));
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word1 = value5;
        if (S32(word0) >= S32((word1 + 16u))) goto done17;
        if (S32(value5) >= S32((value7 + 16u))) goto done17;
        goto done10;
    done18:;
        magnitude3 = __builtin_fabs((arg4 - value11));
        if ((magnitude3 / (U32(arg1 < arg2) ? arg2 : arg1)) < 1.9073486328125e-06) goto done10;
    done17:;
        store<F64>(value6, 0, value11);
        value6 = value6 + 8u;
        goto done10;
    }
    magnitude4 = __builtin_fabs(arg1);
    decimal0 = magnitude4 + __builtin_sqrt(value12);
    arg4 = values1908(decimal0);
    arg4 = U32(arg1 > 0.0) ? (-arg4) : arg4;
    decimal0 = arg4;
    if (decimal0 != 0.0) {
        arg4 = arg4 + (arg3 / arg4);
    }
    arg1 = arg4 - arg2;
    store<F64>(frame, 0, arg1);
    arg3 = __builtin_fabs(value10);
    value6 = frame | 8u;
    value13 = __builtin_fabs(value11);
    decimal0 = value13;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done21;
    if (!U32(arg3 < 3.4028234663852886e+38)) goto done21;
    value5 = __builtin_bit_cast(U32, F32(value11));
    value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    word0 = value7;
    value5 = __builtin_bit_cast(U32, F32(value10));
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    word1 = value5;
    if (S32(word0) >= S32((word1 + 16u))) goto done10;
    if (!(S32(value5) < S32((value7 + 16u)))) {
        goto done10;
    done21:;
        magnitude5 = __builtin_fabs(value12);
        if (!U32((magnitude5 / (U32(arg3 > value13) ? arg3 : value13)) < 1.9073486328125e-06)) goto done10;
    }
    arg2 = (arg4 * -0.5) - arg2;
    arg3 = __builtin_fabs(arg2);
    arg4 = __builtin_fabs(arg1);
    decimal0 = arg4;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done23;
    if (!U32(arg3 < 3.4028234663852886e+38)) goto done23;
    value5 = __builtin_bit_cast(U32, F32(arg1));
    value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    word0 = value7;
    value5 = __builtin_bit_cast(U32, F32(arg2));
    value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
    word1 = value5;
    if (S32(word0) >= S32((word1 + 16u))) goto done22;
    if (S32(value5) >= S32((value7 + 16u))) goto done22;
    goto done10;
done23:;
    magnitude6 = __builtin_fabs((arg1 - arg2));
    if ((magnitude6 / (U32(arg3 > arg4) ? arg3 : arg4)) < 1.9073486328125e-06) goto done10;
done22:;
    store<F64>(frame, 8, arg2);
    value6 = frame + 16u;
done10:;
    value5 = U32(S32((value6 - frame)) >> (3 & 31));
    goto done2;
done8:;
    magnitude7 = __builtin_fabs((arg1 + -1.0));
    if ((magnitude7 / __builtin_wasm_max_f64(arg2, 1.0)) < 1.9073486328125e-06) goto done2;
done7:;
    if (value5 == 1u) goto done6;
    arg1 = load<F64>(frame, 8);
    arg2 = __builtin_fabs(arg1);
    decimal0 = arg2;
    if (!U32(decimal0 < 3.4028234663852886e+38)) {
        magnitude8 = __builtin_fabs((arg1 + -1.0));
        if (!U32((magnitude8 / __builtin_wasm_max_f64(arg2, 1.0)) < 1.9073486328125e-06)) goto done6;
        goto done2;
    }
    value6 = __builtin_bit_cast(U32, F32(arg1));
    word0 = U32(U32(U32(S32(value6) < 0) ? (0u - (value6 & 2147483647u)) : value6) - 1065353201u) < 31u;
    if (word0) goto done2;
done6:;
    store<U64>((frame + (value5 << 3)), 0u, 4607182418800017408ull);
    ++value5;
done2:;
    if (S32(value5) <= 0) {
        value7 = 0u;
        goto done25;
    }
    value7 = 0u;
    do {
        arg1 = load<F64>((frame + (value9 << 3)), 0u);
        decimal0 = arg1;
        if (!U32(decimal0 > -1.1920928955078125e-07)) goto done28;
        if (!U32(arg1 < 1.0000001192092896)) goto done28;
        arg1 = U32(arg1 < 1.1920928955078125e-07) ? 0.0 : (U32(arg1 > 0.9999998807907104) ? 1.0 : arg1);
        value6 = 0u;
        if (S32(value7) > 0) {
            do {
                decimal0 = (load<F64>((arg5 + (value6 << 3)), 0u)) - arg1;
                if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done28;
                ++value6;
                word0 = value6;
            } while (word0 != value7);
        }
        store<F64>((arg5 + (value7 << 3)), 0u, arg1);
        ++value7;
    done28:;
        ++value9;
        word0 = value9;
    } while (word0 != value5);
    value9 = 0u;
    do {
        arg1 = load<F64>((frame + (value9 << 3)), 0u);
        decimal0 = arg1;
        if (decimal0 < 1.0000001192092896) goto done34;
        if (!U32(((1.0 - arg1) * (1.00005 - arg1)) <= 0.0)) goto done34;
        value6 = 0u;
        arg1 = 1.0;
        if (S32(value7) <= 0) goto done33;
        do {
            decimal0 = (load<F64>((arg5 + (value6 << 3)), 0u)) + -1.0;
            if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done32;
            ++value6;
            word1 = value6;
        } while (value7 != word1);
        goto done33;
    done34:;
        if (arg1 > -1.1920928955078125e-07) goto done32;
        if (!U32(((-5e-05 - arg1) * (0.0 - arg1)) <= 0.0)) goto done32;
        value6 = 0u;
        arg1 = 0.0;
        if (S32(value7) <= 0) goto done33;
        do {
            decimal0 = load<F64>((arg5 + (value6 << 3)), 0u);
            if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done32;
            ++value6;
            word0 = value6;
        } while (word0 != value7);
    done33:;
        store<F64>((arg5 + (value7 << 3)), 0u, arg1);
        ++value7;
    done32:;
        ++value9;
        word0 = value9;
    } while (word0 != value5);
done25:;
    clientmem::popframe(frame, 32);
    return value7;
}

// 原函式 1251
void mathusers1251(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0;
    F64 value5 = 0, value6 = 0, value7 = 0, decimal2, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 maximum2;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, real0;
    F32 real1;
    frame = clientmem::pushframe(32);
    if (!(!load<U8>(input, 56))) goto branch2;
    store<U8>(input, 56, 1u);
    mathusers2363((frame + 8u), input, 0u);
    store<U64>(input, 256, load<U64>(frame, 24));
    store<U64>(input, 248, load<U64>(frame, 16));
    store<U64>(input, 240, load<U64>(frame, 8));
    value3 = load<U32>(input, 0);
    if (!(U32(load<U8>(value3, 60)) & 4u)) goto done4;
    value1 = load<U32>(value3, 136);
    if (!value1) goto done4;
    if (!load<U8>(input, 232)) {
        store<U64>(input, 208, 0ull);
        store<U64>(input, 224, 0ull);
        store<U64>(input, 216, 0ull);
        store<U8>(input, 232, 1u);
    }
    value3 = load<U32>(value1, 84);
    mathusers1251(value3);
    value1 = U32(load<U8>(input, 232));
    store<U64>(input, 208, load<U64>(value3, 264));
    store<U64>(input, 224, load<U64>(value3, 280));
    store<U64>(input, 216, load<U64>(value3, 272));
    if (value1) goto done3;
    store<U8>(input, 232, 1u);
    goto done3;
done4:;
    if (!load<U8>(input, 232)) goto done3;
    value6 = load<F64>(input, 224);
    value10 = load<F32>(input, 216);
    value9 = load<F32>(input, 212);
    value4 = load<U32>(input, 208);
    if (value4 < 32768u) goto done7;
    word0 = (load<U32>(value3, 0) + ((value4 >> 7) & 252u)) + 1504u;
    value1 = load<U32>(word0, 0);
    if (!value1) goto done7;
    value8 = value9;
    value5 = value6;
    real0 = value10;
    value1 = value1 + ((value4 & 511u) * 408u);
    if ((load<U32>(value1, 28) ^ value4) > 32767u) goto done6;
    value1 = load<U32>(value1, 84);
    mathusers1251(value1);
    value6 = load<F64>(value1, 280);
    value10 = load<F32>(value1, 272);
    value9 = load<F32>(value1, 268);
    value5 = load<F64>(value1, 256);
    value8 = load<F32>(value1, 244);
    real0 = load<F32>(value1, 248);
    goto done6;
done7:;
    value8 = value9;
    value5 = value6;
    real0 = value10;
done6:;
    value11 = real0;
    value7 = load<F64>(input, 96);
    value12 = F32(value5);
    value13 = sinef(value12);
    value15 = F32(load<F64>(input, 64));
    value16 = cosinef(value12);
    value17 = F32(value7);
    store<F64>(input, 64, (F64((value8 + ((value15 * value16) - (value13 * value17))))));
    value7 = load<F64>(input, 104);
    value8 = F32(value6);
    value14 = sinef(value8);
    real1 = value9;
    value18 = F32(load<F64>(input, 72));
    value12 = cosinef(value8);
    value9 = F32(value7);
    store<F64>(input, 72, (F64((real1 + ((value18 * value12) - (value14 * value9))))));
    value8 = value11 + ((value15 * value13) + (value16 * value17));
    value11 = value10 + ((value18 * value14) + (value12 * value9));
    if (load<U8>(input, 88)) goto done8;
    store<F64>(input, 80, clockms());
    if (load<U8>(input, 88)) goto done8;
    store<U8>(input, 88, 1u);
done8:;
    store<F64>(input, 104, F64(value11));
    store<F64>(input, 96, F64(value8));
    if (load<U8>(input, 120)) goto done9;
    store<F64>(input, 112, clockms());
    if (load<U8>(input, 120)) goto done9;
    store<U8>(input, 120, 1u);
done9:;
    store<F64>(input, 128, (value5 + load<F64>(input, 128)));
    store<F64>(input, 136, (value6 + load<F64>(input, 136)));
    if (load<U8>(input, 152)) goto done10;
    store<F64>(input, 144, clockms());
    if (load<U8>(input, 152)) goto done10;
    store<U8>(input, 152, 1u);
done10:;
    if (!load<U8>(input, 232)) goto done3;
    store<U8>(input, 232, 0u);
done3:;
    if (!load<U8>(input, 168)) goto done11;
    value7 = load<F64>(input, 160);
    if (load<U8>(input, 88)) {
        time_ms = clockms();
        decimal1 = load<F64>(input, 72);
        value5 = load<F64>(input, 64);
        decimal2 = (time_ms - load<F64>(input, 80)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal2, 0.0);
        store<F64>(input, 64, (((decimal1 - value5) * __builtin_wasm_min_f64(maximum, 1.0)) + value5));
        store<F64>(input, 80, clockms());
        if (!load<U8>(input, 88)) {
            store<U8>(input, 88, 1u);
        }
        store<F64>(input, 72, value7);
        goto done12;
    }
    store<F64>(input, 72, value7);
    store<F64>(input, 80, clockms());
    if (!load<U8>(input, 88)) {
        store<U8>(input, 88, 1u);
    }
    store<F64>(input, 64, load<F64>(input, 72));
done12:;
    if (!load<U8>(input, 168)) goto done11;
    store<U8>(input, 168, 0u);
done11:;
    if (!load<U8>(input, 184)) goto done16;
    value7 = load<F64>(input, 176);
    if (load<U8>(input, 120)) {
        time_ms2 = clockms();
        decimal1 = load<F64>(input, 104);
        value5 = load<F64>(input, 96);
        decimal2 = (time_ms2 - load<F64>(input, 112)) / 120.0;
        maximum2 = __builtin_wasm_max_f64(decimal2, 0.0);
        store<F64>(input, 96, (((decimal1 - value5) * __builtin_wasm_min_f64(maximum2, 1.0)) + value5));
        store<F64>(input, 112, clockms());
        if (!load<U8>(input, 120)) {
            store<U8>(input, 120, 1u);
        }
        store<F64>(input, 104, value7);
        goto done17;
    }
    store<F64>(input, 104, value7);
    store<F64>(input, 112, clockms());
    if (!load<U8>(input, 120)) {
        store<U8>(input, 120, 1u);
    }
    store<F64>(input, 96, load<F64>(input, 104));
done17:;
    if (!load<U8>(input, 184)) goto done16;
    store<U8>(input, 184, 0u);
done16:;
    if (!load<U8>(input, 200)) goto done21;
    value5 = load<F64>(input, 192);
    if (load<U8>(input, 152)) {
        store<F64>(input, 128, (recordreaders994((input + 128u))));
        store<F64>(input, 144, clockms());
        if (!load<U8>(input, 152)) {
            store<U8>(input, 152, 1u);
        }
        store<F64>(input, 136, value5);
        goto done22;
    }
    store<F64>(input, 136, value5);
    store<F64>(input, 144, clockms());
    if (!load<U8>(input, 152)) {
        store<U8>(input, 152, 1u);
    }
    store<F64>(input, 128, load<F64>(input, 136));
done22:;
    if (!load<U8>(input, 200)) goto done21;
    store<U8>(input, 200, 0u);
done21:;
    mathusers2363((frame + 8u), input, 1u);
    store<U64>(input, 280, load<U64>(frame, 24));
    store<U64>(input, 272, load<U64>(frame, 16));
    store<U64>(input, 264, load<U64>(frame, 8));
    store<U8>(input, 288, 0u);
branch2:;
    clientmem::popframe(frame, 32);
}

// 原函式 1271
void mathusers1271(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1, decimal2, decimal3;
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word4;
    word0 = arg1;
    value5 = load<U8>(arg2, 9);
    if (value5 & 4u) {
        value6 = U32(load<U8>(arg2, 6));
        value9 = U32(load<S8>(arg2, 5));
        value7 = U32(load<U8>(arg2, 7));
        value8 = load<U8>(arg2, 10);
        value5 = S32((value5 << 24)) >> (24 & 31);
        value4 = (value5 & 8u) ? 1.0625 : 1.0;
        value4 = (value5 & 16u) ? (value4 + 0.0625) : value4;
        value4 = (value5 & 32u) ? (value4 + 0.0625) : value4;
        value4 = (value5 & 64u) ? (value4 + 0.0625) : value4;
        value4 = U32(S32(value5) < 0) ? (value4 + 0.0625) : value4;
        value4 = (value8 & 1u) ? (value4 + 0.0625) : value4;
        value4 = (value8 & 2u) ? (value4 + 0.0625) : value4;
        value4 = (value8 & 4u) ? (value4 + 0.0625) : value4;
        word4 = S32(load<S8>(arg2, 13)) < 0;
        decimal2 = word4 ? (value4 + 0.0625) : value4;
        decimal3 = powerof((arg4 ? 3.6 : 243.0), 0.0136986301369863);
        decimal3 = powerof(decimal3, (F64(U32(arg3 ? U32(U32(U32(arg3 < 55u) ? arg3 : 55u) - 1u) : 0u))));
        value4 = U32(S32(value9) >= 0) ? 1.0 : 1.38;
        value4 = (value6 & 1u) ? (value4 * 1.38) : value4;
        value4 = (value6 & 2u) ? (value4 * 1.38) : value4;
        value4 = (value6 & 4u) ? (value4 * 1.38) : value4;
        value4 = (value6 & 8u) ? (value4 * 1.38) : value4;
        value4 = (value7 & 2u) ? (value4 * 1.38) : value4;
        value4 = (value7 & 4u) ? (value4 * 1.38) : value4;
        value4 = (decimal2 * (decimal3 * (((value7 & 8u) ? (value4 * 1.38) : value4) * 25.0))) * 0.6;
        decimal1 = ((value8 & 8u) ? 1.2 : 1.0) * value4;
        goto done2;
    }
    decimal1 = 0.0;
done2:;
    store<F64>(word0, 8, decimal1);
    store<F64>(arg1, 0, value4);
}

// 原函式 1274
void mathusers1274(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, real1, real2;
    F64 value9 = 0;
    U64 wide1;
    frame = clientmem::pushframe(16);
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value5 = arg1 + 300u;
    store<U32>(value5, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    store<U64>(frame, 0, 0ull);
    store<U32>(arg1, 400, 0u);
    value7 = arg1 + 256u;
    browserhooks395(value7, frame);
    store<U8>(frame, 13, 0u);
    browserhooks380(value5, (frame + 13u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value2 = load<U32>(arg1, 408);
        if (!value2) goto done4;
        value4 = load<U32>(value2, 0);
        store<U32>(value2, 0, (value4 - 1u));
        if (value4 != 1u) goto done4;
        indirect371((value2 + 4u));
        freeblock(value2);
    done4:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value2 = load<U32>(arg1, 420);
        if (value2 != 4294967295u) {
            releasepathid(value2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value9 = F64(arg2);
    value4 = 0u;
    do {
        recordwriters387(arg1);
        value2 = browserhooks421(value7, 3u);
        store<U64>(value2, 16, 0ull);
        value8 = F32(((F64(value4) * 6.283185307179586) / value9));
        store<F32>(value2, 4, (sinef(value8) * 25.0f));
        store<F32>(value2, 0, (cosinef(value8) * 25.0f));
        value8 = F32((F64(value8) + 1.5707963267948966));
        real1 = sinef(value8) * 25.0f;
        wide1 = U64(U32(__builtin_bit_cast(U32, real1))) << (32ull & 63);
        real2 = cosinef(value8) * 25.0f;
        store<U64>(value2, 8, (wide1 | U64(U32(__builtin_bit_cast(U32, real2)))));
        store<U8>(frame, 14, 4u);
        browserhooks380(value5, (frame + 14u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
        if (load<U8>(arg1, 416)) {
            value2 = load<U32>(arg1, 408);
            if (!value2) goto done9;
            value6 = load<U32>(value2, 0);
            store<U32>(value2, 0, (value6 - 1u));
            if (value6 != 1u) goto done9;
            indirect371((value2 + 4u));
            freeblock(value2);
        done9:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value2 = load<U32>(arg1, 420);
            if (value2 != 4294967295u) {
                releasepathid(value2);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        value2 = load<U32>(arg1, 304);
        if (!value2) goto done12;
        word0 = (value2 + load<U32>(value5, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done12;
        recordwriters387(arg1);
        store<U8>(frame, 15, 5u);
        browserhooks380(value5, (frame + 15u));
    done12:;
        if (load<U8>(arg1, 416)) {
            value2 = load<U32>(arg1, 408);
            if (!value2) goto done14;
            value6 = load<U32>(value2, 0);
            store<U32>(value2, 0, (value6 - 1u));
            if (value6 != 1u) goto done14;
            indirect371((value2 + 4u));
            freeblock(value2);
        done14:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value2 = load<U32>(arg1, 420);
            if (value2 != 4294967295u) {
                releasepathid(value2);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        ++value4;
        word0 = value4;
    } while (word0 != arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 1640
void mathusers1640(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, scratch5 = 0, value6 = 0, value7 = 0, word0;
    U32 framebase;
    U32 word1;
    F64 value8 = 0, value9 = 0, decimal1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0;
    frame = clientmem::pushframe(48);
    if (!(U32(load<U8>(6389232u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6389204u, 0, 4294967295u);
        store<U32>(6389180u, 0, 6389116u);
        store<U32>(6389104u, 0, 6389072u);
        store<U32>(6389060u, 0, 6388804u);
        store<U64>(6389196u, 0, 4ull);
        store<U64>(6389184u, 0, 137438953472ull);
        store<U64>(6389108u, 0, 274877906944ull);
        store<U64>(6389064u, 0, 274877906944ull);
        store<U8>(6389210u, 0, 0u);
        store<U16>(6389192u, 0, 0u);
        store<U16>(6389208u, 0, 0u);
        store<U8>(6389228u, 0, 0u);
        store<U8>(6389224u, 0, 0u);
        store<U8>(6389220u, 0, 0u);
        store<U8>(6389212u, 0, 0u);
        store<U32>(6389204u, 0, 0u);
        store<U64>(framebase, 0, 1084227584ull);
        browserhooks395(6389060u, framebase);
        store<U8>(framebase, 15, 0u);
        browserhooks380(6389104u, (framebase + 15u));
        if (((U32(load<U8>(6389208u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6389208u, 0, 0u);
        }
        store<U32>(6389196u, 0, 4u);
        if (load<U8>(6389220u, 0)) {
            value3 = load<U32>(6389212u, 0);
            word0 = value3;
            if (!word0) goto done5;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done5;
            indirect371((value3 + 4u));
            freeblock(value3);
        done5:;
            store<U8>(6389220u, 0, 0u);
        }
        if (load<U8>(6389228u, 0)) {
            value3 = load<U32>(6389224u, 0);
            word0 = value3;
            if (word0 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6389224u, 0, 4294967295u);
            }
            store<U8>(6389228u, 0, 0u);
        }
        value3 = 1u;
        do {
            value10 = F32(((F64(value3) * 6.283185307179586) / 20.0));
            value11 = sinef(value10) * 10.0f;
            value6 = value3 & 1u;
            store<F32>(framebase, 4, (value6 ? value11 : (value11 * 0.5f)));
            value10 = cosinef(value10) * 10.0f;
            store<F32>(framebase, 0, (value6 ? value10 : (value10 * 0.5f)));
            recordwriters387(6388804u);
            browserhooks395(6389060u, framebase);
            store<U8>(framebase, 15, 1u);
            browserhooks380(6389104u, (framebase + 15u));
            store<U32>(6389200u, 0, (load<U32>(6389200u, 0) | 1u));
            if (load<U8>(6389220u, 0)) {
                value6 = load<U32>(6389212u, 0);
                if (!value6) goto done10;
                value7 = load<U32>(value6, 0);
                store<U32>(value6, 0, (value7 - 1u));
                if (value7 != 1u) goto done10;
                indirect371((value6 + 4u));
                freeblock(value6);
            done10:;
                store<U8>(6389220u, 0, 0u);
            }
            if (load<U8>(6389228u, 0)) {
                value6 = load<U32>(6389224u, 0);
                if (value6 != 4294967295u) {
                    releasepathid(value6);
                    store<U32>(6389224u, 0, 4294967295u);
                }
                store<U8>(6389228u, 0, 0u);
            }
            ++value3;
            word0 = value3;
        } while (word0 != 20u);
        value3 = load<U32>(6389108u, 0);
        word0 = value3;
        if (!word0) goto done13;
        word0 = (value3 + load<U32>(6389104u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done13;
        recordwriters387(6388804u);
        store<U8>(framebase, 0, 5u);
        browserhooks380(6389104u, framebase);
    done13:;
        if (load<U8>(6389220u, 0)) {
            value3 = load<U32>(6389212u, 0);
            word0 = value3;
            if (!word0) goto done15;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done15;
            indirect371((value3 + 4u));
            freeblock(value3);
        done15:;
            store<U8>(6389220u, 0, 0u);
        }
        if (load<U8>(6389228u, 0)) {
            value3 = load<U32>(6389224u, 0);
            word0 = value3;
            if (word0 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6389224u, 0, 4294967295u);
            }
            store<U8>(6389228u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6389232u, 0, 1u);
    }
    if (!(U32(load<U8>(6389664u, 0)) & 1u)) {
        browserhooks403(6389236u, 6388804u, 1.0f, 1u, 0u, 10.0f);
        store<U8>(6389664u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (!load<U8>(arg3, 12)) {
        value10 = load<F32>(arg1, 56);
        store<U8>(arg2, 48, 1u);
        value12 = load<F32>(arg2, 16);
        value13 = load<F32>(arg2, 0);
        value14 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value12 + ((value13 * 0.0f) + (value14 * 0.0f))));
        value11 = load<F32>(arg2, 20);
        value15 = load<F32>(arg2, 4);
        value16 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value11 + ((value15 * 0.0f) + (value16 * 0.0f))));
        value8 = F64(value10);
        value9 = trigsine(value8);
        value17 = value11 * 0.0f;
        value10 = F32(trigcosine(value8));
        value11 = F32(value9);
        store<F32>(arg2, 12, (value17 + ((value16 * value10) - (value15 * value11))));
        value12 = value12 * 0.0f;
        store<F32>(arg2, 8, (value12 + ((value14 * value10) - (value13 * value11))));
        store<F32>(arg2, 4, (value17 + ((value15 * value10) + (value16 * value11))));
        store<F32>(arg2, 0, (value12 + ((value13 * value10) + (value14 * value11))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 0.7) / 1000.0;
        store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    }
    scratch5 = U32(load<U8>(arg3, 9));
    value3 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value10 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value11 = ((value10 * 0.8980392217636108f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done20;
    }
    word1 = 0u;
done20:;
    arg1 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value11 = ((value10 * 0.9490196108818054f) + (F32((F64(scratch5) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done22;
    }
    word1 = 0u;
done22:;
    arg3 = word1;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value10 = ((value10 * 0.16078431904315948f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done24;
    }
    word1 = 0u;
done24:;
    scratch5 = word1;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value3 = owners382(6388804u);
    word0 = value3;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6389192u, 0)));
    }
    word0 = frame;
    value8 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done27;
    }
    word1 = 0u;
done27:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(scratch5) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6389236u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6389624u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 1646
void mathusers1646(U32 arg1, U32 arg2, F64 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    F32 value9 = 0, value10 = 0;
    F64 value11 = 0;
    frame = clientmem::pushframe(16);
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value5 = arg1 + 300u;
    store<U32>(value5, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    value11 = F64(arg2);
    value9 = F32(((0.0 / value11) + 0.0));
    value10 = F32(arg3);
    store<F32>(frame, 4, (sinef(value9) * value10));
    store<F32>(frame, 0, (cosinef(value9) * value10));
    store<U32>(arg1, 400, 0u);
    value7 = arg1 + 256u;
    browserhooks395(value7, frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(value5, (frame + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done4;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done4;
        indirect371((value4 + 4u));
        freeblock(value4);
    done4:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value6 = 1u;
    do {
        value9 = F32((((F64(value6) * 6.283185307179586) / value11) + 0.0));
        store<F32>(frame, 4, (sinef(value9) * value10));
        store<F32>(frame, 0, (cosinef(value9) * value10));
        recordwriters387(arg1);
        browserhooks395(value7, frame);
        store<U8>(frame, 15, 1u);
        browserhooks380(value5, (frame + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value4 = load<U32>(arg1, 408);
            if (!value4) goto done9;
            value8 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value8 - 1u));
            if (value8 != 1u) goto done9;
            indirect371((value4 + 4u));
            freeblock(value4);
        done9:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value4 = load<U32>(arg1, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != arg2);
    arg2 = load<U32>(arg1, 304);
    if (!arg2) goto done12;
    word0 = (arg2 + load<U32>(value5, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done12;
    recordwriters387(arg1);
    store<U8>(frame, 0, 5u);
    browserhooks380(value5, frame);
done12:;
    if (load<U8>(arg1, 416)) {
        arg2 = load<U32>(arg1, 408);
        if (!arg2) goto done14;
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value5 - 1u));
        if (value5 != 1u) goto done14;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done14:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        arg2 = load<U32>(arg1, 420);
        if (arg2 != 4294967295u) {
            releasepathid(arg2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1797
void mathusers1797(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real0, real1, real2;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 frame = 0, word0;
    F64 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F64 value24 = 0, decimal0, decimal1;
    frame = clientmem::pushframe(16);
    value15 = load<U32>(arg1, 4);
    value5 = load<F32>(arg1, 0);
    if (!U32(value5 <= 0.0f)) goto done5;
    if (S32(value15) < 2) goto done4;
    value11 = 1u;
    value4 = load<F32>(arg1, 12);
    value7 = load<F32>(arg1, 8);
    if (value15 == 2u) {
        value6 = value7;
        value3 = value4;
        goto done6;
    }
    value14 = value15 - 1u;
    value16 = value14 & 1u;
    value14 = value14 & 4294967294u;
    do {
        real0 = value5;
        value12 = arg1 + (value11 << 3);
        value5 = load<F32>(value12, 8);
        value3 = value5 - value7;
        real1 = value3 * value3;
        value7 = load<F32>(value12, 12);
        value3 = value7 - value4;
        real0 = real0 + (__builtin_sqrtf((real1 + (value3 * value3))));
        value6 = load<F32>(value12, 16);
        value3 = value6 - value5;
        real1 = value3 * value3;
        value3 = load<F32>(value12, 20);
        value4 = value3 - value7;
        value5 = real0 + (__builtin_sqrtf((real1 + (value4 * value4))));
        value11 = value11 + 2u;
        value4 = value3;
        value7 = value6;
        value13 = value13 + 2u;
        word0 = value13;
    } while (word0 != value14);
    if (!value16) goto done5;
done6:;
    value14 = arg1 + (value11 << 3);
    value4 = load<F32>(value14, 8) - value6;
    value3 = load<F32>(value14, 12) - value3;
    value5 = value5 + (__builtin_sqrtf(((value4 * value4) + (value3 * value3))));
done5:;
    value13 = 0u;
    if (S32(value15) < 2) goto done4;
    value16 = 1u;
    value8 = value5 / 63.0f;
    value3 = value8;
    real0 = value3;
    value6 = 0.0f;
    do {
        value12 = arg1 + (value16 << 3);
        real1 = load<F32>(value12, 0);
        value4 = real1 - load<F32>(value12, 8);
        real1 = value4 * value4;
        real2 = load<F32>(value12, 4);
        value4 = real2 - load<F32>(value12, 12);
        value10 = __builtin_sqrtf((real1 + (value4 * value4)));
        value4 = value3 + value10;
        if (!U32(value4 > value8)) {
            value3 = value4;
            goto done10;
        }
        value4 = value3;
        do {
            value14 = arg2 + (value13 << 3);
            value5 = (value8 - value4) / value10;
            real2 = load<F32>(value12, 8);
            value3 = load<F32>(value12, 0);
            value7 = (value5 * (real2 - value3)) + value3;
            store<F32>(value14, 0, value7);
            real2 = load<F32>(value12, 12);
            value3 = load<F32>(value12, 4);
            value3 = (value5 * (real2 - value3)) + value3;
            store<F32>(value14, 4, value3);
            value6 = value6 + value7;
            value9 = value9 + value3;
            ++value13;
            value4 = value4 - value8;
            value3 = value4 + value10;
            real0 = value3;
        } while (real0 > value8);
    done10:;
        ++value16;
        word0 = value16;
    } while (word0 != value15);
    if (!(S32(value13) > 62)) {
    done4:;
        if (!arg3) goto done2;
        store<U32>(frame, 0, value13);
        sdlerror(387944u, frame);
        goto done2;
    }
    store<U64>(arg2, 504, (load<U64>(((value15 << 3) + arg1), 0u)));
    value5 = value9 * 0.015625f;
    decimal0 = F64((value5 - load<F32>(arg2, 4)));
    value4 = value6 * 0.015625f;
    decimal1 = F64((value4 - load<F32>(arg2, 0)));
    value18 = F64(F32(recordreaders1249(decimal0, decimal1)));
    value20 = trigsine(value18);
    value21 = -value20;
    value22 = F64(value5);
    value23 = F64(value4);
    value11 = 0u;
    value19 = trigcosine(value18);
    value7 = value4;
    value9 = value7;
    real0 = value9;
    value6 = value5;
    value3 = value6;
    real0 = value3;
    do {
        arg1 = arg2 + (value11 << 3);
        value24 = F64((load<F32>(arg1, 0) - value4));
        value18 = F64((load<F32>(arg1, 4) - value5));
        value8 = F32((((value24 * value20) + (value19 * value18)) + value22));
        store<F32>(arg1, 4, value8);
        value10 = F32((((value24 * value19) + (value21 * value18)) + value23));
        store<F32>(arg1, 0, value10);
        value6 = U32(value6 < value8) ? value8 : value6;
        value3 = U32(value3 > value8) ? value8 : value3;
        value9 = U32(value9 < value10) ? value10 : value9;
        value7 = U32(value7 > value10) ? value10 : value7;
        ++value11;
        word0 = value11;
    } while (word0 != 64u);
    value6 = value6 - value3;
    value3 = value9 - value7;
    value11 = 0u;
    do {
        arg1 = arg2 + (value11 << 3);
        store<F32>(arg1, 0, (((load<F32>(arg1, 0) - value4) * 256.0f) / value3));
        store<F32>(arg1, 4, (((load<F32>(arg1, 4) - value5) * 256.0f) / value6));
        ++value11;
        word0 = value11;
    } while (word0 != 64u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1894
U32 mathusers1894(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 minimum;
    F32 minimum2;
    F32 minimum3;
    F32 minimum4;
    F32 value8 = 0, value9 = 0, real0, real1, real2, real3;
    F32 magnitude;
    F32 real4, real5;
    U32 value10 = 0, word0, word2, word4;
    U64 value11 = 0;
    value3 = load<F32>(arg1, 4);
    value2 = load<F32>(arg1, 20);
    value5 = load<F32>(arg1, 12);
    value8 = value3 + (value2 - (value5 + value5));
    value4 = value5 - value3;
    value7 = (((value5 - value2) * 3.0f) + load<F32>(arg1, 28)) - value3;
    value5 = load<F32>(arg1, 0);
    value3 = load<F32>(arg1, 16);
    value6 = load<F32>(arg1, 8);
    value9 = value5 + (value3 - (value6 + value6));
    value2 = value6 - value5;
    value6 = (((value6 - value3) * 3.0f) + load<F32>(arg1, 24)) - value5;
    value5 = (((value8 + value8) * value8) + (value4 * value7)) + (((value9 + value9) * value9) + (value2 * value6));
    value4 = (value4 * value8) + (value2 * value9);
    value3 = ((value8 * 3.0f) * value7) + ((value9 * 3.0f) * value6);
    value2 = (value7 * value7) + (value6 * value6);
    if (__builtin_fabsf(value2) <= 0.000244140625f) {
        return recordwriters589(value3, value5, value4, arg2);
    }
    value2 = 1.0f / value2;
    value3 = value2 * value3;
    value7 = value3 / 3.0f;
    real0 = (value2 * value4) * 27.0f;
    value2 = value2 * value5;
    value6 = (real0 + (((value3 * (value3 + value3)) * value3) + ((value3 * -9.0f) * value2))) / 54.0f;
    value4 = ((value3 * value3) + (value2 * -3.0f)) / 9.0f;
    value3 = value4 * (value4 * value4);
    value2 = (value6 * value6) - value3;
    if (value2 < 0.0f) {
        word0 = arg2;
        value5 = __builtin_sqrtf(value4) * -2.0f;
        real1 = value5;
        real2 = value6 / __builtin_sqrtf(value3);
        minimum = __builtin_wasm_min_f32(real2, 1.0f);
        value3 = U32(minimum > -1.0f) ? minimum : -1.0f;
        arg1 = __builtin_bit_cast(U32, value3);
        value10 = arg1 & 2147483647u;
        word2 = value10;
        if (word2 >= 1065353216u) {
            real2 = U32(S32(arg1) >= 0) ? 0.0f : 3.141592502593994f;
            if (value10 == 1065353216u) goto done7;
            real2 = 0.0f / (value3 - value3);
            goto done7;
        }
        if (value10 <= 1056964607u) {
            real2 = 1.5707963f;
            if (value10 < 847249409u) goto done9;
            value2 = value3 * value3;
            real4 = ((value2 * ((value2 * -0.008656363002955914f) + -0.04274342209100723f)) + 0.16666586697101593f) * value2;
            real2 = ((7.549789415861596e-08f - (value3 * (real4 / ((value2 * -0.7066296339035034f) + 1.0f)))) - value3) + 1.570796251296997f;
            goto done7;
        }
        if (S32(arg1) < 0) {
            value2 = (value3 + 1.0f) * 0.5f;
            value3 = __builtin_sqrtf(value2);
            real5 = ((value2 * ((value2 * -0.008656363002955914f) + -0.04274342209100723f)) + 0.16666586697101593f) * value2;
            value2 = 1.570796251296997f - (value3 + ((value3 * (real5 / ((value2 * -0.7066296339035034f) + 1.0f))) + -7.549789415861596e-08f));
            real2 = value2 + value2;
            goto done7;
        }
        value2 = (1.0f - value3) * 0.5f;
        value3 = __builtin_sqrtf(value2);
        real3 = ((value2 * ((value2 * -0.008656363002955914f) + -0.04274342209100723f)) + 0.16666586697101593f) * value2;
        real2 = value3 * (real3 / ((value2 * -0.7066296339035034f) + 1.0f));
        real3 = value2;
        word4 = U32(__builtin_bit_cast(U32, value3)) & 4294963200u;
        value2 = __builtin_bit_cast(F32, word4);
        value2 = (real2 + ((real3 - (value2 * value2)) / (value3 + value2))) + value2;
        real2 = value2 + value2;
    done9:;
    done7:;
        value3 = real2;
        real1 = (real1 * (cosinef((real2 / 3.0f)))) - value7;
        minimum2 = __builtin_wasm_min_f32(real1, 1.0f);
        value4 = U32(minimum2 > 0.0f) ? minimum2 : 0.0f;
        store<F32>(word0, 0, value4);
        real1 = (value5 * (cosinef(((value3 + -6.2831854820251465f) / 3.0f)))) - value7;
        minimum3 = __builtin_wasm_min_f32(real1, 1.0f);
        value2 = U32(minimum3 > 0.0f) ? minimum3 : 0.0f;
        store<F32>(arg2, 8, value2);
        real1 = (value5 * (cosinef(((value3 + 6.2831854820251465f) / 3.0f)))) - value7;
        value3 = __builtin_wasm_min_f32(real1, 1.0f);
        value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
        store<F32>(arg2, 4, value3);
        if (!U32(value2 < value3)) {
            value5 = value2;
            value2 = value3;
            goto done12;
        }
        store<F32>(arg2, 4, value2);
        store<F32>(arg2, 8, value3);
        value5 = value3;
    done12:;
        if (!U32(value2 < value4)) {
            value3 = value4;
            value4 = value2;
            goto done14;
        }
        store<F32>(arg2, 0, value2);
        store<F32>(arg2, 4, value4);
        value3 = value2;
    done14:;
        if (value3 > value4) goto done5;
        value2 = value4;
        value4 = value3;
        goto done4;
    }
    word0 = arg2;
    magnitude = __builtin_fabsf(value6);
    real1 = magnitude + __builtin_sqrtf(value2);
    value2 = recordwriters1059(real1, 0.3333333134651184f);
    value2 = U32(value6 > 0.0f) ? (-value2) : value2;
    if (value2 != 0.0f) {
        real1 = value2 + (value4 / value2);
        goto done16;
    }
    real1 = value2;
done16:;
    minimum4 = __builtin_wasm_min_f32((real1 - value7), 1.0f);
    store<F32>(word0, 0, (U32(minimum4 > 0.0f) ? minimum4 : 0.0f));
    arg1 = 1u;
    goto done3;
done5:;
    store<F32>(arg2, 0, value4);
    store<F32>(arg2, 4, value3);
    value2 = value3;
done4:;
    if (value2 != value4) {
        arg2 = arg2 + 4u;
        value10 = U32(__builtin_bit_cast(U32, value5));
        word0 = 3u;
        goto done17;
    }
    value11 = load<U64>(arg2, 4);
    store<U64>(arg2, 0, value11);
    value10 = U32((value11 >> (32ull & 63)));
    value5 = __builtin_bit_cast(F32, value10);
    value2 = __builtin_bit_cast(F32, U32(value11));
    word0 = 2u;
done17:;
    arg1 = word0;
    if (value2 != value5) goto done3;
    store<U32>(arg2, 0, value10);
    return (arg1 - 1u);
done3:;
    return arg1;
}

// 原函式 1910
U32 mathusers1910(U32 arg1, U32 arg2, F64 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, decimal0, decimal1;
    F64 magnitude;
    F64 maximum;
    F64 maximum2;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    F64 magnitude5;
    F64 magnitude6;
    F64 magnitude7;
    F64 magnitude8;
    F64 maximum3;
    F64 maximum4;
    F64 magnitude9;
    F64 maximum5;
    F64 maximum6;
    F64 magnitude10;
    F64 maximum7;
    F64 maximum8;
    F64 magnitude11;
    F64 maximum9;
    F64 maximum10;
    F64 magnitude12;
    F64 magnitude13;
    F64 magnitude14;
    F64 magnitude15;
    F64 decimal2, decimal3;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 word1, word2;
    U64 wide1, wide2;
    frame = clientmem::pushframe(96);
    arg1 = arg1 + (arg2 << 3);
    value8 = load<F64>(arg1, 48);
    value5 = load<F64>(arg1, 32);
    value4 = load<F64>(arg1, 0);
    value6 = load<F64>(arg1, 16);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    value9 = value6 * 3.0;
    value11 = (value4 * -3.0) + value9;
    value8 = value8 + ((value5 * -3.0) + (value9 - value4));
    value10 = value4 - arg3;
    value9 = (value5 * 3.0) + ((value4 * 3.0) + (value6 * -6.0));
    decimal1 = value9;
    word2 = __builtin_fabs(value9) < 1.1920928955078125e-07;
    if (!U32(word2 ? 0u : U32(decimal1 != 0.0))) {
        if (value8 == 0.0) goto done9;
        if (__builtin_fabs(value8) < 1.1920928955078125e-07) goto done9;
        goto done8;
    }
    if (!U32((__builtin_fabs((value8 / value9))) < 1e-07)) goto done8;
done9:;
    word0 = recordwriters1168(value9, value11, value10, (frame + 48u));
    goto done7;
done8:;
    arg3 = 0.0;
    word2 = __builtin_fabs(value10) < 1.1920928955078125e-07;
    if (!U32(word2 ? 0u : U32(value10 != 0.0))) {
        value15 = recordwriters1168(value8, value9, value11, (frame + 48u));
        word0 = value15;
        if (!word0) goto done4;
        arg3 = load<F64>(frame, 48);
        decimal0 = arg3;
        if (decimal0 == 0.0) goto done3;
        if (__builtin_fabs(arg3) < 1.1920928955078125e-07) goto done3;
        arg3 = 0.0;
        if (value15 == 1u) goto done4;
        value4 = load<F64>(frame, 56);
        decimal0 = value4;
        if (decimal0 == 0.0) goto done3;
        if (!U32(__builtin_fabs(value4) < 1.1920928955078125e-07)) goto done4;
        goto done3;
    }
    arg3 = value8 + value9;
    value4 = (arg3 + value11) + value10;
    decimal1 = value4;
    word2 = __builtin_fabs(value4) < 1.1920928955078125e-07;
    if (!U32(word2 ? 0u : U32(decimal1 != 0.0))) {
        value15 = recordwriters1168(value8, arg3, (-value10), (frame + 48u));
        word0 = value15;
        if (!word0) {
            arg3 = 1.0;
            goto done4;
        }
        arg3 = load<F64>(frame, 48);
        decimal0 = arg3;
        if (decimal0 == 1.0) goto done3;
        magnitude = __builtin_fabs((1.0 - arg3));
        wide1 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
        decimal1 = __builtin_bit_cast(F64, wide1);
        decimal2 = 2.2250738585072014e-308;
        maximum = __builtin_wasm_max_f64(decimal1, decimal2);
        maximum2 = __builtin_wasm_max_f64(maximum, 1.0);
        if (!U32(magnitude < (maximum2 * 3.774758283725532e-15))) goto done5;
        goto done3;
    }
    arg3 = 1.0 / value8;
    value4 = arg3 * value9;
    value6 = value4 * value4;
    value7 = arg3 * value11;
    value5 = (((arg3 * value10) * 27.0) + (((value6 + value6) * value4) + ((value4 * -9.0) * value7))) / 54.0;
    arg3 = value5 * value5;
    value7 = (value6 + (value7 * -3.0)) / 9.0;
    value13 = value7 * (value7 * value7);
    value12 = arg3 - value13;
    value6 = value12 - value12;
    decimal0 = value6;
    if (!(decimal0 != value6)) {
        value6 = value4 / 3.0;
        if (value12 < 0.0) {
            arg3 = __builtin_sqrt(value7) * -2.0;
            decimal2 = value5 / __builtin_sqrt(value13);
            value4 = __builtin_wasm_min_f64(decimal2, 1.0);
            value7 = values1909((U32(value4 > -1.0) ? value4 : -1.0));
            value5 = (arg3 * (trigcosine((value7 / 3.0)))) - value6;
            store<F64>(frame, 48, value5);
            value4 = (arg3 * (trigcosine(((value7 + 6.283185307179586) / 3.0)))) - value6;
            arg2 = (frame + 48u) | 8u;
            value6 = -value6;
            arg1 = U32(value5 == 0.0) | U32(__builtin_fabs(value5) < 1.1920928955078125e-07);
            if (arg1) {
                word2 = __builtin_fabs(value4) < 1.1920928955078125e-07;
                if (word2 ? 0u : U32(value4 != 0.0)) goto done19;
                arg3 = (arg3 * (trigcosine(((value7 + -6.283185307179586) / 3.0)))) + value6;
                value4 = 0.0;
                goto done18;
            }
            if (value4 != value5) {
                magnitude2 = __builtin_fabs((value4 - value5));
                wide1 = U64(__builtin_bit_cast(U64, value4)) & 9218868437227405312ull;
                value13 = __builtin_bit_cast(F64, wide1);
                wide2 = U64(__builtin_bit_cast(U64, value5)) & 9218868437227405312ull;
                decimal2 = __builtin_bit_cast(F64, wide2);
                decimal3 = 2.2250738585072014e-308;
                value12 = __builtin_wasm_max_f64(decimal2, decimal3);
                word0 = !U32(magnitude2 < ((U32(value12 < value13) ? value13 : value12) * 3.774758283725532e-15));
                if (word0) goto done19;
            }
            arg3 = (arg3 * (trigcosine(((value7 + -6.283185307179586) / 3.0)))) + value6;
            value4 = 0.0;
            goto done16;
        done19:;
            store<F64>(frame, 56, value4);
            arg3 = (arg3 * (trigcosine(((value7 + -6.283185307179586) / 3.0)))) + value6;
            arg2 = frame + 64u;
            if (!arg1) goto done16;
        done18:;
            if (arg3 == 0.0) goto done14;
            if (__builtin_fabs(arg3) < 1.1920928955078125e-07) goto done14;
            goto done15;
        }
        magnitude3 = __builtin_fabs(value5);
        decimal0 = magnitude3 + __builtin_sqrt(value12);
        value12 = values1908(decimal0);
        value4 = U32(value5 > 0.0) ? (-value12) : value12;
        decimal0 = value4;
        if (decimal0 == 0.0) goto done22;
        if (__builtin_fabs(value12) < 1.1920928955078125e-07) goto done22;
        value4 = value4 + (value7 / value4);
    done22:;
        value5 = value4 - value6;
        store<F64>(frame, 48, value5);
        arg2 = (frame + 48u) | 8u;
        if (arg3 == 0.0) goto done14;
        if (__builtin_fabs(arg3) < 1.1920928955078125e-07) goto done14;
        if (arg3 != value13) {
            magnitude4 = __builtin_fabs((value13 - arg3));
            wide1 = U64(__builtin_bit_cast(U64, value13)) & 9218868437227405312ull;
            value7 = __builtin_bit_cast(F64, wide1);
            wide2 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
            decimal2 = __builtin_bit_cast(F64, wide2);
            decimal3 = 2.2250738585072014e-308;
            arg3 = __builtin_wasm_max_f64(decimal2, decimal3);
            word0 = !U32(magnitude4 < ((U32(arg3 < value7) ? value7 : arg3) * 3.774758283725532e-15));
            if (word0) goto done14;
        }
        arg3 = (value4 * -0.5) - value6;
        word2 = __builtin_fabs(value5) < 1.1920928955078125e-07;
        if (!U32(word2 ? 0u : U32(value5 != 0.0))) {
            if (arg3 == 0.0) goto done14;
            if (!U32(__builtin_fabs(arg3) < 1.1920928955078125e-07)) goto done24;
            goto done14;
        }
        if (arg3 == value5) goto done14;
        magnitude5 = __builtin_fabs((arg3 - value5));
        wide1 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
        value4 = __builtin_bit_cast(F64, wide1);
        wide2 = U64(__builtin_bit_cast(U64, value5)) & 9218868437227405312ull;
        decimal2 = __builtin_bit_cast(F64, wide2);
        decimal3 = 2.2250738585072014e-308;
        value5 = __builtin_wasm_max_f64(decimal2, decimal3);
        word0 = magnitude5 < ((U32(value4 > value5) ? value4 : value5) * 3.774758283725532e-15);
        if (word0) goto done14;
    done24:;
        store<F64>(frame, 56, arg3);
        arg2 = frame + 64u;
        goto done14;
    done16:;
        if (arg3 == value5) goto done14;
        magnitude6 = __builtin_fabs((arg3 - value5));
        wide1 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
        value6 = __builtin_bit_cast(F64, wide1);
        wide2 = U64(__builtin_bit_cast(U64, value5)) & 9218868437227405312ull;
        decimal2 = __builtin_bit_cast(F64, wide2);
        decimal3 = 2.2250738585072014e-308;
        value5 = __builtin_wasm_max_f64(decimal2, decimal3);
        word0 = magnitude6 < ((U32(value5 < value6) ? value6 : value5) * 3.774758283725532e-15);
        if (word0) goto done14;
    done15:;
        if ((arg2 - (frame + 48u)) == 8u) goto done26;
        word2 = __builtin_fabs(value4) < 1.1920928955078125e-07;
        if (!U32(word2 ? 0u : U32(value4 != 0.0))) {
            if (arg3 == 0.0) goto done14;
            if (!U32(__builtin_fabs(arg3) < 1.1920928955078125e-07)) goto done26;
            goto done14;
        }
        if (arg3 == value4) goto done14;
        magnitude7 = __builtin_fabs((arg3 - value4));
        wide1 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
        value5 = __builtin_bit_cast(F64, wide1);
        wide2 = U64(__builtin_bit_cast(U64, value4)) & 9218868437227405312ull;
        decimal2 = __builtin_bit_cast(F64, wide2);
        decimal3 = 2.2250738585072014e-308;
        value4 = __builtin_wasm_max_f64(decimal2, decimal3);
        word0 = magnitude7 < ((U32(value4 < value5) ? value5 : value4) * 3.774758283725532e-15);
        if (word0) goto done14;
    done26:;
        store<F64>(arg2, 0, arg3);
        arg2 = arg2 + 8u;
    done14:;
        word0 = S32((arg2 - (frame + 48u))) >> (3 & 31);
    done7:;
        value15 = word0;
        if (S32(word0) > 0) goto done3;
    }
    arg1 = 0u;
    goto done2;
done5:;
    arg3 = 1.0;
    if (value15 == 1u) goto done4;
    value4 = load<F64>(frame, 56);
    decimal0 = value4;
    if (decimal0 == 1.0) goto done3;
    magnitude8 = __builtin_fabs((1.0 - value4));
    wide1 = U64(__builtin_bit_cast(U64, value4)) & 9218868437227405312ull;
    decimal1 = __builtin_bit_cast(F64, wide1);
    decimal2 = 2.2250738585072014e-308;
    maximum3 = __builtin_wasm_max_f64(decimal1, decimal2);
    maximum4 = __builtin_wasm_max_f64(maximum3, 1.0);
    if (magnitude8 < (maximum4 * 3.774758283725532e-15)) goto done3;
done4:;
    store<F64>(((frame + 48u) + (value15 << 3)), 0u, arg3);
    ++value15;
done3:;
    arg1 = 0u;
    arg2 = 0u;
    do {
        arg3 = load<F64>(((frame + 48u) + (arg2 << 3)), 0u);
        decimal0 = arg3;
        if (!U32(decimal0 <= 1.00005)) goto done31;
        if (!U32(arg3 >= 1.0)) {
            magnitude9 = __builtin_fabs((1.0 - arg3));
            wide1 = U64(__builtin_bit_cast(U64, arg3)) & 9218868437227405312ull;
            decimal1 = __builtin_bit_cast(F64, wide1);
            decimal2 = 2.2250738585072014e-308;
            maximum5 = __builtin_wasm_max_f64(decimal1, decimal2);
            maximum6 = __builtin_wasm_max_f64(maximum5, 1.0);
            if (!U32(magnitude9 < (maximum6 * 3.774758283725532e-15))) goto done31;
        }
        arg3 = 1.0;
        if (S32(arg1) <= 0) goto done30;
        value4 = load<F64>(frame, 0);
        decimal0 = value4;
        if (decimal0 == 1.0) goto done29;
        magnitude10 = __builtin_fabs((1.0 - value4));
        wide1 = U64(__builtin_bit_cast(U64, value4)) & 9218868437227405312ull;
        decimal1 = __builtin_bit_cast(F64, wide1);
        decimal2 = 2.2250738585072014e-308;
        maximum7 = __builtin_wasm_max_f64(decimal1, decimal2);
        maximum8 = __builtin_wasm_max_f64(maximum7, 1.0);
        if (magnitude10 < (maximum8 * 3.774758283725532e-15)) goto done29;
        if (arg1 < 2u) goto done30;
        value4 = load<F64>(frame, 8);
        decimal0 = value4;
        if (decimal0 == 1.0) goto done29;
        magnitude11 = __builtin_fabs((1.0 - value4));
        wide1 = U64(__builtin_bit_cast(U64, value4)) & 9218868437227405312ull;
        decimal1 = __builtin_bit_cast(F64, wide1);
        decimal2 = 2.2250738585072014e-308;
        maximum9 = __builtin_wasm_max_f64(decimal1, decimal2);
        maximum10 = __builtin_wasm_max_f64(maximum9, 1.0);
        if (!U32(magnitude11 < (maximum10 * 3.774758283725532e-15))) goto done30;
        goto done29;
    done31:;
        if (!U32(arg3 >= -5e-05)) goto done33;
        if (arg3 <= 0.0) goto done34;
        if (arg3 == 0.0) goto done34;
        if (!U32(__builtin_fabs(arg3) < 1.1920928955078125e-07)) goto done33;
    done34:;
        arg3 = 0.0;
        if (S32(arg1) <= 0) goto done30;
        value4 = load<F64>(frame, 0);
        decimal0 = value4;
        if (decimal0 == 0.0) goto done29;
        if (__builtin_fabs(value4) < 1.1920928955078125e-07) goto done29;
        if (arg1 < 2u) goto done30;
        value4 = load<F64>(frame, 8);
        decimal0 = value4;
        if (decimal0 == 0.0) goto done29;
        if (!U32(__builtin_fabs(value4) < 1.1920928955078125e-07)) goto done30;
        goto done29;
    done33:;
        if (!U32(arg3 > 0.0)) goto done29;
        if (!U32(arg3 < 1.0)) goto done29;
    done30:;
        store<F64>((frame + (arg1 << 3)), 0u, arg3);
        ++arg1;
    done29:;
        ++arg2;
        word0 = arg2;
    } while (word0 != value15);
    if (!arg1) {
        arg1 = 0u;
        goto done2;
    }
    arg2 = 0u;
    if (S32(arg1) > 0) {
        do {
            arg3 = load<F64>((frame + (arg2 << 3)), 0u);
            decimal2 = recordwriters621(arg3, value8, value9);
            decimal1 = recordwriters621(arg3, decimal2, value11);
            decimal0 = recordwriters621(arg3, decimal1, value10);
            if (__builtin_fabs(decimal0) < 1e-05) goto done36;
            ++arg2;
            word0 = arg2;
        } while (word0 != arg1);
    }
    arg3 = (((value8 - value8) * value9) * value11) * value10;
    decimal0 = arg3;
    if (decimal0 != arg3) {
        arg1 = 0u;
        goto done2;
    }
    value15 = 0u;
    store<U64>(frame, 72, load<U64>(4559800u, 0));
    store<U64>((frame + 64u), 0u, load<U64>(4559792u, 0));
    store<U64>(frame, 56, load<U64>(4559784u, 0));
    store<U64>(frame, 48, load<U64>(4559776u, 0));
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 80, 0ull);
    word0 = frame + 48u;
    arg1 = recordwriters1168((value8 * 3.0), (value9 + value9), value11, (frame + 80u));
    if (!arg1) goto branch41;
    arg2 = 0u;
    if (arg1 != 1u) {
        arg3 = load<F64>(frame, 80);
        decimal1 = arg3;
        if (!U32(decimal1 >= 0.0)) goto done44;
        if (!U32(arg3 <= 1.0)) goto done44;
        store<F64>(frame, 32, arg3);
        arg2 = 1u;
    done44:;
        arg1 = arg1 & 1u;
        arg3 = load<F64>(frame, 88);
        decimal1 = arg3;
        if (!U32(decimal1 >= 0.0)) goto done45;
        if (!U32(arg3 <= 1.0)) goto done45;
        store<F64>(((frame + 32u) | (arg2 << 3)), 0u, arg3);
        ++arg2;
    done45:;
        value15 = 2u;
        if (!arg1) goto done42;
    }
    arg3 = load<F64>(((frame + 80u) + (value15 << 3)), 0u);
    decimal1 = arg3;
    if (!U32(decimal1 >= 0.0)) goto done42;
    if (!U32(arg3 <= 1.0)) goto done42;
    store<F64>(((frame + 32u) + (arg2 << 3)), 0u, arg3);
    ++arg2;
done42:;
    switch ((arg2 - 1u)) {
        case 0: goto done48;
        case 1: goto done47;
        default: goto done46;
    }
done48:;
    store<F64>(frame, 64, load<F64>(frame, 32));
    word1 = 1u;
    goto done40;
done47:;
    arg3 = load<F64>(frame, 40);
    value4 = load<F64>(frame, 32);
    store<F64>(frame, 64, (U32(arg3 > value4) ? arg3 : value4));
    store<F64>(frame, 56, (U32(arg3 < value4) ? arg3 : value4));
    word1 = 0u;
    goto done40;
done46:;
    word1 = 2u - arg2;
    goto done40;
branch41:;
    word1 = 2u;
done40:;
    value15 = word1;
    arg3 = load<F64>((word0 + (word1 << 3)), 0u);
    do {
        value5 = arg3;
        decimal2 = recordwriters621(arg3, value8, value9);
        decimal1 = recordwriters621(arg3, decimal2, value11);
        value4 = recordwriters621(value5, decimal1, value10);
        ++value15;
        arg3 = load<F64>(((frame + 48u) + (value15 << 3)), 0u);
        magnitude12 = __builtin_fabs(value4);
        if (magnitude12 < 1e-08) goto done51;
        decimal3 = recordwriters621(arg3, value8, value9);
        decimal2 = recordwriters621(arg3, decimal3, value11);
        value6 = recordwriters621(arg3, decimal2, value10);
        value7 = (value4 - value4) * value6;
        decimal0 = value7;
        if (decimal0 != value7) goto done50;
        arg1 = value4 > 0.0;
        word0 = arg1;
        if (word0 & U32(value6 > 0.0)) goto done50;
        arg2 = 0u;
        value17 = value4 < 0.0;
        if (!value17) {
            value4 = arg3;
            goto done52;
        }
        value4 = arg3;
        if (value6 < 0.0) goto done50;
    done52:;
        do {
            value6 = (value5 + value4) * 0.5;
            decimal2 = recordwriters621(value6, value8, value9);
            decimal1 = recordwriters621(value6, decimal2, value11);
            value7 = recordwriters621(value6, decimal1, value10);
            magnitude13 = __builtin_fabs(value7);
            if (magnitude13 < 1e-08) {
                value5 = value6;
                goto done51;
            }
            value18 = U32(value17 & U32(value7 < 0.0)) | U32(arg1 & U32(value7 > 0.0));
            value5 = value18 ? value6 : value5;
            value4 = value18 ? value4 : value6;
            ++arg2;
            word0 = arg2;
        } while (word0 != 1000u);
        goto done50;
    done51:;
        if (!U32(value5 >= 0.0)) goto done50;
        if (S32(value16) <= 0) goto done56;
        decimal0 = load<F64>(frame, 0) - value5;
        magnitude14 = __builtin_fabs(decimal0);
        if (magnitude14 < 1e-08) goto done50;
        if (value16 < 2u) goto done56;
        decimal0 = load<F64>(frame, 8) - value5;
        magnitude15 = __builtin_fabs(decimal0);
        if (magnitude15 < 1e-08) goto done50;
    done56:;
        store<F64>((frame + (value16 << 3)), 0u, value5);
        ++value16;
    done50:;
    } while (value15 != 3u);
    arg1 = 0u;
    if (S32(value16) <= 0) goto done2;
    arg2 = 0u;
    do {
        arg3 = load<F64>((frame + (arg2 << 3)), 0u);
        decimal2 = recordwriters621(arg3, value8, value9);
        decimal1 = recordwriters621(arg3, decimal2, value11);
        decimal0 = recordwriters621(arg3, decimal1, value10);
        if (__builtin_fabs(decimal0) < 1e-05) goto done36;
        ++arg2;
        word1 = arg2;
    } while (value16 != word1);
    goto done2;
done36:;
    store<F64>(arg4, 0, arg3);
    arg1 = 1u;
done2:;
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 1944
void mathusers1944(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0, word1;
    F32 value20 = 0, value21 = 0;
    value14 = load<U16>(input, 928);
    value12 = value14 >> 8;
    value17 = value14 & 255u;
    value15 = (value17 << 2) + 5708540u;
    value7 = 5471208u;
repeat2:;
    value6 = 0u;
    value8 = load<U32>(value7, 0);
    value4 = load<U8>(value8, 6);
    if (value4) {
        value18 = value8 + 8u;
        value7 = 0u;
        value5 = U32(load<U8>(5709016u, 0));
        value6 = value4;
        do {
            value13 = S32((value6 + value7)) >> (1 & 31);
            value10 = value18 + (value13 << 3);
            if (!(value5 & 1u)) {
                value4 = fillmemory(5708540u, 0u, 476u);
                sortpetals();
                value9 = load<U8>(5721065u, 0);
                word0 = value9;
                if (!word0) goto done6;
                value16 = 0u;
                value5 = 0u;
                if ((value9 - 1u) >= 3u) {
                    value19 = value9 & 252u;
                    do {
                        store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value4), 0u, value5);
                        value11 = value5 | 1u;
                        store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value4), 0u, value11);
                        value11 = value5 | 2u;
                        store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value4), 0u, value11);
                        value11 = value5 | 3u;
                        store<U32>(((U32(load<U8>((value11 + 5721066u), 0u)) << 2) + value4), 0u, value11);
                        value5 = value5 + 4u;
                        word0 = value5;
                    } while (word0 != value19);
                }
                value9 = value9 & 3u;
                word0 = value9;
                if (!word0) goto done6;
                do {
                    store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value4), 0u, value5);
                    ++value5;
                    ++value16;
                    word0 = value16;
                } while (word0 != value9);
            done6:;
                store<U8>(5709016u, 0, 1u);
            }
            value4 = load<U8>(value10, 1);
            word1 = value4;
            if (value12 != word1) {
                word0 = value4 > value12;
                goto done10;
            }
            value4 = load<U8>(value10, 0);
            value5 = load<U32>(((value4 << 2) + 5708540u), 0u);
            word0 = value5;
            value9 = load<U32>(value15, 0);
            word1 = value9;
            if (word0 != word1) {
                word0 = value5 < value9;
                goto done10;
            }
            word0 = value4 < value17;
        done10:;
            value9 = word0;
            value5 = 1u;
            value7 = value9 ? (value13 + 1u) : value7;
            word0 = value7;
            value6 = value9 ? value6 : value13;
            word1 = value6;
        } while (word0 != word1);
    }
    if (!load<U8>(value8, 7)) {
        value7 = (value8 + (value6 << 2)) + 256u;
        goto repeat2;
    }
    do {
        if (!(U32(load<U8>(value8, 6)) == value6)) goto branch17;
        value6 = U32(load<U8>(value8, 4));
        value8 = load<U32>(value8, 0);
        word0 = value8;
    } while (!load<U8>(word0, 7));
    goto done15;
branch17:;
    value7 = value8 + (value6 << 3);
    if (!load<U8>(5709016u, 0)) {
        word0 = fillmemory(5708540u, 0u, 476u);
        sortpetals();
        value5 = load<U8>(5721065u, 0);
        word0 = value5;
        if (!word0) goto done19;
        value9 = 0u;
        value4 = 0u;
        if ((value5 - 1u) >= 3u) {
            value13 = value5 & 252u;
            do {
                store<U32>(((U32(load<U8>((value4 + 5721066u), 0u)) << 2) + 5708540u), 0u, value4);
                value10 = value4 | 1u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708540u), 0u, value10);
                value10 = value4 | 2u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708540u), 0u, value10);
                value10 = value4 | 3u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708540u), 0u, value10);
                value4 = value4 + 4u;
                word0 = value4;
            } while (word0 != value13);
        }
        value5 = value5 & 3u;
        word0 = value5;
        if (!word0) goto done19;
        do {
            store<U32>(((U32(load<U8>((value4 + 5721066u), 0u)) << 2) + 5708540u), 0u, value4);
            ++value4;
            ++value9;
            word0 = value9;
        } while (word0 != value5);
    done19:;
        store<U8>(5709016u, 0, 1u);
    }
    value4 = load<U8>(value7, 9);
    word1 = value4;
    if (value12 != word1) {
        if (value4 < value12) goto done15;
        if (value8) goto done23;
        goto done15;
    }
    value4 = load<U32>(value15, 0);
    word0 = value4;
    value5 = load<U8>(value7, 8);
    value7 = load<U32>(((value5 << 2) + 5708540u), 0u);
    if (word0 != value7) {
        if (value4 < value7) goto done15;
        if (!value8) goto done15;
        goto done23;
    }
    if (value5 > (value14 & 255u)) goto done15;
    if (!value8) goto done15;
done23:;
    value7 = load<U32>(5471212u, 0);
    value4 = U32(load<U8>(value7, 6));
    goto done14;
done15:;
    value7 = load<U32>(5471212u, 0);
    value8 = value7;
    word0 = value8;
    value4 = load<U8>(value7, 6);
    value6 = value4;
    word0 = value6;
done14:;
    if (value7 != value8) goto done27;
    if (value4 != value6) goto done27;
    value20 = 1.0f;
    word0 = 0u;
    goto done26;
done27:;
    value6 = load<U32>((value8 + (value6 << 3)), 12u);
    value20 = value6 ? 0.20000000298023224f : 1.0f;
    word0 = value6 != 0u;
done26:;
    value6 = word0;
    time_ms = clockms();
    value2 = load<F64>(input, 944);
    store<F64>(input, 944, time_ms);
    if (load<U8>(input, 930)) {
        store<U8>(input, 930, 0u);
        value20 = F32(value6);
        store<F32>(input, 936, value20);
        store<F32>(input, 932, value20);
        return;
    }
    value21 = F32((time_ms - value2));
    if (value6) {
        value2 = F64(load<F32>(input, 932));
        if (value2 > 0.9999) {
            store<U32>(input, 932, 1065353216u);
            value1 = 1.0;
            value2 = F64(load<F32>(input, 936));
            decimal0 = 1.0 - value2;
            value3 = F64(value20);
            if (!U32(value3 > 0.99999)) {
                decimal1 = ((recordwriters543((1.0 - value3))) * 0.06) * F64(value21);
                value1 = -expmone(decimal1);
            }
            minimum = __builtin_wasm_min_f64(value1, 1.0);
            value3 = U32(value1 < 0.0) ? 0.0 : minimum;
            value1 = (decimal0 * value3) + value2;
            if (!U32(value3 > 0.0)) goto done33;
            if (value1 != value2) goto done33;
            value1 = nextfloat(value2, 1.0);
        done33:;
            store<F32>(input, 936, F32(value1));
            return;
        }
        value1 = 1.0;
        value3 = F64(__builtin_sqrtf(value20));
        if (!U32(value3 > 0.99999)) {
            decimal0 = ((recordwriters543((1.0 - value3))) * 0.06) * F64(value21);
            value1 = -expmone(decimal0);
        }
        minimum2 = __builtin_wasm_min_f64(value1, 1.0);
        value3 = U32(value1 < 0.0) ? 0.0 : minimum2;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done35;
        if (value1 != value2) goto done35;
        value1 = nextfloat(value2, 1.0);
    done35:;
        store<F32>(input, 932, F32(value1));
        return;
    }
    value2 = F64(load<F32>(input, 936));
    if (value2 > 0.0001) {
        value1 = 1.0;
        value3 = F64(value20);
        if (!U32(value3 > 0.99999)) {
            decimal0 = ((recordwriters543((1.0 - value3))) * 0.06) * F64(value21);
            value1 = -expmone(decimal0);
        }
        minimum3 = __builtin_wasm_min_f64(value1, 1.0);
        value3 = U32(value1 < 0.0) ? 0.0 : minimum3;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done38;
        if (value1 != value2) goto done38;
        value1 = nextfloat(value2, 0.0);
    done38:;
        store<F32>(input, 936, F32(value1));
        return;
    }
    store<U32>(input, 936, 0u);
    value1 = 1.0;
    value2 = F64(load<F32>(input, 932));
    decimal0 = 0.0 - value2;
    value3 = F64(__builtin_sqrtf(value20));
    if (!U32(value3 > 0.99999)) {
        decimal1 = ((recordwriters543((1.0 - value3))) * 0.06) * F64(value21);
        value1 = -expmone(decimal1);
    }
    minimum4 = __builtin_wasm_min_f64(value1, 1.0);
    value3 = U32(value1 < 0.0) ? 0.0 : minimum4;
    value1 = (decimal0 * value3) + value2;
    if (!U32(value3 > 0.0)) goto done41;
    if (value1 != value2) goto done41;
    value1 = nextfloat(value2, 0.0);
done41:;
    store<F32>(input, 932, F32(value1));
}

// 原函式 2327
void mathusers2327(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 decimal2;
    U32 value6 = 0;
    F32 value7 = 0, value8 = 0, real1;
    if (!load<U8>(6377560u, 0)) {
        time_ms = clockms();
        store<U8>(6377560u, 0, 1u);
        store<F64>(6377552u, 0, time_ms);
    }
    if (load<U8>(5704624u, 0)) {
        store<U64>(6377552u, 0, load<U64>(5704608u, 0));
    }
    value2 = load<F64>(6376208u, 0);
    const F64 time_ms2 = clockms();
    value6 = load<U32>(6376112u, 0);
    decimal0 = (time_ms2 - load<F64>(6377552u, 0)) * 0.01;
    decimal0 = values453(decimal0, 6.283185307179586);
    value3 = trigsine(decimal0);
    value4 = load<F64>(6376216u, 0);
    value5 = load<F64>(6376200u, 0);
    decimal1 = load<F64>(6376192u, 0);
    value7 = F32(((F64(arg2) * 6.283185307179586) / F64(value6)));
    arg2 = value6 == 2u;
    value7 = F32((decimal1 + (F64((arg2 ? value7 : (F32((F64(value7) + -1.5707963267948966))))))));
    real1 = sinef(value7);
    decimal2 = 1.0 - value4;
    decimal2 = decimal2 * (F64(((U32(value6 == 1u) ? 0.0f : (arg2 ? 45.0f : 90.0f)) + (F32(((value2 * -50.0) * ((value3 * 0.5) + 0.5)))))));
    value2 = value5 / 30.0;
    const F64 minimum = __builtin_wasm_min_f64(value2, 1.0);
    value2 = U32(value2 < 0.0) ? 0.0 : minimum;
    value8 = F32((decimal2 * (F64((F32(((1.0 - value2) + (value2 * 0.5))))))));
    store<F32>(arg1, 4, ((real1 * value8) + 125.0f));
    store<F32>(arg1, 0, ((cosinef(value7) * value8) + 150.0f));
}

// 原函式 2363
void mathusers2363(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F64 value7 = 0, value8 = 0, decimal1, decimal2;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 maximum2;
    U32 value9 = 0, word0, word1;
    word0 = arg1;
    value9 = load<U32>(arg2, 0);
    if (value9) {
        word1 = load<U32>(value9, 28);
        goto done2;
    }
    word1 = 0u;
done2:;
    store<U32>(word0, 0, word1);
    word0 = arg1;
    if (!load<U8>(arg2, 88)) {
        decimal1 = load<F64>(arg2, 72);
        goto done3;
    }
    time_ms = clockms();
    decimal1 = load<F64>(arg2, 72);
    value8 = load<F64>(arg2, 64);
    decimal2 = (time_ms - load<F64>(arg2, 80)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal2, 0.0);
    decimal1 = ((decimal1 - value8) * __builtin_wasm_min_f64(maximum, 1.0)) + value8;
done3:;
    value4 = F32(decimal1);
    store<F32>(word0, 4, value4);
    word0 = arg1;
    if (!load<U8>(arg2, 120)) {
        decimal1 = load<F64>(arg2, 104);
        goto done5;
    }
    time_ms2 = clockms();
    decimal1 = load<F64>(arg2, 104);
    value8 = load<F64>(arg2, 96);
    decimal2 = (time_ms2 - load<F64>(arg2, 112)) / 120.0;
    maximum2 = __builtin_wasm_max_f64(decimal2, 0.0);
    decimal1 = ((decimal1 - value8) * __builtin_wasm_min_f64(maximum2, 1.0)) + value8;
done5:;
    value5 = F32(decimal1);
    store<F32>(word0, 8, value5);
    value8 = recordreaders994((arg2 + 128u));
    store<F64>(arg1, 16, value8);
    arg2 = load<U32>(arg2, 0);
    if (!(U32(load<U8>(arg2, 60)) & 4u)) goto done7;
    arg2 = load<U32>(arg2, 136);
    if (!arg2) goto done7;
    arg2 = load<U32>(arg2, 84);
    mathusers1251(arg2);
    if (arg3) {
        value7 = load<F64>(arg2, 280);
        value3 = F32(value7);
        value6 = sinef(value3);
        value3 = cosinef(value3);
        store<F32>(arg1, 4, (load<F32>(arg2, 268) + ((value4 * value3) - (value6 * value5))));
        value4 = (value4 * value6) + (value3 * value5);
        word0 = arg2 + 272u;
        goto done8;
    }
    value7 = load<F64>(arg2, 256);
    value3 = F32(value7);
    value6 = sinef(value3);
    value3 = cosinef(value3);
    store<F32>(arg1, 4, (load<F32>(arg2, 244) + ((value4 * value3) - (value6 * value5))));
    value4 = (value4 * value6) + (value3 * value5);
    word0 = arg2 + 248u;
done8:;
    value5 = load<F32>(word0, 0);
    store<F64>(arg1, 16, (value8 + value7));
    store<F32>(arg1, 8, (value4 + value5));
done7:;
}

// 原函式 2513
void mathusers2513(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, decimal1;
    U32 value11 = 0, value12 = 0, word0, word2;
    value11 = load<U32>(arg1, 16);
    word0 = load<U32>(arg1, 0);
    value5 = load<F32>(word0, 0);
    if (value5 != 0.0f) {
        value9 = load<F64>(arg3, 0);
        value6 = sinef(value5);
        value7 = F32(load<F64>(arg2, 0));
        value5 = cosinef(value5);
        value8 = F32(value9);
        store<F64>(arg2, 0, (F64(((value7 * value5) - (value6 * value8)))));
        store<F64>(arg3, 0, (F64(((value7 * value6) + (value5 * value8)))));
        value7 = F32(load<F64>(arg4, 0));
        value8 = F32(load<F64>(arg5, 0));
        store<F64>(arg4, 0, (F64(((value5 * value7) - (value6 * value8)))));
        store<F64>(arg5, 0, (F64(((value7 * value6) + (value5 * value8)))));
    }
    decimal1 = load<F64>(arg2, 0);
    word2 = load<U32>(arg1, 4);
    store<F64>(arg2, 0, (decimal1 * F64(load<F32>(word2, 0))));
    decimal1 = load<F64>(arg3, 0);
    word2 = load<U32>(arg1, 8);
    value9 = decimal1 * F64(load<F32>(word2, 0));
    store<F64>(arg3, 0, value9);
    value12 = load<U32>(arg1, 12);
    if (load<U8>(value12, 6)) {
        value10 = load<F64>(arg2, 0);
        store<F64>(arg2, 0, value9);
        store<F64>(arg3, 0, value10);
        value9 = load<F64>(arg4, 0);
        store<F64>(arg4, 0, load<F64>(arg5, 0));
        store<F64>(arg5, 0, value9);
    }
    if (load<U8>(value12, 4)) {
        decimal1 = F64(load<U32>(value11, 124));
        store<F64>(arg2, 0, (decimal1 - load<F64>(arg2, 0)));
        store<F64>(arg4, 0, (-load<F64>(arg4, 0)));
    }
    if (load<U8>(value12, 5)) {
        decimal1 = F64(load<U32>(value11, 128));
        store<F64>(arg3, 0, (decimal1 - load<F64>(arg3, 0)));
        store<F64>(arg5, 0, (-load<F64>(arg5, 0)));
    }
    decimal1 = load<F64>(arg2, 0);
    word2 = load<U32>(arg1, 20);
    store<F64>(arg2, 0, (decimal1 + F64(load<F32>(word2, 0))));
    decimal1 = load<F64>(arg3, 0);
    word2 = load<U32>(arg1, 24);
    store<F64>(arg3, 0, (decimal1 + F64(load<F32>(word2, 0))));
}

// 原函式 2514
void mathusers2514(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, decimal1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0, word1;
    U32 word2;
    value3 = load<F64>(arg2, 0);
    value15 = load<U32>(arg1, 16);
    word0 = load<U32>(arg1, 0);
    value10 = load<F32>(word0, 0);
    if (value10 == 0.0f) {
        value2 = load<F64>(arg2, 8);
        goto done2;
    }
    value11 = sinef(value10);
    value2 = load<F64>(arg2, 8);
    value12 = F32(value3);
    value13 = cosinef(value10);
    value14 = F32(value2);
    value2 = F64(((value11 * value12) + (value13 * value14)));
    value3 = F64(((value12 * value13) - (value11 * value14)));
done2:;
    word1 = load<U32>(arg1, 8);
    value5 = F64(load<F32>(word1, 0));
    value2 = value2 * value5;
    word2 = load<U32>(arg1, 4);
    value7 = F64(load<F32>(word2, 0));
    value4 = value3 * value7;
    value16 = load<U32>(arg1, 12);
    value17 = load<U8>(value16, 6);
    value3 = value17 ? value2 : value4;
    value18 = load<U8>(value16, 4);
    if (value18) {
        value3 = F64(load<U32>(value15, 124)) - value3;
    }
    value2 = value17 ? value4 : value2;
    value16 = load<U8>(value16, 5);
    if (value16) {
        value2 = F64(load<U32>(value15, 128)) - value2;
    }
    word2 = load<U32>(arg1, 20);
    value8 = F64(load<F32>(word2, 0));
    value4 = value3 + value8;
    store<F64>(arg2, 0, value4);
    word2 = load<U32>(arg1, 24);
    value9 = F64(load<F32>(word2, 0));
    value6 = value2 + value9;
    store<F64>(arg2, 8, value6);
    value3 = load<F64>(arg2, 16);
    if (value10 == 0.0f) {
        value2 = load<F64>(arg2, 24);
        goto done6;
    }
    value11 = sinef(value10);
    value2 = load<F64>(arg2, 24);
    value12 = F32(value3);
    value10 = cosinef(value10);
    value13 = F32(value2);
    value2 = F64(((value11 * value12) + (value10 * value13)));
    value3 = F64(((value12 * value10) - (value11 * value13)));
done6:;
    value2 = value2 * value5;
    value5 = value3 * value7;
    value3 = value17 ? value2 : value5;
    if (value18) {
        value3 = F64(load<U32>(value15, 124)) - value3;
    }
    value2 = value17 ? value5 : value2;
    word0 = arg2;
    if (value16) {
        decimal1 = F64(load<U32>(value15, 128)) - value2;
        goto done9;
    }
    decimal1 = value2;
done9:;
    value2 = decimal1 + value9;
    store<F64>(word0, 24, value2);
    value3 = value3 + value8;
    store<F64>(arg2, 16, value3);
    if (value3 < value4) {
        store<F64>(arg2, 16, value4);
        store<F64>(arg2, 0, value3);
    }
    if (value2 < value6) {
        store<F64>(arg2, 24, value6);
        store<F64>(arg2, 8, value2);
    }
}

// 原函式 2530
void mathusers2530(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    value4 = load<U32>(word1, 0);
    store<U64>(frame, 24, (load<U64>((value4 + 16u), 0u)));
    store<U64>(frame, 16, load<U64>(value4, 8));
    store<U64>(frame, 8, load<U64>(value4, 0));
    value7 = load<F32>(arg3, 0);
    value8 = load<F32>(arg3, 4);
    store<U8>(value4, 48, 1u);
    value13 = load<F32>(value4, 16);
    value14 = value13 * 0.0f;
    value9 = load<F32>(value4, 0);
    value11 = load<F32>(value4, 8);
    store<F32>(value4, 0, (value14 + (value9 + (value11 * 0.0f))));
    value15 = load<F32>(value4, 20);
    value16 = value15 * 0.0f;
    value12 = load<F32>(value4, 4);
    value10 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value16 + (value12 + (value10 * 0.0f))));
    store<F32>(value4, 8, (value14 + (value11 + (value9 * 0.0f))));
    store<F32>(value4, 12, (value16 + (value10 + (value12 * 0.0f))));
    store<F32>(value4, 16, (value13 + ((value9 * value7) + (value8 * value11))));
    store<F32>(value4, 20, (value15 + ((value12 * value7) + (value8 * value10))));
    value17 = load<F64>(value5, 8);
    value7 = load<F32>(value5, 40);
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    store<U8>(value5, 48, 1u);
    value13 = load<F32>(value5, 16);
    value9 = load<F32>(value5, 0);
    value11 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value13 + ((value9 * 0.0f) + (value11 * 0.0f))));
    value8 = load<F32>(value5, 20);
    value12 = load<F32>(value5, 4);
    value10 = load<F32>(value5, 12);
    store<F32>(value5, 20, (value8 + ((value12 * 0.0f) + (value10 * 0.0f))));
    value18 = trigcosine((value17 * 0.03));
    decimal1 = F64((F32((((trigcosine((value17 * 0.01))) * -0.5) + 0.5))));
    const F64 minimum = __builtin_wasm_min_f64(F64(value7), 1.0);
    value17 = U32(value7 < 0.0f) ? 0.0 : minimum;
    value17 = (F64(S32(arg4)) * 0.1) * (F64((F32(((decimal1 * (1.0 - value17)) + (value17 * (F64((F32(((value18 * -0.5) + 0.5)))))))))));
    value18 = trigsine(value17);
    value14 = value8 * 0.0f;
    value7 = F32(trigcosine(value17));
    value8 = F32(value18);
    store<F32>(value5, 12, (value14 + ((value10 * value7) - (value12 * value8))));
    value13 = value13 * 0.0f;
    store<F32>(value5, 8, (value13 + ((value11 * value7) - (value9 * value8))));
    store<F32>(value5, 4, (value14 + ((value12 * value7) + (value10 * value8))));
    store<F32>(value5, 0, (value13 + ((value9 * value7) + (value11 * value8))));
    value9 = load<F32>(arg3, 0);
    value7 = load<F32>(arg3, 4);
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    store<U8>(arg3, 48, 1u);
    value10 = load<F32>(arg3, 16);
    value8 = load<F32>(arg3, 0);
    value13 = -value9;
    value9 = load<F32>(arg3, 8);
    store<F32>(arg3, 16, (value10 + ((value8 * value13) - (value7 * value9))));
    value14 = load<F32>(arg3, 20);
    value15 = value14 * 0.0f;
    value11 = load<F32>(arg3, 4);
    value12 = load<F32>(arg3, 12);
    store<F32>(arg3, 12, (value15 + ((value11 * 0.0f) + value12)));
    value10 = value10 * 0.0f;
    store<F32>(arg3, 8, (value10 + (value9 + (value8 * 0.0f))));
    store<F32>(arg3, 0, (value10 + (value8 + (value9 * 0.0f))));
    store<F32>(arg3, 20, (value14 + ((value11 * value13) - (value12 * value7))));
    store<F32>(arg3, 4, (value15 + (value11 + (value12 * 0.0f))));
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    arg3 = owners382(arg2);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg2, 388)));
    }
    store<U64>(value4, 0, load<U64>(frame, 8));
    store<U64>(value4, 16, load<U64>(frame, 24));
    store<U64>(value4, 8, load<U64>(frame, 16));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2531
void mathusers2531(U32 arg1, U32 arg2, F32 arg3) {
    U32 value3 = 0, frame = 0, word0, word1, word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 decimal2;
    F64 minimum;
    frame = clientmem::pushframe(432);
    time_ms = clockms();
    if (!U32(time_ms < load<F64>(arg2, 8))) {
        store<F32>(arg2, 4, owners425(-6.2831854820251465f, 6.2831854820251465f));
        time_ms2 = clockms();
        store<F64>(arg2, 8, (time_ms2 + F64(owners425(200.0f, 1500.0f))));
    }
    value14 = F64(load<F32>(arg2, 4));
    value13 = F64(load<F32>(arg2, 0));
    word2 = load<U32>(arg1, 0);
    decimal2 = F64(load<F32>(word2, 0)) * -0.009751135769866496;
    value12 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value12), 1.0);
    value15 = U32(value12 > 0.0) ? 0.0 : minimum;
    value12 = ((value14 - value13) * value15) + value13;
    if (!U32(value15 > 0.0)) goto done3;
    if (value12 != value13) goto done3;
    value12 = nextfloat(value13, value14);
done3:;
    store<F32>(arg2, 0, F32(value12));
    if (!(U32(load<U8>(6356796u, 0)) & 1u)) {
        indirect410(frame, 420558u);
        browserhooks403(6356368u, frame, 2.0f, 1u, 1u, 1.0f);
        owners443(frame);
        store<U8>(6356796u, 0, 1u);
    }
    word1 = load<U32>(arg1, 4);
    value3 = load<U32>(word1, 0);
    store<U64>(frame, 16, load<U64>(value3, 16));
    store<U64>(frame, 8, load<U64>(value3, 8));
    store<U64>(frame, 0, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value6 = load<F32>(value3, 16);
    value5 = load<F32>(value3, 0);
    value7 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value6 + ((value5 * 31.5f) + (value7 * arg3))));
    value6 = value6 * 0.0f;
    store<F32>(value3, 8, (value6 + (value7 + (value5 * 0.0f))));
    store<F32>(value3, 0, (value6 + (value5 + (value7 * 0.0f))));
    value6 = load<F32>(value3, 20);
    value8 = value6 * 0.0f;
    value5 = load<F32>(value3, 4);
    value7 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value8 + (value5 + (value7 * 0.0f))));
    store<F32>(value3, 12, (value8 + (value7 + (value5 * 0.0f))));
    store<F32>(value3, 20, (value6 + ((value5 * 31.5f) + (value7 * arg3))));
    arg3 = load<F32>(arg2, 0);
    word0 = load<U32>(arg1, 4);
    arg2 = load<U32>(word0, 0);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value7 * 0.0f) + (value6 * 0.0f))));
    value5 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value5 + ((value8 * 0.0f) + (value10 * 0.0f))));
    value13 = F64(arg3);
    value12 = trigsine(value13);
    value11 = value5 * 0.0f;
    arg3 = F32(trigcosine(value13));
    value5 = F32(value12);
    store<F32>(arg2, 12, (value11 + ((value10 * arg3) - (value8 * value5))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value6 * arg3) - (value7 * value5))));
    store<F32>(arg2, 4, (value11 + ((value8 * arg3) + (value10 * value5))));
    store<F32>(arg2, 0, (value9 + ((value7 * arg3) + (value6 * value5))));
    word0 = load<U32>(arg1, 4);
    arg1 = load<U32>(word0, 0);
    arg2 = owners382(6356368u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6356756u, 0)));
    }
    store<U64>(value3, 0, load<U64>(frame, 0));
    store<U64>(value3, 16, load<U64>(frame, 16));
    store<U64>(value3, 8, load<U64>(frame, 8));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 432);
}

// 原函式 2532
void mathusers2532(U32 arg1, F32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, value7 = 0, word0, word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F64 value14 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    value5 = load<U32>(word1, 0);
    store<U64>(frame, 40, (load<U64>((value5 + 16u), 0u)));
    store<U64>(frame, 32, load<U64>(value5, 8));
    store<U64>(frame, 24, load<U64>(value5, 0));
    store<U8>(value5, 48, 1u);
    value8 = load<F32>(value5, 16);
    value9 = load<F32>(value5, 0);
    value10 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value8 + ((value9 * arg2) + (value10 * arg3))));
    value8 = value8 * 0.0f;
    store<F32>(value5, 8, (value8 + (value10 + (value9 * 0.0f))));
    store<F32>(value5, 0, (value8 + (value9 + (value10 * 0.0f))));
    value8 = load<F32>(value5, 20);
    value11 = value8 * 0.0f;
    value9 = load<F32>(value5, 4);
    value10 = load<F32>(value5, 12);
    store<F32>(value5, 4, (value11 + (value9 + (value10 * 0.0f))));
    store<F32>(value5, 12, (value11 + (value10 + (value9 * 0.0f))));
    store<F32>(value5, 20, (value8 + ((value9 * arg2) + (value10 * arg3))));
    arg2 = load<F32>(value4, 8);
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    store<U8>(value4, 48, 1u);
    value12 = load<F32>(value4, 16);
    value9 = load<F32>(value4, 0);
    value10 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value12 + ((value9 * 0.0f) + (value10 * 0.0f))));
    arg3 = load<F32>(value4, 20);
    value8 = load<F32>(value4, 4);
    value11 = load<F32>(value4, 12);
    store<F32>(value4, 20, (arg3 + ((value8 * 0.0f) + (value11 * 0.0f))));
    value13 = arg3 * 0.0f;
    value14 = F64((arg2 * arg4));
    arg2 = F32(trigcosine(value14));
    arg3 = F32(trigsine(value14));
    store<F32>(value4, 12, (value13 + ((value11 * arg2) - (value8 * arg3))));
    arg4 = value12 * 0.0f;
    store<F32>(value4, 8, (arg4 + ((value10 * arg2) - (value9 * arg3))));
    store<F32>(value4, 4, (value13 + ((value8 * arg2) + (value11 * arg3))));
    store<F32>(value4, 0, (arg4 + ((value9 * arg2) + (value10 * arg3))));
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    store<U8>(frame, 6, 110u);
    store<U8>(frame, 18, 110u);
    store<U16>(frame, 16, 33418u);
    store<U16>(frame, 4, 33418u);
    setfillcolor(value4, (frame + 4u));
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    value7 = owners382(6345136u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(value4);
        word0 = load<U32>(value4, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6345524u, 0)));
    }
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    store<U8>(frame, 2, 89u);
    store<U8>(frame, 10, 89u);
    store<U16>(frame, 8, 26992u);
    store<U16>(frame, 0, 26992u);
    setfillcolor(value4, frame);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    value4 = owners382(6345568u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6345956u, 0)));
    }
    store<U64>(value5, 0, load<U64>(frame, 24));
    store<U64>(value5, 16, load<U64>(frame, 40));
    store<U64>(value5, 8, load<U64>(frame, 32));
    store<U8>(value5, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2544
void mathusers2544(U64 input) {
    U64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, wide0;
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    F64 value10 = 0, decimal0;
    F64 magnitude;
    F64 magnitude2;
    value1 = load<U64>(5650808u, 0);
    if (value1 == input) goto done2;
    if (S64(input) > S64(value1)) {
        store<U64>(5650808u, 0, input);
        input = load<U64>(5662392u, 0) + (input - value1);
        store<U64>(5662392u, 0, input);
        value5 = load<U32>(5662388u, 0);
        word0 = value5;
        if (word0 > 199u) goto done2;
        do {
            value1 = 15ull;
            if (value5 >= 2u) {
                value2 = 1ull;
                value6 = 0u;
                decimal0 = (powerof(1.05, (F64(((value5 << 1) - 1u))))) * (F64(((value5 * 82u) + 21u)));
                value10 = values379(decimal0);
                magnitude = __builtin_fabs(value10);
                if (magnitude < 9.223372036854776e+18) {
                    wide0 = __builtin_wasm_trunc_s_i64_f64(value10);
                    goto done7;
                }
                wide0 = 9223372036854775808ull;
            done7:;
                value1 = wide0;
                if (!U32(!wide0)) {
                    value7 = 0u;
                    value8 = 0u;
                    do {
                        value6 = value8;
                        value9 = value7;
                        value2 = value2 * 10ull;
                        value3 = value1 + 9ull;
                        wide0 = value1;
                        value1 = sdiv<S64>(value1, 10ull);
                        value4 = wide0 + (value1 * 18446744073709551606ull);
                        value8 = U32(value4);
                        value7 = value6;
                    } while (value3 > 18ull);
                    wide0 = value4 & 255ull;
                    goto done6;
                }
                value9 = 0u;
                wide0 = 0ull;
            done6:;
                value1 = wide0;
                wide0 = udiv(value2, 100ull) * U64(U64(U64(U32(value6 + U32((value9 & 255u) > 4u)))) & 255ull);
                value1 = wide0 + (udiv(value2, 10ull) * value1);
            }
            if (S64(input) < S64(value1)) goto done2;
            ++value5;
            store<U32>(5662388u, 0, value5);
            input = input - value1;
            store<U64>(5662392u, 0, input);
        } while (value5 != 200u);
        goto done2;
    }
    store<U64>(5662392u, 0, input);
    store<U32>(5662388u, 0, 1u);
    store<U64>(5650808u, 0, input);
    value5 = 1u;
    do {
        value1 = 15ull;
        if (value5 >= 2u) {
            value2 = 1ull;
            value6 = 0u;
            decimal0 = (powerof(1.05, (F64(((value5 << 1) - 1u))))) * (F64(((value5 * 82u) + 21u)));
            value10 = values379(decimal0);
            magnitude2 = __builtin_fabs(value10);
            if (magnitude2 < 9.223372036854776e+18) {
                wide0 = __builtin_wasm_trunc_s_i64_f64(value10);
                goto done14;
            }
            wide0 = 9223372036854775808ull;
        done14:;
            value1 = wide0;
            if (!U32(!wide0)) {
                value7 = 0u;
                value8 = 0u;
                do {
                    value6 = value8;
                    value9 = value7;
                    value2 = value2 * 10ull;
                    value3 = value1 + 9ull;
                    wide0 = value1;
                    value1 = sdiv<S64>(value1, 10ull);
                    value4 = wide0 + (value1 * 18446744073709551606ull);
                    value8 = U32(value4);
                    value7 = value6;
                } while (value3 > 18ull);
                wide0 = value4 & 255ull;
                goto done13;
            }
            value9 = 0u;
            wide0 = 0ull;
        done13:;
            value1 = wide0;
            wide0 = udiv(value2, 100ull) * U64(U64(U64(U32(value6 + U32((value9 & 255u) > 4u)))) & 255ull);
            value1 = wide0 + (udiv(value2, 10ull) * value1);
        }
        if (S64(input) < S64(value1)) goto done2;
        ++value5;
        store<U32>(5662388u, 0, value5);
        input = input - value1;
        store<U64>(5662392u, 0, input);
    } while (value5 != 200u);
done2:;
}

// 原函式 2553
void mathusers2553() {
    F64 value0 = 0, value1 = 0, value2 = 0, value3 = 0, decimal0, decimal1;
    F64 decimal2;
    F64 magnitude;
    F64 minimum;
    U64 value4 = 0, value5 = 0, wide1, wide2;
    U32 word0;
    U32 worldactive2;
    U32 worldbase2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    if (!load<U8>(worldbase2, 12)) goto done2;
    word0 = load<U32>(worldbase2, 1396);
    value1 = load<F64>(word0, 536);
    value0 = clockms();
    if (load<U8>(6257296u, 0)) {
        value2 = load<F64>(6257288u, 0);
        store<F64>(6257288u, 0, value0);
        decimal0 = (F64((F32((value0 - value2))))) * -0.013388613078852581;
        goto done5;
    }
    store<U8>(6257296u, 0, 1u);
    store<F64>(6257288u, 0, value0);
    decimal0 = (-__builtin_inf());
done5:;
    value2 = decimal0;
    value4 = load<U64>(5650808u, 0);
    decimal0 = 0.0;
    if (load<U8>(5662336u, 0)) {
        value5 = load<U64>(5662328u, 0);
        wide1 = value4;
        decimal2 = (value1 - load<F64>(5662320u, 0)) / -43200.0;
        value0 = recordwriters1081(decimal2) * F64(S64(value5));
        magnitude = __builtin_fabs(value0);
        if (magnitude < 9.223372036854776e+18) {
            wide2 = __builtin_wasm_trunc_s_i64_f64(value0);
            goto done9;
        }
        wide2 = 9223372036854775808ull;
    done9:;
        value5 = wide2;
        wide1 = wide1 - wide2;
        goto done8;
    }
    wide1 = value4;
done8:;
    value0 = F64(S64(wide1)) * 0.05;
    decimal1 = __builtin_fabs(value0);
    if (decimal1 < 9.223372036854776e+18) {
        wide1 = __builtin_wasm_trunc_s_i64_f64(value0);
        goto done7;
    }
    wide1 = 9223372036854775808ull;
done7:;
    value4 = wide1;
    value4 = U32(S64(value4) > S64(1ull)) ? wide1 : 1ull;
    value5 = value4 - value5;
    value0 = (F64(S64(U64(U32(S64(value5) > S64(0ull)) ? value5 : 0ull)))) / F64(S64(value4));
    decimal1 = __builtin_wasm_min_f64(value0, 1.0);
    value3 = U32(value0 < 0.0) ? decimal0 : decimal1;
    value0 = load<F64>(6257304u, 0);
    value1 = expmone(value2);
    minimum = __builtin_wasm_min_f64((-value1), 1.0);
    value2 = U32(value1 > 0.0) ? 0.0 : minimum;
    value1 = ((value3 - value0) * value2) + value0;
    if (!U32(value2 > 0.0)) goto done12;
    if (value0 != value1) goto done12;
    value1 = nextfloat(value0, value3);
done12:;
    store<F64>(6257304u, 0, value1);
done2:;
}

// 原函式 2589
void mathusers2589(U32 arg1, U32 arg2, F32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    F32 value9 = 0;
    F64 value10 = 0;
    frame = clientmem::pushframe(16);
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value5 = arg1 + 300u;
    store<U32>(value5, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    value10 = F64(arg2);
    value9 = F32((0.0 / value10));
    store<F32>(frame, 4, (sinef(value9) * arg3));
    store<F32>(frame, 0, (cosinef(value9) * arg3));
    store<U32>(arg1, 400, 0u);
    value7 = arg1 + 256u;
    browserhooks395(value7, frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(value5, (frame + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done4;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done4;
        indirect371((value4 + 4u));
        freeblock(value4);
    done4:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value6 = 1u;
    do {
        value9 = F32(((F64(value6) * 6.283185307179586) / value10));
        store<F32>(frame, 4, (sinef(value9) * arg3));
        store<F32>(frame, 0, (cosinef(value9) * arg3));
        recordwriters387(arg1);
        browserhooks395(value7, frame);
        store<U8>(frame, 15, 1u);
        browserhooks380(value5, (frame + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value4 = load<U32>(arg1, 408);
            if (!value4) goto done9;
            value8 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value8 - 1u));
            if (value8 != 1u) goto done9;
            indirect371((value4 + 4u));
            freeblock(value4);
        done9:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value4 = load<U32>(arg1, 420);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != arg2);
    arg2 = load<U32>(arg1, 304);
    if (!arg2) goto done12;
    word0 = (arg2 + load<U32>(value5, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done12;
    recordwriters387(arg1);
    store<U8>(frame, 0, 5u);
    browserhooks380(value5, frame);
done12:;
    if (load<U8>(arg1, 416)) {
        arg2 = load<U32>(arg1, 408);
        if (!arg2) goto done14;
        value5 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value5 - 1u));
        if (value5 != 1u) goto done14;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done14:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        arg2 = load<U32>(arg1, 420);
        if (arg2 != 4294967295u) {
            releasepathid(arg2);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2594
void mathusers2594(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 frame = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, word0, word1;
    F64 value22 = 0, value23 = 0, decimal1;
    frame = clientmem::pushframe(96);
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 16));
    store<U64>(frame, 56, load<U64>(arg2, 8));
    store<U64>(frame, 48, load<U64>(arg2, 0));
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
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value6 * 0.0f) + (value8 * 0.0f))));
    value22 = F64(value3);
    value23 = trigsine(value22);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value22));
    value4 = F32(value23);
    store<F32>(arg2, 12, (value10 + ((value8 * value3) - (value6 * value4))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value6 * value3) + (value8 * value4))));
    store<F32>(arg2, 0, (value9 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value15 = load<U32>(arg3, 4);
    if (value15) {
        value15 = load<U32>(value15, 28);
        value20 = ((value15 >> 15) ^ value15) & 3u;
    }
    value17 = U32(load<U8>(arg1, 5));
    if (!(U32(load<U8>(6433164u, 0)) & 1u)) {
        indirect410(6431024u, 303407u);
        indirect410(6431452u, 357081u);
        indirect410(6431880u, 317590u);
        indirect410(6432308u, 312475u);
        indirect410(6432736u, 357575u);
        store<U8>(6433164u, 0, 1u);
    }
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value18 = word0;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word0 = 0u;
done8:;
    value16 = word0;
    value3 = (value3 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done10;
    }
    word0 = 0u;
done10:;
    value19 = word0;
    if (!(U32(load<U8>(6433596u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6433544u, 0, 6433480u);
        store<U32>(6433468u, 0, 6433436u);
        store<U32>(6433424u, 0, 6433168u);
        store<U32>(6433568u, 0, 4294967295u);
        store<U64>(6433548u, 0, 137438953472ull);
        store<U64>(6433472u, 0, 274877906944ull);
        store<U64>(6433428u, 0, 274877906944ull);
        store<U64>(6433560u, 0, 4ull);
        store<U8>(6433574u, 0, 0u);
        store<U16>(6433572u, 0, 0u);
        store<U16>(6433556u, 0, 0u);
        store<U8>(6433592u, 0, 0u);
        store<U8>(6433588u, 0, 0u);
        store<U8>(6433584u, 0, 0u);
        store<U8>(6433576u, 0, 0u);
        store<U64>(arg1, 8, 4710765211322155008ull);
        store<U64>(arg1, 0, 13934137250324414464ull);
        word0 = recordwriters519(6433168u, arg1, 0u, 0u);
        if (load<U8>(6433584u, 0)) {
            value15 = load<U32>(6433576u, 0);
            if (!value15) goto done14;
            value21 = load<U32>(value15, 0);
            store<U32>(value15, 0, (value21 - 1u));
            if (value21 != 1u) goto done14;
            indirect371((value15 + 4u));
            freeblock(value15);
        done14:;
            store<U8>(6433584u, 0, 0u);
        }
        if (load<U8>(6433592u, 0)) {
            value15 = load<U32>(6433588u, 0);
            if (value15 != 4294967295u) {
                releasepathid(value15);
                store<U32>(6433588u, 0, 4294967295u);
            }
            store<U8>(6433592u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6433596u, 0, 1u);
    }
    if (!(U32(load<U8>(6434028u, 0)) & 1u)) {
        browserhooks403(6433600u, 6433168u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6434028u, 0, 1u);
    }
    store<U8>(frame, 14, value18);
    store<U8>(frame, 41, value16);
    store<U8>(frame, 40, value19);
    store<U8>(frame, 42, value18);
    store<U16>(frame, 12, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6433168u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6433556u, 0)));
    }
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value18) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done19;
    }
    word1 = 0u;
done19:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done21;
    }
    word1 = 0u;
done21:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value22 = (__builtin_sqrt((F64(value19) / 255.0))) * 0.8999999985098839;
    value22 = values379(((value22 * value22) * 255.0));
    if (U32(value22 < 4294967296.0) & U32(value22 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value22);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6433600u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6433988u, 0)));
    }
    value15 = U32(value17 < 8u) ? value17 : 8u;
    arg1 = U32(U32(value15 > 7u) ? 4u : value20);
    value18 = U32(load<U8>(arg3, 8));
    value17 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = value4 * 0.0f;
    value3 = (value5 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done26;
    }
    word1 = 0u;
done26:;
    value16 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value3 = (value5 + (F32((F64(value17) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done28;
    }
    word1 = 0u;
done28:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value4 * (F32(((F64(U32(U32((arg1 & 6u) == 2u) ? 255u : 0u))) / 255.0)))) + (F32((F64(value18) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done30;
    }
    word1 = 0u;
done30:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value16);
    store<U16>(frame, 4, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 4u));
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 8);
    value6 = value7 * 0.0f;
    value8 = value3 + (value5 + value6);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.025390625f) + value6);
    value4 = value10 + (value5 + (value7 * 0.025390625f));
    store<F32>(arg2, 0, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg2, 8, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 16, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value6 = value7 * 0.0f;
    value8 = value3 + (value5 + value6);
    value9 = value8 * 0.0f;
    value10 = value3 * 0.0f;
    value3 = value10 + ((value4 * 0.025390625f) + value6);
    value4 = value10 + (value5 + (value7 * 0.025390625f));
    store<F32>(arg2, 4, (value9 + (value3 + (value4 * 0.0f))));
    store<F32>(arg2, 12, (value9 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 20, (value8 + ((value3 * -256.0f) + (value4 * -256.0f))));
    arg1 = (arg1 * 428u) + 6431024u;
    value18 = owners382(arg1);
    if (load<U32>(value18, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value18, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 388)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    if (!(U32(load<U8>(6434460u, 0)) & 1u)) {
        indirect410(6434032u, 409688u);
        store<U8>(6434460u, 0, 1u);
    }
    value18 = 6434032u;
    if (value15 < 8u) goto done34;
    value18 = 6434464u;
    if ((U32(load<U8>(6434892u, 0)) & 1u)) goto done34;
    arg1 = clientmem::pushframe(448);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value15 = arg1 + 300u;
    store<U32>(value15, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U16>(arg1, 404, 0u);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U32>(arg1, 400, 0u);
    store<U32>(arg1, 256, arg1);
    store<U64>(arg1, 432, 13999439444735863756ull);
    value17 = arg1 + 256u;
    browserhooks395(value17, (arg1 + 432u));
    store<U8>(arg1, 447, 0u);
    browserhooks380(value15, (arg1 + 447u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value16 = load<U32>(arg1, 408);
        if (!value16) goto done37;
        value19 = load<U32>(value16, 0);
        store<U32>(value16, 0, (value19 - 1u));
        if (value19 != 1u) goto done37;
        indirect371((value16 + 4u));
        freeblock(value16);
    done37:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value16 = load<U32>(arg1, 420);
        if (value16 != 4294967295u) {
            releasepathid(value16);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg1, 432, 4765316020458691894ull);
    recordwriters387(arg1);
    browserhooks395(value17, (arg1 + 432u));
    store<U8>(arg1, 447, 1u);
    browserhooks380(value15, (arg1 + 447u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value16 = load<U32>(arg1, 408);
        if (!value16) goto done41;
        value19 = load<U32>(value16, 0);
        store<U32>(value16, 0, (value19 - 1u));
        if (value19 != 1u) goto done41;
        indirect371((value16 + 4u));
        freeblock(value16);
    done41:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value16 = load<U32>(arg1, 420);
        if (value16 != 4294967295u) {
            releasepathid(value16);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg1, 432, 13940671291464758808ull);
    recordwriters387(arg1);
    browserhooks395(value17, (arg1 + 432u));
    store<U8>(arg1, 447, 1u);
    browserhooks380(value15, (arg1 + 447u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value16 = load<U32>(arg1, 408);
        if (!value16) goto done45;
        value19 = load<U32>(value16, 0);
        store<U32>(value16, 0, (value19 - 1u));
        if (value19 != 1u) goto done45;
        indirect371((value16 + 4u));
        freeblock(value16);
    done45:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value16 = load<U32>(arg1, 420);
        if (value16 != 4294967295u) {
            releasepathid(value16);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg1, 432, 13940671297907209752ull);
    recordwriters387(arg1);
    browserhooks395(value17, (arg1 + 432u));
    store<U8>(arg1, 447, 1u);
    browserhooks380(value15, (arg1 + 447u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value16 = load<U32>(arg1, 408);
        if (!value16) goto done49;
        value19 = load<U32>(value16, 0);
        store<U32>(value16, 0, (value19 - 1u));
        if (value19 != 1u) goto done49;
        indirect371((value16 + 4u));
        freeblock(value16);
    done49:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value16 = load<U32>(arg1, 420);
        if (value16 != 4294967295u) {
            releasepathid(value16);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg1, 432, 4765316022606175540ull);
    recordwriters387(arg1);
    browserhooks395(value17, (arg1 + 432u));
    store<U8>(arg1, 447, 1u);
    browserhooks380(value15, (arg1 + 447u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value17 = load<U32>(arg1, 408);
        if (!value17) goto done53;
        value16 = load<U32>(value17, 0);
        store<U32>(value17, 0, (value16 - 1u));
        if (value16 != 1u) goto done53;
        indirect371((value17 + 4u));
        freeblock(value17);
    done53:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value17 = load<U32>(arg1, 420);
        if (value17 != 4294967295u) {
            releasepathid(value17);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value17 = load<U32>(arg1, 304);
    if (!value17) goto done56;
    word0 = (value17 + load<U32>(arg1, 300)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done56;
    recordwriters387(arg1);
    store<U8>(arg1, 432, 5u);
    browserhooks380(value15, (arg1 + 432u));
done56:;
    if (load<U8>(arg1, 416)) {
        value15 = load<U32>(arg1, 408);
        if (!value15) goto done58;
        value17 = load<U32>(value15, 0);
        store<U32>(value15, 0, (value17 - 1u));
        if (value17 != 1u) goto done58;
        indirect371((value15 + 4u));
        freeblock(value15);
    done58:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value15 = load<U32>(arg1, 420);
        if (value15 != 4294967295u) {
            releasepathid(value15);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    owners629(6434464u, arg1);
    if (!load<U8>(arg1, 424)) goto done61;
    value15 = load<U32>(arg1, 420);
    if (value15 == 4294967295u) goto done61;
    releasepathid(value15);
    store<U32>(arg1, 420, 4294967295u);
done61:;
    if (!load<U8>(arg1, 416)) goto done62;
    value15 = load<U32>(arg1, 408);
    if (!value15) goto done62;
    value17 = load<U32>(value15, 0);
    store<U32>(value15, 0, (value17 - 1u));
    if (value17 != 1u) goto done62;
    indirect371((value15 + 4u));
    freeblock(value15);
done62:;
    if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done63;
    value15 = load<U32>(arg1, 376);
    if (!value15) goto done63;
    freeblock(value15);
done63:;
    if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done64;
    value15 = load<U32>(arg1, 300);
    if (!value15) goto done64;
    freeblock(value15);
done64:;
    if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done65;
    value15 = load<U32>(arg1, 256);
    if (!value15) goto done65;
    freeblock(value15);
done65:;
    clientmem::popframe(arg1, 448);
    store<U8>(6434892u, 0, 1u);
done34:;
    arg1 = U32(load<U8>(arg3, 8));
    value15 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.0f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done66;
    }
    word1 = 0u;
done66:;
    arg3 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value4 = (value3 + (F32((F64(value15) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done68;
    }
    word1 = 0u;
done68:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done70;
    }
    word1 = 0u;
done70:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 0, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, frame);
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value5 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 8);
    value7 = value5 + ((value3 * -6.0f) + (value4 * -10.0f));
    value6 = value7 * 0.0f;
    value5 = value5 * 0.0f;
    value8 = value5 + (value3 + (value4 * 0.0f));
    value3 = value5 + ((value3 * 0.0f) + value4);
    value4 = value3 * 0.0f;
    store<F32>(arg2, 0, (value6 + ((value8 * 0.05000000074505806f) + value4)));
    value5 = value8 * 0.0f;
    store<F32>(arg2, 8, (value6 + (value5 + (value3 * 0.05000000074505806f))));
    store<F32>(arg2, 16, (value7 + (value5 + value4)));
    value5 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value4 = load<F32>(arg2, 12);
    value7 = value5 + ((value3 * -6.0f) + (value4 * -10.0f));
    value6 = value7 * 0.0f;
    value5 = value5 * 0.0f;
    value8 = value5 + (value3 + (value4 * 0.0f));
    value3 = value5 + ((value3 * 0.0f) + value4);
    value4 = value3 * 0.0f;
    store<F32>(arg2, 4, (value6 + ((value8 * 0.05000000074505806f) + value4)));
    value5 = value8 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value5 + (value3 * 0.05000000074505806f))));
    store<F32>(arg2, 20, (value7 + (value5 + value4)));
    arg1 = owners382(value18);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(value18, 388)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    value5 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value4 = load<F32>(arg2, 12);
    value7 = value5 + ((value3 * 6.0f) + (value4 * 10.0f));
    value6 = value5 * 0.0f;
    value5 = value6 + (value3 + (value4 * 0.0f));
    value3 = value6 + ((value3 * 0.0f) + value4);
    value6 = value7 + ((value5 * 0.0f) + (value3 * 0.0f));
    value4 = value7 * 0.0f;
    value7 = value4 + ((value3 * 1.2246469e-16f) - value5);
    value8 = value7 * 0.0f;
    value9 = value4 + ((value5 * (-1.2246469e-16f)) - value3);
    value10 = value9 * 0.0f;
    store<F32>(arg2, 20, (value6 + (value8 + value10)));
    value5 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 8);
    value11 = value5 + ((value3 * 6.0f) + (value4 * 10.0f));
    value12 = value5 * 0.0f;
    value5 = value12 + (value3 + (value4 * 0.0f));
    value3 = value12 + ((value3 * 0.0f) + value4);
    value4 = value11 + ((value5 * 0.0f) + (value3 * 0.0f));
    value11 = value11 * 0.0f;
    value12 = value11 + ((value3 * 1.2246469e-16f) - value5);
    value13 = value12 * 0.0f;
    value3 = value11 + ((value5 * (-1.2246469e-16f)) - value3);
    value5 = value3 * 0.0f;
    store<F32>(arg2, 16, (value4 + (value13 + value5)));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value8 + (value9 * 0.05000000074505806f))));
    value4 = value4 * 0.0f;
    store<F32>(arg2, 8, (value4 + (value13 + (value3 * 0.05000000074505806f))));
    store<F32>(arg2, 4, (value6 + ((value7 * 0.05000000074505806f) + value10)));
    store<F32>(arg2, 0, (value4 + ((value12 * 0.05000000074505806f) + value5)));
    arg1 = owners382(value18);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(value18, 388)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 48));
    store<U64>(arg2, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(arg2, 8, load<U64>(frame, 56));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

// 原函式 2597
void mathusers2597(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 real0, real1, real2;
    F64 value24 = 0, value25 = 0, value26 = 0, value27 = 0, decimal1;
    F64 minimum;
    frame = clientmem::pushframe(1872);
    store<U64>((frame + 1864u), 0u, load<U64>(arg2, 16));
    store<U64>((frame + 1856u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 1848, load<U64>(arg2, 0));
    value4 = load<U8>(arg1, 5);
    value19 = F32(((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * 28.5714286));
    if (load<U8>(arg3, 12)) {
        value12 = load<F32>(arg2, 8);
        value13 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) >= 2u) {
            value14 = load<F32>(arg2, 20);
            value15 = load<F32>(arg2, 12);
            value18 = load<F32>(arg2, 16);
            real0 = load<F32>(arg2, 4);
            goto done4;
        }
        value14 = load<F32>(arg2, 16);
        value18 = value14 + ((value13 * 0.0f) + (value12 * 0.0f));
        value20 = value13 * -0.0998334139585495f;
        value21 = value14 * 0.0f;
        value13 = value21 + ((value13 * 0.9950041770935059f) + (value12 * 0.0998334139585495f));
        value15 = load<F32>(arg2, 20);
        value16 = load<F32>(arg2, 4);
        value17 = load<F32>(arg2, 12);
        value14 = value15 + ((value16 * 0.0f) + (value17 * 0.0f));
        value22 = value15 * 0.0f;
        value15 = value22 + ((value16 * -0.0998334139585495f) + (value17 * 0.9950041770935059f));
        value12 = value21 + (value20 + (value12 * 0.9950041770935059f));
        real0 = value22 + ((value16 * 0.9950041770935059f) + (value17 * 0.0998334139585495f));
    done4:;
        value16 = real0;
        store<U8>(arg2, 48, 1u);
        value17 = value16 * 0.0f;
        value20 = value15 * 0.0f;
        store<F32>(arg2, 20, (value14 + (value17 + value20)));
        value21 = value13 * 0.0f;
        value22 = value12 * 0.0f;
        store<F32>(arg2, 16, (value18 + (value21 + value22)));
        value23 = value14 * 0.0f;
        value14 = 15.0f / value19;
        store<F32>(arg2, 12, (value23 + (value17 + (value14 * value15))));
        value15 = value18 * 0.0f;
        store<F32>(arg2, 8, (value15 + (value21 + (value14 * value12))));
        store<F32>(arg2, 4, (value23 + ((value16 * value14) + value20)));
        store<F32>(arg2, 0, (value15 + ((value13 * value14) + value22)));
        goto done2;
    }
    value12 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value17 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value17 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value13 = load<F32>(arg2, 20);
    value18 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value13 + ((value18 * 0.0f) + (value16 * 0.0f))));
    value24 = F64(value12);
    value25 = trigsine(value24);
    value20 = value13 * 0.0f;
    value12 = F32(trigcosine(value24));
    value13 = F32(value25);
    store<F32>(arg2, 12, (value20 + ((value16 * value12) - (value18 * value13))));
    value17 = value17 * 0.0f;
    store<F32>(arg2, 8, (value17 + ((value15 * value12) - (value14 * value13))));
    store<F32>(arg2, 4, (value20 + ((value18 * value12) + (value16 * value13))));
    store<F32>(arg2, 0, (value17 + ((value14 * value12) + (value15 * value13))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value5 = U32(load<U8>(arg3, 9));
    value4 = U32(load<U8>(arg3, 10));
    value6 = U32(load<U8>(arg3, 11));
    value8 = U32(load<U8>(arg3, 8));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, value19, 0.0f, 6.2831854820251465f, 0u);
    word0 = frame;
    value12 = (1.0f - (F32((F64(value6) / 255.0)))) * 0.529411792755127f;
    value13 = (value12 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done7;
    }
    word1 = 0u;
done7:;
    value4 = word1;
    value24 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value24 = values379(((value24 * value24) * 255.0));
    if (U32(value24 < 4294967296.0) & U32(value24 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value24);
        goto done6;
    }
    word1 = 0u;
done6:;
    value6 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value13 = (value12 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done11;
    }
    word1 = 0u;
done11:;
    value5 = word1;
    value24 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value24 = values379(((value24 * value24) * 255.0));
    if (U32(value24 < 4294967296.0) & U32(value24 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value24);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 1841, word1);
    word0 = frame;
    value12 = (value12 + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done15;
    }
    word1 = 0u;
done15:;
    value8 = word1;
    value24 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value24 = values379(((value24 * value24) * 255.0));
    if (U32(value24 < 4294967296.0) & U32(value24 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value24);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 1840, word1);
    store<U8>(frame, 1842, value6);
    store<U16>(frame, 20, U32(load<U16>(frame, 1840)));
    setfillcolor(arg2, (frame + 20u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    value12 = value19 + -5.0f;
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, value12, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 18, value4);
    store<U8>(frame, 1833, value5);
    store<U8>(frame, 1832, value8);
    store<U8>(frame, 1834, value4);
    store<U16>(frame, 16, U32(load<U16>(frame, 1832)));
    setfillcolor(arg2, (frame + 16u));
    fillpath(load<U32>(arg2, 228));
    if (load<U8>(arg1, 60)) goto done18;
    value4 = 0u;
    value5 = load<U32>(arg3, 4);
    if (value5) {
        value4 = load<U32>(value5, 28);
        value4 = (value4 & 32767u) ^ (value4 >> 15);
    }
    value24 = F64(value12);
    store<U32>((frame + 1824u), 0u, 0u);
    store<U64>((frame + 1816u), 0u, 0ull);
    store<U64>(frame, 1808, 17179869185ull);
    store<U64>(frame, 1800, 0ull);
    store<U32>((frame + 1792u), 0u, 0u);
    store<U64>((frame + 1784u), 0u, 0ull);
    store<U64>(frame, 1776, 17179869185ull);
    store<U64>(frame, 1768, 0ull);
    value4 = urem(value4, 2147483647u);
    value4 = value4 ? value4 : 1u;
    value6 = frame + 784u;
    value8 = frame + 740u;
    value10 = frame + 880u;
repeat20:;
    store<U8>(frame, 878, 0u);
    store<U32>(frame, 848, value6);
    store<U32>(frame, 772, value8);
    store<U16>(frame, 876, 0u);
    store<U16>(frame, 860, 0u);
    store<U64>(frame, 852, 137438953472ull);
    store<U64>(frame, 776, 274877906944ull);
    store<U64>(frame, 732, 274877906944ull);
    store<U8>(frame, 896, 0u);
    store<U8>(frame, 892, 0u);
    store<U8>(frame, 888, 0u);
    store<U8>(frame, 880, 0u);
    store<U64>(frame, 864, 4ull);
    store<U32>(frame, 872, 4294967295u);
    value5 = udiv(value4, 44488u);
    value4 = (value4 + (value5 * 4294922808u)) * 48271u;
    value5 = value5 * 3399u;
    value5 = U32(U32(value4 < value5) ? 2147483647u : 0u) + (value4 - value5);
    value4 = udiv(value5, 44488u);
    value7 = ((value4 * 4294922808u) + value5) * 48271u;
    value4 = value4 * 3399u;
    value7 = U32(U32(value7 < value4) ? 2147483647u : 0u) + (value7 - value4);
    value4 = udiv(value7, 44488u);
    value9 = ((value4 * 4294922808u) + value7) * 48271u;
    value4 = value4 * 3399u;
    value4 = U32(U32(value9 < value4) ? 2147483647u : 0u) + (value9 - value4);
    value12 = (((F32((value4 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f;
    value13 = sinef(value12);
    value12 = cosinef(value12);
    value9 = frame + 472u;
    store<U32>(frame, 728, value9);
    real1 = value12;
    real2 = ((F32((value7 - 1u))) * 4.656613e-10f) + 0.0f;
    value12 = __builtin_sqrtf(real2) * value19;
    value25 = F64((real1 * value12));
    value27 = F64((value12 * value13));
    value26 = F64((((F32((value5 - 1u))) * 4.656613e-10f) + 0.0f));
    minimum = __builtin_wasm_min_f64((value26 * value26), 1.0);
    value12 = value19 * (F32((((1.0 - minimum) * 0.05000000074505806) + (minimum * 0.4000000059604645))));
    owners677(value9, value25, value27, F64(value12), 0.0, 6.283185307179586);
    if (!load<U8>(frame, 888)) {
        owners471((frame + 1336u), (frame + 472u), 0u);
        if (!load<U8>(frame, 888)) goto done22;
        value5 = load<U32>(frame, 880);
        if (!value5) goto done22;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done22;
        indirect371((value5 + 4u));
        freeblock(value5);
    done22:;
        store<U32>(frame, 880, load<U32>(frame, 1336));
        store<U8>(frame, 888, 1u);
        store<U16>(frame, 884, U32(load<U16>(frame, 1340)));
    }
    owners860((frame + 1800u), value10, 2u);
    if (!load<U8>(frame, 896)) goto done23;
    value5 = load<U32>(frame, 892);
    if (value5 == 4294967295u) goto done23;
    releasepathid(value5);
    store<U32>(frame, 892, 4294967295u);
done23:;
    if (!load<U8>(frame, 888)) goto done24;
    value5 = load<U32>(frame, 880);
    if (!value5) goto done24;
    value7 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value7 - 1u));
    if (value7 != 1u) goto done24;
    indirect371((value5 + 4u));
    freeblock(value5);
done24:;
    if (!(U32(load<U8>(frame, 856)) & 1u)) goto done25;
    value5 = load<U32>(frame, 848);
    if (!value5) goto done25;
    freeblock(value5);
done25:;
    if (!(U32(load<U8>(frame, 780)) & 1u)) goto done26;
    value5 = load<U32>(frame, 772);
    if (!value5) goto done26;
    freeblock(value5);
done26:;
    if (!(U32(load<U8>(frame, 736)) & 1u)) goto done27;
    value5 = load<U32>(frame, 728);
    if (!value5) goto done27;
    freeblock(value5);
done27:;
    store<U8>(frame, 878, 0u);
    store<U32>(frame, 848, value6);
    store<U32>(frame, 772, value8);
    store<U16>(frame, 876, 0u);
    store<U32>(frame, 872, 4294967295u);
    store<U16>(frame, 860, 0u);
    store<U64>(frame, 852, 137438953472ull);
    store<U64>(frame, 776, 274877906944ull);
    store<U64>(frame, 732, 274877906944ull);
    store<U8>(frame, 896, 0u);
    store<U8>(frame, 892, 0u);
    store<U8>(frame, 888, 0u);
    store<U8>(frame, 880, 0u);
    store<U64>(frame, 864, 4ull);
    value5 = frame + 472u;
    store<U32>(frame, 728, value5);
    owners677(value5, value25, value27, (F64((value12 + 3.0f))), 0.0, 6.283185307179586);
    if (!load<U8>(frame, 888)) {
        owners471((frame + 1336u), (frame + 472u), 0u);
        if (!load<U8>(frame, 888)) goto done29;
        value5 = load<U32>(frame, 880);
        if (!value5) goto done29;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done29;
        indirect371((value5 + 4u));
        freeblock(value5);
    done29:;
        store<U32>(frame, 880, load<U32>(frame, 1336));
        store<U8>(frame, 888, 1u);
        store<U16>(frame, 884, U32(load<U16>(frame, 1340)));
    }
    owners860((frame + 1768u), value10, 2u);
    if (!load<U8>(frame, 896)) goto done30;
    value5 = load<U32>(frame, 892);
    if (value5 == 4294967295u) goto done30;
    releasepathid(value5);
    store<U32>(frame, 892, 4294967295u);
done30:;
    if (!load<U8>(frame, 888)) goto done31;
    value5 = load<U32>(frame, 880);
    if (!value5) goto done31;
    value7 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value7 - 1u));
    if (value7 != 1u) goto done31;
    indirect371((value5 + 4u));
    freeblock(value5);
done31:;
    if (!(U32(load<U8>(frame, 856)) & 1u)) goto done32;
    value5 = load<U32>(frame, 848);
    if (!value5) goto done32;
    freeblock(value5);
done32:;
    if (!(U32(load<U8>(frame, 780)) & 1u)) goto done33;
    value5 = load<U32>(frame, 772);
    if (!value5) goto done33;
    freeblock(value5);
done33:;
    if (!(U32(load<U8>(frame, 736)) & 1u)) goto done34;
    value5 = load<U32>(frame, 728);
    if (!value5) goto done34;
    freeblock(value5);
done34:;
    ++value11;
    word0 = value11;
    if (word0 != 10u) goto repeat20;
    store<U8>((frame + 1742u), 0u, 0u);
    store<U32>((frame + 1712u), 0u, (frame + 1648u));
    store<U32>((frame + 1636u), 0u, (frame + 1604u));
    store<U64>((frame + 1716u), 0u, 137438953472ull);
    store<U64>((frame + 1640u), 0u, 274877906944ull);
    store<U8>((frame + 1760u), 0u, 0u);
    value4 = frame + 1752u;
    store<U8>(value4, 0, 0u);
    store<U16>(frame, 1740, 0u);
    store<U32>(frame, 1736, 4294967295u);
    store<U16>(frame, 1724, 0u);
    store<U64>(frame, 1596, 274877906944ull);
    store<U8>(frame, 1756, 0u);
    store<U8>(frame, 1744, 0u);
    store<U64>(frame, 1728, 4ull);
    value5 = frame + 1336u;
    store<U32>(frame, 1592, value5);
    owners677(value5, 0.0, 0.0, value24, 0.0, 6.283185307179586);
    if (!load<U8>(value4, 0)) {
        owners471((frame + 472u), (frame + 1336u), 0u);
        if (!load<U8>(frame, 1752)) goto done36;
        value4 = load<U32>(frame, 1744);
        if (!value4) goto done36;
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value5 - 1u));
        if (value5 != 1u) goto done36;
        indirect371((value4 + 4u));
        freeblock(value4);
    done36:;
        store<U16>((frame + 1748u), 0u, U32(load<U16>(frame, 476)));
        store<U32>(frame, 1744, load<U32>(frame, 472));
        store<U8>(frame, 1752, 1u);
    }
    value5 = frame + 1744u;
    owners860((frame + 1800u), value5, 1u);
    if (!load<U8>(frame, 1752)) {
        owners471((frame + 472u), (frame + 1336u), 0u);
        if (!load<U8>(frame, 1752)) goto done38;
        value4 = load<U32>(frame, 1744);
        if (!value4) goto done38;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done38;
        indirect371((value4 + 4u));
        freeblock(value4);
    done38:;
        store<U16>((frame + 1748u), 0u, U32(load<U16>(frame, 476)));
        store<U32>(frame, 1744, load<U32>(frame, 472));
        store<U8>(frame, 1752, 1u);
    }
    owners860((frame + 1768u), value5, 1u);
    value4 = frame + 472u;
    indirect1297(value4, (frame + 1800u));
    store<U8>(frame, 446, 0u);
    store<U32>(frame, 416, (frame + 352u));
    store<U32>(frame, 340, (frame + 308u));
    store<U64>(frame, 420, 137438953472ull);
    store<U64>(frame, 344, 274877906944ull);
    store<U8>(frame, 464, 0u);
    store<U8>(frame, 456, 0u);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 440, 4294967295u);
    store<U16>(frame, 428, 0u);
    store<U64>(frame, 300, 274877906944ull);
    store<U8>(frame, 460, 0u);
    store<U8>(frame, 448, 0u);
    store<U64>(frame, 432, 4ull);
    value5 = frame + 40u;
    store<U32>(frame, 296, value5);
    value6 = frame + 904u;
    recordwriters1634(value6, value4, value5);
    word0 = owners516((arg1 + 64u), value6);
    if (!U32(load<U8>((frame + 1328u), 0u))) goto done39;
    value4 = load<U32>(frame, 1324);
    if (value4 == 4294967295u) goto done39;
    releasepathid(value4);
    store<U32>(frame, 1324, 4294967295u);
done39:;
    if (!U32(load<U8>((frame + 1320u), 0u))) goto done40;
    value4 = load<U32>(frame, 1312);
    if (!value4) goto done40;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done40;
    indirect371((value4 + 4u));
    freeblock(value4);
done40:;
    if (!(U32(load<U8>((frame + 1288u), 0u)) & 1u)) goto done41;
    value4 = load<U32>((frame + 1280u), 0u);
    if (!value4) goto done41;
    freeblock(value4);
done41:;
    if (!(U32(load<U8>((frame + 1212u), 0u)) & 1u)) goto done42;
    value4 = load<U32>((frame + 1204u), 0u);
    if (!value4) goto done42;
    freeblock(value4);
done42:;
    if (!(U32(load<U8>(frame, 1168)) & 1u)) goto done43;
    value4 = load<U32>(frame, 1160);
    if (!value4) goto done43;
    freeblock(value4);
done43:;
    if (!load<U8>(frame, 464)) goto done44;
    value4 = load<U32>(frame, 460);
    if (value4 == 4294967295u) goto done44;
    releasepathid(value4);
    store<U32>(frame, 460, 4294967295u);
done44:;
    if (!load<U8>(frame, 456)) goto done45;
    value4 = load<U32>(frame, 448);
    if (!value4) goto done45;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done45;
    indirect371((value4 + 4u));
    freeblock(value4);
done45:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done46;
    value4 = load<U32>(frame, 416);
    if (!value4) goto done46;
    freeblock(value4);
done46:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done47;
    value4 = load<U32>(frame, 340);
    if (!value4) goto done47;
    freeblock(value4);
done47:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done48;
    value4 = load<U32>(frame, 296);
    if (!value4) goto done48;
    freeblock(value4);
done48:;
    if (!load<U8>(frame, 900)) goto done49;
    if (!load<U8>(frame, 896)) goto done50;
    value4 = load<U32>(frame, 892);
    if (value4 == 4294967295u) goto done50;
    releasepathid(value4);
    store<U32>(frame, 892, 4294967295u);
done50:;
    if (!load<U8>(frame, 888)) goto done51;
    value4 = load<U32>(frame, 880);
    if (!value4) goto done51;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done51;
    indirect371((value4 + 4u));
    freeblock(value4);
done51:;
    if (!(U32(load<U8>(frame, 856)) & 1u)) goto done52;
    value4 = load<U32>(frame, 848);
    if (!value4) goto done52;
    freeblock(value4);
done52:;
    if (!(U32(load<U8>(frame, 780)) & 1u)) goto done53;
    value4 = load<U32>(frame, 772);
    if (!value4) goto done53;
    freeblock(value4);
done53:;
    if (!(U32(load<U8>(frame, 736)) & 1u)) goto done49;
    value4 = load<U32>(frame, 728);
    if (!value4) goto done49;
    freeblock(value4);
done49:;
    value4 = frame + 472u;
    indirect1297(value4, (frame + 1768u));
    store<U8>(frame, 446, 0u);
    store<U32>(frame, 416, (frame + 352u));
    store<U32>(frame, 340, (frame + 308u));
    store<U64>(frame, 420, 137438953472ull);
    store<U64>(frame, 344, 274877906944ull);
    store<U8>(frame, 464, 0u);
    store<U8>(frame, 456, 0u);
    store<U16>(frame, 444, 0u);
    store<U32>(frame, 440, 4294967295u);
    store<U16>(frame, 428, 0u);
    store<U64>(frame, 300, 274877906944ull);
    store<U8>(frame, 460, 0u);
    store<U8>(frame, 448, 0u);
    store<U64>(frame, 432, 4ull);
    value5 = frame + 40u;
    store<U32>(frame, 296, value5);
    value6 = frame + 904u;
    recordwriters1634(value6, value4, value5);
    word0 = owners516((arg1 + 492u), value6);
    if (!U32(load<U8>((frame + 1328u), 0u))) goto done54;
    value4 = load<U32>(frame, 1324);
    if (value4 == 4294967295u) goto done54;
    releasepathid(value4);
    store<U32>(frame, 1324, 4294967295u);
done54:;
    if (!U32(load<U8>((frame + 1320u), 0u))) goto done55;
    value4 = load<U32>(frame, 1312);
    if (!value4) goto done55;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done55;
    indirect371((value4 + 4u));
    freeblock(value4);
done55:;
    if (!(U32(load<U8>((frame + 1288u), 0u)) & 1u)) goto done56;
    value4 = load<U32>((frame + 1280u), 0u);
    if (!value4) goto done56;
    freeblock(value4);
done56:;
    if (!(U32(load<U8>((frame + 1212u), 0u)) & 1u)) goto done57;
    value4 = load<U32>((frame + 1204u), 0u);
    if (!value4) goto done57;
    freeblock(value4);
done57:;
    if (!(U32(load<U8>(frame, 1168)) & 1u)) goto done58;
    value4 = load<U32>(frame, 1160);
    if (!value4) goto done58;
    freeblock(value4);
done58:;
    if (!load<U8>(frame, 464)) goto done59;
    value4 = load<U32>(frame, 460);
    if (value4 == 4294967295u) goto done59;
    releasepathid(value4);
    store<U32>(frame, 460, 4294967295u);
done59:;
    if (!load<U8>(frame, 456)) goto done60;
    value4 = load<U32>(frame, 448);
    if (!value4) goto done60;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done60;
    indirect371((value4 + 4u));
    freeblock(value4);
done60:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done61;
    value4 = load<U32>(frame, 416);
    if (!value4) goto done61;
    freeblock(value4);
done61:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done62;
    value4 = load<U32>(frame, 340);
    if (!value4) goto done62;
    freeblock(value4);
done62:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done63;
    value4 = load<U32>(frame, 296);
    if (!value4) goto done63;
    freeblock(value4);
done63:;
    if (!load<U8>(frame, 900)) goto done64;
    if (!load<U8>(frame, 896)) goto done65;
    value4 = load<U32>(frame, 892);
    if (value4 == 4294967295u) goto done65;
    releasepathid(value4);
    store<U32>(frame, 892, 4294967295u);
done65:;
    if (!load<U8>(frame, 888)) goto done66;
    value4 = load<U32>(frame, 880);
    if (!value4) goto done66;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done66;
    indirect371((value4 + 4u));
    freeblock(value4);
done66:;
    if (!(U32(load<U8>(frame, 856)) & 1u)) goto done67;
    value4 = load<U32>(frame, 848);
    if (!value4) goto done67;
    freeblock(value4);
done67:;
    if (!(U32(load<U8>(frame, 780)) & 1u)) goto done68;
    value4 = load<U32>(frame, 772);
    if (!value4) goto done68;
    freeblock(value4);
done68:;
    if (!(U32(load<U8>(frame, 736)) & 1u)) goto done64;
    value4 = load<U32>(frame, 728);
    if (!value4) goto done64;
    freeblock(value4);
done64:;
    if (!load<U8>(frame, 1760)) goto done69;
    value4 = load<U32>(frame, 1756);
    if (value4 == 4294967295u) goto done69;
    releasepathid(value4);
    store<U32>(frame, 1756, 4294967295u);
done69:;
    if (!load<U8>(frame, 1752)) goto done70;
    value4 = load<U32>(frame, 1744);
    if (!value4) goto done70;
    value5 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value5 - 1u));
    if (value5 != 1u) goto done70;
    indirect371((value4 + 4u));
    freeblock(value4);
done70:;
    if (!(U32(load<U8>(frame, 1720)) & 1u)) goto done71;
    value4 = load<U32>(frame, 1712);
    if (!value4) goto done71;
    freeblock(value4);
done71:;
    if (!(U32(load<U8>(frame, 1644)) & 1u)) goto done72;
    value4 = load<U32>(frame, 1636);
    if (!value4) goto done72;
    freeblock(value4);
done72:;
    if (!(U32(load<U8>(frame, 1600)) & 1u)) goto done73;
    value4 = load<U32>(frame, 1592);
    if (!value4) goto done73;
    freeblock(value4);
done73:;
    value4 = load<U32>(frame, 1784);
    if (value4) {
        freeblock(value4);
    }
    value5 = load<U32>(frame, 1772);
    if (value5) {
        value4 = load<U32>(frame, 1768);
        value6 = value4 + (value5 << 3);
        do {
            value5 = load<U32>(value4, 0);
            if (!value5) goto done77;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done77;
            indirect371((value5 + 4u));
            freeblock(value5);
        done77:;
            value4 = value4 + 8u;
            word0 = value4;
        } while (word0 < value6);
    }
    if (!(U32(load<U8>(frame, 1776)) & 1u)) goto done78;
    value4 = load<U32>(frame, 1768);
    if (!value4) goto done78;
    freeblock(value4);
done78:;
    value4 = load<U32>(frame, 1816);
    if (value4) {
        freeblock(value4);
    }
    value5 = load<U32>(frame, 1804);
    if (value5) {
        value4 = load<U32>(frame, 1800);
        value6 = value4 + (value5 << 3);
        do {
            value5 = load<U32>(value4, 0);
            if (!value5) goto done82;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done82;
            indirect371((value5 + 4u));
            freeblock(value5);
        done82:;
            value4 = value4 + 8u;
            word0 = value4;
        } while (word0 < value6);
    }
    if (!(U32(load<U8>(frame, 1808)) & 1u)) goto done18;
    value4 = load<U32>(frame, 1800);
    if (!value4) goto done18;
    freeblock(value4);
done18:;
    value4 = U32(load<U8>(arg3, 8));
    value5 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value12 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.48627451062202454f;
    value13 = (value12 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done83;
    }
    word1 = 0u;
done83:;
    value6 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value13 = (value12 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done85;
    }
    word1 = 0u;
done85:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value12 = (value12 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done87;
    }
    word1 = 0u;
done87:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, value6);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    value4 = owners382((arg1 + 492u));
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 880)));
    }
    value4 = U32(load<U8>(arg3, 8));
    value5 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value12 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.6000000238418579f;
    value13 = (value12 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done90;
    }
    word1 = 0u;
done90:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value13 = (value12 + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done92;
    }
    word1 = 0u;
done92:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value12 = (value12 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done94;
    }
    word1 = 0u;
done94:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382((arg1 + 64u));
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 452)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 1848));
    store<U64>(arg2, 16, (load<U64>((frame + 1864u), 0u)));
    store<U64>(arg2, 8, (load<U64>((frame + 1856u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 1872);
}

// 原函式 2601
F32 mathusers2601(U32 input) {
    F64 decimal1;
    decimal1 = F64(U32(load<U8>(input, 5)));
    return (F32((powerof(0.7, decimal1) * 4000.0)));
}

// 原函式 2604
void mathusers2604(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0;
    F64 value21 = 0, value22 = 0, decimal0, decimal1;
    frame = clientmem::pushframe(1072);
    savecanvas(load<U32>(arg2, 228));
    value11 = copymemory(((frame + 880u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value15 = load<F32>(arg2, 16);
        value14 = load<F32>(arg2, 0);
        value13 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value15 + ((value14 * 0.0f) + (value13 * 0.0f))));
        value15 = value15 * 0.0f;
        store<F32>(arg2, 8, (value15 + ((value14 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value15 + ((value14 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
        value15 = load<F32>(arg2, 20);
        value14 = load<F32>(arg2, 4);
        value13 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value15 + ((value14 * 0.0f) + (value13 * 0.0f))));
        value15 = value15 * 0.0f;
        store<F32>(arg2, 12, (value15 + ((value14 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value15 + ((value14 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
        goto done2;
    }
    value14 = load<F32>(arg1, 912);
    store<U8>(arg2, 48, 1u);
    value16 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + ((value15 * 0.0f) + (value17 * 0.0f))));
    value13 = load<F32>(arg2, 20);
    value18 = load<F32>(arg2, 4);
    value19 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value13 + ((value18 * 0.0f) + (value19 * 0.0f))));
    value21 = F64(value14);
    value22 = trigsine(value21);
    value20 = value13 * 0.0f;
    value14 = F32(trigcosine(value21));
    value13 = F32(value22);
    store<F32>(arg2, 12, (value20 + ((value19 * value14) - (value18 * value13))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + ((value17 * value14) - (value15 * value13))));
    store<F32>(arg2, 4, (value20 + ((value18 * value14) + (value19 * value13))));
    store<F32>(arg2, 0, (value16 + ((value15 * value14) + (value17 * value13))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 912, (F32((decimal1 + F64(load<F32>(arg1, 912))))));
done2:;
    if (load<U8>(arg1, 55)) goto done4;
    store<U8>(arg1, 55, 1u);
    value6 = arg1 + 356u;
    value10 = arg1 + 312u;
    value8 = arg1 + 56u;
    word0 = load<U32>(arg1, 916);
    arg3 = urem(word0, 2147483647u);
    value4 = arg3 ? arg3 : 1u;
    arg3 = 0u;
    do {
        value13 = F32(((F64(arg3) * 6.283185307179586) / 5.0));
        value14 = sinef(value13) * 13.0f;
        value13 = cosinef(value13) * 13.0f;
        if (urem((arg3 & 255u), 3u)) {
            value5 = udiv(value4, 44488u);
            value4 = ((value5 * 4294922808u) + value4) * 48271u;
            value5 = value5 * 3399u;
            value5 = U32(U32(value4 < value5) ? 2147483647u : 0u) + (value4 - value5);
            value4 = udiv(value5, 44488u);
            value7 = ((value4 * 4294922808u) + value5) * 48271u;
            value4 = value4 * 3399u;
            value7 = U32(U32(value7 < value4) ? 2147483647u : 0u) + (value7 - value4);
            value4 = udiv(value7, 44488u);
            value9 = ((value4 * 4294922808u) + value7) * 48271u;
            value4 = value4 * 3399u;
            value9 = U32(U32(value9 < value4) ? 2147483647u : 0u) + (value9 - value4);
            value4 = udiv(value9, 44488u);
            value12 = ((value4 * 4294922808u) + value9) * 48271u;
            value4 = value4 * 3399u;
            value4 = U32(U32(value12 < value4) ? 2147483647u : 0u) + (value12 - value4);
            decimal0 = (((F64((value4 - 1u))) * 2147483646.0) + (F64((value9 - 1u)))) / 4.6116860098374533e+18;
            value14 = F32((((decimal0 * 0.8) + 0.25) * F64(value14)));
            decimal0 = (((F64((value7 - 1u))) * 2147483646.0) + (F64((value5 - 1u)))) / 4.6116860098374533e+18;
            value13 = F32((((decimal0 * 0.8) + 0.25) * F64(value13)));
            goto done7;
        }
        if (arg3) goto done7;
        store<F32>(frame, 452, value14);
        store<F32>(frame, 448, value13);
        value5 = load<U32>(arg1, 360);
        if (!value5) goto done10;
        word0 = (value5 + load<U32>(value6, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done10;
        value5 = load<U32>(arg1, 316);
        if (!(!value5)) {
            word0 = (load<U32>(value10, 0) + (value5 << 3)) - 8u;
            store<U64>(word0, 0, load<U64>(frame, 448));
            goto done6;
        done10:;
            store<U32>(arg1, 456, load<U32>(arg1, 316));
            browserhooks395(value10, (frame + 448u));
            store<U8>(frame, 16, 0u);
            browserhooks380(value6, (frame + 16u));
            if (((U32(load<U8>(arg1, 460)) - 1u) & 255u) <= 1u) {
                store<U8>(arg1, 460, 0u);
            }
            store<U32>(arg1, 448, 4u);
            goto done6;
        }
        __builtin_trap();
    done7:;
        store<F32>(frame, 452, value14);
        store<F32>(frame, 448, value13);
        recordwriters387(value8);
        browserhooks395(value10, (frame + 448u));
        store<U8>(frame, 16, 1u);
        browserhooks380(value6, (frame + 16u));
        store<U32>(arg1, 452, (load<U32>(arg1, 452) | 1u));
    done6:;
        if (load<U8>(arg1, 472)) {
            value5 = load<U32>(arg1, 464);
            if (!value5) goto done13;
            value7 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value7 - 1u));
            if (value7 != 1u) goto done13;
            indirect371((value5 + 4u));
            freeblock(value5);
        done13:;
            store<U8>(arg1, 472, 0u);
        }
        if (load<U8>(arg1, 480)) {
            value5 = load<U32>(arg1, 476);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(arg1, 476, 4294967295u);
            }
            store<U8>(arg1, 480, 0u);
        }
        ++arg3;
        word0 = arg3;
    } while (word0 != 5u);
    arg3 = load<U32>(arg1, 360);
    word0 = arg3;
    if (!word0) goto done16;
    word0 = (arg3 + load<U32>(value6, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done16;
    recordwriters387(value8);
    store<U8>(frame, 448, 5u);
    browserhooks380(value6, (frame + 448u));
done16:;
    if (load<U8>(arg1, 472)) {
        arg3 = load<U32>(arg1, 464);
        word0 = arg3;
        if (!word0) goto done18;
        value6 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value6 - 1u));
        if (value6 != 1u) goto done18;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done18:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        arg3 = load<U32>(arg1, 476);
        word0 = arg3;
        if (word0 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    arg3 = frame + 16u;
    browserhooks403(arg3, value8, 5.0f, 1u, 1u, 1.0f);
    value6 = frame + 448u;
    owners768(value6, arg3, value8);
    word0 = owners516((arg1 + 484u), value6);
    if (!load<U8>(frame, 872)) goto done21;
    arg3 = load<U32>(frame, 868);
    word0 = arg3;
    if (word0 == 4294967295u) goto done21;
    releasepathid(arg3);
    store<U32>(frame, 868, 4294967295u);
done21:;
    if (!load<U8>(frame, 864)) goto done22;
    arg3 = load<U32>(frame, 856);
    word0 = arg3;
    if (!word0) goto done22;
    value6 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value6 - 1u));
    if (value6 != 1u) goto done22;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done22:;
    if (!(U32(load<U8>(frame, 832)) & 1u)) goto done23;
    arg3 = load<U32>(frame, 824);
    word0 = arg3;
    if (!word0) goto done23;
    freeblock(arg3);
done23:;
    if (!(U32(load<U8>(frame, 756)) & 1u)) goto done24;
    arg3 = load<U32>(frame, 748);
    word0 = arg3;
    if (!word0) goto done24;
    freeblock(arg3);
done24:;
    if (!(U32(load<U8>(frame, 712)) & 1u)) goto done25;
    arg3 = load<U32>(frame, 704);
    word0 = arg3;
    if (!word0) goto done25;
    freeblock(arg3);
done25:;
    if (!load<U8>(frame, 440)) goto done26;
    arg3 = load<U32>(frame, 436);
    word0 = arg3;
    if (word0 == 4294967295u) goto done26;
    releasepathid(arg3);
    store<U32>(frame, 436, 4294967295u);
done26:;
    if (!load<U8>(frame, 432)) goto done27;
    arg3 = load<U32>(frame, 424);
    word0 = arg3;
    if (!word0) goto done27;
    value6 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value6 - 1u));
    if (value6 != 1u) goto done27;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done27:;
    if (!(U32(load<U8>(frame, 400)) & 1u)) goto done28;
    arg3 = load<U32>(frame, 392);
    word0 = arg3;
    if (!word0) goto done28;
    freeblock(arg3);
done28:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done29;
    arg3 = load<U32>(frame, 316);
    word0 = arg3;
    if (!word0) goto done29;
    freeblock(arg3);
done29:;
    if (!(U32(load<U8>(frame, 280)) & 1u)) goto done4;
    arg3 = load<U32>(frame, 272);
    word0 = arg3;
    if (!word0) goto done4;
    freeblock(arg3);
done4:;
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg2, (frame + 4u));
    value21 = load<F64>(arg2, 168) * 0.7;
    const F64 minimum = __builtin_wasm_min_f64(value21, 1.0);
    value21 = U32(value21 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value21);
    setopacity(load<U32>(arg2, 228), F32(value21));
    arg3 = owners382((arg1 + 484u));
    word0 = arg3;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 872)));
    }
    value21 = load<F64>(arg2, 168) * 0.7;
    const F64 minimum2 = __builtin_wasm_min_f64(value21, 1.0);
    value21 = U32(value21 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value21);
    setopacity(load<U32>(arg2, 228), F32(value21));
    arg3 = owners382((arg1 + 56u));
    word0 = arg3;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 444)));
    }
    arg1 = copymemory(arg2, value11, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 1072);
}

// 原函式 2618
void mathusers2618(U32 arg1, U32 arg2, U32 arg3) {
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
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.9607843160629272f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value4 = ((value3 * 0.8901960849761963f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    value3 = ((value3 * 0.25882354378700256f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg3 = word0;
    if (!(U32(load<U8>(6435844u, 0)) & 1u)) {
        indirect410(6435416u, 422942u);
        store<U8>(6435844u, 0, 1u);
    }
    if (!(U32(load<U8>(6436276u, 0)) & 1u)) {
        browserhooks403(6435848u, 6435416u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6436276u, 0, 1u);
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
    value13 = owners382(6435416u);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6435804u, 0)));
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
    arg1 = owners382(6435848u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6436236u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2627
void mathusers2627(U32 arg1, U32 arg2, U32 arg3) {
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
    if (!(U32(load<U8>(6436732u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6436704u, 0, 4294967295u);
        store<U32>(6436680u, 0, 6436616u);
        store<U32>(6436604u, 0, 6436572u);
        store<U32>(6436560u, 0, 6436304u);
        store<U64>(6436696u, 0, 4ull);
        store<U64>(6436684u, 0, 137438953472ull);
        store<U64>(6436608u, 0, 274877906944ull);
        store<U64>(6436564u, 0, 274877906944ull);
        store<U8>(6436710u, 0, 0u);
        store<U16>(6436692u, 0, 0u);
        store<U16>(6436708u, 0, 0u);
        store<U8>(6436728u, 0, 0u);
        store<U8>(6436724u, 0, 0u);
        store<U8>(6436720u, 0, 0u);
        store<U8>(6436712u, 0, 0u);
        store<U32>(6436704u, 0, 0u);
        store<U64>(arg1, 0, 1097859072ull);
        browserhooks395(6436560u, arg1);
        store<U8>(arg1, 13, 0u);
        browserhooks380(6436604u, (arg1 + 13u));
        if (((U32(load<U8>(6436708u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6436708u, 0, 0u);
        }
        store<U32>(6436696u, 0, 4u);
        if (load<U8>(6436720u, 0)) {
            value3 = load<U32>(6436712u, 0);
            word0 = value3;
            if (!word0) goto done6;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done6;
            indirect371((value3 + 4u));
            freeblock(value3);
        done6:;
            store<U8>(6436720u, 0, 0u);
        }
        value3 = 1u;
        if (load<U8>(6436728u, 0)) {
            value5 = load<U32>(6436724u, 0);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6436724u, 0, 4294967295u);
            }
            store<U8>(6436728u, 0, 0u);
        }
        do {
            recordwriters387(6436304u);
            value5 = browserhooks421(6436560u, 2u);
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
            browserhooks380(6436604u, (arg1 + 15u));
            store<U32>(6436700u, 0, (load<U32>(6436700u, 0) | 2u));
            if (load<U8>(6436720u, 0)) {
                value5 = load<U32>(6436712u, 0);
                if (!value5) goto done11;
                value6 = load<U32>(value5, 0);
                store<U32>(value5, 0, (value6 - 1u));
                if (value6 != 1u) goto done11;
                indirect371((value5 + 4u));
                freeblock(value5);
            done11:;
                store<U8>(6436720u, 0, 0u);
            }
            if (load<U8>(6436728u, 0)) {
                value5 = load<U32>(6436724u, 0);
                if (value5 != 4294967295u) {
                    releasepathid(value5);
                    store<U32>(6436724u, 0, 4294967295u);
                }
                store<U8>(6436728u, 0, 0u);
            }
            ++value3;
            word0 = value3;
        } while (word0 != 9u);
        value3 = load<U32>(6436608u, 0);
        word0 = value3;
        if (!word0) goto done14;
        word0 = (value3 + load<U32>(6436604u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done14;
        recordwriters387(6436304u);
        store<U8>(arg1, 14, 5u);
        browserhooks380(6436604u, (arg1 + 14u));
    done14:;
        if (load<U8>(6436720u, 0)) {
            value3 = load<U32>(6436712u, 0);
            word0 = value3;
            if (!word0) goto done16;
            value5 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value5 - 1u));
            if (value5 != 1u) goto done16;
            indirect371((value3 + 4u));
            freeblock(value3);
        done16:;
            store<U8>(6436720u, 0, 0u);
        }
        if (load<U8>(6436728u, 0)) {
            value3 = load<U32>(6436724u, 0);
            word0 = value3;
            if (word0 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6436724u, 0, 4294967295u);
            }
            store<U8>(6436728u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6436732u, 0, 1u);
    }
    if (!(U32(load<U8>(6437164u, 0)) & 1u)) {
        browserhooks403(6436736u, 6436304u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6437164u, 0, 1u);
    }
    value3 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value8 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value9 = ((value8 * 0.9607843160629272f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done20;
    }
    word1 = 0u;
done20:;
    arg1 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value9 = ((value8 * 0.8901960849761963f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done22;
    }
    word1 = 0u;
done22:;
    value3 = word1;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value8 = ((value8 * 0.25882354378700256f) + (F32((F64(value5) / 255.0)))) * 255.0f;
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
    value6 = owners382(6436304u);
    if (load<U32>(value6, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6436692u, 0)));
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
    arg1 = owners382(6436736u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6437124u, 0)));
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
    value9 = ((value8 * 0.9490196108818054f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done34;
    }
    word1 = 0u;
done34:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value9 = ((value8 * 0.8980392217636108f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done36;
    }
    word1 = 0u;
done36:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value8 = ((value8 * 0.41960784792900085f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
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

// 原函式 2639
void mathusers2639(U32 arg1, U32 arg2, U32 arg3) {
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
    if (!(U32(load<U8>(6438084u, 0)) & 1u)) {
        indirect410(6437656u, 423279u);
        store<U8>(6438084u, 0, 1u);
    }
    if (!(U32(load<U8>(6438516u, 0)) & 1u)) {
        browserhooks403(6438088u, 6437656u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6438516u, 0, 1u);
    }
    if (!(U32(load<U8>(6438948u, 0)) & 1u)) {
        browserhooks403(6438520u, 6437656u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6438948u, 0, 1u);
    }
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.9607843160629272f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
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
    value4 = ((value3 * 0.8901960849761963f) + (F32((F64(value13) / 255.0)))) * 255.0f;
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
    value3 = ((value3 * 0.25882354378700256f) + (F32((F64(arg3) / 255.0)))) * 255.0f;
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
    value12 = owners382(6438088u);
    if (load<U32>(value12, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value12, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6438476u, 0)));
    }
    store<U8>(frame, 10, arg1);
    store<U8>(frame, 17, value13);
    store<U8>(frame, 16, arg3);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6438520u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6438908u, 0)));
    }
    arg1 = copymemory(arg2, value14, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 2651
void mathusers2651(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(224);
    if (load<U32>(arg3, 4)) goto done3;
    if (!load<U8>(arg3, 14)) goto done3;
    if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
done3:;
    savecanvas(load<U32>(arg2, 228));
    value16 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done4;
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
        goto done4;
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
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done4:;
    arg1 = load<U32>(arg3, 4);
    if (arg1) {
        word0 = load<U32>(arg1, 72);
        word0 = load<U8>(word0, 12);
        goto done6;
    }
    word0 = 0u;
done6:;
    arg1 = word0;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.8549019694328308f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word0 = 0u;
done7:;
    value12 = word0;
    value4 = ((value3 * 0.5686274766921997f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word0 = 0u;
done9:;
    value14 = word0;
    value3 = ((value3 * 0.6705882549285889f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word0 = 0u;
done11:;
    value15 = word0;
    switch ((arg1 & 255u)) {
        case 0: goto done17;
        case 1: goto done16;
        default: goto done15;
    }
done17:;
    if (!(U32(load<U8>(6439380u, 0)) & 1u)) {
        indirect410(6438952u, 422886u);
        store<U8>(6439380u, 0, 1u);
    }
    if (!(U32(load<U8>(6439812u, 0)) & 1u)) {
        browserhooks403(6439384u, 6438952u, 13.0f, 1u, 1u, 1.0f);
        store<U8>(6439812u, 0, 1u);
    }
    if (U32(load<U8>(6440244u, 0)) & 1u) {
        arg1 = 6439816u;
        arg3 = 6439384u;
        goto done13;
    }
    arg1 = 6439816u;
    browserhooks403(6439816u, 6438952u, 7.0f, 1u, 1u, 1.0f);
    arg3 = 6439384u;
    word0 = 6440244u;
    goto done14;
done16:;
    if (!(U32(load<U8>(6440676u, 0)) & 1u)) {
        indirect410(6440248u, 420568u);
        store<U8>(6440676u, 0, 1u);
    }
    if (!(U32(load<U8>(6441108u, 0)) & 1u)) {
        browserhooks403(6440680u, 6440248u, 13.0f, 1u, 1u, 1.0f);
        store<U8>(6441108u, 0, 1u);
    }
    if (U32(load<U8>(6441540u, 0)) & 1u) {
        arg1 = 6441112u;
        arg3 = 6440680u;
        goto done13;
    }
    arg1 = 6441112u;
    browserhooks403(6441112u, 6440248u, 7.0f, 1u, 1u, 1.0f);
    arg3 = 6440680u;
    word0 = 6441540u;
    goto done14;
done15:;
    if (!(U32(load<U8>(6441972u, 0)) & 1u)) {
        indirect410(6441544u, 422370u);
        store<U8>(6441972u, 0, 1u);
    }
    if (!(U32(load<U8>(6442404u, 0)) & 1u)) {
        browserhooks403(6441976u, 6441544u, 13.0f, 1u, 1u, 1.0f);
        store<U8>(6442404u, 0, 1u);
    }
    if (U32(load<U8>(6442836u, 0)) & 1u) {
        arg1 = 6442408u;
        arg3 = 6441976u;
        goto done13;
    }
    arg1 = 6442408u;
    browserhooks403(6442408u, 6441544u, 7.0f, 1u, 1u, 1.0f);
    arg3 = 6441976u;
    word0 = 6442836u;
done14:;
    store<U8>(word0, 0, 1u);
done13:;
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done27;
    }
    word1 = 0u;
done27:;
    value13 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value13);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value13 = owners382(arg3);
    if (load<U32>(value13, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value13, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg3, 388)));
    }
    store<U8>(frame, 10, value12);
    store<U8>(frame, 17, value14);
    store<U8>(frame, 16, value15);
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
    arg1 = copymemory(arg2, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done2:;
    clientmem::popframe(frame, 224);
}

// 原函式 2660
void mathusers2660(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, value15 = 0, decimal1;
    frame = clientmem::pushframe(80);
    store<U64>(frame, 72, load<U64>(arg2, 16));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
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
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value14 = F64(value3);
    value15 = trigsine(value14);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value14));
    value4 = F32(value15);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = F64(load<F32>(arg1, 56));
    store<F32>(arg1, 56, (F32((decimal1 + ((F64(load<F32>(arg3, 0)) * -1.5) / 1000.0)))));
done2:;
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 8);
    value8 = value7 * 0.0f;
    value9 = value3 + (value5 + value8);
    value6 = value3 * 0.0f;
    value3 = value6 + ((value4 * 0.8333333134651184f) + value8);
    value4 = value6 + (value5 + (value7 * 0.8333333134651184f));
    store<F32>(arg2, 16, (value9 + ((value3 * -18.0f) + (value4 * -18.0f))));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 0, (value5 + (value3 + (value4 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value8 = value7 * 0.0f;
    value9 = value3 + (value5 + value8);
    value6 = value3 * 0.0f;
    value3 = value6 + ((value4 * 0.8333333134651184f) + value8);
    value4 = value6 + (value5 + (value7 * 0.8333333134651184f));
    store<F32>(arg2, 20, (value9 + ((value3 * -18.0f) + (value4 * -18.0f))));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 4, (value5 + (value3 + (value4 * 0.0f))));
    if (load<U8>(arg3, 40)) goto done4;
    if (!(U32(load<U8>(6443276u, 0)) & 1u)) {
        indirect410(6442848u, 355950u);
        store<U8>(6443276u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 9));
    value12 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.7411764860153198f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word1 = 0u;
done6:;
    value13 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value4 = ((value3 * 0.07450980693101883f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 49, word1);
    word0 = frame;
    value3 = ((value3 * 0.07058823853731155f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 48, word1);
    store<U8>(frame, 50, value13);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 20u));
    arg1 = owners382(6442848u);
    if (load<U32>(arg1, 0) == 4294967295u) goto done4;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg1, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6443236u, 0)));
done4:;
    if (!(U32(load<U8>(6443708u, 0)) & 1u)) {
        indirect410(6443280u, 321147u);
        store<U8>(6443708u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 9));
    value12 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done13;
    }
    word1 = 0u;
done13:;
    value13 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value4 = (value3 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, value13);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6443280u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6443668u, 0)));
    }
    if (!(U32(load<U8>(6444140u, 0)) & 1u)) {
        indirect410(6443712u, 320711u);
        store<U8>(6444140u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 8));
    value12 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.9764705896377563f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done21;
    }
    word1 = 0u;
done21:;
    value13 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value4 = ((value3 * 0.7882353067398071f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value3 = ((value3 * 0.5333333611488342f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done25;
    }
    word1 = 0u;
done25:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, value13);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6443712u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6444100u, 0)));
    }
    if (!(U32(load<U8>(6444572u, 0)) & 1u)) {
        indirect410(6444144u, 322512u);
        store<U8>(6444572u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 8));
    value12 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.20000000298023224f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done29;
    }
    word1 = 0u;
done29:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value4 = ((value3 * 0.18431372940540314f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value3 * 0.16078431904315948f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6444144u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6444532u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 56));
    store<U64>(arg2, 16, load<U64>(frame, 72));
    store<U64>(arg2, 8, (load<U64>((frame + 64u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 80);
}

// 原函式 2662
F32 mathusers2662(U32 input) {
    input = load<U8>(input, 5);
    return (F32(((powerof(0.7, (F64(U32(U32(input < 8u) ? input : 8u))))) * 60000.0)));
}

// 原函式 2669
void mathusers2669(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1, word2, word3, word4, word5;
    F64 value14 = 0, value15 = 0, decimal1;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0;
    frame = clientmem::pushframe(496);
    store<U64>(frame, 480, load<U64>(arg2, 16));
    store<U64>(frame, 472, load<U64>(arg2, 8));
    store<U64>(frame, 464, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value4 = U32(load<U8>(arg3, 16));
        value18 = load<F32>(arg2, 16);
        value19 = load<F32>(arg2, 0);
        value20 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value18 + ((value19 * 0.0f) + (value20 * 0.0f))));
        value16 = load<F32>(arg2, 20);
        value21 = load<F32>(arg2, 4);
        value22 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value16 + ((value21 * 0.0f) + (value22 * 0.0f))));
        value23 = value16 * 0.0f;
        value14 = F64(value4) + 1.0;
        value16 = F32(trigcosine(value14));
        value17 = F32(trigsine(value14));
        store<F32>(arg2, 12, (value23 + ((value22 * value16) - (value21 * value17))));
        value18 = value18 * 0.0f;
        store<F32>(arg2, 8, (value18 + ((value20 * value16) - (value19 * value17))));
        store<F32>(arg2, 4, (value23 + ((value21 * value16) + (value22 * value17))));
        store<F32>(arg2, 0, (value18 + ((value19 * value16) + (value20 * value17))));
        goto done2;
    }
    value16 = load<F32>(arg1, 916);
    value18 = load<F32>(arg2, 16);
    value19 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value18 + ((value19 * 0.0f) + (value20 * 0.0f))));
    value17 = load<F32>(arg2, 20);
    value21 = load<F32>(arg2, 4);
    value22 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value17 + ((value21 * 0.0f) + (value22 * 0.0f))));
    value14 = F64(value16);
    value15 = trigsine(value14);
    value23 = value17 * 0.0f;
    value16 = F32(trigcosine(value14));
    value17 = F32(value15);
    store<F32>(arg2, 12, (value23 + ((value22 * value16) - (value21 * value17))));
    value18 = value18 * 0.0f;
    store<F32>(arg2, 8, (value18 + ((value20 * value16) - (value19 * value17))));
    store<F32>(arg2, 4, (value23 + ((value21 * value16) + (value22 * value17))));
    store<F32>(arg2, 0, (value18 + ((value19 * value16) + (value20 * value17))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 1.5) / 1000.0;
    store<F32>(arg1, 916, (F32((decimal1 + F64(load<F32>(arg1, 916))))));
done2:;
    store<U8>(arg2, 48, 1u);
    value16 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.5333333611488342f;
    value17 = (value16 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done4;
    }
    word0 = 0u;
done4:;
    value9 = word0;
    value17 = (value16 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done6;
    }
    word0 = 0u;
done6:;
    value10 = word0;
    value16 = (value16 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done8;
    }
    word0 = 0u;
done8:;
    value11 = word0;
    value6 = arg1 + 56u;
    if (load<U8>(arg1, 912)) goto done10;
    owners1103(value6);
    store<U8>(arg1, 462, 0u);
    store<U32>(arg1, 432, (arg1 + 368u));
    value8 = arg1 + 356u;
    store<U32>(value8, 0, (arg1 + 324u));
    value12 = arg1 + 312u;
    store<U32>(value12, 0, value6);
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
    value13 = arg1 + 484u;
    store<U32>(arg1, 740, value13);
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
    word0 = frame;
    word1 = 2147483647u;
    word2 = 0u;
    word3 = 2147483647u;
    word4 = 0u;
    value4 = load<U32>(arg3, 4);
    if (value4) {
        arg3 = load<U32>(value4, 28);
        word5 = (arg3 & 32767u) ^ (arg3 >> 15);
        goto done11;
    }
    word5 = load<U8>(arg3, 16);
done11:;
    arg3 = urem(word5, 2147483647u);
    arg3 = arg3 ? arg3 : 1u;
    value4 = udiv(arg3, 44488u);
    arg3 = ((value4 * 4294922808u) + arg3) * 48271u;
    value4 = value4 * 3399u;
    arg3 = U32(U32(arg3 < value4) ? word3 : word4) + (arg3 - value4);
    value4 = udiv(arg3, 44488u);
    value5 = ((value4 * 4294922808u) + arg3) * 48271u;
    value4 = value4 * 3399u;
    value4 = U32(U32(value5 < value4) ? word1 : word2) + (value5 - value4);
    decimal1 = (((F64((value4 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(word0, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 9.0))));
    arg3 = udiv(value4, 44488u);
    value4 = ((arg3 * 4294922808u) + value4) * 48271u;
    arg3 = arg3 * 3399u;
    value4 = U32(U32(value4 < arg3) ? 2147483647u : 0u) + (value4 - arg3);
    arg3 = udiv(value4, 44488u);
    value5 = ((arg3 * 4294922808u) + value4) * 48271u;
    arg3 = arg3 * 3399u;
    arg3 = U32(U32(value5 < arg3) ? 2147483647u : 0u) + (value5 - arg3);
    decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value4 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 0.0))));
    store<U32>(arg1, 456, 0u);
    browserhooks395(value12, (frame + 32u));
    store<U8>(frame, 495, 0u);
    browserhooks380(value8, (frame + 495u));
    if (((U32(load<U8>(arg1, 460)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 460, 0u);
    }
    store<U32>(arg1, 448, 4u);
    if (load<U8>(arg1, 472)) {
        value4 = load<U32>(arg1, 464);
        if (!value4) goto done15;
        value5 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value5 - 1u));
        if (value5 != 1u) goto done15;
        indirect371((value4 + 4u));
        freeblock(value4);
    done15:;
        store<U8>(arg1, 472, 0u);
    }
    if (load<U8>(arg1, 480)) {
        value4 = load<U32>(arg1, 476);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 476, 4294967295u);
        }
        store<U8>(arg1, 480, 0u);
    }
    value14 = 6.283185307179586;
    value4 = 0u;
    do {
        value5 = udiv(arg3, 44488u);
        arg3 = (arg3 + (value5 * 4294922808u)) * 48271u;
        value5 = value5 * 3399u;
        arg3 = U32(U32(arg3 < value5) ? 2147483647u : 0u) + (arg3 - value5);
        value5 = udiv(arg3, 44488u);
        value7 = ((value5 * 4294922808u) + arg3) * 48271u;
        value5 = value5 * 3399u;
        value5 = U32(U32(value7 < value5) ? 2147483647u : 0u) + (value7 - value5);
        decimal1 = (((F64((value5 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
        value16 = F32((value14 / 3.0));
        store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((cosinef(value16) * 9.0f)))))));
        arg3 = udiv(value5, 44488u);
        value5 = ((arg3 * 4294922808u) + value5) * 48271u;
        arg3 = arg3 * 3399u;
        value5 = U32(U32(value5 < arg3) ? 2147483647u : 0u) + (value5 - arg3);
        arg3 = udiv(value5, 44488u);
        value7 = ((arg3 * 4294922808u) + value5) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value7 < arg3) ? 2147483647u : 0u) + (value7 - arg3);
        decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value5 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((sinef(value16) * 9.0f)))))));
        recordwriters387(value6);
        browserhooks395(value12, (frame + 32u));
        store<U8>(frame, 495, 1u);
        browserhooks380(value8, (frame + 495u));
        store<U32>(arg1, 452, (load<U32>(arg1, 452) | 1u));
        if (load<U8>(arg1, 472)) {
            value5 = load<U32>(arg1, 464);
            if (!value5) goto done20;
            value7 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value7 - 1u));
            if (value7 != 1u) goto done20;
            indirect371((value5 + 4u));
            freeblock(value5);
        done20:;
            store<U8>(arg1, 472, 0u);
        }
        if (load<U8>(arg1, 480)) {
            value5 = load<U32>(arg1, 476);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(arg1, 476, 4294967295u);
            }
            store<U8>(arg1, 480, 0u);
        }
        value5 = value4;
        value14 = 12.566370614359172;
        value4 = 1u;
    } while (!value5);
    arg3 = load<U32>(arg1, 360);
    if (!arg3) goto done23;
    word0 = (arg3 + load<U32>(value8, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done23;
    recordwriters387(value6);
    store<U8>(frame, 32, 5u);
    browserhooks380(value8, (frame + 32u));
done23:;
    if (load<U8>(arg1, 472)) {
        arg3 = load<U32>(arg1, 464);
        if (!arg3) goto done25;
        value4 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value4 - 1u));
        if (value4 != 1u) goto done25;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done25:;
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
    browserhooks403(arg3, value6, 3.0f, 1u, 1u, 1.0f);
    word0 = owners516(value13, arg3);
    if (!load<U8>(frame, 456)) goto done28;
    arg3 = load<U32>(frame, 452);
    if (arg3 == 4294967295u) goto done28;
    releasepathid(arg3);
    store<U32>(frame, 452, 4294967295u);
done28:;
    if (!load<U8>(frame, 448)) goto done29;
    arg3 = load<U32>(frame, 440);
    if (!arg3) goto done29;
    value4 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value4 - 1u));
    if (value4 != 1u) goto done29;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done29:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done30;
    arg3 = load<U32>(frame, 408);
    if (!arg3) goto done30;
    freeblock(arg3);
done30:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done31;
    arg3 = load<U32>(frame, 332);
    if (!arg3) goto done31;
    freeblock(arg3);
done31:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done10;
    arg3 = load<U32>(frame, 288);
    if (!arg3) goto done10;
    freeblock(arg3);
done10:;
    store<U8>(frame, 14, value9);
    store<U8>(frame, 25, value10);
    store<U8>(frame, 24, value11);
    store<U8>(frame, 26, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(value6);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 444)));
    }
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done33;
    }
    word1 = 0u;
done33:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done37;
    }
    word1 = 0u;
done37:;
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
    store<U64>(arg2, 0, load<U64>(frame, 464));
    store<U64>(arg2, 16, load<U64>(frame, 480));
    store<U64>(arg2, 8, load<U64>(frame, 472));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 496);
}

// 原函式 2683
void mathusers2683(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0;
    F64 value23 = 0, value24 = 0, decimal1;
    frame = clientmem::pushframe(192);
    store<U64>(frame, 184, load<U64>(arg2, 16));
    store<U64>(frame, 176, load<U64>(arg2, 8));
    store<U64>(frame, 168, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value10 = load<F32>(arg2, 16);
        value16 = load<F32>(arg2, 0);
        value18 = value16 * 0.0f;
        value17 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value10 + (value18 + (value17 * 7.0f))));
        value13 = load<F32>(arg2, 20);
        value12 = value13 * 0.0f;
        value14 = load<F32>(arg2, 4);
        value11 = value14 * 0.0f;
        value15 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value12 + (value11 + value15)));
        value10 = value10 * 0.0f;
        store<F32>(arg2, 8, (value10 + (value18 + value17)));
        store<F32>(arg2, 0, (value10 + (value16 + (value17 * 0.0f))));
        store<F32>(arg2, 20, (value13 + (value11 + (value15 * 7.0f))));
        store<F32>(arg2, 4, (value12 + (value14 + (value15 * 0.0f))));
        goto done2;
    }
    value11 = load<F32>(arg1, 56);
    value14 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value14 + ((value16 * 0.0f) + (value18 * 0.0f))));
    value10 = load<F32>(arg2, 20);
    value13 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value10 + ((value13 * 0.0f) + (value12 * 0.0f))));
    value24 = F64(value11);
    value23 = trigsine(value24);
    value11 = value10 * 0.0f;
    value17 = F32(trigcosine(value24));
    value15 = F32(value23);
    store<F32>(arg2, 12, (value11 + ((value12 * value17) - (value13 * value15))));
    value10 = value14 * 0.0f;
    store<F32>(arg2, 8, (value10 + ((value18 * value17) - (value16 * value15))));
    store<F32>(arg2, 4, (value11 + ((value13 * value17) + (value12 * value15))));
    store<F32>(arg2, 0, (value10 + ((value16 * value17) + (value18 * value15))));
    value10 = load<F32>(arg3, 0);
    store<F32>(arg1, 56, (F32((((F64(value10) * 0.8) / 1000.0) + F64(load<F32>(arg1, 56))))));
    decimal1 = F64((F32((((F64((value10 * 10.0f))) / 1000.0) + F64(load<F32>(arg1, 60))))));
    store<F32>(arg1, 60, F32(values453(decimal1, 6.283185307179586)));
done2:;
    store<U8>(arg2, 48, 1u);
    if (!(U32(load<U8>(6445056u, 0)) & 1u)) {
        indirect410(6444628u, 413480u);
        store<U8>(6445056u, 0, 1u);
    }
    if (!(U32(load<U8>(6445488u, 0)) & 1u)) {
        browserhooks403(6445060u, 6444628u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6445488u, 0, 1u);
    }
    if (!(U32(load<U8>(6445920u, 0)) & 1u)) {
        indirect410(6445492u, 403527u);
        store<U8>(6445920u, 0, 1u);
    }
    if (!(U32(load<U8>(6446352u, 0)) & 1u)) {
        browserhooks403(6445924u, 6445492u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6446352u, 0, 1u);
    }
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg3, 10));
    value6 = U32(load<U8>(arg3, 11));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(arg2, 48, 1u);
    value10 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    value18 = value16 * 0.0f;
    value17 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value10 + (value18 + (value17 * 4.0f))));
    value13 = load<F32>(arg2, 20);
    value12 = value13 * 0.0f;
    value14 = load<F32>(arg2, 4);
    value11 = value14 * 0.0f;
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value12 + (value11 + value15)));
    value10 = value10 * 0.0f;
    store<F32>(arg2, 8, (value10 + (value18 + value17)));
    store<F32>(arg2, 0, (value10 + (value16 + (value17 * 0.0f))));
    store<F32>(arg2, 20, (value13 + (value11 + (value15 * 4.0f))));
    store<F32>(arg2, 4, (value12 + (value14 + (value15 * 0.0f))));
    word0 = frame;
    value13 = 1.0f - (F32((F64(value6) / 255.0)));
    value14 = F32((F64(value5) / 255.0));
    value10 = ((value13 * 0.12156862765550613f) + value14) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done8;
    }
    word1 = 0u;
done8:;
    value8 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value11 = F32((F64(value4) / 255.0));
    value10 = ((value13 * 0.35686275362968445f) + value11) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done10;
    }
    word1 = 0u;
done10:;
    value5 = word1;
    store<U8>(word0, 161, word1);
    word0 = frame;
    value10 = F32((F64(arg3) / 255.0));
    value12 = ((value13 * 0.4901960790157318f) + value10) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done12;
    }
    word1 = 0u;
done12:;
    value6 = word1;
    store<U8>(word0, 160, word1);
    store<U8>(frame, 162, value8);
    store<U16>(frame, 20, U32(load<U16>(frame, 160)));
    setfillcolor(arg2, (frame + 20u));
    value12 = value13 * 0.5333333611488342f;
    value14 = (value12 + value14) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done14;
    }
    word0 = 0u;
done14:;
    value7 = word0;
    value11 = (value12 + value11) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done16;
    }
    word0 = 0u;
done16:;
    value9 = word0;
    value10 = (value12 + value10) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done18;
    }
    word0 = 0u;
done18:;
    value4 = word0;
    arg3 = owners382(6445492u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6445880u, 0)));
    }
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done21;
    }
    word1 = 0u;
done21:;
    arg3 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done23;
    }
    word1 = 0u;
done23:;
    store<U8>(word0, 153, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done25;
    }
    word1 = 0u;
done25:;
    store<U8>(word0, 152, word1);
    store<U8>(frame, 154, arg3);
    store<U16>(frame, 16, U32(load<U16>(frame, 152)));
    setfillcolor(arg2, (frame + 16u));
    arg3 = owners382(6445924u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6446312u, 0)));
    }
    store<U8>(frame, 14, value7);
    store<U8>(frame, 145, value9);
    store<U8>(frame, 144, value4);
    store<U8>(frame, 146, value7);
    store<U16>(frame, 12, U32(load<U16>(frame, 144)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(6444628u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6445016u, 0)));
    }
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done29;
    }
    word1 = 0u;
done29:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 137, word1);
    word0 = frame;
    value23 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value23 = values379(((value23 * value23) * 255.0));
    if (U32(value23 < 4294967296.0) & U32(value23 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value23);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 136, word1);
    store<U8>(frame, 138, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 136)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382(6445060u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6445448u, 0)));
    }
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 20);
    value18 = load<F32>(arg2, 4);
    value10 = value18 * 0.0f;
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value11 + (value10 + (value15 * -20.0f))));
    value13 = value11 * 0.0f;
    store<F32>(arg2, 12, (value13 + (value10 + value15)));
    value12 = load<F32>(arg2, 16);
    value14 = value12 * 0.0f;
    value11 = load<F32>(arg2, 0);
    value10 = value11 * 0.0f;
    value16 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value14 + (value10 + value16)));
    store<F32>(arg2, 4, (value13 + (value18 + (value15 * 0.0f))));
    store<F32>(arg2, 16, (value12 + (value10 + (value16 * -20.0f))));
    store<F32>(arg2, 0, (value14 + (value11 + (value16 * 0.0f))));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 10.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    value19 = load<F32>(arg1, 60);
    value11 = load<F32>(arg2, 20);
    value22 = load<F32>(arg2, 4);
    value17 = value22 * 0.0f;
    value15 = load<F32>(arg2, 12);
    value16 = value15 * 0.0f;
    value20 = value11 + (value17 + value16);
    store<F32>(arg2, 20, value20);
    value10 = load<F32>(arg2, 16);
    value18 = load<F32>(arg2, 0);
    value13 = value18 * 0.0f;
    value12 = load<F32>(arg2, 8);
    value14 = value12 * 0.0f;
    value21 = value10 + (value13 + value14);
    store<F32>(arg2, 16, value21);
    value11 = value11 * 0.0f;
    value19 = F32(((F64(sinef(value19)) * 0.1) + 0.7));
    value17 = value11 + (value17 + (value15 * value19));
    store<F32>(arg2, 12, value17);
    value10 = value10 * 0.0f;
    value15 = value10 + (value13 + (value12 * value19));
    store<F32>(arg2, 8, value15);
    value16 = value11 + ((value22 * value19) + value16);
    store<F32>(arg2, 4, value16);
    value13 = value10 + ((value18 * value19) + value14);
    store<F32>(arg2, 0, value13);
    value10 = load<F32>(arg1, 60);
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value20 + ((value16 * 0.0f) + (value17 * 0.0f))));
    store<F32>(arg2, 16, (value21 + ((value13 * 0.0f) + (value15 * 0.0f))));
    value24 = F64(value10) * 6.283185307179586;
    value23 = trigsine(value24);
    value11 = value20 * 0.0f;
    value12 = F32(trigcosine(value24));
    value14 = F32(value23);
    store<F32>(arg2, 12, (value11 + ((value17 * value12) - (value16 * value14))));
    value10 = value21 * 0.0f;
    store<F32>(arg2, 8, (value10 + ((value15 * value12) - (value13 * value14))));
    store<F32>(arg2, 4, (value11 + ((value16 * value12) + (value17 * value14))));
    store<F32>(arg2, 0, (value10 + ((value13 * value12) + (value15 * value14))));
    store<U64>(frame, 85, 0ull);
    store<U8>(frame, 126, 255u);
    store<U8>(frame, 100, 0u);
    store<U32>(frame, 96, 0u);
    store<U64>(frame, 78, 0ull);
    store<U16>(frame, 124, 65535u);
    store<U64>(frame, 116, 4764808406882189312ull);
    store<U32>(frame, 104, 1101004800u);
    store<U16>(frame, 76, 33u);
    store<U64>(frame, 108, 4728779608739020800ull);
    store<U32>(frame, 72, 4528196u);
    store<F32>(frame, 128, owners425(0.0f, 6.2831854820251465f));
    store<U64>(frame, 32, 72057598332895232ull);
    store<U8>(frame, 52, 0u);
    store<U8>((frame + 64u), 0u, 0u);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 44, 0ull);
    store<U8>(frame, 40, 0u);
    store<U64>(frame, 56, 0ull);
    mathusers1640((frame + 72u), arg2, (frame + 24u));
    store<U64>(arg2, 16, load<U64>(frame, 184));
    store<U64>(arg2, 8, load<U64>(frame, 176));
    store<U64>(arg2, 0, load<U64>(frame, 168));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 192);
}

// 原函式 2703
void mathusers2703(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, value15 = 0, decimal1;
    frame = clientmem::pushframe(480);
    store<U64>(frame, 472, load<U64>(arg2, 16));
    store<U64>(frame, 464, load<U64>(arg2, 8));
    store<U64>(frame, 456, load<U64>(arg2, 0));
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
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value14 = F64(value3);
    value15 = trigsine(value14);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value14));
    value4 = F32(value15);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.4313725531101227f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value4 = ((value3 * 0.5098039507865906f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value13 = word0;
    value3 = ((value3 * 0.5411764979362488f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    arg3 = word0;
    if (!(U32(load<U8>(6456416u, 0)) & 1u)) {
        indirect410(6455988u, 341563u);
        store<U8>(6456416u, 0, 1u);
    }
    if (!(U32(load<U8>(6456848u, 0)) & 1u)) {
        value12 = frame + 24u;
        browserhooks403(value12, 6455988u, 80.0f, 1u, 1u, 1.0f);
        owners629(6456420u, value12);
        owners443(value12);
        store<U8>(6456848u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value3 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 8);
    value8 = value7 * 0.0f;
    value9 = value3 + (value5 + value8);
    value6 = value3 * 0.0f;
    value3 = value6 + ((value4 * 0.033203125f) + value8);
    value4 = value6 + (value5 + (value7 * 0.033203125f));
    store<F32>(arg2, 16, (value9 + ((value3 * -512.0f) + (value4 * -512.0f))));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 0, (value5 + (value3 + (value4 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value5 = value4 * 0.0f;
    value7 = load<F32>(arg2, 12);
    value8 = value7 * 0.0f;
    value9 = value3 + (value5 + value8);
    value6 = value3 * 0.0f;
    value3 = value6 + ((value4 * 0.033203125f) + value8);
    value4 = value6 + (value5 + (value7 * 0.033203125f));
    store<F32>(arg2, 20, (value9 + ((value3 * -512.0f) + (value4 * -512.0f))));
    value5 = value9 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value3 * 0.0f) + value4)));
    store<F32>(arg2, 4, (value5 + (value3 + (value4 * 0.0f))));
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 17, value13);
    store<U8>(frame, 16, arg3);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    value12 = owners382(6455988u);
    if (load<U32>(value12, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value12, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6456376u, 0)));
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
    value14 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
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
    arg1 = owners382(6456420u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6456808u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 456));
    store<U64>(arg2, 16, load<U64>(frame, 472));
    store<U64>(arg2, 8, load<U64>(frame, 464));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 480);
}

// 原函式 2709
void mathusers2709(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F64 value21 = 0, value22 = 0;
    frame = clientmem::pushframe(512);
    if (load<U8>(arg3, 12)) {
        value10 = load<F32>(arg2, 8);
        value11 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) >= 2u) {
            value13 = load<F32>(arg2, 20);
            value14 = load<F32>(arg2, 12);
            value12 = load<F32>(arg2, 4);
            value16 = load<F32>(arg2, 16);
            goto done2;
        }
        value9 = load<F32>(arg2, 16);
        value16 = value9 + ((value11 * 0.0f) + (value10 * 0.0f));
        store<F32>(arg2, 16, value16);
        value13 = value9 * 0.0f;
        value9 = value13 + ((value11 * -0.8414709568023682f) + (value10 * 0.5403022766113281f));
        store<F32>(arg2, 8, value9);
        value11 = value13 + ((value11 * 0.5403022766113281f) + (value10 * 0.8414709568023682f));
        store<F32>(arg2, 0, value11);
        value14 = load<F32>(arg2, 20);
        value10 = load<F32>(arg2, 4);
        value12 = load<F32>(arg2, 12);
        value13 = value14 + ((value10 * 0.0f) + (value12 * 0.0f));
        store<F32>(arg2, 20, value13);
        value15 = value14 * 0.0f;
        value14 = value15 + ((value10 * -0.8414709568023682f) + (value12 * 0.5403022766113281f));
        store<F32>(arg2, 12, value14);
        value12 = value15 + ((value10 * 0.5403022766113281f) + (value12 * 0.8414709568023682f));
        store<F32>(arg2, 4, value12);
        value10 = value9;
        goto done2;
    }
    value10 = load<F32>(arg1, 56);
    value18 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 8);
    value16 = value18 + ((value15 * 0.0f) + (value17 * 0.0f));
    store<F32>(arg2, 16, value16);
    value9 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 4);
    value19 = load<F32>(arg2, 12);
    value13 = value9 + ((value12 * 0.0f) + (value19 * 0.0f));
    store<F32>(arg2, 20, value13);
    value21 = F64(value10);
    value22 = trigsine(value21);
    value20 = value9 * 0.0f;
    value9 = F32(trigcosine(value21));
    value11 = F32(value22);
    value14 = value20 + ((value19 * value9) - (value12 * value11));
    store<F32>(arg2, 12, value14);
    value18 = value18 * 0.0f;
    value10 = value18 + ((value17 * value9) - (value15 * value11));
    store<F32>(arg2, 8, value10);
    value12 = value20 + ((value12 * value9) + (value19 * value11));
    store<F32>(arg2, 4, value12);
    value11 = value18 + ((value15 * value9) + (value17 * value11));
    store<F32>(arg2, 0, value11);
done2:;
    store<U64>(frame, 504, load<U64>(arg2, 16));
    store<U64>(frame, 496, load<U64>(arg2, 8));
    store<U64>(frame, 488, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value15 = value12 * 0.0f;
    value9 = value14 * 0.0f;
    value17 = value13 + (value15 + value9);
    value13 = value13 * 0.0f;
    value9 = value13 + ((value12 * 0.6000000238418579f) + value9);
    value13 = value13 + (value15 + (value14 * 0.6000000238418579f));
    store<F32>(arg2, 20, (value17 + ((value9 * -50.0f) + (value13 * -50.0f))));
    value14 = value11 * 0.0f;
    value12 = value10 * 0.0f;
    value15 = value16 + (value14 + value12);
    value16 = value16 * 0.0f;
    value11 = value16 + ((value11 * 0.6000000238418579f) + value12);
    value10 = value16 + (value14 + (value10 * 0.6000000238418579f));
    store<F32>(arg2, 16, (value15 + ((value11 * -50.0f) + (value10 * -50.0f))));
    value14 = value17 * 0.0f;
    store<F32>(arg2, 12, (value14 + ((value9 * 0.0f) + value13)));
    value12 = value15 * 0.0f;
    store<F32>(arg2, 8, (value12 + ((value11 * 0.0f) + value10)));
    store<F32>(arg2, 4, (value14 + (value9 + (value13 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value11 + (value10 * 0.0f))));
    value10 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value11 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value9 = ((value10 * 0.20000000298023224f) + value11) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done5;
    }
    word0 = 0u;
done5:;
    arg1 = word0;
    value13 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value9 = ((value10 * 0.4941176474094391f) + value13) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done7;
    }
    word0 = 0u;
done7:;
    value6 = word0;
    value14 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value9 = ((value10 * 0.15294118225574493f) + value14) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done9;
    }
    word0 = 0u;
done9:;
    arg3 = word0;
    value9 = ((value10 * 0.250980406999588f) + value11) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done11;
    }
    word0 = 0u;
done11:;
    value5 = word0;
    value9 = ((value10 * 0.6196078658103943f) + value13) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done13;
    }
    word0 = 0u;
done13:;
    value7 = word0;
    value10 = ((value10 * 0.1921568661928177f) + value14) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done15;
    }
    word0 = 0u;
done15:;
    value8 = word0;
    if (!(U32(load<U8>(6457288u, 0)) & 1u)) {
        value4 = frame + 56u;
        indirect410(value4, 420849u);
        browserhooks403(6456860u, value4, 6.038000106811523f, 1u, 1u, 1.0f);
        owners443(value4);
        store<U8>(6457288u, 0, 1u);
    }
    store<U8>(frame, 22, arg1);
    store<U8>(frame, 49, value6);
    store<U8>(frame, 48, arg3);
    store<U8>(frame, 50, arg1);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 20u));
    value4 = owners382(6456860u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6457248u, 0)));
    }
    if (!(U32(load<U8>(6457720u, 0)) & 1u)) {
        indirect410(6457292u, 345927u);
        store<U8>(6457720u, 0, 1u);
    }
    if (!(U32(load<U8>(6458152u, 0)) & 1u)) {
        value4 = frame + 56u;
        browserhooks403(value4, 6457292u, 8.050999641418457f, 1u, 1u, 1.0f);
        owners629(6457724u, value4);
        owners443(value4);
        store<U8>(6458152u, 0, 1u);
    }
    store<U8>(frame, 18, arg1);
    store<U8>(frame, 41, value6);
    store<U8>(frame, 40, arg3);
    store<U8>(frame, 42, arg1);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 16u));
    value4 = owners382(6457724u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6458112u, 0)));
    }
    store<U8>(frame, 14, value5);
    store<U8>(frame, 33, value7);
    store<U8>(frame, 32, value8);
    store<U8>(frame, 34, value5);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    value5 = owners382(6457292u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6457680u, 0)));
    }
    if (!(U32(load<U8>(6458584u, 0)) & 1u)) {
        value5 = frame + 56u;
        indirect410(value5, 419798u);
        browserhooks403(6458156u, value5, 4.026000022888184f, 1u, 1u, 1.0f);
        owners443(value5);
        store<U8>(6458584u, 0, 1u);
    }
    store<U8>(frame, 10, arg1);
    store<U8>(frame, 25, value6);
    store<U8>(frame, 24, arg3);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6458156u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6458544u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 488));
    store<U64>(arg2, 16, load<U64>(frame, 504));
    store<U64>(arg2, 8, load<U64>(frame, 496));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 512);
}

// 原函式 2720
void mathusers2720(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, real0, real2, real3;
    F64 value19 = 0, value20 = 0, value21 = 0, decimal1, decimal0;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum;
    F64 minimum6;
    frame = clientmem::pushframe(96);
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    value5 = U32(load<U8>(arg3, 28));
    if (load<U8>(arg3, 12)) {
        value12 = load<F32>(arg2, 8);
        value10 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            value11 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value11 + ((value10 * 0.0f) + (value12 * 0.0f))));
            value11 = value11 * 0.0f;
            store<F32>(arg2, 8, (value11 + ((value10 * -0.7833269238471985f) + (value12 * 0.6216099858283997f))));
            store<F32>(arg2, 0, (value11 + ((value10 * 0.6216099858283997f) + (value12 * 0.7833269238471985f))));
            value11 = load<F32>(arg2, 20);
            value12 = load<F32>(arg2, 4);
            value10 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value11 + ((value12 * 0.0f) + (value10 * 0.0f))));
            value11 = value11 * 0.0f;
            store<F32>(arg2, 12, (value11 + ((value12 * -0.7833269238471985f) + (value10 * 0.6216099858283997f))));
            store<F32>(arg2, 4, (value11 + ((value12 * 0.6216099858283997f) + (value10 * 0.7833269238471985f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value11 + ((value10 * 0.0f) + (value12 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + (value10 + (value12 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value11 + ((value10 * 6.123234e-17f) - value12)));
        value11 = load<F32>(arg2, 20);
        value13 = value11 * 0.0f;
        value12 = load<F32>(arg2, 4);
        real2 = value12 * 6.123234e-17f;
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value13 + (real2 - value10)));
        store<F32>(arg2, 20, (value11 + ((value12 * 0.0f) + (value10 * 0.0f))));
        store<F32>(arg2, 12, (value13 + (value12 + (value10 * 6.123234e-17f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.01;
    decimal1 = F64((F32((decimal1 + F64(load<F32>(arg1, 56))))));
    store<F32>(arg1, 56, F32(values453(decimal1, 6.283185307179586)));
done2:;
    value6 = load<U32>(arg3, 4);
    if (value6) {
        word0 = load<U32>(value6, 64);
        word0 = U32(U32(load<U8>(word0, 12)) != 0u) & U32(value5 != 1u);
        goto done5;
    }
    word0 = value5 != 1u;
done5:;
    value4 = word0;
    value12 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.48627451062202454f;
    value10 = (value12 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done6;
    }
    word0 = 0u;
done6:;
    value5 = word0;
    value10 = (value12 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done8;
    }
    word0 = 0u;
done8:;
    value6 = word0;
    value12 = (value12 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done10;
    }
    word0 = 0u;
done10:;
    value9 = word0;
    if (!(U32(load<U8>(6459904u, 0)) & 1u)) {
        owners1643(6459476u, -12.5, -3.5, 25.0, 7.0);
        store<U8>(6459904u, 0, 1u);
    }
    if (!(U32(load<U8>(6460336u, 0)) & 1u)) {
        browserhooks403(6459908u, 6459476u, 6.0f, 1u, 1u, 1.0f);
        store<U8>(6460336u, 0, 1u);
    }
    store<U8>(frame, 22, 0u);
    store<U8>(frame, 66, 0u);
    store<U16>(frame, 64, 255u);
    store<U16>(frame, 20, 255u);
    setfillcolor(arg2, (frame + 20u));
    real0 = load<F32>(arg1, 56);
    decimal0 = (F64(sinef(real0)) * 0.5) + 0.5;
    value12 = F32(powerof(decimal0, 1.5));
    if (!value4) {
        value19 = F64(value12);
        goto done14;
    }
    store<U64>(frame, 56, load<U64>(arg2, 16));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value11 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    value14 = value13 * 0.0f;
    value15 = value11 + ((value10 * 12.5f) + value14);
    value16 = value15 * 0.0f;
    value11 = value11 * 0.0f;
    value14 = value11 + (value10 + value14);
    value19 = F64(value12);
    minimum = __builtin_wasm_min_f64(value19, 1.0);
    value20 = U32(value12 < 0.0f) ? 0.0 : minimum;
    value21 = 1.0 - value20;
    value17 = F32(((value21 * 0.9666666388511658) + (value20 * 1.0333333015441895)));
    value10 = value11 + ((value10 * 0.0f) + value13);
    value11 = value10 * 0.0f;
    store<F32>(arg2, 0, (value16 + ((value14 * value17) + value11)));
    value13 = value14 * 0.0f;
    value14 = F32(((value21 * 0.8999999761581421) + (value20 * 1.100000023841858)));
    store<F32>(arg2, 8, (value16 + (value13 + (value10 * value14))));
    store<F32>(arg2, 16, (value15 + (value13 + value11)));
    value11 = load<F32>(arg2, 20);
    value10 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    value15 = value13 * 0.0f;
    value16 = value11 + ((value10 * 12.5f) + value15);
    value18 = value16 * 0.0f;
    value11 = value11 * 0.0f;
    value15 = value11 + (value10 + value15);
    value10 = value11 + ((value10 * 0.0f) + value13);
    value11 = value10 * 0.0f;
    store<F32>(arg2, 4, (value18 + ((value15 * value17) + value11)));
    value13 = value15 * 0.0f;
    store<F32>(arg2, 12, (value18 + (value13 + (value10 * value14))));
    store<F32>(arg2, 20, (value16 + (value13 + value11)));
    value20 = load<F64>(arg2, 168);
    value21 = value20 * 0.3;
    minimum2 = __builtin_wasm_min_f64(value21, 1.0);
    value21 = U32(value21 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value21);
    setopacity(load<U32>(arg2, 228), F32(value21));
    if (!(U32(load<U8>(6460768u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(448);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        value4 = arg1 + 300u;
        store<U32>(value4, 0, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U16>(arg1, 404, 0u);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U32>(arg1, 400, 0u);
        store<U32>(arg1, 256, arg1);
        store<U64>(arg1, 432, 0ull);
        value7 = arg1 + 256u;
        browserhooks395(value7, (arg1 + 432u));
        store<U8>(arg1, 447, 0u);
        browserhooks380(value4, (arg1 + 447u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
        if (load<U8>(arg1, 416)) {
            arg3 = load<U32>(arg1, 408);
            if (!arg3) goto done19;
            value8 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value8 - 1u));
            if (value8 != 1u) goto done19;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done19:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            arg3 = load<U32>(arg1, 420);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        store<U64>(arg1, 432, 1142292480ull);
        recordwriters387(arg1);
        browserhooks395(value7, (arg1 + 432u));
        store<U8>(arg1, 447, 1u);
        browserhooks380(value4, (arg1 + 447u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            arg3 = load<U32>(arg1, 408);
            if (!arg3) goto done23;
            value4 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value4 - 1u));
            if (value4 != 1u) goto done23;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done23:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            arg3 = load<U32>(arg1, 420);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        browserhooks403(6460340u, arg1, 5.0f, 1u, 1u, 1.0f);
        if (!load<U8>(arg1, 424)) goto done26;
        arg3 = load<U32>(arg1, 420);
        if (arg3 == 4294967295u) goto done26;
        releasepathid(arg3);
        store<U32>(arg1, 420, 4294967295u);
    done26:;
        if (!load<U8>(arg1, 416)) goto done27;
        arg3 = load<U32>(arg1, 408);
        if (!arg3) goto done27;
        value4 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value4 - 1u));
        if (value4 != 1u) goto done27;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done27:;
        if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done28;
        arg3 = load<U32>(arg1, 376);
        if (!arg3) goto done28;
        freeblock(arg3);
    done28:;
        if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done29;
        arg3 = load<U32>(arg1, 300);
        if (!arg3) goto done29;
        freeblock(arg3);
    done29:;
        if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done30;
        arg3 = load<U32>(arg1, 256);
        if (!arg3) goto done30;
        freeblock(arg3);
    done30:;
        clientmem::popframe(arg1, 448);
        store<U8>(6460768u, 0, 1u);
    }
    arg1 = owners382(6460340u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6460728u, 0)));
    }
    minimum3 = __builtin_wasm_min_f64(value20, 1.0);
    value20 = U32(value20 < 0.0) ? 0.0 : minimum3;
    store<F64>(arg2, 168, value20);
    setopacity(load<U32>(arg2, 228), F32(value20));
    value20 = load<F64>(arg2, 168);
    value21 = value20 * 0.7;
    minimum4 = __builtin_wasm_min_f64(value21, 1.0);
    value21 = U32(value21 < 0.0) ? 0.0 : minimum4;
    store<F64>(arg2, 168, value21);
    setopacity(load<U32>(arg2, 228), F32(value21));
    if (!(U32(load<U8>(6461200u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(448);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        value4 = arg1 + 300u;
        store<U32>(value4, 0, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U16>(arg1, 404, 0u);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U32>(arg1, 400, 0u);
        store<U32>(arg1, 256, arg1);
        store<U64>(arg1, 432, 0ull);
        value7 = arg1 + 256u;
        browserhooks395(value7, (arg1 + 432u));
        store<U8>(arg1, 447, 0u);
        browserhooks380(value4, (arg1 + 447u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
        if (load<U8>(arg1, 416)) {
            arg3 = load<U32>(arg1, 408);
            if (!arg3) goto done35;
            value8 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value8 - 1u));
            if (value8 != 1u) goto done35;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done35:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            arg3 = load<U32>(arg1, 420);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        store<U64>(arg1, 432, 1142292480ull);
        recordwriters387(arg1);
        browserhooks395(value7, (arg1 + 432u));
        store<U8>(arg1, 447, 1u);
        browserhooks380(value4, (arg1 + 447u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            arg3 = load<U32>(arg1, 408);
            if (!arg3) goto done39;
            value4 = load<U32>(arg3, 0);
            store<U32>(arg3, 0, (value4 - 1u));
            if (value4 != 1u) goto done39;
            indirect371((arg3 + 4u));
            freeblock(arg3);
        done39:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            arg3 = load<U32>(arg1, 420);
            if (arg3 != 4294967295u) {
                releasepathid(arg3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        browserhooks403(6460772u, arg1, 1.6666666269302368f, 1u, 1u, 1.0f);
        if (!load<U8>(arg1, 424)) goto done42;
        arg3 = load<U32>(arg1, 420);
        if (arg3 == 4294967295u) goto done42;
        releasepathid(arg3);
        store<U32>(arg1, 420, 4294967295u);
    done42:;
        if (!load<U8>(arg1, 416)) goto done43;
        arg3 = load<U32>(arg1, 408);
        if (!arg3) goto done43;
        value4 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value4 - 1u));
        if (value4 != 1u) goto done43;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done43:;
        if (!(U32(load<U8>(arg1, 384)) & 1u)) goto done44;
        arg3 = load<U32>(arg1, 376);
        if (!arg3) goto done44;
        freeblock(arg3);
    done44:;
        if (!(U32(load<U8>(arg1, 308)) & 1u)) goto done45;
        arg3 = load<U32>(arg1, 300);
        if (!arg3) goto done45;
        freeblock(arg3);
    done45:;
        if (!(U32(load<U8>(arg1, 264)) & 1u)) goto done46;
        arg3 = load<U32>(arg1, 256);
        if (!arg3) goto done46;
        freeblock(arg3);
    done46:;
        clientmem::popframe(arg1, 448);
        store<U8>(6461200u, 0, 1u);
    }
    arg1 = owners382(6460772u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6461160u, 0)));
    }
    minimum5 = __builtin_wasm_min_f64(value20, 1.0);
    value20 = U32(value20 < 0.0) ? 0.0 : minimum5;
    store<F64>(arg2, 168, value20);
    setopacity(load<U32>(arg2, 228), F32(value20));
    store<U64>(arg2, 16, load<U64>(frame, 56));
    store<U64>(arg2, 8, load<U64>(frame, 48));
    store<U64>(arg2, 0, load<U64>(frame, 40));
    store<U8>(arg2, 48, 1u);
done14:;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    minimum6 = __builtin_wasm_min_f64(value19, 1.0);
    value19 = U32(value12 < 0.0f) ? 0.0 : minimum6;
    real3 = (F32((((1.0 - value19) * 0.800000011920929) + (value19 * 1.2000000476837158)))) * 2.5f;
    arcpath(word0, 15.5f, 0.0f, real3, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    word0 = frame;
    value19 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done48;
    }
    word1 = 0u;
done48:;
    arg1 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value19 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done50;
    }
    word1 = 0u;
done50:;
    store<U8>(word0, 33, word1);
    word0 = frame;
    value19 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done52;
    }
    word1 = 0u;
done52:;
    store<U8>(word0, 32, word1);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 16u));
    arg1 = owners382(6459908u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6460296u, 0)));
    }
    store<U8>(frame, 14, value5);
    store<U8>(frame, 25, value6);
    store<U8>(frame, 24, value9);
    store<U8>(frame, 26, value5);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg1 = owners382(6459476u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6459864u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

// 原函式 2727
void mathusers2727(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, scratch4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 framebase;
    U32 value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0;
    F64 value20 = 0, value21 = 0, decimal1;
    frame = clientmem::pushframe(512);
    store<U32>(frame, 508, arg2);
    store<U64>(frame, 496, load<U64>(arg2, 16));
    store<U64>(frame, 488, load<U64>(arg2, 8));
    store<U64>(frame, 480, load<U64>(arg2, 0));
    value14 = load<F32>(arg2, 16);
    value11 = value14 * 0.0f;
    value15 = load<F32>(arg2, 0);
    value16 = load<F32>(arg2, 8);
    value13 = value16 * 0.0f;
    value12 = value11 + ((value15 * 0.800000011920929f) + value13);
    store<F32>(arg2, 0, value12);
    value15 = value15 * 0.0f;
    value11 = value11 + (value15 + (value16 * 0.800000011920929f));
    store<F32>(arg2, 8, value11);
    value16 = value14 + (value15 + value13);
    store<F32>(arg2, 16, value16);
    value13 = load<F32>(arg2, 20);
    value15 = value13 * 0.0f;
    value17 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    value19 = value18 * 0.0f;
    value14 = value15 + ((value17 * 0.800000011920929f) + value19);
    store<F32>(arg2, 4, value14);
    value17 = value17 * 0.0f;
    value15 = value15 + (value17 + (value18 * 0.800000011920929f));
    store<F32>(arg2, 12, value15);
    value13 = value13 + (value17 + value19);
    store<F32>(arg2, 20, value13);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            store<F32>(arg2, 20, (value13 + ((value14 * 0.0f) + (value15 * 0.0f))));
            store<F32>(arg2, 16, (value16 + ((value12 * 0.0f) + (value11 * 0.0f))));
            value13 = value13 * 0.0f;
            store<F32>(arg2, 12, (value13 + ((value14 * -0.7833269238471985f) + (value15 * 0.6216099858283997f))));
            value16 = value16 * 0.0f;
            store<F32>(arg2, 8, (value16 + ((value12 * -0.7833269238471985f) + (value11 * 0.6216099858283997f))));
            store<F32>(arg2, 4, (value13 + ((value14 * 0.6216099858283997f) + (value15 * 0.7833269238471985f))));
            store<F32>(arg2, 0, (value16 + ((value12 * 0.6216099858283997f) + (value11 * 0.7833269238471985f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        store<F32>(arg2, 20, (value13 + ((value14 * 0.0f) + (value15 * 0.0f))));
        store<F32>(arg2, 16, (value16 + ((value12 * 0.0f) + (value11 * 0.0f))));
        value13 = value13 * 0.0f;
        store<F32>(arg2, 12, (value13 + ((value15 * 6.123234e-17f) - value14)));
        value16 = value16 * 0.0f;
        store<F32>(arg2, 8, (value16 + ((value11 * 6.123234e-17f) - value12)));
        store<F32>(arg2, 4, (value13 + ((value14 * 6.123234e-17f) + value15)));
        store<F32>(arg2, 0, (value16 + ((value12 * 6.123234e-17f) + value11)));
        goto done2;
    }
    value17 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value13 + ((value14 * 0.0f) + (value15 * 0.0f))));
    store<F32>(arg2, 16, (value16 + ((value12 * 0.0f) + (value11 * 0.0f))));
    value20 = F64(value17);
    value21 = trigsine(value20);
    value18 = value13 * 0.0f;
    value13 = F32(trigcosine(value20));
    value17 = F32(value21);
    store<F32>(arg2, 12, (value18 + ((value15 * value13) - (value14 * value17))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + ((value11 * value13) - (value12 * value17))));
    store<F32>(arg2, 4, (value18 + ((value14 * value13) + (value15 * value17))));
    store<F32>(arg2, 0, (value16 + ((value12 * value13) + (value11 * value17))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.6) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value12 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value14 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value11 = (value12 + value14) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done5;
    }
    word0 = 0u;
done5:;
    arg1 = word0;
    value15 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value11 = (value12 + value15) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done7;
    }
    word0 = 0u;
done7:;
    scratch4 = word0;
    value16 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value11 = (value12 + value16) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done9;
    }
    word0 = 0u;
done9:;
    value5 = word0;
    value12 = value12 * 0.46666666865348816f;
    value11 = (value12 + value14) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done11;
    }
    word0 = 0u;
done11:;
    value6 = word0;
    value11 = (value12 + value15) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done13;
    }
    word0 = 0u;
done13:;
    value8 = word0;
    value12 = (value12 + value16) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done15;
    }
    word0 = 0u;
done15:;
    value9 = word0;
    value7 = U32(load<U8>(6461648u, 0));
    store<U32>(frame, 472, (frame + 508u));
    if (!(value7 & 1u)) {
        store<U32>(6461596u, 0, 6461532u);
        store<U32>(6461520u, 0, 6461488u);
        store<U32>(6461476u, 0, 6461220u);
        store<U32>(6461620u, 0, 4294967295u);
        store<U64>(6461600u, 0, 137438953472ull);
        store<U64>(6461524u, 0, 274877906944ull);
        store<U64>(6461480u, 0, 274877906944ull);
        store<U64>(6461612u, 0, 4ull);
        store<U8>(6461626u, 0, 0u);
        store<U16>(6461624u, 0, 0u);
        store<U16>(6461608u, 0, 0u);
        store<U8>(6461644u, 0, 0u);
        store<U8>(6461640u, 0, 0u);
        store<U8>(6461636u, 0, 0u);
        store<U8>(6461628u, 0, 0u);
        owners1003(6461220u, -20.0, -11.0, 40.0, 22.0, 4.0, 4.0, 4.0, 4.0);
        store<U8>(6461648u, 0, 1u);
    }
    if (!(U32(load<U8>(6462080u, 0)) & 1u)) {
        browserhooks403(6461652u, 6461220u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6462080u, 0, 1u);
    }
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 465, scratch4);
    store<U8>(frame, 464, value5);
    store<U8>(frame, 466, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 464)));
    setfillcolor(load<U32>(frame, 508), (frame + 12u));
    value7 = load<U32>(frame, 508);
    value10 = owners382(6461220u);
    if (load<U32>(value10, 0) != 4294967295u) {
        applytransform(value7);
        word0 = load<U32>(value7, 228);
        word1 = load<U32>(value10, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6461608u, 0)));
    }
    word0 = frame;
    value20 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done20;
    }
    word1 = 0u;
done20:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(scratch4) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done22;
    }
    word1 = 0u;
done22:;
    store<U8>(word0, 457, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done24;
    }
    word1 = 0u;
done24:;
    store<U8>(word0, 456, word1);
    store<U8>(frame, 458, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 456)));
    setfillcolor(load<U32>(frame, 508), (frame + 8u));
    arg1 = load<U32>(frame, 508);
    scratch4 = owners382(6461652u);
    if (load<U32>(scratch4, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(scratch4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6462040u, 0)));
    }
    store<U8>(frame, 6, value6);
    store<U8>(frame, 449, value8);
    store<U8>(frame, 448, value9);
    store<U8>(frame, 450, value6);
    store<U16>(frame, 4, U32(load<U16>(frame, 448)));
    setfillcolor(load<U32>(frame, 508), (frame + 4u));
    if (!(U32(load<U8>(6462512u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        arg1 = frame + 16u;
        store<U16>(arg1, 404, 0u);
        store<U32>(arg1, 400, 4294967295u);
        store<U16>(arg1, 388, 0u);
        store<U64>(arg1, 260, 274877906944ull);
        store<U8>(arg1, 420, 0u);
        store<U8>(arg1, 408, 0u);
        store<U64>(arg1, 392, 4ull);
        store<U8>(arg1, 406, 0u);
        store<U32>(arg1, 376, (arg1 + 312u));
        value6 = arg1 + 300u;
        store<U32>(value6, 0, (arg1 + 268u));
        store<U64>(arg1, 380, 137438953472ull);
        store<U64>(arg1, 304, 274877906944ull);
        store<U8>(arg1, 424, 0u);
        store<U8>(arg1, 416, 0u);
        store<U32>(arg1, 256, arg1);
        store<U64>(framebase, 0, 13889101250810609664ull);
        store<U32>(arg1, 400, 0u);
        value7 = arg1 + 256u;
        browserhooks395(value7, framebase);
        store<U8>(framebase, 15, 0u);
        browserhooks380(value6, (framebase + 15u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
        if (load<U8>(arg1, 416)) {
            value5 = load<U32>(arg1, 408);
            if (!value5) goto done30;
            value8 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value8 - 1u));
            if (value8 != 1u) goto done30;
            indirect371((value5 + 4u));
            freeblock(value5);
        done30:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value5 = load<U32>(arg1, 420);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        store<U64>(framebase, 0, 4665729213955833856ull);
        recordwriters387(arg1);
        browserhooks395(value7, framebase);
        store<U8>(framebase, 15, 1u);
        browserhooks380(value6, (framebase + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value5 = load<U32>(arg1, 408);
            if (!value5) goto done34;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done34;
            indirect371((value5 + 4u));
            freeblock(value5);
        done34:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value5 = load<U32>(arg1, 420);
            if (value5 != 4294967295u) {
                releasepathid(value5);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        clientmem::popframe(framebase, 16);
        browserhooks403(6462084u, arg1, 2.200000047683716f, 1u, 1u, 1.0f);
        owners443(arg1);
        store<U8>(6462512u, 0, 1u);
    }
    arg1 = load<U32>(frame, 508);
    scratch4 = owners382(6462084u);
    if (load<U32>(scratch4, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(scratch4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6462472u, 0)));
    }
    arg1 = load<U32>(frame, 508);
    store<U8>(arg1, 48, 1u);
    value14 = load<F32>(arg1, 16);
    value12 = load<F32>(arg1, 0);
    value15 = load<F32>(arg1, 8);
    value16 = value15 * 0.0f;
    store<F32>(arg1, 16, (value14 + ((value12 * -10.0f) + value16)));
    value13 = load<F32>(arg1, 20);
    value17 = value13 * 0.0f;
    value11 = load<F32>(arg1, 4);
    value18 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value17 + ((value11 * 0.0f) + value18)));
    value14 = value14 * 0.0f;
    store<F32>(arg1, 8, (value14 + (value15 + (value12 * 0.0f))));
    store<F32>(arg1, 0, (value14 + (value12 + value16)));
    value12 = value18 * 0.0f;
    store<F32>(arg1, 20, (value13 + ((value11 * -10.0f) + value12)));
    store<F32>(arg1, 4, (value17 + (value11 + value12)));
    word0 = frame + 472u;
    arg1 = load<U32>(arg3, 4);
    if (arg1) {
        arg1 = load<U32>(arg1, 28);
        word1 = (urem(((arg1 & 32767u) ^ (arg1 >> 15)), 28u)) + 4542400u;
        word1 = U32(load<U8>(word1, 0)) & 15u;
        goto done38;
    }
    word1 = 2u;
done38:;
    recordwriters1645(word0, word1);
    arg1 = load<U32>(frame, 508);
    store<U8>(arg1, 48, 1u);
    value14 = load<F32>(arg1, 16);
    value12 = load<F32>(arg1, 0);
    value15 = load<F32>(arg1, 8);
    value16 = value15 * 0.0f;
    store<F32>(arg1, 16, (value14 + ((value12 * 20.0f) + value16)));
    value13 = load<F32>(arg1, 20);
    value17 = value13 * 0.0f;
    value11 = load<F32>(arg1, 4);
    value18 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value17 + ((value11 * 0.0f) + value18)));
    value14 = value14 * 0.0f;
    store<F32>(arg1, 8, (value14 + (value15 + (value12 * 0.0f))));
    store<F32>(arg1, 0, (value14 + (value12 + value16)));
    value12 = value18 * 0.0f;
    store<F32>(arg1, 20, (value13 + ((value11 * 20.0f) + value12)));
    store<F32>(arg1, 4, (value17 + (value11 + value12)));
    word0 = frame + 472u;
    arg1 = load<U32>(arg3, 4);
    if (arg1) {
        arg1 = load<U32>(arg1, 28);
        word1 = (urem(((arg1 & 32767u) ^ (arg1 >> 15)), 28u)) + 4542400u;
        word1 = U32(load<U8>(word1, 0)) >> 4;
        goto done39;
    }
    word1 = 5u;
done39:;
    recordwriters1645(word0, word1);
    store<U64>(arg2, 16, load<U64>(frame, 496));
    store<U64>(arg2, 8, load<U64>(frame, 488));
    store<U64>(arg2, 0, load<U64>(frame, 480));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 512);
}

// 原函式 2751
void mathusers2751(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, word0;
    F64 value13 = 0, value14 = 0, decimal1;
    frame = clientmem::pushframe(32);
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value12 = load<U32>(arg2, 216);
    store<U32>(arg2, 216, load<U32>(arg3, 8));
    value7 = load<F32>(arg2, 16);
    value3 = value7 * 0.0f;
    value5 = load<F32>(arg2, 0);
    real2 = value5 * 6.123234e-17f;
    value8 = load<F32>(arg2, 8);
    value6 = value3 + (real2 + value8);
    store<F32>(arg2, 0, value6);
    value3 = value3 + ((value8 * 6.123234e-17f) - value5);
    store<F32>(arg2, 8, value3);
    value7 = value7 + ((value5 * 0.0f) + (value8 * 0.0f));
    store<F32>(arg2, 16, value7);
    value10 = load<F32>(arg2, 20);
    value8 = value10 * 0.0f;
    value4 = load<F32>(arg2, 4);
    real2 = value4 * 6.123234e-17f;
    value9 = load<F32>(arg2, 12);
    value5 = value8 + (real2 + value9);
    store<F32>(arg2, 4, value5);
    value8 = value8 + ((value9 * 6.123234e-17f) - value4);
    store<F32>(arg2, 12, value8);
    value4 = value10 + ((value4 * 0.0f) + (value9 * 0.0f));
    store<F32>(arg2, 20, value4);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            store<U8>(arg2, 48, 1u);
            store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value8 * 0.0f))));
            store<F32>(arg2, 16, (value7 + ((value6 * 0.0f) + (value3 * 0.0f))));
            value4 = value4 * 0.0f;
            store<F32>(arg2, 12, (value4 + ((value5 * 0.8414709568023682f) + (value8 * 0.5403022766113281f))));
            value7 = value7 * 0.0f;
            store<F32>(arg2, 8, (value7 + ((value6 * 0.8414709568023682f) + (value3 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value4 + ((value5 * 0.5403022766113281f) + (value8 * -0.8414709568023682f))));
            store<F32>(arg2, 0, (value7 + ((value6 * 0.5403022766113281f) + (value3 * -0.8414709568023682f))));
            goto done2;
        }
        store<U8>(arg2, 48, 1u);
        store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value8 * 0.0f))));
        store<F32>(arg2, 16, (value7 + ((value6 * 0.0f) + (value3 * 0.0f))));
        value4 = value4 * 0.0f;
        store<F32>(arg2, 12, (value4 + (value5 + (value8 * 6.123234e-17f))));
        value7 = value7 * 0.0f;
        store<F32>(arg2, 8, (value7 + (value6 + (value3 * 6.123234e-17f))));
        store<F32>(arg2, 4, (value4 + ((value5 * 6.123234e-17f) - value8)));
        store<F32>(arg2, 0, (value7 + ((value6 * 6.123234e-17f) - value3)));
        goto done2;
    }
    value9 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value8 * 0.0f))));
    store<F32>(arg2, 16, (value7 + ((value6 * 0.0f) + (value3 * 0.0f))));
    value13 = F64(value9);
    value14 = trigsine(value13);
    value10 = value4 * 0.0f;
    value4 = F32(trigcosine(value13));
    value9 = F32(value14);
    store<F32>(arg2, 12, (value10 + ((value8 * value4) - (value5 * value9))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value3 * value4) - (value6 * value9))));
    store<F32>(arg2, 4, (value10 + ((value5 * value4) + (value8 * value9))));
    store<F32>(arg2, 0, (value7 + ((value6 * value4) + (value3 * value9))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    if (!(U32(load<U8>(6469008u, 0)) & 1u)) {
        word0 = browserhooks507(6469000u, 429131u, 1015u);
        store<U8>(6469008u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value5 = value3 * 0.0f;
    value8 = load<F32>(arg2, 12);
    value7 = value8 * 0.0f;
    value4 = value6 + (value5 + value7);
    value9 = value6 * 0.0f;
    value6 = value9 + ((value3 * 0.13333334028720856f) + value7);
    value3 = value9 + (value5 + (value8 * 0.13333334028720856f));
    store<F32>(arg2, 20, (value4 + ((value6 * -150.0f) + (value3 * -150.0f))));
    value5 = value4 * 0.0f;
    store<F32>(arg2, 12, (value5 + ((value6 * 0.0f) + value3)));
    store<F32>(arg2, 4, (value5 + (value6 + (value3 * 0.0f))));
    value6 = load<F32>(arg2, 16);
    value3 = load<F32>(arg2, 0);
    value5 = value3 * 0.0f;
    value8 = load<F32>(arg2, 8);
    value7 = value8 * 0.0f;
    value4 = value6 + (value5 + value7);
    value9 = value6 * 0.0f;
    value6 = value9 + ((value3 * 0.13333334028720856f) + value7);
    value3 = value9 + (value5 + (value8 * 0.13333334028720856f));
    store<F32>(arg2, 16, (value4 + ((value6 * -150.0f) + (value3 * -150.0f))));
    value5 = value4 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value6 * 0.0f) + value3)));
    store<F32>(arg2, 0, (value5 + (value6 + (value3 * 0.0f))));
    indirect678(load<U32>(6469000u, 0), arg2);
    store<U32>(arg2, 216, value12);
    store<U64>(arg2, 0, load<U64>(frame, 8));
    store<U64>(arg2, 8, load<U64>(frame, 16));
    store<U64>(arg2, 16, load<U64>(frame, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 32);
}

// 原函式 2755
void mathusers2755(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(arg2, 16));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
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
        goto done3;
    }
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value6 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value4 * 0.0f;
    value14 = F64(value3);
    value3 = F32(trigcosine(value14));
    value4 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value10 + ((value7 * value3) - (value5 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value9 * value3) - (value8 * value4))));
    store<F32>(arg2, 4, (value10 + ((value5 * value3) + (value7 * value4))));
    store<F32>(arg2, 0, (value6 + ((value8 * value3) + (value9 * value4))));
done3:;
    store<U8>(arg2, 48, 1u);
done2:;
    if (!(U32(load<U8>(6469456u, 0)) & 1u)) {
        mathusers1646(6469028u, 3u, 10.0);
        store<U8>(6469456u, 0, 1u);
    }
    if (!(U32(load<U8>(6469888u, 0)) & 1u)) {
        browserhooks403(6469460u, 6469028u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6469888u, 0, 1u);
    }
    arg1 = U32(load<U8>(arg3, 9));
    value12 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word1 = 0u;
done7:;
    value13 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value4 = (value3 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word1 = 0u;
done9:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word1 = 0u;
done11:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value13);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6469028u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6469416u, 0)));
    }
    arg1 = U32(load<U8>(arg3, 8));
    value12 = U32(load<U8>(arg3, 9));
    word0 = frame;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.8117647171020508f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word1 = 0u;
done14:;
    arg3 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value4 = (value3 + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg3);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6469460u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6469848u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 24));
    store<U64>(arg2, 16, load<U64>(frame, 40));
    store<U64>(arg2, 8, load<U64>(frame, 32));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 2760
void mathusers2760(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, scratch4 = 0, frame = 0, value6 = 0, word0, word1;
    U32 framebase;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0;
    F64 value15 = 0, decimal1;
    frame = clientmem::pushframe(32);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        value9 = load<F32>(arg2, 16);
        value7 = load<F32>(arg2, 0);
        value8 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value9 + ((value7 * 0.0f) + (value8 * 0.0f))));
        value9 = value9 * 0.0f;
        store<F32>(arg2, 8, (value9 + ((value7 * -0.8414709568023682f) + (value8 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value9 + ((value7 * 0.5403022766113281f) + (value8 * 0.8414709568023682f))));
        value9 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value9 + ((value7 * 0.0f) + (value8 * 0.0f))));
        value9 = value9 * 0.0f;
        store<F32>(arg2, 12, (value9 + ((value7 * -0.8414709568023682f) + (value8 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value9 + ((value7 * 0.5403022766113281f) + (value8 * 0.8414709568023682f))));
        goto done3;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.003;
    value7 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value7);
    value8 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value8 + ((value9 * 0.0f) + (value11 * 0.0f))));
    value10 = load<F32>(arg2, 16);
    value12 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value10 + ((value12 * 0.0f) + (value13 * 0.0f))));
    value14 = value8 * 0.0f;
    value15 = F64(value7);
    value7 = F32(trigcosine(value15));
    value8 = F32(trigsine(value15));
    store<F32>(arg2, 12, (value14 + ((value11 * value7) - (value9 * value8))));
    value10 = value10 * 0.0f;
    store<F32>(arg2, 8, (value10 + ((value13 * value7) - (value12 * value8))));
    store<F32>(arg2, 4, (value14 + ((value9 * value7) + (value11 * value8))));
    store<F32>(arg2, 0, (value10 + ((value12 * value7) + (value13 * value8))));
done3:;
    store<U8>(arg2, 48, 1u);
done2:;
    if (!(!(U32(load<U8>(6380408u, 0)) & 1u))) goto branch5;
    framebase = clientmem::pushframe(16);
    store<U32>(6380380u, 0, 4294967295u);
    store<U32>(6380356u, 0, 6380292u);
    store<U32>(6380280u, 0, 6380248u);
    store<U32>(6380236u, 0, 6379980u);
    store<U64>(6380372u, 0, 4ull);
    store<U64>(6380360u, 0, 137438953472ull);
    store<U64>(6380284u, 0, 274877906944ull);
    store<U64>(6380240u, 0, 274877906944ull);
    store<U8>(6380386u, 0, 0u);
    store<U16>(6380368u, 0, 0u);
    store<U16>(6380384u, 0, 0u);
    store<U8>(6380404u, 0, 0u);
    store<U8>(6380400u, 0, 0u);
    store<U8>(6380396u, 0, 0u);
    store<U8>(6380388u, 0, 0u);
    store<U32>(6380380u, 0, 0u);
    store<U64>(framebase, 0, 1093664768ull);
    browserhooks395(6380236u, framebase);
    store<U8>(framebase, 9, 0u);
    browserhooks380(6380280u, (framebase + 9u));
    if (((U32(load<U8>(6380384u, 0)) - 1u) & 255u) <= 1u) {
        store<U8>(6380384u, 0, 0u);
    }
    store<U32>(6380372u, 0, 4u);
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done8;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done8;
        indirect371((value3 + 4u));
        freeblock(value3);
    done8:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    recordwriters387(6379980u);
    value3 = browserhooks421(6380236u, 2u);
    store<U64>(value3, 8, 4694829774539426886ull);
    store<U64>(value3, 0, 4632195171248388977ull);
    store<U8>(framebase, 10, 2u);
    browserhooks380(6380280u, (framebase + 10u));
    store<U32>(6380376u, 0, (load<U32>(6380376u, 0) | 2u));
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done12;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done12;
        indirect371((value3 + 4u));
        freeblock(value3);
    done12:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    recordwriters387(6379980u);
    value3 = browserhooks421(6380236u, 2u);
    store<U64>(value3, 8, 4669923304298930963ull);
    store<U64>(value3, 0, 4657426182102528823ull);
    store<U8>(framebase, 11, 2u);
    browserhooks380(6380280u, (framebase + 11u));
    store<U32>(6380376u, 0, (load<U32>(6380376u, 0) | 2u));
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done16;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done16;
        indirect371((value3 + 4u));
        freeblock(value3);
    done16:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    recordwriters387(6379980u);
    value3 = browserhooks421(6380236u, 2u);
    store<U64>(value3, 8, 13893295358333575953ull);
    store<U64>(value3, 0, 13049630285219159369ull);
    store<U8>(framebase, 12, 2u);
    browserhooks380(6380280u, (framebase + 12u));
    store<U32>(6380376u, 0, (load<U32>(6380376u, 0) | 2u));
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done20;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done20;
        indirect371((value3 + 4u));
        freeblock(value3);
    done20:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    recordwriters387(6379980u);
    value3 = browserhooks421(6380236u, 2u);
    store<U64>(value3, 8, 13918201807099235405ull);
    store<U64>(value3, 0, 13880798223252271918ull);
    store<U8>(framebase, 13, 2u);
    browserhooks380(6380280u, (framebase + 13u));
    store<U32>(6380376u, 0, (load<U32>(6380376u, 0) | 2u));
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done24;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done24;
        indirect371((value3 + 4u));
        freeblock(value3);
    done24:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    recordwriters387(6379980u);
    value3 = browserhooks421(6380236u, 2u);
    store<U64>(value3, 8, 3891411414047260672ull);
    store<U64>(value3, 0, 13855567195218262898ull);
    store<U8>(framebase, 14, 2u);
    browserhooks380(6380280u, (framebase + 14u));
    store<U32>(6380376u, 0, (load<U32>(6380376u, 0) | 2u));
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done28;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done28;
        indirect371((value3 + 4u));
        freeblock(value3);
    done28:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    value3 = load<U32>(6380284u, 0);
    if (!value3) goto done31;
    word0 = (value3 + load<U32>(6380280u, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done31;
    recordwriters387(6379980u);
    store<U8>(framebase, 15, 5u);
    browserhooks380(6380280u, (framebase + 15u));
done31:;
    if (load<U8>(6380396u, 0)) {
        value3 = load<U32>(6380388u, 0);
        if (!value3) goto done33;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done33;
        indirect371((value3 + 4u));
        freeblock(value3);
    done33:;
        store<U8>(6380396u, 0, 0u);
    }
    if (load<U8>(6380404u, 0)) {
        value3 = load<U32>(6380400u, 0);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(6380400u, 0, 4294967295u);
        }
        store<U8>(6380404u, 0, 0u);
    }
    clientmem::popframe(framebase, 16);
    store<U8>(6380408u, 0, 1u);
branch5:;
    if (!(U32(load<U8>(6380840u, 0)) & 1u)) {
        browserhooks403(6380412u, 6379980u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6380840u, 0, 1u);
    }
    scratch4 = U32(load<U8>(arg3, 9));
    value3 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value7 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    arg1 = U32(load<U8>(arg1, 4)) == 107u;
    value8 = ((value7 * (arg1 ? 0.9490196108818054f : 1.0f)) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done37;
    }
    word1 = 0u;
done37:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value8 = ((value7 * (arg1 ? 0.9725490212440491f : 1.0f)) + (F32((F64(scratch4) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done39;
    }
    word1 = 0u;
done39:;
    scratch4 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value7 = ((value7 * (arg1 ? 0.5803921818733215f : 1.0f)) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done41;
    }
    word1 = 0u;
done41:;
    arg1 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    value3 = owners382(6379980u);
    if (load<U32>(value3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6380368u, 0)));
    }
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done44;
    }
    word1 = 0u;
done44:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(scratch4) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done46;
    }
    word1 = 0u;
done46:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value15 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value15 = values379(((value15 * value15) * 255.0));
    if (U32(value15 < 4294967296.0) & U32(value15 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value15);
        goto done48;
    }
    word1 = 0u;
done48:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6380412u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6380800u, 0)));
    }
    clientmem::popframe(frame, 32);
}

// 原函式 2769
void mathusers2769(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0;
    F64 value20 = 0, value21 = 0, decimal1;
    frame = clientmem::pushframe(912);
    store<U64>(frame, 904, load<U64>(arg2, 16));
    store<U64>(frame, 896, load<U64>(arg2, 8));
    store<U64>(frame, 888, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value14 = load<F32>(arg2, 16);
        value12 = load<F32>(arg2, 0);
        value13 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value14 + ((value12 * 0.0f) + (value13 * 0.0f))));
        value14 = value14 * 0.0f;
        store<F32>(arg2, 8, (value14 + ((value12 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value14 + ((value12 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
        value14 = load<F32>(arg2, 20);
        value12 = load<F32>(arg2, 4);
        value13 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value14 + ((value12 * 0.0f) + (value13 * 0.0f))));
        value14 = value14 * 0.0f;
        store<F32>(arg2, 12, (value14 + ((value12 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value14 + ((value12 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
        goto done2;
    }
    value12 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value15 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value16 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value15 + ((value14 * 0.0f) + (value16 * 0.0f))));
    value13 = load<F32>(arg2, 20);
    value17 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value13 + ((value17 * 0.0f) + (value18 * 0.0f))));
    value20 = F64(value12);
    value21 = trigsine(value20);
    value19 = value13 * 0.0f;
    value12 = F32(trigcosine(value20));
    value13 = F32(value21);
    store<F32>(arg2, 12, (value19 + ((value18 * value12) - (value17 * value13))));
    value15 = value15 * 0.0f;
    store<F32>(arg2, 8, (value15 + ((value16 * value12) - (value14 * value13))));
    store<F32>(arg2, 4, (value19 + ((value17 * value12) + (value18 * value13))));
    store<F32>(arg2, 0, (value15 + ((value14 * value12) + (value16 * value13))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 10.0) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value12 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.5333333611488342f;
    value13 = (value12 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done4;
    }
    word0 = 0u;
done4:;
    value7 = word0;
    value13 = (value12 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done6;
    }
    word0 = 0u;
done6:;
    value10 = word0;
    value12 = (value12 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done8;
    }
    word0 = 0u;
done8:;
    value11 = word0;
    if (!(!(U32(load<U8>(6471200u, 0)) & 1u))) goto branch10;
    arg3 = clientmem::pushframe(16);
    arg1 = frame + 456u;
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value5 = arg1 + 300u;
    store<U32>(value5, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    store<U64>(arg3, 0, 1098907648ull);
    store<U32>(arg1, 400, 0u);
    value8 = arg1 + 256u;
    browserhooks395(value8, arg3);
    store<U8>(arg3, 15, 0u);
    browserhooks380(value5, (arg3 + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done13;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done13;
        indirect371((value3 + 4u));
        freeblock(value3);
    done13:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg3, 0, 1101004800ull);
    recordwriters387(arg1);
    browserhooks395(value8, arg3);
    store<U8>(arg3, 15, 1u);
    browserhooks380(value5, (arg3 + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done17;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done17;
        indirect371((value3 + 4u));
        freeblock(value3);
    done17:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    value6 = 1u;
    do {
        value12 = F32(((F64(value6) * 6.283185307179586) / 20.0));
        value13 = sinef(value12);
        store<F32>(arg3, 4, (value13 * 16.0f));
        value12 = cosinef(value12);
        store<F32>(arg3, 0, (value12 * 16.0f));
        recordwriters387(arg1);
        browserhooks395(value8, arg3);
        store<U8>(arg3, 15, 1u);
        browserhooks380(value5, (arg3 + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value3 = load<U32>(arg1, 408);
            if (!value3) goto done22;
            value9 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value9 - 1u));
            if (value9 != 1u) goto done22;
            indirect371((value3 + 4u));
            freeblock(value3);
        done22:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value3 = load<U32>(arg1, 420);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        store<F32>(arg3, 4, (value13 * 20.0f));
        store<F32>(arg3, 0, (value12 * 20.0f));
        recordwriters387(arg1);
        browserhooks395(value8, arg3);
        store<U8>(arg3, 15, 1u);
        browserhooks380(value5, (arg3 + 15u));
        store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
        if (load<U8>(arg1, 416)) {
            value3 = load<U32>(arg1, 408);
            if (!value3) goto done26;
            value9 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value9 - 1u));
            if (value9 != 1u) goto done26;
            indirect371((value3 + 4u));
            freeblock(value3);
        done26:;
            store<U8>(arg1, 416, 0u);
        }
        if (load<U8>(arg1, 424)) {
            value3 = load<U32>(arg1, 420);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 420, 4294967295u);
            }
            store<U8>(arg1, 424, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != 20u);
    value3 = load<U32>(arg1, 304);
    if (!value3) goto done29;
    word0 = (value3 + load<U32>(value5, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done29;
    recordwriters387(arg1);
    store<U8>(arg3, 0, 5u);
    browserhooks380(value5, arg3);
done29:;
    if (load<U8>(arg1, 416)) {
        value5 = load<U32>(arg1, 408);
        if (!value5) goto done31;
        value3 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value3 - 1u));
        if (value3 != 1u) goto done31;
        indirect371((value5 + 4u));
        freeblock(value5);
    done31:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value5 = load<U32>(arg1, 420);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(arg3, 16);
    arg3 = frame + 24u;
    recordwriters1314(arg3, 5.5);
    owners768(6470772u, arg1, arg3);
    owners443(arg3);
    owners443(arg1);
    store<U8>(6471200u, 0, 1u);
branch10:;
    if (!(U32(load<U8>(6471632u, 0)) & 1u)) {
        browserhooks403(6471204u, 6470772u, 2.0f, 1u, 1u, 1.0f);
        store<U8>(6471632u, 0, 1u);
    }
    store<U8>(frame, 6, value7);
    store<U8>(frame, 17, value10);
    store<U8>(frame, 16, value11);
    store<U8>(frame, 18, value7);
    store<U16>(frame, 4, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 4u));
    arg1 = owners382(6470772u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6471160u, 0)));
    }
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done36;
    }
    word1 = 0u;
done36:;
    arg1 = word1;
    store<U8>(word0, 2, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done38;
    }
    word1 = 0u;
done38:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value20 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value20 = values379(((value20 * value20) * 255.0));
    if (U32(value20 < 4294967296.0) & U32(value20 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value20);
        goto done40;
    }
    word1 = 0u;
done40:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, arg1);
    store<U16>(frame, 0, U32(load<U16>(frame, 8)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6471204u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6471592u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 888));
    store<U64>(arg2, 16, load<U64>(frame, 904));
    store<U64>(arg2, 8, load<U64>(frame, 896));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 912);
}

// 原函式 2770
void mathusers2770(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1, word2, word3, word4, word5;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 real0;
    F64 value26 = 0, value27 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    frame = clientmem::pushframe(496);
    store<U64>(frame, 480, load<U64>(arg2, 16));
    store<U64>(frame, 472, load<U64>(arg2, 8));
    store<U64>(frame, 464, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value16 = load<F32>(arg2, 16);
        value14 = load<F32>(arg2, 0);
        value15 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value16 + ((value14 * 0.0f) + (value15 * 0.0f))));
        value16 = value16 * 0.0f;
        store<F32>(arg2, 8, (value16 + ((value14 * 0.4794255495071411f) + (value15 * 0.8775825500488281f))));
        store<F32>(arg2, 0, (value16 + ((value14 * 0.8775825500488281f) + (value15 * -0.4794255495071411f))));
        value16 = load<F32>(arg2, 20);
        value14 = load<F32>(arg2, 4);
        value15 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value16 + ((value14 * 0.0f) + (value15 * 0.0f))));
        value16 = value16 * 0.0f;
        store<F32>(arg2, 12, (value16 + ((value14 * 0.4794255495071411f) + (value15 * 0.8775825500488281f))));
        store<F32>(arg2, 4, (value16 + ((value14 * 0.8775825500488281f) + (value15 * -0.4794255495071411f))));
        goto done2;
    }
    value14 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value19 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value19 + ((value16 * 0.0f) + (value17 * 0.0f))));
    value15 = load<F32>(arg2, 20);
    value18 = load<F32>(arg2, 4);
    value21 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value15 + ((value18 * 0.0f) + (value21 * 0.0f))));
    value26 = F64(value14);
    value27 = trigsine(value26);
    value20 = value15 * 0.0f;
    value14 = F32(trigcosine(value26));
    value15 = F32(value27);
    store<F32>(arg2, 12, (value20 + ((value21 * value14) - (value18 * value15))));
    value19 = value19 * 0.0f;
    store<F32>(arg2, 8, (value19 + ((value17 * value14) - (value16 * value15))));
    store<F32>(arg2, 4, (value20 + ((value18 * value14) + (value21 * value15))));
    store<F32>(arg2, 0, (value19 + ((value16 * value14) + (value17 * value15))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value5 = load<U32>(arg3, 4);
    if (value5) {
        value5 = load<U32>(value5, 76);
        if (!load<U8>(value5, 32)) {
            real0 = load<F32>(value5, 16);
            goto done6;
        }
        time_ms = clockms();
        real0 = load<F32>(value5, 16);
        value14 = load<F32>(value5, 20);
        decimal1 = (time_ms - load<F64>(value5, 24)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value14))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value14)));
    done6:;
        value14 = real0;
        value15 = load<F32>(value5, 92);
        value16 = load<F32>(arg2, 16);
        value17 = load<F32>(arg2, 0);
        value18 = value17 * 0.0f;
        value21 = load<F32>(arg2, 8);
        value19 = value21 * 0.0f;
        store<F32>(arg2, 16, (value16 + (value18 + value19)));
        value20 = load<F32>(arg2, 20);
        value22 = load<F32>(arg2, 4);
        value23 = value22 * 0.0f;
        value24 = load<F32>(arg2, 12);
        value25 = value24 * 0.0f;
        store<F32>(arg2, 20, (value20 + (value23 + value25)));
        value20 = value20 * 0.0f;
        value14 = value14 * value15;
        store<F32>(arg2, 12, (value20 + (value23 + (value24 * value14))));
        value15 = value16 * 0.0f;
        store<F32>(arg2, 8, (value15 + (value18 + (value14 * value21))));
        store<F32>(arg2, 4, (value20 + ((value22 * value14) + value25)));
        store<F32>(arg2, 0, (value15 + ((value17 * value14) + value19)));
        goto done4;
    }
    value14 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    value16 = value15 * 0.0f;
    value17 = load<F32>(arg2, 8);
    value18 = value17 * 0.0f;
    store<F32>(arg2, 16, (value14 + (value16 + value18)));
    value14 = value14 * 0.0f;
    store<F32>(arg2, 8, (value14 + (value16 + (value17 * 14.0f))));
    store<F32>(arg2, 0, (value14 + ((value15 * 14.0f) + value18)));
    value14 = load<F32>(arg2, 20);
    value15 = load<F32>(arg2, 4);
    value16 = value15 * 0.0f;
    value17 = load<F32>(arg2, 12);
    value18 = value17 * 0.0f;
    store<F32>(arg2, 20, (value14 + (value16 + value18)));
    value14 = value14 * 0.0f;
    store<F32>(arg2, 12, (value14 + (value16 + (value17 * 14.0f))));
    store<F32>(arg2, 4, (value14 + ((value15 * 14.0f) + value18)));
done4:;
    store<U8>(arg2, 48, 1u);
    value14 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value15 = ((value14 * 0.43921568989753723f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done8;
    }
    word0 = 0u;
done8:;
    value9 = word0;
    value15 = ((value14 * 0.5098039507865906f) + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done10;
    }
    word0 = 0u;
done10:;
    value10 = word0;
    value14 = ((value14 * 0.7215686440467834f) + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done12;
    }
    word0 = 0u;
done12:;
    value11 = word0;
    value5 = arg1 + 60u;
    if (load<U8>(arg1, 916)) goto done14;
    owners1103(value5);
    store<U8>(arg1, 466, 0u);
    store<U32>(arg1, 436, (arg1 + 372u));
    value7 = arg1 + 360u;
    store<U32>(value7, 0, (arg1 + 328u));
    value12 = arg1 + 316u;
    store<U32>(value12, 0, value5);
    store<U16>(arg1, 464, 0u);
    store<U32>(arg1, 460, 4294967295u);
    store<U16>(arg1, 448, 0u);
    store<U64>(arg1, 440, 137438953472ull);
    store<U64>(arg1, 364, 274877906944ull);
    store<U64>(arg1, 320, 274877906944ull);
    store<U16>(arg1, 893, 0u);
    store<U32>(arg1, 872, 32u);
    store<U32>(arg1, 864, (arg1 + 800u));
    store<U32>(arg1, 796, 64u);
    store<U32>(arg1, 788, (arg1 + 756u));
    store<U32>(arg1, 752, 64u);
    value13 = arg1 + 488u;
    store<U32>(arg1, 744, value13);
    store<U8>(arg1, 484, 0u);
    store<U8>(arg1, 480, 0u);
    store<U8>(arg1, 476, 0u);
    store<U8>(arg1, 468, 0u);
    store<U64>(arg1, 452, 4ull);
    store<U8>(arg1, 892, 0u);
    store<U64>(arg1, 884, 18446744069414584320ull);
    store<U16>(arg1, 876, 0u);
    store<U32>(arg1, 868, 0u);
    store<U32>(arg1, 792, 0u);
    store<U32>(arg1, 748, 0u);
    store<U32>(arg1, 880, 4u);
    store<U8>(arg1, 916, 1u);
    store<U8>(arg1, 912, 0u);
    store<U8>(arg1, 908, 0u);
    store<U8>(arg1, 904, 0u);
    store<U8>(arg1, 896, 0u);
    word0 = frame;
    word1 = 2147483647u;
    word2 = 0u;
    word3 = 2147483647u;
    word4 = 0u;
    value3 = load<U32>(arg3, 4);
    if (value3) {
        value3 = load<U32>(value3, 28);
        word5 = ((value3 >> 15) ^ (value3 & 32767u)) ^ 2746335955u;
        goto done15;
    }
    word5 = 2746335955u;
done15:;
    word5 = word5 + (U32(load<U8>(arg3, 16)) * 2873u);
    arg3 = urem(word5, 2147483647u);
    arg3 = arg3 ? arg3 : 1u;
    value3 = udiv(arg3, 44488u);
    arg3 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    arg3 = U32(U32(arg3 < value3) ? word3 : word4) + (arg3 - value3);
    value3 = udiv(arg3, 44488u);
    value6 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    value3 = U32(U32(value6 < value3) ? word1 : word2) + (value6 - value3);
    decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(word0, 32, (F32(((decimal1 * 0.20000000000000007) + 0.85))));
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
    store<U32>(arg1, 460, 0u);
    browserhooks395(value12, (frame + 32u));
    store<U8>(frame, 495, 0u);
    browserhooks380(value7, (frame + 495u));
    if (((U32(load<U8>(arg1, 464)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 464, 0u);
    }
    store<U32>(arg1, 452, 4u);
    if (load<U8>(arg1, 476)) {
        value3 = load<U32>(arg1, 468);
        if (!value3) goto done18;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done18;
        indirect371((value3 + 4u));
        freeblock(value3);
    done18:;
        store<U8>(arg1, 476, 0u);
    }
    if (load<U8>(arg1, 484)) {
        value3 = load<U32>(arg1, 480);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 480, 4294967295u);
        }
        store<U8>(arg1, 484, 0u);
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
        value14 = F32(((F64(value6) * 6.283185307179586) * 0.125));
        store<F32>(frame, 32, (F32((((decimal1 * 0.20000000000000007) + 0.85) * F64(cosinef(value14))))));
        arg3 = udiv(value3, 44488u);
        value3 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
        arg3 = udiv(value3, 44488u);
        value8 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value8 < arg3) ? 2147483647u : 0u) + (value8 - arg3);
        decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(frame, 36, (F32((((decimal1 * 0.20000000000000007) + 0.85) * F64(sinef(value14))))));
        recordwriters387(value5);
        browserhooks395(value12, (frame + 32u));
        store<U8>(frame, 495, 1u);
        browserhooks380(value7, (frame + 495u));
        store<U32>(arg1, 456, (load<U32>(arg1, 456) | 1u));
        if (load<U8>(arg1, 476)) {
            value3 = load<U32>(arg1, 468);
            if (!value3) goto done23;
            value8 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value8 - 1u));
            if (value8 != 1u) goto done23;
            indirect371((value3 + 4u));
            freeblock(value3);
        done23:;
            store<U8>(arg1, 476, 0u);
        }
        if (load<U8>(arg1, 484)) {
            value3 = load<U32>(arg1, 480);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 480, 4294967295u);
            }
            store<U8>(arg1, 484, 0u);
        }
        ++value6;
        word0 = value6;
    } while (word0 != 8u);
    arg3 = load<U32>(arg1, 364);
    if (!arg3) goto done26;
    word0 = (arg3 + load<U32>(value7, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done26;
    recordwriters387(value5);
    store<U8>(frame, 32, 5u);
    browserhooks380(value7, (frame + 32u));
done26:;
    if (load<U8>(arg1, 476)) {
        arg3 = load<U32>(arg1, 468);
        if (!arg3) goto done28;
        value7 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value7 - 1u));
        if (value7 != 1u) goto done28;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done28:;
        store<U8>(arg1, 476, 0u);
    }
    if (load<U8>(arg1, 484)) {
        arg3 = load<U32>(arg1, 480);
        if (arg3 != 4294967295u) {
            releasepathid(arg3);
            store<U32>(arg1, 480, 4294967295u);
        }
        store<U8>(arg1, 484, 0u);
    }
    arg3 = frame + 32u;
    browserhooks403(arg3, value5, 0.20000000298023224f, 1u, 1u, 1.0f);
    word0 = owners516(value13, arg3);
    if (!load<U8>(frame, 456)) goto done31;
    arg3 = load<U32>(frame, 452);
    if (arg3 == 4294967295u) goto done31;
    releasepathid(arg3);
    store<U32>(frame, 452, 4294967295u);
done31:;
    if (!load<U8>(frame, 448)) goto done32;
    arg3 = load<U32>(frame, 440);
    if (!arg3) goto done32;
    value7 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value7 - 1u));
    if (value7 != 1u) goto done32;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done32:;
    if (!(U32(load<U8>(frame, 416)) & 1u)) goto done33;
    arg3 = load<U32>(frame, 408);
    if (!arg3) goto done33;
    freeblock(arg3);
done33:;
    if (!(U32(load<U8>(frame, 340)) & 1u)) goto done34;
    arg3 = load<U32>(frame, 332);
    if (!arg3) goto done34;
    freeblock(arg3);
done34:;
    if (!(U32(load<U8>(frame, 296)) & 1u)) goto done14;
    arg3 = load<U32>(frame, 288);
    if (!arg3) goto done14;
    freeblock(arg3);
done14:;
    store<U8>(frame, 14, value9);
    store<U8>(frame, 25, value10);
    store<U8>(frame, 24, value11);
    store<U8>(frame, 26, value9);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(value5);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 448)));
    }
    word0 = frame;
    value26 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done36;
    }
    word1 = 0u;
done36:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value26 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done38;
    }
    word1 = 0u;
done38:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value26 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done40;
    }
    word1 = 0u;
done40:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    arg3 = owners382((arg1 + 488u));
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 876)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 464));
    store<U64>(arg2, 16, load<U64>(frame, 480));
    store<U64>(arg2, 8, load<U64>(frame, 472));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 496);
}

// 原函式 2775
void mathusers2775(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2, word3, word4, word5;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0;
    F64 value21 = 0, value22 = 0, value23 = 0, decimal1, decimal2;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<U64>(value4, 40, load<U64>(arg2, 16));
    store<U64>(value4, 32, load<U64>(arg2, 8));
    store<U64>(value4, 24, load<U64>(arg2, 0));
    value22 = load<F64>(arg2, 168);
    value21 = value22 * 0.5;
    decimal2 = __builtin_wasm_min_f64(value21, 1.0);
    value21 = U32(value21 < 0.0) ? 0.0 : decimal2;
    store<F64>(arg2, 168, value21);
    setopacity(load<U32>(arg2, 228), F32(value21));
    if (!load<U8>(arg3, 12)) {
        value13 = load<F32>(arg1, 56);
        store<U8>(arg2, 48, 1u);
        value15 = load<F32>(arg2, 16);
        value16 = load<F32>(arg2, 0);
        value17 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value15 + ((value16 * 0.0f) + (value17 * 0.0f))));
        value14 = load<F32>(arg2, 20);
        value18 = load<F32>(arg2, 4);
        value19 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value14 + ((value18 * 0.0f) + (value19 * 0.0f))));
        value21 = F64(value13);
        value23 = trigsine(value21);
        value20 = value14 * 0.0f;
        value13 = F32(trigcosine(value21));
        value14 = F32(value23);
        store<F32>(arg2, 12, (value20 + ((value19 * value13) - (value18 * value14))));
        value15 = value15 * 0.0f;
        store<F32>(arg2, 8, (value15 + ((value17 * value13) - (value16 * value14))));
        store<F32>(arg2, 4, (value20 + ((value18 * value13) + (value19 * value14))));
        store<F32>(arg2, 0, (value15 + ((value16 * value13) + (value17 * value14))));
        decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
        store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    }
    value13 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.4000000059604645f;
    value14 = (value13 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done3;
    }
    word0 = 0u;
done3:;
    value9 = word0;
    value14 = (value13 + (F32((F64(U32(load<U8>(arg3, 9))) / 255.0)))) * 255.0f;
    if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value14);
        goto done5;
    }
    word0 = 0u;
done5:;
    value11 = word0;
    value13 = (value13 + (F32((F64(U32(load<U8>(arg3, 8))) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done7;
    }
    word0 = 0u;
done7:;
    value12 = word0;
    value8 = arg1 + 60u;
    if (load<U8>(arg1, 488)) goto done9;
    store<U8>(arg1, 488, 1u);
    store<U32>(arg1, 460, 4294967295u);
    store<U16>(arg1, 448, 0u);
    store<U8>(arg1, 466, 0u);
    store<U16>(arg1, 464, 0u);
    store<U64>(arg1, 440, 137438953472ull);
    store<U32>(arg1, 436, (arg1 + 372u));
    store<U64>(arg1, 364, 274877906944ull);
    value6 = arg1 + 360u;
    store<U32>(value6, 0, (arg1 + 328u));
    store<U64>(arg1, 320, 274877906944ull);
    value10 = arg1 + 316u;
    store<U32>(value10, 0, value8);
    store<U8>(arg1, 484, 0u);
    store<U8>(arg1, 480, 0u);
    store<U8>(arg1, 476, 0u);
    store<U8>(arg1, 468, 0u);
    store<U64>(arg1, 452, 4ull);
    word0 = value4;
    word1 = 2147483647u;
    word2 = 0u;
    word3 = 2147483647u;
    word4 = 0u;
    value3 = load<U32>(arg3, 4);
    if (value3) {
        value3 = load<U32>(value3, 28);
        word5 = ((value3 >> 15) ^ (value3 & 32767u)) ^ 3569595041u;
        goto done10;
    }
    word5 = 3569595041u;
done10:;
    word5 = word5 + (U32(load<U8>(arg3, 16)) * 2873u);
    arg3 = urem(word5, 2147483647u);
    arg3 = arg3 ? arg3 : 1u;
    value3 = udiv(arg3, 44488u);
    arg3 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    arg3 = U32(U32(arg3 < value3) ? word3 : word4) + (arg3 - value3);
    value3 = udiv(arg3, 44488u);
    value5 = ((value3 * 4294922808u) + arg3) * 48271u;
    value3 = value3 * 3399u;
    value3 = U32(U32(value5 < value3) ? word1 : word2) + (value5 - value3);
    decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(word0, 48, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 7.0))));
    arg3 = udiv(value3, 44488u);
    value3 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
    arg3 = udiv(value3, 44488u);
    value5 = ((arg3 * 4294922808u) + value3) * 48271u;
    arg3 = arg3 * 3399u;
    arg3 = U32(U32(value5 < arg3) ? 2147483647u : 0u) + (value5 - arg3);
    decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
    store<F32>(value4, 52, (F32((((decimal1 * 0.20000000000000007) + 0.85) * 0.0))));
    store<U32>(arg1, 460, 0u);
    browserhooks395(value10, (value4 + 48u));
    store<U8>(value4, 63, 0u);
    browserhooks380(value6, (value4 + 63u));
    if (((U32(load<U8>(arg1, 464)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 464, 0u);
    }
    store<U32>(arg1, 452, 4u);
    if (load<U8>(arg1, 476)) {
        value3 = load<U32>(arg1, 468);
        if (!value3) goto done13;
        value5 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value5 - 1u));
        if (value5 != 1u) goto done13;
        indirect371((value3 + 4u));
        freeblock(value3);
    done13:;
        store<U8>(arg1, 476, 0u);
    }
    if (load<U8>(arg1, 484)) {
        value3 = load<U32>(arg1, 480);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 480, 4294967295u);
        }
        store<U8>(arg1, 484, 0u);
    }
    value5 = 1u;
    do {
        value3 = udiv(arg3, 44488u);
        arg3 = (arg3 + (value3 * 4294922808u)) * 48271u;
        value3 = value3 * 3399u;
        arg3 = U32(U32(arg3 < value3) ? 2147483647u : 0u) + (arg3 - value3);
        value3 = udiv(arg3, 44488u);
        value7 = ((value3 * 4294922808u) + arg3) * 48271u;
        value3 = value3 * 3399u;
        value3 = U32(U32(value7 < value3) ? 2147483647u : 0u) + (value7 - value3);
        decimal1 = (((F64((value3 - 1u))) * 2147483646.0) + (F64((arg3 - 1u)))) / 4.6116860098374533e+18;
        value13 = F32(((F64(value5) * 6.283185307179586) / 6.0));
        store<F32>(value4, 48, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((cosinef(value13) * 7.0f)))))));
        arg3 = udiv(value3, 44488u);
        value3 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        value3 = U32(U32(value3 < arg3) ? 2147483647u : 0u) + (value3 - arg3);
        arg3 = udiv(value3, 44488u);
        value7 = ((arg3 * 4294922808u) + value3) * 48271u;
        arg3 = arg3 * 3399u;
        arg3 = U32(U32(value7 < arg3) ? 2147483647u : 0u) + (value7 - arg3);
        decimal1 = (((F64((arg3 - 1u))) * 2147483646.0) + (F64((value3 - 1u)))) / 4.6116860098374533e+18;
        store<F32>(value4, 52, (F32((((decimal1 * 0.20000000000000007) + 0.85) * (F64((sinef(value13) * 7.0f)))))));
        recordwriters387(value8);
        browserhooks395(value10, (value4 + 48u));
        store<U8>(value4, 63, 1u);
        browserhooks380(value6, (value4 + 63u));
        store<U32>(arg1, 456, (load<U32>(arg1, 456) | 1u));
        if (load<U8>(arg1, 476)) {
            value3 = load<U32>(arg1, 468);
            if (!value3) goto done18;
            value7 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value7 - 1u));
            if (value7 != 1u) goto done18;
            indirect371((value3 + 4u));
            freeblock(value3);
        done18:;
            store<U8>(arg1, 476, 0u);
        }
        if (load<U8>(arg1, 484)) {
            value3 = load<U32>(arg1, 480);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(arg1, 480, 4294967295u);
            }
            store<U8>(arg1, 484, 0u);
        }
        ++value5;
        word0 = value5;
    } while (word0 != 6u);
    arg3 = load<U32>(arg1, 364);
    if (!arg3) goto done21;
    word0 = (arg3 + load<U32>(value6, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done21;
    recordwriters387(value8);
    store<U8>(value4, 48, 5u);
    browserhooks380(value6, (value4 + 48u));
done21:;
    if (load<U8>(arg1, 476)) {
        arg3 = load<U32>(arg1, 468);
        if (!arg3) goto done23;
        value6 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value6 - 1u));
        if (value6 != 1u) goto done23;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done23:;
        store<U8>(arg1, 476, 0u);
    }
    if (!load<U8>(arg1, 484)) goto done9;
    arg3 = load<U32>(arg1, 480);
    if (arg3 != 4294967295u) {
        releasepathid(arg3);
        store<U32>(arg1, 480, 4294967295u);
    }
    store<U8>(arg1, 484, 0u);
done9:;
    store<U8>(value4, 14, value9);
    store<U8>(value4, 17, value11);
    store<U8>(value4, 16, value12);
    store<U8>(value4, 18, value9);
    store<U16>(value4, 12, U32(load<U16>(value4, 16)));
    setfillcolor(arg2, (value4 + 12u));
    arg3 = owners382(value8);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 448)));
    }
    decimal2 = __builtin_wasm_min_f64(value22, 1.0);
    value22 = U32(value22 < 0.0) ? 0.0 : decimal2;
    store<F64>(arg2, 168, value22);
    setopacity(load<U32>(arg2, 228), F32(value22));
    store<U64>(arg2, 16, load<U64>(value4, 40));
    store<U64>(arg2, 8, load<U64>(value4, 32));
    store<U64>(arg2, 0, load<U64>(value4, 24));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value4, 64);
}

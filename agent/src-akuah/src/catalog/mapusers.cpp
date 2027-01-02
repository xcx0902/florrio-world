#include "functions.hpp"

// 原函式 1073
U32 mapusers1073(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, F32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 worldbase2;
    U32 copydest2;
    U32 value12 = 0, value13 = 0, value14 = 0, word0, word1, word2;
    U32 copydest;
    U32 word3;
    U32 worldactive2;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 roundedup;
    F32 floored;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, real1, real0;
    F32 real2;
    F64 value25 = 0, value26 = 0, value27 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 time_ms2;
    frame = clientmem::pushframe(256);
    store<F32>(frame, 236, arg6);
    if (load<U8>(arg4, 20)) goto done3;
    switch ((load<U32>(arg4, 0) - 2u)) {
        case 0: goto done5;
        case 1: goto done7;
        case 2: goto done6;
        case 3: goto done4;
        default: goto done3;
    }
done7:;
    store<U8>(frame, 2, 40u);
    store<U8>(frame, 234, 40u);
    store<U16>(frame, 232, 10406u);
    store<U16>(frame, 0, 10406u);
    setfillcolor(arg2, frame);
    arg6 = load<F32>(arg3, 4);
    value15 = load<F32>(arg3, 0);
    applytransform(arg2);
    fillrect(load<U32>(arg2, 228), 0.0f, 0.0f, value15, arg6);
    value7 = 1u;
    goto done2;
done6:;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (U32(load<U8>(6245088u, 0)) <= 1u) {
        value7 = 1u;
        if (!U32(load<U8>((arg1 + 1608u), 0u))) goto done2;
        store<U32>((arg1 + 1592u), 0u, 0u);
        freeblock((load<U32>((arg1 + 1600u), 0u)));
        store<U8>(arg1, 1608, 0u);
        goto done2;
    }
    value10 = arg1 + 1576u;
    if (!U32(load<U8>((arg1 + 1608u), 0u))) {
        store<U64>(value10, 0, 0ull);
        store<U64>(value10, 24, 0ull);
        store<U64>(value10, 16, 0ull);
        store<U64>(value10, 8, 0ull);
        time_ms = clockms();
        arg4 = arg1 + 1584u;
        store<U64>(arg4, 0, 0ull);
        store<F64>(arg1, 1576, time_ms);
        store<U64>((arg1 + 1592u), 0u, 0ull);
        store<U32>((arg1 + 1600u), 0u, 0u);
        store<U8>(arg1, 1608, 1u);
        store<U64>(arg4, 0, load<U64>(arg5, 0));
    }
    value25 = F64((U32(arg6 < 1.0f) ? arg6 : 1.0f));
    decimal0 = value25 * value25;
    value25 = 4150.0 / (F64((U32(arg6 > 1.7999999523162842f) ? arg6 : 1.7999999523162842f)));
    if (U32(value25 < 4294967296.0) & U32(value25 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value25);
        goto done12;
    }
    word1 = 0u;
done12:;
    value25 = decimal0 * F64(word1);
    if (U32(value25 < 4294967296.0) & U32(value25 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value25);
        goto done11;
    }
    word0 = 0u;
done11:;
    value7 = word0;
    value25 = clockms();
    value26 = load<F64>(arg1, 1576);
    value8 = load<U32>((arg1 + 1592u), 0u);
    word1 = value8;
    if (value7 < word1) {
        store<U32>(arg1, 1592, value7);
        value8 = value7;
        goto done15;
    }
    if (value7 <= value8) goto done15;
    do {
        value12 = value8 + 1u;
        arg4 = load<U32>(arg1, 1596);
        word1 = arg4;
        if (value8 < word1) {
            arg4 = load<U32>(arg1, 1600);
            goto done18;
        }
        arg4 = arg4 ? (arg4 << 1) : 2u;
        do {
            value9 = arg4;
            arg4 = value9 << 1;
        } while (value8 >= value9);
        value11 = load<U32>(arg1, 1600);
        arg4 = allocblock((value9 * 28u));
        copydest = copymemory(arg4, value11, (value8 * 28u));
        freeblock(value11);
        store<U32>(arg1, 1600, copydest);
        store<U32>(arg1, 1596, value9);
    done18:;
        arg4 = arg4 + (value8 * 28u);
        store<U64>(arg4, 0, 0ull);
        store<U32>(arg4, 24, 0u);
        store<U64>(arg4, 16, 0ull);
        store<U64>(arg4, 8, 0ull);
        store<U32>(arg1, 1592, value12);
        value15 = owners425(0.0f, 1.0f);
        store<F32>(arg4, 8, owners425(0.0f, 1.0f));
        store<F32>(arg4, 4, value15);
        store<F32>(arg4, 20, owners425(0.0f, 1.0f));
        word0 = arg4;
        value15 = owners425(0.0f, 1.0f);
        value18 = 1.0f - value15;
        value16 = (value15 * 190.0f) + (value18 * 168.0f);
        real1 = value16;
        if (U32(real1 < 4294967296.0f) & U32(value16 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value16);
            goto done21;
        }
        word1 = 0u;
    done21:;
        store<U8>(word0, 2, word1);
        word0 = arg4;
        value16 = (value15 * 226.0f) + (value18 * 201.0f);
        real1 = value16;
        if (U32(real1 < 4294967296.0f) & U32(value16 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value16);
            goto done23;
        }
        word1 = 0u;
    done23:;
        store<U8>(word0, 1, word1);
        word0 = arg4;
        value15 = (value15 * 243.0f) + (value18 * 215.0f);
        if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
            word1 = __builtin_wasm_trunc_u_i32_f32(value15);
            goto done25;
        }
        word1 = 0u;
    done25:;
        store<U8>(word0, 0, word1);
        value15 = owners425(0.0f, 1.0f);
        value18 = owners425(0.0f, 1.0f);
        store<F32>(arg4, 12, (F32(((F64(value15) * 0.5) + 0.5))));
        store<F32>(arg4, 16, (F32(((F64(value18) * 0.5) + 0.5))));
        value15 = owners425(0.0f, 1.0f);
        store<F32>(arg4, 24, (F32(((F64((value15 + value15))) * 3.141592653589793))));
        value8 = load<U32>(arg1, 1592);
        word0 = value8;
    } while (word0 < value7);
done15:;
    if (value8) {
        value25 = value25 - value26;
        value7 = load<U32>((arg1 + 1600u), 0u);
        value8 = value7 + (value8 * 28u);
        real0 = load<F32>(arg5, 4);
        real0 = (-(real0 - (load<F32>((arg1 + 1588u), 0u)))) * arg6;
        value16 = real0 / load<F32>(arg3, 4);
        real0 = load<F32>(arg5, 0);
        real0 = (-(real0 - (load<F32>((arg1 + 1584u), 0u)))) * arg6;
        value17 = real0 / load<F32>(arg3, 0);
        value26 = F64(arg6);
        arg4 = value7;
        do {
            real2 = load<F32>(arg4, 4);
            real2 = real2 + (F32(((F64((F32((value25 * (F64(((F32((F64(load<F32>(arg4, 12)) * 0.002))) * arg6)))))))) / 8.3333)));
            value15 = values905((value17 + real2), 1.0f);
            store<F32>(arg4, 4, value15);
            real2 = load<F32>(arg4, 8);
            real2 = real2 + (F32(((F64((F32((value25 * (F64(((F32((F64(load<F32>(arg4, 16)) * 0.002))) * arg6)))))))) / 8.3333)));
            value18 = values905((value16 + real2), 1.0f);
            store<F32>(arg4, 8, value18);
            if (value15 < 0.0f) {
                store<F32>(arg4, 4, (value15 + 1.0f));
            }
            if (value18 < 0.0f) {
                store<F32>(arg4, 8, (value18 + 1.0f));
            }
            arg4 = arg4 + 28u;
            word0 = arg4;
        } while (word0 != value8);
        store<U64>(arg1, 1584, load<U64>(arg5, 0));
        do {
            value17 = load<F32>(value7, 8);
            value23 = load<F32>(value7, 20);
            value19 = load<F32>(arg3, 0);
            value20 = load<F32>(value7, 4);
            value21 = load<F32>(arg3, 4);
            store<U64>(frame, 32, load<U64>(arg2, 16));
            store<U64>(frame, 24, load<U64>(arg2, 8));
            store<U64>(frame, 16, load<U64>(arg2, 0));
            value22 = load<F32>(arg2, 16);
            value15 = value22 * 0.0f;
            value18 = load<F32>(arg2, 0);
            value16 = load<F32>(arg2, 8);
            arg6 = value15 + (value18 + (value16 * 0.0f));
            store<F32>(arg2, 0, arg6);
            value15 = value15 + (value16 + (value18 * 0.0f));
            store<F32>(arg2, 8, value15);
            real1 = value22;
            value22 = value20 * value19;
            value21 = value17 * value21;
            value20 = real1 + ((value18 * value22) + (value16 * value21));
            store<F32>(arg2, 16, value20);
            value24 = load<F32>(arg2, 20);
            value16 = value24 * 0.0f;
            value17 = load<F32>(arg2, 4);
            value19 = load<F32>(arg2, 12);
            value18 = value16 + (value17 + (value19 * 0.0f));
            store<F32>(arg2, 4, value18);
            value16 = value16 + (value19 + (value17 * 0.0f));
            store<F32>(arg2, 12, value16);
            value17 = value24 + ((value17 * value22) + (value21 * value19));
            store<F32>(arg2, 20, value17);
            value19 = load<F32>(value7, 24);
            store<U8>(arg2, 48, 1u);
            store<F32>(arg2, 20, (value17 + ((value18 * 0.0f) + (value16 * 0.0f))));
            store<F32>(arg2, 16, (value20 + ((arg6 * 0.0f) + (value15 * 0.0f))));
            value25 = F64(value19);
            value27 = trigsine(value25);
            value21 = value17 * 0.0f;
            value17 = F32(trigcosine(value25));
            value19 = F32(value27);
            store<F32>(arg2, 12, (value21 + ((value16 * value17) - (value18 * value19))));
            value20 = value20 * 0.0f;
            store<F32>(arg2, 8, (value20 + ((value15 * value17) - (arg6 * value19))));
            store<F32>(arg2, 4, (value21 + ((value18 * value17) + (value16 * value19))));
            store<F32>(arg2, 0, (value20 + ((arg6 * value17) + (value15 * value19))));
            store<U8>(frame, 6, U32(load<U8>(value7, 2)));
            store<U16>(frame, 4, U32(load<U16>(value7, 0)));
            setfillcolor(arg2, (frame + 4u));
            applytransform(arg2);
            arg6 = F32(((((F64(value23) * 0.8) + 0.2) * 5.0) * value26));
            value15 = arg6 * -0.5f;
            fillrect(load<U32>(arg2, 228), value15, value15, arg6, arg6);
            store<U64>(arg2, 16, load<U64>(frame, 32));
            store<U64>(arg2, 8, load<U64>(frame, 24));
            store<U64>(arg2, 0, load<U64>(frame, 16));
            store<U8>(arg2, 48, 1u);
            value7 = value7 + 28u;
            word0 = value7;
        } while (word0 != value8);
        goto done27;
    }
    store<U64>(arg1, 1584, load<U64>(arg5, 0));
done27:;
    store<F64>(value10, 0, clockms());
    value7 = 1u;
    goto done2;
done5:;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (U32(load<U8>(6245088u, 0)) > 1u) goto done3;
    store<U8>(frame, 10, 168u);
    store<U8>(frame, 226, 168u);
    store<U16>(frame, 224, 24626u);
    store<U16>(frame, 8, 24626u);
    setfillcolor(arg2, (frame + 8u));
    arg6 = load<F32>(arg3, 4);
    value15 = load<F32>(arg3, 0);
    applytransform(arg2);
    fillrect(load<U32>(arg2, 228), 0.0f, 0.0f, value15, arg6);
    value7 = 1u;
    goto done2;
done4:;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (U32(load<U8>(6245088u, 0)) > 1u) goto done3;
    store<U8>(frame, 14, 39u);
    store<U8>(frame, 218, 39u);
    store<U16>(frame, 216, 36684u);
    store<U16>(frame, 12, 36684u);
    setfillcolor(arg2, (frame + 12u));
    arg6 = load<F32>(arg3, 4);
    value15 = load<F32>(arg3, 0);
    applytransform(arg2);
    fillrect(load<U32>(arg2, 228), 0.0f, 0.0f, value15, arg6);
    value7 = 1u;
    goto done2;
done3:;
    value7 = frame + 236u;
    store<U32>(frame, 208, value7);
    store<U32>(frame, 200, value7);
    store<U32>(frame, 192, arg3);
    store<U32>(frame, 188, arg5);
    store<U32>(frame, 184, (frame + 208u));
    store<U32>(frame, 176, arg3);
    store<U32>(frame, 172, arg5);
    store<U32>(frame, 168, (frame + 200u));
    store<U32>(frame, 144, 4556332u);
    store<U32>(frame, 160, (frame + 144u));
    store<U32>(frame, 136, 0u);
    store<U8>(frame, 119, 0u);
    store<U32>(frame, 112, 0u);
    store<U32>(frame, 104, (frame + 112u));
    switch (U32(load<U8>(arg4, 20))) {
        case 0: goto done40;
        case 1: goto done37;
        case 2: goto done39;
        default: goto done38;
    }
done40:;
    store<U32>(frame, 96, 1140850688u);
    store<U32>(frame, 100, 1140850688u);
    word0 = 5324532u;
    switch (load<U32>(arg4, 0)) {
        case 0: goto done47;
        case 1: goto done46;
        case 2: goto done45;
        case 3: goto done41;
        case 4: goto done41;
        case 5: goto done44;
        default: goto done41;
    }
done47:;
    value7 = 0u;
    goto done35;
done46:;
    if (load<U8>(6303200u, 0)) {
        value8 = 6303192u;
        time_ms2 = clockms();
        if (time_ms2 < load<F64>(6303184u, 0)) goto done49;
    }
    if (!clientstate::discoveryinit::get()) {
        clientstate::discoveryinit::set(1u);
    }
    value7 = 0u;
    if (!clientstate::discoveryloaded::get()) {
        strings394();
        clientstate::discoveryloaded::set(1u);
    }
    if (!clientstate::discoveryactive::get()) goto done48;
    value8 = 5661168u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    word1 = worldbase2;
    if (!load<U8>(word1, 12)) goto done49;
    if (!load<U8>(5661296u, 0)) goto done49;
    value7 = 4u;
    decimal1 = load<F64>(5661288u, 0);
    word2 = load<U32>(worldbase2, 1396);
    if (decimal1 > load<F64>(word2, 536)) goto done48;
done49:;
    value7 = load<U32>(value8, 0);
done48:;
    recordwriters480();
    recordwriters480();
    value7 = value7 * 24u;
    store<U32>(5324528u, 0, (load<U32>((value7 + 6474396u), 0u)));
    word1 = load<U32>((value7 + 6474388u), 0u);
    goto done42;
done45:;
    if (!load<U8>(5324544u, 0)) {
        recordwriters547((frame + 88u), 389751u);
        word2 = load<U32>(frame, 88);
        word3 = load<U32>(frame, 92);
        word1 = browserhooks507(5324536u, word2, word3);
        store<U8>(5324544u, 0, 1u);
    }
    store<U32>(5324528u, 0, 5324536u);
    goto done43;
done44:;
    if (!load<U8>(5324556u, 0)) {
        recordwriters547((frame + 80u), 389777u);
        word2 = load<U32>(frame, 80);
        word3 = load<U32>(frame, 84);
        word1 = browserhooks507(5324548u, word2, word3);
        store<U8>(5324556u, 0, 1u);
    }
    store<U32>(5324528u, 0, 5324548u);
done43:;
    word1 = 1u;
done42:;
    store<U32>(word0, 0, word1);
done41:;
    store<U32>(frame, 16, 4556368u);
    value8 = frame + 16u;
    store<U32>(frame, 32, value8);
    store<U32>(frame, 20, (frame + 104u));
    indirect570(value8, (frame + 120u));
    value7 = load<U32>(frame, 32);
    word1 = value7;
    if (value8 == word1) {
        value7 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done55;
    }
    if (!value7) goto done36;
    word0 = load<U32>(value7, 0) + 20u;
done55:;
    value8 = word0;
    word0 = value7;
    word1 = load<U32>(value8, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done36;
done39:;
    value7 = load<U32>(arg4, 0);
    store<F32>(frame, 100, F32(load<U32>(value7, 124)));
    store<F32>(frame, 96, F32(load<U32>(value7, 128)));
    store<U32>(frame, 20, value7);
    store<U32>(frame, 16, 4556404u);
    value8 = frame + 16u;
    store<U32>(frame, 32, value8);
    indirect570(value8, (frame + 120u));
    value7 = load<U32>(frame, 32);
    word1 = value7;
    if (value8 == word1) {
        value7 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done57;
    }
    if (!value7) goto done36;
    word0 = load<U32>(value7, 0) + 20u;
done57:;
    value8 = word0;
    word0 = value7;
    word1 = load<U32>(value8, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done36;
done38:;
    browserhooks413();
    __builtin_trap();
done37:;
    value7 = mapproperties(arg4);
    value8 = load<U32>(arg4, 16);
    store<U8>(frame, 119, U32(!value8));
    store<F32>(frame, 100, F32(load<U32>(value7, 124)));
    store<F32>(frame, 96, F32(load<U32>(value7, 128)));
    store<U32>(frame, 24, value8);
    store<U32>(frame, 20, value7);
    store<U32>(frame, 16, 4556440u);
    store<U32>(frame, 32, (frame + 16u));
    if (load<U32>(frame, 160) == (frame + 144u)) {
        value8 = frame + 240u;
        store<U32>(value8, 0, 4556440u);
        value9 = frame + 16u;
        store<U64>(value8, 4, load<U64>(value9, 4));
        store<U32>(frame, 32, 0u);
        value10 = frame + 144u;
        word0 = value10;
        word1 = value9;
        word2 = load<U32>(frame, 144);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value11 = load<U32>(frame, 160);
        word0 = value11;
        word1 = load<U32>(value11, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(frame, 160, 0u);
        store<U32>(frame, 32, value9);
        word0 = value8;
        word1 = value10;
        word2 = load<U32>(frame, 240);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        word0 = value8;
        word1 = load<U32>(frame, 240);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(frame, 160, value10);
        value8 = load<U32>(frame, 32);
        goto done59;
    }
    value9 = frame + 144u;
    value8 = value9;
    store<U32>(value8, 0, 4556440u);
    store<U64>(value8, 4, load<U64>(frame, 20));
    value8 = load<U32>(frame, 160);
    store<U32>(frame, 32, value8);
    store<U32>(frame, 160, value9);
done59:;
    value9 = arg4 + 16u;
    if ((frame + 16u) == value8) {
        value8 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done62;
    }
    if (value8) {
        word0 = load<U32>(value8, 0) + 20u;
    done62:;
        value10 = word0;
        word0 = value8;
        word1 = load<U32>(value10, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(frame, 24, value9);
    store<U32>(frame, 28, (frame + 104u));
    store<U32>(frame, 20, value7);
    store<U32>(frame, 16, 4556488u);
    value8 = frame + 16u;
    store<U32>(frame, 32, value8);
    indirect570(value8, (frame + 120u));
    value7 = load<U32>(frame, 32);
    word1 = value7;
    if (value8 == word1) {
        value7 = frame + 16u;
        word0 = load<U32>(frame, 16) + 16u;
        goto done64;
    }
    if (!value7) goto done36;
    word0 = load<U32>(value7, 0) + 20u;
done64:;
    value8 = word0;
    word0 = value7;
    word1 = load<U32>(value8, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done36:;
    word0 = frame;
    arg6 = load<F32>(frame, 236);
    value15 = load<F32>(frame, 96);
    value16 = value15 * 0.125f;
    value18 = load<F32>(frame, 100);
    value17 = value18 * 0.125f;
    value16 = __builtin_ceilf((arg6 * (U32(value16 > value17) ? value16 : value17)));
    real1 = value16;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value16);
        goto done66;
    }
    word1 = 2147483648u;
done66:;
    value7 = word1;
    store<U32>(word0, 76, U32(U32(S32(value7) > 1) ? word1 : 1u));
    store<U8>(frame, 75, 0u);
    store<U32>(frame, 36, arg4);
    store<U32>(frame, 32, arg1);
    store<U32>(frame, 64, (frame + 75u));
    store<U32>(frame, 60, (frame + 200u));
    store<U32>(frame, 56, (frame + 208u));
    store<U32>(frame, 52, (frame + 96u));
    store<U32>(frame, 48, (frame + 168u));
    store<U32>(frame, 44, (frame + 100u));
    store<U32>(frame, 40, (frame + 184u));
    store<U32>(frame, 28, (frame + 120u));
    store<U32>(frame, 24, (frame + 144u));
    store<U32>(frame, 20, (frame + 119u));
    store<U32>(frame, 16, (frame + 76u));
    value16 = load<F32>(arg5, 4);
    value25 = F64(load<F32>(arg3, 4));
    decimal1 = value25;
    value25 = value25 * 0.5;
    value17 = __builtin_ceilf(((value16 + ((F32((decimal1 - value25))) / arg6)) / value15));
    real0 = value17;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value17);
        goto done68;
    }
    word0 = 2147483648u;
done68:;
    value8 = word0;
    value17 = load<F32>(arg5, 0);
    value26 = F64(load<F32>(arg3, 0));
    decimal1 = value26;
    value26 = value26 * 0.5;
    roundedup = __builtin_ceilf(((value17 + ((F32((decimal1 - value26))) / arg6)) / value18));
    if (__builtin_fabsf(roundedup) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(roundedup);
        goto done70;
    }
    word0 = 2147483648u;
done70:;
    value9 = word0;
    floored = __builtin_floorf(((value16 + ((F32((0.0 - value25))) / arg6)) / value15));
    if (__builtin_fabsf(floored) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(floored);
        goto done72;
    }
    word0 = 2147483648u;
done72:;
    arg5 = word0;
    arg6 = __builtin_floorf(((value17 + ((F32((0.0 - value26))) / arg6)) / value18));
    if (__builtin_fabsf(arg6) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(arg6);
        goto done74;
    }
    word0 = 2147483648u;
done74:;
    value10 = word0;
    if (!load<U8>(5324558u, 0)) {
        arg3 = clientmem::pushframe(32);
        if (load<U8>(4649513u, 0)) {
            value7 = U32(load<U8>(4649512u, 0));
            goto done78;
        }
        store<U32>(arg3, 0, 0u);
        value7 = browserint(4614619u, 303300u, arg3);
        store<U8>(4649513u, 0, 1u);
        value7 = value7 != 0u;
        store<U8>(4649512u, 0, value7);
    done78:;
        if (!(value7 & 255u)) goto done81;
        strings610((arg3 + 16u), 392819u);
        if (!load<U8>(arg3, 28)) goto done83;
        word0 = load<U32>(arg3, 20);
        value7 = load<U8>(arg3, 27);
        word1 = value7;
        value7 = S32((value7 << 24)) >> (24 & 31);
        if (U32(U32(S32(value7) < 0) ? word0 : word1) == 12u) {
            value12 = comparetextbytes((arg3 + 16u), 374835u, 12u);
            value11 = U32(load<U8>(arg3, 28));
            value7 = U32(load<S8>(arg3, 27));
            if (!value12) goto done82;
            word0 = value11 != 0u;
            goto done84;
        }
        word0 = 1u;
    done84:;
        if (!word0) goto done83;
        if (S32(value7) >= 0) goto done83;
        freeblock(load<U32>(arg3, 16));
    done83:;
        recordwriters381(423822u, 0u);
        word0 = 1u;
        goto done80;
    done82:;
        if (!value11) goto done81;
        if (S32(value7) >= 0) goto done81;
        freeblock(load<U32>(arg3, 16));
    done81:;
        word0 = 0u;
    done80:;
        value7 = word0;
        clientmem::popframe(arg3, 32);
        store<U8>(5324558u, 0, 1u);
        store<U8>(5324557u, 0, value7);
        goto done76;
    }
    value7 = U32(load<U8>(5324557u, 0));
done76:;
    if (value7 & 255u) {
        arg3 = sdiv<S32>((arg5 + value8), 2u);
        value7 = sdiv<S32>((value9 + value10), 2u);
        if (load<F64>(arg2, 168) >= 1.0) {
            value11 = value7 + 1u;
            value12 = S32(value7) < S32(value10);
            if (value12) goto done88;
            if (S32(arg3) < S32(arg5)) goto done88;
            paths784((frame + 16u), arg2, (arg1 + 232u), value10, arg5, value11, (arg3 + 1u));
        done88:;
            value13 = S32(value7) >= S32(value9);
            if (value13) goto done89;
            if (S32(arg3) < S32(arg5)) goto done89;
            paths784((frame + 16u), arg2, (arg1 + 560u), value7, arg5, value9, (arg3 + 1u));
        done89:;
            if (value12) goto done90;
            if (S32(arg3) >= S32(value8)) goto done90;
            paths784((frame + 16u), arg2, (arg1 + 888u), value10, arg3, value11, value8);
        done90:;
            if (value13) goto done85;
            if (S32(arg3) >= S32(value8)) goto done85;
            paths784((frame + 16u), arg2, (arg1 + 1216u), value7, arg3, value9, value8);
            goto done85;
        }
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        value12 = value7 + 1u;
        value11 = paths1072(arg2);
        value13 = S32(value7) < S32(value10);
        if (value13) goto done92;
        if (S32(arg3) < S32(arg5)) goto done92;
        paths784((frame + 16u), value11, (arg1 + 232u), value10, arg5, value12, (arg3 + 1u));
    done92:;
        value14 = S32(value7) >= S32(value9);
        if (value14) goto done93;
        if (S32(arg3) < S32(arg5)) goto done93;
        paths784((frame + 16u), value11, (arg1 + 560u), value7, arg5, value9, (arg3 + 1u));
    done93:;
        if (value13) goto done94;
        if (S32(arg3) >= S32(value8)) goto done94;
        paths784((frame + 16u), value11, (arg1 + 888u), value10, arg3, value12, value8);
    done94:;
        if (value14) goto done95;
        if (S32(arg3) >= S32(value8)) goto done95;
        paths784((frame + 16u), value11, (arg1 + 1216u), value7, arg3, value9, value8);
    done95:;
        if (load<U32>(value11, 228) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            drawcanvasorigin(word0, load<U32>(value11, 228));
            store<F64>(value11, 208, clockms());
        }
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        arg2 = load<U32>(6243820u, 0);
        word0 = arg2;
        arg3 = load<U32>(6243816u, 0);
        arg5 = arg3 + 1u;
        word1 = arg5;
        if (word0 >= word1) {
            value7 = load<U32>(6243824u, 0);
            goto done98;
        }
        value7 = arg2 ? (arg2 << 1) : 16u;
        do {
            arg2 = value7;
            value7 = arg2 << 1;
        } while (arg2 < arg5);
        value8 = load<U32>(6243824u, 0);
        value7 = allocblock((arg2 << 2));
        copydest2 = copymemory(value7, value8, (arg3 << 2));
        freeblock(value8);
        store<U32>(6243824u, 0, copydest2);
        store<U32>(6243820u, 0, arg2);
    done98:;
        store<U32>((value7 + (arg3 << 2)), 0u, value11);
        store<U32>(6243816u, 0, arg5);
        goto done85;
    }
    paths784((frame + 16u), arg2, (arg1 + 232u), value10, arg5, value9, value8);
done85:;
    store<U32>(arg1, 1544, load<U32>(frame, 76));
    arg2 = arg1 + 1548u;
    arg3 = U32(load<U8>(arg4, 20));
    arg5 = load<U8>((arg1 + 1568u), 0u);
    word0 = arg5;
    if (word0 == 255u) {
        if (arg3 == 255u) goto done101;
        goto done102;
    }
    if (arg3 != 255u) goto done102;
    word0 = frame + 240u;
    word1 = arg2;
    word2 = load<U32>(((arg5 << 2) + 4429408u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(arg1, 1568, 255u);
    goto done101;
done102:;
    store<U32>(frame, 240, arg2);
    word0 = frame + 240u;
    word1 = arg2;
    word2 = arg4;
    word3 = load<U32>(((arg3 << 2) + 4429492u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done101:;
    value7 = U32(U32(load<U8>(frame, 75)) != 0u);
    arg2 = load<U32>(frame, 136);
    word0 = arg2;
    if (word0 == (frame + 120u)) {
        arg2 = frame + 120u;
        word0 = load<U32>(frame, 120) + 16u;
        goto done104;
    }
    if (!arg2) goto done35;
    word0 = load<U32>(arg2, 0) + 20u;
done104:;
    arg1 = word0;
    word0 = arg2;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done35:;
    arg2 = load<U32>(frame, 160);
    word0 = arg2;
    if (word0 == (frame + 144u)) {
        arg2 = frame + 144u;
        word0 = load<U32>(frame, 144) + 16u;
        goto done106;
    }
    if (!arg2) goto done2;
    word0 = load<U32>(arg2, 0) + 20u;
done106:;
    arg1 = word0;
    word0 = arg2;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 256);
    return value7;
}

// 原函式 2472
U32 mapusers2472(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value2 = input - 25352u;
    word0 = load<U32>(value2, 0);
    value1 = load<U32>(word0, 1388);
    input = load<U32>(value1, 0);
    word0 = load<U32>(input, 1388);
    value3 = load<U32>(word0, 0);
    if (load<U8>(value3, 3)) {
        word0 = 0u;
        word1 = load<U32>(value3, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    if (!load<U32>(input, 520)) goto done4;
    word0 = load<U32>(input, 528);
    input = load<U32>(word0, 0);
    if (!input) goto done4;
    word0 = 0u;
    word1 = mapproperties((input + 24u));
    if (load<U8>(word1, 135)) goto done2;
    word0 = load<U32>(value2, 0);
    value1 = load<U32>(word0, 1388);
done4:;
    word0 = load<U32>(value1, 0);
    word0 = load<U32>(word0, 1388);
    input = load<U32>(word0, 0);
    if (load<U8>(input, 3)) {
        word0 = 0u;
        word1 = load<U32>(input, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    input = load<U32>(value1, 0);
    if (!load<U8>(input, 3)) {
        return 1u;
    }
    word0 = load<U32>(input, 1388);
    word0 = !(U32(load<U8>(word0, 492)) & 1u);
done2:;
    return word0;
}

// 原函式 2559
U32 mapusers2559() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    U32 worldactive2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value2 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    value0 = load<U32>(value2, 0);
    if (load<U8>(value0, 3)) {
        word0 = load<U32>(value0, 1388);
        if ((U32(load<U8>(word0, 492)) & 1u)) goto done2;
    }
    if (!load<U32>(value0, 520)) goto done4;
    word0 = load<U32>(value0, 528);
    value3 = load<U32>(word0, 0);
    if (!value3) goto done4;
    word0 = mapproperties((value3 + 24u));
    if (load<U8>(word0, 134)) goto done2;
    value0 = load<U32>(value2, 0);
done4:;
    if (!load<U32>(value0, 576)) goto done5;
    word0 = load<U32>(value0, 584);
    value0 = load<U32>(word0, 0);
    if (!value0) goto done5;
    value0 = load<U32>(value0, 12);
    if (!value0) goto done5;
    word0 = load<U32>(value0, 68);
    if ((U32(load<U8>(word0, 28)) & 1u)) goto done2;
done5:;
    value1 = 1u;
done2:;
    return value1;
}

// 原函式 7743
U32 mapusers7743() {
    U32 value0 = 0, value1 = 0, value2 = 0, word0, word1;
    U32 worldactive2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    word0 = load<U32>(word0, 0);
    value1 = load<U32>(word0, 1388);
    value0 = load<U32>(value1, 0);
    if (!load<U32>(value0, 520)) goto done3;
    word0 = load<U32>(value0, 528);
    value2 = load<U32>(word0, 0);
    if (!value2) goto done3;
    word0 = 0u;
    word1 = mapproperties((value2 + 24u));
    if (load<U8>(word1, 136)) goto done2;
    value0 = load<U32>(value1, 0);
done3:;
    if (load<U8>(value0, 3)) {
        word0 = 0u;
        word1 = load<U32>(value0, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    word0 = 1u;
done2:;
    return word0;
}

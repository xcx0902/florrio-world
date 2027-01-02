#include "functions.hpp"

// 原函式 1464
void mobusers1464(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0;
    U32 allocatedblock;
    U32 word1, word2;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 real1;
    frame = clientmem::pushframe(48);
    if (!(!load<U8>(arg2, 52))) goto branch2;
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    arg3 = 0u;
    value14 = load<U32>(arg2, 8);
    if (value14) {
        do {
            if (arg3 <= value5) {
                value3 = arg3 ? (arg3 << 1) : 1u;
                do {
                    arg3 = value3;
                    value3 = arg3 << 1;
                } while (arg3 <= value5);
                allocatedblock = allocblock((arg3 * 40u));
                value3 = copymemory(allocatedblock, value11, (value5 * 40u));
                freeblock(value11);
                value11 = value3;
            }
            value3 = value11 + (value5 * 40u);
            store<U64>(value3, 0, 0ull);
            store<U64>(value3, 32, 0ull);
            store<U64>(value3, 24, 0ull);
            store<U64>(value3, 16, 0ull);
            store<U64>(value3, 8, 0ull);
            value3 = value5 + 1u;
            value5 = value3;
            word0 = value5;
        } while (value3 != value14);
    }
    value15 = load<U32>(arg2, 4);
    value16 = U32(load<U8>(value15, 6));
    word2 = load<U32>(arg2, 0);
    value7 = load<U32>(word2, 0);
    word1 = value15 == value7;
    if (!(value16 ? 0u : word1)) {
        value17 = 4294967295u;
    repeat8:;
        ++value17;
        value8 = value11 + (value17 * 40u);
        store<U64>(value8, 0, load<U64>(frame, 8));
        store<U64>(value8, 8, load<U64>(frame, 16));
        value10 = (value7 + (value9 * 12456u)) + 16u;
        word0 = load<U8>(value10, 0);
        word0 = mobdefinition(word0);
        value5 = load<U8>(word0, 154);
        word0 = value5;
        if (word0 > 7u) goto done10;
        value12 = 1u;
        do {
            value6 = load<U8>(value10, 0);
            value3 = mobdefinition(value6);
            word0 = value3;
            if (!word0) goto done13;
            if (load<U8>(value3, 169)) goto done13;
            if (!load<U8>(value3, 155)) goto done13;
            clientstate::ensurediscovery();
            if (!clientstate::discoveryactive::get()) goto done13;
            value18 = value5 & 255u;
            value19 = value5 << 8;
            if (value6) {
                value6 = (((value6 | value19) << 3) & 2040u) + value18;
                if (((U32(load<U8>(((value6 >> 3) + 5655600u), 0u)) >> ((value6 & 7u) & 31)) & 1u)) goto done12;
            }
            value6 = load<U8>(value3, 170);
            if (!value6) goto done13;
            value3 = value3 + 171u;
            value6 = value3 + value6;
            do {
                value13 = load<U8>(value3, 0);
                if (value13) {
                    value13 = (((value13 | value19) << 3) & 2040u) + value18;
                    if (((U32(load<U8>(((value13 >> 3) + 5655600u), 0u)) >> ((value13 & 7u) & 31)) & 1u)) goto done12;
                }
                ++value3;
                word0 = value3;
            } while (word0 != value6);
        done13:;
            value12 = U32(value5 < 7u);
            ++value5;
            word0 = value5;
        } while (word0 != 8u);
    done12:;
        if (!value12) goto done10;
        word0 = load<U8>(value10, 16);
        word0 = mobdefinition(word0);
        if (load<U8>(word0, 154)) {
            measuregallerytiers((frame + 24u), (value10 + 6152u), (frame + 8u));
            goto done9;
        }
        measuregalleryrows((frame + 24u), (value10 + 32u), (frame + 8u));
        goto done9;
    done10:;
        store<U64>(frame, 40, 0ull);
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 0ull);
    done9:;
        store<U64>(value8, 16, load<U64>(frame, 24));
        store<U64>(value8, 32, load<U64>(frame, 40));
        store<U64>(value8, 24, load<U64>(frame, 32));
        real1 = load<F32>(frame, 12);
        value26 = load<F32>(frame, 28);
        store<F32>(frame, 12, (__builtin_wasm_max_f32((real1 - value26), 0.0f)));
        real1 = load<F32>(frame, 20);
        value27 = load<F32>(frame, 44);
        store<F32>(frame, 20, (__builtin_wasm_max_f32((real1 - value27), 0.0f)));
        value28 = load<F32>(frame, 32);
        value10 = U32(value20 < value28);
        value29 = load<F32>(frame, 40);
        value12 = U32(value21 < value29);
        value30 = load<F32>(frame, 24);
        value6 = U32(value22 < value30);
        value5 = value9 + 1u;
        value31 = load<F32>(frame, 36);
        if (load<U8>(value7, 7)) {
            value3 = value7;
            word0 = value3;
            if (U32(load<U8>(word0, 6)) != value5) {
                value9 = value5;
                goto done20;
            }
            do {
                value8 = load<U32>(value3, 0);
                if (!(!load<U8>(value8, 7))) goto branch25;
                value9 = load<U8>(value3, 4);
                word0 = value9;
                value3 = value8;
                word1 = value3;
            } while (word0 == U32(load<U8>(word1, 6)));
            goto done21;
        branch25:;
            value9 = value5;
            goto done20;
        }
        value3 = (value7 + (value5 << 2)) + 37376u;
        do {
            value7 = load<U32>(value3, 0);
            value3 = value7 + 37376u;
        } while (!load<U8>(value7, 7));
        value9 = 0u;
        goto done20;
    done21:;
        value7 = value3;
    done20:;
        value20 = value10 ? value28 : value20;
        value21 = value12 ? value29 : value21;
        value22 = value6 ? value30 : value22;
        value23 = value23 + value31;
        value24 = value24 + value27;
        value25 = value25 + value26;
        if (value7 != value15) goto repeat8;
        if (value9 != value16) goto repeat8;
    }
    store<F32>(arg2, 36, value24);
    store<F32>(arg2, 32, value21);
    store<F32>(arg2, 28, value23);
    store<F32>(arg2, 24, value20);
    store<F32>(arg2, 20, value25);
    store<F32>(arg2, 16, value22);
    if (load<U8>(arg2, 52)) {
        store<U32>(arg2, 40, 0u);
        freeblock(load<U32>(arg2, 48));
        goto done27;
    }
    store<U8>(arg2, 52, 1u);
done27:;
    store<U32>(arg2, 48, value11);
    store<U32>(arg2, 44, arg3);
    store<U32>(arg2, 40, value14);
branch2:;
    store<U64>(arg1, 0, load<U64>(arg2, 16));
    store<U64>(arg1, 16, load<U64>(arg2, 32));
    store<U64>(arg1, 8, load<U64>(arg2, 24));
    clientmem::popframe(frame, 48);
}

// 原函式 2072
void measuregallerytiers(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 maximum4;
    F32 maximum5;
    F32 maximum6;
    F32 maximum7;
    F32 maximum8;
    F32 maximum9;
    F32 maximum10;
    F32 maximum11;
    F32 maximum12;
    F32 maximum13;
    F32 maximum14;
    F32 maximum15;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 frame = 0, value16 = 0, word0;
    frame = clientmem::pushframe(32);
    value16 = arg2 + 5904u;
    if (load<U8>(arg2, 6288)) goto done2;
    value3 = load<F32>(arg3, 12);
    value5 = load<F32>(arg3, 8);
    value4 = load<F32>(arg3, 4);
    value14 = load<F32>(arg3, 0);
    word0 = load<U8>(arg2, 5160);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 7u) {
        arg3 = load<U16>(arg2, 5176);
        store<U16>(frame, 22, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 22u));
        value7 = 70.0f;
    }
    word0 = load<U8>(arg2, 4424);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 6u) {
        arg3 = load<U16>(arg2, 4440);
        store<U16>(frame, 20, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 20u));
        value6 = 70.0f;
    }
    word0 = load<U8>(arg2, 3688);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 5u) {
        arg3 = load<U16>(arg2, 3704);
        store<U16>(frame, 18, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 18u));
        value9 = 70.0f;
    }
    word0 = load<U8>(arg2, 2952);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 4u) {
        arg3 = load<U16>(arg2, 2968);
        store<U16>(frame, 16, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 16u));
        value8 = 70.0f;
    }
    word0 = load<U8>(arg2, 2216);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 3u) {
        arg3 = load<U16>(arg2, 2232);
        store<U16>(frame, 14, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 14u));
        value11 = 70.0f;
    }
    word0 = load<U8>(arg2, 1480);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 2u) {
        arg3 = load<U16>(arg2, 1496);
        store<U16>(frame, 12, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 12u));
        value10 = 70.0f;
    }
    word0 = load<U8>(arg2, 744);
    word0 = mobdefinition(word0);
    if (U32(load<U8>(word0, 154)) <= 1u) {
        arg3 = load<U16>(arg2, 760);
        store<U16>(frame, 10, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 10u));
        value13 = 70.0f;
    }
    word0 = load<U8>(arg2, 8);
    word0 = mobdefinition(word0);
    if (!load<U8>(word0, 154)) {
        arg3 = load<U16>(arg2, 24);
        store<U16>(frame, 8, arg3);
        store<U16>(frame, 24, arg3);
        word0 = mobvisible((frame + 8u));
        value12 = 70.0f;
    }
    store<U32>(arg2, 6284, 1116471296u);
    store<U32>(arg2, 6276, 1116471296u);
    store<U32>(arg2, 6268, 1116471296u);
    store<F32>(arg2, 6260, value3);
    store<F32>(arg2, 6252, value4);
    store<F32>(arg2, 6244, value12);
    store<F32>(arg2, 6240, value12);
    store<F32>(arg2, 6236, value12);
    store<F32>(arg2, 6232, value12);
    store<F32>(arg2, 6228, value12);
    store<F32>(arg2, 6224, value12);
    store<F32>(arg2, 6220, value3);
    store<F32>(arg2, 6212, value4);
    store<F32>(arg2, 6204, value13);
    store<F32>(arg2, 6200, value13);
    store<F32>(arg2, 6196, value13);
    store<F32>(arg2, 6192, value13);
    store<F32>(arg2, 6188, value13);
    store<F32>(arg2, 6184, value13);
    store<F32>(arg2, 6180, value3);
    store<F32>(arg2, 6172, value4);
    store<F32>(arg2, 6164, value10);
    store<F32>(arg2, 6160, value10);
    store<F32>(arg2, 6156, value10);
    store<F32>(arg2, 6152, value10);
    store<F32>(arg2, 6148, value10);
    store<F32>(arg2, 6144, value10);
    store<F32>(arg2, 6140, value3);
    store<F32>(arg2, 6132, value4);
    store<F32>(arg2, 6124, value11);
    store<F32>(arg2, 6120, value11);
    store<F32>(arg2, 6116, value11);
    store<F32>(arg2, 6112, value11);
    store<F32>(arg2, 6108, value11);
    store<F32>(arg2, 6104, value11);
    store<F32>(arg2, 6100, value3);
    store<F32>(arg2, 6092, value4);
    store<F32>(arg2, 6084, value8);
    store<F32>(arg2, 6080, value8);
    store<F32>(arg2, 6076, value8);
    store<F32>(arg2, 6072, value8);
    store<F32>(arg2, 6068, value8);
    store<F32>(arg2, 6064, value8);
    store<F32>(arg2, 6060, value3);
    store<F32>(arg2, 6052, value4);
    store<F32>(arg2, 6044, value9);
    store<F32>(arg2, 6040, value9);
    store<F32>(arg2, 6036, value9);
    store<F32>(arg2, 6032, value9);
    store<F32>(arg2, 6028, value9);
    store<F32>(arg2, 6024, value9);
    store<F32>(arg2, 6020, value3);
    store<F32>(arg2, 6012, value4);
    store<F32>(arg2, 6004, value6);
    store<F32>(arg2, 6000, value6);
    store<F32>(arg2, 5996, value6);
    store<F32>(arg2, 5992, value6);
    store<F32>(arg2, 5988, value6);
    store<F32>(arg2, 5984, value6);
    store<F32>(arg2, 5980, value3);
    store<F32>(arg2, 5972, value4);
    store<F32>(arg2, 5964, value7);
    store<F32>(arg2, 5960, value7);
    store<F32>(arg2, 5956, value7);
    store<F32>(arg2, 5952, value7);
    store<F32>(arg2, 5948, value7);
    store<F32>(arg2, 5944, value7);
    store<F32>(arg2, 5940, value3);
    store<F32>(arg2, 5936, value5);
    store<F32>(arg2, 5932, value4);
    store<F32>(arg2, 5928, value14);
    maximum = __builtin_wasm_max_f32((value5 - value7), 0.0f);
    store<F32>(arg2, 5976, maximum);
    maximum2 = __builtin_wasm_max_f32((value14 - value7), 0.0f);
    store<F32>(arg2, 5968, maximum2);
    maximum3 = __builtin_wasm_max_f32((maximum - value6), 0.0f);
    store<F32>(arg2, 6016, maximum3);
    maximum4 = __builtin_wasm_max_f32((maximum2 - value6), 0.0f);
    store<F32>(arg2, 6008, maximum4);
    maximum5 = __builtin_wasm_max_f32((maximum3 - value9), 0.0f);
    store<F32>(arg2, 6056, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 - value9), 0.0f);
    store<F32>(arg2, 6048, maximum6);
    maximum7 = __builtin_wasm_max_f32((maximum5 - value8), 0.0f);
    store<F32>(arg2, 6096, maximum7);
    maximum8 = __builtin_wasm_max_f32((maximum6 - value8), 0.0f);
    store<F32>(arg2, 6088, maximum8);
    maximum9 = __builtin_wasm_max_f32((maximum7 - value11), 0.0f);
    store<F32>(arg2, 6136, maximum9);
    maximum10 = __builtin_wasm_max_f32((maximum8 - value11), 0.0f);
    store<F32>(arg2, 6128, maximum10);
    maximum11 = __builtin_wasm_max_f32((maximum9 - value10), 0.0f);
    store<F32>(arg2, 6176, maximum11);
    maximum12 = __builtin_wasm_max_f32((maximum10 - value10), 0.0f);
    store<F32>(arg2, 6168, maximum12);
    maximum13 = __builtin_wasm_max_f32((maximum11 - value13), 0.0f);
    store<F32>(arg2, 6216, maximum13);
    value5 = __builtin_wasm_max_f32((maximum12 - value13), 0.0f);
    store<F32>(arg2, 6208, value5);
    maximum14 = __builtin_wasm_max_f32((maximum13 - value12), 0.0f);
    store<F32>(arg2, 6280, maximum14);
    maximum15 = __builtin_wasm_max_f32((value5 - value12), 0.0f);
    store<F32>(arg2, 6272, maximum15);
    store<F32>(arg2, 6264, maximum15);
    store<F32>(arg2, 6256, maximum14);
    store<F32>(arg2, 6248, maximum15);
    value5 = U32(value7 > 0.0f) ? value7 : 0.0f;
    value5 = U32(value5 < value6) ? value6 : value5;
    value5 = U32(value5 < value9) ? value9 : value5;
    value5 = U32(value5 < value8) ? value8 : value5;
    value5 = U32(value5 < value11) ? value11 : value5;
    value5 = U32(value5 < value10) ? value10 : value5;
    value5 = U32(value5 < value13) ? value13 : value5;
    value5 = __builtin_wasm_max_f32((U32(value5 < value12) ? value12 : value5), 70.0f);
    store<F32>(arg2, 5924, value5);
    value6 = (((((((value7 + 0.0f) + value6) + value9) + value8) + value11) + value10) + value13) + value12;
    store<F32>(arg2, 5920, (value6 + maximum14));
    store<F32>(arg2, 5916, value5);
    value6 = value6 + maximum15;
    store<F32>(arg2, 5912, value6);
    store<F32>(arg2, 5908, value5);
    store<F32>(arg2, 5904, value6);
    if (load<U8>(arg2, 6288)) goto done2;
    store<U8>(arg2, 6288, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value16, 0));
    store<U64>(arg1, 16, load<U64>(value16, 16));
    store<U64>(arg1, 8, load<U64>(value16, 8));
    clientmem::popframe(frame, 32);
}

// 原函式 2560
void mobusers2560() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, wide0;
    store<U64>(5582752u, 0, 0ull);
    store<U32>(5582748u, 0, 4436080u);
    store<U32>(5582768u, 0, 0u);
    store<U32>(5582760u, 0, 0u);
    value5 = 1u;
repeat2:;
    value10 = mobdefinition((value5 & 255u));
    value4 = load<U32>(value10, 0);
    value1 = textlength(value4);
    word0 = value1;
    if (word0 < 4u) {
        value3 = value4;
        value0 = value1;
        value2 = value0;
        word0 = value2;
        goto done3;
    }
    value2 = value1 - 4u;
    word0 = value2;
    if (word0 & 4u) {
        value0 = value1;
        word0 = value4;
        goto done5;
    }
    value0 = load<U32>(value4, 0) * 1540483477u;
    value0 = (((value0 >> 24) ^ value0) * 1540483477u) ^ (value1 * 1540483477u);
    value1 = value2;
    word0 = value4 + 4u;
done5:;
    value3 = word0;
    if (value2 < 4u) goto done3;
    do {
        value2 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value3, 0) * 1540483477u;
        value0 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value0 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value1 = value1 - 8u;
        value2 = value1;
        word0 = value2;
    } while (value1 > 3u);
done3:;
    switch ((value2 - 1u)) {
        case 0: goto done9;
        case 1: goto done10;
        case 2: goto done11;
        default: goto done8;
    }
done11:;
    value0 = (U32(load<U8>(value3, 2)) << 16) ^ value0;
done10:;
    value0 = (U32(load<U8>(value3, 1)) << 8) ^ value0;
done9:;
    value0 = (value0 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done8:;
    value1 = ((value0 >> 13) ^ value0) * 1540483477u;
    value12 = (U64(((value1 >> 15) ^ value1))) * 3432918353ull;
    value12 = (value12 >> (32ull & 63)) ^ value12;
    value14 = (value12 & 127ull) * 72340172838076673ull;
    value7 = U32(value12);
    value3 = value7 >> 7;
    value8 = 0u;
    value9 = load<U32>(5582752u, 0);
    value1 = load<U32>(5582748u, 0);
    value6 = load<U32>(5582760u, 0);
repeat14:;
    value3 = value3 & value6;
    value13 = load<U64>((value1 + value3), 0u);
    value12 = value13 ^ value14;
    value11 = ((value12 ^ 18446744073709551615ull) & (value12 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!value11) goto done16;
    value2 = textlength(value4);
    word0 = value2;
    if (!word0) {
        do {
            value0 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + value3) & value6;
            if ((load<U64>((value9 + (value0 * 12u)), 0u)) < 4294967296ull) goto done15;
            value11 = (value11 - 1ull) & value11;
            wide0 = value11;
        } while (!U32(!wide0));
        goto done16;
    }
    do {
        value0 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + value3) & value6;
        value12 = load<U64>((value9 + (value0 * 12u)), 0u);
        if ((U32((value12 >> (32ull & 63)))) == value2) {
            if (!comparebytes(U32(value12), value4, value2)) goto done15;
        }
        value11 = (value11 - 1ull) & value11;
        wide0 = value11;
    } while (wide0 != 0ull);
done16:;
    word0 = ((value13 & ((value13 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value8 = value8 + 8u;
        value3 = value8 + value3;
        goto repeat14;
    done15:;
        if (value0 != 4294967295u) goto done12;
    }
    value2 = claimsliceslot(5582748u, value7);
    value0 = load<U32>(5582752u, 0) + (value2 * 12u);
    value1 = load<U32>(value10, 0);
    store<U32>(value0, 0, value1);
    value1 = textlength(value1);
    store<U8>(value0, 8, value5);
    store<U32>(value0, 4, value1);
    value0 = value7 & 127u;
    store<U8>((value2 + load<U32>(5582748u, 0)), 0u, value0);
    word0 = load<U32>(5582748u, 0);
    value1 = load<U32>(5582760u, 0);
    store<U8>((word0 + ((value1 & (value2 - 8u)) + (value1 & 7u))), 1u, value0);
done12:;
    ++value5;
    word0 = value5;
    if (word0 != 85u) goto repeat2;
}

// 原函式 4983
void mobusers4983(U32 arg1, U32 arg2) {
    U32 word0, word2;
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 4);
    if (!load<U32>(word0, 0)) {
        arg1 = load<U32>(arg1, 0) + 8u;
        word0 = load<U8>(arg2, 0);
        arg2 = mobdefinition(word0);
        if (arg2) {
            word0 = arg1;
            arg1 = load<U32>(arg2, 0);
            word2 = textlength(arg1);
            word0 = indirect412(word0, arg1, word2);
            return;
        }
        word0 = indirect412(arg1, 395079u, 4u);
        return;
    }
    recordwriters381(394851u, 0u);
}

// 原函式 5004
void mobusers5004(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1, word2;
    U64 value4 = 0;
    value3 = load<U32>(arg1, 0);
    value2 = load<U32>(value3, 4);
    arg1 = load<U32>(value2, 8);
    value3 = load<U32>(value3, 0);
    value2 = load<U32>(value2, 0);
    if (!value2) {
        recordwriters381(394929u, 0u);
    }
    value4 = load<U64>(arg1, 0);
    arg1 = U32(value4);
    switch (((U32((value4 >> (32ull & 63)))) - 4u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done4;
        default: goto done3;
    }
done5:;
    if (comparebytes(arg1, 394618u, 4u)) goto done3;
    if (value2 == 1u) {
        value2 = value3 + 8u;
        word0 = load<U8>(arg2, 0);
        arg1 = mobdefinition(word0);
        if (arg1) {
            arg1 = load<U32>(arg1, 0);
            word2 = textlength(arg1);
            word0 = indirect412(value2, arg1, word2);
            return;
        }
        word0 = indirect412(value2, 395079u, 4u);
        return;
    }
    recordwriters381(394851u, 0u);
    return;
done4:;
    if (comparebytes(arg1, 363337u, 6u)) goto done3;
    arg1 = 1u;
    if (value2 == 1u) {
        value2 = 418247u;
        word0 = value3 + 8u;
        arg2 = load<U8>(arg2, 1);
        if (arg2 <= 9u) {
            arg2 = arg2 << 2;
            arg1 = load<U32>((arg2 + 4559492u), 0u);
            word1 = load<U32>((arg2 + 4559452u), 0u);
            goto done9;
        }
        word1 = 418247u;
    done9:;
        word0 = indirect412(word0, word1, arg1);
        return;
    }
    recordwriters381(394851u, 0u);
done3:;
}

// 原函式 5450
void mobusers5450(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1, word5;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 real1, real2, real3, real4;
    U64 value26 = 0, wide1;
    F64 value27 = 0, value28 = 0, decimal0, decimal2;
    F64 roundedup;
    F64 maximum;
    F64 magnitude;
    frame = clientmem::pushframe(80);
    value16 = load<F32>(arg5, 0);
    value20 = load<F32>(arg4, 0);
    value17 = load<F32>(arg3, 0);
    arg6 = load<U32>(arg2, 0);
    if (!load<U8>(6553248u, 0)) {
        arg5 = 6492048u;
        do {
            store<U8>(arg5, 31, 0u);
            store<U8>(arg5, 8, 0u);
            store<U8>(arg5, 4, 0u);
            store<U8>(arg5, 0, 0u);
            store<U64>(arg5, 40, 4719772410523796111ull);
            store<U32>(arg5, 32, 16777215u);
            store<U8>(arg5, 20, 0u);
            store<U64>(arg5, 48, 4607182418800017408ull);
            store<U8>(arg5, 16, 0u);
            store<U64>((arg5 + 64u), 0u, 0ull);
            store<U16>(arg5, 36, 0u);
            store<U64>(arg5, 56, 11038065950720ull);
            arg5 = arg5 + 72u;
            word0 = arg5;
        } while (word0 != 6553248u);
        store<U8>(6553248u, 0, 1u);
    }
    arg3 = load<U8>(arg1, 8);
    arg4 = load<U8>(arg1, 9);
    value9 = (arg3 * 720u) + (arg4 * 72u);
    arg5 = value9 + 6492096u;
    arg2 = value9 + 6492048u;
    word0 = load<U32>((value9 + 6492072u), 0u);
    value7 = load<U8>((value9 + 6492079u), 0u);
    word0 = !U32(U32(S32(S8(value7)) < 0) ? word0 : value7);
    if (word0) goto done5;
    decimal0 = load<F64>(arg5, 0);
    if (decimal0 != load<F64>(arg1, 16)) goto done5;
    value7 = (arg3 * 720u) + (arg4 * 72u);
    word0 = load<U32>((value7 + 6492104u), 0u);
    if (word0 != load<U32>(arg1, 24)) goto done5;
    word0 = load<U8>((value7 + 6492108u), 0u);
    if (word0 != U32(load<U8>(arg1, 28))) goto done5;
    value8 = (arg3 * 720u) + (arg4 * 72u);
    word0 = load<U8>((value8 + 6492109u), 0u);
    if (word0 != U32(load<U8>(arg1, 29))) goto done5;
    value7 = U32(load<U8>(arg1, 31));
    value8 = load<U8>((value8 + 6492111u), 0u);
    word0 = value8;
    if (!word0) goto done7;
    if (!value7) goto done7;
    word0 = load<U8>((((arg3 * 720u) + (arg4 * 72u)) + 6492110u), 0u);
    if (!(word0 == U32(load<U8>(arg1, 30)))) {
        goto done5;
    done7:;
        if (U32(value8 != 0u) ^ U32(value7 != 0u)) goto done5;
    }
    word0 = load<U8>((((arg3 * 720u) + (arg4 * 72u)) + 6492112u), 0u);
    if (word0 == U32(load<U8>(arg1, 32))) goto done4;
done5:;
    store<U8>(arg5, 16, U32(load<U8>(arg1, 32)));
    store<U64>(arg5, 8, load<U64>(arg1, 24));
    store<U64>(arg5, 0, load<U64>(arg1, 16));
    word0 = load<U8>(arg1, 8);
    value7 = mobdefinition(word0);
    value12 = load<U8>(arg1, 9);
    value11 = load<U8>(arg1, 32);
    arg3 = (value7 + (value12 << 5)) + (value11 << 4);
    value8 = arg3;
    word0 = value8;
    if (load<U8>(arg3, 192)) {
        value26 = load<U64>(value8, 184);
        goto done8;
    }
    arg4 = load<U8>(value7, 8);
    if (!arg4) goto branch10;
    arg3 = value7 + 16u;
    value13 = arg3 + (arg4 << 4);
repeat11:;
    arg5 = 0u;
    arg4 = load<U8>(arg3, 0);
    word0 = arg4;
    if (!word0) goto done12;
repeat13:;
    arg4 = arg4 & 255u;
    word0 = arg4;
    if (!word0) goto done14;
    initpetals();
    if (arg4 > 118u) goto done14;
    arg4 = (arg4 * 40u) + 5716262u;
    initpetals();
    if (!value11) goto done15;
    if ((U32(load<U8>(arg4, 0)) & 63u)) goto done15;
    arg4 = 5721018u;
    if (load<U8>(5721020u, 0)) goto done15;
    store<U8>(5721020u, 0, 1u);
    store<U16>(5721018u, 0, 32u);
done15:;
    if (!((U32(load<U8>((arg4 + (arg5 >> 3)), 0u)) >> ((arg5 & 7u) & 31)) & 1u)) goto done14;
    store<U8>(frame, 32, value11);
    store<U64>(frame, 24, 11038065950720ull);
    store<U64>(frame, 16, 4607182418800017408ull);
    arg4 = U32(load<U8>(value7, 4));
    value10 = U32(load<U8>(arg3, 0));
    store<U8>(frame, 9, arg5);
    store<U8>(frame, 8, value10);
    value28 = load<F64>(arg3, 8);
    store<U16>(frame, 6, U32(load<U16>(frame, 8)));
    value28 = dropchance(arg4, value12, (frame + 16u), (frame + 6u), value28);
    if (value28 == 0.0) goto done14;
    value26 = 0ull;
    arg4 = load<U8>(arg3, 0);
    value10 = arg4 - 94u;
    word0 = value10;
    if (((1u << (value10 & 31)) & 16794625u) ? U32(word0 <= 24u) : 0u) goto done16;
    switch ((arg4 - 1u)) {
        case 0: goto done16;
        case 1: goto done17;
        case 2: goto done17;
        case 3: goto done16;
        default: goto done17;
    }
done17:;
    if ((arg5 & 255u) > 7u) goto done16;
    value26 = load<U64>(((arg5 << 3) + 443216u), 0u);
done16:;
    value27 = (value28 * F64(S64(value26))) + value27;
done14:;
    ++arg5;
    word0 = arg5;
    if (word0 == 10u) goto done12;
    arg4 = U32(load<U8>(arg3, 0));
    goto repeat13;
done12:;
    arg3 = arg3 + 16u;
    word0 = arg3;
    if (word0 != value13) goto repeat11;
branch10:;
    store<U8>(value8, 192, 1u);
    word0 = value8;
    roundedup = __builtin_ceil((value27 * 0.2));
    maximum = __builtin_wasm_max_f64(roundedup, 1.0);
    magnitude = __builtin_fabs(maximum);
    if (magnitude < 9.223372036854776e+18) {
        wide1 = __builtin_wasm_trunc_s_i64_f64(maximum);
        goto done18;
    }
    wide1 = 9223372036854775808ull;
done18:;
    value26 = wide1;
    store<U64>(word0, 184, wide1);
done8:;
    arg3 = value9 + 6492068u;
    arg4 = frame + 16u;
    decimal2 = load<F64>(arg1, 16);
    localization637(arg4, 64u, (decimal2 * (F64(S64((value26 * (U64(S32((load<U32>(arg1, 24) + 1u))))))))));
    arg1 = textlength(arg4);
    word1 = load<U32>(arg2, 24);
    arg4 = load<U8>(arg2, 31);
    word0 = arg1 == U32(U32(S32(S8(arg4)) < 0) ? word1 : arg4);
    if (!(!word0)) {
        if (!(comparetextbytes(arg3, (frame + 16u), arg1))) goto done4;
    }
    if (load<U8>(arg2, 4)) {
        store<U8>(arg2, 4, 0u);
    }
    if (load<U8>(arg2, 16)) {
        store<U8>(arg2, 16, 0u);
    }
    assignterminatedtext(arg3, (frame + 16u));
done4:;
    store<U64>(frame, 32, load<U64>(arg6, 16));
    store<U64>(frame, 24, load<U64>(arg6, 8));
    store<U64>(frame, 16, load<U64>(arg6, 0));
    store<U8>(arg6, 48, 1u);
    value15 = load<F32>(arg6, 16);
    value14 = load<F32>(arg6, 0);
    value23 = value17 + value16;
    value17 = (value23 + -5.0f) + -7.5f;
    value18 = (value20 + 7.5f) + 4.0f;
    value16 = load<F32>(arg6, 8);
    value19 = value15 + ((value14 * value17) + (value18 * value16));
    value21 = value19 * 0.0f;
    value15 = value15 * 0.0f;
    value22 = value15 + (value14 + (value16 * 0.0f));
    value14 = value15 + ((value14 * 0.0f) + value16);
    value16 = value14 * 0.0f;
    store<F32>(arg6, 0, (value21 + ((value22 * 10.5f) + value16)));
    value15 = value22 * 0.0f;
    store<F32>(arg6, 8, (value21 + (value15 + (value14 * 10.5f))));
    store<F32>(arg6, 16, (value19 + (value15 + value16)));
    value15 = load<F32>(arg6, 20);
    value14 = load<F32>(arg6, 4);
    value16 = load<F32>(arg6, 12);
    value17 = value15 + ((value14 * value17) + (value18 * value16));
    value18 = value17 * 0.0f;
    value15 = value15 * 0.0f;
    value19 = value15 + (value14 + (value16 * 0.0f));
    value14 = value15 + ((value14 * 0.0f) + value16);
    value16 = value14 * 0.0f;
    store<F32>(arg6, 4, (value18 + ((value19 * 10.5f) + value16)));
    value15 = value19 * 0.0f;
    store<F32>(arg6, 12, (value18 + (value15 + (value14 * 10.5f))));
    store<F32>(arg6, 20, (value17 + (value15 + value16)));
    store<U8>(frame, 4, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 2, 65535u);
    setfillcolor(arg6, (frame + 2u));
    store<U8>(arg6, 48, 1u);
    value17 = load<F32>(arg6, 20);
    value14 = load<F32>(arg6, 4);
    value15 = load<F32>(arg6, 12);
    store<F32>(arg6, 20, (value17 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value18 = load<F32>(arg6, 16);
    value16 = load<F32>(arg6, 0);
    value19 = load<F32>(arg6, 8);
    store<F32>(arg6, 16, (value18 + ((value16 * 0.0f) + (value19 * 0.0f))));
    value17 = value17 * 0.0f;
    value15 = value15 * 0.7071067690849304f;
    store<F32>(arg6, 12, (value17 + ((value14 * -0.7071067690849304f) + value15)));
    value18 = value18 * 0.0f;
    value19 = value19 * 0.7071067690849304f;
    store<F32>(arg6, 8, (value18 + ((value16 * -0.7071067690849304f) + value19)));
    store<F32>(arg6, 4, (value17 + ((value14 * 0.7071067690849304f) + value15)));
    store<F32>(arg6, 0, (value18 + ((value16 * 0.7071067690849304f) + value19)));
    applytransform(arg6);
    fillrect(load<U32>(arg6, 228), -0.5f, -0.5f, 1.0f, 1.0f);
    store<U64>(arg6, 16, load<U64>(frame, 32));
    store<U64>(arg6, 8, load<U64>(frame, 24));
    store<U64>(arg6, 0, load<U64>(frame, 16));
    store<U8>(arg6, 48, 1u);
    value18 = paths389(arg2);
    value19 = load<F32>(arg2, 40);
    value21 = load<F32>(arg2, 44);
    store<U64>(frame, 32, load<U64>(arg6, 16));
    store<U64>(frame, 24, load<U64>(arg6, 8));
    store<U64>(frame, 16, load<U64>(arg6, 0));
    store<U8>(arg6, 48, 1u);
    value22 = load<F32>(arg6, 16);
    value17 = value22 * 0.0f;
    value14 = load<F32>(arg6, 0);
    value16 = load<F32>(arg6, 8);
    store<F32>(arg6, 0, (value17 + (value14 + (value16 * 0.0f))));
    store<F32>(arg6, 8, (value17 + (value16 + (value14 * 0.0f))));
    value24 = load<F32>(arg6, 20);
    value25 = value24 * 0.0f;
    value17 = load<F32>(arg6, 4);
    value15 = load<F32>(arg6, 12);
    store<F32>(arg6, 4, (value25 + (value17 + (value15 * 0.0f))));
    store<F32>(arg6, 12, (value25 + (value15 + (value17 * 0.0f))));
    word0 = arg6;
    real1 = value22;
    real2 = value14;
    real3 = value23;
    real4 = value18;
    value14 = value21 * value19;
    value14 = value14 + value14;
    if (__builtin_fabsf(value14) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done23;
    }
    word5 = 2147483648u;
done23:;
    value14 = ((real3 - (real4 + (F32(S32((word5 << 1)))))) + -15.0f) + -5.0f;
    store<F32>(word0, 16, (real1 + ((real2 * value14) + (value20 * value16))));
    store<F32>(arg6, 20, (value24 + ((value17 * value14) + (value20 * value15))));
    paths401(arg2, arg6);
    store<U64>(arg6, 16, load<U64>(frame, 32));
    store<U64>(arg6, 8, load<U64>(frame, 24));
    store<U64>(arg6, 0, load<U64>(frame, 16));
    store<U8>(arg6, 48, 1u);
    clientmem::popframe(frame, 80);
}

// 原函式 5460
void mobusers5460(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    frame = clientmem::pushframe(32);
    word0 = load<U8>(arg3, 0);
    arg3 = mobdefinition(word0);
    store<U32>(frame, 0, 3u);
    arg2 = newblock(12u);
    store<U8>(arg2, 2, 0u);
    store<U16>(arg2, 0, 25197u);
    store<U8>(arg2, 11, 2u);
    store<U32>(frame, 8, arg2);
    if (arg3) {
        word0 = load<U32>(arg3, 0);
        goto done2;
    }
    word0 = 395079u;
done2:;
    value5 = word0;
    value4 = textlength(word0);
    store<U32>(frame, 16, 3u);
    arg2 = newblock(12u);
    if (value4 < 4294967280u) {
        value6 = frame + 16u;
        if (value4 >= 11u) {
            value7 = (value4 + 16u) & 4294967280u;
            arg3 = newblock(value7);
            store<U32>(arg2, 8, (value7 | 2147483648u));
            store<U32>(arg2, 0, arg3);
            store<U32>(arg2, 4, value4);
            goto done5;
        }
        store<U8>(arg2, 11, value4);
        arg3 = arg2;
        if (value4) {
        done5:;
            word0 = copymemory(arg3, value5, value4);
        }
        store<U8>((arg3 + value4), 0u, 0u);
        store<U32>(frame, 24, arg2);
        browserhooks984(arg1, (U64(frame) | 8589934592ull));
        word0 = owners420(value6);
        word0 = owners420(frame);
        clientmem::popframe(frame, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5461
void mobusers5461(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 allocatedblock;
    frame = clientmem::pushframe(48);
    value5 = load<U16>(arg3, 0);
    arg2 = mobdefinition((value5 & 255u));
    store<U32>(frame, 0, 3u);
    arg3 = newblock(12u);
    store<U16>(arg3, 0, 109u);
    store<U8>(arg3, 11, 1u);
    store<U32>(frame, 8, arg3);
    if (arg2) {
        word0 = load<U32>(arg2, 0);
        goto done2;
    }
    word0 = 395079u;
done2:;
    value6 = word0;
    value4 = textlength(word0);
    store<U32>(frame, 16, 3u);
    arg3 = newblock(12u);
    if (value4 < 4294967280u) {
        value5 = value5 >> 8;
        if (value4 >= 11u) {
            value7 = (value4 + 16u) & 4294967280u;
            arg2 = newblock(value7);
            store<U32>(arg3, 8, (value7 | 2147483648u));
            store<U32>(arg3, 0, arg2);
            store<U32>(arg3, 4, value4);
            goto done5;
        }
        store<U8>(arg3, 11, value4);
        arg2 = arg3;
        if (value4) {
        done5:;
            word0 = copymemory(arg2, value6, value4);
        }
        value6 = frame + 16u;
        store<U8>((arg2 + value4), 0u, 0u);
        store<U32>(frame, 24, arg3);
        if (value5 > 9u) {
            arg3 = 1u;
            word0 = 418247u;
            goto done7;
        }
        arg2 = value5 << 2;
        arg3 = load<U32>((arg2 + 4559492u), 0u);
        word0 = load<U32>((arg2 + 4559452u), 0u);
    done7:;
        arg2 = word0;
        store<U32>(frame, 32, 3u);
        allocatedblock = newblock(12u);
        store<U8>(allocatedblock, 11, arg3);
        arg2 = copymemory(allocatedblock, arg2, arg3);
        store<U8>((arg2 + arg3), 0u, 0u);
        store<U32>(frame, 40, arg2);
        browserhooks984(arg1, (U64(frame) | 12884901888ull));
        word0 = owners420((frame + 32u));
        word0 = owners420(value6);
        word0 = owners420(frame);
        clientmem::popframe(frame, 48);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

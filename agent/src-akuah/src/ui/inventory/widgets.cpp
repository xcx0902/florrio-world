#include "functions.hpp"

// 原函式 1457
void widgets1457(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1, word2;
    U32 allocatedblock;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, real0, real1;
    frame = clientmem::pushframe(32);
    if (!(!load<U8>(arg2, 56))) goto branch2;
    value27 = load<F32>(arg3, 12);
    value29 = load<F32>(arg3, 8);
    value28 = load<F32>(arg3, 4);
    value30 = load<F32>(arg3, 0);
    store<U32>(arg2, 60, 0u);
    value18 = load<U32>(arg2, 8);
    if (value18) {
        do {
            if (value3 >= value13) {
                value6 = value13 ? (value13 << 1) : 1u;
                do {
                    value13 = value6;
                    value6 = value13 << 1;
                } while (value3 >= value13);
                allocatedblock = allocblock((value13 * 40u));
                copydest = copymemory(allocatedblock, value14, (value3 * 40u));
                freeblock(value14);
                value14 = copydest;
            }
            value6 = value14 + (value3 * 40u);
            store<U64>(value6, 0, 0ull);
            store<U64>(value6, 32, 0ull);
            store<U64>(value6, 24, 0ull);
            store<U64>(value6, 16, 0ull);
            store<U64>(value6, 8, 0ull);
            ++value3;
            word0 = value3;
        } while (word0 != value18);
    }
    value15 = load<U32>(arg2, 4);
    value16 = U32(load<U8>(value15, 6));
    word2 = load<U32>(arg2, 0);
    value6 = load<U32>(word2, 0);
    word1 = value15 == value6;
    if ((value16 ? 0u : word1)) goto done7;
    value19 = arg2 + 64u;
repeat8:;
    value11 = value17;
    value23 = 0.0f;
    value22 = 0.0f;
repeat11:;
    value24 = value22;
    value9 = value14 + (value11 * 40u);
    store<F32>(value9, 12, value27);
    store<F32>(value9, 8, value29);
    store<F32>(value9, 4, value28);
    store<F32>(value9, 0, value30);
    value4 = value6 + (value8 * 9536u);
    word0 = load<U8>(value4, 16);
    value3 = showkind(word0);
    value10 = load<U16>(value4, 24);
    store<U16>(frame, 22, value10);
    store<U16>(frame, 24, value10);
    value21 = value3 ? 70.0f : 0.0f;
    value12 = value4 + 8u;
    if (!(matchessearch((frame + 22u)))) goto done13;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done13;
    value5 = value10 >> 8;
    value3 = load<U32>((((value5 + ((value10 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done13;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value10, value5))) > 0)) {
    done13:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value4, 976);
    store<U16>(frame, 20, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 20u)))) goto done17;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done17;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done17;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done17:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 1920);
    store<U16>(frame, 18, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 18u)))) goto done21;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done21;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done21;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done21:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 2872);
    store<U16>(frame, 16, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 16u)))) goto done25;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done25;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done25;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done25:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 3824);
    store<U16>(frame, 14, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 14u)))) goto done29;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done29;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done29;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done29:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 4776);
    store<U16>(frame, 12, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 12u)))) goto done33;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done33;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done33;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done33:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 5728);
    store<U16>(frame, 10, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 10u)))) goto done37;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done37;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done37;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done37:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 6680);
    store<U16>(frame, 8, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 8u)))) goto done41;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done41;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done41;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done41:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 7632);
    store<U16>(frame, 6, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    if (!(matchessearch((frame + 6u)))) goto done45;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done45;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word0 = value3;
    if (S32(word0) <= 0) goto done45;
    real0 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done45:;
        real0 = 0.0f;
    }
    value22 = real0;
    value4 = load<U16>(value12, 8584);
    store<U16>(frame, 4, value4);
    store<U16>(frame, 24, value4);
    value21 = U32(value21 < value22) ? value22 : value21;
    word0 = value9;
    if (!(matchessearch((frame + 4u)))) goto done49;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done49;
    value5 = value4 >> 8;
    value3 = load<U32>((((value5 + ((value4 & 255u) * 10u)) << 2) + 5650824u), 0u);
    word1 = value3;
    if (S32(word1) <= 0) goto done49;
    real1 = 7e+01f;
    if (!(S32((value3 - equippedcount(value4, value5))) > 0)) {
    done49:;
        real1 = 0.0f;
    }
    value22 = real1;
    value21 = U32(value21 < value22) ? real1 : value21;
    store<F32>(word0, 16, value21);
    store<F32>(value9, 36, value21);
    store<F32>(value9, 32, value21);
    store<F32>(value9, 28, value21);
    store<F32>(value9, 24, value21);
    store<F32>(value9, 20, value21);
    value3 = value11 == value17;
    value22 = value24 + (value3 ? value21 : (value21 + 0.0f));
    if (value3) goto done52;
    if (!U32(value22 > load<F32>(arg3, 0))) goto done52;
    value4 = value11 - 1u;
    if (load<U8>(value6, 7)) {
        value10 = value8 - 1u;
        value3 = value6;
        if (S32(value8) > 0) {
            value5 = value6;
            goto done9;
        }
        do {
            value5 = load<U32>(value3, 0);
            if (!(!load<U8>(value5, 7))) goto branch56;
            value8 = value3;
            value3 = value5;
            value8 = load<U8>(value8, 4);
            word0 = value8;
        } while (!word0);
        goto done10;
    branch56:;
        value5 = value6;
        goto done9;
    }
    value5 = load<U32>(((value6 + (value8 << 2)) + 28616u), 0u);
    if (!load<U8>(value5, 7)) {
        do {
            word0 = (value5 + (U32(load<U8>(value5, 6)) << 2)) + 28616u;
            value5 = load<U32>(word0, 0);
            word0 = value5;
        } while (!load<U8>(word0, 7));
    }
    value10 = U32(load<U8>(value5, 6)) - 1u;
    goto done9;
done52:;
    value10 = U32(value21 > value23);
    value5 = value8 + 1u;
    if (load<U8>(value6, 7)) {
        value3 = value6;
        word0 = value3;
        if (U32(load<U8>(word0, 6)) != value5) {
            value8 = value5;
            goto done59;
        }
        do {
            value4 = load<U32>(value3, 0);
            if (!(!load<U8>(value4, 7))) goto branch64;
            value8 = load<U8>(value3, 4);
            word0 = value8;
            value3 = value4;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done60;
    branch64:;
        value8 = value5;
        goto done59;
    }
    value3 = (value6 + (value5 << 2)) + 28616u;
    do {
        value6 = load<U32>(value3, 0);
        value3 = value6 + 28616u;
    } while (!load<U8>(value6, 7));
    value8 = 0u;
    goto done59;
done60:;
    value6 = value3;
done59:;
    value23 = value10 ? value21 : value23;
    ++value11;
    if (value6 != value15) goto repeat11;
    if (value8 != value16) goto repeat11;
    value10 = value16;
    value5 = value15;
    value4 = value11;
    value24 = value22;
    goto done9;
done10:;
    value10 = value8 - 1u;
done9:;
    value3 = load<U32>(value19, 0);
    word0 = value3;
    value20 = load<U32>(arg2, 60);
    value9 = value20 + 1u;
    if (word0 >= value9) {
        value3 = load<U32>(arg2, 68);
        goto done66;
    }
    value3 = value3 ? (value3 << 1) : 4u;
    do {
        value6 = value3;
        value3 = value6 << 1;
    } while (value6 < value9);
    value12 = load<U32>(arg2, 68);
    value3 = allocblock((value6 << 4));
    copydest2 = copymemory(value3, value12, (value20 << 4));
    freeblock(value12);
    store<U32>(arg2, 68, copydest2);
    store<U32>(value19, 0, value6);
done66:;
    value3 = value3 + (value20 << 4);
    store<F32>(value3, 12, value23);
    store<F32>(value3, 8, value24);
    store<U32>(value3, 4, value11);
    store<U32>(value3, 0, value17);
    store<U32>(arg2, 60, value9);
    value25 = U32(value24 > value25) ? value24 : value25;
    value26 = value26 + value23;
    if (U32(value5 == value15) & U32(value10 == value16)) goto done7;
    value24 = value27 - value23;
    value22 = value28 - value23;
    value11 = value10 + 1u;
    if (load<U8>(value5, 7)) {
        value3 = value5;
        word1 = value3;
        if (value11 != U32(load<U8>(word1, 6))) goto done70;
        do {
            value6 = load<U32>(value3, 0);
            if (load<U8>(value6, 7)) goto done70;
            value8 = load<U8>(value3, 4);
            word0 = value8;
            value3 = value6;
            word1 = value3;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done69;
    }
    value3 = (value5 + (value11 << 2)) + 28616u;
    do {
        value6 = load<U32>(value3, 0);
        value3 = value6 + 28616u;
    } while (!load<U8>(value6, 7));
    value8 = 0u;
    goto done69;
done70:;
    value8 = value11;
    value6 = value5;
done69:;
    value27 = __builtin_wasm_max_f32(value24, 0.0f);
    value28 = __builtin_wasm_max_f32(value22, 0.0f);
    value17 = value4 + 1u;
    if (value6 != value15) goto repeat8;
    if (value8 != value16) goto repeat8;
done7:;
    store<F32>(arg2, 40, value26);
    store<F32>(arg2, 36, value25);
    store<F32>(arg2, 32, value26);
    store<F32>(arg2, 28, value25);
    store<F32>(arg2, 24, value26);
    store<F32>(arg2, 20, value25);
    if (load<U8>(arg2, 56)) {
        store<U32>(arg2, 44, 0u);
        freeblock(load<U32>(arg2, 52));
        goto done74;
    }
    store<U8>(arg2, 56, 1u);
done74:;
    store<U32>(arg2, 52, value14);
    store<U32>(arg2, 48, value13);
    store<U32>(arg2, 44, value18);
branch2:;
    store<U64>(arg1, 0, load<U64>(arg2, 20));
    store<U64>(arg1, 16, load<U64>(arg2, 36));
    store<U64>(arg1, 8, load<U64>(arg2, 28));
    clientmem::popframe(frame, 32);
}

// 原函式 2051
void widgets2051(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, real0, real1;
    frame = clientmem::pushframe(112);
    if (load<U8>(arg2, 252)) goto done2;
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    store<U64>(frame, 80, load<U64>(arg3, 8));
    store<U64>(frame, 72, load<U64>(arg3, 0));
    word0 = load<U8>(arg2, 0);
    if (!(!showtier(word0))) {
        real0 = load<F32>(frame, 64) + -20.0f;
        value8 = __builtin_wasm_max_f32(real0, 0.0f) + 20.0f;
        real0 = load<F32>(frame, 56) + -20.0f;
        value7 = __builtin_wasm_max_f32(real0, 0.0f) + 20.0f;
        value5 = 25.0f;
    }
    real1 = load<F32>(frame, 68) - value5;
    store<F32>(frame, 68, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 32, load<U64>(value4, 0));
    real1 = load<F32>(frame, 60) - value5;
    store<F32>(frame, 60, __builtin_wasm_max_f32(real1, 0.0f));
    store<U64>(frame, 24, load<U64>(frame, 56));
    owners2049((frame + 88u), (arg2 + 68u), (frame + 56u));
    store<U64>(frame, 16, load<U64>(frame, 104));
    store<U64>(frame, 8, load<U64>(frame, 96));
    store<U64>(frame, 48, load<U64>(frame, 80));
    store<U64>(frame, 0, load<U64>(frame, 88));
    store<U64>(frame, 40, load<U64>(frame, 72));
    value9 = load<F32>(frame, 96);
    value6 = load<F32>(frame, 104);
    value10 = load<F32>(frame, 88);
    value12 = load<F32>(frame, 92);
    value13 = load<F32>(frame, 100);
    value11 = value5 + 0.0f;
    store<F32>(arg2, 168, (value11 + load<F32>(frame, 108)));
    value14 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 164, (U32(value6 > value14) ? value6 : value14));
    store<F32>(arg2, 160, (value11 + value13));
    value6 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 156, (U32(value6 < value9) ? value9 : value6));
    store<F32>(arg2, 152, (value11 + value12));
    store<F32>(arg2, 148, (U32(value6 < value10) ? value10 : value6));
    arg3 = U32(load<U8>(arg2, 252));
    store<U64>(arg2, 172, load<U64>(frame, 40));
    store<U64>(arg2, 180, load<U64>(frame, 48));
    store<F32>(arg2, 208, value5);
    store<F32>(arg2, 204, value8);
    store<F32>(arg2, 200, value5);
    store<F32>(arg2, 196, value7);
    store<F32>(arg2, 192, value5);
    store<F32>(arg2, 188, value7);
    store<U64>(arg2, 212, load<U64>(frame, 24));
    store<U64>(arg2, 220, load<U64>(frame, 32));
    store<U64>(arg2, 228, load<U64>(frame, 0));
    store<U64>(arg2, 236, load<U64>(frame, 8));
    store<U64>(arg2, 244, load<U64>(frame, 16));
    if (arg3) goto done2;
    store<U8>(arg2, 252, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 148));
    store<U64>(arg1, 16, load<U64>(arg2, 164));
    store<U64>(arg1, 8, load<U64>(arg2, 156));
    clientmem::popframe(frame, 112);
}

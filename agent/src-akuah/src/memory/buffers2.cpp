#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2122
void buffers2122(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, real0, real1;
    frame = clientmem::pushframe(224);
    value6 = load<U32>(arg1, 8);
    value3 = load<U32>(arg1, 0);
    value4 = load<U32>(value3, 0) + 1u;
    store<U32>(value3, 0, value4);
    value7 = load<U32>(arg1, 4);
    value5 = value7 + (value4 * 40u);
    value3 = value5;
    word0 = value3;
    switch ((load<U32>(value6, 260) - 1u)) {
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
    value13 = real0;
    value3 = load<U32>(arg1, 16);
    store<U32>(frame, 160, load<U32>(value3, 40));
    store<U64>(frame, 152, load<U64>(value3, 32));
    store<U64>(frame, 144, load<U64>(value3, 24));
    store<U64>(frame, 136, load<U64>(value3, 16));
    store<U64>(frame, 128, load<U64>(value3, 8));
    store<U64>(frame, 120, load<U64>(value3, 0));
    value14 = load<F32>(value3, 48);
    value9 = load<F32>(value3, 44);
    value6 = load<U32>(value3, 60);
    store<U64>(frame, 128, load<U64>(value5, 32));
    store<U64>(frame, 120, load<U64>(value5, 24));
    value7 = value7 + (value4 * 40u);
    value10 = load<F32>((value7 + 44u), 0u);
    value11 = load<F32>(value5, 24);
    value4 = load<U32>(arg1, 20);
    value15 = load<F32>(value4, 0);
    value12 = load<F32>(value5, 28);
    store<U32>(frame, 40, load<U32>(frame, 160));
    store<U64>(frame, 32, load<U64>(frame, 152));
    store<U64>(frame, 24, load<U64>(frame, 144));
    store<U64>(frame, 16, load<U64>(frame, 136));
    store<U64>(frame, 8, load<U64>(frame, 128));
    store<U32>(frame, 60, value6);
    value9 = value13 + value9;
    store<F32>(frame, 44, value9);
    store<U64>(frame, 0, load<U64>(frame, 120));
    value12 = U32(value10 < value12) ? value10 : value12;
    store<F32>(frame, 56, value12);
    value10 = value14 + value15;
    store<F32>(frame, 48, value10);
    value8 = U32(value8 < value11) ? value8 : value11;
    store<F32>(frame, 52, value8);
    value11 = load<F32>(frame, 28);
    real0 = value11;
    if (real0 > (value9 + value8)) goto done6;
    if ((value11 + load<F32>(frame, 36)) < value9) goto done6;
    value8 = load<F32>(frame, 32);
    real0 = value8;
    if (real0 > (value10 + value12)) goto done6;
    if ((value8 + load<F32>(frame, 40)) < value10) goto done6;
    value8 = load<F32>(value4, 0);
    value3 = load<U32>(value3, 24);
    store<U8>(value3, 48, 1u);
    value14 = load<F32>(value3, 16);
    value10 = load<F32>(value3, 0);
    value11 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value14 + ((value10 * value13) + (value8 * value11))));
    value15 = load<F32>(value3, 20);
    value16 = value15 * 0.0f;
    value12 = load<F32>(value3, 4);
    value9 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value16 + ((value12 * 0.0f) + value9)));
    value14 = value14 * 0.0f;
    store<F32>(value3, 8, (value14 + (value11 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value14 + (value10 + (value11 * 0.0f))));
    store<F32>(value3, 20, (value15 + ((value12 * value13) + (value8 * value9))));
    store<F32>(value3, 4, (value16 + (value12 + (value9 * 0.0f))));
    value5 = arg2 + 20u;
    if (load<U8>(arg2, 124)) goto done7;
    store<U64>(frame, 136, 0ull);
    store<U64>(frame, 128, 0ull);
    store<U64>(frame, 120, 0ull);
    store<U64>(frame, 72, load<U64>(frame, 8));
    store<U64>(frame, 64, load<U64>(frame, 0));
    store<U32>(frame, 116, 4294967295u);
    value3 = frame + 120u;
    store<U32>(frame, 108, value3);
    store<U32>(frame, 104, (frame + 64u));
    store<U32>(frame, 100, value3);
    store<U32>(frame, 96, (frame + 116u));
    recordwriters2118((frame + 96u));
    word0 = copymemory(value5, value3, 104u);
    if (load<U8>(arg2, 124)) goto done7;
    store<U8>(arg2, 124, 1u);
done7:;
    value3 = load<U32>(frame, 24);
    store<U64>(frame, 128, (load<U64>((value3 + 8u), 0u)));
    store<U64>(frame, 136, load<U64>(value3, 16));
    store<U64>(frame, 120, load<U64>(value3, 0));
    store<F32>(frame, 96, load<F32>(arg2, 24));
    store<U32>(frame, 116, 0u);
    store<U32>(frame, 92, 4294967295u);
    store<U32>(frame, 72, arg2);
    store<U32>(frame, 68, value5);
    store<U32>(frame, 84, (frame + 116u));
    store<U32>(frame, 80, frame);
    store<U32>(frame, 76, (frame + 96u));
    store<U32>(frame, 64, (frame + 92u));
    value4 = frame + 64u;
    recordwriters2117(value4, arg2);
    recordwriters2117(value4, (arg2 + 7u));
    store<U64>(value3, 16, load<U64>(frame, 136));
    store<U64>(value3, 8, load<U64>(frame, 128));
    store<U64>(value3, 0, load<U64>(frame, 120));
    store<U8>(value3, 48, 1u);
    word0 = load<U32>(arg1, 20);
    value8 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value9 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value14 = -value13;
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value10 * value14) - (value8 * value13))));
    value15 = load<F32>(arg2, 20);
    value16 = value15 * 0.0f;
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value16 + ((value11 * 0.0f) + value12)));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + (value13 + (value10 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value10 + (value13 * 0.0f))));
    store<F32>(arg2, 20, (value15 + ((value11 * value14) - (value12 * value8))));
    store<F32>(arg2, 4, (value16 + (value11 + (value12 * 0.0f))));
    value4 = load<U32>(arg1, 20);
done6:;
    real1 = load<F32>(value7, 44);
    store<F32>(value4, 0, (real1 + load<F32>(value4, 0)));
    clientmem::popframe(frame, 224);
}

// 原函式 2123
void buffers2123(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0;
    frame = clientmem::pushframe(144);
    value3 = load<U32>(arg1, 0);
    store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
    if (load<U8>(arg2, 368)) goto done2;
    value3 = load<U32>(arg1, 4);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(value3, 8));
    store<U64>(frame, 24, load<U64>(value3, 0));
    store<U32>(frame, 20, 4294967295u);
    value3 = frame + 40u;
    store<U32>(frame, 12, value3);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value3);
    store<U32>(frame, 0, (frame + 20u));
    buffers1198(frame, arg2);
    buffers1198(frame, (arg2 + 128u));
    word0 = copymemory((arg2 + 264u), value3, 104u);
    if (load<U8>(arg2, 368)) goto done2;
    store<U8>(arg2, 368, 1u);
done2:;
    value4 = load<F32>(arg2, 264);
    value5 = load<F32>(arg2, 268);
    value6 = load<F32>(arg2, 272);
    value7 = load<F32>(arg2, 276);
    value8 = load<F32>(arg2, 280);
    word0 = load<U32>(arg1, 8);
    word1 = load<U32>(arg1, 0);
    value3 = word0 + (load<U32>(word1, 0) * 24u);
    value9 = load<F32>(arg2, 284);
    store<F32>(value3, 44, value9);
    store<F32>(value3, 40, value8);
    store<F32>(value3, 36, value7);
    store<F32>(value3, 32, value6);
    store<F32>(value3, 28, value5);
    store<F32>(value3, 24, value4);
    arg1 = load<U32>(arg1, 12);
    value10 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value4 > value10) ? value4 : value10));
    value4 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value4 < value8) ? value8 : value4));
    value4 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value4 < value6) ? value6 : value4));
    value4 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value4 < value5) ? value5 : value4));
    value4 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value4 < value9) ? value9 : value4));
    value4 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value4 < value7) ? value7 : value4));
    clientmem::popframe(frame, 144);
}

// 原函式 2125
void buffers2125(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real1, real2;
    U32 frame = 0, value11 = 0, value12 = 0, value13 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(96);
    value11 = load<U32>(arg1, 0);
    value12 = load<U32>(value11, 0);
    word0 = value12;
    value12 = load<U32>(value12, 0) + 1u;
    store<U32>(word0, 0, value12);
    value12 = load<U32>(value11, 4) + (value12 * 40u);
    value13 = load<U32>(value11, 8);
    store<U64>(value12, 32, load<U64>(value13, 8));
    store<U64>(value12, 24, load<U64>(value13, 0));
    value4 = paths389(arg2);
    value5 = load<F32>(arg2, 40);
    word0 = load<U32>(value11, 4);
    word1 = load<U32>(value11, 0);
    value12 = word0 + (load<U32>(word1, 0) * 40u);
    value7 = load<F32>(arg2, 44);
    value6 = F32((F64(value7) * 1.4));
    store<F32>(value12, 60, value6);
    store<F32>(value12, 52, value6);
    store<F32>(value12, 44, value6);
    word0 = value12;
    real1 = value4;
    value5 = value7 * value5;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value4);
    store<F32>(value12, 48, value4);
    store<F32>(value12, 40, value4);
    arg2 = load<U32>(value11, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value6));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value6));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value6));
    value5 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value4 > value5) ? value4 : value5));
    arg2 = load<U32>(value11, 8);
    real1 = load<F32>(arg2, 4) - value6;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value6;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value11 = load<U32>(arg1, 0);
    arg2 = load<U32>(value11, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value11, 4) + (arg2 * 40u);
    value12 = load<U32>(value11, 8);
    store<U64>(arg2, 32, load<U64>(value12, 8));
    store<U64>(arg2, 24, load<U64>(value12, 0));
    value4 = paths389(arg3);
    value5 = load<F32>(arg3, 40);
    word0 = load<U32>(value11, 4);
    word1 = load<U32>(value11, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value7 = load<F32>(arg3, 44);
    value6 = F32((F64(value7) * 1.4));
    store<F32>(arg2, 60, value6);
    store<F32>(arg2, 52, value6);
    store<F32>(arg2, 44, value6);
    word0 = arg2;
    real1 = value4;
    value5 = value7 * value5;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done4;
    }
    word2 = 2147483648u;
done4:;
    value4 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value4);
    store<F32>(arg2, 48, value4);
    store<F32>(arg2, 40, value4);
    arg2 = load<U32>(value11, 12);
    store<F32>(arg2, 4, (load<F32>(arg2, 4) + value6));
    store<F32>(arg2, 20, (load<F32>(arg2, 20) + value6));
    store<F32>(arg2, 12, (load<F32>(arg2, 12) + value6));
    value5 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value4 > value5) ? value4 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value4 > value5) ? value4 : value5));
    arg2 = load<U32>(value11, 8);
    real1 = load<F32>(arg2, 4) - value6;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value6;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(arg2, 4) + (arg1 * 40u);
    arg3 = load<U32>(arg2, 8);
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    if (load<U8>(arg4, 464)) goto done6;
    arg1 = load<U32>(arg2, 8);
    store<U32>(frame, 20, 0u);
    store<U32>(frame, 4, arg1);
    arg1 = frame + 24u;
    store<U32>(frame, 12, arg1);
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 0, (frame + 20u));
    value4 = load<F32>(arg4, 0);
    value6 = load<F32>(arg4, 4);
    store<F32>(frame, 68, value6);
    store<F32>((frame + 64u), 0u, value4);
    store<F32>(frame, 60, value6);
    store<F32>(frame, 56, value4);
    store<F32>(frame, 52, value6);
    store<F32>(frame, 48, value4);
    value4 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(frame, 40, value4);
    store<F32>(frame, 24, value4);
    store<F32>(frame, 32, value4);
    value4 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(frame, 44, value4);
    store<F32>(frame, 28, value4);
    store<F32>(frame, 36, value4);
    buffers2123(frame, (arg4 + 8u));
    word0 = copymemory((arg4 + 392u), arg1, 72u);
    if (load<U8>(arg4, 464)) goto done6;
    store<U8>(arg4, 464, 1u);
done6:;
    value4 = load<F32>(arg4, 392);
    value6 = load<F32>(arg4, 396);
    value5 = load<F32>(arg4, 400);
    value8 = load<F32>(arg4, 404);
    value7 = load<F32>(arg4, 408);
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value9 = load<F32>(arg4, 412);
    store<F32>(arg1, 60, value9);
    store<F32>(arg1, 56, value7);
    store<F32>(arg1, 52, value8);
    store<F32>(arg1, 48, value5);
    store<F32>(arg1, 44, value6);
    store<F32>(arg1, 40, value4);
    arg1 = load<U32>(arg2, 12);
    store<F32>(arg1, 4, (value6 + load<F32>(arg1, 4)));
    store<F32>(arg1, 20, (value9 + load<F32>(arg1, 20)));
    store<F32>(arg1, 12, (value8 + load<F32>(arg1, 12)));
    value8 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, (U32(value4 > value8) ? value4 : value8));
    value4 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, (U32(value4 < value7) ? value7 : value4));
    value4 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (U32(value4 < value5) ? value5 : value4));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) - value6;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value9;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 96);
}

// 原函式 2126
void buffers2126(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, real1;
    F32 maximum;
    F32 maximum2;
    frame = clientmem::pushframe(208);
    value4 = arg2 + 1936u;
    if (load<U8>(arg2, 2040)) goto done2;
    value5 = load<F32>(arg3, 8);
    value9 = load<F32>(arg3, 12);
    value10 = load<F32>(arg3, 4);
    value6 = load<F32>(arg3, 0);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    if (load<U8>(arg2, 720)) goto done3;
    store<U64>(frame, 72, 0ull);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<F32>(frame, 52, __builtin_wasm_max_f32(value9, 0.0f));
    store<F32>(frame, 48, (__builtin_wasm_max_f32((value5 + -40.0f), 0.0f)));
    store<F32>(frame, 44, __builtin_wasm_max_f32(value10, 0.0f));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value6 + -40.0f), 0.0f)));
    store<U32>(frame, 36, 4294967295u);
    arg3 = frame + 56u;
    store<U32>(frame, 28, arg3);
    store<U32>(frame, 24, (frame + 40u));
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 36u));
    store<U32>(frame, 200, (frame + 16u));
    buffers2125((frame + 200u), (arg2 + 4u), (arg2 + 52u), (arg2 + 100u));
    word0 = copymemory((arg2 + 576u), arg3, 144u);
    if (load<U8>(arg2, 720)) goto done3;
    store<U8>(arg2, 720, 1u);
done3:;
    value11 = load<F32>(arg2, 584);
    value13 = load<F32>(arg2, 588);
    value17 = load<F32>(arg2, 592);
    value7 = load<F32>(arg2, 580);
    value8 = load<F32>(arg2, 596);
    value18 = load<F32>(arg2, 576);
    store<F32>(frame, 48, (__builtin_wasm_max_f32((value5 + -20.0f), 0.0f)));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    real1 = value9;
    value9 = value8 + 0.0f;
    maximum = __builtin_wasm_max_f32((real1 - value9), 0.0f);
    store<F32>(frame, 52, (__builtin_wasm_max_f32((maximum + -20.0f), 0.0f)));
    real1 = value10;
    value10 = value7 + 0.0f;
    maximum2 = __builtin_wasm_max_f32((real1 - value10), 0.0f);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((maximum2 + -20.0f), 0.0f)));
    buffers1041((frame + 56u), (arg2 + 736u), (frame + 40u));
    value12 = load<F32>(frame, 56);
    value14 = load<F32>(frame, 60);
    value8 = load<F32>(frame, 64);
    value15 = load<F32>(frame, 68);
    value7 = load<F32>(frame, 72);
    value16 = load<F32>(frame, 76);
    store<U64>((arg2 + 1968u), 0u, load<U64>(frame, 8));
    store<U64>(arg2, 1960, load<U64>(frame, 0));
    value16 = value16 + 20.0f;
    store<F32>(arg2, 2036, value16);
    value7 = value7 + 20.0f;
    store<F32>(arg2, 2032, value7);
    value15 = value15 + 20.0f;
    store<F32>(arg2, 2028, value15);
    value8 = value8 + 20.0f;
    store<F32>(arg2, 2024, value8);
    value14 = value14 + 20.0f;
    store<F32>(arg2, 2020, value14);
    value12 = value12 + 20.0f;
    store<F32>(arg2, 2016, value12);
    store<F32>(arg2, 2012, maximum);
    store<F32>(arg2, 2008, value5);
    store<F32>(arg2, 2004, maximum2);
    store<F32>(arg2, 2000, value6);
    store<F32>(arg2, 1996, value9);
    value5 = value17 + 40.0f;
    store<F32>(arg2, 1992, value5);
    value13 = value13 + 0.0f;
    store<F32>(arg2, 1988, value13);
    value6 = value11 + 40.0f;
    store<F32>(arg2, 1984, value6);
    store<F32>(arg2, 1980, value10);
    value11 = value18 + 40.0f;
    store<F32>(arg2, 1976, value11);
    store<F32>(arg2, 1956, (value9 + value16));
    value5 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(arg2, 1952, (U32(value5 < value7) ? value7 : value5));
    store<F32>(arg2, 1948, (value13 + value15));
    value5 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 1944, (U32(value5 < value8) ? value8 : value5));
    store<F32>(arg2, 1940, (value10 + value14));
    value5 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(arg2, 1936, (U32(value5 < value12) ? value12 : value5));
    if (load<U8>(arg2, 2040)) goto done2;
    store<U8>(arg2, 2040, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 208);
}

// 原函式 2145
void buffers2145(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    store<U32>(arg1, 16, load<U32>(arg2, 16));
    store<U8>(arg1, 56, U32(load<U8>(arg2, 56)));
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U32>(arg1, 68, load<U32>(arg2, 68));
    store<U64>(arg1, 60, load<U64>(arg2, 60));
    store<U32>(arg2, 68, 0u);
    store<U64>(arg2, 60, 0ull);
    store<U64>(arg1, 80, load<U64>(arg2, 80));
    store<U64>(arg1, 72, load<U64>(arg2, 72));
    store<U32>(arg1, 104, load<U32>(arg2, 104));
    store<U32>((recordwriters367((arg1 + 112u), (arg2 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 740, U32(load<U16>(arg2, 740)));
    recordwriters432((arg1 + 744u), (arg2 + 744u));
    store<U32>((arg1 + 1024u), 0u, (load<U32>((arg2 + 1024u), 0u)));
    store<U8>((arg1 + 1044u), 0u, U32(load<U8>((arg2 + 1044u), 0u)));
    store<U64>((arg1 + 1036u), 0u, (load<U64>((arg2 + 1036u), 0u)));
    store<U64>((arg1 + 1028u), 0u, (load<U64>((arg2 + 1028u), 0u)));
    value2 = arg2 + 1056u;
    store<U32>((arg1 + 1056u), 0u, load<U32>(value2, 0));
    value3 = arg2 + 1048u;
    store<U64>((arg1 + 1048u), 0u, load<U64>(value3, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U64>((arg1 + 1068u), 0u, (load<U64>((arg2 + 1068u), 0u)));
    store<U64>((arg1 + 1060u), 0u, (load<U64>((arg2 + 1060u), 0u)));
    store<U8>((arg1 + 1080u), 0u, U32(load<U8>((arg2 + 1080u), 0u)));
    store<U8>((arg1 + 1096u), 0u, U32(load<U8>((arg2 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 1104u), (arg2 + 1104u))), 0u, 4428252u);
    store<U16>((arg1 + 1732u), 0u, U32(load<U16>((arg2 + 1732u), 0u)));
    store<U64>((arg1 + 1736u), 0u, (load<U64>((arg2 + 1736u), 0u)));
    store<U64>((arg1 + 1741u), 0u, (load<U64>((arg2 + 1741u), 0u)));
    store<U16>((arg1 + 1756u), 0u, U32(load<U16>((arg2 + 1756u), 0u)));
    store<U32>((arg1 + 1760u), 0u, (load<U32>((arg2 + 1760u), 0u)));
    store<U8>((arg1 + 1780u), 0u, U32(load<U8>((arg2 + 1780u), 0u)));
    store<U64>((arg1 + 1772u), 0u, (load<U64>((arg2 + 1772u), 0u)));
    store<U64>((arg1 + 1764u), 0u, (load<U64>((arg2 + 1764u), 0u)));
    value2 = arg2 + 1792u;
    store<U32>((arg1 + 1792u), 0u, load<U32>(value2, 0));
    value3 = arg2 + 1784u;
    store<U64>((arg1 + 1784u), 0u, load<U64>(value3, 0));
    store<U32>(value2, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U64>((arg1 + 1804u), 0u, (load<U64>((arg2 + 1804u), 0u)));
    store<U64>((arg1 + 1796u), 0u, (load<U64>((arg2 + 1796u), 0u)));
    store<U32>((arg1 + 1816u), 0u, (load<U32>((arg2 + 1816u), 0u)));
    word0 = copymemory((arg1 + 1820u), (arg2 + 1820u), 108u);
    store<U32>((arg1 + 1932u), 0u, (load<U32>((arg2 + 1932u), 0u)));
    word0 = copymemory((arg1 + 1936u), (arg2 + 1936u), 148u);
    store<U32>(arg1, 2104, load<U32>(arg2, 2104));
    store<U8>((arg1 + 2144u), 0u, U32(load<U8>((arg2 + 2144u), 0u)));
    store<U64>((arg1 + 2136u), 0u, (load<U64>((arg2 + 2136u), 0u)));
    store<U64>(arg1, 2128, load<U64>(arg2, 2128));
    value2 = arg2 + 2156u;
    store<U32>((arg1 + 2156u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 2148, load<U64>(arg2, 2148));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 2148, 0ull);
    store<U64>((arg1 + 2168u), 0u, (load<U64>((arg2 + 2168u), 0u)));
    store<U64>(arg1, 2160, load<U64>(arg2, 2160));
    store<U32>(arg1, 2192, load<U32>(arg2, 2192));
    store<U32>((recordwriters367((arg1 + 2200u), (arg2 + 2200u))), 0u, 4428252u);
    store<U16>(arg1, 2828, U32(load<U16>(arg2, 2828)));
    recordwriters432((arg1 + 2832u), (arg2 + 2832u));
    store<U32>(arg1, 3112, load<U32>(arg2, 3112));
    store<U8>((arg1 + 3132u), 0u, U32(load<U8>((arg2 + 3132u), 0u)));
    store<U64>((arg1 + 3124u), 0u, (load<U64>((arg2 + 3124u), 0u)));
    store<U64>(arg1, 3116, load<U64>(arg2, 3116));
    value2 = arg2 + 3144u;
    store<U32>((arg1 + 3144u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3136, load<U64>(arg2, 3136));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3136, 0ull);
    store<U64>((arg1 + 3156u), 0u, (load<U64>((arg2 + 3156u), 0u)));
    store<U64>(arg1, 3148, load<U64>(arg2, 3148));
    store<U8>(arg1, 3168, U32(load<U8>(arg2, 3168)));
    store<U8>(arg1, 3184, U32(load<U8>(arg2, 3184)));
    store<U32>((recordwriters367((arg1 + 3192u), (arg2 + 3192u))), 0u, 4428252u);
    store<U16>(arg1, 3820, U32(load<U16>(arg2, 3820)));
    store<U64>(arg1, 3824, load<U64>(arg2, 3824));
    store<U64>((arg1 + 3829u), 0u, (load<U64>((arg2 + 3829u), 0u)));
    store<U16>(arg1, 3844, U32(load<U16>(arg2, 3844)));
    store<U32>(arg1, 3848, load<U32>(arg2, 3848));
    store<U8>((arg1 + 3868u), 0u, U32(load<U8>((arg2 + 3868u), 0u)));
    store<U64>((arg1 + 3860u), 0u, (load<U64>((arg2 + 3860u), 0u)));
    store<U64>(arg1, 3852, load<U64>(arg2, 3852));
    value2 = arg2 + 3880u;
    store<U32>((arg1 + 3880u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 3872, load<U64>(arg2, 3872));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 3872, 0ull);
    store<U64>((arg1 + 3892u), 0u, (load<U64>((arg2 + 3892u), 0u)));
    store<U64>(arg1, 3884, load<U64>(arg2, 3884));
    store<U32>(arg1, 3904, load<U32>(arg2, 3904));
    word0 = copymemory((arg1 + 3908u), (arg2 + 3908u), 108u);
    store<U32>(arg1, 4020, load<U32>(arg2, 4020));
    word0 = copymemory((arg1 + 4024u), (arg2 + 4024u), 148u);
    store<U32>(arg1, 4192, load<U32>(arg2, 4192));
    store<U8>((arg1 + 4232u), 0u, U32(load<U8>((arg2 + 4232u), 0u)));
    store<U64>((arg1 + 4224u), 0u, (load<U64>((arg2 + 4224u), 0u)));
    store<U64>(arg1, 4216, load<U64>(arg2, 4216));
    value2 = arg2 + 4244u;
    store<U32>((arg1 + 4244u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 4236, load<U64>(arg2, 4236));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 4236, 0ull);
    store<U64>((arg1 + 4256u), 0u, (load<U64>((arg2 + 4256u), 0u)));
    store<U64>(arg1, 4248, load<U64>(arg2, 4248));
    store<U32>(arg1, 4280, load<U32>(arg2, 4280));
    store<U32>((recordwriters367((arg1 + 4288u), (arg2 + 4288u))), 0u, 4428252u);
    store<U16>(arg1, 4916, U32(load<U16>(arg2, 4916)));
    recordwriters432((arg1 + 4920u), (arg2 + 4920u));
    store<U32>(arg1, 5200, load<U32>(arg2, 5200));
    store<U8>((arg1 + 5220u), 0u, U32(load<U8>((arg2 + 5220u), 0u)));
    store<U64>((arg1 + 5212u), 0u, (load<U64>((arg2 + 5212u), 0u)));
    store<U64>(arg1, 5204, load<U64>(arg2, 5204));
    value2 = arg2 + 5232u;
    store<U32>((arg1 + 5232u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5224, load<U64>(arg2, 5224));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 5224, 0ull);
    store<U64>((arg1 + 5244u), 0u, (load<U64>((arg2 + 5244u), 0u)));
    store<U64>(arg1, 5236, load<U64>(arg2, 5236));
    store<U8>(arg1, 5256, U32(load<U8>(arg2, 5256)));
    store<U8>(arg1, 5272, U32(load<U8>(arg2, 5272)));
    store<U32>((recordwriters367((arg1 + 5280u), (arg2 + 5280u))), 0u, 4428252u);
    store<U16>(arg1, 5908, U32(load<U16>(arg2, 5908)));
    store<U64>(arg1, 5912, load<U64>(arg2, 5912));
    store<U64>((arg1 + 5917u), 0u, (load<U64>((arg2 + 5917u), 0u)));
    store<U16>(arg1, 5932, U32(load<U16>(arg2, 5932)));
    store<U32>(arg1, 5936, load<U32>(arg2, 5936));
    store<U8>((arg1 + 5956u), 0u, U32(load<U8>((arg2 + 5956u), 0u)));
    store<U64>((arg1 + 5948u), 0u, (load<U64>((arg2 + 5948u), 0u)));
    store<U64>(arg1, 5940, load<U64>(arg2, 5940));
    value2 = arg2 + 5968u;
    store<U32>((arg1 + 5968u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 5960, load<U64>(arg2, 5960));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 5960, 0ull);
    store<U64>((arg1 + 5980u), 0u, (load<U64>((arg2 + 5980u), 0u)));
    store<U64>(arg1, 5972, load<U64>(arg2, 5972));
    store<U32>(arg1, 5992, load<U32>(arg2, 5992));
    word0 = copymemory((arg1 + 5996u), (arg2 + 5996u), 108u);
    store<U32>(arg1, 6108, load<U32>(arg2, 6108));
    word0 = copymemory((arg1 + 6112u), (arg2 + 6112u), 148u);
    store<U32>(arg1, 6280, load<U32>(arg2, 6280));
    store<U8>((arg1 + 6320u), 0u, U32(load<U8>((arg2 + 6320u), 0u)));
    store<U64>((arg1 + 6312u), 0u, (load<U64>((arg2 + 6312u), 0u)));
    store<U64>(arg1, 6304, load<U64>(arg2, 6304));
    value2 = arg2 + 6332u;
    store<U32>((arg1 + 6332u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 6324, load<U64>(arg2, 6324));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 6324, 0ull);
    store<U64>((arg1 + 6344u), 0u, (load<U64>((arg2 + 6344u), 0u)));
    store<U64>(arg1, 6336, load<U64>(arg2, 6336));
    store<U32>(arg1, 6368, load<U32>(arg2, 6368));
    store<U32>((recordwriters367((arg1 + 6376u), (arg2 + 6376u))), 0u, 4428252u);
    store<U16>(arg1, 7004, U32(load<U16>(arg2, 7004)));
    recordwriters432((arg1 + 7008u), (arg2 + 7008u));
    store<U32>(arg1, 7288, load<U32>(arg2, 7288));
    store<U8>((arg1 + 7308u), 0u, U32(load<U8>((arg2 + 7308u), 0u)));
    store<U64>((arg1 + 7300u), 0u, (load<U64>((arg2 + 7300u), 0u)));
    store<U64>(arg1, 7292, load<U64>(arg2, 7292));
    value2 = arg2 + 7320u;
    store<U32>((arg1 + 7320u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 7312, load<U64>(arg2, 7312));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 7312, 0ull);
    store<U64>((arg1 + 7332u), 0u, (load<U64>((arg2 + 7332u), 0u)));
    store<U64>(arg1, 7324, load<U64>(arg2, 7324));
    store<U8>(arg1, 7344, U32(load<U8>(arg2, 7344)));
    store<U8>(arg1, 7360, U32(load<U8>(arg2, 7360)));
    store<U32>((recordwriters367((arg1 + 7368u), (arg2 + 7368u))), 0u, 4428252u);
    store<U16>(arg1, 7996, U32(load<U16>(arg2, 7996)));
    store<U64>(arg1, 8000, load<U64>(arg2, 8000));
    store<U64>((arg1 + 8005u), 0u, (load<U64>((arg2 + 8005u), 0u)));
    store<U16>(arg1, 8020, U32(load<U16>(arg2, 8020)));
    store<U32>(arg1, 8024, load<U32>(arg2, 8024));
    store<U8>((arg1 + 8044u), 0u, U32(load<U8>((arg2 + 8044u), 0u)));
    store<U64>((arg1 + 8036u), 0u, (load<U64>((arg2 + 8036u), 0u)));
    store<U64>(arg1, 8028, load<U64>(arg2, 8028));
    value2 = arg2 + 8056u;
    store<U32>((arg1 + 8056u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 8048, load<U64>(arg2, 8048));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 8048, 0ull);
    store<U64>((arg1 + 8068u), 0u, (load<U64>((arg2 + 8068u), 0u)));
    store<U64>(arg1, 8060, load<U64>(arg2, 8060));
    store<U32>(arg1, 8080, load<U32>(arg2, 8080));
    word0 = copymemory((arg1 + 8084u), (arg2 + 8084u), 108u);
    store<U32>(arg1, 8196, load<U32>(arg2, 8196));
    word0 = copymemory((arg1 + 8200u), (arg2 + 8200u), 148u);
    store<U32>(arg1, 8368, load<U32>(arg2, 8368));
    store<U8>((arg1 + 8408u), 0u, U32(load<U8>((arg2 + 8408u), 0u)));
    store<U64>((arg1 + 8400u), 0u, (load<U64>((arg2 + 8400u), 0u)));
    store<U64>(arg1, 8392, load<U64>(arg2, 8392));
    value2 = arg2 + 8420u;
    store<U32>((arg1 + 8420u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 8412, load<U64>(arg2, 8412));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 8412, 0ull);
    store<U64>((arg1 + 8432u), 0u, (load<U64>((arg2 + 8432u), 0u)));
    store<U64>(arg1, 8424, load<U64>(arg2, 8424));
    store<U32>(arg1, 8456, load<U32>(arg2, 8456));
    store<U32>((recordwriters367((arg1 + 8464u), (arg2 + 8464u))), 0u, 4428252u);
    store<U16>(arg1, 9092, U32(load<U16>(arg2, 9092)));
    recordwriters432((arg1 + 9096u), (arg2 + 9096u));
    store<U32>(arg1, 9376, load<U32>(arg2, 9376));
    store<U8>((arg1 + 9396u), 0u, U32(load<U8>((arg2 + 9396u), 0u)));
    store<U64>((arg1 + 9388u), 0u, (load<U64>((arg2 + 9388u), 0u)));
    store<U64>(arg1, 9380, load<U64>(arg2, 9380));
    value2 = arg2 + 9408u;
    store<U32>((arg1 + 9408u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 9400, load<U64>(arg2, 9400));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 9400, 0ull);
    store<U64>((arg1 + 9420u), 0u, (load<U64>((arg2 + 9420u), 0u)));
    store<U64>(arg1, 9412, load<U64>(arg2, 9412));
    store<U8>(arg1, 9432, U32(load<U8>(arg2, 9432)));
    store<U8>(arg1, 9448, U32(load<U8>(arg2, 9448)));
    store<U32>((recordwriters367((arg1 + 9456u), (arg2 + 9456u))), 0u, 4428252u);
    store<U16>(arg1, 10084, U32(load<U16>(arg2, 10084)));
    store<U64>(arg1, 10088, load<U64>(arg2, 10088));
    store<U64>((arg1 + 10093u), 0u, (load<U64>((arg2 + 10093u), 0u)));
    store<U16>(arg1, 10108, U32(load<U16>(arg2, 10108)));
    store<U32>(arg1, 10112, load<U32>(arg2, 10112));
    store<U8>((arg1 + 10132u), 0u, U32(load<U8>((arg2 + 10132u), 0u)));
    store<U64>((arg1 + 10124u), 0u, (load<U64>((arg2 + 10124u), 0u)));
    store<U64>(arg1, 10116, load<U64>(arg2, 10116));
    value2 = arg2 + 10144u;
    store<U32>((arg1 + 10144u), 0u, load<U32>(value2, 0));
    store<U64>(arg1, 10136, load<U64>(arg2, 10136));
    store<U32>(value2, 0, 0u);
    store<U64>(arg2, 10136, 0ull);
    store<U64>((arg1 + 10156u), 0u, (load<U64>((arg2 + 10156u), 0u)));
    store<U64>(arg1, 10148, load<U64>(arg2, 10148));
    store<U32>(arg1, 10168, load<U32>(arg2, 10168));
    word0 = copymemory((arg1 + 10172u), (arg2 + 10172u), 108u);
    store<U32>(arg1, 10284, load<U32>(arg2, 10284));
    word0 = copymemory((arg1 + 10288u), (arg2 + 10288u), 148u);
    store<U32>(arg1, 10444, load<U32>(arg2, 10444));
    word0 = copymemory((arg1 + 10448u), (arg2 + 10448u), 228u);
}

// 原函式 2147
void buffers2147(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2, word3;
    word2 = load<U8>(clientmem::worldactive, 0);
    word0 = load<U32>((word2 ? clientmem::worldbase : 0u), 1044u);
    word0 = load<U32>(word0, 0);
    value1 = word0 + (load<U32>(input, 0) * 12u);
    value2 = value1 + 32u;
    word0 = load<U32>(value2, 0);
    value3 = load<U8>(value1, 43);
    value5 = S32(S8(value3)) < 0;
    value4 = value5 ? word0 : value2;
    value2 = input + 24u;
    word0 = load<U32>(value1, 36);
    value1 = value5 ? word0 : value3;
    word0 = value1;
    word1 = load<U32>(input, 28);
    value3 = load<U8>(input, 35);
    word2 = value3;
    value3 = S32(S8(value3)) < 0;
    word3 = value3;
    if (word0 == (word3 ? word1 : word2)) {
        if (!value1) goto done2;
        word0 = load<U32>(value2, 0);
        if (!(comparebytes((value3 ? word0 : value2), value4, value1))) goto done2;
    }
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (load<U8>(input, 20)) {
        store<U8>(input, 20, 0u);
    }
    assigntextbytes(value2, value4, value1);
done2:;
    if (load<F32>(input, 48) == 16.0f) goto done6;
    store<U32>(input, 48, 1098907648u);
    if (load<U8>(input, 8)) {
        store<U8>(input, 8, 0u);
    }
    if (!load<U8>(input, 20)) goto done6;
    store<U8>(input, 20, 0u);
done6:;
}

// 原函式 2150
void buffers2150(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0, word1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value20 = 0;
    F32 maximum;
    F32 maximum2;
    F32 real0;
    frame = clientmem::pushframe(4064);
    value4 = arg2 + 228812u;
    if (load<U8>(arg2, 232836)) goto done2;
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    value5 = load<U8>(arg2, 0);
    if (!value5) {
        store<U64>(value4, 0, 0ull);
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        goto done3;
    }
    value6 = arg2 + 8u;
    value9 = value6 + (value5 * 2288u);
    value18 = load<F32>(arg3, 8);
    maximum = __builtin_wasm_max_f32((value18 + -10.0f), 0.0f);
    value20 = load<F32>(arg3, 0);
    maximum2 = __builtin_wasm_max_f32((value20 + -10.0f), 0.0f);
    value5 = U32(load<U8>(clientmem::worldactive, 0));
    value16 = load<F32>(arg3, 4);
    value17 = load<F32>(arg3, 12);
    value8 = 4294967295u;
    do {
        ++value8;
        arg3 = frame + (value8 * 40u);
        store<F32>(arg3, 36, value17);
        store<F32>(arg3, 32, value18);
        store<F32>(arg3, 28, value16);
        store<F32>(arg3, 24, value20);
        value7 = (value5 & 1u) ? clientmem::worldbase : 0u;
        if (!load<U32>(value7, 1036)) goto done7;
        word0 = load<U32>(value7, 1044);
        value7 = load<U32>(word0, 0);
        if (!value7) goto done7;
        value12 = 0.0f;
        value13 = 0.0f;
        value11 = 0.0f;
        value14 = 0.0f;
        value15 = 0.0f;
        real0 = 0.0f;
        word1 = (value7 + load<U32>(value6, 0)) + 2444u;
        if (!(U32(load<U8>(word1, 0)) & 1u)) goto done6;
        store<F32>(frame, 4032, maximum);
        store<F32>(frame, 4024, maximum2);
        store<F32>(frame, 4036, (__builtin_wasm_max_f32((value17 + -10.0f), 0.0f)));
        store<F32>(frame, 4028, (__builtin_wasm_max_f32((value16 + -10.0f), 0.0f)));
        recordwriters2149((frame + 4040u), (value6 + 24u), (frame + 4024u));
        value11 = load<F32>(frame, 4052) + 10.0f;
        value13 = load<F32>(frame, 4048) + 10.0f;
        value15 = load<F32>(frame, 4060) + 10.0f;
        value14 = load<F32>(frame, 4056) + 10.0f;
        value12 = load<F32>(frame, 4044) + 10.0f;
        value5 = U32(load<U8>(clientmem::worldactive, 0));
        real0 = load<F32>(frame, 4040) + 10.0f;
        goto done6;
    done7:;
        value12 = 0.0f;
        value13 = 0.0f;
        value11 = 0.0f;
        value14 = 0.0f;
        value15 = 0.0f;
        real0 = 0.0f;
    done6:;
        value10 = real0;
        store<F32>(arg3, 60, value15);
        store<F32>(arg3, 56, value14);
        store<F32>(arg3, 52, value11);
        store<F32>(arg3, 48, value13);
        store<F32>(arg3, 44, value12);
        store<F32>(arg3, 40, value10);
        store<F32>(frame, 4, (value12 + load<F32>(frame, 4)));
        store<F32>(frame, 20, (value15 + load<F32>(frame, 20)));
        store<F32>(frame, 12, (value11 + load<F32>(frame, 12)));
        value11 = load<F32>(frame, 0);
        store<F32>(frame, 0, (U32(value10 > value11) ? value10 : value11));
        value10 = load<F32>(frame, 16);
        store<F32>(frame, 16, (U32(value10 < value14) ? value14 : value10));
        value10 = load<F32>(frame, 8);
        store<F32>(frame, 8, (U32(value10 < value13) ? value13 : value10));
        value17 = __builtin_wasm_max_f32((value17 - value15), 0.0f);
        value16 = __builtin_wasm_max_f32((value16 - value12), 0.0f);
        value6 = value6 + 2288u;
        word0 = value6;
    } while (word0 != value9);
    arg3 = U32(load<U8>(arg2, 232836));
    word0 = copymemory(value4, frame, 4024u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 232836, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 4064);
}

// 原函式 2155
void buffers2155(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2, word3;
    word2 = load<U8>(clientmem::worldactive, 0);
    word0 = load<U32>((word2 ? clientmem::worldbase : 0u), 592u);
    value1 = load<U32>(word0, 0);
    value3 = value1 + 116u;
    word0 = load<U32>(value3, 0);
    value2 = load<U8>(value1, 127);
    value5 = S32(S8(value2)) < 0;
    value3 = value5 ? word0 : value3;
    value4 = input + 20u;
    word0 = load<U32>(value1, 120);
    value1 = value5 ? word0 : value2;
    word0 = value1;
    word1 = load<U32>(input, 24);
    value2 = load<U8>(input, 31);
    word2 = value2;
    value2 = S32(S8(value2)) < 0;
    word3 = value2;
    if (word0 == (word3 ? word1 : word2)) {
        if (!value1) goto done2;
        word0 = load<U32>(input, 20);
        if (!(comparebytes((value2 ? word0 : value4), value3, value1))) goto done2;
    }
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (load<U8>(input, 16)) {
        store<U8>(input, 16, 0u);
    }
    assigntextbytes(value4, value3, value1);
done2:;
    if (load<F32>(input, 44) == 22.0f) goto done6;
    store<U32>(input, 44, 1102053376u);
    if (load<U8>(input, 4)) {
        store<U8>(input, 4, 0u);
    }
    if (!load<U8>(input, 16)) goto done6;
    store<U8>(input, 16, 0u);
done6:;
}

// 原函式 2161
void buffers2161(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    U32 worldactive2;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 real0;
    frame = clientmem::pushframe(128);
    value4 = arg2 + 6536u;
    if (load<U8>(arg2, 6600)) goto done2;
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    store<U64>(frame, 24, load<U64>(arg3, 8));
    store<U64>(frame, 16, load<U64>(arg3, 0));
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    arg3 = worldactive2 ? clientmem::worldbase : 0u;
    if (load<U32>(arg3, 1036)) {
        word0 = load<U32>(arg3, 1044);
        if (load<U32>(word0, 0)) goto done5;
    }
    if (!load<U32>(arg3, 584)) goto done8;
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 592u);
    arg3 = load<U32>(word0, 0);
    if (!arg3) goto done8;
    if (!(load<U8>(arg3, 128))) {
    done8:;
        if (load<U8>(arg2, 136)) goto done9;
        store<U64>(frame, 72, 0ull);
        store<U64>((frame + 64u), 0u, 0ull);
        store<U64>(frame, 56, 0ull);
        store<U32>(frame, 52, 4294967295u);
        arg3 = frame + 56u;
        store<U32>(frame, 44, arg3);
        store<U32>(frame, 40, arg3);
        store<U32>(frame, 36, frame);
        store<U32>(frame, 32, (frame + 52u));
        recordwriters2160(arg2, (frame + 32u));
        word0 = copymemory((arg2 + 64u), arg3, 72u);
        if (load<U8>(arg2, 136)) goto done9;
        store<U8>(arg2, 136, 1u);
    done9:;
        value8 = load<F32>(arg2, 84);
        value9 = load<F32>(arg2, 76);
        value6 = load<F32>(arg2, 72);
        value10 = load<F32>(arg2, 68);
        value7 = load<F32>(arg2, 64);
        real0 = load<F32>(arg2, 80);
        goto done3;
    }
    recordwriters2159((frame + 56u), (arg2 + 144u), frame);
    goto done4;
done5:;
    recordwriters1482((frame + 56u), (arg2 + 1536u), frame);
done4:;
    value8 = load<F32>(frame, 76);
    value9 = load<F32>(frame, 68);
    value6 = load<F32>(frame, 64);
    value10 = load<F32>(frame, 60);
    value7 = load<F32>(frame, 56);
    real0 = load<F32>(frame, 72);
done3:;
    value11 = real0;
    store<U64>(arg2, 6560, load<U64>(frame, 16));
    store<U64>((arg2 + 6568u), 0u, load<U64>(frame, 24));
    store<F32>(arg2, 6596, value8);
    store<F32>(arg2, 6592, value11);
    store<F32>(arg2, 6588, value9);
    store<F32>(arg2, 6584, value6);
    store<F32>(arg2, 6580, value10);
    store<F32>(arg2, 6576, value7);
    store<F32>(arg2, 6556, (value8 + 0.0f));
    store<F32>(arg2, 6552, (U32(value11 > 0.0f) ? value11 : 0.0f));
    store<F32>(arg2, 6548, (value9 + 0.0f));
    store<F32>(arg2, 6544, (U32(value6 > 0.0f) ? value6 : 0.0f));
    store<F32>(arg2, 6540, (value10 + 0.0f));
    store<F32>(arg2, 6536, (U32(value7 > 0.0f) ? value7 : 0.0f));
    if (load<U8>(arg2, 6600)) goto done2;
    store<U8>(arg2, 6600, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 128);
}

// 原函式 2162
U32 buffers2162() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, word0, word1, word2, word3;
    value0 = load<U8>(clientmem::worldactive, 0);
    word2 = value0;
    if (!(load<U32>((word2 ? clientmem::worldbase : 0u), 1036u))) goto done2;
    word0 = load<U32>((value0 ? clientmem::worldbase : 0u), 1044u);
    value0 = load<U32>(word0, 0);
    word0 = value0;
    if (!word0) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value3 = 1u;
    word0 = load<U32>((value0 + 3560u), 0u);
    value2 = load<U8>(value0, 3567);
    value6 = S32((value2 << 24)) >> (24 & 31);
    value4 = S32(value6) < 0;
    value5 = value4 ? word0 : value2;
    word0 = value5;
    word1 = load<U32>(5650740u, 0);
    value1 = load<U8>(5650747u, 0);
    word2 = value1;
    value1 = S32(S8(value1)) < 0;
    word3 = value1;
    if (word0 != (word3 ? word1 : word2)) goto done2;
    value0 = value0 + 3556u;
    word0 = load<U32>(5650736u, 0);
    value1 = value1 ? word0 : 5650736u;
    if (!value4) {
        if (!value6) goto done5;
        do {
            word0 = load<U8>(value0, 0);
            if (word0 != U32(load<U8>(value1, 0))) goto done2;
            ++value1;
            ++value0;
            --value2;
        } while (value2);
        goto done5;
    }
    if (!value5) goto done5;
    word0 = load<U32>(value0, 0);
    if ((comparebytes((value4 ? word0 : value0), value1, value5))) goto done2;
done5:;
    value3 = U32(load<U32>(6223616u, 0) < 2u);
done2:;
    return value3;
}

// 原函式 2169
void buffers2169(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, real0, real1, real2;
    U32 frame = 0, value18 = 0, value19 = 0, value20 = 0, word0;
    frame = clientmem::pushframe(6144);
    value3 = __builtin_inff();
    value6 = __builtin_inff();
    value2 = __builtin_inff();
    value4 = __builtin_inff();
    value18 = load<U32>(arg2, 0);
    value5 = load<F32>(value18, 88);
    real0 = value5;
    if (!U32(real0 >= 0.0f)) goto done2;
    value19 = load<U32>(arg2, 4);
    value20 = load<U32>(value18, 60);
    if (value20 <= 1u) {
        real1 = load<F32>(value19, 8);
        real2 = load<F32>(value18, 740);
        value2 = load<F32>(value18, 732) * 0.5f;
        value2 = real2 + (value2 + (value2 + load<F32>(value18, 736)));
        value6 = value5 * (real1 - value2);
        value4 = value5 * (load<F32>(value19, 0) - value2);
    }
    value2 = __builtin_inff();
    switch (value20) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done4;
        default: goto done2;
    }
done4:;
    real1 = load<F32>(value19, 12);
    real2 = load<F32>(value18, 740);
    value3 = load<F32>(value18, 732) * 0.5f;
    value2 = real2 + (value3 + (value3 + load<F32>(value18, 736)));
    value3 = value5 * (real1 - value2);
    value2 = value5 * (load<F32>(value19, 4) - value2);
done2:;
    value19 = load<U32>(value18, 4);
    if (load<U8>(value19, 6720)) goto done5;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<F32>(frame, 36, value3);
    store<F32>(frame, 32, value6);
    store<F32>(frame, 28, value2);
    store<F32>(frame, 24, value4);
    store<U32>(frame, 20, 4294967295u);
    value20 = frame + 40u;
    store<U32>(frame, 12, value20);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, value20);
    store<U32>(frame, 0, (frame + 20u));
    indirect1484(value19, frame);
    word0 = copymemory((value19 + 616u), value20, 6104u);
    if (load<U8>(value19, 6720)) goto done5;
    store<U8>(value19, 6720, 1u);
done5:;
    value3 = load<F32>(value19, 624);
    value11 = U32(value3 > value4) ? value3 : value4;
    value3 = 0.0f;
    value7 = load<F32>(value19, 636);
    value12 = load<F32>(value19, 628);
    value8 = load<F32>(value19, 620);
    if (!U32(load<F32>(value18, 88) >= 0.0f)) goto done6;
    value19 = load<U32>(value18, 60);
    if (value19 <= 1u) {
        real1 = load<F32>(value18, 740);
        value2 = load<F32>(value18, 732) * 0.5f;
        value2 = real1 + (value2 + (value2 + load<F32>(value18, 736)));
        value11 = value11 + value2;
        value6 = value6 + value2;
        value4 = value4 + value2;
    }
    switch (value19) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done6;
    }
done8:;
    real1 = load<F32>(value18, 740);
    value2 = load<F32>(value18, 732) * 0.5f;
    value2 = real1 + (value2 + (value2 + load<F32>(value18, 736)));
    value12 = value12 + value2;
    value7 = value7 + value2;
    value8 = value8 + value2;
done6:;
    arg2 = load<U32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    do {
        value13 = value9;
        value9 = value3;
        real0 = value9;
        value3 = value13;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg2, 4);
    value2 = 0.0f;
    do {
        value14 = value3;
        value3 = value2;
        real0 = value3;
        value2 = value14;
        real1 = value2;
    } while (real0 > real1);
    value2 = load<F32>(arg2, 8);
    value5 = 0.0f;
    do {
        value15 = value2;
        value2 = value5;
        real0 = value2;
        value5 = value15;
        real1 = value5;
    } while (real0 > real1);
    value5 = load<F32>(arg2, 12);
    do {
        value16 = value5;
        value5 = value10;
        real0 = value5;
        value10 = value16;
        real1 = value10;
    } while (real0 > real1);
    store<F32>(arg1, 44, value7);
    store<F32>(arg1, 40, value6);
    store<F32>(arg1, 36, value12);
    store<F32>(arg1, 32, value11);
    store<F32>(arg1, 28, value8);
    store<F32>(arg1, 24, value4);
    store<U64>(arg1, 8, 0ull);
    store<F32>(arg1, 20, (U32(value5 > value7) ? value5 : (U32(value7 > value10) ? value10 : value7)));
    store<F32>(arg1, 16, (U32(value2 > value6) ? value2 : (U32(value6 > value15) ? value15 : value6)));
    store<F32>(arg1, 4, (U32(value3 > value8) ? value3 : (U32(value8 > value14) ? value14 : value8)));
    store<F32>(arg1, 0, (U32(value4 < value9) ? value9 : (U32(value4 > value13) ? value13 : value4)));
    clientmem::popframe(frame, 6144);
}

// 原函式 2171
void buffers2171(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 real1;
    frame = clientmem::pushframe(160);
    value3 = load<U32>(arg1, 0);
    word0 = value3;
    value3 = load<U32>(value3, 0) + 1u;
    store<U32>(word0, 0, value3);
    value3 = load<U32>(arg1, 4) + (value3 * 40u);
    value4 = load<U32>(arg1, 8);
    store<U64>(value3, 32, load<U64>(value4, 8));
    store<U64>(value3, 24, load<U64>(value4, 0));
    if (load<U8>(arg2, 824)) goto done2;
    value3 = load<U32>(arg1, 8);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, load<U64>(value3, 8));
    store<U64>(frame, 32, load<U64>(value3, 0));
    store<U32>(frame, 28, 4294967295u);
    value3 = frame + 48u;
    store<U32>(frame, 20, value3);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, value3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters1201((frame + 152u), (arg2 + 664u));
    word0 = copymemory((arg2 + 720u), value3, 104u);
    if (load<U8>(arg2, 824)) goto done2;
    store<U8>(arg2, 824, 1u);
done2:;
    value5 = load<F32>(arg2, 720);
    value7 = load<F32>(arg2, 724);
    value8 = load<F32>(arg2, 728);
    value6 = load<F32>(arg2, 732);
    value9 = load<F32>(arg2, 736);
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg1, 0);
    value3 = word0 + (load<U32>(word1, 0) * 40u);
    value10 = load<F32>(arg2, 740);
    store<F32>(value3, 60, value10);
    store<F32>(value3, 56, value9);
    store<F32>(value3, 52, value6);
    store<F32>(value3, 48, value8);
    store<F32>(value3, 44, value7);
    store<F32>(value3, 40, value5);
    arg2 = load<U32>(arg1, 12);
    store<F32>(arg2, 4, (value7 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value10 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value6 + load<F32>(arg2, 12)));
    value6 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value5 > value6) ? value5 : value6));
    value5 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value5 < value9) ? value9 : value5));
    value5 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value5 < value8) ? value8 : value5));
    arg1 = load<U32>(arg1, 8);
    real1 = load<F32>(arg1, 4) - value7;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) - value10;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 160);
}

// 原函式 2172
void buffers2172(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word2;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 real1, real2;
    frame = clientmem::pushframe(192);
    value4 = arg2 + 3296u;
    if (load<U8>(arg2, 3400)) goto done2;
    value6 = load<F32>(arg3, 8);
    value8 = load<F32>(arg3, 0);
    value11 = load<F32>(arg3, 4);
    value12 = load<F32>(arg3, 12);
    arg3 = arg2 + 32u;
    localization1202(arg3);
    value13 = paths389(arg3);
    value14 = load<F32>(arg2, 76);
    value7 = (F32((F64(value14) * 1.4))) + 20.0f;
    value9 = __builtin_wasm_max_f32((value12 - value7), 0.0f);
    value10 = __builtin_wasm_max_f32((value11 - value7), 0.0f);
    value15 = load<F32>(arg2, 72);
    if (load<U8>(arg2, 3280)) goto done3;
    store<U64>(frame, 104, 4692750811720056832ull);
    store<U64>(frame, 96, 4692750811720056832ull);
    store<U64>(frame, 88, 4692750811720056832ull);
    store<F32>(frame, 84, value9);
    store<F32>(frame, 80, value6);
    store<F32>(frame, 76, value10);
    store<F32>(frame, 40, value6);
    store<F32>(frame, 32, value8);
    store<F32>(frame, 72, value8);
    store<U32>(frame, 64, 0u);
    store<U32>(frame, 48, 0u);
    store<U32>(frame, 28, 0u);
    arg3 = frame + 48u;
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 56, 0u);
    store<U32>(frame, 68, 1092616192u);
    store<U32>(frame, 52, 1092616192u);
    store<U32>(frame, 60, 1092616192u);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((value9 + -10.0f), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((value10 + -10.0f), 0.0f)));
    value5 = frame + 8u;
    buffers2171(value5, (arg2 + 2288u));
    recordwriters2170(value5, (arg2 + 80u));
    word0 = copymemory((arg2 + 3136u), arg3, 144u);
    if (load<U8>(arg2, 3280)) goto done3;
    store<U8>(arg2, 3280, 1u);
done3:;
    store<F32>(arg2, 3372, value9);
    store<F32>(arg2, 3368, value6);
    store<F32>(arg2, 3364, value10);
    store<F32>(arg2, 3360, value8);
    store<F32>(arg2, 3356, value7);
    store<F32>(arg2, 3348, value7);
    store<F32>(arg2, 3340, value7);
    store<F32>(arg2, 3332, value12);
    store<F32>(arg2, 3328, value6);
    store<F32>(arg2, 3324, value11);
    store<F32>(arg2, 3320, value8);
    value12 = load<F32>(arg2, 3156);
    store<F32>(arg2, 3396, value12);
    value9 = load<F32>(arg2, 3152);
    store<F32>(arg2, 3392, value9);
    value16 = load<F32>(arg2, 3148);
    store<F32>(arg2, 3388, value16);
    value10 = load<F32>(arg2, 3144);
    store<F32>(arg2, 3384, value10);
    value17 = load<F32>(arg2, 3140);
    store<F32>(arg2, 3380, value17);
    value11 = load<F32>(arg2, 3136);
    store<F32>(arg2, 3376, value11);
    value7 = value7 + 0.0f;
    store<F32>(arg2, 3316, (value12 + value7));
    store<F32>(arg2, 3308, (value7 + value16));
    store<F32>(arg2, 3300, (value7 + value17));
    value6 = (__builtin_wasm_max_f32((value6 + -40.0f), 0.0f)) + 40.0f;
    store<F32>(arg2, 3352, value6);
    value8 = __builtin_wasm_max_f32((value8 + -40.0f), 0.0f);
    value7 = value8 + 40.0f;
    store<F32>(arg2, 3336, value7);
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 3312, (U32(value6 < value9) ? value9 : value6));
    value6 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(arg2, 3296, (U32(value6 < value11) ? value11 : value6));
    word0 = arg2;
    real1 = value13;
    value6 = value14 * value15;
    value6 = value6 + value6;
    real2 = value6;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done4;
    }
    word2 = 2147483648u;
done4:;
    value6 = real1 + (F32(S32((word2 << 1))));
    value6 = (U32(value6 > value8) ? value6 : value8) + 40.0f;
    store<F32>(word0, 3344, value6);
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 3304, (U32(value6 < value10) ? value10 : value6));
    if (load<U8>(arg2, 3400)) goto done2;
    store<U8>(arg2, 3400, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 192);
}

// 原函式 2177
U32 buffers2177(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, word0;
    store<U32>(arg1, 16, load<U32>(arg2, 16));
    store<U8>(arg1, 56, U32(load<U8>(arg2, 56)));
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U32>(arg1, 68, load<U32>(arg2, 68));
    store<U64>(arg1, 60, load<U64>(arg2, 60));
    store<U32>(arg2, 68, 0u);
    store<U64>(arg2, 60, 0ull);
    store<U64>(arg1, 80, load<U64>(arg2, 80));
    store<U64>(arg1, 72, load<U64>(arg2, 72));
    store<U32>(arg1, 104, load<U32>(arg2, 104));
    store<U32>((recordwriters367((arg1 + 112u), (arg2 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 740, U32(load<U16>(arg2, 740)));
    recordwriters432((arg1 + 744u), (arg2 + 744u));
    store<U32>((arg1 + 1024u), 0u, (load<U32>((arg2 + 1024u), 0u)));
    store<U8>((arg1 + 1044u), 0u, U32(load<U8>((arg2 + 1044u), 0u)));
    store<U64>((arg1 + 1036u), 0u, (load<U64>((arg2 + 1036u), 0u)));
    store<U64>((arg1 + 1028u), 0u, (load<U64>((arg2 + 1028u), 0u)));
    value6 = arg2 + 1056u;
    store<U32>((arg1 + 1056u), 0u, load<U32>(value6, 0));
    value7 = arg2 + 1048u;
    store<U64>((arg1 + 1048u), 0u, load<U64>(value7, 0));
    store<U32>(value6, 0, 0u);
    store<U64>(value7, 0, 0ull);
    store<U64>((arg1 + 1068u), 0u, (load<U64>((arg2 + 1068u), 0u)));
    store<U64>((arg1 + 1060u), 0u, (load<U64>((arg2 + 1060u), 0u)));
    store<U8>((arg1 + 1080u), 0u, U32(load<U8>((arg2 + 1080u), 0u)));
    store<U8>((arg1 + 1096u), 0u, U32(load<U8>((arg2 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 1104u), (arg2 + 1104u))), 0u, 4428252u);
    store<U16>((arg1 + 1732u), 0u, U32(load<U16>((arg2 + 1732u), 0u)));
    store<U64>((arg1 + 1736u), 0u, (load<U64>((arg2 + 1736u), 0u)));
    store<U64>((arg1 + 1741u), 0u, (load<U64>((arg2 + 1741u), 0u)));
    store<U16>((arg1 + 1756u), 0u, U32(load<U16>((arg2 + 1756u), 0u)));
    store<U32>((arg1 + 1760u), 0u, (load<U32>((arg2 + 1760u), 0u)));
    store<U8>((arg1 + 1780u), 0u, U32(load<U8>((arg2 + 1780u), 0u)));
    store<U64>((arg1 + 1772u), 0u, (load<U64>((arg2 + 1772u), 0u)));
    store<U64>((arg1 + 1764u), 0u, (load<U64>((arg2 + 1764u), 0u)));
    value6 = arg2 + 1792u;
    store<U32>((arg1 + 1792u), 0u, load<U32>(value6, 0));
    value7 = arg2 + 1784u;
    store<U64>((arg1 + 1784u), 0u, load<U64>(value7, 0));
    store<U32>(value6, 0, 0u);
    store<U64>(value7, 0, 0ull);
    store<U64>((arg1 + 1804u), 0u, (load<U64>((arg2 + 1804u), 0u)));
    store<U64>((arg1 + 1796u), 0u, (load<U64>((arg2 + 1796u), 0u)));
    store<U32>((arg1 + 1816u), 0u, (load<U32>((arg2 + 1816u), 0u)));
    word0 = copymemory((arg1 + 1820u), (arg2 + 1820u), 108u);
    store<U32>((arg1 + 1932u), 0u, (load<U32>((arg2 + 1932u), 0u)));
    word0 = copymemory((arg1 + 1936u), (arg2 + 1936u), 148u);
    store<U32>(arg1, 2104, load<U32>(arg3, 16));
    store<U8>((arg1 + 2144u), 0u, U32(load<U8>(arg3, 56)));
    store<U64>((arg1 + 2136u), 0u, load<U64>(arg3, 48));
    store<U64>(arg1, 2128, load<U64>(arg3, 40));
    store<U32>((arg1 + 2156u), 0u, load<U32>(arg3, 68));
    store<U64>(arg1, 2148, load<U64>(arg3, 60));
    store<U32>(arg3, 68, 0u);
    store<U64>(arg3, 60, 0ull);
    store<U64>((arg1 + 2168u), 0u, load<U64>(arg3, 80));
    store<U64>(arg1, 2160, load<U64>(arg3, 72));
    store<U32>(arg1, 2192, load<U32>(arg3, 104));
    store<U32>((recordwriters367((arg1 + 2200u), (arg3 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 2828, U32(load<U16>(arg3, 740)));
    recordwriters432((arg1 + 2832u), (arg3 + 744u));
    store<U32>(arg1, 3112, (load<U32>((arg3 + 1024u), 0u)));
    store<U8>((arg1 + 3132u), 0u, U32(load<U8>((arg3 + 1044u), 0u)));
    store<U64>((arg1 + 3124u), 0u, (load<U64>((arg3 + 1036u), 0u)));
    store<U64>(arg1, 3116, (load<U64>((arg3 + 1028u), 0u)));
    arg2 = arg3 + 1056u;
    store<U32>((arg1 + 3144u), 0u, load<U32>(arg2, 0));
    value6 = arg3 + 1048u;
    store<U64>(arg1, 3136, load<U64>(value6, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((arg1 + 3156u), 0u, (load<U64>((arg3 + 1068u), 0u)));
    store<U64>(arg1, 3148, (load<U64>((arg3 + 1060u), 0u)));
    store<U8>(arg1, 3168, U32(load<U8>((arg3 + 1080u), 0u)));
    store<U8>(arg1, 3184, U32(load<U8>((arg3 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 3192u), (arg3 + 1104u))), 0u, 4428252u);
    store<U16>(arg1, 3820, U32(load<U16>((arg3 + 1732u), 0u)));
    store<U64>(arg1, 3824, (load<U64>((arg3 + 1736u), 0u)));
    store<U64>((arg1 + 3829u), 0u, (load<U64>((arg3 + 1741u), 0u)));
    store<U16>(arg1, 3844, U32(load<U16>((arg3 + 1756u), 0u)));
    store<U32>(arg1, 3848, (load<U32>((arg3 + 1760u), 0u)));
    store<U8>((arg1 + 3868u), 0u, U32(load<U8>((arg3 + 1780u), 0u)));
    store<U64>((arg1 + 3860u), 0u, (load<U64>((arg3 + 1772u), 0u)));
    store<U64>(arg1, 3852, (load<U64>((arg3 + 1764u), 0u)));
    arg2 = arg3 + 1792u;
    store<U32>((arg1 + 3880u), 0u, load<U32>(arg2, 0));
    value6 = arg3 + 1784u;
    store<U64>(arg1, 3872, load<U64>(value6, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(value6, 0, 0ull);
    store<U64>((arg1 + 3892u), 0u, (load<U64>((arg3 + 1804u), 0u)));
    store<U64>(arg1, 3884, (load<U64>((arg3 + 1796u), 0u)));
    store<U32>(arg1, 3904, (load<U32>((arg3 + 1816u), 0u)));
    word0 = copymemory((arg1 + 3908u), (arg3 + 1820u), 108u);
    store<U32>(arg1, 4020, (load<U32>((arg3 + 1932u), 0u)));
    word0 = copymemory((arg1 + 4024u), (arg3 + 1936u), 148u);
    store<U32>(arg1, 4192, load<U32>(arg4, 16));
    store<U8>((arg1 + 4232u), 0u, U32(load<U8>(arg4, 56)));
    store<U64>((arg1 + 4224u), 0u, load<U64>(arg4, 48));
    store<U64>(arg1, 4216, load<U64>(arg4, 40));
    store<U32>((arg1 + 4244u), 0u, load<U32>(arg4, 68));
    store<U64>(arg1, 4236, load<U64>(arg4, 60));
    store<U32>(arg4, 68, 0u);
    store<U64>(arg4, 60, 0ull);
    store<U64>((arg1 + 4256u), 0u, load<U64>(arg4, 80));
    store<U64>(arg1, 4248, load<U64>(arg4, 72));
    store<U32>(arg1, 4280, load<U32>(arg4, 104));
    store<U32>((recordwriters367((arg1 + 4288u), (arg4 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 4916, U32(load<U16>(arg4, 740)));
    recordwriters432((arg1 + 4920u), (arg4 + 744u));
    store<U32>(arg1, 5200, (load<U32>((arg4 + 1024u), 0u)));
    store<U8>((arg1 + 5220u), 0u, U32(load<U8>((arg4 + 1044u), 0u)));
    store<U64>((arg1 + 5212u), 0u, (load<U64>((arg4 + 1036u), 0u)));
    store<U64>(arg1, 5204, (load<U64>((arg4 + 1028u), 0u)));
    arg2 = arg4 + 1056u;
    store<U32>((arg1 + 5232u), 0u, load<U32>(arg2, 0));
    arg3 = arg4 + 1048u;
    store<U64>(arg1, 5224, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 5244u), 0u, (load<U64>((arg4 + 1068u), 0u)));
    store<U64>(arg1, 5236, (load<U64>((arg4 + 1060u), 0u)));
    store<U8>(arg1, 5256, U32(load<U8>((arg4 + 1080u), 0u)));
    store<U8>(arg1, 5272, U32(load<U8>((arg4 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 5280u), (arg4 + 1104u))), 0u, 4428252u);
    store<U16>(arg1, 5908, U32(load<U16>((arg4 + 1732u), 0u)));
    store<U64>(arg1, 5912, (load<U64>((arg4 + 1736u), 0u)));
    store<U64>((arg1 + 5917u), 0u, (load<U64>((arg4 + 1741u), 0u)));
    store<U16>(arg1, 5932, U32(load<U16>((arg4 + 1756u), 0u)));
    store<U32>(arg1, 5936, (load<U32>((arg4 + 1760u), 0u)));
    store<U8>((arg1 + 5956u), 0u, U32(load<U8>((arg4 + 1780u), 0u)));
    store<U64>((arg1 + 5948u), 0u, (load<U64>((arg4 + 1772u), 0u)));
    store<U64>(arg1, 5940, (load<U64>((arg4 + 1764u), 0u)));
    arg2 = arg4 + 1792u;
    store<U32>((arg1 + 5968u), 0u, load<U32>(arg2, 0));
    arg3 = arg4 + 1784u;
    store<U64>(arg1, 5960, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 5980u), 0u, (load<U64>((arg4 + 1804u), 0u)));
    store<U64>(arg1, 5972, (load<U64>((arg4 + 1796u), 0u)));
    store<U32>(arg1, 5992, (load<U32>((arg4 + 1816u), 0u)));
    word0 = copymemory((arg1 + 5996u), (arg4 + 1820u), 108u);
    store<U32>(arg1, 6108, (load<U32>((arg4 + 1932u), 0u)));
    word0 = copymemory((arg1 + 6112u), (arg4 + 1936u), 148u);
    store<U32>(arg1, 6280, load<U32>(arg5, 16));
    store<U8>((arg1 + 6320u), 0u, U32(load<U8>(arg5, 56)));
    store<U64>((arg1 + 6312u), 0u, load<U64>(arg5, 48));
    store<U64>(arg1, 6304, load<U64>(arg5, 40));
    store<U32>((arg1 + 6332u), 0u, load<U32>(arg5, 68));
    store<U64>(arg1, 6324, load<U64>(arg5, 60));
    store<U32>(arg5, 68, 0u);
    store<U64>(arg5, 60, 0ull);
    store<U64>((arg1 + 6344u), 0u, load<U64>(arg5, 80));
    store<U64>(arg1, 6336, load<U64>(arg5, 72));
    store<U32>(arg1, 6368, load<U32>(arg5, 104));
    store<U32>((recordwriters367((arg1 + 6376u), (arg5 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 7004, U32(load<U16>(arg5, 740)));
    recordwriters432((arg1 + 7008u), (arg5 + 744u));
    store<U32>(arg1, 7288, (load<U32>((arg5 + 1024u), 0u)));
    store<U8>((arg1 + 7308u), 0u, U32(load<U8>((arg5 + 1044u), 0u)));
    store<U64>((arg1 + 7300u), 0u, (load<U64>((arg5 + 1036u), 0u)));
    store<U64>(arg1, 7292, (load<U64>((arg5 + 1028u), 0u)));
    arg2 = arg5 + 1056u;
    store<U32>((arg1 + 7320u), 0u, load<U32>(arg2, 0));
    arg3 = arg5 + 1048u;
    store<U64>(arg1, 7312, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 7332u), 0u, (load<U64>((arg5 + 1068u), 0u)));
    store<U64>(arg1, 7324, (load<U64>((arg5 + 1060u), 0u)));
    store<U8>(arg1, 7344, U32(load<U8>((arg5 + 1080u), 0u)));
    store<U8>(arg1, 7360, U32(load<U8>((arg5 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 7368u), (arg5 + 1104u))), 0u, 4428252u);
    store<U16>(arg1, 7996, U32(load<U16>((arg5 + 1732u), 0u)));
    store<U64>(arg1, 8000, (load<U64>((arg5 + 1736u), 0u)));
    store<U64>((arg1 + 8005u), 0u, (load<U64>((arg5 + 1741u), 0u)));
    store<U16>(arg1, 8020, U32(load<U16>((arg5 + 1756u), 0u)));
    store<U32>(arg1, 8024, (load<U32>((arg5 + 1760u), 0u)));
    store<U8>((arg1 + 8044u), 0u, U32(load<U8>((arg5 + 1780u), 0u)));
    store<U64>((arg1 + 8036u), 0u, (load<U64>((arg5 + 1772u), 0u)));
    store<U64>(arg1, 8028, (load<U64>((arg5 + 1764u), 0u)));
    arg2 = arg5 + 1792u;
    store<U32>((arg1 + 8056u), 0u, load<U32>(arg2, 0));
    arg3 = arg5 + 1784u;
    store<U64>(arg1, 8048, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 8068u), 0u, (load<U64>((arg5 + 1804u), 0u)));
    store<U64>(arg1, 8060, (load<U64>((arg5 + 1796u), 0u)));
    store<U32>(arg1, 8080, (load<U32>((arg5 + 1816u), 0u)));
    word0 = copymemory((arg1 + 8084u), (arg5 + 1820u), 108u);
    store<U32>(arg1, 8196, (load<U32>((arg5 + 1932u), 0u)));
    word0 = copymemory((arg1 + 8200u), (arg5 + 1936u), 148u);
    store<U32>(arg1, 8368, load<U32>(arg6, 16));
    store<U8>((arg1 + 8408u), 0u, U32(load<U8>(arg6, 56)));
    store<U64>((arg1 + 8400u), 0u, load<U64>(arg6, 48));
    store<U64>(arg1, 8392, load<U64>(arg6, 40));
    store<U32>((arg1 + 8420u), 0u, load<U32>(arg6, 68));
    store<U64>(arg1, 8412, load<U64>(arg6, 60));
    store<U32>(arg6, 68, 0u);
    store<U64>(arg6, 60, 0ull);
    store<U64>((arg1 + 8432u), 0u, load<U64>(arg6, 80));
    store<U64>(arg1, 8424, load<U64>(arg6, 72));
    store<U32>(arg1, 8456, load<U32>(arg6, 104));
    store<U32>((recordwriters367((arg1 + 8464u), (arg6 + 112u))), 0u, 4428252u);
    store<U16>(arg1, 9092, U32(load<U16>(arg6, 740)));
    recordwriters432((arg1 + 9096u), (arg6 + 744u));
    store<U32>(arg1, 9376, (load<U32>((arg6 + 1024u), 0u)));
    store<U8>((arg1 + 9396u), 0u, U32(load<U8>((arg6 + 1044u), 0u)));
    store<U64>((arg1 + 9388u), 0u, (load<U64>((arg6 + 1036u), 0u)));
    store<U64>(arg1, 9380, (load<U64>((arg6 + 1028u), 0u)));
    arg2 = arg6 + 1056u;
    store<U32>((arg1 + 9408u), 0u, load<U32>(arg2, 0));
    arg3 = arg6 + 1048u;
    store<U64>(arg1, 9400, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 9420u), 0u, (load<U64>((arg6 + 1068u), 0u)));
    store<U64>(arg1, 9412, (load<U64>((arg6 + 1060u), 0u)));
    store<U8>(arg1, 9432, U32(load<U8>((arg6 + 1080u), 0u)));
    store<U8>(arg1, 9448, U32(load<U8>((arg6 + 1096u), 0u)));
    store<U32>((recordwriters367((arg1 + 9456u), (arg6 + 1104u))), 0u, 4428252u);
    store<U16>(arg1, 10084, U32(load<U16>((arg6 + 1732u), 0u)));
    store<U64>(arg1, 10088, (load<U64>((arg6 + 1736u), 0u)));
    store<U64>((arg1 + 10093u), 0u, (load<U64>((arg6 + 1741u), 0u)));
    store<U16>(arg1, 10108, U32(load<U16>((arg6 + 1756u), 0u)));
    store<U32>(arg1, 10112, (load<U32>((arg6 + 1760u), 0u)));
    store<U8>((arg1 + 10132u), 0u, U32(load<U8>((arg6 + 1780u), 0u)));
    store<U64>((arg1 + 10124u), 0u, (load<U64>((arg6 + 1772u), 0u)));
    store<U64>(arg1, 10116, (load<U64>((arg6 + 1764u), 0u)));
    arg2 = arg6 + 1792u;
    store<U32>((arg1 + 10144u), 0u, load<U32>(arg2, 0));
    arg3 = arg6 + 1784u;
    store<U64>(arg1, 10136, load<U64>(arg3, 0));
    store<U32>(arg2, 0, 0u);
    store<U64>(arg3, 0, 0ull);
    store<U64>((arg1 + 10156u), 0u, (load<U64>((arg6 + 1804u), 0u)));
    store<U64>(arg1, 10148, (load<U64>((arg6 + 1796u), 0u)));
    store<U32>(arg1, 10168, (load<U32>((arg6 + 1816u), 0u)));
    word0 = copymemory((arg1 + 10172u), (arg6 + 1820u), 108u);
    store<U32>(arg1, 10284, (load<U32>((arg6 + 1932u), 0u)));
    word0 = copymemory((arg1 + 10288u), (arg6 + 1936u), 148u);
    store<U8>(arg1, 10672, 0u);
    store<U8>(arg1, 10448, 0u);
    store<U32>(arg1, 10444, 1u);
    return arg1;
}

// 原函式 2197
void buffers2197(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, real0;
    frame = clientmem::pushframe(192);
    value4 = arg2 + 228u;
    if (load<U8>(arg2, 332)) goto done2;
    value11 = load<F32>(arg3, 12);
    value12 = load<F32>(arg3, 8);
    value13 = load<F32>(arg3, 4);
    value14 = load<F32>(arg3, 0);
    arg3 = 1u;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    value5 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    if (!U32(load<U8>((value5 + 24824u), 0u))) {
        real0 = 0.0f;
        goto done3;
    }
    real0 = 0.0f;
    if (!load<U8>(value5, 24808)) goto done3;
    if (load<U8>(arg2, 212)) goto done5;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<F32>(frame, 36, value11);
    store<F32>(frame, 32, value12);
    store<F32>(frame, 28, value13);
    store<F32>(frame, 24, value14);
    store<U32>(frame, 20, 4294967295u);
    arg3 = frame + 40u;
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    recordwriters2196((frame + 184u), (arg2 + 4u), (arg2 + 52u));
    word0 = copymemory((arg2 + 68u), arg3, 144u);
    if (load<U8>(arg2, 212)) goto done5;
    store<U8>(arg2, 212, 1u);
done5:;
    value9 = load<F32>(arg2, 88);
    value8 = load<F32>(arg2, 84);
    value10 = load<F32>(arg2, 80);
    value7 = load<F32>(arg2, 76);
    value6 = load<F32>(arg2, 72);
    arg3 = U32(!load<U8>(arg2, 332));
    real0 = load<F32>(arg2, 68);
done3:;
    value15 = real0;
    store<U64>(arg2, 324, 4864450548646150144ull);
    store<U64>(arg2, 316, 4864450548646150144ull);
    store<U64>(arg2, 308, 4864450548646150144ull);
    store<F32>(arg2, 300, value12);
    store<F32>(arg2, 292, value14);
    store<F32>(arg2, 288, value9);
    store<F32>(arg2, 284, value8);
    store<F32>(arg2, 280, value10);
    store<F32>(arg2, 276, value7);
    store<F32>(arg2, 272, value6);
    store<F32>(arg2, 268, value15);
    store<F32>(arg2, 264, value11);
    store<F32>(arg2, 260, value12);
    store<F32>(arg2, 256, value13);
    store<F32>(arg2, 252, value14);
    store<F32>(arg2, 304, (__builtin_wasm_max_f32((value11 - value9), 0.0f)));
    store<F32>(arg2, 296, (__builtin_wasm_max_f32((value13 - value6), 0.0f)));
    store<F32>(arg2, 248, ((value9 + 0.0f) + 260.0f));
    store<F32>(arg2, 240, ((value10 + 0.0f) + 260.0f));
    store<F32>(arg2, 232, ((value6 + 0.0f) + 260.0f));
    store<F32>(arg2, 244, (__builtin_wasm_max_f32((U32(value8 > 0.0f) ? value8 : 0.0f), 260.0f)));
    store<F32>(arg2, 236, (__builtin_wasm_max_f32((U32(value7 > 0.0f) ? value7 : 0.0f), 260.0f)));
    store<F32>(arg2, 228, (__builtin_wasm_max_f32((U32(value15 > 0.0f) ? value15 : 0.0f), 260.0f)));
    if (!arg3) goto done2;
    store<U8>(arg2, 332, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 192);
}

// 原函式 2202
void buffers2202(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 real0, real1;
    frame = clientmem::pushframe(8864);
    value4 = arg2 + 888u;
    if (load<U8>(arg2, 9712)) goto done2;
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    arg3 = load<U8>(arg2, 0);
    if (!arg3) {
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        store<U64>(value4, 0, 0ull);
        goto done3;
    }
    value5 = arg2 + 4u;
    value9 = value5 + (arg3 << 2);
    value6 = 4294967295u;
    value7 = frame + 8856u;
    do {
        value8 = load<U32>(value5, 0);
        ++value6;
        arg3 = (frame + 16u) + (value6 * 40u);
        store<U64>(arg3, 32, load<U64>(frame, 8));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        word0 = load<U32>(value8, 0) + 4706144u;
        if (load<U8>(word0, 0)) {
            recordwriters2201((frame + 8840u), (value8 + 16u), frame);
            value12 = load<F32>(frame, 8852);
            value13 = load<F32>(frame, 8844);
            value14 = load<F32>(frame, 8848);
            value10 = load<F32>(frame, 8856);
            value11 = load<F32>(frame, 8840);
            real0 = load<F32>(frame, 8860);
            goto done6;
        }
        store<U64>(value7, 0, 0ull);
        store<U64>((frame + 8848u), 0u, 0ull);
        store<U64>(frame, 8840, 0ull);
        value12 = 0.0f;
        value13 = 0.0f;
        value14 = 0.0f;
        value10 = 0.0f;
        value11 = 0.0f;
        real0 = 0.0f;
    done6:;
        value15 = real0;
        store<U64>(arg3, 56, load<U64>(value7, 0));
        store<U64>(arg3, 48, (load<U64>((frame + 8848u), 0u)));
        store<U64>(arg3, 40, load<U64>(frame, 8840));
        store<F32>(frame, 20, (value13 + load<F32>(frame, 20)));
        store<F32>(frame, 36, (value15 + load<F32>(frame, 36)));
        store<F32>(frame, 28, (value12 + load<F32>(frame, 28)));
        value12 = load<F32>(frame, 16);
        store<F32>(frame, 16, (U32(value11 > value12) ? value11 : value12));
        value11 = load<F32>(frame, 32);
        store<F32>(frame, 32, (U32(value10 > value11) ? value10 : value11));
        value10 = load<F32>(frame, 24);
        store<F32>(frame, 24, (U32(value10 < value14) ? value14 : value10));
        real1 = load<F32>(frame, 4) - value13;
        store<F32>(frame, 4, __builtin_wasm_max_f32(real1, 0.0f));
        real1 = load<F32>(frame, 12) - value15;
        store<F32>(frame, 12, __builtin_wasm_max_f32(real1, 0.0f));
        value5 = value5 + 4u;
        word0 = value5;
    } while (word0 != value9);
    arg3 = U32(load<U8>(arg2, 9712));
    word0 = copymemory(value4, (frame + 16u), 8824u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 9712, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 8864);
}

// 原函式 2210
void buffers2210(U32 input) {
    U32 value1 = 0, frame = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 real1, real2;
    frame = clientmem::pushframe(432);
    value3 = load<U32>(input, 0);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value3, 4) + (value1 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    value5 = paths389(5184816u);
    value6 = load<F32>(5184856u, 0);
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    value8 = load<F32>(5184860u, 0);
    value7 = F32((F64(value8) * 1.4));
    store<F32>(value1, 60, value7);
    store<F32>(value1, 52, value7);
    store<F32>(value1, 44, value7);
    word0 = value1;
    real1 = value5;
    value5 = value8 * value6;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value5);
    store<F32>(value1, 48, value5);
    store<F32>(value1, 40, value5);
    value1 = load<U32>(value3, 12);
    store<F32>(value1, 4, (load<F32>(value1, 4) + value7));
    store<F32>(value1, 20, (load<F32>(value1, 20) + value7));
    store<F32>(value1, 12, (load<F32>(value1, 12) + value7));
    value6 = load<F32>(value1, 0);
    store<F32>(value1, 0, (U32(value5 > value6) ? value5 : value6));
    value6 = load<F32>(value1, 16);
    store<F32>(value1, 16, (U32(value5 > value6) ? value5 : value6));
    value6 = load<F32>(value1, 8);
    store<F32>(value1, 8, (U32(value5 > value6) ? value5 : value6));
    value1 = load<U32>(value3, 8);
    real1 = load<F32>(value1, 4) - value7;
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12) - value7;
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value3 = load<U32>(input, 0);
    value1 = load<U32>(value3, 0);
    word0 = value1;
    value1 = load<U32>(value1, 0) + 1u;
    store<U32>(word0, 0, value1);
    value1 = load<U32>(value3, 4) + (value1 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value1, 32, load<U64>(value4, 8));
    store<U64>(value1, 24, load<U64>(value4, 0));
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value1, 56, 4692750811720056832ull);
    store<U64>(value1, 48, 4692750811720056832ull);
    store<U64>(value1, 40, 4692750811720056832ull);
    value1 = load<U32>(value3, 12);
    real1 = load<F32>(value1, 0);
    store<F32>(value1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 16);
    store<F32>(value1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 8);
    store<F32>(value1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value1, 4, (load<F32>(value1, 4) + 10.0f));
    store<F32>(value1, 20, (load<F32>(value1, 20) + 10.0f));
    store<F32>(value1, 12, (load<F32>(value1, 12) + 10.0f));
    value1 = load<U32>(value3, 8);
    real1 = load<F32>(value1, 4) + -10.0f;
    store<F32>(value1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value1, 12) + -10.0f;
    store<F32>(value1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value1 = load<U32>(input, 0);
    input = load<U32>(value1, 0);
    word0 = input;
    input = load<U32>(input, 0) + 1u;
    store<U32>(word0, 0, input);
    input = load<U32>(value1, 4) + (input * 40u);
    value3 = load<U32>(value1, 8);
    store<U64>(input, 32, load<U64>(value3, 8));
    store<U64>(input, 24, load<U64>(value3, 0));
    if (load<U8>(5185292u, 0)) goto done4;
    input = load<U32>(value1, 8);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(input, 8));
    store<U64>(frame, 24, load<U64>(input, 0));
    store<U32>(frame, 20, 4294967295u);
    input = frame + 40u;
    store<U32>(frame, 12, input);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, input);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 424, frame);
    recordwriters2209((frame + 424u), load<U32>(5184868u, 0));
    word0 = copymemory(5184908u, input, 384u);
    if (load<U8>(5185292u, 0)) goto done4;
    store<U8>(5185292u, 0, 1u);
done4:;
    value5 = load<F32>(5184908u, 0);
    value7 = load<F32>(5184912u, 0);
    value6 = load<F32>(5184916u, 0);
    value9 = load<F32>(5184920u, 0);
    value8 = load<F32>(5184924u, 0);
    word0 = load<U32>(value1, 4);
    word1 = load<U32>(value1, 0);
    input = word0 + (load<U32>(word1, 0) * 40u);
    value10 = load<F32>(5184928u, 0);
    store<F32>(input, 60, value10);
    store<F32>(input, 56, value8);
    store<F32>(input, 52, value9);
    store<F32>(input, 48, value6);
    store<F32>(input, 44, value7);
    store<F32>(input, 40, value5);
    input = load<U32>(value1, 12);
    store<F32>(input, 4, (value7 + load<F32>(input, 4)));
    store<F32>(input, 20, (value10 + load<F32>(input, 20)));
    store<F32>(input, 12, (value9 + load<F32>(input, 12)));
    value9 = load<F32>(input, 0);
    store<F32>(input, 0, (U32(value5 > value9) ? value5 : value9));
    value5 = load<F32>(input, 16);
    store<F32>(input, 16, (U32(value5 < value8) ? value8 : value5));
    value5 = load<F32>(input, 8);
    store<F32>(input, 8, (U32(value5 < value6) ? value6 : value5));
    input = load<U32>(value1, 8);
    real1 = load<F32>(input, 4) - value7;
    store<F32>(input, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(input, 12) - value10;
    store<F32>(input, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 432);
}

// 原函式 2211
void buffers2211(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, real1;
    frame = clientmem::pushframe(192);
    if (load<U8>(5185448u, 0)) goto done2;
    value3 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 4);
    value5 = load<F32>(arg2, 8);
    value6 = load<F32>(arg2, 12);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    real1 = (__builtin_wasm_max_f32((value6 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 36, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value5 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 32, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value4 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 28, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = (__builtin_wasm_max_f32((value3 + -10.0f), 0.0f)) + -20.0f;
    store<F32>(frame, 24, __builtin_wasm_max_f32(real1, 0.0f));
    store<U32>(frame, 20, 4294967295u);
    arg2 = frame + 40u;
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    buffers2210((frame + 184u));
    word0 = copymemory(5185304u, arg2, 144u);
    if (load<U8>(5185448u, 0)) goto done2;
    store<U8>(5185448u, 0, 1u);
done2:;
    value3 = load<F32>(5185304u, 0);
    value4 = load<F32>(5185308u, 0);
    value5 = load<F32>(5185312u, 0);
    value6 = load<F32>(5185316u, 0);
    value7 = load<F32>(5185320u, 0);
    store<F32>(arg1, 20, ((load<F32>(5185324u, 0) + 20.0f) + 10.0f));
    store<F32>(arg1, 16, ((value7 + 20.0f) + 10.0f));
    store<F32>(arg1, 12, ((value6 + 20.0f) + 10.0f));
    store<F32>(arg1, 8, ((value5 + 20.0f) + 10.0f));
    store<F32>(arg1, 4, ((value4 + 20.0f) + 10.0f));
    store<F32>(arg1, 0, ((value3 + 20.0f) + 10.0f));
    clientmem::popframe(frame, 192);
}

// 原函式 2218
void buffers2218(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, value27 = 0, value29 = 0, word0;
    frame = clientmem::pushframe(4400);
    store<U32>(frame, 8, load<U32>(arg2, 8));
    store<U64>(frame, 12, load<U64>(arg2, 12));
    store<U64>(frame, 20, load<U64>(arg2, 20));
    store<U64>(frame, 28, load<U64>(arg2, 28));
    store<U64>(frame, 36, load<U64>(arg2, 36));
    store<U64>(frame, 44, load<U64>(arg2, 44));
    store<U64>(frame, 52, load<U64>(arg2, 52));
    store<U32>(frame, 60, load<U32>(arg2, 60));
    value3 = frame + 64u;
    store<U64>(value3, 0, (load<U64>((arg2 + 64u), 0u)));
    store<U64>(frame, 72, load<U64>(arg2, 72));
    store<U64>(frame, 80, load<U64>(arg2, 80));
    store<U64>(frame, 88, load<U64>(arg2, 88));
    value5 = recordwriters367((frame + 96u), (arg2 + 96u));
    store<U32>(value5, 0, 4428312u);
    const U32 copydest = copymemory((frame + 724u), (arg2 + 724u), 149u);
    value14 = recordwriters367((frame + 880u), (arg2 + 880u));
    store<U32>(value14, 0, 4428252u);
    value6 = frame + 1508u;
    store<U16>(value6, 0, U32(load<U16>((arg2 + 1508u), 0u)));
    value7 = frame + 1512u;
    store<U64>(value7, 0, (load<U64>((arg2 + 1512u), 0u)));
    value8 = frame + 1520u;
    store<U64>(value8, 0, (load<U64>((arg2 + 1520u), 0u)));
    value9 = frame + 1528u;
    store<U64>(value9, 0, (load<U64>((arg2 + 1528u), 0u)));
    value15 = recordwriters367((frame + 1536u), (arg2 + 1536u));
    store<U32>(value15, 0, 4428252u);
    value10 = frame + 2164u;
    store<U16>(value10, 0, U32(load<U16>((arg2 + 2164u), 0u)));
    value16 = frame + 2168u;
    store<U64>(value16, 0, (load<U64>((arg2 + 2168u), 0u)));
    value11 = frame + 2176u;
    store<U64>(value11, 0, (load<U64>((arg2 + 2176u), 0u)));
    value12 = frame + 2184u;
    store<U64>(value12, 0, (load<U64>((arg2 + 2184u), 0u)));
    value13 = frame + 2192u;
    store<U8>(value13, 0, U32(load<U8>((arg2 + 2192u), 0u)));
    value17 = frame + 2212u;
    store<U64>(value17, 0, load<U64>(frame, 12));
    value18 = frame + 2220u;
    store<U64>(value18, 0, load<U64>(frame, 20));
    value19 = frame + 2228u;
    store<U64>(value19, 0, load<U64>(frame, 28));
    value20 = frame + 2236u;
    store<U64>(value20, 0, load<U64>(frame, 36));
    value21 = frame + 2244u;
    store<U64>(value21, 0, load<U64>(frame, 44));
    value22 = frame + 2252u;
    store<U64>(value22, 0, load<U64>(frame, 52));
    value23 = frame + 2260u;
    store<U32>(value23, 0, load<U32>(frame, 60));
    store<U32>(frame, 2208, load<U32>(frame, 8));
    value24 = frame + 2264u;
    store<U64>(value24, 0, load<U64>(value3, 0));
    value25 = frame + 2272u;
    store<U64>(value25, 0, load<U64>(frame, 72));
    value26 = frame + 2280u;
    store<U64>(value26, 0, load<U64>(frame, 80));
    value27 = frame + 2288u;
    store<U64>(value27, 0, load<U64>(frame, 88));
    arg2 = recordwriters367((frame + 2296u), value5);
    store<U32>(arg2, 0, 4428312u);
    const U32 copydest2 = copymemory((frame + 2924u), copydest, 149u);
    value3 = recordwriters367((frame + 3080u), value14);
    store<U32>(value3, 0, 4428252u);
    value29 = frame + 3708u;
    store<U16>(value29, 0, U32(load<U16>(value6, 0)));
    value6 = frame + 3712u;
    store<U64>(value6, 0, load<U64>(value7, 0));
    value7 = frame + 3720u;
    store<U64>(value7, 0, load<U64>(value8, 0));
    value8 = frame + 3728u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    value4 = recordwriters367((frame + 3736u), value15);
    store<U32>(value4, 0, 4428252u);
    value9 = frame + 4364u;
    store<U16>(value9, 0, U32(load<U16>(value10, 0)));
    value10 = frame + 4392u;
    store<U8>(value10, 0, U32(load<U8>(value13, 0)));
    value13 = frame + 4384u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    value12 = frame + 4376u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    value11 = frame + 4368u;
    store<U64>(value11, 0, load<U64>(value16, 0));
    store<U32>(arg1, 16, load<U32>(frame, 2208));
    store<U64>(arg1, 20, load<U64>(value17, 0));
    store<U64>(arg1, 28, load<U64>(value18, 0));
    store<U64>(arg1, 36, load<U64>(value19, 0));
    store<U64>(arg1, 44, load<U64>(value20, 0));
    store<U64>(arg1, 52, load<U64>(value21, 0));
    store<U64>(arg1, 60, load<U64>(value22, 0));
    store<U32>(arg1, 68, load<U32>(value23, 0));
    store<U64>(arg1, 72, load<U64>(value24, 0));
    store<U64>(arg1, 80, load<U64>(value25, 0));
    store<U64>(arg1, 88, load<U64>(value26, 0));
    store<U64>(arg1, 96, load<U64>(value27, 0));
    store<U32>((recordwriters367((arg1 + 104u), arg2)), 0u, 4428312u);
    word0 = copymemory((arg1 + 732u), copydest2, 149u);
    store<U32>((recordwriters367((arg1 + 888u), value3)), 0u, 4428252u);
    store<U16>((arg1 + 1516u), 0u, U32(load<U16>(value29, 0)));
    store<U64>((arg1 + 1520u), 0u, load<U64>(value6, 0));
    store<U64>((arg1 + 1528u), 0u, load<U64>(value7, 0));
    store<U64>((arg1 + 1536u), 0u, load<U64>(value8, 0));
    store<U32>((recordwriters367((arg1 + 1544u), value4)), 0u, 4428252u);
    store<U16>((arg1 + 2172u), 0u, U32(load<U16>(value9, 0)));
    store<U64>((arg1 + 2176u), 0u, load<U64>(value11, 0));
    store<U64>((arg1 + 2184u), 0u, load<U64>(value12, 0));
    store<U64>((arg1 + 2192u), 0u, load<U64>(value13, 0));
    store<U8>((arg1 + 2200u), 0u, U32(load<U8>(value10, 0)));
    store<U32>(arg2, 0, 4428312u);
    word0 = owners370(value4);
    word0 = owners370(value3);
    word0 = owners370(arg2);
    store<U32>(value5, 0, 4428312u);
    word0 = owners370(value15);
    word0 = owners370(value14);
    word0 = owners370(value5);
    clientmem::popframe(frame, 4400);
}

// 原函式 2219
void buffers2219(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value27 = 0, word0;
    frame = clientmem::pushframe(4384);
    store<U32>(frame, 0, load<U32>(arg2, 0));
    store<U64>(frame, 12, load<U64>(arg2, 12));
    store<U64>(frame, 20, load<U64>(arg2, 20));
    store<U64>(frame, 28, load<U64>(arg2, 28));
    store<U64>(frame, 36, load<U64>(arg2, 36));
    store<U64>(frame, 44, load<U64>(arg2, 44));
    store<U32>(frame, 52, load<U32>(arg2, 52));
    store<U64>(frame, 4, load<U64>(arg2, 4));
    value3 = frame + 64u;
    store<U64>(value3, 0, (load<U64>((arg2 + 64u), 0u)));
    store<U64>(frame, 72, load<U64>(arg2, 72));
    store<U64>(frame, 80, load<U64>(arg2, 80));
    store<U64>(frame, 56, load<U64>(arg2, 56));
    value5 = recordwriters367((frame + 88u), (arg2 + 88u));
    store<U32>(value5, 0, 4428312u);
    const U32 copydest = copymemory((frame + 716u), (arg2 + 716u), 149u);
    value14 = recordwriters367((frame + 872u), (arg2 + 872u));
    store<U32>(value14, 0, 4428252u);
    value6 = frame + 1500u;
    store<U16>(value6, 0, U32(load<U16>((arg2 + 1500u), 0u)));
    value7 = frame + 1504u;
    store<U64>(value7, 0, (load<U64>((arg2 + 1504u), 0u)));
    value8 = frame + 1512u;
    store<U64>(value8, 0, (load<U64>((arg2 + 1512u), 0u)));
    value9 = frame + 1520u;
    store<U64>(value9, 0, (load<U64>((arg2 + 1520u), 0u)));
    value15 = recordwriters367((frame + 1528u), (arg2 + 1528u));
    store<U32>(value15, 0, 4428252u);
    value10 = frame + 2156u;
    store<U16>(value10, 0, U32(load<U16>((arg2 + 2156u), 0u)));
    value16 = frame + 2160u;
    store<U64>(value16, 0, (load<U64>((arg2 + 2160u), 0u)));
    value11 = frame + 2168u;
    store<U64>(value11, 0, (load<U64>((arg2 + 2168u), 0u)));
    value12 = frame + 2176u;
    store<U64>(value12, 0, (load<U64>((arg2 + 2176u), 0u)));
    value13 = frame + 2184u;
    store<U8>(value13, 0, U32(load<U8>((arg2 + 2184u), 0u)));
    value17 = frame + 2204u;
    store<U64>(value17, 0, load<U64>(frame, 12));
    value18 = frame + 2212u;
    store<U64>(value18, 0, load<U64>(frame, 20));
    value19 = frame + 2220u;
    store<U64>(value19, 0, load<U64>(frame, 28));
    value20 = frame + 2228u;
    store<U64>(value20, 0, load<U64>(frame, 36));
    value21 = frame + 2236u;
    store<U64>(value21, 0, load<U64>(frame, 44));
    value22 = frame + 2244u;
    store<U32>(value22, 0, load<U32>(frame, 52));
    store<U32>(frame, 2192, load<U32>(frame, 0));
    store<U64>(frame, 2196, load<U64>(frame, 4));
    value23 = frame + 2256u;
    store<U64>(value23, 0, load<U64>(value3, 0));
    value24 = frame + 2264u;
    store<U64>(value24, 0, load<U64>(frame, 72));
    value25 = frame + 2272u;
    store<U64>(value25, 0, load<U64>(frame, 80));
    store<U64>(frame, 2248, load<U64>(frame, 56));
    arg2 = recordwriters367((frame + 2280u), value5);
    store<U32>(arg2, 0, 4428312u);
    const U32 copydest2 = copymemory((frame + 2908u), copydest, 149u);
    value3 = recordwriters367((frame + 3064u), value14);
    store<U32>(value3, 0, 4428252u);
    value27 = frame + 3692u;
    store<U16>(value27, 0, U32(load<U16>(value6, 0)));
    value6 = frame + 3696u;
    store<U64>(value6, 0, load<U64>(value7, 0));
    value7 = frame + 3704u;
    store<U64>(value7, 0, load<U64>(value8, 0));
    value8 = frame + 3712u;
    store<U64>(value8, 0, load<U64>(value9, 0));
    value4 = recordwriters367((frame + 3720u), value15);
    store<U32>(value4, 0, 4428252u);
    value9 = frame + 4348u;
    store<U16>(value9, 0, U32(load<U16>(value10, 0)));
    value10 = frame + 4376u;
    store<U8>(value10, 0, U32(load<U8>(value13, 0)));
    value13 = frame + 4368u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    value12 = frame + 4360u;
    store<U64>(value12, 0, load<U64>(value11, 0));
    value11 = frame + 4352u;
    store<U64>(value11, 0, load<U64>(value16, 0));
    store<U32>(arg1, 8, load<U32>(frame, 2192));
    store<U64>(arg1, 12, load<U64>(frame, 2196));
    store<U64>(arg1, 20, load<U64>(value17, 0));
    store<U64>(arg1, 28, load<U64>(value18, 0));
    store<U64>(arg1, 36, load<U64>(value19, 0));
    store<U64>(arg1, 44, load<U64>(value20, 0));
    store<U64>(arg1, 52, load<U64>(value21, 0));
    store<U32>(arg1, 60, load<U32>(value22, 0));
    store<U64>((arg1 + 64u), 0u, load<U64>(frame, 2248));
    store<U64>(arg1, 72, load<U64>(value23, 0));
    store<U64>(arg1, 80, load<U64>(value24, 0));
    store<U64>(arg1, 88, load<U64>(value25, 0));
    store<U32>((recordwriters367((arg1 + 96u), arg2)), 0u, 4428312u);
    word0 = copymemory((arg1 + 724u), copydest2, 149u);
    store<U32>((recordwriters367((arg1 + 880u), value3)), 0u, 4428252u);
    store<U16>((arg1 + 1508u), 0u, U32(load<U16>(value27, 0)));
    store<U64>((arg1 + 1512u), 0u, load<U64>(value6, 0));
    store<U64>((arg1 + 1520u), 0u, load<U64>(value7, 0));
    store<U64>((arg1 + 1528u), 0u, load<U64>(value8, 0));
    store<U32>((recordwriters367((arg1 + 1536u), value4)), 0u, 4428252u);
    store<U16>((arg1 + 2164u), 0u, U32(load<U16>(value9, 0)));
    store<U64>((arg1 + 2168u), 0u, load<U64>(value11, 0));
    store<U64>((arg1 + 2176u), 0u, load<U64>(value12, 0));
    store<U64>((arg1 + 2184u), 0u, load<U64>(value13, 0));
    store<U8>((arg1 + 2192u), 0u, U32(load<U8>(value10, 0)));
    store<U32>(arg2, 0, 4428312u);
    word0 = owners370(value4);
    word0 = owners370(value3);
    word0 = owners370(arg2);
    store<U32>(value5, 0, 4428312u);
    word0 = owners370(value15);
    word0 = owners370(value14);
    word0 = owners370(value5);
    clientmem::popframe(frame, 4384);
}

// 原函式 2255
void buffers2255(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    frame = clientmem::pushframe(384);
    value4 = arg2 + 14988u;
    if (load<U8>(arg2, 15332)) goto done2;
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    arg3 = load<U8>(arg2, 0);
    if (!arg3) {
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        store<U64>(value4, 0, 0ull);
        goto done3;
    }
    value5 = arg2 + 8u;
    value7 = value5 + (arg3 * 1872u);
    value6 = 4294967295u;
    value10 = load<F32>(frame, 8);
    value11 = load<F32>(frame, 0);
    do {
        ++value6;
        arg3 = (frame + 16u) + (value6 * 40u);
        store<U64>(arg3, 32, load<U64>(frame, 8));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        recordwriters2254((frame + 360u), value5, frame);
        store<U64>(arg3, 56, load<U64>(frame, 376));
        store<U64>(arg3, 48, load<U64>(frame, 368));
        store<U64>(arg3, 40, load<U64>(frame, 360));
        value12 = load<F32>(frame, 360);
        store<F32>(frame, 16, (value12 + load<F32>(frame, 16)));
        value8 = load<F32>(frame, 364);
        value9 = load<F32>(frame, 20);
        store<F32>(frame, 20, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 380);
        value9 = load<F32>(frame, 36);
        store<F32>(frame, 36, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 372);
        value9 = load<F32>(frame, 28);
        store<F32>(frame, 28, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 376);
        store<F32>(frame, 32, (value8 + load<F32>(frame, 32)));
        real1 = load<F32>(frame, 368);
        store<F32>(frame, 24, (real1 + load<F32>(frame, 24)));
        value10 = __builtin_wasm_max_f32((value10 - value8), 0.0f);
        store<F32>(frame, 8, value10);
        value11 = __builtin_wasm_max_f32((value11 - value12), 0.0f);
        store<F32>(frame, 0, value11);
        value5 = value5 + 1872u;
        word0 = value5;
    } while (word0 != value7);
    arg3 = U32(load<U8>(arg2, 15332));
    word0 = copymemory(value4, (frame + 16u), 344u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 15332, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 384);
}

// 原函式 2346
void buffers2346(U32 arg1, U32 arg2, U64 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1;
    U64 value14 = 0, value15 = 0, value16 = 0, wide0;
    value6 = arg4 >> 7;
    value15 = (U64((arg4 & 127u))) * 72340172838076673ull;
    value10 = load<U32>(arg2, 4);
    value11 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 12);
    value9 = U32((arg3 >> (32ull & 63)));
    if (!value9) {
    repeat7:;
        value9 = value6 & value7;
        value14 = load<U64>((value11 + value9), 0u);
        arg3 = value14 ^ value15;
        arg3 = ((arg3 ^ 18446744073709551615ull) & (arg3 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg3)) {
            do {
                value6 = ((U32(U64(__builtin_ctzg(arg3, 64))) >> 3) + value9) & value7;
                if ((load<U64>((value10 + (value6 * 12u)), 0u)) < 4294967296ull) goto done5;
                arg3 = (arg3 - 1ull) & arg3;
                wide0 = arg3;
            } while (!U32(!wide0));
        }
        word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done4;
        value8 = value8 + 8u;
        value6 = value8 + value9;
        goto repeat7;
    }
    value13 = U32(arg3);
repeat10:;
    value12 = value6 & value7;
    value14 = load<U64>((value11 + value12), 0u);
    arg3 = value14 ^ value15;
    arg3 = ((arg3 ^ 18446744073709551615ull) & (arg3 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg3)) {
        do {
            value6 = ((U32(U64(__builtin_ctzg(arg3, 64))) >> 3) + value12) & value7;
            value16 = load<U64>((value10 + (value6 * 12u)), 0u);
            if (value9 == (U32((value16 >> (32ull & 63))))) {
                if (!comparebytes(U32(value16), value13, value9)) goto done5;
            }
            arg3 = (arg3 - 1ull) & arg3;
            wide0 = arg3;
        } while (wide0 != 0ull);
    }
    word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done4;
    value8 = value8 + 8u;
    value6 = value8 + value12;
    goto repeat10;
done5:;
    if (!(value6 != 4294967295u)) {
    done4:;
        value6 = claimsliceslot(arg2, arg4);
        arg6 = load<U32>(arg6, 0);
        value7 = value6 * 12u;
        value8 = value7 + load<U32>(arg2, 4);
        word1 = load<U32>(arg5, 0);
        store<U64>(value8, 0, load<U64>(word1, 0));
        store<U32>(value8, 8, load<U32>(arg6, 0));
        arg5 = arg4 & 127u;
        store<U8>((value6 + load<U32>(arg2, 0)), 0u, arg5);
        arg4 = 1u;
        word0 = load<U32>(arg2, 0);
        arg6 = load<U32>(arg2, 12);
        store<U8>((word0 + ((arg6 & (value6 - 8u)) + (arg6 & 7u))), 1u, arg5);
        arg5 = load<U32>(arg2, 4) + value7;
        word0 = value6 + load<U32>(arg2, 0);
        goto done2;
    }
    arg5 = value10 + (value6 * 12u);
    arg4 = 0u;
    word0 = value6 + value11;
done2:;
    arg2 = word0;
    store<U8>(arg1, 8, arg4);
    store<U32>(arg1, 4, arg5);
    store<U32>(arg1, 0, arg2);
}

// 原函式 2373
void buffers2373(U32 arg1, U32 arg2, F64 arg3, F64 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, word0, word1, word2;
    F64 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F64 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F64 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F64 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    F64 value43 = 0, decimal0, decimal1, decimal2, decimal3;
    U64 value44 = 0;
    frame = clientmem::pushframe(416);
    value24 = load<F64>(arg2, 8);
    value19 = load<F64>(arg2, 0);
    value37 = load<F64>(arg2, 16);
    switch ((arg6 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done3;
        default: goto done2;
    }
done5:;
    value10 = 4u;
    store<U32>(frame, 280, 4u);
    store<U64>(frame, 272, 0ull);
    store<U64>(frame, 296, load<U64>(arg5, 8));
    store<U64>(frame, 288, load<U64>(arg5, 0));
    value20 = load<F64>(arg5, 16);
    store<F64>(frame, 312, load<F64>(arg5, 8));
    store<F64>(frame, 304, value20);
    store<U64>(frame, 320, load<U64>(arg5, 16));
    store<U64>(frame, 328, load<U64>(arg5, 24));
    value20 = load<F64>(arg5, 0);
    store<F64>(frame, 344, load<F64>(arg5, 24));
    store<F64>(frame, 336, value20);
    goto done2;
done4:;
    value25 = load<F64>(arg5, 32);
    value10 = 2u;
    store<U32>(frame, 280, 2u);
    store<F64>(frame, 272, value25);
    store<U64>(frame, 296, load<U64>(arg5, 8));
    store<U64>(frame, 288, load<U64>(arg5, 0));
    store<U64>(frame, 304, load<U64>(arg5, 16));
    store<U64>(frame, 312, load<U64>(arg5, 24));
    goto done2;
done3:;
    store<U64>(frame, 272, 0ull);
    value10 = load<U32>(arg5, 0);
    store<U32>(frame, 280, value10);
    if (S32(value10) <= 0) goto done2;
    word0 = copymemory((frame + 288u), (arg5 + 8u), (value10 << 4));
done2:;
    arg2 = 0u;
    store<U32>(frame, 264, 0u);
    value32 = 0.0 - arg4;
    value33 = 0.0 - arg3;
    value29 = ((value19 * 0.0) + value24) + 0.0;
    value30 = (value19 + (value24 * -0.0)) + 0.0;
    arg5 = 1u;
    value11 = frame + 288u;
    if (S32(value10) <= 1) {
        value8 = value10 - 1u;
        value14 = value8 & 1u;
        goto done6;
    }
    value24 = value33 + (value32 * 0.0);
    decimal0 = load<F64>(frame, 288) * value24;
    value19 = (value33 * -0.0) + value32;
    value20 = decimal0 + (value19 * load<F64>(frame, 296));
    value8 = value10 - 1u;
    value14 = value8 & 1u;
    if (value10 != 2u) {
        arg6 = value8 & 4294967294u;
        do {
            value7 = arg5 + 1u;
            value9 = value11 + (value7 << 4);
            decimal0 = load<F64>(value9, 0) * value24;
            value22 = decimal0 + (value19 * load<F64>(value9, 8));
            value9 = value11 + (arg5 << 4);
            decimal1 = load<F64>(value9, 0) * value24;
            value21 = decimal1 + (value19 * load<F64>(value9, 8));
            value9 = value20 < value21;
            value20 = value9 ? value21 : value20;
            value15 = value20 < value22;
            value20 = value15 ? value22 : value20;
            arg2 = value15 ? value7 : (value9 ? arg5 : arg2);
            arg5 = arg5 + 2u;
            value13 = value13 + 2u;
            word0 = value13;
        } while (word0 != arg6);
        if (!value14) goto done6;
        arg5 = value8 | 1u;
    }
    word1 = arg2;
    arg2 = value11 + (arg5 << 4);
    decimal2 = load<F64>(arg2, 0) * value24;
    word2 = (decimal2 + (value19 * load<F64>(arg2, 8))) > value20;
    arg2 = word2 ? arg5 : word1;
done6:;
    arg2 = (frame + 272u) + (arg2 << 4);
    value24 = load<F64>(arg2, 24);
    value19 = load<F64>(arg2, 16);
    store<U64>(arg1, 16, 0ull);
    store<U32>(arg1, 0, 0u);
    store<U64>(arg1, 24, 0ull);
    store<U64>(arg1, 32, 0ull);
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 8, 4607182418800017408ull);
    value22 = value29 - ((value24 + (value19 * 0.0)) + 0.0);
    value21 = value30 - ((value19 + (value24 * -0.0)) + 0.0);
    arg6 = value8 | 1u;
    value15 = value8 & 4294967294u;
    value41 = value37 + value25;
    value7 = frame + 64u;
    value16 = U32(S32(value10) < 2);
    value24 = 0.0;
    value8 = 0u;
    value25 = 0.0;
    value9 = 0u;
repeat12:;
    value20 = (value21 * value21) + (value22 * value22);
    value26 = F64(__builtin_sqrtf(F32(value20)));
    if (!((value26 - value41) > 9.999999747378752e-05)) goto branch20;
    arg2 = 0u;
    if (value16) goto done21;
    value19 = value21 + (value22 * 0.0);
    decimal0 = load<F64>(frame, 288) * value19;
    value23 = (value21 * -0.0) + value22;
    value20 = decimal0 + (value23 * load<F64>(frame, 296));
    arg5 = 1u;
    value13 = 0u;
    if (value10 != 2u) {
        do {
            value17 = arg5 + 1u;
            value12 = value11 + (value17 << 4);
            decimal0 = load<F64>(value12, 0) * value19;
            value27 = decimal0 + (value23 * load<F64>(value12, 8));
            value12 = value11 + (arg5 << 4);
            decimal1 = load<F64>(value12, 0) * value19;
            value28 = decimal1 + (value23 * load<F64>(value12, 8));
            value12 = value20 < value28;
            value20 = value12 ? value28 : value20;
            value18 = value20 < value27;
            value20 = value18 ? value27 : value20;
            arg2 = value18 ? value17 : (value12 ? arg5 : arg2);
            arg5 = arg5 + 2u;
            value13 = value13 + 2u;
            word0 = value13;
        } while (word0 != value15);
        arg5 = arg6;
    }
    if (!value14) goto done21;
    word1 = arg2;
    arg2 = value11 + (arg5 << 4);
    decimal2 = load<F64>(arg2, 0) * value19;
    word2 = (decimal2 + (value23 * load<F64>(arg2, 8))) > value20;
    arg2 = word2 ? arg5 : word1;
done21:;
    word0 = frame;
    value20 = 1.0 / value26;
    value19 = value21 * value20;
    arg5 = (frame + 272u) + (arg2 << 4);
    value21 = load<F64>(arg5, 16);
    value23 = load<F64>(arg5, 24);
    value26 = (value21 + (value23 * -0.0)) + 0.0;
    value20 = value22 * value20;
    value21 = ((value21 * 0.0) + value23) + 0.0;
    value23 = ((value19 * (value30 - value26)) + (value20 * (value29 - value21))) - value41;
    decimal1 = value23;
    value22 = (value19 * value33) + (value32 * value20);
    decimal3 = value22;
    if (decimal1 > (value25 * decimal3)) {
        if (value22 <= 0.0) goto done16;
        value25 = value23 / value22;
        if (value25 > 1.0) goto done16;
        value34 = -value20;
        store<F64>(arg1, 24, value34);
        value24 = -value19;
        store<F64>(arg1, 16, value24);
        store<U32>(frame, 264, 0u);
        word1 = 0u;
        goto done24;
    }
    word1 = value8;
done24:;
    arg5 = word0 + (word1 << 6);
    store<U32>(arg5, 60, 0u);
    value19 = value21 + (value32 * value25);
    store<F64>(arg5, 8, value19);
    value20 = value26 + (value33 * value25);
    store<F64>(arg5, 0, value20);
    store<U32>(arg5, 56, arg2);
    store<U64>(arg5, 48, 4607182418800017408ull);
    store<F64>(arg5, 16, value30);
    store<F64>(arg5, 40, (value29 - value19));
    store<F64>(arg5, 32, (value30 - value20));
    store<F64>(arg5, 24, value29);
    arg2 = load<U32>(frame, 264);
    value8 = arg2 + 1u;
    store<U32>(frame, 264, value8);
    switch ((arg2 - 1u)) {
        case 0: goto done26;
        case 1: goto done25;
        default: goto done17;
    }
done26:;
    value19 = load<F64>(frame, 32);
    value20 = load<F64>(frame, 96);
    value22 = load<F64>(frame, 40);
    value21 = load<F64>(frame, 104);
    value23 = (value19 * (value19 - value20)) + (value22 * (value22 - value21));
    if (value23 <= 0.0) {
        store<U64>(frame, 48, 4607182418800017408ull);
        goto done15;
    }
    value19 = (value20 * (value20 - value19)) + (value21 * (value21 - value22));
    if (value19 <= 0.0) {
        store<U64>(frame, 48, load<U64>(value7, 48));
        store<U64>(frame, 56, load<U64>(value7, 56));
        store<U64>(frame, 40, load<U64>(value7, 40));
        store<U64>(frame, 32, load<U64>(value7, 32));
        store<U64>(frame, 24, load<U64>(value7, 24));
        store<U64>(frame, 16, load<U64>(value7, 16));
        store<U64>(frame, 8, load<U64>(value7, 8));
        value44 = load<U64>(value7, 0);
        store<U64>(frame, 48, 4607182418800017408ull);
        store<U64>(frame, 0, value44);
        goto done15;
    }
    store<F64>(frame, 48, value19);
    store<F64>(frame, 112, value23);
    value8 = 2u;
    decimal0 = value19 + value23;
    goto done14;
done25:;
    value19 = load<F64>(frame, 32);
    value20 = load<F64>(frame, 160);
    value22 = load<F64>(frame, 40);
    value21 = load<F64>(frame, 168);
    value27 = (value19 * (value19 - value20)) + (value22 * (value22 - value21));
    value23 = load<F64>(frame, 96);
    value26 = load<F64>(frame, 104);
    value38 = (value19 * (value19 - value23)) + (value22 * (value22 - value26));
    if (!U32(value38 <= 0.0)) goto done29;
    if (!U32(value27 <= 0.0)) goto done29;
    store<U64>(frame, 48, 4607182418800017408ull);
    goto done19;
done29:;
    value28 = (value23 * (value23 - value20)) + (value26 * (value26 - value21));
    value31 = value23 - value19;
    value35 = value26 - value22;
    value39 = (value23 * value31) + (value26 * value35);
    if (!U32(value39 <= 0.0)) goto done30;
    if (!U32(value28 <= 0.0)) goto done30;
    store<U64>(frame, 48, load<U64>(value7, 48));
    store<U64>(frame, 56, load<U64>(value7, 56));
    store<U64>(frame, 40, load<U64>(value7, 40));
    store<U64>(frame, 32, load<U64>(value7, 32));
    store<U64>(frame, 24, load<U64>(value7, 24));
    store<U64>(frame, 16, load<U64>(value7, 16));
    store<U64>(frame, 8, load<U64>(value7, 8));
    value44 = load<U64>(value7, 0);
    store<U64>(frame, 48, 4607182418800017408ull);
    store<U64>(frame, 0, value44);
    goto done19;
done30:;
    value42 = value20 - value19;
    value43 = value21 - value22;
    value36 = (value20 * value42) + (value21 * value43);
    value40 = (value20 * (value20 - value23)) + (value21 * (value21 - value26));
    if (!U32(value40 <= 0.0)) goto done31;
    if (!U32(value36 <= 0.0)) goto done31;
    store<U64>(frame, 48, load<U64>(frame, 176));
    store<U64>(frame, 56, load<U64>(frame, 184));
    store<U64>(frame, 40, load<U64>(frame, 168));
    store<U64>(frame, 32, load<U64>(frame, 160));
    store<U64>(frame, 24, load<U64>(frame, 152));
    store<U64>(frame, 16, load<U64>(frame, 144));
    store<U64>(frame, 8, load<U64>(frame, 136));
    value44 = load<U64>(frame, 128);
    store<U64>(frame, 48, 4607182418800017408ull);
    store<U64>(frame, 0, value44);
    goto done19;
done31:;
    value35 = (value31 * value43) - (value42 * value35);
    value31 = ((value19 * value26) - (value23 * value22)) * value35;
    if (!U32(value39 > 0.0)) goto done32;
    if (!U32(value38 > 0.0)) goto done32;
    if (!U32(value31 <= 0.0)) goto done32;
    store<F64>(frame, 48, value39);
    store<F64>(frame, 112, value38);
    value8 = 2u;
    decimal0 = value39 + value38;
    goto done18;
done32:;
    value23 = ((value23 * value21) - (value20 * value26)) * value35;
    if (!U32(value23 <= 0.0)) goto done33;
    if (!U32(value40 > 0.0)) goto done33;
    if (!U32(value28 > 0.0)) goto done33;
    store<U64>(frame, 56, load<U64>(value7, 56));
    store<U64>(frame, 48, load<U64>(value7, 48));
    store<U64>(frame, 40, load<U64>(value7, 40));
    store<U64>(frame, 32, load<U64>(value7, 32));
    store<U64>(frame, 24, load<U64>(value7, 24));
    store<U64>(frame, 16, load<U64>(value7, 16));
    store<U64>(frame, 8, load<U64>(value7, 8));
    store<U64>(frame, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, load<U64>(frame, 128));
    store<U64>(value7, 8, load<U64>(frame, 136));
    store<U64>(value7, 16, load<U64>(frame, 144));
    store<U64>(value7, 24, load<U64>(frame, 152));
    store<U64>(value7, 32, load<U64>(frame, 160));
    store<U64>(value7, 40, load<U64>(frame, 168));
    store<U64>(value7, 48, load<U64>(frame, 176));
    store<U64>(value7, 56, load<U64>(frame, 184));
    store<F64>(frame, 48, value40);
    store<F64>(frame, 112, value28);
    value8 = 2u;
    decimal0 = value40 + value28;
    goto done18;
done33:;
    value19 = ((value20 * value22) - (value19 * value21)) * value35;
    if (!U32(value19 <= 0.0)) goto done34;
    if (!U32(value27 > 0.0)) goto done34;
    if (!U32(value36 > 0.0)) goto done34;
    store<U64>(value7, 0, load<U64>(frame, 0));
    store<U64>(value7, 56, load<U64>(frame, 56));
    store<U64>(value7, 48, load<U64>(frame, 48));
    store<U64>(value7, 40, load<U64>(frame, 40));
    store<U64>(value7, 32, load<U64>(frame, 32));
    store<U64>(value7, 24, load<U64>(frame, 24));
    store<U64>(value7, 16, load<U64>(frame, 16));
    store<U64>(value7, 8, load<U64>(frame, 8));
    store<U64>(frame, 48, load<U64>(frame, 176));
    store<U64>(frame, 8, load<U64>(frame, 136));
    store<U64>(frame, 16, load<U64>(frame, 144));
    store<U64>(frame, 24, load<U64>(frame, 152));
    store<U64>(frame, 32, load<U64>(frame, 160));
    store<U64>(frame, 40, load<U64>(frame, 168));
    store<U64>(frame, 56, load<U64>(frame, 184));
    value44 = load<U64>(frame, 128);
    store<F64>(frame, 48, value27);
    store<U64>(frame, 0, value44);
    store<F64>(frame, 112, value36);
    value8 = 2u;
    decimal0 = value27 + value36;
    goto done18;
done34:;
    store<F64>(frame, 48, value23);
    store<F64>(frame, 112, value19);
    store<F64>(frame, 176, value31);
    value8 = 3u;
    decimal0 = value31 + (value23 + value19);
    goto done18;
branch20:;
    store<U32>(arg1, 48, value9);
    if (value9) goto done11;
    store<U32>(arg1, 0, 0u);
    goto done10;
done19:;
    value8 = 1u;
    decimal0 = 1.0;
done18:;
    value19 = decimal0;
    store<U32>(frame, 264, value8);
    store<F64>(frame, 256, value19);
done17:;
    if (!(value8 != 3u)) {
    done16:;
        store<U32>(arg1, 48, value9);
        goto done10;
    done15:;
        value8 = 1u;
        decimal0 = 1.0;
    done14:;
        value19 = decimal0;
        store<U32>(frame, 264, value8);
        store<F64>(frame, 256, value19);
    }
    value21 = 0.0;
    value22 = 0.0;
    switch ((value8 - 1u)) {
        case 0: goto done37;
        case 1: goto done36;
        default: goto done35;
    }
done37:;
    value22 = load<F64>(frame, 40);
    value21 = load<F64>(frame, 32);
    goto done35;
done36:;
    decimal0 = load<F64>(frame, 40);
    value19 = 1.0 / load<F64>(frame, 256);
    value20 = value19 * load<F64>(frame, 48);
    decimal1 = load<F64>(frame, 104);
    value19 = value19 * load<F64>(frame, 112);
    value22 = (decimal0 * value20) + (decimal1 * value19);
    decimal0 = load<F64>(frame, 32) * value20;
    value21 = decimal0 + (load<F64>(frame, 96) * value19);
done35:;
    ++value9;
    word0 = value9;
    if (word0 != 20u) goto repeat12;
    store<U32>(arg1, 48, 20u);
    value20 = (value21 * value21) + (value22 * value22);
done11:;
    value19 = 0.0;
    if (value20 > 0.0) {
        value34 = 0.0;
        if (value20 != 0.0) {
            value24 = 1.0 / F64(__builtin_sqrtf(F32(value20)));
            value34 = value24 * (-value22);
            value19 = value24 * (-value21);
        }
        store<F64>(arg1, 24, value34);
        store<F64>(arg1, 16, value19);
        value24 = value19;
    }
    store<F64>(arg1, 8, value25);
    store<U32>(arg1, 0, 1u);
    store<F64>(arg1, 40, ((value25 * arg4) + ((value37 * value34) + value29)));
    store<F64>(arg1, 32, ((value25 * arg3) + ((value37 * value24) + value30)));
done10:;
    clientmem::popframe(frame, 416);
}

// 原函式 2374
F64 buffers2374(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, word0, word1, word2;
    F64 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F64 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F64 value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0;
    F64 value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0, value49 = 0;
    F64 decimal0, decimal1, decimal2, decimal3;
    U64 value50 = 0;
    F32 value51 = 0;
    frame = clientmem::pushframe(592);
    switch (arg2) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done3;
        default: goto done2;
    }
done5:;
    value36 = load<F64>(arg1, 16);
    store<U32>(frame, 456, 1u);
    store<F64>(frame, 448, value36);
    store<U64>(frame, 472, load<U64>(arg1, 8));
    store<U64>(frame, 464, load<U64>(arg1, 0));
    goto done2;
done4:;
    store<U32>(frame, 456, 4u);
    store<U64>(frame, 448, 0ull);
    store<U64>(frame, 472, (load<U64>((arg1 + 8u), 0u)));
    store<U64>(frame, 464, load<U64>(arg1, 0));
    value29 = load<F64>(arg1, 16);
    store<F64>(frame, 488, load<F64>(arg1, 8));
    store<F64>(frame, 480, value29);
    store<U64>(frame, 496, load<U64>(arg1, 16));
    store<U64>(frame, 504, (load<U64>((arg1 + 24u), 0u)));
    value29 = load<F64>(arg1, 0);
    store<F64>(frame, 520, load<F64>(arg1, 24));
    store<F64>(frame, 512, value29);
    value8 = 3u;
    value14 = 1u;
    goto done2;
done3:;
    value36 = load<F64>(arg1, 32);
    store<U32>(frame, 456, 2u);
    store<F64>(frame, 448, value36);
    store<U64>(frame, 472, load<U64>(arg1, 8));
    store<U64>(frame, 464, load<U64>(arg1, 0));
    store<U64>(frame, 480, load<U64>(arg1, 16));
    store<U64>(frame, 488, load<U64>(arg1, 24));
    value14 = 1u;
    value15 = 1u;
    value8 = 1u;
done2:;
    switch ((arg4 - 2u)) {
        case 0: goto done8;
        case 1: goto done7;
        default: goto done6;
    }
done8:;
    value42 = load<F64>(arg3, 32);
    value11 = 2u;
    store<U32>(frame, 312, 2u);
    store<F64>(frame, 304, value42);
    store<U64>(frame, 328, load<U64>(arg3, 8));
    store<U64>(frame, 320, load<U64>(arg3, 0));
    store<U64>(frame, 336, load<U64>(arg3, 16));
    store<U64>(frame, 344, load<U64>(arg3, 24));
    goto done6;
done7:;
    store<U64>(frame, 304, 0ull);
    value11 = load<U32>(arg3, 0);
    store<U32>(frame, 312, value11);
    if (S32(value11) <= 0) goto done6;
    word0 = copymemory((frame + 320u), (arg3 + 8u), (value11 << 4));
done6:;
    value43 = load<F64>(frame, 320);
    value44 = load<F64>(frame, 328);
    value29 = ((value43 * 0.0) + value44) + 0.0;
    store<F64>(frame, 56, value29);
    value45 = load<F64>(frame, 464);
    value46 = load<F64>(frame, 472);
    value28 = ((value45 * 0.0) + value46) + 0.0;
    store<F64>(frame, 40, value28);
    store<F64>(frame, 72, (value29 - value28));
    store<U64>(frame, 88, 0ull);
    store<U32>(frame, 296, 1u);
    store<U64>(frame, 288, 4607182418800017408ull);
    store<U64>(frame, 80, 4607182418800017408ull);
    value29 = (value43 + (value44 * -0.0)) + 0.0;
    store<F64>(frame, 48, value29);
    value28 = (value45 + (value46 * -0.0)) + 0.0;
    store<F64>(frame, 32, value28);
    store<F64>(frame, 64, (value29 - value28));
    value19 = value8 | 1u;
    value20 = value8 & 4294967294u;
    value21 = value8 & 1u;
    arg1 = value11 - 1u;
    value22 = arg1 | 1u;
    value23 = arg1 & 4294967294u;
    value24 = arg1 & 1u;
    value16 = frame + 320u;
    value17 = frame + 464u;
    value28 = 3.4028234663852886e+38;
    value29 = 1.0;
    arg4 = 1u;
repeat12:;
    value25 = S32(arg4) <= 0;
    if (value25) goto done13;
    value8 = 0u;
    if (arg4 != 1u) {
        arg1 = arg4 & 1u;
        arg2 = arg4 & 4294967294u;
        do {
            arg3 = value8 << 2;
            value9 = frame + 20u;
            value12 = frame + 32u;
            value10 = value12 + (value8 << 6);
            store<U32>((arg3 + value9), 0u, load<U32>(value10, 56));
            value13 = frame + 8u;
            store<U32>((value13 + arg3), 0u, load<U32>(value10, 60));
            arg3 = value8 | 1u;
            value10 = arg3 << 2;
            arg3 = (arg3 << 6) + value12;
            store<U32>((value9 + value10), 0u, load<U32>(arg3, 56));
            store<U32>((value10 + value13), 0u, load<U32>(arg3, 60));
            value8 = value8 + 2u;
            word0 = value8;
        } while (word0 != arg2);
        if (!arg1) goto done13;
    }
    arg1 = value8 << 2;
    arg2 = (frame + 32u) + (value8 << 6);
    store<U32>((arg1 + (frame + 20u)), 0u, load<U32>(arg2, 56));
    store<U32>(((frame + 8u) + arg1), 0u, load<U32>(arg2, 60));
done13:;
    value10 = arg4;
    word0 = frame;
    switch ((arg4 - 2u)) {
        case 0: goto done23;
        case 1: goto done22;
        default: goto done16;
    }
done23:;
    value29 = load<F64>(frame, 64);
    value26 = load<F64>(frame, 128);
    value31 = load<F64>(frame, 72);
    value32 = load<F64>(frame, 136);
    value27 = (value29 * (value29 - value26)) + (value31 * (value31 - value32));
    decimal1 = value27;
    if (decimal1 <= 0.0) goto done19;
    value29 = (value26 * (value26 - value29)) + (value32 * (value32 - value31));
    if (!(!U32(value29 <= 0.0))) {
        store<U64>(frame, 80, load<U64>(frame, 144));
        store<U64>(frame, 88, load<U64>(frame, 152));
        store<U64>(frame, 72, load<U64>(frame, 136));
        store<U64>((frame + 64u), 0u, load<U64>(frame, 128));
        store<U64>(frame, 56, load<U64>(frame, 120));
        store<U64>(frame, 48, load<U64>(frame, 112));
        store<U64>(frame, 40, load<U64>(frame, 104));
        value50 = load<U64>(frame, 96);
        store<U64>(frame, 80, 4607182418800017408ull);
        store<U64>(frame, 32, value50);
        goto done18;
    done22:;
        value26 = load<F64>(frame, 64);
        value37 = load<F64>(frame, 192);
        value38 = load<F64>(frame, 72);
        value39 = load<F64>(frame, 200);
        value27 = (value26 * (value26 - value37)) + (value38 * (value38 - value39));
        value40 = load<F64>(frame, 128);
        value41 = load<F64>(frame, 136);
        value34 = (value26 * (value26 - value40)) + (value38 * (value38 - value41));
        decimal1 = value34;
        if (U32(decimal1 <= 0.0) & U32(value27 <= 0.0)) goto done19;
        value31 = (value40 * (value40 - value37)) + (value41 * (value41 - value39));
        value33 = value40 - value26;
        value47 = value41 - value38;
        value29 = (value40 * value33) + (value41 * value47);
        if (!U32(value29 <= 0.0)) goto done24;
        if (!U32(value31 <= 0.0)) goto done24;
        store<U64>(frame, 80, load<U64>(frame, 144));
        store<U64>(frame, 88, load<U64>(frame, 152));
        store<U64>(frame, 72, load<U64>(frame, 136));
        store<U64>((frame + 64u), 0u, load<U64>(frame, 128));
        store<U64>(frame, 56, load<U64>(frame, 120));
        store<U64>(frame, 48, load<U64>(frame, 112));
        store<U64>(frame, 40, load<U64>(frame, 104));
        value50 = load<U64>(frame, 96);
        store<U64>(frame, 80, 4607182418800017408ull);
        store<U64>(frame, 32, value50);
        goto done18;
    done24:;
        value48 = value37 - value26;
        value49 = value39 - value38;
        value32 = (value37 * value48) + (value39 * value49);
        value35 = (value37 * (value37 - value40)) + (value39 * (value39 - value41));
        decimal1 = value35;
        if (!U32(decimal1 <= 0.0)) goto done25;
        if (!U32(value32 <= 0.0)) goto done25;
        store<U64>(frame, 80, load<U64>(frame, 208));
        store<U64>(frame, 88, load<U64>(frame, 216));
        store<U64>(frame, 72, load<U64>(frame, 200));
        store<U64>((frame + 64u), 0u, load<U64>(frame, 192));
        store<U64>(frame, 56, load<U64>(frame, 184));
        store<U64>(frame, 48, load<U64>(frame, 176));
        store<U64>(frame, 40, load<U64>(frame, 168));
        value50 = load<U64>(frame, 160);
        store<U64>(frame, 80, 4607182418800017408ull);
        store<U64>(frame, 32, value50);
        goto done18;
    done25:;
        value30 = (value33 * value49) - (value48 * value47);
        value33 = ((value26 * value41) - (value40 * value38)) * value30;
        if (!U32(value29 > 0.0)) goto done26;
        if (!U32(value34 > 0.0)) goto done26;
        if (!U32(value33 <= 0.0)) goto done26;
        store<F64>(frame, 80, value29);
        store<F64>(frame, 144, value34);
        value26 = value29 + value34;
        value30 = value34;
        word1 = 2u;
        goto done17;
    done26:;
        value29 = ((value40 * value39) - (value37 * value41)) * value30;
        if (!U32(value29 <= 0.0)) goto done27;
        if (!U32(value35 > 0.0)) goto done27;
        if (!U32(value31 > 0.0)) goto done27;
        store<U64>(frame, 88, load<U64>(frame, 152));
        store<U64>(frame, 80, load<U64>(frame, 144));
        store<U64>(frame, 72, load<U64>(frame, 136));
        store<U64>((frame + 64u), 0u, load<U64>(frame, 128));
        store<U64>(frame, 56, load<U64>(frame, 120));
        store<U64>(frame, 48, load<U64>(frame, 112));
        store<U64>(frame, 40, load<U64>(frame, 104));
        store<U64>(frame, 32, load<U64>(frame, 96));
        store<U64>(frame, 96, load<U64>(frame, 160));
        store<U64>(frame, 104, load<U64>(frame, 168));
        store<U64>(frame, 112, load<U64>(frame, 176));
        store<U64>(frame, 120, load<U64>(frame, 184));
        store<U64>(frame, 128, load<U64>(frame, 192));
        store<U64>(frame, 136, load<U64>(frame, 200));
        store<U64>(frame, 144, load<U64>(frame, 208));
        store<U64>(frame, 152, load<U64>(frame, 216));
        store<F64>(frame, 80, value35);
        store<F64>(frame, 144, value31);
        value26 = value35 + value31;
        value30 = value31;
        value29 = value35;
        word1 = 2u;
        goto done17;
    done27:;
        value30 = ((value37 * value38) - (value26 * value39)) * value30;
        if (!U32(value30 <= 0.0)) goto done20;
        if (!U32(value27 > 0.0)) goto done20;
        if (!U32(value32 > 0.0)) goto done20;
        store<U64>(frame, 96, load<U64>(frame, 32));
        store<U64>(frame, 152, load<U64>(frame, 88));
        store<U64>(frame, 144, load<U64>(frame, 80));
        store<U64>(frame, 136, load<U64>(frame, 72));
        arg1 = frame + 64u;
        store<U64>(frame, 128, load<U64>(arg1, 0));
        store<U64>(frame, 120, load<U64>(frame, 56));
        store<U64>(frame, 112, load<U64>(frame, 48));
        store<U64>(frame, 104, load<U64>(frame, 40));
        store<U64>(frame, 80, load<U64>(frame, 208));
        store<U64>(frame, 40, load<U64>(frame, 168));
        store<U64>(frame, 48, load<U64>(frame, 176));
        store<U64>(frame, 56, load<U64>(frame, 184));
        store<U64>(arg1, 0, load<U64>(frame, 192));
        store<U64>(frame, 72, load<U64>(frame, 200));
        store<U64>(frame, 88, load<U64>(frame, 216));
        value50 = load<U64>(frame, 160);
        store<F64>(frame, 80, value27);
        store<U64>(frame, 32, value50);
        store<F64>(frame, 144, value32);
        value26 = value27 + value32;
        value30 = value32;
        value29 = value27;
        word1 = 2u;
        goto done17;
    }
    store<F64>(frame, 80, value29);
    store<F64>(frame, 144, value27);
    value26 = value29 + value27;
    value30 = value27;
    word1 = 2u;
    goto done17;
done20:;
    store<U32>(frame, 296, 3u);
    store<F64>(frame, 80, value29);
    store<F64>(frame, 144, value30);
    store<F64>(frame, 208, value33);
    value28 = value33 + (value29 + value30);
    store<F64>(frame, 288, value28);
    value32 = 1.0 / value28;
    value8 = 0u;
    goto done10;
done19:;
    store<U64>(frame, 80, 4607182418800017408ull);
done18:;
    value29 = 1.0;
    value26 = 1.0;
    word1 = 1u;
done17:;
    value10 = word1;
    store<U32>(word0, 296, word1);
    store<F64>(frame, 288, value26);
done16:;
    value26 = 0.0;
    value27 = 0.0;
    arg1 = value10 - 1u;
    switch (arg1) {
        case 0: goto done30;
        case 1: goto done29;
        default: goto done28;
    }
done30:;
    value26 = load<F64>(frame, 72);
    value27 = load<F64>(frame, 64);
    goto done28;
done29:;
    decimal0 = load<F64>(frame, 72);
    value26 = 1.0 / load<F64>(frame, 288);
    value27 = value26 * value29;
    value31 = value26 * value30;
    value26 = (decimal0 * value27) + (load<F64>(frame, 136) * value31);
    decimal0 = load<F64>(frame, 64) * value27;
    value27 = decimal0 + (load<F64>(frame, 128) * value31);
done28:;
    value33 = (value27 * value27) + (value26 * value26);
    if (value28 < value33) {
        arg4 = value10;
        goto done11;
    }
    value28 = 0.0;
    value27 = 0.0;
    switch (arg1) {
        case 0: goto done34;
        case 1: goto done33;
        default: goto done32;
    }
done34:;
    value28 = -load<F64>(frame, 72);
    value27 = -load<F64>(frame, 64);
    goto done32;
done33:;
    value28 = load<F64>(frame, 64);
    decimal1 = load<F64>(frame, 136);
    value26 = load<F64>(frame, 72);
    value27 = decimal1 - value26;
    decimal0 = value28 * value27;
    value28 = load<F64>(frame, 128) - value28;
    if ((decimal0 - (value28 * value26)) > 0.0) {
        value27 = -value27;
        goto done32;
    }
    value28 = -value28;
done32:;
    if (((value27 * value27) + (value28 * value28)) < 1.4210854715202004e-14) {
        arg4 = value10;
        goto done11;
    }
    arg3 = 0u;
    arg1 = 0u;
    if (!value14) goto done37;
    value31 = (value28 * -0.0) - value27;
    value32 = (value27 * 0.0) - value28;
    value26 = (value45 * value31) + (value32 * value46);
    value8 = 1u;
    arg2 = 0u;
    if (!value15) {
        do {
            value12 = value8 + 1u;
            value9 = value17 + (value12 << 4);
            decimal0 = load<F64>(value9, 0) * value31;
            value34 = decimal0 + (value32 * load<F64>(value9, 8));
            value9 = value17 + (value8 << 4);
            decimal1 = load<F64>(value9, 0) * value31;
            value35 = decimal1 + (value32 * load<F64>(value9, 8));
            value9 = value26 < value35;
            value26 = value9 ? value35 : value26;
            value13 = value26 < value34;
            value26 = value13 ? value34 : value26;
            arg1 = value13 ? value12 : (value9 ? value8 : arg1);
            value8 = value8 + 2u;
            arg2 = arg2 + 2u;
            word0 = arg2;
        } while (word0 != value20);
        value8 = value19;
    }
    if (!value21) goto done37;
    word1 = arg1;
    arg1 = value17 + (value8 << 4);
    decimal2 = load<F64>(arg1, 0) * value31;
    word2 = (decimal2 + (value32 * load<F64>(arg1, 8))) > value26;
    arg1 = word2 ? value8 : word1;
done37:;
    arg2 = (frame + 448u) + (arg1 << 4);
    value26 = load<F64>(arg2, 16);
    value31 = load<F64>(arg2, 24);
    value32 = ((value26 * 0.0) + value31) + 0.0;
    value34 = (value26 + (value31 * -0.0)) + 0.0;
    if (S32(value11) < 2) goto done40;
    value31 = value27 + (value28 * 0.0);
    value28 = (value27 * -0.0) + value28;
    value26 = (value43 * value31) + (value28 * value44);
    value8 = 1u;
    arg2 = 0u;
    if (value11 != 2u) {
        do {
            value12 = value8 + 1u;
            value9 = value16 + (value12 << 4);
            decimal0 = load<F64>(value9, 0) * value31;
            value27 = decimal0 + (value28 * load<F64>(value9, 8));
            value9 = value16 + (value8 << 4);
            decimal1 = load<F64>(value9, 0) * value31;
            value35 = decimal1 + (value28 * load<F64>(value9, 8));
            value9 = value26 < value35;
            value26 = value9 ? value35 : value26;
            value13 = value26 < value27;
            value26 = value13 ? value27 : value26;
            arg3 = value13 ? value12 : (value9 ? value8 : arg3);
            value8 = value8 + 2u;
            arg2 = arg2 + 2u;
            word0 = arg2;
        } while (word0 != value23);
        value8 = value22;
    }
    if (!value24) goto done40;
    arg2 = value16 + (value8 << 4);
    decimal2 = load<F64>(arg2, 0) * value31;
    word2 = (decimal2 + (value28 * load<F64>(arg2, 8))) > value26;
    arg3 = word2 ? value8 : arg3;
done40:;
    arg2 = (frame + 32u) + (value10 << 6);
    store<U32>(arg2, 56, arg1);
    store<F64>(arg2, 0, value34);
    store<F64>(arg2, 8, value32);
    store<U32>(arg2, 60, arg3);
    value10 = (frame + 304u) + (arg3 << 4);
    value28 = load<F64>(value10, 16);
    value26 = load<F64>(value10, 24);
    value27 = (value28 + (value26 * -0.0)) + 0.0;
    store<F64>(arg2, 16, value27);
    value28 = (value26 + (value28 * 0.0)) + 0.0;
    store<F64>(arg2, 24, value28);
    store<F64>(arg2, 32, (value27 - value34));
    store<F64>(arg2, 40, (value28 - value32));
    value8 = 0u;
    if (!value25) {
        do {
            arg2 = value8 << 2;
            if ((load<U32>((arg2 + (frame + 20u)), 0u)) == arg1) {
                if (arg3 == (load<U32>(((frame + 8u) + arg2), 0u))) goto done43;
            }
            ++value8;
            word0 = value8;
        } while (word0 != arg4);
    }
    arg4 = load<U32>(frame, 296) + 1u;
    store<U32>(frame, 296, arg4);
    value28 = value33;
    ++value18;
    word0 = value18;
    if (word0 != 20u) goto repeat12;
    goto done11;
done43:;
    arg4 = load<U32>(frame, 296);
done11:;
    value32 = 1.0 / load<F64>(frame, 288);
    value26 = 0.0;
    value8 = 1u;
    value27 = 0.0;
    value28 = 0.0;
    value31 = 0.0;
    switch ((arg4 - 1u)) {
        case 0: goto done48;
        case 1: goto done47;
        case 2: goto done10;
        default: goto done9;
    }
done48:;
    value31 = load<F64>(frame, 56);
    value28 = load<F64>(frame, 48);
    value26 = load<F64>(frame, 40);
    value27 = load<F64>(frame, 32);
    goto done9;
done47:;
    value29 = value32 * value29;
    decimal0 = load<F64>(frame, 32) * value29;
    value30 = value32 * value30;
    value27 = decimal0 + (load<F64>(frame, 96) * value30);
    decimal0 = value29 * load<F64>(frame, 56);
    value31 = decimal0 + (value30 * load<F64>(frame, 120));
    decimal0 = value29 * load<F64>(frame, 48);
    value28 = decimal0 + (value30 * load<F64>(frame, 112));
    decimal0 = load<F64>(frame, 40) * value29;
    value26 = decimal0 + (load<F64>(frame, 104) * value30);
    goto done9;
done10:;
    value29 = value32 * value29;
    decimal0 = load<F64>(frame, 32) * value29;
    value30 = value32 * value30;
    decimal0 = decimal0 + (load<F64>(frame, 96) * value30);
    value26 = value32 * value33;
    value27 = decimal0 + (load<F64>(frame, 160) * value26);
    decimal0 = value29 * load<F64>(frame, 56);
    decimal0 = decimal0 + (value30 * load<F64>(frame, 120));
    value31 = decimal0 + (value26 * load<F64>(frame, 184));
    decimal0 = value29 * load<F64>(frame, 48);
    decimal0 = decimal0 + (value30 * load<F64>(frame, 112));
    value28 = decimal0 + (value26 * load<F64>(frame, 176));
    decimal0 = load<F64>(frame, 40) * value29;
    decimal0 = decimal0 + (load<F64>(frame, 104) * value30);
    value26 = decimal0 + (load<F64>(frame, 168) * value26);
done9:;
    value32 = 0.0;
    if (!value8) {
        value26 = value31;
        value27 = value28;
        goto done49;
    }
    value30 = value27 - value28;
    decimal0 = value30 * value30;
    value30 = value26 - value31;
    value51 = __builtin_sqrtf((F32((decimal0 + (value30 * value30)))));
    value30 = F64(value51);
    if (!arg7) {
        value32 = value30;
        goto done49;
    }
    if (!U32(value51 > 1.1920928955078125e-07f)) goto done52;
    value29 = value36 + value42;
    if (!U32(value29 < value30)) goto done52;
    value32 = value30 - value29;
    value30 = value31 - value26;
    decimal3 = value30;
    value29 = value28 - value27;
    value30 = 1.0 / (F64((__builtin_sqrtf((F32(((value29 * value29) + (value30 * value30))))))));
    value33 = decimal3 * value30;
    value26 = value26 + (value33 * value36);
    value31 = value31 - (value33 * value42);
    value30 = value29 * value30;
    value27 = value27 + (value30 * value36);
    value28 = value28 - (value30 * value42);
    value32 = U32(value27 == value28) ? (U32(value26 == value31) ? 0.0 : value32) : value32;
    goto done49;
done52:;
    value27 = (value27 + value28) * 0.5;
    value28 = value27;
    decimal0 = value28;
    value26 = (value26 + value31) * 0.5;
    value31 = value26;
    decimal0 = value31;
done49:;
    if (arg5) {
        store<F64>(arg5, 8, value26);
        store<F64>(arg5, 0, value27);
    }
    if (arg6) {
        store<F64>(arg6, 8, value31);
        store<F64>(arg6, 0, value28);
    }
    clientmem::popframe(frame, 592);
    return value32;
}

// 原函式 2375
void buffers2375(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, decimal1, decimal2;
    U32 scratch10 = 0, frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(560);
    scratch10 = load<U32>(arg1, 0);
    word0 = load<U32>(scratch10, 20);
    value2 = load<F64>(word0, 0);
    arg1 = load<U32>(scratch10, 16);
    value4 = load<F64>(arg1, 8);
    value3 = load<F64>(arg1, 0);
    word0 = copymemory((frame + 296u), arg2, 264u);
    arg1 = load<U32>(frame, 296);
    if (S32(arg1) <= 0) goto done2;
    value2 = F64(F32(value2));
    value4 = F64((-F32(value4)));
    value3 = F64((-F32(value3)));
    arg2 = 0u;
    if (arg1 != 1u) {
        value12 = arg1 & 1u;
        value13 = arg1 & 4294967294u;
        value14 = frame + 304u;
        do {
            value15 = arg2 << 4;
            arg1 = value14 + value15;
            store<F64>(arg1, 8, ((load<F64>(arg1, 8) + value4) * value2));
            store<F64>(arg1, 0, ((load<F64>(arg1, 0) + value3) * value2));
            arg1 = value14 + (value15 | 16u);
            store<F64>(arg1, 8, ((load<F64>(arg1, 8) + value4) * value2));
            store<F64>(arg1, 0, ((load<F64>(arg1, 0) + value3) * value2));
            arg2 = arg2 + 2u;
            word0 = arg2;
        } while (word0 != value13);
        if (!value12) goto done2;
    }
    arg1 = (frame + 296u) + (arg2 << 4);
    store<F64>(arg1, 16, ((load<F64>(arg1, 16) + value4) * value2));
    store<F64>(arg1, 8, ((load<F64>(arg1, 8) + value3) * value2));
done2:;
    arg2 = frame + 32u;
    word0 = copymemory(arg2, (frame + 296u), 264u);
    arg1 = load<U32>(scratch10, 28);
    scratch10 = load<U32>(scratch10, 24);
    store<U64>(frame, 24, load<U64>(scratch10, 16));
    store<U64>(frame, 16, load<U64>(scratch10, 8));
    store<U64>(frame, 8, load<U64>(scratch10, 0));
    value14 = 0u;
    scratch10 = clientmem::pushframe(32);
    store<U32>(arg1, 0, 0u);
    word0 = arg1;
    value12 = frame + 8u;
    word1 = value12;
    if ((buffers2374(word1, 0u, arg2, 3u, (scratch10 + 16u), scratch10, 0u)) != 0.0) {
        decimal1 = load<F64>(scratch10, 0);
        value2 = decimal1 - load<F64>(scratch10, 16);
        decimal2 = load<F64>(scratch10, 8);
        value4 = decimal2 - load<F64>(scratch10, 24);
        value5 = (value2 * value2) + (value4 * value4);
        decimal1 = value5;
        value3 = load<F64>(value12, 16);
        if (!U32(decimal1 < (value3 * value3))) goto done5;
        store<U32>(arg1, 0, 1u);
        store<U64>(arg1, 24, load<U64>(scratch10, 0));
        store<U64>(arg1, 32, load<U64>(scratch10, 8));
        decimal2 = value3;
        value3 = F64(__builtin_sqrtf(F32(value5)));
        store<F64>(arg1, 8, (decimal2 - value3));
        value3 = 1.0 / value3;
        value4 = value4 * value3;
        decimal1 = value2 * value3;
        goto done6;
    }
    value2 = load<F64>(value12, 0);
    value3 = load<F64>(value12, 8);
    value4 = (value2 * -0.0) + value3;
    value3 = value2 + (value3 * 0.0);
    value7 = load<F64>(value12, 16);
    value2 = (-3.4028234663852886e+38);
    value12 = 4294967295u;
    value15 = load<U32>(arg2, 0);
    if (S32(value15) > 0) {
        do {
            value13 = arg2 + (value14 << 4);
            value5 = load<F64>(value13, 136);
            value6 = load<F64>(value13, 144);
            decimal2 = value5 * load<F64>(value13, 8);
            value5 = ((value5 * value3) + (value4 * value6)) - (decimal2 + (value6 * load<F64>(value13, 16)));
            decimal1 = value5;
            if (decimal1 > value7) goto done5;
            value13 = value2 < value5;
            value2 = value13 ? value5 : value2;
            value12 = value13 ? value14 : value12;
            ++value14;
            word1 = value14;
        } while (word1 != value15);
    }
    arg2 = arg2 + (value12 << 4);
    value8 = load<F64>(arg2, 8);
    value5 = load<F64>(arg2, 136);
    value9 = load<F64>(arg2, 16);
    value6 = load<F64>(arg2, 144);
    store<U32>(arg1, 0, 1u);
    store<F64>(arg1, 8, (value7 - value2));
    value2 = ((value5 * value3) + (value4 * value6)) - ((value5 * value8) + (value6 * value9));
    value3 = value3 - (value5 * value2);
    value2 = value4 - (value6 * value2);
    store<F64>(arg1, 32, (((value3 * 0.0) + value2) + 0.0));
    store<F64>(arg1, 24, ((value3 + (value2 * -0.0)) + 0.0));
    value2 = load<F64>(arg2, 136);
    value3 = load<F64>(arg2, 144);
    value4 = -((value2 * 0.0) + value3);
    decimal1 = -(value2 + (value3 * -0.0));
done6:;
    store<F64>(word0, 56, decimal1);
    store<F64>((arg1 + 64u), 0u, value4);
done5:;
    clientmem::popframe(scratch10, 32);
    clientmem::popframe(frame, 560);
}

// 原函式 2386
U32 buffers2386(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 word0;
    U64 value15 = 0, value16 = 0, value17 = 0, wide0;
    F32 value18 = 0;
    value6 = arg2 + 6u;
    value3 = arg3 >> 7;
    value17 = (U64((arg3 & 127u))) * 72340172838076673ull;
    value7 = load<U32>(arg2, 32);
    value18 = load<F32>(arg2, 24);
    value8 = load<U32>(arg1, 4);
    value9 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 12);
    value10 = U32(load<U8>(arg2, 0));
    value11 = U32(load<U8>(arg2, 1));
    value12 = U32(load<U8>(arg2, 4));
    value13 = U32(load<U8>(arg2, 5));
    value14 = U32(load<U8>(arg2, 20));
    arg1 = U32(load<U8>(arg2, 28));
repeat2:;
    arg2 = value3 & value4;
    value16 = load<U64>((value9 + arg2), 0u);
    value15 = value16 ^ value17;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            arg3 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + arg2) & value4;
            value3 = value8 + (arg3 * 68u);
            if (U32(load<U8>(value3, 0)) != value10) goto done6;
            if (U32(load<U8>(value3, 1)) != value11) goto done6;
            if (U32(load<U8>(value3, 4)) != value12) goto done6;
            if (U32(load<U8>(value3, 5)) != value13) goto done6;
            if ((comparebytes((value3 + 6u), value6, 14u))) goto done6;
            if (U32(load<U8>(value3, 20)) != value14) goto done6;
            if (load<F32>(value3, 24) != value18) goto done6;
            if (U32(load<U8>(value3, 28)) != arg1) goto done6;
            if (load<U32>(value3, 32) == value7) goto done3;
        done6:;
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (wide0 != 0ull);
    }
    arg3 = 4294967295u;
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done3;
    value5 = value5 + 8u;
    value3 = value5 + arg2;
    goto repeat2;
done3:;
    return arg3;
}

// 原函式 2426
void buffers2426(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value18 = 0;
    F32 maximum;
    F32 maximum2;
    frame = clientmem::pushframe(464);
    value4 = arg2 + 4568u;
    if (load<U8>(arg2, 4992)) goto done2;
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 0, 0ull);
    value5 = load<U8>(arg2, 0);
    word0 = value5;
    if (!word0) {
        store<U64>(value4, 0, 0ull);
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        goto done3;
    }
    value6 = arg2 + 4u;
    value7 = value6 + (value5 * 456u);
    value16 = load<F32>(arg3, 12);
    maximum = __builtin_wasm_max_f32((value16 + -10.0f), 0.0f);
    value18 = load<F32>(arg3, 4);
    maximum2 = __builtin_wasm_max_f32((value18 + -10.0f), 0.0f);
    value10 = load<F32>(arg3, 0);
    value11 = load<F32>(arg3, 8);
    value5 = 4294967295u;
    do {
        ++value5;
        arg3 = frame + (value5 * 40u);
        store<F32>(arg3, 36, value16);
        store<F32>(arg3, 32, value11);
        store<F32>(arg3, 28, value18);
        store<F32>(arg3, 24, value10);
        store<F32>(frame, 436, maximum);
        store<F32>(frame, 432, (__builtin_wasm_max_f32((value11 + -10.0f), 0.0f)));
        store<F32>(frame, 428, maximum2);
        store<F32>(frame, 424, (__builtin_wasm_max_f32((value10 + -10.0f), 0.0f)));
        recordwriters2425((frame + 440u), (value6 + 4u), (frame + 424u));
        value12 = load<F32>(frame, 440);
        value8 = load<F32>(frame, 444);
        value9 = load<F32>(frame, 448);
        value13 = load<F32>(frame, 452);
        value14 = load<F32>(frame, 456);
        value15 = load<F32>(frame, 460) + 10.0f;
        store<F32>(arg3, 60, value15);
        value14 = value14 + 10.0f;
        store<F32>(arg3, 56, value14);
        value13 = value13 + 10.0f;
        store<F32>(arg3, 52, value13);
        value9 = value9 + 10.0f;
        store<F32>(arg3, 48, value9);
        value8 = value8 + 10.0f;
        store<F32>(arg3, 44, value8);
        value12 = value12 + 10.0f;
        store<F32>(arg3, 40, value12);
        store<F32>(frame, 0, (value12 + load<F32>(frame, 0)));
        store<F32>(frame, 16, (value14 + load<F32>(frame, 16)));
        store<F32>(frame, 8, (value9 + load<F32>(frame, 8)));
        value9 = load<F32>(frame, 4);
        store<F32>(frame, 4, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 20);
        store<F32>(frame, 20, (U32(value8 < value15) ? value15 : value8));
        value15 = load<F32>(frame, 12);
        store<F32>(frame, 12, (U32(value13 > value15) ? value13 : value15));
        value11 = __builtin_wasm_max_f32((value11 - value14), 0.0f);
        value10 = __builtin_wasm_max_f32((value10 - value12), 0.0f);
        value6 = value6 + 456u;
        word0 = value6;
    } while (word0 != value7);
    arg3 = U32(load<U8>(arg2, 4992));
    word0 = copymemory(value4, frame, 424u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 4992, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 464);
}

// 原函式 2427
void buffers2427(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    frame = clientmem::pushframe(384);
    value4 = arg2 + 39976u;
    if (load<U8>(arg2, 40320)) goto done2;
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, load<U64>(arg3, 8));
    store<U64>(frame, 0, load<U64>(arg3, 0));
    arg3 = load<U8>(arg2, 0);
    if (!arg3) {
        store<U64>(value4, 16, 0ull);
        store<U64>(value4, 8, 0ull);
        store<U64>(value4, 0, 0ull);
        goto done3;
    }
    value5 = arg2 + 4u;
    value7 = value5 + (arg3 * 4996u);
    value6 = 4294967295u;
    value10 = load<F32>(frame, 12);
    value11 = load<F32>(frame, 4);
    do {
        ++value6;
        arg3 = (frame + 16u) + (value6 * 40u);
        store<U64>(arg3, 32, load<U64>(frame, 8));
        store<U64>(arg3, 24, load<U64>(frame, 0));
        buffers2426((frame + 360u), value5, frame);
        store<U64>(arg3, 56, load<U64>(frame, 376));
        store<U64>(arg3, 48, load<U64>(frame, 368));
        store<U64>(arg3, 40, load<U64>(frame, 360));
        value12 = load<F32>(frame, 364);
        store<F32>(frame, 20, (value12 + load<F32>(frame, 20)));
        value8 = load<F32>(frame, 360);
        value9 = load<F32>(frame, 16);
        store<F32>(frame, 16, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 376);
        value9 = load<F32>(frame, 32);
        store<F32>(frame, 32, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 368);
        value9 = load<F32>(frame, 24);
        store<F32>(frame, 24, (U32(value8 > value9) ? value8 : value9));
        value8 = load<F32>(frame, 380);
        store<F32>(frame, 36, (value8 + load<F32>(frame, 36)));
        real1 = load<F32>(frame, 372);
        store<F32>(frame, 28, (real1 + load<F32>(frame, 28)));
        value10 = __builtin_wasm_max_f32((value10 - value8), 0.0f);
        store<F32>(frame, 12, value10);
        value11 = __builtin_wasm_max_f32((value11 - value12), 0.0f);
        store<F32>(frame, 4, value11);
        value5 = value5 + 4996u;
        word0 = value5;
    } while (word0 != value7);
    arg3 = U32(load<U8>(arg2, 40320));
    word0 = copymemory(value4, (frame + 16u), 344u);
    if (arg3) goto done2;
done3:;
    store<U8>(arg2, 40320, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 384);
}

// 原函式 2432
void buffers2432(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    word0 = load<U32>(arg3, 4);
    value4 = load<U8>(arg3, 11);
    word1 = value4;
    value4 = S32(S8(value4)) < 0;
    value6 = value4 ? word0 : word1;
    value3 = value6;
    word0 = value3;
    word0 = load<U32>(arg3, 0);
    value7 = value4 ? word0 : arg3;
    arg3 = value7;
    word0 = arg3;
    value5 = value6;
    if (value6 < 4u) goto done2;
    value5 = value6 - 4u;
    word0 = value5;
    if (word0 & 4u) {
        value4 = value6;
        value3 = value4;
        word0 = value3;
        word0 = value7;
        goto done3;
    }
    arg3 = load<U32>(value7, 0) * 1540483477u;
    value3 = (((arg3 >> 24) ^ arg3) * 1540483477u) ^ (value6 * 1540483477u);
    value4 = value5;
    word0 = value7 + 4u;
done3:;
    arg3 = word0;
    if (value5 < 4u) goto done2;
    value5 = value4;
    do {
        value4 = load<U32>(arg3, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(arg3, 0) * 1540483477u;
        value3 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        arg3 = arg3 + 8u;
        value5 = value5 - 8u;
        word0 = value5;
    } while (word0 > 3u);
done2:;
    switch ((value5 - 1u)) {
        case 0: goto done7;
        case 1: goto done8;
        case 2: goto done9;
        default: goto done6;
    }
done9:;
    value3 = (U32(load<U8>(arg3, 2)) << 16) ^ value3;
done8:;
    value3 = (U32(load<U8>(arg3, 1)) << 8) ^ value3;
done7:;
    value3 = (value3 ^ U32(load<U8>(arg3, 0))) * 1540483477u;
done6:;
    arg3 = ((value3 >> 13) ^ value3) * 1540483477u;
    value11 = (U64(((arg3 >> 15) ^ arg3))) * 3432918353ull;
    value11 = (value11 >> (32ull & 63)) ^ value11;
    value13 = (value11 & 127ull) * 72340172838076673ull;
    arg3 = U32(value11) >> 7;
    value9 = load<U32>(arg2, 4);
    value4 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 12);
    value3 = 0u;
repeat11:;
    arg3 = arg3 & value5;
    value12 = load<U64>((value4 + arg3), 0u);
    value11 = value12 ^ value13;
    value11 = ((value11 ^ 18446744073709551615ull) & (value11 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value11)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value11, 64))) >> 3) + arg3) & value5;
            arg2 = value9 + (value10 << 5);
            word1 = textview{arg2}.size(value8);
            if (value6 == word1) {
                if (!value6) goto done12;
                word0 = load<U32>(arg2, 0);
                if (!(comparebytes((value8 ? word0 : arg2), value7, value6))) goto done12;
            }
            value11 = (value11 - 1ull) & value11;
            wide0 = value11;
        } while (wide0 != 0ull);
    }
    word0 = ((value12 & ((value12 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value3 = value3 + 8u;
        arg3 = value3 + arg3;
        goto repeat11;
    done12:;
        store<U32>(arg1, 4, arg2);
        store<U32>(arg1, 0, (value4 + value10));
        return;
    }
    store<U32>(arg1, 0, (value4 + value5));
}

// 原函式 2433
void buffers2433(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0, value11 = 0, value12 = 0, wide1;
    value4 = load<U32>(arg2, 4);
    value5 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 12);
    value2 = 3197045u;
    word0 = arg1;
repeat5:;
    value9 = value2 & value7;
    value11 = load<U64>((value5 + value9), 0u);
    value12 = value11 ^ 18446744073709551615ull;
    value10 = (value12 & ((value11 ^ 8536140394893047414ull) - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value10)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + value9) & value7;
            value2 = value4 + (value3 << 5);
            word1 = load<U32>(value2, 4);
            value6 = load<U8>(value2, 11);
            word2 = value6;
            value6 = S32(S8(value6)) < 0;
            if ((value6 ? word1 : word2) == 8u) {
                word1 = load<U32>(value2, 0);
                if (!(comparebytes((value6 ? word1 : value2), 375751u, 8u))) goto done6;
            }
            value10 = (value10 - 1ull) & value10;
            wide1 = value10;
        } while (wide1 != 0ull);
    }
    if (!(((value11 & (value12 << (6ull & 63))) & 9259542123273814144ull) != 0ull)) {
        value8 = value8 + 8u;
        value2 = value8 + value9;
        goto repeat5;
    done6:;
        if (value3 != 4294967295u) goto done3;
    }
    value3 = claimtextvalueslot(arg2, 409221878u);
    value2 = load<U32>(arg2, 4) + (value3 << 5);
    store<U32>(value2, 16, 0u);
    store<U8>(value2, 8, 0u);
    store<U64>(value2, 0, 8315168235715715442ull);
    store<U8>(value2, 11, 8u);
    store<U8>((value3 + load<U32>(arg2, 0)), 0u, 118u);
    word1 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 12);
    store<U8>((word1 + ((value4 & (value3 - 8u)) + (value4 & 7u))), 1u, 118u);
    value5 = value3 + load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    word1 = 1u;
    goto done2;
done3:;
    value5 = value3 + value5;
    word1 = 0u;
done2:;
    store<U8>(word0, 8, word1);
    store<U32>(arg1, 0, value5);
    store<U32>(arg1, 4, (value4 + (value3 << 5)));
}

// 原函式 2457
U32 matchglobaltextslot(U32 text, U32 hash, U32 output) {
    U64 matches = 0, group = 0, repeated = 0, remaining;
    U32 slot, entry, marker;
    U32 pos = 0, length = 0, found = 0, mask = 0, step = 0, entries = 0;
    U32 control = 0, entryheap = 0, textheap = 0, check, stored, tag;
    pos = hash >> 7;
    repeated = (U64((hash & 127u))) * flatset::ones;
    entries = load<U32>(flatset::globaltext + 4u, 0);
    control = load<U32>(flatset::globaltext, 0);
    mask = load<U32>(flatset::globaltext + 12u, 0);
probe:;
    pos = pos & mask;
    group = load<U64>((control + pos), 0u);
    matches = flatset::candidates(group, repeated);
    if (matches) {
        do {
            slot = ((flatset::firstlane(matches)) + pos) & mask;
            // 先寫候選槽才比對；未命中時輸出可能仍是最後一個候選。
            store<U32>(output, 0, slot);
            entry = entries + (slot * 12u);
            length = textview{entry}.size(entryheap);
            check = length;
            stored = load<U32>(text, 4);
            marker = load<U8>(text, 11);
            tag = marker;
            textheap = S32(S8(marker)) < 0;
            if (check == (textheap ? stored : tag)) {
                found = 1u;
                if (!length) goto finish;
                check = load<U32>(entry, 0);
                stored = load<U32>(text, 0);
                if (!(comparebytes((entryheap ? check : entry), (textheap ? stored : text), length))) goto finish;
            }
            matches = (matches - 1ull) & matches;
            remaining = matches;
        } while (remaining != 0ull);
    }
    found = 0u;
    check = flatset::hasempty(group);
    if (check) goto finish;
    step = step + 8u;
    pos = step + pos;
    goto probe;
finish:;
    return found;
}

// 原函式 2461
U32 buffers2461(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, value4 = 0, value5 = 0, wide0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0;
    F32 value17 = 0, value18 = 0;
    value7 = load<U32>(arg1, 12);
    value6 = value7 & (arg3 >> 7);
    value8 = arg2 + 2u;
    value5 = (U64((arg3 & 127u))) * 72340172838076673ull;
    value17 = load<F32>(arg2, 36);
    value9 = load<U32>(arg2, 28);
    value18 = load<F32>(arg2, 20);
    value10 = load<U32>(arg1, 4);
    value11 = load<U32>(arg1, 0);
    arg3 = 0u;
    value12 = U32(load<U8>(arg2, 0));
    value13 = U32(load<U8>(arg2, 1));
    value14 = U32(load<U8>(arg2, 16));
    value15 = U32(load<U8>(arg2, 24));
    value16 = U32(load<U8>(arg2, 32));
repeat2:;
    value4 = load<U64>((value6 + value11), 0u);
    value3 = value4 ^ value5;
    value3 = ((value3 ^ 18446744073709551615ull) & (value3 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value3)) {
        do {
            arg1 = ((U32(U64(__builtin_ctzg(value3, 64))) >> 3) + value6) & value7;
            arg2 = value10 + (arg1 * 44u);
            if (U32(load<U8>(arg2, 0)) != value12) goto done6;
            if (U32(load<U8>(arg2, 1)) != value13) goto done6;
            if ((comparebytes((arg2 + 2u), value8, 14u))) goto done6;
            if (U32(load<U8>(arg2, 16)) != value14) goto done6;
            if (load<F32>(arg2, 20) != value18) goto done6;
            if (U32(load<U8>(arg2, 24)) != value15) goto done6;
            if (load<U32>(arg2, 28) != value9) goto done6;
            if (U32(load<U8>(arg2, 32)) != value16) goto done6;
            if (load<F32>(arg2, 36) == value17) goto done3;
        done6:;
            value3 = (value3 - 1ull) & value3;
            wide0 = value3;
        } while (wide0 != 0ull);
    }
    arg1 = 4294967295u;
    word0 = ((value4 & ((value4 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done3;
    arg3 = arg3 + 8u;
    value6 = (arg3 + value6) & value7;
    goto repeat2;
done3:;
    return arg1;
}

// 原函式 2467
U32 buffers2467(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U64 value14 = 0, value15 = 0, value16 = 0, wide0;
    F32 value17 = 0;
    value6 = arg2 + 6u;
    value3 = arg3 >> 7;
    value16 = (U64((arg3 & 127u))) * 72340172838076673ull;
    value17 = load<F32>(arg2, 24);
    value7 = load<U32>(arg1, 4);
    value8 = load<U32>(arg1, 0);
    value4 = load<U32>(arg1, 12);
    value9 = U32(load<U8>(arg2, 0));
    value10 = U32(load<U8>(arg2, 1));
    value11 = U32(load<U8>(arg2, 4));
    value12 = U32(load<U8>(arg2, 5));
    value13 = U32(load<U8>(arg2, 20));
    arg1 = U32(load<U8>(arg2, 28));
repeat2:;
    arg2 = value3 & value4;
    value15 = load<U64>((value8 + arg2), 0u);
    value14 = value15 ^ value16;
    value14 = ((value14 ^ 18446744073709551615ull) & (value14 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value14)) {
        do {
            arg3 = ((U32(U64(__builtin_ctzg(value14, 64))) >> 3) + arg2) & value4;
            value3 = value7 + (arg3 << 6);
            if (U32(load<U8>(value3, 0)) != value9) goto done6;
            if (U32(load<U8>(value3, 1)) != value10) goto done6;
            if (U32(load<U8>(value3, 4)) != value11) goto done6;
            if (U32(load<U8>(value3, 5)) != value12) goto done6;
            if ((comparebytes((value3 + 6u), value6, 14u))) goto done6;
            if (U32(load<U8>(value3, 20)) != value13) goto done6;
            if (load<F32>(value3, 24) != value17) goto done6;
            if (U32(load<U8>(value3, 28)) == arg1) goto done3;
        done6:;
            value14 = (value14 - 1ull) & value14;
            wide0 = value14;
        } while (wide0 != 0ull);
    }
    arg3 = 4294967295u;
    word0 = ((value15 & ((value15 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done3;
    value5 = value5 + 8u;
    value3 = value5 + arg2;
    goto repeat2;
done3:;
    return arg3;
}

// 原函式 2476
U32 findglobaltextslot(U32 text, U32 hash) {
    U64 matches = 0, group = 0, repeated = 0, remaining;
    U32 cursor, mask, entry, external;
    U32 length = 0, step = 0, heap = 0, pos = 0, slot = 0, data = 0;
    U32 entries = 0, control = 0, check, stored, tag;
    check = load<U32>(text, 4);
    length = load<U8>(text, 11);
    external = S32(S8(length)) < 0;
    length = external ? check : length;
    check = load<U32>(text, 0);
    data = external ? check : text;
    cursor = hash >> 7;
    repeated = (U64((hash & 127u))) * flatset::ones;
    entries = load<U32>(flatset::globaltext + 4u, 0);
    control = load<U32>(flatset::globaltext, 0);
    mask = load<U32>(flatset::globaltext + 12u, 0);
    step = 0u;
probe:;
    pos = cursor & mask;
    group = load<U64>((control + pos), 0u);
    matches = flatset::candidates(group, repeated);
    if (matches) {
        do {
            slot = ((flatset::firstlane(matches)) + pos) & mask;
            entry = entries + (slot * 12u);
            stored = load<U32>(entry, 4);
            heap = load<U8>(entry, 11);
            tag = heap;
            heap = S32(S8(heap)) < 0;
            if (length == (heap ? stored : tag)) {
                if (!length) goto finish;
                check = load<U32>(entry, 0);
                if (!(comparebytes((heap ? check : entry), data, length))) goto finish;
            }
            matches = (matches - 1ull) & matches;
            remaining = matches;
        } while (remaining != 0ull);
    }
    slot = 0xffffffffu;
    check = flatset::hasempty(group);
    if (check) goto finish;
    step = step + 8u;
    cursor = step + pos;
    goto probe;
finish:;
    return slot;
}

// 原函式 2501
void buffers2501(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, word0;
    U64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U64 wide0;
    if (!(!load<U8>(4655512u, 0))) goto branch2;
    store<U32>(4655492u, 0, 4428464u);
    store<U32>(4655496u, 0, 0u);
    store<U32>(4655500u, 0, 0u);
    store<U32>(4655504u, 0, 0u);
    store<U32>(4655508u, 0, 0u);
    owners841();
    value6 = load<U32>(4655476u, 0);
    if (!(value6 != 4655480u)) goto branch3;
repeat4:;
    value16 = load<U64>(value6, 16);
    value3 = U32(value16);
    value15 = value16 >> (32ull & 63);
    value2 = U32(value15);
    if (value2 < 4u) {
        value4 = value2;
        value5 = value4;
        word0 = value5;
        goto done5;
    }
    value5 = value2 - 4u;
    if (value5 & 4u) {
        value4 = value2;
        goto done7;
    }
    value4 = load<U32>(value3, 0) * 1540483477u;
    value4 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value3 = value3 + 4u;
    value2 = value5;
done7:;
    if (value5 < 4u) goto done5;
    do {
        value5 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value5 >> 24) ^ value5) * 1540483477u;
        value5 = load<U32>(value3, 0) * 1540483477u;
        value4 = word0 ^ (((((value5 >> 24) ^ value5) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        value5 = value2;
        word0 = value5;
    } while (value2 > 3u);
done5:;
    switch ((value5 - 1u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done13;
        default: goto done10;
    }
done13:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done12:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done11:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done10:;
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value18 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value17 = (value18 >> (32ull & 63)) ^ value18;
    value18 = (value17 & 127ull) * 72340172838076673ull;
    value4 = U32(value17);
    value2 = value4 >> 7;
    value3 = 0u;
    value11 = load<U32>(4655496u, 0);
    value10 = load<U32>(4655492u, 0);
    value8 = load<U32>(4655504u, 0);
    value5 = U32(value15);
    if (value5) {
        value7 = U32(value16);
    repeat18:;
        value9 = value2 & value8;
        value17 = load<U64>((value10 + value9), 0u);
        value15 = value17 ^ value18;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value2 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value9) & value8;
                value19 = load<U64>((value11 + (value2 << 4)), 0u);
                if (value5 == (U32((value19 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value19), value7, value5)) goto done16;
                }
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (wide0 != 0ull);
        }
        word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done15;
        value3 = value3 + 8u;
        value2 = value3 + value9;
        goto repeat18;
    }
repeat22:;
    value5 = value2 & value8;
    value17 = load<U64>((value10 + value5), 0u);
    value15 = value17 ^ value18;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            value2 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value5) & value8;
            if ((load<U64>((value11 + (value2 << 4)), 0u)) < 4294967296ull) goto done16;
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (!U32(!wide0));
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done15;
    value3 = value3 + 8u;
    value2 = value3 + value5;
    goto repeat22;
done16:;
    if (!(value2 != 4294967295u)) {
    done15:;
        value2 = recordwriters2499(value4);
        value11 = load<U32>(4655496u, 0);
        value3 = value11 + (value2 << 4);
        store<U64>(value3, 8, value16);
        store<U64>(value3, 0, value16);
        value10 = load<U32>(4655492u, 0);
        value3 = value4 & 127u;
        store<U8>((value2 + value10), 0u, value3);
        value8 = load<U32>(4655504u, 0);
        store<U8>((value10 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value3);
    }
    value2 = load<U32>(value6, 32);
    if (!value2) goto branch25;
    value12 = load<U32>(value6, 40);
    value14 = value12 + (value2 << 3);
repeat26:;
    value16 = load<U64>(value12, 0);
    value9 = U32(value16);
    value5 = U32((value16 >> (32ull & 63)));
    if (value5 < 4u) {
        value3 = value9;
        value4 = value5;
        value7 = value4;
        word0 = value7;
        goto done27;
    }
    value3 = value9;
    value2 = value5;
    value4 = value2;
    word0 = value4;
    value7 = value2 - 4u;
    if (!(value7 & 4u)) {
        value2 = load<U32>(value9, 0) * 1540483477u;
        value4 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value5 * 1540483477u);
        value3 = value9 + 4u;
        value2 = value7;
    }
    if (value7 < 4u) goto done27;
    do {
        value7 = load<U32>(value3, 4) * 1540483477u;
        word0 = ((value7 >> 24) ^ value7) * 1540483477u;
        value7 = load<U32>(value3, 0) * 1540483477u;
        value4 = word0 ^ (((((value7 >> 24) ^ value7) * 1540483477u) ^ (value4 * 1540483477u)) * 1540483477u);
        value3 = value3 + 8u;
        value2 = value2 - 8u;
        value7 = value2;
        word0 = value7;
    } while (value2 > 3u);
done27:;
    switch ((value7 - 1u)) {
        case 0: goto done32;
        case 1: goto done33;
        case 2: goto done34;
        default: goto done31;
    }
done34:;
    value4 = (U32(load<U8>(value3, 2)) << 16) ^ value4;
done33:;
    value4 = (U32(load<U8>(value3, 1)) << 8) ^ value4;
done32:;
    value4 = (value4 ^ U32(load<U8>(value3, 0))) * 1540483477u;
done31:;
    value19 = load<U64>(value6, 16);
    value2 = ((value4 >> 13) ^ value4) * 1540483477u;
    value15 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value15 = (value15 >> (32ull & 63)) ^ value15;
    value18 = (value15 & 127ull) * 72340172838076673ull;
    value4 = U32(value15);
    value3 = value4 >> 7;
    value7 = 0u;
    if (!value5) {
    repeat39:;
        value2 = value3 & value8;
        value17 = load<U64>((value10 + value2), 0u);
        value15 = value17 ^ value18;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value2) & value8;
                if ((load<U64>((value11 + (value3 << 4)), 0u)) < 4294967296ull) goto done37;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (!U32(!wide0));
        }
        word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done36;
        value7 = value7 + 8u;
        value3 = value7 + value2;
        goto repeat39;
    }
repeat42:;
    value2 = value3 & value8;
    value17 = load<U64>((value10 + value2), 0u);
    value15 = value17 ^ value18;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value2) & value8;
            value20 = load<U64>((value11 + (value3 << 4)), 0u);
            if (value5 == (U32((value20 >> (32ull & 63))))) {
                if (!comparebytes(U32(value20), value9, value5)) goto done37;
            }
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (wide0 != 0ull);
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done36;
    value7 = value7 + 8u;
    value3 = value7 + value2;
    goto repeat42;
done37:;
    if (!(value3 != 4294967295u)) {
    done36:;
        value2 = recordwriters2499(value4);
        value11 = load<U32>(4655496u, 0);
        value3 = value11 + (value2 << 4);
        store<U64>(value3, 8, value19);
        store<U64>(value3, 0, value16);
        value10 = load<U32>(4655492u, 0);
        value3 = value4 & 127u;
        store<U8>((value2 + value10), 0u, value3);
        value8 = load<U32>(4655504u, 0);
        store<U8>((value10 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value3);
    }
    value12 = value12 + 8u;
    if (value12 != value14) goto repeat26;
branch25:;
    value2 = load<U32>(value6, 4);
    if (value2) {
        do {
            value3 = value2;
            value2 = load<U32>(value3, 0);
        } while (value2);
        goto done46;
    }
    do {
        value3 = load<U32>(value6, 8);
        value2 = U32(load<U32>(value3, 0) != value6);
        value6 = value3;
    } while (value2);
done46:;
    value6 = value3;
    if (value6 != 4655480u) goto repeat4;
branch3:;
    store<U8>(4655512u, 0, 1u);
branch2:;
    value9 = U32(arg2);
    value4 = U32((arg2 >> (32ull & 63)));
    if (value4 < 4u) {
        value5 = value9;
        value6 = value4;
        value3 = value6;
        word0 = value3;
        goto done50;
    }
    value3 = value4 - 4u;
    if (value3 & 4u) {
        value2 = value4;
        value6 = value2;
        word0 = value6;
        word0 = value9;
        goto done52;
    }
    value2 = load<U32>(value9, 0) * 1540483477u;
    value6 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value4 * 1540483477u);
    value2 = value3;
    word0 = value9 + 4u;
done52:;
    value5 = word0;
    if (value3 < 4u) goto done50;
    value3 = value2;
    do {
        value2 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value5, 0) * 1540483477u;
        value6 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value6 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done50:;
    switch ((value3 - 1u)) {
        case 0: goto done56;
        case 1: goto done57;
        case 2: goto done58;
        default: goto done55;
    }
done58:;
    value6 = (U32(load<U8>(value5, 2)) << 16) ^ value6;
done57:;
    value6 = (U32(load<U8>(value5, 1)) << 8) ^ value6;
done56:;
    value6 = (value6 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done55:;
    value2 = ((value6 >> 13) ^ value6) * 1540483477u;
    arg2 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    arg2 = (arg2 >> (32ull & 63)) ^ arg2;
    value15 = (arg2 & 127ull) * 72340172838076673ull;
    value3 = U32(arg2) >> 7;
    value5 = load<U32>(4655496u, 0);
    value7 = load<U32>(4655492u, 0);
    value6 = load<U32>(4655504u, 0);
    if (!value4) {
    repeat63:;
        value4 = value3 & value6;
        value16 = load<U64>((value7 + value4), 0u);
        arg2 = value16 ^ value15;
        arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg2)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value4) & value6;
                value2 = value5 + (value3 << 4);
                if (load<U64>(value2, 0) < 4294967296ull) goto done61;
                arg2 = (arg2 - 1ull) & arg2;
                wide0 = arg2;
            } while (!U32(!wide0));
        }
        word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done60;
        value13 = value13 + 8u;
        value3 = value13 + value4;
        goto repeat63;
    }
repeat66:;
    value8 = value3 & value6;
    value16 = load<U64>((value7 + value8), 0u);
    arg2 = value16 ^ value15;
    arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg2)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value8) & value6;
            value2 = value5 + (value3 << 4);
            value18 = load<U64>(value2, 0);
            if (value4 == (U32((value18 >> (32ull & 63))))) {
                if (!comparebytes(U32(value18), value9, value4)) goto done61;
            }
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (wide0 != 0ull);
    }
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done60;
    value13 = value13 + 8u;
    value3 = value13 + value8;
    goto repeat66;
done61:;
    if (!(value3 != value6)) {
    done60:;
        store<U8>(arg1, 0, 0u);
        store<U8>(arg1, 8, 0u);
        return;
    }
    store<U64>(arg1, 0, load<U64>(value2, 8));
    store<U8>(arg1, 8, 1u);
}

// 原函式 2543
void buffers2543(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 frame = 0, value9 = 0, word0, word1;
    U64 value10 = 0, value11 = 0;
    frame = clientmem::pushframe(96);
    word0 = fillmemory((arg1 + 88u), 0u, 5440u);
    value7 = load<U32>(arg2, 0);
    value6 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value4 = load<U32>(arg2, 8);
        value2 = value4 + 1u;
        value3 = value4 + 2u;
        word0 = value3;
        if (word0 > value6) goto done2;
        store<U32>(arg2, 8, value3);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value3;
            goto done2;
        }
        if (value3 != value6) goto done3;
        value2 = value3;
        goto done2;
    }
    value2 = load<U32>(arg2, 8);
    value3 = value2 + 1u;
    word0 = value3;
    if (word0 > value6) goto done2;
    store<U32>(arg2, 8, value3);
    value4 = load<S8>((value2 + value7), 0u);
    value5 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value3;
        goto done8;
    }
    store<U32>(arg2, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done8:;
    value5 = ((value4 & 127u) << 7) | value5;
    if (S32(S8(value4)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value4 = 0u;
    value3 = value2 + 1u;
    word1 = value3;
    if (value6 < word1) {
        value3 = value2;
        goto done10;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done10:;
    value5 = ((value4 & 127u) << 14) | value5;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = 0u;
    value4 = value3 + 1u;
    if (value6 < value4) {
        value4 = value3;
        goto done14;
    }
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done14:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = value4 + 1u;
    if (value6 < value2) {
        value2 = value4;
        goto done2;
    }
    store<U32>(arg2, 8, value2);
    value5 = (U32(load<U8>((value4 + value7), 0u)) << 28) | value5;
    goto done2;
done3:;
    value2 = value4 + 3u;
    if (value6 < value2) {
        value2 = value3;
        goto done19;
    }
    store<U32>(arg2, 8, value2);
    value9 = U32(load<U8>((value3 + value7), 0u));
done19:;
    value5 = ((value9 & 127u) << 7) | value5;
    if (S32(S8(value9)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value4 = 0u;
    value3 = value2 + 1u;
    word1 = value3;
    if (value6 < word1) {
        value3 = value2;
        goto done21;
    }
    store<U32>(arg2, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value4 & 127u) << 14) | value5;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = 0u;
    value4 = value3 + 1u;
    if (value6 < value4) {
        value4 = value3;
        goto done25;
    }
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done25:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value4 + 1u;
    if (value6 < value2) {
        value2 = value4;
        goto done29;
    }
    store<U32>(arg2, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u)) << 28;
done29:;
    value5 = value3 | value5;
done2:;
    value3 = value6 - value2;
    value3 = U32(value3 < value5) ? value3 : value5;
    value5 = value3 + value2;
    store<U32>(arg2, 8, value5);
    word0 = fillmemory((frame + 8u), 0u, 85u);
    value2 = value2 + value7;
    if (value3 <= 84u) {
        value4 = frame + 8u;
        word0 = fillmemory((value4 + value3), 0u, (85u - value3));
        word0 = copymemory(value4, value2, value3);
        goto done31;
    }
    word0 = copymemory((frame + 8u), value2, 85u);
done31:;
    copydest = copymemory(arg1, (frame + 8u), 85u);
    arg1 = 0u;
    do {
        value10 = 0ull;
        value11 = 0ull;
        if ((U32(load<U8>((copydest + (arg1 >> 3)), 0u)) >> ((arg1 & 7u) & 31)) & 1u) {
            do {
                value2 = 0u;
                value3 = value5 + 1u;
                word1 = value3;
                if (value6 >= word1) {
                    store<U32>(arg2, 8, value3);
                    value2 = U32(load<U8>((value5 + value7), 0u));
                    value5 = value3;
                }
                value11 = ((U64(value2) & 127ull) << (value10 & 63)) | value11;
                if (S32(S8(value2)) >= 0) goto done37;
                if (value10 > 56ull) goto done37;
                value10 = value10 + 7ull;
            } while (value5 != value6);
        done37:;
            store<U64>((copydest + (arg1 << 3)), 88u, value11);
        }
        ++arg1;
        word0 = arg1;
    } while (word0 != 680u);
    clientmem::popframe(frame, 96);
}

// 原函式 2546
void buffers2546(U32 arg1, F32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value8 = 0;
    U32 word0, word1;
    F64 value9 = 0;
    frame = clientmem::pushframe(240);
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    savecanvas(load<U32>(value5, 228));
    const U32 copydest = copymemory(((frame + 48u) | 4u), value5, 184u);
    word0 = load<U32>(arg1, 0);
    value6 = load<U32>(word0, 0);
    value8 = load<U32>(value6, 216);
    store<U32>(value6, 216, arg3);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    word0 = load<U32>(arg3, 228);
    const F64 minimum = __builtin_wasm_min_f64(F64(arg2), 1.0);
    value9 = U32(arg2 < 0.0f) ? 0.0 : minimum;
    arg2 = F32((((1.0 - value9) * 162.3300018310547) - (value9 + value9)));
    rectpath(word0, 0.0f, arg2, 120.0f, (170.0f - arg2));
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    clippath(load<U32>(word0, 228));
    if (!(U32(load<U8>(6258616u, 0)) & 1u)) {
        indirect410(6258188u, 362495u);
        store<U8>(6258616u, 0, 1u);
    }
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    store<U8>(frame, 22, 222u);
    store<U8>(frame, 42, 222u);
    store<U16>(frame, 40, 56095u);
    store<U16>(frame, 20, 56095u);
    setfillcolor(arg3, (frame + 20u));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    value4 = owners382(6258188u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg3);
        word0 = load<U32>(arg3, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6258576u, 0)));
    }
    if (!(U32(load<U8>(6259048u, 0)) & 1u)) {
        indirect410(6258620u, 322626u);
        store<U8>(6259048u, 0, 1u);
    }
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    store<U8>(frame, 18, 200u);
    store<U8>(frame, 34, 200u);
    store<U16>(frame, 32, 50716u);
    store<U16>(frame, 16, 50716u);
    setfillcolor(arg3, (frame + 16u));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    value4 = owners382(6258620u);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform(arg3);
        word0 = load<U32>(arg3, 228);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6259008u, 0)));
    }
    if (!(U32(load<U8>(6259480u, 0)) & 1u)) {
        indirect410(6259052u, 346887u);
        store<U8>(6259480u, 0, 1u);
    }
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    store<U8>(frame, 14, 245u);
    store<U8>(frame, 26, 245u);
    store<U16>(frame, 24, 62086u);
    store<U16>(frame, 12, 62086u);
    setfillcolor(arg3, (frame + 12u));
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    arg3 = owners382(6259052u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6259440u, 0)));
    }
    store<U32>(value6, 216, value8);
    arg1 = copymemory(value5, copydest, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 240);
}

// 原函式 2558
void buffers2558(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    value7 = U32(arg2);
    value6 = U32((arg2 >> (32ull & 63)));
    if (value6 < 4u) {
        value5 = value7;
        value2 = value6;
        value3 = value2;
        word0 = value3;
        goto done2;
    }
    value3 = value6 - 4u;
    if (value3 & 4u) {
        value4 = value6;
        value2 = value4;
        word0 = value2;
        word0 = value7;
        goto done4;
    }
    value4 = load<U32>(value7, 0) * 1540483477u;
    value2 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value6 * 1540483477u);
    value4 = value3;
    word0 = value7 + 4u;
done4:;
    value5 = word0;
    if (value3 < 4u) goto done2;
    value3 = value4;
    do {
        value4 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value5, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done2:;
    switch ((value3 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value2 = (U32(load<U8>(value5, 2)) << 16) ^ value2;
done9:;
    value2 = (U32(load<U8>(value5, 1)) << 8) ^ value2;
done8:;
    value2 = (value2 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done7:;
    value4 = ((value2 >> 13) ^ value2) * 1540483477u;
    arg2 = (U64(((value4 >> 15) ^ value4))) * 3432918353ull;
    arg2 = (arg2 >> (32ull & 63)) ^ arg2;
    value12 = (arg2 & 127ull) * 72340172838076673ull;
    value3 = U32(arg2) >> 7;
    value5 = load<U32>(5582752u, 0);
    value10 = load<U32>(5582748u, 0);
    value8 = load<U32>(5582760u, 0);
    if (!value6) {
    repeat14:;
        value2 = value3 & value8;
        value11 = load<U64>((value10 + value2), 0u);
        arg2 = value11 ^ value12;
        arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg2)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value2) & value8;
                value4 = value5 + (value3 * 12u);
                if (load<U64>(value4, 0) < 4294967296ull) goto done12;
                arg2 = (arg2 - 1ull) & arg2;
                wide0 = arg2;
            } while (!U32(!wide0));
        }
        word0 = ((value11 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done11;
        value9 = value9 + 8u;
        value3 = value9 + value2;
        goto repeat14;
    }
repeat17:;
    value2 = value3 & value8;
    value13 = load<U64>((value10 + value2), 0u);
    arg2 = value13 ^ value12;
    arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg2)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value2) & value8;
            value4 = value5 + (value3 * 12u);
            value11 = load<U64>(value4, 0);
            if (value6 == (U32((value11 >> (32ull & 63))))) {
                if (!comparebytes(U32(value11), value7, value6)) goto done12;
            }
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (wide0 != 0ull);
    }
    word0 = ((value13 & ((value13 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done11;
    value9 = value9 + 8u;
    value3 = value9 + value2;
    goto repeat17;
done12:;
    store<U32>(arg1, 4, value4);
    store<U32>(arg1, 0, (value3 + value10));
    return;
done11:;
    store<U32>(arg1, 0, (value8 + value10));
}

// 原函式 2569
U32 buffers2569(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0;
    F64 decimal2, decimal3;
    frame = clientmem::pushframe(160);
    if (!(S32(arg2) >= 3)) goto branch2;
    value2 = U32(S32(arg2) < 8);
    value3 = 1u;
    value10 = load<F64>(arg1, 16);
    decimal0 = value10;
    value11 = load<F64>(arg1, 0);
    if (decimal0 > value11) {
        value11 = value10;
        goto done3;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 24);
        if (decimal0 < load<F64>(arg1, 8)) goto done3;
    }
    value3 = 0u;
done3:;
    value6 = value2 ? arg2 : 8u;
    value2 = 2u;
    value10 = load<F64>(arg1, 32);
    if (value11 < value10) {
        value11 = value10;
        goto done6;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 40);
        if (decimal0 < (load<F64>((arg1 + (value3 << 4)), 8u))) goto done6;
    }
    value2 = value3;
done6:;
    arg2 = 3u;
    if (value6 == 3u) goto done9;
    value10 = load<F64>(arg1, 48);
    if (value11 < value10) {
        value11 = value10;
        goto done10;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 56);
        if (decimal0 < (load<F64>((arg1 + (value2 << 4)), 8u))) goto done10;
    }
    arg2 = value2;
done10:;
    value2 = 4u;
    if (value6 == 4u) {
        value2 = arg2;
        goto done9;
    }
    value10 = load<F64>(arg1, 64);
    if (value11 < value10) {
        value11 = value10;
        goto done14;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 72);
        if (decimal0 < (load<F64>((arg1 + (arg2 << 4)), 8u))) goto done14;
    }
    value2 = arg2;
done14:;
    arg2 = 5u;
    if (value6 == 5u) goto done9;
    value10 = load<F64>(arg1, 80);
    if (value11 < value10) {
        value11 = value10;
        goto done17;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 88);
        if (decimal0 < (load<F64>((arg1 + (value2 << 4)), 8u))) goto done17;
    }
    arg2 = value2;
done17:;
    value2 = 6u;
    if (value6 == 6u) {
        value2 = arg2;
        goto done9;
    }
    value10 = load<F64>(arg1, 96);
    if (value11 < value10) {
        value11 = value10;
        goto done21;
    }
    if (value10 == value11) {
        decimal0 = load<F64>(arg1, 104);
        if (decimal0 < (load<F64>((arg1 + (arg2 << 4)), 8u))) goto done21;
    }
    value2 = arg2;
done21:;
    if (value6 == 7u) goto done9;
    value10 = load<F64>(arg1, 112);
    if (value11 < value10) {
        value2 = 7u;
        goto done9;
    }
    if (value10 != value11) goto done9;
    decimal0 = load<F64>(arg1, 120);
    if (!U32(decimal0 < (load<F64>((arg1 + (value2 << 4)), 8u)))) goto done9;
    value2 = 7u;
done9:;
    value7 = value2;
    do {
        value8 = value4;
        store<U32>(((frame + 128u) + (value8 << 2)), 0u, value7);
        value9 = arg1 + (value7 << 4);
        arg2 = 1u;
        value3 = 0u;
        do {
            value4 = value3;
            value3 = arg2;
            if (value4 == value7) goto done27;
            word1 = value4;
            value4 = arg1 + (value4 << 4);
            decimal2 = load<F64>(value4, 0);
            value10 = load<F64>(value9, 0);
            value12 = decimal2 - value10;
            value3 = arg1 + (arg2 << 4);
            decimal3 = load<F64>(value3, 8);
            value11 = load<F64>(value9, 8);
            value13 = decimal3 - value11;
            value14 = load<F64>(value3, 0) - value10;
            value10 = load<F64>(value4, 8) - value11;
            value11 = (value12 * value13) - (value14 * value10);
            value3 = U32(U32(value11 < 0.0) ? arg2 : word1);
            if (value11 != 0.0) goto done27;
            if (!U32(((value14 * value14) + (value13 * value13)) > ((value12 * value12) + (value10 * value10)))) goto done27;
            value3 = arg2;
        done27:;
            ++arg2;
            word0 = arg2;
        } while (word0 != value6);
        value4 = value8 + 1u;
        value7 = value3;
        word1 = value7;
    } while (value2 != word1);
    if (!value8) {
        arg2 = 0u;
        goto done29;
    }
    value8 = value4 & 1u;
    value7 = value4 & 4294967294u;
    arg2 = 0u;
    do {
        value3 = frame + (arg2 << 4);
        value9 = frame + 128u;
        value2 = arg1 + ((load<U32>((value9 + (arg2 << 2)), 0u)) << 4);
        store<U64>(value3, 0, load<U64>(value2, 0));
        store<U64>(value3, 8, load<U64>(value2, 8));
        value2 = arg2 | 1u;
        value3 = frame + (value2 << 4);
        value2 = arg1 + ((load<U32>(((value2 << 2) + value9), 0u)) << 4);
        store<U64>(value3, 0, load<U64>(value2, 0));
        store<U64>(value3, 8, load<U64>(value2, 8));
        arg2 = arg2 + 2u;
        word0 = arg2;
    } while (word0 != value7);
    if (value8) {
    done29:;
        value2 = frame + (arg2 << 4);
        arg2 = arg1 + ((load<U32>(((frame + 128u) + (arg2 << 2)), 0u)) << 4);
        store<U64>(value2, 0, load<U64>(arg2, 0));
        store<U64>(value2, 8, load<U64>(arg2, 8));
    }
    word0 = copymemory(arg1, frame, (value4 << 4));
branch2:;
    clientmem::popframe(frame, 160);
    return value4;
}

// 原函式 2578
void buffers2578(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, scratch6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, word0, word1, word2;
    U64 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, wide0;
    U64 wide1;
    frame = clientmem::pushframe(48);
    if (!(!load<U8>(5582796u, 0))) goto branch2;
    scratch6 = clientmem::pushframe(144);
    store<U8>(scratch6, 140, 4u);
    store<U32>(scratch6, 136, 3u);
    store<U8>(scratch6, 128, 9u);
    store<U32>(scratch6, 124, 1u);
    store<U8>(scratch6, 116, 8u);
    store<U32>(scratch6, 112, 1u);
    store<U8>(scratch6, 104, 7u);
    store<U32>(scratch6, 100, 1u);
    store<U8>(scratch6, 92, 6u);
    store<U32>(scratch6, 88, 1u);
    store<U8>(scratch6, 80, 5u);
    store<U32>(scratch6, 76, 1u);
    store<U8>(scratch6, 68, 4u);
    store<U32>((scratch6 + 64u), 0u, 1u);
    store<U8>(scratch6, 56, 3u);
    store<U32>(scratch6, 52, 1u);
    store<U8>(scratch6, 44, 2u);
    store<U32>(scratch6, 40, 1u);
    store<U8>(scratch6, 32, 1u);
    store<U32>(scratch6, 28, 2u);
    store<U8>(scratch6, 20, 1u);
    store<U32>(scratch6, 16, 1u);
    store<U32>(scratch6, 132, 392748u);
    store<U32>(scratch6, 120, 380624u);
    store<U32>(scratch6, 108, 372064u);
    store<U32>(scratch6, 96, 378082u);
    store<U32>(scratch6, 84, 367042u);
    store<U32>(scratch6, 72, 384970u);
    store<U32>(scratch6, 60, 386045u);
    store<U32>(scratch6, 48, 398597u);
    store<U32>(scratch6, 36, 380621u);
    store<U32>(scratch6, 24, 381972u);
    store<U32>(scratch6, 12, 384400u);
    store<U8>(scratch6, 8, 0u);
    store<U32>(scratch6, 4, 1u);
    store<U32>(scratch6, 0, 401648u);
    store<U32>(5582776u, 0, 4436096u);
    store<U32>(5582780u, 0, 0u);
    store<U32>(5582784u, 0, 0u);
    store<U32>(5582788u, 0, 0u);
    store<U32>(5582792u, 0, 0u);
    owners1598(15u);
repeat3:;
    value9 = scratch6 + (value12 * 12u);
    value19 = load<U64>(value9, 0);
    value8 = U32(value19);
    value17 = value19 >> (32ull & 63);
    value2 = U32(value17);
    word0 = value2;
    if (word0 < 4u) {
        value5 = value2;
        value3 = value5;
        word0 = value3;
        goto done4;
    }
    value3 = value2 - 4u;
    if (value3 & 4u) {
        value5 = value2;
        goto done6;
    }
    value4 = load<U32>(value8, 0) * 1540483477u;
    value5 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u);
    value8 = value8 + 4u;
    value2 = value3;
done6:;
    if (value3 < 4u) goto done4;
    do {
        value4 = load<U32>(value8, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value8, 0) * 1540483477u;
        value5 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value8 = value8 + 8u;
        value2 = value2 - 8u;
        value3 = value2;
        word0 = value3;
    } while (value2 > 3u);
done4:;
    switch ((value3 - 1u)) {
        case 0: goto done10;
        case 1: goto done11;
        case 2: goto done12;
        default: goto done9;
    }
done12:;
    value5 = (U32(load<U8>(value8, 2)) << 16) ^ value5;
done11:;
    value5 = (U32(load<U8>(value8, 1)) << 8) ^ value5;
done10:;
    value5 = (value5 ^ U32(load<U8>(value8, 0))) * 1540483477u;
done9:;
    value2 = ((value5 >> 13) ^ value5) * 1540483477u;
    value18 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value20 = (value18 >> (32ull & 63)) ^ value18;
    value18 = (value20 & 127ull) * 72340172838076673ull;
    value4 = U32(value20);
    value3 = value4 >> 7;
    value2 = 0u;
    value5 = load<U32>(5582780u, 0);
    value13 = load<U32>(5582776u, 0);
    value8 = load<U32>(5582788u, 0);
    value7 = U32(value17);
    if (value7) {
        value14 = U32(value19);
    repeat17:;
        value11 = value3 & value8;
        value20 = load<U64>((value13 + value11), 0u);
        value17 = value20 ^ value18;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value11) & value8;
                value21 = load<U64>((value5 + (value3 * 12u)), 0u);
                if (value7 == (U32((value21 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value21), value14, value7)) goto done15;
                }
                value17 = (value17 - 1ull) & value17;
                wide0 = value17;
            } while (wide0 != 0ull);
        }
        word0 = ((value20 & ((value20 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done14;
        value2 = value2 + 8u;
        value3 = value2 + value11;
        goto repeat17;
    }
repeat21:;
    value7 = value3 & value8;
    value20 = load<U64>((value13 + value7), 0u);
    value17 = value20 ^ value18;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value7) & value8;
            if ((load<U64>((value5 + (value3 * 12u)), 0u)) < 4294967296ull) goto done15;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (!U32(!wide0));
    }
    word0 = ((value20 & ((value20 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done14;
    value2 = value2 + 8u;
    value3 = value2 + value7;
    goto repeat21;
done15:;
    if (!(value3 != 4294967295u)) {
    done14:;
        value2 = recordwriters2518(value4);
        value5 = load<U32>(5582780u, 0);
        value3 = value5 + (value2 * 12u);
        store<U64>(value3, 0, value19);
        store<U8>(value3, 8, U32(load<U8>(value9, 8)));
        value13 = load<U32>(5582776u, 0);
        value4 = value4 & 127u;
        store<U8>((value2 + value13), 0u, value4);
        value8 = load<U32>(5582788u, 0);
        store<U8>((value13 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value4);
    }
    ++value12;
    word0 = value12;
    if (word0 != 12u) goto repeat3;
    value12 = 0u;
repeat24:;
    if ((value12 & 255u) > 9u) {
        value2 = 418247u;
        value17 = 4295385543ull;
        value7 = 1u;
        value11 = 418247u;
        value3 = 1u;
        goto done26;
    }
    value2 = S32((value12 << 24)) >> (22 & 31);
    value7 = load<U32>((value2 + 4559492u), 0u);
    value17 = U64(value7) << (32ull & 63);
    value11 = load<U32>((value2 + 4559452u), 0u);
    value19 = U64(value11);
    if (value7 < 4u) {
        value2 = value11;
        value3 = value7;
        value9 = value3;
        word0 = value9;
        goto done28;
    }
    value2 = value11;
    value4 = value7;
    value3 = value4;
    value9 = value3 - 4u;
    if (!(value9 & 4u)) {
        value2 = load<U32>(value11, 0) * 1540483477u;
        value3 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value7 * 1540483477u);
        value4 = value9;
        value2 = value11 + 4u;
    }
    if (value9 < 4u) goto done28;
    do {
        value9 = load<U32>(value2, 4) * 1540483477u;
        word0 = ((value9 >> 24) ^ value9) * 1540483477u;
        value9 = load<U32>(value2, 0) * 1540483477u;
        value3 = word0 ^ (((((value9 >> 24) ^ value9) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value2 = value2 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
    value9 = value4;
done28:;
    value17 = value17 | value19;
    switch ((value9 - 1u)) {
        case 0: goto done26;
        case 1: goto done32;
        case 2: goto done33;
        default: goto done25;
    }
done33:;
    value3 = (U32(load<U8>(value2, 2)) << 16) ^ value3;
done32:;
    value3 = (U32(load<U8>(value2, 1)) << 8) ^ value3;
done26:;
    value3 = (value3 ^ U32(load<U8>(value2, 0))) * 1540483477u;
done25:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value19 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value18 = (value19 >> (32ull & 63)) ^ value19;
    value19 = (value18 & 127ull) * 72340172838076673ull;
    value4 = U32(value18);
    value3 = value4 >> 7;
    value2 = 0u;
    value9 = U32((value17 >> (32ull & 63)));
    if (value9) {
        value16 = U32(value17);
    repeat38:;
        value14 = value3 & value8;
        value18 = load<U64>((value13 + value14), 0u);
        value17 = value18 ^ value19;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value14) & value8;
                value20 = load<U64>((value5 + (value3 * 12u)), 0u);
                if (value9 == (U32((value20 >> (32ull & 63))))) {
                    if (!comparebytes(U32(value20), value16, value9)) goto done36;
                }
                value17 = (value17 - 1ull) & value17;
                wide0 = value17;
            } while (wide0 != 0ull);
        }
        word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done35;
        value2 = value2 + 8u;
        value3 = value2 + value14;
        goto repeat38;
    }
repeat42:;
    value9 = value3 & value8;
    value18 = load<U64>((value13 + value9), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value9) & value8;
            if ((load<U64>((value5 + (value3 * 12u)), 0u)) < 4294967296ull) goto done36;
            value17 = (value17 - 1ull) & value17;
            wide0 = value17;
        } while (!U32(!wide0));
    }
    word0 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done35;
    value2 = value2 + 8u;
    value3 = value2 + value9;
    goto repeat42;
done36:;
    if (!(value3 != 4294967295u)) {
    done35:;
        value2 = recordwriters2518(value4);
        value5 = load<U32>(5582780u, 0);
        value3 = value5 + (value2 * 12u);
        store<U8>(value3, 8, value12);
        store<U32>(value3, 4, value7);
        store<U32>(value3, 0, value11);
        value13 = load<U32>(5582776u, 0);
        value4 = value4 & 127u;
        store<U8>((value2 + value13), 0u, value4);
        value8 = load<U32>(5582788u, 0);
        store<U8>((value13 + ((value8 & (value2 - 8u)) + (value8 & 7u))), 1u, value4);
    }
    ++value12;
    word0 = value12;
    if (word0 != 10u) goto repeat24;
    clientmem::popframe(scratch6, 144);
    store<U8>(5582796u, 0, 1u);
branch2:;
    value4 = load<U32>(arg2, 0);
    value2 = load<U32>(arg2, 4);
    value3 = value4 + value2;
    word0 = arg1;
    if (!value2) goto done49;
    value2 = value4;
    do {
        value5 = load<U8>(value2, 0);
        if (!(value5 == 48u)) goto branch51;
        ++value2;
        word1 = value2;
    } while (word1 != value3);
    goto done49;
branch51:;
    if (value2 == value3) goto done49;
    if (!(((value5 - 48u) & 255u) < 10u)) {
        value3 = value2;
    done49:;
        value2 = 0u;
        if (value3 == value4) goto done47;
        goto done46;
    }
    value4 = 10u;
    do {
        value5 = U32(load<U8>(value2, 0)) - 48u;
        if ((value5 & 255u) >= 10u) {
            value5 = load<U32>((frame + (value4 << 2)), 0u);
            goto done53;
        }
        --value4;
        store<U32>((frame + (value4 << 2)), 0u, value5);
        ++value2;
        word1 = value2;
        if (word1 == value3) goto done53;
    } while (value4);
done53:;
    if (S32(value4) > 7) goto done55;
    value7 = value4 + 1u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 2u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 100u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 3u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 1000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 4u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 5u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 100000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 6u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 1000000u) + value5;
    if (value7 == 8u) goto done55;
    value7 = value4 + 7u;
    value5 = ((load<U32>((frame + (value7 << 2)), 0u)) * 10000000u) + value5;
    if (value7 == 8u) goto done55;
    value5 = ((load<U32>(((value4 << 2) + frame), 32u)) * 100000000u) + value5;
done55:;
    wide1 = load<U32>(frame, 36);
    value17 = wide1 * U64(load<U32>((((0u - value4) << 2) + 4610164u), 0u));
    value4 = U32(value17);
    value2 = value2 - U32((U32((value17 >> (32ull & 63)))) != 0u);
    word2 = value2;
    if (value3 != word2) {
        if (((U32(load<U8>(value2, 0)) - 48u) & 255u) < 10u) goto done47;
        if (value4 <= (value5 ^ 4294967295u)) goto done56;
        goto done47;
    }
    if (value4 > (value5 ^ 4294967295u)) goto done47;
done56:;
    value2 = value4 + value5;
    word1 = value2;
    if (word1 <= 9u) goto done46;
done47:;
    value17 = load<U64>(arg2, 0);
    value7 = U32(value17);
    value5 = U32((value17 >> (32ull & 63)));
    if (value5 < 4u) {
        value2 = value7;
        value3 = value5;
        value4 = value3;
        word1 = value4;
        goto done58;
    }
    value4 = value5 - 4u;
    word1 = value4;
    if (word1 & 4u) {
        arg2 = value5;
        value3 = arg2;
        word1 = value3;
        word1 = value7;
        goto done60;
    }
    arg2 = load<U32>(value7, 0) * 1540483477u;
    value3 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value5 * 1540483477u);
    arg2 = value4;
    word1 = value7 + 4u;
done60:;
    value2 = word1;
    if (value4 < 4u) goto done58;
    value4 = arg2;
    do {
        arg2 = load<U32>(value2, 4) * 1540483477u;
        word1 = ((arg2 >> 24) ^ arg2) * 1540483477u;
        arg2 = load<U32>(value2, 0) * 1540483477u;
        value3 = word1 ^ (((((arg2 >> 24) ^ arg2) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value2 = value2 + 8u;
        value4 = value4 - 8u;
        word1 = value4;
    } while (word1 > 3u);
done58:;
    switch ((value4 - 1u)) {
        case 0: goto done64;
        case 1: goto done65;
        case 2: goto done66;
        default: goto done63;
    }
done66:;
    value3 = (U32(load<U8>(value2, 2)) << 16) ^ value3;
done65:;
    value3 = (U32(load<U8>(value2, 1)) << 8) ^ value3;
done64:;
    value3 = (value3 ^ U32(load<U8>(value2, 0))) * 1540483477u;
done63:;
    arg2 = ((value3 >> 13) ^ value3) * 1540483477u;
    value17 = (U64(((arg2 >> 15) ^ arg2))) * 3432918353ull;
    value17 = (value17 >> (32ull & 63)) ^ value17;
    value19 = (value17 & 127ull) * 72340172838076673ull;
    value4 = U32(value17) >> 7;
    value11 = load<U32>(5582780u, 0);
    value9 = load<U32>(5582776u, 0);
    value3 = load<U32>(5582788u, 0);
    if (!value5) {
    repeat69:;
        value5 = value3 & value4;
        value18 = load<U64>((value9 + value5), 0u);
        value17 = value18 ^ value19;
        value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value17)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + value5) & value3;
                arg2 = value11 + (value4 * 12u);
                if (load<U64>(arg2, 0) < 4294967296ull) goto done67;
                value17 = (value17 - 1ull) & value17;
                wide1 = value17;
            } while (!U32(!wide1));
        }
        value2 = 0u;
        word1 = 0u;
        word2 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word2) goto done45;
        value15 = value15 + 8u;
        value4 = value15 + value5;
        goto repeat69;
    }
repeat72:;
    scratch6 = value3 & value4;
    value18 = load<U64>((value9 + scratch6), 0u);
    value17 = value18 ^ value19;
    value17 = ((value17 ^ 18446744073709551615ull) & (value17 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value17)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value17, 64))) >> 3) + scratch6) & value3;
            arg2 = value11 + (value4 * 12u);
            value20 = load<U64>(arg2, 0);
            if (value5 == (U32((value20 >> (32ull & 63))))) {
                if (!comparebytes(U32(value20), value7, value5)) goto done67;
            }
            value17 = (value17 - 1ull) & value17;
            wide1 = value17;
        } while (wide1 != 0ull);
    }
    value2 = 0u;
    word1 = 0u;
    word2 = ((value18 & ((value18 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word2) goto done45;
    value15 = value15 + 8u;
    value4 = value15 + scratch6;
    goto repeat72;
done67:;
    value2 = 0u;
    word1 = 0u;
    if (value3 == value4) goto done45;
    value2 = U32(load<U8>(arg2, 8));
done46:;
    word1 = 1u;
done45:;
    store<U8>(word0, 1, word1);
    store<U8>(arg1, 0, value2);
    clientmem::popframe(frame, 48);
}

// 原函式 2586
void buffers2586(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    U64 value11 = 0, value12 = 0, value13 = 0, wide0;
    value7 = U32(arg2);
    value6 = U32((arg2 >> (32ull & 63)));
    if (value6 < 4u) {
        value5 = value7;
        value2 = value6;
        value3 = value2;
        word0 = value3;
        goto done2;
    }
    value3 = value6 - 4u;
    if (value3 & 4u) {
        value4 = value6;
        value2 = value4;
        word0 = value2;
        word0 = value7;
        goto done4;
    }
    value4 = load<U32>(value7, 0) * 1540483477u;
    value2 = (((value4 >> 24) ^ value4) * 1540483477u) ^ (value6 * 1540483477u);
    value4 = value3;
    word0 = value7 + 4u;
done4:;
    value5 = word0;
    if (value3 < 4u) goto done2;
    value3 = value4;
    do {
        value4 = load<U32>(value5, 4) * 1540483477u;
        word0 = ((value4 >> 24) ^ value4) * 1540483477u;
        value4 = load<U32>(value5, 0) * 1540483477u;
        value2 = word0 ^ (((((value4 >> 24) ^ value4) * 1540483477u) ^ (value2 * 1540483477u)) * 1540483477u);
        value5 = value5 + 8u;
        value3 = value3 - 8u;
        word0 = value3;
    } while (word0 > 3u);
done2:;
    switch ((value3 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value2 = (U32(load<U8>(value5, 2)) << 16) ^ value2;
done9:;
    value2 = (U32(load<U8>(value5, 1)) << 8) ^ value2;
done8:;
    value2 = (value2 ^ U32(load<U8>(value5, 0))) * 1540483477u;
done7:;
    value4 = ((value2 >> 13) ^ value2) * 1540483477u;
    arg2 = (U64(((value4 >> 15) ^ value4))) * 3432918353ull;
    arg2 = (arg2 >> (32ull & 63)) ^ arg2;
    value12 = (arg2 & 127ull) * 72340172838076673ull;
    value3 = U32(arg2) >> 7;
    value5 = load<U32>(5328388u, 0);
    value10 = load<U32>(5328384u, 0);
    value8 = load<U32>(5328396u, 0);
    if (!value6) {
    repeat14:;
        value2 = value3 & value8;
        value11 = load<U64>((value10 + value2), 0u);
        arg2 = value11 ^ value12;
        arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg2)) {
            do {
                value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value2) & value8;
                value4 = value5 + (value3 * 12u);
                if (load<U64>(value4, 0) < 4294967296ull) goto done12;
                arg2 = (arg2 - 1ull) & arg2;
                wide0 = arg2;
            } while (!U32(!wide0));
        }
        word0 = ((value11 & ((value11 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done11;
        value9 = value9 + 8u;
        value3 = value9 + value2;
        goto repeat14;
    }
repeat17:;
    value2 = value3 & value8;
    value13 = load<U64>((value10 + value2), 0u);
    arg2 = value13 ^ value12;
    arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg2)) {
        do {
            value3 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value2) & value8;
            value4 = value5 + (value3 * 12u);
            value11 = load<U64>(value4, 0);
            if (value6 == (U32((value11 >> (32ull & 63))))) {
                if (!comparebytes(U32(value11), value7, value6)) goto done12;
            }
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (wide0 != 0ull);
    }
    word0 = ((value13 & ((value13 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done11;
    value9 = value9 + 8u;
    value3 = value9 + value2;
    goto repeat17;
done12:;
    store<U32>(arg1, 4, value4);
    store<U32>(arg1, 0, (value3 + value10));
    return;
done11:;
    store<U32>(arg1, 0, (value8 + value10));
}

// 原函式 2854
U32 buffers2854(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, frame = 0;
    U32 value14 = 0, value15 = 0, scratch16 = 0, scratch17 = 0, value18 = 0, word0;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    arg2 = arg3;
repeat2:;
    if (arg2 == arg4) {
        arg2 = arg4;
        goto done3;
    }
    if (!load<U32>(arg2, 0)) goto done3;
    arg2 = arg2 + 4u;
    goto repeat2;
done3:;
    store<U32>(arg8, 0, arg6);
    store<U32>(arg5, 0, arg3);
repeat5:;
    if (arg3 == arg4) goto done8;
    if (arg6 == arg7) goto done8;
    value14 = 1u;
    value8 = load<U32>(arg1, 8);
    scratch17 = clientmem::pushframe(16);
    value18 = recordwriters713((scratch17 + 8u), value8);
    value15 = U32(S32((arg2 - arg3)) >> (2 & 31));
    value8 = arg6;
    value10 = arg7 - value8;
    value12 = 0u;
    scratch16 = clientmem::pushframe(16);
    value9 = load<U32>(arg5, 0);
    if (!value9) goto done9;
    if (!value15) goto done9;
    value10 = value8 ? value10 : 0u;
    do {
        word1 = load<U32>(value9, 0);
        value11 = recordwriters1330(U32(U32(value10 < 4u) ? (scratch16 + 12u) : value8), word1);
        if (value11 == 4294967295u) {
            value12 = 4294967295u;
            goto done9;
        }
        if (value8) {
            if (value10 <= 3u) {
                if (value10 < value11) goto done9;
                word0 = copymemory(value8, (scratch16 + 12u), value11);
            }
            value10 = value10 - value11;
            word0 = value8 + value11;
            goto done12;
        }
        word0 = 0u;
    done12:;
        value8 = word0;
        if (!load<U32>(value9, 0)) {
            value9 = 0u;
            goto done9;
        }
        value12 = value11 + value12;
        value9 = value9 + 4u;
        --value15;
    } while (value15);
done9:;
    if (value8) {
        store<U32>(arg5, 0, value9);
    }
    clientmem::popframe(scratch16, 16);
    value8 = value12;
    value9 = load<U32>(value18, 0);
    if (value9) {
        word0 = load<U32>(6568924u, 0);
        if (value9) {
            store<U32>(6568924u, 0, U32(U32(value9 == 4294967295u) ? 6579704u : value9));
        }
    }
    clientmem::popframe(scratch17, 16);
    switch ((value8 + 1u)) {
        case 0: goto done22;
        case 1: goto done7;
        default: goto done21;
    }
done22:;
    store<U32>(arg8, 0, arg6);
repeat23:;
    if (arg3 == load<U32>(arg5, 0)) goto done24;
    word1 = load<U32>(arg3, 0);
    word2 = load<U32>(arg1, 8);
    arg2 = recordwriters1313(arg6, word1, word2);
    word0 = arg2;
    if (word0 == 4294967295u) goto done24;
    arg6 = load<U32>(arg8, 0) + arg2;
    store<U32>(arg8, 0, arg6);
    arg3 = arg3 + 4u;
    goto repeat23;
done24:;
    store<U32>(arg5, 0, arg3);
    goto done20;
done21:;
    arg6 = load<U32>(arg8, 0) + value8;
    store<U32>(arg8, 0, arg6);
    if (!(arg6 == arg7)) {
        if (arg2 == arg4) {
            arg3 = load<U32>(arg5, 0);
            arg2 = arg4;
            goto repeat5;
        }
        word2 = load<U32>(arg1, 8);
        arg2 = recordwriters1313((frame + 12u), 0u, word2);
        word0 = arg2;
        if (!(word0 != 4294967295u)) {
        done20:;
            value14 = 2u;
            goto done7;
        }
        arg3 = frame + 12u;
        if ((arg7 - load<U32>(arg8, 0)) < arg2) goto done7;
    repeat26:;
        if (arg2) {
            arg6 = U32(load<U8>(arg3, 0));
            value8 = load<U32>(arg8, 0);
            store<U32>(arg8, 0, (value8 + 1u));
            store<U8>(value8, 0, arg6);
            --arg2;
            ++arg3;
            goto repeat26;
        }
        arg3 = load<U32>(arg5, 0) + 4u;
        store<U32>(arg5, 0, arg3);
        arg2 = arg3;
    repeat28:;
        if (arg2 == arg4) {
            arg2 = arg4;
            goto done6;
        }
        if (!load<U32>(arg2, 0)) goto done6;
        arg2 = arg2 + 4u;
        goto repeat28;
    }
    arg3 = load<U32>(arg5, 0);
done8:;
    value14 = U32(arg3 != arg4);
done7:;
    clientmem::popframe(frame, 16);
    return value14;
done6:;
    arg6 = load<U32>(arg8, 0);
    goto repeat5;
    __builtin_unreachable();
}

// 原函式 3004
U32 buffers3004(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    word0 = arg2;
    arg2 = load<U32>(arg1, 84);
    value3 = arg3 + 256u;
    value4 = recordreaders492(arg2, 0u, value3);
    value3 = value4 ? (value4 - arg2) : value3;
    arg3 = U32(arg3 > value3) ? value3 : arg3;
    word0 = copymemory(word0, arg2, arg3);
    value3 = arg2 + value3;
    store<U32>(arg1, 84, value3);
    store<U32>(arg1, 8, value3);
    store<U32>(arg1, 4, (arg2 + arg3));
    return arg3;
}

// 原函式 3005
U32 buffers3005(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    value3 = load<U32>(arg1, 84);
    value5 = load<U32>(value3, 0);
    value4 = load<U32>(value3, 4);
    word1 = load<U32>(arg1, 20);
    value7 = load<U32>(arg1, 28);
    value6 = word1 - value7;
    value6 = U32(value4 < value6) ? value4 : value6;
    if (value6) {
        word0 = copymemory(value5, value7, value6);
        value5 = load<U32>(value3, 0) + value6;
        store<U32>(value3, 0, value5);
        value4 = load<U32>(value3, 4) - value6;
        store<U32>(value3, 4, value4);
    }
    value4 = U32(arg3 > value4) ? value4 : arg3;
    if (value4) {
        word0 = copymemory(value5, arg2, value4);
        value5 = load<U32>(value3, 0) + value4;
        store<U32>(value3, 0, value5);
        store<U32>(value3, 4, (load<U32>(value3, 4) - value4));
    }
    store<U8>(value5, 0, 0u);
    arg2 = load<U32>(arg1, 44);
    store<U32>(arg1, 28, arg2);
    store<U32>(arg1, 20, arg2);
    return arg3;
}

// 原函式 3120
void buffers3120(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U64 value6 = 0;
    frame = clientmem::pushframe(32);
    value3 = load<U32>(arg1, 0);
    value4 = load<U32>(value3, 32);
    word0 = load<U32>(value3, 24);
    value6 = load<U64>(word0, 0);
    arg1 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 != 2u) {
        word0 = load<U32>(value4, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 20, arg1);
        store<U32>(frame, 16, value5);
        store<U64>(frame, 24, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377396u, (frame + 16u));
        goto done2;
    }
    if (!(!comparebytes(arg1, 399539u, 2u))) {
        word0 = load<U32>(value4, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 4, arg1);
        store<U32>(frame, 0, 2u);
        store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377396u, frame);
        goto done2;
    }
    word1 = load<U32>(value3, 28);
    store<U64>(arg2, 16, load<U64>(word1, 0));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3129
void buffers3129(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    value3 = load<U32>(arg1, 0);
    value4 = load<U32>(value3, 16);
    word0 = load<U32>(value3, 12);
    value6 = load<U64>(word0, 0);
    arg1 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 != 3u) {
        word0 = load<U32>(value4, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(value2, 36, arg1);
        store<U32>(value2, 32, value5);
        store<U64>(value2, 40, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377445u, (value2 + 32u));
        goto done2;
    }
    if (!(!comparebytes(arg1, 385760u, 3u))) {
        word0 = load<U32>(value4, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(value2, 20, arg1);
        store<U32>(value2, 16, 3u);
        store<U64>(value2, 24, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377445u, (value2 + 16u));
        goto done2;
    }
    value3 = load<U32>(value3, 20);
    arg1 = load<U32>(value3, 0);
    value3 = load<U32>(value3, 4);
    switch ((value3 - 4u)) {
        case 0: goto done7;
        case 1: goto done6;
        case 2: goto done6;
        case 3: goto done8;
        default: goto done6;
    }
done8:;
    store<U16>(value2, 60, U32(load<U16>(arg1, 5)));
    store<U32>(value2, 56, load<U32>(arg1, 1));
    store<U8>(value2, 62, 0u);
    arg1 = values1187((value2 + 56u));
    value3 = arg1 >> 8;
    value4 = arg1 >> 16;
    goto done5;
done7:;
    store<U8>(value2, 58, U32(load<U8>(arg1, 3)));
    store<U16>(value2, 56, U32(load<U16>(arg1, 1)));
    store<U8>(value2, 59, 0u);
    value3 = values1187((value2 + 56u));
    arg1 = value3 >> 8;
    value4 = (arg1 << 4) | (arg1 & 15u);
    arg1 = (value3 & 15u) * 17u;
    value3 = ((value3 & 240u) >> 4) * 17u;
    goto done5;
done6:;
    store<U32>(value2, 4, arg1);
    store<U32>(value2, 0, value3);
    recordwriters381(376762u, value2);
    value4 = 0u;
    value3 = 0u;
    arg1 = 0u;
done5:;
    store<U8>(arg2, 4, value4);
    store<U8>(arg2, 6, arg1);
    store<U8>(arg2, 5, value3);
done2:;
    clientmem::popframe(value2, 64);
}

// 原函式 3140
void buffers3140(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U64 value6 = 0;
    F64 value7 = 0;
    frame = clientmem::pushframe(96);
    value4 = load<U32>(arg1, 0);
    value3 = load<U32>(value4, 8);
    word0 = load<U32>(value4, 0);
    value6 = load<U64>(word0, 0);
    arg1 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 != 3u) {
        word0 = load<U32>(value3, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 20, arg1);
        store<U32>(frame, 16, value5);
        store<U64>(frame, 24, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377349u, (frame + 16u));
        goto done2;
    }
    if (!(!comparebytes(arg1, 385760u, 3u))) {
        word0 = load<U32>(value3, 4);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 4, arg1);
        store<U32>(frame, 0, 3u);
        store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
        recordwriters381(377349u, frame);
        goto done2;
    }
    value3 = frame + 32u;
    arg1 = load<U32>(value4, 4);
    word1 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 4);
    arg1 = U32(arg1 < 63u) ? arg1 : 63u;
    word0 = copymemory(value3, word1, arg1);
    store<U8>((arg1 + value3), 0u, 0u);
    value7 = values460(value3);
    store<F32>(arg2, 0, (load<F32>(arg2, 0) * F32(value7)));
done2:;
    clientmem::popframe(frame, 96);
}

// 原函式 3235
void buffers3235(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1;
    word0 = load<U32>(input, 24);
    word1 = load<U32>(input, 44);
    value3 = word0 * U32(load<U8>(word1, 9));
    value4 = load<U32>(input, 32);
    value5 = load<U32>(input, 12);
    value2 = load<U32>(input, 28);
    value1 = load<U32>(input, 0);
    word0 = value1;
    input = load<U32>(input, 20);
    if (word0 < input) {
        if (input < (value1 + (value2 * value5))) goto done4;
        goto done3;
    }
    if (value1 >= (input + (value2 * value4))) goto done3;
done4:;
    if (input < value1) {
        if (!value2) goto done2;
        value7 = value2 - 1u;
        value8 = value2 & 3u;
        if (value8) {
            do {
                input = buffers447(input, value1, value3) + value4;
                value1 = value1 + value5;
                --value2;
                ++value6;
                word0 = value6;
            } while (word0 != value8);
        }
        if (value7 < 3u) goto done2;
        do {
            word0 = buffers447(input, value1, value3) + value4;
            input = value1 + value5;
            word0 = buffers447(word0, input, value3) + value4;
            input = input + value5;
            word0 = buffers447(word0, input, value3) + value4;
            value1 = input + value5;
            input = buffers447(word0, value1, value3) + value4;
            value1 = value1 + value5;
            value2 = value2 - 4u;
        } while (value2);
        goto done2;
    }
    if (!value2) goto done2;
    value6 = 0u - value4;
    value7 = 0u - value5;
    value9 = value2 - 1u;
    value1 = value1 + (value5 * value9);
    input = input + (value4 * value9);
    value4 = value2 & 3u;
    if (value4) {
        do {
            input = buffers447(input, value1, value3) + value6;
            value1 = value1 + value7;
            --value2;
            ++value8;
            word0 = value8;
        } while (word0 != value4);
    }
    if (value9 < 3u) goto done2;
    do {
        word0 = buffers447(input, value1, value3) + value6;
        input = value1 + value7;
        word0 = buffers447(word0, input, value3) + value6;
        input = input + value7;
        word0 = buffers447(word0, input, value3) + value6;
        value1 = input + value7;
        input = buffers447(word0, value1, value3) + value6;
        value1 = value1 + value7;
        value2 = value2 - 4u;
    } while (value2);
    goto done2;
done3:;
    if (!value2) goto done2;
    value7 = value2 - 1u;
    value8 = value2 & 3u;
    if (value8) {
        do {
            input = copymemory(input, value1, value3) + value4;
            value1 = value1 + value5;
            --value2;
            ++value6;
            word0 = value6;
        } while (word0 != value8);
    }
    if (value7 < 3u) goto done2;
    do {
        word0 = copymemory(input, value1, value3) + value4;
        input = value1 + value5;
        word0 = copymemory(word0, input, value3) + value4;
        input = input + value5;
        word0 = copymemory(word0, input, value3) + value4;
        value1 = input + value5;
        input = copymemory(word0, value1, value3) + value4;
        value1 = value1 + value5;
        value2 = value2 - 4u;
    } while (value2);
done2:;
}

// 原函式 3248
U32 buffers3248(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, word0, word1, word2;
    value8 = load<U32>(arg3, 4);
    value12 = load<U32>(arg1, 8);
    if (U32(load<U8>(arg3, 0)) & 2u) {
        word0 = arg3;
        value4 = load<U32>(arg3, 28);
        if (value4) {
            word1 = value4;
            goto done3;
        }
        indirect814(arg3);
        store<U32>(arg3, 0, (load<U32>(arg3, 0) | 2u));
        word1 = load<U32>(arg3, 28);
    done3:;
        store<U32>(word0, 28, (word1 + 1u));
    }
    value5 = U32(load<U8>(value8, 9));
    value7 = load<U32>(arg4, 0);
    value10 = load<U32>(arg4, 4);
    value13 = load<U32>(arg3, 16);
    value11 = load<U32>(arg3, 20);
    word0 = load<U32>(arg1, 52);
    arg4 = load<U32>(word0, 12) + 28u;
    value9 = load<U32>(arg2, 4);
    word0 = value9;
    if (!word0) goto done5;
    if (value5 == 2u) {
        do {
            value4 = 0u;
            do {
                value6 = arg4 + 2u;
                value4 = value4 + U32(load<U8>(arg4, 0));
                arg4 = load<U8>(arg4, 1);
                if (arg4) {
                    value4 = arg4 + value4;
                    arg4 = value6 + (arg4 << 1);
                    goto done9;
                }
                arg4 = value6;
                if (!value4) goto done4;
            done9:;
            } while (S32(value4) < S32(value12));
            value4 = arg4 + (arg4 & 2u);
            value6 = 0u;
            do {
                value14 = U32(load<U16>(value4, 0));
                value15 = load<U16>(value4, 2);
                arg4 = ((value15 << 2) + value4) + 4u;
                value4 = arg4;
                word0 = value4;
                value6 = value15 + (value6 + value14);
                word0 = value6;
            } while (S32(word0) < S32(value12));
            --value9;
        } while (value9);
        goto done5;
    }
    value9 = value9 << 1;
    do {
        value4 = 0u;
        do {
            value6 = arg4 + 4u;
            value4 = value4 + U32(load<U16>(arg4, 0));
            arg4 = load<U16>(arg4, 2);
            if (arg4) {
                value4 = arg4 + value4;
                arg4 = value6 + (arg4 << 2);
                goto done14;
            }
            arg4 = value6;
            if (!value4) goto done4;
        done14:;
        } while (S32(value4) < S32(value12));
        --value9;
    } while (value9);
done5:;
    value7 = (value11 + (value10 * value13)) + (value5 * value7);
    value6 = load<U32>(arg2, 0);
    word0 = value6;
    if (!word0) {
        word0 = load<U32>(arg2, 8);
        if (word0 == load<U32>(arg1, 8)) goto done16;
    }
    arg1 = load<U32>(arg3, 4);
    switch ((U32(load<U8>(arg1, 9)) - 2u)) {
        case 0: goto done19;
        case 1: goto done4;
        case 2: goto done18;
        default: goto done4;
    }
done19:;
    if (load<U32>(arg1, 16) == 2016u) goto done21;
    if (load<U32>(arg1, 12) == 2016u) goto done21;
    if (!(load<U32>(arg1, 20) != 2016u)) {
    done21:;
        value7 = value7 - (value6 << 1);
        value8 = load<U32>(arg2, 8) + value6;
        value9 = load<U32>(arg2, 12);
        do {
            value4 = 0u;
            do {
                arg1 = arg4 + 2u;
                value4 = value4 + U32(load<U8>(arg4, 0));
                arg2 = load<U8>(arg4, 1);
                if (arg2) {
                    arg4 = value6 - value4;
                    word1 = arg4;
                    arg4 = S32(arg4) > 0;
                    value5 = arg2 - (arg4 ? word1 : 0u);
                    arg4 = arg4 ? value6 : value4;
                    value10 = value8 - arg4;
                    value5 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                    word0 = value5;
                    if (S32(word0) > 0) {
                        word0 = copymemory((value7 + (arg4 << 1)), (arg1 + ((arg4 - value4) << 1)), (value5 << 1));
                    }
                    value4 = arg2 + value4;
                    arg4 = arg1 + (arg2 << 1);
                    goto done24;
                }
                arg4 = arg1;
                if (!value4) goto done4;
            done24:;
            } while (S32(value4) < S32(value12));
            arg4 = arg4 + (arg4 & 2u);
            arg1 = 0u;
            do {
                arg2 = arg4 + 4u;
                arg1 = arg1 + U32(load<U16>(arg4, 0));
                value4 = load<U16>(arg4, 2);
                if (value4) {
                    arg4 = value6 - arg1;
                    word1 = arg4;
                    arg4 = S32(arg4) > 0;
                    value5 = value4 - (arg4 ? word1 : 0u);
                    arg4 = arg4 ? value6 : arg1;
                    value10 = value8 - arg4;
                    value5 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                    word0 = value5;
                    if (S32(word0) > 0) {
                        value10 = value7 + (arg4 << 1);
                        value13 = arg2 + ((arg4 - arg1) << 2);
                        arg4 = 0u;
                        do {
                            value11 = value10 + (arg4 << 1);
                            word0 = value11;
                            value14 = load<U32>((value13 + (arg4 << 2)), 0u);
                            value11 = load<U16>(value11, 0);
                            value11 = ((value11 << 16) | value11) & 132184095u;
                            value11 = (((((value14 & 132184095u) - value11) * ((value14 >> 5) & 31u)) >> 5) + value11) & 132184095u;
                            store<U16>(word0, 0, ((value11 >> 16) | value11));
                            ++arg4;
                            word0 = arg4;
                        } while (word0 != value5);
                    }
                    arg1 = arg1 + value4;
                    word0 = arg2 + (value4 << 2);
                    goto done28;
                }
                word0 = arg2;
            done28:;
                arg4 = word0;
            } while (S32(arg1) < S32(value12));
            value7 = value7 + load<U32>(arg3, 16);
            --value9;
        } while (value9);
        goto done4;
    }
    value7 = value7 - (value6 << 1);
    value8 = load<U32>(arg2, 8) + value6;
    value9 = load<U32>(arg2, 12);
    do {
        value4 = 0u;
        do {
            arg1 = arg4 + 2u;
            value4 = value4 + U32(load<U8>(arg4, 0));
            arg2 = load<U8>(arg4, 1);
            if (arg2) {
                arg4 = value6 - value4;
                word1 = arg4;
                arg4 = S32(arg4) > 0;
                value5 = arg2 - (arg4 ? word1 : 0u);
                arg4 = arg4 ? value6 : value4;
                value10 = value8 - arg4;
                value5 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                word0 = value5;
                if (S32(word0) > 0) {
                    word0 = copymemory((value7 + (arg4 << 1)), (arg1 + ((arg4 - value4) << 1)), (value5 << 1));
                }
                value4 = arg2 + value4;
                arg4 = arg1 + (arg2 << 1);
                goto done33;
            }
            arg4 = arg1;
            if (!value4) goto done4;
        done33:;
        } while (S32(value4) < S32(value12));
        arg4 = arg4 + (arg4 & 2u);
        arg1 = 0u;
        do {
            arg2 = arg4 + 4u;
            arg1 = arg1 + U32(load<U16>(arg4, 0));
            value4 = load<U16>(arg4, 2);
            if (value4) {
                arg4 = value6 - arg1;
                word1 = arg4;
                arg4 = S32(arg4) > 0;
                value5 = value4 - (arg4 ? word1 : 0u);
                arg4 = arg4 ? value6 : arg1;
                value10 = value8 - arg4;
                value5 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                word0 = value5;
                if (S32(word0) > 0) {
                    value10 = value7 + (arg4 << 1);
                    value13 = arg2 + ((arg4 - arg1) << 2);
                    arg4 = 0u;
                    do {
                        value11 = value10 + (arg4 << 1);
                        word0 = value11;
                        value14 = load<U32>((value13 + (arg4 << 2)), 0u);
                        value11 = load<U16>(value11, 0);
                        value11 = ((value11 << 16) | value11) & 65043487u;
                        value11 = (((((value14 & 65043487u) - value11) * ((value14 >> 5) & 31u)) >> 5) + value11) & 65043487u;
                        store<U16>(word0, 0, ((value11 >> 16) | value11));
                        ++arg4;
                        word0 = arg4;
                    } while (word0 != value5);
                }
                arg1 = arg1 + value4;
                word0 = arg2 + (value4 << 2);
                goto done37;
            }
            word0 = arg2;
        done37:;
            arg4 = word0;
        } while (S32(arg1) < S32(value12));
        value7 = value7 + load<U32>(arg3, 16);
        --value9;
    } while (value9);
    goto done4;
done18:;
    value7 = value7 - (value6 << 2);
    value9 = load<U32>(arg2, 8) + value6;
    value8 = load<U32>(arg2, 12);
    do {
        value4 = 0u;
        do {
            arg1 = arg4 + 4u;
            value4 = value4 + U32(load<U16>(arg4, 0));
            arg2 = load<U16>(arg4, 2);
            if (arg2) {
                arg4 = value6 - value4;
                word1 = arg4;
                arg4 = S32(arg4) > 0;
                value5 = arg2 - (arg4 ? word1 : 0u);
                arg4 = arg4 ? value6 : value4;
                value10 = value9 - arg4;
                value5 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                word0 = value5;
                if (S32(word0) > 0) {
                    word0 = copymemory((value7 + (arg4 << 2)), (arg1 + ((arg4 - value4) << 2)), (value5 << 2));
                }
                value4 = arg2 + value4;
                arg4 = arg1 + (arg2 << 2);
                goto done42;
            }
            arg4 = arg1;
            if (!value4) goto done4;
        done42:;
        } while (S32(value4) < S32(value12));
        arg2 = 0u;
        do {
            arg1 = arg4 + 4u;
            arg2 = arg2 + U32(load<U16>(arg4, 0));
            value4 = load<U16>(arg4, 2);
            if (value4) {
                arg4 = value6 - arg2;
                word1 = arg4;
                arg4 = S32(arg4) > 0;
                value5 = value4 - (arg4 ? word1 : 0u);
                arg4 = arg4 ? value6 : arg2;
                value10 = value9 - arg4;
                value10 = U32(S32(value5) < S32(value10)) ? value5 : value10;
                word0 = value10;
                if (S32(word0) > 0) {
                    value13 = value7 + (arg4 << 2);
                    value11 = arg1 + ((arg4 - arg2) << 2);
                    arg4 = 0u;
                    do {
                        value5 = arg4 << 2;
                        value14 = value13 + value5;
                        word0 = value14;
                        value5 = load<U32>((value5 + value11), 0u);
                        value14 = load<U32>(value14, 0);
                        value15 = value14 & 16711935u;
                        value16 = value5 >> 24;
                        word1 = (((((value5 & 16711935u) - value15) * value16) >> 8) + value15) & 16711935u;
                        word2 = value5 & 65280u;
                        value5 = value14 & 65280u;
                        store<U32>(word0, 0, ((word1 | (((((word2 - value5) * value16) >> 8) + value5) & 65280u)) | 4278190080u));
                        ++arg4;
                        word0 = arg4;
                    } while (word0 != value10);
                }
                arg2 = arg2 + value4;
                word0 = arg1 + (value4 << 2);
                goto done46;
            }
            word0 = arg1;
        done46:;
            arg4 = word0;
        } while (S32(arg2) < S32(value12));
        value7 = value7 + load<U32>(arg3, 16);
        --value8;
    } while (value8);
    goto done4;
done16:;
    switch ((value5 - 2u)) {
        case 0: goto done50;
        case 1: goto done4;
        case 2: goto done49;
        default: goto done4;
    }
done50:;
    if (load<U32>(value8, 16) == 2016u) goto done52;
    if (load<U32>(value8, 12) == 2016u) goto done52;
    if (!(load<U32>(value8, 20) != 2016u)) {
    done52:;
        value9 = load<U32>(arg2, 12);
        do {
            value4 = 0u;
            do {
                arg1 = arg4 + 2u;
                value4 = value4 + U32(load<U8>(arg4, 0));
                arg2 = load<U8>(arg4, 1);
                if (arg2) {
                    arg4 = arg2 << 1;
                    word0 = copymemory((value7 + (value4 << 1)), arg1, arg4);
                    value4 = arg2 + value4;
                    arg4 = arg1 + arg4;
                    goto done55;
                }
                arg4 = arg1;
                if (!value4) goto done4;
            done55:;
            } while (S32(value4) < S32(value12));
            arg4 = arg4 + (arg4 & 2u);
            arg1 = 0u;
            do {
                value4 = arg4 + 4u;
                arg1 = arg1 + U32(load<U16>(arg4, 0));
                arg2 = load<U16>(arg4, 2);
                if (arg2) {
                    arg4 = value7 + (arg1 << 1);
                    value6 = 0u;
                    do {
                        value8 = load<U32>(value4, 0);
                        value5 = load<U16>(arg4, 0);
                        value5 = ((value5 << 16) | value5) & 132184095u;
                        value8 = (((((value8 & 132184095u) - value5) * ((value8 >> 5) & 31u)) >> 5) + value5) & 132184095u;
                        store<U16>(arg4, 0, ((value8 >> 16) | value8));
                        arg4 = arg4 + 2u;
                        value4 = value4 + 4u;
                        ++value6;
                        word0 = value6;
                    } while (word0 != arg2);
                    arg1 = arg1 + arg2;
                }
                arg4 = value4;
            } while (S32(arg1) < S32(value12));
            value7 = value7 + load<U32>(arg3, 16);
            --value9;
        } while (value9);
        goto done4;
    }
    value9 = load<U32>(arg2, 12);
    do {
        value4 = 0u;
        do {
            arg1 = arg4 + 2u;
            value4 = value4 + U32(load<U8>(arg4, 0));
            arg2 = load<U8>(arg4, 1);
            if (arg2) {
                arg4 = arg2 << 1;
                word0 = copymemory((value7 + (value4 << 1)), arg1, arg4);
                value4 = arg2 + value4;
                arg4 = arg1 + arg4;
                goto done62;
            }
            arg4 = arg1;
            if (!value4) goto done4;
        done62:;
        } while (S32(value4) < S32(value12));
        arg4 = arg4 + (arg4 & 2u);
        arg1 = 0u;
        do {
            value4 = arg4 + 4u;
            arg1 = arg1 + U32(load<U16>(arg4, 0));
            arg2 = load<U16>(arg4, 2);
            if (arg2) {
                arg4 = value7 + (arg1 << 1);
                value6 = 0u;
                do {
                    value8 = load<U32>(value4, 0);
                    value5 = load<U16>(arg4, 0);
                    value5 = ((value5 << 16) | value5) & 65043487u;
                    value8 = (((((value8 & 65043487u) - value5) * ((value8 >> 5) & 31u)) >> 5) + value5) & 65043487u;
                    store<U16>(arg4, 0, ((value8 >> 16) | value8));
                    arg4 = arg4 + 2u;
                    value4 = value4 + 4u;
                    ++value6;
                    word0 = value6;
                } while (word0 != arg2);
                arg1 = arg1 + arg2;
            }
            arg4 = value4;
        } while (S32(arg1) < S32(value12));
        value7 = value7 + load<U32>(arg3, 16);
        --value9;
    } while (value9);
    goto done4;
done49:;
    value6 = load<U32>(arg2, 12);
    do {
        value4 = 0u;
        do {
            arg1 = arg4 + 4u;
            value4 = value4 + U32(load<U16>(arg4, 0));
            arg2 = load<U16>(arg4, 2);
            if (arg2) {
                arg4 = arg2 << 2;
                word0 = copymemory((value7 + (value4 << 2)), arg1, arg4);
                value4 = arg2 + value4;
                arg4 = arg1 + arg4;
                goto done69;
            }
            arg4 = arg1;
            if (!value4) goto done4;
        done69:;
        } while (S32(value4) < S32(value12));
        arg2 = 0u;
        do {
            value4 = arg4 + 4u;
            arg2 = arg2 + U32(load<U16>(arg4, 0));
            arg1 = load<U16>(arg4, 2);
            if (arg1) {
                arg4 = value7 + (arg2 << 2);
                value9 = 0u;
                do {
                    value8 = load<U32>(value4, 0);
                    value5 = load<U32>(arg4, 0);
                    value10 = value5 & 65280u;
                    value13 = value8 >> 24;
                    word1 = (((((value8 & 65280u) - value10) * value13) >> 8) + value10) & 65280u;
                    word2 = value8 & 16711935u;
                    value8 = value5 & 16711935u;
                    store<U32>(arg4, 0, ((word1 | (((((word2 - value8) * value13) >> 8) + value8) & 16711935u)) | 4278190080u));
                    arg4 = arg4 + 4u;
                    value4 = value4 + 4u;
                    ++value9;
                    word0 = value9;
                } while (word0 != arg1);
                arg2 = arg1 + arg2;
            }
            arg4 = value4;
        } while (S32(arg2) < S32(value12));
        value7 = value7 + load<U32>(arg3, 16);
        --value6;
    } while (value6);
done4:;
    arg2 = load<U32>(arg3, 0);
    word0 = arg2;
    if (!(word0 & 2u)) goto done74;
    arg1 = load<U32>(arg3, 28);
    word0 = arg1;
    if (!word0) goto done74;
    store<U32>(arg3, 28, (arg1 - 1u));
    if (S32(arg1) > 1) goto done74;
    store<U32>(arg3, 0, (arg2 & 4294967293u));
    word0 = indirect866(arg3);
done74:;
    return 0u;
}

// 原函式 3269
U32 buffers3269(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = U32(load<U16>(arg1, 12)) * 1000u;
    word1 = load<U32>(arg1, 4);
    strings931(sdiv<S32>(word0, word1));
    word1 = load<U8>(arg1, 11);
    word0 = fillmemory(arg2, word1, arg3);
    return arg3;
}

// 原函式 3297
void buffers3297(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(288);
    word0 = fillmemory((frame | 4u), 0u, 136u);
    store<U32>(frame, 132, 268435456u);
    store<U32>(frame, 0, 1374u);
    buffers773(input, frame, (frame + 144u));
    clientmem::popframe(frame, 288);
    switch ((input - 2u)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done2;
        case 6: goto done2;
        case 7: goto done2;
        case 8: goto done2;
        case 9: goto done2;
        case 10: goto done2;
        case 11: goto done2;
        case 12: goto done2;
        case 13: goto done3;
        default: goto done2;
    }
done3:;
    store<U8>(6567904u, 0, 1u);
done2:;
}

// 原函式 3388
void buffers3388(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0;
    if (arg2 == arg3) goto done2;
    if (S32(arg4) <= 0) goto done2;
    word0 = copymemory(arg2, arg3, (arg4 << 3));
done2:;
}

// 原函式 3538
void buffers3538(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0;
    U32 value4 = 0, word0;
    arg3 = clientmem::pushframe(32);
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 92);
    value3 = load<U64>(word0, 0);
    arg2 = U32(value3);
    value4 = U32((value3 >> (32ull & 63)));
    if (value4 == 4u) {
        if (comparebytes(arg2, 375261u, 4u)) goto done2;
        store<U8>(arg1, 48, 1u);
        store<U8>(arg1, 44, 1u);
        clientmem::popframe(arg3, 32);
        return;
    }
    store<U32>(arg3, 20, arg2);
    store<U32>(arg3, 16, value4);
    browserhooks436(377046u, (arg3 + 16u));
    __builtin_trap();
done2:;
    store<U32>(arg3, 4, arg2);
    store<U32>(arg3, 0, 4u);
    browserhooks436(377046u, arg3);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3549
void buffers3549(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0;
    U32 value4 = 0, word0;
    arg3 = clientmem::pushframe(32);
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 96);
    value3 = load<U64>(word0, 0);
    arg2 = U32(value3);
    value4 = U32((value3 >> (32ull & 63)));
    if (value4 == 3u) {
        if (comparebytes(arg2, 391838u, 3u)) goto done2;
        store<U8>(arg1, 48, 1u);
        store<U8>(arg1, 44, 12u);
        clientmem::popframe(arg3, 32);
        return;
    }
    store<U32>(arg3, 20, arg2);
    store<U32>(arg3, 16, value4);
    browserhooks436(377046u, (arg3 + 16u));
    __builtin_trap();
done2:;
    store<U32>(arg3, 4, arg2);
    store<U32>(arg3, 0, 3u);
    browserhooks436(377046u, arg3);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3606
U32 buffers3606(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2, word3;
    input = load<U32>((input - 25347u), 0u);
    word0 = input;
    if (!load<U32>(word0, 1028)) goto done2;
    word0 = load<U32>((input + 1036u), 0u);
    input = load<U32>(word0, 0);
    word0 = input;
    if (!word0) goto done2;
    clientstate::ensurediscovery();
    value6 = clientstate::discoveryactive::get();
    word0 = value6;
    if (!word0) goto done5;
    word0 = load<U32>(5650740u, 0);
    value5 = load<U8>(5650747u, 0);
    value3 = S32((value5 << 24)) >> (24 & 31);
    value4 = U32(S32(value3) < 0) ? word0 : value5;
    word0 = value4;
    word1 = load<U32>((input + 3560u), 0u);
    value1 = load<U8>(input, 3567);
    word2 = value1;
    value1 = S32((value1 << 24)) >> (24 & 31);
    word3 = value1;
    if (word0 != U32(U32(S32(word3) < 0) ? word1 : word2)) goto done5;
    word0 = load<U32>(input, 3556);
    value1 = U32(U32(S32(value1) < 0) ? word0 : (input + 3556u));
    input = 5650736u;
    value2 = S32(value3) < 0;
    word0 = value2;
    if (!word0) {
        if (value3) goto done6;
        value2 = 1u;
        goto done5;
    }
    if (!value4) {
        value2 = 1u;
        goto done5;
    }
    word0 = load<U32>(5650736u, 0);
    value2 = U32(!(comparebytes((value2 ? word0 : 5650736u), value1, value4)));
    goto done5;
done6:;
    do {
        value3 = load<U8>(input, 0);
        value4 = load<U8>(value1, 0);
        value2 = U32(value3 == value4);
        if (value3 != value4) goto done5;
        ++value1;
        ++input;
        --value5;
    } while (value5);
done5:;
    value1 = U32(U32(value6 != 0u) & value2);
done2:;
    return value1;
}

// 原函式 3660
void buffers3660(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0;
    U32 value4 = 0, word0;
    arg3 = clientmem::pushframe(32);
    word0 = load<U32>(arg2, 0);
    word0 = load<U32>(word0, 24);
    value3 = load<U64>(word0, 0);
    arg2 = U32(value3);
    value4 = U32((value3 >> (32ull & 63)));
    if (value4 == 3u) {
        if (comparebytes(arg2, 391838u, 3u)) goto done2;
        store<U8>(arg1, 48, 1u);
        store<U8>(arg1, 44, 1u);
        clientmem::popframe(arg3, 32);
        return;
    }
    store<U32>(arg3, 20, arg2);
    store<U32>(arg3, 16, value4);
    browserhooks436(377009u, (arg3 + 16u));
    __builtin_trap();
done2:;
    store<U32>(arg3, 4, arg2);
    store<U32>(arg3, 0, 3u);
    browserhooks436(377009u, arg3);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3691
void buffers3691(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 72);
    word0 = load<U32>(value4, 8);
    value5 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(value5, 920))) goto branch3;
    word0 = load<U32>(arg2, 76);
    value7 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 80);
    value8 = load<U64>(word1, 0);
    store<U64>(frame, 16, value8);
    store<U64>(frame, 24, value8);
    if ((buffers875(value4, value5, value7, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 76);
    value7 = load<U64>(word0, 0);
    value4 = U32(value7);
    value6 = U32((value7 >> (32ull & 63)));
    switch ((value6 - 2u)) {
        case 0: goto done5;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done6;
        default: goto done2;
    }
done6:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 80);
    word1 = load<U32>(word1, 0);
    store<F32>(value5, 56, F32(values460(word1)));
    goto done4;
done5:;
    if (!comparebytes(value4, 422383u, 2u)) {
        word1 = load<U32>(arg2, 80);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 4, F32(values460(word1)));
        goto done4;
    }
    if (!comparebytes(value4, 422380u, 2u)) {
        word1 = load<U32>(arg2, 80);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 8, F32(values460(word1)));
        goto done4;
    }
    if (!comparebytes(value4, 421413u, 2u)) {
        word1 = load<U32>(arg2, 80);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 12, F32(values460(word1)));
        goto done4;
    }
    if (comparebytes(value4, 421410u, 2u)) goto done2;
    word1 = load<U32>(arg2, 80);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 16, F32(values460(word1)));
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 32);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 80);
    value7 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value6);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value7, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3696
void buffers3696(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 60);
    word0 = load<U32>(value4, 8);
    value5 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(value5, 920))) goto branch3;
    word0 = load<U32>(arg2, 64);
    value7 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 68);
    value8 = load<U64>(word1, 0);
    store<U64>(frame, 16, value8);
    store<U64>(frame, 24, value8);
    if ((buffers875(value4, value5, value7, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 64);
    value7 = load<U64>(word0, 0);
    value4 = U32(value7);
    value6 = U32((value7 >> (32ull & 63)));
    switch ((value6 - 2u)) {
        case 0: goto done5;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done6;
        default: goto done2;
    }
done6:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 68);
    word1 = load<U32>(word1, 0);
    store<F32>(value5, 56, F32(values460(word1)));
    goto done4;
done5:;
    if (!comparebytes(value4, 365007u, 2u)) {
        word1 = load<U32>(arg2, 68);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 4, F32(values460(word1)));
        goto done4;
    }
    if (!comparebytes(value4, 364488u, 2u)) {
        word1 = load<U32>(arg2, 68);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 8, F32(values460(word1)));
        goto done4;
    }
    if (!comparebytes(value4, 364954u, 2u)) {
        word1 = load<U32>(arg2, 68);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 12, F32(values460(word1)));
        goto done4;
    }
    if (comparebytes(value4, 363895u, 2u)) goto done2;
    word1 = load<U32>(arg2, 68);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 16, F32(values460(word1)));
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 32);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 68);
    value7 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value6);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value7, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3702
void buffers3702(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 48);
    word0 = load<U32>(value4, 8);
    value5 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(value5, 920))) goto branch3;
    word0 = load<U32>(arg2, 52);
    value7 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 56);
    value8 = load<U64>(word1, 0);
    store<U64>(frame, 16, value8);
    store<U64>(frame, 24, value8);
    if ((buffers875(value4, value5, value7, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 52);
    value7 = load<U64>(word0, 0);
    value4 = U32(value7);
    value6 = U32((value7 >> (32ull & 63)));
    switch ((value6 - 1u)) {
        case 0: goto done5;
        case 1: goto done6;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done2;
        case 6: goto done7;
        default: goto done2;
    }
done7:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 56);
    word1 = load<U32>(word1, 0);
    store<F32>(value5, 56, F32(values460(word1)));
    goto done4;
done6:;
    if (!comparebytes(value4, 365007u, 2u)) {
        word1 = load<U32>(arg2, 56);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 4, F32(values460(word1)));
        goto done4;
    }
    if (comparebytes(value4, 364488u, 2u)) goto done2;
    word1 = load<U32>(arg2, 56);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 8, F32(values460(word1)));
    goto done4;
done5:;
    if (comparebytes(value4, 380621u, 1u)) goto done2;
    word1 = load<U32>(arg2, 56);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 12, F32(values460(word1)));
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 32);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 56);
    value7 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value6);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value7, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3709
void buffers3709(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U64 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    arg2 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 36);
    word0 = load<U32>(value4, 8);
    value5 = word0 + (load<U32>(arg3, 0) * 924u);
    if (!(!load<U8>(value5, 920))) goto branch3;
    word0 = load<U32>(arg2, 40);
    value7 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 44);
    value8 = load<U64>(word1, 0);
    store<U64>(frame, 16, value8);
    store<U64>(frame, 24, value8);
    if ((buffers875(value4, value5, value7, (frame + 16u)))) goto done4;
    word0 = load<U32>(arg2, 40);
    value7 = load<U64>(word0, 0);
    value4 = U32(value7);
    value6 = U32((value7 >> (32ull & 63)));
    switch ((value6 - 1u)) {
        case 0: goto done7;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done6;
        case 5: goto done5;
        case 6: goto done8;
        default: goto done2;
    }
done8:;
    if (comparebytes(value4, 363617u, 7u)) goto done2;
    word1 = load<U32>(arg2, 44);
    word1 = load<U32>(word1, 0);
    store<F32>(value5, 56, F32(values460(word1)));
    goto done4;
done7:;
    if (!comparebytes(value4, 365053u, 1u)) {
        word1 = load<U32>(arg2, 44);
        word1 = load<U32>(word1, 0);
        store<F32>(arg3, 4, F32(values460(word1)));
        goto done4;
    }
    if (U32(load<U8>(value4, 0)) != 121u) goto done2;
    word1 = load<U32>(arg2, 44);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 8, F32(values460(word1)));
    goto done4;
done6:;
    if (comparebytes(value4, 388414u, 5u)) goto done2;
    word1 = load<U32>(arg2, 44);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 12, F32(values460(word1)));
    goto done4;
done5:;
    if (comparebytes(value4, 370732u, 6u)) goto done2;
    word1 = load<U32>(arg2, 44);
    word1 = load<U32>(word1, 0);
    store<F32>(arg3, 16, F32(values460(word1)));
done4:;
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 32);
    return;
branch3:;
    browserhooks413();
    __builtin_trap();
done2:;
    word0 = load<U32>(arg2, 44);
    value7 = load<U64>(word0, 0);
    store<U32>(frame, 4, value4);
    store<U32>(frame, 0, value6);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(value7, 32ull)));
    browserhooks436(376458u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3714
void buffers3714(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    arg2 = load<U32>(arg2, 0);
    word0 = load<U32>(arg2, 92);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 != 2u) goto done3;
    if (comparebytes(value4, 399539u, 2u)) goto done3;
    if (!(!load<U8>(arg3, 12))) {
    done3:;
        word0 = load<U32>(arg2, 96);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 4, value4);
        store<U32>(frame, 0, value5);
        store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
        browserhooks436(376458u, frame);
        __builtin_trap();
    }
    word0 = load<U32>(arg2, 96);
    value6 = load<U64>(word0, 0);
    store<U8>(arg3, 12, 1u);
    store<U64>(arg3, 4, value6);
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 3719
void buffers3719(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    arg2 = load<U32>(arg2, 0);
    word0 = load<U32>(arg2, 84);
    value6 = load<U64>(word0, 0);
    value4 = U32(value6);
    value5 = U32((value6 >> (32ull & 63)));
    if (value5 != 10u) goto done3;
    if (comparebytes(value4, 393032u, 10u)) goto done3;
    if (!(!load<U8>(arg3, 8))) {
    done3:;
        word0 = load<U32>(arg2, 88);
        value6 = load<U64>(word0, 0);
        store<U32>(frame, 4, value4);
        store<U32>(frame, 0, value5);
        store<U64>(frame, 8, U64(__builtin_rotateleft64(value6, 32ull)));
        browserhooks436(376458u, frame);
        __builtin_trap();
    }
    word0 = load<U32>(arg2, 88);
    value6 = load<U64>(word0, 0);
    store<U8>(arg3, 8, 1u);
    store<U64>(arg3, 0, value6);
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 3722
void buffers3722(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U64 value6 = 0, wide1;
    F32 value7 = 0, value8 = 0, value9 = 0;
    arg3 = stackptr + 4294967232u;
    stackptr = arg3;
    value5 = load<U32>(arg2, 0);
    word0 = load<U32>(value5, 100);
    value6 = load<U64>(word0, 0);
    arg2 = U32(value6);
    value3 = U32((value6 >> (32ull & 63)));
    switch ((value3 - 1u)) {
        case 0: goto done14;
        case 1: goto done15;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done13;
        case 5: goto done12;
        case 6: goto done11;
        case 7: goto done2;
        case 8: goto done8;
        case 9: goto done2;
        case 10: goto done9;
        case 11: goto done2;
        case 12: goto done2;
        case 13: goto done2;
        case 14: goto done2;
        case 15: goto done2;
        case 16: goto done6;
        case 17: goto done2;
        case 18: goto done7;
        default: goto done2;
    }
done15:;
    if (comparebytes(arg2, 399539u, 2u)) goto done2;
    goto done4;
done14:;
    if (!comparebytes(arg2, 365053u, 1u)) {
        goto done4;
    }
    if (U32(load<U8>(arg2, 0)) != 121u) goto done2;
    goto done4;
done13:;
    if (!(comparebytes(arg2, 388414u, 5u))) {
        goto done4;
    done12:;
        if (comparebytes(arg2, 370732u, 6u)) goto done2;
        goto done4;
    done11:;
        value4 = load<U32>(value5, 108);
        if (comparebytes(arg2, 383408u, 7u)) goto done5;
        goto done4;
    }
    if (comparebytes(arg2, 374476u, 5u)) goto done2;
    goto done4;
done9:;
    if (comparebytes(arg2, 386194u, 11u)) goto done2;
    goto done4;
done8:;
    if (comparebytes(arg2, 398327u, value3)) goto done2;
    if (value3 != 9u) goto done2;
    goto done4;
done7:;
    if (comparebytes(arg2, 381573u, value3)) goto done2;
    if (value3 != 19u) goto done2;
    goto done4;
done6:;
    if (comparebytes(arg2, 398807u, value3)) goto done2;
    if (value3 != 17u) goto done2;
    goto done4;
done5:;
    if (comparebytes(arg2, 364957u, value3)) goto done2;
    if (value3 != 7u) goto done2;
    word0 = load<U32>(value5, 104);
    arg2 = load<U32>(word0, 0);
    store<U32>(arg3, 44, (arg3 + 48u));
    store<U32>(arg3, 40, (arg3 + 52u));
    store<U32>(arg3, 36, (arg3 + 56u));
    store<U32>(arg3, 32, (arg3 + 60u));
    if (!((recordwriters951(arg2, 393316u, (arg3 + 32u))) != 4u)) {
        value7 = load<F32>(arg3, 56);
        value8 = load<F32>(arg3, 52);
        value9 = load<F32>(arg3, 48);
        store<F32>(value4, 48, load<F32>(arg3, 60));
        store<U8>((value4 + 64u), 0u, 1u);
        store<F32>(value4, 60, value9);
        store<F32>(value4, 56, value8);
        store<F32>(value4, 52, value7);
    done4:;
        store<U8>(arg1, 48, 0u);
        store<U8>(arg1, 0, 0u);
        clientmem::popframe(arg3, 64);
        return;
    }
    word1 = load<U32>(value5, 104);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg3, 16, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(376566u, (arg3 + 16u));
    __builtin_trap();
done2:;
    word0 = load<U32>(value5, 104);
    value6 = load<U64>(word0, 0);
    store<U32>(arg3, 4, arg2);
    store<U32>(arg3, 0, value3);
    store<U64>(arg3, 8, U64(__builtin_rotateleft64(value6, 32ull)));
    browserhooks436(376458u, arg3);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3750
void buffers3750(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    U32 worldactive2;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, real0, real1, real2, real3;
    F64 value35 = 0;
    frame = clientmem::pushframe(432);
    recordwriters2111((frame + 328u), (arg1 + 8u), arg2);
    value18 = load<F32>((arg1 + 13784u), 0u);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 24, load<U64>(value3, 16));
    store<U64>(frame, 16, load<U64>(value3, 8));
    store<U64>(frame, 8, load<U64>(value3, 0));
    value11 = load<F32>((arg1 + 13828u), 0u);
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    value4 = load<U32>((arg1 + 13780u), 0u);
    switch ((value4 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value10 = load<F32>(arg1, 13824);
    real1 = 0.0f;
    goto done3;
done5:;
    value10 = load<F32>(arg1, 13824);
    real1 = (value18 * 0.5f) - (value10 * 0.5f);
    goto done3;
done4:;
    value10 = load<F32>(arg1, 13824);
    real1 = value18 - value10;
done3:;
    value19 = real1;
    value13 = real1 + load<F32>(arg2, 44);
    real1 = value13;
    value23 = load<F32>(arg1, 13808);
    real3 = value23;
    if (real0 > (real1 + (U32(value10 < value23) ? value10 : real3))) goto done2;
    value25 = load<F32>(arg2, 36);
    value22 = value12 + value25;
    if (value22 < value13) goto done2;
    value15 = load<F32>(arg2, 32);
    real0 = value15;
    value14 = load<F32>(arg2, 48) + 0.0f;
    real1 = value14;
    value16 = load<F32>((arg1 + 13812u), 0u);
    real3 = value16;
    if (real0 > (real1 + (U32(value11 < value16) ? value11 : real3))) goto done2;
    value26 = load<F32>(arg2, 40);
    value30 = value15 + value26;
    if (value30 < value14) goto done2;
    value11 = 0.0f;
    value27 = load<F32>((arg1 + 13816u), 0u);
    value31 = load<F32>((arg1 + 13820u), 0u);
    value35 = load<F64>(arg2, 16);
    value5 = load<U32>(arg2, 60);
    value20 = load<F32>(value3, 20);
    value29 = value20 * 0.0f;
    value10 = load<F32>(value3, 4);
    value24 = load<F32>(value3, 12);
    value17 = value29 + ((value10 * 0.0f) + value24);
    store<F32>(value3, 12, value17);
    value28 = load<F32>(value3, 16);
    value32 = value28 * 0.0f;
    value9 = load<F32>(value3, 0);
    value33 = load<F32>(value3, 8);
    value21 = value32 + ((value9 * 0.0f) + value33);
    store<F32>(value3, 8, value21);
    value34 = value24 * 0.0f;
    value20 = value20 + ((value10 * value19) + value34);
    store<F32>(value3, 20, value20);
    real1 = value28;
    value28 = value33 * 0.0f;
    value24 = real1 + ((value9 * value19) + value28);
    store<F32>(value3, 16, value24);
    value10 = value29 + (value10 + value34);
    store<F32>(value3, 4, value10);
    value9 = value32 + (value9 + value28);
    store<F32>(value3, 0, value9);
    store<U64>(frame, 112, load<U64>(value3, 16));
    store<U64>(frame, 104, load<U64>(value3, 8));
    store<U64>(frame, 96, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value29 = value17 * 0.0f;
    store<F32>(value3, 20, (value20 + ((value10 * 20.0f) + value29)));
    value28 = value21 * 0.0f;
    store<F32>(value3, 16, (value24 + ((value9 * 20.0f) + value28)));
    value20 = value20 * 0.0f;
    store<F32>(value3, 12, (value20 + ((value10 * 0.0f) + value17)));
    value17 = value24 * 0.0f;
    store<F32>(value3, 8, (value17 + ((value9 * 0.0f) + value21)));
    store<F32>(value3, 4, (value20 + (value10 + value29)));
    store<F32>(value3, 0, (value17 + (value9 + value28)));
    store<U32>(frame, 92, value5);
    store<F32>(frame, 72, value26);
    store<F32>(frame, 68, value25);
    store<F32>(frame, 64, value15);
    store<F32>(frame, 60, value12);
    store<U32>(frame, 56, value3);
    store<F64>(frame, 48, value35);
    value10 = __builtin_wasm_max_f32(value16, 0.0f);
    store<F32>(frame, 88, value10);
    value9 = __builtin_wasm_max_f32((value23 + -40.0f), 0.0f);
    store<F32>(frame, 84, value9);
    store<F32>(frame, 44, __builtin_wasm_max_f32(value31, 0.0f));
    store<F32>(frame, 40, (__builtin_wasm_max_f32((value27 + -40.0f), 0.0f)));
    store<F32>(frame, 36, value10);
    store<F32>(frame, 32, value9);
    store<F32>(frame, 80, value14);
    value23 = value13 + 20.0f;
    store<F32>(frame, 76, value23);
    value6 = arg1 + 16u;
    recordwriters2110((frame + 328u), value6, (frame + 32u));
    value13 = load<F32>((arg1 + 12424u), 0u);
    value4 = load<U32>((arg1 + 12420u), 0u);
    switch ((value4 - 1u)) {
        case 0: goto done9;
        case 1: goto done8;
        default: goto done10;
    }
done10:;
    value10 = load<F32>(arg1, 12464);
    goto done7;
done9:;
    value10 = load<F32>(arg1, 12464);
    value11 = (value13 * 0.5f) - (value10 * 0.5f);
    goto done7;
done8:;
    value10 = load<F32>(arg1, 12464);
    value11 = value13 - value10;
done7:;
    value9 = load<F32>((arg1 + 12468u), 0u);
    value16 = value11 + value23;
    real1 = value16;
    value17 = load<F32>(arg1, 12448);
    real3 = value17;
    if (value12 > (real1 + (U32(value10 < value17) ? value10 : real3))) goto done11;
    if (value16 > value22) goto done11;
    value10 = load<F32>((arg1 + 12452u), 0u);
    real3 = value10;
    if (value15 > (value14 + (U32(value9 < value10) ? value9 : real3))) goto done11;
    value16 = load<F32>(value3, 20);
    value10 = load<F32>(value3, 4);
    value17 = load<F32>(value3, 12);
    value20 = value17 * 0.0f;
    value9 = value16 + ((value10 * value11) + value20);
    store<F32>(value3, 20, value9);
    value24 = value16 * 0.0f;
    value16 = value24 + (value17 + (value10 * 0.0f));
    store<F32>(value3, 12, value16);
    value25 = load<F32>(value3, 16);
    value26 = value25 * 0.0f;
    value17 = load<F32>(value3, 0);
    value27 = load<F32>(value3, 8);
    value21 = value26 + ((value17 * 0.0f) + value27);
    store<F32>(value3, 8, value21);
    value10 = value24 + (value10 + value20);
    store<F32>(value3, 4, value10);
    value24 = value27 * 0.0f;
    value20 = value25 + ((value17 * value11) + value24);
    store<F32>(value3, 16, value20);
    value17 = value26 + (value17 + value24);
    store<F32>(value3, 0, value17);
    store<U64>(frame, 344, load<U64>(value3, 16));
    store<U64>(frame, 336, load<U64>(value3, 8));
    store<U64>(frame, 328, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value24 = value10 * 0.0f;
    value25 = value16 * 0.0f;
    store<F32>(value3, 20, (value9 + (value24 + value25)));
    value26 = value17 * 0.0f;
    value27 = value21 * 0.0f;
    store<F32>(value3, 16, (value20 + (value26 + value27)));
    value9 = value9 * 0.0f;
    store<F32>(value3, 12, (value9 + (value24 + value16)));
    value16 = value20 * 0.0f;
    store<F32>(value3, 8, (value16 + (value26 + value21)));
    store<F32>(value3, 4, (value9 + (value10 + value25)));
    store<F32>(value3, 0, (value16 + (value17 + value27)));
    paths401(value6, value3);
    store<U64>(value3, 16, load<U64>(frame, 344));
    store<U64>(value3, 8, load<U64>(frame, 336));
    store<U64>(value3, 0, load<U64>(frame, 328));
    store<U8>(value3, 48, 1u);
    value21 = load<F32>(value3, 20);
    value10 = load<F32>(value3, 12);
    value9 = load<F32>(value3, 4);
    store<F32>(value3, 20, (value21 + ((value10 * -0.0f) - (value9 * value11))));
    value20 = load<F32>(value3, 16);
    value16 = load<F32>(value3, 8);
    value17 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value20 + ((value16 * -0.0f) - (value17 * value11))));
    value11 = value21 * 0.0f;
    store<F32>(value3, 12, (value11 + (value10 + (value9 * 0.0f))));
    value21 = value20 * 0.0f;
    store<F32>(value3, 8, (value21 + (value16 + (value17 * 0.0f))));
    store<F32>(value3, 4, (value11 + (value9 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value21 + (value17 + (value16 * 0.0f))));
    value4 = load<U32>(arg1, 12420);
    value9 = load<F32>(arg1, 12468);
done11:;
    value11 = value9 + 0.0f;
    value9 = load<F32>((arg1 + 12508u), 0u);
    real0 = value12;
    switch ((value4 - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        default: goto done16;
    }
done16:;
    value10 = load<F32>(arg1, 12504);
    real1 = 0.0f;
    goto done13;
done15:;
    value10 = load<F32>(arg1, 12504);
    real1 = (value13 * 0.5f) - (value10 * 0.5f);
    goto done13;
done14:;
    value10 = load<F32>(arg1, 12504);
    real1 = value13 - value10;
done13:;
    value16 = real1;
    value17 = real1 + value23;
    real1 = value17;
    value21 = load<F32>(arg1, 12488);
    real3 = value21;
    if (real0 > (real1 + (U32(value10 < value21) ? value10 : real3))) goto done12;
    if (value17 > value22) goto done12;
    value10 = value11 + value14;
    real1 = value10;
    value12 = load<F32>((arg1 + 12492u), 0u);
    real3 = value12;
    if (value15 > (real1 + (U32(value9 < value12) ? value9 : real3))) goto done12;
    if (value10 > value30) goto done12;
    store<U8>(value3, 48, 1u);
    value12 = load<F32>(value3, 20);
    value10 = load<F32>(value3, 4);
    value9 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value12 + ((value10 * value16) + (value11 * value9))));
    value22 = value12 * 0.0f;
    store<F32>(value3, 12, (value22 + (value9 + (value10 * 0.0f))));
    value17 = load<F32>(value3, 16);
    value21 = value17 * 0.0f;
    value12 = load<F32>(value3, 0);
    value15 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value21 + ((value12 * 0.0f) + value15)));
    store<F32>(value3, 4, (value22 + (value10 + (value9 * 0.0f))));
    store<F32>(value3, 16, (value17 + ((value12 * value16) + (value11 * value15))));
    store<F32>(value3, 0, (value21 + (value12 + (value15 * 0.0f))));
    value4 = arg1 + 64u;
    localization2109(value4);
    store<U64>(frame, 344, load<U64>(value3, 16));
    store<U64>(frame, 336, load<U64>(value3, 8));
    store<U64>(frame, 328, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value10 = load<F32>(value3, 16);
    value9 = value10 * 0.0f;
    value12 = load<F32>(value3, 0);
    value15 = load<F32>(value3, 8);
    value22 = value15 * 0.0f;
    store<F32>(value3, 0, (value9 + (value12 + value22)));
    real1 = value9;
    value9 = value12 * 0.0f;
    store<F32>(value3, 8, (real1 + (value15 + value9)));
    store<F32>(value3, 16, (value10 + (value9 + value22)));
    value10 = load<F32>(value3, 20);
    value9 = value10 * 0.0f;
    value12 = load<F32>(value3, 4);
    value15 = load<F32>(value3, 12);
    value22 = value15 * 0.0f;
    store<F32>(value3, 4, (value9 + (value12 + value22)));
    real1 = value9;
    value9 = value12 * 0.0f;
    store<F32>(value3, 12, (real1 + (value15 + value9)));
    store<F32>(value3, 20, (value10 + (value9 + value22)));
    paths401(value4, value3);
    store<U64>(value3, 16, load<U64>(frame, 344));
    store<U64>(value3, 8, load<U64>(frame, 336));
    store<U64>(value3, 0, load<U64>(frame, 328));
    store<U8>(value3, 48, 1u);
    value22 = load<F32>(value3, 20);
    value10 = load<F32>(value3, 4);
    value15 = -value16;
    value9 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value22 + ((value10 * value15) - (value9 * value11))));
    value16 = load<F32>(value3, 16);
    value12 = load<F32>(value3, 0);
    real2 = value12 * value15;
    value15 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value16 + (real2 - (value15 * value11))));
    value22 = value22 * 0.0f;
    store<F32>(value3, 12, (value22 + (value9 + (value10 * 0.0f))));
    value16 = value16 * 0.0f;
    store<F32>(value3, 8, (value16 + (value15 + (value12 * 0.0f))));
    store<F32>(value3, 4, (value22 + (value10 + (value9 * 0.0f))));
    store<F32>(value3, 0, (value16 + (value12 + (value15 * 0.0f))));
    value4 = load<U32>(arg1, 12420);
    value9 = load<F32>(arg1, 12508);
done12:;
    value6 = arg1 + 12528u;
    value10 = value11 + value9;
    switch ((value4 - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done20;
    }
done20:;
    value11 = load<F32>(arg1, 12544);
    real0 = 0.0f;
    goto done17;
done19:;
    value11 = load<F32>(arg1, 12544);
    real0 = (value13 * 0.5f) - (value11 * 0.5f);
    goto done17;
done18:;
    value11 = load<F32>(arg1, 12544);
    real0 = value13 - value11;
done17:;
    value9 = real0;
    store<U32>(frame, 368, load<U32>(frame, 72));
    store<U64>(frame, 360, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 352, load<U64>(frame, 56));
    store<U64>(frame, 344, load<U64>(frame, 48));
    store<U64>(frame, 336, load<U64>(frame, 40));
    store<U64>(frame, 328, load<U64>(frame, 32));
    store<U64>(frame, 336, load<U64>(value6, 8));
    store<U64>(frame, 328, load<U64>(value6, 0));
    value13 = load<F32>((arg1 + 12532u), 0u);
    value12 = load<F32>((arg1 + 12548u), 0u);
    value15 = load<F32>(arg1, 12528);
    store<U32>(frame, 160, load<U32>(frame, 368));
    store<U64>(frame, 152, load<U64>(frame, 360));
    store<U64>(frame, 144, load<U64>(frame, 352));
    store<U64>(frame, 136, load<U64>(frame, 344));
    store<U64>(frame, 128, load<U64>(frame, 336));
    store<U32>(frame, 180, value5);
    value14 = value10 + value14;
    store<F32>(frame, 168, value14);
    value23 = value9 + value23;
    store<F32>(frame, 164, value23);
    store<U64>(frame, 120, load<U64>(frame, 328));
    value13 = U32(value12 < value13) ? value12 : value13;
    store<F32>(frame, 176, value13);
    value11 = U32(value11 < value15) ? value11 : value15;
    store<F32>(frame, 172, value11);
    value12 = load<F32>(frame, 148);
    real0 = value12;
    if (real0 > (value23 + value11)) goto done21;
    if ((value12 + load<F32>(frame, 156)) < value23) goto done21;
    value11 = load<F32>(frame, 152);
    real0 = value11;
    if (real0 > (value14 + value13)) goto done21;
    if ((value11 + load<F32>(frame, 160)) < value14) goto done21;
    store<U8>(value3, 48, 1u);
    value15 = load<F32>(value3, 20);
    value13 = load<F32>(value3, 4);
    value14 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value15 + ((value13 * value9) + (value10 * value14))));
    value23 = load<F32>(value3, 16);
    value12 = load<F32>(value3, 0);
    real3 = value10;
    value10 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value23 + ((value12 * value9) + (real3 * value10))));
    value11 = 0.0f;
    value9 = value15 * 0.0f;
    store<F32>(value3, 12, (value9 + (value14 + (value13 * 0.0f))));
    value15 = value23 * 0.0f;
    store<F32>(value3, 8, (value15 + (value10 + (value12 * 0.0f))));
    store<F32>(value3, 4, (value9 + (value13 + (value14 * 0.0f))));
    store<F32>(value3, 0, (value15 + (value12 + (value10 * 0.0f))));
    buffers2108((frame + 328u), (arg1 + 112u), (frame + 120u));
    value4 = arg1 + 12344u;
    value9 = load<F32>((arg1 + 12340u), 0u);
    value10 = 0.0f;
    switch (((load<U32>((arg1 + 12336u), 0u)) - 1u)) {
        case 0: goto done24;
        case 1: goto done23;
        default: goto done22;
    }
done24:;
    value10 = (value9 * 0.5f) - (load<F32>(arg1, 12388) * 0.5f);
    goto done22;
done23:;
    value10 = value9 - load<F32>(arg1, 12388);
done22:;
    value9 = load<F32>(value4, 0);
    value4 = load<U32>(frame, 144);
    switch (((load<U32>((arg1 + 12332u), 0u)) - 1u)) {
        case 0: goto done27;
        case 1: goto done26;
        default: goto done25;
    }
done27:;
    value11 = (value9 * 0.5f) - ((load<F32>((arg1 + 12392u), 0u)) * 0.5f);
    goto done25;
done26:;
    value11 = value9 - (load<F32>((arg1 + 12392u), 0u));
done25:;
    store<U64>(frame, 264, load<U64>(value4, 16));
    store<U64>(frame, 256, load<U64>(value4, 8));
    store<U64>(frame, 248, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value14 = load<F32>(value4, 16);
    value12 = value14 * 0.0f;
    value9 = load<F32>(value4, 0);
    value13 = load<F32>(value4, 8);
    store<F32>(value4, 0, (value12 + (value9 + (value13 * 0.0f))));
    store<F32>(value4, 8, (value12 + (value13 + (value9 * 0.0f))));
    store<F32>(value4, 16, (value14 + ((value9 * value10) + (value11 * value13))));
    value14 = load<F32>(value4, 20);
    value12 = value14 * 0.0f;
    value9 = load<F32>(value4, 4);
    value13 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value12 + (value9 + (value13 * 0.0f))));
    store<F32>(value4, 12, (value12 + (value13 + (value9 * 0.0f))));
    store<F32>(value4, 20, (value14 + ((value9 * value10) + (value11 * value13))));
    store<U64>(frame, 232, load<U64>(frame, 168));
    store<U64>(frame, 224, load<U64>(frame, 160));
    store<U64>(frame, 240, load<U64>(frame, 176));
    store<U64>(frame, 216, load<U64>(frame, 152));
    store<U64>(frame, 208, load<U64>(frame, 144));
    store<U64>(frame, 200, load<U64>(frame, 136));
    store<U64>(frame, 192, load<U64>(frame, 128));
    store<F32>(frame, 232, (value11 + load<F32>(frame, 232)));
    store<U64>(frame, 184, load<U64>(frame, 120));
    store<F32>(frame, 228, (value10 + load<F32>(frame, 228)));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done30;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!U32(load<U8>((worldactive2 ? clientmem::worldbase : 0u), 9u))) goto done30;
    value7 = arg1 + 12216u;
    value6 = arg1 + 128u;
    if (load<U8>((arg1 + 12320u), 0u)) goto done31;
    store<U64>(frame, 344, 0ull);
    store<U64>(frame, 336, 0ull);
    store<U64>(frame, 328, 0ull);
    store<U64>(frame, 280, load<U64>(frame, 128));
    store<U64>(frame, 272, load<U64>(frame, 120));
    store<U32>(frame, 324, 4294967295u);
    value5 = frame + 328u;
    store<U32>(frame, 316, value5);
    store<U32>(frame, 312, (frame + 272u));
    store<U32>(frame, 308, value5);
    store<U32>(frame, 304, (frame + 324u));
    value8 = frame + 304u;
    recordwriters1197(value8, value6);
    recordwriters1197(value8, (arg1 + 6168u));
    word0 = copymemory(value7, value5, 104u);
    if (load<U8>(arg1, 12320)) goto done31;
    store<U8>(arg1, 12320, 1u);
done31:;
    store<F32>(frame, 304, load<F32>(arg1, 12216));
    value5 = load<U32>(frame, 208);
    store<U64>(frame, 336, load<U64>(value5, 8));
    store<U64>(frame, 344, load<U64>(value5, 16));
    store<U64>(frame, 328, load<U64>(value5, 0));
    store<U32>(frame, 324, 4294967295u);
    store<U32>(frame, 300, 0u);
    store<U32>(frame, 280, value6);
    store<U32>(frame, 276, value7);
    store<U32>(frame, 292, (frame + 300u));
    store<U32>(frame, 288, (frame + 184u));
    store<U32>(frame, 284, (frame + 304u));
    store<U32>(frame, 272, (frame + 324u));
    value7 = frame + 272u;
    recordwriters2107(value7, value6);
    recordwriters2107(value7, (arg1 + 6168u));
    store<U64>(value5, 16, load<U64>(frame, 344));
    store<U64>(value5, 8, load<U64>(frame, 336));
    store<U64>(value5, 0, load<U64>(frame, 328));
    store<U8>(value5, 48, 1u);
done30:;
    store<U64>(value4, 0, load<U64>(frame, 248));
    store<U64>(value4, 16, load<U64>(frame, 264));
    store<U64>(value4, 8, load<U64>(frame, 256));
    store<U8>(value4, 48, 1u);
done21:;
    store<U64>(value3, 0, load<U64>(frame, 96));
    store<U64>(value3, 16, load<U64>(frame, 112));
    store<U64>(value3, 8, load<U64>(frame, 104));
    store<U8>(value3, 48, 1u);
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value14 = load<F32>(value4, 16);
    value11 = load<F32>(value4, 8);
    value10 = load<F32>(value4, 0);
    store<F32>(value4, 16, (value14 + ((value11 * -0.0f) - (value10 * value19))));
    value12 = load<F32>(value4, 20);
    value15 = value12 * 0.0f;
    value9 = load<F32>(value4, 4);
    value13 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value15 + ((value9 * 0.0f) + value13)));
    value14 = value14 * 0.0f;
    store<F32>(value4, 8, (value14 + (value11 + (value10 * 0.0f))));
    store<F32>(value4, 0, (value14 + (value10 + (value11 * 0.0f))));
    store<F32>(value4, 20, (value12 + ((value13 * -0.0f) - (value9 * value19))));
    store<F32>(value4, 4, (value15 + (value9 + (value13 * 0.0f))));
    value4 = load<U32>(arg1, 13780);
    value11 = load<F32>(arg1, 13828);
done2:;
    value5 = arg1 + 13848u;
    value10 = value11 + 0.0f;
    switch ((value4 - 1u)) {
        case 0: goto done34;
        case 1: goto done33;
        default: goto done35;
    }
done35:;
    value11 = load<F32>(arg1, 13864);
    real0 = 0.0f;
    goto done32;
done34:;
    value11 = load<F32>(arg1, 13864);
    real0 = (value18 * 0.5f) - (value11 * 0.5f);
    goto done32;
done33:;
    value11 = load<F32>(arg1, 13864);
    real0 = value18 - value11;
done32:;
    value9 = real0;
    store<U32>(frame, 224, load<U32>(arg2, 40));
    store<U64>(frame, 216, load<U64>(arg2, 32));
    store<U64>(frame, 208, load<U64>(arg2, 24));
    store<U64>(frame, 200, load<U64>(arg2, 16));
    store<U64>(frame, 192, load<U64>(arg2, 8));
    store<U64>(frame, 184, load<U64>(arg2, 0));
    value19 = load<F32>(arg2, 44);
    value12 = load<F32>(arg2, 48);
    value4 = load<U32>(arg2, 60);
    store<U64>(frame, 192, load<U64>(value5, 8));
    store<U64>(frame, 184, load<U64>(value5, 0));
    value13 = load<F32>((arg1 + 13852u), 0u);
    value14 = load<F32>((arg1 + 13868u), 0u);
    value18 = load<F32>(arg1, 13848);
    store<U32>(frame, 368, load<U32>(frame, 224));
    store<U64>(frame, 360, load<U64>(frame, 216));
    store<U64>(frame, 352, load<U64>(frame, 208));
    store<U64>(frame, 344, load<U64>(frame, 200));
    store<U64>(frame, 336, load<U64>(frame, 192));
    store<U32>(frame, 388, value4);
    value12 = value10 + value12;
    store<F32>(frame, 376, value12);
    value19 = value9 + value19;
    store<F32>(frame, 372, value19);
    store<U64>(frame, 328, load<U64>(frame, 184));
    value13 = U32(value13 > value14) ? value14 : value13;
    store<F32>(frame, 384, value13);
    value11 = U32(value11 < value18) ? value11 : value18;
    store<F32>(frame, 380, value11);
    value14 = load<F32>(frame, 356);
    real0 = value14;
    if (real0 > (value19 + value11)) goto done36;
    if ((value14 + load<F32>(frame, 364)) < value19) goto done36;
    value11 = load<F32>(frame, 360);
    real0 = value11;
    if (real0 > (value12 + value13)) goto done36;
    if ((value11 + load<F32>(frame, 368)) < value12) goto done36;
    value4 = load<U32>(arg2, 24);
    store<U8>(value4, 48, 1u);
    value12 = load<F32>(value4, 16);
    value11 = load<F32>(value4, 0);
    value13 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value12 + ((value11 * value9) + (value10 * value13))));
    value19 = load<F32>(value4, 20);
    value15 = value19 * 0.0f;
    value14 = load<F32>(value4, 4);
    value18 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value15 + ((value14 * 0.0f) + value18)));
    value12 = value12 * 0.0f;
    store<F32>(value4, 8, (value12 + (value13 + (value11 * 0.0f))));
    store<F32>(value4, 0, (value12 + (value11 + (value13 * 0.0f))));
    store<F32>(value4, 20, (value19 + ((value14 * value9) + (value10 * value18))));
    store<F32>(value4, 4, (value15 + (value14 + (value18 * 0.0f))));
    owners1472((arg1 + 12576u), (frame + 328u));
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value18 = load<F32>(arg1, 16);
    value11 = load<F32>(arg1, 0);
    value12 = -value9;
    value9 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value18 + ((value11 * value12) - (value9 * value10))));
    value19 = load<F32>(arg1, 20);
    value15 = value19 * 0.0f;
    value13 = load<F32>(arg1, 4);
    value14 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value15 + ((value13 * 0.0f) + value14)));
    value18 = value18 * 0.0f;
    store<F32>(arg1, 8, (value18 + (value9 + (value11 * 0.0f))));
    store<F32>(arg1, 0, (value18 + (value11 + (value9 * 0.0f))));
    store<F32>(arg1, 20, (value19 + ((value13 * value12) - (value14 * value10))));
    store<F32>(arg1, 4, (value15 + (value13 + (value14 * 0.0f))));
done36:;
    store<U64>(value3, 0, load<U64>(frame, 8));
    store<U64>(value3, 16, load<U64>(frame, 24));
    store<U64>(value3, 8, load<U64>(frame, 16));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 432);
}

// 原函式 3772
void buffers3772(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 maximum;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, real0;
    F32 real1, real3;
    F64 value33 = 0;
    frame = clientmem::pushframe(528);
    buffers2126((frame + 176u), (arg1 + 8u), arg2);
    value17 = load<F32>((arg1 + 1944u), 0u);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 16, load<U64>(value4, 16));
    store<U64>(frame, 8, load<U64>(value4, 8));
    store<U64>(frame, 0, load<U64>(value4, 0));
    value11 = load<F32>((arg1 + 1988u), 0u);
    value12 = load<F32>(arg2, 28);
    real0 = value12;
    value3 = load<U32>((arg1 + 1940u), 0u);
    switch ((value3 - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value10 = load<F32>(arg1, 1984);
    real1 = 0.0f;
    goto done3;
done5:;
    value10 = load<F32>(arg1, 1984);
    real1 = (value17 * 0.5f) - (value10 * 0.5f);
    goto done3;
done4:;
    value10 = load<F32>(arg1, 1984);
    real1 = value17 - value10;
done3:;
    value18 = real1;
    value13 = real1 + load<F32>(arg2, 44);
    real1 = value13;
    value14 = load<F32>(arg1, 1968);
    real3 = value14;
    if (real0 > (real1 + (U32(value10 < value14) ? value10 : real3))) goto done2;
    value26 = load<F32>(arg2, 36);
    if ((value12 + value26) < value13) goto done2;
    value16 = load<F32>(arg2, 32);
    real0 = value16;
    value19 = load<F32>(arg2, 48) + 0.0f;
    real1 = value19;
    value20 = load<F32>((arg1 + 1972u), 0u);
    real3 = value20;
    if (real0 > (real1 + (U32(value11 < value20) ? value11 : real3))) goto done2;
    value27 = load<F32>(arg2, 40);
    if ((value16 + value27) < value19) goto done2;
    value28 = load<F32>((arg1 + 1976u), 0u);
    value29 = load<F32>((arg1 + 1980u), 0u);
    value33 = load<F64>(arg2, 16);
    value3 = load<U32>(arg2, 60);
    value21 = load<F32>(value4, 20);
    value25 = value21 * 0.0f;
    value15 = load<F32>(value4, 4);
    value23 = load<F32>(value4, 12);
    value11 = value25 + ((value15 * 0.0f) + value23);
    store<F32>(value4, 12, value11);
    value22 = load<F32>(value4, 16);
    value30 = value22 * 0.0f;
    value10 = load<F32>(value4, 0);
    value31 = load<F32>(value4, 8);
    value24 = value30 + ((value10 * 0.0f) + value31);
    store<F32>(value4, 8, value24);
    value32 = value23 * 0.0f;
    value21 = value21 + ((value15 * value18) + value32);
    store<F32>(value4, 20, value21);
    real1 = value22;
    value22 = value31 * 0.0f;
    value23 = real1 + ((value10 * value18) + value22);
    store<F32>(value4, 16, value23);
    value15 = value25 + (value15 + value32);
    store<F32>(value4, 4, value15);
    value10 = value30 + (value10 + value22);
    store<F32>(value4, 0, value10);
    store<U64>(frame, 104, load<U64>(value4, 16));
    store<U64>(frame, 96, load<U64>(value4, 8));
    store<U64>(frame, 88, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value25 = value11 * 0.0f;
    store<F32>(value4, 20, (value21 + ((value15 * 20.0f) + value25)));
    value22 = value24 * 0.0f;
    store<F32>(value4, 16, (value23 + ((value10 * 20.0f) + value22)));
    value21 = value21 * 0.0f;
    store<F32>(value4, 12, (value21 + ((value15 * 0.0f) + value11)));
    value11 = value23 * 0.0f;
    store<F32>(value4, 8, (value11 + ((value10 * 0.0f) + value24)));
    store<F32>(value4, 4, (value21 + (value15 + value25)));
    store<F32>(value4, 0, (value11 + (value10 + value22)));
    store<U32>(frame, 84, value3);
    store<F32>(frame, 64, value27);
    store<F32>(frame, 60, value26);
    store<F32>(frame, 56, value16);
    store<F32>(frame, 52, value12);
    store<U32>(frame, 48, value4);
    store<F64>(frame, 40, value33);
    maximum = __builtin_wasm_max_f32(value20, 0.0f);
    store<F32>(frame, 80, maximum);
    value10 = __builtin_wasm_max_f32((value14 + -40.0f), 0.0f);
    store<F32>(frame, 76, value10);
    store<F32>(frame, 36, __builtin_wasm_max_f32(value29, 0.0f));
    store<F32>(frame, 32, (__builtin_wasm_max_f32((value28 + -40.0f), 0.0f)));
    store<F32>(frame, 28, maximum);
    store<F32>(frame, 24, value10);
    store<F32>(frame, 72, value19);
    store<F32>(frame, 68, (value13 + 20.0f));
    value3 = arg1 + 584u;
    value5 = arg1 + 12u;
    if (load<U8>(arg1, 728)) goto done7;
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, 0ull);
    store<U64>(frame, 176, 0ull);
    store<U64>(frame, 392, load<U64>(frame, 32));
    store<U64>(frame, 384, load<U64>(frame, 24));
    store<U32>(frame, 448, 4294967295u);
    value6 = frame + 176u;
    store<U32>(frame, 332, value6);
    store<U32>(frame, 328, (frame + 384u));
    store<U32>(frame, 324, value6);
    store<U32>(frame, 320, (frame + 448u));
    store<U32>(frame, 472, (frame + 320u));
    buffers2125((frame + 472u), value5, (arg1 + 60u), (arg1 + 108u));
    word0 = copymemory(value3, value6, 144u);
    if (load<U8>(arg1, 728)) goto done7;
    store<U8>(arg1, 728, 1u);
done7:;
    store<F32>(frame, 172, load<F32>(arg1, 584));
    value6 = load<U32>(frame, 48);
    store<U64>(frame, 152, load<U64>(value6, 8));
    store<U64>(frame, 160, load<U64>(value6, 16));
    store<U64>(frame, 144, load<U64>(value6, 0));
    store<U32>(frame, 140, 4294967295u);
    store<U32>(frame, 136, 0u);
    store<U32>(frame, 120, value5);
    store<U32>(frame, 132, (frame + 136u));
    store<U32>(frame, 128, (frame + 24u));
    store<U32>(frame, 124, (frame + 172u));
    store<U32>(frame, 112, (frame + 140u));
    store<U32>(frame, 116, value3);
    value7 = frame + 112u;
    recordwriters2124(value7, value5);
    recordwriters2124(value7, (arg1 + 60u));
    value7 = load<U32>(frame, 140) + 1u;
    store<U32>(frame, 140, value7);
    value5 = value3 + (value7 * 40u);
    switch ((load<U32>(arg1, 580) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done11;
    }
done11:;
    value10 = load<F32>(value5, 40);
    real0 = 0.0f;
    goto done8;
done10:;
    real0 = load<F32>(frame, 172) * 0.5f;
    value10 = load<F32>(value5, 40);
    real0 = real0 - (value10 * 0.5f);
    goto done8;
done9:;
    real0 = load<F32>(frame, 172);
    value10 = load<F32>(value5, 40);
    real0 = real0 - value10;
done8:;
    value15 = real0;
    store<U32>(frame, 216, (load<U32>((frame + 64u), 0u)));
    store<U64>(frame, 208, load<U64>(frame, 56));
    store<U64>(frame, 200, load<U64>(frame, 48));
    store<U64>(frame, 192, load<U64>(frame, 40));
    store<U64>(frame, 184, load<U64>(frame, 32));
    store<U64>(frame, 176, load<U64>(frame, 24));
    store<U64>(frame, 184, load<U64>(value5, 32));
    store<U64>(frame, 176, load<U64>(value5, 24));
    value11 = load<F32>((value3 + (value7 * 40u)), 44u);
    value13 = load<F32>(value5, 24);
    value14 = load<F32>(value5, 28);
    value16 = load<F32>(frame, 68);
    value19 = load<F32>(frame, 72);
    value3 = load<U32>(frame, 84);
    value12 = load<F32>(frame, 136);
    store<U64>(frame, 328, load<U64>(frame, 184));
    store<U64>(frame, 336, load<U64>(frame, 192));
    store<U64>(frame, 344, load<U64>(frame, 200));
    store<U64>(frame, 352, load<U64>(frame, 208));
    store<U32>(frame, 360, load<U32>(frame, 216));
    store<U64>(frame, 320, load<U64>(frame, 176));
    store<U32>(frame, 380, value3);
    value20 = U32(value11 < value14) ? value11 : value14;
    store<F32>(frame, 376, value20);
    value11 = value19 + value12;
    store<F32>(frame, 368, value11);
    value14 = value15 + value16;
    store<F32>(frame, 364, value14);
    value10 = U32(value10 < value13) ? value10 : value13;
    store<F32>(frame, 372, value10);
    value13 = load<F32>(frame, 348);
    real0 = value13;
    if (real0 > (value14 + value10)) goto done12;
    if ((value13 + load<F32>(frame, 356)) < value14) goto done12;
    value10 = load<F32>(frame, 352);
    real0 = value10;
    if (real0 > (value11 + value20)) goto done12;
    if ((value10 + load<F32>(frame, 360)) < value11) goto done12;
    value3 = load<U32>(frame, 48);
    store<U8>(value3, 48, 1u);
    value19 = load<F32>(value3, 16);
    value10 = load<F32>(value3, 0);
    value13 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value19 + ((value10 * value15) + (value12 * value13))));
    value11 = 0.0f;
    value20 = load<F32>(value3, 20);
    value24 = value20 * 0.0f;
    value14 = load<F32>(value3, 4);
    value16 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value24 + ((value14 * 0.0f) + value16)));
    value19 = value19 * 0.0f;
    store<F32>(value3, 8, (value19 + (value13 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value19 + (value10 + (value13 * 0.0f))));
    store<F32>(value3, 20, (value20 + ((value14 * value15) + (value12 * value16))));
    store<F32>(value3, 4, (value24 + (value14 + (value16 * 0.0f))));
    if (load<U8>(arg1, 572)) goto done13;
    store<U32>(frame, 472, 0u);
    value3 = frame + 176u;
    store<U32>(frame, 396, value3);
    store<U32>(frame, 392, value3);
    store<U32>(frame, 388, (frame + 320u));
    store<U32>(frame, 384, (frame + 472u));
    value10 = load<F32>(arg1, 108);
    value12 = load<F32>(arg1, 112);
    store<F32>(frame, 220, value12);
    store<F32>(frame, 216, value10);
    store<F32>(frame, 212, value12);
    store<F32>(frame, 208, value10);
    store<F32>(frame, 204, value12);
    store<F32>(frame, 200, value10);
    value10 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(frame, 192, value10);
    store<F32>(frame, 176, value10);
    store<F32>(frame, 184, value10);
    value10 = U32(value12 > 0.0f) ? value12 : 0.0f;
    store<F32>(frame, 196, value10);
    store<F32>(frame, 180, value10);
    store<F32>(frame, 188, value10);
    buffers2123((frame + 384u), (arg1 + 116u));
    word0 = copymemory((arg1 + 500u), value3, 72u);
    if (load<U8>(arg1, 572)) goto done13;
    store<U8>(arg1, 572, 1u);
done13:;
    value12 = load<F32>(arg1, 504);
    value10 = load<F32>(arg1, 500);
    value3 = load<U32>(frame, 344);
    store<U8>(value3, 48, 1u);
    switch ((load<U32>(arg1, 496) - 1u)) {
        case 0: goto done16;
        case 1: goto done15;
        default: goto done14;
    }
done16:;
    value11 = (value10 * 0.5f) - (load<F32>(arg1, 548) * 0.5f);
    goto done14;
done15:;
    value11 = value10 - load<F32>(arg1, 548);
done14:;
    value10 = 0.0f;
    switch ((load<U32>(arg1, 492) - 1u)) {
        case 0: goto done19;
        case 1: goto done18;
        default: goto done17;
    }
done19:;
    value10 = (value12 * 0.5f) - (load<F32>(arg1, 552) * 0.5f);
    goto done17;
done18:;
    value10 = value12 - load<F32>(arg1, 552);
done17:;
    value7 = arg1 + 116u;
    store<U64>(frame, 464, load<U64>(value3, 16));
    store<U64>(frame, 456, load<U64>(value3, 8));
    store<U64>(frame, 448, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value14 = load<F32>(value3, 16);
    value16 = value14 * 0.0f;
    value12 = load<F32>(value3, 0);
    value13 = load<F32>(value3, 8);
    store<F32>(value3, 0, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(value3, 8, (value16 + (value13 + (value12 * 0.0f))));
    store<F32>(value3, 16, (value14 + ((value12 * value11) + (value10 * value13))));
    value14 = load<F32>(value3, 20);
    value16 = value14 * 0.0f;
    value12 = load<F32>(value3, 4);
    value13 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(value3, 12, (value16 + (value13 + (value12 * 0.0f))));
    store<F32>(value3, 20, (value14 + ((value12 * value11) + (value10 * value13))));
    store<U64>(frame, 432, load<U64>(frame, 368));
    store<U64>(frame, 424, load<U64>(frame, 360));
    store<U64>(frame, 440, load<U64>(frame, 376));
    store<U64>(frame, 416, load<U64>(frame, 352));
    store<U64>(frame, 408, load<U64>(frame, 344));
    store<U64>(frame, 400, load<U64>(frame, 336));
    store<U64>(frame, 392, load<U64>(frame, 328));
    store<F32>(frame, 432, (value10 + load<F32>(frame, 432)));
    store<U64>(frame, 384, load<U64>(frame, 320));
    store<F32>(frame, 428, (value11 + load<F32>(frame, 428)));
    value8 = arg1 + 380u;
    if (load<U8>(arg1, 484)) goto done20;
    store<U64>(frame, 192, 0ull);
    store<U64>(frame, 184, 0ull);
    store<U64>(frame, 176, 0ull);
    store<U64>(frame, 480, load<U64>(frame, 328));
    store<U64>(frame, 472, load<U64>(frame, 320));
    store<U32>(frame, 524, 4294967295u);
    value5 = frame + 176u;
    store<U32>(frame, 516, value5);
    store<U32>(frame, 512, (frame + 472u));
    store<U32>(frame, 508, value5);
    store<U32>(frame, 504, (frame + 524u));
    value9 = frame + 504u;
    buffers1198(value9, value7);
    buffers1198(value9, (arg1 + 244u));
    word0 = copymemory(value8, value5, 104u);
    if (load<U8>(arg1, 484)) goto done20;
    store<U8>(arg1, 484, 1u);
done20:;
    store<F32>(frame, 504, load<F32>(arg1, 380));
    value5 = load<U32>(frame, 408);
    store<U64>(frame, 184, (load<U64>((value5 + 8u), 0u)));
    store<U64>(frame, 192, load<U64>(value5, 16));
    store<U64>(frame, 176, load<U64>(value5, 0));
    store<U32>(frame, 524, 4294967295u);
    store<U32>(frame, 500, 0u);
    store<U32>(frame, 480, value7);
    store<U32>(frame, 476, value8);
    store<U32>(frame, 492, (frame + 500u));
    store<U32>(frame, 488, (frame + 384u));
    store<U32>(frame, 484, (frame + 504u));
    store<U32>(frame, 472, (frame + 524u));
    value8 = frame + 472u;
    buffers2122(value8, value7);
    buffers2122(value8, (arg1 + 244u));
    store<U64>(value5, 16, load<U64>(frame, 192));
    store<U64>(value5, 8, load<U64>(frame, 184));
    store<U64>(value5, 0, load<U64>(frame, 176));
    store<U8>(value5, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 464));
    store<U64>(value3, 8, load<U64>(frame, 456));
    store<U64>(value3, 0, load<U64>(frame, 448));
    store<U8>(value3, 48, 1u);
    value10 = load<F32>(frame, 136);
    value3 = load<U32>(frame, 48);
    store<U8>(value3, 48, 1u);
    value14 = load<F32>(value3, 16);
    value11 = load<F32>(value3, 0);
    value16 = -value15;
    value15 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value14 + ((value11 * value16) - (value10 * value15))));
    value19 = load<F32>(value3, 20);
    value20 = value19 * 0.0f;
    value12 = load<F32>(value3, 4);
    value13 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value20 + ((value12 * 0.0f) + value13)));
    value14 = value14 * 0.0f;
    store<F32>(value3, 8, (value14 + (value15 + (value11 * 0.0f))));
    store<F32>(value3, 0, (value14 + (value11 + (value15 * 0.0f))));
    store<F32>(value3, 20, (value19 + ((value12 * value16) - (value13 * value10))));
    store<F32>(value3, 4, (value20 + (value12 + (value13 * 0.0f))));
done12:;
    store<U64>(value6, 16, load<U64>(frame, 160));
    store<U64>(value6, 8, load<U64>(frame, 152));
    store<U64>(value6, 0, load<U64>(frame, 144));
    store<U8>(value6, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 104));
    store<U64>(value4, 8, load<U64>(frame, 96));
    store<U64>(value4, 0, load<U64>(frame, 88));
    store<U8>(value4, 48, 1u);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value13 = load<F32>(value3, 16);
    value15 = load<F32>(value3, 8);
    value10 = load<F32>(value3, 0);
    store<F32>(value3, 16, (value13 + ((value15 * -0.0f) - (value10 * value18))));
    value14 = load<F32>(value3, 20);
    value16 = value14 * 0.0f;
    value11 = load<F32>(value3, 4);
    value12 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value16 + ((value11 * 0.0f) + value12)));
    value13 = value13 * 0.0f;
    store<F32>(value3, 8, (value13 + (value15 + (value10 * 0.0f))));
    store<F32>(value3, 0, (value13 + (value10 + (value15 * 0.0f))));
    store<F32>(value3, 20, (value14 + ((value12 * -0.0f) - (value11 * value18))));
    store<F32>(value3, 4, (value16 + (value11 + (value12 * 0.0f))));
    value3 = load<U32>(arg1, 1940);
    value11 = load<F32>(arg1, 1988);
done2:;
    value6 = arg1 + 2008u;
    value10 = value11 + 0.0f;
    switch ((value3 - 1u)) {
        case 0: goto done23;
        case 1: goto done22;
        default: goto done24;
    }
done24:;
    value11 = load<F32>(arg1, 2024);
    real0 = 0.0f;
    goto done21;
done23:;
    value11 = load<F32>(arg1, 2024);
    real0 = (value17 * 0.5f) - (value11 * 0.5f);
    goto done21;
done22:;
    value11 = load<F32>(arg1, 2024);
    real0 = value17 - value11;
done21:;
    value15 = real0;
    store<U32>(frame, 424, load<U32>(arg2, 40));
    store<U64>(frame, 416, load<U64>(arg2, 32));
    store<U64>(frame, 408, load<U64>(arg2, 24));
    store<U64>(frame, 400, load<U64>(arg2, 16));
    store<U64>(frame, 392, load<U64>(arg2, 8));
    store<U64>(frame, 384, load<U64>(arg2, 0));
    value14 = load<F32>(arg2, 44);
    value13 = load<F32>(arg2, 48);
    value3 = load<U32>(arg2, 60);
    store<U64>(frame, 392, load<U64>(value6, 8));
    store<U64>(frame, 384, load<U64>(value6, 0));
    value18 = load<F32>((arg1 + 2012u), 0u);
    value17 = load<F32>((arg1 + 2028u), 0u);
    value12 = load<F32>(arg1, 2008);
    store<U32>(frame, 216, load<U32>(frame, 424));
    store<U64>(frame, 208, load<U64>(frame, 416));
    store<U64>(frame, 200, load<U64>(frame, 408));
    store<U64>(frame, 192, load<U64>(frame, 400));
    store<U64>(frame, 184, load<U64>(frame, 392));
    store<U32>(frame, 236, value3);
    value13 = value10 + value13;
    store<F32>(frame, 224, value13);
    value14 = value15 + value14;
    store<F32>(frame, 220, value14);
    store<U64>(frame, 176, load<U64>(frame, 384));
    value18 = U32(value17 < value18) ? value17 : value18;
    store<F32>(frame, 232, value18);
    value11 = U32(value11 < value12) ? value11 : value12;
    store<F32>(frame, 228, value11);
    value17 = load<F32>(frame, 204);
    real0 = value17;
    if (real0 > (value14 + value11)) goto done25;
    if ((value17 + load<F32>(frame, 212)) < value14) goto done25;
    value11 = load<F32>(frame, 208);
    real0 = value11;
    if (real0 > (value13 + value18)) goto done25;
    if ((value11 + load<F32>(frame, 216)) < value13) goto done25;
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value13 = load<F32>(value3, 16);
    value11 = load<F32>(value3, 0);
    value18 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value13 + ((value11 * value15) + (value10 * value18))));
    value14 = load<F32>(value3, 20);
    value16 = value14 * 0.0f;
    value17 = load<F32>(value3, 4);
    value12 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value16 + ((value17 * 0.0f) + value12)));
    value13 = value13 * 0.0f;
    store<F32>(value3, 8, (value13 + (value18 + (value11 * 0.0f))));
    store<F32>(value3, 0, (value13 + (value11 + (value18 * 0.0f))));
    store<F32>(value3, 20, (value14 + ((value17 * value15) + (value10 * value12))));
    store<F32>(value3, 4, (value16 + (value17 + (value12 * 0.0f))));
    owners1472((arg1 + 736u), (frame + 176u));
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value12 = load<F32>(arg1, 16);
    value11 = load<F32>(arg1, 0);
    value13 = -value15;
    value15 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value12 + ((value11 * value13) - (value15 * value10))));
    value14 = load<F32>(arg1, 20);
    value16 = value14 * 0.0f;
    value18 = load<F32>(arg1, 4);
    value17 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value16 + ((value18 * 0.0f) + value17)));
    value12 = value12 * 0.0f;
    store<F32>(arg1, 8, (value12 + (value15 + (value11 * 0.0f))));
    store<F32>(arg1, 0, (value12 + (value11 + (value15 * 0.0f))));
    store<F32>(arg1, 20, (value14 + ((value18 * value13) - (value17 * value10))));
    store<F32>(arg1, 4, (value16 + (value18 + (value17 * 0.0f))));
done25:;
    store<U64>(value4, 0, load<U64>(frame, 0));
    store<U64>(value4, 16, load<U64>(frame, 16));
    store<U64>(value4, 8, load<U64>(frame, 8));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 528);
}

// 原函式 3791
void buffers3791(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    frame = clientmem::pushframe(192);
    value4 = arg2 + 800u;
    if (load<U8>(arg2, 944)) goto done2;
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 0));
    store<U32>(frame, 20, 4294967295u);
    arg3 = frame + 40u;
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 24u));
    store<U32>(frame, 4, arg3);
    store<U32>(frame, 0, (frame + 20u));
    store<U32>(frame, 184, frame);
    indirect2141((frame + 184u), (arg2 + 8u), (arg2 + 768u));
    word0 = copymemory(value4, arg3, 144u);
    if (load<U8>(arg2, 944)) goto done2;
    store<U8>(arg2, 944, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 192);
}

// 原函式 3801
void buffers3801(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    frame = clientmem::pushframe(160);
    value4 = arg2 + 792u;
    if (load<U8>(arg2, 896)) goto done2;
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 40, load<U64>(arg3, 8));
    store<U64>(frame, 32, load<U64>(arg3, 0));
    store<U32>(frame, 28, 4294967295u);
    arg3 = frame + 48u;
    store<U32>(frame, 20, arg3);
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, (frame + 28u));
    store<U32>(frame, 152, (frame + 8u));
    recordwriters1040((frame + 152u), (arg2 + 668u), (arg2 + 676u));
    word0 = copymemory(value4, arg3, 104u);
    if (load<U8>(arg2, 896)) goto done2;
    store<U8>(arg2, 896, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 160);
}

// 原函式 5025
void buffers5025(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2;
    U64 value3 = 0, value4 = 0;
    frame = clientmem::pushframe(32);
    value3 = load<U64>(arg2, 0);
    arg2 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg2, 0);
    arg2 = load<U32>(arg2, 4);
    if (!load<U32>(arg2, 0)) {
        store<U64>(frame, 8, value3);
        store<U64>(frame, 16, value3);
        recordwriters1512((frame + 24u), (frame + 8u));
        word1 = load<U32>(frame, 24);
        word2 = load<U32>(frame, 28);
        word0 = indirect412((arg1 + 8u), word1, word2);
        goto done2;
    }
    word0 = load<U32>(arg2, 8);
    value4 = load<U64>(word0, 0);
    if ((value4 & 18446744069414584320ull) != 12884901888ull) goto done4;
    if (comparebytes(U32(value4), 365526u, 3u)) goto done4;
    word0 = indirect412((arg1 + 8u), U32(value3), (U32((value3 >> (32ull & 63)))));
    goto done2;
done4:;
    recordwriters381(365450u, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 5346
void buffers5346(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F64 value9 = 0, value10 = 0, value11 = 0, decimal2;
    frame = clientmem::pushframe(528);
    arg2 = load<U32>(arg2, 0);
    word0 = load<U32>(arg2, 20);
    value9 = load<F64>(word0, 0);
    value3 = load<U32>(arg2, 16);
    value10 = load<F64>(value3, 8);
    value11 = load<F64>(value3, 0);
    word0 = copymemory((frame + 264u), arg3, 264u);
    value3 = load<U32>(frame, 264);
    if (S32(value3) <= 0) goto done2;
    value9 = F64(F32(value9));
    value10 = F64((-F32(value10)));
    value11 = F64((-F32(value11)));
    arg3 = 0u;
    if (value3 != 1u) {
        value6 = value3 & 1u;
        value7 = value3 & 4294967294u;
        value5 = frame + 272u;
        do {
            value8 = arg3 << 4;
            value3 = value5 + value8;
            store<F64>(value3, 8, ((load<F64>(value3, 8) + value10) * value9));
            store<F64>(value3, 0, ((load<F64>(value3, 0) + value11) * value9));
            value3 = value5 + (value8 | 16u);
            store<F64>(value3, 8, ((load<F64>(value3, 8) + value10) * value9));
            store<F64>(value3, 0, ((load<F64>(value3, 0) + value11) * value9));
            arg3 = arg3 + 2u;
            word0 = arg3;
        } while (word0 != value7);
        if (!value6) goto done2;
    }
    arg3 = (frame + 264u) + (arg3 << 4);
    store<F64>((arg3 + 16u), 0u, ((load<F64>(arg3, 16) + value10) * value9));
    store<F64>(arg3, 8, ((load<F64>(arg3, 8) + value11) * value9));
done2:;
    arg3 = copymemory(frame, (frame + 264u), 264u);
    word0 = arg1;
    word1 = load<U32>(arg2, 24);
    arg1 = load<U32>(arg2, 28);
    decimal2 = F64(load<F32>(arg1, 0));
    buffers2373(word0, word1, decimal2, F64(load<F32>(arg1, 4)), arg3, 3u);
    clientmem::popframe(arg3, 528);
}

// 原函式 5382
void buffers5382(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0;
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    value3 = arg1 + 48u;
    value6 = load<U64>(arg2, 0);
    arg2 = U32(value6);
    value2 = textview{arg1, 48}.size(value4);
    word0 = value2;
    value5 = U32((value6 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done2;
        word0 = load<U32>(value3, 0);
        if (!(comparebytes((value4 ? word0 : value3), arg2, value2))) goto done2;
    }
    if (load<U8>(arg1, 32)) {
        store<U8>(arg1, 32, 0u);
    }
    if (load<U8>(arg1, 44)) {
        store<U8>(arg1, 44, 0u);
    }
    assigntextbytes(value3, arg2, value5);
done2:;
}

// 原函式 5386
void buffers5386(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0;
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    value3 = arg1 + 144u;
    value6 = load<U64>(arg2, 0);
    arg2 = U32(value6);
    value2 = textview{arg1, 144}.size(value4);
    word0 = value2;
    value5 = U32((value6 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value2) goto done2;
        word0 = load<U32>(value3, 0);
        if (!(comparebytes((value4 ? word0 : value3), arg2, value2))) goto done2;
    }
    if (load<U8>(arg1, 128)) {
        store<U8>(arg1, 128, 0u);
    }
    if (load<U8>(arg1, 140)) {
        store<U8>(arg1, 140, 0u);
    }
    assigntextbytes(value3, arg2, value5);
done2:;
}

// 原函式 7248
void buffers7248(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    arg1 = clientmem::pushframe(656);
    savecanvas(load<U32>(arg2, 228));
    value16 = copymemory(((arg1 + 464u) | 4u), arg2, 184u);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value3 = load<F32>(arg2, 12);
    value5 = value8 + ((value4 * 0.0f) + (value3 * 0.0f));
    store<F32>(arg2, 20, value5);
    value10 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    value9 = value10 + ((value6 * 0.0f) + (value7 * 0.0f));
    store<F32>(arg2, 16, value9);
    value11 = value8 * 0.0f;
    value8 = value11 + ((value4 * (-1.2246469e-16f)) - value3);
    store<F32>(arg2, 12, value8);
    value12 = value10 * 0.0f;
    value10 = value12 + ((value6 * (-1.2246469e-16f)) - value7);
    store<F32>(arg2, 8, value10);
    value4 = value11 + ((value3 * 1.2246469e-16f) - value4);
    store<F32>(arg2, 4, value4);
    value3 = value12 + ((value7 * 1.2246469e-16f) - value6);
    store<F32>(arg2, 0, value3);
    if (!load<U8>(arg3, 12)) goto done2;
    if (U32(load<U8>(arg3, 15)) < 2u) goto done2;
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value5 + ((value4 * 0.0f) + (value8 * 0.0f))));
    store<F32>(arg2, 16, (value9 + ((value3 * 0.0f) + (value10 * 0.0f))));
    value5 = value5 * 0.0f;
    value6 = value8 * 0.7071067690849304f;
    store<F32>(arg2, 12, (value5 + ((value4 * -0.7071067690849304f) + value6)));
    value7 = value9 * 0.0f;
    value9 = value10 * 0.7071067690849304f;
    store<F32>(arg2, 8, (value7 + ((value3 * -0.7071067690849304f) + value9)));
    store<F32>(arg2, 4, (value5 + ((value4 * 0.7071067690849304f) + value6)));
    store<F32>(arg2, 0, (value7 + ((value3 * 0.7071067690849304f) + value9)));
done2:;
    if (!(U32(load<U8>(6387048u, 0)) & 1u)) {
        value13 = arg1 + 32u;
        indirect410(value13, 347115u);
        owners629(6386620u, value13);
        owners443(value13);
        store<U8>(6387048u, 0, 1u);
    }
    if (!(U32(load<U8>(6387480u, 0)) & 1u)) {
        value13 = arg1 + 32u;
        browserhooks403(value13, 6386620u, 81.91999816894531f, 1u, 1u, 1.0f);
        owners629(6387052u, value13);
        owners443(value13);
        store<U8>(6387480u, 0, 1u);
    }
    value13 = U32(load<U8>(arg3, 9));
    value14 = U32(load<U8>(arg3, 10));
    value15 = U32(load<U8>(arg3, 11));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(arg2, 48, 1u);
    value4 = load<F32>(arg2, 20);
    value3 = load<F32>(arg2, 4);
    value5 = value3 * 0.0f;
    value6 = load<F32>(arg2, 12);
    value7 = value6 * 0.0f;
    value9 = value4 + (value5 + value7);
    value8 = value4 * 0.0f;
    value4 = value8 + ((value3 * 0.048828125f) + value7);
    value3 = value8 + (value5 + (value6 * 0.048828125f));
    store<F32>(arg2, 20, (value9 + ((value4 * -256.0f) + (value3 * -256.0f))));
    value5 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg2, 8);
    value10 = value8 * 0.0f;
    value11 = value5 + (value7 + value10);
    value12 = value5 * 0.0f;
    value5 = value12 + ((value6 * 0.048828125f) + value10);
    value6 = value12 + (value7 + (value8 * 0.048828125f));
    store<F32>(arg2, 16, (value11 + ((value5 * -256.0f) + (value6 * -256.0f))));
    value7 = value9 * 0.0f;
    store<F32>(arg2, 12, (value7 + ((value4 * 0.0f) + value3)));
    value9 = value11 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value5 * 0.0f) + value6)));
    store<F32>(arg2, 4, (value7 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value5 + (value6 * 0.0f))));
    word0 = arg1;
    value4 = 1.0f - (F32((F64(value15) / 255.0)));
    value5 = F32((F64(value14) / 255.0));
    value3 = ((value4 * 0.2078431397676468f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done5;
    }
    word1 = 0u;
done5:;
    value14 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value6 = F32((F64(value13) / 255.0));
    value3 = ((value4 * 0.4274509847164154f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done7;
    }
    word1 = 0u;
done7:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value7 = F32((F64(arg3) / 255.0));
    value3 = ((value4 * 0.5333333611488342f) + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word1 = 0u;
done9:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, value14);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    value3 = ((value4 * 0.25882354378700256f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word0 = 0u;
done11:;
    arg3 = word0;
    value3 = ((value4 * 0.5254902243614197f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done13;
    }
    word0 = 0u;
done13:;
    value13 = word0;
    value4 = ((value4 * 0.658823549747467f) + value7) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done15;
    }
    word0 = 0u;
done15:;
    value14 = word0;
    value15 = owners382(6387052u);
    if (load<U32>(value15, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value15, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6387440u, 0)));
    }
    store<U8>(arg1, 10, arg3);
    store<U8>(arg1, 17, value13);
    store<U8>(arg1, 16, value14);
    store<U8>(arg1, 18, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    arg3 = owners382(6386620u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6387008u, 0)));
    }
    arg2 = copymemory(arg2, value16, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 656);
}

// 原函式 7266
void buffers7266(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, real1;
    frame = clientmem::pushframe(208);
    savecanvas(load<U32>(arg2, 228));
    value4 = copymemory(((frame + 16u) | 4u), arg2, 184u);
    word0 = arg2;
    if (!load<U8>(arg3, 12)) {
        store<U32>(frame, 0, 0u);
        store<U32>(frame, 8, 0u);
        store<U16>(frame, 4, 0u);
        goto done3;
    }
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 0);
    value8 = value7 * 0.0f;
    value9 = load<F32>(arg2, 8);
    value10 = value9 * 0.0f;
    store<F32>(arg2, 16, (value6 + (value8 + value10)));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + (value8 + (value9 * 0.5f))));
    store<F32>(arg2, 0, (value6 + ((value7 * 0.5f) + value10)));
    value6 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value8 = value7 * 0.0f;
    value9 = load<F32>(arg2, 12);
    value10 = value9 * 0.0f;
    store<F32>(arg2, 20, (value6 + (value8 + value10)));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value8 + (value9 * 0.5f))));
    store<F32>(arg2, 4, (value6 + ((value7 * 0.5f) + value10)));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    rectpath(load<U32>(arg2, 228), -40.0f, -40.0f, 80.0f, 80.0f);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 25.0f, 0.0f, 6.2831854820251465f, 1u);
    clippath(load<U32>(arg2, 228));
    value5 = U32(load<U8>(arg3, 12));
    store<U32>(frame, 0, 0u);
    store<U32>(frame, 8, 0u);
    store<U16>(frame, 4, 0u);
    real1 = 0.0f;
    if (!value5) {
    done3:;
        real1 = load<F32>(arg3, 0);
    }
    paths1318(word0, real1, (arg1 + 32u), frame);
    arg1 = copymemory(arg2, value4, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 208);
}

// 原函式 7358
void buffers7358(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(272);
    value3 = load<U32>(arg1, 0);
    word0 = copymemory((frame + 8u), arg2, 264u);
    value4 = load<U32>(value3, 20);
    if (load<U32>(frame, 8)) {
        arg2 = 0u;
        do {
            arg1 = (frame + 8u) + (arg2 << 4);
            mathusers2513(load<U32>(value3, 16), (arg1 + 8u), (arg1 + 16u), (arg1 + 136u), (arg1 + 144u));
            ++arg2;
            word0 = arg2;
        } while (word0 < load<U32>(frame, 8));
    }
    owners2512((value4 + 248u), (frame + 8u));
    clientmem::popframe(frame, 272);
}

// 原函式 7383
void buffers7383(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 frame = 0, value14 = 0, word0, word1;
    frame = clientmem::pushframe(208);
    value2 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value4 = load<F32>(arg1, 20);
    value5 = load<F32>(arg1, 4);
    value3 = value5 * 0.0f;
    value6 = load<F32>(arg1, 12);
    value7 = value6 * 0.0f;
    store<F32>(arg1, 20, (value4 + (value3 + value7)));
    value8 = load<F32>(arg1, 16);
    value9 = load<F32>(arg1, 0);
    value10 = value9 * 0.0f;
    value11 = load<F32>(arg1, 8);
    value12 = value11 * 0.0f;
    store<F32>(arg1, 16, (value8 + (value10 + value12)));
    value4 = value4 * 0.0f;
    value2 = (value2 * 40.0f) / 60.0f;
    store<F32>(arg1, 12, (value4 + (value3 + (value6 * value2))));
    value3 = value8 * 0.0f;
    store<F32>(arg1, 8, (value3 + (value10 + (value2 * value11))));
    store<F32>(arg1, 4, (value4 + ((value5 * value2) + value7)));
    store<F32>(arg1, 0, (value3 + ((value9 * value2) + value12)));
    store<U8>(frame, 6, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(arg1, (frame + 4u));
    savecanvas(load<U32>(arg1, 228));
    arg2 = copymemory(((frame + 16u) | 4u), arg1, 184u);
    store<U8>(arg1, 48, 1u);
    value2 = load<F32>(arg1, 20);
    value4 = load<F32>(arg1, 4);
    value5 = value4 * 0.0f;
    value3 = load<F32>(arg1, 12);
    value6 = value3 * 0.0f;
    value7 = value2 + (value5 + value6);
    value8 = value2 * 0.0f;
    value2 = value8 + ((value4 * 0.00040360010461881757f) + value6);
    value4 = value8 + (value5 + (value3 * 0.00040360010461881757f));
    store<F32>(arg1, 20, (value7 + ((value2 * -1047.25f) + (value4 * -1238.8499755859375f))));
    value5 = load<F32>(arg1, 16);
    value3 = load<F32>(arg1, 0);
    value6 = value3 * 0.0f;
    value8 = load<F32>(arg1, 8);
    value9 = value8 * 0.0f;
    value10 = value5 + (value6 + value9);
    value11 = value5 * 0.0f;
    value5 = value11 + ((value3 * 0.00040360010461881757f) + value9);
    value3 = value11 + (value6 + (value8 * 0.00040360010461881757f));
    store<F32>(arg1, 16, (value10 + ((value5 * -1047.25f) + (value3 * -1238.8499755859375f))));
    value6 = value7 * 0.0f;
    store<F32>(arg1, 12, (value6 + ((value2 * 0.0f) + value4)));
    value7 = value10 * 0.0f;
    store<F32>(arg1, 8, (value7 + ((value5 * 0.0f) + value3)));
    store<F32>(arg1, 4, (value6 + (value2 + (value4 * 0.0f))));
    store<F32>(arg1, 0, (value7 + (value5 + (value3 * 0.0f))));
    if (!load<U8>(5448848u, 0)) {
        indirect410(5448420u, 359478u);
        store<U8>(5448848u, 0, 1u);
    }
    value14 = owners382(5448420u);
    if (load<U32>(value14, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(value14, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5448808u, 0)));
    }
    arg1 = copymemory(arg1, arg2, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 208);
}

// 原函式 7404
void buffers7404(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 16, 1064926159u);
    store<U64>(arg1, 8, 1045708621ull);
    store<U64>(arg1, 0, 3193192269ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U64>(arg1, 104, 4583115214141474257ull);
    store<U32>(arg1, 100, 1u);
}

// 原函式 7409
void buffers7409(U32 arg1, U32 arg2) {
    U32 word0, word1;
    word1 = (load<U32>(arg2, 8) * 112u) + 4433408u;
    word0 = copymemory(arg1, word1, 112u);
}

// 原函式 7474
void buffers7474(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 16, 1062920520u);
    store<U64>(arg1, 8, 1052770304ull);
    store<U64>(arg1, 0, 3197401826ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U64>(arg1, 104, 4579009573299253412ull);
    store<U32>(arg1, 100, 1u);
}

// 原函式 7501
void buffers7501(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 16, 1060320051u);
    store<U64>(arg1, 8, 1056293519ull);
    store<U64>(arg1, 0, 3203777167ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U64>(arg1, 104, 4569737370266962493ull);
    store<U32>(arg1, 100, 1u);
}

// 原函式 7571
void buffers7571(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 16, 1061997773u);
    store<U64>(arg1, 8, 4489188109421903872ull);
    store<U64>(arg1, 0, 13712560146276679680ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U64>(arg1, 104, 4564400817565597696ull);
    store<U32>(arg1, 100, 1u);
}

// 原函式 7653
void buffers7653(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, real0;
    U32 word0;
    if (U32(load<U8>(arg2, 4)) == 67u) {
        word0 = fillmemory(arg1, 0u, 104u);
        value2 = 1.0f;
        real0 = 1.0f;
        goto done2;
    }
    store<U32>(arg1, 16, 1062626918u);
    store<U64>(arg1, 8, 1048576000ull);
    store<U64>(arg1, 0, 3196059648ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U32>(arg1, 100, 1u);
    value2 = 0.9680438041687012f;
    real0 = 1.0875f;
done2:;
    value3 = real0;
    store<F32>(arg1, 108, value2);
    store<F32>(arg1, 104, value3);
}

// 原函式 7658
void buffers7658(U32 arg1, U32 arg2) {
    U32 word0;
    store<U32>(arg1, 16, 1063004406u);
    store<U64>(arg1, 8, 1051847557ull);
    store<U64>(arg1, 0, 3199331205ull);
    word0 = fillmemory((arg1 + 20u), 0u, 80u);
    store<U64>(arg1, 104, 4579986575279689564ull);
    store<U32>(arg1, 100, 1u);
}

// 原函式 7672
void buffers7672(U32 arg1, U32 arg2) {
    switch ((U32(load<U8>(arg2, 4)) - 5u)) {
        case 0: goto done4;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done3;
        case 4: goto done2;
        case 5: goto done2;
        case 6: goto done2;
        case 7: goto done2;
        case 8: goto done2;
        case 9: goto done2;
        case 10: goto done2;
        case 11: goto done2;
        case 12: goto done2;
        case 13: goto done2;
        case 14: goto done2;
        case 15: goto done2;
        case 16: goto done2;
        case 17: goto done2;
        case 18: goto done2;
        case 19: goto done2;
        case 20: goto done2;
        case 21: goto done2;
        case 22: goto done2;
        case 23: goto done2;
        case 24: goto done2;
        case 25: goto done2;
        case 26: goto done2;
        case 27: goto done2;
        case 28: goto done2;
        case 29: goto done2;
        case 30: goto done2;
        case 31: goto done2;
        case 32: goto done4;
        case 33: goto done2;
        case 34: goto done3;
        case 35: goto done2;
        case 36: goto done2;
        case 37: goto done2;
        case 38: goto done2;
        case 39: goto done2;
        case 40: goto done4;
        case 41: goto done2;
        case 42: goto done2;
        case 43: goto done3;
        default: goto done2;
    }
done4:;
    arg1 = fillmemory(arg1, 0u, 104u);
    store<U32>(arg1, 104, 1065353216u);
    store<F32>(arg1, 108, 1.0f);
    return;
done3:;
    store<U64>(arg1, 20, 0ull);
    store<U32>(arg1, 16, 1062626918u);
    store<U64>(arg1, 8, 3206545408ull);
    store<U64>(arg1, 0, 3206545408ull);
    store<U64>(arg1, 60, 0ull);
    store<U64>(arg1, 100, 4592320539170701315ull);
    store<U64>(arg1, 28, 0ull);
    store<U64>(arg1, 52, 4547734904577720320ull);
    store<U64>(arg1, 44, 4548635623644200960ull);
    store<U64>(arg1, 36, 4548635624704730726ull);
    store<U64>(arg1, 68, 0ull);
    store<U64>(arg1, 76, 0ull);
    store<U64>(arg1, 84, 0ull);
    store<U64>(arg1, 92, 0ull);
    store<F32>(arg1, 108, 1.1021400690078735f);
    return;
done2:;
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 16, 4525216907500768461ull);
    store<U64>(arg1, 8, 3201092813ull);
    store<U64>(arg1, 0, 3201092813ull);
    store<U64>(arg1, 100, 4585565139729645570ull);
    store<U64>(arg1, 32, 4566650022153682944ull);
    store<U64>(arg1, 24, 4525216906440867840ull);
    store<U64>(arg1, 48, 0ull);
    store<U64>(arg1, 56, 0ull);
    store<U64>((arg1 + 64u), 0u, 0ull);
    store<U64>(arg1, 72, 0ull);
    store<U64>(arg1, 80, 0ull);
    store<U64>(arg1, 88, 0ull);
    store<U32>(arg1, 96, 0u);
    store<F32>(arg1, 108, 1.0012140274047852f);
}

// 原函式 7749
void buffers7749(U32 arg1, U32 arg2) {
    store<U64>(fillmemory(arg1, 0u, 104u), 104u, 4575657222473777152ull);
}

// 原函式 7811
void buffers7811(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 real2, real3;
    frame = clientmem::pushframe(368);
    savecanvas(load<U32>(arg2, 228));
    const U32 copydest = copymemory(((frame + 176u) | 4u), arg2, 184u);
    value4 = load<F32>(arg1, 24);
    value5 = load<F32>(arg1, 20);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value6 + ((value5 * value8) + (value4 * value9))));
    value7 = load<F32>(arg2, 16);
    real2 = value5;
    value5 = load<F32>(arg2, 0);
    real3 = value4;
    value4 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((real2 * value5) + (real3 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 12, (value6 + (value9 + (value8 * 0.0f))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + (value4 + (value5 * 0.0f))));
    store<F32>(arg2, 4, (value6 + (value8 + (value9 * 0.0f))));
    store<F32>(arg2, 0, (value7 + (value5 + (value4 * 0.0f))));
    store<U64>(frame, 96, 0ull);
    store<U64>(frame, 88, 0ull);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 72, 0ull);
    store<U64>((frame + 64u), 0u, 0ull);
    store<U64>(frame, 56, 0ull);
    store<U8>(frame, 160, 0u);
    store<U64>(frame, 48, 0ull);
    store<U32>(frame, 168, 0u);
    store<U8>(frame, 112, 0u);
    store<U8>(frame, 104, 1u);
    store<U16>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    store<U32>(frame, 36, 0u);
    store<U64>(frame, 28, 4294967296ull);
    store<U64>(frame, 8, 4740038607807447040ull);
    store<U8>(frame, 40, 1u);
    store<U8>(frame, 21, 1u);
    store<U32>(frame, 80, 3215353446u);
    store<U32>(frame, 72, 3231711232u);
    paths616(arg2, (frame + 48u), (frame + 8u));
    arg1 = copymemory(arg2, copydest, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 368);
}

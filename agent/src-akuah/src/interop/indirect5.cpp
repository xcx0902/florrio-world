#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 2256
void indirect2256(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum4;
    F32 maximum6;
    F32 maximum8;
    F32 maximum10;
    F32 maximum12;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 maximum3;
    F32 maximum5;
    F32 maximum7;
    F32 maximum9;
    F32 maximum11;
    F32 value19 = 0, real0;
    frame = clientmem::pushframe(48);
    value6 = arg2 + 8008u;
    if (load<U8>(arg2, 8352)) goto done2;
    value8 = load<F32>(arg3, 12);
    value17 = load<F32>(arg3, 8);
    value9 = load<F32>(arg3, 4);
    value19 = load<F32>(arg3, 0);
    value7 = load<F32>(arg2, 7972);
    real0 = value7;
    if (F64(real0) < 0.0001) goto done3;
    arg3 = load<U16>(arg2, 7968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 30, arg3);
    value13 = value7 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 30u)))) <= 0) goto done3;
    arg3 = load<U16>(arg2, 7968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 28, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 28u));
done3:;
    value7 = load<F32>(arg2, 6972);
    real0 = value7;
    if (F64(real0) < 0.0001) goto done4;
    arg3 = load<U16>(arg2, 6968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 26, arg3);
    value12 = value7 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 26u)))) <= 0) goto done4;
    arg3 = load<U16>(arg2, 6968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 24, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 24u));
done4:;
    value7 = load<F32>(arg2, 5972);
    real0 = value7;
    if (F64(real0) < 0.0001) goto done5;
    arg3 = load<U16>(arg2, 5968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 22, arg3);
    value15 = value7 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 22u)))) <= 0) goto done5;
    arg3 = load<U16>(arg2, 5968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 20, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 20u));
done5:;
    value7 = load<F32>(arg2, 4972);
    real0 = value7;
    if (F64(real0) < 0.0001) goto done6;
    arg3 = load<U16>(arg2, 4968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 18, arg3);
    value14 = value7 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 18u)))) <= 0) goto done6;
    arg3 = load<U16>(arg2, 4968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 16, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 16u));
done6:;
    value7 = 0.0f;
    value11 = load<F32>(arg2, 3972);
    real0 = value11;
    if (F64(real0) < 0.0001) goto done7;
    arg3 = load<U16>(arg2, 3968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 14, arg3);
    value10 = value11 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 14u)))) <= 0) goto done7;
    arg3 = load<U16>(arg2, 3968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 12, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 12u));
done7:;
    value11 = load<F32>(arg2, 2972);
    real0 = value11;
    if (F64(real0) < 0.0001) goto done8;
    arg3 = load<U16>(arg2, 2968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 10, arg3);
    value7 = value11 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 10u)))) <= 0) goto done8;
    arg3 = load<U16>(arg2, 2968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 8, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 8u));
done8:;
    value11 = 0.0f;
    value18 = load<F32>(arg2, 1972);
    if (F64(value18) < 0.0001) goto done9;
    arg3 = load<U16>(arg2, 1968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg3);
    value16 = value18 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 6u)))) <= 0) goto done9;
    arg3 = load<U16>(arg2, 1968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 4, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 4u));
done9:;
    value18 = load<F32>(arg2, 972);
    if (F64(value18) < 0.0001) goto done10;
    arg3 = load<U16>(arg2, 968);
    store<U16>(frame, 40, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 2, arg3);
    value11 = value18 * 70.0f;
    if (S32((reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, (frame + 2u)))) <= 0) goto done10;
    arg3 = load<U16>(arg2, 968);
    store<U16>(frame, 32, arg3);
    value4 = load<U32>(4643872u, 0);
    word0 = load<U32>(value4, 0);
    value5 = load<U32>(word0, 16);
    store<U16>(frame, 0, arg3);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(value5)(value4, frame);
done10:;
    store<U64>(arg2, 8344, 4795207704359206912ull);
    store<F32>(arg2, 8324, value8);
    store<F32>(arg2, 8316, value9);
    store<U64>(arg2, 8304, 4795207704359206912ull);
    store<F32>(arg2, 8284, value8);
    store<F32>(arg2, 8276, value9);
    store<U64>(arg2, 8264, 4795207704359206912ull);
    store<F32>(arg2, 8244, value8);
    store<F32>(arg2, 8236, value9);
    store<U64>(arg2, 8224, 4795207704359206912ull);
    store<F32>(arg2, 8204, value8);
    store<F32>(arg2, 8196, value9);
    store<U64>(arg2, 8184, 4795207704359206912ull);
    store<F32>(arg2, 8164, value8);
    store<F32>(arg2, 8156, value9);
    store<U64>(arg2, 8144, 4795207704359206912ull);
    store<F32>(arg2, 8124, value8);
    store<F32>(arg2, 8116, value9);
    store<U64>(arg2, 8104, 4795207704359206912ull);
    store<F32>(arg2, 8084, value8);
    store<F32>(arg2, 8076, value9);
    store<U64>(arg2, 8064, 4795207704359206912ull);
    store<F32>(arg2, 8044, value8);
    store<F32>(arg2, 8040, value17);
    store<F32>(arg2, 8036, value9);
    store<F32>(arg2, 8032, value19);
    store<U64>(arg2, 8024, 4795207704384372736ull);
    value11 = U32(value11 > 70.0f) ? value11 : 70.0f;
    store<F32>(arg2, 8340, value11);
    store<F32>(arg2, 8336, value11);
    store<F32>(arg2, 8332, value11);
    store<F32>(arg2, 8328, value11);
    value8 = U32(value16 > 70.0f) ? value16 : 70.0f;
    store<F32>(arg2, 8300, value8);
    store<F32>(arg2, 8296, value8);
    store<F32>(arg2, 8292, value8);
    store<F32>(arg2, 8288, value8);
    value9 = U32(value7 > 70.0f) ? value7 : 70.0f;
    store<F32>(arg2, 8260, value9);
    store<F32>(arg2, 8256, value9);
    store<F32>(arg2, 8252, value9);
    store<F32>(arg2, 8248, value9);
    value7 = U32(value10 > 70.0f) ? value10 : 70.0f;
    store<F32>(arg2, 8220, value7);
    store<F32>(arg2, 8216, value7);
    store<F32>(arg2, 8212, value7);
    store<F32>(arg2, 8208, value7);
    value14 = U32(value14 > 70.0f) ? value14 : 70.0f;
    store<F32>(arg2, 8180, value14);
    store<F32>(arg2, 8176, value14);
    store<F32>(arg2, 8172, value14);
    store<F32>(arg2, 8168, value14);
    value15 = U32(value15 > 70.0f) ? value15 : 70.0f;
    store<F32>(arg2, 8140, value15);
    store<F32>(arg2, 8136, value15);
    store<F32>(arg2, 8132, value15);
    store<F32>(arg2, 8128, value15);
    value12 = U32(value12 > 70.0f) ? value12 : 70.0f;
    store<F32>(arg2, 8100, value12);
    store<F32>(arg2, 8096, value12);
    store<F32>(arg2, 8092, value12);
    store<F32>(arg2, 8088, value12);
    maximum = __builtin_wasm_max_f32((value17 + -70.0f), 0.0f);
    store<F32>(arg2, 8080, maximum);
    value13 = U32(value13 > 70.0f) ? value13 : 70.0f;
    store<F32>(arg2, 8060, value13);
    store<F32>(arg2, 8056, value13);
    store<F32>(arg2, 8052, value13);
    store<F32>(arg2, 8048, value13);
    maximum2 = __builtin_wasm_max_f32((maximum + -70.0f), 0.0f);
    store<F32>(arg2, 8120, maximum2);
    maximum3 = __builtin_wasm_max_f32((value19 - value13), 0.0f);
    store<F32>(arg2, 8072, maximum3);
    maximum4 = __builtin_wasm_max_f32((maximum2 + -70.0f), 0.0f);
    store<F32>(arg2, 8160, maximum4);
    maximum5 = __builtin_wasm_max_f32((maximum3 - value12), 0.0f);
    store<F32>(arg2, 8112, maximum5);
    maximum6 = __builtin_wasm_max_f32((maximum4 + -70.0f), 0.0f);
    store<F32>(arg2, 8200, maximum6);
    maximum7 = __builtin_wasm_max_f32((maximum5 - value15), 0.0f);
    store<F32>(arg2, 8152, maximum7);
    maximum8 = __builtin_wasm_max_f32((maximum6 + -70.0f), 0.0f);
    store<F32>(arg2, 8240, maximum8);
    maximum9 = __builtin_wasm_max_f32((maximum7 - value14), 0.0f);
    store<F32>(arg2, 8192, maximum9);
    value17 = (((((((value13 + 0.0f) + value12) + value15) + value14) + value7) + value9) + value8) + value11;
    store<F32>(arg2, 8016, value17);
    store<F32>(arg2, 8008, value17);
    maximum10 = __builtin_wasm_max_f32((maximum8 + -70.0f), 0.0f);
    store<F32>(arg2, 8280, maximum10);
    maximum11 = __builtin_wasm_max_f32((maximum9 - value7), 0.0f);
    store<F32>(arg2, 8232, maximum11);
    store<F32>(arg2, 8320, (__builtin_wasm_max_f32((maximum10 + -70.0f), 0.0f)));
    maximum12 = __builtin_wasm_max_f32((maximum11 - value9), 0.0f);
    store<F32>(arg2, 8272, maximum12);
    store<F32>(arg2, 8312, (__builtin_wasm_max_f32((maximum12 - value8), 0.0f)));
    value13 = U32(value13 > 0.0f) ? value13 : 0.0f;
    value12 = U32(value12 > value13) ? value12 : value13;
    value15 = U32(value12 < value15) ? value15 : value12;
    value14 = U32(value14 > value15) ? value14 : value15;
    value7 = U32(value7 > value14) ? value7 : value14;
    value9 = U32(value7 < value9) ? value9 : value7;
    value8 = U32(value8 > value9) ? value8 : value9;
    value8 = U32(value8 < value11) ? value11 : value8;
    store<F32>(arg2, 8020, value8);
    store<F32>(arg2, 8012, value8);
    if (load<U8>(arg2, 8352)) goto done2;
    store<U8>(arg2, 8352, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value6, 0));
    store<U64>(arg1, 16, load<U64>(value6, 16));
    store<U64>(arg1, 8, load<U64>(value6, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 2267
void indirect2267(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, real1;
    U64 value17 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(arg2, 120)) goto done2;
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg3, 8));
    store<U64>(frame, 56, load<U64>(arg3, 0));
    store<U64>(frame, 48, load<U64>(arg3, 8));
    store<U64>(frame, 40, load<U64>(arg3, 0));
    value5 = frame + 88u;
    word0 = value5;
    arg3 = load<U32>(4643872u, 0);
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 44);
    arg3 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
    word1 = arg3;
    word2 = frame + 56u;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value8 = load<F32>(value4, 0);
    store<F32>(frame, 104, value8);
    value7 = load<F32>(frame, 96);
    value6 = load<F32>(frame, 56);
    value10 = U32(value6 < value7) ? value7 : value6;
    store<F32>(frame, 96, value10);
    store<U64>(frame, 32, load<U64>(frame, 104));
    store<U64>(frame, 24, load<U64>(frame, 96));
    store<F32>(frame, 88, value6);
    store<U64>(frame, 16, load<U64>(frame, 88));
    real1 = load<F32>(frame, 60);
    value11 = load<F32>(frame, 92);
    value7 = __builtin_wasm_max_f32((real1 - value11), 0.0f);
    store<F32>(frame, 60, value7);
    real1 = load<F32>(frame, 68);
    value12 = load<F32>(frame, 108);
    value9 = __builtin_wasm_max_f32((real1 - value12), 0.0f);
    store<F32>(frame, 68, value9);
    value13 = load<F32>(frame, 100);
    store<U64>(frame, 8, load<U64>(value4, 0));
    store<U64>(frame, 0, load<U64>(frame, 56));
    arg3 = load<U32>(arg2, 4);
    store<F32>(frame, 84, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<F32>(frame, 80, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<F32>(frame, 72, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    recordwriters1222(value5, (arg3 + 8u), (frame + 72u));
    value14 = load<F32>(frame, 96);
    value15 = load<F32>(frame, 92);
    value16 = load<F32>(frame, 100);
    value9 = load<F32>(value4, 0);
    value7 = load<F32>(frame, 56);
    real1 = value12 + 0.0f;
    value12 = load<F32>(frame, 108) + 20.0f;
    store<F32>(arg2, 36, (real1 + value12));
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(arg2, 32, (U32(value8 < value9) ? value9 : value8));
    value8 = value16 + 20.0f;
    store<F32>(arg2, 28, ((value13 + 0.0f) + value8));
    real1 = value11 + 0.0f;
    value11 = value15 + 20.0f;
    store<F32>(arg2, 20, (real1 + value11));
    value6 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(arg2, 16, (U32(value6 < value7) ? value7 : value6));
    value6 = value14 + 20.0f;
    value6 = U32(value6 > value7) ? value6 : value7;
    value10 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(arg2, 24, (U32(value6 > value10) ? value6 : value10));
    store<U64>(arg2, 48, load<U64>(frame, 48));
    store<U64>(arg2, 40, load<U64>(frame, 40));
    store<U64>(arg2, 56, load<U64>(frame, 16));
    store<U64>((arg2 + 64u), 0u, load<U64>(frame, 24));
    store<U64>(arg2, 72, load<U64>(frame, 32));
    arg3 = U32(load<U8>(arg2, 120));
    store<U64>(arg2, 80, load<U64>(frame, 0));
    value17 = load<U64>(frame, 8);
    store<F32>(arg2, 112, value9);
    store<F32>(arg2, 96, value7);
    store<F32>(arg2, 100, value11);
    store<F32>(arg2, 104, value6);
    store<F32>(arg2, 108, value8);
    store<U64>(arg2, 88, value17);
    store<F32>(arg2, 116, value12);
    if (arg3) goto done2;
    store<U8>(arg2, 120, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 16));
    store<U64>(arg1, 16, load<U64>(arg2, 32));
    store<U64>(arg1, 8, load<U64>(arg2, 24));
    clientmem::popframe(frame, 112);
}

// 原函式 2269
void indirect2269(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1;
    frame = clientmem::pushframe(128);
    if (load<U8>(4647996u, 0)) goto done2;
    value4 = load<U32>(4647880u, 0);
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    store<U64>(frame, 96, load<U64>(arg2, 8));
    store<U64>(frame, 88, load<U64>(arg2, 0));
    value8 = load<F32>(frame, 68);
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    real1 = load<F32>(value3, 0) + -20.0f;
    store<F32>(frame, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value9 = load<F32>(frame, 60);
    store<F32>(frame, 4, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    real1 = load<F32>(frame, 56) + -20.0f;
    store<F32>(frame, 0, __builtin_wasm_max_f32(real1, 0.0f));
    recordwriters1511((frame + 104u), (value4 + 8u), frame);
    real1 = value8;
    value8 = load<F32>(frame, 124) + 20.0f;
    store<F32>(frame, 68, (__builtin_wasm_max_f32((real1 - value8), 0.0f)));
    store<U64>(frame, 80, load<U64>(value3, 0));
    real1 = value9;
    value9 = load<F32>(frame, 108) + 20.0f;
    store<F32>(frame, 60, (__builtin_wasm_max_f32((real1 - value9), 0.0f)));
    store<U64>(frame, 72, load<U64>(frame, 56));
    value10 = load<F32>(frame, 120);
    value11 = load<F32>(frame, 116);
    value5 = load<F32>(frame, 112);
    value13 = load<F32>(frame, 104);
    arg2 = load<U32>(4643872u, 0);
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 56);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(word0))) {
        arg2 = 6485408u;
        if (load<U8>(6485548u, 0)) goto done3;
        store<U32>(6485436u, 0, 1u);
        store<U32>(6485428u, 0, 4645016u);
        store<U32>(6485408u, 0, 4553876u);
        store<U64>(6485420u, 0, 19950161744625664ull);
        store<U8>(6485544u, 0, 0u);
        store<U8>(6485440u, 0, 0u);
        value3 = 6485548u;
        word0 = 6485408u;
        goto done4;
    }
    arg2 = 6485552u;
    if (load<U8>(6485560u, 0)) goto done3;
    store<U32>(6485552u, 0, 4553904u);
    value3 = 6485560u;
    word0 = 6485552u;
done4:;
    arg2 = word0;
    store<U8>(value3, 0, 1u);
done3:;
    word0 = frame + 104u;
    word1 = arg2;
    word2 = frame + 56u;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U64>(frame, 16, load<U64>(frame, 120));
    store<U64>(frame, 8, load<U64>(frame, 112));
    store<U64>(frame, 48, load<U64>(frame, 96));
    store<U64>(frame, 32, load<U64>(frame, 80));
    store<U64>(frame, 0, load<U64>(frame, 104));
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<U64>(frame, 24, load<U64>(frame, 72));
    value6 = load<F32>(frame, 112);
    value7 = load<F32>(frame, 120);
    value12 = load<F32>(frame, 104);
    value14 = load<F32>(frame, 108);
    value15 = load<F32>(frame, 116);
    arg2 = U32(load<U8>(4647996u, 0));
    store<F32>(4647912u, 0, ((value8 + 0.0f) + load<F32>(frame, 124)));
    value10 = value10 + 20.0f;
    value16 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(4647908u, 0, (U32(value7 > value16) ? value7 : value16));
    value11 = value11 + 20.0f;
    store<F32>(4647904u, 0, (value15 + (value11 + 0.0f)));
    value7 = value5 + 20.0f;
    value5 = U32(value7 > 0.0f) ? value7 : 0.0f;
    store<F32>(4647900u, 0, (U32(value5 < value6) ? value6 : value5));
    store<F32>(4647896u, 0, (value14 + (value9 + 0.0f)));
    value6 = value13 + 20.0f;
    value5 = U32(value6 > 0.0f) ? value6 : 0.0f;
    store<F32>(4647892u, 0, (U32(value5 < value12) ? value12 : value5));
    store<U64>(4647924u, 0, load<U64>(frame, 48));
    store<U64>(4647916u, 0, load<U64>(frame, 40));
    store<F32>(4647952u, 0, value8);
    store<F32>(4647948u, 0, value10);
    store<F32>(4647944u, 0, value11);
    store<F32>(4647940u, 0, value7);
    store<F32>(4647936u, 0, value9);
    store<F32>(4647932u, 0, value6);
    store<U64>(4647964u, 0, load<U64>(frame, 32));
    store<U64>(4647956u, 0, load<U64>(frame, 24));
    store<U64>(4647988u, 0, load<U64>(frame, 16));
    store<U64>(4647980u, 0, load<U64>(frame, 8));
    store<U64>(4647972u, 0, load<U64>(frame, 0));
    if (arg2) goto done2;
    store<U8>(4647996u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(4647908u, 0));
    store<U64>(arg1, 8, load<U64>(4647900u, 0));
    store<U64>(arg1, 0, load<U64>(4647892u, 0));
    clientmem::popframe(frame, 128);
}

// 原函式 2276
void indirect2276(U32 arg1, U64 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 28);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U64)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 2277
void indirect2277(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(16);
    switch ((load<U32>(arg1, 104) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    store<U32>(arg1, 104, 2u);
    value3 = load<U32>(arg1, 24);
    if (!value3) goto done3;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 24);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    if (arg3) {
        if (load<U8>(arg2, 0)) goto done5;
        word0 = 1u;
        goto done6;
    }
    word0 = 0u;
done6:;
    value3 = word0;
    store<U8>(arg1, 132, 1u);
    if (arg3 <= value3) goto done5;
    value5 = load<S8>((arg2 + value3), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done7;
    value5 = value3 + 1u;
    if (value5 == arg3) goto done7;
    value3 = value3 | 2u;
    if (arg3 < value3) {
        value3 = value5;
        goto done8;
    }
    value4 = U32(load<U8>((arg2 + value5), 0u));
done8:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done7;
    if (arg3 == value3) goto done7;
    value4 = 0u;
    value5 = value3 + 1u;
    if (arg3 < value5) {
        value5 = value3;
        goto done10;
    }
    value4 = U32(load<U8>((arg2 + value3), 0u));
done10:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done7;
    if (arg3 == value5) goto done7;
    value3 = 0u;
    value4 = value5 + 1u;
    if (arg3 < value4) {
        value4 = value5;
        goto done12;
    }
    value3 = U32(load<U8>((arg2 + value5), 0u));
done12:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) goto done7;
    if (arg3 == value4) goto done7;
    value3 = 0u;
    if (arg3 >= (value4 + 1u)) {
        word0 = U32(load<U8>((arg2 + value4), 0u)) << 28;
        goto done14;
    }
    word0 = 0u;
done14:;
    value6 = word0 | value6;
done7:;
    if (value6 != 3u) goto done5;
    store<U8>(arg1, 133, 1u);
    if (S32(load<S8>(arg1, 131)) < 0) {
        store<U8>(load<U32>(arg1, 120), 0u, 0u);
        store<U32>(arg1, 124, 0u);
        goto done5;
    }
    store<U8>(arg1, 131, 0u);
    store<U8>(arg1, 120, 0u);
done5:;
    store<U8>(frame, 15, 0u);
    store<U32>(frame, 4, arg1);
    store<U32>(frame, 0, (frame + 15u));
    indirect1583(arg2, arg3, frame);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2279
void indirect2279(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word4, word5, word6;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value7 = load<U32>(value2, 4);
    value2 = load<U32>(value2, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word2 = value2;
    value2 = arg2 & 65535u;
    word6 = arg2;
    arg2 = value7 & 74u;
    word4 = U32(arg2 == 64u) ? value2 : U32(U32(arg2 == 8u) ? value2 : word6);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 16);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value5, word1, word2, value4, word4)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 2281
U32 indirect2281(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4427856u);
    value1 = load<U32>(input, 172);
    value2 = load<U32>(input, 164);
    if (value2) {
        value2 = value1 + (value2 * 12u);
        do {
            textview{value1}.release();
            value1 = value1 + 12u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 172);
    }
    store<U32>(input, 164, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 160);
    value2 = load<U32>(input, 152);
    if (value2) {
        value3 = value1 + (value2 << 2);
        do {
            value2 = load<U32>(value1, 0);
            store<U32>(value1, 0, 0u);
            if (value2) {
                freeblock(indirect681(value2));
            }
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 160);
    }
    store<U32>(input, 152, 0u);
    freeblock(value1);
    value1 = load<U32>(input, 148);
    value2 = load<U32>(input, 140);
    if (value2) {
        value3 = value1 + (value2 << 2);
        do {
            value2 = load<U32>(value1, 0);
            store<U32>(value1, 0, 0u);
            if (value2) {
                freeblock(indirect681(value2));
            }
            value1 = value1 + 4u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 148);
    }
    store<U32>(input, 140, 0u);
    freeblock(value1);
    textview{input, 120}.release();
    textview{input, 108}.release();
    store<U32>(input, 0, 4427896u);
    value2 = load<U32>(input, 96);
    word0 = value2;
    value1 = input + 80u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done14;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done14:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 72);
    word0 = value2;
    value1 = input + 56u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done17;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done17:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 48);
    word0 = value2;
    value1 = input + 32u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done20;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done20:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value2 = load<U32>(input, 24);
    word0 = value2;
    value1 = input + 8u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done23;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done23:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 2282
U32 indirect2282(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value1 = input + 29552u;
    value3 = input + 26912u;
    do {
        value2 = value1 - 12u;
        value4 = load<U32>(value2, 4);
        store<U32>(value4, 8, load<U32>(value2, 8));
        store<U32>(load<U32>(value2, 8), 4u, value4);
        value1 = value1 - 24u;
        value2 = load<U32>(value1, 4);
        store<U32>(value2, 8, load<U32>(value1, 8));
        store<U32>(load<U32>(value1, 8), 4u, value2);
    } while (value1 != value3);
    word0 = owners370((input + 26208u));
    word0 = browserhooks967((input + 25376u));
    value1 = load<U32>((input + 25368u), 0u);
    value2 = load<U32>(input, 25360);
    if (value2) {
        value2 = value1 + (value2 * 96u);
        do {
            textview{value1, 68}.release();
            value1 = value1 + 96u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 25368);
    }
    store<U32>(input, 25360, 0u);
    freeblock(value1);
    store<U32>((input + 25328u), 0u, 0u);
    freeblock((load<U32>((input + 25336u), 0u)));
    store<U32>((input + 25316u), 0u, 0u);
    freeblock((load<U32>((input + 25324u), 0u)));
    store<U32>((input + 25304u), 0u, 0u);
    freeblock((load<U32>((input + 25312u), 0u)));
    store<U32>((input + 25292u), 0u, 0u);
    freeblock((load<U32>((input + 25300u), 0u)));
    store<U32>((input + 25280u), 0u, 0u);
    freeblock((load<U32>((input + 25288u), 0u)));
    store<U32>((input + 25268u), 0u, 0u);
    freeblock((load<U32>((input + 25276u), 0u)));
    store<U32>((input + 25256u), 0u, 0u);
    freeblock((load<U32>((input + 25264u), 0u)));
    store<U32>((input + 25244u), 0u, 0u);
    freeblock((load<U32>((input + 25252u), 0u)));
    store<U32>((input + 25232u), 0u, 0u);
    freeblock((load<U32>((input + 25240u), 0u)));
    store<U32>((input + 25220u), 0u, 0u);
    freeblock((load<U32>((input + 25228u), 0u)));
    store<U32>((input + 25208u), 0u, 0u);
    freeblock((load<U32>((input + 25216u), 0u)));
    store<U32>((input + 25196u), 0u, 0u);
    freeblock((load<U32>((input + 25204u), 0u)));
    store<U32>((input + 25184u), 0u, 0u);
    freeblock((load<U32>((input + 25192u), 0u)));
    store<U32>((input + 25172u), 0u, 0u);
    freeblock((load<U32>((input + 25180u), 0u)));
    store<U32>((input + 25160u), 0u, 0u);
    freeblock((load<U32>((input + 25168u), 0u)));
    store<U32>((input + 25148u), 0u, 0u);
    freeblock((load<U32>((input + 25156u), 0u)));
    store<U32>((input + 25136u), 0u, 0u);
    freeblock((load<U32>((input + 25144u), 0u)));
    store<U32>((input + 25124u), 0u, 0u);
    freeblock((load<U32>((input + 25132u), 0u)));
    store<U32>((input + 25112u), 0u, 0u);
    freeblock((load<U32>((input + 25120u), 0u)));
    value1 = load<U32>((input + 25108u), 0u);
    value2 = load<U32>((input + 25100u), 0u);
    if (value2) {
        value3 = value1 + (value2 * 440u);
        do {
            if (!load<U8>(value1, 432)) goto done8;
            value2 = load<U32>(value1, 428);
            if (value2 == 4294967295u) goto done8;
            releasepathid(value2);
            store<U32>(value1, 428, 4294967295u);
        done8:;
            if (!load<U8>(value1, 424)) goto done9;
            value2 = load<U32>(value1, 416);
            if (!value2) goto done9;
            value4 = load<U32>(value2, 0);
            store<U32>(value2, 0, (value4 - 1u));
            if (value4 != 1u) goto done9;
            indirect371((value2 + 4u));
            freeblock(value2);
        done9:;
            if (!(U32(load<U8>(value1, 392)) & 1u)) goto done10;
            value2 = load<U32>(value1, 384);
            if (!value2) goto done10;
            freeblock(value2);
        done10:;
            if (!(U32(load<U8>(value1, 316)) & 1u)) goto done11;
            value2 = load<U32>(value1, 308);
            if (!value2) goto done11;
            freeblock(value2);
        done11:;
            if (!(U32(load<U8>(value1, 272)) & 1u)) goto done12;
            value2 = load<U32>(value1, 264);
            if (!value2) goto done12;
            freeblock(value2);
        done12:;
            value1 = value1 + 440u;
            word0 = value1;
        } while (word0 != value3);
        value1 = load<U32>(input, 25108);
    }
    store<U32>(input, 25100, 0u);
    freeblock(value1);
    store<U32>((input + 25088u), 0u, 0u);
    freeblock((load<U32>((input + 25096u), 0u)));
    value1 = load<U32>((input + 25076u), 0u);
    if (value1) {
        do {
            value2 = load<U32>(value1, 0);
            freeblock(value1);
            value1 = value2;
        } while (value1);
    }
    value1 = load<U32>(input, 25068);
    store<U32>(input, 25068, 0u);
    if (value1) {
        freeblock(value1);
    }
    value1 = load<U32>((input + 25056u), 0u);
    if (value1) {
        do {
            value2 = load<U32>(value1, 0);
            freeblock(value1);
            value1 = value2;
        } while (value1);
    }
    value1 = load<U32>(input, 25048);
    store<U32>(input, 25048, 0u);
    if (value1) {
        freeblock(value1);
    }
    store<U32>((input + 24908u), 0u, 0u);
    freeblock((load<U32>((input + 24916u), 0u)));
    value2 = load<U32>((input + 24888u), 0u);
    word0 = value2;
    value1 = input + 24872u;
    if (word0 == value1) {
        word0 = load<U32>(value1, 0) + 16u;
        goto done20;
    }
    if (value2) {
        value1 = value2;
        word0 = load<U32>(value1, 0) + 20u;
    done20:;
        value2 = word0;
        word0 = value1;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((input + 24856u), 0u, 0u);
    freeblock((load<U32>((input + 24864u), 0u)));
    if (!U32(load<U8>((input + 24824u), 0u))) goto done22;
    value2 = input + 24820u;
    value1 = load<U32>(value2, 0);
    store<U32>(value2, 0, 0u);
    if (!value1) goto done22;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done22:;
    return input;
}

// 原函式 2289
void indirect2289(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2, word5;
    frame = clientmem::pushframe(32);
    value6 = recordwriters728((frame + 24u), arg1);
    if (!load<U8>(value6, 0)) goto done2;
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    value2 = load<U32>(word1, 28);
    store<U32>(frame, 16, value2);
    store<U32>(value2, 4, (load<U32>(value2, 4) + 1u));
    word0 = load<U32>(frame, 16);
    value5 = values812(word0);
    value2 = load<U32>(frame, 16);
    value4 = load<U32>(value2, 4) - 1u;
    store<U32>(value2, 4, value4);
    if (value4 == 4294967295u) {
        word0 = value2;
        word1 = load<U32>(value2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 0) - 12u;
    word1 = arg1 + load<U32>(word2, 0);
    store<U32>(frame, 8, load<U32>(word1, 24));
    word1 = load<U32>(arg1, 0) - 12u;
    value2 = arg1 + load<U32>(word1, 0);
    value4 = indirect811(value2);
    word1 = load<U32>(frame, 8);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 12);
    if (reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value5, word1, value2, value4, arg2)) goto done2;
    word1 = load<U32>(arg1, 0) - 12u;
    recordreaders672((arg1 + load<U32>(word1, 0)), 5u);
done2:;
    indirect726(value6);
    clientmem::popframe(frame, 32);
}

// 原函式 2297
void indirect2297(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 word0, word1;
    U64 value7 = 0, wide1;
    frame = clientmem::pushframe(32);
    if (!load<U32>(input, 32)) goto done2;
    if (load<U8>(input, 48)) goto done2;
    value2 = load<U32>(input, 28);
    value3 = load<U32>(input, 24);
    if (S32(load<S8>(value3, 0)) > (-2)) {
        value1 = value3;
        goto done3;
    }
    value1 = value3;
    do {
        value7 = load<U64>(value1, 0);
        wide1 = (((value7 >> (7ull & 63)) & (value7 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value5 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
        value2 = value2 + (value5 & 248u);
        value1 = value1 + (value5 >> 3);
        word0 = value1;
    } while (S32(load<S8>(word0, 0)) < (-1));
done3:;
    if (value1 == (value3 + load<U32>(input, 36))) goto done2;
    value6 = input + 24u;
    do {
        value5 = load<U16>(value2, 0);
        store<U16>(frame, 24, value5);
        word0 = load<U32>(input, 0);
        value3 = load<U32>(word0, 20);
        store<U16>(frame, 14, value5);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(value3)(input, (frame + 14u));
        value3 = load<U32>(value2, 4);
        if (value5 < value3) {
            store<U32>(value2, 4, value5);
            word0 = value5;
            goto done8;
        }
        word0 = value3;
    done8:;
        if (!word0) {
            recordwriters684((frame + 16u), value6, (U64(value1) | (U64(value2) << (32ull & 63))));
            value2 = load<U32>(frame, 20);
            value1 = load<U32>(frame, 16);
            goto done7;
        }
        value2 = value2 + 8u;
        value3 = U32(load<S8>(value1, 1));
        ++value1;
        if (S32(value3) > (-2)) goto done7;
        do {
            value7 = load<U64>(value1, 0);
            wide1 = (((value7 >> (7ull & 63)) & (value7 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value3 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
            value2 = value2 + (value3 & 248u);
            value1 = value1 + (value3 >> 3);
            word0 = value1;
        } while (S32(load<S8>(word0, 0)) < (-1));
    done7:;
        word1 = load<U32>(input, 24);
    } while (value1 != (word1 + load<U32>(input, 36)));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2302
void indirect2302(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    value3 = load<U32>(6237312u, 0);
    word0 = value3;
    value6 = load<U32>(6237308u, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(6237316u, 0);
        goto done2;
    }
    value1 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(6237316u, 0);
    value4 = allocblock((value3 * 304u));
    if (value6) {
        do {
            value1 = value9 * 304u;
            value2 = value4 + value1;
            value1 = value1 + value8;
            store<U64>(value2, 0, load<U64>(value1, 0));
            store<U32>(value2, 16, load<U32>(value1, 16));
            store<U64>(value2, 8, load<U64>(value1, 8));
            recordwriters432((value2 + 20u), (value1 + 20u));
            store<U8>(value2, 300, U32(load<U8>(value1, 300)));
            store<U32>(value2, 296, load<U32>(value1, 296));
            word0 = browserhooks398((value1 + 264u));
            value2 = load<U32>(value1, 228);
            store<U32>(value1, 228, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value1, 196}.release();
            textview{value1, 144}.release();
            textview{value1, 84}.release();
            value5 = load<U32>(value1, 52);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
                value2 = load<U32>(value1, 60);
                value10 = load<U32>(value1, 56);
                if (value10) {
                    store<U32>(value10, 8, value2);
                    value2 = load<U32>(value1, 60);
                    goto done12;
                }
                store<U32>(value5, 4, value2);
            done12:;
                store<U32>((value2 ? (value2 + 4u) : (value5 + 8u)), 0u, value10);
                store<U32>(value1, 52, 0u);
                store<U32>(value1, 56, 0u);
                store<U32>(value1, 60, 0u);
            }
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(6237308u, 0));
    }
    freeblock(value8);
    store<U32>(6237316u, 0, value4);
    store<U32>(6237312u, 0, value3);
done2:;
    value3 = value4 + (value6 * 304u);
    store<U64>(value3, 0, load<U64>(input, 0));
    store<U32>(value3, 16, load<U32>(input, 16));
    store<U64>(value3, 8, load<U64>(input, 8));
    recordwriters432((value3 + 20u), (input + 20u));
    store<U8>(value3, 300, U32(load<U8>(input, 300)));
    store<U32>(value3, 296, load<U32>(input, 296));
    store<U32>(6237308u, 0, value7);
}

// 原函式 2306
U32 indirect2306(U32 arg1, U32 arg2) {
    F64 value2 = 0, decimal0, decimal1;
    F64 roundedup;
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    frame = clientmem::pushframe(16);
    if (!load<U8>(arg2, 0)) goto done2;
    if (load<U8>(arg1, 80)) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value5 = load<U8>(worldbase2, 12);
    if (!value5) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    value3 = load<U32>(worldbase2, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if (!(arg2 & 255u)) goto done2;
    value2 = load<F64>((value5 ? (value3 + 504u) : 0u), 32u);
    if (U32((arg2 & 255u) == 1u) & U32(arg2 <= 255u)) goto done2;
    if (load<U8>(5661208u, 0)) {
        value2 = (load<F64>(5661200u, 0) + 1680.0) - value2;
        if (!U32((U32(value2 > 0.0) ? value2 : 0.0) <= 0.0)) goto done2;
    }
    value3 = arg2 >> 8;
    if (value3 > 7u) goto done2;
    if (value3 ? 0u : U32((arg2 & 255u) == 1u)) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    if (clientstate::discoveryinit::get()) goto done6;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done6;
    strings394();
    clientstate::discoveryloaded::set(1u);
done6:;
    if (!clientstate::discoveryactive::get()) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    arg1 = reinterpret_cast<U32(*)(U32, U32)>(value5)(arg1, (frame + 6u));
    decimal0 = 2.5;
    if ((arg2 & 255u) != 4u) {
        decimal1 = load<F64>(((value3 << 3) + 444544u), 0u);
        goto done8;
    }
    decimal1 = 1.0;
done8:;
    roundedup = __builtin_ceil(((decimal0 / decimal1) + 2.5));
    value2 = U32(roundedup > 2.0) ? roundedup : 2.0;
    if (U32(value2 < 4294967296.0) & U32(value2 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value2);
        goto done7;
    }
    word0 = 0u;
done7:;
    value6 = U32(word0 <= arg1);
done2:;
    clientmem::popframe(frame, 16);
    return value6;
}

// 原函式 2307
void indirect2307(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    value3 = load<U32>(6261392u, 0);
    word0 = value3;
    value6 = load<U32>(6261388u, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(6261396u, 0);
        goto done2;
    }
    value1 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(6261396u, 0);
    value4 = allocblock((value3 * 304u));
    if (value6) {
        do {
            value1 = value9 * 304u;
            value2 = value4 + value1;
            value1 = value1 + value8;
            store<U64>(value2, 0, load<U64>(value1, 0));
            store<U32>(value2, 16, load<U32>(value1, 16));
            store<U64>(value2, 8, load<U64>(value1, 8));
            recordwriters432((value2 + 20u), (value1 + 20u));
            store<U8>(value2, 300, U32(load<U8>(value1, 300)));
            store<U32>(value2, 296, load<U32>(value1, 296));
            word0 = browserhooks398((value1 + 264u));
            value2 = load<U32>(value1, 228);
            store<U32>(value1, 228, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value1, 196}.release();
            textview{value1, 144}.release();
            textview{value1, 84}.release();
            value5 = load<U32>(value1, 52);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
                value2 = load<U32>(value1, 60);
                value10 = load<U32>(value1, 56);
                if (value10) {
                    store<U32>(value10, 8, value2);
                    value2 = load<U32>(value1, 60);
                    goto done12;
                }
                store<U32>(value5, 4, value2);
            done12:;
                store<U32>((value2 ? (value2 + 4u) : (value5 + 8u)), 0u, value10);
                store<U32>(value1, 52, 0u);
                store<U32>(value1, 56, 0u);
                store<U32>(value1, 60, 0u);
            }
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(6261388u, 0));
    }
    freeblock(value8);
    store<U32>(6261396u, 0, value4);
    store<U32>(6261392u, 0, value3);
done2:;
    value3 = value4 + (value6 * 304u);
    store<U64>(value3, 0, load<U64>(input, 0));
    store<U32>(value3, 16, load<U32>(input, 16));
    store<U64>(value3, 8, load<U64>(input, 8));
    recordwriters432((value3 + 20u), (input + 20u));
    store<U8>(value3, 300, U32(load<U8>(input, 300)));
    store<U32>(value3, 296, load<U32>(input, 296));
    store<U32>(6261388u, 0, value7);
}

// 原函式 2311
U32 indirect2311(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    F64 value6 = 0;
    frame = clientmem::pushframe(16);
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    value4 = load<U8>(worldbase2, 12);
    if (!value4) goto done2;
    if (!load<U8>(arg2, 0)) goto done2;
    if (load<U8>(arg1, 72)) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    value2 = load<U32>(worldbase2, 1396);
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value6 = load<F64>((value4 ? (value2 + 504u) : 0u), 32u);
    value2 = arg2 & 255u;
    if (((1u << (value2 & 31)) & 19u) ? U32(value2 <= 4u) : 0u) goto done2;
    value4 = value2 - 94u;
    if (((1u << (value4 & 31)) & 2113537u) ? U32(value4 <= 21u) : 0u) goto done2;
    if (value2 == 74u) goto done2;
    if (arg2 > 2047u) goto done2;
    if (load<U8>(5661184u, 0)) {
        value6 = (load<F64>(5661176u, 0) + 86400.0) - value6;
        if (!U32((U32(value6 > 0.0) ? value6 : 0.0) <= 0.0)) goto done2;
    }
    if (!load<U8>(5662554u, 0)) goto done2;
    if (clientstate::discoveryinit::get()) goto done6;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done6;
    strings394();
    clientstate::discoveryloaded::set(1u);
done6:;
    if (!clientstate::discoveryactive::get()) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    value5 = U32((reinterpret_cast<U32(*)(U32, U32)>(value2)(arg1, (frame + 6u))) != 0u);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 2318
void indirect2318(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    value3 = load<U32>(6269088u, 0);
    word0 = value3;
    value6 = load<U32>(6269084u, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(6269092u, 0);
        goto done2;
    }
    value1 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(6269092u, 0);
    value4 = allocblock((value3 * 304u));
    if (value6) {
        do {
            value1 = value9 * 304u;
            value2 = value4 + value1;
            value1 = value1 + value8;
            store<U64>(value2, 0, load<U64>(value1, 0));
            store<U32>(value2, 16, load<U32>(value1, 16));
            store<U64>(value2, 8, load<U64>(value1, 8));
            recordwriters432((value2 + 20u), (value1 + 20u));
            store<U8>(value2, 300, U32(load<U8>(value1, 300)));
            store<U32>(value2, 296, load<U32>(value1, 296));
            word0 = browserhooks398((value1 + 264u));
            value2 = load<U32>(value1, 228);
            store<U32>(value1, 228, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value1, 196}.release();
            textview{value1, 144}.release();
            textview{value1, 84}.release();
            value5 = load<U32>(value1, 52);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
                value2 = load<U32>(value1, 60);
                value10 = load<U32>(value1, 56);
                if (value10) {
                    store<U32>(value10, 8, value2);
                    value2 = load<U32>(value1, 60);
                    goto done12;
                }
                store<U32>(value5, 4, value2);
            done12:;
                store<U32>((value2 ? (value2 + 4u) : (value5 + 8u)), 0u, value10);
                store<U32>(value1, 52, 0u);
                store<U32>(value1, 56, 0u);
                store<U32>(value1, 60, 0u);
            }
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(6269084u, 0));
    }
    freeblock(value8);
    store<U32>(6269092u, 0, value4);
    store<U32>(6269088u, 0, value3);
done2:;
    value3 = value4 + (value6 * 304u);
    store<U64>(value3, 0, load<U64>(input, 0));
    store<U32>(value3, 16, load<U32>(input, 16));
    store<U64>(value3, 8, load<U64>(input, 8));
    recordwriters432((value3 + 20u), (input + 20u));
    store<U8>(value3, 300, U32(load<U8>(input, 300)));
    store<U32>(value3, 296, load<U32>(input, 296));
    store<U32>(6269084u, 0, value7);
}

// 原函式 2326
void indirect2326(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    value3 = load<U32>(6376124u, 0);
    word0 = value3;
    value6 = load<U32>(6376120u, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(6376128u, 0);
        goto done2;
    }
    value1 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(6376128u, 0);
    value4 = allocblock((value3 * 304u));
    if (value6) {
        do {
            value1 = value9 * 304u;
            value2 = value4 + value1;
            value1 = value1 + value8;
            store<U64>(value2, 0, load<U64>(value1, 0));
            store<U32>(value2, 16, load<U32>(value1, 16));
            store<U64>(value2, 8, load<U64>(value1, 8));
            recordwriters432((value2 + 20u), (value1 + 20u));
            store<U8>(value2, 300, U32(load<U8>(value1, 300)));
            store<U32>(value2, 296, load<U32>(value1, 296));
            word0 = browserhooks398((value1 + 264u));
            value2 = load<U32>(value1, 228);
            store<U32>(value1, 228, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value1, 196}.release();
            textview{value1, 144}.release();
            textview{value1, 84}.release();
            value5 = load<U32>(value1, 52);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
                value2 = load<U32>(value1, 60);
                value10 = load<U32>(value1, 56);
                if (value10) {
                    store<U32>(value10, 8, value2);
                    value2 = load<U32>(value1, 60);
                    goto done12;
                }
                store<U32>(value5, 4, value2);
            done12:;
                store<U32>((value2 ? (value2 + 4u) : (value5 + 8u)), 0u, value10);
                store<U32>(value1, 52, 0u);
                store<U32>(value1, 56, 0u);
                store<U32>(value1, 60, 0u);
            }
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(6376120u, 0));
    }
    freeblock(value8);
    store<U32>(6376128u, 0, value4);
    store<U32>(6376124u, 0, value3);
done2:;
    value3 = value4 + (value6 * 304u);
    store<U64>(value3, 0, load<U64>(input, 0));
    store<U32>(value3, 16, load<U32>(input, 16));
    store<U64>(value3, 8, load<U64>(input, 8));
    recordwriters432((value3 + 20u), (input + 20u));
    store<U8>(value3, 300, U32(load<U8>(input, 300)));
    store<U32>(value3, 296, load<U32>(input, 296));
    store<U32>(6376120u, 0, value7);
}

// 原函式 2328
U32 indirect2328(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    if (load<U32>(4643876u, 0) != 5u) goto done2;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (!load<U8>(6241332u, 0)) goto done2;
    value1 = load<U32>(6241340u, 0);
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 56);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done2;
    value1 = load<U32>(4643872u, 0);
    if (!load<U8>(5634704u, 0)) {
        recordwriters847();
        store<U8>(5634704u, 0, 1u);
    }
    if (value1 != 5634544u) goto done2;
    if (load<U8>(5634568u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    value1 = (input >> 8) & 255u;
    if ((load<U32>((((value1 + ((input & 255u) * 10u)) << 2) + 5650824u), 0u)) < 5u) goto done2;
    if (clientstate::discoveryinit::get()) goto done7;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done7;
    strings394();
    clientstate::discoveryloaded::set(1u);
done7:;
    if (!(input & 255u)) goto done2;
    if (value1 > 7u) goto done2;
    value2 = U32(U32((input & 255u) != 1u) | U32(value1 != 0u));
done2:;
    return value2;
}

// 原函式 2330
void indirect2330(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    switch (arg2) {
        case 0: goto done4;
        case 1: goto done3;
        case 2: goto done3;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done3;
        case 8: goto done3;
        case 9: goto done3;
        case 10: goto done3;
        case 11: goto done3;
        case 12: goto done3;
        case 13: goto done3;
        case 14: goto done3;
        case 15: goto done2;
        default: goto done3;
    }
done4:;
    value3 = U32(load<U8>(arg1, 6)) - 1u;
    goto done2;
done3:;
    value3 = U32(load<U8>(arg1, 6)) >> 1;
done2:;
    store<U8>(arg3, 6, value3);
    value4 = U32(load<U8>(arg1, 6)) - value3;
    store<U8>(arg1, 6, value4);
    value10 = arg1 + 8u;
    value6 = load<U8>(arg3, 6);
    if (!value6) goto done5;
    value5 = value10 + ((value4 & 255u) << 4);
    value3 = arg3 + 8u;
    value8 = (value6 - 1u) & 268435455u;
    value7 = value6 & 3u;
    if (!value7) {
        arg2 = value5;
        goto done6;
    }
    value4 = 0u;
    arg2 = value5;
    do {
        store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
        store<U8>(value3, 4, U32(load<U8>(arg2, 4)));
        value9 = load<U32>((arg2 + 12u), 0u);
        store<U32>(arg2, 12, 0u);
        store<U32>(value3, 12, value9);
        value3 = value3 + 16u;
        arg2 = arg2 + 16u;
        ++value4;
        word0 = value4;
    } while (word0 != value7);
done6:;
    if (value8 >= 3u) {
        value4 = value5 + (value6 << 4);
        do {
            store<U8>(value3, 0, U32(load<U8>(arg2, 0)));
            store<U8>(value3, 4, U32(load<U8>(arg2, 4)));
            value5 = load<U32>((arg2 + 12u), 0u);
            store<U32>(arg2, 12, 0u);
            store<U32>(value3, 12, value5);
            store<U8>(value3, 16, U32(load<U8>(arg2, 16)));
            store<U8>(value3, 20, U32(load<U8>(arg2, 20)));
            value5 = load<U32>((arg2 + 28u), 0u);
            store<U32>(arg2, 28, 0u);
            store<U32>(value3, 28, value5);
            store<U8>(value3, 32, U32(load<U8>(arg2, 32)));
            store<U8>(value3, 36, U32(load<U8>(arg2, 36)));
            value5 = load<U32>((arg2 + 44u), 0u);
            store<U32>(arg2, 44, 0u);
            store<U32>(value3, 44, value5);
            store<U8>(value3, 48, U32(load<U8>(arg2, 48)));
            store<U8>(value3, 52, U32(load<U8>(arg2, 52)));
            value5 = load<U32>((arg2 + 60u), 0u);
            store<U32>(arg2, 60, 0u);
            store<U32>(value3, 60, value5);
            value3 = value3 + 64u;
            arg2 = arg2 + 64u;
            word0 = arg2;
        } while (word0 != value4);
    }
    value4 = U32(load<U8>(arg1, 6));
    value5 = load<U8>(arg3, 6);
    arg2 = value5;
    if (!arg2) goto done5;
    value3 = 0u;
    if (arg2 != 1u) {
        value6 = arg2 & 254u;
        do {
            value8 = value10 + ((value3 + value4) << 4);
            arg2 = load<U32>((value8 + 12u), 0u);
            store<U32>(value8, 12, 0u);
            if (arg2) {
                word0 = arg2;
                word1 = load<U32>(arg2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value8 = value10 + (((value3 | 1u) + value4) << 4);
            arg2 = load<U32>((value8 + 12u), 0u);
            store<U32>(value8, 12, 0u);
            if (arg2) {
                word0 = arg2;
                word1 = load<U32>(arg2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value3 = value3 + 2u;
            word0 = value3;
        } while (word0 != value6);
    }
    if (!(value5 & 1u)) goto done15;
    value3 = value10 + ((value3 + value4) << 4);
    arg2 = load<U32>((value3 + 12u), 0u);
    store<U32>(value3, 12, 0u);
    if (!arg2) goto done15;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done15:;
    value4 = U32(load<U8>(arg1, 6));
done5:;
    arg2 = value4 - 1u;
    store<U8>(arg1, 6, arg2);
    value4 = value10 + ((arg2 & 255u) << 4);
    value6 = load<U32>(arg1, 0);
    arg2 = load<U8>(value6, 6);
    word0 = arg2;
    value5 = load<U8>(arg1, 4);
    word1 = value5;
    if (word0 <= word1) goto done16;
    value8 = value6 + 8u;
    value9 = value8 + (arg2 << 4);
    value3 = arg2 - 1u;
    value7 = value8 + (value3 << 4);
    store<U8>(value9, 0, U32(load<U8>(value7, 0)));
    store<U8>(value9, 4, U32(load<U8>(value7, 4)));
    value11 = load<U32>(value7, 12);
    store<U32>(value7, 12, 0u);
    store<U32>(value9, 12, value11);
    if (value3 > value5) {
        do {
            value7 = value8 + (value3 << 4);
            value9 = load<U32>((value7 + 12u), 0u);
            store<U32>(value7, 12, 0u);
            if (value9) {
                word0 = value9;
                word1 = load<U32>(value9, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg2 = ((arg2 << 4) + value8) - 32u;
            store<U8>(value7, 0, U32(load<U8>(arg2, 0)));
            store<U8>(value7, 4, U32(load<U8>(arg2, 4)));
            value9 = load<U32>(arg2, 12);
            store<U32>(arg2, 12, 0u);
            store<U32>(value7, 12, value9);
            arg2 = value3;
            value3 = arg2 - 1u;
            word0 = value3;
        } while (word0 > value5);
    }
    value3 = value8 + (value5 << 4);
    arg2 = load<U32>((value3 + 12u), 0u);
    store<U32>(value3, 12, 0u);
    if (!arg2) goto done16;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done16:;
    arg2 = value6 + (value5 << 4);
    store<U8>(arg2, 8, U32(load<U8>(value4, 0)));
    store<U8>(arg2, 12, U32(load<U8>(value4, 4)));
    value3 = load<U32>(value4, 12);
    store<U32>(value4, 12, 0u);
    store<U32>(arg2, 20, value3);
    arg2 = U32(load<U8>(value6, 6)) + 1u;
    store<U8>(value6, 6, arg2);
    if (load<U8>(value6, 7)) goto done20;
    value8 = value5 + 1u;
    word0 = value8;
    value4 = arg2 & 255u;
    word1 = value4;
    if (word0 >= word1) goto done20;
    arg2 = value6 + 248u;
    value6 = (value4 - value5) - 2u;
    value7 = ((value5 ^ 4294967295u) + value4) & 3u;
    if (!value7) {
        value3 = value4;
        goto done21;
    }
    value5 = 0u;
    do {
        value3 = value4 - 1u;
        value9 = load<U32>((arg2 + (value3 << 2)), 0u);
        store<U32>((arg2 + (value4 << 2)), 0u, value9);
        store<U8>(value9, 4, value4);
        value4 = value3;
        ++value5;
        word0 = value5;
    } while (word0 != value7);
done21:;
    if (value6 < 3u) goto done20;
    do {
        value4 = value3 - 1u;
        value5 = arg2 + (value4 << 2);
        value6 = load<U32>(value5, 0);
        store<U32>((arg2 + (value3 << 2)), 0u, value6);
        store<U8>(value6, 4, value3);
        word0 = value5;
        value5 = value3 - 2u;
        value6 = arg2 + (value5 << 2);
        value7 = load<U32>(value6, 0);
        store<U32>(word0, 0, value7);
        store<U8>(value7, 4, value4);
        word0 = value6;
        value4 = value3 - 3u;
        value6 = arg2 + (value4 << 2);
        value7 = load<U32>(value6, 0);
        store<U32>(word0, 0, value7);
        store<U8>(value7, 4, value5);
        value3 = value3 - 4u;
        value5 = load<U32>((arg2 + (value3 << 2)), 0u);
        store<U32>(value6, 0, value5);
        store<U8>(value5, 4, value4);
    } while (S32(value3) > S32(value8));
done20:;
    value3 = value10 + (U32(load<U8>(arg1, 6)) << 4);
    arg2 = load<U32>((value3 + 12u), 0u);
    store<U32>(value3, 12, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(arg1, 0);
    value3 = U32(load<U8>(arg1, 4)) + 1u;
    store<U32>((arg2 + (value3 << 2)), 248u, arg3);
    store<U32>(arg3, 0, arg2);
    store<U8>(arg3, 4, value3);
    if (!load<U8>(arg1, 7)) {
        value5 = arg3 + 248u;
        value10 = arg1 + 248u;
        value3 = 0u;
        do {
            arg2 = value3 + 1u;
            word1 = value10 + ((arg2 + U32(load<U8>(arg1, 6))) << 2);
            value4 = load<U32>(word1, 0);
            store<U32>((value5 + (value3 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value3);
            value4 = U32(value3 < U32(load<U8>(arg3, 6)));
            value3 = arg2;
        } while (value4);
    }
}

// 原函式 2332
void indirect2332(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    value5 = load<U8>(arg3, 6);
    if (S32(arg2) <= S32(value5)) {
        value6 = arg3 + 8u;
        value4 = value6 + (value5 << 4);
        value5 = value6 + ((value5 - arg2) << 4);
        value8 = (arg2 - 1u) & 268435455u;
        value9 = arg2 & 3u;
        if (!value9) {
            value3 = value5;
            goto done4;
        }
        value3 = value5;
        do {
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 4, U32(load<U8>(value3, 4)));
            value10 = load<U32>((value3 + 12u), 0u);
            store<U32>(value3, 12, 0u);
            store<U32>(value4, 12, value10);
            value4 = value4 + 16u;
            value3 = value3 + 16u;
            ++value7;
            word0 = value7;
        } while (word0 != value9);
    done4:;
        if (value8 >= 3u) {
            value5 = value5 + (arg2 << 4);
            do {
                store<U8>(value4, 0, U32(load<U8>(value3, 0)));
                store<U8>(value4, 4, U32(load<U8>(value3, 4)));
                value7 = load<U32>((value3 + 12u), 0u);
                store<U32>(value3, 12, 0u);
                store<U32>(value4, 12, value7);
                store<U8>(value4, 16, U32(load<U8>(value3, 16)));
                store<U8>(value4, 20, U32(load<U8>(value3, 20)));
                value7 = load<U32>((value3 + 28u), 0u);
                store<U32>(value3, 28, 0u);
                store<U32>(value4, 28, value7);
                store<U8>(value4, 32, U32(load<U8>(value3, 32)));
                store<U8>(value4, 36, U32(load<U8>(value3, 36)));
                value7 = load<U32>((value3 + 44u), 0u);
                store<U32>(value3, 44, 0u);
                store<U32>(value4, 44, value7);
                store<U8>(value4, 48, U32(load<U8>(value3, 48)));
                store<U8>(value4, 52, U32(load<U8>(value3, 52)));
                value7 = load<U32>((value3 + 60u), 0u);
                store<U32>(value3, 60, 0u);
                store<U32>(value4, 60, value7);
                value4 = value4 + 64u;
                value3 = value3 + 64u;
                word0 = value3;
            } while (word0 != value5);
        }
        value5 = load<U8>(arg3, 6);
        if (S32(value5) <= S32(arg2)) goto done9;
        value3 = value5 + (arg2 ^ 4294967295u);
        if (S32(value3) < 0) goto done9;
        value3 = value6 + (value3 << 4);
        value4 = ((value5 << 4) + value6) - 16u;
        do {
            value5 = load<U32>((value4 + 12u), 0u);
            store<U32>(value4, 12, 0u);
            if (value5) {
                word0 = value5;
                word1 = load<U32>(value5, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U8>(value4, 0, U32(load<U8>(value3, 0)));
            store<U8>(value4, 4, U32(load<U8>(value3, 4)));
            value5 = load<U32>((value3 + 12u), 0u);
            store<U32>(value3, 12, 0u);
            store<U32>(value4, 12, value5);
            value4 = value4 - 16u;
            value3 = value3 - 16u;
            word0 = value3;
        } while (word0 >= value6);
    done9:;
        value4 = arg2 - 1u;
        value3 = value6 + (value4 << 4);
        value5 = load<U32>((value3 + 12u), 0u);
        value7 = U32(load<U8>(arg1, 4));
        value8 = load<U32>(arg1, 0);
        store<U32>(value3, 12, 0u);
        if (value5) {
            word0 = value5;
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        value5 = (value8 + (value7 << 4)) + 8u;
        store<U8>(value3, 0, U32(load<U8>(value5, 0)));
        store<U8>(value3, 4, U32(load<U8>(value5, 4)));
        value7 = load<U32>(value5, 12);
        store<U32>(value5, 12, 0u);
        store<U32>(value3, 12, value7);
        if (!value4) goto done2;
        value3 = arg1 + 8u;
        value5 = load<U8>(arg1, 6);
        value7 = value3 + (value5 << 4);
        value4 = value3 + ((value5 - value4) << 4);
        do {
            value3 = load<U32>((value6 + 12u), 0u);
            store<U32>(value6, 12, 0u);
            if (value3) {
                word0 = value3;
                word1 = load<U32>(value3, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U8>(value6, 0, U32(load<U8>(value4, 0)));
            store<U8>(value6, 4, U32(load<U8>(value4, 4)));
            value3 = load<U32>((value4 + 12u), 0u);
            store<U32>(value4, 12, 0u);
            store<U32>(value6, 12, value3);
            value6 = value6 + 16u;
            value4 = value4 + 16u;
            word0 = value4;
        } while (word0 != value7);
        goto done2;
    }
    value6 = arg3 + 8u;
    if (!value5) goto done15;
    value8 = (value5 - 1u) & 268435455u;
    value4 = value6 + (arg2 << 4);
    value9 = value5 & 3u;
    if (!value9) {
        value3 = value6;
        goto done16;
    }
    value3 = value6;
    do {
        store<U8>(value4, 0, U32(load<U8>(value3, 0)));
        store<U8>(value4, 4, U32(load<U8>(value3, 4)));
        value10 = load<U32>((value3 + 12u), 0u);
        store<U32>(value3, 12, 0u);
        store<U32>(value4, 12, value10);
        value4 = value4 + 16u;
        value3 = value3 + 16u;
        ++value7;
        word0 = value7;
    } while (word0 != value9);
done16:;
    if (value8 < 3u) goto done15;
    value5 = value6 + (value5 << 4);
    do {
        store<U8>(value4, 0, U32(load<U8>(value3, 0)));
        store<U8>(value4, 4, U32(load<U8>(value3, 4)));
        value7 = load<U32>((value3 + 12u), 0u);
        store<U32>(value3, 12, 0u);
        store<U32>(value4, 12, value7);
        store<U8>(value4, 16, U32(load<U8>(value3, 16)));
        store<U8>(value4, 20, U32(load<U8>(value3, 20)));
        value7 = load<U32>((value3 + 28u), 0u);
        store<U32>(value3, 28, 0u);
        store<U32>(value4, 28, value7);
        store<U8>(value4, 32, U32(load<U8>(value3, 32)));
        store<U8>(value4, 36, U32(load<U8>(value3, 36)));
        value7 = load<U32>((value3 + 44u), 0u);
        store<U32>(value3, 44, 0u);
        store<U32>(value4, 44, value7);
        store<U8>(value4, 48, U32(load<U8>(value3, 48)));
        store<U8>(value4, 52, U32(load<U8>(value3, 52)));
        value7 = load<U32>((value3 + 60u), 0u);
        store<U32>(value3, 60, 0u);
        store<U32>(value4, 60, value7);
        value4 = value4 + 64u;
        value3 = value3 + 64u;
        word0 = value3;
    } while (word0 != value5);
done15:;
    value9 = arg2 - 1u;
    value5 = value6 + (value9 << 4);
    word1 = load<U32>(arg1, 0);
    value3 = word1 + (U32(load<U8>(arg1, 4)) << 4);
    store<U8>(value5, 0, U32(load<U8>(value3, 8)));
    store<U8>(value5, 4, U32(load<U8>(value3, 12)));
    value4 = load<U32>(value3, 20);
    store<U32>(value3, 20, 0u);
    store<U32>(value5, 12, value4);
    value3 = load<U8>(arg1, 6);
    value8 = load<U8>(arg3, 6);
    value5 = (value8 ^ 4294967295u) + arg2;
    value4 = value3 - value5;
    value7 = arg1 + 8u;
    if (value5) {
        value4 = value7 + (value4 << 4);
        value10 = value4 + (value5 << 4);
        value3 = value6 + (value8 << 4);
        do {
            store<U8>(value3, 0, U32(load<U8>(value4, 0)));
            store<U8>(value3, 4, U32(load<U8>(value4, 4)));
            value11 = load<U32>((value4 + 12u), 0u);
            store<U32>(value4, 12, 0u);
            store<U32>(value3, 12, value11);
            value3 = value3 + 16u;
            value4 = value4 + 16u;
            word0 = value4;
        } while (word0 != value10);
        value3 = load<U8>(arg1, 6);
        value4 = value3 - value5;
    }
    if (!value8) goto done2;
    value5 = value7 + (value4 << 4);
    value4 = value7 + ((value3 - value9) << 4);
    do {
        value3 = load<U32>((value6 + 12u), 0u);
        store<U32>(value6, 12, 0u);
        if (value3) {
            word0 = value3;
            word1 = load<U32>(value3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(value6, 0, U32(load<U8>(value4, 0)));
        store<U8>(value6, 4, U32(load<U8>(value4, 4)));
        value3 = load<U32>((value4 + 12u), 0u);
        store<U32>(value4, 12, 0u);
        store<U32>(value6, 12, value3);
        value6 = value6 + 16u;
        value4 = value4 + 16u;
        word0 = value4;
    } while (word0 != value5);
done2:;
    word0 = load<U32>(arg1, 0);
    value6 = word0 + (U32(load<U8>(arg1, 4)) << 4);
    value3 = value6;
    value5 = load<U32>((value3 + 20u), 0u);
    value8 = U32(load<U8>(arg1, 6));
    value4 = 0u;
    store<U32>(value3, 20, 0u);
    value7 = arg1 + 8u;
    value3 = value7 + ((value8 - arg2) << 4);
    if (value5) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value6, 8, U32(load<U8>(value3, 0)));
    store<U8>(value6, 12, U32(load<U8>(value3, 4)));
    value5 = load<U32>(value3, 12);
    store<U32>(value3, 12, 0u);
    store<U32>(value6, 20, value5);
    value8 = arg2 & 1u;
    value3 = U32(load<U8>(arg1, 6)) - arg2;
    if (arg2 != 1u) {
        value5 = arg2 & 4294967294u;
        do {
            value9 = value7 + ((value3 + value4) << 4);
            value6 = load<U32>((value9 + 12u), 0u);
            store<U32>(value9, 12, 0u);
            if (value6) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value9 = value7 + ((value3 + (value4 | 1u)) << 4);
            value6 = load<U32>((value9 + 12u), 0u);
            store<U32>(value9, 12, 0u);
            if (value6) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value4 = value4 + 2u;
            word0 = value4;
        } while (word0 != value5);
        if (!value8) goto done25;
    }
    value6 = value7 + ((value3 + value4) << 4);
    value3 = load<U32>((value6 + 12u), 0u);
    store<U32>(value6, 12, 0u);
    if (!value3) goto done25;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done25:;
    if (load<U8>(arg1, 7)) goto done30;
    value5 = arg3 + 248u;
    value6 = load<U8>(arg3, 6);
    if (value6 & 1u) {
        word0 = value6;
        goto done31;
    }
    value4 = arg2 + value6;
    value3 = load<U32>((value5 + (value6 << 2)), 0u);
    store<U32>((value5 + (value4 << 2)), 0u, value3);
    store<U32>(value3, 0, arg3);
    store<U8>(value3, 4, value4);
    word0 = value6 - 1u;
done31:;
    value3 = word0;
    if (value6) {
        do {
            value4 = arg2 + value3;
            value6 = load<U32>((value5 + (value3 << 2)), 0u);
            store<U32>((value5 + (value4 << 2)), 0u, value6);
            store<U32>(value6, 0, arg3);
            store<U8>(value6, 4, value4);
            value6 = value3 - 1u;
            value7 = value6 + arg2;
            value4 = load<U32>((value5 + (value6 << 2)), 0u);
            store<U32>((value5 + (value7 << 2)), 0u, value4);
            store<U32>(value4, 0, arg3);
            store<U8>(value4, 4, value7);
            value3 = value3 - 2u;
        } while (value6);
    }
    value6 = arg1 + 248u;
    value3 = 1u;
    if (arg2 != 1u) {
        value9 = arg2 & 4294967294u;
        value4 = 0u;
        do {
            value10 = value3 - 1u;
            value11 = value3 - arg2;
            word1 = value6 + ((value11 + U32(load<U8>(arg1, 6))) << 2);
            value7 = load<U32>(word1, 0);
            store<U32>((value5 + (value10 << 2)), 0u, value7);
            store<U32>(value7, 0, arg3);
            store<U8>(value7, 4, value10);
            word1 = ((value11 + U32(load<U8>(arg1, 6))) << 2) + value6;
            value7 = load<U32>(word1, 4);
            store<U32>((value5 + (value3 << 2)), 0u, value7);
            store<U32>(value7, 0, arg3);
            store<U8>(value7, 4, value3);
            value3 = value3 + 2u;
            value4 = value4 + 2u;
            word0 = value4;
        } while (word0 != value9);
        if (!value8) goto done30;
    }
    value4 = value3 - 1u;
    word1 = value6 + ((U32(load<U8>(arg1, 6)) + (value3 - arg2)) << 2);
    value3 = load<U32>(word1, 0);
    store<U32>((value5 + (value4 << 2)), 0u, value3);
    store<U32>(value3, 0, arg3);
    store<U8>(value3, 4, value4);
done30:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) - arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) + arg2));
}

// 原函式 2333
void indirect2333(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    value4 = arg1 + 8u;
    value3 = value4 + (U32(load<U8>(arg1, 6)) << 4);
    word1 = load<U32>(arg1, 0);
    value6 = word1 + (U32(load<U8>(arg1, 4)) << 4);
    store<U8>(value3, 0, U32(load<U8>(value6, 8)));
    store<U8>(value3, 4, U32(load<U8>(value6, 12)));
    value5 = load<U32>(value6, 20);
    store<U32>(value6, 20, 0u);
    store<U32>(value3, 12, value5);
    value6 = arg3 + 8u;
    value9 = arg2 - 1u;
    value5 = value6 + (value9 << 4);
    if (!value9) goto done2;
    value10 = (arg2 + 268435454u) & 268435455u;
    value3 = ((U32(load<U8>(arg1, 6)) << 4) + value4) + 16u;
    value8 = value9 & 3u;
    if (!value8) {
        value4 = value6;
        goto done3;
    }
    value4 = value6;
    do {
        store<U8>(value3, 0, U32(load<U8>(value4, 0)));
        store<U8>(value3, 4, U32(load<U8>(value4, 4)));
        value11 = load<U32>((value4 + 12u), 0u);
        store<U32>(value4, 12, 0u);
        store<U32>(value3, 12, value11);
        value3 = value3 + 16u;
        value4 = value4 + 16u;
        ++value7;
        word0 = value7;
    } while (word0 != value8);
done3:;
    if (value10 < 3u) goto done2;
    do {
        store<U8>(value3, 0, U32(load<U8>(value4, 0)));
        store<U8>(value3, 4, U32(load<U8>(value4, 4)));
        value7 = load<U32>((value4 + 12u), 0u);
        store<U32>(value4, 12, 0u);
        store<U32>(value3, 12, value7);
        store<U8>(value3, 16, U32(load<U8>(value4, 16)));
        store<U8>(value3, 20, U32(load<U8>(value4, 20)));
        value7 = load<U32>((value4 + 28u), 0u);
        store<U32>(value4, 28, 0u);
        store<U32>(value3, 28, value7);
        store<U8>(value3, 32, U32(load<U8>(value4, 32)));
        store<U8>(value3, 36, U32(load<U8>(value4, 36)));
        value7 = load<U32>((value4 + 44u), 0u);
        store<U32>(value4, 44, 0u);
        store<U32>(value3, 44, value7);
        store<U8>(value3, 48, U32(load<U8>(value4, 48)));
        store<U8>(value3, 52, U32(load<U8>(value4, 52)));
        value7 = load<U32>((value4 + 60u), 0u);
        store<U32>(value4, 60, 0u);
        store<U32>(value3, 60, value7);
        value3 = value3 + 64u;
        value4 = value4 + 64u;
        word0 = value4;
    } while (word0 != value5);
done2:;
    word0 = load<U32>(arg1, 0);
    value3 = word0 + (U32(load<U8>(arg1, 4)) << 4);
    value4 = load<U32>((value3 + 20u), 0u);
    store<U32>(value3, 20, 0u);
    if (value4) {
        word0 = value4;
        word1 = load<U32>(value4, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value3, 8, U32(load<U8>(value5, 0)));
    store<U8>(value3, 12, U32(load<U8>(value5, 4)));
    value4 = load<U32>(value5, 12);
    store<U32>(value5, 12, 0u);
    store<U32>(value3, 20, value4);
    value4 = load<U8>(arg3, 6);
    word0 = value4;
    value3 = arg2;
    word1 = value3;
    if (word0 != word1) {
        value7 = value6 + (value4 << 4);
        value4 = value6 + (arg2 << 4);
        value3 = value6;
        do {
            value5 = load<U32>((value3 + 12u), 0u);
            store<U32>(value3, 12, 0u);
            if (value5) {
                word0 = value5;
                word1 = load<U32>(value5, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U8>(value3, 0, U32(load<U8>(value4, 0)));
            store<U8>(value3, 4, U32(load<U8>(value4, 4)));
            value5 = load<U32>((value4 + 12u), 0u);
            store<U32>(value4, 12, 0u);
            store<U32>(value3, 12, value5);
            value3 = value3 + 16u;
            value4 = value4 + 16u;
            word0 = value4;
        } while (word0 != value7);
        value3 = U32(load<U8>(arg3, 6));
    }
    if (arg2) {
        value4 = value3 - arg2;
        value7 = arg2 & 1u;
        value3 = 0u;
        if (value9) {
            value10 = arg2 & 4294967294u;
            do {
                value8 = value6 + ((value3 + value4) << 4);
                value5 = load<U32>((value8 + 12u), 0u);
                store<U32>(value8, 12, 0u);
                if (value5) {
                    word0 = value5;
                    word1 = load<U32>(value5, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value8 = value6 + ((value4 + (value3 | 1u)) << 4);
                value5 = load<U32>((value8 + 12u), 0u);
                store<U32>(value8, 12, 0u);
                if (value5) {
                    word0 = value5;
                    word1 = load<U32>(value5, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value3 = value3 + 2u;
                word0 = value3;
            } while (word0 != value10);
            if (!value7) goto done16;
        }
        value3 = value6 + ((value3 + value4) << 4);
        value6 = load<U32>((value3 + 12u), 0u);
        store<U32>(value3, 12, 0u);
        if (!value6) goto done16;
        word0 = value6;
        word1 = load<U32>(value6, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    done16:;
        if (load<U8>(arg1, 7)) goto done11;
        if (S32(arg2) <= 0) goto done12;
        value6 = arg1 + 248u;
        value4 = arg3 + 248u;
        if (!value9) {
            value3 = 0u;
            goto done13;
        }
        value9 = arg2 & 4294967294u;
        value3 = 0u;
        do {
            value10 = value3 | 1u;
            value8 = value10 + U32(load<U8>(arg1, 6));
            value5 = load<U32>((value4 + (value3 << 2)), 0u);
            store<U32>((value6 + (value8 << 2)), 0u, value5);
            store<U32>(value5, 0, arg1);
            store<U8>(value5, 4, value8);
            value3 = value3 + 2u;
            value8 = value3 + U32(load<U8>(arg1, 6));
            value5 = load<U32>((value4 + (value10 << 2)), 0u);
            store<U32>((value6 + (value8 << 2)), 0u, value5);
            store<U32>(value5, 0, arg1);
            store<U8>(value5, 4, value8);
        } while (value3 != value9);
        goto done14;
    }
    if (!load<U8>(arg1, 7)) goto done12;
    goto done11;
done14:;
    if (!value7) goto done12;
done13:;
    value5 = (value3 + U32(load<U8>(arg1, 6))) + 1u;
    word0 = value6 + (value5 << 2);
    value6 = load<U32>((value4 + (value3 << 2)), 0u);
    store<U32>(word0, 0, value6);
    store<U32>(value6, 0, arg1);
    store<U8>(value6, 4, value5);
done12:;
    if (S32(U32(load<U8>(arg3, 6))) < S32(arg2)) goto done11;
    value6 = arg3 + 248u;
    value3 = 0u;
    do {
        value4 = load<U32>((value6 + ((arg2 + value3) << 2)), 0u);
        store<U32>((value6 + (value3 << 2)), 0u, value4);
        store<U32>(value4, 0, arg3);
        store<U8>(value4, 4, value3);
        value4 = U32(S32(value3) < S32((U32(load<U8>(arg3, 6)) - arg2)));
        ++value3;
    } while (value4);
done11:;
    store<U8>(arg1, 6, (U32(load<U8>(arg1, 6)) + arg2));
    store<U8>(arg3, 6, (U32(load<U8>(arg3, 6)) - arg2));
}

// 原函式 2334
void indirect2334(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1, word2;
    value3 = arg2 + 8u;
    value9 = arg2;
    value7 = value3 + (U32(load<U8>(value9, 6)) << 4);
    word1 = load<U32>(arg2, 0);
    value5 = word1 + (U32(load<U8>(arg2, 4)) << 4);
    store<U8>(value7, 0, U32(load<U8>(value5, 8)));
    store<U8>(value7, 4, U32(load<U8>(value5, 12)));
    arg2 = load<U32>(value5, 20);
    store<U32>(value5, 20, 0u);
    store<U32>(value7, 12, arg2);
    value7 = arg3 + 8u;
    value8 = load<U8>(arg3, 6);
    if (!value8) goto done2;
    value6 = (value8 - 1u) & 268435455u;
    arg2 = ((U32(load<U8>(value9, 6)) << 4) + value3) + 16u;
    value10 = value8 & 3u;
    if (!value10) {
        value3 = value7;
        goto done3;
    }
    value3 = value7;
    do {
        store<U8>(arg2, 0, U32(load<U8>(value3, 0)));
        store<U8>(arg2, 4, U32(load<U8>(value3, 4)));
        value5 = load<U32>(value3, 12);
        store<U32>(value3, 12, 0u);
        store<U32>(arg2, 12, value5);
        arg2 = arg2 + 16u;
        value3 = value3 + 16u;
        ++value4;
        word0 = value4;
    } while (word0 != value10);
done3:;
    if (value6 >= 3u) {
        value5 = value7 + (value8 << 4);
        do {
            store<U8>(arg2, 0, U32(load<U8>(value3, 0)));
            store<U8>(arg2, 4, U32(load<U8>(value3, 4)));
            value4 = load<U32>(value3, 12);
            store<U32>(value3, 12, 0u);
            store<U32>(arg2, 12, value4);
            store<U8>(arg2, 16, U32(load<U8>(value3, 16)));
            store<U8>(arg2, 20, U32(load<U8>(value3, 20)));
            value4 = load<U32>(value3, 28);
            store<U32>(value3, 28, 0u);
            store<U32>(arg2, 28, value4);
            store<U8>(arg2, 32, U32(load<U8>(value3, 32)));
            store<U8>(arg2, 36, U32(load<U8>(value3, 36)));
            value4 = load<U32>(value3, 44);
            store<U32>(value3, 44, 0u);
            store<U32>(arg2, 44, value4);
            store<U8>(arg2, 48, U32(load<U8>(value3, 48)));
            store<U8>(arg2, 52, U32(load<U8>(value3, 52)));
            value4 = load<U32>(value3, 60);
            store<U32>(value3, 60, 0u);
            store<U32>(arg2, 60, value4);
            arg2 = arg2 + 64u;
            value3 = value3 + 64u;
            word0 = value3;
        } while (word0 != value5);
    }
    value10 = load<U8>(arg3, 6);
    arg2 = value10;
    if (!arg2) goto done2;
    value3 = 0u;
    if (arg2 != 1u) {
        value5 = arg2 & 254u;
        do {
            value4 = value3 << 4;
            arg2 = value7 + value4;
            value6 = load<U32>(arg2, 12);
            store<U32>(arg2, 12, 0u);
            if (value6) {
                word0 = value6;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            arg2 = value7 + (value4 | 16u);
            value4 = load<U32>(arg2, 12);
            store<U32>(arg2, 12, 0u);
            if (value4) {
                word0 = value4;
                word1 = load<U32>(value4, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value3 = value3 + 2u;
            word0 = value3;
        } while (word0 != value5);
    }
    if (!(value10 & 1u)) goto done2;
    arg2 = value7 + (value3 << 4);
    value3 = load<U32>(arg2, 12);
    store<U32>(arg2, 12, 0u);
    if (!value3) goto done2;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    if (load<U8>(value9, 7)) {
        value11 = U32(load<U8>(arg3, 6));
        goto done12;
    }
    value10 = value9 + 248u;
    value5 = arg3 + 248u;
    arg2 = 0u;
    do {
        value3 = arg2 + 1u;
        value4 = value3 + U32(load<U8>(value9, 6));
        value6 = load<U32>((value5 + (arg2 << 2)), 0u);
        store<U32>((value10 + (value4 << 2)), 0u, value6);
        store<U32>(value6, 0, value9);
        store<U8>(value6, 4, value4);
        value11 = load<U8>(arg3, 6);
        value4 = U32(arg2 < value11);
        arg2 = value3;
    } while (value4);
done12:;
    store<U8>(value9, 6, ((value11 + U32(load<U8>(value9, 6))) + 1u));
    store<U8>(arg3, 6, 0u);
    value6 = U32(load<U8>(value9, 4));
    value8 = load<U32>(value9, 0);
    value11 = U32(load<U8>(value8, 6));
    if (load<U8>(value8, 7)) {
        value4 = value6 + 1u;
        goto done15;
    }
    value4 = value6 + 1u;
    word0 = value4;
    if (word0 >= value11) goto done15;
    value10 = value8 + 248u;
    arg2 = value4;
    do {
        value3 = arg2 + 1u;
        value5 = load<U32>((value10 + (value3 << 2)), 0u);
        store<U32>((value10 + (arg2 << 2)), 0u, value5);
        store<U8>(value5, 4, arg2);
        value11 = load<U8>(value8, 6);
        word0 = value11;
        arg2 = value3;
        word1 = arg2;
    } while (word0 > word1);
done15:;
    arg2 = value8 + 8u;
    word0 = arg2;
    if (value4 != value11) {
        value5 = arg2 + (value11 << 4);
        value3 = arg2 + (value4 << 4);
        arg2 = arg2 + (value6 << 4);
        do {
            value4 = load<U32>(arg2, 12);
            store<U32>(arg2, 12, 0u);
            if (value4) {
                word1 = value4;
                word2 = load<U32>(value4, 0);
                word2 = load<U32>(word2, 4);
                reinterpret_cast<void(*)(U32)>(word2)(word1);
            }
            store<U8>(arg2, 0, U32(load<U8>(value3, 0)));
            store<U8>(arg2, 4, U32(load<U8>(value3, 4)));
            value4 = load<U32>(value3, 12);
            store<U32>(value3, 12, 0u);
            store<U32>(arg2, 12, value4);
            arg2 = arg2 + 16u;
            value3 = value3 + 16u;
            word1 = value3;
        } while (word1 != value5);
        word1 = load<U8>(value8, 6);
        goto done18;
    }
    word1 = value11;
done18:;
    arg2 = (word0 + (word1 << 4)) - 4u;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    if (value3) {
        word0 = value3;
        word1 = load<U32>(value3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(value8, 6, (U32(load<U8>(value8, 6)) - 1u));
    if (load<U8>(arg3, 7)) {
        if (arg3 == load<U32>(arg1, 4)) {
            store<U32>(arg1, 4, value9);
        }
        arg2 = load<U8>(arg3, 6);
        if (!arg2) goto done22;
        value3 = 0u;
        do {
            arg1 = value7 + (value3 << 4);
            value4 = load<U32>(arg1, 12);
            store<U32>(arg1, 12, 0u);
            if (value4) {
                word0 = value4;
                word1 = load<U32>(value4, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                arg2 = U32(load<U8>(arg3, 6));
            }
            ++value3;
            word0 = value3;
        } while (word0 < (arg2 & 255u));
        goto done22;
    }
    arg2 = load<U8>(arg3, 6);
    if (!arg2) goto done22;
    value3 = 0u;
    do {
        arg1 = value7 + (value3 << 4);
        value4 = load<U32>(arg1, 12);
        store<U32>(arg1, 12, 0u);
        if (value4) {
            word0 = value4;
            word1 = load<U32>(value4, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            arg2 = U32(load<U8>(arg3, 6));
        }
        ++value3;
        word0 = value3;
    } while (word0 < (arg2 & 255u));
done22:;
    freeblock(arg3);
}

// 原函式 2335
void indirect2335(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 word0, word1, word2;
    U64 value18 = 0;
    value8 = stackptr + 4294967232u;
    stackptr = value8;
    store<U8>(value8, 32, arg5);
    store<U8>(value8, 36, U32(load<U8>(arg6, 0)));
    value6 = load<U32>(arg6, 8);
    store<U32>(arg6, 8, 0u);
    store<U32>(value8, 44, value6);
    if (!load<U32>(arg2, 8)) goto branch4;
    arg6 = load<U32>(arg2, 4);
    word1 = arg6;
    if (arg3 == word1) {
        if (U32(load<U8>(arg6, 6)) == arg4) goto done10;
    }
    value9 = arg3 + (arg4 << 4);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done13;
        value6 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value11 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
                value10 = value6 | 1u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value10 = value6 | 2u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value10 = value6 | 3u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value6 = value6 + 4u;
                word0 = value6;
            } while (word0 != value11);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done13;
        do {
            store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
            ++value6;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done13:;
        store<U8>(5708536u, 0, 1u);
    }
    arg6 = load<U8>(value9, 8);
    value6 = arg5 & 255u;
    word0 = arg6 > value6;
    value9 = load<U32>(((value6 << 2) + 5708060u), 0u);
    value7 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = value9 < value7;
    value11 = value7 == value9;
    if (!((value11 ? word0 : word1) != 1u)) {
    done10:;
        word2 = load<U32>(arg2, 0);
        word1 = arg3 == load<U32>(word2, 0);
        if ((arg4 ? 0u : word1)) goto done6;
        if (!load<U8>(arg3, 7)) goto done8;
        arg6 = arg3;
        value7 = arg4;
        if (S32(arg4) > 0) goto done7;
        value6 = arg3;
        do {
            arg6 = load<U32>(value6, 0);
            word0 = arg6;
            if (load<U8>(word0, 7)) {
                arg6 = arg3;
                value7 = arg4;
                goto done7;
            }
            value7 = value6;
            value6 = arg6;
            value7 = load<U8>(value7, 4);
            word0 = value7;
        } while (!word0);
        goto done7;
    }
    if (U32(value11 ? U32(arg6 < value6) : U32(value7 < value9)) != 1u) goto done2;
    value6 = arg4 + 1u;
    if (load<U8>(arg3, 7)) {
        if (value6 != U32(load<U8>(arg3, 6))) goto done20;
        arg6 = arg3;
        do {
            arg4 = load<U32>(arg6, 0);
            word0 = arg4;
            if (load<U8>(word0, 7)) goto done20;
            value7 = load<U8>(arg6, 4);
            word0 = value7;
            arg6 = arg4;
            word1 = arg6;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done19;
    }
    arg6 = (arg3 + (value6 << 2)) + 248u;
    do {
        arg4 = load<U32>(arg6, 0);
        arg6 = arg4 + 248u;
    } while (!load<U8>(arg4, 7));
    value7 = 0u;
    goto done19;
done20:;
    arg4 = arg3;
    value7 = value6;
done19:;
    arg3 = load<U32>(arg2, 4);
    word0 = arg3;
    if (word0 == arg4) {
        if (value7 == U32(load<U8>(arg3, 6))) goto done24;
    }
    arg3 = load<U8>((arg4 + (value7 << 4)), 8u);
    word0 = arg3;
    arg3 = load<U32>(((arg3 << 2) + 5708060u), 0u);
    word1 = value9 < arg3;
    if (U32(U32(arg3 == value9) ? U32(word0 > (arg5 & 255u)) : word1) != 1u) goto done5;
done24:;
    store<U32>(value8, 52, value7);
    store<U32>(value8, 48, arg4);
    store<U64>(value8, 24, load<U64>(value8, 48));
    indirect1527((value8 + 56u), arg2, (value8 + 24u), (value8 + 32u));
    value18 = load<U64>(value8, 56);
    arg4 = U32((value18 >> (32ull & 63)));
    arg3 = U32(value18);
    goto done2;
done8:;
    arg6 = load<U32>((arg3 + (arg4 << 2)), 248u);
    word0 = arg6;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = arg6 + (U32(load<U8>(arg6, 6)) << 2);
            arg6 = load<U32>(word0, 248);
            word0 = arg6;
        } while (!load<U8>(word0, 7));
    }
    value7 = U32(load<U8>(arg6, 6));
done7:;
    value9 = ((value7 << 4) + arg6) - 8u;
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done29;
        value7 = 0u;
        value6 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value11 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
                value10 = value6 | 1u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value10 = value6 | 2u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value10 = value6 | 3u;
                store<U32>(((U32(load<U8>((value10 + 5721066u), 0u)) << 2) + 5708060u), 0u, value10);
                value6 = value6 + 4u;
                word0 = value6;
            } while (word0 != value11);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done29;
        do {
            store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
            ++value6;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done29:;
        store<U8>(5708536u, 0, 1u);
    }
    arg6 = load<U8>(value9, 0);
    value6 = arg5 & 255u;
    word0 = arg6 < value6;
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    value6 = load<U32>(((value6 << 2) + 5708060u), 0u);
    word1 = arg6 < value6;
    if (U32(U32(arg6 == value6) ? word0 : word1) != 1u) goto done5;
done6:;
    store<U32>(value8, 52, arg4);
    store<U32>(value8, 48, arg3);
    store<U64>(value8, 16, load<U64>(value8, 48));
    indirect1527((value8 + 56u), arg2, (value8 + 16u), (value8 + 32u));
    value18 = load<U64>(value8, 56);
    arg4 = U32((value18 >> (32ull & 63)));
    arg3 = U32(value18);
    goto done2;
done5:;
    if (!(load<U32>(arg2, 8))) {
    branch4:;
        arg3 = newblock(24u);
        store<U32>(arg3, 4, 16777216u);
        store<U32>(arg3, 0, arg3);
        store<U32>(arg2, 0, arg3);
        store<U32>(arg2, 4, arg3);
    }
    value14 = arg5 & 255u;
    value11 = (value14 << 2) + 5708060u;
    arg6 = arg2;
repeat33:;
    arg4 = 0u;
    arg3 = load<U32>(arg6, 0);
    value6 = load<U8>(arg3, 6);
    if (value6) {
        value15 = arg3 + 8u;
        arg6 = 0u;
        value7 = U32(load<U8>(5708536u, 0));
        arg4 = value6;
        do {
            value10 = S32((arg4 + arg6)) >> (1 & 31);
            value16 = value15 + (value10 << 4);
            if (!(value7 & 1u)) {
                value6 = fillmemory(5708060u, 0u, 476u);
                sortpetals();
                value9 = load<U8>(5721065u, 0);
                word0 = value9;
                if (!word0) goto done37;
                value12 = 0u;
                value7 = 0u;
                if ((value9 - 1u) >= 3u) {
                    value17 = value9 & 252u;
                    do {
                        store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + value6), 0u, value7);
                        value13 = value7 | 1u;
                        store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value6), 0u, value13);
                        value13 = value7 | 2u;
                        store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value6), 0u, value13);
                        value13 = value7 | 3u;
                        store<U32>(((U32(load<U8>((value13 + 5721066u), 0u)) << 2) + value6), 0u, value13);
                        value7 = value7 + 4u;
                        word0 = value7;
                    } while (word0 != value17);
                }
                value9 = value9 & 3u;
                word0 = value9;
                if (!word0) goto done37;
                do {
                    store<U32>(((U32(load<U8>((value7 + 5721066u), 0u)) << 2) + value6), 0u, value7);
                    ++value7;
                    ++value12;
                    word0 = value12;
                } while (word0 != value9);
            done37:;
                store<U8>(5708536u, 0, 1u);
            }
            value7 = 1u;
            word1 = arg6;
            arg6 = load<U8>(value16, 0);
            word2 = arg6;
            arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
            value6 = load<U32>(value11, 0);
            value6 = U32(arg6 == value6) ? U32(word2 < value14) : U32(arg6 < value6);
            arg6 = value6 ? (value10 + 1u) : word1;
            word0 = arg6;
            arg4 = value6 ? arg4 : value10;
            word1 = arg4;
        } while (word0 != word1);
    }
    if (!load<U8>(arg3, 7)) {
        arg6 = (arg3 + (arg4 << 2)) + 248u;
        goto repeat33;
    }
    value18 = U64(arg3) | (U64(arg4) << (32ull & 63));
    do {
        if (!(U32(load<U8>(arg3, 6)) == arg4)) goto branch44;
        arg4 = U32(load<U8>(arg3, 4));
        arg3 = load<U32>(arg3, 0);
        word0 = arg3;
    } while (!load<U8>(word0, 7));
    goto done42;
branch44:;
    value9 = arg3 + (arg4 << 4);
    if (!load<U8>(5708536u, 0)) {
        word0 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        arg6 = load<U8>(5721065u, 0);
        word0 = arg6;
        if (!word0) goto done46;
        value7 = 0u;
        value6 = 0u;
        if ((arg6 - 1u) >= 3u) {
            value10 = arg6 & 252u;
            do {
                store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
                value12 = value6 | 1u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + 5708060u), 0u, value12);
                value12 = value6 | 2u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + 5708060u), 0u, value12);
                value12 = value6 | 3u;
                store<U32>(((U32(load<U8>((value12 + 5721066u), 0u)) << 2) + 5708060u), 0u, value12);
                value6 = value6 + 4u;
                word0 = value6;
            } while (word0 != value10);
        }
        arg6 = arg6 & 3u;
        word0 = arg6;
        if (!word0) goto done46;
        do {
            store<U32>(((U32(load<U8>((value6 + 5721066u), 0u)) << 2) + 5708060u), 0u, value6);
            ++value6;
            ++value7;
            word0 = value7;
        } while (word0 != arg6);
    done46:;
        store<U8>(5708536u, 0, 1u);
    }
    arg6 = load<U8>(value9, 8);
    word0 = arg6 > (arg5 & 255u);
    arg5 = load<U32>(value11, 0);
    arg6 = load<U32>(((arg6 << 2) + 5708060u), 0u);
    word1 = arg5 < arg6;
    if (U32(U32(arg5 == arg6) ? word0 : word1) != 1u) goto done2;
done42:;
    store<U64>(value8, 48, value18);
    store<U64>(value8, 8, value18);
    indirect1527((value8 + 56u), arg2, (value8 + 8u), (value8 + 32u));
    value18 = load<U64>(value8, 56);
    arg4 = U32((value18 >> (32ull & 63)));
    arg3 = U32(value18);
done2:;
    store<U64>(arg1, 0, (U64(arg3) | (U64(arg4) << (32ull & 63))));
    arg1 = load<U32>(value8, 44);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(value8, 64);
}

// 原函式 2342
void indirect2342(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    if (!load<U8>(input, 7)) {
        value2 = input + 248u;
        do {
            indirect2342((load<U32>((value2 + (value1 << 2)), 0u)));
            value3 = load<U8>(input, 6);
            value4 = U32(value1 < value3);
            ++value1;
        } while (value4);
        if (!value3) goto done2;
        value4 = input + 8u;
        value1 = 0u;
        do {
            value5 = value4 + (value1 << 4);
            value2 = load<U32>(value5, 12);
            store<U32>(value5, 12, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                value3 = U32(load<U8>(input, 6));
            }
            ++value1;
            word0 = value1;
        } while (word0 < (value3 & 255u));
        goto done2;
    }
    value2 = load<U8>(input, 6);
    if (!value2) goto done2;
    value4 = input + 8u;
    do {
        value5 = value4 + (value3 << 4);
        value1 = load<U32>(value5, 12);
        store<U32>(value5, 12, 0u);
        if (value1) {
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value2 = U32(load<U8>(input, 6));
        }
        ++value3;
        word0 = value3;
    } while (word0 < value2);
done2:;
    freeblock(input);
}

// 原函式 2343
U32 indirect2343(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    F64 decimal0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(arg2, 0)) goto done2;
    if (load<U8>(arg1, 88)) goto done2;
    arg2 = load<U16>(arg2, 0);
    if ((arg2 & 65280u) != 1792u) goto done2;
    value2 = arg2 & 255u;
    value4 = value2 - 104u;
    if (((1u << (value4 & 31)) & 16401u) ? U32(value4 <= 14u) : 0u) goto done2;
    if (!value2) goto done2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 1396u);
    value2 = load<U32>(word0, 0);
    if (!load<U8>(value2, 4)) goto done2;
    if (!load<U8>(value2, 7)) goto done2;
    if ((arg2 & 255u) > 118u) goto done2;
    value2 = load<U32>(value2, 1388);
    decimal0 = load<F64>(value2, 536);
    if (!U32(decimal0 >= (F64((load<U64>(((value2 + ((arg2 & 255u) << 3)) + 23360u), 0u)))))) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done2;
    if ((arg2 & 255u) == 104u) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    value5 = U32((reinterpret_cast<U32(*)(U32, U32)>(value2)(arg1, (frame + 6u))) > 4u);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 2350
void indirect2350(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, word0, word1, word2;
    U32 word3;
    U64 value23 = 0;
    frame = clientmem::pushframe(240);
    store<U32>(frame, 104, 4598368u);
    store<U32>(frame, 40, 4598348u);
    store<U32>(frame, 48, 4598308u);
    store<U32>(frame, 44, 0u);
    value15 = frame + 104u;
    value3 = frame + 52u;
    buffers735(value15, value3);
    store<U32>(frame, 104, 4598328u);
    store<U32>(frame, 40, 4598288u);
    store<U64>(frame, 176, 18446744069414584320ull);
    store<U32>(frame, 48, 4598308u);
    value10 = recordwriters734(value3);
    store<U32>(value10, 0, 4597800u);
    store<U64>(frame, 92, 0ull);
    store<U64>(frame, 84, 0ull);
    store<U32>(frame, 100, 24u);
    value3 = frame + 40u;
    store<U32>(frame, 36, value3);
    store<U32>(frame, 32, value3);
    store<U32>(frame, 188, 0u);
    store<U32>(frame, 184, 4601969u);
    value3 = U32(arg2);
    value4 = U32((arg2 >> (32ull & 63)));
    value9 = value3 + value4;
    if (!value4) {
        word0 = indirect412((frame + 48u), value3, (value9 - value3));
        goto done2;
    }
    arg2 = load<U64>(4559384u, 0);
    value11 = U32((arg2 >> (32ull & 63)));
    value23 = load<U64>(4559376u, 0);
    value12 = U32((value23 >> (32ull & 63)));
    value16 = U32(arg2);
    value17 = U32(value23);
    value4 = value3;
repeat4:;
    value8 = value9 - value4;
    word1 = value8;
    if (value12 <= word1) {
        value13 = 4559376u;
        if (!value12) goto done6;
        if (!comparebytes(value4, value17, value12)) goto done6;
    }
    value6 = 1u;
    if (value8 < value11) goto done5;
    value13 = 4559384u;
    if (!value11) goto done6;
    if (comparebytes(value4, value16, value11)) goto done5;
done6:;
    value6 = value4 - value3;
    switch (value5) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done8;
    }
done10:;
    value8 = load<U32>(frame, 32) + 8u;
    value18 = recordwriters728((frame + 192u), value8);
    if (!load<U8>(value18, 0)) goto done11;
    value19 = value3 + value6;
    word3 = load<U32>(value8, 0) - 12u;
    value6 = value8 + load<U32>(word3, 0);
    word2 = (load<U32>(value6, 4) & 176u) == 32u;
    value20 = word2 ? value19 : value3;
    value21 = load<U32>(value6, 24);
    value7 = load<U32>(value6, 76);
    if (value7 == 4294967295u) {
        value7 = load<U32>(value6, 28);
        store<U32>(frame, 224, value7);
        store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
        word0 = load<U32>(frame, 224);
        value7 = recordreaders638(word0, 6579936u);
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 28);
        value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, 32u);
        value14 = load<U32>(frame, 224);
        value22 = load<U32>(value14, 4) - 1u;
        store<U32>(value14, 4, value22);
        if (value22 == 4294967295u) {
            word0 = value14;
            word1 = load<U32>(value14, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U32>(value6, 76, value7);
    }
    if ((indirect727(value21, value3, value20, value19, value6, U32(S32((value7 << 24)) >> (24 & 31))))) goto done11;
    word1 = load<U32>(value8, 0) - 12u;
    value3 = value8 + load<U32>(word1, 0);
    recordwriters897(value3, (load<U32>(value3, 16) | 5u));
done11:;
    indirect726(value18);
    goto done8;
done9:;
    store<U64>(frame, 184, (U64(value3) | (U64(value6) << (32ull & 63))));
done8:;
    arg2 = load<U64>(value13, 0);
    if ((arg2 & 18446744069414584320ull) != 8589934592ull) goto done14;
    value3 = U32(arg2);
    word0 = value3;
    if (!comparebytes(word0, 402522u, 2u)) {
        if (!value5) goto done16;
        store<U32>(frame, 200, 0u);
        store<U64>(frame, 192, 0ull);
        value3 = frame + 192u;
        reservetext(value3, (load<U32>(frame, 188) + 2u));
        word0 = appendcstring(value3, 402522u);
        word1 = load<U32>(frame, 184);
        word2 = load<U32>(frame, 188);
        value3 = appendtextbytes(word0, word1, word2);
        word0 = load<U32>(frame, 32) + 8u;
        word1 = load<U32>(value3, 0);
        value5 = load<U8>(frame, 203);
        value6 = S32(S8(value5)) < 0;
        word2 = load<U32>(frame, 196);
        word0 = indirect412(word0, (value6 ? word1 : value3), (value6 ? word2 : value5));
        if (S32(load<S8>(frame, 203)) >= 0) goto done16;
        freeblock(load<U32>(value3, 0));
    done16:;
        store<U32>(frame, 188, 0u);
        store<U32>(frame, 184, 4601969u);
        value5 = 1u;
        goto done14;
    }
    if (comparebytes(value3, 402451u, 2u)) goto done14;
    if (value5) {
        arg2 = load<U64>(frame, 184);
        value5 = U32((arg2 >> (32ull & 63)));
        word0 = value5;
        if (word0 < 2u) goto done20;
        value3 = U32(arg2);
        word0 = value3;
        if (!comparebytes(word0, 418454u, 2u)) {
            browserhooks2352((frame + 192u), (value3 + 2u), (value5 - 2u));
            if (!load<U8>(frame, 192)) goto done20;
            store<U8>(frame, 228, 1u);
            store<U16>(frame, 224, U32(load<U16>(frame, 192)));
            word0 = 1u;
            goto done19;
        }
        if (!comparebytes(value3, 418444u, 2u)) {
            strings1621((frame + 192u), (value3 + 2u), (value5 - 2u));
            if (!load<U8>(frame, 192)) goto done20;
            store<U8>(frame, 228, 2u);
            store<U16>(frame, 224, U32(load<U16>(frame, 192)));
            word0 = 2u;
            goto done19;
        }
        if (!comparebytes(value3, 418441u, 2u)) {
            store<U32>(frame, 196, (value5 - 2u));
            store<U32>(frame, 192, (value3 + 2u));
            store<U64>(frame, 0, load<U64>(frame, 192));
            buffers1615((frame + 232u), frame);
            if (!load<U8>(frame, 233)) goto done20;
            store<U8>(frame, 228, 5u);
            store<U8>(frame, 224, U32(load<U8>(frame, 232)));
            word0 = 5u;
            goto done19;
        }
        if (!comparebytes(value3, 418438u, 2u)) {
            store<U32>(frame, 196, (value5 - 2u));
            store<U32>(frame, 192, (value3 + 2u));
            store<U64>(frame, 8, load<U64>(frame, 192));
            value3 = strings2351((frame + 8u));
            word0 = value3;
            if (!word0) goto done20;
            if (!load<U8>(5715636u, 0)) {
                recordwriters561();
                store<U8>(5715636u, 0, 1u);
            }
            if (!U32(load<U8>(U32(U32(U32(U32(value3 > 111u) ? 0u : value3) * 56u) + 5709376u), 0u))) goto done20;
            store<U8>(frame, 228, 3u);
            store<U8>(frame, 224, value3);
            word0 = 3u;
            goto done19;
        }
        if (comparebytes(value3, 418457u, 2u)) goto done20;
        store<U32>(frame, 16, (frame + 192u));
        if ((recordwriters951(value3, 366776u, (frame + 16u))) != 1u) goto done20;
        value3 = load<U32>(frame, 192);
        word0 = value3;
        if (word0 > 141u) goto done20;
        if (load<U8>((value3 + 4429248u), 0u)) goto done20;
        store<U8>(frame, 228, 4u);
        store<U32>(frame, 224, value3);
        word0 = 4u;
        goto done19;
    done20:;
        store<U8>(frame, 228, 0u);
        word0 = 0u;
    done19:;
        value5 = word0;
        value3 = frame + 32u;
        store<U32>(frame, 216, value3);
        store<U32>(frame, 212, value3);
        store<U32>(frame, 208, value3);
        store<U32>(frame, 204, value3);
        store<U32>(frame, 200, value3);
        store<U32>(frame, 196, (frame + 184u));
        store<U32>(frame, 192, value3);
        store<U32>(frame, 232, (frame + 192u));
        word0 = frame + 232u;
        word1 = frame + 224u;
        word2 = load<U32>(((value5 << 2) + 4559392u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done17;
    }
    word0 = load<U32>(frame, 32) + 8u;
    word0 = indirect412(word0, 402451u, 2u);
done17:;
    value5 = 0u;
done14:;
    value6 = 0u;
    value4 = value4 + load<U32>(value13, 4);
    value3 = value4;
    word0 = value3;
done5:;
    value4 = value4 + value6;
    word0 = value4;
    if (word0 != value9) goto repeat4;
    value4 = value9 - value3;
    switch (value5) {
        case 0: goto done27;
        case 1: goto done26;
        default: goto done2;
    }
done27:;
    word0 = load<U32>(frame, 32) + 8u;
    word0 = indirect412(word0, value3, value4);
    goto done2;
done26:;
    store<U64>(frame, 184, (U64(value3) | (U64(value4) << (32ull & 63))));
    store<U32>(frame, 200, 0u);
    store<U64>(frame, 192, 0ull);
    value3 = frame + 192u;
    reservetext(value3, (value4 + 2u));
    word0 = appendcstring(value3, 402522u);
    word1 = load<U32>(frame, 184);
    word2 = load<U32>(frame, 188);
    value3 = appendtextbytes(word0, word1, word2);
    word0 = load<U32>(frame, 32) + 8u;
    word1 = load<U32>(value3, 0);
    value4 = load<U8>(value3, 11);
    value5 = S32(S8(value4)) < 0;
    word2 = load<U32>(value3, 4);
    word0 = indirect412(word0, (value5 ? word1 : value3), (value5 ? word2 : value4));
    textview{value3}.release();
done2:;
    textfromstreambuffer(arg1, value10);
    store<U32>(frame, 104, 4598328u);
    store<U32>(frame, 40, 4598288u);
    store<U32>(frame, 48, 4598308u);
    store<U32>(value10, 0, 4597800u);
    textview{frame, 84}.release();
    word0 = indirect669(value10);
    actions685(value15);
    clientmem::popframe(frame, 240);
}

// 原函式 2356
void indirect2356() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 allocatedblock;
    U32 copydest;
    U32 copydest2;
    U32 allocatedblock2;
    U32 copydest3;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest7;
    U32 copydest8;
    U32 copydest9;
    U32 copydest10;
    U32 copydest11;
    U32 copydest12;
    U32 copydest13;
    U32 copydest14;
    U32 copydest15;
    U32 copydest16;
    U32 copydest17;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 copydest18;
    U32 copydest19;
    U32 copydest20;
    U32 copydest21;
    U32 copydest22;
    U32 copydest23;
    U32 copydest24;
    U32 copydest25;
    U32 copydest26;
    U32 allocatedblock5;
    U32 copydest27;
    U32 copydest28;
    U32 copydest29;
    U32 copydest30;
    U32 allocatedblock6;
    U32 copydest31;
    U32 copydest32;
    U32 copydest33;
    U32 copydest34;
    U32 copydest35;
    U32 copydest36;
    U32 word2, word3;
    U64 value10 = 0;
    frame = clientmem::pushframe(80);
    clientstate::ensurediscovery();
    if (!(clientstate::discoveryactive::get())) goto branch4;
    store<U32>(frame, 32, 0u);
    value4 = allocblock(64u);
    store<U32>(frame, 44, value4);
    store<U32>(frame, 40, 64u);
    store<U8>(value4, 40, U32(load<U8>(420848u, 0)));
    store<U64>(value4, 32, load<U64>(420840u, 0));
    store<U64>(value4, 24, load<U64>(420832u, 0));
    store<U64>(value4, 16, load<U64>(420824u, 0));
    store<U64>(value4, 8, load<U64>(420816u, 0));
    store<U64>(value4, 0, load<U64>(420808u, 0));
    if (clientstate::discoveryinit::get()) goto done5;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done5;
    strings394();
    clientstate::discoveryloaded::set(1u);
done5:;
    value2 = load<U32>(5650736u, 0);
    value5 = load<U32>(5650740u, 0);
    value3 = U32(load<U8>(5650747u, 0));
    store<U8>(value4, 41, 12u);
    store<U32>(frame, 36, 42u);
    word0 = value2;
    value2 = S32(S8(value3)) < 0;
    value6 = value2 ? word0 : 5650736u;
    value3 = value2 ? value5 : value3;
    if (value3) {
        value7 = value3 + value6;
        value2 = value6;
        do {
            value5 = value1 + 1u;
            if (!load<U8>(value2, 0)) {
                value3 = value1 + 43u;
                word0 = value3;
                if (word0 <= 64u) goto done8;
                value1 = 128u;
                do {
                    value2 = value1;
                    value1 = value2 << 1;
                } while (value2 < value3);
                value1 = allocblock(value2);
                store<U16>(value1, 40, U32(load<U16>(value4, 40)));
                store<U64>(value1, 32, load<U64>(value4, 32));
                store<U64>(value1, 24, load<U64>(value4, 24));
                store<U64>(value1, 16, load<U64>(value4, 16));
                store<U64>(value1, 8, load<U64>(value4, 8));
                store<U64>(value1, 0, load<U64>(value4, 0));
                freeblock(value4);
                store<U32>(frame, 44, value1);
                store<U32>(frame, 40, value2);
                word0 = copymemory((value1 + 42u), value6, value5);
                goto done6;
            }
            value1 = value5;
            ++value2;
            word0 = value2;
        } while (word0 != value7);
        value2 = 64u;
        value5 = value3 + 42u;
        word0 = value5;
        if (word0 < 65u) goto done7;
        value1 = 128u;
        do {
            value2 = value1;
            value1 = value2 << 1;
        } while (value2 < value5);
        value1 = allocblock(value2);
        store<U16>(value1, 40, U32(load<U16>(value4, 40)));
        store<U64>(value1, 32, load<U64>(value4, 32));
        store<U64>(value1, 24, load<U64>(value4, 24));
        store<U64>(value1, 16, load<U64>(value4, 16));
        store<U64>(value1, 8, load<U64>(value4, 8));
        store<U64>(value1, 0, load<U64>(value4, 0));
        freeblock(value4);
        store<U32>(frame, 44, value1);
        store<U32>(frame, 40, value2);
        value4 = value1;
        goto done7;
    }
    value5 = value3 + 42u;
    value2 = 64u;
    goto done7;
done8:;
    word0 = copymemory((value4 + 42u), value6, value5);
    goto done6;
done7:;
    word0 = copymemory((value4 + 42u), value6, value3);
    value3 = value3 + 43u;
    word0 = value3;
    if (word0 <= value2) {
        value1 = value4;
        goto done14;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value1 = allocblock(value2);
    value6 = copymemory(value1, value4, value5);
    freeblock(value4);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value2);
done14:;
    store<U8>((value1 + value5), 0u, 0u);
done6:;
    store<U32>(frame, 36, value3);
    value1 = 0u;
    word0 = load<U32>(5650748u, 0);
    value2 = load<S8>(5650759u, 0);
    value4 = S32(value2) < 0;
    value6 = value4 ? word0 : 5650748u;
    word0 = load<U32>(5650752u, 0);
    value5 = value4 ? word0 : (value2 & 255u);
    if (value5) {
        value4 = value5 + value6;
        value2 = value6;
        do {
            ++value1;
            if (!load<U8>(value2, 0)) {
                if (load<U32>(frame, 32)) {
                    store<U32>(frame, 32, 0u);
                }
                value2 = load<U32>(frame, 40);
                word0 = value2;
                value5 = value1 + value3;
                word1 = value5;
                if (word0 >= word1) {
                    word0 = load<U32>(frame, 44) + value3;
                    word0 = copymemory(word0, value6, value1);
                    goto done17;
                }
                value4 = value2 ? (value2 << 1) : 64u;
                do {
                    value2 = value4;
                    value4 = value2 << 1;
                } while (value2 < value5);
                value4 = load<U32>(frame, 44);
                allocatedblock = allocblock(value2);
                copydest = copymemory(allocatedblock, value4, value3);
                freeblock(value4);
                store<U32>(frame, 44, copydest);
                store<U32>(frame, 40, value2);
                word0 = copymemory((value3 + copydest), value6, value1);
                goto done17;
            }
            ++value2;
            word0 = value2;
        } while (word0 != value4);
    }
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value7 = value3 + value5;
    word1 = value7;
    if (word0 >= word1) {
        value4 = load<U32>(frame, 44);
        goto done25;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value7);
    value1 = load<U32>(frame, 44);
    value4 = allocblock(value2);
    copydest2 = copymemory(value4, value1, value3);
    freeblock(value1);
    store<U32>(frame, 44, copydest2);
    store<U32>(frame, 40, value2);
done25:;
    word0 = copymemory((value3 + value4), value6, value5);
    value5 = value7 + 1u;
    word0 = value5;
    if (word0 <= value2) {
        value1 = value4;
        goto done28;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value1 = allocblock(value3);
    value2 = copymemory(value1, value4, value7);
    freeblock(value4);
    store<U32>(frame, 44, value2);
    store<U32>(frame, 40, value3);
done28:;
    store<U8>((value1 + value7), 0u, 0u);
done17:;
    store<U32>(frame, 36, value5);
    value1 = 0u;
    word0 = load<U32>(5650760u, 0);
    value3 = load<S8>(5650771u, 0);
    value2 = S32(value3) < 0;
    value6 = value2 ? word0 : 5650760u;
    word0 = load<U32>(5650764u, 0);
    value3 = value2 ? word0 : (value3 & 255u);
    if (value3) {
        value4 = value3 + value6;
        value2 = value6;
        do {
            ++value1;
            if (!load<U8>(value2, 0)) {
                if (load<U32>(frame, 32)) {
                    store<U32>(frame, 32, 0u);
                }
                value2 = load<U32>(frame, 40);
                word0 = value2;
                value3 = value1 + value5;
                word1 = value3;
                if (word0 >= word1) {
                    word0 = load<U32>(frame, 44) + value5;
                    word0 = copymemory(word0, value6, value1);
                    goto done36;
                }
                value4 = value2 ? (value2 << 1) : 64u;
                do {
                    value2 = value4;
                    value4 = value2 << 1;
                } while (value2 < value3);
                value4 = load<U32>(frame, 44);
                allocatedblock2 = allocblock(value2);
                copydest3 = copymemory(allocatedblock2, value4, value5);
                freeblock(value4);
                store<U32>(frame, 44, copydest3);
                store<U32>(frame, 40, value2);
                word0 = copymemory((value5 + copydest3), value6, value1);
            done36:;
                store<U32>(frame, 36, value3);
                word0 = 0u;
                goto done31;
            }
            ++value2;
            word0 = value2;
        } while (word0 != value4);
    }
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value7 = value3 + value5;
    word1 = value7;
    if (word0 >= word1) {
        value4 = load<U32>(frame, 44);
        goto done40;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value7);
    value1 = load<U32>(frame, 44);
    value4 = allocblock(value2);
    copydest4 = copymemory(value4, value1, value5);
    freeblock(value1);
    store<U32>(frame, 44, copydest4);
    store<U32>(frame, 40, value2);
done40:;
    word0 = copymemory((value4 + value5), value6, value3);
    value3 = value7 + 1u;
    word0 = value3;
    if (word0 <= value2) {
        value1 = value4;
        goto done43;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value1 = allocblock(value2);
    value5 = copymemory(value1, value4, value7);
    freeblock(value4);
    store<U32>(frame, 44, value5);
    store<U32>(frame, 40, value2);
done43:;
    store<U8>((value1 + value7), 0u, 0u);
    store<U32>(frame, 36, value3);
    word0 = load<U32>(frame, 32);
done31:;
    value1 = word0;
    if (load<U8>(5650784u, 0)) {
        word0 = frame;
        if (!value1) {
            value1 = load<U32>(frame, 40);
            word1 = value1;
            value4 = value3 + 1u;
            word2 = value4;
            if (word1 >= word2) {
                value1 = load<U32>(frame, 44);
                goto done50;
            }
            value1 = value1 ? (value1 << 1) : 64u;
            do {
                value2 = value1;
                value1 = value2 << 1;
            } while (value2 < value4);
            value5 = load<U32>(frame, 44);
            value1 = allocblock(value2);
            value6 = copymemory(value1, value5, value3);
            freeblock(value5);
            store<U32>(frame, 44, value6);
            store<U32>(frame, 40, value2);
        done50:;
            store<U8>((value1 + value3), 0u, 1u);
            store<U32>(frame, 36, value4);
            word1 = 1u;
            goto done48;
        }
        value3 = (load<U32>(frame, 44) + value3) - 1u;
        store<U8>(value3, 0, (U32(load<U8>(value3, 0)) | (1u << (value1 & 31))));
        value1 = load<U32>(frame, 32) + 1u;
        word1 = U32(value1 == 8u) ? 0u : value1;
    done48:;
        value1 = word1;
        store<U32>(word0, 32, word1);
        value2 = 0u;
        value10 = load<U64>(5650776u, 0);
        do {
            value3 = value10 > 127ull;
            store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value3 << 7)));
            ++value2;
            value10 = value10 >> (7ull & 63);
        } while (value3);
        if (value1) {
            store<U32>(frame, 32, 0u);
        }
        value1 = load<U32>(frame, 40);
        word0 = value1;
        value4 = load<U32>(frame, 36);
        value5 = value4 + value2;
        word1 = value5;
        if (word0 >= word1) {
            value3 = load<U32>(frame, 44);
            goto done55;
        }
        value3 = value1 ? (value1 << 1) : 64u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(frame, 44);
        value3 = allocblock(value1);
        copydest5 = copymemory(value3, value6, value4);
        freeblock(value6);
        store<U32>(frame, 44, copydest5);
        store<U32>(frame, 40, value1);
    done55:;
        word0 = copymemory((value3 + value4), (frame + 64u), value2);
        store<U32>(frame, 36, value5);
        value2 = load<U32>(frame, 32);
        goto done46;
    }
    word0 = frame;
    if (!value1) {
        value1 = load<U32>(frame, 40);
        word1 = value1;
        value5 = value3 + 1u;
        word2 = value5;
        if (word1 >= word2) {
            value1 = load<U32>(frame, 44);
            goto done60;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value2 = value1;
            value1 = value2 << 1;
        } while (value2 < value5);
        value4 = load<U32>(frame, 44);
        value1 = allocblock(value2);
        value6 = copymemory(value1, value4, value3);
        freeblock(value4);
        store<U32>(frame, 44, value6);
        store<U32>(frame, 40, value2);
    done60:;
        store<U8>((value1 + value3), 0u, 0u);
        store<U32>(frame, 36, value5);
        word1 = 1u;
        goto done58;
    }
    value5 = value3;
    ++value1;
    word1 = U32(value1 == 8u) ? 0u : value1;
done58:;
    value2 = word1;
    store<U32>(word0, 32, word1);
done46:;
    value4 = U32(load<U8>(5650793u, 0));
    word0 = frame;
    if (!value2) {
        value1 = load<U32>(frame, 40);
        word1 = value1;
        value2 = value5 + 1u;
        word2 = value2;
        if (word1 >= word2) {
            value1 = load<U32>(frame, 44);
            goto done65;
        }
        value1 = value1 ? (value1 << 1) : 64u;
        do {
            value3 = value1;
            value1 = value3 << 1;
        } while (value2 > value3);
        value6 = load<U32>(frame, 44);
        value1 = allocblock(value3);
        copydest6 = copymemory(value1, value6, value5);
        freeblock(value6);
        store<U32>(frame, 44, copydest6);
        store<U32>(frame, 40, value3);
    done65:;
        store<U8>((value1 + value5), 0u, value4);
        store<U32>(frame, 36, value2);
        word1 = 1u;
        goto done63;
    }
    value1 = (load<U32>(frame, 44) + value5) - 1u;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (value4 << (value2 & 31))));
    value1 = load<U32>(frame, 32) + 1u;
    word1 = U32(value1 == 8u) ? 0u : value1;
done63:;
    value1 = word1;
    store<U32>(word0, 32, word1);
    value2 = 0u;
    value10 = load<U64>(5650800u, 0);
    value10 = (value10 << (1ull & 63)) ^ U64(S64(value10) >> (S64(63ull) & 63));
    do {
        value3 = value10 > 127ull;
        store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value3 << 7)));
        ++value2;
        value10 = value10 >> (7ull & 63);
    } while (value3);
    if (value1) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = load<U32>(frame, 36);
    value4 = value5 + value2;
    word1 = value4;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done70;
    }
    value3 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value4);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value1);
    copydest7 = copymemory(value3, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest7);
    store<U32>(frame, 40, value1);
done70:;
    word0 = copymemory((value3 + value5), (frame + 64u), value2);
    value1 = 0u;
    value10 = load<U64>(5650808u, 0);
    value10 = (value10 << (1ull & 63)) ^ U64(S64(value10) >> (S64(63ull) & 63));
    do {
        value3 = value10 > 127ull;
        store<U8>(((frame + 64u) + value1), 0u, ((U32(value10) & 127u) | (value3 << 7)));
        ++value1;
        value10 = value10 >> (7ull & 63);
    } while (value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value3 = load<U32>(frame, 40);
    word0 = value3;
    value2 = value1 + value4;
    word1 = value2;
    if (word0 >= word1) {
        value5 = load<U32>(frame, 44);
        goto done75;
    }
    value5 = value3 ? (value3 << 1) : 64u;
    do {
        value3 = value5;
        value5 = value3 << 1;
    } while (value2 > value3);
    value6 = load<U32>(frame, 44);
    value5 = allocblock(value3);
    copydest8 = copymemory(value5, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest8);
    store<U32>(frame, 40, value3);
done75:;
    word0 = copymemory((value4 + value5), (frame + 64u), value1);
    store<U32>(frame, 36, value2);
    value6 = 0u;
    do {
        value3 = value2;
        value2 = load<U32>(((value6 << 2) + 5650824u), 0u);
        value1 = 0u;
        do {
            value4 = value2 > 127u;
            store<U8>(((frame + 64u) + value1), 0u, ((value2 & 127u) | (value4 << 7)));
            ++value1;
            value2 = value2 >> 7;
        } while (value4);
        if (load<U32>(frame, 32)) {
            store<U32>(frame, 32, 0u);
        }
        value4 = load<U32>(frame, 40);
        word0 = value4;
        value2 = value1 + value3;
        word1 = value2;
        if (word0 >= word1) {
            value5 = load<U32>(frame, 44);
            goto done81;
        }
        value5 = value4 ? (value4 << 1) : 64u;
        do {
            value4 = value5;
            value5 = value4 << 1;
        } while (value2 > value4);
        value7 = load<U32>(frame, 44);
        value5 = allocblock(value4);
        copydest9 = copymemory(value5, value7, value3);
        freeblock(value7);
        store<U32>(frame, 44, copydest9);
        store<U32>(frame, 40, value4);
    done81:;
        word0 = copymemory((value3 + value5), (frame + 64u), value1);
        ++value6;
        word0 = value6;
    } while (word0 != 1190u);
    value4 = 0u;
    do {
        value1 = value2;
        if (load<U32>(frame, 32)) {
            store<U32>(frame, 32, 0u);
        }
        value7 = U32(load<U8>((value4 + 5662400u), 0u));
        value3 = load<U32>(frame, 40);
        word0 = value3;
        value2 = value1 + 1u;
        word1 = value2;
        if (word0 >= word1) {
            value3 = load<U32>(frame, 44);
            goto done86;
        }
        value3 = value3 ? (value3 << 1) : 64u;
        do {
            value5 = value3;
            value3 = value5 << 1;
        } while (value2 > value5);
        value6 = load<U32>(frame, 44);
        value3 = allocblock(value5);
        copydest10 = copymemory(value3, value6, value1);
        freeblock(value6);
        store<U32>(frame, 44, copydest10);
        store<U32>(frame, 40, value5);
    done86:;
        store<U8>((value1 + value3), 0u, value7);
        store<U32>(frame, 36, value2);
        ++value4;
        word0 = value4;
    } while (word0 != 142u);
    value4 = U32(load<U8>(5662360u, 0));
    word0 = frame;
    value3 = load<U32>(frame, 32);
    word1 = value3;
    if (!word1) {
        value3 = load<U32>(frame, 40);
        word1 = value3;
        value5 = value1 + 2u;
        word2 = value5;
        if (word1 >= word2) {
            value3 = load<U32>(frame, 44);
            goto done96;
        }
        value3 = value3 ? (value3 << 1) : 64u;
        do {
            value1 = value3;
            value3 = value1 << 1;
        } while (value1 < value5);
        value6 = load<U32>(frame, 44);
        value3 = allocblock(value1);
        copydest11 = copymemory(value3, value6, value2);
        freeblock(value6);
        store<U32>(frame, 44, copydest11);
        store<U32>(frame, 40, value1);
    done96:;
        store<U8>((value2 + value3), 0u, value4);
        value2 = 1u;
        store<U32>(frame, 32, 1u);
        store<U32>(frame, 36, value5);
        value4 = U32(load<U8>(5662361u, 0));
        goto done94;
    }
    value1 = load<U32>(frame, 44) + value1;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (value4 << (value3 & 31))));
    value2 = load<U32>(frame, 32) + 1u;
    word1 = value2;
    if (word1 == 8u) {
        value4 = U32(load<U8>(5662361u, 0));
        goto done93;
    }
    store<U32>(frame, 32, value2);
    value4 = U32(load<U8>(5662361u, 0));
    if (!value2) goto done93;
    value5 = load<U32>(frame, 36);
done94:;
    value1 = (load<U32>(frame, 44) + value5) - 1u;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (value4 << (value2 & 31))));
    value2 = load<U32>(frame, 32) + 1u;
    word1 = value2;
    if (word1 == 8u) {
        value5 = U32(load<U8>(5662362u, 0));
        goto done100;
    }
    store<U32>(frame, 32, value2);
    value5 = U32(load<U8>(5662362u, 0));
    if (!value2) goto done100;
    value3 = load<U32>(frame, 36);
    goto done92;
done100:;
    value1 = load<U32>(frame, 40);
    word1 = value1;
    value4 = load<U32>(frame, 36);
    value3 = value4 + 1u;
    word2 = value3;
    if (word1 >= word2) {
        value1 = load<U32>(frame, 44);
        goto done102;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value2);
    copydest12 = copymemory(value1, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest12);
    store<U32>(frame, 40, value2);
done102:;
    store<U8>((value1 + value4), 0u, value5);
    value2 = 1u;
    store<U32>(frame, 32, 1u);
    store<U32>(frame, 36, value3);
    value5 = U32(load<U8>(5662363u, 0));
    goto done91;
done93:;
    value1 = load<U32>(frame, 40);
    word1 = value1;
    value5 = load<U32>(frame, 36);
    value3 = value5 + 1u;
    word2 = value3;
    if (word1 >= word2) {
        value1 = load<U32>(frame, 44);
        goto done105;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value2);
    copydest13 = copymemory(value1, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest13);
    store<U32>(frame, 40, value2);
done105:;
    store<U8>((value1 + value5), 0u, value4);
    value2 = 1u;
    store<U32>(frame, 32, 1u);
    store<U32>(frame, 36, value3);
    value5 = U32(load<U8>(5662362u, 0));
done92:;
    value1 = (load<U32>(frame, 44) + value3) - 1u;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (value5 << (value2 & 31))));
    value2 = load<U32>(frame, 32) + 1u;
    word1 = value2;
    if (word1 == 8u) {
        value5 = U32(load<U8>(5662363u, 0));
        goto done90;
    }
    store<U32>(frame, 32, value2);
    value5 = U32(load<U8>(5662363u, 0));
    if (!value2) goto done90;
    value3 = load<U32>(frame, 36);
done91:;
    value1 = (load<U32>(frame, 44) + value3) - 1u;
    store<U8>(value1, 0, (U32(load<U8>(value1, 0)) | (value5 << (value2 & 31))));
    value1 = load<U32>(frame, 32) + 1u;
    word1 = U32(value1 == 8u) ? 0u : value1;
    goto done89;
done90:;
    value1 = load<U32>(frame, 40);
    word1 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word2 = value4;
    if (word1 >= word2) {
        value1 = load<U32>(frame, 44);
        goto done109;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest14 = copymemory(value1, value6, value2);
    freeblock(value6);
    store<U32>(frame, 44, copydest14);
    store<U32>(frame, 40, value3);
done109:;
    store<U8>((value1 + value2), 0u, value5);
    store<U32>(frame, 36, value4);
    word1 = 1u;
done89:;
    value1 = word1;
    store<U32>(word0, 32, word1);
    value2 = 0u;
    value10 = load<U64>(5650816u, 0);
    value10 = (value10 << (1ull & 63)) ^ U64(S64(value10) >> (S64(63ull) & 63));
    do {
        value3 = value10 > 127ull;
        store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value3 << 7)));
        ++value2;
        value10 = value10 >> (7ull & 63);
    } while (value3);
    if (value1) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value4 = load<U32>(frame, 36);
    value5 = value4 + value2;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done114;
    }
    value3 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value5);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value1);
    copydest15 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest15);
    store<U32>(frame, 40, value1);
done114:;
    word0 = copymemory((value3 + value4), (frame + 64u), value2);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = value5 + 1u;
    word1 = value2;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done118;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value2 > value3);
    value4 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value4, value5);
    freeblock(value4);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done118:;
    store<U8>((value1 + value5), 0u, 0u);
    store<U32>(frame, 36, value2);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value4 = value5 + 2u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done122;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest16 = copymemory(value1, value6, value2);
    freeblock(value6);
    store<U32>(frame, 44, copydest16);
    store<U32>(frame, 40, value3);
done122:;
    store<U8>((value1 + value2), 0u, 0u);
    value6 = allocblock(64u);
    store<U64>(value6, 6, load<U64>(5655590u, 0));
    store<U64>(value6, 0, load<U64>(5655584u, 0));
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value7 = value5 + 3u;
    word1 = value7;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done126;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value2 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest17 = copymemory(value1, value2, value4);
    freeblock(value2);
    store<U32>(frame, 44, copydest17);
    store<U32>(frame, 40, value3);
done126:;
    store<U8>((value1 + value4), 0u, 14u);
    store<U32>(frame, 36, value7);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value8 = value5 + 17u;
    word1 = value8;
    if (word0 >= word1) {
        value4 = load<U32>(frame, 44);
        goto done130;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value1 = load<U32>(frame, 44);
    value4 = allocblock(value2);
    value3 = copymemory(value4, value1, value7);
    freeblock(value1);
    store<U32>(frame, 44, value3);
    store<U32>(frame, 40, value2);
done130:;
    value1 = value4 + value7;
    store<U64>(value1, 0, load<U64>(value6, 0));
    store<U64>(value1, 6, load<U64>(value6, 6));
    freeblock(value6);
    value5 = value5 + 18u;
    word0 = value5;
    if (word0 <= value2) {
        value1 = value4;
        goto done133;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value1 = allocblock(value3);
    value2 = copymemory(value1, value4, value8);
    freeblock(value4);
    store<U32>(frame, 44, value2);
    store<U32>(frame, 40, value3);
done133:;
    value4 = 0u;
    store<U8>((value1 + value8), 0u, 0u);
    store<U32>(frame, 36, value5);
    value3 = 128u;
    allocatedblock3 = allocblock(128u);
    value2 = copymemory(allocatedblock3, 5655600u, 85u);
    value1 = allocblock(64u);
    freeblock(0u);
    store<U8>(value1, 0, 85u);
    value5 = allocblock(128u);
    store<U8>(value5, 0, U32(load<U8>(value1, 0)));
    freeblock(value1);
    word0 = copymemory((value5 + 1u), value2, 85u);
    freeblock(value2);
    value6 = 86u;
    do {
        if ((U32(load<U8>(((value4 >> 3) + 5655600u), 0u)) >> ((value4 & 7u) & 31)) & 1u) {
            value10 = load<U64>(((value4 << 3) + 5655688u), 0u);
            value2 = 0u;
            do {
                value1 = value10 > 127ull;
                store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value1 << 7)));
                ++value2;
                value10 = value10 >> (7ull & 63);
            } while (value1);
            value7 = value2 + value6;
            if (value7 > value3) {
                value1 = value3 ? (value3 << 1) : 64u;
                do {
                    value3 = value1;
                    value1 = value3 << 1;
                } while (value3 < value7);
                allocatedblock4 = allocblock(value3);
                value1 = copymemory(allocatedblock4, value5, value6);
                freeblock(value5);
                value5 = value1;
            }
            word0 = copymemory((value5 + value6), (frame + 64u), value2);
            value6 = value7;
        }
        ++value4;
        word0 = value4;
    } while (word0 != 680u);
    value1 = 0u;
    value2 = value6;
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 64u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value3 = load<U32>(frame, 40);
    word0 = value3;
    value4 = load<U32>(frame, 36);
    value7 = value4 + value1;
    word1 = value7;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done143;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value7);
    value8 = load<U32>(frame, 44);
    value3 = allocblock(value2);
    copydest18 = copymemory(value3, value8, value4);
    freeblock(value8);
    store<U32>(frame, 44, copydest18);
    store<U32>(frame, 40, value2);
done143:;
    word0 = copymemory((value3 + value4), (frame + 64u), value1);
    store<U32>(frame, 36, value7);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value8 = value6 + value7;
    word1 = value8;
    if (word0 >= word1) {
        value4 = load<U32>(frame, 44);
        goto done147;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value8);
    value1 = load<U32>(frame, 44);
    value4 = allocblock(value2);
    value3 = copymemory(value4, value1, value7);
    freeblock(value1);
    store<U32>(frame, 44, value3);
    store<U32>(frame, 40, value2);
done147:;
    word0 = copymemory((value4 + value7), value5, value6);
    freeblock(value5);
    value5 = value8 + 1u;
    word0 = value5;
    if (word0 <= value2) {
        value1 = value4;
        goto done150;
    }
    value1 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value1 = allocblock(value3);
    value2 = copymemory(value1, value4, value8);
    freeblock(value4);
    store<U32>(frame, 44, value2);
    store<U32>(frame, 40, value3);
done150:;
    store<U8>((value1 + value8), 0u, 2u);
    store<U32>(frame, 36, value5);
    store<U64>(frame, 72, 0ull);
    store<U64>(frame, 64, 0ull);
    value1 = 0u;
    value3 = allocblock(64u);
    freeblock(0u);
    store<U32>(frame, 76, value3);
    store<U32>(frame, 72, 64u);
    store<U8>(value3, 0, 1u);
    store<U32>(frame, 68, 1u);
    value2 = load<U32>(5661144u, 0);
    do {
        value3 = value1;
        value4 = value2 > 127u;
        store<U8>((value3 + (frame + 16u)), 0u, ((value2 & 127u) | (value4 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value4);
    if (load<U32>(frame, 64)) {
        store<U32>(frame, 64, 0u);
    }
    value2 = load<U32>(frame, 72);
    word0 = value2;
    value4 = value3 + 2u;
    word1 = value4;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 76);
        goto done155;
    }
    value3 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value4);
    value5 = load<U32>(frame, 76);
    value3 = allocblock(value2);
    store<U8>(value3, 0, U32(load<U8>(value5, 0)));
    freeblock(value5);
    store<U32>(frame, 76, value3);
    store<U32>(frame, 72, value2);
done155:;
    word0 = copymemory((value3 + 1u), (frame + 16u), value1);
    value1 = 0u;
    value3 = load<U8>(5661150u, 0);
    value2 = U32(U32(value3 == 255u) ? 4294967295u : value3);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 64)) {
        store<U32>(frame, 64, 0u);
    }
    value3 = load<U32>(frame, 72);
    word0 = value3;
    value5 = value1 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 76);
        goto done160;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value5);
    value6 = load<U32>(frame, 76);
    value3 = allocblock(value2);
    copydest19 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 76, copydest19);
    store<U32>(frame, 72, value2);
done160:;
    word0 = copymemory((value3 + value4), (frame + 16u), value1);
    store<U32>(frame, 68, value5);
    value1 = 0u;
    value3 = U32(load<U8>(5661150u, 0));
    store<U32>(frame, 0, (frame + 64u));
    if (value3 == 255u) goto done164;
    store<U32>(frame, 16, frame);
    word0 = frame + 16u;
    word1 = 5661148u;
    word2 = load<U32>(((value3 << 2) + 4557480u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = load<U8>(5661153u, 0);
    value2 = U32(U32(value3 == 255u) ? 4294967295u : value3);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 64)) {
        store<U32>(frame, 64, 0u);
    }
    value3 = load<U32>(frame, 72);
    word0 = value3;
    value4 = load<U32>(frame, 68);
    value5 = value4 + value1;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 76);
        goto done167;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value5);
    value6 = load<U32>(frame, 76);
    value3 = allocblock(value2);
    copydest20 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 76, copydest20);
    store<U32>(frame, 72, value2);
done167:;
    word0 = copymemory((value3 + value4), (frame + 16u), value1);
    store<U32>(frame, 68, value5);
    value1 = 0u;
    value3 = U32(load<U8>(5661153u, 0));
    store<U32>(frame, 0, (frame + 64u));
    if (value3 == 255u) goto done164;
    store<U32>(frame, 16, frame);
    word0 = frame + 16u;
    word1 = 5661151u;
    word2 = load<U32>(((value3 << 2) + 4557480u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = load<U8>(5661156u, 0);
    value2 = U32(U32(value3 == 255u) ? 4294967295u : value3);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 64)) {
        store<U32>(frame, 64, 0u);
    }
    value3 = load<U32>(frame, 72);
    word0 = value3;
    value4 = load<U32>(frame, 68);
    value5 = value4 + value1;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 76);
        goto done172;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value5);
    value6 = load<U32>(frame, 76);
    value3 = allocblock(value2);
    copydest21 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 76, copydest21);
    store<U32>(frame, 72, value2);
done172:;
    word0 = copymemory((value3 + value4), (frame + 16u), value1);
    store<U32>(frame, 68, value5);
    value1 = 0u;
    value3 = U32(load<U8>(5661156u, 0));
    store<U32>(frame, 0, (frame + 64u));
    if (value3 == 255u) goto done164;
    store<U32>(frame, 16, frame);
    word0 = frame + 16u;
    word1 = 5661154u;
    word2 = load<U32>(((value3 << 2) + 4557480u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = load<U8>(5661159u, 0);
    value2 = U32(U32(value3 == 255u) ? 4294967295u : value3);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 64)) {
        store<U32>(frame, 64, 0u);
    }
    value3 = load<U32>(frame, 72);
    word0 = value3;
    value4 = load<U32>(frame, 68);
    value5 = value4 + value1;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 76);
        goto done177;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value5);
    value6 = load<U32>(frame, 76);
    value3 = allocblock(value2);
    copydest22 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 76, copydest22);
    store<U32>(frame, 72, value2);
done177:;
    word0 = copymemory((value3 + value4), (frame + 16u), value1);
    store<U32>(frame, 68, value5);
    value1 = 0u;
    value3 = U32(load<U8>(5661159u, 0));
    store<U32>(frame, 0, (frame + 64u));
    if (value3 == 255u) goto done164;
    store<U32>(frame, 16, frame);
    word0 = frame + 16u;
    word1 = 5661157u;
    word2 = load<U32>(((value3 << 2) + 4557480u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value2 = load<U32>(frame, 68);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value3 = load<U32>(frame, 40);
    word0 = value3;
    value5 = load<U32>(frame, 36);
    value4 = value5 + value1;
    word1 = value4;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done182;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value4);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value2);
    copydest23 = copymemory(value3, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest23);
    store<U32>(frame, 40, value2);
done182:;
    word0 = copymemory((value3 + value5), (frame + 16u), value1);
    store<U32>(frame, 36, value4);
    value2 = load<U32>(frame, 68);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value7 = load<U32>(frame, 76);
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value2 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done186;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest24 = copymemory(value1, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest24);
    store<U32>(frame, 40, value3);
done186:;
    word0 = copymemory((value1 + value4), value7, value2);
    store<U32>(frame, 68, 0u);
    store<U32>(frame, 36, value5);
    freeblock(load<U32>(frame, 76));
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done190;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done190:;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value7 = U32(load<U16>(5661164u, 0));
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value2 + 2u;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done194;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest25 = copymemory(value1, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest25);
    store<U32>(frame, 40, value3);
done194:;
    store<U8>((value1 + value4), 0u, 2u);
    store<U32>(frame, 36, value5);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value4 = value2 + 4u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done198;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest26 = copymemory(value1, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest26);
    store<U32>(frame, 40, value3);
done198:;
    store<U16>((value1 + value5), 0u, value7);
    store<U32>(frame, 36, value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = value2 + 5u;
    word1 = value2;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done202;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value2 > value3);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value4);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done202:;
    value3 = 0u;
    store<U8>((value1 + value4), 0u, 0u);
    store<U32>(frame, 36, value2);
    value2 = load<U32>(5661168u, 0);
    do {
        value4 = value3;
        value1 = value2 > 127u;
        store<U8>((value4 + (frame + 64u)), 0u, ((value2 & 127u) | (value1 << 7)));
        ++value3;
        value2 = value2 >> 7;
    } while (value1);
    value2 = 64u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 <= value4);
    allocatedblock5 = allocblock(value1);
    value6 = copymemory(allocatedblock5, (frame + 64u), value3);
    value1 = 0u;
    value2 = value3;
    do {
        value4 = value2 > 127u;
        store<U8>(((frame + 64u) + value1), 0u, ((value2 & 127u) | (value4 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value7 = load<U32>(frame, 36);
    value4 = value7 + value1;
    word1 = value4;
    if (word0 >= word1) {
        value5 = load<U32>(frame, 44);
        goto done209;
    }
    value5 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value5;
        value5 = value2 << 1;
    } while (value2 < value4);
    value8 = load<U32>(frame, 44);
    value5 = allocblock(value2);
    copydest27 = copymemory(value5, value8, value7);
    freeblock(value8);
    store<U32>(frame, 44, copydest27);
    store<U32>(frame, 40, value2);
done209:;
    word0 = copymemory((value5 + value7), (frame + 64u), value1);
    store<U32>(frame, 36, value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value3 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done213;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value7 = load<U32>(frame, 44);
    value1 = allocblock(value2);
    copydest28 = copymemory(value1, value7, value4);
    freeblock(value7);
    store<U32>(frame, 44, copydest28);
    store<U32>(frame, 40, value2);
done213:;
    word0 = copymemory((value1 + value4), value6, value3);
    store<U32>(frame, 36, value5);
    freeblock(value6);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done217;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done217:;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    owners1229((frame + 32u), 5661176u);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done221;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done221:;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    owners1229((frame + 32u), 5661200u);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done225;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done225:;
    value3 = 0u;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    store<U32>(frame, 64, 0u);
    value6 = load<U8>(5661254u, 0);
    value2 = U32(U32(value6 == 255u) ? 4294967295u : value6);
    do {
        value4 = value3;
        value1 = value2 > 127u;
        store<U8>((value4 + (frame + 16u)), 0u, ((value2 & 127u) | (value1 << 7)));
        ++value3;
        value2 = value2 >> 7;
    } while (value1);
    value5 = 64u;
    do {
        value1 = value5;
        value5 = value1 << 1;
    } while (value1 <= value4);
    value2 = allocblock(value1);
    store<U32>(frame, 76, value2);
    store<U32>(frame, 72, value1);
    word0 = copymemory(value2, (frame + 16u), value3);
    store<U32>(frame, 68, value3);
    store<U32>(frame, 56, (frame + 64u));
    if (value6 == 255u) goto done164;
    store<U32>(frame, 0, (frame + 56u));
    value1 = 0u;
    store<U64>(frame, 16, load<U64>(4557224u, 0));
    word0 = frame;
    word1 = 5661224u;
    word2 = load<U32>(((frame + 16u) + (value6 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value2 = load<U32>(frame, 68);
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 16u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value3 = load<U32>(frame, 40);
    word0 = value3;
    value5 = load<U32>(frame, 36);
    value4 = value5 + value1;
    word1 = value4;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done232;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value4);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value2);
    copydest29 = copymemory(value3, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest29);
    store<U32>(frame, 40, value2);
done232:;
    word0 = copymemory((value3 + value5), (frame + 16u), value1);
    store<U32>(frame, 36, value4);
    value2 = load<U32>(frame, 68);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value7 = load<U32>(frame, 76);
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value2 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done236;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value5);
    value6 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest30 = copymemory(value1, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest30);
    store<U32>(frame, 40, value3);
done236:;
    word0 = copymemory((value1 + value4), value7, value2);
    store<U32>(frame, 68, 0u);
    store<U32>(frame, 36, value5);
    freeblock(load<U32>(frame, 76));
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done240;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done240:;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    owners1229((frame + 32u), 5661256u);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done244;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done244:;
    value3 = 0u;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    value2 = load<U32>(5661280u, 0);
    do {
        value4 = value3;
        value1 = value2 > 127u;
        store<U8>((value4 + (frame + 64u)), 0u, ((value2 & 127u) | (value1 << 7)));
        ++value3;
        value2 = value2 >> 7;
    } while (value1);
    value2 = 64u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 <= value4);
    allocatedblock6 = allocblock(value1);
    value6 = copymemory(allocatedblock6, (frame + 64u), value3);
    value1 = 0u;
    value2 = value3;
    do {
        value4 = value2 > 127u;
        store<U8>(((frame + 64u) + value1), 0u, ((value2 & 127u) | (value4 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value2 = load<U32>(frame, 40);
    word0 = value2;
    value7 = load<U32>(frame, 36);
    value4 = value7 + value1;
    word1 = value4;
    if (word0 >= word1) {
        value5 = load<U32>(frame, 44);
        goto done251;
    }
    value5 = value2 ? (value2 << 1) : 64u;
    do {
        value2 = value5;
        value5 = value2 << 1;
    } while (value2 < value4);
    value8 = load<U32>(frame, 44);
    value5 = allocblock(value2);
    copydest31 = copymemory(value5, value8, value7);
    freeblock(value8);
    store<U32>(frame, 44, copydest31);
    store<U32>(frame, 40, value2);
done251:;
    word0 = copymemory((value5 + value7), (frame + 64u), value1);
    store<U32>(frame, 36, value4);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value3 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done255;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value7 = load<U32>(frame, 44);
    value1 = allocblock(value2);
    copydest32 = copymemory(value1, value7, value4);
    freeblock(value7);
    store<U32>(frame, 44, copydest32);
    store<U32>(frame, 40, value2);
done255:;
    word0 = copymemory((value1 + value4), value6, value3);
    store<U32>(frame, 36, value5);
    freeblock(value6);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done259;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done259:;
    store<U8>((value1 + value2), 0u, 0u);
    store<U32>(frame, 36, value4);
    owners1229((frame + 32u), 5661288u);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = load<U32>(frame, 36);
    value4 = value2 + 1u;
    word1 = value4;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done263;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value4);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value2);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
done263:;
    store<U8>((value1 + value2), 0u, 2u);
    store<U32>(frame, 36, value4);
    value2 = 0u;
    value1 = U32(load<U8>(5662336u, 0));
    value3 = allocblock(64u);
    freeblock(0u);
    if (value1) {
        store<U8>(value3, 0, 1u);
        store<F64>(value3, 1, load<F64>(5662320u, 0));
        value10 = load<U64>(5662328u, 0);
        value10 = (value10 << (1ull & 63)) ^ U64(S64(value10) >> (S64(63ull) & 63));
        do {
            value1 = value2;
            value4 = value10 > 127ull;
            store<U8>((value1 + (frame + 64u)), 0u, ((U32(value10) & 127u) | (value4 << 7)));
            value2 = value1 + 1u;
            value10 = value10 >> (7ull & 63);
        } while (value4);
        value4 = value1 + 10u;
        if (value1 < 55u) {
            value6 = value3;
            goto done269;
        }
        value1 = 128u;
        do {
            value5 = value1;
            value1 = value5 << 1;
        } while (value4 > value5);
        value6 = allocblock(value5);
        store<U8>(value6, 8, U32(load<U8>(value3, 8)));
        store<U64>(value6, 0, load<U64>(value3, 0));
        freeblock(value3);
    done269:;
        word0 = copymemory((value6 + 9u), (frame + 64u), value2);
        goto done266;
    }
    store<U8>(value3, 0, 0u);
    value4 = 1u;
    value6 = value3;
done266:;
    value1 = 0u;
    value2 = value4;
    do {
        value3 = value2 > 127u;
        store<U8>(((frame + 64u) + value1), 0u, ((value2 & 127u) | (value3 << 7)));
        ++value1;
        value2 = value2 >> 7;
    } while (value3);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value3 = load<U32>(frame, 40);
    word0 = value3;
    value7 = load<U32>(frame, 36);
    value5 = value7 + value1;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done274;
    }
    value3 = value3 ? (value3 << 1) : 64u;
    do {
        value2 = value3;
        value3 = value2 << 1;
    } while (value2 < value5);
    value8 = load<U32>(frame, 44);
    value3 = allocblock(value2);
    copydest33 = copymemory(value3, value8, value7);
    freeblock(value8);
    store<U32>(frame, 44, copydest33);
    store<U32>(frame, 40, value2);
done274:;
    word0 = copymemory((value3 + value7), (frame + 64u), value1);
    store<U32>(frame, 36, value5);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value2 = value4 + value5;
    word1 = value2;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done278;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value2 > value3);
    value7 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    copydest34 = copymemory(value1, value7, value5);
    freeblock(value7);
    store<U32>(frame, 44, copydest34);
    store<U32>(frame, 40, value3);
done278:;
    word0 = copymemory((value1 + value5), value6, value4);
    store<U32>(frame, 36, value2);
    freeblock(value6);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value4 = load<U32>(frame, 36);
    value2 = value4 + 1u;
    word1 = value2;
    if (word0 >= word1) {
        value1 = load<U32>(frame, 44);
        goto done163;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value2 > value3);
    value5 = load<U32>(frame, 44);
    value1 = allocblock(value3);
    value6 = copymemory(value1, value5, value4);
    freeblock(value5);
    store<U32>(frame, 44, value6);
    store<U32>(frame, 40, value3);
    goto done163;
done164:;
    browserhooks413();
    __builtin_trap();
done163:;
    store<U8>((value1 + value4), 0u, 1u);
    store<U32>(frame, 36, value2);
    store<U32>(frame, 56, load<U32>(frame, 44));
    store<U32>(frame, 52, value2);
    store<U32>(frame, 68, (frame + 52u));
    store<U32>(frame, 64, (frame + 56u));
    store<U32>(frame, 0, 4519748u);
    word0 = frame + 16u;
    word1 = frame;
    word2 = frame + 64u;
    word3 = load<U32>(frame, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value10 = load<U64>(frame, 16);
    value2 = 0u;
    do {
        value1 = value10 > 127ull;
        store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value1 << 7)));
        ++value2;
        value10 = value10 >> (7ull & 63);
    } while (value1);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = load<U32>(frame, 36);
    value4 = value5 + value2;
    word1 = value4;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done286;
    }
    value3 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value4);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value1);
    copydest35 = copymemory(value3, value6, value5);
    freeblock(value6);
    store<U32>(frame, 44, copydest35);
    store<U32>(frame, 40, value1);
done286:;
    word0 = copymemory((value3 + value5), (frame + 64u), value2);
    store<U32>(frame, 36, value4);
    value10 = load<U64>(frame, 24);
    value2 = 0u;
    do {
        value1 = value10 > 127ull;
        store<U8>(((frame + 64u) + value2), 0u, ((U32(value10) & 127u) | (value1 << 7)));
        ++value2;
        value10 = value10 >> (7ull & 63);
    } while (value1);
    if (load<U32>(frame, 32)) {
        store<U32>(frame, 32, 0u);
    }
    value1 = load<U32>(frame, 40);
    word0 = value1;
    value5 = value2 + value4;
    word1 = value5;
    if (word0 >= word1) {
        value3 = load<U32>(frame, 44);
        goto done291;
    }
    value3 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value3;
        value3 = value1 << 1;
    } while (value1 < value5);
    value6 = load<U32>(frame, 44);
    value3 = allocblock(value1);
    copydest36 = copymemory(value3, value6, value4);
    freeblock(value6);
    store<U32>(frame, 44, copydest36);
    store<U32>(frame, 40, value1);
done291:;
    value1 = frame + 64u;
    word0 = copymemory((value3 + value4), value1, value2);
    store<U32>(frame, 36, value5);
    store<U64>(frame, 72, 0ull);
    store<U32>(frame, 68, value5);
    store<U32>(frame, 64, load<U32>(frame, 44));
    buffers992(frame, value1, 1u);
    word1 = load<U32>(frame, 0);
    word3 = S32(load<S8>(frame, 11)) < 0;
    strings706(401984u, (word3 ? word1 : frame));
    textview{frame}.release();
    store<U32>(frame, 36, 0u);
    freeblock(load<U32>(frame, 44));
branch4:;
    clientmem::popframe(frame, 80);
}

// 原函式 2368
void indirect2368(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    value7 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value2 = load<U32>(arg1, 8);
        value4 = value2 + 1u;
        store<U32>(arg1, 8, value4);
        value3 = value2 + 2u;
        if (value5 < value3) {
            browserhooks1515(arg1, arg2, 0u);
            goto done2;
        }
        store<U32>(arg1, 8, value3);
        value4 = load<S8>((value4 + value7), 0u);
        value6 = value4 & 127u;
        if (S32(value4) >= 0) goto done3;
        if (value3 == value5) goto done3;
        value4 = 0u;
        value2 = value2 + 3u;
        word0 = value2;
        if (word0 <= value5) goto done5;
        value2 = value3;
        goto done4;
    }
    value3 = load<U32>(arg1, 8);
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        browserhooks1515(arg1, arg2, 0u);
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    value4 = load<S8>((value3 + value7), 0u);
    value6 = value4 & 127u;
    if (S32(value4) >= 0) goto done3;
    if (value2 == value5) goto done3;
    value4 = 0u;
    value3 = value3 + 2u;
    if (value5 < value3) {
        value3 = value2;
        goto done9;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done9:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done3;
    if (value3 == value5) goto done3;
    value4 = 0u;
    value2 = value3 + 1u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value3;
        goto done11;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done11:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done3;
    if (value2 == value5) goto done3;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value5 < value4) {
        value4 = value2;
        goto done13;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done13:;
    value6 = ((value3 & 127u) << 21) | value6;
    if (S32(S8(value3)) >= 0) goto done3;
    if (value4 == value5) goto done3;
    value2 = 0u;
    value3 = value4 + 1u;
    if (value5 >= value3) {
        store<U32>(arg1, 8, value3);
        word0 = U32(load<U8>((value4 + value7), 0u)) << 28;
        goto done15;
    }
    word0 = 0u;
done15:;
    value6 = word0 | value6;
    goto done3;
done5:;
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done4:;
    value6 = ((value4 & 127u) << 7) | value6;
    if (S32(S8(value4)) >= 0) goto done3;
    if (value2 == value5) goto done3;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value5 < value3) {
        value3 = value2;
        goto done16;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done16:;
    value6 = ((value4 & 127u) << 14) | value6;
    if (S32(S8(value4)) >= 0) goto done3;
    if (value3 == value5) goto done3;
    value2 = 0u;
    value4 = value3 + 1u;
    if (value5 < value4) {
        value4 = value3;
        goto done18;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done18:;
    value6 = ((value2 & 127u) << 21) | value6;
    if (S32(S8(value2)) >= 0) goto done3;
    if (value4 == value5) goto done3;
    value2 = 0u;
    value3 = value4 + 1u;
    if (value5 >= value3) {
        store<U32>(arg1, 8, value3);
        word0 = U32(load<U8>((value4 + value7), 0u)) << 28;
        goto done20;
    }
    word0 = 0u;
done20:;
    value6 = word0 | value6;
done3:;
    if (value6 > 2u) goto done2;
    browserhooks1515(arg1, arg2, value6);
    switch ((value6 - 1u)) {
        case 0: goto done22;
        case 1: goto done21;
        default: goto done2;
    }
done22:;
    recordwriters856((frame + 8u), arg1);
    arg1 = U32(load<U16>(frame, 8));
    value2 = load<U8>(arg2, 12);
    word0 = value2;
    if (word0 != 255u) {
        if (value2 == 1u) {
            store<U16>(arg2, 0, arg1);
            goto done2;
        }
        word0 = frame + 16u;
        word1 = arg2;
        word2 = load<U32>(((value2 << 2) + 4428400u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg2, 12, 1u);
    store<U16>(arg2, 0, arg1);
    goto done2;
done21:;
    value7 = load<U32>(arg1, 0);
    value5 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        value6 = 0u;
        store<U32>(arg1, 12, 0u);
        value2 = load<U32>(arg1, 8);
        value3 = value2 + 1u;
        store<U32>(arg1, 8, value3);
        value4 = value2 + 2u;
        if (value4 > value5) goto done25;
        store<U32>(arg1, 8, value4);
        value3 = load<S8>((value3 + value7), 0u);
        value6 = value3 & 127u;
        if (S32(value3) >= 0) goto done25;
        if (value4 == value5) goto done25;
        value3 = 0u;
        value2 = value2 + 3u;
        word0 = value2;
        if (word0 <= value5) goto done27;
        value2 = value4;
        goto done26;
    }
    value6 = 0u;
    value2 = load<U32>(arg1, 8);
    value4 = value2 + 1u;
    if (value4 > value5) goto done25;
    store<U32>(arg1, 8, value4);
    value3 = load<S8>((value2 + value7), 0u);
    value6 = value3 & 127u;
    if (S32(value3) >= 0) goto done25;
    if (value4 == value5) goto done25;
    value3 = 0u;
    value2 = value2 + 2u;
    word1 = value2;
    if (value5 < word1) {
        value2 = value4;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done29:;
    value6 = ((value3 & 127u) << 7) | value6;
    if (S32(S8(value3)) >= 0) goto done25;
    if (value2 == value5) goto done25;
    value3 = value2 + 1u;
    if (value3 > value5) goto done25;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done25;
    if (value3 == value5) goto done25;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done25;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done25;
    if (value2 == value5) goto done25;
    ++value2;
    word0 = value2;
    if (word0 > value5) goto done25;
    store<U32>(arg1, 8, value2);
    goto done25;
done27:;
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done26:;
    value6 = ((value3 & 127u) << 7) | value6;
    if (S32(S8(value3)) >= 0) goto done25;
    if (value2 == value5) goto done25;
    value3 = value2 + 1u;
    if (value3 > value5) goto done25;
    store<U32>(arg1, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done25;
    if (value3 == value5) goto done25;
    value2 = value3 + 1u;
    word0 = value2;
    if (word0 > value5) goto done25;
    store<U32>(arg1, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) goto done25;
    if (value2 == value5) goto done25;
    ++value2;
    word0 = value2;
    if (word0 > value5) goto done25;
    store<U32>(arg1, 8, value2);
done25:;
    arg1 = load<U8>(arg2, 12);
    if (arg1 != 255u) {
        if (arg1 == 2u) goto done31;
        word0 = frame + 24u;
        word1 = arg2;
        word2 = load<U32>(((arg1 << 2) + 4428400u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(arg2, 12, 2u);
done31:;
    store<U8>(arg2, 0, value6);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2398
void indirect2398(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 20);
    if (value4 != 255u) {
        if (value4 == 2u) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 20, 2u);
    store<U32>(arg1, 0, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2399
void indirect2399(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg1, 0);
    value4 = load<U8>(arg1, 20);
    if (value4 != 255u) {
        if (!value4) {
            store<U32>(arg2, 0, load<U32>(arg3, 0));
            goto done2;
        }
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(((value4 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    arg2 = load<U32>(arg3, 0);
    store<U8>(arg1, 20, 0u);
    store<U32>(arg1, 0, arg2);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2422
void indirect2422(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 word0, word1, word2, word3;
    U64 value13 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(input, 1816);
    word0 = value1;
    if (!word0) goto done2;
    if (load<U32>(value1, 104) != 2u) goto done2;
    word0 = load<U32>((input + 1432u), 0u);
    if (word0 < ((load<U32>((input + 1428u), 0u)) - 1u)) goto done3;
    value2 = load<U32>((input + 1416u), 0u);
    word0 = value2;
    if (!word0) goto done2;
    value6 = load<U32>((input + 1436u), 0u);
    value7 = load<U32>((input + 1424u), 0u);
    value1 = value7;
    word0 = value1;
    value4 = value2;
    do {
        word0 = value1;
        value5 = value4 >> 1;
        value1 = value1 + (value5 << 4);
        value11 = load<U32>(value1, 0) > value6;
        value1 = value11 ? word0 : (value1 + 16u);
        value4 = value11 ? value5 : (value4 + (value5 ^ 4294967295u));
    } while (value4);
    if (value1 == (value7 + (value2 << 4))) goto done2;
    if (!U32(load<U8>((input + 1832u), 0u))) goto done3;
    time_ms = clockms();
    if (!U32((time_ms - load<F64>(input, 1824)) > 200.0)) goto done2;
done3:;
    store<F64>(input, 1824, clockms());
    if (!U32(load<U8>((input + 1832u), 0u))) {
        store<U8>(input, 1832, 1u);
    }
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    value1 = load<U32>(input, 1816);
    word0 = value1;
    word1 = frame + 8u;
    word2 = 1u;
    word3 = load<U32>(value1, 0);
    word3 = load<U32>(word3, 28);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value1 = load<U32>(input, 1796);
    value4 = 0u;
    do {
        value2 = value1 > 127u;
        store<U8>(((frame + 24u) + value4), 0u, ((value1 & 127u) | (value2 << 7)));
        ++value4;
        value1 = value1 >> 7;
    } while (value2);
    if (load<U32>(frame, 8)) {
        store<U32>(frame, 8, 0u);
    }
    value1 = load<U32>(frame, 16);
    word0 = value1;
    value5 = load<U32>(frame, 12);
    value8 = value5 + value4;
    if (word0 >= value8) {
        value2 = load<U32>(frame, 20);
        goto done8;
    }
    value2 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value2;
        value2 = value1 << 1;
    } while (value1 < value8);
    value6 = load<U32>(frame, 20);
    value2 = allocblock(value1);
    copydest = copymemory(value2, value6, value5);
    freeblock(value6);
    store<U32>(frame, 20, copydest);
    store<U32>(frame, 16, value1);
done8:;
    word0 = copymemory((value2 + value5), (frame + 24u), value4);
    store<U32>(frame, 12, value8);
    value6 = load<U32>((input + 1424u), 0u);
    value5 = load<U32>((input + 1416u), 0u);
    value7 = value6 + (value5 << 4);
    value11 = 0u;
    if (!value5) goto done13;
    value9 = load<U32>((input + 1436u), 0u);
    value1 = value6;
    value4 = value5;
    do {
        word0 = value1;
        value2 = value4 >> 1;
        value1 = value1 + (value2 << 4);
        value10 = load<U32>(value1, 0) > value9;
        value1 = value10 ? word0 : (value1 + 16u);
        value4 = value10 ? value2 : (value4 + (value2 ^ 4294967295u));
    } while (value4);
    if (value1 != value7) {
        value9 = value8;
        value7 = value1;
        do {
            value2 = load<U32>(input, 1432);
            value1 = load<U32>(value7, 0);
            store<U32>(input, 1432, U32(U32(value1 < value2) ? value2 : value1));
            word2 = load<U8>(value7, 12);
            value1 = word2 ? value1 : 0u;
            value4 = 0u;
            do {
                value2 = value1 > 127u;
                store<U8>(((frame + 24u) + value4), 0u, ((value1 & 127u) | (value2 << 7)));
                ++value4;
                value1 = value1 >> 7;
            } while (value2);
            if (load<U32>(frame, 8)) {
                store<U32>(frame, 8, 0u);
            }
            value1 = load<U32>(frame, 16);
            word0 = value1;
            value5 = value4 + value9;
            if (word0 >= value5) {
                value2 = load<U32>(frame, 20);
                goto done19;
            }
            value2 = value1 ? (value1 << 1) : 64u;
            do {
                value1 = value2;
                value2 = value1 << 1;
            } while (value1 < value5);
            value6 = load<U32>(frame, 20);
            value2 = allocblock(value1);
            copydest2 = copymemory(value2, value6, value9);
            freeblock(value6);
            store<U32>(frame, 20, copydest2);
            store<U32>(frame, 16, value1);
        done19:;
            word0 = copymemory((value2 + value9), (frame + 24u), value4);
            store<U32>(frame, 12, value5);
            value1 = load<U32>(value7, 4);
            value10 = load<U32>(value1, 12);
            value2 = load<U32>(value1, 4);
            if (load<U32>(frame, 8)) {
                store<U32>(frame, 8, 0u);
            }
            value1 = load<U32>(frame, 16);
            word0 = value1;
            value9 = value2 + value5;
            if (word0 >= value9) {
                value4 = load<U32>(frame, 20);
                goto done23;
            }
            value4 = value1 ? (value1 << 1) : 64u;
            do {
                value1 = value4;
                value4 = value1 << 1;
            } while (value1 < value9);
            value6 = load<U32>(frame, 20);
            value4 = allocblock(value1);
            copydest3 = copymemory(value4, value6, value5);
            freeblock(value6);
            store<U32>(frame, 20, copydest3);
            store<U32>(frame, 16, value1);
        done23:;
            word0 = copymemory((value4 + value5), value10, value2);
            store<U32>(frame, 12, value9);
            value7 = value7 + 16u;
            word0 = value7;
            value6 = load<U32>(input, 1424);
            word1 = value6;
            value5 = load<U32>(input, 1416);
            word2 = value5;
        } while (word0 != (word1 + (word2 << 4)));
    }
    if (!value5) goto done13;
    value1 = value6;
    do {
        if (!load<U8>(value1, 12)) {
            value11 = value5;
            goto done12;
        }
        value1 = value1 + 16u;
        word0 = value1;
    } while (word0 != value7);
    value2 = value7;
    goto done11;
done13:;
    value1 = value6;
done12:;
    if (value1 == value7) goto done28;
    value4 = value1 + 16u;
    word0 = value4;
    if (word0 == value7) goto done28;
    value2 = value1;
    do {
        if (load<U8>((value1 + 28u), 0u)) {
            store<U32>(value2, 0, load<U32>(value4, 0));
            value13 = load<U64>((value1 + 20u), 0u);
            store<U64>(value1, 20, 0ull);
            value5 = load<U32>(value2, 8);
            store<U64>(value2, 4, value13);
            if (!value5) goto done31;
            value6 = load<U32>(value5, 4);
            store<U32>(value5, 4, (value6 - 1u));
            if (value6) goto done31;
            word0 = value5;
            word1 = load<U32>(value5, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value5);
        done31:;
            store<U8>(value2, 12, U32(load<U8>(value1, 28)));
            value2 = value2 + 16u;
        }
        value1 = value4;
        value4 = value1 + 16u;
        word0 = value4;
    } while (word0 != value7);
    value5 = load<U32>(input, 1416);
    value6 = load<U32>(input, 1424);
    goto done11;
done28:;
    value5 = value11;
    value2 = value1;
done11:;
    value5 = value6 + (value5 << 4);
    if (value2 != value5) {
        value1 = value2;
        do {
            value4 = load<U32>(value1, 8);
            word0 = value4;
            if (!word0) goto done34;
            value7 = load<U32>(value4, 4);
            store<U32>(value4, 4, (value7 - 1u));
            if (value7) goto done34;
            word0 = value4;
            word1 = load<U32>(value4, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value4);
        done34:;
            value1 = value1 + 16u;
            word0 = value1;
        } while (word0 != value5);
    }
    store<U32>(input, 1416, U32(S32((value2 - value6)) >> (4 & 31)));
    value2 = load<U32>(frame, 12);
    word0 = value2;
    if (word0 == value8) goto done35;
    value4 = value2 - value8;
    value5 = value4 & 1u;
    value1 = 0u;
    if ((value8 + 1u) != value2) {
        value2 = value4 & 4294967294u;
        do {
            value4 = (load<U32>(frame, 20) + value8) + value1;
            word1 = load<U8>(value4, 0);
            store<U8>(value4, 0, (word1 ^ U32(load<U8>(((value1 & 254u) + 443584u), 0u))));
            value4 = value1 | 1u;
            value6 = value4 + (load<U32>(frame, 20) + value8);
            word1 = load<U8>(value6, 0);
            store<U8>(value6, 0, (word1 ^ U32(load<U8>(((value4 & 255u) + 443584u), 0u))));
            value1 = value1 + 2u;
            word0 = value1;
        } while (word0 != value2);
    }
    if (!value5) goto done35;
    value2 = (load<U32>(frame, 20) + value8) + value1;
    word1 = load<U8>(value2, 0);
    store<U8>(value2, 0, (word1 ^ U32(load<U8>(((value1 & 255u) + 443584u), 0u))));
done35:;
    input = load<U32>(input, 1816);
    word0 = input;
    word1 = load<U32>(frame, 20);
    word2 = load<U32>(frame, 12);
    word3 = load<U32>(input, 0);
    word3 = load<U32>(word3, 20);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U32>(frame, 12, 0u);
    freeblock(load<U32>(frame, 20));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2450
void indirect2450() {
    U32 value0 = 0, word0, word1;
    value0 = load<U32>(5471352u, 0);
    store<U32>(5471352u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471348u, 0);
    store<U32>(5471348u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471344u, 0);
    store<U32>(5471344u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471340u, 0);
    store<U32>(5471340u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471336u, 0);
    store<U32>(5471336u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471332u, 0);
    store<U32>(5471332u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471328u, 0);
    store<U32>(5471328u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471324u, 0);
    store<U32>(5471324u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471320u, 0);
    store<U32>(5471320u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471316u, 0);
    store<U32>(5471316u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471312u, 0);
    store<U32>(5471312u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471308u, 0);
    store<U32>(5471308u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471304u, 0);
    store<U32>(5471304u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471300u, 0);
    store<U32>(5471300u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471296u, 0);
    store<U32>(5471296u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471292u, 0);
    store<U32>(5471292u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471288u, 0);
    store<U32>(5471288u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471284u, 0);
    store<U32>(5471284u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471280u, 0);
    store<U32>(5471280u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value0 = load<U32>(5471276u, 0);
    store<U32>(5471276u, 0, 0u);
    if (value0) {
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{5471224u}.release();
}

// 原函式 2452
void indirect2452(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(5704472u, 0);
    word0 = value1;
    value9 = load<U32>(5704468u, 0);
    value10 = value9 + 1u;
    if (word0 >= value10) {
        value6 = load<U32>(5704476u, 0);
        goto done2;
    }
    value1 = value1 ? (value1 << 1) : 1u;
    do {
        value4 = value1;
        value1 = value4 << 1;
    } while (value4 < value10);
    value11 = load<U32>(5704476u, 0);
    value6 = allocblock((value4 << 7));
    if (value9) {
        do {
            value3 = value7 << 7;
            value1 = value6 + value3;
            value2 = value3 + value11;
            store<U64>(value1, 0, load<U64>(value2, 0));
            store<U64>(value1, 16, load<U64>(value2, 16));
            store<U64>(value1, 8, load<U64>(value2, 8));
            value3 = load<U32>(value2, 24);
            store<U32>(value2, 24, 0u);
            store<U32>(value1, 24, value3);
            store<U64>(value1, 28, load<U64>(value2, 28));
            store<U64>(value1, 36, load<U64>(value2, 36));
            store<U64>(value1, 44, load<U64>(value2, 44));
            store<U64>(value1, 52, load<U64>(value2, 52));
            store<U64>(value1, 60, load<U64>(value2, 60));
            store<U8>(value1, 120, 0u);
            store<U8>(value1, 72, 0u);
            if (!load<U8>(value2, 120)) goto done7;
            store<U64>(value1, 72, load<U64>(value2, 72));
            store<U32>(value1, 80, load<U32>(value2, 80));
            store<U32>(value1, 84, load<U32>(value2, 84));
            store<U32>(value1, 88, load<U32>(value2, 88));
            store<U32>(value2, 88, 0u);
            store<U64>(value2, 80, 0ull);
            value3 = load<U32>(value2, 112);
            if (!value3) {
                store<U32>(value1, 112, 0u);
                goto done8;
            }
            if ((value2 + 96u) == value3) {
                value3 = value1 + 96u;
                store<U32>(value1, 112, value3);
                value8 = load<U32>(value2, 112);
                word0 = value8;
                word1 = value3;
                word2 = load<U32>(value8, 0);
                word2 = load<U32>(word2, 12);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                goto done8;
            }
            store<U32>(value1, 112, value3);
            store<U32>(value2, 112, 0u);
        done8:;
            store<U8>(value1, 120, 1u);
            if (!load<U8>(value2, 120)) goto done7;
            value3 = load<U32>(value2, 112);
            word0 = value3;
            value1 = value2 + 96u;
            if (word0 == value1) {
                word0 = load<U32>(value1, 0) + 16u;
                goto done12;
            }
            if (value3) {
                value1 = value3;
                word0 = load<U32>(value1, 0) + 20u;
            done12:;
                value8 = word0;
                word0 = value1;
                word1 = load<U32>(value8, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            store<U32>(value2, 80, 0u);
            freeblock(load<U32>(value2, 88));
        done7:;
            value1 = load<U32>(value2, 24);
            store<U32>(value2, 24, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            ++value7;
            word0 = value7;
        } while (word0 < load<U32>(5704468u, 0));
    }
    freeblock(value11);
    store<U32>(5704476u, 0, value6);
    store<U32>(5704472u, 0, value4);
done2:;
    value1 = value6 + (value9 << 7);
    store<U64>(value1, 4, 3267887104ull);
    store<U32>(value1, 0, input);
    const F64 time_ms = clockms();
    store<U8>(value1, 120, 0u);
    store<U8>(value1, 72, 0u);
    store<U32>(value1, 24, 0u);
    store<F64>(value1, 16, time_ms);
    input = localization2483(input, 1u);
    value4 = load<U32>(value1, 24);
    store<U32>(value1, 24, input);
    if (value4) {
        word0 = value4;
        word1 = load<U32>(value4, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        input = load<U32>(value1, 24);
    }
    store<U64>(value1, 28, 9187343240976269312ull);
    store<U64>(value1, 36, 9187343240976269312ull);
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    word0 = frame + 8u;
    word1 = input;
    word2 = value1 + 28u;
    word3 = load<U32>(input, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U64>(value1, 60, load<U64>(frame, 24));
    store<U64>(value1, 52, load<U64>(frame, 16));
    store<U64>(value1, 44, load<U64>(frame, 8));
    store<U32>(5704468u, 0, value10);
    clientmem::popframe(frame, 32);
}

// 原函式 2455
void indirect2455(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(6302884u, 0);
    if (!value5) goto done2;
    word0 = load<U32>(6302880u, 0);
    word1 = (value5 - 1u) & arg1;
    value8 = __builtin_popcountg(value5);
    if (value8 <= 1u) goto done3;
    word1 = arg1;
    if (arg1 < value5) goto done3;
    word1 = urem(arg1, value5);
done3:;
    value7 = word1;
    value4 = load<U32>((word0 + (word1 << 2)), 0u);
    if (!value4) goto done2;
    value3 = load<U32>(value4, 0);
    if (!value3) goto done2;
    if (value8 <= 1u) {
        value2 = value5 - 1u;
        do {
            value4 = load<U32>(value3, 4);
            if (arg1 != value4) {
                if ((value2 & value4) == value7) goto done7;
                goto done2;
            }
            if (load<U32>(value3, 8) == arg1) goto done4;
        done7:;
            value3 = load<U32>(value3, 0);
        } while (value3);
        goto done2;
    }
    do {
        value4 = load<U32>(value3, 4);
        if (arg1 != value4) {
            if (value4 >= value5) {
                word0 = urem(value4, value5);
                goto done12;
            }
            word0 = value4;
        done12:;
            if (word0 == value7) goto done10;
            goto done2;
        }
        if (load<U32>(value3, 8) == arg1) goto done4;
    done10:;
        value3 = load<U32>(value3, 0);
    } while (value3);
    goto done2;
done4:;
    value4 = load<U32>(value3, 32);
    if (!value4) {
        store<U32>(frame, 16, 0u);
        goto done13;
    }
    if ((value3 + 16u) == value4) {
        store<U32>(frame, 16, frame);
        word0 = value4;
        word1 = frame;
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg1 = load<U32>(value3, 4);
        value5 = load<U32>(6302884u, 0);
        value8 = U32(__builtin_popcountg(value5));
        goto done13;
    }
    store<U32>(frame, 16, value4);
    store<U32>(value3, 32, 0u);
done13:;
    if (value8 <= 1u) {
        arg1 = (value5 - 1u) & arg1;
        goto done16;
    }
    if (arg1 < value5) goto done16;
    arg1 = urem(arg1, value5);
done16:;
    value7 = load<U32>(6302880u, 0) + (arg1 << 2);
    value2 = load<U32>(value7, 0);
    do {
        value4 = value2;
        value2 = load<U32>(value4, 0);
        word0 = value2;
    } while (word0 != value3);
    if (value4 != 6302888u) {
        value2 = load<U32>(value4, 4);
        if (value8 <= 1u) {
            value2 = value2 & (value5 - 1u);
            goto done21;
        }
        if (value2 < value5) goto done21;
        value2 = urem(value2, value5);
    done21:;
        if (arg1 == value2) goto done19;
    }
    value2 = load<U32>(value3, 0);
    if (value2) {
        value2 = load<U32>(value2, 4);
        if (value8 <= 1u) {
            value2 = value2 & (value5 - 1u);
            goto done24;
        }
        if (value2 < value5) goto done24;
        value2 = urem(value2, value5);
    done24:;
        if (arg1 == value2) goto done19;
    }
    store<U32>(value7, 0, 0u);
done19:;
    word0 = value4;
    word1 = 0u;
    value7 = load<U32>(value3, 0);
    if (!value7) goto done26;
    value2 = load<U32>(value7, 4);
    if (value8 <= 1u) {
        value2 = value2 & (value5 - 1u);
        goto done27;
    }
    if (value2 < value5) goto done27;
    value2 = urem(value2, value5);
done27:;
    word1 = value7;
    if (arg1 == value2) goto done26;
    store<U32>((load<U32>(6302880u, 0) + (value2 << 2)), 0u, value4);
    word1 = load<U32>(value3, 0);
done26:;
    store<U32>(word0, 0, word1);
    store<U32>(value3, 0, 0u);
    store<U32>(6302892u, 0, (load<U32>(6302892u, 0) - 1u));
    value4 = load<U32>(value3, 32);
    word0 = value4;
    arg1 = value3 + 16u;
    if (word0 == arg1) {
        word0 = load<U32>(arg1, 0) + 16u;
        goto done30;
    }
    if (value4) {
        arg1 = value4;
        word0 = load<U32>(arg1, 0) + 20u;
    done30:;
        value4 = word0;
        word0 = arg1;
        word1 = load<U32>(value4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(value3);
    arg1 = load<U32>(frame, 16);
    if (!arg1) goto done2;
    store<U32>(frame, 28, arg2);
    word0 = arg1;
    word1 = frame + 28u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = load<U32>(frame, 16);
    if (frame == value3) {
        value3 = frame;
        word0 = load<U32>(value3, 0) + 16u;
        goto done32;
    }
    if (!value3) goto done2;
    word0 = load<U32>(value3, 0) + 20u;
done32:;
    arg1 = word0;
    word0 = value3;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2456
void indirect2456(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(6302856u, 0);
    if (!value5) goto done2;
    word0 = load<U32>(6302852u, 0);
    word1 = (value5 - 1u) & arg1;
    value8 = __builtin_popcountg(value5);
    if (value8 <= 1u) goto done3;
    word1 = arg1;
    if (arg1 < value5) goto done3;
    word1 = urem(arg1, value5);
done3:;
    value7 = word1;
    value4 = load<U32>((word0 + (word1 << 2)), 0u);
    if (!value4) goto done2;
    value3 = load<U32>(value4, 0);
    if (!value3) goto done2;
    if (value8 <= 1u) {
        value2 = value5 - 1u;
        do {
            value4 = load<U32>(value3, 4);
            if (arg1 != value4) {
                if ((value2 & value4) == value7) goto done7;
                goto done2;
            }
            if (load<U32>(value3, 8) == arg1) goto done4;
        done7:;
            value3 = load<U32>(value3, 0);
        } while (value3);
        goto done2;
    }
    do {
        value4 = load<U32>(value3, 4);
        if (arg1 != value4) {
            if (value4 >= value5) {
                word0 = urem(value4, value5);
                goto done12;
            }
            word0 = value4;
        done12:;
            if (word0 == value7) goto done10;
            goto done2;
        }
        if (load<U32>(value3, 8) == arg1) goto done4;
    done10:;
        value3 = load<U32>(value3, 0);
    } while (value3);
    goto done2;
done4:;
    value4 = load<U32>(value3, 32);
    if (!value4) {
        store<U32>(frame, 16, 0u);
        goto done13;
    }
    if ((value3 + 16u) == value4) {
        store<U32>(frame, 16, frame);
        word0 = value4;
        word1 = frame;
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg1 = load<U32>(value3, 4);
        value5 = load<U32>(6302856u, 0);
        value8 = U32(__builtin_popcountg(value5));
        goto done13;
    }
    store<U32>(frame, 16, value4);
    store<U32>(value3, 32, 0u);
done13:;
    if (value8 <= 1u) {
        arg1 = (value5 - 1u) & arg1;
        goto done16;
    }
    if (arg1 < value5) goto done16;
    arg1 = urem(arg1, value5);
done16:;
    value7 = load<U32>(6302852u, 0) + (arg1 << 2);
    value2 = load<U32>(value7, 0);
    do {
        value4 = value2;
        value2 = load<U32>(value4, 0);
        word0 = value2;
    } while (word0 != value3);
    if (value4 != 6302860u) {
        value2 = load<U32>(value4, 4);
        if (value8 <= 1u) {
            value2 = value2 & (value5 - 1u);
            goto done21;
        }
        if (value2 < value5) goto done21;
        value2 = urem(value2, value5);
    done21:;
        if (arg1 == value2) goto done19;
    }
    value2 = load<U32>(value3, 0);
    if (value2) {
        value2 = load<U32>(value2, 4);
        if (value8 <= 1u) {
            value2 = value2 & (value5 - 1u);
            goto done24;
        }
        if (value2 < value5) goto done24;
        value2 = urem(value2, value5);
    done24:;
        if (arg1 == value2) goto done19;
    }
    store<U32>(value7, 0, 0u);
done19:;
    word0 = value4;
    word1 = 0u;
    value7 = load<U32>(value3, 0);
    if (!value7) goto done26;
    value2 = load<U32>(value7, 4);
    if (value8 <= 1u) {
        value2 = value2 & (value5 - 1u);
        goto done27;
    }
    if (value2 < value5) goto done27;
    value2 = urem(value2, value5);
done27:;
    word1 = value7;
    if (arg1 == value2) goto done26;
    store<U32>((load<U32>(6302852u, 0) + (value2 << 2)), 0u, value4);
    word1 = load<U32>(value3, 0);
done26:;
    store<U32>(word0, 0, word1);
    store<U32>(value3, 0, 0u);
    store<U32>(6302864u, 0, (load<U32>(6302864u, 0) - 1u));
    value4 = load<U32>(value3, 32);
    word0 = value4;
    arg1 = value3 + 16u;
    if (word0 == arg1) {
        word0 = load<U32>(arg1, 0) + 16u;
        goto done30;
    }
    if (value4) {
        arg1 = value4;
        word0 = load<U32>(arg1, 0) + 20u;
    done30:;
        value4 = word0;
        word0 = arg1;
        word1 = load<U32>(value4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    freeblock(value3);
    arg1 = load<U32>(frame, 16);
    if (!arg1) goto done2;
    store<U32>(frame, 28, arg2);
    word0 = arg1;
    word1 = frame + 28u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    value3 = load<U32>(frame, 16);
    if (frame == value3) {
        value3 = frame;
        word0 = load<U32>(value3, 0) + 16u;
        goto done32;
    }
    if (!value3) goto done2;
    word0 = load<U32>(value3, 0) + 20u;
done32:;
    arg1 = word0;
    word0 = value3;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2468
void indirect2468(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    value3 = load<U32>(6368896u, 0);
    word0 = value3;
    value6 = load<U32>(6368892u, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value4 = load<U32>(6368900u, 0);
        goto done2;
    }
    value1 = value3 ? (value3 << 1) : 1u;
    do {
        value3 = value1;
        value1 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(6368900u, 0);
    value4 = allocblock((value3 * 304u));
    if (value6) {
        do {
            value1 = value9 * 304u;
            value2 = value4 + value1;
            value1 = value1 + value8;
            store<U64>(value2, 0, load<U64>(value1, 0));
            store<U32>(value2, 16, load<U32>(value1, 16));
            store<U64>(value2, 8, load<U64>(value1, 8));
            recordwriters432((value2 + 20u), (value1 + 20u));
            store<U8>(value2, 300, U32(load<U8>(value1, 300)));
            store<U32>(value2, 296, load<U32>(value1, 296));
            word0 = browserhooks398((value1 + 264u));
            value2 = load<U32>(value1, 228);
            store<U32>(value1, 228, 0u);
            if (value2) {
                word0 = value2;
                word1 = load<U32>(value2, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            textview{value1, 196}.release();
            textview{value1, 144}.release();
            textview{value1, 84}.release();
            value5 = load<U32>(value1, 52);
            if (value5) {
                store<U32>(value5, 0, (load<U32>(value5, 0) - 1u));
                value2 = load<U32>(value1, 60);
                value10 = load<U32>(value1, 56);
                if (value10) {
                    store<U32>(value10, 8, value2);
                    value2 = load<U32>(value1, 60);
                    goto done12;
                }
                store<U32>(value5, 4, value2);
            done12:;
                store<U32>((value2 ? (value2 + 4u) : (value5 + 8u)), 0u, value10);
                store<U32>(value1, 52, 0u);
                store<U32>(value1, 56, 0u);
                store<U32>(value1, 60, 0u);
            }
            ++value9;
            word0 = value9;
        } while (word0 < load<U32>(6368892u, 0));
    }
    freeblock(value8);
    store<U32>(6368900u, 0, value4);
    store<U32>(6368896u, 0, value3);
done2:;
    value3 = value4 + (value6 * 304u);
    store<U64>(value3, 0, load<U64>(input, 0));
    store<U32>(value3, 16, load<U32>(input, 16));
    store<U64>(value3, 8, load<U64>(input, 8));
    recordwriters432((value3 + 20u), (input + 20u));
    store<U8>(value3, 300, U32(load<U8>(input, 300)));
    store<U32>(value3, 296, load<U32>(input, 296));
    store<U32>(6368892u, 0, value7);
}

// 原函式 2473
U32 indirect2473(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(arg2, 0)) goto done2;
    if (load<U8>(arg1, 128)) goto done2;
    if (U32(load<U8>(arg2, 1)) > 7u) goto done2;
    arg2 = U32(load<U16>(arg2, 0));
    clientstate::ensurediscovery();
    if (!(arg2 & 255u)) goto done2;
    value3 = arg2 >> 8;
    if (value3 > 7u) goto done2;
    if (value3 ? 0u : U32((arg2 & 255u) == 1u)) goto done2;
    if (!load<U8>(5662554u, 0)) goto done2;
    if (clientstate::discoveryinit::get()) goto done5;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done5;
    strings394();
    clientstate::discoveryloaded::set(1u);
done5:;
    if (!clientstate::discoveryactive::get()) goto done2;
    store<U16>(frame, 8, arg2);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 20);
    store<U16>(frame, 6, arg2);
    value4 = U32((reinterpret_cast<U32(*)(U32, U32)>(value3)(arg1, (frame + 6u))) > 4u);
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 2475
void indirect2475(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U64 value10 = 0, wide0;
    value6 = load<U32>(6303272u, 0);
    value8 = load<U32>(6303264u, 0);
    value7 = load<U32>(6303260u, 0);
    value2 = (input + 16u) & 4294967288u;
    allocatedblock = newblock((value2 + (input << 5)));
    store<U32>(6303260u, 0, allocatedblock);
    store<U32>(6303264u, 0, (allocatedblock + value2));
    store<U8>(((fillmemory(allocatedblock, 128u, (input + 8u))) + input), 0u, 255u);
    store<U32>(6303272u, 0, input);
    store<U32>(6303276u, 0, U32(U32(U32(input == 7u) ? 6u : (input - (input >> 3))) - load<U32>(6303268u, 0)));
    if (value6) {
        do {
            if (S32(U32(load<S8>((value4 + value7), 0u))) < 0) goto done4;
            value3 = 0u;
            value5 = load<U32>(6303260u, 0);
            value1 = load<U32>(6303272u, 0);
            value2 = value8 + (value4 << 5);
            value10 = U64(load<U32>(value2, 0)) * 3432918353ull;
            value9 = U32(((value10 >> (32ull & 63)) ^ value10));
            input = value1 & (value9 >> 7);
            value10 = load<U64>((value5 + input), 0u);
            value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value10) {
                do {
                    value3 = value3 + 8u;
                    input = (value3 + input) & value1;
                    value10 = load<U64>((value5 + input), 0u);
                    value10 = (value10 & ((value10 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide0 = value10;
                } while (!wide0);
            }
            input = ((U32(U64(__builtin_ctzg(value10, 64))) >> 3) + input) & value1;
            value3 = value9 & 127u;
            store<U8>((value5 + input), 0u, value3);
            store<U8>((((value1 & 7u) + ((input - 8u) & value1)) + value5), 1u, value3);
            input = load<U32>(6303264u, 0) + (input << 5);
            store<U32>(input, 0, load<U32>(value2, 0));
            value1 = load<U32>(value2, 24);
            if (!value1) {
                store<U32>(input, 24, 0u);
                goto done8;
            }
            if (!(value1 != (value2 + 8u))) {
                word0 = input;
                input = input + 8u;
                store<U32>(word0, 24, input);
                value1 = load<U32>(value2, 24);
                word0 = value1;
                word1 = input;
                word2 = load<U32>(value1, 0);
                word2 = load<U32>(word2, 12);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            done8:;
                value1 = load<U32>(value2, 24);
                word0 = value1;
                input = value2 + 8u;
                if (word0 == input) {
                    word0 = load<U32>(input, 0) + 16u;
                    goto done10;
                }
                if (!value1) goto done4;
                input = value1;
                word0 = load<U32>(input, 0) + 20u;
            done10:;
                value1 = word0;
                word0 = input;
                word1 = load<U32>(value1, 0);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                goto done4;
            }
            store<U32>(input, 24, value1);
            store<U32>(value2, 24, 0u);
        done4:;
            ++value4;
            word0 = value4;
        } while (word0 != value6);
        freeblock(value7);
    }
}

// 原函式 2572
void indirect2572() {
    U32 value0 = 0, value1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 word0, word1, word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    value0 = load<U32>(5634052u, 0);
    if (value0) {
        value1 = load<U32>(5634060u, 0);
        value5 = value1 + (value0 * 920u);
        value6 = load<U64>(4519560u, 0);
        do {
            if (load<U8>(value1, 912)) {
                if (!load<U8>(value1, 904)) goto done5;
                value0 = load<U32>(value1, 900);
                if (!value0) goto done5;
                value3 = load<U32>(value0, 4);
                store<U32>(value0, 4, (value3 - 1u));
                if (value3) goto done5;
                word0 = value0;
                word1 = load<U32>(value0, 0);
                word1 = load<U32>(word1, 8);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                indirect419(value0);
            done5:;
                value3 = load<U8>(value1, 568);
                if (!value3) goto done6;
                value4 = value1 + 576u;
                value0 = value4;
                word0 = value0;
                if (value3 & 1u) {
                    value0 = load<U8>(value1, 608);
                    if (value0 != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value4;
                        word2 = load<U32>(((frame + 8u) + (value0 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value1, 608, 255u);
                    value0 = value1 + 616u;
                }
                if (!((value3 - 1u) & 536870911u)) goto done6;
                value3 = value4 + (value3 * 40u);
                do {
                    value4 = load<U8>(value0, 32);
                    if (value4 != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value0;
                        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value0, 32, 255u);
                    value4 = load<U8>(value0, 72);
                    if (value4 != 255u) {
                        store<U64>(frame, 8, value6);
                        word0 = frame;
                        word1 = value0 + 40u;
                        word2 = load<U32>(((frame + 8u) + (value4 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value0, 72, 255u);
                    value0 = value0 + 80u;
                    word0 = value0;
                } while (word0 != value3);
            done6:;
                store<U8>(value1, 568, 0u);
                freeblock(load<U32>(value1, 8));
                store<U64>(value1, 0, 0ull);
                store<U32>(value1, 8, 0u);
            }
            value1 = value1 + 920u;
            word0 = value1;
        } while (word0 != value5);
    }
    store<U32>(5634052u, 0, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 2574
U32 indirect2574(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, frame = 0;
    U32 value7 = 0, value8 = 0, word0, word1, word2;
    U32 copydest;
    U32 copydest2;
    U64 value10 = 0;
    frame = clientmem::pushframe(16);
    value3 = load<U32>(input, 408);
    value4 = load<U32>(value3, 24);
    if (value4 != 4294967295u) {
        store<U32>((load<U32>(input, 432) + (value4 * 12u)), 0u, 0u);
        value1 = load<U32>(input, 440);
        word0 = value1;
        value5 = load<U32>(input, 436);
        value7 = value5 + 1u;
        if (word0 >= value7) {
            value2 = load<U32>(input, 444);
            goto done3;
        }
        value2 = value1 ? (value1 << 1) : 16u;
        do {
            value1 = value2;
            value2 = value1 << 1;
        } while (value1 < value7);
        value8 = load<U32>(input, 444);
        value2 = allocblock((value1 << 2));
        copydest = copymemory(value2, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(input, 444, copydest);
        store<U32>(input, 440, value1);
    done3:;
        store<U32>((value2 + (value5 << 2)), 0u, value4);
        store<U32>(input, 436, value7);
        store<U32>(value3, 24, 4294967295u);
    }
    owners998(value3, (input + 400u));
    value2 = 0u;
    store<U32>(input, 436, 0u);
    freeblock(load<U32>(input, 444));
    value3 = load<U32>(input, 432);
    value4 = load<U32>(input, 424);
    if (value4) {
        value1 = value3;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                value1 = value1 + 12u;
                ++value2;
                word0 = value2;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 1073741823u) >= 3u) {
            value2 = value3 + (value4 * 12u);
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                store<U32>(value1, 12, 0u);
                freeblock(load<U32>(value1, 20));
                store<U32>(value1, 24, 0u);
                freeblock(load<U32>(value1, 32));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                value1 = value1 + 48u;
                word0 = value1;
            } while (word0 != value2);
        }
        value3 = load<U32>(input, 432);
    }
    store<U32>(input, 424, 0u);
    freeblock(value3);
    store<U32>(input, 412, 0u);
    freeblock(load<U32>(input, 420));
    store<U32>(input, 400, 0u);
    freeblock(load<U32>(input, 408));
    store<U32>(input, 388, 0u);
    freeblock(load<U32>(input, 396));
    value2 = load<U32>(input, 384);
    value3 = load<U32>(input, 376);
    if (value3) {
        value1 = value2;
        if (value3 & 1u) {
            value1 = load<U32>(value2, 0);
            store<U32>(value2, 0, 0u);
            if (value1) {
                word0 = value1;
                word1 = load<U32>(value1, 0);
                word1 = load<U32>(word1, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            value1 = value2 + 4u;
        }
        if ((value3 - 1u) & 1073741823u) {
            value3 = value2 + (value3 << 2);
            do {
                value2 = load<U32>(value1, 0);
                store<U32>(value1, 0, 0u);
                if (value2) {
                    word0 = value2;
                    word1 = load<U32>(value2, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value2 = load<U32>(value1, 4);
                store<U32>(value1, 4, 0u);
                if (value2) {
                    word0 = value2;
                    word1 = load<U32>(value2, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value1 = value1 + 8u;
                word0 = value1;
            } while (word0 != value3);
        }
        value2 = load<U32>(input, 384);
    }
    store<U32>(input, 376, 0u);
    freeblock(value2);
    value3 = load<U32>(input, 336);
    value4 = load<U32>(value3, 24);
    if (value4 != 4294967295u) {
        store<U32>((load<U32>(input, 360) + (value4 * 12u)), 0u, 0u);
        value1 = load<U32>(input, 368);
        word0 = value1;
        value5 = load<U32>(input, 364);
        value7 = value5 + 1u;
        if (word0 >= value7) {
            value2 = load<U32>(input, 372);
            goto done19;
        }
        value2 = value1 ? (value1 << 1) : 16u;
        do {
            value1 = value2;
            value2 = value1 << 1;
        } while (value1 < value7);
        value8 = load<U32>(input, 372);
        value2 = allocblock((value1 << 2));
        copydest2 = copymemory(value2, value8, (value5 << 2));
        freeblock(value8);
        store<U32>(input, 372, copydest2);
        store<U32>(input, 368, value1);
    done19:;
        store<U32>((value2 + (value5 << 2)), 0u, value4);
        store<U32>(input, 364, value7);
        store<U32>(value3, 24, 4294967295u);
    }
    owners997(value3, (input + 328u));
    value2 = 0u;
    store<U32>(input, 364, 0u);
    freeblock(load<U32>(input, 372));
    value3 = load<U32>(input, 360);
    value4 = load<U32>(input, 352);
    if (value4) {
        value1 = value3;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                value1 = value1 + 12u;
                ++value2;
                word0 = value2;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 1073741823u) >= 3u) {
            value2 = value3 + (value4 * 12u);
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                store<U32>(value1, 12, 0u);
                freeblock(load<U32>(value1, 20));
                store<U32>(value1, 24, 0u);
                freeblock(load<U32>(value1, 32));
                store<U32>(value1, 36, 0u);
                freeblock(load<U32>(value1, 44));
                value1 = value1 + 48u;
                word0 = value1;
            } while (word0 != value2);
        }
        value3 = load<U32>(input, 360);
    }
    store<U32>(input, 352, 0u);
    freeblock(value3);
    store<U32>(input, 340, 0u);
    freeblock(load<U32>(input, 348));
    store<U32>(input, 328, 0u);
    freeblock(load<U32>(input, 336));
    store<U32>(input, 316, 0u);
    freeblock(load<U32>(input, 324));
    store<U32>(input, 276, 0u);
    freeblock(load<U32>(input, 284));
    store<U32>(input, 264, 0u);
    freeblock(load<U32>(input, 272));
    store<U32>(input, 248, 0u);
    freeblock(load<U32>(input, 256));
    value1 = load<U32>(input, 244);
    value2 = load<U32>(input, 236);
    if (value2) {
        value2 = value1 + (value2 * 904u);
        do {
            value1 = indirect1288(value1) + 904u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 244);
    }
    store<U32>(input, 236, 0u);
    freeblock(value1);
    owners1619(load<U32>(input, 228));
    owners1618(load<U32>(input, 216));
    store<U32>(input, 200, 0u);
    freeblock(load<U32>(input, 208));
    store<U32>(input, 188, 0u);
    freeblock(load<U32>(input, 196));
    store<U32>(input, 164, 0u);
    freeblock(load<U32>(input, 172));
    store<U32>(input, 152, 0u);
    freeblock(load<U32>(input, 160));
    store<U32>(input, 104, 0u);
    freeblock(load<U32>(input, 112));
    value2 = load<U32>(input, 96);
    value3 = load<U32>(input, 88);
    if (value3) {
        value10 = load<U64>(4553832u, 0);
        value1 = value2;
        if (value3 & 1u) {
            value1 = load<U8>(value2, 20);
            word0 = value1;
            if (word0 != 255u) {
                store<U64>(frame, 8, value10);
                word0 = frame;
                word1 = value2;
                word2 = load<U32>(((frame + 8u) + (value1 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            }
            store<U8>(value2, 20, 255u);
            value1 = value2 + 24u;
        }
        if ((value3 - 1u) & 536870911u) {
            value2 = value2 + (value3 * 24u);
            do {
                value3 = load<U8>(value1, 20);
                if (value3 != 255u) {
                    store<U64>(frame, 8, value10);
                    word0 = frame;
                    word1 = value1;
                    word2 = load<U32>(((frame + 8u) + (value3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value1, 20, 255u);
                value3 = load<U8>(value1, 44);
                if (value3 != 255u) {
                    store<U64>(frame, 8, value10);
                    word0 = frame;
                    word1 = value1 + 24u;
                    word2 = load<U32>(((frame + 8u) + (value3 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                }
                store<U8>(value1, 44, 255u);
                value1 = value1 + 48u;
                word0 = value1;
            } while (word0 != value2);
        }
        value2 = load<U32>(input, 96);
    }
    store<U32>(input, 88, 0u);
    freeblock(value2);
    store<U32>(input, 72, 0u);
    freeblock(load<U32>(input, 80));
    value2 = load<U32>(input, 60);
    if (value2) {
        value1 = 0u;
        do {
            word0 = load<U32>(input, 48) + value1;
            if (S32(load<S8>(word0, 0)) < 0) goto done38;
            value3 = load<U32>(input, 52) + (value1 * 20u);
            if (S32(load<S8>(value3, 11)) >= 0) goto done38;
            freeblock(load<U32>(value3, 0));
            value2 = load<U32>(input, 60);
        done38:;
            ++value1;
            word0 = value1;
        } while (word0 != value2);
        freeblock(load<U32>(input, 48));
        store<U32>(input, 68, 0u);
        store<U32>(input, 60, 0u);
        store<U64>(input, 52, 0ull);
        store<U32>(input, 48, 4519584u);
    }
    value3 = load<U32>(input, 44);
    value1 = load<U32>(input, 36);
    if (value1) {
        value2 = value3 + (value1 * 44u);
        do {
            value1 = load<U32>(value3, 40);
            value4 = load<U32>(value3, 32);
            if (value4) {
                value4 = value1 + (value4 * 12u);
                do {
                    textview{value1}.release();
                    value1 = value1 + 12u;
                    word0 = value1;
                } while (word0 != value4);
                value1 = load<U32>(value3, 40);
            }
            store<U32>(value3, 32, 0u);
            freeblock(value1);
            textview{value3, 20}.release();
            value3 = value3 + 44u;
            word0 = value3;
        } while (word0 != value2);
        value3 = load<U32>(input, 44);
    }
    value2 = 0u;
    store<U32>(input, 36, 0u);
    freeblock(value3);
    value3 = load<U32>(input, 32);
    value4 = load<U32>(input, 24);
    if (value4) {
        value1 = value3;
        value5 = value4 & 3u;
        if (value5) {
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                value1 = value1 + 64u;
                ++value2;
                word0 = value2;
            } while (word0 != value5);
        }
        if (((value4 - 1u) & 67108863u) >= 3u) {
            value2 = value3 + (value4 << 6);
            do {
                store<U32>(value1, 0, 0u);
                freeblock(load<U32>(value1, 8));
                store<U32>(value1, 64, 0u);
                freeblock(load<U32>(value1, 72));
                store<U32>(value1, 128, 0u);
                freeblock(load<U32>(value1, 136));
                store<U32>(value1, 192, 0u);
                freeblock(load<U32>(value1, 200));
                value1 = value1 + 256u;
                word0 = value1;
            } while (word0 != value2);
        }
        value3 = load<U32>(input, 32);
    }
    store<U32>(input, 24, 0u);
    freeblock(value3);
    store<U32>(input, 12, 0u);
    freeblock(load<U32>(input, 20));
    textview{input}.release();
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 2620
void indirect2620(U32 input) {
    U32 word0, word1;
    if (!load<U8>(5402688u, 0)) goto done2;
    input = load<U32>(5402680u, 0);
    store<U32>(5402680u, 0, 0u);
    if (!input) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
}

// 原函式 2631
void indirect2631(U32 input) {
    U32 word0, word1;
    input = load<U32>(5402660u, 0);
    store<U32>(5402660u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2661
void indirect2661(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(5338752u, 0);
    if (input == 5338736u) {
        word0 = load<U32>(5338736u, 0) + 16u;
        goto done3;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done3:;
        value1 = word0;
        word0 = input;
        word1 = load<U32>(value1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(5338720u, 0, 0u);
    freeblock(load<U32>(5338728u, 0));
}

// 原函式 2672
U32 indirect2672(U32 input) {
    U32 word1;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 64);
    return reinterpret_cast<U32(*)(U32)>(word1)(input);
}

// 原函式 2750
void indirect2750(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6469004u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 2779
void indirect2779(U32 input) {
    U32 value1 = 0, word0, word1;
    input = load<U32>(6471680u, 0);
    if (!input) goto done2;
    value1 = load<U32>(input, 4);
    store<U32>(input, 4, (value1 - 1u));
    if (value1) goto done2;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(input);
done2:;
}

// 原函式 2797
void indirect2797(U32 input) {
    U32 word0, word1;
    input = load<U32>(6263580u, 0);
    store<U32>(6263580u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2808
void indirect2808(U32 input) {
    U32 word0, word1;
    input = load<U32>(5336016u, 0);
    store<U32>(5336016u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2814
void indirect2814(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word1, word2, word3, word4;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, 0u))) {
        recordwriters1308(arg2, arg3, arg4);
        return;
    }
    arg1 = load<U32>(arg1, 8);
    word0 = arg1;
    word1 = arg2;
    word2 = arg3;
    word3 = arg4;
    word4 = load<U32>(arg1, 0);
    word4 = load<U32>(word4, 28);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
}

// 原函式 2815
void indirect2815(U32 input) {
    U32 word0, word1;
    input = load<U32>(5336008u, 0);
    store<U32>(5336008u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2816
void indirect2816(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 word0, word1, word2, word3, word4, word5;
    U32 word6;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg5))) {
        if (load<U32>(arg2, 4) != arg3) goto done3;
        if (load<U32>(arg2, 28) == 1u) goto done3;
        store<U32>(arg2, 28, arg4);
    done3:;
        return;
    }
    word1 = load<U32>(arg2, 0);
    if (!(!strings657(arg1, word1, arg5))) {
        if (arg3 != load<U32>(arg2, 16)) {
            if (load<U32>(arg2, 20) != arg3) goto done6;
        }
        if (arg4 != 1u) goto done4;
        store<U32>(arg2, 32, 1u);
        return;
    done6:;
        store<U32>(arg2, 32, arg4);
        if (load<U32>(arg2, 44) == 4u) goto done8;
        store<U16>(arg2, 52, 0u);
        arg1 = load<U32>(arg1, 8);
        word0 = arg1;
        word1 = arg2;
        word2 = arg3;
        word3 = arg3;
        word4 = 1u;
        word5 = arg5;
        word6 = load<U32>(arg1, 0);
        word6 = load<U32>(word6, 20);
        reinterpret_cast<void(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
        if (load<U8>(arg2, 53)) {
            store<U32>(arg2, 44, 3u);
            if (!load<U8>(arg2, 52)) goto done8;
            goto done4;
        }
        store<U32>(arg2, 44, 4u);
    done8:;
        store<U32>(arg2, 20, arg3);
        store<U32>(arg2, 40, (load<U32>(arg2, 40) + 1u));
        if (load<U32>(arg2, 36) != 1u) goto done4;
        if (load<U32>(arg2, 24) != 2u) goto done4;
        store<U8>(arg2, 54, 1u);
        return;
    }
    arg1 = load<U32>(arg1, 8);
    word0 = arg1;
    word1 = arg2;
    word2 = arg3;
    word3 = arg4;
    word4 = arg5;
    word5 = load<U32>(arg1, 0);
    word5 = load<U32>(word5, 24);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(word5)(word0, word1, word2, word3, word4);
done4:;
}

// 原函式 2817
void indirect2817(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word0, word1, word2, word3, word4, word5;
    U32 word6;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg6))) {
        recordwriters1309(arg2, arg3, arg4, arg5);
        return;
    }
    arg1 = load<U32>(arg1, 8);
    word0 = arg1;
    word1 = arg2;
    word2 = arg3;
    word3 = arg4;
    word4 = arg5;
    word5 = arg6;
    word6 = load<U32>(arg1, 0);
    word6 = load<U32>(word6, 20);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
}

// 原函式 2818
U32 indirect2818(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3, word4, word5, word6;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    word0 = 1u;
    if (strings657(arg1, arg2, 0u)) goto done2;
    word0 = 0u;
    if (!arg2) goto done2;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value5 = load<U32>(arg2, 0);
    value6 = load<U32>((value5 - 4u), 0u);
    value7 = load<U32>((value5 - 8u), 0u);
    store<U64>(value3, 28, 0ull);
    store<U64>(value3, 36, 0ull);
    store<U64>(value3, 44, 0ull);
    store<U64>(value3, 52, 0ull);
    value5 = 0u;
    store<U32>(value3, 59, 0u);
    store<U64>(value3, 20, 0ull);
    store<U32>(value3, 16, 4610400u);
    store<U32>(value3, 12, arg2);
    store<U32>(value3, 8, 4610448u);
    arg2 = arg2 + value7;
    if (!(!strings657(value6, 4610448u, 0u))) {
        store<U32>(value3, 56, 1u);
        word0 = value6;
        word1 = value3 + 8u;
        word2 = arg2;
        word3 = arg2;
        word4 = 1u;
        word5 = 0u;
        word6 = load<U32>(value6, 0);
        word6 = load<U32>(word6, 20);
        reinterpret_cast<void(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
        word2 = load<U32>(value3, 32) == 1u;
        value5 = word2 ? arg2 : 0u;
        goto done3;
    }
    word0 = value6;
    word1 = value3 + 8u;
    word2 = arg2;
    word3 = 1u;
    word4 = 0u;
    word5 = load<U32>(value6, 0);
    word5 = load<U32>(word5, 24);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(word5)(word0, word1, word2, word3, word4);
    switch (load<U32>(value3, 44)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done3;
    }
done6:;
    word0 = load<U32>(value3, 28);
    word2 = load<U32>(value3, 40) == 1u;
    word0 = word2 ? word0 : 0u;
    word2 = load<U32>(value3, 36) == 1u;
    word0 = word2 ? word0 : 0u;
    word2 = load<U32>(value3, 48) == 1u;
    value5 = word2 ? word0 : 0u;
    goto done3;
done5:;
    if (load<U32>(value3, 32) != 1u) {
        if (load<U32>(value3, 48)) goto done3;
        if (load<U32>(value3, 36) != 1u) goto done3;
        if (load<U32>(value3, 40) != 1u) goto done3;
    }
    value5 = load<U32>(value3, 24);
done3:;
    clientmem::popframe(value3, 64);
    word0 = 0u;
    arg2 = value5;
    if (!arg2) goto done2;
    value3 = value4 + 8u;
    word0 = fillmemory((value3 | 4u), 0u, 52u);
    store<U32>(value4, 56, 1u);
    store<U32>(value4, 20, 4294967295u);
    store<U32>(value4, 16, arg1);
    store<U32>(value4, 8, arg2);
    word0 = arg2;
    word1 = value3;
    word2 = load<U32>(arg3, 0);
    word3 = 1u;
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 28);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    arg1 = load<U32>(value4, 32);
    if (arg1 == 1u) {
        store<U32>(arg3, 0, load<U32>(value4, 24));
    }
    word0 = arg1 == 1u;
done2:;
    arg1 = word0;
    clientmem::popframe(value4, 64);
    return arg1;
}

// 原函式 2819
void indirect2819(U32 input) {
    U32 word0, word1;
repeat2:;
    input = load<U32>(6581720u, 0);
    if (input) {
        store<U32>(6581720u, 0, load<U32>(input, 8));
        word0 = load<U32>(input, 4);
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        freeblock(input);
        goto repeat2;
    }
    store<U8>(6581713u, 0, 0u);
}

// 原函式 2821
void indirect2821(U32 input) {
    U32 word0, word1;
    input = load<U32>(5336000u, 0);
    store<U32>(5336000u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2824
void indirect2824(U32 input) {
    U32 word0, word1;
    input = load<U32>(5335992u, 0);
    store<U32>(5335992u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2834
void indirect2834(U32 input) {
    U32 word0, word1;
    input = load<U32>(5335984u, 0);
    store<U32>(5335984u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2845
void indirect2845(U32 input) {
    U32 word0, word1;
    input = load<U32>(5335976u, 0);
    store<U32>(5335976u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2852
void indirect2852(U32 input) {
    U32 word0, word1;
    input = load<U32>(5335968u, 0);
    store<U32>(5335968u, 0, 0u);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 2900
U32 indirect2900(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6, word7, word8, word9;
    U32 word10;
    arg1 = clientmem::pushframe(496);
    value6 = load<U32>(arg4, 28);
    store<U32>(arg1, 488, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    word0 = load<U32>(arg1, 488);
    value10 = values631(word0);
    word0 = load<U32>(arg6, 4);
    value6 = load<U8>(arg6, 11);
    word1 = value6;
    if (((value6 & 128u) >> 7) ? word0 : word1) {
        word0 = load<U32>(arg6, 0);
        word2 = (U32(load<U8>(arg6, 11)) & 128u) >> 7;
        word0 = load<U32>((word2 ? word0 : arg6), 0u);
        word3 = load<U32>(value10, 0);
        word3 = load<U32>(word3, 44);
        value11 = U32(word0 == reinterpret_cast<U32(*)(U32, U32)>(word3)(value10, 45u));
    }
    value12 = zerothreewords((arg1 + 456u));
    value6 = zerothreewords((arg1 + 440u));
    value9 = zerothreewords((arg1 + 424u));
    indirect1677(arg3, value11, load<U32>(arg1, 488), (arg1 + 480u), (arg1 + 476u), (arg1 + 472u), value12, value6, value9, (arg1 + 420u));
    store<U32>(arg1, 16, 1815u);
    store<U32>(arg1, 8, 0u);
    arg3 = arg1 + 16u;
    store<U32>(arg1, 12, load<U32>(arg3, 0));
    value7 = textview{arg6}.size();
    word0 = value7;
    value13 = load<U32>(arg1, 420);
    word1 = value13;
    if (S32(word0) > S32(word1)) {
        word1 = load<U32>(value9, 4);
        value8 = load<U8>(value9, 11);
        word0 = ((value7 - value13) << 1) + (((value8 & 128u) >> 7) ? word1 : value8);
        word1 = load<U32>(value6, 4);
        value8 = load<U8>(value6, 11);
        word0 = (word0 + (((value8 & 128u) >> 7) ? word1 : value8)) + 1u;
        goto done4;
    }
    word0 = textview{value9}.size();
    word1 = load<U32>(value6, 4);
    value8 = load<U8>(value6, 11);
    word0 = (word0 + (((value8 & 128u) >> 7) ? word1 : value8)) + 2u;
done4:;
    value8 = word0 + value13;
    word0 = value8;
    if (word0 >= 101u) {
        value7 = allocblock((value8 << 2));
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, value7);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg1, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg3 = load<U32>(arg1, 8);
        word0 = arg3;
        if (!word0) goto done3;
        value7 = textview{arg6}.size();
    }
    word0 = arg3;
    word1 = arg1 + 4u;
    word2 = arg1;
    word3 = load<U32>(arg4, 4);
    arg6 = textview{arg6}.data();
    word4 = arg6;
    word5 = arg6 + (value7 << 2);
    word6 = value10;
    word7 = value11;
    word8 = arg1 + 480u;
    word9 = load<U32>(arg1, 476);
    word10 = load<U32>(arg1, 472);
    indirect1676(word0, word1, word2, word3, word4, word5, word6, word7, word8, word9, word10, value12, value6, value9, value13);
    word2 = load<U32>(arg1, 4);
    word3 = load<U32>(arg1, 0);
    arg3 = indirect771(arg2, arg3, word2, word3, arg4, arg5);
    arg2 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = owners536(value9);
    word0 = owners536(value6);
    word0 = releasetextbuffer(value12);
    arg2 = load<U32>(arg1, 488);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 496);
    return arg3;
done3:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2901
U32 indirect2901(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U64 arg6, U64 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6, word7;
    U32 word8, word9, word10;
    arg1 = clientmem::pushframe(1072);
    store<U64>(arg1, 16, arg6);
    store<U64>(arg1, 24, arg7);
    value11 = arg1 + 960u;
    store<U32>(arg1, 956, value11);
    value10 = recordwriters440(value11, 100u, 393153u, (arg1 + 16u));
    store<U32>(arg1, 544, 1815u);
    value11 = arg1 + 536u;
    store<U32>(value11, 0, 0u);
    store<U32>(value11, 4, load<U32>(arg1, 544));
    store<U32>(arg1, 544, 1815u);
    store<U32>(arg1, 528, 0u);
    store<U32>(arg1, 532, load<U32>(arg1, 544));
    if (value10 < 100u) {
        value12 = arg1 + 544u;
        value8 = arg1 + 960u;
        goto done3;
    }
    value10 = owners505();
    store<U64>(arg1, 0, arg6);
    store<U64>(arg1, 8, arg7);
    value10 = owners747((arg1 + 956u), value10, 393153u, arg1);
    word0 = value10;
    if (word0 == 4294967295u) goto done2;
    value7 = load<U32>(value11, 0);
    value8 = load<U32>(arg1, 956);
    store<U32>(value11, 0, value8);
    if (value7) {
        word0 = value7;
        word1 = load<U32>(value11, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    allocatedblock = allocblock((value10 << 2));
    value7 = load<U32>(arg1, 528);
    store<U32>(arg1, 528, allocatedblock);
    if (value7) {
        word0 = value7;
        word1 = load<U32>(arg1, 532);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value12 = load<U32>(arg1, 528);
    word0 = value12;
    if (!word0) goto done2;
done3:;
    value7 = load<U32>(arg4, 28);
    store<U32>(arg1, 520, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    word0 = load<U32>(arg1, 520);
    value16 = values631(word0);
    value7 = value16;
    word4 = load<U32>(value7, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value7, value8, (value8 + value10), value12);
    if (S32(value10) > 0) {
        value13 = U32(U32(load<U8>(value8, 0)) == 45u);
    }
    value14 = zerothreewords((arg1 + 488u));
    value8 = zerothreewords((arg1 + 472u));
    value7 = zerothreewords((arg1 + 456u));
    indirect1677(arg3, value13, load<U32>(arg1, 520), (arg1 + 512u), (arg1 + 508u), (arg1 + 504u), value14, value8, value7, (arg1 + 452u));
    store<U32>(arg1, 48, 1815u);
    store<U32>(arg1, 40, 0u);
    arg3 = arg1 + 48u;
    store<U32>(arg1, 44, load<U32>(arg3, 0));
    value15 = load<U32>(arg1, 452);
    word0 = value15;
    if (S32(word0) < S32(value10)) {
        word1 = load<U32>(value7, 4);
        value9 = load<U8>(value7, 11);
        word0 = ((value10 - value15) << 1) + (((value9 & 128u) >> 7) ? word1 : value9);
        word1 = load<U32>(value8, 4);
        value9 = load<U8>(value8, 11);
        word0 = (word0 + (((value9 & 128u) >> 7) ? word1 : value9)) + 1u;
        goto done8;
    }
    word0 = textview{value7}.size();
    word1 = load<U32>(value8, 4);
    value9 = load<U8>(value8, 11);
    word0 = (word0 + (((value9 & 128u) >> 7) ? word1 : value9)) + 2u;
done8:;
    value9 = word0 + value15;
    word0 = value9;
    if (word0 >= 101u) {
        value9 = allocblock((value9 << 2));
        arg3 = load<U32>(arg1, 40);
        store<U32>(arg1, 40, value9);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg1, 44);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg3 = load<U32>(arg1, 40);
        word0 = arg3;
        if (!word0) goto done2;
    }
    word0 = arg3;
    word1 = arg1 + 36u;
    word2 = arg1 + 32u;
    word3 = load<U32>(arg4, 4);
    word4 = value12;
    word5 = value12 + (value10 << 2);
    word6 = value16;
    word7 = value13;
    word8 = arg1 + 512u;
    word9 = load<U32>(arg1, 508);
    word10 = load<U32>(arg1, 504);
    indirect1676(word0, word1, word2, word3, word4, word5, word6, word7, word8, word9, word10, value14, value8, value7, value15);
    word2 = load<U32>(arg1, 36);
    word3 = load<U32>(arg1, 32);
    arg3 = indirect771(arg2, arg3, word2, word3, arg4, arg5);
    arg2 = load<U32>(arg1, 40);
    store<U32>(arg1, 40, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 44);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = owners536(value7);
    word0 = owners536(value8);
    word0 = releasetextbuffer(value14);
    arg2 = load<U32>(arg1, 520);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(arg1, 528);
    store<U32>(arg1, 528, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 532);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value11, 0);
    store<U32>(value11, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value11, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 1072);
    return arg3;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2902
U32 indirect2902(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6, word7, word8, word9;
    U32 word10;
    arg1 = clientmem::pushframe(192);
    value6 = load<U32>(arg4, 28);
    store<U32>(arg1, 184, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    word0 = load<U32>(arg1, 184);
    value10 = values618(word0);
    word0 = load<U32>(arg6, 4);
    value6 = load<U8>(arg6, 11);
    word1 = value6;
    if (((value6 & 128u) >> 7) ? word0 : word1) {
        word0 = load<U32>(arg6, 0);
        word2 = (U32(load<U8>(arg6, 11)) & 128u) >> 7;
        word0 = load<U8>((word2 ? word0 : arg6), 0u);
        word3 = load<U32>(value10, 0);
        word3 = load<U32>(word3, 28);
        value11 = U32(word0 == (reinterpret_cast<U32(*)(U32, U32)>(word3)(value10, 45u) & 255u));
    }
    value12 = zerothreewords((arg1 + 160u));
    value6 = zerothreewords((arg1 + 144u));
    value9 = zerothreewords((arg1 + 128u));
    indirect1679(arg3, value11, load<U32>(arg1, 184), (arg1 + 176u), (arg1 + 175u), (arg1 + 174u), value12, value6, value9, (arg1 + 124u));
    store<U32>(arg1, 16, 1815u);
    store<U32>(arg1, 8, 0u);
    arg3 = arg1 + 16u;
    store<U32>(arg1, 12, load<U32>(arg3, 0));
    value7 = textview{arg6}.size();
    word0 = value7;
    value13 = load<U32>(arg1, 124);
    word1 = value13;
    if (S32(word0) > S32(word1)) {
        word1 = load<U32>(value9, 4);
        value8 = load<U8>(value9, 11);
        word0 = ((value7 - value13) << 1) + (((value8 & 128u) >> 7) ? word1 : value8);
        word1 = load<U32>(value6, 4);
        value8 = load<U8>(value6, 11);
        word0 = (word0 + (((value8 & 128u) >> 7) ? word1 : value8)) + 1u;
        goto done4;
    }
    word0 = textview{value9}.size();
    word1 = load<U32>(value6, 4);
    value8 = load<U8>(value6, 11);
    word0 = (word0 + (((value8 & 128u) >> 7) ? word1 : value8)) + 2u;
done4:;
    value8 = word0 + value13;
    word0 = value8;
    if (word0 >= 101u) {
        value7 = allocblock(value8);
        arg3 = load<U32>(arg1, 8);
        store<U32>(arg1, 8, value7);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg1, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg3 = load<U32>(arg1, 8);
        word0 = arg3;
        if (!word0) goto done3;
        value7 = textview{arg6}.size();
    }
    word0 = arg3;
    word1 = arg1 + 4u;
    word2 = arg1;
    word3 = load<U32>(arg4, 4);
    arg6 = textview{arg6}.data();
    word4 = arg6;
    word5 = arg6 + value7;
    word6 = value10;
    word7 = value11;
    word8 = arg1 + 176u;
    word9 = load<S8>(arg1, 175);
    word10 = load<S8>(arg1, 174);
    indirect1678(word0, word1, word2, word3, word4, word5, word6, word7, word8, word9, word10, value12, value6, value9, value13);
    word2 = load<U32>(arg1, 4);
    word3 = load<U32>(arg1, 0);
    arg3 = indirect727(arg2, arg3, word2, word3, arg4, arg5);
    arg2 = load<U32>(arg1, 8);
    store<U32>(arg1, 8, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 12);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = releasetextbuffer(value9);
    word0 = releasetextbuffer(value6);
    word0 = releasetextbuffer(value12);
    arg2 = load<U32>(arg1, 184);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 192);
    return arg3;
done3:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2904
U32 indirect2904(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U64 arg6, U64 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2, word3, word4, word5, word6, word7;
    U32 word8, word9, word10;
    arg1 = clientmem::pushframe(464);
    store<U64>(arg1, 16, arg6);
    store<U64>(arg1, 24, arg7);
    value11 = arg1 + 352u;
    store<U32>(arg1, 348, value11);
    value10 = recordwriters440(value11, 100u, 393153u, (arg1 + 16u));
    store<U32>(arg1, 240, 1815u);
    value11 = arg1 + 232u;
    store<U32>(value11, 0, 0u);
    store<U32>(value11, 4, load<U32>(arg1, 240));
    store<U32>(arg1, 240, 1815u);
    store<U32>(arg1, 224, 0u);
    store<U32>(arg1, 228, load<U32>(arg1, 240));
    if (value10 < 100u) {
        value12 = arg1 + 240u;
        value8 = arg1 + 352u;
        goto done3;
    }
    value10 = owners505();
    store<U64>(arg1, 0, arg6);
    store<U64>(arg1, 8, arg7);
    value10 = owners747((arg1 + 348u), value10, 393153u, arg1);
    word0 = value10;
    if (word0 == 4294967295u) goto done2;
    value7 = load<U32>(value11, 0);
    value8 = load<U32>(arg1, 348);
    store<U32>(value11, 0, value8);
    if (value7) {
        word0 = value7;
        word1 = load<U32>(value11, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    allocatedblock = allocblock(value10);
    value7 = load<U32>(arg1, 224);
    store<U32>(arg1, 224, allocatedblock);
    if (value7) {
        word0 = value7;
        word1 = load<U32>(arg1, 228);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value12 = load<U32>(arg1, 224);
    word0 = value12;
    if (!word0) goto done2;
done3:;
    value7 = load<U32>(arg4, 28);
    store<U32>(arg1, 216, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    word0 = load<U32>(arg1, 216);
    value16 = values618(word0);
    value7 = value16;
    word4 = load<U32>(value7, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value7, value8, (value8 + value10), value12);
    if (S32(value10) > 0) {
        value13 = U32(U32(load<U8>(value8, 0)) == 45u);
    }
    value14 = zerothreewords((arg1 + 192u));
    value8 = zerothreewords((arg1 + 176u));
    value7 = zerothreewords((arg1 + 160u));
    indirect1679(arg3, value13, load<U32>(arg1, 216), (arg1 + 208u), (arg1 + 207u), (arg1 + 206u), value14, value8, value7, (arg1 + 156u));
    store<U32>(arg1, 48, 1815u);
    store<U32>(arg1, 40, 0u);
    arg3 = arg1 + 48u;
    store<U32>(arg1, 44, load<U32>(arg3, 0));
    value15 = load<U32>(arg1, 156);
    word0 = value15;
    if (S32(word0) < S32(value10)) {
        word1 = load<U32>(value7, 4);
        value9 = load<U8>(value7, 11);
        word0 = ((value10 - value15) << 1) + (((value9 & 128u) >> 7) ? word1 : value9);
        word1 = load<U32>(value8, 4);
        value9 = load<U8>(value8, 11);
        word0 = (word0 + (((value9 & 128u) >> 7) ? word1 : value9)) + 1u;
        goto done8;
    }
    word0 = textview{value7}.size();
    word1 = load<U32>(value8, 4);
    value9 = load<U8>(value8, 11);
    word0 = (word0 + (((value9 & 128u) >> 7) ? word1 : value9)) + 2u;
done8:;
    value9 = word0 + value15;
    word0 = value9;
    if (word0 >= 101u) {
        value9 = allocblock(value9);
        arg3 = load<U32>(arg1, 40);
        store<U32>(arg1, 40, value9);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg1, 44);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg3 = load<U32>(arg1, 40);
        word0 = arg3;
        if (!word0) goto done2;
    }
    word0 = arg3;
    word1 = arg1 + 36u;
    word2 = arg1 + 32u;
    word3 = load<U32>(arg4, 4);
    word4 = value12;
    word5 = value10 + value12;
    word6 = value16;
    word7 = value13;
    word8 = arg1 + 208u;
    word9 = load<S8>(arg1, 207);
    word10 = load<S8>(arg1, 206);
    indirect1678(word0, word1, word2, word3, word4, word5, word6, word7, word8, word9, word10, value14, value8, value7, value15);
    word2 = load<U32>(arg1, 36);
    word3 = load<U32>(arg1, 32);
    arg3 = indirect727(arg2, arg3, word2, word3, arg4, arg5);
    arg2 = load<U32>(arg1, 40);
    store<U32>(arg1, 40, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 44);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = releasetextbuffer(value7);
    word0 = releasetextbuffer(value8);
    word0 = releasetextbuffer(value14);
    arg2 = load<U32>(arg1, 216);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(arg1, 224);
    store<U32>(arg1, 224, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg1, 228);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value11, 0);
    store<U32>(value11, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value11, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 464);
    return arg3;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2905
U32 indirect2905(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, frame = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2, word3, word4;
    arg1 = clientmem::pushframe(448);
    store<U32>(arg1, 432, arg3);
    store<U32>(arg1, 440, arg2);
    store<U32>(arg1, 20, 1818u);
    arg2 = arg1 + 24u;
    store<U32>(arg2, 0, (arg1 + 32u));
    value8 = arg1 + 20u;
    store<U32>(arg2, 4, load<U32>(value8, 0));
    frame = arg1 + 16u;
    value7 = load<U32>(arg5, 28);
    store<U32>(frame, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    value7 = values631(word0);
    store<U8>(arg1, 15, 0u);
    word4 = load<U32>(arg5, 4);
    if (indirect1684((arg1 + 440u), arg3, arg4, frame, word4, arg6, (arg1 + 15u), value7, arg2, value8, (arg1 + 432u))) {
        if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
            store<U32>(load<U32>(arg7, 0), 0u, 0u);
            store<U32>(arg7, 4, 0u);
            goto done3;
        }
        store<U32>(arg7, 0, 0u);
        store<U8>(arg7, 11, 0u);
    done3:;
        if (load<U8>(arg1, 15)) {
            word3 = load<U32>(value7, 0);
            word3 = load<U32>(word3, 44);
            recordwriters1316(arg7, reinterpret_cast<U32(*)(U32, U32)>(word3)(value7, 45u));
        }
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 44);
        arg4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, 48u);
        value7 = load<U32>(arg1, 20);
        arg5 = value7 - 4u;
        arg3 = load<U32>(arg2, 0);
    repeat6:;
        if (arg3 >= arg5) goto done7;
        if (load<U32>(arg3, 0) != arg4) goto done7;
        arg3 = arg3 + 4u;
        goto repeat6;
    done7:;
        frame = clientmem::pushframe(16);
        word0 = load<U32>(arg7, 4);
        arg5 = load<U8>(arg7, 11);
        arg4 = arg5;
        arg4 = ((arg4 & 128u) >> 7) ? word0 : arg4;
        if ((arg5 & 128u) >> 7) {
            word0 = (load<U32>(arg7, 8) & 2147483647u) - 1u;
            goto done8;
        }
        word0 = 1u;
    done8:;
        arg5 = word0;
        value8 = S32((value7 - arg3)) >> (2 & 31);
        word0 = value8;
        if (!word0) goto done9;
        value10 = textview{arg7}.data();
        word1 = value10;
        if (arg3 >= word1) {
            word1 = load<U32>(arg7, 4);
            value11 = load<U8>(arg7, 11);
            word0 = (value10 + ((((value11 & 128u) >> 7) ? word1 : value11) << 2)) >= arg3;
            goto done10;
        }
        word0 = 0u;
    done10:;
        if (!word0) {
            if (value8 > (arg5 - arg4)) {
                owners1680(arg7, arg5, ((arg4 + value8) - arg5), arg4, arg4);
            }
            word1 = load<U32>(arg7, 0);
            word3 = (U32(load<U8>(arg7, 11)) & 128u) >> 7;
            arg5 = (arg4 << 2) + (word3 ? word1 : arg7);
        repeat13:;
            if (arg3 != value7) {
                store<U32>(arg5, 0, load<U32>(arg3, 0));
                arg3 = arg3 + 4u;
                arg5 = arg5 + 4u;
                goto repeat13;
            }
            store<U32>(arg5, 0, 0u);
            arg3 = arg4 + value8;
            if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
                store<U32>(arg7, 4, arg3);
                goto done15;
            }
            store<U8>(arg7, 11, arg3);
        done15:;
            goto done9;
        }
        arg5 = recordwriters1717(frame, arg3, value7);
        arg3 = arg5;
        value7 = textview{arg3}.data();
        arg3 = textview{arg5}.size();
        word0 = arg3;
        if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
            word1 = (load<U32>(arg7, 8) & 2147483647u) - 1u;
            goto done18;
        }
        word1 = 1u;
    done18:;
        value8 = word1;
        arg4 = textview{arg7}.size();
        word2 = arg4;
        if (word0 <= (word1 - word2)) {
            if (!arg3) goto done17;
            value8 = textview{arg7}.data();
            recordwriters810((value8 + (arg4 << 2)), value7, arg3);
            arg3 = arg3 + arg4;
            if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
                store<U32>(arg7, 4, arg3);
                goto done20;
            }
            store<U8>(arg7, 11, arg3);
        done20:;
            store<U32>((value8 + (arg3 << 2)), 0u, 0u);
            goto done17;
        }
        owners1651(arg7, value8, ((arg3 + arg4) - value8), arg4, arg4, 0u, arg3, value7);
    done17:;
        word0 = owners536(arg5);
    done9:;
        clientmem::popframe(frame, 16);
    }
    if (values564((arg1 + 440u), (arg1 + 432u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
    }
    arg4 = load<U32>(arg1, 440);
    arg3 = load<U32>(arg1, 16);
    arg5 = load<U32>(arg3, 4) - 1u;
    store<U32>(arg3, 4, arg5);
    if (arg5 == 4294967295u) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    if (arg3) {
        word0 = arg3;
        word1 = load<U32>(arg2, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 448);
    return arg4;
}

// 原函式 2907
U32 indirect2907(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, word0, word1, word4;
    arg1 = clientmem::pushframe(624);
    store<U32>(arg1, 608, arg3);
    store<U32>(arg1, 616, arg2);
    store<U32>(arg1, 16, 1818u);
    value7 = arg1 + 200u;
    store<U32>(value7, 0, (arg1 + 208u));
    store<U32>(value7, 4, load<U32>(arg1, 16));
    value8 = arg1 + 192u;
    arg2 = load<U32>(arg5, 28);
    store<U32>(value8, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 192);
    arg2 = values631(word0);
    store<U8>(arg1, 191, 0u);
    word4 = load<U32>(arg5, 4);
    word0 = !(indirect1684((arg1 + 616u), arg3, arg4, value8, word4, arg6, (arg1 + 191u), arg2, value7, (arg1 + 196u), (arg1 + 608u)));
    if (word0) goto done2;
    store<U32>(arg1, 183, load<U32>(418568u, 0));
    store<U64>(arg1, 176, load<U64>(418561u, 0));
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, (arg1 + 176u), (arg1 + 186u), (arg1 + 128u));
    store<U32>(arg1, 16, 1815u);
    arg4 = arg1 + 8u;
    store<U32>(arg4, 0, 0u);
    arg5 = arg1 + 16u;
    store<U32>(arg4, 4, load<U32>(arg5, 0));
    arg2 = load<U32>(arg1, 196);
    arg3 = arg2 - load<U32>(value7, 0);
    if (S32(arg3) >= 393) {
        arg5 = allocblock((U32(S32(arg3) >> (2 & 31)) + 2u));
        arg3 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, arg5);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg4, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg5 = load<U32>(arg4, 0);
        word0 = arg5;
        if (!word0) goto done3;
    }
    if (load<U8>(arg1, 191)) {
        store<U8>(arg5, 0, 45u);
        ++arg5;
    }
    arg3 = load<U32>(value7, 0);
repeat7:;
    if (arg2 <= arg3) {
        store<U8>(arg5, 0, 0u);
        store<U32>(arg1, 0, arg7);
        if (!((recordwriters951((arg1 + 16u), 393159u, arg1)) != 1u)) {
            arg2 = load<U32>(arg4, 0);
            store<U32>(arg4, 0, 0u);
            if (arg2) {
                word0 = arg2;
                word1 = load<U32>(arg4, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            goto done2;
        }
        goto done8;
    }
    arg2 = arg1 + 128u;
    word4 = load<U32>(arg3, 0);
    word1 = (arg1 + 176u) + U32(S32(((recordreaders1321(arg2, (arg2 + 40u), word4)) - arg2)) >> (2 & 31));
    store<U8>(arg5, 0, U32(load<U8>(word1, 0)));
    ++arg5;
    arg3 = arg3 + 4u;
    arg2 = load<U32>(arg1, 196);
    goto repeat7;
done8:;
    browserhooks413();
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    if (values564((arg1 + 616u), (arg1 + 608u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 616);
    arg2 = load<U32>(arg1, 192);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value7, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 624);
    return arg3;
}

// 原函式 2908
U32 indirect2908(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, frame = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2, word3, word4;
    arg1 = clientmem::pushframe(160);
    store<U32>(arg1, 144, arg3);
    store<U32>(arg1, 152, arg2);
    store<U32>(arg1, 20, 1818u);
    arg2 = arg1 + 24u;
    store<U32>(arg2, 0, (arg1 + 32u));
    value8 = arg1 + 20u;
    store<U32>(arg2, 4, load<U32>(value8, 0));
    frame = arg1 + 16u;
    value7 = load<U32>(arg5, 28);
    store<U32>(frame, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    value7 = values618(word0);
    store<U8>(arg1, 15, 0u);
    word4 = load<U32>(arg5, 4);
    if (indirect1690((arg1 + 152u), arg3, arg4, frame, word4, arg6, (arg1 + 15u), value7, arg2, value8, (arg1 + 132u))) {
        if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
            store<U8>(load<U32>(arg7, 0), 0u, 0u);
            store<U32>(arg7, 4, 0u);
            goto done3;
        }
        store<U8>(arg7, 0, 0u);
        store<U8>(arg7, 11, 0u);
    done3:;
        if (load<U8>(arg1, 15)) {
            word3 = load<U32>(value7, 0);
            word3 = load<U32>(word3, 28);
            appendtextbyte(arg7, reinterpret_cast<U32(*)(U32, U32)>(word3)(value7, 45u));
        }
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 28);
        arg4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value7, 48u);
        value7 = load<U32>(arg1, 20);
        arg5 = value7 - 1u;
        arg3 = load<U32>(arg2, 0);
        arg4 = arg4 & 255u;
    repeat6:;
        if (arg3 >= arg5) goto done7;
        if (U32(load<U8>(arg3, 0)) != arg4) goto done7;
        ++arg3;
        goto repeat6;
    done7:;
        frame = clientmem::pushframe(16);
        word0 = load<U32>(arg7, 4);
        arg4 = load<U8>(arg7, 11);
        arg5 = (arg4 & 128u) >> 7;
        arg4 = arg5 ? word0 : arg4;
        if (arg5) {
            word0 = (load<U32>(arg7, 8) & 2147483647u) - 1u;
            goto done8;
        }
        word0 = 10u;
    done8:;
        arg5 = word0;
        value8 = value7 - arg3;
        word0 = value8;
        if (!word0) goto done9;
        value10 = textview{arg7}.data();
        word1 = value10;
        if (arg3 >= word1) {
            word1 = load<U32>(arg7, 4);
            value11 = load<U8>(arg7, 11);
            word0 = (value10 + (((value11 & 128u) >> 7) ? word1 : value11)) >= arg3;
            goto done10;
        }
        word0 = 0u;
    done10:;
        if (!word0) {
            if (value8 > (arg5 - arg4)) {
                growtextstorage(arg7, arg5, ((arg4 + value8) - arg5), arg4, arg4);
            }
            word1 = load<U32>(arg7, 0);
            word3 = (U32(load<U8>(arg7, 11)) & 128u) >> 7;
            arg5 = arg4 + (word3 ? word1 : arg7);
        repeat13:;
            if (arg3 != value7) {
                store<U8>(arg5, 0, U32(load<U8>(arg3, 0)));
                ++arg3;
                ++arg5;
                goto repeat13;
            }
            store<U8>(arg5, 0, 0u);
            arg3 = arg4 + value8;
            if ((U32(load<U8>(arg7, 11)) & 128u) >> 7) {
                store<U32>(arg7, 4, arg3);
                goto done15;
            }
            store<U8>(arg7, 11, arg3);
        done15:;
            goto done9;
        }
        arg3 = inittextrange(frame, arg3, value7);
        word1 = load<U32>(arg3, 0);
        arg4 = load<U8>(arg3, 11);
        word2 = load<U32>(arg3, 4);
        word0 = appendtextbytes(arg7, (((arg4 & 128u) >> 7) ? word1 : arg3), (((arg4 & 128u) >> 7) ? word2 : arg4));
        word0 = releasetextbuffer(arg3);
    done9:;
        clientmem::popframe(frame, 16);
    }
    if (values553((arg1 + 152u), (arg1 + 144u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
    }
    arg4 = load<U32>(arg1, 152);
    arg3 = load<U32>(arg1, 16);
    arg5 = load<U32>(arg3, 4) - 1u;
    store<U32>(arg3, 4, arg5);
    if (arg5 == 4294967295u) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    if (arg3) {
        word0 = arg3;
        word1 = load<U32>(arg2, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 160);
    return arg4;
}

// 原函式 2909
U32 indirect2909(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, word0, word1, word3, word4;
    arg1 = clientmem::pushframe(288);
    store<U32>(arg1, 272, arg3);
    store<U32>(arg1, 280, arg2);
    store<U32>(arg1, 16, 1818u);
    value7 = arg1 + 152u;
    store<U32>(value7, 0, (arg1 + 160u));
    store<U32>(value7, 4, load<U32>(arg1, 16));
    value8 = arg1 + 144u;
    arg2 = load<U32>(arg5, 28);
    store<U32>(value8, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 144);
    arg2 = values618(word0);
    store<U8>(arg1, 143, 0u);
    word4 = load<U32>(arg5, 4);
    word0 = !(indirect1690((arg1 + 280u), arg3, arg4, value8, word4, arg6, (arg1 + 143u), arg2, value7, (arg1 + 148u), (arg1 + 260u)));
    if (word0) goto done2;
    store<U32>(arg1, 135, load<U32>(418568u, 0));
    store<U64>(arg1, 128, load<U64>(418561u, 0));
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, (arg1 + 128u), (arg1 + 138u), (arg1 + 118u));
    store<U32>(arg1, 16, 1815u);
    arg4 = arg1 + 8u;
    store<U32>(arg4, 0, 0u);
    arg5 = arg1 + 16u;
    store<U32>(arg4, 4, load<U32>(arg5, 0));
    arg2 = load<U32>(arg1, 148);
    arg3 = arg2 - load<U32>(value7, 0);
    word0 = arg3;
    if (S32(word0) >= 99) {
        arg5 = allocblock((arg3 + 2u));
        arg3 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, arg5);
        if (arg3) {
            word0 = arg3;
            word1 = load<U32>(arg4, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        arg5 = load<U32>(arg4, 0);
        word0 = arg5;
        if (!word0) goto done3;
    }
    if (load<U8>(arg1, 143)) {
        store<U8>(arg5, 0, 45u);
        ++arg5;
    }
    arg3 = load<U32>(value7, 0);
repeat7:;
    if (arg2 <= arg3) {
        store<U8>(arg5, 0, 0u);
        store<U32>(arg1, 0, arg7);
        if (!((recordwriters951((arg1 + 16u), 393159u, arg1)) != 1u)) {
            arg2 = load<U32>(arg4, 0);
            store<U32>(arg4, 0, 0u);
            if (arg2) {
                word0 = arg2;
                word1 = load<U32>(arg4, 4);
                reinterpret_cast<void(*)(U32)>(word1)(word0);
            }
            goto done2;
        }
        goto done8;
    }
    arg2 = arg1 + 118u;
    word3 = load<U8>(arg3, 0);
    word1 = ((recordreaders1325(arg2, (arg2 + 10u), word3)) - arg1) + arg1;
    store<U8>(arg5, 0, U32(load<U8>(word1, 10)));
    ++arg5;
    ++arg3;
    arg2 = load<U32>(arg1, 148);
    goto repeat7;
done8:;
    browserhooks413();
    __builtin_trap();
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    if (values553((arg1 + 280u), (arg1 + 272u))) {
        store<U32>(arg6, 0, (load<U32>(arg6, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 280);
    arg2 = load<U32>(arg1, 144);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(value7, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg1, 288);
    return arg3;
}

// 原函式 2913
U32 indirect2913(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word6, word7, word8, word9;
    arg8 = stackptr + 4294967232u;
    stackptr = arg8;
    store<U32>(arg8, 56, arg2);
    store<U32>(arg5, 0, 0u);
    value8 = load<U32>(arg4, 28);
    store<U32>(arg8, 0, value8);
    store<U32>(value8, 4, (load<U32>(value8, 4) + 1u));
    word0 = load<U32>(arg8, 0);
    value8 = values631(word0);
    value9 = load<U32>(arg8, 0);
    value10 = load<U32>(value9, 4) - 1u;
    store<U32>(value9, 4, value10);
    if (value10 == 4294967295u) {
        word0 = value9;
        word1 = load<U32>(value9, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    switch ((arg7 - 65u)) {
        case 0: goto done29;
        case 1: goto done28;
        case 2: goto done6;
        case 3: goto done25;
        case 4: goto done6;
        case 5: goto done24;
        case 6: goto done6;
        case 7: goto done23;
        case 8: goto done22;
        case 9: goto done6;
        case 10: goto done6;
        case 11: goto done6;
        case 12: goto done19;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done6;
        case 17: goto done15;
        case 18: goto done14;
        case 19: goto done13;
        case 20: goto done6;
        case 21: goto done6;
        case 22: goto done6;
        case 23: goto done10;
        case 24: goto done8;
        case 25: goto done6;
        case 26: goto done6;
        case 27: goto done6;
        case 28: goto done6;
        case 29: goto done6;
        case 30: goto done6;
        case 31: goto done6;
        case 32: goto done29;
        case 33: goto done28;
        case 34: goto done27;
        case 35: goto done26;
        case 36: goto done26;
        case 37: goto done6;
        case 38: goto done6;
        case 39: goto done28;
        case 40: goto done6;
        case 41: goto done21;
        case 42: goto done6;
        case 43: goto done6;
        case 44: goto done20;
        case 45: goto done18;
        case 46: goto done6;
        case 47: goto done17;
        case 48: goto done6;
        case 49: goto done16;
        case 50: goto done6;
        case 51: goto done18;
        case 52: goto done6;
        case 53: goto done6;
        case 54: goto done12;
        case 55: goto done11;
        case 56: goto done9;
        default: goto done7;
    }
done29:;
    indirect1697(arg1, (arg6 + 24u), (arg8 + 56u), arg3, arg5, value8);
    goto done4;
done28:;
    indirect1696(arg1, (arg6 + 16u), (arg8 + 56u), arg3, arg5, value8);
    goto done4;
done27:;
    word1 = arg1;
    word2 = arg2;
    word3 = arg3;
    word8 = load<U32>(arg1, 8);
    word8 = load<U32>(word8, 12);
    arg1 = reinterpret_cast<U32(*)(U32)>(word8)((arg1 + 8u));
    word7 = load<U32>(arg1, 0);
    arg2 = load<U8>(arg1, 11);
    arg3 = ((arg2 & 128u) >> 7) ? word7 : arg1;
    word9 = load<U32>(arg1, 4);
    word8 = arg3 + ((((arg2 & 128u) >> 7) ? word9 : arg2) << 2);
    store<U32>(arg8, 56, indirect769(word1, word2, word3, arg4, arg5, arg6, arg3, word8));
    goto done4;
done26:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if ((arg1 - 1u) > 30u) goto done31;
    if ((arg2 & 4u)) goto done31;
    store<U32>(arg6, 12, arg1);
    goto done30;
done31:;
    store<U32>(arg5, 0, (arg2 | 4u));
done30:;
    goto done4;
done25:;
    store<U64>(arg8, 24, load<U64>(4602024u, 0));
    store<U64>(arg8, 16, load<U64>(4602016u, 0));
    store<U64>(arg8, 8, load<U64>(4602008u, 0));
    store<U64>(arg8, 0, load<U64>(4602000u, 0));
    store<U32>(arg8, 56, (indirect769(arg1, arg2, arg3, arg4, arg5, arg6, arg8, (arg8 + 32u))));
    goto done4;
done24:;
    store<U64>(arg8, 24, load<U64>(4602056u, 0));
    store<U64>(arg8, 16, load<U64>(4602048u, 0));
    store<U64>(arg8, 8, load<U64>(4602040u, 0));
    store<U64>(arg8, 0, load<U64>(4602032u, 0));
    store<U32>(arg8, 56, (indirect769(arg1, arg2, arg3, arg4, arg5, arg6, arg8, (arg8 + 32u))));
    goto done4;
done23:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 23) goto done33;
    if ((arg2 & 4u)) goto done33;
    store<U32>(arg6, 8, arg1);
    goto done32;
done33:;
    store<U32>(arg5, 0, (arg2 | 4u));
done32:;
    goto done4;
done22:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if ((arg1 - 1u) > 11u) goto done35;
    if ((arg2 & 4u)) goto done35;
    store<U32>(arg6, 8, arg1);
    goto done34;
done35:;
    store<U32>(arg5, 0, (arg2 | 4u));
done34:;
    goto done4;
done21:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 3u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 365) goto done37;
    if ((arg2 & 4u)) goto done37;
    store<U32>(arg6, 28, arg1);
    goto done36;
done37:;
    store<U32>(arg5, 0, (arg2 | 4u));
done36:;
    goto done4;
done20:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 12) goto done39;
    if ((arg2 & 4u)) goto done39;
    store<U32>(arg6, 16, (arg1 - 1u));
    goto done38;
done39:;
    store<U32>(arg5, 0, (arg2 | 4u));
done38:;
    goto done4;
done19:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 59) goto done41;
    if ((arg2 & 4u)) goto done41;
    store<U32>(arg6, 4, arg1);
    goto done40;
done41:;
    store<U32>(arg5, 0, (arg2 | 4u));
done40:;
    goto done4;
done18:;
    arg1 = arg8 + 56u;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, arg3);
repeat42:;
    if (!(values617(arg1, (arg2 + 8u)))) goto done43;
    word0 = value8;
    word1 = 1u;
    arg3 = load<U32>(arg1, 0);
    arg4 = load<U32>(arg3, 12);
    word2 = arg4;
    if (word2 == load<U32>(arg3, 16)) {
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 36);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(arg3);
        goto done44;
    }
    word2 = load<U32>(arg4, 0);
done44:;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 12);
    if (!reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, word2)) goto done43;
    word0 = recordreaders582(arg1);
    goto repeat42;
done43:;
    if (values564(arg1, (arg2 + 8u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    clientmem::popframe(arg2, 16);
    goto done4;
done17:;
    arg2 = arg8 + 56u;
    word1 = load<U32>(arg1, 8);
    word1 = load<U32>(word1, 8);
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)((arg1 + 8u));
    word0 = textview{arg1}.size();
    word2 = load<U32>(arg1, 16);
    arg4 = load<U8>(arg1, 23);
    word3 = arg4;
    if (word0 == (0u - (((arg4 & 128u) >> 7) ? word2 : word3))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 4u));
        goto done47;
    }
    arg3 = indirect1116(arg2, arg3, arg1, (arg1 + 24u), value8, arg5, 0u);
    arg2 = load<U32>(arg6, 8);
    if (arg1 != arg3) goto done49;
    if (arg2 != 12u) goto done49;
    store<U32>(arg6, 8, 0u);
    goto done47;
done49:;
    if ((arg3 - arg1) != 12u) goto done50;
    if (S32(arg2) > 11) goto done50;
    store<U32>(arg6, 8, (arg2 + 12u));
done50:;
done47:;
    goto done4;
done16:;
    arg7 = copymemory(arg8, 4602064u, 44u);
    store<U32>(arg7, 56, (indirect769(arg1, arg2, arg3, arg4, arg5, arg6, arg7, (arg7 + 44u))));
    goto done4;
done15:;
    store<U32>(arg8, 16, load<U32>(4602128u, 0));
    store<U64>(arg8, 8, load<U64>(4602120u, 0));
    store<U64>(arg8, 0, load<U64>(4602112u, 0));
    store<U32>(arg8, 56, (indirect769(arg1, arg2, arg3, arg4, arg5, arg6, arg8, (arg8 + 20u))));
    goto done4;
done14:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 60) goto done52;
    if ((arg2 & 4u)) goto done52;
    store<U32>(arg6, 0, arg1);
    goto done51;
done52:;
    store<U32>(arg5, 0, (arg2 | 4u));
done51:;
    goto done4;
done13:;
    store<U64>(arg8, 24, load<U64>(4602168u, 0));
    store<U64>(arg8, 16, load<U64>(4602160u, 0));
    store<U64>(arg8, 8, load<U64>(4602152u, 0));
    store<U64>(arg8, 0, load<U64>(4602144u, 0));
    store<U32>(arg8, 56, (indirect769(arg1, arg2, arg3, arg4, arg5, arg6, arg8, (arg8 + 32u))));
    goto done4;
done12:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 1u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 6) goto done54;
    if ((arg2 & 4u)) goto done54;
    store<U32>(arg6, 24, arg1);
    goto done53;
done54:;
    store<U32>(arg5, 0, (arg2 | 4u));
done53:;
    goto done4;
done11:;
    word6 = load<U32>(arg1, 0);
    word6 = load<U32>(word6, 20);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word6)(arg1, arg2, arg3, arg4, arg5, arg6);
    goto done3;
done10:;
    word1 = arg1;
    word2 = arg2;
    word3 = arg3;
    word8 = load<U32>(arg1, 8);
    word8 = load<U32>(word8, 24);
    arg1 = reinterpret_cast<U32(*)(U32)>(word8)((arg1 + 8u));
    word7 = load<U32>(arg1, 0);
    arg2 = load<U8>(arg1, 11);
    arg3 = ((arg2 & 128u) >> 7) ? word7 : arg1;
    word9 = load<U32>(arg1, 4);
    word8 = arg3 + ((((arg2 & 128u) >> 7) ? word9 : arg2) << 2);
    store<U32>(arg8, 56, indirect769(word1, word2, word3, arg4, arg5, arg6, arg3, word8));
    goto done4;
done9:;
    recordwriters1695((arg6 + 20u), (arg8 + 56u), arg3, arg5, value8);
    goto done4;
done8:;
    arg1 = indirect745((arg8 + 56u), arg3, arg5, value8, 4u);
    if (!(U32(load<U8>(arg5, 0)) & 4u)) {
        store<U32>(arg6, 20, (arg1 - 1900u));
    }
    goto done4;
done7:;
    if (!(arg7 == 37u)) {
    done6:;
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 4u));
        goto done4;
    }
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, arg3);
    arg2 = 6u;
    arg4 = arg8 + 56u;
    word0 = arg4;
    if ((values564(word0, (arg1 + 8u)))) goto done57;
    arg2 = 4u;
    word0 = value8;
    arg3 = load<U32>(arg4, 0);
    arg6 = load<U32>(arg3, 12);
    if (arg6 == load<U32>(arg3, 16)) {
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
        goto done58;
    }
    word1 = load<U32>(arg6, 0);
done58:;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 52);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, 0u) != 37u) goto done57;
    arg2 = 2u;
    word0 = recordreaders582(arg4);
    if (values564(word0, (arg1 + 8u))) {
    done57:;
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | arg2));
    }
    clientmem::popframe(arg1, 16);
done4:;
    word0 = load<U32>(arg8, 56);
done3:;
    arg1 = word0;
    clientmem::popframe(arg8, 64);
    return arg1;
}

// 原函式 2914
U32 indirect2914(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, word0, word1;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 0);
    arg4 = values631(word0);
    arg2 = load<U32>(arg1, 0);
    value6 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value6);
    if (value6 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    recordwriters1695((arg6 + 20u), (arg1 + 8u), arg3, arg5, arg4);
    arg2 = load<U32>(arg1, 8);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 2915
U32 indirect2915(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg4 = values631(word0);
    arg2 = load<U32>(frame, 0);
    value7 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value7);
    if (value7 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    indirect1696(arg1, (arg6 + 16u), (frame + 8u), arg3, arg5, arg4);
    arg1 = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2917
U32 indirect2917(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg4 = values631(word0);
    arg2 = load<U32>(frame, 0);
    value7 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value7);
    if (value7 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    indirect1697(arg1, (arg6 + 24u), (frame + 8u), arg3, arg5, arg4);
    arg1 = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2918
U32 indirect2918(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word0, word1, word2, word6, word7, word8;
    word0 = arg1;
    word1 = arg2;
    word2 = arg3;
    word7 = load<U32>(arg1, 8);
    word7 = load<U32>(word7, 20);
    arg1 = reinterpret_cast<U32(*)(U32)>(word7)((arg1 + 8u));
    word6 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 11);
    arg2 = ((arg3 & 128u) >> 7) ? word6 : arg1;
    word8 = load<U32>(arg1, 4);
    arg1 = arg3;
    word7 = arg2 + ((((arg1 & 128u) >> 7) ? word8 : arg1) << 2);
    return indirect769(word0, word1, word2, arg4, arg5, arg6, arg2, word7);
}

// 原函式 2920
U32 indirect2920(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1, word2;
    U32 word3, word6, word7, word8, word9;
    arg8 = clientmem::pushframe(32);
    store<U32>(arg8, 24, arg2);
    store<U32>(arg5, 0, 0u);
    value8 = load<U32>(arg4, 28);
    store<U32>(arg8, 8, value8);
    store<U32>(value8, 4, (load<U32>(value8, 4) + 1u));
    word0 = load<U32>(arg8, 8);
    value8 = values618(word0);
    value9 = load<U32>(arg8, 8);
    value10 = load<U32>(value9, 4) - 1u;
    store<U32>(value9, 4, value10);
    if (value10 == 4294967295u) {
        word0 = value9;
        word1 = load<U32>(value9, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    switch ((arg7 - 65u)) {
        case 0: goto done29;
        case 1: goto done28;
        case 2: goto done6;
        case 3: goto done25;
        case 4: goto done6;
        case 5: goto done24;
        case 6: goto done6;
        case 7: goto done23;
        case 8: goto done22;
        case 9: goto done6;
        case 10: goto done6;
        case 11: goto done6;
        case 12: goto done19;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done6;
        case 17: goto done15;
        case 18: goto done14;
        case 19: goto done13;
        case 20: goto done6;
        case 21: goto done6;
        case 22: goto done6;
        case 23: goto done10;
        case 24: goto done8;
        case 25: goto done6;
        case 26: goto done6;
        case 27: goto done6;
        case 28: goto done6;
        case 29: goto done6;
        case 30: goto done6;
        case 31: goto done6;
        case 32: goto done29;
        case 33: goto done28;
        case 34: goto done27;
        case 35: goto done26;
        case 36: goto done26;
        case 37: goto done6;
        case 38: goto done6;
        case 39: goto done28;
        case 40: goto done6;
        case 41: goto done21;
        case 42: goto done6;
        case 43: goto done6;
        case 44: goto done20;
        case 45: goto done18;
        case 46: goto done6;
        case 47: goto done17;
        case 48: goto done6;
        case 49: goto done16;
        case 50: goto done6;
        case 51: goto done18;
        case 52: goto done6;
        case 53: goto done6;
        case 54: goto done12;
        case 55: goto done11;
        case 56: goto done9;
        default: goto done7;
    }
done29:;
    indirect1700(arg1, (arg6 + 24u), (arg8 + 24u), arg3, arg5, value8);
    goto done4;
done28:;
    indirect1699(arg1, (arg6 + 16u), (arg8 + 24u), arg3, arg5, value8);
    goto done4;
done27:;
    word1 = arg1;
    word2 = arg2;
    word3 = arg3;
    word8 = load<U32>(arg1, 8);
    word8 = load<U32>(word8, 12);
    arg1 = reinterpret_cast<U32(*)(U32)>(word8)((arg1 + 8u));
    word7 = load<U32>(arg1, 0);
    arg2 = load<U8>(arg1, 11);
    arg3 = ((arg2 & 128u) >> 7) ? word7 : arg1;
    word9 = load<U32>(arg1, 4);
    word1 = indirect770(word1, word2, word3, arg4, arg5, arg6, arg3, (arg3 + (((arg2 & 128u) >> 7) ? word9 : arg2)));
    store<U32>(arg8, 24, word1);
    goto done4;
done26:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if ((arg1 - 1u) > 30u) goto done31;
    if ((arg2 & 4u)) goto done31;
    store<U32>(arg6, 12, arg1);
    goto done30;
done31:;
    store<U32>(arg5, 0, (arg2 | 4u));
done30:;
    goto done4;
done25:;
    store<U64>(arg8, 8, 8729435559894674725ull);
    store<U32>(arg8, 24, (indirect770(arg1, arg2, arg3, arg4, arg5, arg6, (arg8 + 8u), (arg8 + 16u))));
    goto done4;
done24:;
    store<U64>(arg8, 8, 7216223924729501989ull);
    store<U32>(arg8, 24, (indirect770(arg1, arg2, arg3, arg4, arg5, arg6, (arg8 + 8u), (arg8 + 16u))));
    goto done4;
done23:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 23) goto done33;
    if ((arg2 & 4u)) goto done33;
    store<U32>(arg6, 8, arg1);
    goto done32;
done33:;
    store<U32>(arg5, 0, (arg2 | 4u));
done32:;
    goto done4;
done22:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if ((arg1 - 1u) > 11u) goto done35;
    if ((arg2 & 4u)) goto done35;
    store<U32>(arg6, 8, arg1);
    goto done34;
done35:;
    store<U32>(arg5, 0, (arg2 | 4u));
done34:;
    goto done4;
done21:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 3u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 365) goto done37;
    if ((arg2 & 4u)) goto done37;
    store<U32>(arg6, 28, arg1);
    goto done36;
done37:;
    store<U32>(arg5, 0, (arg2 | 4u));
done36:;
    goto done4;
done20:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 12) goto done39;
    if ((arg2 & 4u)) goto done39;
    store<U32>(arg6, 16, (arg1 - 1u));
    goto done38;
done39:;
    store<U32>(arg5, 0, (arg2 | 4u));
done38:;
    goto done4;
done19:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 59) goto done41;
    if ((arg2 & 4u)) goto done41;
    store<U32>(arg6, 4, arg1);
    goto done40;
done41:;
    store<U32>(arg5, 0, (arg2 | 4u));
done40:;
    goto done4;
done18:;
    arg1 = arg8 + 24u;
    arg2 = clientmem::pushframe(16);
    store<U32>(arg2, 8, arg3);
repeat42:;
    if (!(values602(arg1, (arg2 + 8u)))) goto done43;
    arg3 = load<U32>(arg1, 0);
    arg4 = load<U32>(arg3, 12);
    word0 = arg4;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done44;
    }
    word0 = load<U8>(arg4, 0);
done44:;
    arg3 = U32(S32((word0 << 24)) >> (24 & 31));
    arg4 = load<U32>(value8, 8);
    if (S32(arg3) >= 0) {
        word0 = (load<U32>((arg4 + ((arg3 & 255u) << 2)), 0u)) & 1u;
        goto done46;
    }
    word0 = 0u;
done46:;
    if (!word0) goto done43;
    word0 = recordreaders571(arg1);
    goto repeat42;
done43:;
    if (values553(arg1, (arg2 + 8u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    clientmem::popframe(arg2, 16);
    goto done4;
done17:;
    arg2 = arg8 + 24u;
    word1 = load<U32>(arg1, 8);
    word1 = load<U32>(word1, 8);
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)((arg1 + 8u));
    word0 = textview{arg1}.size();
    word2 = load<U32>(arg1, 16);
    arg4 = load<U8>(arg1, 23);
    word3 = arg4;
    if (word0 == (0u - (((arg4 & 128u) >> 7) ? word2 : word3))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 4u));
        goto done48;
    }
    arg3 = indirect1118(arg2, arg3, arg1, (arg1 + 24u), value8, arg5, 0u);
    arg2 = load<U32>(arg6, 8);
    if (arg1 != arg3) goto done50;
    if (arg2 != 12u) goto done50;
    store<U32>(arg6, 8, 0u);
    goto done48;
done50:;
    if ((arg3 - arg1) != 12u) goto done51;
    if (S32(arg2) > 11) goto done51;
    store<U32>(arg6, 8, (arg2 + 12u));
done51:;
done48:;
    goto done4;
done16:;
    store<U32>(arg8, 15, load<U32>(4601977u, 0));
    store<U64>(arg8, 8, load<U64>(4601970u, 0));
    store<U32>(arg8, 24, (indirect770(arg1, arg2, arg3, arg4, arg5, arg6, (arg8 + 8u), (arg8 + 19u))));
    goto done4;
done15:;
    store<U8>(arg8, 12, U32(load<U8>(4601985u, 0)));
    store<U32>(arg8, 8, load<U32>(4601981u, 0));
    store<U32>(arg8, 24, (indirect770(arg1, arg2, arg3, arg4, arg5, arg6, (arg8 + 8u), (arg8 + 13u))));
    goto done4;
done14:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 2u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 60) goto done53;
    if ((arg2 & 4u)) goto done53;
    store<U32>(arg6, 0, arg1);
    goto done52;
done53:;
    store<U32>(arg5, 0, (arg2 | 4u));
done52:;
    goto done4;
done13:;
    store<U64>(arg8, 8, 5991258982297782309ull);
    store<U32>(arg8, 24, (indirect770(arg1, arg2, arg3, arg4, arg5, arg6, (arg8 + 8u), (arg8 + 16u))));
    goto done4;
done12:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 1u);
    arg2 = load<U32>(arg5, 0);
    if (S32(arg1) > 6) goto done55;
    if ((arg2 & 4u)) goto done55;
    store<U32>(arg6, 24, arg1);
    goto done54;
done55:;
    store<U32>(arg5, 0, (arg2 | 4u));
done54:;
    goto done4;
done11:;
    word6 = load<U32>(arg1, 0);
    word6 = load<U32>(word6, 20);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word6)(arg1, arg2, arg3, arg4, arg5, arg6);
    goto done3;
done10:;
    word1 = arg1;
    word2 = arg2;
    word3 = arg3;
    word8 = load<U32>(arg1, 8);
    word8 = load<U32>(word8, 24);
    arg1 = reinterpret_cast<U32(*)(U32)>(word8)((arg1 + 8u));
    word7 = load<U32>(arg1, 0);
    arg2 = load<U8>(arg1, 11);
    arg3 = ((arg2 & 128u) >> 7) ? word7 : arg1;
    word9 = load<U32>(arg1, 4);
    word1 = indirect770(word1, word2, word3, arg4, arg5, arg6, arg3, (arg3 + (((arg2 & 128u) >> 7) ? word9 : arg2)));
    store<U32>(arg8, 24, word1);
    goto done4;
done9:;
    recordwriters1698((arg6 + 20u), (arg8 + 24u), arg3, arg5, value8);
    goto done4;
done8:;
    arg1 = indirect746((arg8 + 24u), arg3, arg5, value8, 4u);
    if (!(U32(load<U8>(arg5, 0)) & 4u)) {
        store<U32>(arg6, 20, (arg1 - 1900u));
    }
    goto done4;
done7:;
    if (!(arg7 == 37u)) {
    done6:;
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 4u));
        goto done4;
    }
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, arg3);
    arg2 = 6u;
    arg4 = arg8 + 24u;
    word0 = arg4;
    if ((values553(word0, (arg1 + 8u)))) goto done58;
    arg2 = 4u;
    word0 = value8;
    arg3 = load<U32>(arg4, 0);
    arg6 = load<U32>(arg3, 12);
    if (arg6 == load<U32>(arg3, 16)) {
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 36);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
        goto done59;
    }
    word1 = load<U8>(arg6, 0);
done59:;
    word3 = load<U32>(value8, 0);
    word3 = load<U32>(word3, 36);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, U32(S32((word1 << 24)) >> (24 & 31)), 0u);
    if (word0 != 37u) goto done58;
    arg2 = 2u;
    word0 = recordreaders571(arg4);
    if (values553(word0, (arg1 + 8u))) {
    done58:;
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | arg2));
    }
    clientmem::popframe(arg1, 16);
done4:;
    word0 = load<U32>(arg8, 24);
done3:;
    arg1 = word0;
    clientmem::popframe(arg8, 32);
    return arg1;
}

// 原函式 2921
U32 indirect2921(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, word0, word1;
    arg1 = clientmem::pushframe(16);
    store<U32>(arg1, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 0);
    arg4 = values618(word0);
    arg2 = load<U32>(arg1, 0);
    value6 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value6);
    if (value6 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    recordwriters1698((arg6 + 20u), (arg1 + 8u), arg3, arg5, arg4);
    arg2 = load<U32>(arg1, 8);
    clientmem::popframe(arg1, 16);
    return arg2;
}

// 原函式 2923
U32 indirect2923(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg4 = values618(word0);
    arg2 = load<U32>(frame, 0);
    value7 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value7);
    if (value7 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    indirect1699(arg1, (arg6 + 16u), (frame + 8u), arg3, arg5, arg4);
    arg1 = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2924
U32 indirect2924(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, arg2);
    arg2 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg4 = values618(word0);
    arg2 = load<U32>(frame, 0);
    value7 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, value7);
    if (value7 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    indirect1700(arg1, (arg6 + 24u), (frame + 8u), arg3, arg5, arg4);
    arg1 = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2925
U32 indirect2925(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word0, word1, word2, word6, word7, word8;
    word0 = arg1;
    word1 = arg2;
    word2 = arg3;
    word7 = load<U32>(arg1, 8);
    word7 = load<U32>(word7, 20);
    arg1 = reinterpret_cast<U32(*)(U32)>(word7)((arg1 + 8u));
    word6 = load<U32>(arg1, 0);
    arg3 = load<U8>(arg1, 11);
    arg2 = ((arg3 & 128u) >> 7) ? word6 : arg1;
    word8 = load<U32>(arg1, 4);
    arg1 = arg3;
    return (indirect770(word0, word1, word2, arg4, arg5, arg6, arg2, (arg2 + (((arg1 & 128u) >> 7) ? word8 : arg1))));
}

// 原函式 2927
U32 indirect2927(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0, word1, word2, word4;
    arg1 = clientmem::pushframe(208);
    value5 = owners505();
    store<U32>(arg1, 0, arg5);
    value6 = arg1 + 176u;
    value10 = recordwriters599(value6, 20u, value5, 381411u, arg1);
    value7 = value6 + value10;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(value6, value7, word2);
    arg5 = arg1 + 16u;
    value5 = load<U32>(arg3, 28);
    store<U32>(arg5, 0, value5);
    store<U32>(value5, 4, (load<U32>(value5, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    value9 = values631(word0);
    value5 = load<U32>(arg5, 0);
    value11 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value11);
    if (value11 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word4 = load<U32>(value9, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, value6, value7, arg5);
    word0 = arg2;
    arg2 = (value10 << 2) + arg5;
    arg2 = U32(indirect771(word0, arg5, U32(U32(value7 == value8) ? arg2 : ((((value8 - arg1) << 2) + arg1) - 688u)), arg2, arg3, arg4));
    clientmem::popframe(arg1, 208);
    return arg2;
}

// 原函式 2928
U32 indirect2928(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5, U64 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, word0, word1, word2, word3;
    value10 = arg2;
    frame = clientmem::pushframe(432);
    store<U64>(frame, 424, 37ull);
    word2 = load<U32>(arg3, 4);
    value8 = recordwriters1114(((frame + 424u) | 1u), 416267u, word2);
    store<U32>(frame, 380, (frame + 384u));
    arg1 = owners505();
    if (value8) {
        arg2 = load<U32>(arg3, 8);
        store<U64>((frame + 64u), 0u, arg6);
        store<U64>(frame, 56, arg5);
        store<U32>(frame, 48, arg2);
        word0 = recordwriters599((frame + 384u), 30u, arg1, (frame + 424u), (frame + 48u));
        goto done3;
    }
    store<U64>(frame, 80, arg5);
    store<U64>(frame, 88, arg6);
    word0 = recordwriters599((frame + 384u), 30u, arg1, (frame + 424u), (frame + 80u));
done3:;
    value7 = word0;
    store<U32>(frame, 128, 1815u);
    value9 = frame + 368u;
    store<U32>(value9, 0, 0u);
    store<U32>(value9, 4, load<U32>(frame, 128));
    arg2 = frame + 384u;
    arg1 = arg2;
    word0 = arg1;
    if (S32(value7) >= 30) {
        arg1 = owners505();
        if (value8) {
            value7 = load<U32>(arg3, 8);
            store<U64>(frame, 16, arg6);
            store<U64>(frame, 8, arg5);
            store<U32>(frame, 0, value7);
            word0 = owners747((frame + 380u), arg1, (frame + 424u), frame);
            goto done7;
        }
        store<U64>(frame, 32, arg5);
        store<U64>(frame, 40, arg6);
        word0 = owners747((frame + 380u), arg1, (frame + 424u), (frame + 32u));
    done7:;
        value7 = word0;
        word0 = word0 == 4294967295u;
        if (word0) goto done5;
        value8 = load<U32>(value9, 0);
        arg1 = load<U32>(frame, 380);
        store<U32>(value9, 0, arg1);
        if (value8) {
            word0 = value8;
            word1 = load<U32>(value9, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value11 = arg1 + value7;
    word2 = load<U32>(arg3, 4);
    value12 = recordreaders658(arg1, value11, word2);
    store<U32>(frame, 128, 1815u);
    store<U32>(frame, 120, 0u);
    store<U32>(frame, 124, load<U32>(frame, 128));
    if ((frame + 384u) == arg1) {
        value7 = frame + 128u;
        goto done10;
    }
    value7 = allocblock((value7 << 3));
    word0 = !value7;
    if (word0) goto done5;
    arg2 = load<U32>(frame, 120);
    store<U32>(frame, 120, value7);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(frame, 124);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = arg1;
done10:;
    arg1 = frame + 104u;
    value8 = load<U32>(arg3, 28);
    store<U32>(arg1, 0, value8);
    store<U32>(value8, 4, (load<U32>(value8, 4) + 1u));
    indirect1701(arg2, value12, value11, value7, (frame + 116u), (frame + 112u), arg1);
    arg1 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(frame, 116);
    word3 = load<U32>(frame, 112);
    arg2 = indirect771(value10, value7, word2, word3, arg3, arg4);
    arg1 = load<U32>(frame, 120);
    store<U32>(frame, 120, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(frame, 124);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(value9, 0);
    store<U32>(value9, 0, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(value9, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 432);
    word0 = arg2;
    goto done2;
done5:;
    browserhooks413();
    __builtin_trap();
done2:;
    return word0;
}

// 原函式 2929
U32 indirect2929(U32 arg1, U32 arg2, U32 arg3, U32 arg4, F64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0, word1, word2, word3;
    value9 = arg2;
    frame = clientmem::pushframe(384);
    store<U64>(frame, 376, 37ull);
    word2 = load<U32>(arg3, 4);
    value7 = recordwriters1114(((frame + 376u) | 1u), 4601969u, word2);
    store<U32>(frame, 332, (frame + 336u));
    arg1 = owners505();
    if (value7) {
        arg2 = load<U32>(arg3, 8);
        store<F64>(frame, 40, arg5);
        store<U32>(frame, 32, arg2);
        word0 = recordwriters599((frame + 336u), 30u, arg1, (frame + 376u), (frame + 32u));
        goto done3;
    }
    store<F64>(frame, 48, arg5);
    word0 = recordwriters599((frame + 336u), 30u, arg1, (frame + 376u), (frame + 48u));
done3:;
    value6 = word0;
    store<U32>(frame, 80, 1815u);
    value8 = frame + 320u;
    store<U32>(value8, 0, 0u);
    store<U32>(value8, 4, load<U32>(frame, 80));
    arg2 = frame + 336u;
    arg1 = arg2;
    word0 = arg1;
    if (S32(value6) >= 30) {
        arg1 = owners505();
        if (value7) {
            value6 = load<U32>(arg3, 8);
            store<F64>(frame, 8, arg5);
            store<U32>(frame, 0, value6);
            word0 = owners747((frame + 332u), arg1, (frame + 376u), frame);
            goto done7;
        }
        store<F64>(frame, 16, arg5);
        word0 = owners747((frame + 332u), arg1, (frame + 376u), (frame + 16u));
    done7:;
        value6 = word0;
        word0 = word0 == 4294967295u;
        if (word0) goto done5;
        value7 = load<U32>(value8, 0);
        arg1 = load<U32>(frame, 332);
        store<U32>(value8, 0, arg1);
        if (value7) {
            word0 = value7;
            word1 = load<U32>(value8, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value10 = arg1 + value6;
    word2 = load<U32>(arg3, 4);
    value11 = recordreaders658(arg1, value10, word2);
    store<U32>(frame, 80, 1815u);
    store<U32>(frame, 72, 0u);
    store<U32>(frame, 76, load<U32>(frame, 80));
    if ((frame + 336u) == arg1) {
        value6 = frame + 80u;
        goto done10;
    }
    value6 = allocblock((value6 << 3));
    word0 = !value6;
    if (word0) goto done5;
    arg2 = load<U32>(frame, 72);
    store<U32>(frame, 72, value6);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(frame, 76);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = arg1;
done10:;
    arg1 = frame + 56u;
    value7 = load<U32>(arg3, 28);
    store<U32>(arg1, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    indirect1701(arg2, value11, value10, value6, (frame + 68u), (frame + 64u), arg1);
    arg1 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(frame, 68);
    word3 = load<U32>(frame, 64);
    arg2 = indirect771(value9, value6, word2, word3, arg3, arg4);
    arg1 = load<U32>(frame, 72);
    store<U32>(frame, 72, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(frame, 76);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(value8, 0);
    store<U32>(value8, 0, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(value8, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 384);
    word0 = arg2;
    goto done2;
done5:;
    browserhooks413();
    __builtin_trap();
done2:;
    return word0;
}

// 原函式 2931
U32 indirect2931(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word1, word2, word3;
    arg1 = clientmem::pushframe(256);
    store<U64>(arg1, 248, 37ull);
    value6 = arg1 + 248u;
    recordwriters808((value6 | 1u), 385137u, 0u, load<U32>(arg3, 4));
    value7 = owners505();
    store<U64>(arg1, 0, arg5);
    value5 = arg1 + 224u;
    value8 = recordwriters599(value5, 24u, value7, value6, arg1) + value5;
    word2 = load<U32>(arg3, 4);
    value9 = recordreaders658(value5, value8, word2);
    value6 = arg1 + 16u;
    value7 = load<U32>(arg3, 28);
    store<U32>(value6, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    value7 = arg1 + 32u;
    indirect1113(value5, value9, value8, value7, (arg1 + 28u), (arg1 + 24u), value6);
    value5 = load<U32>(value6, 0);
    value6 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value6);
    if (value6 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect771(arg2, value7, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 256);
    return arg2;
}

// 原函式 2932
U32 indirect2932(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 word2, word3;
    arg1 = clientmem::pushframe(160);
    store<U64>(arg1, 152, 37ull);
    value5 = arg1 + 152u;
    recordwriters808((value5 | 1u), 386045u, 0u, load<U32>(arg3, 4));
    value6 = owners505();
    store<U32>(arg1, 0, arg5);
    arg5 = arg1 + 139u;
    value7 = recordwriters599(arg5, 13u, value6, value5, arg1) + arg5;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(arg5, value7, word2);
    value5 = arg1 + 16u;
    value6 = load<U32>(arg3, 28);
    store<U32>(value5, 0, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    value6 = arg1 + 32u;
    indirect1113(arg5, value8, value7, value6, (arg1 + 28u), (arg1 + 24u), value5);
    arg5 = load<U32>(value5, 0);
    value5 = load<U32>(arg5, 4) - 1u;
    store<U32>(arg5, 4, value5);
    if (value5 == 4294967295u) {
        word0 = arg5;
        word1 = load<U32>(arg5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect771(arg2, value6, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 160);
    return arg2;
}

// 原函式 2933
U32 indirect2933(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word1, word2, word3;
    arg1 = clientmem::pushframe(256);
    store<U64>(arg1, 248, 37ull);
    value6 = arg1 + 248u;
    recordwriters808((value6 | 1u), 385137u, 1u, load<U32>(arg3, 4));
    value7 = owners505();
    store<U64>(arg1, 0, arg5);
    value5 = arg1 + 224u;
    value8 = recordwriters599(value5, 24u, value7, value6, arg1) + value5;
    word2 = load<U32>(arg3, 4);
    value9 = recordreaders658(value5, value8, word2);
    value6 = arg1 + 16u;
    value7 = load<U32>(arg3, 28);
    store<U32>(value6, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    value7 = arg1 + 32u;
    indirect1113(value5, value9, value8, value7, (arg1 + 28u), (arg1 + 24u), value6);
    value5 = load<U32>(value6, 0);
    value6 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value6);
    if (value6 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect771(arg2, value7, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 256);
    return arg2;
}

// 原函式 2934
U32 indirect2934(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 word2, word3;
    arg1 = clientmem::pushframe(160);
    store<U64>(arg1, 152, 37ull);
    value5 = arg1 + 152u;
    recordwriters808((value5 | 1u), 386045u, 1u, load<U32>(arg3, 4));
    value6 = owners505();
    store<U32>(arg1, 0, arg5);
    arg5 = arg1 + 139u;
    value7 = recordwriters599(arg5, 13u, value6, value5, arg1) + arg5;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(arg5, value7, word2);
    value5 = arg1 + 16u;
    value6 = load<U32>(arg3, 28);
    store<U32>(value5, 0, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    value6 = arg1 + 32u;
    indirect1113(arg5, value8, value7, value6, (arg1 + 28u), (arg1 + 24u), value5);
    arg5 = load<U32>(value5, 0);
    value5 = load<U32>(arg5, 4) - 1u;
    store<U32>(arg5, 4, value5);
    if (value5 == 4294967295u) {
        word0 = arg5;
        word1 = load<U32>(arg5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect771(arg2, value6, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 160);
    return arg2;
}

// 原函式 2935
U32 indirect2935(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word2, word5;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 24, arg2);
    if (!(U32(load<U8>(arg3, 4)) & 1u)) {
        word5 = load<U32>(arg1, 0);
        word5 = load<U32>(word5, 24);
        arg3 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(arg1, arg2, arg3, arg4, arg5);
        goto done2;
    }
    arg1 = load<U32>(arg3, 28);
    store<U32>(frame, 8, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 8);
    arg1 = values920(word0);
    arg2 = load<U32>(frame, 8);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (arg5) {
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    word0 = frame + 8u;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 28);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done5:;
    store<U32>(frame, 0, (recordwriters659((frame + 8u))));
repeat7:;
    arg1 = recordwriters807((frame + 8u));
    arg2 = load<U32>(frame, 0);
    if (arg1 != arg2) {
        indirect1721((frame + 24u), load<U32>(arg2, 0));
        store<U32>(frame, 0, (load<U32>(frame, 0) + 4u));
        goto repeat7;
    }
    arg3 = load<U32>(frame, 24);
    word0 = owners536((frame + 8u));
done2:;
    clientmem::popframe(frame, 32);
    return arg3;
}

// 原函式 2936
U32 indirect2936(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0, word1, word2, word4;
    arg1 = clientmem::pushframe(96);
    value5 = owners505();
    store<U32>(arg1, 0, arg5);
    value6 = arg1 + 64u;
    value10 = recordwriters599(value6, 20u, value5, 381411u, arg1);
    value7 = value6 + value10;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(value6, value7, word2);
    arg5 = arg1 + 16u;
    value5 = load<U32>(arg3, 28);
    store<U32>(arg5, 0, value5);
    store<U32>(value5, 4, (load<U32>(value5, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    value9 = values618(word0);
    value5 = load<U32>(arg5, 0);
    value11 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value11);
    if (value11 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word4 = load<U32>(value9, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value9, value6, value7, arg5);
    word0 = arg2;
    arg2 = arg5 + value10;
    arg2 = U32(indirect727(word0, arg5, U32(U32(value7 == value8) ? arg2 : (((value8 - arg1) + arg1) - 48u)), arg2, arg3, arg4));
    clientmem::popframe(arg1, 96);
    return arg2;
}

// 原函式 2938
U32 indirect2938(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5, U64 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, word0, word1, word2, word3;
    value10 = arg2;
    frame = clientmem::pushframe(256);
    store<U64>(frame, 248, 37ull);
    word2 = load<U32>(arg3, 4);
    value8 = recordwriters1114(((frame + 248u) | 1u), 416267u, word2);
    store<U32>(frame, 204, (frame + 208u));
    arg1 = owners505();
    if (value8) {
        arg2 = load<U32>(arg3, 8);
        store<U64>((frame + 64u), 0u, arg6);
        store<U64>(frame, 56, arg5);
        store<U32>(frame, 48, arg2);
        word0 = recordwriters599((frame + 208u), 30u, arg1, (frame + 248u), (frame + 48u));
        goto done3;
    }
    store<U64>(frame, 80, arg5);
    store<U64>(frame, 88, arg6);
    word0 = recordwriters599((frame + 208u), 30u, arg1, (frame + 248u), (frame + 80u));
done3:;
    value7 = word0;
    store<U32>(frame, 128, 1815u);
    value9 = frame + 192u;
    store<U32>(value9, 0, 0u);
    store<U32>(value9, 4, load<U32>(frame, 128));
    arg2 = frame + 208u;
    arg1 = arg2;
    word0 = arg1;
    if (S32(value7) >= 30) {
        arg1 = owners505();
        if (value8) {
            value7 = load<U32>(arg3, 8);
            store<U64>(frame, 16, arg6);
            store<U64>(frame, 8, arg5);
            store<U32>(frame, 0, value7);
            word0 = owners747((frame + 204u), arg1, (frame + 248u), frame);
            goto done7;
        }
        store<U64>(frame, 32, arg5);
        store<U64>(frame, 40, arg6);
        word0 = owners747((frame + 204u), arg1, (frame + 248u), (frame + 32u));
    done7:;
        value7 = word0;
        word0 = word0 == 4294967295u;
        if (word0) goto done5;
        value8 = load<U32>(value9, 0);
        arg1 = load<U32>(frame, 204);
        store<U32>(value9, 0, arg1);
        if (value8) {
            word0 = value8;
            word1 = load<U32>(value9, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value11 = arg1 + value7;
    word2 = load<U32>(arg3, 4);
    value12 = recordreaders658(arg1, value11, word2);
    store<U32>(frame, 128, 1815u);
    store<U32>(frame, 120, 0u);
    store<U32>(frame, 124, load<U32>(frame, 128));
    if ((frame + 208u) == arg1) {
        value7 = frame + 128u;
        goto done10;
    }
    value7 = allocblock((value7 << 1));
    word0 = !value7;
    if (word0) goto done5;
    arg2 = load<U32>(frame, 120);
    store<U32>(frame, 120, value7);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(frame, 124);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = arg1;
done10:;
    arg1 = frame + 104u;
    value8 = load<U32>(arg3, 28);
    store<U32>(arg1, 0, value8);
    store<U32>(value8, 4, (load<U32>(value8, 4) + 1u));
    indirect1703(arg2, value12, value11, value7, (frame + 116u), (frame + 112u), arg1);
    arg1 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(frame, 116);
    word3 = load<U32>(frame, 112);
    arg2 = indirect727(value10, value7, word2, word3, arg3, arg4);
    arg1 = load<U32>(frame, 120);
    store<U32>(frame, 120, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(frame, 124);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(value9, 0);
    store<U32>(value9, 0, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(value9, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 256);
    word0 = arg2;
    goto done2;
done5:;
    browserhooks413();
    __builtin_trap();
done2:;
    return word0;
}

// 原函式 2939
U32 indirect2939(U32 arg1, U32 arg2, U32 arg3, U32 arg4, F64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0, word1, word2, word3;
    value9 = arg2;
    frame = clientmem::pushframe(208);
    store<U64>(frame, 200, 37ull);
    word2 = load<U32>(arg3, 4);
    value7 = recordwriters1114(((frame + 200u) | 1u), 4601969u, word2);
    store<U32>(frame, 156, (frame + 160u));
    arg1 = owners505();
    if (value7) {
        arg2 = load<U32>(arg3, 8);
        store<F64>(frame, 40, arg5);
        store<U32>(frame, 32, arg2);
        word0 = recordwriters599((frame + 160u), 30u, arg1, (frame + 200u), (frame + 32u));
        goto done3;
    }
    store<F64>(frame, 48, arg5);
    word0 = recordwriters599((frame + 160u), 30u, arg1, (frame + 200u), (frame + 48u));
done3:;
    value6 = word0;
    store<U32>(frame, 80, 1815u);
    value8 = frame + 144u;
    store<U32>(value8, 0, 0u);
    store<U32>(value8, 4, load<U32>(frame, 80));
    arg2 = frame + 160u;
    arg1 = arg2;
    word0 = arg1;
    if (S32(value6) >= 30) {
        arg1 = owners505();
        if (value7) {
            value6 = load<U32>(arg3, 8);
            store<F64>(frame, 8, arg5);
            store<U32>(frame, 0, value6);
            word0 = owners747((frame + 156u), arg1, (frame + 200u), frame);
            goto done7;
        }
        store<F64>(frame, 16, arg5);
        word0 = owners747((frame + 156u), arg1, (frame + 200u), (frame + 16u));
    done7:;
        value6 = word0;
        word0 = word0 == 4294967295u;
        if (word0) goto done5;
        value7 = load<U32>(value8, 0);
        arg1 = load<U32>(frame, 156);
        store<U32>(value8, 0, arg1);
        if (value7) {
            word0 = value7;
            word1 = load<U32>(value8, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
    }
    value10 = arg1 + value6;
    word2 = load<U32>(arg3, 4);
    value11 = recordreaders658(arg1, value10, word2);
    store<U32>(frame, 80, 1815u);
    store<U32>(frame, 72, 0u);
    store<U32>(frame, 76, load<U32>(frame, 80));
    if ((frame + 160u) == arg1) {
        value6 = frame + 80u;
        goto done10;
    }
    value6 = allocblock((value6 << 1));
    word0 = !value6;
    if (word0) goto done5;
    arg2 = load<U32>(frame, 72);
    store<U32>(frame, 72, value6);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(frame, 76);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = arg1;
done10:;
    arg1 = frame + 56u;
    value7 = load<U32>(arg3, 28);
    store<U32>(arg1, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    indirect1703(arg2, value11, value10, value6, (frame + 68u), (frame + 64u), arg1);
    arg1 = load<U32>(arg1, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(frame, 68);
    word3 = load<U32>(frame, 64);
    arg2 = indirect727(value9, value6, word2, word3, arg3, arg4);
    arg1 = load<U32>(frame, 72);
    store<U32>(frame, 72, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(frame, 76);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(value8, 0);
    store<U32>(value8, 0, 0u);
    if (arg1) {
        word0 = arg1;
        word1 = load<U32>(value8, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(frame, 208);
    word0 = arg2;
    goto done2;
done5:;
    browserhooks413();
    __builtin_trap();
done2:;
    return word0;
}

// 原函式 2940
U32 indirect2940(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word1, word2, word3;
    arg1 = clientmem::pushframe(112);
    store<U64>(arg1, 104, 37ull);
    value6 = arg1 + 104u;
    recordwriters808((value6 | 1u), 385137u, 0u, load<U32>(arg3, 4));
    value7 = owners505();
    store<U64>(arg1, 0, arg5);
    value5 = arg1 + 80u;
    value8 = recordwriters599(value5, 24u, value7, value6, arg1) + value5;
    word2 = load<U32>(arg3, 4);
    value9 = recordreaders658(value5, value8, word2);
    value6 = arg1 + 16u;
    value7 = load<U32>(arg3, 28);
    store<U32>(value6, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    value7 = arg1 + 32u;
    indirect1115(value5, value9, value8, value7, (arg1 + 28u), (arg1 + 24u), value6);
    value5 = load<U32>(value6, 0);
    value6 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value6);
    if (value6 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect727(arg2, value7, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 112);
    return arg2;
}

// 原函式 2941
U32 indirect2941(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 word2, word3;
    arg1 = clientmem::pushframe(80);
    store<U64>(arg1, 72, 37ull);
    value5 = arg1 + 72u;
    recordwriters808((value5 | 1u), 386045u, 0u, load<U32>(arg3, 4));
    value6 = owners505();
    store<U32>(arg1, 0, arg5);
    arg5 = arg1 + 59u;
    value7 = recordwriters599(arg5, 13u, value6, value5, arg1) + arg5;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(arg5, value7, word2);
    value5 = arg1 + 16u;
    value6 = load<U32>(arg3, 28);
    store<U32>(value5, 0, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    value6 = arg1 + 32u;
    indirect1115(arg5, value8, value7, value6, (arg1 + 28u), (arg1 + 24u), value5);
    arg5 = load<U32>(value5, 0);
    value5 = load<U32>(arg5, 4) - 1u;
    store<U32>(arg5, 4, value5);
    if (value5 == 4294967295u) {
        word0 = arg5;
        word1 = load<U32>(arg5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect727(arg2, value6, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 80);
    return arg2;
}

// 原函式 2942
U32 indirect2942(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U64 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 word1, word2, word3;
    arg1 = clientmem::pushframe(112);
    store<U64>(arg1, 104, 37ull);
    value6 = arg1 + 104u;
    recordwriters808((value6 | 1u), 385137u, 1u, load<U32>(arg3, 4));
    value7 = owners505();
    store<U64>(arg1, 0, arg5);
    value5 = arg1 + 80u;
    value8 = recordwriters599(value5, 24u, value7, value6, arg1) + value5;
    word2 = load<U32>(arg3, 4);
    value9 = recordreaders658(value5, value8, word2);
    value6 = arg1 + 16u;
    value7 = load<U32>(arg3, 28);
    store<U32>(value6, 0, value7);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    value7 = arg1 + 32u;
    indirect1115(value5, value9, value8, value7, (arg1 + 28u), (arg1 + 24u), value6);
    value5 = load<U32>(value6, 0);
    value6 = load<U32>(value5, 4) - 1u;
    store<U32>(value5, 4, value6);
    if (value6 == 4294967295u) {
        word0 = value5;
        word1 = load<U32>(value5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect727(arg2, value7, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 112);
    return arg2;
}

// 原函式 2943
U32 indirect2943(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0, word1;
    U32 word2, word3;
    arg1 = clientmem::pushframe(80);
    store<U64>(arg1, 72, 37ull);
    value5 = arg1 + 72u;
    recordwriters808((value5 | 1u), 386045u, 1u, load<U32>(arg3, 4));
    value6 = owners505();
    store<U32>(arg1, 0, arg5);
    arg5 = arg1 + 59u;
    value7 = recordwriters599(arg5, 13u, value6, value5, arg1) + arg5;
    word2 = load<U32>(arg3, 4);
    value8 = recordreaders658(arg5, value7, word2);
    value5 = arg1 + 16u;
    value6 = load<U32>(arg3, 28);
    store<U32>(value5, 0, value6);
    store<U32>(value6, 4, (load<U32>(value6, 4) + 1u));
    value6 = arg1 + 32u;
    indirect1115(arg5, value8, value7, value6, (arg1 + 28u), (arg1 + 24u), value5);
    arg5 = load<U32>(value5, 0);
    value5 = load<U32>(arg5, 4) - 1u;
    store<U32>(arg5, 4, value5);
    if (value5 == 4294967295u) {
        word0 = arg5;
        word1 = load<U32>(arg5, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word2 = load<U32>(arg1, 28);
    word3 = load<U32>(arg1, 24);
    arg2 = indirect727(arg2, value6, word2, word3, arg3, arg4);
    clientmem::popframe(arg1, 80);
    return arg2;
}

// 原函式 2944
U32 indirect2944(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word1, word2, word5;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 24, arg2);
    if (!(U32(load<U8>(arg3, 4)) & 1u)) {
        word5 = load<U32>(arg1, 0);
        word5 = load<U32>(word5, 24);
        arg3 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(arg1, arg2, arg3, arg4, arg5);
        goto done2;
    }
    arg1 = load<U32>(arg3, 28);
    store<U32>(frame, 8, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 8);
    arg1 = values922(word0);
    arg2 = load<U32>(frame, 8);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (arg5) {
        word0 = frame + 8u;
        word1 = arg1;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    word0 = frame + 8u;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 28);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done5:;
    store<U32>(frame, 0, (recordwriters659((frame + 8u))));
repeat7:;
    arg1 = recordwriters809((frame + 8u));
    arg2 = load<U32>(frame, 0);
    if (arg1 != arg2) {
        recordwriters1725((frame + 24u), U32(load<S8>(arg2, 0)));
        store<U32>(frame, 0, (load<U32>(frame, 0) + 1u));
        goto repeat7;
    }
    arg3 = load<U32>(frame, 24);
    word0 = releasetextbuffer((frame + 8u));
done2:;
    clientmem::popframe(frame, 32);
    return arg3;
}

// 原函式 2945
U32 indirect2945(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    U32 word4, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    value6 = zerothreewords((arg1 + 208u));
    value7 = arg1 + 16u;
    arg2 = load<U32>(arg4, 28);
    store<U32>(value7, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    arg2 = values631(word0);
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 48);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, 4601936u, 4601962u, (arg1 + 224u));
    arg2 = load<U32>(arg1, 16);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = zerothreewords((arg1 + 192u));
    word0 = arg3;
    word1 = textview{arg3}.capacity();
    resizetext(word0, word1);
    arg2 = textview{arg3}.data();
    store<U32>(arg1, 188, arg2);
    store<U32>(arg1, 12, value7);
    store<U32>(arg1, 8, 0u);
repeat4:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done5;
    word0 = load<U32>(arg1, 188);
    arg4 = textview{arg3}.size();
    word2 = arg4;
    if (word0 == (arg2 + word2)) {
        resizetext(arg3, (arg4 << 1));
        word0 = arg3;
        word1 = textview{arg3}.capacity();
        resizetext(word0, word1);
        arg2 = textview{arg3}.data();
        store<U32>(arg1, 188, (arg2 + arg4));
    }
    arg4 = load<U32>(arg1, 344);
    value7 = load<U32>(arg4, 12);
    word0 = value7;
    if (word0 == load<U32>(arg4, 16)) {
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg4);
        goto done8;
    }
    word0 = load<U32>(value7, 0);
done8:;
    word6 = load<U32>(value6, 4);
    word7 = load<U8>(value6, 11);
    word0 = recordwriters919(word0, 16u, arg2, (arg1 + 188u), (arg1 + 8u), 0u, word6, word7, (arg1 + 16u), (arg1 + 12u), (arg1 + 224u));
    if (word0) goto done5;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat4;
done5:;
    resizetext(arg3, (load<U32>(arg1, 188) - arg2));
    arg2 = textview{arg3}.data();
    arg4 = owners505();
    store<U32>(arg1, 0, arg6);
    if (recordwriters1706(arg2, arg4, arg1) != 1u) {
        store<U32>(arg5, 0, 4u);
    }
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg2 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg3);
    word0 = releasetextbuffer(value6);
    clientmem::popframe(arg1, 352);
    return arg2;
}

// 原函式 2946
U32 indirect2946(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    U64 value9 = 0;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(384);
    store<U32>(arg1, 368, arg3);
    store<U32>(arg1, 376, arg2);
    indirect1320((arg1 + 216u), arg4, (arg1 + 240u), (arg1 + 236u), (arg1 + 232u));
    arg2 = zerothreewords((arg1 + 200u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 196, arg4);
    store<U32>(arg1, 28, (arg1 + 32u));
    store<U32>(arg1, 24, 0u);
    store<U8>(arg1, 23, 1u);
    store<U8>(arg1, 22, 69u);
    value6 = load<U32>(arg1, 232);
    value7 = load<U32>(arg1, 236);
repeat3:;
    if (!(values617((arg1 + 376u), (arg1 + 368u)))) goto done4;
    word0 = load<U32>(arg1, 196);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 196, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 376);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value8, 0);
done7:;
    word1 = arg1 + 23u;
    word7 = arg1 + 216u;
    word8 = arg1 + 32u;
    word0 = recordwriters1319(word0, word1, (arg1 + 22u), arg4, (arg1 + 196u), value7, value6, word7, word8, (arg1 + 28u), (arg1 + 24u), (arg1 + 240u));
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 376u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 28);
    if (!textview{arg1, 216}.size()) goto done9;
    if (!load<U8>(arg1, 23)) goto done9;
    if (S32((arg3 - (arg1 + 32u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 24));
    arg3 = arg3 + 4u;
done9:;
    recordwriters1707(arg1, arg4, load<U32>(arg1, 196), arg5);
    value9 = load<U64>(arg1, 0);
    store<U64>(arg6, 8, load<U64>(arg1, 8));
    store<U64>(arg6, 0, value9);
    recordwriters600((arg1 + 216u), (arg1 + 32u), arg3, arg5);
    if (values564((arg1 + 376u), (arg1 + 368u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 376);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 216u));
    clientmem::popframe(arg1, 384);
    return arg3;
}

// 原函式 2947
U32 indirect2947(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(368);
    store<U32>(arg1, 352, arg3);
    store<U32>(arg1, 360, arg2);
    indirect1320((arg1 + 200u), arg4, (arg1 + 224u), (arg1 + 220u), (arg1 + 216u));
    arg2 = zerothreewords((arg1 + 184u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 180, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    store<U8>(arg1, 7, 1u);
    store<U8>(arg1, 6, 69u);
    value6 = load<U32>(arg1, 216);
    value7 = load<U32>(arg1, 220);
repeat3:;
    if (!(values617((arg1 + 360u), (arg1 + 352u)))) goto done4;
    word0 = load<U32>(arg1, 180);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 180, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 360);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value8, 0);
done7:;
    word1 = arg1 + 7u;
    word7 = arg1 + 200u;
    word8 = arg1 + 16u;
    word0 = recordwriters1319(word0, word1, (arg1 + 6u), arg4, (arg1 + 180u), value7, value6, word7, word8, (arg1 + 12u), (arg1 + 8u), (arg1 + 224u));
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 360u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 200}.size()) goto done9;
    if (!load<U8>(arg1, 7)) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 180);
    store<F64>(arg6, 0, recordwriters1708(arg4, word2, arg5));
    recordwriters600((arg1 + 200u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 360u), (arg1 + 352u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 360);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 200u));
    clientmem::popframe(arg1, 368);
    return arg3;
}

// 原函式 2948
U32 indirect2948(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, word0, word1, word2;
    U32 word7, word8;
    arg4 = load<U32>(arg4, 28);
    arg1 = clientmem::pushframe(368);
    store<U32>(arg1, 352, arg3);
    store<U32>(arg1, 360, arg2);
    indirect1320((arg1 + 200u), arg4, (arg1 + 224u), (arg1 + 220u), (arg1 + 216u));
    arg2 = zerothreewords((arg1 + 184u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 180, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    store<U8>(arg1, 7, 1u);
    store<U8>(arg1, 6, 69u);
    value6 = load<U32>(arg1, 216);
    value7 = load<U32>(arg1, 220);
repeat3:;
    if (!(values617((arg1 + 360u), (arg1 + 352u)))) goto done4;
    word0 = load<U32>(arg1, 180);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 180, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 360);
    value8 = load<U32>(arg3, 12);
    word0 = value8;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value8, 0);
done7:;
    word1 = arg1 + 7u;
    word7 = arg1 + 200u;
    word8 = arg1 + 16u;
    word0 = recordwriters1319(word0, word1, (arg1 + 6u), arg4, (arg1 + 180u), value7, value6, word7, word8, (arg1 + 12u), (arg1 + 8u), (arg1 + 224u));
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 360u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 200}.size()) goto done9;
    if (!load<U8>(arg1, 7)) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 180);
    store<F32>(arg6, 0, recordwriters1709(arg4, word2, arg5));
    recordwriters600((arg1 + 200u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 360u), (arg1 + 352u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 360);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 200u));
    clientmem::popframe(arg1, 368);
    return arg3;
}

// 原函式 2949
U32 indirect2949(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    word0 = load<U32>(arg4, 4);
    value7 = values748(word0);
    word0 = load<U32>(arg4, 28);
    value6 = indirect1011(word0, (arg1 + 224u));
    indirect1009((arg1 + 208u), load<U32>(arg4, 28), (arg1 + 332u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value8 = load<U32>(arg1, 332);
repeat3:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 344);
    value9 = load<U32>(arg3, 12);
    word0 = value9;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value9, 0);
done7:;
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters919(word0, value7, arg4, (arg1 + 188u), (arg1 + 8u), value8, word6, word7, (arg1 + 16u), (arg1 + 12u), value6);
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U64>(arg6, 0, recordwriters1710(arg4, word2, arg5, value7));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 352);
    return arg3;
}

// 原函式 2950
U32 indirect2950(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    word0 = load<U32>(arg4, 4);
    value7 = values748(word0);
    word0 = load<U32>(arg4, 28);
    value6 = indirect1011(word0, (arg1 + 224u));
    indirect1009((arg1 + 208u), load<U32>(arg4, 28), (arg1 + 332u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value8 = load<U32>(arg1, 332);
repeat3:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 344);
    value9 = load<U32>(arg3, 12);
    word0 = value9;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value9, 0);
done7:;
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters919(word0, value7, arg4, (arg1 + 188u), (arg1 + 8u), value8, word6, word7, (arg1 + 16u), (arg1 + 12u), value6);
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U16>(arg6, 0, recordwriters1713(arg4, word2, arg5, value7));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 352);
    return arg3;
}

// 原函式 2951
U32 indirect2951(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    word0 = load<U32>(arg4, 4);
    value7 = values748(word0);
    word0 = load<U32>(arg4, 28);
    value6 = indirect1011(word0, (arg1 + 224u));
    indirect1009((arg1 + 208u), load<U32>(arg4, 28), (arg1 + 332u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value8 = load<U32>(arg1, 332);
repeat3:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 344);
    value9 = load<U32>(arg3, 12);
    word0 = value9;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value9, 0);
done7:;
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters919(word0, value7, arg4, (arg1 + 188u), (arg1 + 8u), value8, word6, word7, (arg1 + 16u), (arg1 + 12u), value6);
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U64>(arg6, 0, recordwriters1714(arg4, word2, arg5, value7));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 352);
    return arg3;
}

// 原函式 2952
U32 indirect2952(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    U32 word2, word6, word7;
    arg1 = clientmem::pushframe(352);
    store<U32>(arg1, 336, arg3);
    store<U32>(arg1, 344, arg2);
    word0 = load<U32>(arg4, 4);
    value7 = values748(word0);
    word0 = load<U32>(arg4, 28);
    value6 = indirect1011(word0, (arg1 + 224u));
    indirect1009((arg1 + 208u), load<U32>(arg4, 28), (arg1 + 332u));
    arg2 = zerothreewords((arg1 + 192u));
    word0 = arg2;
    word1 = textview{arg2}.capacity();
    resizetext(word0, word1);
    arg4 = textview{arg2}.data();
    store<U32>(arg1, 188, arg4);
    store<U32>(arg1, 12, (arg1 + 16u));
    store<U32>(arg1, 8, 0u);
    value8 = load<U32>(arg1, 332);
repeat3:;
    if (!(values617((arg1 + 344u), (arg1 + 336u)))) goto done4;
    word0 = load<U32>(arg1, 188);
    arg3 = textview{arg2}.size();
    word2 = arg3;
    if (word0 == (arg4 + word2)) {
        resizetext(arg2, (arg3 << 1));
        word0 = arg2;
        word1 = textview{arg2}.capacity();
        resizetext(word0, word1);
        arg4 = textview{arg2}.data();
        store<U32>(arg1, 188, (arg4 + arg3));
    }
    arg3 = load<U32>(arg1, 344);
    value9 = load<U32>(arg3, 12);
    word0 = value9;
    if (word0 == load<U32>(arg3, 16)) {
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
        goto done7;
    }
    word0 = load<U32>(value9, 0);
done7:;
    word6 = load<U32>(arg1, 212);
    word7 = load<U8>(arg1, 219);
    word0 = recordwriters919(word0, value7, arg4, (arg1 + 188u), (arg1 + 8u), value8, word6, word7, (arg1 + 16u), (arg1 + 12u), value6);
    if (word0) goto done4;
    word0 = recordreaders582((arg1 + 344u));
    goto repeat3;
done4:;
    arg3 = load<U32>(arg1, 12);
    if (!textview{arg1, 208}.size()) goto done9;
    if (S32((arg3 - (arg1 + 16u))) > 159) goto done9;
    store<U32>(arg3, 0, load<U32>(arg1, 8));
    arg3 = arg3 + 4u;
done9:;
    word2 = load<U32>(arg1, 188);
    store<U32>(arg6, 0, recordwriters1716(arg4, word2, arg5, value7));
    recordwriters600((arg1 + 208u), (arg1 + 16u), arg3, arg5);
    if (values564((arg1 + 344u), (arg1 + 336u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg3 = load<U32>(arg1, 344);
    word0 = releasetextbuffer(arg2);
    word0 = releasetextbuffer((arg1 + 208u));
    clientmem::popframe(arg1, 352);
    return arg3;
}

// 原函式 2953
U32 indirect2953(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1, word2, word7;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 24, arg2);
    if (!(!(U32(load<U8>(arg4, 4)) & 1u))) goto branch3;
    store<U32>(frame, 0, 4294967295u);
    word7 = load<U32>(arg1, 0);
    word7 = load<U32>(word7, 16);
    arg2 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32, U32)>(word7)(arg1, arg2, arg3, arg4, arg5, frame);
    store<U32>(frame, 24, arg2);
    switch (load<U32>(frame, 0)) {
        case 0: goto done6;
        case 1: goto done5;
        default: goto done4;
    }
done6:;
    store<U8>(arg6, 0, 0u);
    goto done2;
done5:;
    store<U8>(arg6, 0, 1u);
    goto done2;
done4:;
    store<U8>(arg6, 0, 1u);
    store<U32>(arg5, 0, 4u);
    goto done2;
branch3:;
    arg1 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 0);
    value7 = values631(word0);
    arg1 = load<U32>(frame, 0);
    arg2 = load<U32>(arg1, 4) - 1u;
    store<U32>(arg1, 4, arg2);
    if (arg2 == 4294967295u) {
        word0 = arg1;
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg1 = load<U32>(arg4, 28);
    store<U32>(frame, 0, arg1);
    store<U32>(arg1, 4, (load<U32>(arg1, 4) + 1u));
    word0 = load<U32>(frame, 0);
    arg1 = values920(word0);
    arg2 = load<U32>(frame, 0);
    arg4 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg4);
    if (arg4 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    word0 = frame;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    word0 = frame | 12u;
    word1 = arg1;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 28);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    arg4 = frame + 24u;
    store<U8>(arg6, 0, U32(indirect1116(arg4, arg3, frame, arg4, value7, arg5, 1u) == frame));
    arg2 = load<U32>(frame, 24);
    do {
        arg4 = owners536((arg4 - 12u));
        word0 = arg4;
    } while (word0 != frame);
done2:;
    clientmem::popframe(frame, 32);
    return arg2;
}

// 原函式 2954
U32 indirect2954(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 value6 = 0, value7 = 0, word0, word1, word2;
    U32 word4, word6, word7;
    arg1 = clientmem::pushframe(272);
    store<U32>(arg1, 256, arg3);
    store<U32>(arg1, 264, arg2);
    value6 = zerothreewords((arg1 + 208u));
    value7 = arg1 + 16u;
    arg2 = load<U32>(arg4, 28);
    store<U32>(value7, 0, arg2);
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    word0 = load<U32>(arg1, 16);
    arg2 = values618(word0);
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 32);
    word0 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(arg2, 4601936u, 4601962u, (arg1 + 224u));
    arg2 = load<U32>(arg1, 16);
    arg3 = load<U32>(arg2, 4) - 1u;
    store<U32>(arg2, 4, arg3);
    if (arg3 == 4294967295u) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = zerothreewords((arg1 + 192u));
    word0 = arg3;
    word1 = textview{arg3}.capacity();
    resizetext(word0, word1);
    arg2 = textview{arg3}.data();
    store<U32>(arg1, 188, arg2);
    store<U32>(arg1, 12, value7);
    store<U32>(arg1, 8, 0u);
repeat4:;
    if (!(values602((arg1 + 264u), (arg1 + 256u)))) goto done5;
    word0 = load<U32>(arg1, 188);
    arg4 = textview{arg3}.size();
    word2 = arg4;
    if (word0 == (arg2 + word2)) {
        resizetext(arg3, (arg4 << 1));
        word0 = arg3;
        word1 = textview{arg3}.capacity();
        resizetext(word0, word1);
        arg2 = textview{arg3}.data();
        store<U32>(arg1, 188, (arg2 + arg4));
    }
    arg4 = load<U32>(arg1, 264);
    value7 = load<U32>(arg4, 12);
    word0 = value7;
    if (word0 == load<U32>(arg4, 16)) {
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 36);
        word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg4);
        goto done8;
    }
    word0 = load<U8>(value7, 0);
done8:;
    word0 = S32((word0 << 24)) >> (24 & 31);
    word6 = load<U32>(value6, 4);
    word7 = load<U8>(value6, 11);
    word0 = recordwriters921(word0, 16u, arg2, (arg1 + 188u), (arg1 + 8u), 0u, word6, word7, (arg1 + 16u), (arg1 + 12u), (arg1 + 224u));
    if (word0) goto done5;
    word0 = recordreaders571((arg1 + 264u));
    goto repeat4;
done5:;
    resizetext(arg3, (load<U32>(arg1, 188) - arg2));
    arg2 = textview{arg3}.data();
    arg4 = owners505();
    store<U32>(arg1, 0, arg6);
    if (recordwriters1706(arg2, arg4, arg1) != 1u) {
        store<U32>(arg5, 0, 4u);
    }
    if (values553((arg1 + 264u), (arg1 + 256u))) {
        store<U32>(arg5, 0, (load<U32>(arg5, 0) | 2u));
    }
    arg2 = load<U32>(arg1, 264);
    word0 = releasetextbuffer(arg3);
    word0 = releasetextbuffer(value6);
    clientmem::popframe(arg1, 272);
    return arg2;
}

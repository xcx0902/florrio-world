#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2026
U32 browserhooks2026() {
    U32 value0 = 0, frame = 0, value2 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (load<U8>(5775561u, 0)) {
        value0 = U32(load<U8>(5775560u, 0));
        goto done2;
    }
    store<U32>(frame, 0, 0u);
    value0 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value0 = value0 != 0u;
    store<U8>(5775560u, 0, value0);
done2:;
    word0 = 0u;
    if (value0) goto done4;
    word0 = 0u;
    word2 = !load<U8>(5775536u, 0);
    value2 = word2 & U32(S32(load<U32>(6568132u, 0)) <= 0);
    word2 = value2;
    value0 = load<U8>(5775537u, 0);
    if (!(value0 ? 1u : word2)) goto done4;
    word0 = value2 | U32(value0 != 0u);
done4:;
    value0 = word0;
    clientmem::popframe(frame, 16);
    return value0;
}

// 原函式 2027
void browserhooks2027(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 maximum;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    F32 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    F32 real0, real1;
    F32 maximum2;
    U64 value43 = 0;
    frame = clientmem::pushframe(480);
    value4 = arg2 + 7856u;
    if (load<U8>(arg2, 8240)) goto done2;
    store<U64>(frame, 40, (load<U64>((arg3 + 8u), 0u)));
    store<U64>(frame, 32, load<U64>(arg3, 0));
    store<U64>(frame, 240, load<U64>(arg3, 8));
    store<U64>(frame, 232, load<U64>(arg3, 0));
    if (load<U8>(5775561u, 0)) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 16, 0u);
    arg3 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done3:;
    if ((arg3 & 255u)) goto done6;
    if (S32(load<U32>(6568132u, 0)) <= 0) {
        if (!load<U8>(5775536u, 0)) goto done6;
    }
    buffers950((frame + 248u), (arg2 + 904u), (arg2 + 8u), (frame + 32u));
    value28 = load<F32>(frame, 260) + 0.0f;
    value14 = load<F32>(frame, 252);
    value15 = load<F32>(frame, 256);
    value16 = load<F32>(frame, 264);
    value17 = load<F32>(frame, 248);
    real0 = load<F32>(frame, 268);
    goto done5;
done6:;
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    real0 = 0.0f;
done5:;
    value6 = real0;
    store<U64>(frame, 224, load<U64>(frame, 264));
    store<U64>(frame, 216, load<U64>(frame, 256));
    real1 = load<F32>(frame, 44) - value6;
    value9 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 44, value9);
    store<U64>(frame, 200, load<U64>(frame, 40));
    real1 = load<F32>(frame, 36) - value14;
    value10 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 36, value10);
    store<U64>(frame, 208, load<U64>(frame, 248));
    store<U64>(frame, 192, load<U64>(frame, 32));
    if (!(!browserhooks2026())) {
        buffers950((frame + 248u), (arg2 + 1920u), (arg2 + 1024u), (frame + 32u));
        value29 = load<F32>(frame, 260);
        value18 = load<F32>(frame, 252);
        value19 = load<F32>(frame, 256);
        value20 = load<F32>(frame, 264);
        value21 = load<F32>(frame, 248);
        real0 = load<F32>(frame, 268);
        goto done8;
    }
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    real0 = 0.0f;
done8:;
    value30 = real0;
    store<U64>(frame, 184, load<U64>(frame, 264));
    store<U64>(frame, 176, load<U64>(frame, 256));
    value9 = __builtin_wasm_max_f32((value9 - value30), 0.0f);
    store<F32>(frame, 44, value9);
    store<U64>(frame, 160, load<U64>(frame, 40));
    value10 = __builtin_wasm_max_f32((value10 - value18), 0.0f);
    store<F32>(frame, 36, value10);
    store<U64>(frame, 168, load<U64>(frame, 248));
    store<U64>(frame, 152, load<U64>(frame, 32));
    if (load<U8>(5775561u, 0)) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done10;
    }
    store<U32>(frame, 0, 0u);
    arg3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done10:;
    if (!(arg3 & 255u)) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done13;
        if (load<U8>(5775537u, 0)) goto done13;
    }
    buffers950((frame + 248u), (arg2 + 4912u), (arg2 + 4016u), (frame + 32u));
    goto done12;
done13:;
    arg3 = arg2 + 3824u;
    if (load<U8>(arg2, 4008)) goto done15;
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    store<U64>(frame, 136, load<U64>(frame, 40));
    store<U64>(frame, 128, load<U64>(frame, 32));
    store<U32>(frame, 112, 4294967295u);
    value5 = frame + 248u;
    store<U32>(frame, 468, value5);
    store<U32>(frame, 464, (frame + 128u));
    store<U32>(frame, 460, value5);
    store<U32>(frame, 456, (frame + 112u));
    store<U32>(frame, 432, (frame + 456u));
    buffers2024((frame + 432u), (arg2 + 2040u), (arg2 + 2928u));
    word0 = copymemory(arg3, value5, 184u);
    if (load<U8>(arg2, 4008)) goto done15;
    store<U8>(arg2, 4008, 1u);
done15:;
    store<U64>(frame, 264, load<U64>(arg3, 16));
    store<U64>(frame, 256, load<U64>(arg3, 8));
    store<U64>(frame, 248, load<U64>(arg3, 0));
done12:;
    store<U64>(frame, 144, load<U64>(frame, 264));
    store<U64>(frame, 136, load<U64>(frame, 256));
    value39 = load<F32>(frame, 268);
    value7 = __builtin_wasm_max_f32((value9 - value39), 0.0f);
    store<F32>(frame, 44, value7);
    store<U64>(frame, 120, load<U64>(frame, 40));
    value40 = load<F32>(frame, 252);
    value11 = __builtin_wasm_max_f32((value10 - value40), 0.0f);
    store<F32>(frame, 36, value11);
    store<U64>(frame, 128, load<U64>(frame, 248));
    store<U64>(frame, 112, load<U64>(frame, 32));
    value31 = load<F32>(frame, 264);
    value32 = load<F32>(frame, 256);
    value33 = load<F32>(frame, 248);
    value41 = load<F32>(frame, 260);
    if (load<U8>(arg2, 5896)) goto done16;
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    store<U64>(frame, 464, load<U64>(frame, 40));
    store<U64>(frame, 456, load<U64>(frame, 32));
    store<U32>(frame, 80, 4294967295u);
    arg3 = frame + 248u;
    store<U32>(frame, 444, arg3);
    store<U32>(frame, 440, (frame + 456u));
    store<U32>(frame, 436, arg3);
    store<U32>(frame, 432, (frame + 80u));
    store<U32>(frame, 96, (frame + 432u));
    recordwriters542((frame + 96u), (arg2 + 5692u));
    word0 = copymemory((arg2 + 5752u), arg3, 144u);
    if (load<U8>(arg2, 5896)) goto done16;
    store<U8>(arg2, 5896, 1u);
done16:;
    value9 = load<F32>(arg2, 5768);
    value34 = load<F32>(arg2, 5764);
    value10 = load<F32>(arg2, 5760);
    value22 = load<F32>(arg2, 5752);
    value23 = load<F32>(arg2, 5756);
    value35 = load<F32>(arg2, 5772);
    value7 = __builtin_wasm_max_f32((value7 - value35), 0.0f);
    store<F32>(frame, 44, value7);
    store<U64>(frame, 104, load<U64>(frame, 40));
    value8 = __builtin_wasm_max_f32((value7 + -10.0f), 0.0f);
    store<F32>(frame, 44, value8);
    store<U64>(frame, 88, load<U64>(frame, 40));
    value7 = __builtin_wasm_max_f32((value11 - value23), 0.0f);
    store<F32>(frame, 36, value7);
    value43 = load<U64>(frame, 32);
    value12 = __builtin_wasm_max_f32((value7 + -10.0f), 0.0f);
    store<F32>(frame, 36, value12);
    store<U64>(frame, 96, value43);
    store<U64>(frame, 80, load<U64>(frame, 32));
    if (load<U8>(arg2, 6784)) goto done17;
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    store<U64>(frame, 464, load<U64>(frame, 40));
    store<U64>(frame, 456, load<U64>(frame, 32));
    store<U32>(frame, 48, 4294967295u);
    arg3 = frame + 248u;
    store<U32>(frame, 444, arg3);
    store<U32>(frame, 440, (frame + 456u));
    store<U32>(frame, 436, arg3);
    store<U32>(frame, 432, (frame + 48u));
    store<U32>(frame, 64, (frame + 432u));
    recordwriters542((frame + 64u), (arg2 + 6580u));
    word0 = copymemory((arg2 + 6640u), arg3, 144u);
    if (load<U8>(arg2, 6784)) goto done17;
    store<U8>(arg2, 6784, 1u);
done17:;
    value7 = load<F32>(arg2, 6656);
    value36 = load<F32>(arg2, 6652);
    value11 = load<F32>(arg2, 6648);
    value24 = load<F32>(arg2, 6640);
    value25 = load<F32>(arg2, 6644);
    value37 = load<F32>(arg2, 6660);
    value8 = __builtin_wasm_max_f32((value8 - value37), 0.0f);
    store<F32>(frame, 44, value8);
    store<U64>(frame, 72, load<U64>(frame, 40));
    maximum = __builtin_wasm_max_f32((value8 + -10.0f), 0.0f);
    store<F32>(frame, 44, maximum);
    store<U64>(frame, 56, load<U64>(frame, 40));
    value8 = __builtin_wasm_max_f32((value12 - value25), 0.0f);
    store<F32>(frame, 36, value8);
    value43 = load<U64>(frame, 32);
    maximum2 = __builtin_wasm_max_f32((value8 + -10.0f), 0.0f);
    store<F32>(frame, 36, maximum2);
    store<U64>(frame, 64, value43);
    store<U64>(frame, 48, load<U64>(frame, 32));
    if (load<U8>(arg2, 7832)) goto done18;
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    store<U64>(frame, 464, load<U64>(frame, 40));
    store<U64>(frame, 456, load<U64>(frame, 32));
    store<U32>(frame, 452, 4294967295u);
    arg3 = frame + 248u;
    store<U32>(frame, 444, arg3);
    store<U32>(frame, 440, (frame + 456u));
    store<U32>(frame, 436, arg3);
    store<U32>(frame, 432, (frame + 452u));
    store<U32>(frame, 472, (frame + 432u));
    buffers2025((frame + 472u), (arg2 + 7468u));
    word0 = copymemory((arg2 + 7688u), arg3, 144u);
    if (load<U8>(arg2, 7832)) goto done18;
    store<U8>(arg2, 7832, 1u);
done18:;
    value8 = load<F32>(arg2, 7688);
    value12 = load<F32>(arg2, 7696);
    value38 = load<F32>(arg2, 7700);
    value26 = load<F32>(arg2, 7704);
    value27 = load<F32>(arg2, 7692);
    real1 = maximum;
    value13 = load<F32>(arg2, 7708);
    store<F32>(frame, 44, (__builtin_wasm_max_f32((real1 - value13), 0.0f)));
    store<F32>(frame, 36, (__builtin_wasm_max_f32((maximum2 - value27), 0.0f)));
    store<U64>((arg2 + 7888u), 0u, load<U64>(frame, 240));
    store<U64>(arg2, 7880, load<U64>(frame, 232));
    store<U64>((arg2 + 7912u), 0u, load<U64>(frame, 224));
    store<U64>((arg2 + 7904u), 0u, load<U64>(frame, 216));
    store<U64>(arg2, 7896, load<U64>(frame, 208));
    store<U64>((arg2 + 7928u), 0u, load<U64>(frame, 200));
    store<U64>(arg2, 7920, load<U64>(frame, 192));
    store<U64>((arg2 + 7952u), 0u, load<U64>(frame, 184));
    store<U64>((arg2 + 7944u), 0u, load<U64>(frame, 176));
    store<U64>(arg2, 7936, load<U64>(frame, 168));
    store<U64>(arg2, 7960, load<U64>(frame, 152));
    store<U64>((arg2 + 7968u), 0u, load<U64>(frame, 160));
    store<U64>(arg2, 7976, load<U64>(frame, 128));
    store<U64>((arg2 + 7984u), 0u, load<U64>(frame, 136));
    store<U64>((arg2 + 7992u), 0u, load<U64>(frame, 144));
    store<U64>(arg2, 8000, load<U64>(frame, 112));
    store<U64>((arg2 + 8008u), 0u, load<U64>(frame, 120));
    store<U64>(arg2, 8040, load<U64>(frame, 96));
    store<U64>((arg2 + 8048u), 0u, load<U64>(frame, 104));
    store<U64>(arg2, 8080, load<U64>(frame, 80));
    store<U64>((arg2 + 8088u), 0u, load<U64>(frame, 88));
    store<U64>((arg2 + 8128u), 0u, load<U64>(frame, 72));
    store<U64>(arg2, 8120, load<U64>(frame, 64));
    store<U64>((arg2 + 8168u), 0u, load<U64>(frame, 56));
    store<U64>(arg2, 8160, load<U64>(frame, 48));
    store<U64>(arg2, 8200, load<U64>(frame, 32));
    store<U64>((arg2 + 8208u), 0u, load<U64>(frame, 40));
    store<U64>(arg2, 8232, 4692750811720056832ull);
    store<U64>(arg2, 8224, 4692750811720056832ull);
    store<U64>(arg2, 8216, 4692750811720056832ull);
    store<F32>(arg2, 8196, value13);
    store<F32>(arg2, 8192, value26);
    store<F32>(arg2, 8188, value38);
    store<F32>(arg2, 8184, value12);
    store<F32>(arg2, 8180, value27);
    store<F32>(arg2, 8176, value8);
    store<U64>(arg2, 8152, 4692750811720056832ull);
    store<U64>(arg2, 8144, 4692750811720056832ull);
    store<U64>(arg2, 8136, 4692750811720056832ull);
    store<F32>(arg2, 8116, value37);
    store<F32>(arg2, 8112, value7);
    store<F32>(arg2, 8108, value36);
    store<F32>(arg2, 8104, value11);
    store<F32>(arg2, 8100, value25);
    store<F32>(arg2, 8096, value24);
    store<U64>(arg2, 8072, 4692750811720056832ull);
    store<U64>(arg2, 8064, 4692750811720056832ull);
    store<U64>(arg2, 8056, 4692750811720056832ull);
    store<F32>(arg2, 8036, value35);
    store<F32>(arg2, 8032, value9);
    store<F32>(arg2, 8028, value34);
    store<F32>(arg2, 8024, value10);
    store<F32>(arg2, 8020, value23);
    store<F32>(arg2, 8016, value22);
    store<F32>(arg2, 7876, ((value13 + (((((((value6 + 0.0f) + value30) + value39) + value35) + 10.0f) + value37) + 10.0f)) + 10.0f));
    value6 = U32(value16 > 0.0f) ? value16 : 0.0f;
    value6 = U32(value6 < value20) ? value20 : value6;
    value6 = U32(value6 < value31) ? value31 : value6;
    value6 = __builtin_wasm_max_f32((U32(value6 < value9) ? value9 : value6), 0.0f);
    value6 = __builtin_wasm_max_f32((U32(value6 < value7) ? value7 : value6), 0.0f);
    store<F32>(arg2, 7872, (__builtin_wasm_max_f32((U32(value6 < value26) ? value26 : value6), 0.0f)));
    store<F32>(arg2, 7868, ((value38 + ((((((value28 + value29) + value41) + value34) + 10.0f) + value36) + 10.0f)) + 10.0f));
    value6 = U32(value15 > 0.0f) ? value15 : 0.0f;
    value6 = U32(value6 < value19) ? value19 : value6;
    value6 = U32(value6 < value32) ? value32 : value6;
    value6 = __builtin_wasm_max_f32((U32(value6 < value10) ? value10 : value6), 0.0f);
    value6 = __builtin_wasm_max_f32((U32(value6 < value11) ? value11 : value6), 0.0f);
    store<F32>(arg2, 7864, (__builtin_wasm_max_f32((U32(value6 < value12) ? value12 : value6), 0.0f)));
    store<F32>(arg2, 7860, ((value27 + (((((((value14 + 0.0f) + value18) + value40) + value23) + 10.0f) + value25) + 10.0f)) + 10.0f));
    value6 = U32(value17 > 0.0f) ? value17 : 0.0f;
    value6 = U32(value6 < value21) ? value21 : value6;
    value6 = U32(value6 < value33) ? value33 : value6;
    value6 = __builtin_wasm_max_f32((U32(value6 < value22) ? value22 : value6), 0.0f);
    value6 = __builtin_wasm_max_f32((U32(value6 < value24) ? value24 : value6), 0.0f);
    store<F32>(arg2, 7856, (__builtin_wasm_max_f32((U32(value6 < value8) ? value8 : value6), 0.0f)));
    if (load<U8>(arg2, 8240)) goto done2;
    store<U8>(arg2, 8240, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(arg1, 16, load<U64>(value4, 16));
    store<U64>(arg1, 8, load<U64>(value4, 8));
    clientmem::popframe(frame, 480);
}

// 原函式 2043
void browserhooks2043(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F32 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    F32 value45 = 0, value46 = 0, value47 = 0, value48 = 0, value49 = 0, value50 = 0;
    F32 value51 = 0, value52 = 0, value53 = 0, value54 = 0, value55 = 0, value56 = 0;
    F32 value57 = 0, value58 = 0, value59 = 0, value60 = 0, value62 = 0;
    F32 maximum;
    F32 value63 = 0, value64 = 0, value65 = 0, value66 = 0, real0;
    F32 maximum2;
    F32 real1, real2;
    U32 frame = 0, value69 = 0, value70 = 0, value71 = 0, word0, word2;
    frame = clientmem::pushframe(32);
    value69 = arg2 + 4000u;
    if (load<U8>(arg2, 4584)) goto done2;
    value6 = load<F32>((arg3 + 8u), 0u);
    value7 = load<F32>(arg3, 12);
    value8 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 0);
    store<U64>(frame, 16, load<U64>(arg3, 8));
    store<U64>(frame, 8, load<U64>(arg3, 0));
    value3 = load<F32>(arg2, 732);
    real0 = value3;
    if (!U32(F64(real0) < 0.0001)) {
        value14 = load<F32>(arg2, 724) + 10.0f;
        value4 = load<F32>(arg2, 720) + 10.0f;
        if (load<U8>(5402656u, 0)) {
            arg3 = U32(load<U8>(5402655u, 0));
            goto done4;
        }
        arg3 = browserint(4616670u, 4601969u, 0u);
        store<U8>(5402656u, 0, 1u);
        arg3 = arg3 != 0u;
        store<U8>(5402655u, 0, arg3);
    done4:;
        value23 = value3 * value14;
        arg3 = arg3 & 255u;
        value25 = arg3 ? value14 : 0.0f;
        value24 = arg3 ? value4 : 0.0f;
        value20 = value3 * value4;
    }
    value34 = __builtin_wasm_max_f32((value7 - value25), 0.0f);
    value21 = (load<F32>((arg2 + 1468u), 0u)) + 10.0f;
    value35 = __builtin_wasm_max_f32((value34 - value21), 0.0f);
    value22 = (load<F32>((arg2 + 2188u), 0u)) + 10.0f;
    value36 = __builtin_wasm_max_f32((value35 - value22), 0.0f);
    value30 = __builtin_wasm_max_f32((value36 + -20.0f), 0.0f);
    value37 = __builtin_wasm_max_f32((value8 - value23), 0.0f);
    value38 = __builtin_wasm_max_f32((value37 - value21), 0.0f);
    value39 = __builtin_wasm_max_f32((value38 - value22), 0.0f);
    value31 = __builtin_wasm_max_f32((value39 + -20.0f), 0.0f);
    value40 = load<F32>((arg2 + 2184u), 0u);
    value41 = load<F32>((arg2 + 1464u), 0u);
    value4 = 0.0f;
    value70 = load<U32>(arg2, 2200);
    if (value70) {
        value71 = arg2 + 2196u;
        arg3 = 0u;
        do {
            browserhooks562((frame + 24u), value71, arg3);
            value3 = load<F32>(frame, 24);
            value9 = U32(value3 > value9) ? value3 : value9;
            value4 = value4 + load<F32>(frame, 28);
            ++arg3;
            word0 = arg3;
        } while (word0 != value70);
    }
    value42 = __builtin_wasm_max_f32((value30 - value4), 0.0f);
    value12 = __builtin_wasm_max_f32((value42 + -20.0f), 0.0f);
    value43 = __builtin_wasm_max_f32((value31 - value4), 0.0f);
    value13 = __builtin_wasm_max_f32((value43 + -20.0f), 0.0f);
    if (load<U8>(arg2, 3048)) {
        value26 = load<F32>(arg2, 2964);
        value27 = load<F32>(arg2, 2960);
        value29 = load<F32>(arg2, 2956);
        value3 = load<F32>(arg2, 2952);
        value28 = load<F32>(arg2, 2948);
        real0 = load<F32>(arg2, 2944);
        goto done8;
    }
    if (load<U8>(4655600u, 0)) {
        value3 = load<F32>(4655596u, 0);
        word0 = 1u;
        goto done10;
    }
    value3 = localization702();
    store<U8>(4655600u, 0, 1u);
    store<F32>(4655596u, 0, value3);
    word0 = !load<U8>(arg2, 3048);
done10:;
    arg3 = word0;
    store<U64>(arg2, 3040, 4692750811720056832ull);
    store<U64>(arg2, 3032, 4692750811720056832ull);
    store<U64>(arg2, 3024, 4692750811720056832ull);
    store<F32>(arg2, 3016, value6);
    store<F32>(arg2, 3008, value5);
    store<U32>(arg2, 3004, 1106247680u);
    store<U32>(arg2, 2996, 1106247680u);
    store<U32>(arg2, 2988, 1106247680u);
    store<F32>(arg2, 2980, value12);
    store<F32>(arg2, 2976, value6);
    store<F32>(arg2, 2972, value13);
    store<F32>(arg2, 2968, value5);
    store<U32>(arg2, 2964, 1109393408u);
    store<U32>(arg2, 2956, 1109393408u);
    store<U32>(arg2, 2948, 1109393408u);
    store<F32>(arg2, 3020, (__builtin_wasm_max_f32((value12 + -30.0f), 0.0f)));
    store<F32>(arg2, 3012, (__builtin_wasm_max_f32((value13 + -30.0f), 0.0f)));
    value70 = value3 < 0.0f;
    value14 = value70 ? value6 : value3;
    store<F32>(arg2, 3000, value14);
    value3 = value70 ? value5 : value3;
    store<F32>(arg2, 2992, value3);
    store<F32>(arg2, 2984, value3);
    value27 = U32(value14 > 0.0f) ? value14 : 0.0f;
    store<F32>(arg2, 2960, value27);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(arg2, 2952, value3);
    store<F32>(arg2, 2944, value3);
    value26 = 40.0f;
    if (arg3) {
        store<U8>(arg2, 3048, 1u);
    }
    value29 = 40.0f;
    value28 = 40.0f;
    real0 = value3;
done8:;
    value14 = real0;
    arg3 = arg2 + 3060u;
    localization2042(arg3);
    value44 = paths389(arg3);
    value45 = load<F32>(arg2, 3100);
    value10 = load<F32>(arg2, 3104);
    arg3 = arg2 + 3108u;
    localization2041(arg3);
    value46 = paths389(arg3);
    value47 = load<F32>(arg2, 3148);
    value11 = load<F32>(arg2, 3152);
    arg3 = arg2 + 3156u;
    localization2040(arg3);
    value48 = paths389(arg3);
    value49 = load<F32>(arg2, 3196);
    value8 = load<F32>(arg2, 3200);
    arg3 = arg2 + 3212u;
    localization1453(arg3);
    value50 = paths389(arg3);
    value51 = load<F32>(arg2, 3252);
    value7 = load<F32>(arg2, 3256);
    arg3 = arg2 + 3896u;
    localization2039(arg3);
    value52 = paths389(arg3);
    value53 = load<F32>(arg2, 3936);
    value32 = load<F32>(arg2, 3940);
    arg3 = arg2 + 3944u;
    localization2038(arg3);
    value54 = paths389(arg3);
    store<U64>(arg2, 4024, load<U64>(frame, 8));
    store<U64>((arg2 + 4032u), 0u, load<U64>(frame, 16));
    value55 = load<F32>(arg2, 3984);
    value33 = load<F32>(arg2, 3988);
    value56 = __builtin_wasm_max_f32((value12 - value26), 0.0f);
    value57 = __builtin_wasm_max_f32((value56 + -10.0f), 0.0f);
    value15 = F32((F64(value10) * 1.4));
    value58 = __builtin_wasm_max_f32((value57 - value15), 0.0f);
    value16 = F32((F64(value11) * 1.4));
    value59 = __builtin_wasm_max_f32((value58 - value16), 0.0f);
    value17 = F32((F64(value8) * 1.4));
    value60 = __builtin_wasm_max_f32((value59 - value17), 0.0f);
    value18 = F32((F64(value7) * 1.4));
    maximum = __builtin_wasm_max_f32((value60 - value18), 0.0f);
    value19 = F32((F64(value32) * 1.4));
    store<F32>(arg2, 4556, (__builtin_wasm_max_f32((maximum - value19), 0.0f)));
    store<F32>(arg2, 4552, value6);
    value62 = __builtin_wasm_max_f32((value13 - value28), 0.0f);
    value63 = __builtin_wasm_max_f32((value62 + -10.0f), 0.0f);
    value64 = __builtin_wasm_max_f32((value63 - value15), 0.0f);
    value65 = __builtin_wasm_max_f32((value64 - value16), 0.0f);
    value66 = __builtin_wasm_max_f32((value65 - value17), 0.0f);
    maximum2 = __builtin_wasm_max_f32((value66 - value18), 0.0f);
    store<F32>(arg2, 4548, (__builtin_wasm_max_f32((maximum2 - value19), 0.0f)));
    store<F32>(arg2, 4544, value5);
    store<F32>(arg2, 4540, value19);
    store<F32>(arg2, 4532, value19);
    store<F32>(arg2, 4524, value19);
    store<F32>(arg2, 4516, maximum);
    store<F32>(arg2, 4512, value6);
    store<F32>(arg2, 4508, maximum2);
    store<F32>(arg2, 4504, value5);
    store<F32>(arg2, 4500, value18);
    word0 = arg2;
    real1 = value50;
    value7 = value7 * value51;
    value7 = value7 + value7;
    real2 = value7;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done13;
    }
    word2 = 2147483648u;
done13:;
    value7 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4496, value7);
    store<F32>(arg2, 4492, value18);
    store<F32>(arg2, 4488, value7);
    store<F32>(arg2, 4484, value18);
    store<F32>(arg2, 4480, value7);
    store<F32>(arg2, 4476, value60);
    store<F32>(arg2, 4472, value6);
    store<F32>(arg2, 4468, value66);
    store<F32>(arg2, 4464, value5);
    store<F32>(arg2, 4460, value17);
    word0 = arg2;
    real1 = value48;
    value8 = value8 * value49;
    value8 = value8 + value8;
    real2 = value8;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value8);
        goto done15;
    }
    word2 = 2147483648u;
done15:;
    value8 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4456, value8);
    store<F32>(arg2, 4452, value17);
    store<F32>(arg2, 4448, value8);
    store<F32>(arg2, 4444, value17);
    store<F32>(arg2, 4440, value8);
    store<F32>(arg2, 4436, value59);
    store<F32>(arg2, 4432, value6);
    store<F32>(arg2, 4428, value65);
    store<F32>(arg2, 4424, value5);
    store<F32>(arg2, 4420, value16);
    word0 = arg2;
    real1 = value46;
    value11 = value11 * value47;
    value11 = value11 + value11;
    real2 = value11;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value11);
        goto done17;
    }
    word2 = 2147483648u;
done17:;
    value11 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4416, value11);
    store<F32>(arg2, 4412, value16);
    store<F32>(arg2, 4408, value11);
    store<F32>(arg2, 4404, value16);
    store<F32>(arg2, 4400, value11);
    store<F32>(arg2, 4396, value58);
    store<F32>(arg2, 4392, value6);
    store<F32>(arg2, 4388, value64);
    store<F32>(arg2, 4384, value5);
    store<F32>(arg2, 4380, value15);
    word0 = arg2;
    real1 = value44;
    value10 = value10 * value45;
    value10 = value10 + value10;
    real2 = value10;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done19;
    }
    word2 = 2147483648u;
done19:;
    value10 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4376, value10);
    store<F32>(arg2, 4372, value15);
    store<F32>(arg2, 4368, value10);
    store<F32>(arg2, 4364, value15);
    store<F32>(arg2, 4360, value10);
    store<F32>(arg2, 4356, value57);
    store<F32>(arg2, 4352, value6);
    store<F32>(arg2, 4348, value63);
    store<F32>(arg2, 4344, value5);
    store<U64>(arg2, 4336, 4692750811720056832ull);
    store<U64>(arg2, 4328, 4692750811720056832ull);
    store<U64>(arg2, 4320, 4692750811720056832ull);
    store<F32>(arg2, 4316, value56);
    store<F32>(arg2, 4312, value6);
    store<F32>(arg2, 4308, value62);
    store<F32>(arg2, 4304, value5);
    store<F32>(arg2, 4300, value26);
    store<F32>(arg2, 4296, value27);
    store<F32>(arg2, 4292, value29);
    store<F32>(arg2, 4288, value3);
    store<F32>(arg2, 4284, value28);
    store<F32>(arg2, 4280, value14);
    store<F32>(arg2, 4276, value12);
    store<F32>(arg2, 4272, value6);
    store<F32>(arg2, 4268, value13);
    store<F32>(arg2, 4264, value5);
    store<U64>(arg2, 4256, 4728779608739020800ull);
    store<U64>(arg2, 4248, 4728779608739020800ull);
    store<U64>(arg2, 4240, 4728779608739020800ull);
    store<F32>(arg2, 4236, value42);
    store<F32>(arg2, 4232, value6);
    store<F32>(arg2, 4228, value43);
    store<F32>(arg2, 4224, value5);
    store<F32>(arg2, 4220, value4);
    store<F32>(arg2, 4216, value9);
    store<F32>(arg2, 4212, value4);
    store<F32>(arg2, 4208, value9);
    store<F32>(arg2, 4204, value4);
    store<F32>(arg2, 4200, value9);
    store<F32>(arg2, 4196, value30);
    store<F32>(arg2, 4192, value6);
    store<F32>(arg2, 4188, value31);
    store<F32>(arg2, 4184, value5);
    store<U64>(arg2, 4176, 4728779608739020800ull);
    store<U64>(arg2, 4168, 4728779608739020800ull);
    store<U64>(arg2, 4160, 4728779608739020800ull);
    store<F32>(arg2, 4156, value36);
    store<F32>(arg2, 4152, value6);
    store<F32>(arg2, 4148, value39);
    store<F32>(arg2, 4144, value5);
    store<F32>(arg2, 4140, value22);
    value12 = value40 + 10.0f;
    store<F32>(arg2, 4136, value12);
    store<F32>(arg2, 4132, value22);
    store<F32>(arg2, 4128, value12);
    store<F32>(arg2, 4124, value22);
    store<F32>(arg2, 4120, value12);
    store<F32>(arg2, 4116, value35);
    store<F32>(arg2, 4112, value6);
    store<F32>(arg2, 4108, value38);
    store<F32>(arg2, 4104, value5);
    store<F32>(arg2, 4100, value21);
    value13 = value41 + 10.0f;
    store<F32>(arg2, 4096, value13);
    store<F32>(arg2, 4092, value21);
    store<F32>(arg2, 4088, value13);
    store<F32>(arg2, 4084, value21);
    store<F32>(arg2, 4080, value13);
    store<F32>(arg2, 4076, value34);
    store<F32>(arg2, 4072, value6);
    store<F32>(arg2, 4068, value37);
    store<F32>(arg2, 4064, value5);
    store<F32>(arg2, 4060, value25);
    store<F32>(arg2, 4056, value24);
    store<F32>(arg2, 4052, value23);
    store<F32>(arg2, 4048, value20);
    store<F32>(arg2, 4044, value23);
    store<F32>(arg2, 4040, value20);
    value5 = F32((F64(value33) * 1.4));
    store<F32>(arg2, 4580, value5);
    store<F32>(arg2, 4572, value5);
    store<F32>(arg2, 4564, value5);
    word0 = arg2;
    real1 = value52;
    value6 = value32 * value53;
    value6 = value6 + value6;
    real2 = value6;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done21;
    }
    word2 = 2147483648u;
done21:;
    value6 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4536, value6);
    store<F32>(arg2, 4528, value6);
    store<F32>(arg2, 4520, value6);
    real1 = (((((((((((value25 + 0.0f) + value21) + value22) + 20.0f) + value4) + 20.0f) + value26) + 10.0f) + value15) + value16) + value17) + value18;
    store<F32>(arg2, 4020, ((real1 + value19) + value5));
    value4 = (((((value23 + 0.0f) + value21) + value22) + 20.0f) + value4) + 20.0f;
    store<F32>(arg2, 4012, ((((((((value4 + value29) + 10.0f) + value15) + value16) + value17) + value18) + value19) + value5));
    store<F32>(arg2, 4004, ((((((((value4 + value28) + 10.0f) + value15) + value16) + value17) + value18) + value19) + value5));
    word0 = arg2;
    real1 = value54;
    value5 = value33 * value55;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done23;
    }
    word2 = 2147483648u;
done23:;
    value5 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 4576, value5);
    store<F32>(arg2, 4568, value5);
    store<F32>(arg2, 4560, value5);
    value4 = U32(value24 > 0.0f) ? value24 : 0.0f;
    value4 = U32(value4 < value13) ? value13 : value4;
    value4 = __builtin_wasm_max_f32((U32(value4 < value12) ? value12 : value4), 0.0f);
    value4 = __builtin_wasm_max_f32((U32(value4 < value9) ? value9 : value4), 0.0f);
    value4 = __builtin_wasm_max_f32((U32(value4 < value27) ? value27 : value4), 0.0f);
    value4 = U32(value4 < value10) ? value10 : value4;
    value4 = U32(value4 < value11) ? value11 : value4;
    value4 = U32(value4 < value8) ? value8 : value4;
    value4 = U32(value4 < value7) ? value7 : value4;
    value4 = U32(value4 < value6) ? value6 : value4;
    store<F32>(arg2, 4016, (U32(value4 < value5) ? value5 : value4));
    value4 = U32(value20 > 0.0f) ? value20 : 0.0f;
    value4 = U32(value4 < value13) ? value13 : value4;
    value4 = __builtin_wasm_max_f32((U32(value4 < value12) ? value12 : value4), 0.0f);
    value9 = __builtin_wasm_max_f32((U32(value4 < value9) ? value9 : value4), 0.0f);
    value3 = __builtin_wasm_max_f32((U32(value3 > value9) ? value3 : value9), 0.0f);
    value3 = U32(value3 < value10) ? value10 : value3;
    value3 = U32(value3 < value11) ? value11 : value3;
    value3 = U32(value3 < value8) ? value8 : value3;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg2, 4008, (U32(value3 < value5) ? value5 : value3));
    value3 = __builtin_wasm_max_f32((U32(value9 < value14) ? value14 : value9), 0.0f);
    value3 = U32(value3 < value10) ? value10 : value3;
    value3 = U32(value3 < value11) ? value11 : value3;
    value3 = U32(value3 < value8) ? value8 : value3;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    store<F32>(arg2, 4000, (U32(value3 < value5) ? value5 : value3));
    if (load<U8>(arg2, 4584)) goto done2;
    store<U8>(arg2, 4584, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value69, 0));
    store<U64>(arg1, 16, load<U64>(value69, 16));
    store<U64>(arg1, 8, load<U64>(value69, 8));
    clientmem::popframe(frame, 32);
}

// 原函式 2053
void browserhooks2053(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0, word1, word2;
    F32 real5;
    frame = clientmem::pushframe(16);
    value2 = arg1 + 8u;
    word2 = load<U32>(arg2, 24);
    real5 = load<F32>(arg2, 0);
    paths2317(value2, 1u, word2, 0.0f, 0.0f, real5, load<F32>(arg2, 4));
    if (!load<U8>(arg1, 0)) goto done2;
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg1 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg2 = arg1 != 0u;
    store<U8>(5775560u, 0, arg2);
done3:;
    if ((arg2 & 255u)) goto done2;
    word0 = load<U8>(5775536u, 0);
    if (word0 | U32(S32(load<U32>(6568132u, 0)) > 0)) {
        if (!load<U8>(5775537u, 0)) goto done2;
    }
    arg1 = load<U32>(5438096u, 0);
    if (arg1) {
        word1 = load<U32>(arg1, 0);
        word1 = load<U32>(word1, 12);
        if (reinterpret_cast<U32(*)(U32)>(word1)(arg1)) goto done2;
        if (load<U32>(5438096u, 0) == value2) goto done2;
    }
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 24);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value2))) {
        arg1 = load<U32>(5438096u, 0);
        if (arg1) {
            word1 = load<U32>(arg1, 0);
            word1 = load<U32>(word1, 12);
            if (!(!reinterpret_cast<U32(*)(U32)>(word1)(arg1))) {
                browserhooks569(load<U32>(5438096u, 0));
            }
            store<U8>(load<U32>(5438096u, 0), 438u, 0u);
        }
        store<U32>(5438096u, 0, value2);
    }
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 36);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2074
void browserhooks2074(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, real1, real2;
    U32 frame = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (load<U8>(5733972u, 0)) goto done2;
    value10 = paths389(5733180u);
    value2 = load<F32>(arg2, 8);
    value3 = load<F32>(arg2, 0);
    value11 = load<F32>(5733220u, 0);
    value6 = load<F32>(5733224u, 0);
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775560u, 0, arg2);
done3:;
    if (!(arg2 & 255u)) {
        value4 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    value4 = 50.0f;
done5:;
    store<F32>(5733940u, 0, value2);
    store<F32>(5733924u, 0, value3);
    value5 = value4 + 0.0f;
    store<F32>(5733968u, 0, value5);
    store<F32>(5733960u, 0, value5);
    value7 = value4 + 8.0f;
    store<F32>(5733956u, 0, value7);
    store<F32>(5733952u, 0, value5);
    value8 = (__builtin_wasm_max_f32((value2 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(5733964u, 0, value8);
    value9 = (__builtin_wasm_max_f32((value3 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(5733948u, 0, value9);
    value4 = F32((F64(value6) * 1.4));
    store<F32>(5733944u, 0, value4);
    store<F32>(5733936u, 0, value4);
    store<F32>(5733928u, 0, value4);
    value2 = U32(value2 > 0.0f) ? value2 : 0.0f;
    store<F32>(5733916u, 0, (U32(value2 < value8) ? value8 : value2));
    value2 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(5733900u, 0, (U32(value2 < value9) ? value9 : value2));
    value2 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value2 = U32(value2 < value5) ? value5 : value2;
    store<F32>(5733920u, 0, value2);
    store<F32>(5733912u, 0, value2);
    store<F32>(5733904u, 0, value2);
    word0 = 5733932u;
    real1 = value10;
    value2 = value6 * value11;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value2 = real1 + (F32(S32((word2 << 1))));
    value3 = U32(value2 > value3) ? value2 : value3;
    store<F32>(word0, 0, value3);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(5733908u, 0, (U32(value3 < value7) ? value7 : value3));
    if (load<U8>(5733972u, 0)) goto done2;
    store<U8>(5733972u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5733916u, 0));
    store<U64>(arg1, 8, load<U64>(5733908u, 0));
    store<U64>(arg1, 0, load<U64>(5733900u, 0));
    clientmem::popframe(frame, 16);
}

// 原函式 2140
void browserhooks2140(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word2;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, real1, real2;
    frame = clientmem::pushframe(80);
    if (load<U8>(arg2, 72)) goto done2;
    store<U32>(frame, 24, 0u);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    value5 = load<U32>(arg3, 4);
    value9 = paths389(value5);
    value10 = load<F32>(arg4, 0);
    value11 = load<F32>(value5, 40);
    value13 = load<F32>(value5, 44);
    word0 = load<U32>(arg3, 4);
    value8 = load<F32>(word0, 44);
    value12 = load<F32>(arg4, 8);
    store<F32>(frame, 48, value12);
    value8 = F32((F64(value8) * 1.4));
    store<F32>(frame, 52, value8);
    store<F32>(frame, 44, value8);
    store<F32>(frame, 36, value8);
    word0 = frame;
    real1 = value9;
    value11 = value13 * value11;
    value11 = value11 + value11;
    real2 = value11;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value11);
        goto done3;
    }
    word2 = 2147483648u;
done3:;
    value9 = real1 + (F32(S32((word2 << 1))));
    value9 = U32(value9 > value10) ? value9 : value10;
    store<F32>(word0, 40, value9);
    store<F32>(frame, 32, value10);
    arg4 = U32(value9 > 0.0f);
    value5 = U32(value8 > 0.0f);
    value6 = U32(value12 > 0.0f);
    value7 = U32(value10 > 0.0f);
    if (load<U8>(5775561u, 0)) {
        arg3 = U32(load<U8>(5775560u, 0));
        goto done5;
    }
    store<U32>(frame, 0, 0u);
    arg3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg3 = arg3 != 0u;
    store<U8>(5775560u, 0, arg3);
done5:;
    value11 = arg4 ? value9 : 0.0f;
    value13 = value5 ? value8 : 0.0f;
    value14 = value6 ? value12 : 0.0f;
    value15 = value7 ? value10 : 0.0f;
    if (!arg3) {
        value9 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done7;
        if (load<U8>(5775537u, 0)) goto done7;
    }
    value9 = 50.0f;
done7:;
    value8 = value9 + 0.0f;
    store<F32>(frame, 76, value8);
    store<F32>(frame, 68, value8);
    value9 = value9 + 8.0f;
    store<F32>((frame + 64u), 0u, value9);
    store<F32>(frame, 60, value8);
    value12 = (__builtin_wasm_max_f32((value12 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(frame, 72, value12);
    value10 = (__builtin_wasm_max_f32((value10 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(frame, 56, value10);
    store<F32>(frame, 16, (U32(value9 > value11) ? value9 : value11));
    value8 = U32(value8 > value13) ? value8 : value13;
    store<F32>(frame, 28, value8);
    store<F32>(frame, 12, value8);
    store<F32>(frame, 20, value8);
    store<F32>(frame, 24, (U32(value12 > value14) ? value12 : value14));
    store<F32>(frame, 8, (U32(value10 > value15) ? value10 : value15));
    arg3 = copymemory(arg2, (frame + 8u), 72u);
    if (load<U8>(arg3, 72)) goto done2;
    store<U8>(arg3, 72, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    clientmem::popframe(frame, 80);
}

// 原函式 2142
void browserhooks2142(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0, word1, word2, word3;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(112);
    if (load<U8>(arg2, 72)) goto done2;
    if (load<U8>(5775561u, 0)) {
        value5 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    value5 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5775560u, 0, value5);
done3:;
    word0 = frame + 88u;
    if (!(value5 & 255u)) {
        word1 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word1 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done6;
        if (load<U8>(5775537u, 0)) goto done6;
    }
    word1 = load<U32>(arg3, 0) + 96u;
    goto done5;
done6:;
    word1 = load<U32>(arg3, 0) + 92u;
done5:;
    value5 = load<U32>(word1, 0);
    word1 = value5;
    word2 = arg4;
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U64>(frame, 56, load<U64>(frame, 104));
    store<U64>(frame, 48, load<U64>(frame, 96));
    store<U64>(frame, 40, load<U64>(frame, 88));
    value9 = load<F32>(frame, 96);
    value8 = load<F32>(frame, 104);
    value10 = load<F32>(frame, 100);
    value11 = load<F32>(frame, 92);
    value12 = load<F32>(frame, 108);
    value13 = load<F32>(frame, 88);
    value6 = load<F32>(arg3, 8);
    value7 = load<F32>(arg3, 12);
    store<F32>(frame, 84, value7);
    store<F32>(frame, 80, value6);
    store<F32>(frame, 76, value7);
    store<F32>(frame, 72, value6);
    store<F32>(frame, 68, value7);
    store<F32>((frame + 64u), 0u, value6);
    value8 = U32(value8 > 0.0f) ? value8 : 0.0f;
    store<F32>(frame, 32, (U32(value6 > value8) ? value6 : value8));
    value8 = U32(value13 > 0.0f) ? value13 : 0.0f;
    store<F32>(frame, 16, (U32(value6 > value8) ? value6 : value8));
    value9 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(frame, 24, (U32(value6 > value9) ? value6 : value9));
    value6 = U32(value12 > 0.0f) ? value12 : 0.0f;
    store<F32>(frame, 36, (U32(value6 < value7) ? value7 : value6));
    value6 = U32(value11 > 0.0f) ? value11 : 0.0f;
    store<F32>(frame, 20, (U32(value6 < value7) ? value7 : value6));
    value6 = U32(value10 > 0.0f) ? value10 : 0.0f;
    store<F32>(frame, 28, (U32(value6 < value7) ? value7 : value6));
    arg3 = copymemory(arg2, (frame + 16u), 72u);
    if (load<U8>(arg3, 72)) goto done2;
    store<U8>(arg3, 72, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    clientmem::popframe(frame, 112);
}

// 原函式 2185
void browserhooks2185(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, real1, real2;
    U32 frame = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (load<U8>(5666508u, 0)) goto done2;
    value10 = paths389(5665716u);
    value2 = load<F32>(arg2, 8);
    value3 = load<F32>(arg2, 0);
    value11 = load<F32>(5665756u, 0);
    value6 = load<F32>(5665760u, 0);
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    arg2 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775560u, 0, arg2);
done3:;
    if (!(arg2 & 255u)) {
        value4 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    value4 = 50.0f;
done5:;
    store<F32>(5666476u, 0, value2);
    store<F32>(5666460u, 0, value3);
    value5 = value4 + 0.0f;
    store<F32>(5666504u, 0, value5);
    store<F32>(5666496u, 0, value5);
    value7 = value4 + 8.0f;
    store<F32>(5666492u, 0, value7);
    store<F32>(5666488u, 0, value5);
    value8 = (__builtin_wasm_max_f32((value2 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(5666500u, 0, value8);
    value9 = (__builtin_wasm_max_f32((value3 + -8.0f), 0.0f)) + 8.0f;
    store<F32>(5666484u, 0, value9);
    value4 = F32((F64(value6) * 1.4));
    store<F32>(5666480u, 0, value4);
    store<F32>(5666472u, 0, value4);
    store<F32>(5666464u, 0, value4);
    value2 = U32(value2 > 0.0f) ? value2 : 0.0f;
    store<F32>(5666452u, 0, (U32(value2 < value8) ? value8 : value2));
    value2 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(5666436u, 0, (U32(value2 < value9) ? value9 : value2));
    value2 = U32(value4 > 0.0f) ? value4 : 0.0f;
    value2 = U32(value2 < value5) ? value5 : value2;
    store<F32>(5666456u, 0, value2);
    store<F32>(5666448u, 0, value2);
    store<F32>(5666440u, 0, value2);
    word0 = 5666468u;
    real1 = value10;
    value2 = value6 * value11;
    value2 = value2 + value2;
    real2 = value2;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value2 = real1 + (F32(S32((word2 << 1))));
    value3 = U32(value2 > value3) ? value2 : value3;
    store<F32>(word0, 0, value3);
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    store<F32>(5666444u, 0, (U32(value3 < value7) ? value7 : value3));
    if (load<U8>(5666508u, 0)) goto done2;
    store<U8>(5666508u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5666452u, 0));
    store<U64>(arg1, 8, load<U64>(5666444u, 0));
    store<U64>(arg1, 0, load<U64>(5666436u, 0));
    clientmem::popframe(frame, 16);
}

// 原函式 2186
void browserhooks2186(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, word0, word1, word3, word2;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, real2, real3;
    frame = clientmem::pushframe(576);
    value11 = F64(arg6);
    value9 = load<F64>(arg1, 0);
    value10 = F64(arg3);
    value8 = expmone((value10 * -0.021400496636323946));
    minimum = __builtin_wasm_min_f64((-value8), 1.0);
    value12 = U32(value8 > 0.0) ? 0.0 : minimum;
    value8 = ((value11 - value9) * value12) + value9;
    if (!U32(value12 > 0.0)) goto done2;
    if (value8 != value9) goto done2;
    value8 = nextfloat(value9, value11);
done2:;
    store<F64>(arg1, 0, value8);
    if (value8 < 1e-05) goto done3;
    arg6 = U32(owners680((frame + 80u), U32((arg6 ^ 1u) | U32(value8 < 0.9))));
    value7 = load<U32>(arg1, 8);
    word1 = load<U32>(value7, 24);
    buffers842((value7 + 40u), (word1 + (load<U32>(value7, 32) << 5)));
    store<U64>(frame, 72, load<U64>(arg2, 16));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    if (load<U8>(5775561u, 0)) {
        value7 = U32(load<U8>(5775560u, 0));
        goto done4;
    }
    store<U32>(frame, 0, 0u);
    value7 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value7 = value7 != 0u;
    store<U8>(5775560u, 0, value7);
done4:;
    if (!value7) {
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done7;
        if (load<U8>(5775537u, 0)) goto done7;
    }
    value8 = load<F64>(arg1, 0);
    store<U8>(arg2, 48, 1u);
    value14 = load<F32>(arg2, 20);
    value15 = value14 * 0.0f;
    value16 = load<F32>(arg2, 4);
    value17 = value16 * 0.0f;
    arg3 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value15 + (value17 + arg3)));
    value18 = load<F32>(arg2, 16);
    value19 = value18 * 0.0f;
    value20 = load<F32>(arg2, 0);
    value21 = value20 * 0.0f;
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value19 + (value21 + value13)));
    store<F32>(arg2, 0, (value19 + (value20 + (value13 * 0.0f))));
    store<F32>(arg2, 4, (value15 + (value16 + (arg3 * 0.0f))));
    real3 = arg3;
    minimum2 = __builtin_wasm_min_f64(value8, 1.0);
    value8 = U32(value8 < 0.0) ? 0.0 : minimum2;
    arg3 = F32((((F64((F32(S32((0u - arg5)))))) * (1.0 - value8)) + (value8 * 0.0)));
    store<F32>(arg2, 20, (value14 + (value17 + (real3 * arg3))));
    store<F32>(arg2, 16, (value18 + (value21 + (value13 * arg3))));
    word0 = load<U32>(arg1, 8);
    value7 = load<U32>(word0, 100);
    word0 = value7;
    word1 = load<U32>(value7, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    arg3 = F32(S32(arg5));
    store<F32>(frame, 568, arg3);
    value13 = F32(S32(arg4));
    store<F32>(frame, 564, value13);
    store<F32>(frame, 552, arg3);
    store<F32>(frame, 548, value13);
    store<U64>(frame, 556, 0ull);
    store<U64>(frame, 540, 0ull);
    store<U32>(frame, 536, arg2);
    store<F64>(frame, 528, value10);
    store<F32>(frame, 524, arg3);
    store<F32>(frame, 520, value13);
    store<F32>(frame, 516, arg3);
    store<F32>(frame, 512, value13);
    word0 = value7;
    word1 = frame + 512u;
    word2 = load<U32>(value7, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done6;
done7:;
    arg3 = F32(S32(arg4));
    store<F32>(frame, 48, arg3);
    store<F32>(frame, 40, arg3);
    arg3 = F32(S32((arg5 - 65u)));
    store<F32>(frame, 52, arg3);
    store<F32>(frame, 44, arg3);
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 100);
    word0 = arg4;
    word1 = load<U32>(arg4, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    word0 = frame + 16u;
    word1 = load<U32>(arg1, 8);
    arg4 = load<U32>(word1, 100);
    word1 = arg4;
    word2 = frame + 40u;
    word3 = load<U32>(arg4, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value8 = load<F64>(arg1, 0);
    value16 = load<F32>(frame, 16);
    store<U8>(arg2, 48, 1u);
    value17 = load<F32>(arg2, 20);
    value18 = value17 * 0.0f;
    arg3 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value18 + ((arg3 * 0.0f) + value13)));
    value19 = load<F32>(arg2, 16);
    value20 = value19 * 0.0f;
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value20 + ((value14 * 0.0f) + value15)));
    store<F32>(arg2, 4, (value18 + (arg3 + (value13 * 0.0f))));
    store<F32>(arg2, 0, (value20 + (value14 + (value15 * 0.0f))));
    real2 = arg3;
    minimum3 = __builtin_wasm_min_f64(value8, 1.0);
    value8 = U32(value8 < 0.0) ? 0.0 : minimum3;
    arg3 = F32((((F64((-50.0f - value16))) * (1.0 - value8)) + (value8 * 10.0)));
    store<F32>(arg2, 20, (value17 + ((real2 * arg3) + (value13 * 65.0f))));
    store<F32>(arg2, 16, (value19 + ((value14 * arg3) + (value15 * 65.0f))));
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 100);
    store<U64>(frame, 520, load<U64>(frame, 48));
    arg3 = load<F32>(frame, 44);
    store<F32>(frame, 568, arg3);
    value13 = load<F32>(frame, 40);
    store<F32>(frame, 564, value13);
    store<F32>(frame, 552, arg3);
    store<F32>(frame, 548, value13);
    store<U64>(frame, 512, load<U64>(frame, 40));
    store<U32>(frame, 536, arg2);
    store<F64>(frame, 528, value10);
    store<U64>(frame, 556, 0ull);
    store<U64>(frame, 540, 0ull);
    word0 = arg4;
    word1 = frame + 512u;
    word2 = load<U32>(arg4, 0);
    word2 = load<U32>(word2, 12);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done6:;
    arg1 = load<U32>(arg1, 8);
    arg4 = load<U32>(arg1, 36);
    if (arg4 == load<U32>(arg1, 32)) goto done9;
    store<U32>(arg1, 32, arg4);
    arg1 = load<U32>(arg1, 4);
    if (!arg1) goto done9;
    reinterpret_cast<void(*)()>(arg1)();
done9:;
    store<U64>(arg2, 0, load<U64>(frame, 56));
    store<U64>(arg2, 16, load<U64>(frame, 72));
    store<U64>(arg2, 8, (load<U64>((frame + 64u), 0u)));
    store<U8>(arg2, 48, 1u);
    owners530(arg6);
    if (!load<U8>(arg6, 428)) goto done3;
    if (!load<U8>(arg6, 424)) goto done10;
    arg1 = load<U32>(arg6, 420);
    if (arg1 == 4294967295u) goto done10;
    releasepathid(arg1);
    store<U32>(arg6, 420, 4294967295u);
done10:;
    if (!load<U8>(arg6, 416)) goto done11;
    arg1 = load<U32>(arg6, 408);
    if (!arg1) goto done11;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done11;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done11:;
    if (!(U32(load<U8>(arg6, 384)) & 1u)) goto done12;
    arg1 = load<U32>(arg6, 376);
    if (!arg1) goto done12;
    freeblock(arg1);
done12:;
    if (!(U32(load<U8>(arg6, 308)) & 1u)) goto done13;
    arg1 = load<U32>(arg6, 300);
    if (!arg1) goto done13;
    freeblock(arg1);
done13:;
    if (!(U32(load<U8>(arg6, 264)) & 1u)) goto done3;
    arg1 = load<U32>(arg6, 256);
    if (!arg1) goto done3;
    freeblock(arg1);
done3:;
    clientmem::popframe(frame, 576);
}

// 原函式 2188
void browserhooks2188(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest9;
    U32 copydest11;
    U32 copydest13;
    U32 copydest15;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 copydest2;
    U32 copydest4;
    U32 copydest7;
    U32 copydest8;
    U32 copydest10;
    U32 copydest12;
    U32 copydest14;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    U32 copydest5;
    U32 copydest6;
    U32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    U32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    U32 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    U32 value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0;
    U32 value48 = 0, value49 = 0, value50 = 0, word0, word1, word2;
    U32 word3;
    U64 value51 = 0, value52 = 0, value53 = 0, wide1;
    F64 value54 = 0;
    F32 value55 = 0, value56 = 0, value57 = 0, value58 = 0;
    frame = clientmem::pushframe(10560);
    if (!arg6) {
        arg6 = newblock(8u);
        store<U32>(arg6, 0, 4429932u);
    }
    value16 = load<U32>(arg5, 8);
    store<U32>(arg5, 8, 0u);
    value51 = load<U64>(arg5, 0);
    store<U64>(arg5, 0, 0ull);
    value9 = frame + 8656u;
    store<U8>(value9, 0, 0u);
    value22 = frame + 8648u;
    store<U8>(value22, 0, 0u);
    store<U8>((frame + 8644u), 0u, 0u);
    store<U8>((frame + 8614u), 0u, 0u);
    value8 = frame + 8660u;
    store<U8>(value8, 0, 0u);
    value12 = frame + 8640u;
    store<U8>(value12, 0, 0u);
    value10 = frame + 8680u;
    store<U64>(value10, 0, 4737786809033278095ull);
    store<U16>((frame + 8676u), 0u, 0u);
    value13 = frame + 8672u;
    store<U32>(value13, 0, 16777215u);
    store<U8>(frame, 8671, 0u);
    store<U16>(frame, 8612, 0u);
    store<U32>(frame, 8604, 0u);
    arg5 = 1u;
    store<U8>(frame, 8600, 1u);
    store<U64>(frame, 8632, 0ull);
    value7 = newblock(120u);
    store<U32>(value7, 0, 4429960u);
    store<U64>(value7, 4, 0ull);
    store<U64>(value7, 12, load<U64>(frame, 8600));
    store<U64>(value7, 19, load<U64>(frame, 8607));
    store<U32>(value7, 36, value16);
    value11 = value7 + 28u;
    store<U64>(value11, 0, value51);
    store<U64>((frame + 8624u), 0u, 0ull);
    store<U64>(frame, 8616, 0ull);
    store<U64>(value7, 44, 0ull);
    store<U32>(value7, 40, arg6);
    store<U8>(value7, 68, U32(load<U8>(value9, 0)));
    store<U64>(value7, 60, load<U64>(value22, 0));
    store<U64>(value7, 52, load<U64>(value12, 0));
    arg6 = frame + 8668u;
    store<U32>(value7, 80, load<U32>(arg6, 0));
    store<U64>(value7, 72, load<U64>(value8, 0));
    store<U32>(arg6, 0, 0u);
    store<U64>(value8, 0, 0ull);
    store<U64>(value7, 92, load<U64>(value10, 0));
    store<U64>(value7, 84, load<U64>(value13, 0));
    store<U32>(frame, 8688, 0u);
    store<U32>(value7, 100, 0u);
    store<U32>(frame, 8692, 0u);
    store<U32>(value7, 104, 0u);
    store<U32>(frame, 8696, 0u);
    store<U32>(value7, 108, 0u);
    store<U32>(frame, 8700, 0u);
    store<U32>(value7, 112, 0u);
    store<U32>(frame, 8704, 0u);
    store<U32>(value7, 116, 0u);
    indirect2143((frame + 8600u));
    store<U64>(value7, 12, load<U64>(arg2, 0));
    store<U16>(value7, 24, U32(load<U16>(arg4, 0)));
    store<U8>(value7, 26, U32(load<U8>(arg4, 2)));
    store<U32>(value7, 20, arg3);
    store<U8>(frame, 3796, 0u);
    store<U8>(frame, 3760, 0u);
    store<U64>(frame, 3752, 4294967296ull);
    store<U64>(frame, 3744, 0ull);
    value22 = value7 + 12u;
    if (!load<U32>(value7, 28)) {
        value12 = 0u;
        value9 = 0u;
        value10 = 0u;
        word0 = 0u;
        goto done3;
    }
    value21 = frame + 7636u;
    value12 = frame + 7604u;
    value24 = frame + 7568u;
    value25 = frame + 6928u;
    value26 = frame + 9316u;
    value10 = frame + 9304u;
    value13 = frame + 9284u;
    value27 = frame + 9248u;
    value45 = frame + 8616u;
    value19 = frame + 8608u;
    value28 = frame + 10268u;
    value14 = frame + 10256u;
    value15 = frame + 10236u;
    value29 = frame + 10200u;
    value46 = frame + 9568u;
    value20 = frame + 9560u;
    value30 = frame + 8372u;
    value38 = frame + 8364u;
    value31 = frame + 8360u;
    value17 = frame + 8340u;
    value32 = frame + 8304u;
    value47 = frame + 7672u;
    value33 = frame + 7664u;
    value34 = frame + 9240u;
    value39 = frame + 10528u;
    value40 = frame + 10520u;
    arg4 = frame + 10516u;
    value35 = frame + 10192u;
    value36 = frame + 9232u;
    value41 = frame + 5784u;
    value48 = (frame + 5152u) | 4u;
    value49 = frame + 6936u;
    value18 = frame + 7624u;
    value42 = frame + 5588u;
    value16 = 0u;
repeat6:;
    arg5 = load<U32>(value7, 36) + (value16 << 5);
    value11 = load<U32>(arg5, 12);
    value37 = load<U32>(arg5, 16);
    arg3 = U32(load<U8>(arg5, 23));
    store<U32>(value7, 4, (load<U32>(value7, 4) + 2u));
    arg2 = U32(load<U8>(value7, 24));
    arg6 = U32(load<U8>(value7, 25));
    value8 = U32(load<U8>(value7, 26));
    store<U32>(frame, 5152, 443412u);
    owners424(value48);
    store<U32>(value42, 3, 0u);
    store<U32>(value42, 0, 0u);
    store<U32>(frame, 5776, 0u);
    store<U32>(frame, 5728, 0u);
    store<U64>(frame, 5720, 0ull);
    store<U32>(frame, 5672, 0u);
    store<U64>(frame, 5664, 0ull);
    store<U32>(frame, 5616, 0u);
    store<U64>(frame, 5608, 0ull);
    store<U32>(frame, 5600, 4294967295u);
    store<U8>(frame, 5597, 0u);
    store<U16>(frame, 5595, 257u);
    store<U32>(frame, 5792, value7);
    store<U32>(frame, 5788, value22);
    word0 = frame;
    value54 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done7;
    }
    word1 = 0u;
done7:;
    value8 = word1;
    store<U8>(word0, 5786, word1);
    word0 = frame;
    value54 = (__builtin_sqrt((F64(arg6) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done9;
    }
    word1 = 0u;
done9:;
    value9 = word1;
    store<U8>(word0, 5785, word1);
    word0 = frame;
    value54 = (__builtin_sqrt((F64(arg2) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done11;
    }
    word1 = 0u;
done11:;
    value23 = word1;
    store<U8>(word0, 5784, word1);
    store<U16>(frame, 5780, 256u);
    store<U32>(frame, 5152, 4428252u);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    store<U32>(frame, 5808, value7);
    store<U32>(frame, 5804, value22);
    store<U32>(frame, 5796, value16);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    store<U32>(frame, 5812, value16);
    arg6 = recordwriters367((frame + 8600u), (frame + 5152u));
    store<U32>(arg6, 0, 4428252u);
    store<U16>(frame, 9228, U32(load<U16>(frame, 5780)));
    store<U8>(value36, 2, U32(load<U8>(value41, 2)));
    store<U16>(value36, 0, U32(load<U16>(value41, 0)));
    store<U32>(frame, 9236, load<U32>(frame, 5788));
    arg2 = load<U32>(frame, 5792);
    store<U32>(frame, 9240, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9244, load<U32>(frame, 5796));
    store<U32>(frame, 9252, load<U32>(frame, 5804));
    arg2 = load<U32>(frame, 5808);
    store<U32>(frame, 9256, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9260, load<U32>(frame, 5812));
    store<U8>(frame, 9554, value8);
    store<U8>(frame, 9553, value9);
    store<U8>(frame, 9552, value23);
    value8 = recordwriters367(value20, arg6);
    store<U32>(value8, 0, 4428252u);
    store<U16>(frame, 10188, U32(load<U16>(frame, 9228)));
    store<U8>(value35, 2, U32(load<U8>(value36, 2)));
    store<U16>(value35, 0, U32(load<U16>(value36, 0)));
    store<U32>(frame, 10196, load<U32>(frame, 9236));
    arg2 = load<U32>(frame, 9240);
    store<U32>(frame, 10200, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    value9 = arg3 << 24;
    store<U32>(frame, 10204, load<U32>(frame, 9244));
    store<U32>(frame, 10212, load<U32>(frame, 9252));
    arg2 = load<U32>(frame, 9256);
    store<U32>(frame, 10216, arg2);
    if (!arg2) {
        store<U32>(frame, 10220, load<U32>(frame, 9260));
        goto done16;
    }
    store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    store<U32>(frame, 10220, load<U32>(frame, 9260));
    arg2 = load<U32>(frame, 9256);
    if (!arg2) goto done16;
    value23 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value23 - 1u));
    if (value23) goto done16;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done16:;
    value9 = U32(S32(value9) >> (24 & 31));
    arg2 = load<U32>(frame, 9240);
    if (!arg2) goto done18;
    value23 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value23 - 1u));
    if (value23) goto done18;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done18:;
    value9 = U32(S32(value9) < 0);
    word0 = owners370(arg6);
    arg2 = load<U32>(frame, 5808);
    if (!arg2) goto done19;
    arg6 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg6 - 1u));
    if (arg6) goto done19;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done19:;
    arg2 = value9 ? value37 : arg3;
    arg3 = load<U32>(frame, 5792);
    word0 = arg3;
    if (!word0) goto done20;
    arg6 = load<U32>(arg3, 4);
    store<U32>(arg3, 4, (arg6 - 1u));
    if (arg6) goto done20;
    word0 = arg3;
    word1 = load<U32>(arg3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg3);
done20:;
    word0 = owners370((frame + 5152u));
    store<U8>(frame, 10512, 0u);
    store<U8>(frame, 10504, 0u);
    store<U8>(frame, 10500, 0u);
    store<U8>(frame, 10496, 0u);
    if (!(arg2 < 4294967280u)) goto branch21;
    if (arg2 >= 11u) {
        arg3 = (arg2 + 16u) & 4294967280u;
        arg6 = newblock(arg3);
        store<U32>(frame, 10524, (arg3 | 2147483648u));
        store<U32>(frame, 10516, arg6);
        store<U32>(frame, 10520, arg2);
        goto done23;
    }
    store<U8>(frame, 10527, arg2);
    arg6 = arg4;
    if (arg2) {
    done23:;
        word0 = copymemory(arg6, (value9 ? value11 : (arg5 + 12u)), arg2);
    }
    store<U8>((arg2 + arg6), 0u, 0u);
    store<U64>(frame, 10536, 4719772410523796111ull);
    store<U16>(frame, 10532, 0u);
    store<U32>(frame, 10528, 16777215u);
    store<U32>(frame, 10544, load<U32>(value40, 0));
    store<U32>(frame, 10547, load<U32>(value40, 3));
    arg5 = load<U32>(frame, 10516);
    value9 = U32(load<U8>(frame, 10527));
    store<U64>(arg4, 0, 0ull);
    store<U32>(arg4, 8, 0u);
    store<U32>(frame, 10555, load<U32>(frame, 10547));
    store<U32>(frame, 10552, load<U32>(frame, 10544));
    store<U32>(frame, 10544, 0u);
    store<U32>(frame, 10547, 0u);
    store<U16>(frame, 8600, U32(load<U16>(frame, 9552)));
    store<U8>(frame, 8602, U32(load<U8>(frame, 9554)));
    arg3 = recordwriters367(value19, value8);
    store<U32>(arg3, 0, 4428252u);
    store<U16>(frame, 9236, U32(load<U16>(frame, 10188)));
    store<U8>(value34, 2, U32(load<U8>(value35, 2)));
    store<U16>(value34, 0, U32(load<U16>(value35, 0)));
    store<U32>(frame, 9244, load<U32>(frame, 10196));
    arg2 = load<U32>(frame, 10200);
    store<U32>(frame, 9248, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9252, load<U32>(frame, 10204));
    store<U32>(frame, 9260, load<U32>(frame, 10212));
    arg2 = load<U32>(frame, 10216);
    store<U32>(frame, 9264, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9268, load<U32>(frame, 10220));
    arg2 = load<U32>(frame, 10555);
    arg6 = load<U32>(frame, 10552);
    store<U32>(frame, 10552, 0u);
    store<U32>(frame, 10555, 0u);
    store<U32>(frame, 5152, arg6);
    store<U32>(frame, 5155, arg2);
    store<U8>(value33, 2, U32(load<U8>(frame, 8602)));
    store<U16>(value33, 0, U32(load<U16>(frame, 8600)));
    arg6 = recordwriters367(value47, arg3);
    store<U32>(arg6, 0, 4428252u);
    store<U16>(frame, 8300, U32(load<U16>(frame, 9236)));
    store<U8>(value32, 2, U32(load<U8>(value34, 2)));
    store<U16>(value32, 0, U32(load<U16>(value34, 0)));
    store<U32>(frame, 8308, load<U32>(frame, 9244));
    arg2 = load<U32>(frame, 9248);
    store<U32>(frame, 8312, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 8316, load<U32>(frame, 9252));
    store<U32>(frame, 8324, load<U32>(frame, 9260));
    arg2 = load<U32>(frame, 9264);
    store<U32>(frame, 8328, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
        word0 = load<U32>(frame, 9264);
        goto done28;
    }
    word0 = 0u;
done28:;
    arg2 = word0;
    store<U32>(frame, 8332, load<U32>(frame, 9268));
    store<U64>(value17, 0, load<U64>(frame, 10496));
    store<U8>(value17, 16, U32(load<U8>((frame + 10512u), 0u)));
    store<U64>(value17, 8, (load<U64>((frame + 10504u), 0u)));
    store<U32>(frame, 8360, arg5);
    store<U32>(value38, 3, load<U32>(frame, 5155));
    store<U32>(value38, 0, load<U32>(frame, 5152));
    store<U8>(frame, 8371, value9);
    store<U32>(frame, 5152, 0u);
    store<U32>(frame, 5155, 0u);
    store<U64>(value30, 8, load<U64>(value39, 8));
    store<U64>(value30, 0, load<U64>(value39, 0));
    if (!arg2) goto done29;
    arg5 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg5 - 1u));
    if (arg5) goto done29;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done29:;
    arg2 = load<U32>(frame, 9248);
    if (!arg2) goto done30;
    arg5 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg5 - 1u));
    if (arg5) goto done30;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done30:;
    word0 = owners370(arg3);
    arg2 = load<U32>(frame, 10216);
    if (!arg2) goto done31;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3) goto done31;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done31:;
    arg2 = load<U32>(frame, 10200);
    if (!arg2) goto done32;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3) goto done32;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done32:;
    word0 = owners370(value8);
    store<U8>(value20, 2, U32(load<U8>(value33, 2)));
    store<U16>(value20, 0, U32(load<U16>(value33, 0)));
    value8 = recordwriters367(value46, arg6);
    store<U32>(value8, 0, 4428252u);
    store<U16>(frame, 10196, U32(load<U16>(frame, 8300)));
    store<U8>(value29, 2, U32(load<U8>(value32, 2)));
    store<U16>(value29, 0, U32(load<U16>(value32, 0)));
    store<U32>(frame, 10204, load<U32>(frame, 8308));
    arg2 = load<U32>(frame, 8312);
    store<U32>(frame, 10208, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 10212, load<U32>(frame, 8316));
    store<U32>(frame, 10220, load<U32>(frame, 8324));
    arg2 = load<U32>(frame, 8328);
    store<U32>(frame, 10224, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 10228, load<U32>(frame, 8332));
    store<U8>(value15, 16, U32(load<U8>(value17, 16)));
    store<U64>(value15, 8, load<U64>(value17, 8));
    store<U64>(value15, 0, load<U64>(value17, 0));
    store<U32>(value14, 8, load<U32>(value31, 8));
    store<U64>(value14, 0, load<U64>(value31, 0));
    store<U64>(value31, 0, 0ull);
    store<U32>(value31, 8, 0u);
    store<U64>(value28, 8, load<U64>(value30, 8));
    store<U64>(value28, 0, load<U64>(value30, 0));
    store<U8>(value19, 2, U32(load<U8>(value20, 2)));
    store<U16>(value19, 0, U32(load<U16>(value20, 0)));
    arg3 = recordwriters367(value45, value8);
    store<U32>(arg3, 0, 4428252u);
    store<U16>(frame, 9244, U32(load<U16>(frame, 10196)));
    value11 = value27 + 2u;
    store<U8>(value11, 0, U32(load<U8>(value29, 2)));
    store<U16>(value27, 0, U32(load<U16>(value29, 0)));
    store<U32>(frame, 9252, load<U32>(frame, 10204));
    arg2 = load<U32>(frame, 10208);
    store<U32>(frame, 9256, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9260, load<U32>(frame, 10212));
    store<U32>(frame, 9268, load<U32>(frame, 10220));
    arg2 = load<U32>(frame, 10224);
    store<U32>(frame, 9272, arg2);
    if (arg2) {
        store<U32>(arg2, 4, (load<U32>(arg2, 4) + 1u));
    }
    store<U32>(frame, 9276, load<U32>(frame, 10228));
    store<U8>(value13, 16, U32(load<U8>(value15, 16)));
    store<U64>(value13, 8, load<U64>(value15, 8));
    store<U64>(value13, 0, load<U64>(value15, 0));
    arg2 = value10 + 8u;
    store<U32>(arg2, 0, load<U32>(value14, 8));
    store<U64>(value10, 0, load<U64>(value14, 0));
    store<U64>(value14, 0, 0ull);
    store<U32>(value14, 8, 0u);
    store<U64>(value26, 8, load<U64>(value28, 8));
    store<U64>(value26, 0, load<U64>(value28, 0));
    store<U8>(value25, 2, U32(load<U8>(value19, 2)));
    store<U16>(value25, 0, U32(load<U16>(value19, 0)));
    value37 = recordwriters367(value49, arg3);
    store<U32>(value37, 0, 4428252u);
    store<U16>(frame, 7564, U32(load<U16>(frame, 9244)));
    store<U8>(value24, 2, U32(load<U8>(value27, 2)));
    store<U16>(value24, 0, U32(load<U16>(value27, 0)));
    store<U32>(frame, 7572, load<U32>(frame, 9252));
    arg5 = load<U32>(frame, 9256);
    store<U32>(frame, 7576, arg5);
    if (arg5) {
        store<U32>(arg5, 4, (load<U32>(arg5, 4) + 1u));
    }
    store<U32>(frame, 7580, load<U32>(frame, 9260));
    store<U32>(frame, 7588, load<U32>(frame, 9268));
    arg5 = load<U32>(frame, 9272);
    store<U32>(frame, 7592, arg5);
    if (arg5) {
        store<U32>(arg5, 4, (load<U32>(arg5, 4) + 1u));
        word0 = load<U32>(frame, 9272);
        goto done38;
    }
    word0 = 0u;
done38:;
    arg5 = word0;
    store<U32>(frame, 7596, load<U32>(frame, 9276));
    store<U8>(value12, 16, U32(load<U8>(value13, 16)));
    store<U64>(value12, 8, load<U64>(value13, 8));
    store<U64>(value12, 0, load<U64>(value13, 0));
    store<U32>(value18, 8, load<U32>(value10, 8));
    store<U64>(value18, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>(value21, 8, load<U64>(value26, 8));
    store<U64>(value21, 0, load<U64>(value26, 0));
    if (!arg5) goto done39;
    value9 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value9 - 1u));
    if (value9) goto done39;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done39:;
    arg5 = load<U32>(frame, 9256);
    if (!arg5) goto done40;
    value9 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value9 - 1u));
    if (value9) goto done40;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done40:;
    word0 = owners370(arg3);
    textview{frame, 10256}.release();
    arg5 = load<U32>(frame, 10224);
    if (!arg5) goto done42;
    value9 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value9 - 1u));
    if (value9) goto done42;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done42:;
    arg5 = load<U32>(frame, 10208);
    if (!arg5) goto done43;
    value9 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value9 - 1u));
    if (value9) goto done43;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done43:;
    word0 = owners370(value8);
    textview{frame, 8360}.release();
    arg5 = load<U32>(frame, 8328);
    if (!arg5) goto done45;
    value8 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value8 - 1u));
    if (value8) goto done45;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done45:;
    arg5 = load<U32>(frame, 8312);
    if (!arg5) goto done46;
    value8 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (value8 - 1u));
    if (value8) goto done46;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done46:;
    word0 = owners370(arg6);
    arg5 = load<U32>(value7, 4);
    store<U32>(value7, 4, (arg5 - 1u));
    if (!arg5) {
        word0 = value7;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value7);
    }
    arg5 = load<U32>(value7, 4);
    store<U32>(value7, 4, (arg5 - 1u));
    if (!arg5) {
        word0 = value7;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value7);
    }
    arg5 = load<U32>(frame, 3748);
    word0 = arg5;
    value23 = load<U32>(frame, 3744);
    value43 = value23 + 1u;
    if (word0 >= value43) {
        value9 = load<U32>(frame, 3752);
        goto done49;
    }
    arg5 = arg5 ? (arg5 << 1) : 1u;
    do {
        arg6 = arg5;
        arg5 = arg6 << 1;
    } while (arg6 < value43);
    arg3 = 0u;
    value44 = load<U32>(frame, 3752);
    value9 = allocblock((arg6 * 744u));
    if (value23) {
        do {
            arg2 = arg3 * 744u;
            value8 = value9 + arg2;
            arg5 = arg2 + value44;
            store<U8>(value8, 18, U32(load<U8>(arg5, 18)));
            store<U16>(value8, 16, U32(load<U16>(arg5, 16)));
            arg2 = arg5 + 24u;
            store<U32>((recordwriters367((value8 + 24u), arg2)), 0u, 4428252u);
            store<U16>(value8, 652, U32(load<U16>(arg5, 652)));
            store<U16>(value8, 656, U32(load<U16>(arg5, 656)));
            store<U8>(value8, 658, U32(load<U8>(arg5, 658)));
            store<U32>(value8, 660, load<U32>(arg5, 660));
            value11 = load<U32>(arg5, 664);
            store<U32>(value8, 664, value11);
            if (value11) {
                store<U32>(value11, 4, (load<U32>(value11, 4) + 1u));
            }
            store<U32>(value8, 668, load<U32>(arg5, 668));
            store<U32>(value8, 676, load<U32>(arg5, 676));
            value11 = load<U32>(arg5, 680);
            store<U32>(value8, 680, value11);
            if (value11) {
                store<U32>(value11, 4, (load<U32>(value11, 4) + 1u));
            }
            store<U32>(value8, 684, load<U32>(arg5, 684));
            store<U8>(value8, 708, U32(load<U8>(arg5, 708)));
            store<U64>(value8, 700, load<U64>(arg5, 700));
            store<U64>(value8, 692, load<U64>(arg5, 692));
            value11 = arg5 + 720u;
            store<U32>(value8, 720, load<U32>(value11, 0));
            store<U64>(value8, 712, load<U64>(arg5, 712));
            store<U64>(arg5, 712, 0ull);
            store<U32>(arg5, 720, 0u);
            store<U64>(value8, 732, load<U64>(arg5, 732));
            store<U64>(value8, 724, load<U64>(arg5, 724));
            textview{arg5, 712}.release();
            value8 = load<U32>(arg5, 680);
            if (!value8) goto done57;
            value50 = load<U32>(value8, 4);
            store<U32>(value8, 4, (value50 - 1u));
            if (value50) goto done57;
            word0 = value8;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(value8);
        done57:;
            arg5 = load<U32>(arg5, 664);
            if (!arg5) goto done58;
            value8 = load<U32>(arg5, 4);
            store<U32>(arg5, 4, (value8 - 1u));
            if (value8) goto done58;
            word0 = arg5;
            word1 = load<U32>(arg5, 0);
            word1 = load<U32>(word1, 8);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            indirect419(arg5);
        done58:;
            word0 = owners370(arg2);
            ++arg3;
            word0 = arg3;
        } while (word0 < load<U32>(frame, 3744));
    }
    freeblock(value44);
    store<U32>(frame, 3752, value9);
    store<U32>(frame, 3748, arg6);
done49:;
    arg5 = value9 + (value23 * 744u);
    store<U8>(arg5, 18, U32(load<U8>(value25, 2)));
    store<U16>(arg5, 16, U32(load<U16>(value25, 0)));
    store<U32>((recordwriters367((arg5 + 24u), value37)), 0u, 4428252u);
    store<U16>(arg5, 652, U32(load<U16>(frame, 7564)));
    store<U16>(arg5, 656, U32(load<U16>(value24, 0)));
    store<U8>(arg5, 658, U32(load<U8>(value24, 2)));
    store<U32>(arg5, 660, load<U32>(frame, 7572));
    arg6 = load<U32>(frame, 7576);
    store<U32>(arg5, 664, arg6);
    if (arg6) {
        store<U32>(arg6, 4, (load<U32>(arg6, 4) + 1u));
    }
    store<U32>(arg5, 668, load<U32>(frame, 7580));
    store<U32>(arg5, 676, load<U32>(frame, 7588));
    arg6 = load<U32>(frame, 7592);
    store<U32>(arg5, 680, arg6);
    if (arg6) {
        store<U32>(arg6, 4, (load<U32>(arg6, 4) + 1u));
    }
    store<U32>(arg5, 684, load<U32>(frame, 7596));
    store<U64>(arg5, 692, load<U64>(value12, 0));
    store<U64>(arg5, 700, load<U64>(value12, 8));
    store<U8>(arg5, 708, U32(load<U8>(value12, 16)));
    store<U32>(arg5, 720, load<U32>(value18, 8));
    store<U64>(arg5, 712, load<U64>(value18, 0));
    store<U64>(value18, 0, 0ull);
    store<U32>(value18, 8, 0u);
    store<U64>(arg5, 732, load<U64>(value21, 8));
    store<U64>(arg5, 724, load<U64>(value21, 0));
    store<U32>(frame, 3744, value43);
    textview{frame, 7624}.release();
    arg5 = load<U32>(frame, 7592);
    if (!arg5) goto done62;
    arg6 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (arg6 - 1u));
    if (arg6) goto done62;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done62:;
    arg5 = load<U32>(frame, 7576);
    if (!arg5) goto done63;
    arg6 = load<U32>(arg5, 4);
    store<U32>(arg5, 4, (arg6 - 1u));
    if (arg6) goto done63;
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg5);
done63:;
    word0 = owners370(value37);
    ++value16;
    word0 = value16;
    if (!(word0 >= load<U32>(value7, 28))) {
        goto repeat6;
    branch21:;
        abortapp();
        __builtin_trap();
    }
    arg5 = load<U32>(frame, 3756);
    value12 = load<U32>(frame, 3752);
    value9 = load<U32>(frame, 3748);
    value10 = load<U32>(frame, 3744);
    word0 = load<U8>(frame, 3796);
done3:;
    arg6 = word0;
    store<U32>(frame, 3752, 0u);
    store<U64>(frame, 3744, 0ull);
    store<U8>(frame, 6908, 0u);
    store<U8>(frame, 6872, 0u);
    store<U32>(frame, 6868, arg5);
    if (!(arg6 & 255u)) {
        value16 = 0u;
        store<U32>(frame, 6864, 0u);
        store<U64>(frame, 6856, 0ull);
        store<U8>(frame, 7708, 0u);
        store<U8>(frame, 7672, 0u);
        store<U32>(frame, 7668, arg5);
        store<U32>(frame, 7664, 0u);
        store<U64>(frame, 7656, 0ull);
        store<U8>(frame, 9568, 0u);
        word0 = frame + 9568u;
        goto done64;
    }
    arg4 = frame + 6872u;
    arg2 = frame + 3760u;
    store<U64>(arg4, 0, load<U64>(arg2, 0));
    store<U64>(arg4, 16, load<U64>(arg2, 16));
    store<U64>(arg4, 8, load<U64>(arg2, 8));
    value16 = 1u;
    store<U8>(frame, 6908, 1u);
    value51 = load<U64>(frame, 3784);
    store<U64>(frame, 3784, 0ull);
    store<U64>(frame, 6896, value51);
    arg3 = load<U32>(frame, 3792);
    store<U32>(frame, 3792, 0u);
    store<U32>(frame, 6904, arg3);
    store<U32>(frame, 6864, 0u);
    store<U64>(frame, 6856, 0ull);
    store<U8>(frame, 7708, 0u);
    store<U8>(frame, 7672, 0u);
    store<U32>(frame, 7668, arg5);
    store<U64>((frame + 7680u), 0u, load<U64>(arg4, 8));
    store<U64>((frame + 7688u), 0u, load<U64>(arg4, 16));
    store<U64>(frame, 7672, load<U64>(arg4, 0));
    store<U8>(frame, 7708, 1u);
    store<U32>(frame, 6904, 0u);
    arg2 = load<U32>(frame, 6896);
    value11 = load<U32>(frame, 6900);
    store<U64>(frame, 6896, 0ull);
    store<U32>(frame, 7664, 0u);
    store<U64>(frame, 7656, 0ull);
    store<U64>((frame + 9576u), 0u, load<U64>(arg4, 8));
    store<U64>((frame + 9584u), 0u, load<U64>(arg4, 16));
    store<U64>(frame, 9568, load<U64>(arg4, 0));
    store<U32>(frame, 9600, arg3);
    store<U32>(frame, 9596, value11);
    store<U32>(frame, 9592, arg2);
    store<U32>(frame, 7704, 0u);
    store<U64>(frame, 7696, 0ull);
    word0 = frame + 9568u;
done64:;
    value8 = word0;
    store<U8>((frame + 8656u), 0u, 0u);
    arg4 = frame + 8620u;
    store<U8>(arg4, 0, 0u);
    store<U32>((frame + 8616u), 0u, arg5);
    store<U8>(frame, 9604, value16);
    store<U32>(frame, 9564, arg5);
    store<U32>(frame, 8600, 4429988u);
    store<U32>(frame, 9560, 0u);
    store<U64>(frame, 9552, 0ull);
    value16 = arg6 & 255u;
    if (value16) {
        store<U64>(arg4, 0, load<U64>(value8, 0));
        store<U64>(arg4, 16, load<U64>(value8, 16));
        store<U64>(arg4, 8, load<U64>(value8, 8));
        store<U32>((frame + 8652u), 0u, arg3);
        store<U32>((frame + 8648u), 0u, value11);
        store<U32>((frame + 8644u), 0u, arg2);
        store<U32>(frame, 9600, 0u);
        store<U8>(frame, 8656, 1u);
        store<U64>(frame, 9592, 0ull);
    }
    indirect829((frame + 9552u));
    freeblock(load<U32>(frame, 9560));
    arg2 = newblock(60u);
    store<U32>(arg2, 4, value10);
    store<U32>(arg2, 0, 4429988u);
    store<U32>(arg2, 12, value12);
    store<U32>(arg2, 8, value9);
    store<U32>(frame, 8612, 0u);
    store<U64>(frame, 8604, 0ull);
    store<U8>(arg2, 56, 0u);
    store<U8>(arg2, 20, 0u);
    store<U32>(arg2, 16, arg5);
    if (value16) {
        store<U64>(arg2, 20, load<U64>(arg4, 0));
        store<U64>(arg2, 36, load<U64>(arg4, 16));
        store<U64>(arg2, 28, load<U64>(arg4, 8));
        arg3 = frame + 8644u;
        store<U32>(arg2, 44, load<U32>(arg3, 0));
        arg4 = frame + 8648u;
        store<U32>(arg2, 48, load<U32>(arg4, 0));
        store<U32>(arg2, 52, (load<U32>((frame + 8652u), 0u)));
        store<U64>(arg4, 0, 0ull);
        store<U8>(arg2, 56, 1u);
        store<U32>(arg3, 0, 0u);
    }
    store<U32>(frame, 8600, 4429988u);
    indirect829(((frame + 8600u) | 4u));
    freeblock(load<U32>(frame, 8612));
    if (arg6 & 255u) {
        store<U32>(frame, 7696, 0u);
        freeblock(load<U32>(frame, 7704));
    }
    indirect829((frame + 7656u));
    freeblock(load<U32>(frame, 7664));
    arg3 = load<U32>(value7, 116);
    store<U32>(value7, 116, arg2);
    if (arg3) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (arg6 & 255u) {
        store<U32>(frame, 6896, 0u);
        freeblock(load<U32>(frame, 6904));
        indirect829((frame + 6856u));
        freeblock(load<U32>(frame, 6864));
        store<U32>(frame, 3784, 0u);
        word0 = frame + 3792u;
        goto done70;
    }
    indirect829((frame + 6856u));
    word0 = frame + 6864u;
done70:;
    freeblock(load<U32>(word0, 0));
    indirect829((frame + 3744u));
    freeblock(load<U32>(frame, 3752));
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    store<U32>(frame, 9552, 443412u);
    arg2 = frame + 9552u;
    owners424((arg2 | 4u));
    store<U32>((frame + 9991u), 0u, 0u);
    store<U32>((frame + 10128u), 0u, 0u);
    store<U32>((frame + 10072u), 0u, 0u);
    store<U32>((frame + 10016u), 0u, 0u);
    arg4 = frame + 10188u;
    store<U32>(arg4, 0, value7);
    store<U32>(frame, 9988, 0u);
    store<U32>(frame, 10176, 0u);
    store<U64>(frame, 10120, 0ull);
    store<U64>(frame, 10064, 0ull);
    store<U64>(frame, 10008, 0ull);
    store<U32>(frame, 10000, 4294967295u);
    store<U8>(frame, 9997, 0u);
    store<U16>(frame, 9995, 257u);
    store<U32>(frame, 10184, value22);
    store<U16>(frame, 10180, 256u);
    store<U32>(frame, 9552, 4428252u);
    arg2 = recordwriters367((frame + 8600u), arg2);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(arg2, 628, U32(load<U16>(frame, 10180)));
    store<U32>(arg2, 632, load<U32>(frame, 10184));
    store<U32>(arg2, 636, load<U32>(arg4, 0));
    store<U64>(frame, 10184, 0ull);
    arg3 = recordwriters367((frame + 2456u), arg2);
    store<U32>(arg3, 0, 4428252u);
    store<U16>(arg3, 628, U32(load<U16>(arg2, 628)));
    store<U32>(arg3, 632, load<U32>(arg2, 632));
    store<U32>(arg3, 636, load<U32>(arg2, 636));
    store<U64>(arg2, 632, 0ull);
    word0 = owners370(arg2);
    arg2 = load<U32>(arg4, 0);
    if (!arg2) goto done72;
    arg5 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg5 - 1u));
    if (arg5) goto done72;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done72:;
    value9 = value7 + 52u;
    word0 = owners370((frame + 9552u));
    arg2 = recordwriters367((frame + 8600u), arg3);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(arg2, 628, U32(load<U16>(arg3, 628)));
    store<U32>(arg2, 632, load<U32>(arg3, 632));
    store<U32>(arg2, 636, load<U32>(arg3, 636));
    store<U64>(arg3, 632, 0ull);
    arg5 = recordwriters367((frame + 3104u), arg2);
    store<U32>(arg5, 0, 4428252u);
    value16 = frame + 3732u;
    store<U16>(value16, 0, U32(load<U16>(arg2, 628)));
    arg6 = frame + 3736u;
    store<U32>(arg6, 0, load<U32>(arg2, 632));
    store<U32>((frame + 3740u), 0u, load<U32>(arg2, 636));
    store<U64>(arg2, 632, 0ull);
    word0 = owners370(arg2);
    value8 = recordwriters367((frame + 9560u), arg5);
    store<U32>(value8, 0, 4428252u);
    store<U16>(arg4, 0, U32(load<U16>(value16, 0)));
    value51 = load<U64>(arg6, 0);
    store<U64>(arg6, 0, 0ull);
    arg2 = frame + 10192u;
    store<U64>(arg2, 0, value51);
    arg6 = recordwriters367((frame + 8608u), value8);
    store<U32>(arg6, 0, 4428252u);
    value12 = frame + 9236u;
    store<U16>(value12, 0, U32(load<U16>(arg4, 0)));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    arg2 = frame + 9240u;
    store<U64>(arg2, 0, value51);
    value16 = recordwriters367((frame + 3760u), arg6);
    store<U32>(value16, 0, 4428252u);
    store<U16>((frame + 4388u), 0u, U32(load<U16>(value12, 0)));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    store<U64>((frame + 4392u), 0u, value51);
    word0 = owners370(arg6);
    arg2 = load<U32>((frame + 10196u), 0u);
    if (!arg2) goto done73;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done73;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done73:;
    word0 = owners370(value8);
    store<U64>(frame, 4400, (U64(value9) << (32ull & 63)));
    arg6 = recordwriters367((frame + 4424u), value16);
    store<U32>(arg6, 0, 4428252u);
    store<U8>(frame, 5148, 0u);
    store<U8>(frame, 5076, 0u);
    store<U64>(frame, 5068, 4294967297ull);
    store<U16>(frame, 5052, U32(load<U16>(frame, 4388)));
    value51 = load<U64>(frame, 4392);
    store<U64>(frame, 4392, 0ull);
    store<U64>(frame, 5056, value51);
    store<U64>(frame, 9552, load<U64>(frame, 4400));
    value8 = recordwriters367((frame + 9576u), arg6);
    store<U32>(value8, 0, 4428252u);
    store<U16>(frame, 10204, U32(load<U16>(frame, 5052)));
    value51 = load<U64>(frame, 5056);
    store<U64>(frame, 5056, 0ull);
    store<U64>(frame, 10208, value51);
    store<U64>(frame, 10220, load<U64>(frame, 5068));
    arg4 = copymemory((frame + 10228u), (frame + 5076u), 76u);
    store<U64>(frame, 8600, load<U64>(frame, 9552));
    arg2 = recordwriters367((frame + 8624u), value8);
    store<U32>(arg2, 0, 4428252u);
    store<U16>(frame, 9252, U32(load<U16>(frame, 10204)));
    value51 = load<U64>(frame, 10208);
    store<U64>(frame, 10208, 0ull);
    store<U64>(frame, 9256, value51);
    store<U64>(frame, 9268, load<U64>(frame, 10220));
    value9 = copymemory((frame + 9276u), arg4, 76u);
    store<U64>(frame, 5160, load<U64>(frame, 8600));
    value12 = recordwriters367((frame + 5184u), arg2);
    store<U32>(value12, 0, 4428252u);
    store<U16>((frame + 5812u), 0u, U32(load<U16>(frame, 9252)));
    store<U64>((frame + 5816u), 0u, load<U64>(frame, 9256));
    store<U64>((frame + 5828u), 0u, load<U64>(frame, 9268));
    store<U64>(frame, 9256, 0ull);
    copydest = copymemory((frame + 5836u), value9, 76u);
    word0 = owners370(arg2);
    arg2 = load<U32>(frame, 10212);
    if (!arg2) goto done74;
    value13 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (value13 - 1u));
    if (value13) goto done74;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done74:;
    word0 = owners370(value8);
    value13 = U32(load<U8>(value7, 24));
    value14 = U32(load<U8>(value7, 26));
    value15 = U32(load<U8>(value7, 25));
    value51 = U64(load<U32>(value7, 116));
    store<U64>(frame, 5920, load<U64>(frame, 5160));
    value8 = recordwriters367((frame + 5944u), value12);
    store<U32>(value8, 0, 4428252u);
    value17 = frame + 6572u;
    store<U16>(value17, 0, U32(load<U16>(frame, 5812)));
    arg2 = frame + 6576u;
    store<U64>(arg2, 0, load<U64>(frame, 5816));
    value18 = frame + 6588u;
    store<U64>(value18, 0, load<U64>(frame, 5828));
    store<U64>(frame, 5816, 0ull);
    value11 = copymemory((frame + 6596u), copydest, 76u);
    value19 = frame + 6680u;
    store<U64>(value19, 0, (value51 << (32ull & 63)));
    store<U8>(frame, 6848, 0u);
    store<U8>(frame, 6704, 0u);
    store<U32>(frame, 6700, 1u);
    value54 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done75;
    }
    word0 = 0u;
done75:;
    word0 = word0 << 8;
    value54 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done77;
    }
    word1 = 0u;
done77:;
    value10 = word0 | (word1 << 16);
    word0 = frame;
    value54 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value54 = values379(((value54 * value54) * 255.0));
    if (U32(value54 < 4294967296.0) & U32(value54 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value54);
        goto done79;
    }
    word1 = 0u;
done79:;
    store<U32>(word0, 6673, ((word1 | value10) | 4278190080u));
    store<U64>(frame, 7664, load<U64>(frame, 5920));
    value10 = recordwriters367((frame + 7688u), value8);
    store<U32>(value10, 0, 4428252u);
    value14 = frame + 8316u;
    store<U16>(value14, 0, U32(load<U16>(value17, 0)));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    arg2 = frame + 8320u;
    store<U64>(arg2, 0, value51);
    value15 = frame + 8332u;
    store<U64>(value15, 0, load<U64>(value18, 0));
    copydest2 = copymemory((frame + 8340u), value11, 76u);
    value18 = frame + 8424u;
    store<U64>(value18, 0, load<U64>(value19, 0));
    store<U64>(frame, 8416, load<U64>(frame, 6672));
    store<U8>(frame, 8432, U32(load<U8>(frame, 6688)));
    store<U32>(frame, 8444, load<U32>(frame, 6700));
    copydest3 = copymemory((frame + 8448u), (frame + 6704u), 148u);
    store<U64>(frame, 9560, load<U64>(frame, 7664));
    value13 = recordwriters367((frame + 9584u), value10);
    store<U32>(value13, 0, 4428252u);
    value19 = frame + 10212u;
    store<U16>(value19, 0, U32(load<U16>(value14, 0)));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    arg2 = frame + 10216u;
    store<U64>(arg2, 0, value51);
    store<U64>(arg4, 0, load<U64>(value15, 0));
    copydest4 = copymemory((frame + 10236u), copydest2, 76u);
    value20 = frame + 10320u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U64>(frame, 10312, load<U64>(frame, 8416));
    store<U8>(frame, 10328, U32(load<U8>(frame, 8432)));
    store<U32>(frame, 10340, load<U32>(frame, 8444));
    copydest5 = copymemory((frame + 10344u), copydest3, 148u);
    value11 = frame + 8616u;
    store<U64>(value11, 0, load<U64>(frame, 9560));
    store<U32>(frame, 8600, 4430016u);
    value14 = recordwriters367((frame + 8640u), value13);
    store<U32>(value14, 0, 4428252u);
    value21 = frame + 9268u;
    store<U16>(value21, 0, U32(load<U16>(value19, 0)));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    value15 = frame + 9272u;
    store<U64>(value15, 0, value51);
    value19 = frame + 9284u;
    store<U64>(value19, 0, load<U64>(arg4, 0));
    arg4 = copymemory((frame + 9292u), copydest4, 76u);
    value17 = frame + 9376u;
    store<U64>(value17, 0, load<U64>(value20, 0));
    value20 = frame + 9368u;
    store<U64>(value20, 0, load<U64>(frame, 10312));
    value24 = frame + 9384u;
    store<U8>(value24, 0, U32(load<U8>(frame, 10328)));
    value25 = frame + 9396u;
    store<U32>(value25, 0, load<U32>(frame, 10340));
    copydest6 = copymemory((frame + 9400u), copydest5, 148u);
    word0 = owners370(value13);
    arg2 = newblock(952u);
    store<U32>(arg2, 0, 4430016u);
    store<U64>(arg2, 16, load<U64>(value11, 0));
    store<U32>((recordwriters367((arg2 + 40u), value14)), 0u, 4428252u);
    store<U16>(arg2, 668, U32(load<U16>(value21, 0)));
    store<U32>(arg2, 672, load<U32>(value15, 0));
    store<U32>(arg2, 676, load<U32>(value9, 0));
    store<U64>(value15, 0, 0ull);
    store<U32>(arg2, 684, load<U32>(value19, 0));
    store<U32>(arg2, 688, (load<U32>((frame + 9288u), 0u)));
    word0 = copymemory((arg2 + 692u), arg4, 76u);
    store<U64>(arg2, 776, load<U64>(value17, 0));
    store<U64>(arg2, 768, load<U64>(value20, 0));
    store<U8>(arg2, 784, U32(load<U8>(value24, 0)));
    store<U32>(arg2, 796, load<U32>(value25, 0));
    word0 = copymemory((arg2 + 800u), copydest6, 148u);
    store<U32>(frame, 8600, 4430016u);
    word0 = owners370(value14);
    arg4 = load<U32>((frame + 8324u), 0u);
    if (!arg4) goto done81;
    value9 = load<U32>(arg4, 4);
    store<U32>(arg4, 4, (value9 - 1u));
    if (value9) goto done81;
    word0 = arg4;
    word1 = load<U32>(arg4, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg4);
done81:;
    word0 = owners370(value10);
    arg4 = load<U32>(value7, 100);
    store<U32>(value7, 100, arg2);
    if (arg4) {
        word0 = arg4;
        word1 = load<U32>(arg4, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 6580);
    if (!arg2) goto done83;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done83;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done83:;
    word0 = owners370(value8);
    arg2 = load<U32>(frame, 5820);
    if (!arg2) goto done84;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done84;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done84:;
    word0 = owners370(value12);
    arg2 = load<U32>(frame, 5060);
    if (!arg2) goto done85;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done85;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done85:;
    word0 = owners370(arg6);
    arg2 = load<U32>(frame, 4396);
    if (!arg2) goto done86;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done86;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done86:;
    word0 = owners370(value16);
    arg2 = load<U32>(frame, 3740);
    if (!arg2) goto done87;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done87;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done87:;
    word0 = owners370(arg5);
    arg2 = load<U32>(arg3, 636);
    if (!arg2) goto done88;
    arg4 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg4 - 1u));
    if (arg4) goto done88;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done88:;
    word0 = owners370(arg3);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    arg2 = newblock(12u);
    store<U32>(arg2, 4, value22);
    store<U32>(arg2, 0, 4430044u);
    store<U32>(arg2, 8, value7);
    arg3 = load<U32>(value7, 104);
    store<U32>(value7, 104, arg2);
    if (arg3) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U64>(frame, 9560, 5135035962258313216ull);
    store<U64>(frame, 9552, 5135035962258313216ull);
    arg2 = load<U32>(value7, 100);
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    arg3 = frame + 8600u;
    word0 = arg3;
    word1 = arg2;
    arg4 = frame + 9552u;
    word2 = arg4;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value51 = U64(load<U32>(frame, 8604));
    store<U64>(frame, 9560, 9187343241974906880ull);
    store<U64>(frame, 9552, 9187343241974906880ull);
    arg2 = load<U32>(value7, 116);
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    word0 = arg3;
    word1 = arg2;
    word2 = arg4;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg2 = load<U32>(value7, 116);
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value55 = load<F32>(frame, 8608) + 30.0f;
    value56 = load<F32>(frame, 8600) + 30.0f;
    value56 = U32(value56 > 0.0f) ? value56 : 0.0f;
    value55 = U32(value55 > value56) ? value55 : value56;
    if (!load<U8>(value7, 12)) goto done90;
    arg2 = load<U32>(value7, 28);
    if (!arg2) goto done90;
    arg5 = load<U32>(value7, 36);
    arg3 = arg5 + (arg2 << 5);
    do {
        if (!load<U8>(arg5, 28)) {
            store<U64>(frame, 9560, 9187343241974906880ull);
            store<U64>(frame, 9552, 9187343241974906880ull);
            arg2 = load<U32>(arg5, 24);
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            word0 = frame + 8600u;
            word1 = arg2;
            word2 = frame + 9552u;
            word3 = load<U32>(arg2, 0);
            word3 = load<U32>(word3, 8);
            reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
            arg2 = load<U32>(arg5, 24);
            word0 = arg2;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 16);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value56 = load<F32>(frame, 8612);
            value58 = load<F32>(frame, 8604);
            value57 = U32(value57 < value58) ? value58 : value57;
            value57 = U32(value56 > value57) ? value56 : value57;
            value56 = load<F32>(frame, 8608);
            value58 = load<F32>(frame, 8600);
            value55 = U32(value55 < value58) ? value58 : value55;
            value55 = U32(value55 < value56) ? value56 : value55;
        }
        arg5 = arg5 + 32u;
        word0 = arg5;
    } while (word0 != arg3);
done90:;
    arg2 = load<U32>(value7, 104);
    arg3 = newblock(8u);
    store<U32>(arg3, 4, arg2);
    store<U32>(arg3, 0, 4430072u);
    arg2 = load<U32>(value7, 108);
    store<U32>(value7, 108, arg3);
    if (arg2) {
        word0 = arg2;
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U16>(frame, 9552, U32(load<U16>(value7, 24)));
    store<U8>(frame, 9554, U32(load<U8>(value7, 26)));
    store<U32>(frame, 9560, 443412u);
    store<U32>(frame, 9556, 1088421888u);
    owners424((frame + 9564u));
    store<U32>((frame + 9999u), 0u, 0u);
    store<U32>((frame + 9996u), 0u, 0u);
    store<U32>((frame + 10184u), 0u, 0u);
    store<U32>((frame + 10136u), 0u, 0u);
    store<U64>((frame + 10128u), 0u, 0ull);
    store<U32>((frame + 10080u), 0u, 0u);
    store<U64>((frame + 10072u), 0u, 0ull);
    store<U32>((frame + 10024u), 0u, 0u);
    store<U64>((frame + 10016u), 0u, 0ull);
    store<U32>((frame + 10008u), 0u, 4294967295u);
    store<U8>((frame + 10005u), 0u, 0u);
    store<U16>((frame + 10003u), 0u, 257u);
    arg4 = frame + 10188u;
    store<U16>(arg4, 0, 256u);
    store<U32>(frame, 9560, 4428360u);
    store<U64>(frame, 8600, load<U64>(frame, 9552));
    arg5 = frame + 8608u;
    arg6 = frame + 9560u;
    arg3 = recordwriters367(arg5, arg6);
    store<U32>(arg3, 0, 4428360u);
    arg2 = frame + 9236u;
    store<U16>(arg2, 0, U32(load<U16>(arg4, 0)));
    store<U64>(frame, 8, load<U64>(frame, 8600));
    arg4 = recordwriters367((frame + 16u), arg3);
    store<U32>(arg4, 0, 4428360u);
    store<U16>(frame, 644, U32(load<U16>(arg2, 0)));
    word0 = owners370(arg3);
    word0 = owners370(arg6);
    store<U32>(value7, 4, (load<U32>(value7, 4) + 1u));
    value52 = U64(load<U32>(value7, 40));
    value53 = U64(load<U32>(value7, 100));
    store<U64>(frame, 8600, load<U64>(frame, 8));
    arg3 = recordwriters367(arg5, arg4);
    store<U32>(arg3, 0, 4428360u);
    store<U16>(arg2, 0, U32(load<U16>(frame, 644)));
    store<U64>(frame, 656, load<U64>(frame, 8600));
    arg5 = recordwriters367((frame + 664u), arg3);
    store<U32>(arg5, 0, 4428360u);
    value8 = frame + 1532u;
    store<U64>(value8, 0, (value53 | (value52 << (32ull & 63))));
    store<U8>((frame + 1528u), 0u, 0u);
    value16 = frame + 1424u;
    store<U8>(value16, 0, 0u);
    value9 = frame + 1420u;
    store<U32>(value9, 0, 1u);
    store<U8>((frame + 1412u), 0u, 0u);
    value12 = frame + 1340u;
    store<U8>(value12, 0, 0u);
    value10 = frame + 1332u;
    store<U64>(value10, 0, 4294967297ull);
    value13 = frame + 1320u;
    wide1 = U64(U32(__builtin_bit_cast(U32, value55)));
    store<U64>(value13, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, value57))) << (32ull & 63))));
    store<U32>((frame + 1316u), 0u, value7);
    arg6 = frame + 1312u;
    store<U32>(arg6, 0, value22);
    value14 = frame + 1300u;
    store<U64>(value14, 0, (value51 << (32ull & 63)));
    value15 = frame + 1292u;
    store<U16>(value15, 0, U32(load<U16>(arg2, 0)));
    word0 = owners370(arg3);
    value17 = U32(load<U8>(value7, 26));
    value18 = U32(load<U16>(value7, 24));
    store<U64>(frame, 8608, load<U64>(frame, 656));
    arg2 = recordwriters367((frame + 8616u), arg5);
    store<U32>(arg2, 0, 4428360u);
    value11 = frame + 9244u;
    store<U16>(value11, 0, U32(load<U16>(value15, 0)));
    value15 = frame + 9252u;
    store<U64>(value15, 0, load<U64>(value14, 0));
    value51 = load<U64>(arg6, 0);
    store<U64>(arg6, 0, 0ull);
    arg3 = frame + 9264u;
    store<U64>(arg3, 0, value51);
    value14 = frame + 9272u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    arg6 = frame + 9284u;
    store<U64>(arg6, 0, load<U64>(value10, 0));
    copydest7 = copymemory((frame + 9292u), value12, 76u);
    value10 = frame + 9372u;
    store<U32>(value10, 0, load<U32>(value9, 0));
    value16 = copymemory((frame + 9376u), value16, 108u);
    value9 = frame + 9484u;
    store<U64>(value9, 0, load<U64>(value8, 0));
    value13 = frame + 1560u;
    store<U64>(value13, 0, load<U64>(frame, 8608));
    value8 = recordwriters367((frame + 1568u), arg2);
    store<U32>(value8, 0, 4428360u);
    value19 = frame + 2196u;
    store<U16>(value19, 0, U32(load<U16>(value11, 0)));
    value11 = frame + 2204u;
    store<U64>(value11, 0, load<U64>(value15, 0));
    value51 = load<U64>(arg3, 0);
    store<U64>(arg3, 0, 0ull);
    arg3 = frame + 2216u;
    store<U64>(arg3, 0, value51);
    value15 = frame + 2224u;
    store<U64>(value15, 0, load<U64>(value14, 0));
    value14 = frame + 2236u;
    store<U64>(value14, 0, load<U64>(arg6, 0));
    copydest8 = copymemory((frame + 2244u), copydest7, 76u);
    value20 = frame + 2324u;
    store<U32>(value20, 0, load<U32>(value10, 0));
    copydest9 = copymemory((frame + 2328u), value16, 108u);
    store<U32>((frame + 2452u), 0u, 1088421888u);
    value21 = frame + 2436u;
    store<U64>(value21, 0, load<U64>(value9, 0));
    store<U32>(frame, 2448, (value18 | (value17 << 16)));
    word0 = owners370(arg2);
    value9 = frame + 7672u;
    store<U64>(value9, 0, load<U64>(value13, 0));
    value16 = recordwriters367((frame + 7680u), value8);
    store<U32>(value16, 0, 4428360u);
    value13 = frame + 8308u;
    store<U16>(value13, 0, U32(load<U16>(value19, 0)));
    value17 = frame + 8316u;
    store<U64>(value17, 0, load<U64>(value11, 0));
    value51 = load<U64>(arg3, 0);
    store<U64>(arg3, 0, 0ull);
    arg2 = frame + 8328u;
    store<U64>(arg2, 0, value51);
    value18 = frame + 8336u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    value15 = frame + 8348u;
    store<U64>(value15, 0, load<U64>(value14, 0));
    copydest10 = copymemory((frame + 8356u), copydest8, 76u);
    value14 = frame + 8436u;
    store<U32>(value14, 0, load<U32>(value20, 0));
    copydest11 = copymemory((frame + 8440u), copydest9, 108u);
    value11 = frame + 8548u;
    store<U64>(value11, 0, load<U64>(value21, 0));
    store<U64>(frame, 8560, load<U64>(frame, 2448));
    value19 = frame + 9568u;
    store<U64>(value19, 0, load<U64>(value9, 0));
    arg3 = recordwriters367((frame + 9576u), value16);
    store<U32>(arg3, 0, 4428360u);
    value20 = frame + 10204u;
    store<U16>(value20, 0, U32(load<U16>(value13, 0)));
    value13 = frame + 10212u;
    store<U64>(value13, 0, load<U64>(value17, 0));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    arg2 = frame + 10224u;
    store<U64>(arg2, 0, value51);
    value17 = frame + 10232u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    value18 = frame + 10244u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    copydest12 = copymemory((frame + 10252u), copydest10, 76u);
    value21 = frame + 10332u;
    store<U32>(value21, 0, load<U32>(value14, 0));
    copydest13 = copymemory((frame + 10336u), copydest11, 108u);
    value14 = frame + 10444u;
    store<U64>(value14, 0, load<U64>(value11, 0));
    value11 = frame + 8624u;
    store<U64>(value11, 0, load<U64>(value19, 0));
    store<U32>(frame, 8600, 4430100u);
    store<U64>(frame, 10456, load<U64>(frame, 8560));
    value9 = recordwriters367((frame + 8632u), arg3);
    store<U32>(value9, 0, 4428360u);
    value19 = frame + 9260u;
    store<U16>(value19, 0, U32(load<U16>(value20, 0)));
    value20 = frame + 9268u;
    store<U64>(value20, 0, load<U64>(value13, 0));
    value51 = load<U64>(arg2, 0);
    store<U64>(arg2, 0, 0ull);
    value12 = frame + 9280u;
    store<U64>(value12, 0, value51);
    value13 = frame + 9288u;
    store<U64>(value13, 0, load<U64>(value17, 0));
    value17 = frame + 9300u;
    store<U64>(value17, 0, load<U64>(value18, 0));
    copydest14 = copymemory((frame + 9308u), copydest12, 76u);
    value18 = frame + 9388u;
    store<U32>(value18, 0, load<U32>(value21, 0));
    copydest15 = copymemory((frame + 9392u), copydest13, 108u);
    value21 = frame + 9500u;
    store<U64>(value21, 0, load<U64>(value14, 0));
    value14 = frame + 9512u;
    store<U64>(value14, 0, load<U64>(frame, 10456));
    word0 = owners370(arg3);
    arg2 = newblock(920u);
    store<U32>(arg2, 0, 4430100u);
    store<U64>(arg2, 24, load<U64>(value11, 0));
    store<U32>((recordwriters367((arg2 + 32u), value9)), 0u, 4428360u);
    store<U16>(arg2, 660, U32(load<U16>(value19, 0)));
    store<U64>(arg2, 668, load<U64>(value20, 0));
    store<U32>(arg2, 680, load<U32>(value12, 0));
    store<U32>(arg2, 684, load<U32>(arg6, 0));
    store<U64>(value12, 0, 0ull);
    store<U64>(arg2, 688, load<U64>(value13, 0));
    store<U32>(arg2, 700, load<U32>(value17, 0));
    store<U32>(arg2, 704, (load<U32>((frame + 9304u), 0u)));
    word0 = copymemory((arg2 + 708u), copydest14, 76u);
    store<U32>(arg2, 788, load<U32>(value18, 0));
    word0 = copymemory((arg2 + 792u), copydest15, 108u);
    store<U64>(arg2, 900, load<U64>(value21, 0));
    store<U64>(arg2, 912, load<U64>(value14, 0));
    store<U32>(frame, 8600, 4430100u);
    word0 = owners370(value9);
    arg3 = load<U32>((frame + 8332u), 0u);
    word0 = arg3;
    if (!word0) goto done94;
    arg6 = load<U32>(arg3, 4);
    store<U32>(arg3, 4, (arg6 - 1u));
    if (arg6) goto done94;
    word0 = arg3;
    word1 = load<U32>(arg3, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg3);
done94:;
    word0 = owners370(value16);
    arg3 = load<U32>(value7, 112);
    store<U32>(value7, 112, arg2);
    if (arg3) {
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(frame, 2220);
    if (!arg2) goto done96;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3) goto done96;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done96:;
    word0 = owners370(value8);
    arg2 = load<U32>(frame, 1316);
    if (!arg2) goto done97;
    arg3 = load<U32>(arg2, 4);
    store<U32>(arg2, 4, (arg3 - 1u));
    if (arg3) goto done97;
    word0 = arg2;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(arg2);
done97:;
    word0 = owners370(arg5);
    word0 = owners370(arg4);
    store<U32>(arg1, 12, value7);
    store<U32>(arg1, 8, value22);
    store<U64>(arg1, 0, 0ull);
    if (load<U32>(value7, 4) == 4294967295u) {
        word0 = value7;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        indirect419(value7);
    }
    clientmem::popframe(frame, 10560);
}

// 原函式 2191
void browserhooks2191(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    U64 value8 = 0;
    frame = clientmem::pushframe(1984);
    store<U32>(frame, 696, 443412u);
    value4 = frame + 696u;
    owners424((value4 | 4u));
    store<U32>((frame + 1135u), 0u, 0u);
    store<U32>((frame + 1272u), 0u, 0u);
    store<U32>((frame + 1216u), 0u, 0u);
    store<U32>((frame + 1160u), 0u, 0u);
    store<U32>(frame, 1132, 0u);
    store<U32>(frame, 1320, 0u);
    store<U64>(frame, 1264, 0ull);
    store<U64>(frame, 1208, 0ull);
    store<U64>(frame, 1152, 0ull);
    store<U32>(frame, 1144, 4294967295u);
    store<U8>(frame, 1141, 0u);
    store<U16>(frame, 1139, 257u);
    store<U32>(frame, 1328, 3212836864u);
    store<U16>(frame, 1324, 256u);
    store<U32>(frame, 696, 4428252u);
    value3 = recordwriters367((frame + 1336u), value4);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 1324)));
    store<U32>(value3, 632, load<U32>(frame, 1328));
    store<U32>(value3, 635, (load<U32>((frame + 1331u), 0u)));
    store<U32>(frame, 48, 3212836864u);
    value6 = recordwriters367((frame + 56u), value3);
    store<U32>(value6, 0, 4428252u);
    store<U16>(frame, 684, U32(load<U16>(value3, 628)));
    store<U32>(frame, 691, load<U32>(value3, 635));
    store<U32>(frame, 688, load<U32>(value3, 632));
    word0 = owners370(value3);
    word0 = owners370(value4);
    store<U8>(frame, 16, 0u);
    store<U8>(frame, 8, 0u);
    store<U8>(frame, 4, 0u);
    store<U8>(frame, 0, 0u);
    value8 = arg2 >> (32ull & 63);
    value3 = U32(value8);
    if (value3 < 4294967280u) {
        if (value3 >= 11u) {
            value5 = (value3 + 16u) & 4294967280u;
            value4 = newblock(value5);
            store<U32>(frame, 28, (value5 | 2147483648u));
            store<U32>(frame, 24, value3);
            store<U32>(frame, 20, value4);
            goto done4;
        }
        value4 = frame + 20u;
        store<U8>(frame, 31, value8);
        if (value3) {
        done4:;
            word0 = copymemory(value4, U32(arg2), value3);
        }
        store<U8>((value3 + value4), 0u, 0u);
        store<U64>(frame, 40, 4719772410523796111ull);
        store<U16>(frame, 36, 0u);
        store<U32>(frame, 32, 16777215u);
        value4 = U32(load<U8>(frame, 31));
        value5 = load<U32>(frame, 20);
        store<U32>(frame, 1336, load<U32>(frame, 48));
        value3 = recordwriters367((frame + 1344u), value6);
        store<U32>(value3, 0, 4428252u);
        store<U16>(frame, 1972, U32(load<U16>(frame, 684)));
        value7 = frame + 1979u;
        store<U32>(value7, 0, load<U32>(frame, 691));
        store<U32>(frame, 1976, load<U32>(frame, 688));
        store<U32>(arg1, 8, load<U32>(frame, 1336));
        store<U32>((recordwriters367((arg1 + 16u), value3)), 0u, 4428252u);
        store<U16>(arg1, 644, U32(load<U16>(frame, 1972)));
        store<U32>(arg1, 648, load<U32>(frame, 1976));
        store<U32>(arg1, 651, load<U32>(value7, 0));
        store<U64>(arg1, 660, load<U64>(frame, 0));
        store<U64>(arg1, 668, load<U64>(frame, 8));
        store<U8>(arg1, 676, U32(load<U8>(frame, 16)));
        store<U32>(arg1, 680, value5);
        store<U32>(arg1, 684, load<U32>(frame, 24));
        store<U32>(arg1, 687, load<U32>(frame, 27));
        store<U8>(arg1, 691, value4);
        store<U64>(arg1, 692, load<U64>(frame, 32));
        store<U64>(arg1, 700, load<U64>(frame, 40));
        word0 = owners370(value3);
        word0 = owners370(value6);
        clientmem::popframe(frame, 1984);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2213
void browserhooks2213() {
    U32 value0 = 0, frame = 0, value2 = 0, word0, word1;
    F64 value3 = 0, value4 = 0, value5 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F32 value6 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(6235944u, 0)) {
        store<U8>(6235944u, 0, 0u);
    }
    if (load<U8>(5775561u, 0)) {
        value0 = U32(load<U8>(5775560u, 0));
        goto done3;
    }
    store<U32>(frame, 0, 0u);
    value0 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value0 = value0 != 0u;
    store<U8>(5775560u, 0, value0);
done3:;
    if (!(value0 & 255u)) {
        value0 = 6224376u;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done5;
        if (load<U8>(5775537u, 0)) goto done5;
    }
    value0 = 6235148u;
done5:;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value0 = load<U32>(6235948u, 0);
    if (load<U8>(value0, 804)) {
        store<U8>(value0, 804, 0u);
    }
    value0 = load<U32>(6235952u, 0);
    if (load<U8>(value0, 3280)) {
        store<U8>(value0, 3280, 0u);
    }
    if (load<U8>(value0, 3040)) {
        store<U8>(value0, 3040, 0u);
    }
    value2 = U32(load<U8>(5990576u, 0));
    value3 = clockms();
    value4 = load<F64>(value0, 3304);
    store<F64>(value0, 3304, value3);
    if (load<U8>(value0, 3288)) {
        store<U8>(value0, 3288, 0u);
        value6 = F32((value2 & 1u));
        store<F32>(value0, 3296, value6);
        store<F32>(value0, 3292, value6);
        goto done10;
    }
    value6 = F32((value3 - value4));
    if (value2 & 1u) {
        value4 = F64(load<F32>(value0, 3292));
        if (value4 > 0.9999) {
            store<U32>(value0, 3292, 1065353216u);
            value4 = F64(load<F32>(value0, 3296));
            value3 = expmone((F64(value6) * -0.0549774474887281));
            minimum = __builtin_wasm_min_f64((-value3), 1.0);
            value5 = U32(value3 > 0.0) ? 0.0 : minimum;
            value3 = ((1.0 - value4) * value5) + value4;
            if (!U32(value5 > 0.0)) goto done14;
            if (value3 != value4) goto done14;
            value3 = nextfloat(value4, 1.0);
        done14:;
            store<F32>(value0, 3296, F32(value3));
            goto done10;
        }
        value3 = expmone((F64(value6) * -0.08939183985000877));
        minimum2 = __builtin_wasm_min_f64((-value3), 1.0);
        value5 = U32(value3 > 0.0) ? 0.0 : minimum2;
        value3 = ((1.0 - value4) * value5) + value4;
        if (!U32(value5 > 0.0)) goto done15;
        if (value3 != value4) goto done15;
        value3 = nextfloat(value4, 1.0);
    done15:;
        store<F32>(value0, 3292, F32(value3));
        goto done10;
    }
    value4 = F64(load<F32>(value0, 3296));
    if (value4 > 0.0001) {
        value3 = expmone((F64(value6) * -0.0549774474887281));
        minimum3 = __builtin_wasm_min_f64((-value3), 1.0);
        value5 = U32(value3 > 0.0) ? 0.0 : minimum3;
        value3 = ((0.0 - value4) * value5) + value4;
        if (!U32(value5 > 0.0)) goto done17;
        if (value3 != value4) goto done17;
        value3 = nextfloat(value4, 0.0);
    done17:;
        store<F32>(value0, 3296, F32(value3));
        goto done10;
    }
    store<U32>(value0, 3296, 0u);
    value4 = F64(load<F32>(value0, 3292));
    value3 = expmone((F64(value6) * -0.08939183985000877));
    minimum4 = __builtin_wasm_min_f64((-value3), 1.0);
    value5 = U32(value3 > 0.0) ? 0.0 : minimum4;
    value3 = ((0.0 - value4) * value5) + value4;
    if (!U32(value5 > 0.0)) goto done18;
    if (value3 != value4) goto done18;
    value3 = nextfloat(value4, 0.0);
done18:;
    store<F32>(value0, 3292, F32(value3));
done10:;
    clientmem::popframe(frame, 16);
}

// 原函式 2225
void browserhooks2225(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 maximum;
    F32 maximum3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 maximum2;
    F32 value18 = 0, real1, real2;
    frame = clientmem::pushframe(192);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 96, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 88, load<U64>(value3, 8));
    store<U64>(frame, 80, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value8 = load<F32>(value3, 16);
    value6 = load<F32>(value3, 0);
    value7 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value8 + ((value6 * 10.0f) + (value7 * 10.0f))));
    value8 = value8 * 0.0f;
    store<F32>(value3, 8, (value8 + (value7 + (value6 * 0.0f))));
    store<F32>(value3, 0, (value8 + (value6 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 20);
    value10 = value8 * 0.0f;
    value6 = load<F32>(value3, 4);
    value7 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value10 + (value6 + (value7 * 0.0f))));
    store<F32>(value3, 12, (value10 + (value7 + (value6 * 0.0f))));
    store<F32>(value3, 20, (value8 + ((value6 * 10.0f) + (value7 * 10.0f))));
    store<U64>(frame, 72, load<U64>(arg2, 56));
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg2, 48));
    store<U64>(frame, 56, load<U64>(arg2, 40));
    store<U64>(frame, 48, load<U64>(arg2, 32));
    store<U64>(frame, 40, load<U64>(arg2, 24));
    store<U64>(frame, 32, load<U64>(arg2, 16));
    store<U64>(frame, 24, load<U64>(arg2, 8));
    store<U64>(frame, 16, load<U64>(arg2, 0));
    value6 = load<F32>(arg2, 8);
    value7 = load<F32>(arg2, 12);
    value8 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 72, maximum);
    maximum2 = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(frame, 68, maximum2);
    store<F32>(frame, 24, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(frame, 28, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 16, maximum2);
    store<F32>(frame, 60, (load<F32>(frame, 60) + 10.0f));
    store<F32>(value4, 0, (load<F32>(value4, 0) + 10.0f));
    value4 = arg1 + 8u;
    browserhooks723((frame + 104u), value4, (frame + 16u));
    value7 = load<F32>(arg1, 732);
    value6 = 0.0f;
    switch ((load<U32>(arg1, 728) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    value6 = (value7 * 0.5f) - (load<F32>(arg1, 756) * 0.5f);
    goto done2;
done3:;
    value6 = value7 - load<F32>(arg1, 756);
done2:;
    value8 = load<F32>(arg1, 736);
    switch ((load<U32>(arg1, 724) - 1u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done5;
    }
done7:;
    value9 = (value8 * 0.5f) - (load<F32>(arg1, 760) * 0.5f);
    goto done5;
done6:;
    value9 = value8 - load<F32>(arg1, 760);
done5:;
    arg2 = load<U32>(frame, 40);
    store<U64>(frame, 176, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 184, load<U64>(arg2, 16));
    store<U64>(frame, 168, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value10 = 0.0f;
    value12 = load<F32>(arg2, 16);
    value16 = value12 * 0.0f;
    value11 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value16 + ((value11 * 0.0f) + value13)));
    store<F32>(arg2, 16, (value12 + ((value11 * value6) + (value9 * value13))));
    value17 = load<F32>(arg2, 20);
    value18 = value17 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value18 + ((value12 * 0.0f) + value15)));
    store<F32>(arg2, 20, (value17 + ((value12 * value6) + (value9 * value15))));
    store<F32>(arg2, 0, (value16 + (value11 + (value13 * 0.0f))));
    store<F32>(arg2, 4, (value18 + (value12 + (value15 * 0.0f))));
    store<U64>(frame, 152, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 144, load<U64>(frame, 56));
    store<U64>(frame, 160, load<U64>(frame, 72));
    store<U64>(frame, 136, load<U64>(frame, 48));
    store<U64>(frame, 128, load<U64>(frame, 40));
    store<U64>(frame, 120, load<U64>(frame, 32));
    store<U64>(frame, 112, load<U64>(frame, 24));
    store<F32>(frame, 152, (value9 + load<F32>(frame, 152)));
    store<U64>(frame, 104, load<U64>(frame, 16));
    store<F32>(frame, 148, (value6 + load<F32>(frame, 148)));
    recordwriters679(value4, (frame + 104u));
    store<U64>(arg2, 16, load<U64>(frame, 184));
    store<U64>(arg2, 8, load<U64>(frame, 176));
    store<U64>(arg2, 0, load<U64>(frame, 168));
    store<U8>(arg2, 48, 1u);
    value9 = 0.0f;
    switch ((load<U32>(arg1, 728) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done8;
    }
done10:;
    value9 = (value7 * 0.5f) - (load<F32>(arg1, 780) * 0.5f);
    goto done8;
done9:;
    value9 = value7 - load<F32>(arg1, 780);
done8:;
    switch ((load<U32>(arg1, 724) - 1u)) {
        case 0: goto done13;
        case 1: goto done12;
        default: goto done11;
    }
done13:;
    value10 = (value8 * 0.5f) - (load<F32>(arg1, 784) * 0.5f);
    goto done11;
done12:;
    value10 = value8 - load<F32>(arg1, 784);
done11:;
    store<U64>(frame, 120, load<U64>(arg2, 16));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    value11 = value8 + ((value6 * value9) + (value10 * value7));
    value13 = value11 * 0.0f;
    value12 = value8 * 0.0f;
    value8 = value12 + (value6 + (value7 * 0.0f));
    value6 = value12 + ((value6 * 0.0f) + value7);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 0, (value13 + (value8 + value7)));
    store<F32>(arg2, 8, (value13 + ((value8 * 0.0f) + value6)));
    store<F32>(arg2, 16, (value11 + ((value8 * 4.0f) + value7)));
    value7 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    real2 = value6 * value9;
    value9 = load<F32>(arg2, 12);
    value8 = value7 + (real2 + (value10 * value9));
    value10 = value8 * 0.0f;
    value11 = value7 * 0.0f;
    value7 = value11 + (value6 + (value9 * 0.0f));
    value9 = value11 + ((value6 * 0.0f) + value9);
    value6 = value9 * 0.0f;
    store<F32>(arg2, 4, (value10 + (value7 + value6)));
    store<F32>(arg2, 12, (value10 + ((value7 * 0.0f) + value9)));
    store<F32>(arg2, 20, (value8 + ((value7 * 4.0f) + value6)));
    value9 = maximum2 + -8.0f;
    if (load<U8>(5775561u, 0)) {
        value4 = U32(load<U8>(5775560u, 0));
        goto done14;
    }
    store<U32>(frame, 0, 0u);
    value4 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value4 = value4 != 0u;
    store<U8>(5775560u, 0, value4);
done14:;
    maximum3 = __builtin_wasm_max_f32(value9, 0.0f);
    if (!value4) {
        value6 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done16;
        if (load<U8>(5775537u, 0)) goto done16;
    }
    value6 = 50.0f;
done16:;
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value7 = maximum3 - value6;
    value10 = load<F32>(arg2, 12);
    value14 = value10 * 0.0f;
    store<F32>(arg2, 20, (value8 + ((value9 * value7) + value14)));
    value11 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    real2 = value6 * value7;
    value7 = load<F32>(arg2, 8);
    value13 = value7 * 0.0f;
    store<F32>(arg2, 16, (value11 + (real2 + value13)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value10 + (value9 * 0.0f))));
    value10 = value11 * 0.0f;
    store<F32>(arg2, 8, (value10 + (value7 + (value6 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value9 + value14)));
    store<F32>(arg2, 0, (value10 + (value6 + value13)));
    value5 = arg1 + 80u;
    if (!value4) {
        value9 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done18;
        if (load<U8>(5775537u, 0)) goto done18;
    }
    value9 = 50.0f;
done18:;
    owners759(arg2, value5, 0.0f, 0.0f, value9);
    word0 = load<U32>(arg1, 528);
    if (word0 != load<U32>(5438104u, 0)) goto done20;
    word0 = load<U8>(arg1, 520);
    if (!(word0 | load<U32>(arg1, 592))) goto done20;
    if (load<U32>(4643876u, 0) != 4u) goto done20;
    store<U32>(4643876u, 0, 0u);
done20:;
    store<U64>(arg2, 0, load<U64>(frame, 104));
    store<U64>(arg2, 16, load<U64>(frame, 120));
    store<U64>(arg2, 8, load<U64>(frame, 112));
    store<U8>(arg2, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 96));
    store<U64>(value3, 8, load<U64>(frame, 88));
    store<U64>(value3, 0, load<U64>(frame, 80));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 192);
}

// 原函式 2227
void browserhooks2227(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0, word1;
    U32 word2;
    frame = clientmem::pushframe(9552);
    if (load<U8>(input, 72)) {
        store<U8>(input, 72, 0u);
    }
    value2 = load<U32>(input, 16);
    word0 = value2;
    if (load<U8>(word0, 2992)) {
        store<U8>(value2, 2992, 0u);
    }
    value1 = load<U8>(value2, 0);
    if (!value1) goto branch4;
    value17 = value2 + 4u;
    value25 = value17 + (value1 << 8);
    value26 = frame + 384u;
    value27 = frame + 320u;
    value20 = frame + 308u;
    value21 = frame + 276u;
    value22 = frame + 264u;
    value16 = frame + 32u;
repeat5:;
    if (load<U8>(value17, 252)) {
        store<U8>(value17, 252, 0u);
    }
    if (load<U8>(value17, 128)) {
        store<U32>(value17, 116, 0u);
        freeblock(load<U32>(value17, 124));
        store<U8>(value17, 128, 0u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done10;
    value23 = U32(load<U8>(value17, 68));
    value3 = 0u;
    do {
        if (value3 == 118u) goto done10;
        if (!load<U8>(5721064u, 0)) {
            store<U8>(5721048u, 0, 1u);
            store<U32>(5721052u, 0, 5989544u);
            value1 = load<U32>(5989552u, 0);
            store<U32>(5721056u, 0, value1);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5721060u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5721052u);
            }
            if (value1) {
                store<U32>(value1, 8, 5721052u);
            }
            store<U32>(5989552u, 0, 5721052u);
            store<U8>(5721064u, 0, 1u);
        }
        if (!load<U8>(5721185u, 0)) {
            store<U8>(5721065u, 0, 0u);
            store<U8>(5721185u, 0, 1u);
        }
        if (load<U8>(5721048u, 0)) {
            value2 = 0u;
            store<U8>(5721048u, 0, 0u);
            value1 = 1u;
        repeat17:;
            store<U8>((value2 + 5721066u), 0u, value1);
            store<U8>(((value2 | 1u) + 5721066u), 0u, (value1 + 1u));
            value4 = value2 | 2u;
            word0 = value4;
            if (word0 != 118u) {
                store<U8>((value4 + 5721066u), 0u, (value1 + 2u));
                store<U8>(((value2 | 3u) + 5721066u), 0u, (value1 + 3u));
                value1 = value1 + 4u;
                value2 = value2 + 4u;
                goto repeat17;
            }
            store<U8>(5721065u, 0, 118u);
            value6 = 5721067u;
            do {
                value4 = U32(load<U8>(value6, 0));
                value1 = value6;
                do {
                    value2 = value1 - 1u;
                    word1 = load<U8>(value2, 0);
                    if (!beforepetal(value4, word1)) {
                        value5 = value1;
                        goto done21;
                    }
                    store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                    value5 = 5721066u;
                    value1 = value2;
                    word0 = value1;
                } while (word0 != 5721066u);
            done21:;
                store<U8>(value5, 0, value4);
                ++value6;
                word0 = value6;
            } while (word0 != 5721184u);
        }
        value1 = value3 + 5721066u;
        value11 = value3 + 1u;
        value3 = value11;
        word0 = value3;
        word0 = (((U32(load<U8>(value1, 0)) * 10u) + value23) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
    value19 = value17 + 72u;
    word0 = load<U32>(value17, 72);
    value8 = load<U32>(word0, 0);
    value10 = 0u;
repeat23:;
    value1 = load<U32>(value17, 76);
    word0 = value1;
    if (word0 == value8) {
        if (value10 == U32(load<U8>(value1, 6))) goto done26;
    }
    if (!load<U8>(5721064u, 0)) {
        store<U8>(5721048u, 0, 1u);
        store<U32>(5721052u, 0, 5989544u);
        value1 = load<U32>(5989552u, 0);
        store<U32>(5721056u, 0, value1);
        store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
        store<U32>(5721060u, 0, 0u);
        if (!load<U32>(5989548u, 0)) {
            store<U32>(5989548u, 0, 5721052u);
        }
        if (value1) {
            store<U32>(value1, 8, 5721052u);
        }
        store<U32>(5989552u, 0, 5721052u);
        store<U8>(5721064u, 0, 1u);
    }
    if (!load<U8>(5721185u, 0)) {
        store<U8>(5721065u, 0, 0u);
        store<U8>(5721185u, 0, 1u);
    }
    if (load<U8>(5721048u, 0)) {
        value2 = 0u;
        store<U8>(5721048u, 0, 0u);
        value1 = 1u;
    repeat33:;
        store<U8>((value2 + 5721066u), 0u, value1);
        store<U8>(((value2 | 1u) + 5721066u), 0u, (value1 + 1u));
        value4 = value2 | 2u;
        word0 = value4;
        if (word0 != 118u) {
            store<U8>((value4 + 5721066u), 0u, (value1 + 2u));
            store<U8>(((value2 | 3u) + 5721066u), 0u, (value1 + 3u));
            value1 = value1 + 4u;
            value2 = value2 + 4u;
            goto repeat33;
        }
        store<U8>(5721065u, 0, 118u);
        value6 = 5721067u;
        do {
            value4 = U32(load<U8>(value6, 0));
            value1 = value6;
            do {
                value2 = value1 - 1u;
                word1 = load<U8>(value2, 0);
                if (!beforepetal(value4, word1)) {
                    value5 = value1;
                    goto done37;
                }
                store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                value5 = 5721066u;
                value1 = value2;
                word0 = value1;
            } while (word0 != 5721066u);
        done37:;
            store<U8>(value5, 0, value4);
            ++value6;
            word0 = value6;
        } while (word0 != 5721184u);
    }
    value14 = (value8 + (value10 * 960u)) + 8u;
    value13 = value11 + 5721065u;
    value4 = U32(load<U8>(value13, 0));
    if (!load<U8>(5708536u, 0)) {
        value15 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value6 = load<U8>(5721065u, 0);
        word0 = value6;
        if (!word0) goto done40;
        value3 = 0u;
        value5 = 0u;
        if ((value6 - 1u) >= 3u) {
            value2 = value6 & 252u;
            do {
                store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value15), 0u, value5);
                value1 = value5 | 1u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value15), 0u, value1);
                value1 = value5 | 2u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value15), 0u, value1);
                value1 = value5 | 3u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value15), 0u, value1);
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != value2);
        }
        value1 = value6 & 3u;
        word0 = value1;
        if (!word0) goto done40;
        do {
            store<U32>(((U32(load<U8>((value5 + 5721066u), 0u)) << 2) + value15), 0u, value5);
            ++value5;
            ++value3;
            word0 = value3;
        } while (word0 != value1);
    done40:;
        store<U8>(5708536u, 0, 1u);
    }
    value1 = load<U8>(value14, 0);
    word0 = value4 < value1;
    value2 = load<U32>(((value4 << 2) + 5708060u), 0u);
    value1 = load<U32>(((value1 << 2) + 5708060u), 0u);
    word1 = value2 < value1;
    if (U32(U32(value1 == value2) ? word0 : word1) != 1u) goto done25;
    sortpetals();
    value2 = U32(load<U8>(value13, 0));
    sortpetals();
    value1 = frame + 8u;
    word1 = load<U8>(value13, 0);
    recordwriters703(value1, (word1 | (U32(load<U8>(value17, 69)) << 8)), 0u);
    owners2064((frame + 9544u), value19, value8, value10, value2, value1);
    value8 = load<U32>(frame, 9544);
    value1 = load<U32>(frame, 9548);
    word0 = indirect384(value16);
    value10 = value1 + 1u;
    if (load<U8>(value8, 7)) {
        value2 = value8;
        word1 = value2;
        if (value10 != U32(load<U8>(word1, 6))) goto done44;
        do {
            value4 = load<U32>(value2, 0);
            word0 = value4;
            if (load<U8>(word0, 7)) goto done44;
            value1 = load<U8>(value2, 4);
            word0 = value1;
            value2 = value4;
            word1 = value2;
        } while (word0 == U32(load<U8>(word1, 6)));
        value8 = value2;
        value10 = value1;
        goto done44;
    }
    value2 = (value8 + (value10 << 2)) + 2888u;
    do {
        value8 = load<U32>(value2, 0);
        value2 = value8 + 2888u;
    } while (!load<U8>(value8, 7));
    value10 = 0u;
done44:;
    value1 = value11 + 1u;
    value3 = U32(U32(value1 > 119u) ? value1 : 119u);
    do {
        value4 = value11 + 1u;
        word0 = value4;
        if (word0 > 118u) {
            value11 = value3;
            goto done24;
        }
        if (!load<U8>(5721064u, 0)) {
            store<U8>(5721048u, 0, 1u);
            store<U32>(5721052u, 0, 5989544u);
            value1 = load<U32>(5989552u, 0);
            store<U32>(5721056u, 0, value1);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5721060u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5721052u);
            }
            if (value1) {
                store<U32>(value1, 8, 5721052u);
            }
            store<U32>(5989552u, 0, 5721052u);
            store<U8>(5721064u, 0, 1u);
        }
        if (!load<U8>(5721185u, 0)) {
            store<U8>(5721065u, 0, 0u);
            store<U8>(5721185u, 0, 1u);
        }
        if (load<U8>(5721048u, 0)) {
            value2 = 0u;
            store<U8>(5721048u, 0, 0u);
            value1 = 1u;
        repeat55:;
            store<U8>((value2 + 5721066u), 0u, value1);
            store<U8>(((value2 | 1u) + 5721066u), 0u, (value1 + 1u));
            value5 = value2 | 2u;
            word0 = value5;
            if (word0 != 118u) {
                store<U8>((value5 + 5721066u), 0u, (value1 + 2u));
                store<U8>(((value2 | 3u) + 5721066u), 0u, (value1 + 3u));
                value1 = value1 + 4u;
                value2 = value2 + 4u;
                goto repeat55;
            }
            store<U8>(5721065u, 0, 118u);
            value6 = 5721067u;
            do {
                value13 = U32(load<U8>(value6, 0));
                value1 = value6;
                do {
                    value2 = value1 - 1u;
                    word1 = load<U8>(value2, 0);
                    if (!beforepetal(value13, word1)) {
                        value5 = value1;
                        goto done59;
                    }
                    store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                    value5 = 5721066u;
                    value1 = value2;
                    word0 = value1;
                } while (word0 != 5721066u);
            done59:;
                store<U8>(value5, 0, value13);
                ++value6;
                word0 = value6;
            } while (word0 != 5721184u);
        }
        value1 = value11 + 5721066u;
        value11 = value4;
        word0 = (((U32(load<U8>(value1, 0)) * 10u) + value23) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
    goto done24;
done26:;
    do {
        value8 = load<U32>(value17, 76);
        value5 = U32(load<U8>(value8, 6));
        sortpetals();
        value4 = value11 + 5721065u;
        value2 = U32(load<U8>(value4, 0));
        sortpetals();
        value1 = frame + 8u;
        word1 = load<U8>(value4, 0);
        recordwriters703(value1, (word1 | (U32(load<U8>(value17, 69)) << 8)), 0u);
        owners2064((frame + 9544u), value19, value8, value5, value2, value1);
        word0 = indirect384(value16);
        value1 = value11 + 1u;
        value4 = U32(value1 > 119u) ? value1 : 119u;
        value8 = value4 - 1u;
        value3 = value11;
        do {
            if (value3 == value8) {
                value11 = value4;
                goto done63;
            }
            if (!load<U8>(5721064u, 0)) {
                store<U8>(5721048u, 0, 1u);
                store<U32>(5721052u, 0, 5989544u);
                value1 = load<U32>(5989552u, 0);
                store<U32>(5721056u, 0, value1);
                store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
                store<U32>(5721060u, 0, 0u);
                if (!load<U32>(5989548u, 0)) {
                    store<U32>(5989548u, 0, 5721052u);
                }
                if (value1) {
                    store<U32>(value1, 8, 5721052u);
                }
                store<U32>(5989552u, 0, 5721052u);
                store<U8>(5721064u, 0, 1u);
            }
            if (!load<U8>(5721185u, 0)) {
                store<U8>(5721065u, 0, 0u);
                store<U8>(5721185u, 0, 1u);
            }
            if (load<U8>(5721048u, 0)) {
                value2 = 0u;
                store<U8>(5721048u, 0, 0u);
                value1 = 1u;
            repeat70:;
                store<U8>((value2 + 5721066u), 0u, value1);
                store<U8>(((value2 | 1u) + 5721066u), 0u, (value1 + 1u));
                value5 = value2 | 2u;
                word0 = value5;
                if (word0 != 118u) {
                    store<U8>((value5 + 5721066u), 0u, (value1 + 2u));
                    store<U8>(((value2 | 3u) + 5721066u), 0u, (value1 + 3u));
                    value1 = value1 + 4u;
                    value2 = value2 + 4u;
                    goto repeat70;
                }
                store<U8>(5721065u, 0, 118u);
                value6 = 5721067u;
                do {
                    value11 = U32(load<U8>(value6, 0));
                    value1 = value6;
                    do {
                        value2 = value1 - 1u;
                        word1 = load<U8>(value2, 0);
                        if (!beforepetal(value11, word1)) {
                            value5 = value1;
                            goto done74;
                        }
                        store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                        value5 = 5721066u;
                        value1 = value2;
                        word0 = value1;
                    } while (word0 != 5721066u);
                done74:;
                    store<U8>(value5, 0, value11);
                    ++value6;
                    word0 = value6;
                } while (word0 != 5721184u);
            }
            value1 = value3 + 5721066u;
            value11 = value3 + 1u;
            value3 = value11;
            word0 = value3;
            word0 = (((U32(load<U8>(value1, 0)) * 10u) + value23) << 2) + 5650824u;
        } while (!load<U32>(word0, 0));
    done63:;
    } while (value11 != 119u);
    goto done10;
done25:;
    sortpetals();
    value5 = U32(load<U8>(value13, 0));
    if (!load<U8>(5708536u, 0)) {
        value13 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value3 = load<U8>(5721065u, 0);
        word0 = value3;
        if (!word0) goto done77;
        value6 = 0u;
        value4 = 0u;
        if ((value3 - 1u) >= 3u) {
            value2 = value3 & 252u;
            do {
                store<U32>(((U32(load<U8>((value4 + 5721066u), 0u)) << 2) + value13), 0u, value4);
                value1 = value4 | 1u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value13), 0u, value1);
                value1 = value4 | 2u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value13), 0u, value1);
                value1 = value4 | 3u;
                store<U32>(((U32(load<U8>((value1 + 5721066u), 0u)) << 2) + value13), 0u, value1);
                value4 = value4 + 4u;
                word0 = value4;
            } while (word0 != value2);
        }
        value1 = value3 & 3u;
        word0 = value1;
        if (!word0) goto done77;
        do {
            store<U32>(((U32(load<U8>((value4 + 5721066u), 0u)) << 2) + value13), 0u, value4);
            ++value4;
            ++value6;
            word0 = value6;
        } while (word0 != value1);
    done77:;
        store<U8>(5708536u, 0, 1u);
    }
    value28 = U32(load<U8>(value8, 7));
    value1 = load<U8>(value14, 0);
    word0 = value1;
    value2 = load<U32>(((value1 << 2) + 5708060u), 0u);
    value1 = load<U32>(((value5 << 2) + 5708060u), 0u);
    word1 = value2 < value1;
    if (!(U32(U32(value1 == value2) ? U32(word0 < value5) : word1) == 1u)) goto branch84;
    if (value28) {
        value24 = value8 + 6u;
        value6 = U32(load<U8>(value24, 0));
        value4 = value10 + 1u;
        goto done85;
    }
    value8 = load<U32>(((value8 + (value10 << 2)) + 2888u), 0u);
    word0 = value8;
    if (!load<U8>(word0, 7)) {
        do {
            word0 = (value8 + (U32(load<U8>(value8, 6)) << 2)) + 2888u;
            value8 = load<U32>(word0, 0);
            word0 = value8;
        } while (!load<U8>(word0, 7));
    }
    value24 = value8 + 6u;
    value4 = U32(load<U8>(value24, 0));
    value1 = indirect384((value14 + 32u));
    value10 = value4 - 1u;
    value2 = value8 + (value10 * 960u);
    store<U8>(value14, 0, U32(load<U8>(value2, 8)));
    store<U16>(value14, 8, U32(load<U16>(value2, 16)));
    store<U8>(value1, 2, U32(load<U8>(value2, 42)));
    store<U16>(value1, 0, U32(load<U16>(value2, 40)));
    store<U32>((recordwriters367((value14 + 40u), (value2 + 48u))), 0u, 4428252u);
    store<U16>(value14, 668, U32(load<U16>(value2, 676)));
    recordwriters432((value14 + 672u), (value2 + 680u));
    store<F64>(value14, 952, load<F64>(value2, 960));
    value6 = U32(load<U8>(value8, 6));
    if (load<U8>(value8, 7)) {
        value4 = value10 + 1u;
        goto done85;
    }
    if (value4 >= (value6 & 255u)) goto done85;
    value3 = value8 + 2888u;
    value2 = value4;
    do {
        value1 = value2 + 1u;
        value5 = load<U32>((value3 + (value1 << 2)), 0u);
        store<U32>((value3 + (value2 << 2)), 0u, value5);
        store<U8>(value5, 4, value2);
        value6 = load<U8>(value8, 6);
        word0 = value6;
        value2 = value1;
        word1 = value2;
    } while (word0 > word1);
done85:;
    value2 = value8 + 8u;
    word0 = value2;
    value1 = value6 & 255u;
    word1 = value1;
    if (!(word1 != value4)) goto branch91;
    value13 = value2 + (value1 * 960u);
    value9 = value2 + (value4 * 960u);
    value3 = value2 + (value10 * 960u);
repeat92:;
    value6 = load<U32>(value3, 924);
    value1 = load<U32>(value3, 916);
    if (value1) {
        value5 = value6 + (value1 * 240u);
    repeat95:;
        value12 = load<U32>(value6, 228);
        word1 = value12;
        if (word1 != 4294967295u) {
            value2 = load<U32>(value6, 200);
            if (value2) {
                store<U32>(value2, 196, load<U32>(value6, 196));
                goto done97;
            }
            if (load<U32>(clientmem::activehead, 0) != value6) goto done97;
            store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
        done97:;
            value1 = load<U32>(value6, 196);
            if (value1) {
                store<U32>(value1, 200, value2);
            }
            store<U64>(value6, 196, 0ull);
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            value1 = clientstate::commandcapacity::get();
            word1 = value1;
            value14 = clientstate::commandbytes::get();
            value18 = value14 + 1u;
            if (word1 >= value18) {
                value1 = clientstate::commanddata::get();
                goto done101;
            }
            value1 = value1 ? (value1 << 1) : 64u;
            do {
                value2 = value1;
                value1 = value2 << 1;
            } while (value2 < value18);
            value15 = clientstate::commanddata::get();
            value1 = allocblock(value2);
            value4 = copymemory(value1, value15, value14);
            freeblock(value15);
            clientstate::commanddata::set(value4);
            clientstate::commandcapacity::set(value2);
        done101:;
            store<U8>((value1 + value14), 0u, 1u);
            clientstate::commandbytes::set(value18);
            if (clientstate::commandpending::get()) {
                clientstate::commandpending::set(0u);
            }
            value1 = clientstate::commandcapacity::get();
            word1 = value1;
            value14 = value14 + 5u;
            if (word1 >= value14) {
                value1 = clientstate::commanddata::get();
                goto done105;
            }
            value1 = value1 ? (value1 << 1) : 64u;
            do {
                value2 = value1;
                value1 = value2 << 1;
            } while (value2 < value14);
            value15 = clientstate::commanddata::get();
            value1 = allocblock(value2);
            value4 = copymemory(value1, value15, value18);
            freeblock(value15);
            clientstate::commanddata::set(value4);
            clientstate::commandcapacity::set(value2);
        done105:;
            store<U32>((value1 + value18), 0u, value12);
            clientstate::commandbytes::set(value14);
            value1 = clientstate::canvasfreecapacity::get();
            word1 = value1;
            value18 = clientstate::canvasfreecount::get();
            value14 = value18 + 1u;
            if (word1 >= value14) {
                value1 = clientstate::canvasfreeids::get();
                goto done108;
            }
            value1 = value1 ? (value1 << 1) : 16u;
            do {
                value2 = value1;
                value1 = value2 << 1;
            } while (value2 < value14);
            value15 = clientstate::canvasfreeids::get();
            value1 = allocblock((value2 << 2));
            value4 = copymemory(value1, value15, (value18 << 2));
            freeblock(value15);
            clientstate::canvasfreeids::set(value4);
            clientstate::canvasfreecapacity::set(value2);
        done108:;
            store<U32>((value1 + (value18 << 2)), 0u, value12);
            clientstate::canvasfreecount::set(value14);
            store<U32>(value6, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(value6, 196)) goto done111;
        if (load<U32>(value6, 200)) goto done111;
        if (load<U32>(clientmem::activehead, 0) == value6) goto done111;
        value6 = value6 + 240u;
        word1 = value6;
        if (!(word1 == value5)) {
            goto repeat95;
        done111:;
            abortapp();
            __builtin_trap();
        }
        value6 = load<U32>(value3, 924);
    }
    store<U32>(value3, 916, 0u);
    freeblock(value6);
    value1 = load<U32>(value3, 880);
    store<U32>(value3, 880, 0u);
    if (value1) {
        word1 = value1;
        word2 = load<U32>(value1, 0);
        word2 = load<U32>(word2, 4);
        reinterpret_cast<void(*)(U32)>(word2)(word1);
    }
    textview{value3, 848}.release();
    textview{value3, 796}.release();
    textview{value3, 736}.release();
    value18 = value3 + 704u;
    value4 = load<U32>(value18, 0);
    if (value4) {
        store<U32>(value4, 0, (load<U32>(value4, 0) - 1u));
        value1 = load<U32>(value3, 712);
        value2 = load<U32>(value3, 708);
        if (value2) {
            store<U32>(value2, 8, value1);
            value1 = load<U32>(value3, 712);
            goto done117;
        }
        store<U32>(value4, 4, value1);
    done117:;
        store<U32>((value1 ? (value1 + 4u) : (value4 + 8u)), 0u, value2);
        store<U32>(value3, 712, 0u);
        store<U64>(value3, 704, 0ull);
    }
    value12 = value3 + 40u;
    store<U32>(value12, 0, 443412u);
    if (value12 == load<U32>(5438088u, 0)) {
        store<U32>(5438088u, 0, 0u);
    }
    if (value12 == load<U32>(5438096u, 0)) {
        store<U32>(5438096u, 0, 0u);
    }
    if (value12 == load<U32>(5438100u, 0)) {
        store<U32>(5438100u, 0, 0u);
    }
    if (value12 == load<U32>(5438092u, 0)) {
        store<U32>(5438092u, 0, 0u);
    }
    value4 = load<U32>(5438124u, 0);
    word1 = value4;
    if (!word1) goto done123;
    value1 = load<U32>(5438132u, 0);
    value5 = value1 + (value4 << 2);
    do {
        if (value12 == load<U32>(value1, 0)) {
            value2 = value1 + 4u;
            word2 = value2;
            if (value5 != word2) {
                word1 = buffers447(value1, value2, (((value5 - value1) - 4u) & 4294967292u));
            }
            store<U32>(5438124u, 0, (value4 - 1u));
            goto done123;
        }
        value1 = value1 + 4u;
        word1 = value1;
    } while (word1 != value5);
done123:;
    value4 = load<U32>(5438136u, 0);
    word1 = value4;
    if (!word1) goto done127;
    value1 = load<U32>(5438144u, 0);
    value5 = value1 + (value4 << 2);
    do {
        if (value12 == load<U32>(value1, 0)) {
            value2 = value1 + 4u;
            word2 = value2;
            if (value5 != word2) {
                word1 = buffers447(value1, value2, (((value5 - value1) - 4u) & 4294967292u));
            }
            store<U32>(5438136u, 0, (value4 - 1u));
            goto done127;
        }
        value1 = value1 + 4u;
        word1 = value1;
    } while (word1 != value5);
done127:;
    value2 = load<U32>(5438160u, 0);
    word1 = value2;
    if (!word1) goto done131;
    value1 = load<U32>(5438168u, 0);
    value5 = value1 ? value1 : 5438176u;
    value1 = value5;
    word1 = value1;
    value4 = value2 * 48u;
    value2 = value4 - 48u;
    word1 = value2;
    if (!(udiv(word1, 48u) & 1u)) {
        if (value12 == load<U32>(value5, 28)) {
            store<U32>(value5, 28, 0u);
        }
        if (value12 == load<U32>(value5, 32)) {
            store<U32>(value5, 32, 0u);
        }
        value1 = value5 + 48u;
    }
    if (value2 < 48u) goto done131;
    value2 = value4 + value5;
    do {
        if (value12 == load<U32>(value1, 28)) {
            store<U32>(value1, 28, 0u);
        }
        if (value12 == load<U32>(value1, 32)) {
            store<U32>(value1, 32, 0u);
        }
        if (value12 == load<U32>(value1, 76)) {
            store<U32>(value1, 76, 0u);
        }
        if (value12 == load<U32>(value1, 80)) {
            store<U32>(value1, 80, 0u);
        }
        value1 = value1 + 96u;
        word1 = value1;
    } while (word1 != value2);
done131:;
    freeblock(load<U32>(value3, 616));
    store<U64>(value3, 608, 0ull);
    store<U32>(value3, 616, 0u);
    freeblock(load<U32>(value3, 560));
    store<U64>(value3, 552, 0ull);
    store<U32>(value3, 560, 0u);
    freeblock(load<U32>(value3, 504));
    store<U64>(value3, 496, 0ull);
    store<U32>(value3, 504, 0u);
    if (!load<U8>(value3, 472)) goto done140;
    value14 = load<U32>(value3, 468);
    word1 = value14;
    if (word1 == 4294967295u) goto done140;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word1 = value1;
    value6 = clientstate::commandbytes::get();
    value15 = value6 + 1u;
    if (word1 >= value15) {
        value4 = clientstate::commanddata::get();
        goto done142;
    }
    value4 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value4;
        value4 = value1 << 1;
    } while (value1 < value15);
    value5 = clientstate::commanddata::get();
    value4 = allocblock(value1);
    value2 = copymemory(value4, value5, value6);
    freeblock(value5);
    clientstate::commanddata::set(value2);
    clientstate::commandcapacity::set(value1);
done142:;
    store<U8>((value4 + value6), 0u, 62u);
    clientstate::commandbytes::set(value15);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word1 = value1;
    value6 = value6 + 5u;
    word2 = value6;
    if (word1 >= word2) {
        value4 = clientstate::commanddata::get();
        goto done146;
    }
    value4 = value1 ? (value1 << 1) : 64u;
    do {
        value1 = value4;
        value4 = value1 << 1;
    } while (value1 < value6);
    value5 = clientstate::commanddata::get();
    value4 = allocblock(value1);
    value2 = copymemory(value4, value5, value15);
    freeblock(value5);
    clientstate::commanddata::set(value2);
    clientstate::commandcapacity::set(value1);
done146:;
    store<U32>((value4 + value15), 0u, value14);
    clientstate::commandbytes::set(value6);
    value1 = clientstate::pathfreecapacity::get();
    word1 = value1;
    value15 = clientstate::pathfreecount::get();
    value6 = value15 + 1u;
    word2 = value6;
    if (word1 >= word2) {
        value4 = clientstate::pathfreeids::get();
        goto done149;
    }
    value4 = value1 ? (value1 << 1) : 16u;
    do {
        value1 = value4;
        value4 = value1 << 1;
    } while (value1 < value6);
    value5 = clientstate::pathfreeids::get();
    value4 = allocblock((value1 << 2));
    value2 = copymemory(value4, value5, (value15 << 2));
    freeblock(value5);
    clientstate::pathfreeids::set(value2);
    clientstate::pathfreecapacity::set(value1);
done149:;
    store<U32>((value4 + (value15 << 2)), 0u, value14);
    clientstate::pathfreecount::set(value6);
    store<U32>(value3, 468, 4294967295u);
done140:;
    if (!load<U8>(value3, 464)) goto done152;
    value2 = load<U32>(value3, 456);
    word1 = value2;
    if (!word1) goto done152;
    value1 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value1 - 1u));
    if (value1 != 1u) goto done152;
    indirect371((value2 + 4u));
    freeblock(value2);
done152:;
    if (!(U32(load<U8>(value3, 432)) & 1u)) goto done153;
    value1 = load<U32>(value3, 424);
    word1 = value1;
    if (!word1) goto done153;
    freeblock(value1);
done153:;
    if (!(U32(load<U8>(value3, 356)) & 1u)) goto done154;
    value1 = load<U32>(value3, 348);
    word1 = value1;
    if (!word1) goto done154;
    freeblock(value1);
done154:;
    value2 = value3 + 48u;
    if (!(U32(load<U8>(value3, 312)) & 1u)) goto done155;
    value1 = load<U32>(value3, 304);
    word1 = value1;
    if (!word1) goto done155;
    freeblock(value1);
done155:;
    store<U8>(value3, 0, U32(load<U8>(value9, 0)));
    store<U16>(value3, 8, U32(load<U16>(value9, 8)));
    store<U8>(value3, 34, U32(load<U8>(value9, 34)));
    store<U16>(value3, 32, U32(load<U16>(value9, 32)));
    store<U32>(value3, 40, 443412u);
    store<U8>(frame, 414, 0u);
    store<U32>(frame, 384, value27);
    store<U32>(frame, 308, value21);
    store<U16>(frame, 412, 0u);
    store<U32>(frame, 408, 4294967295u);
    store<U16>(frame, 396, 0u);
    store<U64>(frame, 388, 137438953472ull);
    store<U64>(frame, 312, 274877906944ull);
    store<U64>(frame, 268, 274877906944ull);
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 428, 0u);
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 416, 0u);
    store<U64>(frame, 400, 4ull);
    store<U32>(frame, 264, (frame + 8u));
    store<U64>(value3, 308, 274877906944ull);
    value1 = value3 + 304u;
    store<U32>(value1, 0, value2);
    store<U32>(value3, 44, 1065353216u);
    word1 = browserhooks502(value1, value22);
    store<U64>(value3, 352, 274877906944ull);
    value1 = value3 + 348u;
    store<U32>(value1, 0, (value3 + 316u));
    word1 = browserhooks501(value1, value20);
    store<U64>(value3, 428, 137438953472ull);
    value1 = value3 + 424u;
    store<U32>(value1, 0, (value3 + 360u));
    word1 = browserhooks500(value1, value26);
    store<U32>(value3, 451, load<U32>(frame, 411));
    store<U64>(value3, 444, load<U64>(frame, 404));
    store<U64>(value3, 436, load<U64>(frame, 396));
    store<U8>(value3, 464, 0u);
    store<U8>(value3, 456, 0u);
    value2 = load<U8>(frame, 424);
    if (value2) {
        value1 = load<U32>(frame, 416);
        store<U32>(frame, 416, 0u);
        store<U32>(value3, 456, value1);
        value1 = U32(load<U16>(frame, 420));
        store<U8>(value3, 464, 1u);
        store<U16>(value3, 460, value1);
    }
    store<U8>(value3, 472, 0u);
    store<U8>(value3, 468, 0u);
    if (load<U8>(frame, 432)) {
        store<U32>(value3, 468, load<U32>(frame, 428));
        store<U32>(frame, 428, 4294967295u);
        store<U8>(value3, 472, 1u);
    }
    if (!value2) goto done158;
    value2 = load<U32>(frame, 416);
    word1 = value2;
    if (!word1) goto done158;
    value1 = load<U32>(value2, 0);
    store<U32>(value2, 0, (value1 - 1u));
    if (value1 != 1u) goto done158;
    indirect371((value2 + 4u));
    freeblock(value2);
done158:;
    if (!(U32(load<U8>(frame, 392)) & 1u)) goto done159;
    value1 = load<U32>(frame, 384);
    word1 = value1;
    if (!word1) goto done159;
    freeblock(value1);
done159:;
    if (!(U32(load<U8>(frame, 316)) & 1u)) goto done160;
    value1 = load<U32>(frame, 308);
    word1 = value1;
    if (!word1) goto done160;
    freeblock(value1);
done160:;
    value6 = value9 + 40u;
    if (!(U32(load<U8>(frame, 272)) & 1u)) goto done161;
    value1 = load<U32>(frame, 264);
    word1 = value1;
    if (!word1) goto done161;
    freeblock(value1);
done161:;
    store<U32>(value3, 616, 0u);
    store<U64>(value3, 608, 0ull);
    store<U32>(value3, 560, 0u);
    store<U64>(value3, 552, 0ull);
    store<U32>(value3, 504, 0u);
    store<U64>(value3, 496, 0ull);
    store<U32>(value3, 479, 0u);
    store<U32>(value3, 476, 0u);
    store<U32>(value3, 664, 0u);
    store<U32>(value3, 488, 4294967295u);
    store<U8>(value3, 485, 0u);
    store<U16>(value3, 483, 257u);
    if (value6 == load<U32>(5438088u, 0)) {
        store<U32>(5438088u, 0, value12);
    }
    if (value6 == load<U32>(5438096u, 0)) {
        store<U32>(5438096u, 0, value12);
    }
    if (value6 == load<U32>(5438100u, 0)) {
        store<U32>(5438100u, 0, value12);
    }
    if (value6 == load<U32>(5438092u, 0)) {
        store<U32>(5438092u, 0, value12);
    }
    value2 = load<U32>(5438124u, 0);
    word1 = value2;
    if (!word1) goto done166;
    value1 = load<U32>(5438132u, 0);
    value2 = value1 + (value2 << 2);
    do {
        if (value6 == load<U32>(value1, 0)) {
            store<U32>(value1, 0, value12);
            goto done166;
        }
        value1 = value1 + 4u;
        word1 = value1;
    } while (word1 != value2);
done166:;
    value2 = load<U32>(5438136u, 0);
    word1 = value2;
    if (!word1) goto done169;
    value1 = load<U32>(5438144u, 0);
    value2 = value1 + (value2 << 2);
    do {
        if (value6 == load<U32>(value1, 0)) {
            store<U32>(value1, 0, value12);
            goto done169;
        }
        value1 = value1 + 4u;
        word1 = value1;
    } while (word1 != value2);
done169:;
    value2 = load<U32>(5438160u, 0);
    word1 = value2;
    if (!word1) goto done172;
    value1 = load<U32>(5438168u, 0);
    value5 = value1 ? value1 : 5438176u;
    value1 = value5;
    word1 = value1;
    value4 = value2 * 48u;
    value2 = value4 - 48u;
    word1 = value2;
    if (!(udiv(word1, 48u) & 1u)) {
        if (value6 == load<U32>(value5, 28)) {
            store<U32>(value5, 28, value12);
        }
        if (value6 == load<U32>(value5, 32)) {
            store<U32>(value5, 32, value12);
        }
        value1 = value5 + 48u;
    }
    if (value2 < 48u) goto done172;
    value2 = value4 + value5;
    do {
        if (value6 == load<U32>(value1, 28)) {
            store<U32>(value1, 28, value12);
        }
        if (value6 == load<U32>(value1, 32)) {
            store<U32>(value1, 32, value12);
        }
        if (value6 == load<U32>(value1, 76)) {
            store<U32>(value1, 76, value12);
        }
        if (value6 == load<U32>(value1, 80)) {
            store<U32>(value1, 80, value12);
        }
        value1 = value1 + 96u;
        word1 = value1;
    } while (word1 != value2);
done172:;
    owners1258(value12, value6);
    store<U32>(value3, 40, 4428252u);
    store<U16>(value3, 668, U32(load<U16>(value9, 668)));
    store<U64>(value3, 672, load<U64>(value9, 672));
    store<U64>(value3, 680, load<U64>(value9, 680));
    store<U64>(value3, 688, load<U64>(value9, 688));
    store<U32>(value3, 696, load<U32>(value9, 696));
    value1 = U32(load<U8>(value9, 700));
    store<U32>(value3, 712, 0u);
    store<U64>(value3, 704, 0ull);
    store<U8>(value3, 700, value1);
    value4 = value9 + 704u;
    value5 = load<U32>(value4, 0);
    store<U32>(value3, 704, value5);
    value2 = load<U32>(value9, 712);
    store<U32>(value3, 712, value2);
    value1 = load<U32>(value9, 708);
    store<U32>(value3, 708, value1);
    if (value2) {
        store<U32>(value2, 4, value18);
        value1 = load<U32>(value3, 708);
    }
    if (value1) {
        store<U32>(value1, 8, value18);
    }
    if (!value5) goto done183;
    if (value4 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value18);
    }
    if (load<U32>(value5, 8) != value4) goto done183;
    store<U32>(value5, 8, value18);
done183:;
    store<U32>(value9, 712, 0u);
    store<U64>(value9, 704, 0ull);
    store<U8>(value3, 732, U32(load<U8>(value9, 732)));
    store<U64>(value3, 724, load<U64>(value9, 724));
    store<U64>(value3, 716, load<U64>(value9, 716));
    store<U32>(value3, 744, load<U32>(value9, 744));
    store<U64>(value3, 736, load<U64>(value9, 736));
    store<U32>(value9, 744, 0u);
    store<U64>(value9, 736, 0ull);
    store<U64>(value3, 756, load<U64>(value9, 756));
    store<U64>(value3, 748, load<U64>(value9, 748));
    store<U64>(value3, 764, load<U64>(value9, 764));
    store<U32>(value3, 772, load<U32>(value9, 772));
    store<U64>(value3, 776, load<U64>(value9, 776));
    store<U64>(value3, 784, load<U64>(value9, 784));
    store<U8>(value3, 792, U32(load<U8>(value9, 792)));
    store<U64>(value3, 796, load<U64>(value9, 796));
    store<U32>(value3, 804, load<U32>(value9, 804));
    store<U32>(value9, 804, 0u);
    store<U64>(value9, 796, 0ull);
    store<U64>(value3, 816, load<U64>(value9, 816));
    store<U64>(value3, 808, load<U64>(value9, 808));
    store<F32>(value3, 824, load<F32>(value9, 824));
    store<U8>(value3, 844, U32(load<U8>(value9, 844)));
    store<U64>(value3, 836, load<U64>(value9, 836));
    store<U64>(value3, 828, load<U64>(value9, 828));
    store<U32>(value3, 856, load<U32>(value9, 856));
    store<U64>(value3, 848, load<U64>(value9, 848));
    store<U64>(value9, 848, 0ull);
    store<U32>(value9, 856, 0u);
    store<U64>(value3, 868, load<U64>(value9, 868));
    store<U64>(value3, 860, load<U64>(value9, 860));
    store<F32>(value3, 876, load<F32>(value9, 876));
    value1 = load<U32>(value9, 880);
    store<U32>(value9, 880, 0u);
    store<U32>(value3, 880, value1);
    store<U64>(value3, 884, load<U64>(value9, 884));
    store<U64>(value3, 892, load<U64>(value9, 892));
    store<U64>(value3, 900, load<U64>(value9, 900));
    store<U64>(value3, 905, load<U64>(value9, 905));
    store<U32>(value3, 924, 0u);
    store<U64>(value3, 916, 0ull);
    store<U32>(value3, 916, load<U32>(value9, 916));
    store<U32>(value3, 920, load<U32>(value9, 920));
    store<U32>(value3, 924, load<U32>(value9, 924));
    store<U32>(value9, 924, 0u);
    store<U64>(value9, 916, 0ull);
    store<U16>(value3, 944, U32(load<U16>(value9, 944)));
    store<U64>(value3, 936, load<U64>(value9, 936));
    store<U64>(value3, 928, load<U64>(value9, 928));
    store<F64>(value3, 952, load<F64>(value9, 952));
    value3 = value3 + 960u;
    value9 = value9 + 960u;
    word1 = value9;
    if (word1 != value13) goto repeat92;
    word1 = load<U8>(value24, 0);
    goto done91;
branch91:;
    word1 = value4;
done91:;
    word0 = indirect384(((word0 + (word1 * 960u)) - 928u));
    store<U8>(value24, 0, (U32(load<U8>(value24, 0)) - 1u));
    store<U32>(value17, 80, (load<U32>(value17, 80) - 1u));
    value3 = 1u;
    value6 = value10;
    value2 = value8;
    word0 = value2;
    if (word0 == load<U32>(value17, 72)) goto done83;
    do {
        if (load<U8>(value2, 6)) goto done82;
        value4 = load<U32>(value2, 0);
        value5 = load<U8>(value2, 4);
        if (value5) {
            value1 = load<U32>((((value5 << 2) + value4) + 2884u), 0u);
            value13 = load<U8>(value1, 6);
            word0 = value13;
            if (word0 > 2u) goto done190;
            owners2063(value19, value1, value2);
            value6 = (value6 + value13) + 1u;
            goto done186;
        }
        value5 = 0u;
        if (!(load<U8>(value4, 6))) {
            goto done187;
        done190:;
            if (value5 >= U32(load<U8>(value4, 6))) goto done188;
        }
        value5 = load<U32>((((value5 << 2) + value4) + 2892u), 0u);
        value1 = load<U8>(value5, 6);
        word0 = value1;
        if (word0 <= 2u) {
            owners2063(value19, value2, value5);
            value1 = value2;
            goto done186;
        }
        value4 = value1 - 1u;
        value1 = value1 >> 1;
        recordwriters2062(value2, U32(U32(S32(value1) > S32(value4)) ? value4 : value1), value5);
        goto done187;
    done188:;
        word0 = value1;
        value4 = value13 - 1u;
        value1 = value13 >> 1;
        value1 = U32(S32(value1) > S32(value4)) ? value4 : value1;
        recordwriters2061(word0, value1, value2);
        value6 = value1 + value6;
    done187:;
        value1 = value3 & 1u;
        value8 = value1 ? value2 : value8;
        value10 = value1 ? value6 : value10;
        goto done82;
    done186:;
        value2 = value3 & 1u;
        value8 = value2 ? value1 : value8;
        value10 = value2 ? value6 : value10;
        value6 = U32(load<U8>(value1, 4));
        value3 = 0u;
        value2 = load<U32>(value1, 0);
        word0 = value2;
    } while (word0 != load<U32>(value19, 0));
    goto done83;
branch84:;
    value4 = value10 + 1u;
    if (value28) {
        value2 = value8;
        word1 = value2;
        if (value4 != U32(load<U8>(word1, 6))) goto done194;
        do {
            value3 = load<U32>(value2, 0);
            word0 = value3;
            if (load<U8>(word0, 7)) goto done194;
            value1 = value2;
            value2 = value3;
            value10 = load<U8>(value1, 4);
            word0 = value10;
        } while (word0 == U32(load<U8>(value3, 6)));
        goto done193;
    }
    value2 = (value8 + (value4 << 2)) + 2888u;
    do {
        value3 = load<U32>(value2, 0);
        value2 = value3 + 2888u;
    } while (!load<U8>(value3, 7));
    value10 = 0u;
    goto done193;
done194:;
    value3 = value8;
    value10 = value4;
done193:;
    value1 = value11 + 1u;
    value8 = U32(U32(value1 > 119u) ? value1 : 119u);
    do {
        value4 = value11 + 1u;
        word0 = value4;
        if (word0 > 118u) {
            value11 = value8;
            goto done199;
        }
        if (!load<U8>(5721064u, 0)) {
            store<U8>(5721048u, 0, 1u);
            store<U32>(5721052u, 0, 5989544u);
            value1 = load<U32>(5989552u, 0);
            store<U32>(5721056u, 0, value1);
            store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
            store<U32>(5721060u, 0, 0u);
            if (!load<U32>(5989548u, 0)) {
                store<U32>(5989548u, 0, 5721052u);
            }
            if (value1) {
                store<U32>(value1, 8, 5721052u);
            }
            store<U32>(5989552u, 0, 5721052u);
            store<U8>(5721064u, 0, 1u);
        }
        if (!load<U8>(5721185u, 0)) {
            store<U8>(5721065u, 0, 0u);
            store<U8>(5721185u, 0, 1u);
        }
        if (load<U8>(5721048u, 0)) {
            value2 = 0u;
            store<U8>(5721048u, 0, 0u);
            value1 = 1u;
        repeat206:;
            store<U8>((value2 + 5721066u), 0u, value1);
            store<U8>(((value2 | 1u) + 5721066u), 0u, (value1 + 1u));
            value5 = value2 | 2u;
            word0 = value5;
            if (word0 != 118u) {
                store<U8>((value5 + 5721066u), 0u, (value1 + 2u));
                store<U8>(((value2 | 3u) + 5721066u), 0u, (value1 + 3u));
                value1 = value1 + 4u;
                value2 = value2 + 4u;
                goto repeat206;
            }
            store<U8>(5721065u, 0, 118u);
            value6 = 5721067u;
            do {
                value13 = U32(load<U8>(value6, 0));
                value1 = value6;
                do {
                    value2 = value1 - 1u;
                    word1 = load<U8>(value2, 0);
                    if (!beforepetal(value13, word1)) {
                        value5 = value1;
                        goto done210;
                    }
                    store<U8>(value1, 0, U32(load<U8>(value2, 0)));
                    value5 = 5721066u;
                    value1 = value2;
                    word0 = value1;
                } while (word0 != 5721066u);
            done210:;
                store<U8>(value5, 0, value13);
                ++value6;
                word0 = value6;
            } while (word0 != 5721184u);
        }
        value1 = value11 + 5721066u;
        value11 = value4;
        word0 = (((U32(load<U8>(value1, 0)) * 10u) + value23) << 2) + 5650824u;
    } while (!load<U32>(word0, 0));
done199:;
    value8 = value3;
    goto done24;
done83:;
    if (load<U8>(value2, 6)) goto done212;
    if (load<U8>(value2, 7)) {
        freeblock(value2);
        store<U32>(value17, 76, 4521304u);
        store<U32>(value17, 72, 4521304u);
        goto done212;
    }
    value4 = load<U32>(value2, 2888);
    word1 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(word1, 0));
    value5 = load<U32>(value19, 0);
    word0 = value5;
    if (load<U8>(word0, 6)) {
        value1 = value5 + 8u;
        value2 = 0u;
        do {
            word0 = indirect384(((value1 + (value2 * 960u)) + 32u));
            ++value2;
            word0 = value2;
        } while (word0 < U32(load<U8>(value5, 6)));
    }
    freeblock(value5);
    store<U32>(value19, 0, value4);
done212:;
    if (load<U32>(value17, 80)) goto done82;
    value2 = load<U32>(value17, 76);
    value4 = U32(load<U8>(value2, 6));
    goto done81;
done82:;
    if (value10 != U32(load<U8>(value8, 6))) goto done216;
    value1 = value8;
    word0 = value1;
    if (load<U8>(word0, 7)) {
        do {
            value2 = load<U32>(value1, 0);
            word0 = value2;
            if (load<U8>(word0, 7)) goto done216;
            value4 = load<U8>(value1, 4);
            word0 = value4;
            value1 = value2;
            word1 = value1;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done81;
    }
    value1 = (value8 + (value10 << 2)) + 2888u;
    do {
        value2 = load<U32>(value1, 0);
        value1 = value2 + 2888u;
    } while (!load<U8>(value2, 7));
    value4 = 0u;
    goto done81;
done216:;
    value4 = value10;
    value2 = value8;
done81:;
    if (value28) {
        value8 = value2;
        value10 = value4;
        goto done24;
    }
    ++value4;
    if (load<U8>(value2, 7)) {
        value1 = value2;
        word1 = value1;
        if (value4 != U32(load<U8>(word1, 6))) goto done221;
        do {
            value8 = load<U32>(value1, 0);
            word0 = value8;
            if (load<U8>(word0, 7)) goto done221;
            value10 = load<U8>(value1, 4);
            word0 = value10;
            value1 = value8;
            word1 = value1;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done24;
    }
    value2 = (value2 + (value4 << 2)) + 2888u;
    do {
        value8 = load<U32>(value2, 0);
        value2 = value8 + 2888u;
    } while (!load<U8>(value8, 7));
    value10 = 0u;
    goto done24;
done221:;
    value8 = value2;
    value10 = value4;
done24:;
    if (value11 != 119u) goto repeat23;
done10:;
    value17 = value17 + 256u;
    word0 = value17;
    if (word0 != value25) goto repeat5;
branch4:;
    value16 = load<U32>(input, 20);
    word0 = value16;
    if (load<U8>(word0, 56)) {
        store<U32>(value16, 44, 0u);
        freeblock(load<U32>(value16, 52));
        store<U8>(value16, 56, 0u);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done228;
    store<U32>(frame, 12, 0u);
    store<U32>(frame, 8, 5650728u);
    word0 = recordwriters833((frame + 8u));
    value1 = load<U32>(word0, 0);
    word0 = load<U32>(value16, 0);
    value2 = load<U32>(word0, 0);
    input = load<U32>(frame, 12);
    store<U32>(frame, 9548, input);
    store<U32>(frame, 9544, value1);
    if (input == 119u) goto done228;
    value14 = frame + 40u;
    value15 = frame + 992u;
    value25 = frame + 1944u;
    value26 = frame + 2896u;
    value27 = frame + 3848u;
    value20 = frame + 4800u;
    value21 = frame + 5752u;
    value22 = frame + 6704u;
    value13 = frame + 7656u;
    value6 = frame + 8608u;
    value1 = 0u;
repeat229:;
    input = load<U32>(value16, 4);
    word0 = input;
    if (word0 == value2) {
        if (value1 == U32(load<U8>(input, 6))) goto done235;
    }
    sortpetals();
    word0 = load<U32>(frame, 9548) + 5721065u;
    value5 = U32(load<U8>(word0, 0));
    if (!load<U8>(5708536u, 0)) {
        value11 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value8 = load<U8>(5721065u, 0);
        word0 = value8;
        if (!word0) goto done238;
        value10 = 0u;
        value3 = 0u;
        if ((value8 - 1u) >= 3u) {
            value4 = value8 & 252u;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value11), 0u, value3);
                input = value3 | 1u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                input = value3 | 2u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                input = value3 | 3u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value4);
        }
        input = value8 & 3u;
        word0 = input;
        if (!word0) goto done238;
        do {
            store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value11), 0u, value3);
            ++value3;
            ++value10;
            word0 = value10;
        } while (word0 != input);
    done238:;
        store<U8>(5708536u, 0, 1u);
    }
    value12 = (value2 + (value1 * 9536u)) + 8u;
    input = load<U8>(value12, 0);
    word0 = value5 < input;
    value4 = load<U32>(((value5 << 2) + 5708060u), 0u);
    input = load<U32>(((input << 2) + 5708060u), 0u);
    word1 = value4 < input;
    if (U32(U32(input == value4) ? word0 : word1) == 1u) {
        sortpetals();
        word0 = load<U32>(frame, 9548) + 5721065u;
        value4 = U32(load<U8>(word0, 0));
        sortpetals();
        input = frame + 8u;
        word1 = load<U32>(frame, 9548) + 5721065u;
        recordwriters2060(input, U32(load<U8>(word1, 0)));
        owners2058((frame + 9536u), value16, value2, value1, value4, input);
        value2 = load<U32>(frame, 9536);
        input = load<U32>(frame, 9540);
        word0 = indirect384(value6);
        word0 = indirect384(value13);
        word0 = indirect384(value22);
        word0 = indirect384(value21);
        word0 = indirect384(value20);
        word0 = indirect384(value27);
        word0 = indirect384(value26);
        word0 = indirect384(value25);
        word0 = indirect384(value15);
        word0 = indirect384(value14);
        value1 = input + 1u;
        if (load<U8>(value2, 7)) {
            value4 = value2;
            if (value1 != U32(load<U8>(value2, 6))) goto done243;
            do {
                value5 = load<U32>(value4, 0);
                word0 = value5;
                if (load<U8>(word0, 7)) goto done243;
                input = load<U8>(value4, 4);
                word0 = input;
                value4 = value5;
                word1 = value4;
            } while (word0 == U32(load<U8>(word1, 6)));
            value2 = value4;
            value1 = input;
            goto done243;
        }
        value1 = (value2 + (value1 << 2)) + 28616u;
        do {
            value2 = load<U32>(value1, 0);
            value1 = value2 + 28616u;
        } while (!load<U8>(value2, 7));
        value1 = 0u;
    done243:;
        word0 = recordwriters833((frame + 9544u));
        goto done230;
    }
    sortpetals();
    word0 = load<U32>(frame, 9548) + 5721065u;
    value5 = U32(load<U8>(word0, 0));
    if (!load<U8>(5708536u, 0)) {
        value11 = fillmemory(5708060u, 0u, 476u);
        sortpetals();
        value8 = load<U8>(5721065u, 0);
        word0 = value8;
        if (!word0) goto done248;
        value10 = 0u;
        value3 = 0u;
        if ((value8 - 1u) >= 3u) {
            value4 = value8 & 252u;
            do {
                store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value11), 0u, value3);
                input = value3 | 1u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                input = value3 | 2u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                input = value3 | 3u;
                store<U32>(((U32(load<U8>((input + 5721066u), 0u)) << 2) + value11), 0u, input);
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value4);
        }
        input = value8 & 3u;
        word0 = input;
        if (!word0) goto done248;
        do {
            store<U32>(((U32(load<U8>((value3 + 5721066u), 0u)) << 2) + value11), 0u, value3);
            ++value3;
            ++value10;
            word0 = value10;
        } while (word0 != input);
    done248:;
        store<U8>(5708536u, 0, 1u);
    }
    value18 = U32(load<U8>(value2, 7));
    input = load<U8>(value12, 0);
    word0 = input;
    value4 = load<U32>(((input << 2) + 5708060u), 0u);
    input = load<U32>(((value5 << 2) + 5708060u), 0u);
    word1 = value4 < input;
    if (!(U32(U32(input == value4) ? U32(word0 < value5) : word1) != 1u)) {
        if (value18) {
            value3 = value2 + 6u;
            value10 = U32(load<U8>(value3, 0));
            value11 = value1 + 1u;
            goto done252;
        }
        value2 = load<U32>(((value2 + (value1 << 2)) + 28616u), 0u);
        word0 = value2;
        if (!load<U8>(word0, 7)) {
            do {
                word0 = (value2 + (U32(load<U8>(value2, 6)) << 2)) + 28616u;
                value2 = load<U32>(word0, 0);
                word0 = value2;
            } while (!load<U8>(word0, 7));
        }
        value3 = value2 + 6u;
        value11 = U32(load<U8>(value3, 0));
        word0 = indirect384((value12 + 8608u));
        word0 = indirect384((value12 + 7656u));
        word0 = indirect384((value12 + 6704u));
        word0 = indirect384((value12 + 5752u));
        word0 = indirect384((value12 + 4800u));
        word0 = indirect384((value12 + 3848u));
        word0 = indirect384((value12 + 2896u));
        word0 = indirect384((value12 + 1944u));
        word0 = indirect384((value12 + 992u));
        word0 = indirect384((value12 + 40u));
        value1 = value11 - 1u;
        input = value2 + (value1 * 9536u);
        store<U8>(value12, 0, U32(load<U8>(input, 8)));
        recordwriters566((value12 + 8u), (input + 16u));
        value10 = U32(load<U8>(value2, 6));
        if (load<U8>(value2, 7)) {
            value11 = value1 + 1u;
            goto done252;
        }
        if (value11 >= (value10 & 255u)) goto done252;
        value8 = value2 + 28616u;
        value4 = value11;
        do {
            input = value4 + 1u;
            value5 = load<U32>((value8 + (input << 2)), 0u);
            store<U32>((value8 + (value4 << 2)), 0u, value5);
            store<U8>(value5, 4, value4);
            value10 = load<U8>(value2, 6);
            word0 = value10;
            value4 = input;
            word1 = value4;
        } while (word0 > word1);
    done252:;
        input = value2 + 8u;
        recordwriters1034((input + (value11 * 9536u)), (input + ((value10 & 255u) * 9536u)), (input + (value1 * 9536u)));
        value11 = 1u;
        actions877(value2, (U32(load<U8>(value3, 0)) - 1u), 1u);
        store<U8>(value3, 0, (U32(load<U8>(value3, 0)) - 1u));
        store<U32>(value16, 8, (load<U32>(value16, 8) - 1u));
        value4 = value2;
        value10 = value1;
        if (load<U32>(value16, 0) == value2) goto done233;
        do {
            if (load<U8>(value4, 6)) goto done232;
            value8 = load<U32>(value4, 0);
            value9 = load<U8>(value4, 4);
            if (value9) {
                value5 = load<U32>((((value9 << 2) + value8) + 28612u), 0u);
                input = load<U8>(value5, 6);
                word0 = input;
                if (word0 > 2u) goto done263;
                owners2057(value16, value5, value4);
                value10 = (input + value10) + 1u;
                goto done259;
            }
            value9 = 0u;
            if (!(load<U8>(value8, 6))) {
                goto done260;
            done263:;
                if (value9 >= U32(load<U8>(value8, 6))) goto done261;
            }
            value8 = load<U32>((((value9 << 2) + value8) + 28620u), 0u);
            input = load<U8>(value8, 6);
            word0 = input;
            if (word0 <= 2u) {
                owners2057(value16, value4, value8);
                value5 = value4;
                goto done259;
            }
            value5 = input - 1u;
            input = input >> 1;
            recordwriters2056(value4, U32(U32(S32(input) > S32(value5)) ? value5 : input), value8);
            goto done260;
        done261:;
            word0 = value5;
            value5 = input - 1u;
            input = input >> 1;
            input = U32(S32(input) > S32(value5)) ? value5 : input;
            recordwriters2055(word0, input, value4);
            value10 = input + value10;
        done260:;
            input = value11 & 1u;
            value2 = input ? value4 : value2;
            value1 = input ? value10 : value1;
            goto done232;
        done259:;
            input = value11 & 1u;
            value2 = input ? value5 : value2;
            value1 = input ? value10 : value1;
            value10 = U32(load<U8>(value5, 4));
            value11 = 0u;
            value4 = load<U32>(value5, 0);
            word0 = value4;
        } while (word0 != load<U32>(value16, 0));
        goto done233;
    done235:;
        value20 = frame + 40u;
        value21 = frame + 992u;
        value22 = frame + 1944u;
        value13 = frame + 2896u;
        value3 = frame + 3848u;
        value6 = frame + 4800u;
        value10 = frame + 5752u;
        value11 = frame + 6704u;
        value8 = frame + 7656u;
        value5 = frame + 8608u;
        do {
            value4 = load<U32>(value16, 4);
            value2 = U32(load<U8>(value4, 6));
            sortpetals();
            word0 = load<U32>(frame, 9548) + 5721065u;
            value1 = U32(load<U8>(word0, 0));
            sortpetals();
            input = frame + 8u;
            word1 = load<U32>(frame, 9548) + 5721065u;
            recordwriters2060(input, U32(load<U8>(word1, 0)));
            owners2058((frame + 9536u), value16, value4, value2, value1, input);
            word0 = indirect384(value5);
            word0 = indirect384(value8);
            word0 = indirect384(value11);
            word0 = indirect384(value10);
            word0 = indirect384(value6);
            word0 = indirect384(value3);
            word0 = indirect384(value13);
            word0 = indirect384(value22);
            word0 = indirect384(value21);
            word0 = indirect384(value20);
            word0 = recordwriters833((frame + 9544u));
        } while (load<U32>(frame, 9548) != 119u);
        goto done228;
    }
    input = value1 + 1u;
    if (value18) {
        value4 = value2;
        if (U32(load<U8>(value2, 6)) != input) {
            value1 = input;
            goto done267;
        }
        do {
            value5 = load<U32>(value4, 0);
            word0 = value5;
            if (!(!load<U8>(word0, 7))) goto branch272;
            value1 = load<U8>(value4, 4);
            word0 = value1;
            value4 = value5;
            word1 = value4;
        } while (word0 == U32(load<U8>(word1, 6)));
        goto done268;
    branch272:;
        value1 = input;
        goto done267;
    }
    value1 = (value2 + (input << 2)) + 28616u;
    do {
        value2 = load<U32>(value1, 0);
        value1 = value2 + 28616u;
    } while (!load<U8>(value2, 7));
    value1 = 0u;
    goto done267;
done268:;
    value2 = value4;
done267:;
    word0 = recordwriters833((frame + 9544u));
    goto done230;
done233:;
    if (load<U8>(value4, 6)) goto done274;
    if (load<U8>(value4, 7)) {
        recordreaders1033(value4);
        freeblock(value4);
        store<U32>(value16, 4, 4521312u);
        store<U32>(value16, 0, 4521312u);
        goto done274;
    }
    value4 = load<U32>(value4, 28616);
    word1 = load<U32>(value4, 0);
    store<U32>(value4, 0, load<U32>(word1, 0));
    input = load<U32>(value16, 0);
    recordreaders1033(input);
    freeblock(input);
    store<U32>(value16, 0, value4);
done274:;
    if (load<U32>(value16, 8)) goto done232;
    value4 = load<U32>(value16, 4);
    value3 = U32(load<U8>(value4, 6));
    goto done231;
done232:;
    if (value1 != U32(load<U8>(value2, 6))) goto done276;
    value5 = value2;
    if (load<U8>(value2, 7)) {
        do {
            value4 = load<U32>(value5, 0);
            word0 = value4;
            if (load<U8>(word0, 7)) goto done276;
            input = value5;
            value5 = value4;
            value3 = load<U8>(input, 4);
            word0 = value3;
        } while (word0 == U32(load<U8>(value4, 6)));
        goto done231;
    }
    value2 = (value2 + (value1 << 2)) + 28616u;
    do {
        value4 = load<U32>(value2, 0);
        value2 = value4 + 28616u;
    } while (!load<U8>(value4, 7));
    value3 = 0u;
    goto done231;
done276:;
    value4 = value2;
    value3 = value1;
done231:;
    if (value18) {
        value2 = value4;
        value1 = value3;
        goto done230;
    }
    value8 = value3 + 1u;
    if (load<U8>(value4, 7)) {
        value5 = value4;
        if (value8 != U32(load<U8>(value4, 6))) goto done281;
        do {
            value2 = load<U32>(value5, 0);
            word0 = value2;
            if (load<U8>(word0, 7)) goto done281;
            input = value5;
            value5 = value2;
            value1 = load<U8>(input, 4);
            word0 = value1;
        } while (word0 == U32(load<U8>(value2, 6)));
        goto done230;
    }
    value1 = (value4 + (value8 << 2)) + 28616u;
    do {
        value2 = load<U32>(value1, 0);
        value1 = value2 + 28616u;
    } while (!load<U8>(value2, 7));
    value1 = 0u;
    goto done230;
done281:;
    value2 = value4;
    value1 = value8;
done230:;
    if (load<U32>(frame, 9548) != 119u) goto repeat229;
done228:;
    clientmem::popframe(frame, 9552);
}

// 原函式 2231
void browserhooks2231(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 maximum;
    F32 maximum3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 maximum2;
    F32 value18 = 0, real1, real2;
    frame = clientmem::pushframe(192);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 96, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 88, load<U64>(value3, 8));
    store<U64>(frame, 80, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value8 = load<F32>(value3, 16);
    value6 = load<F32>(value3, 0);
    value7 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value8 + ((value6 * 10.0f) + (value7 * 10.0f))));
    value8 = value8 * 0.0f;
    store<F32>(value3, 8, (value8 + (value7 + (value6 * 0.0f))));
    store<F32>(value3, 0, (value8 + (value6 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 20);
    value10 = value8 * 0.0f;
    value6 = load<F32>(value3, 4);
    value7 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value10 + (value6 + (value7 * 0.0f))));
    store<F32>(value3, 12, (value10 + (value7 + (value6 * 0.0f))));
    store<F32>(value3, 20, (value8 + ((value6 * 10.0f) + (value7 * 10.0f))));
    store<U64>(frame, 72, load<U64>(arg2, 56));
    value4 = frame + 64u;
    store<U64>(value4, 0, load<U64>(arg2, 48));
    store<U64>(frame, 56, load<U64>(arg2, 40));
    store<U64>(frame, 48, load<U64>(arg2, 32));
    store<U64>(frame, 40, load<U64>(arg2, 24));
    store<U64>(frame, 32, load<U64>(arg2, 16));
    store<U64>(frame, 24, load<U64>(arg2, 8));
    store<U64>(frame, 16, load<U64>(arg2, 0));
    value6 = load<F32>(arg2, 8);
    value7 = load<F32>(arg2, 12);
    value8 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 72, maximum);
    maximum2 = __builtin_wasm_max_f32((value8 + -20.0f), 0.0f);
    store<F32>(frame, 68, maximum2);
    store<F32>(frame, 24, (__builtin_wasm_max_f32((value6 + -20.0f), 0.0f)));
    store<F32>(frame, 28, (__builtin_wasm_max_f32((value7 + -20.0f), 0.0f)));
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 16, maximum2);
    store<F32>(frame, 60, (load<F32>(frame, 60) + 10.0f));
    store<F32>(value4, 0, (load<F32>(value4, 0) + 10.0f));
    value4 = arg1 + 8u;
    browserhooks723((frame + 104u), value4, (frame + 16u));
    value7 = load<F32>(arg1, 732);
    value6 = 0.0f;
    switch ((load<U32>(arg1, 728) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    value6 = (value7 * 0.5f) - (load<F32>(arg1, 756) * 0.5f);
    goto done2;
done3:;
    value6 = value7 - load<F32>(arg1, 756);
done2:;
    value8 = load<F32>(arg1, 736);
    switch ((load<U32>(arg1, 724) - 1u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done5;
    }
done7:;
    value9 = (value8 * 0.5f) - (load<F32>(arg1, 760) * 0.5f);
    goto done5;
done6:;
    value9 = value8 - load<F32>(arg1, 760);
done5:;
    arg2 = load<U32>(frame, 40);
    store<U64>(frame, 176, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 184, load<U64>(arg2, 16));
    store<U64>(frame, 168, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value10 = 0.0f;
    value12 = load<F32>(arg2, 16);
    value16 = value12 * 0.0f;
    value11 = load<F32>(arg2, 0);
    value13 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value16 + ((value11 * 0.0f) + value13)));
    store<F32>(arg2, 16, (value12 + ((value11 * value6) + (value9 * value13))));
    value17 = load<F32>(arg2, 20);
    value18 = value17 * 0.0f;
    value12 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value18 + ((value12 * 0.0f) + value15)));
    store<F32>(arg2, 20, (value17 + ((value12 * value6) + (value9 * value15))));
    store<F32>(arg2, 0, (value16 + (value11 + (value13 * 0.0f))));
    store<F32>(arg2, 4, (value18 + (value12 + (value15 * 0.0f))));
    store<U64>(frame, 152, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 144, load<U64>(frame, 56));
    store<U64>(frame, 160, load<U64>(frame, 72));
    store<U64>(frame, 136, load<U64>(frame, 48));
    store<U64>(frame, 128, load<U64>(frame, 40));
    store<U64>(frame, 120, load<U64>(frame, 32));
    store<U64>(frame, 112, load<U64>(frame, 24));
    store<F32>(frame, 152, (value9 + load<F32>(frame, 152)));
    store<U64>(frame, 104, load<U64>(frame, 16));
    store<F32>(frame, 148, (value6 + load<F32>(frame, 148)));
    recordwriters679(value4, (frame + 104u));
    store<U64>(arg2, 16, load<U64>(frame, 184));
    store<U64>(arg2, 8, load<U64>(frame, 176));
    store<U64>(arg2, 0, load<U64>(frame, 168));
    store<U8>(arg2, 48, 1u);
    value9 = 0.0f;
    switch ((load<U32>(arg1, 728) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done8;
    }
done10:;
    value9 = (value7 * 0.5f) - (load<F32>(arg1, 780) * 0.5f);
    goto done8;
done9:;
    value9 = value7 - load<F32>(arg1, 780);
done8:;
    switch ((load<U32>(arg1, 724) - 1u)) {
        case 0: goto done13;
        case 1: goto done12;
        default: goto done11;
    }
done13:;
    value10 = (value8 * 0.5f) - (load<F32>(arg1, 784) * 0.5f);
    goto done11;
done12:;
    value10 = value8 - load<F32>(arg1, 784);
done11:;
    store<U64>(frame, 120, load<U64>(arg2, 16));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    value11 = value8 + ((value6 * value9) + (value10 * value7));
    value13 = value11 * 0.0f;
    value12 = value8 * 0.0f;
    value8 = value12 + (value6 + (value7 * 0.0f));
    value6 = value12 + ((value6 * 0.0f) + value7);
    value7 = value6 * 0.0f;
    store<F32>(arg2, 0, (value13 + (value8 + value7)));
    store<F32>(arg2, 8, (value13 + ((value8 * 0.0f) + value6)));
    store<F32>(arg2, 16, (value11 + ((value8 * 4.0f) + value7)));
    value7 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    real2 = value6 * value9;
    value9 = load<F32>(arg2, 12);
    value8 = value7 + (real2 + (value10 * value9));
    value10 = value8 * 0.0f;
    value11 = value7 * 0.0f;
    value7 = value11 + (value6 + (value9 * 0.0f));
    value9 = value11 + ((value6 * 0.0f) + value9);
    value6 = value9 * 0.0f;
    store<F32>(arg2, 4, (value10 + (value7 + value6)));
    store<F32>(arg2, 12, (value10 + ((value7 * 0.0f) + value9)));
    store<F32>(arg2, 20, (value8 + ((value7 * 4.0f) + value6)));
    value9 = maximum2 + -8.0f;
    if (load<U8>(5775561u, 0)) {
        value4 = U32(load<U8>(5775560u, 0));
        goto done14;
    }
    store<U32>(frame, 0, 0u);
    value4 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value4 = value4 != 0u;
    store<U8>(5775560u, 0, value4);
done14:;
    maximum3 = __builtin_wasm_max_f32(value9, 0.0f);
    if (!value4) {
        value6 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done16;
        if (load<U8>(5775537u, 0)) goto done16;
    }
    value6 = 50.0f;
done16:;
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value7 = maximum3 - value6;
    value10 = load<F32>(arg2, 12);
    value14 = value10 * 0.0f;
    store<F32>(arg2, 20, (value8 + ((value9 * value7) + value14)));
    value11 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    real2 = value6 * value7;
    value7 = load<F32>(arg2, 8);
    value13 = value7 * 0.0f;
    store<F32>(arg2, 16, (value11 + (real2 + value13)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value10 + (value9 * 0.0f))));
    value10 = value11 * 0.0f;
    store<F32>(arg2, 8, (value10 + (value7 + (value6 * 0.0f))));
    store<F32>(arg2, 4, (value8 + (value9 + value14)));
    store<F32>(arg2, 0, (value10 + (value6 + value13)));
    value5 = arg1 + 80u;
    if (!value4) {
        value9 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done18;
        if (load<U8>(5775537u, 0)) goto done18;
    }
    value9 = 50.0f;
done18:;
    owners759(arg2, value5, 0.0f, 0.0f, value9);
    word0 = load<U32>(arg1, 528);
    if (word0 != load<U32>(5438104u, 0)) goto done20;
    word0 = load<U8>(arg1, 520);
    if (!(word0 | load<U32>(arg1, 592))) goto done20;
    if (load<U32>(4643876u, 0) != 2u) goto done20;
    store<U32>(4643876u, 0, 0u);
done20:;
    store<U64>(arg2, 0, load<U64>(frame, 104));
    store<U64>(arg2, 16, load<U64>(frame, 120));
    store<U64>(arg2, 8, load<U64>(frame, 112));
    store<U8>(arg2, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 96));
    store<U64>(value3, 8, load<U64>(frame, 88));
    store<U64>(value3, 0, load<U64>(frame, 80));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 192);
}

// 原函式 2232
void browserhooks2232(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F32 value4 = 0;
    U32 value5 = 0;
    if (load<U8>(input, 4672)) {
        store<U8>(input, 4672, 0u);
    }
    if (load<U8>((input + 4592u), 0u)) {
        store<U8>(input, 4592, 0u);
    }
    if (load<U8>(5402656u, 0)) {
        value5 = U32(load<U8>(5402655u, 0));
        goto done4;
    }
    value5 = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5402655u, 0, value5);
done4:;
    value1 = clockms();
    value2 = load<F64>(input, 752);
    store<F64>(input, 752, value1);
    if (load<U8>(input, 736)) {
        store<U8>(input, 736, 0u);
        value4 = F32(value5);
        store<F32>(input, 744, value4);
        store<F32>(input, 740, value4);
        goto done6;
    }
    value4 = F32((value1 - value2));
    if (value5) {
        value2 = F64(load<F32>(input, 740));
        if (value2 > 0.9999) {
            store<U32>(input, 740, 1065353216u);
            value2 = F64(load<F32>(input, 744));
            value1 = expmone((F64(value4) * -0.0549774474887281));
            minimum = __builtin_wasm_min_f64((-value1), 1.0);
            value3 = U32(value1 > 0.0) ? 0.0 : minimum;
            value1 = ((1.0 - value2) * value3) + value2;
            if (!U32(value3 > 0.0)) goto done10;
            if (value1 != value2) goto done10;
            value1 = nextfloat(value2, 1.0);
        done10:;
            store<F32>(input, 744, F32(value1));
            goto done6;
        }
        value1 = expmone((F64(value4) * -0.08939183985000877));
        minimum2 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum2;
        value1 = ((1.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done11;
        if (value1 != value2) goto done11;
        value1 = nextfloat(value2, 1.0);
    done11:;
        store<F32>(input, 740, F32(value1));
        goto done6;
    }
    value2 = F64(load<F32>(input, 744));
    if (value2 > 0.0001) {
        value1 = expmone((F64(value4) * -0.0549774474887281));
        minimum3 = __builtin_wasm_min_f64((-value1), 1.0);
        value3 = U32(value1 > 0.0) ? 0.0 : minimum3;
        value1 = ((0.0 - value2) * value3) + value2;
        if (!U32(value3 > 0.0)) goto done13;
        if (value1 != value2) goto done13;
        value1 = nextfloat(value2, 0.0);
    done13:;
        store<F32>(input, 744, F32(value1));
        goto done6;
    }
    store<U32>(input, 744, 0u);
    value2 = F64(load<F32>(input, 740));
    value1 = expmone((F64(value4) * -0.08939183985000877));
    minimum4 = __builtin_wasm_min_f64((-value1), 1.0);
    value3 = U32(value1 > 0.0) ? 0.0 : minimum4;
    value1 = ((0.0 - value2) * value3) + value2;
    if (!U32(value3 > 0.0)) goto done14;
    if (value1 != value2) goto done14;
    value1 = nextfloat(value2, 0.0);
done14:;
    store<F32>(input, 740, F32(value1));
done6:;
    if (load<U8>((input + 3056u), 0u)) {
        store<U8>(input, 3056, 0u);
    }
}

// 原函式 2233
void browserhooks2233(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 value7 = 0, value8 = 0, value9 = 0, value11 = 0, value12 = 0;
    U32 allocatedblock3;
    U32 word0, word1;
    frame = clientmem::pushframe(16);
    if (!load<U8>(input, 2434)) {
        value3 = load<U32>(input, 0);
        allocatedblock = newblock(28u);
        store<U32>(allocatedblock, 12, 0u);
        store<U32>(allocatedblock, 0, 4429636u);
        store<U64>(allocatedblock, 4, 0ull);
        allocatedblock2 = allocblock(64u);
        store<U32>(allocatedblock, 24, allocatedblock2);
        store<U32>(allocatedblock, 20, 64u);
        store<U8>(allocatedblock2, 0, 89u);
        store<U32>(allocatedblock, 16, 1u);
        value11 = load<U32>(value3, 1420);
        store<U32>(value3, 1420, (value11 + 1u));
        value1 = load<U32>((value3 + 1412u), 0u);
        word0 = value1;
        value12 = load<U32>(value3, 1408);
        value8 = value12 + 1u;
        word1 = value8;
        if (word0 < word1) {
            value2 = value1 ? (value1 << 1) : 4u;
            do {
                value1 = value2;
                value2 = value1 << 1;
            } while (value1 < value8);
            value9 = load<U32>((value3 + 1416u), 0u);
            allocatedblock3 = allocblock((value1 << 4));
            if (load<U32>(value3, 1408)) {
                do {
                    value2 = value6 << 4;
                    value7 = allocatedblock3 + value2;
                    value2 = value2 + value9;
                    store<U32>(value7, 0, load<U32>(value2, 0));
                    store<U32>(value7, 4, load<U32>(value2, 4));
                    store<U32>(value7, 8, load<U32>(value2, 8));
                    store<U64>(value2, 4, 0ull);
                    store<U8>(value7, 12, U32(load<U8>(value2, 12)));
                    indirect534(value2);
                    ++value6;
                    word0 = value6;
                } while (word0 < load<U32>(value3, 1408));
            }
            freeblock(value9);
            store<U32>(value3, 1416, allocatedblock3);
            store<U32>(value3, 1412, value1);
        }
        value1 = (load<U32>((value3 + 1416u), 0u)) + (value12 << 4);
        store<U32>(value1, 4, (allocatedblock + 12u));
        store<U32>(value1, 0, value11);
        store<U8>(value1, 12, 1u);
        store<U32>(value1, 8, allocatedblock);
        store<U32>(value3, 1408, value8);
        browserhooks1444(input);
        store<U8>(input, 2434, 1u);
        word0 = load<U32>(input, 0);
        value2 = load<U32>(word0, 1388);
        input = value2 + 26032u;
        word0 = load<U32>((value2 + 26036u), 0u);
        value1 = load<U8>(value2, 26043);
        word1 = value1;
        value1 = S32((value1 << 24)) >> (24 & 31);
        if (U32(S32(value1) < 0) ? word0 : word1) {
            if (S32(value1) < 0) {
                value1 = load<U32>(input, 0);
                store<U32>(value2, 26036, 0u);
                goto done8;
            }
            store<U8>(value2, 26043, 0u);
            value1 = input;
        done8:;
            store<U8>(value1, 0, 0u);
        }
        value1 = load<U32>((value2 + 26004u), 0u);
        word0 = value1;
        if (word0 != 4294967295u) {
            value3 = load<U32>(value2, 26032);
            value4 = U32(load<S8>(value2, 26043));
            store<U32>(frame, 0, value1);
            store<U32>(frame, 4, U32(U32(S32(value4) < 0) ? value3 : input));
            word0 = browserint(4622025u, 443153u, frame);
        }
        input = value2 + 25376u;
        word0 = input;
        if (word0 == load<U32>(5438096u, 0)) {
            word1 = load<U32>(input, 0);
            word1 = load<U32>(word1, 12);
            if (!(!reinterpret_cast<U32(*)(U32)>(word1)(input))) {
                browserhooks569(load<U32>(5438096u, 0));
            }
            store<U8>(load<U32>(5438096u, 0), 438u, 0u);
            store<U32>(5438096u, 0, 0u);
            word0 = input;
            word1 = load<U32>(input, 0);
            word1 = load<U32>(word1, 32);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(5984005u, 0, 0u);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 2252
F64 browserhooks2252() {
    U32 value0 = 0, frame = 0;
    F64 value2 = 0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 0, 0u);
        value0 = browserint(4614215u, 303300u, frame);
        store<U8>(4648913u, 0, 1u);
        value0 = value0 != 0u;
        store<U8>(4648912u, 0, value0);
        goto done2;
    }
    value0 = U32(load<U8>(4648912u, 0));
done2:;
    value2 = browserdouble((value0 ? 4614279u : 4614309u), 4601969u, 0u);
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 2268
void browserhooks2268(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word5;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 maximum;
    F32 maximum2;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, real1;
    F32 real2, real3, real4, real0;
    frame = clientmem::pushframe(320);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 88, (load<U64>((value4 + 16u), 0u)));
    store<U64>(frame, 80, load<U64>(value4, 8));
    store<U64>(frame, 72, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value9 = load<F32>(value4, 16);
    value11 = load<F32>(value4, 0);
    value10 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value9 + ((value11 * 10.0f) + (value10 * 10.0f))));
    value9 = value9 * 0.0f;
    store<F32>(value4, 8, (value9 + (value10 + (value11 * 0.0f))));
    store<F32>(value4, 0, (value9 + (value11 + (value10 * 0.0f))));
    value9 = load<F32>(value4, 20);
    value12 = value9 * 0.0f;
    value11 = load<F32>(value4, 4);
    value10 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value12 + (value11 + (value10 * 0.0f))));
    store<F32>(value4, 12, (value12 + (value10 + (value11 * 0.0f))));
    store<F32>(value4, 20, (value9 + ((value11 * 10.0f) + (value10 * 10.0f))));
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 56));
    store<U64>(frame, 56, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 40));
    store<U64>(frame, 40, load<U64>(arg2, 32));
    store<U64>(frame, 32, load<U64>(arg2, 24));
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    value11 = load<F32>(arg2, 8);
    value10 = load<F32>(arg2, 12);
    value9 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    maximum = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(value3, 0, maximum);
    maximum2 = __builtin_wasm_max_f32((value9 + -20.0f), 0.0f);
    store<F32>(frame, 60, maximum2);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value11 + -20.0f), 0.0f)));
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    store<F32>(frame, 12, maximum);
    store<F32>(frame, 8, maximum2);
    store<F32>(frame, 52, (load<F32>(frame, 52) + 10.0f));
    store<F32>(frame, 56, (load<F32>(frame, 56) + 10.0f));
    recordwriters1511((frame + 184u), (arg1 + 8u), (frame + 8u));
    value10 = load<F32>(arg1, 852);
    value9 = 0.0f;
    switch ((load<U32>(arg1, 848) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done2;
    }
done4:;
    value9 = (value10 * 0.5f) - (load<F32>(arg1, 876) * 0.5f);
    goto done2;
done3:;
    value9 = value10 - load<F32>(arg1, 876);
done2:;
    value12 = load<F32>(arg1, 856);
    switch ((load<U32>(arg1, 844) - 1u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done5;
    }
done7:;
    value8 = (value12 * 0.5f) - (load<F32>(arg1, 880) * 0.5f);
    goto done5;
done6:;
    value8 = value12 - load<F32>(arg1, 880);
done5:;
    arg2 = load<U32>(frame, 32);
    store<U64>(frame, 192, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 200, load<U64>(arg2, 16));
    store<U64>(frame, 184, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value17 = load<F32>(arg2, 20);
    value14 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value17 + ((value14 * value9) + (value8 * value15))));
    value11 = 0.0f;
    value17 = value17 * 0.0f;
    store<F32>(arg2, 12, (value17 + (value15 + (value14 * 0.0f))));
    store<F32>(arg2, 4, (value17 + (value14 + (value15 * 0.0f))));
    value15 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    real3 = value8;
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value15 + ((value14 * value9) + (real3 * value8))));
    value9 = value15 * 0.0f;
    store<F32>(arg2, 8, (value9 + (value8 + (value14 * 0.0f))));
    store<F32>(arg2, 0, (value9 + (value14 + (value8 * 0.0f))));
    value3 = arg1 + 12u;
    indirect1510(value3);
    value14 = paths389(value3);
    value15 = load<F32>(arg1, 52);
    value17 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value19 = load<F32>(arg2, 20);
    value16 = value19 * 0.0f;
    value8 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value16 + ((value8 * 0.0f) + value18)));
    value20 = load<F32>(arg2, 16);
    value21 = value20 * 0.0f;
    value9 = load<F32>(arg2, 0);
    value22 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value21 + ((value9 * 0.0f) + value22)));
    real1 = value16;
    value16 = value18 * 0.0f;
    store<F32>(arg2, 4, (real1 + (value8 + value16)));
    value18 = value22 * 0.0f;
    store<F32>(arg2, 0, (value21 + (value9 + value18)));
    word0 = arg2;
    real1 = value19;
    real2 = value8;
    real3 = maximum2 * 0.5f;
    real4 = value14;
    value15 = value17 * value15;
    value15 = value15 + value15;
    if (__builtin_fabsf(value15) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done8;
    }
    word5 = 2147483648u;
done8:;
    value8 = real3 - ((real4 + (F32(S32((word5 << 1))))) * 0.5f);
    store<F32>(word0, 20, (real1 + ((real2 * value8) + value16)));
    store<F32>(arg2, 16, (value20 + ((value9 * value8) + value18)));
    indirect1510(value3);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    value13 = value9 * 0.0f;
    value14 = load<F32>(arg2, 12);
    value15 = value14 * 0.0f;
    store<F32>(arg2, 20, (value8 + (value13 + value15)));
    value17 = load<F32>(arg2, 16);
    value19 = load<F32>(arg2, 0);
    value16 = value19 * 0.0f;
    value18 = load<F32>(arg2, 8);
    value20 = value18 * 0.0f;
    store<F32>(arg2, 16, (value17 + (value16 + value20)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 12, (value8 + (value13 + value14)));
    value13 = value17 * 0.0f;
    store<F32>(arg2, 8, (value13 + (value16 + value18)));
    store<F32>(arg2, 4, (value8 + (value9 + value15)));
    store<F32>(arg2, 0, (value13 + (value19 + value20)));
    paths401(value3, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 200));
    store<U64>(arg2, 8, load<U64>(frame, 192));
    store<U64>(arg2, 0, load<U64>(frame, 184));
    store<U8>(arg2, 48, 1u);
    switch ((load<U32>(arg1, 848) - 1u)) {
        case 0: goto done12;
        case 1: goto done11;
        default: goto done10;
    }
done12:;
    value11 = (value10 * 0.5f) - (load<F32>(arg1, 900) * 0.5f);
    goto done10;
done11:;
    value11 = value10 - load<F32>(arg1, 900);
done10:;
    value8 = 0.0f;
    switch ((load<U32>(arg1, 844) - 1u)) {
        case 0: goto done15;
        case 1: goto done14;
        default: goto done13;
    }
done15:;
    value8 = (value12 * 0.5f) - (load<F32>(arg1, 904) * 0.5f);
    goto done13;
done14:;
    value8 = value12 - load<F32>(arg1, 904);
done13:;
    value3 = load<U32>(frame, 32);
    arg2 = value3;
    store<U64>(frame, 168, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 176, load<U64>(value3, 16));
    store<U64>(frame, 160, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    value12 = load<F32>(value3, 16);
    value14 = value12 * 0.0f;
    value10 = load<F32>(value3, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value14 + ((value10 * 0.0f) + value9)));
    store<F32>(value3, 16, (value12 + ((value10 * value11) + (value8 * value9))));
    value15 = load<F32>(value3, 20);
    value17 = value15 * 0.0f;
    value12 = load<F32>(value3, 4);
    value13 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value17 + ((value12 * 0.0f) + value13)));
    store<F32>(value3, 20, (value15 + ((value12 * value11) + (value8 * value13))));
    store<F32>(value3, 0, (value14 + (value10 + (value9 * 0.0f))));
    store<F32>(value3, 4, (value17 + (value12 + (value13 * 0.0f))));
    store<U64>(frame, 144, load<U64>(frame, 56));
    store<U64>(frame, 136, load<U64>(frame, 48));
    store<U64>(frame, 152, (load<U64>((frame + 64u), 0u)));
    store<U64>(frame, 128, load<U64>(frame, 40));
    store<U64>(frame, 120, load<U64>(frame, 32));
    store<U64>(frame, 112, load<U64>(frame, 24));
    store<U64>(frame, 104, load<U64>(frame, 16));
    store<F32>(frame, 144, (value8 + load<F32>(frame, 144)));
    store<U64>(frame, 96, load<U64>(frame, 8));
    store<F32>(frame, 140, (value11 + load<F32>(frame, 140)));
    value5 = load<U32>(frame, 120);
    arg2 = value5;
    store<U64>(frame, 280, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 288, load<U64>(value5, 16));
    store<U64>(frame, 272, load<U64>(value5, 0));
    value7 = arg1 + 72u;
    browserhooks1509((frame + 248u), value7, (frame + 96u));
    value10 = load<F32>(frame, 248);
    value9 = load<F32>(frame, 96);
    store<U8>(value5, 48, 1u);
    value12 = load<F32>(value5, 20);
    value13 = value12 * 0.0f;
    value11 = load<F32>(value5, 4);
    value14 = load<F32>(value5, 12);
    store<F32>(value5, 12, (value13 + ((value11 * 0.0f) + value14)));
    value15 = load<F32>(value5, 16);
    value17 = value15 * 0.0f;
    value8 = load<F32>(value5, 0);
    value19 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value17 + ((value8 * 0.0f) + value19)));
    real1 = value13;
    value13 = value14 * 0.0f;
    store<F32>(value5, 4, (real1 + (value11 + value13)));
    value14 = value19 * 0.0f;
    store<F32>(value5, 0, (value17 + (value8 + value14)));
    real2 = value11;
    value11 = value9 - value10;
    store<F32>(value5, 20, (value12 + ((real2 * value11) + value13)));
    store<F32>(value5, 16, (value15 + ((value8 * value11) + value14)));
    store<U64>(frame, 232, load<U64>(frame, 144));
    store<U64>(frame, 224, load<U64>(frame, 136));
    store<U64>(frame, 240, load<U64>(frame, 152));
    store<U64>(frame, 216, load<U64>(frame, 128));
    store<U64>(frame, 208, load<U64>(frame, 120));
    store<U64>(frame, 200, load<U64>(frame, 112));
    store<U64>(frame, 192, load<U64>(frame, 104));
    value12 = load<F32>(frame, 232) + 0.0f;
    store<F32>(frame, 232, value12);
    store<U64>(frame, 184, load<U64>(frame, 96));
    value13 = load<F32>(frame, 228) + value11;
    store<F32>(frame, 228, value13);
    browserhooks1509((frame + 296u), value7, (frame + 184u));
    arg2 = load<U32>(frame, 208);
    store<U64>(frame, 312, load<U64>(arg2, 16));
    store<U64>(frame, 304, load<U64>(arg2, 8));
    store<U64>(frame, 296, load<U64>(arg2, 0));
    value9 = load<F32>(arg1, 732);
    value6 = load<U32>(arg1, 724);
    switch ((value6 - 1u)) {
        case 0: goto done18;
        case 1: goto done17;
        default: goto done19;
    }
done19:;
    value10 = load<F32>(arg1, 772);
    real0 = 0.0f;
    goto done16;
done18:;
    value10 = load<F32>(arg1, 772);
    real0 = (value9 * 0.5f) - (value10 * 0.5f);
    goto done16;
done17:;
    value10 = load<F32>(arg1, 772);
    real0 = value9 - value10;
done16:;
    value11 = real0;
    value14 = load<F32>(frame, 216);
    value15 = value14 + load<F32>(frame, 224);
    value17 = load<F32>(frame, 212);
    value19 = value17 + load<F32>(frame, 220);
    value16 = value13 + 0.0f;
    real1 = value16;
    value8 = load<F32>(arg1, 768);
    real2 = value8;
    value18 = load<F32>(arg1, 752);
    real3 = value18;
    if (value17 > (real1 + (U32(value8 < value18) ? real2 : real3))) goto done20;
    if (value16 > value19) goto done20;
    value16 = value11 + value12;
    real1 = value16;
    value18 = load<F32>(arg1, 756);
    real3 = value18;
    if (value14 > (real1 + (U32(value10 < value18) ? value10 : real3))) goto done20;
    if (value15 < value16) goto done20;
    store<U8>(arg2, 48, 1u);
    value16 = load<F32>(arg2, 16);
    value18 = load<F32>(arg2, 0);
    value20 = value18 * 0.0f;
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + (value20 + (value11 * value8))));
    value21 = load<F32>(arg2, 20);
    value22 = value21 * 0.0f;
    value23 = load<F32>(arg2, 4);
    value24 = value23 * 0.0f;
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value22 + (value24 + value10)));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + (value20 + value8)));
    store<F32>(arg2, 0, (value16 + (value18 + (value8 * 0.0f))));
    store<F32>(arg2, 20, (value21 + (value24 + (value11 * value10))));
    store<F32>(arg2, 4, (value22 + (value23 + (value10 * 0.0f))));
    if (load<U8>(5775561u, 0)) {
        value6 = U32(load<U8>(5775560u, 0));
        goto done21;
    }
    store<U32>(frame, 0, 0u);
    value6 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value6 = value6 != 0u;
    store<U8>(5775560u, 0, value6);
done21:;
    if (!(value6 & 255u)) {
        value8 = 25.0f;
        word0 = U32(load<U8>(5775536u, 0)) != 0u;
        if (!U32(word0 | U32(S32(load<U32>(6568132u, 0)) > 0))) goto done23;
        if (load<U8>(5775537u, 0)) goto done23;
    }
    value8 = 50.0f;
done23:;
    owners759(arg2, value7, 0.0f, 0.0f, value8);
    word0 = load<U32>(arg1, 520);
    if (word0 != load<U32>(5438104u, 0)) goto done25;
    word0 = load<U8>(arg1, 512);
    if (!(word0 | load<U32>(arg1, 584))) goto done25;
    if (load<U32>(4643876u, 0) != 5u) goto done25;
    store<U32>(4643876u, 0, 0u);
done25:;
    store<U8>(arg2, 48, 1u);
    value20 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value20 + ((value8 * -0.0f) - (value10 * value11))));
    value21 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value21 + ((value16 * -0.0f) - (value18 * value11))));
    value11 = value20 * 0.0f;
    store<F32>(arg2, 12, (value11 + (value10 + (value8 * 0.0f))));
    value20 = value21 * 0.0f;
    store<F32>(arg2, 8, (value20 + (value18 + (value16 * 0.0f))));
    store<F32>(arg2, 4, (value11 + (value8 + (value10 * 0.0f))));
    store<F32>(arg2, 0, (value20 + (value16 + (value18 * 0.0f))));
    value6 = load<U32>(arg1, 724);
    value8 = load<F32>(arg1, 768);
done20:;
    value8 = value8 + 0.0f;
    switch ((value6 - 1u)) {
        case 0: goto done28;
        case 1: goto done27;
        default: goto done29;
    }
done29:;
    value10 = load<F32>(arg1, 812);
    real0 = 0.0f;
    goto done26;
done28:;
    value10 = load<F32>(arg1, 812);
    real0 = (value9 * 0.5f) - (value10 * 0.5f);
    goto done26;
done27:;
    value10 = load<F32>(arg1, 812);
    real0 = value9 - value10;
done26:;
    value11 = real0;
    value9 = value8 + value13;
    real1 = value9;
    value13 = load<F32>(arg1, 808);
    real2 = value13;
    value16 = load<F32>(arg1, 792);
    real3 = value16;
    if (value17 > (real1 + (U32(value13 < value16) ? real2 : real3))) goto done30;
    if (value9 > value19) goto done30;
    value9 = value11 + value12;
    real1 = value9;
    value12 = load<F32>(arg1, 796);
    real3 = value12;
    if (value14 > (real1 + (U32(value10 < value12) ? value10 : real3))) goto done30;
    if (value9 > value15) goto done30;
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value10 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    value13 = value12 + ((value10 * value8) + (value11 * value9));
    value14 = value12 * 0.0f;
    value12 = value14 + (value10 + (value9 * 0.0f));
    value15 = -value8;
    value10 = value14 + ((value10 * 0.0f) + value9);
    store<F32>(arg2, 16, (value13 + ((value12 * value15) - (value10 * value11))));
    value14 = value13 * 0.0f;
    store<F32>(arg2, 8, (value14 + ((value12 * 0.0f) + value10)));
    value13 = load<F32>(arg2, 20);
    value9 = load<F32>(arg2, 4);
    real2 = value9 * value8;
    value8 = load<F32>(arg2, 12);
    value17 = value13 + (real2 + (value11 * value8));
    value19 = value17 * 0.0f;
    value16 = value13 * 0.0f;
    value13 = value16 + (value9 + (value8 * 0.0f));
    value8 = value16 + ((value9 * 0.0f) + value8);
    store<F32>(arg2, 4, (value19 + (value13 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value14 + (value12 + (value10 * 0.0f))));
    store<F32>(arg2, 20, (value17 + ((value13 * value15) - (value8 * value11))));
    store<F32>(arg2, 12, (value19 + ((value13 * 0.0f) + value8)));
done30:;
    store<U64>(arg2, 0, load<U64>(frame, 296));
    store<U64>(arg2, 16, load<U64>(frame, 312));
    store<U64>(arg2, 8, load<U64>(frame, 304));
    store<U8>(arg2, 48, 1u);
    store<U64>(value5, 16, load<U64>(frame, 288));
    store<U64>(value5, 8, load<U64>(frame, 280));
    store<U64>(value5, 0, load<U64>(frame, 272));
    store<U8>(value5, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 176));
    store<U64>(value3, 8, load<U64>(frame, 168));
    store<U64>(value3, 0, load<U64>(frame, 160));
    store<U8>(value3, 48, 1u);
    store<U64>(value4, 16, load<U64>(frame, 88));
    store<U64>(value4, 8, load<U64>(frame, 80));
    store<U64>(value4, 0, load<U64>(frame, 72));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 320);
}

// 原函式 2300
void browserhooks2300(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    if (!input) goto done2;
    value2 = load<U32>(input, 0);
    word0 = value2;
    if (!word0) goto done2;
    value1 = load<U16>(input, 40);
    if (value1 > 4u) goto done2;
    if (value1 == 4u) goto done3;
    value1 = load<U32>(input, 152);
    if (!value1) goto done3;
    store<U16>(input, 42, 65535u);
    store<U64>(input, 44, load<U64>(426965u, 0));
    store<U64>(input, 52, load<U64>(426973u, 0));
    store<U64>(input, 60, load<U64>(426981u, 0));
    store<U64>(input, 68, load<U64>(426989u, 0));
    store<U64>(input, 74, load<U64>(426995u, 0));
    reinterpret_cast<void(*)(U32)>(value1)(input);
    value2 = load<U32>(input, 0);
done3:;
    browsercall4(value2);
    value2 = 0u;
    store<U32>(input, 0, 0u);
    freeblock(load<U32>(input, 12));
    freeblock(load<U32>(input, 8));
    freeblock(load<U32>(input, 176));
    freeblock(load<U32>(input, 180));
    freeblock(load<U32>(input, 184));
    value1 = load<U32>(input, 188);
    if (value1) {
        value3 = load<U32>(value1, 0);
        if (value3) {
            do {
                freeblock(value3);
                value1 = load<U32>(input, 188);
                ++value2;
                value3 = load<U32>((value1 + (value2 << 2)), 0u);
            } while (value3);
        }
        freeblock(value1);
    }
    freeblock(load<U32>(input, 192));
    freeblock(input);
done2:;
}

// 原函式 2313
void browserhooks2313(U32 arg1, U32 arg2, U32 arg3, F32 arg4, F32 arg5, F32 arg6, F32 arg7) {
    U32 frame = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word3;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 real0;
    frame = clientmem::pushframe(1472);
    owners418((frame + 1040u), arg3, arg4, arg5, arg6, arg7);
    store<U8>(frame, 1036, 0u);
    store<U8>(frame, 608, 0u);
    if (!load<U8>(5440140u, 0)) goto done2;
    store<U8>(frame, 1014, 0u);
    store<U32>(frame, 984, (frame + 920u));
    store<U32>(frame, 908, (frame + 876u));
    store<U64>(frame, 988, 137438953472ull);
    store<U64>(frame, 912, 274877906944ull);
    store<U8>((frame + 1032u), 0u, 0u);
    arg3 = frame + 1024u;
    store<U8>(arg3, 0, 0u);
    store<U16>(frame, 1012, 0u);
    store<U32>(frame, 1008, 4294967295u);
    store<U16>(frame, 996, 0u);
    store<U64>(frame, 868, 274877906944ull);
    store<U8>(frame, 1028, 0u);
    store<U8>(frame, 1016, 0u);
    store<U64>(frame, 1000, 4ull);
    value8 = frame + 608u;
    store<U32>(frame, 864, value8);
    value8 = browserhooks546(value8, 5439712u);
    arg3 = load<U8>(arg3, 0);
    word0 = arg3;
    if (word0 == U32(load<U8>(5440128u, 0))) {
        if (!arg3) goto done3;
        value9 = load<U32>(5440120u, 0);
        if (value9) {
            store<U32>(value9, 0, (load<U32>(value9, 0) + 1u));
        }
        arg3 = load<U32>(frame, 1016);
        store<U32>(frame, 1016, value9);
        if (!arg3) goto done6;
        value9 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value9 - 1u));
        if (value9 != 1u) goto done6;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done6:;
        store<U16>(value8, 412, U32(load<U16>(5440124u, 0)));
        goto done3;
    }
    if (arg3) {
        arg3 = load<U32>(frame, 1016);
        word0 = arg3;
        if (!word0) goto done8;
        value9 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, (value9 - 1u));
        if (value9 != 1u) goto done8;
        indirect371((arg3 + 4u));
        freeblock(arg3);
    done8:;
        store<U8>(frame, 1024, 0u);
        goto done3;
    }
    arg3 = load<U32>(5440120u, 0);
    if (arg3) {
        store<U32>(arg3, 0, (load<U32>(arg3, 0) + 1u));
    }
    store<U32>(frame, 1016, arg3);
    store<U16>(value8, 412, U32(load<U16>(5440124u, 0)));
    store<U8>(frame, 1024, 1u);
done3:;
    store<U8>(frame, 1036, 1u);
    owners585((frame + 176u), ((frame + 1040u) | 4u), value8);
    value8 = load<U32>(frame, 480);
    if (!load<U8>(frame, 600)) goto done10;
    arg3 = load<U32>(frame, 596);
    word0 = arg3;
    if (word0 == 4294967295u) goto done10;
    releasepathid(arg3);
    store<U32>(frame, 596, 4294967295u);
done10:;
    if (!load<U8>(frame, 592)) goto done11;
    arg3 = load<U32>(frame, 584);
    word0 = arg3;
    if (!word0) goto done11;
    value9 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value9 - 1u));
    if (value9 != 1u) goto done11;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done11:;
    if (!(U32(load<U8>(frame, 560)) & 1u)) goto done12;
    arg3 = load<U32>(frame, 552);
    word0 = arg3;
    if (!word0) goto done12;
    freeblock(arg3);
done12:;
    if (!(U32(load<U8>(frame, 484)) & 1u)) goto done13;
    arg3 = load<U32>(frame, 476);
    word0 = arg3;
    if (!word0) goto done13;
    freeblock(arg3);
done13:;
    if (!(U32(load<U8>(frame, 440)) & 1u)) goto done14;
    arg3 = load<U32>(frame, 432);
    word0 = arg3;
    if (!word0) goto done14;
    freeblock(arg3);
done14:;
    arg2 = U32(U32(value8 != 0u) & arg2);
    if (!load<U8>(frame, 1036)) goto done2;
    if (!load<U8>(frame, 1032)) goto done15;
    arg3 = load<U32>(frame, 1028);
    word0 = arg3;
    if (word0 == 4294967295u) goto done15;
    releasepathid(arg3);
    store<U32>(frame, 1028, 4294967295u);
done15:;
    if (!load<U8>(frame, 1024)) goto done16;
    arg3 = load<U32>(frame, 1016);
    word0 = arg3;
    if (!word0) goto done16;
    value8 = load<U32>(arg3, 0);
    store<U32>(arg3, 0, (value8 - 1u));
    if (value8 != 1u) goto done16;
    indirect371((arg3 + 4u));
    freeblock(arg3);
done16:;
    if (!(U32(load<U8>(frame, 992)) & 1u)) goto done17;
    arg3 = load<U32>(frame, 984);
    word0 = arg3;
    if (!word0) goto done17;
    freeblock(arg3);
done17:;
    if (!(U32(load<U8>(frame, 916)) & 1u)) goto done18;
    arg3 = load<U32>(frame, 908);
    word0 = arg3;
    if (!word0) goto done18;
    freeblock(arg3);
done18:;
    if (!(U32(load<U8>(frame, 872)) & 1u)) goto done2;
    arg3 = load<U32>(frame, 864);
    word0 = arg3;
    if (!word0) goto done2;
    freeblock(arg3);
done2:;
    owners426(arg1, (frame + 1040u));
    store<U8>(arg1, 632, arg2);
    word0 = load<U32>(arg1, 640);
    arg2 = strings463(arg1);
    word1 = load<U32>(arg2, 4);
    arg2 = load<U8>(arg2, 11);
    word0 = word0 > U32(U32(S32(S8(arg2)) < 0) ? word1 : arg2);
    if (!(!word0)) {
        arg2 = strings463(arg1);
        word1 = load<U32>(arg2, 4);
        arg2 = load<U8>(arg2, 11);
        store<U32>(arg1, 640, U32(U32(S32(S8(arg2)) < 0) ? word1 : arg2));
    }
    word0 = load<U32>(arg1, 644);
    arg2 = strings463(arg1);
    word1 = load<U32>(arg2, 4);
    arg2 = load<U8>(arg2, 11);
    word0 = word0 > U32(U32(S32(S8(arg2)) < 0) ? word1 : arg2);
    if (!(!word0)) {
        arg2 = strings463(arg1);
        word1 = load<U32>(arg2, 4);
        arg2 = load<U8>(arg2, 11);
        store<U32>(arg1, 644, U32(U32(S32(S8(arg2)) < 0) ? word1 : arg2));
    }
    if (load<U32>(arg1, 628) == 4294967295u) {
        arg2 = strings463(arg1);
        word1 = load<U32>(arg2, 0);
        word3 = S32(load<S8>(arg2, 11)) < 0;
        store<U32>(frame, 160, (word3 ? word1 : arg2));
        arg2 = browserint(4620760u, 4609864u, (frame + 160u));
        store<U32>(arg1, 628, arg2);
        if (arg2 == 4294967295u) goto done21;
    }
    if (load<U8>((frame + 1460u), 0u)) {
        arg2 = load<U32>(frame, 1452);
        goto done23;
    }
    owners471((frame + 608u), ((frame + 1040u) | 4u), 0u);
    if (!load<U8>(frame, 1460)) goto done25;
    arg2 = load<U32>(frame, 1452);
    word0 = arg2;
    if (!word0) goto done25;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done25;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done25:;
    store<U16>((frame + 1456u), 0u, U32(load<U16>(frame, 612)));
    arg2 = load<U32>(frame, 608);
    store<U32>(frame, 1452, arg2);
    store<U8>(frame, 1460, 1u);
done23:;
    recordwriters940((frame + 608u), arg2);
    word0 = U32(load<U8>(arg1, 701)) << 8;
    arg3 = word0 | (U32(load<U8>(arg1, 700)) << 16);
    value8 = U32(load<U8>(arg1, 702));
    value9 = load<U32>(5438096u, 0);
    real0 = load<F32>(arg1, 712);
    value12 = F64((real0 * load<F32>(frame, 1040)));
    real0 = load<F32>(frame, 620);
    arg4 = load<F32>(frame, 612);
    arg5 = real0 - arg4;
    real0 = load<F32>(frame, 616);
    arg6 = load<F32>(frame, 608);
    arg7 = real0 - arg6;
    value10 = load<U32>(arg1, 636);
    value11 = load<U32>(arg1, 628);
    if (load<U8>(5775561u, 0)) {
        arg2 = U32(load<U8>(5775560u, 0));
        goto done26;
    }
    store<U32>(frame, 144, 0u);
    arg2 = browserint(4626125u, 303300u, (frame + 144u));
    store<U8>(5775561u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775560u, 0, arg2);
done26:;
    arg3 = arg3 | value8;
    value8 = U32(arg1 == value9);
    value13 = value12 * 0.24;
    value14 = F64(arg5);
    value15 = F64(arg7);
    value16 = F64(arg4);
    value17 = F64(arg6);
    if (arg2) {
        store<U32>(frame, 128, 0u);
        word0 = (browserint(4626617u, 303300u, (frame + 128u))) != 0u;
        goto done28;
    }
    word0 = 0u;
done28:;
    arg2 = word0;
    value9 = U32(load<U8>(arg1, 634));
    store<U32>(frame, 124, U32(load<U8>(arg1, 632)));
    store<U32>(frame, 120, value9);
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 112, value10);
    store<F64>(frame, 104, value13);
    store<U32>(frame, 100, value8);
    store<U32>(frame, 96, arg3);
    store<F64>(frame, 88, value12);
    store<F64>(frame, 80, value14);
    store<F64>(frame, 72, value15);
    store<F64>((frame + 64u), 0u, value16);
    store<F64>(frame, 56, value17);
    store<U32>(frame, 48, value11);
    word0 = browserint(4621192u, 443500u, (frame + 48u));
done21:;
    arg2 = load<U32>(5438096u, 0);
    word1 = arg2;
    if (arg1 == word1) {
        store<U32>(frame, 32, load<U32>(arg1, 628));
        word0 = browserint(4622740u, 303300u, (frame + 32u));
        word0 = load<U32>(5438096u, 0);
        goto done30;
    }
    word0 = arg2;
done30:;
    if (word0 != arg1) goto done29;
    if (load<U8>(5774225u, 0)) goto done29;
    if (load<U8>(5774229u, 0)) goto done29;
    if (load<U8>(5775565u, 0)) {
        arg2 = U32(load<U8>(5775564u, 0));
        goto done31;
    }
    store<U32>(frame, 16, 0u);
    arg2 = browserint(4626467u, 303300u, (frame + 16u));
    store<U8>(5775565u, 0, 1u);
    arg2 = arg2 != 0u;
    store<U8>(5775564u, 0, arg2);
done31:;
    if (arg2 & 255u) {
        word0 = load<U8>(5774226u, 0);
        if ((word0 | U32(load<U8>(5774230u, 0)))) goto done33;
        goto done29;
    }
    word0 = load<U8>(5774224u, 0);
    if (!(word0 | U32(load<U8>(5774228u, 0)))) goto done29;
done33:;
    if (!load<U8>(5774516u, 0)) goto done29;
    arg2 = strings463(arg1);
    word0 = load<U32>(arg2, 4);
    arg2 = load<U8>(arg2, 11);
    arg2 = U32(U32(S32(S8(arg2)) < 0) ? word0 : arg2);
    if (!load<U32>(arg1, 640)) {
        if (load<U32>(arg1, 644) == arg2) goto done29;
    }
    arg3 = load<U32>(arg1, 628);
    word0 = arg3;
    if (word0 != 4294967295u) {
        store<U32>(frame, 8, arg2);
        store<U32>(frame, 4, 0u);
        store<U32>(frame, 0, arg3);
        word0 = browserint(4622312u, 443518u, frame);
    }
    store<U32>(arg1, 644, arg2);
    store<U32>(arg1, 640, 0u);
done29:;
    if (!U32(load<U8>((frame + 1468u), 0u))) goto done37;
    arg1 = load<U32>(frame, 1464);
    word0 = arg1;
    if (word0 == 4294967295u) goto done37;
    releasepathid(arg1);
    store<U32>(frame, 1464, 4294967295u);
done37:;
    if (!U32(load<U8>((frame + 1460u), 0u))) goto done38;
    arg1 = load<U32>((frame + 1452u), 0u);
    word0 = arg1;
    if (!word0) goto done38;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done38;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done38:;
    if (!(U32(load<U8>((frame + 1428u), 0u)) & 1u)) goto done39;
    arg1 = load<U32>((frame + 1420u), 0u);
    word0 = arg1;
    if (!word0) goto done39;
    freeblock(arg1);
done39:;
    if (!(U32(load<U8>((frame + 1352u), 0u)) & 1u)) goto done40;
    arg1 = load<U32>((frame + 1344u), 0u);
    word0 = arg1;
    if (!word0) goto done40;
    freeblock(arg1);
done40:;
    if (!(U32(load<U8>((frame + 1308u), 0u)) & 1u)) goto done41;
    arg1 = load<U32>((frame + 1300u), 0u);
    word0 = arg1;
    if (!word0) goto done41;
    freeblock(arg1);
done41:;
    clientmem::popframe(frame, 1472);
}

// 原函式 2348
U32 browserhooks2348() {
    U32 value0 = 0, frame = 0, value2 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(5775561u, 0)) {
        value2 = U32(load<U8>(5775560u, 0));
        goto done2;
    }
    store<U32>(frame, 0, 0u);
    value0 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value2 = value0 != 0u;
    store<U8>(5775560u, 0, value2);
done2:;
    value0 = 1u;
    if (value2) goto done4;
    value0 = 0u;
    if (S32(load<U32>(6568132u, 0)) <= 0) {
        if (!load<U8>(5775536u, 0)) goto done4;
    }
    value0 = U32(!load<U8>(5775537u, 0));
done4:;
    clientmem::popframe(frame, 16);
    return value0;
}

// 原函式 2352
void browserhooks2352(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(32);
    if (S32(arg3) <= 0) goto done4;
    value6 = arg2 + arg3;
    value5 = arg3;
    value4 = arg2;
    do {
        value4 = recordreaders492(value4, 58u, value5);
        word0 = value4;
        if (!word0) goto done4;
        if (!(U32(load<U8>(value4, 0)) != 58u)) goto branch6;
        ++value4;
        value5 = value6 - value4;
        word0 = value5;
    } while (S32(word0) > 0);
    goto done4;
branch6:;
    if (value4 == value6) goto done4;
    value5 = value4 - arg2;
    word0 = value5;
    if (!(word0 != 4294967295u)) {
    done4:;
        store<U16>(arg1, 0, 0u);
        goto done2;
    }
    value7 = U32(arg3 < value5) ? arg3 : value5;
    recordwriters596((frame + 16u), arg2, (arg2 + value7), (frame + 28u));
    value4 = load<U32>(frame, 20);
    word0 = value4;
    if (word0 == 28u) goto done8;
    if (value4 == 68u) goto done8;
    value4 = load<U32>(frame, 28);
    word0 = value4;
    if ((word0 - 85u) > 4294967211u) goto done7;
    store<U16>(arg1, 0, 0u);
    goto done2;
done8:;
    value4 = 0u;
    if (!load<U8>(5582772u, 0)) {
        mobusers2560();
        store<U8>(5582772u, 0, 1u);
    }
    buffers2558((frame + 16u), (U64(arg2) | (U64(value7) << (32ull & 63))));
    word0 = load<U32>(frame, 16);
    word1 = load<U32>(5582748u, 0);
    if (word0 == (word1 + load<U32>(5582760u, 0))) goto done7;
    word0 = load<U32>(frame, 20);
    value4 = U32(load<U8>(word0, 8));
done7:;
    if (arg3 > value5) {
        ++value5;
        arg2 = arg2 + value5;
        recordwriters596((frame + 16u), arg2, value6, (frame + 28u));
        value6 = load<U32>(frame, 20);
        if (value6 == 28u) goto done13;
        if (value6 == 68u) goto done13;
        value5 = load<U32>(frame, 28);
        word0 = value5;
        if (!(word0 < 10u)) {
            store<U16>(arg1, 0, 0u);
            goto done2;
        done13:;
            store<U32>(frame, 8, arg2);
            store<U32>(frame, 12, (arg3 - value5));
            store<U64>(frame, 0, load<U64>(frame, 8));
            buffers2578((frame + 16u), frame);
            if (!load<U8>(frame, 17)) goto done10;
            value5 = U32(load<U8>(frame, 16));
        }
        store<U16>(arg1, 0, ((value4 & 255u) | (value5 << 8)));
        goto done2;
    }
    abortapp();
    __builtin_trap();
done10:;
    store<U16>(arg1, 0, 0u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2358
void browserhooks2358(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, frame = 0, value10 = 0, value11 = 0, word0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 allocatedblock4;
    U32 word1, word2;
    F64 value12 = 0, value13 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(32);
    if (load<U8>(5440256u, 0)) {
        time_ms = clockms();
        if ((time_ms - load<F64>(5440248u, 0)) < 240000.0) goto done2;
    }
    store<F64>(5440248u, 0, clockms());
    if (!load<U8>(5440256u, 0)) {
        store<U8>(5440256u, 0, 1u);
    }
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) {
        value1 = load<U32>(input, 0);
        value3 = newblock(28u);
        store<U32>(value3, 12, 0u);
        store<U32>(value3, 0, 4429636u);
        store<U64>(value3, 4, 0ull);
        input = allocblock(64u);
        store<U32>(value3, 24, input);
        store<U32>(value3, 20, 64u);
        store<U16>(input, 0, 596u);
        store<U32>(value3, 16, 2u);
        value10 = load<U32>(value1, 1420);
        store<U32>(value1, 1420, (value10 + 1u));
        input = load<U32>((value1 + 1412u), 0u);
        word0 = input;
        value11 = load<U32>(value1, 1408);
        value6 = value11 + 1u;
        word1 = value6;
        if (word0 < word1) {
            value2 = input ? (input << 1) : 4u;
            do {
                input = value2;
                value2 = input << 1;
            } while (input < value6);
            value7 = load<U32>((value1 + 1416u), 0u);
            allocatedblock = allocblock((input << 4));
            if (load<U32>(value1, 1408)) {
                value2 = 0u;
                do {
                    value4 = value2 << 4;
                    value5 = allocatedblock + value4;
                    value4 = value4 + value7;
                    store<U32>(value5, 0, load<U32>(value4, 0));
                    store<U32>(value5, 4, load<U32>(value4, 4));
                    store<U32>(value5, 8, load<U32>(value4, 8));
                    store<U64>(value4, 4, 0ull);
                    store<U8>(value5, 12, U32(load<U8>(value4, 12)));
                    indirect534(value4);
                    ++value2;
                    word0 = value2;
                } while (word0 < load<U32>(value1, 1408));
            }
            freeblock(value7);
            store<U32>(value1, 1416, allocatedblock);
            store<U32>(value1, 1412, input);
        }
        input = (load<U32>((value1 + 1416u), 0u)) + (value11 << 4);
        store<U32>(input, 4, (value3 + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, value3);
        store<U32>(value1, 1408, value6);
        goto done2;
    }
    clientstate::ensurediscovery();
    if (clientstate::discoveryactive::get()) {
        value4 = 1u;
        do {
            if (value4 == 1u) goto done16;
            value3 = value1 & 255u;
            word0 = value3;
            if (word0 > 8u) goto done16;
            value5 = value4 * 10u;
            value2 = value3 + 1u;
            if ((1u - value1) & 1u) {
                value2 = value2 & 255u;
                word2 = load<U32>((((value2 + value5) << 2) + 5650824u), 0u);
                value1 = U32(word2 ? U32(U32(value2 < value3) ? value3 : value2) : value1);
                value2 = value3 + 2u;
            }
            if (value3 == 8u) goto done16;
            do {
                value6 = value1 & 255u;
                value3 = value2 & 255u;
                word2 = load<U32>((((value3 + value5) << 2) + 5650824u), 0u);
                value3 = word2 ? U32(U32(value3 < value6) ? value6 : value3) : value1;
                value6 = value3 & 255u;
                value1 = (value2 + 1u) & 255u;
                word2 = load<U32>((((value1 + value5) << 2) + 5650824u), 0u);
                value1 = U32(word2 ? U32(U32(value1 < value6) ? value6 : value1) : value3);
                value2 = value2 + 2u;
                word0 = value2;
            } while (word0 != 10u);
        done16:;
            ++value4;
            word0 = value4;
        } while (word0 != 119u);
        if ((value1 & 255u) > 3u) goto done13;
        value1 = load<U32>(input, 0);
        value3 = newblock(28u);
        store<U32>(value3, 12, 0u);
        store<U32>(value3, 0, 4429636u);
        store<U64>(value3, 4, 0ull);
        input = allocblock(64u);
        store<U32>(value3, 24, input);
        store<U32>(value3, 20, 64u);
        store<U16>(input, 0, 852u);
        store<U32>(value3, 16, 2u);
        value10 = load<U32>(value1, 1420);
        store<U32>(value1, 1420, (value10 + 1u));
        input = load<U32>((value1 + 1412u), 0u);
        word0 = input;
        value11 = load<U32>(value1, 1408);
        value6 = value11 + 1u;
        word1 = value6;
        if (word0 < word1) {
            value2 = input ? (input << 1) : 4u;
            do {
                input = value2;
                value2 = input << 1;
            } while (input < value6);
            value7 = load<U32>((value1 + 1416u), 0u);
            allocatedblock2 = allocblock((input << 4));
            if (load<U32>(value1, 1408)) {
                value2 = 0u;
                do {
                    value4 = value2 << 4;
                    value5 = allocatedblock2 + value4;
                    value4 = value4 + value7;
                    store<U32>(value5, 0, load<U32>(value4, 0));
                    store<U32>(value5, 4, load<U32>(value4, 4));
                    store<U32>(value5, 8, load<U32>(value4, 8));
                    store<U64>(value4, 4, 0ull);
                    store<U8>(value5, 12, U32(load<U8>(value4, 12)));
                    indirect534(value4);
                    ++value2;
                    word0 = value2;
                } while (word0 < load<U32>(value1, 1408));
            }
            freeblock(value7);
            store<U32>(value1, 1416, allocatedblock2);
            store<U32>(value1, 1412, input);
        }
        input = (load<U32>((value1 + 1416u), 0u)) + (value11 << 4);
        store<U32>(input, 4, (value3 + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, value3);
        store<U32>(value1, 1408, value6);
        goto done2;
    }
    value1 = load<U32>(input, 0);
    value3 = newblock(28u);
    store<U32>(value3, 12, 0u);
    store<U32>(value3, 0, 4429636u);
    store<U64>(value3, 4, 0ull);
    input = allocblock(64u);
    store<U32>(value3, 24, input);
    store<U32>(value3, 20, 64u);
    store<U16>(input, 0, 1108u);
    store<U32>(value3, 16, 2u);
    value10 = load<U32>(value1, 1420);
    store<U32>(value1, 1420, (value10 + 1u));
    input = load<U32>((value1 + 1412u), 0u);
    word0 = input;
    value11 = load<U32>(value1, 1408);
    value6 = value11 + 1u;
    word1 = value6;
    if (word0 < word1) {
        value2 = input ? (input << 1) : 4u;
        do {
            input = value2;
            value2 = input << 1;
        } while (input < value6);
        value7 = load<U32>((value1 + 1416u), 0u);
        allocatedblock3 = allocblock((input << 4));
        if (load<U32>(value1, 1408)) {
            value2 = 0u;
            do {
                value4 = value2 << 4;
                value5 = allocatedblock3 + value4;
                value4 = value4 + value7;
                store<U32>(value5, 0, load<U32>(value4, 0));
                store<U32>(value5, 4, load<U32>(value4, 4));
                store<U32>(value5, 8, load<U32>(value4, 8));
                store<U64>(value4, 4, 0ull);
                store<U8>(value5, 12, U32(load<U8>(value4, 12)));
                indirect534(value4);
                ++value2;
                word0 = value2;
            } while (word0 < load<U32>(value1, 1408));
        }
        freeblock(value7);
        store<U32>(value1, 1416, allocatedblock3);
        store<U32>(value1, 1412, input);
    }
    input = (load<U32>((value1 + 1416u), 0u)) + (value11 << 4);
    store<U32>(input, 4, (value3 + 12u));
    store<U32>(input, 0, value10);
    store<U8>(input, 12, 1u);
    store<U32>(input, 8, value3);
    store<U32>(value1, 1408, value6);
    goto done2;
done13:;
    value13 = clockms();
    if (load<U8>(4648928u, 0)) {
        value12 = load<F64>(4648920u, 0);
        goto done27;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 0, 0u);
        value2 = browserint(4614215u, 303300u, frame);
        store<U8>(4648913u, 0, 1u);
        value2 = value2 != 0u;
        store<U8>(4648912u, 0, value2);
        goto done29;
    }
    value2 = U32(load<U8>(4648912u, 0));
done29:;
    value12 = browserdouble(((value2 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value12);
done27:;
    if ((value13 - value12) < 180000.0) {
        value1 = load<U32>(input, 0);
        value3 = newblock(28u);
        store<U32>(value3, 12, 0u);
        store<U32>(value3, 0, 4429636u);
        store<U64>(value3, 4, 0ull);
        input = allocblock(64u);
        store<U32>(value3, 24, input);
        store<U32>(value3, 20, 64u);
        store<U16>(input, 0, 1108u);
        store<U32>(value3, 16, 2u);
        value10 = load<U32>(value1, 1420);
        store<U32>(value1, 1420, (value10 + 1u));
        input = load<U32>((value1 + 1412u), 0u);
        word0 = input;
        value11 = load<U32>(value1, 1408);
        value6 = value11 + 1u;
        word1 = value6;
        if (word0 < word1) {
            value2 = input ? (input << 1) : 4u;
            do {
                input = value2;
                value2 = input << 1;
            } while (input < value6);
            value7 = load<U32>((value1 + 1416u), 0u);
            allocatedblock4 = allocblock((input << 4));
            if (load<U32>(value1, 1408)) {
                value2 = 0u;
                do {
                    value4 = value2 << 4;
                    value5 = allocatedblock4 + value4;
                    value4 = value4 + value7;
                    store<U32>(value5, 0, load<U32>(value4, 0));
                    store<U32>(value5, 4, load<U32>(value4, 4));
                    store<U32>(value5, 8, load<U32>(value4, 8));
                    store<U64>(value4, 4, 0ull);
                    store<U8>(value5, 12, U32(load<U8>(value4, 12)));
                    indirect534(value4);
                    ++value2;
                    word0 = value2;
                } while (word0 < load<U32>(value1, 1408));
            }
            freeblock(value7);
            store<U32>(value1, 1416, allocatedblock4);
            store<U32>(value1, 1412, input);
        }
        input = (load<U32>((value1 + 1416u), 0u)) + (value11 << 4);
        store<U32>(input, 4, (value3 + 12u));
        store<U32>(input, 0, value10);
        store<U8>(input, 12, 1u);
        store<U32>(input, 8, value3);
        store<U32>(value1, 1408, value6);
        goto done2;
    }
    if (load<U8>(5650793u, 0)) {
        store<U8>(5440168u, 0, 1u);
        store<F64>(6303152u, 0, (clockms() + 10000.0));
        if (!load<U8>(6303160u, 0)) {
            store<U8>(6303160u, 0, 1u);
        }
        input = load<U32>(input, 0);
        value2 = newblock(28u);
        store<U32>(value2, 12, 0u);
        store<U32>(value2, 0, 4429636u);
        store<U64>(value2, 4, 0ull);
        value1 = allocblock(64u);
        store<U32>(value2, 24, value1);
        store<U32>(value2, 20, 64u);
        store<U16>(value1, 0, 1364u);
        store<U32>(value2, 16, 2u);
        value4 = load<U32>(input, 1420);
        store<U32>(input, 1420, (value4 + 1u));
        value1 = load<U32>(input, 1408);
        value3 = value1 + 1u;
        word0 = value3;
        if (word0 > (load<U32>((input + 1412u), 0u))) {
            owners545((input + 1408u), value3);
        }
        value1 = (load<U32>((input + 1416u), 0u)) + (value1 << 4);
        store<U32>(value1, 4, (value2 + 12u));
        store<U32>(value1, 0, value4);
        store<U8>(value1, 12, 1u);
        store<U32>(value1, 8, value2);
        store<U32>(input, 1408, value3);
        goto done2;
    }
    value2 = browserint(4624603u, 4601969u, 0u);
    input = load<U32>(input, 0);
    if (!value2) {
        store<U8>(frame, 24, 1u);
        owners2298(input, (frame + 24u));
        goto done2;
    }
    store<U8>(frame, 16, 0u);
    owners2298(input, (frame + 16u));
    store<U8>(5440168u, 0, 1u);
    store<F64>(6303152u, 0, (clockms() + 10000.0));
    if (load<U8>(6303160u, 0)) goto done2;
    store<U8>(6303160u, 0, 1u);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2366
void browserhooks2366(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(arg1, 8);
    value4 = value2 + 1u;
    word0 = value4;
    if (word0 > load<U32>(arg1, 4)) goto done3;
    word0 = load<U32>(arg1, 0) + value2;
    value2 = U32(load<U8>(word0, 0));
    value3 = load<U32>(arg1, 12);
    value6 = value3 + 1u;
    store<U32>(arg1, 12, value6);
    value2 = value2 & (1u << (value3 & 31));
    if (value6 == 8u) {
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 12, 0u);
        if ((value2 & 255u)) goto done4;
        goto done3;
    }
    if (!(value2 & 255u)) goto done3;
done4:;
    if (!load<U8>(arg2, 24)) goto done6;
    textview{arg2, 12}.release();
    textview{arg2}.release();
done6:;
    store<U64>(arg2, 0, 0ull);
    store<U8>(arg2, 24, 1u);
    store<U64>(arg2, 16, 0ull);
    store<U64>(arg2, 8, 0ull);
    if (!load<U32>(arg1, 12)) {
        value6 = load<U32>(arg1, 8);
        goto done8;
    }
    store<U32>(arg1, 12, 0u);
    value6 = load<U32>(arg1, 8) + 1u;
    store<U32>(arg1, 8, value6);
done8:;
    value8 = load<U32>(arg1, 0);
    value3 = value8 + value6;
    value4 = value3;
    word0 = value4;
    value10 = load<U32>(arg1, 4);
    if (value6 >= value10) goto done10;
    value7 = value8 + value10;
    value2 = value6;
    value4 = value3;
    do {
        value9 = value2 + 1u;
        store<U32>(arg1, 8, value9);
        if (!U32(load<U8>((value2 + value8), 0u))) goto done10;
        ++value4;
        value2 = value9;
        word0 = value2;
    } while (word0 != value10);
    value4 = value7;
done10:;
    value7 = value4 - value3;
    word0 = value7;
    if (word0 >= 4294967280u) goto done12;
    if (value7 <= 10u) {
        store<U8>(frame, 11, value7);
        value2 = frame;
        goto done13;
    }
    value9 = (value7 + 16u) & 4294967280u;
    value2 = newblock(value9);
    store<U32>(frame, 8, (value9 | 2147483648u));
    store<U32>(frame, 0, value2);
    store<U32>(frame, 4, value7);
done13:;
    if (value3 == value4) goto done15;
    value9 = (value4 - (value6 + value8)) & 7u;
    if (value9) {
        value7 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value3, 0)));
            ++value2;
            ++value3;
            ++value7;
            word0 = value7;
        } while (word0 != value9);
    }
    if ((((value6 ^ 4294967295u) + value4) - value8) < 7u) goto done15;
    do {
        store<U8>(value2, 0, U32(load<U8>(value3, 0)));
        store<U8>(value2, 1, U32(load<U8>(value3, 1)));
        store<U8>(value2, 2, U32(load<U8>(value3, 2)));
        store<U8>(value2, 3, U32(load<U8>(value3, 3)));
        store<U8>(value2, 4, U32(load<U8>(value3, 4)));
        store<U8>(value2, 5, U32(load<U8>(value3, 5)));
        store<U8>(value2, 6, U32(load<U8>(value3, 6)));
        store<U8>(value2, 7, U32(load<U8>(value3, 7)));
        value2 = value2 + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != value4);
done15:;
    store<U8>(value2, 0, 0u);
    textview{arg2}.release();
    store<U64>(arg2, 0, load<U64>(frame, 0));
    store<U32>(arg2, 8, load<U32>(frame, 8));
    if (!load<U32>(arg1, 12)) {
        value6 = load<U32>(arg1, 8);
        goto done20;
    }
    store<U32>(arg1, 12, 0u);
    value6 = load<U32>(arg1, 8) + 1u;
    store<U32>(arg1, 8, value6);
done20:;
    value8 = load<U32>(arg1, 0);
    value3 = value8 + value6;
    value4 = value3;
    word0 = value4;
    value10 = load<U32>(arg1, 4);
    if (value6 >= value10) goto done22;
    value7 = value8 + value10;
    value2 = value6;
    value4 = value3;
    do {
        value9 = value2 + 1u;
        store<U32>(arg1, 8, value9);
        if (!U32(load<U8>((value2 + value8), 0u))) goto done22;
        ++value4;
        value2 = value9;
        word0 = value2;
    } while (word0 != value10);
    value4 = value7;
done22:;
    arg1 = value4 - value3;
    word0 = arg1;
    if (word0 >= 4294967280u) goto done12;
    if (arg1 <= 10u) {
        store<U8>(frame, 11, arg1);
        value2 = frame;
        goto done24;
    }
    value7 = (arg1 + 16u) & 4294967280u;
    value2 = newblock(value7);
    store<U32>(frame, 8, (value7 | 2147483648u));
    store<U32>(frame, 0, value2);
    store<U32>(frame, 4, arg1);
done24:;
    if (value3 == value4) goto done26;
    value7 = (value4 - (value6 + value8)) & 7u;
    if (value7) {
        arg1 = 0u;
        do {
            store<U8>(value2, 0, U32(load<U8>(value3, 0)));
            ++value2;
            ++value3;
            ++arg1;
            word0 = arg1;
        } while (word0 != value7);
    }
    if ((((value6 ^ 4294967295u) + value4) - value8) < 7u) goto done26;
    do {
        store<U8>(value2, 0, U32(load<U8>(value3, 0)));
        store<U8>(value2, 1, U32(load<U8>(value3, 1)));
        store<U8>(value2, 2, U32(load<U8>(value3, 2)));
        store<U8>(value2, 3, U32(load<U8>(value3, 3)));
        store<U8>(value2, 4, U32(load<U8>(value3, 4)));
        store<U8>(value2, 5, U32(load<U8>(value3, 5)));
        store<U8>(value2, 6, U32(load<U8>(value3, 6)));
        store<U8>(value2, 7, U32(load<U8>(value3, 7)));
        value2 = value2 + 8u;
        value3 = value3 + 8u;
        word0 = value3;
    } while (word0 != value4);
done26:;
    store<U8>(value2, 0, 0u);
    textview{arg2, 12}.release();
    store<U64>(arg2, 12, load<U64>(frame, 0));
    store<U32>(arg2, 20, load<U32>(frame, 8));
    goto done2;
done12:;
    abortapp();
    __builtin_trap();
done3:;
    if (!load<U8>(arg2, 24)) goto done2;
    textview{arg2, 12}.release();
    textview{arg2}.release();
    store<U8>(arg2, 24, 0u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 2407
void browserhooks2407(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal0, decimal1;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 word1, word2;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, real5;
    value6 = stackptr + 4294967232u;
    stackptr = value6;
    if (!arg3) goto branch2;
    value9 = load<U32>(arg1, 8);
    word0 = load<U32>(arg1, 0);
    value8 = load<U32>(word0, 0);
    value4 = load<F64>(value8, 168);
    switch ((arg3 - 2u)) {
        case 0: goto done7;
        case 1: goto done8;
        case 2: goto done3;
        case 3: goto done6;
        default: goto done3;
    }
done8:;
    value3 = value4 * 0.3137254901960784;
    minimum = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum;
    store<F64>(value8, 168, value3);
    setopacity(load<U32>(value8, 228), F32(value3));
    goto done3;
done7:;
    value3 = value4 * 0.3137254901960784;
    minimum2 = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum2;
    store<F64>(value8, 168, value3);
    setopacity(load<U32>(value8, 228), F32(value3));
    decimal1 = load<F64>(6263064u, 0);
    word2 = load<U32>(arg1, 4);
    value3 = decimal1 + ((F64(load<F32>(word2, 0)) * 20.0) / 1000.0);
    store<F64>(6263064u, 0, value3);
    value11 = F32(value3);
    value5 = clockms();
    if (!(load<U8>(4648928u, 0))) {
        if (!load<U8>(4648913u, 0)) {
            store<U32>(value6, 0, 0u);
            value7 = browserint(4614215u, 303300u, value6);
            store<U8>(4648913u, 0, 1u);
            value7 = value7 != 0u;
            store<U8>(4648912u, 0, value7);
            goto done9;
        }
        value7 = U32(load<U8>(4648912u, 0));
    done9:;
        value3 = browserdouble((value7 ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value3);
        goto done4;
    done6:;
        value3 = value4 * 0.1568627450980392;
        minimum3 = __builtin_wasm_min_f64(value3, 1.0);
        value3 = U32(value3 < 0.0) ? 0.0 : minimum3;
        store<F64>(value8, 168, value3);
        setopacity(load<U32>(value8, 228), F32(value3));
        value5 = clockms();
        if (!load<U8>(4648928u, 0)) {
            if (!load<U8>(4648913u, 0)) {
                store<U32>(value6, 16, 0u);
                value7 = browserint(4614215u, 303300u, (value6 + 16u));
                store<U8>(4648913u, 0, 1u);
                value7 = value7 != 0u;
                store<U8>(4648912u, 0, value7);
                goto done13;
            }
            value7 = U32(load<U8>(4648912u, 0));
        done13:;
            value3 = browserdouble((value7 ? 4614279u : 4614309u), 4601969u, 0u);
            store<U8>(4648928u, 0, 1u);
            store<F64>(4648920u, 0, value3);
            goto done11;
        }
        value3 = load<F64>(4648920u, 0);
    done11:;
        value3 = value5 - value3;
        decimal0 = values453((value3 * 0.0004), 6.283185307179586);
        value5 = trigsine(decimal0);
        value12 = F32((values453((value3 * 0.0001321), 6.283185307179586)));
        value13 = F32((value5 * 50.0));
        value11 = sinef(value12) * value13;
        value12 = cosinef(value12) * value13;
        goto done3;
    }
    value3 = load<F64>(4648920u, 0);
done4:;
    value12 = value11 + 0.0f;
    decimal1 = values453(((value5 - value3) * 0.0004), 6.283185307179586);
    value11 = value11 + (F32((trigsine(decimal1) * 50.0)));
done3:;
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    value7 = load<U32>(value9, 24);
    value10 = load<U32>(value9, 20);
    store<U8>(value6, 52, 0u);
    store<U32>(value6, 32, arg3);
    value13 = F32(S32(value10));
    store<F32>(value6, 56, value13);
    value14 = F32(S32(value7));
    store<F32>(value6, 60, value14);
    value15 = load<F32>(value9, 4);
    store<F32>(value6, 28, (value11 + load<F32>(value9, 8)));
    store<F32>(value6, 24, (value12 + value15));
    value11 = value14 / 1080.0f;
    value12 = value13 / 1920.0f;
    real5 = (U32(value11 > value12) ? value11 : value12) * load<F32>(value9, 12);
    word0 = mapusers1073(arg2, arg1, (value6 + 56u), (value6 + 32u), (value6 + 24u), real5);
    arg1 = load<U8>(value6, 52);
    if (arg1 != 255u) {
        word0 = value6 + 24u;
        word1 = value6 + 32u;
        word2 = load<U32>(((arg1 << 2) + 4429408u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(value6, 52, 255u);
    minimum4 = __builtin_wasm_min_f64(value4, 1.0);
    value3 = U32(value4 < 0.0) ? 0.0 : minimum4;
    store<F64>(value8, 168, value3);
    setopacity(load<U32>(value8, 228), F32(value3));
branch2:;
    clientmem::popframe(value6, 64);
}

// 原函式 2424
U32 browserhooks2424(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 allocatedblock;
    U32 allocatedblock2;
    U32 allocatedblock3;
    U32 value8 = 0, value9 = 0, scratch10 = 0, frame = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, word0, word1;
    U64 value16 = 0, value17 = 0, value18 = 0, wide1, wide0;
    frame = clientmem::pushframe(16);
    store<U32>(arg1, 96, 0u);
    store<U32>(arg1, 72, 0u);
    store<U32>(arg1, 48, 0u);
    store<U32>(arg1, 24, 0u);
    if (!load<U8>(6236040u, 0)) {
        store<U32>(6236012u, 0, 4424144u);
        store<U32>(6236016u, 0, 0u);
        store<U32>(6236020u, 0, 0u);
        store<U32>(6236024u, 0, 0u);
        store<U32>(6236028u, 0, 0u);
        allocatedblock = newblock(16u);
        store<U8>(allocatedblock, 12, 1u);
        store<U32>(allocatedblock, 0, 4424168u);
        store<U64>(allocatedblock, 4, 0ull);
        store<U32>(6236036u, 0, allocatedblock);
        store<U32>(6236032u, 0, (allocatedblock + 12u));
        store<U8>(6236040u, 0, 1u);
    }
    value2 = arg1 * 1540483477u;
    value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ 1866966612u;
    value2 = ((value2 >> 13) ^ value2) * 1540483477u;
    value16 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value16 = (value16 >> (32ull & 63)) ^ value16;
    value18 = (value16 & 127ull) * 72340172838076673ull;
    value12 = U32(value16);
    value2 = value12 >> 7;
    value4 = load<U32>(6236016u, 0);
    value5 = load<U32>(6236012u, 0);
    value3 = load<U32>(6236024u, 0);
repeat5:;
    value2 = value2 & value3;
    value17 = load<U64>((value5 + value2), 0u);
    value16 = value17 ^ value18;
    value16 = ((value16 ^ 18446744073709551615ull) & (value16 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value16)) {
        do {
            value6 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value2) & value3;
            word1 = value6;
            if ((load<U32>((value4 + (word1 << 2)), 0u)) == arg1) goto done6;
            value16 = (value16 - 1ull) & value16;
            wide0 = value16;
        } while (wide0 != 0ull);
    }
    word0 = ((value17 & ((value17 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (!(word0)) {
        value7 = value7 + 8u;
        value2 = value7 + value2;
        goto repeat5;
    done6:;
        if (value6 != 4294967295u) goto done3;
    }
    value3 = 0u;
    scratch10 = clientmem::pushframe(16);
    value4 = load<U32>(6236012u, 0);
    value5 = load<U32>(6236024u, 0);
    value2 = value5 & (value12 >> 7);
    value16 = load<U64>((value4 + value2), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value3 = value3 + 8u;
            value2 = (value3 + value2) & value5;
            value16 = load<U64>((value4 + value2), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value16;
        } while (!wide0);
    }
    value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value2) & value5;
    value3 = load<U32>(6236028u, 0);
    if (value3) goto done11;
    value3 = 0u;
    if (U32(load<U8>((value2 + value4), 0u)) == 254u) goto done11;
    value7 = 0u;
    value2 = load<U32>(6236024u, 0);
    word0 = value2;
    if (!word0) {
        owners2423(1u);
        goto done12;
    }
    word0 = load<U32>(6236020u, 0);
    if (word0 <= U32(U32(value2 == 7u) ? 3u : ((value2 - (value2 >> 3)) >> 1))) {
        word0 = 6236028u;
        value3 = load<U32>(6236012u, 0);
        value5 = load<U32>(6236024u, 0);
        value4 = value3 + value5;
        value6 = value4 + 1u;
        word1 = value6;
        if (word1 != value3) {
            value2 = value3;
            value8 = value5 - 7u;
            value9 = ((value8 >> 3) + 1u) & 3u;
            if (value9) {
                do {
                    value16 = load<U64>(value2, 0) & 9259542123273814144ull;
                    store<U64>(value2, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                    value2 = value2 + 8u;
                    ++value7;
                    word1 = value7;
                } while (word1 != value9);
            }
            if (value8 <= 23u) goto done17;
            do {
                value16 = load<U64>(value2, 0) & 9259542123273814144ull;
                store<U64>(value2, 0, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value16 = load<U64>(value2, 8) & 9259542123273814144ull;
                store<U64>(value2, 8, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value16 = load<U64>(value2, 16) & 9259542123273814144ull;
                store<U64>(value2, 16, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value16 = load<U64>(value2, 24) & 9259542123273814144ull;
                store<U64>(value2, 24, (((value16 >> (7ull & 63)) + (value16 ^ 18446744073709551615ull)) & 18374403900871474942ull));
                value2 = value2 + 32u;
                word1 = value2;
            } while (word1 != value6);
        }
        value16 = load<U64>(value3, 0);
        store<U8>(value4, 0, 255u);
        store<U64>(value4, 1, value16);
        if (!value5) {
            word1 = 0u;
            goto done15;
        done17:;
            value16 = load<U64>(value3, 0);
            store<U8>(value4, 0, 255u);
            store<U64>(value4, 1, value16);
        }
        value8 = value5 & 7u;
        value6 = 0u;
        value9 = load<U32>(6236016u, 0);
        do {
            value14 = value3 + value6;
            if (U32(load<U8>(value14, 0)) != 254u) goto done23;
            value13 = value9 + (value6 << 2);
            value2 = load<U32>(value13, 0) * 1540483477u;
            value2 = (((value2 >> 24) ^ value2) * 1540483477u) ^ 1866966612u;
            value2 = ((value2 >> 13) ^ value2) * 1540483477u;
            value16 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
            value15 = U32(((value16 >> (32ull & 63)) ^ value16));
            value4 = (value15 >> 7) & value5;
            value2 = value4;
            word1 = value2;
            value16 = load<U64>((value3 + value4), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            if (!value16) {
                value7 = 0u;
                value2 = value4;
                do {
                    value7 = value7 + 8u;
                    value2 = (value7 + value2) & value5;
                    value16 = load<U64>((value3 + value2), 0u);
                    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
                    wide1 = value16;
                } while (!wide1);
            }
            value2 = ((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value2) & value5;
            if ((((value2 - value4) ^ (value6 - value4)) & value5) <= 7u) {
                value2 = value15 & 127u;
                store<U8>(value14, 0, value2);
                store<U8>((((value5 & (value6 - 8u)) + value8) + value3), 1u, value2);
                goto done23;
            }
            value4 = value2 + value3;
            value7 = U32(load<U8>(value4, 0));
            word1 = value4;
            value4 = value15 & 127u;
            store<U8>(word1, 0, value4);
            store<U8>((((value5 & (value2 - 8u)) + value8) + value3), 1u, value4);
            if (value7 == 128u) {
                store<U32>((value9 + (value2 << 2)), 0u, load<U32>(value13, 0));
                store<U8>(value14, 0, 128u);
                store<U8>((((value5 & (value6 - 8u)) + value8) + value3), 1u, 128u);
                goto done23;
            }
            value4 = load<U32>(value13, 0);
            value2 = value9 + (value2 << 2);
            store<U32>(value13, 0, load<U32>(value2, 0));
            store<U32>(value2, 0, value4);
            --value6;
        done23:;
            ++value6;
            word1 = value6;
        } while (word1 != value5);
        word1 = U32(value5 == 7u) ? 6u : (value5 - (value5 >> 3));
    done15:;
        store<U32>(word0, 0, (word1 - load<U32>(6236020u, 0)));
        goto done12;
    }
    owners2423(((value2 << 1) | 1u));
done12:;
    value2 = 0u;
    value5 = load<U32>(6236012u, 0);
    value4 = load<U32>(6236024u, 0);
    value3 = value4 & (value12 >> 7);
    value16 = load<U64>((value5 + value3), 0u);
    value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value16) {
        do {
            value2 = value2 + 8u;
            value3 = (value2 + value3) & value4;
            value16 = load<U64>((value5 + value3), 0u);
            value16 = (value16 & ((value16 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value16;
        } while (!wide0);
    }
    store<U32>(scratch10, 12, value2);
    store<U32>(scratch10, 8, (((U32(U64(__builtin_ctzg(value16, 64))) >> 3) + value3) & value4));
    value2 = load<U32>(scratch10, 8);
    value3 = load<U32>(6236028u, 0);
    value4 = load<U32>(6236012u, 0);
done11:;
    store<U32>(6236020u, 0, (load<U32>(6236020u, 0) + 1u));
    store<U32>(6236028u, 0, U32(value3 - U32(U32(load<U8>((value2 + value4), 0u)) == 128u)));
    clientmem::popframe(scratch10, 16);
    store<U32>((load<U32>(6236016u, 0) + (value2 << 2)), 0u, arg1);
    value3 = load<U32>(6236012u, 0);
    value4 = value12 & 127u;
    store<U8>((value2 + value3), 0u, value4);
    value5 = load<U32>(6236024u, 0);
    store<U8>((value3 + ((value5 & (value2 - 8u)) + (value5 & 7u))), 1u, value4);
    if (load<U8>(6236040u, 0)) goto done3;
    store<U32>(6236012u, 0, 4424144u);
    store<U32>(6236016u, 0, 0u);
    store<U32>(6236020u, 0, 0u);
    store<U32>(6236024u, 0, 0u);
    store<U32>(6236028u, 0, 0u);
    allocatedblock2 = newblock(16u);
    store<U8>(allocatedblock2, 12, 1u);
    store<U32>(allocatedblock2, 0, 4424168u);
    store<U64>(allocatedblock2, 4, 0ull);
    store<U32>(6236036u, 0, allocatedblock2);
    store<U32>(6236032u, 0, (allocatedblock2 + 12u));
    store<U8>(6236040u, 0, 1u);
done3:;
    store<U8>(load<U32>(6236032u, 0), 0u, 0u);
    allocatedblock3 = newblock(16u);
    store<U8>(allocatedblock3, 12, 1u);
    store<U32>(allocatedblock3, 0, 4424168u);
    store<U64>(allocatedblock3, 4, 0ull);
    store<U32>(6236032u, 0, (allocatedblock3 + 12u));
    value2 = load<U32>(6236036u, 0);
    store<U32>(6236036u, 0, allocatedblock3);
    if (!value2) goto done30;
    value3 = load<U32>(value2, 4);
    store<U32>(value2, 4, (value3 - 1u));
    if (value3) goto done30;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value2);
done30:;
    store<U32>(frame, 0, arg2);
    store<U32>(arg1, 0, browserint(4612512u, 4609864u, frame));
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 2435
void browserhooks2435(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value9 = 0, word0;
    value3 = load<U32>(arg1, 4);
    value5 = load<U32>(arg1, 0);
    value6 = S32((value3 - value5)) >> (4 & 31);
    value4 = value6 + 1u;
    word0 = value4;
    if (word0 >= 268435456u) goto done5;
    value7 = load<U32>(arg1, 8) - value5;
    value9 = S32(value7) >> (3 & 31);
    value7 = U32(value7 < 2147483632u) ? U32(U32(value4 < value9) ? value9 : value4) : 268435455u;
    if (value7) {
        if (value7 >= 268435456u) goto done4;
        value8 = newblock((value7 << 4));
    }
    value4 = (value6 << 4) + value8;
    store<U32>(value4, 0, 4u);
    allocatedblock = newblock(12u);
    store<U32>(allocatedblock, 8, 0u);
    store<U64>(allocatedblock, 0, 0ull);
    if (arg2 != arg3) {
        value5 = arg3 - arg2;
        if (S32(value5) < 0) goto done5;
        value3 = newblock(value5);
        store<U32>(allocatedblock, 0, value3);
        store<U32>(allocatedblock, 8, (value3 + (U32(S32(value5) >> (4 & 31)) << 4)));
        do {
            value3 = browserhooks450(value3, arg2) + 16u;
            arg2 = arg2 + 16u;
            word0 = arg2;
        } while (word0 != arg3);
        store<U32>(allocatedblock, 4, value3);
        value5 = load<U32>(arg1, 0);
        value3 = load<U32>(arg1, 4);
    }
    arg2 = value8 + (value7 << 4);
    store<U32>(value4, 8, allocatedblock);
    arg3 = value4 + 16u;
    if (!(value3 == value5)) {
        do {
            value3 = value3 - 16u;
            value4 = browserhooks450((value4 - 16u), value3);
        } while (value3 != value5);
        store<U32>(arg1, 8, arg2);
        arg2 = load<U32>(arg1, 4);
        store<U32>(arg1, 4, arg3);
        value3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, value4);
        if (arg2 == value3) goto done2;
        do {
            arg2 = owners420((arg2 - 16u));
            word0 = arg2;
        } while (word0 != value3);
        goto done2;
    done5:;
        abortapp();
        __builtin_trap();
    done4:;
        browserhooks413();
        __builtin_trap();
    }
    store<U32>(arg1, 8, arg2);
    store<U32>(arg1, 4, arg3);
    store<U32>(arg1, 0, value4);
done2:;
    if (value3) {
        freeblock(value3);
    }
}

// 原函式 2436
void browserhooks2436(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0;
    frame = clientmem::pushframe(16);
    value8 = load<U32>(arg1, 0);
    value10 = arg2 - value8;
    value11 = U32(S32(value10) >> (4 & 31));
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value5 = load<U32>(arg1, 8);
    if (word0 < value5) {
        if (arg2 == value3) {
            store<U32>(arg1, 4, (browserhooks450(arg2, arg3) + 16u));
            goto done4;
        }
        value6 = value3;
        value4 = value3 - 16u;
        word1 = value4;
        if (value3 > word1) {
            value5 = value4;
            do {
                value6 = browserhooks450(value6, value5) + 16u;
                value5 = value5 + 16u;
                word0 = value5;
            } while (word0 < value3);
        }
        store<U32>(arg1, 4, value6);
        if ((arg2 + 16u) != value3) {
            do {
                value5 = value3 - 16u;
                arg1 = value4 - 16u;
                if (value3 != value4) {
                    value6 = browserhooks450(frame, arg1);
                    value4 = load<U32>(value5, 0);
                    store<U32>(value5, 0, load<U32>(value6, 0));
                    store<U32>(value6, 0, value4);
                    value3 = value3 - 8u;
                    value12 = load<F64>(value3, 0);
                    store<U64>(value3, 0, load<U64>(frame, 8));
                    store<F64>(frame, 8, value12);
                    word0 = owners420(value6);
                }
                value3 = value5;
                value4 = arg1;
                word0 = value4;
            } while (word0 != arg2);
        }
        if (arg2 == arg3) goto done4;
        arg3 = browserhooks450(frame, arg3);
        arg1 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, arg1);
        arg1 = value8 + (value11 << 4);
        value12 = load<F64>(arg1, 8);
        store<U64>(arg1, 8, load<U64>(arg3, 8));
        store<F64>(arg3, 8, value12);
        word0 = owners420(arg3);
        goto done4;
    }
    value4 = U32(S32((value3 - value8)) >> (4 & 31)) + 1u;
    word0 = value4;
    if (!(word0 >= 268435456u)) {
        value5 = value5 - value8;
        value3 = S32(value5) >> (3 & 31);
        value3 = U32(value5 < 2147483632u) ? U32(U32(value3 > value4) ? value3 : value4) : 268435455u;
        if (value3) {
            if (value3 >= 268435456u) goto done2;
            word0 = newblock((value3 << 4));
            goto done12;
        }
        word0 = 0u;
    done12:;
        value9 = word0;
        value6 = value9 + (value3 << 4);
        value4 = value9 + (value11 << 4);
        if (value3 != value11) goto done13;
        if (S32(value10) > 0) {
            value4 = value4 + ((sdiv<S32>((U32(S32(value10) >> (4 & 31)) + 1u), 4294967294u)) << 4);
            goto done13;
        }
        value4 = U32(arg2 == value8) ? 1u : U32(S32(value10) >> (3 & 31));
        word0 = value4;
        if (word0 >= 268435456u) goto done2;
        value5 = value4 << 4;
        value3 = newblock(value5);
        value6 = value3 + value5;
        value4 = value3 + ((value4 << 2) & 4294967280u);
        if (!value9) goto done13;
        freeblock(value9);
    done13:;
        arg3 = browserhooks450(value4, arg3);
        value5 = arg3;
        word0 = value5;
        value4 = load<U32>(arg1, 0);
        word1 = value4;
        if (arg2 != word1) {
            value5 = arg3;
            value3 = arg2;
            do {
                value3 = value3 - 16u;
                value5 = browserhooks450((value5 - 16u), value3);
            } while (value3 != value4);
        }
        value3 = arg3 + 16u;
        arg3 = load<U32>(arg1, 4);
        if (arg2 != arg3) {
            do {
                value3 = browserhooks450(value3, arg2) + 16u;
                arg2 = arg2 + 16u;
                word0 = arg2;
            } while (word0 != arg3);
            arg2 = load<U32>(arg1, 4);
        }
        store<U32>(arg1, 8, value6);
        store<U32>(arg1, 4, value3);
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, value5);
        if (arg2 != arg3) {
            do {
                arg2 = owners420((arg2 - 16u));
                word0 = arg2;
            } while (word0 != arg3);
            arg2 = arg3;
        }
        if (!arg2) goto done4;
        freeblock(arg2);
    done4:;
        clientmem::popframe(frame, 16);
        return;
    }
    abortapp();
    __builtin_trap();
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2453
void browserhooks2453(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1, word2;
    U64 value12 = 0;
    frame = clientmem::pushframe(80);
    value1 = strings463(input);
    word0 = load<U32>(value1, 4);
    value1 = load<U8>(value1, 11);
    word1 = value1;
    if (!(U32(S32(S8(value1)) < 0) ? word0 : word1)) goto branch3;
    value1 = load<U32>(input, 628);
    word0 = value1;
    if (word0 == 4294967295u) {
        value2 = load<U32>(input, 644);
        value1 = load<U32>(input, 640);
        goto done4;
    }
    store<U32>(frame, 48, value1);
    store<U32>(frame, 52, (frame + 64u));
    store<U32>(frame, 56, (frame + 76u));
    word0 = browserint(4622086u, 443514u, (frame + 48u));
    value1 = load<U32>(frame, 64);
    value2 = load<U32>(frame, 76);
    store<U32>(input, 644, value2);
    store<U32>(input, 640, value1);
done4:;
    if (value1 != value2) {
        value3 = load<U32>(input, 628);
        word0 = value3;
        if (word0 != 4294967295u) {
            store<U32>(frame, 32, value3);
            store<U32>(frame, 36, (frame + 64u));
            store<U32>(frame, 40, (frame + 76u));
            word0 = browserint(4622086u, 443514u, (frame + 32u));
            value1 = load<U32>(frame, 64);
            value2 = load<U32>(frame, 76);
            store<U32>(input, 644, value2);
            store<U32>(input, 640, value1);
        }
        value3 = textview{input, 656}.size(value5);
        word0 = value3;
        word1 = value1;
        value12 = load<U64>(input, 640);
        value1 = value1 > value2;
        value6 = value1 ? word1 : (U32((value12 >> (32ull & 63))));
        word1 = value6;
        if (word0 < word1) goto done2;
        value7 = load<U32>(input, 656);
        store<U32>(frame, 72, 0u);
        store<U64>(frame, 64, 0ull);
        value8 = frame + 64u;
        value9 = value3 - value6;
        value1 = value1 ? value2 : U32(value12);
        value3 = U32(value1 > value3) ? value3 : value1;
        reservetext(value8, (value9 + value3));
        value2 = value5 ? value7 : (input + 656u);
        word0 = appendtextbytes(value8, value2, value3);
        value3 = appendtextbytes(word0, (value2 + value6), value9);
        textview{input, 656}.release();
        store<U64>(input, 656, load<U64>(value3, 0));
        store<U32>(input, 664, load<U32>(value3, 8));
        if (value1 == load<U32>(input, 640)) {
            if (load<U32>(input, 644) == value1) goto done6;
        }
        value3 = load<U32>(input, 628);
        word0 = value3;
        if (word0 != 4294967295u) {
            store<U32>(frame, 24, value1);
            store<U32>(frame, 20, value1);
            store<U32>(frame, 16, value3);
            word0 = browserint(4622312u, 443518u, (frame + 16u));
        }
        goto done7;
    }
    if (!value2) {
        value1 = 0u;
        goto done6;
    }
    if (load<U8>(5775565u, 0)) {
        value1 = U32(load<U8>(5775564u, 0));
        goto done14;
    }
    store<U32>(frame, 0, 0u);
    value1 = browserint(4626467u, 303300u, frame);
    store<U8>(5775565u, 0, 1u);
    value1 = value1 != 0u;
    store<U8>(5775564u, 0, value1);
done14:;
    if (value1 & 255u) {
        word0 = load<U8>(5774226u, 0);
        if ((word0 | U32(load<U8>(5774230u, 0)))) goto done17;
        goto done16;
    }
    word0 = load<U8>(5774224u, 0);
    if (!(word0 | U32(load<U8>(5774228u, 0)))) goto done16;
done17:;
    value6 = input + 656u;
    value7 = load<U32>(input, 640);
    value3 = value7;
    word0 = value3;
repeat19:;
    if (!value3) {
        value9 = load<U32>(input, 660);
        value8 = 0u;
        value2 = load<U8>(input, 667);
        value10 = value2;
        word0 = value10;
        goto done21;
    }
    value2 = strings463(input);
    value3 = 0u;
    value8 = load<U32>(input, 640);
    value1 = value8 - 1u;
    word0 = value1;
    if (!word0) goto done23;
    word0 = load<U32>(value2, 0);
    word2 = S32(load<S8>(value2, 11)) < 0;
    value2 = word2 ? word0 : value2;
    do {
        if ((U32(load<U8>((value1 + value2), 0u)) & 192u) != 128u) {
            value3 = value1;
            goto done23;
        }
        --value1;
    } while (value1);
done23:;
    word0 = load<U32>(input, 656);
    value2 = load<U8>(input, 667);
    value10 = S32((value2 << 24)) >> (24 & 31);
    value1 = S32(value10) < 0;
    word2 = value1;
    value9 = load<U32>(input, 660);
    word1 = value9;
    if (recordwriters1228(((word2 ? word0 : value6) + value3), ((value1 ? word1 : value2) - value3), (frame + 64u))) {
        value1 = 0u;
        value3 = load<U32>(frame, 64);
        value11 = U32(U32((value3 - 48u) < 10u) | U32(((value3 | 32u) - 97u) < 26u));
        if (value3 == 95u) goto done26;
        if (value11) goto done26;
    }
    value1 = 1u;
done26:;
    switch (value5) {
        case 0: goto done31;
        case 1: goto done31;
        case 2: goto done30;
        case 3: goto done28;
        default: goto done29;
    }
done31:;
    value5 = value1 ? 1u : 3u;
    goto done20;
done30:;
    value5 = value1 ? 4u : 2u;
    goto done20;
done29:;
    value5 = 4u;
    if (!value1) goto done21;
    goto done20;
done28:;
    value5 = 3u;
    if (!value1) goto done20;
done21:;
    value3 = S32(S8(value10)) < 0;
    value1 = value3 ? value9 : value2;
    word0 = value1;
    if (word0 < value7) goto done2;
    value2 = load<U32>(input, 656);
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    value5 = frame + 64u;
    value8 = U32(value1 < value8) ? value1 : value8;
    value1 = value1 - value7;
    reservetext(value5, (value8 + value1));
    value3 = value3 ? value2 : value6;
    word0 = appendtextbytes(value5, value3, value8);
    value1 = appendtextbytes(word0, (value3 + value7), value1);
    if (S32(load<S8>(input, 667)) < 0) {
        freeblock(load<U32>(value6, 0));
    }
    store<U64>(value6, 0, load<U64>(value1, 0));
    store<U32>(value6, 8, load<U32>(value1, 8));
    value1 = load<U32>(input, 640);
    store<U32>(input, 644, value1);
    goto done6;
done20:;
    value2 = strings463(input);
    value3 = 0u;
    value1 = load<U32>(input, 640) - 1u;
    if (value1) {
        word0 = load<U32>(value2, 0);
        word2 = S32(load<S8>(value2, 11)) < 0;
        value2 = word2 ? word0 : value2;
        do {
            if ((U32(load<U8>((value1 + value2), 0u)) & 192u) != 128u) {
                value3 = value1;
                store<U32>(input, 640, value3);
                goto repeat19;
            }
            --value1;
        } while (value1);
    }
    store<U32>(input, 640, 0u);
    goto repeat19;
done16:;
    value1 = 0u;
    word0 = load<U32>(input, 656);
    value5 = load<U8>(input, 667);
    value7 = S32(S8(value5)) < 0;
    value3 = value7 ? word0 : (input + 656u);
    value8 = load<U32>(input, 660);
    value6 = load<U32>(input, 640);
    value2 = value6 - 1u;
    word0 = value2;
    if (!word0) goto done36;
    do {
        if ((U32(load<U8>((value2 + value3), 0u)) & 192u) != 128u) {
            value1 = value2;
            goto done36;
        }
        --value2;
    } while (value2);
done36:;
    value2 = value7 ? value8 : value5;
    word0 = value2;
    if (word0 < value6) goto done2;
    store<U32>(frame, 72, 0u);
    store<U64>(frame, 64, 0ull);
    value5 = frame + 64u;
    value7 = U32(value1 > value2) ? value2 : value1;
    value2 = value2 - value6;
    reservetext(value5, (value7 + value2));
    word0 = appendtextbytes(value5, value3, value7);
    value3 = appendtextbytes(word0, (value3 + value6), value2);
    textview{input, 656}.release();
    store<U64>(input, 656, load<U64>(value3, 0));
    store<U32>(input, 664, load<U32>(value3, 8));
done7:;
    store<U32>(input, 644, value1);
    store<U32>(input, 640, value1);
done6:;
    store<U32>(input, 648, value1);
    store<U32>(input, 652, value1);
branch3:;
    clientmem::popframe(frame, 80);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2478
void browserhooks2478(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, frame = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2;
    F32 value13 = 0, value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0, value18 = 0;
    frame = clientmem::pushframe(32);
    if (!(arg2 != arg3)) goto branch3;
    value11 = load<U32>(arg1, 8);
repeat4:;
    value4 = arg2;
    value6 = arg3 - value4;
    word0 = value6;
    if (!word0) goto done5;
    value14 = load<F32>(value11, 0);
    value13 = value14 * 0.11999999731779099f;
    value13 = value13 + value13;
    if (__builtin_fabsf(value13) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done6;
    }
    word0 = 2147483648u;
done6:;
    value16 = F64(S32((word0 << 1)));
    word0 = load<U32>(arg1, 4);
    value17 = F64(load<F32>(word0, 0));
    do {
        value5 = load<U32>(4649508u, 0);
        value13 = load<F32>(value5, 72);
        applytransform(value5);
        store<F32>(value5, 72, value14);
        setfontsize(load<U32>(value5, 228), value14);
        value15 = load<F32>(value5, 72);
        applytransform(value5);
        store<F64>(frame, 0, F64(value15));
        store<U32>(frame, 8, arg2);
        value3 = value6 >> 1;
        value7 = value4 + value3;
        store<U32>(frame, 12, (value7 - arg2));
        value18 = browserdouble(4614462u, 442978u, frame);
        applytransform(value5);
        store<F32>(value5, 72, value13);
        setfontsize(load<U32>(value5, 228), value13);
        value5 = (value18 + value16) > value17;
        value4 = value5 ? value4 : (value7 + 1u);
        value6 = value5 ? value3 : (value6 + (value3 ^ 4294967295u));
    } while (value6);
    if (arg3 == value4) goto done5;
    if (arg2 == value4) goto done5;
    do {
        value6 = value4;
        value4 = load<U8>(value6, 0);
        word0 = value4;
        if (word0 == 10u) {
            value4 = value6;
            goto done5;
        }
        if (value4 == 32u) {
            value4 = value6;
            goto done5;
        }
        value4 = value6 - 1u;
        value5 = load<S8>(value4, 0);
        word0 = value5;
        if ((word0 - 44u) < 3u) {
            value3 = 1u;
            goto done13;
        }
        if ((value5 & 4294967232u) == 4294967168u) goto done12;
        value7 = arg3 - value4;
        word1 = value7;
        if (S32((recordwriters1228(value4, word1, (frame + 28u)))) <= 0) goto done12;
        value3 = load<U32>(frame, 28);
        word0 = value3;
        if (word0 < 101u) goto done12;
        if (value3 == 8203u) {
            value3 = 3u;
            goto done13;
        }
        if (value3 >= 13056u) {
            if (value3 > 13311u) goto done20;
            goto done17;
        }
        if (!(value3 < 12032u)) {
            if (value3 <= 12255u) goto done17;
            if (!(value3 < 12288u)) {
                if ((value3 - 12544u) >= 192u) goto done17;
                if (value3 < 12549u) goto done12;
                if ((value3 - 12589u) > 114u) goto done17;
                if (!value7) goto done12;
                value5 = 0u;
                if (value3 >= 12688u) goto done16;
                goto done12;
            done20:;
                if (value3 >= 65072u) {
                    if (value3 <= 65103u) goto done17;
                    if (value3 < 194560u) goto done22;
                    if (!value7) goto done12;
                    value5 = 0u;
                    if (value3 <= 195103u) goto done16;
                    goto done12;
                }
                if (value3 >= 63744u) {
                    if (!value7) goto done12;
                    value5 = 0u;
                    if (value3 <= 64255u) goto done16;
                    goto done12;
                }
                if (value3 < 19968u) goto done17;
                if (!value7) goto done12;
                value5 = 0u;
                if (value3 <= 40959u) goto done16;
                goto done12;
            done22:;
                if (value3 < 131072u) goto done12;
                if (value3 < 173783u) goto done17;
                if (value3 < 173824u) goto done12;
                if (value3 < 177984u) goto done17;
                if (!value7) goto done12;
                value5 = 0u;
                if (value3 <= 178207u) goto done16;
                goto done12;
            }
            if (!value7) goto done12;
            value5 = 0u;
            if (value3 >= 12272u) goto done16;
            goto done12;
        }
        if (value3 >= 11904u) goto done17;
        if (value3 < 3202u) goto done12;
        if (!value7) goto done12;
        value5 = 0u;
        if (value3 <= 3314u) goto done16;
        goto done12;
    done17:;
        value5 = 0u;
        if (!value7) goto done12;
    done16:;
        do {
            value3 = value5 + 1u;
            word1 = value3;
            if (!(value7 != word1)) goto branch26;
            value9 = value5 + value6;
            value5 = value3;
        } while ((U32(load<U8>(value9, 0)) & 192u) == 128u);
        goto done13;
    branch26:;
        value3 = value7;
        word0 = value3;
        if (!word0) goto done12;
    done13:;
        value4 = arg3 - value6;
        value5 = value3 - 1u;
        value4 = U32(value6 + U32(U32(value4 < value5) ? value4 : value5));
        goto done5;
    done12:;
    } while (arg2 != value4);
    value4 = arg2;
done5:;
    if (arg2 != value4) goto done27;
    value5 = arg2;
    if (arg3 == value4) goto done27;
    do {
        value4 = load<U8>(value5, 0);
        word0 = value4;
        if (word0 == 10u) {
            value4 = value5;
            goto done27;
        }
        if (value4 == 32u) {
            value4 = value5;
            goto done27;
        }
        value6 = arg3 - value5;
        if ((U32(S32((value4 << 24)) >> (24 & 31)) - 44u) < 3u) {
            value4 = 1u;
            goto done32;
        }
        if ((value4 & 192u) == 128u) goto done31;
        if (S32((recordwriters1228(value5, value6, (frame + 28u)))) <= 0) goto done31;
        value3 = load<U32>(frame, 28);
        word0 = value3;
        if (word0 < 101u) goto done31;
        if (value3 == 8203u) {
            value4 = 3u;
            goto done32;
        }
        if (value3 >= 13056u) {
            if (value3 > 13311u) goto done39;
            goto done36;
        }
        if (!(value3 < 12032u)) {
            if (value3 <= 12255u) goto done36;
            if (!(value3 < 12288u)) {
                if ((value3 - 12544u) >= 192u) goto done36;
                if (value3 < 12549u) goto done31;
                if ((value3 - 12589u) > 114u) goto done36;
                if (value3 >= 12688u) goto done36;
                goto done31;
            done39:;
                if (value3 >= 65072u) {
                    if (value3 <= 65103u) goto done36;
                    if (value3 < 194560u) goto done41;
                    if (!value6) goto done31;
                    value4 = 0u;
                    if (value3 <= 195103u) goto done35;
                    goto done31;
                }
                if (value3 >= 63744u) {
                    if (!value6) goto done31;
                    value4 = 0u;
                    if (value3 <= 64255u) goto done35;
                    goto done31;
                }
                if (value3 < 19968u) goto done36;
                if (!value6) goto done31;
                value4 = 0u;
                if (value3 <= 40959u) goto done35;
                goto done31;
            done41:;
                if (value3 < 131072u) goto done31;
                if (value3 < 173783u) goto done36;
                if (value3 < 173824u) goto done31;
                if (value3 < 177984u) goto done36;
                if (!value6) goto done31;
                value4 = 0u;
                if (value3 <= 178207u) goto done35;
                goto done31;
            }
            if (!value6) goto done31;
            value4 = 0u;
            if (value3 >= 12272u) goto done35;
            goto done31;
        }
        if (value3 >= 11904u) goto done36;
        if (value3 < 3202u) goto done31;
        if (!value6) goto done31;
        value4 = 0u;
        if (value3 <= 3314u) goto done35;
        goto done31;
    done36:;
        value4 = 0u;
        if (!value6) goto done31;
    done35:;
        do {
            ++value4;
            word1 = value4;
            if (!(value6 != word1)) goto branch45;
        } while ((U32(load<U8>((value4 + value5), 0u)) & 192u) == 128u);
        goto done32;
    branch45:;
        if (!value6) goto done31;
        value4 = value6;
    done32:;
        value4 = U32(value5 + U32(U32(value4 > value6) ? value6 : value4));
        goto done27;
    done31:;
        ++value5;
        word0 = value5;
    } while (word0 != arg3);
    value4 = arg3;
done27:;
    if (arg2 != value4) goto done46;
    value5 = (arg2 + arg3) - value4;
    value4 = arg2;
    do {
        ++value4;
        word1 = value4;
        if (arg3 == word1) {
            value4 = value5;
            goto done46;
        }
    } while ((U32(load<U8>(value4, 0)) & 192u) == 128u);
done46:;
    value3 = load<U32>(arg1, 0);
    value7 = load<U32>(value3, 0);
    value6 = load<U32>(value7, 0);
    word0 = value6;
    value5 = load<U32>(value3, 4);
    word1 = value5;
    if (word0 >= load<U32>(word1, 20)) {
        value9 = value5 + 20u;
        do {
            owners2477(value9, value5);
            value7 = load<U32>(value3, 0);
            value6 = load<U32>(value7, 0);
            word0 = value6;
        } while (word0 >= load<U32>(value5, 20));
    }
    value5 = load<U32>(value5, 28) + (value6 * 48u);
    value9 = value5 + 20u;
    word0 = textview{value5, 20}.size(value12);
    value10 = value4 - arg2;
    word1 = value10;
    if (word0 == word1) {
        if (arg2 == value4) goto done51;
        word0 = load<U32>(value5, 20);
        if (!(comparebytes((value12 ? word0 : value9), arg2, value10))) goto done51;
    }
    if (load<U8>(value5, 4)) {
        store<U8>(value5, 4, 0u);
    }
    if (load<U8>(value5, 16)) {
        store<U8>(value5, 16, 0u);
    }
    assigntextbytes(value9, arg2, value10);
    value7 = load<U32>(value3, 0);
    value6 = load<U32>(value7, 0);
done51:;
    store<U32>(value7, 0, (value6 + 1u));
    if (arg3 == value4) goto done2;
    arg2 = (arg3 + value4) - value4;
    do {
        value5 = load<U8>(value4, 0);
        word0 = value5;
        if (word0 == 32u) goto done57;
        if (value5 == 10u) goto done57;
        arg2 = value4;
        goto done56;
    done57:;
        ++value4;
        word0 = value4;
    } while (word0 != arg3);
done56:;
    if (arg2 != arg3) goto repeat4;
    goto done2;
branch3:;
    arg2 = load<U32>(arg1, 0);
    value3 = load<U32>(arg2, 0);
    value4 = load<U32>(value3, 0);
    word0 = value4;
    arg1 = load<U32>(arg2, 4);
    word1 = arg1;
    if (word0 >= load<U32>(word1, 20)) {
        arg3 = arg1 + 20u;
        do {
            owners2477(arg3, arg1);
            value3 = load<U32>(arg2, 0);
            value4 = load<U32>(value3, 0);
            word0 = value4;
        } while (word0 >= load<U32>(arg1, 20));
    }
    arg3 = load<U32>(arg1, 28);
    arg1 = arg3 + (value4 * 48u);
    word0 = load<U32>((arg1 + 24u), 0u);
    value5 = load<U8>(arg1, 31);
    word1 = value5;
    value5 = S32((value5 << 24)) >> (24 & 31);
    word2 = value5;
    if (U32(S32(word2) < 0) ? word0 : word1) {
        if (load<U8>(arg1, 4)) {
            store<U8>(arg1, 4, 0u);
        }
        arg3 = arg3 + (value4 * 48u);
        word0 = arg3;
        if (load<U8>((word0 + 16u), 0u)) {
            store<U8>(arg3, 16, 0u);
        }
        if (S32(value5) < 0) {
            value4 = load<U32>(arg1, 20);
            store<U32>(arg1, 24, 0u);
            goto done63;
        }
        value4 = arg1 + 20u;
        store<U8>(arg1, 31, 0u);
    done63:;
        store<U8>(value4, 0, 0u);
        value3 = load<U32>(arg2, 0);
        value4 = load<U32>(value3, 0);
    }
    store<U32>(value3, 0, (value4 + 1u));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 2487
void browserhooks2487(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0;
    U64 value4 = 0;
    F32 value5 = 0, value6 = 0;
    frame = clientmem::pushframe(16);
    if (load<U8>(arg2, 16)) {
        value4 = load<U64>(arg2, 8);
        goto done2;
    }
    value2 = load<U32>(4649508u, 0);
    value5 = load<F32>((value2 + 72u), 0u);
    value6 = load<F32>(arg2, 44);
    applytransform(value2);
    store<F32>(value2, 72, value6);
    setfontsize(load<U32>(value2, 228), value6);
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 0, 0u);
    if (!(!browserint(4614591u, 303300u, frame))) {
        store<U8>(4649505u, 0, 1u);
        goto done6;
    }
    if (!(!load<U8>(4649505u, 0))) {
    done6:;
        browserhooks915((frame + 8u), load<F32>(value2, 72));
        value4 = load<U64>(frame, 8);
        store<U64>(arg2, 8, value4);
        if (load<U8>(arg2, 16)) goto done4;
        store<U8>(arg2, 16, 1u);
        goto done4;
    }
    browserhooks915((frame + 8u), load<F32>(value2, 72));
    value4 = load<U64>(frame, 8);
done4:;
    applytransform(value2);
    store<F32>(value2, 72, value5);
    setfontsize(load<U32>(value2, 228), value5);
done2:;
    store<U64>(arg1, 0, value4);
    clientmem::popframe(frame, 16);
}

// 原函式 2497
U32 browserhooks2497(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    value1 = load<U32>(input, 0);
    store<U32>(input, 0, 0u);
    if (value1) {
        value3 = load<U32>(value1, 228);
        if (value3 != 4294967295u) {
            value2 = load<U32>(value1, 200);
            if (value2) {
                store<U32>(value2, 196, load<U32>(value1, 196));
                goto done5;
            }
            if (load<U32>(clientmem::activehead, 0) != value1) goto done5;
            store<U32>(clientmem::activehead, 0, load<U32>(value1, 196));
        done5:;
            value4 = load<U32>(value1, 196);
            if (value4) {
                store<U32>(value4, 200, value2);
            }
            store<U64>(value1, 196, 0ull);
            releasecanvasid(value3);
            store<U32>(value1, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(value1, 196)) goto done2;
        if (load<U32>(value1, 200)) goto done2;
        if (load<U32>(clientmem::activehead, 0) == value1) goto done2;
        freeblock(value1);
    }
    return input;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2500
void browserhooks2500(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg1, 0);
    word0 = load<U32>(value4, 4);
    value4 = load<U8>(value4, 11);
    word1 = value4;
    if (U32(S32(S8(value4)) < 0) ? word0 : word1) goto done3;
    if (arg3 >= 4294967280u) goto done2;
    if (arg3 >= 11u) {
        value4 = (arg3 + 16u) & 4294967280u;
        value6 = newblock(value4);
        store<U32>(frame, 40, (value4 | 2147483648u));
        store<U32>(frame, 32, value6);
        store<U32>(frame, 36, arg3);
        goto done5;
    }
    store<U8>(frame, 43, arg3);
    value6 = frame + 32u;
    if (arg3) {
    done5:;
        word0 = copymemory(value6, arg2, arg3);
    }
    value4 = 0u;
    store<U8>((arg3 + value6), 0u, 0u);
    arg2 = load<U32>(frame, 32);
    value6 = load<U32>(frame, 36);
    arg3 = load<U8>(frame, 43);
    value8 = S32((arg3 << 24)) >> (24 & 31);
    value5 = S32(value8) < 0;
    value7 = value5 ? value6 : arg3;
    if (value7) {
        arg2 = value5 ? arg2 : (frame + 32u);
        arg3 = arg2;
        word0 = arg3;
        value5 = value7 & 3u;
        if (value5) {
            arg3 = arg2;
            do {
                if (U32(load<U8>(arg3, 0)) == 45u) {
                    store<U8>(arg3, 0, 95u);
                }
                ++arg3;
                ++value4;
                word0 = value4;
            } while (word0 != value5);
        }
        if ((value7 - 1u) >= 3u) {
            arg2 = arg2 + value7;
            do {
                if (U32(load<U8>(arg3, 0)) == 45u) {
                    store<U8>(arg3, 0, 95u);
                }
                if (U32(load<U8>(arg3, 1)) == 45u) {
                    store<U8>(arg3, 1, 95u);
                }
                if (U32(load<U8>(arg3, 2)) == 45u) {
                    store<U8>(arg3, 2, 95u);
                }
                if (U32(load<U8>(arg3, 3)) == 45u) {
                    store<U8>(arg3, 3, 95u);
                }
                arg3 = arg3 + 4u;
                word0 = arg3;
            } while (word0 != arg2);
        }
        value6 = load<U32>(frame, 36);
        arg3 = load<U8>(frame, 43);
        value8 = arg3;
        word0 = value8;
        arg2 = load<U32>(frame, 32);
    }
    word2 = arg3;
    arg3 = S32(S8(value8)) < 0;
    buffers2501((frame + 16u), (((U64((arg3 ? value6 : word2))) << (32ull & 63)) | (U64((arg3 ? arg2 : (frame + 32u))))));
    if (load<U8>(frame, 24)) {
        value5 = load<U32>(frame, 20);
        word0 = value5;
        if (word0 >= 4294967280u) goto done2;
        arg3 = load<U32>(frame, 16);
        if (value5 >= 11u) {
            arg2 = (value5 + 16u) & 4294967280u;
            value4 = newblock(arg2);
            store<U32>(frame, 8, (arg2 | 2147483648u));
            store<U32>(frame, 0, value4);
            store<U32>(frame, 4, value5);
            goto done19;
        }
        store<U8>(frame, 11, value5);
        value4 = frame;
        if (value5) {
        done19:;
            word0 = copymemory(value4, arg3, value5);
        }
        store<U8>((value4 + value5), 0u, 0u);
        arg1 = load<U32>(arg1, 0);
        word0 = arg1;
        if (S32(load<S8>(word0, 11)) < 0) {
            freeblock(load<U32>(arg1, 0));
        }
        store<U64>(arg1, 0, load<U64>(frame, 0));
        store<U32>(arg1, 8, load<U32>(frame, 8));
    }
    textview{frame, 32}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2567
void browserhooks2567(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0;
    value2 = load<U32>(arg1, 4);
    word0 = value2;
    value6 = load<U32>(arg1, 0);
    value7 = value6 + 1u;
    if (word0 >= value7) {
        value5 = load<U32>(arg1, 8);
        goto done2;
    }
    value2 = value2 ? (value2 << 1) : 5u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value7);
    value8 = load<U32>(arg1, 8);
    value5 = allocblock((value3 * 12u));
    if (value6) {
        value2 = 0u;
        do {
            value4 = value2 * 12u;
            value9 = value5 + value4;
            value4 = value4 + value8;
            store<U64>(value9, 0, load<U64>(value4, 0));
            store<U32>(value9, 8, load<U32>(value4, 8));
            store<U64>(value4, 0, 0ull);
            store<U32>(value4, 8, 0u);
            ++value2;
            word0 = value2;
        } while (word0 < load<U32>(arg1, 0));
    }
    freeblock(value8);
    store<U32>(arg1, 8, value5);
    store<U32>(arg1, 4, value3);
done2:;
    value3 = load<U32>(arg2, 4);
    if (value3 < 4294967280u) {
        value2 = value5 + (value6 * 12u);
        value5 = load<U32>(arg2, 0);
        if (value3 >= 11u) {
            value4 = (value3 + 16u) & 4294967280u;
            arg2 = newblock(value4);
            store<U32>(value2, 8, (value4 | 2147483648u));
            store<U32>(value2, 0, arg2);
            store<U32>(value2, 4, value3);
            value2 = arg2;
            goto done9;
        }
        store<U8>(value2, 11, value3);
        if (value3) {
        done9:;
            word0 = copymemory(value2, value5, value3);
        }
        store<U8>((value2 + value3), 0u, 0u);
        store<U32>(arg1, 0, value7);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2568
void browserhooks2568(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1;
    U64 value14 = 0, value15 = 0, value16 = 0, value17 = 0, wide0;
    F64 value18 = 0;
    F32 value19 = 0;
    frame = clientmem::pushframe(96);
    value3 = U32((arg2 >> (32ull & 63)));
    word0 = value3;
    if (!word0) goto done3;
    value6 = U32(arg2);
    do {
        value2 = U32(load<U8>(value6, 0)) - 9u;
        word0 = value2;
        if (word0 > 23u) goto done5;
        if (!((1u << (value2 & 31)) & 8388635u)) goto done5;
        ++value6;
        --value3;
    } while (value3);
    goto done3;
done5:;
    do {
        value2 = value3 - 1u;
        value4 = U32(load<U8>((value6 + value2), 0u)) - 9u;
        word0 = value4;
        if (word0 > 23u) goto done7;
        if (!((1u << (value4 & 31)) & 8388635u)) goto done7;
        value3 = value2;
    } while (value3);
    goto done3;
done7:;
    store<U32>(frame, 28, 0u);
    store<U32>(frame, 24, 4601969u);
    store<U32>(frame, 20, 1u);
    store<U32>(frame, 16, 423031u);
repeat8:;
    value7 = value3 + value6;
    value4 = value3;
    value2 = value6;
    if (S32(value3) <= 0) goto done11;
    do {
        value2 = recordreaders492(value2, 58u, value4);
        word0 = value2;
        if (!word0) goto done11;
        if (!(U32(load<U8>(value2, 0)) != 58u)) goto branch13;
        ++value2;
        value4 = value7 - value2;
        word0 = value4;
    } while (S32(word0) > 0);
    goto done11;
branch13:;
    if (value2 == value7) goto done11;
    value9 = value2 - value6;
    word0 = value9;
    if (word0 != 4294967295u) goto done10;
done11:;
    do {
        value2 = U32(load<U8>(value6, 0)) - 9u;
        word0 = value2;
        if (word0 > 23u) goto done15;
        if (!((1u << (value2 & 31)) & 8388635u)) goto done15;
        ++value6;
        --value3;
    } while (value3);
    value3 = 0u;
    value6 = value7;
    goto done14;
done15:;
    do {
        value2 = value3 - 1u;
        value4 = U32(load<U8>((value6 + value2), 0u)) - 9u;
        word0 = value4;
        if (word0 > 23u) goto done14;
        if (!((1u << (value4 & 31)) & 8388635u)) goto done14;
        value3 = value2;
    } while (value3);
    value3 = 0u;
done14:;
    value4 = frame + 24u;
    switch (value10) {
        case 0: goto done18;
        case 1: goto done19;
        default: goto done9;
    }
done19:;
    value4 = frame + 16u;
done18:;
    store<U64>(value4, 0, (U64(value6) | (U64(value3) << (32ull & 63))));
    goto done9;
done10:;
    value8 = 0u;
    value2 = U32(value3 < value9) ? value3 : value9;
    word0 = value2;
    if (!word0) {
        value7 = value6;
        goto done20;
    }
    value7 = value2 + value6;
    value4 = value6;
    do {
        value11 = U32(load<U8>(value4, 0)) - 9u;
        if (value11 > 23u) goto done23;
        if (!((1u << (value11 & 31)) & 8388635u)) goto done23;
        ++value4;
        --value2;
    } while (value2);
    goto done20;
done23:;
    do {
        value7 = value2 - 1u;
        value11 = U32(load<U8>((value4 + value7), 0u)) - 9u;
        if (value11 > 23u) goto done26;
        if (!((1u << (value11 & 31)) & 8388635u)) goto done26;
        value2 = value7;
    } while (value2);
    goto done24;
done26:;
    value8 = value2;
done24:;
    value7 = value4;
done20:;
    value4 = frame + 24u;
    switch (value10) {
        case 0: goto done28;
        case 1: goto done29;
        default: goto done27;
    }
done29:;
    value4 = frame + 16u;
done28:;
    store<U64>(value4, 0, (U64(value7) | (U64(value8) << (32ull & 63))));
done27:;
    ++value10;
    value2 = value9 + 1u;
    value6 = value6 + value2;
    value3 = value3 - value2;
    if (value3) goto repeat8;
done9:;
    value2 = frame + 32u;
    word1 = load<U32>(frame, 16);
    value4 = load<U32>(frame, 20);
    value4 = U32(value4 < 63u) ? value4 : 63u;
    word0 = copymemory(value2, word1, value4);
    store<U8>((value2 + value4), 0u, 0u);
    value18 = values460(value2);
    store<U8>(frame, 12, 1u);
    value19 = F32(value18);
    store<F32>(frame, 8, value19);
    if (!load<U8>(6553272u, 0)) {
        store<U32>(6553252u, 0, 4557408u);
        store<U32>(frame, 88, 623u);
        store<U32>(frame, 84, 6u);
        store<U32>(frame, 76, 624u);
        store<U32>(frame, 72, 6u);
        store<U32>((frame + 64u), 0u, 625u);
        store<U32>(frame, 60, 5u);
        store<U32>(frame, 52, 626u);
        store<U32>(frame, 48, 6u);
        store<U32>(frame, 80, 373199u);
        store<U32>(frame, 68, 396547u);
        store<U32>(frame, 56, 384368u);
        store<U32>(frame, 44, 370138u);
        store<U32>(frame, 40, 627u);
        store<U32>(frame, 36, 6u);
        store<U32>(frame, 32, 384271u);
        store<U32>(6553256u, 0, 0u);
        store<U32>(6553260u, 0, 0u);
        store<U32>(6553268u, 0, 0u);
        store<U32>(6553264u, 0, 0u);
        owners2561((frame + 32u), (frame + 92u));
        store<U8>(6553272u, 0, 1u);
    }
    value15 = load<U64>(frame, 24);
    value8 = U32(value15);
    value7 = U32((value15 >> (32ull & 63)));
    if (value7 < 4u) {
        value6 = value8;
        value3 = value7;
        value4 = value3;
        word0 = value4;
        goto done31;
    }
    value4 = value7 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value2 = value7;
        value3 = value2;
        word0 = value3;
        word0 = value8;
        goto done33;
    }
    value2 = load<U32>(value8, 0) * 1540483477u;
    value3 = (((value2 >> 24) ^ value2) * 1540483477u) ^ (value7 * 1540483477u);
    value2 = value4;
    word0 = value8 + 4u;
done33:;
    value6 = word0;
    if (value4 < 4u) goto done31;
    value4 = value2;
    do {
        value2 = load<U32>(value6, 4) * 1540483477u;
        word0 = ((value2 >> 24) ^ value2) * 1540483477u;
        value2 = load<U32>(value6, 0) * 1540483477u;
        value3 = word0 ^ (((((value2 >> 24) ^ value2) * 1540483477u) ^ (value3 * 1540483477u)) * 1540483477u);
        value6 = value6 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done31:;
    switch ((value4 - 1u)) {
        case 0: goto done37;
        case 1: goto done38;
        case 2: goto done39;
        default: goto done36;
    }
done39:;
    value3 = (U32(load<U8>(value6, 2)) << 16) ^ value3;
done38:;
    value3 = (U32(load<U8>(value6, 1)) << 8) ^ value3;
done37:;
    value3 = (value3 ^ U32(load<U8>(value6, 0))) * 1540483477u;
done36:;
    value2 = ((value3 >> 13) ^ value3) * 1540483477u;
    arg2 = (U64(((value2 >> 15) ^ value2))) * 3432918353ull;
    value2 = U32(((arg2 >> (32ull & 63)) ^ arg2));
    value4 = value2 >> 7;
    value16 = (U64((value2 & 127u))) * 72340172838076673ull;
    value6 = load<U32>(6553256u, 0);
    value3 = load<U32>(6553252u, 0);
    value2 = load<U32>(6553264u, 0);
    value9 = U32((value15 >> (32ull & 63)));
    word0 = value9;
    if (!word0) {
    repeat43:;
        value9 = value2 & value4;
        value14 = load<U64>((value3 + value9), 0u);
        arg2 = value14 ^ value16;
        arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!arg2)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value9) & value2;
                value13 = value6 + (value4 * 12u);
                if (load<U64>(value13, 0) < 4294967296ull) goto done40;
                arg2 = (arg2 - 1ull) & arg2;
                wide0 = arg2;
            } while (!U32(!wide0));
        }
        word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done41;
        value12 = value12 + 8u;
        value4 = value12 + value9;
        goto repeat43;
    }
    value11 = U32(value15);
repeat46:;
    value10 = value2 & value4;
    value14 = load<U64>((value3 + value10), 0u);
    arg2 = value14 ^ value16;
    arg2 = ((arg2 ^ 18446744073709551615ull) & (arg2 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!arg2)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(arg2, 64))) >> 3) + value10) & value2;
            value13 = value6 + (value4 * 12u);
            value17 = load<U64>(value13, 0);
            if (value9 == (U32((value17 >> (32ull & 63))))) {
                if (!comparebytes(U32(value17), value11, value9)) goto done40;
            }
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (wide0 != 0ull);
    }
    word0 = ((value14 & ((value14 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done41;
    value12 = value12 + 8u;
    value4 = value12 + value10;
    goto repeat46;
done41:;
    value4 = value2;
done40:;
    store<U32>(frame, 36, value13);
    store<U32>(frame, 32, (value3 + value4));
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(6553252u, 0);
    if (word0 != (word1 + load<U32>(6553264u, 0))) {
        value8 = 0u;
        value4 = load<U32>(arg1, 0);
        arg1 = load<U32>(value4, 4);
        word0 = arg1;
        value7 = load<U32>(value4, 0);
        value9 = value7 + 1u;
        word1 = value9;
        if (word0 >= word1) {
            value6 = load<U32>(value4, 8);
            goto done51;
        }
        arg1 = arg1 ? (arg1 << 1) : 4u;
        do {
            value2 = arg1;
            arg1 = value2 << 1;
        } while (value2 < value9);
        value3 = load<U32>(value4, 8);
        value6 = allocblock((value2 << 4));
        if (value7) {
            do {
                arg1 = value8 << 4;
                value10 = value6 + arg1;
                arg1 = arg1 + value3;
                store<U64>(value10, 0, load<U64>(arg1, 0));
                store<U32>(value10, 8, load<U32>(arg1, 8));
                store<U64>(arg1, 0, 0ull);
                store<U32>(arg1, 8, 0u);
                store<F32>(value10, 12, load<F32>(arg1, 12));
                textview{arg1}.release();
                ++value8;
                word0 = value8;
            } while (word0 < load<U32>(value4, 0));
        }
        freeblock(value3);
        store<U32>(value4, 8, value6);
        store<U32>(value4, 4, value2);
    done51:;
        value3 = load<U32>(frame, 28);
        word0 = value3;
        if (word0 < 4294967280u) {
            value2 = value6 + (value7 << 4);
            value8 = load<U32>(frame, 24);
            if (value3 >= 11u) {
                value10 = (value3 + 16u) & 4294967280u;
                arg1 = newblock(value10);
                store<U32>(value2, 8, (value10 | 2147483648u));
                store<U32>(value2, 0, arg1);
                store<U32>(value2, 4, value3);
                value2 = arg1;
                goto done59;
            }
            store<U8>(value2, 11, value3);
            if (value3) {
            done59:;
                word0 = copymemory(value2, value8, value3);
            }
            store<U8>((value2 + value3), 0u, 0u);
            store<F32>((value6 + (value7 << 4)), 12u, load<F32>(frame, 8));
            store<U32>(value4, 0, value9);
            goto done3;
        }
        abortapp();
        __builtin_trap();
    }
    if (!load<U8>(5582772u, 0)) {
        mobusers2560();
        store<U8>(5582772u, 0, 1u);
    }
    buffers2558((frame + 32u), value15);
    word0 = load<U32>(frame, 32);
    word1 = load<U32>(5582748u, 0);
    if (word0 == (word1 + load<U32>(5582760u, 0))) goto done2;
    word0 = load<U32>(frame, 36);
    value9 = load<U8>(word0, 8);
    word0 = value9;
    if (!word0) goto done2;
    value2 = load<U32>(arg1, 4);
    arg1 = load<U32>(value2, 4);
    word0 = arg1;
    value4 = load<U32>(value2, 0);
    value6 = value4 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value3 = load<U32>(value2, 8);
        goto done62;
    }
    value3 = arg1 ? (arg1 << 1) : 4u;
    do {
        arg1 = value3;
        value3 = arg1 << 1;
    } while (arg1 < value6);
    value7 = load<U32>(value2, 8);
    value3 = allocblock((arg1 << 4));
    value8 = copymemory(value3, value7, (value4 << 4));
    freeblock(value7);
    store<U32>(value2, 8, value8);
    store<U32>(value2, 4, arg1);
done62:;
    arg1 = value3 + (value4 << 4);
    store<F64>(arg1, 8, F64(value19));
    store<U8>(arg1, 0, value9);
    store<U32>(value2, 0, value6);
done3:;
    clientmem::popframe(frame, 96);
    return;
done2:;
    store<U32>(frame, 4, value8);
    store<U32>(frame, 0, value7);
    browserhooks436(395035u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2573
void browserhooks2573(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0;
    frame = clientmem::pushframe(16);
    store<U16>(arg1, 0, 0u);
    if (S32(arg3) <= 0) goto done3;
    value6 = arg2 + arg3;
    value5 = arg3;
    value3 = arg2;
    do {
        value3 = recordreaders492(value3, 58u, value5);
        word0 = value3;
        if (!word0) goto done3;
        if (!(U32(load<U8>(value3, 0)) != 58u)) goto branch5;
        ++value3;
        value5 = value6 - value3;
        word0 = value5;
    } while (S32(word0) > 0);
    goto done3;
branch5:;
    if (value3 == value6) goto done3;
    value5 = value3 - arg2;
    word0 = value5;
    if (word0 == 4294967295u) goto done3;
    recordwriters596(frame, arg2, U32(arg2 + U32(U32(arg3 < value5) ? arg3 : value5)), (frame + 12u));
    value7 = 1u;
    value3 = 0u;
    value8 = load<U32>(frame, 4);
    if (value8 == 28u) goto done6;
    if (value8 == 68u) goto done6;
    value7 = 0u;
    value3 = load<U32>(frame, 12);
done6:;
    if (!(arg3 <= value5)) {
        recordwriters596(frame, ((arg2 + value5) + 1u), value6, (frame + 12u));
        arg2 = load<U32>(frame, 4);
        if (arg2 == 68u) goto done3;
        if (arg2 == 28u) goto done3;
        if (value7 | U32(S32(value3) <= 0)) goto done3;
        if (value3 > 118u) goto done3;
        arg2 = load<U32>(frame, 12);
        if (S32(arg2) < 0) goto done3;
        if (arg2 > 9u) goto done3;
        store<U8>(arg1, 1, arg2);
        store<U8>(arg1, 0, value3);
    done3:;
        clientmem::popframe(frame, 16);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2576
void browserhooks2576(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, scratch10 = 0, value11 = 0, value12 = 0, frame = 0, value14 = 0;
    U32 word0, word1, word2;
    U64 value15 = 0, value16 = 0, value17 = 0, wide0, wide1;
    value15 = load<U64>(arg3, 0);
    value7 = U32(value15);
    value5 = U32((value15 >> (32ull & 63)));
    word0 = value5;
    if (word0 < 4u) {
        value6 = value7;
        value8 = value5;
        value4 = value8;
        word0 = value4;
        goto done2;
    }
    value4 = value5 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        value3 = value5;
        value8 = value3;
        word0 = value8;
        word0 = value7;
        goto done4;
    }
    value3 = load<U32>(value7, 0) * 1540483477u;
    value8 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value5 * 1540483477u);
    value3 = value4;
    word0 = value7 + 4u;
done4:;
    value6 = word0;
    if (value4 < 4u) goto done2;
    value4 = value3;
    do {
        value3 = load<U32>(value6, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(value6, 0) * 1540483477u;
        value8 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value8 * 1540483477u)) * 1540483477u);
        value6 = value6 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done2:;
    switch ((value4 - 1u)) {
        case 0: goto done8;
        case 1: goto done9;
        case 2: goto done10;
        default: goto done7;
    }
done10:;
    value8 = (U32(load<U8>(value6, 2)) << 16) ^ value8;
done9:;
    value8 = (U32(load<U8>(value6, 1)) << 8) ^ value8;
done8:;
    value8 = (value8 ^ U32(load<U8>(value6, 0))) * 1540483477u;
done7:;
    value3 = ((value8 >> 13) ^ value8) * 1540483477u;
    value15 = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    value15 = (value15 >> (32ull & 63)) ^ value15;
    value17 = (value15 & 127ull) * 72340172838076673ull;
    value8 = U32(value15);
    value6 = value8 >> 7;
    scratch10 = load<U32>(arg2, 4);
    value9 = load<U32>(arg2, 0);
    value3 = load<U32>(arg2, 12);
    if (!value5) {
    repeat17:;
        value5 = value3 & value6;
        value16 = load<U64>((value9 + value5), 0u);
        value15 = value16 ^ value17;
        value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value15)) {
            do {
                value4 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value5) & value3;
                value6 = scratch10 + (value4 * 20u);
                word0 = !textview{value6}.size();
                if (word0) goto done15;
                value15 = (value15 - 1ull) & value15;
                wide0 = value15;
            } while (!U32(!wide0));
        }
        word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done14;
        frame = frame + 8u;
        value6 = frame + value5;
        goto repeat17;
    }
repeat20:;
    value11 = value3 & value6;
    value16 = load<U64>((value9 + value11), 0u);
    value15 = value16 ^ value17;
    value15 = ((value15 ^ 18446744073709551615ull) & (value15 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value15)) {
        do {
            value4 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value11) & value3;
            value6 = scratch10 + (value4 * 20u);
            word1 = textview{value6}.size(value12);
            if (value5 == word1) {
                word0 = load<U32>(value6, 0);
                if (!(comparebytes((value12 ? word0 : value6), value7, value5))) goto done15;
            }
            value15 = (value15 - 1ull) & value15;
            wide0 = value15;
        } while (wide0 != 0ull);
    }
    word0 = ((value16 & ((value16 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done14;
    frame = frame + 8u;
    value6 = frame + value11;
    goto repeat20;
done15:;
    if (value4 != 4294967295u) goto done13;
done14:;
    value4 = 0u;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 12);
    value3 = value5 & (value8 >> 7);
    value15 = load<U64>((value6 + value3), 0u);
    value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value15) {
        do {
            value4 = value4 + 8u;
            value3 = (value4 + value3) & value5;
            value15 = load<U64>((value6 + value3), 0u);
            value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide0 = value15;
        } while (!wide0);
    }
    value3 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value3) & value5;
    value4 = load<U32>(arg2, 20);
    if (value4) goto done26;
    value4 = 0u;
    if (U32(load<U8>((value3 + value6), 0u)) == 254u) goto done26;
    value7 = 0u;
    value3 = load<U32>(arg2, 12);
    word0 = value3;
    if (!word0) {
        owners2565(arg2, 1u);
        goto done27;
    }
    word0 = load<U32>(arg2, 8);
    if (!(word0 <= U32(U32(value3 == 7u) ? 3u : ((value3 - (value3 >> 3)) >> 1)))) goto branch29;
    scratch10 = stackptr - 16u;
    value5 = load<U32>(arg2, 0);
    value3 = load<U32>(arg2, 12);
    value6 = value5 + value3;
    value9 = value6 + 1u;
    word0 = value9;
    if (word0 == value5) goto done30;
    value4 = value5;
    value11 = value3 - 7u;
    value12 = ((value11 >> 3) + 1u) & 3u;
    if (value12) {
        value3 = 0u;
        do {
            value15 = load<U64>(value4, 0) & 9259542123273814144ull;
            store<U64>(value4, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
            value4 = value4 + 8u;
            ++value3;
            word0 = value3;
        } while (word0 != value12);
    }
    if (value11 < 24u) goto done30;
    do {
        value15 = load<U64>(value4, 0) & 9259542123273814144ull;
        store<U64>(value4, 0, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value15 = load<U64>(value4, 8) & 9259542123273814144ull;
        store<U64>(value4, 8, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value15 = load<U64>(value4, 16) & 9259542123273814144ull;
        store<U64>(value4, 16, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value15 = load<U64>(value4, 24) & 9259542123273814144ull;
        store<U64>(value4, 24, (((value15 >> (7ull & 63)) + (value15 ^ 18446744073709551615ull)) & 18374403900871474942ull));
        value4 = value4 + 32u;
        word0 = value4;
    } while (word0 != value9);
done30:;
    value15 = load<U64>(value5, 0);
    store<U8>(value6, 0, 255u);
    store<U64>(value6, 1, value15);
    word0 = arg2;
    value9 = load<U32>(arg2, 12);
    if (!value9) goto branch34;
repeat35:;
    value11 = load<U32>(arg2, 0);
    value14 = value11 + value7;
    word1 = value14;
    if (U32(load<U8>(word1, 0)) != 254u) goto done36;
    value12 = value7 * 20u;
    value3 = value12 + load<U32>(arg2, 4);
    word1 = load<U32>(value3, 0);
    value5 = load<U8>(value3, 11);
    value6 = S32(S8(value5)) < 0;
    value4 = value6 ? word1 : value3;
    word1 = load<U32>(value3, 4);
    value3 = value6 ? word1 : value5;
    word1 = value3;
    if (word1 < 4u) {
        value5 = value3;
        value6 = value5;
        word1 = value6;
        goto done37;
    }
    value6 = value3 - 4u;
    word1 = value6;
    if (word1 & 4u) {
        value5 = value3;
        goto done39;
    }
    value5 = load<U32>(value4, 0) * 1540483477u;
    value5 = (((value5 >> 24) ^ value5) * 1540483477u) ^ (value3 * 1540483477u);
    value4 = value4 + 4u;
    value3 = value6;
done39:;
    if (value6 < 4u) goto done37;
    do {
        value6 = load<U32>(value4, 4) * 1540483477u;
        word1 = ((value6 >> 24) ^ value6) * 1540483477u;
        value6 = load<U32>(value4, 0) * 1540483477u;
        value5 = word1 ^ (((((value6 >> 24) ^ value6) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value4 = value4 + 8u;
        value3 = value3 - 8u;
        value6 = value3;
        word1 = value6;
    } while (value3 > 3u);
done37:;
    switch ((value6 - 1u)) {
        case 0: goto done43;
        case 1: goto done44;
        case 2: goto done45;
        default: goto done42;
    }
done45:;
    value5 = (U32(load<U8>(value4, 2)) << 16) ^ value5;
done44:;
    value5 = (U32(load<U8>(value4, 1)) << 8) ^ value5;
done43:;
    value5 = (value5 ^ U32(load<U8>(value4, 0))) * 1540483477u;
done42:;
    value3 = ((value5 >> 13) ^ value5) * 1540483477u;
    value15 = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    value6 = U32(((value15 >> (32ull & 63)) ^ value15));
    value5 = (value6 >> 7) & value9;
    value4 = value5;
    word1 = value4;
    value15 = load<U64>((value5 + value11), 0u);
    value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
    if (!value15) {
        value3 = 0u;
        value4 = value5;
        do {
            value3 = value3 + 8u;
            value4 = (value3 + value4) & value9;
            value15 = load<U64>((value11 + value4), 0u);
            value15 = (value15 & ((value15 ^ 18446744073709551615ull) << (7ull & 63))) & 9259542123273814144ull;
            wide1 = value15;
        } while (!wide1);
    }
    value4 = ((U32(U64(__builtin_ctzg(value15, 64))) >> 3) + value4) & value9;
    word2 = value4;
    if ((value9 & ((word2 - value5) ^ (value7 - value5))) <= 7u) {
        value3 = value6 & 127u;
        store<U8>(value14, 0, value3);
        word1 = load<U32>(arg2, 0);
        value4 = load<U32>(arg2, 12);
        store<U8>((word1 + ((value4 & (value7 - 8u)) + (value4 & 7u))), 1u, value3);
        goto done36;
    }
    value3 = value4 + value11;
    value9 = U32(load<U8>(value3, 0));
    word1 = value3;
    value3 = value6 & 127u;
    store<U8>(word1, 0, value3);
    word1 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 12);
    store<U8>((word1 + ((value5 & (value4 - 8u)) + (value5 & 7u))), 1u, value3);
    value5 = load<U32>(arg2, 4);
    if (value9 == 128u) {
        value4 = value5 + (value4 * 20u);
        value3 = value5 + value12;
        store<U64>(value4, 0, load<U64>(value3, 0));
        store<U32>(value4, 8, load<U32>(value3, 8));
        store<U64>(value3, 0, 0ull);
        store<U32>(value3, 8, 0u);
        store<U64>(value4, 12, load<U64>(value3, 12));
        store<U8>((load<U32>(arg2, 0) + value7), 0u, 128u);
        word1 = load<U32>(arg2, 0);
        value3 = load<U32>(arg2, 12);
        store<U8>((word1 + ((value3 & (value7 - 8u)) + (value3 & 7u))), 1u, 128u);
        goto done36;
    }
    value3 = value5 + value12;
    value6 = load<U32>(value3, 0);
    store<U32>(scratch10, 8, load<U32>(value3, 4));
    store<U32>(scratch10, 11, load<U32>(value3, 7));
    store<U64>(value3, 0, 0ull);
    value9 = U32(load<U8>(value3, 11));
    store<U32>(value3, 8, 0u);
    value11 = value4 * 20u;
    value4 = value5 + value11;
    value15 = load<U64>(value4, 12);
    store<U32>(value3, 8, load<U32>(value4, 8));
    store<U64>(value3, 0, load<U64>(value4, 0));
    value17 = load<U64>(value3, 12);
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>(value3, 12, value15);
    value3 = load<U32>(arg2, 4) + value11;
    store<U32>(value3, 0, value6);
    store<U32>(value3, 4, load<U32>(scratch10, 8));
    store<U32>(value3, 7, load<U32>(scratch10, 11));
    store<U8>(value3, 11, value9);
    store<U32>(scratch10, 11, 0u);
    store<U32>(scratch10, 8, 0u);
    store<U64>(value3, 12, value17);
    --value7;
done36:;
    ++value7;
    word1 = value7;
    value9 = load<U32>(arg2, 12);
    word2 = value9;
    if (word1 != word2) goto repeat35;
    word1 = U32(value7 == 7u) ? 6u : (value7 - (value7 >> 3));
    goto done34;
branch34:;
    word1 = 0u;
done34:;
    store<U32>(word0, 20, (word1 - load<U32>(arg2, 8)));
    goto done27;
branch29:;
    owners2565(arg2, ((value3 << 1) | 1u));
done27:;
    value6 = load<U32>(arg2, 0);
    probehashslot((frame + 8u), value6, load<U32>(arg2, 12), value8);
    value3 = load<U32>(frame, 8);
    value4 = load<U32>(arg2, 20);
done26:;
    store<U32>(arg2, 8, (load<U32>(arg2, 8) + 1u));
    store<U32>(arg2, 20, U32(value4 - U32(U32(load<U8>((value3 + value6), 0u)) == 128u)));
    clientmem::popframe(frame, 16);
    value5 = load<U32>(arg3, 4);
    word0 = value5;
    if (!(word0 >= 4294967280u)) {
        value4 = value3;
        value3 = load<U32>(arg2, 4) + (value4 * 20u);
        value6 = load<U32>(arg3, 0);
        if (value5 >= 11u) {
            value7 = (value5 + 16u) & 4294967280u;
            arg3 = newblock(value7);
            store<U32>(value3, 8, (value7 | 2147483648u));
            store<U32>(value3, 0, arg3);
            store<U32>(value3, 4, value5);
            goto done51;
        }
        store<U8>(value3, 11, value5);
        arg3 = value3;
        if (value5) {
        done51:;
            word0 = copymemory(arg3, value6, value5);
        }
        store<U8>((arg3 + value5), 0u, 0u);
        store<U64>(value3, 12, 0ull);
        arg3 = value8 & 127u;
        store<U8>((load<U32>(arg2, 0) + value4), 0u, arg3);
        value8 = 1u;
        word0 = load<U32>(arg2, 0);
        value3 = load<U32>(arg2, 12);
        store<U8>((word0 + ((value3 & (value4 - 8u)) + (value3 & 7u))), 1u, arg3);
        value6 = load<U32>(arg2, 0) + value4;
        word0 = load<U32>(arg2, 4) + (value4 * 20u);
        goto done12;
    done13:;
        value6 = value4 + value9;
        value8 = 0u;
        word0 = scratch10 + (value4 * 20u);
    done12:;
        arg2 = word0;
        store<U8>(arg1, 8, value8);
        store<U32>(arg1, 4, arg2);
        store<U32>(arg1, 0, value6);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2666
void browserhooks2666(U32 input) {
    U32 value1 = 0, value2 = 0;
    value2 = load<U32>(6244100u, 0);
    if (value2 != 4294967295u) {
        value1 = load<U32>(6244072u, 0);
        if (value1) {
            store<U32>(value1, 196, load<U32>(6244068u, 0));
            goto done4;
        }
        if (load<U32>(clientmem::activehead, 0) != 6243872u) goto done4;
        input = load<U32>(6244068u, 0);
        store<U32>(clientmem::activehead, 0, input);
        goto done3;
    done4:;
        input = load<U32>(6244068u, 0);
    done3:;
        if (input) {
            store<U32>(input, 200, value1);
        }
        store<U64>(6244068u, 0, 0ull);
        releasecanvasid(value2);
        store<U32>(6244100u, 0, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
    }
    if (load<U32>(6244068u, 0)) goto done8;
    if (load<U32>(6244072u, 0)) goto done8;
    if (!(load<U32>(clientmem::activehead, 0) != 6243872u)) {
    done8:;
        abortapp();
        __builtin_trap();
    }
}

// 原函式 3013
U32 browserhooks3013(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 60);
    return browsercall37(word0);
}

// 原函式 3014
U64 browserhooks3014(U32 arg1, U64 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    value3 = load<U32>(arg1, 60);
    arg1 = clientmem::pushframe(16);
    arg3 = browsercall84(value3, U32(arg2), (U32((arg2 >> (32ull & 63)))), (arg3 & 255u), (arg1 + 8u));
    if (arg3) {
        store<U32>(6568180u, 0, arg3);
        word0 = 4294967295u;
        goto done2;
    }
    word0 = 0u;
done2:;
    arg3 = word0;
    arg2 = load<U64>(arg1, 8);
    clientmem::popframe(arg1, 16);
    return (arg3 ? 18446744073709551615ull : arg2);
}

// 原函式 3015
U32 browserhooks3015(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, word0;
    frame = clientmem::pushframe(32);
    value4 = load<U32>(arg1, 28);
    store<U32>(frame, 16, value4);
    value5 = load<U32>(arg1, 20);
    store<U32>(frame, 28, arg3);
    store<U32>(frame, 24, arg2);
    arg2 = value5 - value4;
    store<U32>(frame, 20, arg2);
    value5 = arg2 + arg3;
    value6 = 2u;
    arg2 = frame + 16u;
repeat3:;
    word0 = load<U32>(arg1, 60);
    value4 = browsercall91(word0, arg2, value6, (frame + 12u));
    if (value4) {
        store<U32>(6568180u, 0, value4);
        word0 = 4294967295u;
        goto done7;
    }
    word0 = 0u;
done7:;
    if (!word0) {
        value7 = load<U32>(frame, 12);
        if (value5 == value7) goto done6;
        if (S32(value7) >= 0) goto done5;
        goto done4;
    }
    if (value5 != 4294967295u) goto done4;
done6:;
    arg2 = load<U32>(arg1, 44);
    store<U32>(arg1, 28, arg2);
    store<U32>(arg1, 20, arg2);
    store<U32>(arg1, 16, (arg2 + load<U32>(arg1, 48)));
    word0 = arg3;
    goto done2;
done5:;
    value8 = load<U32>(arg2, 4);
    value9 = value7 > value8;
    value4 = arg2 + (value9 << 3);
    value8 = value7 - (value9 ? value8 : 0u);
    store<U32>(value4, 0, (value8 + load<U32>(value4, 0)));
    arg2 = arg2 + (value9 ? 12u : 4u);
    store<U32>(arg2, 0, (load<U32>(arg2, 0) - value8));
    value5 = value5 - value7;
    value6 = value6 - value9;
    arg2 = value4;
    goto repeat3;
done4:;
    store<U32>(arg1, 28, 0u);
    store<U64>(arg1, 16, 0ull);
    store<U32>(arg1, 0, (load<U32>(arg1, 0) | 32u));
    word0 = 0u;
    if (value6 == 2u) goto done2;
    word0 = arg3 - load<U32>(arg2, 4);
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 3016
U32 browserhooks3016(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    store<U32>(frame, 16, arg2);
    value3 = load<U32>(arg1, 48);
    store<U32>(frame, 20, U32(arg3 - U32(value3 != 0u)));
    value5 = load<U32>(arg1, 44);
    store<U32>(frame, 28, value3);
    store<U32>(frame, 24, value5);
    word0 = arg1;
    word1 = load<U32>(arg1, 60);
    value3 = browsercall92(word1, (frame + 16u), 2u, (frame + 12u));
    if (value3) {
        store<U32>(6568180u, 0, value3);
        word1 = 4294967295u;
        goto done4;
    }
    word1 = 0u;
done4:;
    if (!(!word1)) {
        word1 = 32u;
        goto done5;
    }
    value3 = load<U32>(frame, 12);
    if (!(S32(value3) > 0)) {
        word1 = value3 ? 32u : 16u;
    done5:;
        store<U32>(word0, 0, (word1 | load<U32>(arg1, 0)));
        goto done2;
    }
    value5 = load<U32>(frame, 20);
    word0 = value5;
    value6 = value3;
    if (word0 >= value6) goto done2;
    value3 = load<U32>(arg1, 44);
    store<U32>(arg1, 4, value3);
    store<U32>(arg1, 8, (value3 + (value6 - value5)));
    if (load<U32>(arg1, 48)) {
        store<U32>(arg1, 4, (value3 + 1u));
        store<U8>(((arg2 + arg3) - 1u), 0u, U32(load<U8>(value3, 0)));
    }
    value6 = arg3;
done2:;
    clientmem::popframe(frame, 32);
    return value6;
}

// 原函式 3023
void browserhooks3023(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0;
    arg1 = clientmem::pushframe(32);
    arg3 = load<U32>(arg2, 164);
    if (!arg3) goto done2;
    if (arg4) {
        value4 = load<U32>(arg2, 48);
        value5 = value4 & 4097u;
        arg4 = value5 == 4097u;
        store<U32>(arg1, 8, (arg4 ? 1u : 2u));
        if (!arg4) {
            store<U32>(arg1, 12, 0u);
            goto done4;
        }
        if (value4 & 8192u) {
            store<U32>(arg1, 12, 2u);
            goto done4;
        }
        store<U32>(arg1, 12, 1u);
    done4:;
        store<U32>(arg1, 24, arg3);
        store<U32>(arg1, 20, 1539u);
        store<U32>(arg1, 16, 0u);
        store<U32>(arg3, 28, arg4);
        store<U32>(arg3, 24, value5);
        word0 = load<U32>(arg3, 12);
        if ((browsercall74(word0, 1u, (arg1 + 8u))) < 2u) goto done2;
        store<U32>(arg2, 48, (load<U32>(arg2, 48) & 4294963198u));
        goto done2;
    }
    word0 = browsercall73();
done2:;
    clientmem::popframe(arg1, 32);
}

// 原函式 3025
void browserhooks3025(U32 arg1, U32 arg2) {
    browsercall75(load<U32>(arg2, 8));
}

// 原函式 3026
void browserhooks3026(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0;
    U32 value4 = 0, word0, word1;
    F64 decimal1, decimal2;
    arg1 = load<U32>(arg2, 164);
    if (!arg1) goto done2;
    if (!(U32(load<U8>(arg2, 49)) & 32u)) {
        value2 = load<F32>(arg1, 16);
        goto done3;
    }
    value2 = F32(browsercall7());
    store<F32>(arg1, 16, value2);
done3:;
    value3 = value2 * F32(S32(load<U32>(arg2, 28)));
    if (__builtin_fabsf(value3) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done5;
    }
    word0 = 2147483648u;
done5:;
    value4 = word0;
    word0 = load<U32>(arg1, 12);
    value2 = value2 * F32(S32(load<U32>(arg2, 24)));
    if (__builtin_fabsf(value2) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value2);
        goto done7;
    }
    word1 = 2147483648u;
done7:;
    word0 = browsercall6(word0, word1, value4);
    if (load<U32>(arg1, 20)) goto done2;
    if (load<F32>(arg1, 16) == 1.0f) goto done2;
    word0 = load<U32>(arg1, 12);
    decimal1 = F64(S32(load<U32>(arg2, 24)));
    decimal2 = F64(S32(load<U32>(arg2, 28)));
    word0 = browsercall10(word0, decimal1, decimal2);
done2:;
}

// 原函式 3030
U32 browserhooks3030(U32 arg1, U32 arg2, U32 arg3) {
    arg1 = clientmem::pushframe(16);
    if (arg3) {
        store<U64>(arg3, 0, 0ull);
        store<U8>(arg1, 15, 0u);
        store<U32>(arg3, 8, (browsercall3(4641797u, (arg1 + 15u), 0u)));
        store<U8>(arg1, 14, 0u);
        store<U32>(arg3, 12, (browsercall3(4641827u, (arg1 + 14u), 0u)));
    }
    clientmem::popframe(arg1, 16);
    return 0u;
}

// 原函式 3031
U32 browserhooks3031(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F32 value5 = 0;
    value5 = F32(browsercall7()) * 96.0f;
    if (arg3) {
        store<F32>(arg3, 0, value5);
    }
    if (arg4) {
        store<F32>(arg4, 0, value5);
    }
    if (arg5) {
        store<F32>(arg5, 0, value5);
    }
    return 0u;
}

// 原函式 3035
U32 browserhooks3035(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, decimal0, decimal1, decimal2;
    U32 value6 = 0, word0, word1, word2;
    F32 value7 = 0;
    arg1 = clientmem::pushframe(16);
    arg2 = 1u;
    word0 = load<U32>(arg3, 4);
    if (!(U32(load<U8>(word0, 49)) & 32u)) goto done2;
    value7 = load<F32>(arg3, 16);
    if (browsercall7() == F64(value7)) goto done2;
    store<F32>(arg3, 16, F32(browsercall7()));
    arg2 = 0u;
done2:;
    value6 = load<U32>(arg3, 4);
    if ((load<U32>(value6, 48) & 4129u) == 32u) {
        value3 = F64(S32(load<U32>(value6, 24)));
        store<F64>(arg1, 8, value3);
        value4 = F64(S32(load<U32>(value6, 28)));
        store<F64>(arg1, 0, value4);
        if (load<U32>(arg3, 20)) {
            word0 = load<U32>(arg3, 12);
            word0 = browsercall5(word0, (arg1 + 8u), arg1);
            value4 = load<F64>(arg1, 0);
            value3 = load<F64>(arg1, 8);
        }
        decimal0 = value4;
        value4 = F64(load<F32>(arg3, 16));
        value5 = decimal0 * value4;
        if (__builtin_fabs(value5) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value5);
            goto done5;
        }
        word0 = 2147483648u;
    done5:;
        value6 = word0;
        word0 = load<U32>(arg3, 12);
        value3 = value3 * value4;
        if (__builtin_fabs(value3) < 2147483648.0) {
            word1 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done7;
        }
        word1 = 2147483648u;
    done7:;
        word0 = browsercall6(word0, word1, value6);
        if (load<U32>(arg3, 20)) goto done9;
        if (load<F32>(arg3, 16) == 1.0f) goto done9;
        word0 = load<U32>(arg3, 12);
        decimal1 = load<F64>(arg1, 8);
        decimal2 = load<F64>(arg1, 0);
        word0 = browsercall10(word0, decimal1, decimal2);
    done9:;
        arg3 = load<U32>(arg3, 4);
        if (!arg2) {
            store<U64>(arg3, 24, 0ull);
        }
        value3 = load<F64>(arg1, 0);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done11;
        }
        word0 = 2147483648u;
    done11:;
        value6 = word0;
        word0 = arg3;
        word1 = 5u;
        value3 = load<F64>(arg1, 8);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word2 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done13;
        }
        word2 = 2147483648u;
    done13:;
        strings646(word0, word1, word2, value6);
    }
    clientmem::popframe(arg1, 16);
    return 0u;
}

// 原函式 3041
U32 browserhooks3041(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0;
    F32 value8 = 0, value9 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(16);
    if (S32(strings1788(1ull, 4601969u)) < 0) goto done2;
    word0 = load<U32>(arg3, 12);
    word0 = browsercall5(word0, (frame + 8u), frame);
    if (S32(load<U32>(arg2, 8)) <= 0) goto done2;
    value6 = arg1 - 22u;
    arg1 = 0u;
repeat3:;
    value5 = arg2 + (arg1 * 52u);
    if (!load<U32>(value5, 56)) goto done4;
    value7 = U64(load<S32>(value5, 28));
    decimal0 = F64(S32(load<U32>(value5, 68)));
    value8 = F32((decimal0 / load<F64>(frame, 0)));
    decimal0 = F64(S32((load<U32>((value5 + 64u), 0u))));
    value9 = F32((decimal0 / load<F64>(frame, 8)));
    switch (value6) {
        case 0: goto done8;
        case 1: goto done6;
        case 2: goto done7;
        default: goto done6;
    }
done8:;
    indirect1014(1ull, value7, load<U32>(arg3, 4), 1u, value9, value8);
    if (value4) goto done5;
    value5 = load<U32>(6563532u, 0);
    if (!value5) goto done5;
    value4 = 0u;
    if (!(U32(load<U8>(value5, 0)) & 1u)) goto done5;
    goto done4;
done7:;
    indirect1787(1ull, value7, load<U32>(arg3, 4), value9, value8);
    goto done4;
done6:;
    indirect1014(1ull, value7, load<U32>(arg3, 4), 0u, value9, value8);
done5:;
    value4 = 1u;
done4:;
    ++arg1;
    word0 = arg1;
    if (S32(word0) < S32(load<U32>(arg2, 8))) goto repeat3;
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 3044
U32 browserhooks3044(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, decimal0, decimal1;
    frame = clientmem::pushframe(16);
    if (load<U32>(arg3, 32)) goto done2;
    value5 = load<U32>(arg2, 52);
    value4 = load<U32>(arg2, 56);
    word0 = load<U32>(arg3, 12);
    word0 = browsercall5(word0, (frame + 8u), frame);
    arg2 = load<U32>(arg3, 4);
    decimal0 = F64(S32(load<U32>(arg2, 28)));
    value6 = (decimal0 / load<F64>(frame, 0)) * F64(S32(value4));
    if (__builtin_fabs(value6) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(value6);
        goto done3;
    }
    word0 = 2147483648u;
done3:;
    value4 = word0;
    word0 = arg2;
    decimal1 = F64(S32(load<U32>(arg2, 24)));
    value6 = (decimal1 / load<F64>(frame, 8)) * F64(S32(value5));
    if (__builtin_fabs(value6) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(value6);
        goto done5;
    }
    word1 = 2147483648u;
done5:;
    value5 = word1;
    if (!indirect929(word0, word1, value4, 1u)) goto done2;
    indirect693(arg2, 0u, 0u, value5, value4);
done2:;
    arg2 = 0u;
    if (arg1 == 33u) {
        word0 = load<U32>(arg3, 4);
        goto done7;
    }
    word0 = 0u;
done7:;
    indirect1131(word0);
    arg1 = load<U32>(6563512u, 0);
    if (arg1) {
        word0 = 0u;
        if ((U32(load<U8>(arg1, 0)) & 1u)) goto done8;
    }
    word0 = 1u;
done8:;
    arg3 = word0;
    clientmem::popframe(frame, 16);
    return arg3;
}

// 原函式 3045
U32 browserhooks3045(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    frame = clientmem::pushframe(16);
    value5 = 2u;
    value6 = load<U16>(arg2, 40);
    if (value6 > 2u) goto done2;
    value7 = value6 + 1u;
    word0 = 0u;
    if (arg1 != 5u) goto done3;
    if (load<U32>(6567808u, 0)) {
        value5 = 1u;
        word0 = 1u;
        if (load<U32>(arg3, 32)) goto done3;
        word0 = load<U32>(arg3, 12);
        word0 = browsercall35(word0, 0u);
    }
    value5 = 1u;
    word0 = 1u;
done3:;
    indirect1343(load<U32>(arg3, 4), 0u, word0, (value7 & 255u));
    word0 = load<U32>(arg3, 12);
    word0 = browsercall5(word0, (frame + 8u), frame);
    arg1 = load<U32>(arg2, 52);
    if (S32(arg1) < 0) goto done2;
    if (load<F64>(frame, 8) <= F64(S32(arg1))) goto done2;
    arg1 = load<U32>(arg2, 56);
    if (S32(arg1) < 0) goto done2;
    if (load<F64>(frame, 0) <= F64(S32(arg1))) goto done2;
    arg1 = load<U32>(6563520u, 0);
    if (arg1) {
        if (((load<U32>(arg1, 0) >> (value5 & 31)) & 1u)) goto done2;
    }
    value4 = 1u;
done2:;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 3046
U32 browserhooks3046(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, decimal0;
    U32 value5 = 0, value6 = 0, word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    value6 = load<U32>(arg3, 32);
    word0 = load<U32>(arg3, 12);
    word0 = browsercall5(word0, (arg1 + 8u), arg1);
    arg3 = load<U32>(arg3, 4);
    decimal0 = F64(S32(load<U32>(arg3, 28)));
    value3 = decimal0 / load<F64>(arg1, 0);
    decimal0 = F64(S32(load<U32>(arg3, 24)));
    value4 = decimal0 / load<F64>(arg1, 8);
    if (value6) {
        decimal0 = F64(S32(load<U32>(arg2, 44))) * value4;
        value4 = decimal0 + load<F64>(6568160u, 0);
        if (__builtin_fabs(value4) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value4);
            goto done4;
        }
        word0 = 2147483648u;
    done4:;
        value5 = word0;
        arg2 = load<U32>(arg2, 48);
        store<F64>(6568160u, 0, (value4 - F64(S32(value5))));
        value3 = (F64(S32(arg2)) * value3) + load<F64>(6568168u, 0);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done6;
        }
        word0 = 2147483648u;
    done6:;
        arg2 = word0;
        store<F64>(6568168u, 0, (value3 - F64(S32(arg2))));
        indirect693(arg3, 0u, value6, value5, arg2);
        goto done2;
    }
    word0 = arg3;
    value4 = value4 * F64(S32(load<U32>(arg2, 52)));
    if (__builtin_fabs(value4) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(value4);
        goto done8;
    }
    word1 = 2147483648u;
done8:;
    value5 = word1;
    value3 = value3 * F64(S32(load<U32>(arg2, 56)));
    if (__builtin_fabs(value3) < 2147483648.0) {
        word2 = __builtin_wasm_trunc_s_i32_f64(value3);
        goto done10;
    }
    word2 = 2147483648u;
done10:;
    arg2 = word2;
    if (!indirect929(word0, word1, word2, 1u)) goto done2;
    indirect693(arg3, 0u, 0u, value5, arg2);
done2:;
    clientmem::popframe(arg1, 16);
    return 0u;
}

// 原函式 3047
U32 browserhooks3047(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    U32 word0, word1, word2;
    arg1 = clientmem::pushframe(16);
    if (load<U32>(arg3, 28)) {
        word0 = load<U32>(arg3, 12);
        word0 = browsercall5(word0, (arg1 + 8u), arg1);
        arg3 = load<U32>(arg3, 4);
        value3 = load<F64>(arg1, 0);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done3;
        }
        word0 = 2147483648u;
    done3:;
        arg2 = word0;
        word0 = arg3;
        word1 = 5u;
        value3 = load<F64>(arg1, 8);
        if (__builtin_fabs(value3) < 2147483648.0) {
            word2 = __builtin_wasm_trunc_s_i32_f64(value3);
            goto done5;
        }
        word2 = 2147483648u;
    done5:;
        strings646(word0, word1, word2, arg2);
    }
    clientmem::popframe(arg1, 16);
    return 0u;
}

// 原函式 3048
U32 browserhooks3048(U32 input) {
    U32 value1 = 0, word0;
    if (input) {
        input = 0u;
        value1 = load<U32>(6567768u, 0);
        if (!value1) goto done3;
        word0 = load<U32>(value1, 164);
        word0 = load<U32>(word0, 12);
        if (S32(browsercall35(word0, 1u)) < 0) goto done3;
        goto done2;
    }
    input = 0u;
    if (S32(browsercall78()) >= 0) goto done2;
done3:;
    input = 4294967295u;
done2:;
    return input;
}

// 原函式 3052
U32 browserhooks3052(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    if (!load<U32>(6567768u, 0)) goto done2;
    if (!input) goto done3;
    input = load<U32>(input, 4);
    if (!input) goto done3;
    input = load<U32>(input, 0);
    if (!input) goto done2;
    store<U32>(frame, 0, input);
    store<U16>(frame, 14, 105u);
    word0 = browsercall3(4641645u, (frame + 14u), frame);
    goto done2;
done3:;
    store<U8>(frame, 13, 0u);
    word0 = browsercall3(4641728u, (frame + 13u), 0u);
done2:;
    clientmem::popframe(frame, 16);
    return 0u;
}

// 原函式 3053
U32 browserhooks3053(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    value6 = indirect1769(376840196u);
    if (!value6) goto done2;
    value5 = indirect1765(arg1, value6);
    indirect1768(value6);
    if (!value5) goto done2;
    store<U16>(frame, 28, 105u);
    store<U32>(frame, 24, 1768515945u);
    value7 = load<U64>(arg1, 8);
    store<U32>(frame, 16, load<U32>(value5, 20));
    store<U32>(frame, 12, arg3);
    store<U32>(frame, 8, arg2);
    store<U64>(frame, 0, value7);
    arg3 = browsercall3(4640656u, (frame + 24u), frame);
    indirect715(value5);
    word2 = clientstate::callochook::get();
    arg1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
    if (arg1) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        word2 = clientstate::callochook::get();
        arg2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 8u);
        if (!arg2) {
            sdlerror(363739u, 0u);
            word0 = arg1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            goto done2;
        }
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        store<U32>(arg2, 4, 1u);
        store<U32>(arg2, 0, arg3);
        store<U32>(arg1, 4, arg2);
        value4 = arg1;
        goto done2;
    }
    sdlerror(363739u, 0u);
done2:;
    clientmem::popframe(frame, 32);
    return value4;
}

// 原函式 3059
U32 browserhooks3059(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word2, word3;
    word2 = clientstate::callochook::get();
    value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(1u, 156u);
    if (!value2) {
        store<U32>(arg1, 1076, 0u);
        sdlerror(363739u, 0u);
        return 4294967295u;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    store<U32>(arg1, 1076, value2);
    store<U32>(value2, 112, 1477u);
    store<U32>(value2, 68, 1478u);
    store<U32>(value2, 60, 1479u);
    store<U32>(value2, 56, 1480u);
    store<U32>(value2, 44, 1481u);
    store<U32>(value2, 64, 1482u);
    store<U32>(value2, 124, 1483u);
    store<U32>(value2, 120, 1484u);
    store<U32>(value2, 116, 1485u);
    store<U32>(value2, 100, 1486u);
    store<U32>(value2, 96, 1487u);
    store<U32>(value2, 92, 1488u);
    store<U32>(value2, 88, 1489u);
    store<U32>(value2, 84, 1490u);
    store<U32>(value2, 76, 1491u);
    store<U32>(value2, 72, 1492u);
    store<U32>(value2, 128, 1493u);
    store<U32>(value2, 104, 1494u);
    value2 = browsercall40(0u);
    value3 = load<U32>(arg1, 1076);
    store<U32>(value3, 8, value2);
    if (!value2) {
        sdlerror(364688u, 0u);
        return 4294967295u;
    }
    word3 = load<U32>(value3, 56);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value2, 0u, 0u) != 1u) {
        sdlerror(416183u, 0u);
        return 4294967295u;
    }
    arg1 = arg1 + 516u;
    if (arg2) {
        word0 = strings456(arg1, arg2, 255u);
        return 0u;
    }
    store<U8>(arg1, 0, 0u);
    return 0u;
}

// 原函式 3264
void browserhooks3264(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    frame = clientmem::pushframe(32);
    if (load<U32>(input, 60)) {
        if (!load<U32>(input, 64)) goto done3;
    }
    value5 = load<U32>(input, 52);
    if (value5) {
        value2 = load<U32>(value5, 168);
        if (!value2) goto done6;
        value6 = load<U32>(value2, 12);
        value8 = (value6 + (load<U32>(value5, 236) << 1)) - 1u;
        value9 = udiv(value8, value6);
        value3 = load<U32>(value2, 8);
        value1 = load<U32>(value2, 0);
        if (!value1) {
            value1 = value3;
            goto done7;
        }
        store<U32>(load<U32>(value2, 4), 8u, value3);
    done7:;
        value3 = value2 + 8u;
        store<U32>(value2, 16, 0u);
        store<U64>(value2, 0, 0ull);
        store<U32>(value2, 8, value1);
        if (!value1) goto done9;
        if (value6 > value8) goto done9;
        do {
            value3 = value1 + 8u;
            value1 = load<U32>(value1, 8);
            if (!value1) goto done9;
            ++value7;
            word0 = value7;
        } while (word0 < value9);
    done9:;
        store<U32>(value3, 0, 0u);
        if (!value1) goto done6;
        do {
            value3 = load<U32>(value1, 8);
            word0 = value1;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value1 = value3;
        } while (value1);
    done6:;
        value1 = load<U32>(value5, 256);
        if (value1) {
            reinterpret_cast<void(*)(U32)>(value1)(value5);
        }
        store<U32>(value5, 184, 0u);
        store<U32>(value5, 172, 1u);
    }
    word0 = load<U32>(input, 72);
    word1 = load<U8>(input, 11);
    word2 = load<U32>(input, 16);
    word0 = fillmemory(word0, word1, word2);
    value1 = load<U32>(input, 16);
    value3 = load<U32>(input, 72);
    value2 = U32(load<U8>(input, 10));
    input = U32(load<U16>(input, 8));
    store<U8>(frame, 31, 0u);
    store<U16>(frame, 29, 26985u);
    store<U32>(frame, 0, value3);
    store<U32>(frame, 4, (sdiv<S32>(value1, (value2 * ((input >> 3) & 31u)))));
    word0 = browsercall3(4637535u, (frame + 29u), frame);
    goto done2;
done3:;
    value2 = load<U32>(input, 40);
    value5 = load<U32>(input, 44);
    if (load<U32>(input, 52)) {
        do {
            value1 = 0u;
            value3 = load<U32>(input, 52);
            if (!value3) goto done17;
            value6 = load<U32>(value3, 168);
            if (!value6) goto done17;
            value1 = load<U32>(value6, 16);
        done17:;
            value6 = load<U32>(input, 16);
            if (S32(value1) >= S32(value6)) goto done15;
            word0 = load<U32>(input, 48);
            word1 = load<U32>(input, 72);
            reinterpret_cast<void(*)(U32, U32, U32)>(value5)(word0, word1, value2);
            word0 = load<U32>(input, 52);
            word1 = load<U32>(input, 72);
        } while (buffers1804(word0, word1, value2) != 4294967295u);
        indirect1800(load<U32>(input, 52));
        store<U32>(input, 60, 0u);
        value3 = load<U32>(input, 52);
        value6 = load<U32>(input, 16);
    done15:;
        word1 = load<U32>(input, 72);
        word0 = buffers1801(value3, word1, value6);
        value1 = load<U32>(input, 16);
        if (word0 == value1) goto done13;
        word0 = load<U32>(input, 72);
        word1 = load<U8>(input, 11);
        word0 = fillmemory(word0, word1, value1);
        goto done13;
    }
    word0 = load<U32>(input, 48);
    word1 = load<U32>(input, 72);
    reinterpret_cast<void(*)(U32, U32, U32)>(value5)(word0, word1, value2);
done13:;
    value1 = load<U32>(input, 16);
    value3 = load<U32>(input, 72);
    value2 = U32(load<U8>(input, 10));
    input = U32(load<U16>(input, 8));
    store<U8>(frame, 31, 0u);
    store<U16>(frame, 29, 26985u);
    store<U32>(frame, 16, value3);
    store<U32>(frame, 20, (sdiv<S32>(value1, (value2 * ((input >> 3) & 31u)))));
    word0 = browsercall3(4637535u, (frame + 29u), (frame + 16u));
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3265
void browserhooks3265(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word2;
    frame = clientmem::pushframe(16);
    if (load<U32>(input, 60)) {
        if (!load<U32>(input, 64)) goto done3;
    }
    indirect1800(load<U32>(input, 52));
    goto done2;
done3:;
    value2 = load<U32>(input, 40);
    value5 = load<U32>(input, 44);
    store<U8>(frame, 15, 0u);
    store<U16>(frame, 13, 26985u);
    value3 = U32(load<U8>(input, 10));
    value4 = load<U32>(input, 16);
    store<U32>(frame, 0, load<U32>(input, 72));
    store<U32>(frame, 4, (udiv((value4 >> 2), value3)));
    word0 = browsercall3(4636930u, (frame + 13u), frame);
    value3 = load<U32>(input, 52);
    if (!value3) {
        word0 = load<U32>(input, 48);
        word1 = load<U32>(input, 72);
        reinterpret_cast<void(*)(U32, U32, U32)>(value5)(word0, word1, value2);
        goto done2;
    }
    word1 = load<U32>(input, 72);
    word2 = load<U32>(input, 16);
    if (buffers1804(value3, word1, word2) == 4294967295u) {
        store<U32>(input, 60, 0u);
    }
repeat7:;
    value3 = 0u;
    value4 = load<U32>(input, 52);
    if (!value4) goto done8;
    value6 = load<U32>(value4, 168);
    if (!value6) goto done8;
    value3 = load<U32>(value6, 16);
done8:;
    if (S32(value2) > S32(value3)) goto done2;
    word1 = load<U32>(input, 72);
    if (buffers1801(value4, word1, value2) != value2) {
        word0 = load<U32>(input, 72);
        word1 = load<U8>(input, 35);
        word0 = fillmemory(word0, word1, value2);
    }
    word0 = load<U32>(input, 48);
    word1 = load<U32>(input, 72);
    reinterpret_cast<void(*)(U32, U32, U32)>(value5)(word0, word1, value2);
    goto repeat7;
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 3266
U32 browserhooks3266(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(input, 64, 1u);
    store<U32>(input, 36, 1382u);
    store<U32>(input, 4, 1383u);
    store<U32>(input, 44, 1384u);
    store<U32>(input, 56, 1u);
    store<U32>(input, 40, 1384u);
    store<U8>(frame, 15, 0u);
    value3 = browsercall3(4633926u, (frame + 15u), 0u);
    if (!value3) {
        sdlerror(396700u, 0u);
        goto done2;
    }
    store<U8>(frame, 14, 0u);
    value2 = U32((browsercall3(4634073u, (frame + 14u), 0u)) != 0u);
done2:;
    store<U32>(input, 68, value2);
    store<U32>(input, 60, value2);
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 3287
U32 browserhooks3287(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    frame = clientmem::pushframe(80);
    value6 = load<U32>(arg1, 68);
    store<U32>(frame, 48, value6);
    store<U16>(frame, 78, 105u);
    value4 = 4294967295u;
    if (S32((browsercall3(4634307u, (frame + 78u), (frame + 48u)))) < 0) {
        sdlerror(427367u, 0u);
        goto done2;
    }
    arg2 = load<U16>(arg1, 8);
    if (!(arg2 <= 33055u)) goto branch16;
    switch ((arg2 - 32776u)) {
        case 0: goto done15;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done5;
        case 6: goto done5;
        case 7: goto done5;
        case 8: goto done14;
        case 9: goto done5;
        case 10: goto done5;
        case 11: goto done5;
        case 12: goto done5;
        case 13: goto done5;
        case 14: goto done5;
        case 15: goto done5;
        case 16: goto done5;
        case 17: goto done5;
        case 18: goto done5;
        case 19: goto done5;
        case 20: goto done5;
        case 21: goto done5;
        case 22: goto done5;
        case 23: goto done5;
        case 24: goto done10;
        default: goto done17;
    }
done17:;
    switch ((arg2 - 8u)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done5;
        case 6: goto done5;
        case 7: goto done5;
        case 8: goto done12;
        default: goto done11;
    }
branch16:;
    switch ((arg2 - 36880u)) {
        case 0: goto done13;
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
        case 11: goto done5;
        case 12: goto done5;
        case 13: goto done5;
        case 14: goto done5;
        case 15: goto done5;
        case 16: goto done9;
        default: goto done18;
    }
done18:;
    if (!(arg2 == 33056u)) {
        if (arg2 == 37152u) goto done7;
        goto done5;
    done15:;
        value3 = 1u;
        goto done6;
    done14:;
        value3 = 2u;
        goto done6;
    done13:;
        value3 = 3u;
        goto done6;
    done12:;
        value3 = 4u;
        goto done6;
    done11:;
        if (arg2 != 4112u) goto done5;
        value3 = 5u;
        goto done6;
    done10:;
        value3 = 6u;
        goto done6;
    done9:;
        value3 = 7u;
        goto done6;
    }
    value3 = 8u;
    goto done6;
done7:;
    value3 = 9u;
done6:;
    store<U32>(6563492u, 0, 1u);
    store<U32>(6563488u, 0, value3);
    value4 = U32(load<U16>(((value3 * 20u) + 4561072u), 0u));
    word0 = 1u;
    goto done4;
done5:;
    value3 = 10u;
    store<U32>(6563488u, 0, 10u);
    store<U32>(6563492u, 0, 0u);
    value4 = 0u;
    word0 = 0u;
done4:;
    arg2 = word0;
    value5 = U32(value3 == 10u);
    value7 = value3 * 20u;
repeat20:;
    value3 = value4 & 65535u;
    if (value3) {
        if (value3 == 33056u) goto done19;
        value4 = 0u;
        if (value5) goto repeat20;
        if (arg2 == 10u) goto repeat20;
        value3 = arg2 + 1u;
        store<U32>(6563492u, 0, value3);
        value4 = U32(load<U16>(((value7 + (arg2 << 1)) + 4561072u), 0u));
        arg2 = value3;
        goto repeat20;
    }
    store<U32>(frame, 0, 383847u);
    sdlerror(371731u, frame);
    value4 = 4294967295u;
    goto done2;
done19:;
    store<U32>(arg1, 96, 1u);
    store<U16>(arg1, 8, 33056u);
    store<U8>(frame, 77, 0u);
    store<U32>(arg1, 4, (browserint(4634800u, (frame + 77u), 0u)));
    arg2 = 128u;
    value3 = load<U16>(arg1, 8);
    switch ((value3 - 8u)) {
        case 0: goto done22;
        case 1: goto done23;
        case 2: goto done23;
        case 3: goto done23;
        case 4: goto done23;
        case 5: goto done23;
        case 6: goto done23;
        case 7: goto done23;
        case 8: goto done22;
        default: goto done24;
    }
done24:;
    if (value3 == 4112u) goto done22;
done23:;
    arg2 = 0u;
done22:;
    store<U8>(arg1, 11, arg2);
    arg2 = load<U16>(arg1, 12);
    value5 = load<U8>(arg1, 10);
    store<U32>(arg1, 16, (arg2 * (value5 * ((value3 >> 3) & 31u))));
    if (value6) {
        value4 = 0u;
        store<U8>(frame, 76, 0u);
        store<U32>(frame, 72, 1768515945u);
        store<U32>(frame, 32, value5);
        store<U32>(frame, 36, arg2);
        store<U32>(frame, 40, 1406u);
        store<U32>(frame, 44, arg1);
        word0 = browsercall3(4634868u, (frame + 72u), (frame + 32u));
        goto done2;
    }
    value4 = 0u;
    store<U8>(frame, 68, 0u);
    store<U32>(frame, 64, 1768515945u);
    store<U32>(frame, 16, value5);
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 24, 1407u);
    store<U32>(frame, 28, arg1);
    word0 = browsercall3(4636520u, (frame + 64u), (frame + 16u));
done2:;
    clientmem::popframe(frame, 80);
    return value4;
}

// 原函式 3288
void browserhooks3288(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U16>(frame, 14, 105u);
    store<U32>(frame, 0, load<U32>(input, 68));
    word0 = browsercall3(4638015u, (frame + 14u), frame);
    clientmem::popframe(frame, 16);
}

// 原函式 3393
void browserhooks3393(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 allocatedblock2;
    U32 word1, word2;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(arg2, 4);
    word0 = value6;
    word1 = load<U32>(arg3, 8);
    value4 = load<U32>(word1, 4) + 1u;
    word1 = value4;
    if (word0 < word1) goto done2;
    value5 = load<U32>((arg1 - 25347u), 0u);
    arg3 = value6 - value4;
    word0 = arg3;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + value4;
    do {
        arg1 = U32(load<U8>(arg2, 0)) - 9u;
        word0 = arg1;
        if (word0 > 23u) goto done7;
        if (!((1u << (arg1 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg3;
    } while (arg3);
    goto done5;
done7:;
    do {
        arg1 = arg3 - 1u;
        value4 = U32(load<U8>((arg2 + arg1), 0u)) - 9u;
        if (value4 > 23u) goto done4;
        if (!((1u << (value4 & 31)) & 8388635u)) goto done4;
        arg3 = arg1;
    } while (arg3);
done5:;
    arg3 = 0u;
    store<U8>(frame, 11, 0u);
    arg1 = frame;
    goto done3;
done4:;
    if (arg3 >= 4294967280u) goto done2;
    if (arg3 >= 11u) {
        value4 = (arg3 + 16u) & 4294967280u;
        arg1 = newblock(value4);
        store<U32>(frame, 8, (value4 | 2147483648u));
        store<U32>(frame, 0, arg1);
        store<U32>(frame, 4, arg3);
        goto done9;
    }
    store<U8>(frame, 11, arg3);
    arg1 = frame;
done9:;
    word0 = copymemory(arg1, arg2, arg3);
done3:;
    store<U8>((arg1 + arg3), 0u, 0u);
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    arg1 = allocblock(64u);
    store<U32>(allocatedblock, 24, arg1);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(arg1, 0, 21u);
    store<U32>(allocatedblock, 16, 1u);
    value10 = allocatedblock + 12u;
    word1 = load<U32>(frame, 0);
    arg1 = load<U8>(frame, 11);
    arg2 = S32(S8(arg1)) < 0;
    word2 = load<U32>(frame, 4);
    owners544(value10, (arg2 ? word1 : frame), (arg2 ? word2 : arg1));
    value11 = load<U32>(value5, 1420);
    store<U32>(value5, 1420, (value11 + 1u));
    arg1 = load<U32>((value5 + 1412u), 0u);
    word0 = arg1;
    value12 = load<U32>(value5, 1408);
    value7 = value12 + 1u;
    word1 = value7;
    if (word0 < word1) {
        arg2 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg3 = arg2;
            arg2 = arg3 << 1;
        } while (arg3 < value7);
        value8 = load<U32>((value5 + 1416u), 0u);
        allocatedblock2 = allocblock((arg3 << 4));
        value13 = load<U32>(value5, 1408);
        if (value13) {
            arg1 = 0u;
            do {
                arg2 = arg1 << 4;
                value6 = allocatedblock2 + arg2;
                arg2 = arg2 + value8;
                store<U32>(value6, 0, load<U32>(arg2, 0));
                store<U32>(value6, 4, load<U32>(arg2, 4));
                store<U32>(value6, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value6, 12, U32(load<U8>(arg2, 12)));
                ++arg1;
                word0 = arg1;
            } while (word0 != value13);
        }
        freeblock(value8);
        store<U32>(value5, 1416, allocatedblock2);
        store<U32>(value5, 1412, arg3);
    }
    arg1 = (load<U32>((value5 + 1416u), 0u)) + (value12 << 4);
    store<U32>(arg1, 4, value10);
    store<U32>(arg1, 0, value11);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, allocatedblock);
    store<U32>(value5, 1408, value7);
    textview{frame}.release();
    clientmem::popframe(frame, 16);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3399
void browserhooks3399(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1, word2, word3;
    arg2 = clientmem::pushframe(96);
    if (load<U32>(arg3, 0) != 5u) {
        recordwriters381(371636u, 0u);
        store<U32>(arg2, 8, 0u);
        arg1 = load<U32>(arg1, 24);
        if (!arg1) goto done3;
        word0 = arg1;
        word1 = arg2 + 8u;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done4;
    }
    word2 = load<U32>(arg3, 8);
    value3 = browserhooks495((arg2 + 56u), word2);
    buffers904((arg2 + 8u), value3);
    word0 = load<U32>(arg2, 12);
    if (load<U32>(word0, 16) == 3u) {
        strings579((arg2 + 8u), value3, 420583u);
        word0 = load<U32>(arg2, 12);
        if (load<U32>(word0, 16) == 3u) goto done7;
    }
    store<U32>(arg2, 16, 0u);
    store<U64>(arg2, 8, 0ull);
    word0 = arg3;
    arg3 = arg2 + 8u;
    owners844(word0, arg3);
    word1 = load<U32>(arg2, 8);
    word3 = S32(load<S8>(arg2, 19)) < 0;
    store<U32>(arg2, 0, (word3 ? word1 : arg3));
    recordwriters381(377935u, arg2);
    textview{arg2, 8}.release();
    store<U32>(arg2, 8, 0u);
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done3;
    word0 = arg1;
    word1 = arg2 + 8u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    goto done6;
done7:;
    store<U64>(arg2, 48, 0ull);
    store<U64>(arg2, 40, 0ull);
    store<U64>(arg2, 32, 0ull);
    store<U64>(arg2, 24, 0ull);
    store<U64>(arg2, 16, 0ull);
    store<U64>(arg2, 8, 0ull);
    buffers904((arg2 + 80u), value3);
    arg3 = load<U32>(arg2, 84);
    word0 = arg3;
    if (load<U32>(word0, 16) != 3u) goto done2;
    arg3 = load<U32>(arg3, 24);
    word1 = load<U32>(arg3, 0);
    word3 = S32(load<S8>(arg3, 11)) < 0;
    assignterminatedtext((arg2 + 8u), (word3 ? word1 : arg3));
    strings579((arg2 + 80u), value3, 420583u);
    arg3 = load<U32>(arg2, 84);
    word0 = arg3;
    if (load<U32>(word0, 16) != 3u) goto done2;
    arg3 = load<U32>(arg3, 24);
    word1 = load<U32>(arg3, 0);
    word3 = S32(load<S8>(arg3, 11)) < 0;
    assignterminatedtext((arg2 + 20u), (word3 ? word1 : arg3));
    strings579((arg2 + 80u), value3, 419228u);
    word0 = load<U32>(arg2, 84);
    if (load<U32>(word0, 16) == 3u) {
        strings579((arg2 + 80u), value3, 419228u);
        arg3 = load<U32>(arg2, 84);
        word0 = arg3;
        if (load<U32>(word0, 16) != 3u) goto done2;
        arg3 = load<U32>(arg3, 24);
        word1 = load<U32>(arg3, 0);
        word3 = S32(load<S8>(arg3, 11)) < 0;
        assignterminatedtext((arg2 + 32u), (word3 ? word1 : arg3));
    }
    store<U32>(arg2, 80, (arg2 + 8u));
    arg1 = load<U32>(arg1, 24);
    if (!arg1) goto done3;
    word0 = arg1;
    word1 = arg2 + 80u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 24);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    textview{arg2, 44}.release();
    textview{arg2, 32}.release();
    textview{arg2, 20}.release();
    textview{arg2, 8}.release();
done6:;
    if (!load<U32>(value3, 12)) goto done4;
    arg3 = 0u;
    do {
        word0 = load<U32>(value3, 0) + arg3;
        if (S32(load<S8>(word0, 0)) < 0) goto done15;
        arg1 = load<U32>(value3, 4) + (arg3 << 5);
        word0 = owners420((arg1 + 16u));
        textview{arg1}.release();
    done15:;
        ++arg3;
        word0 = arg3;
    } while (word0 != load<U32>(value3, 12));
    freeblock(load<U32>(value3, 0));
done4:;
    clientmem::popframe(arg2, 96);
    return;
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3424
void browserhooks3424(U32 input) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(input, 4);
    word1 = load<U32>(word1, 60);
    store<U32>(frame, 0, load<U32>(word1, 0));
    store<U32>(frame, 8, 1u);
    store<U8>(frame, 15, 0u);
    store<U32>(frame, 4, (frame + 15u));
    word0 = browserint(4613535u, 303302u, frame);
    clientmem::popframe(frame, 16);
}

// 原函式 3427
void browserhooks3427(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    frame = clientmem::pushframe(16);
    arg3 = load<U32>(arg3, 0);
    if (!arg3) goto done2;
    arg2 = load<U32>(arg2, 0);
    if (load<U8>(arg2, 0)) goto done2;
    arg1 = load<U32>(arg1, 4);
    value4 = load<U32>(arg1, 4);
    store<U32>(arg1, 4, (value4 + 1u));
    if (S32(value4) >= 9) {
        indirect1412(load<U32>(arg1, 0), arg1);
        goto done2;
    }
    word0 = load<U32>(arg1, 60);
    arg1 = load<U32>(word0, 0);
    store<U32>(frame, 8, arg3);
    store<U32>(frame, 4, arg2);
    store<U32>(frame, 0, arg1);
    word0 = browserint(4613535u, 303302u, frame);
done2:;
    clientmem::popframe(frame, 16);
}

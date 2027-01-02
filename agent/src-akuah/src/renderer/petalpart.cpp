#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 1265
void drawpetalpart(U32 group, U32 index) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 copydest;
    U32 word3;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0;
    F64 value13 = 0, value14 = 0;
    frame = clientmem::pushframe(240);
    value3 = load<U32>(group, 12);
    store<U8>(frame, 220, 0u);
    store<U8>(frame, 232, 0u);
    store<U64>(frame, 212, 0ull);
    store<U8>(frame, 206, 0u);
    store<U16>(frame, 204, 1u);
    store<U64>(frame, 196, 0ull);
    store<U64>(frame, 224, 0ull);
    store<U32>(frame, 192, 0u);
    word1 = load<U32>(group, 0);
    store<U8>(frame, 207, load<U32>(word1, 0));
    store<U8>(frame, 208, index);
    word0 = load<U32>(group, 4) + (index << 2);
    index = load<U32>(word0, 0);
    if (!index) {
        word0 = load<U32>(group, 8);
        index = load<U32>(word0, 0);
        savecanvas(load<U32>(index, 228));
        copydest = copymemory((frame | 4u), index, 184u);
        store<U8>(frame, 206, 1u);
        value3 = petalobject(value3);
        word0 = value3;
        word1 = load<U32>(group, 8);
        word1 = load<U32>(word1, 0);
        word2 = frame + 192u;
        word3 = load<U32>(value3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        group = copymemory(index, copydest, 178u);
        beginpath(load<U32>(group, 228));
        restorecanvas(load<U32>(group, 228));
        goto done2;
    }
    word0 = load<U32>(index, 72);
    value4 = load<U32>(word0, 24);
    value3 = load<U32>(index, 84);
    store<U32>(frame, 196, index);
    composeflash((frame + 200u), load<U32>(index, 80));
    store<U8>(frame, 205, 1u);
    if (load<U8>(value3, 352)) {
        store<F32>(frame, 212, F32(load<F64>(value3, 360)));
        goto done4;
    }
    mathusers452(value3);
    index = U32(load<U8>(value3, 352));
    store<F32>(frame, 212, F32(load<F64>(value3, 360)));
    if (index) goto done4;
    mathusers452(value3);
done4:;
    store<F32>(frame, 216, F32(load<F64>(value3, 368)));
    word0 = load<U32>(group, 16);
    word0 = load<U32>(word0, 0);
    if (load<U8>(word0, 27)) {
        word0 = load<U32>(group, 8);
        index = load<U32>(word0, 0);
        if (!load<U8>(value3, 352)) {
            mathusers452(value3);
        }
        value13 = load<F64>(value3, 376);
        store<U8>(index, 48, 1u);
        value6 = load<F32>(index, 16);
        value8 = load<F32>(index, 0);
        value9 = load<F32>(index, 8);
        store<F32>(index, 16, (value6 + ((value8 * 0.0f) + (value9 * 0.0f))));
        value5 = load<F32>(index, 20);
        value10 = load<F32>(index, 4);
        value11 = load<F32>(index, 12);
        store<F32>(index, 20, (value5 + ((value10 * 0.0f) + (value11 * 0.0f))));
        value13 = F64(F32(value13));
        value14 = trigsine(value13);
        value12 = value5 * 0.0f;
        value5 = F32(trigcosine(value13));
        value7 = F32(value14);
        store<F32>(index, 12, (value12 + ((value11 * value5) - (value10 * value7))));
        value6 = value6 * 0.0f;
        store<F32>(index, 8, (value6 + ((value9 * value5) - (value8 * value7))));
        store<F32>(index, 4, (value12 + ((value10 * value5) + (value11 * value7))));
        store<F32>(index, 0, (value6 + ((value8 * value5) + (value9 * value7))));
    }
    word0 = value4;
    word1 = load<U32>(group, 8);
    word1 = load<U32>(word1, 0);
    word2 = frame + 192u;
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 168);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done2:;
    clientmem::popframe(frame, 240);
}

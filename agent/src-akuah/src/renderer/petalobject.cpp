#include "functions.hpp"

// 原函式 765
U32 petalobject(U32 icon) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word2;
    F32 real0;
    frame = clientmem::pushframe(48);
    word2 = load<U8>(icon, 10);
    value3 = U32(load<U16>((word2 ? (icon + 10u) : (icon + 8u)), 0u));
    value2 = owners1590();
    value4 = load<U32>(icon, 24);
    store<U64>(frame, 17, 0ull);
    store<U8>(frame, 32, 0u);
    store<U32>(frame, 28, 0u);
    store<U16>(frame, 8, value3);
    store<U64>(frame, 10, 0ull);
    store<U16>(frame, 6, value3);
    store<U16>(frame, 40, value3);
    recordwriters1589(value2, (frame + 8u), value4, (frame + 6u));
    if (U32(load<U8>(icon, 212)) == (value3 & 255u)) {
        if (U32(load<U8>(icon, 213)) == (value3 >> 8)) goto done2;
    }
    value2 = load<U32>(icon, 208);
    store<U32>(icon, 208, 0u);
    if (!value2) goto done2;
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done2:;
    store<U16>(icon, 212, value3);
    value2 = icon + 216u;
    word0 = load<U8>(icon, 216);
    if (word0 != U32(load<U8>(frame, 8))) goto done5;
    word0 = load<U8>(icon, 217);
    if (word0 != U32(load<U8>(frame, 9))) goto done5;
    if ((comparebytes((icon + 218u), ((frame + 8u) | 2u), 14u))) goto done5;
    word0 = load<U8>(icon, 232);
    if (word0 != U32(load<U8>(frame, 24))) goto done5;
    real0 = load<F32>(icon, 236);
    if (real0 != load<F32>(frame, 28)) goto done5;
    word0 = load<U8>(icon, 240);
    if (word0 == U32(load<U8>(frame, 32))) goto done4;
done5:;
    value4 = load<U32>(icon, 208);
    store<U32>(icon, 208, 0u);
    if (!value4) goto done4;
    word0 = value4;
    word1 = load<U32>(value4, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done4:;
    store<U64>(value2, 0, load<U64>(frame, 8));
    store<U8>(value2, 24, U32(load<U8>(frame, 32)));
    store<U64>(value2, 16, load<U64>(frame, 24));
    store<U64>(value2, 8, load<U64>(frame, 16));
    value2 = load<U32>(icon, 208);
    if (value2) goto done6;
    initpetals();
    initpetals();
    word1 = load<U32>((((value3 & 255u) * 40u) + 5716288u), 0u);
    value2 = reinterpret_cast<U32(*)(U32)>(word1)((frame + 8u));
    value3 = load<U32>(icon, 208);
    store<U32>(icon, 208, value2);
    if (!value3) goto done6;
    word0 = value3;
    word1 = load<U32>(value3, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value2 = load<U32>(icon, 208);
done6:;
    clientmem::popframe(frame, 48);
    return value2;
}

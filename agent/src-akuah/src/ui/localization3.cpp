#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 2603
void localization2603(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value3 = load<U32>(frame, 40);
    value4 = load<U32>(frame, 32);
    if (!value4) goto done2;
    value6 = load<U64>(4429136u, 0);
    arg2 = value3;
    if (value4 & 1u) {
        arg2 = load<U8>(value3, 52);
        if (arg2 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done2;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg2, 52);
        if (value5 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 72u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 52, 255u);
        value5 = load<U8>(arg2, 108);
        if (value5 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = arg2 + 60u;
            word2 = load<U32>(((frame + 72u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 108, 255u);
        arg2 = arg2 + 112u;
        word0 = arg2;
    } while (word0 != value4);
done2:;
    freeblock(value3);
    if (U32(load<U8>(6434900u, 0)) & 1u) {
        arg2 = load<U32>(6434896u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 115964499396ull);
    word0 = 6434896u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 382404u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6434900u, 0, 1u);
done8:;
    store<U32>(frame, 28, 1u);
    store<U8>(frame, 40, 10u);
    store<U64>(frame, 32, 4596373779694328218ull);
    store<U32>(frame, 24, (frame + 32u));
    store<U64>(frame, 8, load<U64>(frame, 24));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 2605
void localization2605(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    F32 value8 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6434908u, 0)) & 1u) {
        value3 = load<U32>(6434904u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 94489678119ull);
    word0 = 6434904u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 397607u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6434908u, 0, 1u);
done8:;
    value8 = load<F32>(arg2, 36);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 72, 9u);
    store<F32>(frame, 64, (value8 / F32(arg2)));
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6434916u, 0)) & 1u) {
        value3 = load<U32>(6434912u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 103079600820ull);
    word0 = 6434912u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 385716u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6434916u, 0, 1u);
done12:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 64, 1065353216u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2612
void localization2612(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(160);
    localization558(arg1, arg2);
    store<U8>(frame, 132, 0u);
    store<U64>(frame, 112, 0ull);
    store<U64>(frame, 117, 0ull);
    store<U16>(frame, 140, 2u);
    store<U32>(frame, 136, 1096810496u);
    indirect488((arg1 + 4u), (frame + 112u));
    value4 = load<U32>(frame, 120);
    value5 = load<U32>(frame, 112);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 152, value7);
            word0 = frame + 144u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 152u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 152, value7);
            word0 = frame + 144u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 152u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 152, value7);
            word0 = frame + 144u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 152u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    value3 = load<U8>(arg2, 5);
    if (U32(U32(value3 < 8u) ? value3 : 8u) >= 8u) {
        if (U32(load<U8>(6434924u, 0)) & 1u) {
            value3 = load<U32>(6434920u, 0);
            goto done9;
        }
        buffers386((frame + 112u), 158914188777ull);
        word0 = 6434920u;
        if (!load<U8>(frame, 116)) {
            store<U32>(frame, 68, 398825u);
            store<U32>(frame, 64, 37u);
            recordwriters381(376503u, (frame + 64u));
            word1 = 0u;
            goto done11;
        }
        word1 = load<U32>(frame, 112);
    done11:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6434924u, 0, 1u);
    done9:;
        store<U64>(frame, 56, 0ull);
        store<U64>(frame, 104, 0ull);
        localization423(arg1, value3, (frame + 56u));
    }
    if (U32(load<U8>(arg2, 5)) <= 6u) {
        if (U32(load<U8>(6434932u, 0)) & 1u) {
            value3 = load<U32>(6434928u, 0);
            goto done15;
        }
        buffers386((frame + 112u), 146029288125ull);
        word0 = 6434928u;
        if (!load<U8>(frame, 116)) {
            store<U32>(frame, 36, 400061u);
            store<U32>(frame, 32, 34u);
            recordwriters381(376503u, (frame + 32u));
            word1 = 0u;
            goto done17;
        }
        word1 = load<U32>(frame, 112);
    done17:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6434932u, 0, 1u);
    done15:;
        store<U64>(frame, 24, 0ull);
        store<U64>(frame, 96, 0ull);
        localization423(arg1, value3, (frame + 24u));
        if (U32(load<U8>(6434940u, 0)) & 1u) {
            value3 = load<U32>(6434936u, 0);
            goto done19;
        }
        buffers386((frame + 112u), 137439341955ull);
        word0 = 6434936u;
        if (!load<U8>(frame, 116)) {
            store<U32>(frame, 20, 388483u);
            store<U32>(frame, 16, 32u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done21;
        }
        word1 = load<U32>(frame, 112);
    done21:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6434940u, 0, 1u);
    done19:;
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 88, 0ull);
        localization423(arg1, value3, (frame + 8u));
        goto done13;
    }
    if (U32(load<U8>(6434948u, 0)) & 1u) {
        value3 = load<U32>(6434944u, 0);
        goto done23;
    }
    buffers386((frame + 112u), 188978954606ull);
    word0 = 6434944u;
    if (!load<U8>(frame, 116)) {
        store<U32>(frame, 52, 393582u);
        store<U32>(frame, 48, 44u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done25;
    }
    word1 = load<U32>(frame, 112);
done25:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6434948u, 0, 1u);
done23:;
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 80, 0ull);
    localization423(arg1, value3, (frame + 40u));
done13:;
    clientmem::popframe(frame, 160);
}

// 原函式 2613
void localization2613(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U64 value6 = 0;
    F32 value7 = 0, value8 = 0;
    F64 decimal1;
    frame = clientmem::pushframe(128);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6435388u, 0)) & 1u) {
        value3 = load<U32>(6435384u, 0);
        goto done2;
    }
    buffers386((frame + 80u), 85899748218ull);
    word0 = 6435384u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 52, 402298u);
        store<U32>(frame, 48, 20u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 80);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6435388u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 60);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 56);
    value8 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 72, (frame + 80u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 40, load<U64>(frame, 72));
    decimal1 = F64(((F32((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422928u)), 0u)))) * 3.0f));
    store<F32>(frame, 80, (F32((decimal1 / (1000.0 / ((F64(value8) * 0.5) + F64(value7)))))));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6435396u, 0)) & 1u) {
        value3 = load<U32>(6435392u, 0);
        goto done6;
    }
    buffers386((frame + 80u), 115964519165ull);
    word0 = 6435392u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 402173u);
        store<U32>(frame, 32, 27u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 80);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6435396u, 0, 1u);
done6:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 68, 1u);
    store<U8>(frame, 88, 9u);
    value5 = frame + 80u;
    store<U32>(frame, 64, value5);
    store<U64>(frame, 24, load<U64>(frame, 64));
    decimal1 = F64((((F32((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422928u)), 0u)))) * 3.0f) * 7.0f));
    store<F32>(frame, 80, (F32((decimal1 / 0.36363636363636365))));
    localization423(arg1, value3, (frame + 24u));
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1096810496u);
    indirect488((arg1 + 4u), value5);
    value3 = load<U32>(frame, 88);
    value4 = load<U32>(frame, 80);
    if (!value4) goto done10;
    value6 = load<U64>(4429136u, 0);
    arg2 = value3;
    if (value4 & 1u) {
        arg2 = load<U8>(value3, 52);
        if (arg2 != 255u) {
            store<U64>(frame, 120, value6);
            word0 = frame + 112u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 120u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done10;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg2, 52);
        if (value5 != 255u) {
            store<U64>(frame, 120, value6);
            word0 = frame + 112u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 120u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 52, 255u);
        value5 = load<U8>(arg2, 108);
        if (value5 != 255u) {
            store<U64>(frame, 120, value6);
            word0 = frame + 112u;
            word1 = arg2 + 60u;
            word2 = load<U32>(((frame + 120u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 108, 255u);
        arg2 = arg2 + 112u;
        word0 = arg2;
    } while (word0 != value4);
done10:;
    freeblock(value3);
    if (U32(load<U8>(6435404u, 0)) & 1u) {
        arg2 = load<U32>(6435400u, 0);
        goto done16;
    }
    buffers386((frame + 80u), 171799066609ull);
    word0 = 6435400u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 20, 374769u);
        store<U32>(frame, 16, 40u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done18;
    }
    word1 = load<U32>(frame, 80);
done18:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6435404u, 0, 1u);
done16:;
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 56, 0ull);
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 128);
}

// 原函式 2619
void localization2619(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F64 decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6435412u, 0)) & 1u) {
        value3 = load<U32>(6435408u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 167504126769ull);
    word0 = 6435408u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 402225u);
        store<U32>(frame, 16, 39u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6435412u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 28));
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    arg2 = arg2 << 3;
    value5 = arg2 + 4422848u;
    decimal1 = (load<F64>((value4 ? value5 : (arg2 + 4422688u)), 0u)) * 0.5;
    store<F32>(frame, 24, (F32((decimal1 / (load<F64>((value4 ? value5 : (arg2 + 4422928u)), 0u))))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2624
void localization2624(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F64 decimal1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6436284u, 0)) & 1u) {
        value3 = load<U32>(6436280u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 124554450654ull);
    word0 = 6436280u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 399070u);
        store<U32>(frame, 32, 29u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6436284u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    decimal1 = ((F64(((F32((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422928u)), 0u)))) * 3.0f))) * 0.85) * F64(value6);
    store<F32>(frame, 56, F32(decimal1));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6436292u, 0)) & 1u) {
        value3 = load<U32>(6436288u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 115964519165ull);
    word0 = 6436288u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 402173u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6436292u, 0, 1u);
done6:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    decimal1 = F64((((F32((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422928u)), 0u)))) * 3.0f) * 7.0f));
    store<F32>(frame, 56, (F32((decimal1 / 0.36363636363636365))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 2628
void localization2628(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0;
    F64 decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6436300u, 0)) & 1u) {
        value3 = load<U32>(6436296u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 98784650009ull);
    word0 = 6436296u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 402201u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6436300u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = F64((((F32((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422928u)), 0u)))) * 3.0f) * 7.0f));
    value6 = F32((decimal1 / 0.36363636363636365));
    store<F32>(frame, 24, ((value6 + value6) * F32(arg2)));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2632
void localization2632(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    F64 decimal1;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6437172u, 0)) & 1u) {
        value3 = load<U32>(6437168u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 137439355737ull);
    word0 = 6437168u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 402265u);
        store<U32>(frame, 32, 32u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437172u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 28));
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    arg2 = arg2 << 3;
    value5 = arg2 + 4422848u;
    decimal1 = (load<F64>((value4 ? value5 : (arg2 + 4422688u)), 0u)) * 3.3;
    store<F32>(frame, 64, (F32((decimal1 / (load<F64>((value4 ? value5 : (arg2 + 4422928u)), 0u))))));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6437180u, 0)) & 1u) {
        value3 = load<U32>(6437176u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 98784623691ull);
    word0 = 6437176u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 375883u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437180u, 0, 1u);
done12:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 72, 3u);
    store<U32>(frame, 64, 7u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2640
void localization2640(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    F64 value9 = 0, decimal1;
    frame = clientmem::pushframe(160);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6437620u, 0)) & 1u) {
        value3 = load<U32>(6437616u, 0);
        goto done2;
    }
    buffers386((frame + 120u), 124554414961ull);
    word0 = 6437616u;
    if (!load<U8>(frame, 124)) {
        store<U32>(frame, 84, 363377u);
        store<U32>(frame, 80, 29u);
        recordwriters381(376503u, (frame + 80u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 120);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437620u, 0, 1u);
done2:;
    store<U8>(frame, 144, 13u);
    store<U32>(frame, 156, 2u);
    store<U8>(frame, 136, 25u);
    store<U8>(frame, 128, 3u);
    store<U32>(frame, 152, (frame + 120u));
    store<U64>(frame, 72, load<U64>(frame, 152));
    store<U32>(frame, 120, 1u);
    localization423(arg1, value3, (frame + 72u));
    if (U32(load<U8>(6437628u, 0)) & 1u) {
        value3 = load<U32>(6437624u, 0);
        goto done6;
    }
    buffers386((frame + 120u), 124554421416ull);
    word0 = 6437624u;
    if (!load<U8>(frame, 124)) {
        store<U32>(frame, 68, 369832u);
        store<U32>(frame, 64, 29u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 120);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437628u, 0, 1u);
done6:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 128, 9u);
    store<U32>(frame, 112, (frame + 120u));
    store<U32>(frame, 116, 1u);
    store<U64>(frame, 56, load<U64>(frame, 112));
    store<F32>(frame, 120, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422928u)), 0u)) * 20.0))));
    localization423(arg1, value3, (frame + 56u));
    if (U32(load<U8>(6437636u, 0)) & 1u) {
        value4 = load<U32>(6437632u, 0);
        goto done10;
    }
    buffers386((frame + 120u), 107374570609ull);
    word0 = 6437632u;
    if (!load<U8>(frame, 124)) {
        store<U32>(frame, 52, 388209u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 120);
done12:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437636u, 0, 1u);
done10:;
    value6 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 13));
    value3 = U32(load<S8>(arg2, 9));
    value7 = U32(load<U8>(arg2, 5));
    value8 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 128, 9u);
    store<U32>(frame, 104, (frame + 120u));
    store<U32>(frame, 108, 1u);
    store<U64>(frame, 40, load<U64>(frame, 104));
    decimal1 = (load<F64>(((value7 << 3) + (value8 ? 4422848u : 4422688u)), 0u)) * 30.0;
    value9 = (value3 & 8u) ? 1.15 : 1.0;
    value9 = (value3 & 16u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value3) < 0) ? (value9 * 1.15) : value9;
    value9 = (value5 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value5 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value5) < 0) ? (value9 * 1.15) : value9;
    store<F32>(frame, 120, (F32((decimal1 * ((value6 & 32u) ? (value9 * 1.3224999999999998) : value9)))));
    localization423(arg1, value4, (frame + 40u));
    if (U32(load<U8>(6437644u, 0)) & 1u) {
        value3 = load<U32>(6437640u, 0);
        goto done14;
    }
    buffers386((frame + 120u), 107374579923ull);
    word0 = 6437640u;
    if (!load<U8>(frame, 124)) {
        store<U32>(frame, 36, 397523u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done16;
    }
    word1 = load<U32>(frame, 120);
done16:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437644u, 0, 1u);
done14:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 128, 9u);
    store<U32>(frame, 96, (frame + 120u));
    store<U32>(frame, 100, 1u);
    store<U64>(frame, 24, load<U64>(frame, 96));
    store<F32>(frame, 120, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 30.0))));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6437652u, 0)) & 1u) {
        arg2 = load<U32>(6437648u, 0);
        goto done18;
    }
    buffers386((frame + 120u), 103079598217ull);
    word0 = 6437648u;
    if (!load<U8>(frame, 124)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done20;
    }
    word1 = load<U32>(frame, 120);
done20:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6437652u, 0, 1u);
done18:;
    store<U32>(frame, 92, 1u);
    store<U8>(frame, 128, 10u);
    store<U64>(frame, 120, 4626322717216342016ull);
    store<U32>(frame, 88, (frame + 120u));
    store<U64>(frame, 8, load<U64>(frame, 88));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 160);
}

// 原函式 2663
void localization2663(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6442844u, 0)) & 1u) {
        arg2 = load<U32>(6442840u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 98784623619ull);
    word0 = 6442840u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 375811u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6442844u, 0, 1u);
done2:;
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 3u);
    store<U32>(frame, 24, 3u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2675
void localization2675(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6388792u, 0)) & 1u) {
        value3 = load<U32>(6388788u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 107374574598ull);
    word0 = 6388788u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 392198u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6388792u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F32>(frame, 56, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 12.0))));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6388800u, 0)) & 1u) {
        value3 = load<U32>(6388796u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 98784623691ull);
    word0 = 6388796u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 375883u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6388800u, 0, 1u);
done6:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 3u);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    store<U32>(frame, 56, U32(U32(U32(arg2 < 8u) ? arg2 : 8u) + 2u));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 2698
void localization2698(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6446360u, 0)) & 1u) {
        value3 = load<U32>(6446356u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 94489652911ull);
    word0 = 6446356u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 372399u);
        store<U32>(frame, 16, 22u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6446360u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(S32(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) * 30u) + 30u)))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2700
void localization2700(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6455896u, 0)) & 1u) {
        value3 = load<U32>(6455892u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 111669551045ull);
    word0 = 6455892u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 401349u);
        store<U32>(frame, 16, 26u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6455896u, 0, 1u);
done2:;
    if (!(U32(load<U8>(6455984u, 0)) & 1u)) {
        store<U64>(6455976u, 0, 4605155798967700685ull);
        store<U64>(6455968u, 0, 4605155798967700685ull);
        store<U64>(6455960u, 0, 4605380978949069210ull);
        store<U64>(6455952u, 0, 4605606158930437734ull);
        store<U64>(6455944u, 0, 4605831338911806259ull);
        store<U64>(6455936u, 0, 4606056518893174784ull);
        store<U64>(6455928u, 0, 4606281698874543309ull);
        store<U64>(6455920u, 0, 4606506878855911834ull);
        store<U64>(6455912u, 0, 4606732058837280358ull);
        store<U64>(6455904u, 0, 4606957238818648883ull);
        store<U8>(6455984u, 0, 1u);
    }
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    word0 = (U32(load<U8>(arg2, 5)) << 3) + 6455904u;
    value5 = load<F64>(word0, 0);
    if (value4 != 1u) {
        value5 = powerof(value5, F64(value4));
    }
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<F32>(frame, 24, (1.0f - F32(value5)));
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2710
void localization2710(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1;
    F64 value11 = 0, decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6456856u, 0)) & 1u) {
        value4 = load<U32>(6456852u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554450624ull);
    word0 = 6456852u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 399040u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6456856u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<U8>(arg2, 19));
    value8 = U32(load<U8>(arg2, 14));
    value9 = U32(load<U8>(arg2, 11));
    value10 = U32(load<S8>(arg2, 10));
    value3 = U32(load<U8>(arg2, 9));
    arg2 = U32(load<S8>(arg2, 8));
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = (load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422768u)), 0u)) * 1.4;
    value11 = (arg2 & 64u) ? 1.15 : 1.0;
    value11 = U32(S32(arg2) < 0) ? (value11 * 1.15) : value11;
    value11 = (value3 & 1u) ? (value11 * 1.15) : value11;
    value11 = (value3 & 2u) ? (value11 * 1.15) : value11;
    value11 = (value3 & 4u) ? (value11 * 1.15) : value11;
    value11 = U32(S32(value10) < 0) ? (value11 * 1.15) : value11;
    value11 = (value9 & 1u) ? (value11 * 1.15) : value11;
    value11 = (value8 & 1u) ? (value11 * 1.15) : value11;
    store<F32>(frame, 24, (F32((decimal1 * ((value7 & 64u) ? (value11 * 1.3224999999999998) : value11)))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2714
void localization2714(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6458592u, 0)) & 1u) {
        value3 = load<U32>(6458588u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 103079589652ull);
    word0 = 6458588u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 374548u);
        store<U32>(frame, 32, 24u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6458592u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 72, 15u);
    store<U16>(frame, 64, ((value4 << 8) | 95u));
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6458600u, 0)) & 1u) {
        value3 = load<U32>(6458596u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 115964500435ull);
    word0 = 6458596u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 383443u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6458600u, 0, 1u);
done12:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    store<F32>(frame, 64, (F32(((F64((load<F32>(((arg2 << 2) + 4525168u), 0u)))) * 0.7))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2721
void localization2721(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6459472u, 0)) & 1u) {
        value3 = load<U32>(6459468u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 176094051448ull);
    word0 = 6459468u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 392312u);
        store<U32>(frame, 16, 41u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6459472u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 50.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2728
void localization2728(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 value7 = 0;
    U64 value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6461208u, 0)) & 1u) {
        value4 = load<U32>(6461204u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 94489668801ull);
    word0 = 6461204u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 388289u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6461208u, 0, 1u);
done8:;
    value9 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value10 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    value7 = (value5 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value5 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value5 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value5) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value9 = (value9 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value10))));
    store<F32>(frame, 64, (U32(value9 > 1.0f) ? value9 : 1.0f));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6461216u, 0)) & 1u) {
        value3 = load<U32>(6461212u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 115964514132ull);
    word0 = 6461212u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 397140u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6461216u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 52, 2u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    value7 = load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(frame, 80, (F32((value7 * 36.0))));
    store<F32>(frame, 64, (F32((value7 * 0.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2735
void localization2735(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(128);
    localization558(arg1, arg2);
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1096810496u);
    indirect488((arg1 + 4u), (frame + 80u));
    value4 = load<U32>(frame, 88);
    value5 = load<U32>(frame, 80);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 120, value7);
            word0 = frame + 112u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 120u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 120, value7);
            word0 = frame + 112u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 120, value7);
            word0 = frame + 112u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6462900u, 0)) & 1u) {
        value3 = load<U32>(6462896u, 0);
        goto done8;
    }
    buffers386((frame + 80u), 128849401933ull);
    word0 = 6462896u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 52, 383053u);
        store<U32>(frame, 48, 30u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 80);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6462900u, 0, 1u);
done8:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 72, (frame + 80u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 40, load<U64>(frame, 72));
    store<F32>(frame, 80, ((F32(((powerof(1.4, (F64(U32(U32(arg2 < 8u) ? arg2 : 8u))))) * 1500.0))) / 1000.0f));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6462908u, 0)) & 1u) {
        value3 = load<U32>(6462904u, 0);
        goto done12;
    }
    buffers386((frame + 80u), 150324238377ull);
    word0 = 6462904u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 383017u);
        store<U32>(frame, 32, 35u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 80);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6462908u, 0, 1u);
done12:;
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 80, 1106247680u);
    store<U32>(frame, 64, (frame + 80u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6462916u, 0)) & 1u) {
        value3 = load<U32>(6462912u, 0);
        goto done16;
    }
    buffers386((frame + 80u), 150324238204ull);
    word0 = 6462912u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 20, 382844u);
        store<U32>(frame, 16, 35u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done18;
    }
    word1 = load<U32>(frame, 80);
done18:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6462916u, 0, 1u);
done16:;
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 88, 10u);
    store<U64>(frame, 80, 4604930618986332160ull);
    store<U32>(frame, 56, (frame + 80u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 128);
}

// 原函式 2736
void localization2736(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0;
    F32 magnitude;
    U32 value4 = 0, word0, word1;
    arg1 = clientmem::pushframe(80);
    if (load<U32>(arg3, 0) != 2u) {
        if (load<U8>(6263048u, 0)) {
            arg3 = load<U32>(6263044u, 0);
            goto done4;
        }
        arg3 = localization399(158914162576ull);
        store<U8>(6263048u, 0, 1u);
        store<U32>(6263044u, 0, arg3);
    done4:;
        formatlabel((arg1 + 8u), arg3, 0ull, 1u);
        buffers521(load<U64>(arg1, 8), 443314u);
        goto done2;
    }
    value4 = arg1 + 16u;
    arg2 = load<U32>(arg3, 8);
    word1 = load<U32>(arg2, 8);
    arg2 = load<U32>(arg2, 12);
    arg2 = U32(arg2 < 63u) ? arg2 : 63u;
    word0 = copymemory(value4, word1, arg2);
    store<U8>((arg2 + value4), 0u, 0u);
    value3 = F32(values460(value4));
    if (value3 < 0.0f) goto done7;
    if (value3 > 1.0f) goto done7;
    magnitude = __builtin_fabsf(value3);
    if (!(magnitude < __builtin_inff())) {
    done7:;
        if (load<U8>(6263056u, 0)) {
            arg3 = load<U32>(6263052u, 0);
            goto done8;
        }
        arg3 = localization399(128849412856ull);
        store<U8>(6263056u, 0, 1u);
        store<U32>(6263052u, 0, arg3);
    done8:;
        formatlabel(arg1, arg3, 0ull, 1u);
        buffers521(load<U64>(arg1, 0), 443314u);
        goto done2;
    }
    indirect1582(value3);
done2:;
    clientmem::popframe(arg1, 80);
}

// 原函式 2747
void localization2747(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg1 = clientmem::pushframe(96);
    arg2 = load<U8>(6245124u, 0);
    word0 = arg2;
    if (!(word0 & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
        arg2 = 1u;
    }
    if (!load<U32>(6245104u, 0)) {
        if (load<U8>(6263032u, 0)) {
            arg2 = load<U32>(6263028u, 0);
            goto done5;
        }
        buffers386((arg1 + 72u), 146029261225ull);
        word0 = 6263028u;
        if (!load<U8>(arg1, 76)) {
            store<U32>(arg1, 4, 373161u);
            store<U32>(arg1, 0, 34u);
            recordwriters381(376503u, arg1);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(arg1, 72);
    done7:;
        arg2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6263032u, 0, 1u);
    done5:;
        formatlabel((arg1 + 40u), arg2, 0ull, 1u);
        buffers521(load<U64>(arg1, 40), 443314u);
        goto done3;
    }
    if (load<U8>(6263040u, 0)) {
        arg3 = load<U32>(6263036u, 0);
        goto done9;
    }
    buffers386((arg1 + 72u), 146029288090ull);
    word0 = 6263036u;
    if (!load<U8>(arg1, 76)) {
        store<U32>(arg1, 20, 400026u);
        store<U32>(arg1, 16, 34u);
        recordwriters381(376503u, (arg1 + 16u));
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(arg1, 72);
done11:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6263040u, 0, 1u);
    arg2 = U32(load<U8>(6245124u, 0));
done9:;
    if (!(arg2 & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    store<U8>(arg1, 80, 3u);
    store<U32>(arg1, 72, load<U32>(6245104u, 0));
    formatlabel((arg1 + 32u), arg3, ((U64((arg1 + 72u))) | 4294967296ull), 1u);
    buffers521(load<U64>(arg1, 32), 443311u);
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    if (!load<U32>(6245104u, 0)) goto done15;
    arg3 = load<U32>(6245108u, 0);
    if (!arg3) goto done15;
    value3 = load<U32>(6245096u, 0);
    arg2 = 0u;
    do {
        if (S32(U32(load<S8>((arg2 + value3), 0u))) < 0) goto done17;
        value4 = load<U32>(6245100u, 0) + (arg2 * 12u);
        if (S32(load<S8>(value4, 11)) >= 0) goto done17;
        freeblock(load<U32>(value4, 0));
        value3 = load<U32>(6245096u, 0);
        arg3 = load<U32>(6245108u, 0);
    done17:;
        ++arg2;
        word0 = arg2;
    } while (word0 != arg3);
    store<U32>(6245104u, 0, 0u);
    word0 = fillmemory(value3, 128u, (arg3 + 8u));
    store<U8>((load<U32>(6245096u, 0) + arg3), 0u, 255u);
    arg2 = load<U32>(6245108u, 0);
    store<U32>(6245116u, 0, U32(U32(U32(arg2 == 7u) ? 6u : (arg2 - (arg2 >> 3))) - load<U32>(6245104u, 0)));
done15:;
    if (load<U8>(6245120u, 0)) goto done3;
    store<U8>(6245120u, 0, 1u);
    store<U32>(arg1, 52, 6245088u);
    store<U32>(arg1, 48, 4559424u);
    store<U32>(arg1, 64, (arg1 + 48u));
    store<U32>(arg1, 76, 6245088u);
    store<U32>(arg1, 72, 4559424u);
    arg3 = arg1 + 72u;
    store<U32>(arg1, 88, arg3);
    browserhooks1084(arg3);
    arg2 = load<U32>(arg1, 88);
    word1 = arg2;
    if (arg3 == word1) {
        arg2 = arg1 + 72u;
        word0 = load<U32>(arg1, 72) + 16u;
        goto done19;
    }
    if (arg2) {
        word0 = load<U32>(arg2, 0) + 20u;
    done19:;
        arg3 = word0;
        word0 = arg2;
        word1 = load<U32>(arg3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg2 = load<U32>(arg1, 64);
    word0 = arg2;
    if (word0 == (arg1 + 48u)) {
        arg2 = arg1 + 48u;
        word0 = load<U32>(arg1, 48) + 16u;
        goto done21;
    }
    if (!arg2) goto done3;
    word0 = load<U32>(arg2, 0) + 20u;
done21:;
    arg3 = word0;
    word0 = arg2;
    word1 = load<U32>(arg3, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done3:;
    clientmem::popframe(arg1, 96);
}

// 原函式 2749
void localization2749(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value3 = load<U32>(frame, 72);
    value4 = load<U32>(frame, 64);
    if (!value4) goto done2;
    value6 = load<U64>(4429136u, 0);
    arg2 = value3;
    if (value4 & 1u) {
        arg2 = load<U8>(value3, 52);
        if (arg2 != 255u) {
            store<U64>(frame, 104, value6);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done2;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg2, 52);
        if (value5 != 255u) {
            store<U64>(frame, 104, value6);
            word0 = frame + 96u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 104u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 52, 255u);
        value5 = load<U8>(arg2, 108);
        if (value5 != 255u) {
            store<U64>(frame, 104, value6);
            word0 = frame + 96u;
            word1 = arg2 + 60u;
            word2 = load<U32>(((frame + 104u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 108, 255u);
        arg2 = arg2 + 112u;
        word0 = arg2;
    } while (word0 != value4);
done2:;
    freeblock(value3);
    if (U32(load<U8>(6464652u, 0)) & 1u) {
        arg2 = load<U32>(6464648u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 90194695132ull);
    word0 = 6464648u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 381916u);
        store<U32>(frame, 32, 21u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6464652u, 0, 1u);
done8:;
    store<U8>(frame, 88, 12u);
    store<U32>(frame, 60, 2u);
    store<U16>(frame, 80, 1357u);
    store<U8>(frame, 72, 3u);
    store<U32>(frame, 56, (frame + 64u));
    store<U64>(frame, 24, load<U64>(frame, 56));
    store<U32>(frame, 64, 1u);
    localization423(arg1, arg2, (frame + 24u));
    if (U32(load<U8>(6464660u, 0)) & 1u) {
        arg2 = load<U32>(6464656u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 103079598217ull);
    word0 = 6464656u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6464660u, 0, 1u);
done12:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 72, 10u);
    store<U64>(frame, 64, 4618441417868443648ull);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2752
void localization2752(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0, word1;
    F64 value11 = 0, decimal1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6468988u, 0)) & 1u) {
        value3 = load<U32>(6468984u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 103079598217ull);
    word0 = 6468984u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 383113u);
        store<U32>(frame, 32, 24u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6468988u, 0, 1u);
done2:;
    store<U8>(frame, 64, 10u);
    store<U64>(frame, 56, 4621819117588971520ull);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6468996u, 0)) & 1u) {
        value3 = load<U32>(6468992u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 124554450624ull);
    word0 = 6468992u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 399040u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6468996u, 0, 1u);
done6:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<U8>(arg2, 19));
    value8 = U32(load<U8>(arg2, 14));
    value9 = U32(load<U8>(arg2, 11));
    value10 = U32(load<S8>(arg2, 10));
    value4 = U32(load<U8>(arg2, 9));
    arg2 = U32(load<S8>(arg2, 8));
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 48, (frame + 56u));
    store<U32>(frame, 52, 1u);
    store<U64>(frame, 8, load<U64>(frame, 48));
    decimal1 = load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422768u)), 0u);
    value11 = (arg2 & 64u) ? 1.15 : 1.0;
    value11 = U32(S32(arg2) < 0) ? (value11 * 1.15) : value11;
    value11 = (value4 & 1u) ? (value11 * 1.15) : value11;
    value11 = (value4 & 2u) ? (value11 * 1.15) : value11;
    value11 = (value4 & 4u) ? (value11 * 1.15) : value11;
    value11 = U32(S32(value10) < 0) ? (value11 * 1.15) : value11;
    value11 = (value9 & 1u) ? (value11 * 1.15) : value11;
    value11 = (value8 & 1u) ? (value11 * 1.15) : value11;
    store<F32>(frame, 56, (F32((decimal1 * ((value7 & 64u) ? (value11 * 1.3224999999999998) : value11)))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 2756
void localization2756(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
    U64 value8 = 0, value9 = 0;
    frame = clientmem::pushframe(80);
    if (load<U32>(arg3, 0) != 2u) {
        if (load<U8>(6263016u, 0)) {
            arg3 = load<U32>(6263012u, 0);
            goto done4;
        }
        arg3 = localization399(158914162576ull);
        store<U8>(6263016u, 0, 1u);
        store<U32>(6263012u, 0, arg3);
    done4:;
        formatlabel((frame + 24u), arg3, 0ull, 1u);
        buffers521(load<U64>(frame, 24), 443314u);
        goto done2;
    }
    word0 = load<U32>(arg3, 8);
    value8 = load<U64>(word0, 8);
    arg3 = U32(value8);
    arg2 = U32((value8 >> (32ull & 63)));
    word0 = arg2;
    if (!word0) goto done7;
    arg1 = arg2 + arg3;
    do {
        value4 = U32(load<U8>(arg3, 0)) - 9u;
        word0 = value4;
        if (word0 > 23u) goto done8;
        if (!((1u << (value4 & 31)) & 8388635u)) goto done8;
        ++arg3;
        --arg2;
    } while (arg2);
    arg3 = arg1;
    goto done7;
done8:;
    do {
        arg1 = arg2 - 1u;
        value4 = U32(load<U8>((arg3 + arg1), 0u)) - 9u;
        word0 = value4;
        if (word0 > 23u) goto done6;
        if (!((1u << (value4 & 31)) & 8388635u)) goto done6;
        arg2 = arg1;
    } while (arg2);
done7:;
    arg2 = 0u;
done6:;
    browserhooks1588((frame + 8u), (U64(arg3) | (U64(arg2) << (32ull & 63))));
    word0 = load<U32>(frame, 12);
    arg1 = load<U8>(frame, 19);
    word1 = arg1;
    arg1 = S32((arg1 << 24)) >> (24 & 31);
    arg2 = U32(S32(arg1) < 0) ? word0 : word1;
    word0 = arg2;
    if (!word0) goto done12;
    word0 = load<U32>(frame, 8);
    word0 = !U32(owners1085(U64(U64(U64(U32(U32(S32(arg1) < 0) ? word0 : (frame + 8u)))) | (U64(arg2) << (32ull & 63)))));
    if (word0) goto done12;
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    value6 = load<U32>(frame, 8);
    arg3 = load<U8>(frame, 19);
    value7 = S32((arg3 << 24)) >> (24 & 31);
    arg1 = S32(value7) < 0;
    value5 = arg1 ? value6 : (frame + 8u);
    word0 = load<U32>(frame, 12);
    arg1 = arg1 ? word0 : arg3;
    word0 = arg1;
    if (word0 < 4u) {
        arg3 = value5;
        arg2 = arg1;
        value4 = arg2;
        word0 = value4;
        goto done14;
    }
    value4 = arg1 - 4u;
    word0 = value4;
    if (word0 & 4u) {
        arg2 = arg1;
        goto done16;
    }
    arg2 = load<U32>(value5, 0) * 1540483477u;
    arg2 = (((arg2 >> 24) ^ arg2) * 1540483477u) ^ (arg1 * 1540483477u);
    arg1 = value4;
    arg3 = U32(S32(value7) < 0) ? (value6 + 4u) : ((frame + 8u) | 4u);
    value5 = arg3;
    word0 = value5;
done16:;
    if (value4 < 4u) goto done14;
    value4 = arg1;
    arg3 = value5;
    do {
        arg1 = load<U32>(arg3, 4) * 1540483477u;
        word0 = ((arg1 >> 24) ^ arg1) * 1540483477u;
        arg1 = load<U32>(arg3, 0) * 1540483477u;
        arg2 = word0 ^ (((((arg1 >> 24) ^ arg1) * 1540483477u) ^ (arg2 * 1540483477u)) * 1540483477u);
        arg3 = arg3 + 8u;
        value4 = value4 - 8u;
        word0 = value4;
    } while (word0 > 3u);
done14:;
    switch ((value4 - 1u)) {
        case 0: goto done20;
        case 1: goto done21;
        case 2: goto done22;
        default: goto done19;
    }
done22:;
    arg2 = (U32(load<U8>(arg3, 2)) << 16) ^ arg2;
done21:;
    arg2 = (U32(load<U8>(arg3, 1)) << 8) ^ arg2;
done20:;
    arg2 = (arg2 ^ U32(load<U8>(arg3, 0))) * 1540483477u;
done19:;
    arg1 = ((arg2 >> 13) ^ arg2) * 1540483477u;
    value8 = (U64(((arg1 >> 15) ^ arg1))) * 3432918353ull;
    if (matchglobaltextslot((frame + 8u), (U32(((value8 >> (32ull & 63)) ^ value8))), (frame + 56u))) {
        word0 = load<U32>(6245100u, 0);
        arg2 = load<U32>(frame, 56);
        arg1 = word0 + (arg2 * 12u);
        value4 = load<U32>(6245108u, 0);
        arg3 = load<U32>(6245096u, 0);
        word0 = arg3 + arg2;
        goto done23;
    }
    arg1 = 0u;
    arg3 = load<U32>(6245096u, 0);
    value4 = load<U32>(6245108u, 0);
    word0 = arg3 + value4;
done23:;
    arg2 = word0;
    if (word0 != (arg3 + value4)) {
        if (S32(load<S8>(arg1, 11)) < 0) {
            freeblock(load<U32>(arg1, 0));
            value4 = load<U32>(6245108u, 0);
            arg3 = load<U32>(6245096u, 0);
        }
        store<U32>(6245104u, 0, (load<U32>(6245104u, 0) - 1u));
        arg1 = 254u;
        value5 = arg2 - arg3;
        value6 = value5 - 8u;
        value8 = load<U64>((arg3 + (value6 & value4)), 0u);
        value8 = (value8 & ((value8 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value8) {
            value4 = 0u;
            goto done27;
        }
        value4 = 0u;
        value9 = load<U64>(arg2, 0);
        value9 = (value9 & ((value9 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value9) goto done27;
        word2 = U32(U64(__builtin_clzg(value8, 64))) >> 3;
        value4 = (word2 + (U32(U64(__builtin_ctzg(value9, 64))) >> 3)) < 8u;
        arg1 = value4 ? 4294967168u : 4294967294u;
    done27:;
        store<U8>((arg3 + value5), 0u, arg1);
        word0 = load<U32>(6245096u, 0);
        arg2 = load<U32>(6245108u, 0);
        store<U8>((word0 + ((arg2 & value6) + (arg2 & 7u))), 1u, arg1);
        store<U32>(6245116u, 0, (load<U32>(6245116u, 0) + value4));
    }
    if (load<U8>(6245120u, 0)) goto done11;
    store<U8>(6245120u, 0, 1u);
    store<U32>(frame, 36, 6245088u);
    store<U32>(frame, 32, 4559424u);
    store<U32>(frame, 48, (frame + 32u));
    store<U32>(frame, 60, 6245088u);
    store<U32>(frame, 56, 4559424u);
    arg1 = frame + 56u;
    store<U32>(frame, 72, arg1);
    browserhooks1084(arg1);
    arg3 = load<U32>(frame, 72);
    word1 = arg3;
    if (arg1 == word1) {
        arg3 = frame + 56u;
        word0 = load<U32>(frame, 56) + 16u;
        goto done30;
    }
    if (arg3) {
        word0 = load<U32>(arg3, 0) + 20u;
    done30:;
        arg1 = word0;
        word0 = arg3;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    arg3 = load<U32>(frame, 48);
    word0 = arg3;
    if (word0 == (frame + 32u)) {
        arg3 = frame + 32u;
        word0 = load<U32>(frame, 32) + 16u;
        goto done32;
    }
    if (!arg3) goto done11;
    word0 = load<U32>(arg3, 0) + 20u;
done32:;
    arg1 = word0;
    word0 = arg3;
    word1 = load<U32>(arg1, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done11;
done12:;
    if (load<U8>(6263024u, 0)) {
        arg3 = load<U32>(6263020u, 0);
        goto done34;
    }
    arg3 = localization399(167504123467ull);
    store<U8>(6263024u, 0, 1u);
    store<U32>(6263020u, 0, arg3);
done34:;
    formatlabel(frame, arg3, 0ull, 1u);
    buffers521(load<U64>(frame, 0), 443314u);
done11:;
    textview{frame, 8}.release();
done2:;
    clientmem::popframe(frame, 80);
}

// 原函式 2757
void localization2757(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 value7 = 0;
    U64 value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(128);
    localization558(arg1, arg2);
    store<U8>(frame, 68, 0u);
    store<U64>(frame, 48, 0ull);
    store<U64>(frame, 53, 0ull);
    store<U16>(frame, 76, 2u);
    store<U32>(frame, 72, 1096810496u);
    indirect488((arg1 + 4u), (frame + 48u));
    value4 = load<U32>(frame, 56);
    value5 = load<U32>(frame, 48);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 120u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6469016u, 0)) & 1u) {
        value4 = load<U32>(6469012u, 0);
        goto done8;
    }
    buffers386((frame + 48u), 94489668801ull);
    word0 = 6469012u;
    if (!load<U8>(frame, 52)) {
        store<U32>(frame, 36, 388289u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 48);
done10:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6469016u, 0, 1u);
done8:;
    value9 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value10 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 56, 9u);
    store<U32>(frame, 104, (frame + 48u));
    store<U32>(frame, 108, 1u);
    store<U64>(frame, 24, load<U64>(frame, 104));
    value7 = (value5 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value5 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value5 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value5) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value9 = (value9 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value10))));
    store<F32>(frame, 48, (U32(value9 > 1.0f) ? value9 : 1.0f));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6469024u, 0)) & 1u) {
        value3 = load<U32>(6469020u, 0);
        goto done12;
    }
    buffers386((frame + 48u), 146029273925ull);
    word0 = 6469020u;
    if (!load<U8>(frame, 52)) {
        store<U32>(frame, 20, 385861u);
        store<U32>(frame, 16, 34u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 48);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6469024u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 72, 9u);
    store<U8>(frame, 56, 9u);
    value7 = load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u);
    store<F32>(frame, 64, (F32((value7 * 4.0))));
    store<F32>(frame, 48, (F32((value7 * 5.0))));
    arg2 = U32(load<U16>(arg2, 4));
    store<U8>(frame, 88, 15u);
    store<U32>(frame, 100, 3u);
    store<U32>(frame, 96, (frame + 48u));
    store<U64>(frame, 8, load<U64>(frame, 96));
    word1 = arg2 & 255u;
    arg2 = arg2 >> 8;
    store<U16>(frame, 80, U32(word1 | U32(U32(U32(arg2 < 7u) ? arg2 : 7u) << 8)));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 128);
}

// 原函式 2761
void localization2761(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 real1;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    value3 = load<U16>(arg2, 4);
    if ((value3 & 255u) == 107u) {
        if (U32(load<U8>(6379960u, 0)) & 1u) {
            value4 = value3 >> 8;
            value3 = load<U32>(6379956u, 0);
            goto done3;
        }
        buffers386((frame + 72u), 176094051448ull);
        word0 = 6379956u;
        if (!load<U8>(frame, 76)) {
            store<U32>(frame, 52, 392312u);
            store<U32>(frame, 48, 41u);
            recordwriters381(376503u, (frame + 48u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(frame, 72);
    done5:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6379960u, 0, 1u);
        value4 = U32(load<U8>(arg2, 5));
    done3:;
        value5 = U32(load<U8>(arg2, 28));
        store<U32>(frame, 92, 1u);
        store<U8>(frame, 80, 9u);
        store<U32>(frame, 88, (frame + 72u));
        store<U64>(frame, 40, load<U64>(frame, 88));
        real1 = F32(((load<F64>((((value4 & 255u) << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 5.0));
        store<F32>(frame, 72, real1);
        localization423(arg1, value3, (frame + 40u));
    }
    if (U32(load<U8>(6379968u, 0)) & 1u) {
        value3 = load<U32>(6379964u, 0);
        goto done7;
    }
    buffers386((frame + 72u), 103079598217ull);
    word0 = 6379964u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 383113u);
        store<U32>(frame, 32, 24u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done9;
    }
    word1 = load<U32>(frame, 72);
done9:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379968u, 0, 1u);
done7:;
    store<U8>(frame, 80, 10u);
    store<U64>(frame, 72, 4621819117588971520ull);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6379976u, 0)) & 1u) {
        value3 = load<U32>(6379972u, 0);
        goto done11;
    }
    buffers386((frame + 72u), 94489652911ull);
    word0 = 6379972u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 372399u);
        store<U32>(frame, 16, 22u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 72);
done13:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379976u, 0, 1u);
done11:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    store<F32>(frame, 72, (load<F32>(((arg2 << 2) + 4525796u), 0u)));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 96);
}

// 原函式 2765
void localization2765(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 5u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    if (word0 < arg3) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        if (arg3 > 23u) goto done7;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done5;
done7:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        arg1 = arg3;
    } while (arg1);
done5:;
    if (load<U8>(6263008u, 0)) {
        arg2 = load<U32>(6263004u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 128849416075ull);
    word0 = 6263004u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 397195u);
        store<U32>(frame, 0, 30u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6263008u, 0, 1u);
done9:;
    formatlabel((frame + 40u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 40), 443314u);
    goto done3;
done4:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 16, (value5 | 2147483648u));
        store<U32>(frame, 8, arg3);
        store<U32>(frame, 12, arg1);
        goto done13;
    }
    store<U8>(frame, 19, arg1);
    arg3 = frame + 8u;
done13:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, 5u);
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 8u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    if (arg3 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 24}.release();
    textview{frame, 8}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2766
void localization2766(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6469896u, 0)) & 1u) {
        value3 = load<U32>(6469892u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 115964480399ull);
    word0 = 6469892u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 363407u);
        store<U32>(frame, 32, 27u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6469896u, 0, 1u);
done8:;
    store<U8>(frame, 72, 3u);
    store<U32>(frame, 64, 1u);
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 88, 14u);
    store<U32>(frame, 60, 2u);
    store<U8>(frame, 80, U32(U32(arg2 < 9u) ? arg2 : 9u));
    store<U32>(frame, 56, (frame + 64u));
    store<U64>(frame, 24, load<U64>(frame, 56));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6469904u, 0)) & 1u) {
        value3 = load<U32>(6469900u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 158914189846ull);
    word0 = 6469900u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 399894u);
        store<U32>(frame, 16, 37u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6469904u, 0, 1u);
done12:;
    store<U64>(frame, 8, 0ull);
    store<U64>(frame, 48, 0ull);
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2771
void localization2771(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 value7 = 0;
    U64 value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6471640u, 0)) & 1u) {
        value4 = load<U32>(6471636u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 94489668801ull);
    word0 = 6471636u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 388289u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471640u, 0, 1u);
done8:;
    value9 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value10 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    value7 = (value5 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value5 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value5 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value5) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value9 = (value9 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value10))));
    store<F32>(frame, 64, (U32(value9 > 1.0f) ? value9 : 1.0f));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6471648u, 0)) & 1u) {
        value3 = load<U32>(6471644u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 115964514132ull);
    word0 = 6471644u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 397140u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471648u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 52, 2u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    value7 = load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(frame, 80, (F32((value7 * 100.0))));
    store<F32>(frame, 64, (F32((value7 * 5.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 2773
void localization2773(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 4u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    if (word0 < arg3) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        if (arg3 > 23u) goto done7;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done5;
done7:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        arg1 = arg3;
    } while (arg1);
done5:;
    if (load<U8>(6263000u, 0)) {
        arg2 = load<U32>(6262996u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 128849416075ull);
    word0 = 6262996u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 397195u);
        store<U32>(frame, 0, 30u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6263000u, 0, 1u);
done9:;
    formatlabel((frame + 40u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 40), 443314u);
    goto done3;
done4:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 16, (value5 | 2147483648u));
        store<U32>(frame, 8, arg3);
        store<U32>(frame, 12, arg1);
        goto done13;
    }
    store<U8>(frame, 19, arg1);
    arg3 = frame + 8u;
done13:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, 4u);
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 8u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    if (arg3 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 24}.release();
    textview{frame, 8}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2783
void localization2783(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F64 value7 = 0;
    F32 value8 = 0, value9 = 0;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6471656u, 0)) & 1u) {
        value3 = load<U32>(6471652u, 0);
        goto done2;
    }
    buffers386((frame + 72u), 103079590763ull);
    word0 = 6471652u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 375659u);
        store<U32>(frame, 48, 24u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471656u, 0, 1u);
done2:;
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 72, 3u);
    store<U32>(frame, 88, (frame + 72u));
    store<U32>(frame, 92, 1u);
    store<U64>(frame, 40, load<U64>(frame, 88));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6471664u, 0)) & 1u) {
        value5 = load<U32>(6471660u, 0);
        goto done6;
    }
    buffers386((frame + 72u), 124554439735ull);
    word0 = 6471660u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 388151u);
        store<U32>(frame, 32, 29u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 72);
done8:;
    value5 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471664u, 0, 1u);
done6:;
    value8 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value9 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value4 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    value7 = (value4 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value4 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value4 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value4) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value8 = (value8 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value9))));
    store<F32>(frame, 72, ((U32(value8 > 1.0f) ? value8 : 1.0f) / 3.0f));
    localization423(arg1, value5, (frame + 24u));
    if (U32(load<U8>(6471672u, 0)) & 1u) {
        value3 = load<U32>(6471668u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 124554449049ull);
    word0 = 6471668u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 397465u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471672u, 0, 1u);
done10:;
    value8 = load<F32>(arg2, 36);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    store<F32>(frame, 72, ((value8 / F32(arg2)) / 3.0f));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 96);
}

// 原函式 2787
void localization2787(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6471692u, 0)) & 1u) {
        value3 = load<U32>(6471688u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 154619219705ull);
    word0 = 6471688u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 397049u);
        store<U32>(frame, 16, 36u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6471692u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(U32(arg2 * U32(U32(U32(U32(value4 < 8u) ? value4 : 8u) << 3) + 8u)))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 2792
void localization2792(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 0u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    if (word0 < arg3) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        if (arg3 > 23u) goto done7;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done5;
done7:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        arg1 = arg3;
    } while (arg1);
done5:;
    if (load<U8>(6262888u, 0)) {
        arg2 = load<U32>(6262884u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 128849416075ull);
    word0 = 6262884u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 397195u);
        store<U32>(frame, 0, 30u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262888u, 0, 1u);
done9:;
    formatlabel((frame + 40u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 40), 443314u);
    goto done3;
done4:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 16, (value5 | 2147483648u));
        store<U32>(frame, 8, arg3);
        store<U32>(frame, 12, arg1);
        goto done13;
    }
    store<U8>(frame, 19, arg1);
    arg3 = frame + 8u;
done13:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U64>(frame, 28, 0ull);
    store<U64>(frame, 20, 0ull);
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 8u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    if (arg3 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 24}.release();
    textview{frame, 8}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2796
void localization2796(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6472564u, 0)) & 1u) {
        value3 = load<U32>(6472560u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 137439325789ull);
    word0 = 6472560u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 372317u);
        store<U32>(frame, 32, 32u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472564u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    value5 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    value6 = ((F32(S32(U32(U32(U32(value4 < 8u) ? value4 : 8u) - 4u)))) * 0.15000000596046448f) * F32(value5);
    store<F32>(frame, 56, (U32(value6 > 0.0f) ? value6 : 0.0f));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6472572u, 0)) & 1u) {
        value3 = load<U32>(6472568u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 124554453060ull);
    word0 = 6472568u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 401476u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472572u, 0, 1u);
done6:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    store<F32>(frame, 56, (F32(powerof(1.0499999523162842, F64(arg2))) + -1.0f));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 2853
void localization2853(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    word0 = load<U32>(5983996u, 0);
    value4 = load<U8>(5984003u, 0);
    word1 = value4;
    value4 = S32(S8(value4)) < 0;
    value5 = value4 ? word0 : word1;
    word0 = value5;
    if (!word0) {
        if (load<U8>(6262920u, 0)) {
            arg2 = load<U32>(6262916u, 0);
            goto done5;
        }
        buffers386((frame + 32u), 163209128627ull);
        word0 = 6262916u;
        if (!load<U8>(frame, 36)) {
            store<U32>(frame, 4, 371379u);
            store<U32>(frame, 0, 38u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(frame, 32);
    done7:;
        arg2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262920u, 0, 1u);
    done5:;
        formatlabel((frame + 72u), arg2, 0ull, 1u);
        buffers521(load<U64>(frame, 72), 443314u);
        goto done3;
    }
    word1 = load<U32>(5983992u, 0);
    assigntextbytes(5983980u, (value4 ? word1 : 5983992u), value5);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 3u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    word1 = arg3;
    if (word0 < word1) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done10;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        word0 = arg3;
        if (word0 > 23u) goto done12;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done12;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done10;
done12:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        word0 = value5;
        if (word0 > 23u) goto done9;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done9;
        arg1 = arg3;
    } while (arg1);
done10:;
    if (load<U8>(6262928u, 0)) {
        arg2 = load<U32>(6262924u, 0);
        goto done14;
    }
    buffers386((frame + 32u), 128849416075ull);
    word0 = 6262924u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 397195u);
        store<U32>(frame, 16, 30u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done16;
    }
    word1 = load<U32>(frame, 32);
done16:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262928u, 0, 1u);
done14:;
    formatlabel((frame + 64u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 64), 443314u);
    goto done3;
done9:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 40, (value5 | 2147483648u));
        store<U32>(frame, 32, arg3);
        store<U32>(frame, 36, arg1);
        goto done18;
    }
    store<U8>(frame, 43, arg1);
    arg3 = frame + 32u;
done18:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U32>(frame, 44, 3u);
    arg1 = frame + 48u;
    if (S32(load<S8>(5984003u, 0)) >= 0) {
        store<U32>(arg1, 8, load<U32>(5984000u, 0));
        store<U64>(arg1, 0, load<U64>(5983992u, 0));
        goto done20;
    }
    word1 = load<U32>(5983992u, 0);
    initterminatedtext(arg1, word1, load<U32>(5983996u, 0));
done20:;
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 32u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    word0 = arg3;
    if (word0 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 48}.release();
    textview{frame, 32}.release();
done3:;
    clientmem::popframe(frame, 80);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2964
void localization2964(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(80);
    if (load<U32>(arg3, 0) <= 2u) {
        if (load<U8>(6262904u, 0)) {
            arg3 = load<U32>(6262900u, 0);
            goto done5;
        }
        buffers386((frame + 32u), 158914162576ull);
        word0 = 6262900u;
        if (!load<U8>(frame, 36)) {
            store<U32>(frame, 4, 372624u);
            store<U32>(frame, 0, 37u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(frame, 32);
    done7:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262904u, 0, 1u);
    done5:;
        formatlabel((frame + 72u), arg3, 0ull, 1u);
        buffers521(load<U64>(frame, 72), 443314u);
        goto done3;
    }
    word1 = load<U32>(arg3, 8);
    value7 = load<U64>(word1, 8);
    assigntextbytes(5983980u, U32(value7), (U32((value7 >> (32ull & 63)))));
    store<U32>(5983976u, 0, 3u);
    word1 = load<U32>(arg2, 0);
    browserhooks846((frame + 32u), word1, load<U32>(arg2, 4), 3u);
    value4 = load<U32>(frame, 40);
    value7 = load<U64>(value4, 16);
    arg2 = U32((value7 >> (32ull & 63)));
    word0 = arg2;
    if (!word0) goto done10;
    value5 = arg1 - 25347u;
    arg3 = U32(value7);
    do {
        arg1 = U32(load<U8>(arg3, 0)) - 9u;
        if (arg1 > 23u) goto done12;
        if (!((1u << (arg1 & 31)) & 8388635u)) goto done12;
        ++arg3;
        --arg2;
    } while (arg2);
    goto done10;
done12:;
    do {
        arg1 = arg2 - 1u;
        value6 = U32(load<U8>((arg3 + arg1), 0u)) - 9u;
        if (value6 > 23u) goto done9;
        if (!((1u << (value6 & 31)) & 8388635u)) goto done9;
        arg2 = arg1;
    } while (arg2);
done10:;
    freeblock(value4);
    if (load<U8>(6262912u, 0)) {
        arg3 = load<U32>(6262908u, 0);
        goto done14;
    }
    buffers386((frame + 32u), 128849416075ull);
    word0 = 6262908u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 397195u);
        store<U32>(frame, 16, 30u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done16;
    }
    word1 = load<U32>(frame, 32);
done16:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262912u, 0, 1u);
done14:;
    formatlabel((frame + 64u), arg3, 0ull, 1u);
    buffers521(load<U64>(frame, 64), 443314u);
    goto done3;
done9:;
    freeblock(value4);
    if (!(arg2 >= 4294967280u)) {
        arg1 = load<U32>(value5, 0);
        if (arg2 >= 11u) {
            value5 = (arg2 + 16u) & 4294967280u;
            value4 = newblock(value5);
            store<U32>(frame, 40, (value5 | 2147483648u));
            store<U32>(frame, 32, value4);
            store<U32>(frame, 36, arg2);
            goto done18;
        }
        store<U8>(frame, 43, arg2);
        value4 = frame + 32u;
    done18:;
        store<U8>((copymemory(value4, arg3, arg2) + arg2), 0u, 0u);
        store<U32>(frame, 44, 3u);
        arg2 = frame + 48u;
        if (S32(load<S8>(5983991u, 0)) >= 0) {
            store<U32>(arg2, 8, load<U32>(5983988u, 0));
            store<U64>(arg2, 0, load<U64>(5983980u, 0));
            goto done20;
        }
        word1 = load<U32>(5983980u, 0);
        initterminatedtext(arg2, word1, load<U32>(5983984u, 0));
    done20:;
        arg2 = newblock(28u);
        store<U32>(arg2, 12, 0u);
        store<U32>(arg2, 0, 4429636u);
        store<U64>(arg2, 4, 0ull);
        arg3 = allocblock(64u);
        store<U32>(arg2, 24, arg3);
        store<U32>(arg2, 20, 64u);
        store<U8>(arg3, 0, 16u);
        store<U32>(arg2, 16, 1u);
        value5 = arg2 + 12u;
        owners790((frame + 32u), value5);
        value6 = load<U32>(arg1, 1420);
        store<U32>(arg1, 1420, (value6 + 1u));
        arg3 = load<U32>(arg1, 1408);
        value4 = arg3 + 1u;
        if (value4 > (load<U32>((arg1 + 1412u), 0u))) {
            owners545((arg1 + 1408u), value4);
        }
        arg3 = (load<U32>((arg1 + 1416u), 0u)) + (arg3 << 4);
        store<U32>(arg3, 4, value5);
        store<U32>(arg3, 0, value6);
        store<U8>(arg3, 12, 1u);
        store<U32>(arg3, 8, arg2);
        store<U32>(arg1, 1408, value4);
        textview{frame, 48}.release();
        textview{frame, 32}.release();
    done3:;
        clientmem::popframe(frame, 80);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3009
void localization3009(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value7);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6472580u, 0)) & 1u) {
        value3 = load<U32>(6472576u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 133144368988ull);
    word0 = 6472576u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 382812u);
        store<U32>(frame, 32, 31u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472580u, 0, 1u);
done8:;
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 64, 1045220556u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6472588u, 0)) & 1u) {
        value3 = load<U32>(6472584u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 120259447723ull);
    word0 = 6472584u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 363435u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472588u, 0, 1u);
done12:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 72, 14u);
    store<U8>(frame, 64, arg2);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 3071
void localization3071(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value10 = 0, value11 = 0, word0, word1;
    U32 allocatedblock2;
    frame = clientmem::pushframe(32);
    if (load<U32>(arg3, 0) != 1u) {
        if (load<U8>(6262992u, 0)) {
            arg3 = load<U32>(6262988u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 158914162576ull);
        word0 = 6262988u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 372624u);
            store<U32>(frame, 0, 37u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262992u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), arg3, 0ull, 1u);
        buffers521(load<U64>(frame, 16), 443314u);
        goto done2;
    }
    arg2 = load<U32>((arg1 - 25347u), 0u);
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    arg1 = allocblock(64u);
    store<U32>(allocatedblock, 24, arg1);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(arg1, 0, 22u);
    store<U32>(allocatedblock, 16, 1u);
    value10 = load<U32>(arg2, 1420);
    store<U32>(arg2, 1420, (value10 + 1u));
    arg1 = load<U32>((arg2 + 1412u), 0u);
    word0 = arg1;
    value11 = load<U32>(arg2, 1408);
    value7 = value11 + 1u;
    if (word0 < value7) {
        arg3 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg3;
            arg3 = arg1 << 1;
        } while (arg1 < value7);
        value8 = load<U32>((arg2 + 1416u), 0u);
        allocatedblock2 = allocblock((arg1 << 4));
        if (load<U32>(arg2, 1408)) {
            do {
                arg3 = value5 << 4;
                value6 = allocatedblock2 + arg3;
                arg3 = arg3 + value8;
                store<U32>(value6, 0, load<U32>(arg3, 0));
                store<U32>(value6, 4, load<U32>(arg3, 4));
                store<U32>(value6, 8, load<U32>(arg3, 8));
                store<U64>(arg3, 4, 0ull);
                store<U8>(value6, 12, U32(load<U8>(arg3, 12)));
                indirect534(arg3);
                ++value5;
                word0 = value5;
            } while (word0 < load<U32>(arg2, 1408));
        }
        freeblock(value8);
        store<U32>(arg2, 1416, allocatedblock2);
        store<U32>(arg2, 1412, arg1);
    }
    arg1 = (load<U32>((arg2 + 1416u), 0u)) + (value11 << 4);
    store<U32>(arg1, 4, (allocatedblock + 12u));
    store<U32>(arg1, 0, value10);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, allocatedblock);
    store<U32>(arg2, 1408, value7);
done2:;
    clientmem::popframe(frame, 32);
}

// 原函式 3099
void localization3099(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    F64 value7 = 0;
    U64 value8 = 0;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(112);
    localization558(arg1, arg2);
    store<U8>(frame, 84, 0u);
    store<U64>(frame, 64, 0ull);
    store<U64>(frame, 69, 0ull);
    store<U16>(frame, 92, 2u);
    store<U32>(frame, 88, 1096810496u);
    indirect488((arg1 + 4u), (frame + 64u));
    value4 = load<U32>(frame, 72);
    value5 = load<U32>(frame, 64);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 104u) + (value3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(value3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 104, value8);
            word0 = frame + 96u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 104u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6472620u, 0)) & 1u) {
        value4 = load<U32>(6472616u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 94489668801ull);
    word0 = 6472616u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 388289u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472620u, 0, 1u);
done8:;
    value9 = load<F32>(arg2, 40);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value10 = load<F32>(arg2, 24);
    value3 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 18));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    value7 = (value5 & 16u) ? 1.149999976158142 : 1.0;
    value7 = (value5 & 32u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value5 & 64u) ? (value7 * 1.149999976158142) : value7;
    value7 = U32(S32(value5) < 0) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 1u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 2u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 4u) ? (value7 * 1.149999976158142) : value7;
    value7 = (value3 & 8u) ? (value7 * 1.149999976158142) : value7;
    value9 = (value9 / F32(value6)) * (F32((((value3 & 16u) ? (value7 * 1.3224999904632568) : value7) + F64(value10))));
    store<F32>(frame, 64, (U32(value9 > 1.0f) ? value9 : 1.0f));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6472628u, 0)) & 1u) {
        value3 = load<U32>(6472624u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 98784669495ull);
    word0 = 6472624u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 20, 421687u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 64);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6472628u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 52, 2u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    value7 = load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(frame, 80, (F32((value7 * 30.0))));
    store<F32>(frame, 64, (F32((value7 * 20.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 3255
void localization3255(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    arg2 = clientmem::pushframe(32);
    if (load<U32>(arg3, 0) != 2u) {
        if (load<U8>(6262984u, 0)) {
            arg3 = load<U32>(6262980u, 0);
            goto done5;
        }
        buffers386((arg2 + 8u), 158914162576ull);
        word0 = 6262980u;
        if (!load<U8>(arg2, 12)) {
            store<U32>(arg2, 4, 372624u);
            store<U32>(arg2, 0, 37u);
            recordwriters381(376503u, arg2);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(arg2, 8);
    done7:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262984u, 0, 1u);
    done5:;
        formatlabel((arg2 + 24u), arg3, 0ull, 1u);
        buffers521(load<U64>(arg2, 24), 443314u);
        goto done3;
    }
    value3 = load<U32>(arg3, 8);
    arg3 = load<U32>(value3, 12);
    if (!(arg3 >= 4294967280u)) {
        value4 = load<U32>((arg1 - 25347u), 0u);
        value3 = load<U32>(value3, 8);
        if (arg3 >= 11u) {
            value5 = (arg3 + 16u) & 4294967280u;
            arg1 = newblock(value5);
            store<U32>(arg2, 16, (value5 | 2147483648u));
            store<U32>(arg2, 8, arg1);
            store<U32>(arg2, 12, arg3);
            goto done10;
        }
        store<U8>(arg2, 19, arg3);
        arg1 = arg2 + 8u;
        if (arg3) {
        done10:;
            word0 = copymemory(arg1, value3, arg3);
        }
        store<U8>((arg1 + arg3), 0u, 0u);
        owners1591(value4, (arg2 + 8u));
        textview{arg2, 8}.release();
    done3:;
        clientmem::popframe(arg2, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3368
void localization3368(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 1u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    if (word0 < arg3) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        if (arg3 > 23u) goto done7;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done5;
done7:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        arg1 = arg3;
    } while (arg1);
done5:;
    if (load<U8>(6262896u, 0)) {
        arg2 = load<U32>(6262892u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 128849416075ull);
    word0 = 6262892u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 397195u);
        store<U32>(frame, 0, 30u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262896u, 0, 1u);
done9:;
    formatlabel((frame + 40u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 40), 443314u);
    goto done3;
done4:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 16, (value5 | 2147483648u));
        store<U32>(frame, 8, arg3);
        store<U32>(frame, 12, arg1);
        goto done13;
    }
    store<U8>(frame, 19, arg1);
    arg3 = frame + 8u;
done13:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, 1u);
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 8u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    if (arg3 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 24}.release();
    textview{frame, 8}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3466
void localization3466(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 allocatedblock2;
    U32 word1, word2;
    arg2 = clientmem::pushframe(32);
    if (load<U32>(arg3, 0) != 2u) {
        if (load<U8>(6262960u, 0)) {
            arg3 = load<U32>(6262956u, 0);
            goto done5;
        }
        buffers386((arg2 + 8u), 158914162576ull);
        word0 = 6262956u;
        if (!load<U8>(arg2, 12)) {
            store<U32>(arg2, 4, 372624u);
            store<U32>(arg2, 0, 37u);
            recordwriters381(376503u, arg2);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(arg2, 8);
    done7:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262960u, 0, 1u);
    done5:;
        formatlabel((arg2 + 24u), arg3, 0ull, 1u);
        buffers521(load<U64>(arg2, 24), 443314u);
        goto done3;
    }
    value3 = load<U32>(arg3, 8);
    arg3 = load<U32>(value3, 12);
    if (!(arg3 >= 4294967280u)) {
        value4 = load<U32>((arg1 - 25347u), 0u);
        value3 = load<U32>(value3, 8);
        if (arg3 >= 11u) {
            value5 = (arg3 + 16u) & 4294967280u;
            arg1 = newblock(value5);
            store<U32>(arg2, 16, (value5 | 2147483648u));
            store<U32>(arg2, 8, arg1);
            store<U32>(arg2, 12, arg3);
            goto done10;
        }
        store<U8>(arg2, 19, arg3);
        arg1 = arg2 + 8u;
        if (arg3) {
        done10:;
            word0 = copymemory(arg1, value3, arg3);
        }
        store<U8>((arg1 + arg3), 0u, 0u);
        allocatedblock = newblock(28u);
        store<U32>(allocatedblock, 12, 0u);
        store<U32>(allocatedblock, 0, 4429636u);
        store<U64>(allocatedblock, 4, 0ull);
        arg1 = allocblock(64u);
        store<U32>(allocatedblock, 24, arg1);
        store<U32>(allocatedblock, 20, 64u);
        store<U8>(arg1, 0, 81u);
        store<U32>(allocatedblock, 16, 1u);
        value10 = allocatedblock + 12u;
        word1 = load<U32>(arg2, 8);
        arg1 = load<U8>(arg2, 19);
        arg3 = S32(S8(arg1)) < 0;
        word2 = load<U32>(arg2, 12);
        owners544(value10, (arg3 ? word1 : (arg2 + 8u)), (arg3 ? word2 : arg1));
        value11 = load<U32>(value4, 1420);
        store<U32>(value4, 1420, (value11 + 1u));
        arg1 = load<U32>((value4 + 1412u), 0u);
        word0 = arg1;
        value12 = load<U32>(value4, 1408);
        value7 = value12 + 1u;
        if (word0 < value7) {
            arg3 = arg1 ? (arg1 << 1) : 4u;
            do {
                arg1 = arg3;
                arg3 = arg1 << 1;
            } while (arg1 < value7);
            value8 = load<U32>((value4 + 1416u), 0u);
            allocatedblock2 = allocblock((arg1 << 4));
            value13 = load<U32>(value4, 1408);
            if (value13) {
                value5 = 0u;
                do {
                    arg3 = value5 << 4;
                    value6 = allocatedblock2 + arg3;
                    arg3 = arg3 + value8;
                    store<U32>(value6, 0, load<U32>(arg3, 0));
                    store<U32>(value6, 4, load<U32>(arg3, 4));
                    store<U32>(value6, 8, load<U32>(arg3, 8));
                    store<U64>(arg3, 4, 0ull);
                    store<U8>(value6, 12, U32(load<U8>(arg3, 12)));
                    ++value5;
                    word0 = value5;
                } while (word0 != value13);
            }
            freeblock(value8);
            store<U32>(value4, 1416, allocatedblock2);
            store<U32>(value4, 1412, arg1);
        }
        arg1 = (load<U32>((value4 + 1416u), 0u)) + (value12 << 4);
        store<U32>(arg1, 4, value10);
        store<U32>(arg1, 0, value11);
        store<U8>(arg1, 12, 1u);
        store<U32>(arg1, 8, allocatedblock);
        store<U32>(value4, 1408, value7);
        textview{arg2, 8}.release();
    done3:;
        clientmem::popframe(arg2, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3501
void localization3501(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    arg2 = clientmem::pushframe(16);
    if (load<U8>(6303296u, 0)) {
        arg3 = load<U32>(6303292u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 64424891872ull);
    word0 = 6303292u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 382432u);
        store<U32>(arg2, 0, 15u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6303296u, 0, 1u);
done2:;
    formatlabel(arg1, arg3, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 3502
void localization3502(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1;
    arg2 = clientmem::pushframe(32);
    value3 = U32(load<U16>(arg3, 0));
    if (load<U8>(6303288u, 0)) {
        arg3 = load<U32>(6303284u, 0);
        goto done2;
    }
    buffers386((arg2 + 16u), 47245035920ull);
    word0 = 6303284u;
    if (!load<U8>(arg2, 20)) {
        store<U32>(arg2, 4, 395664u);
        store<U32>(arg2, 0, 11u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 16);
done4:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6303288u, 0, 1u);
done2:;
    store<U8>(arg2, 24, 12u);
    store<U16>(arg2, 16, value3);
    formatlabel(arg1, arg3, ((U64((arg2 + 16u))) | 4294967296ull), 1u);
    clientmem::popframe(arg2, 32);
}

// 原函式 3531
void localization3531(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 allocatedblock2;
    U32 word1, word2;
    arg2 = clientmem::pushframe(32);
    if (load<U32>(arg3, 0) != 2u) {
        if (load<U8>(6262952u, 0)) {
            arg3 = load<U32>(6262948u, 0);
            goto done5;
        }
        buffers386((arg2 + 8u), 158914162576ull);
        word0 = 6262948u;
        if (!load<U8>(arg2, 12)) {
            store<U32>(arg2, 4, 372624u);
            store<U32>(arg2, 0, 37u);
            recordwriters381(376503u, arg2);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(arg2, 8);
    done7:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262952u, 0, 1u);
    done5:;
        formatlabel((arg2 + 24u), arg3, 0ull, 1u);
        buffers521(load<U64>(arg2, 24), 443314u);
        goto done3;
    }
    value3 = load<U32>(arg3, 8);
    arg3 = load<U32>(value3, 12);
    if (!(arg3 >= 4294967280u)) {
        value4 = load<U32>((arg1 - 25347u), 0u);
        value3 = load<U32>(value3, 8);
        if (arg3 >= 11u) {
            value5 = (arg3 + 16u) & 4294967280u;
            arg1 = newblock(value5);
            store<U32>(arg2, 16, (value5 | 2147483648u));
            store<U32>(arg2, 8, arg1);
            store<U32>(arg2, 12, arg3);
            goto done10;
        }
        store<U8>(arg2, 19, arg3);
        arg1 = arg2 + 8u;
        if (arg3) {
        done10:;
            word0 = copymemory(arg1, value3, arg3);
        }
        store<U8>((arg1 + arg3), 0u, 0u);
        allocatedblock = newblock(28u);
        store<U32>(allocatedblock, 12, 0u);
        store<U32>(allocatedblock, 0, 4429636u);
        store<U64>(allocatedblock, 4, 0ull);
        arg1 = allocblock(64u);
        store<U32>(allocatedblock, 24, arg1);
        store<U32>(allocatedblock, 20, 64u);
        store<U8>(arg1, 0, 42u);
        store<U32>(allocatedblock, 16, 1u);
        value10 = allocatedblock + 12u;
        word1 = load<U32>(arg2, 8);
        arg1 = load<U8>(arg2, 19);
        arg3 = S32(S8(arg1)) < 0;
        word2 = load<U32>(arg2, 12);
        owners544(value10, (arg3 ? word1 : (arg2 + 8u)), (arg3 ? word2 : arg1));
        value11 = load<U32>(value4, 1420);
        store<U32>(value4, 1420, (value11 + 1u));
        arg1 = load<U32>((value4 + 1412u), 0u);
        word0 = arg1;
        value12 = load<U32>(value4, 1408);
        value7 = value12 + 1u;
        if (word0 < value7) {
            arg3 = arg1 ? (arg1 << 1) : 4u;
            do {
                arg1 = arg3;
                arg3 = arg1 << 1;
            } while (arg1 < value7);
            value8 = load<U32>((value4 + 1416u), 0u);
            allocatedblock2 = allocblock((arg1 << 4));
            value13 = load<U32>(value4, 1408);
            if (value13) {
                value5 = 0u;
                do {
                    arg3 = value5 << 4;
                    value6 = allocatedblock2 + arg3;
                    arg3 = arg3 + value8;
                    store<U32>(value6, 0, load<U32>(arg3, 0));
                    store<U32>(value6, 4, load<U32>(arg3, 4));
                    store<U32>(value6, 8, load<U32>(arg3, 8));
                    store<U64>(arg3, 4, 0ull);
                    store<U8>(value6, 12, U32(load<U8>(arg3, 12)));
                    ++value5;
                    word0 = value5;
                } while (word0 != value13);
            }
            freeblock(value8);
            store<U32>(value4, 1416, allocatedblock2);
            store<U32>(value4, 1412, arg1);
        }
        arg1 = (load<U32>((value4 + 1416u), 0u)) + (value12 << 4);
        store<U32>(arg1, 4, value10);
        store<U32>(arg1, 0, value11);
        store<U8>(arg1, 12, 1u);
        store<U32>(arg1, 8, allocatedblock);
        store<U32>(value4, 1408, value7);
        textview{arg2, 8}.release();
    done3:;
        clientmem::popframe(arg2, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3542
U32 localization3542(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 copydest;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    U32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    U32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    U32 value43 = 0, value44 = 0, value45 = 0, value47 = 0, value48 = 0;
    U32 copydest2;
    U32 copydest3;
    U32 copydest4;
    U32 value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0, value54 = 0;
    U32 value55 = 0, value56 = 0, value57 = 0, value58 = 0, value59 = 0, value60 = 0;
    U32 value61 = 0, value62 = 0, value63 = 0, value64 = 0, value65 = 0, value66 = 0;
    U32 value67 = 0, value68 = 0, value69 = 0, value70 = 0, value71 = 0, value72 = 0;
    U32 value73 = 0, value74 = 0, value75 = 0, value76 = 0, value77 = 0, value78 = 0;
    U32 value79 = 0, value80 = 0, value81 = 0, value82 = 0, value83 = 0, value84 = 0;
    U32 value85 = 0, value86 = 0, value87 = 0, value88 = 0, word0, word1;
    U32 word2;
    U64 value89 = 0, value90 = 0;
    F32 value91 = 0, value92 = 0, value93 = 0, value94 = 0, value95 = 0, value96 = 0;
    F32 value97 = 0, value98 = 0, value99 = 0, value100 = 0, value101 = 0, value102 = 0;
    F32 real0, real1, real2;
    frame = clientmem::pushframe(20816);
    if (!(!load<U8>(6484836u, 0))) goto branch2;
    store<U8>((frame + 13488u), 0u, 0u);
    store<U16>((frame + 13508u), 0u, 0u);
    store<U8>(frame, 13503, 0u);
    store<U8>(frame, 13480, 0u);
    store<U8>(frame, 13476, 0u);
    store<U8>(frame, 13472, 0u);
    store<U64>(frame, 13512, 4710765211269055119ull);
    store<U32>(frame, 13504, 16777215u);
    store<U8>(frame, 13492, 0u);
    if (load<U8>(6484844u, 0)) {
        value2 = load<U32>(6484840u, 0);
        goto done3;
    }
    buffers386((frame + 10080u), 85899732218ull);
    word0 = 6484840u;
    if (!load<U8>(frame, 10084)) {
        store<U32>(frame, 116, 386298u);
        store<U32>(frame, 112, 20u);
        recordwriters381(376503u, (frame + 112u));
        word1 = 0u;
        goto done5;
    }
    word1 = load<U32>(frame, 10080);
done5:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484844u, 0, 1u);
done3:;
    value3 = frame + 13492u;
    formatlabel((frame + 6752u), value2, 0ull, 1u);
    value89 = load<U64>(frame, 6752);
    value2 = U32(value89);
    word0 = load<U32>((frame + 13496u), 0u);
    value4 = load<U8>(frame, 13503);
    value6 = S32(S8(value4)) < 0;
    value4 = value6 ? word0 : value4;
    word0 = value4;
    value5 = U32((value89 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value4) goto done7;
        word0 = load<U32>(frame, 13492);
        if (!(comparebytes((value6 ? word0 : value3), value2, value4))) goto done7;
    }
    if (load<U8>(frame, 13476)) {
        store<U8>(frame, 13476, 0u);
    }
    if (load<U8>(frame, 13488)) {
        store<U8>(frame, 13488, 0u);
    }
    assigntextbytes(value3, value2, value5);
done7:;
    value92 = paths389((frame + 13472u));
    value91 = load<F32>(frame, 13512);
    value93 = load<F32>(frame, 13516);
    if (load<U8>(6484852u, 0)) {
        value2 = load<U32>(6484848u, 0);
        goto done11;
    }
    buffers386((frame + 10080u), 120259481514ull);
    word0 = 6484848u;
    if (!load<U8>(frame, 10084)) {
        store<U32>(frame, 100, 397226u);
        store<U32>(frame, 96, 28u);
        recordwriters381(376503u, (frame + 96u));
        word1 = 0u;
        goto done13;
    }
    word1 = load<U32>(frame, 10080);
done13:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484852u, 0, 1u);
done11:;
    formatlabel((frame + 3424u), value2, 0ull, 1u);
    value89 = load<U64>(frame, 3424);
    value2 = U32(value89);
    value4 = textview{frame, 13492}.size(value6);
    word0 = value4;
    value5 = U32((value89 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value4) goto done15;
        word0 = load<U32>(frame, 13492);
        if (!(comparebytes((value6 ? word0 : value3), value2, value4))) goto done15;
    }
    if (load<U8>(frame, 13476)) {
        store<U8>(frame, 13476, 0u);
    }
    if (load<U8>(frame, 13488)) {
        store<U8>(frame, 13488, 0u);
    }
    assigntextbytes(value3, value2, value5);
done15:;
    value94 = paths389((frame + 13472u));
    value95 = load<F32>(frame, 13512);
    value96 = load<F32>(frame, 13516);
    if (load<U8>(6484860u, 0)) {
        value2 = load<U32>(6484856u, 0);
        goto done19;
    }
    buffers386((frame + 10080u), 94489659367ull);
    word0 = 6484856u;
    if (!load<U8>(frame, 10084)) {
        store<U32>(frame, 84, 378855u);
        store<U32>(frame, 80, 22u);
        recordwriters381(376503u, (frame + 80u));
        word1 = 0u;
        goto done21;
    }
    word1 = load<U32>(frame, 10080);
done21:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484860u, 0, 1u);
done19:;
    formatlabel((frame + 2608u), value2, 0ull, 1u);
    value89 = load<U64>(frame, 2608);
    value2 = U32(value89);
    value4 = textview{frame, 13492}.size(value6);
    word0 = value4;
    value5 = U32((value89 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value4) goto done23;
        word0 = load<U32>(frame, 13492);
        if (!(comparebytes((value6 ? word0 : value3), value2, value4))) goto done23;
    }
    if (load<U8>(frame, 13476)) {
        store<U8>(frame, 13476, 0u);
    }
    if (load<U8>(frame, 13488)) {
        store<U8>(frame, 13488, 0u);
    }
    assigntextbytes(value3, value2, value5);
done23:;
    value97 = paths389((frame + 13472u));
    value98 = load<F32>(frame, 13512);
    value99 = load<F32>(frame, 13516);
    if (load<U8>(6484868u, 0)) {
        value2 = load<U32>(6484864u, 0);
        goto done27;
    }
    buffers386((frame + 10080u), 120259485071ull);
    word0 = 6484864u;
    if (!load<U8>(frame, 10084)) {
        store<U32>(frame, 68, 400783u);
        store<U32>(frame, 64, 28u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done29;
    }
    word1 = load<U32>(frame, 10080);
done29:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484868u, 0, 1u);
done27:;
    formatlabel((frame + 10080u), value2, 0ull, 1u);
    value89 = load<U64>(frame, 10080);
    value2 = U32(value89);
    value4 = textview{frame, 13492}.size(value6);
    word0 = value4;
    value5 = U32((value89 >> (32ull & 63)));
    if (word0 == value5) {
        if (!value4) goto done31;
        word0 = load<U32>(frame, 13492);
        if (!(comparebytes((value6 ? word0 : value3), value2, value4))) goto done31;
    }
    if (load<U8>(frame, 13476)) {
        store<U8>(frame, 13476, 0u);
    }
    if (load<U8>(frame, 13488)) {
        store<U8>(frame, 13488, 0u);
    }
    assigntextbytes(value3, value2, value5);
done31:;
    value100 = paths389((frame + 13472u));
    value101 = load<F32>(frame, 13512);
    value102 = load<F32>(frame, 13516);
    textview{frame, 13492}.release();
    store<U8>(6484836u, 0, 1u);
    real0 = value92;
    value92 = value93 * value91;
    value92 = value92 + value92;
    real1 = value92;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value92);
        goto done36;
    }
    word1 = 2147483648u;
done36:;
    value92 = real0 + (F32(S32((word1 << 1))));
    value92 = U32(value92 > 0.0f) ? value92 : 0.0f;
    real0 = value94;
    value91 = value96 * value95;
    value91 = value91 + value91;
    real1 = value91;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value91);
        goto done38;
    }
    word1 = 2147483648u;
done38:;
    value91 = real0 + (F32(S32((word1 << 1))));
    value92 = U32(value91 > value92) ? value91 : value92;
    real0 = value97;
    value91 = value99 * value98;
    value91 = value91 + value91;
    real1 = value91;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value91);
        goto done40;
    }
    word1 = 2147483648u;
done40:;
    value91 = real0 + (F32(S32((word1 << 1))));
    value92 = U32(value91 > value92) ? value91 : value92;
    word0 = 6484832u;
    real1 = value100;
    value91 = value102 * value101;
    value91 = value91 + value91;
    real2 = value91;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value91);
        goto done42;
    }
    word2 = 2147483648u;
done42:;
    value91 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, (U32(value91 > value92) ? value91 : value92));
branch2:;
    store<U8>((frame + 13440u), 0u, 0u);
    store<U16>((frame + 13460u), 0u, 0u);
    store<U8>(frame, 13455, 0u);
    store<U8>(frame, 13432, 0u);
    store<U8>(frame, 13428, 0u);
    store<U8>(frame, 13424, 0u);
    store<U64>(frame, 13464, 4710765211269055119ull);
    store<U32>(frame, 13456, 16777215u);
    store<U8>(frame, 13444, 0u);
    value2 = frame + 13424u;
    buffers842(value2, (load<U32>(input, 4) + 680u));
    value91 = paths389(value2);
    value92 = load<F32>(6484832u, 0);
    value93 = load<F32>(frame, 13464);
    value94 = load<F32>(frame, 13468);
    value6 = load<U32>(input, 4);
    value3 = load<U32>(value6, 684);
    value7 = load<U32>(value6, 680);
    value2 = U32(load<U8>(value6, 691));
    store<U8>((frame + 3336u), 0u, 0u);
    store<U8>(frame, 3328, 0u);
    store<U8>(frame, 3324, 0u);
    store<U8>(frame, 3320, 0u);
    value5 = U32(S32(S8(value2)) < 0);
    value93 = value94 * value93;
    value93 = value93 + value93;
    if (__builtin_fabsf(value93) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value93);
        goto done44;
    }
    word0 = 2147483648u;
done44:;
    value45 = word0;
    value4 = value5 ? value3 : value2;
    word0 = value4;
    if (word0 >= 4294967280u) goto done46;
    value3 = frame + 3340u;
    if (value4 >= 11u) {
        value9 = (value4 + 16u) & 4294967280u;
        value2 = newblock(value9);
        store<U32>((frame + 3348u), 0u, (value9 | 2147483648u));
        store<U32>((frame + 3344u), 0u, value4);
        store<U32>(frame, 3340, value2);
        goto done48;
    }
    store<U8>(frame, 3351, value4);
    value2 = value3;
    if (value4) {
    done48:;
        word0 = copymemory(value2, (value5 ? value7 : (value6 + 680u)), value4);
    }
    store<U8>((value2 + value4), 0u, 0u);
    value2 = frame + 3360u;
    store<U64>(value2, 0, 4710765211269055119ull);
    store<U16>((frame + 3356u), 0u, 0u);
    store<U64>((frame + 3412u), 0u, (load<U64>((frame + 3328u), 0u)));
    store<U8>((frame + 3420u), 0u, U32(load<U8>((frame + 3336u), 0u)));
    store<U32>(frame, 3352, 16777215u);
    store<U64>(frame, 3404, load<U64>(frame, 3320));
    store<U32>(frame, 3368, (load<U32>((frame + 3344u), 0u)));
    store<U32>(frame, 3371, (load<U32>((frame + 3347u), 0u)));
    value21 = U32(load<U8>(frame, 3351));
    value22 = load<U32>(frame, 3340);
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U64>((frame + 3384u), 0u, load<U64>(value2, 0));
    store<U64>(frame, 3376, load<U64>(frame, 3352));
    value2 = load<U32>(frame, 3371);
    value3 = load<U32>(frame, 3368);
    store<U32>(frame, 3368, 0u);
    store<U32>(frame, 3371, 0u);
    store<U32>(frame, 3392, value3);
    store<U32>(frame, 3395, value2);
    if (load<U8>(6484884u, 0)) {
        value2 = load<U32>(6484880u, 0);
        goto done50;
    }
    buffers386((frame + 13472u), 85899732218ull);
    word0 = 6484880u;
    if (!load<U8>(frame, 13476)) {
        store<U32>(frame, 52, 386298u);
        store<U32>(frame, 48, 20u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done52;
    }
    word1 = load<U32>(frame, 13472);
done52:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484884u, 0, 1u);
done50:;
    formatlabel((frame + 2536u), value2, 0ull, 1u);
    store<U8>((frame + 2560u), 0u, 0u);
    store<U8>(frame, 2552, 0u);
    store<U8>(frame, 2548, 0u);
    store<U8>(frame, 2544, 0u);
    value4 = load<U32>(frame, 2540);
    word0 = value4;
    if (word0 >= 4294967280u) goto done46;
    value3 = frame + 2564u;
    value6 = load<U32>(frame, 2536);
    if (value4 >= 11u) {
        value5 = (value4 + 16u) & 4294967280u;
        value2 = newblock(value5);
        store<U32>((frame + 2572u), 0u, (value5 | 2147483648u));
        store<U32>((frame + 2568u), 0u, value4);
        store<U32>(frame, 2564, value2);
        goto done55;
    }
    store<U8>(frame, 2575, value4);
    value2 = value3;
    if (value4) {
    done55:;
        word0 = copymemory(value2, value6, value4);
    }
    store<U8>((value2 + value4), 0u, 0u);
    store<U16>((frame + 2580u), 0u, 0u);
    store<U64>(frame, 2584, 4710765211269055119ull);
    store<U32>(frame, 2576, 16777215u);
    store<U32>(frame, 2592, (load<U32>((frame + 2568u), 0u)));
    store<U32>(frame, 2595, (load<U32>((frame + 2571u), 0u)));
    value7 = load<U32>(frame, 2564);
    value9 = U32(load<U8>(frame, 2575));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U32>(frame, 2603, load<U32>(frame, 2595));
    store<U32>(frame, 2600, load<U32>(frame, 2592));
    store<U32>(frame, 2592, 0u);
    store<U32>(frame, 2595, 0u);
    value4 = frame + 2576u;
    value2 = load<U32>(input, 4);
    word0 = value2;
    if (S32(load<S8>(word0, 691)) >= 0) {
        store<U32>((frame + 2528u), 0u, load<U32>(value2, 688));
        store<U64>(frame, 2520, load<U64>(value2, 680));
        goto done57;
    }
    word1 = load<U32>(value2, 680);
    initterminatedtext((frame + 2520u), word1, load<U32>(value2, 684));
done57:;
    store<U32>(frame, 6752, 443412u);
    value3 = frame + 6752u;
    owners424((value3 | 4u));
    store<U32>((frame + 7191u), 0u, 0u);
    store<U32>((frame + 7328u), 0u, 0u);
    store<U32>((frame + 7272u), 0u, 0u);
    store<U32>((frame + 7216u), 0u, 0u);
    value2 = frame + 7392u;
    value6 = frame + 2528u;
    store<U32>(value2, 0, load<U32>(value6, 0));
    store<U32>(frame, 7188, 0u);
    store<U32>(frame, 7376, 0u);
    store<U64>(frame, 7320, 0ull);
    store<U64>(frame, 7264, 0ull);
    store<U64>(frame, 7208, 0ull);
    store<U8>(frame, 7197, 0u);
    store<U16>(frame, 7195, 257u);
    store<U16>(frame, 7380, 0u);
    store<U32>(frame, 6752, 4428252u);
    store<U64>(frame, 7384, load<U64>(frame, 2520));
    store<U32>(frame, 7200, 4294967295u);
    store<U32>(value6, 0, 0u);
    store<U64>(frame, 2520, 0ull);
    value6 = frame + 13472u;
    value3 = recordwriters367(value6, value3);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 7380)));
    store<U32>(value3, 640, load<U32>(value2, 0));
    store<U64>(value3, 632, load<U64>(frame, 7384));
    store<U32>(value2, 0, 0u);
    store<U64>(frame, 7384, 0ull);
    value2 = recordwriters367((frame + 10080u), value3);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(value3, 628)));
    store<U32>(value2, 640, load<U32>(value3, 640));
    store<U64>(value2, 632, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    word0 = owners370(value3);
    store<U32>(frame, 1008, load<U32>(frame, 2600));
    store<U32>(frame, 1011, load<U32>(frame, 2603));
    store<U32>(frame, 2600, 0u);
    store<U32>(frame, 2603, 0u);
    value3 = load<U32>(frame, 1011);
    value5 = load<U32>(frame, 1008);
    store<U32>(frame, 1011, 0u);
    store<U32>(frame, 1008, 0u);
    store<U32>(frame, 1808, value5);
    store<U32>(frame, 1811, value3);
    value3 = recordwriters367(value6, value2);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value2, 628)));
    store<U32>(value3, 640, load<U32>(value2, 640));
    store<U64>(value3, 632, load<U64>(value2, 632));
    store<U32>(value2, 640, 0u);
    store<U64>(value2, 632, 0ull);
    store<U32>(frame, 3427, load<U32>(frame, 1811));
    store<U32>(frame, 3424, load<U32>(frame, 1808));
    store<U32>(frame, 1808, 0u);
    store<U32>(frame, 1811, 0u);
    value60 = recordwriters367((frame + 2616u), value3);
    store<U32>(value60, 0, 4428252u);
    store<U16>((frame + 3244u), 0u, U32(load<U16>(value3, 628)));
    store<U32>((frame + 3256u), 0u, load<U32>(value3, 640));
    value6 = frame + 3248u;
    store<U64>(value6, 0, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    value5 = frame + 3292u;
    store<U32>(value5, 0, value7);
    store<U8>((frame + 3288u), 0u, U32(load<U8>((frame + 2560u), 0u)));
    store<U64>((frame + 3280u), 0u, (load<U64>((frame + 2552u), 0u)));
    value11 = frame + 3272u;
    store<U64>(value11, 0, load<U64>(frame, 2544));
    store<U32>((frame + 3296u), 0u, load<U32>(frame, 3424));
    store<U32>((frame + 3299u), 0u, load<U32>(frame, 3427));
    store<U8>(frame, 3303, value9);
    value15 = frame + 3304u;
    store<U64>(value15, 0, load<U64>(value4, 0));
    store<U64>((frame + 3312u), 0u, load<U64>(value4, 8));
    word0 = owners370(value3);
    textview{value2, 632}.release();
    word0 = owners370(value2);
    textview{frame, 7384}.release();
    word0 = owners370((frame + 6752u));
    if (load<U8>(6484892u, 0)) {
        value2 = load<U32>(6484888u, 0);
        goto done61;
    }
    buffers386((frame + 13472u), 120259481514ull);
    word0 = 6484888u;
    if (!load<U8>(frame, 13476)) {
        store<U32>(frame, 36, 397226u);
        store<U32>(frame, 32, 28u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done63;
    }
    word1 = load<U32>(frame, 13472);
done63:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484892u, 0, 1u);
done61:;
    formatlabel((frame + 1736u), value2, 0ull, 1u);
    store<U8>((frame + 1760u), 0u, 0u);
    store<U8>(frame, 1752, 0u);
    store<U8>(frame, 1748, 0u);
    store<U8>(frame, 1744, 0u);
    value4 = load<U32>(frame, 1740);
    word0 = value4;
    if (word0 >= 4294967280u) goto done46;
    value3 = frame + 1764u;
    value7 = load<U32>(frame, 1736);
    if (value4 >= 11u) {
        value9 = (value4 + 16u) & 4294967280u;
        value2 = newblock(value9);
        store<U32>((frame + 1772u), 0u, (value9 | 2147483648u));
        store<U32>((frame + 1768u), 0u, value4);
        store<U32>(frame, 1764, value2);
        goto done66;
    }
    store<U8>(frame, 1775, value4);
    value2 = value3;
    if (value4) {
    done66:;
        word0 = copymemory(value2, value7, value4);
    }
    store<U8>((value2 + value4), 0u, 0u);
    store<U16>((frame + 1780u), 0u, 0u);
    store<U64>(frame, 1784, 4710765211269055119ull);
    store<U32>(frame, 1776, 16777215u);
    store<U32>(frame, 1792, (load<U32>((frame + 1768u), 0u)));
    store<U32>(frame, 1795, (load<U32>((frame + 1771u), 0u)));
    value10 = load<U32>(frame, 1764);
    value8 = U32(load<U8>(frame, 1775));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U32>(frame, 1803, load<U32>(frame, 1795));
    store<U32>(frame, 1800, load<U32>(frame, 1792));
    store<U32>(frame, 1792, 0u);
    store<U32>(frame, 1795, 0u);
    value4 = frame + 1776u;
    value2 = load<U32>(input, 4);
    word0 = value2;
    if (S32(load<S8>(word0, 43)) >= 0) {
        store<U32>((frame + 1728u), 0u, load<U32>(value2, 40));
        store<U64>(frame, 1720, load<U64>(value2, 32));
        goto done68;
    }
    word1 = load<U32>(value2, 32);
    initterminatedtext((frame + 1720u), word1, load<U32>(value2, 36));
done68:;
    store<U32>(frame, 6752, 443412u);
    value3 = frame + 6752u;
    owners424((value3 | 4u));
    store<U32>((frame + 7191u), 0u, 0u);
    store<U32>((frame + 7328u), 0u, 0u);
    store<U32>((frame + 7272u), 0u, 0u);
    store<U32>((frame + 7216u), 0u, 0u);
    value2 = frame + 7392u;
    value7 = frame + 1728u;
    store<U32>(value2, 0, load<U32>(value7, 0));
    store<U32>(frame, 7188, 0u);
    store<U32>(frame, 7376, 0u);
    store<U64>(frame, 7320, 0ull);
    store<U64>(frame, 7264, 0ull);
    store<U64>(frame, 7208, 0ull);
    store<U8>(frame, 7197, 0u);
    store<U16>(frame, 7195, 257u);
    store<U16>(frame, 7380, 0u);
    store<U32>(frame, 6752, 4428252u);
    store<U64>(frame, 7384, load<U64>(frame, 1720));
    store<U32>(frame, 7200, 4294967295u);
    store<U32>(value7, 0, 0u);
    store<U64>(frame, 1720, 0ull);
    value7 = frame + 13472u;
    value3 = recordwriters367(value7, value3);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 7380)));
    store<U32>(value3, 640, load<U32>(value2, 0));
    store<U64>(value3, 632, load<U64>(frame, 7384));
    store<U32>(value2, 0, 0u);
    store<U64>(frame, 7384, 0ull);
    value2 = recordwriters367((frame + 10080u), value3);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(value3, 628)));
    store<U32>(value2, 640, load<U32>(value3, 640));
    store<U64>(value2, 632, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    word0 = owners370(value3);
    store<U32>(frame, 208, load<U32>(frame, 1800));
    store<U32>(frame, 211, load<U32>(frame, 1803));
    store<U32>(frame, 1800, 0u);
    store<U32>(frame, 1803, 0u);
    value3 = load<U32>(frame, 211);
    value9 = load<U32>(frame, 208);
    store<U32>(frame, 211, 0u);
    store<U32>(frame, 208, 0u);
    store<U32>(frame, 1008, value9);
    store<U32>(frame, 1011, value3);
    value3 = recordwriters367(value7, value2);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value2, 628)));
    store<U32>(value3, 640, load<U32>(value2, 640));
    store<U64>(value3, 632, load<U64>(value2, 632));
    store<U32>(value2, 640, 0u);
    store<U64>(value2, 632, 0ull);
    store<U32>(frame, 3427, load<U32>(frame, 1011));
    store<U32>(frame, 3424, load<U32>(frame, 1008));
    store<U32>(frame, 1008, 0u);
    store<U32>(frame, 1011, 0u);
    value61 = recordwriters367((frame + 1816u), value3);
    store<U32>(value61, 0, 4428252u);
    store<U16>((frame + 2444u), 0u, U32(load<U16>(value3, 628)));
    store<U32>((frame + 2456u), 0u, load<U32>(value3, 640));
    value7 = frame + 2448u;
    store<U64>(value7, 0, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    value9 = frame + 2492u;
    store<U32>(value9, 0, value10);
    store<U8>((frame + 2488u), 0u, U32(load<U8>((frame + 1760u), 0u)));
    store<U64>((frame + 2480u), 0u, (load<U64>((frame + 1752u), 0u)));
    value16 = frame + 2472u;
    store<U64>(value16, 0, load<U64>(frame, 1744));
    store<U32>((frame + 2496u), 0u, load<U32>(frame, 3424));
    store<U32>((frame + 2499u), 0u, load<U32>(frame, 3427));
    store<U8>(frame, 2503, value8);
    value29 = frame + 2504u;
    store<U64>(value29, 0, load<U64>(value4, 0));
    store<U64>((frame + 2512u), 0u, load<U64>(value4, 8));
    word0 = owners370(value3);
    textview{value2, 632}.release();
    word0 = owners370(value2);
    textview{frame, 7384}.release();
    word0 = owners370((frame + 6752u));
    if (load<U8>(6484900u, 0)) {
        value2 = load<U32>(6484896u, 0);
        goto done72;
    }
    buffers386((frame + 13472u), 94489659367ull);
    word0 = 6484896u;
    if (!load<U8>(frame, 13476)) {
        store<U32>(frame, 20, 378855u);
        store<U32>(frame, 16, 22u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done74;
    }
    word1 = load<U32>(frame, 13472);
done74:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484900u, 0, 1u);
done72:;
    formatlabel((frame + 936u), value2, 0ull, 1u);
    store<U8>(frame, 960, 0u);
    store<U8>(frame, 952, 0u);
    store<U8>(frame, 948, 0u);
    store<U8>(frame, 944, 0u);
    value4 = load<U32>(frame, 940);
    word0 = value4;
    if (word0 >= 4294967280u) goto done46;
    value3 = frame + 964u;
    value10 = load<U32>(frame, 936);
    if (value4 >= 11u) {
        value8 = (value4 + 16u) & 4294967280u;
        value2 = newblock(value8);
        store<U32>(frame, 972, (value8 | 2147483648u));
        store<U32>(frame, 968, value4);
        store<U32>(frame, 964, value2);
        goto done77;
    }
    store<U8>(frame, 975, value4);
    value2 = value3;
    if (value4) {
    done77:;
        word0 = copymemory(value2, value10, value4);
    }
    store<U8>((value2 + value4), 0u, 0u);
    store<U16>(frame, 980, 0u);
    store<U64>(frame, 984, 4710765211269055119ull);
    store<U32>(frame, 976, 16777215u);
    store<U32>(frame, 992, load<U32>(frame, 968));
    store<U32>(frame, 995, load<U32>(frame, 971));
    value4 = load<U32>(frame, 964);
    value12 = U32(load<U8>(frame, 975));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U32>(frame, 1003, load<U32>(frame, 995));
    store<U32>(frame, 1000, load<U32>(frame, 992));
    store<U32>(frame, 992, 0u);
    store<U32>(frame, 995, 0u);
    value2 = load<U32>(input, 4);
    word0 = value2;
    if (S32(load<S8>(word0, 691)) >= 0) {
        store<U32>(frame, 928, load<U32>(value2, 688));
        store<U64>(frame, 920, load<U64>(value2, 680));
        goto done79;
    }
    word1 = load<U32>(value2, 680);
    initterminatedtext((frame + 920u), word1, load<U32>(value2, 684));
done79:;
    store<U32>(frame, 6752, 443412u);
    value3 = frame + 6752u;
    owners424((value3 | 4u));
    store<U32>((frame + 7191u), 0u, 0u);
    store<U32>((frame + 7328u), 0u, 0u);
    store<U32>((frame + 7272u), 0u, 0u);
    store<U32>((frame + 7216u), 0u, 0u);
    value2 = frame + 7392u;
    store<U32>(value2, 0, load<U32>(frame, 928));
    store<U32>(frame, 7188, 0u);
    store<U32>(frame, 7376, 0u);
    store<U64>(frame, 7320, 0ull);
    store<U64>(frame, 7264, 0ull);
    store<U64>(frame, 7208, 0ull);
    store<U8>(frame, 7197, 0u);
    store<U16>(frame, 7195, 257u);
    store<U16>(frame, 7380, 0u);
    store<U32>(frame, 6752, 4428252u);
    store<U64>(frame, 7384, load<U64>(frame, 920));
    store<U32>(frame, 7200, 4294967295u);
    store<U32>(frame, 928, 0u);
    store<U64>(frame, 920, 0ull);
    value10 = frame + 13472u;
    value3 = recordwriters367(value10, value3);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(frame, 7380)));
    store<U32>(value3, 640, load<U32>(value2, 0));
    store<U64>(value3, 632, load<U64>(frame, 7384));
    store<U32>(value2, 0, 0u);
    store<U64>(frame, 7384, 0ull);
    value2 = recordwriters367((frame + 10080u), value3);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(value3, 628)));
    store<U32>(value2, 640, load<U32>(value3, 640));
    store<U64>(value2, 632, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    word0 = owners370(value3);
    store<U32>(frame, 20136, load<U32>(frame, 1000));
    store<U32>(frame, 20139, load<U32>(frame, 1003));
    store<U32>(frame, 1000, 0u);
    store<U32>(frame, 1003, 0u);
    value3 = load<U32>(frame, 20139);
    value8 = load<U32>(frame, 20136);
    store<U32>(frame, 20139, 0u);
    store<U32>(frame, 20136, 0u);
    store<U32>(frame, 208, value8);
    store<U32>(frame, 211, value3);
    value3 = recordwriters367(value10, value2);
    store<U32>(value3, 0, 4428252u);
    store<U16>(value3, 628, U32(load<U16>(value2, 628)));
    store<U32>(value3, 640, load<U32>(value2, 640));
    store<U64>(value3, 632, load<U64>(value2, 632));
    store<U32>(value2, 640, 0u);
    store<U64>(value2, 632, 0ull);
    store<U32>(frame, 3427, load<U32>(frame, 211));
    store<U32>(frame, 3424, load<U32>(frame, 208));
    store<U32>(frame, 208, 0u);
    store<U32>(frame, 211, 0u);
    value62 = recordwriters367((frame + 1016u), value3);
    store<U32>(value62, 0, 4428252u);
    store<U16>((frame + 1644u), 0u, U32(load<U16>(value3, 628)));
    store<U32>((frame + 1656u), 0u, load<U32>(value3, 640));
    value10 = frame + 1648u;
    store<U64>(value10, 0, load<U64>(value3, 632));
    store<U32>(value3, 640, 0u);
    store<U64>(value3, 632, 0ull);
    value8 = frame + 1692u;
    store<U32>(value8, 0, value4);
    store<U8>((frame + 1688u), 0u, U32(load<U8>(frame, 960)));
    store<U64>((frame + 1680u), 0u, load<U64>(frame, 952));
    value23 = frame + 1672u;
    store<U64>(value23, 0, load<U64>(frame, 944));
    store<U32>((frame + 1696u), 0u, load<U32>(frame, 3424));
    store<U32>((frame + 1699u), 0u, load<U32>(frame, 3427));
    store<U8>(frame, 1703, value12);
    value12 = frame + 1704u;
    store<U64>(value12, 0, load<U64>(frame, 976));
    store<U64>((frame + 1712u), 0u, load<U64>(frame, 984));
    word0 = owners370(value3);
    textview{value2, 632}.release();
    word0 = owners370(value2);
    textview{frame, 7384}.release();
    word0 = owners370((frame + 6752u));
    if (load<U8>(6484908u, 0)) {
        value2 = load<U32>(6484904u, 0);
        goto done83;
    }
    buffers386((frame + 13472u), 120259485071ull);
    word0 = 6484904u;
    if (!load<U8>(frame, 13476)) {
        store<U32>(frame, 4, 400783u);
        store<U32>(frame, 0, 28u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done85;
    }
    word1 = load<U32>(frame, 13472);
done85:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6484908u, 0, 1u);
done83:;
    formatlabel((frame + 136u), value2, 0ull, 1u);
    store<U8>(frame, 160, 0u);
    store<U8>(frame, 152, 0u);
    store<U8>(frame, 148, 0u);
    store<U8>(frame, 144, 0u);
    value4 = load<U32>(frame, 140);
    word0 = value4;
    if (word0 >= 4294967280u) goto done46;
    value3 = frame + 164u;
    value13 = load<U32>(frame, 136);
    if (value4 >= 11u) {
        value14 = (value4 + 16u) & 4294967280u;
        value2 = newblock(value14);
        store<U32>(frame, 172, (value14 | 2147483648u));
        store<U32>(frame, 168, value4);
        store<U32>(frame, 164, value2);
        goto done88;
    }
    store<U8>(frame, 175, value4);
    value2 = value3;
    if (value4) {
    done88:;
        word0 = copymemory(value2, value13, value4);
    }
    store<U8>((value2 + value4), 0u, 0u);
    store<U16>(frame, 180, 0u);
    store<U64>(frame, 184, 4710765211269055119ull);
    store<U32>(frame, 176, 16777215u);
    store<U32>(frame, 192, load<U32>(frame, 168));
    store<U32>(frame, 195, load<U32>(frame, 171));
    value4 = load<U32>(frame, 164);
    value13 = U32(load<U8>(frame, 175));
    store<U64>(value3, 0, 0ull);
    store<U32>(value3, 8, 0u);
    store<U32>(frame, 203, load<U32>(frame, 195));
    store<U32>(frame, 200, load<U32>(frame, 192));
    store<U32>(frame, 192, 0u);
    store<U32>(frame, 195, 0u);
    input = load<U32>(input, 4);
    word0 = input;
    if (S32(load<S8>(word0, 691)) >= 0) {
        store<U32>(frame, 128, load<U32>(input, 688));
        store<U64>(frame, 120, load<U64>(input, 680));
        goto done90;
    }
    word1 = load<U32>(input, 680);
    initterminatedtext((frame + 120u), word1, load<U32>(input, 684));
done90:;
    store<U32>(frame, 6752, 443412u);
    value2 = frame + 6752u;
    owners424((value2 | 4u));
    store<U32>((frame + 7191u), 0u, 0u);
    store<U32>((frame + 7328u), 0u, 0u);
    store<U32>((frame + 7272u), 0u, 0u);
    store<U32>((frame + 7216u), 0u, 0u);
    input = frame + 7392u;
    store<U32>(input, 0, load<U32>(frame, 128));
    store<U32>(frame, 7188, 0u);
    store<U32>(frame, 7376, 0u);
    store<U64>(frame, 7320, 0ull);
    store<U64>(frame, 7264, 0ull);
    store<U64>(frame, 7208, 0ull);
    store<U8>(frame, 7197, 0u);
    store<U16>(frame, 7195, 257u);
    store<U16>(frame, 7380, 0u);
    store<U32>(frame, 6752, 4428252u);
    store<U64>(frame, 7384, load<U64>(frame, 120));
    store<U32>(frame, 7200, 4294967295u);
    store<U32>(frame, 128, 0u);
    store<U64>(frame, 120, 0ull);
    value3 = frame + 13472u;
    value2 = recordwriters367(value3, value2);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(frame, 7380)));
    store<U32>(value2, 640, load<U32>(input, 0));
    store<U64>(value2, 632, load<U64>(frame, 7384));
    store<U32>(input, 0, 0u);
    store<U64>(frame, 7384, 0ull);
    input = recordwriters367((frame + 10080u), value2);
    store<U32>(input, 0, 4428252u);
    store<U16>(input, 628, U32(load<U16>(value2, 628)));
    store<U32>(input, 640, load<U32>(value2, 640));
    store<U64>(input, 632, load<U64>(value2, 632));
    store<U32>(value2, 640, 0u);
    store<U64>(value2, 632, 0ull);
    word0 = owners370(value2);
    store<U32>(frame, 18784, load<U32>(frame, 200));
    store<U32>(frame, 18787, load<U32>(frame, 203));
    store<U32>(frame, 200, 0u);
    store<U32>(frame, 203, 0u);
    value2 = load<U32>(frame, 18787);
    value14 = load<U32>(frame, 18784);
    store<U32>(frame, 18787, 0u);
    store<U32>(frame, 18784, 0u);
    store<U32>(frame, 20136, value14);
    store<U32>(frame, 20139, value2);
    value2 = recordwriters367(value3, input);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(input, 628)));
    store<U32>(value2, 640, load<U32>(input, 640));
    store<U64>(value2, 632, load<U64>(input, 632));
    store<U32>(input, 640, 0u);
    store<U64>(input, 632, 0ull);
    store<U32>(frame, 3427, load<U32>(frame, 20139));
    store<U32>(frame, 3424, load<U32>(frame, 20136));
    store<U32>(frame, 20136, 0u);
    store<U32>(frame, 20139, 0u);
    value63 = recordwriters367((frame + 216u), value2);
    store<U32>(value63, 0, 4428252u);
    store<U16>(frame, 844, U32(load<U16>(value2, 628)));
    store<U32>(frame, 856, load<U32>(value2, 640));
    store<U64>(frame, 848, load<U64>(value2, 632));
    store<U32>(value2, 640, 0u);
    store<U64>(value2, 632, 0ull);
    store<U32>(frame, 892, value4);
    store<U8>(frame, 888, U32(load<U8>(frame, 160)));
    store<U64>(frame, 880, load<U64>(frame, 152));
    store<U64>(frame, 872, load<U64>(frame, 144));
    store<U32>(frame, 896, load<U32>(frame, 3424));
    store<U32>(frame, 899, load<U32>(frame, 3427));
    store<U8>(frame, 903, value13);
    store<U64>(frame, 904, load<U64>(frame, 176));
    store<U64>(frame, 912, load<U64>(frame, 184));
    word0 = owners370(value2);
    textview{input, 632}.release();
    word0 = owners370(input);
    textview{frame, 7384}.release();
    value64 = frame + 6752u;
    word0 = owners370(value64);
    value13 = frame + 3436u;
    input = frame + 3404u;
    store<U64>(value13, 0, load<U64>(input, 8));
    value14 = frame + 3444u;
    store<U8>(value14, 0, U32(load<U8>(input, 16)));
    value89 = load<U64>(input, 0);
    input = frame + 3448u;
    store<U32>(input, 0, value22);
    store<U32>((frame + 3452u), 0u, load<U32>(frame, 3392));
    store<U32>((frame + 3455u), 0u, load<U32>(frame, 3395));
    store<U64>(frame, 3428, value89);
    store<U32>(frame, 3392, 0u);
    store<U32>(frame, 3395, 0u);
    store<U8>(frame, 3459, value21);
    value21 = frame + 3460u;
    store<U64>(value21, 0, load<U64>(frame, 3376));
    value22 = frame + 3468u;
    store<U64>(value22, 0, (load<U64>((frame + 3384u), 0u)));
    value36 = recordwriters367((frame + 3488u), value60);
    store<U32>(value36, 0, 4428252u);
    store<U16>(frame, 4116, U32(load<U16>(frame, 3244)));
    value2 = frame + 4128u;
    store<U32>(value2, 0, load<U32>(value6, 8));
    store<U64>(frame, 4120, load<U64>(value6, 0));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value30 = frame + 4160u;
    store<U8>(value30, 0, U32(load<U8>(value11, 16)));
    value31 = frame + 4152u;
    store<U64>(value31, 0, load<U64>(value11, 8));
    store<U64>(frame, 4144, load<U64>(value11, 0));
    value3 = frame + 4172u;
    store<U32>(value3, 0, load<U32>(value5, 8));
    store<U64>(frame, 4164, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    value11 = frame + 4184u;
    store<U64>(value11, 0, load<U64>(value15, 8));
    store<U64>(frame, 4176, load<U64>(value15, 0));
    value37 = recordwriters367((frame + 4208u), value61);
    store<U32>(value37, 0, 4428252u);
    store<U16>(frame, 4836, U32(load<U16>(frame, 2444)));
    value4 = frame + 4848u;
    store<U32>(value4, 0, load<U32>(value7, 8));
    store<U64>(frame, 4840, load<U64>(value7, 0));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value32 = frame + 4880u;
    store<U8>(value32, 0, U32(load<U8>(value16, 16)));
    value24 = frame + 4872u;
    store<U64>(value24, 0, load<U64>(value16, 8));
    store<U64>(frame, 4864, load<U64>(value16, 0));
    value6 = frame + 4892u;
    store<U32>(value6, 0, load<U32>(value9, 8));
    store<U64>(frame, 4884, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    value16 = frame + 4904u;
    store<U64>(value16, 0, load<U64>(value29, 8));
    store<U64>(frame, 4896, load<U64>(value29, 0));
    value29 = recordwriters367((frame + 4928u), value62);
    store<U32>(value29, 0, 4428252u);
    store<U16>(frame, 5556, U32(load<U16>(frame, 1644)));
    value5 = frame + 5568u;
    store<U32>(value5, 0, load<U32>(value10, 8));
    store<U64>(frame, 5560, load<U64>(value10, 0));
    store<U32>(value10, 8, 0u);
    store<U64>(value10, 0, 0ull);
    value25 = frame + 5600u;
    store<U8>(value25, 0, U32(load<U8>(value23, 16)));
    value17 = frame + 5592u;
    store<U64>(value17, 0, load<U64>(value23, 8));
    store<U64>(frame, 5584, load<U64>(value23, 0));
    value7 = frame + 5612u;
    store<U32>(value7, 0, load<U32>(value8, 8));
    store<U64>(frame, 5604, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    value23 = frame + 5624u;
    store<U64>(value23, 0, load<U64>(value12, 8));
    store<U64>(frame, 5616, load<U64>(value12, 0));
    value26 = recordwriters367((frame + 5648u), value63);
    store<U32>(value26, 0, 4428252u);
    store<U16>(frame, 6276, U32(load<U16>(frame, 844)));
    value9 = frame + 6288u;
    store<U32>(value9, 0, load<U32>(frame, 856));
    store<U64>(frame, 6280, load<U64>(frame, 848));
    store<U32>(frame, 856, 0u);
    store<U64>(frame, 848, 0ull);
    value18 = frame + 6320u;
    store<U8>(value18, 0, U32(load<U8>(frame, 888)));
    value27 = frame + 6312u;
    store<U64>(value27, 0, load<U64>(frame, 880));
    store<U64>(frame, 6304, load<U64>(frame, 872));
    value10 = frame + 6332u;
    store<U32>(value10, 0, load<U32>(frame, 900));
    store<U64>(frame, 6324, load<U64>(frame, 892));
    store<U64>(frame, 892, 0ull);
    store<U32>(frame, 900, 0u);
    value19 = frame + 6344u;
    store<U64>(value19, 0, load<U64>(frame, 912));
    value89 = load<U64>(frame, 904);
    value28 = frame + 6764u;
    store<U64>(value28, 0, load<U64>(value13, 0));
    value20 = frame + 6772u;
    store<U8>(value20, 0, U32(load<U8>(value14, 0)));
    value90 = load<U64>(input, 0);
    store<U64>(input, 0, 0ull);
    input = frame + 6776u;
    store<U64>(input, 0, value90);
    value8 = frame + 3456u;
    value15 = load<U32>(value8, 0);
    store<U32>(value8, 0, 0u);
    value8 = frame + 6784u;
    store<U32>(value8, 0, value15);
    store<U64>(frame, 6336, value89);
    store<U8>(frame, 6744, 0u);
    store<U8>(frame, 6360, 0u);
    store<U32>(frame, 6356, 0u);
    store<U64>(frame, 6756, load<U64>(frame, 3428));
    value33 = frame + 6796u;
    store<U64>(value33, 0, load<U64>(value22, 0));
    value22 = frame + 6788u;
    store<U64>(value22, 0, load<U64>(value21, 0));
    store<U8>(frame, 6804, U32(load<U8>(frame, 3476)));
    value36 = recordwriters367((frame + 6816u), value36);
    store<U32>(value36, 0, 4428252u);
    value12 = load<U32>(value2, 0);
    store<U32>(value2, 0, 0u);
    value15 = frame + 7456u;
    store<U32>(value15, 0, value12);
    value34 = frame + 7480u;
    store<U64>(value34, 0, load<U64>(value31, 0));
    value38 = frame + 7488u;
    store<U8>(value38, 0, U32(load<U8>(value30, 0)));
    value12 = frame + 7500u;
    store<U32>(value12, 0, load<U32>(value3, 0));
    store<U32>(value3, 0, 0u);
    store<U16>(frame, 7444, U32(load<U16>(frame, 4116)));
    value89 = load<U64>(frame, 4120);
    store<U64>(frame, 4120, 0ull);
    store<U64>(frame, 7448, value89);
    store<U64>(frame, 7472, load<U64>(frame, 4144));
    store<U64>(frame, 7492, load<U64>(frame, 4164));
    store<U64>(frame, 4164, 0ull);
    value39 = frame + 7512u;
    store<U64>(value39, 0, load<U64>(value11, 0));
    store<U64>(frame, 7504, load<U64>(frame, 4176));
    store<U8>(frame, 7520, U32(load<U8>(frame, 4192)));
    value37 = recordwriters367((frame + 7536u), value37);
    store<U32>(value37, 0, 4428252u);
    value2 = load<U32>(value4, 0);
    store<U32>(value4, 0, 0u);
    value21 = frame + 8176u;
    store<U32>(value21, 0, value2);
    value40 = frame + 8200u;
    store<U64>(value40, 0, load<U64>(value24, 0));
    value24 = frame + 8208u;
    store<U8>(value24, 0, U32(load<U8>(value32, 0)));
    value13 = frame + 8220u;
    store<U32>(value13, 0, load<U32>(value6, 0));
    store<U32>(value6, 0, 0u);
    store<U16>(frame, 8164, U32(load<U16>(frame, 4836)));
    value89 = load<U64>(frame, 4840);
    store<U64>(frame, 4840, 0ull);
    store<U64>(frame, 8168, value89);
    store<U64>(frame, 8192, load<U64>(frame, 4864));
    store<U64>(frame, 8212, load<U64>(frame, 4884));
    store<U64>(frame, 4884, 0ull);
    value35 = frame + 8232u;
    store<U64>(value35, 0, load<U64>(value16, 0));
    store<U64>(frame, 8224, load<U64>(frame, 4896));
    store<U8>(frame, 8240, U32(load<U8>(frame, 4912)));
    value41 = recordwriters367((frame + 8256u), value29);
    store<U32>(value41, 0, 4428252u);
    value2 = load<U32>(value5, 0);
    store<U32>(value5, 0, 0u);
    value14 = frame + 8896u;
    store<U32>(value14, 0, value2);
    value42 = frame + 8920u;
    store<U64>(value42, 0, load<U64>(value17, 0));
    value17 = frame + 8928u;
    store<U8>(value17, 0, U32(load<U8>(value25, 0)));
    value30 = frame + 8940u;
    store<U32>(value30, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, 0u);
    store<U16>(frame, 8884, U32(load<U16>(frame, 5556)));
    value89 = load<U64>(frame, 5560);
    store<U64>(frame, 5560, 0ull);
    store<U64>(frame, 8888, value89);
    store<U64>(frame, 8912, load<U64>(frame, 5584));
    store<U64>(frame, 8932, load<U64>(frame, 5604));
    store<U64>(frame, 5604, 0ull);
    value25 = frame + 8952u;
    store<U64>(value25, 0, load<U64>(value23, 0));
    store<U64>(frame, 8944, load<U64>(frame, 5616));
    store<U8>(frame, 8960, U32(load<U8>(frame, 5632)));
    value26 = recordwriters367((frame + 8976u), value26);
    store<U32>(value26, 0, 4428252u);
    value2 = load<U32>(value9, 0);
    store<U32>(value9, 0, 0u);
    value31 = frame + 9616u;
    store<U32>(value31, 0, value2);
    value43 = frame + 9640u;
    store<U64>(value43, 0, load<U64>(value27, 0));
    value27 = frame + 9648u;
    store<U8>(value27, 0, U32(load<U8>(value18, 0)));
    value32 = frame + 9660u;
    store<U32>(value32, 0, load<U32>(value10, 0));
    store<U32>(value10, 0, 0u);
    store<U16>(frame, 9604, U32(load<U16>(frame, 6276)));
    value89 = load<U64>(frame, 6280);
    store<U64>(frame, 6280, 0ull);
    store<U64>(frame, 9608, value89);
    store<U64>(frame, 9632, load<U64>(frame, 6304));
    store<U64>(frame, 9652, load<U64>(frame, 6324));
    store<U64>(frame, 6324, 0ull);
    value18 = frame + 9672u;
    store<U64>(value18, 0, load<U64>(value19, 0));
    store<U64>(frame, 9664, load<U64>(frame, 6336));
    store<U32>(frame, 9684, load<U32>(frame, 6356));
    copydest = copymemory((frame + 9688u), (frame + 6360u), 388u);
    value11 = frame + 13492u;
    store<U8>(value11, 0, U32(load<U8>(value20, 0)));
    value16 = frame + 13484u;
    store<U64>(value16, 0, load<U64>(value28, 0));
    value89 = load<U64>(input, 0);
    store<U64>(input, 0, 0ull);
    input = frame + 13496u;
    store<U64>(input, 0, value89);
    value3 = load<U32>(value8, 0);
    store<U32>(value8, 0, 0u);
    value2 = frame + 13504u;
    store<U32>(value2, 0, value3);
    value28 = frame + 13508u;
    store<U64>(value28, 0, load<U64>(value22, 0));
    value23 = frame + 13516u;
    store<U64>(value23, 0, load<U64>(value33, 0));
    store<U64>(frame, 13476, load<U64>(frame, 6756));
    store<U8>(frame, 13524, U32(load<U8>(frame, 6804)));
    value20 = recordwriters367((frame + 13536u), value36);
    store<U32>(value20, 0, 4428252u);
    value4 = load<U32>(value15, 0);
    store<U32>(value15, 0, 0u);
    value3 = frame + 14176u;
    store<U32>(value3, 0, value4);
    value15 = frame + 14200u;
    store<U64>(value15, 0, load<U64>(value34, 0));
    value29 = frame + 14208u;
    store<U8>(value29, 0, U32(load<U8>(value38, 0)));
    value4 = frame + 14220u;
    store<U32>(value4, 0, load<U32>(value12, 0));
    store<U32>(value12, 0, 0u);
    store<U16>(frame, 14164, U32(load<U16>(frame, 7444)));
    value89 = load<U64>(frame, 7448);
    store<U64>(frame, 7448, 0ull);
    store<U64>(frame, 14168, value89);
    store<U64>(frame, 14192, load<U64>(frame, 7472));
    store<U64>(frame, 14212, load<U64>(frame, 7492));
    store<U64>(frame, 7492, 0ull);
    value12 = frame + 14232u;
    store<U64>(value12, 0, load<U64>(value39, 0));
    store<U64>(frame, 14224, load<U64>(frame, 7504));
    store<U8>(frame, 14240, U32(load<U8>(frame, 7520)));
    value33 = recordwriters367((frame + 14256u), value37);
    store<U32>(value33, 0, 4428252u);
    value5 = load<U32>(value21, 0);
    store<U32>(value21, 0, 0u);
    value6 = frame + 14896u;
    store<U32>(value6, 0, value5);
    value21 = frame + 14920u;
    store<U64>(value21, 0, load<U64>(value40, 0));
    value22 = frame + 14928u;
    store<U8>(value22, 0, U32(load<U8>(value24, 0)));
    value5 = frame + 14940u;
    store<U32>(value5, 0, load<U32>(value13, 0));
    store<U32>(value13, 0, 0u);
    store<U16>(frame, 14884, U32(load<U16>(frame, 8164)));
    value89 = load<U64>(frame, 8168);
    store<U64>(frame, 8168, 0ull);
    store<U64>(frame, 14888, value89);
    store<U64>(frame, 14912, load<U64>(frame, 8192));
    store<U64>(frame, 14932, load<U64>(frame, 8212));
    store<U64>(frame, 8212, 0ull);
    value13 = frame + 14952u;
    store<U64>(value13, 0, load<U64>(value35, 0));
    store<U64>(frame, 14944, load<U64>(frame, 8224));
    store<U8>(frame, 14960, U32(load<U8>(frame, 8240)));
    value34 = recordwriters367((frame + 14976u), value41);
    store<U32>(value34, 0, 4428252u);
    value9 = load<U32>(value14, 0);
    store<U32>(value14, 0, 0u);
    value7 = frame + 15616u;
    store<U32>(value7, 0, value9);
    value14 = frame + 15640u;
    store<U64>(value14, 0, load<U64>(value42, 0));
    value36 = frame + 15648u;
    store<U8>(value36, 0, U32(load<U8>(value17, 0)));
    value9 = frame + 15660u;
    store<U32>(value9, 0, load<U32>(value30, 0));
    store<U32>(value30, 0, 0u);
    store<U16>(frame, 15604, U32(load<U16>(frame, 8884)));
    value89 = load<U64>(frame, 8888);
    store<U64>(frame, 8888, 0ull);
    store<U64>(frame, 15608, value89);
    store<U64>(frame, 15632, load<U64>(frame, 8912));
    store<U64>(frame, 15652, load<U64>(frame, 8932));
    store<U64>(frame, 8932, 0ull);
    value30 = frame + 15672u;
    store<U64>(value30, 0, load<U64>(value25, 0));
    store<U64>(frame, 15664, load<U64>(frame, 8944));
    store<U8>(frame, 15680, U32(load<U8>(frame, 8960)));
    value35 = recordwriters367((frame + 15696u), value26);
    store<U32>(value35, 0, 4428252u);
    value8 = load<U32>(value31, 0);
    store<U32>(value31, 0, 0u);
    value10 = frame + 16336u;
    store<U32>(value10, 0, value8);
    value31 = frame + 16360u;
    store<U64>(value31, 0, load<U64>(value43, 0));
    value37 = frame + 16368u;
    store<U8>(value37, 0, U32(load<U8>(value27, 0)));
    value8 = frame + 16380u;
    store<U32>(value8, 0, load<U32>(value32, 0));
    store<U32>(value32, 0, 0u);
    store<U16>(frame, 16324, U32(load<U16>(frame, 9604)));
    value89 = load<U64>(frame, 9608);
    store<U64>(frame, 9608, 0ull);
    store<U64>(frame, 16328, value89);
    store<U64>(frame, 16352, load<U64>(frame, 9632));
    store<U64>(frame, 16372, load<U64>(frame, 9652));
    store<U64>(frame, 9652, 0ull);
    value32 = frame + 16392u;
    store<U64>(value32, 0, load<U64>(value18, 0));
    store<U64>(frame, 16384, load<U64>(frame, 9664));
    store<U32>(frame, 16404, load<U32>(frame, 9684));
    copydest2 = copymemory((frame + 16408u), copydest, 388u);
    value44 = frame + 10108u;
    store<U8>(value44, 0, U32(load<U8>(value11, 0)));
    value47 = frame + 10100u;
    store<U64>(value47, 0, load<U64>(value16, 0));
    value48 = frame + 10092u;
    store<U64>(value48, 0, load<U64>(frame, 13476));
    value89 = load<U64>(input, 0);
    store<U64>(input, 0, 0ull);
    value24 = frame + 10112u;
    store<U64>(value24, 0, value89);
    input = load<U32>(value2, 0);
    store<U32>(value2, 0, 0u);
    value25 = frame + 10120u;
    store<U32>(value25, 0, input);
    value49 = frame + 10124u;
    store<U64>(value49, 0, load<U64>(value28, 0));
    value50 = frame + 10132u;
    store<U64>(value50, 0, load<U64>(value23, 0));
    value51 = frame + 10140u;
    store<U8>(value51, 0, U32(load<U8>(frame, 13524)));
    value52 = recordwriters367((frame + 10152u), value20);
    store<U32>(value52, 0, 4428252u);
    value53 = frame + 10780u;
    store<U16>(value53, 0, U32(load<U16>(frame, 14164)));
    value17 = frame + 10784u;
    store<U64>(value17, 0, load<U64>(frame, 14168));
    input = load<U32>(value3, 0);
    store<U32>(value3, 0, 0u);
    value26 = frame + 10792u;
    store<U32>(value26, 0, input);
    value54 = frame + 10808u;
    store<U64>(value54, 0, load<U64>(frame, 14192));
    value55 = frame + 10816u;
    store<U64>(value55, 0, load<U64>(value15, 0));
    value56 = frame + 10824u;
    store<U8>(value56, 0, U32(load<U8>(value29, 0)));
    value18 = frame + 10828u;
    store<U64>(value18, 0, load<U64>(frame, 14212));
    value27 = frame + 10836u;
    store<U32>(value27, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, 0u);
    store<U64>(frame, 14168, 0ull);
    store<U64>(frame, 14212, 0ull);
    value57 = frame + 10848u;
    store<U64>(value57, 0, load<U64>(value12, 0));
    value58 = frame + 10840u;
    store<U64>(value58, 0, load<U64>(frame, 14224));
    value59 = frame + 10856u;
    store<U8>(value59, 0, U32(load<U8>(frame, 14240)));
    value65 = recordwriters367((frame + 10872u), value33);
    store<U32>(value65, 0, 4428252u);
    value66 = frame + 11500u;
    store<U16>(value66, 0, U32(load<U16>(frame, 14884)));
    value19 = frame + 11504u;
    store<U64>(value19, 0, load<U64>(frame, 14888));
    input = load<U32>(value6, 0);
    store<U32>(value6, 0, 0u);
    value28 = frame + 11512u;
    store<U32>(value28, 0, input);
    value67 = frame + 11528u;
    store<U64>(value67, 0, load<U64>(frame, 14912));
    value68 = frame + 11536u;
    store<U64>(value68, 0, load<U64>(value21, 0));
    value69 = frame + 11544u;
    store<U8>(value69, 0, U32(load<U8>(value22, 0)));
    value20 = frame + 11548u;
    store<U64>(value20, 0, load<U64>(frame, 14932));
    value33 = frame + 11556u;
    store<U32>(value33, 0, load<U32>(value5, 0));
    store<U32>(value5, 0, 0u);
    store<U64>(frame, 14888, 0ull);
    store<U64>(frame, 14932, 0ull);
    value70 = frame + 11568u;
    store<U64>(value70, 0, load<U64>(value13, 0));
    value71 = frame + 11560u;
    store<U64>(value71, 0, load<U64>(frame, 14944));
    value72 = frame + 11576u;
    store<U8>(value72, 0, U32(load<U8>(frame, 14960)));
    value73 = recordwriters367((frame + 11592u), value34);
    store<U32>(value73, 0, 4428252u);
    value74 = frame + 12220u;
    store<U16>(value74, 0, U32(load<U16>(frame, 15604)));
    value34 = frame + 12224u;
    store<U64>(value34, 0, load<U64>(frame, 15608));
    input = load<U32>(value7, 0);
    store<U32>(value7, 0, 0u);
    value38 = frame + 12232u;
    store<U32>(value38, 0, input);
    value75 = frame + 12248u;
    store<U64>(value75, 0, load<U64>(frame, 15632));
    value76 = frame + 12256u;
    store<U64>(value76, 0, load<U64>(value14, 0));
    value77 = frame + 12264u;
    store<U8>(value77, 0, U32(load<U8>(value36, 0)));
    value39 = frame + 12268u;
    store<U64>(value39, 0, load<U64>(frame, 15652));
    value40 = frame + 12276u;
    store<U32>(value40, 0, load<U32>(value9, 0));
    store<U32>(value9, 0, 0u);
    store<U64>(frame, 15608, 0ull);
    store<U64>(frame, 15652, 0ull);
    value78 = frame + 12288u;
    store<U64>(value78, 0, load<U64>(value30, 0));
    value79 = frame + 12280u;
    store<U64>(value79, 0, load<U64>(frame, 15664));
    value80 = frame + 12296u;
    store<U8>(value80, 0, U32(load<U8>(frame, 15680)));
    value81 = recordwriters367((frame + 12312u), value35);
    store<U32>(value81, 0, 4428252u);
    value82 = frame + 12940u;
    store<U16>(value82, 0, U32(load<U16>(frame, 16324)));
    value35 = frame + 12944u;
    store<U64>(value35, 0, load<U64>(frame, 16328));
    input = load<U32>(value10, 0);
    store<U32>(value10, 0, 0u);
    value41 = frame + 12952u;
    store<U32>(value41, 0, input);
    value83 = frame + 12968u;
    store<U64>(value83, 0, load<U64>(frame, 16352));
    value84 = frame + 12976u;
    store<U64>(value84, 0, load<U64>(value31, 0));
    value85 = frame + 12984u;
    store<U8>(value85, 0, U32(load<U8>(value37, 0)));
    value42 = frame + 12988u;
    store<U64>(value42, 0, load<U64>(frame, 16372));
    value43 = frame + 12996u;
    store<U32>(value43, 0, load<U32>(value8, 0));
    store<U32>(value8, 0, 0u);
    store<U64>(frame, 16328, 0ull);
    store<U64>(frame, 16372, 0ull);
    value86 = frame + 13008u;
    store<U64>(value86, 0, load<U64>(value32, 0));
    value87 = frame + 13000u;
    store<U64>(value87, 0, load<U64>(frame, 16384));
    value88 = frame + 13020u;
    store<U32>(value88, 0, load<U32>(frame, 16404));
    copydest3 = copymemory((frame + 13024u), copydest2, 388u);
    owners873((frame + 13472u));
    value91 = value91 + (F32(S32((value45 << 1))));
    store<F32>(frame, 13416, ((U32(value91 > value92) ? value91 : value92) + 20.0f));
    input = newblock(4040u);
    value45 = frame + 13500u;
    store<U8>(value45, 0, U32(load<U8>(value44, 0)));
    store<U64>(value11, 0, load<U64>(value47, 0));
    store<U64>(value16, 0, load<U64>(value48, 0));
    value89 = load<U64>(value24, 0);
    store<U64>(value24, 0, 0ull);
    store<U64>(value2, 0, value89);
    value44 = load<U32>(value25, 0);
    store<U32>(value25, 0, 0u);
    value24 = frame + 13512u;
    store<U32>(value24, 0, value44);
    store<U64>(value23, 0, load<U64>(value49, 0));
    value44 = frame + 13524u;
    store<U64>(value44, 0, load<U64>(value50, 0));
    value47 = frame + 13532u;
    store<U8>(value47, 0, U32(load<U8>(value51, 0)));
    value48 = recordwriters367((frame + 13544u), value52);
    store<U32>(value48, 0, 4428252u);
    value49 = frame + 14172u;
    store<U16>(value49, 0, U32(load<U16>(value53, 0)));
    value89 = load<U64>(value17, 0);
    store<U64>(value17, 0, 0ull);
    store<U64>(value3, 0, value89);
    value17 = load<U32>(value26, 0);
    store<U32>(value26, 0, 0u);
    value25 = frame + 14184u;
    store<U32>(value25, 0, value17);
    store<U64>(value15, 0, load<U64>(value54, 0));
    store<U64>(value29, 0, load<U64>(value55, 0));
    value50 = frame + 14216u;
    store<U8>(value50, 0, U32(load<U8>(value56, 0)));
    store<U64>(value4, 0, load<U64>(value18, 0));
    value17 = frame + 14228u;
    store<U32>(value17, 0, load<U32>(value27, 0));
    store<U32>(value27, 0, 0u);
    store<U64>(value18, 0, 0ull);
    value51 = frame + 14240u;
    store<U64>(value51, 0, load<U64>(value57, 0));
    store<U64>(value12, 0, load<U64>(value58, 0));
    value52 = frame + 14248u;
    store<U8>(value52, 0, U32(load<U8>(value59, 0)));
    value53 = recordwriters367((frame + 14264u), value65);
    store<U32>(value53, 0, 4428252u);
    value54 = frame + 14892u;
    store<U16>(value54, 0, U32(load<U16>(value66, 0)));
    value89 = load<U64>(value19, 0);
    store<U64>(value19, 0, 0ull);
    store<U64>(value6, 0, value89);
    value18 = load<U32>(value28, 0);
    store<U32>(value28, 0, 0u);
    value26 = frame + 14904u;
    store<U32>(value26, 0, value18);
    store<U64>(value21, 0, load<U64>(value67, 0));
    store<U64>(value22, 0, load<U64>(value68, 0));
    value55 = frame + 14936u;
    store<U8>(value55, 0, U32(load<U8>(value69, 0)));
    store<U64>(value5, 0, load<U64>(value20, 0));
    value18 = frame + 14948u;
    store<U32>(value18, 0, load<U32>(value33, 0));
    store<U32>(value33, 0, 0u);
    store<U64>(value20, 0, 0ull);
    value33 = frame + 14960u;
    store<U64>(value33, 0, load<U64>(value70, 0));
    store<U64>(value13, 0, load<U64>(value71, 0));
    value56 = frame + 14968u;
    store<U8>(value56, 0, U32(load<U8>(value72, 0)));
    value57 = recordwriters367((frame + 14984u), value73);
    store<U32>(value57, 0, 4428252u);
    value58 = frame + 15612u;
    store<U16>(value58, 0, U32(load<U16>(value74, 0)));
    value89 = load<U64>(value34, 0);
    store<U64>(value34, 0, 0ull);
    store<U64>(value7, 0, value89);
    value19 = load<U32>(value38, 0);
    store<U32>(value38, 0, 0u);
    value27 = frame + 15624u;
    store<U32>(value27, 0, value19);
    store<U64>(value14, 0, load<U64>(value75, 0));
    store<U64>(value36, 0, load<U64>(value76, 0));
    value34 = frame + 15656u;
    store<U8>(value34, 0, U32(load<U8>(value77, 0)));
    store<U64>(value9, 0, load<U64>(value39, 0));
    value19 = frame + 15668u;
    store<U32>(value19, 0, load<U32>(value40, 0));
    store<U32>(value40, 0, 0u);
    store<U64>(value39, 0, 0ull);
    value38 = frame + 15680u;
    store<U64>(value38, 0, load<U64>(value78, 0));
    store<U64>(value30, 0, load<U64>(value79, 0));
    value39 = frame + 15688u;
    store<U8>(value39, 0, U32(load<U8>(value80, 0)));
    value40 = recordwriters367((frame + 15704u), value81);
    store<U32>(value40, 0, 4428252u);
    value59 = frame + 16332u;
    store<U16>(value59, 0, U32(load<U16>(value82, 0)));
    value89 = load<U64>(value35, 0);
    store<U64>(value35, 0, 0ull);
    store<U64>(value10, 0, value89);
    value20 = load<U32>(value41, 0);
    store<U32>(value41, 0, 0u);
    value28 = frame + 16344u;
    store<U32>(value28, 0, value20);
    store<U64>(value31, 0, load<U64>(value83, 0));
    store<U64>(value37, 0, load<U64>(value84, 0));
    value35 = frame + 16376u;
    store<U8>(value35, 0, U32(load<U8>(value85, 0)));
    store<U64>(value8, 0, load<U64>(value42, 0));
    value20 = frame + 16388u;
    store<U32>(value20, 0, load<U32>(value43, 0));
    store<U32>(value43, 0, 0u);
    store<U64>(value42, 0, 0ull);
    value41 = frame + 16400u;
    store<U64>(value41, 0, load<U64>(value86, 0));
    store<U64>(value32, 0, load<U64>(value87, 0));
    value42 = frame + 16412u;
    store<U32>(value42, 0, load<U32>(value88, 0));
    copydest4 = copymemory((frame + 16416u), copydest3, 388u);
    store<U32>(frame, 16808, load<U32>(frame, 13416));
    store<U32>(input, 0, 4552852u);
    store<U8>(input, 36, U32(load<U8>(value45, 0)));
    store<U64>(input, 28, load<U64>(value11, 0));
    store<U64>(input, 20, load<U64>(value16, 0));
    store<U32>(input, 48, load<U32>(value24, 0));
    store<U64>(input, 40, load<U64>(value2, 0));
    store<U64>(value2, 0, 0ull);
    store<U32>(value24, 0, 0u);
    store<U64>(input, 60, load<U64>(value44, 0));
    store<U64>(input, 52, load<U64>(value23, 0));
    store<U8>(input, 68, U32(load<U8>(value47, 0)));
    store<U32>((recordwriters367((input + 80u), value48)), 0u, 4428252u);
    store<U16>(input, 708, U32(load<U16>(value49, 0)));
    store<U32>(input, 720, load<U32>(value25, 0));
    store<U64>(input, 712, load<U64>(value3, 0));
    store<U32>(value25, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U8>(input, 752, U32(load<U8>(value50, 0)));
    store<U64>(input, 744, load<U64>(value29, 0));
    store<U64>(input, 736, load<U64>(value15, 0));
    store<U32>(input, 764, load<U32>(value17, 0));
    store<U64>(input, 756, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value17, 0, 0u);
    store<U64>(input, 776, load<U64>(value51, 0));
    store<U64>(input, 768, load<U64>(value12, 0));
    store<U8>(input, 784, U32(load<U8>(value52, 0)));
    store<U32>((recordwriters367((input + 800u), value53)), 0u, 4428252u);
    store<U16>((input + 1428u), 0u, U32(load<U16>(value54, 0)));
    store<U32>((input + 1440u), 0u, load<U32>(value26, 0));
    store<U64>((input + 1432u), 0u, load<U64>(value6, 0));
    store<U32>(value26, 0, 0u);
    store<U64>(value6, 0, 0ull);
    store<U8>((input + 1472u), 0u, U32(load<U8>(value55, 0)));
    store<U64>((input + 1464u), 0u, load<U64>(value22, 0));
    store<U64>((input + 1456u), 0u, load<U64>(value21, 0));
    store<U32>((input + 1484u), 0u, load<U32>(value18, 0));
    store<U64>((input + 1476u), 0u, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value18, 0, 0u);
    store<U64>((input + 1496u), 0u, load<U64>(value33, 0));
    store<U64>((input + 1488u), 0u, load<U64>(value13, 0));
    store<U8>((input + 1504u), 0u, U32(load<U8>(value56, 0)));
    store<U32>((recordwriters367((input + 1520u), value57)), 0u, 4428252u);
    store<U16>((input + 2148u), 0u, U32(load<U16>(value58, 0)));
    store<U32>((input + 2160u), 0u, load<U32>(value27, 0));
    store<U64>((input + 2152u), 0u, load<U64>(value7, 0));
    store<U32>(value27, 0, 0u);
    store<U64>(value7, 0, 0ull);
    store<U8>((input + 2192u), 0u, U32(load<U8>(value34, 0)));
    store<U64>((input + 2184u), 0u, load<U64>(value36, 0));
    store<U64>((input + 2176u), 0u, load<U64>(value14, 0));
    store<U32>((input + 2204u), 0u, load<U32>(value19, 0));
    store<U64>((input + 2196u), 0u, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value19, 0, 0u);
    store<U64>((input + 2216u), 0u, load<U64>(value38, 0));
    store<U64>((input + 2208u), 0u, load<U64>(value30, 0));
    store<U8>((input + 2224u), 0u, U32(load<U8>(value39, 0)));
    store<U32>((recordwriters367((input + 2240u), value40)), 0u, 4428252u);
    store<U16>((input + 2868u), 0u, U32(load<U16>(value59, 0)));
    store<U32>((input + 2880u), 0u, load<U32>(value28, 0));
    store<U64>((input + 2872u), 0u, load<U64>(value10, 0));
    store<U32>(value28, 0, 0u);
    store<U64>(value10, 0, 0ull);
    store<U8>((input + 2912u), 0u, U32(load<U8>(value35, 0)));
    store<U64>((input + 2904u), 0u, load<U64>(value37, 0));
    store<U64>((input + 2896u), 0u, load<U64>(value31, 0));
    store<U32>((input + 2924u), 0u, load<U32>(value20, 0));
    store<U64>((input + 2916u), 0u, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value20, 0, 0u);
    store<U64>((input + 2936u), 0u, load<U64>(value41, 0));
    store<U64>((input + 2928u), 0u, load<U64>(value32, 0));
    store<U32>((input + 2948u), 0u, load<U32>(value42, 0));
    word0 = copymemory((input + 2952u), copydest4, 388u);
    store<U32>((input + 3344u), 0u, load<U32>(frame, 16808));
    store<U32>(frame, 18792, 443412u);
    owners424((frame + 18796u));
    store<U32>((frame + 19231u), 0u, 0u);
    store<U32>((frame + 19228u), 0u, 0u);
    store<U32>((frame + 19416u), 0u, 0u);
    store<U32>((frame + 19368u), 0u, 0u);
    store<U32>((frame + 19364u), 0u, 0u);
    store<U32>((frame + 19360u), 0u, 0u);
    store<U32>((frame + 19312u), 0u, 0u);
    store<U32>((frame + 19308u), 0u, 0u);
    store<U32>((frame + 19304u), 0u, 0u);
    store<U32>((frame + 19256u), 0u, 0u);
    store<U32>((frame + 19252u), 0u, 0u);
    store<U32>((frame + 19248u), 0u, 0u);
    store<U32>((frame + 19240u), 0u, 4294967295u);
    store<U8>((frame + 19237u), 0u, 0u);
    store<U8>((frame + 19236u), 0u, 1u);
    store<U8>((frame + 19235u), 0u, 1u);
    store<U8>((frame + 19421u), 0u, 1u);
    value4 = frame + 19420u;
    store<U8>(value4, 0, 0u);
    store<U32>(frame, 18792, 4428360u);
    store<U16>(frame, 20136, U32(load<U16>(frame, 18784)));
    value6 = frame + 20144u;
    value5 = frame + 18792u;
    value3 = recordwriters367(value6, value5);
    store<U32>(value3, 0, 4428360u);
    value2 = frame + 20772u;
    store<U16>(value2, 0, U32(load<U16>(value4, 0)));
    store<U16>(frame, 16816, U32(load<U16>(frame, 20136)));
    value4 = recordwriters367((frame + 16824u), value3);
    store<U32>(value4, 0, 4428360u);
    value7 = frame + 17452u;
    store<U16>(value7, 0, U32(load<U16>(value2, 0)));
    word0 = owners370(value3);
    word0 = owners370(value5);
    store<U16>(frame, 20136, U32(load<U16>(frame, 16816)));
    value3 = recordwriters367(value6, value4);
    store<U32>(value3, 0, 4428360u);
    store<U16>(value2, 0, U32(load<U16>(value7, 0)));
    store<U16>(frame, 17464, U32(load<U16>(frame, 20136)));
    value6 = recordwriters367((frame + 17472u), value3);
    store<U32>(value6, 0, 4428360u);
    value5 = frame + 18100u;
    store<U16>(value5, 0, U32(load<U16>(value2, 0)));
    store<U32>(frame, 18104, (input + 8u));
    word0 = owners370(value3);
    store<U16>(frame, 20144, U32(load<U16>(frame, 17464)));
    value2 = frame + 20152u;
    value3 = recordwriters367(value2, value6);
    store<U32>(value3, 0, 4428360u);
    value7 = frame + 20780u;
    store<U16>(value7, 0, U32(load<U16>(value5, 0)));
    value9 = frame + 18128u;
    store<U16>(value9, 0, U32(load<U16>(frame, 20144)));
    store<U32>(frame, 20784, load<U32>(frame, 18104));
    value5 = recordwriters367((frame + 18136u), value3);
    store<U32>(value5, 0, 4428360u);
    store<U32>((frame + 18780u), 0u, 1077936128u);
    value10 = frame + 18764u;
    store<U16>(value10, 0, U32(load<U16>(value7, 0)));
    value7 = frame + 18768u;
    store<U32>(value7, 0, load<U32>(frame, 20784));
    store<U32>(frame, 18776, 5921499u);
    word0 = owners370(value3);
    value8 = frame + 19480u;
    store<U16>(value8, 0, U32(load<U16>(value9, 0)));
    value3 = recordwriters367((frame + 19488u), value5);
    store<U32>(value3, 0, 4428360u);
    value11 = frame + 20116u;
    store<U16>(value11, 0, U32(load<U16>(value10, 0)));
    value10 = frame + 20120u;
    store<U32>(value10, 0, load<U32>(value7, 0));
    store<U64>(frame, 20128, load<U64>(frame, 18776));
    store<U16>(value2, 0, U32(load<U16>(value8, 0)));
    value7 = frame + 20160u;
    value9 = recordwriters367(value7, value3);
    store<U32>(value9, 0, 4428360u);
    value8 = frame + 20788u;
    store<U16>(value8, 0, U32(load<U16>(value11, 0)));
    value11 = frame + 20792u;
    store<U32>(value11, 0, load<U32>(value10, 0));
    value10 = frame + 18808u;
    store<U16>(value10, 0, U32(load<U16>(value2, 0)));
    store<U64>(frame, 20800, load<U64>(frame, 20128));
    value2 = recordwriters367((frame + 18816u), value9);
    store<U32>(value2, 0, 4428360u);
    value16 = frame + 19444u;
    store<U16>(value16, 0, U32(load<U16>(value8, 0)));
    value8 = frame + 19448u;
    store<U32>(value8, 0, load<U32>(value11, 0));
    value11 = frame + 19456u;
    store<U64>(value11, 0, load<U64>(frame, 20800));
    word0 = owners370(value9);
    word0 = owners370(value3);
    store<U16>(value7, 0, U32(load<U16>(value10, 0)));
    value3 = recordwriters367((frame + 20168u), value2);
    store<U32>(value3, 0, 4428360u);
    value9 = frame + 20796u;
    store<U16>(value9, 0, U32(load<U16>(value16, 0)));
    value10 = frame + 20800u;
    store<U32>(value10, 0, load<U32>(value8, 0));
    value8 = frame + 20808u;
    store<U64>(value8, 0, load<U64>(value11, 0));
    store<U32>(input, 3352, 4552876u);
    store<U16>((input + 3384u), 0u, U32(load<U16>(value7, 0)));
    store<U32>((recordwriters367((input + 3392u), value3)), 0u, 4428360u);
    store<U16>((input + 4020u), 0u, U32(load<U16>(value9, 0)));
    store<U32>((input + 4024u), 0u, load<U32>(value10, 0));
    store<U64>((input + 4032u), 0u, load<U64>(value8, 0));
    word0 = owners370(value3);
    word0 = owners370(value2);
    word0 = owners370(value5);
    word0 = owners370(value6);
    word0 = owners370(value4);
    owners873((frame + 13480u));
    owners873((frame + 10088u));
    owners873(value64);
    owners873((frame + 3424u));
    textview{frame, 892}.release();
    textview{frame, 848}.release();
    word0 = owners370(value63);
    textview{frame, 120}.release();
    textview{frame, 164}.release();
    textview{frame, 1692}.release();
    textview{frame, 1648}.release();
    word0 = owners370(value62);
    textview{frame, 920}.release();
    textview{frame, 964}.release();
    textview{frame, 2492}.release();
    textview{frame, 2448}.release();
    word0 = owners370(value61);
    textview{frame, 1720}.release();
    textview{frame, 1764}.release();
    textview{frame, 3292}.release();
    textview{frame, 3248}.release();
    word0 = owners370(value60);
    textview{frame, 2520}.release();
    textview{frame, 2564}.release();
    textview{frame, 3340}.release();
    textview{frame, 13444}.release();
    clientmem::popframe(frame, 20816);
    return input;
done46:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3618
void localization3618(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, word0, word1, word5;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 value29 = 0, value30 = 0, value31 = 0, real1, real0, real2;
    F32 real3, real4, real5;
    F64 value32 = 0, decimal3;
    F64 time_ms;
    F64 roundedup;
    U64 value33 = 0;
    frame = clientmem::pushframe(368);
    value3 = arg1 + 8u;
    recordwriters1977((frame + 144u), value3, arg2);
    value5 = arg1 + 1544u;
    value21 = load<F32>(value5, 0);
    store<F32>(frame, 132, value21);
    value4 = load<U32>(arg2, 24);
    store<U64>(frame, 120, load<U64>(value4, 16));
    store<U64>(frame, 112, load<U64>(value4, 8));
    store<U64>(frame, 104, load<U64>(value4, 0));
    store<U32>(frame, 96, 0u);
    store<U32>(frame, 100, 0u);
    store<U32>(frame, 88, arg2);
    store<U32>(frame, 80, value3);
    store<U32>(frame, 76, value5);
    store<U32>(frame, 92, (frame + 96u));
    store<U32>(frame, 84, (frame + 132u));
    store<U32>(frame, 72, (frame + 100u));
    value18 = load<F32>((arg1 + 1588u), 0u);
    value19 = load<F32>(arg2, 28);
    real0 = value19;
    switch (((load<U32>((arg1 + 1540u), 0u)) - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done6;
    }
done6:;
    value21 = load<F32>(arg1, 1584);
    real1 = 0.0f;
    goto done3;
done5:;
    real1 = value21 * 0.5f;
    value21 = load<F32>(arg1, 1584);
    real1 = real1 - (value21 * 0.5f);
    goto done3;
done4:;
    real1 = value21;
    value21 = load<F32>(arg1, 1584);
    real1 = real1 - value21;
done3:;
    value25 = real1;
    value20 = real1 + load<F32>(arg2, 44);
    real1 = value20;
    value22 = load<F32>(arg1, 1568);
    real3 = value22;
    if (real0 > (real1 + (U32(value21 < value22) ? value21 : real3))) goto done2;
    if ((value19 + load<F32>(arg2, 36)) < value20) goto done2;
    value21 = load<F32>(arg2, 32);
    real0 = value21;
    value19 = load<F32>(arg2, 48) + 0.0f;
    real1 = value19;
    value20 = load<F32>((arg1 + 1572u), 0u);
    real3 = value20;
    if (real0 > (real1 + (U32(value18 < value20) ? value18 : real3))) goto done2;
    if ((value21 + load<F32>(arg2, 40)) < value19) goto done2;
    value20 = load<F32>(value4, 20);
    value24 = value20 * 0.0f;
    value18 = load<F32>(value4, 4);
    value22 = load<F32>(value4, 12);
    value17 = value24 + ((value18 * 0.0f) + value22);
    store<F32>(value4, 12, value17);
    value23 = load<F32>(value4, 16);
    value26 = value23 * 0.0f;
    value21 = load<F32>(value4, 0);
    value27 = load<F32>(value4, 8);
    value19 = value26 + ((value21 * 0.0f) + value27);
    store<F32>(value4, 8, value19);
    value28 = value22 * 0.0f;
    value20 = value20 + ((value18 * value25) + value28);
    store<F32>(value4, 20, value20);
    real1 = value23;
    value23 = value27 * 0.0f;
    value22 = real1 + ((value21 * value25) + value23);
    store<F32>(value4, 16, value22);
    value18 = value24 + (value18 + value28);
    store<F32>(value4, 4, value18);
    value21 = value26 + (value21 + value23);
    store<F32>(value4, 0, value21);
    store<U64>(frame, 160, load<U64>(value4, 16));
    store<U64>(frame, 152, load<U64>(value4, 8));
    store<U64>(frame, 144, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value24 = value18 * 0.0f;
    value23 = value17 * 0.0f;
    store<F32>(value4, 20, (value20 + (value24 + value23)));
    value26 = value21 * 0.0f;
    value27 = value19 * 0.0f;
    store<F32>(value4, 16, (value22 + (value26 + value27)));
    value20 = value20 * 0.0f;
    store<F32>(value4, 12, (value20 + (value24 + value17)));
    value17 = value22 * 0.0f;
    store<F32>(value4, 8, (value17 + (value26 + value19)));
    store<F32>(value4, 4, (value20 + (value18 + value23)));
    store<F32>(value4, 0, (value17 + (value21 + value27)));
    paths401(value3, value4);
    store<U64>(value4, 16, load<U64>(frame, 160));
    store<U64>(value4, 8, load<U64>(frame, 152));
    store<U64>(value4, 0, load<U64>(frame, 144));
    store<U8>(value4, 48, 1u);
    value18 = load<F32>(frame, 96);
    value3 = load<U32>(arg2, 24);
    store<U8>(value3, 48, 1u);
    value22 = load<F32>(value3, 16);
    value24 = value22 * 0.0f;
    value17 = load<F32>(value3, 0);
    value21 = load<F32>(value3, 8);
    store<F32>(value3, 8, (value24 + ((value17 * 0.0f) + value21)));
    value23 = load<F32>(value3, 20);
    value26 = value23 * 0.0f;
    value19 = load<F32>(value3, 4);
    value20 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value26 + ((value19 * 0.0f) + value20)));
    value25 = -value25;
    store<F32>(value3, 16, (value22 + ((value17 * value25) - (value21 * value18))));
    store<F32>(value3, 0, (value24 + (value17 + (value21 * 0.0f))));
    store<F32>(value3, 4, (value26 + (value19 + (value20 * 0.0f))));
    store<F32>(value3, 20, (value23 + ((value19 * value25) - (value20 * value18))));
    value18 = load<F32>(arg1, 1588);
    value17 = load<F32>(frame, 96);
done2:;
    store<F32>(frame, 96, (value17 + value18));
    recordwriters1429((frame + 72u));
    value6 = load<U32>(frame, 100) + 1u;
    store<U32>(frame, 100, value6);
    value10 = value5 + (value6 * 40u);
    value3 = value10;
    word0 = value3;
    value7 = arg1 + 808u;
    value8 = arg1 + 788u;
    value21 = load<F32>(value10, 44);
    value18 = load<F32>(frame, 96);
    value5 = frame + 96u;
    value19 = load<F32>(arg2, 28);
    real0 = value19;
    switch ((load<U32>(arg1, 1540) - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        default: goto done11;
    }
done11:;
    value17 = load<F32>(value3, 40);
    real1 = 0.0f;
    goto done8;
done10:;
    real1 = load<F32>(frame, 132) * 0.5f;
    value17 = load<F32>(value3, 40);
    real1 = real1 - (value17 * 0.5f);
    goto done8;
done9:;
    real1 = load<F32>(frame, 132);
    value17 = load<F32>(value3, 40);
    real1 = real1 - value17;
done8:;
    value25 = real1;
    value20 = real1 + load<F32>(arg2, 44);
    real1 = value20;
    value22 = load<F32>(value3, 24);
    real3 = value22;
    if (real0 > (real1 + (U32(value17 < value22) ? value17 : real3))) goto done7;
    if ((value19 + load<F32>(arg2, 36)) < value20) goto done7;
    value17 = load<F32>(arg2, 32);
    real0 = value17;
    value19 = load<F32>(value3, 28);
    real1 = U32(value19 > value21) ? value21 : value19;
    value19 = load<F32>(arg2, 48) + value18;
    real2 = value19;
    if (real0 > (real1 + real2)) goto done7;
    if ((value17 + load<F32>(arg2, 40)) < value19) goto done7;
    arg2 = load<U32>(arg2, 24);
    value23 = load<F32>(arg2, 20);
    value27 = value23 * 0.0f;
    value19 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    value17 = value27 + ((value19 * 0.0f) + value20);
    store<F32>(arg2, 12, value17);
    value26 = load<F32>(arg2, 16);
    value28 = value26 * 0.0f;
    value22 = load<F32>(arg2, 0);
    value24 = load<F32>(arg2, 8);
    value21 = value28 + ((value22 * 0.0f) + value24);
    store<F32>(arg2, 8, value21);
    value23 = value23 + ((value19 * value25) + (value18 * value20));
    store<F32>(arg2, 20, value23);
    value26 = value26 + ((value22 * value25) + (value18 * value24));
    store<F32>(arg2, 16, value26);
    value18 = value27 + (value19 + (value20 * 0.0f));
    store<F32>(arg2, 4, value18);
    value19 = value28 + (value22 + (value24 * 0.0f));
    store<F32>(arg2, 0, value19);
    store<U64>(frame, 352, load<U64>(arg2, 16));
    store<U64>(frame, 344, load<U64>(arg2, 8));
    store<U64>(frame, 336, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value23 + ((value18 * 5.0f) + (value17 * 5.0f))));
    store<F32>(arg2, 16, (value26 + ((value19 * 5.0f) + (value21 * 5.0f))));
    value20 = value23 * 0.0f;
    store<F32>(arg2, 12, (value20 + ((value18 * 0.0f) + value17)));
    value22 = value26 * 0.0f;
    store<F32>(arg2, 8, (value22 + ((value19 * 0.0f) + value21)));
    store<F32>(arg2, 4, (value20 + (value18 + (value17 * 0.0f))));
    store<F32>(arg2, 0, (value22 + (value19 + (value21 * 0.0f))));
    value17 = load<F32>(arg1, 780);
    value18 = load<F32>(arg1, 776);
    clientstate::ensurediscovery();
    value9 = U32(load<U8>(arg1, 83));
    value5 = 0u;
    if (!clientstate::discoveryactive::get()) {
        if (value9 != 3u) goto done15;
        value6 = 444512u;
        value3 = 0u;
        if (U32(load<U8>(5650720u, 0)) != 2u) goto done15;
        goto done14;
    }
    value6 = 444512u;
    value3 = 1u;
    if (load<U8>((value9 + 5662360u), 0u)) goto done14;
    if (value9 != 3u) goto done15;
    value3 = 0u;
    if (U32(load<U8>(5650720u, 0)) == 2u) goto done14;
done15:;
    value6 = arg1 + 80u;
    value3 = 0u;
    value5 = 1u;
done14:;
    store<U8>(frame, 70, U32(load<U8>(value6, 2)));
    store<U16>(frame, 68, U32(load<U16>(value6, 0)));
    owners470(arg2, (arg1 + 88u), (frame + 68u), 3.0f, 3.0f, 0.0f, 0.0f, value18, value17, value5, 0u);
    savecanvas(load<U32>(arg2, 228));
    value6 = copymemory(((frame + 144u) | 4u), arg2, 184u);
    store<U8>(arg2, 48, 1u);
    value22 = load<F32>(arg2, 20);
    value19 = load<F32>(arg2, 4);
    value21 = (value17 * 0.5f) + 0.0f;
    value24 = value21 + 3.0f;
    value20 = load<F32>(arg2, 12);
    value23 = value22 + ((value19 * value24) + (value21 * value20));
    value22 = value22 * 0.0f;
    value26 = value22 + (value19 + (value20 * 0.0f));
    value27 = value26 * 0.0f;
    value22 = value22 + ((value19 * 0.0f) + value20);
    value28 = value22 * 0.0f;
    store<F32>(arg2, 20, (value23 + (value27 + value28)));
    value29 = load<F32>(arg2, 16);
    value19 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    value24 = value29 + ((value19 * value24) + (value21 * value20));
    value29 = value29 * 0.0f;
    value30 = value29 + (value19 + (value20 * 0.0f));
    value31 = value30 * 0.0f;
    value19 = value29 + ((value19 * 0.0f) + value20);
    value20 = value19 * 0.0f;
    store<F32>(arg2, 16, (value24 + (value31 + value20)));
    value23 = value23 * 0.0f;
    value17 = F32(((F64((U32(value17 < value18) ? value17 : value18))) * 0.6));
    store<F32>(arg2, 12, (value23 + (value27 + (value22 * value17))));
    value22 = value24 * 0.0f;
    store<F32>(arg2, 8, (value22 + (value31 + (value19 * value17))));
    store<F32>(arg2, 4, (value23 + ((value26 * value17) + value28)));
    store<F32>(arg2, 0, (value22 + ((value30 * value17) + value20)));
    store<U8>(frame, 66, 255u);
    store<U8>(frame, 138, 255u);
    store<U16>(frame, 136, 65535u);
    store<U16>(frame, 64, 65535u);
    setfillcolor(arg2, (frame + 64u));
    recordwriters1452(arg2);
    arg2 = copymemory(arg2, value6, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
    if (value3) {
        if (!load<U8>(6486448u, 0)) {
            store<U64>(6486440u, 0, 4724276010151166607ull);
            store<U32>(6486432u, 0, 16777215u);
            store<U8>(6486431u, 0, 0u);
            store<U8>(6486416u, 0, 0u);
            store<U8>(6486408u, 0, 0u);
            store<U8>(6486404u, 0, 0u);
            store<U8>(6486400u, 0, 0u);
            store<U16>(6486436u, 0, 0u);
            store<U8>(6486420u, 0, 0u);
            store<U8>(6486448u, 0, 1u);
        }
        if (load<U8>(6486456u, 0)) {
            value6 = load<U32>(6486452u, 0);
            goto done20;
        }
        buffers386((frame + 144u), 64424909815ull);
        word0 = 6486452u;
        if (!load<U8>(frame, 148)) {
            store<U32>(frame, 52, 400375u);
            store<U32>(frame, 48, 15u);
            recordwriters381(376503u, (frame + 48u));
            word1 = 0u;
            goto done22;
        }
        word1 = load<U32>(frame, 144);
    done22:;
        value6 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6486456u, 0, 1u);
    done20:;
        formatlabel((frame + 360u), value6, 0ull, 1u);
        value33 = load<U64>(frame, 360);
        value3 = U32(value33);
        word0 = load<U32>(6486424u, 0);
        value6 = load<U8>(6486431u, 0);
        value9 = S32(S8(value6)) < 0;
        value6 = value9 ? word0 : value6;
        word0 = value6;
        value11 = U32((value33 >> (32ull & 63)));
        if (word0 == value11) {
            if (!value6) goto done24;
            word0 = load<U32>(6486420u, 0);
            if (!(comparebytes((value9 ? word0 : 6486420u), value3, value6))) goto done24;
        }
        if (load<U8>(6486404u, 0)) {
            store<U8>(6486404u, 0, 0u);
        }
        if (load<U8>(6486416u, 0)) {
            store<U8>(6486416u, 0, 0u);
        }
        assigntextbytes(6486420u, value3, value11);
    done24:;
        value23 = paths389(6486400u);
        value26 = load<F32>(6486440u, 0);
        value17 = load<F32>(6486444u, 0);
        store<U64>(frame, 160, load<U64>(arg2, 16));
        store<U64>(frame, 152, load<U64>(arg2, 8));
        store<U64>(frame, 144, load<U64>(arg2, 0));
        store<U8>(arg2, 48, 1u);
        value27 = load<F32>(arg2, 16);
        value22 = value27 * 0.0f;
        value19 = load<F32>(arg2, 0);
        value20 = load<F32>(arg2, 8);
        store<F32>(arg2, 0, (value22 + (value19 + (value20 * 0.0f))));
        store<F32>(arg2, 8, (value22 + (value20 + (value19 * 0.0f))));
        value28 = load<F32>(arg2, 20);
        value29 = value28 * 0.0f;
        value22 = load<F32>(arg2, 4);
        value24 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value29 + (value22 + (value24 * 0.0f))));
        store<F32>(arg2, 12, (value29 + (value24 + (value22 * 0.0f))));
        value21 = F32((F64(value21) + ((F64((F32((F64(value17) * -1.4))))) * 0.5)));
        value20 = value20 * value21;
        word0 = arg2;
        real1 = value27;
        real2 = value19;
        decimal3 = F64((((value18 + 35.0f) * 0.5f) + 0.0f));
        real4 = value23;
        value18 = value17 * value26;
        value18 = value18 + value18;
        real5 = value18;
        if (__builtin_fabsf(real5) < 2147483648.0f) {
            word5 = __builtin_wasm_trunc_s_i32_f32(value18);
            goto done28;
        }
        word5 = 2147483648u;
    done28:;
        value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
        store<F32>(word0, 16, (real1 + ((real2 * value18) + value20)));
        store<F32>(arg2, 20, (value28 + ((value22 * value18) + (value24 * value21))));
        paths401(6486400u, arg2);
        goto done17;
    }
    value3 = arg1 + 720u;
    value23 = paths389(value3);
    value26 = load<F32>(arg1, 760);
    value17 = load<F32>(arg1, 764);
    store<U64>(frame, 160, load<U64>(arg2, 16));
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value27 = load<F32>(arg2, 16);
    value22 = value27 * 0.0f;
    value19 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value22 + (value19 + (value20 * 0.0f))));
    store<F32>(arg2, 8, (value22 + (value20 + (value19 * 0.0f))));
    value28 = load<F32>(arg2, 20);
    value29 = value28 * 0.0f;
    value22 = load<F32>(arg2, 4);
    value24 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value29 + (value22 + (value24 * 0.0f))));
    store<F32>(arg2, 12, (value29 + (value24 + (value22 * 0.0f))));
    value21 = F32((F64(value21) + ((F64((F32((F64(value17) * -1.4))))) * 0.5)));
    value20 = value20 * value21;
    word0 = arg2;
    real1 = value27;
    real2 = value19;
    decimal3 = F64((((value18 + 35.0f) * 0.5f) + 0.0f));
    real4 = value23;
    value18 = value17 * value26;
    value18 = value18 + value18;
    real5 = value18;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done30;
    }
    word5 = 2147483648u;
done30:;
    value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value18) + value20)));
    store<F32>(arg2, 20, (value28 + ((value22 * value18) + (value24 * value21))));
    paths401(value3, arg2);
done17:;
    store<U64>(arg2, 16, load<U64>(frame, 160));
    store<U64>(arg2, 8, load<U64>(frame, 152));
    store<U64>(arg2, 0, load<U64>(frame, 144));
    store<U8>(arg2, 48, 1u);
    if (!value5) goto done32;
    word0 = load<U32>(arg1, 536);
    if (word0 != load<U32>(5438104u, 0)) goto done32;
    if (!load<U8>(arg1, 528)) {
        if (!load<U32>(arg1, 600)) goto done32;
    }
    if (!load<U8>(clientmem::worldactive, 0)) goto done32;
    if (!load<U8>(5662554u, 0)) goto done32;
    value3 = load<U32>(5441732u, 0);
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done32;
    if (load<U8>(5662363u, 0)) goto done32;
    if (load<U8>(5650721u, 0)) goto done32;
    if (U32(load<U8>(5650720u, 0)) == 1u) goto done32;
    store<U8>(5650720u, 0, 2u);
    localization1233((value3 + 24900u));
done32:;
    store<U64>(arg2, 0, load<U64>(frame, 336));
    store<U64>(arg2, 16, load<U64>(frame, 352));
    store<U64>(arg2, 8, load<U64>(frame, 344));
    store<U8>(arg2, 48, 1u);
    value5 = load<U32>(frame, 92);
    value18 = load<F32>(value5, 0);
    word0 = load<U32>(frame, 88);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value22 = load<F32>(arg2, 16);
    value24 = value22 * 0.0f;
    value17 = load<F32>(arg2, 0);
    value21 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value24 + ((value17 * 0.0f) + value21)));
    value23 = load<F32>(arg2, 20);
    value26 = value23 * 0.0f;
    value19 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value26 + ((value19 * 0.0f) + value20)));
    value25 = -value25;
    store<F32>(arg2, 16, (value22 + ((value17 * value25) - (value21 * value18))));
    store<F32>(arg2, 0, (value24 + (value17 + (value21 * 0.0f))));
    store<F32>(arg2, 4, (value26 + (value19 + (value20 * 0.0f))));
    store<F32>(arg2, 20, (value23 + ((value19 * value25) - (value20 * value18))));
    value18 = load<F32>(value5, 0);
    value21 = load<F32>(value10, 44);
done7:;
    store<F32>(value5, 0, (value18 + value21));
    arg2 = frame + 72u;
    recordwriters1429(arg2);
    recordwriters1976(arg2, value8);
    recordwriters1429(arg2);
    recordwriters1976(arg2, value7);
    value10 = load<U32>(frame, 80);
    value3 = load<U32>(frame, 72);
    arg2 = load<U32>(value3, 0) + 1u;
    store<U32>(value3, 0, arg2);
    value7 = load<U32>(frame, 76);
    value12 = arg2 * 40u;
    value8 = value7 + value12;
    value11 = value7 + value12;
    value21 = load<F32>(value11, 44);
    value9 = load<U32>(frame, 92);
    value18 = load<F32>(value9, 0);
    value5 = load<U32>(frame, 88);
    value19 = load<F32>(value5, 28);
    real0 = value19;
    value6 = load<U32>(value10, 1532);
    switch ((value6 - 1u)) {
        case 0: goto done39;
        case 1: goto done38;
        default: goto done40;
    }
done40:;
    value17 = load<F32>(value8, 40);
    real1 = 0.0f;
    goto done37;
done39:;
    word1 = load<U32>(frame, 84);
    real1 = load<F32>(word1, 0) * 0.5f;
    value17 = load<F32>(value8, 40);
    real1 = real1 - (value17 * 0.5f);
    goto done37;
done38:;
    word1 = load<U32>(frame, 84);
    real1 = load<F32>(word1, 0);
    value17 = load<F32>(value8, 40);
    real1 = real1 - value17;
done37:;
    value25 = real1;
    value20 = real1 + load<F32>(value5, 44);
    real1 = value20;
    value22 = load<F32>(value8, 24);
    real3 = value22;
    if (real0 > (real1 + (U32(value17 < value22) ? value17 : real3))) goto done36;
    if ((value19 + load<F32>(value5, 36)) < value20) goto done36;
    value17 = load<F32>(value5, 32);
    real0 = value17;
    value19 = load<F32>(value8, 28);
    real1 = U32(value19 > value21) ? value21 : value19;
    value19 = load<F32>(value5, 48) + value18;
    real2 = value19;
    if (real0 > (real1 + real2)) goto done36;
    if ((value17 + load<F32>(value5, 40)) < value19) goto done36;
    arg2 = load<U32>(value5, 24);
    store<U8>(arg2, 48, 1u);
    value22 = load<F32>(arg2, 16);
    value17 = load<F32>(arg2, 0);
    value21 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value22 + ((value17 * value25) + (value18 * value21))));
    value24 = load<F32>(arg2, 20);
    value23 = value24 * 0.0f;
    value19 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value23 + ((value19 * 0.0f) + value20)));
    value22 = value22 * 0.0f;
    store<F32>(arg2, 8, (value22 + (value21 + (value17 * 0.0f))));
    store<F32>(arg2, 0, (value22 + (value17 + (value21 * 0.0f))));
    store<F32>(arg2, 20, (value24 + ((value19 * value25) + (value18 * value20))));
    store<F32>(arg2, 4, (value23 + (value19 + (value20 * 0.0f))));
    value18 = load<F32>(value9, 0);
    arg2 = load<U32>(value5, 24);
    store<U8>(arg2, 48, 1u);
    value20 = load<F32>(arg2, 16);
    value17 = load<F32>(arg2, 0);
    value22 = -value25;
    value21 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value20 + ((value17 * value22) - (value18 * value21))));
    value24 = load<F32>(arg2, 20);
    value23 = value24 * 0.0f;
    value25 = load<F32>(arg2, 4);
    value19 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value23 + ((value25 * 0.0f) + value19)));
    value20 = value20 * 0.0f;
    store<F32>(arg2, 8, (value20 + (value21 + (value17 * 0.0f))));
    store<F32>(arg2, 0, (value20 + (value17 + (value21 * 0.0f))));
    store<F32>(arg2, 20, (value24 + ((value25 * value22) - (value19 * value18))));
    store<F32>(arg2, 4, (value23 + (value25 + (value19 * 0.0f))));
    value6 = load<U32>(value10, 1532);
    arg2 = load<U32>(value3, 0);
    value18 = load<F32>(value9, 0);
    value21 = load<F32>(value11, 44);
done36:;
    value18 = value18 + value21;
    store<F32>(value9, 0, value18);
    word0 = value3;
    value3 = arg2 + 1u;
    store<U32>(word0, 0, value3);
    arg2 = value7 + (value3 * 40u);
    value12 = arg2;
    value21 = load<F32>(value12, 44);
    value19 = load<F32>(value5, 28);
    real0 = value19;
    switch ((value6 - 1u)) {
        case 0: goto done44;
        case 1: goto done43;
        default: goto done45;
    }
done45:;
    value17 = load<F32>(arg2, 40);
    real1 = 0.0f;
    goto done42;
done44:;
    word1 = load<U32>(frame, 84);
    real1 = load<F32>(word1, 0) * 0.5f;
    value17 = load<F32>(arg2, 40);
    real1 = real1 - (value17 * 0.5f);
    goto done42;
done43:;
    word1 = load<U32>(frame, 84);
    real1 = load<F32>(word1, 0);
    value17 = load<F32>(arg2, 40);
    real1 = real1 - value17;
done42:;
    value25 = real1;
    value20 = real1 + load<F32>(value5, 44);
    real1 = value20;
    value22 = load<F32>(arg2, 24);
    real3 = value22;
    if (real0 > (real1 + (U32(value17 < value22) ? value17 : real3))) goto done41;
    if ((value19 + load<F32>(value5, 36)) < value20) goto done41;
    value17 = load<F32>(value5, 32);
    real0 = value17;
    value19 = value18 + load<F32>(value5, 48);
    real1 = value19;
    value20 = load<F32>(arg2, 28);
    real3 = value20;
    if (real0 > (real1 + (U32(value20 > value21) ? value21 : real3))) goto done41;
    if ((value17 + load<F32>(value5, 40)) < value19) goto done41;
    arg2 = load<U32>(value5, 24);
    value23 = load<F32>(arg2, 20);
    value27 = value23 * 0.0f;
    value19 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    value17 = value27 + ((value19 * 0.0f) + value20);
    store<F32>(arg2, 12, value17);
    value26 = load<F32>(arg2, 16);
    value28 = value26 * 0.0f;
    value22 = load<F32>(arg2, 0);
    value24 = load<F32>(arg2, 8);
    value21 = value28 + ((value22 * 0.0f) + value24);
    store<F32>(arg2, 8, value21);
    value23 = value23 + ((value19 * value25) + (value18 * value20));
    store<F32>(arg2, 20, value23);
    value26 = value26 + ((value22 * value25) + (value18 * value24));
    store<F32>(arg2, 16, value26);
    value18 = value27 + (value19 + (value20 * 0.0f));
    store<F32>(arg2, 4, value18);
    value19 = value28 + (value22 + (value24 * 0.0f));
    store<F32>(arg2, 0, value19);
    store<U64>(frame, 352, load<U64>(arg2, 16));
    store<U64>(frame, 344, load<U64>(arg2, 8));
    store<U64>(frame, 336, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value23 + ((value18 * 5.0f) + (value17 * 5.0f))));
    store<F32>(arg2, 16, (value26 + ((value19 * 5.0f) + (value21 * 5.0f))));
    value20 = value23 * 0.0f;
    store<F32>(arg2, 12, (value20 + ((value18 * 0.0f) + value17)));
    value22 = value26 * 0.0f;
    store<F32>(arg2, 8, (value22 + ((value19 * 0.0f) + value21)));
    store<F32>(arg2, 4, (value20 + (value18 + (value17 * 0.0f))));
    store<F32>(arg2, 0, (value22 + (value19 + (value21 * 0.0f))));
    value18 = load<F32>((arg1 + 1532u), 0u);
    value17 = load<F32>((arg1 + 1528u), 0u);
    if (load<U8>(5402656u, 0)) {
        value3 = U32(load<U8>(5402655u, 0));
        goto done46;
    }
    value3 = browserint(4616670u, 4601969u, 0u);
    store<U8>(5402656u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5402655u, 0, value3);
done46:;
    value14 = arg1 + 848u;
    if (!(value3 & 255u)) goto done51;
    if (load<U8>(4663825u, 0)) goto done51;
    if (!load<U8>(5662554u, 0)) goto done51;
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done51;
    if (load<U32>(5662388u, 0) < 50u) goto done51;
    if (!(!load<U8>(5662363u, 0))) {
    done51:;
        value32 = 10000.0;
        if (!load<U8>(6245296u, 0)) goto done49;
        store<U8>(6245296u, 0, 0u);
        goto done49;
    }
    if (load<U8>(6245296u, 0)) goto done54;
    store<F64>(6245288u, 0, clockms());
    if (load<U8>(6245296u, 0)) goto done54;
    store<U8>(6245296u, 0, 1u);
done54:;
    time_ms = clockms();
    value32 = (load<F64>(6245288u, 0) - time_ms) + 10000.0;
    if (!U32(value32 <= 0.0)) goto done49;
    if (load<U8>(6486464u, 0)) {
        value3 = load<U32>(6486460u, 0);
        goto done55;
    }
    buffers386((frame + 144u), 124554432736ull);
    word0 = 6486460u;
    if (!load<U8>(frame, 148)) {
        store<U32>(frame, 36, 381152u);
        store<U32>(frame, 32, 29u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done57;
    }
    word1 = load<U32>(frame, 144);
done57:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6486464u, 0, 1u);
done55:;
    value7 = 1u;
    formatlabel((frame + 360u), value3, 0ull, 1u);
    value8 = arg1 + 1500u;
    value33 = load<U64>(frame, 360);
    value11 = U32(value33);
    word0 = load<U32>((arg1 + 1504u), 0u);
    value3 = load<U8>(arg1, 1511);
    value15 = S32(S8(value3)) < 0;
    value13 = value15 ? word0 : value3;
    word0 = value13;
    value16 = U32((value33 >> (32ull & 63)));
    if (word0 == value16) {
        value10 = 90u;
        value6 = 159u;
        value3 = 219u;
        if (!value13) goto done48;
        word0 = load<U32>(value8, 0);
        if (!(comparebytes((value15 ? word0 : value8), value11, value13))) goto done48;
    }
    if (load<U8>((arg1 + 1484u), 0u)) {
        store<U8>(arg1, 1484, 0u);
    }
    if (load<U8>((arg1 + 1496u), 0u)) {
        store<U8>(arg1, 1496, 0u);
    }
    assigntextbytes(value8, value11, value16);
    value10 = 90u;
    value6 = 159u;
    value3 = 219u;
    goto done48;
done49:;
    if (load<U8>(6486472u, 0)) {
        value3 = load<U32>(6486468u, 0);
        goto done62;
    }
    buffers386((frame + 144u), 128849434583ull);
    word0 = 6486468u;
    if (!load<U8>(frame, 148)) {
        store<U32>(frame, 20, 415703u);
        store<U32>(frame, 16, 30u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done64;
    }
    word1 = load<U32>(frame, 144);
done64:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6486472u, 0, 1u);
done62:;
    store<U8>(frame, 152, 3u);
    word0 = frame;
    roundedup = __builtin_ceil((value32 / 1000.0));
    if (__builtin_fabs(roundedup) < 2147483648.0) {
        word1 = __builtin_wasm_trunc_s_i32_f64(roundedup);
        goto done66;
    }
    word1 = 2147483648u;
done66:;
    store<U32>(word0, 144, word1);
    formatlabel((frame + 360u), value3, ((U64((frame + 144u))) | 4294967296ull), 1u);
    value3 = arg1 + 1500u;
    value33 = load<U64>(frame, 360);
    value6 = U32(value33);
    word0 = load<U32>((arg1 + 1504u), 0u);
    value7 = load<U8>(arg1, 1511);
    value8 = S32(S8(value7)) < 0;
    value7 = value8 ? word0 : value7;
    word0 = value7;
    value10 = U32((value33 >> (32ull & 63)));
    if (word0 == value10) {
        if (!value7) goto done68;
        word0 = load<U32>(value3, 0);
        if (!(comparebytes((value8 ? word0 : value3), value6, value7))) goto done68;
    }
    if (load<U8>((arg1 + 1484u), 0u)) {
        store<U8>(arg1, 1484, 0u);
    }
    if (load<U8>((arg1 + 1496u), 0u)) {
        store<U8>(arg1, 1496, 0u);
    }
    assigntextbytes(value3, value6, value10);
done68:;
    value3 = 119u;
    value7 = 0u;
    value6 = 119u;
    value10 = 119u;
done48:;
    store<U8>(frame, 14, value3);
    store<U8>(frame, 145, value6);
    store<U8>(frame, 144, value10);
    store<U8>(frame, 146, value3);
    store<U16>(frame, 12, U32(load<U16>(frame, 144)));
    owners470(arg2, value14, (frame + 12u), 3.0f, 3.0f, 0.0f, 0.0f, value17, value18, value7, 0u);
    value3 = arg1 + 1480u;
    value23 = paths389(value3);
    value26 = load<F32>((arg1 + 1520u), 0u);
    value21 = load<F32>((arg1 + 1524u), 0u);
    store<U64>(frame, 160, load<U64>(arg2, 16));
    store<U64>(frame, 152, load<U64>(arg2, 8));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value27 = load<F32>(arg2, 16);
    value22 = value27 * 0.0f;
    value19 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value22 + (value19 + (value20 * 0.0f))));
    store<F32>(arg2, 8, (value22 + (value20 + (value19 * 0.0f))));
    value28 = load<F32>(arg2, 20);
    value29 = value28 * 0.0f;
    value22 = load<F32>(arg2, 4);
    value24 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value29 + (value22 + (value24 * 0.0f))));
    store<F32>(arg2, 12, (value29 + (value24 + (value22 * 0.0f))));
    value18 = F32(((F64(((value18 * 0.5f) + 0.0f))) + ((F64((F32((F64(value21) * -1.4))))) * 0.5)));
    value20 = value20 * value18;
    word0 = arg2;
    real1 = value27;
    real2 = value19;
    decimal3 = F64(((value17 * 0.5f) + 0.0f));
    real4 = value23;
    value17 = value21 * value26;
    value17 = value17 + value17;
    real5 = value17;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value17);
        goto done72;
    }
    word5 = 2147483648u;
done72:;
    value17 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value17) + value20)));
    store<F32>(arg2, 20, (value28 + ((value22 * value17) + (value24 * value18))));
    paths401(value3, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 160));
    store<U64>(arg2, 8, load<U64>(frame, 152));
    store<U64>(arg2, 0, load<U64>(frame, 144));
    store<U8>(arg2, 48, 1u);
    if (!value7) goto done74;
    word0 = load<U32>((arg1 + 1296u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done74;
    if (!U32(load<U8>((arg1 + 1288u), 0u))) {
        if (!(load<U32>((arg1 + 1360u), 0u))) goto done74;
    }
    store<U8>(4663825u, 0, 1u);
done74:;
    store<U64>(arg2, 0, load<U64>(frame, 336));
    store<U64>(arg2, 16, load<U64>(frame, 352));
    store<U64>(arg2, 8, load<U64>(frame, 344));
    store<U8>(arg2, 48, 1u);
    value18 = load<F32>(value9, 0);
    arg1 = load<U32>(value5, 24);
    store<U8>(arg1, 48, 1u);
    value20 = load<F32>(arg1, 16);
    value17 = load<F32>(arg1, 0);
    value22 = -value25;
    value21 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value20 + ((value17 * value22) - (value18 * value21))));
    value24 = load<F32>(arg1, 20);
    value23 = value24 * 0.0f;
    value25 = load<F32>(arg1, 4);
    value19 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value23 + ((value25 * 0.0f) + value19)));
    value20 = value20 * 0.0f;
    store<F32>(arg1, 8, (value20 + (value21 + (value17 * 0.0f))));
    store<F32>(arg1, 0, (value20 + (value17 + (value21 * 0.0f))));
    store<F32>(arg1, 20, (value24 + ((value25 * value22) - (value19 * value18))));
    store<F32>(arg1, 4, (value23 + (value25 + (value19 * 0.0f))));
    value18 = load<F32>(value9, 0);
    value21 = load<F32>(value12, 44);
done41:;
    store<F32>(value9, 0, (value18 + value21));
    store<U64>(value4, 16, load<U64>(frame, 120));
    store<U64>(value4, 8, load<U64>(frame, 112));
    store<U64>(value4, 0, load<U64>(frame, 104));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 368);
}

// 原函式 3662
void localization3662(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 allocatedblock;
    U32 value9 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 allocatedblock2;
    U32 word1, word2;
    frame = clientmem::pushframe(48);
    if (load<U32>(arg3, 0) != 3u) {
        if (load<U8>(6262944u, 0)) {
            arg3 = load<U32>(6262940u, 0);
            goto done5;
        }
        buffers386((frame + 16u), 158914162576ull);
        word0 = 6262940u;
        if (!load<U8>(frame, 20)) {
            store<U32>(frame, 4, 372624u);
            store<U32>(frame, 0, 37u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done7;
        }
        word1 = load<U32>(frame, 16);
    done7:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6262944u, 0, 1u);
    done5:;
        formatlabel((frame + 40u), arg3, 0ull, 1u);
        buffers521(load<U64>(frame, 40), 443314u);
        goto done3;
    }
    value4 = load<U32>(arg3, 8);
    arg2 = load<U32>(value4, 12);
    if (arg2 >= 4294967280u) goto done2;
    value5 = load<U32>((arg1 - 25347u), 0u);
    value4 = load<U32>(value4, 8);
    if (arg2 >= 11u) {
        value6 = (arg2 + 16u) & 4294967280u;
        arg1 = newblock(value6);
        store<U32>(frame, 24, (value6 | 2147483648u));
        store<U32>(frame, 16, arg1);
        store<U32>(frame, 20, arg2);
        goto done10;
    }
    store<U8>(frame, 27, arg2);
    arg1 = frame + 16u;
    if (arg2) {
    done10:;
        word0 = copymemory(arg1, value4, arg2);
    }
    store<U8>((arg1 + arg2), 0u, 0u);
    arg1 = load<U32>(arg3, 8);
    arg3 = load<U32>(arg1, 20);
    word0 = arg3;
    if (word0 >= 4294967280u) goto done2;
    arg2 = frame + 28u;
    value4 = load<U32>(arg1, 16);
    if (arg3 >= 11u) {
        value6 = (arg3 + 16u) & 4294967280u;
        arg1 = newblock(value6);
        store<U32>(frame, 36, (value6 | 2147483648u));
        store<U32>(frame, 32, arg3);
        store<U32>(frame, 28, arg1);
        goto done13;
    }
    store<U8>(frame, 39, arg3);
    arg1 = arg2;
    if (arg3) {
    done13:;
        word0 = copymemory(arg1, value4, arg3);
    }
    store<U8>((arg1 + arg3), 0u, 0u);
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    arg1 = allocblock(64u);
    store<U32>(allocatedblock, 24, arg1);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(arg1, 0, 69u);
    store<U32>(allocatedblock, 16, 1u);
    value7 = allocatedblock + 12u;
    word1 = load<U32>(frame, 16);
    arg1 = load<U8>(frame, 27);
    arg3 = S32(S8(arg1)) < 0;
    word2 = load<U32>(frame, 20);
    owners544(value7, (arg3 ? word1 : (frame + 16u)), (arg3 ? word2 : arg1));
    word1 = load<U32>(frame, 28);
    word2 = arg2;
    arg1 = load<U8>(frame, 39);
    arg2 = S32(S8(arg1)) < 0;
    word1 = arg2 ? word1 : word2;
    word2 = load<U32>(frame, 32);
    owners544(value7, word1, (arg2 ? word2 : arg1));
    value11 = load<U32>(value5, 1420);
    store<U32>(value5, 1420, (value11 + 1u));
    arg1 = load<U32>((value5 + 1412u), 0u);
    word0 = arg1;
    value12 = load<U32>(value5, 1408);
    value8 = value12 + 1u;
    word1 = value8;
    if (word0 < word1) {
        arg3 = arg1 ? (arg1 << 1) : 4u;
        do {
            arg1 = arg3;
            arg3 = arg1 << 1;
        } while (arg1 < value8);
        value9 = load<U32>((value5 + 1416u), 0u);
        allocatedblock2 = allocblock((arg1 << 4));
        value13 = load<U32>(value5, 1408);
        if (value13) {
            arg3 = 0u;
            do {
                arg2 = arg3 << 4;
                value6 = allocatedblock2 + arg2;
                arg2 = arg2 + value9;
                store<U32>(value6, 0, load<U32>(arg2, 0));
                store<U32>(value6, 4, load<U32>(arg2, 4));
                store<U32>(value6, 8, load<U32>(arg2, 8));
                store<U64>(arg2, 4, 0ull);
                store<U8>(value6, 12, U32(load<U8>(arg2, 12)));
                ++arg3;
                word0 = arg3;
            } while (word0 != value13);
        }
        freeblock(value9);
        store<U32>(value5, 1416, allocatedblock2);
        store<U32>(value5, 1412, arg1);
    }
    arg1 = (load<U32>((value5 + 1416u), 0u)) + (value12 << 4);
    store<U32>(arg1, 4, value7);
    store<U32>(arg1, 0, value11);
    store<U8>(arg1, 12, 1u);
    store<U32>(arg1, 8, allocatedblock);
    store<U32>(value5, 1408, value8);
    textview{frame, 28}.release();
    textview{frame, 16}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3710
void localization3710(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, word0;
    U32 word1, word2, word3, word4, word5, word6;
    U32 word7, word8, word9, word10, word11, word12;
    U32 word13;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    F32 value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0, real1;
    F32 real2, real3, real4, real0;
    F64 value48 = 0, value49 = 0;
    U64 value50 = 0;
    frame = clientmem::pushframe(2528);
    value7 = load<U32>(arg2, 24);
    value3 = value7;
    store<U64>(frame, 144, load<U64>(value3, 16));
    store<U64>(frame, 136, load<U64>(value7, 8));
    store<U64>(frame, 128, load<U64>(value7, 0));
    store<U8>(value7, 48, 1u);
    value26 = load<F32>(value3, 16);
    value25 = load<F32>(value7, 0);
    value27 = load<F32>(value7, 8);
    store<F32>(value3, 16, (value26 + ((value25 * 10.0f) + (value27 * 10.0f))));
    value26 = value26 * 0.0f;
    store<F32>(value7, 8, (value26 + (value27 + (value25 * 0.0f))));
    store<F32>(value7, 0, (value26 + (value25 + (value27 * 0.0f))));
    value26 = load<F32>(value7, 20);
    value29 = value26 * 0.0f;
    value25 = load<F32>(value7, 4);
    value27 = load<F32>(value7, 12);
    store<F32>(value7, 4, (value29 + (value25 + (value27 * 0.0f))));
    store<F32>(value7, 12, (value29 + (value27 + (value25 * 0.0f))));
    store<F32>(value7, 20, (value26 + ((value25 * 10.0f) + (value27 * 10.0f))));
    store<U64>(frame, 120, load<U64>(arg2, 56));
    store<U64>(frame, 112, load<U64>(arg2, 48));
    store<U64>(frame, 104, load<U64>(arg2, 40));
    store<U64>(frame, 96, load<U64>(arg2, 32));
    store<U64>(frame, 88, load<U64>(arg2, 24));
    store<U64>(frame, 80, load<U64>(arg2, 16));
    store<U64>(frame, 72, load<U64>(arg2, 8));
    store<U64>(frame, 64, load<U64>(arg2, 0));
    value25 = load<F32>(arg2, 8);
    value27 = load<F32>(arg2, 12);
    value26 = load<F32>(arg2, 0);
    real1 = load<F32>(arg2, 4) + -20.0f;
    value29 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 120, value29);
    value26 = __builtin_wasm_max_f32((value26 + -20.0f), 0.0f);
    store<F32>(frame, 116, value26);
    store<F32>(frame, 72, (__builtin_wasm_max_f32((value25 + -20.0f), 0.0f)));
    store<F32>(frame, 76, (__builtin_wasm_max_f32((value27 + -20.0f), 0.0f)));
    store<F32>(frame, 68, value29);
    store<F32>(frame, 64, value26);
    store<F32>(frame, 108, (load<F32>(frame, 108) + 10.0f));
    store<F32>(frame, 112, (load<F32>(frame, 112) + 10.0f));
    value6 = load<U32>(frame, 88);
    recordwriters2034((frame + 1832u), (arg1 + 16u), (frame + 64u));
    real4 = load<F32>((arg1 + 3784u), 0u);
    owners418((frame + 344u), value6, 0.0f, 0.0f, real4, (load<F32>((arg1 + 3788u), 0u)));
    value25 = load<F32>((arg1 + 3812u), 0u);
    value27 = load<F32>((arg1 + 3808u), 0u);
    value26 = load<F32>((arg1 + 3848u), 0u);
    real0 = value26;
    if (!U32(real0 >= 0.0f)) goto done2;
    value29 = value26 * load<F32>(arg1, 3784);
    arg2 = load<U32>((arg1 + 3820u), 0u);
    value27 = U32(arg2 < 2u) ? (U32(value27 > value29) ? value29 : value27) : value27;
    switch (arg2) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done3;
        default: goto done2;
    }
done3:;
    value26 = value26 * load<F32>(arg1, 3788);
    value25 = U32(value25 > value26) ? value26 : value25;
done2:;
    value48 = load<F64>(frame, 80);
    arg2 = frame + 1832u;
    real4 = load<F32>(arg1, 3768);
    owners418(arg2, value6, 0.0f, 0.0f, real4, (load<F32>((arg1 + 3772u), 0u)));
    value17 = arg1 + 3856u;
    value8 = arg1 + 3820u;
    browserhooks641(value17, value48, arg2, value27, value25, (frame + 344u), value8);
    if (!U32(load<U8>((frame + 2260u), 0u))) goto done4;
    arg2 = load<U32>(frame, 2256);
    word0 = arg2;
    if (word0 == 4294967295u) goto done4;
    releasepathid(arg2);
    store<U32>(frame, 2256, 4294967295u);
done4:;
    if (!U32(load<U8>((frame + 2252u), 0u))) goto done5;
    arg2 = load<U32>((frame + 2244u), 0u);
    word0 = arg2;
    if (!word0) goto done5;
    value3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value3 - 1u));
    if (value3 != 1u) goto done5;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done5:;
    if (!(U32(load<U8>((frame + 2220u), 0u)) & 1u)) goto done6;
    arg2 = load<U32>((frame + 2212u), 0u);
    word0 = arg2;
    if (!word0) goto done6;
    freeblock(arg2);
done6:;
    if (!(U32(load<U8>((frame + 2144u), 0u)) & 1u)) goto done7;
    arg2 = load<U32>((frame + 2136u), 0u);
    word0 = arg2;
    if (!word0) goto done7;
    freeblock(arg2);
done7:;
    if (!(U32(load<U8>((frame + 2100u), 0u)) & 1u)) goto done8;
    arg2 = load<U32>((frame + 2092u), 0u);
    word0 = arg2;
    if (!word0) goto done8;
    freeblock(arg2);
done8:;
    savecanvas(load<U32>(value6, 228));
    value18 = copymemory(((frame + 152u) | 4u), value6, 184u);
    beginpath(load<U32>(value6, 228));
    value25 = load<F32>(arg1, 3772);
    value27 = load<F32>(arg1, 3768);
    applytransform(value6);
    rectpath(load<U32>(value6, 228), 0.0f, 0.0f, value27, value25);
    clippath(load<U32>(value6, 228));
    value49 = load<F64>(frame, 80);
    store<U8>(frame, 1636, 0u);
    store<U8>(frame, 1208, 0u);
    if (load<U8>(5440140u, 0)) {
        store<U8>((frame + 1614u), 0u, 0u);
        store<U32>((frame + 1584u), 0u, (frame + 1520u));
        store<U32>((frame + 1508u), 0u, (frame + 1476u));
        store<U64>((frame + 1588u), 0u, 137438953472ull);
        store<U64>((frame + 1512u), 0u, 274877906944ull);
        store<U8>((frame + 1632u), 0u, 0u);
        arg2 = frame + 1624u;
        store<U8>(arg2, 0, 0u);
        store<U16>(frame, 1612, 0u);
        store<U32>(frame, 1608, 4294967295u);
        store<U16>(frame, 1596, 0u);
        store<U64>(frame, 1468, 274877906944ull);
        store<U8>(frame, 1628, 0u);
        store<U8>(frame, 1616, 0u);
        store<U64>(frame, 1600, 4ull);
        value3 = frame + 1208u;
        store<U32>(frame, 1464, value3);
        value4 = browserhooks546(value3, 5439712u);
        arg2 = load<U8>(arg2, 0);
        word0 = arg2;
        if (word0 == U32(load<U8>(5440128u, 0))) {
            if (!arg2) goto done10;
            value3 = load<U32>(5440120u, 0);
            if (value3) {
                store<U32>(value3, 0, (load<U32>(value3, 0) + 1u));
            }
            arg2 = load<U32>(frame, 1616);
            store<U32>(frame, 1616, value3);
            if (!arg2) goto done13;
            value3 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (value3 - 1u));
            if (value3 != 1u) goto done13;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done13:;
            store<U16>(value4, 412, U32(load<U16>(5440124u, 0)));
            goto done10;
        }
        if (arg2) {
            arg2 = load<U32>(frame, 1616);
            word0 = arg2;
            if (!word0) goto done15;
            value3 = load<U32>(arg2, 0);
            store<U32>(arg2, 0, (value3 - 1u));
            if (value3 != 1u) goto done15;
            indirect371((arg2 + 4u));
            freeblock(arg2);
        done15:;
            store<U8>(frame, 1624, 0u);
            goto done10;
        }
        arg2 = load<U32>(5440120u, 0);
        if (arg2) {
            store<U32>(arg2, 0, (load<U32>(arg2, 0) + 1u));
        }
        store<U32>(frame, 1616, arg2);
        store<U16>(value4, 412, U32(load<U16>(5440124u, 0)));
        store<U8>(frame, 1624, 1u);
    done10:;
        store<U8>(frame, 1636, 1u);
    }
    store<U8>((frame + 1182u), 0u, 0u);
    store<U32>((frame + 1152u), 0u, (frame + 1088u));
    store<U32>((frame + 1076u), 0u, (frame + 1044u));
    store<U64>((frame + 1156u), 0u, 137438953472ull);
    store<U64>((frame + 1080u), 0u, 274877906944ull);
    store<U8>((frame + 1200u), 0u, 0u);
    arg2 = frame + 1192u;
    store<U8>(arg2, 0, 0u);
    store<U16>(frame, 1180, 0u);
    store<U32>(frame, 1176, 4294967295u);
    store<U16>(frame, 1164, 0u);
    store<U64>(frame, 1036, 274877906944ull);
    store<U8>(frame, 1196, 0u);
    store<U8>(frame, 1184, 0u);
    store<U64>(frame, 1168, 4ull);
    value3 = frame + 776u;
    store<U32>(frame, 1032, value3);
    value27 = load<F32>((arg1 + 4544u), 0u);
    value25 = load<F32>((arg1 + 4536u), 0u);
    value26 = load<F32>((arg1 + 4540u), 0u);
    store<F32>(frame, 1844, (value26 + (load<F32>((arg1 + 4548u), 0u))));
    store<F32>(frame, 1840, (value25 + value27));
    store<F32>(frame, 1836, value26);
    store<F32>(frame, 1832, value25);
    value3 = recordwriters519(value3, (frame + 1832u), 0u, 0u);
    if (load<U8>(arg2, 0)) {
        arg2 = load<U32>(frame, 1184);
        word0 = arg2;
        if (!word0) goto done18;
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, (value4 - 1u));
        if (value4 != 1u) goto done18;
        indirect371((arg2 + 4u));
        freeblock(arg2);
    done18:;
        store<U8>(frame, 1192, 0u);
    }
    if (load<U8>(frame, 1200)) {
        arg2 = load<U32>(frame, 1196);
        word0 = arg2;
        if (word0 != 4294967295u) {
            releasepathid(arg2);
            store<U32>(frame, 1196, 4294967295u);
        }
        store<U8>(frame, 1200, 0u);
    }
    owners640(value3);
    store<U64>(value6, 16, 0ull);
    store<U64>(value6, 8, 4575657221408423936ull);
    store<U64>(value6, 0, 1065353216ull);
    arg2 = arg1 + 4560u;
    value25 = load<F32>(arg2, 0);
    value3 = arg1 + 4564u;
    value27 = load<F32>(value3, 0);
    value26 = load<F32>(arg1, 4536);
    value29 = load<F32>(arg1, 4540);
    store<U64>(value6, 8, 4575657221408423936ull);
    store<U64>(value6, 0, 1065353216ull);
    value26 = value26 - value25;
    value27 = value29 - value27;
    value25 = ((value26 * 0.0f) + value27) + 0.0f;
    store<F32>(value6, 20, value25);
    value27 = (value26 + (value27 * 0.0f)) + 0.0f;
    store<F32>(value6, 16, value27);
    value4 = arg1 + 4576u;
    value26 = load<F32>(value4, 0);
    store<U8>(value6, 48, 1u);
    store<F32>(value6, 20, value25);
    store<F32>(value6, 16, value27);
    value25 = value25 * 0.0f;
    value29 = value26 + 0.0f;
    store<F32>(value6, 12, (value25 + value29));
    value27 = value27 * 0.0f;
    store<F32>(value6, 0, (value27 + value29));
    real1 = value27;
    value27 = (value26 * 0.0f) + 0.0f;
    store<F32>(value6, 8, (real1 + value27));
    store<F32>(value6, 4, (value25 + value27));
    store<U64>((frame + 1696u), 0u, load<U64>(frame, 120));
    store<U64>((frame + 1688u), 0u, load<U64>(frame, 112));
    value13 = frame + 1680u;
    store<U64>(value13, 0, load<U64>(frame, 104));
    value5 = frame + 1672u;
    store<U64>(value5, 0, load<U64>(frame, 96));
    store<U64>((frame + 1664u), 0u, load<U64>(frame, 88));
    store<U64>((frame + 1656u), 0u, load<U64>(frame, 80));
    store<U64>((frame + 1648u), 0u, load<U64>(frame, 72));
    store<U64>(frame, 1640, load<U64>(frame, 64));
    value27 = load<F32>(arg2, 0);
    value26 = load<F32>(arg1, 4548);
    value29 = load<F32>(arg1, 4544);
    real1 = load<F32>(value3, 0);
    value25 = load<F32>(value4, 0);
    store<F32>(value5, 0, (real1 / value25));
    store<F32>((frame + 1676u), 0u, (value29 / value25));
    store<F32>(value13, 0, (value26 / value25));
    store<U64>(frame, 1684, 0ull);
    store<F32>(frame, 1668, (value27 / value25));
    arg2 = arg1 + 24u;
    value26 = __builtin_inff();
    value29 = __builtin_inff();
    value27 = __builtin_inff();
    value25 = __builtin_inff();
    value31 = load<F32>(arg1, 3848);
    real0 = value31;
    if (!U32(real0 >= 0.0f)) goto done21;
    value3 = load<U32>(value8, 0);
    if (value3 <= 1u) {
        real1 = load<F32>(frame, 72);
        real2 = load<F32>((arg1 + 4500u), 0u);
        value25 = (load<F32>((arg1 + 4492u), 0u)) * 0.5f;
        value25 = real2 + (value25 + (value25 + (load<F32>((arg1 + 4496u), 0u))));
        value29 = value31 * (real1 - value25);
        value25 = value31 * (load<F32>(frame, 64) - value25);
    }
    switch (value3) {
        case 0: goto done23;
        case 1: goto done21;
        case 2: goto done23;
        default: goto done21;
    }
done23:;
    real1 = load<F32>(frame, 76);
    real2 = load<F32>((arg1 + 4500u), 0u);
    value27 = (load<F32>((arg1 + 4492u), 0u)) * 0.5f;
    value27 = real2 + (value27 + (value27 + (load<F32>((arg1 + 4496u), 0u))));
    value26 = value31 * (real1 - value27);
    value27 = value31 * (load<F32>(frame, 68) - value27);
done21:;
    store<F32>(frame, 1696, value27);
    store<F32>(frame, 1692, value25);
    store<F32>(frame, 1652, value26);
    store<F32>(frame, 1648, value29);
    store<F32>(frame, 1644, value27);
    store<F32>(frame, 1640, value25);
    value3 = frame + 1640u;
    localization2033((frame + 1832u), arg2, value3);
    value8 = arg1 + 3296u;
    store<F32>(frame, 1764, load<F32>(value8, 0));
    value13 = load<U32>(frame, 1664);
    store<U64>((frame + 1744u), 0u, load<U64>(value13, 8));
    store<U64>((frame + 1752u), 0u, load<U64>(value13, 16));
    store<U64>(frame, 1736, load<U64>(value13, 0));
    store<U32>(frame, 1732, 4294967295u);
    store<U32>(frame, 1728, 0u);
    store<U32>(frame, 1712, arg2);
    store<U32>(frame, 1708, value8);
    store<U32>(frame, 1724, (frame + 1728u));
    store<U32>(frame, 1720, value3);
    store<U32>(frame, 1716, (frame + 1764u));
    store<U32>(frame, 1704, (frame + 1732u));
    recordwriters1193((frame + 1704u), arg2);
    value3 = load<U32>(frame, 1732) + 1u;
    store<U32>(frame, 1732, value3);
    value3 = value8 + (value3 * 40u);
    arg2 = value3;
    word0 = arg2;
    value4 = arg1 + 132u;
    value5 = arg1 + 96u;
    value9 = arg1 + 60u;
    value25 = load<F32>(value3, 44);
    value27 = load<F32>(frame, 1728);
    value31 = load<F32>(frame, 1668);
    real0 = value31;
    switch (((load<U32>((arg1 + 3292u), 0u)) - 1u)) {
        case 0: goto done27;
        case 1: goto done26;
        default: goto done28;
    }
done28:;
    value29 = load<F32>(arg2, 40);
    real1 = 0.0f;
    goto done25;
done27:;
    real1 = load<F32>(frame, 1764) * 0.5f;
    value29 = load<F32>(arg2, 40);
    real1 = real1 - (value29 * 0.5f);
    goto done25;
done26:;
    real1 = load<F32>(frame, 1764);
    value29 = load<F32>(arg2, 40);
    real1 = real1 - value29;
done25:;
    value26 = real1;
    value28 = real1 + load<F32>(frame, 1684);
    real1 = value28;
    value32 = load<F32>(arg2, 24);
    real3 = value32;
    if (real0 > (real1 + (U32(value29 < value32) ? value29 : real3))) goto done24;
    if ((value31 + load<F32>(frame, 1676)) < value28) goto done24;
    value29 = load<F32>(frame, 1672);
    real0 = value29;
    value31 = load<F32>(arg2, 28);
    real1 = U32(value25 < value31) ? value25 : value31;
    value31 = load<F32>(frame, 1688) + value27;
    real2 = value31;
    if (real0 > (real1 + real2)) goto done24;
    if ((value29 + load<F32>(frame, 1680)) < value31) goto done24;
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value32 = load<F32>(arg2, 16);
    value25 = load<F32>(arg2, 0);
    value29 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value32 + ((value25 * value26) + (value27 * value29))));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value31 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value31 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value29 + (value25 * 0.0f))));
    store<F32>(arg2, 0, (value32 + (value25 + (value29 * 0.0f))));
    store<F32>(arg2, 20, (value30 + ((value31 * value26) + (value27 * value28))));
    store<F32>(arg2, 4, (value33 + (value31 + (value28 * 0.0f))));
    value25 = load<F32>(frame, 1728);
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value28 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value32 = -value26;
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value28 + ((value27 * value32) - (value25 * value26))));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value29 = load<F32>(arg2, 4);
    value31 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value29 * 0.0f) + value31)));
    value28 = value28 * 0.0f;
    store<F32>(arg2, 8, (value28 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value28 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value30 + ((value29 * value32) - (value31 * value25))));
    store<F32>(arg2, 4, (value33 + (value29 + (value31 * 0.0f))));
    value25 = load<F32>(value3, 44);
    value27 = load<F32>(frame, 1728);
done24:;
    store<F32>(frame, 1728, (value27 + value25));
    arg2 = frame + 1704u;
    recordwriters1193(arg2, value9);
    recordwriters1449(arg2);
    recordwriters1193(arg2, value5);
    recordwriters1449(arg2);
    recordwriters1193(arg2, value4);
    recordwriters1449(arg2);
    value4 = load<U32>(frame, 1732) + 1u;
    store<U32>(frame, 1732, value4);
    arg2 = value8 + (value4 * 40u);
    value3 = load<U32>(arg1, 3292);
    switch ((value3 - 1u)) {
        case 0: goto done31;
        case 1: goto done30;
        default: goto done32;
    }
done32:;
    value26 = load<F32>(arg2, 40);
    real0 = 0.0f;
    goto done29;
done31:;
    real0 = load<F32>(frame, 1764) * 0.5f;
    value26 = load<F32>(arg2, 40);
    real0 = real0 - (value26 * 0.5f);
    goto done29;
done30:;
    real0 = load<F32>(frame, 1764);
    value26 = load<F32>(arg2, 40);
    real0 = real0 - value26;
done29:;
    value31 = real0;
    value9 = frame + 1872u;
    store<U32>(value9, 0, (load<U32>((frame + 1680u), 0u)));
    value10 = frame + 1864u;
    store<U64>(value10, 0, (load<U64>((frame + 1672u), 0u)));
    value11 = frame + 1856u;
    store<U64>(value11, 0, (load<U64>((frame + 1664u), 0u)));
    value12 = frame + 1848u;
    store<U64>(value12, 0, (load<U64>((frame + 1656u), 0u)));
    value5 = frame + 1840u;
    store<U64>(value5, 0, (load<U64>((frame + 1648u), 0u)));
    store<U64>(frame, 1832, load<U64>(frame, 1640));
    store<U64>(value5, 0, load<U64>(arg2, 32));
    store<U64>(frame, 1832, load<U64>(arg2, 24));
    value15 = value8 + (value4 * 40u);
    value27 = load<F32>(value15, 44);
    value29 = load<F32>(arg2, 24);
    value28 = load<F32>(arg2, 28);
    value32 = load<F32>(frame, 1684);
    value30 = load<F32>(frame, 1688);
    arg2 = load<U32>(frame, 1700);
    value25 = load<F32>(frame, 1728);
    store<U64>((frame + 1776u), 0u, load<U64>(value5, 0));
    store<U64>((frame + 1784u), 0u, load<U64>(value12, 0));
    store<U64>((frame + 1792u), 0u, load<U64>(value11, 0));
    store<U64>((frame + 1800u), 0u, load<U64>(value10, 0));
    store<U32>((frame + 1808u), 0u, load<U32>(value9, 0));
    store<U64>(frame, 1768, load<U64>(frame, 1832));
    store<U32>(frame, 1828, arg2);
    value33 = U32(value27 < value28) ? value27 : value28;
    store<F32>(frame, 1824, value33);
    value28 = value30 + value25;
    store<F32>(frame, 1816, value28);
    value32 = value31 + value32;
    store<F32>(frame, 1812, value32);
    value26 = U32(value26 < value29) ? value26 : value29;
    store<F32>(frame, 1820, value26);
    value29 = load<F32>(frame, 1796);
    real0 = value29;
    if (real0 > (value32 + value26)) goto done33;
    if ((value29 + (load<F32>((frame + 1804u), 0u))) < value32) goto done33;
    value26 = load<F32>((frame + 1800u), 0u);
    real0 = value26;
    if (real0 > (value33 + value28)) goto done33;
    if ((value26 + (load<F32>((frame + 1808u), 0u))) < value28) goto done33;
    value5 = arg1 + 168u;
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value32 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value32 + ((value27 * value31) + (value25 * value26))));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value29 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value29 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value30 + ((value29 * value31) + (value25 * value28))));
    store<F32>(arg2, 4, (value33 + (value29 + (value28 * 0.0f))));
    value4 = arg1 + 788u;
    if (load<U8>((arg1 + 1372u), 0u)) goto done34;
    store<U64>((frame + 1848u), 0u, 0ull);
    store<U64>((frame + 1840u), 0u, 0ull);
    store<U64>(frame, 1832, 0ull);
    store<U64>((frame + 2488u), 0u, (load<U64>((frame + 1776u), 0u)));
    store<U64>(frame, 2480, load<U64>(frame, 1768));
    store<U32>(frame, 2476, 4294967295u);
    arg2 = frame + 1832u;
    store<U32>(frame, 2460, arg2);
    store<U32>(frame, 2456, (frame + 2480u));
    store<U32>(frame, 2452, arg2);
    store<U32>(frame, 2448, (frame + 2476u));
    store<U32>(frame, 2416, (frame + 2448u));
    word0 = frame + 2416u;
    word2 = arg1 + 204u;
    word3 = arg1 + 252u;
    word4 = arg1 + 300u;
    word5 = arg1 + 348u;
    word6 = arg1 + 396u;
    word7 = arg1 + 444u;
    word8 = arg1 + 492u;
    word9 = arg1 + 540u;
    word10 = arg1 + 588u;
    word11 = arg1 + 636u;
    word12 = arg1 + 684u;
    word13 = arg1 + 732u;
    recordwriters2032(word0, value5, word2, word3, word4, word5, word6, word7, word8, word9, word10, word11, word12, word13);
    word0 = copymemory(value4, arg2, 584u);
    if (load<U8>(arg1, 1372)) goto done34;
    store<U8>(arg1, 1372, 1u);
done34:;
    value25 = load<F32>(arg1, 788);
    store<F32>(frame, 2476, value25);
    arg2 = load<U32>(frame, 1792);
    store<U64>((frame + 2456u), 0u, load<U64>(arg2, 8));
    store<U64>((frame + 2464u), 0u, load<U64>(arg2, 16));
    store<U64>(frame, 2448, load<U64>(arg2, 0));
    store<U32>(frame, 2440, 0u);
    store<U32>(frame, 2444, 0u);
    store<U32>(frame, 2424, value5);
    store<U32>(frame, 2420, value4);
    store<U32>(frame, 2436, (frame + 2440u));
    store<U32>(frame, 2432, (frame + 1768u));
    store<U32>(frame, 2428, (frame + 2476u));
    store<U32>(frame, 2416, (frame + 2444u));
    value9 = load<U32>(arg1, 784);
    switch ((value9 - 1u)) {
        case 0: goto done37;
        case 1: goto done36;
        default: goto done38;
    }
done38:;
    value25 = load<F32>(arg1, 828);
    real0 = 0.0f;
    goto done35;
done37:;
    real0 = value25 * 0.5f;
    value25 = load<F32>(arg1, 828);
    real0 = real0 - (value25 * 0.5f);
    goto done35;
done36:;
    real0 = value25;
    value25 = load<F32>(arg1, 828);
    real0 = real0 - value25;
done35:;
    value29 = real0;
    value10 = frame + 2520u;
    store<U32>(value10, 0, (load<U32>((frame + 1808u), 0u)));
    value11 = frame + 2512u;
    store<U64>(value11, 0, (load<U64>((frame + 1800u), 0u)));
    value12 = frame + 2504u;
    store<U64>(value12, 0, (load<U64>((frame + 1792u), 0u)));
    value14 = frame + 2496u;
    store<U64>(value14, 0, (load<U64>((frame + 1784u), 0u)));
    value3 = frame + 2488u;
    store<U64>(value3, 0, (load<U64>((frame + 1776u), 0u)));
    store<U64>(frame, 2480, load<U64>(frame, 1768));
    store<U64>(value3, 0, load<U64>(arg1, 820));
    store<U64>(frame, 2480, load<U64>(arg1, 812));
    value28 = load<F32>(arg1, 816);
    value27 = load<F32>(arg1, 832);
    value32 = load<F32>(arg1, 812);
    value33 = load<F32>(frame, 1812);
    value30 = load<F32>(frame, 1816);
    value16 = load<U32>(frame, 1828);
    store<U32>((frame + 1872u), 0u, load<U32>(value10, 0));
    store<U64>((frame + 1864u), 0u, load<U64>(value11, 0));
    store<U64>((frame + 1856u), 0u, load<U64>(value12, 0));
    store<U64>((frame + 1848u), 0u, load<U64>(value14, 0));
    store<U64>((frame + 1840u), 0u, load<U64>(value3, 0));
    store<U32>(frame, 1892, value16);
    value26 = 0.0f;
    value30 = value30 + 0.0f;
    store<F32>(frame, 1880, value30);
    value33 = value29 + value33;
    store<F32>(frame, 1876, value33);
    store<U64>(frame, 1832, load<U64>(frame, 2480));
    value28 = U32(value27 < value28) ? value27 : value28;
    store<F32>(frame, 1888, value28);
    value25 = U32(value25 < value32) ? value25 : value32;
    store<F32>(frame, 1884, value25);
    value3 = 0u;
    value32 = load<F32>(frame, 1860);
    real0 = value32;
    if (real0 > (value33 + value25)) goto done39;
    if ((value32 + (load<F32>((frame + 1868u), 0u))) < value33) goto done39;
    value25 = load<F32>((frame + 1864u), 0u);
    real0 = value25;
    if (real0 > (value30 + value28)) goto done39;
    if ((value25 + (load<F32>((frame + 1872u), 0u))) < value30) goto done39;
    store<U8>(arg2, 48, 1u);
    value26 = load<F32>(arg2, 16);
    value25 = load<F32>(arg2, 0);
    value28 = load<F32>(arg2, 8);
    value32 = value28 * 0.0f;
    store<F32>(arg2, 16, (value26 + ((value25 * value29) + value32)));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value27 = load<F32>(arg2, 4);
    value34 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value27 * 0.0f) + value34)));
    value26 = value26 * 0.0f;
    store<F32>(arg2, 8, (value26 + (value28 + (value25 * 0.0f))));
    store<F32>(arg2, 0, (value26 + (value25 + value32)));
    value25 = value34 * 0.0f;
    store<F32>(arg2, 20, (value30 + ((value27 * value29) + value25)));
    store<F32>(arg2, 4, (value33 + (value27 + value25)));
    recordwriters848(value5, (frame + 1832u));
    value25 = load<F32>(frame, 2440);
    value3 = load<U32>(frame, 1792);
    store<U8>(value3, 48, 1u);
    value32 = load<F32>(value3, 16);
    value27 = load<F32>(value3, 0);
    value30 = -value29;
    value26 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value32 + ((value27 * value30) - (value25 * value26))));
    value33 = load<F32>(value3, 20);
    value34 = value33 * 0.0f;
    value29 = load<F32>(value3, 4);
    value28 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value34 + ((value29 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(value3, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(value3, 0, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(value3, 20, (value33 + ((value29 * value30) - (value28 * value25))));
    store<F32>(value3, 4, (value34 + (value29 + (value28 * 0.0f))));
    value9 = load<U32>(arg1, 784);
    value27 = load<F32>(arg1, 832);
    value3 = load<U32>(frame, 2444);
    value26 = load<F32>(frame, 2440);
done39:;
    value27 = value27 + value26;
    store<F32>(frame, 2440, value27);
    value5 = value3 + 1u;
    store<U32>(frame, 2444, value5);
    value4 = value4 + (value5 * 40u);
    value3 = value4;
    word0 = value3;
    value10 = arg1 + 732u;
    value11 = arg1 + 684u;
    value12 = arg1 + 636u;
    value14 = arg1 + 588u;
    value16 = arg1 + 540u;
    value5 = arg1 + 492u;
    value19 = arg1 + 444u;
    value20 = arg1 + 396u;
    value21 = arg1 + 348u;
    value22 = arg1 + 300u;
    value23 = arg1 + 252u;
    value24 = arg1 + 204u;
    value25 = load<F32>(value4, 44);
    value28 = load<F32>(frame, 1796);
    real0 = value28;
    switch ((value9 - 1u)) {
        case 0: goto done43;
        case 1: goto done42;
        default: goto done44;
    }
done44:;
    value29 = load<F32>(value3, 40);
    real1 = 0.0f;
    goto done41;
done43:;
    real1 = load<F32>(frame, 2476) * 0.5f;
    value29 = load<F32>(value3, 40);
    real1 = real1 - (value29 * 0.5f);
    goto done41;
done42:;
    real1 = load<F32>(frame, 2476);
    value29 = load<F32>(value3, 40);
    real1 = real1 - value29;
done41:;
    value26 = real1;
    value32 = real1 + load<F32>(frame, 1812);
    real1 = value32;
    value30 = load<F32>(value3, 24);
    real3 = value30;
    if (real0 > (real1 + (U32(value29 < value30) ? value29 : real3))) goto done40;
    if ((value28 + load<F32>(frame, 1804)) < value32) goto done40;
    value29 = load<F32>(frame, 1800);
    real0 = value29;
    value28 = load<F32>(value3, 28);
    real1 = U32(value25 < value28) ? value25 : value28;
    value28 = load<F32>(frame, 1816) + value27;
    real2 = value28;
    if (real0 > (real1 + real2)) goto done40;
    if ((value29 + load<F32>(frame, 1808)) < value28) goto done40;
    value3 = load<U32>(frame, 1792);
    store<U8>(value3, 48, 1u);
    value30 = load<F32>(value3, 16);
    value25 = load<F32>(value3, 0);
    value29 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value30 + ((value25 * value26) + (value27 * value29))));
    value33 = load<F32>(value3, 20);
    value34 = value33 * 0.0f;
    value28 = load<F32>(value3, 4);
    value32 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value34 + ((value28 * 0.0f) + value32)));
    value30 = value30 * 0.0f;
    store<F32>(value3, 8, (value30 + (value29 + (value25 * 0.0f))));
    store<F32>(value3, 0, (value30 + (value25 + (value29 * 0.0f))));
    store<F32>(value3, 20, (value33 + ((value28 * value26) + (value27 * value32))));
    store<F32>(value3, 4, (value34 + (value28 + (value32 * 0.0f))));
    value25 = load<F32>(frame, 2440);
    value3 = load<U32>(frame, 1792);
    store<U8>(value3, 48, 1u);
    value32 = load<F32>(value3, 16);
    value27 = load<F32>(value3, 0);
    value30 = -value26;
    value26 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value32 + ((value27 * value30) - (value25 * value26))));
    value33 = load<F32>(value3, 20);
    value34 = value33 * 0.0f;
    value29 = load<F32>(value3, 4);
    value28 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value34 + ((value29 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(value3, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(value3, 0, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(value3, 20, (value33 + ((value29 * value30) - (value28 * value25))));
    store<F32>(value3, 4, (value34 + (value29 + (value28 * 0.0f))));
    value25 = load<F32>(value4, 44);
    value27 = load<F32>(frame, 2440);
done40:;
    store<F32>(frame, 2440, (value25 + value27));
    value3 = frame + 2416u;
    recordwriters701(value3, value24);
    recordwriters701(value3, value23);
    recordwriters701(value3, value22);
    recordwriters701(value3, value21);
    recordwriters701(value3, value20);
    recordwriters701(value3, value19);
    recordwriters701(value3, value5);
    recordwriters701(value3, value16);
    recordwriters701(value3, value14);
    recordwriters701(value3, value12);
    recordwriters701(value3, value11);
    recordwriters701(value3, value10);
    store<U64>(arg2, 16, (load<U64>((frame + 2464u), 0u)));
    store<U64>(arg2, 8, (load<U64>((frame + 2456u), 0u)));
    store<U64>(arg2, 0, load<U64>(frame, 2448));
    store<U8>(arg2, 48, 1u);
    value25 = load<F32>(frame, 1728);
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value28 = load<F32>(arg2, 16);
    value32 = value28 * 0.0f;
    value27 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value32 + (value27 + (value26 * 0.0f))));
    value30 = load<F32>(arg2, 20);
    value29 = load<F32>(arg2, 4);
    value33 = -value31;
    value31 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value30 + ((value29 * value33) - (value25 * value31))));
    store<F32>(arg2, 16, (value28 + ((value27 * value33) - (value26 * value25))));
    value25 = value30 * 0.0f;
    store<F32>(arg2, 12, (value25 + (value31 + (value29 * 0.0f))));
    store<F32>(arg2, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 4, (value25 + (value29 + (value31 * 0.0f))));
    value27 = load<F32>(value15, 44);
    value3 = load<U32>(arg1, 3292);
    value4 = load<U32>(frame, 1732);
    value25 = load<F32>(frame, 1728);
done33:;
    value25 = value25 + value27;
    store<F32>(frame, 1728, value25);
    ++value4;
    store<U32>(frame, 1732, value4);
    arg2 = value8 + (value4 * 40u);
    switch ((value3 - 1u)) {
        case 0: goto done47;
        case 1: goto done46;
        default: goto done48;
    }
done48:;
    value26 = load<F32>(arg2, 40);
    real0 = 0.0f;
    goto done45;
done47:;
    real0 = load<F32>(frame, 1764) * 0.5f;
    value26 = load<F32>(arg2, 40);
    real0 = real0 - (value26 * 0.5f);
    goto done45;
done46:;
    real0 = load<F32>(frame, 1764);
    value26 = load<F32>(arg2, 40);
    real0 = real0 - value26;
done45:;
    value29 = real0;
    value9 = frame + 1872u;
    store<U32>(value9, 0, (load<U32>((frame + 1680u), 0u)));
    value10 = frame + 1864u;
    store<U64>(value10, 0, (load<U64>((frame + 1672u), 0u)));
    value11 = frame + 1856u;
    store<U64>(value11, 0, (load<U64>((frame + 1664u), 0u)));
    value12 = frame + 1848u;
    store<U64>(value12, 0, (load<U64>((frame + 1656u), 0u)));
    value5 = frame + 1840u;
    store<U64>(value5, 0, (load<U64>((frame + 1648u), 0u)));
    store<U64>(frame, 1832, load<U64>(frame, 1640));
    store<U64>(value5, 0, load<U64>(arg2, 32));
    store<U64>(frame, 1832, load<U64>(arg2, 24));
    value15 = value8 + (value4 * 40u);
    value27 = load<F32>(value15, 44);
    value31 = load<F32>(arg2, 24);
    value28 = load<F32>(arg2, 28);
    value30 = load<F32>(frame, 1684);
    value32 = load<F32>(frame, 1688);
    arg2 = load<U32>(frame, 1700);
    store<U32>((frame + 1808u), 0u, load<U32>(value9, 0));
    store<U64>((frame + 1800u), 0u, load<U64>(value10, 0));
    store<U64>((frame + 1792u), 0u, load<U64>(value11, 0));
    store<U64>((frame + 1784u), 0u, load<U64>(value12, 0));
    store<U64>((frame + 1776u), 0u, load<U64>(value5, 0));
    store<U32>(frame, 1828, arg2);
    value32 = value25 + value32;
    store<F32>(frame, 1816, value32);
    value30 = value29 + value30;
    store<F32>(frame, 1812, value30);
    store<U64>(frame, 1768, load<U64>(frame, 1832));
    value28 = U32(value27 < value28) ? value27 : value28;
    store<F32>(frame, 1824, value28);
    value26 = U32(value26 < value31) ? value26 : value31;
    store<F32>(frame, 1820, value26);
    value31 = load<F32>(frame, 1796);
    real0 = value31;
    if (real0 > (value30 + value26)) goto done49;
    if ((value31 + (load<F32>((frame + 1804u), 0u))) < value30) goto done49;
    value26 = load<F32>((frame + 1800u), 0u);
    real0 = value26;
    if (real0 > (value32 + value28)) goto done49;
    if ((value26 + (load<F32>((frame + 1808u), 0u))) < value32) goto done49;
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value32 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value32 + ((value27 * value29) + (value25 * value26))));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value31 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value31 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value30 + ((value31 * value29) + (value25 * value28))));
    store<F32>(arg2, 4, (value33 + (value31 + (value28 * 0.0f))));
    if (load<U8>(6475150u, 0)) {
        arg2 = U32(load<U8>(6475149u, 0));
        goto done50;
    }
    if (load<U8>(6475156u, 0)) {
        arg2 = load<U32>(6475152u, 0);
        goto done52;
    }
    buffers386((frame + 1832u), 81604751427ull);
    word0 = 6475152u;
    if (!load<U8>(frame, 1836)) {
        store<U32>(frame, 52, 372803u);
        store<U32>(frame, 48, 19u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done54;
    }
    word1 = load<U32>(frame, 1832);
done54:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6475156u, 0, 1u);
done52:;
    formatlabel((frame + 1832u), arg2, 0ull, 0u);
    value3 = 0u;
    value4 = load<U32>(frame, 1836);
    word0 = value4;
    if (!word0) goto done56;
    arg2 = load<U32>(frame, 1832);
    do {
        value3 = U32(load<U8>(arg2, 0)) - 9u;
        if (value3 > 23u) goto done59;
        if (!((1u << (value3 & 31)) & 8388635u)) goto done59;
        ++arg2;
        --value4;
    } while (value4);
    goto done57;
done59:;
    value3 = value4;
    do {
        value4 = value3 - 1u;
        value5 = U32(load<U8>((arg2 + value4), 0u)) - 9u;
        if (value5 > 23u) goto done56;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done56;
        value3 = value4;
    } while (value3);
done57:;
    value3 = 0u;
done56:;
    store<U8>(6475150u, 0, 1u);
    arg2 = value3 != 0u;
    store<U8>(6475149u, 0, arg2);
done50:;
    if (!(arg2 & 255u)) goto branch61;
    value3 = arg1 + 1444u;
    value5 = arg1 + 1380u;
    if (load<U8>((arg1 + 1628u), 0u)) goto done62;
    store<U64>((frame + 1848u), 0u, 0ull);
    store<U64>((frame + 1840u), 0u, 0ull);
    store<U64>(frame, 1832, 0ull);
    store<U64>((frame + 2488u), 0u, (load<U64>((frame + 1776u), 0u)));
    store<U64>(frame, 2480, load<U64>(frame, 1768));
    store<U32>(frame, 2476, 4294967295u);
    arg2 = frame + 1832u;
    store<U32>(frame, 2460, arg2);
    store<U32>(frame, 2456, (frame + 2480u));
    store<U32>(frame, 2452, arg2);
    store<U32>(frame, 2448, (frame + 2476u));
    store<U32>(frame, 2416, (frame + 2448u));
    recordwriters2031((frame + 2416u), (arg1 + 1384u), (arg1 + 1420u));
    word0 = copymemory(value3, arg2, 184u);
    if (load<U8>(arg1, 1628)) goto done62;
    store<U8>(arg1, 1628, 1u);
done62:;
    store<F32>(frame, 2476, load<F32>(arg1, 1444));
    value4 = load<U32>(frame, 1792);
    store<U64>((frame + 2456u), 0u, load<U64>(value4, 8));
    store<U64>((frame + 2464u), 0u, load<U64>(value4, 16));
    store<U64>(frame, 2448, load<U64>(value4, 0));
    store<U32>(frame, 2444, 4294967295u);
    store<U32>(frame, 2440, 0u);
    store<U32>(frame, 2424, value5);
    store<U32>(frame, 2436, (frame + 2440u));
    store<U32>(frame, 2432, (frame + 1768u));
    store<U32>(frame, 2428, (frame + 2476u));
    store<U32>(frame, 2416, (frame + 2444u));
    store<U32>(frame, 2420, value3);
    recordwriters2030((frame + 2416u));
    value5 = load<U32>(frame, 2444) + 1u;
    store<U32>(frame, 2444, value5);
    arg2 = value3 + (value5 * 40u);
    switch (((load<U32>((arg1 + 1440u), 0u)) - 1u)) {
        case 0: goto done65;
        case 1: goto done64;
        default: goto done66;
    }
done66:;
    value26 = load<F32>(arg2, 40);
    real0 = 0.0f;
    goto done63;
done65:;
    real0 = load<F32>(frame, 2476) * 0.5f;
    value26 = load<F32>(arg2, 40);
    real0 = real0 - (value26 * 0.5f);
    goto done63;
done64:;
    real0 = load<F32>(frame, 2476);
    value26 = load<F32>(arg2, 40);
    real0 = real0 - value26;
done63:;
    value31 = real0;
    value10 = frame + 2520u;
    store<U32>(value10, 0, (load<U32>((frame + 1808u), 0u)));
    value11 = frame + 2512u;
    store<U64>(value11, 0, (load<U64>((frame + 1800u), 0u)));
    value12 = frame + 2504u;
    store<U64>(value12, 0, (load<U64>((frame + 1792u), 0u)));
    value14 = frame + 2496u;
    store<U64>(value14, 0, (load<U64>((frame + 1784u), 0u)));
    value9 = frame + 2488u;
    store<U64>(value9, 0, (load<U64>((frame + 1776u), 0u)));
    store<U64>(frame, 2480, load<U64>(frame, 1768));
    store<U64>(value9, 0, load<U64>(arg2, 32));
    store<U64>(frame, 2480, load<U64>(arg2, 24));
    value5 = value3 + (value5 * 40u);
    value27 = load<F32>(value5, 44);
    value28 = load<F32>(arg2, 24);
    value32 = load<F32>(arg2, 28);
    value30 = load<F32>(frame, 1812);
    value33 = load<F32>(frame, 1816);
    arg2 = load<U32>(frame, 1828);
    value25 = load<F32>(frame, 2440);
    store<U64>((frame + 1840u), 0u, load<U64>(value9, 0));
    store<U64>((frame + 1848u), 0u, load<U64>(value14, 0));
    store<U64>((frame + 1856u), 0u, load<U64>(value12, 0));
    store<U64>((frame + 1864u), 0u, load<U64>(value11, 0));
    store<U32>((frame + 1872u), 0u, load<U32>(value10, 0));
    store<U64>(frame, 1832, load<U64>(frame, 2480));
    store<U32>(frame, 1892, arg2);
    value34 = U32(value27 < value32) ? value27 : value32;
    store<F32>(frame, 1888, value34);
    value32 = value33 + value25;
    store<F32>(frame, 1880, value32);
    value30 = value31 + value30;
    store<F32>(frame, 1876, value30);
    value26 = U32(value26 < value28) ? value26 : value28;
    store<F32>(frame, 1884, value26);
    value28 = load<F32>(frame, 1860);
    real0 = value28;
    if (real0 > (value30 + value26)) goto done67;
    if ((value28 + (load<F32>((frame + 1868u), 0u))) < value30) goto done67;
    value26 = load<F32>((frame + 1864u), 0u);
    real0 = value26;
    if (real0 > (value32 + value34)) goto done67;
    if ((value26 + (load<F32>((frame + 1872u), 0u))) < value32) goto done67;
    arg2 = load<U32>(frame, 1792);
    store<U8>(arg2, 48, 1u);
    value30 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value30 + ((value27 * value31) + (value25 * value26))));
    value33 = load<F32>(arg2, 20);
    value34 = value33 * 0.0f;
    value28 = load<F32>(arg2, 4);
    value32 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value34 + ((value28 * 0.0f) + value32)));
    value30 = value30 * 0.0f;
    store<F32>(arg2, 8, (value30 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value30 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value33 + ((value28 * value31) + (value25 * value32))));
    store<F32>(arg2, 4, (value34 + (value28 + (value32 * 0.0f))));
    recordwriters848((arg1 + 1384u), (frame + 1832u));
    value25 = load<F32>(frame, 2440);
    arg2 = load<U32>(frame, 1792);
    store<U8>(arg2, 48, 1u);
    value32 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value30 = -value31;
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value32 + ((value27 * value30) - (value25 * value26))));
    value33 = load<F32>(arg2, 20);
    value34 = value33 * 0.0f;
    value31 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value34 + ((value31 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value33 + ((value31 * value30) - (value28 * value25))));
    store<F32>(arg2, 4, (value34 + (value31 + (value28 * 0.0f))));
    value27 = load<F32>(value5, 44);
    value25 = load<F32>(frame, 2440);
done67:;
    store<F32>(frame, 2440, (value27 + value25));
    recordwriters2030((frame + 2416u));
    value5 = load<U32>(frame, 2444) + 1u;
    store<U32>(frame, 2444, value5);
    arg2 = value3 + (value5 * 40u);
    value26 = load<F32>(frame, 1796);
    real0 = value26;
    switch ((load<U32>(arg1, 1440) - 1u)) {
        case 0: goto done71;
        case 1: goto done70;
        default: goto done72;
    }
done72:;
    value25 = load<F32>(arg2, 40);
    real1 = 0.0f;
    goto done69;
done71:;
    real1 = load<F32>(frame, 2476) * 0.5f;
    value25 = load<F32>(arg2, 40);
    real1 = real1 - (value25 * 0.5f);
    goto done69;
done70:;
    real1 = load<F32>(frame, 2476);
    value25 = load<F32>(arg2, 40);
    real1 = real1 - value25;
done69:;
    value27 = real1;
    value31 = real1 + load<F32>(frame, 1812);
    real1 = value31;
    value28 = load<F32>(arg2, 24);
    real3 = value28;
    if (real0 > (real1 + (U32(value25 < value28) ? value25 : real3))) goto done68;
    if ((value26 + load<F32>(frame, 1804)) < value31) goto done68;
    value26 = load<F32>(frame, 1800);
    real0 = value26;
    value25 = load<F32>((value3 + (value5 * 40u)), 44u);
    value31 = load<F32>(arg2, 28);
    real1 = U32(value25 < value31) ? value25 : value31;
    real2 = load<F32>(frame, 1816);
    value25 = load<F32>(frame, 2440);
    value31 = real2 + value25;
    real2 = value31;
    if (real0 > (real1 + real2)) goto done68;
    if ((value26 + load<F32>(frame, 1808)) < value31) goto done68;
    arg2 = load<U32>(frame, 1792);
    store<U8>(arg2, 48, 1u);
    value30 = load<F32>(arg2, 16);
    value26 = load<F32>(arg2, 0);
    value31 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value30 + ((value26 * value27) + (value25 * value31))));
    value33 = load<F32>(arg2, 20);
    value34 = value33 * 0.0f;
    value28 = load<F32>(arg2, 4);
    value32 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value34 + ((value28 * 0.0f) + value32)));
    value30 = value30 * 0.0f;
    store<F32>(arg2, 8, (value30 + (value31 + (value26 * 0.0f))));
    store<F32>(arg2, 0, (value30 + (value26 + (value31 * 0.0f))));
    store<F32>(arg2, 20, (value33 + ((value28 * value27) + (value25 * value32))));
    store<F32>(arg2, 4, (value34 + (value28 + (value32 * 0.0f))));
    indirect612((arg1 + 1420u), arg2, 0.0f, 0.0f);
    value25 = load<F32>(frame, 2440);
    arg2 = load<U32>(frame, 1792);
    store<U8>(arg2, 48, 1u);
    value32 = load<F32>(arg2, 16);
    value26 = load<F32>(arg2, 0);
    value30 = -value27;
    value27 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value32 + ((value26 * value30) - (value25 * value27))));
    value33 = load<F32>(arg2, 20);
    value34 = value33 * 0.0f;
    value31 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value34 + ((value31 * 0.0f) + value28)));
    value32 = value32 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 0, (value32 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 20, (value33 + ((value31 * value30) - (value28 * value25))));
    store<F32>(arg2, 4, (value34 + (value31 + (value28 * 0.0f))));
done68:;
    store<U64>(value4, 16, (load<U64>((frame + 2464u), 0u)));
    store<U64>(value4, 8, (load<U64>((frame + 2456u), 0u)));
    store<U64>(value4, 0, load<U64>(frame, 2448));
    store<U8>(value4, 48, 1u);
branch61:;
    value25 = load<F32>(frame, 1728);
    arg2 = load<U32>(frame, 1664);
    store<U8>(arg2, 48, 1u);
    value28 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value32 = -value29;
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value28 + ((value27 * value32) - (value25 * value26))));
    value30 = load<F32>(arg2, 20);
    value33 = value30 * 0.0f;
    value29 = load<F32>(arg2, 4);
    value31 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value33 + ((value29 * 0.0f) + value31)));
    value28 = value28 * 0.0f;
    store<F32>(arg2, 8, (value28 + (value26 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value28 + (value27 + (value26 * 0.0f))));
    store<F32>(arg2, 20, (value30 + ((value29 * value32) - (value31 * value25))));
    store<F32>(arg2, 4, (value33 + (value29 + (value31 * 0.0f))));
    value27 = load<F32>(value15, 44);
    value3 = load<U32>(arg1, 3292);
    value4 = load<U32>(frame, 1732);
    value25 = load<F32>(frame, 1728);
done49:;
    value27 = value25 + value27;
    store<F32>(frame, 1728, value27);
    ++value4;
    store<U32>(frame, 1732, value4);
    arg2 = value8 + (value4 * 40u);
    switch ((value3 - 1u)) {
        case 0: goto done75;
        case 1: goto done74;
        default: goto done76;
    }
done76:;
    value26 = load<F32>(arg2, 40);
    real0 = 0.0f;
    goto done73;
done75:;
    real0 = load<F32>(frame, 1764) * 0.5f;
    value26 = load<F32>(arg2, 40);
    real0 = real0 - (value26 * 0.5f);
    goto done73;
done74:;
    real0 = load<F32>(frame, 1764);
    value26 = load<F32>(arg2, 40);
    real0 = real0 - value26;
done73:;
    value32 = real0;
    value5 = value8 + (value4 * 40u);
    value25 = load<F32>(value5, 44);
    value3 = frame + 1728u;
    value31 = load<F32>(frame, 1668);
    real0 = value31;
    value33 = value32 + load<F32>(frame, 1684);
    real1 = value33;
    value29 = load<F32>(arg2, 24);
    real3 = value29;
    if (real0 > (real1 + (U32(value26 < value29) ? value26 : real3))) goto done77;
    value34 = load<F32>(frame, 1676);
    value39 = value31 + value34;
    if (value39 < value33) goto done77;
    value28 = load<F32>(frame, 1672);
    real0 = value28;
    value36 = value27 + load<F32>(frame, 1688);
    real1 = value36;
    value35 = load<F32>(arg2, 28);
    real3 = value35;
    if (real0 > (real1 + (U32(value25 < value35) ? value25 : real3))) goto done77;
    value44 = load<F32>(frame, 1680);
    value43 = value28 + value44;
    if (value43 < value36) goto done77;
    value25 = 0.0f;
    value45 = load<F32>(arg2, 36);
    value48 = load<F64>(frame, 1656);
    value8 = load<U32>(frame, 1700);
    value3 = load<U32>(frame, 1664);
    arg2 = value3;
    value41 = load<F32>(value3, 20);
    value46 = value41 * 0.0f;
    value30 = load<F32>(value3, 4);
    value38 = load<F32>(arg2, 12);
    value26 = value46 + ((value30 * 0.0f) + value38);
    store<F32>(arg2, 12, value26);
    value42 = load<F32>(value3, 16);
    value47 = value42 * 0.0f;
    value37 = load<F32>(value3, 0);
    value40 = load<F32>(value3, 8);
    value29 = value47 + ((value37 * 0.0f) + value40);
    store<F32>(value3, 8, value29);
    value41 = value41 + ((value30 * value32) + (value27 * value38));
    store<F32>(value3, 20, value41);
    value42 = value42 + ((value37 * value32) + (value27 * value40));
    store<F32>(value3, 16, value42);
    value27 = value46 + (value30 + (value38 * 0.0f));
    store<F32>(value3, 4, value27);
    value30 = value47 + (value37 + (value40 * 0.0f));
    store<F32>(value3, 0, value30);
    store<U64>((frame + 2496u), 0u, load<U64>(value3, 16));
    store<U64>((frame + 2488u), 0u, load<U64>(value3, 8));
    store<U64>(frame, 2480, load<U64>(value3, 0));
    store<U8>(value3, 48, 1u);
    store<F32>(value3, 20, (value41 + ((value27 * 5.0f) + (value26 * 5.0f))));
    store<F32>(value3, 16, (value42 + ((value30 * 5.0f) + (value29 * 5.0f))));
    value38 = value41 * 0.0f;
    store<F32>(arg2, 12, (value38 + ((value27 * 0.0f) + value26)));
    value37 = value42 * 0.0f;
    store<F32>(value3, 8, (value37 + ((value30 * 0.0f) + value29)));
    store<F32>(value3, 4, (value38 + (value27 + (value26 * 0.0f))));
    store<F32>(value3, 0, (value37 + (value30 + (value29 * 0.0f))));
    store<U32>(frame, 1828, value8);
    store<F32>(frame, 1808, value44);
    store<F32>(frame, 1804, value34);
    store<F32>(frame, 1800, value28);
    store<F32>(frame, 1796, value31);
    store<U32>(frame, 1792, value3);
    store<F64>(frame, 1784, value48);
    value27 = __builtin_wasm_max_f32((value35 + -10.0f), 0.0f);
    store<F32>(frame, 1824, value27);
    store<U32>(frame, 1820, 1133576192u);
    store<F32>(frame, 1780, (__builtin_wasm_max_f32((value45 + -10.0f), 0.0f)));
    store<U32>(frame, 1776, 1133576192u);
    store<F32>(frame, 1772, value27);
    store<U32>(frame, 1768, 1133576192u);
    value36 = value36 + 5.0f;
    store<F32>(frame, 1816, value36);
    value33 = value33 + 5.0f;
    store<F32>(frame, 1812, value33);
    recordwriters2029((frame + 1832u), (arg1 + 1648u), (frame + 1768u));
    value29 = load<F32>((arg1 + 3096u), 0u);
    value4 = load<U32>((arg1 + 3092u), 0u);
    switch ((value4 - 1u)) {
        case 0: goto done80;
        case 1: goto done79;
        default: goto done81;
    }
done81:;
    value26 = load<F32>(arg1, 3136);
    goto done78;
done80:;
    value26 = load<F32>(arg1, 3136);
    value25 = (value29 * 0.5f) - (value26 * 0.5f);
    goto done78;
done79:;
    value26 = load<F32>(arg1, 3136);
    value25 = value29 - value26;
done78:;
    value27 = load<F32>((arg1 + 3140u), 0u);
    value30 = value25 + value33;
    real1 = value30;
    value35 = load<F32>(arg1, 3120);
    real3 = value35;
    if (value31 > (real1 + (U32(value26 < value35) ? value26 : real3))) goto done82;
    if (value30 > value39) goto done82;
    value26 = value36 + 0.0f;
    real1 = value26;
    value30 = load<F32>((arg1 + 3124u), 0u);
    real3 = value30;
    if (value28 > (real1 + (U32(value27 < value30) ? value27 : real3))) goto done82;
    if (value26 > value43) goto done82;
    store<U8>(value3, 48, 1u);
    value26 = load<F32>(value3, 20);
    value27 = load<F32>(value3, 4);
    value30 = load<F32>(value3, 12);
    value35 = value30 * 0.0f;
    value38 = value26 + ((value27 * value25) + value35);
    value37 = value26 * 0.0f;
    value26 = value37 + ((value27 * 0.0f) + value30);
    value27 = value37 + (value27 + value35);
    store<F32>(value3, 20, (value38 + ((value26 * -0.0f) - (value27 * value25))));
    value35 = load<F32>(value3, 16);
    value30 = load<F32>(value3, 0);
    value37 = load<F32>(value3, 8);
    value40 = value37 * 0.0f;
    value41 = value35 + ((value30 * value25) + value40);
    value42 = value35 * 0.0f;
    value35 = value42 + ((value30 * 0.0f) + value37);
    value30 = value42 + (value30 + value40);
    store<F32>(value3, 16, (value41 + ((value35 * -0.0f) - (value30 * value25))));
    value25 = value38 * 0.0f;
    store<F32>(value3, 12, (value25 + ((value27 * 0.0f) + value26)));
    value38 = value41 * 0.0f;
    store<F32>(value3, 8, (value38 + ((value30 * 0.0f) + value35)));
    store<F32>(value3, 4, (value25 + (value27 + (value26 * 0.0f))));
    store<F32>(value3, 0, (value38 + (value30 + (value35 * 0.0f))));
    value4 = load<U32>(arg1, 3092);
    value27 = load<F32>(arg1, 3140);
done82:;
    value27 = value27 + 0.0f;
    value25 = load<F32>((arg1 + 3180u), 0u);
    switch ((value4 - 1u)) {
        case 0: goto done86;
        case 1: goto done85;
        default: goto done87;
    }
done87:;
    value26 = load<F32>(arg1, 3176);
    real0 = 0.0f;
    goto done84;
done86:;
    value26 = load<F32>(arg1, 3176);
    real0 = (value29 * 0.5f) - (value26 * 0.5f);
    goto done84;
done85:;
    value26 = load<F32>(arg1, 3176);
    real0 = value29 - value26;
done84:;
    value30 = real0;
    value35 = real0 + value33;
    real0 = value35;
    value33 = load<F32>(arg1, 3160);
    real2 = value33;
    if ((real0 + (U32(value26 < value33) ? value26 : real2)) < value31) {
        arg2 = value3;
        goto done83;
    }
    if (value35 > value39) {
        arg2 = value3;
        goto done83;
    }
    value26 = value27 + value36;
    real0 = value26;
    value39 = load<F32>((arg1 + 3164u), 0u);
    real2 = value39;
    if ((real0 + (U32(value25 < value39) ? value25 : real2)) < value28) {
        arg2 = value3;
        goto done83;
    }
    arg2 = value3;
    if (value26 > value43) goto done83;
    value38 = load<F32>((arg1 + 3168u), 0u);
    store<U8>(value3, 48, 1u);
    value37 = load<F32>(value3, 20);
    value25 = load<F32>(value3, 4);
    value39 = load<F32>(value3, 12);
    store<F32>(value3, 20, (value37 + ((value25 * value30) + (value27 * value39))));
    value40 = load<F32>(value3, 16);
    value36 = load<F32>(value3, 0);
    value43 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value40 + ((value36 * value30) + (value27 * value43))));
    value37 = value37 * 0.0f;
    store<F32>(value3, 12, (value37 + (value39 + (value25 * 0.0f))));
    value40 = value40 * 0.0f;
    store<F32>(value3, 8, (value40 + (value43 + (value36 * 0.0f))));
    store<F32>(value3, 4, (value37 + (value25 + (value39 * 0.0f))));
    store<F32>(value3, 0, (value40 + (value36 + (value43 * 0.0f))));
    value25 = load<F32>((arg1 + 2304u), 0u);
    value25 = U32(value25 < 0.0f) ? value33 : value25;
    value4 = arg1 + 1672u;
    word0 = load<U32>((arg1 + 2120u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done91;
    if (!U32(load<U8>((arg1 + 2112u), 0u))) {
        if (!(load<U32>((arg1 + 2184u), 0u))) goto done91;
    }
    store<U32>(frame, 32, 368819u);
    word0 = browserint(4615539u, 4609864u, (frame + 32u));
done91:;
    arg2 = frame + 1832u;
    owners418(arg2, value3, 0.0f, 0.0f, value25, 30.0f);
    store<U8>((arg1 + 2300u), 0u, 1u);
    owners426(value4, arg2);
    if (!U32(load<U8>((frame + 2260u), 0u))) goto done93;
    arg2 = load<U32>(frame, 2256);
    word0 = arg2;
    if (word0 == 4294967295u) goto done93;
    releasepathid(arg2);
    store<U32>(frame, 2256, 4294967295u);
done93:;
    if (!U32(load<U8>((frame + 2252u), 0u))) goto done94;
    arg2 = load<U32>((frame + 2244u), 0u);
    word0 = arg2;
    if (!word0) goto done94;
    value9 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value9 - 1u));
    if (value9 != 1u) goto done94;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done94:;
    if (!(U32(load<U8>((frame + 2220u), 0u)) & 1u)) goto done95;
    arg2 = load<U32>((frame + 2212u), 0u);
    word0 = arg2;
    if (!word0) goto done95;
    freeblock(arg2);
done95:;
    if (!(U32(load<U8>((frame + 2144u), 0u)) & 1u)) goto done96;
    arg2 = load<U32>((frame + 2136u), 0u);
    word0 = arg2;
    if (!word0) goto done96;
    freeblock(arg2);
done96:;
    if (!(U32(load<U8>((frame + 2100u), 0u)) & 1u)) goto done97;
    arg2 = load<U32>((frame + 2092u), 0u);
    word0 = arg2;
    if (!word0) goto done97;
    freeblock(arg2);
done97:;
    store<U8>(frame, 30, 170u);
    store<U16>(frame, 2448, 43690u);
    store<U8>(frame, 2450, 170u);
    store<U16>(frame, 28, 43690u);
    owners470(value3, value4, (frame + 28u), 4.0f, 4.0f, 0.0f, 0.0f, value25, 30.0f, 0u, 0u);
    value25 = load<F32>((arg1 + 1664u), 0u);
    store<U32>(frame, 1892, value8);
    store<F32>(frame, 1880, value26);
    store<F32>(frame, 1876, value35);
    store<F32>(frame, 1872, value44);
    store<F32>(frame, 1868, value34);
    store<F32>(frame, 1864, value28);
    store<F32>(frame, 1860, value31);
    store<U32>(frame, 1856, value3);
    store<F64>(frame, 1848, value48);
    store<U32>(frame, 1888, 1106247680u);
    store<U32>(frame, 1844, 1106247680u);
    store<U32>(frame, 1836, 1106247680u);
    arg2 = value25 < 0.0f;
    value26 = arg2 ? value33 : value25;
    store<F32>(frame, 1884, value26);
    store<F32>(frame, 1840, (arg2 ? value38 : value25));
    store<F32>(frame, 1832, value26);
    recordwriters535((arg1 + 2312u), (frame + 1832u));
    arg2 = load<U32>(frame, 1792);
    store<U8>(arg2, 48, 1u);
    value31 = load<F32>(arg2, 16);
    value33 = value31 * 0.0f;
    value25 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value33 + (value25 + (value26 * 0.0f))));
    value30 = -value30;
    store<F32>(arg2, 16, (value31 + ((value25 * value30) - (value26 * value27))));
    value34 = load<F32>(arg2, 20);
    value39 = value34 * 0.0f;
    value31 = load<F32>(arg2, 4);
    value28 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value39 + ((value31 * 0.0f) + value28)));
    store<F32>(arg2, 8, (value33 + (value26 + (value25 * 0.0f))));
    store<F32>(arg2, 20, (value34 + ((value31 * value30) - (value28 * value27))));
    store<F32>(arg2, 4, (value39 + (value31 + (value28 * 0.0f))));
    value4 = load<U32>(arg1, 3092);
    value25 = load<F32>(arg1, 3180);
done83:;
    value27 = value27 + value25;
    value25 = load<F32>((arg1 + 3220u), 0u);
    value33 = load<F32>(frame, 1816);
    value31 = load<F32>(frame, 1800);
    value44 = load<F32>(frame, 1808);
    value34 = value31 + value44;
    value28 = load<F32>(frame, 1796);
    value43 = load<F32>(frame, 1804);
    value39 = value28 + value43;
    real0 = value28;
    switch ((value4 - 1u)) {
        case 0: goto done101;
        case 1: goto done100;
        default: goto done102;
    }
done102:;
    value26 = load<F32>(arg1, 3216);
    real1 = 0.0f;
    goto done99;
done101:;
    value26 = load<F32>(arg1, 3216);
    real1 = (value29 * 0.5f) - (value26 * 0.5f);
    goto done99;
done100:;
    value26 = load<F32>(arg1, 3216);
    real1 = value29 - value26;
done99:;
    value30 = real1;
    value38 = load<F32>(frame, 1812);
    value36 = real1 + value38;
    real1 = value36;
    value35 = load<F32>(arg1, 3200);
    real3 = value35;
    if (real0 > (real1 + (U32(value26 < value35) ? value26 : real3))) goto done98;
    if (value36 > value39) goto done98;
    value26 = value27 + value33;
    real1 = value26;
    value36 = load<F32>((arg1 + 3204u), 0u);
    real3 = value36;
    if (value31 > (real1 + (U32(value25 < value36) ? value25 : real3))) goto done98;
    if (value26 > value34) goto done98;
    store<U8>(arg2, 48, 1u);
    value36 = load<F32>(arg2, 16);
    value25 = load<F32>(arg2, 0);
    value26 = load<F32>(arg2, 8);
    value35 = value36 + ((value25 * value30) + (value27 * value26));
    value37 = value36 * 0.0f;
    value36 = value37 + (value25 + (value26 * 0.0f));
    value40 = -value30;
    value25 = value37 + ((value25 * 0.0f) + value26);
    store<F32>(arg2, 16, (value35 + ((value36 * value40) - (value25 * value27))));
    value37 = value35 * 0.0f;
    store<F32>(arg2, 8, (value37 + ((value36 * 0.0f) + value25)));
    value35 = load<F32>(arg2, 20);
    value26 = load<F32>(arg2, 4);
    real2 = value26 * value30;
    value30 = load<F32>(arg2, 12);
    value41 = value35 + (real2 + (value27 * value30));
    value42 = value41 * 0.0f;
    value45 = value35 * 0.0f;
    value35 = value45 + (value26 + (value30 * 0.0f));
    value26 = value45 + ((value26 * 0.0f) + value30);
    store<F32>(arg2, 4, (value42 + (value35 + (value26 * 0.0f))));
    store<F32>(arg2, 0, (value37 + (value36 + (value25 * 0.0f))));
    store<F32>(arg2, 20, (value41 + ((value35 * value40) - (value26 * value27))));
    store<F32>(arg2, 12, (value42 + ((value35 * 0.0f) + value26)));
    value4 = load<U32>(arg1, 3092);
    value25 = load<F32>(arg1, 3220);
done98:;
    real0 = value28;
    switch ((value4 - 1u)) {
        case 0: goto done106;
        case 1: goto done105;
        default: goto done107;
    }
done107:;
    value26 = load<F32>(arg1, 3256);
    real1 = 0.0f;
    goto done104;
done106:;
    value26 = load<F32>(arg1, 3256);
    real1 = (value29 * 0.5f) - (value26 * 0.5f);
    goto done104;
done105:;
    value26 = load<F32>(arg1, 3256);
    real1 = value29 - value26;
done104:;
    value29 = real1;
    value36 = real1 + value38;
    real1 = value36;
    value30 = load<F32>(arg1, 3240);
    real3 = value30;
    if (real0 > (real1 + (U32(value26 < value30) ? value26 : real3))) goto done103;
    if (value36 > value39) goto done103;
    value25 = value27 + value25;
    value26 = value25 + value33;
    real1 = value26;
    value27 = load<F32>((arg1 + 3260u), 0u);
    real2 = value27;
    value33 = load<F32>((arg1 + 3244u), 0u);
    real3 = value33;
    if (value31 > (real1 + (U32(value27 < value33) ? real2 : real3))) goto done103;
    if (value26 > value34) goto done103;
    value35 = load<F32>((arg1 + 3248u), 0u);
    value9 = load<U32>(frame, 1828);
    value50 = load<U64>(frame, 1784);
    store<U8>(arg2, 48, 1u);
    value38 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value33 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value38 + ((value27 * value29) + (value25 * value33))));
    value37 = load<F32>(arg2, 20);
    value40 = value37 * 0.0f;
    value34 = load<F32>(arg2, 4);
    value39 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value40 + ((value34 * 0.0f) + value39)));
    value38 = value38 * 0.0f;
    store<F32>(arg2, 8, (value38 + (value33 + (value27 * 0.0f))));
    store<F32>(arg2, 0, (value38 + (value27 + (value33 * 0.0f))));
    store<F32>(arg2, 20, (value37 + ((value34 * value29) + (value25 * value39))));
    store<F32>(arg2, 4, (value40 + (value34 + (value39 * 0.0f))));
    value27 = load<F32>((arg1 + 3024u), 0u);
    value27 = U32(value27 < 0.0f) ? value30 : value27;
    value8 = arg1 + 2392u;
    word0 = load<U32>((arg1 + 2840u), 0u);
    if (word0 != load<U32>(5438104u, 0)) goto done108;
    if (!U32(load<U8>((arg1 + 2832u), 0u))) {
        if (!(load<U32>((arg1 + 2904u), 0u))) goto done108;
    }
    store<U32>(frame, 16, 367982u);
    word0 = browserint(4615539u, 4609864u, (frame + 16u));
done108:;
    value4 = frame + 1832u;
    owners418(value4, arg2, 0.0f, 0.0f, value27, 30.0f);
    store<U8>((arg1 + 3020u), 0u, 1u);
    owners426(value8, value4);
    if (!U32(load<U8>((frame + 2260u), 0u))) goto done110;
    value4 = load<U32>(frame, 2256);
    word0 = value4;
    if (word0 == 4294967295u) goto done110;
    releasepathid(value4);
    store<U32>(frame, 2256, 4294967295u);
done110:;
    if (!U32(load<U8>((frame + 2252u), 0u))) goto done111;
    value4 = load<U32>((frame + 2244u), 0u);
    word0 = value4;
    if (!word0) goto done111;
    value10 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value10 - 1u));
    if (value10 != 1u) goto done111;
    indirect371((value4 + 4u));
    freeblock(value4);
done111:;
    if (!(U32(load<U8>((frame + 2220u), 0u)) & 1u)) goto done112;
    value4 = load<U32>((frame + 2212u), 0u);
    word0 = value4;
    if (!word0) goto done112;
    freeblock(value4);
done112:;
    if (!(U32(load<U8>((frame + 2144u), 0u)) & 1u)) goto done113;
    value4 = load<U32>((frame + 2136u), 0u);
    word0 = value4;
    if (!word0) goto done113;
    freeblock(value4);
done113:;
    if (!(U32(load<U8>((frame + 2100u), 0u)) & 1u)) goto done114;
    value4 = load<U32>((frame + 2092u), 0u);
    word0 = value4;
    if (!word0) goto done114;
    freeblock(value4);
done114:;
    store<U8>(frame, 14, 170u);
    store<U16>(frame, 2448, 43690u);
    store<U8>(frame, 2450, 170u);
    store<U16>(frame, 12, 43690u);
    owners470(arg2, value8, (frame + 12u), 4.0f, 4.0f, 0.0f, 0.0f, value27, 30.0f, 0u, 0u);
    value27 = load<F32>((arg1 + 2384u), 0u);
    store<U32>(frame, 1892, value9);
    store<F32>(frame, 1880, value26);
    store<F32>(frame, 1876, value36);
    store<F32>(frame, 1872, value44);
    store<F32>(frame, 1868, value43);
    store<F32>(frame, 1864, value31);
    store<F32>(frame, 1860, value28);
    store<U32>(frame, 1856, arg2);
    store<U64>(frame, 1848, value50);
    store<U32>(frame, 1888, 1106247680u);
    store<U32>(frame, 1844, 1106247680u);
    store<U32>(frame, 1836, 1106247680u);
    arg2 = value27 < 0.0f;
    value26 = arg2 ? value30 : value27;
    store<F32>(frame, 1884, value26);
    store<F32>(frame, 1840, (arg2 ? value35 : value27));
    store<F32>(frame, 1832, value26);
    recordwriters535((arg1 + 3032u), (frame + 1832u));
    arg1 = load<U32>(frame, 1792);
    store<U8>(arg1, 48, 1u);
    value28 = load<F32>(arg1, 16);
    value27 = load<F32>(arg1, 0);
    value30 = -value29;
    value26 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value28 + ((value27 * value30) - (value26 * value25))));
    value33 = load<F32>(arg1, 20);
    value34 = value33 * 0.0f;
    value29 = load<F32>(arg1, 4);
    value31 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value34 + ((value29 * 0.0f) + value31)));
    value28 = value28 * 0.0f;
    store<F32>(arg1, 8, (value28 + (value26 + (value27 * 0.0f))));
    store<F32>(arg1, 0, (value28 + (value27 + (value26 * 0.0f))));
    store<F32>(arg1, 20, (value33 + ((value29 * value30) - (value31 * value25))));
    store<F32>(arg1, 4, (value34 + (value29 + (value31 * 0.0f))));
done103:;
    store<U64>(value3, 0, load<U64>(frame, 2480));
    store<U64>(value3, 16, (load<U64>((frame + 2496u), 0u)));
    store<U64>(value3, 8, (load<U64>((frame + 2488u), 0u)));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(frame, 1724);
    value25 = load<F32>(value3, 0);
    word0 = load<U32>(frame, 1720);
    arg1 = load<U32>(word0, 24);
    store<U8>(arg1, 48, 1u);
    value28 = load<F32>(arg1, 16);
    value30 = value28 * 0.0f;
    value27 = load<F32>(arg1, 0);
    value26 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value30 + ((value27 * 0.0f) + value26)));
    value33 = load<F32>(arg1, 20);
    value34 = value33 * 0.0f;
    value29 = load<F32>(arg1, 4);
    value31 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value34 + ((value29 * 0.0f) + value31)));
    real1 = value28;
    value28 = -value32;
    store<F32>(arg1, 16, (real1 + ((value27 * value28) - (value26 * value25))));
    store<F32>(arg1, 0, (value30 + (value27 + (value26 * 0.0f))));
    store<F32>(arg1, 4, (value34 + (value29 + (value31 * 0.0f))));
    store<F32>(arg1, 20, (value33 + ((value29 * value28) - (value31 * value25))));
    value27 = load<F32>(value3, 0);
    value25 = load<F32>(value5, 44);
done77:;
    store<F32>(value3, 0, (value27 + value25));
    store<U64>(value13, 16, (load<U64>((frame + 1752u), 0u)));
    store<U64>(value13, 8, (load<U64>((frame + 1744u), 0u)));
    store<U64>(value13, 0, load<U64>(frame, 1736));
    store<U8>(value13, 48, 1u);
    store<U64>(value6, 16, 0ull);
    store<U64>(value6, 8, 4575657221408423936ull);
    store<U64>(value6, 0, 1065353216ull);
    store<U8>(value6, 48, 1u);
    paths639(value17, value6, value49);
    owners530((frame + 1208u));
    if (!load<U8>(frame, 1200)) goto done115;
    arg1 = load<U32>(frame, 1196);
    if (arg1 == 4294967295u) goto done115;
    releasepathid(arg1);
    store<U32>(frame, 1196, 4294967295u);
done115:;
    if (!load<U8>(frame, 1192)) goto done116;
    arg1 = load<U32>(frame, 1184);
    if (!arg1) goto done116;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done116;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done116:;
    if (!(U32(load<U8>(frame, 1160)) & 1u)) goto done117;
    arg1 = load<U32>(frame, 1152);
    if (!arg1) goto done117;
    freeblock(arg1);
done117:;
    if (!(U32(load<U8>(frame, 1084)) & 1u)) goto done118;
    arg1 = load<U32>(frame, 1076);
    if (!arg1) goto done118;
    freeblock(arg1);
done118:;
    if (!(U32(load<U8>(frame, 1040)) & 1u)) goto done119;
    arg1 = load<U32>(frame, 1032);
    if (!arg1) goto done119;
    freeblock(arg1);
done119:;
    if (!load<U8>(frame, 1636)) goto done120;
    if (!U32(load<U8>((frame + 1632u), 0u))) goto done121;
    arg1 = load<U32>(frame, 1628);
    if (arg1 == 4294967295u) goto done121;
    releasepathid(arg1);
    store<U32>(frame, 1628, 4294967295u);
done121:;
    if (!U32(load<U8>((frame + 1624u), 0u))) goto done122;
    arg1 = load<U32>(frame, 1616);
    if (!arg1) goto done122;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done122;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done122:;
    if (!(U32(load<U8>((frame + 1592u), 0u)) & 1u)) goto done123;
    arg1 = load<U32>((frame + 1584u), 0u);
    if (!arg1) goto done123;
    freeblock(arg1);
done123:;
    if (!(U32(load<U8>((frame + 1516u), 0u)) & 1u)) goto done124;
    arg1 = load<U32>((frame + 1508u), 0u);
    if (!arg1) goto done124;
    freeblock(arg1);
done124:;
    if (!(U32(load<U8>(frame, 1472)) & 1u)) goto done120;
    arg1 = load<U32>(frame, 1464);
    if (!arg1) goto done120;
    freeblock(arg1);
done120:;
    arg1 = copymemory(value6, value18, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    if (!load<U8>(frame, 772)) goto done125;
    arg1 = load<U32>(frame, 768);
    if (arg1 == 4294967295u) goto done125;
    releasepathid(arg1);
    store<U32>(frame, 768, 4294967295u);
done125:;
    if (!load<U8>(frame, 764)) goto done126;
    arg1 = load<U32>(frame, 756);
    if (!arg1) goto done126;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done126;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done126:;
    if (!(U32(load<U8>(frame, 732)) & 1u)) goto done127;
    arg1 = load<U32>(frame, 724);
    if (!arg1) goto done127;
    freeblock(arg1);
done127:;
    if (!(U32(load<U8>(frame, 656)) & 1u)) goto done128;
    arg1 = load<U32>(frame, 648);
    if (!arg1) goto done128;
    freeblock(arg1);
done128:;
    if (!(U32(load<U8>(frame, 612)) & 1u)) goto done129;
    arg1 = load<U32>(frame, 604);
    if (!arg1) goto done129;
    freeblock(arg1);
done129:;
    store<U64>(value7, 0, load<U64>(frame, 128));
    store<U64>(value7, 16, load<U64>(frame, 144));
    store<U64>(value7, 8, load<U64>(frame, 136));
    store<U8>(value7, 48, 1u);
    clientmem::popframe(frame, 2528);
}

// 原函式 3730
void localization3730(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>((arg1 - 25347u), 0u);
    store<U32>(5983976u, 0, 2u);
    arg1 = load<U32>(arg2, 4);
    word0 = arg1;
    word1 = load<U32>(arg3, 8);
    arg3 = load<U32>(word1, 4) + 1u;
    if (word0 < arg3) goto done2;
    arg1 = arg1 - arg3;
    word0 = arg1;
    if (!word0) goto done5;
    arg2 = load<U32>(arg2, 0) + arg3;
    do {
        arg3 = U32(load<U8>(arg2, 0)) - 9u;
        if (arg3 > 23u) goto done7;
        if (!((1u << (arg3 & 31)) & 8388635u)) goto done7;
        ++arg2;
        --arg1;
    } while (arg1);
    goto done5;
done7:;
    do {
        arg3 = arg1 - 1u;
        value5 = U32(load<U8>((arg2 + arg3), 0u)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        arg1 = arg3;
    } while (arg1);
done5:;
    if (load<U8>(6262936u, 0)) {
        arg2 = load<U32>(6262932u, 0);
        goto done9;
    }
    buffers386((frame + 8u), 128849416075ull);
    word0 = 6262932u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 397195u);
        store<U32>(frame, 0, 30u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 8);
done11:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6262936u, 0, 1u);
done9:;
    formatlabel((frame + 40u), arg2, 0ull, 1u);
    buffers521(load<U64>(frame, 40), 443314u);
    goto done3;
done4:;
    if (arg1 >= 4294967280u) goto done2;
    if (arg1 >= 11u) {
        value5 = (arg1 + 16u) & 4294967280u;
        arg3 = newblock(value5);
        store<U32>(frame, 16, (value5 | 2147483648u));
        store<U32>(frame, 8, arg3);
        store<U32>(frame, 12, arg1);
        goto done13;
    }
    store<U8>(frame, 19, arg1);
    arg3 = frame + 8u;
done13:;
    store<U8>((copymemory(arg3, arg2, arg1) + arg1), 0u, 0u);
    store<U32>(frame, 32, 0u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, 2u);
    arg1 = newblock(28u);
    store<U32>(arg1, 12, 0u);
    store<U32>(arg1, 0, 4429636u);
    store<U64>(arg1, 4, 0ull);
    arg2 = allocblock(64u);
    store<U32>(arg1, 24, arg2);
    store<U32>(arg1, 20, 64u);
    store<U8>(arg2, 0, 16u);
    store<U32>(arg1, 16, 1u);
    value5 = arg1 + 12u;
    owners790((frame + 8u), value5);
    value6 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value6 + 1u));
    arg2 = load<U32>(value4, 1408);
    arg3 = arg2 + 1u;
    if (arg3 > (load<U32>((value4 + 1412u), 0u))) {
        owners545((value4 + 1408u), arg3);
    }
    arg2 = (load<U32>((value4 + 1416u), 0u)) + (arg2 << 4);
    store<U32>(arg2, 4, value5);
    store<U32>(arg2, 0, value6);
    store<U8>(arg2, 12, 1u);
    store<U32>(arg2, 8, arg1);
    store<U32>(value4, 1408, arg3);
    textview{frame, 24}.release();
    textview{frame, 8}.release();
done3:;
    clientmem::popframe(frame, 48);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 3816
void localization3816(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    arg2 = clientmem::pushframe(16);
    switch ((load<U32>(arg3, 0) - 1u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done3;
    }
done5:;
    localization459(arg1, 5310128u);
    localization459(arg1, 5310216u);
    localization459(arg1, 5310304u);
    localization459(arg1, 5310392u);
    localization459(arg1, 5310480u);
    localization459(arg1, 5310568u);
    localization459(arg1, 5310656u);
    localization459(arg1, 5310744u);
    localization459(arg1, 5310832u);
    localization459(arg1, 5310920u);
    localization459(arg1, 5311008u);
    localization459(arg1, 5311096u);
    localization459(arg1, 5311184u);
    localization459(arg1, 5311272u);
    localization459(arg1, 5311360u);
    localization459(arg1, 5311448u);
    localization459(arg1, 5311536u);
    localization459(arg1, 5311624u);
    localization459(arg1, 5311712u);
    localization459(arg1, 5311800u);
    localization459(arg1, 5311888u);
    localization459(arg1, 5311984u);
    localization459(arg1, 5312064u);
    localization459(arg1, 5312144u);
    localization459(arg1, 5312224u);
    localization459(arg1, 5312304u);
    localization459(arg1, 5312384u);
    localization459(arg1, 5312464u);
    localization459(arg1, 5312544u);
    localization459(arg1, 5312624u);
    localization459(arg1, 5312704u);
    localization459(arg1, 5312784u);
    localization459(arg1, 5312864u);
    localization459(arg1, 5312944u);
    localization459(arg1, 5313024u);
    localization459(arg1, 5313104u);
    localization459(arg1, 5313184u);
    localization459(arg1, 5313264u);
    localization459(arg1, 5313344u);
    localization459(arg1, 5313424u);
    localization459(arg1, 5313504u);
    localization459(arg1, 5313584u);
    localization459(arg1, 5313664u);
    localization459(arg1, 5313744u);
    localization459(arg1, 5313824u);
    localization459(arg1, 5313904u);
    localization459(arg1, 5313984u);
    localization459(arg1, 5314064u);
    localization459(arg1, 5314144u);
    localization459(arg1, 5314224u);
    localization459(arg1, 5314304u);
    localization459(arg1, 5314384u);
    localization459(arg1, 5314464u);
    localization459(arg1, 5314544u);
    localization459(arg1, 5314624u);
    localization459(arg1, 5314704u);
    localization459(arg1, 5314784u);
    localization459(arg1, 5314864u);
    localization459(arg1, 5314944u);
    localization459(arg1, 5315024u);
    localization459(arg1, 5315104u);
    localization459(arg1, 5315184u);
    localization459(arg1, 5315264u);
    localization459(arg1, 5315344u);
    localization459(arg1, 5315424u);
    localization459(arg1, 5315504u);
    goto done2;
done4:;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310128u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310216u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310304u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310392u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310480u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310568u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310656u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310744u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310832u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5310920u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311008u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311096u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311184u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311272u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311360u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311448u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311536u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311624u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311712u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311800u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311888u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5311984u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312064u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312144u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312224u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312304u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312384u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312464u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312544u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312624u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312704u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312784u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312864u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5312944u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313024u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313104u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313184u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313264u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313344u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313424u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313504u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313584u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313664u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313744u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313824u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313904u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5313984u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314064u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314144u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314224u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314304u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314384u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314464u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314544u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314624u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314704u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314784u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314864u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5314944u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315024u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315104u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315184u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315264u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315344u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315424u)) goto done2;
    word1 = load<U32>(arg3, 8);
    if (localization458(arg1, word1, 5315504u)) goto done2;
    if (load<U8>(6262968u, 0)) {
        arg1 = load<U32>(6262964u, 0);
        goto done6;
    }
    arg1 = localization399(107374581761ull);
    store<U8>(6262968u, 0, 1u);
    store<U32>(6262964u, 0, arg1);
done6:;
    formatlabel((arg2 + 8u), arg1, 0ull, 1u);
    buffers521(load<U64>(arg2, 8), 443314u);
    goto done2;
done3:;
    if (load<U8>(6262976u, 0)) {
        arg1 = load<U32>(6262972u, 0);
        goto done8;
    }
    arg1 = localization399(158914162576ull);
    store<U8>(6262976u, 0, 1u);
    store<U32>(6262972u, 0, arg1);
done8:;
    formatlabel(arg2, arg1, 0ull, 1u);
    buffers521(load<U64>(arg2, 0), 443314u);
done2:;
    clientmem::popframe(arg2, 16);
}

// 原函式 3820
void localization3820(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    U64 value6 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value3 = load<U32>(frame, 40);
    value4 = load<U32>(frame, 32);
    if (!value4) goto done2;
    value6 = load<U64>(4429136u, 0);
    arg2 = value3;
    if (value4 & 1u) {
        arg2 = load<U8>(value3, 52);
        if (arg2 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (arg2 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        arg2 = value3 + 56u;
    }
    if (!((value4 - 1u) & 536870911u)) goto done2;
    value4 = value3 + (value4 * 56u);
    do {
        value5 = load<U8>(arg2, 52);
        if (value5 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = arg2 + 4u;
            word2 = load<U32>(((frame + 72u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 52, 255u);
        value5 = load<U8>(arg2, 108);
        if (value5 != 255u) {
            store<U64>(frame, 72, value6);
            word0 = frame + 64u;
            word1 = arg2 + 60u;
            word2 = load<U32>(((frame + 72u) + (value5 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg2, 108, 255u);
        arg2 = arg2 + 112u;
        word0 = arg2;
    } while (word0 != value4);
done2:;
    freeblock(value3);
    if (U32(load<U8>(6474364u, 0)) & 1u) {
        arg2 = load<U32>(6474360u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 90194683795ull);
    word0 = 6474360u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 370579u);
        store<U32>(frame, 16, 21u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6474364u, 0, 1u);
done8:;
    store<U32>(frame, 28, 1u);
    store<U8>(frame, 40, 3u);
    store<U32>(frame, 32, 25u);
    store<U32>(frame, 24, (frame + 32u));
    store<U64>(frame, 8, load<U64>(frame, 24));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 3990
void localization3990(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6302844u, 0)) & 1u) {
        value2 = load<U32>(6302840u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 64424905507ull);
    word0 = 6302840u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 396067u);
        store<U32>(arg2, 0, 15u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6302844u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 3993
U32 localization3993(U32 input) {
    U32 scratch1 = 0, value2 = 0, scratch3 = 0, scratch4 = 0, scratch5 = 0, value6 = 0;
    U32 framebase;
    U32 value7 = 0, value8 = 0, value9 = 0, frame = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    U32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    U32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0;
    U32 value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0, value48 = 0;
    U32 value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0, value54 = 0;
    U32 value55 = 0, value56 = 0, value57 = 0, value58 = 0, value59 = 0, value60 = 0;
    U32 value61 = 0, value62 = 0, value63 = 0, value64 = 0, value65 = 0, value66 = 0;
    U32 value67 = 0, value68 = 0, value69 = 0, value70 = 0, value71 = 0, value72 = 0;
    U32 value73 = 0, value74 = 0, value75 = 0, value76 = 0, value77 = 0, value78 = 0;
    U32 value79 = 0, value80 = 0, value81 = 0, value82 = 0, value83 = 0, value84 = 0;
    U32 value85 = 0, value86 = 0, value87 = 0, value88 = 0, value89 = 0, value90 = 0;
    U32 value91 = 0, value92 = 0, value93 = 0, value94 = 0, value95 = 0, value96 = 0;
    U32 value97 = 0, value98 = 0, value99 = 0, value100 = 0, value101 = 0, value102 = 0;
    U32 value103 = 0, value104 = 0, value105 = 0, value106 = 0, value107 = 0, value108 = 0;
    U32 value109 = 0, value110 = 0, value111 = 0, value112 = 0, value113 = 0, value114 = 0;
    U32 value115 = 0, value116 = 0, value117 = 0, value118 = 0, value119 = 0, value120 = 0;
    U32 value121 = 0, value122 = 0, value123 = 0, value124 = 0, value125 = 0, value126 = 0;
    U32 value127 = 0, value128 = 0, value129 = 0, value130 = 0, value131 = 0, value132 = 0;
    U32 value133 = 0, value134 = 0, value135 = 0, value136 = 0, value137 = 0, value138 = 0;
    U32 value139 = 0, value140 = 0, value141 = 0, value142 = 0, value143 = 0, value144 = 0;
    U32 value145 = 0, value146 = 0, value147 = 0, value148 = 0, value149 = 0, value150 = 0;
    U32 value151 = 0, value152 = 0, value153 = 0, value154 = 0, value155 = 0, value156 = 0;
    U32 value157 = 0, value158 = 0, value159 = 0, value160 = 0, value161 = 0, value162 = 0;
    U32 value163 = 0, value164 = 0, value165 = 0, value166 = 0, value167 = 0, value168 = 0;
    U32 value169 = 0, value170 = 0, value171 = 0, value172 = 0, value173 = 0, value174 = 0;
    U32 value175 = 0, value176 = 0, value177 = 0, value178 = 0, value179 = 0, value180 = 0;
    U32 value181 = 0, value182 = 0, value183 = 0, value184 = 0, value185 = 0, value186 = 0;
    U32 value187 = 0, value188 = 0, value189 = 0, value190 = 0, value191 = 0, value192 = 0;
    U32 value193 = 0, value194 = 0, value195 = 0, value196 = 0, value197 = 0, value198 = 0;
    U32 value199 = 0, value200 = 0, value201 = 0, value202 = 0, value203 = 0, value204 = 0;
    U32 value205 = 0, value206 = 0, value207 = 0, value208 = 0, value209 = 0, value210 = 0;
    U32 value211 = 0, value212 = 0, value213 = 0, value214 = 0, value215 = 0, value216 = 0;
    U32 word0, word1, word2;
    U64 value217 = 0, value218 = 0;
    F64 time_ms;
    F64 time_ms2;
    frame = clientmem::pushframe(62160);
    if (!(!(U32(load<U8>(6302824u, 0)) & 1u))) goto branch2;
    scratch3 = clientmem::pushframe(336);
    if (!load<U8>(5402308u, 0)) {
        framebase = clientmem::pushframe(16);
        do {
            input = value2 * 48u;
            store<U8>((input + 5401523u), 0u, 0u);
            store<U8>((input + 5401508u), 0u, 0u);
            store<U8>((input + 5401500u), 0u, 0u);
            store<U8>((input + 5401496u), 0u, 0u);
            store<U8>((input + 5401492u), 0u, 0u);
            store<U64>((input + 5401532u), 0u, 4719772410523796111ull);
            store<U16>((input + 5401528u), 0u, 0u);
            store<U32>((input + 5401524u), 0u, 16777215u);
            store<U8>((input + 5401512u), 0u, 0u);
            ++value2;
            word0 = value2;
        } while (word0 != 17u);
        do {
            value2 = scratch1 * 48u;
            input = value2 + 5401492u;
            scratch5 = value2 + 5401536u;
            if (load<F32>(scratch5, 0) == 12.0f) goto done6;
            store<U32>(scratch5, 0, 1094713344u);
            if (load<U8>(input, 4)) {
                store<U8>(input, 4, 0u);
            }
            value2 = value2 + 5401508u;
            word0 = value2;
            if (!load<U8>(word0, 0)) goto done6;
            store<U8>(value2, 0, 0u);
        done6:;
            store<F64>(framebase, 0, (load<F64>(((scratch1 << 3) + 4430144u), 0u)));
            strings539(input, 364969u, framebase);
            ++scratch1;
            word0 = scratch1;
        } while (word0 != 17u);
        clientmem::popframe(framebase, 16);
        store<U8>(5402308u, 0, 1u);
    }
    if (!load<U8>(5402352u, 0)) {
        store<U8>(5402352u, 0, 1u);
    }
    initpetals();
    initpetals();
    input = load<U32>(5719288u, 0);
    store<U64>(scratch3, 281, 0ull);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 75u);
    store<U64>(scratch3, 274, 0ull);
    scratch1 = reinterpret_cast<U32(*)(U32)>(input)((scratch3 + 272u));
    input = load<U32>(5402320u, 0);
    store<U32>(5402320u, 0, scratch1);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 331u);
    value2 = scratch3 + 272u;
    input = value2 | 2u;
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)(value2);
    scratch1 = load<U32>(5402324u, 0);
    store<U32>(5402324u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 587u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    scratch1 = load<U32>(5402328u, 0);
    store<U32>(5402328u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 843u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    scratch1 = load<U32>(5402332u, 0);
    store<U32>(5402332u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 1099u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    scratch1 = load<U32>(5402336u, 0);
    store<U32>(5402336u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 1355u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    scratch1 = load<U32>(5402340u, 0);
    store<U32>(5402340u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 1611u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    value2 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    scratch1 = load<U32>(5402344u, 0);
    store<U32>(5402344u, 0, value2);
    if (scratch1) {
        word0 = scratch1;
        word1 = load<U32>(scratch1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    initpetals();
    initpetals();
    scratch1 = load<U32>(5719288u, 0);
    store<U8>(scratch3, 296, 0u);
    store<U32>(scratch3, 292, 0u);
    store<U16>(scratch3, 272, 1867u);
    store<U64>(input, 7, 0ull);
    store<U64>(input, 0, 0ull);
    scratch1 = reinterpret_cast<U32(*)(U32)>(scratch1)((scratch3 + 272u));
    input = load<U32>(5402348u, 0);
    store<U32>(5402348u, 0, scratch1);
    if (input) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (!load<U8>(5402624u, 0)) {
        store<U64>(5402389u, 0, 0ull);
        store<U64>(5402384u, 0, 0ull);
        store<U64>(5402376u, 0, 0ull);
        store<U64>(5402368u, 0, 0ull);
        store<U64>(5402400u, 0, 0ull);
        store<U64>(5402408u, 0, 0ull);
        store<U64>(5402416u, 0, 0ull);
        store<U64>(5402421u, 0, 0ull);
        store<U64>(5402432u, 0, 0ull);
        store<U64>(5402440u, 0, 0ull);
        store<U64>(5402448u, 0, 0ull);
        store<U64>(5402453u, 0, 0ull);
        store<U64>(5402464u, 0, 0ull);
        store<U64>(5402472u, 0, 0ull);
        store<U64>(5402480u, 0, 0ull);
        store<U64>(5402485u, 0, 0ull);
        store<U64>(5402517u, 0, 0ull);
        store<U64>(5402512u, 0, 0ull);
        store<U64>(5402504u, 0, 0ull);
        store<U64>(5402496u, 0, 0ull);
        store<U64>(5402549u, 0, 0ull);
        store<U64>(5402544u, 0, 0ull);
        store<U64>(5402536u, 0, 0ull);
        store<U64>(5402528u, 0, 0ull);
        store<U64>(5402560u, 0, 0ull);
        store<U64>(5402568u, 0, 0ull);
        store<U64>(5402576u, 0, 0ull);
        store<U64>(5402581u, 0, 0ull);
        store<U64>(5402592u, 0, 0ull);
        store<U64>(5402600u, 0, 0ull);
        store<U64>(5402608u, 0, 0ull);
        store<U64>(5402613u, 0, 0ull);
        store<U8>(5402624u, 0, 1u);
    }
    value9 = frame + 15336u;
    store<U64>(scratch3, 32, 0ull);
    time_ms = clockms();
    scratch1 = scratch3 + 64u;
    store<U32>(scratch3, 80, scratch1);
    store<U32>(scratch3, 68, 633u);
    store<U32>(scratch1, 0, 4429056u);
    store<U32>(scratch3, 56, 0u);
    store<U64>(scratch3, 48, 0ull);
    scratch5 = scratch3 + 120u;
    store<U32>(scratch3, 136, scratch5);
    store<U32>(scratch3, 124, 633u);
    store<U32>(scratch5, 0, 4429056u);
    store<U32>(scratch3, 12, 633u);
    store<U32>(scratch3, 8, 4429056u);
    store<F64>(scratch3, 32, time_ms);
    store<U64>(scratch3, 40, 4417130516512768000ull);
    store<U64>(scratch3, 96, 4417130516512768000ull);
    store<F64>(scratch3, 88, time_ms);
    store<U32>(scratch3, 24, (scratch3 + 8u));
    scratch4 = scratch3 + 240u;
    store<U32>(scratch3, 256, scratch4);
    store<U32>(scratch3, 244, 633u);
    store<U32>(scratch4, 0, 4429056u);
    store<U64>(scratch3, 216, 4417130516512768000ull);
    store<F64>(scratch3, 208, time_ms);
    store<U32>(scratch3, 112, 0u);
    store<U64>(scratch3, 104, 0ull);
    store<U32>(scratch3, 232, 0u);
    store<U64>(scratch3, 224, 0ull);
    store<U32>(scratch3, 296, 0u);
    store<U64>(scratch3, 288, 0ull);
    input = scratch3 + 304u;
    store<U32>(scratch3, 320, input);
    store<U64>(scratch3, 280, 4417130516512768000ull);
    store<F64>(scratch3, 272, time_ms);
    store<U32>(input, 0, 4429056u);
    store<U32>(input, 4, load<U32>(scratch4, 4));
    store<U32>(scratch3, 176, load<U32>(scratch3, 296));
    store<U64>(scratch3, 168, load<U64>(scratch3, 288));
    store<U64>(scratch3, 160, load<U64>(scratch3, 280));
    store<U64>(scratch3, 292, 0ull);
    store<U32>(scratch3, 288, 0u);
    store<U64>(scratch3, 152, load<U64>(scratch3, 272));
    value6 = scratch3 + 184u;
    value2 = load<U32>(scratch3, 320);
    word0 = value2;
    if (!word0) {
        store<U32>(scratch3, 200, 0u);
        goto done18;
    }
    if (input == value2) {
        store<U32>(scratch3, 200, value6);
        word0 = input;
        word1 = value6;
        word2 = load<U32>(scratch3, 304);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value2 = load<U32>(scratch3, 320);
        word1 = value2;
        if (input == word1) {
            word0 = load<U32>(scratch3, 304) + 16u;
            goto done21;
        }
        if (!value2) goto done18;
        input = value2;
        word0 = load<U32>(input, 0) + 20u;
    done21:;
        value2 = word0;
        word0 = input;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done18;
    }
    store<U32>(scratch3, 320, 0u);
    store<U32>(scratch3, 200, value2);
done18:;
    store<U32>(scratch3, 288, 0u);
    freeblock(load<U32>(scratch3, 296));
    input = load<U32>(scratch3, 256);
    if (scratch4 == input) {
        word0 = load<U32>(scratch3, 240) + 16u;
        goto done24;
    }
    if (input) {
        scratch4 = input;
        word0 = load<U32>(scratch4, 0) + 20u;
    done24:;
        input = word0;
        word0 = scratch4;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    input = 0u;
    store<U32>(scratch3, 224, 0u);
    freeblock(load<U32>(scratch3, 232));
    value217 = load<U64>(scratch3, 160);
    store<U64>(scratch3, 224, value217);
    value11 = load<U32>(scratch3, 168);
    store<U32>(scratch3, 232, value11);
    value12 = load<U32>(scratch3, 172);
    store<U32>(scratch3, 236, value12);
    value13 = load<U32>(scratch3, 176);
    store<U32>(scratch3, 240, value13);
    store<U32>(scratch3, 168, 0u);
    store<U64>(scratch3, 172, 0ull);
    value218 = load<U64>(scratch3, 152);
    store<U64>(scratch3, 216, value218);
    scratch4 = scratch3 + 248u;
    value2 = load<U32>(scratch3, 200);
    word0 = value2;
    if (!word0) {
        store<U32>(scratch3, 264, 0u);
        goto done26;
    }
    if (value2 == value6) {
        store<U32>(scratch3, 264, scratch4);
        word0 = value6;
        word1 = scratch4;
        word2 = load<U32>(scratch3, 184);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        input = load<U32>(scratch3, 264);
        value13 = load<U32>(scratch3, 240);
        value12 = load<U32>(scratch3, 236);
        value11 = load<U32>(scratch3, 232);
        value217 = load<U64>(scratch3, 224);
        value218 = load<U64>(scratch3, 216);
        goto done26;
    }
    store<U32>(scratch3, 200, 0u);
    store<U32>(scratch3, 264, value2);
    input = value2;
done26:;
    store<U32>(scratch3, 304, value13);
    store<U32>(scratch3, 300, value12);
    store<U32>(scratch3, 296, value11);
    store<U64>(scratch3, 288, value217);
    store<U64>(scratch3, 280, value218);
    value2 = 0u;
    store<U32>(scratch3, 240, 0u);
    store<U64>(scratch3, 232, 0ull);
    value7 = scratch3 + 312u;
    if (!input) {
        store<U32>(scratch3, 328, 0u);
        goto done29;
    }
    if (input == scratch4) {
        store<U32>(scratch3, 328, value7);
        word0 = scratch4;
        word1 = value7;
        word2 = load<U32>(scratch3, 248);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value2 = load<U32>(scratch3, 328);
        value13 = load<U32>(scratch3, 304);
        value12 = load<U32>(scratch3, 300);
        value11 = load<U32>(scratch3, 296);
        value217 = load<U64>(scratch3, 288);
        value218 = load<U64>(scratch3, 280);
        goto done29;
    }
    store<U32>(scratch3, 264, 0u);
    store<U32>(scratch3, 328, input);
    value2 = input;
done29:;
    store<U32>(value9, 40, value13);
    store<U32>(value9, 36, value12);
    store<U32>(value9, 32, value11);
    store<U64>(value9, 24, value217);
    store<U64>(value9, 16, value218);
    store<U32>(scratch3, 304, 0u);
    store<U64>(scratch3, 296, 0ull);
    if (!value2) {
        store<U32>((value9 + 64u), 0u, 0u);
        goto done32;
    }
    if (value2 == value7) {
        input = value9 + 48u;
        store<U32>(value9, 64, input);
        word0 = value7;
        word1 = input;
        word2 = load<U32>(scratch3, 312);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        input = load<U32>(scratch3, 328);
        if (value7 == input) {
            word0 = load<U32>(scratch3, 312) + 16u;
            goto done35;
        }
        if (!input) goto done32;
        value7 = input;
        word0 = load<U32>(value7, 0) + 20u;
    done35:;
        input = word0;
        word0 = value7;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done32;
    }
    store<U32>(value9, 64, value2);
    store<U32>(scratch3, 328, 0u);
done32:;
    store<U32>(scratch3, 296, 0u);
    freeblock(load<U32>(scratch3, 304));
    input = load<U32>(scratch3, 264);
    if (scratch4 == input) {
        word0 = load<U32>(scratch3, 248) + 16u;
        goto done38;
    }
    if (input) {
        scratch4 = input;
        word0 = load<U32>(scratch4, 0) + 20u;
    done38:;
        input = word0;
        word0 = scratch4;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch3, 232, 0u);
    freeblock(load<U32>(scratch3, 240));
    input = load<U32>(scratch3, 200);
    if (value6 == input) {
        word0 = load<U32>(scratch3, 184) + 16u;
        goto done41;
    }
    if (input) {
        value6 = input;
        word0 = load<U32>(value6, 0) + 20u;
    done41:;
        input = word0;
        word0 = value6;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch3, 168, 0u);
    freeblock(load<U32>(scratch3, 176));
    input = load<U32>(scratch3, 136);
    if (scratch5 == input) {
        word0 = load<U32>(scratch3, 120) + 16u;
        goto done44;
    }
    if (input) {
        scratch5 = input;
        word0 = load<U32>(scratch5, 0) + 20u;
    done44:;
        input = word0;
        word0 = scratch5;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch3, 104, 0u);
    freeblock(load<U32>(scratch3, 112));
    input = load<U32>(scratch3, 80);
    if (scratch1 == input) {
        word0 = load<U32>(scratch3, 64) + 16u;
        goto done47;
    }
    if (input) {
        scratch1 = input;
        word0 = load<U32>(scratch1, 0) + 20u;
    done47:;
        input = word0;
        word0 = scratch1;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch3, 48, 0u);
    freeblock(load<U32>(scratch3, 56));
    scratch4 = load<U32>(scratch3, 24);
    if (scratch4 == (scratch3 + 8u)) {
        scratch4 = scratch3 + 8u;
        word0 = load<U32>(scratch3, 8) + 16u;
        goto done50;
    }
    if (scratch4) {
        word0 = load<U32>(scratch4, 0) + 20u;
    done50:;
        input = word0;
        word0 = scratch4;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(scratch3, 336);
    scratch1 = clientmem::pushframe(10928);
    store<U8>(frame, 15332, 0u);
    store<U8>(frame, 14988, 0u);
    store<U32>(frame, 14984, 1u);
    store<U8>(frame, 0, 0u);
    value199 = frame + 8u;
    value125 = scratch1 + 9300u;
    value187 = scratch1 + 9292u;
    value126 = scratch1 + 9288u;
    value43 = scratch1 + 9268u;
    value127 = scratch1 + 9256u;
    value123 = scratch1 + 8624u;
    value128 = scratch1 + 8264u;
    value180 = scratch1 + 7632u;
    value188 = scratch1 + 9624u;
    value189 = scratch1 + 9616u;
    input = scratch1 + 9612u;
    value129 = scratch1 + 10280u;
    value200 = scratch1 + 9648u;
    value130 = scratch1 + 8256u;
    value190 = scratch1 + 10920u;
    value191 = scratch1 + 10724u;
    value201 = (scratch1 + 10288u) | 4u;
    value44 = scratch1 + 7593u;
    value131 = scratch1 + 7576u;
    value202 = scratch1 + 6944u;
    value45 = scratch1 + 6920u;
    value27 = scratch1 + 6876u;
    value132 = scratch1 + 6852u;
    value46 = scratch1 + 6840u;
    value47 = scratch1 + 6820u;
    value133 = scratch1 + 6800u;
    value48 = scratch1 + 6788u;
    value49 = scratch1 + 6768u;
    value134 = scratch1 + 6756u;
    value135 = scratch1 + 6740u;
    value50 = scratch1 + 6728u;
    value51 = scratch1 + 6708u;
    value52 = scratch1 + 6696u;
    value22 = scratch1 + 6664u;
    value53 = scratch1 + 9561u;
    value136 = scratch1 + 9544u;
    value203 = scratch1 + 8912u;
    value28 = scratch1 + 8888u;
    value29 = scratch1 + 8844u;
    scratch5 = scratch1 + 8820u;
    value54 = scratch1 + 8808u;
    value55 = scratch1 + 8788u;
    value137 = scratch1 + 8768u;
    value56 = scratch1 + 8756u;
    value57 = scratch1 + 8736u;
    value138 = scratch1 + 8724u;
    value30 = scratch1 + 8708u;
    value58 = scratch1 + 8696u;
    value59 = scratch1 + 8676u;
    value60 = scratch1 + 8664u;
    value7 = scratch1 + 8632u;
    value61 = scratch1 + 8577u;
    value139 = scratch1 + 8560u;
    value204 = scratch1 + 7928u;
    value42 = scratch1 + 7904u;
    value31 = scratch1 + 7860u;
    value11 = scratch1 + 7836u;
    value62 = scratch1 + 7824u;
    value63 = scratch1 + 7804u;
    value140 = scratch1 + 7784u;
    value64 = scratch1 + 7772u;
    value65 = scratch1 + 7752u;
    value141 = scratch1 + 7740u;
    value142 = scratch1 + 7724u;
    value66 = scratch1 + 7712u;
    value67 = scratch1 + 7692u;
    value68 = scratch1 + 7680u;
    value20 = scratch1 + 7648u;
    value69 = scratch1 + 6601u;
    value143 = scratch1 + 6584u;
    value205 = scratch1 + 5952u;
    value70 = scratch1 + 5928u;
    value32 = scratch1 + 5884u;
    value144 = scratch1 + 5860u;
    value71 = scratch1 + 5848u;
    value72 = scratch1 + 5828u;
    value145 = scratch1 + 5808u;
    value73 = scratch1 + 5796u;
    value74 = scratch1 + 5776u;
    value146 = scratch1 + 5764u;
    value147 = scratch1 + 5748u;
    value75 = scratch1 + 5736u;
    value76 = scratch1 + 5716u;
    value77 = scratch1 + 5704u;
    value23 = scratch1 + 5672u;
    value181 = scratch1 + 5625u;
    value148 = scratch1 + 5608u;
    value206 = scratch1 + 4976u;
    value78 = scratch1 + 4952u;
    value33 = scratch1 + 4908u;
    value149 = scratch1 + 4884u;
    value79 = scratch1 + 4872u;
    value80 = scratch1 + 4852u;
    value150 = scratch1 + 4832u;
    value81 = scratch1 + 4820u;
    value82 = scratch1 + 4800u;
    value151 = scratch1 + 4788u;
    value152 = scratch1 + 4772u;
    value83 = scratch1 + 4760u;
    value84 = scratch1 + 4740u;
    value85 = scratch1 + 4728u;
    value24 = scratch1 + 4696u;
    value153 = scratch1 + 9528u;
    value207 = scratch1 + 8896u;
    value86 = scratch1 + 8872u;
    value34 = scratch1 + 8828u;
    value154 = scratch1 + 8804u;
    value87 = scratch1 + 8792u;
    value88 = scratch1 + 8772u;
    value155 = scratch1 + 8752u;
    value89 = scratch1 + 8740u;
    value90 = scratch1 + 8720u;
    value156 = scratch1 + 8692u;
    value91 = scratch1 + 8680u;
    value92 = scratch1 + 8660u;
    value93 = scratch1 + 8648u;
    scratch3 = scratch1 + 8616u;
    value157 = scratch1 + 4664u;
    value208 = scratch1 + 4032u;
    value94 = scratch1 + 4008u;
    value35 = scratch1 + 3964u;
    value158 = scratch1 + 3940u;
    value95 = scratch1 + 3928u;
    value96 = scratch1 + 3908u;
    value159 = scratch1 + 3888u;
    value97 = scratch1 + 3876u;
    value98 = scratch1 + 3856u;
    value160 = scratch1 + 3844u;
    value161 = scratch1 + 3828u;
    value99 = scratch1 + 3816u;
    value100 = scratch1 + 3796u;
    value101 = scratch1 + 3784u;
    value25 = scratch1 + 3752u;
    value36 = scratch1 + 9520u;
    value12 = scratch1 + 8864u;
    value37 = scratch1 + 8796u;
    value13 = scratch1 + 8784u;
    value14 = scratch1 + 8764u;
    value38 = scratch1 + 8744u;
    value15 = scratch1 + 8732u;
    value16 = scratch1 + 8712u;
    value39 = scratch1 + 8700u;
    value40 = scratch1 + 8684u;
    value17 = scratch1 + 8672u;
    value18 = scratch1 + 8652u;
    value19 = scratch1 + 8640u;
    value162 = scratch1 + 8536u;
    value102 = scratch1 + 7880u;
    value163 = scratch1 + 7812u;
    value103 = scratch1 + 7800u;
    value104 = scratch1 + 7780u;
    value164 = scratch1 + 7760u;
    value105 = scratch1 + 7748u;
    value106 = scratch1 + 7728u;
    value165 = scratch1 + 7716u;
    value166 = scratch1 + 7700u;
    value107 = scratch1 + 7688u;
    value108 = scratch1 + 7668u;
    value109 = scratch1 + 7656u;
    value167 = scratch1 + 3728u;
    value209 = scratch1 + 3096u;
    value110 = scratch1 + 3072u;
    value41 = scratch1 + 3028u;
    value168 = scratch1 + 3004u;
    value111 = scratch1 + 2992u;
    value112 = scratch1 + 2972u;
    value169 = scratch1 + 2952u;
    value113 = scratch1 + 2940u;
    value114 = scratch1 + 2920u;
    value170 = scratch1 + 2908u;
    value171 = scratch1 + 2892u;
    value115 = scratch1 + 2880u;
    value116 = scratch1 + 2860u;
    value117 = scratch1 + 2848u;
    value182 = scratch1 + 2144u;
    value172 = scratch1 + 2100u;
    value192 = scratch1 + 2800u;
    value210 = scratch1 + 2172u;
    value211 = scratch1 + 2168u;
    value183 = scratch1 + 2104u;
    value193 = scratch1 + 2092u;
    value194 = scratch1 + 2076u;
    value173 = scratch1 + 2064u;
    value184 = scratch1 + 2044u;
    value195 = scratch1 + 2024u;
    value174 = scratch1 + 2012u;
    value185 = scratch1 + 1992u;
    value196 = scratch1 + 1980u;
    value197 = scratch1 + 1964u;
    value175 = scratch1 + 1952u;
    value186 = scratch1 + 1932u;
    value124 = scratch1 + 1920u;
    value212 = scratch1 + 1728u;
    value176 = scratch1 + 1700u;
    value118 = scratch1 + 1688u;
    value119 = scratch1 + 1668u;
    value177 = scratch1 + 1656u;
    value213 = scratch1 + 1024u;
    value214 = scratch1 + 320u;
    value120 = scratch1 + 72u;
    value26 = scratch1 + 40u;
    value178 = scratch1 + 2132u;
    value198 = scratch1 + 2604u;
repeat54:;
    value2 = load<U32>(5989544u, 0);
    store<U8>(scratch1, 1916, 1u);
    store<U32>(5989544u, 0, (value2 + 1u));
    store<U32>(scratch1, 1912, 4294967295u);
    store<U8>(scratch1, 1908, 0u);
    store<U8>(scratch1, 1904, 0u);
    store<U8>(scratch1, 1900, 0u);
    store<U64>(scratch1, 1892, 3212836864ull);
    store<U16>(scratch1, 1888, 257u);
    store<U32>(scratch1, 1920, 5989544u);
    store<U32>(scratch1, 1928, 0u);
    value2 = load<U32>(5989552u, 0);
    store<U32>(scratch1, 1924, value2);
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value124);
    }
    if (value2) {
        store<U32>(value2, 8, value124);
    }
    store<U32>(5989552u, 0, value124);
    store<U8>(scratch1, 1963, 0u);
    store<U8>(scratch1, 1948, 0u);
    store<U8>(scratch1, 1940, 0u);
    store<U8>(scratch1, 1936, 0u);
    store<U8>(scratch1, 1932, 0u);
    store<U8>(scratch1, 2023, 2u);
    store<U8>(scratch1, 2008, 0u);
    store<U8>(scratch1, 2000, 0u);
    store<U8>(scratch1, 1996, 0u);
    store<U8>(scratch1, 1992, 0u);
    store<U32>(scratch1, 1988, 0u);
    store<U64>(scratch1, 1980, 4294967296ull);
    store<U64>(scratch1, 1972, 4719772410523796111ull);
    store<U16>(scratch1, 1968, 0u);
    store<U32>(scratch1, 1964, 16777215u);
    store<U8>(scratch1, 1952, 0u);
    store<U16>(scratch1, 2012, 30770u);
    store<U8>(scratch1, 2014, 0u);
    store<U8>(scratch1, 2044, 0u);
    store<U8>(scratch1, 2048, 0u);
    store<U8>(scratch1, 2052, 0u);
    store<U8>(scratch1, 2060, 0u);
    store<U8>(scratch1, 2075, 0u);
    store<U32>(scratch1, 2024, 16777215u);
    store<U16>(scratch1, 2028, 0u);
    store<U64>(scratch1, 2032, 4719772410523796111ull);
    store<U32>(scratch1, 2040, 0u);
    store<U8>(scratch1, 2128, 0u);
    store<U32>(scratch1, 2124, 0u);
    store<U64>(scratch1, 2084, 4719772410523796111ull);
    store<U16>(scratch1, 2080, 0u);
    store<U32>(scratch1, 2076, 16777215u);
    store<U8>(scratch1, 2064, 0u);
    store<U8>(value183, 16, 0u);
    store<U64>(value183, 8, 0ull);
    store<U64>(value183, 0, 0ull);
    store<U64>(value178, 21, 0ull);
    store<U64>(value178, 16, 0ull);
    store<U64>(value178, 8, 0ull);
    store<U64>(value178, 0, 0ull);
    store<U16>(value193, 8, 0u);
    store<U64>(value193, 0, 0ull);
    value2 = scratch1 + 1896u;
    store<U16>(value2, 0, ((value121 << 8) | 75u));
    store<U32>(scratch1, 2168, 443412u);
    store<U8>(scratch1, 1916, 1u);
    store<U32>(scratch1, 1892, 1114636288u);
    owners424(value210);
    store<U32>(value198, 3, 0u);
    store<U32>(value198, 0, 0u);
    store<U32>(scratch1, 2792, 0u);
    store<U32>(scratch1, 2744, 0u);
    store<U64>(scratch1, 2736, 0ull);
    store<U32>(scratch1, 2688, 0u);
    store<U64>(scratch1, 2680, 0ull);
    store<U32>(scratch1, 2632, 0u);
    store<U64>(scratch1, 2624, 0ull);
    store<U32>(scratch1, 2616, 4294967295u);
    store<U8>(scratch1, 2613, 0u);
    store<U16>(scratch1, 2611, 257u);
    store<U16>(scratch1, 2796, 0u);
    store<U32>(scratch1, 2168, 4428252u);
    time_ms2 = clockms();
    store<U8>(scratch1, 2808, value121);
    store<F64>(scratch1, 2800, time_ms2);
    store<U32>(value7, 0, (load<U32>((scratch1 + 1912u), 0u)));
    store<U64>(value123, 0, (load<U64>((scratch1 + 1904u), 0u)));
    store<U64>(scratch3, 0, load<U64>(value2, 0));
    store<U64>(scratch1, 8608, load<U64>(scratch1, 1888));
    store<U8>(scratch1, 8636, U32(load<U8>(scratch1, 1916)));
    scratch4 = load<U32>(scratch1, 1920);
    store<U32>(scratch1, 8640, scratch4);
    value6 = load<U32>(scratch1, 1928);
    store<U32>(scratch1, 8648, value6);
    value2 = load<U32>(scratch1, 1924);
    store<U32>(scratch1, 8644, value2);
    if (value6) {
        store<U32>(value6, 4, value19);
        value2 = load<U32>(scratch1, 8644);
    }
    if (value2) {
        store<U32>(value2, 8, value19);
    }
    if (!scratch4) goto done59;
    if (value124 == load<U32>(scratch4, 4)) {
        store<U32>(scratch4, 4, value19);
    }
    if (load<U32>(scratch4, 8) != value124) goto done59;
    store<U32>(scratch4, 8, value19);
done59:;
    store<U32>(scratch1, 1928, 0u);
    store<U64>(scratch1, 1920, 0ull);
    store<U8>(value18, 16, U32(load<U8>(value186, 16)));
    store<U64>(value18, 8, load<U64>(value186, 8));
    store<U64>(value18, 0, load<U64>(value186, 0));
    store<U32>(value17, 8, load<U32>(value175, 8));
    store<U64>(value17, 0, load<U64>(value175, 0));
    store<U64>(value175, 0, 0ull);
    store<U32>(value175, 8, 0u);
    store<U64>(value40, 8, load<U64>(value197, 8));
    store<U64>(value40, 0, load<U64>(value197, 0));
    store<U32>(value39, 8, load<U32>(value196, 8));
    store<U64>(value39, 0, load<U64>(value196, 0));
    store<U8>(value16, 16, U32(load<U8>(value185, 16)));
    store<U64>(value16, 8, load<U64>(value185, 8));
    store<U64>(value16, 0, load<U64>(value185, 0));
    store<U32>(value15, 8, load<U32>(value174, 8));
    store<U64>(value15, 0, load<U64>(value174, 0));
    store<U64>(value174, 0, 0ull);
    store<U32>(value174, 8, 0u);
    store<U64>(value38, 8, load<U64>(value195, 8));
    store<U64>(value38, 0, load<U64>(value195, 0));
    store<F32>(scratch1, 8760, load<F32>(scratch1, 2040));
    store<U8>(value14, 16, U32(load<U8>(value184, 16)));
    store<U64>(value14, 8, load<U64>(value184, 8));
    store<U64>(value14, 0, load<U64>(value184, 0));
    store<U32>(value13, 8, load<U32>(value173, 8));
    store<U64>(value13, 0, load<U64>(value173, 0));
    store<U64>(value173, 0, 0ull);
    store<U32>(value173, 8, 0u);
    store<U64>(value37, 8, load<U64>(value194, 8));
    store<U64>(value37, 0, load<U64>(value194, 0));
    store<F32>(scratch1, 8812, load<F32>(scratch1, 2092));
    value2 = load<U32>(scratch1, 2096);
    store<U32>(scratch1, 2096, 0u);
    store<U32>(scratch1, 8816, value2);
    store<U64>(scratch5, 21, load<U64>(value172, 21));
    store<U64>(scratch5, 16, load<U64>(value172, 16));
    store<U64>(scratch5, 8, load<U64>(value172, 8));
    store<U64>(scratch5, 0, load<U64>(value172, 0));
    value217 = load<U64>(scratch1, 2136);
    store<U64>(scratch1, 2136, 0ull);
    store<U32>(scratch1, 8852, load<U32>(scratch1, 2132));
    store<U32>(scratch1, 2132, 0u);
    store<U64>(scratch1, 8856, value217);
    store<U64>(value12, 8, load<U64>(value182, 8));
    store<U64>(value12, 0, load<U64>(value182, 0));
    store<U16>(value12, 16, U32(load<U16>(value182, 16)));
    value8 = recordwriters367(value28, value211);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 9516, U32(load<U16>(scratch1, 2796)));
    store<U8>(value36, 8, U32(load<U8>(value192, 8)));
    store<U64>(value36, 0, load<U64>(value192, 0));
    value21 = scratch1 + 2840u;
    store<U32>(value21, 0, load<U32>(value7, 0));
    value122 = scratch1 + 2832u;
    store<U64>(value122, 0, load<U64>(value123, 0));
    value179 = scratch1 + 2824u;
    store<U64>(value179, 0, load<U64>(scratch3, 0));
    store<U64>(scratch1, 2816, load<U64>(scratch1, 8608));
    store<U8>(scratch1, 2844, U32(load<U8>(scratch1, 8636)));
    value2 = load<U32>(scratch1, 8640);
    store<U32>(scratch1, 2848, value2);
    scratch4 = load<U32>(scratch1, 8648);
    store<U32>(scratch1, 2856, scratch4);
    value6 = load<U32>(scratch1, 8644);
    store<U32>(scratch1, 2852, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value117);
    }
    if (value6) {
        store<U32>(value6, 8, value117);
    }
    if (!value2) goto done63;
    if (value19 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value117);
    }
    if (load<U32>(value2, 8) != value19) goto done63;
    store<U32>(value2, 8, value117);
done63:;
    store<U32>(scratch1, 8648, 0u);
    store<U64>(scratch1, 8640, 0ull);
    store<U8>(value116, 16, U32(load<U8>(value18, 16)));
    store<U64>(value116, 8, load<U64>(value18, 8));
    store<U64>(value116, 0, load<U64>(value18, 0));
    store<U32>(value115, 8, load<U32>(value17, 8));
    store<U64>(value115, 0, load<U64>(value17, 0));
    store<U64>(value17, 0, 0ull);
    store<U32>(value17, 8, 0u);
    store<U64>(value171, 8, load<U64>(value40, 8));
    store<U64>(value171, 0, load<U64>(value40, 0));
    store<U32>(value170, 8, load<U32>(value39, 8));
    store<U64>(value170, 0, load<U64>(value39, 0));
    store<U8>(value114, 16, U32(load<U8>(value16, 16)));
    store<U64>(value114, 8, load<U64>(value16, 8));
    store<U64>(value114, 0, load<U64>(value16, 0));
    store<U32>(value113, 8, load<U32>(value15, 8));
    store<U64>(value113, 0, load<U64>(value15, 0));
    store<U64>(value15, 0, 0ull);
    store<U32>(value15, 8, 0u);
    store<U64>(value169, 8, load<U64>(value38, 8));
    store<U64>(value169, 0, load<U64>(value38, 0));
    store<F32>(scratch1, 2968, load<F32>(scratch1, 8760));
    store<U8>(value112, 16, U32(load<U8>(value14, 16)));
    store<U64>(value112, 8, load<U64>(value14, 8));
    store<U64>(value112, 0, load<U64>(value14, 0));
    store<U32>(value111, 8, load<U32>(value13, 8));
    store<U64>(value111, 0, load<U64>(value13, 0));
    store<U64>(value13, 0, 0ull);
    store<U32>(value13, 8, 0u);
    store<U64>(value168, 8, load<U64>(value37, 8));
    store<U64>(value168, 0, load<U64>(value37, 0));
    store<F32>(scratch1, 3020, load<F32>(scratch1, 8812));
    value2 = load<U32>(scratch1, 8816);
    store<U32>(scratch1, 8816, 0u);
    store<U32>(scratch1, 3024, value2);
    store<U64>(value41, 21, load<U64>(scratch5, 21));
    store<U64>(value41, 16, load<U64>(scratch5, 16));
    store<U64>(value41, 8, load<U64>(scratch5, 8));
    store<U64>(value41, 0, load<U64>(scratch5, 0));
    value217 = load<U64>(scratch1, 8856);
    store<U64>(scratch1, 8856, 0ull);
    store<U32>(scratch1, 3060, load<U32>(scratch1, 8852));
    store<U32>(scratch1, 8852, 0u);
    store<U64>(scratch1, 3064, value217);
    store<U64>(value110, 8, load<U64>(value12, 8));
    store<U64>(value110, 0, load<U64>(value12, 0));
    store<U16>(value110, 16, U32(load<U16>(value12, 16)));
    value8 = recordwriters367(value209, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 3724, U32(load<U16>(scratch1, 9516)));
    store<U8>(value167, 8, U32(load<U8>(value36, 8)));
    store<U64>(value167, 0, load<U64>(value36, 0));
    indirect538((scratch1 + 8608u));
    store<U32>(value20, 0, load<U32>(value21, 0));
    value21 = scratch1 + 7640u;
    store<U64>(value21, 0, load<U64>(value122, 0));
    store<U64>(value180, 0, load<U64>(value179, 0));
    store<U64>(scratch1, 7624, load<U64>(scratch1, 2816));
    store<U8>(scratch1, 7652, U32(load<U8>(scratch1, 2844)));
    value2 = load<U32>(scratch1, 2848);
    store<U32>(scratch1, 7656, value2);
    scratch4 = load<U32>(scratch1, 2856);
    store<U32>(scratch1, 7664, scratch4);
    value6 = load<U32>(scratch1, 2852);
    store<U32>(scratch1, 7660, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value109);
        value6 = load<U32>(scratch1, 7660);
    }
    if (value6) {
        store<U32>(value6, 8, value109);
    }
    if (!value2) goto done67;
    if (value117 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value109);
    }
    if (load<U32>(value2, 8) != value117) goto done67;
    store<U32>(value2, 8, value109);
done67:;
    store<U32>(scratch1, 2856, 0u);
    store<U64>(scratch1, 2848, 0ull);
    store<U8>(value108, 16, U32(load<U8>(value116, 16)));
    store<U64>(value108, 8, load<U64>(value116, 8));
    store<U64>(value108, 0, load<U64>(value116, 0));
    store<U32>(value107, 8, load<U32>(value115, 8));
    store<U64>(value107, 0, load<U64>(value115, 0));
    store<U64>(value115, 0, 0ull);
    store<U32>(value115, 8, 0u);
    store<U64>(value166, 8, load<U64>(value171, 8));
    store<U64>(value166, 0, load<U64>(value171, 0));
    store<U32>(value165, 8, load<U32>(value170, 8));
    store<U64>(value165, 0, load<U64>(value170, 0));
    store<U8>(value106, 16, U32(load<U8>(value114, 16)));
    store<U64>(value106, 8, load<U64>(value114, 8));
    store<U64>(value106, 0, load<U64>(value114, 0));
    store<U32>(value105, 8, load<U32>(value113, 8));
    store<U64>(value105, 0, load<U64>(value113, 0));
    store<U64>(value113, 0, 0ull);
    store<U32>(value113, 8, 0u);
    store<U64>(value164, 8, load<U64>(value169, 8));
    store<U64>(value164, 0, load<U64>(value169, 0));
    store<F32>(scratch1, 7776, load<F32>(scratch1, 2968));
    store<U8>(value104, 16, U32(load<U8>(value112, 16)));
    store<U64>(value104, 8, load<U64>(value112, 8));
    store<U64>(value104, 0, load<U64>(value112, 0));
    store<U32>(value103, 8, load<U32>(value111, 8));
    store<U64>(value103, 0, load<U64>(value111, 0));
    store<U64>(value111, 0, 0ull);
    store<U32>(value111, 8, 0u);
    store<U64>(value163, 8, load<U64>(value168, 8));
    store<U64>(value163, 0, load<U64>(value168, 0));
    store<F32>(scratch1, 7828, load<F32>(scratch1, 3020));
    value2 = load<U32>(scratch1, 3024);
    store<U32>(scratch1, 3024, 0u);
    store<U32>(scratch1, 7832, value2);
    store<U64>(value11, 21, load<U64>(value41, 21));
    store<U64>(value11, 16, load<U64>(value41, 16));
    store<U64>(value11, 8, load<U64>(value41, 8));
    store<U64>(value11, 0, load<U64>(value41, 0));
    value217 = load<U64>(scratch1, 3064);
    store<U64>(scratch1, 3064, 0ull);
    store<U32>(scratch1, 7868, load<U32>(scratch1, 3060));
    store<U32>(scratch1, 3060, 0u);
    store<U64>(scratch1, 7872, value217);
    store<U64>(value102, 8, load<U64>(value110, 8));
    store<U64>(value102, 0, load<U64>(value110, 0));
    store<U16>(value102, 16, U32(load<U16>(value110, 16)));
    value8 = recordwriters367(value42, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 8532, U32(load<U16>(scratch1, 3724)));
    store<U8>(value162, 8, U32(load<U8>(value167, 8)));
    store<U64>(value162, 0, load<U64>(value167, 0));
    store<U32>(value7, 0, load<U32>(value20, 0));
    store<U64>(value123, 0, load<U64>(value21, 0));
    store<U64>(scratch3, 0, load<U64>(value180, 0));
    store<U64>(scratch1, 8608, load<U64>(scratch1, 7624));
    store<U8>(scratch1, 8636, U32(load<U8>(scratch1, 7652)));
    value2 = load<U32>(scratch1, 7656);
    store<U32>(scratch1, 8640, value2);
    scratch4 = load<U32>(scratch1, 7664);
    store<U32>(scratch1, 8648, scratch4);
    value6 = load<U32>(scratch1, 7660);
    store<U32>(scratch1, 8644, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value19);
        value6 = load<U32>(scratch1, 8644);
    }
    if (value6) {
        store<U32>(value6, 8, value19);
    }
    if (!value2) goto done71;
    if (value109 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value19);
    }
    if (load<U32>(value2, 8) != value109) goto done71;
    store<U32>(value2, 8, value19);
done71:;
    store<U32>(scratch1, 7664, 0u);
    store<U64>(scratch1, 7656, 0ull);
    store<U8>(value18, 16, U32(load<U8>(value108, 16)));
    store<U64>(value18, 8, load<U64>(value108, 8));
    store<U64>(value18, 0, load<U64>(value108, 0));
    store<U32>(value17, 8, load<U32>(value107, 8));
    store<U64>(value17, 0, load<U64>(value107, 0));
    store<U64>(value107, 0, 0ull);
    store<U32>(value107, 8, 0u);
    store<U64>(value40, 8, load<U64>(value166, 8));
    store<U64>(value40, 0, load<U64>(value166, 0));
    store<U32>(value39, 8, load<U32>(value165, 8));
    store<U64>(value39, 0, load<U64>(value165, 0));
    store<U8>(value16, 16, U32(load<U8>(value106, 16)));
    store<U64>(value16, 8, load<U64>(value106, 8));
    store<U64>(value16, 0, load<U64>(value106, 0));
    store<U32>(value15, 8, load<U32>(value105, 8));
    store<U64>(value15, 0, load<U64>(value105, 0));
    store<U64>(value105, 0, 0ull);
    store<U32>(value105, 8, 0u);
    store<U64>(value38, 8, load<U64>(value164, 8));
    store<U64>(value38, 0, load<U64>(value164, 0));
    store<F32>(scratch1, 8760, load<F32>(scratch1, 7776));
    store<U8>(value14, 16, U32(load<U8>(value104, 16)));
    store<U64>(value14, 8, load<U64>(value104, 8));
    store<U64>(value14, 0, load<U64>(value104, 0));
    store<U32>(value13, 8, load<U32>(value103, 8));
    store<U64>(value13, 0, load<U64>(value103, 0));
    store<U64>(value103, 0, 0ull);
    store<U32>(value103, 8, 0u);
    store<U64>(value37, 8, load<U64>(value163, 8));
    store<U64>(value37, 0, load<U64>(value163, 0));
    store<F32>(scratch1, 8812, load<F32>(scratch1, 7828));
    value2 = load<U32>(scratch1, 7832);
    store<U32>(scratch1, 7832, 0u);
    store<U32>(scratch1, 8816, value2);
    store<U64>(scratch5, 21, load<U64>(value11, 21));
    store<U64>(scratch5, 16, load<U64>(value11, 16));
    store<U64>(scratch5, 8, load<U64>(value11, 8));
    store<U64>(scratch5, 0, load<U64>(value11, 0));
    value217 = load<U64>(scratch1, 7872);
    store<U64>(scratch1, 7872, 0ull);
    store<U32>(scratch1, 8852, load<U32>(scratch1, 7868));
    store<U32>(scratch1, 7868, 0u);
    store<U64>(scratch1, 8856, value217);
    store<U64>(value12, 8, load<U64>(value102, 8));
    store<U64>(value12, 0, load<U64>(value102, 0));
    store<U16>(value12, 16, U32(load<U16>(value102, 16)));
    value8 = recordwriters367(value28, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 9516, U32(load<U16>(scratch1, 8532)));
    store<U8>(value36, 8, U32(load<U8>(value162, 8)));
    store<U64>(value36, 0, load<U64>(value162, 0));
    store<U32>(value25, 24, load<U32>(value7, 0));
    store<U64>(value25, 16, load<U64>(value123, 0));
    store<U64>(value25, 8, load<U64>(scratch3, 0));
    store<U64>(value25, 0, load<U64>(scratch1, 8608));
    store<U8>(scratch1, 3780, U32(load<U8>(scratch1, 8636)));
    value2 = load<U32>(scratch1, 8640);
    store<U32>(scratch1, 3784, value2);
    scratch4 = load<U32>(scratch1, 8648);
    store<U32>(scratch1, 3792, scratch4);
    value6 = load<U32>(scratch1, 8644);
    store<U32>(scratch1, 3788, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value101);
    }
    if (value6) {
        store<U32>(value6, 8, value101);
    }
    if (!value2) goto done75;
    if (value19 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value101);
    }
    if (load<U32>(value2, 8) != value19) goto done75;
    store<U32>(value2, 8, value101);
done75:;
    store<U32>(scratch1, 8648, 0u);
    store<U64>(scratch1, 8640, 0ull);
    store<U8>(value100, 16, U32(load<U8>(value18, 16)));
    store<U64>(value100, 8, load<U64>(value18, 8));
    store<U64>(value100, 0, load<U64>(value18, 0));
    store<U32>(value99, 8, load<U32>(value17, 8));
    store<U64>(value99, 0, load<U64>(value17, 0));
    store<U64>(value17, 0, 0ull);
    store<U32>(value17, 8, 0u);
    store<U64>(value161, 8, load<U64>(value40, 8));
    store<U64>(value161, 0, load<U64>(value40, 0));
    store<U32>(value160, 8, load<U32>(value39, 8));
    store<U64>(value160, 0, load<U64>(value39, 0));
    store<U8>(value98, 16, U32(load<U8>(value16, 16)));
    store<U64>(value98, 8, load<U64>(value16, 8));
    store<U64>(value98, 0, load<U64>(value16, 0));
    store<U32>(value97, 8, load<U32>(value15, 8));
    store<U64>(value97, 0, load<U64>(value15, 0));
    store<U64>(value15, 0, 0ull);
    store<U32>(value15, 8, 0u);
    store<U64>(value159, 8, load<U64>(value38, 8));
    store<U64>(value159, 0, load<U64>(value38, 0));
    store<F32>(scratch1, 3904, load<F32>(scratch1, 8760));
    store<U8>(value96, 16, U32(load<U8>(value14, 16)));
    store<U64>(value96, 8, load<U64>(value14, 8));
    store<U64>(value96, 0, load<U64>(value14, 0));
    store<U32>(value95, 8, load<U32>(value13, 8));
    store<U64>(value95, 0, load<U64>(value13, 0));
    store<U64>(value13, 0, 0ull);
    store<U32>(value13, 8, 0u);
    store<U64>(value158, 8, load<U64>(value37, 8));
    store<U64>(value158, 0, load<U64>(value37, 0));
    store<F32>(scratch1, 3956, load<F32>(scratch1, 8812));
    value2 = load<U32>(scratch1, 8816);
    store<U32>(scratch1, 8816, 0u);
    store<U32>(scratch1, 3960, value2);
    store<U64>(value35, 21, load<U64>(scratch5, 21));
    store<U64>(value35, 16, load<U64>(scratch5, 16));
    store<U64>(value35, 8, load<U64>(scratch5, 8));
    store<U64>(value35, 0, load<U64>(scratch5, 0));
    value217 = load<U64>(scratch1, 8856);
    store<U64>(scratch1, 8856, 0ull);
    store<U32>(scratch1, 3996, load<U32>(scratch1, 8852));
    store<U32>(scratch1, 8852, 0u);
    store<U64>(scratch1, 4000, value217);
    store<U64>(value94, 8, load<U64>(value12, 8));
    store<U64>(value94, 0, load<U64>(value12, 0));
    store<U16>(value94, 16, U32(load<U16>(value12, 16)));
    value8 = recordwriters367(value208, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 4660, U32(load<U16>(scratch1, 9516)));
    store<U8>(value157, 8, U32(load<U8>(value36, 8)));
    store<U64>(value157, 0, load<U64>(value36, 0));
    indirect538((scratch1 + 8608u));
    indirect538((scratch1 + 7624u));
    store<U32>(scratch3, 24, load<U32>(value25, 24));
    store<U64>(scratch3, 16, load<U64>(value25, 16));
    store<U64>(scratch3, 8, load<U64>(value25, 8));
    store<U64>(scratch3, 0, load<U64>(value25, 0));
    store<U8>(scratch1, 8644, U32(load<U8>(scratch1, 3780)));
    scratch4 = load<U32>(scratch1, 3784);
    store<U32>(scratch1, 8648, scratch4);
    value6 = load<U32>(scratch1, 3792);
    store<U32>(scratch1, 8656, value6);
    value2 = load<U32>(scratch1, 3788);
    store<U32>(scratch1, 8652, value2);
    if (value6) {
        store<U32>(value6, 4, value93);
        value2 = load<U32>(scratch1, 8652);
    }
    if (value2) {
        store<U32>(value2, 8, value93);
    }
    if (!scratch4) goto done79;
    if (value101 == load<U32>(scratch4, 4)) {
        store<U32>(scratch4, 4, value93);
    }
    if (load<U32>(scratch4, 8) != value101) goto done79;
    store<U32>(scratch4, 8, value93);
done79:;
    store<U32>(scratch1, 3792, 0u);
    store<U64>(scratch1, 3784, 0ull);
    store<U8>(value92, 16, U32(load<U8>(value100, 16)));
    store<U64>(value92, 8, load<U64>(value100, 8));
    store<U64>(value92, 0, load<U64>(value100, 0));
    store<U32>(value91, 8, load<U32>(value99, 8));
    store<U64>(value91, 0, load<U64>(value99, 0));
    store<U64>(value99, 0, 0ull);
    store<U32>(value99, 8, 0u);
    store<U64>(value156, 8, load<U64>(value161, 8));
    store<U64>(value156, 0, load<U64>(value161, 0));
    store<U32>(value30, 8, load<U32>(value160, 8));
    store<U64>(value30, 0, load<U64>(value160, 0));
    store<U8>(value90, 16, U32(load<U8>(value98, 16)));
    store<U64>(value90, 8, load<U64>(value98, 8));
    store<U64>(value90, 0, load<U64>(value98, 0));
    store<U32>(value89, 8, load<U32>(value97, 8));
    store<U64>(value89, 0, load<U64>(value97, 0));
    store<U64>(value97, 0, 0ull);
    store<U32>(value97, 8, 0u);
    store<U64>(value155, 8, load<U64>(value159, 8));
    store<U64>(value155, 0, load<U64>(value159, 0));
    store<F32>(scratch1, 8768, load<F32>(scratch1, 3904));
    store<U8>(value88, 16, U32(load<U8>(value96, 16)));
    store<U64>(value88, 8, load<U64>(value96, 8));
    store<U64>(value88, 0, load<U64>(value96, 0));
    store<U32>(value87, 8, load<U32>(value95, 8));
    store<U64>(value87, 0, load<U64>(value95, 0));
    store<U64>(value95, 0, 0ull);
    store<U32>(value95, 8, 0u);
    store<U64>(value154, 8, load<U64>(value158, 8));
    store<U64>(value154, 0, load<U64>(value158, 0));
    store<F32>(scratch1, 8820, load<F32>(scratch1, 3956));
    value2 = load<U32>(scratch1, 3960);
    store<U32>(scratch1, 3960, 0u);
    store<U32>(scratch1, 8824, value2);
    store<U64>(value34, 21, load<U64>(value35, 21));
    store<U64>(value34, 16, load<U64>(value35, 16));
    store<U64>(value34, 8, load<U64>(value35, 8));
    store<U64>(value34, 0, load<U64>(value35, 0));
    value217 = load<U64>(scratch1, 4000);
    store<U64>(scratch1, 4000, 0ull);
    store<U32>(scratch1, 8860, load<U32>(scratch1, 3996));
    store<U32>(scratch1, 3996, 0u);
    store<U64>(scratch1, 8864, value217);
    store<U64>(value86, 8, load<U64>(value94, 8));
    store<U64>(value86, 0, load<U64>(value94, 0));
    store<U16>(value86, 16, U32(load<U16>(value94, 16)));
    value8 = recordwriters367(value207, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 9524, U32(load<U16>(scratch1, 4660)));
    store<U8>(value153, 8, U32(load<U8>(value157, 8)));
    store<U64>(value153, 0, load<U64>(value157, 0));
    store<U32>(value24, 24, load<U32>(scratch3, 24));
    store<U64>(value24, 16, load<U64>(scratch3, 16));
    store<U64>(value24, 8, load<U64>(scratch3, 8));
    store<U64>(value24, 0, load<U64>(scratch3, 0));
    store<U8>(scratch1, 4724, U32(load<U8>(scratch1, 8644)));
    value2 = load<U32>(scratch1, 8648);
    store<U32>(scratch1, 4728, value2);
    scratch4 = load<U32>(scratch1, 8656);
    store<U32>(scratch1, 4736, scratch4);
    value6 = load<U32>(scratch1, 8652);
    store<U32>(scratch1, 4732, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value85);
    }
    if (value6) {
        store<U32>(value6, 8, value85);
    }
    if (!value2) goto done83;
    if (value93 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value85);
    }
    if (load<U32>(value2, 8) != value93) goto done83;
    store<U32>(value2, 8, value85);
done83:;
    store<U32>(scratch1, 8656, 0u);
    store<U64>(scratch1, 8648, 0ull);
    store<U8>(value84, 16, U32(load<U8>(value92, 16)));
    store<U64>(value84, 8, load<U64>(value92, 8));
    store<U64>(value84, 0, load<U64>(value92, 0));
    store<U32>(value83, 8, load<U32>(value91, 8));
    store<U64>(value83, 0, load<U64>(value91, 0));
    store<U64>(value91, 0, 0ull);
    store<U32>(value91, 8, 0u);
    store<U64>(value152, 8, load<U64>(value156, 8));
    store<U64>(value152, 0, load<U64>(value156, 0));
    store<U32>(value151, 8, load<U32>(value30, 8));
    store<U64>(value151, 0, load<U64>(value30, 0));
    store<U8>(value82, 16, U32(load<U8>(value90, 16)));
    store<U64>(value82, 8, load<U64>(value90, 8));
    store<U64>(value82, 0, load<U64>(value90, 0));
    store<U32>(value81, 8, load<U32>(value89, 8));
    store<U64>(value81, 0, load<U64>(value89, 0));
    store<U64>(value89, 0, 0ull);
    store<U32>(value89, 8, 0u);
    store<U64>(value150, 8, load<U64>(value155, 8));
    store<U64>(value150, 0, load<U64>(value155, 0));
    store<F32>(scratch1, 4848, load<F32>(scratch1, 8768));
    store<U8>(value80, 16, U32(load<U8>(value88, 16)));
    store<U64>(value80, 8, load<U64>(value88, 8));
    store<U64>(value80, 0, load<U64>(value88, 0));
    store<U32>(value79, 8, load<U32>(value87, 8));
    store<U64>(value79, 0, load<U64>(value87, 0));
    store<U64>(value87, 0, 0ull);
    store<U32>(value87, 8, 0u);
    store<U64>(value149, 8, load<U64>(value154, 8));
    store<U64>(value149, 0, load<U64>(value154, 0));
    store<F32>(scratch1, 4900, load<F32>(scratch1, 8820));
    value2 = load<U32>(scratch1, 8824);
    store<U32>(scratch1, 8824, 0u);
    store<U32>(scratch1, 4904, value2);
    store<U64>(value33, 21, load<U64>(value34, 21));
    store<U64>(value33, 16, load<U64>(value34, 16));
    store<U64>(value33, 8, load<U64>(value34, 8));
    store<U64>(value33, 0, load<U64>(value34, 0));
    value217 = load<U64>(scratch1, 8864);
    store<U64>(scratch1, 8864, 0ull);
    store<U32>(scratch1, 4940, load<U32>(scratch1, 8860));
    store<U32>(scratch1, 8860, 0u);
    store<U64>(scratch1, 4944, value217);
    store<U64>(value78, 8, load<U64>(value86, 8));
    store<U64>(value78, 0, load<U64>(value86, 0));
    store<U16>(value78, 16, U32(load<U16>(value86, 16)));
    value8 = recordwriters367(value206, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 5604, U32(load<U16>(scratch1, 9524)));
    store<U8>(value148, 8, U32(load<U8>(value153, 8)));
    store<U64>(value148, 0, load<U64>(value153, 0));
    indirect538(scratch3);
    store<U64>(scratch1, 5628, 0ull);
    store<U8>(scratch1, 5625, 1u);
    store<U8>(scratch1, 5624, value121);
    store<F64>(scratch1, 5640, clockms());
    store<U32>(value23, 24, load<U32>(value24, 24));
    store<U64>(value23, 16, load<U64>(value24, 16));
    store<U64>(value23, 8, load<U64>(value24, 8));
    store<U64>(value23, 0, load<U64>(value24, 0));
    store<U8>(scratch1, 5700, U32(load<U8>(scratch1, 4724)));
    scratch4 = load<U32>(scratch1, 4728);
    store<U32>(scratch1, 5704, scratch4);
    value6 = load<U32>(scratch1, 4736);
    store<U32>(scratch1, 5712, value6);
    value2 = load<U32>(scratch1, 4732);
    store<U32>(scratch1, 5708, value2);
    if (value6) {
        store<U32>(value6, 4, value77);
        value2 = load<U32>(scratch1, 5708);
    }
    if (value2) {
        store<U32>(value2, 8, value77);
    }
    if (!scratch4) goto done87;
    if (value85 == load<U32>(scratch4, 4)) {
        store<U32>(scratch4, 4, value77);
    }
    if (load<U32>(scratch4, 8) != value85) goto done87;
    store<U32>(scratch4, 8, value77);
done87:;
    store<U32>(scratch1, 4736, 0u);
    store<U64>(scratch1, 4728, 0ull);
    store<U8>(value76, 16, U32(load<U8>(value84, 16)));
    store<U64>(value76, 8, load<U64>(value84, 8));
    store<U64>(value76, 0, load<U64>(value84, 0));
    store<U32>(value75, 8, load<U32>(value83, 8));
    store<U64>(value75, 0, load<U64>(value83, 0));
    store<U64>(value83, 0, 0ull);
    store<U32>(value83, 8, 0u);
    store<U64>(value147, 8, load<U64>(value152, 8));
    store<U64>(value147, 0, load<U64>(value152, 0));
    store<U32>(value146, 8, load<U32>(value151, 8));
    store<U64>(value146, 0, load<U64>(value151, 0));
    store<U8>(value74, 16, U32(load<U8>(value82, 16)));
    store<U64>(value74, 8, load<U64>(value82, 8));
    store<U64>(value74, 0, load<U64>(value82, 0));
    store<U32>(value73, 8, load<U32>(value81, 8));
    store<U64>(value73, 0, load<U64>(value81, 0));
    store<U64>(value81, 0, 0ull);
    store<U32>(value81, 8, 0u);
    store<U64>(value145, 8, load<U64>(value150, 8));
    store<U64>(value145, 0, load<U64>(value150, 0));
    store<F32>(scratch1, 5824, load<F32>(scratch1, 4848));
    store<U8>(value72, 16, U32(load<U8>(value80, 16)));
    store<U64>(value72, 8, load<U64>(value80, 8));
    store<U64>(value72, 0, load<U64>(value80, 0));
    store<U32>(value71, 8, load<U32>(value79, 8));
    store<U64>(value71, 0, load<U64>(value79, 0));
    store<U64>(value79, 0, 0ull);
    store<U32>(value79, 8, 0u);
    store<U64>(value144, 8, load<U64>(value149, 8));
    store<U64>(value144, 0, load<U64>(value149, 0));
    store<F32>(scratch1, 5876, load<F32>(scratch1, 4900));
    value2 = load<U32>(scratch1, 4904);
    store<U32>(scratch1, 4904, 0u);
    store<U32>(scratch1, 5880, value2);
    store<U64>(value32, 21, load<U64>(value33, 21));
    store<U64>(value32, 16, load<U64>(value33, 16));
    store<U64>(value32, 8, load<U64>(value33, 8));
    store<U64>(value32, 0, load<U64>(value33, 0));
    value217 = load<U64>(scratch1, 4944);
    store<U64>(scratch1, 4944, 0ull);
    store<U32>(scratch1, 5916, load<U32>(scratch1, 4940));
    store<U32>(scratch1, 4940, 0u);
    store<U64>(scratch1, 5920, value217);
    store<U64>(value70, 8, load<U64>(value78, 8));
    store<U64>(value70, 0, load<U64>(value78, 0));
    store<U16>(value70, 16, U32(load<U16>(value78, 16)));
    value8 = recordwriters367(value205, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 6580, U32(load<U16>(scratch1, 5604)));
    store<U8>(value143, 8, U32(load<U8>(value148, 8)));
    store<U64>(value143, 0, load<U64>(value148, 0));
    store<U8>(scratch1, 6600, U32(load<U8>(scratch1, 5624)));
    store<U64>(value69, 15, load<U64>(value181, 15));
    store<U64>(value69, 8, load<U64>(value181, 8));
    store<U64>(value69, 0, load<U64>(value181, 0));
    store<U8>(scratch1, 7624, U32(load<U8>(scratch1, 5648)));
    store<U32>(value20, 24, load<U32>(value23, 24));
    store<U64>(value20, 16, load<U64>(value23, 16));
    store<U64>(value20, 8, load<U64>(value23, 8));
    store<U64>(value20, 0, load<U64>(value23, 0));
    store<U8>(scratch1, 7676, U32(load<U8>(scratch1, 5700)));
    scratch4 = load<U32>(scratch1, 5704);
    store<U32>(scratch1, 7680, scratch4);
    value6 = load<U32>(scratch1, 5712);
    store<U32>(scratch1, 7688, value6);
    value2 = load<U32>(scratch1, 5708);
    store<U32>(scratch1, 7684, value2);
    if (value6) {
        store<U32>(value6, 4, value68);
        value2 = load<U32>(scratch1, 7684);
    }
    if (value2) {
        store<U32>(value2, 8, value68);
    }
    if (!scratch4) goto done91;
    if (value77 == load<U32>(scratch4, 4)) {
        store<U32>(scratch4, 4, value68);
    }
    if (load<U32>(scratch4, 8) != value77) goto done91;
    store<U32>(scratch4, 8, value68);
done91:;
    store<U32>(scratch1, 5712, 0u);
    store<U64>(scratch1, 5704, 0ull);
    store<U8>(value67, 16, U32(load<U8>(value76, 16)));
    store<U64>(value67, 8, load<U64>(value76, 8));
    store<U64>(value67, 0, load<U64>(value76, 0));
    store<U32>(value66, 8, load<U32>(value75, 8));
    store<U64>(value66, 0, load<U64>(value75, 0));
    store<U64>(value75, 0, 0ull);
    store<U32>(value75, 8, 0u);
    store<U64>(value142, 8, load<U64>(value147, 8));
    store<U64>(value142, 0, load<U64>(value147, 0));
    store<U32>(value141, 8, load<U32>(value146, 8));
    store<U64>(value141, 0, load<U64>(value146, 0));
    store<U8>(value65, 16, U32(load<U8>(value74, 16)));
    store<U64>(value65, 8, load<U64>(value74, 8));
    store<U64>(value65, 0, load<U64>(value74, 0));
    store<U32>(value64, 8, load<U32>(value73, 8));
    store<U64>(value64, 0, load<U64>(value73, 0));
    store<U64>(value73, 0, 0ull);
    store<U32>(value73, 8, 0u);
    store<U64>(value140, 8, load<U64>(value145, 8));
    store<U64>(value140, 0, load<U64>(value145, 0));
    store<F32>(scratch1, 7800, load<F32>(scratch1, 5824));
    store<U8>(value63, 16, U32(load<U8>(value72, 16)));
    store<U64>(value63, 8, load<U64>(value72, 8));
    store<U64>(value63, 0, load<U64>(value72, 0));
    store<U32>(value62, 8, load<U32>(value71, 8));
    store<U64>(value62, 0, load<U64>(value71, 0));
    store<U64>(value71, 0, 0ull);
    store<U32>(value71, 8, 0u);
    store<U64>(value11, 8, load<U64>(value144, 8));
    store<U64>(value11, 0, load<U64>(value144, 0));
    store<F32>(scratch1, 7852, load<F32>(scratch1, 5876));
    value2 = load<U32>(scratch1, 5880);
    store<U32>(scratch1, 5880, 0u);
    store<U32>(scratch1, 7856, value2);
    store<U64>(value31, 21, load<U64>(value32, 21));
    store<U64>(value31, 16, load<U64>(value32, 16));
    store<U64>(value31, 8, load<U64>(value32, 8));
    store<U64>(value31, 0, load<U64>(value32, 0));
    value217 = load<U64>(scratch1, 5920);
    store<U64>(scratch1, 5920, 0ull);
    store<U32>(scratch1, 7892, load<U32>(scratch1, 5916));
    store<U32>(scratch1, 5916, 0u);
    store<U64>(scratch1, 7896, value217);
    store<U64>(value42, 8, load<U64>(value70, 8));
    store<U64>(value42, 0, load<U64>(value70, 0));
    store<U16>(value42, 16, U32(load<U16>(value70, 16)));
    value8 = recordwriters367(value204, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 8556, U32(load<U16>(scratch1, 6580)));
    store<U8>(value139, 8, U32(load<U8>(value143, 8)));
    store<U64>(value139, 0, load<U64>(value143, 0));
    store<U8>(scratch1, 8576, U32(load<U8>(scratch1, 6600)));
    store<U64>(value61, 15, load<U64>(value69, 15));
    store<U64>(value61, 8, load<U64>(value69, 8));
    store<U64>(value61, 0, load<U64>(value69, 0));
    store<U8>(scratch1, 8608, U32(load<U8>(scratch1, 7624)));
    store<U32>(value7, 24, load<U32>(value20, 24));
    store<U64>(value7, 16, load<U64>(value20, 16));
    store<U64>(value7, 8, load<U64>(value20, 8));
    store<U64>(value7, 0, load<U64>(value20, 0));
    store<U8>(scratch1, 8660, U32(load<U8>(scratch1, 7676)));
    scratch4 = load<U32>(scratch1, 7680);
    store<U32>(scratch1, 8664, scratch4);
    value6 = load<U32>(scratch1, 7688);
    store<U32>(scratch1, 8672, value6);
    value2 = load<U32>(scratch1, 7684);
    store<U32>(scratch1, 8668, value2);
    if (value6) {
        store<U32>(value6, 4, value60);
        value2 = load<U32>(scratch1, 8668);
    }
    if (value2) {
        store<U32>(value2, 8, value60);
    }
    if (!scratch4) goto done95;
    if (value68 == load<U32>(scratch4, 4)) {
        store<U32>(scratch4, 4, value60);
    }
    if (load<U32>(scratch4, 8) != value68) goto done95;
    store<U32>(scratch4, 8, value60);
done95:;
    store<U32>(scratch1, 7688, 0u);
    store<U64>(scratch1, 7680, 0ull);
    store<U8>(value59, 16, U32(load<U8>(value67, 16)));
    store<U64>(value59, 8, load<U64>(value67, 8));
    store<U64>(value59, 0, load<U64>(value67, 0));
    store<U32>(value58, 8, load<U32>(value66, 8));
    store<U64>(value58, 0, load<U64>(value66, 0));
    store<U64>(value66, 0, 0ull);
    store<U32>(value66, 8, 0u);
    store<U64>(value30, 8, load<U64>(value142, 8));
    store<U64>(value30, 0, load<U64>(value142, 0));
    store<U32>(value138, 8, load<U32>(value141, 8));
    store<U64>(value138, 0, load<U64>(value141, 0));
    store<U8>(value57, 16, U32(load<U8>(value65, 16)));
    store<U64>(value57, 8, load<U64>(value65, 8));
    store<U64>(value57, 0, load<U64>(value65, 0));
    store<U32>(value56, 8, load<U32>(value64, 8));
    store<U64>(value56, 0, load<U64>(value64, 0));
    store<U64>(value64, 0, 0ull);
    store<U32>(value64, 8, 0u);
    store<U64>(value137, 8, load<U64>(value140, 8));
    store<U64>(value137, 0, load<U64>(value140, 0));
    store<F32>(scratch1, 8784, load<F32>(scratch1, 7800));
    store<U8>(value55, 16, U32(load<U8>(value63, 16)));
    store<U64>(value55, 8, load<U64>(value63, 8));
    store<U64>(value55, 0, load<U64>(value63, 0));
    store<U32>(value54, 8, load<U32>(value62, 8));
    store<U64>(value54, 0, load<U64>(value62, 0));
    store<U64>(value62, 0, 0ull);
    store<U32>(value62, 8, 0u);
    store<U64>(scratch5, 8, load<U64>(value11, 8));
    store<U64>(scratch5, 0, load<U64>(value11, 0));
    store<F32>(scratch1, 8836, load<F32>(scratch1, 7852));
    value2 = load<U32>(scratch1, 7856);
    store<U32>(scratch1, 7856, 0u);
    store<U32>(scratch1, 8840, value2);
    store<U64>(value29, 21, load<U64>(value31, 21));
    store<U64>(value29, 16, load<U64>(value31, 16));
    store<U64>(value29, 8, load<U64>(value31, 8));
    store<U64>(value29, 0, load<U64>(value31, 0));
    value217 = load<U64>(scratch1, 7896);
    store<U64>(scratch1, 7896, 0ull);
    store<U32>(scratch1, 8876, load<U32>(scratch1, 7892));
    store<U32>(scratch1, 7892, 0u);
    store<U64>(scratch1, 8880, value217);
    store<U64>(value28, 8, load<U64>(value42, 8));
    store<U64>(value28, 0, load<U64>(value42, 0));
    store<U16>(value28, 16, U32(load<U16>(value42, 16)));
    value8 = recordwriters367(value203, value8);
    store<U32>(value8, 0, 4428252u);
    store<U16>(scratch1, 9540, U32(load<U16>(scratch1, 8556)));
    store<U8>(value136, 8, U32(load<U8>(value139, 8)));
    store<U64>(value136, 0, load<U64>(value139, 0));
    store<U8>(scratch1, 9560, U32(load<U8>(scratch1, 8576)));
    store<U64>(value53, 15, load<U64>(value61, 15));
    store<U64>(value53, 8, load<U64>(value61, 8));
    store<U64>(value53, 0, load<U64>(value61, 0));
    store<U8>(scratch1, 6640, U32(load<U8>(scratch1, 8608)));
    store<U32>(value22, 24, load<U32>(value7, 24));
    store<U64>(value22, 16, load<U64>(value7, 16));
    store<U64>(value22, 8, load<U64>(value7, 8));
    store<U64>(value22, 0, load<U64>(value7, 0));
    store<U8>(scratch1, 6692, U32(load<U8>(scratch1, 8660)));
    value2 = load<U32>(scratch1, 8664);
    store<U32>(scratch1, 6696, value2);
    scratch4 = load<U32>(scratch1, 8672);
    store<U32>(scratch1, 6704, scratch4);
    value6 = load<U32>(scratch1, 8668);
    store<U32>(scratch1, 6700, value6);
    if (scratch4) {
        store<U32>(scratch4, 4, value52);
    }
    if (value6) {
        store<U32>(value6, 8, value52);
    }
    if (!value2) goto done99;
    if (value60 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value52);
    }
    if (load<U32>(value2, 8) != value60) goto done99;
    store<U32>(value2, 8, value52);
done99:;
    store<U32>(scratch1, 8672, 0u);
    store<U64>(scratch1, 8664, 0ull);
    store<U8>(value51, 16, U32(load<U8>(value59, 16)));
    store<U64>(value51, 8, load<U64>(value59, 8));
    store<U64>(value51, 0, load<U64>(value59, 0));
    store<U32>(value50, 8, load<U32>(value58, 8));
    store<U64>(value50, 0, load<U64>(value58, 0));
    store<U64>(value58, 0, 0ull);
    store<U32>(value58, 8, 0u);
    store<U64>(value135, 8, load<U64>(value30, 8));
    store<U64>(value135, 0, load<U64>(value30, 0));
    store<U32>(value134, 8, load<U32>(value138, 8));
    store<U64>(value134, 0, load<U64>(value138, 0));
    store<U8>(value49, 16, U32(load<U8>(value57, 16)));
    store<U64>(value49, 8, load<U64>(value57, 8));
    store<U64>(value49, 0, load<U64>(value57, 0));
    store<U32>(value48, 8, load<U32>(value56, 8));
    store<U64>(value48, 0, load<U64>(value56, 0));
    store<U64>(value56, 0, 0ull);
    store<U32>(value56, 8, 0u);
    store<U64>(value133, 8, load<U64>(value137, 8));
    store<U64>(value133, 0, load<U64>(value137, 0));
    store<F32>(scratch1, 6816, load<F32>(scratch1, 8784));
    store<U8>(value47, 16, U32(load<U8>(value55, 16)));
    store<U64>(value47, 8, load<U64>(value55, 8));
    store<U64>(value47, 0, load<U64>(value55, 0));
    store<U32>(value46, 8, load<U32>(value54, 8));
    store<U64>(value46, 0, load<U64>(value54, 0));
    store<U64>(value54, 0, 0ull);
    store<U32>(value54, 8, 0u);
    store<U64>(value132, 8, load<U64>(scratch5, 8));
    store<U64>(value132, 0, load<U64>(scratch5, 0));
    store<F32>(scratch1, 6868, load<F32>(scratch1, 8836));
    value2 = load<U32>(scratch1, 8840);
    store<U32>(scratch1, 8840, 0u);
    store<U32>(scratch1, 6872, value2);
    store<U64>(value27, 21, load<U64>(value29, 21));
    store<U64>(value27, 16, load<U64>(value29, 16));
    store<U64>(value27, 8, load<U64>(value29, 8));
    store<U64>(value27, 0, load<U64>(value29, 0));
    value217 = load<U64>(scratch1, 8880);
    store<U64>(scratch1, 8880, 0ull);
    store<U32>(scratch1, 6908, load<U32>(scratch1, 8876));
    store<U32>(scratch1, 8876, 0u);
    store<U64>(scratch1, 6912, value217);
    store<U64>(value45, 8, load<U64>(value28, 8));
    store<U64>(value45, 0, load<U64>(value28, 0));
    store<U16>(value45, 16, U32(load<U16>(value28, 16)));
    value21 = recordwriters367(value202, value8);
    store<U32>(value21, 0, 4428252u);
    store<U16>(scratch1, 7572, U32(load<U16>(scratch1, 9540)));
    store<U8>(value131, 8, U32(load<U8>(value136, 8)));
    store<U64>(value131, 0, load<U64>(value136, 0));
    store<U8>(scratch1, 7592, U32(load<U8>(scratch1, 9560)));
    store<U64>(value44, 15, load<U64>(value53, 15));
    store<U64>(value44, 8, load<U64>(value53, 8));
    store<U64>(value44, 0, load<U64>(value53, 0));
    indirect538(value7);
    indirect538(value20);
    if (load<U8>(6287216u, 0)) {
        value2 = load<U32>(6287212u, 0);
        goto done101;
    }
    buffers386((scratch1 + 7624u), 60129923603ull);
    word0 = 6287212u;
    if (!load<U8>(scratch1, 7628)) {
        store<U32>(scratch1, 4, 381459u);
        store<U32>(scratch1, 0, 14u);
        recordwriters381(376503u, scratch1);
        word1 = 0u;
        goto done103;
    }
    word1 = load<U32>(scratch1, 7624);
done103:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6287216u, 0, 1u);
done101:;
    formatlabel((scratch1 + 1880u), value2, 0ull, 1u);
    value217 = load<U64>(scratch1, 1880);
    store<U32>(scratch1, 10288, 443412u);
    owners424(value201);
    store<U32>(value191, 3, 0u);
    store<U32>(value191, 0, 0u);
    store<U32>(scratch1, 10912, 0u);
    store<U32>(scratch1, 10864, 0u);
    store<U64>(scratch1, 10856, 0ull);
    store<U32>(scratch1, 10808, 0u);
    store<U64>(scratch1, 10800, 0ull);
    store<U32>(scratch1, 10752, 0u);
    store<U64>(scratch1, 10744, 0ull);
    store<U32>(scratch1, 10736, 4294967295u);
    store<U8>(scratch1, 10733, 0u);
    store<U16>(scratch1, 10731, 257u);
    store<U8>(scratch1, 10926, value121);
    store<U8>(scratch1, 10924, value121);
    store<U32>(scratch1, 10920, 1114636288u);
    store<U16>(scratch1, 10916, 256u);
    store<U32>(scratch1, 10288, 4428252u);
    scratch4 = scratch1 + 10288u;
    value2 = recordwriters367((scratch1 + 7624u), scratch4);
    store<U32>(value2, 0, 4428252u);
    store<U16>(scratch1, 8252, U32(load<U16>(scratch1, 10916)));
    store<U32>(value130, 3, load<U32>(value190, 3));
    store<U32>(value130, 0, load<U32>(value190, 0));
    store<U32>(scratch1, 9640, 1114636288u);
    value6 = recordwriters367(value200, value2);
    store<U32>(value6, 0, 4428252u);
    store<U16>(scratch1, 10276, U32(load<U16>(scratch1, 8252)));
    store<U32>(value129, 3, load<U32>(value130, 3));
    store<U32>(value129, 0, load<U32>(value130, 0));
    word0 = owners370(value2);
    word0 = owners370(scratch4);
    store<U8>(scratch1, 9608, 0u);
    store<U8>(scratch1, 9600, 0u);
    store<U8>(scratch1, 9596, 0u);
    store<U8>(scratch1, 9592, 0u);
    value218 = value217 >> (32ull & 63);
    scratch4 = U32(value218);
    if (scratch4 >= 4294967280u) goto done53;
    if (scratch4 >= 11u) {
        value8 = (scratch4 + 16u) & 4294967280u;
        value2 = newblock(value8);
        store<U32>(scratch1, 9620, (value8 | 2147483648u));
        store<U32>(scratch1, 9612, value2);
        store<U32>(scratch1, 9616, scratch4);
        goto done106;
    }
    store<U8>(scratch1, 9623, value218);
    value2 = input;
    if (scratch4) {
    done106:;
        word0 = copymemory(value2, U32(value217), scratch4);
    }
    store<U8>((value2 + scratch4), 0u, 0u);
    store<U64>(scratch1, 9632, 4710765211269055119ull);
    store<U16>(scratch1, 9628, 0u);
    store<U32>(scratch1, 9624, 16777215u);
    value8 = U32(load<U8>(scratch1, 9623));
    value122 = load<U32>(scratch1, 9612);
    store<U32>(scratch1, 7624, load<U32>(scratch1, 9640));
    value2 = recordwriters367(value180, value6);
    store<U32>(value2, 0, 4428252u);
    store<U16>(scratch1, 8260, U32(load<U16>(scratch1, 10276)));
    store<U32>(value128, 3, load<U32>(value129, 3));
    store<U32>(value128, 0, load<U32>(value129, 0));
    store<U32>(scratch1, 8616, load<U32>(scratch1, 7624));
    scratch4 = recordwriters367(value123, value2);
    store<U32>(scratch4, 0, 4428252u);
    store<U16>(scratch1, 9252, U32(load<U16>(scratch1, 8260)));
    store<U32>(value127, 3, load<U32>(value128, 3));
    store<U32>(value127, 0, load<U32>(value128, 0));
    store<U8>(value43, 16, U32(load<U8>((scratch1 + 9608u), 0u)));
    store<U64>(value43, 8, (load<U64>((scratch1 + 9600u), 0u)));
    store<U64>(value43, 0, load<U64>(scratch1, 9592));
    store<U32>(scratch1, 9288, value122);
    store<U32>(value187, 3, load<U32>(value189, 3));
    store<U32>(value187, 0, load<U32>(value189, 0));
    store<U8>(scratch1, 9299, value8);
    store<U64>(value125, 8, load<U64>(value188, 8));
    store<U64>(value125, 0, load<U64>(value188, 0));
    word0 = owners370(value2);
    word0 = owners370(value6);
    store<U8>(scratch1, 16, U32(load<U8>(scratch1, 6640)));
    store<U32>(value26, 24, load<U32>(value22, 24));
    store<U64>(value26, 16, load<U64>(value22, 16));
    store<U64>(value26, 8, load<U64>(value22, 8));
    store<U64>(value26, 0, load<U64>(value22, 0));
    store<U8>(scratch1, 68, U32(load<U8>(scratch1, 6692)));
    value2 = load<U32>(scratch1, 6696);
    store<U32>(scratch1, 72, value2);
    value6 = load<U32>(scratch1, 6704);
    store<U32>(scratch1, 80, value6);
    value8 = load<U32>(scratch1, 6700);
    store<U32>(scratch1, 76, value8);
    if (value6) {
        store<U32>(value6, 4, value120);
    }
    if (value8) {
        store<U32>(value8, 8, value120);
    }
    if (!value2) goto done110;
    if (value52 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value120);
    }
    if (load<U32>(value2, 8) != value52) goto done110;
    store<U32>(value2, 8, value120);
done110:;
    store<U32>(scratch1, 6704, 0u);
    store<U64>(scratch1, 6696, 0ull);
    store<U8>(scratch1, 100, U32(load<U8>(value51, 16)));
    store<U64>(scratch1, 92, load<U64>(value51, 8));
    store<U64>(scratch1, 84, load<U64>(value51, 0));
    store<U32>(scratch1, 112, load<U32>(value50, 8));
    store<U64>(scratch1, 104, load<U64>(value50, 0));
    store<U64>(value50, 0, 0ull);
    store<U32>(value50, 8, 0u);
    store<U64>(scratch1, 124, load<U64>(value135, 8));
    store<U64>(scratch1, 116, load<U64>(value135, 0));
    store<U32>(scratch1, 140, load<U32>(value134, 8));
    store<U64>(scratch1, 132, load<U64>(value134, 0));
    store<U8>(scratch1, 160, U32(load<U8>(value49, 16)));
    store<U64>(scratch1, 152, load<U64>(value49, 8));
    store<U64>(scratch1, 144, load<U64>(value49, 0));
    store<U32>(scratch1, 172, load<U32>(value48, 8));
    store<U64>(scratch1, 164, load<U64>(value48, 0));
    store<U64>(value48, 0, 0ull);
    store<U32>(value48, 8, 0u);
    store<U64>(scratch1, 184, load<U64>(value133, 8));
    store<U64>(scratch1, 176, load<U64>(value133, 0));
    store<F32>(scratch1, 192, load<F32>(scratch1, 6816));
    store<U8>(scratch1, 212, U32(load<U8>(value47, 16)));
    store<U64>(scratch1, 204, load<U64>(value47, 8));
    store<U64>(scratch1, 196, load<U64>(value47, 0));
    store<U32>(scratch1, 224, load<U32>(value46, 8));
    store<U64>(scratch1, 216, load<U64>(value46, 0));
    store<U64>(value46, 0, 0ull);
    store<U32>(value46, 8, 0u);
    store<U64>(scratch1, 236, load<U64>(value132, 8));
    store<U64>(scratch1, 228, load<U64>(value132, 0));
    store<F32>(scratch1, 244, load<F32>(scratch1, 6868));
    value2 = load<U32>(scratch1, 6872);
    store<U32>(scratch1, 6872, 0u);
    store<U32>(scratch1, 248, value2);
    store<U64>(scratch1, 273, load<U64>(value27, 21));
    store<U64>(scratch1, 268, load<U64>(value27, 16));
    store<U64>(scratch1, 260, load<U64>(value27, 8));
    store<U64>(scratch1, 252, load<U64>(value27, 0));
    value217 = load<U64>(scratch1, 6912);
    store<U64>(scratch1, 6912, 0ull);
    store<U32>(scratch1, 284, load<U32>(scratch1, 6908));
    store<U32>(scratch1, 6908, 0u);
    store<U64>(scratch1, 288, value217);
    store<U64>(scratch1, 304, load<U64>(value45, 8));
    store<U64>(scratch1, 296, load<U64>(value45, 0));
    store<U16>(scratch1, 312, U32(load<U16>(value45, 16)));
    value215 = recordwriters367(value214, value21);
    store<U32>(value215, 0, 4428252u);
    store<U16>(scratch1, 948, U32(load<U16>(scratch1, 7572)));
    store<U8>(scratch1, 960, U32(load<U8>(value131, 8)));
    store<U64>(scratch1, 952, load<U64>(value131, 0));
    store<U8>(scratch1, 968, U32(load<U8>(scratch1, 7592)));
    store<U64>(scratch1, 984, load<U64>(value44, 15));
    store<U64>(scratch1, 977, load<U64>(value44, 8));
    store<U64>(scratch1, 969, load<U64>(value44, 0));
    store<U32>(scratch1, 1016, load<U32>(scratch1, 8616));
    value122 = recordwriters367(value213, scratch4);
    store<U32>(value122, 0, 4428252u);
    store<U16>(scratch1, 1652, U32(load<U16>(scratch1, 9252)));
    store<U32>(value177, 3, load<U32>(value127, 3));
    store<U32>(value177, 0, load<U32>(value127, 0));
    store<U8>(value119, 16, U32(load<U8>(value43, 16)));
    store<U64>(value119, 8, load<U64>(value43, 8));
    store<U64>(value119, 0, load<U64>(value43, 0));
    store<U32>(value118, 8, load<U32>(value126, 8));
    store<U64>(value118, 0, load<U64>(value126, 0));
    store<U64>(value126, 0, 0ull);
    store<U32>(value126, 8, 0u);
    store<U64>(value176, 8, load<U64>(value125, 8));
    store<U64>(value176, 0, load<U64>(value125, 0));
    store<U8>(scratch1, 1872, 0u);
    store<U8>(scratch1, 1728, 0u);
    store<U32>(scratch1, 1724, 1u);
    word0 = owners370(scratch4);
    indirect538(value22);
    indirect538(value23);
    indirect538(value24);
    indirect538(value25);
    indirect538((scratch1 + 2816u));
    indirect538((scratch1 + 1888u));
    value216 = load<U8>(frame, 0);
    value2 = value199 + (value216 * 1872u);
    store<U8>(value2, 8, U32(load<U8>(scratch1, 16)));
    scratch4 = value2 + 32u;
    store<U64>(scratch4, 0, load<U64>(value26, 0));
    store<U64>(value2, 40, load<U64>(value26, 8));
    store<U64>(value2, 48, load<U64>(value26, 16));
    store<U32>(value2, 56, load<U32>(value26, 24));
    store<U8>(value2, 60, U32(load<U8>(scratch1, 68)));
    value21 = value2 + 64u;
    value8 = load<U32>(scratch1, 72);
    store<U32>(value21, 0, value8);
    value179 = load<U32>(scratch1, 80);
    store<U32>(value2, 72, value179);
    value6 = load<U32>(scratch1, 76);
    store<U32>(value2, 68, value6);
    if (value179) {
        store<U32>(value179, 4, value21);
        value6 = load<U32>(scratch4, 36);
    }
    if (value6) {
        store<U32>(value6, 8, value21);
    }
    value6 = value216 + 1u;
    if (!value8) goto done114;
    if (value120 == load<U32>(value8, 4)) {
        store<U32>(value8, 4, value21);
    }
    if (load<U32>(value8, 8) != value120) goto done114;
    store<U32>(value8, 8, value21);
done114:;
    store<U32>(scratch1, 80, 0u);
    store<U64>(scratch1, 72, 0ull);
    store<U8>(scratch4, 60, U32(load<U8>(scratch1, 100)));
    store<U64>(scratch4, 52, load<U64>(scratch1, 92));
    store<U64>(scratch4, 44, load<U64>(scratch1, 84));
    store<U32>(scratch4, 72, load<U32>(scratch1, 112));
    store<U64>((scratch4 + 64u), 0u, load<U64>(scratch1, 104));
    store<U64>(scratch1, 104, 0ull);
    store<U32>(scratch1, 112, 0u);
    store<U64>(scratch4, 84, load<U64>(scratch1, 124));
    store<U64>(scratch4, 76, load<U64>(scratch1, 116));
    store<U32>(scratch4, 100, load<U32>(scratch1, 140));
    store<U64>(scratch4, 92, load<U64>(scratch1, 132));
    store<U8>(scratch4, 120, U32(load<U8>(scratch1, 160)));
    store<U64>(scratch4, 112, load<U64>(scratch1, 152));
    store<U64>(scratch4, 104, load<U64>(scratch1, 144));
    store<U32>(scratch4, 132, load<U32>(scratch1, 172));
    store<U64>(scratch4, 124, load<U64>(scratch1, 164));
    store<U64>(scratch1, 164, 0ull);
    store<U32>(scratch1, 172, 0u);
    store<U64>(scratch4, 144, load<U64>(scratch1, 184));
    store<U64>(scratch4, 136, load<U64>(scratch1, 176));
    store<F32>(value2, 184, load<F32>(scratch1, 192));
    store<U8>(scratch4, 172, U32(load<U8>(scratch1, 212)));
    store<U64>(scratch4, 164, load<U64>(scratch1, 204));
    store<U64>(scratch4, 156, load<U64>(scratch1, 196));
    store<U32>(scratch4, 184, load<U32>(scratch1, 224));
    store<U64>(scratch4, 176, load<U64>(scratch1, 216));
    store<U64>(scratch1, 216, 0ull);
    store<U32>(scratch1, 224, 0u);
    store<U64>(scratch4, 196, load<U64>(scratch1, 236));
    store<U64>(scratch4, 188, load<U64>(scratch1, 228));
    store<F32>(value2, 236, load<F32>(scratch1, 244));
    value8 = load<U32>(scratch1, 248);
    store<U32>(scratch1, 248, 0u);
    store<U32>(value2, 240, value8);
    store<U64>(scratch4, 233, load<U64>(scratch1, 273));
    store<U64>(scratch4, 228, load<U64>(scratch1, 268));
    store<U64>(scratch4, 220, load<U64>(scratch1, 260));
    store<U64>(scratch4, 212, load<U64>(scratch1, 252));
    store<U32>(value2, 276, load<U32>(scratch1, 284));
    store<U32>(value2, 280, load<U32>(scratch1, 288));
    store<U32>(value2, 284, load<U32>(scratch1, 292));
    store<U32>(scratch1, 292, 0u);
    store<U64>(scratch1, 284, 0ull);
    store<U16>(scratch4, 272, U32(load<U16>(scratch1, 312)));
    store<U64>(scratch4, 264, load<U64>(scratch1, 304));
    store<U64>(scratch4, 256, load<U64>(scratch1, 296));
    store<U32>((recordwriters367((value2 + 312u), value215)), 0u, 4428252u);
    store<U16>(value2, 940, U32(load<U16>(scratch1, 948)));
    store<U64>(value2, 944, load<U64>(scratch1, 952));
    store<U8>(value2, 952, U32(load<U8>(scratch1, 960)));
    store<U8>(value2, 960, U32(load<U8>(scratch1, 968)));
    store<U64>(value2, 976, load<U64>(scratch1, 984));
    store<U64>(value2, 969, load<U64>(scratch1, 977));
    store<U64>(value2, 961, load<U64>(scratch1, 969));
    store<U8>(value2, 992, U32(load<U8>(scratch1, 1000)));
    store<U32>(value2, 1008, load<U32>(scratch1, 1016));
    store<U32>((recordwriters367((value2 + 1016u), value122)), 0u, 4428252u);
    store<U16>(value2, 1644, U32(load<U16>(scratch1, 1652)));
    store<U32>((value2 + 1651u), 0u, load<U32>(value177, 3));
    store<U32>(value2, 1648, load<U32>(value177, 0));
    store<U64>(value2, 1660, load<U64>(value119, 0));
    store<U64>((value2 + 1668u), 0u, load<U64>(value119, 8));
    store<U8>((value2 + 1676u), 0u, U32(load<U8>(value119, 16)));
    store<U32>((value2 + 1688u), 0u, load<U32>(value118, 8));
    store<U64>(value2, 1680, load<U64>(value118, 0));
    store<U64>(value118, 0, 0ull);
    store<U32>(value118, 8, 0u);
    store<U64>((value2 + 1700u), 0u, load<U64>(value176, 8));
    store<U64>(value2, 1692, load<U64>(value176, 0));
    store<U32>(value2, 1716, load<U32>(scratch1, 1724));
    word0 = copymemory((value2 + 1720u), value212, 148u);
    store<U8>(frame, 0, value6);
    word0 = owners370(value122);
    indirect538(value26);
    ++value121;
    word0 = value121;
    if (word0 != 8u) goto repeat54;
    clientmem::popframe(scratch1, 10928);
    goto done52;
done53:;
    abortapp();
    __builtin_trap();
done52:;
    scratch4 = frame + 30984u;
    input = frame + 15408u;
    store<U64>(input, 16, load<U64>(value9, 16));
    value217 = load<U64>(value9, 24);
    store<U32>(input, 40, 0u);
    store<U64>(input, 32, 0ull);
    store<U64>(input, 24, value217);
    store<U32>(input, 32, load<U32>(value9, 32));
    store<U32>(input, 36, load<U32>(value9, 36));
    store<U32>(input, 40, load<U32>(value9, 40));
    store<U32>(value9, 40, 0u);
    store<U64>(value9, 32, 0ull);
    scratch1 = load<U32>((value9 + 64u), 0u);
    word0 = scratch1;
    if (!word0) {
        store<U32>((input + 64u), 0u, 0u);
        goto done116;
    }
    if ((value9 + 48u) == scratch1) {
        scratch1 = input + 48u;
        store<U32>(input, 64, scratch1);
        value2 = load<U32>(value9, 64);
        word0 = value2;
        word1 = scratch1;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done116;
    }
    store<U32>(input, 64, scratch1);
    store<U32>(value9, 64, 0u);
done116:;
    word0 = owners892((input + 72u), frame);
    store<U8>(input, 15568, 0u);
    store<U8>(input, 15424, 0u);
    store<U32>(input, 15420, 1u);
    scratch5 = clientmem::pushframe(31152);
    value6 = input;
    store<U64>(scratch5, 16, load<U64>(value6, 16));
    store<U64>(scratch5, 24, load<U64>(input, 24));
    store<U32>(scratch5, 32, load<U32>(input, 32));
    store<U32>(scratch5, 36, load<U32>(input, 36));
    store<U32>(scratch5, 40, load<U32>(input, 40));
    store<U32>(input, 40, 0u);
    store<U64>(input, 32, 0ull);
    scratch1 = scratch5 + 48u;
    value2 = load<U32>((input + 64u), 0u);
    word0 = value2;
    if (!word0) {
        store<U32>((scratch5 + 64u), 0u, 0u);
        goto done119;
    }
    if ((input + 48u) == value2) {
        store<U32>(scratch5, 64, scratch1);
        word0 = value2;
        word1 = scratch1;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done119;
    }
    store<U32>(scratch5, 64, value2);
    store<U32>(input, 64, 0u);
done119:;
    scratch3 = owners892((scratch5 + 72u), (input + 72u));
    store<U8>(scratch5, 15408, U32(load<U8>(input, 15408)));
    store<U32>(scratch5, 15420, load<U32>(input, 15420));
    value7 = copymemory((scratch5 + 15424u), (input + 15424u), 148u);
    store<U64>((scratch5 + 15592u), 0u, load<U64>(scratch5, 16));
    store<U64>((scratch5 + 15600u), 0u, load<U64>(scratch5, 24));
    store<U32>((scratch5 + 15608u), 0u, load<U32>(scratch5, 32));
    store<U64>((scratch5 + 15612u), 0u, load<U64>(scratch5, 36));
    store<U32>(scratch5, 32, 0u);
    store<U64>(scratch5, 36, 0ull);
    input = scratch5 + 15624u;
    value2 = load<U32>((scratch5 + 64u), 0u);
    word0 = value2;
    if (!word0) {
        store<U32>((scratch5 + 15640u), 0u, 0u);
        goto done122;
    }
    if (scratch1 == value2) {
        store<U32>(scratch5, 15640, input);
        word0 = scratch1;
        word1 = input;
        word2 = load<U32>(scratch5, 48);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done122;
    }
    store<U32>(scratch5, 64, 0u);
    store<U32>(scratch5, 15640, value2);
done122:;
    value2 = owners892((scratch5 + 15648u), scratch3);
    store<U8>(scratch5, 30984, U32(load<U8>(scratch5, 15408)));
    store<U32>(scratch5, 30996, load<U32>(scratch5, 15420));
    value9 = copymemory((scratch5 + 31000u), value7, 148u);
    store<U64>(scratch4, 24, load<U64>(scratch5, 15592));
    store<U64>(scratch4, 32, load<U64>(scratch5, 15600));
    store<U32>(scratch4, 40, load<U32>(scratch5, 15608));
    store<U32>(scratch4, 44, load<U32>(scratch5, 15612));
    store<U32>(scratch4, 48, load<U32>(scratch5, 15616));
    store<U32>(scratch5, 15616, 0u);
    store<U64>(scratch5, 15608, 0ull);
    value7 = load<U32>((scratch5 + 15640u), 0u);
    if (!value7) {
        store<U32>(scratch4, 72, 0u);
        goto done125;
    }
    if (input == value7) {
        value7 = scratch4 + 56u;
        store<U32>(scratch4, 72, value7);
        word0 = input;
        word1 = value7;
        word2 = load<U32>(scratch5, 15624);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done125;
    }
    store<U32>(scratch4, 72, value7);
    store<U32>(scratch5, 15640, 0u);
done125:;
    word0 = owners892((scratch4 + 80u), value2);
    store<U8>((scratch4 + 15416u), 0u, U32(load<U8>(scratch5, 30984)));
    store<U32>((scratch4 + 15428u), 0u, load<U32>(scratch5, 30996));
    word0 = copymemory((scratch4 + 15432u), value9, 148u);
    value9 = load<U8>(value2, 0);
    if (value9) {
        value7 = scratch5 + 15656u;
        value9 = value7 + (value9 * 1872u);
        do {
            textview{value7, 1680}.release();
            word0 = owners370((value7 + 1016u));
            indirect538((value7 + 32u));
            value7 = value7 + 1872u;
            word0 = value7;
        } while (word0 != value9);
    }
    store<U8>(value2, 0, 0u);
    value2 = load<U32>(scratch5, 15640);
    word1 = value2;
    if (input == word1) {
        word0 = load<U32>(scratch5, 15624) + 16u;
        goto done132;
    }
    if (value2) {
        input = value2;
        word0 = load<U32>(input, 0) + 20u;
    done132:;
        value2 = word0;
        word0 = input;
        word1 = load<U32>(value2, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch5, 15608, 0u);
    freeblock(load<U32>(scratch5, 15616));
    input = load<U8>(scratch3, 0);
    if (input) {
        value7 = scratch5 + 80u;
        input = value7 + (input * 1872u);
        do {
            textview{value7, 1680}.release();
            word0 = owners370((value7 + 1016u));
            indirect538((value7 + 32u));
            value7 = value7 + 1872u;
            word0 = value7;
        } while (word0 != input);
    }
    store<U8>(scratch3, 0, 0u);
    input = load<U32>(scratch5, 64);
    if (scratch1 == input) {
        word0 = load<U32>(scratch5, 48) + 16u;
        goto done138;
    }
    if (input) {
        scratch1 = input;
        word0 = load<U32>(scratch1, 0) + 20u;
    done138:;
        input = word0;
        word0 = scratch1;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch5, 32, 0u);
    freeblock(load<U32>(scratch5, 40));
    clientmem::popframe(scratch5, 31152);
    value2 = frame + 46568u;
    input = scratch4;
    store<U64>(value2, 32, load<U64>(input, 24));
    value217 = load<U64>(input, 32);
    store<U32>(value2, 56, 0u);
    store<U64>(value2, 48, 0ull);
    store<U64>(value2, 40, value217);
    store<U32>(value2, 48, load<U32>(input, 40));
    store<U32>(value2, 52, load<U32>(input, 44));
    store<U32>(value2, 56, load<U32>(input, 48));
    store<U32>(input, 48, 0u);
    store<U64>(input, 40, 0ull);
    scratch1 = load<U32>(input, 72);
    word0 = scratch1;
    if (!word0) {
        store<U32>(value2, 80, 0u);
        goto done140;
    }
    if ((input + 56u) == scratch1) {
        scratch1 = value2 + 64u;
        store<U32>(value2, 80, scratch1);
        scratch4 = load<U32>(input, 72);
        word0 = scratch4;
        word1 = scratch1;
        word2 = load<U32>(scratch4, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done140;
    }
    store<U32>(value2, 80, scratch1);
    store<U32>(input, 72, 0u);
done140:;
    word0 = owners892((value2 + 88u), (input + 80u));
    store<U8>((value2 + 15424u), 0u, U32(load<U8>((input + 15416u), 0u)));
    store<U32>((value2 + 15436u), 0u, (load<U32>((input + 15428u), 0u)));
    word0 = copymemory((value2 + 15440u), (input + 15432u), 148u);
    scratch5 = clientmem::pushframe(15600);
    store<U64>(scratch5, 40, load<U64>(value2, 32));
    store<U64>(scratch5, 48, load<U64>(value2, 40));
    store<U32>(scratch5, 56, load<U32>(value2, 48));
    store<U32>(scratch5, 60, load<U32>(value2, 52));
    store<U32>((scratch5 + 64u), 0u, load<U32>(value2, 56));
    store<U32>(value2, 56, 0u);
    store<U64>(value2, 48, 0ull);
    scratch1 = scratch5 + 72u;
    scratch4 = load<U32>(value2, 80);
    if (!scratch4) {
        store<U32>(scratch5, 88, 0u);
        goto done143;
    }
    if ((value2 + 64u) == scratch4) {
        store<U32>(scratch5, 88, scratch1);
        word0 = scratch4;
        word1 = scratch1;
        word2 = load<U32>(scratch4, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done143;
    }
    store<U32>(scratch5, 88, scratch4);
    store<U32>(value2, 80, 0u);
done143:;
    scratch4 = owners892((scratch5 + 96u), (value2 + 88u));
    store<U8>((scratch5 + 15432u), 0u, U32(load<U8>((value2 + 15424u), 0u)));
    store<U32>((scratch5 + 15444u), 0u, (load<U32>((value2 + 15436u), 0u)));
    scratch3 = copymemory((scratch5 + 15448u), (value2 + 15440u), 148u);
    store<U32>(6287224u, 0, 4430356u);
    store<U64>(6287264u, 0, load<U64>(scratch5, 40));
    store<U64>(6287272u, 0, load<U64>(scratch5, 48));
    store<U32>(6287280u, 0, load<U32>(scratch5, 56));
    store<U64>(6287284u, 0, load<U64>(scratch5, 60));
    store<U32>(scratch5, 56, 0u);
    store<U64>(scratch5, 60, 0ull);
    value7 = load<U32>(scratch5, 88);
    if (!value7) {
        store<U32>(6287312u, 0, 0u);
        goto done146;
    }
    if (scratch1 == value7) {
        store<U32>(6287312u, 0, 6287296u);
        word0 = scratch1;
        word1 = 6287296u;
        word2 = load<U32>(scratch5, 72);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done146;
    }
    store<U32>(6287312u, 0, value7);
    store<U32>(scratch5, 88, 0u);
done146:;
    word0 = owners892(6287320u, scratch4);
    store<U8>(6302656u, 0, U32(load<U8>(scratch5, 15432)));
    store<U32>(6302668u, 0, load<U32>(scratch5, 15444));
    word0 = copymemory(6302672u, scratch3, 148u);
    scratch3 = load<U8>(scratch4, 0);
    if (scratch3) {
        value7 = scratch5 + 104u;
        scratch3 = value7 + (scratch3 * 1872u);
        do {
            textview{value7, 1680}.release();
            word0 = owners370((value7 + 1016u));
            indirect538((value7 + 32u));
            value7 = value7 + 1872u;
            word0 = value7;
        } while (word0 != scratch3);
    }
    store<U8>(scratch4, 0, 0u);
    scratch4 = load<U32>(scratch5, 88);
    if (scratch1 == scratch4) {
        word0 = load<U32>(scratch5, 72) + 16u;
        goto done153;
    }
    if (scratch4) {
        scratch1 = scratch4;
        word0 = load<U32>(scratch1, 0) + 20u;
    done153:;
        scratch4 = word0;
        word0 = scratch1;
        word1 = load<U32>(scratch4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch5, 56, 0u);
    freeblock(load<U32>(scratch5, 64));
    clientmem::popframe(scratch5, 15600);
    scratch4 = load<U8>(value2, 88);
    if (scratch4) {
        scratch1 = value2 + 96u;
        scratch4 = scratch1 + (scratch4 * 1872u);
        do {
            textview{scratch1, 1680}.release();
            word0 = owners370((scratch1 + 1016u));
            indirect538((scratch1 + 32u));
            scratch1 = scratch1 + 1872u;
            word0 = scratch1;
        } while (word0 != scratch4);
    }
    store<U8>(value2, 88, 0u);
    scratch4 = load<U32>(value2, 80);
    word0 = scratch4;
    scratch1 = value2 + 64u;
    word1 = scratch1;
    if (word0 == word1) {
        word0 = load<U32>(scratch1, 0) + 16u;
        goto done159;
    }
    if (scratch4) {
        scratch1 = scratch4;
        word0 = load<U32>(scratch1, 0) + 20u;
    done159:;
        scratch4 = word0;
        word0 = scratch1;
        word1 = load<U32>(scratch4, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(value2, 48, 0u);
    freeblock(load<U32>(value2, 56));
    scratch1 = load<U8>(input, 80);
    if (scratch1) {
        scratch5 = input + 88u;
        scratch1 = scratch5 + (scratch1 * 1872u);
        do {
            textview{scratch5, 1680}.release();
            word0 = owners370((scratch5 + 1016u));
            indirect538((scratch5 + 32u));
            scratch5 = scratch5 + 1872u;
            word0 = scratch5;
        } while (word0 != scratch1);
    }
    store<U8>(input, 80, 0u);
    scratch1 = load<U32>(input, 72);
    word0 = scratch1;
    scratch5 = input + 56u;
    if (word0 == scratch5) {
        word0 = load<U32>(scratch5, 0) + 16u;
        goto done165;
    }
    if (scratch1) {
        scratch5 = scratch1;
        word0 = load<U32>(scratch5, 0) + 20u;
    done165:;
        scratch1 = word0;
        word0 = scratch5;
        word1 = load<U32>(scratch1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 40, 0u);
    freeblock(load<U32>(input, 48));
    scratch1 = load<U8>(value6, 72);
    if (scratch1) {
        input = value6 + 80u;
        scratch1 = input + (scratch1 * 1872u);
        do {
            textview{input, 1680}.release();
            word0 = owners370((input + 1016u));
            indirect538((input + 32u));
            input = input + 1872u;
            word0 = input;
        } while (word0 != scratch1);
    }
    store<U8>(value6, 72, 0u);
    scratch1 = load<U32>((value6 + 64u), 0u);
    word0 = scratch1;
    input = value6 + 48u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done171;
    }
    if (scratch1) {
        input = scratch1;
        word0 = load<U32>(input, 0) + 20u;
    done171:;
        scratch1 = word0;
        word0 = input;
        word1 = load<U32>(scratch1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(value6, 32, 0u);
    freeblock(load<U32>(value6, 40));
    input = load<U8>(frame, 0);
    if (input) {
        scratch4 = frame + 8u;
        input = scratch4 + (input * 1872u);
        do {
            textview{scratch4, 1680}.release();
            word0 = owners370((scratch4 + 1016u));
            indirect538((scratch4 + 32u));
            scratch4 = scratch4 + 1872u;
            word0 = scratch4;
        } while (word0 != input);
    }
    store<U8>(frame, 0, 0u);
    scratch1 = load<U32>((frame + 15400u), 0u);
    word0 = scratch1;
    input = frame + 15384u;
    if (word0 == input) {
        word0 = load<U32>(frame, 15384) + 16u;
        goto done177;
    }
    if (scratch1) {
        input = scratch1;
        word0 = load<U32>(input, 0) + 20u;
    done177:;
        scratch1 = word0;
        word0 = input;
        word1 = load<U32>(scratch1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((frame + 15368u), 0u, 0u);
    freeblock((load<U32>((frame + 15376u), 0u)));
    store<U8>(6302824u, 0, 1u);
branch2:;
    clientmem::popframe(frame, 62160);
    return 6287224u;
}

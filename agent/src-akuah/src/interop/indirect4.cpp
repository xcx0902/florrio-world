#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"

// 原函式 1768
void indirect1768(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (!input) {
        store<U32>(frame, 0, 371954u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value2 = load<U32>(6567920u, 0);
    store<U32>(6567920u, 0, 1u);
    if (value2) {
        do {
            if (S32(value1) <= 31) {
                ++value1;
                goto done6;
            }
            strings931(0u);
        done6:;
            value2 = load<U32>(6567920u, 0);
            store<U32>(6567920u, 0, 1u);
        } while (value2);
    }
    value2 = load<U32>(input, 36);
    store<U32>(input, 36, (value2 - 1u));
    if (S32(value2) >= 2) {
        store<U32>(6567920u, 0, 0u);
        goto done2;
    }
    value1 = load<U32>(6567924u, 0);
    word1 = value1;
    if (input == word1) {
        word0 = 6567924u;
        goto done10;
    }
    if (!value1) goto done9;
    do {
        value2 = value1;
        value1 = load<U32>(value2, 40);
        word0 = value1;
        if (!word0) goto done9;
    } while (input != value1);
    word0 = value2 + 40u;
done10:;
    store<U32>(word0, 0, load<U32>(input, 40));
done9:;
    store<U32>(6567920u, 0, 0u);
    value1 = load<U32>(input, 4);
    word0 = value1;
    if (!word0) goto done12;
    value2 = load<U32>(value1, 12);
    store<U32>(value1, 12, (value2 - 1u));
    if (S32(value2) > 1) goto done12;
    value2 = load<U32>(value1, 4);
    if (value2) {
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    word0 = value1;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done12:;
    word0 = input;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1769
U32 indirect1769(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(6567920u, 0);
    store<U32>(6567920u, 0, 1u);
    if (value1) {
        do {
            if (S32(value2) <= 31) {
                ++value2;
                goto done4;
            }
            strings931(0u);
        done4:;
            value1 = load<U32>(6567920u, 0);
            store<U32>(6567920u, 0, 1u);
        } while (value1);
    }
    value2 = load<U32>(6567924u, 0);
    if (value2) {
        do {
            if (input == load<U32>(value2, 0)) {
                store<U32>(value2, 36, (load<U32>(value2, 36) + 1u));
                store<U32>(6567920u, 0, 0u);
                goto done6;
            }
            value2 = load<U32>(value2, 40);
        } while (value2);
    }
    word1 = clientstate::allocatehook::get();
    value2 = reinterpret_cast<U32(*)(U32)>(word1)(44u);
    word0 = value2;
    if (!word0) {
        value2 = 0u;
        store<U32>(6567920u, 0, 0u);
        sdlerror(363739u, 0u);
        goto done6;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    if ((input & 4026531840u) != 268435456u) {
        sdlerror(399828u, 0u);
        word0 = 0u;
        goto done11;
    }
    store<U32>(frame, 28, U32(U32((input & 255u) < 3u) ? ((input >> 8) & 255u) : ((input << 3) & 2040u)));
    store<U32>(frame, 12, 0u);
    store<U32>(frame, 16, 0u);
    store<U32>(frame, 20, 0u);
    store<U32>(frame, 24, 0u);
    if (input != 390076419u) {
        if (input != 386930691u) goto done14;
        store<U32>(frame, 24, 255u);
        store<U32>(frame, 20, 65280u);
        store<U32>(frame, 16, 16711680u);
        goto done13;
    }
    store<U32>(frame, 24, 16711680u);
    store<U32>(frame, 20, 65280u);
    store<U32>(frame, 16, 255u);
    goto done13;
done14:;
    if (!((((input >> 24) & 15u) - 4u) <= 2u)) goto branch16;
    value1 = ((input >> 16) & 15u) - 1u;
    if (value1 >= 8u) {
        sdlerror(371760u, 0u);
        word0 = 0u;
        goto done11;
    }
    value7 = value1 << 2;
    value1 = load<U32>((value7 + 4575716u), 0u);
    value4 = load<U32>((value7 + 4575684u), 0u);
    value6 = load<U32>((value7 + 4575652u), 0u);
    value7 = load<U32>((value7 + 4575620u), 0u);
    switch ((((input >> 20) & 15u) - 1u)) {
        case 0: goto done24;
        case 1: goto done26;
        case 2: goto done25;
        case 3: goto done23;
        case 4: goto done19;
        case 5: goto done22;
        case 6: goto done20;
        case 7: goto done21;
        default: goto done18;
    }
done26:;
    store<U32>(frame, 24, value1);
    store<U32>(frame, 20, value4);
    store<U32>(frame, 16, value6);
    goto done13;
done25:;
    store<U32>(frame, 12, value1);
done24:;
    store<U32>(frame, 24, value4);
    store<U32>(frame, 20, value6);
    store<U32>(frame, 16, value7);
    goto done13;
done23:;
    store<U32>(frame, 24, value1);
    store<U32>(frame, 20, value4);
    store<U32>(frame, 16, value6);
    store<U32>(frame, 12, value7);
    goto done13;
done22:;
    store<U32>(frame, 16, value1);
    store<U32>(frame, 20, value4);
    store<U32>(frame, 24, value6);
    goto done13;
done21:;
    store<U32>(frame, 16, value1);
    store<U32>(frame, 20, value4);
    store<U32>(frame, 24, value6);
    store<U32>(frame, 12, value7);
    goto done13;
done20:;
    store<U32>(frame, 12, value1);
done19:;
    store<U32>(frame, 16, value4);
    store<U32>(frame, 20, value6);
    store<U32>(frame, 24, value7);
    goto done13;
done18:;
    sdlerror(371760u, 0u);
    word0 = 0u;
    goto done16;
branch16:;
    word0 = 1u;
done16:;
    goto done11;
done13:;
    word0 = 1u;
done11:;
    if (!word0) {
        store<U32>(6567920u, 0, 0u);
        word0 = value2;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        store<U32>(frame, 0, 371954u);
        sdlerror(399335u, frame);
        value2 = 0u;
        goto done6;
    }
    store<U64>(value2, 4, 0ull);
    store<U32>(value2, 0, input);
    store<U64>(value2, 36, 0ull);
    store<U64>(value2, 28, 0ull);
    store<U64>(value2, 20, 0ull);
    store<U64>(value2, 12, 0ull);
    value1 = load<U32>(frame, 28);
    store<U8>(value2, 8, value1);
    value4 = 8u;
    store<U8>(value2, 9, (sdiv<S32>((value1 + 7u), 8u)));
    value1 = load<U32>(frame, 24);
    store<U8>(value2, 28, 8u);
    store<U32>(value2, 12, value1);
    if (value1) {
        if (!(value1 & 1u)) {
            do {
                ++value5;
                value6 = value1 & 2u;
                value1 = value1 >> 1;
            } while (!value6);
            store<U8>(value2, 32, value5);
        }
        do {
            --value4;
            value5 = value1 & 2u;
            value1 = value1 >> 1;
        } while (value5);
        store<U8>(value2, 28, value4);
    }
    value1 = load<U32>(frame, 20);
    value5 = 0u;
    store<U8>(value2, 33, 0u);
    store<U32>(value2, 16, value1);
    value4 = 8u;
    store<U8>(value2, 29, 8u);
    if (value1) {
        if (!(value1 & 1u)) {
            do {
                ++value5;
                value6 = value1 & 2u;
                value1 = value1 >> 1;
            } while (!value6);
            store<U8>(value2, 33, value5);
        }
        do {
            --value4;
            value5 = value1 & 2u;
            value1 = value1 >> 1;
        } while (value5);
        store<U8>(value2, 29, value4);
    }
    value1 = load<U32>(frame, 16);
    value5 = 0u;
    store<U8>(value2, 34, 0u);
    store<U32>(value2, 20, value1);
    value4 = 8u;
    store<U8>(value2, 30, 8u);
    if (value1) {
        if (!(value1 & 1u)) {
            do {
                ++value5;
                value6 = value1 & 2u;
                value1 = value1 >> 1;
            } while (!value6);
            store<U8>(value2, 34, value5);
        }
        do {
            --value4;
            value5 = value1 & 2u;
            value1 = value1 >> 1;
        } while (value5);
        store<U8>(value2, 30, value4);
    }
    value1 = load<U32>(frame, 12);
    value5 = 0u;
    store<U8>(value2, 35, 0u);
    store<U32>(value2, 24, value1);
    value4 = 8u;
    store<U8>(value2, 31, 8u);
    if (value1) {
        if (!(value1 & 1u)) {
            do {
                ++value5;
                value6 = value1 & 2u;
                value1 = value1 >> 1;
            } while (!value6);
            store<U8>(value2, 35, value5);
        }
        do {
            --value4;
            value5 = value1 & 2u;
            value1 = value1 >> 1;
        } while (value5);
        store<U8>(value2, 31, value4);
    }
    store<U64>(value2, 36, 1ull);
    store<U32>(value2, 4, 0u);
    if ((input & 4026531840u) == 268435456u) {
        if ((((input >> 24) & 15u) - 1u) < 3u) goto done44;
    }
    store<U32>(value2, 40, load<U32>(6567924u, 0));
    store<U32>(6567924u, 0, value2);
done44:;
    store<U32>(6567920u, 0, 0u);
done6:;
    clientmem::popframe(frame, 32);
    return value2;
}

// 原函式 1779
void indirect1779(U32 arg1, U64 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2;
    F32 value9 = 0;
    U64 wide0;
    frame = clientmem::pushframe(144);
    value3 = U32(arg2);
    value4 = U32((arg2 >> (32ull & 63)));
    switch ((value4 - 1u)) {
        case 0: goto done6;
        case 1: goto done4;
        case 2: goto done5;
        default: goto done4;
    }
done6:;
    switch ((U32(load<U8>(value3, 0)) - 99u)) {
        case 0: goto done7;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done4;
        case 4: goto done4;
        case 5: goto done4;
        case 6: goto done4;
        case 7: goto done4;
        case 8: goto done4;
        case 9: goto done4;
        case 10: goto done4;
        case 11: goto done9;
        case 12: goto done4;
        case 13: goto done4;
        case 14: goto done4;
        case 15: goto done4;
        case 16: goto done8;
        default: goto done4;
    }
done9:;
    word0 = load<U32>(arg1, 16);
    value4 = (word0 + (load<U32>(arg1, 8) * 28u)) - 28u;
    word0 = value4;
    if (U32(load<U8>(word0, 24)) != 1u) {
        word0 = load<U32>(arg1, 4);
        arg2 = load<U64>(word0, 0);
        store<U32>(frame, 20, value3);
        store<U32>(frame, 16, 1u);
        store<U64>(frame, 24, U64(__builtin_rotateleft64(arg2, 32ull)));
        recordwriters381(376911u, (frame + 16u));
        goto done3;
    }
    value3 = load<U32>(arg1, 0);
    value9 = load<F32>(value4, 0);
    store<U8>(frame, 116, 0u);
    store<U64>(frame, 96, 0ull);
    store<U64>(frame, 101, 0ull);
    store<U16>(frame, 124, 2u);
    store<F32>(frame, 120, value9);
    indirect488((value3 + 4u), (frame + 96u));
    value3 = load<U32>(frame, 104);
    value6 = load<U32>(frame, 96);
    word0 = value6;
    if (!word0) goto done11;
    arg2 = load<U64>(4429136u, 0);
    value4 = value3;
    if (value6 & 1u) {
        value4 = load<U8>(value3, 52);
        word0 = value4;
        if (word0 != 255u) {
            store<U64>(frame, 136, arg2);
            word0 = frame + 128u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 136u) + (value4 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value4 = value3 + 56u;
    }
    if (!((value6 - 1u) & 536870911u)) goto done11;
    value6 = value3 + (value6 * 56u);
    do {
        value7 = load<U8>(value4, 52);
        word0 = value7;
        if (word0 != 255u) {
            store<U64>(frame, 136, arg2);
            word0 = frame + 128u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 136u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        value7 = load<U8>(value4, 108);
        word0 = value7;
        if (word0 != 255u) {
            store<U64>(frame, 136, arg2);
            word0 = frame + 128u;
            word1 = value4 + 60u;
            word2 = load<U32>(((frame + 136u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 108, 255u);
        value4 = value4 + 112u;
        word0 = value4;
    } while (word0 != value6);
done11:;
    freeblock(value3);
    store<U32>(arg1, 8, (load<U32>(arg1, 8) - 1u));
    goto done3;
done8:;
    word0 = load<U32>(arg1, 16);
    value4 = load<U32>(arg1, 8);
    if (U32(load<U8>(((word0 + (value4 * 28u)) - 4u), 0u)) != 2u) {
        word0 = load<U32>(arg1, 4);
        arg2 = load<U64>(word0, 0);
        store<U32>(frame, 36, value3);
        store<U32>(frame, 32, 1u);
        store<U64>(frame, 40, U64(__builtin_rotateleft64(arg2, 32ull)));
        recordwriters381(376679u, (frame + 32u));
        goto done3;
    }
    store<U32>(arg1, 8, (value4 - 1u));
    goto done3;
done7:;
    word0 = load<U32>(arg1, 16);
    value4 = load<U32>(arg1, 8);
    if (U32(load<U8>(((word0 + (value4 * 28u)) - 4u), 0u)) != 3u) {
        word0 = load<U32>(arg1, 4);
        arg2 = load<U64>(word0, 0);
        store<U32>(frame, 52, value3);
        store<U32>(frame, 48, 1u);
        store<U64>(frame, 56, U64(__builtin_rotateleft64(arg2, 32ull)));
        recordwriters381(377298u, (frame + 48u));
        goto done3;
    }
    store<U32>(arg1, 8, (value4 - 1u));
    goto done3;
done5:;
    if (comparebytes(value3, 384402u, 3u)) goto done4;
    word0 = load<U32>(arg1, 16);
    value5 = word0 + (load<U32>(arg1, 8) * 28u);
    word0 = value5;
    if (U32(load<U8>((word0 - 4u), 0u)) != 4u) {
        word0 = load<U32>(arg1, 4);
        arg2 = load<U64>(word0, 0);
        store<U32>(frame, 84, value3);
        store<U32>(frame, 80, 3u);
        store<U64>(frame, 88, U64(__builtin_rotateleft64(arg2, 32ull)));
        recordwriters381(376911u, (frame + 80u));
        goto done3;
    }
    if (!(U32(load<U8>(6490720u, 0)) & 1u)) {
        store<U8>(6490720u, 0, 1u);
        word0 = load<U32>(arg1, 16);
        value5 = word0 + (load<U32>(arg1, 8) * 28u);
        word0 = value5;
        if (U32(load<U8>((word0 - 4u), 0u)) != 4u) goto done2;
    }
    arg2 = load<U64>((value5 - 12u), 0u);
    value8 = U32(arg2);
    value7 = U32((arg2 >> (32ull & 63)));
    word0 = value7;
    if (word0 < 4u) {
        value4 = value8;
        value5 = value7;
        value6 = value5;
        word0 = value6;
        goto done21;
    }
    value6 = value7 - 4u;
    word0 = value6;
    if (word0 & 4u) {
        value3 = value7;
        value5 = value3;
        word0 = value5;
        word0 = value8;
        goto done23;
    }
    value3 = load<U32>(value8, 0) * 1540483477u;
    value5 = (((value3 >> 24) ^ value3) * 1540483477u) ^ (value7 * 1540483477u);
    value3 = value6;
    word0 = value8 + 4u;
done23:;
    value4 = word0;
    if (value6 < 4u) goto done21;
    value6 = value3;
    do {
        value3 = load<U32>(value4, 4) * 1540483477u;
        word0 = ((value3 >> 24) ^ value3) * 1540483477u;
        value3 = load<U32>(value4, 0) * 1540483477u;
        value5 = word0 ^ (((((value3 >> 24) ^ value3) * 1540483477u) ^ (value5 * 1540483477u)) * 1540483477u);
        value4 = value4 + 8u;
        value6 = value6 - 8u;
        word0 = value6;
    } while (word0 > 3u);
done21:;
    switch ((value6 - 1u)) {
        case 0: goto done27;
        case 1: goto done28;
        case 2: goto done29;
        default: goto done26;
    }
done29:;
    value5 = (U32(load<U8>(value4, 2)) << 16) ^ value5;
done28:;
    value5 = (U32(load<U8>(value4, 1)) << 8) ^ value5;
done27:;
    value5 = (value5 ^ U32(load<U8>(value4, 0))) * 1540483477u;
done26:;
    value3 = ((value5 >> 13) ^ value5) * 1540483477u;
    arg2 = (U64(((value3 >> 15) ^ value3))) * 3432918353ull;
    arg2 = (((arg2 >> (32ull & 63)) ^ arg2) & 127ull) * 72340172838076673ull;
    arg2 = (arg2 & ((arg2 ^ 36170086419038463ull) - 72340172838076673ull)) & 36170086419038336ull;
    if (!value7) {
        if (!arg2) goto done30;
        word0 = load<U32>(4u, 0);
        value3 = load<U8>(11u, 0);
        value3 = U32(U32(S32(S8(value3)) < 0) ? word0 : value3);
        do {
            if (!value3) goto done30;
            arg2 = (arg2 - 1ull) & arg2;
            wide0 = arg2;
        } while (!U32(!wide0));
        goto done30;
    }
    if (!arg2) goto done30;
    do {
        arg2 = (arg2 - 1ull) & arg2;
        wide0 = arg2;
    } while (wide0 != 0ull);
done30:;
    word0 = load<U32>(arg1, 4);
    arg2 = load<U64>(word0, 0);
    store<U32>(frame, 68, value8);
    store<U32>(frame, 64, value7);
    store<U64>(frame, 72, U64(__builtin_rotateleft64(arg2, 32ull)));
    recordwriters381(376638u, (frame + 64u));
    store<U32>(arg1, 8, (load<U32>(arg1, 8) - 1u));
    goto done3;
done4:;
    word0 = load<U32>(arg1, 4);
    arg2 = load<U64>(word0, 0);
    store<U32>(frame, 4, value3);
    store<U32>(frame, 0, value4);
    store<U64>(frame, 8, U64(__builtin_rotateleft64(arg2, 32ull)));
    recordwriters381(376595u, frame);
done3:;
    clientmem::popframe(frame, 144);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1786
void indirect1786(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word2;
    frame = clientmem::pushframe(16);
    if (!arg1) {
        store<U32>(frame, 0, 369943u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value3 = load<U32>(arg1, 44);
    if (S32(value3) <= 0) goto done2;
    value8 = load<U32>(arg1, 48);
    if (S32(value8) <= 0) goto done2;
    value2 = load<U32>(arg1, 8);
    if (!value2) goto done2;
    value5 = load<U32>(arg1, 12);
    if (!value5) goto done2;
    value7 = load<U32>(arg1, 20);
    if (!value7) {
        sdlerror(398421u, 0u);
        goto done2;
    }
    value6 = load<U32>(arg1, 4);
    value9 = load<U8>(value6, 8);
    if (value9 <= 7u) {
        if (load<U32>(arg1, 36)) goto done6;
        if (load<U32>(arg1, 40)) goto done6;
        if (value2 != value3) goto done6;
        if (value3 != value5) goto done6;
        if (value9 != 4u) goto done6;
        word2 = load<U32>(arg1, 16) * value3;
        word0 = fillmemory(value7, ((arg2 << 4) | arg2), word2);
        goto done2;
    done6:;
        sdlerror(371881u, 0u);
        goto done2;
    }
    value2 = 1428u;
    value5 = load<U8>(value6, 9);
    switch ((value5 - 1u)) {
        case 0: goto done8;
        case 1: goto done11;
        case 2: goto done7;
        case 3: goto done10;
        default: goto done9;
    }
done11:;
    arg2 = (arg2 << 16) | arg2;
    value2 = 1429u;
    goto done7;
done10:;
    value2 = 1430u;
    goto done7;
done9:;
    sdlerror(371781u, 0u);
    goto done2;
done8:;
    arg2 = (arg2 << 8) | arg2;
    arg2 = (arg2 << 16) | arg2;
    value2 = 1431u;
done7:;
    value6 = load<U32>(arg1, 16);
    word0 = value7 + (value6 * load<U32>(arg1, 40));
    word0 = word0 + (load<U32>(arg1, 36) * value5);
    reinterpret_cast<void(*)(U32, U32, U32, U32, U32)>(value2)(word0, value6, arg2, value3, value8);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1787
void indirect1787(U64 arg1, U64 arg2, U32 arg3, F32 arg4, F32 arg5) {
    U32 value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0, word0;
    U32 word1;
    F32 value10 = 0, value11 = 0;
    frame = clientmem::pushframe(80);
    value5 = load<U32>(6568132u, 0);
    if (S32(value5) <= 0) goto done4;
    value8 = load<U32>(6568136u, 0);
    do {
        value9 = load<U32>((value8 + (value6 << 2)), 0u);
        if (!(arg1 != load<U64>(value9, 0))) goto branch6;
        ++value6;
        word0 = value6;
    } while (word0 != value5);
    goto done4;
branch6:;
    if (!(S32(value5) > S32(value6))) {
    done4:;
        arg3 = U32(arg1);
        word0 = load<U32>(6568176u, 0);
        if (load<U32>(word0, 12)) {
            store<U32>(frame, 16, arg3);
            sdlerror(392023u, (frame + 16u));
            arg3 = load<U32>(6568176u, 0);
            word0 = arg3;
            word1 = load<U32>(arg3, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            goto done2;
        }
        store<U32>(frame, 0, arg3);
        sdlerror(370970u, frame);
        goto done2;
    }
    if (!arg3) goto done9;
    if (arg1 == 18446744073709551615ull) goto done9;
    if (!load<U32>(6567840u, 0)) goto done9;
    if (!(U32(load<U8>(6568140u, 0)) & 1u)) goto done9;
    if (load<U64>(6568144u, 0) != arg1) goto done9;
    if (load<U64>(6568152u, 0) != arg2) goto done9;
    value6 = load<U32>(arg3, 28);
    value10 = F32(S32(value6)) * arg5;
    if (__builtin_fabsf(value10) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done10;
    }
    word0 = 2147483648u;
done10:;
    value5 = word0;
    value5 = U32(S32(value5) > 0) ? word0 : 0u;
    value6 = U32(U32(S32(value5) < S32(value6)) ? value5 : (value6 - 1u));
    word0 = arg3;
    value5 = load<U32>(arg3, 24);
    value10 = F32(S32(value5)) * arg4;
    if (__builtin_fabsf(value10) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done12;
    }
    word1 = 2147483648u;
done12:;
    value8 = word1;
    value8 = U32(S32(value8) > 0) ? word1 : 0u;
    value5 = U32(S32(value5) > S32(value8)) ? value8 : (value5 - 1u);
    if (!indirect929(word0, value5, value6, 0u)) goto done8;
    indirect693(arg3, 4294967295u, 0u, value5, value6);
    goto done8;
done9:;
    if (arg1 != 18446744073709551615ull) goto done8;
    if (!load<U32>(6567844u, 0)) goto done2;
done8:;
    value8 = load<U32>(value9, 12);
    if (S32(value8) <= 0) goto done15;
    value9 = load<U32>(value9, 20);
    value6 = 0u;
    do {
        value5 = load<U32>((value9 + (value6 << 2)), 0u);
        if (!(arg2 != load<U64>(value5, 0))) goto branch17;
        ++value6;
        word0 = value6;
    } while (word0 != value8);
    goto done15;
branch17:;
    if (!(S32(value6) < S32(value8))) {
    done15:;
        indirect1014(arg1, arg2, arg3, 1u, arg4, arg5);
        goto done2;
    }
    value10 = arg5 - load<F32>(value5, 12);
    value11 = arg4 - load<F32>(value5, 8);
    if (value11 != 0.0f) goto done18;
    if (value10 != 0.0f) goto done18;
    if ((1.0f - load<F32>(value5, 16)) == 0.0f) goto done2;
done18:;
    store<U32>(value5, 16, 1065353216u);
    store<F32>(value5, 12, arg5);
    store<F32>(value5, 8, arg4);
    value6 = load<U32>(6563532u, 0);
    if (value6) {
        if ((U32(load<U8>(value6, 0)) & 4u)) goto done2;
    }
    store<U32>(frame, 64, 1065353216u);
    store<F32>(frame, 60, value10);
    store<F32>(frame, 56, value11);
    store<F32>(frame, 52, arg5);
    store<F32>(frame, 48, arg4);
    store<U64>(frame, 40, arg2);
    store<U64>(frame, 32, arg1);
    store<U32>(frame, 24, 1794u);
    word0 = frame;
    if (arg3) {
        value6 = load<U32>(6568176u, 0);
        word1 = value6;
        if (!word1) {
            sdlerror(399562u, 0u);
            word1 = 0u;
            goto done21;
        }
        if (load<U32>(arg3, 0) != (value6 + 388u)) {
            sdlerror(365336u, 0u);
            word1 = 0u;
            goto done21;
        }
        word1 = load<U32>(arg3, 4);
    done21:;
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U32>(word0, 68, word1);
    word0 = pushevent((frame + 24u));
done2:;
    clientmem::popframe(frame, 80);
}

// 原函式 1789
void indirect1789(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(288);
    store<U32>(frame, 284, arg4);
    if (U32(U32(arg1 == 2u) ? 4u : (arg1 ? 6u : 3u)) > arg2) goto done2;
    word1 = clientstate::allocatehook::get();
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)(12u);
    if (arg1) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        sdlerror(370027u, 0u);
        store<U64>(arg1, 0, 0ull);
        store<U32>(arg1, 8, 0u);
        word0 = arg1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done3;
    }
    sdlerror(363739u, 0u);
done3:;
    arg1 = load<U32>(frame, 284);
    store<U32>(frame, 12, arg1);
    arg4 = arg3 ? arg3 : 4601969u;
    arg1 = buffers736((frame + 16u), 256u, arg4, arg1);
    word0 = arg1;
    if (S32(word0) < 0) goto done2;
    if (arg1 < 256u) {
        arg3 = frame + 16u;
        goto done5;
    }
    ++arg1;
    word1 = clientstate::allocatehook::get();
    arg3 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    if (!arg3) goto done2;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    value5 = load<U32>(frame, 284);
    store<U32>(frame, 12, value5);
    arg1 = buffers736(arg3, arg1, arg4, value5);
done5:;
    if (S32(arg1) <= 0) goto done7;
    arg4 = arg1 + arg3;
    value5 = arg4 - 1u;
    if (U32(load<U8>(value5, 0)) != 10u) goto done7;
    store<U8>(value5, 0, 0u);
    if (arg1 < 2u) goto done7;
    arg1 = arg4 - 2u;
    word0 = arg1;
    if (U32(load<U8>(word0, 0)) != 13u) goto done7;
    store<U8>(arg1, 0, 0u);
done7:;
    store<U32>(frame, 0, (load<U32>(((arg2 << 2) + 4563616u), 0u)));
    store<U32>(frame, 4, arg3);
    recordwriters1921(427693u, frame);
    if (arg3 == (frame + 16u)) goto done2;
    word0 = arg3;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
    clientmem::popframe(frame, 288);
}

// 原函式 1790
void indirect1790(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(6564640u, 0);
    if (input) goto done2;
    if (!value1) goto done2;
    do {
        if (U32(load<U8>((value2 + 6565158u), 0u)) == 1u) {
            word0 = strings1134(1u, 0u, value2);
        }
        ++value2;
        word0 = value2;
    } while (word0 != 512u);
    value1 = load<U32>(6564640u, 0);
done2:;
    if (!value1) goto done5;
    if (input == value1) goto done5;
    if (U32(load<U8>(value1, 49)) & 64u) {
        if (!load<U32>(6567756u, 0)) {
            sdlerror(399742u, 0u);
            goto done7;
        }
        store<U32>(6567856u, 0, 0u);
        indirect1015();
    done7:;
        value2 = load<U32>(6567756u, 0);
        word0 = value2;
        if (!word0) goto done9;
        value1 = load<U32>(6567860u, 0);
        if (!value1) goto done9;
        store<U32>(value1, 48, (load<U32>(value1, 48) & 4294950911u));
        store<U32>(6567860u, 0, 0u);
        if (S32(reinterpret_cast<U32(*)(U32)>(value2)(0u)) >= 0) goto done9;
        store<U32>(value1, 48, (load<U32>(value1, 48) | 16384u));
        store<U32>(6567860u, 0, value1);
    done9:;
        word0 = load<U32>(6564640u, 0);
        goto done6;
    }
    word0 = value1;
done6:;
    strings646(word0, 13u, 0u, 0u);
    value1 = load<U32>(6563516u, 0);
    if (value1) {
        if ((U32(load<U8>(value1, 0)) & 8u)) goto done5;
    }
    value1 = load<U32>(6568176u, 0);
    if (!value1) goto done5;
    value2 = load<U32>(value1, 292);
    word0 = value2;
    if (!word0) goto done5;
    word0 = value1;
    word1 = value2;
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done5:;
    store<U32>(6564640u, 0, input);
    if (!input) goto done11;
    strings646(input, 12u, 0u, 0u);
    input = load<U32>(6563516u, 0);
    if (input) {
        if ((U32(load<U8>(input, 0)) & 8u)) goto done11;
    }
    input = load<U32>(6568176u, 0);
    if (!input) goto done11;
    value1 = load<U32>(input, 288);
    if (!value1) goto done11;
    reinterpret_cast<void(*)(U32)>(value1)(input);
done11:;
}

// 原函式 1795
void indirect1795(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2, word4;
    U64 value8 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(arg2, 0, 0u);
    if (!arg1) goto done2;
    if (U32(load<U8>(arg1, 0)) != 64u) {
        store<U32>(frame, 12, arg1);
        goto done3;
    }
    value5 = browserhooks1346((arg1 + 1u), 401654u);
    if (!value5) {
        store<U32>(frame, 0, 401282u);
        sdlerror(399335u, frame);
        goto done2;
    }
    word2 = load<U32>(value5, 0);
    value8 = reinterpret_cast<U64(*)(U32)>(word2)(value5);
    value8 = U32(S64(value8) < S64(0ull)) ? 1024ull : value8;
    arg1 = U32(value8) + 1u;
    word1 = clientstate::allocatehook::get();
    value3 = reinterpret_cast<U32(*)(U32)>(word1)((arg1 ? arg1 : 1u));
    if (value3) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
    }
    arg1 = 0u;
    do {
        if (S64(value8) < S64((U64(arg1) + 1024ull))) {
            value2 = arg1 + 1025u;
            word2 = clientstate::reallochook::get();
            value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, ((value2 | value3) ? value2 : 1u));
            if (value3) goto done11;
            if (!value2) goto done11;
            clientstate::allocations::set((clientstate::allocations::get() + 1u));
            goto done10;
        done11:;
            if (value2) goto done10;
            if (value3) {
                word0 = value3;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value3 = 0u;
            sdlerror(363739u, 0u);
            goto done7;
        done10:;
            value8 = U64((arg1 + 1024u));
            value3 = value2;
        }
        value2 = arg1 + value3;
        word4 = load<U32>(value5, 8);
        value6 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word4)(value5, value2, 1u, (U32(value8) - arg1));
        arg1 = value6 + arg1;
    } while (value6);
    store<U8>(value2, 0, 0u);
done7:;
    word1 = load<U32>(value5, 16);
    word0 = reinterpret_cast<U32(*)(U32)>(word1)(value5);
    store<U32>(frame, 12, value3);
    arg1 = value3;
    if (!arg1) goto done2;
done3:;
repeat13:;
    arg1 = buffers675(arg1, 365047u);
    store<U32>(frame, 12, arg1);
    if (!arg1) goto done14;
    value6 = values1794(arg1, (frame + 12u));
    word1 = load<U32>(frame, 12);
    arg1 = buffers675(word1, 365047u);
    store<U32>(frame, 12, arg1);
    if (!arg1) goto done14;
    value7 = values1794(arg1, (frame + 12u));
    arg1 = load<U32>(arg2, 0);
    if (arg1 != load<U32>(arg2, 4)) {
        value2 = load<U32>(arg2, 8);
        goto done15;
    }
    value5 = load<U32>(arg2, 8);
    arg1 = arg1 + 16u;
    value2 = arg1 << 2;
    word2 = clientstate::reallochook::get();
    value2 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, ((value2 | value5) ? value2 : 1u));
    if (value5) goto done18;
    if (!value2) goto done18;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done17;
done18:;
    if (!value2) goto done14;
done17:;
    store<U32>(arg2, 4, arg1);
    store<U32>(arg2, 8, value2);
    arg1 = load<U32>(arg2, 0);
done15:;
    store<U32>(arg2, 0, (arg1 + 1u));
    store<U32>((value2 + (arg1 << 2)), 0u, ((value7 & 65535u) | (value6 << 16)));
    arg1 = load<U32>(frame, 12);
    goto repeat13;
done14:;
    if (!value3) goto done2;
    word0 = value3;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1800
void indirect1800(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (!input) {
        store<U32>(frame, 0, 384955u);
        sdlerror(399335u, frame);
        goto done2;
    }
    value2 = load<U32>(input, 168);
    if (!value2) goto done4;
    value5 = load<U32>(value2, 12);
    value7 = (value5 + (load<U32>(input, 236) << 1)) - 1u;
    value8 = udiv(value7, value5);
    value3 = load<U32>(value2, 8);
    value1 = load<U32>(value2, 0);
    if (!value1) {
        value1 = value3;
        goto done5;
    }
    store<U32>(load<U32>(value2, 4), 8u, value3);
done5:;
    value3 = value2 + 8u;
    store<U32>(value2, 16, 0u);
    store<U64>(value2, 0, 0ull);
    store<U32>(value2, 8, value1);
    if (!value1) goto done7;
    if (value5 > value7) goto done7;
    do {
        value3 = value1 + 8u;
        value1 = load<U32>(value1, 8);
        if (!value1) goto done7;
        ++value6;
        word0 = value6;
    } while (word0 < value8);
done7:;
    store<U32>(value3, 0, 0u);
    if (!value1) goto done4;
    do {
        value3 = load<U32>(value1, 8);
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value1 = value3;
    } while (value1);
done4:;
    value1 = load<U32>(input, 256);
    if (value1) {
        reinterpret_cast<void(*)(U32)>(value1)(input);
    }
    store<U32>(input, 184, 0u);
    store<U32>(input, 172, 1u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1802
U32 indirect1802(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1, word2, word5;
    F64 decimal0;
    F64 roundedup;
    value8 = load<U32>(arg1, 172);
    store<U32>(arg1, 172, 0u);
    value3 = arg3;
    if (load<U32>(arg1, 0)) {
        value3 = load<U32>(arg1, 28) * arg3;
    }
    value5 = load<U32>(arg1, 240);
    word0 = load<U32>(arg1, 216);
    if (word0 == load<U32>(arg1, 204)) {
        goto done3;
    }
    decimal0 = load<F64>(arg1, 224);
    value6 = U32(load<U8>(arg1, 232)) << 2;
    decimal0 = decimal0 * F64(S32(sdiv<S32>(value3, value6)));
    roundedup = __builtin_ceil(decimal0);
    if (__builtin_fabs(roundedup) < 2147483648.0) {
        word0 = __builtin_wasm_trunc_s_i32_f64(roundedup);
        goto done5;
    }
    word0 = 2147483648u;
done5:;
    value6 = word0 * value6;
    value3 = value6 + value3;
done3:;
    value4 = load<U32>(arg1, 188);
    if (load<U32>(arg1, 84)) {
        word0 = load<U32>(arg1, 112) * value3;
        goto done8;
    }
    word0 = value3;
done8:;
    value5 = value5 << 2;
    value7 = word0 + value5;
    if (S32(value7) <= S32(load<U32>(arg1, 192))) {
        value3 = value4;
        goto done7;
    }
    value3 = value7 + 32u;
    word2 = clientstate::reallochook::get();
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, ((value3 | value4) ? value3 : 1u));
    if (value4) goto done11;
    if (!value3) goto done11;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done10;
done11:;
    if (value3) goto done10;
    sdlerror(363739u, 0u);
    return 4294967295u;
done10:;
    store<U32>(arg1, 192, value7);
    store<U32>(arg1, 188, value3);
done7:;
    value4 = value3 & 15u;
    value3 = value3 + (value4 ? (16u - value4) : 0u);
    if (!value3) {
        return 4294967295u;
    }
    value4 = value8 ? 0u : value5;
    arg2 = copymemory((value3 + value4), arg2, arg3);
    if (!load<U32>(arg1, 0)) goto done13;
    store<U32>(arg1, 24, arg3);
    store<U32>(arg1, 20, arg3);
    store<U32>(arg1, 16, arg2);
    arg2 = load<U32>(arg1, 40);
    if (!arg2) goto done13;
    store<U32>(arg1, 80, 0u);
    word0 = arg1;
    word1 = load<U16>(arg1, 4);
    reinterpret_cast<void(*)(U32, U32)>(arg2)(word0, word1);
    arg3 = load<U32>(arg1, 24);
done13:;
    word0 = load<U32>(arg1, 216);
    if (word0 != load<U32>(arg1, 204)) {
        if (value4) {
            word1 = load<U32>(arg1, 244);
            word0 = copymemory(value3, word1, value4);
            arg3 = arg3 + value4;
        }
        word0 = load<U32>(arg1, 244);
        value4 = arg3 - value5;
        word0 = copymemory(word0, (value3 + value4), value5);
        word0 = 0u;
        if (S32(arg3) <= S32(value5)) goto done14;
        word1 = value3;
        value3 = arg3 + value3;
        word5 = load<U32>(arg1, 252);
        arg3 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(arg1, word1, value4, value3, value6);
    }
    arg2 = arg1 + 84u;
    if (!load<U32>(arg2, 0)) goto done18;
    if (S32(arg3) <= 0) goto done18;
    store<U32>(arg1, 108, arg3);
    store<U32>(arg1, 104, arg3);
    store<U32>(arg1, 100, value3);
    value4 = load<U32>(arg1, 124);
    if (!value4) goto done17;
    store<U32>(arg1, 164, 0u);
    word0 = arg2;
    word1 = load<U16>(arg1, 88);
    reinterpret_cast<void(*)(U32, U32)>(value4)(word0, word1);
    arg3 = load<U32>(arg1, 108);
done18:;
    if (arg3) goto done17;
    return 0u;
done17:;
    word0 = load<U32>(arg1, 168);
    word0 = indirect1803(word0, value3, arg3);
done14:;
    return word0;
}

// 原函式 1803
U32 indirect1803(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    if (!arg1) {
        store<U32>(frame, 0, 394129u);
        sdlerror(399335u, frame);
        goto done3;
    }
    value5 = load<U32>(arg1, 4);
    if (value5) {
        value7 = load<U32>(value5, 0);
    }
    value9 = load<U32>(arg1, 0);
    value8 = load<U32>(arg1, 12);
    do {
        value3 = load<U32>(arg1, 4);
        if (value3) {
            value4 = load<U32>(value3, 0);
            word0 = value4;
            if (word0 < value8) goto done8;
        }
        value3 = load<U32>(arg1, 8);
        if (value3) {
            store<U32>(arg1, 8, load<U32>(value3, 8));
            goto done10;
        }
        value3 = load<U32>(arg1, 12) + 12u;
        word1 = clientstate::allocatehook::get();
        value3 = reinterpret_cast<U32(*)(U32)>(word1)((value3 ? value3 : 1u));
        if (!value3) goto done6;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
    done10:;
        value4 = 0u;
        store<U32>(value3, 8, 0u);
        store<U64>(value3, 0, 0ull);
        value10 = load<U32>(arg1, 4);
        store<U32>((value10 ? (value10 + 8u) : arg1), 0u, value3);
        store<U32>(arg1, 4, value3);
    done8:;
        word0 = (value3 + value4) + 12u;
        value4 = value8 - value4;
        value4 = U32(arg3 < value4) ? arg3 : value4;
        word0 = copymemory(word0, arg2, value4);
        store<U32>(value3, 0, (load<U32>(value3, 0) + value4));
        store<U32>(arg1, 16, (load<U32>(arg1, 16) + value4));
        arg2 = arg2 + value4;
        arg3 = arg3 - value4;
    } while (arg3);
    word0 = 0u;
    goto done2;
done6:;
    if (!value5) {
        value3 = load<U32>(arg1, 0);
        goto done12;
    }
    store<U32>(value5, 0, value7);
    value3 = load<U32>(value5, 8);
    store<U32>(value5, 8, 0u);
done12:;
    store<U32>(arg1, 8, 0u);
    store<U32>(arg1, 4, value5);
    store<U32>(arg1, 0, value9);
    if (value3) {
        do {
            arg1 = load<U32>(value3, 8);
            word0 = value3;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value3 = arg1;
        } while (value3);
    }
    sdlerror(363739u, 0u);
done3:;
    word0 = 4294967295u;
done2:;
    value3 = word0;
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 1807
void indirect1807() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, frame = 0;
    U32 value6 = 0, word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    value0 = load<U32>(6568132u, 0);
    if (!value0) goto done2;
    value6 = value0;
repeat3:;
    value3 = 0u;
    value4 = load<U32>(6568136u, 0);
    --value6;
    word0 = load<U32>((value4 + (value6 << 2)), 0u);
    value7 = load<U64>(word0, 0);
    value2 = S32(value0) <= 0;
    if (value2) goto done6;
    do {
        word0 = load<U32>((value4 + (value3 << 2)), 0u);
        if (load<U64>(word0, 0) == value7) goto done7;
        ++value3;
        word0 = value3;
    } while (word0 != value0);
    value3 = 4294967295u;
done7:;
    value1 = 0u;
    if (value2) goto done6;
    do {
        value2 = load<U32>((value4 + (value1 << 2)), 0u);
        if (!(value7 != load<U64>(value2, 0))) goto branch10;
        ++value1;
        word0 = value1;
    } while (word0 != value0);
    goto done6;
branch10:;
    if (!(S32(value0) > S32(value1))) {
    done6:;
        value0 = U32(value7);
        word0 = load<U32>(6568176u, 0);
        if (load<U32>(word0, 12)) {
            store<U32>(frame, 16, value0);
            sdlerror(392023u, (frame + 16u));
            value0 = load<U32>(6568176u, 0);
            word0 = value0;
            word1 = load<U32>(value0, 12);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            goto done4;
        }
        store<U32>(frame, 0, value0);
        sdlerror(370970u, frame);
        goto done4;
    }
    value0 = load<U32>(value2, 16);
    if (S32(value0) > 0) {
        value1 = 0u;
        do {
            word0 = load<U32>(value2, 20) + (value1 << 2);
            value4 = load<U32>(word0, 0);
            if (value4) {
                word0 = value4;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value0 = load<U32>(value2, 16);
            }
            ++value1;
            word0 = value1;
        } while (S32(word0) < S32(value0));
    }
    value0 = load<U32>(value2, 20);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value0 = load<U32>(value2, 24);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value1 = 0u;
    word0 = value2;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
    value0 = load<U32>(6568132u, 0) - 1u;
    store<U32>(6568132u, 0, value0);
    value2 = load<U32>(6568136u, 0);
    store<U32>((value2 + (value3 << 2)), 0u, (load<U32>((value2 + (value0 << 2)), 0u)));
    value3 = load<U32>(6564608u, 0);
    word0 = value3;
    if (S32(word0) <= 0) goto done17;
    value0 = load<U32>(6564612u, 0);
    do {
        if ((load<U64>((value0 + (value1 * 8232u)), 0u)) == value7) goto done17;
        ++value1;
        word0 = value1;
    } while (word0 != value3);
    goto done4;
done17:;
    if (value1 == value3) goto done4;
    value0 = load<U32>(6564612u, 0);
    value2 = value1 * 8232u;
    value4 = load<U32>((value0 + value2), 8224u);
    if (value4) {
        word0 = value4;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        value3 = load<U32>(6564608u, 0);
        value0 = load<U32>(6564612u, 0);
    }
    value2 = fillmemory((value0 + value2), 0u, 8232u);
    --value3;
    store<U32>(6564608u, 0, value3);
    if (value1 == value3) goto done4;
    word0 = copymemory(value2, (value0 + (value3 * 8232u)), 8232u);
done4:;
    if (!value6) goto done2;
    value0 = load<U32>(6568132u, 0);
    goto repeat3;
done2:;
    value0 = load<U32>(6568136u, 0);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(6568136u, 0, 0u);
    value0 = load<U32>(6564612u, 0);
    if (value0) {
        word0 = value0;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    store<U32>(6564612u, 0, 0u);
    clientmem::popframe(frame, 32);
}

// 原函式 1808
void indirect1808() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0, word1;
    if (load<U32>(6563300u, 0)) {
        indirect632(load<U32>(6563424u, 0));
        indirect632(load<U32>(6563428u, 0));
        indirect632(load<U32>(6563432u, 0));
        indirect632(load<U32>(6563436u, 0));
        indirect632(load<U32>(6563440u, 0));
        indirect632(load<U32>(6563444u, 0));
        indirect632(load<U32>(6563448u, 0));
        indirect632(load<U32>(6563452u, 0));
        indirect632(load<U32>(6563456u, 0));
        indirect632(load<U32>(6563460u, 0));
        indirect632(load<U32>(6563464u, 0));
        indirect632(load<U32>(6563468u, 0));
        indirect632(load<U32>(6563472u, 0));
        indirect632(load<U32>(6563476u, 0));
        indirect632(load<U32>(6563480u, 0));
        indirect632(load<U32>(6563484u, 0));
        value0 = load<U32>(6563404u, 0);
        if (value0) {
            do {
                value3 = load<U32>(value0, 40);
                value1 = load<U32>(value0, 0);
                if (value1) {
                    word0 = value1;
                    word1 = load<U32>(6563356u, 0);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value2 = load<U32>(value0, 4);
                word0 = value2;
                value1 = load<U32>(value0, 8);
                if (word0 == value1) {
                    value1 = value2;
                    goto done6;
                }
                if (!value2) goto done6;
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value1 = load<U32>(value0, 8);
            done6:;
                if (value1) {
                    word0 = value1;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                word0 = value0;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value0 = value3;
            } while (value0);
        }
        store<U32>(6563396u, 0, 0u);
        store<U32>(6563404u, 0, 0u);
        value0 = load<U32>(6563408u, 0);
        if (value0) {
            do {
                value3 = load<U32>(value0, 40);
                value1 = load<U32>(value0, 0);
                if (value1) {
                    word0 = value1;
                    word1 = load<U32>(6563356u, 0);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                value2 = load<U32>(value0, 4);
                word0 = value2;
                value1 = load<U32>(value0, 8);
                if (word0 == value1) {
                    value1 = value2;
                    goto done12;
                }
                if (!value2) goto done12;
                word0 = value2;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value1 = load<U32>(value0, 8);
            done12:;
                if (value1) {
                    word0 = value1;
                    word1 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                word0 = value0;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                value0 = value3;
            } while (value0);
        }
        store<U32>(6563400u, 0, 0u);
        store<U32>(6563408u, 0, 0u);
        word0 = load<U32>(6563360u, 0);
        reinterpret_cast<void(*)()>(word0)();
        value0 = load<U32>(6563384u, 0);
        if (value0) {
            word0 = value0;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = fillmemory(6563300u, 0u, 112u);
        store<U64>(6563480u, 0, 0ull);
        store<U64>(6563472u, 0, 0ull);
        store<U64>(6563464u, 0, 0ull);
        store<U64>(6563456u, 0, 0ull);
        store<U64>(6563448u, 0, 0ull);
        store<U64>(6563440u, 0, 0ull);
        store<U64>(6563432u, 0, 0ull);
        store<U64>(6563424u, 0, 0ull);
    }
}

// 原函式 1811
void indirect1811(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2, word3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value5 = arg1;
                arg1 = value5 - 1u;
                value7 = load<U32>((arg2 + (arg1 << 2)), 0u);
                value6 = arg1;
                value4 = value5 << 1;
                word0 = value4;
                if (word0 > arg3) goto done8;
                do {
                    if (arg3 > value4) {
                        value6 = arg2 + (value4 << 2);
                        word0 = load<U32>((value6 - 4u), 0u);
                        word1 = load<U32>(value6, 0);
                        value4 = reinterpret_cast<U32(*)(U32, U32)>(arg4)(word0, word1) | value4;
                    }
                    value6 = value4 - 1u;
                    value8 = arg2 + (value6 << 2);
                    word1 = load<U32>(value8, 0);
                    if (!reinterpret_cast<U32(*)(U32, U32)>(arg4)(value7, word1)) {
                        value6 = value5 - 1u;
                        goto done8;
                    }
                    store<U32>((((value5 << 2) + arg2) - 4u), 0u, load<U32>(value8, 0));
                    value5 = value4;
                    value4 = value5 << 1;
                    word0 = value4;
                } while (word0 <= arg3);
            done8:;
                store<U32>((arg2 + (value6 << 2)), 0u, value7);
            } while (arg1);
            goto done5;
        }
        value4 = arg2 + (((arg3 << 1) - 2u) & 4294967292u);
        value6 = load<U32>(value4, 0);
        value7 = (arg2 + (arg3 << 2)) - 4u;
        store<U32>(value4, 0, load<U32>(value7, 0));
        store<U32>(value7, 0, value6);
        --arg1;
        value5 = arg2;
        value4 = value5;
        word1 = value4;
        if (value7 <= word1) {
            goto done12;
        }
        do {
            word0 = load<U32>(value4, 0);
            if (!(!reinterpret_cast<U32(*)(U32, U32)>(arg4)(word0, value6))) {
                value8 = load<U32>(value4, 0);
                store<U32>(value4, 0, load<U32>(value5, 0));
                store<U32>(value5, 0, value8);
                value5 = value5 + 4u;
            }
            value4 = value4 + 4u;
            word0 = value4;
        } while (word0 < value7);
        value6 = load<U32>(value7, 0);
    done12:;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, value6);
        store<U32>(value7, 0, value4);
        value4 = S32((value5 - arg2)) >> (2 & 31);
        indirect1811(arg1, arg2, value4, arg4);
        ++value4;
        arg2 = arg2 + (value4 << 2);
        arg3 = arg3 - value4;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    --arg3;
    word0 = arg3;
    if (!word0) goto done2;
repeat16:;
    arg1 = load<U32>(arg2, 0);
    value4 = arg2 + (arg3 << 2);
    store<U32>(arg2, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, arg1);
    if (arg3 == 1u) goto done2;
    value7 = load<U32>(arg2, 0);
    value5 = 2u;
    arg1 = 1u;
    do {
        word0 = ((arg1 << 2) + arg2) - 4u;
        word1 = arg2;
        if (arg3 <= value5) {
            word2 = value5;
            goto done18;
        }
        value4 = arg2 + (value5 << 2);
        word2 = load<U32>((value4 - 4u), 0u);
        word3 = load<U32>(value4, 0);
        word2 = reinterpret_cast<U32(*)(U32, U32)>(arg4)(word2, word3) | value5;
    done18:;
        value4 = word2;
        value6 = word2 - 1u;
        store<U32>(word0, 0, (load<U32>((word1 + (value6 << 2)), 0u)));
        arg1 = value4;
        value5 = value4 << 1;
        word0 = value5;
    } while (word0 <= arg3);
    if (value4 < 2u) goto done19;
    do {
        arg1 = value4 >> 1;
        value6 = arg1 - 1u;
        value5 = arg2 + (value6 << 2);
        word0 = load<U32>(value5, 0);
        if (!reinterpret_cast<U32(*)(U32, U32)>(arg4)(word0, value7)) {
            value6 = value4 - 1u;
            goto done19;
        }
        store<U32>((((value4 << 2) + arg2) - 4u), 0u, load<U32>(value5, 0));
        value5 = U32(value4 > 3u);
        value4 = arg1;
    } while (value5);
done19:;
    store<U32>((arg2 + (value6 << 2)), 0u, value7);
    --arg3;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value6 = ((arg3 << 2) + arg2) - 4u;
    value5 = arg2 + 4u;
    value4 = arg2;
    do {
        word0 = load<U32>(value4, 4);
        word1 = load<U32>(value4, 0);
        if (!(!reinterpret_cast<U32(*)(U32, U32)>(arg4)(word0, word1))) {
            arg3 = load<U32>(value4, 4);
            value4 = value5;
            do {
                arg1 = value4 - 4u;
                store<U32>(value4, 0, load<U32>(arg1, 0));
                if (arg1 <= arg2) goto done25;
                value7 = value4 - 8u;
                value4 = arg1;
                word1 = load<U32>(value7, 0);
            } while (reinterpret_cast<U32(*)(U32, U32)>(arg4)(arg3, word1));
        done25:;
            store<U32>(arg1, 0, arg3);
        }
        value4 = value5;
        value5 = value4 + 4u;
        word0 = value5;
    } while (word0 <= value6);
done2:;
}

// 原函式 1814
U32 indirect1814(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3, word4, word5;
    F64 decimal1, decimal2, decimal0, decimal3;
    value5 = load<U32>(arg1, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, 0u);
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, 0u);
    word0 = 0u;
    decimal1 = load<F64>(value3, 0);
    if (decimal1 != load<F64>(value4, 0)) goto done2;
    word0 = 0u;
    decimal1 = load<F64>(value3, 8);
    if (decimal1 != load<F64>(value4, 8)) goto done2;
    value5 = load<U32>(arg1, 0);
    word5 = load<U32>(value5, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value5, 0u);
    word0 = recordwriters433(arg3, 0.0, 0.0, word3);
    word0 = 5u;
done2:;
    value5 = word0;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    decimal0 = load<F64>(value4, 0);
    if (decimal0 != load<F64>(value3, 0)) goto done3;
    decimal0 = load<F64>(value4, 8);
    if (decimal0 != load<F64>(value3, 8)) goto done3;
    value3 = load<U32>(arg1, 0);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value3, 0u);
    word0 = recordwriters433(arg3, 0.0, 1.0, word3);
    value5 = value5 | 9u;
done3:;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    value4 = load<U32>(arg2, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, 0u);
    decimal0 = load<F64>(value3, 0);
    if (decimal0 != load<F64>(value4, 0)) goto done4;
    decimal0 = load<F64>(value3, 8);
    if (decimal0 != load<F64>(value4, 8)) goto done4;
    value3 = load<U32>(arg1, 0);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value3);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value3, word4);
    word0 = recordwriters433(arg3, 1.0, 0.0, word3);
    value5 = value5 | 6u;
done4:;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    decimal0 = load<F64>(value4, 0);
    if (decimal0 != load<F64>(value3, 0)) goto done5;
    decimal0 = load<F64>(value4, 8);
    if (decimal0 != load<F64>(value3, 8)) goto done5;
    value3 = load<U32>(arg1, 0);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 72);
    word4 = reinterpret_cast<U32(*)(U32)>(word5)(value3);
    word5 = load<U32>(value3, 0);
    word5 = load<U32>(word5, 8);
    word3 = reinterpret_cast<U32(*)(U32, U32)>(word5)(value3, word4);
    word0 = recordwriters433(arg3, 1.0, 1.0, word3);
    value5 = value5 | 10u;
done5:;
    if ((value5 & 5u)) goto done6;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value4 = load<U32>(arg2, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, 0u);
    decimal0 = load<F64>(value3, 0);
    decimal1 = load<F64>(value3, 8);
    decimal2 = load<F64>(value4, 0);
    decimal3 = load<F64>(value4, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done6;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    store<U8>(arg3, 452, 1u);
    word0 = recordwriters433(arg3, 0.0, 0.0, value4);
    store<U64>(arg3, 216, load<U64>(value3, 8));
    store<U64>(arg3, 208, load<U64>(value3, 0));
    value5 = value5 | 5u;
done6:;
    if ((value5 & 9u)) goto done7;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    decimal0 = load<F64>(value4, 0);
    decimal1 = load<F64>(value4, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done7;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    store<U8>(arg3, 452, 1u);
    word0 = recordwriters433(arg3, 0.0, 1.0, value4);
    store<U64>(arg3, 216, load<U64>(value3, 8));
    store<U64>(arg3, 208, load<U64>(value3, 0));
    value5 = value5 | 9u;
done7:;
    if ((value5 & 6u)) goto done8;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    value4 = load<U32>(arg2, 0);
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, 0u);
    decimal0 = load<F64>(value3, 0);
    decimal1 = load<F64>(value3, 8);
    decimal2 = load<F64>(value4, 0);
    decimal3 = load<F64>(value4, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done8;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, 0u);
    store<U8>(arg3, 453, 1u);
    word0 = recordwriters433(arg3, 1.0, 0.0, value4);
    store<U64>(arg3, 232, load<U64>(value3, 8));
    store<U64>(arg3, 224, load<U64>(value3, 0));
    value5 = value5 | 6u;
done8:;
    if ((value5 & 10u)) goto done9;
    value3 = load<U32>(arg1, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    value3 = load<U32>(arg2, 0);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value3);
    word2 = load<U32>(value3, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value3, word1);
    decimal0 = load<F64>(value4, 0);
    decimal1 = load<F64>(value4, 8);
    decimal2 = load<F64>(value3, 0);
    decimal3 = load<F64>(value3, 8);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done9;
    arg1 = load<U32>(arg1, 0);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    value3 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, word1);
    arg1 = load<U32>(arg2, 0);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg1);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 8);
    arg1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, word1);
    store<U8>(arg3, 453, 1u);
    word0 = recordwriters433(arg3, 1.0, 1.0, value3);
    store<U64>(arg3, 232, load<U64>(arg1, 8));
    store<U64>(arg3, 224, load<U64>(arg1, 0));
    value5 = value5 | 10u;
done9:;
    return value5;
}

// 原函式 1816
U32 indirect1816(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word3;
    F64 value8 = 0, value9 = 0, decimal1, decimal2, decimal0;
    frame = clientmem::pushframe(496);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 52);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(arg2))) {
        value8 = load<F64>(arg1, 16);
        value9 = load<F64>(arg1, 24);
        store<F64>(frame, 464, (value8 + (value9 - load<F64>(arg1, 8))));
        store<F64>(frame, 472, (value9 + (load<F64>(arg1, 0) - value8)));
        store<U64>(frame, 488, load<U64>(arg1, 24));
        store<U64>(frame, 480, load<U64>(arg1, 16));
        store<U16>(frame, 452, 0u);
        store<U8>(frame, 457, 0u);
        value2 = fillmemory(frame, 0u, 448u);
        store<U8>(value2, 454, 0u);
        store<U16>(value2, 455, 256u);
        store<U32>(value2, 448, 0u);
        word3 = load<U32>(arg2, 0);
        word3 = load<U32>(word3, 48);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg2, value2, (value2 + 464u));
        value6 = load<U8>(value2, 454);
        if (value6) {
            value8 = load<F64>(frame, 488);
            value9 = load<F64>(value2, 480);
            do {
                value7 = value2 + (value5 << 4);
                decimal0 = load<F64>(value7, 0);
                decimal1 = load<F64>(value7, 8);
                value4 = values529(decimal0, decimal1, value9, value8) + value4;
                ++value5;
                word0 = value5;
            } while (word0 != value6);
        }
        value8 = load<F64>(arg1, 0);
        decimal2 = load<F64>(arg1, 24);
        value9 = load<F64>(arg1, 8);
        store<F64>(value2, 480, (value8 + (decimal2 - value9)));
        store<F64>(frame, 488, (value9 + (value8 - load<F64>(arg1, 16))));
        store<U64>(value2, 472, load<U64>(arg1, 8));
        store<U64>(value2, 464, load<U64>(arg1, 0));
        word3 = load<U32>(arg2, 0);
        word3 = load<U32>(word3, 48);
        word0 = reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(arg2, value2, (value2 + 464u));
        arg1 = load<U8>(value2, 454);
        if (arg1) {
            value5 = 0u;
            value8 = load<F64>(value2, 472);
            value9 = load<F64>(value2, 464);
            do {
                arg2 = value2 + (value5 << 4);
                decimal0 = load<F64>(arg2, 0);
                decimal1 = load<F64>(arg2, 8);
                value4 = values529(decimal0, decimal1, value9, value8) + value4;
                ++value5;
                word0 = value5;
            } while (word0 != arg1);
        }
        value4 = U32(value4 > 1u);
    }
    clientmem::popframe(frame, 496);
    return value4;
}

// 原函式 1817
U32 indirect1817(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 value17 = 0, value18 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6;
    F64 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F64 value25 = 0, value26 = 0, value27 = 0, decimal0, decimal1, decimal2;
    F64 rootvalue;
    F64 rootvalue2;
    F64 rootvalue3;
    F64 rootvalue4;
    F64 magnitude3;
    F64 magnitude4;
    F64 decimal3, decimal4;
    F32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 magnitude;
    F32 magnitude2;
    F32 real1;
    frame = clientmem::pushframe(1584);
    decimal0 = load<F64>(arg4, 88);
    if (!U32(decimal0 <= load<F64>(arg2, 104))) goto done4;
    decimal0 = load<F64>(arg2, 88);
    if (!U32(decimal0 <= load<F64>(arg4, 104))) goto done4;
    decimal0 = load<F64>(arg4, 96);
    if (!U32(decimal0 <= load<F64>(arg2, 112))) goto done4;
    decimal0 = load<F64>(arg2, 96);
    if (!U32(decimal0 <= load<F64>(arg4, 112))) goto done4;
    if (!load<U8>(arg2, 146)) {
        if ((indirect1820(arg2, arg4, (frame + 479u), (frame + 478u), (frame + 1120u)))) goto done5;
        value5 = load<U32>(arg2, 0);
        word0 = value5;
        word1 = load<U32>(arg4, 0);
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 44);
        if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, (frame + 656u))) {
            if (load<U8>(frame, 656)) goto done8;
            value5 = 1u;
            goto done6;
        }
        value5 = (U32(load<U8>(frame, 1120)) << 1) & 254u;
        goto done6;
    done8:;
        value5 = 1u;
        store<U8>(arg2, 146, 1u);
        value9 = load<U32>(arg2, 0);
        word2 = load<U32>(value9, 0);
        word2 = load<U32>(word2, 20);
        store<U8>(arg2, 147, reinterpret_cast<U32(*)(U32)>(word2)(value9));
        if (load<U8>(frame, 1120)) goto done6;
    }
    if (load<U8>(arg4, 146)) goto done3;
    if ((indirect1820(arg4, arg2, (frame + 478u), (frame + 479u), (frame + 1120u)))) goto done5;
    value5 = load<U32>(arg4, 0);
    word0 = value5;
    word1 = load<U32>(arg2, 0);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 44);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(word0, word1, (frame + 656u))) {
        if (load<U8>(frame, 656)) goto done10;
        value5 = 1u;
        goto done6;
    }
    value5 = (U32(load<U8>(frame, 1120)) << 1) & 254u;
    goto done6;
done10:;
    value5 = 1u;
    store<U8>(arg4, 146, 1u);
    value9 = load<U32>(arg4, 0);
    word2 = load<U32>(value9, 0);
    word2 = load<U32>(word2, 20);
    store<U8>(arg4, 147, reinterpret_cast<U32(*)(U32)>(word2)(value9));
    if (!load<U8>(frame, 1120)) goto done3;
done6:;
    if (value5 != 2u) goto done4;
done5:;
    arg1 = load<U32>(arg2, 72);
    if (arg1) {
        word0 = 1u;
        if (load<U32>(arg1, 4)) goto done12;
    }
    if (load<U8>(frame, 479)) {
        store<F64>(arg2, 128, load<F64>(arg2, 120));
        goto done14;
    }
    store<F64>(arg2, 120, load<F64>(arg2, 128));
done14:;
    word0 = 2u;
done12:;
    value9 = word0;
    arg1 = load<U32>(arg4, 72);
    if (arg1) {
        if (load<U32>(arg1, 4)) goto done16;
        value5 = 0u;
        if (load<U32>(arg1, 0) != arg2) goto done2;
    }
    if (load<U8>(frame, 478)) {
        store<F64>(arg4, 128, load<F64>(arg4, 120));
        goto done18;
    }
    store<F64>(arg4, 120, load<F64>(arg4, 128));
done18:;
    store<U32>(arg5, 0, 2u);
    value5 = value9;
    goto done2;
done16:;
    store<U32>(arg5, 0, 1u);
    value5 = value9;
    goto done2;
done4:;
    store<U32>(arg5, 0, 1u);
    goto done2;
done3:;
    word0 = arg5;
    if (!load<U8>(arg2, 147)) goto done28;
    if (!load<U8>(arg4, 147)) goto done28;
    store<U16>(frame, 460, 0u);
    store<U8>(frame, 465, 0u);
    word1 = fillmemory((frame + 8u), 0u, 448u);
    store<U8>(frame, 462, 0u);
    store<U16>(frame, 463, 256u);
    store<U32>(frame, 456, 0u);
    store<U16>(frame, 1572, 0u);
    store<U8>(frame, 1577, 0u);
    arg5 = frame + 1120u;
    word1 = fillmemory(arg5, 0u, 448u);
    store<U8>(frame, 1574, 0u);
    store<U16>(frame, 1575, 256u);
    store<U32>(frame, 1568, 0u);
    store<U16>(frame, 1108, 0u);
    store<U8>(frame, 1113, 0u);
    word1 = fillmemory((frame + 656u), 0u, 448u);
    store<U8>(frame, 1110, 0u);
    store<U16>(frame, 1111, 256u);
    store<U32>(frame, 1104, 0u);
    value5 = load<U32>(arg2, 0);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value5, 0u);
    store<U64>(frame, 632, load<U64>(value5, 8));
    store<U64>(frame, 624, load<U64>(value5, 0));
    value5 = load<U32>(arg2, 0);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 72);
    word3 = reinterpret_cast<U32(*)(U32)>(word4)(value5);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value5, word3);
    store<U64>(frame, 648, load<U64>(value5, 8));
    store<U64>(frame, 640, load<U64>(value5, 0));
    value5 = load<U32>(arg4, 0);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value5, 0u);
    store<U64>(frame, 600, load<U64>(value5, 8));
    store<U64>(frame, 592, load<U64>(value5, 0));
    value5 = load<U32>(arg4, 0);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 72);
    word3 = reinterpret_cast<U32(*)(U32)>(word4)(value5);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word4)(value5, word3);
    store<U64>(frame, 616, load<U64>(value5, 8));
    store<U64>(frame, 608, load<U64>(value5, 0));
    value5 = load<U32>(arg3, 0);
    word1 = value5;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 48);
    if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(word4)(word1, arg5, (frame + 624u)))) goto done23;
    value5 = load<U32>(arg1, 0);
    word1 = value5;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 48);
    if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(word4)(word1, (frame + 656u), (frame + 592u)))) goto done23;
    value13 = load<U8>(frame, 1574);
    word1 = value13;
    if (word1 >= 2u) {
        value25 = load<F64>(frame, 640);
        value28 = F32(value25);
        value5 = __builtin_bit_cast(U32, value28);
        value14 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value15 = value14 + 256u;
        value21 = load<F64>(frame, 632);
        value29 = F32(value21);
        value5 = __builtin_bit_cast(U32, value29);
        value12 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value11 = value12 + 256u;
        value23 = load<F64>(frame, 624);
        value30 = F32(value23);
        value5 = __builtin_bit_cast(U32, value30);
        value16 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value17 = value16 + 256u;
        value24 = load<F64>(frame, 648);
        value31 = F32(value24);
        value5 = __builtin_bit_cast(U32, value31);
        value18 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        arg5 = value18 + 256u;
        magnitude = __builtin_fabsf(value28);
        value29 = __builtin_fabsf(value29);
        value30 = __builtin_fabsf(value30);
        value31 = __builtin_fabsf(value31);
        value5 = 0u;
        value9 = 0u;
        do {
            value7 = (frame + 1120u) + (value9 << 4);
            value10 = value7;
            word1 = value10;
            value19 = load<F64>(value7, 0);
            value20 = value19 - value23;
            decimal1 = value20;
            if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) {
                value7 = 1u;
                decimal1 = load<F64>(value10, 8) - value21;
                if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) goto done31;
            }
            value28 = F32(value19);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value30 <= 6.103515625e-05f))) {
                value7 = 0u;
                value8 = __builtin_bit_cast(U32, value28);
                value8 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
                if (S32(value8) >= S32(value17)) goto done31;
                if (S32(value16) >= S32((value8 + 256u))) goto done31;
            }
            value22 = load<F64>(value10, 8);
            value28 = F32(value22);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value29 <= 6.103515625e-05f))) {
                value7 = 0u;
                value8 = __builtin_bit_cast(U32, value28);
                value8 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
                if (S32(value8) >= S32(value11)) goto done31;
                if (S32(value12) >= S32((value8 + 256u))) goto done31;
            }
            decimal1 = value20 * value20;
            value20 = value22 - value21;
            rootvalue = __builtin_sqrt((decimal1 + (value20 * value20)));
            value20 = U32(value19 > value23) ? value23 : value19;
            value20 = U32(value20 > value22) ? value22 : value20;
            value20 = -(U32(value20 > value21) ? value21 : value20);
            value26 = U32(value19 < value23) ? value23 : value19;
            value22 = U32(value22 > value26) ? value22 : value26;
            value22 = U32(value21 > value22) ? value21 : value22;
            value22 = U32(value20 > value22) ? value20 : value22;
            value28 = F32((rootvalue + value22));
            value32 = F32(value22);
            real1 = value32;
            if (__builtin_fabsf(real1) <= 4.76837158203125e-07f) {
                value7 = 1u;
                if (__builtin_fabsf(value28) <= 4.76837158203125e-07f) goto done31;
            }
            value7 = __builtin_bit_cast(U32, value32);
            value8 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
            value7 = __builtin_bit_cast(U32, value28);
            value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
            value7 = U32(U32(S32(value8) < S32((value7 + 8u))) & U32(S32(value7) < S32((value8 + 8u))));
        done31:;
            value8 = value5 + value7;
            value20 = value19 - value25;
            decimal1 = value20;
            if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) {
                value7 = 1u;
                decimal1 = load<F64>(value10, 8) - value24;
                if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) goto done36;
            }
            value28 = F32(value19);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(magnitude <= 6.103515625e-05f))) {
                value7 = 0u;
                value5 = __builtin_bit_cast(U32, value28);
                value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
                word1 = value5;
                if (S32(word1) >= S32(value15)) goto done36;
                if (S32(value14) >= S32((value5 + 256u))) goto done36;
            }
            value22 = load<F64>(value10, 8);
            value28 = F32(value22);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value31 <= 6.103515625e-05f))) {
                value7 = 0u;
                value5 = __builtin_bit_cast(U32, value28);
                value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
                word1 = value5;
                if (S32(word1) >= S32(arg5)) goto done36;
                if (S32(value18) >= S32((value5 + 256u))) goto done36;
            }
            decimal1 = value20 * value20;
            value20 = value22 - value24;
            rootvalue2 = __builtin_sqrt((decimal1 + (value20 * value20)));
            value20 = U32(value19 > value25) ? value25 : value19;
            value20 = U32(value20 > value22) ? value22 : value20;
            value20 = -(U32(value20 > value24) ? value24 : value20);
            value19 = U32(value19 < value25) ? value25 : value19;
            value19 = U32(value19 < value22) ? value22 : value19;
            value19 = U32(value19 < value24) ? value24 : value19;
            value19 = U32(value19 < value20) ? value20 : value19;
            value28 = F32((rootvalue2 + value19));
            value32 = F32(value19);
            real1 = value32;
            if (__builtin_fabsf(real1) <= 4.76837158203125e-07f) {
                value7 = 1u;
                if (__builtin_fabsf(value28) <= 4.76837158203125e-07f) goto done36;
            }
            value5 = __builtin_bit_cast(U32, value32);
            value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
            value5 = __builtin_bit_cast(U32, value28);
            value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
            value7 = U32(U32(S32(value7) < S32((value5 + 8u))) & U32(S32(value5) < S32((value7 + 8u))));
        done36:;
            value5 = value7 + value8;
            ++value9;
            word1 = value9;
        } while (word1 != value13);
        if (value5 == 2u) goto done27;
        word2 = load<U32>(arg3, 0);
        if ((indirect1816((frame + 624u), word2))) goto done27;
    }
    value13 = load<U8>(frame, 1110);
    word1 = value13;
    if (word1 >= 2u) {
        value25 = load<F64>(frame, 608);
        value28 = F32(value25);
        value5 = __builtin_bit_cast(U32, value28);
        value14 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value15 = value14 + 256u;
        value21 = load<F64>(frame, 600);
        value29 = F32(value21);
        value5 = __builtin_bit_cast(U32, value29);
        value12 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value11 = value12 + 256u;
        value23 = load<F64>(frame, 592);
        value30 = F32(value23);
        value5 = __builtin_bit_cast(U32, value30);
        value16 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        value17 = value16 + 256u;
        value24 = load<F64>(frame, 616);
        value31 = F32(value24);
        value5 = __builtin_bit_cast(U32, value31);
        value18 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        arg5 = value18 + 256u;
        magnitude2 = __builtin_fabsf(value28);
        value29 = __builtin_fabsf(value29);
        value30 = __builtin_fabsf(value30);
        value31 = __builtin_fabsf(value31);
        value5 = 0u;
        value9 = 0u;
        do {
            value7 = (frame + 656u) + (value9 << 4);
            value10 = value7;
            word1 = value10;
            value19 = load<F64>(value7, 0);
            value20 = value19 - value23;
            decimal1 = value20;
            if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) {
                value7 = 1u;
                decimal1 = load<F64>(value10, 8) - value21;
                if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) goto done43;
            }
            value28 = F32(value19);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value30 <= 6.103515625e-05f))) {
                value7 = 0u;
                value8 = __builtin_bit_cast(U32, value28);
                value8 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
                if (S32(value8) >= S32(value17)) goto done43;
                if (S32(value16) >= S32((value8 + 256u))) goto done43;
            }
            value22 = load<F64>(value10, 8);
            value28 = F32(value22);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value29 <= 6.103515625e-05f))) {
                value7 = 0u;
                value8 = __builtin_bit_cast(U32, value28);
                value8 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
                if (S32(value8) >= S32(value11)) goto done43;
                if (S32(value12) >= S32((value8 + 256u))) goto done43;
            }
            decimal1 = value20 * value20;
            value20 = value22 - value21;
            rootvalue3 = __builtin_sqrt((decimal1 + (value20 * value20)));
            value20 = U32(value19 > value23) ? value23 : value19;
            value20 = U32(value20 > value22) ? value22 : value20;
            value20 = -(U32(value20 > value21) ? value21 : value20);
            value26 = U32(value19 < value23) ? value23 : value19;
            value22 = U32(value22 > value26) ? value22 : value26;
            value22 = U32(value21 > value22) ? value21 : value22;
            value22 = U32(value20 > value22) ? value20 : value22;
            value28 = F32((rootvalue3 + value22));
            value32 = F32(value22);
            real1 = value32;
            if (__builtin_fabsf(real1) <= 4.76837158203125e-07f) {
                value7 = 1u;
                if (__builtin_fabsf(value28) <= 4.76837158203125e-07f) goto done43;
            }
            value7 = __builtin_bit_cast(U32, value32);
            value8 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
            value7 = __builtin_bit_cast(U32, value28);
            value7 = U32(S32(value7) < 0) ? (0u - (value7 & 2147483647u)) : value7;
            value7 = U32(U32(S32(value8) < S32((value7 + 8u))) & U32(S32(value7) < S32((value8 + 8u))));
        done43:;
            value8 = value5 + value7;
            value20 = value19 - value25;
            decimal1 = value20;
            if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) {
                value7 = 1u;
                decimal1 = load<F64>(value10, 8) - value24;
                if (__builtin_fabs(decimal1) < 1.1920928955078125e-07) goto done48;
            }
            value28 = F32(value19);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(magnitude2 <= 6.103515625e-05f))) {
                value7 = 0u;
                value5 = __builtin_bit_cast(U32, value28);
                value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
                word1 = value5;
                if (S32(word1) >= S32(value15)) goto done48;
                if (S32(value14) >= S32((value5 + 256u))) goto done48;
            }
            value22 = load<F64>(value10, 8);
            value28 = F32(value22);
            real1 = value28;
            if (!U32(U32(__builtin_fabsf(real1) <= 6.103515625e-05f) & U32(value31 <= 6.103515625e-05f))) {
                value7 = 0u;
                value5 = __builtin_bit_cast(U32, value28);
                value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
                word1 = value5;
                if (S32(word1) >= S32(arg5)) goto done48;
                if (S32(value18) >= S32((value5 + 256u))) goto done48;
            }
            decimal1 = value20 * value20;
            value20 = value22 - value24;
            rootvalue4 = __builtin_sqrt((decimal1 + (value20 * value20)));
            value20 = U32(value19 > value25) ? value25 : value19;
            value20 = U32(value20 > value22) ? value22 : value20;
            value20 = -(U32(value20 > value24) ? value24 : value20);
            value19 = U32(value19 < value25) ? value25 : value19;
            value19 = U32(value19 < value22) ? value22 : value19;
            value19 = U32(value19 < value24) ? value24 : value19;
            value19 = U32(value19 < value20) ? value20 : value19;
            value28 = F32((rootvalue4 + value19));
            value32 = F32(value19);
            real1 = value32;
            if (__builtin_fabsf(real1) <= 4.76837158203125e-07f) {
                value7 = 1u;
                if (__builtin_fabsf(value28) <= 4.76837158203125e-07f) goto done48;
            }
            value5 = __builtin_bit_cast(U32, value32);
            value7 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
            value5 = __builtin_bit_cast(U32, value28);
            value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
            value7 = U32(U32(S32(value7) < S32((value5 + 8u))) & U32(S32(value5) < S32((value7 + 8u))));
        done48:;
            value5 = value7 + value8;
            ++value9;
            word1 = value9;
        } while (word1 != value13);
        if (value5 == 2u) goto done27;
        word2 = load<U32>(arg1, 0);
        if ((indirect1816((frame + 592u), word2))) goto done27;
    }
    value8 = frame + 1360u;
    value14 = frame + 896u;
    value13 = 0u;
    value19 = 1.7976931348623157e+308;
repeat53:;
    value16 = load<U8>(frame, 1110);
    if (!value16) goto done54;
    value15 = load<U8>(frame, 1574);
    if (!value15) goto done54;
    value25 = load<F64>(arg2, 128);
    value24 = load<F64>(arg2, 120);
    value21 = 1.7976931348623157e+308;
    value10 = 0u;
    value9 = 0u;
    value7 = 0u;
    do {
        value23 = load<F64>((value14 + (value10 << 3)), 0u);
        if (value24 <= value25) {
            if (!U32((value24 - value23) < 7.62939453125e-06)) goto done56;
            if (!U32((value23 - value25) < 7.62939453125e-06)) goto done56;
            goto done57;
        }
        if (!U32((value23 - value24) < 7.62939453125e-06)) goto done56;
        if (!U32((value25 - value23) < 7.62939453125e-06)) goto done56;
    done57:;
        value12 = (frame + 1120u) + (value10 << 4);
        value5 = 0u;
        value23 = load<F64>(arg4, 120);
        decimal1 = value23;
        value22 = load<F64>(arg4, 128);
        decimal2 = value22;
        if (!U32(decimal1 <= decimal2)) {
            do {
                value20 = load<F64>((value8 + (value5 << 3)), 0u);
                decimal1 = value20;
                if (!U32((decimal1 - value23) < 7.62939453125e-06)) goto done61;
                if (!U32((value22 - value20) < 7.62939453125e-06)) goto done61;
                decimal1 = load<F64>(value12, 0);
                value11 = (frame + 656u) + (value5 << 4);
                value20 = decimal1 - load<F64>(value11, 0);
                decimal1 = value20 * value20;
                decimal2 = load<F64>(value12, 8);
                value20 = decimal2 - load<F64>(value11, 8);
                value20 = decimal1 + (value20 * value20);
                value11 = value20 < value21;
                value21 = value11 ? value20 : value21;
                value9 = value11 ? value5 : value9;
                value7 = value11 ? value10 : value7;
            done61:;
                ++value5;
                word1 = value5;
            } while (word1 != value15);
            goto done56;
        }
        do {
            value20 = load<F64>((value8 + (value5 << 3)), 0u);
            decimal2 = value20;
            if (!U32((value23 - decimal2) < 7.62939453125e-06)) goto done63;
            if (!U32((value20 - value22) < 7.62939453125e-06)) goto done63;
            decimal1 = load<F64>(value12, 0);
            value11 = (frame + 656u) + (value5 << 4);
            value20 = decimal1 - load<F64>(value11, 0);
            decimal1 = value20 * value20;
            decimal2 = load<F64>(value12, 8);
            value20 = decimal2 - load<F64>(value11, 8);
            value20 = decimal1 + (value20 * value20);
            value11 = value20 < value21;
            value21 = value11 ? value20 : value21;
            value9 = value11 ? value5 : value9;
            value7 = value11 ? value10 : value7;
        done63:;
            ++value5;
            word1 = value5;
        } while (word1 != value15);
    done56:;
        ++value10;
        word1 = value10;
    } while (word1 != value16);
    if (value21 == 1.7976931348623157e+308) goto done54;
    value5 = (frame + 656u) + (value7 << 4);
    value10 = (frame + 1120u) + (value9 << 4);
    value23 = load<F64>((value14 + (value7 << 3)), 0u);
    decimal2 = value23;
    if (!U32(((value24 - decimal2) * (value25 - value23)) <= 0.0)) goto done64;
    decimal1 = load<F64>(arg4, 120);
    value21 = load<F64>((value8 + (value9 << 3)), 0u);
    decimal2 = value21;
    if (!U32(((decimal1 - decimal2) * (load<F64>(arg4, 128) - value21)) <= 0.0)) goto done64;
    decimal1 = load<F64>(value10, 0);
    decimal2 = load<F64>(value10, 8);
    decimal3 = load<F64>(value5, 0);
    decimal4 = load<F64>(value5, 8);
    if (!values529(decimal1, decimal2, decimal3, decimal4)) goto done64;
    store<F64>(frame, 352, value21);
    store<U32>(frame, 456, 0u);
    store<U8>(frame, 464, 1u);
    store<F64>(frame, 248, value23);
    store<U64>(frame, 16, load<U64>(value5, 8));
    store<U64>(frame, 8, load<U64>(value5, 0));
    store<U64>(frame, 224, load<U64>(value10, 8));
    store<U64>(frame, 216, load<U64>(value10, 0));
    store<U8>(frame, 462, 1u);
    goto done21;
done64:;
    decimal2 = load<F64>(value10, 0);
    value21 = decimal2 - load<F64>(value5, 0);
    decimal2 = value21 * value21;
    decimal3 = load<F64>(value10, 8);
    value21 = decimal3 - load<F64>(value5, 8);
    value21 = decimal2 + (value21 * value21);
    decimal2 = value21;
    if (value19 < decimal2) goto done23;
    if (value13 == 5u) goto done23;
    arg5 = frame + 560u;
    word1 = arg5;
    value5 = load<U32>(arg1, 0);
    word2 = value5;
    decimal3 = value23;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word4)(word1, word2, decimal3);
    store<U64>(frame, 632, load<U64>(frame, 568));
    store<U64>(frame, 624, load<U64>(frame, 560));
    word1 = arg5;
    value5 = load<U32>(arg1, 0);
    word2 = value5;
    decimal3 = value23;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 28);
    reinterpret_cast<void(*)(U32, U32, F64)>(word4)(word1, word2, decimal3);
    decimal2 = load<F64>(frame, 632);
    store<F64>(frame, 648, (decimal2 + load<F64>(frame, 568)));
    decimal2 = load<F64>(frame, 624);
    store<F64>(frame, 640, (decimal2 + load<F64>(frame, 560)));
    value5 = load<U32>(arg3, 0);
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 48);
    if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(word4)(value5, (frame + 1120u), (frame + 624u)))) goto done54;
    ++value13;
    arg5 = frame + 560u;
    word1 = arg5;
    value5 = load<U32>(arg3, 0);
    word2 = value5;
    value19 = load<F64>((value8 + (value9 << 3)), 0u);
    decimal3 = value19;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 76);
    reinterpret_cast<void(*)(U32, U32, F64)>(word4)(word1, word2, decimal3);
    store<U64>(frame, 600, load<U64>(frame, 568));
    store<U64>(frame, 592, load<U64>(frame, 560));
    word1 = arg5;
    value5 = load<U32>(arg3, 0);
    word2 = value5;
    decimal3 = value19;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 28);
    reinterpret_cast<void(*)(U32, U32, F64)>(word4)(word1, word2, decimal3);
    decimal2 = load<F64>(frame, 600);
    store<F64>(frame, 616, (decimal2 + load<F64>(frame, 568)));
    decimal2 = load<F64>(frame, 592);
    store<F64>(frame, 608, (decimal2 + load<F64>(frame, 560)));
    value19 = value21;
    value5 = load<U32>(arg1, 0);
    word1 = value5;
    word4 = load<U32>(value5, 0);
    word4 = load<U32>(word4, 48);
    if ((reinterpret_cast<U32(*)(U32, U32, U32)>(word4)(word1, (frame + 656u), (frame + 592u)))) goto repeat53;
done54:;
    store<U8>(frame, 584, 0u);
    store<U64>(frame, 576, 13830554455654793216ull);
    store<U64>(frame, 568, 9221120237041090560ull);
    store<U64>(frame, 560, 9221120237041090560ull);
    store<U8>(frame, 552, 0u);
    store<U64>(frame, 544, 13830554455654793216ull);
    store<U64>(frame, 536, 9221120237041090560ull);
    store<U64>(frame, 528, 9221120237041090560ull);
    word2 = load<U32>(arg3, 0);
    decimal3 = load<F64>(arg4, 120);
    value5 = load<U32>(arg4, 0);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 12);
    word4 = reinterpret_cast<U32(*)(U32, U32)>(word6)(value5, 0u);
    indirect604((frame + 560u), word2, decimal3, word4, load<U32>(arg1, 0));
    word2 = load<U32>(arg3, 0);
    decimal3 = load<F64>(arg4, 128);
    value5 = load<U32>(arg4, 0);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 72);
    word5 = reinterpret_cast<U32(*)(U32)>(word6)(value5);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 12);
    word4 = reinterpret_cast<U32(*)(U32, U32)>(word6)(value5, word5);
    indirect604((frame + 528u), word2, decimal3, word4, load<U32>(arg1, 0));
    value19 = load<F64>(arg2, 120);
    value21 = load<F64>(frame, 544);
    value25 = load<F64>(frame, 576);
    value9 = value21 < value25;
    value24 = value9 ? value21 : value25;
    value24 = U32(value19 > value24) ? value19 : value24;
    decimal1 = value24;
    value23 = load<F64>(arg2, 128);
    value21 = value9 ? value25 : value21;
    value21 = U32(value21 > value23) ? value23 : value21;
    decimal2 = value21;
    if (decimal1 > decimal2) goto done23;
    if (value19 != value24) {
        value5 = load<U32>(arg4, 0);
        value7 = load<U32>(value5, 0);
        if (!value9) goto done66;
        word3 = load<U32>(value7, 72);
        word2 = reinterpret_cast<U32(*)(U32)>(word3)(value5);
        word3 = load<U32>(value5, 0);
        word3 = load<U32>(word3, 12);
        value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, word2);
        decimal1 = load<F64>(frame, 536);
        value25 = decimal1 - load<F64>(value5, 8);
        decimal1 = load<F64>(frame, 528);
        value23 = decimal1 - load<F64>(value5, 0);
        value19 = load<F64>(arg2, 128);
        decimal2 = value19;
        if (value21 == decimal2) goto done65;
        goto done25;
    }
    store<U8>(frame, 520, 0u);
    store<U64>(frame, 512, 13830554455654793216ull);
    store<U64>(frame, 504, 9221120237041090560ull);
    store<U64>(frame, 496, 9221120237041090560ull);
    word2 = load<U32>(arg1, 0);
    value5 = load<U32>(arg2, 0);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 12);
    word4 = reinterpret_cast<U32(*)(U32, U32)>(word6)(value5, 0u);
    indirect604((frame + 496u), word2, value19, word4, load<U32>(arg3, 0));
    value5 = load<U32>(arg2, 0);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, 0u);
    decimal1 = load<F64>(value5, 8);
    value25 = decimal1 - load<F64>(frame, 504);
    decimal1 = load<F64>(value5, 0);
    value23 = decimal1 - load<F64>(frame, 496);
    value19 = load<F64>(arg2, 128);
    decimal2 = value19;
    if (value21 == decimal2) goto done65;
    if (value9) goto done25;
    goto done26;
done66:;
    word3 = load<U32>(value7, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, 0u);
    decimal1 = load<F64>(frame, 568);
    value25 = decimal1 - load<F64>(value5, 8);
    decimal1 = load<F64>(frame, 560);
    value23 = decimal1 - load<F64>(value5, 0);
    value19 = load<F64>(arg2, 128);
    decimal2 = value19;
    if (value21 != decimal2) goto done26;
done65:;
    store<U8>(frame, 520, 0u);
    store<U64>(frame, 512, 13830554455654793216ull);
    store<U64>(frame, 504, 9221120237041090560ull);
    store<U64>(frame, 496, 9221120237041090560ull);
    word2 = load<U32>(arg1, 0);
    value5 = load<U32>(arg2, 0);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 72);
    word5 = reinterpret_cast<U32(*)(U32)>(word6)(value5);
    word6 = load<U32>(value5, 0);
    word6 = load<U32>(word6, 12);
    word4 = reinterpret_cast<U32(*)(U32, U32)>(word6)(value5, word5);
    indirect604((frame + 496u), word2, value19, word4, load<U32>(arg3, 0));
    value5 = load<U32>(arg2, 0);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 72);
    word2 = reinterpret_cast<U32(*)(U32)>(word3)(value5);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, word2);
    decimal1 = load<F64>(value5, 8);
    value19 = decimal1 - load<F64>(frame, 504);
    decimal1 = load<F64>(value5, 0);
    decimal1 = decimal1 - load<F64>(frame, 496);
    goto done24;
done28:;
    if (!load<U8>(arg2, 146)) {
        if (!load<U8>(arg4, 146)) goto done27;
    }
    word2 = load<U32>(arg4, 0);
    value5 = indirect1819(arg2, word2);
    word1 = value5;
    if (word1 >= 2u) {
        word2 = load<U32>(arg2, 0);
        word1 = indirect1819(arg4, word2);
        goto done69;
    }
    word1 = value5;
done69:;
    word1 = word1 != 0u;
    goto done20;
done27:;
    word1 = 1u;
    goto done20;
done26:;
    value5 = load<U32>(arg4, 0);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 72);
    word2 = reinterpret_cast<U32(*)(U32)>(word3)(value5);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, word2);
    decimal1 = load<F64>(frame, 536);
    value19 = decimal1 - load<F64>(value5, 8);
    decimal1 = load<F64>(frame, 528);
    decimal1 = decimal1 - load<F64>(value5, 0);
    goto done24;
done25:;
    value5 = load<U32>(arg4, 0);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, 0u);
    decimal1 = load<F64>(frame, 568);
    value19 = decimal1 - load<F64>(value5, 8);
    decimal1 = load<F64>(frame, 560);
    decimal1 = decimal1 - load<F64>(value5, 0);
done24:;
    value22 = decimal1;
    if (((value23 * value22) + (value25 * value19)) >= 0.0) goto done23;
    store<U8>(frame, 520, 0u);
    store<U64>(frame, 512, 13830554455654793216ull);
    store<U64>(frame, 504, 9221120237041090560ull);
    store<U64>(frame, 496, 9221120237041090560ull);
    value21 = (value21 - value24) * 0.5;
    magnitude3 = __builtin_fabs(value21);
    if (magnitude3 < 8.881784197001252e-16) goto done23;
    do {
        arg5 = frame + 480u;
        word1 = arg5;
        value5 = load<U32>(arg1, 0);
        word2 = value5;
        value24 = value24 + value21;
        decimal3 = value24;
        word4 = load<U32>(value5, 0);
        word4 = load<U32>(word4, 76);
        reinterpret_cast<void(*)(U32, U32, F64)>(word4)(word1, word2, decimal3);
        word2 = load<U32>(arg1, 0);
        indirect604((frame + 496u), word2, value24, arg5, load<U32>(arg3, 0));
        value19 = load<F64>(frame, 512);
        if (load<U8>(frame, 520)) {
            decimal1 = load<F64>(arg4, 120) - value19;
            if ((decimal1 * (load<F64>(arg4, 128) - value19)) <= 0.0) goto done73;
            goto done72;
        }
        if (value19 < 0.0) goto done72;
    done73:;
        value22 = load<F64>(frame, 480);
        decimal1 = value22;
        value20 = load<F64>(frame, 488);
        decimal2 = value20;
        value26 = load<F64>(frame, 496);
        decimal3 = value26;
        value27 = load<F64>(frame, 504);
        if (values529(decimal1, decimal2, decimal3, value27)) goto done71;
        value21 = U32(U32(value21 < 0.0) ^ U32(((value23 * (value22 - value26)) + (value25 * (value20 - value27))) >= 0.0)) ? value21 : (-value21);
    done72:;
        value21 = value21 * 0.5;
        magnitude4 = __builtin_fabs(value21);
    } while (!U32(magnitude4 < 8.881784197001252e-16));
    goto done23;
done71:;
    value5 = load<U32>(arg3, 1044);
    do {
        decimal1 = load<F64>(value5, 120) - value19;
        if ((decimal1 * (load<F64>(value5, 128) - value19)) <= 0.0) goto done22;
        value5 = load<U32>(value5, 80);
    } while (value5);
done23:;
    value5 = 4294967295u;
    goto done2;
done22:;
    store<U8>(frame, 463, 1u);
    word1 = recordwriters433((frame + 8u), value24, value19, (frame + 480u));
    value24 = load<F64>(arg2, 120);
done21:;
    if (value24 == 0.0) {
        store<U8>(arg1, 1060, 1u);
    }
    if (load<F64>(arg2, 128) == 1.0) {
        store<U8>(arg1, 1061, 1u);
    }
    value19 = load<F64>(frame, 248);
    store<F64>(arg2, 120, value19);
    store<F64>(arg2, 128, value19);
    if (load<F64>(arg4, 120) == 0.0) {
        store<U8>(arg3, 1060, 1u);
    }
    if (load<F64>(arg4, 128) == 1.0) {
        store<U8>(arg3, 1061, 1u);
    }
    value19 = load<F64>(frame, 352);
    store<F64>(arg4, 120, value19);
    store<F64>(arg4, 128, value19);
    word1 = 2u;
done20:;
    value5 = word1;
    store<U32>(word0, 0, word1);
done2:;
    clientmem::popframe(frame, 1584);
    return value5;
}

// 原函式 1818
U32 indirect1818(U32 arg1, U32 arg2, F64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word2;
    U32 word3, word4;
    F64 value6 = 0, decimal2, decimal0, decimal1;
    value3 = load<U32>(arg1, 1052);
    if (value3) {
        store<U32>(arg1, 1052, load<U32>(value3, 80));
        goto done2;
    }
    value4 = load<U32>(arg1, 0);
    value3 = load<U32>((arg1 + 1032u), 0u);
    value5 = (0u - value3) & 7u;
    if ((value5 | 152u) > ((load<U32>((arg1 + 1036u), 0u)) - value3)) {
        browserhooks491((arg1 + 1028u), 152u, 8u);
        value3 = load<U32>(arg1, 1032);
        value5 = (0u - value3) & 7u;
    }
    value3 = value3 + value5;
    store<U32>(arg1, 1032, (value3 + 152u));
    store<U8>(value3, 32, 0u);
    store<U64>(value3, 24, 13830554455654793216ull);
    store<U64>(value3, 16, 9221120237041090560ull);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 56, 13830554455654793216ull);
    store<U64>(value3, 8, 9221120237041090560ull);
    store<U64>(value3, 48, 9221120237041090560ull);
    store<U64>(value3, 40, 9221120237041090560ull);
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 56);
    store<U32>(value3, 0, (reinterpret_cast<U32(*)(U32, U32)>(word3)(value4, (arg1 + 1028u))));
done2:;
    store<U8>(value3, 148, 0u);
    store<U8>(value3, 145, 0u);
    store<U32>(value3, 72, 0u);
    store<U32>(arg1, 1056, (load<U32>(arg1, 1056) + 1u));
    word0 = recordwriters1352(value3, arg2, arg3, (arg1 + 1028u));
    value4 = load<U32>(arg1, 0);
    arg3 = load<F64>(value3, 120);
    decimal0 = arg3;
    if (decimal0 != arg3) goto done5;
    value6 = load<F64>(value3, 128);
    decimal0 = value6;
    if (decimal0 != value6) goto done5;
    word0 = value4;
    decimal1 = arg3;
    decimal2 = value6;
    word3 = load<U32>(value3, 0);
    word4 = load<U32>(value4, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value4 = load<U32>(value3, 0);
    word0 = value4;
    word1 = value3 + 88u;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value3, 32, 0u);
    store<U64>(value3, 24, 13830554455654793216ull);
    store<U64>(value3, 16, 9221120237041090560ull);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 56, 13830554455654793216ull);
    store<U64>(value3, 8, 9221120237041090560ull);
    store<U64>(value3, 48, 9221120237041090560ull);
    store<U64>(value3, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value3, 112);
    arg3 = decimal1 - load<F64>(value3, 96);
    decimal2 = load<F64>(value3, 104);
    value6 = decimal2 - load<F64>(value3, 88);
    store<F64>(value3, 136, (U32(arg3 > value6) ? arg3 : value6));
    value4 = load<U32>(value3, 0);
    word1 = load<U32>(value4, 0);
    word1 = load<U32>(word1, 16);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
    store<U8>(value3, 148, 0u);
    store<U8>(value3, 145, 0u);
    store<U8>(value3, 144, value4);
    value4 = load<U32>(arg1, 0);
done5:;
    arg3 = load<F64>(arg2, 120);
    decimal0 = arg3;
    if (decimal0 != arg3) goto done6;
    value6 = load<F64>(arg2, 128);
    decimal0 = value6;
    if (decimal0 != value6) goto done6;
    word0 = value4;
    decimal1 = arg3;
    decimal2 = value6;
    word3 = load<U32>(arg2, 0);
    word4 = load<U32>(value4, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    arg1 = load<U32>(arg2, 0);
    word0 = arg1;
    word1 = arg2 + 88u;
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(arg2, 32, 0u);
    store<U64>(arg2, 24, 13830554455654793216ull);
    store<U64>(arg2, 16, 9221120237041090560ull);
    store<U8>((arg2 + 64u), 0u, 0u);
    store<U64>(arg2, 56, 13830554455654793216ull);
    store<U64>(arg2, 8, 9221120237041090560ull);
    store<U64>(arg2, 48, 9221120237041090560ull);
    store<U64>(arg2, 40, 9221120237041090560ull);
    decimal1 = load<F64>(arg2, 112);
    arg3 = decimal1 - load<F64>(arg2, 96);
    decimal2 = load<F64>(arg2, 104);
    value6 = decimal2 - load<F64>(arg2, 88);
    store<F64>(arg2, 136, (U32(arg3 > value6) ? arg3 : value6));
    arg1 = load<U32>(arg2, 0);
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 16);
    arg1 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    store<U8>(arg2, 148, 0u);
    store<U8>(arg2, 145, 0u);
    store<U8>(arg2, 144, arg1);
done6:;
    return value3;
}

// 原函式 1819
U32 indirect1819(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1, word2, word4;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F64 value15 = 0, value16 = 0, value17 = 0, decimal0, decimal1;
    F64 magnitude;
    F64 decimal2;
    value2 = load<U32>(arg1, 0);
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 72);
    value6 = reinterpret_cast<U32(*)(U32)>(word1)(value2);
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 20);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(word0))) {
        goto done2;
    }
    value2 = load<U32>(arg1, 0);
    word0 = value2;
    word1 = load<U32>(value2, 0);
    word1 = load<U32>(word1, 68);
    if (S32(reinterpret_cast<U32(*)(U32)>(word1)(word0)) <= 1) goto done2;
    value2 = 0u;
    do {
        value7 = value2;
        value2 = value7 + 1u;
        value3 = value2;
        word0 = value3;
        value4 = load<U32>(arg1, 0);
        word0 = value4;
        word1 = load<U32>(value4, 0);
        word1 = load<U32>(word1, 68);
        if (S32(reinterpret_cast<U32(*)(U32)>(word1)(word0)) > S32(value2)) {
            do {
                value4 = load<U32>(arg1, 0);
                word2 = load<U32>(value4, 0);
                word2 = load<U32>(word2, 12);
                value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value4, value7);
                value8 = load<U32>(arg1, 0);
                word2 = load<U32>(value8, 0);
                word2 = load<U32>(word2, 12);
                value8 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value8, value3);
                decimal1 = load<F64>(value4, 0);
                value9 = decimal1 - load<F64>(value8, 0);
                decimal1 = value9 * value9;
                decimal2 = load<F64>(value4, 8);
                value9 = decimal2 - load<F64>(value8, 8);
                value9 = decimal1 + (value9 * value9);
                value4 = value9 < value10;
                value10 = value4 ? value10 : value9;
                value5 = value4 ? value5 : value7;
                value6 = value4 ? value6 : value3;
                value4 = load<U32>(arg1, 0);
                word1 = load<U32>(value4, 0);
                word1 = load<U32>(word1, 68);
                word0 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
                ++value3;
                word1 = value3;
            } while (S32(word0) > S32(word1));
        }
        value7 = load<U32>(arg1, 0);
        word1 = value7;
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 68);
    } while (S32(value2) < S32((reinterpret_cast<U32(*)(U32)>(word2)(word1) - 1u)));
done2:;
    value2 = load<U32>(arg1, 0);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, value5);
    value12 = load<F64>(word0, 0);
    value2 = load<U32>(arg1, 0);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, value5);
    value13 = load<F64>(word0, 8);
    value2 = load<U32>(arg1, 0);
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value2, value6);
    value10 = load<F64>(word0, 0);
    arg1 = load<U32>(arg1, 0);
    word2 = load<U32>(arg1, 0);
    word2 = load<U32>(word2, 12);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg1, value6);
    value9 = load<F64>(word0, 8);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 68);
    if (S32(reinterpret_cast<U32(*)(U32)>(word1)(arg2)) > 0) {
        value16 = value9 - value13;
        value9 = __builtin_fabs(value16);
        value17 = value10 - value12;
        value10 = __builtin_fabs(value17);
        value15 = U32(value9 > value10) ? value9 : value10;
        value9 = 0.0;
        value3 = 0u;
        do {
            word2 = load<U32>(arg2, 0);
            word2 = load<U32>(word2, 8);
            word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, value3);
            value11 = load<F64>(word0, 8);
            word2 = load<U32>(arg2, 0);
            word2 = load<U32>(word2, 8);
            word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, value3);
            value14 = load<F64>(word0, 0);
            arg1 = 1u;
            word2 = load<U32>(arg2, 0);
            word2 = load<U32>(word2, 8);
            word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg2, value3);
            decimal0 = (load<F64>(word0, 8) - value13) * value17;
            word4 = load<U32>(arg2, 0);
            word4 = load<U32>(word4, 8);
            word2 = reinterpret_cast<U32(*)(U32, U32)>(word4)(arg2, value3);
            value10 = decimal0 - (value16 * (load<F64>(word2, 0) - value12));
            decimal0 = value10;
            if (decimal0 == 0.0) goto done7;
            magnitude = __builtin_fabs(value10);
            decimal0 = magnitude;
            value14 = __builtin_fabs((value14 - value12));
            value11 = __builtin_fabs((value11 - value13));
            value11 = U32(value11 < value14) ? value14 : value11;
            value11 = U32(value11 > value15) ? value11 : value15;
            decimal1 = value11;
            if (decimal0 < (decimal1 * 2.220446049250313e-16)) goto done7;
            if ((value11 * 1.1920928955078125e-07) > magnitude) {
                return 3u;
            }
            if (!value3) {
                value9 = value10;
                goto done11;
            }
            if ((value9 * value10) < 0.0) goto done7;
        done11:;
            word1 = load<U32>(arg2, 0);
            word1 = load<U32>(word1, 68);
            word0 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            ++value3;
            word1 = value3;
        } while (S32(word0) > S32(word1));
    }
    arg1 = 0u;
done7:;
    return arg1;
}

// 原函式 1820
U32 indirect1820(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, frame = 0, word0, word1, word2;
    U32 word3;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, decimal0, decimal2;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, 0u);
    value6 = load<U32>(arg1, 0);
    word2 = load<U32>(value6, 0);
    word2 = load<U32>(word2, 12);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value6, 0u);
    decimal0 = load<F64>(value5, 0);
    if (decimal0 != load<F64>(value6, 0)) goto done5;
    decimal0 = load<F64>(value5, 8);
    if (decimal0 != load<F64>(value6, 8)) goto done5;
    store<U8>(arg4, 0, 1u);
    store<U8>(arg3, 0, 1u);
    goto done4;
done5:;
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, 0u);
    value5 = load<U32>(arg1, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    decimal0 = load<F64>(value6, 0);
    if (decimal0 != load<F64>(value5, 0)) goto done6;
    decimal0 = load<F64>(value6, 8);
    if (decimal0 != load<F64>(value5, 8)) goto done6;
    store<U8>(arg3, 0, 0u);
    store<U8>(arg4, 0, 1u);
    goto done4;
done6:;
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    value6 = load<U32>(arg1, 0);
    word2 = load<U32>(value6, 0);
    word2 = load<U32>(word2, 12);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value6, 0u);
    decimal0 = load<F64>(value5, 0);
    if (decimal0 != load<F64>(value6, 0)) goto done7;
    decimal0 = load<F64>(value5, 8);
    if (decimal0 != load<F64>(value6, 8)) goto done7;
    store<U8>(arg3, 0, 1u);
    store<U8>(arg4, 0, 0u);
    goto done4;
done7:;
    value5 = load<U32>(arg2, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value6 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    value5 = load<U32>(arg1, 0);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(value5);
    word2 = load<U32>(value5, 0);
    word2 = load<U32>(word2, 12);
    value5 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value5, word1);
    decimal0 = load<F64>(value6, 0);
    if (decimal0 != load<F64>(value5, 0)) goto done3;
    decimal0 = load<F64>(value6, 8);
    if (decimal0 != load<F64>(value5, 8)) goto done3;
    store<U8>(arg4, 0, 0u);
    store<U8>(arg3, 0, 0u);
done4:;
    store<U8>(arg5, 0, 1u);
    arg5 = 0u;
    value5 = 0u;
    if (!load<U8>(arg3, 0)) {
        arg3 = load<U32>(arg1, 0);
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 72);
        value5 = reinterpret_cast<U32(*)(U32)>(word1)(arg3);
    }
    arg3 = load<U32>(arg1, 0);
    word0 = arg3;
    word1 = value5;
    word2 = frame + 16u;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 64);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg3 = load<U32>(arg2, 0);
    word0 = arg3;
    if (load<U8>(arg4, 0)) {
        word1 = 0u;
        goto done9;
    }
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 72);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(arg3);
done9:;
    word2 = frame;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 64);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg3 = load<U32>(arg1, 0);
    word2 = load<U32>(arg3, 0);
    word2 = load<U32>(word2, 12);
    arg4 = reinterpret_cast<U32(*)(U32, U32)>(word2)(arg3, value5);
    arg3 = 1u;
    arg5 = load<U32>(arg1, 0);
    word0 = arg5;
    word1 = load<U32>(arg5, 0);
    word1 = load<U32>(word1, 68);
    if (S32(reinterpret_cast<U32(*)(U32)>(word1)(word0)) < 2) goto done2;
    arg5 = 0u;
    do {
        arg3 = load<U32>(((frame + 16u) + (arg5 << 2)), 0u);
        value8 = load<F64>(arg3, 8);
        value9 = load<F64>(arg4, 8);
        value10 = load<F64>(arg3, 0);
        value11 = load<F64>(arg4, 0);
        arg3 = load<U32>(arg2, 0);
        word0 = arg3;
        word1 = load<U32>(arg3, 0);
        word1 = load<U32>(word1, 68);
        if (S32(reinterpret_cast<U32(*)(U32)>(word1)(word0)) <= 1) goto done11;
        value8 = value8 - value9;
        value9 = value10 - value11;
        arg3 = 0u;
        do {
            value5 = load<U32>((frame + (arg3 << 2)), 0u);
            decimal0 = load<F64>(value5, 0);
            decimal0 = (decimal0 - load<F64>(arg4, 0)) * value9;
            decimal2 = load<F64>(value5, 8);
            if (!(!U32((decimal0 + (value8 * (decimal2 - load<F64>(arg4, 8)))) >= 0.0))) goto branch13;
            ++arg3;
            word0 = arg3;
            value5 = load<U32>(arg2, 0);
            word1 = value5;
            word2 = load<U32>(value5, 0);
            word2 = load<U32>(word2, 68);
        } while (S32(word0) < S32((reinterpret_cast<U32(*)(U32)>(word2)(word1) - 1u)));
        goto done11;
    branch13:;
        arg3 = 0u;
        goto done2;
    done11:;
        arg3 = 1u;
        ++arg5;
        word0 = arg5;
        value5 = load<U32>(arg1, 0);
        word1 = value5;
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 68);
    } while (S32(word0) < S32((reinterpret_cast<U32(*)(U32)>(word2)(word1) - 1u)));
    goto done2;
done3:;
    arg3 = 0u;
    store<U8>(arg5, 0, 0u);
done2:;
    clientmem::popframe(frame, 32);
    return arg3;
}

// 原函式 1821
void indirect1821(U32 arg1, U32 arg2, F64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3, word4;
    F64 value8 = 0, decimal0, decimal1, decimal2;
    value3 = load<U32>(arg2, 72);
    if (value3) {
        do {
            value4 = load<U32>(value3, 0);
            decimal0 = load<F64>(value4, 120) - arg3;
            if ((decimal0 * (load<F64>(value4, 128) - arg3)) <= 0.0) goto done2;
            value3 = load<U32>(value3, 4);
        } while (value3);
    }
    value3 = load<U32>(arg1, 1044);
    if (!value3) {
        value4 = 0u;
        goto done6;
    }
    value4 = 0u;
    if (arg3 > load<F64>(value3, 128)) {
        do {
            value4 = value3;
            value3 = load<U32>(value4, 80);
            if (!value3) goto done6;
        } while (load<F64>(value3, 128) < arg3);
    }
    if (load<F64>(value3, 120) <= arg3) goto done5;
done6:;
    value3 = load<U32>(arg1, 1052);
    if (value3) {
        store<U32>(arg1, 1052, load<U32>(value3, 80));
        goto done10;
    }
    value5 = load<U32>(arg1, 0);
    value3 = load<U32>((arg1 + 1032u), 0u);
    value6 = (0u - value3) & 7u;
    if ((value6 | 152u) > ((load<U32>((arg1 + 1036u), 0u)) - value3)) {
        browserhooks491((arg1 + 1028u), 152u, 8u);
        value3 = load<U32>(arg1, 1032);
        value6 = (0u - value3) & 7u;
    }
    value3 = value3 + value6;
    store<U32>(arg1, 1032, (value3 + 152u));
    store<U8>(value3, 32, 0u);
    store<U64>(value3, 24, 13830554455654793216ull);
    store<U64>(value3, 16, 9221120237041090560ull);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 56, 13830554455654793216ull);
    store<U64>(value3, 8, 9221120237041090560ull);
    store<U64>(value3, 48, 9221120237041090560ull);
    store<U64>(value3, 40, 9221120237041090560ull);
    word3 = load<U32>(value5, 0);
    word3 = load<U32>(word3, 56);
    store<U32>(value3, 0, (reinterpret_cast<U32(*)(U32, U32)>(word3)(value5, (arg1 + 1028u))));
done10:;
    value6 = arg1 + 1044u;
    store<U8>(value3, 148, 0u);
    store<U8>(value3, 145, 0u);
    store<U32>(value3, 72, 0u);
    store<U32>(arg1, 1056, (load<U32>(arg1, 1056) + 1u));
    word0 = value3;
    if (!value4) {
        value5 = value6;
        decimal1 = 0.0;
        goto done13;
    }
    value5 = value4 + 80u;
    decimal1 = load<F64>(value4, 128);
done13:;
    arg3 = decimal1;
    store<F64>(word0, 120, decimal1);
    value5 = load<U32>(value5, 0);
    if (value5) {
        decimal0 = load<F64>(value5, 120);
        goto done15;
    }
    decimal0 = 1.0;
done15:;
    value8 = decimal0;
    store<U32>(value3, 80, value5);
    store<U32>(value3, 76, value4);
    store<F64>(value3, 128, value8);
    if (value4) {
        store<U32>(value4, 80, value3);
        goto done16;
    }
    store<U32>(value6, 0, value3);
done16:;
    if (value5) {
        store<U32>(value5, 76, value3);
    }
    value4 = load<U32>(arg1, 0);
    store<U16>(value3, 146, 0u);
    if (arg3 != arg3) goto done5;
    if (value8 != value8) goto done5;
    word0 = value4;
    decimal1 = arg3;
    decimal2 = value8;
    word3 = load<U32>(value3, 0);
    word4 = load<U32>(value4, 0);
    word4 = load<U32>(word4, 84);
    reinterpret_cast<void(*)(U32, F64, F64, U32)>(word4)(word0, decimal1, decimal2, word3);
    value4 = load<U32>(value3, 0);
    word0 = value4;
    word1 = value3 + 88u;
    word2 = load<U32>(value4, 0);
    word2 = load<U32>(word2, 80);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    store<U8>(value3, 32, 0u);
    store<U64>(value3, 24, 13830554455654793216ull);
    store<U64>(value3, 16, 9221120237041090560ull);
    store<U8>((value3 + 64u), 0u, 0u);
    store<U64>(value3, 56, 13830554455654793216ull);
    store<U64>(value3, 8, 9221120237041090560ull);
    store<U64>(value3, 48, 9221120237041090560ull);
    store<U64>(value3, 40, 9221120237041090560ull);
    decimal1 = load<F64>(value3, 112);
    arg3 = decimal1 - load<F64>(value3, 96);
    decimal2 = load<F64>(value3, 104);
    value8 = decimal2 - load<F64>(value3, 88);
    store<F64>(value3, 136, (U32(arg3 > value8) ? arg3 : value8));
    value4 = load<U32>(value3, 0);
    word1 = load<U32>(value4, 0);
    word1 = load<U32>(word1, 16);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(value4);
    store<U8>(value3, 148, 0u);
    store<U8>(value3, 145, 0u);
    store<U8>(value3, 144, value4);
done5:;
    value7 = arg1 + 1028u;
    value4 = load<U32>((arg1 + 1032u), 0u);
    value5 = (0u - value4) & 3u;
    word0 = value5;
    value6 = load<U32>((arg1 + 1036u), 0u);
    if ((word0 | 8u) > (value6 - value4)) {
        browserhooks491(value7, 8u, 4u);
        value6 = load<U32>(arg1, 1036);
        value4 = load<U32>(arg1, 1032);
        value5 = (0u - value4) & 3u;
    }
    value4 = value4 + value5;
    value5 = value4 + 8u;
    store<U32>(arg1, 1032, value5);
    store<U32>(value4, 0, arg2);
    store<U32>(value4, 4, load<U32>(value3, 72));
    store<U32>(value3, 72, value4);
    word0 = arg1;
    value4 = (4294967288u - value4) & 3u;
    if ((value6 - value5) < (value4 | 8u)) {
        browserhooks491(value7, 8u, 4u);
        value5 = load<U32>(arg1, 1032);
        word1 = (0u - value5) & 3u;
        goto done20;
    }
    word1 = value4;
done20:;
    arg1 = word1 + value5;
    store<U32>(word0, 1032, (arg1 + 8u));
    store<U32>(arg1, 0, value3);
    store<U32>(arg1, 4, load<U32>(arg2, 72));
    store<U32>(arg2, 72, arg1);
done2:;
}

// 原函式 1828
U32 indirect1828(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 scratch8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, frame = 0;
    U32 framebase;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    U32 word0, word1, word2, word3, word4;
    F64 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F64 value38 = 0, decimal0, decimal1, decimal2, decimal3;
    F32 value39 = 0, value40 = 0, real0, real1, real2;
    frame = clientmem::pushframe(32);
    value26 = load<U32>(arg1, 0);
    word0 = load<U32>(arg2, 0);
    if (!recordwriters1148(word0)) goto done2;
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!recordreaders1833(value5)) goto done2;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!indirect1144(value5)) goto done2;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
    value4 = load<U32>(arg2, 0);
    if (value4) {
        do {
            value6 = load<U32>(value4, 4);
            value3 = load<U32>(value6, 16);
            value2 = load<U32>(value3, 44);
            if (value2) {
                word0 = value2 + 64u;
                goto done9;
            }
            word0 = load<U32>(value3, 64) + 44u;
        done9:;
            value2 = load<U32>(word0, 0);
            word0 = value2;
            if (word0 != value6) {
                store<U32>(value4, 4, value2);
                store<U8>(value2, 26, 1u);
            }
            value6 = load<U32>(value4, 8);
            value3 = load<U32>(value6, 16);
            value2 = load<U32>(value3, 44);
            if (value2) {
                word0 = value2 + 64u;
                goto done12;
            }
            word0 = load<U32>(value3, 64) + 44u;
        done12:;
            value2 = load<U32>(word0, 0);
            word0 = value2;
            if (word0 != value6) {
                store<U32>(value4, 8, value2);
                store<U8>(value2, 26, 1u);
            }
            value6 = load<U32>(value4, 12);
            value3 = load<U32>(value6, 16);
            value2 = load<U32>(value3, 44);
            if (value2) {
                word0 = value2 + 64u;
                goto done15;
            }
            word0 = load<U32>(value3, 64) + 44u;
        done15:;
            value2 = load<U32>(word0, 0);
            word0 = value2;
            if (word0 != value6) {
                store<U32>(value4, 12, value2);
                store<U8>(value2, 26, 1u);
            }
            value6 = load<U32>(value4, 16);
            value3 = load<U32>(value6, 16);
            value2 = load<U32>(value3, 44);
            if (value2) {
                word0 = value2 + 64u;
                goto done18;
            }
            word0 = load<U32>(value3, 64) + 44u;
        done18:;
            value2 = load<U32>(word0, 0);
            word0 = value2;
            if (word0 != value6) {
                store<U32>(value4, 16, value2);
                store<U8>(value2, 26, 1u);
            }
            value4 = load<U32>(value4, 0);
        } while (value4);
    }
    value5 = arg2;
    value4 = load<U32>(value5, 0);
    if (!value4) goto done22;
    store<U32>(value5, 0, 0u);
    store<U32>(value5, 4, value4);
    do {
        value11 = load<U32>(value4, 4);
        real0 = load<F32>(value11, 8);
        value6 = load<U32>(value4, 12);
        if (real0 == load<F32>(value6, 8)) {
            real0 = load<F32>(value11, 12);
            if (real0 == load<F32>(value6, 12)) goto done24;
        }
        value3 = 0u;
        value33 = load<F64>(value11, 0);
        if (value33 == 1.0) goto done21;
        value32 = load<F64>(value6, 0);
        value2 = U32(U32(value32 == 0.0) | U32(value32 == 1.0));
        if (value33 == 0.0) {
            if (value2) goto done24;
            value6 = load<U32>(value6, 16);
            if (load<F64>(value6, 0) == 1.0) goto done21;
            value2 = load<U32>(value6, 44);
            word0 = value2;
            if (!word0) goto done21;
            word0 = load<U32>(value2, 76);
            if (word0 | load<U32>(value2, 80)) {
                if (!indirect817(value5, value6, value2)) goto done21;
            }
            word0 = load<U32>(value6, 76);
            if (!(word0 | load<U32>(value6, 80))) goto done24;
            word2 = load<U32>(value6, 64);
            if (indirect817(value5, value6, word2)) goto done24;
            goto done21;
        }
        if (!value2) goto done24;
        value6 = load<U32>(value11, 16);
        if (load<F64>(value6, 0) == 1.0) goto done21;
        value2 = load<U32>(value6, 44);
        word0 = value2;
        if (!word0) goto done21;
        word0 = load<U32>(value2, 76);
        if (word0 | load<U32>(value2, 80)) {
            if (!indirect817(value5, value6, value2)) goto done21;
        }
        word0 = load<U32>(value6, 76);
        if (!(word0 | load<U32>(value6, 80))) goto done24;
        word2 = load<U32>(value6, 64);
        if (!indirect817(value5, value6, word2)) goto done21;
    done24:;
        value11 = load<U32>(value4, 8);
        real0 = load<F32>(value11, 8);
        value6 = load<U32>(value4, 16);
        if (real0 == load<F32>(value6, 8)) {
            real0 = load<F32>(value11, 12);
            if (real0 == load<F32>(value6, 12)) goto done29;
        }
        value32 = load<F64>(value6, 0);
        value2 = U32(U32(value32 == 0.0) | U32(value32 == 1.0));
        if (load<F64>(value11, 0) == 1.0) {
            if (value2) goto done29;
            value3 = 0u;
            value6 = load<U32>(value6, 16);
            if (load<F64>(value6, 0) == 1.0) goto done21;
            value2 = load<U32>(value6, 44);
            word0 = value2;
            if (!word0) goto done21;
            word0 = load<U32>(value2, 76);
            if (word0 | load<U32>(value2, 80)) {
                if (!indirect817(value5, value6, value2)) goto done21;
            }
            word0 = load<U32>(value6, 76);
            if (!(word0 | load<U32>(value6, 80))) goto done29;
            word2 = load<U32>(value6, 64);
            if (indirect817(value5, value6, word2)) goto done29;
            goto done21;
        }
        if (!value2) goto done29;
        value3 = 0u;
        value6 = load<U32>(value11, 16);
        if (load<F64>(value6, 0) == 1.0) goto done21;
        value2 = load<U32>(value6, 44);
        word0 = value2;
        if (!word0) goto done21;
        word0 = load<U32>(value2, 76);
        if (word0 | load<U32>(value2, 80)) {
            if (!indirect817(value5, value6, value2)) goto done21;
        }
        word0 = load<U32>(value6, 76);
        if (!(word0 | load<U32>(value6, 80))) goto done29;
        word2 = load<U32>(value6, 64);
        if (!indirect817(value5, value6, word2)) goto done21;
    done29:;
        value4 = load<U32>(value4, 0);
    } while (value4);
    value4 = value5;
    do {
        value2 = value4;
        value4 = load<U32>(value2, 0);
    } while (value4);
    store<U32>(value2, 0, load<U32>(value5, 4));
    store<U32>(value5, 4, 0u);
    value4 = load<U32>(value5, 0);
    if (!value4) goto done22;
    do {
        word0 = load<U32>(value4, 4);
        word0 = load<U32>(word0, 16);
        value2 = load<U32>(word0, 32);
        word0 = load<U32>(value2, 192);
        if (word0 != load<U32>(value2, 188)) {
            word0 = load<U32>(value4, 12);
            word0 = load<U32>(word0, 16);
            value2 = load<U32>(word0, 32);
            word0 = load<U32>(value2, 192);
            if (word0 != load<U32>(value2, 188)) goto done37;
        }
        value2 = load<U32>(value4, 0);
        store<U32>(value5, 0, value2);
        goto done36;
    done37:;
        value2 = load<U32>(value4, 0);
        value5 = value4;
    done36:;
        value4 = value2;
    } while (value4);
done22:;
    value3 = 1u;
done21:;
    if (!value3) goto done2;
    if (!(recordwriters1146(arg2, (frame + 8u)))) goto done2;
    if (!load<U8>(frame, 8)) goto done39;
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!indirect1144(value5)) goto done41;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
done41:;
    if (!(recordwriters1146(arg2, (frame + 8u)))) goto done2;
    if (!load<U8>(frame, 8)) goto done39;
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!indirect1144(value5)) goto done44;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
done44:;
    if (!(recordwriters1146(arg2, (frame + 8u)))) goto done2;
    if (load<U8>(frame, 8)) goto done2;
done39:;
    if (!recordwriters1365(arg2)) goto done46;
    if (!(recordwriters1146(arg2, (frame + 8u)))) goto done2;
    word0 = load<U32>(arg2, 0);
    if (!recordwriters1148(word0)) goto done2;
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!recordreaders1833(value5)) goto done2;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
    value4 = arg1;
    do {
        value5 = value4 + 8u;
        do {
            if (!indirect1144(value5)) goto done46;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
done46:;
    word0 = load<U32>(arg2, 0);
    if (!recordwriters1148(word0)) goto done2;
    word0 = load<U32>(arg2, 0);
    word0 = recordwriters1854(word0);
    value9 = arg1;
repeat51:;
    value5 = value9 + 8u;
    value4 = 0u;
repeat52:;
    value23 = 0u;
    value25 = 0u;
    value14 = value5;
    word0 = load<U32>(value14, 192);
    if (word0 == load<U32>(value5, 188)) goto done53;
    value21 = 1000u;
    value16 = value14;
repeat55:;
    value20 = value14;
    if (!(value14 != value16)) goto branch57;
    value20 = value16;
repeat58:;
    value20 = load<U32>(value20, 20);
    if (value20 == value16) goto done56;
    --value21;
    word0 = value21;
    if (!word0) goto done54;
    if (load<U8>(value20, 24)) goto repeat58;
    value24 = load<U32>(value20, 16);
    value18 = load<U32>(value24, 32);
    word0 = load<U32>(value18, 192);
    if (word0 == load<U32>(value18, 188)) goto repeat58;
    if (!load<U8>(value18, 200)) {
        store<U8>(value18, 200, 1u);
        goto repeat58;
    }
    if (value14 == value18) goto repeat58;
    value2 = value16;
    word0 = value2;
    if (load<F64>(word0, 0) != 1.0) {
        value2 = load<U32>(value16, 56);
        do {
            if (load<U32>(value2, 32) == value18) goto repeat58;
            value2 = load<U32>(value2, 56);
            word0 = value2;
        } while (word0 != value16);
        value2 = value16;
    }
    do {
        value2 = load<U32>(value2, 36);
        word1 = value2;
        if (!(value16 != word1)) goto branch63;
    } while (value18 != load<U32>(value2, 32));
    goto repeat58;
branch63:;
    value6 = load<U32>(value16, 44);
    if (!value6) goto repeat58;
    do {
        value3 = 0u;
        value2 = load<U32>(value6, 20);
        word1 = value2;
        if (value6 == word1) {
            value2 = value6;
            goto done65;
        }
        do {
            if (load<U8>(value2, 24)) goto done68;
            word0 = load<U32>(value2, 16);
            if (load<U32>(word0, 32) != value18) goto done68;
            value3 = value18;
            value23 = value6;
            goto done65;
        done68:;
            value2 = load<U32>(value2, 20);
            word0 = value2;
        } while (word0 != value6);
        value2 = value6;
    done65:;
        if (!(!value3)) goto branch69;
        value6 = load<U32>(value6, 44);
    } while (value6);
branch69:;
    if (!value3) goto repeat58;
    if (value2 == value20) goto repeat58;
    decimal0 = load<F64>(value2, 0);
    value31 = decimal0 > load<F64>(value20, 0);
    if (!value31) {
        value6 = value2;
        value11 = value16;
        word0 = value23;
        goto done70;
    }
    value24 = load<U32>(value2, 16);
    value6 = value20;
    value11 = value23;
    value20 = value2;
    word0 = value16;
done70:;
    value12 = word0;
    value27 = load<U32>(value6, 16);
    value3 = value27;
    word0 = value3;
    value2 = value24;
    value28 = load<U32>(value12, 16);
    value12 = value28;
    word0 = value12;
    value11 = load<U32>(value11, 16);
    value22 = 0u;
    word0 = load<U32>(value14, 152);
    word0 = load<U32>(word0, 0);
    value29 = load<U32>(word0, 4);
    value15 = load<U32>(value29, 0);
    if (value15) {
        word0 = load<U32>(value3, 16);
        value19 = load<U32>(word0, 32);
        value7 = load<U32>(value19, 196);
        word0 = value7;
        word1 = load<U32>(value12, 16);
        value17 = load<U32>(word1, 32);
        value10 = load<U32>(value17, 196);
        if (S32(word0) < S32(value10)) goto done76;
        if (S32(value7) > S32(value10)) goto done77;
        scratch8 = ((value7 - U32(S32((value7 + 1u)) >> (2 & 31))) << 1) + 2u;
        if (S32(scratch8) <= 0) goto done76;
        value7 = load<U32>(value19, 164);
        value39 = load<F32>(value7, 0);
        real0 = value39;
        value10 = load<U32>(value17, 164);
        value40 = load<F32>(value10, 0);
        if (real0 < value40) goto done76;
        if (value39 > value40) goto done77;
        do {
            ++value22;
            word0 = value22;
            if (word0 == scratch8) goto done76;
            value39 = load<F32>(value7, 4);
            real0 = value39;
            value40 = load<F32>(value10, 4);
            if (real0 < value40) goto done76;
            value10 = value10 + 4u;
            value7 = value7 + 4u;
        } while (!U32(value39 > value40));
        if (S32(scratch8) <= S32(value22)) goto done76;
    done77:;
        decimal0 = load<F64>(value12, 0);
        if (!U32(decimal0 > load<F64>(value11, 0))) {
            value7 = value12;
            value10 = value11;
            value12 = value3;
            value3 = value2;
            goto done79;
        }
        value7 = value11;
        value10 = value12;
        value12 = value2;
    done79:;
        value2 = value17;
        goto done75;
    done76:;
        value7 = value3;
        value10 = value2;
        value3 = value11;
        value2 = value19;
        value19 = value17;
    done75:;
        value34 = load<F64>(value3, 0);
        value32 = load<F64>(value12, 0);
        value33 = U32(value32 < value34) ? value34 : value32;
        value32 = U32(value32 > value34) ? value34 : value32;
        do {
            value3 = load<U32>(value15, 4);
            word1 = load<U32>(value3, 16);
            if (value2 != load<U32>(word1, 32)) goto done82;
            decimal0 = load<F64>(value7, 0);
            if (decimal0 < load<F64>(value3, 0)) goto done82;
            decimal0 = load<F64>(value10, 0);
            word1 = load<U32>(value15, 8);
            if (decimal0 > load<F64>(word1, 0)) goto done82;
            value12 = load<U32>(value15, 12);
            word1 = load<U32>(value12, 16);
            if (value19 != load<U32>(word1, 32)) goto done82;
            value3 = load<U32>(value15, 16);
            value37 = load<F64>(value3, 0);
            decimal1 = value37;
            value34 = load<F64>(value12, 0);
            decimal2 = value34;
            if (value32 < (U32(value34 > value37) ? decimal1 : decimal2)) goto done82;
            if (value33 > (load<F64>(U32(U32(value34 < value37) ? value3 : value12), 0u))) goto done82;
            word0 = 1u;
            goto done73;
        done82:;
            value15 = load<U32>(value15, 0);
        } while (value15);
    }
    word0 = 0u;
done73:;
    if (word0) goto done72;
    value12 = value24;
    framebase = clientmem::pushframe(672);
    word0 = framebase + 664u;
    word1 = load<U32>(value14, 164);
    real2 = load<F32>(value14, 184);
    decimal3 = load<F64>(value23, 0);
    decimal3 = (decimal3 + load<F64>(value16, 0)) * 0.5;
    word4 = (load<U32>(value14, 196) << 2) + 4560520u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value19 = 1u;
    value3 = value27;
    real0 = load<F32>(value3, 8);
    real1 = load<F32>(value3, 12);
    value39 = load<F32>(framebase, 664);
    real2 = value39;
    value40 = load<F32>(framebase, 668);
    if (values554(real0, real1, real2, value40)) goto done83;
    real0 = load<F32>(value12, 8);
    real1 = load<F32>(value12, 12);
    if (values554(real0, real1, value39, value40)) goto done83;
    value19 = 0u;
    word0 = load<U32>(value3, 16);
    if (word0 == load<U32>(value12, 16)) goto done83;
    store<U16>(framebase, 652, 0u);
    store<U8>(framebase, 657, 0u);
    value10 = framebase + 200u;
    word0 = fillmemory(value10, 0u, 448u);
    store<U8>(framebase, 654, 0u);
    store<U16>(framebase, 655, 256u);
    store<U32>(framebase, 648, 0u);
    value2 = framebase + 136u;
    buffers1151(value14, value23, value16, value2);
    word0 = framebase + 120u;
    word1 = value2;
    decimal2 = 0.5;
    word3 = (load<U32>(value14, 196) << 2) + 4560460u;
    word3 = load<U32>(word3, 0);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    word0 = framebase + 104u;
    word1 = value2;
    decimal2 = 0.5;
    word3 = (load<U32>(value14, 196) << 2) + 4560480u;
    word3 = load<U32>(word3, 0);
    reinterpret_cast<void(*)(U32, U32, F64)>(word3)(word0, word1, decimal2);
    decimal1 = load<F64>(framebase, 112);
    store<F64>(framebase, 96, (decimal1 - load<F64>(framebase, 120)));
    store<F64>(framebase, 72, F64(load<F32>(framebase, 664)));
    store<F64>(framebase, 80, F64(load<F32>(framebase, 668)));
    decimal1 = load<F64>(framebase, 104);
    store<F64>(framebase, 88, (decimal1 + load<F64>(framebase, 128)));
    word1 = load<U32>(value3, 16);
    value2 = framebase + 8u;
    buffers1151(value18, word1, load<U32>(value12, 16), value2);
    word0 = value2;
    word1 = framebase + 72u;
    word2 = value10;
    word3 = (load<U32>(value18, 196) << 2) + 4560500u;
    word3 = load<U32>(word3, 0);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value7 = load<U8>(framebase, 654);
    word0 = value7;
    if (!word0) goto done83;
    value34 = F64(load<F32>(framebase, 668));
    value33 = F64(load<F32>(framebase, 664));
    value10 = framebase + 440u;
    value17 = 0u;
    do {
        value32 = load<F64>((value10 + (value17 << 3)), 0u);
        decimal1 = value32;
        if (((0.0 - decimal1) * (1.0 - value32)) <= 0.0) {
            value2 = (framebase + 200u) + (value17 << 4);
            decimal0 = load<F64>(value2, 0);
            decimal1 = load<F64>(value2, 8);
            value19 = values1838(decimal0, decimal1, value33, value34) | value19;
        }
        ++value17;
        word0 = value17;
    } while (word0 < value7);
done83:;
    clientmem::popframe(framebase, 672);
    if (!(value19 & 1u)) goto done72;
    value25 = 1u;
    value2 = value28;
    value22 = 0u;
    value15 = load<U32>(value29, 0);
    if (!value15) goto done87;
    word0 = load<U32>(value3, 16);
    value19 = load<U32>(word0, 32);
    value7 = load<U32>(value19, 196);
    word0 = value7;
    word1 = load<U32>(value2, 16);
    value17 = load<U32>(word1, 32);
    value10 = load<U32>(value17, 196);
    if (S32(word0) < S32(value10)) goto done89;
    if (S32(value7) > S32(value10)) goto done90;
    value18 = ((value7 - U32(S32((value7 + 1u)) >> (2 & 31))) << 1) + 2u;
    if (S32(value18) <= 0) goto done89;
    scratch8 = load<U32>(value19, 164);
    value39 = load<F32>(scratch8, 0);
    real0 = value39;
    value10 = load<U32>(value17, 164);
    value40 = load<F32>(value10, 0);
    if (real0 < value40) goto done89;
    if (value39 > value40) goto done90;
    value7 = 0u;
    do {
        ++value7;
        word0 = value7;
        if (word0 == value18) goto done89;
        value39 = load<F32>(scratch8, 4);
        real0 = value39;
        value40 = load<F32>(value10, 4);
        if (real0 < value40) goto done89;
        value10 = value10 + 4u;
        scratch8 = scratch8 + 4u;
    } while (!U32(value39 > value40));
    if (S32(value7) >= S32(value18)) goto done89;
done90:;
    decimal0 = load<F64>(value2, 0);
    if (!U32(decimal0 > load<F64>(value11, 0))) {
        value7 = value2;
        value10 = value11;
        value2 = value3;
        value3 = value12;
        goto done92;
    }
    value7 = value11;
    value10 = value2;
    value2 = value12;
done92:;
    value12 = value17;
    goto done88;
done89:;
    value7 = value3;
    value10 = value12;
    value3 = value11;
    value12 = value19;
    value19 = value17;
done88:;
    value32 = load<F64>(value3, 0);
    value38 = load<F64>(value2, 0);
    value37 = U32(value32 < value38) ? value32 : value38;
    do {
        value18 = load<U32>(value15, 4);
        word1 = load<U32>(value18, 16);
        if (value12 != load<U32>(word1, 32)) goto done95;
        value17 = load<U32>(value15, 12);
        word1 = load<U32>(value17, 16);
        if (value19 != load<U32>(word1, 32)) goto done95;
        word0 = load<U32>(value15, 16);
        value35 = load<F64>(word0, 0);
        value36 = load<F64>(value17, 0);
        scratch8 = U32(value35 < value36);
        value34 = load<F64>(value18, 0);
        decimal0 = value34;
        value33 = load<F64>(value10, 0);
        decimal1 = value33;
        if (decimal0 <= decimal1) {
            value32 = load<F64>(value7, 0);
            decimal0 = value32;
            word1 = load<U32>(value15, 8);
            if (decimal0 <= load<F64>(word1, 0)) goto done96;
        }
        value32 = U32(value35 > value36) ? value35 : value36;
        decimal0 = value32;
        if (!U32(decimal0 >= (scratch8 ? value35 : value36))) goto done95;
        if (!U32(value32 >= value37)) goto done95;
        value32 = load<F64>(value7, 0);
    done96:;
        if (value32 < value34) goto done99;
        if (scratch8) {
            if (value36 < value38) goto done99;
            goto done98;
        }
        if (!U32(value36 > value38)) goto done98;
    done99:;
        store<U32>(value15, 4, value7);
        store<U8>(value7, 26, 1u);
        store<U32>(value15, 12, value2);
        store<U8>(value2, 26, 1u);
        value17 = value2;
    done98:;
        word0 = load<U32>(value15, 8);
        if (load<F64>(word0, 0) < value33) goto done101;
        value32 = load<F64>(value3, 0);
        if (value35 < load<F64>(value17, 0)) {
            value22 = 1u;
            if (value32 < value35) goto done101;
            goto done87;
        }
        value22 = 1u;
        if (!U32(value32 > value35)) goto done87;
    done101:;
        store<U32>(value15, 8, value10);
        store<U8>(value10, 26, 1u);
        store<U32>(value15, 16, value3);
        store<U8>(value3, 26, 1u);
        word0 = 1u;
        goto done86;
    done95:;
        value15 = load<U32>(value15, 0);
    } while (value15);
done87:;
    word0 = value22;
done86:;
    if (word0) goto done72;
    recordwriters1159(value29, value27, value24, value28, value11);
done72:;
    if (!value31) goto repeat58;
    value20 = value6;
    goto repeat58;
branch57:;
repeat103:;
    value20 = load<U32>(value20, 20);
    if (value20 == value14) goto done56;
    --value21;
    word0 = value21;
    if (!word0) goto done54;
    if (load<U8>(value20, 24)) goto repeat103;
    word0 = load<U32>(value20, 16);
    value2 = load<U32>(word0, 32);
    word0 = load<U32>(value2, 192);
    if (word0 == load<U32>(value2, 188)) goto repeat103;
    if (load<U8>(value2, 200)) goto repeat103;
    store<U8>(value2, 200, 1u);
    goto repeat103;
done56:;
    if (load<F64>(value16, 0) != 1.0) {
        value16 = load<U32>(value16, 64);
        if (value16) goto repeat55;
    }
    do {
        value21 = load<U32>(value14, 20);
        word1 = value21;
        if (value14 != word1) {
            do {
                word0 = load<U32>(value21, 16);
                store<U8>(load<U32>(word0, 32), 200u, 0u);
                value21 = load<U32>(value21, 20);
                word0 = value21;
            } while (word0 != value14);
        }
        if (load<F64>(value14, 0) == 1.0) goto done53;
        value14 = load<U32>(value14, 64);
    } while (value14);
    goto done53;
done54:;
    value25 = 0u;
done53:;
    value4 = value4 | value25;
    value5 = load<U32>(value5, 156);
    if (value5) goto repeat52;
    value30 = value4 | value30;
    value9 = load<U32>(value9, 220);
    if (value9) goto repeat51;
    word0 = recordwriters1365(arg2);
    if (value30 & 1u) {
        value9 = 0u;
        word0 = load<U32>(arg2, 0);
        if (!recordwriters1148(word0)) goto done2;
        word0 = load<U32>(arg2, 0);
        if (!recordwriters1854(word0)) goto done2;
    }
    word0 = recordwriters1365(arg2);
    store<U8>(frame, 24, 0u);
    store<U32>(frame, 20, 0u);
    store<U32>(frame, 16, value26);
    store<U64>(frame, 8, 0ull);
    value2 = frame + 8u;
    store<U32>(value26, 4, value2);
    word2 = load<U32>(frame, 12);
    arg2 = word2 ? value2 : arg2;
    word0 = load<U32>(arg2, 0);
    if (!recordwriters1366(word0)) {
        value9 = 0u;
        goto done2;
    }
    if (!(recordwriters1364(arg2, (frame + 8u)))) {
        value9 = 0u;
        goto done2;
    }
    value4 = arg1;
    arg2 = load<U32>(frame, 8);
    word0 = arg2;
    if (!(word0 | load<U32>(frame, 12))) goto done111;
    if (!recordwriters1366(arg2)) {
        value9 = 0u;
        goto done2;
    }
    arg2 = frame + 8u;
    word0 = arg2;
    if (!recordwriters1364(word0, arg2)) {
        value9 = 0u;
        goto done2;
    }
    arg2 = load<U32>(frame, 8);
    word0 = arg2;
    if (!(word0 | load<U32>(frame, 12))) goto done111;
    if (!recordwriters1366(arg2)) {
        value9 = 0u;
        goto done2;
    }
    arg1 = frame + 8u;
    word0 = recordwriters1364(arg1, arg1);
    value9 = 0u;
    goto done2;
done111:;
    do {
        value5 = value4 + 8u;
        do {
            word0 = load<U32>(value5, 76);
            value2 = word0 | load<U32>(value5, 80);
            word0 = value2;
            if (!word0) goto done117;
            word0 = load<U32>(value5, 20);
            if (load<U32>(word0, 20) == value5) goto done117;
            word1 = load<U32>(value5, 152);
            word1 = load<U32>(word1, 0);
            value6 = load<U32>(word1, 0);
            value3 = load<U32>(value6, 4);
            arg2 = (0u - value3) & 7u;
            word0 = arg2;
            if ((word0 | 232u) > (load<U32>(value6, 8) - value3)) {
                browserhooks491(value6, 232u, 8u);
                value3 = load<U32>(value6, 4);
                arg2 = (0u - value3) & 7u;
            }
            arg2 = arg2 + value3;
            store<U32>(value6, 4, (arg2 + 232u));
            value3 = fillmemory(arg2, 0u, 232u);
            arg2 = load<U32>(value5, 64);
            store<U32>(value3, 227, 0u);
            store<U32>(value3, 216, arg2);
            store<U32>(value3, 212, arg2);
            store<U32>(value3, 208, value5);
            recordwriters1024(value3);
            recordwriters1023(value3);
            store<U32>(value5, 60, value3);
        done117:;
            value3 = U32(!value2);
            value9 = load<U32>(value5, 64);
            word0 = value9;
            value11 = value5 + 96u;
            if (word0 != value11) {
                arg2 = value5;
                do {
                    if (!(value3 & 1u)) {
                        word1 = load<U32>(value5, 152);
                        word1 = load<U32>(word1, 0);
                        value2 = load<U32>(word1, 0);
                        value3 = load<U32>(value2, 4);
                        value7 = (0u - value3) & 7u;
                        word0 = value7;
                        if ((word0 | 232u) > (load<U32>(value2, 8) - value3)) {
                            browserhooks491(value2, 232u, 8u);
                            value3 = load<U32>(value2, 4);
                            value7 = (0u - value3) & 7u;
                        }
                        word0 = value2;
                        value2 = value3 + value7;
                        store<U32>(word0, 4, (value2 + 232u));
                        value2 = fillmemory(value2, 0u, 232u);
                        store<U32>(value2, 227, 0u);
                        store<U32>(value2, 216, arg2);
                        store<U32>(value2, 212, arg2);
                        store<U32>(value2, 208, value9);
                        recordwriters1024(value2);
                        recordwriters1023(value2);
                        store<U32>(value9, 40, value2);
                    }
                    value2 = load<U32>(value9, 64);
                    word0 = load<U32>(value9, 76);
                    value6 = word0 | load<U32>(value9, 80);
                    if (value6) {
                        word1 = load<U32>(value5, 152);
                        word1 = load<U32>(word1, 0);
                        arg2 = load<U32>(word1, 0);
                        value7 = load<U32>(arg2, 4);
                        value3 = (0u - value7) & 7u;
                        word0 = value3;
                        if ((word0 | 232u) > (load<U32>(arg2, 8) - value7)) {
                            browserhooks491(arg2, 232u, 8u);
                            value7 = load<U32>(arg2, 4);
                            value3 = (0u - value7) & 7u;
                        }
                        word0 = arg2;
                        arg2 = value3 + value7;
                        store<U32>(word0, 4, (arg2 + 232u));
                        arg2 = fillmemory(arg2, 0u, 232u);
                        store<U32>(arg2, 227, 0u);
                        store<U32>(arg2, 216, value2);
                        store<U32>(arg2, 212, value2);
                        store<U32>(arg2, 208, value9);
                        recordwriters1024(arg2);
                        recordwriters1023(arg2);
                        store<U32>(value9, 60, arg2);
                    }
                    value3 = U32(!value6);
                    arg2 = value9;
                    value9 = value2;
                    word0 = value9;
                } while (word0 != value11);
            }
            if (value3) goto done125;
            word0 = load<U32>(value5, 116);
            if (load<U32>(word0, 20) == value11) goto done125;
            word1 = load<U32>(value5, 152);
            word1 = load<U32>(word1, 0);
            value2 = load<U32>(word1, 0);
            arg2 = load<U32>(value2, 4);
            value3 = (0u - arg2) & 7u;
            word0 = value3;
            if ((word0 | 232u) > (load<U32>(value2, 8) - arg2)) {
                browserhooks491(value2, 232u, 8u);
                arg2 = load<U32>(value2, 4);
                value3 = (0u - arg2) & 7u;
            }
            arg2 = arg2 + value3;
            store<U32>(value2, 4, (arg2 + 232u));
            value2 = fillmemory(arg2, 0u, 232u);
            arg2 = load<U32>(value5, 140);
            store<U32>(value2, 227, 0u);
            store<U32>(value2, 216, arg2);
            store<U32>(value2, 212, arg2);
            store<U32>(value2, 208, value11);
            recordwriters1024(value2);
            recordwriters1023(value2);
            store<U32>(value5, 136, value2);
        done125:;
            value5 = load<U32>(value5, 156);
        } while (value5);
        value4 = load<U32>(value4, 220);
    } while (value4);
    do {
        value5 = arg1 + 8u;
        do {
            value4 = value5;
            do {
                value7 = 0u;
                if (load<F64>(value4, 0) != 1.0) {
                    value7 = load<U32>(value4, 60);
                }
                value9 = load<U32>(value4, 40);
                word1 = value9;
                if (!(value7 | word1)) goto done132;
                if (!value9) goto done134;
                if (!value7) goto done134;
                if (!(recordwriters1022(value9, value7))) {
                    word0 = 0u;
                    goto done129;
                done134:;
                    value9 = value9 ? value9 : value7;
                }
                value12 = 1000u;
                value3 = value4;
                do {
                    word0 = 0u;
                    --value12;
                    word1 = value12;
                    if (!word1) goto done129;
                    value10 = load<U32>(value3, 16);
                    if (value10 == value4) goto done136;
                    value2 = load<U32>(value10, 40);
                    word0 = value2;
                    if (!word0) goto done137;
                    if (load<U32>(value2, 200)) {
                        word0 = load<U32>(value9, 212);
                        value33 = load<F64>(word0, 0);
                        arg2 = load<U32>(value9, 208);
                        value32 = load<F64>(arg2, 0);
                        value11 = load<U32>(arg2, 32);
                        arg2 = value2;
                        do {
                            value6 = load<U32>(arg2, 208);
                            if (load<U32>(value6, 32) != value11) goto done140;
                            if (load<F64>(value6, 0) != value33) goto done140;
                            word0 = load<U32>(arg2, 212);
                            if (load<F64>(word0, 0) == value32) goto done137;
                        done140:;
                            arg2 = load<U32>(arg2, 200);
                            word0 = arg2;
                        } while (word0 != value2);
                    }
                    word0 = recordwriters1022(value9, value2);
                done137:;
                    if (load<F64>(value10, 0) == 1.0) goto done136;
                    value2 = load<U32>(value10, 60);
                    word0 = value2;
                    if (!word0) goto done136;
                    if (load<U32>(value2, 200)) {
                        word0 = load<U32>(value9, 212);
                        value33 = load<F64>(word0, 0);
                        arg2 = load<U32>(value9, 208);
                        value32 = load<F64>(arg2, 0);
                        value11 = load<U32>(arg2, 32);
                        arg2 = value2;
                        do {
                            value6 = load<U32>(arg2, 208);
                            if (load<U32>(value6, 32) != value11) goto done143;
                            if (load<F64>(value6, 0) != value33) goto done143;
                            word0 = load<U32>(arg2, 212);
                            if (load<F64>(word0, 0) == value32) goto done136;
                        done143:;
                            arg2 = load<U32>(arg2, 200);
                            word0 = arg2;
                        } while (word0 != value2);
                    }
                    word0 = recordwriters1022(value9, value2);
                done136:;
                    value3 = load<U32>(value3, 20);
                    word0 = value3;
                } while (word0 != value4);
                value2 = 0u;
                arg2 = value9;
                do {
                    value3 = value2;
                    arg2 = load<U32>(arg2, 200);
                    word0 = arg2;
                    if (!word0) goto done145;
                    value2 = value3 + 1u;
                } while (arg2 != value9);
            done145:;
                if (value3) goto done132;
                store<U32>(value4, 40, 0u);
                if (!value7) goto done132;
                store<U32>(value4, 60, 0u);
            done132:;
                if (!(load<F64>(value4, 0) != 1.0)) goto branch146;
                value4 = load<U32>(value4, 64);
            } while (value4);
        branch146:;
            word0 = 1u;
        done129:;
            if (!word0) {
                value9 = 0u;
                goto done2;
            }
            value5 = load<U32>(value5, 156);
        } while (value5);
        value9 = 1u;
        arg1 = load<U32>(arg1, 220);
    } while (arg1);
done2:;
    clientmem::popframe(frame, 32);
    return value9;
}

// 原函式 1855
U32 indirect1855(U32 arg1, F64 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2, word4, word3;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, decimal3;
    F64 decimal1;
    F64 rootvalue;
    F32 value12 = 0, value13 = 0, real2, real1;
    frame = clientmem::pushframe(528);
    word0 = frame + 512u;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560540u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    word0 = frame + 496u;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560420u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    store<U64>(frame, 472, load<U64>(frame, 520));
    decimal1 = load<F64>(frame, 520);
    store<F64>(frame, 488, (decimal1 - load<F64>(frame, 496)));
    store<U64>(frame, 464, load<U64>(frame, 512));
    decimal1 = load<F64>(frame, 512);
    store<F64>(frame, 480, (decimal1 + load<F64>(frame, 504)));
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    frame = fillmemory(frame, 0u, 448u);
    store<U8>(frame, 454, 0u);
    store<U16>(frame, 455, 256u);
    store<U32>(frame, 448, 0u);
    word0 = load<U32>(arg3, 164);
    real1 = load<F32>(arg3, 184);
    word2 = frame + 464u;
    word3 = frame;
    word4 = (load<U32>(arg3, 196) << 2) + 4560440u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    arg3 = load<U8>(frame, 454);
    if (!arg3) goto done2;
    arg1 = 0u;
    value5 = 1u;
    value10 = load<F64>(frame, 512);
    value8 = load<F64>(frame, 0);
    value11 = value10 - value8;
    word0 = __builtin_fabs(value11) < 7.62939453125e-06;
    arg2 = load<F64>(frame, 520);
    value9 = load<F64>(frame, 8);
    value7 = arg2 - value9;
    decimal1 = value7;
    if (word0 & U32(__builtin_fabs(decimal1) < 7.62939453125e-06)) goto done2;
repeat3:;
    rootvalue = __builtin_sqrt(((value11 * value11) + (value7 * value7)));
    value7 = U32(value8 < value10) ? value8 : value10;
    value7 = U32(arg2 < value7) ? arg2 : value7;
    value7 = -(U32(value7 > value9) ? value9 : value7);
    value8 = U32(value8 > value10) ? value8 : value10;
    value8 = U32(arg2 > value8) ? arg2 : value8;
    value9 = U32(value8 < value9) ? value9 : value8;
    value9 = U32(value7 > value9) ? value7 : value9;
    value12 = F32((rootvalue + value9));
    value13 = F32(value9);
    word0 = __builtin_fabsf(value13) <= 6.103515625e-05f;
    if (word0 & U32(__builtin_fabsf(value12) <= 6.103515625e-05f)) goto done2;
    value4 = __builtin_bit_cast(U32, value13);
    value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    word0 = value6;
    value4 = __builtin_bit_cast(U32, value12);
    value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    if (U32(S32(word0) < S32((value4 + 256u))) & U32(S32(value4) < S32((value6 + 256u)))) goto done2;
    ++arg1;
    value5 = U32(arg1 < arg3);
    if (arg1 == arg3) goto done2;
    value4 = frame + (arg1 << 4);
    value9 = load<F64>(value4, 8);
    value7 = arg2 - value9;
    value8 = load<F64>(value4, 0);
    value11 = value10 - value8;
    if (!U32(__builtin_fabs(value11) < 7.62939453125e-06)) goto repeat3;
    if (!U32(__builtin_fabs(value7) < 7.62939453125e-06)) goto repeat3;
done2:;
    clientmem::popframe(frame, 528);
    return value5;
}

// 原函式 1857
U32 indirect1857(U32 arg1, F64 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, word0, word1;
    U32 word2, word4;
    F64 decimal3;
    F32 real2;
    frame = clientmem::pushframe(16);
    value6 = arg1 + 96u;
    value5 = arg1;
repeat3:;
    value4 = load<U32>(value5, 20);
    if (value5 != value4) {
        do {
            if (load<F64>(value4, 0) != arg2) goto done6;
            word0 = load<U32>(value4, 16);
            if (load<U32>(word0, 32) != arg1) goto done6;
            word0 = 1u;
            goto done2;
        done6:;
            value4 = load<U32>(value4, 20);
            word0 = value4;
        } while (word0 != value5);
    }
    if (value5 != value6) {
        value5 = load<U32>(value5, 64);
        goto repeat3;
    }
    word0 = load<U32>(arg1, 152);
    store<U8>(load<U32>(word0, 0), 16u, 0u);
    word0 = 0u;
    if (!U32(((0.0 - arg2) * (1.0 - arg2)) <= 0.0)) goto done2;
    value4 = frame + 8u;
    word0 = value4;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560520u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    value6 = indirect867(arg1, arg2, value4);
    word1 = load<U8>(arg4, 0);
    word2 = load<U32>(arg1, 152);
    word2 = load<U32>(word2, 0);
    store<U8>(arg4, 0, (word1 | U32(load<U8>(word2, 16))));
    if (!value6) goto done8;
    word0 = frame + 8u;
    word1 = load<U32>(arg1, 164);
    real2 = load<F32>(arg1, 184);
    decimal3 = arg2;
    word4 = (load<U32>(arg1, 196) << 2) + 4560520u;
    word4 = load<U32>(word4, 0);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    store<U64>(value6, 8, load<U64>(frame, 8));
    value5 = load<U32>(value6, 20);
    if (value5 == arg3) goto done8;
    do {
        arg1 = load<U32>(value5, 20);
        if (!(value6 != arg1)) goto branch10;
        value5 = arg1;
        word0 = value5;
    } while (word0 != arg3);
    goto done8;
branch10:;
    word1 = load<U32>(value6, 16);
    word0 = recordwriters1160(arg3, word1);
    arg1 = load<U32>(arg3, 20);
    store<U32>(arg3, 20, value6);
    store<U32>(value5, 20, arg1);
    word0 = load<U32>(arg3, 32);
    word0 = load<U32>(word0, 152);
    word0 = load<U32>(word0, 0);
    arg1 = load<U32>(word0, 4);
    word0 = load<U32>(arg1, 0);
    if (!(word0 | load<U32>(arg1, 4))) goto done8;
    arg4 = arg1 + 4u;
    value4 = arg3;
    do {
        if (load<U8>(value4, 26)) {
            recordwriters934(arg1, value4);
            recordwriters934(arg4, value4);
        }
        value4 = load<U32>(value4, 20);
        word0 = value4;
    } while (word0 != arg3);
    value4 = load<U32>(arg1, 0);
    if (value4) {
        do {
            arg3 = load<U32>(value4, 0);
            word0 = load<U32>(value4, 4);
            if (load<U8>(word0, 24)) {
                store<U32>(arg1, 0, arg3);
                word0 = arg1;
                goto done15;
            }
            word0 = value4;
        done15:;
            arg1 = word0;
            value4 = arg3;
        } while (value4);
    }
    value4 = load<U32>(arg4, 0);
    if (!value4) goto done8;
    do {
        arg1 = load<U32>(value4, 0);
        word0 = load<U32>(value4, 4);
        if (load<U8>(word0, 24)) {
            store<U32>(arg4, 0, arg1);
            word0 = arg4;
            goto done17;
        }
        word0 = value4;
    done17:;
        arg4 = word0;
        value4 = arg1;
    } while (value4);
done8:;
    word0 = value6 != 0u;
done2:;
    value4 = word0;
    clientmem::popframe(frame, 16);
    return value4;
}

// 原函式 1867
U32 indirect1867(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3, word4;
    F64 value8 = 0, value9 = 0, value10 = 0, decimal1, decimal2, decimal0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, real1;
    frame = clientmem::pushframe(960);
    value4 = load<U32>(arg1, 208);
    value11 = load<F32>(value4, 12);
    value5 = load<U32>(value4, 32);
    value7 = load<U32>(value5, 196);
    value12 = load<F32>(value4, 8);
    value4 = load<U32>(arg1, 212);
    value13 = load<F32>(value4, 8);
    value8 = F64(((value12 + value13) * 0.5f));
    store<F64>(frame, 928, value8);
    value14 = load<F32>(value4, 12);
    value9 = F64(((value11 + value14) * 0.5f));
    store<F64>(frame, 936, value9);
    store<F64>(frame, 952, (value9 - (F64((value13 - value12)))));
    store<F64>(frame, 944, (value8 + (F64((value14 - value11)))));
    value4 = 0u;
    store<U16>(frame, 916, 0u);
    store<U8>(frame, 921, 0u);
    value6 = frame + 464u;
    word0 = fillmemory(value6, 0u, 448u);
    store<U8>(frame, 918, 0u);
    store<U16>(frame, 919, 256u);
    store<U32>(frame, 912, 0u);
    word0 = load<U32>(value5, 164);
    real1 = load<F32>(value5, 184);
    word2 = frame + 928u;
    word3 = value6;
    word4 = load<U32>(((value7 << 2) + 4560136u), 0u);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    word1 = load<U32>(arg1, 208);
    decimal1 = load<F64>(word1, 0);
    word2 = load<U32>(arg1, 212);
    decimal2 = load<F64>(word2, 0);
    value8 = F64(value12);
    value9 = F64(value11);
    value7 = recordreaders1874(value6, decimal1, decimal2, value8, value9);
    if (S32(value7) < 0) goto done2;
    word0 = load<U32>(arg2, 208);
    value5 = load<U32>(word0, 32);
    value6 = load<U32>(value5, 196);
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    arg1 = fillmemory(frame, 0u, 448u);
    store<U8>(arg1, 454, 0u);
    store<U16>(arg1, 455, 256u);
    store<U32>(arg1, 448, 0u);
    word0 = load<U32>(value5, 164);
    real1 = load<F32>(value5, 184);
    word2 = arg1 + 928u;
    word3 = arg1;
    word4 = load<U32>(((value6 << 2) + 4560136u), 0u);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    word1 = load<U32>(arg2, 208);
    decimal1 = load<F64>(word1, 0);
    word2 = load<U32>(arg2, 212);
    decimal2 = load<F64>(word2, 0);
    arg2 = recordreaders1874(arg1, decimal1, decimal2, value8, value9);
    if (S32(arg2) < 0) goto done2;
    value5 = (arg1 + 464u) + (value7 << 4);
    decimal0 = load<F64>(value5, 8) - value9;
    arg1 = arg1 + (arg2 << 4);
    value10 = decimal0 * (load<F64>(arg1, 0) - value8);
    value11 = F32(value10);
    decimal0 = load<F64>(value5, 0) - value8;
    value8 = decimal0 * (load<F64>(arg1, 8) - value9);
    value12 = F32(value8);
    word0 = __builtin_fabsf(value12) <= 9.5367431640625e-07f;
    if (word0 & U32(__builtin_fabsf(value11) <= 9.5367431640625e-07f)) goto done2;
    arg1 = __builtin_bit_cast(U32, value12);
    arg2 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    word0 = arg2;
    arg1 = __builtin_bit_cast(U32, value11);
    arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    if (U32(S32(word0) < S32((arg1 + 16u))) & U32(S32(arg1) < S32((arg2 + 16u)))) goto done2;
    value8 = value8 - value10;
    if (value8 == 0.0) goto done2;
    store<U8>(arg3, 0, U32(value8 < 0.0));
    value4 = 1u;
done2:;
    clientmem::popframe(frame, 960);
    return value4;
}

// 原函式 1869
U32 indirect1869(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2, word3;
    U32 word4;
    F64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F64 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, decimal1;
    F64 decimal3;
    F32 real1, real2;
    frame = clientmem::pushframe(512);
    word0 = load<U32>(arg1, 208);
    value7 = load<U32>(word0, 32);
    value5 = load<U32>(value7, 196);
    value4 = load<U32>(arg1, 212);
    store<F64>(frame, 480, F64(load<F32>(value4, 8)));
    store<F64>(frame, 488, F64(load<F32>(value4, 12)));
    store<U64>(frame, 504, load<U64>(frame, 488));
    store<U64>(frame, 496, load<U64>(frame, 480));
    word0 = frame + 464u;
    word1 = load<U32>(value7, 164);
    real2 = load<F32>(value7, 184);
    decimal3 = load<F64>(value4, 0);
    word4 = load<U32>(((value5 << 2) + 4560156u), 0u);
    reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
    decimal1 = load<F64>(frame, 504);
    store<F64>(frame, 504, (decimal1 - load<F64>(frame, 464)));
    decimal1 = load<F64>(frame, 472);
    store<F64>(frame, 496, (decimal1 + load<F64>(frame, 496)));
    value5 = 0u;
    store<U16>(frame, 452, 0u);
    store<U8>(frame, 457, 0u);
    value4 = fillmemory(frame, 0u, 448u);
    store<U8>(value4, 454, 0u);
    store<U16>(value4, 455, 256u);
    store<U32>(value4, 448, 0u);
    word0 = load<U32>(arg2, 208);
    frame = load<U32>(word0, 32);
    word0 = load<U32>(frame, 164);
    real1 = load<F32>(frame, 184);
    word2 = value4 + 480u;
    word3 = value4;
    value6 = load<U32>(frame, 196);
    word4 = load<U32>(((value6 << 2) + 4560136u), 0u);
    reinterpret_cast<void(*)(U32, F32, U32, U32)>(word4)(word0, real1, word2, word3);
    value8 = load<U8>(value4, 454);
    if (!value8) goto done2;
    word0 = load<U32>(arg2, 212);
    value13 = load<F64>(word0, 0);
    word0 = load<U32>(arg2, 208);
    value12 = load<F64>(word0, 0);
    value5 = value4 + 240u;
    frame = 0u;
    value7 = 4294967295u;
    value14 = 3.4028234663852886e+38;
    value20 = load<F64>(value4, 488);
    value21 = load<F64>(value4, 480);
    do {
        value11 = load<F64>((value5 + (frame << 3)), 0u);
        decimal1 = value11;
        if (!U32(((value12 - decimal1) * (value13 - value11)) <= 0.0)) goto done4;
        value9 = value4 + (frame << 4);
        value11 = value21 - load<F64>(value9, 0);
        decimal1 = value11 * value11;
        value11 = value20 - load<F64>(value9, 8);
        value11 = decimal1 + (value11 * value11);
        decimal1 = value11;
        if (!U32(value14 > decimal1)) goto done4;
        value14 = value11;
        value7 = frame;
    done4:;
        ++frame;
        word0 = frame;
    } while (word0 != value8);
    value5 = 0u;
    if (S32(value7) < 0) goto done2;
    if (value14 == 0.0) goto done2;
    value11 = (-__builtin_inf());
    value12 = (-__builtin_inf());
    value9 = value6 + 1u;
    frame = S32(value9) >> (2 & 31);
    word0 = frame;
    if (S32(word0) <= S32(value6)) {
        value8 = arg2 + 64u;
        arg2 = value9 - frame;
        value9 = arg2 & 1u;
        if (frame == value6) {
            value13 = __builtin_inf();
            arg2 = 0u;
            value12 = __builtin_inf();
            value15 = (-__builtin_inf());
            goto done6;
        }
        arg2 = arg2 & 4294967294u;
        value13 = __builtin_inf();
        frame = 0u;
        value12 = __builtin_inf();
        value15 = (-__builtin_inf());
        do {
            value6 = frame << 4;
            value10 = value8 + (value6 | 16u);
            value16 = load<F64>(value10, 8);
            value6 = value6 + value8;
            value17 = load<F64>(value6, 8);
            value15 = U32(value15 < value17) ? value17 : value15;
            value15 = U32(value15 < value16) ? value16 : value15;
            value18 = load<F64>(value10, 0);
            value19 = load<F64>(value6, 0);
            value11 = U32(value11 < value19) ? value19 : value11;
            value11 = U32(value11 < value18) ? value18 : value11;
            value12 = U32(value12 > value17) ? value17 : value12;
            value12 = U32(value12 > value16) ? value16 : value12;
            value13 = U32(value13 > value19) ? value19 : value13;
            value13 = U32(value13 > value18) ? value18 : value13;
            frame = frame + 2u;
            word0 = frame;
        } while (word0 != arg2);
    done6:;
        if (value9) {
            arg2 = value8 + (arg2 << 4);
            value16 = load<F64>(arg2, 8);
            value15 = U32(value15 < value16) ? value16 : value15;
            value17 = load<F64>(arg2, 0);
            value11 = U32(value11 < value17) ? value17 : value11;
            value12 = U32(value12 > value16) ? value16 : value12;
            value13 = U32(value13 > value17) ? value17 : value13;
        }
        value12 = value15 - value12;
        value11 = value11 - value13;
    }
    word0 = !U32((value14 / (U32(value11 < value12) ? value12 : value11)) >= 5e-12);
    if (word0) goto done2;
    arg2 = value4 + (value7 << 4);
    decimal1 = load<F64>(arg2, 8);
    arg1 = load<U32>(arg1, 208);
    value14 = F64(load<F32>(arg1, 12));
    value11 = F64(load<F32>(arg1, 8));
    value13 = (decimal1 - value14) * (value21 - value11);
    value14 = (load<F64>(arg2, 0) - value11) * (value20 - value14);
    value11 = value13 - value14;
    arg1 = __builtin_bit_cast(U32, F32(value14));
    arg2 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    arg1 = __builtin_bit_cast(U32, F32(value13));
    arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    value14 = U32(S32(arg1) < S32((arg2 + 16u))) ? (U32(S32(arg2) < S32((arg1 + 16u))) ? 0.0 : value11) : value11;
    if (value14 == 0.0) goto done2;
    store<U8>(arg3, 0, U32(value14 < 0.0));
    value5 = 1u;
done2:;
    clientmem::popframe(value4, 512);
    return value5;
}

// 原函式 1878
U32 indirect1878(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word1;
    frame = clientmem::pushframe(2272);
    store<U32>(frame, 2200, 4560892u);
    store<U64>((frame + 2216u), 0u, load<U64>(arg2, 8));
    store<U64>((frame + 2224u), 0u, load<U64>(arg2, 16));
    store<U64>((frame + 2232u), 0u, load<U64>(arg2, 24));
    store<U64>((frame + 2240u), 0u, load<U64>(arg2, 32));
    store<U64>((frame + 2248u), 0u, load<U64>(arg2, 40));
    store<U64>((frame + 2256u), 0u, load<U64>(arg2, 48));
    store<U64>((frame + 2264u), 0u, load<U64>(arg2, 56));
    store<U64>(frame, 2208, load<U64>(arg2, 0));
    store<U32>(frame, 2136, 4560796u);
    store<U64>((frame + 2152u), 0u, load<U64>(arg3, 8));
    store<U64>((frame + 2160u), 0u, load<U64>(arg3, 16));
    store<U64>((frame + 2168u), 0u, load<U64>(arg3, 24));
    store<U64>((frame + 2176u), 0u, load<U64>(arg3, 32));
    store<U64>((frame + 2184u), 0u, load<U64>(arg3, 40));
    store<U64>((frame + 2192u), 0u, load<U64>(arg3, 48));
    store<U64>(frame, 2144, load<U64>(arg3, 0));
    arg3 = indirect696((frame + 1072u), (frame + 2200u));
    arg2 = indirect696((frame + 8u), (frame + 2136u));
    browserhooks938(arg3, arg2, arg1);
    arg1 = U32(load<U8>(arg1, 454));
    arg2 = load<U32>((arg2 + 1028u), 0u);
    if (arg2) {
        do {
            value4 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value5 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value5 - value4;
        } while (value5);
    }
    arg2 = load<U32>((arg3 + 1028u), 0u);
    if (arg2) {
        do {
            arg3 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value4 - arg3;
        } while (value4);
    }
    clientmem::popframe(frame, 2272);
    return arg1;
}

// 原函式 1879
U32 indirect1879(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word1;
    frame = clientmem::pushframe(2256);
    store<U32>(frame, 2184, 4560892u);
    store<U64>((frame + 2200u), 0u, load<U64>(arg2, 8));
    store<U64>((frame + 2208u), 0u, load<U64>(arg2, 16));
    store<U64>((frame + 2216u), 0u, load<U64>(arg2, 24));
    store<U64>((frame + 2224u), 0u, load<U64>(arg2, 32));
    store<U64>((frame + 2232u), 0u, load<U64>(arg2, 40));
    store<U64>((frame + 2240u), 0u, load<U64>(arg2, 48));
    store<U64>((frame + 2248u), 0u, load<U64>(arg2, 56));
    store<U64>(frame, 2192, load<U64>(arg2, 0));
    store<U32>(frame, 2128, 4560700u);
    store<U64>((frame + 2144u), 0u, load<U64>(arg3, 8));
    store<U64>((frame + 2152u), 0u, load<U64>(arg3, 16));
    store<U64>((frame + 2160u), 0u, load<U64>(arg3, 24));
    store<U64>((frame + 2168u), 0u, load<U64>(arg3, 32));
    store<U64>((frame + 2176u), 0u, load<U64>(arg3, 40));
    store<U64>(frame, 2136, load<U64>(arg3, 0));
    arg3 = indirect696((frame + 1064u), (frame + 2184u));
    arg2 = indirect696(frame, (frame + 2128u));
    browserhooks938(arg3, arg2, arg1);
    arg1 = U32(load<U8>(arg1, 454));
    arg2 = load<U32>((arg2 + 1028u), 0u);
    if (arg2) {
        do {
            value4 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value5 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value5 - value4;
        } while (value5);
    }
    arg2 = load<U32>((arg3 + 1028u), 0u);
    if (arg2) {
        do {
            arg3 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value4 - arg3;
        } while (value4);
    }
    clientmem::popframe(frame, 2256);
    return arg1;
}

// 原函式 1881
U32 indirect1881(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, word1;
    frame = clientmem::pushframe(2256);
    store<U32>(frame, 2192, 4560796u);
    store<U64>((frame + 2208u), 0u, load<U64>(arg2, 8));
    store<U64>((frame + 2216u), 0u, load<U64>(arg2, 16));
    store<U64>((frame + 2224u), 0u, load<U64>(arg2, 24));
    store<U64>((frame + 2232u), 0u, load<U64>(arg2, 32));
    store<U64>((frame + 2240u), 0u, load<U64>(arg2, 40));
    store<U64>((frame + 2248u), 0u, load<U64>(arg2, 48));
    store<U64>(frame, 2200, load<U64>(arg2, 0));
    store<U32>(frame, 2136, 4560700u);
    store<U64>((frame + 2152u), 0u, load<U64>(arg3, 8));
    store<U64>((frame + 2160u), 0u, load<U64>(arg3, 16));
    store<U64>((frame + 2168u), 0u, load<U64>(arg3, 24));
    store<U64>((frame + 2176u), 0u, load<U64>(arg3, 32));
    store<U64>((frame + 2184u), 0u, load<U64>(arg3, 40));
    store<U64>(frame, 2144, load<U64>(arg3, 0));
    arg3 = indirect696((frame + 1072u), (frame + 2192u));
    arg2 = indirect696((frame + 8u), (frame + 2136u));
    browserhooks938(arg3, arg2, arg1);
    arg1 = U32(load<U8>(arg1, 454));
    arg2 = load<U32>((arg2 + 1028u), 0u);
    if (arg2) {
        do {
            value4 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value5 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value5 - value4;
        } while (value5);
    }
    arg2 = load<U32>((arg3 + 1028u), 0u);
    if (arg2) {
        do {
            arg3 = U32(load<U8>((arg2 - 1u), 0u));
            word1 = load<U32>((arg2 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
            arg2 = value4 - arg3;
        } while (value4);
    }
    clientmem::popframe(frame, 2256);
    return arg1;
}

// 原函式 1893
U32 indirect1893(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    U32 word0, word1, word4;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, real0, real1, real2;
    F64 value35 = 0, value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0;
    F64 value41 = 0, value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0;
    F64 value47 = 0, value48 = 0, value49 = 0, decimal1, decimal2, decimal3;
    frame = clientmem::pushframe(2864);
    if (arg1 == arg2) goto done3;
    value32 = load<F32>(arg2, 228);
    value31 = __builtin_fabsf(value32);
    value30 = load<F32>(arg1, 236);
    value28 = __builtin_fabsf(value30);
    real0 = value28;
    if (!U32(real0 <= 9.5367431640625e-07f)) goto done5;
    if (!U32(value31 <= 9.5367431640625e-07f)) goto done5;
    if (!(!U32((value32 + -1.9073486328125e-06f) >= value30))) {
        goto done2;
    done5:;
        value4 = __builtin_bit_cast(U32, value32);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) - 16u;
        value4 = __builtin_bit_cast(U32, value30);
        if (S32(word0) >= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
    }
    value29 = load<F32>(arg2, 232);
    value27 = load<F32>(arg1, 224);
    real0 = value27;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done7;
    if (!U32(__builtin_fabsf(value29) <= 9.5367431640625e-07f)) goto done7;
    value7 = 1u;
    if (!((value29 + 1.9073486328125e-06f) > value27)) {
        goto done2;
    done7:;
        value7 = 1u;
        value4 = __builtin_bit_cast(U32, value29);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value27);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
    }
    value29 = load<F32>(arg1, 232);
    value27 = load<F32>(arg2, 224);
    real0 = value27;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done9;
    if (!U32(__builtin_fabsf(value29) <= 9.5367431640625e-07f)) goto done9;
    if (!((value29 + 1.9073486328125e-06f) > value27)) {
        goto done2;
    done9:;
        value4 = __builtin_bit_cast(U32, value29);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value27);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
    }
    value29 = load<F32>(arg2, 236);
    value27 = load<F32>(arg1, 228);
    real0 = value27;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done11;
    if (!U32(__builtin_fabsf(value29) <= 9.5367431640625e-07f)) goto done11;
    if (!((value29 + 1.9073486328125e-06f) > value27)) {
        goto done2;
    done11:;
        value4 = __builtin_bit_cast(U32, value29);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value27);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
    }
    if (!U32(value31 <= 9.5367431640625e-07f)) goto done12;
    if (!U32(value28 <= 9.5367431640625e-07f)) goto done12;
    if ((value30 + 1.9073486328125e-06f) > value32) goto done3;
    goto done2;
done12:;
    value4 = __builtin_bit_cast(U32, value30);
    word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
    value4 = __builtin_bit_cast(U32, value32);
    if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done2;
done3:;
    value23 = arg2 + 8u;
    value8 = arg1 + 8u;
    value24 = (frame + 64u) | 1u;
    value25 = (frame + 2720u) | 1u;
    value11 = frame + 2728u;
    value12 = frame + 2800u;
    value20 = frame + 608u;
    value16 = frame + 1672u;
    value21 = frame + 368u;
repeat13:;
    value5 = value23;
    if (arg1 == arg2) {
        value5 = load<U32>(value8, 156);
        if (!value5) goto done14;
    }
repeat16:;
    value27 = load<F32>(value5, 176);
    value28 = load<F32>(value8, 168);
    real0 = value28;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done19;
    if (!U32(__builtin_fabsf(value27) <= 9.5367431640625e-07f)) goto done19;
    if (!((value27 + 1.9073486328125e-06f) > value28)) {
        goto done17;
    done19:;
        value4 = __builtin_bit_cast(U32, value27);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value28);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done17;
    }
    value27 = load<F32>(value8, 176);
    value28 = load<F32>(value5, 168);
    real0 = value28;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done21;
    if (!U32(__builtin_fabsf(value27) <= 9.5367431640625e-07f)) goto done21;
    if (!((value27 + 1.9073486328125e-06f) > value28)) {
        goto done17;
    done21:;
        value4 = __builtin_bit_cast(U32, value27);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value28);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done17;
    }
    value27 = load<F32>(value5, 180);
    value28 = load<F32>(value8, 172);
    real0 = value28;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done23;
    if (!U32(__builtin_fabsf(value27) <= 9.5367431640625e-07f)) goto done23;
    if (!((value27 + 1.9073486328125e-06f) > value28)) {
        goto done17;
    done23:;
        value4 = __builtin_bit_cast(U32, value27);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value28);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done17;
    }
    value27 = load<F32>(value8, 180);
    value28 = load<F32>(value5, 172);
    real0 = value28;
    if (!U32(__builtin_fabsf(real0) <= 9.5367431640625e-07f)) goto done25;
    if (!U32(__builtin_fabsf(value27) <= 9.5367431640625e-07f)) goto done25;
    if (!((value27 + 1.9073486328125e-06f) > value28)) {
        goto done17;
    done25:;
        value4 = __builtin_bit_cast(U32, value27);
        word0 = U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4) + 16u;
        value4 = __builtin_bit_cast(U32, value28);
        if (S32(word0) <= S32(U32(U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4))) goto done17;
    }
    store<U16>(frame, 580, 0u);
    store<U8>(frame, 585, 0u);
    word0 = fillmemory((frame + 128u), 0u, 448u);
    store<U8>(frame, 582, 0u);
    store<U16>(frame, 583, 256u);
    store<U32>(frame, 576, 0u);
    value7 = load<U32>(value8, 196);
    if (value7 == 1u) {
        real0 = load<F32>(value8, 172);
        if (real0 == load<F32>(value8, 180)) goto done33;
        real0 = load<F32>(value8, 168);
        word0 = real0 != load<F32>(value8, 176);
        goto done34;
    }
    word0 = value7;
done34:;
    switch ((word0 + 1u)) {
        case 0: goto done33;
        case 1: goto done32;
        case 2: goto done31;
        case 3: goto done30;
        case 4: goto done29;
        case 5: goto done28;
        default: goto done17;
    }
done33:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        real0 = load<F32>(value5, 172);
        if (real0 == load<F32>(value5, 180)) goto done38;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done39;
    }
    word0 = value7;
done39:;
    switch ((word0 + 1u)) {
        case 0: goto done38;
        case 1: goto done38;
        case 2: goto done38;
        case 3: goto done37;
        case 4: goto done36;
        case 5: goto done35;
        default: goto done17;
    }
done38:;
    value29 = load<F32>(value8, 176);
    value31 = load<F32>(value8, 172);
    value30 = load<F32>(value8, 168);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1680, F64(value28));
    value9 = U32(recordwriters1892((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done37:;
    value29 = load<F32>(value8, 176);
    value31 = load<F32>(value8, 172);
    value30 = load<F32>(value8, 168);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1891((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done36:;
    value30 = load<F32>(value8, 176);
    value29 = load<F32>(value8, 172);
    value32 = load<F32>(value8, 168);
    word0 = load<U32>(value8, 164);
    value31 = load<F32>(word0, 0);
    value27 = load<F32>(value5, 184);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 1704, value27);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1890((frame + 128u), (frame + 1656u), F64(value32), F64(value30), F64(value29), U32(value31 != value32)));
    word0 = 1u;
    goto done26;
done35:;
    value29 = load<F32>(value8, 176);
    value31 = load<F32>(value8, 172);
    value30 = load<F32>(value8, 168);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value4, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value4, 24)));
    value28 = load<F32>(value4, 28);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 1712, F64(value28));
    value9 = U32(recordwriters1889((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done32:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        real0 = load<F32>(value5, 172);
        if (real0 == load<F32>(value5, 180)) goto done43;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done44;
    }
    word0 = value7;
done44:;
    switch ((word0 + 1u)) {
        case 0: goto done43;
        case 1: goto done43;
        case 2: goto done43;
        case 3: goto done42;
        case 4: goto done41;
        case 5: goto done40;
        default: goto done17;
    }
done43:;
    value29 = load<F32>(value8, 180);
    value31 = load<F32>(value8, 168);
    value30 = load<F32>(value8, 172);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1680, F64(value28));
    value9 = U32(recordwriters1888((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done42:;
    value29 = load<F32>(value8, 180);
    value31 = load<F32>(value8, 168);
    value30 = load<F32>(value8, 172);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1887((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done41:;
    value30 = load<F32>(value8, 180);
    value29 = load<F32>(value8, 168);
    value32 = load<F32>(value8, 172);
    word0 = load<U32>(value8, 164);
    value31 = load<F32>(word0, 4);
    value27 = load<F32>(value5, 184);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 1704, value27);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1886((frame + 128u), (frame + 1656u), F64(value32), F64(value30), F64(value29), U32(value31 != value32)));
    word0 = 1u;
    goto done26;
done40:;
    value29 = load<F32>(value8, 180);
    value31 = load<F32>(value8, 168);
    value30 = load<F32>(value8, 172);
    word0 = load<U32>(value8, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value4, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value4, 24)));
    value28 = load<F32>(value4, 28);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 1712, F64(value28));
    value9 = U32(recordwriters1885((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    word0 = 1u;
    goto done26;
done31:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        value32 = load<F32>(value5, 172);
        real0 = value32;
        if (real0 == load<F32>(value5, 180)) goto done50;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done52;
    }
    word0 = value7;
done52:;
    switch ((word0 + 1u)) {
        case 0: goto done51;
        case 1: goto done49;
        case 2: goto done48;
        case 3: goto done47;
        case 4: goto done46;
        case 5: goto done45;
        default: goto done17;
    }
done51:;
    value32 = load<F32>(value5, 172);
done50:;
    value31 = load<F32>(value5, 176);
    value29 = load<F32>(value5, 168);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1680, F64(value28));
    value9 = U32(recordwriters1892((frame + 128u), (frame + 1656u), F64(value29), F64(value31), F64(value32), U32(value27 != value29)));
    goto done27;
done49:;
    value29 = load<F32>(value5, 180);
    value31 = load<F32>(value5, 168);
    value30 = load<F32>(value5, 172);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1680, F64(value28));
    value9 = U32(recordwriters1888((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    goto done27;
done48:;
    value6 = load<U32>(value5, 164);
    value4 = load<U32>(value8, 164);
    value32 = load<F32>(value4, 0);
    value40 = F64(value32);
    store<F64>(frame, 1656, value40);
    value30 = load<F32>(value4, 4);
    value36 = F64(value30);
    store<F64>(frame, 1664, value36);
    value29 = load<F32>(value4, 8);
    value41 = F64(value29);
    store<F64>(frame, 1672, value41);
    value31 = load<F32>(value4, 12);
    value38 = F64(value31);
    store<F64>(frame, 1680, value38);
    value27 = load<F32>(value6, 0);
    value43 = F64(value27);
    store<F64>(frame, 592, value43);
    value28 = load<F32>(value6, 4);
    value44 = F64(value28);
    store<F64>(frame, 600, value44);
    value34 = load<F32>(value6, 8);
    value45 = F64(value34);
    store<F64>(frame, 608, value45);
    value33 = load<F32>(value6, 12);
    store<U8>(frame, 583, 3u);
    value46 = F64(value33);
    store<F64>(frame, 616, value46);
    value35 = 0.0;
    value6 = U32(value27 == value32) & U32(value28 == value30);
    if (!value6) {
        if (value32 != value34) goto done53;
        value35 = 1.0;
        if (value30 != value33) goto done53;
    }
    word0 = recordwriters433((frame + 128u), 0.0, value35, (frame + 1656u));
done53:;
    value35 = 0.0;
    value4 = U32(value27 == value29) & U32(value28 == value31);
    if (!value4) {
        if (value29 != value34) goto done55;
        value35 = 1.0;
        if (value31 != value33) goto done55;
    }
    word0 = recordwriters433((frame + 128u), 1.0, value35, value16);
done55:;
    if (value4 | value6) {
        word0 = recordwriters433((frame + 128u), (value6 ? 0.0 : 1.0), 0.0, (frame + 592u));
    }
    if (value32 == value34) {
        value35 = 0.0;
        if (value30 == value33) goto done59;
    }
    if (value29 != value34) goto done58;
    value35 = 1.0;
    if (value31 != value33) goto done58;
done59:;
    word0 = recordwriters433((frame + 128u), value35, 1.0, value20);
done58:;
    value47 = value38 - value36;
    value35 = value45 - value43;
    value48 = value47 * value35;
    value27 = F32(value48);
    value49 = value41 - value40;
    value42 = value46 - value44;
    value37 = value49 * value42;
    value31 = F32(value37);
    word0 = frame + 128u;
    value10 = load<U8>(frame, 584);
    if (!value10) goto done63;
    value7 = 0u;
    value28 = (value31 - value31) * value27;
    real1 = value28;
    if (real1 != value28) goto done62;
    if (!U32(__builtin_fabsf(value31) <= 9.5367431640625e-07f)) goto done63;
    if (__builtin_fabsf(value27) <= 9.5367431640625e-07f) goto done62;
done63:;
    value4 = __builtin_bit_cast(U32, value31);
    value6 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    value4 = __builtin_bit_cast(U32, value27);
    value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    value7 = U32(S32(value6) >= S32((value4 + 16u))) | U32(S32(value4) >= S32((value6 + 16u)));
    if (!value7) goto done64;
    if (load<U8>(frame, 582)) goto done64;
    value7 = 1u;
    value39 = value36 - value44;
    decimal2 = value39 * value35;
    value35 = value40 - value43;
    value42 = decimal2 - (value35 * value42);
    decimal1 = 0.0 - value42;
    value37 = value37 - value48;
    if (!U32((decimal1 * (value37 - value42)) <= 0.0)) goto done64;
    value35 = (value39 * value49) - (value35 * value47);
    if (!U32(((0.0 - value35) * (value37 - value35)) <= 0.0)) goto done64;
    store<F64>(frame, 472, (value35 / value37));
    value37 = value42 / value37;
    store<F64>(frame, 368, value37);
    value39 = value36;
    decimal1 = value40;
    if (value37 == 0.0) goto done65;
    value39 = value38;
    decimal1 = value41;
    if (value37 == 1.0) goto done65;
    value35 = 1.0 - value37;
    value39 = (value35 * value36) + (value37 * value38);
    decimal1 = (value35 * value40) + (value37 * value41);
done65:;
    value35 = decimal1;
    store<U8>(frame, 582, 1u);
    store<F64>(frame, 136, value39);
    store<F64>(frame, 128, value35);
done64:;
    if (!value7) goto done62;
    word1 = 1u;
    if (!value10) goto done61;
done62:;
    store<U16>(frame, 2720, 0u);
    store<U16>(frame, 64, 0u);
    value4 = frame + 592u;
    value36 = recordwriters620(value4, value40, value36, (frame + 2720u));
    value6 = frame + 1656u;
    value39 = recordwriters620(value6, value43, value44, (frame + 64u));
    store<F64>(frame, 2792, value39);
    value38 = recordwriters620(value4, value41, value38, value25);
    value35 = recordwriters620(value6, value45, value46, value24);
    store<F64>(frame, 2800, value35);
    value4 = U32(U32(U32(value36 >= 0.0) + U32(value39 >= 0.0)) + U32(value38 >= 0.0)) + U32(value35 >= 0.0);
    switch (value4) {
        case 0: goto done66;
        case 1: goto done69;
        case 2: goto done70;
        default: goto done69;
    }
done70:;
    value10 = load<U8>(frame, 2720);
    if (!(value10 == U32(load<U8>(frame, 2721)))) {
        goto done67;
    done69:;
        value10 = U32(load<U8>(frame, 2720));
    }
    if (!(value10 & 255u)) goto done71;
    value10 = value36 > 0.5;
    if (!U32(load<U8>((value10 | (frame + 64u)), 0u))) goto done71;
    store<U8>(frame, 580, 1u);
    word1 = recordwriters433((frame + 128u), 0.0, (value10 ? 1.0 : 0.0), (frame + 1656u));
    value6 = (frame + 592u) + (value10 << 4);
    store<U64>(frame, 344, load<U64>(value6, 8));
    store<U64>(frame, 336, load<U64>(value6, 0));
    store<U64>(((frame + 2792u) + (value10 << 3)), 0u, 13830554455654793216ull);
    value4 = value4 - 2u;
    value36 = -1.0;
done71:;
    if (!load<U8>(frame, 2721)) goto done72;
    value10 = value38 > 0.5;
    if (!U32(load<U8>((value10 | (frame + 64u)), 0u))) goto done72;
    store<U8>(frame, 581, 1u);
    word1 = recordwriters433((frame + 128u), 1.0, (value10 ? 1.0 : 0.0), value16);
    value6 = (frame + 592u) + (value10 << 4);
    store<U64>(frame, 360, load<U64>(value6, 8));
    store<U64>(frame, 352, load<U64>(value6, 0));
    store<U64>(((frame + 2792u) + (value10 << 3)), 0u, 13830554455654793216ull);
    value4 = value4 - 2u;
    value38 = -1.0;
done72:;
    if (S32(value4) <= 0) goto done66;
done67:;
    if (value36 >= 0.0) {
        word1 = recordwriters433((frame + 128u), 0.0, value36, (frame + 1656u));
    }
    if (value38 >= 0.0) {
        word1 = recordwriters433((frame + 128u), 1.0, value38, value16);
    }
    value35 = load<F64>(frame, 2792);
    if (value35 >= 0.0) {
        word1 = recordwriters433((frame + 128u), value35, 0.0, (frame + 592u));
    }
    value35 = load<F64>(frame, 2800);
    if (!U32(value35 >= 0.0)) goto done66;
    word1 = recordwriters433((frame + 128u), value35, 1.0, value20);
done66:;
    word1 = value7;
done61:;
    recordwriters1389(word0, (word1 ^ 1u));
    value9 = U32(load<U8>(frame, 582));
    goto done27;
done47:;
    value4 = load<U32>(value8, 164);
    value6 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value6, 20)));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    store<F64>(frame, 616, F64(load<F32>(value4, 12)));
    value9 = recordwriters1884((frame + 128u), (frame + 1656u), (frame + 592u));
    word0 = 1u;
    goto done26;
done46:;
    value4 = load<U32>(value8, 164);
    value27 = load<F32>(value5, 184);
    value6 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    value28 = load<F32>(value6, 20);
    store<F32>(frame, 1704, value27);
    store<F64>(frame, 1696, F64(value28));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 616, F64(value28));
    value9 = recordwriters1883((frame + 128u), (frame + 1656u), (frame + 592u));
    word0 = 1u;
    goto done26;
done45:;
    value4 = load<U32>(value8, 164);
    value6 = load<U32>(value5, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value6, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value6, 24)));
    store<F64>(frame, 1712, F64(load<F32>(value6, 28)));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 616, F64(value28));
    value9 = recordwriters1882((frame + 128u), (frame + 1656u), (frame + 592u));
    word0 = 1u;
    goto done26;
done30:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        value32 = load<F32>(value5, 172);
        real0 = value32;
        if (real0 == load<F32>(value5, 180)) goto done81;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done83;
    }
    word0 = value7;
done83:;
    switch ((word0 + 1u)) {
        case 0: goto done82;
        case 1: goto done80;
        case 2: goto done79;
        case 3: goto done78;
        case 4: goto done77;
        case 5: goto done76;
        default: goto done17;
    }
done82:;
    value32 = load<F32>(value5, 172);
done81:;
    value31 = load<F32>(value5, 176);
    value29 = load<F32>(value5, 168);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1891((frame + 128u), (frame + 1656u), F64(value29), F64(value31), F64(value32), U32(value27 != value29)));
    goto done27;
done80:;
    value29 = load<F32>(value5, 180);
    value31 = load<F32>(value5, 168);
    value30 = load<F32>(value5, 172);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1887((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    goto done27;
done79:;
    value4 = load<U32>(value5, 164);
    value6 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value6, 20)));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    store<F64>(frame, 616, F64(load<F32>(value4, 12)));
    value9 = recordwriters1884((frame + 128u), (frame + 1656u), (frame + 592u));
    goto done27;
done78:;
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    store<U32>(frame, 2792, 4560700u);
    store<U64>(value12, 40, load<U64>(frame, 104));
    store<U64>(value12, 32, load<U64>(frame, 96));
    store<U64>(value12, 24, load<U64>(frame, 88));
    store<U64>(value12, 16, load<U64>(frame, 80));
    store<U64>(value12, 8, load<U64>(frame, 72));
    store<U64>(value12, 0, load<U64>(frame, 64));
    store<U32>(frame, 2720, 4560700u);
    store<U64>(value11, 40, load<U64>(frame, 40));
    store<U64>(value11, 32, load<U64>(frame, 32));
    store<U64>(value11, 24, load<U64>(frame, 24));
    store<U64>(value11, 16, load<U64>(frame, 16));
    store<U64>(value11, 8, load<U64>(frame, 8));
    store<U64>(value11, 0, load<U64>(frame, 0));
    word0 = indirect696((frame + 1656u), (frame + 2792u));
    browserhooks938(word0, (indirect696((frame + 592u), (frame + 2720u))), (frame + 128u));
    value9 = U32(load<U8>(frame, 582));
    value7 = load<U32>(frame, 1620);
    if (value7) {
        do {
            value6 = U32(load<U8>((value7 - 1u), 0u));
            word1 = load<U32>((value7 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
            value7 = value4 - value6;
        } while (value4);
    }
    value7 = load<U32>(frame, 2684);
    if (!value7) goto done27;
    do {
        value6 = U32(load<U8>((value7 - 1u), 0u));
        word1 = load<U32>((value7 - 5u), 0u);
        value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
        value7 = value4 - value6;
    } while (value4);
    goto done27;
done77:;
    value27 = load<F32>(value5, 184);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 48, value27);
    store<F64>(frame, 40, F64(value28));
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    value9 = indirect1881((frame + 128u), frame, (frame + 64u));
    word0 = 1u;
    goto done26;
done76:;
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    store<F64>(frame, 48, F64(load<F32>(value4, 24)));
    store<F64>(frame, 56, F64(load<F32>(value4, 28)));
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    value9 = indirect1879((frame + 128u), frame, (frame + 64u));
    word0 = 1u;
    goto done26;
done29:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        value32 = load<F32>(value5, 172);
        real0 = value32;
        if (real0 == load<F32>(value5, 180)) goto done92;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done94;
    }
    word0 = value7;
done94:;
    switch ((word0 + 1u)) {
        case 0: goto done93;
        case 1: goto done91;
        case 2: goto done90;
        case 3: goto done89;
        case 4: goto done88;
        case 5: goto done87;
        default: goto done17;
    }
done93:;
    value32 = load<F32>(value5, 172);
done92:;
    value29 = load<F32>(value5, 176);
    value30 = load<F32>(value5, 168);
    word0 = load<U32>(value5, 164);
    value31 = load<F32>(word0, 0);
    value27 = load<F32>(value8, 184);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 1704, value27);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1890((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value32), U32(value30 != value31)));
    goto done27;
done91:;
    value30 = load<F32>(value5, 180);
    value29 = load<F32>(value5, 168);
    value32 = load<F32>(value5, 172);
    word0 = load<U32>(value5, 164);
    value31 = load<F32>(word0, 4);
    value27 = load<F32>(value8, 184);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 1704, value27);
    store<U8>(frame, 583, 2u);
    store<F64>(frame, 1696, F64(value28));
    value9 = U32(recordwriters1886((frame + 128u), (frame + 1656u), F64(value32), F64(value30), F64(value29), U32(value31 != value32)));
    goto done27;
done90:;
    value4 = load<U32>(value5, 164);
    value27 = load<F32>(value8, 184);
    value6 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    value28 = load<F32>(value6, 20);
    store<F32>(frame, 1704, value27);
    store<F64>(frame, 1696, F64(value28));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 616, F64(value28));
    value9 = recordwriters1883((frame + 128u), (frame + 1656u), (frame + 592u));
    goto done27;
done89:;
    value27 = load<F32>(value8, 184);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 112, value27);
    store<F64>(frame, 104, F64(value28));
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    value9 = indirect1881((frame + 128u), (frame + 64u), frame);
    word0 = 0u;
    goto done26;
done88:;
    value27 = load<F32>(value8, 184);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 112, value27);
    store<F64>(frame, 104, F64(value28));
    value27 = load<F32>(value5, 184);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 48, value27);
    store<F64>(frame, 40, F64(value28));
    store<U32>(frame, 2792, 4560796u);
    store<U64>(value12, 48, load<U64>(frame, 112));
    store<U64>(value12, 40, load<U64>(frame, 104));
    store<U64>(value12, 32, load<U64>(frame, 96));
    store<U64>(value12, 24, load<U64>(frame, 88));
    store<U64>(value12, 16, load<U64>(frame, 80));
    store<U64>(value12, 8, load<U64>(frame, 72));
    store<U64>(value12, 0, load<U64>(frame, 64));
    store<U32>(frame, 2720, 4560796u);
    store<U64>(value11, 48, load<U64>(frame, 48));
    store<U64>(value11, 40, load<U64>(frame, 40));
    store<U64>(value11, 32, load<U64>(frame, 32));
    store<U64>(value11, 24, load<U64>(frame, 24));
    store<U64>(value11, 16, load<U64>(frame, 16));
    store<U64>(value11, 8, load<U64>(frame, 8));
    store<U64>(value11, 0, load<U64>(frame, 0));
    word0 = indirect696((frame + 1656u), (frame + 2792u));
    browserhooks938(word0, (indirect696((frame + 592u), (frame + 2720u))), (frame + 128u));
    value9 = U32(load<U8>(frame, 582));
    value7 = load<U32>(frame, 1620);
    if (value7) {
        do {
            value6 = U32(load<U8>((value7 - 1u), 0u));
            word1 = load<U32>((value7 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
            value7 = value4 - value6;
        } while (value4);
    }
    value7 = load<U32>(frame, 2684);
    if (!value7) goto done27;
    do {
        value6 = U32(load<U8>((value7 - 1u), 0u));
        word1 = load<U32>((value7 - 5u), 0u);
        value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
        value7 = value4 - value6;
    } while (value4);
    goto done27;
done87:;
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    store<F64>(frame, 48, F64(load<F32>(value4, 24)));
    store<F64>(frame, 56, F64(load<F32>(value4, 28)));
    value27 = load<F32>(value8, 184);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 112, value27);
    store<F64>(frame, 104, F64(value28));
    value9 = indirect1878((frame + 128u), frame, (frame + 64u));
    word0 = 1u;
    goto done26;
done28:;
    value7 = load<U32>(value5, 196);
    if (value7 == 1u) {
        value32 = load<F32>(value5, 172);
        real0 = value32;
        if (real0 == load<F32>(value5, 180)) goto done103;
        real0 = load<F32>(value5, 168);
        word0 = real0 != load<F32>(value5, 176);
        goto done105;
    }
    word0 = value7;
done105:;
    switch ((word0 + 1u)) {
        case 0: goto done104;
        case 1: goto done102;
        case 2: goto done101;
        case 3: goto done100;
        case 4: goto done99;
        case 5: goto done98;
        default: goto done17;
    }
done104:;
    value32 = load<F32>(value5, 172);
done103:;
    value31 = load<F32>(value5, 176);
    value29 = load<F32>(value5, 168);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 0);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value4, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value4, 24)));
    value28 = load<F32>(value4, 28);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 1712, F64(value28));
    value9 = U32(recordwriters1889((frame + 128u), (frame + 1656u), F64(value29), F64(value31), F64(value32), U32(value27 != value29)));
    goto done27;
done102:;
    value29 = load<F32>(value5, 180);
    value31 = load<F32>(value5, 168);
    value30 = load<F32>(value5, 172);
    word0 = load<U32>(value5, 164);
    value27 = load<F32>(word0, 4);
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value4, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value4, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value4, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value4, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value4, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value4, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value4, 24)));
    value28 = load<F32>(value4, 28);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 1712, F64(value28));
    value9 = U32(recordwriters1885((frame + 128u), (frame + 1656u), F64(value30), F64(value29), F64(value31), U32(value27 != value30)));
    goto done27;
done101:;
    value4 = load<U32>(value5, 164);
    value6 = load<U32>(value8, 164);
    store<F64>(frame, 1656, F64(load<F32>(value6, 0)));
    store<F64>(frame, 1664, F64(load<F32>(value6, 4)));
    store<F64>(frame, 1672, F64(load<F32>(value6, 8)));
    store<F64>(frame, 1680, F64(load<F32>(value6, 12)));
    store<F64>(frame, 1688, F64(load<F32>(value6, 16)));
    store<F64>(frame, 1696, F64(load<F32>(value6, 20)));
    store<F64>(frame, 1704, F64(load<F32>(value6, 24)));
    store<F64>(frame, 1712, F64(load<F32>(value6, 28)));
    store<F64>(frame, 592, F64(load<F32>(value4, 0)));
    store<F64>(frame, 600, F64(load<F32>(value4, 4)));
    store<F64>(frame, 608, F64(load<F32>(value4, 8)));
    value28 = load<F32>(value4, 12);
    store<U8>(frame, 583, 3u);
    store<F64>(frame, 616, F64(value28));
    value9 = recordwriters1882((frame + 128u), (frame + 1656u), (frame + 592u));
    goto done27;
done100:;
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    store<F64>(frame, 112, F64(load<F32>(value4, 24)));
    store<F64>(frame, 120, F64(load<F32>(value4, 28)));
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    value9 = indirect1879((frame + 128u), (frame + 64u), frame);
    word0 = 0u;
    goto done26;
done99:;
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    store<F64>(frame, 112, F64(load<F32>(value4, 24)));
    store<F64>(frame, 120, F64(load<F32>(value4, 28)));
    value27 = load<F32>(value5, 184);
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    value28 = load<F32>(value4, 20);
    store<F32>(frame, 48, value27);
    store<F64>(frame, 40, F64(value28));
    value9 = indirect1878((frame + 128u), (frame + 64u), frame);
    word0 = 0u;
    goto done26;
done98:;
    value4 = load<U32>(value8, 164);
    store<F64>(frame, 64, F64(load<F32>(value4, 0)));
    store<F64>(frame, 72, F64(load<F32>(value4, 4)));
    store<F64>(frame, 80, F64(load<F32>(value4, 8)));
    store<F64>(frame, 88, F64(load<F32>(value4, 12)));
    store<F64>(frame, 96, F64(load<F32>(value4, 16)));
    store<F64>(frame, 104, F64(load<F32>(value4, 20)));
    store<F64>(frame, 112, F64(load<F32>(value4, 24)));
    store<F64>(frame, 120, F64(load<F32>(value4, 28)));
    value4 = load<U32>(value5, 164);
    store<F64>(frame, 0, F64(load<F32>(value4, 0)));
    store<F64>(frame, 8, F64(load<F32>(value4, 4)));
    store<F64>(frame, 16, F64(load<F32>(value4, 8)));
    store<F64>(frame, 24, F64(load<F32>(value4, 12)));
    store<F64>(frame, 32, F64(load<F32>(value4, 16)));
    store<F64>(frame, 40, F64(load<F32>(value4, 20)));
    store<F64>(frame, 48, F64(load<F32>(value4, 24)));
    store<F64>(frame, 56, F64(load<F32>(value4, 28)));
    store<U32>(frame, 2792, 4560892u);
    store<U64>(value12, 56, load<U64>(frame, 120));
    store<U64>(value12, 48, load<U64>(frame, 112));
    store<U64>(value12, 40, load<U64>(frame, 104));
    store<U64>(value12, 32, load<U64>(frame, 96));
    store<U64>(value12, 24, load<U64>(frame, 88));
    store<U64>(value12, 16, load<U64>(frame, 80));
    store<U64>(value12, 8, load<U64>(frame, 72));
    store<U64>(value12, 0, load<U64>(frame, 64));
    store<U32>(frame, 2720, 4560892u);
    store<U64>(value11, 56, load<U64>(frame, 56));
    store<U64>(value11, 48, load<U64>(frame, 48));
    store<U64>(value11, 40, load<U64>(frame, 40));
    store<U64>(value11, 32, load<U64>(frame, 32));
    store<U64>(value11, 24, load<U64>(frame, 24));
    store<U64>(value11, 16, load<U64>(frame, 16));
    store<U64>(value11, 8, load<U64>(frame, 8));
    store<U64>(value11, 0, load<U64>(frame, 0));
    word0 = indirect696((frame + 1656u), (frame + 2792u));
    browserhooks938(word0, (indirect696((frame + 592u), (frame + 2720u))), (frame + 128u));
    value9 = U32(load<U8>(frame, 582));
    value7 = load<U32>(frame, 1620);
    if (value7) {
        do {
            value6 = U32(load<U8>((value7 - 1u), 0u));
            word1 = load<U32>((value7 - 5u), 0u);
            value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
            value7 = value4 - value6;
        } while (value4);
    }
    value7 = load<U32>(frame, 2684);
    if (!value7) goto done27;
    do {
        value6 = U32(load<U8>((value7 - 1u), 0u));
        word1 = load<U32>((value7 - 5u), 0u);
        value4 = reinterpret_cast<U32(*)(U32)>(word1)(value7);
        value7 = value4 - value6;
    } while (value4);
done27:;
    word0 = 0u;
done26:;
    value17 = word0;
    if (!value9) goto done17;
    value26 = value21 + (value17 * 104u);
    value22 = value21 + (U32(!value17) * 104u);
    value18 = 4294967295u;
    value13 = 0u;
    do {
        value4 = (frame + 128u) + (value13 << 4);
        value27 = F32(load<F64>(value4, 8));
        store<F32>(frame, 596, value27);
        value28 = F32(load<F64>(value4, 0));
        store<F32>(frame, 592, value28);
        value6 = value13 << 3;
        value35 = load<F64>((value26 + value6), 0u);
        if (__builtin_floorf(value28) != value28) goto done111;
        if (__builtin_floorf(value27) != value27) goto done111;
        value7 = frame + 592u;
        value4 = indirect867(value8, value35, value7);
        decimal1 = load<F64>((value6 + value22), 0u);
        word0 = indirect867(value5, decimal1, value7);
        goto done110;
    done111:;
        value7 = frame + 1656u;
        word0 = value7;
        word1 = load<U32>(value8, 164);
        real2 = load<F32>(value8, 184);
        decimal3 = value35;
        word4 = (load<U32>(value8, 196) << 2) + 4560520u;
        word4 = load<U32>(word4, 0);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        value4 = indirect867(value8, value35, value7);
        word0 = value7;
        word1 = load<U32>(value5, 164);
        real2 = load<F32>(value5, 184);
        value35 = load<F64>((value6 + value22), 0u);
        decimal3 = value35;
        word4 = (load<U32>(value5, 196) << 2) + 4560520u;
        word4 = load<U32>(word4, 0);
        reinterpret_cast<void(*)(U32, U32, F32, F64)>(word4)(word0, word1, real2, decimal3);
        word0 = indirect867(value5, value35, value7);
    done110:;
        value10 = word0;
        value7 = value4;
        do {
            value7 = load<U32>(value7, 20);
            if (!(value4 != value7)) goto branch113;
        } while (value7 != value10);
    branch113:;
        if (value4 != value7) goto done114;
        value6 = load<U32>(value10, 20);
        if (value6 == value4) goto done115;
        do {
            value7 = load<U32>(value6, 20);
            if (!(value10 != value7)) goto branch117;
            value6 = value7;
            word0 = value6;
        } while (word0 != value4);
        goto done115;
    branch117:;
        word0 = load<U32>(value4, 16);
        word1 = load<U32>(value10, 16);
        word0 = recordwriters1160(word0, word1);
        value7 = load<U32>(value4, 20);
        store<U32>(value4, 20, value10);
        store<U32>(value6, 20, value7);
    done115:;
        real0 = load<F32>(value4, 8);
        if (real0 == load<F32>(value10, 8)) {
            real0 = load<F32>(value4, 12);
            if (real0 == load<F32>(value10, 12)) goto done114;
        }
        store<U8>(load<U32>(value4, 16), 52u, 0u);
        store<U8>(load<U32>(value10, 16), 52u, 0u);
    done114:;
        if (!((U32(load<U16>(frame, 576)) >> (value13 & 31)) & 1u)) goto done119;
        if (S32(value18) < 0) {
            value14 = value4;
            value15 = value10;
            value18 = value13;
            goto done119;
        }
        value18 = 4294967295u;
        value6 = load<U32>(value14, 16);
        if (value6 == load<U32>(value4, 16)) goto done119;
        value7 = load<U32>(value15, 16);
        if (value7 == load<U32>(value10, 16)) goto done119;
        if (!value17) {
            value7 = value6;
            value19 = value4;
            value6 = value14;
            value4 = value10;
            goto done121;
        }
        value19 = value10;
        value6 = value15;
        value15 = value14;
    done121:;
        if (load<U8>(value7, 24)) goto done123;
        word0 = load<U32>(value19, 16);
        if (load<U8>(word0, 24)) goto done123;
        recordwriters1159(arg3, value6, value19, value15, value4);
    done123:;
        value14 = value6;
    done119:;
        ++value13;
        word0 = value13;
    } while (word0 != value9);
done17:;
    value5 = load<U32>(value5, 156);
    if (value5) goto repeat16;
    value8 = load<U32>(value8, 156);
    if (value8) goto repeat13;
done14:;
    value7 = 1u;
done2:;
    clientmem::popframe(frame, 2864);
    return value7;
}

// 原函式 1898
void indirect1898(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real0, real1, real2;
    U64 value17 = 0;
    frame = clientmem::pushframe(816);
    if (!load<U32>(arg2, 12)) {
        if (load<U8>(6563224u, 0)) {
            value4 = load<U32>(6563220u, 0);
            goto done4;
        }
        store<U8>(frame, 424, 0u);
        store<U64>(frame, 16, load<U64>(frame, 416));
        store<U32>(frame, 24, load<U32>(frame, 424));
        store<U8>(frame, 408, 0u);
        store<U64>(frame, 8, load<U64>(frame, 408));
        owners541((frame + 248u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 8u), 0u, 0u);
        store<U8>(6563224u, 0, 1u);
        value4 = load<U32>(frame, 248);
        store<U32>(6563220u, 0, value4);
    done4:;
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
        }
        store<U32>(arg1, 0, value4);
        goto done2;
    }
    value4 = load<U32>(arg3, 36);
    word0 = value4;
    if ((word0 & 192u) == 128u) {
        word5 = load<F32>(arg3, 32) != 1.0f;
        word4 = load<F32>(arg3, 28) != 0.0f;
        word3 = load<F32>(arg3, 24) != 0.0f;
        value4 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg3, 36, value4);
    }
    if (!(value4 & 8u)) goto branch15;
    store<U8>(frame, 814, 0u);
    store<U32>(frame, 784, (frame + 720u));
    store<U32>(frame, 708, (frame + 676u));
    store<U64>(frame, 788, 137438953472ull);
    store<U64>(frame, 712, 274877906944ull);
    store<U16>(frame, 812, 0u);
    store<U32>(frame, 808, 4294967295u);
    store<U16>(frame, 796, 0u);
    store<U64>(frame, 668, 274877906944ull);
    store<U64>(frame, 800, 4ull);
    value4 = frame + 408u;
    store<U32>(frame, 664, value4);
    word0 = browserhooks697(value4, arg2, 0u);
    word0 = browserhooks624(word0, arg3);
    arg2 = load<U32>(frame, 712);
    word0 = arg2;
    if (S32(word0) <= 1) {
        if (load<U8>(6563224u, 0)) {
            value4 = load<U32>(6563220u, 0);
            goto done18;
        }
        store<U8>(frame, 264, 0u);
        store<U64>((frame + 64u), 0u, load<U64>(frame, 256));
        store<U32>(frame, 72, load<U32>(frame, 264));
        store<U8>(frame, 248, 0u);
        store<U64>(frame, 56, load<U64>(frame, 248));
        owners541((frame + 128u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 56u), 0u, 0u);
        store<U8>(6563224u, 0, 1u);
        value4 = load<U32>(frame, 128);
        store<U32>(6563220u, 0, value4);
    done18:;
        if (value4) {
            store<U32>(value4, 0, (load<U32>(value4, 0) + 1u));
        }
        store<U32>(arg1, 0, value4);
        goto done16;
    }
    switch ((U32(load<U8>(frame, 812)) - 1u)) {
        case 0: goto done23;
        case 1: goto done22;
        default: goto done21;
    }
done23:;
    word1 = load<U32>(frame, 664);
    recordwriters698((frame + 208u), word1, load<U32>(frame, 668));
    if (load<U8>(frame, 224)) {
        value11 = load<F32>(frame, 208);
        real0 = (value11 - value11) * load<F32>(frame, 212);
        real0 = real0 * load<F32>(frame, 216);
        value11 = real0 * load<F32>(frame, 220);
        real0 = value11;
        if (real0 != value11) {
            store<U32>(arg1, 0, 0u);
            goto done16;
        }
        value4 = U32(load<U8>(frame, 813));
        arg2 = U32(load<U8>(frame, 814));
        store<U64>(frame, 280, 0ull);
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 0ull);
        store<U64>(frame, 256, 0ull);
        store<U64>(frame, 248, 0ull);
        recordwriters1025((frame + 248u), (frame + 300u), (frame + 208u), arg2, value4);
        store<U8>(frame, 144, 1u);
        value17 = load<U64>(frame, 280);
        store<U64>(frame, 136, value17);
        store<U64>(frame, 88, value17);
        store<U32>(frame, 96, load<U32>(frame, 144));
        value17 = load<U64>(frame, 272);
        store<U64>(frame, 128, value17);
        store<U64>(frame, 80, value17);
        word1 = load<U32>(frame, 248);
        word2 = load<U32>(frame, 252);
        word3 = load<U32>(frame, 256);
        word4 = load<U32>(frame, 260);
        word5 = load<U32>(frame, 264);
        word6 = load<U32>(frame, 268);
        owners541((frame + 184u), word1, word2, word3, word4, word5, word6, (frame + 80u), U32(load<U8>(frame, 296)), 1u);
        if (arg2 >= 2u) goto done14;
        arg3 = load<U32>(frame, 184);
        store<U8>(arg3, 90, 1u);
        store<U8>(arg3, 88, arg2);
        store<U8>(arg3, 91, value4);
        store<U8>(arg3, 92, arg2);
        store<U32>(arg1, 0, arg3);
        goto done16;
    }
    store<U32>(arg1, 0, 0u);
    goto done16;
done22:;
    word1 = load<U32>(frame, 664);
    recordwriters698((frame + 184u), word1, load<U32>(frame, 668));
    if (!(load<U8>(frame, 200))) goto branch26;
    value12 = load<F32>(frame, 184);
    if (value12 < load<F32>(frame, 192)) {
        value13 = load<F32>(frame, 188);
        real0 = value13;
        if (real0 < load<F32>(frame, 196)) goto done28;
    }
    store<U32>(frame, 176, 0u);
    store<U64>(frame, 168, 0ull);
    store<U64>(frame, 160, 0ull);
    store<U64>(frame, 152, 0ull);
    store<U64>(frame, 144, 0ull);
    store<U64>(frame, 136, 0ull);
    store<U64>(frame, 128, 0ull);
    goto done27;
done28:;
    arg3 = load<U32>(frame, 712);
    value4 = load<U32>(frame, 708);
    arg2 = load<U32>(frame, 668);
    value5 = load<U32>(frame, 664);
    store<U64>(frame, 232, 0ull);
    store<U64>(frame, 224, 0ull);
    store<U64>(frame, 216, 0ull);
    store<U64>(frame, 208, 0ull);
    if (!arg3) goto branch30;
    value6 = arg3 + value4;
    arg3 = 0u;
repeat31:;
    switch (U32(load<U8>(value4, 0))) {
        case 0: goto done34;
        case 1: goto done34;
        case 2: goto done32;
        case 3: goto done33;
        default: goto done32;
    }
done34:;
    ++arg3;
    goto done32;
done33:;
    if (arg2 <= arg3) goto done14;
    value7 = arg3 - 1u;
    if (arg2 <= value7) goto done14;
    value8 = arg3 + 1u;
    if (arg2 <= value8) goto done14;
    value8 = value5 + (value8 << 3);
    value15 = load<F32>(value8, 0);
    value9 = value5 + (arg3 << 3);
    value11 = load<F32>(value9, 4);
    value10 = value11 == value13;
    value14 = load<F32>(value9, 0);
    value9 = (frame + 208u) + U32(U32(U32(value14 == value12) ? (value10 ? 0u : 3u) : (value10 ? 1u : 2u)) << 3);
    value16 = load<F32>(value8, 4) - value11;
    value7 = value5 + (value7 << 3);
    value11 = value11 - load<F32>(value7, 4);
    real2 = U32(value11 != 0.0f) ? value11 : value16;
    value11 = value14 - load<F32>(value7, 0);
    value7 = value11 != 0.0f;
    store<F32>(value9, 4, (__builtin_fabsf((value7 ? value16 : real2))));
    store<F32>(value9, 0, (__builtin_fabsf((value7 ? value11 : (value15 - value14)))));
    arg3 = arg3 + 2u;
done32:;
    ++value4;
    word0 = value4;
    if (word0 != value6) goto repeat31;
branch30:;
    store<U32>(frame, 296, 0u);
    store<U64>(frame, 288, 0ull);
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 0ull);
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 0ull);
    recordwriters1644((frame + 248u), (frame + 184u), (frame + 208u));
    store<U32>(frame, 176, load<U32>(frame, 296));
    store<U64>(frame, 168, load<U64>(frame, 288));
    store<U64>(frame, 160, load<U64>(frame, 280));
    store<U64>(frame, 152, load<U64>(frame, 272));
    store<U64>(frame, 144, load<U64>(frame, 264));
    store<U64>(frame, 136, load<U64>(frame, 256));
    store<U64>(frame, 128, load<U64>(frame, 248));
done27:;
    value4 = U32(load<U8>(frame, 813));
    arg3 = U32(load<U8>(frame, 814));
    if (!(recordreaders1393((frame + 128u)))) {
        store<U32>(arg1, 0, 0u);
        goto done16;
    }
    arg2 = recordwriters1165((frame + 248u), (frame + 128u), arg3, value4);
    word1 = load<U32>(arg2, 0);
    word2 = load<U32>(arg2, 4);
    word3 = load<U32>(arg2, 8);
    word4 = load<U32>(arg2, 12);
    word5 = load<U32>(arg2, 16);
    recordwriters1895(arg1, word1, word2, word3, word4, word5, load<U32>(arg2, 20));
    arg2 = load<U32>(arg1, 0);
    if (arg2) {
        if (arg3 >= 2u) goto done14;
        store<U8>(arg2, 90, 2u);
        store<U8>(arg2, 88, arg3);
        store<U8>(arg2, 91, value4);
        store<U8>(arg2, 92, arg3);
        goto done16;
    }
    store<U32>(arg1, 0, 0u);
    goto done16;
branch26:;
    store<U32>(arg1, 0, 0u);
    goto done16;
done21:;
    word1 = load<U32>(frame, 664);
    word2 = load<U32>(frame, 668);
    word3 = load<U32>(frame, 708);
    word5 = load<U32>(frame, 784);
    recordwriters1895(arg1, word1, word2, word3, arg2, word5, load<U32>(frame, 788));
done16:;
    store<U8>(frame, 812, 0u);
    store<U32>(frame, 808, 4294967295u);
    store<U16>(frame, 796, 0u);
    store<U32>(frame, 788, 0u);
    store<U32>(frame, 712, 0u);
    store<U32>(frame, 668, 0u);
    store<U64>(frame, 800, 4ull);
    if (!(U32(load<U8>(frame, 792)) & 1u)) goto done37;
    arg1 = load<U32>(frame, 784);
    if (!arg1) goto done37;
    freeblock(arg1);
done37:;
    if (!(U32(load<U8>(frame, 716)) & 1u)) goto done38;
    arg1 = load<U32>(frame, 708);
    if (!arg1) goto done38;
    freeblock(arg1);
done38:;
    if (!(U32(load<U8>(frame, 672)) & 1u)) goto done2;
    arg1 = load<U32>(frame, 664);
    if (!arg1) goto done2;
    freeblock(arg1);
    goto done2;
branch15:;
    value7 = load<U32>(arg2, 12);
    value5 = load<U32>(arg2, 4);
    value8 = load<U32>(arg2, 20);
    value6 = newblock(((value7 + ((value5 << 3) + (value8 << 2))) + 96u));
    store<U64>(value6, 36, 0ull);
    store<U64>(value6, 0, 4294967297ull);
    store<U64>(value6, 28, 17179869184ull);
    store<U32>(value6, 24, (value6 + 16u));
    value4 = 0u;
    store<U32>(value6, 12, 0u);
    store<U8>(value6, 8, 0u);
    store<U64>(value6, 44, 0ull);
    store<U64>(value6, 52, 0ull);
    store<U64>(value6, 60, 0ull);
    store<U64>(value6, 68, 0ull);
    value17 = load<U64>(4611600u, 0);
    store<U64>(4611600u, 0, (value17 + 1ull));
    if (value17 >= 4611686018427387904ull) goto done13;
    store<U16>(value6, 90, 0u);
    store<U8>(value6, 88, 4u);
    store<U64>(value6, 80, value17);
    store<U8>(value6, 92, 0u);
    if (!value7) {
        value7 = 0u;
        goto done39;
    }
    store<U32>(value6, 56, value7);
    store<U32>(value6, 48, value8);
    store<U32>(value6, 40, value5);
    value7 = value6 + 96u;
    store<U32>(value6, 36, value7);
    value4 = value7 + (value5 << 3);
    store<U32>(value6, 44, value4);
    store<U32>(value6, 52, (value4 + (value8 << 2)));
    value4 = value5;
done39:;
    value5 = load<U32>(arg2, 4);
    value9 = load<U32>(arg2, 0);
    value8 = load<U32>(arg3, 36);
    if (value8 & 128u) {
        value8 = recordreaders552(arg3);
        store<U32>(arg3, 36, value8);
    }
    word0 = arg3;
    word1 = value7;
    word2 = value9;
    word3 = U32(value4 > value5) ? value5 : value4;
    word4 = load<U32>((((value8 & 15u) << 2) + 4559888u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    value17 = load<U64>(arg2, 16);
    value4 = (U32((value17 >> (30ull & 63)))) & 4294967292u;
    if (value4) {
        word0 = load<U32>(value6, 44);
        word0 = copymemory(word0, U32(value17), value4);
    }
    value17 = load<U64>(arg2, 8);
    value4 = U32((value17 >> (32ull & 63)));
    if (value4) {
        word0 = load<U32>(value6, 52);
        word0 = copymemory(word0, U32(value17), value4);
    }
    value4 = load<U32>(arg3, 36);
    word0 = value4;
    if (word0 & 128u) {
        value4 = recordreaders552(arg3);
        store<U32>(arg3, 36, value4);
    }
    if (!(value4 & 16u)) {
        value4 = 0u;
        goto done9;
    }
    store<U64>(frame, 136, load<U64>(arg2, 32));
    store<U64>(frame, 128, load<U64>(arg2, 24));
    if (value4 & 128u) {
        value4 = recordreaders552(arg3);
        store<U32>(arg3, 36, value4);
    }
    if (!(value4 & 14u)) {
        value14 = load<F32>(arg3, 20);
        value11 = value14 + load<F32>(frame, 140);
        value13 = value14 + load<F32>(frame, 132);
        value4 = value11 > value13;
        value14 = value4 ? value11 : value13;
        value12 = load<F32>(arg3, 8);
        value15 = value12 + load<F32>(frame, 136);
        value16 = value12 + load<F32>(frame, 128);
        value5 = value15 > value16;
        value12 = value5 ? value15 : value16;
        value13 = value4 ? value13 : value11;
        value11 = value5 ? value16 : value15;
        goto done10;
    }
    if (value4 & 128u) {
        value4 = recordreaders552(arg3);
        store<U32>(arg3, 36, value4);
    }
    if (!(value4 & 12u)) {
        value14 = load<F32>(arg3, 20);
        value12 = load<F32>(arg3, 16);
        value11 = value14 + (value12 * load<F32>(frame, 140));
        value13 = value14 + (value12 * load<F32>(frame, 132));
        value4 = value11 > value13;
        value14 = value4 ? value11 : value13;
        value12 = load<F32>(arg3, 8);
        value16 = load<F32>(arg3, 0);
        value15 = value12 + (value16 * load<F32>(frame, 136));
        value16 = value12 + (value16 * load<F32>(frame, 128));
        value5 = value15 > value16;
        value12 = value5 ? value15 : value16;
        value13 = value4 ? value13 : value11;
        value11 = value5 ? value16 : value15;
        goto done10;
    }
    if ((value4 & 192u) == 128u) {
        word5 = load<F32>(arg3, 32) != 1.0f;
        word4 = load<F32>(arg3, 28) != 0.0f;
        word3 = load<F32>(arg3, 24) != 0.0f;
        value4 = word3 ? 15u : (word4 ? 15u : (word5 ? 15u : 192u));
        store<U32>(arg3, 36, value4);
    }
    if (value4 & 8u) {
        store<U8>(frame, 814, 0u);
        store<U32>(frame, 784, (frame + 720u));
        store<U32>(frame, 708, (frame + 676u));
        store<U64>(frame, 788, 137438953472ull);
        store<U64>(frame, 712, 274877906944ull);
        store<U16>(frame, 812, 0u);
        store<U32>(frame, 808, 4294967295u);
        store<U16>(frame, 796, 0u);
        store<U64>(frame, 668, 274877906944ull);
        store<U64>(frame, 800, 4ull);
        value4 = frame + 408u;
        store<U32>(frame, 664, value4);
        word0 = recordwriters519(value4, (frame + 128u), 0u, 0u);
        word0 = browserhooks624(word0, arg3);
        value4 = load<U32>(frame, 668);
        value5 = load<U32>(frame, 664);
        value7 = load<U32>(frame, 712);
        if (value7 < 2u) goto done52;
        word0 = (value7 + load<U32>(frame, 708)) - 1u;
        if (load<U8>(word0, 0)) goto done52;
        if (!value4) goto done14;
        --value4;
        value7 = value5 + (value4 << 3);
        value11 = load<F32>(value7, 0);
        value11 = (value11 - value11) * load<F32>(value7, 4);
        real0 = value11;
        if (real0 == value11) goto done52;
        store<U8>(frame, 248, 0u);
        goto done12;
    done52:;
        recordwriters698((frame + 248u), value5, value4);
        if (!load<U8>(frame, 264)) goto done12;
        value14 = load<F32>(frame, 260);
        value12 = load<F32>(frame, 256);
        value13 = load<F32>(frame, 252);
        real0 = load<F32>(frame, 248);
        goto done11;
    }
    value5 = load<U32>(frame, 140);
    store<U32>(frame, 428, value5);
    store<U32>(frame, 436, value5);
    value5 = load<U32>(frame, 132);
    store<U32>(frame, 420, value5);
    store<U32>(frame, 412, value5);
    value5 = load<U32>(frame, 128);
    store<U32>(frame, 408, value5);
    value7 = load<U32>(frame, 136);
    store<U32>(frame, 424, value7);
    store<U32>(frame, 432, value5);
    store<U32>(frame, 416, value7);
    if (value4 & 128u) {
        value4 = recordreaders552(arg3);
        store<U32>(arg3, 36, value4);
    }
    word0 = arg3;
    value5 = frame + 408u;
    word1 = value5;
    word2 = value5;
    word3 = 4u;
    word4 = load<U32>((((value4 & 15u) << 2) + 4559888u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
    recordwriters698((frame + 248u), value5, 4u);
    if (!load<U8>(frame, 264)) {
        value13 = __builtin_bit_cast(F32, 2143289344u);
        value12 = __builtin_bit_cast(F32, 2143289344u);
        value14 = __builtin_bit_cast(F32, 2143289344u);
        real0 = __builtin_bit_cast(F32, 2143289344u);
        goto done54;
    }
    value14 = load<F32>(frame, 260);
    value12 = load<F32>(frame, 256);
    value13 = load<F32>(frame, 252);
    real0 = load<F32>(frame, 248);
done54:;
    value11 = real0;
    if (!(U32(load<U8>(arg3, 36)) & 128u)) goto done10;
    store<U32>(arg3, 36, recordreaders552(arg3));
    goto done10;
done14:;
    __builtin_trap();
done13:;
    recordwriters1896();
    __builtin_trap();
done12:;
    real0 = 0.0f;
done11:;
    value11 = real0;
    if (!(U32(load<U8>(frame, 792)) & 1u)) goto done56;
    value4 = load<U32>(frame, 784);
    word0 = value4;
    if (!word0) goto done56;
    freeblock(value4);
done56:;
    if (!(U32(load<U8>(frame, 716)) & 1u)) goto done57;
    value4 = load<U32>(frame, 708);
    word0 = value4;
    if (!word0) goto done57;
    freeblock(value4);
done57:;
    if (!(U32(load<U8>(frame, 672)) & 1u)) goto done10;
    value4 = load<U32>(frame, 664);
    word0 = value4;
    if (!word0) goto done10;
    freeblock(value4);
done10:;
    value4 = 1u;
    value15 = (((value11 - value11) * value13) * value12) * value14;
    real0 = value15;
    if (real0 != value15) goto done8;
done9:;
    store<F32>(frame, 112, value12);
    store<U8>(frame, 120, value4);
    store<F32>(frame, 116, value14);
    store<F32>(frame, 108, value13);
    store<F32>(frame, 104, value11);
    value4 = U32(load<U8>(arg2, 48));
    store<U64>(frame, 40, load<U64>(frame, 112));
    store<U32>(frame, 48, load<U32>(frame, 120));
    store<U64>(frame, 32, load<U64>(frame, 104));
    if (!(recordwriters1897(value6, (frame + 32u), value4, 1u))) goto done8;
    value5 = load<U32>(arg2, 44);
    value7 = load<U32>(arg2, 4);
    value8 = load<U32>(arg2, 0);
    arg2 = load<U32>(arg3, 36);
    word0 = arg2;
    if (word0 & 128u) {
        arg2 = recordreaders552(arg3);
        store<U32>(arg3, 36, arg2);
    }
    if (!(arg2 & 15u)) {
        value4 = value5;
        goto done59;
    }
    if (value5 > 2u) {
        value4 = value5;
        goto done59;
    }
    if (!value7) {
        value4 = value5;
        goto done59;
    }
    if (arg2 & 128u) {
        arg2 = recordreaders552(arg3);
        store<U32>(arg3, 36, arg2);
    }
    value4 = 4u;
    if ((arg2 & 12u)) goto done59;
    if (value7 >= 2u) {
        value11 = load<F32>(value8, 0);
        value9 = 1u;
        arg2 = 1u;
        do {
            real0 = value11;
            value10 = value8 + (arg2 << 3);
            value11 = load<F32>(value10, 0);
            real1 = value11;
            if (real0 != real1) {
                real0 = load<F32>((value10 - 4u), 0u);
                if (real0 != load<F32>(value10, 4)) goto done66;
            }
            ++arg2;
            value9 = U32(arg2 < value7);
        } while (arg2 != value7);
    done66:;
        if (value9) goto done59;
    }
    real0 = load<F32>(arg3, 0);
    real0 = real0 * load<F32>(arg3, 16);
    real1 = load<F32>(arg3, 12);
    value11 = real0 - (real1 * load<F32>(arg3, 4));
    real0 = value11;
    if (!(real0 < 0.0f)) goto branch68;
    value4 = value5;
    switch (value4) {
        case 0: goto done70;
        case 1: goto done69;
        default: goto done59;
    }
done70:;
    value4 = 1u;
    goto done59;
done69:;
    value4 = 0u;
    goto done59;
branch68:;
    value4 = value5;
    if (value11 > 0.0f) goto done59;
    value4 = 2u;
done59:;
    store<U8>(value6, 88, value4);
    store<U32>(arg1, 0, value6);
    goto done2;
done8:;
    store<U32>(arg1, 0, 0u);
    arg1 = load<U32>(value6, 0);
    store<U32>(value6, 0, (arg1 - 1u));
    if (arg1 != 1u) goto done2;
    indirect371((value6 + 4u));
    freeblock(value6);
done2:;
    clientmem::popframe(frame, 816);
}

// 原函式 1906
U32 indirect1906(U32 arg1, F32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 frame = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    U32 word1, word2, word3, word4;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real0, real1;
    F64 value17 = 0, value18 = 0, value19 = 0;
    U64 value20 = 0;
    frame = clientmem::pushframe(48);
    value12 = load<F32>(arg1, 0);
    value11 = load<F32>(arg1, 4);
    value13 = (value12 * arg2) + (value11 * arg3);
    arg2 = (value12 * arg3) - (value11 * arg2);
    if (!U32(__builtin_fabsf(arg2) <= 0.000244140625f)) goto done3;
    if (!U32(value13 > 0.0f)) goto done3;
    if (U32(!arg4) & U32(arg2 >= 0.0f)) goto done2;
    if (arg4 != 1u) goto done3;
    if (arg2 <= 0.0f) goto done2;
done3:;
    value9 = 2u;
    arg2 = U32(arg4 == 1u) ? (-arg2) : arg2;
    if (arg2 == 0.0f) goto done7;
    if (value13 == 0.0f) {
        value9 = 3u;
        if (!U32(arg2 > 0.0f)) goto done7;
        value9 = 1u;
        goto done5;
    }
    value9 = arg2 < 0.0f;
    value8 = U32(value13 < 0.0f) ^ value9;
    value9 = (value9 << 1) | value8;
    switch (value9) {
        case 0: goto done4;
        case 1: goto done5;
        default: goto done6;
    }
done7:;
    value8 = value9 & 1u;
done6:;
    store<U32>(arg6, 24, 1060439283u);
    value20 = load<U64>(4559824u, 0);
    store<U64>(arg6, 16, value20);
    store<U64>(arg6, 8, load<U64>(4559816u, 0));
    store<U64>(arg6, 0, load<U64>(4559808u, 0));
    store<U64>(arg6, 28, value20);
    store<U64>(arg6, 36, load<U64>(4559832u, 0));
    store<U64>(arg6, 44, load<U64>(4559840u, 0));
    store<U32>(arg6, 52, 1060439283u);
    value7 = 2u;
    if (!value8) goto done4;
done5:;
    value8 = arg6 + (value7 * 28u);
    store<U32>(value8, 24, 1060439283u);
    value7 = value7 << 4;
    store<U64>(value8, 16, (load<U64>((value7 + 4559824u), 0u)));
    store<U64>(value8, 8, (load<U64>((value7 + 4559816u), 0u)));
    store<U64>(value8, 0, (load<U64>((value7 + 4559808u), 0u)));
done4:;
    value7 = value9 << 4;
    value8 = value7 + 4559808u;
    value14 = load<F32>(value8, 0);
    value15 = load<F32>((value7 + 4559812u), 0u);
    arg3 = (value14 * value13) + (arg2 * value15);
    if (arg3 != arg3) {
        value9 = 0u;
        goto done2;
    }
    if (!U32(arg3 < 1.0f)) goto done10;
    real0 = value14;
    arg3 = __builtin_sqrtf(((arg3 + 1.0f) * 0.5f));
    value17 = F64((value13 + value14));
    value18 = F64((arg2 + value15));
    value19 = (F64((1.0f / arg3))) / (__builtin_sqrt(((value17 * value17) + (value18 * value18))));
    value12 = F32((value19 * value17));
    value11 = F32((value19 * value18));
    value16 = (value12 - value12) * value11;
    if (value16 != value16) {
        value11 = 0.0f;
        real1 = 0.0f;
        goto done11;
    }
    value7 = U32(value12 == 0.0f) & U32(value11 == 0.0f);
    value11 = value7 ? 0.0f : value11;
    real1 = value7 ? 0.0f : value12;
done11:;
    value12 = real1;
    value14 = real0 - real1;
    value15 = value15 - value11;
    value16 = (value14 - value14) * value15;
    if (value16 != value16) goto done10;
    if (U32(value14 == 0.0f) & U32(value15 == 0.0f)) goto done10;
    value7 = arg6 + (value9 * 28u);
    store<F32>(value7, 16, value13);
    store<F32>(value7, 8, value12);
    store<U64>(value7, 0, load<U64>(value8, 0));
    store<F32>(value7, 20, arg2);
    store<F32>(value7, 12, value11);
    arg2 = arg3 - arg3;
    store<F32>(value7, 24, (U32(arg3 > 0.0f) ? (U32(arg2 == arg2) ? arg3 : 1.0f) : 1.0f));
    ++value9;
done10:;
    arg3 = load<F32>(arg1, 4);
    arg2 = load<F32>(arg1, 0);
    store<U32>(frame, 36, 0u);
    store<F32>(frame, 24, arg2);
    store<F32>(frame, 20, arg3);
    store<U32>(frame, 16, 0u);
    store<F32>(frame, 8, arg2);
    store<U64>(frame, 40, 825699074048ull);
    store<U64>(frame, 28, 0ull);
    store<F32>(frame, 12, (-arg3));
    if (arg4 != 1u) goto done13;
    store<U32>(frame, 36, 2147483648u);
    store<F32>(frame, 12, arg3);
    store<F32>(frame, 24, (-arg2));
    if (U32(arg2 == 1.0f) & U32(arg2 == -1.0f)) goto done13;
    store<U32>(frame, 44, 194u);
done13:;
    if (!arg5) goto done14;
    arg1 = load<U32>(arg5, 36);
    word0 = arg1;
    if (word0 & 128u) {
        arg1 = recordreaders552(arg5);
        store<U32>(arg5, 36, arg1);
    }
    if (!(arg1 & 15u)) goto done14;
    arg1 = frame + 8u;
    recordwriters1570(arg1, arg5, arg1);
done14:;
    arg4 = 0u;
    if (S32(value9) <= 0) goto done2;
    do {
        arg1 = load<U32>(frame, 44);
        word0 = arg1;
        if (word0 & 128u) {
            arg1 = 15u;
            if (load<F32>(frame, 32) != 0.0f) goto done18;
            if (load<F32>(frame, 36) != 0.0f) goto done18;
            if (load<F32>(frame, 40) != 1.0f) goto done18;
            arg1 = load<U32>(frame, 24);
            arg1 = U32(U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1);
            arg5 = load<U32>(frame, 8);
            arg5 = U32(U32(S32(arg5) < 0) ? (0u - (arg5 & 2147483647u)) : arg5);
            word0 = load<F32>(frame, 16) != 0.0f;
            value7 = U32(word0 | U32(load<F32>(frame, 28) != 0.0f));
            value8 = load<U32>(frame, 20);
            value10 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
            word0 = value10;
            value8 = load<U32>(frame, 12);
            value8 = U32(S32(value8) < 0) ? (0u - (value8 & 2147483647u)) : value8;
            if (word0 | value8) {
                arg1 = ((value8 ? (value10 ? (U32(!(arg1 | arg5)) << 4) : 0u) : 0u) | value7) | 6u;
                goto done18;
            }
            word0 = value7;
            value7 = value7 | 2u;
            word0 = U32(arg5 == 1065353216u) ? U32(U32(arg1 == 1065353216u) ? word0 : value7) : value7;
            arg1 = U32(word0 | U32(arg5 ? U32(U32(arg1 != 0u) << 4) : 0u));
        done18:;
            store<U32>(frame, 44, arg1);
        }
        word0 = frame + 8u;
        arg5 = arg6 + (arg4 * 28u);
        word1 = arg5;
        word2 = arg5;
        word3 = 3u;
        word4 = load<U32>((((arg1 & 15u) << 2) + 4559888u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(word4)(word0, word1, word2, word3);
        ++arg4;
        word0 = arg4;
    } while (word0 != value9);
done2:;
    clientmem::popframe(frame, 48);
    return value9;
}

// 原函式 1920
void indirect1920(U32 input) {
    U32 word0, word1;
    word0 = input;
    word1 = load<U32>(input, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
}

// 原函式 1924
U32 indirect1924(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1, word3;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (load<U32>(6563496u, 0)) goto done2;
    value2 = load<U32>(6568176u, 0);
    if (load<U32>(6567720u, 0)) {
        do {
            if (U32(load<U8>((value1 + 6564646u), 0u)) == 2u) {
                word0 = strings1134(2u, 0u, value1);
            }
            ++value1;
            word0 = value1;
        } while (word0 != 512u);
        store<U32>(6567720u, 0, 0u);
    }
    if (value2) {
        word0 = value2;
        word1 = load<U32>(value2, 280);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    if (load<U8>(6564560u, 0)) goto done7;
    if (!load<U8>(6563264u, 0)) goto done7;
    if (load<U8>(6564624u, 0)) goto done7;
    store<U8>(6564624u, 0, 1u);
    value1 = load<U32>(6564620u, 0);
    if (value1) {
        do {
            if (!load<U32>(value1, 112)) goto done11;
            value2 = load<U32>(value1, 128);
            if (!value2) goto done10;
            word0 = value1;
            word1 = load<U32>(value2, 64);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            if (!load<U32>(value1, 120)) goto done11;
            value2 = load<U32>(6564596u, 0);
            if (!value2) goto done11;
            do {
                if (value1 == load<U32>(value2, 0)) {
                    store<U32>(value3, 8, 1618u);
                    value6 = recordwriters772();
                    value5 = load<U32>(value2, 0);
                    if (S32(((load<U32>(value2, 28) - value6) + 250u)) > 0) {
                        store<U32>(value5, 120, 1u);
                        goto done11;
                    }
                    store<U32>(value5, 120, 0u);
                    value2 = load<U32>(6563528u, 0);
                    if (value2) {
                        if ((U32(load<U8>(value2, 10)) & 4u)) goto done11;
                    }
                    value2 = load<U32>(value5, 0);
                    store<U16>(value3, 20, 5u);
                    store<U32>(value3, 16, value2);
                    word0 = pushevent((value3 + 8u));
                    goto done11;
                }
                value2 = load<U32>(value2, 32);
            } while (value2);
        done11:;
            value2 = load<U32>(value1, 92);
            if (!value2) goto done16;
            if (S32((value2 - recordwriters772())) > 0) goto done16;
            if (!load<U16>(value1, 88)) {
                if (!load<U16>(value1, 90)) goto done17;
            }
            word3 = load<U32>(value1, 128);
            word3 = load<U32>(word3, 40);
            if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value1, 0u, 0u)) goto done16;
        done17:;
            store<U64>(value1, 88, 0ull);
        done16:;
            value2 = load<U32>(value1, 100);
            if (!value2) goto done10;
            if (S32((value2 - recordwriters772())) > 0) goto done10;
            if (!load<U16>(value1, 96)) {
                if (!load<U16>(value1, 98)) goto done19;
            }
            word3 = load<U32>(value1, 128);
            word3 = load<U32>(word3, 44);
            if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value1, 0u, 0u)) goto done10;
        done19:;
            store<U64>(value1, 96, 0ull);
        done10:;
            value1 = load<U32>(value1, 140);
        } while (value1);
        store<U8>(6564624u, 0, 0u);
        value1 = load<U32>(6564620u, 0);
        word0 = value1;
        if (!word0) goto done7;
        do {
            value2 = load<U32>(value1, 140);
            if (S32(load<U32>(value1, 136)) <= 0) {
                indirect1348(value1);
            }
            value1 = value2;
        } while (value1);
        goto done7;
    }
    store<U8>(6564624u, 0, 0u);
done7:;
    if (load<U8>(6564564u, 0)) goto done23;
    if (!load<U8>(6563296u, 0)) goto done23;
    if (load<U8>(6567912u, 0)) goto done23;
    store<U8>(6567912u, 0, 1u);
    value1 = load<U32>(6567908u, 0);
    word0 = value1;
    if (!word0) {
        store<U8>(6567912u, 0, 0u);
        goto done23;
    }
    do {
        word0 = value1;
        word1 = load<U32>(value1, 80);
        word1 = load<U32>(word1, 32);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        value1 = load<U32>(value1, 92);
    } while (value1);
    store<U8>(6567912u, 0, 0u);
    value5 = load<U32>(6567908u, 0);
    if (!value5) goto done23;
    do {
        value4 = value5;
        value5 = load<U32>(value4, 92);
        value2 = load<U32>(value4, 88);
        if (S32(value2) > 0) goto done27;
        store<U32>(value4, 88, (value2 - 1u));
        if (load<U8>(6567912u, 0)) goto done27;
        word0 = value4;
        word1 = load<U32>(value4, 80);
        word1 = load<U32>(word1, 36);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U32>(value4, 84, 0u);
        value2 = load<U32>(6567908u, 0);
        if (!value2) goto done28;
        if (value2 == value4) {
            value6 = 0u;
            goto done29;
        }
        do {
            value1 = load<U32>(value2, 92);
            word0 = value1;
            if (!word0) goto done28;
            value6 = value2;
            value2 = value1;
            word0 = value2;
        } while (word0 != value4);
    done29:;
        store<U32>((value6 ? (value6 + 92u) : 6567908u), 0u, load<U32>(value4, 92));
    done28:;
        value2 = load<U32>(value4, 4);
        if (value2) {
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
        }
        word0 = value4;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    done27:;
    } while (value5);
done23:;
    if (!load<U8>(6567904u, 0)) goto done33;
    store<U8>(6567904u, 0, 0u);
    value2 = load<U32>(6563508u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done33;
    }
    store<U32>(value3, 8, 256u);
    word0 = pushevent((value3 + 8u));
done33:;
    value2 = load<U32>(6564012u, 0);
    if (value2) {
        if ((U32(load<U8>(value2, 0)) & 1u)) goto done2;
    }
    store<U64>(value3, 56, 0ull);
    store<U64>(value3, 48, 0ull);
    store<U64>(value3, 40, 0ull);
    store<U64>(value3, 32, 0ull);
    store<U64>(value3, 24, 0ull);
    store<U64>(value3, 16, 0ull);
    store<U64>(value3, 8, 0ull);
    store<U32>(value3, 8, 32512u);
    word0 = pushevent((value3 + 8u));
done2:;
    value2 = indirect815(input, 1u, 2u, 0u, 65535u, 1u);
    if (S32(value2) < 0) goto done36;
    if (input) {
        if (load<U32>(input, 0) == 32512u) goto done36;
        goto done37;
    }
    if (!(indirect815((value3 + 8u), 1u, 1u, 0u, 65535u, 1u))) goto done37;
    if (load<U32>(value3, 8) != 32512u) goto done37;
    word0 = indirect815((value3 + 8u), 1u, 2u, 32512u, 32512u, 1u);
    goto done36;
done37:;
    value7 = U32(value2 != 0u);
done36:;
    clientmem::popframe(value3, 64);
    return value7;
}

// 原函式 1926
void indirect1926(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0;
    value3 = load<U32>(6568176u, 0);
    if (!value3) {
        sdlerror(399562u, 0u);
        return;
    }
    if (arg1) {
        if (load<U32>(arg1, 0) == (value3 + 388u)) goto done3;
    }
    sdlerror(365336u, 0u);
    return;
done3:;
    value4 = load<U32>(value3, 212);
    if (value4) {
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(value4)(value3, arg1, arg2, arg3);
        return;
    }
    if (arg2) {
        store<U32>(arg2, 0, load<U32>(arg1, 24));
    }
    if (arg3) {
        store<U32>(arg3, 0, load<U32>(arg1, 28));
    }
}

// 原函式 1931
void indirect1931(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    value2 = load<U32>(arg2, 16);
    if (!value2) {
        store<U32>(arg1, 16, 0u);
        goto done2;
    }
    if (arg2 == value2) {
        store<U32>(arg1, 16, arg1);
        value2 = load<U32>(arg2, 16);
        word0 = value2;
        word1 = arg1;
        word2 = load<U32>(value2, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    word2 = load<U32>(value2, 0);
    word2 = load<U32>(word2, 8);
    store<U32>(arg1, 16, reinterpret_cast<U32(*)(U32)>(word2)(value2));
done2:;
    store<U64>(arg1, 24, 0ull);
    store<U32>(arg1, 32, 0u);
    value4 = load<U32>(arg2, 24);
    if (value4) {
        value3 = 5u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value4);
        value6 = allocblock((value2 * 12u));
        store<U32>(arg1, 32, value6);
        store<U32>(arg1, 28, value2);
    }
    store<U32>(arg1, 24, value4);
    value3 = load<U32>(arg2, 24);
    if (value3) {
        value4 = load<U32>(arg2, 32);
        do {
            arg1 = value5 * 12u;
            value2 = value6 + arg1;
            arg1 = arg1 + value4;
            if (S32(load<S8>(arg1, 11)) >= 0) {
                store<U64>(value2, 0, load<U64>(arg1, 0));
                store<U32>(value2, 8, load<U32>(arg1, 8));
                goto done9;
            }
            word1 = load<U32>(arg1, 0);
            initterminatedtext(value2, word1, load<U32>(arg1, 4));
            value3 = load<U32>(arg2, 24);
        done9:;
            ++value5;
            word0 = value5;
        } while (word0 < value3);
    }
}

// 原函式 1956
void indirect1956(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2;
    U64 value9 = 0;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done4;
        case 2: goto done6;
        default: goto done5;
    }
done6:;
    word0 = load<U32>(arg1, 4);
    arg3 = arg2 - 384u;
    word0 = word0 < load<U32>(arg3, 4);
    value4 = load<U8>(arg3, 376);
    value4 = U32(value4 == 255u) ? 4294967295u : value4;
    value6 = load<U8>((arg1 + 376u), 0u);
    value6 = U32(value6 == 255u) ? 4294967295u : value6;
    word1 = value4 < value6;
    if (U32(U32(value4 == value6) ? word0 : word1) == 1u) {
        store<U64>(arg4, 0, load<U64>(arg3, 0));
        recordwriters432((arg4 + 8u), (arg2 - 376u));
        store<U32>(arg4, 308, load<U32>(arg3, 308));
        store<U64>(arg4, 300, load<U64>(arg3, 300));
        store<U64>(arg4, 292, load<U64>(arg3, 292));
        store<U64>(arg4, 284, load<U64>(arg3, 284));
        arg2 = load<U32>(arg3, 312);
        store<U32>(arg3, 312, 0u);
        store<U32>(arg4, 312, arg2);
        store<U64>(arg4, 320, load<U64>(arg3, 320));
        store<U64>(arg4, 328, load<U64>(arg3, 328));
        store<U64>(arg4, 336, load<U64>(arg3, 336));
        store<U64>(arg4, 344, load<U64>(arg3, 344));
        store<U64>(arg4, 352, load<U64>(arg3, 352));
        store<U64>(arg4, 360, load<U64>(arg3, 360));
        store<U64>(arg4, 368, load<U64>(arg3, 368));
        store<U64>(arg4, 376, load<U64>(arg3, 376));
        store<U64>(arg4, 384, load<U64>(arg1, 0));
        recordwriters432((arg4 + 392u), (arg1 + 8u));
        store<U32>(arg4, 692, load<U32>(arg1, 308));
        store<U64>(arg4, 684, load<U64>(arg1, 300));
        store<U64>(arg4, 676, load<U64>(arg1, 292));
        store<U64>(arg4, 668, load<U64>(arg1, 284));
        arg2 = load<U32>(arg1, 312);
        store<U32>(arg1, 312, 0u);
        store<U32>(arg4, 696, arg2);
        store<U64>(arg4, 704, load<U64>(arg1, 320));
        store<U64>(arg4, 712, load<U64>(arg1, 328));
        store<U64>(arg4, 720, load<U64>(arg1, 336));
        store<U64>(arg4, 728, load<U64>(arg1, 344));
        store<U64>(arg4, 736, load<U64>(arg1, 352));
        store<U64>(arg4, 744, load<U64>(arg1, 360));
        store<U64>(arg4, 752, load<U64>(arg1, 368));
        store<U64>(arg4, 760, load<U64>(arg1, 376));
        return;
    }
    store<U64>(arg4, 0, load<U64>(arg1, 0));
    recordwriters432((arg4 + 8u), (arg1 + 8u));
    store<U32>(arg4, 308, load<U32>(arg1, 308));
    store<U64>(arg4, 300, load<U64>(arg1, 300));
    store<U64>(arg4, 292, load<U64>(arg1, 292));
    store<U64>(arg4, 284, load<U64>(arg1, 284));
    value4 = load<U32>(arg1, 312);
    store<U32>(arg1, 312, 0u);
    store<U32>(arg4, 312, value4);
    store<U64>(arg4, 320, load<U64>(arg1, 320));
    store<U64>(arg4, 328, load<U64>(arg1, 328));
    store<U64>(arg4, 336, load<U64>(arg1, 336));
    store<U64>(arg4, 344, load<U64>(arg1, 344));
    store<U64>(arg4, 352, load<U64>(arg1, 352));
    store<U64>(arg4, 360, load<U64>(arg1, 360));
    store<U64>(arg4, 368, load<U64>(arg1, 368));
    store<U64>(arg4, 376, load<U64>(arg1, 376));
    store<U64>(arg4, 384, load<U64>(arg3, 0));
    recordwriters432((arg4 + 392u), (arg2 - 376u));
    store<U32>(arg4, 692, load<U32>(arg3, 308));
    store<U64>(arg4, 684, load<U64>(arg3, 300));
    store<U64>(arg4, 676, load<U64>(arg3, 292));
    store<U64>(arg4, 668, load<U64>(arg3, 284));
    arg1 = load<U32>(arg3, 312);
    store<U32>(arg3, 312, 0u);
    store<U32>(arg4, 696, arg1);
    store<U64>(arg4, 704, load<U64>(arg3, 320));
    store<U64>(arg4, 712, load<U64>(arg3, 328));
    store<U64>(arg4, 720, load<U64>(arg3, 336));
    store<U64>(arg4, 728, load<U64>(arg3, 344));
    store<U64>(arg4, 736, load<U64>(arg3, 352));
    store<U64>(arg4, 744, load<U64>(arg3, 360));
    store<U64>(arg4, 752, load<U64>(arg3, 368));
    store<U64>(arg4, 760, load<U64>(arg3, 376));
    return;
done5:;
    if (S32(arg3) <= 8) {
        if (arg1 == arg2) goto done2;
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        recordwriters432((arg4 + 8u), (arg1 + 8u));
        store<U32>(arg4, 308, load<U32>(arg1, 308));
        store<U64>(arg4, 300, load<U64>(arg1, 300));
        store<U64>(arg4, 292, load<U64>(arg1, 292));
        store<U64>(arg4, 284, load<U64>(arg1, 284));
        arg3 = load<U32>(arg1, 312);
        store<U32>(arg1, 312, 0u);
        store<U32>(arg4, 312, arg3);
        store<U64>(arg4, 320, load<U64>(arg1, 320));
        store<U64>(arg4, 328, load<U64>(arg1, 328));
        store<U64>(arg4, 336, load<U64>(arg1, 336));
        store<U64>(arg4, 344, load<U64>(arg1, 344));
        store<U64>(arg4, 352, load<U64>(arg1, 352));
        store<U64>(arg4, 360, load<U64>(arg1, 360));
        store<U64>(arg4, 368, load<U64>(arg1, 368));
        store<U64>(arg4, 376, load<U64>(arg1, 376));
        arg3 = arg1 + 384u;
        word0 = arg3;
        if (word0 == arg2) goto done2;
        value4 = arg4;
        do {
            value6 = arg3;
            word0 = load<U32>(value4, 4);
            value5 = arg1;
            word0 = word0 < (load<U32>((value5 + 388u), 0u));
            arg1 = load<U8>((arg1 + 760u), 0u);
            arg1 = U32(arg1 == 255u) ? 4294967295u : arg1;
            arg3 = load<U8>((value4 + 376u), 0u);
            arg3 = U32(arg3 == 255u) ? 4294967295u : arg3;
            word1 = arg1 < arg3;
            if (U32(U32(arg1 == arg3) ? word0 : word1) == 1u) {
                store<U64>(value4, 384, load<U64>(value4, 0));
                recordwriters432((value4 + 392u), (value4 + 8u));
                store<U64>(value4, 684, load<U64>(value4, 300));
                store<U64>(value4, 676, load<U64>(value4, 292));
                store<U64>(value4, 668, load<U64>(value4, 284));
                value9 = load<U64>(value4, 308);
                store<U32>(value4, 312, 0u);
                store<U64>(value4, 692, value9);
                store<U64>(value4, 704, load<U64>(value4, 320));
                store<U64>(value4, 712, load<U64>(value4, 328));
                store<U64>(value4, 720, load<U64>(value4, 336));
                store<U64>(value4, 728, load<U64>(value4, 344));
                store<U64>(value4, 736, load<U64>(value4, 352));
                store<U64>(value4, 744, load<U64>(value4, 360));
                store<U64>(value4, 752, load<U64>(value4, 368));
                store<U64>(value4, 760, load<U64>(value4, 376));
                word0 = arg4;
                arg3 = value4;
                word1 = arg3;
                if (word1 == arg4) goto done12;
                do {
                    word0 = arg3;
                    arg1 = arg3 - 384u;
                    word1 = load<U32>(arg1, 4);
                    word1 = word1 < load<U32>(value5, 388);
                    value7 = load<U8>(value5, 760);
                    value7 = U32(value7 == 255u) ? 4294967295u : value7;
                    value8 = load<U8>(arg1, 376);
                    value8 = U32(value8 == 255u) ? 4294967295u : value8;
                    word2 = value7 < value8;
                    if (U32(U32(value7 == value8) ? word1 : word2) != 1u) goto done12;
                    store<U64>(arg3, 0, load<U64>(arg1, 0));
                    word0 = indirect518((arg3 + 8u), (arg3 - 376u));
                    store<U64>(arg3, 300, load<U64>(arg1, 300));
                    store<U64>(arg3, 292, load<U64>(arg1, 292));
                    store<U64>(arg3, 284, load<U64>(arg1, 284));
                    value9 = load<U64>(arg1, 308);
                    store<U32>(arg1, 312, 0u);
                    value7 = load<U32>(arg3, 312);
                    store<U64>(arg3, 308, value9);
                    if (value7) {
                        word0 = value7;
                        word1 = load<U32>(value7, 0);
                        word1 = load<U32>(word1, 4);
                        reinterpret_cast<void(*)(U32)>(word1)(word0);
                    }
                    store<U64>(arg3, 376, load<U64>(arg1, 376));
                    store<U64>(arg3, 368, load<U64>(arg1, 368));
                    store<U64>(arg3, 360, load<U64>(arg1, 360));
                    store<U64>(arg3, 352, load<U64>(arg1, 352));
                    store<U64>(arg3, 344, load<U64>(arg1, 344));
                    store<U64>(arg3, 336, load<U64>(arg1, 336));
                    store<U64>(arg3, 328, load<U64>(arg1, 328));
                    store<U64>(arg3, 320, load<U64>(arg1, 320));
                    arg3 = arg1;
                    word0 = arg3;
                } while (word0 != arg4);
                word0 = arg4;
            done12:;
                arg1 = word0;
                store<U64>(word0, 0, load<U64>(value6, 0));
                word0 = indirect518((arg1 + 8u), (value5 + 392u));
                store<U32>(arg1, 308, load<U32>(value5, 692));
                store<U64>(arg1, 300, load<U64>(value5, 684));
                store<U64>(arg1, 292, load<U64>(value5, 676));
                store<U64>(arg1, 284, load<U64>(value5, 668));
                value7 = load<U32>((value5 + 696u), 0u);
                store<U32>(value5, 696, 0u);
                arg3 = load<U32>(arg1, 312);
                store<U32>(arg1, 312, value7);
                if (arg3) {
                    word0 = arg3;
                    word1 = load<U32>(arg3, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                word0 = arg1 + 320u;
                goto done10;
            }
            store<U64>(value4, 384, load<U64>(value6, 0));
            recordwriters432((value4 + 392u), (value5 + 392u));
            store<U32>(value4, 692, load<U32>(value5, 692));
            store<U64>(value4, 684, load<U64>(value5, 684));
            store<U64>(value4, 676, load<U64>(value5, 676));
            store<U64>(value4, 668, load<U64>(value5, 668));
            arg1 = load<U32>((value5 + 696u), 0u);
            store<U32>(value5, 696, 0u);
            store<U32>(value4, 696, arg1);
            word0 = value4 + 704u;
        done10:;
            arg3 = word0;
            value4 = value4 + 384u;
            store<U64>(arg3, 56, load<U64>(value5, 760));
            store<U64>(arg3, 48, load<U64>(value5, 752));
            store<U64>(arg3, 40, load<U64>(value5, 744));
            store<U64>(arg3, 32, load<U64>(value5, 736));
            store<U64>(arg3, 24, load<U64>(value5, 728));
            store<U64>(arg3, 16, load<U64>(value5, 720));
            store<U64>(arg3, 8, load<U64>(value5, 712));
            store<U64>(arg3, 0, load<U64>(value5, 704));
            arg1 = value6;
            arg3 = arg1 + 384u;
            word0 = arg3;
        } while (word0 != arg2);
        goto done2;
    }
    value6 = arg3 >> 1;
    value5 = value6 * 384u;
    value4 = arg1 + value5;
    indirect945(arg1, value4, value6, arg4, value6);
    arg3 = arg3 - value6;
    indirect945(value4, arg2, arg3, (arg4 + value5), arg3);
    arg3 = value4;
    do {
        if (arg2 == arg3) {
            if (arg1 == value4) goto done2;
            do {
                store<U64>(arg4, 0, load<U64>(arg1, 0));
                recordwriters432((arg4 + 8u), (arg1 + 8u));
                store<U32>(arg4, 308, load<U32>(arg1, 308));
                store<U64>(arg4, 300, load<U64>(arg1, 300));
                store<U64>(arg4, 292, load<U64>(arg1, 292));
                store<U64>(arg4, 284, load<U64>(arg1, 284));
                arg2 = load<U32>(arg1, 312);
                store<U32>(arg1, 312, 0u);
                store<U32>(arg4, 312, arg2);
                store<U64>(arg4, 320, load<U64>(arg1, 320));
                store<U64>(arg4, 328, load<U64>(arg1, 328));
                store<U64>(arg4, 336, load<U64>(arg1, 336));
                store<U64>(arg4, 344, load<U64>(arg1, 344));
                store<U64>(arg4, 352, load<U64>(arg1, 352));
                store<U64>(arg4, 360, load<U64>(arg1, 360));
                store<U64>(arg4, 368, load<U64>(arg1, 368));
                store<U64>(arg4, 376, load<U64>(arg1, 376));
                arg4 = arg4 + 384u;
                arg1 = arg1 + 384u;
                word0 = arg1;
            } while (word0 != value4);
            goto done2;
        }
        word0 = load<U32>(arg1, 4);
        word0 = word0 < load<U32>(arg3, 4);
        value6 = load<U8>((arg3 + 376u), 0u);
        value6 = U32(value6 == 255u) ? 4294967295u : value6;
        value5 = load<U8>((arg1 + 376u), 0u);
        value5 = U32(value5 == 255u) ? 4294967295u : value5;
        word1 = value6 < value5;
        if (U32(U32(value5 == value6) ? word0 : word1) == 1u) {
            store<U64>(arg4, 0, load<U64>(arg3, 0));
            recordwriters432((arg4 + 8u), (arg3 + 8u));
            store<U32>(arg4, 308, load<U32>(arg3, 308));
            store<U64>(arg4, 300, load<U64>(arg3, 300));
            store<U64>(arg4, 292, load<U64>(arg3, 292));
            store<U64>(arg4, 284, load<U64>(arg3, 284));
            value6 = load<U32>(arg3, 312);
            store<U32>(arg3, 312, 0u);
            store<U32>(arg4, 312, value6);
            store<U64>(arg4, 320, load<U64>(arg3, 320));
            store<U64>(arg4, 328, load<U64>(arg3, 328));
            store<U64>(arg4, 336, load<U64>(arg3, 336));
            store<U64>(arg4, 344, load<U64>(arg3, 344));
            store<U64>(arg4, 352, load<U64>(arg3, 352));
            store<U64>(arg4, 360, load<U64>(arg3, 360));
            store<U64>(arg4, 368, load<U64>(arg3, 368));
            store<U64>(arg4, 376, load<U64>(arg3, 376));
            arg3 = arg3 + 384u;
            goto done19;
        }
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        recordwriters432((arg4 + 8u), (arg1 + 8u));
        store<U32>(arg4, 308, load<U32>(arg1, 308));
        store<U64>(arg4, 300, load<U64>(arg1, 300));
        store<U64>(arg4, 292, load<U64>(arg1, 292));
        store<U64>(arg4, 284, load<U64>(arg1, 284));
        value6 = load<U32>(arg1, 312);
        store<U32>(arg1, 312, 0u);
        store<U32>(arg4, 312, value6);
        store<U64>(arg4, 320, load<U64>(arg1, 320));
        store<U64>(arg4, 328, load<U64>(arg1, 328));
        store<U64>(arg4, 336, load<U64>(arg1, 336));
        store<U64>(arg4, 344, load<U64>(arg1, 344));
        store<U64>(arg4, 352, load<U64>(arg1, 352));
        store<U64>(arg4, 360, load<U64>(arg1, 360));
        store<U64>(arg4, 368, load<U64>(arg1, 368));
        store<U64>(arg4, 376, load<U64>(arg1, 376));
        arg1 = arg1 + 384u;
    done19:;
        arg4 = arg4 + 384u;
    } while (arg1 != value4);
    goto done3;
done4:;
    store<U64>(arg4, 0, load<U64>(arg1, 0));
    recordwriters432((arg4 + 8u), (arg1 + 8u));
    store<U32>(arg4, 308, load<U32>(arg1, 308));
    store<U64>(arg4, 300, load<U64>(arg1, 300));
    store<U64>(arg4, 292, load<U64>(arg1, 292));
    store<U64>(arg4, 284, load<U64>(arg1, 284));
    arg2 = load<U32>(arg1, 312);
    store<U32>(arg1, 312, 0u);
    store<U32>(arg4, 312, arg2);
    store<U64>(arg4, 320, load<U64>(arg1, 320));
    store<U64>(arg4, 328, load<U64>(arg1, 328));
    store<U64>(arg4, 336, load<U64>(arg1, 336));
    store<U64>(arg4, 344, load<U64>(arg1, 344));
    store<U64>(arg4, 352, load<U64>(arg1, 352));
    store<U64>(arg4, 360, load<U64>(arg1, 360));
    store<U64>(arg4, 368, load<U64>(arg1, 368));
    store<U64>(arg4, 376, load<U64>(arg1, 376));
    goto done2;
done3:;
    if (arg2 == arg3) goto done2;
    do {
        store<U64>(arg4, 0, load<U64>(arg3, 0));
        recordwriters432((arg4 + 8u), (arg3 + 8u));
        store<U32>(arg4, 308, load<U32>(arg3, 308));
        store<U64>(arg4, 300, load<U64>(arg3, 300));
        store<U64>(arg4, 292, load<U64>(arg3, 292));
        store<U64>(arg4, 284, load<U64>(arg3, 284));
        arg1 = load<U32>(arg3, 312);
        store<U32>(arg3, 312, 0u);
        store<U32>(arg4, 312, arg1);
        store<U64>(arg4, 320, load<U64>(arg3, 320));
        store<U64>(arg4, 328, load<U64>(arg3, 328));
        store<U64>(arg4, 336, load<U64>(arg3, 336));
        store<U64>(arg4, 344, load<U64>(arg3, 344));
        store<U64>(arg4, 352, load<U64>(arg3, 352));
        store<U64>(arg4, 360, load<U64>(arg3, 360));
        store<U64>(arg4, 368, load<U64>(arg3, 368));
        store<U64>(arg4, 376, load<U64>(arg3, 376));
        arg4 = arg4 + 384u;
        arg3 = arg3 + 384u;
        word0 = arg3;
    } while (word0 != arg2);
done2:;
}

// 原函式 1962
void indirect1962(U32 arg1, U32 arg2, U64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 frame = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(32);
    value8 = 4294967295u;
    browserhooks846((frame + 16u), U32(arg3), (U32((arg3 >> (32ull & 63)))), 4294967295u);
    store<U8>(frame, 8, 0u);
    store<U64>(frame, 0, 0ull);
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    if (!load<U32>(frame, 16)) {
        value16 = 4601969u;
        word0 = 0u;
        goto done2;
    }
    value4 = load<U32>(frame, 24);
    value16 = load<U32>(value4, 0);
    word0 = load<U32>(value4, 4);
done2:;
    value12 = word0;
    value3 = 5310128u;
    do {
        ++value8;
        value5 = frame + (value8 >> 3);
        value9 = load<U8>(value5, 0);
        word0 = value9;
        value11 = 1u << ((value8 & 7u) & 31);
        word1 = value11;
        if ((word0 & word1)) goto done6;
        value4 = load<U32>(value3, 84);
        value19 = value4 & 1u;
        word0 = value19;
        value13 = load<U32>(value3, 80);
        word1 = value13;
        if (word0 | word1) {
            value4 = arg2 + U32(S32(value4) >> (1 & 31));
            word0 = value4;
            if (value19) {
                word1 = load<U32>(value4, 0) + value13;
                word1 = load<U32>(word1, 0);
                goto done8;
            }
            word1 = value13;
        done8:;
            if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done6;
        }
        arg3 = load<U64>(value3, 0);
        if (value12 != (U32((arg3 >> (32ull & 63))))) goto done6;
        if (value12) {
            if (comparebytes(value16, U32(arg3), value12)) goto done6;
        }
        store<U8>(value5, 0, (value9 | value11));
        value4 = value7 + 1u;
        word0 = value4;
        if (word0 > value6) {
            value5 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value5;
                value5 = value6 << 1;
            } while (value4 > value6);
            word0 = allocblock((value6 << 2));
            value5 = copymemory(word0, value10, (value7 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value5);
            store<U32>(arg1, 4, value6);
            value10 = value5;
        }
        store<U32>((value10 + (value7 << 2)), 0u, value3);
        store<U32>(arg1, 0, value4);
        value7 = value4;
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done4;
    done6:;
        value3 = value3 + 88u;
        word0 = value3;
    } while (word0 != 5311976u);
    value19 = arg2 - 25347u;
    value8 = 5311984u;
    value3 = 20u;
    value13 = value7;
repeat13:;
    ++value3;
    value4 = frame + (value3 >> 3);
    value7 = load<U8>(value4, 0);
    word0 = value7;
    value5 = 1u << ((value3 & 7u) & 31);
    word1 = value5;
    if ((word0 & word1)) goto done14;
    if (load<U8>(value8, 8)) {
        word0 = load<U32>(value19, 0);
        if (!load<U8>(word0, 6)) goto done14;
    }
    arg3 = load<U64>(value8, 0);
    if (value12 != (U32((arg3 >> (32ull & 63))))) goto done14;
    if (value12) {
        if (comparebytes(value16, U32(arg3), value12)) goto done14;
    }
    store<U8>(value4, 0, (value5 | value7));
    value4 = value13 + 1u;
    word0 = value4;
    if (word0 > value6) {
        value5 = value6 ? (value6 << 1) : 16u;
        do {
            value6 = value5;
            value5 = value6 << 1;
        } while (value4 > value6);
        word0 = allocblock((value6 << 2));
        value7 = copymemory(word0, value10, (value13 << 2));
        freeblock(value10);
        store<U32>(arg1, 8, value7);
        store<U32>(arg1, 4, value6);
        value10 = value7;
    }
    store<U32>((value10 + (value13 << 2)), 0u, value8);
    store<U32>(arg1, 0, value4);
    ++value14;
    word0 = value14;
    if (word0 > 9u) goto done12;
    value8 = value8 + 80u;
    word0 = value8;
    if (word0 == 5315584u) goto done12;
    value13 = value4;
    goto repeat13;
done14:;
    value8 = value8 + 80u;
    word0 = value8;
    if (word0 != 5315584u) goto repeat13;
    value4 = value13;
done12:;
    if (value14 > 9u) goto done4;
    value5 = 5310128u;
    value9 = 4294967295u;
    do {
        ++value9;
        value11 = frame + (value9 >> 3);
        value17 = load<U8>(value11, 0);
        word0 = value17;
        value18 = 1u << ((value9 & 7u) & 31);
        if ((word0 & value18)) goto done20;
        value7 = load<U32>(value5, 84);
        value8 = value7 & 1u;
        word0 = value8;
        value3 = load<U32>(value5, 80);
        word1 = value3;
        if (word0 | word1) {
            value7 = arg2 + U32(S32(value7) >> (1 & 31));
            word0 = value7;
            if (value8) {
                word1 = load<U32>(value7, 0) + value3;
                word1 = load<U32>(word1, 0);
                goto done22;
            }
            word1 = value3;
        done22:;
            if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done20;
        }
        if (!value12) goto done20;
        word0 = load<U32>((value5 + 64u), 0u);
        value7 = load<U8>(value5, 71);
        value3 = S32(S8(value7)) < 0;
        value7 = value3 ? word0 : value7;
        word0 = load<U32>(value5, 60);
        value13 = value3 ? word0 : (value5 + 60u);
        value8 = 0u;
        value3 = 0u;
        do {
            if (value3 >= value7) goto done20;
            word1 = load<U8>((value8 + value16), 0u);
            value3 = recordreaders492((value3 + value13), word1, (value7 - value3));
            word0 = value3;
            if (!word0) goto done20;
            value3 = value3 - value13;
            word0 = value3;
            if (word0 == 4294967295u) goto done20;
            ++value3;
            ++value8;
            word0 = value8;
        } while (word0 != value12);
        word0 = load<U8>(value13, 0);
        if (word0 != U32(load<U8>(value16, 0))) goto done20;
        if (value3 != value7) goto done20;
        store<U8>(value11, 0, (value17 | value18));
        value7 = value4 + 1u;
        word0 = value7;
        if (word0 > value6) {
            value3 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value3;
                value3 = value6 << 1;
            } while (value6 < value7);
            word0 = allocblock((value6 << 2));
            value3 = copymemory(word0, value10, (value4 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value3);
            store<U32>(arg1, 4, value6);
            value10 = value3;
        }
        store<U32>((value10 + (value4 << 2)), 0u, value5);
        store<U32>(arg1, 0, value7);
        value4 = value7;
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done4;
    done20:;
        value5 = value5 + 88u;
        word0 = value5;
    } while (word0 != 5311976u);
    value9 = 5311984u;
    value13 = 20u;
    value7 = value4;
repeat27:;
    ++value13;
    value11 = frame + (value13 >> 3);
    value17 = load<U8>(value11, 0);
    word0 = value17;
    value18 = 1u << ((value13 & 7u) & 31);
    if ((word0 & value18)) goto done28;
    if (load<U8>(value9, 8)) {
        word0 = load<U32>(value19, 0);
        if (!load<U8>(word0, 6)) goto done28;
    }
    if (!value12) goto done28;
    word0 = load<U32>((value9 + 64u), 0u);
    value4 = load<U8>(value9, 71);
    value3 = S32(S8(value4)) < 0;
    value4 = value3 ? word0 : value4;
    word0 = load<U32>(value9, 60);
    value5 = value3 ? word0 : (value9 + 60u);
    value8 = 0u;
    value3 = 0u;
    do {
        if (value3 >= value4) goto done28;
        word1 = load<U8>((value8 + value16), 0u);
        value3 = recordreaders492((value3 + value5), word1, (value4 - value3));
        word0 = value3;
        if (!word0) goto done28;
        value3 = value3 - value5;
        word0 = value3;
        if (word0 == 4294967295u) goto done28;
        ++value3;
        ++value8;
        word0 = value8;
    } while (word0 != value12);
    word0 = load<U8>(value5, 0);
    if (word0 != U32(load<U8>(value16, 0))) goto done28;
    if (value3 != value4) goto done28;
    store<U8>(value11, 0, (value17 | value18));
    value4 = value7 + 1u;
    word0 = value4;
    if (word0 > value6) {
        value3 = value6 ? (value6 << 1) : 16u;
        do {
            value6 = value3;
            value3 = value6 << 1;
        } while (value4 > value6);
        word0 = allocblock((value6 << 2));
        value3 = copymemory(word0, value10, (value7 << 2));
        freeblock(value10);
        store<U32>(arg1, 8, value3);
        store<U32>(arg1, 4, value6);
        value10 = value3;
    }
    store<U32>((value10 + (value7 << 2)), 0u, value9);
    store<U32>(arg1, 0, value4);
    ++value14;
    word0 = value14;
    if (word0 > 9u) goto done26;
    value9 = value9 + 80u;
    word0 = value9;
    if (word0 == 5315584u) goto done26;
    value7 = value4;
    goto repeat27;
done28:;
    value9 = value9 + 80u;
    word0 = value9;
    if (word0 != 5315584u) goto repeat27;
    value4 = value7;
done26:;
    if (value14 > 9u) goto done4;
    value3 = 5310128u;
    value8 = 4294967295u;
    do {
        value7 = value4;
        ++value8;
        value17 = frame + (value8 >> 3);
        value13 = load<U8>(value17, 0);
        word0 = value13;
        value11 = 1u << ((value8 & 7u) & 31);
        word1 = value11;
        if (!(word0 & word1)) {
            do {
                value4 = load<U32>(value3, 84);
                value9 = value4 & 1u;
                word0 = value9;
                value5 = load<U32>(value3, 80);
                word1 = value5;
                if (!(word0 | word1)) goto done40;
                value4 = arg2 + U32(S32(value4) >> (1 & 31));
                word0 = value4;
                if (value9) {
                    word1 = load<U32>(value4, 0) + value5;
                    word1 = load<U32>(word1, 0);
                    goto done41;
                }
                word1 = value5;
            done41:;
                if (reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done40;
                value4 = value7;
                goto done37;
            done40:;
                if (value12) {
                    value5 = load<U32>(value3, 4);
                    word0 = value5;
                    if (S32(word0) < S32(value12)) goto done43;
                    value4 = load<U32>(value3, 0);
                    value18 = value4 + value5;
                    value20 = U32(load<U8>(value16, 0));
                    value9 = value4;
                    do {
                        value5 = (value5 - value12) + 1u;
                        word0 = value5;
                        if (!word0) {
                            value4 = value7;
                            goto done37;
                        }
                        value5 = recordreaders492(value9, value20, value5);
                        word0 = value5;
                        if (!word0) {
                            value4 = value7;
                            goto done37;
                        }
                        if (!comparebytes(value5, value16, value12)) goto done45;
                        value9 = value5 + 1u;
                        value5 = value18 - value9;
                        word0 = value5;
                    } while (S32(word0) >= S32(value12));
                    value4 = value7;
                    goto done37;
                done45:;
                    if (value5 == value18) {
                        value4 = value7;
                        goto done37;
                    }
                    if (value4 != value5) {
                        value4 = value7;
                        goto done37;
                    }
                    store<U8>(value17, 0, (value11 | value13));
                    value4 = value7 + 1u;
                    word0 = value4;
                    if (word0 > value6) {
                        value5 = value6 ? (value6 << 1) : 16u;
                        do {
                            value6 = value5;
                            value5 = value6 << 1;
                        } while (value4 > value6);
                        word0 = allocblock((value6 << 2));
                        value5 = copymemory(word0, value10, (value7 << 2));
                        freeblock(value10);
                        store<U32>(arg1, 8, value5);
                        store<U32>(arg1, 4, value6);
                        value10 = value5;
                    }
                    store<U32>((value10 + (value7 << 2)), 0u, value3);
                    store<U32>(arg1, 0, value4);
                    ++value14;
                    word0 = value14;
                    if (word0 > 9u) goto done4;
                    goto done37;
                }
                value3 = value3 + 88u;
                word0 = value3;
                if (word0 == 5311976u) goto done33;
                goto done42;
            done43:;
                value3 = value3 + 88u;
                word0 = value3;
                if (word0 != 5311976u) goto done42;
                value8 = 20u;
                value4 = value7;
                word0 = 5311984u;
                goto done35;
            done42:;
                ++value8;
                value17 = frame + (value8 >> 3);
                value13 = load<U8>(value17, 0);
                word0 = value13;
                value11 = 1u << ((value8 & 7u) & 31);
                word1 = value11;
            } while (!(word0 & word1));
            value4 = value7;
            goto done37;
        }
    done37:;
        value3 = value3 + 88u;
        word0 = value3;
    } while (word0 != 5311976u);
    if (value12) {
        value8 = 20u;
        word0 = 5311984u;
    done35:;
        value5 = word0;
    repeat53:;
        do {
            ++value8;
            value11 = frame + (value8 >> 3);
            value17 = load<U8>(value11, 0);
            word0 = value17;
            value18 = 1u << ((value8 & 7u) & 31);
            if ((word0 & value18)) goto done55;
            if (load<U8>(value5, 8)) {
                word0 = load<U32>(value19, 0);
                if (!load<U8>(word0, 6)) goto done55;
            }
            value3 = load<U32>(value5, 4);
            word0 = value3;
            if (S32(word0) < S32(value12)) goto done55;
            value7 = load<U32>(value5, 0);
            value13 = value7 + value3;
            value20 = U32(load<U8>(value16, 0));
            value9 = value7;
            do {
                value3 = (value3 - value12) + 1u;
                word0 = value3;
                if (!word0) goto done55;
                value3 = recordreaders492(value9, value20, value3);
                word0 = value3;
                if (!word0) goto done55;
                if (!comparebytes(value3, value16, value12)) goto branch58;
                value9 = value3 + 1u;
                value3 = value13 - value9;
                word0 = value3;
            } while (S32(word0) >= S32(value12));
            goto done55;
        branch58:;
            if (value3 == value13) goto done55;
            if (value3 != value7) goto done55;
            store<U8>(value11, 0, (value17 | value18));
            value7 = value4 + 1u;
            word0 = value7;
            if (word0 > value6) {
                value3 = value6 ? (value6 << 1) : 16u;
                do {
                    value6 = value3;
                    value3 = value6 << 1;
                } while (value6 < value7);
                word0 = allocblock((value6 << 2));
                value3 = copymemory(word0, value10, (value4 << 2));
                freeblock(value10);
                store<U32>(arg1, 8, value3);
                store<U32>(arg1, 4, value6);
                value10 = value3;
            }
            store<U32>((value10 + (value4 << 2)), 0u, value5);
            store<U32>(arg1, 0, value7);
            ++value14;
            word0 = value14;
            if (word0 > 9u) goto done33;
            value4 = value7;
            value5 = value5 + 80u;
            word0 = value5;
            if (word0 == 5315584u) goto done33;
            goto repeat53;
        done55:;
            value5 = value5 + 80u;
            word0 = value5;
        } while (word0 != 5315584u);
    }
    value7 = value4;
done33:;
    if (value14 > 9u) goto done4;
    value5 = 5310128u;
    value9 = 4294967295u;
    do {
        ++value9;
        value11 = frame + (value9 >> 3);
        value17 = load<U8>(value11, 0);
        word0 = value17;
        value18 = 1u << ((value9 & 7u) & 31);
        if ((word0 & value18)) goto done62;
        value4 = load<U32>(value5, 84);
        value8 = value4 & 1u;
        word0 = value8;
        value3 = load<U32>(value5, 80);
        word1 = value3;
        if (word0 | word1) {
            value4 = arg2 + U32(S32(value4) >> (1 & 31));
            word0 = value4;
            if (value8) {
                word1 = load<U32>(value4, 0) + value3;
                word1 = load<U32>(word1, 0);
                goto done64;
            }
            word1 = value3;
        done64:;
            if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done62;
        }
        if (value12) {
            word0 = load<U32>((value5 + 64u), 0u);
            value4 = load<U8>(value5, 71);
            value3 = S32(S8(value4)) < 0;
            value4 = value3 ? word0 : value4;
            word0 = load<U32>(value5, 60);
            value13 = value3 ? word0 : (value5 + 60u);
            value8 = 0u;
            value3 = 0u;
            do {
                if (value3 >= value4) goto done62;
                word1 = load<U8>((value8 + value16), 0u);
                value3 = recordreaders492((value3 + value13), word1, (value4 - value3));
                word0 = value3;
                if (!word0) goto done62;
                value3 = value3 - value13;
                word0 = value3;
                if (word0 == 4294967295u) goto done62;
                ++value3;
                ++value8;
                word0 = value8;
            } while (word0 != value12);
        }
        store<U8>(value11, 0, (value17 | value18));
        value4 = value7 + 1u;
        word0 = value4;
        if (word0 > value6) {
            value3 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value3;
                value3 = value6 << 1;
            } while (value4 > value6);
            word0 = allocblock((value6 << 2));
            value3 = copymemory(word0, value10, (value7 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value3);
            store<U32>(arg1, 4, value6);
            value10 = value3;
        }
        store<U32>((value10 + (value7 << 2)), 0u, value5);
        store<U32>(arg1, 0, value4);
        value7 = value4;
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done4;
    done62:;
        value5 = value5 + 88u;
        word0 = value5;
    } while (word0 != 5311976u);
    value11 = 5311984u;
    value13 = 20u;
    value4 = value7;
repeat70:;
    ++value13;
    value9 = frame + (value13 >> 3);
    value17 = load<U8>(value9, 0);
    word0 = value17;
    value18 = 1u << ((value13 & 7u) & 31);
    if ((word0 & value18)) goto done71;
    if (load<U8>(value11, 8)) {
        word0 = load<U32>(value19, 0);
        if (!load<U8>(word0, 6)) goto done71;
    }
    if (value12) {
        word0 = load<U32>((value11 + 64u), 0u);
        value7 = load<U8>(value11, 71);
        value3 = S32(S8(value7)) < 0;
        value7 = value3 ? word0 : value7;
        word0 = load<U32>(value11, 60);
        value5 = value3 ? word0 : (value11 + 60u);
        value8 = 0u;
        value3 = 0u;
        do {
            if (value3 >= value7) goto done71;
            word1 = load<U8>((value8 + value16), 0u);
            value3 = recordreaders492((value3 + value5), word1, (value7 - value3));
            word0 = value3;
            if (!word0) goto done71;
            value3 = value3 - value5;
            word0 = value3;
            if (word0 == 4294967295u) goto done71;
            ++value3;
            ++value8;
            word0 = value8;
        } while (word0 != value12);
    }
    store<U8>(value9, 0, (value17 | value18));
    value8 = value4 + 1u;
    word0 = value8;
    if (word0 > value6) {
        value3 = value6 ? (value6 << 1) : 16u;
        do {
            value6 = value3;
            value3 = value6 << 1;
        } while (value6 < value8);
        word0 = allocblock((value6 << 2));
        value7 = copymemory(word0, value10, (value4 << 2));
        freeblock(value10);
        store<U32>(arg1, 8, value7);
        store<U32>(arg1, 4, value6);
        value10 = value7;
    }
    store<U32>((value10 + (value4 << 2)), 0u, value11);
    store<U32>(arg1, 0, value8);
    ++value14;
    word0 = value14;
    if (word0 > 9u) goto done69;
    value11 = value11 + 80u;
    word0 = value11;
    if (word0 == 5315584u) goto done69;
    value4 = value8;
    goto repeat70;
done71:;
    value11 = value11 + 80u;
    word0 = value11;
    if (word0 != 5315584u) goto repeat70;
    value8 = value4;
done69:;
    if (value14 > 9u) goto done4;
    value9 = 5310128u;
    value11 = 4294967295u;
    do {
        ++value11;
        value13 = frame + (value11 >> 3);
        value17 = load<U8>(value13, 0);
        word0 = value17;
        value18 = 1u << ((value11 & 7u) & 31);
        if ((word0 & value18)) goto done78;
        value4 = load<U32>(value9, 84);
        value7 = value4 & 1u;
        word0 = value7;
        value3 = load<U32>(value9, 80);
        word1 = value3;
        if (word0 | word1) {
            value4 = arg2 + U32(S32(value4) >> (1 & 31));
            word0 = value4;
            if (value7) {
                word1 = load<U32>(value4, 0) + value3;
                word1 = load<U32>(word1, 0);
                goto done80;
            }
            word1 = value3;
        done80:;
            if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done78;
        }
        if (value12) {
            arg3 = load<U64>(value9, 0);
            value4 = U32((arg3 >> (32ull & 63)));
            value7 = U32(arg3);
            value5 = 0u;
            value3 = 0u;
            do {
                if (value3 >= value4) goto done78;
                word1 = load<U8>((value5 + value16), 0u);
                value3 = recordreaders492((value3 + value7), word1, (value4 - value3));
                word0 = value3;
                if (!word0) goto done78;
                value3 = value3 - value7;
                word0 = value3;
                if (word0 == 4294967295u) goto done78;
                ++value3;
                ++value5;
                word0 = value5;
            } while (word0 != value12);
        }
        store<U8>(value13, 0, (value17 | value18));
        value4 = value8 + 1u;
        word0 = value4;
        if (word0 > value6) {
            value3 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value3;
                value3 = value6 << 1;
            } while (value4 > value6);
            word0 = allocblock((value6 << 2));
            value7 = copymemory(word0, value10, (value8 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value7);
            store<U32>(arg1, 4, value6);
            value10 = value7;
        }
        store<U32>((value10 + (value8 << 2)), 0u, value9);
        store<U32>(arg1, 0, value4);
        value8 = value4;
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done4;
    done78:;
        value9 = value9 + 88u;
        word0 = value9;
    } while (word0 != 5311976u);
    value11 = 5311984u;
    value9 = 20u;
    do {
        if (value12) {
            do {
                ++value9;
                value17 = frame + (value9 >> 3);
                value7 = load<U8>(value17, 0);
                word0 = value7;
                value4 = 1u << ((value9 & 7u) & 31);
                word1 = value4;
                if ((word0 & word1)) goto done91;
                if (load<U8>(value11, 8)) {
                    word0 = load<U32>(value19, 0);
                    if (!load<U8>(word0, 6)) goto done91;
                }
                arg3 = load<U64>(value11, 0);
                value13 = U32((arg3 >> (32ull & 63)));
                value18 = U32(arg3);
                value5 = 0u;
                value3 = 0u;
                do {
                    if (value3 >= value13) goto done91;
                    word1 = load<U8>((value5 + value16), 0u);
                    value3 = recordreaders492((value3 + value18), word1, (value13 - value3));
                    word0 = value3;
                    if (!word0) goto done91;
                    value3 = value3 - value18;
                    word0 = value3;
                    if (word0 == 4294967295u) goto done91;
                    ++value3;
                    ++value5;
                    word0 = value5;
                } while (word0 != value12);
                goto done87;
            done91:;
                value11 = value11 + 80u;
                word0 = value11;
            } while (word0 != 5315584u);
            goto done88;
        }
        do {
            ++value9;
            value17 = frame + (value9 >> 3);
            value7 = load<U8>(value17, 0);
            word0 = value7;
            value4 = 1u << ((value9 & 7u) & 31);
            word1 = value4;
            if (!(word0 & word1)) {
                if (!load<U8>(value11, 8)) goto done87;
                word0 = load<U32>(value19, 0);
                if (load<U8>(word0, 6)) goto done87;
            }
            value11 = value11 + 80u;
            word0 = value11;
        } while (word0 != 5315584u);
    done88:;
        value5 = value8;
        goto done86;
    done87:;
        store<U8>(value17, 0, (value4 | value7));
        value5 = value8 + 1u;
        word0 = value5;
        if (word0 > value6) {
            value3 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value3;
                value3 = value6 << 1;
            } while (value5 > value6);
            word0 = allocblock((value6 << 2));
            value4 = copymemory(word0, value10, (value8 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value4);
            store<U32>(arg1, 4, value6);
            value10 = value4;
        }
        store<U32>((value10 + (value8 << 2)), 0u, value11);
        store<U32>(arg1, 0, value5);
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done86;
        value8 = value5;
        value11 = value11 + 80u;
        word0 = value11;
    } while (word0 != 5315584u);
done86:;
    if (value12) goto done4;
    if (value14 > 9u) goto done4;
    value16 = 5310128u;
    value8 = 4294967295u;
    do {
        ++value8;
        value7 = frame + (value8 >> 3);
        value3 = load<U8>(value7, 0);
        word0 = value3;
        value9 = 1u << ((value8 & 7u) & 31);
        word1 = value9;
        if ((word0 & word1)) goto done99;
        value4 = load<U32>(value16, 84);
        value13 = value4 & 1u;
        word0 = value13;
        value11 = load<U32>(value16, 80);
        word1 = value11;
        if (word0 | word1) {
            value4 = arg2 + U32(S32(value4) >> (1 & 31));
            word0 = value4;
            if (value13) {
                word1 = load<U32>(value4, 0) + value11;
                word1 = load<U32>(word1, 0);
                goto done101;
            }
            word1 = value11;
        done101:;
            if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done99;
        }
        store<U8>(value7, 0, (value3 | value9));
        value4 = value5 + 1u;
        word0 = value4;
        if (word0 > value6) {
            value12 = value6 ? (value6 << 1) : 16u;
            do {
                value6 = value12;
                value12 = value6 << 1;
            } while (value4 > value6);
            word0 = allocblock((value6 << 2));
            value7 = copymemory(word0, value10, (value5 << 2));
            freeblock(value10);
            store<U32>(arg1, 8, value7);
            store<U32>(arg1, 4, value6);
            value10 = value7;
        }
        store<U32>((value10 + (value5 << 2)), 0u, value16);
        store<U32>(arg1, 0, value4);
        value5 = value4;
        ++value14;
        word0 = value14;
        if (word0 > 9u) goto done4;
    done99:;
        value16 = value16 + 88u;
        word0 = value16;
    } while (word0 != 5311976u);
    value3 = 5311984u;
    value12 = 20u;
    value9 = value5;
repeat104:;
    ++value12;
    arg2 = frame + (value12 >> 3);
    value4 = load<U8>(arg2, 0);
    word0 = value4;
    value7 = 1u << ((value12 & 7u) & 31);
    word1 = value7;
    if ((word0 & word1)) goto done105;
    if (load<U8>(value3, 8)) {
        word0 = load<U32>(value19, 0);
        if (!load<U8>(word0, 6)) goto done105;
    }
    store<U8>(arg2, 0, (value4 | value7));
    arg2 = value9 + 1u;
    word0 = arg2;
    if (word0 > value6) {
        value8 = value6 ? (value6 << 1) : 16u;
        do {
            value6 = value8;
            value8 = value6 << 1;
        } while (arg2 > value6);
        word0 = allocblock((value6 << 2));
        value4 = copymemory(word0, value10, (value9 << 2));
        freeblock(value10);
        store<U32>(arg1, 8, value4);
        store<U32>(arg1, 4, value6);
        value10 = value4;
    }
    store<U32>((value10 + (value9 << 2)), 0u, value3);
    store<U32>(arg1, 0, arg2);
    ++value14;
    word0 = value14;
    if (word0 > 9u) goto done4;
    value3 = value3 + 80u;
    word0 = value3;
    if (word0 == 5315584u) goto done4;
    value9 = arg2;
    goto repeat104;
done105:;
    value3 = value3 + 80u;
    word0 = value3;
    if (word0 != 5315584u) goto repeat104;
done4:;
    freeblock(load<U32>(frame, 24));
    clientmem::popframe(frame, 32);
}

// 原函式 1963
U32 indirect1963() {
    U32 value0 = 0, value1 = 0;
    value1 = 1u;
    if (load<U32>(5693140u, 0) == 1u) {
        value0 = load<U32>(5693160u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5693948u, 0) == 1u) {
        value0 = load<U32>(5693968u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5694756u, 0) == 1u) {
        value0 = load<U32>(5694776u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5695564u, 0) == 1u) {
        value0 = load<U32>(5695584u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5696372u, 0) == 1u) {
        value0 = load<U32>(5696392u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5697180u, 0) == 1u) {
        value0 = load<U32>(5697200u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5697988u, 0) == 1u) {
        value0 = load<U32>(5698008u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5698796u, 0) == 1u) {
        value0 = load<U32>(5698816u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5699604u, 0) == 1u) {
        value0 = load<U32>(5699624u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5700412u, 0) == 1u) {
        value0 = load<U32>(5700432u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5701220u, 0) == 1u) {
        value0 = load<U32>(5701240u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    if (load<U32>(5702028u, 0) == 1u) {
        value0 = load<U32>(5702048u, 0);
        if (!value0) goto done2;
        if (reinterpret_cast<U32(*)()>(value0)()) goto done2;
    }
    value1 = 0u;
done2:;
    return value1;
}

// 原函式 1965
void indirect1965(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    arg1 = load<U32>(arg2, 16);
    store<U32>(arg2, 16, 0u);
    if (arg1) {
        arg2 = load<U8>(arg1, 20);
        if (arg2 != 255u) {
            word0 = frame + 8u;
            word1 = arg1;
            word2 = load<U32>(((arg2 << 2) + 4554180u), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        freeblock(arg1);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 1966
void indirect1966(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    F64 time_ms;
    F64 time_ms2;
    frame = clientmem::pushframe(16);
    value7 = load<U32>(arg1, 4);
    word0 = (load<U32>(((arg2 << 2) + 443168u), 0u)) + 5774512u;
    word0 = load<U8>(word0, 0);
    if (!(word0 | U32(load<U8>(5774533u, 0)))) {
        word0 = load<U32>(arg1, 0);
        if (!load<U8>(word0, 0)) goto done2;
    }
    arg2 = load<U32>(5438096u, 0);
    if (arg2 == 5981240u) goto done2;
    word1 = load<U32>(value7, 0);
    value4 = load<U32>(word1, 1388);
    if (arg2 == (value4 + 25376u)) goto done2;
    if (arg2 == (value4 + 26208u)) goto done2;
    if (arg2 == 5982024u) goto done2;
    if (arg2 == 5982680u) goto done2;
    if ((U32(load<U8>(5984005u, 0)) & 1u)) goto done2;
    if (arg2) {
        word1 = load<U32>(arg2, 0);
        word1 = load<U32>(word1, 12);
        if (reinterpret_cast<U32(*)(U32)>(word1)(arg2)) goto done2;
    }
    arg2 = load<U32>(arg1, 8);
    value6 = arg2 + arg3;
    if (!load<U8>(value6, 0)) goto done2;
    value8 = arg2 + arg4;
    if (!load<U8>(value8, 0)) goto done2;
    arg2 = load<U32>(arg1, 12);
    value4 = load<U32>(arg2, 0);
    if (load<U32>(value4, 4) == arg4) goto done2;
    word0 = load<U32>(arg2, 4) + arg4;
    if (!load<U8>(word0, 0)) goto done2;
    word0 = load<U32>(arg2, 8) + (arg4 << 2);
    arg2 = load<U32>(word0, 0);
    if (!arg2) goto done5;
    word0 = load<U8>(arg2, 0);
    if (word0 != U32(load<U8>(value4, 0))) goto done5;
    word0 = load<U8>(arg2, 1);
    if (word0 == U32(load<U8>(value4, 1))) goto done2;
done5:;
    word0 = load<U32>(arg1, 16);
    if (load<U8>(word0, 0)) goto done2;
    word0 = load<U32>(arg1, 20);
    if (load<U8>(word0, 0)) goto done2;
    arg2 = 0u;
    store<U8>(load<U32>(arg1, 24), 0u, 0u);
    store<U8>(value6, 0, 0u);
    store<U8>(value8, 0, 0u);
    value6 = arg4 << 2;
    word0 = value6 + load<U32>(arg1, 28);
    if (!load<U32>(word0, 0)) goto done6;
    time_ms = clockms();
    word0 = load<U32>(arg1, 28) + value6;
    value4 = load<U32>(word0, 0);
    store<F64>(value4, 320, (time_ms + 2000.0));
    store<U32>(value4, 328, arg3);
    if (U32(load<U8>(value4, 376)) == 6u) goto done6;
    store<U8>(value4, 376, 6u);
done6:;
    value4 = load<U32>(value7, 0);
    store<U8>(frame, 8, arg3);
    word1 = load<U32>(arg1, 32);
    store<U16>(frame, 9, U32(load<U16>(word1, 0)));
    store<U8>(frame, 11, arg4);
    word0 = frame;
    word1 = load<U32>(arg1, 28) + value6;
    arg3 = load<U32>(word1, 0);
    if (arg3) {
        word1 = load<U16>(arg3, 0);
        goto done7;
    }
    word1 = 0u;
done7:;
    store<U16>(word0, 12, word1);
    owners1968(value4, (frame + 8u));
    time_ms2 = clockms();
    arg1 = load<U32>(arg1, 32);
    store<F64>(arg1, 320, (time_ms2 + 2000.0));
    store<U32>(arg1, 328, arg4);
    if (U32(load<U8>(arg1, 376)) == 6u) goto done2;
    store<U8>(arg1, 376, 6u);
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1969
void indirect1969(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1, word2;
    F32 value6 = 0, real1;
    F32 minimum;
    frame = clientmem::pushframe(112);
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 24, 0ull);
    store<U64>(frame, 16, 0ull);
    store<U64>(frame, 8, 0ull);
    value3 = load<U32>(5189044u, 0);
    if (value3) {
        value2 = load<U32>(5189052u, 0);
        value3 = value2 + (value3 * 384u);
        do {
            store<U32>(frame, 104, value2);
            value4 = load<U8>(value2, 376);
            word0 = value4;
            if (word0 == 255u) goto done2;
            store<U32>(frame, 56, (frame + 104u));
            word2 = load<U32>(((value4 << 2) + 4428868u), 0u);
            value4 = reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 56u), (value2 + 320u));
            word0 = value4;
            if (word0 > 19u) goto done5;
            if (U32(load<U8>(value2, 376)) < 2u) goto done5;
            store<U16>(((frame + 8u) + (value4 << 1)), 0u, U32(load<U16>(value2, 0)));
        done5:;
            value2 = value2 + 384u;
            word0 = value2;
        } while (word0 != value3);
    }
    if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
        browserhooks588();
        store<U8>(6245124u, 0, 1u);
    }
    value4 = 0u;
    value6 = load<F32>(6245092u, 0);
    minimum = __builtin_wasm_min_f32(value6, 1.0f);
    store<F32>(frame, 48, (U32(value6 < 0.0f) ? 0.0f : minimum));
    store<U32>(frame, 96, load<U32>(frame, 48));
    store<U64>(frame, 88, load<U64>(frame, 40));
    store<U64>(frame, 80, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 24));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    store<U64>(frame, 56, load<U64>(frame, 8));
    value3 = (input * 44u) + 6244120u;
    value2 = frame + 56u;
    do {
        value5 = value3 + (value4 << 1);
        word0 = load<U8>(value5, 0);
        word0 = word0 == U32(load<U8>(value2, 0));
        word1 = load<U8>(value5, 1);
        value5 = word0 & U32(word1 == U32(load<U8>(value2, 1)));
        if (!value5) goto branch8;
        value2 = value2 + 2u;
        ++value4;
        word0 = value4;
    } while (word0 != 20u);
branch8:;
    real1 = load<F32>(((input * 44u) + 6244160u), 0u);
    if (!U32(value5 & U32(real1 == load<F32>(frame, 96)))) {
        store<U64>(value3, 0, load<U64>(frame, 8));
        store<U32>(value3, 40, load<U32>(frame, 48));
        store<U64>(value3, 32, load<U64>(frame, 40));
        store<U64>(value3, 24, load<U64>(frame, 32));
        store<U64>(value3, 16, load<U64>(frame, 24));
        store<U64>(value3, 8, load<U64>(frame, 16));
        store<U8>(6245082u, 0, 1u);
        store<U8>(6245000u, 0, 1u);
        store<U8>((input + 6245001u), 0u, 1u);
    }
    clientmem::popframe(frame, 112);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1970
void indirect1970(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0, word1;
    U32 copydest;
    U32 word2, word3;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0;
    frame = clientmem::pushframe(240);
    value6 = (arg2 << 2) + 5471276u;
    if (!load<U32>(value6, 0)) goto done2;
    arg2 = U32(load<U8>(((arg2 << 1) + 5471356u), 0u));
    initpetals();
    initpetals();
    if (load<U8>(((arg2 * 40u) + 5716260u), 0u)) goto done2;
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    savecanvas(load<U32>(value5, 228));
    copydest = copymemory(((frame + 48u) | 4u), value5, 184u);
    word0 = load<U32>(arg1, 0);
    arg2 = load<U32>(word0, 0);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value8 + ((value9 * arg3) + (value10 * arg4))));
    value13 = load<F32>(arg2, 20);
    value14 = value13 * 0.0f;
    value11 = load<F32>(arg2, 4);
    value12 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value14 + ((value11 * 0.0f) + value12)));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + (value10 + (value9 * 0.0f))));
    store<F32>(arg2, 0, (value8 + (value9 + (value10 * 0.0f))));
    store<F32>(arg2, 20, (value13 + ((value11 * arg3) + (value12 * arg4))));
    store<F32>(arg2, 4, (value14 + (value11 + (value12 * 0.0f))));
    store<U8>(frame, 40, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 20, 0ull);
    store<U8>(frame, 16, 0u);
    store<U32>(frame, 12, 16777217u);
    store<U64>(frame, 4, 0ull);
    word0 = load<U32>(arg1, 4);
    arg3 = load<F32>(word0, 0);
    store<U8>(frame, 28, 1u);
    store<F32>(frame, 0, arg3);
    arg2 = load<U32>(value6, 0);
    word0 = arg2;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 0);
    word2 = frame;
    word3 = load<U32>(arg2, 0);
    word3 = load<U32>(word3, 168);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    arg1 = copymemory(value5, copydest, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done2:;
    clientmem::popframe(frame, 240);
}

// 原函式 1974
void indirect1974(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    F32 value9 = 0, value10 = 0, real0;
    switch (arg3) {
        case 0: goto done2;
        case 1: goto done6;
        case 2: goto done8;
        default: goto done7;
    }
done8:;
    arg3 = arg2 - 24u;
    value9 = load<F32>(arg3, 8);
    real0 = value9;
    value10 = load<F32>(arg1, 8);
    if (real0 != value10) {
        if (value9 < value10) goto done9;
        goto done4;
    }
    real0 = load<F32>(arg3, 0);
    if (!U32(real0 < load<F32>(arg1, 0))) goto done4;
done9:;
    store<U64>(arg4, 0, load<U64>(arg3, 0));
    store<U32>(arg4, 16, load<U32>(arg3, 16));
    store<U64>(arg4, 8, load<U64>(arg3, 8));
    arg2 = arg2 - 4u;
    arg3 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, 0u);
    store<U32>(arg4, 20, arg3);
    store<U64>(arg4, 24, load<U64>(arg1, 0));
    store<U64>(arg4, 32, load<U64>(arg1, 8));
    store<U32>(arg4, 40, load<U32>(arg1, 16));
    value4 = arg4 + 44u;
    word0 = arg1 + 20u;
    goto done3;
done7:;
    if (!(S32(arg3) > 8)) {
        if (arg1 == arg2) goto done2;
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        store<U32>(arg4, 16, load<U32>(arg1, 16));
        store<U64>(arg4, 8, load<U64>(arg1, 8));
        arg3 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, 0u);
        store<U32>(arg4, 20, arg3);
        arg3 = arg1 + 24u;
        if (arg3 == arg2) goto done2;
        value5 = arg4;
        do {
            value6 = arg1;
            arg1 = arg3;
            arg3 = value5;
            value5 = arg3 + 24u;
            value9 = load<F32>(value6, 32);
            real0 = value9;
            value10 = load<F32>((arg3 + 8u), 0u);
            if (real0 != value10) {
                if (value9 < value10) goto done14;
                goto done13;
            }
            real0 = load<F32>(arg1, 0);
            if (!U32(real0 < load<F32>(arg3, 0))) goto done13;
        done14:;
            store<U64>(value5, 0, load<U64>(arg3, 0));
            store<U32>(value5, 16, load<U32>(arg3, 16));
            store<U64>(value5, 8, load<U64>(arg3, 8));
            value4 = load<U32>(arg3, 20);
            store<U32>(arg3, 20, 0u);
            store<U32>(arg3, 44, value4);
            word0 = arg4;
            if (arg3 == arg4) goto done16;
            do {
                value9 = load<F32>(value6, 32);
                real0 = value9;
                value4 = arg3 - 24u;
                value10 = load<F32>((value4 + 8u), 0u);
                if (real0 != value10) {
                    if (value9 < value10) goto done18;
                    word0 = arg3;
                    goto done16;
                }
                real0 = load<F32>(arg1, 0);
                if (real0 < load<F32>(value4, 0)) goto done18;
                word0 = arg3;
                goto done16;
            done18:;
                store<U64>(arg3, 0, load<U64>(value4, 0));
                store<U32>(arg3, 16, load<U32>(value4, 16));
                store<U64>(arg3, 8, load<U64>(value4, 8));
                value7 = arg3 - 4u;
                value8 = load<U32>(value7, 0);
                store<U32>(value7, 0, 0u);
                value7 = load<U32>(arg3, 20);
                store<U32>(arg3, 20, value8);
                if (value7) {
                    word0 = value7;
                    word1 = load<U32>(value7, 0);
                    word1 = load<U32>(word1, 4);
                    reinterpret_cast<void(*)(U32)>(word1)(word0);
                }
                arg3 = value4;
                word0 = arg3;
            } while (word0 != arg4);
            word0 = arg4;
        done16:;
            value4 = word0;
            store<U64>(word0, 0, load<U64>(arg1, 0));
            store<U32>(value4, 16, load<U32>(arg1, 16));
            store<U64>(value4, 8, load<U64>(arg1, 8));
            value7 = load<U32>(value6, 44);
            store<U32>(value6, 44, 0u);
            arg3 = load<U32>(value4, 20);
            store<U32>(value4, 20, value7);
            if (!arg3) goto done12;
            word0 = arg3;
            word1 = load<U32>(arg3, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            goto done12;
        done13:;
            store<U64>(value5, 0, load<U64>(arg1, 0));
            store<U32>(value5, 16, load<U32>(arg1, 16));
            store<U64>(value5, 8, load<U64>(arg1, 8));
            value4 = load<U32>(value6, 44);
            store<U32>(value6, 44, 0u);
            store<U32>(arg3, 44, value4);
        done12:;
            arg3 = arg1 + 24u;
            word0 = arg3;
        } while (word0 != arg2);
        goto done2;
    done6:;
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        store<U32>(arg4, 16, load<U32>(arg1, 16));
        store<U64>(arg4, 8, load<U64>(arg1, 8));
        value4 = arg4 + 20u;
        word0 = arg1 + 20u;
        goto done3;
    }
    value5 = arg3 >> 1;
    value6 = value5 * 24u;
    value4 = arg1 + value6;
    indirect963(arg1, value4, value5, arg4, value5);
    arg3 = arg3 - value5;
    indirect963(value4, arg2, arg3, (arg4 + value6), arg3);
    arg3 = value4;
    do {
        if (arg2 == arg3) {
            if (arg1 == value4) goto done2;
            do {
                store<U64>(arg4, 0, load<U64>(arg1, 0));
                store<U32>(arg4, 16, load<U32>(arg1, 16));
                store<U64>(arg4, 8, load<U64>(arg1, 8));
                arg2 = load<U32>(arg1, 20);
                store<U32>(arg1, 20, 0u);
                store<U32>(arg4, 20, arg2);
                arg4 = arg4 + 24u;
                arg1 = arg1 + 24u;
                word0 = arg1;
            } while (word0 != value4);
            goto done2;
        }
        value9 = load<F32>((arg3 + 8u), 0u);
        real0 = value9;
        value10 = load<F32>((arg1 + 8u), 0u);
        if (real0 != value10) {
            if (value9 < value10) goto done26;
            goto done25;
        }
        real0 = load<F32>(arg3, 0);
        if (!U32(real0 < load<F32>(arg1, 0))) goto done25;
    done26:;
        store<U64>(arg4, 0, load<U64>(arg3, 0));
        store<U32>(arg4, 16, load<U32>(arg3, 16));
        store<U64>(arg4, 8, load<U64>(arg3, 8));
        value5 = load<U32>(arg3, 20);
        store<U32>(arg3, 20, 0u);
        store<U32>(arg4, 20, value5);
        arg3 = arg3 + 24u;
        goto done24;
    done25:;
        store<U64>(arg4, 0, load<U64>(arg1, 0));
        store<U32>(arg4, 16, load<U32>(arg1, 16));
        store<U64>(arg4, 8, load<U64>(arg1, 8));
        value5 = load<U32>(arg1, 20);
        store<U32>(arg1, 20, 0u);
        store<U32>(arg4, 20, value5);
        arg1 = arg1 + 24u;
    done24:;
        arg4 = arg4 + 24u;
    } while (arg1 != value4);
    if (arg2 == arg3) goto done2;
    do {
        store<U64>(arg4, 0, load<U64>(arg3, 0));
        store<U32>(arg4, 16, load<U32>(arg3, 16));
        store<U64>(arg4, 8, load<U64>(arg3, 8));
        arg1 = load<U32>(arg3, 20);
        store<U32>(arg3, 20, 0u);
        store<U32>(arg4, 20, arg1);
        arg4 = arg4 + 24u;
        arg3 = arg3 + 24u;
        word0 = arg3;
    } while (word0 != arg2);
    goto done2;
done4:;
    store<U64>(arg4, 0, load<U64>(arg1, 0));
    store<U32>(arg4, 16, load<U32>(arg1, 16));
    store<U64>(arg4, 8, load<U64>(arg1, 8));
    value4 = load<U32>(arg1, 20);
    store<U32>(arg1, 20, 0u);
    store<U32>(arg4, 20, value4);
    store<U64>(arg4, 24, load<U64>(arg3, 0));
    store<U64>(arg4, 32, load<U64>(arg3, 8));
    store<U32>(arg4, 40, load<U32>(arg3, 16));
    value4 = arg4 + 44u;
    word0 = arg2 - 4u;
done3:;
    arg3 = word0;
    arg1 = load<U32>(word0, 0);
    store<U32>(arg3, 0, 0u);
    store<U32>(value4, 0, arg1);
done2:;
}

// 原函式 1978
void indirect1978(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 32);
    if (!value1) goto done2;
    value2 = load<U32>(value1, 4);
    store<U32>(value1, 4, (value2 - 1u));
    if (value2) goto done2;
    word0 = value1;
    word1 = load<U32>(value1, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    indirect419(value1);
done2:;
    input = load<U32>(input, 0);
    value1 = load<U32>(input, 4) - 1u;
    store<U32>(input, 4, value1);
    if (value1 == 4294967295u) {
        word0 = input;
        word1 = load<U32>(input, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
}

// 原函式 1983
U32 indirect1983(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    store<U32>(input, 0, 4553284u);
    value3 = load<U32>(input, 68);
    if (value3) {
        value2 = load<U32>(input, 72);
        word0 = value2;
        value1 = value3;
        if (word0 != value1) {
            do {
                value1 = value2 - 12u;
                if (S32(U32(load<S8>((value2 - 1u), 0u))) < 0) {
                    freeblock(load<U32>(value1, 0));
                }
                value2 = value1;
                word0 = value2;
            } while (word0 != value3);
            value1 = load<U32>(input, 68);
        }
        store<U32>(input, 72, value3);
        freeblock(value1);
    }
    value1 = load<U32>(input, 56);
    if (value1) {
        store<U32>(input, 60, value1);
        freeblock(value1);
    }
    value3 = load<U32>(input, 44);
    if (value3) {
        value1 = load<U32>(input, 48);
        word0 = value1;
        value2 = value3;
        if (word0 != value2) {
            do {
                if (S32(U32(load<S8>((value1 - 1u), 0u))) < 0) {
                    freeblock((load<U32>((value1 - 12u), 0u)));
                }
                value2 = value1 - 24u;
                if (S32(U32(load<S8>((value1 - 13u), 0u))) < 0) {
                    freeblock(load<U32>(value2, 0));
                }
                value1 = value2;
                word0 = value1;
            } while (word0 != value3);
            value2 = load<U32>(input, 44);
        }
        store<U32>(input, 48, value3);
        freeblock(value2);
    }
    value1 = load<U32>(input, 32);
    if (value1) {
        store<U32>(input, 36, value1);
        freeblock(value1);
    }
    value1 = load<U32>(input, 20);
    if (value1) {
        store<U32>(input, 24, value1);
        freeblock(value1);
    }
    value1 = load<U32>(input, 8);
    value2 = load<U32>(value1, 4) - 1u;
    store<U32>(value1, 4, value2);
    if (value2 == 4294967295u) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 8);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(input, 0, 4552996u);
    value1 = load<U32>(input, 4);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    return input;
}

// 原函式 2085
void indirect2085(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0, word1, word2, word3;
    frame = clientmem::pushframe(192);
    store<U32>(frame, 124, arg3);
    store<U32>(frame, 120, arg2);
    store<U32>(frame, 116, arg1);
    store<U32>(frame, 112, arg3);
    store<U32>(frame, 108, arg2);
    store<U32>(frame, 104, arg3);
    store<U32>(frame, 100, arg2);
    store<U32>(frame, 96, arg3);
    store<U32>(frame, 92, arg2);
    store<U32>(frame, 88, arg3);
    store<U32>(frame, 84, arg2);
    store<U32>(frame, 80, arg1);
    store<U32>(frame, 76, arg3);
    store<U32>(frame, 72, arg2);
    store<U32>(frame, 68, arg1);
    store<U32>(frame, 64, arg3);
    store<U32>(frame, 60, arg2);
    store<U32>(frame, 56, arg1);
    store<U32>(frame, 52, arg3);
    store<U32>(frame, 48, arg2);
    store<U32>(frame, 44, arg1);
    store<U32>(frame, 40, arg3);
    store<U32>(frame, 36, arg2);
    store<U32>(frame, 32, arg1);
    store<U32>(frame, 28, arg3);
    store<U32>(frame, 24, arg2);
    store<U32>(frame, 20, arg1);
    store<U32>(frame, 16, arg3);
    store<U32>(frame, 12, arg2);
    store<U32>(frame, 8, arg1);
    arg3 = load<U8>(arg1, 240);
    if (arg3 != 255u) {
        store<U32>(frame, 184, (frame + 8u));
        word0 = frame + 128u;
        word1 = frame + 184u;
        arg2 = arg1 + 196u;
        word2 = arg2;
        word3 = load<U32>(((arg3 << 2) + 4554608u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        if (!load<U8>(frame, 176)) goto done2;
        arg3 = U32(load<U8>(frame, 172));
        value4 = load<U8>(arg1, 240);
        if (value4 == 255u) {
            if (arg3 == 255u) goto done3;
            goto done4;
        }
        if (arg3 != 255u) goto done4;
        word0 = frame + 8u;
        word1 = arg2;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U8>(arg1, 240, 255u);
        goto done3;
    }
    browserhooks413();
    __builtin_trap();
done4:;
    store<U32>(frame, 8, arg2);
    word0 = frame + 8u;
    word1 = arg2;
    word2 = frame + 128u;
    word3 = load<U32>(((arg3 << 2) + 4554252u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done3:;
    if (!load<U8>(frame, 176)) goto done2;
    arg1 = load<U8>(frame, 172);
    if (arg1 == 255u) goto done2;
    word0 = frame + 8u;
    word1 = frame + 128u;
    word2 = load<U32>(((arg1 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 192);
}

// 原函式 2089
void indirect2089(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    U32 word3;
    frame = clientmem::pushframe(192);
    store<U32>(frame, 176, arg1);
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 112, arg1);
    store<U32>(frame, 108, arg2);
    store<U32>(frame, 104, arg2);
    store<U32>(frame, 100, arg2);
    store<U32>(frame, 96, arg1);
    store<U32>(frame, 92, arg2);
    store<U32>(frame, 84, arg1);
    store<U32>(frame, 80, arg2);
    store<U32>(frame, 72, arg1);
    store<U32>(frame, 68, arg2);
    store<U32>(frame, 60, arg1);
    store<U32>(frame, 56, arg2);
    store<U32>(frame, 48, arg1);
    store<U32>(frame, 44, arg2);
    store<U32>(frame, 36, arg1);
    store<U32>(frame, 32, arg2);
    store<U32>(frame, 24, arg1);
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 12, arg1);
    store<U32>(frame, 8, arg2);
    arg2 = frame + 176u;
    store<U32>(frame, 88, arg2);
    store<U32>(frame, 76, arg2);
    store<U32>(frame, 64, arg2);
    store<U32>(frame, 52, arg2);
    store<U32>(frame, 40, arg2);
    store<U32>(frame, 28, arg2);
    store<U32>(frame, 16, arg2);
    value3 = load<U8>(arg1, 240);
    if (value3 != 255u) {
        store<U32>(frame, 184, (frame + 8u));
        word0 = frame + 120u;
        word1 = frame + 184u;
        arg2 = arg1 + 196u;
        word2 = arg2;
        word3 = load<U32>(((value3 << 2) + 4554380u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U32>(arg1, 120, (load<U32>(arg1, 120) - 1u));
        if (!load<U8>(frame, 168)) goto done2;
        value3 = U32(load<U8>(frame, 164));
        value4 = load<U8>(arg1, 240);
        if (value4 == 255u) {
            if (value3 == 255u) goto done3;
            goto done4;
        }
        if (value3 != 255u) goto done4;
        word0 = frame + 8u;
        word1 = arg2;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U8>(arg1, 240, 255u);
        goto done3;
    }
    browserhooks413();
    __builtin_trap();
done4:;
    store<U32>(frame, 8, arg2);
    word0 = frame + 8u;
    word1 = arg2;
    word2 = frame + 120u;
    word3 = load<U32>(((value3 << 2) + 4554252u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done3:;
    if (!load<U8>(frame, 168)) goto done2;
    arg1 = load<U8>(frame, 164);
    if (arg1 == 255u) goto done2;
    word0 = frame + 8u;
    word1 = frame + 120u;
    word2 = load<U32>(((arg1 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 192);
}

// 原函式 2094
void indirect2094(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2, word3;
    U64 value6 = 0;
    frame = clientmem::pushframe(80);
    value6 = load<U64>(arg2, 0);
    value3 = U32((value6 >> (32ull & 63)));
    word0 = value3;
    if (!word0) goto done2;
    value4 = U32(value6);
    do {
        value5 = U32(load<U8>(value4, 0)) - 9u;
        if (value5 > 23u) goto done4;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done4;
        ++value4;
        --value3;
    } while (value3);
    goto done2;
done4:;
    do {
        --value3;
        value5 = U32(load<U8>((value4 + value3), 0u)) - 9u;
        if (value5 > 23u) goto done6;
        if (!((1u << (value5 & 31)) & 8388635u)) goto done6;
    } while (value3);
    goto done2;
done6:;
    store<U32>(frame, 8, arg2);
    value3 = load<U8>(arg1, 240);
    word0 = value3;
    if (word0 != 255u) {
        store<U32>(frame, 72, (frame + 8u));
        word0 = frame + 16u;
        word1 = frame + 72u;
        arg2 = arg1 + 196u;
        word2 = arg2;
        word3 = load<U32>(((value3 << 2) + 4554200u), 0u);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        if (!load<U8>(frame, 64)) goto done2;
        value3 = U32(load<U8>(frame, 60));
        value4 = load<U8>(arg1, 240);
        word0 = value4;
        if (word0 == 255u) {
            if (value3 == 255u) goto done7;
            goto done8;
        }
        if (value3 != 255u) goto done8;
        word0 = frame + 72u;
        word1 = arg2;
        word2 = load<U32>(((value4 << 2) + 4554128u), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U8>(arg1, 240, 255u);
        goto done7;
    }
    browserhooks413();
    __builtin_trap();
done8:;
    store<U32>(frame, 72, arg2);
    word0 = frame + 72u;
    word1 = arg2;
    word2 = frame + 16u;
    word3 = load<U32>(((value3 << 2) + 4554252u), 0u);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
done7:;
    if (!load<U8>(frame, 64)) goto done2;
    arg1 = load<U8>(frame, 60);
    if (arg1 == 255u) goto done2;
    word0 = frame + 72u;
    word1 = frame + 16u;
    word2 = load<U32>(((arg1 << 2) + 4554128u), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
done2:;
    clientmem::popframe(frame, 80);
}

// 原函式 2141
void indirect2141(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2, word3;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 real1;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg1, 0);
    value5 = load<U32>(value4, 0);
    word0 = value5;
    value5 = load<U32>(value5, 0) + 1u;
    store<U32>(word0, 0, value5);
    value5 = load<U32>(value4, 4) + (value5 * 40u);
    value6 = load<U32>(value4, 8);
    store<U64>(value5, 32, load<U64>(value6, 8));
    store<U64>(value5, 24, load<U64>(value6, 0));
    value5 = load<U32>(value4, 8);
    value8 = load<F32>(value5, 0);
    value9 = load<F32>(value5, 4);
    value10 = load<F32>(value5, 8);
    real1 = load<F32>(value5, 12) + -20.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    value6 = frame + 24u;
    value7 = frame + 8u;
    browserhooks2140(value6, (arg2 + 684u), (arg2 + 8u), value7);
    value11 = load<F32>(frame, 24);
    value12 = load<F32>(frame, 28);
    value10 = load<F32>(frame, 32);
    value13 = load<F32>(frame, 36);
    value9 = load<F32>(frame, 40);
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value8 = load<F32>(frame, 44) + 20.0f;
    store<F32>(arg2, 60, value8);
    value9 = value9 + 20.0f;
    store<F32>(arg2, 56, value9);
    value13 = value13 + 20.0f;
    store<F32>(arg2, 52, value13);
    value10 = value10 + 20.0f;
    store<F32>(arg2, 48, value10);
    value12 = value12 + 20.0f;
    store<F32>(arg2, 44, value12);
    value11 = value11 + 20.0f;
    store<F32>(arg2, 40, value11);
    arg2 = load<U32>(value4, 12);
    store<F32>(arg2, 4, (value12 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value8 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value11 > value13) ? value11 : value13));
    value11 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value9 > value11) ? value9 : value11));
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value9 < value10) ? value10 : value9));
    arg2 = load<U32>(value4, 8);
    real1 = load<F32>(arg2, 4) - value12;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value8;
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    value4 = load<U32>(arg1, 0);
    arg2 = load<U32>(value4, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value4, 4) + (arg2 * 40u);
    value5 = load<U32>(value4, 8);
    store<U64>(arg2, 32, load<U64>(value5, 8));
    store<U64>(arg2, 24, load<U64>(value5, 0));
    arg3 = load<U32>(arg3, 12);
    arg2 = load<U32>(value4, 8);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 4);
    value10 = load<F32>(arg2, 8);
    real1 = load<F32>(arg2, 12) + -20.0f;
    store<F32>(frame, 20, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value10 + -20.0f), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value9 + -20.0f), 0.0f)));
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value8 + -20.0f), 0.0f)));
    word0 = value6;
    word1 = arg3;
    word2 = value7;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value11 = load<F32>(frame, 28);
    value12 = load<F32>(frame, 32);
    value13 = load<F32>(frame, 36);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    word0 = load<U32>(value4, 4);
    word1 = load<U32>(value4, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    value10 = load<F32>(frame, 44) + 20.0f;
    store<F32>(arg2, 60, value10);
    store<F32>(arg2, 56, value9);
    value13 = value13 + 20.0f;
    store<F32>(arg2, 52, value13);
    value12 = value12 + 20.0f;
    value12 = U32(value8 < value12) ? value12 : value8;
    store<F32>(arg2, 48, value12);
    value11 = value11 + 20.0f;
    store<F32>(arg2, 44, value11);
    store<F32>(arg2, 40, value8);
    arg2 = load<U32>(value4, 12);
    store<F32>(arg2, 4, (value11 + load<F32>(arg2, 4)));
    store<F32>(arg2, 20, (value10 + load<F32>(arg2, 20)));
    store<F32>(arg2, 12, (value13 + load<F32>(arg2, 12)));
    value13 = load<F32>(arg2, 0);
    store<F32>(arg2, 0, (U32(value8 > value13) ? value8 : value13));
    value8 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (U32(value8 < value9) ? value9 : value8));
    value8 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (U32(value8 < value12) ? value12 : value8));
    arg2 = load<U32>(value4, 8);
    real1 = load<F32>(arg2, 4) - value11;
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12) - value10;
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
    word0 = load<U32>(arg2, 4);
    word1 = load<U32>(arg2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg1, 56, 4656722014701092864ull);
    store<U64>(arg1, 48, 4656722014701092864ull);
    store<U64>(arg1, 40, 4656722014701092864ull);
    arg1 = load<U32>(arg2, 12);
    real1 = load<F32>(arg1, 0);
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 16);
    store<F32>(arg1, 16, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg1, 4, (load<F32>(arg1, 4) + 5.0f));
    store<F32>(arg1, 20, (load<F32>(arg1, 20) + 5.0f));
    store<F32>(arg1, 12, (load<F32>(arg1, 12) + 5.0f));
    arg1 = load<U32>(arg2, 8);
    real1 = load<F32>(arg1, 4) + -5.0f;
    store<F32>(arg1, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 12) + -5.0f;
    store<F32>(arg1, 12, __builtin_wasm_max_f32(real1, 0.0f));
    clientmem::popframe(frame, 48);
}

// 原函式 2143
void indirect2143(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word1;
    value1 = load<U32>(input, 104);
    store<U32>(input, 104, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 100);
    store<U32>(input, 100, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 96);
    store<U32>(input, 96, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 92);
    store<U32>(input, 92, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 88);
    store<U32>(input, 88, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    textview{input, 60}.release();
    value1 = load<U32>(input, 28);
    store<U32>(input, 28, 0u);
    if (value1) {
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    value1 = load<U32>(input, 24);
    value2 = load<U32>(input, 16);
    if (value2) {
        value2 = value1 + (value2 << 5);
        do {
            textview{value1, 12}.release();
            textview{value1}.release();
            value1 = value1 + 32u;
            word0 = value1;
        } while (word0 != value2);
        value1 = load<U32>(input, 24);
    }
    store<U32>(input, 16, 0u);
    freeblock(value1);
}

// 原函式 2180
U32 indirect2180(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1, word2;
    U64 value6 = 0;
    store<U32>(arg1, 16, load<U32>(arg2, 16));
    store<U8>(arg1, 36, U32(load<U8>(arg2, 36)));
    store<U64>(arg1, 28, load<U64>(arg2, 28));
    store<U64>(arg1, 20, load<U64>(arg2, 20));
    store<U32>(arg1, 48, load<U32>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U32>(arg2, 48, 0u);
    store<U64>(arg2, 40, 0ull);
    store<U64>(arg1, 60, load<U64>(arg2, 60));
    store<U64>(arg1, 52, load<U64>(arg2, 52));
    store<U8>(arg1, 84, U32(load<U8>(arg2, 84)));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U64>(arg1, 68, load<U64>(arg2, 68));
    store<U64>(arg1, 88, load<U64>(arg2, 88));
    store<U32>(arg1, 96, load<U32>(arg2, 96));
    store<U64>(arg2, 88, 0ull);
    store<U32>(arg2, 96, 0u);
    store<U64>(arg1, 108, load<U64>(arg2, 108));
    store<U64>(arg1, 100, load<U64>(arg2, 100));
    store<U32>(arg1, 116, load<U32>(arg2, 116));
    value6 = load<U64>(arg2, 120);
    store<U32>(arg1, 136, 0u);
    store<U64>(arg1, 128, 0ull);
    store<U64>(arg1, 120, value6);
    store<U32>(arg1, 128, load<U32>(arg2, 128));
    store<U32>(arg1, 132, load<U32>(arg2, 132));
    store<U32>(arg1, 136, load<U32>(arg2, 136));
    store<U32>(arg2, 136, 0u);
    store<U64>(arg2, 128, 0ull);
    value4 = load<U32>(arg2, 160);
    if (!value4) {
        store<U32>(arg1, 160, 0u);
        goto done2;
    }
    if ((arg2 + 144u) == value4) {
        value4 = arg1 + 144u;
        store<U32>(arg1, 160, value4);
        value5 = load<U32>(arg2, 160);
        word0 = value5;
        word1 = value4;
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done2;
    }
    store<U32>(arg1, 160, value4);
    store<U32>(arg2, 160, 0u);
done2:;
    store<U64>(arg1, 168, load<U64>(arg2, 168));
    store<U32>((recordwriters367((arg1 + 176u), (arg2 + 176u))), 0u, 4428252u);
    store<U16>(arg1, 804, U32(load<U16>(arg2, 804)));
    store<U32>(arg1, 824, load<U32>(arg3, 16));
    store<U8>(arg1, 844, U32(load<U8>(arg3, 36)));
    store<U64>(arg1, 836, load<U64>(arg3, 28));
    store<U64>(arg1, 828, load<U64>(arg3, 20));
    store<U32>(arg1, 856, load<U32>(arg3, 48));
    store<U64>(arg1, 848, load<U64>(arg3, 40));
    store<U32>(arg3, 48, 0u);
    store<U64>(arg3, 40, 0ull);
    store<U64>(arg1, 868, load<U64>(arg3, 60));
    store<U64>(arg1, 860, load<U64>(arg3, 52));
    store<U8>(arg1, 892, U32(load<U8>(arg3, 84)));
    store<U64>(arg1, 884, load<U64>(arg3, 76));
    store<U64>(arg1, 876, load<U64>(arg3, 68));
    store<U64>(arg1, 896, load<U64>(arg3, 88));
    store<U32>(arg1, 904, load<U32>(arg3, 96));
    store<U64>(arg3, 88, 0ull);
    store<U32>(arg3, 96, 0u);
    store<U64>(arg1, 916, load<U64>(arg3, 108));
    store<U64>(arg1, 908, load<U64>(arg3, 100));
    store<U32>(arg1, 924, load<U32>(arg3, 116));
    value6 = load<U64>(arg3, 120);
    store<U32>(arg1, 944, 0u);
    store<U64>(arg1, 936, 0ull);
    store<U64>(arg1, 928, value6);
    store<U32>(arg1, 936, load<U32>(arg3, 128));
    store<U32>(arg1, 940, load<U32>(arg3, 132));
    store<U32>(arg1, 944, load<U32>(arg3, 136));
    store<U32>(arg3, 136, 0u);
    store<U64>(arg3, 128, 0ull);
    arg2 = load<U32>(arg3, 160);
    if (!arg2) {
        store<U32>(arg1, 968, 0u);
        goto done5;
    }
    if ((arg3 + 144u) == arg2) {
        arg2 = arg1 + 952u;
        store<U32>(arg1, 968, arg2);
        value4 = load<U32>(arg3, 160);
        word0 = value4;
        word1 = arg2;
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done5;
    }
    store<U32>(arg1, 968, arg2);
    store<U32>(arg3, 160, 0u);
done5:;
    store<U64>(arg1, 976, load<U64>(arg3, 168));
    store<U32>((recordwriters367((arg1 + 984u), (arg3 + 176u))), 0u, 4428252u);
    store<U16>(arg1, 1612, U32(load<U16>(arg3, 804)));
    store<U32>(arg1, 1632, load<U32>(arg4, 16));
    store<U8>((arg1 + 1652u), 0u, U32(load<U8>(arg4, 36)));
    store<U64>((arg1 + 1644u), 0u, load<U64>(arg4, 28));
    store<U64>(arg1, 1636, load<U64>(arg4, 20));
    store<U32>((arg1 + 1664u), 0u, load<U32>(arg4, 48));
    store<U64>(arg1, 1656, load<U64>(arg4, 40));
    store<U32>(arg4, 48, 0u);
    store<U64>(arg4, 40, 0ull);
    store<U64>((arg1 + 1676u), 0u, load<U64>(arg4, 60));
    store<U64>(arg1, 1668, load<U64>(arg4, 52));
    store<U8>((arg1 + 1700u), 0u, U32(load<U8>(arg4, 84)));
    store<U64>((arg1 + 1692u), 0u, load<U64>(arg4, 76));
    store<U64>(arg1, 1684, load<U64>(arg4, 68));
    store<U64>(arg1, 1704, load<U64>(arg4, 88));
    store<U32>((arg1 + 1712u), 0u, load<U32>(arg4, 96));
    store<U64>(arg4, 88, 0ull);
    store<U32>(arg4, 96, 0u);
    store<U64>((arg1 + 1724u), 0u, load<U64>(arg4, 108));
    store<U64>(arg1, 1716, load<U64>(arg4, 100));
    store<U32>(arg1, 1732, load<U32>(arg4, 116));
    value6 = load<U64>(arg4, 120);
    store<U32>(arg1, 1752, 0u);
    store<U64>(arg1, 1744, 0ull);
    store<U64>(arg1, 1736, value6);
    store<U32>(arg1, 1744, load<U32>(arg4, 128));
    store<U32>(arg1, 1748, load<U32>(arg4, 132));
    store<U32>(arg1, 1752, load<U32>(arg4, 136));
    store<U32>(arg4, 136, 0u);
    store<U64>(arg4, 128, 0ull);
    arg2 = load<U32>(arg4, 160);
    if (!arg2) {
        store<U32>(arg1, 1776, 0u);
        goto done8;
    }
    if ((arg4 + 144u) == arg2) {
        arg2 = arg1 + 1760u;
        store<U32>(arg1, 1776, arg2);
        arg3 = load<U32>(arg4, 160);
        word0 = arg3;
        word1 = arg2;
        word2 = load<U32>(arg3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done8;
    }
    store<U32>(arg1, 1776, arg2);
    store<U32>(arg4, 160, 0u);
done8:;
    store<U64>(arg1, 1784, load<U64>(arg4, 168));
    store<U32>((recordwriters367((arg1 + 1792u), (arg4 + 176u))), 0u, 4428252u);
    arg2 = U32(load<U16>(arg4, 804));
    store<U8>(arg1, 2576, 0u);
    store<U8>(arg1, 2432, 0u);
    store<U32>(arg1, 2428, 1u);
    store<U16>(arg1, 2420, arg2);
    return arg1;
}

// 原函式 2229
void indirect2229(U32 arg1, U32 arg2, U32 arg3) {
    do {
    } while (load<U32>(arg1, 0) == 1u);
    if (!load<U32>(arg1, 0)) {
        store<U32>(arg1, 0, 1u);
        reinterpret_cast<void(*)(U32)>(arg3)(arg2);
        store<U32>(arg1, 0, 4294967295u);
    }
}

// 原函式 2234
void indirect2234(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2, word3, word4;
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0;
    F32 value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0;
    F32 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F32 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    F32 real0, real1, real2;
    frame = clientmem::pushframe(256);
    if (load<U8>(5457304u, 0)) goto done2;
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    value42 = paths389(5456416u);
    real1 = load<F32>(frame, 20);
    value43 = load<F32>(5456460u, 0);
    value12 = F32((F64(value43) * 1.4));
    value5 = __builtin_wasm_max_f32((real1 - value12), 0.0f);
    store<F32>(frame, 20, value5);
    store<U64>(frame, 96, load<U64>(frame, 16));
    real1 = load<F32>(frame, 12) - value12;
    value6 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 12, value6);
    store<U64>(frame, 88, load<U64>(frame, 8));
    value44 = load<F32>(5456456u, 0);
    if (!U32(F64(load<F32>(5456596u, 0)) < 0.0001)) {
        if (load<U8>(5456588u, 0)) goto done4;
        store<U64>(frame, 168, 0ull);
        store<U64>(frame, 160, 0ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 144, load<U64>(frame, 16));
        store<U64>(frame, 136, load<U64>(frame, 8));
        store<U32>(frame, 56, 4294967295u);
        arg2 = frame + 152u;
        store<U32>(frame, 132, arg2);
        store<U32>(frame, 128, (frame + 136u));
        store<U32>(frame, 124, arg2);
        store<U32>(frame, 120, (frame + 56u));
        store<U32>(frame, 72, (frame + 120u));
        indirect1500((frame + 72u));
        word0 = copymemory(5456484u, arg2, 104u);
        if (load<U8>(5456588u, 0)) goto done4;
        store<U8>(5456588u, 0, 1u);
    done4:;
        value4 = load<F32>(5456484u, 0);
        value8 = load<F32>(5456492u, 0);
        value10 = load<F32>(5456488u, 0);
        value3 = load<F32>(5456596u, 0);
        value11 = load<F32>(5456496u, 0);
        value9 = load<F32>(5456500u, 0);
        real0 = load<F32>(5456504u, 0);
        arg2 = browserhooks665() == 4294967295u;
        value20 = arg2 ? real0 : 0.0f;
        value19 = arg2 ? value9 : 0.0f;
        value37 = value11 * value3;
        value17 = value10 * value3;
        value18 = value8 * value3;
        value16 = value4 * value3;
    }
    value4 = __builtin_wasm_max_f32((value5 - value20), 0.0f);
    store<F32>(frame, 20, value4);
    store<U64>(frame, 144, load<U64>(frame, 16));
    value6 = __builtin_wasm_max_f32((value6 - value17), 0.0f);
    store<F32>(frame, 12, value6);
    store<U64>(frame, 136, load<U64>(frame, 8));
    value10 = 0.0f;
    if (!U32(F64(load<F32>(5456672u, 0)) < 0.0001)) {
        value8 = paths389(5456620u);
        value3 = load<F32>(5456672u, 0);
        value10 = load<F32>(5456660u, 0);
        value7 = load<F32>(5456664u, 0);
        value5 = F32((F64(value7) * 1.4));
        arg2 = browserhooks665() == 1u;
        value22 = arg2 ? value5 : 0.0f;
        real0 = value8;
        value7 = value7 * value10;
        value7 = value7 + value7;
        real1 = value7;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value7);
            goto done6;
        }
        word1 = 2147483648u;
    done6:;
        value7 = real0 + (F32(S32((word1 << 1))));
        value21 = arg2 ? value7 : 0.0f;
        value10 = value3 * value5;
        value7 = value3 * value7;
    }
    value5 = 0.0f;
    value8 = __builtin_wasm_max_f32((value4 - value22), 0.0f);
    store<F32>(frame, 20, value8);
    store<U64>(frame, 128, load<U64>(frame, 16));
    value9 = __builtin_wasm_max_f32((value6 - value10), 0.0f);
    store<F32>(frame, 12, value9);
    store<U64>(frame, 120, load<U64>(frame, 8));
    value6 = 0.0f;
    value11 = 0.0f;
    if (!U32(F64(load<F32>(5456744u, 0)) < 0.0001)) {
        value11 = paths389(5456692u);
        value3 = load<F32>(5456744u, 0);
        value13 = load<F32>(5456732u, 0);
        value6 = load<F32>(5456736u, 0);
        value4 = F32((F64(value6) * 1.4));
        arg2 = browserhooks665() == 2u;
        value23 = arg2 ? value4 : 0.0f;
        real0 = value11;
        value6 = value6 * value13;
        value6 = value6 + value6;
        real1 = value6;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value6);
            goto done9;
        }
        word1 = 2147483648u;
    done9:;
        value6 = real0 + (F32(S32((word1 << 1))));
        value13 = arg2 ? value6 : 0.0f;
        value11 = value3 * value4;
        value6 = value3 * value6;
    }
    value8 = __builtin_wasm_max_f32((value8 - value23), 0.0f);
    store<F32>(frame, 20, value8);
    store<U64>(frame, 80, load<U64>(frame, 16));
    value14 = __builtin_wasm_max_f32((value9 - value11), 0.0f);
    store<F32>(frame, 12, value14);
    store<U64>(frame, 72, load<U64>(frame, 8));
    value9 = 0.0f;
    if (!U32(F64(load<F32>(5456816u, 0)) < 0.0001)) {
        value9 = paths389(5456764u);
        value3 = load<F32>(5456816u, 0);
        value15 = load<F32>(5456804u, 0);
        value5 = load<F32>(5456808u, 0);
        value4 = F32((F64(value5) * 1.4));
        arg2 = browserhooks665() == 5u;
        value24 = arg2 ? value4 : 0.0f;
        real0 = value9;
        value5 = value5 * value15;
        value5 = value5 + value5;
        real1 = value5;
        if (__builtin_fabsf(real1) < 2147483648.0f) {
            word1 = __builtin_wasm_trunc_s_i32_f32(value5);
            goto done12;
        }
        word1 = 2147483648u;
    done12:;
        value5 = real0 + (F32(S32((word1 << 1))));
        value15 = arg2 ? value5 : 0.0f;
        value9 = value3 * value4;
        value5 = value3 * value5;
    }
    value3 = __builtin_wasm_max_f32((value8 - value24), 0.0f);
    store<F32>(frame, 20, value3);
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    value4 = __builtin_wasm_max_f32((value14 - value9), 0.0f);
    store<F32>(frame, 12, value4);
    store<U64>(frame, 56, load<U64>(frame, 8));
    value14 = 0.0f;
    word0 = frame;
    if (F64(load<F32>(5456840u, 0)) < 0.0001) {
        real1 = value3;
        goto done14;
    }
    word1 = frame + 152u;
    arg2 = load<U32>(5456832u, 0);
    word2 = arg2;
    word3 = frame + 8u;
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
    value3 = load<F32>(5456840u, 0);
    store<F32>(frame, 152, (value3 * load<F32>(frame, 152)));
    store<F32>(frame, 160, (value3 * load<F32>(frame, 160)));
    store<F32>(frame, 156, (value3 * load<F32>(frame, 156)));
    store<F32>(frame, 164, (value3 * load<F32>(frame, 164)));
    arg2 = browserhooks665();
    real1 = load<F32>(frame, 168);
    arg2 = arg2 == 3u;
    value28 = arg2 ? real1 : 0.0f;
    real1 = load<F32>(frame, 172);
    value29 = arg2 ? real1 : 0.0f;
    value38 = load<F32>(frame, 164);
    value27 = load<F32>(frame, 160);
    value26 = load<F32>(frame, 156);
    value14 = load<F32>(frame, 152);
    value4 = load<F32>(frame, 12);
    real1 = load<F32>(frame, 20);
done14:;
    value3 = __builtin_wasm_max_f32((real1 - value29), 0.0f);
    store<F32>(word0, 20, value3);
    store<U64>(frame, 48, load<U64>(frame, 16));
    value8 = __builtin_wasm_max_f32((value4 - value26), 0.0f);
    store<F32>(frame, 12, value8);
    store<U64>(frame, 40, load<U64>(frame, 8));
    value4 = 0.0f;
    word0 = frame;
    if (F64(load<F32>(5456864u, 0)) < 0.0001) {
        real1 = value3;
        goto done15;
    }
    word1 = frame + 152u;
    arg2 = load<U32>(5456856u, 0);
    word2 = arg2;
    word3 = frame + 8u;
    word4 = load<U32>(arg2, 0);
    word4 = load<U32>(word4, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word4)(word1, word2, word3);
    value3 = load<F32>(5456864u, 0);
    store<F32>(frame, 152, (value3 * load<F32>(frame, 152)));
    store<F32>(frame, 160, (value3 * load<F32>(frame, 160)));
    store<F32>(frame, 156, (value3 * load<F32>(frame, 156)));
    store<F32>(frame, 164, (value3 * load<F32>(frame, 164)));
    arg2 = browserhooks665();
    real1 = load<F32>(frame, 168);
    arg2 = arg2 == 6u;
    value31 = arg2 ? real1 : 0.0f;
    real1 = load<F32>(frame, 172);
    value32 = arg2 ? real1 : 0.0f;
    value39 = load<F32>(frame, 164);
    value30 = load<F32>(frame, 160);
    value4 = load<F32>(frame, 156);
    value25 = load<F32>(frame, 152);
    value8 = load<F32>(frame, 12);
    real1 = load<F32>(frame, 20);
done15:;
    value3 = __builtin_wasm_max_f32((real1 - value32), 0.0f);
    store<F32>(word0, 20, value3);
    store<U64>(frame, 32, load<U64>(frame, 16));
    value41 = __builtin_wasm_max_f32((value8 - value4), 0.0f);
    store<F32>(frame, 12, value41);
    store<U64>(frame, 24, load<U64>(frame, 8));
    value8 = 0.0f;
    if (!U32(F64(load<F32>(5456888u, 0)) < 0.0001)) {
        word0 = frame + 152u;
        arg2 = load<U32>(5456880u, 0);
        word1 = arg2;
        word2 = frame + 8u;
        word3 = load<U32>(arg2, 0);
        word3 = load<U32>(word3, 8);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        value3 = load<F32>(5456888u, 0);
        store<F32>(frame, 152, (value3 * load<F32>(frame, 152)));
        store<F32>(frame, 160, (value3 * load<F32>(frame, 160)));
        store<F32>(frame, 156, (value3 * load<F32>(frame, 156)));
        store<F32>(frame, 164, (value3 * load<F32>(frame, 164)));
        arg2 = browserhooks665();
        real1 = load<F32>(frame, 168);
        value35 = arg2 ? 0.0f : real1;
        real1 = load<F32>(frame, 172);
        value36 = arg2 ? 0.0f : real1;
        value40 = load<F32>(frame, 164);
        value34 = load<F32>(frame, 160);
        value33 = load<F32>(frame, 156);
        value8 = load<F32>(frame, 152);
        value41 = load<F32>(frame, 12);
        value3 = load<F32>(frame, 20);
    }
    store<U64>(5456944u, 0, load<U64>(frame, 104));
    store<U64>(5456984u, 0, load<U64>(frame, 88));
    store<U64>(5457024u, 0, load<U64>(frame, 136));
    store<U64>(5457064u, 0, load<U64>(frame, 120));
    store<U64>(5456952u, 0, load<U64>(frame, 112));
    store<U64>(5456992u, 0, load<U64>(frame, 96));
    store<U64>(5457032u, 0, load<U64>(frame, 144));
    store<U64>(5457072u, 0, load<U64>(frame, 128));
    store<F32>(frame, 20, (__builtin_wasm_max_f32((value3 - value36), 0.0f)));
    store<F32>(frame, 12, (__builtin_wasm_max_f32((value41 - value33), 0.0f)));
    store<U64>(5457112u, 0, load<U64>(frame, 80));
    store<U64>(5457104u, 0, load<U64>(frame, 72));
    store<U64>(5457144u, 0, load<U64>(frame, 56));
    store<U64>(5457152u, 0, (load<U64>((frame + 64u), 0u)));
    store<U64>(5457184u, 0, load<U64>(frame, 40));
    store<U64>(5457192u, 0, load<U64>(frame, 48));
    store<U64>(5457224u, 0, load<U64>(frame, 24));
    store<U64>(5457232u, 0, load<U64>(frame, 32));
    store<U64>(5457272u, 0, load<U64>(frame, 16));
    store<U64>(5457264u, 0, load<U64>(frame, 8));
    arg2 = U32(load<U8>(5457304u, 0));
    store<U64>(5457296u, 0, 4787326403894837248ull);
    store<U64>(5457288u, 0, 4787326403894837248ull);
    store<U64>(5457280u, 0, 4787326403894837248ull);
    store<F32>(5457260u, 0, value36);
    store<F32>(5457256u, 0, value35);
    store<F32>(5457252u, 0, value40);
    store<F32>(5457248u, 0, value34);
    store<F32>(5457244u, 0, value33);
    store<F32>(5457240u, 0, value8);
    store<F32>(5457220u, 0, value32);
    store<F32>(5457216u, 0, value31);
    store<F32>(5457212u, 0, value39);
    store<F32>(5457208u, 0, value30);
    store<F32>(5457204u, 0, value4);
    store<F32>(5457200u, 0, value25);
    store<F32>(5457180u, 0, value29);
    store<F32>(5457176u, 0, value28);
    store<F32>(5457172u, 0, value38);
    store<F32>(5457168u, 0, value27);
    store<F32>(5457164u, 0, value26);
    store<F32>(5457160u, 0, value14);
    store<F32>(5457140u, 0, value24);
    store<F32>(5457136u, 0, value15);
    store<F32>(5457132u, 0, value9);
    store<F32>(5457128u, 0, value5);
    store<F32>(5457124u, 0, value9);
    store<F32>(5457120u, 0, value5);
    store<F32>(5457100u, 0, value23);
    store<F32>(5457096u, 0, value13);
    store<F32>(5457092u, 0, value11);
    store<F32>(5457088u, 0, value6);
    store<F32>(5457084u, 0, value11);
    store<F32>(5457080u, 0, value6);
    store<F32>(5457060u, 0, value22);
    store<F32>(5457056u, 0, value21);
    store<F32>(5457052u, 0, value10);
    store<F32>(5457048u, 0, value7);
    store<F32>(5457044u, 0, value10);
    store<F32>(5457040u, 0, value7);
    store<F32>(5457020u, 0, value20);
    store<F32>(5457016u, 0, value19);
    store<F32>(5457012u, 0, value37);
    store<F32>(5457008u, 0, value18);
    store<F32>(5457004u, 0, value17);
    store<F32>(5457000u, 0, value16);
    store<F32>(5456980u, 0, value12);
    word0 = 5456976u;
    real1 = value42;
    value3 = value43 * value44;
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done17;
    }
    word2 = 2147483648u;
done17:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 0, value3);
    store<F32>(5456972u, 0, value12);
    store<F32>(5456968u, 0, value3);
    store<F32>(5456964u, 0, value12);
    store<F32>(5456960u, 0, value3);
    value12 = value12 + 0.0f;
    store<F32>(5456940u, 0, ((((((((value12 + value20) + value22) + value23) + value24) + value29) + value32) + value36) + 60.0f));
    store<F32>(5456932u, 0, ((((((((value12 + value37) + value10) + value11) + value9) + value38) + value39) + value40) + 60.0f));
    store<F32>(5456924u, 0, ((((((((value12 + value17) + value10) + value11) + value9) + value26) + value4) + value33) + 60.0f));
    value3 = U32(value3 > 0.0f) ? value3 : 0.0f;
    value4 = U32(value3 < value19) ? value19 : value3;
    value4 = U32(value4 < value21) ? value21 : value4;
    value4 = U32(value4 < value13) ? value13 : value4;
    value4 = U32(value4 < value15) ? value15 : value4;
    value4 = U32(value4 < value28) ? value28 : value4;
    value4 = U32(value4 < value31) ? value31 : value4;
    store<F32>(5456936u, 0, (__builtin_wasm_max_f32((U32(value4 < value35) ? value35 : value4), 0.0f)));
    value4 = U32(value3 < value18) ? value18 : value3;
    value4 = U32(value4 < value7) ? value7 : value4;
    value4 = U32(value4 < value6) ? value6 : value4;
    value4 = U32(value4 < value5) ? value5 : value4;
    value4 = U32(value4 < value27) ? value27 : value4;
    value4 = U32(value4 < value30) ? value30 : value4;
    store<F32>(5456928u, 0, (__builtin_wasm_max_f32((U32(value4 < value34) ? value34 : value4), 0.0f)));
    value3 = U32(value3 < value16) ? value16 : value3;
    value3 = U32(value3 < value7) ? value7 : value3;
    value3 = U32(value3 < value6) ? value6 : value3;
    value3 = U32(value3 < value5) ? value5 : value3;
    value3 = U32(value3 < value14) ? value14 : value3;
    value3 = U32(value3 < value25) ? value25 : value3;
    store<F32>(5456920u, 0, (__builtin_wasm_max_f32((U32(value3 < value8) ? value8 : value3), 0.0f)));
    if (arg2) goto done2;
    store<U8>(5457304u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5456936u, 0));
    store<U64>(arg1, 8, load<U64>(5456928u, 0));
    store<U64>(arg1, 0, load<U64>(5456920u, 0));
    clientmem::popframe(frame, 256);
}

// 原函式 2239
void indirect2239(U32 arg1, U32 arg2, F32 arg3, F32 arg4, F32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U32 copydest;
    U32 word1, word2, word3, word4, word5, word6;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, real0, real1;
    F32 real2;
    F64 value26 = 0;
    F64 minimum;
    F64 minimum2;
    frame = clientmem::pushframe(448);
    value6 = load<U32>(arg2, 12);
    if (value6) {
        if (load<U32>(value6, 4)) goto done3;
        if ((load<U32>((arg2 + 64u), 0u))) goto done3;
        goto done2;
    }
    if (!(load<U32>((arg2 + 64u), 0u))) goto done2;
done3:;
    value10 = load<F32>(arg1, 20);
    value20 = load<F32>(arg1, 12);
    value17 = load<F32>(arg2, 8);
    value19 = load<F32>(arg2, 4);
    value13 = load<F32>(arg1, 8);
    value14 = load<F32>(arg1, 0);
    value18 = load<F32>(arg1, 16);
    value16 = load<F32>(arg1, 4);
    savecanvas(load<U32>(arg1, 228));
    value8 = copymemory(((frame + 248u) | 4u), arg1, 184u);
    value12 = value10 * -0.0f;
    value21 = value20 + value12;
    value12 = value16 + value12;
    value15 = 1.0f / ((value18 * ((value16 * 0.0f) + (value20 * -0.0f))) + ((value14 * value21) - (value13 * value12)));
    value23 = value15 * value12;
    value22 = value18 * -0.0f;
    value25 = (value14 + value22) * value15;
    value12 = load<F32>(arg2, 0);
    if (value12 != 1.0f) {
        value26 = load<F64>(arg1, 168) * F64(value12);
        minimum = __builtin_wasm_min_f64(value26, 1.0);
        value26 = U32(value26 < 0.0) ? 0.0 : minimum;
        store<F64>(arg1, 168, value26);
        setopacity(load<U32>(arg1, 228), F32(value26));
    }
    value12 = 0.0f;
    value6 = load<U32>(arg2, 12);
    if (value6) {
        value9 = load<U32>(value6, 4);
        if (!value9) {
            goto done7;
        }
        do {
            browserhooks562((frame + 40u), value6, value7);
            value24 = load<F32>(frame, 40);
            value11 = U32(value11 < value24) ? value24 : value11;
            value12 = value12 + load<F32>(frame, 44);
            ++value7;
            word0 = value7;
        } while (word0 != value9);
        value6 = load<U32>(arg2, 12);
    done7:;
        browserhooks562((frame + 40u), value6, 0u);
        real0 = load<F32>(frame, 40);
        value24 = real0 + load<F32>(arg2, 16);
        value11 = U32(value11 < value24) ? value24 : value11;
    }
    value22 = value17 * (value15 * (value13 + value22));
    value21 = (value21 * value15) * value19;
    value13 = (value13 * value10) - (value20 * value18);
    value17 = (value17 * value25) - (value23 * value19);
    value10 = ((value14 * value10) - (value16 * value18)) * value15;
    value18 = load<F32>(arg2, 20);
    store<F32>(frame, 244, arg5);
    store<F32>(frame, 240, arg4);
    store<F32>(frame, 236, arg5);
    store<F32>(frame, 232, arg4);
    value11 = value11 + value18;
    value6 = load<U32>((arg2 + 64u), 0u);
    if (!value6) {
        value20 = 0.0f;
        real0 = value12;
        goto done10;
    }
    word0 = value6;
    word1 = load<U32>(value6, 0);
    word1 = load<U32>(word1, 16);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    word0 = frame + 40u;
    word1 = value6;
    word2 = frame + 232u;
    word3 = load<U32>(value6, 0);
    word3 = load<U32>(word3, 8);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    value20 = load<F32>(frame, 40);
    value11 = U32(value11 < value20) ? value20 : value11;
    real0 = value12 + load<F32>(frame, 44);
done10:;
    value18 = real0;
    value14 = value21 - value22;
    value13 = value13 * value15;
    value15 = value17 - value10;
    switch (U32(load<U8>(arg2, 69))) {
        case 0: goto done13;
        case 1: goto done12;
        case 2: goto done14;
        default: goto done12;
    }
done14:;
    value15 = value15 - value18;
    goto done12;
done13:;
    value15 = value15 + (value18 * -0.5f);
done12:;
    value10 = value13 + value14;
    switch (U32(load<U8>(arg2, 70))) {
        case 0: goto done16;
        case 1: goto done15;
        case 2: goto done17;
        default: goto done15;
    }
done17:;
    value10 = value10 - value11;
    goto done15;
done16:;
    value10 = value10 + (value11 * -0.5f);
done15:;
    value16 = load<F32>(arg2, 28);
    value17 = load<F32>(arg2, 36);
    value19 = load<F32>(arg2, 32);
    value21 = load<F32>(arg2, 24);
    savecanvas(load<U32>(arg1, 228));
    copydest = copymemory(((frame + 40u) | 4u), arg1, 184u);
    value26 = load<F64>(arg1, 168) * 0.5;
    minimum2 = __builtin_wasm_min_f64(value26, 1.0);
    value26 = U32(value26 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg1, 168, value26);
    setopacity(load<U32>(arg1, 228), F32(value26));
    beginpath(load<U32>(arg1, 228));
    value23 = load<F32>(arg2, 28);
    value22 = load<F32>(arg2, 32);
    value13 = load<F32>(arg2, 36);
    value14 = load<F32>(arg2, 24);
    applytransform(arg1);
    word0 = load<U32>(arg1, 228);
    arg4 = arg4 - (value16 + 5.0f);
    value16 = value17 + 5.0f;
    value10 = U32(value10 < value16) ? value16 : value10;
    arg4 = U32((value11 + value10) > arg4) ? (arg4 - value11) : value10;
    arg5 = arg5 - (value19 + 5.0f);
    value10 = value21 + 5.0f;
    value15 = U32(value10 > value15) ? value10 : value15;
    value15 = U32((value18 + value15) > arg5) ? (arg5 - value18) : value15;
    roundedrect(word0, (arg4 - value13), (value15 - value14), (value11 + (value13 + value23)), (value18 + (value14 + value22)), 5.0f, 5.0f, 5.0f, 5.0f);
    store<U8>(frame, 6, 0u);
    store<U8>(frame, 34, 0u);
    store<U16>(frame, 32, 0u);
    store<U16>(frame, 4, 0u);
    setfillcolor(arg1, (frame + 4u));
    fillpath(load<U32>(arg1, 228));
    arg1 = copymemory(arg1, copydest, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    value10 = value15 + -2.0f;
    value6 = load<U32>(arg2, 12);
    if (value6) {
        indirect612(value6, arg1, arg4, value10);
    }
    if (load<U32>(arg2, 64)) {
        store<U64>(frame, 24, load<U64>(arg1, 16));
        store<U64>(frame, 16, load<U64>(arg1, 8));
        store<U64>(frame, 8, load<U64>(arg1, 0));
        store<U8>(arg1, 48, 1u);
        value17 = load<F32>(arg1, 16);
        value16 = value17 * 0.0f;
        value13 = load<F32>(arg1, 0);
        value14 = load<F32>(arg1, 8);
        arg5 = value16 + (value13 + (value14 * 0.0f));
        store<F32>(arg1, 0, arg5);
        value16 = value16 + (value14 + (value13 * 0.0f));
        store<F32>(arg1, 8, value16);
        value19 = value12 + value10;
        value10 = value17 + ((value13 * arg4) + (value14 * value19));
        store<F32>(arg1, 16, value10);
        value21 = load<F32>(arg1, 20);
        value17 = value21 * 0.0f;
        value13 = load<F32>(arg1, 4);
        value14 = load<F32>(arg1, 12);
        value12 = value17 + (value13 + (value14 * 0.0f));
        store<F32>(arg1, 4, value12);
        value17 = value17 + (value14 + (value13 * 0.0f));
        store<F32>(arg1, 12, value17);
        value13 = value21 + ((value13 * arg4) + (value19 * value14));
        store<F32>(arg1, 20, value13);
        if (load<U8>(arg2, 68)) {
            value14 = value13 * 0.0f;
            store<F32>(arg1, 12, (value14 + ((value12 * 0.0f) + value17)));
            value19 = value10 * 0.0f;
            store<F32>(arg1, 8, (value19 + ((arg5 * 0.0f) + value16)));
            real1 = value14;
            value14 = value17 * 0.0f;
            store<F32>(arg1, 4, (real1 + (value12 + value14)));
            value16 = value16 * 0.0f;
            store<F32>(arg1, 0, (value19 + (arg5 + value16)));
            real2 = value12;
            value12 = (value11 - value20) * 0.5f;
            store<F32>(arg1, 20, (value13 + ((real2 * value12) + value14)));
            store<F32>(arg1, 16, (value10 + ((arg5 * value12) + value16)));
        }
        value6 = load<U32>(arg2, 64);
        word0 = value6;
        word1 = load<U32>(value6, 0);
        word1 = load<U32>(word1, 16);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        store<U64>(frame, 48, load<U64>(frame, 240));
        arg5 = load<F32>(frame, 236);
        store<F32>(frame, 96, arg5);
        value12 = load<F32>(frame, 232);
        store<F32>(frame, 92, value12);
        store<F32>(frame, 80, arg5);
        store<F32>(frame, 76, value12);
        store<U64>(frame, 40, load<U64>(frame, 232));
        store<U32>(frame, 64, arg1);
        store<F64>(frame, 56, F64(arg3));
        store<U64>(frame, 84, 0ull);
        store<U64>(frame, 68, 0ull);
        word0 = value6;
        word1 = frame + 40u;
        word2 = load<U32>(value6, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        store<U64>(arg1, 16, load<U64>(frame, 24));
        store<U64>(arg1, 8, load<U64>(frame, 16));
        store<U64>(arg1, 0, load<U64>(frame, 8));
        store<U8>(arg1, 48, 1u);
    }
    arg2 = load<U32>(arg2, 56);
    if (arg2) {
        store<U32>(frame, 40, arg1);
        store<F32>(frame, 8, arg4);
        store<F32>(frame, 444, value15);
        store<F32>(frame, 440, value11);
        store<F32>(frame, 436, value18);
        word0 = arg2;
        word1 = frame + 40u;
        word2 = frame + 8u;
        word3 = frame + 444u;
        word4 = frame + 440u;
        word5 = frame + 436u;
        word6 = load<U32>(arg2, 0);
        word6 = load<U32>(word6, 24);
        reinterpret_cast<void(*)(U32, U32, U32, U32, U32, U32)>(word6)(word0, word1, word2, word3, word4, word5);
    }
    arg1 = copymemory(arg1, value8, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done2:;
    clientmem::popframe(frame, 448);
}

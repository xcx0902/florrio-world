#include "functions.hpp"
#include "slotmaps.hpp"
#include "flatset.hpp"
#include "textdigits.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 367
U32 recordwriters367(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    store<U32>(arg1, 0, 443412u);
    owners424((arg1 + 4u));
    store<U32>(arg1, 439, 0u);
    store<U32>(arg1, 436, 0u);
    store<U32>(arg1, 624, 0u);
    store<U32>(arg1, 576, 0u);
    store<U64>(arg1, 568, 0ull);
    store<U32>(arg1, 520, 0u);
    store<U64>(arg1, 512, 0ull);
    store<U32>(arg1, 464, 0u);
    store<U64>(arg1, 456, 0ull);
    store<U32>(arg1, 448, 4294967295u);
    store<U8>(arg1, 445, 0u);
    store<U16>(arg1, 443, 257u);
    if (arg2 == load<U32>(5438088u, 0)) {
        store<U32>(5438088u, 0, arg1);
    }
    if (arg2 == load<U32>(5438096u, 0)) {
        store<U32>(5438096u, 0, arg1);
    }
    if (arg2 == load<U32>(5438100u, 0)) {
        store<U32>(5438100u, 0, arg1);
    }
    if (arg2 == load<U32>(5438092u, 0)) {
        store<U32>(5438092u, 0, arg1);
    }
    value3 = load<U32>(5438124u, 0);
    if (!value3) goto done6;
    value2 = load<U32>(5438132u, 0);
    value3 = value2 + (value3 << 2);
    do {
        if (arg2 == load<U32>(value2, 0)) {
            store<U32>(value2, 0, arg1);
            goto done6;
        }
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done6:;
    value3 = load<U32>(5438136u, 0);
    if (!value3) goto done9;
    value2 = load<U32>(5438144u, 0);
    value3 = value2 + (value3 << 2);
    do {
        if (arg2 == load<U32>(value2, 0)) {
            store<U32>(value2, 0, arg1);
            goto done9;
        }
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done9:;
    value4 = load<U32>(5438160u, 0);
    if (!value4) goto done12;
    value2 = load<U32>(5438168u, 0);
    value3 = value2 ? value2 : 5438176u;
    value2 = value3;
    word0 = value2;
    value4 = value4 * 48u;
    value5 = value4 - 48u;
    if (!(udiv(value5, 48u) & 1u)) {
        if (arg2 == load<U32>(value3, 28)) {
            store<U32>(value3, 28, arg1);
        }
        if (arg2 == load<U32>(value3, 32)) {
            store<U32>(value3, 32, arg1);
        }
        value2 = value3 + 48u;
    }
    if (value5 < 48u) goto done12;
    value3 = value3 + value4;
    do {
        if (arg2 == load<U32>(value2, 28)) {
            store<U32>(value2, 28, arg1);
        }
        if (arg2 == load<U32>(value2, 32)) {
            store<U32>(value2, 32, arg1);
        }
        if (arg2 == load<U32>(value2, 76)) {
            store<U32>(value2, 76, arg1);
        }
        if (arg2 == load<U32>(value2, 80)) {
            store<U32>(value2, 80, arg1);
        }
        value2 = value2 + 96u;
        word0 = value2;
    } while (word0 != value3);
done12:;
    owners1258(arg1, arg2);
    return arg1;
}

// 原函式 381
void recordwriters381(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    word0 = values976(4612208u, arg1, arg2);
    recordwriters1631(4612208u);
    clientmem::popframe(frame, 16);
}

// 原函式 387
void recordwriters387(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(16);
    store<U8>(input, 404, 0u);
    value3 = input + 300u;
    value2 = load<U32>(input, 304);
    if (!value2) {
        store<U64>(frame, 0, 0ull);
        store<U32>(input, 400, load<U32>(input, 260));
        browserhooks395((input + 256u), frame);
        store<U8>(frame, 15, 0u);
        browserhooks380(value3, (frame + 15u));
        if (((U32(load<U8>(input, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(input, 404, 0u);
        }
        store<U32>(input, 392, 4u);
        goto done3;
    }
    word0 = (value2 + load<U32>(value3, 0)) - 1u;
    if (U32(load<U8>(word0, 0)) != 5u) goto done3;
    value2 = load<U32>(input, 400);
    if (S32(value2) < 0) goto done2;
    value4 = load<U32>(input, 260);
    if (S32(value4) <= S32(value2)) goto done2;
    word1 = load<U32>(input, 256) + (value2 << 3);
    store<U64>(frame, 0, load<U64>(word1, 0));
    store<U32>(input, 400, value4);
    browserhooks395((input + 256u), frame);
    store<U8>(frame, 15, 0u);
    browserhooks380(value3, (frame + 15u));
    if (((U32(load<U8>(input, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(input, 404, 0u);
    }
    store<U32>(input, 392, 4u);
done3:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 432
void recordwriters432(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U32>(arg1, 24, load<U32>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    value2 = U32(load<U8>(arg2, 28));
    store<U32>(arg1, 40, 0u);
    value3 = arg1 + 32u;
    store<U64>(value3, 0, 0ull);
    store<U8>(arg1, 28, value2);
    value5 = arg2 + 32u;
    value2 = load<U32>(value5, 0);
    store<U32>(arg1, 32, value2);
    value6 = load<U32>(arg2, 40);
    store<U32>(arg1, 40, value6);
    value4 = load<U32>(arg2, 36);
    store<U32>(arg1, 36, value4);
    if (value6) {
        store<U32>(value6, 4, value3);
        value4 = load<U32>(arg1, 36);
    }
    if (value4) {
        store<U32>(value4, 8, value3);
    }
    if (!value2) goto done4;
    if (value5 == load<U32>(value2, 4)) {
        store<U32>(value2, 4, value3);
    }
    if (load<U32>(value2, 8) != value5) goto done4;
    store<U32>(value2, 8, value3);
done4:;
    store<U32>(arg2, 40, 0u);
    store<U64>(arg2, 32, 0ull);
    store<U64>(arg1, 44, load<U64>(arg2, 44));
    store<U8>(arg1, 60, U32(load<U8>(arg2, 60)));
    store<U64>(arg1, 52, load<U64>(arg2, 52));
    store<U32>(arg1, 72, load<U32>(arg2, 72));
    value2 = arg2 + 64u;
    store<U64>((arg1 + 64u), 0u, load<U64>(value2, 0));
    store<U32>(arg2, 72, 0u);
    store<U64>(value2, 0, 0ull);
    store<U64>(arg1, 84, load<U64>(arg2, 84));
    store<U64>(arg1, 76, load<U64>(arg2, 76));
    store<U64>(arg1, 92, load<U64>(arg2, 92));
    store<U32>(arg1, 100, load<U32>(arg2, 100));
    store<U64>(arg1, 104, load<U64>(arg2, 104));
    store<U64>(arg1, 112, load<U64>(arg2, 112));
    store<U8>(arg1, 120, U32(load<U8>(arg2, 120)));
    store<U64>(arg1, 124, load<U64>(arg2, 124));
    store<U32>(arg1, 132, load<U32>(arg2, 132));
    store<U32>(arg2, 132, 0u);
    store<U64>(arg2, 124, 0ull);
    store<U64>(arg1, 144, load<U64>(arg2, 144));
    store<U64>(arg1, 136, load<U64>(arg2, 136));
    store<F32>(arg1, 152, load<F32>(arg2, 152));
    store<U8>(arg1, 172, U32(load<U8>(arg2, 172)));
    store<U64>(arg1, 164, load<U64>(arg2, 164));
    store<U64>(arg1, 156, load<U64>(arg2, 156));
    store<U32>(arg1, 184, load<U32>(arg2, 184));
    store<U64>(arg1, 176, load<U64>(arg2, 176));
    store<U32>(arg2, 184, 0u);
    store<U64>(arg2, 176, 0ull);
    store<U64>(arg1, 196, load<U64>(arg2, 196));
    store<U64>(arg1, 188, load<U64>(arg2, 188));
    store<F32>(arg1, 204, load<F32>(arg2, 204));
    value2 = load<U32>(arg2, 208);
    store<U32>(arg2, 208, 0u);
    store<U32>(arg1, 208, value2);
    store<U64>(arg1, 212, load<U64>(arg2, 212));
    store<U64>(arg1, 220, load<U64>(arg2, 220));
    store<U64>(arg1, 228, load<U64>(arg2, 228));
    store<U64>(arg1, 233, load<U64>(arg2, 233));
    store<U32>(arg1, 252, 0u);
    store<U64>(arg1, 244, 0ull);
    store<U32>(arg1, 244, load<U32>(arg2, 244));
    store<U32>(arg1, 248, load<U32>(arg2, 248));
    store<U32>(arg1, 252, load<U32>(arg2, 252));
    store<U32>(arg2, 252, 0u);
    store<U64>(arg2, 244, 0ull);
    store<U16>(arg1, 272, U32(load<U16>(arg2, 272)));
    store<U64>(arg1, 264, load<U64>(arg2, 264));
    store<U64>(arg1, 256, load<U64>(arg2, 256));
}

// 原函式 433
U32 recordwriters433(U32 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, word0, word1, word2;
    F64 value12 = 0, value13 = 0, decimal0;
    F64 magnitude;
    F64 magnitude2;
    F64 magnitude3;
    F64 magnitude4;
    F64 magnitude5;
    F64 magnitude6;
    F64 magnitude7;
    F64 magnitude8;
    if (U32(load<U16>(arg1, 448)) == 3u) {
        value4 = 4294967295u;
        decimal0 = load<F64>(arg1, 240) - arg2;
        if ((decimal0 * (load<F64>(arg1, 248) - arg2)) <= 0.0) goto done2;
    }
    value8 = arg1 + 240u;
    value7 = load<U8>(arg1, 454);
    if (!value7) {
        value7 = 0u;
        goto done4;
    }
    do {
        value6 = value5 << 3;
        value10 = (arg1 + value6) + 344u;
        value12 = load<F64>(value10, 0);
        value4 = 4294967295u;
        value11 = value6 + value8;
        value13 = load<F64>(value11, 0);
        if (U32(arg2 == value13) & U32(arg3 == value12)) goto done2;
        if (!U32((__builtin_fabs((value13 - arg2))) < 3.0517578125e-05)) goto done8;
        if (!U32((__builtin_fabs((value12 - arg3))) < 3.0517578125e-05)) goto done8;
        magnitude = __builtin_fabs(arg2);
        word1 = magnitude < 8.881784197001252e-16;
        magnitude2 = __builtin_fabs(value13);
        word2 = magnitude2 < 8.881784197001252e-16;
        if ((word2 ? 0u : word1)) goto done9;
        magnitude3 = __builtin_fabs((arg2 + -1.0));
        word1 = magnitude3 < 8.881784197001252e-16;
        magnitude4 = __builtin_fabs((value13 + -1.0));
        word2 = magnitude4 < 8.881784197001252e-16;
        if ((word2 ? 0u : word1)) goto done9;
        magnitude5 = __builtin_fabs(arg3);
        word1 = magnitude5 < 8.881784197001252e-16;
        magnitude6 = __builtin_fabs(value12);
        word2 = magnitude6 < 8.881784197001252e-16;
        if ((word2 ? 0u : word1)) goto done9;
        magnitude7 = __builtin_fabs((arg3 + -1.0));
        if (!U32(magnitude7 < 8.881784197001252e-16)) goto done2;
        magnitude8 = __builtin_fabs((value12 + -1.0));
        if (magnitude8 < 8.881784197001252e-16) goto done2;
    done9:;
        value6 = value5 + 1u;
        value4 = value7 + (value5 ^ 4294967295u);
        word0 = buffers447((arg1 + (value5 << 4)), (arg1 + (value6 << 4)), (value4 << 4));
        value6 = value6 << 3;
        value4 = value4 << 3;
        word0 = buffers447(value11, (value8 + value6), value4);
        word0 = buffers447(value10, ((arg1 + value6) + 344u), value4);
        value4 = U32(load<U8>(arg1, 454)) - 1u;
        store<U8>(arg1, 454, value4);
        value6 = load<U16>(arg1, 448);
        value7 = 4294967295u << (value5 & 31);
        store<U16>(arg1, 448, (value6 - (value7 & (value6 >> 1))));
        value6 = load<U16>(arg1, 450);
        store<U16>(arg1, 450, (value6 - ((value6 >> 1) & value7)));
        value7 = value4 & 255u;
        goto done6;
    done8:;
        ++value5;
        word0 = value5;
    } while (word0 != value7);
    value4 = value7;
done6:;
    value6 = 0u;
    if (!(value4 & 255u)) {
        value5 = 0u;
        goto done4;
    }
    value5 = 0u;
    do {
        if (arg2 < (load<F64>((value8 + (value5 << 3)), 0u))) {
            value6 = value4;
            goto done4;
        }
        ++value5;
        word0 = value5;
    } while (word0 != value7);
    value6 = value4;
    value5 = value7;
done4:;
    value4 = 0u;
    if (U32(load<U8>(arg1, 455)) > (value6 & 255u)) {
        value6 = value7 - value5;
        if (S32(value6) > 0) {
            value4 = value5 + 1u;
            word0 = buffers447((arg1 + (value4 << 4)), (arg1 + (value5 << 4)), (value6 << 4));
            value4 = value4 << 3;
            value7 = value5 << 3;
            value6 = value6 << 3;
            word0 = buffers447((value8 + value4), (value8 + value7), value6);
            word0 = value4;
            value4 = arg1 + 344u;
            word0 = buffers447((word0 + value4), (value4 + value7), value6);
            value6 = load<U16>(arg1, 448);
            value4 = 4294967295u << (value5 & 31);
            store<U16>(arg1, 448, ((value6 & value4) + value6));
            word1 = value4;
            value4 = load<U16>(arg1, 450);
            store<U16>(arg1, 450, ((word1 & value4) + value4));
        }
        value4 = arg1 + (value5 << 4);
        store<U64>(value4, 0, load<U64>(arg4, 0));
        store<U64>(value4, 8, load<U64>(arg4, 8));
        value4 = 4294967295u;
        if (arg2 < 0.0) goto done2;
        if (arg2 > 1.0) goto done2;
        if (arg3 < 0.0) goto done2;
        if (arg3 > 1.0) goto done2;
        arg4 = value5 << 3;
        store<F64>((value8 + arg4), 0u, arg2);
        store<F64>((arg1 + arg4), 344u, arg3);
        value9 = U32(load<U8>(arg1, 454)) + 1u;
        value4 = value5;
    }
    store<U8>(arg1, 454, value9);
done2:;
    return value4;
}

// 原函式 440
U32 recordwriters440(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg4);
    arg1 = buffers736(arg1, arg2, arg3, arg4);
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 445
void appendtextbyte(U32 dest, U32 byte) {
    U32 capacity, data;
    U32 length = load<U8>(dest, 11);
    if (length < 128u) {
        capacity = 10u;
        if (length == capacity) goto grow;
        store<U8>(dest, 11, length + 1u);
        data = dest;
        goto write;
    }
    length = load<U32>(dest, 4);
    capacity = (load<U32>(dest, 8) & 0x7fffffffu) - 1u;
    if (length == capacity) {
    grow:
        growtextstorage(dest, capacity, 1u, capacity, capacity);
        length = capacity;
    }
    data = load<U32>(dest, 0);
    store<U32>(dest, 4, length + 1u);
write:
    const U32 tail = data + length;
    store<U8>(tail, 0, byte);
    store<U8>(tail, 1, 0u);
}

// 原函式 465
U32 recordwriters465(U32 arg1, U32 arg2) {
    store<U32>(arg1, 0, 443412u);
    owners424((arg1 + 4u));
    store<U32>(arg1, 439, 0u);
    store<U32>(arg1, 436, 0u);
    store<U32>(arg1, 624, 0u);
    store<U32>(arg1, 576, 0u);
    store<U64>(arg1, 568, 0ull);
    store<U32>(arg1, 520, 0u);
    store<U64>(arg1, 512, 0ull);
    store<U32>(arg1, 464, 0u);
    store<U64>(arg1, 456, 0ull);
    store<U32>(arg1, 448, 4294967295u);
    store<U8>(arg1, 445, 0u);
    store<U16>(arg1, 443, 257u);
    store<U8>(arg1, 629, U32(arg2 != 1u));
    store<U8>(arg1, 628, 0u);
    store<U32>(arg1, 0, 4428252u);
    return arg1;
}

// 原函式 466
void recordwriters466(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0;
    F32 value4 = 0, value5 = 0;
    store<U8>(arg1, 28, 1u);
    store<U32>(arg1, 24, 4294967295u);
    store<U8>(arg1, 20, 0u);
    store<U8>(arg1, 12, 0u);
    store<U64>(arg1, 4, 3212836864ull);
    store<U16>(arg1, 0, 257u);
    store<U8>(arg1, 16, 0u);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    value2 = arg1 + 32u;
    store<U32>(value2, 0, 5989544u);
    value3 = load<U32>(5989552u, 0);
    store<U32>(arg1, 40, 0u);
    store<U32>(arg1, 36, value3);
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value2);
    }
    if (value3) {
        store<U32>(value3, 8, value2);
    }
    store<U32>(5989552u, 0, value2);
    store<U8>(arg1, 75, 0u);
    store<U8>(arg1, 60, 0u);
    store<U8>(arg1, 52, 0u);
    store<U8>(arg1, 48, 0u);
    store<U8>(arg1, 44, 0u);
    store<U8>(arg1, 135, 2u);
    store<U8>(arg1, 120, 0u);
    store<U8>(arg1, 112, 0u);
    store<U8>(arg1, 108, 0u);
    store<U8>(arg1, 104, 0u);
    store<U32>(arg1, 100, 0u);
    store<U64>(arg1, 92, 4294967296ull);
    store<U64>(arg1, 84, 4719772410523796111ull);
    store<U16>(arg1, 80, 0u);
    store<U32>(arg1, 76, 16777215u);
    store<U8>((arg1 + 64u), 0u, 0u);
    store<U16>(arg1, 124, 30770u);
    store<U8>(arg1, 126, 0u);
    store<U8>(arg1, 156, 0u);
    store<U8>(arg1, 160, 0u);
    store<U8>(arg1, 164, 0u);
    store<U8>(arg1, 172, 0u);
    store<U8>(arg1, 187, 0u);
    store<U32>(arg1, 136, 16777215u);
    store<U16>(arg1, 140, 0u);
    store<U64>(arg1, 144, 4719772410523796111ull);
    store<U32>(arg1, 152, 0u);
    store<U8>(arg1, 240, 0u);
    store<U32>(arg1, 236, 0u);
    store<U64>(arg1, 196, 4719772410523796111ull);
    store<U16>(arg1, 192, 0u);
    store<U32>(arg1, 188, 16777215u);
    store<U8>(arg1, 176, 0u);
    store<U64>(arg1, 216, 0ull);
    store<U64>(arg1, 224, 0ull);
    store<U8>(arg1, 232, 0u);
    store<U64>(arg1, 244, 0ull);
    store<U64>(arg1, 252, 0ull);
    store<U64>(arg1, 260, 0ull);
    store<U64>(arg1, 265, 0ull);
    store<U64>(arg1, 204, 0ull);
    store<U16>(arg1, 212, 0u);
    if (load<U8>(arg1, 8)) goto done7;
    if (load<U8>(arg1, 9)) goto done7;
    value5 = load<F32>(arg1, 4);
    goto done6;
done7:;
    store<U8>(arg1, 28, 1u);
    store<U16>(arg1, 8, 0u);
    value4 = load<F32>(arg1, 4);
    store<U32>(arg1, 4, 3212836864u);
    value5 = -1.0f;
    if (value4 == -1.0f) goto done6;
    store<F32>(arg1, 4, value4);
    goto done5;
done6:;
    if (arg2 == value5) goto done4;
    store<U8>(arg1, 28, 1u);
    store<F32>(arg1, 4, arg2);
    goto done4;
done5:;
    if (arg2 == value4) goto done4;
    store<F32>(arg1, 4, arg2);
done4:;
}

// 原函式 472
U32 zerothreewords(U32 dest) {
    for (U32 i = 0; i != 3u; ++i) store<U32>(dest + (i << 2), 0, 0u);
    return dest;
}

// 原函式 473
void recordwriters473(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg4);
    word0 = buffers736(arg1, arg2, (arg3 ? arg3 : 4601969u), arg4);
    clientmem::popframe(frame, 16);
}

// 原函式 476
U32 appendtextbytes(U32 dest, U32 src, U32 count) {
    const textview text{dest};
    const U32 capacity = text.capacity();
    const U32 length = text.size();
    if (count <= capacity - length) {
        if (!count) return dest;
        const U32 data = text.data();
        copyifnonempty(data + length, src, count);
        const U32 end = count + length;
        if (text.external()) store<U32>(dest, 4, end);
        else store<U8>(dest, 11, end);
        store<U8>(end + data, 0, 0u);
    } else {
        growandreplacetext(dest, capacity, count + length - capacity, length, length, 0u, count, src);
    }
    return dest;
}

// 原函式 479
void recordwriters479(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value7 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value2 = load<U32>(arg2, 8);
        value6 = value2 + 1u;
        store<U32>(arg2, 8, value6);
        value3 = value2 + 2u;
        if (value3 > value4) goto done3;
        store<U32>(arg2, 8, value3);
        value5 = load<S8>((value6 + value7), 0u);
        value6 = value5 & 127u;
        if (S32(value5) >= 0) goto done4;
        if (value3 == value4) goto done4;
        value5 = 0u;
        value2 = value2 + 3u;
        if (value2 <= value4) goto done7;
        value2 = value3;
        goto done6;
    }
    value2 = load<U32>(arg2, 8);
    value3 = value2 + 1u;
    if (value3 > value4) goto done3;
    store<U32>(arg2, 8, value3);
    value5 = load<S8>((value2 + value7), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value5 = 0u;
    value2 = value2 + 2u;
    if (value4 < value2) {
        value2 = value3;
        goto done9;
    }
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done9:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value4 < value3) {
        value3 = value2;
        goto done4;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value2 = value3 + 1u;
    if (value2 > value4) goto done4;
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value3 <= value4) goto done5;
    value3 = value2;
    goto done4;
done7:;
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done6:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value4 < value3) {
        value3 = value2;
        goto done4;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value2 = value3 + 1u;
    if (value2 > value4) goto done4;
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value3 <= value4) goto done5;
    value3 = value2;
    goto done4;
done5:;
    store<U32>(arg2, 8, value3);
done4:;
    store<U8>(arg1, 0, value6);
    value2 = 0u;
    if (!(value6 & 255u)) goto done21;
    word0 = value4;
    value4 = value3 + 1u;
    if (word0 < value4) goto done21;
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done21:;
    store<U8>(arg1, 1, value2);
    if (((value6 - 119u) & 255u) < 138u) goto done3;
    if (!((value2 & 255u) < 10u)) {
    done3:;
        store<U16>(arg1, 0, 0u);
    }
}

// 原函式 480
void recordwriters480() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    U32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, word1;
    U32 word2;
    frame = clientmem::pushframe(432);
    if (!load<U8>(6474500u, 0)) {
        store<U8>(6474382u, 0, 97u);
        store<U16>(6474380u, 0, 42782u);
        store<U32>(frame, 428, 6u);
        store<U32>(frame, 424, 384271u);
        store<U64>(frame, 32, load<U64>(frame, 424));
        store<U16>(6474384u, 0, (recordwriters802((frame + 32u))));
        recordwriters547((frame + 384u), 391301u);
        word1 = load<U32>(frame, 384);
        word2 = load<U32>(frame, 388);
        value3 = browserhooks507((frame + 392u), word1, word2);
        recordwriters547((frame + 376u), 389538u);
        word1 = load<U32>(frame, 376);
        word2 = load<U32>(frame, 380);
        value6 = browserhooks507((value3 + 8u), word1, word2);
        recordwriters547((frame + 368u), 389364u);
        word1 = load<U32>(frame, 368);
        word2 = load<U32>(frame, 372);
        value7 = browserhooks507((value3 + 16u), word1, word2);
        recordwriters547((frame + 360u), 389164u);
        word1 = load<U32>(frame, 360);
        word2 = load<U32>(frame, 364);
        value8 = browserhooks507((value3 + 24u), word1, word2);
        owners1069(6474388u, value3, 4u);
        store<U8>(6474406u, 0, 184u);
        store<U16>(6474404u, 0, 56556u);
        store<U32>(frame, 356, 6u);
        store<U32>(frame, 352, 370138u);
        store<U32>(6474400u, 0, 0u);
        store<U64>(frame, 24, load<U64>(frame, 352));
        store<U16>(6474408u, 0, (recordwriters802((frame + 24u))));
        recordwriters547((frame + 304u), 391280u);
        word1 = load<U32>(frame, 304);
        word2 = load<U32>(frame, 308);
        value1 = browserhooks507((frame + 312u), word1, word2);
        recordwriters547((frame + 296u), 389517u);
        word1 = load<U32>(frame, 296);
        word2 = load<U32>(frame, 300);
        value9 = browserhooks507((value1 + 8u), word1, word2);
        recordwriters547((frame + 288u), 389343u);
        word1 = load<U32>(frame, 288);
        word2 = load<U32>(frame, 292);
        value10 = browserhooks507((value1 + 16u), word1, word2);
        recordwriters547((frame + 280u), 389143u);
        word1 = load<U32>(frame, 280);
        word2 = load<U32>(frame, 284);
        value11 = browserhooks507((value1 + 24u), word1, word2);
        recordwriters547((frame + 272u), 389104u);
        word1 = load<U32>(frame, 272);
        word2 = load<U32>(frame, 276);
        value12 = browserhooks507((value1 + 32u), word1, word2);
        owners1069(6474412u, value1, 5u);
        store<U8>(6474430u, 0, 186u);
        store<U16>(6474428u, 0, 34135u);
        store<U32>(6474424u, 0, 4u);
        store<U32>(frame, 268, 5u);
        store<U32>(frame, 264, 384368u);
        store<U64>(frame, 16, load<U64>(frame, 264));
        store<U16>(6474432u, 0, (recordwriters802((frame + 16u))));
        recordwriters547((frame + 224u), 391415u);
        word1 = load<U32>(frame, 224);
        word2 = load<U32>(frame, 228);
        value4 = browserhooks507((frame + 232u), word1, word2);
        recordwriters547((frame + 216u), 389632u);
        word1 = load<U32>(frame, 216);
        word2 = load<U32>(frame, 220);
        value13 = browserhooks507((value4 + 8u), word1, word2);
        recordwriters547((frame + 208u), 389458u);
        word1 = load<U32>(frame, 208);
        word2 = load<U32>(frame, 212);
        value14 = browserhooks507((value4 + 16u), word1, word2);
        recordwriters547((frame + 200u), 389258u);
        word1 = load<U32>(frame, 200);
        word2 = load<U32>(frame, 204);
        value15 = browserhooks507((value4 + 24u), word1, word2);
        owners1069(6474436u, value4, 4u);
        store<U8>(6474454u, 0, 73u);
        store<U16>(6474452u, 0, 41018u);
        store<U32>(6474448u, 0, 2u);
        store<U32>(frame, 196, 6u);
        store<U32>(frame, 192, 396547u);
        store<U64>(frame, 8, load<U64>(frame, 192));
        store<U16>(6474456u, 0, (recordwriters802((frame + 8u))));
        recordwriters547((frame + 152u), 391761u);
        word1 = load<U32>(frame, 152);
        word2 = load<U32>(frame, 156);
        value5 = browserhooks507((frame + 160u), word1, word2);
        recordwriters547((frame + 144u), 389730u);
        word1 = load<U32>(frame, 144);
        word2 = load<U32>(frame, 148);
        value16 = browserhooks507((value5 + 8u), word1, word2);
        recordwriters547((frame + 136u), 389496u);
        word1 = load<U32>(frame, 136);
        word2 = load<U32>(frame, 140);
        value17 = browserhooks507((value5 + 16u), word1, word2);
        recordwriters547((frame + 128u), 389296u);
        word1 = load<U32>(frame, 128);
        word2 = load<U32>(frame, 132);
        value18 = browserhooks507((value5 + 24u), word1, word2);
        owners1069(6474460u, value5, 4u);
        store<U8>(6474478u, 0, 56u);
        store<U16>(6474476u, 0, 14479u);
        store<U32>(frame, 124, 3u);
        store<U32>(frame, 120, 385407u);
        store<U32>(6474472u, 0, 0u);
        store<U64>(frame, 0, load<U64>(frame, 120));
        store<U16>(6474480u, 0, recordwriters802(frame));
        recordwriters547((frame + 72u), 391535u);
        word1 = load<U32>(frame, 72);
        word2 = load<U32>(frame, 76);
        value2 = browserhooks507((frame + 80u), word1, word2);
        recordwriters547((frame + 64u), 389671u);
        word1 = load<U32>(frame, 64);
        word2 = load<U32>(frame, 68);
        value19 = browserhooks507((value2 + 8u), word1, word2);
        recordwriters547((frame + 56u), 389478u);
        word1 = load<U32>(frame, 56);
        word2 = load<U32>(frame, 60);
        value20 = browserhooks507((value2 + 16u), word1, word2);
        recordwriters547((frame + 48u), 389278u);
        word1 = load<U32>(frame, 48);
        word2 = load<U32>(frame, 52);
        value21 = browserhooks507((value2 + 24u), word1, word2);
        recordwriters547((frame + 40u), 389125u);
        word1 = load<U32>(frame, 40);
        word2 = load<U32>(frame, 44);
        value22 = browserhooks507((value2 + 32u), word1, word2);
        owners1069(6474484u, value2, 5u);
        store<U32>(6474496u, 0, 3u);
        indirect578(value22);
        indirect578(value21);
        indirect578(value20);
        indirect578(value19);
        indirect578(value2);
        indirect578(value18);
        indirect578(value17);
        indirect578(value16);
        indirect578(value5);
        indirect578(value15);
        indirect578(value14);
        indirect578(value13);
        indirect578(value4);
        indirect578(value12);
        indirect578(value11);
        indirect578(value10);
        indirect578(value9);
        indirect578(value1);
        indirect578(value8);
        indirect578(value7);
        indirect578(value6);
        indirect578(value3);
        store<U8>(6474500u, 0, 1u);
    }
    clientmem::popframe(frame, 432);
}

// 原函式 486
U32 assigninlinetext(U32 dest, U32 src, U32 length) {
    if (length <= 10u) {
        store<U8>(dest, 11, length);
        store<U8>(copyifnonempty(dest, src, length) + length, 0, 0u);
        return dest;
    }
    const U32 oldsize = load<U8>(dest, 11);
    growandreplacetext(dest, 10u, length - 10u, oldsize, 0u, oldsize, length, src);
    return dest;
}

// 原函式 487
void setmobdefinition(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    store<U8>(arg1, 8, 0u);
    store<U8>(arg1, 5, 0u);
    store<U8>(arg1, 4, arg3);
    store<U32>(arg1, 0, arg2);
    arg3 = 0u;
    value6 = load<U8>(arg4, 0);
    if (value6) {
        value5 = arg4 + 8u;
        arg3 = arg1 + 16u;
        value7 = (value6 - 1u) & 268435455u;
        value8 = value6 & 3u;
        if (!value8) {
            arg2 = value5;
            goto done3;
        }
        arg2 = value5;
        do {
            store<U64>(arg3, 0, load<U64>(arg2, 0));
            store<U64>(arg3, 8, load<U64>(arg2, 8));
            arg2 = arg2 + 16u;
            arg3 = arg3 + 16u;
            ++value9;
            word0 = value9;
        } while (word0 != value8);
    done3:;
        if (value7 > 2u) {
            value5 = value5 + (value6 << 4);
            do {
                store<U64>(arg3, 0, load<U64>(arg2, 0));
                store<U64>(arg3, 8, load<U64>(arg2, 8));
                store<U64>(arg3, 24, load<U64>(arg2, 24));
                store<U64>(arg3, 16, load<U64>(arg2, 16));
                store<U64>(arg3, 40, load<U64>(arg2, 40));
                store<U64>(arg3, 32, load<U64>(arg2, 32));
                store<U64>(arg3, 48, load<U64>(arg2, 48));
                store<U64>(arg3, 56, load<U64>(arg2, 56));
                arg3 = arg3 + 64u;
                arg2 = arg2 + 64u;
                word0 = arg2;
            } while (word0 != value5);
        }
        arg3 = U32(load<U8>(arg4, 0));
    }
    store<U8>(arg1, 504, 0u);
    store<U8>(arg1, 170, 0u);
    store<U16>(arg1, 168, 5u);
    store<U64>(arg1, 160, 18446744069414584321ull);
    store<U64>(arg1, 152, 4311744513ull);
    store<U32>(arg1, 148, 1081824209u);
    store<U32>(arg1, 144, arg5);
    store<U8>(arg1, 8, arg3);
    store<U8>((arg1 + 1136u), 0u, 0u);
    store<U8>((arg1 + 1080u), 0u, 0u);
    store<U8>((arg1 + 1072u), 0u, 0u);
    store<U8>(arg1, 1016, 0u);
    store<U8>(arg1, 1008, 0u);
    store<U8>(arg1, 952, 0u);
    store<U8>(arg1, 944, 0u);
    store<U8>(arg1, 888, 0u);
    store<U8>(arg1, 880, 0u);
    store<U8>(arg1, 824, 0u);
    store<U8>(arg1, 816, 0u);
    store<U8>(arg1, 760, 0u);
    store<U8>(arg1, 752, 0u);
    store<U8>(arg1, 696, 0u);
    store<U8>(arg1, 688, 0u);
    store<U8>(arg1, 632, 0u);
    store<U8>(arg1, 624, 0u);
    store<U8>(arg1, 568, 0u);
    store<U8>(arg1, 560, 0u);
    store<U8>(arg1, 496, 0u);
    store<U8>(arg1, 488, 0u);
    store<U8>(arg1, 480, 0u);
    store<U8>(arg1, 472, 0u);
    store<U8>(arg1, 464, 0u);
    store<U8>(arg1, 456, 0u);
    store<U8>(arg1, 448, 0u);
    store<U8>(arg1, 440, 0u);
    store<U8>(arg1, 432, 0u);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U8>(arg1, 408, 0u);
    store<U8>(arg1, 400, 0u);
    store<U8>(arg1, 392, 0u);
    store<U8>(arg1, 384, 0u);
    store<U8>(arg1, 376, 0u);
    store<U8>(arg1, 368, 0u);
    store<U8>(arg1, 360, 0u);
    store<U8>(arg1, 352, 0u);
    store<U8>(arg1, 344, 0u);
    store<U8>(arg1, 336, 0u);
    store<U8>(arg1, 328, 0u);
    store<U8>(arg1, 320, 0u);
    store<U8>(arg1, 312, 0u);
    store<U8>(arg1, 304, 0u);
    store<U8>(arg1, 296, 0u);
    store<U8>(arg1, 288, 0u);
    store<U8>(arg1, 280, 0u);
    store<U8>(arg1, 272, 0u);
    store<U8>(arg1, 264, 0u);
    store<U8>(arg1, 256, 0u);
    store<U8>(arg1, 248, 0u);
    store<U8>(arg1, 240, 0u);
    store<U8>(arg1, 232, 0u);
    store<U8>(arg1, 224, 0u);
    store<U8>(arg1, 216, 0u);
    store<U8>(arg1, 208, 0u);
    store<U8>(arg1, 200, 0u);
    store<U8>(arg1, 192, 0u);
    store<U64>(arg1, 177, 0ull);
    store<U64>(arg1, 172, 0ull);
}

// 原函式 497
void recordwriters497(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    value3 = recordreaders1735(arg2);
    word0 = value3;
    if ((U32(load<U8>(arg1, 11)) & 128u) >> 7) {
        word1 = (load<U32>(arg1, 8) & 2147483647u) - 1u;
        goto done3;
    }
    word1 = 1u;
done3:;
    value2 = word1;
    if (word0 <= word1) {
        value5 = textview{arg1}.data();
        value4 = value5;
        word0 = value4;
        value2 = arg2;
        arg2 = value3;
        if (arg2) {
            if (value2 == value4) goto done6;
            if ((value4 - value2) >= (arg2 << 2)) {
                if (!arg2) goto done6;
                do {
                    store<U32>(value4, 0, load<U32>(value2, 0));
                    value4 = value4 + 4u;
                    value2 = value2 + 4u;
                    --arg2;
                } while (arg2);
                goto done6;
            }
            if (!arg2) goto done6;
            do {
                --arg2;
                value6 = arg2 << 2;
                store<U32>((value4 + value6), 0u, (load<U32>((value2 + value6), 0u)));
            } while (arg2);
        done6:;
        }
        if ((U32(load<U8>(arg1, 11)) & 128u) >> 7) {
            store<U32>(arg1, 4, value3);
            goto done10;
        }
        store<U8>(arg1, 11, value3);
    done10:;
        store<U32>((value5 + (value3 << 2)), 0u, 0u);
        goto done2;
    }
    word0 = arg1;
    arg1 = textview{arg1}.size();
    owners1651(word0, value2, (value3 - value2), arg1, 0u, arg1, value3, arg2);
done2:;
}

// 原函式 499
U32 assignheaptext(U32 dest, U32 src, U32 length) {
    const U32 bytes = load<U32>(dest, 8) & 0x7fffffffu;
    if (length < bytes) {
        const U32 data = load<U32>(dest, 0);
        store<U32>(dest, 4, length);
        store<U8>(copyifnonempty(data, src, length) + length, 0, 0u);
        return dest;
    }
    const U32 oldsize = load<U32>(dest, 4);
    growandreplacetext(dest, bytes - 1u, length - bytes + 1u, oldsize, 0u, oldsize, length, src);
    return dest;
}

// 原函式 504
void recordwriters504(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U16>(arg1, 4, U32(load<U16>(arg2, 4)));
    store<U8>(arg1, 8, 0u);
    word0 = arg1;
    value5 = load<U8>(arg2, 8);
    if (value5) {
        value4 = arg2 + 16u;
        value3 = arg1 + 16u;
        value7 = (value5 - 1u) & 268435455u;
        value8 = value5 & 3u;
        if (!value8) {
            value2 = value4;
            goto done3;
        }
        value2 = value4;
        do {
            store<U64>(value3, 0, load<U64>(value2, 0));
            store<U64>(value3, 8, load<U64>(value2, 8));
            value2 = value2 + 16u;
            value3 = value3 + 16u;
            ++value6;
            word1 = value6;
        } while (word1 != value8);
    done3:;
        if (value7 > 2u) {
            value4 = value4 + (value5 << 4);
            do {
                store<U64>(value3, 0, load<U64>(value2, 0));
                store<U64>(value3, 8, load<U64>(value2, 8));
                store<U64>(value3, 24, load<U64>(value2, 24));
                store<U64>(value3, 16, load<U64>(value2, 16));
                store<U64>(value3, 40, load<U64>(value2, 40));
                store<U64>(value3, 32, load<U64>(value2, 32));
                store<U64>(value3, 48, load<U64>(value2, 48));
                store<U64>(value3, 56, load<U64>(value2, 56));
                value3 = value3 + 64u;
                value2 = value2 + 64u;
                word1 = value2;
            } while (word1 != value4);
        }
        word1 = load<U8>(arg2, 8);
        goto done2;
    }
    word1 = 0u;
done2:;
    store<U8>(word0, 8, word1);
    store<U8>(arg2, 8, 0u);
    store<U16>(arg1, 168, U32(load<U16>(arg2, 168)));
    store<U64>(arg1, 160, load<U64>(arg2, 160));
    store<U64>(arg1, 152, load<U64>(arg2, 152));
    store<U64>(arg1, 144, load<U64>(arg2, 144));
    store<U8>(arg1, 170, 0u);
    value5 = load<U8>(arg2, 170);
    if (!value5) goto done8;
    value4 = arg2 + 171u;
    value7 = value5 - 1u;
    value3 = arg1 + 171u;
    value8 = value5 & 7u;
    if (!value8) {
        value2 = value4;
        goto done9;
    }
    value6 = 0u;
    value2 = value4;
    do {
        store<U8>(value3, 0, U32(load<U8>(value2, 0)));
        ++value2;
        ++value3;
        ++value6;
        word0 = value6;
    } while (word0 != value8);
done9:;
    if (value7 < 7u) goto done8;
    value4 = value4 + value5;
    do {
        store<U8>(value3, 0, U32(load<U8>(value2, 0)));
        store<U8>(value3, 1, U32(load<U8>(value2, 1)));
        store<U8>(value3, 2, U32(load<U8>(value2, 2)));
        store<U8>(value3, 3, U32(load<U8>(value2, 3)));
        store<U8>(value3, 4, U32(load<U8>(value2, 4)));
        store<U8>(value3, 5, U32(load<U8>(value2, 5)));
        store<U8>(value3, 6, U32(load<U8>(value2, 6)));
        store<U8>(value3, 7, U32(load<U8>(value2, 7)));
        value3 = value3 + 8u;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value4);
done8:;
    store<U8>(arg1, 170, value5);
    store<U8>(arg2, 170, 0u);
    store<U32>(arg1, 180, 0u);
    store<U64>(arg1, 172, 0ull);
    store<U32>(arg1, 172, load<U32>(arg2, 172));
    store<U32>(arg1, 176, load<U32>(arg2, 176));
    store<U32>(arg1, 180, load<U32>(arg2, 180));
    store<U32>(arg2, 180, 0u);
    store<U64>(arg2, 172, 0ull);
    store<U8>(arg1, 192, U32(load<U8>(arg2, 192)));
    store<U64>(arg1, 184, load<U64>(arg2, 184));
    store<U8>(arg1, 208, U32(load<U8>(arg2, 208)));
    store<U64>(arg1, 200, load<U64>(arg2, 200));
    store<U8>(arg1, 224, U32(load<U8>(arg2, 224)));
    store<U64>(arg1, 216, load<U64>(arg2, 216));
    store<U8>(arg1, 240, U32(load<U8>(arg2, 240)));
    store<U64>(arg1, 232, load<U64>(arg2, 232));
    store<U8>(arg1, 256, U32(load<U8>(arg2, 256)));
    store<U64>(arg1, 248, load<U64>(arg2, 248));
    store<U64>(arg1, 264, load<U64>(arg2, 264));
    store<U8>(arg1, 272, U32(load<U8>(arg2, 272)));
    store<U64>(arg1, 280, load<U64>(arg2, 280));
    store<U8>(arg1, 288, U32(load<U8>(arg2, 288)));
    store<U8>(arg1, 304, U32(load<U8>(arg2, 304)));
    store<U64>(arg1, 296, load<U64>(arg2, 296));
    store<U64>(arg1, 312, load<U64>(arg2, 312));
    store<U8>(arg1, 320, U32(load<U8>(arg2, 320)));
    store<U64>(arg1, 328, load<U64>(arg2, 328));
    store<U8>(arg1, 336, U32(load<U8>(arg2, 336)));
    store<U64>(arg1, 344, load<U64>(arg2, 344));
    store<U8>(arg1, 352, U32(load<U8>(arg2, 352)));
    store<U64>(arg1, 360, load<U64>(arg2, 360));
    store<U8>(arg1, 368, U32(load<U8>(arg2, 368)));
    store<U8>(arg1, 384, U32(load<U8>(arg2, 384)));
    store<U64>(arg1, 376, load<U64>(arg2, 376));
    store<U64>(arg1, 392, load<U64>(arg2, 392));
    store<U8>(arg1, 400, U32(load<U8>(arg2, 400)));
    store<U64>(arg1, 408, load<U64>(arg2, 408));
    store<U8>(arg1, 416, U32(load<U8>(arg2, 416)));
    store<U8>(arg1, 432, U32(load<U8>(arg2, 432)));
    store<U64>(arg1, 424, load<U64>(arg2, 424));
    store<U64>(arg1, 440, load<U64>(arg2, 440));
    store<U8>(arg1, 448, U32(load<U8>(arg2, 448)));
    store<U64>(arg1, 456, load<U64>(arg2, 456));
    store<U8>(arg1, 464, U32(load<U8>(arg2, 464)));
    store<U64>(arg1, 472, load<U64>(arg2, 472));
    store<U8>(arg1, 480, U32(load<U8>(arg2, 480)));
    store<U64>(arg1, 488, load<U64>(arg2, 488));
    store<U8>(arg1, 496, U32(load<U8>(arg2, 496)));
    store<U8>(arg1, 560, 0u);
    store<U8>(arg1, 504, 0u);
    if (load<U8>(arg2, 560)) {
        store<U64>(arg1, 504, load<U64>(arg2, 504));
        store<U8>(arg1, 536, U32(load<U8>(arg2, 536)));
        store<U64>(arg1, 528, load<U64>(arg2, 528));
        store<U64>(arg1, 520, load<U64>(arg2, 520));
        store<U64>(arg1, 512, load<U64>(arg2, 512));
        value2 = U32(load<U8>(arg2, 540));
        store<U32>(arg1, 552, 0u);
        store<U64>(arg1, 544, 0ull);
        store<U8>(arg1, 540, value2);
        store<U32>(arg1, 544, load<U32>(arg2, 544));
        store<U32>(arg1, 548, load<U32>(arg2, 548));
        store<U32>(arg1, 552, load<U32>(arg2, 552));
        store<U64>(arg2, 544, 0ull);
        value2 = load<U32>(arg2, 556);
        store<U64>(arg2, 552, 0ull);
        store<U8>(arg1, 560, 1u);
        store<U32>(arg1, 556, value2);
    }
    store<U8>(arg1, 624, 0u);
    store<U8>(arg1, 568, 0u);
    if (load<U8>(arg2, 624)) {
        store<U8>(arg1, 600, U32(load<U8>(arg2, 600)));
        store<U64>(arg1, 592, load<U64>(arg2, 592));
        store<U64>(arg1, 584, load<U64>(arg2, 584));
        store<U64>(arg1, 576, load<U64>(arg2, 576));
        store<U64>(arg1, 568, load<U64>(arg2, 568));
        value2 = U32(load<U8>(arg2, 604));
        store<U32>(arg1, 616, 0u);
        store<U64>(arg1, 608, 0ull);
        store<U8>(arg1, 604, value2);
        store<U32>(arg1, 608, load<U32>(arg2, 608));
        store<U32>(arg1, 612, load<U32>(arg2, 612));
        store<U32>(arg1, 616, load<U32>(arg2, 616));
        store<U64>(arg2, 608, 0ull);
        value2 = load<U32>(arg2, 620);
        store<U64>(arg2, 616, 0ull);
        store<U8>(arg1, 624, 1u);
        store<U32>(arg1, 620, value2);
    }
    store<U8>(arg1, 688, 0u);
    store<U8>(arg1, 632, 0u);
    if (load<U8>(arg2, 688)) {
        store<U8>(arg1, 664, U32(load<U8>(arg2, 664)));
        store<U64>(arg1, 656, load<U64>(arg2, 656));
        store<U64>(arg1, 648, load<U64>(arg2, 648));
        store<U64>(arg1, 640, load<U64>(arg2, 640));
        store<U64>(arg1, 632, load<U64>(arg2, 632));
        value2 = U32(load<U8>(arg2, 668));
        store<U32>(arg1, 680, 0u);
        store<U64>(arg1, 672, 0ull);
        store<U8>(arg1, 668, value2);
        store<U32>(arg1, 672, load<U32>(arg2, 672));
        store<U32>(arg1, 676, load<U32>(arg2, 676));
        store<U32>(arg1, 680, load<U32>(arg2, 680));
        store<U64>(arg2, 672, 0ull);
        value2 = load<U32>(arg2, 684);
        store<U64>(arg2, 680, 0ull);
        store<U8>(arg1, 688, 1u);
        store<U32>(arg1, 684, value2);
    }
    store<U8>(arg1, 752, 0u);
    store<U8>(arg1, 696, 0u);
    if (load<U8>(arg2, 752)) {
        store<U8>(arg1, 728, U32(load<U8>(arg2, 728)));
        store<U64>(arg1, 720, load<U64>(arg2, 720));
        store<U64>(arg1, 712, load<U64>(arg2, 712));
        store<U64>(arg1, 704, load<U64>(arg2, 704));
        store<U64>(arg1, 696, load<U64>(arg2, 696));
        value2 = U32(load<U8>(arg2, 732));
        store<U32>(arg1, 744, 0u);
        store<U64>(arg1, 736, 0ull);
        store<U8>(arg1, 732, value2);
        store<U32>(arg1, 736, load<U32>(arg2, 736));
        store<U32>(arg1, 740, load<U32>(arg2, 740));
        store<U32>(arg1, 744, load<U32>(arg2, 744));
        store<U64>(arg2, 736, 0ull);
        value2 = load<U32>(arg2, 748);
        store<U64>(arg2, 744, 0ull);
        store<U8>(arg1, 752, 1u);
        store<U32>(arg1, 748, value2);
    }
    store<U8>(arg1, 816, 0u);
    store<U8>(arg1, 760, 0u);
    if (load<U8>(arg2, 816)) {
        store<U8>(arg1, 792, U32(load<U8>(arg2, 792)));
        store<U64>(arg1, 784, load<U64>(arg2, 784));
        store<U64>(arg1, 776, load<U64>(arg2, 776));
        store<U64>(arg1, 768, load<U64>(arg2, 768));
        store<U64>(arg1, 760, load<U64>(arg2, 760));
        value2 = U32(load<U8>(arg2, 796));
        store<U32>(arg1, 808, 0u);
        store<U64>(arg1, 800, 0ull);
        store<U8>(arg1, 796, value2);
        store<U32>(arg1, 800, load<U32>(arg2, 800));
        store<U32>(arg1, 804, load<U32>(arg2, 804));
        store<U32>(arg1, 808, load<U32>(arg2, 808));
        store<U64>(arg2, 800, 0ull);
        value2 = load<U32>(arg2, 812);
        store<U64>(arg2, 808, 0ull);
        store<U8>(arg1, 816, 1u);
        store<U32>(arg1, 812, value2);
    }
    store<U8>(arg1, 880, 0u);
    store<U8>(arg1, 824, 0u);
    if (load<U8>(arg2, 880)) {
        store<U8>(arg1, 856, U32(load<U8>(arg2, 856)));
        store<U64>(arg1, 848, load<U64>(arg2, 848));
        store<U64>(arg1, 840, load<U64>(arg2, 840));
        store<U64>(arg1, 832, load<U64>(arg2, 832));
        store<U64>(arg1, 824, load<U64>(arg2, 824));
        value2 = U32(load<U8>(arg2, 860));
        store<U32>(arg1, 872, 0u);
        store<U64>(arg1, 864, 0ull);
        store<U8>(arg1, 860, value2);
        store<U32>(arg1, 864, load<U32>(arg2, 864));
        store<U32>(arg1, 868, load<U32>(arg2, 868));
        store<U32>(arg1, 872, load<U32>(arg2, 872));
        store<U64>(arg2, 864, 0ull);
        value2 = load<U32>(arg2, 876);
        store<U64>(arg2, 872, 0ull);
        store<U8>(arg1, 880, 1u);
        store<U32>(arg1, 876, value2);
    }
    store<U8>(arg1, 944, 0u);
    store<U8>(arg1, 888, 0u);
    if (load<U8>(arg2, 944)) {
        store<U8>(arg1, 920, U32(load<U8>(arg2, 920)));
        store<U64>(arg1, 912, load<U64>(arg2, 912));
        store<U64>(arg1, 904, load<U64>(arg2, 904));
        store<U64>(arg1, 896, load<U64>(arg2, 896));
        store<U64>(arg1, 888, load<U64>(arg2, 888));
        value2 = U32(load<U8>(arg2, 924));
        store<U32>(arg1, 936, 0u);
        store<U64>(arg1, 928, 0ull);
        store<U8>(arg1, 924, value2);
        store<U32>(arg1, 928, load<U32>(arg2, 928));
        store<U32>(arg1, 932, load<U32>(arg2, 932));
        store<U32>(arg1, 936, load<U32>(arg2, 936));
        store<U64>(arg2, 928, 0ull);
        value2 = load<U32>(arg2, 940);
        store<U64>(arg2, 936, 0ull);
        store<U8>(arg1, 944, 1u);
        store<U32>(arg1, 940, value2);
    }
    store<U8>(arg1, 1008, 0u);
    store<U8>(arg1, 952, 0u);
    if (load<U8>(arg2, 1008)) {
        store<U8>(arg1, 984, U32(load<U8>(arg2, 984)));
        store<U64>(arg1, 976, load<U64>(arg2, 976));
        store<U64>(arg1, 968, load<U64>(arg2, 968));
        store<U64>(arg1, 960, load<U64>(arg2, 960));
        store<U64>(arg1, 952, load<U64>(arg2, 952));
        value2 = U32(load<U8>(arg2, 988));
        store<U32>(arg1, 1000, 0u);
        store<U64>(arg1, 992, 0ull);
        store<U8>(arg1, 988, value2);
        store<U32>(arg1, 992, load<U32>(arg2, 992));
        store<U32>(arg1, 996, load<U32>(arg2, 996));
        store<U32>(arg1, 1000, load<U32>(arg2, 1000));
        store<U64>(arg2, 992, 0ull);
        value2 = load<U32>(arg2, 1004);
        store<U64>(arg2, 1000, 0ull);
        store<U8>(arg1, 1008, 1u);
        store<U32>(arg1, 1004, value2);
    }
    store<U8>((arg1 + 1072u), 0u, 0u);
    value2 = arg1 + 1016u;
    store<U8>(value2, 0, 0u);
    if (load<U8>((arg2 + 1072u), 0u)) {
        store<U8>(value2, 32, U32(load<U8>((arg2 + 1048u), 0u)));
        store<U64>(value2, 24, (load<U64>((arg2 + 1040u), 0u)));
        store<U64>(value2, 16, (load<U64>((arg2 + 1032u), 0u)));
        store<U64>(value2, 8, (load<U64>((arg2 + 1024u), 0u)));
        store<U64>(arg1, 1016, load<U64>(arg2, 1016));
        value2 = U32(load<U8>((arg2 + 1052u), 0u));
        value4 = arg1 + 1064u;
        store<U32>(value4, 0, 0u);
        value3 = arg1 + 1056u;
        store<U64>(value3, 0, 0ull);
        store<U8>((arg1 + 1052u), 0u, value2);
        value2 = arg2 + 1056u;
        store<U32>(value3, 0, load<U32>(value2, 0));
        store<U32>((arg1 + 1060u), 0u, (load<U32>((arg2 + 1060u), 0u)));
        word0 = value4;
        value4 = arg2 + 1064u;
        store<U32>(word0, 0, load<U32>(value4, 0));
        store<U64>(value2, 0, 0ull);
        value2 = load<U32>((arg2 + 1068u), 0u);
        store<U64>(value4, 0, 0ull);
        store<U8>(arg1, 1072, 1u);
        store<U32>((arg1 + 1068u), 0u, value2);
    }
    store<U8>((arg1 + 1136u), 0u, 0u);
    value2 = arg1 + 1080u;
    store<U8>(value2, 0, 0u);
    if (load<U8>((arg2 + 1136u), 0u)) {
        store<U8>(value2, 32, U32(load<U8>((arg2 + 1112u), 0u)));
        store<U64>(value2, 24, (load<U64>((arg2 + 1104u), 0u)));
        store<U64>(value2, 16, (load<U64>((arg2 + 1096u), 0u)));
        store<U64>(value2, 8, (load<U64>((arg2 + 1088u), 0u)));
        store<U64>(value2, 0, (load<U64>((arg2 + 1080u), 0u)));
        value2 = U32(load<U8>((arg2 + 1116u), 0u));
        value4 = arg1 + 1128u;
        store<U32>(value4, 0, 0u);
        value3 = arg1 + 1120u;
        store<U64>(value3, 0, 0ull);
        store<U8>((arg1 + 1116u), 0u, value2);
        value2 = arg2 + 1120u;
        store<U32>(value3, 0, load<U32>(value2, 0));
        store<U32>((arg1 + 1124u), 0u, (load<U32>((arg2 + 1124u), 0u)));
        word0 = value4;
        value4 = arg2 + 1128u;
        store<U32>(word0, 0, load<U32>(value4, 0));
        store<U64>(value2, 0, 0ull);
        arg2 = load<U32>((arg2 + 1132u), 0u);
        store<U64>(value4, 0, 0ull);
        store<U8>(arg1, 1136, 1u);
        store<U32>((arg1 + 1132u), 0u, arg2);
    }
}

// 原函式 519
U32 recordwriters519(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    frame = clientmem::pushframe(128);
    switch (load<U32>(arg1, 304)) {
        case 0: goto done7;
        case 1: goto done9;
        default: goto done8;
    }
done9:;
    word0 = load<U32>(arg1, 300);
    value7 = U32(load<U8>(word0, 0));
    store<U32>(frame, 20, 0u);
    store<U64>(frame, 12, 5ull);
    store<U32>(frame, 8, 4559971u);
    store<U32>(frame, 4, 4u);
    store<U32>(frame, 0, (frame + 52u));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U8>(frame, 40, 0u);
    value5 = arg3;
    switch (value5) {
        case 0: goto done10;
        case 1: goto done11;
        default: goto done5;
    }
done11:;
    value5 = 1u;
done10:;
    store<U8>(frame, 48, 1u);
    store<U32>(frame, 44, value5);
    value5 = load<U32>(arg2, 0);
    value8 = load<U32>(arg2, 4);
    store<U32>(frame, 92, value8);
    store<U32>(frame, 88, value5);
    value6 = load<U32>(arg2, 8);
    store<U32>(frame, 100, value8);
    store<U32>(frame, 96, value6);
    arg2 = load<U32>(arg2, 12);
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 108, arg2);
    store<U32>(frame, 112, value5);
    store<U32>(frame, 104, value6);
    value6 = frame + 88u;
    arg2 = arg3 ? 3u : 1u;
    value5 = arg2 + arg4;
    store<U64>(frame, 60, (load<U64>((value6 + ((value5 & 3u) << 3)), 0u)));
    value5 = arg2 + value5;
    store<U64>(frame, 68, (load<U64>((((value5 & 3u) << 3) + value6), 0u)));
    store<U64>(frame, 76, (load<U64>(((((arg2 + value5) & 3u) << 3) + value6), 0u)));
    store<U64>(frame, 52, (load<U64>((((arg4 & 3u) << 3) + value6), 0u)));
    word0 = browserhooks697(arg1, frame, 1u);
    if (!value7) goto done6;
    goto done2;
done8:;
    store<U32>(frame, 20, 0u);
    store<U64>(frame, 12, 5ull);
    store<U32>(frame, 8, 4559971u);
    store<U32>(frame, 4, 4u);
    store<U32>(frame, 0, (frame + 52u));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U8>(frame, 40, 0u);
    value5 = arg3;
    switch (value5) {
        case 0: goto done12;
        case 1: goto done13;
        default: goto done5;
    }
done13:;
    value5 = 1u;
done12:;
    store<U8>(frame, 48, 1u);
    store<U32>(frame, 44, value5);
    value5 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 4);
    store<U32>(frame, 92, value7);
    store<U32>(frame, 88, value5);
    value6 = load<U32>(arg2, 8);
    store<U32>(frame, 100, value7);
    store<U32>(frame, 96, value6);
    arg2 = load<U32>(arg2, 12);
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 108, arg2);
    store<U32>(frame, 112, value5);
    store<U32>(frame, 104, value6);
    value5 = frame + 88u;
    arg2 = arg3 ? 3u : 1u;
    arg3 = arg2 + arg4;
    store<U64>(frame, 60, (load<U64>((value5 + ((arg3 & 3u) << 3)), 0u)));
    arg3 = arg2 + arg3;
    store<U64>(frame, 68, (load<U64>((((arg3 & 3u) << 3) + value5), 0u)));
    store<U64>(frame, 76, (load<U64>(((((arg2 + arg3) & 3u) << 3) + value5), 0u)));
    store<U64>(frame, 52, (load<U64>((((arg4 & 3u) << 3) + value5), 0u)));
    word0 = browserhooks697(arg1, frame, 1u);
    goto done2;
done7:;
    store<U32>(frame, 20, 0u);
    store<U64>(frame, 12, 5ull);
    store<U32>(frame, 8, 4559971u);
    store<U32>(frame, 4, 4u);
    store<U32>(frame, 0, (frame + 52u));
    store<U64>(frame, 32, load<U64>(arg2, 8));
    store<U64>(frame, 24, load<U64>(arg2, 0));
    store<U8>(frame, 40, 0u);
    value5 = arg3;
    switch (value5) {
        case 0: goto done14;
        case 1: goto done15;
        default: goto done5;
    }
done15:;
    value5 = 1u;
done14:;
    store<U8>(frame, 48, 1u);
    store<U32>(frame, 44, value5);
    value5 = load<U32>(arg2, 0);
    value7 = load<U32>(arg2, 4);
    store<U32>(frame, 92, value7);
    store<U32>(frame, 88, value5);
    value6 = load<U32>(arg2, 8);
    store<U32>(frame, 100, value7);
    store<U32>(frame, 96, value6);
    arg2 = load<U32>(arg2, 12);
    store<U32>(frame, 116, arg2);
    store<U32>(frame, 108, arg2);
    store<U32>(frame, 112, value5);
    store<U32>(frame, 104, value6);
    value6 = frame + 88u;
    arg2 = arg3 ? 3u : 1u;
    value5 = arg2 + arg4;
    store<U64>(frame, 60, (load<U64>((value6 + ((value5 & 3u) << 3)), 0u)));
    value5 = arg2 + value5;
    store<U64>(frame, 68, (load<U64>((((value5 & 3u) << 3) + value6), 0u)));
    store<U64>(frame, 76, (load<U64>(((((arg2 + value5) & 3u) << 3) + value6), 0u)));
    store<U64>(frame, 52, (load<U64>((((arg4 & 3u) << 3) + value6), 0u)));
    word0 = browserhooks697(arg1, frame, 1u);
done6:;
    switch (arg3) {
        case 0: goto done3;
        case 1: goto done4;
        default: goto done5;
    }
done5:;
    __builtin_trap();
done4:;
    arg3 = 1u;
done3:;
    store<U32>(arg1, 392, arg3);
done2:;
    clientmem::popframe(frame, 128);
    return arg1;
}

// 原函式 520
void recordwriters520(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0;
    U64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U64 value22 = 0, value23 = 0, value24 = 0, wide0, wide1, wide3;
    frame = clientmem::pushframe(96);
    value12 = arg5 & 281474976710655ull;
    value10 = (arg3 ^ arg5) & 9223372036854775808ull;
    value13 = arg3 & 281474976710655ull;
    value14 = value13 >> (32ull & 63);
    value7 = (U32((arg5 >> (48ull & 63)))) & 32767u;
    value9 = (U32((arg3 >> (48ull & 63)))) & 32767u;
    if ((value9 - 32767u) >= 4294934530u) {
        if ((value7 - 32767u) > 4294934529u) goto done3;
    }
    value11 = arg3 & 9223372036854775807ull;
    word0 = !U32(U32(value11 == 9223090561878065152ull) ? U32(!arg2) : U32(value11 < 9223090561878065152ull));
    if (!(!word0)) {
        value10 = arg3 | 140737488355328ull;
        goto done2;
    }
    arg3 = arg5 & 9223372036854775807ull;
    if (!U32(U32(arg3 == 9223090561878065152ull) ? U32(!arg4) : U32(arg3 < 9223090561878065152ull))) {
        value10 = arg5 | 140737488355328ull;
        arg2 = arg4;
        goto done2;
    }
    if (!(arg2 | (value11 ^ 9223090561878065152ull))) {
        if (!(arg3 | arg4)) {
            value10 = 9223231299366420480ull;
            arg2 = 0ull;
            goto done2;
        }
        value10 = value10 | 9223090561878065152ull;
        arg2 = 0ull;
        goto done2;
    }
    if (!(arg4 | (arg3 ^ 9223090561878065152ull))) {
        arg3 = arg2 | value11;
        arg2 = 0ull;
        if (!arg3) {
            value10 = 9223231299366420480ull;
            goto done2;
        }
        value10 = value10 | 9223090561878065152ull;
        goto done2;
    }
    if (!(arg2 | value11)) {
        arg2 = 0ull;
        goto done2;
    }
    if (!(arg3 | arg4)) {
        arg2 = 0ull;
        goto done2;
    }
    if (value11 <= 281474976710655ull) {
        value6 = !value13;
        value6 = U32((U64(__builtin_clzg((value6 ? arg2 : value13), 64)) + (U64((value6 << 6)))));
        recordwriters613((frame + 80u), arg2, value13, (value6 - 15u));
        value6 = 16u - value6;
        value13 = load<U64>(frame, 88);
        value14 = value13 >> (32ull & 63);
        arg2 = load<U64>(frame, 80);
    }
    if (arg3 > 281474976710655ull) goto done3;
    value8 = !value12;
    value8 = U32((U64(__builtin_clzg((value8 ? arg4 : value12), 64)) + (U64((value8 << 6)))));
    recordwriters613((frame + 64u), arg4, value12, (value8 - 15u));
    value6 = (value6 - value8) + 16u;
    value12 = load<U64>(frame, 72);
    arg4 = load<U64>(frame, 64);
done3:;
    value11 = arg4 << (15ull & 63);
    arg3 = value11 & 4294934528ull;
    arg5 = arg2 >> (32ull & 63);
    value16 = arg3 * arg5;
    value19 = value11 >> (32ull & 63);
    arg2 = arg2 & 4294967295ull;
    value15 = value16 + (value19 * arg2);
    value17 = value15 << (32ull & 63);
    value11 = value17 + (arg2 * arg3);
    wide0 = U64(U32(value11 < value17));
    value13 = value13 & 4294967295ull;
    value21 = arg3 * value13;
    value17 = value21 + (arg5 * value19);
    value18 = (value12 << (15ull & 63)) | (arg4 >> (49ull & 63));
    arg4 = value18 & 4294967295ull;
    value20 = value17 + (arg4 * arg2);
    value15 = value20 + U64(U64(U64(U64(U32(value15 < value16))) << (32ull & 63)) | (value15 >> (32ull & 63)));
    value12 = value14 | 65536ull;
    value22 = arg3 * value12;
    value14 = value22 + (value13 * value19);
    arg3 = (value18 >> (32ull & 63)) | 2147483648ull;
    value16 = value14 + (arg3 * arg2);
    value18 = value16 + (arg4 * arg5);
    value23 = value15 + (value18 << (32ull & 63));
    arg2 = wide0 + value23;
    value6 = ((value7 + value9) + value6) - 16383u;
    value24 = arg3 * arg5;
    arg5 = value24 + (value12 * value19);
    wide0 = arg5;
    wide1 = arg5;
    arg5 = arg5 + (arg4 * value13);
    wide0 = U64(U64(U64(U32(wide0 < value24))) + U64(U64(U32(wide1 > arg5)))) + (arg3 * value12);
    wide1 = arg5;
    arg5 = arg5 + U64(U64(U64(U32(value17 < value21))) + U64(U64(U32(value17 > value20))));
    wide0 = wide0 + U64(U64(U32(wide1 > arg5)));
    arg4 = arg4 * value12;
    arg3 = arg4 + (arg3 * value13);
    wide0 = wide0 + U64(U64(U64(U64(U32(arg3 < arg4))) << (32ull & 63)) | (arg3 >> (32ull & 63)));
    arg3 = arg5 + (arg3 << (32ull & 63));
    wide0 = wide0 + U64(U64(U32(arg3 < arg5)));
    wide1 = arg3;
    wide3 = U64(U64(U64(U32(value16 > value18))) + U64(U64(U64(U32(value14 < value22))) + U64(U64(U32(value14 > value16))))) << (32ull & 63);
    arg3 = arg3 + (wide3 | (value18 >> (32ull & 63)));
    wide0 = wide0 + U64(U64(U32(wide1 > arg3)));
    wide1 = arg3;
    arg3 = arg3 + U64(U64(U64(U32(value15 < value20))) + U64(U64(U32(value15 > value23))));
    arg5 = wide0 + U64(U64(U32(wide1 > arg3)));
    if (!U32(!(arg5 & 281474976710656ull))) {
        ++value6;
        goto done14;
    }
    arg4 = value11 >> (63ull & 63);
    arg5 = (arg5 << (1ull & 63)) | (arg3 >> (63ull & 63));
    arg3 = (arg3 << (1ull & 63)) | (arg2 >> (63ull & 63));
    value11 = value11 << (1ull & 63);
    arg2 = arg4 | (arg2 << (1ull & 63));
done14:;
    if (S32(value6) >= 32767) {
        value10 = value10 | 9223090561878065152ull;
        arg2 = 0ull;
        goto done2;
    }
    if (S32(value6) <= 0) {
        value7 = 1u - value6;
        if (value7 >= 128u) {
            arg2 = 0ull;
            goto done2;
        }
        value6 = value6 + 127u;
        recordwriters613((frame + 48u), value11, arg2, value6);
        recordwriters613((frame + 32u), arg3, arg5, value6);
        recordwriters907((frame + 16u), value11, arg2, value7);
        recordwriters907(frame, arg3, arg5, value7);
        wide0 = load<U64>(frame, 48);
        wide0 = U64(U32((wide0 | load<U64>(frame, 56)) != 0ull));
        wide1 = load<U64>(frame, 32);
        value11 = wide0 | (wide1 | load<U64>(frame, 16));
        wide0 = load<U64>(frame, 40);
        arg2 = wide0 | load<U64>(frame, 24);
        arg3 = load<U64>(frame, 0);
        wide0 = load<U64>(frame, 8);
        goto done17;
    }
    wide0 = (arg5 & 281474976710655ull) | (U64(value6) << (48ull & 63));
done17:;
    value10 = wide0 | value10;
    if (!U32(U32(arg2 == 9223372036854775808ull) ? U32(!value11) : U32(S64(arg2) >= S64(0ull)))) {
        arg2 = arg3 + 1ull;
        value10 = U64(value10 + U64(U64(U32(arg2 < arg3))));
        goto done2;
    }
    if (!U32(!(value11 | (arg2 ^ 9223372036854775808ull)))) {
        arg2 = arg3;
        goto done2;
    }
    arg2 = arg3 + (arg3 & 1ull);
    value10 = U64(value10 + U64(U64(U32(arg2 < arg3))));
done2:;
    store<U64>(arg1, 0, arg2);
    store<U64>(arg1, 8, value10);
    clientmem::popframe(frame, 96);
}

// 原函式 525
U32 recordwriters525(U32 input) {
    U32 frame = 0, value3 = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 4, 1816u);
    store<U32>(frame, 0, input);
    store<U32>(frame, 8, 0u);
    const U32 framebase = clientmem::pushframe(16);
    if (load<U32>(input, 0) != 4294967295u) {
        value3 = framebase + 8u;
        store<U32>(value3, 0, frame);
        store<U32>(framebase, 0, value3);
        indirect2229(input, framebase, 1817u);
    }
    clientmem::popframe(framebase, 16);
    input = load<U32>(input, 4);
    clientmem::popframe(frame, 16);
    return (input - 1u);
}

// 原函式 526
U32 recordwriters526(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    value7 = arg2 & 1u;
    value4 = arg1 + 6u;
    if (arg2 != 1u) {
        value2 = (arg2 & 254u) - 2u;
        value3 = (value2 >> 1) + 1u;
        value6 = value3 & 1u;
        if (!value2) {
            value2 = 0u;
            goto done4;
        }
        value8 = value3 & 4294967294u;
        value2 = 0u;
        value3 = 0u;
        do {
            value5 = value4 + (value2 >> 3);
            word0 = value5;
            word1 = load<U8>(value5, 0);
            value5 = value2 & 4u;
            word1 = word1 & (((1u << (value5 & 31)) | (1u << ((value5 | 1u) & 31))) ^ 4294967295u);
            store<U8>(word0, 0, (word1 & (((1u << ((value5 | 2u) & 31)) | (1u << ((value5 | 3u) & 31))) ^ 4294967295u)));
            value2 = value2 + 4u;
            value3 = value3 + 2u;
            word0 = value3;
        } while (word0 != value8);
    done4:;
        if (value6) {
            value3 = value4 + (value2 >> 3);
            word0 = value3;
            word1 = load<U8>(value3, 0);
            value3 = value2 & 6u;
            store<U8>(word0, 0, (word1 & (((1u << (value3 & 31)) | (1u << ((value3 | 1u) & 31))) ^ 4294967295u)));
            value2 = value2 + 2u;
        }
        if (!value7) goto done2;
    }
    value3 = value4 + (value2 >> 3);
    word1 = load<U8>(value3, 0);
    store<U8>(value3, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, (value2 & 7u)))));
done2:;
    value4 = arg1 + 8u;
    value2 = 0u;
    if (arg2 != 1u) {
        arg2 = (arg2 & 254u) - 2u;
        value2 = (arg2 >> 1) + 1u;
        value5 = value2 & 1u;
        if (!arg2) {
            value2 = 0u;
            goto done10;
        }
        value6 = value2 & 4294967294u;
        value2 = 0u;
        value3 = 0u;
        do {
            arg2 = value4 + (value2 >> 3);
            word0 = arg2;
            word1 = load<U8>(arg2, 0);
            arg2 = value2 & 4u;
            word1 = word1 & (((1u << (arg2 & 31)) | (1u << ((arg2 | 1u) & 31))) ^ 4294967295u);
            store<U8>(word0, 0, (word1 & (((1u << ((arg2 | 2u) & 31)) | (1u << ((arg2 | 3u) & 31))) ^ 4294967295u)));
            value2 = value2 + 4u;
            value3 = value3 + 2u;
            word0 = value3;
        } while (word0 != value6);
    done10:;
        if (value5) {
            arg2 = value4 + (value2 >> 3);
            word0 = arg2;
            word1 = load<U8>(arg2, 0);
            arg2 = value2 & 6u;
            store<U8>(word0, 0, (word1 & (((1u << (arg2 & 31)) | (1u << ((arg2 | 1u) & 31))) ^ 4294967295u)));
            value2 = value2 + 2u;
        }
        if (!value7) goto done8;
    }
    arg2 = value4 + (value2 >> 3);
    word1 = load<U8>(arg2, 0);
    store<U8>(arg2, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, (value2 & 7u)))));
done8:;
    return arg1;
}

// 原函式 535
void recordwriters535(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, real0, real1, real2, real3, real4;
    frame = clientmem::pushframe(48);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 16, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 8, load<U64>(value3, 8));
    store<U64>(frame, 0, load<U64>(value3, 0));
    value4 = arg1 + 4u;
    value11 = paths389(value4);
    value12 = load<F32>(arg1, 44);
    value5 = load<F32>(arg1, 48);
    value13 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 4);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value14 = load<F32>(arg1, 20);
    value15 = value14 * 0.0f;
    value6 = load<F32>(arg1, 4);
    value7 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value15 + ((value6 * 0.0f) + value7)));
    value16 = load<F32>(arg1, 16);
    value17 = value16 * 0.0f;
    value8 = load<F32>(arg1, 0);
    value9 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value17 + ((value8 * 0.0f) + value9)));
    store<F32>(arg1, 0, (value17 + (value8 + (value9 * 0.0f))));
    store<F32>(arg1, 4, (value15 + (value6 + (value7 * 0.0f))));
    real0 = value7;
    value7 = (value10 * 0.5f) + ((F32((F64(value5) * -1.4))) * 0.5f);
    value10 = real0 * value7;
    word0 = arg1;
    real1 = value14;
    real2 = value6;
    real3 = value13 * 0.5f;
    real4 = value11;
    value5 = value5 * value12;
    value5 = value5 + value5;
    if (__builtin_fabsf(value5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word5 = 2147483648u;
done2:;
    value5 = real3 - ((real4 + (F32(S32((word5 << 1))))) * 0.5f);
    store<F32>(word0, 20, (real1 + ((real2 * value5) + value10)));
    store<F32>(arg1, 16, (value16 + ((value8 * value5) + (value9 * value7))));
    arg1 = load<U32>(arg2, 24);
    store<U64>(frame, 40, (load<U64>((arg1 + 16u), 0u)));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value5 = load<F32>(arg1, 16);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg1, 0);
    value8 = load<F32>(arg1, 8);
    value9 = value8 * 0.0f;
    store<F32>(arg1, 0, (value6 + (value7 + value9)));
    real1 = value6;
    value6 = value7 * 0.0f;
    store<F32>(arg1, 8, (real1 + (value8 + value6)));
    store<F32>(arg1, 16, (value5 + (value6 + value9)));
    value5 = load<F32>(arg1, 20);
    value6 = value5 * 0.0f;
    value7 = load<F32>(arg1, 4);
    value8 = load<F32>(arg1, 12);
    value9 = value8 * 0.0f;
    store<F32>(arg1, 4, (value6 + (value7 + value9)));
    real1 = value6;
    value6 = value7 * 0.0f;
    store<F32>(arg1, 12, (real1 + (value8 + value6)));
    store<F32>(arg1, 20, (value5 + (value6 + value9)));
    paths401(value4, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 16));
    store<U64>(value3, 8, load<U64>(frame, 8));
    store<U64>(value3, 0, load<U64>(frame, 0));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 542
void recordwriters542(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word2;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, real1, real2;
    value3 = load<U32>(arg1, 0);
    value2 = load<U32>(value3, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(value3, 4) + (value2 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value2, 32, load<U64>(value4, 8));
    store<U64>(value2, 24, load<U64>(value4, 0));
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value2, 56, 4759178907331854336ull);
    store<U64>(value2, 48, 4759178907331854336ull);
    store<U64>(value2, 40, 4759178907331854336ull);
    value2 = load<U32>(value3, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 35.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 35.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 35.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 35.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 35.0f));
    value2 = load<U32>(value3, 8);
    real1 = load<F32>(value2, 0) + -35.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -35.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value3 = load<U32>(arg1, 0);
    value2 = load<U32>(value3, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(value3, 4) + (value2 * 40u);
    value4 = load<U32>(value3, 8);
    store<U64>(value2, 32, load<U64>(value4, 8));
    store<U64>(value2, 24, load<U64>(value4, 0));
    word0 = load<U32>(value3, 4);
    word1 = load<U32>(value3, 0);
    value2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(value2, 56, 1084227584ull);
    store<U64>(value2, 48, 1084227584ull);
    store<U64>(value2, 40, 1084227584ull);
    value2 = load<U32>(value3, 12);
    real1 = load<F32>(value2, 4);
    store<F32>(value2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 20);
    store<F32>(value2, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 12);
    store<F32>(value2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(value2, 0, (load<F32>(value2, 0) + 5.0f));
    store<F32>(value2, 16, (load<F32>(value2, 16) + 5.0f));
    store<F32>(value2, 8, (load<F32>(value2, 8) + 5.0f));
    value2 = load<U32>(value3, 8);
    real1 = load<F32>(value2, 0) + -5.0f;
    store<F32>(value2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(value2, 8) + -5.0f;
    store<F32>(value2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value2 = load<U32>(arg1, 0);
    arg1 = load<U32>(value2, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(value2, 4) + (arg1 * 40u);
    value3 = load<U32>(value2, 8);
    store<U64>(arg1, 32, load<U64>(value3, 8));
    store<U64>(arg1, 24, load<U64>(value3, 0));
    value6 = paths389(arg2);
    value5 = load<F32>(arg2, 40);
    word0 = load<U32>(value2, 4);
    word1 = load<U32>(value2, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    value8 = load<F32>(arg2, 44);
    value7 = F32((F64(value8) * 1.4));
    store<F32>(arg1, 60, value7);
    store<F32>(arg1, 52, value7);
    store<F32>(arg1, 44, value7);
    word0 = arg1;
    real1 = value6;
    value5 = value8 * value5;
    value5 = value5 + value5;
    real2 = value5;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value6 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value6);
    store<F32>(arg1, 48, value6);
    store<F32>(arg1, 40, value6);
    arg1 = load<U32>(value2, 12);
    store<F32>(arg1, 0, (value6 + load<F32>(arg1, 0)));
    store<F32>(arg1, 16, (value6 + load<F32>(arg1, 16)));
    store<F32>(arg1, 8, (value6 + load<F32>(arg1, 8)));
    value5 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value5 < value7) ? value7 : value5));
    value5 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value5 < value7) ? value7 : value5));
    arg1 = load<U32>(value2, 8);
    real1 = load<F32>(arg1, 0) - value6;
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8) - value6;
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 543
F64 recordwriters543(F64 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F64 decimal0, decimal1, decimal2, decimal3, decimal4, decimal5;
    F64 decimal6;
    U32 frame = 0;
    U64 value8 = 0, value9 = 0;
    value8 = __builtin_bit_cast(U64, input);
    if ((value8 - 4606619468846596096ull) <= 854320534781951ull) {
        if (value8 == 4607182418800017408ull) {
            return 0.0;
        }
        input = input + -1.0;
        value1 = input * 134217728.0;
        value1 = (input + value1) - value1;
        value4 = load<F64>(1080u, 0);
        value5 = (value1 * value1) * value4;
        value6 = input + value5;
        value2 = input * input;
        value3 = input * value2;
        decimal4 = value3 * load<F64>(1160u, 0);
        decimal5 = value2 * load<F64>(1152u, 0);
        decimal6 = input * load<F64>(1144u, 0);
        decimal3 = value3 * (decimal4 + (decimal5 + (decimal6 + load<F64>(1136u, 0))));
        decimal4 = value2 * load<F64>(1128u, 0);
        decimal5 = input * load<F64>(1120u, 0);
        decimal2 = value3 * (decimal3 + (decimal4 + (decimal5 + load<F64>(1112u, 0))));
        decimal3 = value2 * load<F64>(1104u, 0);
        decimal4 = input * load<F64>(1096u, 0);
        decimal1 = value3 * (decimal2 + (decimal3 + (decimal4 + load<F64>(1088u, 0))));
        return (value6 + (decimal1 + ((((input - value1) * value4) * (input + value1)) + (value5 + (input - value6)))));
    }
    frame = U32((value8 >> (48ull & 63)));
    if ((frame - 32752u) <= 4294934559u) {
        if (!(value8 & 9223372036854775807ull)) {
            frame = stackptr - 16u;
            store<F64>(frame, 8, -1.0);
            return (load<F64>(frame, 8) / 0.0);
        }
        if (value8 == 9218868437227405312ull) goto done4;
        if (!U32(U32((frame & 32752u) != 32752u) & U32(frame <= 32767u))) {
            input = input - input;
            return (input / input);
        }
        decimal0 = input * 4503599627370496.0;
        value8 = U64(__builtin_bit_cast(U64, decimal0)) - 234187180623265792ull;
    }
    value9 = value8 - 4604367669032910848ull;
    value2 = F64(S32((U32(U64(S64(value9) >> (S64(52ull) & 63))))));
    decimal0 = value2 * load<F64>(1024u, 0);
    frame = ((U32((value9 >> (45ull & 63)))) & 127u) << 4;
    value3 = decimal0 + (load<F64>((frame + 1176u), 0u));
    decimal1 = load<F64>((frame + 1168u), 0u);
    decimal2 = __builtin_bit_cast(F64, (value8 - (value9 & 18442240474082181120ull)));
    decimal2 = decimal2 - (load<F64>((frame + 3216u), 0u));
    input = decimal1 * (decimal2 - (load<F64>((frame + 3224u), 0u)));
    value4 = value3 + input;
    value1 = input * input;
    decimal3 = input * load<F64>(1072u, 0);
    decimal2 = value1 * (decimal3 + load<F64>(1064u, 0));
    decimal3 = input * load<F64>(1056u, 0);
    decimal1 = (input * value1) * (decimal2 + (decimal3 + load<F64>(1048u, 0)));
    decimal2 = value1 * load<F64>(1040u, 0);
    input = value4 + (decimal1 + (decimal2 + ((value2 * load<F64>(1032u, 0)) + (input + (value3 - value4)))));
done4:;
    return input;
}

// 原函式 547
void recordwriters547(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0;
    frame = clientmem::pushframe(16);
    strings788(arg2, (frame + 12u), (frame + 8u));
    value3 = load<U32>(frame, 12);
    if (!value3) {
        store<U32>(frame, 0, arg2);
        browserhooks436(377788u, frame);
        __builtin_trap();
    }
    arg2 = load<U32>(frame, 8);
    store<U32>(arg1, 0, value3);
    store<U32>(arg1, 4, (arg2 - value3));
    clientmem::popframe(frame, 16);
}

// 原函式 561
void recordwriters561() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, word0;
    F32 value4 = 0;
    store<U8>(5709376u, 0, 1u);
    store<U32>(5709364u, 0, 395079u);
    store<U64>(5709380u, 0, 0ull);
    store<U64>(5709385u, 0, 0ull);
    store<U8>(5709505u, 0, 1u);
    store<U64>(5709496u, 0, 0ull);
    store<U32>(5709484u, 0, 845u);
    store<U32>(5709476u, 0, 394730u);
    store<U32>(5709456u, 0, 846u);
    store<U8>(5709453u, 0, 1u);
    store<U64>(5709440u, 0, 0ull);
    store<U32>(5709428u, 0, 847u);
    store<U32>(5709420u, 0, 385764u);
    store<U8>(5709416u, 0, 0u);
    store<U8>(5709404u, 0, 0u);
    store<U32>(5709400u, 0, 0u);
    store<U8>(5709397u, 0, 0u);
    store<U32>(5709372u, 0, 0u);
    store<U32>(5709492u, 0, 0u);
    store<U8>(5709488u, 0, 0u);
    store<U8>(5709472u, 0, 0u);
    store<U8>(5709460u, 0, 0u);
    store<U8>(5709448u, 0, 0u);
    store<U32>(5709436u, 0, 0u);
    store<U8>(5709432u, 0, 0u);
    store<U16>(5709560u, 0, 513u);
    store<U64>(5709552u, 0, 0ull);
    store<U32>(5709540u, 0, 848u);
    store<U32>(5709532u, 0, 401543u);
    store<U32>(5709512u, 0, 846u);
    store<U8>(5709509u, 0, 2u);
    store<U8>(5709504u, 0, 1u);
    store<U32>(5709568u, 0, 846u);
    store<U32>(5709588u, 0, 363879u);
    store<U32>(5709596u, 0, 849u);
    store<U64>(5709608u, 0, 0ull);
    store<U8>(5709617u, 0, 3u);
    store<U8>(5709565u, 0, 3u);
    store<U32>(5709548u, 0, 0u);
    store<U8>(5709544u, 0, 0u);
    store<U8>(5709528u, 0, 0u);
    store<U8>(5709516u, 0, 0u);
    store<U32>(5709604u, 0, 0u);
    store<U8>(5709600u, 0, 0u);
    store<U8>(5709584u, 0, 0u);
    store<U8>(5709572u, 0, 0u);
    store<U8>(5709673u, 0, 4u);
    store<U64>(5709664u, 0, 0ull);
    store<U32>(5709652u, 0, 850u);
    store<U32>(5709644u, 0, 401569u);
    store<U32>(5709624u, 0, 846u);
    store<U8>(5709621u, 0, 4u);
    store<U8>(5709616u, 0, 1u);
    store<U32>(5709660u, 0, 0u);
    store<U8>(5709656u, 0, 0u);
    store<U8>(5709640u, 0, 0u);
    store<U8>(5709628u, 0, 0u);
    store<U8>(5709729u, 0, 5u);
    store<U64>(5709720u, 0, 0ull);
    store<U32>(5709708u, 0, 851u);
    store<U32>(5709700u, 0, 402142u);
    store<U32>(5709680u, 0, 846u);
    store<U8>(5709677u, 0, 5u);
    store<U8>(5709672u, 0, 1u);
    store<U32>(5709716u, 0, 0u);
    store<U8>(5709712u, 0, 0u);
    store<U8>(5709696u, 0, 0u);
    store<U8>(5709684u, 0, 0u);
    store<U8>(5709841u, 0, 7u);
    store<U64>(5709832u, 0, 0ull);
    store<U32>(5709828u, 0, 6u);
    store<U8>(5709824u, 0, 1u);
    store<U32>(5709812u, 0, 418887u);
    store<U32>(5709792u, 0, 852u);
    store<U64>(5709776u, 0, 0ull);
    store<U32>(5709772u, 0, 3u);
    store<U8>(5709768u, 0, 1u);
    store<U32>(5709756u, 0, 419217u);
    store<U32>(5709736u, 0, 846u);
    store<U8>(5709733u, 0, 6u);
    store<U8>(5709728u, 0, 1u);
    store<U32>(5709820u, 0, 0u);
    store<U8>(5709808u, 0, 0u);
    store<U8>(5709796u, 0, 0u);
    store<U8>(5709789u, 0, 0u);
    store<U8>(5709784u, 0, 0u);
    store<U32>(5709764u, 0, 0u);
    store<U8>(5709752u, 0, 0u);
    store<U8>(5709740u, 0, 0u);
    store<U16>(5709896u, 0, 2049u);
    store<U64>(5709888u, 0, 0ull);
    store<U32>(5709884u, 0, 9u);
    store<U8>(5709880u, 0, 1u);
    store<U32>(5709868u, 0, 418667u);
    store<U32>(5709848u, 0, 852u);
    store<U8>(5709845u, 0, 1u);
    store<U8>(5709840u, 0, 1u);
    store<U32>(5709904u, 0, 852u);
    store<U32>(5709924u, 0, 418460u);
    store<U32>(5709940u, 0, 12u);
    store<U64>(5709944u, 0, 0ull);
    store<U8>(5709953u, 0, 9u);
    store<U8>(5709936u, 0, 1u);
    store<U8>(5709901u, 0, 2u);
    store<U32>(5709876u, 0, 0u);
    store<U8>(5709864u, 0, 0u);
    store<U8>(5709852u, 0, 0u);
    store<U32>(5709932u, 0, 0u);
    store<U8>(5709920u, 0, 0u);
    store<U8>(5709908u, 0, 0u);
    store<U8>(5710009u, 0, 10u);
    store<U64>(5710000u, 0, 0ull);
    store<U32>(5709996u, 0, 15u);
    store<U8>(5709992u, 0, 1u);
    store<U32>(5709980u, 0, 423267u);
    store<U32>(5709960u, 0, 852u);
    store<U8>(5709957u, 0, 3u);
    store<U8>(5709952u, 0, 1u);
    store<U32>(5709988u, 0, 0u);
    store<U8>(5709976u, 0, 0u);
    store<U8>(5709964u, 0, 0u);
    store<U8>(5710121u, 0, 12u);
    store<U64>(5710112u, 0, 0ull);
    store<U32>(5710108u, 0, 5u);
    store<U8>(5710104u, 0, 1u);
    store<U32>(5710100u, 0, 853u);
    store<U32>(5710092u, 0, 421611u);
    store<U32>(5710072u, 0, 854u);
    store<U64>(5710056u, 0, 0ull);
    store<U32>(5710052u, 0, 2u);
    store<U8>(5710048u, 0, 1u);
    store<U32>(5710044u, 0, 855u);
    store<U32>(5710036u, 0, 422546u);
    store<U32>(5710016u, 0, 852u);
    store<U8>(5710013u, 0, 4u);
    store<U8>(5710008u, 0, 1u);
    store<U8>(5710088u, 0, 0u);
    store<U8>(5710076u, 0, 0u);
    store<U8>(5710069u, 0, 0u);
    store<U8>(5710064u, 0, 0u);
    store<U8>(5710032u, 0, 0u);
    store<U8>(5710020u, 0, 0u);
    store<U16>(5710176u, 0, 3329u);
    store<U64>(5710168u, 0, 0ull);
    store<U32>(5710164u, 0, 8u);
    store<U8>(5710160u, 0, 1u);
    store<U32>(5710156u, 0, 856u);
    store<U32>(5710148u, 0, 421188u);
    store<U32>(5710128u, 0, 854u);
    store<U8>(5710125u, 0, 1u);
    store<U8>(5710120u, 0, 1u);
    store<U32>(5710184u, 0, 854u);
    store<U32>(5710204u, 0, 420685u);
    store<U32>(5710212u, 0, 857u);
    store<U32>(5710220u, 0, 11u);
    store<U64>(5710224u, 0, 0ull);
    store<U8>(5710233u, 0, 14u);
    store<U8>(5710216u, 0, 1u);
    store<U8>(5710181u, 0, 2u);
    store<U8>(5710144u, 0, 0u);
    store<U8>(5710132u, 0, 0u);
    store<U8>(5710200u, 0, 0u);
    store<U8>(5710188u, 0, 0u);
    store<U8>(5710289u, 0, 15u);
    store<U64>(5710280u, 0, 0ull);
    store<U32>(5710276u, 0, 14u);
    store<U8>(5710272u, 0, 1u);
    store<U32>(5710268u, 0, 858u);
    store<U32>(5710260u, 0, 419956u);
    store<U32>(5710240u, 0, 854u);
    store<U8>(5710237u, 0, 3u);
    store<U8>(5710232u, 0, 1u);
    store<U8>(5710256u, 0, 0u);
    store<U8>(5710244u, 0, 0u);
    store<U8>(5710401u, 0, 17u);
    store<U64>(5710392u, 0, 0ull);
    store<U32>(5710388u, 0, 3u);
    store<U8>(5710384u, 0, 1u);
    store<U32>(5710380u, 0, 859u);
    store<U32>(5710372u, 0, 421599u);
    store<U32>(5710352u, 0, 860u);
    store<U64>(5710336u, 0, 0ull);
    store<U32>(5710332u, 0, 2u);
    store<U8>(5710328u, 0, 1u);
    store<U32>(5710324u, 0, 861u);
    store<U32>(5710316u, 0, 422534u);
    store<U32>(5710296u, 0, 854u);
    store<U8>(5710293u, 0, 4u);
    store<U8>(5710288u, 0, 1u);
    store<U8>(5710368u, 0, 0u);
    store<U8>(5710356u, 0, 0u);
    store<U8>(5710349u, 0, 0u);
    store<U8>(5710344u, 0, 0u);
    store<U8>(5710312u, 0, 0u);
    store<U8>(5710300u, 0, 0u);
    store<U16>(5710456u, 0, 4609u);
    store<U64>(5710448u, 0, 0ull);
    store<U32>(5710444u, 0, 4u);
    store<U8>(5710440u, 0, 1u);
    store<U32>(5710436u, 0, 862u);
    store<U32>(5710428u, 0, 421176u);
    store<U32>(5710408u, 0, 860u);
    store<U8>(5710405u, 0, 1u);
    store<U8>(5710400u, 0, 1u);
    store<U32>(5710464u, 0, 860u);
    store<U32>(5710484u, 0, 422561u);
    store<U64>(5710504u, 0, 0ull);
    store<U32>(5710520u, 0, 863u);
    store<U32>(5710540u, 0, 421626u);
    store<U8>(5710517u, 0, 4u);
    store<U8>(5710461u, 0, 2u);
    store<U8>(5710424u, 0, 0u);
    store<U8>(5710412u, 0, 0u);
    store<U32>(5710492u, 0, 0u);
    store<U32>(5710500u, 0, 0u);
    store<U8>(5710536u, 0, 0u);
    store<U8>(5710524u, 0, 0u);
    store<U8>(5710512u, 0, 0u);
    store<U8>(5710496u, 0, 0u);
    store<U8>(5710480u, 0, 0u);
    store<U8>(5710468u, 0, 0u);
    store<U64>(5710544u, 0, 0ull);
    store<U8>(5710552u, 0, 0u);
    store<U8>(5710569u, 0, 20u);
    store<U64>(5710560u, 0, 0ull);
    store<U32>(5710556u, 0, 0u);
    store<U8>(5710681u, 0, 22u);
    store<U64>(5710672u, 0, 0ull);
    store<U32>(5710668u, 0, 5u);
    store<U8>(5710664u, 0, 1u);
    store<U32>(5710660u, 0, 864u);
    store<U32>(5710652u, 0, 421779u);
    store<U32>(5710632u, 0, 865u);
    store<U64>(5710616u, 0, 0ull);
    store<U32>(5710612u, 0, 2u);
    store<U8>(5710608u, 0, 1u);
    store<U32>(5710604u, 0, 866u);
    store<U32>(5710596u, 0, 422696u);
    store<U32>(5710576u, 0, 863u);
    store<U8>(5710573u, 0, 5u);
    store<U8>(5710568u, 0, 1u);
    store<U8>(5710648u, 0, 0u);
    store<U8>(5710636u, 0, 0u);
    store<U8>(5710629u, 0, 0u);
    store<U8>(5710624u, 0, 0u);
    store<U8>(5710592u, 0, 0u);
    store<U8>(5710580u, 0, 0u);
    store<U16>(5710736u, 0, 5889u);
    store<U64>(5710728u, 0, 0ull);
    store<U32>(5710724u, 0, 8u);
    store<U8>(5710720u, 0, 1u);
    store<U32>(5710716u, 0, 867u);
    store<U32>(5710708u, 0, 421263u);
    store<U32>(5710688u, 0, 865u);
    store<U8>(5710685u, 0, 1u);
    store<U8>(5710680u, 0, 1u);
    store<U32>(5710744u, 0, 865u);
    store<U32>(5710764u, 0, 420791u);
    store<U32>(5710772u, 0, 868u);
    store<U32>(5710780u, 0, 11u);
    store<U64>(5710784u, 0, 0ull);
    store<U8>(5710793u, 0, 24u);
    store<U8>(5710776u, 0, 1u);
    store<U8>(5710741u, 0, 2u);
    store<U8>(5710704u, 0, 0u);
    store<U8>(5710692u, 0, 0u);
    store<U8>(5710760u, 0, 0u);
    store<U8>(5710748u, 0, 0u);
    store<U8>(5710849u, 0, 25u);
    store<U64>(5710840u, 0, 0ull);
    store<U32>(5710836u, 0, 14u);
    store<U8>(5710832u, 0, 1u);
    store<U32>(5710828u, 0, 869u);
    store<U32>(5710820u, 0, 420011u);
    store<U32>(5710800u, 0, 865u);
    store<U8>(5710797u, 0, 3u);
    store<U8>(5710792u, 0, 1u);
    store<U8>(5710816u, 0, 0u);
    store<U8>(5710804u, 0, 0u);
    store<U8>(5710961u, 0, 27u);
    store<U64>(5710952u, 0, 0ull);
    store<U32>(5710948u, 0, 5u);
    store<U8>(5710944u, 0, 1u);
    store<U32>(5710940u, 0, 870u);
    store<U32>(5710932u, 0, 421505u);
    store<U32>(5710912u, 0, 871u);
    store<U64>(5710896u, 0, 0ull);
    store<U32>(5710892u, 0, 2u);
    store<U8>(5710888u, 0, 1u);
    store<U32>(5710884u, 0, 872u);
    store<U32>(5710876u, 0, 422440u);
    store<U32>(5710856u, 0, 865u);
    store<U8>(5710853u, 0, 4u);
    store<U8>(5710848u, 0, 1u);
    store<U8>(5710928u, 0, 0u);
    store<U8>(5710916u, 0, 0u);
    store<U8>(5710909u, 0, 0u);
    store<U8>(5710904u, 0, 0u);
    store<U8>(5710872u, 0, 0u);
    store<U8>(5710860u, 0, 0u);
    store<U16>(5711016u, 0, 7169u);
    store<U64>(5711008u, 0, 0ull);
    store<U32>(5711004u, 0, 8u);
    store<U8>(5711000u, 0, 1u);
    store<U32>(5710996u, 0, 873u);
    store<U32>(5710988u, 0, 421119u);
    store<U32>(5710968u, 0, 871u);
    store<U8>(5710965u, 0, 1u);
    store<U8>(5710960u, 0, 1u);
    store<U32>(5711024u, 0, 871u);
    store<U32>(5711044u, 0, 420621u);
    store<U32>(5711052u, 0, 874u);
    store<U32>(5711060u, 0, 11u);
    store<U64>(5711064u, 0, 0ull);
    store<U8>(5711073u, 0, 29u);
    store<U8>(5711056u, 0, 1u);
    store<U8>(5711021u, 0, 2u);
    store<U8>(5710984u, 0, 0u);
    store<U8>(5710972u, 0, 0u);
    store<U8>(5711040u, 0, 0u);
    store<U8>(5711028u, 0, 0u);
    store<U8>(5711129u, 0, 30u);
    store<U64>(5711120u, 0, 0ull);
    store<U32>(5711116u, 0, 14u);
    store<U8>(5711112u, 0, 1u);
    store<U32>(5711108u, 0, 875u);
    store<U32>(5711100u, 0, 419910u);
    store<U32>(5711080u, 0, 871u);
    store<U8>(5711077u, 0, 3u);
    store<U8>(5711072u, 0, 1u);
    store<U8>(5711096u, 0, 0u);
    store<U8>(5711084u, 0, 0u);
    store<U8>(5711241u, 0, 32u);
    store<U64>(5711232u, 0, 0ull);
    store<U32>(5711228u, 0, 6u);
    store<U8>(5711224u, 0, 1u);
    store<U32>(5711220u, 0, 876u);
    store<U32>(5711212u, 0, 421754u);
    store<U32>(5711192u, 0, 877u);
    store<U64>(5711176u, 0, 0ull);
    store<U32>(5711172u, 0, 2u);
    store<U8>(5711168u, 0, 1u);
    store<U32>(5711164u, 0, 876u);
    store<U32>(5711156u, 0, 422665u);
    store<U32>(5711136u, 0, 871u);
    store<U8>(5711133u, 0, 4u);
    store<U8>(5711128u, 0, 1u);
    store<U8>(5711208u, 0, 0u);
    store<U8>(5711196u, 0, 0u);
    store<U8>(5711189u, 0, 0u);
    store<U8>(5711184u, 0, 0u);
    store<U8>(5711152u, 0, 0u);
    store<U8>(5711140u, 0, 0u);
    store<U16>(5711296u, 0, 8449u);
    store<U64>(5711288u, 0, 0ull);
    store<U32>(5711284u, 0, 10u);
    store<U8>(5711280u, 0, 1u);
    store<U32>(5711276u, 0, 876u);
    store<U32>(5711268u, 0, 421255u);
    store<U32>(5711248u, 0, 877u);
    store<U8>(5711245u, 0, 1u);
    store<U8>(5711240u, 0, 1u);
    store<U32>(5711304u, 0, 877u);
    store<U32>(5711324u, 0, 420783u);
    store<U32>(5711332u, 0, 876u);
    store<U32>(5711340u, 0, 12u);
    store<U64>(5711344u, 0, 0ull);
    store<U8>(5711353u, 0, 34u);
    store<U8>(5711336u, 0, 1u);
    store<U8>(5711301u, 0, 2u);
    store<U8>(5711264u, 0, 0u);
    store<U8>(5711252u, 0, 0u);
    store<U8>(5711320u, 0, 0u);
    store<U8>(5711308u, 0, 0u);
    store<U8>(5711409u, 0, 35u);
    store<U64>(5711400u, 0, 0ull);
    store<U32>(5711396u, 0, 16u);
    store<U8>(5711392u, 0, 1u);
    store<U32>(5711388u, 0, 876u);
    store<U32>(5711380u, 0, 420003u);
    store<U32>(5711360u, 0, 877u);
    store<U8>(5711357u, 0, 3u);
    store<U8>(5711352u, 0, 1u);
    store<U8>(5711376u, 0, 0u);
    store<U8>(5711364u, 0, 0u);
    store<U8>(5711465u, 0, 36u);
    store<U64>(5711456u, 0, 0ull);
    store<U32>(5711452u, 0, 20u);
    store<U8>(5711448u, 0, 1u);
    store<U32>(5711444u, 0, 876u);
    store<U32>(5711436u, 0, 419289u);
    store<U32>(5711416u, 0, 877u);
    store<U8>(5711413u, 0, 4u);
    store<U8>(5711408u, 0, 1u);
    store<U8>(5711432u, 0, 0u);
    store<U8>(5711420u, 0, 0u);
    store<U8>(5711521u, 0, 37u);
    store<U64>(5711512u, 0, 0ull);
    store<U32>(5711508u, 0, 24u);
    store<U8>(5711504u, 0, 1u);
    store<U32>(5711500u, 0, 876u);
    store<U32>(5711492u, 0, 418954u);
    store<U32>(5711472u, 0, 877u);
    store<U8>(5711469u, 0, 5u);
    store<U8>(5711464u, 0, 1u);
    store<U8>(5711488u, 0, 0u);
    store<U8>(5711476u, 0, 0u);
    store<U8>(5711577u, 0, 26u);
    store<U64>(5711568u, 0, 0ull);
    store<U32>(5711564u, 0, 17u);
    store<U8>(5711560u, 0, 1u);
    store<U32>(5711556u, 0, 878u);
    store<U32>(5711548u, 0, 419297u);
    store<U32>(5711528u, 0, 877u);
    store<U8>(5711525u, 0, 6u);
    store<U8>(5711520u, 0, 1u);
    store<U8>(5711544u, 0, 0u);
    store<U8>(5711532u, 0, 0u);
    store<U8>(5711633u, 0, 39u);
    store<U64>(5711624u, 0, 0ull);
    store<U32>(5711620u, 0, 20u);
    store<U8>(5711616u, 0, 1u);
    store<U32>(5711612u, 0, 879u);
    store<U32>(5711604u, 0, 418962u);
    store<U32>(5711584u, 0, 865u);
    store<U8>(5711581u, 0, 5u);
    store<U8>(5711576u, 0, 1u);
    store<U8>(5711600u, 0, 0u);
    store<U8>(5711588u, 0, 0u);
    store<U8>(5711689u, 0, 6u);
    store<U64>(5711680u, 0, 0ull);
    store<U32>(5711668u, 0, 880u);
    store<U32>(5711660u, 0, 378832u);
    store<U32>(5711640u, 0, 865u);
    store<U8>(5711637u, 0, 6u);
    store<U8>(5711632u, 0, 1u);
    store<U32>(5711676u, 0, 0u);
    store<U8>(5711672u, 0, 0u);
    store<U8>(5711656u, 0, 0u);
    store<U8>(5711644u, 0, 0u);
    store<U32>(5711716u, 0, 422580u);
    store<U32>(5711696u, 0, 846u);
    store<U8>(5711693u, 0, 7u);
    store<U8>(5711688u, 0, 1u);
    store<U8>(5711712u, 0, 0u);
    store<U8>(5711700u, 0, 0u);
    store<U64>(5711720u, 0, 0ull);
    store<U8>(5711728u, 0, 0u);
    store<U8>(5711745u, 0, 1u);
    store<U64>(5711736u, 0, 0ull);
    store<U32>(5711732u, 0, 0u);
    store<U32>(5711772u, 0, 421645u);
    store<U32>(5711752u, 0, 881u);
    store<U8>(5711749u, 0, 3u);
    store<U8>(5711744u, 0, 1u);
    store<U8>(5711768u, 0, 0u);
    store<U8>(5711756u, 0, 0u);
    store<U64>(5711776u, 0, 0ull);
    store<U8>(5711784u, 0, 0u);
    store<U8>(5711801u, 0, 42u);
    store<U64>(5711792u, 0, 0ull);
    store<U32>(5711788u, 0, 0u);
    store<U32>(5711828u, 0, 421203u);
    store<U32>(5711808u, 0, 881u);
    store<U8>(5711805u, 0, 4u);
    store<U8>(5711800u, 0, 1u);
    store<U8>(5711824u, 0, 0u);
    store<U8>(5711812u, 0, 0u);
    store<U64>(5711832u, 0, 0ull);
    store<U8>(5711840u, 0, 0u);
    store<U8>(5711857u, 0, 43u);
    store<U64>(5711848u, 0, 0ull);
    store<U32>(5711844u, 0, 0u);
    store<U32>(5711884u, 0, 420717u);
    store<U32>(5711864u, 0, 881u);
    store<U8>(5711861u, 0, 5u);
    store<U8>(5711856u, 0, 1u);
    store<U8>(5711880u, 0, 0u);
    store<U8>(5711868u, 0, 0u);
    store<U64>(5711888u, 0, 0ull);
    store<U8>(5711896u, 0, 0u);
    store<U8>(5711913u, 0, 44u);
    store<U64>(5711904u, 0, 0ull);
    store<U32>(5711900u, 0, 0u);
    store<U32>(5711940u, 0, 419969u);
    store<U32>(5711920u, 0, 881u);
    store<U8>(5711917u, 0, 6u);
    store<U8>(5711912u, 0, 1u);
    store<U8>(5711936u, 0, 0u);
    store<U8>(5711924u, 0, 0u);
    store<U64>(5711944u, 0, 0ull);
    store<U8>(5711952u, 0, 0u);
    store<U8>(5711969u, 0, 45u);
    store<U64>(5711960u, 0, 0ull);
    store<U32>(5711956u, 0, 0u);
    store<U8>(5712081u, 0, 47u);
    store<U64>(5712072u, 0, 0ull);
    store<U32>(5712068u, 0, 3u);
    store<U8>(5712064u, 0, 1u);
    store<U32>(5712060u, 0, 882u);
    store<U32>(5712052u, 0, 421674u);
    store<U32>(5712032u, 0, 883u);
    store<U64>(5712016u, 0, 0ull);
    store<U32>(5712012u, 0, 2u);
    store<U8>(5712008u, 0, 1u);
    store<U32>(5712004u, 0, 884u);
    store<U32>(5711996u, 0, 422609u);
    store<U32>(5711976u, 0, 881u);
    store<U8>(5711973u, 0, 7u);
    store<U8>(5711968u, 0, 1u);
    store<U8>(5712048u, 0, 0u);
    store<U8>(5712036u, 0, 0u);
    store<U8>(5712029u, 0, 0u);
    store<U8>(5712024u, 0, 0u);
    store<U8>(5711992u, 0, 0u);
    store<U8>(5711980u, 0, 0u);
    store<U16>(5712136u, 0, 12289u);
    store<U64>(5712128u, 0, 0ull);
    store<U32>(5712124u, 0, 4u);
    store<U8>(5712120u, 0, 1u);
    store<U32>(5712116u, 0, 885u);
    store<U32>(5712108u, 0, 421232u);
    store<U32>(5712088u, 0, 883u);
    store<U8>(5712085u, 0, 1u);
    store<U8>(5712080u, 0, 1u);
    store<U32>(5712144u, 0, 883u);
    store<U32>(5712164u, 0, 420746u);
    store<U32>(5712172u, 0, 886u);
    store<U32>(5712180u, 0, 5u);
    store<U64>(5712184u, 0, 0ull);
    store<U8>(5712193u, 0, 49u);
    store<U8>(5712176u, 0, 1u);
    store<U8>(5712141u, 0, 2u);
    store<U8>(5712104u, 0, 0u);
    store<U8>(5712092u, 0, 0u);
    store<U8>(5712160u, 0, 0u);
    store<U8>(5712148u, 0, 0u);
    store<U8>(5712249u, 0, 50u);
    store<U64>(5712240u, 0, 0ull);
    store<U32>(5712236u, 0, 6u);
    store<U8>(5712232u, 0, 1u);
    store<U32>(5712228u, 0, 887u);
    store<U32>(5712220u, 0, 419990u);
    store<U32>(5712200u, 0, 883u);
    store<U8>(5712197u, 0, 3u);
    store<U8>(5712192u, 0, 1u);
    store<U8>(5712216u, 0, 0u);
    store<U8>(5712204u, 0, 0u);
    store<U8>(5712361u, 0, 52u);
    store<U64>(5712352u, 0, 0ull);
    store<U32>(5712348u, 0, 2u);
    store<U8>(5712344u, 0, 1u);
    store<U32>(5712340u, 0, 888u);
    store<U32>(5712332u, 0, 421565u);
    store<U32>(5712312u, 0, 889u);
    store<U64>(5712296u, 0, 0ull);
    store<U32>(5712292u, 0, 1u);
    store<U8>(5712288u, 0, 1u);
    store<U32>(5712284u, 0, 890u);
    store<U32>(5712276u, 0, 422500u);
    store<U32>(5712256u, 0, 883u);
    store<U8>(5712253u, 0, 4u);
    store<U8>(5712248u, 0, 1u);
    store<U8>(5712328u, 0, 0u);
    store<U8>(5712316u, 0, 0u);
    store<U8>(5712309u, 0, 0u);
    store<U8>(5712304u, 0, 0u);
    store<U8>(5712272u, 0, 0u);
    store<U8>(5712260u, 0, 0u);
    store<U16>(5712416u, 0, 13569u);
    store<U64>(5712408u, 0, 0ull);
    store<U32>(5712404u, 0, 3u);
    store<U8>(5712400u, 0, 1u);
    store<U32>(5712396u, 0, 891u);
    store<U32>(5712388u, 0, 421160u);
    store<U32>(5712368u, 0, 889u);
    store<U8>(5712365u, 0, 1u);
    store<U8>(5712360u, 0, 1u);
    store<U32>(5712424u, 0, 889u);
    store<U32>(5712444u, 0, 420657u);
    store<U32>(5712452u, 0, 892u);
    store<U32>(5712460u, 0, 4u);
    store<U64>(5712464u, 0, 0ull);
    store<U8>(5712473u, 0, 54u);
    store<U8>(5712456u, 0, 1u);
    store<U8>(5712421u, 0, 2u);
    store<U8>(5712384u, 0, 0u);
    store<U8>(5712372u, 0, 0u);
    store<U8>(5712440u, 0, 0u);
    store<U8>(5712428u, 0, 0u);
    store<U8>(5712529u, 0, 55u);
    store<U64>(5712520u, 0, 0ull);
    store<U32>(5712516u, 0, 5u);
    store<U8>(5712512u, 0, 1u);
    store<U32>(5712508u, 0, 893u);
    store<U32>(5712500u, 0, 419928u);
    store<U32>(5712480u, 0, 889u);
    store<U8>(5712477u, 0, 3u);
    store<U8>(5712472u, 0, 1u);
    store<U8>(5712496u, 0, 0u);
    store<U8>(5712484u, 0, 0u);
    store<U8>(5712585u, 0, 51u);
    store<U64>(5712576u, 0, 0ull);
    store<U32>(5712572u, 0, 7u);
    store<U8>(5712568u, 0, 1u);
    store<U32>(5712564u, 0, 894u);
    store<U32>(5712556u, 0, 419276u);
    store<U32>(5712536u, 0, 889u);
    store<U8>(5712533u, 0, 4u);
    store<U8>(5712528u, 0, 1u);
    store<U8>(5712552u, 0, 0u);
    store<U8>(5712540u, 0, 0u);
    store<U8>(5712641u, 0, 57u);
    store<U64>(5712632u, 0, 0ull);
    store<U32>(5712628u, 0, 8u);
    store<U8>(5712624u, 0, 1u);
    store<U32>(5712620u, 0, 895u);
    store<U32>(5712612u, 0, 418941u);
    store<U32>(5712592u, 0, 883u);
    store<U8>(5712589u, 0, 5u);
    store<U8>(5712584u, 0, 1u);
    store<U8>(5712608u, 0, 0u);
    store<U8>(5712596u, 0, 0u);
    store<U8>(5712697u, 0, 58u);
    store<U64>(5712688u, 0, 0ull);
    store<U32>(5712684u, 0, 9u);
    store<U8>(5712680u, 0, 1u);
    store<U32>(5712676u, 0, 896u);
    store<U32>(5712668u, 0, 418721u);
    store<U32>(5712648u, 0, 883u);
    store<U8>(5712645u, 0, 6u);
    store<U8>(5712640u, 0, 1u);
    store<U8>(5712664u, 0, 0u);
    store<U8>(5712652u, 0, 0u);
    store<U8>(5712753u, 0, 19u);
    store<U64>(5712744u, 0, 0ull);
    store<U32>(5712740u, 0, 5u);
    store<U8>(5712736u, 0, 1u);
    store<U32>(5712732u, 0, 897u);
    store<U32>(5712724u, 0, 420673u);
    store<U32>(5712704u, 0, 883u);
    store<U8>(5712701u, 0, 7u);
    store<U8>(5712696u, 0, 1u);
    store<U8>(5712720u, 0, 0u);
    store<U8>(5712708u, 0, 0u);
    store<U8>(5712809u, 0, 31u);
    store<U64>(5712800u, 0, 0ull);
    store<U32>(5712796u, 0, 17u);
    store<U8>(5712792u, 0, 1u);
    store<U32>(5712788u, 0, 898u);
    store<U32>(5712780u, 0, 419233u);
    store<U32>(5712760u, 0, 860u);
    store<U8>(5712757u, 0, 3u);
    store<U8>(5712752u, 0, 1u);
    store<U8>(5712776u, 0, 0u);
    store<U8>(5712764u, 0, 0u);
    store<U8>(5712865u, 0, 61u);
    store<U64>(5712856u, 0, 0ull);
    store<U32>(5712852u, 0, 20u);
    store<U8>(5712848u, 0, 1u);
    store<U32>(5712844u, 0, 899u);
    store<U32>(5712836u, 0, 418898u);
    store<U32>(5712816u, 0, 871u);
    store<U8>(5712813u, 0, 5u);
    store<U8>(5712808u, 0, 1u);
    store<U8>(5712832u, 0, 0u);
    store<U8>(5712820u, 0, 0u);
    store<U8>(5712921u, 0, 62u);
    store<U64>(5712912u, 0, 0ull);
    store<U32>(5712908u, 0, 23u);
    store<U8>(5712904u, 0, 1u);
    store<U32>(5712900u, 0, 900u);
    store<U32>(5712892u, 0, 418678u);
    store<U32>(5712872u, 0, 871u);
    store<U8>(5712869u, 0, 6u);
    store<U8>(5712864u, 0, 1u);
    store<U8>(5712888u, 0, 0u);
    store<U8>(5712876u, 0, 0u);
    store<U8>(5712977u, 0, 40u);
    store<U64>(5712968u, 0, 0ull);
    store<U32>(5712964u, 0, 23u);
    store<U8>(5712960u, 0, 1u);
    store<U32>(5712956u, 0, 901u);
    store<U32>(5712948u, 0, 418742u);
    store<U32>(5712928u, 0, 871u);
    store<U8>(5712925u, 0, 7u);
    store<U8>(5712920u, 0, 1u);
    store<U8>(5712944u, 0, 0u);
    store<U8>(5712932u, 0, 0u);
    store<U8>(5713033u, 0, 8u);
    store<U64>(5713024u, 0, 0ull);
    store<U32>(5713020u, 0, 3u);
    store<U8>(5713016u, 0, 1u);
    store<U32>(5713012u, 0, 902u);
    store<U32>(5713004u, 0, 422554u);
    store<U32>(5712984u, 0, 865u);
    store<U8>(5712981u, 0, 7u);
    store<U8>(5712976u, 0, 1u);
    store<U8>(5713000u, 0, 0u);
    store<U8>(5712988u, 0, 0u);
    store<U8>(5713089u, 0, 65u);
    store<U64>(5713080u, 0, 0ull);
    store<U32>(5713076u, 0, 6u);
    store<U8>(5713072u, 0, 1u);
    store<U32>(5713068u, 0, 903u);
    store<U32>(5713060u, 0, 421619u);
    store<U32>(5713040u, 0, 904u);
    store<U8>(5713037u, 0, 2u);
    store<U8>(5713032u, 0, 1u);
    store<U8>(5713056u, 0, 0u);
    store<U8>(5713044u, 0, 0u);
    store<U8>(5713145u, 0, 66u);
    store<U64>(5713136u, 0, 0ull);
    store<U32>(5713132u, 0, 9u);
    store<U8>(5713128u, 0, 1u);
    store<U32>(5713124u, 0, 905u);
    store<U32>(5713116u, 0, 421196u);
    store<U32>(5713096u, 0, 904u);
    store<U8>(5713093u, 0, 5u);
    store<U8>(5713088u, 0, 1u);
    store<U8>(5713112u, 0, 0u);
    store<U8>(5713100u, 0, 0u);
    store<U8>(5713201u, 0, 14u);
    store<U64>(5713192u, 0, 0ull);
    store<U32>(5713188u, 0, 10u);
    store<U8>(5713184u, 0, 1u);
    store<U32>(5713180u, 0, 906u);
    store<U32>(5713172u, 0, 422622u);
    store<U32>(5713152u, 0, 904u);
    store<U8>(5713149u, 0, 7u);
    store<U8>(5713144u, 0, 1u);
    store<U8>(5713168u, 0, 0u);
    store<U8>(5713156u, 0, 0u);
    store<U8>(5713257u, 0, 16u);
    store<U64>(5713248u, 0, 0ull);
    store<U32>(5713244u, 0, 17u);
    store<U8>(5713240u, 0, 1u);
    store<U32>(5713236u, 0, 907u);
    store<U32>(5713228u, 0, 419263u);
    store<U32>(5713208u, 0, 908u);
    store<U8>(5713205u, 0, 4u);
    store<U8>(5713200u, 0, 1u);
    store<U8>(5713224u, 0, 0u);
    store<U8>(5713212u, 0, 0u);
    store<U8>(5713313u, 0, 69u);
    store<U64>(5713304u, 0, 0ull);
    store<U32>(5713300u, 0, 20u);
    store<U8>(5713296u, 0, 1u);
    store<U32>(5713292u, 0, 909u);
    store<U32>(5713284u, 0, 418928u);
    store<U32>(5713264u, 0, 854u);
    store<U8>(5713261u, 0, 5u);
    store<U8>(5713256u, 0, 1u);
    store<U8>(5713280u, 0, 0u);
    store<U8>(5713268u, 0, 0u);
    store<U8>(5713369u, 0, 70u);
    store<U64>(5713360u, 0, 0ull);
    store<U32>(5713356u, 0, 21u);
    store<U8>(5713352u, 0, 1u);
    store<U32>(5713348u, 0, 910u);
    store<U32>(5713340u, 0, 418708u);
    store<U32>(5713320u, 0, 854u);
    store<U8>(5713317u, 0, 6u);
    store<U8>(5713312u, 0, 1u);
    store<U8>(5713336u, 0, 0u);
    store<U8>(5713324u, 0, 0u);
    store<U8>(5713425u, 0, 38u);
    store<U64>(5713416u, 0, 0ull);
    store<U32>(5713412u, 0, 28u);
    store<U8>(5713408u, 0, 1u);
    store<U32>(5713404u, 0, 876u);
    store<U32>(5713396u, 0, 418734u);
    store<U32>(5713376u, 0, 854u);
    store<U8>(5713373u, 0, 7u);
    store<U8>(5713368u, 0, 1u);
    store<U8>(5713392u, 0, 0u);
    store<U8>(5713380u, 0, 0u);
    store<U8>(5713481u, 0, 11u);
    store<U64>(5713472u, 0, 0ull);
    store<U32>(5713468u, 0, 15u);
    store<U8>(5713464u, 0, 1u);
    store<U32>(5713460u, 0, 911u);
    store<U32>(5713452u, 0, 384452u);
    store<U32>(5713432u, 0, 877u);
    store<U8>(5713429u, 0, 7u);
    store<U8>(5713424u, 0, 1u);
    store<U8>(5713448u, 0, 0u);
    store<U8>(5713436u, 0, 0u);
    store<U8>(5713537u, 0, 57u);
    store<U64>(5713528u, 0, 0ull);
    store<U32>(5713524u, 0, 10u);
    store<U8>(5713520u, 0, 1u);
    store<U32>(5713516u, 0, 912u);
    store<U32>(5713508u, 0, 363583u);
    store<U32>(5713488u, 0, 913u);
    store<U8>(5713485u, 0, 5u);
    store<U8>(5713480u, 0, 1u);
    store<U8>(5713504u, 0, 0u);
    store<U8>(5713492u, 0, 0u);
    store<U8>(5713649u, 0, 75u);
    store<U64>(5713640u, 0, 0ull);
    store<U32>(5713636u, 0, 2u);
    store<U8>(5713632u, 0, 1u);
    store<U32>(5713628u, 0, 914u);
    store<U32>(5713620u, 0, 421557u);
    store<U32>(5713600u, 0, 915u);
    store<U64>(5713584u, 0, 0ull);
    store<U32>(5713580u, 0, 1u);
    store<U8>(5713576u, 0, 1u);
    store<U32>(5713572u, 0, 916u);
    store<U32>(5713564u, 0, 422492u);
    store<U32>(5713544u, 0, 917u);
    store<U8>(5713541u, 0, 6u);
    store<U8>(5713536u, 0, 1u);
    store<U8>(5713616u, 0, 0u);
    store<U8>(5713604u, 0, 0u);
    store<U8>(5713597u, 0, 0u);
    store<U8>(5713592u, 0, 0u);
    store<U8>(5713560u, 0, 0u);
    store<U8>(5713548u, 0, 0u);
    store<U16>(5713704u, 0, 19457u);
    store<U64>(5713696u, 0, 0ull);
    store<U32>(5713692u, 0, 3u);
    store<U8>(5713688u, 0, 1u);
    store<U32>(5713684u, 0, 918u);
    store<U32>(5713676u, 0, 421152u);
    store<U32>(5713656u, 0, 915u);
    store<U8>(5713653u, 0, 1u);
    store<U8>(5713648u, 0, 1u);
    store<U32>(5713712u, 0, 915u);
    store<U32>(5713732u, 0, 420649u);
    store<U32>(5713740u, 0, 919u);
    store<U32>(5713748u, 0, 3u);
    store<U64>(5713752u, 0, 0ull);
    store<U8>(5713761u, 0, 76u);
    store<U8>(5713744u, 0, 1u);
    store<U8>(5713709u, 0, 2u);
    store<U8>(5713672u, 0, 0u);
    store<U8>(5713660u, 0, 0u);
    store<U8>(5713728u, 0, 0u);
    store<U8>(5713716u, 0, 0u);
    store<U8>(5713817u, 0, 76u);
    store<U64>(5713808u, 0, 0ull);
    store<U32>(5713804u, 0, 3u);
    store<U8>(5713800u, 0, 1u);
    store<U32>(5713796u, 0, 920u);
    store<U32>(5713788u, 0, 419920u);
    store<U32>(5713768u, 0, 915u);
    store<U8>(5713765u, 0, 2u);
    store<U8>(5713760u, 0, 1u);
    store<U8>(5713784u, 0, 0u);
    store<U8>(5713772u, 0, 0u);
    store<U8>(5713873u, 0, 76u);
    store<U64>(5713864u, 0, 0ull);
    store<U32>(5713860u, 0, 3u);
    store<U8>(5713856u, 0, 1u);
    store<U32>(5713852u, 0, 921u);
    store<U32>(5713844u, 0, 419243u);
    store<U32>(5713824u, 0, 915u);
    store<U8>(5713821u, 0, 2u);
    store<U8>(5713816u, 0, 1u);
    store<U8>(5713840u, 0, 0u);
    store<U8>(5713828u, 0, 0u);
    store<U8>(5713929u, 0, 76u);
    store<U64>(5713920u, 0, 0ull);
    store<U32>(5713916u, 0, 3u);
    store<U8>(5713912u, 0, 1u);
    store<U32>(5713908u, 0, 922u);
    store<U32>(5713900u, 0, 418908u);
    store<U32>(5713880u, 0, 915u);
    store<U8>(5713877u, 0, 2u);
    store<U8>(5713872u, 0, 1u);
    store<U8>(5713896u, 0, 0u);
    store<U8>(5713884u, 0, 0u);
    store<U8>(5713985u, 0, 76u);
    store<U64>(5713976u, 0, 0ull);
    store<U32>(5713972u, 0, 3u);
    store<U8>(5713968u, 0, 1u);
    store<U32>(5713964u, 0, 923u);
    store<U32>(5713956u, 0, 418688u);
    store<U32>(5713936u, 0, 915u);
    store<U8>(5713933u, 0, 2u);
    store<U8>(5713928u, 0, 1u);
    store<U8>(5713952u, 0, 0u);
    store<U8>(5713940u, 0, 0u);
    store<U8>(5714041u, 0, 80u);
    store<U64>(5714032u, 0, 0ull);
    store<U32>(5714028u, 0, 15u);
    store<U8>(5714024u, 0, 1u);
    store<U32>(5714020u, 0, 924u);
    store<U32>(5714012u, 0, 382328u);
    store<U32>(5713992u, 0, 915u);
    store<U8>(5713989u, 0, 2u);
    store<U8>(5713984u, 0, 1u);
    store<U8>(5714008u, 0, 0u);
    store<U8>(5713996u, 0, 0u);
    store<U8>(5714097u, 0, 68u);
    store<U64>(5714088u, 0, 0ull);
    store<U32>(5714084u, 0, 20u);
    store<U8>(5714080u, 0, 1u);
    store<U32>(5714076u, 0, 925u);
    store<U32>(5714068u, 0, 421711u);
    store<U32>(5714048u, 0, 926u);
    store<U8>(5714045u, 0, 7u);
    store<U8>(5714040u, 0, 1u);
    store<U8>(5714064u, 0, 0u);
    store<U8>(5714052u, 0, 0u);
    store<U8>(5714153u, 0, 10u);
    store<U64>(5714144u, 0, 0ull);
    store<U32>(5714140u, 0, 10u);
    store<U8>(5714136u, 0, 1u);
    store<U32>(5714132u, 0, 927u);
    store<U32>(5714124u, 0, 378121u);
    store<U32>(5714104u, 0, 908u);
    store<U8>(5714101u, 0, 5u);
    store<U8>(5714096u, 0, 1u);
    store<U8>(5714120u, 0, 0u);
    store<U8>(5714108u, 0, 0u);
    store<U8>(5714209u, 0, 7u);
    store<U64>(5714200u, 0, 0ull);
    store<U32>(5714196u, 0, 1u);
    store<U8>(5714192u, 0, 1u);
    store<U32>(5714188u, 0, 928u);
    store<U32>(5714180u, 0, 422637u);
    store<U32>(5714160u, 0, 929u);
    store<U8>(5714157u, 0, 4u);
    store<U8>(5714152u, 0, 1u);
    store<U8>(5714176u, 0, 0u);
    store<U8>(5714164u, 0, 0u);
    store<U8>(5714265u, 0, 86u);
    store<U64>(5714256u, 0, 0ull);
    store<U32>(5714252u, 0, 3u);
    store<U8>(5714248u, 0, 1u);
    store<U32>(5714244u, 0, 928u);
    store<U32>(5714236u, 0, 421726u);
    store<U32>(5714216u, 0, 930u);
    store<U8>(5714213u, 0, 2u);
    store<U8>(5714208u, 0, 1u);
    store<U8>(5714232u, 0, 0u);
    store<U8>(5714220u, 0, 0u);
    store<U8>(5714321u, 0, 87u);
    store<U64>(5714312u, 0, 0ull);
    store<U32>(5714308u, 0, 5u);
    store<U8>(5714304u, 0, 1u);
    store<U32>(5714300u, 0, 928u);
    store<U32>(5714292u, 0, 421245u);
    store<U32>(5714272u, 0, 930u);
    store<U8>(5714269u, 0, 3u);
    store<U8>(5714264u, 0, 1u);
    store<U8>(5714288u, 0, 0u);
    store<U8>(5714276u, 0, 0u);
    store<U32>(5714348u, 0, 364383u);
    store<U32>(5714328u, 0, 930u);
    store<U8>(5714325u, 0, 4u);
    store<U8>(5714320u, 0, 1u);
    store<U8>(5714344u, 0, 0u);
    store<U8>(5714332u, 0, 0u);
    store<U64>(5714352u, 0, 0ull);
    store<U8>(5714360u, 0, 0u);
    store<U8>(5714377u, 0, 51u);
    store<U64>(5714368u, 0, 0ull);
    store<U32>(5714364u, 0, 0u);
    store<U8>(5714433u, 0, 85u);
    store<U64>(5714424u, 0, 0ull);
    store<U32>(5714420u, 0, 20u);
    store<U8>(5714416u, 0, 1u);
    store<U32>(5714412u, 0, 931u);
    store<U32>(5714404u, 0, 421493u);
    store<U32>(5714384u, 0, 932u);
    store<U8>(5714381u, 0, 6u);
    store<U8>(5714376u, 0, 1u);
    store<U8>(5714400u, 0, 0u);
    store<U8>(5714388u, 0, 0u);
    store<U8>(5714489u, 0, 90u);
    store<U64>(5714480u, 0, 0ull);
    store<U32>(5714476u, 0, 30u);
    store<U8>(5714472u, 0, 1u);
    store<U32>(5714468u, 0, 933u);
    store<U32>(5714460u, 0, 421107u);
    store<U32>(5714440u, 0, 929u);
    store<U8>(5714437u, 0, 6u);
    store<U8>(5714432u, 0, 1u);
    store<U8>(5714456u, 0, 0u);
    store<U8>(5714444u, 0, 0u);
    store<U8>(5714545u, 0, 91u);
    store<U64>(5714536u, 0, 0ull);
    store<U32>(5714532u, 0, 40u);
    store<U8>(5714528u, 0, 1u);
    store<U32>(5714524u, 0, 934u);
    store<U32>(5714516u, 0, 420609u);
    store<U32>(5714496u, 0, 929u);
    store<U8>(5714493u, 0, 7u);
    store<U8>(5714488u, 0, 1u);
    store<U8>(5714512u, 0, 0u);
    store<U8>(5714500u, 0, 0u);
    store<U8>(5714601u, 0, 72u);
    store<U64>(5714592u, 0, 0ull);
    store<U32>(5714588u, 0, 32u);
    store<U8>(5714584u, 0, 1u);
    store<U32>(5714580u, 0, 876u);
    store<U32>(5714572u, 0, 418509u);
    store<U32>(5714552u, 0, 929u);
    store<U8>(5714549u, 0, 8u);
    store<U8>(5714544u, 0, 1u);
    store<U8>(5714568u, 0, 0u);
    store<U8>(5714556u, 0, 0u);
    store<U8>(5714657u, 0, 60u);
    store<U64>(5714648u, 0, 0ull);
    store<U32>(5714644u, 0, 6u);
    store<U8>(5714640u, 0, 1u);
    store<U32>(5714636u, 0, 935u);
    store<U32>(5714628u, 0, 419944u);
    store<U32>(5714608u, 0, 877u);
    store<U8>(5714605u, 0, 8u);
    store<U8>(5714600u, 0, 1u);
    store<U8>(5714624u, 0, 0u);
    store<U8>(5714612u, 0, 0u);
    store<U8>(5714713u, 0, 94u);
    store<U64>(5714704u, 0, 0ull);
    store<U32>(5714700u, 0, 7u);
    store<U8>(5714696u, 0, 1u);
    store<U32>(5714692u, 0, 936u);
    store<U32>(5714684u, 0, 419251u);
    store<U32>(5714664u, 0, 860u);
    store<U8>(5714661u, 0, 4u);
    store<U8>(5714656u, 0, 1u);
    store<U8>(5714680u, 0, 0u);
    store<U8>(5714668u, 0, 0u);
    store<U8>(5714769u, 0, 95u);
    store<U64>(5714760u, 0, 0ull);
    store<U32>(5714756u, 0, 8u);
    store<U8>(5714752u, 0, 1u);
    store<U32>(5714748u, 0, 937u);
    store<U32>(5714740u, 0, 418916u);
    store<U32>(5714720u, 0, 860u);
    store<U8>(5714717u, 0, 5u);
    store<U8>(5714712u, 0, 1u);
    store<U8>(5714736u, 0, 0u);
    store<U8>(5714724u, 0, 0u);
    store<U8>(5714825u, 0, 96u);
    store<U64>(5714816u, 0, 0ull);
    store<U32>(5714812u, 0, 9u);
    store<U8>(5714808u, 0, 1u);
    store<U32>(5714804u, 0, 938u);
    store<U32>(5714796u, 0, 418696u);
    store<U32>(5714776u, 0, 860u);
    store<U8>(5714773u, 0, 6u);
    store<U8>(5714768u, 0, 1u);
    store<U8>(5714792u, 0, 0u);
    store<U8>(5714780u, 0, 0u);
    store<U8>(5714881u, 0, 97u);
    store<U64>(5714872u, 0, 0ull);
    store<U32>(5714868u, 0, 10u);
    store<U8>(5714864u, 0, 1u);
    store<U32>(5714860u, 0, 939u);
    store<U32>(5714852u, 0, 418489u);
    store<U32>(5714832u, 0, 860u);
    store<U8>(5714829u, 0, 7u);
    store<U8>(5714824u, 0, 1u);
    store<U8>(5714848u, 0, 0u);
    store<U8>(5714836u, 0, 0u);
    store<U8>(5714937u, 0, 71u);
    store<U64>(5714928u, 0, 0ull);
    store<U32>(5714924u, 0, 24u);
    store<U8>(5714920u, 0, 1u);
    store<U32>(5714916u, 0, 940u);
    store<U32>(5714908u, 0, 418501u);
    store<U32>(5714888u, 0, 860u);
    store<U8>(5714885u, 0, 8u);
    store<U8>(5714880u, 0, 1u);
    store<U8>(5714904u, 0, 0u);
    store<U8>(5714892u, 0, 0u);
    store<U8>(5715049u, 0, 100u);
    store<U64>(5715040u, 0, 0ull);
    store<U32>(5715036u, 0, 4u);
    store<U8>(5715032u, 0, 1u);
    store<U32>(5715028u, 0, 941u);
    store<U32>(5715020u, 0, 421605u);
    store<U32>(5715000u, 0, 942u);
    store<U64>(5714984u, 0, 0ull);
    store<U32>(5714980u, 0, 2u);
    store<U8>(5714976u, 0, 1u);
    store<U32>(5714972u, 0, 943u);
    store<U32>(5714964u, 0, 422540u);
    store<U32>(5714944u, 0, 854u);
    store<U8>(5714941u, 0, 8u);
    store<U8>(5714936u, 0, 1u);
    store<U8>(5715016u, 0, 0u);
    store<U8>(5715004u, 0, 0u);
    store<U8>(5714997u, 0, 0u);
    store<U8>(5714992u, 0, 0u);
    store<U8>(5714960u, 0, 0u);
    store<U8>(5714948u, 0, 0u);
    store<U16>(5715104u, 0, 25857u);
    store<U64>(5715096u, 0, 0ull);
    store<U32>(5715092u, 0, 6u);
    store<U8>(5715088u, 0, 1u);
    store<U32>(5715084u, 0, 944u);
    store<U32>(5715076u, 0, 421182u);
    store<U32>(5715056u, 0, 942u);
    store<U8>(5715053u, 0, 1u);
    store<U8>(5715048u, 0, 1u);
    store<U32>(5715112u, 0, 942u);
    store<U32>(5715132u, 0, 420679u);
    store<U32>(5715140u, 0, 945u);
    store<U32>(5715148u, 0, 8u);
    store<U64>(5715152u, 0, 0ull);
    store<U8>(5715161u, 0, 102u);
    store<U8>(5715144u, 0, 1u);
    store<U8>(5715109u, 0, 2u);
    store<U8>(5715072u, 0, 0u);
    store<U8>(5715060u, 0, 0u);
    store<U8>(5715128u, 0, 0u);
    store<U8>(5715116u, 0, 0u);
    store<U8>(5715217u, 0, 103u);
    store<U64>(5715208u, 0, 0ull);
    store<U32>(5715204u, 0, 10u);
    store<U8>(5715200u, 0, 1u);
    store<U32>(5715196u, 0, 946u);
    store<U32>(5715188u, 0, 419950u);
    store<U32>(5715168u, 0, 942u);
    store<U8>(5715165u, 0, 3u);
    store<U8>(5715160u, 0, 1u);
    store<U8>(5715184u, 0, 0u);
    store<U8>(5715172u, 0, 0u);
    store<U8>(5715273u, 0, 104u);
    store<U64>(5715264u, 0, 0ull);
    store<U32>(5715260u, 0, 12u);
    store<U8>(5715256u, 0, 1u);
    store<U32>(5715252u, 0, 947u);
    store<U32>(5715244u, 0, 419257u);
    store<U32>(5715224u, 0, 942u);
    store<U8>(5715221u, 0, 4u);
    store<U8>(5715216u, 0, 1u);
    store<U8>(5715240u, 0, 0u);
    store<U8>(5715228u, 0, 0u);
    store<U8>(5715329u, 0, 105u);
    store<U64>(5715320u, 0, 0ull);
    store<U32>(5715316u, 0, 14u);
    store<U8>(5715312u, 0, 1u);
    store<U32>(5715308u, 0, 948u);
    store<U32>(5715300u, 0, 418922u);
    store<U32>(5715280u, 0, 942u);
    store<U8>(5715277u, 0, 5u);
    store<U8>(5715272u, 0, 1u);
    store<U8>(5715296u, 0, 0u);
    store<U8>(5715284u, 0, 0u);
    store<U8>(5715385u, 0, 106u);
    store<U64>(5715376u, 0, 0ull);
    store<U32>(5715372u, 0, 16u);
    store<U8>(5715368u, 0, 1u);
    store<U32>(5715364u, 0, 949u);
    store<U32>(5715356u, 0, 418702u);
    store<U32>(5715336u, 0, 942u);
    store<U8>(5715333u, 0, 6u);
    store<U8>(5715328u, 0, 1u);
    store<U8>(5715352u, 0, 0u);
    store<U8>(5715340u, 0, 0u);
    store<U8>(5715441u, 0, 107u);
    store<U64>(5715432u, 0, 0ull);
    store<U32>(5715428u, 0, 18u);
    store<U8>(5715424u, 0, 1u);
    store<U32>(5715420u, 0, 950u);
    store<U32>(5715412u, 0, 418495u);
    store<U32>(5715392u, 0, 942u);
    store<U8>(5715389u, 0, 7u);
    store<U8>(5715384u, 0, 1u);
    store<U8>(5715408u, 0, 0u);
    store<U8>(5715396u, 0, 0u);
    store<U8>(5715497u, 0, 63u);
    store<U64>(5715488u, 0, 0ull);
    store<U32>(5715484u, 0, 26u);
    store<U8>(5715480u, 0, 1u);
    store<U32>(5715476u, 0, 951u);
    store<U32>(5715468u, 0, 418471u);
    store<U32>(5715448u, 0, 942u);
    store<U8>(5715445u, 0, 8u);
    store<U8>(5715440u, 0, 1u);
    store<U8>(5715464u, 0, 0u);
    store<U8>(5715452u, 0, 0u);
    store<U8>(5715553u, 0, 64u);
    store<U64>(5715544u, 0, 0ull);
    store<U32>(5715540u, 0, 26u);
    store<U8>(5715536u, 0, 1u);
    store<U32>(5715532u, 0, 952u);
    store<U32>(5715524u, 0, 418517u);
    store<U32>(5715504u, 0, 871u);
    store<U8>(5715501u, 0, 8u);
    store<U8>(5715496u, 0, 1u);
    store<U8>(5715520u, 0, 0u);
    store<U8>(5715508u, 0, 0u);
    store<U8>(5715609u, 0, 76u);
    store<U64>(5715600u, 0, 0ull);
    store<U32>(5715596u, 0, 3u);
    store<U8>(5715592u, 0, 1u);
    store<U32>(5715588u, 0, 953u);
    store<U32>(5715580u, 0, 418481u);
    store<U32>(5715560u, 0, 865u);
    store<U8>(5715557u, 0, 8u);
    store<U8>(5715552u, 0, 1u);
    store<U8>(5715576u, 0, 0u);
    store<U8>(5715564u, 0, 0u);
    store<U32>(5715616u, 0, 915u);
    store<U8>(5715613u, 0, 2u);
    store<U8>(5715608u, 0, 1u);
    store<U8>(5715632u, 0, 0u);
    store<U8>(5715620u, 0, 0u);
    do {
        store<U8>(((value1 * 56u) + 5709368u), 0u, value1);
        value0 = value1 | 1u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 2u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 3u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 4u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 5u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 6u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value0 = value1 | 7u;
        store<U8>(((value0 * 56u) + 5709368u), 0u, value0);
        value1 = value1 + 8u;
        word0 = value1;
    } while (word0 != 112u);
    do {
        value4 = F32(S32(value2));
        value1 = (760659290u >> (value2 & 31)) & 1u;
        if (!value1) {
            value0 = U32(load<U8>(((value2 * 6u) + 444736u), 0u)) * 56u;
            store<U32>((value0 + 5709388u), 0u, 0u);
            store<F32>((value0 + 5709384u), 0u, value4);
        }
        value0 = (112018861u >> (value2 & 31)) & 1u;
        if (!value0) {
            value3 = U32(load<U8>(((value2 * 6u) + 444737u), 0u)) * 56u;
            store<F32>((value3 + 5709388u), 0u, (value1 ? 1.0f : 1.5f));
            store<F32>((value3 + 5709384u), 0u, value4);
        }
        value1 = (961690194u >> (value2 & 31)) & 1u;
        if (!value1) {
            value3 = U32(load<U8>(((value2 * 6u) + 444738u), 0u)) * 56u;
            store<F32>((value3 + 5709388u), 0u, (value0 ? 2.0f : 2.5f));
            store<F32>((value3 + 5709384u), 0u, value4);
        }
        value0 = (44943021u >> (value2 & 31)) & 1u;
        if (!value0) {
            value3 = U32(load<U8>(((value2 * 6u) + 444739u), 0u)) * 56u;
            store<F32>((value3 + 5709388u), 0u, (value1 ? 3.0f : 3.5f));
            store<F32>((value3 + 5709384u), 0u, value4);
        }
        value1 = (1029056850u >> (value2 & 31)) & 1u;
        if (!value1) {
            value3 = U32(load<U8>(((value2 * 6u) + 444740u), 0u)) * 56u;
            store<F32>((value3 + 5709388u), 0u, (value0 ? 4.0f : 4.5f));
            store<F32>((value3 + 5709384u), 0u, value4);
        }
        if (!((34083013u >> (value2 & 31)) & 1u)) {
            value0 = U32(load<U8>(((value2 * 6u) + 444741u), 0u)) * 56u;
            store<F32>((value0 + 5709388u), 0u, (value1 ? 5.0f : 5.5f));
            store<F32>((value0 + 5709384u), 0u, value4);
        }
        ++value2;
        word0 = value2;
    } while (word0 != 30u);
}

// 原函式 565
void recordwriters565(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    if ((U32(load<U8>(arg1, 11)) & 128u) >> 7) {
        value2 = load<U32>(arg1, 0);
        store<U32>(arg1, 4, 1u);
        goto done2;
    }
    store<U8>(arg1, 11, 1u);
    value2 = arg1;
done2:;
    store<U8>(value2, 0, arg2);
    store<U8>(value2, 1, 0u);
}

// 原函式 566
void recordwriters566(U32 arg1, U32 arg2) {
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U8>(arg1, 4, U32(load<U8>(arg2, 4)));
    store<U16>(arg1, 8, U32(load<U16>(arg2, 8)));
    store<U8>(arg1, 34, U32(load<U8>(arg2, 34)));
    store<U16>(arg1, 32, U32(load<U16>(arg2, 32)));
    store<U32>((recordwriters367((arg1 + 40u), (arg2 + 40u))), 0u, 4428252u);
    store<U16>(arg1, 668, U32(load<U16>(arg2, 668)));
    recordwriters432((arg1 + 672u), (arg2 + 672u));
    store<F64>(arg1, 952, load<F64>(arg2, 952));
    store<U16>(arg1, 960, U32(load<U16>(arg2, 960)));
    store<U16>(arg1, 984, U32(load<U16>(arg2, 984)));
    store<U8>(arg1, 986, U32(load<U8>(arg2, 986)));
    store<U32>((recordwriters367((arg1 + 992u), (arg2 + 992u))), 0u, 4428252u);
    store<U16>(arg1, 1620, U32(load<U16>(arg2, 1620)));
    recordwriters432((arg1 + 1624u), (arg2 + 1624u));
    store<F64>(arg1, 1904, load<F64>(arg2, 1904));
    store<U16>(arg1, 1912, U32(load<U16>(arg2, 1912)));
    store<U16>(arg1, 1936, U32(load<U16>(arg2, 1936)));
    store<U8>((arg1 + 1938u), 0u, U32(load<U8>((arg2 + 1938u), 0u)));
    store<U32>((recordwriters367((arg1 + 1944u), (arg2 + 1944u))), 0u, 4428252u);
    store<U16>(arg1, 2572, U32(load<U16>(arg2, 2572)));
    recordwriters432((arg1 + 2576u), (arg2 + 2576u));
    store<F64>(arg1, 2856, load<F64>(arg2, 2856));
    store<U16>(arg1, 2864, U32(load<U16>(arg2, 2864)));
    store<U16>(arg1, 2888, U32(load<U16>(arg2, 2888)));
    store<U8>((arg1 + 2890u), 0u, U32(load<U8>((arg2 + 2890u), 0u)));
    store<U32>((recordwriters367((arg1 + 2896u), (arg2 + 2896u))), 0u, 4428252u);
    store<U16>(arg1, 3524, U32(load<U16>(arg2, 3524)));
    recordwriters432((arg1 + 3528u), (arg2 + 3528u));
    store<F64>(arg1, 3808, load<F64>(arg2, 3808));
    store<U16>(arg1, 3816, U32(load<U16>(arg2, 3816)));
    store<U16>(arg1, 3840, U32(load<U16>(arg2, 3840)));
    store<U8>((arg1 + 3842u), 0u, U32(load<U8>((arg2 + 3842u), 0u)));
    store<U32>((recordwriters367((arg1 + 3848u), (arg2 + 3848u))), 0u, 4428252u);
    store<U16>(arg1, 4476, U32(load<U16>(arg2, 4476)));
    recordwriters432((arg1 + 4480u), (arg2 + 4480u));
    store<F64>(arg1, 4760, load<F64>(arg2, 4760));
    store<U16>(arg1, 4768, U32(load<U16>(arg2, 4768)));
    store<U16>(arg1, 4792, U32(load<U16>(arg2, 4792)));
    store<U8>((arg1 + 4794u), 0u, U32(load<U8>((arg2 + 4794u), 0u)));
    store<U32>((recordwriters367((arg1 + 4800u), (arg2 + 4800u))), 0u, 4428252u);
    store<U16>(arg1, 5428, U32(load<U16>(arg2, 5428)));
    recordwriters432((arg1 + 5432u), (arg2 + 5432u));
    store<F64>(arg1, 5712, load<F64>(arg2, 5712));
    store<U16>(arg1, 5720, U32(load<U16>(arg2, 5720)));
    store<U16>(arg1, 5744, U32(load<U16>(arg2, 5744)));
    store<U8>((arg1 + 5746u), 0u, U32(load<U8>((arg2 + 5746u), 0u)));
    store<U32>((recordwriters367((arg1 + 5752u), (arg2 + 5752u))), 0u, 4428252u);
    store<U16>(arg1, 6380, U32(load<U16>(arg2, 6380)));
    recordwriters432((arg1 + 6384u), (arg2 + 6384u));
    store<F64>(arg1, 6664, load<F64>(arg2, 6664));
    store<U16>(arg1, 6672, U32(load<U16>(arg2, 6672)));
    store<U16>(arg1, 6696, U32(load<U16>(arg2, 6696)));
    store<U8>((arg1 + 6698u), 0u, U32(load<U8>((arg2 + 6698u), 0u)));
    store<U32>((recordwriters367((arg1 + 6704u), (arg2 + 6704u))), 0u, 4428252u);
    store<U16>(arg1, 7332, U32(load<U16>(arg2, 7332)));
    recordwriters432((arg1 + 7336u), (arg2 + 7336u));
    store<F64>(arg1, 7616, load<F64>(arg2, 7616));
    store<U16>(arg1, 7624, U32(load<U16>(arg2, 7624)));
    store<U16>(arg1, 7648, U32(load<U16>(arg2, 7648)));
    store<U8>((arg1 + 7650u), 0u, U32(load<U8>((arg2 + 7650u), 0u)));
    store<U32>((recordwriters367((arg1 + 7656u), (arg2 + 7656u))), 0u, 4428252u);
    store<U16>(arg1, 8284, U32(load<U16>(arg2, 8284)));
    recordwriters432((arg1 + 8288u), (arg2 + 8288u));
    store<F64>(arg1, 8568, load<F64>(arg2, 8568));
    store<U16>(arg1, 8576, U32(load<U16>(arg2, 8576)));
    store<U16>(arg1, 8600, U32(load<U16>(arg2, 8600)));
    store<U8>((arg1 + 8602u), 0u, U32(load<U8>((arg2 + 8602u), 0u)));
    store<U32>((recordwriters367((arg1 + 8608u), (arg2 + 8608u))), 0u, 4428252u);
    store<U16>(arg1, 9236, U32(load<U16>(arg2, 9236)));
    recordwriters432((arg1 + 9240u), (arg2 + 9240u));
    store<F64>(arg1, 9520, load<F64>(arg2, 9520));
}

// 原函式 572
void recordwriters572() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 378093u);
    store<U32>(frame, 4, 63u);
    store<U32>(frame, 0, 380732u);
    recordwriters634(428047u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 573
U32 recordwriters573(F64 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, value7 = 0, value8 = 0, word0;
    U32 word1, word2;
    F64 value9 = 0, value10 = 0, value11 = 0, decimal0, decimal2;
    F64 magnitude;
    F64 rootvalue;
    F64 magnitude2;
    frame = stackptr - 16u;
    if (arg1 == 0.0) {
        if (__builtin_fabs(arg2) < 1.1920928955078125e-07) goto done6;
        store<F64>(frame, 0, ((-arg3) / arg2));
        goto done5;
    }
    value9 = arg3 / arg1;
    value10 = arg2 / (arg1 + arg1);
    if (!U32(__builtin_fabs(arg1) < 1.1920928955078125e-07)) {
        value11 = __builtin_fabs(value9);
        goto done4;
    }
    if (!U32(__builtin_fabs(value10) > 8388608.0)) {
        value11 = __builtin_fabs(value9);
        decimal0 = value11;
        if (!U32(decimal0 > 8388608.0)) goto done4;
    }
    if (__builtin_fabs(arg2) < 1.1920928955078125e-07) goto done6;
    store<F64>(frame, 0, ((-arg3) / arg2));
    goto done5;
done6:;
    store<U64>(frame, 0, 0ull);
    if (arg3 != 0.0) goto done2;
done5:;
    word0 = 1u;
    goto done3;
done4:;
    arg1 = value10 * value10;
    arg2 = __builtin_fabs(arg1);
    decimal0 = arg2;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done11;
    if (!U32(value11 < 3.4028234663852886e+38)) goto done11;
    value4 = __builtin_bit_cast(U32, F32(arg1));
    value5 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    value4 = __builtin_bit_cast(U32, F32(value9));
    value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    word0 = U32(S32(value5) < S32((value4 + 16u))) & U32(S32(value4) < S32((value5 + 16u)));
    goto done10;
done11:;
    magnitude = __builtin_fabs((arg1 - value9));
    word0 = (magnitude / (U32(arg2 < value11) ? value11 : arg2)) < 1.9073486328125e-06;
done10:;
    value4 = word0;
    if (arg1 < value9) {
        value5 = 0u;
        if (!value4) goto done2;
    }
    rootvalue = __builtin_sqrt((arg1 - value9));
    arg2 = U32(arg1 > value9) ? rootvalue : 0.0;
    arg1 = arg2 - value10;
    store<F64>(frame, 0, arg1);
    arg2 = (-arg2) - value10;
    store<F64>(frame, 8, arg2);
    arg3 = __builtin_fabs(arg2);
    word0 = 1u;
    word1 = 2u;
    value9 = __builtin_fabs(arg1);
    decimal2 = value9;
    if (!U32(decimal2 < 3.4028234663852886e+38)) goto done14;
    if (!U32(arg3 < 3.4028234663852886e+38)) goto done14;
    value4 = __builtin_bit_cast(U32, F32(arg1));
    value5 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    value4 = __builtin_bit_cast(U32, F32(arg2));
    value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    word2 = U32(S32(value5) < S32((value4 + 16u))) & U32(S32(value4) < S32((value5 + 16u)));
    goto done13;
done14:;
    magnitude2 = __builtin_fabs((arg1 - arg2));
    word2 = (magnitude2 / (U32(arg3 > value9) ? arg3 : value9)) < 1.9073486328125e-06;
done13:;
    word0 = word2 ? word0 : word1;
done3:;
    value8 = word0;
    value5 = 0u;
    do {
        arg1 = load<F64>((frame + (value7 << 3)), 0u);
        if (!U32(arg1 > -1.1920928955078125e-07)) goto done16;
        if (!U32(arg1 < 1.0000001192092896)) goto done16;
        arg1 = U32(arg1 < 1.1920928955078125e-07) ? 0.0 : (U32(arg1 > 0.9999998807907104) ? 1.0 : arg1);
        value4 = 0u;
        if (S32(value5) > 0) {
            do {
                decimal0 = (load<F64>((arg4 + (value4 << 3)), 0u)) - arg1;
                if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done16;
                ++value4;
                word0 = value4;
            } while (word0 != value5);
        }
        store<F64>((arg4 + (value5 << 3)), 0u, arg1);
        ++value5;
    done16:;
        ++value7;
        word0 = value7;
    } while (word0 != value8);
done2:;
    return value5;
}

// 原函式 587
void recordwriters587(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U64 value5 = 0, wide1;
    wide1 = (arg2 * arg5) + (arg3 * arg4);
    arg3 = arg4 >> (32ull & 63);
    arg5 = arg2 >> (32ull & 63);
    arg4 = arg4 & 4294967295ull;
    arg2 = arg2 & 4294967295ull;
    value5 = arg4 * arg2;
    arg4 = (value5 >> (32ull & 63)) + (arg4 * arg5);
    arg2 = (arg2 * arg3) + (arg4 & 4294967295ull);
    store<U64>(arg1, 8, (((wide1 + (arg3 * arg5)) + (arg4 >> (32ull & 63))) + (arg2 >> (32ull & 63))));
    store<U64>(arg1, 0, ((value5 & 4294967295ull) | (arg2 << (32ull & 63))));
}

// 原函式 589
U32 recordwriters589(F32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0, real0, real1, real2;
    F64 value9 = 0;
    if (arg1 == 0.0f) {
        value5 = arg3 > 0.0f;
        arg1 = value5 ? arg3 : (-arg3);
        real0 = arg1;
        arg2 = value5 ? (-arg2) : arg2;
        real1 = arg2;
        if (real0 >= real1) goto done2;
        if (arg2 == 0.0f) goto done2;
        if (arg1 == 0.0f) goto done2;
        arg1 = arg1 / arg2;
        if (!U32(U32(arg1 > 0.0f) | U32(arg1 < 0.0f))) goto done2;
        store<F32>(arg4, 0, arg1);
        return 1u;
    }
    value9 = F64(arg2);
    value9 = (value9 * value9) + ((F64(arg1) * -4.0) * F64(arg3));
    if (value9 < 0.0) goto done2;
    value7 = F32(__builtin_sqrt(value9));
    value8 = value7 - value7;
    real0 = value8;
    if (real0 != value8) goto done2;
    word0 = arg4;
    word1 = 0u;
    arg2 = ((U32(arg2 < 0.0f) ? (-value7) : value7) + arg2) * -0.5f;
    value8 = -arg2;
    value6 = arg2 < 0.0f;
    value7 = value6 ? value8 : arg2;
    real2 = value7;
    arg1 = value6 ? (-arg1) : arg1;
    if (real2 >= arg1) goto done4;
    word1 = 0u;
    if (arg1 == 0.0f) goto done4;
    word1 = 0u;
    if (value7 == 0.0f) goto done4;
    word1 = 0u;
    arg1 = value7 / arg1;
    if (!U32(U32(arg1 > 0.0f) | U32(arg1 < 0.0f))) goto done4;
    store<F32>(arg4, 0, arg1);
    word1 = 1u;
done4:;
    value4 = word0 + (word1 << 2);
    value6 = arg3 < 0.0f;
    arg1 = value6 ? (-arg3) : arg3;
    real0 = arg1;
    arg2 = value6 ? value8 : arg2;
    real1 = arg2;
    if (real0 >= real1) goto done5;
    if (arg1 == 0.0f) goto done5;
    if (arg2 == 0.0f) goto done5;
    arg1 = arg1 / arg2;
    if (!U32(U32(arg1 > 0.0f) | U32(arg1 < 0.0f))) goto done5;
    store<F32>(value4, 0, arg1);
    value5 = 1u;
done5:;
    value5 = value4 + (value5 << 2);
    value4 = value5 - arg4;
    if (value4 != 8u) goto done6;
    arg1 = load<F32>(arg4, 0);
    real0 = arg1;
    arg2 = load<F32>(arg4, 4);
    real1 = arg2;
    if (real0 > real1) {
        store<F32>(arg4, 4, arg1);
        store<F32>(arg4, 0, arg2);
        value4 = 8u;
        goto done6;
    }
    if (arg1 != arg2) {
        value4 = 8u;
        goto done6;
    }
    value4 = (value5 - arg4) - 4u;
done6:;
    value4 = U32(S32(value4) >> (2 & 31));
done2:;
    return value4;
}

// 原函式 593
void recordwriters593() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 4, 68u);
    store<U32>(frame, 0, 380732u);
    recordwriters634(427972u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 596
void recordwriters596(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0, word0;
    U32 word1;
    U64 value9 = 0, wide0;
    frame = stackptr - 48u;
    if (arg2 == arg3) {
        word0 = 0u;
        goto done9;
    }
    word0 = U32(load<U8>(arg2, 0)) == 45u;
done9:;
    value8 = word0;
    value4 = word0 + arg2;
    if (value4 == arg3) goto done8;
    value5 = value4;
    do {
        if (U32(load<U8>(value5, 0)) != 48u) goto done10;
        ++value5;
        word0 = value5;
    } while (word0 != arg3);
    value5 = arg3;
done10:;
    if (arg3 == value5) goto done8;
    if (!(((U32(load<U8>(value5, 0)) - 48u) & 255u) < 10u)) {
        arg3 = value5;
    done8:;
        if (arg3 != value4) goto done6;
        store<U32>(arg1, 4, 28u);
        store<U32>(arg1, 0, arg2);
        return;
    }
    arg2 = 10u;
    do {
        value4 = U32(load<U8>(value5, 0)) - 48u;
        if ((value4 & 255u) >= 10u) {
            value4 = load<U32>((frame + (arg2 << 2)), 0u);
            goto done13;
        }
        --arg2;
        store<U32>((frame + (arg2 << 2)), 0u, value4);
        ++value5;
        word0 = value5;
        if (word0 == arg3) goto done13;
    } while (arg2);
done13:;
    if (S32(arg2) > 7) goto done15;
    value6 = arg2 + 1u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 10u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 2u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 100u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 3u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 1000u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 4u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 10000u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 5u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 100000u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 6u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 1000000u) + value4;
    if (value6 == 8u) goto done15;
    value6 = arg2 + 7u;
    value4 = ((load<U32>((frame + (value6 << 2)), 0u)) * 10000000u) + value4;
    if (value6 == 8u) goto done15;
    value4 = ((load<U32>(((arg2 << 2) + frame), 32u)) * 100000000u) + value4;
done15:;
    wide0 = load<U32>(frame, 36);
    value9 = wide0 * U64(load<U32>((((0u - arg2) << 2) + 4610164u), 0u));
    arg2 = U32(value9);
    value5 = value5 - U32((U32((value9 >> (32ull & 63)))) != 0u);
    word1 = value5;
    if (arg3 != word1) {
        if (U32(arg2 <= (value4 ^ 4294967295u)) & U32(((U32(load<U8>(value5, 0)) - 48u) & 255u) >= 10u)) goto done16;
        do {
            if (((U32(load<U8>(value5, 0)) - 48u) & 255u) > 9u) {
                arg3 = value5;
                goto done3;
            }
            ++value5;
            word0 = value5;
        } while (word0 != arg3);
        goto done3;
    }
    if (arg2 > (value4 ^ 4294967295u)) goto done3;
done16:;
    arg2 = arg2 + value4;
    if (value8) {
        if (arg2 > 2147483648u) goto done20;
        arg3 = value5;
        goto done4;
    }
    if (S32(arg2) < 0) goto done20;
    arg3 = value5;
    goto done5;
done20:;
    store<U32>(arg1, 4, 68u);
    store<U32>(arg1, 0, value5);
    return;
done6:;
    arg2 = 0u;
    if (value8) goto done4;
done5:;
    store<U32>(arg4, 0, arg2);
    goto done2;
done4:;
    store<U32>(arg4, 0, (0u - arg2));
    goto done2;
done3:;
    store<U32>(arg1, 4, 68u);
    store<U32>(arg1, 0, arg3);
    return;
done2:;
    store<U32>(arg1, 4, 0u);
    store<U32>(arg1, 0, arg3);
}

// 原函式 597
void recordwriters597(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0;
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value3 = load<U32>(arg1, 8);
        value2 = value3 + 1u;
        value4 = value3 + 2u;
        if (value4 > value6) goto done2;
        store<U32>(arg1, 8, value4);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value4;
            goto done2;
        }
        if (value4 != value6) goto done3;
        value2 = value4;
        goto done2;
    }
    value2 = load<U32>(arg1, 8);
    value4 = value2 + 1u;
    if (value4 > value6) goto done2;
    store<U32>(arg1, 8, value4);
    value3 = load<S8>((value2 + value7), 0u);
    value5 = value3 & 127u;
    if (S32(value3) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value4;
        goto done8;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u));
done8:;
    value5 = ((value3 & 127u) << 7) | value5;
    if (S32(S8(value3)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done10;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done10:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done14;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done14:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    value5 = (U32(load<U8>((value3 + value7), 0u)) << 28) | value5;
    goto done2;
done3:;
    value2 = value3 + 3u;
    if (value6 < value2) {
        value2 = value4;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value8 = U32(load<U8>((value4 + value7), 0u));
done19:;
    value5 = ((value8 & 127u) << 7) | value5;
    if (S32(S8(value8)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value3 = 0u;
    value4 = value2 + 1u;
    if (value6 < value4) {
        value4 = value2;
        goto done21;
    }
    store<U32>(arg1, 8, value4);
    value3 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value3 & 127u) << 14) | value5;
    if (S32(S8(value3)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = 0u;
    value3 = value4 + 1u;
    if (value6 < value3) {
        value3 = value4;
        goto done25;
    }
    store<U32>(arg1, 8, value3);
    value2 = U32(load<U8>((value4 + value7), 0u));
done25:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value4 = 0u;
    value2 = value3 + 1u;
    if (value6 < value2) {
        value2 = value3;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u)) << 28;
done29:;
    value5 = value4 | value5;
done2:;
    word0 = arg1;
    arg1 = value6 - value2;
    arg1 = U32(arg1 < value5) ? arg1 : value5;
    store<U32>(word0, 8, (arg1 + value2));
    if (!arg1) {
        store<U8>(arg2, 0, 0u);
        return;
    }
    store<U8>(arg2, 0, (U32(load<U8>((value2 + value7), 0u)) & 1u));
}

// 原函式 599
U32 recordwriters599(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, word0, word3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg5);
    arg3 = recordwriters713((frame + 8u), arg3);
    word3 = load<U32>(frame, 12);
    arg2 = buffers736(arg1, arg2, arg4, word3);
    arg1 = load<U32>(arg3, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 600
void recordwriters600(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0, word1;
    value4 = textview{arg1}.size();
    if (S32((arg3 - arg2)) < 5) goto done2;
    if (!value4) goto done2;
    recordwriters1117(arg2, arg3);
    word0 = load<U32>(arg1, 4);
    value4 = load<U8>(arg1, 11);
    word1 = load<U32>(arg1, 0);
    arg1 = ((value4 & 128u) >> 7) ? word1 : arg1;
    value6 = (((value4 & 128u) >> 7) ? word0 : value4) + arg1;
    arg3 = arg3 - 4u;
repeat4:;
    value4 = load<S8>(arg1, 0);
    value5 = value4 - 127u;
    if (!(arg2 >= arg3)) {
        if ((value5 & 255u) >= 130u) {
            if (load<U32>(arg2, 0) != value4) goto done3;
        }
        arg2 = arg2 + 4u;
        arg1 = U32(arg1 + U32(S32((value6 - arg1)) > 1));
        goto repeat4;
    }
    if ((value5 & 255u) < 130u) goto done2;
    if ((load<U32>(arg3, 0) - 1u) < value4) goto done2;
done3:;
    store<U32>(arg4, 0, 4u);
done2:;
}

// 原函式 613
void recordwriters613(U32 arg1, U64 arg2, U64 arg3, U32 arg4) {
    U64 value4 = 0;
    if (arg4 & 64u) {
        arg3 = arg2 << ((U64((arg4 + 4294967232u))) & 63);
        arg2 = 0ull;
        goto done2;
    }
    if (!arg4) goto done2;
    value4 = U64(arg4);
    arg3 = (arg3 << (value4 & 63)) | (arg2 >> ((U64((64u - arg4))) & 63));
    arg2 = arg2 << (value4 & 63);
done2:;
    store<U64>(arg1, 0, arg2);
    store<U64>(arg1, 8, arg3);
}

// 原函式 620
F64 recordwriters620(U32 arg1, F64 arg2, F64 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, decimal0, decimal1;
    U32 value14 = 0, value15 = 0, word0, word2;
    F32 value16 = 0, value17 = 0, value18 = 0, real1;
    value4 = load<F64>(arg1, 0);
    decimal0 = value4;
    value10 = load<F64>(arg1, 16);
    if (decimal0 != value10) goto done3;
    value17 = F32(arg2);
    word0 = __builtin_fabsf(value17) <= 1.1920928955078125e-07f;
    value16 = F32(value4);
    real1 = value16;
    if (word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f)) goto done3;
    value11 = -1.0;
    value14 = __builtin_bit_cast(U32, value17);
    value15 = U32(S32(value14) < 0) ? (0u - (value14 & 2147483647u)) : value14;
    word0 = value15;
    value14 = __builtin_bit_cast(U32, value16);
    value14 = U32(S32(value14) < 0) ? (0u - (value14 & 2147483647u)) : value14;
    if (S32(word0) >= S32((value14 + 2u))) goto done2;
    if (S32(value14) >= S32((value15 + 2u))) goto done2;
done3:;
    value6 = load<F64>(arg1, 8);
    decimal0 = value6;
    value12 = load<F64>(arg1, 24);
    if (decimal0 != value12) goto done4;
    value17 = F32(arg3);
    word0 = __builtin_fabsf(value17) <= 1.1920928955078125e-07f;
    value16 = F32(value6);
    real1 = value16;
    if (word0 & U32(__builtin_fabsf(real1) <= 1.1920928955078125e-07f)) goto done4;
    value11 = -1.0;
    arg1 = __builtin_bit_cast(U32, value17);
    value14 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    word0 = value14;
    arg1 = __builtin_bit_cast(U32, value16);
    arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
    if (S32(word0) >= S32((arg1 + 2u))) goto done2;
    if (S32(arg1) >= S32((value14 + 2u))) goto done2;
done4:;
    value11 = -1.0;
    value7 = value10 - value4;
    value9 = value12 - value6;
    value5 = (value7 * (arg2 - value4)) + (value9 * (arg3 - value6));
    decimal0 = 0.0 - value5;
    value8 = (value7 * value7) + (value9 * value9);
    if (!U32((decimal0 * (value8 - value5)) <= 0.0)) goto done2;
    value13 = value6;
    decimal0 = value4;
    value5 = U32(value8 != 0.0) ? (value5 / value8) : 0.0;
    if (value5 == 0.0) goto done5;
    value13 = value12;
    decimal0 = value10;
    if (value5 == 1.0) goto done5;
    value8 = 1.0 - value5;
    value13 = (value8 * value6) + (value5 * value12);
    decimal0 = (value8 * value4) + (value10 * value5);
done5:;
    value8 = decimal0;
    value9 = __builtin_fabs(value9);
    value7 = __builtin_fabs(value7);
    value7 = (U32(value7 < value9) ? value9 : value7) * 0.001;
    value6 = __builtin_fabs(value6);
    value4 = __builtin_fabs(value4);
    decimal1 = (1.0 - value5) * (U32(value4 < value6) ? value6 : value4);
    value4 = __builtin_fabs(value12);
    value6 = __builtin_fabs(value10);
    value4 = decimal1 + (value5 * (U32(value4 > value6) ? value4 : value6));
    value4 = U32(value4 < value7) ? value7 : value4;
    value16 = F32(value4);
    arg2 = value8 - arg2;
    decimal1 = arg2 * arg2;
    arg2 = value13 - arg3;
    value17 = F32(((__builtin_sqrt((decimal1 + (arg2 * arg2)))) + value4));
    value18 = (value16 - value16) * value17;
    if (value18 != value18) goto done2;
    word0 = __builtin_fabsf(value16) <= 9.5367431640625e-07f;
    if (!U32(word0 & U32(__builtin_fabsf(value17) <= 9.5367431640625e-07f))) {
        arg1 = __builtin_bit_cast(U32, value16);
        value14 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        word0 = value14;
        arg1 = __builtin_bit_cast(U32, value17);
        arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        if (S32(word0) >= S32((arg1 + 16u))) goto done2;
        if (S32(arg1) >= S32((value14 + 16u))) goto done2;
    }
    if (arg4) {
        store<U8>(arg4, 0, U32(value16 != value17));
    }
    word2 = value5 < 8.881784197001252e-16;
    value11 = word2 ? 0.0 : (U32(value5 > 0.9999999999999991) ? 1.0 : value5);
done2:;
    return value11;
}

// 原函式 621
F64 recordwriters621(F64 arg1, F64 arg2, F64 arg3) {
    U64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U64 value9 = 0, wide0, wide1;
    U32 frame = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, word0, word1, word2;
    F64 decimal1, decimal0, decimal2;
    frame = clientmem::pushframe(32);
    value14 = frame + 16u;
    recordwriters1306(value14, arg1);
    value15 = load<U32>(frame, 28);
    value5 = load<U64>(frame, 16);
    value12 = load<U32>(frame, 24);
    recordwriters1306(value14, arg2);
    value16 = load<U32>(frame, 28);
    value13 = load<U32>(frame, 24);
    value4 = load<U64>(frame, 16);
    recordwriters1306(value14, arg3);
    decimal0 = (arg1 * arg2) + arg3;
    if (!U32(U32(S32(value13) < 971) & U32(S32(value12) <= 970))) goto done2;
    value11 = load<U32>(frame, 24);
    word0 = value11;
    if (S32(word0) >= 971) {
        decimal0 = U32(value11 == 971u) ? arg3 : ((arg1 * arg2) + arg3);
        goto done2;
    }
    value14 = load<U32>(frame, 28);
    value3 = load<U64>(frame, 16);
    value6 = value4 >> (32ull & 63);
    value7 = value5 & 4294967295ull;
    value4 = value4 & 4294967295ull;
    value5 = value5 >> (32ull & 63);
    value8 = (value6 * value7) + (value4 * value5);
    value9 = value8 << (32ull & 63);
    value4 = value9 + (value4 * value7);
    store<U64>(frame, 8, value4);
    store<U64>(frame, 16, U64(U64(U64(U32(value4 < value9))) + ((value5 * value6) + (value8 >> (32ull & 63)))));
    value12 = value12 + value13;
    value13 = value11 - value12;
    if (S32(value13) > 0) {
        if (value13 <= 63u) {
            value5 = value3 << (U64(value13) & 63);
            value3 = value3 >> ((U64((64u - value13))) & 63);
            goto done4;
        }
        value12 = value11 + 4294967232u;
        value11 = value13 + 4294967232u;
        word0 = value11;
        if (!word0) {
            value5 = 0ull;
            goto done4;
        }
        if (value13 <= 127u) {
            value4 = load<U64>(frame, 16);
            value6 = U64(value11);
            store<U64>(frame, 16, (value4 >> (value6 & 63)));
            value5 = 0ull;
            wide1 = value4;
            value4 = U64((128u - value13));
            wide1 = wide1 << (value4 & 63);
            value7 = load<U64>(frame, 8);
            store<U64>(frame, 8, U64((wide1 | (value7 >> (value6 & 63))) | U64(U64(U32((value7 << (value4 & 63)) != 0ull)))));
            goto done4;
        }
        value5 = 0ull;
        store<U64>(frame, 16, 0ull);
        store<U64>(frame, 8, 1ull);
        goto done4;
    }
    if (value11 == value12) {
        value12 = value11;
        value5 = value3;
        goto done10;
    }
    value5 = 1ull;
    if (!(S32(value13) >= (-63))) {
    done10:;
        value3 = 0ull;
        goto done4;
    }
    value5 = value3 >> ((U64((0u - value13))) & 63);
    value4 = value3 << ((U64((value13 + 64u))) & 63);
    value3 = 0ull;
    value5 = U64(value5 | U64(U64(U32(value4 != 0ull))));
done4:;
    value6 = load<U64>(frame, 8);
    wide0 = 0ull;
    value11 = value15 ^ value16;
    word2 = value11;
    if (value14 == word2) {
        value4 = value5 + value6;
        value3 = U64(U64(U32(value4 < value6))) + (load<U64>(frame, 16) + value3);
        store<U64>(frame, 16, value3);
        goto done14;
    }
    value4 = value6 - value5;
    value3 = (load<U64>(frame, 16) - value3) - U64(U64(U32(value5 > value6)));
    if (S64(value3) >= S64(0ull)) {
        word1 = value11;
        goto done16;
    }
    value4 = 0ull - value4;
    value3 = U64(U64(U32(value5 != value6) ? 18446744073709551615ull : 0ull) - value3);
    word1 = !value11;
done16:;
    value14 = word1;
    if (value3) {
    done14:;
        value12 = value12 + 64u;
        wide1 = value3;
        value3 = __builtin_clzg(value3, 64);
        value11 = U32(value3) - 1u;
        value5 = U64(value11);
        wide1 = ((wide1 << (value5 & 63)) | (value4 >> ((65ull - value3) & 63))) | U64(U64(U32((value4 << (value5 & 63)) != 0ull)));
        goto done12;
    }
    if (!U32(!value4)) {
        value11 = U32(U64(__builtin_clzg(value4, 64)));
        if (value11) goto done17;
        value11 = 4294967295u;
        wide1 = (value4 & 1ull) | (value4 >> (1ull & 63));
        goto done12;
    }
    decimal0 = ((arg1 * arg2) + arg3); goto done2;
done17:;
    --value11;
    wide1 = value4 << (U64(value11) & 63);
done12:;
    value3 = wide1;
    arg3 = F64(S64((value14 ? (wide0 - wide1) : value3)));
    value12 = value12 - value11;
    if (S32(value12) > (-1085)) goto done19;
    if (value12 == 4294966211u) {
        decimal1 = (-9.223372036854776e+18);
        decimal2 = 9.223372036854776e+18;
        arg1 = value14 ? decimal1 : decimal2;
        decimal1 = arg1;
        if (arg3 != decimal1) {
            if (!(value3 & 2047ull)) goto done19;
            value3 = ((value3 & 1ull) | (value3 >> (1ull & 63))) | 4611686018427387904ull;
            arg2 = F64(S64((value14 ? (0ull - value3) : value3)));
            arg1 = (arg2 + arg2) - arg1;
            arg2 = arg1 * 1.8928834978668395e-270;
            arg3 = ((arg2 * arg2) * (arg1 - arg1)) + arg1;
            goto done19;
        }
        decimal0 = F64((F32((arg3 * 1.2744734909236908e-57))));
        decimal0 = decimal0 * 1.8928834978668395e-270;
        goto done2;
    }
    value3 = (value3 & 18446744073709550592ull) | U64(U64(U64(U32((value3 & 1023ull) != 0ull))) << (10ull & 63));
    arg3 = F64(S64((value14 ? (0ull - value3) : value3)));
done19:;
    decimal0 = values799(arg3, value12);
done2:;
    arg1 = decimal0;
    clientmem::popframe(frame, 32);
    return arg1;
}

// 原函式 623
void probehashslot(U32 result, U32 control, U32 mask, U32 hash) {
    U64 bits = 0, found;
    U32 step = 0;
    hash = (hash >> 7) & mask;
    bits = load<U64>((control + hash), 0u);
    bits = bits & (~bits << 7) & flatset::highs;
    if (!bits) {
        do {
            step = step + 8u;
            hash = (step + hash) & mask;
            bits = load<U64>((control + hash), 0u);
            bits = bits & (~bits << 7) & flatset::highs;
            found = bits;
        } while (!found);
    }
    store<U32>(result, 4, step);
    store<U32>(result, 0, (((flatset::firstlane(bits)) + hash) & mask));
}

// 原函式 634
void recordwriters634(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    word0 = values976(4612208u, arg1, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 644
U32 recordwriters644(U32 input) {
    store<U32>(input, 0, 443412u);
    owners424((input + 4u));
    store<U32>(input, 439, 0u);
    store<U32>(input, 436, 0u);
    store<U32>(input, 576, 0u);
    store<U64>(input, 568, 0ull);
    store<U32>(input, 520, 0u);
    store<U64>(input, 512, 0ull);
    store<U32>(input, 464, 0u);
    store<U64>(input, 456, 0ull);
    store<U32>(input, 448, 4294967295u);
    store<U8>(input, 445, 0u);
    store<U16>(input, 443, 257u);
    store<U8>(input, 664, 0u);
    store<U8>(input, 656, 0u);
    store<U32>(input, 652, 3212836864u);
    store<U64>(input, 644, 13799029259355815936ull);
    store<U64>(input, 636, 4715268810949525504ull);
    store<U8>(input, 632, 0u);
    store<U64>(input, 624, 0ull);
    store<U32>(input, 0, 4428312u);
    store<U64>(input, 712, 0ull);
    store<U64>(input, 704, 0ull);
    store<U64>(input, 696, 0ull);
    store<U64>(input, 688, 0ull);
    store<U64>(input, 680, 0ull);
    store<U64>(input, 672, 0ull);
    store<U64>(input, 720, 4575657222473777152ull);
    store<U64>(input, 728, 0ull);
    store<U8>(input, 736, 1u);
    store<U64>(input, 740, 0ull);
    store<U64>(input, 748, 0ull);
    store<U8>(input, 776, 0u);
    store<U32>(input, 756, 1065353216u);
    store<U64>(input, 760, 0ull);
    store<U8>(input, 768, 0u);
    store<U32>(input, 784, 443412u);
    owners424((input + 788u));
    store<U32>((input + 1223u), 0u, 0u);
    store<U32>((input + 1220u), 0u, 0u);
    store<U32>((input + 1408u), 0u, 0u);
    store<U32>((input + 1360u), 0u, 0u);
    store<U64>((input + 1352u), 0u, 0ull);
    store<U32>((input + 1304u), 0u, 0u);
    store<U64>((input + 1296u), 0u, 0ull);
    store<U32>((input + 1248u), 0u, 0u);
    store<U64>((input + 1240u), 0u, 0ull);
    store<U32>((input + 1232u), 0u, 4294967295u);
    store<U8>((input + 1229u), 0u, 0u);
    store<U16>((input + 1227u), 0u, 257u);
    store<U32>(input, 1440, 443412u);
    store<U64>(input, 1432, 0ull);
    store<U8>((input + 1424u), 0u, 0u);
    store<U8>(input, 1416, 0u);
    store<U16>((input + 1412u), 0u, 256u);
    store<U32>(input, 784, 4428252u);
    owners424((input + 1444u));
    store<U32>((input + 1879u), 0u, 0u);
    store<U32>((input + 1876u), 0u, 0u);
    store<U32>((input + 2064u), 0u, 0u);
    store<U32>((input + 2016u), 0u, 0u);
    store<U64>((input + 2008u), 0u, 0ull);
    store<U32>((input + 1960u), 0u, 0u);
    store<U64>((input + 1952u), 0u, 0ull);
    store<U32>((input + 1904u), 0u, 0u);
    store<U64>((input + 1896u), 0u, 0ull);
    store<U32>((input + 1888u), 0u, 4294967295u);
    store<U8>((input + 1885u), 0u, 0u);
    store<U16>((input + 1883u), 0u, 257u);
    store<U8>((input + 2080u), 0u, 0u);
    store<U8>(input, 2072, 0u);
    store<U16>((input + 2068u), 0u, 256u);
    store<U32>(input, 1440, 4428252u);
    store<U8>((input + 2096u), 0u, 0u);
    store<U64>(input, 2088, 0ull);
    store<U8>(input, 445, 1u);
    return input;
}

// 原函式 647
U32 recordwriters647(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, value4 = 0;
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>((recordwriters367((arg1 + 8u), (arg2 + 8u))), 0u, 4428252u);
    store<U16>(arg1, 636, U32(load<U16>(arg2, 636)));
    store<U64>(arg1, 656, load<U64>(arg2, 656));
    store<U64>(arg1, 648, load<U64>(arg2, 648));
    store<U64>(arg1, 640, load<U64>(arg2, 640));
    store<U8>(arg1, 684, U32(load<U8>(arg3, 16)));
    store<U64>(arg1, 676, load<U64>(arg3, 8));
    store<U64>(arg1, 668, load<U64>(arg3, 0));
    store<U32>(arg1, 696, load<U32>(arg3, 28));
    store<U64>(arg1, 688, load<U64>(arg3, 20));
    store<U32>(arg3, 28, 0u);
    store<U64>(arg3, 20, 0ull);
    value3 = load<U64>(arg3, 40);
    value4 = load<U64>(arg3, 32);
    store<U32>(arg1, 724, 1u);
    store<U8>(arg1, 728, 0u);
    store<U8>(arg1, 872, 0u);
    store<U64>(arg1, 708, value3);
    store<U64>(arg1, 700, value4);
    return arg1;
}

// 原函式 652
void recordwriters652(U32 arg1, U64 arg2, U64 arg3, U64 arg4, U64 arg5) {
    U64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, wide0, wide1;
    U32 value9 = 0, frame = 0, value11 = 0, value12 = 0, word0;
    frame = clientmem::pushframe(112);
    value5 = arg5 & 9223372036854775807ull;
    value9 = !arg2;
    value6 = arg3 & 9223372036854775807ull;
    if (!U32(U32(!value6) ? value9 : U32((value6 - 9223090561878065152ull) < 9223653511831486464ull))) {
        value8 = value5 - 9223090561878065152ull;
        word0 = U32(value8 == 9223653511831486464ull) ? U32(arg4 != 0ull) : U32(value8 > 9223653511831486464ull);
        if (word0) goto done3;
    }
    if (!U32(U32(value6 == 9223090561878065152ull) ? value9 : U32(value6 < 9223090561878065152ull))) {
        arg5 = arg3 | 140737488355328ull;
        arg4 = arg2;
        goto done2;
    }
    if (!U32(U32(value5 == 9223090561878065152ull) ? U32(!arg4) : U32(value5 < 9223090561878065152ull))) {
        arg5 = arg5 | 140737488355328ull;
        goto done2;
    }
    if (!(arg2 | (value6 ^ 9223090561878065152ull))) {
        value9 = !((arg2 ^ arg4) | ((arg3 ^ arg5) ^ 9223372036854775808ull));
        arg5 = value9 ? 9223231299366420480ull : arg3;
        arg4 = value9 ? 0ull : arg2;
        goto done2;
    }
    if (!(arg4 | (value5 ^ 9223090561878065152ull))) goto done2;
    if (!(arg2 | value6)) {
        if ((arg4 | value5) != 0ull) goto done2;
        arg4 = arg2 & arg4;
        arg5 = arg3 & arg5;
        goto done2;
    }
    if (!U32(!(arg4 | value5))) goto done3;
    arg4 = arg2;
    arg5 = arg3;
    goto done2;
done3:;
    value12 = U32(value5 == value6) ? U32(arg2 < arg4) : U32(value5 > value6);
    value5 = value12 ? arg4 : arg2;
    value8 = value12 ? arg5 : arg3;
    value6 = value8 & 281474976710655ull;
    value7 = value12 ? arg3 : arg5;
    value11 = (U32((value7 >> (48ull & 63)))) & 32767u;
    value9 = (U32((value8 >> (48ull & 63)))) & 32767u;
    word0 = value9;
    if (!word0) {
        value9 = !value6;
        value9 = U32((U64(__builtin_clzg((value9 ? value5 : value6), 64)) + (U64((value9 << 6)))));
        recordwriters613((frame + 96u), value5, value6, (value9 - 15u));
        value6 = load<U64>(frame, 104);
        value5 = load<U64>(frame, 96);
        value9 = 16u - value9;
    }
    arg4 = value12 ? arg2 : arg4;
    arg5 = value7 & 281474976710655ull;
    if (!value11) {
        value11 = !arg5;
        value11 = U32((U64(__builtin_clzg((value11 ? arg4 : arg5), 64)) + (U64((value11 << 6)))));
        recordwriters613((frame + 80u), arg4, arg5, (value11 - 15u));
        value11 = 16u - value11;
        arg5 = load<U64>(frame, 88);
        arg4 = load<U64>(frame, 80);
    }
    arg3 = ((arg5 << (3ull & 63)) | (arg4 >> (61ull & 63))) | 2251799813685248ull;
    arg5 = (value6 << (3ull & 63)) | (value5 >> (61ull & 63));
    arg2 = arg4 << (3ull & 63);
    arg4 = value7 ^ value8;
    if (value9 == value11) goto done11;
    value11 = value9 - value11;
    if (value11 > 127u) {
        arg3 = 0ull;
        arg2 = 1ull;
        goto done11;
    }
    recordwriters613((frame + 64u), arg2, arg3, (128u - value11));
    recordwriters907((frame + 48u), arg2, arg3, value11);
    wide0 = load<U64>(frame, 48);
    wide1 = load<U64>(frame, 64);
    arg2 = U64(wide0 | U64(U64(U32((wide1 | load<U64>(frame, 72)) != 0ull))));
    arg3 = load<U64>(frame, 56);
done11:;
    value7 = arg5 | 2251799813685248ull;
    value6 = value5 << (3ull & 63);
    if (S64(arg4) < S64(0ull)) {
        arg4 = 0ull;
        arg5 = 0ull;
        if (!((arg2 ^ value6) | (arg3 ^ value7))) goto done2;
        value5 = value6 - arg2;
        arg5 = (value7 - arg3) - U64(U64(U32(arg2 > value6)));
        wide0 = arg5;
        if (wide0 > 2251799813685247ull) goto done13;
        value11 = !arg5;
        value11 = (U32((U64(__builtin_clzg((value11 ? value5 : arg5), 64)) + (U64((value11 << 6)))))) - 12u;
        recordwriters613((frame + 32u), value5, arg5, value11);
        value9 = value9 - value11;
        arg5 = load<U64>(frame, 40);
        value5 = load<U64>(frame, 32);
        goto done13;
    }
    value5 = arg2 + value6;
    arg5 = U64(U64(U32(value5 < arg2))) + (arg3 + value7);
    wide0 = arg5;
    if (!(wide0 & 4503599627370496ull)) goto done13;
    value5 = (value5 & 1ull) | ((arg5 << (63ull & 63)) | (value5 >> (1ull & 63)));
    ++value9;
    arg5 = arg5 >> (1ull & 63);
done13:;
    arg2 = value8 & 9223372036854775808ull;
    if (S32(value9) >= 32767) {
        arg5 = arg2 | 9223090561878065152ull;
        arg4 = 0ull;
        goto done2;
    }
    value11 = 0u;
    if (S32(value9) > 0) {
        value11 = value9;
        goto done16;
    }
    recordwriters613((frame + 16u), value5, arg5, (value9 + 127u));
    recordwriters907(frame, value5, arg5, (1u - value9));
    wide0 = load<U64>(frame, 0);
    wide1 = load<U64>(frame, 16);
    value5 = U64(wide0 | U64(U64(U32((wide1 | load<U64>(frame, 24)) != 0ull))));
    arg5 = load<U64>(frame, 8);
done16:;
    arg3 = (arg5 << (61ull & 63)) | (value5 >> (3ull & 63));
    value9 = U32(value5) & 7u;
    arg4 = arg3 + U64(U64(U32(value9 > 4u)));
    arg5 = U64(U64(U32(arg4 < arg3))) + ((((arg5 >> (3ull & 63)) & 281474976710655ull) | (U64(value11) << (48ull & 63))) | arg2);
    wide0 = arg5;
    if (value9 == 4u) {
        arg2 = arg4 & 1ull;
        arg4 = arg2 + arg4;
        arg5 = U64(arg5 + U64(U64(U32(arg4 < arg2))));
        goto done18;
    }
    if (!value9) goto done2;
done18:;
done2:;
    store<U64>(arg1, 0, arg4);
    store<U64>(arg1, 8, arg5);
    clientmem::popframe(frame, 112);
}

// 原函式 659
U32 recordwriters659(U32 input) {
    U32 frame = 0, word1, word3;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(input, 0);
    word3 = (U32(load<U8>(input, 11)) & 128u) >> 7;
    store<U32>(frame, 8, (word3 ? word1 : input));
    input = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 664
U32 recordwriters664(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = 1u;
    switch (input) {
        case 0: goto done2;
        case 1: goto done5;
        case 2: goto done4;
        default: goto done3;
    }
done5:;
    return (recordwriters891() ^ 1u);
done4:;
    if (recordwriters891()) goto done2;
    value1 = 0u;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    input = load<U8>(6243808u, 0);
    if (!U32(load<U8>((input ? 6243800u : 2432u), 0u))) goto done2;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done2;
    value2 = load<U32>(6241368u, 0);
    if (!load<U32>(value2, 576)) goto done8;
    word0 = load<U32>(value2, 584);
    value2 = load<U32>(word0, 0);
    if (!value2) goto done8;
    input = load<U32>(value2, 12);
    if (!input) goto done7;
    word0 = load<U32>(input, 64);
    if (!load<U8>(word0, 12)) goto done7;
    goto done2;
done8:;
    if (!U32(load<U8>((input ? 6243801u : 2433u), 0u))) goto done2;
done7:;
    return 1u;
done3:;
    value1 = 0u;
done2:;
    return value1;
}

// 原函式 666
void recordwriters666(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(1280);
    store<U16>(frame, 0, U32(load<U16>(arg2, 0)));
    store<U8>(frame, 2, U32(load<U8>(arg2, 2)));
    store<U32>(frame, 8, 443412u);
    store<U32>(frame, 4, 1088421888u);
    owners424((frame + 12u));
    store<U32>(frame, 447, 0u);
    store<U32>(frame, 444, 0u);
    store<U32>(frame, 632, 0u);
    store<U32>(frame, 584, 0u);
    store<U64>(frame, 576, 0ull);
    store<U32>(frame, 528, 0u);
    store<U64>(frame, 520, 0ull);
    store<U32>(frame, 472, 0u);
    store<U64>(frame, 464, 0ull);
    store<U32>(frame, 456, 4294967295u);
    store<U8>(frame, 453, 0u);
    store<U16>(frame, 451, 257u);
    store<U16>(frame, 636, 256u);
    store<U32>(frame, 8, 4428360u);
    store<U64>(frame, 640, load<U64>(frame, 0));
    value3 = frame + 8u;
    arg2 = recordwriters367((frame + 648u), value3);
    store<U32>(arg2, 0, 4428360u);
    value4 = frame + 1276u;
    store<U16>(value4, 0, U32(load<U16>(frame, 636)));
    store<U64>(arg1, 0, load<U64>(frame, 640));
    store<U32>((recordwriters367((arg1 + 8u), arg2)), 0u, 4428360u);
    store<U16>(arg1, 636, U32(load<U16>(value4, 0)));
    word0 = owners370(arg2);
    word0 = owners370(value3);
    clientmem::popframe(frame, 1280);
}

// 原函式 668
void recordwriters668(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0, word2;
    U64 value4 = 0, wide1;
    frame = clientmem::pushframe(16);
    word0 = arg1;
    if (!arg2) {
        wide1 = 0ull;
        goto done2;
    }
    value2 = S32(arg2) >> (31 & 31);
    value2 = (arg2 ^ value2) - value2;
    word2 = value2;
    value2 = __builtin_clzg(value2, 32);
    recordwriters613(frame, U64(word2), 0ull, (value2 + 81u));
    wide1 = (load<U64>(frame, 8) ^ 281474976710656ull) + ((U64((16414u - value2))) << (48ull & 63));
    value4 = wide1 | ((U64((arg2 & 2147483648u))) << (32ull & 63));
    wide1 = load<U64>(frame, 0);
done2:;
    store<U64>(word0, 0, wide1);
    store<U64>(arg1, 8, value4);
    clientmem::popframe(frame, 16);
}

// 原函式 674
void recordwriters674(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    U64 wide1;
    arg1 = clientmem::pushframe(16);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 0);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg1, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377210u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 679
void recordwriters679(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word5;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 real1, real2, real3, real4;
    frame = clientmem::pushframe(48);
    value3 = load<U32>(arg2, 24);
    store<U64>(frame, 16, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 8, load<U64>(value3, 8));
    store<U64>(frame, 0, load<U64>(value3, 0));
    value4 = arg1 + 4u;
    value8 = paths389(value4);
    value6 = load<F32>(arg1, 44);
    value9 = load<F32>(arg1, 48);
    value12 = load<F32>(arg2, 0);
    arg1 = load<U32>(arg2, 24);
    store<U8>(arg1, 48, 1u);
    value13 = load<F32>(arg1, 20);
    value10 = value13 * 0.0f;
    value7 = load<F32>(arg1, 4);
    value14 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value10 + ((value7 * 0.0f) + value14)));
    value15 = load<F32>(arg1, 16);
    value11 = value15 * 0.0f;
    value5 = load<F32>(arg1, 0);
    value16 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value11 + ((value5 * 0.0f) + value16)));
    real1 = value11;
    value11 = value16 * 0.0f;
    store<F32>(arg1, 0, (real1 + (value5 + value11)));
    real1 = value10;
    value10 = value14 * 0.0f;
    store<F32>(arg1, 4, (real1 + (value7 + value10)));
    word0 = arg1;
    real1 = value13;
    real2 = value7;
    real3 = value12 * 0.5f;
    real4 = value8;
    value6 = value9 * value6;
    value6 = value6 + value6;
    if (__builtin_fabsf(value6) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done2;
    }
    word5 = 2147483648u;
done2:;
    value7 = real3 - ((real4 + (F32(S32((word5 << 1))))) * 0.5f);
    store<F32>(word0, 20, (real1 + ((real2 * value7) + value10)));
    store<F32>(arg1, 16, (value15 + ((value5 * value7) + value11)));
    arg1 = load<U32>(arg2, 24);
    store<U64>(frame, 40, (load<U64>((arg1 + 16u), 0u)));
    store<U64>(frame, 32, load<U64>(arg1, 8));
    store<U64>(frame, 24, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value7 = load<F32>(arg1, 16);
    value5 = value7 * 0.0f;
    value8 = load<F32>(arg1, 0);
    value6 = load<F32>(arg1, 8);
    value9 = value6 * 0.0f;
    store<F32>(arg1, 0, (value5 + (value8 + value9)));
    real1 = value5;
    value5 = value8 * 0.0f;
    store<F32>(arg1, 8, (real1 + (value6 + value5)));
    store<F32>(arg1, 16, (value7 + (value5 + value9)));
    value7 = load<F32>(arg1, 20);
    value5 = value7 * 0.0f;
    value8 = load<F32>(arg1, 4);
    value6 = load<F32>(arg1, 12);
    value9 = value6 * 0.0f;
    store<F32>(arg1, 4, (value5 + (value8 + value9)));
    real1 = value5;
    value5 = value8 * 0.0f;
    store<F32>(arg1, 12, (real1 + (value6 + value5)));
    store<F32>(arg1, 20, (value7 + (value5 + value9)));
    paths401(value4, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 40));
    store<U64>(arg1, 8, load<U64>(frame, 32));
    store<U64>(arg1, 0, load<U64>(frame, 24));
    store<U8>(arg1, 48, 1u);
    store<U64>(value3, 16, load<U64>(frame, 16));
    store<U64>(value3, 8, load<U64>(frame, 8));
    store<U64>(value3, 0, load<U64>(frame, 0));
    store<U8>(value3, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 684
void recordwriters684(U32 arg1, U32 arg2, U64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word2;
    U64 value8 = 0, wide1;
    value5 = U32(arg3);
    value3 = value5 + 1u;
    store<U32>(arg1, 0, value3);
    value4 = (U32((arg3 >> (32ull & 63)))) + 8u;
    store<U32>(arg1, 4, value4);
    if (S32(load<S8>(value5, 1)) <= (-2)) {
        do {
            arg3 = load<U64>(value3, 0);
            wide1 = (((arg3 >> (7ull & 63)) & (arg3 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value6 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
            value4 = value4 + (value6 & 248u);
            value3 = value3 + (value6 >> 3);
            word0 = value3;
        } while (S32(load<S8>(word0, 0)) < (-1));
        store<U32>(arg1, 4, value4);
        store<U32>(arg1, 0, value3);
    }
    store<U32>(arg2, 8, (load<U32>(arg2, 8) - 1u));
    value3 = 254u;
    arg1 = 0u;
    value4 = load<U32>(arg2, 0);
    value6 = value5 - value4;
    value7 = value6 - 8u;
    word0 = value4 + (value7 & load<U32>(arg2, 12));
    arg3 = load<U64>(word0, 0);
    arg3 = (arg3 & ((arg3 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!arg3) goto done4;
    value8 = load<U64>(value5, 0);
    value8 = (value8 & ((value8 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value8) goto done4;
    word2 = U32(U64(__builtin_clzg(arg3, 64))) >> 3;
    arg1 = (word2 + (U32(U64(__builtin_ctzg(value8, 64))) >> 3)) < 8u;
    value3 = arg1 ? 4294967168u : 4294967294u;
done4:;
    store<U8>((value4 + value6), 0u, value3);
    word0 = load<U32>(arg2, 0);
    value5 = load<U32>(arg2, 12);
    store<U8>((word0 + ((value5 & value7) + (value5 & 7u))), 1u, value3);
    store<U32>(arg2, 20, (load<U32>(arg2, 20) + arg1));
}

// 原函式 694
void recordwriters694(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    U64 wide1;
    arg1 = clientmem::pushframe(16);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 0);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg1, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(376830u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 698
void recordwriters698(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, real0;
    U32 value19 = 0, value20 = 0;
    U64 value21 = 0;
    if (!arg3) {
        store<U64>(arg1, 0, 0ull);
        store<U64>(arg1, 8, 0ull);
        store<U8>(arg1, 16, 1u);
        return;
    }
    value20 = 1u;
    if (arg3 & 1u) {
        value19 = 4294967295u;
        value21 = load<U64>(arg2, 0);
        value3 = __builtin_bit_cast(F32, (U32((value21 >> (32ull & 63)))));
        value4 = value3;
        real0 = value4;
        value5 = __builtin_bit_cast(F32, U32(value21));
        real0 = value5;
        goto done3;
    }
    value3 = load<F32>(arg2, 12);
    value5 = load<F32>(arg2, 8);
    value4 = load<F32>(arg2, 4);
    value19 = 4294967294u;
    value20 = 2u;
    real0 = load<F32>(arg2, 0);
done3:;
    value6 = real0;
    value15 = value3 * 0.0f;
    value16 = value5 * 0.0f;
    value17 = value4 * 0.0f;
    value18 = value6 * 0.0f;
    value19 = arg3 + value19;
    if (!value19) {
        value7 = value3;
        value8 = value5;
        value9 = value4;
        value10 = value6;
        goto done5;
    }
    arg3 = arg2 + (value20 << 3);
    value10 = value6;
    value9 = value4;
    value8 = value5;
    value7 = value3;
    do {
        value11 = load<F32>(arg3, 12);
        value7 = U32(value7 < value11) ? value11 : value7;
        value12 = load<F32>(arg3, 8);
        value8 = U32(value8 < value12) ? value12 : value8;
        value13 = load<F32>(arg3, 4);
        value9 = U32(value9 < value13) ? value13 : value9;
        value14 = load<F32>(arg3, 0);
        value10 = U32(value10 < value14) ? value14 : value10;
        value3 = U32(value3 > value11) ? value11 : value3;
        value5 = U32(value5 > value12) ? value12 : value5;
        value4 = U32(value4 > value13) ? value13 : value4;
        value6 = U32(value6 > value14) ? value14 : value6;
        arg3 = arg3 + 16u;
        value15 = value15 * value11;
        value16 = value16 * value12;
        value17 = value17 * value13;
        value18 = value18 * value14;
        value19 = value19 - 2u;
    } while (value19);
done5:;
    if ((value18 * 0.0f) != 0.0f) goto done8;
    if ((value17 * 0.0f) != 0.0f) goto done8;
    if ((value16 * 0.0f) != 0.0f) goto done8;
    if ((value15 * 0.0f) != 0.0f) goto done8;
    store<F32>(arg1, 12, (U32(value7 > value9) ? value7 : value9));
    store<F32>(arg1, 8, (U32(value8 > value10) ? value8 : value10));
    store<F32>(arg1, 4, (U32(value3 < value4) ? value3 : value4));
    store<F32>(arg1, 0, (U32(value5 < value6) ? value5 : value6));
    store<U8>(arg1, 16, 1u);
    return;
done8:;
    store<U8>(arg1, 0, 0u);
    store<U8>(arg1, 16, 0u);
}

// 原函式 701
void recordwriters701(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 real0, real1, real2, real3;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 0);
    value4 = load<U32>(value2, 0) + 1u;
    store<U32>(value2, 0, value4);
    value7 = load<U32>(arg1, 4);
    value6 = value7 + (value4 * 40u);
    value2 = value6;
    word0 = value2;
    switch ((load<U32>(value5, 616) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>(value2, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value8 = load<F32>(value2, 40);
    real0 = real0 - (value8 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value8 = load<F32>(value2, 40);
    real0 = real0 - value8;
done2:;
    value15 = real0;
    value5 = value7 + (value4 * 40u);
    value9 = load<F32>((value5 + 44u), 0u);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
    value2 = load<U32>(arg1, 16);
    value11 = load<F32>(value2, 28);
    real0 = value11;
    value12 = value15 + load<F32>(value2, 44);
    real1 = value12;
    value13 = load<F32>(value6, 24);
    real3 = value13;
    if (real0 > (real1 + (U32(value8 < value13) ? value8 : real3))) goto done6;
    if ((value11 + load<F32>(value2, 36)) < value12) goto done6;
    value8 = load<F32>(value2, 32);
    real0 = value8;
    value11 = load<F32>(value6, 28);
    real1 = U32(value9 < value11) ? value9 : value11;
    value11 = load<F32>(value2, 48) + value10;
    real2 = value11;
    if (real0 > (real1 + real2)) goto done6;
    if ((value8 + load<F32>(value2, 40)) < value11) goto done6;
    value2 = load<U32>(value2, 24);
    value14 = load<F32>(value2, 20);
    value17 = value14 * 0.0f;
    value8 = load<F32>(value2, 4);
    value9 = load<F32>(value2, 12);
    value11 = value17 + ((value8 * 0.0f) + value9);
    store<F32>((value2 + 12u), 0u, value11);
    value18 = load<F32>(value2, 16);
    value19 = value18 * 0.0f;
    value12 = load<F32>(value2, 0);
    value13 = load<F32>(value2, 8);
    value16 = value19 + ((value12 * 0.0f) + value13);
    store<F32>(value2, 8, value16);
    value14 = value14 + ((value8 * value15) + (value10 * value9));
    store<F32>(value2, 20, value14);
    value10 = value18 + ((value12 * value15) + (value10 * value13));
    store<F32>(value2, 16, value10);
    value8 = value17 + (value8 + (value9 * 0.0f));
    store<F32>(value2, 4, value8);
    value9 = value19 + (value12 + (value13 * 0.0f));
    store<F32>(value2, 0, value9);
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value12 = value8 * 0.0f;
    value13 = value11 * 0.0f;
    store<F32>(value2, 20, (value14 + (value12 + value13)));
    value17 = value9 * 0.0f;
    value18 = value16 * 0.0f;
    store<F32>(value2, 16, (value10 + (value17 + value18)));
    value14 = value14 * 0.0f;
    store<F32>(value2, 12, (value14 + (value12 + value11)));
    value10 = value10 * 0.0f;
    store<F32>(value2, 8, (value10 + (value17 + value16)));
    store<F32>(value2, 4, (value14 + (value8 + value13)));
    store<F32>(value2, 0, (value10 + (value9 + value18)));
    paths401(arg2, value2);
    store<U64>(value2, 16, load<U64>(frame, 24));
    store<U64>(value2, 8, load<U64>(frame, 16));
    store<U64>(value2, 0, load<U64>(frame, 8));
    store<U8>(value2, 48, 1u);
    word0 = load<U32>(arg1, 20);
    value10 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value13 = -value15;
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value8 * value13) - (value10 * value15))));
    value16 = load<F32>(arg2, 20);
    value14 = value16 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value14 + ((value9 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value15 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value8 + (value15 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value9 * value13) - (value11 * value10))));
    store<F32>(arg2, 4, (value14 + (value9 + (value11 * 0.0f))));
    value9 = load<F32>(value5, 44);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value9 + value10));
    clientmem::popframe(frame, 32);
}

// 原函式 703
void recordwriters703(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, word0;
    U64 value24 = 0, value25 = 0, value26 = 0;
    frame = clientmem::pushframe(4672);
    store<U32>(frame, 16, 443412u);
    store<U8>(frame, 10, arg3);
    store<U16>(frame, 8, arg2);
    owners424((frame + 20u));
    store<U32>(frame, 455, 0u);
    store<U32>(frame, 452, 0u);
    store<U32>(frame, 640, 0u);
    store<U32>(frame, 592, 0u);
    store<U64>(frame, 584, 0ull);
    store<U32>(frame, 536, 0u);
    store<U64>(frame, 528, 0ull);
    store<U32>(frame, 480, 0u);
    store<U64>(frame, 472, 0ull);
    store<U32>(frame, 464, 4294967295u);
    store<U8>(frame, 461, 0u);
    store<U16>(frame, 459, 257u);
    store<U8>(frame, 676, 1u);
    store<U32>(frame, 672, 4294967295u);
    store<U8>(frame, 668, 0u);
    store<U8>(frame, 664, 0u);
    store<U8>(frame, 660, 0u);
    store<U64>(frame, 652, 3212836864ull);
    store<U16>(frame, 644, 256u);
    store<U16>(frame, 648, 257u);
    store<U32>(frame, 16, 4428252u);
    value5 = frame + 680u;
    store<U32>(value5, 0, 5989544u);
    store<U32>(frame, 688, 0u);
    arg3 = load<U32>(5989552u, 0);
    store<U32>(frame, 684, arg3);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value5);
    }
    if (arg3) {
        store<U32>(arg3, 8, value5);
    }
    arg3 = frame + 16u;
    store<U32>(5989552u, 0, value5);
    store<U8>(frame, 708, 0u);
    store<U8>(frame, 700, 0u);
    store<U8>(frame, 696, 0u);
    store<U8>(frame, 692, 0u);
    store<U8>(frame, 768, 0u);
    store<U8>(frame, 760, 0u);
    store<U8>(frame, 756, 0u);
    store<U8>(frame, 752, 0u);
    store<U32>(frame, 748, 0u);
    store<U64>(frame, 740, 4294967296ull);
    store<U64>(frame, 732, 4719772410523796111ull);
    store<U16>(frame, 728, 0u);
    store<U32>(frame, 724, 16777215u);
    store<U8>(frame, 712, 0u);
    store<U16>(frame, 772, 30770u);
    store<U8>(frame, 804, 0u);
    store<U8>(frame, 808, 0u);
    store<U8>(frame, 812, 0u);
    store<U8>(frame, 820, 0u);
    store<U32>(frame, 784, 16777215u);
    store<U16>(frame, 788, 0u);
    store<U64>(frame, 792, 4719772410523796111ull);
    store<U32>(frame, 800, 0u);
    store<U8>(frame, 723, 0u);
    store<U8>(frame, 783, 2u);
    store<U8>(frame, 774, 0u);
    store<U8>(frame, 835, 0u);
    store<U8>(frame, 888, 0u);
    store<U32>(frame, 884, 0u);
    store<U64>(frame, 844, 4719772410523796111ull);
    store<U16>(frame, 840, 0u);
    store<U32>(frame, 836, 16777215u);
    store<U8>(frame, 824, 0u);
    store<U64>(frame, 864, 0ull);
    store<U64>(frame, 872, 0ull);
    store<U8>(frame, 880, 0u);
    store<U64>(frame, 892, 0ull);
    store<U64>(frame, 900, 0ull);
    store<U64>(frame, 908, 0ull);
    store<U64>(frame, 913, 0ull);
    store<U64>(frame, 852, 0ull);
    store<U16>(frame, 860, 0u);
    if (U32(load<U8>(frame, 656)) == (arg2 & 255u)) {
        if (U32(load<U8>(frame, 657)) == ((arg2 & 65280u) >> 8)) goto done4;
    }
    store<U8>(frame, 676, 1u);
    store<U16>(frame, 656, arg2);
    store<U32>(frame, 652, 3212836864u);
done4:;
    store<U64>(frame, 928, 4607182418800017408ull);
    store<U8>(frame, 676, 1u);
    store<U32>(frame, 652, 1114636288u);
    store<U8>(frame, 3738, U32(load<U8>(frame, 10)));
    store<U16>(frame, 3736, U32(load<U16>(frame, 8)));
    value12 = recordwriters367((frame + 3744u), arg3);
    store<U32>(value12, 0, 4428252u);
    store<U16>((frame + 4372u), 0u, U32(load<U16>(frame, 644)));
    value7 = load<U32>(frame, 672);
    value24 = load<U64>(frame, 664);
    value25 = load<U64>(frame, 656);
    value26 = load<U64>(frame, 648);
    arg3 = load<U32>(frame, 684);
    store<U32>((frame + 4412u), 0u, arg3);
    value6 = load<U32>(frame, 688);
    store<U32>((frame + 4416u), 0u, value6);
    value8 = frame + 4408u;
    value4 = load<U32>(frame, 680);
    store<U32>(value8, 0, value4);
    store<U8>((frame + 4404u), 0u, U32(load<U8>(frame, 676)));
    store<U64>((frame + 4384u), 0u, value25);
    store<U64>((frame + 4392u), 0u, value24);
    store<U32>((frame + 4400u), 0u, value7);
    store<U64>(frame, 4376, value26);
    if (value6) {
        store<U32>(value6, 4, value8);
        arg3 = load<U32>(frame, 4412);
    }
    if (arg3) {
        store<U32>(arg3, 8, value8);
    }
    arg3 = frame + 4376u;
    if (!value4) goto done8;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value8);
    }
    if (load<U32>(value4, 8) != value5) goto done8;
    store<U32>(value4, 8, value8);
done8:;
    store<U32>(frame, 688, 0u);
    store<U64>(frame, 680, 0ull);
    value10 = frame + 4420u;
    store<U64>(value10, 0, load<U64>(frame, 692));
    store<U64>((frame + 4428u), 0u, load<U64>(frame, 700));
    store<U8>((frame + 4436u), 0u, U32(load<U8>(frame, 708)));
    store<U32>((frame + 4448u), 0u, load<U32>(frame, 720));
    value6 = frame + 4440u;
    store<U64>(value6, 0, load<U64>(frame, 712));
    store<U64>(frame, 712, 0ull);
    store<U32>(frame, 720, 0u);
    store<U64>((frame + 4460u), 0u, load<U64>(frame, 732));
    value15 = frame + 4452u;
    store<U64>(value15, 0, load<U64>(frame, 724));
    store<U32>((frame + 4476u), 0u, load<U32>(frame, 748));
    value16 = frame + 4468u;
    store<U64>(value16, 0, load<U64>(frame, 740));
    store<U8>((frame + 4496u), 0u, U32(load<U8>(frame, 768)));
    store<U64>((frame + 4488u), 0u, load<U64>(frame, 760));
    value19 = frame + 4480u;
    store<U64>(value19, 0, load<U64>(frame, 752));
    store<U32>((frame + 4508u), 0u, load<U32>(frame, 780));
    value7 = frame + 4500u;
    store<U64>(value7, 0, load<U64>(frame, 772));
    store<U64>(frame, 772, 0ull);
    store<U32>(frame, 780, 0u);
    value24 = load<U64>(frame, 792);
    value25 = load<U64>(frame, 784);
    store<F32>((frame + 4528u), 0u, load<F32>(frame, 800));
    store<U64>((frame + 4520u), 0u, value24);
    value17 = frame + 4512u;
    store<U64>(value17, 0, value25);
    value14 = frame + 4532u;
    store<U64>(value14, 0, load<U64>(frame, 804));
    store<U64>((frame + 4540u), 0u, load<U64>(frame, 812));
    store<U8>((frame + 4548u), 0u, U32(load<U8>(frame, 820)));
    value9 = frame + 4552u;
    store<U64>(value9, 0, load<U64>(frame, 824));
    store<U32>((frame + 4560u), 0u, load<U32>(frame, 832));
    store<U32>(frame, 832, 0u);
    store<U64>(frame, 824, 0ull);
    store<U64>((frame + 4572u), 0u, load<U64>(frame, 844));
    value20 = frame + 4564u;
    store<U64>(value20, 0, load<U64>(frame, 836));
    store<F32>((frame + 4580u), 0u, load<F32>(frame, 852));
    value5 = load<U32>(frame, 856);
    store<U32>(frame, 856, 0u);
    store<U32>((frame + 4584u), 0u, value5);
    value11 = frame + 4588u;
    store<U64>(value11, 0, load<U64>(frame, 860));
    store<U64>((frame + 4596u), 0u, load<U64>(frame, 868));
    store<U64>((frame + 4604u), 0u, load<U64>(frame, 876));
    store<U64>((frame + 4609u), 0u, load<U64>(frame, 881));
    store<U32>((frame + 4620u), 0u, load<U32>(frame, 892));
    store<U32>((frame + 4624u), 0u, load<U32>(frame, 896));
    store<U32>(frame, 896, 0u);
    value5 = load<U32>(frame, 900);
    store<U32>(frame, 900, 0u);
    store<U32>((frame + 4628u), 0u, value5);
    store<U32>(frame, 892, 0u);
    store<U16>((frame + 4648u), 0u, U32(load<U16>(frame, 920)));
    store<U64>((frame + 4640u), 0u, load<U64>(frame, 912));
    value13 = frame + 4632u;
    store<U64>(value13, 0, load<U64>(frame, 904));
    store<F64>(frame, 4656, load<F64>(frame, 928));
    store<U8>(frame, 938, U32(load<U8>(frame, 3738)));
    store<U16>(frame, 936, U32(load<U16>(frame, 3736)));
    value22 = recordwriters367((frame + 944u), value12);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 1572u), 0u, U32(load<U16>(frame, 4372)));
    value18 = load<U32>(arg3, 24);
    value24 = load<U64>(arg3, 16);
    value25 = load<U64>(arg3, 8);
    value26 = load<U64>(arg3, 0);
    arg3 = load<U32>(frame, 4412);
    store<U32>((frame + 1612u), 0u, arg3);
    value12 = load<U32>(frame, 4416);
    store<U32>((frame + 1616u), 0u, value12);
    value5 = frame + 1608u;
    value4 = load<U32>(frame, 4408);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 1604u), 0u, U32(load<U8>(frame, 4404)));
    store<U64>((frame + 1584u), 0u, value25);
    store<U64>((frame + 1592u), 0u, value24);
    store<U32>((frame + 1600u), 0u, value18);
    store<U64>(frame, 1576, value26);
    if (value12) {
        store<U32>(value12, 4, value5);
        arg3 = load<U32>(frame, 1612);
    }
    if (arg3) {
        store<U32>(arg3, 8, value5);
    }
    arg3 = frame + 1576u;
    if (!value4) goto done12;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value8) goto done12;
    store<U32>(value4, 8, value5);
done12:;
    store<U32>(frame, 4416, 0u);
    store<U64>(frame, 4408, 0ull);
    value12 = frame + 1620u;
    store<U64>(value12, 0, load<U64>(value10, 0));
    store<U64>((frame + 1628u), 0u, load<U64>(value10, 8));
    store<U8>((frame + 1636u), 0u, U32(load<U8>(value10, 16)));
    store<U32>((frame + 1648u), 0u, load<U32>(value6, 8));
    value10 = frame + 1640u;
    store<U64>(value10, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>((frame + 1660u), 0u, load<U64>(value15, 8));
    value18 = frame + 1652u;
    store<U64>(value18, 0, load<U64>(value15, 0));
    store<U32>((frame + 1676u), 0u, load<U32>(value16, 8));
    value21 = frame + 1668u;
    store<U64>(value21, 0, load<U64>(value16, 0));
    store<U8>((frame + 1696u), 0u, U32(load<U8>(value19, 16)));
    store<U64>((frame + 1688u), 0u, load<U64>(value19, 8));
    value15 = frame + 1680u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<U32>((frame + 1708u), 0u, load<U32>(value7, 8));
    value6 = frame + 1700u;
    store<U64>(value6, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value24 = load<U64>(value17, 8);
    value25 = load<U64>(value17, 0);
    store<F32>((frame + 1728u), 0u, load<F32>(frame, 4528));
    store<U64>((frame + 1720u), 0u, value24);
    value16 = frame + 1712u;
    store<U64>(value16, 0, value25);
    value19 = frame + 1732u;
    store<U64>(value19, 0, load<U64>(value14, 0));
    store<U64>((frame + 1740u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 1748u), 0u, U32(load<U8>(value14, 16)));
    value7 = frame + 1752u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U32>((frame + 1760u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value24 = load<U64>(value20, 8);
    value25 = load<U64>(value20, 0);
    store<F32>((frame + 1780u), 0u, load<F32>(frame, 4580));
    store<U64>((frame + 1772u), 0u, value24);
    value17 = frame + 1764u;
    store<U64>(value17, 0, value25);
    store<U32>((frame + 1784u), 0u, load<U32>(frame, 4584));
    store<U32>(frame, 4584, 0u);
    value9 = frame + 1788u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>((frame + 1796u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 1804u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 1809u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 1820u), 0u, load<U32>(frame, 4620));
    store<U32>((frame + 1824u), 0u, load<U32>(frame, 4624));
    store<U32>((frame + 1828u), 0u, load<U32>(frame, 4628));
    store<U32>(frame, 4620, 0u);
    store<U32>(frame, 4624, 0u);
    store<U32>(frame, 4628, 0u);
    store<U16>((frame + 1848u), 0u, U32(load<U16>(value13, 16)));
    store<U64>((frame + 1840u), 0u, load<U64>(value13, 8));
    value14 = frame + 1832u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    store<F64>(frame, 1856, load<F64>(frame, 4656));
    word0 = indirect384((frame + 3736u));
    store<U8>(frame, 2802, U32(load<U8>(frame, 938)));
    store<U16>(frame, 2800, U32(load<U16>(frame, 936)));
    value22 = recordwriters367((frame + 2808u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 3436u), 0u, U32(load<U16>(frame, 1572)));
    value13 = load<U32>(arg3, 24);
    value24 = load<U64>(arg3, 16);
    value25 = load<U64>(arg3, 8);
    value26 = load<U64>(arg3, 0);
    arg3 = load<U32>(frame, 1612);
    store<U32>((frame + 3476u), 0u, arg3);
    value11 = load<U32>(frame, 1616);
    store<U32>((frame + 3480u), 0u, value11);
    value8 = frame + 3472u;
    value4 = load<U32>(frame, 1608);
    store<U32>(value8, 0, value4);
    store<U8>((frame + 3468u), 0u, U32(load<U8>(frame, 1604)));
    store<U64>((frame + 3448u), 0u, value25);
    store<U64>((frame + 3456u), 0u, value24);
    store<U32>((frame + 3464u), 0u, value13);
    store<U64>(frame, 3440, value26);
    if (value11) {
        store<U32>(value11, 4, value8);
        arg3 = load<U32>(frame, 3476);
    }
    if (arg3) {
        store<U32>(arg3, 8, value8);
    }
    arg3 = frame + 3440u;
    if (!value4) goto done16;
    if (value5 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value8);
    }
    if (load<U32>(value4, 8) != value5) goto done16;
    store<U32>(value4, 8, value8);
done16:;
    store<U32>(frame, 1616, 0u);
    store<U64>(frame, 1608, 0ull);
    value13 = frame + 3484u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    store<U64>((frame + 3492u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 3500u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 3512u), 0u, load<U32>(value10, 8));
    value11 = frame + 3504u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 3524u), 0u, load<U64>(value18, 8));
    value20 = frame + 3516u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U32>((frame + 3540u), 0u, load<U32>(value21, 8));
    value18 = frame + 3532u;
    store<U64>(value18, 0, load<U64>(value21, 0));
    store<U8>((frame + 3560u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 3552u), 0u, load<U64>(value15, 8));
    value12 = frame + 3544u;
    store<U64>(value12, 0, load<U64>(value15, 0));
    store<U32>((frame + 3572u), 0u, load<U32>(value6, 8));
    value10 = frame + 3564u;
    store<U64>(value10, 0, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    value24 = load<U64>(value16, 8);
    value25 = load<U64>(value16, 0);
    store<F32>((frame + 3592u), 0u, load<F32>(frame, 1728));
    store<U64>((frame + 3584u), 0u, value24);
    value16 = frame + 3576u;
    store<U64>(value16, 0, value25);
    value15 = frame + 3596u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<U64>((frame + 3604u), 0u, load<U64>(value19, 8));
    store<U8>((frame + 3612u), 0u, U32(load<U8>(value19, 16)));
    value6 = frame + 3616u;
    store<U64>(value6, 0, load<U64>(value7, 0));
    store<U32>((frame + 3624u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value24 = load<U64>(value17, 8);
    value25 = load<U64>(value17, 0);
    store<F32>((frame + 3644u), 0u, load<F32>(frame, 1780));
    store<U64>((frame + 3636u), 0u, value24);
    value17 = frame + 3628u;
    store<U64>(value17, 0, value25);
    store<U32>((frame + 3648u), 0u, load<U32>(frame, 1784));
    store<U32>(frame, 1784, 0u);
    value7 = frame + 3652u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>((frame + 3660u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 3668u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 3673u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 3684u), 0u, load<U32>(frame, 1820));
    store<U32>((frame + 3688u), 0u, load<U32>(frame, 1824));
    store<U32>((frame + 3692u), 0u, load<U32>(frame, 1828));
    store<U32>(frame, 1820, 0u);
    store<U32>(frame, 1824, 0u);
    store<U32>(frame, 1828, 0u);
    store<U16>((frame + 3712u), 0u, U32(load<U16>(value14, 16)));
    store<U64>((frame + 3704u), 0u, load<U64>(value14, 8));
    value19 = frame + 3696u;
    store<U64>(value19, 0, load<U64>(value14, 0));
    store<F64>(frame, 3720, load<F64>(frame, 1856));
    store<U8>(frame, 3738, U32(load<U8>(frame, 2802)));
    store<U16>(frame, 3736, U32(load<U16>(frame, 2800)));
    value22 = recordwriters367((frame + 3744u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 4372u), 0u, U32(load<U16>(frame, 3436)));
    value14 = load<U32>(arg3, 24);
    value24 = load<U64>(arg3, 16);
    value25 = load<U64>(arg3, 8);
    value26 = load<U64>(arg3, 0);
    arg3 = load<U32>(frame, 3476);
    store<U32>((frame + 4412u), 0u, arg3);
    value9 = load<U32>(frame, 3480);
    store<U32>((frame + 4416u), 0u, value9);
    value5 = frame + 4408u;
    value4 = load<U32>(frame, 3472);
    store<U32>(value5, 0, value4);
    store<U8>((frame + 4404u), 0u, U32(load<U8>(frame, 3468)));
    store<U64>((frame + 4384u), 0u, value25);
    store<U64>((frame + 4392u), 0u, value24);
    store<U32>((frame + 4400u), 0u, value14);
    store<U64>(frame, 4376, value26);
    if (value9) {
        store<U32>(value9, 4, value5);
        arg3 = load<U32>(frame, 4412);
    }
    if (arg3) {
        store<U32>(arg3, 8, value5);
    }
    arg3 = frame + 4376u;
    if (!value4) goto done20;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value5);
    }
    if (load<U32>(value4, 8) != value8) goto done20;
    store<U32>(value4, 8, value5);
done20:;
    store<U32>(frame, 3480, 0u);
    store<U64>(frame, 3472, 0ull);
    value14 = frame + 4420u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    store<U64>((frame + 4428u), 0u, load<U64>(value13, 8));
    store<U8>((frame + 4436u), 0u, U32(load<U8>(value13, 16)));
    store<U32>((frame + 4448u), 0u, load<U32>(value11, 8));
    value4 = frame + 4440u;
    store<U64>(value4, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 4460u), 0u, load<U64>(value20, 8));
    value21 = frame + 4452u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U32>((frame + 4476u), 0u, load<U32>(value18, 8));
    value20 = frame + 4468u;
    store<U64>(value20, 0, load<U64>(value18, 0));
    store<U8>((frame + 4496u), 0u, U32(load<U8>(value12, 16)));
    store<U64>((frame + 4488u), 0u, load<U64>(value12, 8));
    value13 = frame + 4480u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    store<U32>((frame + 4508u), 0u, load<U32>(value10, 8));
    value9 = frame + 4500u;
    store<U64>(value9, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    value24 = load<U64>(value16, 8);
    value25 = load<U64>(value16, 0);
    store<F32>((frame + 4528u), 0u, load<F32>(frame, 3592));
    store<U64>((frame + 4520u), 0u, value24);
    value18 = frame + 4512u;
    store<U64>(value18, 0, value25);
    value12 = frame + 4532u;
    store<U64>(value12, 0, load<U64>(value15, 0));
    store<U64>((frame + 4540u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 4548u), 0u, U32(load<U8>(value15, 16)));
    value11 = frame + 4552u;
    store<U64>(value11, 0, load<U64>(value6, 0));
    store<U32>((frame + 4560u), 0u, load<U32>(value6, 8));
    store<U32>(value6, 8, 0u);
    store<U64>(value6, 0, 0ull);
    value24 = load<U64>(value17, 8);
    value25 = load<U64>(value17, 0);
    store<F32>((frame + 4580u), 0u, load<F32>(frame, 3644));
    store<U64>((frame + 4572u), 0u, value24);
    value17 = frame + 4564u;
    store<U64>(value17, 0, value25);
    store<U32>((frame + 4584u), 0u, load<U32>(frame, 3648));
    store<U32>(frame, 3648, 0u);
    value6 = frame + 4588u;
    store<U64>(value6, 0, load<U64>(value7, 0));
    store<U64>((frame + 4596u), 0u, load<U64>(value7, 8));
    store<U64>((frame + 4604u), 0u, load<U64>(value7, 16));
    store<U64>((frame + 4609u), 0u, load<U64>(value7, 21));
    store<U32>((frame + 4620u), 0u, load<U32>(frame, 3684));
    store<U32>((frame + 4624u), 0u, load<U32>(frame, 3688));
    store<U32>((frame + 4628u), 0u, load<U32>(frame, 3692));
    store<U32>(frame, 3684, 0u);
    store<U32>(frame, 3688, 0u);
    store<U32>(frame, 3692, 0u);
    store<U16>((frame + 4648u), 0u, U32(load<U16>(value19, 16)));
    store<U64>((frame + 4640u), 0u, load<U64>(value19, 8));
    value15 = frame + 4632u;
    store<U64>(value15, 0, load<U64>(value19, 0));
    store<F64>(frame, 4656, load<F64>(frame, 3720));
    store<U8>((frame + 1874u), 0u, U32(load<U8>(frame, 3738)));
    store<U16>(frame, 1872, U32(load<U16>(frame, 3736)));
    value23 = recordwriters367((frame + 1880u), value22);
    store<U32>(value23, 0, 4428252u);
    store<U16>((frame + 2508u), 0u, U32(load<U16>(frame, 4372)));
    value16 = load<U32>(arg3, 24);
    value24 = load<U64>(arg3, 16);
    value25 = load<U64>(arg3, 8);
    value26 = load<U64>(arg3, 0);
    value10 = load<U32>(frame, 4412);
    store<U32>((frame + 2548u), 0u, value10);
    value19 = load<U32>(frame, 4416);
    store<U32>((frame + 2552u), 0u, value19);
    arg3 = frame + 2544u;
    value8 = load<U32>(frame, 4408);
    store<U32>(arg3, 0, value8);
    store<U8>((frame + 2540u), 0u, U32(load<U8>(frame, 4404)));
    value7 = frame + 2512u;
    store<U64>(value7, 0, value26);
    store<U64>((frame + 2520u), 0u, value25);
    store<U64>((frame + 2528u), 0u, value24);
    store<U32>((frame + 2536u), 0u, value16);
    if (value19) {
        store<U32>(value19, 4, arg3);
        value10 = load<U32>(frame, 2548);
    }
    if (value10) {
        store<U32>(value10, 8, arg3);
    }
    value19 = frame + 1872u;
    if (!value8) goto done24;
    if (value5 == load<U32>(value8, 4)) {
        store<U32>(value8, 4, arg3);
    }
    if (load<U32>(value8, 8) != value5) goto done24;
    store<U32>(value8, 8, arg3);
done24:;
    store<U32>(frame, 4416, 0u);
    store<U64>(frame, 4408, 0ull);
    value16 = frame + 2556u;
    store<U64>(value16, 0, load<U64>(value14, 0));
    store<U64>((frame + 2564u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 2572u), 0u, U32(load<U8>(value14, 16)));
    store<U32>((frame + 2584u), 0u, load<U32>(value4, 8));
    value10 = frame + 2576u;
    store<U64>(value10, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 2596u), 0u, load<U64>(value21, 8));
    value22 = frame + 2588u;
    store<U64>(value22, 0, load<U64>(value21, 0));
    store<U32>((frame + 2612u), 0u, load<U32>(value20, 8));
    value21 = frame + 2604u;
    store<U64>(value21, 0, load<U64>(value20, 0));
    store<U8>((frame + 2632u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 2624u), 0u, load<U64>(value13, 8));
    value14 = frame + 2616u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    store<U32>((frame + 2644u), 0u, load<U32>(value9, 8));
    value4 = frame + 2636u;
    store<U64>(value4, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    value24 = load<U64>(value18, 8);
    value25 = load<U64>(value18, 0);
    store<F32>((frame + 2664u), 0u, load<F32>(frame, 4528));
    store<U64>((frame + 2656u), 0u, value24);
    value20 = frame + 2648u;
    store<U64>(value20, 0, value25);
    value13 = frame + 2668u;
    store<U64>(value13, 0, load<U64>(value12, 0));
    store<U64>((frame + 2676u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 2684u), 0u, U32(load<U8>(value12, 16)));
    value9 = frame + 2688u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U32>((frame + 2696u), 0u, load<U32>(value11, 8));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    value24 = load<U64>(value17, 8);
    value25 = load<U64>(value17, 0);
    store<F32>((frame + 2716u), 0u, load<F32>(frame, 4580));
    store<U64>((frame + 2708u), 0u, value24);
    value18 = frame + 2700u;
    store<U64>(value18, 0, value25);
    store<U32>((frame + 2720u), 0u, load<U32>(frame, 4584));
    store<U32>(frame, 4584, 0u);
    value11 = frame + 2724u;
    store<U64>(value11, 0, load<U64>(value6, 0));
    store<U64>((frame + 2732u), 0u, load<U64>(value6, 8));
    store<U64>((frame + 2740u), 0u, load<U64>(value6, 16));
    store<U64>((frame + 2745u), 0u, load<U64>(value6, 21));
    store<U32>((frame + 2756u), 0u, load<U32>(frame, 4620));
    store<U32>((frame + 2760u), 0u, load<U32>(frame, 4624));
    store<U32>((frame + 2764u), 0u, load<U32>(frame, 4628));
    store<U32>(frame, 4620, 0u);
    store<U32>(frame, 4624, 0u);
    store<U32>(frame, 4628, 0u);
    store<U16>((frame + 2784u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 2776u), 0u, load<U64>(value15, 8));
    value12 = frame + 2768u;
    store<U64>(value12, 0, load<U64>(value15, 0));
    store<F64>((frame + 2792u), 0u, load<F64>(frame, 4656));
    word0 = indirect384((frame + 3736u));
    word0 = indirect384((frame + 2800u));
    store<U8>((frame + 2810u), 0u, U32(load<U8>(value19, 2)));
    store<U16>(frame, 2808, U32(load<U16>(value19, 0)));
    value23 = recordwriters367((frame + 2816u), value23);
    store<U32>(value23, 0, 4428252u);
    store<U16>((frame + 3444u), 0u, U32(load<U16>(frame, 2508)));
    value17 = load<U32>(value7, 24);
    value24 = load<U64>(value7, 16);
    value25 = load<U64>(value7, 8);
    value26 = load<U64>(value7, 0);
    value7 = load<U32>(frame, 2548);
    store<U32>((frame + 3484u), 0u, value7);
    value15 = load<U32>(frame, 2552);
    store<U32>((frame + 3488u), 0u, value15);
    value8 = frame + 3480u;
    value5 = load<U32>(frame, 2544);
    store<U32>(value8, 0, value5);
    store<U8>((frame + 3476u), 0u, U32(load<U8>(frame, 2540)));
    value6 = frame + 3448u;
    store<U64>(value6, 0, value26);
    store<U64>((frame + 3456u), 0u, value25);
    store<U64>((frame + 3464u), 0u, value24);
    store<U32>((frame + 3472u), 0u, value17);
    if (value15) {
        store<U32>(value15, 4, value8);
        value7 = load<U32>(frame, 3484);
    }
    if (value7) {
        store<U32>(value7, 8, value8);
    }
    value15 = frame + 2808u;
    if (!value5) goto done28;
    if (arg3 == load<U32>(value5, 4)) {
        store<U32>(value5, 4, value8);
    }
    if (load<U32>(value5, 8) != arg3) goto done28;
    store<U32>(value5, 8, value8);
done28:;
    store<U32>(frame, 2552, 0u);
    store<U64>(frame, 2544, 0ull);
    value17 = frame + 3492u;
    store<U64>(value17, 0, load<U64>(value16, 0));
    store<U64>((frame + 3500u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 3508u), 0u, U32(load<U8>(value16, 16)));
    store<U32>((frame + 3520u), 0u, load<U32>(value10, 8));
    value5 = frame + 3512u;
    store<U64>(value5, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 3532u), 0u, load<U64>(value22, 8));
    value16 = frame + 3524u;
    store<U64>(value16, 0, load<U64>(value22, 0));
    store<U32>((frame + 3548u), 0u, load<U32>(value21, 8));
    value22 = frame + 3540u;
    store<U64>(value22, 0, load<U64>(value21, 0));
    store<U8>((frame + 3568u), 0u, U32(load<U8>(value14, 16)));
    store<U64>((frame + 3560u), 0u, load<U64>(value14, 8));
    value10 = frame + 3552u;
    store<U64>(value10, 0, load<U64>(value14, 0));
    store<U32>((frame + 3580u), 0u, load<U32>(value4, 8));
    value7 = frame + 3572u;
    store<U64>(value7, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    value24 = load<U64>(value20, 8);
    value25 = load<U64>(value20, 0);
    store<F32>((frame + 3600u), 0u, load<F32>(frame, 2664));
    store<U64>((frame + 3592u), 0u, value24);
    value20 = frame + 3584u;
    store<U64>(value20, 0, value25);
    value14 = frame + 3604u;
    store<U64>(value14, 0, load<U64>(value13, 0));
    store<U64>((frame + 3612u), 0u, load<U64>(value13, 8));
    store<U8>((frame + 3620u), 0u, U32(load<U8>(value13, 16)));
    value4 = frame + 3624u;
    store<U64>(value4, 0, load<U64>(value9, 0));
    store<U32>((frame + 3632u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value24 = load<U64>(value18, 8);
    value25 = load<U64>(value18, 0);
    store<F32>((frame + 3652u), 0u, load<F32>(frame, 2716));
    store<U64>((frame + 3644u), 0u, value24);
    value18 = frame + 3636u;
    store<U64>(value18, 0, value25);
    store<U32>((frame + 3656u), 0u, load<U32>(frame, 2720));
    store<U32>(frame, 2720, 0u);
    value9 = frame + 3660u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>((frame + 3668u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 3676u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 3681u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 3692u), 0u, load<U32>(frame, 2756));
    store<U32>((frame + 3696u), 0u, load<U32>(frame, 2760));
    store<U32>((frame + 3700u), 0u, load<U32>(frame, 2764));
    store<U32>(frame, 2756, 0u);
    store<U32>(frame, 2760, 0u);
    store<U32>(frame, 2764, 0u);
    store<U16>((frame + 3720u), 0u, U32(load<U16>(value12, 16)));
    store<U64>((frame + 3712u), 0u, load<U64>(value12, 8));
    value11 = frame + 3704u;
    store<U64>(value11, 0, load<U64>(value12, 0));
    store<F64>((frame + 3728u), 0u, load<F64>(frame, 2792));
    store<U16>(arg1, 0, arg2);
    store<U8>((frame + 3746u), 0u, U32(load<U8>(value15, 2)));
    store<U16>(frame, 3744, U32(load<U16>(value15, 0)));
    value23 = recordwriters367((frame + 3752u), value23);
    store<U32>(value23, 0, 4428252u);
    store<U16>((frame + 4380u), 0u, U32(load<U16>(frame, 3444)));
    value21 = load<U32>(value6, 24);
    value24 = load<U64>(value6, 16);
    value25 = load<U64>(value6, 8);
    value26 = load<U64>(value6, 0);
    value13 = load<U32>(frame, 3484);
    store<U32>((frame + 4420u), 0u, value13);
    value12 = load<U32>(frame, 3488);
    store<U32>((frame + 4424u), 0u, value12);
    arg2 = frame + 4416u;
    arg3 = load<U32>(frame, 3480);
    store<U32>(arg2, 0, arg3);
    store<U8>((frame + 4412u), 0u, U32(load<U8>(frame, 3476)));
    value6 = frame + 4384u;
    store<U64>(value6, 0, value26);
    store<U64>((frame + 4392u), 0u, value25);
    store<U64>((frame + 4400u), 0u, value24);
    store<U32>((frame + 4408u), 0u, value21);
    if (value12) {
        store<U32>(value12, 4, arg2);
        value13 = load<U32>(frame, 4420);
    }
    if (value13) {
        store<U32>(value13, 8, arg2);
    }
    value13 = frame + 3744u;
    if (!arg3) goto done32;
    if (value8 == load<U32>(arg3, 4)) {
        store<U32>(arg3, 4, arg2);
    }
    if (load<U32>(arg3, 8) != value8) goto done32;
    store<U32>(arg3, 8, arg2);
done32:;
    store<U32>(frame, 3488, 0u);
    store<U64>(frame, 3480, 0ull);
    value12 = frame + 4428u;
    store<U64>(value12, 0, load<U64>(value17, 0));
    store<U64>((frame + 4436u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 4444u), 0u, U32(load<U8>(value17, 16)));
    store<U32>((frame + 4456u), 0u, load<U32>(value5, 8));
    value8 = frame + 4448u;
    store<U64>(value8, 0, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>((frame + 4468u), 0u, load<U64>(value16, 8));
    value17 = frame + 4460u;
    store<U64>(value17, 0, load<U64>(value16, 0));
    store<U32>((frame + 4484u), 0u, load<U32>(value22, 8));
    value21 = frame + 4476u;
    store<U64>(value21, 0, load<U64>(value22, 0));
    store<U8>((frame + 4504u), 0u, U32(load<U8>(value10, 16)));
    store<U64>((frame + 4496u), 0u, load<U64>(value10, 8));
    value16 = frame + 4488u;
    store<U64>(value16, 0, load<U64>(value10, 0));
    store<U32>((frame + 4516u), 0u, load<U32>(value7, 8));
    value5 = frame + 4508u;
    store<U64>(value5, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value24 = load<U64>(value20, 8);
    value25 = load<U64>(value20, 0);
    store<F32>((frame + 4536u), 0u, load<F32>(frame, 3600));
    store<U64>((frame + 4528u), 0u, value24);
    value20 = frame + 4520u;
    store<U64>(value20, 0, value25);
    value10 = frame + 4540u;
    store<U64>(value10, 0, load<U64>(value14, 0));
    store<U64>((frame + 4548u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 4556u), 0u, U32(load<U8>(value14, 16)));
    value7 = frame + 4560u;
    store<U64>(value7, 0, load<U64>(value4, 0));
    store<U32>((frame + 4568u), 0u, load<U32>(value4, 8));
    store<U32>(value4, 8, 0u);
    store<U64>(value4, 0, 0ull);
    value24 = load<U64>(value18, 8);
    value25 = load<U64>(value18, 0);
    store<F32>((frame + 4588u), 0u, load<F32>(frame, 3652));
    store<U64>((frame + 4580u), 0u, value24);
    value14 = frame + 4572u;
    store<U64>(value14, 0, value25);
    store<U32>((frame + 4592u), 0u, load<U32>(frame, 3656));
    store<U32>(frame, 3656, 0u);
    value4 = frame + 4596u;
    store<U64>(value4, 0, load<U64>(value9, 0));
    store<U64>((frame + 4604u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 4612u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 4617u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 4628u), 0u, load<U32>(frame, 3692));
    store<U32>((frame + 4632u), 0u, load<U32>(frame, 3696));
    store<U32>((frame + 4636u), 0u, load<U32>(frame, 3700));
    store<U32>(frame, 3692, 0u);
    store<U32>(frame, 3696, 0u);
    store<U32>(frame, 3700, 0u);
    store<U16>((frame + 4656u), 0u, U32(load<U16>(value11, 16)));
    store<U64>((frame + 4648u), 0u, load<U64>(value11, 8));
    value9 = frame + 4640u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<F64>((frame + 4664u), 0u, load<F64>(frame, 3728));
    store<U8>(arg1, 26, U32(load<U8>(value13, 2)));
    store<U16>(arg1, 24, U32(load<U16>(value13, 0)));
    store<U32>((recordwriters367((arg1 + 32u), value23)), 0u, 4428252u);
    store<U16>(arg1, 660, U32(load<U16>(frame, 4380)));
    store<U64>(arg1, 664, load<U64>(value6, 0));
    store<U64>(arg1, 672, load<U64>(value6, 8));
    store<U64>(arg1, 680, load<U64>(value6, 16));
    store<U32>(arg1, 688, load<U32>(value6, 24));
    store<U8>(arg1, 692, U32(load<U8>(frame, 4412)));
    arg3 = load<U32>(frame, 4416);
    store<U32>(arg1, 696, arg3);
    value18 = load<U32>(frame, 4424);
    store<U32>(arg1, 704, value18);
    value11 = load<U32>(frame, 4420);
    store<U32>(arg1, 700, value11);
    value6 = arg1 + 696u;
    if (value18) {
        store<U32>(value18, 4, value6);
        value11 = load<U32>(arg1, 700);
    }
    if (value11) {
        store<U32>(value11, 8, value6);
    }
    if (!arg3) goto done36;
    if (arg2 == load<U32>(arg3, 4)) {
        store<U32>(arg3, 4, value6);
    }
    if (load<U32>(arg3, 8) != arg2) goto done36;
    store<U32>(arg3, 8, value6);
done36:;
    store<U32>(frame, 4424, 0u);
    store<U64>(frame, 4416, 0ull);
    store<U8>(arg1, 724, U32(load<U8>(value12, 16)));
    store<U64>(arg1, 716, load<U64>(value12, 8));
    store<U64>(arg1, 708, load<U64>(value12, 0));
    store<U32>(arg1, 736, load<U32>(value8, 8));
    store<U64>(arg1, 728, load<U64>(value8, 0));
    store<U64>(value8, 0, 0ull);
    store<U32>(value8, 8, 0u);
    store<U64>(arg1, 748, load<U64>(value17, 8));
    store<U64>(arg1, 740, load<U64>(value17, 0));
    store<U32>(arg1, 764, load<U32>(value21, 8));
    store<U64>(arg1, 756, load<U64>(value21, 0));
    store<U64>(arg1, 768, load<U64>(value16, 0));
    store<U64>(arg1, 776, load<U64>(value16, 8));
    store<U8>(arg1, 784, U32(load<U8>(value16, 16)));
    store<U32>(arg1, 796, load<U32>(value5, 8));
    store<U64>(arg1, 788, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>(arg1, 808, load<U64>(value20, 8));
    store<U64>(arg1, 800, load<U64>(value20, 0));
    store<F32>(arg1, 816, load<F32>(frame, 4536));
    store<U8>(arg1, 836, U32(load<U8>(value10, 16)));
    store<U64>(arg1, 828, load<U64>(value10, 8));
    store<U64>(arg1, 820, load<U64>(value10, 0));
    store<U32>(arg1, 848, load<U32>(value7, 8));
    store<U64>(arg1, 840, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>(arg1, 860, load<U64>(value14, 8));
    store<U64>(arg1, 852, load<U64>(value14, 0));
    store<F32>(arg1, 868, load<F32>(frame, 4588));
    arg2 = load<U32>(frame, 4592);
    store<U32>(frame, 4592, 0u);
    store<U32>(arg1, 872, arg2);
    store<U64>(arg1, 876, load<U64>(value4, 0));
    store<U64>(arg1, 884, load<U64>(value4, 8));
    store<U64>(arg1, 892, load<U64>(value4, 16));
    store<U64>(arg1, 897, load<U64>(value4, 21));
    store<U32>(arg1, 908, load<U32>(frame, 4628));
    store<U32>(arg1, 912, load<U32>(frame, 4632));
    store<U32>(arg1, 916, load<U32>(frame, 4636));
    store<U32>(frame, 4636, 0u);
    store<U64>(frame, 4628, 0ull);
    store<U16>(arg1, 936, U32(load<U16>(value9, 16)));
    store<U64>(arg1, 928, load<U64>(value9, 8));
    store<U64>(arg1, 920, load<U64>(value9, 0));
    store<F64>(arg1, 944, load<F64>(frame, 4664));
    word0 = indirect384(value13);
    word0 = indirect384(value15);
    word0 = indirect384(value19);
    word0 = indirect384((frame + 936u));
    word0 = indirect384((frame + 8u));
    clientmem::popframe(frame, 4672);
}

// 原函式 713
U32 recordwriters713(U32 arg1, U32 arg2) {
    U32 value2 = 0;
    value2 = load<U32>(6568924u, 0);
    if (arg2) {
        store<U32>(6568924u, 0, U32(U32(arg2 == 4294967295u) ? 6579704u : arg2));
    }
    store<U32>(arg1, 0, U32(U32(value2 == 6579704u) ? 4294967295u : value2));
    return arg1;
}

// 原函式 714
void recordwriters714(U32 arg1, U64 arg2) {
    U32 value2 = 0, value3 = 0, word1;
    store<U64>(arg1, 112, arg2);
    word1 = load<U32>(arg1, 44);
    value3 = load<U32>(arg1, 4);
    store<U64>(arg1, 120, (U64(S32((word1 - value3)))));
    value2 = load<U32>(arg1, 8);
    if (!arg2) goto done2;
    if (S64((U64(S32((value2 - value3))))) <= S64(arg2)) goto done2;
    value2 = value3 + U32(arg2);
done2:;
    store<U32>(arg1, 104, value2);
}

// 原函式 716
void recordwriters716(U32 arg1, U32 arg2, F32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0;
    U64 value10 = 0, value11 = 0, value12 = 0, wide1, wide0;
    U32 value13 = 0, value14 = 0, value15 = 0;
    if (arg3 == 1.0f) {
        store<U64>(arg2, 0, load<U64>(arg1, 0));
        store<U64>(arg2, 24, load<U64>(arg1, 24));
        store<U64>(arg2, 16, load<U64>(arg1, 16));
        store<U64>(arg2, 8, load<U64>(arg1, 8));
        value10 = load<U64>(arg1, 24);
        value11 = value10;
        wide0 = value11;
        wide0 = value10;
        goto done2;
    }
    value13 = load<U32>(arg1, 28);
    value8 = load<F32>(arg1, 20);
    value6 = load<F32>(arg1, 12);
    value14 = load<U32>(arg1, 24);
    value9 = load<F32>(arg1, 16);
    value3 = load<F32>(arg1, 8);
    value15 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 4);
    store<U64>(arg2, 0, (U64(value15) | (U64(arg1) << (32ull & 63))));
    value4 = __builtin_bit_cast(F32, value15);
    value5 = ((value3 - value4) * arg3) + value4;
    wide1 = U64(U32(__builtin_bit_cast(U32, value5)));
    value4 = __builtin_bit_cast(F32, arg1);
    value7 = ((value6 - value4) * arg3) + value4;
    store<U64>(arg2, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    value3 = value3 + ((value9 - value3) * arg3);
    value5 = value5 + ((value3 - value5) * arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, value5)));
    value4 = value6 + ((value8 - value6) * arg3);
    value6 = value7 + ((value4 - value7) * arg3);
    store<U64>(arg2, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value6))) << (32ull & 63))));
    value7 = value9 + ((__builtin_bit_cast(F32, value14) - value9) * arg3);
    value3 = value3 + ((value7 - value3) * arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value5 + ((value3 - value5) * arg3)))));
    value5 = value8 + ((__builtin_bit_cast(F32, value13) - value8) * arg3);
    value4 = value4 + ((value5 - value4) * arg3);
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value6 + ((value4 - value6) * arg3)))))) << (32ull & 63));
    store<U64>(arg2, 24, wide1);
    wide0 = U64(U32(__builtin_bit_cast(U32, value7)));
    value11 = wide0 | (U64(U32(__builtin_bit_cast(U32, value5))) << (32ull & 63));
    value10 = U64(value14) | (U64(value13) << (32ull & 63));
    wide0 = U64(U32(__builtin_bit_cast(U32, value3)));
    wide0 = wide0 | (U64(U32(__builtin_bit_cast(U32, value4))) << (32ull & 63));
done2:;
    value12 = wide0;
    store<U64>(arg2, 40, value11);
    store<U64>(arg2, 48, value10);
    store<U64>(arg2, 32, value12);
}

// 原函式 728
U32 recordwriters728(U32 arg1, U32 arg2) {
    U32 word1;
    store<U32>(arg1, 4, arg2);
    store<U8>(arg1, 0, 0u);
    word1 = load<U32>(arg2, 0) - 12u;
    arg2 = arg2 + load<U32>(word1, 0);
    if (!load<U32>(arg2, 16)) {
        arg2 = load<U32>(arg2, 72);
        if (arg2) {
            indirect1731(arg2);
        }
        store<U8>(arg1, 0, 1u);
    }
    return arg1;
}

// 原函式 730
U32 recordwriters730(U32 input) {
    store<U32>(input, 0, 443412u);
    owners424((input + 4u));
    store<U32>(input, 439, 0u);
    store<U32>(input, 436, 0u);
    store<U32>(input, 624, 0u);
    store<U32>(input, 576, 0u);
    store<U64>(input, 568, 0ull);
    store<U32>(input, 520, 0u);
    store<U64>(input, 512, 0ull);
    store<U32>(input, 464, 0u);
    store<U64>(input, 456, 0ull);
    store<U32>(input, 448, 4294967295u);
    store<U8>(input, 445, 0u);
    store<U16>(input, 443, 257u);
    store<U16>(input, 628, 256u);
    store<U32>(input, 0, 4428360u);
    return input;
}

// 原函式 731
U32 recordwriters731(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(96);
    store<U8>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U8>(arg1, 389, 0u);
    store<U32>(arg1, 260, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U32>(arg1, 380, 0u);
    store<U32>(arg1, 304, 0u);
    value4 = load<U8>(arg2, 4);
    store<U8>(arg1, 388, value4);
    store<U8>(arg1, 389, U32(load<U8>(arg2, 5)));
    value3 = load<U32>(arg2, 0);
    value5 = load<U32>(value3, 56);
    if (value5) {
        value7 = load<U32>(value3, 36);
        store<U32>(frame, 24, value7);
        value8 = load<U32>(value3, 40);
        store<U32>(frame, 28, value8);
        value6 = load<U32>(value3, 52);
        store<U32>(frame, 36, value5);
        store<U32>(frame, 32, value6);
        value9 = load<U32>(value3, 44);
        store<U32>(frame, 40, value9);
        value10 = load<U32>(value3, 48);
        store<U32>(frame, 44, value10);
        store<U64>(frame, 56, load<U64>(value3, 68));
        store<U64>(frame, 48, load<U64>(value3, 60));
        store<U8>(frame, 64, value4);
        value4 = load<U8>(value3, 88);
        if (value4 == 4u) {
            store<U32>(frame, 92, value8);
            store<U32>(frame, 88, value7);
            store<U32>(frame, 84, value5);
            store<U32>(frame, 80, value6);
            store<U64>(frame, 16, load<U64>(frame, 88));
            store<U64>(frame, 8, load<U64>(frame, 80));
            value4 = recordwriters1903((frame + 16u), (frame + 8u), value9, value10);
            store<U8>(value3, 88, value4);
        }
        store<U32>(frame, 68, value4);
        store<U8>(frame, 72, U32(load<U8>(value3, 89)));
        value6 = browserhooks697(arg1, (frame + 24u), 0u);
        value3 = load<U32>(arg1, 304);
        if (!value3) {
            value3 = 4294967295u;
            goto done4;
        }
        value4 = load<U32>(value6, 300);
        value5 = value4 + value3;
        value3 = load<U32>(arg1, 260) - 1u;
        do {
            --value5;
            value7 = load<U8>(value5, 0);
            if (!value7) goto done4;
            value3 = value3 - U32(load<U8>((value7 + 4559958u), 0u));
        } while (value4 != value5);
    done4:;
        store<U32>(arg1, 400, value3);
        arg2 = load<U32>(arg2, 0);
        store<U8>(arg1, 404, U32(load<U8>(arg2, 90)));
        store<U16>(value6, 405, U32(load<U16>(arg2, 91)));
    }
    clientmem::popframe(frame, 96);
    return arg1;
}

// 原函式 733
void textfromstreambuffer(U32 dest, U32 stream) {
    const U32 mode = load<U32>(stream, 48);
    if (mode & 16u) {
        U32 end = load<U32>(stream, 44);
        const U32 cursor = load<U32>(stream, 24);
        if (end < cursor) {
            store<U32>(stream, 44, cursor);
            end = cursor;
        }
        inittextrange(dest, load<U32>(stream, 20), end);
        return;
    }
    if (mode & 8u) {
        const U32 begin = load<U32>(stream, 8);
        const U32 end = load<U32>(stream, 16);
        inittextrange(dest, begin, end);
        return;
    }
    zerothreewords(dest);
}

// 原函式 734
U32 recordwriters734(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4597736u);
    word0 = recordwriters1190((input + 4u));
    store<U64>(input, 24, 0ull);
    store<U64>(input, 16, 0ull);
    store<U64>(input, 8, 0ull);
    return input;
}

// 原函式 738
U32 claimtextvalueslot(U32 base, U32 hash) {
    U32 growth = 0, slot = 0, control = 0, mask = 0, index = 0, bound = 0;
    U32 tags = 0, frame = 0, scratch = 0, offset = 0, address = 0, check;
    U32 test;
    U64 bits = 0, found, more;
    frame = clientmem::pushframe(16);
    control = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    // 探測時 growth 暫存步長；選定槽後才讀取成長額度。
    slot = mask & (hash >> 7);
    bits = load<U64>((control + slot), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        do {
            growth = growth + 8u;
            slot = (growth + slot) & mask;
            bits = load<U64>((control + slot), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            found = bits;
        } while (!found);
    }
    slot = ((flatset::firstlane(bits)) + slot) & mask;
    growth = load<U32>(base, 20);
    if (growth) goto claim;
    growth = 0u;
    if (U32(load<U8>((slot + control), 0u)) == flatset::deleted) goto claim;
    // 沒有可複用的刪除槽，slot 暫存容量遮罩，決定原地整理或擴容。
    slot = load<U32>(base, 12);
    check = slot;
    if (!check) {
        rehashtextvalues(base, 1u);
        goto retry;
    }
    check = load<U32>(base, 8);
    if (!(check <= U32(U32(slot == 7u) ? 3u : ((slot - (slot >> 3)) >> 1)))) goto grow;
    scratch = clientmem::pushframe(32);
    flatset::preparetext(base);
    check = base;
    bound = load<U32>(base, 12);
    if (!bound) goto none;
    index = 0u;
scan:;
    tags = load<U32>(base, 0);
    address = tags + index;
    test = address;
    if (U32(load<U8>(test, 0)) != flatset::deleted) goto advance;
    offset = index << 5;
    // 讀取字串鍵。growth 指向資料、slot 為剩餘長度、control 累積混合值。
    slot = offset + load<U32>(base, 4);
    test = load<U32>(slot, 0);
    control = load<U8>(slot, 11);
    mask = S32(S8(control)) < 0;
    growth = mask ? test : slot;
    test = load<U32>(slot, 4);
    slot = mask ? test : control;
    test = slot;
    if (test < 4u) {
        control = slot;
        mask = control;
        test = mask;
        goto remaining;
    }
    mask = slot - 4u;
    test = mask;
    if (test & 4u) {
        control = slot;
        goto pairs;
    }
    control = load<U32>(growth, 0) * flatset::mixer;
    control = (((control >> 24) ^ control) * flatset::mixer) ^ (slot * flatset::mixer);
    growth = growth + 4u;
    slot = mask;
pairs:;
    if (mask < 4u) goto remaining;
    do {
        mask = load<U32>(growth, 4) * flatset::mixer;
        test = ((mask >> 24) ^ mask) * flatset::mixer;
        mask = load<U32>(growth, 0) * flatset::mixer;
        control = test ^ (((((mask >> 24) ^ mask) * flatset::mixer) ^ (control * flatset::mixer)) * flatset::mixer);
        growth = growth + 8u;
        slot = slot - 8u;
        mask = slot;
        test = mask;
    } while (slot > 3u);
remaining:;
    switch ((mask - 1u)) {
        case 0: goto one;
        case 1: goto two;
        case 2: goto three;
        default: goto mixed;
    }
three:;
    control = (U32(load<U8>(growth, 2)) << 16) ^ control;
two:;
    control = (U32(load<U8>(growth, 1)) << 8) ^ control;
one:;
    control = (control ^ U32(load<U8>(growth, 0))) * flatset::mixer;
mixed:;
    mask = flatset::finishhash(control);
    // mask 已轉為鍵雜湊；保留探測起點 control，以判斷新舊槽是否同組。
    control = (mask >> 7) & bound;
    growth = control;
    test = growth;
    bits = load<U64>((control + tags), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        slot = 0u;
        growth = control;
        do {
            slot = slot + 8u;
            growth = (slot + growth) & bound;
            bits = load<U64>((tags + growth), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            more = bits;
        } while (!more);
    }
    slot = ((flatset::firstlane(bits)) + growth) & bound;
    test = slot;
    if ((((test - control) ^ (index - control)) & bound) <= 7u) {
        slot = mask & 127u;
        store<U8>(address, 0, slot);
        test = load<U32>(base, 0);
        growth = load<U32>(base, 12);
        store<U8>((test + ((growth & (index - 8u)) + (growth & 7u))), 1u, slot);
        goto advance;
    }
    // 跨組時先保留目標的舊標記；移到空槽，或交換兩筆後重試原槽。
    growth = slot + tags;
    control = U32(load<U8>(growth, 0));
    test = growth;
    growth = mask & 127u;
    store<U8>(test, 0, growth);
    test = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    store<U8>((test + ((mask & (slot - 8u)) + (mask & 7u))), 1u, growth);
    growth = load<U32>(base, 4);
    if (control == flatset::empty) {
        movetextvalue((growth + (slot << 5)), (growth + offset));
        store<U8>((load<U32>(base, 0) + index), 0u, flatset::empty);
        test = load<U32>(base, 0);
        slot = load<U32>(base, 12);
        store<U8>((test + ((slot & (index - 8u)) + (slot & 7u))), 1u, flatset::empty);
        goto advance;
    }
    movetextvalue(scratch, (growth + offset));
    growth = load<U32>(base, 4);
    slot = slot << 5;
    movetextvalue((growth + offset), (growth + slot));
    movetextvalue((load<U32>(base, 4) + slot), scratch);
    --index;
advance:;
    ++index;
    test = index;
    bound = load<U32>(base, 12);
    if (test != bound) goto scan;
    test = U32(index == 7u) ? 6u : (index - (index >> 3));
    goto update;
none:;
    test = 0u;
update:;
    store<U32>(check, 20, (test - load<U32>(base, 8)));
    clientmem::popframe(scratch, 32);
    goto retry;
grow:;
    rehashtextvalues(base, ((slot << 1) | 1u));
retry:;
    control = load<U32>(base, 0);
    probehashslot((frame + 8u), control, load<U32>(base, 12), hash);
    slot = load<U32>(frame, 8);
    growth = load<U32>(base, 20);
claim:;
    // 呼叫端負責寫入鍵值與標記，只有空槽才扣除成長額度。
    store<U32>(base, 8, (load<U32>(base, 8) + 1u));
    store<U32>(base, 20, U32(growth - U32(U32(load<U8>((slot + control), 0u)) == flatset::empty)));
    clientmem::popframe(frame, 16);
    return slot;
}

// 原函式 741
U32 recordwriters741(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, word0, word1;
    U32 word2;
    U64 value8 = 0, wide2, wide1;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, decimal2;
    F32 value13 = 0, value14 = 0, real0, real1;
    frame = clientmem::pushframe(144);
    decimal2 = load<F64>(arg2, 0);
    word2 = decimal2 < load<F64>(arg3, 0);
    value6 = word2 ? arg2 : arg3;
    if (load<U8>(value6, 89)) goto done2;
    store<U8>(value6, 89, 1u);
    value5 = frame + 24u;
    buffers1151(load<U32>(arg2, 32), arg2, arg3, value5);
    arg1 = load<U32>(arg1, 196);
    recordwriters1862(value5, arg1);
    word2 = load<U8>(frame, 120);
    value6 = word2 ? arg1 : 1u;
    arg1 = load<U32>(arg4, 844);
    if (arg1) {
        if (arg1 == arg2) goto done3;
        value5 = arg2;
        do {
            value5 = load<U32>(value5, 20);
            word1 = value5;
        } while (U32(arg2 != word1) & U32(arg1 != value5));
        if (arg2 != value5) goto done3;
        browserhooks859(arg4);
    }
    store<U32>(arg4, 848, arg2);
    store<U32>(arg4, 840, arg2);
done3:;
    value5 = 1u;
    switch ((value6 - 1u)) {
        case 0: goto done10;
        case 1: goto done9;
        case 2: goto done8;
        case 3: goto done7;
        default: goto done2;
    }
done10:;
    arg2 = load<U32>(arg4, 840);
    word0 = arg2;
    if (word0 == arg3) goto done6;
    value5 = arg3;
    do {
        value5 = load<U32>(value5, 20);
        word1 = value5;
    } while (U32(arg3 != word1) & U32(arg2 != value5));
    if (arg3 != value5) goto done6;
    value5 = 0u;
    value6 = load<U32>(arg4, 844);
    if (value6 == arg3) goto done2;
    if (!value6) goto done12;
    arg1 = arg3;
    do {
        arg1 = load<U32>(arg1, 20);
        word1 = arg1;
    } while (U32(arg3 != word1) & U32(arg1 != value6));
    if (arg1 != arg3) goto done2;
    if (arg2 == value6) goto done12;
    value5 = arg2;
    do {
        value5 = load<U32>(value5, 20);
        word1 = value5;
    } while (U32(arg2 != word1) & U32(value5 != value6));
    if (arg2 != value5) goto done12;
    value13 = load<F32>(value6, 8);
    real0 = value13 - load<F32>(arg2, 8);
    real1 = load<F32>(arg3, 12);
    value14 = load<F32>(value6, 12);
    real0 = real0 * (real1 - value14);
    real1 = value14 - load<F32>(arg2, 12);
    if (real0 == (real1 * (load<F32>(arg3, 8) - value13))) goto done12;
    arg1 = arg4 + 408u;
    word0 = frame;
    if (load<U32>(arg4, 712)) {
        word1 = value6;
        goto done15;
    }
    word2 = load<U32>(arg4, 848);
    value8 = load<U64>(word2, 8);
    store<U64>(frame, 16, value8);
    store<U64>(frame, 128, value8);
    value5 = frame + 16u;
    arg2 = clientmem::pushframe(16);
    value6 = arg1 + 300u;
    value7 = load<U32>(arg1, 304);
    if (!value7) goto done19;
    word1 = (value7 + load<U32>(value6, 0)) - 1u;
    if (load<U8>(word1, 0)) goto done19;
    value6 = load<U32>(arg1, 260);
    if (!(!value6)) {
        word1 = (load<U32>(arg1, 256) + (value6 << 3)) - 8u;
        store<U64>(word1, 0, load<U64>(value5, 0));
        goto done18;
    done19:;
        store<U32>(arg1, 400, load<U32>(arg1, 260));
        browserhooks395((arg1 + 256u), value5);
        store<U8>(arg2, 15, 0u);
        browserhooks380(value6, (arg2 + 15u));
        if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg1, 404, 0u);
        }
        store<U32>(arg1, 392, 4u);
    done18:;
        clientmem::popframe(arg2, 16);
        goto done16;
    }
    __builtin_trap();
done16:;
    word1 = load<U32>(arg4, 844);
done15:;
    value8 = load<U64>(word1, 8);
    store<U64>(word0, 8, value8);
    store<U64>(frame, 128, value8);
    arg2 = clientmem::pushframe(16);
    recordwriters387(arg1);
    browserhooks395((arg1 + 256u), (frame + 8u));
    store<U8>(arg2, 15, 1u);
    browserhooks380((arg1 + 300u), (arg2 + 15u));
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 1u));
    clientmem::popframe(arg2, 16);
    store<U32>(arg4, 840, load<U32>(arg4, 844));
done12:;
    store<U32>(arg4, 844, arg3);
    goto done6;
done9:;
    value9 = load<F64>(frame, 48);
    value10 = load<F64>(frame, 40);
    recordwriters1357((frame + 128u), arg4, arg3);
    value8 = load<U64>(frame, 128);
    recordwriters387((arg4 + 408u));
    arg1 = browserhooks421((arg4 + 664u), 2u);
    store<U64>(arg1, 8, value8);
    store<F32>(arg1, 4, F32(value9));
    store<F32>(arg1, 0, F32(value10));
    store<U8>(frame, 143, 2u);
    browserhooks380((arg4 + 708u), (frame + 143u));
    store<U32>(arg4, 804, (load<U32>(arg4, 804) | 2u));
    goto done6;
done8:;
    value9 = load<F64>(frame, 48);
    value13 = load<F32>(frame, 72);
    value10 = load<F64>(frame, 40);
    recordwriters1357((frame + 128u), arg4, arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, F32(value10))));
    wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, F32(value9)))) << (32ull & 63));
    wide2 = load<U64>(frame, 128);
    word0 = browserhooks642((arg4 + 408u), wide1, wide2, value13);
    goto done6;
done7:;
    value9 = load<F64>(frame, 48);
    value10 = load<F64>((frame + 64u), 0u);
    value11 = load<F64>(frame, 40);
    value12 = load<F64>(frame, 56);
    recordwriters1357((frame + 128u), arg4, arg3);
    value8 = load<U64>(frame, 128);
    recordwriters387((arg4 + 408u));
    arg1 = browserhooks421((arg4 + 664u), 3u);
    store<U64>(arg1, 16, value8);
    wide1 = U64(U32(__builtin_bit_cast(U32, F32(value12))));
    store<U64>(arg1, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, F32(value10)))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, F32(value11))));
    store<U64>(arg1, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, F32(value9)))) << (32ull & 63))));
    store<U8>(frame, 143, 4u);
    browserhooks380((arg4 + 708u), (frame + 143u));
    store<U32>(arg4, 804, (load<U32>(arg4, 804) | 8u));
done6:;
    value5 = 1u;
done2:;
    clientmem::popframe(frame, 144);
    return value5;
}

// 原函式 743
U32 writefourdigits(U32 dest, U32 value) {
    const U32 high = udiv(value, 100u);
    store<U16>(dest, 0, decimalpair(high));
    dest += 2u;
    store<U16>(dest, 0, decimalpair(value - high * 100u));
    return dest + 2u;
}

// 原函式 751
U32 recordwriters751(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0;
    F64 value11 = 0, decimal2;
    value7 = load<U32>(arg1, 0);
    value9 = load<U32>(arg2, 0);
    if (S32(value9) > 0) {
        value6 = load<U32>(value7, 64);
        word0 = value6 + 40u;
        goto done6;
    }
    value6 = load<U32>(value7, 44);
    word0 = value6 + 60u;
done6:;
    value8 = load<U32>(word0, 0);
    if (value8) {
        arg2 = value8;
        do {
            value5 = value4;
            arg2 = load<U32>(arg2, 200);
            if (!arg2) goto done10;
            value4 = value5 + 1u;
        } while (arg2 != value8);
    done10:;
        if (value5 < 2u) goto done5;
        arg2 = 0u;
        if (!arg4) goto done3;
        goto done2;
    }
    arg2 = 0u;
    value11 = load<F64>(value6, 0);
    if (U32(value11 != 0.0) & U32(value11 != 1.0)) goto done3;
    word0 = load<U32>(value6, 20);
    value4 = load<U32>(word0, 16);
    value8 = load<U32>(value4, 32);
    if (S32(value9) > 0) {
        if (load<F64>(value4, 0) == 1.0) goto done3;
        word0 = value4 + 64u;
        goto done4;
    }
    word0 = value4 + 44u;
    goto done4;
done5:;
    arg2 = load<U32>(value8, 200);
    if (!arg2) {
        return 0u;
    }
    value4 = load<U32>(arg2, 208);
    value8 = load<U32>(value4, 32);
    value6 = value4;
    word0 = arg2 + 212u;
done4:;
    value5 = word0;
    arg2 = 0u;
    value5 = load<U32>(value5, 0);
    word0 = value5;
    if (!word0) goto done3;
    decimal2 = load<F64>(value4, 0);
    value10 = decimal2 < load<F64>(value5, 0);
    if ((value10 ? 1u : 4294967295u) != value9) {
        if (!arg4) goto done3;
        goto done2;
    }
    if (S32(value9) < 0) {
        value7 = load<U32>(value7, 44);
    }
    value5 = value10 ? value4 : value5;
    word0 = load<U32>(value5, 76);
    if (word0 == load<U32>(value7, 76)) {
        word0 = load<U32>(value5, 80);
        if (word0 == load<U32>(value7, 80)) goto done15;
    }
    if (!arg4) goto done3;
    goto done2;
done15:;
    store<U32>(arg1, 0, value4);
    if (arg3) {
        store<U32>(arg3, 0, value5);
    }
    arg2 = value8;
done3:;
    return arg2;
done2:;
    store<U32>(arg4, 0, value6);
    return 0u;
}

// 原函式 761
void recordwriters761(U32 input) {
    if (!load<U8>(5338384u, 0)) {
        store<U64>(5338344u, 0, 4294967405ull);
        store<U8>(5338340u, 0, 1u);
        store<U32>(5338312u, 0, 1u);
        store<U8>(5338308u, 0, 98u);
        store<U32>(5338304u, 0, 20u);
        store<U8>(5338300u, 0, 94u);
        store<U8>(5338296u, 0, 2u);
        store<U64>(5338256u, 0, 4294967333ull);
        store<U8>(5338252u, 0, 1u);
        store<U64>(5338212u, 0, 42949673066ull);
        store<U8>(5338208u, 0, 1u);
        store<U64>(5338168u, 0, 4294967310ull);
        store<U8>(5338164u, 0, 1u);
        store<U32>(5338136u, 0, 1u);
        store<U8>(5338132u, 0, 2u);
        store<U32>(5338128u, 0, 1u);
        store<U8>(5338124u, 0, 21u);
        store<U8>(5338120u, 0, 2u);
        store<U64>(5338080u, 0, 4294967390ull);
        store<U8>(5338076u, 0, 1u);
        store<U64>(5338036u, 0, 8589934690ull);
        store<U8>(5338032u, 0, 1u);
        store<U64>(5337992u, 0, 4294967390ull);
        store<U8>(5337988u, 0, 1u);
        store<U64>(5337948u, 0, 4294967365ull);
        store<U8>(5337944u, 0, 1u);
        store<U32>(5337916u, 0, 1u);
        store<U8>(5337912u, 0, 33u);
        store<U32>(5337908u, 0, 1u);
        store<U8>(5337904u, 0, 69u);
        store<U8>(5337900u, 0, 2u);
        store<U64>(5337860u, 0, 12884901957ull);
        store<U8>(5337856u, 0, 1u);
        store<U64>(5337816u, 0, 4294967367ull);
        store<U8>(5337812u, 0, 1u);
        store<U32>(5337792u, 0, 1u);
        store<U8>(5337788u, 0, 79u);
        store<U32>(5337784u, 0, 1u);
        store<U8>(5337780u, 0, 94u);
        store<U32>(5337776u, 0, 1u);
        store<U8>(5337772u, 0, 29u);
        store<U8>(5337768u, 0, 3u);
        store<U64>(5337728u, 0, 4294967334ull);
        store<U8>(5337724u, 0, 1u);
        store<U32>(5337696u, 0, 1u);
        store<U8>(5337692u, 0, 2u);
        store<U32>(5337688u, 0, 1u);
        store<U8>(5337684u, 0, 5u);
        store<U8>(5337680u, 0, 2u);
        store<U64>(5337640u, 0, 4294967396ull);
        store<U8>(5337636u, 0, 1u);
        store<U32>(5337608u, 0, 1u);
        store<U8>(5337604u, 0, 55u);
        store<U32>(5337600u, 0, 1u);
        store<U8>(5337596u, 0, 17u);
        store<U8>(5337592u, 0, 2u);
        store<U64>(5337552u, 0, 4294967392ull);
        store<U8>(5337548u, 0, 1u);
        store<U64>(5337508u, 0, 12884901909ull);
        store<U8>(5337504u, 0, 1u);
        store<U64>(5337464u, 0, 4294967373ull);
        store<U8>(5337460u, 0, 1u);
        store<U64>(5337420u, 0, 429496729600003ull);
        store<U8>(5337416u, 0, 1u);
        store<U64>(5337376u, 0, 64424509443ull);
        store<U8>(5337372u, 0, 1u);
        store<U64>(5337332u, 0, 4294967373ull);
        store<U8>(5337328u, 0, 1u);
        store<U64>(5337288u, 0, 4294967395ull);
        store<U8>(5337284u, 0, 1u);
        store<U32>(5337256u, 0, 1u);
        store<U8>(5337252u, 0, 39u);
        store<U32>(5337248u, 0, 1u);
        store<U8>(5337244u, 0, 22u);
        store<U8>(5337240u, 0, 2u);
        store<U64>(5337200u, 0, 8589934614ull);
        store<U8>(5337196u, 0, 1u);
        store<U64>(5337156u, 0, 4294967395ull);
        store<U8>(5337152u, 0, 1u);
        store<U64>(5337112u, 0, 8589934614ull);
        store<U8>(5337108u, 0, 1u);
        store<U64>(5337068u, 0, 4294967345ull);
        store<U8>(5337064u, 0, 1u);
        store<U64>(5337024u, 0, 4294967309ull);
        store<U8>(5337020u, 0, 1u);
        store<U64>(5336980u, 0, 42949673008ull);
        store<U8>(5336976u, 0, 1u);
        store<U64>(5336936u, 0, 4294967375ull);
        store<U8>(5336932u, 0, 1u);
        store<U64>(5336892u, 0, 4294967322ull);
        store<U8>(5336888u, 0, 1u);
        store<U64>(5336848u, 0, 4294967322ull);
        store<U8>(5336844u, 0, 1u);
        store<U64>(5336804u, 0, 4294967375ull);
        store<U8>(5336800u, 0, 1u);
        store<U64>(5336760u, 0, 8589934693ull);
        store<U8>(5336756u, 0, 1u);
        store<U32>(5336736u, 0, 1u);
        store<U8>(5336732u, 0, 79u);
        store<U32>(5336728u, 0, 1u);
        store<U8>(5336724u, 0, 69u);
        store<U32>(5336720u, 0, 1u);
        store<U8>(5336716u, 0, 55u);
        store<U8>(5336712u, 0, 3u);
        store<U64>(5336672u, 0, 8589934687ull);
        store<U8>(5336668u, 0, 1u);
        store<U32>(5336640u, 0, 1u);
        store<U8>(5336636u, 0, 69u);
        store<U32>(5336632u, 0, 1u);
        store<U8>(5336628u, 0, 9u);
        store<U8>(5336624u, 0, 2u);
        store<U8>(5338384u, 0, 1u);
    }
    store<U32>(input, 4, 20u);
    store<U32>(input, 0, 5336624u);
}

// 原函式 762
void recordwriters762(U32 arg1, F64 arg2) {
    U64 value2 = 0, value3 = 0, value4 = 0, wide0;
    U32 frame = 0, value6 = 0, word3, word4;
    frame = clientmem::pushframe(16);
    value3 = __builtin_bit_cast(U64, arg2);
    value2 = value3 & 9223372036854775807ull;
    if ((value2 - 4503599627370496ull) <= 9214364837600034815ull) {
        value4 = value2 << (60ull & 63);
        wide0 = (value2 >> (4ull & 63)) + 4323455642275676160ull;
        goto done2;
    }
    if (value2 >= 9218868437227405312ull) {
        value4 = value3 << (60ull & 63);
        wide0 = (value3 >> (4ull & 63)) | 9223090561878065152ull;
        goto done2;
    }
    if (!value2) {
        wide0 = 0ull;
        goto done2;
    }
    word3 = U32(__builtin_clzg(U32(value3), 32)) + 32u;
    word4 = __builtin_clzg((U32((value2 >> (32ull & 63)))), 32);
    value6 = U32(value2 < 4294967296ull) ? word3 : word4;
    recordwriters613(frame, value2, 0ull, (value6 + 49u));
    value4 = load<U64>(frame, 0);
    wide0 = (load<U64>(frame, 8) ^ 281474976710656ull) | ((U64((15372u - value6))) << (48ull & 63));
done2:;
    value2 = wide0;
    store<U64>(arg1, 0, value4);
    store<U64>(arg1, 8, (value2 | (value3 & 9223372036854775808ull)));
    clientmem::popframe(frame, 16);
}

// 原函式 772
U32 recordwriters772() {
    U32 frame = 0, word0;
    U64 value1 = 0, wide0, wide1;
    frame = clientmem::pushframe(16);
    if (!load<U8>(6567944u, 0)) {
        store<U8>(6567944u, 0, 1u);
        if (!browserhooks1139(6567952u)) {
            store<U8>(6567968u, 0, 1u);
            goto done4;
        }
        browserhooks1138(6567976u);
    }
    if (!(!load<U8>(6567968u, 0))) {
    done4:;
        word0 = browserhooks1139(frame);
        word0 = load<U32>(frame, 8);
        word0 = word0 - load<U32>(6567960u, 0);
        wide0 = U64(sdiv<S32>(word0, 1000000u));
        wide1 = load<U64>(frame, 0);
        wide0 = wide0 + ((wide1 - load<U64>(6567952u, 0)) * 1000ull);
        goto done2;
    }
    browserhooks1138(frame);
    word0 = load<U32>(frame, 8);
    word0 = word0 - load<U32>(6567984u, 0);
    wide0 = U64(sdiv<S32>(word0, 1000u));
    wide1 = load<U64>(frame, 0);
    wide0 = wide0 + ((wide1 - load<U64>(6567976u, 0)) * 1000ull);
done2:;
    value1 = wide0;
    clientmem::popframe(frame, 16);
    return U32(value1);
}

// 原函式 775
void recordwriters775(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    U64 wide1;
    arg1 = clientmem::pushframe(16);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 28);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg1, 0, U64(__builtin_rotateleft64(wide1, 32ull)));
    browserhooks436(377009u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 777
void recordwriters777(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 real0, real1, real2, real3;
    frame = clientmem::pushframe(32);
    value5 = load<U32>(arg1, 8);
    value2 = load<U32>(arg1, 0);
    value4 = load<U32>(value2, 0) + 1u;
    store<U32>(value2, 0, value4);
    value7 = load<U32>(arg1, 4);
    value6 = value7 + (value4 * 40u);
    value2 = value6;
    word0 = value2;
    switch ((load<U32>(value5, 36) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value8 = load<F32>(value2, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value8 = load<F32>(value2, 40);
    real0 = real0 - (value8 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 12);
    real0 = load<F32>(word0, 0);
    value8 = load<F32>(value2, 40);
    real0 = real0 - value8;
done2:;
    value15 = real0;
    value5 = value7 + (value4 * 40u);
    value9 = load<F32>((value5 + 44u), 0u);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
    value2 = load<U32>(arg1, 16);
    value11 = load<F32>(value2, 28);
    real0 = value11;
    value12 = value15 + load<F32>(value2, 44);
    real1 = value12;
    value13 = load<F32>(value6, 24);
    real3 = value13;
    if (real0 > (real1 + (U32(value8 < value13) ? value8 : real3))) goto done6;
    if ((value11 + load<F32>(value2, 36)) < value12) goto done6;
    value8 = load<F32>(value2, 32);
    real0 = value8;
    value11 = load<F32>(value6, 28);
    real1 = U32(value9 < value11) ? value9 : value11;
    value11 = load<F32>(value2, 48) + value10;
    real2 = value11;
    if (real0 > (real1 + real2)) goto done6;
    if ((value8 + load<F32>(value2, 40)) < value11) goto done6;
    value2 = load<U32>(value2, 24);
    value14 = load<F32>(value2, 20);
    value17 = value14 * 0.0f;
    value8 = load<F32>(value2, 4);
    value9 = load<F32>(value2, 12);
    value11 = value17 + ((value8 * 0.0f) + value9);
    store<F32>((value2 + 12u), 0u, value11);
    value18 = load<F32>(value2, 16);
    value19 = value18 * 0.0f;
    value12 = load<F32>(value2, 0);
    value13 = load<F32>(value2, 8);
    value16 = value19 + ((value12 * 0.0f) + value13);
    store<F32>(value2, 8, value16);
    value14 = value14 + ((value8 * value15) + (value10 * value9));
    store<F32>(value2, 20, value14);
    value10 = value18 + ((value12 * value15) + (value10 * value13));
    store<F32>(value2, 16, value10);
    value8 = value17 + (value8 + (value9 * 0.0f));
    store<F32>(value2, 4, value8);
    value9 = value19 + (value12 + (value13 * 0.0f));
    store<F32>(value2, 0, value9);
    store<U64>(frame, 24, load<U64>(value2, 16));
    store<U64>(frame, 16, load<U64>(value2, 8));
    store<U64>(frame, 8, load<U64>(value2, 0));
    store<U8>(value2, 48, 1u);
    value12 = value8 * 0.0f;
    value13 = value11 * 0.0f;
    store<F32>(value2, 20, (value14 + (value12 + value13)));
    value17 = value9 * 0.0f;
    value18 = value16 * 0.0f;
    store<F32>(value2, 16, (value10 + (value17 + value18)));
    value14 = value14 * 0.0f;
    store<F32>(value2, 12, (value14 + (value12 + value11)));
    value10 = value10 * 0.0f;
    store<F32>(value2, 8, (value10 + (value17 + value16)));
    store<F32>(value2, 4, (value14 + (value8 + value13)));
    store<F32>(value2, 0, (value10 + (value9 + value18)));
    paths401(arg2, value2);
    store<U64>(value2, 16, load<U64>(frame, 24));
    store<U64>(value2, 8, load<U64>(frame, 16));
    store<U64>(value2, 0, load<U64>(frame, 8));
    store<U8>(value2, 48, 1u);
    word0 = load<U32>(arg1, 20);
    value10 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 24);
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value13 = -value15;
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value8 * value13) - (value10 * value15))));
    value16 = load<F32>(arg2, 20);
    value14 = value16 * 0.0f;
    value9 = load<F32>(arg2, 4);
    value11 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value14 + ((value9 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value15 + (value8 * 0.0f))));
    store<F32>(arg2, 0, (value12 + (value8 + (value15 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value9 * value13) - (value11 * value10))));
    store<F32>(arg2, 4, (value14 + (value9 + (value11 * 0.0f))));
    value9 = load<F32>(value5, 44);
    value4 = load<U32>(arg1, 20);
    value10 = load<F32>(value4, 0);
done6:;
    store<F32>(value4, 0, (value9 + value10));
    clientmem::popframe(frame, 32);
}

// 原函式 779
void ensurefoldedpair(U32 out, U32 base, U32 key) {
    slotmaps::ensure<flatset::layout::foldedpair>(out, base, key);
}

// 原函式 781
void recordwriters781(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    U32 word0;
    U64 value26 = 0, value27 = 0, value28 = 0;
    frame = clientmem::pushframe(4784);
    store<U32>(frame, 16, 443412u);
    store<U16>(frame, 8, arg2);
    owners424((frame + 20u));
    store<U32>(frame, 455, 0u);
    store<U32>(frame, 452, 0u);
    store<U32>(frame, 640, 0u);
    store<U32>(frame, 592, 0u);
    store<U64>(frame, 584, 0ull);
    store<U32>(frame, 536, 0u);
    store<U64>(frame, 528, 0ull);
    store<U32>(frame, 480, 0u);
    store<U64>(frame, 472, 0ull);
    store<U32>(frame, 464, 4294967295u);
    store<U8>(frame, 461, 0u);
    store<U16>(frame, 459, 257u);
    store<U8>(frame, 676, 1u);
    store<U32>(frame, 672, 4294967295u);
    store<U8>(frame, 668, 0u);
    store<U8>(frame, 664, 0u);
    store<U8>(frame, 660, 0u);
    store<U64>(frame, 652, 3212836864ull);
    store<U16>(frame, 644, 256u);
    store<U16>(frame, 648, 257u);
    store<U32>(frame, 16, 4428252u);
    value6 = frame + 680u;
    store<U32>(value6, 0, 5989544u);
    store<U32>(frame, 688, 0u);
    value3 = load<U32>(5989552u, 0);
    store<U32>(frame, 684, value3);
    store<U32>(5989544u, 0, (load<U32>(5989544u, 0) + 1u));
    if (!load<U32>(5989548u, 0)) {
        store<U32>(5989548u, 0, value6);
    }
    if (value3) {
        store<U32>(value3, 8, value6);
    }
    value3 = frame + 16u;
    store<U32>(5989552u, 0, value6);
    store<U8>(frame, 708, 0u);
    store<U8>(frame, 700, 0u);
    store<U8>(frame, 696, 0u);
    store<U8>(frame, 692, 0u);
    store<U8>(frame, 768, 0u);
    store<U8>(frame, 760, 0u);
    store<U8>(frame, 756, 0u);
    store<U8>(frame, 752, 0u);
    store<U32>(frame, 748, 0u);
    store<U64>(frame, 740, 4294967296ull);
    store<U64>(frame, 732, 4719772410523796111ull);
    store<U16>(frame, 728, 0u);
    store<U32>(frame, 724, 16777215u);
    store<U8>(frame, 712, 0u);
    store<U16>(frame, 772, 30770u);
    store<U8>(frame, 804, 0u);
    store<U8>(frame, 808, 0u);
    store<U8>(frame, 812, 0u);
    store<U8>(frame, 820, 0u);
    store<U32>(frame, 784, 16777215u);
    store<U16>(frame, 788, 0u);
    store<U64>(frame, 792, 4719772410523796111ull);
    store<U32>(frame, 800, 0u);
    store<U8>(frame, 723, 0u);
    store<U8>(frame, 783, 2u);
    store<U8>(frame, 774, 0u);
    store<U8>(frame, 835, 0u);
    store<U8>(frame, 888, 0u);
    store<U32>(frame, 884, 0u);
    store<U64>(frame, 844, 4719772410523796111ull);
    store<U16>(frame, 840, 0u);
    store<U32>(frame, 836, 16777215u);
    store<U8>(frame, 824, 0u);
    store<U64>(frame, 864, 0ull);
    store<U64>(frame, 872, 0ull);
    store<U8>(frame, 880, 0u);
    store<U64>(frame, 892, 0ull);
    store<U64>(frame, 900, 0ull);
    store<U64>(frame, 908, 0ull);
    store<U64>(frame, 913, 0ull);
    store<U64>(frame, 852, 0ull);
    store<U16>(frame, 860, 0u);
    if (U32(load<U8>(frame, 656)) == (arg2 & 255u)) {
        if (U32(load<U8>(frame, 657)) == ((arg2 & 65280u) >> 8)) goto done4;
    }
    store<U8>(frame, 676, 1u);
    store<U16>(frame, 656, arg2);
    store<U32>(frame, 652, 3212836864u);
done4:;
    store<U8>(frame, 936, 0u);
    store<U64>(frame, 944, 1ull);
    store<U8>(frame, 928, 0u);
    store<U8>(frame, 676, 1u);
    store<U32>(frame, 652, 1114636288u);
    store<U16>(frame, 2848, U32(load<U16>(frame, 8)));
    value12 = recordwriters367((frame + 2856u), value3);
    store<U32>(value12, 0, 4428252u);
    store<U16>((frame + 3484u), 0u, U32(load<U16>(frame, 644)));
    value7 = load<U32>(frame, 672);
    value26 = load<U64>(frame, 664);
    value27 = load<U64>(frame, 656);
    value28 = load<U64>(frame, 648);
    value3 = load<U32>(frame, 684);
    store<U32>((frame + 3524u), 0u, value3);
    value5 = load<U32>(frame, 688);
    store<U32>((frame + 3528u), 0u, value5);
    value8 = frame + 3520u;
    value4 = load<U32>(frame, 680);
    store<U32>(value8, 0, value4);
    store<U8>((frame + 3516u), 0u, U32(load<U8>(frame, 676)));
    store<U64>((frame + 3496u), 0u, value27);
    store<U64>((frame + 3504u), 0u, value26);
    store<U32>((frame + 3512u), 0u, value7);
    store<U64>(frame, 3488, value28);
    if (value5) {
        store<U32>(value5, 4, value8);
        value3 = load<U32>(frame, 3524);
    }
    if (value3) {
        store<U32>(value3, 8, value8);
    }
    value3 = frame + 3488u;
    if (!value4) goto done8;
    if (value6 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value8);
    }
    if (load<U32>(value4, 8) != value6) goto done8;
    store<U32>(value4, 8, value8);
done8:;
    store<U32>(frame, 688, 0u);
    store<U64>(frame, 680, 0ull);
    value10 = frame + 3532u;
    store<U64>(value10, 0, load<U64>(frame, 692));
    store<U64>((frame + 3540u), 0u, load<U64>(frame, 700));
    store<U8>((frame + 3548u), 0u, U32(load<U8>(frame, 708)));
    store<U32>((frame + 3560u), 0u, load<U32>(frame, 720));
    value5 = frame + 3552u;
    store<U64>(value5, 0, load<U64>(frame, 712));
    store<U64>(frame, 712, 0ull);
    store<U32>(frame, 720, 0u);
    store<U64>((frame + 3572u), 0u, load<U64>(frame, 732));
    value17 = frame + 3564u;
    store<U64>(value17, 0, load<U64>(frame, 724));
    store<U32>((frame + 3588u), 0u, load<U32>(frame, 748));
    value18 = frame + 3580u;
    store<U64>(value18, 0, load<U64>(frame, 740));
    store<U8>((frame + 3608u), 0u, U32(load<U8>(frame, 768)));
    store<U64>((frame + 3600u), 0u, load<U64>(frame, 760));
    value13 = frame + 3592u;
    store<U64>(value13, 0, load<U64>(frame, 752));
    store<U32>((frame + 3620u), 0u, load<U32>(frame, 780));
    value7 = frame + 3612u;
    store<U64>(value7, 0, load<U64>(frame, 772));
    store<U64>(frame, 772, 0ull);
    store<U32>(frame, 780, 0u);
    value26 = load<U64>(frame, 792);
    value27 = load<U64>(frame, 784);
    store<F32>((frame + 3640u), 0u, load<F32>(frame, 800));
    store<U64>((frame + 3632u), 0u, value26);
    value19 = frame + 3624u;
    store<U64>(value19, 0, value27);
    value14 = frame + 3644u;
    store<U64>(value14, 0, load<U64>(frame, 804));
    store<U64>((frame + 3652u), 0u, load<U64>(frame, 812));
    store<U8>((frame + 3660u), 0u, U32(load<U8>(frame, 820)));
    value9 = frame + 3664u;
    store<U64>(value9, 0, load<U64>(frame, 824));
    store<U32>((frame + 3672u), 0u, load<U32>(frame, 832));
    store<U32>(frame, 832, 0u);
    store<U64>(frame, 824, 0ull);
    store<U64>((frame + 3684u), 0u, load<U64>(frame, 844));
    value20 = frame + 3676u;
    store<U64>(value20, 0, load<U64>(frame, 836));
    store<F32>((frame + 3692u), 0u, load<F32>(frame, 852));
    value6 = load<U32>(frame, 856);
    store<U32>(frame, 856, 0u);
    store<U32>((frame + 3696u), 0u, value6);
    value11 = frame + 3700u;
    store<U64>(value11, 0, load<U64>(frame, 860));
    store<U64>((frame + 3708u), 0u, load<U64>(frame, 868));
    store<U64>((frame + 3716u), 0u, load<U64>(frame, 876));
    store<U64>((frame + 3721u), 0u, load<U64>(frame, 881));
    store<U32>((frame + 3732u), 0u, load<U32>(frame, 892));
    store<U32>((frame + 3736u), 0u, load<U32>(frame, 896));
    store<U32>(frame, 896, 0u);
    value6 = load<U32>(frame, 900);
    store<U32>(frame, 900, 0u);
    store<U32>((frame + 3740u), 0u, value6);
    store<U32>(frame, 892, 0u);
    store<U16>((frame + 3760u), 0u, U32(load<U16>(frame, 920)));
    store<U64>((frame + 3752u), 0u, load<U64>(frame, 912));
    value15 = frame + 3744u;
    store<U64>(value15, 0, load<U64>(frame, 904));
    store<U64>((frame + 3784u), 0u, load<U64>(frame, 944));
    store<U64>((frame + 3776u), 0u, load<U64>(frame, 936));
    store<U64>(frame, 3768, load<U64>(frame, 928));
    store<U16>(frame, 952, U32(load<U16>(frame, 2848)));
    value22 = recordwriters367((frame + 960u), value12);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 1588u), 0u, U32(load<U16>(frame, 3484)));
    value16 = load<U32>(value3, 24);
    value26 = load<U64>(value3, 16);
    value27 = load<U64>(value3, 8);
    value28 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 3524);
    store<U32>((frame + 1628u), 0u, value3);
    value12 = load<U32>(frame, 3528);
    store<U32>((frame + 1632u), 0u, value12);
    value6 = frame + 1624u;
    value4 = load<U32>(frame, 3520);
    store<U32>(value6, 0, value4);
    store<U8>((frame + 1620u), 0u, U32(load<U8>(frame, 3516)));
    store<U64>((frame + 1600u), 0u, value27);
    store<U64>((frame + 1608u), 0u, value26);
    store<U32>((frame + 1616u), 0u, value16);
    store<U64>(frame, 1592, value28);
    if (value12) {
        store<U32>(value12, 4, value6);
        value3 = load<U32>(frame, 1628);
    }
    if (value3) {
        store<U32>(value3, 8, value6);
    }
    value3 = frame + 1592u;
    value12 = frame + 3768u;
    if (!value4) goto done12;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value6);
    }
    if (load<U32>(value4, 8) != value8) goto done12;
    store<U32>(value4, 8, value6);
done12:;
    store<U32>(frame, 3528, 0u);
    store<U64>(frame, 3520, 0ull);
    value16 = frame + 1636u;
    store<U64>(value16, 0, load<U64>(value10, 0));
    store<U64>((frame + 1644u), 0u, load<U64>(value10, 8));
    store<U8>((frame + 1652u), 0u, U32(load<U8>(value10, 16)));
    store<U32>((frame + 1664u), 0u, load<U32>(value5, 8));
    value10 = frame + 1656u;
    store<U64>(value10, 0, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    store<U64>((frame + 1676u), 0u, load<U64>(value17, 8));
    value21 = frame + 1668u;
    store<U64>(value21, 0, load<U64>(value17, 0));
    store<U32>((frame + 1692u), 0u, load<U32>(value18, 8));
    value23 = frame + 1684u;
    store<U64>(value23, 0, load<U64>(value18, 0));
    store<U8>((frame + 1712u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 1704u), 0u, load<U64>(value13, 8));
    value17 = frame + 1696u;
    store<U64>(value17, 0, load<U64>(value13, 0));
    store<U32>((frame + 1724u), 0u, load<U32>(value7, 8));
    value5 = frame + 1716u;
    store<U64>(value5, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 1744u), 0u, load<F32>(frame, 3640));
    store<U64>((frame + 1736u), 0u, value26);
    value18 = frame + 1728u;
    store<U64>(value18, 0, value27);
    value13 = frame + 1748u;
    store<U64>(value13, 0, load<U64>(value14, 0));
    store<U64>((frame + 1756u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 1764u), 0u, U32(load<U8>(value14, 16)));
    value7 = frame + 1768u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U32>((frame + 1776u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value26 = load<U64>(value20, 8);
    value27 = load<U64>(value20, 0);
    store<F32>((frame + 1796u), 0u, load<F32>(frame, 3692));
    store<U64>((frame + 1788u), 0u, value26);
    value19 = frame + 1780u;
    store<U64>(value19, 0, value27);
    store<U32>((frame + 1800u), 0u, load<U32>(frame, 3696));
    store<U32>(frame, 3696, 0u);
    value9 = frame + 1804u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>((frame + 1812u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 1820u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 1825u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 1836u), 0u, load<U32>(frame, 3732));
    store<U32>((frame + 1840u), 0u, load<U32>(frame, 3736));
    store<U32>((frame + 1844u), 0u, load<U32>(frame, 3740));
    store<U32>(frame, 3732, 0u);
    store<U32>(frame, 3736, 0u);
    store<U32>(frame, 3740, 0u);
    store<U16>((frame + 1864u), 0u, U32(load<U16>(value15, 16)));
    store<U64>((frame + 1856u), 0u, load<U64>(value15, 8));
    value14 = frame + 1848u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U64>((frame + 1888u), 0u, load<U64>(value12, 16));
    store<U64>((frame + 1880u), 0u, load<U64>(value12, 8));
    store<U64>(frame, 1872, load<U64>(value12, 0));
    word0 = indirect384((frame + 2848u));
    store<U16>(frame, 3832, U32(load<U16>(frame, 952)));
    value22 = recordwriters367((frame + 3840u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 4468u), 0u, U32(load<U16>(frame, 1588)));
    value15 = load<U32>(value3, 24);
    value26 = load<U64>(value3, 16);
    value27 = load<U64>(value3, 8);
    value28 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 1628);
    store<U32>((frame + 4508u), 0u, value3);
    value11 = load<U32>(frame, 1632);
    store<U32>((frame + 4512u), 0u, value11);
    value8 = frame + 4504u;
    value4 = load<U32>(frame, 1624);
    store<U32>(value8, 0, value4);
    store<U8>((frame + 4500u), 0u, U32(load<U8>(frame, 1620)));
    store<U64>((frame + 4480u), 0u, value27);
    store<U64>((frame + 4488u), 0u, value26);
    store<U32>((frame + 4496u), 0u, value15);
    store<U64>(frame, 4472, value28);
    if (value11) {
        store<U32>(value11, 4, value8);
        value3 = load<U32>(frame, 4508);
    }
    if (value3) {
        store<U32>(value3, 8, value8);
    }
    value3 = frame + 4472u;
    value15 = frame + 1872u;
    if (!value4) goto done16;
    if (value6 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value8);
    }
    if (load<U32>(value4, 8) != value6) goto done16;
    store<U32>(value4, 8, value8);
done16:;
    store<U32>(frame, 1632, 0u);
    store<U64>(frame, 1624, 0ull);
    value12 = frame + 4516u;
    store<U64>(value12, 0, load<U64>(value16, 0));
    store<U64>((frame + 4524u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 4532u), 0u, U32(load<U8>(value16, 16)));
    store<U32>((frame + 4544u), 0u, load<U32>(value10, 8));
    value11 = frame + 4536u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    store<U64>((frame + 4556u), 0u, load<U64>(value21, 8));
    value20 = frame + 4548u;
    store<U64>(value20, 0, load<U64>(value21, 0));
    store<U32>((frame + 4572u), 0u, load<U32>(value23, 8));
    value21 = frame + 4564u;
    store<U64>(value21, 0, load<U64>(value23, 0));
    store<U8>((frame + 4592u), 0u, U32(load<U8>(value17, 16)));
    store<U64>((frame + 4584u), 0u, load<U64>(value17, 8));
    value16 = frame + 4576u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U32>((frame + 4604u), 0u, load<U32>(value5, 8));
    value10 = frame + 4596u;
    store<U64>(value10, 0, load<U64>(value5, 0));
    store<U64>(value5, 0, 0ull);
    store<U32>(value5, 8, 0u);
    value26 = load<U64>(value18, 8);
    value27 = load<U64>(value18, 0);
    store<F32>((frame + 4624u), 0u, load<F32>(frame, 1744));
    store<U64>((frame + 4616u), 0u, value26);
    value18 = frame + 4608u;
    store<U64>(value18, 0, value27);
    value17 = frame + 4628u;
    store<U64>(value17, 0, load<U64>(value13, 0));
    store<U64>((frame + 4636u), 0u, load<U64>(value13, 8));
    store<U8>((frame + 4644u), 0u, U32(load<U8>(value13, 16)));
    value5 = frame + 4648u;
    store<U64>(value5, 0, load<U64>(value7, 0));
    store<U32>((frame + 4656u), 0u, load<U32>(value7, 8));
    store<U32>(value7, 8, 0u);
    store<U64>(value7, 0, 0ull);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 4676u), 0u, load<F32>(frame, 1796));
    store<U64>((frame + 4668u), 0u, value26);
    value19 = frame + 4660u;
    store<U64>(value19, 0, value27);
    store<U32>((frame + 4680u), 0u, load<U32>(frame, 1800));
    store<U32>(frame, 1800, 0u);
    value7 = frame + 4684u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>((frame + 4692u), 0u, load<U64>(value9, 8));
    store<U64>((frame + 4700u), 0u, load<U64>(value9, 16));
    store<U64>((frame + 4705u), 0u, load<U64>(value9, 21));
    store<U32>((frame + 4716u), 0u, load<U32>(frame, 1836));
    store<U32>((frame + 4720u), 0u, load<U32>(frame, 1840));
    store<U32>((frame + 4724u), 0u, load<U32>(frame, 1844));
    store<U32>(frame, 1836, 0u);
    store<U32>(frame, 1840, 0u);
    store<U32>(frame, 1844, 0u);
    store<U16>((frame + 4744u), 0u, U32(load<U16>(value14, 16)));
    store<U64>((frame + 4736u), 0u, load<U64>(value14, 8));
    value13 = frame + 4728u;
    store<U64>(value13, 0, load<U64>(value14, 0));
    store<U64>((frame + 4768u), 0u, load<U64>(value15, 16));
    store<U64>((frame + 4760u), 0u, load<U64>(value15, 8));
    store<U64>(frame, 4752, load<U64>(value15, 0));
    store<U16>(frame, 2848, U32(load<U16>(frame, 3832)));
    value22 = recordwriters367((frame + 2856u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 3484u), 0u, U32(load<U16>(frame, 4468)));
    value14 = load<U32>(value3, 24);
    value26 = load<U64>(value3, 16);
    value27 = load<U64>(value3, 8);
    value28 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 4508);
    store<U32>((frame + 3524u), 0u, value3);
    value9 = load<U32>(frame, 4512);
    store<U32>((frame + 3528u), 0u, value9);
    value6 = frame + 3520u;
    value4 = load<U32>(frame, 4504);
    store<U32>(value6, 0, value4);
    store<U8>((frame + 3516u), 0u, U32(load<U8>(frame, 4500)));
    store<U64>((frame + 3496u), 0u, value27);
    store<U64>((frame + 3504u), 0u, value26);
    store<U32>((frame + 3512u), 0u, value14);
    store<U64>(frame, 3488, value28);
    if (value9) {
        store<U32>(value9, 4, value6);
        value3 = load<U32>(frame, 3524);
    }
    if (value3) {
        store<U32>(value3, 8, value6);
    }
    value3 = frame + 3488u;
    value14 = frame + 4752u;
    if (!value4) goto done20;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value6);
    }
    if (load<U32>(value4, 8) != value8) goto done20;
    store<U32>(value4, 8, value6);
done20:;
    store<U32>(frame, 4512, 0u);
    store<U64>(frame, 4504, 0ull);
    value15 = frame + 3532u;
    store<U64>(value15, 0, load<U64>(value12, 0));
    store<U64>((frame + 3540u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 3548u), 0u, U32(load<U8>(value12, 16)));
    store<U32>((frame + 3560u), 0u, load<U32>(value11, 8));
    value9 = frame + 3552u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    store<U64>((frame + 3572u), 0u, load<U64>(value20, 8));
    value23 = frame + 3564u;
    store<U64>(value23, 0, load<U64>(value20, 0));
    store<U32>((frame + 3588u), 0u, load<U32>(value21, 8));
    value20 = frame + 3580u;
    store<U64>(value20, 0, load<U64>(value21, 0));
    store<U8>((frame + 3608u), 0u, U32(load<U8>(value16, 16)));
    store<U64>((frame + 3600u), 0u, load<U64>(value16, 8));
    value12 = frame + 3592u;
    store<U64>(value12, 0, load<U64>(value16, 0));
    store<U32>((frame + 3620u), 0u, load<U32>(value10, 8));
    value11 = frame + 3612u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>(value10, 0, 0ull);
    store<U32>(value10, 8, 0u);
    value26 = load<U64>(value18, 8);
    value27 = load<U64>(value18, 0);
    store<F32>((frame + 3640u), 0u, load<F32>(frame, 4624));
    store<U64>((frame + 3632u), 0u, value26);
    value18 = frame + 3624u;
    store<U64>(value18, 0, value27);
    value16 = frame + 3644u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U64>((frame + 3652u), 0u, load<U64>(value17, 8));
    store<U8>((frame + 3660u), 0u, U32(load<U8>(value17, 16)));
    value10 = frame + 3664u;
    store<U64>(value10, 0, load<U64>(value5, 0));
    store<U32>((frame + 3672u), 0u, load<U32>(value5, 8));
    store<U32>(value5, 8, 0u);
    store<U64>(value5, 0, 0ull);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 3692u), 0u, load<F32>(frame, 4676));
    store<U64>((frame + 3684u), 0u, value26);
    value19 = frame + 3676u;
    store<U64>(value19, 0, value27);
    store<U32>((frame + 3696u), 0u, load<U32>(frame, 4680));
    store<U32>(frame, 4680, 0u);
    value5 = frame + 3700u;
    store<U64>(value5, 0, load<U64>(value7, 0));
    store<U64>((frame + 3708u), 0u, load<U64>(value7, 8));
    store<U64>((frame + 3716u), 0u, load<U64>(value7, 16));
    store<U64>((frame + 3721u), 0u, load<U64>(value7, 21));
    store<U32>((frame + 3732u), 0u, load<U32>(frame, 4716));
    store<U32>((frame + 3736u), 0u, load<U32>(frame, 4720));
    store<U32>((frame + 3740u), 0u, load<U32>(frame, 4724));
    store<U32>(frame, 4716, 0u);
    store<U32>(frame, 4720, 0u);
    store<U32>(frame, 4724, 0u);
    store<U16>((frame + 3760u), 0u, U32(load<U16>(value13, 16)));
    store<U64>((frame + 3752u), 0u, load<U64>(value13, 8));
    value17 = frame + 3744u;
    store<U64>(value17, 0, load<U64>(value13, 0));
    store<U64>((frame + 3784u), 0u, load<U64>(value14, 16));
    store<U64>((frame + 3776u), 0u, load<U64>(value14, 8));
    store<U64>(frame, 3768, load<U64>(value14, 0));
    store<U16>(frame, 1904, U32(load<U16>(frame, 2848)));
    value22 = recordwriters367((frame + 1912u), value22);
    store<U32>(value22, 0, 4428252u);
    store<U16>((frame + 2540u), 0u, U32(load<U16>(frame, 3484)));
    value14 = load<U32>(value3, 24);
    value26 = load<U64>(value3, 16);
    value27 = load<U64>(value3, 8);
    value28 = load<U64>(value3, 0);
    value3 = load<U32>(frame, 3524);
    store<U32>((frame + 2580u), 0u, value3);
    value13 = load<U32>(frame, 3528);
    store<U32>((frame + 2584u), 0u, value13);
    value8 = frame + 2576u;
    value4 = load<U32>(frame, 3520);
    store<U32>(value8, 0, value4);
    store<U8>((frame + 2572u), 0u, U32(load<U8>(frame, 3516)));
    value7 = frame + 2544u;
    store<U64>(value7, 0, value28);
    store<U64>((frame + 2552u), 0u, value27);
    store<U64>((frame + 2560u), 0u, value26);
    store<U32>((frame + 2568u), 0u, value14);
    if (value13) {
        store<U32>(value13, 4, value8);
        value3 = load<U32>(frame, 2580);
    }
    if (value3) {
        store<U32>(value3, 8, value8);
    }
    value3 = frame + 3768u;
    if (!value4) goto done24;
    if (value6 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value8);
    }
    if (load<U32>(value4, 8) != value6) goto done24;
    store<U32>(value4, 8, value8);
done24:;
    store<U32>(frame, 3528, 0u);
    store<U64>(frame, 3520, 0ull);
    value14 = frame + 2588u;
    store<U64>(value14, 0, load<U64>(value15, 0));
    store<U64>((frame + 2596u), 0u, load<U64>(value15, 8));
    store<U8>((frame + 2604u), 0u, U32(load<U8>(value15, 16)));
    store<U32>((frame + 2616u), 0u, load<U32>(value9, 8));
    value13 = frame + 2608u;
    store<U64>(value13, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    store<U64>((frame + 2628u), 0u, load<U64>(value23, 8));
    value21 = frame + 2620u;
    store<U64>(value21, 0, load<U64>(value23, 0));
    store<U32>((frame + 2644u), 0u, load<U32>(value20, 8));
    value23 = frame + 2636u;
    store<U64>(value23, 0, load<U64>(value20, 0));
    store<U8>((frame + 2664u), 0u, U32(load<U8>(value12, 16)));
    store<U64>((frame + 2656u), 0u, load<U64>(value12, 8));
    value15 = frame + 2648u;
    store<U64>(value15, 0, load<U64>(value12, 0));
    store<U32>((frame + 2676u), 0u, load<U32>(value11, 8));
    value9 = frame + 2668u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>(value11, 0, 0ull);
    store<U32>(value11, 8, 0u);
    value26 = load<U64>(value18, 8);
    value27 = load<U64>(value18, 0);
    store<F32>((frame + 2696u), 0u, load<F32>(frame, 3640));
    store<U64>((frame + 2688u), 0u, value26);
    value20 = frame + 2680u;
    store<U64>(value20, 0, value27);
    value12 = frame + 2700u;
    store<U64>(value12, 0, load<U64>(value16, 0));
    store<U64>((frame + 2708u), 0u, load<U64>(value16, 8));
    store<U8>((frame + 2716u), 0u, U32(load<U8>(value16, 16)));
    value11 = frame + 2720u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U32>((frame + 2728u), 0u, load<U32>(value10, 8));
    store<U32>(value10, 8, 0u);
    store<U64>(value10, 0, 0ull);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 2748u), 0u, load<F32>(frame, 3692));
    store<U64>((frame + 2740u), 0u, value26);
    value19 = frame + 2732u;
    store<U64>(value19, 0, value27);
    store<U32>((frame + 2752u), 0u, load<U32>(frame, 3696));
    store<U32>(frame, 3696, 0u);
    value10 = frame + 2756u;
    store<U64>(value10, 0, load<U64>(value5, 0));
    store<U64>((frame + 2764u), 0u, load<U64>(value5, 8));
    store<U64>((frame + 2772u), 0u, load<U64>(value5, 16));
    store<U64>((frame + 2777u), 0u, load<U64>(value5, 21));
    store<U32>((frame + 2788u), 0u, load<U32>(frame, 3732));
    store<U32>((frame + 2792u), 0u, load<U32>(frame, 3736));
    store<U32>((frame + 2796u), 0u, load<U32>(frame, 3740));
    store<U32>(frame, 3732, 0u);
    store<U32>(frame, 3736, 0u);
    store<U32>(frame, 3740, 0u);
    store<U16>((frame + 2816u), 0u, U32(load<U16>(value17, 16)));
    store<U64>((frame + 2808u), 0u, load<U64>(value17, 8));
    value16 = frame + 2800u;
    store<U64>(value16, 0, load<U64>(value17, 0));
    store<U64>((frame + 2840u), 0u, load<U64>(value3, 16));
    store<U64>((frame + 2832u), 0u, load<U64>(value3, 8));
    value17 = frame + 2824u;
    store<U64>(value17, 0, load<U64>(value3, 0));
    word0 = indirect384((frame + 2848u));
    word0 = indirect384((frame + 3832u));
    store<U16>(frame, 3840, U32(load<U16>(frame, 1904)));
    value24 = recordwriters367((frame + 3848u), value22);
    store<U32>(value24, 0, 4428252u);
    store<U16>((frame + 4476u), 0u, U32(load<U16>(frame, 2540)));
    value18 = load<U32>(value7, 24);
    value26 = load<U64>(value7, 16);
    value27 = load<U64>(value7, 8);
    value28 = load<U64>(value7, 0);
    value3 = load<U32>(frame, 2580);
    store<U32>((frame + 4516u), 0u, value3);
    value7 = load<U32>(frame, 2584);
    store<U32>((frame + 4520u), 0u, value7);
    value6 = frame + 4512u;
    value4 = load<U32>(frame, 2576);
    store<U32>(value6, 0, value4);
    store<U8>((frame + 4508u), 0u, U32(load<U8>(frame, 2572)));
    value5 = frame + 4480u;
    store<U64>(value5, 0, value28);
    store<U64>((frame + 4488u), 0u, value27);
    store<U64>((frame + 4496u), 0u, value26);
    store<U32>((frame + 4504u), 0u, value18);
    if (value7) {
        store<U32>(value7, 4, value6);
        value3 = load<U32>(frame, 4516);
    }
    if (value3) {
        store<U32>(value3, 8, value6);
    }
    if (!value4) goto done28;
    if (value8 == load<U32>(value4, 4)) {
        store<U32>(value4, 4, value6);
    }
    if (load<U32>(value4, 8) != value8) goto done28;
    store<U32>(value4, 8, value6);
done28:;
    store<U32>(frame, 2584, 0u);
    store<U64>(frame, 2576, 0ull);
    value18 = frame + 4524u;
    store<U64>(value18, 0, load<U64>(value14, 0));
    store<U64>((frame + 4532u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 4540u), 0u, U32(load<U8>(value14, 16)));
    store<U32>((frame + 4552u), 0u, load<U32>(value13, 8));
    value4 = frame + 4544u;
    store<U64>(value4, 0, load<U64>(value13, 0));
    store<U64>(value13, 0, 0ull);
    store<U32>(value13, 8, 0u);
    store<U64>((frame + 4564u), 0u, load<U64>(value21, 8));
    value22 = frame + 4556u;
    store<U64>(value22, 0, load<U64>(value21, 0));
    store<U32>((frame + 4580u), 0u, load<U32>(value23, 8));
    value21 = frame + 4572u;
    store<U64>(value21, 0, load<U64>(value23, 0));
    store<U8>((frame + 4600u), 0u, U32(load<U8>(value15, 16)));
    store<U64>((frame + 4592u), 0u, load<U64>(value15, 8));
    value13 = frame + 4584u;
    store<U64>(value13, 0, load<U64>(value15, 0));
    store<U32>((frame + 4612u), 0u, load<U32>(value9, 8));
    value7 = frame + 4604u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U64>(value9, 0, 0ull);
    store<U32>(value9, 8, 0u);
    value26 = load<U64>(value20, 8);
    value27 = load<U64>(value20, 0);
    store<F32>((frame + 4632u), 0u, load<F32>(frame, 2696));
    store<U64>((frame + 4624u), 0u, value26);
    value20 = frame + 4616u;
    store<U64>(value20, 0, value27);
    value14 = frame + 4636u;
    store<U64>(value14, 0, load<U64>(value12, 0));
    store<U64>((frame + 4644u), 0u, load<U64>(value12, 8));
    store<U8>((frame + 4652u), 0u, U32(load<U8>(value12, 16)));
    value9 = frame + 4656u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U32>((frame + 4664u), 0u, load<U32>(value11, 8));
    store<U32>(value11, 8, 0u);
    store<U64>(value11, 0, 0ull);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 4684u), 0u, load<F32>(frame, 2748));
    store<U64>((frame + 4676u), 0u, value26);
    value19 = frame + 4668u;
    store<U64>(value19, 0, value27);
    store<U32>((frame + 4688u), 0u, load<U32>(frame, 2752));
    store<U32>(frame, 2752, 0u);
    value11 = frame + 4692u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>((frame + 4700u), 0u, load<U64>(value10, 8));
    store<U64>((frame + 4708u), 0u, load<U64>(value10, 16));
    store<U64>((frame + 4713u), 0u, load<U64>(value10, 21));
    store<U32>((frame + 4724u), 0u, load<U32>(frame, 2788));
    store<U32>((frame + 4728u), 0u, load<U32>(frame, 2792));
    store<U32>((frame + 4732u), 0u, load<U32>(frame, 2796));
    store<U32>(frame, 2788, 0u);
    store<U32>(frame, 2792, 0u);
    store<U32>(frame, 2796, 0u);
    store<U16>((frame + 4752u), 0u, U32(load<U16>(value16, 16)));
    store<U64>((frame + 4744u), 0u, load<U64>(value16, 8));
    value10 = frame + 4736u;
    store<U64>(value10, 0, load<U64>(value16, 0));
    store<U64>((frame + 4776u), 0u, load<U64>(value17, 16));
    store<U64>((frame + 4768u), 0u, load<U64>(value17, 8));
    value15 = frame + 4760u;
    store<U64>(value15, 0, load<U64>(value17, 0));
    value23 = frame + 2864u;
    store<U16>(value23, 0, U32(load<U16>(frame, 3840)));
    value24 = recordwriters367((frame + 2872u), value24);
    store<U32>(value24, 0, 4428252u);
    store<U16>((frame + 3500u), 0u, U32(load<U16>(frame, 4476)));
    value17 = load<U32>(value5, 24);
    value26 = load<U64>(value5, 16);
    value27 = load<U64>(value5, 8);
    value28 = load<U64>(value5, 0);
    value12 = load<U32>(frame, 4516);
    store<U32>((frame + 3540u), 0u, value12);
    value16 = load<U32>(frame, 4520);
    store<U32>((frame + 3544u), 0u, value16);
    value3 = frame + 3536u;
    value8 = load<U32>(frame, 4512);
    store<U32>(value3, 0, value8);
    store<U8>((frame + 3532u), 0u, U32(load<U8>(frame, 4508)));
    value5 = frame + 3504u;
    store<U64>(value5, 0, value28);
    store<U64>((frame + 3512u), 0u, value27);
    store<U64>((frame + 3520u), 0u, value26);
    store<U32>((frame + 3528u), 0u, value17);
    if (value16) {
        store<U32>(value16, 4, value3);
        value12 = load<U32>(frame, 3540);
    }
    if (value12) {
        store<U32>(value12, 8, value3);
    }
    value25 = frame + 3840u;
    if (!value8) goto done32;
    if (value6 == load<U32>(value8, 4)) {
        store<U32>(value8, 4, value3);
    }
    if (load<U32>(value8, 8) != value6) goto done32;
    store<U32>(value8, 8, value3);
done32:;
    store<U32>(frame, 4520, 0u);
    store<U64>(frame, 4512, 0ull);
    value12 = frame + 3548u;
    store<U64>(value12, 0, load<U64>(value18, 0));
    store<U64>((frame + 3556u), 0u, load<U64>(value18, 8));
    store<U8>((frame + 3564u), 0u, U32(load<U8>(value18, 16)));
    store<U32>((frame + 3576u), 0u, load<U32>(value4, 8));
    value6 = frame + 3568u;
    store<U64>(value6, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>((frame + 3588u), 0u, load<U64>(value22, 8));
    value17 = frame + 3580u;
    store<U64>(value17, 0, load<U64>(value22, 0));
    store<U32>((frame + 3604u), 0u, load<U32>(value21, 8));
    value18 = frame + 3596u;
    store<U64>(value18, 0, load<U64>(value21, 0));
    store<U8>((frame + 3624u), 0u, U32(load<U8>(value13, 16)));
    store<U64>((frame + 3616u), 0u, load<U64>(value13, 8));
    value16 = frame + 3608u;
    store<U64>(value16, 0, load<U64>(value13, 0));
    store<U32>((frame + 3636u), 0u, load<U32>(value7, 8));
    value4 = frame + 3628u;
    store<U64>(value4, 0, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    value26 = load<U64>(value20, 8);
    value27 = load<U64>(value20, 0);
    store<F32>((frame + 3656u), 0u, load<F32>(frame, 4632));
    store<U64>((frame + 3648u), 0u, value26);
    value20 = frame + 3640u;
    store<U64>(value20, 0, value27);
    value13 = frame + 3660u;
    store<U64>(value13, 0, load<U64>(value14, 0));
    store<U64>((frame + 3668u), 0u, load<U64>(value14, 8));
    store<U8>((frame + 3676u), 0u, U32(load<U8>(value14, 16)));
    value7 = frame + 3680u;
    store<U64>(value7, 0, load<U64>(value9, 0));
    store<U32>((frame + 3688u), 0u, load<U32>(value9, 8));
    store<U32>(value9, 8, 0u);
    store<U64>(value9, 0, 0ull);
    value26 = load<U64>(value19, 8);
    value27 = load<U64>(value19, 0);
    store<F32>((frame + 3708u), 0u, load<F32>(frame, 4684));
    store<U64>((frame + 3700u), 0u, value26);
    value14 = frame + 3692u;
    store<U64>(value14, 0, value27);
    store<U32>((frame + 3712u), 0u, load<U32>(frame, 4688));
    store<U32>(frame, 4688, 0u);
    value9 = frame + 3716u;
    store<U64>(value9, 0, load<U64>(value11, 0));
    store<U64>((frame + 3724u), 0u, load<U64>(value11, 8));
    store<U64>((frame + 3732u), 0u, load<U64>(value11, 16));
    store<U64>((frame + 3737u), 0u, load<U64>(value11, 21));
    store<U32>((frame + 3748u), 0u, load<U32>(frame, 4724));
    store<U32>((frame + 3752u), 0u, load<U32>(frame, 4728));
    store<U32>((frame + 3756u), 0u, load<U32>(frame, 4732));
    store<U32>(frame, 4724, 0u);
    store<U32>(frame, 4728, 0u);
    store<U32>(frame, 4732, 0u);
    store<U16>((frame + 3776u), 0u, U32(load<U16>(value10, 16)));
    store<U64>((frame + 3768u), 0u, load<U64>(value10, 8));
    value11 = frame + 3760u;
    store<U64>(value11, 0, load<U64>(value10, 0));
    store<U64>((frame + 3800u), 0u, load<U64>(value15, 16));
    store<U64>((frame + 3792u), 0u, load<U64>(value15, 8));
    value10 = frame + 3784u;
    store<U64>(value10, 0, load<U64>(value15, 0));
    word0 = indirect384(value25);
    store<U64>(frame, 3812, 0ull);
    store<U8>(frame, 3810, 1u);
    store<U16>(frame, 3808, arg2);
    store<F64>(frame, 3824, clockms());
    store<U16>(arg1, 24, U32(load<U16>(frame, 2864)));
    store<U32>((recordwriters367((arg1 + 32u), value24)), 0u, 4428252u);
    store<U16>(arg1, 660, U32(load<U16>(frame, 3500)));
    store<U64>(arg1, 664, load<U64>(value5, 0));
    store<U64>(arg1, 672, load<U64>(value5, 8));
    store<U64>(arg1, 680, load<U64>(value5, 16));
    store<U32>(arg1, 688, load<U32>(value5, 24));
    store<U8>(arg1, 692, U32(load<U8>(frame, 3532)));
    value8 = load<U32>(frame, 3536);
    store<U32>(arg1, 696, value8);
    value15 = load<U32>(frame, 3544);
    store<U32>(arg1, 704, value15);
    arg2 = load<U32>(frame, 3540);
    store<U32>(arg1, 700, arg2);
    value5 = arg1 + 696u;
    if (value15) {
        store<U32>(value15, 4, value5);
        arg2 = load<U32>(arg1, 700);
    }
    if (arg2) {
        store<U32>(arg2, 8, value5);
    }
    value15 = frame + 1904u;
    arg2 = frame + 3810u;
    if (!value8) goto done36;
    if (value3 == load<U32>(value8, 4)) {
        store<U32>(value8, 4, value5);
    }
    if (load<U32>(value8, 8) != value3) goto done36;
    store<U32>(value8, 8, value5);
done36:;
    store<U32>(frame, 3544, 0u);
    store<U64>(frame, 3536, 0ull);
    store<U8>(arg1, 724, U32(load<U8>(value12, 16)));
    store<U64>(arg1, 716, load<U64>(value12, 8));
    store<U64>(arg1, 708, load<U64>(value12, 0));
    store<U32>(arg1, 736, load<U32>(value6, 8));
    store<U64>(arg1, 728, load<U64>(value6, 0));
    store<U64>(value6, 0, 0ull);
    store<U32>(value6, 8, 0u);
    store<U64>(arg1, 748, load<U64>(value17, 8));
    store<U64>(arg1, 740, load<U64>(value17, 0));
    store<U32>(arg1, 764, load<U32>(value18, 8));
    store<U64>(arg1, 756, load<U64>(value18, 0));
    store<U8>(arg1, 784, U32(load<U8>(value16, 16)));
    store<U64>(arg1, 776, load<U64>(value16, 8));
    store<U64>(arg1, 768, load<U64>(value16, 0));
    store<U32>(arg1, 796, load<U32>(value4, 8));
    store<U64>(arg1, 788, load<U64>(value4, 0));
    store<U64>(value4, 0, 0ull);
    store<U32>(value4, 8, 0u);
    store<U64>(arg1, 808, load<U64>(value20, 8));
    store<U64>(arg1, 800, load<U64>(value20, 0));
    store<F32>(arg1, 816, load<F32>(frame, 3656));
    store<U8>(arg1, 836, U32(load<U8>(value13, 16)));
    store<U64>(arg1, 828, load<U64>(value13, 8));
    store<U64>(arg1, 820, load<U64>(value13, 0));
    store<U32>(arg1, 848, load<U32>(value7, 8));
    store<U64>(arg1, 840, load<U64>(value7, 0));
    store<U64>(value7, 0, 0ull);
    store<U32>(value7, 8, 0u);
    store<U64>(arg1, 860, load<U64>(value14, 8));
    store<U64>(arg1, 852, load<U64>(value14, 0));
    store<F32>(arg1, 868, load<F32>(frame, 3708));
    value3 = load<U32>(frame, 3712);
    store<U32>(frame, 3712, 0u);
    store<U32>(arg1, 872, value3);
    store<U64>(arg1, 876, load<U64>(value9, 0));
    store<U64>(arg1, 884, load<U64>(value9, 8));
    store<U64>(arg1, 892, load<U64>(value9, 16));
    store<U64>(arg1, 897, load<U64>(value9, 21));
    store<U32>(arg1, 908, load<U32>(frame, 3748));
    store<U32>(arg1, 912, load<U32>(frame, 3752));
    store<U32>(arg1, 916, load<U32>(frame, 3756));
    store<U32>(frame, 3756, 0u);
    store<U64>(frame, 3748, 0ull);
    store<U16>(arg1, 936, U32(load<U16>(value11, 16)));
    store<U64>(arg1, 928, load<U64>(value11, 8));
    store<U64>(arg1, 920, load<U64>(value11, 0));
    store<U64>(arg1, 944, load<U64>(value10, 0));
    store<U64>(arg1, 952, load<U64>(value10, 8));
    store<U64>(arg1, 960, load<U64>(value10, 16));
    store<U16>(arg1, 968, U32(load<U16>(frame, 3808)));
    store<U64>(arg1, 978, load<U64>(arg2, 8));
    store<U64>(arg1, 984, load<U64>(arg2, 14));
    store<U64>(arg1, 970, load<U64>(arg2, 0));
    word0 = indirect384(value23);
    word0 = indirect384(value15);
    word0 = indirect384((frame + 952u));
    word0 = indirect384((frame + 8u));
    clientmem::popframe(frame, 4784);
}

// 原函式 797
void recordwriters797(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, real1, real2, real3, real4;
    U32 value16 = 0, value17 = 0;
    value16 = load<U32>(arg1, 20);
    value17 = load<U32>(arg1, 24);
    value6 = load<F32>(arg2, 20);
    value7 = value6 * 0.0f;
    value2 = load<F32>(arg2, 4);
    value3 = load<F32>(arg2, 12);
    value8 = value7 + ((value2 * 0.0f) + value3);
    store<F32>(arg2, 12, value8);
    value5 = load<F32>(arg2, 16);
    value9 = value5 * 0.0f;
    value4 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 8);
    value11 = value9 + ((value4 * 0.0f) + value10);
    store<F32>(arg2, 8, value11);
    value9 = value9 + (value4 + (value10 * 0.0f));
    store<F32>(arg2, 0, value9);
    value7 = value7 + (value2 + (value3 * 0.0f));
    store<F32>(arg2, 4, value7);
    real1 = value6;
    value6 = F32((F64(S32(value16)) * 0.5));
    real3 = value3;
    value3 = F32((F64(S32(value17)) * 0.5));
    value2 = real1 + ((value2 * value6) + (real3 * value3));
    store<F32>(arg2, 20, value2);
    value4 = value5 + ((value4 * value6) + (value10 * value3));
    store<F32>(arg2, 16, value4);
    value3 = load<F32>(arg1, 12);
    value16 = load<U32>(arg1, 20);
    value17 = load<U32>(arg1, 24);
    value5 = value7 * 0.0f;
    value12 = value8 * 0.0f;
    value10 = value2 + (value5 + value12);
    store<F32>(arg2, 20, value10);
    value13 = value9 * 0.0f;
    value14 = value11 * 0.0f;
    value6 = value4 + (value13 + value14);
    store<F32>(arg2, 16, value6);
    value15 = value2 * 0.0f;
    real4 = value3;
    value2 = F32(S32(value17)) / 1080.0f;
    value3 = F32(S32(value16)) / 1920.0f;
    value2 = real4 * (U32(value2 > value3) ? value2 : value3);
    value3 = value15 + (value5 + (value8 * value2));
    store<F32>(arg2, 12, value3);
    value5 = value4 * 0.0f;
    value8 = value5 + (value13 + (value11 * value2));
    store<F32>(arg2, 8, value8);
    value4 = value15 + ((value7 * value2) + value12);
    store<F32>(arg2, 4, value4);
    value2 = value5 + ((value9 * value2) + value14);
    store<F32>(arg2, 0, value2);
    value9 = load<F32>(arg1, 4);
    value11 = load<F32>(arg1, 8);
    store<U8>(arg2, 48, 1u);
    value7 = value10 * 0.0f;
    store<F32>(arg2, 12, (value7 + ((value4 * 0.0f) + value3)));
    value5 = value6 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value2 * 0.0f) + value8)));
    store<F32>(arg2, 4, (value7 + (value4 + (value3 * 0.0f))));
    store<F32>(arg2, 0, (value5 + (value2 + (value8 * 0.0f))));
    real2 = value4;
    value4 = -value9;
    store<F32>(arg2, 20, (value10 + ((real2 * value4) - (value3 * value11))));
    store<F32>(arg2, 16, (value6 + ((value2 * value4) - (value8 * value11))));
}

// 原函式 802
U32 recordwriters802(U32 input) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 framebase;
    U32 word1;
    U64 value6 = 0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(5328408u, 0)) {
        framebase = clientmem::pushframe(32);
        store<U64>(5328388u, 0, 0ull);
        store<U32>(5328384u, 0, 4429664u);
        store<U32>(5328404u, 0, 0u);
        store<U32>(5328396u, 0, 0u);
        value4 = (framebase + 24u) | 4u;
        do {
            store<U16>(framebase, 22, value3);
            value5 = (value3 << 2) + 4611024u;
            store<U32>(framebase, 24, value5);
            store<U32>(framebase, 28, (framebase + 22u));
            strings2566((framebase + 8u), load<U32>(value5, 0), (framebase + 24u), value4);
            ++value3;
            word0 = value3;
        } while (word0 != 30u);
        clientmem::popframe(framebase, 32);
        store<U8>(5328408u, 0, 1u);
    }
    value6 = load<U64>(input, 0);
    buffers2586((frame + 8u), value6);
    word0 = load<U32>(frame, 8);
    word1 = load<U32>(5328384u, 0);
    if (word0 == (word1 + load<U32>(5328396u, 0))) {
        store<U32>(frame, 4, value6);
        store<U32>(frame, 0, (value6 >> (32ull & 63)));
        browserhooks436(377248u, frame);
        __builtin_trap();
    }
    word0 = load<U32>(frame, 12);
    input = U32(load<U16>(word0, 8));
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 806
void recordwriters806(U32 arg1, U32 arg2) {
    store<U32>(arg1, 0, 67109634u);
}

// 原函式 807
U32 recordwriters807(U32 input) {
    U32 frame = 0, value2 = 0, word1, word2;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(input, 0);
    value2 = load<U8>(input, 11);
    word1 = ((value2 & 128u) >> 7) ? word1 : input;
    word2 = load<U32>(input, 4);
    input = value2;
    store<U32>(frame, 8, (word1 + ((((input & 128u) >> 7) ? word2 : input) << 2)));
    input = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 808
void recordwriters808(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, word0, word1, word2;
    if (!(arg4 & 2048u)) goto done2;
    value4 = arg4 & 74u;
    if (value4 == 8u) goto done2;
    if (value4 == 64u) goto done2;
    if (!arg3) goto done2;
    store<U8>(arg1, 0, 43u);
    ++arg1;
done2:;
    if (arg4 & 512u) {
        store<U8>(arg1, 0, 35u);
        ++arg1;
    }
repeat4:;
    value4 = load<U8>(arg2, 0);
    if (value4) {
        store<U8>(arg1, 0, value4);
        ++arg1;
        ++arg2;
        goto repeat4;
    }
    word0 = arg1;
    word1 = 111u;
    arg2 = arg4 & 74u;
    word2 = arg2;
    if (word2 == 64u) goto done6;
    word1 = (arg4 & 16384u) ? 88u : 120u;
    if (arg2 == 8u) goto done6;
    word1 = arg3 ? 100u : 117u;
done6:;
    store<U8>(word0, 0, word1);
}

// 原函式 809
U32 recordwriters809(U32 input) {
    U32 frame = 0, value2 = 0, word1, word2;
    frame = clientmem::pushframe(16);
    word1 = load<U32>(input, 0);
    value2 = load<U8>(input, 11);
    word1 = ((value2 & 128u) >> 7) ? word1 : input;
    word2 = load<U32>(input, 4);
    input = value2;
    store<U32>(frame, 8, (word1 + (((input & 128u) >> 7) ? word2 : input)));
    input = load<U32>(frame, 8);
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 810
void recordwriters810(U32 arg1, U32 arg2, U32 arg3) {
    if (arg3) {
        do {
            store<U32>(arg1, 0, load<U32>(arg2, 0));
            arg1 = arg1 + 4u;
            arg2 = arg2 + 4u;
            --arg3;
        } while (arg3);
    }
}

// 原函式 813
void recordwriters813(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 word1;
    word0 = (U32(load<U8>(arg1, 28)) << 2) + 4575584u;
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg1, 12) & 67305985u;
    word0 = word0 + (word1 >> (U32(load<U8>(arg1, 32)) & 31));
    value7 = U32(load<U8>(word0, 0));
    word0 = (U32(load<U8>(arg1, 29)) << 2) + 4575584u;
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg1, 16) & 67305985u;
    word0 = word0 + (word1 >> (U32(load<U8>(arg1, 33)) & 31));
    value8 = U32(load<U8>(word0, 0));
    word0 = (U32(load<U8>(arg1, 30)) << 2) + 4575584u;
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg1, 20) & 67305985u;
    word0 = word0 + (word1 >> (U32(load<U8>(arg1, 34)) & 31));
    value9 = U32(load<U8>(word0, 0));
    value10 = load<U32>(arg2, 24);
    value11 = load<U32>(arg1, 24);
    if (!value11) {
        if (!value10) goto done3;
        word0 = value8 >> (U32(load<U8>(arg2, 29)) & 31);
        word0 = word0 << (U32(load<U8>(arg2, 33)) & 31);
        word1 = value7 >> (U32(load<U8>(arg2, 28)) & 31);
        value7 = word0 | (word1 << (U32(load<U8>(arg2, 32)) & 31));
        value8 = value9 >> (U32(load<U8>(arg2, 30)) & 31);
        word0 = arg2 + 34u;
        goto done2;
    }
    if (!value10) goto done3;
    word0 = value8 >> (U32(load<U8>(arg2, 29)) & 31);
    word0 = word0 << (U32(load<U8>(arg2, 33)) & 31);
    word1 = value7 >> (U32(load<U8>(arg2, 28)) & 31);
    word0 = word0 | (word1 << (U32(load<U8>(arg2, 32)) & 31));
    word1 = value9 >> (U32(load<U8>(arg2, 30)) & 31);
    value7 = word0 | (word1 << (U32(load<U8>(arg2, 34)) & 31));
    word0 = (U32(load<U8>(arg1, 31)) << 2) + 4575584u;
    word0 = load<U32>(word0, 0);
    word0 = word0 + ((value11 & 67305985u) >> (U32(load<U8>(arg1, 35)) & 31));
    word0 = load<U8>(word0, 0);
    value8 = word0 >> (U32(load<U8>(arg2, 31)) & 31);
    word0 = arg2 + 35u;
    goto done2;
done3:;
    word0 = value8 >> (U32(load<U8>(arg2, 29)) & 31);
    word0 = word0 << (U32(load<U8>(arg2, 33)) & 31);
    word1 = value7 >> (U32(load<U8>(arg2, 28)) & 31);
    value7 = word0 | (word1 << (U32(load<U8>(arg2, 32)) & 31));
    value8 = value9 >> (U32(load<U8>(arg2, 30)) & 31);
    word0 = arg2 + 34u;
done2:;
    arg1 = word0;
    arg1 = value7 | (value8 << (U32(load<U8>(arg1, 0)) & 31));
    value8 = arg1 >> 24;
    value7 = (arg1 >> 16) & 255u;
    arg2 = (arg1 >> 8) & 255u;
    value9 = arg1 & 255u;
    if (!value9) {
        value9 = 1u;
        word0 = 0u;
        goto done5;
    }
    if (!arg2) {
        arg2 = 1u;
        word0 = 1u;
        goto done5;
    }
    if (!value7) {
        value7 = 1u;
        word0 = 2u;
        goto done5;
    }
    arg1 = arg1 < 16777216u;
    value8 = arg1 ? 1u : value8;
    word0 = arg1 ? 3u : 0u;
done5:;
    arg1 = word0;
    store<U32>(arg3, 0, (value9 - 1u));
    store<U32>(arg4, 0, (arg2 - 1u));
    store<U32>(arg5, 0, (value7 - 1u));
    store<U32>(arg6, 0, (value8 - 1u));
    if (arg7) {
        store<U32>(arg7, 0, arg1);
    }
}

// 原函式 826
U32 recordwriters826(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1, word2;
    word0 = load<U8>(arg2, 0);
    word1 = load<U8>(arg1, 0);
    value3 = localization512(word0, word1);
    word0 = load<U8>(arg3, 0);
    word1 = load<U8>(arg2, 0);
    value4 = localization512(word0, word1);
    if (!value3) {
        word0 = 0u;
        if (!value4) goto done2;
        value3 = U32(load<U8>(arg2, 0));
        store<U8>(arg2, 0, U32(load<U8>(arg3, 0)));
        store<U8>(arg3, 0, value3);
        word0 = 1u;
        word1 = load<U8>(arg2, 0);
        word2 = load<U8>(arg1, 0);
        if (!localization512(word1, word2)) goto done2;
        arg3 = U32(load<U8>(arg1, 0));
        store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
        store<U8>(arg2, 0, arg3);
        goto done3;
    }
    value3 = U32(load<U8>(arg1, 0));
    if (value4) {
        store<U8>(arg1, 0, U32(load<U8>(arg3, 0)));
        store<U8>(arg3, 0, value3);
        return 1u;
    }
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    store<U8>(arg2, 0, value3);
    word0 = 1u;
    word1 = load<U8>(arg3, 0);
    if (!localization512(word1, value3)) goto done2;
    arg1 = U32(load<U8>(arg2, 0));
    store<U8>(arg2, 0, U32(load<U8>(arg3, 0)));
    store<U8>(arg3, 0, arg1);
done3:;
    word0 = 2u;
done2:;
    return word0;
}

// 原函式 832
void recordwriters832(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real1, real0;
    frame = clientmem::pushframe(112);
    value3 = load<U32>(arg1, 12);
    value4 = load<U32>(arg1, 0);
    word0 = value4;
    value4 = load<U32>(value4, 0) + 1u;
    store<U32>(word0, 0, value4);
    value5 = load<U32>(arg1, 8);
    real1 = load<F32>(value5, 0);
    value4 = load<U32>(arg1, 4) + (value4 * 40u);
    value11 = real1 - (load<F32>((value4 + 40u), 0u));
    store<F32>(value5, 0, value11);
    switch ((load<U32>(value3, 8004) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value4, 44);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(arg1, 16);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value4, 44);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(arg1, 16);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value4, 44);
    real0 = real0 - value6;
done2:;
    value13 = real0;
    value3 = load<U32>(arg1, 20);
    store<U32>(frame, 40, load<U32>(value3, 40));
    store<U64>(frame, 32, load<U64>(value3, 32));
    store<U64>(frame, 24, load<U64>(value3, 24));
    store<U64>(frame, 16, load<U64>(value3, 16));
    store<U64>(frame, 8, load<U64>(value3, 8));
    store<U64>(frame, 0, load<U64>(value3, 0));
    value12 = load<F32>(value3, 44);
    value8 = load<F32>(value3, 48);
    value5 = load<U32>(value3, 60);
    store<U64>(frame, 8, load<U64>(value4, 32));
    store<U64>(frame, 0, load<U64>(value4, 24));
    value7 = load<F32>(value4, 24);
    value9 = load<F32>(value4, 40);
    value10 = load<F32>(value4, 28);
    store<U32>(frame, 88, load<U32>(frame, 40));
    store<U64>(frame, 80, load<U64>(frame, 32));
    store<U64>(frame, 72, load<U64>(frame, 24));
    store<U64>((frame + 64u), 0u, load<U64>(frame, 16));
    store<U64>(frame, 56, load<U64>(frame, 8));
    store<U32>(frame, 108, value5);
    value8 = value13 + value8;
    store<F32>(frame, 96, value8);
    value12 = value12 + value11;
    store<F32>(frame, 92, value12);
    store<U64>(frame, 48, load<U64>(frame, 0));
    value6 = U32(value6 < value10) ? value6 : value10;
    store<F32>(frame, 104, value6);
    value7 = U32(value7 > value9) ? value9 : value7;
    store<F32>(frame, 100, value7);
    value9 = load<F32>(frame, 76);
    real0 = value9;
    if (real0 > (value12 + value7)) goto done6;
    if ((value9 + load<F32>(frame, 84)) < value12) goto done6;
    value7 = load<F32>(frame, 80);
    real0 = value7;
    if (real0 > (value8 + value6)) goto done6;
    if ((value7 + load<F32>(frame, 88)) < value8) goto done6;
    value3 = load<U32>(value3, 24);
    store<U8>(value3, 48, 1u);
    value8 = load<F32>(value3, 16);
    value6 = load<F32>(value3, 0);
    value7 = load<F32>(value3, 8);
    store<F32>(value3, 16, (value8 + ((value6 * value11) + (value13 * value7))));
    value12 = load<F32>(value3, 20);
    value14 = value12 * 0.0f;
    value9 = load<F32>(value3, 4);
    value10 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value14 + ((value9 * 0.0f) + value10)));
    value8 = value8 * 0.0f;
    store<F32>(value3, 8, (value8 + (value7 + (value6 * 0.0f))));
    store<F32>(value3, 0, (value8 + (value6 + (value7 * 0.0f))));
    store<F32>(value3, 20, (value12 + ((value9 * value11) + (value13 * value10))));
    store<F32>(value3, 4, (value14 + (value9 + (value10 * 0.0f))));
    petals2329(arg2, (frame + 48u));
    word0 = load<U32>(arg1, 8);
    value11 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 20);
    arg1 = load<U32>(word0, 24);
    store<U8>(arg1, 48, 1u);
    value10 = load<F32>(arg1, 16);
    value6 = load<F32>(arg1, 0);
    value8 = -value11;
    value11 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value10 + ((value6 * value8) - (value11 * value13))));
    value12 = load<F32>(arg1, 20);
    value14 = value12 * 0.0f;
    value7 = load<F32>(arg1, 4);
    value9 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value14 + ((value7 * 0.0f) + value9)));
    value10 = value10 * 0.0f;
    store<F32>(arg1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(arg1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(arg1, 20, (value12 + ((value7 * value8) - (value9 * value13))));
    store<F32>(arg1, 4, (value14 + (value7 + (value9 * 0.0f))));
done6:;
    clientmem::popframe(frame, 112);
}

// 原函式 833
U32 recordwriters833(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    value2 = load<U32>(input, 4);
    do {
        value1 = value2 + 1u;
        store<U32>(input, 4, value1);
        if (value1 > 118u) goto done3;
        value1 = load<U32>(input, 0);
        sortpetals();
        value3 = value1 + 96u;
        value2 = load<U32>(input, 4);
        value4 = (U32(load<U8>((value2 + 5721065u), 0u)) * 10u) << 2;
        value1 = value3 + value4;
        if (load<U32>(value1, 0)) goto done3;
        if ((load<U32>((value3 + (value4 | 4u)), 0u))) goto done3;
        if (load<U32>(value1, 8)) goto done3;
        if (load<U32>(value1, 12)) goto done3;
        if (load<U32>(value1, 16)) goto done3;
        if (load<U32>(value1, 20)) goto done3;
        if (load<U32>(value1, 24)) goto done3;
        if (load<U32>(value1, 28)) goto done3;
        if (load<U32>(value1, 32)) goto done3;
    } while (!load<U32>(value1, 36));
done3:;
    return input;
}

// 原函式 834
void recordwriters834(U32 input) {
    U32 frame = 0, value2 = 0, word0;
    frame = clientmem::pushframe(1280);
    store<U32>(frame, 0, 443412u);
    owners424((frame | 4u));
    store<U32>(frame, 439, 0u);
    store<U32>(frame, 576, 0u);
    store<U32>(frame, 520, 0u);
    store<U32>(frame, 464, 0u);
    store<U32>(frame, 436, 0u);
    store<U32>(frame, 624, 0u);
    store<U64>(frame, 568, 0ull);
    store<U64>(frame, 512, 0ull);
    store<U64>(frame, 456, 0ull);
    store<U32>(frame, 448, 4294967295u);
    store<U8>(frame, 445, 0u);
    store<U16>(frame, 443, 257u);
    store<U16>(frame, 628, 256u);
    store<U32>(frame, 0, 4428252u);
    value2 = recordwriters367((frame + 640u), frame);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(frame, 628)));
    input = recordwriters367(input, value2);
    store<U32>(input, 0, 4428252u);
    store<U16>(input, 628, U32(load<U16>(value2, 628)));
    word0 = owners370(value2);
    word0 = owners370(frame);
    clientmem::popframe(frame, 1280);
}

// 原函式 838
U32 claimsliceslot(U32 base, U32 hash) {
    U32 growth = 0, slot = 0, control = 0, mask = 0, index = 0, bound = 0;
    U32 tags = 0, scratch = 0, frame = 0, offset = 0, address = 0, check;
    U32 test;
    U64 bits = 0, found, more;
    frame = clientmem::pushframe(16);
    control = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    // 探測時 growth 暫存步長；選定槽後才讀取成長額度。
    slot = mask & (hash >> 7);
    bits = load<U64>((control + slot), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        do {
            growth = growth + 8u;
            slot = (growth + slot) & mask;
            bits = load<U64>((control + slot), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            found = bits;
        } while (!found);
    }
    slot = ((flatset::firstlane(bits)) + slot) & mask;
    growth = load<U32>(base, 20);
    if (growth) goto claim;
    growth = 0u;
    if (U32(load<U8>((slot + control), 0u)) == flatset::deleted) goto claim;
    // 沒有可複用的刪除槽，slot 暫存容量遮罩，決定原地整理或擴容。
    slot = load<U32>(base, 12);
    check = slot;
    if (!check) {
        rehashslices(base, 1u);
        goto retry;
    }
    check = load<U32>(base, 8);
    if (!(check <= U32(U32(slot == 7u) ? 3u : ((slot - (slot >> 3)) >> 1)))) goto grow;
    scratch = stackptr - 16u;
    flatset::preparetext(base);
    check = base;
    bound = load<U32>(base, 12);
    if (!bound) goto none;
    index = 0u;
scan:;
    tags = load<U32>(base, 0);
    address = tags + index;
    if (U32(load<U8>(address, 0)) != flatset::deleted) goto advance;
    offset = index * 12u;
    test = offset + load<U32>(base, 4);
    // 片段鍵只讀取位址與長度。mask 改存鍵雜湊，control 保留探測起點。
    mask = flatset::finishhash(slotmaps::sliceseed(test));
    control = (mask >> 7) & bound;
    growth = control;
    test = growth;
    bits = load<U64>((control + tags), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        slot = 0u;
        growth = control;
        do {
            slot = slot + 8u;
            growth = (slot + growth) & bound;
            bits = load<U64>((tags + growth), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            more = bits;
        } while (!more);
    }
    slot = ((flatset::firstlane(bits)) + growth) & bound;
    test = slot;
    if ((((test - control) ^ (index - control)) & bound) <= 7u) {
        slot = mask & 127u;
        store<U8>(address, 0, slot);
        test = load<U32>(base, 0);
        growth = load<U32>(base, 12);
        store<U8>((test + ((growth & (index - 8u)) + (growth & 7u))), 1u, slot);
        goto advance;
    }
    // 跨組搬移只複製三個字，不釋放片段指向的記憶體。
    growth = slot + tags;
    control = U32(load<U8>(growth, 0));
    test = growth;
    growth = mask & 127u;
    store<U8>(test, 0, growth);
    test = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    store<U8>((test + ((mask & (slot - 8u)) + (mask & 7u))), 1u, growth);
    growth = load<U32>(base, 4);
    if (control == flatset::empty) {
        slot = growth + (slot * 12u);
        growth = growth + offset;
        store<U64>(slot, 0, load<U64>(growth, 0));
        store<U32>(slot, 8, load<U32>(growth, 8));
        store<U8>((load<U32>(base, 0) + index), 0u, flatset::empty);
        test = load<U32>(base, 0);
        slot = load<U32>(base, 12);
        store<U8>((test + ((slot & (index - 8u)) + (slot & 7u))), 1u, flatset::empty);
        goto advance;
    }
    control = growth + offset;
    store<U32>(scratch, 8, load<U32>(control, 8));
    store<U64>(scratch, 0, load<U64>(control, 0));
    slot = slot * 12u;
    growth = growth + slot;
    store<U64>(control, 0, load<U64>(growth, 0));
    store<U32>(control, 8, load<U32>(growth, 8));
    slot = load<U32>(base, 4) + slot;
    store<U64>(slot, 0, load<U64>(scratch, 0));
    store<U32>(slot, 8, load<U32>(scratch, 8));
    --index;
advance:;
    ++index;
    test = index;
    bound = load<U32>(base, 12);
    if (test != bound) goto scan;
    test = U32(index == 7u) ? 6u : (index - (index >> 3));
    goto update;
none:;
    test = 0u;
update:;
    store<U32>(check, 20, (test - load<U32>(base, 8)));
    goto retry;
grow:;
    rehashslices(base, ((slot << 1) | 1u));
retry:;
    control = load<U32>(base, 0);
    probehashslot((frame + 8u), control, load<U32>(base, 12), hash);
    slot = load<U32>(frame, 8);
    growth = load<U32>(base, 20);
claim:;
    // 呼叫端負責寫入記錄、標記與鏡像。
    store<U32>(base, 8, (load<U32>(base, 8) + 1u));
    store<U32>(base, 20, U32(growth - U32(U32(load<U8>((slot + control), 0u)) == flatset::empty)));
    clientmem::popframe(frame, 16);
    return slot;
}

// 原函式 839
void recordwriters839() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1, word2;
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    if (load<U8>(5650632u, 0)) goto done8;
    if (load<U8>(4655652u, 0)) goto done8;
    if (!(U32(load<U8>(5650720u, 0)) != 1u)) {
    done8:;
        store<U8>(5442249u, 0, 0u);
        goto done6;
    }
    value0 = (U32(load<U8>(4655592u, 0)) ^ 4294967295u) & 1u;
    store<U8>(5442249u, 0, value0);
    if (!value0) {
    done6:;
        store<U8>(5442250u, 0, 0u);
        if (!load<U8>(clientmem::worldactive, 0)) goto done3;
        owners2347((load<U32>(5441732u, 0) + 24900u));
        goto done4;
    }
    if (!load<U8>(clientmem::worldactive, 0)) goto done3;
done4:;
    value0 = 0u;
    if (load<U32>(5440920u, 0)) {
        word0 = load<U32>(5440928u, 0);
        value0 = load<U32>(word0, 0);
    }
    if (load<U32>(5441508u, 0)) {
        word0 = load<U32>(5441516u, 0);
        if (load<U32>(word0, 0)) goto done10;
    }
    if (!value0) goto done3;
    if (!load<U32>(value0, 12)) goto done3;
done10:;
    store<U8>(5455693u, 0, 1u);
    return;
done3:;
    store<U8>(5455693u, 0, 0u);
    word0 = load<U32>(5455684u, 0);
    value0 = load<S8>(5455691u, 0);
    value2 = U32(S32(value0) < 0) ? word0 : (value0 & 255u);
    if (!value2) {
        value2 = load<U32>(5455656u, 0);
        value1 = load<U32>(5455660u, 0);
        value0 = U32(load<U8>(5455667u, 0));
        word1 = load<U32>(5455668u, 0);
        value3 = load<U8>(5455679u, 0);
        value4 = S32(S8(value3)) < 0;
        word2 = load<U32>(5455672u, 0);
        assigntextbytes(5440272u, (value4 ? word1 : 5455668u), (value4 ? word2 : value3));
        word1 = value0;
        value0 = S32((value0 << 24)) >> (24 & 31);
        value1 = U32(U32(S32(value0) < 0) ? value1 : word1);
        if (S32(load<S8>(5440271u, 0)) < 0) {
            store<U8>(load<U32>(5440260u, 0), 0u, 0u);
            store<U32>(5440264u, 0, 0u);
            goto done13;
        }
        store<U8>(5440271u, 0, 0u);
        store<U8>(5440260u, 0, 0u);
    done13:;
        assigntextbytes(5440284u, U32(U32(S32(value0) < 0) ? value2 : 5455656u), value1);
        return;
    }
    value1 = load<U32>(5455680u, 0);
    if (S32(load<S8>(5440283u, 0)) < 0) {
        store<U8>(load<U32>(5440272u, 0), 0u, 0u);
        store<U32>(5440276u, 0, 0u);
        goto done15;
    }
    store<U8>(5440283u, 0, 0u);
    store<U8>(5440272u, 0, 0u);
done15:;
    if (S32(load<S8>(5440295u, 0)) < 0) {
        store<U8>(load<U32>(5440284u, 0), 0u, 0u);
        store<U32>(5440288u, 0, 0u);
        goto done17;
    }
    store<U8>(5440295u, 0, 0u);
    store<U8>(5440284u, 0, 0u);
done17:;
    assigntextbytes(5440260u, U32(U32(S32(value0) < 0) ? value1 : 5455680u), value2);
}

// 原函式 847
void recordwriters847() {
    owners551(5634544u);
    store<U32>(5634544u, 0, 4424016u);
    store<U32>(5634680u, 0, 0u);
    store<U8>(5634672u, 0, 0u);
    store<U8>(5634616u, 0, 0u);
    store<U32>(5634608u, 0, 0u);
    store<U8>(5634600u, 0, 0u);
    store<U8>(5634592u, 0, 0u);
    store<U8>(5634588u, 0, 0u);
    store<U8>(5634576u, 0, 0u);
    store<U16>(5634568u, 0, 0u);
}

// 原函式 848
void recordwriters848(U32 arg1, U32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, real1;
    F32 real0, real2;
    U32 frame = 0, value14 = 0, value15 = 0, word0;
    F64 value16 = 0;
    frame = clientmem::pushframe(32);
    owners789(arg1, load<F32>(arg2, 0));
    value15 = load<U32>(arg1, 20);
    if (value15) {
        value14 = load<U32>(arg1, 28);
        value15 = value14 + (value15 * 48u);
        do {
            value10 = load<F32>(arg2, 36);
            value11 = load<F32>(arg2, 40);
            value4 = load<F32>(arg2, 32);
            value3 = load<F32>(arg2, 28);
            value7 = load<F32>(arg2, 44);
            value5 = load<F32>(arg2, 52);
            value12 = load<F32>(arg2, 48);
            value9 = load<F32>(arg2, 56);
            value8 = paths389(value14);
            value2 = load<F32>(value14, 44);
            value16 = F64(value2) * 1.4;
            value2 = value2 * load<F32>(value14, 40);
            value2 = value2 + value2;
            real0 = value2;
            if (__builtin_fabsf(real0) < 2147483648.0f) {
                word0 = __builtin_wasm_trunc_s_i32_f32(value2);
                goto done4;
            }
            word0 = 2147483648u;
        done4:;
            arg1 = word0;
            value2 = F32(value16);
            value7 = value7 + 0.0f;
            real1 = value7;
            value8 = value8 + (F32(S32((arg1 << 1))));
            real2 = value8;
            if (value3 > (real1 + (U32(value5 > value8) ? real2 : value5))) goto done6;
            if ((value3 + value10) < value7) goto done6;
            value3 = value6 + value12;
            if (value4 > (value3 + (U32(value2 < value9) ? value2 : value9))) goto done6;
            if ((value4 + value11) < value3) goto done6;
            arg1 = load<U32>(arg2, 24);
            store<U64>(frame, 24, (load<U64>((arg1 + 16u), 0u)));
            store<U64>(frame, 16, load<U64>(arg1, 8));
            store<U64>(frame, 8, load<U64>(arg1, 0));
            store<U8>(arg1, 48, 1u);
            value4 = load<F32>(arg1, 16);
            value3 = value4 * 0.0f;
            value5 = load<F32>(arg1, 0);
            value2 = load<F32>(arg1, 8);
            store<F32>(arg1, 0, (value3 + (value5 + (value2 * 0.0f))));
            real1 = value3;
            value3 = value5 * 0.0f;
            store<F32>(arg1, 8, (real1 + (value2 + value3)));
            store<F32>(arg1, 16, (value4 + (value3 + (value6 * value2))));
            value4 = load<F32>(arg1, 20);
            value3 = value4 * 0.0f;
            value5 = load<F32>(arg1, 4);
            value2 = load<F32>(arg1, 12);
            store<F32>(arg1, 4, (value3 + (value5 + (value2 * 0.0f))));
            real1 = value3;
            value3 = value5 * 0.0f;
            store<F32>(arg1, 12, (real1 + (value2 + value3)));
            store<F32>(arg1, 20, (value4 + (value3 + (value6 * value2))));
            paths401(value14, arg1);
            store<U64>(arg1, 16, load<U64>(frame, 24));
            store<U64>(arg1, 8, load<U64>(frame, 16));
            store<U64>(arg1, 0, load<U64>(frame, 8));
            store<U8>(arg1, 48, 1u);
            value2 = F32((F64(load<F32>(value14, 44)) * 1.4));
        done6:;
            value6 = value6 + value2;
            value14 = value14 + 48u;
            word0 = value14;
        } while (word0 != value15);
    }
    clientmem::popframe(frame, 32);
}

// 原函式 852
void recordwriters852(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word1;
    arg1 = load<U32>(arg1, 0);
    value3 = load<U32>(arg1, 8);
    value2 = load<U32>(value3, 0);
    if (load<U32>(value2, 0) == 4u) {
        arg2 = load<U32>(arg2, 0);
        word0 = arg2;
        value2 = load<U32>(value2, 8);
        word1 = load<U32>(value2, 4);
        value2 = load<U32>(value2, 0);
        if (word0 >= U32(S32((word1 - value2)) >> (4 & 31))) {
            store<U8>(load<U32>(arg1, 12), 0u, 1u);
            return;
        }
        store<U32>(value3, 0, (value2 + (arg2 << 4)));
        return;
    }
    store<U8>(load<U32>(arg1, 12), 0u, 1u);
}

// 原函式 856
void recordwriters856(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value7 = load<U32>(arg2, 0);
    value4 = load<U32>(arg2, 4);
    if (load<U32>(arg2, 12)) {
        store<U32>(arg2, 12, 0u);
        value2 = load<U32>(arg2, 8);
        value6 = value2 + 1u;
        store<U32>(arg2, 8, value6);
        value3 = value2 + 2u;
        if (value3 > value4) goto done3;
        store<U32>(arg2, 8, value3);
        value5 = load<S8>((value6 + value7), 0u);
        value6 = value5 & 127u;
        if (S32(value5) >= 0) goto done4;
        if (value3 == value4) goto done4;
        value5 = 0u;
        value2 = value2 + 3u;
        if (value2 <= value4) goto done7;
        value2 = value3;
        goto done6;
    }
    value2 = load<U32>(arg2, 8);
    value3 = value2 + 1u;
    if (value3 > value4) goto done3;
    store<U32>(arg2, 8, value3);
    value5 = load<S8>((value2 + value7), 0u);
    value6 = value5 & 127u;
    if (S32(value5) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value5 = 0u;
    value2 = value2 + 2u;
    if (value4 < value2) {
        value2 = value3;
        goto done9;
    }
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done9:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value4 < value3) {
        value3 = value2;
        goto done4;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value2 = value3 + 1u;
    if (value2 > value4) goto done4;
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value3 <= value4) goto done5;
    value3 = value2;
    goto done4;
done7:;
    store<U32>(arg2, 8, value2);
    value5 = U32(load<U8>((value3 + value7), 0u));
done6:;
    value6 = ((value5 & 127u) << 7) | value6;
    if (S32(S8(value5)) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value4 < value3) {
        value3 = value2;
        goto done4;
    }
    store<U32>(arg2, 8, value3);
    if (S32(U32(load<S8>((value2 + value7), 0u))) >= 0) goto done4;
    if (value3 == value4) goto done4;
    value2 = value3 + 1u;
    if (value2 > value4) goto done4;
    store<U32>(arg2, 8, value2);
    if (S32(U32(load<S8>((value3 + value7), 0u))) >= 0) {
        value3 = value2;
        goto done4;
    }
    if (value2 == value4) {
        value3 = value2;
        goto done4;
    }
    value3 = value2 + 1u;
    if (value3 <= value4) goto done5;
    value3 = value2;
    goto done4;
done5:;
    store<U32>(arg2, 8, value3);
done4:;
    store<U8>(arg1, 0, value6);
    value2 = 0u;
    if (!(value6 & 255u)) goto done21;
    word0 = value4;
    value4 = value3 + 1u;
    if (word0 < value4) goto done21;
    store<U32>(arg2, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done21:;
    store<U8>(arg1, 1, value2);
    if (((value6 - 85u) & 255u) < 172u) goto done3;
    if (!((value2 & 255u) < 10u)) {
    done3:;
        store<U16>(arg1, 0, 0u);
    }
}

// 原函式 861
void recordwriters861(U32 arg1, U32 arg2) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    actions1756(4612360u, arg1, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 862
void recordwriters862(U32 arg1, U32 arg2) {
    U32 value2 = 0, word1;
    if (arg1 == arg2) goto done2;
repeat3:;
    --arg2;
    word1 = arg2;
    if (arg1 >= word1) goto done2;
    value2 = U32(load<U8>(arg1, 0));
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    store<U8>(arg2, 0, value2);
    ++arg1;
    goto repeat3;
done2:;
}

// 原函式 868
void recordwriters868(U32 input) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, 0u);
    word0 = values976(4612208u, input, 0u);
    clientmem::popframe(frame, 16);
}

// 原函式 870
void recordwriters870(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, word0;
    F64 value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, real3;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    if (entities::poseview{arg2}.ready()) {
        value6 = arg2 + 360u;
        value7 = entities::poseview{arg2}.worldx();
        goto done2;
    }
    mathusers452(arg2);
    value6 = arg2 + 360u;
    value7 = entities::poseview{arg2}.worldx();
    if (entities::poseview{arg2}.ready()) goto done2;
    mathusers452(arg2);
done2:;
    word0 = load<U32>(arg1, 4);
    value9 = load<F32>(word0, 0);
    value8 = entities::poseview{arg2}.worldy();
    applytransform(value5);
    word0 = load<U32>(value5, 228);
    real3 = F32((3.5999999999999996 / F64(value9)));
    arg3 = arg3 & 255u;
    value5 = arg3 == 10u;
    arg3 = arg3 == 9u;
    value9 = arg3 ? 1.5707963705062866f : (value5 ? -1.5707963705062866f : 0.0f);
    value10 = arg3 ? 4.71238899230957f : (value5 ? 1.5707963705062866f : 6.2831854820251465f);
    arcpath(word0, F32(value7), F32(value8), real3, value9, value10, 0u);
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    store<U8>(frame, 6, 0u);
    store<U8>(frame, 10, 0u);
    store<U16>(frame, 8, 0u);
    store<U16>(frame, 4, 0u);
    setfillcolor(arg3, (frame + 4u));
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    if (entities::poseview{arg2}.ready()) {
        value7 = load<F64>(value6, 0);
        goto done4;
    }
    mathusers452(arg2);
    value7 = entities::poseview{arg2}.worldx();
    if (entities::poseview{arg2}.ready()) goto done4;
    mathusers452(arg2);
done4:;
    word0 = load<U32>(arg1, 4);
    value11 = load<F32>(word0, 0);
    value8 = entities::poseview{arg2}.worldy();
    applytransform(arg3);
    arcpath(load<U32>(arg3, 228), F32(value7), F32(value8), (3.0f / value11), value9, value10, 0u);
    word0 = load<U32>(arg1, 0);
    arg2 = load<U32>(word0, 0);
    store<U8>(frame, 2, U32(load<U8>(arg4, 2)));
    store<U16>(frame, 0, U32(load<U16>(arg4, 0)));
    setfillcolor(arg2, frame);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    clientmem::popframe(frame, 16);
}

// 原函式 879
void recordwriters879(U32 arg1, F32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, value5 = 0, frame = 0, word0, word1;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(48);
    value4 = load<U32>(arg1, 0);
    arg3 = load<F32>(value4, 4) + arg3;
    arg2 = load<F32>(value4, 0) + arg2;
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) {
        word0 = load<U32>(arg1, 8) + 8u;
        value4 = owners628(word0);
        store<U16>(value4, 8, 57340u);
        store<U8>(value4, 10, 3u);
        store<F32>(value4, 0, (arg2 + load<F32>(value4, 0)));
        store<F32>(value4, 4, (arg3 + load<F32>(value4, 4)));
        store<F32>(value4, 12, ((load<F32>(value4, 12) * 0.30000001192092896f) + 0.0f));
        store<F32>(value4, 16, ((load<F32>(value4, 16) * 0.30000001192092896f) + 0.0f));
    }
    word1 = load<U32>(arg1, 12);
    value4 = load<U32>(word1, 0);
    store<U64>(frame, 40, (load<U64>((value4 + 16u), 0u)));
    store<U64>(frame, 32, load<U64>(value4, 8));
    store<U64>(frame, 24, load<U64>(value4, 0));
    store<U8>(value4, 48, 1u);
    value7 = load<F32>(value4, 16);
    value8 = load<F32>(value4, 0);
    value9 = load<F32>(value4, 8);
    store<F32>(value4, 16, (value7 + ((value8 * arg2) + (arg3 * value9))));
    value7 = value7 * 0.0f;
    store<F32>(value4, 8, (value7 + (value9 + (value8 * 0.0f))));
    store<F32>(value4, 0, (value7 + (value8 + (value9 * 0.0f))));
    value7 = load<F32>(value4, 20);
    value10 = value7 * 0.0f;
    value8 = load<F32>(value4, 4);
    value9 = load<F32>(value4, 12);
    store<F32>(value4, 4, (value10 + (value8 + (value9 * 0.0f))));
    store<F32>(value4, 12, (value10 + (value9 + (value8 * 0.0f))));
    store<F32>(value4, 20, (value7 + ((value8 * arg2) + (arg3 * value9))));
    word0 = load<U32>(arg1, 12);
    value5 = load<U32>(word0, 0);
    if (U32(load<U8>(value5, 56)) != 1u) {
        store<U8>(value5, 56, 1u);
        setlinejoin(load<U32>(value5, 228), 1u);
        word0 = load<U32>(arg1, 12);
        value5 = load<U32>(word0, 0);
    }
    store<U8>(value5, 48, 1u);
    arg2 = load<F32>(value5, 16);
    arg3 = load<F32>(value5, 0);
    value8 = arg3 * 0.0f;
    value9 = load<F32>(value5, 8);
    value7 = value9 * 0.0f;
    store<F32>(value5, 16, (arg2 + (value8 + value7)));
    arg2 = arg2 * 0.0f;
    store<F32>(value5, 8, (arg2 + (value8 + (value9 * arg4))));
    store<F32>(value5, 0, (arg2 + ((arg3 * arg4) + value7)));
    arg2 = load<F32>(value5, 20);
    arg3 = load<F32>(value5, 4);
    value8 = arg3 * 0.0f;
    value9 = load<F32>((value5 + 12u), 0u);
    value7 = value9 * 0.0f;
    store<F32>((value5 + 20u), 0u, (arg2 + (value8 + value7)));
    arg2 = arg2 * 0.0f;
    store<F32>(value5, 12, (arg2 + (value8 + (value9 * arg4))));
    store<F32>(value5, 4, (arg2 + ((arg3 * arg4) + value7)));
    word0 = load<U32>(arg1, 12);
    value5 = load<U32>(word0, 0);
    store<U8>(frame, 6, 2u);
    store<U8>(frame, 18, 2u);
    store<U16>(frame, 16, 46540u);
    store<U16>(frame, 4, 46540u);
    setfillcolor(value5, (frame + 4u));
    word0 = load<U32>(arg1, 12);
    recordwriters986(load<U32>(word0, 0), 1u);
    word0 = load<U32>(arg1, 12);
    value5 = load<U32>(word0, 0);
    store<U8>(frame, 2, 3u);
    store<U8>(frame, 10, 3u);
    store<U16>(frame, 8, 57340u);
    store<U16>(frame, 0, 57340u);
    setfillcolor(value5, frame);
    word0 = load<U32>(arg1, 12);
    recordwriters986(load<U32>(word0, 0), 0u);
    store<U64>(value4, 16, load<U64>(frame, 40));
    store<U64>(value4, 8, load<U64>(frame, 32));
    store<U64>(value4, 0, load<U64>(frame, 24));
    store<U8>(value4, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 888
U32 recordwriters888(U32 arg1, U32 arg2, U32 arg3) {
    store<U64>(arg1, 4, load<U64>(arg2, 4));
    store<U8>(arg1, 20, U32(load<U8>(arg2, 20)));
    store<U64>(arg1, 12, load<U64>(arg2, 12));
    store<U32>(arg1, 32, load<U32>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg2, 24, 0ull);
    store<U32>(arg2, 32, 0u);
    store<U64>(arg1, 44, load<U64>(arg2, 44));
    store<U64>(arg1, 36, load<U64>(arg2, 36));
    store<U32>((recordwriters367((arg1 + 72u), (arg3 + 16u))), 0u, 4428252u);
    arg2 = U32(load<U16>(arg3, 644));
    store<U8>(arg1, 796, 0u);
    store<U8>(arg1, 724, 0u);
    store<U64>(arg1, 716, 4294967297ull);
    store<U16>(arg1, 700, arg2);
    return arg1;
}

// 原函式 889
void recordwriters889(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0;
    frame = clientmem::pushframe(1296);
    value3 = recordwriters367((frame + 8u), (arg2 + 8u));
    store<U32>(value3, 0, 4428252u);
    store<U16>(frame, 636, U32(load<U16>(arg2, 636)));
    arg2 = recordwriters367((frame + 656u), value3);
    store<U32>(arg2, 0, 4428252u);
    value4 = frame + 1284u;
    store<U16>(value4, 0, U32(load<U16>(frame, 636)));
    store<U32>((recordwriters367((arg1 + 16u), arg2)), 0u, 4428252u);
    store<U16>(arg1, 644, U32(load<U16>(value4, 0)));
    word0 = owners370(arg2);
    word0 = owners370(value3);
    clientmem::popframe(frame, 1296);
}

// 原函式 890
U32 recordwriters890(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, word0;
    frame = clientmem::pushframe(640);
    value2 = recordwriters367(frame, arg2);
    store<U32>(value2, 0, 4428252u);
    store<U16>(value2, 628, U32(load<U16>(arg2, 628)));
    store<U32>((recordwriters367((arg1 + 8u), value2)), 0u, 4428252u);
    store<U16>(arg1, 636, U32(load<U16>(value2, 628)));
    word0 = owners370(value2);
    clientmem::popframe(frame, 640);
    return arg1;
}

// 原函式 891
U32 recordwriters891() {
    U32 value0 = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    value1 = 1u;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value2 = load<U8>(6243808u, 0);
    if (load<U8>((value2 ? 6243802u : 2434u), 0u)) goto done3;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done3;
    value0 = load<U32>(6241368u, 0);
    value3 = load<U32>(value0, 576);
    if (!value3) goto done4;
    word0 = load<U32>(value0, 584);
    value4 = load<U32>(word0, 0);
    if (!value4) goto done4;
    value1 = 0u;
    if (load<U32>(value4, 12)) goto done3;
done4:;
    if (load<U8>(value0, 5)) goto done5;
    value1 = 1u;
    if (!U32(load<U8>((value2 ? 6243800u : 2432u), 0u))) goto done3;
    if (!value3) goto done6;
    word0 = load<U32>(value0, 584);
    value0 = load<U32>(word0, 0);
    if (!value0) goto done6;
    value0 = load<U32>(value0, 12);
    if (!value0) goto done5;
    word0 = load<U32>(value0, 64);
    if (!load<U8>(word0, 12)) goto done5;
    goto done3;
done6:;
    if (!U32(load<U8>((value2 ? 6243801u : 2433u), 0u))) goto done3;
done5:;
    value1 = 0u;
done3:;
    return value1;
}

// 原函式 896
void ensurebytekeypair(U32 out, U32 base, U32 key) {
    slotmaps::ensure<flatset::layout::bytekeys>(out, base, key);
}

// 原函式 897
void recordwriters897(U32 arg1, U32 arg2) {
    arg2 = U32(!load<U32>(arg1, 24)) | arg2;
    store<U32>(arg1, 16, arg2);
    if (load<U32>(arg1, 20) & arg2) {
        browserhooks413();
        __builtin_trap();
    }
}

// 原函式 906
void recordwriters906(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    clientstate::ensurediscovery();
    value1 = clientstate::discoveryactive::get();
    if (value1) {
        value4 = value1 ? 5650728u : 0u;
        value1 = 1u;
        do {
            if ((U32(load<U8>((((value1 >> 3) & 31u) + 5655584u), 0u)) >> ((value1 & 7u) & 31)) & 1u) {
                if (!load<U8>(5715636u, 0)) {
                    recordwriters561();
                    store<U8>(5715636u, 0, 1u);
                }
                value3 = (load<U32>(((value1 * 56u) + 5709380u), 0u)) + value3;
            }
            ++value1;
            word0 = value1;
        } while (word0 != 112u);
        value1 = 0u;
        value2 = load<U32>(5662388u, 0);
        if (value2) {
            word0 = value2 + (udiv(value2, 10u) * 9u);
            word0 = (word0 + (udiv((value2 + 5u), 10u))) - 1u;
            goto done8;
        }
        word0 = 0u;
    done8:;
        value2 = word0;
        do {
            if (U32(load<U8>(((value1 + value4) + 11672u), 0u)) >= 100u) {
                value2 = (load<U32>(((value1 << 2) + 4545376u), 0u)) + value2;
            }
            value5 = value1 | 1u;
            if (U32(load<U8>(((value4 + value5) + 11672u), 0u)) >= 100u) {
                value2 = (load<U32>(((value5 << 2) + 4545376u), 0u)) + value2;
            }
            value1 = value1 + 2u;
            word0 = value1;
        } while (word0 != 142u);
        value1 = value2 - value3;
        store<U32>(input, 0, U32(U32(value1 > value2) ? 0u : value1));
        store<U8>(input, 4, 1u);
        return;
    }
    store<U8>(input, 0, 0u);
    store<U8>(input, 4, 0u);
}

// 原函式 907
void recordwriters907(U32 arg1, U64 arg2, U64 arg3, U32 arg4) {
    U64 value4 = 0;
    if (arg4 & 64u) {
        arg2 = arg3 >> ((U64((arg4 + 4294967232u))) & 63);
        arg3 = 0ull;
        goto done2;
    }
    if (!arg4) goto done2;
    value4 = U64(arg4);
    arg2 = (arg3 << ((U64((64u - arg4))) & 63)) | (arg2 >> (value4 & 63));
    arg3 = arg3 >> (value4 & 63);
done2:;
    store<U64>(arg1, 0, arg2);
    store<U64>(arg1, 8, arg3);
}

// 原函式 917
void recordwriters917(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value2 = recordreaders1735(arg2);
    if (value2 < 1073741808u) {
        if (value2 < 2u) {
            store<U8>(arg1, 11, value2);
            goto done4;
        }
        word0 = arg1;
        if (value2 >= 2u) {
            value3 = (value2 + 4u) & 4294967292u;
            word1 = value3;
            --value3;
            word1 = U32(value3 == 2u) ? word1 : value3;
            goto done6;
        }
        word1 = 1u;
    done6:;
        value4 = word1 + 1u;
        value3 = owners863(value4);
        store<U32>(word0, 0, value3);
        store<U32>(arg1, 8, (value4 | 2147483648u));
        store<U32>(arg1, 4, value2);
        arg1 = value3;
    done4:;
        recordwriters810(arg1, arg2, value2);
        store<U32>((arg1 + (value2 << 2)), 0u, 0u);
        goto done2;
    }
    actions630();
    __builtin_trap();
done2:;
}

// 原函式 919
U32 recordwriters919(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 value11 = 0, value12 = 0;
    value11 = load<U32>(arg4, 0);
    if (value11 != arg3) goto done3;
    value12 = 43u;
    if (arg1 != load<U32>(arg11, 96)) {
        value12 = 45u;
        if (load<U32>(arg11, 100) != arg1) goto done3;
    }
    store<U32>(arg4, 0, (arg3 + 1u));
    store<U8>(arg3, 0, value12);
    goto done2;
done3:;
    if (!(((arg8 & 128u) >> 7) ? arg7 : (arg8 & 255u))) goto done6;
    if (arg1 != arg6) goto done6;
    arg8 = 0u;
    arg1 = load<U32>(arg10, 0);
    if (S32((arg1 - arg9)) > 159) goto done5;
    arg2 = load<U32>(arg5, 0);
    store<U32>(arg10, 0, (arg1 + 4u));
    store<U32>(arg1, 0, arg2);
    goto done2;
done6:;
    arg8 = 4294967295u;
    arg6 = (recordreaders1321(arg11, (arg11 + 104u), arg1)) - arg11;
    if (S32(arg6) > 92) goto done5;
    arg1 = U32(S32(arg6) >> (2 & 31));
    switch ((arg2 - 8u)) {
        case 0: goto done9;
        case 1: goto done7;
        case 2: goto done9;
        default: goto done8;
    }
done9:;
    if (S32(arg1) < S32(arg2)) goto done7;
    goto done5;
done8:;
    if (arg2 != 16u) goto done7;
    if (S32(arg6) < 88) goto done7;
    if (arg3 == value11) goto done5;
    if (S32((value11 - arg3)) > 2) goto done5;
    if (U32(load<U8>((value11 - 1u), 0u)) != 48u) goto done5;
    store<U32>(arg5, 0, 0u);
    store<U32>(arg4, 0, (value11 + 1u));
    store<U8>(value11, 0, U32(load<U8>((arg1 + 4601936u), 0u)));
    return 0u;
done7:;
    store<U32>(arg4, 0, (value11 + 1u));
    store<U8>(value11, 0, U32(load<U8>((arg1 + 4601936u), 0u)));
    store<U32>(arg5, 0, (load<U32>(arg5, 0) + 1u));
    arg8 = 0u;
done5:;
    return arg8;
done2:;
    store<U32>(arg5, 0, 0u);
    return 0u;
}

// 原函式 921
U32 recordwriters921(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11) {
    U32 value11 = 0, value12 = 0, value13 = 0;
    value11 = load<U32>(arg4, 0);
    if (value11 != arg3) goto done3;
    value12 = 43u;
    value13 = arg1 & 255u;
    if (value13 != U32(load<U8>(arg11, 24))) {
        value12 = 45u;
        if (U32(load<U8>(arg11, 25)) != value13) goto done3;
    }
    store<U32>(arg4, 0, (arg3 + 1u));
    store<U8>(arg3, 0, value12);
    goto done2;
done3:;
    if (!(((arg8 & 128u) >> 7) ? arg7 : (arg8 & 255u))) goto done6;
    if (arg1 != arg6) goto done6;
    arg8 = 0u;
    arg1 = load<U32>(arg10, 0);
    if (S32((arg1 - arg9)) > 159) goto done5;
    arg2 = load<U32>(arg5, 0);
    store<U32>(arg10, 0, (arg1 + 4u));
    store<U32>(arg1, 0, arg2);
    goto done2;
done6:;
    arg8 = 4294967295u;
    arg1 = (recordreaders1325(arg11, (arg11 + 26u), arg1)) - arg11;
    if (S32(arg1) > 23) goto done5;
    switch ((arg2 - 8u)) {
        case 0: goto done9;
        case 1: goto done7;
        case 2: goto done9;
        default: goto done8;
    }
done9:;
    if (S32(arg1) < S32(arg2)) goto done7;
    goto done5;
done8:;
    if (arg2 != 16u) goto done7;
    if (S32(arg1) < 22) goto done7;
    if (arg3 == value11) goto done5;
    if (S32((value11 - arg3)) > 2) goto done5;
    if (U32(load<U8>((value11 - 1u), 0u)) != 48u) goto done5;
    store<U32>(arg5, 0, 0u);
    store<U32>(arg4, 0, (value11 + 1u));
    store<U8>(value11, 0, U32(load<U8>((arg1 + 4601936u), 0u)));
    return 0u;
done7:;
    store<U32>(arg4, 0, (value11 + 1u));
    store<U8>(value11, 0, U32(load<U8>((arg1 + 4601936u), 0u)));
    store<U32>(arg5, 0, (load<U32>(arg5, 0) + 1u));
    arg8 = 0u;
done5:;
    return arg8;
done2:;
    store<U32>(arg5, 0, 0u);
    return 0u;
}

// 原函式 923
U32 recordwriters923(U64 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    U64 value5 = 0;
    if (arg1 < 4294967296ull) {
        value5 = arg1;
        goto done2;
    }
    do {
        --arg2;
        value5 = udiv(arg1, 10ull);
        store<U8>(arg2, 0, ((U32(((value5 * 246ull) + arg1))) | 48u));
        value2 = U32(arg1 > 42949672959ull);
        arg1 = value5;
    } while (value2);
done2:;
    value2 = U32(value5);
    if (value2) {
        do {
            --arg2;
            value3 = udiv(value2, 10u);
            store<U8>(arg2, 0, (((value3 * 246u) + value2) | 48u));
            value4 = U32(value2 > 9u);
            value2 = value3;
        } while (value4);
    }
    return arg2;
}

// 原函式 927
void resizetextzeroed(U32 dest, U32 length) {
    const textview text{dest};
    const U32 original = text.size();
    if (length > original) {
        const U32 added = length - original;
        // 沿用原本的第二次讀取；容量判斷使用這次取得的標記。
        const U32 stored = load<U32>(dest, 4);
        const U32 tag = load<U8>(dest, 11);
        const U32 onheap = (tag & 128u) >> 7;
        const U32 current = onheap ? stored : tag;
        const U32 end = current + added;
        const U32 capacity = onheap ? (load<U32>(dest, 8) & 0x7fffffffu) - 1u : 10u;
        if (added > capacity - current) {
            growtextstorage(dest, capacity, end - capacity, current, current);
        }
        const U32 data = text.data();
        fillbytecount(current + data, added, 0u);
        if (text.external()) store<U32>(dest, 4, end);
        else store<U8>(dest, 11, end);
        store<U8>(end + data, 0, 0u);
        return;
    }
    finishtextwrite(dest, text.data(), length);
}

// 原函式 928
void recordwriters928() {
    U32 frame = 0;
    frame = stackptr - 16u;
    if (load<U32>(4611668u, 0) != 4294967295u) goto done2;
    if (!load<U8>(6567916u, 0)) {
        store<U8>(6567916u, 0, 1u);
    }
    store<U32>(4611664u, 0, 4u);
    store<U32>(4611668u, 0, 0u);
    store<U32>(frame, 12, 0u);
    if (!load<U32>(frame, 12)) goto done2;
    store<U32>(4611664u, 0, 16u);
    store<U32>(4611668u, 0, 2u);
done2:;
}

// 原函式 930
U32 recordwriters930(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0;
    frame = clientmem::pushframe(48);
    value3 = load<U32>(arg1, 12);
    if (!(S32(value3) > 0)) goto branch3;
repeat4:;
    value4 = load<U32>(arg1, 16) + (value9 << 5);
    if (load<U32>(value4, 16) != 2u) goto done5;
    if (load<U32>(value4, 20) != arg2) goto done5;
    value3 = 0u;
    switch ((load<U32>(value4, 0) - 1u)) {
        case 0: goto done9;
        case 1: goto done10;
        case 2: goto done8;
        default: goto done6;
    }
done10:;
    value5 = load<U32>(arg1, 0);
    if (!value5) {
        sdlerror(370888u, 0u);
        word0 = 0u;
        goto done11;
    }
    value6 = load<U32>(value5, 36);
    word0 = value6;
    value2 = load<U32>(value4, 4);
    word1 = value2;
    if (S32(word0) > S32(word1)) {
        word0 = load<U32>(value5, 40) + (value2 * 24u);
        word0 = load<U16>(word0, 2);
        goto done11;
    }
    store<U32>(frame, 0, value6);
    sdlerror(375266u, frame);
    word0 = 0u;
done11:;
    value2 = U32(S32((word0 << 16)) >> (16 & 31));
    value5 = load<U32>(value4, 12);
    word0 = value5;
    value8 = load<U32>(value4, 8);
    word1 = value8;
    if (S32(word0) > S32(word1)) {
        if (S32(value2) < S32(value8)) goto done6;
        if (S32(value2) <= S32(value5)) goto done14;
        goto done6;
    }
    if (S32(value2) < S32(value5)) goto done6;
    if (S32(value2) > S32(value8)) goto done6;
done14:;
    value3 = load<U32>(value4, 28);
    value6 = load<U32>(value4, 24);
    word1 = value6;
    if (value8 != word1) goto done16;
    if (value3 != value5) goto done16;
    value3 = value2;
    goto done6;
done16:;
    value10 = ((F32(S32((value2 - value8)))) / (F32(S32((value5 - value8))))) * (F32(S32((value3 - value6))));
    if (__builtin_fabsf(value10) < 2147483648.0f) {
        value3 = value6 + U32(__builtin_wasm_trunc_s_i32_f32(value10));
        goto done6;
    }
    value3 = value6 - 2147483648u;
    goto done6;
done9:;
    value5 = load<U32>(arg1, 0);
    if (!value5) {
        sdlerror(370888u, 0u);
        goto done6;
    }
    value6 = load<U32>(value5, 60);
    word0 = value6;
    value2 = load<U32>(value4, 4);
    word1 = value2;
    if (S32(word0) <= S32(word1)) {
        store<U32>(frame, 16, value6);
        sdlerror(373711u, (frame + 16u));
        goto done6;
    }
    word0 = load<U32>(value5, 64) + value2;
    value3 = load<U8>(word0, 0);
    if (!(value3 == 1u)) {
        goto done6;
    done8:;
        value5 = load<U32>(arg1, 0);
        if (!value5) {
            sdlerror(370888u, 0u);
            word0 = 0u;
            goto done20;
        }
        value6 = load<U32>(value5, 44);
        word0 = value6;
        value2 = load<U32>(value4, 4);
        word1 = value2;
        if (S32(word0) > S32(word1)) {
            word0 = load<U32>(value5, 48) + value2;
            word0 = load<U8>(word0, 0);
            goto done20;
        }
        store<U32>(frame, 32, value6);
        sdlerror(372964u, (frame + 32u));
        word0 = 0u;
    done20:;
        value2 = word0;
        if (!(value2 & U32(load<U8>(value4, 8)))) goto done6;
    }
    value3 = load<U32>(value4, 28);
done6:;
    if (!value3) goto done23;
    value6 = load<U32>(value4, 24);
    word1 = value6;
    value2 = load<U32>(value4, 28);
    word2 = value2;
    if (S32(value3) < S32(U32(U32(S32(value2) > S32(value6)) ? word1 : word2))) goto done23;
    if (!(S32(value3) <= S32(U32(U32(S32(value2) < S32(value6)) ? value6 : value2)))) {
    done23:;
        value3 = load<U32>(arg1, 12);
    done5:;
        ++value9;
        word0 = value9;
        if (S32(word0) < S32(value3)) goto repeat4;
    branch3:;
        value3 = 0u;
    }
    clientmem::popframe(frame, 48);
    return U32(S32((value3 << 16)) >> (16 & 31));
}

// 原函式 933
U32 recordwriters933(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2, word3;
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0, value14 = 0, decimal2, decimal3;
    F64 rootvalue;
    F64 decimal4, decimal0, decimal1, decimal5;
    F64 magnitude3;
    F32 value16 = 0, value17 = 0, value18 = 0, real0;
    F32 magnitude;
    F32 magnitude2;
    F32 real1;
    U64 value21 = 0;
    value6 = load<F64>(arg2, 8);
    value10 = load<F64>(arg2, 24);
    value2 = value6 > value10;
    value11 = load<F64>(arg2, 40);
    word3 = value11 < (load<F64>((arg2 + (value2 << 4)), 8u));
    value3 = (arg2 + 8u) + ((word3 ? 2u : value2) << 4);
    value12 = load<F64>(arg2, 0);
    value8 = load<F64>(arg2, 16);
    value2 = value12 > value8;
    value9 = load<F64>(arg2, 32);
    word3 = value9 < (load<F64>((arg2 + (value2 << 4)), 0u));
    value17 = F32((load<F64>((arg2 + ((word3 ? 2u : value2) << 4)), 0u)));
    magnitude = __builtin_fabsf(value17);
    value18 = F32(value12);
    real0 = value18;
    if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
        word0 = 1u;
        if (magnitude <= 9.5367431640625e-07f) goto done2;
    }
    value2 = __builtin_bit_cast(U32, value18);
    value4 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value17);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = U32(S32(value4) < S32((value2 + 16u))) & U32(S32(value2) < S32((value4 + 16u)));
done2:;
    value4 = word0;
    value18 = F32(load<F64>(value3, 0));
    magnitude2 = __builtin_fabsf(value18);
    value16 = F32(value6);
    real0 = value16;
    if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
        word0 = 1u;
        if (magnitude2 <= 9.5367431640625e-07f) goto done4;
    }
    value2 = __builtin_bit_cast(U32, value16);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value18);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = U32(S32(value3) < S32((value2 + 16u))) & U32(S32(value2) < S32((value3 + 16u)));
done4:;
    value3 = word0;
    value16 = F32(value8);
    real0 = value16;
    if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
        word0 = 2u;
        if (magnitude <= 9.5367431640625e-07f) goto done6;
    }
    value2 = __builtin_bit_cast(U32, value17);
    value5 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value16);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = U32(S32(value2) < S32((value5 + 16u))) ? U32(U32(S32(value5) < S32((value2 + 16u))) << 1) : 0u;
done6:;
    value4 = word0 | value4;
    value16 = F32(value10);
    real0 = value16;
    if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
        word0 = 2u;
        if (magnitude2 <= 9.5367431640625e-07f) goto done8;
    }
    value2 = __builtin_bit_cast(U32, value18);
    value5 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value16);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = U32(S32(value2) < S32((value5 + 16u))) ? U32(U32(S32(value5) < S32((value2 + 16u))) << 1) : 0u;
done8:;
    value5 = word0 | value3;
    value16 = F32(value9);
    real0 = value16;
    if (__builtin_fabsf(real0) <= 9.5367431640625e-07f) {
        word0 = 4u;
        if (magnitude <= 9.5367431640625e-07f) goto done10;
    }
    value2 = __builtin_bit_cast(U32, value17);
    value3 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    value2 = __builtin_bit_cast(U32, value16);
    value2 = U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2;
    word0 = U32(S32(value2) < S32((value3 + 16u))) ? U32(U32(S32(value3) < S32((value2 + 16u))) << 2) : 0u;
done10:;
    value2 = word0 | value4;
    word0 = value2;
    value17 = F32(value11);
    real1 = value17;
    if (__builtin_fabsf(real1) <= 9.5367431640625e-07f) {
        word1 = 4u;
        if (magnitude2 <= 9.5367431640625e-07f) goto done12;
    }
    value3 = __builtin_bit_cast(U32, value18);
    value4 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    value3 = __builtin_bit_cast(U32, value17);
    value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word1 = U32(S32(value3) < S32((value4 + 16u))) ? U32(U32(S32(value4) < S32((value3 + 16u))) << 2) : 0u;
done12:;
    value3 = word1 | value5;
    if (((word0 & value3) & 5u) == 5u) {
        store<U64>(arg1, 16, load<U64>(arg2, 0));
        store<U64>(arg1, 24, load<U64>(arg2, 8));
        value21 = load<U64>(arg2, 0);
        store<U64>(arg1, 8, load<U64>(arg2, 8));
        store<U64>(arg1, 0, value21);
        return 1u;
    }
    if (value2 == 7u) goto done15;
    if (value3 == 7u) goto done15;
    value8 = 0.0;
    value9 = 0.0;
    value6 = load<F64>(arg2, 8);
    value10 = load<F64>(arg2, 40);
    value13 = value6 - value10;
    value11 = load<F64>(arg2, 32);
    value12 = load<F64>(arg2, 0);
    value14 = value11 - value12;
    rootvalue = __builtin_sqrt(((value13 * value13) + (value14 * value14)));
    if (!U32(__builtin_fabs(rootvalue) < 1.1920928955078125e-07)) {
        value8 = 1.0 / rootvalue;
        value9 = ((value12 * value10) - (value6 * value11)) * value8;
        value7 = value14 * value8;
        value8 = value13 * value8;
    }
    decimal0 = value9;
    decimal1 = value8;
    value8 = load<F64>(arg2, 16);
    value9 = load<F64>(arg2, 24);
    value7 = decimal0 + ((decimal1 * value8) + (value7 * value9));
    decimal0 = value7;
    magnitude3 = __builtin_fabs(value7);
    value7 = U32(value6 < value12) ? value6 : value12;
    value7 = U32(value7 > value8) ? value8 : value7;
    value7 = U32(value7 > value9) ? value9 : value7;
    value7 = U32(value7 > value11) ? value11 : value7;
    value7 = -(U32(value7 > value10) ? value10 : value7);
    value6 = U32(value6 > value12) ? value6 : value12;
    value6 = U32(value6 < value8) ? value8 : value6;
    value6 = U32(value6 < value9) ? value9 : value6;
    value6 = U32(value6 < value11) ? value11 : value6;
    value6 = U32(value6 < value10) ? value10 : value6;
    word0 = U32(decimal0 == 0.0) | U32(magnitude3 < (__builtin_fabs(((U32(value6 < value7) ? value7 : value6) * 1.1920928955078125e-07))));
    if (word0) goto done15;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    return 3u;
done15:;
    store<U64>(arg1, 0, load<U64>(arg2, 0));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U64>(arg1, 16, load<U64>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 40));
    decimal2 = load<F64>(arg1, 0);
    decimal3 = load<F64>(arg1, 8);
    decimal4 = load<F64>(arg1, 16);
    decimal5 = load<F64>(arg1, 24);
    word2 = values529(decimal2, decimal3, decimal4, decimal5);
    return (word2 ? 1u : 2u);
}

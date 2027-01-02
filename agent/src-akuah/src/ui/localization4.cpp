#include "functions.hpp"
#include "renderer/healthbar.hpp"

// 原函式 5158
void localization5158(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485372u, 0)) & 1u) {
        value2 = load<U32>(6485368u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 64424905782ull);
    word0 = 6485368u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 396342u);
        store<U32>(arg2, 0, 15u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485372u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5162
U32 localization5162(U32 input) {
    U32 scratch1 = 0, scratch2 = 0, value3 = 0, scratch4 = 0, value5 = 0, frame = 0;
    U32 framebase;
    U32 value7 = 0, value8 = 0, value9 = 0, scratch10 = 0, value11 = 0, value12 = 0;
    U32 copydest;
    U32 copydest2;
    U32 framebase2;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word0, word1;
    U32 word2;
    U64 value17 = 0, value18 = 0, value19 = 0;
    frame = clientmem::pushframe(11120);
    if (!load<U8>(5215208u, 0)) {
        if (!load<U8>(5217672u, 0)) {
            owners551(5217620u);
            store<U64>(5217648u, 0, 0ull);
            store<U32>(5217644u, 0, 4429200u);
            store<U32>(5217620u, 0, 4423792u);
            store<U8>(5217668u, 0, 0u);
            store<U32>(5217664u, 0, 0u);
            store<U32>(5217656u, 0, 0u);
            store<U8>(5217672u, 0, 1u);
        }
        store<U8>(5215208u, 0, 1u);
        store<U32>(5215204u, 0, 5217620u);
    }
    if (!load<U8>(5215232u, 0)) {
        store<U32>(5215212u, 0, 4429152u);
        store<U32>(5215216u, 0, 0u);
        store<U32>(5215220u, 0, 0u);
        store<U32>(5215224u, 0, 0u);
        store<U32>(5215228u, 0, 0u);
        store<U8>(5215232u, 0, 1u);
    }
    if (!load<U8>(5215248u, 0)) {
        store<U32>(5215240u, 0, 0u);
        store<U32>(5215236u, 0, 0u);
        store<U32>(5215244u, 0, 0u);
        store<U8>(5215248u, 0, 1u);
    }
    if (!(!load<U8>(5217616u, 0))) goto branch6;
    store<U64>((frame + 2544u), 0u, 0ull);
    store<U16>((frame + 2552u), 0u, 0u);
    store<U64>(frame, 2536, 0ull);
    store<U32>(frame, 2516, 633u);
    store<U32>(frame, 2512, 4429056u);
    input = frame + 2512u;
    store<U32>(frame, 2528, input);
    indirect989((frame + 2560u), input);
    value5 = frame + 2608u;
    scratch2 = clientmem::pushframe(80);
    scratch1 = frame + 2536u;
    store<U16>(scratch2, 24, U32(load<U16>(scratch1, 16)));
    store<U64>(scratch2, 16, load<U64>(scratch1, 8));
    store<U64>(scratch2, 8, load<U64>(scratch1, 0));
    value17 = load<U64>(scratch1, 24);
    store<U64>(scratch2, 32, value17);
    value8 = load<U32>(scratch1, 32);
    store<U32>(scratch2, 40, value8);
    scratch4 = load<U32>(scratch1, 36);
    store<U32>(scratch2, 44, scratch4);
    value9 = load<U32>(scratch1, 40);
    store<U32>(scratch2, 48, value9);
    store<U32>(scratch1, 40, 0u);
    store<U64>(scratch1, 32, 0ull);
    input = scratch2 + 56u;
    value7 = load<U32>((scratch1 + 64u), 0u);
    if (!value7) {
        store<U32>(scratch2, 72, 0u);
        goto done7;
    }
    if ((scratch1 + 48u) == value7) {
        store<U32>(scratch2, 72, input);
        word0 = value7;
        word1 = input;
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(scratch2, 72);
        value9 = load<U32>(scratch2, 48);
        scratch4 = load<U32>(scratch2, 44);
        value8 = load<U32>(scratch2, 40);
        value17 = load<U64>(scratch2, 32);
        goto done7;
    }
    store<U32>(scratch2, 72, value7);
    store<U32>(scratch1, 64, 0u);
    value3 = value7;
done7:;
    store<U64>(value5, 0, load<U64>(scratch2, 8));
    store<U16>(value5, 16, U32(load<U16>(scratch2, 24)));
    store<U64>(value5, 8, load<U64>(scratch2, 16));
    store<U32>(value5, 40, value9);
    store<U32>(value5, 36, scratch4);
    store<U32>(value5, 32, value8);
    store<U64>(value5, 24, value17);
    store<U32>(scratch2, 48, 0u);
    store<U64>(scratch2, 40, 0ull);
    if (!value3) {
        store<U32>((value5 + 64u), 0u, 0u);
        goto done10;
    }
    if (input == value3) {
        value3 = value5 + 48u;
        store<U32>(value5, 64, value3);
        word0 = input;
        word1 = value3;
        word2 = load<U32>(scratch2, 56);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value3 = load<U32>(scratch2, 72);
        if (input == value3) {
            word0 = load<U32>(scratch2, 56) + 16u;
            goto done13;
        }
        if (!value3) goto done10;
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done13:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done10;
    }
    store<U32>(value5, 64, value3);
    store<U32>(scratch2, 72, 0u);
done10:;
    store<U32>(scratch2, 40, 0u);
    freeblock(load<U32>(scratch2, 48));
    clientmem::popframe(scratch2, 80);
    scratch2 = frame + 2680u;
    input = 0u;
    scratch1 = clientmem::pushframe(144);
    value7 = value5;
    store<U16>(scratch1, 16, U32(load<U16>(value7, 16)));
    store<U64>(scratch1, 8, load<U64>(value5, 8));
    store<U64>(scratch1, 0, load<U64>(value5, 0));
    value17 = load<U64>(value5, 24);
    store<U64>(scratch1, 24, value17);
    value8 = load<U32>(value5, 32);
    store<U32>(scratch1, 32, value8);
    scratch4 = load<U32>(value5, 36);
    store<U32>(scratch1, 36, scratch4);
    value9 = load<U32>(value5, 40);
    store<U32>(scratch1, 40, value9);
    store<U32>(value5, 40, 0u);
    store<U64>(value5, 32, 0ull);
    value5 = scratch1 + 48u;
    value3 = load<U32>((value7 + 64u), 0u);
    if (!value3) {
        store<U32>((scratch1 + 64u), 0u, 0u);
        goto done15;
    }
    if ((value7 + 48u) == value3) {
        store<U32>(scratch1, 64, value5);
        word0 = value3;
        word1 = value5;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        input = load<U32>(scratch1, 64);
        value9 = load<U32>(scratch1, 40);
        scratch4 = load<U32>(scratch1, 36);
        value8 = load<U32>(scratch1, 32);
        value17 = load<U64>(scratch1, 24);
        goto done15;
    }
    store<U32>(scratch1, 64, value3);
    store<U32>(value7, 64, 0u);
    input = value3;
done15:;
    store<U32>(scratch1, 112, value9);
    store<U32>(scratch1, 108, scratch4);
    store<U32>(scratch1, 104, value8);
    store<U16>(scratch1, 88, U32(load<U16>(scratch1, 16)));
    store<U64>(scratch1, 80, load<U64>(scratch1, 8));
    store<U64>(scratch1, 72, load<U64>(scratch1, 0));
    store<U64>(scratch1, 96, value17);
    value7 = 0u;
    store<U32>(scratch1, 40, 0u);
    store<U64>(scratch1, 32, 0ull);
    value3 = scratch1 + 120u;
    if (!input) {
        store<U32>(scratch1, 136, 0u);
        goto done18;
    }
    if (input == value5) {
        store<U32>(scratch1, 136, value3);
        word0 = value5;
        word1 = value3;
        word2 = load<U32>(scratch1, 48);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value7 = load<U32>(scratch1, 136);
        value9 = load<U32>(scratch1, 112);
        scratch4 = load<U32>(scratch1, 108);
        value8 = load<U32>(scratch1, 104);
        value17 = load<U64>(scratch1, 96);
        goto done18;
    }
    store<U32>(scratch1, 64, 0u);
    store<U32>(scratch1, 136, input);
    value7 = input;
done18:;
    store<U64>(scratch2, 8, load<U64>(scratch1, 72));
    store<U16>(scratch2, 24, U32(load<U16>(scratch1, 88)));
    store<U64>(scratch2, 16, load<U64>(scratch1, 80));
    store<U32>(scratch2, 48, value9);
    store<U32>(scratch2, 44, scratch4);
    store<U32>(scratch2, 40, value8);
    store<U64>(scratch2, 32, value17);
    store<U32>(scratch1, 112, 0u);
    store<U64>(scratch1, 104, 0ull);
    if (!value7) {
        store<U32>(scratch2, 72, 0u);
        goto done21;
    }
    if (value3 == value7) {
        input = scratch2 + 56u;
        store<U32>(scratch2, 72, input);
        word0 = value3;
        word1 = input;
        word2 = load<U32>(scratch1, 120);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        input = load<U32>(scratch1, 136);
        if (value3 == input) {
            word0 = load<U32>(scratch1, 120) + 16u;
            goto done24;
        }
        if (!input) goto done21;
        value3 = input;
        word0 = load<U32>(value3, 0) + 20u;
    done24:;
        input = word0;
        word0 = value3;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done21;
    }
    store<U32>(scratch2, 72, value7);
    store<U32>(scratch1, 136, 0u);
done21:;
    store<U32>(scratch1, 104, 0u);
    freeblock(load<U32>(scratch1, 112));
    input = load<U32>(scratch1, 64);
    if (value5 == input) {
        word0 = load<U32>(scratch1, 48) + 16u;
        goto done27;
    }
    if (input) {
        value5 = input;
        word0 = load<U32>(value5, 0) + 20u;
    done27:;
        input = word0;
        word0 = value5;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch1, 32, 0u);
    freeblock(load<U32>(scratch1, 40));
    clientmem::popframe(scratch1, 144);
    word0 = frame + 1792u;
    if (load<U8>(6259504u, 0)) {
        word1 = load<U32>(6259500u, 0);
        goto done29;
    }
    input = localization399(68719858999ull);
    store<U8>(6259504u, 0, 1u);
    store<U32>(6259500u, 0, input);
    word1 = input;
done29:;
    formatlabel(word0, word1, 0ull, 1u);
    value9 = frame + 1800u;
    browserhooks895(value9, load<U64>(frame, 1792));
    value8 = frame + 3720u;
    value5 = value8;
    word0 = value5;
    value7 = frame + 2760u;
    store<U64>(value7, 8, load<U64>(scratch2, 8));
    store<U16>(value7, 24, U32(load<U16>(scratch2, 24)));
    store<U64>(value7, 16, load<U64>(scratch2, 16));
    value17 = load<U64>(scratch2, 32);
    store<U32>(value7, 48, 0u);
    store<U64>(value7, 40, 0ull);
    store<U64>(value7, 32, value17);
    store<U32>(value7, 40, load<U32>(scratch2, 40));
    store<U32>(value7, 44, load<U32>(scratch2, 44));
    store<U32>(value7, 48, load<U32>(scratch2, 48));
    store<U32>(scratch2, 48, 0u);
    store<U64>(scratch2, 40, 0ull);
    input = load<U32>(scratch2, 72);
    if (!input) {
        store<U32>(value7, 72, 0u);
        goto done31;
    }
    if ((scratch2 + 56u) == input) {
        input = value7 + 56u;
        store<U32>(value7, 72, input);
        value3 = load<U32>(scratch2, 72);
        word0 = value3;
        word1 = input;
        word2 = load<U32>(value3, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done31;
    }
    store<U32>(value7, 72, input);
    store<U32>(scratch2, 72, 0u);
done31:;
    store<U32>(value7, 96, load<U32>(value9, 8));
    store<U32>((recordwriters367((value7 + 104u), (value9 + 16u))), 0u, 4428252u);
    store<U16>(value7, 732, U32(load<U16>(value9, 644)));
    store<U32>(value7, 739, load<U32>(value9, 651));
    store<U32>(value7, 736, load<U32>(value9, 648));
    store<U8>(value7, 764, U32(load<U8>(value9, 676)));
    store<U64>(value7, 756, load<U64>(value9, 668));
    store<U64>(value7, 748, load<U64>(value9, 660));
    store<U64>(value7, 768, load<U64>(value9, 680));
    store<U32>(value7, 776, load<U32>(value9, 688));
    store<U32>(value9, 688, 0u);
    store<U64>(value9, 680, 0ull);
    value17 = load<U64>(value9, 692);
    value18 = load<U64>(value9, 700);
    store<U32>(value7, 804, 1u);
    store<U8>(value7, 808, 0u);
    store<U8>(value7, 952, 0u);
    store<U64>(value7, 788, value18);
    store<U64>(value7, 780, value17);
    scratch2 = clientmem::pushframe(1920);
    value3 = value7;
    store<U16>(scratch2, 24, U32(load<U16>(value3, 24)));
    store<U64>(scratch2, 16, load<U64>(value3, 16));
    store<U64>(scratch2, 8, load<U64>(value3, 8));
    store<U64>(scratch2, 32, load<U64>(value3, 32));
    store<U32>(scratch2, 40, load<U32>(value3, 40));
    store<U32>(scratch2, 44, load<U32>(value3, 44));
    store<U32>(scratch2, 48, load<U32>(value3, 48));
    store<U32>(value3, 48, 0u);
    store<U64>(value3, 40, 0ull);
    input = scratch2 + 56u;
    scratch1 = load<U32>(value3, 72);
    if (!scratch1) {
        store<U32>(scratch2, 72, 0u);
        goto done34;
    }
    if ((value3 + 56u) == scratch1) {
        store<U32>(scratch2, 72, input);
        word0 = scratch1;
        word1 = input;
        word2 = load<U32>(scratch1, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done34;
    }
    store<U32>(scratch2, 72, scratch1);
    store<U32>(value3, 72, 0u);
done34:;
    store<U8>(scratch2, 80, U32(load<U8>(value3, 80)));
    store<U32>(scratch2, 96, load<U32>(value3, 96));
    scratch10 = recordwriters367((scratch2 + 104u), (value3 + 104u));
    store<U32>(scratch10, 0, 4428252u);
    store<U16>(scratch2, 732, U32(load<U16>(value3, 732)));
    store<U32>(scratch2, 739, load<U32>(value3, 739));
    store<U32>(scratch2, 736, load<U32>(value3, 736));
    store<U8>(scratch2, 764, U32(load<U8>(value3, 764)));
    store<U64>(scratch2, 756, load<U64>(value3, 756));
    store<U64>(scratch2, 748, load<U64>(value3, 748));
    store<U32>(scratch2, 776, load<U32>(value3, 776));
    store<U64>(scratch2, 768, load<U64>(value3, 768));
    store<U64>(value3, 768, 0ull);
    store<U32>(value3, 776, 0u);
    store<U64>(scratch2, 788, load<U64>(value3, 788));
    store<U64>(scratch2, 780, load<U64>(value3, 780));
    store<U32>(scratch2, 804, load<U32>(value3, 804));
    scratch4 = copymemory((scratch2 + 808u), (value3 + 808u), 148u);
    store<U16>(scratch2, 984, U32(load<U16>(scratch2, 24)));
    store<U64>(scratch2, 976, load<U64>(scratch2, 16));
    value17 = load<U64>(scratch2, 8);
    store<U64>(scratch2, 992, load<U64>(scratch2, 32));
    store<U32>(scratch2, 1000, load<U32>(scratch2, 40));
    store<U64>(scratch2, 1004, load<U64>(scratch2, 44));
    store<U64>(scratch2, 968, value17);
    store<U32>(scratch2, 40, 0u);
    store<U64>(scratch2, 44, 0ull);
    value3 = scratch2 + 1016u;
    scratch1 = load<U32>(scratch2, 72);
    if (!scratch1) {
        store<U32>((scratch2 + 1032u), 0u, 0u);
        goto done37;
    }
    if (input == scratch1) {
        store<U32>(scratch2, 1032, value3);
        word0 = input;
        word1 = value3;
        word2 = load<U32>(scratch2, 56);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done37;
    }
    store<U32>(scratch2, 72, 0u);
    store<U32>(scratch2, 1032, scratch1);
done37:;
    store<U8>(scratch2, 1040, U32(load<U8>(scratch2, 80)));
    store<U32>(scratch2, 1056, load<U32>(scratch2, 96));
    value12 = recordwriters367((scratch2 + 1064u), scratch10);
    store<U32>(value12, 0, 4428252u);
    store<U16>(scratch2, 1692, U32(load<U16>(scratch2, 732)));
    store<U32>((scratch2 + 1699u), 0u, load<U32>(scratch2, 739));
    store<U32>(scratch2, 1696, load<U32>(scratch2, 736));
    store<U8>((scratch2 + 1724u), 0u, U32(load<U8>(scratch2, 764)));
    store<U64>((scratch2 + 1716u), 0u, load<U64>(scratch2, 756));
    store<U64>(scratch2, 1708, load<U64>(scratch2, 748));
    store<U32>((scratch2 + 1736u), 0u, load<U32>(scratch2, 776));
    store<U64>(scratch2, 1728, load<U64>(scratch2, 768));
    store<U32>(scratch2, 776, 0u);
    store<U64>(scratch2, 768, 0ull);
    store<U64>((scratch2 + 1748u), 0u, load<U64>(scratch2, 788));
    value17 = load<U64>(scratch2, 780);
    store<U32>(scratch2, 1764, load<U32>(scratch2, 804));
    store<U64>(scratch2, 1740, value17);
    value15 = copymemory((scratch2 + 1768u), scratch4, 148u);
    store<U16>(value5, 32, U32(load<U16>(scratch2, 984)));
    store<U64>(value5, 24, load<U64>(scratch2, 976));
    store<U64>(value5, 16, load<U64>(scratch2, 968));
    store<U64>(value5, 40, load<U64>(scratch2, 992));
    store<U32>(value5, 48, load<U32>(scratch2, 1000));
    store<U32>(value5, 52, load<U32>(scratch2, 1004));
    store<U32>(value5, 56, load<U32>(scratch2, 1008));
    store<U32>(scratch2, 1008, 0u);
    store<U64>(scratch2, 1000, 0ull);
    value11 = scratch2 + 1740u;
    scratch1 = scratch2 + 1728u;
    scratch4 = scratch2 + 1708u;
    value13 = scratch2 + 1696u;
    value14 = load<U32>((scratch2 + 1032u), 0u);
    if (!value14) {
        store<U32>(value5, 80, 0u);
        goto done40;
    }
    if (value3 == value14) {
        value14 = value5 + 64u;
        store<U32>(value5, 80, value14);
        word0 = value3;
        word1 = value14;
        word2 = load<U32>(scratch2, 1016);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done40;
    }
    store<U32>(value5, 80, value14);
    store<U32>(scratch2, 1032, 0u);
done40:;
    store<U8>(value5, 88, U32(load<U8>(scratch2, 1040)));
    store<U32>(value5, 104, load<U32>(scratch2, 1056));
    store<U32>((recordwriters367((value5 + 112u), value12)), 0u, 4428252u);
    store<U16>(value5, 740, U32(load<U16>(scratch2, 1692)));
    store<U32>(value5, 747, load<U32>(value13, 3));
    store<U32>(value5, 744, load<U32>(value13, 0));
    store<U64>(value5, 756, load<U64>(scratch4, 0));
    store<U64>(value5, 764, load<U64>(scratch4, 8));
    store<U8>(value5, 772, U32(load<U8>(scratch4, 16)));
    store<U32>(value5, 784, load<U32>(scratch1, 8));
    store<U64>(value5, 776, load<U64>(scratch1, 0));
    store<U64>(scratch1, 0, 0ull);
    store<U32>(scratch1, 8, 0u);
    store<U64>(value5, 796, load<U64>(value11, 8));
    store<U64>(value5, 788, load<U64>(value11, 0));
    store<U32>(value5, 812, load<U32>(scratch2, 1764));
    word0 = copymemory((value5 + 816u), value15, 148u);
    word0 = owners370(value12);
    value5 = load<U32>(scratch2, 1032);
    if (value3 == value5) {
        word0 = load<U32>(scratch2, 1016) + 16u;
        goto done44;
    }
    if (value5) {
        value3 = value5;
        word0 = load<U32>(value3, 0) + 20u;
    done44:;
        value5 = word0;
        word0 = value3;
        word1 = load<U32>(value5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch2, 1000, 0u);
    freeblock(load<U32>(scratch2, 1008));
    textview{scratch2, 768}.release();
    word0 = owners370(scratch10);
    value3 = load<U32>(scratch2, 72);
    if (input == value3) {
        word0 = load<U32>(scratch2, 56) + 16u;
        goto done48;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done48:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch2, 40, 0u);
    freeblock(load<U32>(scratch2, 48));
    clientmem::popframe(scratch2, 1920);
    scratch2 = frame + 72u;
    scratch1 = clientmem::pushframe(1744);
    store<U8>(scratch1, 48, 0u);
    store<U8>(scratch1, 40, 0u);
    store<U8>(scratch1, 96, 0u);
    store<U8>(scratch1, 88, 0u);
    store<U8>(scratch1, 84, 0u);
    store<U64>(scratch1, 72, 4719772410523796111ull);
    store<U16>(scratch1, 68, 0u);
    store<U8>(scratch1, 100, 0u);
    store<U8>(scratch1, 132, 0u);
    store<U8>(scratch1, 136, 0u);
    store<U8>(scratch1, 144, 0u);
    store<U32>(scratch1, 112, 16777215u);
    store<U16>(scratch1, 116, 0u);
    store<U64>(scratch1, 120, 4719772410523796111ull);
    store<U8>(scratch1, 63, 0u);
    store<U8>(scratch1, 36, 0u);
    store<U8>(scratch1, 32, 0u);
    store<U8>(scratch1, 111, 0u);
    store<U8>(scratch1, 80, 0u);
    store<U32>(scratch1, 64, 16777215u);
    store<U8>(scratch1, 52, 0u);
    store<U8>(scratch1, 128, 0u);
    store<U8>(scratch1, 159, 0u);
    store<U64>(scratch1, 168, 4719772410523796111ull);
    store<U16>(scratch1, 164, 0u);
    store<U32>(scratch1, 160, 16777215u);
    store<U8>(scratch1, 148, 0u);
    store<U32>(scratch1, 176, 443412u);
    owners424((scratch1 + 180u));
    store<U32>(scratch1, 615, 0u);
    store<U32>(scratch1, 612, 0u);
    store<U32>(scratch1, 800, 0u);
    store<U32>(scratch1, 752, 0u);
    store<U64>(scratch1, 744, 0ull);
    store<U32>(scratch1, 696, 0u);
    store<U64>(scratch1, 688, 0ull);
    store<U32>(scratch1, 640, 0u);
    store<U64>(scratch1, 632, 0ull);
    store<U32>(scratch1, 624, 4294967295u);
    store<U8>(scratch1, 621, 0u);
    store<U16>(scratch1, 619, 257u);
    store<U32>(scratch1, 832, 1u);
    store<U8>(scratch1, 824, 0u);
    store<U8>(scratch1, 816, 0u);
    store<U16>(scratch1, 804, 0u);
    store<U32>(scratch1, 176, 4428252u);
    store<U32>(scratch1, 856, 0u);
    value3 = scratch1 + 864u;
    store<U32>(scratch1, 880, value3);
    store<U64>(scratch1, 848, 0ull);
    store<U32>(value3, 0, 4429056u);
    store<U32>(scratch1, 868, 633u);
    store<U32>(scratch1, 12, 633u);
    store<U32>(scratch1, 8, 4429056u);
    store<U64>(scratch1, 840, 4417130516512768000ull);
    store<U32>(scratch1, 24, (scratch1 + 8u));
    store<U8>(scratch1, 904, U32(load<U8>(scratch1, 48)));
    store<U64>(scratch1, 896, load<U64>(scratch1, 40));
    store<U32>(scratch1, 916, load<U32>(scratch1, 60));
    store<U32>(scratch1, 60, 0u);
    store<U64>(scratch1, 888, load<U64>(scratch1, 32));
    store<U64>(scratch1, 908, load<U64>(scratch1, 52));
    store<U64>(scratch1, 52, 0ull);
    store<U64>(scratch1, 928, load<U64>(scratch1, 72));
    store<U64>(scratch1, 920, load<U64>(scratch1, 64));
    store<U8>(scratch1, 952, U32(load<U8>(scratch1, 96)));
    store<U64>(scratch1, 944, load<U64>(scratch1, 88));
    store<U64>(scratch1, 936, load<U64>(scratch1, 80));
    store<U32>(scratch1, 964, load<U32>(scratch1, 108));
    store<U64>(scratch1, 956, load<U64>(scratch1, 100));
    store<U32>(scratch1, 108, 0u);
    store<U64>(scratch1, 100, 0ull);
    store<U64>(scratch1, 976, load<U64>(scratch1, 120));
    store<U64>(scratch1, 968, load<U64>(scratch1, 112));
    store<U8>(scratch1, 1000, U32(load<U8>(scratch1, 144)));
    store<U64>(scratch1, 992, load<U64>(scratch1, 136));
    store<U64>(scratch1, 984, load<U64>(scratch1, 128));
    store<U32>(scratch1, 1012, load<U32>(scratch1, 156));
    store<U64>(scratch1, 1004, load<U64>(scratch1, 148));
    store<U32>(scratch1, 156, 0u);
    store<U64>(scratch1, 148, 0ull);
    store<U64>((scratch1 + 1024u), 0u, load<U64>(scratch1, 168));
    value12 = scratch1 + 1016u;
    store<U64>(value12, 0, load<U64>(scratch1, 160));
    value11 = scratch1 + 176u;
    scratch4 = recordwriters367((scratch1 + 1032u), value11);
    store<U32>(scratch4, 0, 4428252u);
    store<U16>((scratch1 + 1660u), 0u, U32(load<U16>(scratch1, 804)));
    store<U64>((scratch1 + 1672u), 0u, load<U64>(scratch1, 816));
    store<U64>((scratch1 + 1680u), 0u, load<U64>(scratch1, 824));
    store<U32>((scratch1 + 1688u), 0u, load<U32>(scratch1, 832));
    input = load<U32>(scratch1, 848);
    store<U32>(scratch1, 848, 0u);
    store<U32>((scratch1 + 1704u), 0u, input);
    value17 = load<U64>(scratch1, 852);
    store<U64>(scratch1, 852, 0ull);
    store<U64>((scratch1 + 1708u), 0u, value17);
    store<U64>(scratch1, 1664, load<U64>(scratch1, 808));
    store<U64>(scratch1, 1696, load<U64>(scratch1, 840));
    input = scratch1 + 1720u;
    value5 = scratch1 + 1664u;
    scratch10 = load<U32>(scratch1, 880);
    if (!scratch10) {
        store<U32>((scratch1 + 1736u), 0u, 0u);
        goto done50;
    }
    if (value3 == scratch10) {
        store<U32>(scratch1, 1736, input);
        word0 = value3;
        word1 = input;
        word2 = load<U32>(scratch1, 864);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done50;
    }
    store<U32>(scratch1, 880, 0u);
    store<U32>(scratch1, 1736, scratch10);
done50:;
    store<U64>(scratch2, 0, load<U64>(scratch1, 888));
    store<U8>(scratch2, 16, U32(load<U8>(scratch1, 904)));
    store<U64>(scratch2, 8, load<U64>(scratch1, 896));
    store<U32>(scratch2, 28, load<U32>(scratch1, 916));
    store<U64>(scratch2, 20, load<U64>(scratch1, 908));
    store<U64>(scratch1, 908, 0ull);
    store<U32>(scratch1, 916, 0u);
    store<U64>(scratch2, 40, load<U64>(scratch1, 928));
    store<U64>(scratch2, 32, load<U64>(scratch1, 920));
    store<U64>(scratch2, 48, load<U64>(scratch1, 936));
    store<U64>(scratch2, 56, load<U64>(scratch1, 944));
    store<U8>((scratch2 + 64u), 0u, U32(load<U8>(scratch1, 952)));
    store<U32>(scratch2, 76, load<U32>(scratch1, 964));
    store<U64>(scratch2, 68, load<U64>(scratch1, 956));
    store<U64>(scratch1, 956, 0ull);
    store<U32>(scratch1, 964, 0u);
    store<U64>(scratch2, 88, load<U64>(scratch1, 976));
    store<U64>(scratch2, 80, load<U64>(scratch1, 968));
    store<U64>(scratch2, 96, load<U64>(scratch1, 984));
    store<U64>(scratch2, 104, load<U64>(scratch1, 992));
    store<U8>(scratch2, 112, U32(load<U8>(scratch1, 1000)));
    store<U32>(scratch2, 124, load<U32>(scratch1, 1012));
    store<U64>(scratch2, 116, load<U64>(scratch1, 1004));
    store<U64>(scratch1, 1004, 0ull);
    store<U32>(scratch1, 1012, 0u);
    store<U64>(scratch2, 136, load<U64>(value12, 8));
    store<U64>(scratch2, 128, load<U64>(scratch1, 1016));
    store<U32>((recordwriters367((scratch2 + 144u), scratch4)), 0u, 4428252u);
    store<U16>(scratch2, 772, U32(load<U16>(scratch1, 1660)));
    store<U64>(scratch2, 776, load<U64>(value5, 0));
    store<U64>(scratch2, 784, load<U64>(value5, 8));
    store<U64>(scratch2, 792, load<U64>(value5, 16));
    store<U32>(scratch2, 800, load<U32>(value5, 24));
    store<U64>(scratch2, 808, load<U64>(scratch1, 1696));
    store<U32>(scratch2, 816, load<U32>(scratch1, 1704));
    store<U32>(scratch2, 820, load<U32>(scratch1, 1708));
    store<U32>(scratch2, 824, load<U32>(scratch1, 1712));
    store<U32>(scratch1, 1712, 0u);
    store<U64>(scratch1, 1704, 0ull);
    value5 = load<U32>((scratch1 + 1736u), 0u);
    if (!value5) {
        store<U32>(scratch2, 848, 0u);
        goto done53;
    }
    if (input == value5) {
        value5 = scratch2 + 832u;
        store<U32>(scratch2, 848, value5);
        word0 = input;
        word1 = value5;
        word2 = load<U32>(scratch1, 1720);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value5 = load<U32>(scratch1, 1736);
        if (input == value5) {
            word0 = load<U32>(scratch1, 1720) + 16u;
            goto done56;
        }
        if (!value5) goto done53;
        input = value5;
        word0 = load<U32>(input, 0) + 20u;
    done56:;
        value5 = word0;
        word0 = input;
        word1 = load<U32>(value5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done53;
    }
    store<U32>(scratch2, 848, value5);
    store<U32>(scratch1, 1736, 0u);
done53:;
    store<U32>(scratch1, 1704, 0u);
    freeblock(load<U32>(scratch1, 1712));
    word0 = owners370(scratch4);
    textview{scratch1, 1004}.release();
    textview{scratch1, 956}.release();
    textview{scratch1, 908}.release();
    input = load<U32>(scratch1, 880);
    if (value3 == input) {
        word0 = load<U32>(scratch1, 864) + 16u;
        goto done62;
    }
    if (input) {
        value3 = input;
        word0 = load<U32>(value3, 0) + 20u;
    done62:;
        input = word0;
        word0 = value3;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch1, 848, 0u);
    freeblock(load<U32>(scratch1, 856));
    word0 = owners370(value11);
    textview{scratch1, 148}.release();
    textview{scratch1, 100}.release();
    textview{scratch1, 52}.release();
    input = load<U32>(scratch1, 24);
    if (input == (scratch1 + 8u)) {
        input = scratch1 + 8u;
        word0 = load<U32>(scratch1, 8) + 16u;
        goto done68;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done68:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(scratch1, 1744);
    value3 = frame + 928u;
    scratch4 = clientmem::pushframe(1712);
    store<U8>(scratch4, 16, U32(load<U8>(scratch2, 16)));
    store<U64>(scratch4, 8, load<U64>(scratch2, 8));
    store<U64>(scratch4, 0, load<U64>(scratch2, 0));
    store<U32>(scratch4, 28, load<U32>(scratch2, 28));
    store<U64>(scratch4, 20, load<U64>(scratch2, 20));
    store<U32>(scratch2, 28, 0u);
    store<U64>(scratch2, 20, 0ull);
    store<U64>(scratch4, 40, load<U64>(scratch2, 40));
    store<U64>(scratch4, 32, load<U64>(scratch2, 32));
    store<U8>((scratch4 + 64u), 0u, U32(load<U8>((scratch2 + 64u), 0u)));
    store<U64>(scratch4, 56, load<U64>(scratch2, 56));
    store<U64>(scratch4, 48, load<U64>(scratch2, 48));
    store<U64>(scratch4, 68, load<U64>(scratch2, 68));
    store<U32>(scratch4, 76, load<U32>(scratch2, 76));
    store<U64>(scratch2, 68, 0ull);
    store<U32>(scratch2, 76, 0u);
    store<U64>(scratch4, 88, load<U64>(scratch2, 88));
    store<U64>(scratch4, 80, load<U64>(scratch2, 80));
    store<U64>(scratch4, 104, load<U64>(scratch2, 104));
    store<U8>(scratch4, 112, U32(load<U8>(scratch2, 112)));
    store<U64>(scratch4, 96, load<U64>(scratch2, 96));
    store<U64>(scratch4, 116, load<U64>(scratch2, 116));
    store<U32>(scratch4, 124, load<U32>(scratch2, 124));
    store<U32>(scratch2, 124, 0u);
    store<U64>(scratch2, 116, 0ull);
    store<U64>(scratch4, 136, load<U64>(scratch2, 136));
    store<U64>(scratch4, 128, load<U64>(scratch2, 128));
    scratch10 = recordwriters367((scratch4 + 144u), (scratch2 + 144u));
    store<U32>(scratch10, 0, 4428252u);
    store<U16>(scratch4, 772, U32(load<U16>(scratch2, 772)));
    store<U64>(scratch4, 784, load<U64>(scratch2, 784));
    store<U64>(scratch4, 792, load<U64>(scratch2, 792));
    store<U32>(scratch4, 800, load<U32>(scratch2, 800));
    store<U64>(scratch4, 776, load<U64>(scratch2, 776));
    store<U64>(scratch4, 808, load<U64>(scratch2, 808));
    store<U32>(scratch4, 816, load<U32>(scratch2, 816));
    store<U32>(scratch4, 820, load<U32>(scratch2, 820));
    store<U32>(scratch4, 824, load<U32>(scratch2, 824));
    store<U32>(scratch2, 824, 0u);
    store<U64>(scratch2, 816, 0ull);
    input = scratch4 + 832u;
    value5 = load<U32>(scratch2, 848);
    if (!value5) {
        store<U32>(scratch4, 848, 0u);
        goto done70;
    }
    if ((scratch2 + 832u) == value5) {
        store<U32>(scratch4, 848, input);
        word0 = value5;
        word1 = input;
        word2 = load<U32>(value5, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done70;
    }
    store<U32>(scratch4, 848, value5);
    store<U32>(scratch2, 848, 0u);
done70:;
    store<U8>(scratch4, 872, U32(load<U8>(scratch4, 16)));
    store<U64>(scratch4, 864, load<U64>(scratch4, 8));
    store<U64>(scratch4, 856, load<U64>(scratch4, 0));
    store<U32>(scratch4, 884, load<U32>(scratch4, 28));
    store<U64>(scratch4, 876, load<U64>(scratch4, 20));
    store<U64>(scratch4, 20, 0ull);
    store<U32>(scratch4, 28, 0u);
    store<U64>(scratch4, 896, load<U64>(scratch4, 40));
    store<U64>(scratch4, 888, load<U64>(scratch4, 32));
    store<U64>(scratch4, 912, load<U64>(scratch4, 56));
    store<U8>(scratch4, 920, U32(load<U8>(scratch4, 64)));
    store<U64>(scratch4, 904, load<U64>(scratch4, 48));
    store<U32>(scratch4, 932, load<U32>(scratch4, 76));
    store<U64>(scratch4, 924, load<U64>(scratch4, 68));
    store<U64>(scratch4, 68, 0ull);
    store<U32>(scratch4, 76, 0u);
    store<U64>(scratch4, 944, load<U64>(scratch4, 88));
    store<U64>(scratch4, 936, load<U64>(scratch4, 80));
    store<U64>(scratch4, 960, load<U64>(scratch4, 104));
    store<U8>(scratch4, 968, U32(load<U8>(scratch4, 112)));
    store<U64>(scratch4, 952, load<U64>(scratch4, 96));
    store<U32>(scratch4, 980, load<U32>(scratch4, 124));
    store<U64>(scratch4, 972, load<U64>(scratch4, 116));
    store<U64>(scratch4, 116, 0ull);
    store<U32>(scratch4, 124, 0u);
    store<U64>(scratch4, 992, load<U64>(scratch4, 136));
    store<U64>(scratch4, 984, load<U64>(scratch4, 128));
    value12 = recordwriters367((scratch4 + 1000u), scratch10);
    store<U32>(value12, 0, 4428252u);
    store<U16>((scratch4 + 1628u), 0u, U32(load<U16>(scratch4, 772)));
    value5 = load<U32>(scratch4, 800);
    value17 = load<U64>(scratch4, 792);
    value18 = load<U64>(scratch4, 784);
    value19 = load<U64>(scratch4, 776);
    store<U64>((scratch4 + 1676u), 0u, load<U64>(scratch4, 820));
    store<U32>((scratch4 + 1672u), 0u, load<U32>(scratch4, 816));
    store<U64>((scratch4 + 1640u), 0u, value18);
    store<U64>((scratch4 + 1648u), 0u, value17);
    store<U32>((scratch4 + 1656u), 0u, value5);
    store<U64>(scratch4, 820, 0ull);
    store<U32>(scratch4, 816, 0u);
    store<U64>(scratch4, 1664, load<U64>(scratch4, 808));
    store<U64>(scratch4, 1632, value19);
    value5 = scratch4 + 1688u;
    scratch1 = scratch4 + 1632u;
    value11 = load<U32>(scratch4, 848);
    if (!value11) {
        store<U32>((scratch4 + 1704u), 0u, 0u);
        goto done73;
    }
    if (input == value11) {
        store<U32>(scratch4, 1704, value5);
        word0 = input;
        word1 = value5;
        word2 = load<U32>(scratch4, 832);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done73;
    }
    store<U32>(scratch4, 848, 0u);
    store<U32>(scratch4, 1704, value11);
done73:;
    store<U64>(value3, 8, load<U64>(scratch4, 856));
    store<U8>(value3, 24, U32(load<U8>(scratch4, 872)));
    store<U64>(value3, 16, load<U64>(scratch4, 864));
    store<U32>(value3, 36, load<U32>(scratch4, 884));
    store<U64>(value3, 28, load<U64>(scratch4, 876));
    store<U64>(scratch4, 876, 0ull);
    store<U32>(scratch4, 884, 0u);
    store<U64>(value3, 48, load<U64>(scratch4, 896));
    store<U64>(value3, 40, load<U64>(scratch4, 888));
    store<U64>(value3, 56, load<U64>(scratch4, 904));
    store<U64>((value3 + 64u), 0u, load<U64>(scratch4, 912));
    store<U8>(value3, 72, U32(load<U8>(scratch4, 920)));
    store<U32>(value3, 84, load<U32>(scratch4, 932));
    store<U64>(value3, 76, load<U64>(scratch4, 924));
    store<U64>(scratch4, 924, 0ull);
    store<U32>(scratch4, 932, 0u);
    store<U64>(value3, 96, load<U64>(scratch4, 944));
    store<U64>(value3, 88, load<U64>(scratch4, 936));
    store<U64>(value3, 104, load<U64>(scratch4, 952));
    store<U64>(value3, 112, load<U64>(scratch4, 960));
    store<U8>(value3, 120, U32(load<U8>(scratch4, 968)));
    store<U32>(value3, 132, load<U32>(scratch4, 980));
    store<U64>(value3, 124, load<U64>(scratch4, 972));
    store<U64>(scratch4, 972, 0ull);
    store<U32>(scratch4, 980, 0u);
    store<U64>(value3, 144, load<U64>(scratch4, 992));
    store<U64>(value3, 136, load<U64>(scratch4, 984));
    store<U32>((recordwriters367((value3 + 152u), value12)), 0u, 4428252u);
    store<U16>(value3, 780, U32(load<U16>(scratch4, 1628)));
    store<U64>(value3, 784, load<U64>(scratch1, 0));
    store<U64>(value3, 792, load<U64>(scratch1, 8));
    store<U64>(value3, 800, load<U64>(scratch1, 16));
    store<U32>(value3, 808, load<U32>(scratch1, 24));
    store<U64>(value3, 816, load<U64>(scratch4, 1664));
    store<U32>(value3, 824, load<U32>(scratch4, 1672));
    store<U32>(value3, 828, load<U32>(scratch4, 1676));
    store<U32>(value3, 832, load<U32>(scratch4, 1680));
    store<U32>(scratch4, 1680, 0u);
    store<U64>(scratch4, 1672, 0ull);
    scratch1 = load<U32>((scratch4 + 1704u), 0u);
    if (!scratch1) {
        store<U32>(value3, 856, 0u);
        goto done76;
    }
    if (scratch1 == value5) {
        scratch1 = value3 + 840u;
        store<U32>(value3, 856, scratch1);
        word0 = value5;
        word1 = scratch1;
        word2 = load<U32>(scratch4, 1688);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        scratch1 = load<U32>(scratch4, 1704);
        if (value5 == scratch1) {
            word0 = load<U32>(scratch4, 1688) + 16u;
            goto done79;
        }
        if (!scratch1) goto done76;
        value5 = scratch1;
        word0 = load<U32>(value5, 0) + 20u;
    done79:;
        scratch1 = word0;
        word0 = value5;
        word1 = load<U32>(scratch1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done76;
    }
    store<U32>(value3, 856, scratch1);
    store<U32>(scratch4, 1704, 0u);
done76:;
    store<U32>(scratch4, 1672, 0u);
    freeblock(load<U32>(scratch4, 1680));
    word0 = owners370(value12);
    textview{scratch4, 972}.release();
    textview{scratch4, 924}.release();
    textview{scratch4, 876}.release();
    value5 = load<U32>(scratch4, 848);
    if (input == value5) {
        word0 = load<U32>(scratch4, 832) + 16u;
        goto done85;
    }
    if (value5) {
        input = value5;
        word0 = load<U32>(input, 0) + 20u;
    done85:;
        value5 = word0;
        word0 = input;
        word1 = load<U32>(value5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch4, 816, 0u);
    freeblock(load<U32>(scratch4, 824));
    word0 = owners370(scratch10);
    textview{scratch4, 116}.release();
    textview{scratch4, 68}.release();
    textview{scratch4, 20}.release();
    clientmem::popframe(scratch4, 1712);
    input = frame + 4688u;
    value5 = value8;
    store<U16>(input, 32, U32(load<U16>(value5, 32)));
    store<U64>(input, 24, load<U64>(value5, 24));
    store<U64>(input, 16, load<U64>(value5, 16));
    value17 = load<U64>(value5, 40);
    store<U32>(input, 56, 0u);
    store<U64>(input, 48, 0ull);
    store<U64>(input, 40, value17);
    store<U32>(input, 48, load<U32>(value5, 48));
    store<U32>(input, 52, load<U32>(value5, 52));
    store<U32>(input, 56, load<U32>(value5, 56));
    store<U32>(value5, 56, 0u);
    store<U64>(value5, 48, 0ull);
    scratch1 = load<U32>(value5, 80);
    if (!scratch1) {
        store<U32>(input, 80, 0u);
        goto done90;
    }
    if ((value5 + 64u) == scratch1) {
        scratch1 = input + 64u;
        store<U32>(input, 80, scratch1);
        value8 = load<U32>(value5, 80);
        word0 = value8;
        word1 = scratch1;
        word2 = load<U32>(value8, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done90;
    }
    store<U32>(input, 80, scratch1);
    store<U32>(value5, 80, 0u);
done90:;
    store<U8>(input, 88, U32(load<U8>(value5, 88)));
    store<U32>(input, 104, load<U32>(value5, 104));
    store<U32>((recordwriters367((input + 112u), (value5 + 112u))), 0u, 4428252u);
    store<U16>(input, 740, U32(load<U16>(value5, 740)));
    store<U32>(input, 747, load<U32>(value5, 747));
    store<U32>(input, 744, load<U32>(value5, 744));
    store<U8>(input, 772, U32(load<U8>(value5, 772)));
    store<U64>(input, 764, load<U64>(value5, 764));
    store<U64>(input, 756, load<U64>(value5, 756));
    store<U32>(input, 784, load<U32>(value5, 784));
    store<U64>(input, 776, load<U64>(value5, 776));
    store<U64>(value5, 776, 0ull);
    store<U32>(value5, 784, 0u);
    store<U64>(input, 788, load<U64>(value5, 788));
    store<U64>(input, 796, load<U64>(value5, 796));
    store<U32>(input, 812, load<U32>(value5, 812));
    word0 = copymemory((input + 816u), (value5 + 816u), 148u);
    store<U8>(input, 992, U32(load<U8>(value3, 24)));
    store<U64>(input, 984, load<U64>(value3, 16));
    store<U64>(input, 976, load<U64>(value3, 8));
    store<U32>(input, 1004, load<U32>(value3, 36));
    store<U64>(input, 996, load<U64>(value3, 28));
    store<U32>(value3, 36, 0u);
    store<U64>(value3, 28, 0ull);
    store<U64>(input, 1016, load<U64>(value3, 48));
    store<U64>(input, 1008, load<U64>(value3, 40));
    store<U8>((input + 1040u), 0u, U32(load<U8>(value3, 72)));
    store<U64>((input + 1032u), 0u, (load<U64>((value3 + 64u), 0u)));
    store<U64>(input, 1024, load<U64>(value3, 56));
    store<U64>(input, 1044, load<U64>(value3, 76));
    store<U32>((input + 1052u), 0u, load<U32>(value3, 84));
    store<U64>(value3, 76, 0ull);
    store<U32>(value3, 84, 0u);
    store<U64>((input + 1064u), 0u, load<U64>(value3, 96));
    store<U64>(input, 1056, load<U64>(value3, 88));
    store<U64>(input, 1072, load<U64>(value3, 104));
    store<U64>((input + 1080u), 0u, load<U64>(value3, 112));
    store<U8>((input + 1088u), 0u, U32(load<U8>(value3, 120)));
    store<U64>(input, 1092, load<U64>(value3, 124));
    store<U32>((input + 1100u), 0u, load<U32>(value3, 132));
    store<U32>(value3, 132, 0u);
    store<U64>(value3, 124, 0ull);
    store<U64>((input + 1112u), 0u, load<U64>(value3, 144));
    store<U64>(input, 1104, load<U64>(value3, 136));
    store<U32>((recordwriters367((input + 1120u), (value3 + 152u))), 0u, 4428252u);
    store<U16>(input, 1748, U32(load<U16>(value3, 780)));
    store<U64>(input, 1752, load<U64>(value3, 784));
    store<U64>((input + 1760u), 0u, load<U64>(value3, 792));
    store<U64>((input + 1768u), 0u, load<U64>(value3, 800));
    store<U32>((input + 1776u), 0u, load<U32>(value3, 808));
    value17 = load<U64>(value3, 816);
    store<U32>(input, 1800, 0u);
    store<U64>(input, 1792, 0ull);
    store<U64>(input, 1784, value17);
    store<U32>(input, 1792, load<U32>(value3, 824));
    store<U32>(input, 1796, load<U32>(value3, 828));
    store<U32>(input, 1800, load<U32>(value3, 832));
    store<U32>(value3, 832, 0u);
    store<U64>(value3, 824, 0ull);
    scratch1 = load<U32>(value3, 856);
    if (!scratch1) {
        store<U32>(input, 1824, 0u);
        goto done93;
    }
    if ((value3 + 840u) == scratch1) {
        scratch1 = input + 1808u;
        store<U32>(input, 1824, scratch1);
        value8 = load<U32>(value3, 856);
        word0 = value8;
        word1 = scratch1;
        word2 = load<U32>(value8, 0);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done93;
    }
    store<U32>(input, 1824, scratch1);
    store<U32>(value3, 856, 0u);
done93:;
    store<U8>(input, 1944, 0u);
    store<U8>(input, 1840, 0u);
    store<U32>(input, 1836, 1u);
    if (!load<U8>(5215200u, 0)) {
        word0 = fillmemory(5214440u, 0u, 760u);
        store<U64>(5214480u, 0, 4719772410523796111ull);
        store<U32>(5214472u, 0, 16777215u);
        store<U32>(5214536u, 0, 443412u);
        store<U64>(5214528u, 0, 4719772410523796111ull);
        store<U32>(5214520u, 0, 16777215u);
        store<U8>(5214471u, 0, 0u);
        store<U8>(5214456u, 0, 0u);
        store<U8>(5214448u, 0, 0u);
        store<U8>(5214444u, 0, 0u);
        store<U8>(5214440u, 0, 0u);
        store<U8>(5214519u, 0, 0u);
        store<U8>(5214504u, 0, 0u);
        store<U8>(5214496u, 0, 0u);
        store<U8>(5214492u, 0, 0u);
        store<U8>(5214488u, 0, 0u);
        store<U16>(5214476u, 0, 0u);
        store<U8>(5214460u, 0, 0u);
        store<U8>(5214508u, 0, 0u);
        store<U16>(5214524u, 0, 0u);
        owners424(5214540u);
        store<U64>(5215104u, 0, 0ull);
        store<U64>(5215048u, 0, 0ull);
        store<U64>(5214992u, 0, 0ull);
        store<U32>(5214984u, 0, 4294967295u);
        store<U16>(5214979u, 0, 257u);
        store<U32>(5214536u, 0, 4428252u);
        store<U32>(5214975u, 0, 0u);
        store<U32>(5214972u, 0, 0u);
        store<U32>(5215160u, 0, 0u);
        store<U32>(5215112u, 0, 0u);
        store<U32>(5215056u, 0, 0u);
        store<U32>(5215000u, 0, 0u);
        store<U8>(5214981u, 0, 0u);
        store<U8>(5215192u, 0, 0u);
        store<U8>(5215184u, 0, 0u);
        store<U8>(5215176u, 0, 0u);
        store<U8>(5215168u, 0, 0u);
        store<U16>(5215164u, 0, 0u);
        store<U8>(5215200u, 0, 1u);
    }
    scratch4 = input;
    value12 = indirect1227((frame + 6640u), scratch4);
    store<U8>(value12, 2112, 0u);
    store<U8>(value12, 1968, 0u);
    store<U32>(value12, 1964, 1u);
    store<U32>(value12, 1956, 5214440u);
    word0 = frame + 32u;
    if (load<U8>(6259512u, 0)) {
        word1 = load<U32>(6259508u, 0);
        goto done97;
    }
    input = localization399(94489654755ull);
    store<U8>(6259512u, 0, 1u);
    store<U32>(6259508u, 0, input);
    word1 = input;
done97:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U32>(frame, 52, 0u);
    store<U16>(frame, 27, 258u);
    store<U32>(frame, 23, 0u);
    store<U8>(frame, 22, 255u);
    store<U16>(frame, 20, 65535u);
    store<U32>(frame, 16, 1098907648u);
    store<U64>(frame, 44, 0ull);
    store<U8>(frame, 40, 0u);
    value17 = load<U64>(frame, 32);
    store<U64>(frame, 8, value17);
    store<U64>(frame, 11112, value17);
    value14 = frame + 40u;
    indirect528((frame + 8u), value14, (frame + 16u));
    value17 = load<U64>(frame, 48);
    store<U64>(frame, 48, 0ull);
    store<U64>((frame + 64u), 0u, value17);
    store<U8>(frame, 56, U32(load<U8>(frame, 40)));
    input = load<U32>(frame, 44);
    store<U32>(frame, 44, 0u);
    store<U32>(frame, 60, input);
    input = frame + 8760u;
    word0 = indirect1227((input + 8u), value12);
    store<U8>(input, 1960, U32(load<U8>(value12, 1952)));
    store<U32>(input, 1964, load<U32>(value12, 1956));
    store<U32>(input, 1972, load<U32>(value12, 1964));
    word0 = copymemory((input + 1976u), (value12 + 1968u), 148u);
    value15 = frame + 56u;
    scratch1 = value15;
    value8 = U32(load<U8>(scratch1, 0));
    store<U32>(input, 2144, 0u);
    store<U64>(input, 2136, 0ull);
    store<U8>(input, 2132, value8);
    store<U32>(input, 2136, load<U32>(scratch1, 4));
    store<U32>(input, 2140, load<U32>(scratch1, 8));
    store<U32>(input, 2144, load<U32>(scratch1, 12));
    store<U32>(scratch1, 12, 0u);
    store<U64>(scratch1, 4, 0ull);
    store<U8>(input, 2344, 0u);
    store<U8>(input, 2160, 0u);
    store<U32>(input, 2156, 1u);
    framebase = clientmem::pushframe(2352);
    value8 = input;
    store<U8>(framebase, 0, U32(load<U8>(value8, 0)));
    input = indirect1227((framebase + 8u), (input + 8u));
    store<U8>(framebase, 1960, U32(load<U8>(value8, 1960)));
    store<U32>(framebase, 1964, load<U32>(value8, 1964));
    store<U32>(framebase, 1972, load<U32>(value8, 1972));
    copydest = copymemory((framebase + 1976u), (value8 + 1976u), 148u);
    store<U8>(framebase, 2128, U32(load<U8>(value8, 2128)));
    store<U8>(framebase, 2132, U32(load<U8>(value8, 2132)));
    store<U32>(framebase, 2136, load<U32>(value8, 2136));
    store<U32>(framebase, 2140, load<U32>(value8, 2140));
    store<U32>(framebase, 2144, load<U32>(value8, 2144));
    store<U32>(value8, 2144, 0u);
    store<U64>(value8, 2136, 0ull);
    store<U32>(framebase, 2156, load<U32>(value8, 2156));
    copydest2 = copymemory((framebase + 2160u), (value8 + 2160u), 188u);
    store<U32>(5215256u, 0, 4429176u);
    store<U8>(5215264u, 0, U32(load<U8>(framebase, 0)));
    word0 = indirect1227(5215272u, input);
    store<U8>(5217224u, 0, U32(load<U8>(framebase, 1960)));
    store<U32>(5217228u, 0, load<U32>(framebase, 1964));
    store<U32>(5217236u, 0, load<U32>(framebase, 1972));
    word0 = copymemory(5217240u, copydest, 148u);
    store<U8>(5217392u, 0, U32(load<U8>(framebase, 2128)));
    store<U8>(5217396u, 0, U32(load<U8>(framebase, 2132)));
    store<U32>(5217400u, 0, load<U32>(framebase, 2136));
    store<U64>(5217404u, 0, load<U64>(framebase, 2140));
    store<U32>(5217420u, 0, load<U32>(framebase, 2156));
    store<U64>(framebase, 2140, 0ull);
    word0 = copymemory(5217424u, copydest2, 188u);
    store<U32>(framebase, 2136, 0u);
    indirect894(input);
    clientmem::popframe(framebase, 2352);
    framebase2 = clientmem::pushframe(16);
    value11 = load<U32>(value8, 2144);
    input = load<U32>(value8, 2136);
    if (input) {
        value16 = value11 + (input << 5);
        value17 = load<U64>(4429136u, 0);
        do {
            scratch1 = load<U32>(value11, 8);
            value13 = load<U32>(value11, 0);
            if (value13) {
                input = scratch1;
                if (value13 & 1u) {
                    input = load<U8>(scratch1, 52);
                    if (input != 255u) {
                        store<U64>(framebase2, 8, value17);
                        word0 = framebase2;
                        word1 = scratch1 + 4u;
                        word2 = load<U32>(((framebase2 + 8u) + (input << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(scratch1, 52, 255u);
                    input = scratch1 + 56u;
                }
                if ((value13 - 1u) & 536870911u) {
                    scratch1 = scratch1 + (value13 * 56u);
                    do {
                        value13 = load<U8>(input, 52);
                        if (value13 != 255u) {
                            store<U64>(framebase2, 8, value17);
                            word0 = framebase2;
                            word1 = input + 4u;
                            word2 = load<U32>(((framebase2 + 8u) + (value13 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 52, 255u);
                        value13 = load<U8>(input, 108);
                        if (value13 != 255u) {
                            store<U64>(framebase2, 8, value17);
                            word0 = framebase2;
                            word1 = input + 60u;
                            word2 = load<U32>(((framebase2 + 8u) + (value13 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(input, 108, 255u);
                        input = input + 112u;
                        word0 = input;
                    } while (word0 != scratch1);
                }
                scratch1 = load<U32>(value11, 8);
            }
            store<U32>(value11, 0, 0u);
            freeblock(scratch1);
            value11 = value11 + 32u;
            word0 = value11;
        } while (word0 != value16);
        value11 = load<U32>(value8, 2144);
    }
    store<U32>(value8, 2136, 0u);
    freeblock(value11);
    indirect894((value8 + 8u));
    clientmem::popframe(framebase2, 16);
    indirect595(value15);
    indirect595(value14);
    indirect894(value12);
    indirect894(scratch4);
    scratch1 = load<U32>(value3, 856);
    word0 = scratch1;
    input = value3 + 840u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done109;
    }
    if (scratch1) {
        input = scratch1;
        word0 = load<U32>(input, 0) + 20u;
    done109:;
        scratch1 = word0;
        word0 = input;
        word1 = load<U32>(scratch1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(value3, 824, 0u);
    freeblock(load<U32>(value3, 832));
    word0 = owners370((value3 + 152u));
    textview{value3, 124}.release();
    textview{value3, 76}.release();
    textview{value3, 28}.release();
    value3 = load<U32>(scratch2, 848);
    word0 = value3;
    input = scratch2 + 832u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done115;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done115:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(scratch2, 816, 0u);
    freeblock(load<U32>(scratch2, 824));
    word0 = owners370((scratch2 + 144u));
    textview{scratch2, 116}.release();
    textview{scratch2, 68}.release();
    textview{scratch2, 20}.release();
    textview{value5, 776}.release();
    word0 = owners370((value5 + 112u));
    value3 = load<U32>(value5, 80);
    word0 = value3;
    input = value5 + 64u;
    if (word0 == input) {
        word0 = load<U32>(input, 0) + 16u;
        goto done122;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done122:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(value5, 48, 0u);
    freeblock(load<U32>(value5, 56));
    textview{value7, 768}.release();
    word0 = owners370((value7 + 104u));
    input = load<U32>(value7, 72);
    word0 = input;
    value3 = value7 + 56u;
    if (word0 == value3) {
        word0 = load<U32>(value3, 0) + 16u;
        goto done126;
    }
    if (input) {
        value3 = input;
        word0 = load<U32>(value3, 0) + 20u;
    done126:;
        input = word0;
        word0 = value3;
        word1 = load<U32>(input, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(value7, 40, 0u);
    freeblock(load<U32>(value7, 48));
    owners607(value9);
    value3 = load<U32>((frame + 2752u), 0u);
    word0 = value3;
    input = frame + 2736u;
    if (word0 == input) {
        word0 = load<U32>(frame, 2736) + 16u;
        goto done129;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done129:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((frame + 2720u), 0u, 0u);
    freeblock((load<U32>((frame + 2728u), 0u)));
    value3 = load<U32>((frame + 2672u), 0u);
    word0 = value3;
    input = frame + 2656u;
    if (word0 == input) {
        word0 = load<U32>(frame, 2656) + 16u;
        goto done132;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done132:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((frame + 2640u), 0u, 0u);
    freeblock((load<U32>((frame + 2648u), 0u)));
    value3 = load<U32>((frame + 2600u), 0u);
    word0 = value3;
    input = frame + 2584u;
    if (word0 == input) {
        word0 = load<U32>(frame, 2584) + 16u;
        goto done135;
    }
    if (value3) {
        input = value3;
        word0 = load<U32>(input, 0) + 20u;
    done135:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>((frame + 2568u), 0u, 0u);
    freeblock((load<U32>((frame + 2576u), 0u)));
    input = load<U32>(frame, 2528);
    if (input == (frame + 2512u)) {
        input = frame + 2512u;
        word0 = load<U32>(frame, 2512) + 16u;
        goto done138;
    }
    if (input) {
        word0 = load<U32>(input, 0) + 20u;
    done138:;
        value3 = word0;
        word0 = input;
        word1 = load<U32>(value3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U8>(5217616u, 0, 1u);
branch6:;
    clientmem::popframe(frame, 11120);
    return 5215256u;
}

// 原函式 5208
void localization5208(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485364u, 0)) & 1u) {
        value2 = load<U32>(6485360u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 85899741852ull);
    word0 = 6485360u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 395932u);
        store<U32>(arg2, 0, 20u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485364u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5230
void localization5230(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485380u, 0)) & 1u) {
        value2 = load<U32>(6485376u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 77309807220ull);
    word0 = 6485376u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 395892u);
        store<U32>(arg2, 0, 18u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485380u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5265
void localization5265(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485388u, 0)) & 1u) {
        value2 = load<U32>(6485384u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 98784643676ull);
    word0 = 6485384u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 395868u);
        store<U32>(arg2, 0, 23u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485388u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5269
void localization5269(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6563088u, 0)) & 1u) {
        value2 = load<U32>(6563084u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 124554425660ull);
    word0 = 6563084u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 374076u);
        store<U32>(arg2, 0, 29u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563088u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5273
void localization5273(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6563096u, 0)) & 1u) {
        value2 = load<U32>(6563092u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 103079589240ull);
    word0 = 6563092u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 374136u);
        store<U32>(arg2, 0, 24u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563096u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5302
void localization5302(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485404u, 0)) & 1u) {
        value2 = load<U32>(6485400u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 85899741831ull);
    word0 = 6485400u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 395911u);
        store<U32>(arg2, 0, 20u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485404u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 5306
U32 localization5306(U32 input) {
    U32 frame = 0, scratch2 = 0, value3 = 0, scratch4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 framebase;
    U32 copydest3;
    U32 framebase2;
    U32 framebase3;
    U32 framebase4;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value28 = 0, value29 = 0, word0;
    U32 copydest2;
    U32 word1, word2;
    U64 value30 = 0, value31 = 0, value32 = 0;
    input = stackptr - 4176u;
    stackptr = input;
    if (!load<U8>(5704640u, 0)) {
        if (!load<U8>(5704632u, 0)) {
            recordwriters1530();
            store<U8>(5704632u, 0, 1u);
        }
        store<U8>(5704640u, 0, 1u);
        store<U32>(5704636u, 0, 5704536u);
    }
    if (!load<U8>(5704642u, 0)) {
        store<U8>(5704642u, 0, 1u);
    }
    if (!load<U8>(5704720u, 0)) {
        store<U64>(5704708u, 0, 0ull);
        store<U32>(5704664u, 0, 1u);
        store<U64>(5704656u, 0, 4294967296ull);
        store<U32>(5704652u, 0, 4521472u);
        store<U32>(5704648u, 0, 4521472u);
        store<U8>(5704644u, 0, 7u);
        store<U32>(5704716u, 0, 0u);
        store<U8>(5704704u, 0, 0u);
        store<U8>(5704668u, 0, 0u);
        store<U8>(5704720u, 0, 1u);
    }
    if (!load<U8>(5706936u, 0)) {
        store<U64>((input + 2064u), 0u, 4575657224621260800ull);
        store<U64>((input + 2056u), 0u, 13799029259353718784ull);
        store<U64>((input + 2048u), 0u, 1090519040ull);
        store<U8>((input + 2044u), 0u, 0u);
        store<U32>(input, 2040, 1u);
        store<U8>(input, 2036, 0u);
        store<U8>(input, 1988, 0u);
        store<U64>(input, 1980, 24501259415322624ull);
        word0 = recordwriters644((input + 2072u));
        frame = clientmem::pushframe(4400);
        value7 = input + 1976u;
        scratch2 = value7;
        store<U32>(frame, 8, load<U32>(scratch2, 8));
        store<U64>(frame, 0, load<U64>(scratch2, 0));
        store<U64>(frame, 20, load<U64>(scratch2, 20));
        store<U64>(frame, 28, load<U64>(scratch2, 28));
        store<U64>(frame, 36, load<U64>(scratch2, 36));
        store<U64>(frame, 44, load<U64>(scratch2, 44));
        store<U64>(frame, 52, load<U64>(scratch2, 52));
        store<U32>(frame, 60, load<U32>(scratch2, 60));
        store<U64>(frame, 12, load<U64>(scratch2, 12));
        store<U64>(frame, 72, load<U64>(scratch2, 72));
        store<U64>(frame, 80, load<U64>(scratch2, 80));
        store<U64>(frame, 88, load<U64>(scratch2, 88));
        store<U64>(frame, 64, load<U64>(scratch2, 64));
        value3 = recordwriters367((frame + 96u), (scratch2 + 96u));
        store<U32>(value3, 0, 4428312u);
        copydest = copymemory((frame + 724u), (scratch2 + 724u), 149u);
        value6 = recordwriters367((frame + 880u), (scratch2 + 880u));
        store<U32>(value6, 0, 4428252u);
        value5 = frame + 1508u;
        store<U16>(value5, 0, U32(load<U16>((scratch2 + 1508u), 0u)));
        value9 = frame + 1512u;
        store<U64>(value9, 0, (load<U64>((scratch2 + 1512u), 0u)));
        value10 = frame + 1520u;
        store<U64>(value10, 0, (load<U64>((scratch2 + 1520u), 0u)));
        value11 = frame + 1528u;
        store<U64>(value11, 0, (load<U64>((scratch2 + 1528u), 0u)));
        value8 = recordwriters367((frame + 1536u), (scratch2 + 1536u));
        store<U32>(value8, 0, 4428252u);
        value12 = frame + 2164u;
        store<U16>(value12, 0, U32(load<U16>((scratch2 + 2164u), 0u)));
        value13 = frame + 2168u;
        store<U64>(value13, 0, (load<U64>((scratch2 + 2168u), 0u)));
        value14 = frame + 2176u;
        store<U64>(value14, 0, (load<U64>((scratch2 + 2176u), 0u)));
        value15 = frame + 2184u;
        store<U64>(value15, 0, (load<U64>((scratch2 + 2184u), 0u)));
        value16 = frame + 2192u;
        store<U8>(value16, 0, U32(load<U8>((scratch2 + 2192u), 0u)));
        value17 = frame + 2208u;
        store<U32>(value17, 0, load<U32>(frame, 8));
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
        store<U64>(frame, 2200, load<U64>(frame, 0));
        store<U64>(frame, 2212, load<U64>(frame, 12));
        value24 = frame + 2288u;
        store<U64>(value24, 0, load<U64>(frame, 88));
        value25 = frame + 2280u;
        store<U64>(value25, 0, load<U64>(frame, 80));
        value26 = frame + 2272u;
        store<U64>(value26, 0, load<U64>(frame, 72));
        store<U64>(frame, 2264, load<U64>(frame, 64));
        scratch2 = recordwriters367((frame + 2296u), value3);
        store<U32>(scratch2, 0, 4428312u);
        copydest2 = copymemory((frame + 2924u), copydest, 149u);
        scratch4 = recordwriters367((frame + 3080u), value6);
        store<U32>(scratch4, 0, 4428252u);
        value28 = frame + 3708u;
        store<U16>(value28, 0, U32(load<U16>(value5, 0)));
        value29 = frame + 3712u;
        store<U64>(value29, 0, load<U64>(value9, 0));
        value9 = frame + 3720u;
        store<U64>(value9, 0, load<U64>(value10, 0));
        value10 = frame + 3728u;
        store<U64>(value10, 0, load<U64>(value11, 0));
        value5 = recordwriters367((frame + 3736u), value8);
        store<U32>(value5, 0, 4428252u);
        value11 = frame + 4364u;
        store<U16>(value11, 0, U32(load<U16>(value12, 0)));
        value12 = frame + 4368u;
        store<U64>(value12, 0, load<U64>(value13, 0));
        value13 = frame + 4376u;
        store<U64>(value13, 0, load<U64>(value14, 0));
        value14 = frame + 4384u;
        store<U64>(value14, 0, load<U64>(value15, 0));
        value15 = frame + 4392u;
        store<U8>(value15, 0, U32(load<U8>(value16, 0)));
        store<U64>(5704736u, 0, load<U64>(frame, 2200));
        store<U32>(5704744u, 0, load<U32>(value17, 0));
        store<U64>(5704748u, 0, load<U64>(frame, 2212));
        store<U64>(5704756u, 0, load<U64>(value18, 0));
        store<U64>(5704764u, 0, load<U64>(value19, 0));
        store<U64>(5704772u, 0, load<U64>(value20, 0));
        store<U64>(5704780u, 0, load<U64>(value21, 0));
        store<U64>(5704788u, 0, load<U64>(value22, 0));
        store<U32>(5704796u, 0, load<U32>(value23, 0));
        store<U64>(5704824u, 0, load<U64>(value24, 0));
        store<U64>(5704816u, 0, load<U64>(value25, 0));
        store<U64>(5704808u, 0, load<U64>(value26, 0));
        store<U64>(5704800u, 0, load<U64>(frame, 2264));
        word0 = recordwriters367(5704832u, scratch2);
        store<U32>(5704832u, 0, 4428312u);
        word0 = copymemory(5705460u, copydest2, 149u);
        word0 = recordwriters367(5705616u, scratch4);
        store<U32>(5705616u, 0, 4428252u);
        store<U16>(5706244u, 0, U32(load<U16>(value28, 0)));
        store<U64>(5706248u, 0, load<U64>(value29, 0));
        store<U64>(5706256u, 0, load<U64>(value9, 0));
        store<U64>(5706264u, 0, load<U64>(value10, 0));
        word0 = recordwriters367(5706272u, value5);
        store<U32>(5706272u, 0, 4428252u);
        store<U16>(5706900u, 0, U32(load<U16>(value11, 0)));
        store<U64>(5706904u, 0, load<U64>(value12, 0));
        store<U64>(5706912u, 0, load<U64>(value13, 0));
        store<U64>(5706920u, 0, load<U64>(value14, 0));
        store<U8>(5706928u, 0, U32(load<U8>(value15, 0)));
        store<U32>(scratch2, 0, 4428312u);
        word0 = owners370(value5);
        word0 = owners370(scratch4);
        word0 = owners370(scratch2);
        store<U32>(value3, 0, 4428312u);
        word0 = owners370(value8);
        word0 = owners370(value6);
        word0 = owners370(value3);
        clientmem::popframe(frame, 4400);
        recordwriters1232(value7);
        store<U8>(5706936u, 0, 1u);
    }
    if (!(!load<U8>(5707532u, 0))) goto branch7;
    store<U8>(input, 38, 221u);
    store<U8>(input, 34, 0u);
    store<U16>(input, 456, 56797u);
    store<U8>(input, 458, 221u);
    store<U16>(input, 448, 0u);
    store<U8>(input, 450, 0u);
    store<U16>(input, 36, 56797u);
    store<U16>(input, 32, 0u);
    value8 = browserhooks402((input + 464u), 4601969u, 0u, 14.0f, (input + 36u), 0.11999999731779099f, (input + 32u));
    store<U8>(input, 552, U32(load<U8>(value8, 16)));
    store<U64>(input, 544, load<U64>(value8, 8));
    store<U64>(input, 536, load<U64>(value8, 0));
    scratch2 = load<U32>(value8, 20);
    store<U32>(input, 531, load<U32>(value8, 27));
    store<U32>(input, 528, load<U32>(value8, 24));
    store<U64>(value8, 20, 0ull);
    value3 = U32(load<U8>(value8, 31));
    store<U32>(value8, 28, 0u);
    store<U64>(input, 520, load<U64>(value8, 40));
    store<U64>(input, 512, load<U64>(value8, 32));
    word0 = input + 224u;
    if (load<U8>(6377576u, 0)) {
        word1 = load<U32>(6377572u, 0);
        goto done8;
    }
    frame = localization399(115964490902ull);
    store<U8>(6377576u, 0, 1u);
    store<U32>(6377572u, 0, frame);
    word1 = frame;
done8:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U32>(input, 244, 0u);
    store<U16>(input, 219, 258u);
    store<U32>(input, 215, 0u);
    store<U8>(input, 214, 255u);
    store<U16>(input, 212, 65535u);
    store<U32>(input, 208, 1098907648u);
    store<U64>(input, 236, 0ull);
    store<U8>(input, 232, 0u);
    value30 = load<U64>(input, 224);
    store<U64>(input, 24, value30);
    store<U64>(input, 968, value30);
    indirect528((input + 24u), (input + 232u), (input + 208u));
    store<U32>(input, 260, 0u);
    value5 = load<U32>(input, 244);
    store<U32>(input, 244, 0u);
    store<U8>(input, 22, 51u);
    store<U8>(input, 18, 0u);
    store<U64>(input, 252, 0ull);
    frame = load<U8>(input, 232);
    store<U8>(input, 248, frame);
    value30 = load<U64>(input, 236);
    store<U64>(input, 236, 0ull);
    store<U8>(input, 268, frame);
    store<U16>(input, 136, 13311u);
    store<U8>(input, 138, 51u);
    store<U16>(input, 128, 0u);
    store<U8>(input, 130, 0u);
    store<U16>(input, 20, 13311u);
    store<U16>(input, 16, 0u);
    value6 = browserhooks402((input + 144u), 4601969u, 0u, 16.0f, (input + 20u), 0.11999999731779099f, (input + 16u));
    scratch4 = load<U32>(value6, 20);
    store<U32>(input, 195, load<U32>(value6, 27));
    store<U32>(input, 192, load<U32>(value6, 24));
    store<U64>(value6, 20, 0ull);
    value7 = U32(load<U8>(value6, 31));
    store<U32>(value6, 28, 0u);
    store<U32>(input, 280, 0u);
    store<U64>(input, 272, 0ull);
    store<U8>(input, 292, frame);
    value9 = load<U32>(input, 192);
    value10 = load<U32>(input, 195);
    store<U32>(input, 195, 0u);
    store<U32>(input, 203, value10);
    store<U32>(input, 200, value9);
    store<U32>(input, 192, 0u);
    store<U8>(input, 328, U32(load<U8>(value6, 16)));
    store<U64>(input, 320, load<U64>(value6, 8));
    value31 = load<U64>(value6, 0);
    store<U32>(input, 339, load<U32>(input, 203));
    store<U64>(input, 312, value31);
    store<U8>(input, 343, value7);
    store<U32>(input, 332, scratch4);
    store<U32>(input, 336, load<U32>(input, 200));
    store<U32>(input, 203, 0u);
    store<U32>(input, 200, 0u);
    store<U64>(input, 352, load<U64>(value6, 40));
    value31 = load<U64>(value6, 32);
    store<U32>(input, 560, 5704641u);
    store<U8>(input, 372, 0u);
    store<U8>(input, 444, 0u);
    store<U64>(input, 364, 4294967297ull);
    store<U64>(input, 344, value31);
    store<U64>(input, 572, load<U64>(input, 544));
    store<U8>(input, 580, U32(load<U8>(input, 552)));
    store<U32>(input, 584, scratch2);
    store<U64>(input, 564, load<U64>(input, 536));
    store<U32>(input, 591, load<U32>(input, 531));
    store<U32>(input, 588, load<U32>(input, 528));
    store<U32>(input, 531, 0u);
    store<U32>(input, 528, 0u);
    store<U8>(input, 595, value3);
    store<U64>(input, 604, load<U64>(input, 520));
    store<U64>(input, 596, load<U64>(input, 512));
    store<U8>(input, 620, frame);
    store<U32>(input, 304, 0u);
    store<U64>(input, 296, 0ull);
    store<U8>(input, 656, U32(load<U8>(value6, 16)));
    store<U64>(input, 648, load<U64>(value6, 8));
    store<U64>(input, 640, load<U64>(value6, 0));
    store<U32>(input, 668, load<U32>(input, 340));
    store<U64>(input, 660, load<U64>(input, 332));
    store<U32>(input, 340, 0u);
    store<U64>(input, 332, 0ull);
    store<U64>(input, 680, load<U64>(value6, 40));
    store<U64>(input, 672, load<U64>(value6, 32));
    store<U64>(input, 692, 4294967297ull);
    scratch4 = input + 372u;
    word0 = copymemory((input + 700u), scratch4, 76u);
    store<U64>(input, 976, load<U64>(input, 536));
    store<U64>(input, 984, load<U64>(input, 544));
    store<U8>(input, 992, U32(load<U8>(input, 552)));
    store<U64>(input, 996, load<U64>(input, 584));
    scratch2 = load<U32>(input, 592);
    store<U32>(input, 592, 0u);
    store<U32>(input, 1004, scratch2);
    store<U64>(input, 1008, load<U64>(input, 512));
    store<U64>(input, 1016, load<U64>(input, 520));
    store<U8>(input, 964, 0u);
    store<U8>(input, 780, 0u);
    store<U32>(input, 776, 1u);
    store<U32>(input, 972, 5704641u);
    store<U64>(input, 584, 0ull);
    store<U8>((input + 1032u), 0u, frame);
    value7 = load<U8>(input, 612);
    store<U8>((input + 1024u), 0u, value7);
    store<U32>(input, 632, 0u);
    store<U64>(input, 624, 0ull);
    value9 = input + 1068u;
    store<U8>(value9, 0, U32(load<U8>(value6, 16)));
    value10 = input + 1060u;
    store<U64>(value10, 0, load<U64>(value6, 8));
    value11 = input + 1052u;
    store<U64>(value11, 0, load<U64>(value6, 0));
    value3 = load<U32>(input, 668);
    store<U32>(input, 668, 0u);
    scratch2 = input + 1080u;
    store<U32>(scratch2, 0, value3);
    value3 = input + 1072u;
    store<U64>(value3, 0, load<U64>(input, 660));
    store<U64>(input, 660, 0ull);
    value31 = load<U64>(value6, 40);
    value32 = load<U64>(value6, 32);
    store<U64>((input + 1104u), 0u, 4294967297ull);
    value12 = input + 1084u;
    store<U64>(value12, 0, value32);
    value13 = input + 1092u;
    store<U64>(value13, 0, value31);
    value14 = copymemory((input + 1112u), scratch4, 76u);
    store<U32>((input + 1188u), 0u, 1u);
    value15 = copymemory((input + 1192u), (input + 780u), 188u);
    word0 = input + 56u;
    if (load<U8>(6377584u, 0)) {
        word1 = load<U32>(6377580u, 0);
        goto done10;
    }
    scratch4 = localization399(98784621022ull);
    store<U8>(6377584u, 0, 1u);
    store<U32>(6377580u, 0, scratch4);
    word1 = scratch4;
done10:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U8>(input, 14, 102u);
    store<U8>(input, 10, 0u);
    store<U8>(input, 50, 102u);
    store<U16>(input, 40, 0u);
    store<U8>(input, 42, 0u);
    store<U16>(input, 48, 26367u);
    store<U16>(input, 12, 26367u);
    store<U16>(input, 8, 0u);
    word1 = load<U32>(input, 56);
    word2 = load<U32>(input, 60);
    scratch4 = browserhooks402((input + 64u), word1, word2, 16.0f, (input + 12u), 0.11999999731779099f, (input + 8u));
    value16 = load<U32>(scratch4, 20);
    store<U32>(input, 115, load<U32>(scratch4, 27));
    store<U32>(input, 112, load<U32>(scratch4, 24));
    store<U64>(scratch4, 20, 0ull);
    value17 = U32(load<U8>(scratch4, 31));
    store<U32>(scratch4, 28, 0u);
    store<U8>((input + 1408u), 0u, U32(load<U8>(input, 992)));
    store<U64>((input + 1400u), 0u, load<U64>(input, 984));
    store<U64>((input + 1392u), 0u, load<U64>(input, 976));
    store<U32>(input, 120, load<U32>(input, 112));
    store<U32>(input, 123, load<U32>(input, 115));
    store<U32>((input + 1831u), 0u, load<U32>(input, 123));
    store<U32>(input, 1388, 5704641u);
    store<U32>(input, 112, 0u);
    store<U32>(input, 115, 0u);
    value18 = load<U32>(input, 120);
    store<U32>(input, 120, 0u);
    store<U32>(input, 123, 0u);
    store<U32>(input, 1828, value18);
    store<U32>((input + 1420u), 0u, load<U32>(input, 1004));
    store<U64>((input + 1412u), 0u, load<U64>(input, 996));
    store<U32>(input, 1004, 0u);
    store<U64>(input, 996, 0ull);
    store<U64>((input + 1432u), 0u, load<U64>(input, 1016));
    store<U64>((input + 1424u), 0u, load<U64>(input, 1008));
    store<U32>((input + 1460u), 0u, value5);
    store<U64>((input + 1452u), 0u, value30);
    store<U8>((input + 1448u), 0u, frame);
    store<U8>((input + 1440u), 0u, value7);
    store<U32>((input + 1044u), 0u, 0u);
    store<U64>((input + 1036u), 0u, 0ull);
    store<U8>((input + 1484u), 0u, U32(load<U8>(value9, 0)));
    store<U64>((input + 1476u), 0u, load<U64>(value10, 0));
    store<U64>((input + 1468u), 0u, load<U64>(value11, 0));
    store<U32>((input + 1496u), 0u, load<U32>(scratch2, 0));
    store<U64>((input + 1488u), 0u, load<U64>(value3, 0));
    store<U32>(scratch2, 0, 0u);
    store<U64>(value3, 0, 0ull);
    store<U64>((input + 1508u), 0u, load<U64>(value13, 0));
    store<U64>((input + 1500u), 0u, load<U64>(value12, 0));
    store<U64>((input + 1520u), 0u, 4294967297ull);
    word0 = copymemory((input + 1528u), value14, 76u);
    store<U32>((input + 1604u), 0u, 1u);
    word0 = copymemory((input + 1608u), value15, 188u);
    store<U8>((input + 1820u), 0u, U32(load<U8>(scratch4, 16)));
    store<U64>((input + 1812u), 0u, load<U64>(scratch4, 8));
    store<U64>(input, 1804, load<U64>(scratch4, 0));
    store<U8>(input, 1835, value17);
    store<U32>(input, 1824, value16);
    store<U64>((input + 1844u), 0u, load<U64>(scratch4, 40));
    store<U64>(input, 1836, load<U64>(scratch4, 32));
    store<U8>(input, 1968, 0u);
    store<U8>(input, 1864, 0u);
    store<U32>(input, 1860, 1u);
    store<U32>(input, 1852, 5704728u);
    framebase = clientmem::pushframe(480);
    frame = input + 1384u;
    value5 = load<U32>(frame, 4);
    store<U8>(framebase, 472, U32(load<U8>(frame, 24)));
    store<U64>(framebase, 464, load<U64>(frame, 16));
    store<U64>(framebase, 456, load<U64>(frame, 8));
    value7 = load<U32>(frame, 28);
    store<U32>(framebase, 451, load<U32>(frame, 35));
    store<U32>(framebase, 448, load<U32>(frame, 32));
    store<U64>(frame, 28, 0ull);
    value9 = U32(load<U8>(frame, 39));
    store<U32>(frame, 36, 0u);
    store<U64>(framebase, 440, load<U64>(frame, 48));
    store<U64>(framebase, 432, load<U64>(frame, 40));
    value10 = load<U32>(frame, 76);
    store<U32>(frame, 76, 0u);
    value30 = load<U64>(frame, 68);
    store<U64>(frame, 68, 0ull);
    value11 = load<U32>(frame, 104);
    value12 = U32(load<U8>(frame, 56));
    value13 = U32(load<U8>((frame + 64u), 0u));
    store<U32>(framebase, 424, load<U32>(frame, 108));
    store<U32>(framebase, 427, load<U32>(frame, 111));
    store<U64>(frame, 104, 0ull);
    value14 = U32(load<U8>(frame, 115));
    store<U32>(frame, 112, 0u);
    store<U64>(framebase, 416, load<U64>(frame, 124));
    store<U64>(framebase, 408, load<U64>(frame, 116));
    value31 = load<U64>(frame, 136);
    word0 = copymemory((framebase + 328u), (frame + 144u), 76u);
    value15 = load<U32>(frame, 220);
    word0 = copymemory((framebase + 136u), (frame + 224u), 188u);
    value16 = load<U32>(frame, 440);
    store<U32>(framebase, 131, load<U32>(frame, 447));
    store<U32>(framebase, 128, load<U32>(frame, 444));
    store<U64>(frame, 440, 0ull);
    value17 = U32(load<U8>(frame, 451));
    store<U32>(frame, 448, 0u);
    store<U64>(framebase, 120, load<U64>(frame, 460));
    store<U64>(framebase, 112, load<U64>(frame, 452));
    value18 = load<U32>(frame, 468);
    value19 = load<U32>(frame, 476);
    copydest3 = copymemory(framebase, (frame + 480u), 108u);
    store<U32>(5706948u, 0, value5);
    store<U32>(5706940u, 0, 4521488u);
    store<U32>(5706972u, 0, value7);
    store<U8>(5706983u, 0, value9);
    store<U64>(5707012u, 0, value30);
    store<U32>(5707020u, 0, value10);
    store<U8>(5707008u, 0, value13);
    store<U8>(5707000u, 0, value12);
    store<U64>(5706952u, 0, load<U64>(copydest3, 456));
    store<U64>(5706960u, 0, load<U64>(framebase, 464));
    store<U8>(5706968u, 0, U32(load<U8>(framebase, 472)));
    store<U32>(5706976u, 0, load<U32>(copydest3, 448));
    store<U32>(5706979u, 0, load<U32>(copydest3, 451));
    store<U64>(5706984u, 0, load<U64>(copydest3, 432));
    store<U64>(5706992u, 0, load<U64>(framebase, 440));
    value30 = load<U64>(frame, 84);
    value32 = load<U64>(frame, 92);
    store<U8>(5707044u, 0, U32(load<U8>(frame, 100)));
    store<U64>(5707036u, 0, value32);
    store<U64>(5707028u, 0, value30);
    store<U32>(5707048u, 0, value11);
    store<U32>(5707052u, 0, load<U32>(copydest3, 424));
    store<U32>(5707055u, 0, load<U32>(copydest3, 427));
    store<U8>(5707059u, 0, value14);
    store<U64>(5707060u, 0, load<U64>(copydest3, 408));
    store<U64>(5707068u, 0, load<U64>(framebase, 416));
    store<U64>(5707080u, 0, value31);
    word0 = copymemory(5707088u, (copydest3 + 328u), 76u);
    store<U32>(5707164u, 0, value15);
    word0 = copymemory(5707168u, (copydest3 + 136u), 188u);
    value30 = load<U64>(frame, 428);
    value31 = load<U64>(frame, 420);
    store<U8>(5707380u, 0, U32(load<U8>(frame, 436)));
    store<U64>(5707372u, 0, value30);
    store<U64>(5707364u, 0, value31);
    store<U32>(5707384u, 0, value16);
    store<U32>(5707388u, 0, load<U32>(copydest3, 128));
    store<U32>(5707391u, 0, load<U32>(copydest3, 131));
    store<U8>(5707395u, 0, value17);
    store<U64>(5707396u, 0, load<U64>(copydest3, 112));
    store<U64>(5707404u, 0, load<U64>(framebase, 120));
    store<U32>(5707420u, 0, value19);
    store<U32>(5707412u, 0, value18);
    word0 = copymemory(5707424u, copydest3, 108u);
    clientmem::popframe(copydest3, 480);
    indirect1231(frame);
    textview{scratch4, 20}.release();
    framebase2 = clientmem::pushframe(16);
    value5 = input + 968u;
    textview{value5, 104}.release();
    value3 = load<U32>(value5, 76);
    frame = load<U32>(value5, 68);
    if (frame) {
        value9 = value3 + (frame << 5);
        value30 = load<U64>(4429136u, 0);
        do {
            scratch2 = load<U32>(value3, 8);
            value7 = load<U32>(value3, 0);
            if (value7) {
                frame = scratch2;
                if (value7 & 1u) {
                    frame = load<U8>(scratch2, 52);
                    if (frame != 255u) {
                        store<U64>(framebase2, 8, value30);
                        word0 = framebase2;
                        word1 = scratch2 + 4u;
                        word2 = load<U32>(((framebase2 + 8u) + (frame << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(scratch2, 52, 255u);
                    frame = scratch2 + 56u;
                }
                if ((value7 - 1u) & 536870911u) {
                    scratch2 = scratch2 + (value7 * 56u);
                    do {
                        value7 = load<U8>(frame, 52);
                        if (value7 != 255u) {
                            store<U64>(framebase2, 8, value30);
                            word0 = framebase2;
                            word1 = frame + 4u;
                            word2 = load<U32>(((framebase2 + 8u) + (value7 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 52, 255u);
                        value7 = load<U8>(frame, 108);
                        if (value7 != 255u) {
                            store<U64>(framebase2, 8, value30);
                            word0 = framebase2;
                            word1 = frame + 60u;
                            word2 = load<U32>(((framebase2 + 8u) + (value7 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 108, 255u);
                        frame = frame + 112u;
                        word0 = frame;
                    } while (word0 != scratch2);
                }
                scratch2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(scratch2);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value9);
        value3 = load<U32>(value5, 76);
    }
    store<U32>(value5, 68, 0u);
    freeblock(value3);
    textview{input, 996}.release();
    clientmem::popframe(framebase2, 16);
    framebase3 = clientmem::pushframe(16);
    textview{input, 660}.release();
    value3 = load<U32>(input, 632);
    frame = load<U32>(input, 624);
    if (frame) {
        value7 = value3 + (frame << 5);
        value30 = load<U64>(4429136u, 0);
        do {
            scratch2 = load<U32>(value3, 8);
            value5 = load<U32>(value3, 0);
            if (value5) {
                frame = scratch2;
                if (value5 & 1u) {
                    frame = load<U8>(scratch2, 52);
                    if (frame != 255u) {
                        store<U64>(framebase3, 8, value30);
                        word0 = framebase3;
                        word1 = scratch2 + 4u;
                        word2 = load<U32>(((framebase3 + 8u) + (frame << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(scratch2, 52, 255u);
                    frame = scratch2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    scratch2 = scratch2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(frame, 52);
                        if (value5 != 255u) {
                            store<U64>(framebase3, 8, value30);
                            word0 = framebase3;
                            word1 = frame + 4u;
                            word2 = load<U32>(((framebase3 + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 52, 255u);
                        value5 = load<U8>(frame, 108);
                        if (value5 != 255u) {
                            store<U64>(framebase3, 8, value30);
                            word0 = framebase3;
                            word1 = frame + 60u;
                            word2 = load<U32>(((framebase3 + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 108, 255u);
                        frame = frame + 112u;
                        word0 = frame;
                    } while (word0 != scratch2);
                }
                scratch2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(scratch2);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value7);
        value3 = load<U32>(input, 632);
    }
    store<U32>(input, 624, 0u);
    freeblock(value3);
    textview{input, 584}.release();
    clientmem::popframe(framebase3, 16);
    framebase4 = clientmem::pushframe(16);
    textview{input, 332}.release();
    value3 = load<U32>(input, 304);
    frame = load<U32>(input, 296);
    if (frame) {
        value7 = value3 + (frame << 5);
        value30 = load<U64>(4429136u, 0);
        do {
            scratch2 = load<U32>(value3, 8);
            value5 = load<U32>(value3, 0);
            if (value5) {
                frame = scratch2;
                if (value5 & 1u) {
                    frame = load<U8>(scratch2, 52);
                    if (frame != 255u) {
                        store<U64>(framebase4, 8, value30);
                        word0 = framebase4;
                        word1 = scratch2 + 4u;
                        word2 = load<U32>(((framebase4 + 8u) + (frame << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(scratch2, 52, 255u);
                    frame = scratch2 + 56u;
                }
                if ((value5 - 1u) & 536870911u) {
                    scratch2 = scratch2 + (value5 * 56u);
                    do {
                        value5 = load<U8>(frame, 52);
                        if (value5 != 255u) {
                            store<U64>(framebase4, 8, value30);
                            word0 = framebase4;
                            word1 = frame + 4u;
                            word2 = load<U32>(((framebase4 + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 52, 255u);
                        value5 = load<U8>(frame, 108);
                        if (value5 != 255u) {
                            store<U64>(framebase4, 8, value30);
                            word0 = framebase4;
                            word1 = frame + 60u;
                            word2 = load<U32>(((framebase4 + 8u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(frame, 108, 255u);
                        frame = frame + 112u;
                        word0 = frame;
                    } while (word0 != scratch2);
                }
                scratch2 = load<U32>(value3, 8);
            }
            store<U32>(value3, 0, 0u);
            freeblock(scratch2);
            value3 = value3 + 32u;
            word0 = value3;
        } while (word0 != value7);
        value3 = load<U32>(input, 304);
    }
    store<U32>(input, 296, 0u);
    freeblock(value3);
    clientmem::popframe(framebase4, 16);
    textview{value6, 20}.release();
    indirect1531((input + 264u));
    indirect595((input + 248u));
    indirect595((input + 232u));
    textview{value8, 20}.release();
    store<U8>(5707532u, 0, 1u);
branch7:;
    stackptr = (input + 4176u);
    return 5706940u;
}

// 原函式 5317
void localization5317(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0, word1;
    arg2 = clientmem::pushframe(32);
    value3 = U32(load<U16>(arg3, 0));
    if (load<U8>(6485004u, 0)) {
        arg3 = load<U32>(6485000u, 0);
        goto done2;
    }
    buffers386((arg2 + 16u), 47245035920ull);
    word0 = 6485000u;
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
    store<U8>(6485004u, 0, 1u);
done2:;
    store<U8>(arg2, 24, 12u);
    store<U16>(arg2, 16, value3);
    formatlabel(arg1, arg3, ((U64((arg2 + 16u))) | 4294967296ull), 1u);
    clientmem::popframe(arg2, 32);
}

// 原函式 5318
void localization5318(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    U64 wide2;
    word1 = load<U32>(arg3, 0);
    wide2 = load<U32>(arg3, 12);
    formatlabel(arg1, word1, (wide2 | (U64(load<U32>(arg3, 4)) << (32ull & 63))), 1u);
}

// 原函式 5319
void localization5319(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 16);
    arg1 = U32(load<U8>(arg2, 0));
    if (load<U8>(6563168u, 0)) {
        arg2 = load<U32>(6563164u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 64424872964ull);
    word0 = 6563164u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 363524u);
        store<U32>(frame, 16, 15u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563168u, 0, 1u);
done2:;
    store<U8>(frame, 32, 15u);
    store<U16>(frame, 24, (arg1 << 8));
    formatlabel((frame + 40u), arg2, ((U64((frame + 24u))) | 4294967296ull), 1u);
    arg1 = arg1 * 3u;
    store<U8>(frame, 14, U32(load<U8>((arg1 + 4423010u), 0u)));
    store<U16>(frame, 12, U32(load<U16>((arg1 + 4423008u), 0u)));
    browserhooks1061((value3 + 16u), load<U64>(frame, 40), (frame + 12u));
    clientmem::popframe(frame, 48);
}

// 原函式 5320
void localization5320(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 24);
    arg1 = load<U32>(arg2, 0);
    if (load<U8>(6563160u, 0)) {
        arg2 = load<U32>(6563156u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 85899741520ull);
    word0 = 6563156u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 395600u);
        store<U32>(frame, 16, 20u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563160u, 0, 1u);
done2:;
    formatlabel((frame + 24u), arg2, (load<U64>(((arg1 << 3) + 4551088u), 0u)), 1u);
    arg1 = U32(load<U8>((arg1 + 4521328u), 0u)) * 3u;
    store<U8>(frame, 14, U32(load<U8>((arg1 + 4423010u), 0u)));
    store<U16>(frame, 12, U32(load<U16>((arg1 + 4423008u), 0u)));
    browserhooks1061((value3 + 16u), load<U64>(frame, 24), (frame + 12u));
    clientmem::popframe(frame, 32);
}

// 原函式 5321
void localization5321(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    arg2 = U32(load<U8>(arg2, 0));
    arg1 = load<U32>(arg1, 0);
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    value4 = load<U32>(arg1, 20);
    if (load<U8>(6563152u, 0)) {
        arg1 = load<U32>(6563148u, 0);
        goto done3;
    }
    buffers386((frame + 24u), 60129937729ull);
    word0 = 6563148u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 395585u);
        store<U32>(frame, 16, 14u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done5;
    }
    word1 = load<U32>(frame, 24);
done5:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563152u, 0, 1u);
done3:;
    arg2 = U32(U32(U32(arg2 > 111u) ? 0u : arg2) & 255u) * 56u;
    value3 = load<U32>((arg2 + 5709364u), 0u);
    store<U32>(frame, 24, value3);
    value3 = textlength(value3);
    store<U8>(frame, 32, 11u);
    store<U32>(frame, 28, value3);
    formatlabel((frame + 40u), arg1, ((U64((frame + 24u))) | 4294967296ull), 1u);
    arg1 = U32(load<U8>((arg2 + 5709397u), 0u)) * 3u;
    store<U8>(frame, 14, U32(load<U8>((arg1 + 4423010u), 0u)));
    store<U16>(frame, 12, U32(load<U16>((arg1 + 4423008u), 0u)));
    browserhooks1061((value4 + 16u), load<U64>(frame, 40), (frame + 12u));
    clientmem::popframe(frame, 48);
}

// 原函式 5322
void localization5322(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 12);
    arg1 = U32(load<U16>(arg2, 0));
    if (load<U8>(6563144u, 0)) {
        arg2 = load<U32>(6563140u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 73014839571ull);
    word0 = 6563140u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 395539u);
        store<U32>(frame, 16, 17u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563144u, 0, 1u);
done2:;
    store<U8>(frame, 32, 15u);
    store<U16>(frame, 24, arg1);
    formatlabel((frame + 40u), arg2, ((U64((frame + 24u))) | 4294967296ull), 1u);
    arg1 = ((arg1 & 65280u) >> 8) * 3u;
    store<U8>(frame, 14, U32(load<U8>((arg1 + 4423010u), 0u)));
    store<U16>(frame, 12, U32(load<U16>((arg1 + 4423008u), 0u)));
    browserhooks1061((value3 + 16u), load<U64>(frame, 40), (frame + 12u));
    clientmem::popframe(frame, 48);
}

// 原函式 5323
void localization5323(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 8);
    arg2 = U32(load<U16>(arg2, 0));
    if (load<U8>(6563136u, 0)) {
        arg1 = load<U32>(6563132u, 0);
        goto done2;
    }
    buffers386((value2 + 40u), 47245035920ull);
    word0 = 6563132u;
    if (!load<U8>(value2, 44)) {
        store<U32>(value2, 20, 395664u);
        store<U32>(value2, 16, 11u);
        recordwriters381(376503u, (value2 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(value2, 40);
done4:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563136u, 0, 1u);
done2:;
    store<U8>(value2, 48, 12u);
    store<U16>(value2, 40, arg2);
    formatlabel((value2 + 56u), arg1, ((U64((value2 + 40u))) | 4294967296ull), 1u);
    value3 = 255u;
    value4 = 255u;
    arg1 = 255u;
    arg2 = arg2 >> 8;
    if (arg2 <= 9u) {
        value4 = U32(load<U8>((arg2 + 4559542u), 0u));
        value3 = U32(load<U8>((arg2 + 4559532u), 0u));
        arg1 = U32(load<U8>((arg2 + 4559552u), 0u));
    }
    store<U8>(value2, 14, arg1);
    store<U8>(value2, 33, value4);
    store<U8>(value2, 32, value3);
    store<U8>(value2, 34, arg1);
    store<U16>(value2, 12, U32(load<U16>(value2, 32)));
    browserhooks1061((value5 + 16u), load<U64>(value2, 56), (value2 + 12u));
    clientmem::popframe(value2, 64);
}

// 原函式 5325
void localization5325(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 16);
    arg2 = U32(load<U8>(arg2, 0));
    if (load<U8>(6563208u, 0)) {
        arg1 = load<U32>(6563204u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 64424872964ull);
    word0 = 6563204u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 363524u);
        store<U32>(frame, 0, 15u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563208u, 0, 1u);
done2:;
    store<U8>(frame, 16, 15u);
    store<U16>(frame, 8, (arg2 << 8));
    formatlabel((frame + 24u), arg1, ((U64((frame + 8u))) | 4294967296ull), 1u);
    word0 = load<U32>(value3, 4) + 8u;
    value4 = load<U64>(frame, 24);
    word0 = indirect412(word0, U32(value4), (U32((value4 >> (32ull & 63)))));
    clientmem::popframe(frame, 32);
}

// 原函式 5326
void localization5326(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 24);
    arg2 = load<U32>(arg2, 0);
    if (load<U8>(6563200u, 0)) {
        arg1 = load<U32>(6563196u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 85899741520ull);
    word0 = 6563196u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 395600u);
        store<U32>(frame, 0, 20u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563200u, 0, 1u);
done2:;
    formatlabel((frame + 8u), arg1, (load<U64>(((arg2 << 3) + 4551088u), 0u)), 1u);
    word0 = load<U32>(value3, 4) + 8u;
    value4 = load<U64>(frame, 8);
    word0 = indirect412(word0, U32(value4), (U32((value4 >> (32ull & 63)))));
    clientmem::popframe(frame, 16);
}

// 原函式 5327
void localization5327(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    frame = clientmem::pushframe(32);
    arg2 = U32(load<U8>(arg2, 0));
    arg1 = load<U32>(arg1, 0);
    if (!load<U8>(5715636u, 0)) {
        recordwriters561();
        store<U8>(5715636u, 0, 1u);
    }
    value3 = load<U32>(arg1, 20);
    if (load<U8>(6563192u, 0)) {
        arg1 = load<U32>(6563188u, 0);
        goto done3;
    }
    buffers386((frame + 8u), 60129937729ull);
    word0 = 6563188u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 395585u);
        store<U32>(frame, 0, 14u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done5;
    }
    word1 = load<U32>(frame, 8);
done5:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563192u, 0, 1u);
done3:;
    arg2 = load<U32>(U32(U32(U32(U32(U32(arg2 > 111u) ? 0u : arg2) & 255u) * 56u) + 5709364u), 0u);
    store<U32>(frame, 8, arg2);
    arg2 = textlength(arg2);
    store<U8>(frame, 16, 11u);
    store<U32>(frame, 12, arg2);
    formatlabel((frame + 24u), arg1, ((U64((frame + 8u))) | 4294967296ull), 1u);
    word0 = load<U32>(value3, 4) + 8u;
    value4 = load<U64>(frame, 24);
    word0 = indirect412(word0, U32(value4), (U32((value4 >> (32ull & 63)))));
    clientmem::popframe(frame, 32);
}

// 原函式 5328
void localization5328(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 12);
    arg2 = U32(load<U16>(arg2, 0));
    if (load<U8>(6563184u, 0)) {
        arg1 = load<U32>(6563180u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 73014839571ull);
    word0 = 6563180u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 395539u);
        store<U32>(frame, 0, 17u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563184u, 0, 1u);
done2:;
    store<U8>(frame, 16, 15u);
    store<U16>(frame, 8, arg2);
    formatlabel((frame + 24u), arg1, ((U64((frame + 8u))) | 4294967296ull), 1u);
    word0 = load<U32>(value3, 4) + 8u;
    value4 = load<U64>(frame, 24);
    word0 = indirect412(word0, U32(value4), (U32((value4 >> (32ull & 63)))));
    clientmem::popframe(frame, 32);
}

// 原函式 5329
void localization5329(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    U64 value4 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 8);
    arg2 = U32(load<U16>(arg2, 0));
    if (load<U8>(6563176u, 0)) {
        arg1 = load<U32>(6563172u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 47245035920ull);
    word0 = 6563172u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 395664u);
        store<U32>(frame, 0, 11u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6563176u, 0, 1u);
done2:;
    store<U8>(frame, 16, 12u);
    store<U16>(frame, 8, arg2);
    formatlabel((frame + 24u), arg1, ((U64((frame + 8u))) | 4294967296ull), 1u);
    word0 = load<U32>(value3, 4) + 8u;
    value4 = load<U64>(frame, 24);
    word0 = indirect412(word0, U32(value4), (U32((value4 >> (32ull & 63)))));
    clientmem::popframe(frame, 32);
}

// 原函式 5381
void localization5381(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 4);
    value3 = U32(load<U16>(arg2, 0));
    if (load<U8>(6243848u, 0)) {
        arg2 = load<U32>(6243844u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 47245035920ull);
    word0 = 6243844u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 395664u);
        store<U32>(frame, 0, 11u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6243848u, 0, 1u);
done2:;
    store<U8>(frame, 16, 12u);
    store<U16>(frame, 8, value3);
    formatlabel((frame + 24u), arg2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    arg2 = arg1 + 48u;
    value7 = load<U64>(frame, 24);
    value3 = U32(value7);
    value4 = textview{arg1, 48}.size(value5);
    word0 = value4;
    value6 = U32((value7 >> (32ull & 63)));
    if (word0 == value6) {
        if (!value4) goto done6;
        word0 = load<U32>(arg2, 0);
        if (!(comparebytes((value5 ? word0 : arg2), value3, value4))) goto done6;
    }
    if (load<U8>(arg1, 32)) {
        store<U8>(arg1, 32, 0u);
    }
    if (load<U8>(arg1, 44)) {
        store<U8>(arg1, 44, 0u);
    }
    assigntextbytes(arg2, value3, value6);
done6:;
    clientmem::popframe(frame, 32);
}

// 原函式 5384
void localization5384(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 8);
    value3 = U32(load<U16>(arg2, 0));
    if (load<U8>(6243864u, 0)) {
        arg2 = load<U32>(6243860u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 55834938388ull);
    word0 = 6243860u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 363540u);
        store<U32>(frame, 0, 13u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6243864u, 0, 1u);
done2:;
    store<U8>(frame, 16, 12u);
    store<U16>(frame, 8, value3);
    formatlabel((frame + 24u), arg2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    arg2 = arg1 + 144u;
    value7 = load<U64>(frame, 24);
    value3 = U32(value7);
    value4 = textview{arg1, 144}.size(value5);
    word0 = value4;
    value6 = U32((value7 >> (32ull & 63)));
    if (word0 == value6) {
        if (!value4) goto done6;
        word0 = load<U32>(arg2, 0);
        if (!(comparebytes((value5 ? word0 : arg2), value3, value4))) goto done6;
    }
    if (load<U8>(arg1, 128)) {
        store<U8>(arg1, 128, 0u);
    }
    if (load<U8>(arg1, 140)) {
        store<U8>(arg1, 140, 0u);
    }
    assigntextbytes(arg2, value3, value6);
done6:;
    clientmem::popframe(frame, 32);
}

// 原函式 5385
void localization5385(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(32);
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 4);
    value3 = load<U32>(arg2, 0);
    if (load<U8>(6243856u, 0)) {
        arg2 = load<U32>(6243852u, 0);
        goto done2;
    }
    buffers386((frame + 8u), 64424894730ull);
    word0 = 6243852u;
    if (!load<U8>(frame, 12)) {
        store<U32>(frame, 4, 385290u);
        store<U32>(frame, 0, 15u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 8);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6243856u, 0, 1u);
done2:;
    store<U8>(frame, 16, 3u);
    store<U32>(frame, 8, value3);
    formatlabel((frame + 24u), arg2, ((U64((frame + 8u))) | 4294967296ull), 1u);
    arg2 = arg1 + 144u;
    value7 = load<U64>(frame, 24);
    value3 = U32(value7);
    value4 = textview{arg1, 144}.size(value5);
    word0 = value4;
    value6 = U32((value7 >> (32ull & 63)));
    if (word0 == value6) {
        if (!value4) goto done6;
        word0 = load<U32>(arg2, 0);
        if (!(comparebytes((value5 ? word0 : arg2), value3, value4))) goto done6;
    }
    if (load<U8>(arg1, 128)) {
        store<U8>(arg1, 128, 0u);
    }
    if (load<U8>(arg1, 140)) {
        store<U8>(arg1, 140, 0u);
    }
    assigntextbytes(arg2, value3, value6);
done6:;
    clientmem::popframe(frame, 32);
}

// 原函式 7038
void localization7038(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0, word1;
    arg2 = clientmem::pushframe(16);
    if (U32(load<U8>(6485396u, 0)) & 1u) {
        value2 = load<U32>(6485392u, 0);
        goto done2;
    }
    buffers386((arg2 + 8u), 60129938097ull);
    word0 = 6485392u;
    if (!load<U8>(arg2, 12)) {
        store<U32>(arg2, 4, 395953u);
        store<U32>(arg2, 0, 14u);
        recordwriters381(376503u, arg2);
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg2, 8);
done4:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6485396u, 0, 1u);
done2:;
    formatlabel(arg1, value2, 0ull, 1u);
    clientmem::popframe(arg2, 16);
}

// 原函式 7141
void localization7141(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    if (!(U32(load<U8>(6562152u, 0)) & 1u)) {
        word0 = frame + 32u;
        if (U32(load<U8>(6562160u, 0)) & 1u) {
            word1 = load<U32>(6562156u, 0);
            goto done3;
        }
        value6 = localization399(60129912301ull);
        store<U8>(6562160u, 0, 1u);
        store<U32>(6562156u, 0, value6);
        word1 = value6;
    done3:;
        formatlabel(word0, word1, 0ull, 1u);
        store<U64>(6562140u, 0, 0ull);
        store<U16>(frame, 27, 2u);
        store<U32>(frame, 23, 0u);
        store<U8>(frame, 22, 255u);
        store<U16>(frame, 20, 65535u);
        store<U32>(frame, 16, 1098907648u);
        store<U32>(6562148u, 0, 0u);
        store<U8>(6562136u, 0, 0u);
        value7 = load<U64>(frame, 32);
        store<U64>(frame, 8, value7);
        store<U64>(frame, 40, value7);
        indirect528((frame + 8u), 6562136u, (frame + 16u));
        store<U8>(6562152u, 0, 1u);
    }
    word0 = paths1596(arg1, arg2, arg3, arg4, arg5, 6562136u, 0u, 0u, 0u, 0u);
    clientmem::popframe(frame, 48);
}

// 原函式 7166
void localization7166(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, word0, word1;
    U64 value7 = 0;
    frame = clientmem::pushframe(48);
    if (!(U32(load<U8>(6562124u, 0)) & 1u)) {
        word0 = frame + 32u;
        if (U32(load<U8>(6562132u, 0)) & 1u) {
            word1 = load<U32>(6562128u, 0);
            goto done3;
        }
        value6 = localization399(51540006743ull);
        store<U8>(6562132u, 0, 1u);
        store<U32>(6562128u, 0, value6);
        word1 = value6;
    done3:;
        formatlabel(word0, word1, 0ull, 1u);
        store<U64>(6562112u, 0, 0ull);
        store<U16>(frame, 27, 2u);
        store<U32>(frame, 23, 0u);
        store<U8>(frame, 22, 255u);
        store<U16>(frame, 20, 65535u);
        store<U32>(frame, 16, 1098907648u);
        store<U32>(6562120u, 0, 0u);
        store<U8>(6562108u, 0, 0u);
        value7 = load<U64>(frame, 32);
        store<U64>(frame, 8, value7);
        store<U64>(frame, 40, value7);
        indirect528((frame + 8u), 6562108u, (frame + 16u));
        store<U8>(6562124u, 0, 1u);
    }
    if (!(!paths1596(arg1, arg2, arg3, arg4, arg5, 6562108u, 2u, 0u, 0u, 0u))) {
        if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
            paths451();
            store<U8>(6243840u, 0, 1u);
        }
        store<U8>(6241332u, 0, 0u);
        strings706(385933u, 394306u);
    }
    clientmem::popframe(frame, 48);
}

// 原函式 7176
void localization7176(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1;
    U64 value11 = 0;
    frame = clientmem::pushframe(80);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    value7 = load<U8>(6243808u, 0);
    if (load<U8>((value7 ? 6243802u : 2434u), 0u)) goto done3;
    if ((U32(load<U8>(5455692u, 0)) & 1u)) goto done3;
    value8 = load<U32>(6241368u, 0);
    value6 = load<U32>(value8, 576);
    if (!value6) goto done4;
    word0 = load<U32>(value8, 584);
    value10 = load<U32>(word0, 0);
    if (!value10) goto done4;
    value9 = 1u;
    if (load<U32>(value10, 12)) goto done3;
done4:;
    value9 = 1u;
    if (load<U8>(value8, 5)) goto done3;
    value9 = 0u;
    if (!U32(load<U8>((value7 ? 6243800u : 2432u), 0u))) goto done3;
    if (!value6) goto done6;
    word0 = load<U32>(value8, 584);
    value8 = load<U32>(word0, 0);
    if (!value8) goto done6;
    value8 = load<U32>(value8, 12);
    if (!value8) goto done5;
    word0 = load<U32>(value8, 64);
    if (!load<U8>(word0, 12)) goto done5;
    goto done3;
done6:;
    if (!U32(load<U8>((value7 ? 6243801u : 2433u), 0u))) goto done3;
done5:;
    value9 = 1u;
done3:;
    value8 = 0u;
    if (!load<U8>(clientmem::worldactive, 0)) goto done7;
    if (!load<U32>(5440920u, 0)) goto done7;
    word0 = load<U32>(5440928u, 0);
    value7 = load<U32>(word0, 0);
    if (!value7) goto done7;
    value7 = load<U32>(value7, 12);
    if (!value7) goto done7;
    word0 = load<U32>(value7, 64);
    value8 = U32(U32(load<U8>(word0, 12)) != 0u);
done7:;
    clientstate::ensurediscovery();
    value7 = clientstate::discoveryactive::get();
    if (value7) {
        word0 = load<U32>(arg1, 1276) + 5662400u;
        value6 = U32(U32(load<U8>(word0, 0)) > 99u);
    }
    value7 = U32(value7 != 0u);
    if (clientstate::discoveryinit::get()) goto done11;
    clientstate::discoveryinit::set(1u);
    if (clientstate::discoveryloaded::get()) goto done11;
    strings394();
    clientstate::discoveryloaded::set(1u);
done11:;
    value7 = value6 & value7;
    value6 = clientstate::discoveryactive::get();
    if (!value6) goto done12;
    value10 = load<U32>(arg1, 1276);
    if (!U32(load<U8>((value10 + 4552224u), 0u))) goto done12;
    value6 = U32(load<U8>((((value6 ? 5650728u : 0u) + value10) + 11672u), 0u));
    store<U8>((arg1 + 1302u), 0u, 1u);
    store<U8>(arg1, 1301, value6);
done12:;
    value10 = value7 ? 2u : 1u;
    value6 = 0u;
    if (value7) goto done13;
    switch (load<U32>(arg1, 1280)) {
        case 0: goto done16;
        case 1: goto done15;
        default: goto done13;
    }
done16:;
    if (value9) {
        if (((value8 | U32(load<U8>(5455692u, 0))) & 1u)) goto done13;
        value6 = 6561904u;
        if ((U32(load<U8>(6561920u, 0)) & 1u)) goto done13;
        word0 = frame + 64u;
        if (U32(load<U8>(6561968u, 0)) & 1u) {
            word1 = load<U32>(6561964u, 0);
            goto done18;
        }
        value6 = localization399(85899739547ull);
        store<U8>(6561968u, 0, 1u);
        store<U32>(6561964u, 0, value6);
        word1 = value6;
    done18:;
        formatlabel(word0, word1, 0ull, 1u);
        store<U64>(6561908u, 0, 0ull);
        store<U16>(frame, 59, 2u);
        store<U32>(frame, 55, 0u);
        store<U8>(frame, 54, 255u);
        store<U16>(frame, 52, 65535u);
        store<U32>(frame, 48, 1098907648u);
        store<U32>(6561916u, 0, 0u);
        store<U8>(6561904u, 0, 0u);
        value11 = load<U64>(frame, 64);
        store<U64>(frame, 8, value11);
        store<U64>(frame, 72, value11);
        indirect528((frame + 8u), 6561904u, (frame + 48u));
        value9 = 6561920u;
        word0 = 6561904u;
        goto done14;
    }
    value6 = 6561924u;
    if ((U32(load<U8>(6561940u, 0)) & 1u)) goto done13;
    word0 = frame + 40u;
    if (U32(load<U8>(6561976u, 0)) & 1u) {
        word1 = load<U32>(6561972u, 0);
        goto done20;
    }
    value6 = localization399(90194708907ull);
    store<U8>(6561976u, 0, 1u);
    store<U32>(6561972u, 0, value6);
    word1 = value6;
done20:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U64>(6561928u, 0, 0ull);
    store<U16>(frame, 59, 2u);
    store<U32>(frame, 55, 0u);
    store<U8>(frame, 54, 255u);
    store<U16>(frame, 52, 65535u);
    store<U32>(frame, 48, 1098907648u);
    store<U32>(6561936u, 0, 0u);
    store<U8>(6561924u, 0, 0u);
    value11 = load<U64>(frame, 40);
    store<U64>(frame, 16, value11);
    store<U64>(frame, 72, value11);
    indirect528((frame + 16u), 6561924u, (frame + 48u));
    value9 = 6561940u;
    word0 = 6561924u;
    goto done14;
done15:;
    if (!value9) goto done13;
    value6 = 6561944u;
    if ((U32(load<U8>(6561960u, 0)) & 1u)) goto done13;
    word0 = frame + 32u;
    if (U32(load<U8>(6561984u, 0)) & 1u) {
        word1 = load<U32>(6561980u, 0);
        goto done22;
    }
    value6 = localization399(94489676225ull);
    store<U8>(6561984u, 0, 1u);
    store<U32>(6561980u, 0, value6);
    word1 = value6;
done22:;
    formatlabel(word0, word1, 0ull, 1u);
    store<U64>(6561948u, 0, 0ull);
    store<U16>(frame, 59, 2u);
    store<U32>(frame, 55, 0u);
    store<U8>(frame, 54, 255u);
    store<U16>(frame, 52, 65535u);
    store<U32>(frame, 48, 1098907648u);
    store<U32>(6561956u, 0, 0u);
    store<U8>(6561944u, 0, 0u);
    value11 = load<U64>(frame, 32);
    store<U64>(frame, 24, value11);
    store<U64>(frame, 72, value11);
    indirect528((frame + 24u), 6561944u, (frame + 48u));
    value9 = 6561960u;
    word0 = 6561944u;
done14:;
    value6 = word0;
    store<U8>(value9, 0, 1u);
done13:;
    word1 = arg2;
    arg2 = load<U16>(arg1, 1301);
    if (paths1596(arg1, word1, arg3, arg4, arg5, (arg1 + 1284u), value10, value6, arg2, (arg2 >> 8))) {
        store<U8>(arg1, 1300, 1u);
    }
    clientmem::popframe(frame, 80);
}

// 原函式 7195
void localization7195(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    F64 value8 = 0, decimal1;
    F32 value9 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    indirect469(arg1, arg2);
    if (U32(load<U8>(6377728u, 0)) & 1u) {
        value4 = load<U32>(6377724u, 0);
        goto done2;
    }
    buffers386((value2 + 24u), 94489662960ull);
    word0 = 6377724u;
    if (!load<U8>(value2, 28)) {
        store<U32>(value2, 20, 382448u);
        store<U32>(value2, 16, 22u);
        recordwriters381(376503u, (value2 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(value2, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377728u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<S8>(arg2, 19));
    value3 = U32(load<U8>(arg2, 16));
    arg2 = U32(load<S8>(arg2, 15));
    store<U8>(value2, 48, 9u);
    store<U8>(value2, 32, 9u);
    store<U32>(value2, 56, (value2 + 24u));
    store<U32>(value2, 60, 2u);
    store<U64>(value2, 8, load<U64>(value2, 56));
    decimal1 = (load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422688u)), 0u)) * 70.0;
    value8 = (arg2 & 8u) ? 1.0625 : 1.0;
    value8 = (arg2 & 16u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 32u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 64u) ? (value8 + 0.0625) : value8;
    value8 = U32(S32(arg2) < 0) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 1u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 2u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 4u) ? (value8 + 0.0625) : value8;
    value9 = F32((decimal1 * (U32(S32(value7) < 0) ? (value8 + 0.0625) : value8)));
    store<F32>(value2, 24, value9);
    store<F32>(value2, 40, (F32(((((value3 & 8u) ? 1.2 : 1.0) * F64(value9)) / 3.0))));
    localization423(arg1, value4, (value2 + 8u));
    clientmem::popframe(value2, 64);
}

// 原函式 7198
void localization7198(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    F64 value8 = 0, decimal1;
    F32 value9 = 0;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    indirect469(arg1, arg2);
    if (U32(load<U8>(6377736u, 0)) & 1u) {
        value4 = load<U32>(6377732u, 0);
        goto done2;
    }
    buffers386((value2 + 24u), 94489662960ull);
    word0 = 6377732u;
    if (!load<U8>(value2, 28)) {
        store<U32>(value2, 20, 382448u);
        store<U32>(value2, 16, 22u);
        recordwriters381(376503u, (value2 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(value2, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377736u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<S8>(arg2, 19));
    value3 = U32(load<U8>(arg2, 16));
    arg2 = U32(load<S8>(arg2, 15));
    store<U8>(value2, 48, 9u);
    store<U8>(value2, 32, 9u);
    store<U32>(value2, 56, (value2 + 24u));
    store<U32>(value2, 60, 2u);
    store<U64>(value2, 8, load<U64>(value2, 56));
    decimal1 = (load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422688u)), 0u)) * 25.0;
    value8 = (arg2 & 8u) ? 1.0625 : 1.0;
    value8 = (arg2 & 16u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 32u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 64u) ? (value8 + 0.0625) : value8;
    value8 = U32(S32(arg2) < 0) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 1u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 2u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 4u) ? (value8 + 0.0625) : value8;
    value9 = F32((decimal1 * (U32(S32(value7) < 0) ? (value8 + 0.0625) : value8)));
    store<F32>(value2, 24, value9);
    store<F32>(value2, 40, (F32(((((value3 & 8u) ? 1.2 : 1.0) * F64(value9)) / 0.7))));
    localization423(arg1, value4, (value2 + 8u));
    clientmem::popframe(value2, 64);
}

// 原函式 7202
void localization7202(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 real1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6377744u, 0)) & 1u) {
        value3 = load<U32>(6377740u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 120259472327ull);
    word0 = 6377740u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 388039u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377744u, 0, 1u);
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
    real1 = F32((((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 30.0) * F64(arg2)));
    store<F32>(frame, 24, real1);
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7203
void localization7203(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6378616u, 0)) & 1u) {
        value4 = load<U32>(6378612u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554452162ull);
    word0 = 6378612u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 400578u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6378616u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    word0 = value3;
    if (word0 < 2u) {
        word0 = value3;
        goto done6;
    }
    if (U32(load<U8>(arg2, 16)) & 32u) {
        word0 = 0u;
        ++value3;
        word1 = value3;
        if (word1 < 2u) goto done6;
    }
    word0 = value3 + ((U32(load<U8>(arg2, 17)) >> 2) & 1u);
done6:;
    value3 = word0;
    arg2 = U32(load<U8>(arg2, 20));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(((((F64(U32(U32(value5 < 8u) ? value5 : 8u))) * 0.2) + 0.5) * (F64((arg2 + value3)))))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7210
void localization7210(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6378624u, 0)) & 1u) {
        arg2 = load<U32>(6378620u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 103079598217ull);
    word0 = 6378620u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6378624u, 0, 1u);
done2:;
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 10u);
    store<U64>(frame, 24, 4629137466983448576ull);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7212
void localization7212(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    F64 value9 = 0, decimal1;
    frame = clientmem::pushframe(112);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6379064u, 0)) & 1u) {
        value3 = load<U32>(6379060u, 0);
        goto done2;
    }
    buffers386((frame + 72u), 137439316816ull);
    word0 = 6379060u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 363344u);
        store<U32>(frame, 48, 32u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379064u, 0, 1u);
done2:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 96, 13u);
    store<U32>(frame, 108, 2u);
    store<U8>(frame, 88, 10u);
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 72, value4);
    store<U32>(frame, 104, (frame + 72u));
    store<U64>(frame, 40, load<U64>(frame, 104));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6379072u, 0)) & 1u) {
        value4 = load<U32>(6379068u, 0);
        goto done6;
    }
    buffers386((frame + 72u), 107374570609ull);
    word0 = 6379068u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 388209u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 72);
done8:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379072u, 0, 1u);
done6:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 13));
    value3 = U32(load<S8>(arg2, 9));
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    decimal1 = (load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422688u)), 0u)) * 500.0;
    value9 = (value3 & 8u) ? 1.15 : 1.0;
    value9 = (value3 & 16u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value3) < 0) ? (value9 * 1.15) : value9;
    value9 = (value5 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value5 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value5) < 0) ? (value9 * 1.15) : value9;
    store<F32>(frame, 72, (F32((decimal1 * ((value8 & 32u) ? (value9 * 1.3224999999999998) : value9)))));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6379080u, 0)) & 1u) {
        value3 = load<U32>(6379076u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 107374579923ull);
    word0 = 6379076u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 397523u);
        store<U32>(frame, 16, 25u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379080u, 0, 1u);
done10:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    store<F32>(frame, 72, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 7.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 7216
void localization7216(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value4 = load<U32>(frame, 40);
    value5 = load<U32>(frame, 32);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 72u) + (value3 << 2)), 0u);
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
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6379088u, 0)) & 1u) {
        value3 = load<U32>(6379084u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 115964500435ull);
    word0 = 6379084u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 383443u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6379088u, 0, 1u);
done8:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 28, 1u);
    store<U8>(frame, 40, 9u);
    store<U32>(frame, 24, (frame + 32u));
    store<U64>(frame, 8, load<U64>(frame, 24));
    store<F32>(frame, 32, (load<F32>(((arg2 << 2) + 4525168u), 0u)));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7223
void localization7223(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6380848u, 0)) & 1u) {
        value3 = load<U32>(6380844u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 120259447723ull);
    word0 = 6380844u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 363435u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6380848u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 14u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    arg2 = U32(arg2 < 8u) ? arg2 : 8u;
    store<U8>(frame, 24, (arg2 ? (arg2 - 1u) : 0u));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7225
void localization7225(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0, decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6381720u, 0)) & 1u) {
        value4 = load<U32>(6381716u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554450624ull);
    word0 = 6381716u;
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
    store<U8>(6381720u, 0, 1u);
done2:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value9 = U32(load<U8>(arg2, 14));
    value10 = U32(load<U8>(arg2, 11));
    value11 = U32(load<S8>(arg2, 10));
    value3 = U32(load<U8>(arg2, 9));
    value5 = U32(load<S8>(arg2, 8));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422768u)), 0u);
    value12 = (value5 & 64u) ? 1.15 : 1.0;
    value12 = U32(S32(value5) < 0) ? (value12 * 1.15) : value12;
    value12 = (value3 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 2u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 4u) ? (value12 * 1.15) : value12;
    value12 = U32(S32(value11) < 0) ? (value12 * 1.15) : value12;
    value12 = (value10 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value9 & 1u) ? (value12 * 1.15) : value12;
    store<F32>(frame, 24, (F32(((decimal1 * ((value8 & 64u) ? (value12 * 1.3224999999999998) : value12)) * F64(arg2)))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7227
void localization7227(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6384320u, 0)) & 1u) {
        value3 = load<U32>(6384316u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 137439336384ull);
    word0 = 6384316u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 382912u);
        store<U32>(frame, 16, 32u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6384320u, 0, 1u);
done2:;
    store<U8>(frame, 48, 9u);
    store<U32>(frame, 40, 1045220557u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 24, 1065353216u);
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>((frame + 64u), 0u, 17u);
    store<U32>(frame, 76, 3u);
    store<U8>(frame, 56, arg2);
    store<U32>(frame, 72, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 72));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7240
void localization7240(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    F64 value8 = 0, decimal1;
    F32 value9 = 0;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6386488u, 0)) & 1u) {
        value4 = load<U32>(6386484u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 94489662960ull);
    word0 = 6386484u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 382448u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6386488u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<S8>(arg2, 19));
    value3 = U32(load<U8>(arg2, 16));
    arg2 = U32(load<S8>(arg2, 15));
    store<U8>(frame, 80, 9u);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 88, (frame + 56u));
    store<U32>(frame, 92, 2u);
    store<U64>(frame, 24, load<U64>(frame, 88));
    decimal1 = load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422688u)), 0u);
    value8 = (arg2 & 8u) ? 1.0625 : 1.0;
    value8 = (arg2 & 16u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 32u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 64u) ? (value8 + 0.0625) : value8;
    value8 = U32(S32(arg2) < 0) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 1u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 2u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 4u) ? (value8 + 0.0625) : value8;
    value9 = F32((decimal1 * ((U32(S32(value7) < 0) ? (value8 + 0.0625) : value8) * 15.0)));
    store<F32>(frame, 56, value9);
    store<F32>(frame, 72, (F32(((((value3 & 8u) ? 1.2 : 1.0) * F64(value9)) / 0.75))));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6386496u, 0)) & 1u) {
        arg2 = load<U32>(6386492u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 103079598217ull);
    word0 = 6386492u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6386496u, 0, 1u);
done6:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 10u);
    store<U64>(frame, 56, 4604930618986332160ull);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 96);
}

// 原函式 7243
void localization7243(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0, decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6386504u, 0)) & 1u) {
        value4 = load<U32>(6386500u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554450624ull);
    word0 = 6386500u;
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
    store<U8>(6386504u, 0, 1u);
done2:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value9 = U32(load<U8>(arg2, 14));
    value10 = U32(load<U8>(arg2, 11));
    value11 = U32(load<S8>(arg2, 10));
    value3 = U32(load<U8>(arg2, 9));
    value5 = U32(load<S8>(arg2, 8));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = (load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422768u)), 0u)) * 2.25;
    value12 = (value5 & 64u) ? 1.15 : 1.0;
    value12 = U32(S32(value5) < 0) ? (value12 * 1.15) : value12;
    value12 = (value3 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 2u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 4u) ? (value12 * 1.15) : value12;
    value12 = U32(S32(value11) < 0) ? (value12 * 1.15) : value12;
    value12 = (value10 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value9 & 1u) ? (value12 * 1.15) : value12;
    store<F32>(frame, 24, (F32(((decimal1 * ((value8 & 64u) ? (value12 * 1.3224999999999998) : value12)) * F64(arg2)))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7245
void localization7245(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    F32 value4 = 0;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6386512u, 0)) & 1u) {
        value3 = load<U32>(6386508u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 115964513983ull);
    word0 = 6386508u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 396991u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6386512u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    value4 = F32(S32(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) * 180u) - 120u)));
    store<F32>(frame, 24, (U32(value4 > 0.0f) ? value4 : 0.0f));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7249
void localization7249(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    F64 value4 = 0;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6386520u, 0)) & 1u) {
        value3 = load<U32>(6386516u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 103079616395ull);
    word0 = 6386516u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 401291u);
        store<U32>(frame, 32, 24u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6386520u, 0, 1u);
done2:;
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 56, 1065353216u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6386528u, 0)) & 1u) {
        value3 = load<U32>(6386524u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 150324238377ull);
    word0 = 6386524u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 383017u);
        store<U32>(frame, 16, 35u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6386528u, 0, 1u);
done6:;
    if (!(U32(load<U8>(6386616u, 0)) & 1u)) {
        store<U64>(6386608u, 0, 4664866545277211381ull);
        store<U64>(6386600u, 0, 4664866545277211381ull);
        store<U64>(6386592u, 0, 4671837611887922743ull);
        store<U64>(6386584u, 0, 4679317711659641514ull);
        store<U64>(6386576u, 0, 4686111960511545344ull);
        store<U64>(6386568u, 0, 4693401172847886336ull);
        store<U64>(6386560u, 0, 4700481752852856832ull);
        store<U64>(6386552u, 0, 4707556216824397825ull);
        store<U64>(6386544u, 0, 4714958919376568321ull);
        store<U64>(6386536u, 0, 4721791791437709313ull);
        store<U8>(6386616u, 0, 1u);
    }
    word0 = (U32(load<U8>(arg2, 5)) << 3) + 6386536u;
    value4 = load<F64>(word0, 0);
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 9u);
    store<F32>(frame, 56, (F32(value4) / 1000.0f));
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7255
void localization7255(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0, decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6387488u, 0)) & 1u) {
        value4 = load<U32>(6387484u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554450624ull);
    word0 = 6387484u;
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
    store<U8>(6387488u, 0, 1u);
done2:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value9 = U32(load<U8>(arg2, 14));
    value10 = U32(load<U8>(arg2, 11));
    value11 = U32(load<S8>(arg2, 10));
    value3 = U32(load<U8>(arg2, 9));
    value5 = U32(load<S8>(arg2, 8));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = (load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422768u)), 0u)) * 2.25;
    value12 = (value5 & 64u) ? 1.15 : 1.0;
    value12 = U32(S32(value5) < 0) ? (value12 * 1.15) : value12;
    value12 = (value3 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 2u) ? (value12 * 1.15) : value12;
    value12 = (value3 & 4u) ? (value12 * 1.15) : value12;
    value12 = U32(S32(value11) < 0) ? (value12 * 1.15) : value12;
    value12 = (value10 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value9 & 1u) ? (value12 * 1.15) : value12;
    store<F32>(frame, 24, (F32(((decimal1 * ((value8 & 64u) ? (value12 * 1.3224999999999998) : value12)) * F64(arg2)))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7258
void localization7258(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    F64 value4 = 0;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6389672u, 0)) & 1u) {
        value3 = load<U32>(6389668u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 107374569293ull);
    word0 = 6389668u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 386893u);
        store<U32>(frame, 16, 25u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6389672u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    value4 = F64((load<F32>(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) << 2) + 4434144u), 0u)));
    store<F32>(frame, 24, (F32(((value4 * value4) * 300.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7262
void localization7262(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6389680u, 0)) & 1u) {
        value3 = load<U32>(6389676u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 115964514541ull);
    word0 = 6389676u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 397549u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6389680u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 100.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7265
void localization7265(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6390552u, 0)) & 1u) {
        value3 = load<U32>(6390548u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 94489679788ull);
    word0 = 6390548u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 399276u);
        store<U32>(frame, 16, 22u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6390552u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422768u)), 0u)) * 7.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7267
void localization7267(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value4 = load<U32>(frame, 40);
    value5 = load<U32>(frame, 32);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 72u) + (value3 << 2)), 0u);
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
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6390560u, 0)) & 1u) {
        value3 = load<U32>(6390556u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 111669547024ull);
    word0 = 6390556u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 397328u);
        store<U32>(frame, 16, 26u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6390560u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 28, 1u);
    store<U8>(frame, 40, 9u);
    store<U32>(frame, 24, (frame + 32u));
    store<U64>(frame, 8, load<U64>(frame, 24));
    store<F32>(frame, 32, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422768u)), 0u)) * 27.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7269
void localization7269(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    F32 value4 = 0;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6377720u, 0)) & 1u) {
        value3 = load<U32>(6377716u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 85899731894ull);
    word0 = 6377716u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 385974u);
        store<U32>(frame, 16, 20u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6377720u, 0, 1u);
done2:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 188);
    value4 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<F32>(frame, 24, value4);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7275
void localization7275(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1;
    F64 value8 = 0, decimal1;
    F32 real1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6390568u, 0)) & 1u) {
        value4 = load<U32>(6390564u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 133144385154ull);
    word0 = 6390564u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 398978u);
        store<U32>(frame, 16, 31u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6390568u, 0, 1u);
done2:;
    value5 = U32(load<U8>(arg2, 5));
    value6 = U32(load<U8>(arg2, 28));
    value7 = U32(load<S8>(arg2, 19));
    value3 = U32(load<U8>(arg2, 16));
    arg2 = U32(load<S8>(arg2, 15));
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    decimal1 = (load<F64>(((value5 << 3) + (value6 ? 4422848u : 4422688u)), 0u)) * 50.0;
    value8 = (arg2 & 8u) ? 1.0625 : 1.0;
    value8 = (arg2 & 16u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 32u) ? (value8 + 0.0625) : value8;
    value8 = (arg2 & 64u) ? (value8 + 0.0625) : value8;
    value8 = U32(S32(arg2) < 0) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 1u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 2u) ? (value8 + 0.0625) : value8;
    value8 = (value3 & 4u) ? (value8 + 0.0625) : value8;
    real1 = F32(((decimal1 * ((value3 & 8u) ? 1.2 : 1.0)) * (U32(S32(value7) < 0) ? (value8 + 0.0625) : value8)));
    store<F32>(frame, 24, real1);
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7279
void localization7279(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6391440u, 0)) & 1u) {
        value3 = load<U32>(6391436u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 94489679269ull);
    word0 = 6391436u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 398757u);
        store<U32>(frame, 32, 22u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6391440u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 64, 10u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F64>(frame, 56, ((F64(S32(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) * 3000u) + 3000u)))) / 1000.0));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6391448u, 0)) & 1u) {
        arg2 = load<U32>(6391444u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 150324248112ull);
    word0 = 6391444u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 392752u);
        store<U32>(frame, 16, 35u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6391448u, 0, 1u);
done6:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 56, 1056964608u);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7284
void localization7284(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F32 real1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6392320u, 0)) & 1u) {
        value3 = load<U32>(6392316u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 120259472327ull);
    word0 = 6392316u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 388039u);
        store<U32>(frame, 32, 28u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6392320u, 0, 1u);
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
    real1 = F32((((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 50.0) * F64(value6)));
    store<F32>(frame, 56, real1);
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6392328u, 0)) & 1u) {
        value3 = load<U32>(6392324u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 120259456658ull);
    word0 = 6392324u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 372370u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6392328u, 0, 1u);
done6:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 9u);
    store<F32>(frame, 56, (F32((arg2 * 10u))));
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7288
void localization7288(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    F64 value12 = 0, decimal1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6393200u, 0)) & 1u) {
        value5 = load<U32>(6393196u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 120259484634ull);
    word0 = 6393196u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 400346u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value5 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6393200u, 0, 1u);
done2:;
    value6 = U32(load<U8>(arg2, 28));
    value3 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 19));
    value8 = U32(load<U8>(arg2, 14));
    value9 = U32(load<U8>(arg2, 11));
    value10 = U32(load<S8>(arg2, 10));
    value4 = U32(load<U8>(arg2, 9));
    arg2 = U32(load<S8>(arg2, 8));
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    value3 = value3 << 3;
    value11 = value3 + 4422848u;
    decimal1 = load<F64>((value6 ? value11 : (value3 + 4422768u)), 0u);
    decimal1 = decimal1 / (load<F64>((value6 ? value11 : (value3 + 4422688u)), 0u));
    value12 = (arg2 & 64u) ? 1.15 : 1.0;
    value12 = U32(S32(arg2) < 0) ? (value12 * 1.15) : value12;
    value12 = (value4 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value4 & 2u) ? (value12 * 1.15) : value12;
    value12 = (value4 & 4u) ? (value12 * 1.15) : value12;
    value12 = U32(S32(value10) < 0) ? (value12 * 1.15) : value12;
    value12 = (value9 & 1u) ? (value12 * 1.15) : value12;
    value12 = (value8 & 1u) ? (value12 * 1.15) : value12;
    store<F32>(frame, 24, (F32((decimal1 * (((value7 & 64u) ? (value12 * 1.3224999999999998) : value12) * 0.35)))));
    localization423(arg1, value5, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7293
void localization7293(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    F32 value8 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value4 = load<U32>(frame, 40);
    value5 = load<U32>(frame, 32);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 72u) + (value3 << 2)), 0u);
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
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6394072u, 0)) & 1u) {
        value3 = load<U32>(6394068u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 115964514078ull);
    word0 = 6394068u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 397086u);
        store<U32>(frame, 16, 27u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6394072u, 0, 1u);
done8:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 28, 1u);
    store<U8>(frame, 40, 9u);
    store<U32>(frame, 24, (frame + 32u));
    store<U64>(frame, 8, load<U64>(frame, 24));
    value8 = F32(S32(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) * 50u) - 160u)));
    store<F32>(frame, 32, (U32(value8 > 0.0f) ? value8 : 0.0f));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7298
void localization7298(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    F64 value9 = 0, decimal1;
    F32 value10 = 0;
    F32 roundedup;
    frame = clientmem::pushframe(144);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6395376u, 0)) & 1u) {
        value4 = load<U32>(6395372u, 0);
        goto done2;
    }
    buffers386((frame + 104u), 124554414961ull);
    word0 = 6395372u;
    if (!load<U8>(frame, 108)) {
        store<U32>(frame, 68, 363377u);
        store<U32>(frame, 64, 29u);
        recordwriters381(376503u, (frame + 64u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 104);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6395376u, 0, 1u);
done2:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 60);
    value10 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 128, 13u);
    store<U32>(frame, 140, 2u);
    store<U8>(frame, 120, 25u);
    store<U8>(frame, 112, 3u);
    store<U32>(frame, 136, (frame + 104u));
    store<U64>(frame, 56, load<U64>(frame, 136));
    word0 = frame;
    roundedup = __builtin_ceilf((20000.0f / value10));
    if (__builtin_fabsf(roundedup) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(roundedup);
        goto done6;
    }
    word1 = 2147483648u;
done6:;
    store<U32>(word0, 104, U32(U32(S32(word1) < 5) ? word1 : 5u));
    localization423(arg1, value4, (frame + 56u));
    if (U32(load<U8>(6395384u, 0)) & 1u) {
        value4 = load<U32>(6395380u, 0);
        goto done8;
    }
    buffers386((frame + 104u), 107374570609ull);
    word0 = 6395380u;
    if (!load<U8>(frame, 108)) {
        store<U32>(frame, 52, 388209u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 104);
done10:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6395384u, 0, 1u);
done8:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 13));
    value3 = U32(load<S8>(arg2, 9));
    store<U8>(frame, 112, 9u);
    store<U32>(frame, 96, (frame + 104u));
    store<U32>(frame, 100, 1u);
    store<U64>(frame, 40, load<U64>(frame, 96));
    decimal1 = (load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422688u)), 0u)) * 30.0;
    value9 = (value3 & 8u) ? 1.15 : 1.0;
    value9 = (value3 & 16u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value3) < 0) ? (value9 * 1.15) : value9;
    value9 = (value5 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value5 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value5) < 0) ? (value9 * 1.15) : value9;
    store<F32>(frame, 104, (F32((decimal1 * ((value8 & 32u) ? (value9 * 1.3224999999999998) : value9)))));
    localization423(arg1, value4, (frame + 40u));
    if (U32(load<U8>(6395392u, 0)) & 1u) {
        value3 = load<U32>(6395388u, 0);
        goto done12;
    }
    buffers386((frame + 104u), 107374579923ull);
    word0 = 6395388u;
    if (!load<U8>(frame, 108)) {
        store<U32>(frame, 36, 397523u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 104);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6395392u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 112, 9u);
    store<U32>(frame, 88, (frame + 104u));
    store<U32>(frame, 92, 1u);
    store<U64>(frame, 24, load<U64>(frame, 88));
    store<F32>(frame, 104, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 30.0))));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6395400u, 0)) & 1u) {
        arg2 = load<U32>(6395396u, 0);
        goto done16;
    }
    buffers386((frame + 104u), 103079598217ull);
    word0 = 6395396u;
    if (!load<U8>(frame, 108)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done18;
    }
    word1 = load<U32>(frame, 104);
done18:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6395400u, 0, 1u);
done16:;
    store<U32>(frame, 84, 1u);
    store<U8>(frame, 112, 10u);
    store<U64>(frame, 104, 4626322717216342016ull);
    store<U32>(frame, 80, (frame + 104u));
    store<U64>(frame, 8, load<U64>(frame, 80));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 144);
}

// 原函式 7309
void localization7309(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word2;
    F32 value5 = 0, real0;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6396704u, 0)) & 1u) {
        value3 = load<U32>(6396700u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 85899732147ull);
    word0 = 6396700u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 386227u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6396704u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F32>(frame, 56, (F32(((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * 0.1))));
    localization423(arg1, value3, (frame + 24u));
    if ((U32(load<U8>(arg2, 5)) << 8) == 1024u) {
        if (U32(load<U8>(6396712u, 0)) & 1u) {
            value3 = load<U32>(6396708u, 0);
            real0 = 0.01f;
            goto done7;
        }
        buffers386((frame + 56u), 133144384224ull);
        word0 = 6396708u;
        if (!load<U8>(frame, 60)) {
            store<U32>(frame, 20, 398048u);
            store<U32>(frame, 16, 31u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done9;
        }
        word1 = load<U32>(frame, 56);
    done9:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6396712u, 0, 1u);
        word2 = (U32(load<U8>(arg2, 5)) << 8) == 1024u;
        real0 = word2 ? 0.009999999776482582f : 0.0f;
    done7:;
        value5 = real0;
        store<U32>(frame, 52, 1u);
        store<U8>(frame, 64, 9u);
        store<F32>(frame, 56, value5);
        store<U32>(frame, 48, (frame + 56u));
        store<U64>(frame, 8, load<U64>(frame, 48));
        localization423(arg1, value3, (frame + 8u));
    }
    clientmem::popframe(frame, 80);
}

// 原函式 7311
void localization7311(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6400176u, 0)) & 1u) {
        value4 = load<U32>(6400172u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 124554452132ull);
    word0 = 6400172u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 400548u);
        store<U32>(frame, 32, 29u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6400176u, 0, 1u);
done2:;
    value3 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F32>(frame, 56, ((F32((((F64(U32(U32(value3 < 8u) ? value3 : 8u))) * 0.25) + 1.25))) + -1.0f));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6400184u, 0)) & 1u) {
        value4 = load<U32>(6400180u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 120259447723ull);
    word0 = 6400180u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 363435u);
        store<U32>(frame, 16, 28u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6400184u, 0, 1u);
done6:;
    value3 = 6u;
    if (U32(load<U8>(arg2, 5)) <= 7u) {
        arg2 = load<U8>(arg2, 5);
        arg2 = U32(arg2 < 7u) ? arg2 : 7u;
        value3 = U32(U32(U32(S32(arg2) > 2) ? arg2 : 2u) - 2u);
    }
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 14u);
    store<U8>(frame, 56, value3);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7312
void localization7312(U32 arg1, U32 arg2) {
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
    if (U32(load<U8>(6400192u, 0)) & 1u) {
        value3 = load<U32>(6400188u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 120259456658ull);
    word0 = 6400188u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 372370u);
        store<U32>(frame, 32, 28u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6400192u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    store<F32>(frame, 64, (F32(((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * 8.0))));
    localization423(arg1, value3, (frame + 24u));
    arg2 = load<U8>(arg2, 5);
    if (U32(U32(arg2 < 8u) ? arg2 : 8u) >= 8u) {
        if (U32(load<U8>(6400200u, 0)) & 1u) {
            value3 = load<U32>(6400196u, 0);
            goto done13;
        }
        buffers386((frame + 64u), 98784649877ull);
        word0 = 6400196u;
        if (!load<U8>(frame, 68)) {
            store<U32>(frame, 20, 402069u);
            store<U32>(frame, 16, 23u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done15;
        }
        word1 = load<U32>(frame, 64);
    done15:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6400200u, 0, 1u);
    done13:;
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 48, 0ull);
        localization423(arg1, value3, (frame + 8u));
    }
    clientmem::popframe(frame, 112);
}

// 原函式 7318
void localization7318(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6400208u, 0)) & 1u) {
        value3 = load<U32>(6400204u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 107374554691ull);
    word0 = 6400204u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 372291u);
        store<U32>(frame, 16, 25u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6400208u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32((((F64(U32(U32(arg2 < 8u) ? arg2 : 8u))) * 0.05) + 0.2))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7327
void localization7327(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word1;
    F64 value9 = 0, decimal1;
    frame = clientmem::pushframe(112);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6402376u, 0)) & 1u) {
        value3 = load<U32>(6402372u, 0);
        goto done2;
    }
    buffers386((frame + 72u), 137439316816ull);
    word0 = 6402372u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 363344u);
        store<U32>(frame, 48, 32u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6402376u, 0, 1u);
done2:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    value4 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 96, 13u);
    store<U32>(frame, 108, 2u);
    store<U8>(frame, 88, 7u);
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 72, value4);
    store<U32>(frame, 104, (frame + 72u));
    store<U64>(frame, 40, load<U64>(frame, 104));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6402384u, 0)) & 1u) {
        value4 = load<U32>(6402380u, 0);
        goto done6;
    }
    buffers386((frame + 72u), 107374570609ull);
    word0 = 6402380u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 388209u);
        store<U32>(frame, 32, 25u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 72);
done8:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6402384u, 0, 1u);
done6:;
    value6 = U32(load<U8>(arg2, 5));
    value7 = U32(load<U8>(arg2, 28));
    value8 = U32(load<U8>(arg2, 19));
    value5 = U32(load<S8>(arg2, 13));
    value3 = U32(load<S8>(arg2, 9));
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    decimal1 = (load<F64>(((value6 << 3) + (value7 ? 4422848u : 4422688u)), 0u)) * 250.0;
    value9 = (value3 & 8u) ? 1.15 : 1.0;
    value9 = (value3 & 16u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value3 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value3) < 0) ? (value9 * 1.15) : value9;
    value9 = (value5 & 32u) ? (value9 * 1.15) : value9;
    value9 = (value5 & 64u) ? (value9 * 1.15) : value9;
    value9 = U32(S32(value5) < 0) ? (value9 * 1.15) : value9;
    store<F32>(frame, 72, (F32((decimal1 * ((value8 & 32u) ? (value9 * 1.3224999999999998) : value9)))));
    localization423(arg1, value4, (frame + 24u));
    if (U32(load<U8>(6402392u, 0)) & 1u) {
        value3 = load<U32>(6402388u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 107374579923ull);
    word0 = 6402388u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 397523u);
        store<U32>(frame, 16, 25u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6402392u, 0, 1u);
done10:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    store<F32>(frame, 72, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 6.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 7336
void localization7336(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6402400u, 0)) & 1u) {
        value3 = load<U32>(6402396u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554448603ull);
    word0 = 6402396u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 397019u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6402400u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 32, 10u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F64>(frame, 24, (1.0 - (F64((F32((powerof(0.75, (F64(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) + 1u)))))))))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7340
void localization7340(U32 arg1, U32 arg2) {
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
    if (U32(load<U8>(6405000u, 0)) & 1u) {
        value3 = load<U32>(6404996u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 137439354788ull);
    word0 = 6404996u;
    if (!load<U8>(frame, 68)) {
        store<U32>(frame, 36, 401316u);
        store<U32>(frame, 32, 32u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 64);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6405000u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 56, (frame + 64u));
    store<U32>(frame, 60, 1u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    store<F32>(frame, 64, ((F32((((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * 0.1) + 1.0))) + -1.0f));
    localization423(arg1, value3, (frame + 24u));
    arg2 = load<U8>(arg2, 5);
    if (U32(U32(arg2 < 8u) ? arg2 : 8u) >= 8u) {
        if (U32(load<U8>(6405008u, 0)) & 1u) {
            value3 = load<U32>(6405004u, 0);
            goto done13;
        }
        buffers386((frame + 64u), 107374584493ull);
        word0 = 6405004u;
        if (!load<U8>(frame, 68)) {
            store<U32>(frame, 20, 402093u);
            store<U32>(frame, 16, 25u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done15;
        }
        word1 = load<U32>(frame, 64);
    done15:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6405008u, 0, 1u);
    done13:;
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 48, 0ull);
        localization423(arg1, value3, (frame + 8u));
    }
    clientmem::popframe(frame, 112);
}

// 原函式 7344
void localization7344(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1, word3;
    F64 value5 = 0;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6405880u, 0)) & 1u) {
        value4 = load<U32>(6405876u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 137439351445ull);
    word0 = 6405876u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 397973u);
        store<U32>(frame, 16, 32u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6405880u, 0, 1u);
done2:;
    word0 = U32(load<U8>(arg2, 5)) << 3;
    word3 = load<U8>(arg2, 28);
    value5 = load<F64>((word0 + (word3 ? 4422848u : 4422688u)), 0u);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    word0 = value3;
    if (word0 < 2u) {
        word0 = value3;
        goto done6;
    }
    if (U32(load<U8>(arg2, 16)) & 32u) {
        word0 = 0u;
        ++value3;
        word1 = value3;
        if (word1 < 2u) goto done6;
    }
    word0 = value3 + ((U32(load<U8>(arg2, 17)) >> 2) & 1u);
done6:;
    value3 = word0;
    arg2 = U32(load<U8>(arg2, 20));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, ((F32((value5 * 14.0))) * (F32((arg2 + value3)))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7365
void localization7365(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    F32 value7 = 0;
    U64 value8 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(128);
    localization1092(arg1, arg2);
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1096810496u);
    indirect488((arg1 + 4u), (frame + 80u));
    value4 = load<U32>(frame, 88);
    value5 = load<U32>(frame, 80);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    arg3 = value4;
    if (value5 & 1u) {
        arg3 = load<U8>(value4, 52);
        if (arg3 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 120u) + (arg3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        arg3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(arg3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 4u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 52, 255u);
        value6 = load<U8>(arg3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 60u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 108, 255u);
        arg3 = arg3 + 112u;
        word0 = arg3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6304984u, 0)) & 1u) {
        arg3 = load<U32>(6304980u, 0);
        goto done8;
    }
    buffers386((frame + 80u), 107374579514ull);
    word0 = 6304980u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 52, 397114u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 80);
done10:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304984u, 0, 1u);
done8:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 88, 9u);
    store<F32>(frame, 80, value7);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 104, 9u);
    store<U32>(frame, 76, 2u);
    store<F32>(frame, 96, (value7 + value7));
    store<U32>(frame, 72, (frame + 80u));
    store<U64>(frame, 40, load<U64>(frame, 72));
    localization490(arg1, arg3, (frame + 40u));
    if (U32(load<U8>(6304992u, 0)) & 1u) {
        arg3 = load<U32>(6304988u, 0);
        goto done12;
    }
    buffers386((frame + 80u), 85899743550ull);
    word0 = 6304988u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 397630u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 80);
done14:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304992u, 0, 1u);
done12:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U32>(frame, 68, 1u);
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 64, (frame + 80u));
    store<U64>(frame, 24, load<U64>(frame, 64));
    store<F32>(frame, 80, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * F64(value7)))));
    localization490(arg1, arg3, (frame + 24u));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 24);
    decimal0 = F64(reinterpret_cast<F32(*)(U32)>(word1)(arg2));
    arg3 = load<U8>(arg2, 5);
    value4 = arg3 << 3;
    arg2 = load<U8>(arg2, 6);
    decimal0 = decimal0 * (load<F64>((arg2 ? (value4 + 4422848u) : (value4 + 4422688u)), 0u));
    arg3 = U32(U32(arg3 < 6u) ? arg3 : 6u) << 3;
    decimal0 = decimal0 + ((load<F64>((arg2 ? (arg3 + 4422848u) : (arg3 + 4422688u)), 0u)) * 0.8);
    value7 = F32(values379(decimal0));
    if (value7 > 0.0f) {
        if (U32(load<U8>(6305000u, 0)) & 1u) {
            arg3 = load<U32>(6304996u, 0);
            goto done17;
        }
        buffers386((frame + 80u), 81604757052ull);
        word0 = 6304996u;
        if (!load<U8>(frame, 84)) {
            store<U32>(frame, 20, 378428u);
            store<U32>(frame, 16, 19u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done19;
        }
        word1 = load<U32>(frame, 80);
    done19:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6305000u, 0, 1u);
    done17:;
        store<U32>(frame, 60, 1u);
        store<U8>(frame, 88, 9u);
        store<F32>(frame, 80, value7);
        store<U32>(frame, 56, (frame + 80u));
        store<U64>(frame, 8, load<U64>(frame, 56));
        localization490(arg1, arg3, (frame + 8u));
    }
    clientmem::popframe(frame, 128);
}

// 原函式 7371
void localization7371(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    F32 value7 = 0;
    U64 value8 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(128);
    localization1092(arg1, arg2);
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1096810496u);
    indirect488((arg1 + 4u), (frame + 80u));
    value4 = load<U32>(frame, 88);
    value5 = load<U32>(frame, 80);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    arg3 = value4;
    if (value5 & 1u) {
        arg3 = load<U8>(value4, 52);
        if (arg3 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 120u) + (arg3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        arg3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(arg3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 4u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 52, 255u);
        value6 = load<U8>(arg3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 60u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 108, 255u);
        arg3 = arg3 + 112u;
        word0 = arg3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6305008u, 0)) & 1u) {
        arg3 = load<U32>(6305004u, 0);
        goto done8;
    }
    buffers386((frame + 80u), 107374579514ull);
    word0 = 6305004u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 52, 397114u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 80);
done10:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6305008u, 0, 1u);
done8:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 88, 9u);
    store<F32>(frame, 80, value7);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 104, 9u);
    store<U32>(frame, 76, 2u);
    store<F32>(frame, 96, (value7 * 1.5f));
    store<U32>(frame, 72, (frame + 80u));
    store<U64>(frame, 40, load<U64>(frame, 72));
    localization490(arg1, arg3, (frame + 40u));
    if (U32(load<U8>(6305016u, 0)) & 1u) {
        arg3 = load<U32>(6305012u, 0);
        goto done12;
    }
    buffers386((frame + 80u), 85899743550ull);
    word0 = 6305012u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 397630u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 80);
done14:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6305016u, 0, 1u);
done12:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U32>(frame, 68, 1u);
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 64, (frame + 80u));
    store<U64>(frame, 24, load<U64>(frame, 64));
    store<F32>(frame, 80, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * F64(value7)))));
    localization490(arg1, arg3, (frame + 24u));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 24);
    decimal0 = F64(reinterpret_cast<F32(*)(U32)>(word1)(arg2));
    arg3 = load<U8>(arg2, 5);
    value4 = arg3 << 3;
    arg2 = load<U8>(arg2, 6);
    decimal0 = decimal0 * (load<F64>((arg2 ? (value4 + 4422848u) : (value4 + 4422688u)), 0u));
    arg3 = U32(U32(arg3 < 6u) ? arg3 : 6u) << 3;
    decimal0 = decimal0 + ((load<F64>((arg2 ? (arg3 + 4422848u) : (arg3 + 4422688u)), 0u)) * 0.8);
    value7 = F32(values379(decimal0));
    if (value7 > 0.0f) {
        if (U32(load<U8>(6305024u, 0)) & 1u) {
            arg3 = load<U32>(6305020u, 0);
            goto done17;
        }
        buffers386((frame + 80u), 81604757052ull);
        word0 = 6305020u;
        if (!load<U8>(frame, 84)) {
            store<U32>(frame, 20, 378428u);
            store<U32>(frame, 16, 19u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done19;
        }
        word1 = load<U32>(frame, 80);
    done19:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6305024u, 0, 1u);
    done17:;
        store<U32>(frame, 60, 1u);
        store<U8>(frame, 88, 9u);
        store<F32>(frame, 80, value7);
        store<U32>(frame, 56, (frame + 80u));
        store<U64>(frame, 8, load<U64>(frame, 56));
        localization490(arg1, arg3, (frame + 8u));
    }
    clientmem::popframe(frame, 128);
}

// 原函式 7393
U32 localization7393() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6371092u, 0)) {
        if (load<U8>(6371100u, 0)) {
            value1 = load<U32>(6371096u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 51540022988ull);
        word0 = 6371096u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 415436u);
            store<U32>(frame, 0, 12u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6371100u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6371076u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6371092u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6371076u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7394
void localization7394(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, decimal0;
    arg3 = clientmem::pushframe(112);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6325860u, 0)) & 1u) {
        value3 = load<U32>(6325856u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 115964505173ull);
    word0 = 6325856u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 52, 388181u);
        store<U32>(arg3, 48, 27u);
        recordwriters381(376503u, (arg3 + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6325860u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value6 = decimal0;
    store<U8>(arg3, 64, 9u);
    store<F32>(arg3, 56, (F32((value6 * 10.0))));
    store<U32>(arg3, 104, (arg3 + 56u));
    store<U32>(arg3, 108, 1u);
    store<U64>(arg3, 40, load<U64>(arg3, 104));
    localization490(arg1, value3, (arg3 + 40u));
    if (U32(load<U8>(6325868u, 0)) & 1u) {
        value3 = load<U32>(6325864u, 0);
        goto done8;
    }
    buffers386((arg3 + 56u), 115964514487ull);
    word0 = 6325864u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 397495u);
        store<U32>(arg3, 32, 27u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 56);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6325868u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 96, (arg3 + 56u));
    store<U32>(arg3, 100, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 96));
    store<F32>(arg3, 56, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 5.0))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6325876u, 0)) & 1u) {
        value3 = load<U32>(6325872u, 0);
        goto done12;
    }
    buffers386((arg3 + 56u), 115964499368ull);
    word0 = 6325872u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 382376u);
        store<U32>(arg3, 16, 27u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(arg3, 56);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6325876u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 80, 9u);
    store<U32>(arg3, 92, 2u);
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 88, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 88));
    value6 = load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(arg3, 72, (F32((value6 * 15.0))));
    store<F32>(arg3, 56, (F32((value6 * 40.0))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 112);
}

// 原函式 7402
void localization7402(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0, decimal0;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6327616u, 0)) & 1u) {
        value3 = load<U32>(6327612u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 111669537794ull);
    word0 = 6327612u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 388098u);
        store<U32>(arg3, 32, 26u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6327616u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value5 = decimal0;
    store<U8>(arg3, 64, 9u);
    store<F32>(arg3, 56, (F32((value5 * 10.0))));
    store<U32>(arg3, 72, (arg3 + 56u));
    store<U32>(arg3, 76, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 72));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6327624u, 0)) & 1u) {
        value3 = load<U32>(6327620u, 0);
        goto done8;
    }
    buffers386((arg3 + 56u), 111669547081ull);
    word0 = 6327620u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 397385u);
        store<U32>(arg3, 16, 26u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 56);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6327624u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U32>(arg3, 52, 1u);
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 48, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 48));
    store<F32>(arg3, 56, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 10.0))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 80);
}

// 原函式 7406
void localization7406(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0, decimal0;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6327632u, 0)) & 1u) {
        value3 = load<U32>(6327628u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 107374570525ull);
    word0 = 6327628u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 388125u);
        store<U32>(arg3, 32, 25u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6327632u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value5 = decimal0;
    store<U8>(arg3, 64, 9u);
    store<F32>(arg3, 56, (F32((value5 * 100.0))));
    store<U32>(arg3, 72, (arg3 + 56u));
    store<U32>(arg3, 76, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 72));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6327640u, 0)) & 1u) {
        value3 = load<U32>(6327636u, 0);
        goto done8;
    }
    buffers386((arg3 + 56u), 107374579812ull);
    word0 = 6327636u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 397412u);
        store<U32>(arg3, 16, 25u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 56);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6327640u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U32>(arg3, 52, 1u);
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 48, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 48));
    store<F32>(arg3, 56, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 10.0))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 80);
}

// 原函式 7411
void localization7411(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6331976u, 0)) & 1u) {
        value3 = load<U32>(6331972u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 98784640032ull);
    word0 = 6331972u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 392224u);
        store<U32>(arg3, 32, 23u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6331976u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 72, (arg3 + 56u));
    store<U32>(arg3, 76, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 72));
    store<F32>(arg3, 56, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 7.0))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6331984u, 0)) & 1u) {
        value3 = load<U32>(6331980u, 0);
        goto done6;
    }
    buffers386((arg3 + 56u), 90194689123ull);
    word0 = 6331980u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 375907u);
        store<U32>(arg3, 16, 21u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(arg3, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6331984u, 0, 1u);
done6:;
    arg2 = U32(load<U16>(arg2, 4));
    store<U32>(arg3, 52, 1u);
    store<U8>(arg3, 64, 3u);
    store<U32>(arg3, 48, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 48));
    store<U32>(arg3, 56, (((arg2 >> 7) & 510u) + 2u));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 80);
}

// 原函式 7424
void localization7424(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6333288u, 0)) & 1u) {
        value3 = load<U32>(6333284u, 0);
        goto done2;
    }
    buffers386((arg3 + 24u), 98784633758ull);
    word0 = 6333284u;
    if (!load<U8>(arg3, 28)) {
        store<U32>(arg3, 20, 385950u);
        store<U32>(arg3, 16, 23u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6333288u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U32>(arg3, 44, 1u);
    store<U8>(arg3, 32, 9u);
    store<U32>(arg3, 40, (arg3 + 24u));
    store<U64>(arg3, 8, load<U64>(arg3, 40));
    store<F32>(arg3, 24, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 7.0))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 48);
}

// 原函式 7426
void localization7426(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0, decimal0;
    arg3 = clientmem::pushframe(96);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6333296u, 0)) & 1u) {
        value3 = load<U32>(6333292u, 0);
        goto done2;
    }
    buffers386((arg3 + 72u), 124554439652ull);
    word0 = 6333292u;
    if (!load<U8>(arg3, 76)) {
        store<U32>(arg3, 52, 388068u);
        store<U32>(arg3, 48, 29u);
        recordwriters381(376503u, (arg3 + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6333296u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value5 = decimal0;
    store<U8>(arg3, 80, 9u);
    store<F32>(arg3, 72, (F32((value5 * 5.0))));
    store<U32>(arg3, 88, (arg3 + 72u));
    store<U32>(arg3, 92, 1u);
    store<U64>(arg3, 40, load<U64>(arg3, 88));
    localization490(arg1, value3, (arg3 + 40u));
    if (U32(load<U8>(6333304u, 0)) & 1u) {
        value3 = load<U32>(6333300u, 0);
        goto done8;
    }
    buffers386((arg3 + 72u), 124554448939ull);
    word0 = 6333300u;
    if (!load<U8>(arg3, 76)) {
        store<U32>(arg3, 36, 397355u);
        store<U32>(arg3, 32, 29u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 72);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6333304u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 80, 9u);
    store<U32>(arg3, 64, (arg3 + 72u));
    store<U32>(arg3, 68, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 64));
    store<F32>(arg3, 72, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 15.0))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6333312u, 0)) & 1u) {
        arg2 = load<U32>(6333308u, 0);
        goto done12;
    }
    buffers386((arg3 + 72u), 94489663650ull);
    word0 = 6333308u;
    if (!load<U8>(arg3, 76)) {
        store<U32>(arg3, 20, 383138u);
        store<U32>(arg3, 16, 22u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(arg3, 72);
done14:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6333312u, 0, 1u);
done12:;
    store<U32>(arg3, 60, 1u);
    store<U8>(arg3, 80, 10u);
    store<U64>(arg3, 72, 4629137466983448576ull);
    store<U32>(arg3, 56, (arg3 + 72u));
    store<U64>(arg3, 8, load<U64>(arg3, 56));
    localization490(arg1, arg2, (arg3 + 8u));
    clientmem::popframe(arg3, 96);
}

// 原函式 7429
U32 localization7429() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6371064u, 0)) {
        if (load<U8>(6371072u, 0)) {
            value1 = load<U32>(6371068u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 73014842698ull);
        word0 = 6371068u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 398666u);
            store<U32>(frame, 0, 17u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6371072u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6371048u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6371064u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6371048u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7430
void localization7430(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6333320u, 0)) & 1u) {
        arg2 = load<U32>(6333316u, 0);
        goto done2;
    }
    buffers386((arg3 + 24u), 90194696741ull);
    word0 = 6333316u;
    if (!load<U8>(arg3, 28)) {
        store<U32>(arg3, 20, 383525u);
        store<U32>(arg3, 16, 21u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6333320u, 0, 1u);
done2:;
    store<U32>(arg3, 44, 1u);
    store<U8>(arg3, 32, 9u);
    store<U32>(arg3, 24, 1063675494u);
    store<U32>(arg3, 40, (arg3 + 24u));
    store<U64>(arg3, 8, load<U64>(arg3, 40));
    localization490(arg1, arg2, (arg3 + 8u));
    clientmem::popframe(arg3, 48);
}

// 原函式 7442
void localization7442(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, decimal0;
    arg3 = clientmem::pushframe(128);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6337216u, 0)) & 1u) {
        value3 = load<U32>(6337212u, 0);
        goto done2;
    }
    buffers386((arg3 + 104u), 124554439819ull);
    word0 = 6337212u;
    if (!load<U8>(arg3, 108)) {
        store<U32>(arg3, 68, 388235u);
        store<U32>(arg3, 64, 29u);
        recordwriters381(376503u, (arg3 + 64u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 104);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6337216u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value6 = decimal0;
    store<U8>(arg3, 112, 9u);
    store<F32>(arg3, 104, (F32((value6 * 5.0))));
    store<U32>(arg3, 120, (arg3 + 104u));
    store<U32>(arg3, 124, 1u);
    store<U64>(arg3, 56, load<U64>(arg3, 120));
    localization490(arg1, value3, (arg3 + 56u));
    if (U32(load<U8>(6337224u, 0)) & 1u) {
        value3 = load<U32>(6337220u, 0);
        goto done8;
    }
    buffers386((arg3 + 104u), 124554449161ull);
    word0 = 6337220u;
    if (!load<U8>(arg3, 108)) {
        store<U32>(arg3, 52, 397577u);
        store<U32>(arg3, 48, 29u);
        recordwriters381(376503u, (arg3 + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 104);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6337224u, 0, 1u);
done8:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 112, 9u);
    store<U32>(arg3, 96, (arg3 + 104u));
    store<U32>(arg3, 100, 1u);
    store<U64>(arg3, 40, load<U64>(arg3, 96));
    value6 = load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u);
    store<F32>(arg3, 104, (F32((value6 + value6))));
    localization490(arg1, value3, (arg3 + 40u));
    if (U32(load<U8>(6337232u, 0)) & 1u) {
        value3 = load<U32>(6337228u, 0);
        goto done12;
    }
    buffers386((arg3 + 104u), 107374575406ull);
    word0 = 6337228u;
    if (!load<U8>(arg3, 108)) {
        store<U32>(arg3, 36, 393006u);
        store<U32>(arg3, 32, 25u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(arg3, 104);
done14:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6337232u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 112, 9u);
    store<U32>(arg3, 88, (arg3 + 104u));
    store<U32>(arg3, 92, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 88));
    store<F32>(arg3, 104, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * -4.0))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6337240u, 0)) & 1u) {
        arg2 = load<U32>(6337236u, 0);
        goto done16;
    }
    buffers386((arg3 + 104u), 94489663650ull);
    word0 = 6337236u;
    if (!load<U8>(arg3, 108)) {
        store<U32>(arg3, 20, 383138u);
        store<U32>(arg3, 16, 22u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done18;
    }
    word1 = load<U32>(arg3, 104);
done18:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6337240u, 0, 1u);
done16:;
    store<U32>(arg3, 84, 1u);
    store<U8>(arg3, 112, 10u);
    store<U64>(arg3, 104, 4621819117588971520ull);
    store<U32>(arg3, 80, (arg3 + 104u));
    store<U64>(arg3, 8, load<U64>(arg3, 80));
    localization490(arg1, arg2, (arg3 + 8u));
    clientmem::popframe(arg3, 128);
}

// 原函式 7447
void localization7447(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    if (((U32(load<U8>(arg2, 4)) - 45u) & 255u) <= 3u) {
        if (U32(load<U8>(6340704u, 0)) & 1u) {
            arg2 = load<U32>(6340700u, 0);
            goto done3;
        }
        buffers386((arg3 + 40u), 133144369056ull);
        word0 = 6340700u;
        if (!load<U8>(arg3, 44)) {
            store<U32>(arg3, 20, 382880u);
            store<U32>(arg3, 16, 31u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 40);
    done5:;
        arg2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6340704u, 0, 1u);
    done3:;
        store<U64>(arg3, 8, 0ull);
        store<U64>(arg3, 32, 0ull);
        localization490(arg1, arg2, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 48);
}

// 原函式 7461
void localization7461(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    F32 value7 = 0;
    U64 value8 = 0;
    F64 decimal0;
    frame = clientmem::pushframe(128);
    localization1092(arg1, arg2);
    store<U8>(frame, 100, 0u);
    store<U64>(frame, 80, 0ull);
    store<U64>(frame, 85, 0ull);
    store<U16>(frame, 108, 2u);
    store<U32>(frame, 104, 1096810496u);
    indirect488((arg1 + 4u), (frame + 80u));
    value4 = load<U32>(frame, 88);
    value5 = load<U32>(frame, 80);
    if (!value5) goto done2;
    value8 = load<U64>(4429136u, 0);
    arg3 = value4;
    if (value5 & 1u) {
        arg3 = load<U8>(value4, 52);
        if (arg3 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 120u) + (arg3 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value4, 52, 255u);
        arg3 = value4 + 56u;
    }
    if (!((value5 - 1u) & 536870911u)) goto done2;
    value5 = value4 + (value5 * 56u);
    do {
        value6 = load<U8>(arg3, 52);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 4u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 52, 255u);
        value6 = load<U8>(arg3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 120, value8);
            word0 = frame + 112u;
            word1 = arg3 + 60u;
            word2 = load<U32>(((frame + 120u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(arg3, 108, 255u);
        arg3 = arg3 + 112u;
        word0 = arg3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6340712u, 0)) & 1u) {
        arg3 = load<U32>(6340708u, 0);
        goto done8;
    }
    buffers386((frame + 80u), 107374579514ull);
    word0 = 6340708u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 52, 397114u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 80);
done10:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6340712u, 0, 1u);
done8:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 88, 9u);
    store<F32>(frame, 80, value7);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 12);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 104, 9u);
    store<U32>(frame, 76, 2u);
    store<F32>(frame, 96, (value7 + value7));
    store<U32>(frame, 72, (frame + 80u));
    store<U64>(frame, 40, load<U64>(frame, 72));
    localization490(arg1, arg3, (frame + 40u));
    if (U32(load<U8>(6340720u, 0)) & 1u) {
        arg3 = load<U32>(6340716u, 0);
        goto done12;
    }
    buffers386((frame + 80u), 85899743550ull);
    word0 = 6340716u;
    if (!load<U8>(frame, 84)) {
        store<U32>(frame, 36, 397630u);
        store<U32>(frame, 32, 20u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done14;
    }
    word1 = load<U32>(frame, 80);
done14:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6340720u, 0, 1u);
done12:;
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 16);
    value7 = reinterpret_cast<F32(*)(U32)>(word1)(arg2);
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U32>(frame, 68, 1u);
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 64, (frame + 80u));
    store<U64>(frame, 24, load<U64>(frame, 64));
    store<F32>(frame, 80, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * F64(value7)))));
    localization490(arg1, arg3, (frame + 24u));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 24);
    decimal0 = F64(reinterpret_cast<F32(*)(U32)>(word1)(arg2));
    arg3 = load<U8>(arg2, 5);
    value4 = arg3 << 3;
    arg2 = load<U8>(arg2, 6);
    decimal0 = decimal0 * (load<F64>((arg2 ? (value4 + 4422848u) : (value4 + 4422688u)), 0u));
    arg3 = U32(U32(arg3 < 6u) ? arg3 : 6u) << 3;
    decimal0 = decimal0 + ((load<F64>((arg2 ? (arg3 + 4422848u) : (arg3 + 4422688u)), 0u)) * 0.8);
    value7 = F32(values379(decimal0));
    if (value7 > 0.0f) {
        if (U32(load<U8>(6340728u, 0)) & 1u) {
            arg3 = load<U32>(6340724u, 0);
            goto done17;
        }
        buffers386((frame + 80u), 81604757052ull);
        word0 = 6340724u;
        if (!load<U8>(frame, 84)) {
            store<U32>(frame, 20, 378428u);
            store<U32>(frame, 16, 19u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done19;
        }
        word1 = load<U32>(frame, 80);
    done19:;
        arg3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6340728u, 0, 1u);
    done17:;
        store<U32>(frame, 60, 1u);
        store<U8>(frame, 88, 9u);
        store<F32>(frame, 80, value7);
        store<U32>(frame, 56, (frame + 80u));
        store<U64>(frame, 8, load<U64>(frame, 56));
        localization490(arg1, arg3, (frame + 8u));
    }
    clientmem::popframe(frame, 128);
}

// 原函式 7471
U32 localization7471() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6371036u, 0)) {
        if (load<U8>(6371044u, 0)) {
            value1 = load<U32>(6371040u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 77309807482ull);
        word0 = 6371040u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 396154u);
            store<U32>(frame, 0, 18u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6371044u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6371020u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6371036u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6371020u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7499
void localization7499(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6344204u, 0)) & 1u) {
        value3 = load<U32>(6344200u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 98784640032ull);
    word0 = 6344200u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 392224u);
        store<U32>(arg3, 32, 23u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6344204u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 6));
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 72, (arg3 + 56u));
    store<U32>(arg3, 76, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 72));
    store<F32>(arg3, 56, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 13.0))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6344212u, 0)) & 1u) {
        value3 = load<U32>(6344208u, 0);
        goto done6;
    }
    buffers386((arg3 + 56u), 90194689123ull);
    word0 = 6344208u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 375907u);
        store<U32>(arg3, 16, 21u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(arg3, 56);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6344212u, 0, 1u);
done6:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(arg3, 52, 1u);
    store<U8>(arg3, 64, 3u);
    store<U32>(arg3, 56, (arg2 + 5u));
    store<U32>(arg3, 48, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 48));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 80);
}

// 原函式 7505
void localization7505(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(arg2, 5)) >= 7u) {
        if (U32(load<U8>(6344252u, 0)) & 1u) {
            value3 = load<U32>(6344248u, 0);
            goto done3;
        }
        buffers386((arg3 + 48u), 94489652736ull);
        word0 = 6344248u;
        if (!load<U8>(arg3, 52)) {
            store<U32>(arg3, 36, 372224u);
            store<U32>(arg3, 32, 22u);
            recordwriters381(376503u, (arg3 + 32u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 48);
    done5:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6344252u, 0, 1u);
    done3:;
        store<U64>(arg3, 24, 0ull);
        store<U64>(arg3, 72, 0ull);
        localization490(arg1, value3, (arg3 + 24u));
        if (U32(load<U8>(6344260u, 0)) & 1u) {
            value3 = load<U32>(6344256u, 0);
            goto done7;
        }
        buffers386((arg3 + 48u), 124554450594ull);
        word0 = 6344256u;
        if (!load<U8>(arg3, 52)) {
            store<U32>(arg3, 20, 399010u);
            store<U32>(arg3, 16, 29u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done9;
        }
        word1 = load<U32>(arg3, 48);
    done9:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6344260u, 0, 1u);
    done7:;
        value4 = U32(load<U8>(arg2, 5));
        arg2 = U32(load<U8>(arg2, 6));
        store<U32>(arg3, 68, 1u);
        store<U8>(arg3, 56, 9u);
        store<U32>(arg3, 64, (arg3 + 48u));
        store<U64>(arg3, 8, load<U64>(arg3, 64));
        store<F32>(arg3, 48, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 35.0))));
        localization490(arg1, value3, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 80);
}

// 原函式 7519
U32 localization7519() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6371008u, 0)) {
        if (load<U8>(6371016u, 0)) {
            value1 = load<U32>(6371012u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 55834970901ull);
        word0 = 6371012u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 396053u);
            store<U32>(frame, 0, 13u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6371016u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370992u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6371008u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370992u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7530
void localization7530(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F64 value6 = 0, decimal0, decimal1;
    arg3 = clientmem::pushframe(80);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6313740u, 0)) & 1u) {
        value3 = load<U32>(6313736u, 0);
        goto done2;
    }
    buffers386((arg3 + 56u), 115964505173ull);
    word0 = 6313736u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 36, 388181u);
        store<U32>(arg3, 32, 27u);
        recordwriters381(376503u, (arg3 + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6313740u, 0, 1u);
done2:;
    value5 = load<U16>(arg2, 4);
    value4 = value5 >> 8;
    if (load<U8>(arg2, 6)) {
        decimal0 = load<F64>(((value4 << 3) + 4422848u), 0u);
        decimal0 = powerof(decimal0, 1.3);
        goto done6;
    }
    decimal0 = load<F64>(((value4 << 3) + 444432u), 0u);
done6:;
    value6 = decimal0;
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 72, (arg3 + 56u));
    store<U32>(arg3, 76, 1u);
    store<U64>(arg3, 24, load<U64>(arg3, 72));
    store<F32>(arg3, 56, (F32(((U32((value5 & 255u) == 61u) ? 5.0 : 10.0) * value6))));
    localization490(arg1, value3, (arg3 + 24u));
    if (U32(load<U8>(6313748u, 0)) & 1u) {
        value3 = load<U32>(6313744u, 0);
        goto done8;
    }
    buffers386((arg3 + 56u), 115964514487ull);
    word0 = 6313744u;
    if (!load<U8>(arg3, 60)) {
        store<U32>(arg3, 20, 397495u);
        store<U32>(arg3, 16, 27u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(arg3, 56);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6313748u, 0, 1u);
done8:;
    value4 = U32(load<U16>(arg2, 4));
    arg2 = U32(load<U8>(arg2, 6));
    store<U32>(arg3, 52, 1u);
    store<U8>(arg3, 64, 9u);
    store<U32>(arg3, 48, (arg3 + 56u));
    store<U64>(arg3, 8, load<U64>(arg3, 48));
    decimal1 = load<F64>((((value4 >> 5) & 2040u) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(arg3, 56, (F32((decimal1 * (U32((value4 & 255u) == 61u) ? 5.0 : 10.0)))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 80);
}

// 原函式 7539
void localization7539(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    F64 value5 = 0;
    arg3 = stackptr + 4294967232u;
    stackptr = arg3;
    localization598(arg1, arg2, arg3);
    value4 = load<U16>(arg2, 4);
    value3 = value4 & 255u;
    if (!U32(U32(value3 != 58u) & U32(value3 != 21u))) {
        if (U32(load<U8>(6324988u, 0)) & 1u) {
            value3 = load<U32>(6324984u, 0);
            goto done3;
        }
        buffers386((arg3 + 24u), 85899728391ull);
        word0 = 6324984u;
        if (!load<U8>(arg3, 28)) {
            store<U32>(arg3, 20, 382471u);
            store<U32>(arg3, 16, 20u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 24);
    done5:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6324988u, 0, 1u);
        value4 = U32(load<U16>(arg2, 4));
    done3:;
        arg2 = U32(load<U8>(arg2, 6));
        store<U8>(arg3, 48, 9u);
        store<U32>(arg3, 60, 2u);
        store<U8>(arg3, 32, 9u);
        store<U32>(arg3, 56, (arg3 + 24u));
        store<U64>(arg3, 8, load<U64>(arg3, 56));
        value5 = load<F64>((((value4 & 65280u) >> 5) + (arg2 ? 4422848u : 4422688u)), 0u);
        arg2 = (value4 & 255u) == 58u;
        store<F32>(arg3, 40, (F32((value5 * (arg2 ? 30.0 : 15.0)))));
        store<F32>(arg3, 24, (F32((value5 * (arg2 ? 80.0 : 40.0)))));
        localization490(arg1, value3, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 64);
}

// 原函式 7557
U32 localization7557() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370980u, 0)) {
        if (load<U8>(6370988u, 0)) {
            value1 = load<U32>(6370984u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 81604774456ull);
        word0 = 6370984u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 395832u);
            store<U32>(frame, 0, 19u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370988u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370964u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370980u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370964u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7570
void localization7570(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    F32 real1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    value3 = load<U16>(arg2, 4);
    if ((value3 & 255u) == 74u) {
        if (U32(load<U8>(6327648u, 0)) & 1u) {
            value4 = load<U32>(6327644u, 0);
            goto done3;
        }
        buffers386((arg3 + 24u), 167504116898ull);
        word0 = 6327644u;
        if (!load<U8>(arg3, 28)) {
            store<U32>(arg3, 20, 392354u);
            store<U32>(arg3, 16, 39u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 24);
    done5:;
        value4 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6327648u, 0, 1u);
        value3 = U32(load<U16>(arg2, 4));
    done3:;
        arg2 = U32(load<U8>(arg2, 6));
        store<U32>(arg3, 44, 1u);
        store<U8>(arg3, 32, 9u);
        store<U32>(arg3, 40, (arg3 + 24u));
        store<U64>(arg3, 8, load<U64>(arg3, 40));
        real1 = F32(((load<F64>((((value3 & 65280u) >> 5) + (arg2 ? 4422848u : 4422688u)), 0u)) * 5.0));
        store<F32>(arg3, 24, real1);
        localization490(arg1, value4, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 48);
}

// 原函式 7578
U32 localization7578() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370952u, 0)) {
        if (load<U8>(6370960u, 0)) {
            value1 = load<U32>(6370956u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 60129938402ull);
        word0 = 6370956u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 396258u);
            store<U32>(frame, 0, 14u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370960u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370936u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370952u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370936u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7609
U32 localization7609() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370924u, 0)) {
        if (load<U8>(6370932u, 0)) {
            value1 = load<U32>(6370928u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 90194709199ull);
        word0 = 6370928u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 395983u);
            store<U32>(frame, 0, 21u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370932u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370908u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370924u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370908u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7629
void localization7629(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    if (U32(load<U8>(6356804u, 0)) & 1u) {
        value3 = load<U32>(6356800u, 0);
        goto done2;
    }
    buffers386((arg3 + 24u), 124554450594ull);
    word0 = 6356800u;
    if (!load<U8>(arg3, 28)) {
        store<U32>(arg3, 20, 399010u);
        store<U32>(arg3, 16, 29u);
        recordwriters381(376503u, (arg3 + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(arg3, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6356804u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 6));
    store<U32>(arg3, 44, 1u);
    store<U8>(arg3, 32, 9u);
    store<U32>(arg3, 40, (arg3 + 24u));
    store<U64>(arg3, 8, load<U64>(arg3, 40));
    store<F32>(arg3, 24, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * 15.0))));
    localization490(arg1, value3, (arg3 + 8u));
    clientmem::popframe(arg3, 48);
}

// 原函式 7641
U32 localization7641() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370824u, 0)) {
        if (load<U8>(6370832u, 0)) {
            value1 = load<U32>(6370828u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 60129938227ull);
        word0 = 6370828u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 396083u);
            store<U32>(frame, 0, 14u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370832u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370808u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370824u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370808u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7651
void localization7651(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    arg3 = clientmem::pushframe(96);
    localization598(arg1, arg2, arg3);
    value3 = load<U16>(arg2, 4);
    value4 = value3 >> 8;
    if (((value3 - 77u) & 255u) <= 1u) {
        if (U32(load<U8>(6307648u, 0)) & 1u) {
            value3 = load<U32>(6307644u, 0);
            goto done3;
        }
        buffers386((arg3 + 72u), 120259467372ull);
        word0 = 6307644u;
        if (!load<U8>(arg3, 76)) {
            store<U32>(arg3, 52, 383084u);
            store<U32>(arg3, 48, 28u);
            recordwriters381(376503u, (arg3 + 48u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 72);
    done5:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6307648u, 0, 1u);
        value4 = U32(load<U8>(arg2, 5));
    done3:;
        store<U32>(arg3, 92, 1u);
        store<U8>(arg3, 80, 9u);
        store<U32>(arg3, 88, (arg3 + 72u));
        store<U64>(arg3, 40, load<U64>(arg3, 88));
        store<F32>(arg3, 72, ((F32(S32(((value4 * 1000u) + 1000u)))) / 1000.0f));
        localization490(arg1, value3, (arg3 + 40u));
        value3 = load<U16>(arg2, 4);
        value4 = value3 >> 8;
    }
    if ((value3 & 255u) == 67u) {
        if (U32(load<U8>(6307656u, 0)) & 1u) {
            value3 = load<U32>(6307652u, 0);
            word0 = U32(value4 > 6u) ? 15u : 3u;
            goto done8;
        }
        buffers386((arg3 + 72u), 90194689051ull);
        word0 = 6307652u;
        if (!load<U8>(arg3, 76)) {
            store<U32>(arg3, 36, 375835u);
            store<U32>(arg3, 32, 21u);
            recordwriters381(376503u, (arg3 + 32u));
            word1 = 0u;
            goto done10;
        }
        word1 = load<U32>(arg3, 72);
    done10:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6307656u, 0, 1u);
        word0 = 0u;
        value4 = load<U16>(arg2, 4);
        if ((value4 & 255u) != 67u) goto done8;
        word0 = U32(((value4 & 65280u) >> 8) > 6u) ? 15u : 3u;
    done8:;
        value4 = word0;
        store<U8>(arg3, 80, 3u);
        store<U32>(arg3, 72, value4);
        store<U32>(arg3, 64, (arg3 + 72u));
        store<U32>(arg3, 68, 1u);
        store<U64>(arg3, 24, load<U64>(arg3, 64));
        localization490(arg1, value3, (arg3 + 24u));
        if (U32(load<U8>(6307664u, 0)) & 1u) {
            value3 = load<U32>(6307660u, 0);
            goto done12;
        }
        buffers386((arg3 + 72u), 94489666253ull);
        word0 = 6307660u;
        if (!load<U8>(arg3, 76)) {
            store<U32>(arg3, 20, 385741u);
            store<U32>(arg3, 16, 22u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done14;
        }
        word1 = load<U32>(arg3, 72);
    done14:;
        value3 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6307664u, 0, 1u);
    done12:;
        arg2 = U32(load<U8>(arg2, 4));
        store<U32>(arg3, 60, 1u);
        store<U8>(arg3, 80, 10u);
        store<F64>(arg3, 72, (U32(arg2 == 67u) ? 1.0 : 0.0));
        store<U32>(arg3, 56, (arg3 + 72u));
        store<U64>(arg3, 8, load<U64>(arg3, 56));
        localization490(arg1, value3, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 96);
}

// 原函式 7662
void localization7662(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word3;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, real0, real2, real3;
    F64 value20 = 0, decimal1;
    F64 time_ms;
    F64 time_ms2;
    F64 time_ms3;
    value2 = stackptr + 4294967232u;
    stackptr = value2;
    store<U64>(value2, 40, load<U64>(arg1, 16));
    store<U64>(value2, 32, load<U64>(arg1, 8));
    store<U64>(value2, 24, load<U64>(arg1, 0));
    value13 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value8 = load<F32>(arg1, 20);
    value19 = load<F32>(arg1, 4);
    value14 = value19 * 0.0f;
    value10 = load<F32>(arg1, 12);
    value15 = value10 * 0.0f;
    value16 = value8 + (value14 + value15);
    store<F32>(arg1, 20, value16);
    value7 = load<F32>(arg1, 16);
    value11 = load<F32>(arg1, 0);
    value17 = value11 * 0.0f;
    value9 = load<F32>(arg1, 8);
    value12 = value9 * 0.0f;
    value18 = value7 + (value17 + value12);
    store<F32>(arg1, 16, value18);
    value8 = value8 * 0.0f;
    real3 = value10;
    value10 = (value13 * 50.0f) / 60.0f;
    value13 = value8 + (value14 + (real3 * value10));
    store<F32>(arg1, 12, value13);
    value7 = value7 * 0.0f;
    value14 = value7 + (value17 + (value9 * value10));
    store<F32>(arg1, 8, value14);
    value9 = value8 + ((value19 * value10) + value15);
    store<F32>(arg1, 4, value9);
    value11 = value7 + ((value11 * value10) + value12);
    store<F32>(arg1, 0, value11);
    if (!load<U8>(5453852u, 0)) {
        store<U8>(value2, 22, 255u);
        store<U8>(value2, 50, 255u);
        store<U16>(value2, 48, 65535u);
        store<U16>(value2, 20, 65535u);
        browserhooks1257(5453388u, 1438814373222ull, (value2 + 20u));
        store<U8>(5453852u, 0, 1u);
        value16 = load<F32>(arg1, 20);
        value13 = load<F32>(arg1, 12);
        value18 = load<F32>(arg1, 16);
        value14 = load<F32>(arg1, 8);
        value11 = load<F32>(arg1, 0);
        value9 = load<F32>(arg1, 4);
    }
    store<U8>(arg1, 48, 1u);
    value12 = value9 * 0.0f;
    value8 = value13 * 0.0f;
    value17 = value16 + (value12 + value8);
    value7 = value16 * 0.0f;
    value10 = value7 + ((value9 * 0.001953125f) + value8);
    value15 = value7 + (value12 + (value13 * 0.001953125f));
    store<F32>(arg1, 20, (value17 + ((value10 * -256.0f) + (value15 * -256.0f))));
    value9 = value11 * 0.0f;
    value8 = value14 * 0.0f;
    value12 = value18 + (value9 + value8);
    value7 = value18 * 0.0f;
    value11 = value7 + ((value11 * 0.001953125f) + value8);
    value9 = value7 + (value9 + (value14 * 0.001953125f));
    store<F32>(arg1, 16, (value12 + ((value11 * -256.0f) + (value9 * -256.0f))));
    value8 = value17 * 0.0f;
    store<F32>(arg1, 12, (value8 + ((value10 * 0.0f) + value15)));
    value7 = value12 * 0.0f;
    store<F32>(arg1, 8, (value7 + ((value11 * 0.0f) + value9)));
    store<F32>(arg1, 4, (value8 + (value10 + (value15 * 0.0f))));
    store<F32>(arg1, 0, (value7 + (value11 + (value9 * 0.0f))));
    store<U32>(value2, 60, 5453388u);
    store<U32>(value2, 56, 5453816u);
    paths787(5453820u, arg1, (value2 + 56u));
    store<U64>(arg1, 16, load<U64>(value2, 40));
    store<U64>(arg1, 8, load<U64>(value2, 32));
    store<U64>(arg1, 0, load<U64>(value2, 24));
    store<U8>(arg1, 48, 1u);
    if (load<U8>(arg2, 29)) goto done4;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6241332u, 0)) goto done4;
    if (!load<U8>(5650640u, 0)) {
        browserhooks786();
        store<U8>(5650640u, 0, 1u);
    }
    if (load<U8>(5650632u, 0)) goto done4;
    paths763(arg1, (arg2 + 12u));
    if (!load<U8>(6370884u, 0)) {
        if (load<U8>(6370904u, 0)) {
            value4 = load<U32>(6370900u, 0);
            goto done8;
        }
        buffers386((value2 + 24u), 73014824308ull);
        word0 = 6370900u;
        if (!load<U8>(value2, 28)) {
            store<U32>(value2, 4, 380276u);
            store<U32>(value2, 0, 17u);
            recordwriters381(376503u, value2);
            word1 = 0u;
            goto done10;
        }
        word1 = load<U32>(value2, 24);
    done10:;
        value4 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370904u, 0, 1u);
    done8:;
        formatlabel((value2 + 24u), value4, 0ull, 1u);
        store<U8>(6370852u, 0, 0u);
        store<U8>(6370844u, 0, 0u);
        store<U8>(6370840u, 0, 0u);
        store<U8>(6370836u, 0, 0u);
        value3 = load<U32>(value2, 28);
        if (value3 >= 4294967280u) goto done3;
        value6 = load<U32>(value2, 24);
        if (value3 >= 11u) {
            value4 = (value3 + 16u) & 4294967280u;
            value5 = newblock(value4);
            store<U32>(6370864u, 0, (value4 | 2147483648u));
            store<U32>(6370856u, 0, value5);
            store<U32>(6370860u, 0, value3);
            goto done13;
        }
        store<U8>(6370867u, 0, value3);
        value5 = 6370856u;
        if (value3) {
        done13:;
            word0 = copymemory(value5, value6, value3);
        }
        store<U8>((value3 + value5), 0u, 0u);
        store<U64>(6370876u, 0, 4719772410523796111ull);
        store<U32>(6370868u, 0, 16777215u);
        store<U16>(6370872u, 0, 0u);
        store<U8>(6370884u, 0, 1u);
    }
    if (!load<U8>(6370896u, 0)) {
        time_ms = clockms();
        store<U8>(6370896u, 0, 1u);
        store<F64>(6370888u, 0, time_ms);
    }
    time_ms2 = clockms();
    if ((time_ms2 - load<F64>(6370888u, 0)) > 4000.0) {
        time_ms3 = clockms();
        store<U64>(4611336u, 0, 0ull);
        store<F64>(6370888u, 0, time_ms3);
    }
    clientstate::ensurediscovery();
    if (!clientstate::discoveryactive::get()) goto done19;
    if (load<U32>(5662388u, 0) < 26u) goto done19;
    if (U32(load<U8>(6370868u, 0)) != 255u) goto done20;
    if (U32(load<U8>(6370869u, 0)) != 51u) goto done20;
    if (U32(load<U8>(6370870u, 0)) == 51u) goto done19;
done20:;
    store<U8>(6370870u, 0, 51u);
    store<U16>(6370868u, 0, 13311u);
    if (load<U8>(6370840u, 0)) {
        store<U8>(6370840u, 0, 0u);
    }
    if (!load<U8>(6370852u, 0)) goto done19;
    store<U8>(6370852u, 0, 0u);
done19:;
    decimal1 = load<F64>(4611336u, 0);
    decimal1 = decimal1 + (load<F64>(arg2, 0) / 500.0);
    value20 = __builtin_wasm_min_f64(decimal1, 1.0);
    store<F64>(4611336u, 0, value20);
    real0 = load<F32>(arg2, 12);
    value12 = real0 + (load<F32>(arg2, 20) * 0.5f);
    value8 = paths389(6370836u);
    real0 = load<F32>(6370880u, 0);
    value7 = real0 * load<F32>(6370876u, 0);
    value7 = value7 + value7;
    if (__builtin_fabsf(value7) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value7);
        goto done22;
    }
    word0 = 2147483648u;
done22:;
    value4 = word0;
    value7 = load<F32>(arg2, 32);
    value20 = value20 * 3.141592653589793;
    value20 = (trigsine(((value20 + value20) * 4.0))) * 0.05;
    word0 = 6370836u;
    word1 = arg1;
    if (((((value8 + (F32(S32((value4 << 1))))) * 0.5f) + 10.0f) - value7) > value12) {
        real2 = paths389(6370836u);
        real3 = load<F32>(6370880u, 0);
        value7 = real3 * load<F32>(6370876u, 0);
        value7 = value7 + value7;
        if (__builtin_fabsf(value7) < 2147483648.0f) {
            word3 = __builtin_wasm_trunc_s_i32_f32(value7);
            goto done25;
        }
        word3 = 2147483648u;
    done25:;
        real2 = (((real2 + (F32(S32((word3 << 1))))) * 0.5f) + 10.0f) - load<F32>(arg2, 32);
        goto done24;
    }
    real2 = value12;
done24:;
    real3 = load<F32>(arg2, 16);
    mathusers987(word0, word1, real2, ((real3 + load<F32>(arg2, 24)) + 20.0f), F32(value20));
done4:;
    clientmem::popframe(value2, 64);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7669
U32 localization7669() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370788u, 0)) {
        if (load<U8>(6370796u, 0)) {
            value1 = load<U32>(6370792u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 73014840037ull);
        word0 = 6370792u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 396005u);
            store<U32>(frame, 0, 17u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370796u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370772u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370788u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370772u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7671
void localization7671(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    arg3 = clientmem::pushframe(48);
    localization598(arg1, arg2, arg3);
    if (((U32(load<U8>(arg2, 4)) - 45u) & 255u) <= 3u) {
        if (U32(load<U8>(6307628u, 0)) & 1u) {
            arg2 = load<U32>(6307624u, 0);
            goto done3;
        }
        buffers386((arg3 + 40u), 133144369056ull);
        word0 = 6307624u;
        if (!load<U8>(arg3, 44)) {
            store<U32>(arg3, 20, 382880u);
            store<U32>(arg3, 16, 31u);
            recordwriters381(376503u, (arg3 + 16u));
            word1 = 0u;
            goto done5;
        }
        word1 = load<U32>(arg3, 40);
    done5:;
        arg2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6307628u, 0, 1u);
    done3:;
        store<U64>(arg3, 8, 0ull);
        store<U64>(arg3, 32, 0ull);
        localization490(arg1, arg2, (arg3 + 8u));
    }
    clientmem::popframe(arg3, 48);
}

// 原函式 7748
U32 localization7748() {
    U32 frame = 0, value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(80);
    if (!load<U8>(6370732u, 0)) {
        if (load<U8>(6370740u, 0)) {
            value1 = load<U32>(6370736u, 0);
            goto done4;
        }
        buffers386((frame + 24u), 64424905292ull);
        word0 = 6370736u;
        if (!load<U8>(frame, 28)) {
            store<U32>(frame, 4, 395852u);
            store<U32>(frame, 0, 15u);
            recordwriters381(376503u, frame);
            word1 = 0u;
            goto done6;
        }
        word1 = load<U32>(frame, 24);
    done6:;
        value1 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6370740u, 0, 1u);
    done4:;
        formatlabel((frame + 16u), value1, 0ull, 1u);
        store<U8>(frame, 40, 0u);
        store<U8>(frame, 32, 0u);
        store<U8>(frame, 28, 0u);
        store<U8>(frame, 24, 0u);
        value1 = load<U32>(frame, 20);
        if (value1 >= 4294967280u) goto done2;
        value3 = load<U32>(frame, 16);
        if (value1 >= 11u) {
            value4 = (value1 + 16u) & 4294967280u;
            value2 = newblock(value4);
            store<U32>(frame, 52, (value4 | 2147483648u));
            store<U32>(frame, 48, value1);
            store<U32>(frame, 44, value2);
            goto done9;
        }
        value2 = frame + 44u;
        store<U8>(frame, 55, value1);
        if (value1) {
        done9:;
            word0 = copymemory(value2, value3, value1);
        }
        store<U8>((value1 + value2), 0u, 0u);
        store<U16>(frame, 60, 0u);
        store<U64>(frame, 64, 4719772410523796111ull);
        store<U32>(frame, 56, 16777215u);
        store<U32>(frame, 76, 1u);
        store<U32>(frame, 72, (frame + 24u));
        word0 = indirect625(6370716u, (frame + 72u));
        textview{frame, 44}.release();
        store<U8>(6370732u, 0, 1u);
    }
    clientmem::popframe(frame, 80);
    return 6370716u;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7836
void localization7836(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6406752u, 0)) & 1u) {
        value3 = load<U32>(6406748u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 94489652911ull);
    word0 = 6406748u;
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
    store<U8>(6406752u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(S32(U32(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) * 300u) + 300u)))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7859
void localization7859(U32 arg1, U32 arg2) {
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
    if (U32(load<U8>(6413672u, 0)) & 1u) {
        value4 = load<U32>(6413668u, 0);
        goto done8;
    }
    buffers386((frame + 64u), 94489668801ull);
    word0 = 6413668u;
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
    store<U8>(6413672u, 0, 1u);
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
    if (U32(load<U8>(6413680u, 0)) & 1u) {
        value3 = load<U32>(6413676u, 0);
        goto done12;
    }
    buffers386((frame + 64u), 115964514132ull);
    word0 = 6413676u;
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
    store<U8>(6413680u, 0, 1u);
done12:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 88, 9u);
    store<U32>(frame, 52, 2u);
    store<U8>(frame, 72, 9u);
    store<U32>(frame, 48, (frame + 64u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    value7 = load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u);
    store<F32>(frame, 80, (F32((value7 * 70.0))));
    store<F32>(frame, 64, (F32((value7 * 5.0))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 112);
}

// 原函式 7866
void localization7866(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6415416u, 0)) & 1u) {
        value3 = load<U32>(6415412u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 107374567955ull);
    word0 = 6415412u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 385555u);
        store<U32>(frame, 16, 25u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6415416u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<F32>(frame, 24, (U32(arg2 < 8u) ? 300.0f : 3600.0f));
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7870
void localization7870(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6416720u, 0)) & 1u) {
        value3 = load<U32>(6416716u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 133144373037ull);
    word0 = 6416716u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 386861u);
        store<U32>(frame, 16, 31u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6416720u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32((((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * 0.3) * F64(arg2)))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7877
void localization7877(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    F32 value6 = 0, real1;
    F64 decimal2;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6417592u, 0)) & 1u) {
        value4 = load<U32>(6417588u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 111669547134ull);
    word0 = 6417588u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 397438u);
        store<U32>(frame, 16, 26u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value4 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6417592u, 0, 1u);
done2:;
    value6 = load<F32>(arg2, 36);
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 64);
    value3 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    value5 = U32(load<U8>(arg2, 28));
    arg2 = U32(load<U8>(arg2, 5));
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    real1 = value6 / F32(value3);
    arg2 = arg2 << 3;
    value3 = arg2 + 4422848u;
    decimal2 = (load<F64>((value5 ? value3 : (arg2 + 4422768u)), 0u)) * 0.05;
    store<F32>(frame, 24, (real1 * (F32((decimal2 / (load<F64>((value5 ? value3 : (arg2 + 4422688u)), 0u)))))));
    localization423(arg1, value4, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7880
void localization7880(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(80);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6418464u, 0)) & 1u) {
        value3 = load<U32>(6418460u, 0);
        goto done2;
    }
    buffers386((frame + 56u), 115964509970ull);
    word0 = 6418460u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 36, 392978u);
        store<U32>(frame, 32, 27u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 56);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6418464u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 64, 9u);
    store<U32>(frame, 72, (frame + 56u));
    store<U32>(frame, 76, 1u);
    store<U64>(frame, 24, load<U64>(frame, 72));
    store<F32>(frame, 56, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422688u)), 0u)) * -1.5))));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6418472u, 0)) & 1u) {
        arg2 = load<U32>(6418468u, 0);
        goto done6;
    }
    buffers386((frame + 56u), 103079598217ull);
    word0 = 6418468u;
    if (!load<U8>(frame, 60)) {
        store<U32>(frame, 20, 383113u);
        store<U32>(frame, 16, 24u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 56);
done8:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6418472u, 0, 1u);
done6:;
    store<U32>(frame, 52, 1u);
    store<U8>(frame, 64, 10u);
    store<U64>(frame, 56, 4613937818241073152ull);
    store<U32>(frame, 48, (frame + 56u));
    store<U64>(frame, 8, load<U64>(frame, 48));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7885
void localization7885(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6418912u, 0)) & 1u) {
        value3 = load<U32>(6418908u, 0);
        goto done2;
    }
    buffers386((frame + 72u), 115964495370ull);
    word0 = 6418908u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 378378u);
        store<U32>(frame, 48, 27u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6418912u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    arg2 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 88, (frame + 72u));
    store<U32>(frame, 92, 1u);
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<F32>(frame, 72, (F32(((load<F64>(((value4 << 3) + (arg2 ? 4422848u : 4422768u)), 0u)) * 2.5))));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6418920u, 0)) & 1u) {
        arg2 = load<U32>(6418916u, 0);
        goto done6;
    }
    buffers386((frame + 72u), 103079600820ull);
    word0 = 6418916u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 385716u);
        store<U32>(frame, 32, 24u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 72);
done8:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6418920u, 0, 1u);
done6:;
    store<U8>(frame, 80, 10u);
    store<U64>(frame, 72, 4611686018427387904ull);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    localization423(arg1, arg2, (frame + 24u));
    if (U32(load<U8>(6418928u, 0)) & 1u) {
        arg2 = load<U32>(6418924u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 90194683795ull);
    word0 = 6418924u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 370579u);
        store<U32>(frame, 16, 21u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6418928u, 0, 1u);
done10:;
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 72, 10u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 96);
}

// 原函式 7897
void localization7897(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    F32 real1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6421856u, 0)) & 1u) {
        value3 = load<U32>(6421852u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 124554435055ull);
    word0 = 6421852u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 383471u);
        store<U32>(frame, 16, 29u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6421856u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    word1 = load<U32>(arg2, 0);
    word1 = load<U32>(word1, 20);
    arg2 = reinterpret_cast<U32(*)(U32)>(word1)(arg2);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    real1 = 1.0f - (F32((powerof((((F64(U32(U32(U32(value4 < 8u) ? value4 : 8u) + 1u))) * -0.03) + 1.0), F64(arg2)))));
    store<F32>(frame, 24, real1);
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7905
void localization7905(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6422728u, 0)) & 1u) {
        value3 = load<U32>(6422724u, 0);
        goto done2;
    }
    buffers386((frame + 72u), 107374574598ull);
    word0 = 6422724u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 52, 392198u);
        store<U32>(frame, 48, 25u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 72);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6422728u, 0, 1u);
done2:;
    value4 = U32(load<U8>(arg2, 5));
    value5 = U32(load<U8>(arg2, 28));
    store<U8>(frame, 80, 9u);
    store<U32>(frame, 88, (frame + 72u));
    store<U32>(frame, 92, 1u);
    store<U64>(frame, 40, load<U64>(frame, 88));
    store<F32>(frame, 72, (F32(((load<F64>(((value4 << 3) + (value5 ? 4422848u : 4422688u)), 0u)) * 12.0))));
    localization423(arg1, value3, (frame + 40u));
    if (U32(load<U8>(6422736u, 0)) & 1u) {
        value3 = load<U32>(6422732u, 0);
        goto done6;
    }
    buffers386((frame + 72u), 98784623691ull);
    word0 = 6422732u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 36, 375883u);
        store<U32>(frame, 32, 23u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done8;
    }
    word1 = load<U32>(frame, 72);
done8:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6422736u, 0, 1u);
done6:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 64, (frame + 72u));
    store<U32>(frame, 68, 1u);
    store<U64>(frame, 24, load<U64>(frame, 64));
    store<U32>(frame, 72, U32(U32(U32(arg2 < 8u) ? arg2 : 8u) + 2u));
    localization423(arg1, value3, (frame + 24u));
    if (U32(load<U8>(6422744u, 0)) & 1u) {
        arg2 = load<U32>(6422740u, 0);
        goto done10;
    }
    buffers386((frame + 72u), 98784623619ull);
    word0 = 6422740u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 375811u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done12;
    }
    word1 = load<U32>(frame, 72);
done12:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6422744u, 0, 1u);
done10:;
    store<U32>(frame, 60, 1u);
    store<U8>(frame, 80, 3u);
    store<U32>(frame, 72, 3u);
    store<U32>(frame, 56, (frame + 72u));
    store<U64>(frame, 8, load<U64>(frame, 56));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 96);
}

// 原函式 7911
void localization7911(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6425344u, 0)) & 1u) {
        value3 = load<U32>(6425340u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 146029271445ull);
    word0 = 6425340u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 383381u);
        store<U32>(frame, 16, 34u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6425344u, 0, 1u);
done2:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 40, (frame + 24u));
    store<U32>(frame, 44, 1u);
    store<U64>(frame, 8, load<U64>(frame, 40));
    store<F32>(frame, 24, (F32(((F64(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) + 1u))) * 0.05))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 48);
}

// 原函式 7915
void localization7915(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, word0, word1;
    frame = clientmem::pushframe(96);
    indirect469(arg1, arg2);
    value4 = load<U16>(arg2, 4);
    value3 = value4 >> 8;
    if (value3 >= 6u) {
        if ((value4 & 65280u) == 1536u) {
            if (U32(load<U8>(6427080u, 0)) & 1u) {
                value3 = load<U32>(6427076u, 0);
                goto done5;
            }
            buffers386((frame + 88u), 141734293591ull);
            word0 = 6427076u;
            if (!load<U8>(frame, 92)) {
                store<U32>(frame, 36, 372823u);
                store<U32>(frame, 32, 33u);
                recordwriters381(376503u, (frame + 32u));
                word1 = 0u;
                goto done7;
            }
            word1 = load<U32>(frame, 88);
        done7:;
            value3 = word1;
            store<U32>(word0, 0, word1);
            store<U8>(6427080u, 0, 1u);
        done5:;
            store<U64>(frame, 24, 0ull);
            store<U64>(frame, 80, 0ull);
            localization423(arg1, value3, (frame + 24u));
            word0 = load<U8>(arg2, 5);
            goto done4;
        }
        word0 = value3;
    done4:;
        arg2 = word0 & 255u;
        if (U32(U32(arg2 < 8u) ? arg2 : 8u) < 8u) goto done2;
        if (U32(load<U8>(6427088u, 0)) & 1u) {
            arg2 = load<U32>(6427084u, 0);
            goto done9;
        }
        buffers386((frame + 88u), 128849394336ull);
        word0 = 6427084u;
        if (!load<U8>(frame, 92)) {
            store<U32>(frame, 20, 375456u);
            store<U32>(frame, 16, 30u);
            recordwriters381(376503u, (frame + 16u));
            word1 = 0u;
            goto done11;
        }
        word1 = load<U32>(frame, 88);
    done11:;
        arg2 = word1;
        store<U32>(word0, 0, word1);
        store<U8>(6427088u, 0, 1u);
    done9:;
        store<U64>(frame, 8, 0ull);
        store<U64>(frame, 72, 0ull);
        localization423(arg1, arg2, (frame + 8u));
        goto done2;
    }
    if (U32(load<U8>(6427096u, 0)) & 1u) {
        arg2 = load<U32>(6427092u, 0);
        goto done13;
    }
    buffers386((frame + 88u), 94489664532ull);
    word0 = 6427092u;
    if (!load<U8>(frame, 92)) {
        store<U32>(frame, 52, 384020u);
        store<U32>(frame, 48, 22u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done15;
    }
    word1 = load<U32>(frame, 88);
done15:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6427096u, 0, 1u);
done13:;
    store<U64>(frame, 40, 0ull);
    store<U64>(frame, 64, 0ull);
    localization423(arg1, arg2, (frame + 40u));
done2:;
    clientmem::popframe(frame, 96);
}

// 原函式 7917
void localization7917(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1, word2;
    U64 value7 = 0;
    frame = clientmem::pushframe(80);
    localization558(arg1, arg2);
    store<U8>(frame, 52, 0u);
    store<U64>(frame, 32, 0ull);
    store<U64>(frame, 37, 0ull);
    store<U16>(frame, 60, 2u);
    store<U32>(frame, 56, 1096810496u);
    indirect488((arg1 + 4u), (frame + 32u));
    value4 = load<U32>(frame, 40);
    value5 = load<U32>(frame, 32);
    if (!value5) goto done2;
    value7 = load<U64>(4429136u, 0);
    value3 = value4;
    if (value5 & 1u) {
        value3 = load<U8>(value4, 52);
        if (value3 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value4 + 4u;
            word2 = load<U32>(((frame + 72u) + (value3 << 2)), 0u);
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
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 4u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 52, 255u);
        value6 = load<U8>(value3, 108);
        if (value6 != 255u) {
            store<U64>(frame, 72, value7);
            word0 = frame + 64u;
            word1 = value3 + 60u;
            word2 = load<U32>(((frame + 72u) + (value6 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        }
        store<U8>(value3, 108, 255u);
        value3 = value3 + 112u;
        word0 = value3;
    } while (word0 != value5);
done2:;
    freeblock(value4);
    if (U32(load<U8>(6427536u, 0)) & 1u) {
        value3 = load<U32>(6427532u, 0);
        goto done8;
    }
    buffers386((frame + 32u), 176094057142ull);
    word0 = 6427532u;
    if (!load<U8>(frame, 36)) {
        store<U32>(frame, 20, 398006u);
        store<U32>(frame, 16, 41u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done10;
    }
    word1 = load<U32>(frame, 32);
done10:;
    value3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6427536u, 0, 1u);
done8:;
    arg2 = U32(load<U8>(arg2, 5));
    store<U8>(frame, 40, 10u);
    store<U32>(frame, 24, (frame + 32u));
    store<U32>(frame, 28, 1u);
    store<U64>(frame, 8, load<U64>(frame, 24));
    store<F64>(frame, 32, (1.0 - (F64((F32((powerof(0.91, (F64(U32(U32(U32(arg2 < 8u) ? arg2 : 8u) + 1u)))))))))));
    localization423(arg1, value3, (frame + 8u));
    clientmem::popframe(frame, 80);
}

// 原函式 7930
void localization7930(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1;
    frame = clientmem::pushframe(48);
    indirect469(arg1, arg2);
    if (U32(load<U8>(6430568u, 0)) & 1u) {
        arg2 = load<U32>(6430564u, 0);
        goto done2;
    }
    buffers386((frame + 24u), 98784631309ull);
    word0 = 6430564u;
    if (!load<U8>(frame, 28)) {
        store<U32>(frame, 20, 383501u);
        store<U32>(frame, 16, 23u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done4;
    }
    word1 = load<U32>(frame, 24);
done4:;
    arg2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6430568u, 0, 1u);
done2:;
    store<U32>(frame, 44, 1u);
    store<U8>(frame, 32, 9u);
    store<U32>(frame, 24, 1063675494u);
    store<U32>(frame, 40, (frame + 24u));
    store<U64>(frame, 8, load<U64>(frame, 40));
    localization423(arg1, arg2, (frame + 8u));
    clientmem::popframe(frame, 48);
}

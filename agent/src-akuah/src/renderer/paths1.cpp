#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 389
F32 paths389(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, word2;
    F32 value5 = 0;
    frame = clientmem::pushframe(48);
    if (load<U8>(input, 4)) {
        value5 = load<F32>(input, 0);
        goto done2;
    }
    if (!(U32(load<U8>(6244104u, 0)) & 1u)) {
        store<U16>(frame, 44, 256u);
        store<U32>(frame, 40, 3212836864u);
        recordwriters1302(6243872u, (frame + 40u));
        store<U8>(6244104u, 0, 1u);
    }
    if (load<U32>(6244100u, 0) == 4294967295u) {
        newcanvas(6243872u, 1u, 1u);
    }
    value5 = load<F32>(input, 44);
    applytransform(6243872u);
    store<F32>(6243944u, 0, value5);
    setfontsize(load<U32>(6244100u, 0), value5);
    if (load<U8>(4649505u, 0)) goto done7;
    store<U32>(frame, 32, 0u);
    if (browserint(4614591u, 303300u, (frame + 32u))) {
        store<U8>(4649505u, 0, 1u);
        goto done7;
    }
    if (!(!load<U8>(4649505u, 0))) {
    done7:;
        value3 = load<U32>(input, 24);
        value4 = load<U32>(input, 20);
        value2 = U32(load<U8>(input, 31));
        value5 = load<F32>(6243944u, 0);
        applytransform(6243872u);
        store<F64>(frame, 0, F64(value5));
        word2 = value2;
        value2 = S32(S8(value2)) < 0;
        store<U32>(frame, 12, (value2 ? value3 : word2));
        store<U32>(frame, 8, (value2 ? value4 : (input + 20u)));
        value5 = F32(browserdouble(4614462u, 442978u, frame));
        store<F32>(input, 0, value5);
        if (load<U8>(input, 4)) goto done2;
        store<U8>(input, 4, 1u);
        goto done2;
    }
    value3 = load<U32>(input, 24);
    value4 = load<U32>(input, 20);
    value2 = U32(load<U8>(input, 31));
    value5 = load<F32>(6243944u, 0);
    applytransform(6243872u);
    store<F64>(frame, 16, F64(value5));
    word2 = value2;
    value2 = S32(S8(value2)) < 0;
    store<U32>(frame, 28, (value2 ? value3 : word2));
    store<U32>(frame, 24, (value2 ? value4 : (input + 20u)));
    value5 = F32((browserdouble(4614462u, 442978u, (frame + 16u))));
done2:;
    clientmem::popframe(frame, 48);
    return value5;
}

// 原函式 401
void paths401(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U32 copydest;
    U32 copydest2;
    U32 copydest3;
    U32 word1;
    F32 value13 = 0, value14 = 0, value15 = 0, real1, real2;
    F32 real3;
    F64 value16 = 0, decimal3;
    U64 wide1;
    frame = clientmem::pushframe(208);
    word0 = load<U32>(arg1, 24);
    value2 = load<U8>(arg1, 31);
    word1 = value2;
    if (!(U32(S32(S8(value2)) < 0) ? word0 : word1)) goto branch2;
    savecanvas(load<U32>(arg2, 228));
    value10 = copymemory(((frame + 8u) | 4u), arg2, 184u);
    value15 = paths389(arg1);
    value13 = load<F32>(arg1, 40);
    value14 = load<F32>(arg1, 44);
    applytransform(arg2);
    store<F32>(arg2, 72, value14);
    setfontsize(load<U32>(arg2, 228), value14);
    value13 = value14 * value13;
    value13 = value13 + value13;
    if (__builtin_fabsf(value13) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done3;
    }
    word0 = 2147483648u;
done3:;
    value9 = word0;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value11 = load<U32>(arg2, 228);
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value5 = clientstate::commandbytes::get();
    value6 = value5 + 1u;
    word1 = value6;
    if (word0 >= word1) {
        value2 = clientstate::commanddata::get();
        goto done8;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value6);
    value7 = clientstate::commanddata::get();
    value2 = allocblock(value4);
    copydest = copymemory(value2, value7, value5);
    freeblock(value7);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value4);
done8:;
    store<U8>((value2 + value5), 0u, 43u);
    clientstate::commandbytes::set(value6);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value7 = value5 + 5u;
    word1 = value7;
    if (word0 >= word1) {
        value2 = clientstate::commanddata::get();
        goto done12;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value7);
    value8 = clientstate::commanddata::get();
    value2 = allocblock(value4);
    copydest2 = copymemory(value2, value8, value6);
    freeblock(value8);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value4);
done12:;
    store<U32>((value2 + value6), 0u, value11);
    clientstate::commandbytes::set(value7);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value14 = F32((F64(value14) * 1.4));
    value15 = value15 + (F32(S32((value9 << 1))));
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value5 = value5 + 6u;
    word1 = value5;
    if (word0 >= word1) {
        value2 = clientstate::commanddata::get();
        goto done16;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value4 = value2;
        value2 = value4 << 1;
    } while (value4 < value5);
    value6 = clientstate::commanddata::get();
    value2 = allocblock(value4);
    copydest3 = copymemory(value2, value6, value7);
    freeblock(value6);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value4);
done16:;
    value4 = arg1 + 20u;
    value14 = value14 * 0.5f;
    value15 = value15 * 0.5f;
    store<U8>((value2 + value7), 0u, 1u);
    clientstate::commandbytes::set(value5);
    store<U8>(arg2, 176, 2u);
    value13 = load<F32>(arg1, 44);
    applytransform(arg2);
    store<F32>(arg2, 72, value13);
    setfontsize(load<U32>(arg2, 228), value13);
    real1 = load<F32>(arg1, 44);
    value13 = real1 * load<F32>(arg1, 40);
    store<F32>(arg2, 60, value13);
    setlinewidth(load<U32>(arg2, 228), value13);
    store<U8>(frame, 6, U32(load<U8>(arg1, 37)));
    store<U16>(frame, 4, U32(load<U16>(arg1, 35)));
    setstrokecolor(arg2, (frame + 4u));
    store<U8>(frame, 2, U32(load<U8>(arg1, 34)));
    store<U16>(frame, 0, U32(load<U16>(arg1, 32)));
    setfillcolor(arg2, frame);
    if (!U32(load<F32>(arg1, 40) > 0.0f)) {
        value16 = F64(value14);
        goto done19;
    }
    value5 = load<U32>(arg1, 20);
    value6 = load<U32>(arg1, 24);
    value2 = U32(load<U8>(arg1, 31));
    applytransform(arg2);
    browserhooks915((frame + 200u), load<F32>(arg2, 72));
    word1 = value2;
    value2 = S32(S8(value2)) < 0;
    value6 = value2 ? value6 : word1;
    value16 = F64(value14);
    word0 = load<U32>(arg2, 228);
    wide1 = (U64((value2 ? value5 : value4))) | (U64(value6) << (32ull & 63));
    real2 = value15;
    if (U32(load<U8>(arg2, 176)) != 3u) {
        real3 = load<F32>(frame, 204);
        decimal3 = F64((((real3 + load<F32>(frame, 200)) * -0.5f) + 0.0f));
        goto done21;
    }
    decimal3 = 0.0;
done21:;
    owners1639(word0, wide1, real2, (F32((decimal3 + value16))));
done19:;
    value2 = load<U32>(arg1, 20);
    value5 = load<U32>(arg1, 24);
    arg1 = U32(load<U8>(arg1, 31));
    applytransform(arg2);
    browserhooks915((frame + 200u), load<F32>(arg2, 72));
    word1 = arg1;
    arg1 = S32(S8(arg1)) < 0;
    value5 = arg1 ? value5 : word1;
    word0 = load<U32>(arg2, 228);
    wide1 = (U64((arg1 ? value2 : value4))) | (U64(value5) << (32ull & 63));
    real2 = value15;
    if (U32(load<U8>(arg2, 176)) != 3u) {
        real3 = load<F32>(frame, 204);
        decimal3 = F64((((real3 + load<F32>(frame, 200)) * -0.5f) + 0.0f));
        goto done22;
    }
    decimal3 = 0.0;
done22:;
    owners1638(word0, wide1, real2, (F32((decimal3 + value16))));
    arg1 = copymemory(arg2, value10, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
branch2:;
    clientmem::popframe(frame, 208);
}

// 原函式 451
void paths451() {
    U32 value0 = 0, value1 = 0, frame = 0, value3 = 0, word0, word1;
    U32 allocatedblock;
    F64 time_ms;
    frame = clientmem::pushframe(16);
    store<U64>(6241080u, 0, 0ull);
    store<U8>(6241144u, 0, 1u);
    store<U64>(6241136u, 0, 0ull);
    store<U64>(6241128u, 0, 4575657221408423936ull);
    store<U64>(6241120u, 0, 1065353216ull);
    store<U64>(6241112u, 0, 0ull);
    store<U64>(6241104u, 0, 4575657221408423936ull);
    store<U64>(clientmem::fallbackcanvas, 0, 1065353216ull);
    store<U64>(6241156u, 0, 1065353216ull);
    store<U64>(6241192u, 0, 0ull);
    store<U64>(6241176u, 0, 1065353216ull);
    store<U64>(6241184u, 0, 4575657221408423936ull);
    store<U64>(6241200u, 0, 1065353216ull);
    store<U64>(6241208u, 0, 4575657221408423936ull);
    store<U32>(6241168u, 0, 1092616192u);
    store<U8>(6238768u, 0, 0u);
    store<U16>(6241088u, 0, 0u);
    store<U8>(6241152u, 0, 0u);
    store<U32>(6241148u, 0, 0u);
    store<U16>(6241164u, 0, 0u);
    store<U16>(6241172u, 0, 0u);
    store<U64>(6241224u, 0, 0ull);
    store<U64>(6241216u, 0, 0ull);
    store<U32>(6241280u, 0, 3212836864u);
    store<U64>(6241232u, 0, 18446744073709551615ull);
    store<U64>(6241292u, 0, 0ull);
    store<U16>(6241284u, 0, 256u);
    store<U64>(6241264u, 0, 4607182418800017408ull);
    store<U8>(6241288u, 0, 0u);
    store<U8>(6241273u, 0, 0u);
    store<U32>(6241256u, 0, 0u);
    store<U8>(6241252u, 0, 0u);
    store<U8>(6241244u, 0, 0u);
    store<U8>(6241240u, 0, 0u);
    time_ms = clockms();
    store<U64>(6241336u, 0, 0ull);
    store<U8>(6241332u, 0, 1u);
    store<U32>(6241328u, 0, 1065353216u);
    store<U64>(6241320u, 0, 18446744069414584321ull);
    store<U64>(6241312u, 0, 4294967296ull);
    store<F64>(6241304u, 0, time_ms);
    store<U64>(6241344u, 0, 0ull);
    store<U32>(6241352u, 0, 0u);
    allocatedblock = newblock(4u);
    store<U32>(allocatedblock, 0, 4559156u);
    store<U32>(6241340u, 0, allocatedblock);
    strings610(frame, 385933u);
    if (load<U8>(frame, 12)) {
        value1 = load<U32>(frame, 4);
        word0 = value1;
        value3 = load<U8>(frame, 11);
        word1 = value3;
        value0 = S32((value3 << 24)) >> (24 & 31);
        if (U32(U32(S32(value0) < 0) ? word0 : word1) == 5u) {
            if (!comparetextbytes(frame, 370151u, 5u)) goto done6;
            value1 = load<U32>(frame, 4);
            value3 = load<U8>(frame, 11);
            value0 = value3;
            word0 = value0;
        }
        word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) == 4u;
        if (!(word0)) {
            goto done3;
        done6:;
            word0 = newblock(1280u);
            value0 = fillmemory(word0, 0u, 1280u);
            store<U32>(value0, 8, 443412u);
            store<U32>(value0, 0, 4558328u);
            owners424((value0 + 12u));
            store<U32>(value0, 447, 0u);
            store<U32>(value0, 444, 0u);
            store<U32>(value0, 632, 0u);
            store<U32>(value0, 584, 0u);
            store<U64>(value0, 576, 0ull);
            store<U32>(value0, 528, 0u);
            store<U64>(value0, 520, 0ull);
            store<U32>(value0, 472, 0u);
            store<U64>(value0, 464, 0ull);
            store<U32>(value0, 456, 4294967295u);
            store<U8>(value0, 453, 0u);
            store<U16>(value0, 451, 257u);
            store<U32>(value0, 640, 443412u);
            store<U16>(value0, 636, 256u);
            store<U32>(value0, 8, 4428252u);
            owners424((value0 + 644u));
            store<U32>((value0 + 1079u), 0u, 0u);
            store<U32>((value0 + 1076u), 0u, 0u);
            store<U32>((value0 + 1264u), 0u, 0u);
            store<U32>((value0 + 1216u), 0u, 0u);
            store<U64>((value0 + 1208u), 0u, 0ull);
            store<U32>((value0 + 1160u), 0u, 0u);
            store<U64>((value0 + 1152u), 0u, 0ull);
            store<U32>((value0 + 1104u), 0u, 0u);
            store<U64>((value0 + 1096u), 0u, 0ull);
            store<U32>((value0 + 1088u), 0u, 4294967295u);
            store<U8>((value0 + 1085u), 0u, 0u);
            store<U16>((value0 + 1083u), 0u, 257u);
            store<U32>(value0, 1272, 0u);
            store<U16>((value0 + 1268u), 0u, 256u);
            store<U32>(value0, 640, 4428252u);
            store<U32>(value0, 0, 4559076u);
            value1 = load<U32>(6241340u, 0);
            store<U32>(6241340u, 0, value0);
            if (!value1) goto done2;
            word0 = value1;
            word1 = load<U32>(value1, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            goto done2;
        }
        if (!(!comparetextbytes(frame, 423051u, 4u))) {
            value1 = load<U32>(frame, 4);
            value3 = load<U8>(frame, 11);
            value0 = value3;
            word0 = value0;
            goto done3;
        }
        word0 = newblock(1304u);
        value1 = localization643(word0, 0u);
        store<U32>(value1, 0, 4558992u);
        value0 = load<U32>(6241340u, 0);
        store<U32>(6241340u, 0, value1);
        if (!value0) goto done2;
        word0 = value0;
        word1 = load<U32>(value0, 0);
        word1 = load<U32>(word1, 4);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done2;
    }
    store<U8>(5716229u, 0, 1u);
    goto done2;
done3:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done9;
    if (!(!comparetextbytes(frame, 422556u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done9;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 1u);
    store<U32>(value1, 0, 4558908u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done9:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done11;
    if (!(!comparetextbytes(frame, 421621u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done11;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 2u);
    store<U32>(value1, 0, 4558824u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done11:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done13;
    if (!(!comparetextbytes(frame, 421198u, 4u))) {
        value1 = load<U32>(frame, 4);
        value0 = U32(load<S8>(frame, 11));
        goto done13;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 3u);
    store<U32>(value1, 0, 4558740u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done13:;
    value3 = value0 & 255u;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done15;
    if (!(!comparetextbytes(frame, 419964u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done15;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 5u);
    store<U32>(value1, 0, 4558656u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done15:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done17;
    if (!(!comparetextbytes(frame, 419271u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done17;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 6u);
    store<U32>(value1, 0, 4558572u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done17:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done19;
    if (!(!comparetextbytes(frame, 418936u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done19;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 7u);
    store<U32>(value1, 0, 4558488u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done19:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 4u;
    if (word0) goto done21;
    if (!(!comparetextbytes(frame, 418716u, 4u))) {
        value1 = load<U32>(frame, 4);
        value3 = load<U8>(frame, 11);
        value0 = value3;
        word0 = value0;
        goto done21;
    }
    word0 = newblock(1304u);
    value1 = localization643(word0, 8u);
    store<U32>(value1, 0, 4558160u);
    value0 = load<U32>(6241340u, 0);
    store<U32>(6241340u, 0, value1);
    if (!value0) goto done2;
    word0 = value0;
    word1 = load<U32>(value0, 0);
    word1 = load<U32>(word1, 4);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    goto done2;
done21:;
    word0 = U32(U32(S32(S8(value0)) < 0) ? value1 : value3) != 8u;
    if (word0) goto done2;
    if (comparetextbytes(frame, 394306u, 8u)) goto done2;
    store<U8>(6241332u, 0, 0u);
done2:;
    if (!load<U8>(frame, 12)) goto done23;
    textview{frame}.release();
done23:;
    store<U64>(6243816u, 0, 0ull);
    store<U64>(6241356u, 0, 0ull);
    store<U64>(6243824u, 0, 0ull);
    store<U64>(6243832u, 0, 0ull);
    store<U8>(6243808u, 0, 0u);
    store<U8>(6241368u, 0, 0u);
    value0 = load<U32>(6241324u, 0);
    word0 = value0;
    if (word0 != 4294967295u) {
        if (load<U32>(6241316u, 0) == 1u) {
            if (load<U32>(6241320u, 0) == 1u) goto done24;
        }
        resizecanvas(value0, 1u, 1u);
        store<U64>(6241316u, 0, 4294967297ull);
        registercanvas(6241096u);
        goto done24;
    }
    newcanvas(6241096u, 1u, 1u);
done24:;
    resetcanvas(6241096u);
    clientmem::popframe(frame, 16);
}

// 原函式 614
void paths614(U32 arg1, U32 arg2, F32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, word0;
    U32 word1, word2;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, decimal0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 real1, real3;
    U64 value24 = 0, value25 = 0, value26 = 0;
    frame = clientmem::pushframe(48);
    value10 = F64(arg3);
    value8 = 1.0;
    value11 = F64(load<F32>(arg1, 4));
    if (!U32(value11 > 0.99999)) {
        decimal0 = ((recordwriters543((1.0 - value11))) * 0.06) * value10;
        value8 = F64((-F32(expmone(decimal0))));
    }
    value3 = load<U32>(arg1, 16);
    value4 = load<U32>(arg1, 8);
    if (!value4) {
        value6 = value3;
        goto done3;
    }
    value6 = value3 + (value4 * 36u);
    minimum = __builtin_wasm_min_f64(value8, 1.0);
    value11 = U32(value8 < 0.0) ? 0.0 : minimum;
    value12 = (value10 * 6.283185307179586) / 1000.0;
repeat6:;
    value10 = load<F64>(arg2, 168);
    store<U64>(frame, 32, (load<U64>((arg2 + 16u), 0u)));
    store<U64>(frame, 24, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 16, load<U64>(arg2, 0));
    value13 = load<F32>(value3, 24);
    if (value13 != 1.0f) {
        value8 = value10 * F64(value13);
        minimum2 = __builtin_wasm_min_f64(value8, 1.0);
        value8 = U32(value8 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value8);
        setopacity(load<U32>(arg2, 228), F32(value8));
    }
    value13 = load<F32>(arg2, 20);
    value17 = load<F32>(arg2, 4);
    value14 = load<F32>(value3, 0);
    value18 = load<F32>(value3, 4);
    value15 = load<F32>(arg2, 12);
    value19 = value13 + ((value17 * value14) + (value18 * value15));
    store<F32>(arg2, 20, value19);
    value21 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    real3 = value18;
    value18 = load<F32>(arg2, 8);
    value20 = value21 + ((value14 * value16) + (real3 * value18));
    store<F32>(arg2, 16, value20);
    value22 = value13 * 0.0f;
    value13 = value22 + (value15 + (value17 * 0.0f));
    store<F32>(arg2, 12, value13);
    value21 = value21 * 0.0f;
    value14 = value21 + (value18 + (value16 * 0.0f));
    store<F32>(arg2, 8, value14);
    value17 = value22 + (value17 + (value15 * 0.0f));
    store<F32>(arg2, 4, value17);
    value15 = value21 + (value16 + (value18 * 0.0f));
    store<F32>(arg2, 0, value15);
    value16 = load<F32>(value3, 32);
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value19 + ((value17 * 0.0f) + (value13 * 0.0f))));
    store<F32>(arg2, 16, (value20 + ((value15 * 0.0f) + (value14 * 0.0f))));
    value8 = F64(value16);
    value9 = trigsine(value8);
    value18 = value19 * 0.0f;
    value19 = F32(trigcosine(value8));
    value16 = F32(value9);
    store<F32>(arg2, 12, (value18 + ((value13 * value19) - (value17 * value16))));
    value20 = value20 * 0.0f;
    store<F32>(arg2, 8, (value20 + ((value14 * value19) - (value15 * value16))));
    store<F32>(arg2, 4, (value18 + ((value17 * value19) + (value13 * value16))));
    store<F32>(arg2, 0, (value20 + ((value15 * value19) + (value14 * value16))));
    store<U8>(frame, 14, U32(load<U8>((value3 + 10u), 0u)));
    store<U16>(frame, 12, U32(load<U16>(value3, 8)));
    setfillcolor(arg2, (frame + 12u));
    store<U8>(frame, 10, U32(load<U8>(value3, 10)));
    store<U16>(frame, 8, U32(load<U16>(value3, 8)));
    setstrokecolor(arg2, (frame + 8u));
    value13 = load<F32>(value3, 28);
    store<U8>(arg2, 48, 1u);
    value14 = load<F32>(arg2, 20);
    value17 = load<F32>(arg2, 4);
    value15 = value17 * 0.0f;
    value19 = load<F32>(arg2, 12);
    value16 = value19 * 0.0f;
    store<F32>(arg2, 20, (value14 + (value15 + value16)));
    value18 = load<F32>(arg2, 16);
    value20 = load<F32>(arg2, 0);
    value21 = value20 * 0.0f;
    value22 = load<F32>(arg2, 8);
    value23 = value22 * 0.0f;
    store<F32>(arg2, 16, (value18 + (value21 + value23)));
    value14 = value14 * 0.0f;
    store<F32>(arg2, 12, (value14 + (value15 + (value13 * value19))));
    value15 = value18 * 0.0f;
    store<F32>(arg2, 8, (value15 + (value21 + (value13 * value22))));
    store<F32>(arg2, 4, (value14 + ((value17 * value13) + value16)));
    store<F32>(arg2, 0, (value15 + ((value20 * value13) + value23)));
    store<U32>(frame, 44, arg2);
    value4 = load<U32>(arg1, 40);
    if (value4) {
        word0 = value4;
        word1 = frame + 44u;
        word2 = load<U32>(value4, 0);
        word2 = load<U32>(word2, 24);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        value13 = load<F32>(value3, 12);
        store<F32>(value3, 0, (((value13 * arg3) / 1000.0f) + load<F32>(value3, 0)));
        value14 = load<F32>(value3, 16);
        store<F32>(value3, 4, (((value14 * arg3) / 1000.0f) + load<F32>(value3, 4)));
        value9 = F64(value13);
        value8 = ((0.0 - value9) * value11) + value9;
        value4 = value11 > 0.0;
        if (!value4) goto done9;
        if (value8 != value9) goto done9;
        value8 = nextfloat(value9, 0.0);
    done9:;
        store<F32>(value3, 12, F32(value8));
        value9 = F64(value14);
        value8 = ((0.0 - value9) * value11) + value9;
        if (!value4) goto done10;
        if (value8 != value9) goto done10;
        value8 = nextfloat(value9, 0.0);
    done10:;
        value13 = load<F32>(arg1, 0);
        real1 = load<F32>(value3, 24);
        store<F32>(value3, 24, (real1 - (arg3 / load<F32>(value3, 20))));
        store<F32>(value3, 32, (F32((value12 + F64(load<F32>(value3, 32))))));
        store<F32>(value3, 16, (F32((((F64((value13 * arg3))) / 1000.0) + F64(F32(value8))))));
        value24 = load<U64>(frame, 24);
        value25 = load<U64>(frame, 32);
        value26 = load<U64>(frame, 16);
        store<U8>(arg2, 48, 1u);
        store<U64>(arg2, 16, value25);
        store<U64>(arg2, 8, value24);
        store<U64>(arg2, 0, value26);
        minimum3 = __builtin_wasm_min_f64(value10, 1.0);
        value8 = U32(value10 < 0.0) ? 0.0 : minimum3;
        store<F64>(arg2, 168, value8);
        setopacity(load<U32>(arg2, 228), F32(value8));
        value3 = value3 + 36u;
        if (value3 == value6) goto done5;
        goto repeat6;
    }
    browserhooks413();
    __builtin_trap();
done5:;
    value3 = load<U32>(arg1, 16);
    arg2 = load<U32>(arg1, 8);
    value7 = value3 + (arg2 * 36u);
    value4 = value3;
    if (!arg2) goto done11;
    do {
        if (load<F32>(value4, 24) <= 0.0f) goto done11;
        value4 = value4 + 36u;
        word0 = value4;
    } while (word0 != value7);
    value6 = value7;
    goto done3;
done11:;
    if (value4 == value7) {
        value6 = value4;
        goto done3;
    }
    arg2 = value4 + 36u;
    if (value7 == arg2) {
        value6 = value4;
        goto done3;
    }
    value6 = value4;
    do {
        if (!U32(load<F32>(value4, 60) <= 0.0f)) {
            store<U64>(value6, 0, load<U64>(arg2, 0));
            store<U32>(value6, 32, load<U32>(arg2, 32));
            store<U64>(value6, 24, load<U64>(arg2, 24));
            store<U64>(value6, 16, load<U64>(arg2, 16));
            store<U64>(value6, 8, load<U64>(arg2, 8));
            value6 = value6 + 36u;
        }
        value4 = arg2;
        arg2 = value4 + 36u;
        word0 = arg2;
    } while (word0 != value7);
    value3 = load<U32>(arg1, 16);
done3:;
    store<U32>(arg1, 8, (sdiv<S32>((value6 - value3), 36u)));
    clientmem::popframe(frame, 48);
}

// 原函式 616
void paths616(U32 arg1, U32 arg2, U32 arg3) {
    U32 scratch3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 framebase;
    U32 framebase2;
    U32 framebase3;
    U32 copydest2;
    U32 framebase4;
    U32 framebase5;
    U32 framebase6;
    U32 copydest3;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, word0, word1, word2, word3;
    U32 word4, word6;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 value29 = 0, value30 = 0, real1, real0, real2, real3;
    F32 real4, real5;
    F64 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, decimal0;
    F64 minimum5;
    F64 decimal1, decimal2;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum6;
    F64 minimum7;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    frame = clientmem::pushframe(848);
    store<U32>(frame, 844, arg1);
    savecanvas(load<U32>(arg1, 228));
    value16 = copymemory(((frame + 656u) | 4u), arg1, 184u);
    value17 = load<F32>(arg3, 0);
    store<F32>(frame, 652, value17);
    value9 = load<U8>(arg3, 13);
    value7 = load<U32>(arg3, 8);
    value11 = value9 & U32(!(value7 & 64u));
    store<U8>(frame, 651, value11);
    value8 = load<U32>(arg3, 24);
    value10 = load<U8>(arg2, 56);
    store<U8>(frame, 650, value10);
    store<U8>(frame, 649, U32(value8 == 2u));
    value6 = ((value7 & 512u) >> 9) | U32(value8 == 4u);
    store<U8>(frame, 648, value6);
    store<U8>(frame, 647, U32(value8 == 5u));
    value5 = value8 == 7u;
    store<U8>(frame, 646, value5);
    store<U8>(frame, 645, U32(value8 == 9u));
    scratch3 = 1u;
    if (value7 & 8192u) {
        if (value8 ? U32((value8 - 9u) >= 5u) : 0u) goto done2;
        store<U8>(frame, 646, 1u);
        value5 = 1u;
    }
    scratch3 = 0u;
done2:;
    value31 = F64(value17);
    if (!value11) {
        store<F64>(arg2, 0, (load<F64>(arg2, 0) + value31));
    }
    value15 = U32(!value6) & (value9 >> 1);
    value34 = F64(value15);
    value33 = F64(load<F32>(arg2, 44));
    value31 = expmone((value31 * -0.013388613078852581));
    minimum = __builtin_wasm_min_f64((-value31), 1.0);
    value32 = U32(value31 > 0.0) ? 0.0 : minimum;
    value31 = ((value34 - value33) * value32) + value33;
    value9 = value32 > 0.0;
    if (!value9) goto done5;
    if (value31 != value33) goto done5;
    value31 = nextfloat(value33, value34);
done5:;
    store<F32>(arg2, 44, F32(value31));
    word2 = (U32(load<U8>(arg3, 13)) & 8u) >> 3;
    value34 = word2 ? 1.0 : 0.0;
    value33 = F64(load<F32>(arg2, 48));
    value31 = ((value34 - value33) * value32) + value33;
    if (!value9) goto done6;
    if (value31 != value33) goto done6;
    value31 = nextfloat(value33, value34);
done6:;
    store<F32>(arg2, 48, F32(value31));
    word2 = (U32(load<U8>(arg3, 13)) & 4u) >> 2;
    value34 = word2 ? 1.0 : 0.0;
    value33 = F64(load<F32>(arg2, 52));
    value31 = ((value34 - value33) * value32) + value33;
    if (!U32(value32 > 0.0)) goto done7;
    if (value31 != value33) goto done7;
    value31 = nextfloat(value33, value34);
done7:;
    store<U8>(arg2, 56, 0u);
    store<F32>(arg2, 52, F32(value31));
    store<F32>(frame, 640, load<F32>(arg3, 20));
    value17 = load<F32>(arg3, 4);
    store<U8>(arg1, 48, 1u);
    value21 = load<F32>(arg1, 20);
    value18 = load<F32>(arg1, 4);
    value19 = value18 * 0.0f;
    value20 = load<F32>(arg1, 12);
    value24 = value20 * 0.0f;
    value22 = value21 + (value19 + value24);
    store<F32>(arg1, 20, value22);
    value23 = load<F32>(arg1, 16);
    value26 = load<F32>(arg1, 0);
    value27 = value26 * 0.0f;
    value28 = load<F32>(arg1, 8);
    value29 = value28 * 0.0f;
    value25 = value23 + (value27 + value29);
    store<F32>(arg1, 16, value25);
    value30 = value21 * 0.0f;
    real2 = value19;
    value19 = value17 / 25.0f;
    value21 = value30 + (real2 + (value20 * value19));
    store<F32>(arg1, 12, value21);
    value20 = value23 * 0.0f;
    value17 = value20 + (value27 + (value19 * value28));
    store<F32>(arg1, 8, value17);
    value18 = value30 + ((value18 * value19) + value24);
    store<F32>(arg1, 4, value18);
    value20 = value20 + ((value26 * value19) + value29);
    store<F32>(arg1, 0, value20);
    value24 = load<F32>(arg2, 32);
    if (load<U8>(arg3, 32)) {
        decimal0 = F64(load<F32>(arg3, 28));
        value33 = value11 ? decimal0 : 0.0;
        value31 = 1.0;
        value32 = value10 ? 1.0 : 0.1;
        if (!U32(value32 > 0.99999)) {
            decimal0 = (recordwriters543((1.0 - value32))) * 0.06;
            decimal0 = decimal0 * F64(load<F32>(arg3, 0));
            value31 = -expmone(decimal0);
        }
        value32 = F64(value24);
        minimum2 = __builtin_wasm_min_f64(value31, 1.0);
        value34 = U32(value31 < 0.0) ? 0.0 : minimum2;
        value31 = ((value33 - value32) * value34) + value32;
        if (!U32(value34 > 0.0)) goto done10;
        if (value31 != value32) goto done10;
        value31 = nextfloat(value32, value33);
    done10:;
        value24 = F32(value31);
        store<F32>(arg2, 32, value24);
        value22 = load<F32>(arg1, 20);
        value21 = load<F32>(arg1, 12);
        value18 = load<F32>(arg1, 4);
        value25 = load<F32>(arg1, 16);
        value20 = load<F32>(arg1, 0);
        value17 = load<F32>(arg1, 8);
    }
    store<U8>(arg1, 48, 1u);
    store<F32>(arg1, 20, (value22 + ((value18 * 0.0f) + (value21 * 0.0f))));
    store<F32>(arg1, 16, (value25 + ((value20 * 0.0f) + (value17 * 0.0f))));
    value31 = F64(value24);
    value32 = trigsine(value31);
    value23 = value22 * 0.0f;
    value22 = F32(trigcosine(value31));
    value24 = F32(value32);
    store<F32>(arg1, 12, (value23 + ((value21 * value22) - (value18 * value24))));
    value25 = value25 * 0.0f;
    store<F32>(arg1, 8, (value25 + ((value17 * value22) - (value20 * value24))));
    store<F32>(arg1, 4, (value23 + ((value18 * value22) + (value21 * value24))));
    store<F32>(arg1, 0, (value25 + ((value20 * value22) + (value17 * value24))));
    value9 = scratch3 ? 16737168u : 16762467u;
    value12 = U32(load<U8>(arg3, 8)) & 128u;
    value10 = value8 == 2u;
    value13 = value8 == 6u;
    value11 = value6 ? 41u : (value5 ? 4294967193u : (value13 ? 102u : (value10 ? 4294967193u : (value12 ? value9 : (scratch3 ? 4294967183u : 99u)))));
    word1 = value5 ? 4294967193u : (value13 ? 102u : (value10 ? 4294967193u : (value12 ? (value9 >> 8) : (scratch3 ? 99u : 4294967271u))));
    value9 = value6 ? 41u : word1;
    value5 = value6 ? 4294967247u : (value5 ? 4294967193u : (value13 ? 102u : (value10 ? 4294967193u : 4294967295u)));
    word0 = value5;
    if (value8 != 8u) goto done11;
    value17 = ((F32((value11 & 255u))) * 0.30000001192092896f) + 178.5f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done12;
    }
    word0 = 0u;
done12:;
    value11 = word0;
    value17 = ((F32((value9 & 255u))) * 0.30000001192092896f) + 178.5f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done14;
    }
    word0 = 0u;
done14:;
    value9 = word0;
    value17 = ((F32((value5 & 255u))) * 0.30000001192092896f) + 178.5f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done11;
    }
    word0 = 0u;
done11:;
    value6 = word0;
    value5 = U32(load<U8>(arg3, 15));
    value10 = U32(load<U8>(arg3, 14));
    word0 = frame;
    value18 = 1.0f - (F32((F64(U32(load<U8>(arg3, 17))) / 255.0)));
    real1 = value18;
    value17 = load<F32>(arg2, 48);
    real2 = value17 * 93.0f;
    value20 = 1.0f - value17;
    real3 = value20;
    scratch3 = scratch3 ? 9689974u : 13530843u;
    value21 = load<F32>(arg2, 44);
    real4 = (F32((scratch3 & 255u))) * value21;
    value22 = 1.0f - value21;
    real5 = value22;
    value24 = F32((F64(load<F32>(arg2, 52)) * 0.3));
    value25 = value24 * 255.0f;
    value24 = 1.0f - value24;
    value23 = value25 + (value24 * (F32((value11 & 255u))));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word6 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done20;
    }
    word6 = 0u;
done20:;
    value23 = real4 + (real5 * F32(word6));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word4 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done19;
    }
    word4 = 0u;
done19:;
    value23 = real2 + (real3 * F32(word4));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done18;
    }
    word2 = 0u;
done18:;
    value23 = ((real1 * (F32((F64(word2) / 255.0)))) + (F32((F64(U32(load<U8>(arg3, 16))) / 255.0)))) * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 634, word1);
    word0 = frame;
    real1 = value18;
    real2 = value17 * 176.0f;
    real3 = value20;
    real4 = (F32(((scratch3 >> 8) & 255u))) * value21;
    real5 = value22;
    value23 = value25 + (value24 * (F32((value9 & 255u))));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word6 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done28;
    }
    word6 = 0u;
done28:;
    value23 = real4 + (real5 * F32(word6));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word4 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done27;
    }
    word4 = 0u;
done27:;
    value23 = real2 + (real3 * F32(word4));
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done26;
    }
    word2 = 0u;
done26:;
    value23 = ((real1 * (F32((F64(word2) / 255.0)))) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value23 < 4294967296.0f) & U32(value23 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value23);
        goto done25;
    }
    word1 = 0u;
done25:;
    store<U8>(word0, 633, word1);
    value5 = U32((value7 & 96u) != 0u);
    word0 = frame;
    real1 = value18;
    real2 = value17 * 131.0f;
    real3 = value20;
    real4 = (F32((scratch3 >> 16))) * value21;
    real5 = value22;
    value17 = value25 + (value24 * (F32((value6 & 255u))));
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word6 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done36;
    }
    word6 = 0u;
done36:;
    value17 = real4 + (real5 * F32(word6));
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word4 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done35;
    }
    word4 = 0u;
done35:;
    value17 = real2 + (real3 * F32(word4));
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word2 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done34;
    }
    word2 = 0u;
done34:;
    value17 = ((real1 * (F32((F64(word2) / 255.0)))) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 632, word1);
    store<U8>(frame, 626, 17u);
    store<U16>(frame, 624, 4369u);
    value33 = F64(value5);
    value32 = F64(load<F32>(arg2, 40));
    value17 = load<F32>(frame, 652);
    value34 = F64(value17);
    value31 = expmone((value34 * -0.006321630939469577));
    minimum3 = __builtin_wasm_min_f64((-value31), 1.0);
    value35 = U32(value31 > 0.0) ? 0.0 : minimum3;
    value31 = ((value33 - value32) * value35) + value32;
    if (!U32(value35 > 0.0)) goto done41;
    if (value31 != value32) goto done41;
    value31 = nextfloat(value32, value33);
done41:;
    value21 = F32(value31);
    store<F32>(arg2, 40, value21);
    decimal0 = F64((((value21 * 10.0f) * (value17 / 1000.0f)) + load<F32>(arg2, 36)));
    value21 = F32(values453(decimal0, 6.283185307179586));
    value32 = F64(value21);
    if (value32 > 3.141592653589793) {
        do {
            value21 = F32((value32 + -6.283185307179586));
            value32 = F64(value21);
            decimal0 = value32;
        } while (decimal0 > 3.141592653589793);
    }
    store<F32>(arg2, 36, value21);
    if (value32 < -3.141592653589793) {
        do {
            value21 = F32((value32 + 6.283185307179586));
            value32 = F64(value21);
            decimal0 = value32;
        } while (decimal0 < -3.141592653589793);
        store<F32>(arg2, 36, value21);
    }
    if (!value5) {
        value31 = expmone((value34 * -0.013388613078852581));
        minimum4 = __builtin_wasm_min_f64((-value31), 1.0);
        value33 = U32(value31 > 0.0) ? 0.0 : minimum4;
        value31 = ((0.0 - value32) * value33) + value32;
        if (!U32(value33 > 0.0)) goto done47;
        if (value31 != value32) goto done47;
        value31 = nextfloat(value32, 0.0);
    done47:;
        value21 = F32(value31);
        store<F32>(arg2, 36, value21);
    }
    scratch3 = load<U32>(frame, 844);
    store<U8>(scratch3, 48, 1u);
    value24 = load<F32>(scratch3, 16);
    value18 = load<F32>(scratch3, 0);
    value20 = load<F32>(scratch3, 8);
    store<F32>(scratch3, 16, (value24 + ((value18 * 0.0f) + (value20 * 0.0f))));
    value17 = load<F32>(scratch3, 20);
    value22 = load<F32>(scratch3, 4);
    value25 = load<F32>(scratch3, 12);
    store<F32>(scratch3, 20, (value17 + ((value22 * 0.0f) + (value25 * 0.0f))));
    value31 = F64(value21);
    value32 = trigsine(value31);
    value23 = value17 * 0.0f;
    value17 = F32(trigcosine(value31));
    value21 = F32(value32);
    store<F32>(scratch3, 12, (value23 + ((value25 * value17) - (value22 * value21))));
    value24 = value24 * 0.0f;
    store<F32>(scratch3, 8, (value24 + ((value20 * value17) - (value18 * value21))));
    store<F32>(scratch3, 4, (value23 + ((value22 * value17) + (value25 * value21))));
    store<F32>(scratch3, 0, (value24 + ((value18 * value17) + (value20 * value21))));
    real1 = load<F32>(frame, 640);
    store<F32>(frame, 640, (real1 - load<F32>(arg2, 36)));
    if (!load<U8>(5329496u, 0)) {
        indirect410(5329068u, 402563u);
        store<U8>(5329496u, 0, 1u);
    }
    if (!load<U8>(5329928u, 0)) {
        indirect410(5329500u, 402525u);
        store<U8>(5329928u, 0, 1u);
    }
    if (!load<U8>(5330360u, 0)) {
        indirect410(5329932u, 413261u);
        store<U8>(5330360u, 0, 1u);
    }
    if (!load<U8>(5330792u, 0)) {
        indirect410(5330364u, 403640u);
        store<U8>(5330792u, 0, 1u);
    }
    if (!load<U8>(5331224u, 0)) {
        indirect410(5330796u, 413137u);
        store<U8>(5331224u, 0, 1u);
    }
    value7 = value8 - 11u;
    value9 = 1u;
    value13 = value8 - 9u;
    if (value13 <= 1u) {
        word2 = load<U8>(frame, 645);
        value11 = word2 ? 5329068u : 5329500u;
        value9 = 0u;
        goto done53;
    }
    value11 = 0u;
    if (value7 > 2u) goto done53;
    value11 = 5329932u;
    value9 = 0u;
    switch ((load<U32>(arg3, 24) - 11u)) {
        case 0: goto done53;
        case 1: goto done56;
        default: goto done55;
    }
done56:;
    value11 = 5330364u;
    goto done53;
done55:;
    value11 = 5330796u;
done53:;
    if (!(U32(load<U8>(arg3, 8)) & 8u)) goto done57;
    if (!load<U8>(arg2, 112)) {
        store<U64>(arg2, 104, 0ull);
        store<U64>(arg2, 88, 0ull);
        store<U8>(arg2, 112, 1u);
        store<U64>(arg2, 64, 1065353216ull);
        store<U64>(arg2, 96, 0ull);
        store<U64>(arg2, 80, 0ull);
        store<U64>(arg2, 72, 1084227584ull);
        store<U8>(arg2, 104, 1u);
        store<U32>(arg2, 88, 1084227584u);
    }
    scratch3 = load<U32>(frame, 844);
    value5 = 0u;
    if (!value9) {
        savecanvas(load<U32>(scratch3, 228));
        word0 = copymemory(((frame + 152u) | 4u), scratch3, 184u);
        owners1010(scratch3, value11);
        value5 = scratch3;
    }
    store<U32>(frame, 104, 0u);
    store<U32>(frame, 112, 0u);
    store<U16>(frame, 108, 0u);
    store<U8>(frame, 105, U32(load<U8>(frame, 651)));
    paths1318(scratch3, load<F32>(arg3, 0), (arg2 + 64u), (frame + 104u));
    if (value9) goto done57;
    copydest = copymemory(value5, ((frame + 152u) | 4u), 178u);
    beginpath(load<U32>(copydest, 228));
    restorecanvas(load<U32>(copydest, 228));
done57:;
    scratch3 = load<U32>(frame, 844);
    if (load<U8>(frame, 647)) {
        store<U8>(frame, 78, U32(load<U8>(frame, 626)));
        store<U16>(frame, 76, U32(load<U16>(frame, 624)));
        setfillcolor(scratch3, (frame + 76u));
        store<U8>(frame, 74, U32(load<U8>(frame, 626)));
        store<U16>(frame, 72, U32(load<U16>(frame, 624)));
        setstrokecolor(load<U32>(frame, 844), (frame + 72u));
        scratch3 = load<U32>(frame, 844);
        beginpath(load<U32>(scratch3, 228));
        applytransform(scratch3);
        arcpath(load<U32>(scratch3, 228), 0.0f, 0.0f, 28.0f, 0.0f, 6.2831854820251465f, 0u);
        fillpath(load<U32>(scratch3, 228));
        store<U32>(scratch3, 60, 1084227584u);
        setlinewidth(load<U32>(scratch3, 228), 5.0f);
        value6 = 673720360u;
        if (load<U32>(scratch3, 52) != 1u) {
            store<U32>(scratch3, 52, 1u);
            setlinecap(load<U32>(scratch3, 228), 1u);
        }
        value5 = 0u;
        do {
            value31 = load<F64>(arg2, 0);
            beginpath(load<U32>(scratch3, 228));
            applytransform(scratch3);
            value32 = F64(value5);
            value17 = F32(((value32 * 6.283185307179586) / 10.0));
            value21 = sinef(value17);
            value18 = cosinef(value17);
            movepath(load<U32>(scratch3, 228), (value18 * 28.0f), (value21 * 28.0f));
            applytransform(scratch3);
            decimal0 = value31;
            value10 = udiv(value6, 127773u);
            value6 = (value6 + (value10 * 4294839523u)) * 16807u;
            value10 = value10 * 2836u;
            value10 = U32(U32(value6 < value10) ? 2147483647u : 0u) + (value6 - value10);
            value6 = udiv(value10, 127773u);
            value12 = ((value6 * 4294839523u) + value10) * 16807u;
            value6 = value6 * 2836u;
            value6 = U32(U32(value12 < value6) ? 2147483647u : 0u) + (value12 - value6);
            decimal2 = F64((((F32((value6 - 1u))) * 4.656613e-10f) + 0.0f));
            minimum5 = __builtin_wasm_min_f64(decimal2, 1.0);
            decimal0 = values453((((decimal0 * (((1.0 - minimum5) * 0.1) + (minimum5 * 0.3))) * 0.01) + value32), 6.283185307179586);
            value31 = trigsine(decimal0);
            value32 = F64(value17);
            value17 = F32(((value31 * 0.2) + value32));
            value21 = sinef(value17);
            value17 = cosinef(value17);
            value18 = F32(((value31 * 0.1) + value32));
            value20 = sinef(value18);
            value18 = cosinef(value18);
            word0 = load<U32>(scratch3, 228);
            real1 = value18;
            value18 = (((F32((value10 - 1u))) * 4.656613e-10f) * 0.19999998807907104f) + 0.800000011920929f;
            value22 = (value18 * 5.0f) + 28.0f;
            real3 = value17;
            value17 = (value18 * 7.0f) + 28.0f;
            quadraticpath(word0, (real1 * value22), (value22 * value20), (real3 * value17), (value17 * value21));
            applytransform(scratch3);
            strokepath(load<U32>(scratch3, 228));
            ++value5;
            word0 = value5;
        } while (word0 != 10u);
    }
    if (load<U32>(scratch3, 52) != 1u) {
        store<U32>(scratch3, 52, 1u);
        setlinecap(load<U32>(scratch3, 228), 1u);
    }
    value21 = 3.0f / value19;
    store<F32>(scratch3, 60, value21);
    setlinewidth(load<U32>(scratch3, 228), value21);
    if (U32(load<U8>(arg3, 9)) & 1u) {
        value19 = (1.0f - (F32((F64(U32(load<U8>(arg3, 17))) / 255.0)))) * 0.06666667014360428f;
        value17 = value19 + (F32((F64(U32(load<U8>(arg3, 16))) / 255.0)));
        value18 = value19 + (F32((F64(U32(load<U8>(arg3, 15))) / 255.0)));
        real0 = value19 + (F32((F64(U32(load<U8>(arg3, 14))) / 255.0)));
        goto done64;
    }
    value19 = 1.0f - (F32((F64(U32(load<U8>(arg3, 17))) / 255.0)));
    real0 = value19;
    decimal1 = F64(U32(load<U8>(frame, 634))) / 255.0;
    value31 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done66;
    }
    word1 = 0u;
done66:;
    value17 = (real0 * (F32((F64(word1) / 255.0)))) + (F32((F64(U32(load<U8>(arg3, 16))) / 255.0)));
    real0 = value19;
    decimal1 = F64(U32(load<U8>(frame, 633))) / 255.0;
    value31 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done68;
    }
    word1 = 0u;
done68:;
    value18 = (real0 * (F32((F64(word1) / 255.0)))) + (F32((F64(U32(load<U8>(arg3, 15))) / 255.0)));
    real0 = value19;
    decimal1 = F64(U32(load<U8>(frame, 632))) / 255.0;
    value31 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value31 = values379(((value31 * value31) * 255.0));
    if (U32(value31 < 4294967296.0) & U32(value31 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value31);
        goto done70;
    }
    word1 = 0u;
done70:;
    real0 = (real0 * (F32((F64(word1) / 255.0)))) + (F32((F64(U32(load<U8>(arg3, 14))) / 255.0)));
done64:;
    value19 = real0;
    word0 = frame;
    value17 = value17 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done72;
    }
    word1 = 0u;
done72:;
    store<U8>(word0, 618, word1);
    word0 = frame;
    value17 = value18 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done74;
    }
    word1 = 0u;
done74:;
    store<U8>(word0, 617, word1);
    word0 = frame;
    value17 = value19 * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done76;
    }
    word1 = 0u;
done76:;
    store<U8>(word0, 616, word1);
    value5 = frame + 616u;
    store<U32>(frame, 92, value5);
    value6 = frame + 632u;
    store<U32>(frame, 88, value6);
    value10 = frame + 844u;
    store<U32>(frame, 84, value10);
    store<U32>(frame, 80, (frame + 645u));
    store<U32>(frame, 600, arg3);
    store<U32>(frame, 612, value5);
    store<U32>(frame, 608, value6);
    store<U32>(frame, 604, value10);
    if (value8 == 1u) {
        beginpath(load<U32>(scratch3, 228));
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        movepath(load<U32>(scratch3, 228), 25.0f, 0.0f);
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        quadraticpath(load<U32>(scratch3, 228), 15.0f, 35.0f, 0.0f, 25.0f);
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        quadraticpath(load<U32>(scratch3, 228), -25.0f, 15.0f, -25.0f, 0.0f);
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        quadraticpath(load<U32>(scratch3, 228), -25.0f, -35.0f, 0.0f, -25.0f);
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        quadraticpath(load<U32>(scratch3, 228), 18.0f, -25.0f, 25.0f, 0.0f);
        word0 = load<U32>(frame, 844);
        closepath(load<U32>(word0, 228));
        store<U8>(frame, 18, U32(load<U8>(frame, 634)));
        store<U16>(frame, 16, U32(load<U16>(frame, 632)));
        setfillcolor(load<U32>(frame, 844), (frame + 16u));
        store<U8>(frame, 14, U32(load<U8>(frame, 618)));
        store<U16>(frame, 12, U32(load<U16>(frame, 616)));
        setstrokecolor(load<U32>(frame, 844), (frame + 12u));
        scratch3 = load<U32>(frame, 844);
        fillpath(load<U32>(scratch3, 228));
        applytransform(scratch3);
        strokepath(load<U32>(scratch3, 228));
        goto done78;
    }
    if (value8 == 8u) {
        value31 = load<F64>(scratch3, 168);
        value32 = value31 * 0.3;
        minimum6 = __builtin_wasm_min_f64(value32, 1.0);
        value32 = U32(value32 < 0.0) ? 0.0 : minimum6;
        store<F64>(scratch3, 168, value32);
        setopacity(load<U32>(scratch3, 228), F32(value32));
        value5 = load<U32>(frame, 844);
        store<U64>(frame, 160, load<U64>(value5, 8));
        store<U64>(frame, 168, load<U64>(value5, 16));
        store<U64>(frame, 152, load<U64>(value5, 0));
        store<U32>(frame, 108, arg2);
        store<U32>(frame, 104, (frame + 844u));
        value6 = frame + 104u;
        value17 = value21 * 0.5f;
        paths1704(value6, (28.0f - value17));
        store<U8>(frame, 26, U32(load<U8>(frame, 634)));
        store<U16>(frame, 24, U32(load<U16>(frame, 632)));
        setfillcolor(load<U32>(frame, 844), (frame + 24u));
        word0 = load<U32>(frame, 844);
        fillpath(load<U32>(word0, 228));
        paths1704(value6, (value17 + 28.0f));
        store<U8>(frame, 22, U32(load<U8>(frame, 634)));
        store<U16>(frame, 20, U32(load<U16>(frame, 632)));
        setfillcolor(load<U32>(frame, 844), (frame + 20u));
        word0 = load<U32>(frame, 844);
        fillpath(load<U32>(word0, 228));
        store<U64>(value5, 16, load<U64>(frame, 168));
        store<U64>(value5, 8, load<U64>(frame, 160));
        store<U64>(value5, 0, load<U64>(frame, 152));
        store<U8>(value5, 48, 1u);
        minimum7 = __builtin_wasm_min_f64(value31, 1.0);
        value31 = U32(value31 < 0.0) ? 0.0 : minimum7;
        store<F64>(scratch3, 168, value31);
        setopacity(load<U32>(scratch3, 228), F32(value31));
        goto done78;
    }
    if (!(value8 == 3u)) goto branch81;
    if (!(!load<U8>(5331656u, 0))) goto branch82;
    framebase = clientmem::pushframe(1296);
    store<U8>((framebase + 1270u), 0u, 0u);
    store<U32>((framebase + 1240u), 0u, (framebase + 1176u));
    store<U32>((framebase + 1164u), 0u, (framebase + 1132u));
    store<U64>((framebase + 1244u), 0u, 137438953472ull);
    store<U64>((framebase + 1168u), 0u, 274877906944ull);
    store<U8>((framebase + 1288u), 0u, 0u);
    value5 = framebase + 1280u;
    store<U8>(value5, 0, 0u);
    store<U16>(framebase, 1268, 0u);
    store<U32>(framebase, 1264, 4294967295u);
    store<U16>(framebase, 1252, 0u);
    store<U64>(framebase, 1124, 274877906944ull);
    store<U8>(framebase, 1284, 0u);
    store<U8>(framebase, 1272, 0u);
    store<U64>(framebase, 1256, 4ull);
    value6 = framebase + 864u;
    store<U32>(framebase, 1120, value6);
    store<U64>(framebase, 440, 4740038608911073280ull);
    store<U64>(framebase, 432, 13963410647913332736ull);
    word0 = value6;
    value6 = framebase + 432u;
    word0 = mathusers483(word0, value6, 0.0f, 180.0f);
    value7 = mathusers483(word0, value6, 180.0f, 180.0f);
    if (load<U8>(value5, 0)) {
        value5 = load<U32>(framebase, 1272);
        word0 = value5;
        if (!word0) goto done84;
        value6 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value6 - 1u));
        if (value6 != 1u) goto done84;
        indirect371((value5 + 4u));
        freeblock(value5);
    done84:;
        store<U8>(framebase, 1280, 0u);
    }
    if (load<U8>(framebase, 1288)) {
        value5 = load<U32>(framebase, 1284);
        word0 = value5;
        if (word0 != 4294967295u) {
            releasepathid(value5);
            store<U32>(framebase, 1284, 4294967295u);
        }
        store<U8>(framebase, 1288, 0u);
    }
    value10 = framebase + 744u;
    value13 = framebase + 700u;
    value6 = 0u;
    do {
        store<U8>(framebase, 838, 0u);
        store<U32>(framebase, 808, value10);
        store<U32>(framebase, 732, value13);
        store<U16>(framebase, 836, 0u);
        store<U32>(framebase, 832, 4294967295u);
        store<U16>(framebase, 820, 0u);
        store<U64>(framebase, 812, 137438953472ull);
        store<U64>(framebase, 736, 274877906944ull);
        store<U64>(framebase, 692, 274877906944ull);
        store<U8>(framebase, 856, 0u);
        store<U8>(framebase, 852, 0u);
        store<U8>(framebase, 848, 0u);
        store<U8>(framebase, 840, 0u);
        store<U64>(framebase, 824, 4ull);
        value17 = F32(((F64(value6) * 6.283185307179586) / 12.0));
        value18 = sinef(value17);
        value5 = framebase + 432u;
        store<U32>(framebase, 688, value5);
        value18 = (value18 * 25.0f) + -8.75f;
        store<F32>(framebase, 4, value18);
        store<F32>(framebase, 12, (value18 + 17.5f));
        value17 = (cosinef(value17) * 25.0f) + -8.75f;
        store<F32>(framebase, 0, value17);
        store<F32>(framebase, 8, (value17 + 17.5f));
        word0 = mathusers483(value5, framebase, 0.0f, 180.0f);
        value12 = mathusers483(word0, framebase, 180.0f, 180.0f);
        if (load<U8>(framebase, 848)) {
            value5 = load<U32>(framebase, 840);
            word0 = value5;
            if (!word0) goto done89;
            value14 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value14 - 1u));
            if (value14 != 1u) goto done89;
            indirect371((value5 + 4u));
            freeblock(value5);
        done89:;
            store<U8>(framebase, 848, 0u);
        }
        if (load<U8>(framebase, 856)) {
            value5 = load<U32>(framebase, 852);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(framebase, 852, 4294967295u);
            }
            store<U8>(framebase, 856, 0u);
        }
        owners563(framebase, value7, value12);
        value12 = owners516(value7, framebase);
        if (!load<U8>(framebase, 424)) goto done92;
        value5 = load<U32>(framebase, 420);
        word0 = value5;
        if (word0 == 4294967295u) goto done92;
        releasepathid(value5);
        store<U32>(framebase, 420, 4294967295u);
    done92:;
        if (!load<U8>(framebase, 416)) goto done93;
        value5 = load<U32>(framebase, 408);
        word0 = value5;
        if (!word0) goto done93;
        value14 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value14 - 1u));
        if (value14 != 1u) goto done93;
        indirect371((value5 + 4u));
        freeblock(value5);
    done93:;
        if (!(U32(load<U8>(framebase, 384)) & 1u)) goto done94;
        value5 = load<U32>(framebase, 376);
        word0 = value5;
        if (!word0) goto done94;
        freeblock(value5);
    done94:;
        if (!(U32(load<U8>(framebase, 308)) & 1u)) goto done95;
        value5 = load<U32>(framebase, 300);
        word0 = value5;
        if (!word0) goto done95;
        freeblock(value5);
    done95:;
        if (!(U32(load<U8>(framebase, 264)) & 1u)) goto done96;
        value5 = load<U32>(framebase, 256);
        word0 = value5;
        if (!word0) goto done96;
        freeblock(value5);
    done96:;
        if (!load<U8>(framebase, 856)) goto done97;
        value5 = load<U32>(framebase, 852);
        word0 = value5;
        if (word0 == 4294967295u) goto done97;
        releasepathid(value5);
        store<U32>(framebase, 852, 4294967295u);
    done97:;
        if (!load<U8>(framebase, 848)) goto done98;
        value5 = load<U32>(framebase, 840);
        word0 = value5;
        if (!word0) goto done98;
        value14 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value14 - 1u));
        if (value14 != 1u) goto done98;
        indirect371((value5 + 4u));
        freeblock(value5);
    done98:;
        if (!(U32(load<U8>(framebase, 816)) & 1u)) goto done99;
        value5 = load<U32>(framebase, 808);
        word0 = value5;
        if (!word0) goto done99;
        freeblock(value5);
    done99:;
        if (!(U32(load<U8>(framebase, 740)) & 1u)) goto done100;
        value5 = load<U32>(framebase, 732);
        word0 = value5;
        if (!word0) goto done100;
        freeblock(value5);
    done100:;
        if (!(U32(load<U8>(framebase, 696)) & 1u)) goto done101;
        value5 = load<U32>(framebase, 688);
        word0 = value5;
        if (!word0) goto done101;
        freeblock(value5);
    done101:;
        ++value6;
        word0 = value6;
    } while (word0 != 12u);
    owners629(5331228u, value12);
    if (!load<U8>(framebase, 1288)) goto done102;
    value5 = load<U32>(framebase, 1284);
    word0 = value5;
    if (word0 == 4294967295u) goto done102;
    releasepathid(value5);
    store<U32>(framebase, 1284, 4294967295u);
done102:;
    if (!load<U8>(framebase, 1280)) goto done103;
    value5 = load<U32>(framebase, 1272);
    word0 = value5;
    if (!word0) goto done103;
    value6 = load<U32>(value5, 0);
    store<U32>(value5, 0, (value6 - 1u));
    if (value6 != 1u) goto done103;
    indirect371((value5 + 4u));
    freeblock(value5);
done103:;
    if (!(U32(load<U8>(framebase, 1248)) & 1u)) goto done104;
    value5 = load<U32>(framebase, 1240);
    word0 = value5;
    if (!word0) goto done104;
    freeblock(value5);
done104:;
    if (!(U32(load<U8>(framebase, 1172)) & 1u)) goto done105;
    value5 = load<U32>(framebase, 1164);
    word0 = value5;
    if (!word0) goto done105;
    freeblock(value5);
done105:;
    if (!(U32(load<U8>(framebase, 1128)) & 1u)) goto done106;
    value5 = load<U32>(framebase, 1120);
    word0 = value5;
    if (!word0) goto done106;
    freeblock(value5);
done106:;
    clientmem::popframe(framebase, 1296);
    store<U8>(5331656u, 0, 1u);
branch82:;
    if (!load<U8>(5332088u, 0)) {
        browserhooks403(5331660u, 5331228u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(5332088u, 0, 1u);
    }
    store<U8>(frame, 42, 255u);
    store<U16>(frame, 592, 65535u);
    store<U8>(frame, 594, 255u);
    store<U16>(frame, 40, 65535u);
    setfillcolor(load<U32>(frame, 844), (frame + 40u));
    scratch3 = load<U32>(frame, 844);
    value5 = owners382(5331228u);
    word0 = value5;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(scratch3);
        word0 = load<U32>(scratch3, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5331616u, 0)));
    }
    store<U8>(frame, 38, 207u);
    store<U16>(frame, 584, 53199u);
    store<U8>(frame, 586, 207u);
    store<U16>(frame, 36, 53199u);
    setfillcolor(load<U32>(frame, 844), (frame + 36u));
    scratch3 = load<U32>(frame, 844);
    value5 = owners382(5331660u);
    word0 = value5;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(scratch3);
        word0 = load<U32>(scratch3, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5332048u, 0)));
    }
    store<U8>(frame, 34, U32(load<U8>(frame, 618)));
    store<U16>(frame, 32, U32(load<U16>(frame, 616)));
    setfillcolor(load<U32>(frame, 844), (frame + 32u));
    word0 = load<U32>(frame, 844);
    beginpath(load<U32>(word0, 228));
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    value17 = value21 * 0.5f;
    arcpath(load<U32>(scratch3, 228), 0.0f, 0.0f, (value17 + 25.0f), 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 844);
    fillpath(load<U32>(word0, 228));
    store<U8>(frame, 30, U32(load<U8>(frame, 634)));
    store<U16>(frame, 28, U32(load<U16>(frame, 632)));
    setfillcolor(load<U32>(frame, 844), (frame + 28u));
    word0 = load<U32>(frame, 844);
    beginpath(load<U32>(word0, 228));
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    arcpath(load<U32>(scratch3, 228), 0.0f, 0.0f, (25.0f - value17), 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 844);
    fillpath(load<U32>(word0, 228));
    goto done78;
branch81:;
    if (value8 == 6u) {
        if (!load<U8>(5332520u, 0)) {
            framebase2 = clientmem::pushframe(16);
            store<U32>(5332492u, 0, 4294967295u);
            store<U32>(5332468u, 0, 5332404u);
            store<U32>(5332392u, 0, 5332360u);
            store<U32>(5332348u, 0, 5332092u);
            store<U64>(5332484u, 0, 4ull);
            store<U64>(5332472u, 0, 137438953472ull);
            store<U64>(5332396u, 0, 274877906944ull);
            store<U64>(5332352u, 0, 274877906944ull);
            store<U8>(5332498u, 0, 0u);
            store<U16>(5332480u, 0, 0u);
            store<U16>(5332496u, 0, 0u);
            store<U8>(5332516u, 0, 0u);
            store<U8>(5332512u, 0, 0u);
            store<U8>(5332508u, 0, 0u);
            store<U8>(5332500u, 0, 0u);
            store<U32>(5332492u, 0, 0u);
            store<U64>(framebase2, 0, 4742853360621322544ull);
            browserhooks395(5332348u, framebase2);
            store<U8>(framebase2, 15, 0u);
            browserhooks380(5332392u, (framebase2 + 15u));
            if (((U32(load<U8>(5332496u, 0)) - 1u) & 255u) <= 1u) {
                store<U8>(5332496u, 0, 0u);
            }
            store<U32>(5332484u, 0, 4u);
            if (load<U8>(5332508u, 0)) {
                value5 = load<U32>(5332500u, 0);
                word0 = value5;
                if (!word0) goto done114;
                value6 = load<U32>(value5, 0);
                store<U32>(value5, 0, (value6 - 1u));
                if (value6 != 1u) goto done114;
                indirect371((value5 + 4u));
                freeblock(value5);
            done114:;
                store<U8>(5332508u, 0, 0u);
            }
            if (load<U8>(5332516u, 0)) {
                value5 = load<U32>(5332512u, 0);
                word0 = value5;
                if (word0 != 4294967295u) {
                    releasepathid(value5);
                    store<U32>(5332512u, 0, 4294967295u);
                }
                store<U8>(5332516u, 0, 0u);
            }
            value5 = 1u;
            do {
                value31 = (value5 & 1u) ? 0.95 : 1.05;
                value17 = F32((((F64(value5) * 6.283185307179586) / 40.0) + 1.5707963267948966));
                store<F32>(framebase2, 4, (F32((value31 * (F64((sinef(value17) * 25.0f)))))));
                store<F32>(framebase2, 0, (F32((value31 * (F64((cosinef(value17) * 25.0f)))))));
                recordwriters387(5332092u);
                browserhooks395(5332348u, framebase2);
                store<U8>(framebase2, 15, 1u);
                browserhooks380(5332392u, (framebase2 + 15u));
                store<U32>(5332488u, 0, (load<U32>(5332488u, 0) | 1u));
                if (load<U8>(5332508u, 0)) {
                    value6 = load<U32>(5332500u, 0);
                    word0 = value6;
                    if (!word0) goto done119;
                    value7 = load<U32>(value6, 0);
                    store<U32>(value6, 0, (value7 - 1u));
                    if (value7 != 1u) goto done119;
                    indirect371((value6 + 4u));
                    freeblock(value6);
                done119:;
                    store<U8>(5332508u, 0, 0u);
                }
                if (load<U8>(5332516u, 0)) {
                    value6 = load<U32>(5332512u, 0);
                    word0 = value6;
                    if (word0 != 4294967295u) {
                        releasepathid(value6);
                        store<U32>(5332512u, 0, 4294967295u);
                    }
                    store<U8>(5332516u, 0, 0u);
                }
                ++value5;
                word0 = value5;
            } while (word0 != 40u);
            value5 = load<U32>(5332396u, 0);
            word0 = value5;
            if (!word0) goto done122;
            word0 = (value5 + load<U32>(5332392u, 0)) - 1u;
            if (U32(load<U8>(word0, 0)) == 5u) goto done122;
            recordwriters387(5332092u);
            store<U8>(framebase2, 0, 5u);
            browserhooks380(5332392u, framebase2);
        done122:;
            if (load<U8>(5332508u, 0)) {
                value5 = load<U32>(5332500u, 0);
                word0 = value5;
                if (!word0) goto done124;
                value6 = load<U32>(value5, 0);
                store<U32>(value5, 0, (value6 - 1u));
                if (value6 != 1u) goto done124;
                indirect371((value5 + 4u));
                freeblock(value5);
            done124:;
                store<U8>(5332508u, 0, 0u);
            }
            if (load<U8>(5332516u, 0)) {
                value5 = load<U32>(5332512u, 0);
                word0 = value5;
                if (word0 != 4294967295u) {
                    releasepathid(value5);
                    store<U32>(5332512u, 0, 4294967295u);
                }
                store<U8>(5332516u, 0, 0u);
            }
            clientmem::popframe(framebase2, 16);
            store<U8>(5332520u, 0, 1u);
        }
        if (!load<U8>(5332952u, 0)) {
            browserhooks403(5332524u, 5332092u, 3.0f, 1u, 2u, 1.0f);
            store<U8>(5332952u, 0, 1u);
        }
        if (!load<U8>(5333384u, 0)) {
            scratch3 = frame + 152u;
            owners563(scratch3, 5332092u, 5332524u);
            owners629(5332956u, scratch3);
            owners443(scratch3);
            store<U8>(5333384u, 0, 1u);
        }
        store<U8>(frame, 50, U32(load<U8>(frame, 618)));
        store<U16>(frame, 48, U32(load<U16>(frame, 616)));
        setfillcolor(load<U32>(frame, 844), (frame + 48u));
        scratch3 = load<U32>(frame, 844);
        value5 = owners382(5332956u);
        word0 = value5;
        if (load<U32>(word0, 0) != 4294967295u) {
            applytransform(scratch3);
            word0 = load<U32>(scratch3, 228);
            word1 = load<U32>(value5, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(5333344u, 0)));
        }
        store<U8>(frame, 46, U32(load<U8>(frame, 634)));
        store<U16>(frame, 44, U32(load<U16>(frame, 632)));
        setfillcolor(load<U32>(frame, 844), (frame + 44u));
        word0 = load<U32>(frame, 844);
        beginpath(load<U32>(word0, 228));
        scratch3 = load<U32>(frame, 844);
        applytransform(scratch3);
        arcpath(load<U32>(scratch3, 228), 0.0f, 0.0f, ((value21 * -0.5f) + 22.0f), 0.0f, 6.2831854820251465f, 0u);
        word0 = load<U32>(frame, 844);
        fillpath(load<U32>(word0, 228));
        goto done78;
    }
    if (!(load<U8>(frame, 646))) goto branch130;
    if (!load<U8>(5333816u, 0)) {
        framebase3 = clientmem::pushframe(16);
        store<U32>(5333788u, 0, 4294967295u);
        store<U32>(5333764u, 0, 5333700u);
        store<U32>(5333688u, 0, 5333656u);
        store<U32>(5333644u, 0, 5333388u);
        store<U64>(5333780u, 0, 4ull);
        store<U64>(5333768u, 0, 137438953472ull);
        store<U64>(5333692u, 0, 274877906944ull);
        store<U64>(5333648u, 0, 274877906944ull);
        store<U8>(5333794u, 0, 0u);
        store<U16>(5333776u, 0, 0u);
        store<U16>(5333792u, 0, 0u);
        store<U8>(5333812u, 0, 0u);
        store<U8>(5333808u, 0, 0u);
        store<U8>(5333804u, 0, 0u);
        store<U8>(5333796u, 0, 0u);
        store<U32>(5333788u, 0, 0u);
        store<U64>(framebase3, 0, 1103626240ull);
        browserhooks395(5333644u, framebase3);
        store<U8>(framebase3, 15, 0u);
        browserhooks380(5333688u, (framebase3 + 15u));
        if (((U32(load<U8>(5333792u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(5333792u, 0, 0u);
        }
        store<U32>(5333780u, 0, 4u);
        if (load<U8>(5333804u, 0)) {
            value5 = load<U32>(5333796u, 0);
            word0 = value5;
            if (!word0) goto done134;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done134;
            indirect371((value5 + 4u));
            freeblock(value5);
        done134:;
            store<U8>(5333804u, 0, 0u);
        }
        if (load<U8>(5333812u, 0)) {
            value5 = load<U32>(5333808u, 0);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(5333808u, 0, 4294967295u);
            }
            store<U8>(5333812u, 0, 0u);
        }
        value6 = 1u;
        do {
            value17 = F32(((F64(value6) * 6.283185307179586) * 0.0625));
            store<F32>(framebase3, 4, (sinef(value17) * 25.0f));
            store<F32>(framebase3, 0, (cosinef(value17) * 25.0f));
            recordwriters387(5333388u);
            browserhooks395(5333644u, framebase3);
            store<U8>(framebase3, 15, 1u);
            browserhooks380(5333688u, (framebase3 + 15u));
            store<U32>(5333784u, 0, (load<U32>(5333784u, 0) | 1u));
            if (load<U8>(5333804u, 0)) {
                value5 = load<U32>(5333796u, 0);
                word0 = value5;
                if (!word0) goto done139;
                value7 = load<U32>(value5, 0);
                store<U32>(value5, 0, (value7 - 1u));
                if (value7 != 1u) goto done139;
                indirect371((value5 + 4u));
                freeblock(value5);
            done139:;
                store<U8>(5333804u, 0, 0u);
            }
            if (load<U8>(5333812u, 0)) {
                value5 = load<U32>(5333808u, 0);
                word0 = value5;
                if (word0 != 4294967295u) {
                    releasepathid(value5);
                    store<U32>(5333808u, 0, 4294967295u);
                }
                store<U8>(5333812u, 0, 0u);
            }
            ++value6;
            word0 = value6;
        } while (word0 != 16u);
        value5 = load<U32>(5333692u, 0);
        word0 = value5;
        if (!word0) goto done142;
        word0 = (value5 + load<U32>(5333688u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done142;
        recordwriters387(5333388u);
        store<U8>(framebase3, 0, 5u);
        browserhooks380(5333688u, framebase3);
    done142:;
        if (load<U8>(5333804u, 0)) {
            value5 = load<U32>(5333796u, 0);
            word0 = value5;
            if (!word0) goto done144;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done144;
            indirect371((value5 + 4u));
            freeblock(value5);
        done144:;
            store<U8>(5333804u, 0, 0u);
        }
        if (load<U8>(5333812u, 0)) {
            value5 = load<U32>(5333808u, 0);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(5333808u, 0, 4294967295u);
            }
            store<U8>(5333812u, 0, 0u);
        }
        clientmem::popframe(framebase3, 16);
        store<U8>(5333816u, 0, 1u);
    }
    store<U8>(frame, 344, 0u);
    store<U8>(frame, 152, 0u);
    if (!value9) {
        scratch3 = frame + 152u;
        if (load<U8>(scratch3, 192)) {
            word0 = load<U32>(scratch3, 0);
            value5 = copymemory(word0, (scratch3 + 8u), 178u);
            beginpath(load<U32>(value5, 228));
            restorecanvas(load<U32>(value5, 228));
            store<U8>(scratch3, 192, 0u);
        }
        value5 = load<U32>(frame, 844);
        store<U32>(scratch3, 0, value5);
        savecanvas(load<U32>(value5, 228));
        word0 = copymemory((scratch3 + 8u), value5, 184u);
        store<U8>(scratch3, 192, 1u);
        owners1010(load<U32>(frame, 844), value11);
    }
    scratch3 = load<U32>(frame, 844);
    store<U64>(frame, 112, load<U64>(scratch3, 8));
    store<U64>(frame, 120, load<U64>(scratch3, 16));
    store<U64>(frame, 104, load<U64>(scratch3, 0));
    value31 = load<F64>(arg2, 0);
    store<U8>(scratch3, 48, 1u);
    value17 = load<F32>(scratch3, 20);
    value19 = load<F32>(scratch3, 4);
    value20 = load<F32>(scratch3, 12);
    store<F32>(scratch3, 20, (value17 + ((value19 * 0.0f) + (value20 * 0.0f))));
    value24 = load<F32>(scratch3, 16);
    value22 = load<F32>(scratch3, 0);
    value25 = load<F32>(scratch3, 8);
    store<F32>(scratch3, 16, (value24 + ((value22 * 0.0f) + (value25 * 0.0f))));
    value23 = value17 * 0.0f;
    value31 = values453((value31 * -0.003), 6.283185307179586);
    value17 = F32(trigcosine(value31));
    value18 = F32(trigsine(value31));
    store<F32>(scratch3, 12, (value23 + ((value20 * value17) - (value19 * value18))));
    value24 = value24 * 0.0f;
    store<F32>(scratch3, 8, (value24 + ((value25 * value17) - (value22 * value18))));
    store<F32>(scratch3, 4, (value23 + ((value19 * value17) + (value20 * value18))));
    store<F32>(scratch3, 0, (value24 + ((value22 * value17) + (value25 * value18))));
    value5 = load<U32>(frame, 844);
    store<U8>(value5, 48, 1u);
    value17 = load<F32>(value5, 16);
    value18 = load<F32>(value5, 0);
    value19 = value18 * 0.0f;
    value20 = load<F32>(value5, 8);
    value22 = value20 * 0.0f;
    store<F32>(value5, 16, (value17 + (value19 + value22)));
    value17 = value17 * 0.0f;
    store<F32>(value5, 8, (value17 + (value19 + (value20 * 1.0499999523162842f))));
    store<F32>(value5, 0, (value17 + ((value18 * 1.0499999523162842f) + value22)));
    value17 = load<F32>(value5, 20);
    value18 = load<F32>(value5, 4);
    value19 = value18 * 0.0f;
    value20 = load<F32>(value5, 12);
    value22 = value20 * 0.0f;
    store<F32>(value5, 20, (value17 + (value19 + value22)));
    value17 = value17 * 0.0f;
    store<F32>(value5, 12, (value17 + (value19 + (value20 * 1.0499999523162842f))));
    store<F32>(value5, 4, (value17 + ((value18 * 1.0499999523162842f) + value22)));
    store<U8>(frame, 70, U32(load<U8>(frame, 618)));
    store<U16>(frame, 68, U32(load<U16>(frame, 616)));
    setfillcolor(load<U32>(frame, 844), (frame + 68u));
    value5 = load<U32>(frame, 844);
    value6 = owners382(5333388u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5333776u, 0)));
    }
    store<U64>(scratch3, 0, load<U64>(frame, 104));
    store<U64>(scratch3, 16, load<U64>(frame, 120));
    store<U64>(scratch3, 8, load<U64>(frame, 112));
    store<U8>(scratch3, 48, 1u);
    scratch3 = load<U32>(frame, 844);
    store<U64>(frame, 112, load<U64>(scratch3, 8));
    store<U64>(frame, 120, load<U64>(scratch3, 16));
    store<U64>(frame, 104, load<U64>(scratch3, 0));
    value31 = load<F64>(arg2, 0);
    store<U8>(scratch3, 48, 1u);
    value17 = load<F32>(scratch3, 20);
    value19 = load<F32>(scratch3, 4);
    value20 = load<F32>(scratch3, 12);
    store<F32>(scratch3, 20, (value17 + ((value19 * 0.0f) + (value20 * 0.0f))));
    value24 = load<F32>(scratch3, 16);
    value22 = load<F32>(scratch3, 0);
    value25 = load<F32>(scratch3, 8);
    store<F32>(scratch3, 16, (value24 + ((value22 * 0.0f) + (value25 * 0.0f))));
    value23 = value17 * 0.0f;
    value31 = values453((value31 * 0.003), 6.283185307179586);
    value17 = F32(trigcosine(value31));
    value18 = F32(trigsine(value31));
    store<F32>(scratch3, 12, (value23 + ((value20 * value17) - (value19 * value18))));
    value24 = value24 * 0.0f;
    store<F32>(scratch3, 8, (value24 + ((value25 * value17) - (value22 * value18))));
    store<F32>(scratch3, 4, (value23 + ((value19 * value17) + (value20 * value18))));
    store<F32>(scratch3, 0, (value24 + ((value22 * value17) + (value25 * value18))));
    store<U8>(frame, 66, U32(load<U8>(frame, 634)));
    store<U16>(frame, 64, U32(load<U16>(frame, 632)));
    setfillcolor(load<U32>(frame, 844), (frame + 64u));
    value5 = load<U32>(frame, 844);
    value6 = owners382(5333388u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5333776u, 0)));
    }
    store<U8>(frame, 62, U32(load<U8>(frame, 618)));
    store<U16>(frame, 60, U32(load<U16>(frame, 616)));
    setstrokecolor(load<U32>(frame, 844), (frame + 60u));
    value6 = load<U32>(frame, 844);
    word0 = value6;
    if (U32(load<U8>(word0, 56)) != 1u) {
        store<U8>(value6, 56, 1u);
        setlinejoin(load<U32>(value6, 228), 1u);
        value6 = load<U32>(frame, 844);
    }
    store<F32>(value6, 60, value21);
    setlinewidth(load<U32>(value6, 228), value21);
    value5 = load<U32>(frame, 844);
    value6 = owners382(5333388u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        strokestoredpath(word0, load<U32>(value6, 0));
    }
    store<U64>(scratch3, 0, load<U64>(frame, 104));
    store<U64>(scratch3, 16, load<U64>(frame, 120));
    store<U64>(scratch3, 8, load<U64>(frame, 112));
    store<U8>(scratch3, 48, 1u);
    if (!load<U8>(frame, 344)) goto done78;
    word0 = load<U32>(frame, 152);
    copydest2 = copymemory(word0, (frame + 160u), 178u);
    beginpath(load<U32>(copydest2, 228));
    restorecanvas(load<U32>(copydest2, 228));
    goto done78;
branch130:;
    if (!(value13 <= 1u)) goto branch153;
    if (!load<U8>(5334676u, 0)) {
        value6 = frame + 152u;
        recordwriters1314(value6, 25.0);
        framebase4 = clientmem::pushframe(864);
        owners585((framebase4 + 432u), value6, 5329068u);
        owners585(framebase4, value6, 5329500u);
        store<U64>(5334080u, 0, 274877906944ull);
        store<U32>(5334076u, 0, 5333820u);
        word0 = browserhooks502(5334076u, (framebase4 + 688u));
        store<U64>(5334124u, 0, 274877906944ull);
        store<U32>(5334120u, 0, 5334088u);
        word0 = browserhooks501(5334120u, (framebase4 + 732u));
        store<U64>(5334200u, 0, 137438953472ull);
        store<U32>(5334196u, 0, 5334132u);
        word0 = browserhooks500(5334196u, (framebase4 + 808u));
        store<U32>(5334223u, 0, load<U32>(framebase4, 835));
        store<U64>(5334216u, 0, load<U64>(framebase4, 828));
        store<U64>(5334208u, 0, load<U64>(framebase4, 820));
        store<U8>(5334236u, 0, 0u);
        store<U8>(5334228u, 0, 0u);
        if (load<U8>(framebase4, 848)) {
            store<U32>(5334228u, 0, load<U32>(framebase4, 840));
            store<U8>(5334236u, 0, 1u);
            store<U16>(5334232u, 0, U32(load<U16>(framebase4, 844)));
            store<U32>(framebase4, 840, 0u);
        }
        store<U8>(5334244u, 0, 0u);
        store<U8>(5334240u, 0, 0u);
        if (load<U8>(framebase4, 856)) {
            store<U32>(5334240u, 0, load<U32>(framebase4, 852));
            store<U8>(5334244u, 0, 1u);
            store<U32>(framebase4, 852, 4294967295u);
        }
        store<U64>(5334508u, 0, 274877906944ull);
        store<U32>(5334504u, 0, 5334248u);
        word0 = browserhooks502(5334504u, (framebase4 + 256u));
        store<U64>(5334552u, 0, 274877906944ull);
        store<U32>(5334548u, 0, 5334516u);
        word0 = browserhooks501(5334548u, (framebase4 + 300u));
        store<U64>(5334628u, 0, 137438953472ull);
        store<U32>(5334624u, 0, 5334560u);
        word0 = browserhooks500(5334624u, (framebase4 + 376u));
        store<U32>(5334651u, 0, load<U32>(framebase4, 403));
        store<U64>(5334644u, 0, load<U64>(framebase4, 396));
        store<U64>(5334636u, 0, load<U64>(framebase4, 388));
        store<U8>(5334664u, 0, 0u);
        store<U8>(5334656u, 0, 0u);
        value5 = load<U8>(framebase4, 416);
        if (value5) {
            store<U32>(5334656u, 0, load<U32>(framebase4, 408));
            store<U8>(5334664u, 0, 1u);
            store<U16>(5334660u, 0, U32(load<U16>(framebase4, 412)));
            store<U32>(framebase4, 408, 0u);
        }
        store<U8>(5334672u, 0, 0u);
        store<U8>(5334668u, 0, 0u);
        if (load<U8>(framebase4, 424)) {
            store<U32>(5334668u, 0, load<U32>(framebase4, 420));
            store<U8>(5334672u, 0, 1u);
            store<U32>(framebase4, 420, 4294967295u);
        }
        if (!value5) goto done159;
        value5 = load<U32>(framebase4, 408);
        word0 = value5;
        if (!word0) goto done159;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done159;
        indirect371((value5 + 4u));
        freeblock(value5);
    done159:;
        if (!(U32(load<U8>(framebase4, 384)) & 1u)) goto done160;
        value5 = load<U32>(framebase4, 376);
        word0 = value5;
        if (!word0) goto done160;
        freeblock(value5);
    done160:;
        if (!(U32(load<U8>(framebase4, 308)) & 1u)) goto done161;
        value5 = load<U32>(framebase4, 300);
        word0 = value5;
        if (!word0) goto done161;
        freeblock(value5);
    done161:;
        if (!(U32(load<U8>(framebase4, 264)) & 1u)) goto done162;
        value5 = load<U32>(framebase4, 256);
        word0 = value5;
        if (!word0) goto done162;
        freeblock(value5);
    done162:;
        if (!load<U8>(framebase4, 856)) goto done163;
        value5 = load<U32>(framebase4, 852);
        word0 = value5;
        if (word0 == 4294967295u) goto done163;
        releasepathid(value5);
        store<U32>(framebase4, 852, 4294967295u);
    done163:;
        if (!load<U8>(framebase4, 848)) goto done164;
        value5 = load<U32>(framebase4, 840);
        word0 = value5;
        if (!word0) goto done164;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done164;
        indirect371((value5 + 4u));
        freeblock(value5);
    done164:;
        if (!(U32(load<U8>(framebase4, 816)) & 1u)) goto done165;
        value5 = load<U32>(framebase4, 808);
        word0 = value5;
        if (!word0) goto done165;
        freeblock(value5);
    done165:;
        if (!(U32(load<U8>(framebase4, 740)) & 1u)) goto done166;
        value5 = load<U32>(framebase4, 732);
        word0 = value5;
        if (!word0) goto done166;
        freeblock(value5);
    done166:;
        if (!(U32(load<U8>(framebase4, 696)) & 1u)) goto done167;
        value5 = load<U32>(framebase4, 688);
        word0 = value5;
        if (!word0) goto done167;
        freeblock(value5);
    done167:;
        clientmem::popframe(framebase4, 864);
        owners443(value6);
        store<U8>(5334676u, 0, 1u);
    }
    scratch3 = clientmem::pushframe(16);
    word0 = load<U32>(frame, 80);
    value6 = U32(load<U8>(word0, 0));
    word0 = load<U32>(frame, 84);
    value5 = load<U32>(word0, 0);
    value7 = load<U32>(frame, 88);
    store<U8>(scratch3, 14, U32(load<U8>(value7, 2)));
    store<U16>(scratch3, 12, U32(load<U16>(value7, 0)));
    setfillcolor(value5, (scratch3 + 12u));
    word0 = load<U32>(frame, 84);
    value5 = load<U32>(word0, 0);
    if (value6) {
        value6 = owners382(5333820u);
        word0 = value6;
        if (load<U32>(word0, 0) != 4294967295u) {
            applytransform(value5);
            word0 = load<U32>(value5, 228);
            word1 = load<U32>(value6, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(5334208u, 0)));
        }
        word0 = load<U32>(frame, 84);
        value5 = load<U32>(word0, 0);
        value6 = load<U32>(frame, 92);
        store<U8>(scratch3, 10, U32(load<U8>(value6, 2)));
        store<U16>(scratch3, 8, U32(load<U16>(value6, 0)));
        setstrokecolor(value5, (scratch3 + 8u));
        word0 = load<U32>(frame, 84);
        value5 = load<U32>(word0, 0);
        value6 = owners382(5333820u);
        word0 = value6;
        if (load<U32>(word0, 0) != 4294967295u) goto done169;
        goto done168;
    }
    value6 = owners382(5334248u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5334636u, 0)));
    }
    word0 = load<U32>(frame, 84);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 92);
    store<U8>(scratch3, 6, U32(load<U8>(value6, 2)));
    store<U16>(scratch3, 4, U32(load<U16>(value6, 0)));
    setstrokecolor(value5, (scratch3 + 4u));
    word0 = load<U32>(frame, 84);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5334248u);
    word0 = value6;
    if (load<U32>(word0, 0) == 4294967295u) goto done168;
done169:;
    applytransform(value5);
    word0 = load<U32>(value5, 228);
    strokestoredpath(word0, load<U32>(value6, 0));
done168:;
    clientmem::popframe(scratch3, 16);
    goto done78;
branch153:;
    if (!(value7 <= 2u)) goto branch173;
    if (!(!load<U8>(5335964u, 0))) goto branch174;
    value5 = frame + 152u;
    recordwriters1314(value5, 25.0);
    framebase5 = clientmem::pushframe(1296);
    owners585((framebase5 + 864u), value5, 5329932u);
    owners585((framebase5 + 432u), value5, 5330364u);
    owners585(framebase5, value5, 5330796u);
    store<U64>(5334940u, 0, 274877906944ull);
    store<U32>(5334936u, 0, 5334680u);
    word0 = browserhooks502(5334936u, (framebase5 + 1120u));
    store<U64>(5334984u, 0, 274877906944ull);
    store<U32>(5334980u, 0, 5334948u);
    word0 = browserhooks501(5334980u, (framebase5 + 1164u));
    store<U64>(5335060u, 0, 137438953472ull);
    store<U32>(5335056u, 0, 5334992u);
    word0 = browserhooks500(5335056u, (framebase5 + 1240u));
    store<U32>(5335083u, 0, (load<U32>((framebase5 + 1267u), 0u)));
    store<U64>(5335076u, 0, (load<U64>((framebase5 + 1260u), 0u)));
    store<U64>(5335068u, 0, load<U64>(framebase5, 1252));
    store<U8>(5335096u, 0, 0u);
    store<U8>(5335088u, 0, 0u);
    if (load<U8>((framebase5 + 1280u), 0u)) {
        store<U32>(5335088u, 0, load<U32>(framebase5, 1272));
        store<U8>(5335096u, 0, 1u);
        store<U16>(5335092u, 0, U32(load<U16>((framebase5 + 1276u), 0u)));
        store<U32>(framebase5, 1272, 0u);
    }
    store<U8>(5335104u, 0, 0u);
    store<U8>(5335100u, 0, 0u);
    if (load<U8>((framebase5 + 1288u), 0u)) {
        store<U32>(5335100u, 0, load<U32>(framebase5, 1284));
        store<U8>(5335104u, 0, 1u);
        store<U32>(framebase5, 1284, 4294967295u);
    }
    store<U64>(5335368u, 0, 274877906944ull);
    store<U32>(5335364u, 0, 5335108u);
    word0 = browserhooks502(5335364u, (framebase5 + 688u));
    store<U64>(5335412u, 0, 274877906944ull);
    store<U32>(5335408u, 0, 5335376u);
    word0 = browserhooks501(5335408u, (framebase5 + 732u));
    store<U64>(5335488u, 0, 137438953472ull);
    store<U32>(5335484u, 0, 5335420u);
    word0 = browserhooks500(5335484u, (framebase5 + 808u));
    store<U32>(5335511u, 0, load<U32>(framebase5, 835));
    store<U64>(5335504u, 0, load<U64>(framebase5, 828));
    store<U64>(5335496u, 0, load<U64>(framebase5, 820));
    store<U8>(5335524u, 0, 0u);
    store<U8>(5335516u, 0, 0u);
    if (load<U8>(framebase5, 848)) {
        store<U32>(5335516u, 0, load<U32>(framebase5, 840));
        store<U8>(5335524u, 0, 1u);
        store<U16>(5335520u, 0, U32(load<U16>(framebase5, 844)));
        store<U32>(framebase5, 840, 0u);
    }
    store<U8>(5335532u, 0, 0u);
    store<U8>(5335528u, 0, 0u);
    if (load<U8>(framebase5, 856)) {
        store<U32>(5335528u, 0, load<U32>(framebase5, 852));
        store<U8>(5335532u, 0, 1u);
        store<U32>(framebase5, 852, 4294967295u);
    }
    store<U64>(5335796u, 0, 274877906944ull);
    store<U32>(5335792u, 0, 5335536u);
    word0 = browserhooks502(5335792u, (framebase5 + 256u));
    store<U64>(5335840u, 0, 274877906944ull);
    store<U32>(5335836u, 0, 5335804u);
    word0 = browserhooks501(5335836u, (framebase5 + 300u));
    store<U64>(5335916u, 0, 137438953472ull);
    store<U32>(5335912u, 0, 5335848u);
    word0 = browserhooks500(5335912u, (framebase5 + 376u));
    store<U32>(5335939u, 0, load<U32>(framebase5, 403));
    store<U64>(5335932u, 0, load<U64>(framebase5, 396));
    store<U64>(5335924u, 0, load<U64>(framebase5, 388));
    store<U8>(5335952u, 0, 0u);
    store<U8>(5335944u, 0, 0u);
    value6 = load<U8>(framebase5, 416);
    if (value6) {
        store<U32>(5335944u, 0, load<U32>(framebase5, 408));
        store<U8>(5335952u, 0, 1u);
        store<U16>(5335948u, 0, U32(load<U16>(framebase5, 412)));
        store<U32>(framebase5, 408, 0u);
    }
    store<U8>(5335960u, 0, 0u);
    store<U8>(5335956u, 0, 0u);
    if (load<U8>(framebase5, 424)) {
        store<U32>(5335956u, 0, load<U32>(framebase5, 420));
        store<U8>(5335960u, 0, 1u);
        store<U32>(framebase5, 420, 4294967295u);
    }
    if (!value6) goto done181;
    value6 = load<U32>(framebase5, 408);
    word0 = value6;
    if (!word0) goto done181;
    value7 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value7 - 1u));
    if (value7 != 1u) goto done181;
    indirect371((value6 + 4u));
    freeblock(value6);
done181:;
    if (!(U32(load<U8>(framebase5, 384)) & 1u)) goto done182;
    value6 = load<U32>(framebase5, 376);
    word0 = value6;
    if (!word0) goto done182;
    freeblock(value6);
done182:;
    if (!(U32(load<U8>(framebase5, 308)) & 1u)) goto done183;
    value6 = load<U32>(framebase5, 300);
    word0 = value6;
    if (!word0) goto done183;
    freeblock(value6);
done183:;
    if (!(U32(load<U8>(framebase5, 264)) & 1u)) goto done184;
    value6 = load<U32>(framebase5, 256);
    word0 = value6;
    if (!word0) goto done184;
    freeblock(value6);
done184:;
    if (!load<U8>(framebase5, 856)) goto done185;
    value6 = load<U32>(framebase5, 852);
    word0 = value6;
    if (word0 == 4294967295u) goto done185;
    releasepathid(value6);
    store<U32>(framebase5, 852, 4294967295u);
done185:;
    if (!load<U8>(framebase5, 848)) goto done186;
    value6 = load<U32>(framebase5, 840);
    word0 = value6;
    if (!word0) goto done186;
    value7 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value7 - 1u));
    if (value7 != 1u) goto done186;
    indirect371((value6 + 4u));
    freeblock(value6);
done186:;
    if (!(U32(load<U8>(framebase5, 816)) & 1u)) goto done187;
    value6 = load<U32>(framebase5, 808);
    word0 = value6;
    if (!word0) goto done187;
    freeblock(value6);
done187:;
    if (!(U32(load<U8>(framebase5, 740)) & 1u)) goto done188;
    value6 = load<U32>(framebase5, 732);
    word0 = value6;
    if (!word0) goto done188;
    freeblock(value6);
done188:;
    if (!(U32(load<U8>(framebase5, 696)) & 1u)) goto done189;
    value6 = load<U32>(framebase5, 688);
    word0 = value6;
    if (!word0) goto done189;
    freeblock(value6);
done189:;
    if (!load<U8>(framebase5, 1288)) goto done190;
    value6 = load<U32>(framebase5, 1284);
    word0 = value6;
    if (word0 == 4294967295u) goto done190;
    releasepathid(value6);
    store<U32>(framebase5, 1284, 4294967295u);
done190:;
    if (!load<U8>(framebase5, 1280)) goto done191;
    value6 = load<U32>(framebase5, 1272);
    word0 = value6;
    if (!word0) goto done191;
    value7 = load<U32>(value6, 0);
    store<U32>(value6, 0, (value7 - 1u));
    if (value7 != 1u) goto done191;
    indirect371((value6 + 4u));
    freeblock(value6);
done191:;
    if (!(U32(load<U8>((framebase5 + 1248u), 0u)) & 1u)) goto done192;
    value6 = load<U32>(framebase5, 1240);
    word0 = value6;
    if (!word0) goto done192;
    freeblock(value6);
done192:;
    if (!(U32(load<U8>((framebase5 + 1172u), 0u)) & 1u)) goto done193;
    value6 = load<U32>(framebase5, 1164);
    word0 = value6;
    if (!word0) goto done193;
    freeblock(value6);
done193:;
    if (!(U32(load<U8>(framebase5, 1128)) & 1u)) goto done194;
    value6 = load<U32>(framebase5, 1120);
    word0 = value6;
    if (!word0) goto done194;
    freeblock(value6);
done194:;
    clientmem::popframe(framebase5, 1296);
    owners443(value5);
    store<U8>(5335964u, 0, 1u);
branch174:;
    framebase6 = clientmem::pushframe(32);
    word0 = load<U32>(frame, 600);
    switch ((load<U32>(word0, 24) - 11u)) {
        case 0: goto done199;
        case 1: goto done198;
        default: goto done197;
    }
done199:;
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 608);
    store<U8>(framebase6, 22, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 20, U32(load<U16>(value6, 0)));
    setfillcolor(value5, (framebase6 + 20u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5334680u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5335068u, 0)));
    }
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 612);
    store<U8>(framebase6, 18, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 16, U32(load<U16>(value6, 0)));
    setstrokecolor(value5, (framebase6 + 16u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5334680u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) goto done196;
    goto done195;
done198:;
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 608);
    store<U8>(framebase6, 30, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 28, U32(load<U16>(value6, 0)));
    setfillcolor(value5, (framebase6 + 28u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5335108u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5335496u, 0)));
    }
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 612);
    store<U8>(framebase6, 26, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 24, U32(load<U16>(value6, 0)));
    setstrokecolor(value5, (framebase6 + 24u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5335108u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) goto done196;
    goto done195;
done197:;
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 608);
    store<U8>(framebase6, 14, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 12, U32(load<U16>(value6, 0)));
    setfillcolor(value5, (framebase6 + 12u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5335536u);
    word0 = value6;
    if (load<U32>(word0, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value6, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5335924u, 0)));
    }
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = load<U32>(frame, 612);
    store<U8>(framebase6, 10, U32(load<U8>(value6, 2)));
    store<U16>(framebase6, 8, U32(load<U16>(value6, 0)));
    setstrokecolor(value5, (framebase6 + 8u));
    word0 = load<U32>(frame, 604);
    value5 = load<U32>(word0, 0);
    value6 = owners382(5335536u);
    word0 = value6;
    if (load<U32>(word0, 0) == 4294967295u) goto done195;
done196:;
    applytransform(value5);
    word0 = load<U32>(value5, 228);
    strokestoredpath(word0, load<U32>(value6, 0));
done195:;
    clientmem::popframe(framebase6, 32);
    goto done78;
branch173:;
    store<U8>(frame, 58, U32(load<U8>(frame, 618)));
    store<U16>(frame, 56, U32(load<U16>(frame, 616)));
    setfillcolor(scratch3, (frame + 56u));
    word0 = load<U32>(frame, 844);
    beginpath(load<U32>(word0, 228));
    value17 = value21 * 0.5f;
    recordreaders1668(load<U32>(frame, 844), (F64((value17 + 25.0f))));
    word0 = load<U32>(frame, 844);
    fillpath(load<U32>(word0, 228));
    store<U8>(frame, 54, U32(load<U8>(frame, 634)));
    store<U16>(frame, 52, U32(load<U16>(frame, 632)));
    setfillcolor(load<U32>(frame, 844), (frame + 52u));
    word0 = load<U32>(frame, 844);
    beginpath(load<U32>(word0, 228));
    recordreaders1668(load<U32>(frame, 844), (F64((25.0f - value17))));
    word0 = load<U32>(frame, 844);
    fillpath(load<U32>(word0, 228));
done78:;
    if (!value9) {
        owners1010(load<U32>(frame, 844), value11);
    }
    store<U32>(frame, 132, arg2);
    store<U32>(frame, 116, arg3);
    store<U32>(frame, 148, (frame + 646u));
    store<U32>(frame, 144, (frame + 652u));
    store<U32>(frame, 140, (frame + 650u));
    store<U32>(frame, 136, (frame + 640u));
    store<U32>(frame, 128, (frame + 649u));
    store<U32>(frame, 124, (frame + 624u));
    store<U32>(frame, 120, (frame + 651u));
    store<U32>(frame, 112, (frame + 844u));
    store<U32>(frame, 108, (frame + 647u));
    store<U32>(frame, 104, (frame + 648u));
    value6 = load<U32>(frame, 844);
    savecanvas(load<U32>(value6, 228));
    value11 = copymemory(((frame + 152u) | 4u), value6, 184u);
    if (value15) goto done206;
    if (load<U8>(frame, 651)) goto done206;
    if (U32(load<U8>(arg3, 13)) & 20u) {
    done206:;
        value31 = 1.0;
        value32 = F64(load<F32>(arg2, 28));
        decimal0 = 0.0 - value32;
        word3 = load<U8>(frame, 650);
        value33 = word3 ? 1.0 : 0.2;
        if (!U32(value33 > 0.99999)) {
            decimal1 = (recordwriters543((1.0 - value33))) * 0.06;
            decimal1 = decimal1 * F64(load<F32>(frame, 652));
            value31 = -expmone(decimal1);
        }
        minimum8 = __builtin_wasm_min_f64(value31, 1.0);
        value33 = U32(value31 < 0.0) ? 0.0 : minimum8;
        value31 = (decimal0 * value33) + value32;
        if (!U32(value33 > 0.0)) goto done204;
        if (value31 != value32) goto done204;
        value31 = nextfloat(value32, 0.0);
        goto done204;
    }
    value32 = F64(load<F32>(arg2, 28));
    scratch3 = U32(load<U8>(frame, 650));
    if (U32(load<U8>(arg3, 8)) & 1u) {
        value31 = 1.0;
        value33 = scratch3 ? 1.0 : 0.4;
        if (!U32(value33 > 0.99999)) {
            decimal0 = (recordwriters543((1.0 - value33))) * 0.06;
            decimal0 = decimal0 * F64(load<F32>(frame, 652));
            value31 = -expmone(decimal0);
        }
        minimum9 = __builtin_wasm_min_f64(value31, 1.0);
        value33 = U32(value31 < 0.0) ? 0.0 : minimum9;
        value31 = ((1.0 - value32) * value33) + value32;
        if (!U32(value33 > 0.0)) goto done204;
        if (value31 != value32) goto done204;
        value31 = nextfloat(value32, 1.0);
        goto done204;
    }
    value31 = 1.0;
    value33 = scratch3 ? 1.0 : 0.2;
    if (!U32(value33 > 0.99999)) {
        decimal0 = (recordwriters543((1.0 - value33))) * 0.06;
        decimal0 = decimal0 * F64(load<F32>(frame, 652));
        value31 = -expmone(decimal0);
    }
    minimum10 = __builtin_wasm_min_f64(value31, 1.0);
    value33 = U32(value31 < 0.0) ? 0.0 : minimum10;
    value31 = ((0.0 - value32) * value33) + value32;
    if (!U32(value33 > 0.0)) goto done204;
    if (value31 != value32) goto done204;
    value31 = nextfloat(value32, 0.0);
done204:;
    value17 = F32(value31);
    store<F32>(arg2, 28, value17);
    if (F64(value17) < 0.0001) {
        store<U32>(arg2, 28, 0u);
        goto done213;
    }
    scratch3 = U32(load<U8>(frame, 647));
    if (value8 == 1u) goto done212;
    if ((scratch3 & 255u)) goto done212;
    word0 = load<U32>(frame, 844);
    beginpath(load<U32>(word0, 228));
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    movepath(load<U32>(scratch3, 228), -14.0f, -14.0f);
    value17 = load<F32>(arg2, 28);
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    linepath(load<U32>(scratch3, 228), 0.0f, ((value17 * 9.0f) + -14.0f));
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    linepath(load<U32>(scratch3, 228), 14.0f, -14.0f);
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    linepath(load<U32>(scratch3, 228), 14.0f, 6.0f);
    scratch3 = load<U32>(frame, 844);
    applytransform(scratch3);
    linepath(load<U32>(scratch3, 228), -14.0f, 6.0f);
    word0 = load<U32>(frame, 844);
    closepath(load<U32>(word0, 228));
    word0 = load<U32>(frame, 844);
    clippath(load<U32>(word0, 228));
done213:;
    scratch3 = U32(load<U8>(frame, 647));
done212:;
    if (scratch3 & 255u) {
        scratch3 = load<U32>(frame, 844);
        store<U8>(scratch3, 48, 1u);
        value17 = load<F32>(scratch3, 16);
        value18 = load<F32>(scratch3, 0);
        value19 = value18 * 0.0f;
        value20 = load<F32>(scratch3, 8);
        value22 = value20 * 0.0f;
        store<F32>(scratch3, 16, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(scratch3, 8, (value17 + (value19 + (value20 * 5.0f))));
        store<F32>(scratch3, 0, (value17 + ((value18 * 5.0f) + value22)));
        value17 = load<F32>(scratch3, 20);
        value18 = load<F32>(scratch3, 4);
        value19 = value18 * 0.0f;
        value20 = load<F32>(scratch3, 12);
        value22 = value20 * 0.0f;
        store<F32>(scratch3, 20, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(scratch3, 12, (value17 + (value19 + (value20 * 5.0f))));
        store<F32>(scratch3, 4, (value17 + ((value18 * 5.0f) + value22)));
        paths1008((frame + 104u), 0.0f, 0.0f, 0u);
        goto done215;
    }
    if (value8 == 1u) {
        scratch3 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(scratch3, 8));
        store<U64>(frame, 96, load<U64>(scratch3, 16));
        store<U64>(frame, 80, load<U64>(scratch3, 0));
        store<U8>(scratch3, 48, 1u);
        value22 = load<F32>(scratch3, 16);
        value25 = value22 * 0.0f;
        value17 = load<F32>(scratch3, 0);
        value18 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 0, (value25 + (value17 + (value18 * 0.0f))));
        value24 = load<F32>(scratch3, 20);
        value19 = load<F32>(scratch3, 4);
        value20 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 20, (value24 + ((value19 * -10.0f) + (value20 * -10.0f))));
        value24 = value24 * 0.0f;
        store<F32>(scratch3, 12, (value24 + (value20 + (value19 * 0.0f))));
        store<F32>(scratch3, 4, (value24 + (value19 + (value20 * 0.0f))));
        store<F32>(scratch3, 16, (value22 + ((value17 * -10.0f) + (value18 * -10.0f))));
        store<F32>(scratch3, 8, (value25 + (value18 + (value17 * 0.0f))));
        value5 = load<U32>(frame, 844);
        store<U8>(value5, 48, 1u);
        value19 = load<F32>(value5, 16);
        value17 = load<F32>(value5, 0);
        value18 = load<F32>(value5, 8);
        store<F32>(value5, 16, (value19 + ((value17 * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(value5, 8, (value19 + ((value17 * -0.06279052048921585f) + (value18 * -0.9980267286300659f))));
        store<F32>(value5, 0, (value19 + ((value17 * -0.9980267286300659f) + (value18 * 0.06279052048921585f))));
        value19 = load<F32>(value5, 20);
        value17 = load<F32>(value5, 4);
        value18 = load<F32>(value5, 12);
        store<F32>(value5, 20, (value19 + ((value17 * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(value5, 12, (value19 + ((value17 * -0.06279052048921585f) + (value18 * -0.9980267286300659f))));
        store<F32>(value5, 4, (value19 + ((value17 * -0.9980267286300659f) + (value18 * 0.06279052048921585f))));
        value9 = frame + 104u;
        paths1008(value9, 0.0f, 0.0f, 0u);
        store<U64>(scratch3, 16, load<U64>(frame, 96));
        store<U64>(scratch3, 8, load<U64>(frame, 88));
        store<U64>(scratch3, 0, load<U64>(frame, 80));
        store<U8>(scratch3, 48, 1u);
        scratch3 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(scratch3, 8));
        store<U64>(frame, 96, load<U64>(scratch3, 16));
        store<U64>(frame, 80, load<U64>(scratch3, 0));
        store<U8>(scratch3, 48, 1u);
        value19 = load<F32>(scratch3, 16);
        value20 = value19 * 0.0f;
        value17 = load<F32>(scratch3, 0);
        value18 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 0, (value20 + (value17 + (value18 * 0.0f))));
        store<F32>(scratch3, 8, (value20 + (value18 + (value17 * 0.0f))));
        store<F32>(scratch3, 16, (value19 + ((value17 * 10.0f) + (value18 * 8.0f))));
        value19 = load<F32>(scratch3, 20);
        value20 = value19 * 0.0f;
        value17 = load<F32>(scratch3, 4);
        value18 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 4, (value20 + (value17 + (value18 * 0.0f))));
        store<F32>(scratch3, 12, (value20 + (value18 + (value17 * 0.0f))));
        store<F32>(scratch3, 20, (value19 + ((value17 * 10.0f) + (value18 * 8.0f))));
        value5 = load<U32>(frame, 844);
        store<U8>(value5, 48, 1u);
        value19 = load<F32>(value5, 16);
        value17 = load<F32>(value5, 0);
        value18 = load<F32>(value5, 8);
        store<F32>(value5, 16, (value19 + ((value17 * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(value5, 8, (value19 + ((value17 * 0.09410831332206726f) + (value18 * 0.995561957359314f))));
        store<F32>(value5, 0, (value19 + ((value17 * 0.995561957359314f) + (value18 * -0.09410831332206726f))));
        value19 = load<F32>(value5, 20);
        value17 = load<F32>(value5, 4);
        value18 = load<F32>(value5, 12);
        store<F32>(value5, 20, (value19 + ((value17 * 0.0f) + (value18 * 0.0f))));
        value19 = value19 * 0.0f;
        store<F32>(value5, 12, (value19 + ((value17 * 0.09410831332206726f) + (value18 * 0.995561957359314f))));
        store<F32>(value5, 4, (value19 + ((value17 * 0.995561957359314f) + (value18 * -0.09410831332206726f))));
        paths1008(value9, 0.0f, 0.0f, 1u);
        store<U64>(scratch3, 16, load<U64>(frame, 96));
        store<U64>(scratch3, 8, load<U64>(frame, 88));
        store<U64>(scratch3, 0, load<U64>(frame, 80));
        store<U8>(scratch3, 48, 1u);
        goto done215;
    }
    scratch3 = frame + 104u;
    paths1008(scratch3, -7.0f, -5.0f, 0u);
    paths1008(scratch3, 7.0f, -5.0f, 1u);
done215:;
    copydest3 = copymemory(value6, value11, 178u);
    beginpath(load<U32>(copydest3, 228));
    restorecanvas(load<U32>(copydest3, 228));
    if (!load<U8>(frame, 647)) {
        scratch3 = load<U32>(frame, 844);
        store<U8>(scratch3, 48, 1u);
        value17 = 0.0f;
        value20 = load<F32>(scratch3, 16);
        value22 = load<F32>(scratch3, 0);
        value25 = value22 * 0.0f;
        value18 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 16, (value20 + (value25 + (value18 * 10.0f))));
        value24 = load<F32>(scratch3, 20);
        value23 = value24 * 0.0f;
        value26 = load<F32>(scratch3, 4);
        value27 = value26 * 0.0f;
        value19 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 12, (value23 + (value27 + value19)));
        value20 = value20 * 0.0f;
        store<F32>(scratch3, 8, (value20 + (value25 + value18)));
        store<F32>(scratch3, 0, (value20 + (value22 + (value18 * 0.0f))));
        store<F32>(scratch3, 20, (value24 + (value27 + (value19 * 10.0f))));
        store<F32>(scratch3, 4, (value23 + (value26 + (value19 * 0.0f))));
        scratch3 = 6u;
        if (value8 == 1u) {
            scratch3 = load<U32>(frame, 844);
            store<U8>(scratch3, 48, 1u);
            value25 = load<F32>(scratch3, 16);
            value18 = load<F32>(scratch3, 0);
            value19 = load<F32>(scratch3, 8);
            store<F32>(scratch3, 16, (value25 + ((value18 * -8.0f) + (value19 * -3.0f))));
            value24 = load<F32>(scratch3, 20);
            value23 = value24 * 0.0f;
            value20 = load<F32>(scratch3, 4);
            value22 = load<F32>(scratch3, 12);
            store<F32>(scratch3, 12, (value23 + ((value20 * 0.0f) + value22)));
            value25 = value25 * 0.0f;
            store<F32>(scratch3, 8, (value25 + (value19 + (value18 * 0.0f))));
            store<F32>(scratch3, 0, (value25 + (value18 + (value19 * 0.0f))));
            store<F32>(scratch3, 20, (value24 + ((value20 * -8.0f) + (value22 * -3.0f))));
            store<F32>(scratch3, 4, (value23 + (value20 + (value22 * 0.0f))));
            scratch3 = load<U32>(frame, 844);
            store<U8>(scratch3, 48, 1u);
            value20 = load<F32>(scratch3, 16);
            value18 = load<F32>(scratch3, 0);
            value19 = load<F32>(scratch3, 8);
            store<F32>(scratch3, 16, (value20 + ((value18 * 0.0f) + (value19 * 0.0f))));
            value20 = value20 * 0.0f;
            store<F32>(scratch3, 8, (value20 + ((value18 * -0.5877852439880371f) + (value19 * 0.80901700258255f))));
            store<F32>(scratch3, 0, (value20 + ((value18 * 0.80901700258255f) + (value19 * 0.5877852439880371f))));
            value20 = load<F32>(scratch3, 20);
            value18 = load<F32>(scratch3, 4);
            value19 = load<F32>(scratch3, 12);
            store<F32>(scratch3, 20, (value20 + ((value18 * 0.0f) + (value19 * 0.0f))));
            value20 = value20 * 0.0f;
            store<F32>(scratch3, 12, (value20 + ((value18 * -0.5877852439880371f) + (value19 * 0.80901700258255f))));
            store<F32>(scratch3, 4, (value20 + ((value18 * 0.80901700258255f) + (value19 * 0.5877852439880371f))));
            scratch3 = 3u;
        }
        if (load<U8>(frame, 649)) goto done220;
        value17 = -5.0f;
        if ((U32(load<U8>(frame, 651)) | value15)) goto done220;
        if ((U32(load<U8>(arg3, 13)) & 20u)) goto done220;
        value5 = load<U32>(arg3, 8);
        word0 = value5;
        if ((word0 & 1u)) goto done220;
        value17 = (value5 & 2u) ? -3.0f : 5.0f;
    done220:;
        value31 = 1.0;
        word2 = load<U8>(frame, 646);
        value33 = F64((word2 ? (value17 * 0.5f) : value17));
        value32 = F64(load<F32>(arg2, 24));
        decimal0 = value33 - value32;
        word3 = load<U8>(frame, 650);
        value34 = word3 ? 1.0 : 0.4;
        if (!U32(value34 > 0.99999)) {
            decimal1 = (recordwriters543((1.0 - value34))) * 0.06;
            decimal1 = decimal1 * F64(load<F32>(frame, 652));
            value31 = -expmone(decimal1);
        }
        minimum11 = __builtin_wasm_min_f64(value31, 1.0);
        value34 = U32(value31 < 0.0) ? 0.0 : minimum11;
        value31 = (decimal0 * value34) + value32;
        if (!U32(value34 > 0.0)) goto done223;
        if (value31 != value32) goto done223;
        value31 = nextfloat(value32, value33);
    done223:;
        store<F32>(arg2, 24, F32(value31));
        word0 = load<U32>(frame, 844);
        beginpath(load<U32>(word0, 228));
        value5 = load<U32>(frame, 844);
        applytransform(value5);
        movepath(load<U32>(value5, 228), (F32(S32((0u - scratch3)))), 0.0f);
        value17 = load<F32>(arg2, 24);
        value5 = load<U32>(frame, 844);
        applytransform(value5);
        quadraticpath(load<U32>(value5, 228), 0.0f, value17, F32(S32(scratch3)), 0.0f);
        store<U8>(frame, 10, U32(load<U8>(frame, 626)));
        store<U16>(frame, 8, U32(load<U16>(frame, 624)));
        setstrokecolor(load<U32>(frame, 844), (frame + 8u));
        scratch3 = load<U32>(frame, 844);
        store<U32>(scratch3, 60, 1069547520u);
        setlinewidth(load<U32>(scratch3, 228), 1.5f);
        scratch3 = load<U32>(frame, 844);
        if (load<U32>(scratch3, 52) != 1u) {
            store<U32>(scratch3, 52, 1u);
            setlinecap(load<U32>(scratch3, 228), 1u);
            scratch3 = load<U32>(frame, 844);
        }
        applytransform(scratch3);
        strokepath(load<U32>(scratch3, 228));
        scratch3 = load<U32>(frame, 844);
        store<U8>(scratch3, 48, 1u);
        value19 = load<F32>(scratch3, 16);
        value20 = load<F32>(scratch3, 0);
        value22 = value20 * 0.0f;
        value17 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 16, (value19 + (value22 + (value17 * -10.0f))));
        value25 = load<F32>(scratch3, 20);
        value24 = value25 * 0.0f;
        value23 = load<F32>(scratch3, 4);
        value26 = value23 * 0.0f;
        value18 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 12, (value24 + (value26 + value18)));
        value19 = value19 * 0.0f;
        store<F32>(scratch3, 8, (value19 + (value22 + value17)));
        store<F32>(scratch3, 0, (value19 + (value20 + (value17 * 0.0f))));
        store<F32>(scratch3, 20, (value25 + (value26 + (value18 * -10.0f))));
        store<F32>(scratch3, 4, (value24 + (value23 + (value18 * 0.0f))));
    }
    scratch3 = load<U32>(arg3, 8);
    if (scratch3 & 16u) {
        if (!load<U8>(5335972u, 0)) {
            initpetals();
            initpetals();
            scratch3 = load<U32>(5718008u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 1067u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5335968u, 0, (reinterpret_cast<U32(*)(U32)>(scratch3)((frame + 152u))));
            store<U8>(5335972u, 0, 1u);
        }
        scratch3 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(scratch3, 8));
        store<U64>(frame, 96, load<U64>(scratch3, 16));
        store<U64>(frame, 80, load<U64>(scratch3, 0));
        store<U8>(scratch3, 48, 1u);
        value19 = load<F32>(scratch3, 16);
        value20 = value19 * 0.0f;
        value22 = load<F32>(scratch3, 0);
        value17 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 0, (value20 + (value22 + (value17 * 0.0f))));
        value25 = load<F32>(scratch3, 20);
        value24 = load<F32>(scratch3, 4);
        value23 = value24 * 0.0f;
        value18 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 20, (value25 + (value23 + (value18 * -13.0f))));
        value25 = value25 * 0.0f;
        store<F32>(scratch3, 12, (value25 + (value23 + value18)));
        store<F32>(scratch3, 4, (value25 + (value24 + (value18 * 0.0f))));
        value18 = value22 * 0.0f;
        store<F32>(scratch3, 16, (value19 + (value18 + (value17 * -13.0f))));
        store<F32>(scratch3, 8, (value20 + (value18 + value17)));
        value5 = load<U32>(frame, 844);
        store<U8>(value5, 48, 1u);
        value17 = load<F32>(value5, 16);
        value18 = load<F32>(value5, 0);
        value19 = value18 * 0.0f;
        value20 = load<F32>(value5, 8);
        value22 = value20 * 0.0f;
        store<F32>(value5, 16, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(value5, 8, (value17 + (value19 + (value20 * 0.5f))));
        store<F32>(value5, 0, (value17 + ((value18 * 0.5f) + value22)));
        value17 = load<F32>(value5, 20);
        value18 = load<F32>(value5, 4);
        value19 = value18 * 0.0f;
        value20 = load<F32>(value5, 12);
        value22 = value20 * 0.0f;
        store<F32>(value5, 20, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(value5, 12, (value17 + (value19 + (value20 * 0.5f))));
        store<F32>(value5, 4, (value17 + ((value18 * 0.5f) + value22)));
        store<U64>(frame, 160, 72057598332895232ull);
        store<U64>(frame, 152, 0ull);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, load<U64>(arg2, 8));
        store<U8>(frame, 180, U32(load<U8>(frame, 651)));
        arg2 = load<U32>(5335968u, 0);
        word0 = arg2;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(arg2, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(scratch3, 16, load<U64>(frame, 96));
        store<U64>(scratch3, 8, load<U64>(frame, 88));
        store<U64>(scratch3, 0, load<U64>(frame, 80));
        store<U8>(scratch3, 48, 1u);
        scratch3 = load<U32>(arg3, 8);
    }
    if (scratch3 & 32768u) {
        arg2 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(arg2, 8));
        store<U64>(frame, 96, load<U64>(arg2, 16));
        store<U64>(frame, 80, load<U64>(arg2, 0));
        scratch3 = arg2;
        if (!load<U8>(5335980u, 0)) {
            initpetals();
            initpetals();
            scratch3 = load<U32>(5720408u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 103u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5335976u, 0, (reinterpret_cast<U32(*)(U32)>(scratch3)((frame + 152u))));
            store<U8>(5335980u, 0, 1u);
            scratch3 = load<U32>(frame, 844);
        }
        store<U8>(scratch3, 48, 1u);
        value18 = load<F32>(scratch3, 16);
        value19 = load<F32>(scratch3, 0);
        value20 = value19 * 0.0f;
        value22 = load<F32>(scratch3, 8);
        value25 = value22 * 0.0f;
        store<F32>(scratch3, 16, (value18 + (value20 + value25)));
        value17 = load<F32>(scratch3, 20);
        value24 = load<F32>(scratch3, 4);
        value23 = value24 * 0.0f;
        value26 = load<F32>(scratch3, 12);
        value27 = value26 * 0.0f;
        store<F32>(scratch3, 20, (value17 + (value23 + value27)));
        value28 = value17 * 0.0f;
        value17 = F32((((F64(((value21 * 0.5f) + 25.0f))) * 1.65) / 25.0));
        store<F32>(scratch3, 12, (value28 + (value23 + (value26 * value17))));
        value18 = value18 * 0.0f;
        store<F32>(scratch3, 8, (value18 + (value20 + (value22 * value17))));
        store<F32>(scratch3, 4, (value28 + ((value24 * value17) + value27)));
        store<F32>(scratch3, 0, (value18 + ((value19 * value17) + value25)));
        store<U8>(frame, 180, 0u);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 160, 72057594037927936ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, 0ull);
        scratch3 = load<U32>(5335976u, 0);
        word0 = scratch3;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(scratch3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(arg2, 16, load<U64>(frame, 96));
        store<U64>(arg2, 8, load<U64>(frame, 88));
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U8>(arg2, 48, 1u);
        scratch3 = load<U32>(arg3, 8);
    }
    if (scratch3 & 131072u) {
        arg2 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(arg2, 8));
        store<U64>(frame, 96, load<U64>(arg2, 16));
        store<U64>(frame, 80, load<U64>(arg2, 0));
        scratch3 = arg2;
        if (!load<U8>(5335988u, 0)) {
            initpetals();
            initpetals();
            scratch3 = load<U32>(5720928u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 116u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5335984u, 0, (reinterpret_cast<U32(*)(U32)>(scratch3)((frame + 152u))));
            store<U8>(5335988u, 0, 1u);
            scratch3 = load<U32>(frame, 844);
        }
        store<U8>(scratch3, 48, 1u);
        value17 = load<F32>(scratch3, 16);
        value18 = load<F32>(scratch3, 0);
        value19 = value18 * 0.0f;
        value20 = load<F32>(scratch3, 8);
        value22 = value20 * 0.0f;
        store<F32>(scratch3, 16, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(scratch3, 8, (value17 + (value19 + (value20 * 1.25f))));
        store<F32>(scratch3, 0, (value17 + ((value18 * 1.25f) + value22)));
        value17 = load<F32>(scratch3, 20);
        value18 = load<F32>(scratch3, 4);
        value19 = value18 * 0.0f;
        value20 = load<F32>(scratch3, 12);
        value22 = value20 * 0.0f;
        store<F32>(scratch3, 20, (value17 + (value19 + value22)));
        value17 = value17 * 0.0f;
        store<F32>(scratch3, 12, (value17 + (value19 + (value20 * 1.25f))));
        store<F32>(scratch3, 4, (value17 + ((value18 * 1.25f) + value22)));
        store<U8>(frame, 180, 0u);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 160, 72057594037927936ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, 0ull);
        scratch3 = load<U32>(5335984u, 0);
        word0 = scratch3;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(scratch3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(arg2, 16, load<U64>(frame, 96));
        store<U64>(arg2, 8, load<U64>(frame, 88));
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U8>(arg2, 48, 1u);
        scratch3 = load<U32>(arg3, 8);
    }
    if (scratch3 & 65536u) {
        arg2 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(arg2, 8));
        store<U64>(frame, 96, load<U64>(arg2, 16));
        store<U64>(frame, 80, load<U64>(arg2, 0));
        scratch3 = arg2;
        if (!load<U8>(5335996u, 0)) {
            initpetals();
            initpetals();
            scratch3 = load<U32>(5720448u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 104u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5335992u, 0, (reinterpret_cast<U32(*)(U32)>(scratch3)((frame + 152u))));
            store<U8>(5335996u, 0, 1u);
            scratch3 = load<U32>(frame, 844);
        }
        store<U8>(scratch3, 48, 1u);
        value18 = load<F32>(scratch3, 16);
        value19 = load<F32>(scratch3, 0);
        value20 = value19 * 0.0f;
        value22 = load<F32>(scratch3, 8);
        value25 = value22 * 0.0f;
        store<F32>(scratch3, 16, (value18 + (value20 + value25)));
        value17 = load<F32>(scratch3, 20);
        value24 = load<F32>(scratch3, 4);
        value23 = value24 * 0.0f;
        value26 = load<F32>(scratch3, 12);
        value27 = value26 * 0.0f;
        store<F32>(scratch3, 20, (value17 + (value23 + value27)));
        value28 = value17 * 0.0f;
        value17 = F32((((F64(((value21 * 0.5f) + 25.0f))) * 1.65) / 25.0));
        store<F32>(scratch3, 12, (value28 + (value23 + (value26 * value17))));
        value18 = value18 * 0.0f;
        store<F32>(scratch3, 8, (value18 + (value20 + (value22 * value17))));
        store<F32>(scratch3, 4, (value28 + ((value24 * value17) + value27)));
        store<F32>(scratch3, 0, (value18 + ((value19 * value17) + value25)));
        store<U8>(frame, 180, 0u);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 160, 72057594037927936ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, 0ull);
        scratch3 = load<U32>(5335992u, 0);
        word0 = scratch3;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(scratch3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(arg2, 16, load<U64>(frame, 96));
        store<U64>(arg2, 8, load<U64>(frame, 88));
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U8>(arg2, 48, 1u);
        scratch3 = load<U32>(arg3, 8);
    }
    if (scratch3 & 262144u) {
        arg2 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(arg2, 8));
        store<U64>(frame, 96, load<U64>(arg2, 16));
        store<U64>(frame, 80, load<U64>(arg2, 0));
        scratch3 = arg2;
        if (!load<U8>(5336004u, 0)) {
            initpetals();
            initpetals();
            scratch3 = load<U32>(5721008u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 118u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5336000u, 0, (reinterpret_cast<U32(*)(U32)>(scratch3)((frame + 152u))));
            store<U8>(5336004u, 0, 1u);
            scratch3 = load<U32>(frame, 844);
        }
        store<U8>(scratch3, 48, 1u);
        value18 = load<F32>(scratch3, 16);
        value19 = load<F32>(scratch3, 0);
        value20 = value19 * 0.0f;
        value22 = load<F32>(scratch3, 8);
        value25 = value22 * 0.0f;
        store<F32>(scratch3, 16, (value18 + (value20 + value25)));
        value17 = load<F32>(scratch3, 20);
        value24 = load<F32>(scratch3, 4);
        value23 = value24 * 0.0f;
        value26 = load<F32>(scratch3, 12);
        value27 = value26 * 0.0f;
        store<F32>(scratch3, 20, (value17 + (value23 + value27)));
        value28 = value17 * 0.0f;
        value17 = F32((((F64(((value21 * 0.5f) + 25.0f))) * 1.65) / 25.0));
        store<F32>(scratch3, 12, (value28 + (value23 + (value26 * value17))));
        value21 = value18 * 0.0f;
        store<F32>(scratch3, 8, (value21 + (value20 + (value22 * value17))));
        store<F32>(scratch3, 4, (value28 + ((value24 * value17) + value27)));
        store<F32>(scratch3, 0, (value21 + ((value19 * value17) + value25)));
        store<U8>(frame, 180, 0u);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 160, 72057594037927936ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, 0ull);
        scratch3 = load<U32>(5336000u, 0);
        word0 = scratch3;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(scratch3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(arg2, 16, load<U64>(frame, 96));
        store<U64>(arg2, 8, load<U64>(frame, 88));
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U8>(arg2, 48, 1u);
        scratch3 = load<U32>(arg3, 8);
    }
    if (scratch3 & 16384u) {
        arg2 = load<U32>(frame, 844);
        store<U64>(frame, 88, load<U64>(arg2, 8));
        store<U64>(frame, 96, load<U64>(arg2, 16));
        store<U64>(frame, 80, load<U64>(arg2, 0));
        scratch3 = arg2;
        if (!load<U8>(5336012u, 0)) {
            initpetals();
            initpetals();
            arg3 = load<U32>(5720288u, 0);
            store<U64>(frame, 161, 0ull);
            store<U8>(frame, 176, 0u);
            store<U32>(frame, 172, 0u);
            store<U16>(frame, 152, 100u);
            store<U64>(frame, 154, 0ull);
            store<U32>(5336008u, 0, (reinterpret_cast<U32(*)(U32)>(arg3)((frame + 152u))));
            store<U8>(5336012u, 0, 1u);
            scratch3 = load<U32>(frame, 844);
        }
        store<U8>(frame, 180, 0u);
        store<U8>(frame, 192, 0u);
        store<U64>(frame, 160, 72057594037927936ull);
        store<U64>(frame, 152, 0ull);
        store<U64>(frame, 172, 0ull);
        store<U8>(frame, 168, 0u);
        store<U64>(frame, 184, 0ull);
        store<U8>(scratch3, 48, 1u);
        value21 = load<F32>(scratch3, 20);
        value18 = load<F32>(scratch3, 4);
        value19 = value18 * 0.0f;
        value17 = load<F32>(scratch3, 12);
        store<F32>(scratch3, 20, (value21 + (value19 + (value17 * -29.0f))));
        value21 = value21 * 0.0f;
        store<F32>(scratch3, 12, (value21 + (value19 + value17)));
        store<F32>(scratch3, 4, (value21 + (value18 + (value17 * 0.0f))));
        value21 = load<F32>(scratch3, 16);
        value18 = load<F32>(scratch3, 0);
        value19 = value18 * 0.0f;
        value17 = load<F32>(scratch3, 8);
        store<F32>(scratch3, 16, (value21 + (value19 + (value17 * -29.0f))));
        value21 = value21 * 0.0f;
        store<F32>(scratch3, 8, (value21 + (value19 + value17)));
        store<F32>(scratch3, 0, (value21 + (value18 + (value17 * 0.0f))));
        arg3 = load<U32>(5336008u, 0);
        word0 = arg3;
        word1 = load<U32>(frame, 844);
        word2 = frame + 152u;
        word3 = load<U32>(arg3, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        store<U64>(arg2, 16, load<U64>(frame, 96));
        store<U64>(arg2, 8, load<U64>(frame, 88));
        store<U64>(arg2, 0, load<U64>(frame, 80));
        store<U8>(arg2, 48, 1u);
        goto done235;
    }
    if (!(scratch3 & 4u)) goto done235;
    arg2 = load<U32>(frame, 844);
    store<U64>(frame, 88, load<U64>(arg2, 8));
    store<U64>(frame, 96, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 0));
    scratch3 = arg2;
    if (!load<U8>(5336020u, 0)) {
        initpetals();
        initpetals();
        arg3 = load<U32>(5716968u, 0);
        store<U64>(frame, 161, 0ull);
        store<U8>(frame, 176, 0u);
        store<U32>(frame, 172, 0u);
        store<U16>(frame, 152, 17u);
        store<U64>(frame, 154, 0ull);
        store<U32>(5336016u, 0, (reinterpret_cast<U32(*)(U32)>(arg3)((frame + 152u))));
        store<U8>(5336020u, 0, 1u);
        scratch3 = load<U32>(frame, 844);
    }
    store<U8>(frame, 180, 0u);
    store<U8>(frame, 192, 0u);
    store<U64>(frame, 160, 72057594037927936ull);
    store<U64>(frame, 152, 0ull);
    store<U64>(frame, 172, 0ull);
    store<U8>(frame, 168, 0u);
    store<U64>(frame, 184, 0ull);
    store<U8>(scratch3, 48, 1u);
    value21 = load<F32>(scratch3, 20);
    value18 = load<F32>(scratch3, 4);
    value19 = value18 * 0.0f;
    value17 = load<F32>(scratch3, 12);
    store<F32>(scratch3, 20, (value21 + (value19 + (value17 * -29.0f))));
    value21 = value21 * 0.0f;
    store<F32>(scratch3, 12, (value21 + (value19 + value17)));
    store<F32>(scratch3, 4, (value21 + (value18 + (value17 * 0.0f))));
    value21 = load<F32>(scratch3, 16);
    value18 = load<F32>(scratch3, 0);
    value19 = value18 * 0.0f;
    value17 = load<F32>(scratch3, 8);
    store<F32>(scratch3, 16, (value21 + (value19 + (value17 * -29.0f))));
    value21 = value21 * 0.0f;
    store<F32>(scratch3, 8, (value21 + (value19 + value17)));
    store<F32>(scratch3, 0, (value21 + (value18 + (value17 * 0.0f))));
    arg3 = load<U32>(5336016u, 0);
    word0 = arg3;
    word1 = load<U32>(frame, 844);
    word2 = frame + 152u;
    word3 = load<U32>(arg3, 0);
    word3 = load<U32>(word3, 168);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    store<U64>(arg2, 16, load<U64>(frame, 96));
    store<U64>(arg2, 8, load<U64>(frame, 88));
    store<U64>(arg2, 0, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
done235:;
    arg1 = copymemory(arg1, value16, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 848);
}

// 原函式 639
void paths639(U32 arg1, U32 arg2, F64 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 real0, real1, real2, real3;
    F32 minimum3;
    F32 minimum7;
    F64 value21 = 0, value22 = 0, value23 = 0, value24 = 0, decimal0;
    F64 minimum;
    F64 minimum2;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum8;
    U64 value25 = 0;
    frame = clientmem::pushframe(688);
    if (load<U32>(arg2, 228) != 4294967295u) {
        value5 = load<U32>(arg2, 224);
        word0 = load<U32>(arg2, 220);
        goto done2;
    }
    word0 = 0u;
done2:;
    value18 = viewscale(word0, value5);
    value11 = load<F32>(arg1, 640);
    value9 = load<F32>(arg1, 636);
    if (!load<U8>(arg1, 776)) goto done3;
    decimal0 = load<F64>(arg1, 768) + 500.0;
    word0 = U32(decimal0 < clockms()) ^ 4294967295u;
    value3 = U32(word0 & U32(F64(load<F32>(arg1, 712)) > 0.001));
    if (!load<U8>(arg1, 776)) goto done3;
    decimal0 = load<F64>(arg1, 768) + 500.0;
    if (decimal0 < clockms()) goto done3;
    value6 = U32(F64(load<F32>(arg1, 716)) > 0.001);
done3:;
    if (load<U8>(5775561u, 0)) {
        value5 = U32(load<U8>(5775560u, 0));
        goto done4;
    }
    store<U32>(frame, 32, 0u);
    value5 = browserint(4626125u, 303300u, (frame + 32u));
    store<U8>(5775561u, 0, 1u);
    value5 = value5 != 0u;
    store<U8>(5775560u, 0, value5);
done4:;
    value13 = value18 * value9;
    if ((value5 & 255u)) goto done6;
    word0 = !load<U8>(5775536u, 0);
    if (!U32(word0 & U32(S32(load<U32>(6568132u, 0)) <= 0))) {
        if (!load<U8>(5775537u, 0)) goto done6;
    }
    switch (load<U32>(arg1, 628)) {
        case 0: goto done8;
        case 1: goto done10;
        case 2: goto done9;
        default: goto done6;
    }
done10:;
    if (!U32(F64(load<F32>(arg1, 716)) > 0.001)) goto done6;
    value6 = 1u;
    goto done6;
done9:;
    if (!U32(F64(load<F32>(arg1, 712)) > 0.001)) goto done6;
    value3 = 1u;
    goto done6;
done8:;
    value9 = load<F32>(arg1, 712);
    real0 = value9;
    value10 = load<F32>(arg1, 716);
    real1 = value10;
    if (real0 > real1) {
        if (!U32(F64(value9) > 0.001)) goto done6;
        value3 = 1u;
        goto done6;
    }
    value6 = U32(U32(U32(value9 < value10) & U32(F64(value10) > 0.001)) | value6);
done6:;
    value9 = value11 * value18;
    value19 = value13 * 0.5f;
    value23 = F64(value3);
    decimal0 = value23;
    value22 = F64(load<F32>(arg1, 760));
    if (decimal0 > value22) {
        value21 = expmone((arg3 * -0.04158883083359671));
        minimum = __builtin_wasm_min_f64((-value21), 1.0);
        value24 = U32(value21 > 0.0) ? 0.0 : minimum;
        value21 = ((value23 - value22) * value24) + value22;
        if (!U32(value24 > 0.0)) goto done12;
        if (value21 == value22) goto done13;
        goto done12;
    }
    value21 = expmone((arg3 * -0.006321630939469577));
    minimum2 = __builtin_wasm_min_f64((-value21), 1.0);
    value24 = U32(value21 > 0.0) ? 0.0 : minimum2;
    value21 = ((value23 - value22) * value24) + value22;
    if (!U32(value24 > 0.0)) goto done12;
    if (value21 != value22) goto done12;
done13:;
    value21 = nextfloat(value22, value23);
done12:;
    value12 = value9 + value19;
    value9 = F32(value21);
    store<F32>(arg1, 760, value9);
    if (!(F64(value9) > 0.0001)) goto branch16;
    savecanvas(load<U32>(arg2, 228));
    value7 = copymemory(((frame + 496u) | 4u), arg2, 184u);
    value9 = 0.0f;
    real2 = load<F32>(arg1, 704);
    real3 = load<F32>(arg1, 720);
    value14 = real3 * load<F32>(arg1, 696);
    value10 = real2 / value14;
    minimum3 = __builtin_wasm_min_f32(value10, 1.0f);
    value17 = U32(value10 < 0.0f) ? 0.0f : minimum3;
    value10 = 1.0f - value17;
    value15 = load<F32>(arg1, 688);
    do {
        value11 = value10;
        value10 = value9;
        real0 = value10;
        value9 = value11;
        real1 = value9;
    } while (real0 > real1);
    value14 = value15 / value14;
    value20 = U32(value9 < value14) ? value9 : value14;
    real0 = load<F32>(arg1, 684);
    value9 = real0 + load<F32>(arg1, 692);
    value21 = F64(load<F32>(arg1, 760)) * 0.2;
    if (value21 != 1.0) {
        value21 = value21 * load<F64>(arg2, 168);
        minimum4 = __builtin_wasm_min_f64(value21, 1.0);
        value21 = U32(value21 < 0.0) ? 0.0 : minimum4;
        store<F64>(arg2, 168, value21);
        setopacity(load<U32>(arg2, 228), F32(value21));
    }
    store<F32>(arg2, 60, value13);
    setlinewidth(load<U32>(arg2, 228), value13);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    value16 = load<F32>(arg1, 680);
    applytransform(arg2);
    value11 = value15 - (value12 + value12);
    value15 = value17 * value11;
    value9 = value9 - value12;
    movepath(load<U32>(arg2, 228), (value15 + (value12 + value16)), value9);
    value16 = load<F32>(arg1, 680);
    applytransform(arg2);
    value10 = U32(value10 > value14) ? value10 : value20;
    linepath(load<U32>(arg2, 228), (((value17 + value10) * value11) + (value12 + value16)), value9);
    store<U8>(frame, 30, 0u);
    store<U8>(frame, 490, 0u);
    store<U16>(frame, 488, 0u);
    store<U16>(frame, 28, 0u);
    setstrokecolor(arg2, (frame + 28u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done20;
    }
    store<U32>(frame, 16, 0u);
    value3 = browserint(4626125u, 303300u, (frame + 16u));
    store<U8>(5775561u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5775560u, 0, value3);
done20:;
    if ((value3 & 255u)) goto done23;
    word0 = load<U8>(5775536u, 0);
    if (word0 | U32(S32(load<U32>(6568132u, 0)) > 0)) {
        if (!load<U8>(5775537u, 0)) goto done23;
    }
    value3 = frame + 56u;
    owners418(value3, arg2, (value15 + (value12 + load<F32>(arg1, 680))), (value9 - value19), (value11 * value10), (value13 + value13));
    store<U8>((arg1 + 1412u), 0u, value6);
    value5 = arg1 + 784u;
    owners426(value5, value3);
    if (!load<U8>(frame, 484)) goto done25;
    value3 = load<U32>(frame, 480);
    if (value3 == 4294967295u) goto done25;
    releasepathid(value3);
    store<U32>(frame, 480, 4294967295u);
done25:;
    if (!load<U8>(frame, 476)) goto done26;
    value3 = load<U32>(frame, 468);
    if (!value3) goto done26;
    value8 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value8 - 1u));
    if (value8 != 1u) goto done26;
    indirect371((value3 + 4u));
    freeblock(value3);
done26:;
    if (!(U32(load<U8>(frame, 444)) & 1u)) goto done27;
    value3 = load<U32>(frame, 436);
    if (!value3) goto done27;
    freeblock(value3);
done27:;
    if (!(U32(load<U8>(frame, 368)) & 1u)) goto done28;
    value3 = load<U32>(frame, 360);
    if (!value3) goto done28;
    freeblock(value3);
done28:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done29;
    value3 = load<U32>(frame, 316);
    if (!value3) goto done29;
    freeblock(value3);
done29:;
    word0 = arg1 + 1436u;
    if (load<U8>((arg1 + 1424u), 0u)) {
        value25 = load<U64>(arg1, 1416);
        if (value25 == 18446744073709551615ull) {
            if (!load<U8>(5774001u, 0)) goto done36;
            value9 = F32(S32(load<U32>(5773976u, 0)));
            real1 = F32(S32(load<U32>(5773980u, 0)));
            goto done33;
        }
        value8 = load<U32>(5438160u, 0);
        if (!value8) goto done36;
        value3 = load<U32>(5438168u, 0);
        value3 = value3 ? value3 : 5438176u;
        value8 = value3 + (value8 * 48u);
        do {
            if (load<U64>(value3, 0) == value25) goto done34;
            value3 = value3 + 48u;
            word1 = value3;
        } while (word1 != value8);
    done36:;
        store<U8>(arg1, 1424, 0u);
    }
    firstpointer((frame + 56u), value5);
    value5 = load<U32>(frame, 64);
    if (!load<U32>(frame, 56)) goto done30;
    value25 = load<U64>((value5 ? value5 : (frame + 72u)), 0u);
    if (!(value25 != 18446744073709551615ull)) {
        if (!load<U8>(5774001u, 0)) goto done30;
        value9 = F32(S32(load<U32>(5773976u, 0)));
        real0 = F32(S32(load<U32>(5773980u, 0))); goto done31;
    done34:;
        value9 = load<F32>(value3, 8);
        real1 = load<F32>(value3, 12);
    done33:;
        store<F32>(word0, 0, real1);
        value10 = load<F32>(arg1, 1432);
        store<F32>(arg1, 1432, value9);
        real1 = (load<F32>(arg1, 696) * ((value9 - value10) / value11)) * value18;
        store<F32>(arg1, 748, (real1 + load<F32>(arg1, 748)));
        goto done22;
    }
    value8 = load<U32>(5438160u, 0);
    if (!value8) goto done30;
    value3 = load<U32>(5438168u, 0);
    value3 = value3 ? value3 : 5438176u;
    value8 = value3 + (value8 * 48u);
    do {
        if (!(value25 != load<U64>(value3, 0))) goto branch40;
        value3 = value3 + 48u;
        word0 = value3;
    } while (word0 != value8);
    goto done30;
branch40:;
    value9 = load<F32>(value3, 8);
    real0 = load<F32>(value3, 12);
done31:;
    value10 = real0;
    store<U64>(arg1, 1416, value25);
    if (!load<U8>(arg1, 1424)) {
        store<U8>(arg1, 1424, 1u);
    }
    store<F32>(arg1, 1432, value9);
    store<F32>((arg1 + 1436u), 0u, value10);
done30:;
    freeblock(value5);
    goto done22;
done23:;
    if (!U32(load<U8>((arg1 + 1424u), 0u))) goto done22;
    store<U8>(arg1, 1424, 0u);
done22:;
    copydest = copymemory(arg2, value7, 178u);
    beginpath(load<U32>(copydest, 228));
    restorecanvas(load<U32>(copydest, 228));
    goto done15;
branch16:;
    if (!U32(load<U8>((arg1 + 1424u), 0u))) goto done15;
    store<U8>(arg1, 1424, 0u);
done15:;
    value23 = F64(value6);
    decimal0 = value23;
    value22 = F64(load<F32>(arg1, 764));
    if (decimal0 > value22) {
        arg3 = expmone((arg3 * -0.04158883083359671));
        minimum5 = __builtin_wasm_min_f64((-arg3), 1.0);
        arg3 = U32(arg3 > 0.0) ? 0.0 : minimum5;
        value21 = ((value23 - value22) * arg3) + value22;
        if (!U32(arg3 > 0.0)) goto done42;
        if (value21 == value22) goto done43;
        goto done42;
    }
    arg3 = expmone((arg3 * -0.006321630939469577));
    minimum6 = __builtin_wasm_min_f64((-arg3), 1.0);
    arg3 = U32(arg3 > 0.0) ? 0.0 : minimum6;
    value21 = ((value23 - value22) * arg3) + value22;
    if (!U32(arg3 > 0.0)) goto done42;
    if (value21 != value22) goto done42;
done43:;
    value21 = nextfloat(value22, value23);
done42:;
    value9 = F32(value21);
    store<F32>(arg1, 764, value9);
    if (!(F64(value9) > 0.0001)) goto branch46;
    savecanvas(load<U32>(arg2, 228));
    value5 = copymemory(((frame + 496u) | 4u), arg2, 184u);
    value9 = 0.0f;
    real2 = load<F32>(arg1, 708);
    real3 = load<F32>(arg1, 720);
    value14 = real3 * load<F32>(arg1, 700);
    value10 = real2 / value14;
    minimum7 = __builtin_wasm_min_f32(value10, 1.0f);
    value17 = U32(value10 < 0.0f) ? 0.0f : minimum7;
    value10 = 1.0f - value17;
    value15 = load<F32>(arg1, 692);
    do {
        value11 = value10;
        value10 = value9;
        real0 = value10;
        value9 = value11;
        real1 = value9;
    } while (real0 > real1);
    value14 = value15 / value14;
    value20 = U32(value9 < value14) ? value9 : value14;
    real0 = load<F32>(arg1, 680);
    value9 = real0 + load<F32>(arg1, 688);
    arg3 = F64(load<F32>(arg1, 764)) * 0.2;
    if (arg3 != 1.0) {
        arg3 = arg3 * load<F64>(arg2, 168);
        minimum8 = __builtin_wasm_min_f64(arg3, 1.0);
        arg3 = U32(arg3 < 0.0) ? 0.0 : minimum8;
        store<F64>(arg2, 168, arg3);
        setopacity(load<U32>(arg2, 228), F32(arg3));
    }
    store<F32>(arg2, 60, value13);
    setlinewidth(load<U32>(arg2, 228), value13);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    value16 = load<F32>(arg1, 684);
    applytransform(arg2);
    value9 = value9 - value12;
    value11 = value15 - (value12 + value12);
    value15 = value17 * value11;
    movepath(load<U32>(arg2, 228), value9, (value15 + (value12 + value16)));
    value16 = load<F32>(arg1, 684);
    applytransform(arg2);
    value10 = U32(value10 > value14) ? value10 : value20;
    linepath(load<U32>(arg2, 228), value9, (((value17 + value10) * value11) + (value12 + value16)));
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 50, 0u);
    store<U16>(frame, 48, 0u);
    store<U16>(frame, 12, 0u);
    setstrokecolor(arg2, (frame + 12u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (load<U8>(5775561u, 0)) {
        value3 = U32(load<U8>(5775560u, 0));
        goto done50;
    }
    store<U32>(frame, 0, 0u);
    value3 = browserint(4626125u, 303300u, frame);
    store<U8>(5775561u, 0, 1u);
    value3 = value3 != 0u;
    store<U8>(5775560u, 0, value3);
done50:;
    if ((value3 & 255u)) goto done53;
    word0 = load<U8>(5775536u, 0);
    if (word0 | U32(S32(load<U32>(6568132u, 0)) > 0)) {
        if (!load<U8>(5775537u, 0)) goto done53;
    }
    value3 = frame + 56u;
    owners418(value3, arg2, (value9 - value19), (value15 + (value12 + load<F32>(arg1, 684))), (value13 + value13), (value11 * value10));
    store<U8>((arg1 + 2068u), 0u, value6);
    value6 = arg1 + 1440u;
    owners426(value6, value3);
    if (!load<U8>(frame, 484)) goto done55;
    value3 = load<U32>(frame, 480);
    if (value3 == 4294967295u) goto done55;
    releasepathid(value3);
    store<U32>(frame, 480, 4294967295u);
done55:;
    if (!load<U8>(frame, 476)) goto done56;
    value3 = load<U32>(frame, 468);
    if (!value3) goto done56;
    value7 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value7 - 1u));
    if (value7 != 1u) goto done56;
    indirect371((value3 + 4u));
    freeblock(value3);
done56:;
    if (!(U32(load<U8>(frame, 444)) & 1u)) goto done57;
    value3 = load<U32>(frame, 436);
    if (!value3) goto done57;
    freeblock(value3);
done57:;
    if (!(U32(load<U8>(frame, 368)) & 1u)) goto done58;
    value3 = load<U32>(frame, 360);
    if (!value3) goto done58;
    freeblock(value3);
done58:;
    if (!(U32(load<U8>(frame, 324)) & 1u)) goto done59;
    value3 = load<U32>(frame, 316);
    if (!value3) goto done59;
    freeblock(value3);
done59:;
    word0 = arg1;
    if (load<U8>((arg1 + 2080u), 0u)) {
        value25 = load<U64>(arg1, 2072);
        if (value25 == 18446744073709551615ull) {
            if (!load<U8>(5774001u, 0)) goto done66;
            value9 = F32(S32(load<U32>(5773980u, 0)));
            real1 = F32(S32(load<U32>(5773976u, 0)));
            goto done63;
        }
        value7 = load<U32>(5438160u, 0);
        if (!value7) goto done66;
        value3 = load<U32>(5438168u, 0);
        value3 = value3 ? value3 : 5438176u;
        value7 = value3 + (value7 * 48u);
        do {
            if (load<U64>(value3, 0) == value25) goto done64;
            value3 = value3 + 48u;
            word1 = value3;
        } while (word1 != value7);
    done66:;
        store<U8>(arg1, 2080, 0u);
    }
    firstpointer((frame + 56u), value6);
    value6 = load<U32>(frame, 64);
    if (!load<U32>(frame, 56)) goto done60;
    value25 = load<U64>((value6 ? value6 : (frame + 72u)), 0u);
    if (!(value25 != 18446744073709551615ull)) {
        if (!load<U8>(5774001u, 0)) goto done60;
        value9 = F32(S32(load<U32>(5773976u, 0)));
        real0 = F32(S32(load<U32>(5773980u, 0))); goto done61;
    done64:;
        value9 = load<F32>(value3, 12);
        real1 = load<F32>(value3, 8);
    done63:;
        store<F32>(word0, 2088, real1);
        value3 = arg1 + 2092u;
        value10 = load<F32>(value3, 0);
        store<F32>(value3, 0, value9);
        real1 = (load<F32>(arg1, 700) * ((value9 - value10) / value11)) * value18;
        store<F32>(arg1, 752, (real1 + load<F32>(arg1, 752)));
        goto done52;
    }
    value7 = load<U32>(5438160u, 0);
    if (!value7) goto done60;
    value3 = load<U32>(5438168u, 0);
    value3 = value3 ? value3 : 5438176u;
    value7 = value3 + (value7 * 48u);
    do {
        if (!(value25 != load<U64>(value3, 0))) goto branch70;
        value3 = value3 + 48u;
        word0 = value3;
    } while (word0 != value7);
    goto done60;
branch70:;
    value9 = load<F32>(value3, 8);
    real0 = load<F32>(value3, 12);
done61:;
    value10 = real0;
    store<U64>(arg1, 2072, value25);
    if (!load<U8>(arg1, 2080)) {
        store<U8>(arg1, 2080, 1u);
    }
    store<F32>(arg1, 2088, value9);
    store<F32>((arg1 + 2092u), 0u, value10);
done60:;
    freeblock(value6);
    goto done52;
done53:;
    if (!U32(load<U8>((arg1 + 2080u), 0u))) goto done52;
    store<U8>(arg1, 2080, 0u);
done52:;
    arg1 = copymemory(arg2, value5, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    goto done45;
branch46:;
    if (!U32(load<U8>((arg1 + 2080u), 0u))) goto done45;
    store<U8>(arg1, 2080, 0u);
done45:;
    clientmem::popframe(frame, 688);
}

// 原函式 648
void paths648(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U32 word1;
    F64 value7 = 0;
    F32 value8 = 0, value9 = 0, real4;
    frame = clientmem::pushframe(464);
    value3 = load<U32>(arg2, 24);
    value4 = U32(load<U8>(arg1, 0));
    value6 = U32(load<U8>(arg1, 1));
    value5 = load<U8>(arg1, 2);
    store<U8>(frame, 14, value5);
    store<U8>(frame, 457, value6);
    store<U8>(frame, 456, value4);
    store<U8>(frame, 458, value5);
    store<U16>(frame, 12, U32(load<U16>(frame, 456)));
    setfillcolor(value3, (frame + 12u));
    word0 = frame;
    value7 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done2;
    }
    word1 = 0u;
done2:;
    value5 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value7 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 449, word1);
    word0 = frame;
    value7 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 448, word1);
    store<U8>(frame, 450, value5);
    store<U16>(frame, 8, U32(load<U16>(frame, 448)));
    setstrokecolor(value3, (frame + 8u));
    value8 = load<F32>(arg1, 4);
    store<F32>(value3, 60, value8);
    setlinewidth(load<U32>(value3, 228), value8);
    if (U32(load<U8>(value3, 56)) != 1u) {
        store<U8>(value3, 56, 1u);
        setlinejoin(load<U32>(value3, 228), 1u);
    }
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    fillrect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value3);
    strokerect(load<U32>(value3, 228), 0.0f, 0.0f, value9, value8);
    value4 = frame + 16u;
    real4 = load<F32>(arg2, 0);
    owners418(value4, value3, 0.0f, 0.0f, real4, load<F32>(arg2, 4));
    owners426((arg1 + 8u), value4);
    if (!load<U8>(frame, 444)) goto done9;
    arg1 = load<U32>(frame, 440);
    if (arg1 == 4294967295u) goto done9;
    releasepathid(arg1);
    store<U32>(frame, 440, 4294967295u);
done9:;
    if (!load<U8>(frame, 436)) goto done10;
    arg1 = load<U32>(frame, 428);
    if (!arg1) goto done10;
    arg2 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg2 - 1u));
    if (arg2 != 1u) goto done10;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done10:;
    if (!(U32(load<U8>(frame, 404)) & 1u)) goto done11;
    arg1 = load<U32>(frame, 396);
    if (!arg1) goto done11;
    freeblock(arg1);
done11:;
    if (!(U32(load<U8>(frame, 328)) & 1u)) goto done12;
    arg1 = load<U32>(frame, 320);
    if (!arg1) goto done12;
    freeblock(arg1);
done12:;
    if (!(U32(load<U8>(frame, 284)) & 1u)) goto done13;
    arg1 = load<U32>(frame, 276);
    if (!arg1) goto done13;
    freeblock(arg1);
done13:;
    clientmem::popframe(frame, 464);
}

// 原函式 653
void paths653(U32 arg1, F32 arg2) {
    F32 value2 = 0, value3 = 0, value4 = 0;
    U32 value5 = 0, word0;
    F64 value6 = 0;
    value4 = arg2 / 12.0f;
    value2 = arg2 - value4;
    value3 = value2 * -0.5f;
    word0 = load<U8>(arg1, 64);
    if (word0 != U32(load<U8>(arg1, 67))) goto done2;
    word0 = load<U8>(arg1, 65);
    if (word0 != U32(load<U8>(arg1, 68))) goto done2;
    word0 = load<U8>(arg1, 66);
    if (word0 != U32(load<U8>(arg1, 69))) goto done2;
    beginpath(load<U32>(arg1, 228));
    applytransform(arg1);
    arg2 = value4 * 0.5f;
    value3 = value3 - arg2;
    value2 = (arg2 + arg2) + value2;
    roundedrect(load<U32>(arg1, 228), value3, value3, value2, value2, arg2, arg2, arg2, arg2);
    fillpath(load<U32>(arg1, 228));
    return;
done2:;
    store<F32>(arg1, 60, value4);
    setlinewidth(load<U32>(arg1, 228), value4);
    if (U32(load<U8>(arg1, 56)) != 1u) {
        store<U8>(arg1, 56, 1u);
        setlinejoin(load<U32>(arg1, 228), 1u);
    }
    value6 = load<F64>(arg1, 168);
    applytransform(arg1);
    value5 = load<U32>(arg1, 228);
    if (value6 >= 1.0) {
        fillrect(value5, value3, value3, value2, value2);
        applytransform(arg1);
        strokerect(load<U32>(arg1, 228), value3, value3, value2, value2);
        return;
    }
    strokerect(value5, value3, value3, value2, value2);
    applytransform(arg1);
    value2 = value4 + (arg2 * -0.5f);
    arg2 = arg2 - (value4 + value4);
    fillrect(load<U32>(arg1, 228), value2, value2, arg2, arg2);
}

// 原函式 763
void paths763(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F64 value3 = 0, value4 = 0;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    frame = clientmem::pushframe(48);
    value5 = load<F32>(arg2, 12);
    value6 = load<F32>(arg2, 8);
    value7 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 0);
    value4 = clockms();
    if (load<U8>(4648928u, 0)) {
        value3 = load<F64>(4648920u, 0);
        goto done2;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 16, 0u);
        arg2 = browserint(4614215u, 303300u, (frame + 16u));
        store<U8>(4648913u, 0, 1u);
        arg2 = arg2 != 0u;
        store<U8>(4648912u, 0, arg2);
        goto done4;
    }
    arg2 = U32(load<U8>(4648912u, 0));
done4:;
    value3 = browserdouble(((arg2 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value3);
done2:;
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 42, 0u);
    store<U16>(frame, 40, 0u);
    store<U16>(frame, 12, 0u);
    setstrokecolor(arg1, (frame + 12u));
    store<U32>(arg1, 60, 1084227584u);
    setlinewidth(load<U32>(arg1, 228), 5.0f);
    applytransform(arg1);
    value3 = trigsine(((value4 - value3) * 0.01));
    value9 = F32(((value3 * 0.5) + 0.5));
    value10 = value9 * -5.0f;
    value8 = value10 + value8;
    value7 = value10 + value7;
    value9 = value9 * 10.0f;
    value6 = value9 + value6;
    value5 = value9 + value5;
    strokerect(load<U32>(arg1, 228), value8, value7, value6, value5);
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 34, 255u);
    store<U16>(frame, 32, 65535u);
    store<U16>(frame, 8, 65535u);
    setstrokecolor(arg1, (frame + 8u));
    store<U32>(arg1, 60, 1077936128u);
    setlinewidth(load<U32>(arg1, 228), 3.0f);
    applytransform(arg1);
    strokerect(load<U32>(arg1, 228), value8, value7, value6, value5);
    clientmem::popframe(frame, 48);
}

// 原函式 784
void paths784(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    U32 value7 = 0, frame = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    U32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    U32 value37 = 0, word0, word1, word2, word3, word5;
    U64 value38 = 0, value39 = 0, value40 = 0, value41 = 0, wide1, wide0;
    F32 value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0, value47 = 0;
    F32 value48 = 0, value49 = 0, value50 = 0, value51 = 0, value52 = 0, value53 = 0;
    F32 value54 = 0, value55 = 0, value56 = 0, value57 = 0, value58 = 0, value59 = 0;
    F32 real1, real2, real3, real4, real5;
    F32 real6, real7;
    F64 value60 = 0, decimal0, decimal1;
    F64 time_ms;
    frame = clientmem::pushframe(336);
    value34 = load<U32>(arg1, 0);
    value9 = load<U32>(value34, 0);
    value44 = F32(S32(value9)) * 8.0f;
    value21 = arg7 - arg5;
    value58 = F32(S32(value21));
    value42 = value44 * value58;
    if (__builtin_fabsf(value42) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value42);
        goto done2;
    }
    word0 = 2147483648u;
done2:;
    value27 = word0;
    value22 = arg6 - arg4;
    value59 = F32(S32(value22));
    value42 = value44 * value59;
    if (__builtin_fabsf(value42) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value42);
        goto done4;
    }
    word0 = 2147483648u;
done4:;
    value28 = word0;
    value35 = load<U32>(arg1, 12);
    value36 = load<U32>(arg1, 8);
    value37 = load<U32>(arg1, 4);
    value7 = load<U32>(arg3, 228);
    word0 = value7;
    if (word0 == 4294967295u) goto done14;
    if (load<U32>(arg3, 248) != arg4) goto done15;
    if (load<U32>(arg3, 252) != arg5) goto done15;
    if (load<U32>(arg3, 256) != arg6) goto done15;
    if (load<U32>(arg3, 260) != arg7) goto done15;
    value14 = load<U32>(arg1, 16);
    word1 = value14;
    if (value9 != load<U32>(word1, 1544)) goto done15;
    value10 = load<U32>(arg1, 20);
    value9 = load<U8>(value10, 20);
    word0 = value9;
    value12 = load<U8>((value14 + 1568u), 0u);
    word1 = U32(value9 == value12) & U32(value9 != 255u);
    value9 = value12 == 255u;
    value11 = U32(value9 ? U32(word0 == 255u) : word1);
    if (value9) goto done16;
    if (!value11) goto done16;
    store<U32>(frame, 104, (frame + 72u));
    word3 = load<U32>(((value12 << 2) + 4429468u), 0u);
    if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(word3)((frame + 104u), (value14 + 1548u), value10))) goto done8;
    value7 = load<U32>(arg3, 228);
    word0 = value7;
    if (word0 == 4294967295u) goto done14;
    goto done15;
done16:;
    if (value11) goto done8;
done15:;
    value11 = load<U32>(arg1, 20);
    value9 = load<U8>(value11, 20);
    word0 = value9;
    value10 = load<U32>(arg1, 16);
    value14 = load<U8>((value10 + 1568u), 0u);
    word1 = U32(value9 == value14) & U32(value9 != 255u);
    value9 = value14 == 255u;
    value12 = U32(value9 ? U32(word0 == 255u) : word1);
    if (value9) goto done18;
    if (!value12) goto done18;
    store<U32>(frame, 104, (frame + 72u));
    word3 = load<U32>(((value14 << 2) + 4429480u), 0u);
    if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(word3)((frame + 104u), (value10 + 1548u), value11))) goto done14;
    value7 = load<U32>(arg3, 228);
    goto done17;
done18:;
    if (!value12) goto done14;
done17:;
    value9 = load<U32>(arg3, 256);
    value24 = U32(S32(arg6) > S32(value9)) ? value9 : arg6;
    value9 = load<U32>(arg3, 248);
    value14 = U32(S32(arg4) < S32(value9)) ? value9 : arg4;
    value25 = value24 - value14;
    word0 = value25;
    if (S32(word0) <= 0) goto done14;
    value9 = load<U32>(arg3, 260);
    value15 = U32(S32(arg7) > S32(value9)) ? value9 : arg7;
    value9 = load<U32>(arg3, 252);
    value23 = U32(S32(arg5) < S32(value9)) ? value9 : arg5;
    value16 = value15 - value23;
    word0 = value16;
    if (S32(word0) <= 0) goto done14;
    value12 = load<U32>(arg3, 224);
    value10 = load<U32>(arg3, 220);
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) {
        if (!load<U32>(arg3, 312)) goto done14;
    }
    if (load<U8>(4649513u, 0)) {
        value11 = U32(load<U8>(4649512u, 0));
        goto done20;
    }
    store<U32>(frame, 64, 0u);
    value9 = browserint(4614619u, 303300u, (frame + 64u));
    store<U8>(4649513u, 0, 1u);
    value11 = value9 != 0u;
    store<U8>(4649512u, 0, value11);
done20:;
    if ((value11 & 255u)) goto done24;
    value7 = value7 == 4294967295u;
    value9 = value7 ? 0u : value10;
    word0 = value9;
    if (S32(word0) < S32(value28)) goto done24;
    value7 = value7 ? 0u : value12;
    word0 = value7;
    if (S32(word0) < S32(value27)) goto done24;
    time_ms = clockms();
    if (!U32((time_ms - load<F64>(arg3, 240)) > 1000.0)) goto done23;
    word1 = load<U32>(arg1, 0);
    value42 = F32(S32(load<U32>(word1, 0))) * 8.0f;
    if (F32(S32(value9)) > (value42 + F32(S32(value28)))) goto done24;
    if (!U32(F32(S32(value7)) > (value42 + F32(S32(value27))))) goto done23;
done24:;
    value10 = U32(U32(S32(value27) > 1) ? value27 : 1u);
    value9 = U32(U32(S32(value28) > 1) ? value28 : 1u);
    value11 = load<U32>(arg1, 16);
    value7 = load<U32>(value11, 228);
    word0 = value7;
    if (word0 != 4294967295u) {
        if (value9 == load<U32>(value11, 220)) {
            if (load<U32>(value11, 224) == value10) goto done25;
        }
        resizecanvas(value7, value9, value10);
        store<U32>(value11, 224, value10);
        store<U32>(value11, 220, value9);
        registercanvas(value11);
        goto done25;
    }
    newcanvas(value11, value9, value10);
done25:;
    resetcanvas(value11);
    value20 = 1u;
    word0 = load<U32>(arg1, 16);
    goto done22;
done23:;
    if (U32(load<U8>(arg3, 177)) != 7u) {
        store<U8>(arg3, 177, 7u);
        setcomposite(load<U32>(arg3, 228), 7u);
    }
    word0 = arg3;
done22:;
    value26 = word0;
    word0 = load<U32>(arg1, 4);
    if (!load<U8>(word0, 0)) goto done29;
    value9 = load<U32>(arg3, 308);
    value11 = load<U32>(arg3, 304);
    word0 = value11;
    if (S32(load<S8>(word0, 0)) > (-2)) {
        value7 = value11;
        goto done30;
    }
    value7 = value11;
    do {
        value38 = load<U64>(value7, 0);
        wide1 = (((value38 >> (7ull & 63)) & (value38 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value10 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
        value9 = value9 + (value10 & 248u);
        value7 = value7 + (value10 >> 3);
        word0 = value7;
    } while (S32(load<S8>(word0, 0)) < (-1));
done30:;
    value10 = load<U32>(arg3, 316);
    if (value7 == (value11 + value10)) goto done29;
    value17 = arg3 + 304u;
    do {
        value38 = load<U64>(value9, 0);
        value12 = U32(value38);
        word1 = value12;
        if (S32(value14) > S32(word1)) goto done36;
        if (S32(value12) >= S32(value24)) goto done36;
        value12 = U32((value38 >> (32ull & 63)));
        word1 = value12;
        if (S32(value23) > S32(word1)) goto done36;
        if (!(S32(value12) < S32(value15))) {
        done36:;
            recordwriters684((frame + 104u), value17, (U64(value7) | (U64(value9) << (32ull & 63))));
            value9 = load<U32>(frame, 108);
            value10 = load<U32>(arg3, 316);
            value11 = load<U32>(arg3, 304);
            word0 = load<U32>(frame, 104);
            goto done34;
        }
        value9 = value9 + 8u;
        value13 = value7 + 1u;
        if (S32(load<S8>(value7, 1)) <= (-2)) {
            do {
                value38 = load<U64>(value13, 0);
                wide1 = (((value38 >> (7ull & 63)) & (value38 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value7 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
                value9 = value9 + (value7 & 248u);
                value13 = value13 + (value7 >> 3);
                word0 = value13;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
        word0 = value13;
    done34:;
        value7 = word0;
    } while (value7 != (value10 + value11));
done29:;
    if (load<U32>(arg3, 228) != 4294967295u) {
        word0 = load<U32>(arg1, 0);
        value11 = load<U32>(word0, 0);
        word0 = load<U32>(arg1, 16);
        value10 = load<U32>(word0, 1544);
        value9 = load<U32>(arg3, 252);
        value7 = load<U32>(arg3, 248);
        applytransform(value26);
        word0 = load<U32>(value26, 228);
        value42 = F32(S32(value10)) * 8.0f;
        real2 = value42 * (F32(S32((value14 - value7))));
        real3 = value42 * (F32(S32((value23 - value9))));
        value44 = F32(S32(value25));
        real4 = value42 * value44;
        real5 = value42;
        value42 = F32(S32(value16));
        real5 = real5 * value42;
        value43 = F32(S32(value11)) * 8.0f;
        real6 = value43 * (F32(S32((value14 - arg4))));
        real7 = value43 * (F32(S32((value23 - arg5))));
        drawcanvasregion(word0, load<U32>(arg3, 228), real2, real3, real4, real5, real6, real7, (value43 * value44), (value43 * value42));
        store<F64>(arg3, 208, clockms());
    }
    if (value20) {
        value11 = load<U32>(arg1, 16);
        store<U64>(frame, 144, 0ull);
        store<U64>(frame, 136, 4575657221408423936ull);
        store<U16>(frame, 172, 0u);
        store<U64>(frame, 216, 4575657221408423936ull);
        store<U64>(frame, 200, 0ull);
        store<U64>(frame, 192, 4575657221408423936ull);
        store<U64>(frame, 164, 1065353216ull);
        store<U8>(frame, 160, 0u);
        store<U32>(frame, 156, 0u);
        store<U8>(frame, 152, 1u);
        store<U64>(frame, 128, 1065353216ull);
        store<U64>(frame, 120, 0ull);
        store<U64>(frame, 112, 4575657221408423936ull);
        store<U64>(frame, 104, 1065353216ull);
        store<U64>(frame, 208, 1065353216ull);
        store<U64>(frame, 184, 1065353216ull);
        store<U16>(frame, 180, 0u);
        store<U32>(frame, 176, 1092616192u);
        store<U64>(frame, 232, 0ull);
        store<U64>(frame, 224, 0ull);
        store<U64>(frame, 300, 0ull);
        decimal0 = clockms();
        store<U32>(frame, 320, 0u);
        word0 = copymemory((frame + 104u), arg3, 178u);
        store<U16>(frame, 292, U32(load<U16>(arg3, 188)));
        store<U32>(frame, 288, load<U32>(arg3, 184));
        store<U8>(frame, 296, U32(load<U8>(arg3, 192)));
        value13 = load<U32>(clientmem::activehead, 0);
        value9 = load<U32>(arg3, 200);
        value7 = load<U32>(arg3, 196);
        if (value7) goto done42;
        if (value9) goto done42;
        if (!(arg3 != value13)) {
        done42:;
            if (value9) {
                store<U32>(value9, 196, value7);
                value7 = load<U32>(arg3, 196);
                goto done43;
            }
            value13 = U32(U32(arg3 == value13) ? value7 : value13);
        done43:;
            if (value7) {
                store<U32>(value7, 200, value9);
            }
            store<U64>(arg3, 196, 0ull);
            if (value13) {
                store<U32>(frame, 300, value13);
                store<U32>(value13, 200, (frame + 104u));
            }
            value7 = 0u;
            value13 = frame + 104u;
            store<U32>(clientmem::activehead, 0, value13);
        }
        store<U64>(frame, 312, load<U64>(arg3, 208));
        store<U32>(frame, 324, load<U32>(arg3, 220));
        store<U32>(frame, 328, load<U32>(arg3, 224));
        store<U32>(frame, 332, load<U32>(arg3, 228));
        store<U32>(arg3, 228, 4294967295u);
        if (arg3 != value11) {
            if (value7) goto done6;
            if (load<U32>(arg3, 200)) goto done6;
            if (arg3 == value13) goto done6;
            movecanvas(arg3, value11);
        }
        if (value11 != (frame + 104u)) {
            value9 = load<U32>(value11, 228);
            word0 = value9;
            if (word0 != 4294967295u) {
                value10 = load<U32>(value11, 200);
                if (value10) {
                    store<U32>(value10, 196, load<U32>(value11, 196));
                    goto done50;
                }
                if (load<U32>(clientmem::activehead, 0) != value11) goto done50;
                store<U32>(clientmem::activehead, 0, load<U32>(value11, 196));
            done50:;
                value7 = load<U32>(value11, 196);
                if (value7) {
                    store<U32>(value7, 200, value10);
                }
                store<U64>(value11, 196, 0ull);
                releasecanvasid(value9);
                store<U32>(value11, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value11, 196)) goto done6;
            if (load<U32>(value11, 200)) goto done6;
            if (load<U32>(clientmem::activehead, 0) == value11) goto done6;
            movecanvas(value11, (frame + 104u));
        }
        value7 = load<U32>(frame, 332);
        word0 = value7;
        if (word0 == 4294967295u) goto done11;
        value10 = load<U32>(frame, 304);
        if (value10) {
            store<U32>(value10, 196, load<U32>(frame, 300));
            goto done13;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 104u)) goto done13;
        value9 = load<U32>(frame, 300);
        store<U32>(clientmem::activehead, 0, value9);
        goto done12;
    }
    if (!load<U8>(arg3, 177)) goto done10;
    store<U8>(arg3, 177, 0u);
    setcomposite(load<U32>(arg3, 228), 0u);
    goto done10;
done14:;
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) {
        value9 = load<U32>(arg3, 228);
        word0 = value9;
        if (word0 == 4294967295u) goto done54;
        value10 = load<U32>(arg3, 200);
        if (value10) {
            store<U32>(value10, 196, load<U32>(arg3, 196));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != arg3) goto done56;
        store<U32>(clientmem::activehead, 0, load<U32>(arg3, 196));
    done56:;
        value7 = load<U32>(arg3, 196);
        if (value7) {
            store<U32>(value7, 200, value10);
        }
        store<U64>(arg3, 196, 0ull);
        releasecanvasid(value9);
        store<U32>(arg3, 228, 4294967295u);
        store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        goto done54;
    }
    value10 = U32(U32(S32(value27) > 1) ? value27 : 1u);
    value9 = U32(U32(S32(value28) > 1) ? value28 : 1u);
    value7 = load<U32>(arg3, 228);
    word0 = value7;
    if (word0 != 4294967295u) {
        if (value9 == load<U32>(arg3, 220)) {
            if (load<U32>(arg3, 224) == value10) goto done59;
        }
        resizecanvas(value7, value9, value10);
        store<U32>(arg3, 224, value10);
        store<U32>(arg3, 220, value9);
        registercanvas(arg3);
        goto done59;
    }
    newcanvas(arg3, value9, value10);
done59:;
    resetcanvas(arg3);
done54:;
    if (!load<U32>(arg3, 276)) goto done62;
    value7 = load<U32>(arg3, 280);
    word0 = value7;
    if (!word0) goto done62;
    store<U32>(arg3, 276, 0u);
    word0 = load<U32>(arg3, 268);
    word0 = fillmemory(word0, 128u, (value7 + 8u));
    store<U8>((load<U32>(arg3, 268) + value7), 0u, 255u);
    value7 = load<U32>(arg3, 280);
    store<U32>(arg3, 288, U32(U32(U32(value7 == 7u) ? 6u : (value7 - (value7 >> 3))) - load<U32>(arg3, 276)));
done62:;
    store<U32>(arg3, 264, 0u);
    store<U32>(arg3, 292, 0u);
    store<F64>(arg3, 240, clockms());
    word0 = load<U32>(arg1, 4);
    if (!load<U8>(word0, 0)) goto done9;
    if (!load<U32>(arg3, 312)) goto done9;
    value7 = load<U32>(arg3, 316);
    word0 = value7;
    if (!word0) goto done9;
    store<U32>(arg3, 312, 0u);
    word0 = load<U32>(arg3, 304);
    word0 = fillmemory(word0, 128u, (value7 + 8u));
    store<U8>((load<U32>(arg3, 304) + value7), 0u, 255u);
    value7 = load<U32>(arg3, 316);
    store<U32>(arg3, 324, U32(U32(U32(value7 == 7u) ? 6u : (value7 - (value7 >> 3))) - load<U32>(arg3, 312)));
    goto done9;
done13:;
    value9 = load<U32>(frame, 300);
done12:;
    if (value9) {
        store<U32>(value9, 200, value10);
    }
    store<U64>(frame, 300, 0ull);
    releasecanvasid(value7);
    store<U32>(frame, 332, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done11:;
    if (load<U32>(frame, 300)) goto done6;
    if (load<U32>(frame, 304)) goto done6;
    if (load<U32>(clientmem::activehead, 0) == (frame + 104u)) goto done6;
    store<F64>(arg3, 240, clockms());
done10:;
    value7 = value21 * value22;
    value29 = newblock(value7);
    value31 = fillmemory(value29, 0u, value7);
    if (S32(value15) <= S32(value23)) goto done9;
    if (S32(value14) >= S32(value24)) goto done9;
    value33 = arg3 + 268u;
    value18 = (value14 + (value22 * (value23 - arg5))) - arg4;
repeat64:;
    word0 = load<U32>(arg1, 16);
    word0 = load<U32>(word0, 1544);
    word1 = load<U32>(arg1, 0);
    if (word0 != load<U32>(word1, 0)) {
        value39 = U64(value23) << (32ull & 63);
        value15 = ((value23 - arg5) * value22) - arg4;
        value20 = value14;
        do {
            store<U8>((value31 + (value15 + value20)), 0u, 1u);
            word0 = load<U32>(arg1, 16);
            word0 = load<U32>(word0, 1544);
            word1 = load<U32>(arg1, 0);
            if (word0 == load<U32>(word1, 0)) goto done68;
            store<U32>(frame, 76, value23);
            store<U32>(frame, 72, value20);
            store<U32>(frame, 96, value33);
            store<U32>(frame, 100, (frame + 72u));
            recordwriters2401((frame + 104u), (frame + 96u), value20, value23);
            value26 = load<U32>(arg3, 264);
            store<U32>(arg3, 264, (value26 + 1u));
            value38 = value39 | U64(value20);
            value7 = load<U32>(arg3, 296);
            word0 = value7;
            value13 = load<U32>(arg3, 292);
            value30 = value13 + 1u;
            word1 = value30;
            if (word0 >= word1) {
                value7 = load<U32>(arg3, 300);
                goto done69;
            }
            value9 = value7 ? (value7 << 1) : 5u;
            do {
                value10 = value9;
                value9 = value10 << 1;
            } while (value10 < value30);
            value19 = load<U32>(arg3, 300);
            value7 = allocblock((value10 * 12u));
            if (!value13) goto done72;
            value12 = 0u;
            value9 = 0u;
            if ((value13 - 1u) >= 3u) {
                value21 = value13 & 4294967292u;
                do {
                    value11 = value9 * 12u;
                    value17 = value7 + value11;
                    value11 = value11 + value19;
                    store<U64>(value17, 0, load<U64>(value11, 0));
                    store<U32>(value17, 8, load<U32>(value11, 8));
                    value11 = (value9 | 1u) * 12u;
                    value17 = value7 + value11;
                    value11 = value11 + value19;
                    store<U32>(value17, 8, load<U32>(value11, 8));
                    store<U64>(value17, 0, load<U64>(value11, 0));
                    value11 = (value9 | 2u) * 12u;
                    value17 = value7 + value11;
                    value11 = value11 + value19;
                    store<U32>(value17, 8, load<U32>(value11, 8));
                    store<U64>(value17, 0, load<U64>(value11, 0));
                    value11 = (value9 | 3u) * 12u;
                    value17 = value7 + value11;
                    value11 = value11 + value19;
                    store<U32>(value17, 8, load<U32>(value11, 8));
                    store<U64>(value17, 0, load<U64>(value11, 0));
                    value9 = value9 + 4u;
                    word0 = value9;
                } while (word0 != value21);
            }
            value21 = value13 & 3u;
            word0 = value21;
            if (!word0) goto done72;
            do {
                value11 = value9 * 12u;
                value17 = value7 + value11;
                value11 = value11 + value19;
                store<U64>(value17, 0, load<U64>(value11, 0));
                store<U32>(value17, 8, load<U32>(value11, 8));
                ++value9;
                ++value12;
                word0 = value12;
            } while (word0 != value21);
        done72:;
            freeblock(value19);
            store<U32>(arg3, 300, value7);
            store<U32>(arg3, 296, value10);
        done69:;
            value21 = value13 * 12u;
            value7 = value7 + value21;
            store<U64>(value7, 4, value38);
            store<U32>(value7, 0, value26);
            store<U32>(arg3, 292, value30);
            if (S32(value30) < 2) goto done68;
            value19 = load<U32>(arg3, 300);
            value13 = (value13 - 1u) >> 1;
            value7 = value13 * 12u;
            value12 = value19 + value7;
            value11 = load<U32>(value12, 0);
            word0 = value11;
            value9 = value19 + value21;
            value26 = load<U32>(value9, 0);
            word1 = value26;
            if (word0 != word1) {
                word0 = U32(value11 < value26) ? 4294967295u : 1u;
                goto done76;
            }
            value17 = value7 + value19;
            value10 = load<U32>(value17, 4);
            word0 = value10;
            value7 = load<U32>((value19 + value21), 4u);
            word1 = value7;
            if (word0 != word1) {
                word0 = U32(S32(value7) > S32(value10)) ? 4294967295u : 1u;
                goto done76;
            }
            value10 = load<U32>(value17, 8);
            word0 = value10;
            value7 = load<U32>(((value19 + (value30 * 12u)) - 4u), 0u);
            word1 = value7;
            if (word0 == word1) goto done68;
            word0 = U32(S32(value7) > S32(value10)) ? 4294967295u : 1u;
        done76:;
            if (S32(word0) <= 0) goto done68;
            value7 = value19 + value21;
            value21 = load<U32>(value7, 8);
            value17 = load<U32>(value7, 4);
            do {
                value7 = value9;
                store<U32>(value7, 0, value11);
                value9 = value12;
                store<U32>(value7, 4, load<U32>(value9, 4));
                store<U32>(value7, 8, load<U32>(value9, 8));
                if (!value13) goto done80;
                value13 = sdiv<S32>((value13 - 1u), 2u);
                value7 = value13 * 12u;
                value12 = value19 + value7;
                value11 = load<U32>(value12, 0);
                word1 = value11;
                if (value26 != word1) {
                    word0 = U32(value11 < value26) ? 4294967295u : 1u;
                    goto done81;
                }
                value10 = value7 + value19;
                value7 = load<U32>(value10, 4);
                word1 = value7;
                if (value17 != word1) {
                    word0 = U32(S32(value7) < S32(value17)) ? 4294967295u : 1u;
                    goto done81;
                }
                value7 = load<U32>(value10, 8);
                word0 = value7;
                if (word0 == value21) goto done80;
                word0 = U32(S32(value7) < S32(value21)) ? 4294967295u : 1u;
            done81:;
            } while (S32(word0) > 0);
        done80:;
            store<U32>(value9, 8, value21);
            store<U32>(value9, 4, value17);
            store<U32>(value9, 0, value26);
        done68:;
            ++value20;
            word0 = value20;
        } while (word0 != value24);
        goto done65;
    }
    word0 = fillmemory((value31 + (value18 + (value22 * value32))), 1u, value25);
done65:;
    ++value23;
    ++value32;
    word0 = value32;
    if (word0 != value16) goto repeat64;
done9:;
    store<U32>(arg3, 260, arg7);
    store<U32>(arg3, 256, arg6);
    store<U32>(arg3, 252, arg5);
    store<U32>(arg3, 248, arg4);
    if (S32(arg5) >= S32(arg7)) goto done84;
    if (S32(arg4) >= S32(arg6)) goto done84;
    value31 = U32(U32(S32(value27) > 1) ? value27 : 1u);
    value32 = U32(U32(S32(value28) > 1) ? value28 : 1u);
    value26 = arg3 + 304u;
    value24 = arg3 + 24u;
    value11 = arg5;
repeat85:;
    value21 = ((value11 * 380141568u) | ((value11 * 3432918353u) >> 17)) * 461845907u;
    value40 = U64(value11) << (32ull & 63);
    value7 = value11 - arg5;
    value17 = (value7 * value22) - arg4;
    value50 = F32(S32(value7));
    value9 = arg4;
repeat86:;
    if (value29) {
        if (load<U8>((value29 + (value9 + value17)), 0u)) goto done87;
    }
    value38 = (U64(((U32(__builtin_rotateleft32((value9 ^ value21), 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value38 = (value38 >> (32ull & 63)) ^ value38;
    value41 = (value38 & 127ull) * 72340172838076673ull;
    value12 = load<U32>(arg3, 272);
    value18 = load<U32>(arg3, 268);
    value16 = load<U32>(arg3, 280);
    value7 = 0u;
    value33 = U32(value38);
    value20 = value33 >> 7;
    value13 = value20;
    word0 = value13;
repeat90:;
    value14 = value13 & value16;
    value39 = load<U64>((value18 + value14), 0u);
    value38 = value39 ^ value41;
    value38 = ((value38 ^ 18446744073709551615ull) & (value38 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value38)) {
        do {
            value15 = ((U32(U64(__builtin_ctzg(value38, 64))) >> 3) + value14) & value16;
            value10 = value12 + (value15 << 3);
            word1 = value10;
            if (value9 == load<U32>(word1, 0)) {
                if (load<U32>(value10, 4) == value11) goto done91;
            }
            value38 = (value38 - 1ull) & value38;
            wide0 = value38;
        } while (!U32(!wide0));
    }
    word0 = !U32(!((value39 & ((value39 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull));
    if (word0) goto done89;
    value7 = value7 + 8u;
    value13 = value7 + value14;
    goto repeat90;
done91:;
    if (value15 == value16) goto done89;
    store<U32>(arg3, 276, (load<U32>(arg3, 276) - 1u));
    value7 = value15 + value18;
    value13 = 254u;
    value10 = 0u;
    value12 = value15 - 8u;
    value38 = load<U64>((value18 + (value16 & value12)), 0u);
    value39 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value39) goto done95;
    value38 = load<U64>(value7, 0);
    value38 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value38) goto done95;
    word2 = U32(U64(__builtin_clzg(value39, 64))) >> 3;
    value10 = (word2 + (U32(U64(__builtin_ctzg(value38, 64))) >> 3)) < 8u;
    value13 = value10 ? 4294967168u : 4294967294u;
done95:;
    store<U8>(value7, 0, value13);
    word0 = load<U32>(arg3, 268);
    value7 = load<U32>(arg3, 280);
    store<U8>((word0 + ((value12 & value7) + (value7 & 7u))), 1u, value13);
    store<U32>(arg3, 288, (load<U32>(arg3, 288) + value10));
done89:;
    value45 = F32(S32(load<U32>(value34, 0))) * 8.0f;
    store<F32>(frame, 84, value45);
    store<F32>(frame, 80, value45);
    value51 = value45 * value50;
    store<F32>(frame, 76, value51);
    value52 = value45 * (F32(S32((value9 - arg4))));
    store<F32>(frame, 72, value52);
    if (!load<U8>(value37, 0)) goto done97;
    store<U32>(frame, 104, value9);
    store<U32>(frame, 96, value11);
    value7 = load<U32>(value36, 16);
    word0 = value7;
    if (!word0) goto done7;
    word3 = load<U32>(value7, 0);
    word3 = load<U32>(word3, 24);
    if ((reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value7, (frame + 104u), (frame + 96u)))) goto done97;
    value13 = 0u;
    value7 = load<U32>(arg3, 228);
    word0 = value7;
    if (word0 == 4294967295u) goto done96;
    if (!load<U8>(arg3, 48)) goto done98;
    store<U8>(arg3, 48, 0u);
    if (load<U8>(arg3, 144)) {
        value55 = load<F32>(arg3, 0);
        value56 = load<F32>(arg3, 4);
        value57 = load<F32>(arg3, 8);
        value46 = load<F32>(arg3, 12);
        value47 = load<F32>(arg3, 120);
        value53 = load<F32>(arg3, 104);
        value54 = load<F32>(arg3, 112);
        value43 = load<F32>(arg3, 124);
        value48 = load<F32>(arg3, 108);
        value44 = load<F32>(arg3, 16);
        value49 = load<F32>(arg3, 116);
        value42 = load<F32>(arg3, 20);
        store<F32>(frame, 124, (value43 + ((value48 * value44) + (value49 * value42))));
        store<F32>(frame, 120, (value47 + ((value53 * value44) + (value54 * value42))));
        value44 = value43 * 0.0f;
        store<F32>(frame, 116, (value44 + ((value48 * value57) + (value49 * value46))));
        value42 = value47 * 0.0f;
        store<F32>(frame, 112, (value42 + ((value53 * value57) + (value54 * value46))));
        store<F32>(frame, 108, (value44 + ((value48 * value55) + (value49 * value56))));
        store<F32>(frame, 104, (value42 + ((value53 * value55) + (value54 * value56))));
        goto done99;
    }
    store<U64>(frame, 120, load<U64>(arg3, 16));
    store<U64>(frame, 112, load<U64>(arg3, 8));
    store<U64>(frame, 104, load<U64>(arg3, 0));
done99:;
    if (!(comparebytes(value24, (frame + 104u), 24u))) goto done98;
    store<U64>(value24, 0, load<U64>(frame, 104));
    store<U64>(value24, 16, load<U64>(frame, 120));
    store<U64>(value24, 8, load<U64>(frame, 112));
    real1 = load<F32>(frame, 104);
    real2 = load<F32>(frame, 108);
    real3 = load<F32>(frame, 112);
    real4 = load<F32>(frame, 116);
    real5 = load<F32>(frame, 120);
    settransform(value7, real1, real2, real3, real4, real5, load<F32>(frame, 124));
    value7 = load<U32>(arg3, 228);
done98:;
    clearrect(value7, value52, value51, value45, value45);
    goto done96;
done97:;
    if (load<U32>(arg3, 228) != 4294967295u) goto done101;
    store<U32>(arg3, 224, value31);
    store<U32>(arg3, 220, value32);
    if (!load<U8>(4648928u, 0)) {
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 48, 0u);
            value7 = browserint(4614215u, 303300u, (frame + 48u));
            store<U8>(4648913u, 0, 1u);
            value13 = value7 != 0u;
            store<U8>(4648912u, 0, value13);
            goto done103;
        }
        value13 = U32(load<U8>(4648912u, 0));
    done103:;
        value60 = browserdouble(((value13 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value60);
    }
    word0 = arg3;
    if (load<U8>(6236056u, 0)) {
        decimal1 = load<F64>(6236048u, 0);
        goto done105;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 32, 0u);
        value7 = browserint(4614215u, 303300u, (frame + 32u));
        store<U8>(4648913u, 0, 1u);
        value13 = value7 != 0u;
        store<U8>(4648912u, 0, value13);
        goto done107;
    }
    value13 = U32(load<U8>(4648912u, 0));
done107:;
    decimal1 = browserdouble(((value13 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
done105:;
    store<F64>(word0, 208, decimal1);
    value7 = load<U32>(clientmem::activehead, 0);
    if (value7) {
        store<U32>(arg3, 196, value7);
        store<U32>(value7, 200, arg3);
    }
    store<U32>(clientmem::activehead, 0, arg3);
    word1 = load<F32>(arg3, 184) >= 0.0f;
    word2 = load<U8>(arg3, 189);
    store<U32>(arg3, 228, createcanvas(word1, word2, value32, value31));
    registercanvas(arg3);
    if (load<U32>(arg3, 228) == 4294967295u) {
        store<U64>(arg3, 220, 4294967297ull);
        if (!load<U8>(4648928u, 0)) {
            if (!load<U8>(4648913u, 0)) {
                store<U32>(frame, 16, 0u);
                value7 = browserint(4614215u, 303300u, (frame + 16u));
                store<U8>(4648913u, 0, 1u);
                value13 = value7 != 0u;
                store<U8>(4648912u, 0, value13);
                goto done112;
            }
            value13 = U32(load<U8>(4648912u, 0));
        done112:;
            value60 = browserdouble(((value13 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
            store<U8>(4648928u, 0, 1u);
            store<F64>(4648920u, 0, value60);
        }
        word0 = arg3;
        if (load<U8>(6236056u, 0)) {
            decimal1 = load<F64>(6236048u, 0);
            goto done114;
        }
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 0, 0u);
            value7 = browserint(4614215u, 303300u, frame);
            store<U8>(4648913u, 0, 1u);
            value13 = value7 != 0u;
            store<U8>(4648912u, 0, value13);
            goto done116;
        }
        value13 = U32(load<U8>(4648912u, 0));
    done116:;
        decimal1 = browserdouble(((value13 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    done114:;
        store<F64>(word0, 208, decimal1);
        value7 = load<U32>(clientmem::activehead, 0);
        if (value7) {
            store<U32>(arg3, 196, value7);
            store<U32>(value7, 200, arg3);
        }
        store<U32>(clientmem::activehead, 0, arg3);
        word1 = load<F32>(arg3, 184) >= 0.0f;
        word2 = load<U8>(arg3, 189);
        store<U32>(arg3, 228, createcanvas(word1, word2, 1u, 1u));
        registercanvas(arg3);
    }
    store<U64>(frame, 120, 0ull);
    store<U64>(frame, 112, 4575657221408423936ull);
    store<U64>(frame, 104, 1065353216ull);
    if (comparebytes(value24, (frame + 104u), 24u)) {
        store<U64>(value24, 0, load<U64>(frame, 104));
        store<U64>(value24, 16, load<U64>(frame, 120));
        store<U64>(value24, 8, load<U64>(frame, 112));
        store<U8>(arg3, 48, 1u);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        value14 = load<U32>(arg3, 228);
        value7 = clientstate::commandcapacity::get();
        word0 = value7;
        value18 = clientstate::commandbytes::get();
        value16 = value18 + 1u;
        word1 = value16;
        if (word0 >= word1) {
            value7 = clientstate::commanddata::get();
            goto done121;
        }
        value7 = value7 ? (value7 << 1) : 64u;
        do {
            value10 = value7;
            value7 = value10 << 1;
        } while (value10 < value16);
        value15 = clientstate::commanddata::get();
        value7 = allocblock(value10);
        value12 = copymemory(value7, value15, value18);
        freeblock(value15);
        clientstate::commanddata::set(value12);
        clientstate::commandcapacity::set(value10);
    done121:;
        store<U8>((value7 + value18), 0u, 5u);
        clientstate::commandbytes::set(value16);
        if (clientstate::commandpending::get()) {
            clientstate::commandpending::set(0u);
        }
        value7 = clientstate::commandcapacity::get();
        word0 = value7;
        value18 = value18 + 5u;
        word1 = value18;
        if (word0 >= word1) {
            value7 = clientstate::commanddata::get();
            goto done125;
        }
        value7 = value7 ? (value7 << 1) : 64u;
        do {
            value10 = value7;
            value7 = value10 << 1;
        } while (value10 < value18);
        value15 = clientstate::commanddata::get();
        value7 = allocblock(value10);
        value12 = copymemory(value7, value15, value16);
        freeblock(value15);
        clientstate::commanddata::set(value12);
        clientstate::commandcapacity::set(value10);
    done125:;
        store<U32>((value7 + value16), 0u, value14);
        clientstate::commandbytes::set(value18);
    }
    value14 = load<U32>(arg3, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = clientstate::commandcapacity::get();
    word0 = value7;
    value25 = clientstate::commandbytes::get();
    value16 = value25 + 1u;
    word1 = value16;
    if (word0 >= word1) {
        value7 = clientstate::commanddata::get();
        goto done129;
    }
    value7 = value7 ? (value7 << 1) : 64u;
    do {
        value10 = value7;
        value7 = value10 << 1;
    } while (value10 < value16);
    value15 = clientstate::commanddata::get();
    value7 = allocblock(value10);
    value12 = copymemory(value7, value15, value25);
    freeblock(value15);
    clientstate::commanddata::set(value12);
    clientstate::commandcapacity::set(value10);
done129:;
    store<U8>((value7 + value25), 0u, 17u);
    clientstate::commandbytes::set(value16);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = clientstate::commandcapacity::get();
    word0 = value7;
    value18 = value25 + 5u;
    word1 = value18;
    if (word0 >= word1) {
        value7 = clientstate::commanddata::get();
        goto done133;
    }
    value7 = value7 ? (value7 << 1) : 64u;
    do {
        value10 = value7;
        value7 = value10 << 1;
    } while (value10 < value18);
    value15 = clientstate::commanddata::get();
    value7 = allocblock(value10);
    value12 = copymemory(value7, value15, value16);
    freeblock(value15);
    clientstate::commanddata::set(value12);
    clientstate::commandcapacity::set(value10);
done133:;
    store<U32>((value7 + value16), 0u, value14);
    clientstate::commandbytes::set(value18);
    if (!load<U8>(arg3, 177)) goto done101;
    store<U8>(arg3, 177, 0u);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value14 = load<U32>(arg3, 228);
    value7 = clientstate::commandcapacity::get();
    word0 = value7;
    value16 = value25 + 6u;
    word1 = value16;
    if (word0 >= word1) {
        value7 = clientstate::commanddata::get();
        goto done137;
    }
    value7 = value7 ? (value7 << 1) : 64u;
    do {
        value10 = value7;
        value7 = value10 << 1;
    } while (value10 < value16);
    value15 = clientstate::commanddata::get();
    value7 = allocblock(value10);
    value12 = copymemory(value7, value15, value18);
    freeblock(value15);
    clientstate::commanddata::set(value12);
    clientstate::commandcapacity::set(value10);
done137:;
    store<U8>((value7 + value18), 0u, 50u);
    clientstate::commandbytes::set(value16);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = clientstate::commandcapacity::get();
    word0 = value7;
    value18 = value25 + 10u;
    word1 = value18;
    if (word0 >= word1) {
        value7 = clientstate::commanddata::get();
        goto done141;
    }
    value7 = value7 ? (value7 << 1) : 64u;
    do {
        value10 = value7;
        value7 = value10 << 1;
    } while (value10 < value18);
    value15 = clientstate::commanddata::get();
    value7 = allocblock(value10);
    value12 = copymemory(value7, value15, value16);
    freeblock(value15);
    clientstate::commanddata::set(value12);
    clientstate::commandcapacity::set(value10);
done141:;
    store<U32>((value7 + value16), 0u, value14);
    clientstate::commandbytes::set(value18);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = clientstate::commandcapacity::get();
    word0 = value7;
    value15 = value25 + 11u;
    word1 = value15;
    if (word0 >= word1) {
        value7 = clientstate::commanddata::get();
        goto done145;
    }
    value7 = value7 ? (value7 << 1) : 64u;
    do {
        value10 = value7;
        value7 = value10 << 1;
    } while (value10 < value15);
    value14 = clientstate::commanddata::get();
    value7 = allocblock(value10);
    value12 = copymemory(value7, value14, value18);
    freeblock(value14);
    clientstate::commanddata::set(value12);
    clientstate::commandcapacity::set(value10);
done145:;
    store<U8>((value7 + value18), 0u, 0u);
    clientstate::commandbytes::set(value15);
done101:;
    store<U32>(frame, 104, value9);
    store<U32>(frame, 96, value11);
    store<U32>(frame, 92, arg3);
    value7 = load<U32>(value35, 16);
    word0 = value7;
    if (!word0) goto done7;
    word1 = frame + 104u;
    word5 = load<U32>(value7, 0);
    word5 = load<U32>(word5, 24);
    value13 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value7, word1, (frame + 96u), (frame + 92u), (frame + 72u));
done96:;
    word0 = load<U32>(arg1, 4);
    if (!load<U8>(word0, 0)) goto done87;
    value15 = load<U32>(arg3, 308);
    value18 = load<U32>(arg3, 304);
    value16 = load<U32>(arg3, 316);
    value7 = 0u;
    if (!value13) {
    repeat149:;
        value12 = value16 & value20;
        value39 = load<U64>((value18 + value12), 0u);
        value38 = value39 ^ value41;
        value38 = ((value38 ^ 18446744073709551615ull) & (value38 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value38)) {
            do {
                value14 = ((U32(U64(__builtin_ctzg(value38, 64))) >> 3) + value12) & value16;
                value10 = value15 + (value14 << 3);
                word1 = value10;
                if (value9 == load<U32>(word1, 0)) {
                    if (load<U32>(value10, 4) == value11) goto done150;
                }
                value38 = (value38 - 1ull) & value38;
                wide0 = value38;
            } while (!U32(!wide0));
        }
        word0 = ((value39 & ((value39 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
        if (word0) goto done87;
        value7 = value7 + 8u;
        value20 = value7 + value12;
        goto repeat149;
    done150:;
        if (value14 == value16) goto done87;
        store<U32>(arg3, 312, (load<U32>(arg3, 312) - 1u));
        value7 = value14 + value18;
        value13 = 254u;
        value10 = 0u;
        value12 = value14 - 8u;
        value38 = load<U64>((value18 + (value12 & value16)), 0u);
        value39 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value39) goto done154;
        value38 = load<U64>(value7, 0);
        value38 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
        if (!value38) goto done154;
        word2 = U32(U64(__builtin_clzg(value39, 64))) >> 3;
        value10 = (word2 + (U32(U64(__builtin_ctzg(value38, 64))) >> 3)) < 8u;
        value13 = value10 ? 4294967168u : 4294967294u;
    done154:;
        store<U8>(value7, 0, value13);
        word0 = load<U32>(arg3, 304);
        value7 = load<U32>(arg3, 316);
        store<U8>((word0 + ((value12 & value7) + (value7 & 7u))), 1u, value13);
        store<U32>(arg3, 324, (load<U32>(arg3, 324) + value10));
        goto done87;
    }
repeat156:;
    value14 = value16 & value20;
    value39 = load<U64>((value18 + value14), 0u);
    value38 = value39 ^ value41;
    value38 = ((value38 ^ 18446744073709551615ull) & (value38 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value38)) {
        do {
            value12 = ((U32(U64(__builtin_ctzg(value38, 64))) >> 3) + value14) & value16;
            value10 = value15 + (value12 << 3);
            word1 = value10;
            if (value9 == load<U32>(word1, 0)) {
                if (load<U32>(value10, 4) == value11) goto done157;
            }
            value38 = (value38 - 1ull) & value38;
            wide0 = value38;
        } while (!U32(!wide0));
    }
    word0 = !U32(!((value39 & ((value39 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull));
    if (!(word0)) {
        value7 = value7 + 8u;
        value20 = value7 + value14;
        goto repeat156;
    done157:;
        if (value12 != 4294967295u) goto done87;
    }
    value12 = recordwriters2400(value26, value33);
    store<U64>((load<U32>(arg3, 308) + (value12 << 3)), 0u, (value40 | U64(value9)));
    value10 = value33 & 127u;
    store<U8>((value12 + load<U32>(arg3, 304)), 0u, value10);
    word0 = load<U32>(arg3, 304);
    value7 = load<U32>(arg3, 316);
    store<U8>((word0 + ((value7 & (value12 - 8u)) + (value7 & 7u))), 1u, value10);
done87:;
    ++value9;
    word0 = value9;
    if (word0 != arg6) goto repeat86;
    ++value11;
    word0 = value11;
    if (word0 != arg7) goto repeat85;
done84:;
    store<U32>(arg3, 232, value28);
    store<U32>(arg3, 236, value27);
    if (!value29) goto done8;
    freeblock(value29);
done8:;
    value7 = load<U32>(arg3, 276);
    if (!value7) goto branch162;
    value60 = (F64(value7) * 0.05) + 1.0;
    if (U32(value60 < 4294967296.0) & U32(value60 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value60);
        goto done163;
    }
    word0 = 0u;
done163:;
    value31 = word0;
    if (!word0) goto done161;
    value32 = arg3 + 268u;
    value33 = U32(U32(S32(value27) > 1) ? value27 : 1u);
    value18 = U32(U32(S32(value28) > 1) ? value28 : 1u);
    value15 = arg3 + 304u;
    value24 = 0u;
repeat165:;
    value25 = load<U32>(arg3, 292);
    word0 = value25;
    if (!word0) goto done161;
    value12 = load<U32>(arg3, 300);
    value38 = load<U64>(value12, 4);
    value19 = U32((value38 >> (32ull & 63)));
    value22 = U32(value38);
    value9 = value25 * 12u;
    word0 = value9;
    if (S32(word0) < 13) goto done166;
    value7 = load<U32>(value12, 0);
    value10 = (value9 + value12) - 12u;
    store<U32>(value12, 0, load<U32>(value10, 0));
    store<U32>(value10, 0, value7);
    store<U32>(value12, 4, load<U32>(value10, 4));
    store<U32>(value10, 4, value22);
    store<U32>(value12, 8, load<U32>(value10, 8));
    store<U32>(value10, 8, value19);
    value14 = udiv(value9, 12u);
    word0 = value14;
    if (word0 < 3u) goto done166;
    value9 = value12 + 12u;
    if (value25 == 3u) {
        value11 = 1u;
        goto done167;
    }
    word0 = 2u;
    word1 = 1u;
    value10 = load<U32>(value12, 12);
    word2 = value10;
    value7 = load<U32>(value12, 24);
    word3 = value7;
    if (word2 != word3) {
        word2 = U32(value7 > value10) ? 4294967295u : 1u;
        goto done169;
    }
    value10 = load<U32>(value12, 16);
    word2 = value10;
    value7 = load<U32>(value12, 28);
    word3 = value7;
    if (word2 != word3) {
        word2 = U32(S32(value7) > S32(value10)) ? 4294967295u : 1u;
        goto done169;
    }
    value11 = 1u;
    value10 = load<U32>(value12, 20);
    word2 = value10;
    value7 = load<U32>(value12, 32);
    word3 = value7;
    if (word2 == word3) goto done167;
    word2 = U32(S32(value7) > S32(value10)) ? 4294967295u : 1u;
done169:;
    value7 = S32(word2) > 0;
    value11 = value7 ? word0 : word1;
    value9 = value7 ? (value12 + 24u) : value9;
done167:;
    value29 = load<U32>(value9, 0);
    word0 = value29;
    value30 = load<U32>(value12, 0);
    word1 = value30;
    if (word0 != word1) {
        word0 = U32(value29 < value30) ? 4294967295u : 1u;
        goto done173;
    }
    value23 = load<U32>(value9, 4);
    word0 = value23;
    value7 = load<U32>(value12, 4);
    word1 = value7;
    if (word0 != word1) {
        word0 = U32(S32(value7) > S32(value23)) ? 4294967295u : 1u;
        goto done173;
    }
    value20 = load<U32>(value9, 8);
    word0 = value20;
    value7 = load<U32>(value12, 8);
    word1 = value7;
    if (!(word0 == word1)) {
        word0 = U32(S32(value7) > S32(value20)) ? 4294967295u : 1u;
    done173:;
        if (S32(word0) > 0) goto done166;
        value20 = load<U32>(value12, 8);
        value23 = load<U32>(value12, 4);
    }
    value26 = value14 - 1u;
    value21 = (value14 - 3u) >> 1;
    value10 = value12;
    do {
        value7 = value10;
        store<U32>(value7, 0, value29);
        value10 = value9;
        store<U32>(value7, 4, load<U32>(value10, 4));
        store<U32>(value7, 8, load<U32>(value9, 8));
        if (S32(value11) > S32(value21)) goto done177;
        value7 = value11 << 1;
        value11 = value7 | 1u;
        value17 = value11 * 12u;
        value9 = value12 + value17;
        value7 = value7 + 2u;
        word0 = value7;
        if (S32(word0) >= S32(value26)) goto done178;
        value16 = value9 + 12u;
        word0 = value7;
        word1 = value11;
        value14 = load<U32>(value9, 0);
        word2 = value14;
        value7 = load<U32>(value9, 12);
        word3 = value7;
        if (word2 != word3) {
            word2 = U32(value7 > value14) ? 4294967295u : 1u;
            goto done179;
        }
        value17 = value12 + value17;
        value14 = load<U32>(value17, 4);
        word2 = value14;
        value7 = load<U32>(value16, 4);
        word3 = value7;
        if (word2 != word3) {
            word2 = U32(S32(value7) > S32(value14)) ? 4294967295u : 1u;
            goto done179;
        }
        value14 = load<U32>(value17, 8);
        word2 = value14;
        value7 = load<U32>(value16, 8);
        word3 = value7;
        if (word2 == word3) goto done178;
        word2 = U32(S32(value7) > S32(value14)) ? 4294967295u : 1u;
    done179:;
        value7 = S32(word2) > 0;
        value11 = value7 ? word0 : word1;
        value9 = value7 ? value16 : value9;
    done178:;
        value29 = load<U32>(value9, 0);
        word1 = value29;
        if (value30 != word1) {
            word0 = U32(value29 < value30) ? 4294967295u : 1u;
            goto done182;
        }
        value7 = load<U32>(value9, 4);
        word1 = value7;
        if (value23 != word1) {
            word0 = U32(S32(value7) < S32(value23)) ? 4294967295u : 1u;
            goto done182;
        }
        value7 = load<U32>(value9, 8);
        word0 = U32(value7 == value20) ? 0u : U32(U32(S32(value7) < S32(value20)) ? 4294967295u : 1u);
    done182:;
    } while (S32(word0) <= 0);
done177:;
    store<U32>(value10, 8, value20);
    store<U32>(value10, 4, value23);
    store<U32>(value10, 0, value30);
done166:;
    store<U32>(arg3, 292, (value25 - 1u));
    word0 = (((value19 * 380141568u) | ((value19 * 3432918353u) >> 17)) * 461845907u) ^ value22;
    value38 = (U64(((U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value38 = (value38 >> (32ull & 63)) ^ value38;
    value40 = (value38 & 127ull) * 72340172838076673ull;
    value7 = load<U32>(arg3, 272);
    value14 = load<U32>(arg3, 268);
    value17 = load<U32>(arg3, 280);
    value20 = 0u;
    value11 = U32(value38) >> 7;
    value9 = value11;
    word0 = value9;
repeat186:;
    value12 = value9 & value17;
    value39 = load<U64>((value14 + value12), 0u);
    value38 = value39 ^ value40;
    value38 = ((value38 ^ 18446744073709551615ull) & (value38 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value38)) {
        do {
            value10 = ((U32(U64(__builtin_ctzg(value38, 64))) >> 3) + value12) & value17;
            value9 = value7 + (value10 << 3);
            word1 = value9;
            if (value22 == load<U32>(word1, 0)) {
                if (load<U32>(value9, 4) == value19) goto done187;
            }
            value38 = (value38 - 1ull) & value38;
            wide0 = value38;
        } while (wide0 != 0ull);
    }
    word0 = ((value39 & ((value39 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done185;
    value20 = value20 + 8u;
    value9 = value20 + value12;
    goto repeat186;
done187:;
    if (value10 == value17) goto done185;
    recordwriters684((frame + 104u), value32, ((U64((value10 + value14))) | (U64(value9) << (32ull & 63))));
    if (S32(arg4) > S32(value22)) goto done185;
    if (S32(arg6) <= S32(value22)) goto done185;
    if (S32(arg5) > S32(value19)) goto done185;
    if (S32(arg7) <= S32(value19)) goto done185;
    value43 = F32(S32(load<U32>(value34, 0))) * 8.0f;
    store<F32>(frame, 116, value43);
    store<F32>(frame, 112, value43);
    value44 = value43 * (F32(S32((value19 - arg5))));
    store<F32>(frame, 108, value44);
    value42 = value43 * (F32(S32((value22 - arg4))));
    store<F32>(frame, 104, value42);
    if (!load<U8>(value37, 0)) goto done192;
    store<U32>(frame, 72, value22);
    store<U32>(frame, 96, value19);
    value7 = load<U32>(value36, 16);
    word0 = value7;
    if (!word0) goto done7;
    word3 = load<U32>(value7, 0);
    word3 = load<U32>(word3, 24);
    if ((reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value7, (frame + 72u), (frame + 96u)))) goto done192;
    value9 = 0u;
    if (load<U32>(arg3, 228) == 4294967295u) goto done191;
    applytransform(arg3);
    clearrect(load<U32>(arg3, 228), value42, value44, value43, value43);
    goto done191;
done192:;
    if (load<U32>(arg3, 228) == 4294967295u) {
        newcanvas(arg3, value18, value33);
        resetcanvas(arg3);
    }
    store<U32>(frame, 72, value22);
    store<U32>(frame, 96, value19);
    store<U32>(frame, 92, arg3);
    value7 = load<U32>(value35, 16);
    word0 = value7;
    if (!word0) goto done7;
    word1 = frame + 72u;
    word5 = load<U32>(value7, 0);
    word5 = load<U32>(word5, 24);
    value9 = reinterpret_cast<U32(*)(U32, U32, U32, U32, U32)>(word5)(value7, word1, (frame + 96u), (frame + 92u), (frame + 104u));
done191:;
    word0 = load<U32>(arg1, 4);
    if (!load<U8>(word0, 0)) goto done194;
    if (value9) {
        store<U32>(frame, 76, value19);
        store<U32>(frame, 72, value22);
        store<U32>(frame, 96, value15);
        store<U32>(frame, 100, (frame + 72u));
        recordwriters2401((frame + 104u), (frame + 96u), value22, value19);
        goto done194;
    }
    value9 = load<U32>(arg3, 308);
    value14 = load<U32>(arg3, 304);
    value17 = load<U32>(arg3, 316);
    value20 = 0u;
repeat196:;
    value10 = value11 & value17;
    value39 = load<U64>((value14 + value10), 0u);
    value38 = value39 ^ value40;
    value38 = ((value38 ^ 18446744073709551615ull) & (value38 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value38)) {
        do {
            value12 = ((U32(U64(__builtin_ctzg(value38, 64))) >> 3) + value10) & value17;
            value7 = value9 + (value12 << 3);
            word1 = value7;
            if (value22 == load<U32>(word1, 0)) {
                if (load<U32>(value7, 4) == value19) goto done197;
            }
            value38 = (value38 - 1ull) & value38;
            wide0 = value38;
        } while (wide0 != 0ull);
    }
    word0 = ((value39 & ((value39 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull) != 0ull;
    if (word0) goto done194;
    value20 = value20 + 8u;
    value11 = value20 + value10;
    goto repeat196;
done197:;
    if (value12 == value17) goto done194;
    store<U32>(arg3, 312, (load<U32>(arg3, 312) - 1u));
    value7 = value12 + value14;
    value9 = 254u;
    value11 = 0u;
    value10 = value12 - 8u;
    value38 = load<U64>((value14 + (value17 & value10)), 0u);
    value39 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value39) goto done201;
    value38 = load<U64>(value7, 0);
    value38 = (value38 & ((value38 ^ 18446744073709551615ull) << (6ull & 63))) & 9259542123273814144ull;
    if (!value38) goto done201;
    word2 = U32(U64(__builtin_clzg(value39, 64))) >> 3;
    value11 = (word2 + (U32(U64(__builtin_ctzg(value38, 64))) >> 3)) < 8u;
    value9 = value11 ? 4294967168u : 4294967294u;
done201:;
    store<U8>(value7, 0, value9);
    word0 = load<U32>(arg3, 304);
    value7 = load<U32>(arg3, 316);
    store<U8>((word0 + ((value10 & value7) + (value7 & 7u))), 1u, value9);
    store<U32>(arg3, 324, (load<U32>(arg3, 324) + value11));
done194:;
    ++value24;
done185:;
    if (value24 >= value31) goto done161;
    if (load<U32>(arg3, 276)) goto repeat165;
    goto done161;
branch162:;
    store<U32>(arg3, 264, 0u);
    store<U32>(arg3, 292, 0u);
done161:;
    word0 = load<U32>(arg1, 4);
    word0 = !load<U8>(word0, 0);
    if (!U32(word0 | U32(load<U32>(arg3, 312) != 0u))) goto done202;
    if (load<U32>(arg3, 228) == 4294967295u) goto done202;
    arg6 = load<U32>(arg1, 32);
    word0 = load<U32>(arg6, 8);
    value48 = load<F32>(word0, 4);
    word0 = load<U32>(arg1, 36);
    value46 = load<F32>(word0, 0);
    word0 = load<U32>(arg6, 4);
    value49 = load<F32>(word0, 4);
    word0 = load<U32>(arg6, 0);
    word0 = load<U32>(word0, 0);
    value50 = load<F32>(word0, 0);
    arg6 = load<U32>(arg1, 24);
    word0 = load<U32>(arg6, 8);
    value51 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 28);
    value47 = load<F32>(word0, 0);
    word0 = load<U32>(arg6, 4);
    value52 = load<F32>(word0, 0);
    word0 = load<U32>(arg6, 0);
    word0 = load<U32>(word0, 0);
    value43 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 44);
    word0 = load<U32>(word0, 0);
    value44 = load<F32>(word0, 0);
    word0 = load<U32>(arg1, 40);
    word0 = load<U32>(word0, 0);
    value42 = load<F32>(word0, 0);
    arg7 = load<U32>(arg3, 236);
    arg6 = load<U32>(arg3, 232);
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg3, 228);
    real4 = F32(S32(arg6));
    real5 = F32(S32(arg7));
    real6 = F32(((F64(value51) * 0.5) + (F64((value43 * ((value47 * F32(S32(arg4))) - value52))))));
    real7 = F32(((F64(value48) * 0.5) + (F64((value50 * ((value46 * F32(S32(arg5))) - value49))))));
    drawcanvasregion(word0, word1, 0.0f, 0.0f, real4, real5, real6, real7, (value42 * (value47 * value59)), (value44 * (value46 * value58)));
    store<F64>(arg3, 208, clockms());
    store<U8>(load<U32>(arg1, 48), 0u, 1u);
done202:;
    clientmem::popframe(frame, 336);
    return;
done7:;
    browserhooks413();
    __builtin_trap();
done6:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 787
void paths787(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 value9 = 0, value10 = 0, value11 = 0, word0, word1, word2;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    real0 = load<F32>(arg1, 12);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 16);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 20) + -512.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 24) + -512.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    value5 = U32(load<U8>(arg1, 28));
    word0 = value5;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done5;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done5;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done5:;
    if (!(word0 == (word1 & 1u))) {
    done4:;
        store<U64>(arg1, 20, 4899916395719950336ull);
        store<U64>(arg1, 12, 0ull);
        word0 = arg1;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done7;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done7;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done7:;
        store<U8>(word0, 28, (word1 & 1u));
        value5 = load<U32>(arg1, 0);
        if (value5) {
            value4 = load<U32>(arg1, 8);
            value6 = value4 + (value5 * 240u);
            do {
                value7 = load<U32>(value4, 228);
                if (value7 != 4294967295u) {
                    value5 = load<U32>(value4, 200);
                    if (value5) {
                        store<U32>(value5, 196, load<U32>(value4, 196));
                        goto done12;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value4) goto done12;
                    store<U32>(clientmem::activehead, 0, load<U32>(value4, 196));
                done12:;
                    value8 = load<U32>(value4, 196);
                    if (value8) {
                        store<U32>(value8, 200, value5);
                    }
                    store<U64>(value4, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value4, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value4, 196)) goto done2;
                if (load<U32>(value4, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == value4) goto done2;
                value4 = value4 + 240u;
                word0 = value4;
            } while (word0 != value6);
        }
        store<U32>(arg1, 0, 0u);
    }
    if (!load<U8>(arg2, 144)) {
        value12 = load<F32>(arg2, 12);
        value14 = load<F32>(arg2, 8);
        value15 = load<F32>(arg2, 4);
        real0 = load<F32>(arg2, 0);
        goto done15;
    }
    value15 = load<F32>(arg2, 100) * 0.0f;
    value13 = load<F32>(arg2, 84);
    value14 = load<F32>(arg2, 8);
    value18 = load<F32>(arg2, 92);
    value19 = load<F32>(arg2, 12);
    value12 = value15 + ((value13 * value14) + (value18 * value19));
    value16 = load<F32>(arg2, 96) * 0.0f;
    value17 = load<F32>(arg2, 80);
    value20 = load<F32>(arg2, 88);
    value14 = value16 + ((value17 * value14) + (value20 * value19));
    real1 = value13;
    value13 = load<F32>(arg2, 0);
    real2 = value18;
    value18 = load<F32>(arg2, 4);
    value15 = value15 + ((real1 * value13) + (real2 * value18));
    real0 = value16 + ((value17 * value13) + (value20 * value18));
done15:;
    value13 = real0;
    real0 = load<F32>(arg1, 20);
    real0 = real0 - load<F32>(arg1, 12);
    value14 = __builtin_fabsf(value14);
    value15 = __builtin_fabsf(value15);
    value14 = U32(value14 > value15) ? value14 : value15;
    value12 = __builtin_fabsf(value12);
    value15 = __builtin_fabsf(value13);
    value12 = U32(value12 > value15) ? value12 : value15;
    value12 = U32(value12 < value14) ? value14 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done17;
    real1 = load<F32>(arg1, 24);
    if ((value12 * (real1 - load<F32>(arg1, 16))) < 0.5f) goto done17;
    value11 = U32(load<U8>(arg2, 192));
    value6 = load<U32>(arg1, 8);
    value9 = load<U32>(arg1, 0);
    value8 = value6 + (value9 * 240u);
    value4 = value6;
    if (!value9) goto done19;
    do {
        if (load<U32>(value4, 228) == 4294967295u) goto done19;
        value4 = value4 + 240u;
        word0 = value4;
    } while (word0 != value8);
    value5 = value8;
    goto done18;
done19:;
    if (value4 == value8) {
        value5 = value4;
        goto done18;
    }
    value7 = value4 + 240u;
    if (value8 == value7) {
        value5 = value4;
        goto done18;
    }
    value5 = value4;
    do {
        value6 = value7;
        if (load<U32>(value4, 468) != 4294967295u) {
            if (value5 != value6) {
                value9 = load<U32>(value5, 228);
                if (value9 != 4294967295u) {
                    value7 = load<U32>(value5, 200);
                    if (value7) {
                        store<U32>(value7, 196, load<U32>(value5, 196));
                        goto done27;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done27;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done27:;
                    value10 = load<U32>(value5, 196);
                    if (value10) {
                        store<U32>(value10, 200, value7);
                    }
                    store<U64>(value5, 196, 0ull);
                    releasecanvasid(value9);
                    store<U32>(value5, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value5, 196)) goto done2;
                if (load<U32>(value5, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == value5) goto done2;
                movecanvas(value5, value6);
            }
            store<U8>(value5, 236, U32(load<U8>(value4, 476)));
            store<U32>(value5, 232, load<U32>(value4, 472));
            value5 = value5 + 240u;
        }
        value4 = value6;
        value7 = value4 + 240u;
        word0 = value7;
    } while (word0 != value8);
    value9 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 8);
done18:;
    value8 = value6 + (value9 * 240u);
    if (value5 != value8) {
        value4 = value5;
        do {
            value9 = load<U32>(value4, 228);
            if (value9 != 4294967295u) {
                value7 = load<U32>(value4, 200);
                if (value7) {
                    store<U32>(value7, 196, load<U32>(value4, 196));
                    goto done33;
                }
                if (load<U32>(clientmem::activehead, 0) != value4) goto done33;
                store<U32>(clientmem::activehead, 0, load<U32>(value4, 196));
            done33:;
                value10 = load<U32>(value4, 196);
                if (value10) {
                    store<U32>(value10, 200, value7);
                }
                store<U64>(value4, 196, 0ull);
                releasecanvasid(value9);
                store<U32>(value4, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value4, 196)) goto done2;
            if (load<U32>(value4, 200)) goto done2;
            if (load<U32>(clientmem::activehead, 0) == value4) goto done2;
            value4 = value4 + 240u;
            word0 = value4;
        } while (word0 != value8);
    }
    store<U32>(arg1, 0, (sdiv<S32>((value5 - value6), 240u)));
    store<U64>(frame, 272, 0ull);
    store<U64>(frame, 264, 4575657221408423936ull);
    store<U16>(frame, 300, 0u);
    store<U64>(frame, 344, 4575657221408423936ull);
    store<U64>(frame, 328, 0ull);
    store<U64>(frame, 320, 4575657221408423936ull);
    store<U64>(frame, 292, 1065353216ull);
    store<U8>(frame, 288, 0u);
    store<U32>(frame, 284, 0u);
    store<U8>(frame, 280, 1u);
    store<U64>(frame, 256, 1065353216ull);
    store<U64>(frame, 248, 0ull);
    store<U64>(frame, 240, 4575657221408423936ull);
    store<U64>(frame, 232, 1065353216ull);
    store<U64>(frame, 336, 1065353216ull);
    store<U64>(frame, 312, 1065353216ull);
    store<U16>(frame, 308, 0u);
    store<U32>(frame, 304, 1092616192u);
    store<U64>(frame, 360, 0ull);
    store<U64>(frame, 352, 0ull);
    store<U16>(frame, 420, 256u);
    store<U8>(frame, 388, 0u);
    store<U32>(frame, 416, 1148846080u);
    store<U64>(frame, 368, 18446744073709551615ull);
    store<U64>(frame, 428, 0ull);
    store<U8>(frame, 424, 0u);
    store<U8>(frame, 409, 0u);
    store<U64>(frame, 400, 4607182418800017408ull);
    store<U32>(frame, 392, 0u);
    store<U8>(frame, 380, 0u);
    store<U8>(frame, 376, 0u);
    time_ms = clockms();
    store<U8>(frame, 468, value11);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value5 = load<U32>(arg1, 0);
    if (value5) {
        value4 = load<U32>(arg1, 8);
        value8 = value4 + (value5 * 240u);
        value15 = F32((value25 * 1.4286));
        value13 = F32((value25 * 0.8333));
        value26 = value25 * 1.1;
        value5 = 0u;
        value6 = 0u;
        do {
            if (U32(load<U8>(value4, 236)) != value11) goto done39;
            value14 = load<F32>(value4, 232);
            real0 = value14;
            if (real0 < value13) goto done39;
            if (value14 > value15) goto done39;
            value7 = U32(U32(value12 <= value14) ? U32(U32(value26 >= F64(value14)) ? 2u : 1u) : 0u);
            if (!value6) goto done40;
            if (S32(value5) < S32(value7)) goto done40;
            if (value5 != value7) goto done39;
            if (!U32(value14 > load<F32>(value6, 232))) goto done39;
        done40:;
            value6 = value4;
            value5 = value7;
        done39:;
            value4 = value4 + 240u;
            word0 = value4;
        } while (word0 != value8);
        if (value6) goto done36;
    }
    value12 = F32((value25 * 1.1));
    store<F32>(frame, 464, value12);
    real0 = load<F32>(arg1, 24);
    real0 = (real0 - load<F32>(arg1, 16)) * value12;
    value14 = __builtin_ceilf(real0);
    real0 = value14;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done41;
    }
    word0 = 2147483648u;
done41:;
    value5 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value6 = frame + 232u;
    word0 = value6;
    real1 = load<F32>(arg1, 20);
    real1 = (real1 - load<F32>(arg1, 12)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done43;
    }
    word1 = 2147483648u;
done43:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value5);
    resetcanvas(value6);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value6, 184u);
    value12 = load<F32>(frame, 252);
    value14 = load<F32>(frame, 236);
    value15 = value14 * 0.0f;
    value13 = load<F32>(frame, 244);
    value18 = value13 * 0.0f;
    value19 = value12 + (value15 + value18);
    value16 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value14 = value16 + ((value14 * value12) + value18);
    value18 = -load<F32>(arg1, 12);
    value15 = value16 + (value15 + (value12 * value13));
    value16 = load<F32>(arg1, 16);
    store<F32>(frame, 252, (value19 + ((value14 * value18) - (value15 * value16))));
    store<U8>(frame, 280, 1u);
    value13 = load<F32>(frame, 248);
    value17 = load<F32>(frame, 232);
    value20 = value17 * 0.0f;
    value21 = load<F32>(frame, 240);
    value22 = value21 * 0.0f;
    value23 = value13 + (value20 + value22);
    value24 = value13 * 0.0f;
    value13 = value24 + ((value17 * value12) + value22);
    value12 = value24 + (value20 + (value12 * value21));
    store<F32>(frame, 248, (value23 + ((value13 * value18) - (value16 * value12))));
    value18 = value19 * 0.0f;
    store<F32>(frame, 244, (value18 + ((value14 * 0.0f) + value15)));
    value19 = value23 * 0.0f;
    store<F32>(frame, 240, (value19 + ((value13 * 0.0f) + value12)));
    store<F32>(frame, 236, (value18 + (value14 + (value15 * 0.0f))));
    store<F32>(frame, 232, (value19 + (value13 + (value12 * 0.0f))));
    value5 = load<U32>(arg3, 0);
    store<U8>(frame, 14, U32(load<U8>(value5, 2)));
    store<U16>(frame, 12, U32(load<U16>(value5, 0)));
    setfillcolor(value6, (frame + 12u));
    arg3 = load<U32>(arg3, 4);
    value5 = owners382(arg3);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg3, 388)));
    }
    arg3 = frame + 232u;
    word0 = copymemory(arg3, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(arg1, arg3);
    word0 = load<U32>(arg1, 8);
    value6 = (word0 + (load<U32>(arg1, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done36;
    arg3 = load<U32>(frame, 432);
    if (arg3) {
        store<U32>(arg3, 196, load<U32>(frame, 428));
        goto done47;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done47;
    value4 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value4);
    goto done46;
done47:;
    value4 = load<U32>(frame, 428);
done46:;
    if (value4) {
        store<U32>(value4, 200, arg3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done36:;
    if (load<U32>(frame, 428)) goto done2;
    if (load<U32>(frame, 432)) goto done2;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done2;
    value12 = load<F32>(arg1, 12);
    value19 = load<F32>(arg1, 20);
    value15 = load<F32>(value6, 232);
    value14 = load<F32>(arg1, 16);
    value18 = load<F32>(arg1, 24);
    store<U64>(frame, 56, load<U64>(arg2, 16));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 16);
    value16 = load<F32>(arg2, 0);
    value17 = value16 * 0.0f;
    value20 = load<F32>(arg2, 8);
    value21 = value20 * 0.0f;
    value22 = value13 + (value17 + value21);
    value23 = value22 * 0.0f;
    value24 = value13 * 0.0f;
    value13 = value24 + (value16 + value21);
    value16 = value24 + (value17 + value20);
    value17 = value16 * 0.0f;
    store<F32>(arg2, 0, (value23 + (value13 + value17)));
    store<F32>(arg2, 8, (value23 + ((value13 * -0.0f) + value16)));
    store<F32>(arg2, 16, (value22 + ((value13 * 0.0f) + value17)));
    value13 = load<F32>(arg2, 20);
    value16 = load<F32>(arg2, 4);
    value17 = value16 * 0.0f;
    value20 = load<F32>(arg2, 12);
    value21 = value20 * 0.0f;
    value22 = value13 + (value17 + value21);
    value23 = value22 * 0.0f;
    value24 = value13 * 0.0f;
    value13 = value24 + (value16 + value21);
    value16 = value24 + (value17 + value20);
    value17 = value16 * 0.0f;
    store<F32>(arg2, 4, (value23 + (value13 + value17)));
    store<F32>(arg2, 12, (value23 + ((value13 * -0.0f) + value16)));
    store<F32>(arg2, 20, (value22 + ((value13 * 0.0f) + value17)));
    arg1 = load<U8>(arg2, 177);
    if (arg1) {
        store<U8>(arg2, 177, 0u);
        setcomposite(load<U32>(arg2, 228), 0u);
    }
    value13 = value18 - value14;
    value18 = value15 * value13;
    value19 = value19 - value12;
    value15 = value19 * value15;
    if (load<U8>(arg2, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value5 = 0u;
        store<U16>(frame, 300, 0u);
        store<U64>(frame, 344, 4575657221408423936ull);
        store<U64>(frame, 328, 0ull);
        store<U64>(frame, 320, 4575657221408423936ull);
        store<U64>(frame, 292, 1065353216ull);
        store<U8>(frame, 288, 0u);
        store<U32>(frame, 284, 0u);
        store<U8>(frame, 280, 1u);
        store<U64>(frame, 256, 1065353216ull);
        store<U64>(frame, 248, 0ull);
        store<U64>(frame, 240, 4575657221408423936ull);
        store<U64>(frame, 232, 1065353216ull);
        store<U64>(frame, 336, 1065353216ull);
        store<U64>(frame, 312, 1065353216ull);
        store<U16>(frame, 308, 0u);
        store<U32>(frame, 304, 1092616192u);
        store<U64>(frame, 360, 0ull);
        store<U64>(frame, 352, 0ull);
        store<U16>(frame, 420, 256u);
        store<U8>(frame, 388, 0u);
        store<U32>(frame, 416, 3212836864u);
        store<U64>(frame, 368, 18446744073709551615ull);
        store<U64>(frame, 428, 0ull);
        store<U8>(frame, 424, 0u);
        store<U8>(frame, 409, 0u);
        store<U64>(frame, 400, 4607182418800017408ull);
        store<U32>(frame, 392, 0u);
        store<U8>(frame, 380, 0u);
        store<U8>(frame, 376, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 456, 18446744069414584321ull);
        store<U64>(frame, 448, 4294967296ull);
        store<F64>(frame, 440, time_ms2);
        value7 = 0u;
        if (load<U32>(value6, 228) != 4294967295u) {
            value7 = load<U32>(value6, 224);
            value5 = load<U32>(value6, 220);
        }
        arg3 = frame + 232u;
        newcanvas(arg3, U32(U32(S32(value5) > 1) ? value5 : 1u), U32(U32(S32(value7) > 1) ? value7 : 1u));
        resetcanvas(arg3);
        if (load<U32>(value6, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value6, 228));
            store<F64>(value6, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value6 = load<U8>(arg2, 219);
        value25 = F64(value6) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(arg2, 219);
            goto done59;
        }
        word1 = value6;
    done59:;
        arg3 = word1 & 255u;
        if (arg3) {
            value16 = F32((255.0 / F64(arg3)));
            value17 = value16 * F32(U32(load<U8>(arg2, 217)));
            value17 = U32(value17 < 255.0f) ? value17 : 255.0f;
            if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value17);
                goto done61;
            }
            word1 = 0u;
        done61:;
            word1 = word1 << 8;
            value17 = value16 * F32(U32(load<U8>(arg2, 218)));
            value17 = U32(value17 < 255.0f) ? value17 : 255.0f;
            if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value17);
                goto done63;
            }
            word2 = 0u;
        done63:;
            arg3 = word1 | (word2 << 16);
            value16 = value16 * F32(U32(load<U8>(arg2, 216)));
            value16 = U32(value16 < 255.0f) ? value16 : 255.0f;
            if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value16);
                goto done65;
            }
            word1 = 0u;
        done65:;
            word1 = word1 | arg3;
            goto done60;
        }
        word1 = 0u;
    done60:;
        value6 = word1;
        arg3 = word1 >> 16;
        store<U8>(word0, 10, arg3);
        store<U16>(frame, 472, value6);
        store<U16>(frame, 8, value6);
        store<U8>(frame, 474, arg3);
        arg3 = frame + 232u;
        setfillcolor(arg3, (frame + 8u));
        applytransform(arg3);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value5)), F32(S32(value7)));
        if (load<U32>(frame, 460) == 4294967295u) goto done52;
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value15, value18, value12, value14, value19, value13);
        store<F64>(frame, 440, clockms());
        value4 = load<U32>(frame, 460);
        if (value4 == 4294967295u) goto done52;
        arg3 = load<U32>(frame, 432);
        if (arg3) {
            store<U32>(arg3, 196, load<U32>(frame, 428));
            goto done54;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done54;
        value5 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value5);
        goto done53;
    }
    if (load<U32>(value6, 228) == 4294967295u) goto done51;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    drawcanvasregion(word0, load<U32>(value6, 228), 0.0f, 0.0f, value15, value18, value12, value14, value19, value13);
    store<F64>(value6, 208, clockms());
    goto done51;
done54:;
    value5 = load<U32>(frame, 428);
done53:;
    if (value5) {
        store<U32>(value5, 200, arg3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value4);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done52:;
    if (load<U32>(frame, 428)) goto done2;
    if (load<U32>(frame, 432)) goto done2;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done2;
done51:;
    if (arg1 != U32(load<U8>(arg2, 177))) {
        store<U8>(arg2, 177, arg1);
        setcomposite(load<U32>(arg2, 228), arg1);
    }
    store<U64>(arg2, 0, load<U64>(frame, 40));
    store<U64>(arg2, 16, load<U64>(frame, 56));
    store<U64>(arg2, 8, load<U64>(frame, 48));
    store<U8>(arg2, 48, 1u);
done17:;
    clientmem::popframe(frame, 480);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 854
void paths854(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    F32 value4 = 0;
    F64 value5 = 0;
    value2 = load<U32>(arg1, 4);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 0);
    applytransform(value3);
    movepath(load<U32>(value3, 228), 0.0f, 0.0f);
    value4 = cosinef(arg2) * 35.0f;
    value3 = U32(load<U8>(value2, 4));
    arg2 = sinef(arg2) * 35.0f;
    value5 = F64(arg2);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    if (value3 == 72u) {
        applytransform(value2);
        linepath(load<U32>(value2, 228), (F32((value5 * 0.9))), (F32((F64(value4) * 0.8))));
        word0 = load<U32>(arg1, 0);
        value2 = load<U32>(word0, 0);
        applytransform(value2);
        linepath(load<U32>(value2, 228), arg2, value4);
        goto done2;
    }
    applytransform(value2);
    quadraticpath(load<U32>(value2, 228), (F32((value5 * 0.8))), (value4 * 0.5f), arg2, value4);
done2:;
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
}

// 原函式 1008
void paths1008(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value10 = 0, value11 = 0, word0, word1, word2, word3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0;
    F64 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, decimal0;
    F64 decimal1;
    F64 minimum;
    F64 minimum2;
    frame = clientmem::pushframe(304);
    word0 = load<U32>(arg1, 4);
    value8 = U32(load<U8>(word0, 0));
    word0 = load<U32>(arg1, 0);
    value10 = U32(load<U8>(word0, 0));
    word1 = load<U32>(arg1, 8);
    value6 = load<U32>(word1, 0);
    store<U64>(frame, 296, load<U64>(value6, 16));
    store<U64>(frame, 288, load<U64>(value6, 8));
    store<U64>(frame, 280, load<U64>(value6, 0));
    store<U8>(value6, 48, 1u);
    value13 = load<F32>(value6, 16);
    value12 = load<F32>(value6, 0);
    value14 = load<F32>(value6, 8);
    store<F32>(value6, 16, (value13 + ((value12 * arg2) + (value14 * arg3))));
    value13 = value13 * 0.0f;
    store<F32>(value6, 8, (value13 + (value14 + (value12 * 0.0f))));
    store<F32>(value6, 0, (value13 + (value12 + (value14 * 0.0f))));
    value13 = load<F32>(value6, 20);
    value15 = value13 * 0.0f;
    value12 = load<F32>(value6, 4);
    value14 = load<F32>(value6, 12);
    store<F32>(value6, 4, (value15 + (value12 + (value14 * 0.0f))));
    store<F32>(value6, 12, (value15 + (value14 + (value12 * 0.0f))));
    store<F32>(value6, 20, (value13 + ((value12 * arg2) + (value14 * arg3))));
    word0 = load<U32>(arg1, 12);
    if (U32(load<U8>(word0, 9)) & 4u) {
        if (!load<U8>(6263584u, 0)) {
            initpetals();
            initpetals();
            value4 = load<U32>(5719768u, 0);
            store<U64>(frame, 97, 0ull);
            store<U8>(frame, 112, 0u);
            store<U32>(frame, 108, 0u);
            store<U16>(frame, 88, 1111u);
            store<U64>(frame, 90, 0ull);
            store<U32>(6263580u, 0, (reinterpret_cast<U32(*)(U32)>(value4)((frame + 88u))));
            store<U8>(6263584u, 0, 1u);
        }
        word0 = load<U32>(arg1, 8);
        value4 = load<U32>(word0, 0);
        savecanvas(load<U32>(value4, 228));
        copydest = copymemory(((frame + 88u) | 4u), value4, 184u);
        store<U8>(frame, 68, 0u);
        store<U8>(frame, 80, 0u);
        store<U64>(frame, 48, 72057594037927936ull);
        store<U64>(frame, 40, 0ull);
        store<U64>(frame, 60, 0ull);
        store<U8>(frame, 56, 0u);
        store<U64>(frame, 72, 0ull);
        value9 = load<U32>(6263580u, 0);
        word0 = value9;
        word1 = load<U32>(arg1, 8);
        word1 = load<U32>(word1, 0);
        word2 = frame + 40u;
        word3 = load<U32>(value9, 0);
        word3 = load<U32>(word3, 168);
        reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
        copydest2 = copymemory(value4, copydest, 178u);
        beginpath(load<U32>(copydest2, 228));
        restorecanvas(load<U32>(copydest2, 228));
    }
    word0 = load<U32>(arg1, 16);
    if (load<U8>(word0, 0)) {
        word0 = load<U32>(arg1, 4);
        if (load<U8>(word0, 0)) {
            word0 = load<U32>(arg1, 8);
            arg4 = load<U32>(word0, 0);
            store<U8>(arg4, 48, 1u);
            arg2 = load<F32>(arg4, 16);
            arg3 = load<F32>(arg4, 0);
            value12 = arg3 * 0.0f;
            value14 = load<F32>(arg4, 8);
            value13 = value14 * 0.0f;
            store<F32>(arg4, 16, (arg2 + (value12 + value13)));
            arg2 = arg2 * 0.0f;
            store<F32>(arg4, 8, (arg2 + (value12 + (value14 * 0.5f))));
            store<F32>(arg4, 0, (arg2 + ((arg3 * 0.5f) + value13)));
            arg2 = load<F32>(arg4, 20);
            arg3 = load<F32>(arg4, 4);
            value12 = arg3 * 0.0f;
            value14 = load<F32>(arg4, 12);
            value13 = value14 * 0.0f;
            store<F32>(arg4, 20, (arg2 + (value12 + value13)));
            arg2 = arg2 * 0.0f;
            store<F32>(arg4, 12, (arg2 + (value12 + (value14 * 0.5f))));
            store<F32>(arg4, 4, (arg2 + ((arg3 * 0.5f) + value13)));
        }
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        store<U32>(arg4, 60, 1077936128u);
        setlinewidth(load<U32>(arg4, 228), 3.0f);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        value4 = load<U32>(arg1, 20);
        store<U8>(frame, 22, U32(load<U8>(value4, 2)));
        store<U16>(frame, 20, U32(load<U16>(value4, 0)));
        setstrokecolor(arg4, (frame + 20u));
        word0 = load<U32>(arg1, 8);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        movepath(load<U32>(arg4, 228), -4.0f, -4.0f);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        linepath(load<U32>(arg4, 228), 4.0f, 4.0f);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        strokepath(load<U32>(arg4, 228));
        word0 = load<U32>(arg1, 8);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        movepath(load<U32>(arg4, 228), 4.0f, -4.0f);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        linepath(load<U32>(arg4, 228), -4.0f, 4.0f);
        word0 = load<U32>(arg1, 8);
        arg1 = load<U32>(word0, 0);
        applytransform(arg1);
        strokepath(load<U32>(arg1, 228));
        goto done4;
    }
    word0 = load<U32>(arg1, 8);
    value4 = load<U32>(word0, 0);
    store<U8>(value4, 48, 1u);
    arg3 = load<F32>(value4, 16);
    value12 = load<F32>(value4, 0);
    value14 = value12 * 0.0f;
    arg2 = load<F32>(value4, 8);
    value13 = arg2 * 0.0f;
    store<F32>(value4, 16, (arg3 + (value14 + value13)));
    arg3 = arg3 * 0.0f;
    store<F32>(value4, 8, (arg3 + (value14 + (arg2 + arg2))));
    store<F32>(value4, 0, (arg3 + (value12 + value13)));
    arg3 = load<F32>(value4, 20);
    value12 = load<F32>(value4, 4);
    value14 = value12 * 0.0f;
    arg2 = load<F32>(value4, 12);
    value13 = arg2 * 0.0f;
    store<F32>(value4, 20, (arg3 + (value14 + value13)));
    arg3 = arg3 * 0.0f;
    store<F32>(value4, 12, (arg3 + (value14 + (arg2 + arg2))));
    store<F32>(value4, 4, (arg3 + (value12 + value13)));
    word0 = load<U32>(arg1, 0);
    if (!load<U8>(word0, 0)) goto done7;
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) goto done7;
    word0 = load<U32>(arg1, 8);
    value4 = load<U32>(word0, 0);
    store<U8>(value4, 48, 1u);
    arg2 = load<F32>(value4, 16);
    arg3 = load<F32>(value4, 0);
    value12 = arg3 * 0.0f;
    value14 = load<F32>(value4, 8);
    value13 = value14 * 0.0f;
    store<F32>(value4, 16, (arg2 + (value12 + value13)));
    value15 = load<F32>(value4, 20);
    value16 = value15 * 0.0f;
    value17 = load<F32>(value4, 4);
    value18 = value17 * 0.0f;
    value19 = load<F32>(value4, 12);
    store<F32>(value4, 12, (value16 + (value18 + value19)));
    arg2 = arg2 * 0.0f;
    store<F32>(value4, 8, (arg2 + (value12 + value14)));
    store<F32>(value4, 0, (arg2 + ((arg3 * 1.5f) + value13)));
    arg2 = value19 * 0.0f;
    store<F32>(value4, 20, (value15 + (value18 + arg2)));
    store<F32>(value4, 4, (value16 + ((value17 * 1.5f) + arg2)));
done7:;
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) {
        word0 = load<U32>(arg1, 8);
        value4 = load<U32>(word0, 0);
        store<U8>(value4, 48, 1u);
        arg2 = load<F32>(value4, 16);
        arg3 = load<F32>(value4, 0);
        value12 = arg3 * 0.0f;
        value14 = load<F32>(value4, 8);
        value13 = value14 * 0.0f;
        store<F32>(value4, 16, (arg2 + (value12 + value13)));
        arg2 = arg2 * 0.0f;
        store<F32>(value4, 8, (arg2 + (value12 + (value14 * 0.5f))));
        store<F32>(value4, 0, (arg2 + (arg3 + value13)));
        arg2 = load<F32>(value4, 20);
        arg3 = load<F32>(value4, 4);
        value12 = arg3 * 0.0f;
        value14 = load<F32>(value4, 12);
        value13 = value14 * 0.0f;
        store<F32>(value4, 20, (arg2 + (value12 + value13)));
        arg2 = arg2 * 0.0f;
        store<F32>(value4, 12, (arg2 + (value12 + (value14 * 0.5f))));
        store<F32>(value4, 4, (arg2 + (arg3 + value13)));
    }
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 8);
    value4 = load<U32>(word0, 0);
    applytransform(value4);
    arcpath(load<U32>(value4, 228), 0.0f, 0.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 8);
    value4 = load<U32>(word0, 0);
    value7 = load<U32>(arg1, 20);
    store<U8>(frame, 18, U32(load<U8>(value7, 2)));
    store<U16>(frame, 16, U32(load<U16>(value7, 0)));
    setfillcolor(value4, (frame + 16u));
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 8);
    value7 = load<U32>(word0, 0);
    savecanvas(load<U32>(value7, 228));
    value9 = copymemory(((frame + 88u) | 4u), value7, 184u);
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    clippath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 8);
    value4 = load<U32>(word0, 0);
    store<U8>(value4, 48, 1u);
    arg2 = load<F32>(value4, 16);
    arg3 = load<F32>(value4, 0);
    value12 = arg3 * 0.0f;
    value14 = load<F32>(value4, 8);
    value13 = value14 * 0.0f;
    store<F32>(value4, 16, (arg2 + (value12 + value13)));
    arg2 = arg2 * 0.0f;
    store<F32>(value4, 8, (arg2 + (value12 + (value14 * 0.5f))));
    store<F32>(value4, 0, (arg2 + (arg3 + value13)));
    arg2 = load<F32>(value4, 20);
    arg3 = load<F32>(value4, 4);
    value12 = arg3 * 0.0f;
    value14 = load<F32>(value4, 12);
    value13 = value14 * 0.0f;
    store<F32>(value4, 20, (arg2 + (value12 + value13)));
    arg2 = arg2 * 0.0f;
    store<F32>(value4, 12, (arg2 + (value12 + (value14 * 0.5f))));
    store<F32>(value4, 4, (arg2 + (arg3 + value13)));
    word0 = load<U32>(arg1, 4);
    if (load<U8>(word0, 0)) {
        word0 = load<U32>(arg1, 8);
        value4 = load<U32>(word0, 0);
        store<U8>(value4, 48, 1u);
        arg3 = load<F32>(value4, 16);
        value12 = load<F32>(value4, 0);
        value14 = value12 * 0.0f;
        arg2 = load<F32>(value4, 8);
        value13 = arg2 * 0.0f;
        store<F32>(value4, 16, (arg3 + (value14 + value13)));
        arg3 = arg3 * 0.0f;
        store<F32>(value4, 8, (arg3 + (value14 + (arg2 + arg2))));
        store<F32>(value4, 0, (arg3 + (value12 + value13)));
        arg3 = load<F32>(value4, 20);
        value12 = load<F32>(value4, 4);
        value14 = value12 * 0.0f;
        arg2 = load<F32>(value4, 12);
        value13 = arg2 * 0.0f;
        store<F32>(value4, 20, (arg3 + (value14 + value13)));
        arg3 = arg3 * 0.0f;
        store<F32>(value4, 12, (arg3 + (value14 + (arg2 + arg2))));
        store<F32>(value4, 4, (arg3 + (value12 + value13)));
    }
    word0 = load<U32>(arg1, 24);
    if (load<U8>(word0, 0)) {
        word0 = load<U32>(arg1, 8);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        rectpath(load<U32>(arg4, 228), -1.5f, -1.5f, 3.0f, 3.0f);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        store<U8>(frame, 14, 238u);
        store<U8>(frame, 34, 238u);
        store<U16>(frame, 32, 61166u);
        store<U16>(frame, 12, 61166u);
        setfillcolor(arg4, (frame + 12u));
        word0 = load<U32>(arg1, 8);
        word0 = load<U32>(word0, 0);
        fillpath(load<U32>(word0, 228));
        goto done10;
    }
    word0 = load<U32>(arg1, 36);
    value11 = U32(load<U8>(word0, 0));
    arg4 = load<U32>(arg1, 28) + (arg4 << 3);
    value21 = F64(load<F32>(arg4, 8));
    value4 = load<U32>(arg1, 40);
    value20 = 1.0;
    word0 = load<U32>(arg1, 32);
    arg2 = load<F32>(word0, 0);
    value23 = F64(cosinef(arg2));
    decimal0 = value23 - value21;
    value22 = value11 ? 1.0 : 0.2;
    if (!U32(value22 > 0.99999)) {
        decimal1 = (recordwriters543((1.0 - value22))) * 0.06;
        decimal1 = decimal1 * F64(load<F32>(value4, 0));
        value20 = -expmone(decimal1);
    }
    minimum = __builtin_wasm_min_f64(value20, 1.0);
    value24 = U32(value20 < 0.0) ? 0.0 : minimum;
    value20 = (decimal0 * value24) + value21;
    if (!U32(value24 > 0.0)) goto done14;
    if (value20 != value21) goto done14;
    value20 = nextfloat(value21, value23);
done14:;
    store<F32>(arg4, 8, F32(value20));
    value20 = 1.0;
    arg3 = value10 ? 1.2999999523162842f : 1.0f;
    value23 = F64(sinef(arg2));
    value21 = F64(load<F32>(arg4, 12));
    decimal0 = value23 - value21;
    if (!U32(value22 > 0.99999)) {
        decimal1 = (recordwriters543((1.0 - value22))) * 0.06;
        decimal1 = decimal1 * F64(load<F32>(value4, 0));
        value20 = -expmone(decimal1);
    }
    minimum2 = __builtin_wasm_min_f64(value20, 1.0);
    value22 = U32(value20 < 0.0) ? 0.0 : minimum2;
    value20 = (decimal0 * value22) + value21;
    if (!U32(value22 > 0.0)) goto done17;
    if (value20 != value21) goto done17;
    value20 = nextfloat(value21, value23);
done17:;
    arg2 = value8 ? 0.699999988079071f : arg3;
    store<F32>(arg4, 12, F32(value20));
    word0 = load<U32>(arg1, 4);
    value4 = U32(load<U8>(word0, 0));
    word0 = load<U32>(arg1, 8);
    value8 = load<U32>(word0, 0);
    store<U8>(frame, 10, 238u);
    store<U8>(frame, 26, 238u);
    store<U16>(frame, 24, 61166u);
    store<U16>(frame, 8, 61166u);
    setfillcolor(value8, (frame + 8u));
    word0 = load<U32>(arg1, 44);
    value8 = U32(load<U8>(word0, 0));
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    value20 = value4 ? 0.8999999761581421 : 4.0;
    value21 = value4 ? 0.8999999761581421 : 2.0;
    if (value8) {
        arg3 = load<F32>(arg4, 8);
        value12 = load<F32>(arg4, 12);
        word0 = load<U32>(arg1, 8);
        arg4 = load<U32>(word0, 0);
        applytransform(arg4);
        decimal1 = value21 * F64(arg3);
        arg2 = arg2 * 3.0f;
        value21 = F64(arg2);
        arg2 = arg2 + arg2;
        fillrect(load<U32>(arg4, 228), (F32((decimal1 - value21))), (F32(((value20 * F64(value12)) - value21))), arg2, arg2);
        goto done10;
    }
    arg3 = load<F32>(arg4, 8);
    value12 = load<F32>(arg4, 12);
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 0);
    applytransform(arg4);
    word0 = load<U32>(arg4, 228);
    arcpath(word0, (F32((value21 * F64(arg3)))), (F32((value20 * F64(value12)))), (arg2 * 3.0f), 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
done10:;
    arg4 = copymemory(value7, value9, 178u);
    beginpath(load<U32>(arg4, 228));
    restorecanvas(load<U32>(arg4, 228));
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 0);
    applytransform(arg4);
    arcpath(load<U32>(arg4, 228), 0.0f, 0.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 0);
    value4 = load<U32>(arg1, 20);
    store<U8>(frame, 6, U32(load<U8>(value4, 2)));
    store<U16>(frame, 4, U32(load<U16>(value4, 0)));
    setstrokecolor(arg4, (frame + 4u));
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 0);
    store<U32>(arg4, 60, 1056964608u);
    setlinewidth(load<U32>(arg4, 228), 0.5f);
    word0 = load<U32>(arg1, 8);
    arg4 = load<U32>(word0, 0);
    applytransform(arg4);
    strokepath(load<U32>(arg4, 228));
    word0 = load<U32>(arg1, 8);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    arg2 = load<F32>(arg1, 16);
    arg3 = load<F32>(arg1, 0);
    value12 = arg3 * 0.0f;
    value14 = load<F32>(arg1, 8);
    value13 = value14 * 0.0f;
    store<F32>(arg1, 16, (arg2 + (value12 + value13)));
    arg2 = arg2 * 0.0f;
    store<F32>(arg1, 8, (arg2 + (value12 + (value14 * 0.5f))));
    store<F32>(arg1, 0, (arg2 + (arg3 + value13)));
    arg2 = load<F32>(arg1, 20);
    arg3 = load<F32>(arg1, 4);
    value12 = arg3 * 0.0f;
    value14 = load<F32>(arg1, 12);
    value13 = value14 * 0.0f;
    store<F32>(arg1, 20, (arg2 + (value12 + value13)));
    arg2 = arg2 * 0.0f;
    store<F32>(arg1, 12, (arg2 + (value12 + (value14 * 0.5f))));
    store<F32>(arg1, 4, (arg2 + (arg3 + value13)));
done4:;
    store<U64>(value6, 0, load<U64>(frame, 280));
    store<U64>(value6, 16, load<U64>(frame, 296));
    store<U64>(value6, 8, load<U64>(frame, 288));
    store<U8>(value6, 48, 1u);
    clientmem::popframe(frame, 304);
}

// 原函式 1043
void paths1043(U32 arg1, U32 arg2) {
    F64 value2 = 0, decimal0;
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F32 value8 = 0, value9 = 0;
    frame = clientmem::pushframe(16);
    decimal0 = F64(U32(load<U8>(arg1, 2))) / 255.0;
    value2 = __builtin_sqrt(decimal0) * 0.8999999985098839;
    value2 = values379(((value2 * value2) * 255.0));
    if (U32(value2 < 4294967296.0) & U32(value2 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value2);
        goto done2;
    }
    word0 = 0u;
done2:;
    value5 = word0;
    value4 = load<U32>(arg2, 24);
    value6 = U32(load<U8>(arg1, 0));
    value7 = U32(load<U8>(arg1, 1));
    store<U8>(frame, 6, value5);
    word0 = frame;
    value2 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value2 = values379(((value2 * value2) * 255.0));
    if (U32(value2 < 4294967296.0) & U32(value2 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value2);
        goto done4;
    }
    word1 = 0u;
done4:;
    store<U8>(word0, 9, word1);
    word0 = frame;
    value2 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value2 = values379(((value2 * value2) * 255.0));
    if (U32(value2 < 4294967296.0) & U32(value2 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value2);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 8, word1);
    store<U8>(frame, 10, value5);
    store<U16>(frame, 4, U32(load<U16>(frame, 8)));
    setstrokecolor(value4, (frame + 4u));
    value8 = load<F32>(arg1, 4);
    store<F32>(value4, 60, value8);
    setlinewidth(load<U32>(value4, 228), value8);
    if (U32(load<U8>(value4, 56)) != 1u) {
        store<U8>(value4, 56, 1u);
        setlinejoin(load<U32>(value4, 228), 1u);
    }
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    applytransform(value4);
    strokerect(load<U32>(value4, 228), 0.0f, 0.0f, value9, value8);
    clientmem::popframe(frame, 16);
}

// 原函式 1072
U32 paths1072(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0;
    F64 time_ms;
    value2 = load<U32>(6243816u, 0);
    word0 = value2;
    if (!word0) {
        value1 = newblock(232u);
        store<U64>(value1, 60, 1065353216ull);
        store<U8>(value1, 56, 0u);
        store<U32>(value1, 52, 0u);
        store<U8>(value1, 48, 1u);
        store<U64>(value1, 24, 1065353216ull);
        store<U64>(value1, 16, 0ull);
        store<U64>(value1, 8, 4575657221408423936ull);
        store<U64>(value1, 0, 1065353216ull);
        store<U64>(value1, 104, 1065353216ull);
        store<U64>(value1, 80, 1065353216ull);
        store<U16>(value1, 76, 0u);
        store<U32>(value1, 72, 1092616192u);
        store<U64>(value1, 40, 0ull);
        store<U64>(value1, 32, 4575657221408423936ull);
        store<U16>(value1, 68, 0u);
        store<U64>(value1, 112, 4575657221408423936ull);
        store<U64>(value1, 96, 0ull);
        store<U64>(value1, 88, 4575657221408423936ull);
        store<U64>(value1, 128, 0ull);
        store<U64>(value1, 120, 0ull);
        store<U32>(value1, 184, 1148846080u);
        store<U64>(value1, 136, 18446744073709551615ull);
        store<U64>(value1, 196, 0ull);
        store<U16>(value1, 188, 256u);
        store<U8>(value1, 192, 0u);
        store<U8>(value1, 177, 0u);
        store<U64>(value1, 168, 4607182418800017408ull);
        store<U32>(value1, 160, 0u);
        store<U8>(value1, 156, 0u);
        store<U8>(value1, 148, 0u);
        store<U8>(value1, 144, 0u);
        time_ms = clockms();
        store<U64>(value1, 224, 18446744069414584321ull);
        store<U64>(value1, 216, 4294967296ull);
        store<F64>(value1, 208, time_ms);
        value2 = load<U32>(6243832u, 0);
        word0 = value2;
        value5 = load<U32>(6243828u, 0);
        value6 = value5 + 1u;
        if (word0 >= value6) {
            value4 = load<U32>(6243836u, 0);
            goto done4;
        }
        value2 = value2 ? (value2 << 1) : 16u;
        do {
            value3 = value2;
            value2 = value3 << 1;
        } while (value3 < value6);
        value2 = 0u;
        value7 = load<U32>(6243836u, 0);
        value4 = allocblock((value3 << 2));
        if (value5) {
            do {
                value9 = value2 << 2;
                value8 = value7 + value9;
                value10 = load<U32>(value8, 0);
                store<U32>(value8, 0, 0u);
                store<U32>((value4 + value9), 0u, value10);
                word0 = browserhooks2497(value8);
                ++value2;
                word0 = value2;
            } while (word0 < load<U32>(6243828u, 0));
        }
        freeblock(value7);
        store<U32>(6243836u, 0, value4);
        store<U32>(6243832u, 0, value3);
    done4:;
        store<U32>((value4 + (value5 << 2)), 0u, value1);
        store<U32>(6243828u, 0, value6);
        goto done2;
    }
    word0 = (load<U32>(6243824u, 0) + (value2 << 2)) - 4u;
    value1 = load<U32>(word0, 0);
    store<U32>(6243816u, 0, (value2 - 1u));
done2:;
    if (load<U32>(input, 228) == 4294967295u) {
        value3 = 0u;
        word0 = 0u;
        goto done9;
    }
    value3 = load<U32>(input, 220);
    word0 = load<U32>(input, 224);
done9:;
    value2 = word0;
    input = U32(U32(S32(value2) > 1) ? word0 : 1u);
    value2 = U32(U32(S32(value3) > 1) ? value3 : 1u);
    value3 = load<U32>(value1, 228);
    if (value3 != 4294967295u) {
        if (value2 == load<U32>(value1, 220)) {
            if (load<U32>(value1, 224) == input) goto done11;
        }
        resizecanvas(value3, value2, input);
        store<U32>(value1, 224, input);
        store<U32>(value1, 220, value2);
        registercanvas(value1);
        resetcanvas(value1);
        return value1;
    }
    newcanvas(value1, value2, input);
done11:;
    resetcanvas(value1);
    return value1;
}

// 原函式 1318
void paths1318(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, frame = 0, scratch6 = 0, value7 = 0, value8 = 0, word0;
    U32 framebase;
    U32 word1, word2, word3;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, decimal1;
    F64 minimum;
    F64 decimal0;
    frame = clientmem::pushframe(224);
    if (!(U32(load<U8>(6263576u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6263548u, 0, 4294967295u);
        store<U32>(6263524u, 0, 6263460u);
        store<U32>(6263448u, 0, 6263416u);
        store<U32>(6263404u, 0, 6263148u);
        store<U64>(6263540u, 0, 4ull);
        store<U64>(6263528u, 0, 137438953472ull);
        store<U64>(6263452u, 0, 274877906944ull);
        store<U64>(6263408u, 0, 274877906944ull);
        store<U8>(6263554u, 0, 0u);
        store<U16>(6263536u, 0, 0u);
        store<U16>(6263552u, 0, 0u);
        store<U8>(6263572u, 0, 0u);
        store<U8>(6263568u, 0, 0u);
        store<U8>(6263564u, 0, 0u);
        store<U8>(6263556u, 0, 0u);
        store<U32>(6263548u, 0, 0u);
        store<U64>(framebase, 0, 4739472815689170282ull);
        browserhooks395(6263404u, framebase);
        store<U8>(framebase, 13, 0u);
        browserhooks380(6263448u, (framebase + 13u));
        if (((U32(load<U8>(6263552u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6263552u, 0, 0u);
        }
        store<U32>(6263540u, 0, 4u);
        if (load<U8>(6263564u, 0)) {
            value4 = load<U32>(6263556u, 0);
            if (!value4) goto done5;
            value7 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value7 - 1u));
            if (value7 != 1u) goto done5;
            indirect371((value4 + 4u));
            freeblock(value4);
        done5:;
            store<U8>(6263564u, 0, 0u);
        }
        value4 = 1u;
        if (load<U8>(6263572u, 0)) {
            value4 = load<U32>(6263568u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6263568u, 0, 4294967295u);
            }
            store<U8>(6263572u, 0, 0u);
            value4 = 1u;
        }
        do {
            recordwriters387(6263148u);
            value8 = browserhooks421(6263404u, 2u);
            value7 = value4 + 1u;
            value9 = F32(((F64(S32(value7)) * 6.283185307179586) * 0.125));
            value10 = sinef(value9) * 35.0f;
            store<F32>(value8, 12, value10);
            value9 = cosinef(value9) * 35.0f;
            store<F32>(value8, 8, value9);
            value11 = F32(((F64(S32(value4)) * 6.283185307179586) * 0.125));
            store<F32>(value8, 4, (F32(((F64(((sinef(value11) * 35.0f) + value10))) * 0.4))));
            store<F32>(value8, 0, (F32(((F64(((cosinef(value11) * 35.0f) + value9))) * 0.4))));
            store<U8>(framebase, 15, 2u);
            browserhooks380(6263448u, (framebase + 15u));
            store<U32>(6263544u, 0, (load<U32>(6263544u, 0) | 2u));
            if (load<U8>(6263564u, 0)) {
                value4 = load<U32>(6263556u, 0);
                if (!value4) goto done10;
                value8 = load<U32>(value4, 0);
                store<U32>(value4, 0, (value8 - 1u));
                if (value8 != 1u) goto done10;
                indirect371((value4 + 4u));
                freeblock(value4);
            done10:;
                store<U8>(6263564u, 0, 0u);
            }
            if (load<U8>(6263572u, 0)) {
                value4 = load<U32>(6263568u, 0);
                if (value4 != 4294967295u) {
                    releasepathid(value4);
                    store<U32>(6263568u, 0, 4294967295u);
                }
                store<U8>(6263572u, 0, 0u);
            }
            value4 = value7;
            word0 = value4;
        } while (word0 != 9u);
        value4 = load<U32>(6263452u, 0);
        if (!value4) goto done13;
        word0 = (value4 + load<U32>(6263448u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done13;
        recordwriters387(6263148u);
        store<U8>(framebase, 14, 5u);
        browserhooks380(6263448u, (framebase + 14u));
    done13:;
        if (load<U8>(6263564u, 0)) {
            value4 = load<U32>(6263556u, 0);
            if (!value4) goto done15;
            value7 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value7 - 1u));
            if (value7 != 1u) goto done15;
            indirect371((value4 + 4u));
            freeblock(value4);
        done15:;
            store<U8>(6263564u, 0, 0u);
        }
        if (load<U8>(6263572u, 0)) {
            value4 = load<U32>(6263568u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6263568u, 0, 4294967295u);
            }
            store<U8>(6263572u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6263576u, 0, 1u);
    }
    savecanvas(load<U32>(arg1, 228));
    value4 = copymemory(((frame + 32u) | 4u), arg1, 184u);
    value16 = 1.0;
    word2 = load<U8>(arg4, 1);
    value19 = word2 ? 0.0 : 5.0;
    value17 = F64(load<F32>(arg3, 24));
    decimal0 = value19 - value17;
    word3 = load<U8>(arg3, 40);
    value18 = word3 ? 1.0 : 0.05;
    if (!U32(value18 > 0.99999)) {
        decimal1 = ((recordwriters543((1.0 - value18))) * 0.06) * F64(arg2);
        value16 = -expmone(decimal1);
    }
    minimum = __builtin_wasm_min_f64(value16, 1.0);
    value18 = U32(value16 < 0.0) ? 0.0 : minimum;
    value16 = (decimal0 * value18) + value17;
    if (!U32(value18 > 0.0)) goto done20;
    if (value16 != value17) goto done20;
    value16 = nextfloat(value17, value19);
done20:;
    value9 = F32(value16);
    store<F32>(arg3, 24, value9);
    decimal1 = F64((load<F32>(arg3, 20) + ((value9 * arg2) / 1000.0f)));
    store<F32>(arg3, 20, F32(values453(decimal1, 6.283185307179586)));
    value7 = U32(load<U8>(arg4, 3));
    scratch6 = U32(load<U8>(arg4, 2));
    word0 = frame;
    arg2 = (1.0f - (F32((F64(U32(load<U8>(arg4, 5))) / 255.0)))) * 0.06666667014360428f;
    value9 = (arg2 + (F32((F64(U32(load<U8>(arg4, 4))) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done21;
    }
    word1 = 0u;
done21:;
    arg4 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value9 = (arg2 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done23;
    }
    word1 = 0u;
done23:;
    value7 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    arg2 = (arg2 + (F32((F64(scratch6) / 255.0)))) * 255.0f;
    if (U32(arg2 < 4294967296.0f) & U32(arg2 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(arg2);
        goto done25;
    }
    word1 = 0u;
done25:;
    scratch6 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg4);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg1, (frame + 12u));
    store<U8>(frame, 10, arg4);
    store<U8>(frame, 17, value7);
    store<U8>(frame, 16, scratch6);
    store<U8>(frame, 18, arg4);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg1, (frame + 8u));
    arg2 = load<F32>(arg3, 20);
    store<U8>(arg1, 48, 1u);
    value9 = load<F32>(arg1, 20);
    value10 = load<F32>(arg1, 4);
    value11 = load<F32>(arg1, 12);
    store<F32>(arg1, 20, (value9 + ((value10 * 0.0f) + (value11 * 0.0f))));
    value12 = load<F32>(arg1, 16);
    value13 = load<F32>(arg1, 0);
    value14 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value12 + ((value13 * 0.0f) + (value14 * 0.0f))));
    value16 = F64(arg2);
    value17 = trigsine(value16);
    value15 = value9 * 0.0f;
    arg2 = F32(trigcosine(value16));
    value9 = F32(value17);
    store<F32>(arg1, 12, (value15 + ((value11 * arg2) - (value10 * value9))));
    value12 = value12 * 0.0f;
    store<F32>(arg1, 8, (value12 + ((value14 * arg2) - (value13 * value9))));
    store<F32>(arg1, 4, (value15 + ((value10 * arg2) + (value11 * value9))));
    store<F32>(arg1, 0, (value12 + ((value13 * arg2) + (value14 * value9))));
    arg4 = owners382(6263148u);
    if (load<U32>(arg4, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(arg4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6263536u, 0)));
    }
    store<U8>(arg3, 40, 0u);
    arg1 = copymemory(arg1, value4, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 1550
void paths1550(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0, word1, word2;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 real0, real1;
    F64 value26 = 0, value27 = 0;
    F64 time_ms;
    F64 minimum;
    frame = clientmem::pushframe(272);
    if (load<U8>(arg2, 28)) {
        value3 = load<U32>(arg1, 0);
        value11 = load<F32>(value3, 12);
        value14 = value11 + (load<F32>(value3, 20) - value11);
        real1 = load<F32>(arg2, 20);
        value12 = load<F32>(arg2, 12);
        value10 = real1 + value12;
        value12 = U32(value11 > value12) ? value11 : value12;
        value14 = (U32(value10 > value14) ? value14 : value10) - value12;
        real0 = value14;
        if (real0 <= 0.0f) goto done2;
        value10 = load<F32>(value3, 16);
        value15 = value10 + (load<F32>(value3, 24) - value10);
        real1 = load<F32>(arg2, 24);
        value13 = load<F32>(arg2, 16);
        value8 = real1 + value13;
        value13 = U32(value10 > value13) ? value10 : value13;
        value15 = (U32(value8 > value15) ? value15 : value8) - value13;
        real0 = value15;
        if (real0 <= 0.0f) goto done2;
        word1 = load<U32>(arg1, 4);
        word1 = load<U32>(word1, 0);
        value8 = load<F32>(word1, 232);
        value21 = value15 * value8;
        value22 = value14 * value8;
        value10 = (value13 - value10) * value8;
        real0 = (value12 - value11) * value8;
        goto done3;
    }
    value3 = load<U32>(arg1, 12);
    value15 = load<F32>(value3, 12);
    value14 = load<F32>(value3, 8);
    value13 = load<F32>(value3, 4);
    value12 = load<F32>(value3, 0);
    value3 = load<U32>(arg1, 8);
    value21 = load<F32>(value3, 12);
    value22 = load<F32>(value3, 8);
    value10 = load<F32>(value3, 4);
    real0 = load<F32>(value3, 0);
done3:;
    value11 = real0;
    word1 = load<U32>(arg1, 16);
    value3 = load<U32>(word1, 0);
    store<U64>(frame, 264, (load<U64>((value3 + 16u), 0u)));
    store<U64>(frame, 256, load<U64>(value3, 8));
    store<U64>(frame, 248, load<U64>(value3, 0));
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 4);
    store<U8>(value3, 48, 1u);
    value16 = load<F32>(value3, 16);
    value23 = value16 * 0.0f;
    value17 = load<F32>(value3, 0);
    value18 = load<F32>(value3, 8);
    store<F32>(value3, 0, (value23 + (value17 + (value18 * 0.0f))));
    value24 = load<F32>(value3, 20);
    value25 = value24 * 0.0f;
    value19 = load<F32>(value3, 4);
    value20 = load<F32>(value3, 12);
    store<F32>(value3, 4, (value25 + (value19 + (value20 * 0.0f))));
    store<F32>(value3, 8, (value23 + (value18 + (value17 * 0.0f))));
    store<F32>(value3, 12, (value25 + (value20 + (value19 * 0.0f))));
    store<F32>(value3, 16, (value16 + ((value17 * value8) + (value9 * value18))));
    store<F32>(value3, 20, (value24 + ((value19 * value8) + (value9 * value20))));
    value8 = load<F32>(arg2, 8);
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 0);
    store<U8>(arg2, 48, 1u);
    value16 = load<F32>(arg2, 16);
    value17 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + ((value17 * 0.0f) + (value18 * 0.0f))));
    value9 = load<F32>(arg2, 20);
    value19 = load<F32>(arg2, 4);
    value20 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value9 + ((value19 * 0.0f) + (value20 * 0.0f))));
    value26 = F64(value8);
    value27 = trigsine(value26);
    value23 = value9 * 0.0f;
    value8 = F32(trigcosine(value26));
    value9 = F32(value27);
    store<F32>(arg2, 12, (value23 + ((value20 * value8) - (value19 * value9))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + ((value18 * value8) - (value17 * value9))));
    store<F32>(arg2, 4, (value23 + ((value19 * value8) + (value20 * value9))));
    store<F32>(arg2, 0, (value16 + ((value17 * value8) + (value18 * value9))));
    word0 = load<U32>(arg1, 16);
    arg2 = load<U32>(word0, 0);
    value7 = load<U8>(arg2, 177);
    word0 = value7;
    word1 = load<U32>(arg1, 20);
    value4 = load<U8>(word1, 20);
    if (word0 != value4) {
        store<U8>(arg2, 177, value4);
        setcomposite(load<U32>(arg2, 228), value4);
        word0 = load<U32>(arg1, 16);
        arg2 = load<U32>(word0, 0);
    }
    if (load<U8>(arg2, 219)) {
        store<U64>(frame, 56, 0ull);
        store<U64>(frame, 48, 4575657221408423936ull);
        arg2 = 0u;
        store<U16>(frame, 84, 0u);
        store<U64>(frame, 128, 4575657221408423936ull);
        store<U64>(frame, 112, 0ull);
        store<U64>(frame, 104, 4575657221408423936ull);
        store<U64>(frame, 76, 1065353216ull);
        store<U8>(frame, 72, 0u);
        store<U32>(frame, 68, 0u);
        store<U8>(frame, 64, 1u);
        store<U64>(frame, 40, 1065353216ull);
        store<U64>(frame, 32, 0ull);
        store<U64>(frame, 24, 4575657221408423936ull);
        store<U64>(frame, 16, 1065353216ull);
        store<U64>(frame, 120, 1065353216ull);
        store<U64>(frame, 96, 1065353216ull);
        store<U16>(frame, 92, 0u);
        store<U32>(frame, 88, 1092616192u);
        store<U64>(frame, 144, 0ull);
        store<U64>(frame, 136, 0ull);
        store<U16>(frame, 204, 256u);
        store<U8>(frame, 172, 0u);
        store<U32>(frame, 200, 3212836864u);
        store<U64>(frame, 152, 18446744073709551615ull);
        store<U64>(frame, 212, 0ull);
        store<U8>(frame, 208, 0u);
        store<U8>(frame, 193, 0u);
        store<U64>(frame, 184, 4607182418800017408ull);
        store<U32>(frame, 176, 0u);
        store<U8>(frame, 164, 0u);
        store<U8>(frame, 160, 0u);
        time_ms = clockms();
        store<U64>(frame, 240, 18446744069414584321ull);
        store<U64>(frame, 232, 4294967296ull);
        store<F64>(frame, 224, time_ms);
        word0 = load<U32>(arg1, 4);
        value4 = load<U32>(word0, 0);
        if (load<U32>(value4, 228) != 4294967295u) {
            value6 = load<U32>(value4, 224);
            arg2 = load<U32>(value4, 220);
        }
        value5 = frame + 16u;
        newcanvas(value5, U32(U32(S32(arg2) > 1) ? arg2 : 1u), U32(U32(S32(value6) > 1) ? value6 : 1u));
        resetcanvas(value5);
        word0 = load<U32>(arg1, 4);
        value4 = load<U32>(word0, 0);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 16u));
            word0 = load<U32>(frame, 244);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 193)) != 2u) {
            store<U8>(frame, 193, 2u);
            setcomposite(load<U32>(frame, 244), 2u);
        }
        word0 = frame;
        word1 = load<U32>(arg1, 16);
        value4 = load<U32>(word1, 0);
        value5 = load<U8>(value4, 219);
        value26 = F64(value5) / 255.0;
        if (value26 != 1.0) {
            value26 = value26 * load<F64>(frame, 184);
            minimum = __builtin_wasm_min_f64(value26, 1.0);
            value26 = U32(value26 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 184, value26);
            setopacity(load<U32>(frame, 244), F32(value26));
            word1 = load<U32>(arg1, 16);
            value4 = load<U32>(word1, 0);
            word1 = load<U8>(value4, 219);
            goto done14;
        }
        word1 = value5;
    done14:;
        value5 = word1 & 255u;
        if (value5) {
            value8 = F32((255.0 / F64(value5)));
            value9 = value8 * F32(U32(load<U8>(value4, 217)));
            value9 = U32(value9 < 255.0f) ? value9 : 255.0f;
            if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value9);
                goto done16;
            }
            word1 = 0u;
        done16:;
            word1 = word1 << 8;
            value9 = value8 * F32(U32(load<U8>(value4, 218)));
            value9 = U32(value9 < 255.0f) ? value9 : 255.0f;
            if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value9);
                goto done18;
            }
            word2 = 0u;
        done18:;
            value5 = word1 | (word2 << 16);
            value8 = value8 * F32(U32(load<U8>(value4, 216)));
            value8 = U32(value8 < 255.0f) ? value8 : 255.0f;
            real1 = value8;
            if (U32(real1 < 4294967296.0f) & U32(value8 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value8);
                goto done20;
            }
            word1 = 0u;
        done20:;
            word1 = word1 | value5;
            goto done15;
        }
        word1 = 0u;
    done15:;
        value4 = word1;
        value5 = word1 >> 16;
        store<U8>(word0, 6, value5);
        store<U16>(frame, 8, value4);
        store<U16>(frame, 4, value4);
        store<U8>(frame, 10, value5);
        value5 = frame + 16u;
        setfillcolor(value5, (frame + 4u));
        applytransform(value5);
        fillrect(load<U32>(frame, 244), 0.0f, 0.0f, F32(S32(arg2)), F32(S32(value6)));
        if (load<U32>(frame, 244) == 4294967295u) goto done7;
        word0 = load<U32>(arg1, 16);
        arg2 = load<U32>(word0, 0);
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        drawcanvasregion(word0, load<U32>(frame, 244), value11, value10, value22, value21, value12, value13, value14, value15);
        store<F64>(frame, 224, clockms());
        value5 = load<U32>(frame, 244);
        if (value5 == 4294967295u) goto done7;
        value4 = load<U32>(frame, 216);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 212));
            goto done9;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 16u)) goto done9;
        arg2 = load<U32>(frame, 212);
        store<U32>(clientmem::activehead, 0, arg2);
        goto done8;
    }
    word0 = load<U32>(arg1, 4);
    value4 = load<U32>(word0, 0);
    if (load<U32>(value4, 228) == 4294967295u) goto done6;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), value11, value10, value22, value21, value12, value13, value14, value15);
    store<F64>(value4, 208, clockms());
    goto done6;
done9:;
    arg2 = load<U32>(frame, 212);
done8:;
    if (arg2) {
        store<U32>(arg2, 200, value4);
    }
    store<U64>(frame, 212, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 244, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done7:;
    if (load<U32>(frame, 212)) goto done24;
    if (load<U32>(frame, 216)) goto done24;
    if (load<U32>(clientmem::activehead, 0) != (frame + 16u)) goto done6;
done24:;
    abortapp();
    __builtin_trap();
done6:;
    word1 = load<U32>(arg1, 16);
    arg1 = load<U32>(word1, 0);
    if (value7 != U32(load<U8>(arg1, 177))) {
        store<U8>(arg1, 177, value7);
        setcomposite(load<U32>(arg1, 228), value7);
    }
    store<U64>(value3, 0, load<U64>(frame, 248));
    store<U64>(value3, 16, load<U64>(frame, 264));
    store<U64>(value3, 8, load<U64>(frame, 256));
    store<U8>(value3, 48, 1u);
done2:;
    clientmem::popframe(frame, 272);
}

// 原函式 1596
U32 paths1596(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10) {
    U32 frame = 0, value11 = 0, value12 = 0, word0, word1, word2;
    U32 word5;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, real0, real1;
    F32 real2, real3, real5, real4;
    F64 value29 = 0, value30 = 0, value31 = 0, value32 = 0, decimal2, decimal3;
    F64 minimum;
    frame = clientmem::pushframe(352);
    value12 = load<U32>(arg6, 4);
    if (value12) {
        do {
            browserhooks562((frame + 72u), arg6, value11);
            value19 = load<F32>(frame, 72);
            value13 = U32(value13 < value19) ? value19 : value13;
            value14 = value14 + load<F32>(frame, 76);
            ++value11;
            word0 = value11;
        } while (word0 != value12);
    }
    if (!(U32(load<U8>(6562036u, 0)) & 1u)) {
        word0 = frame + 320u;
        if (U32(load<U8>(6562096u, 0)) & 1u) {
            word1 = load<U32>(6562092u, 0);
            goto done5;
        }
        value11 = localization399(55834944392ull);
        store<U8>(6562096u, 0, 1u);
        store<U32>(6562092u, 0, value11);
        word1 = value11;
    done5:;
        formatlabel(word0, word1, 0ull, 1u);
        store<U8>(frame, 30, 255u);
        store<U8>(frame, 26, 0u);
        store<U8>(frame, 314, 255u);
        store<U16>(frame, 304, 0u);
        store<U8>(frame, 306, 0u);
        store<U16>(frame, 312, 65535u);
        store<U16>(frame, 28, 65535u);
        store<U16>(frame, 24, 0u);
        word1 = load<U32>(frame, 320);
        word2 = load<U32>(frame, 324);
        word0 = browserhooks402(6561988u, word1, word2, 14.0f, (frame + 28u), 0.11999999731779099f, (frame + 24u));
        store<U8>(6562036u, 0, 1u);
    }
    if (!(U32(load<U8>(6562088u, 0)) & 1u)) {
        word0 = frame + 296u;
        if (U32(load<U8>(6562104u, 0)) & 1u) {
            word1 = load<U32>(6562100u, 0);
            goto done8;
        }
        value11 = localization399(55834969958ull);
        store<U8>(6562104u, 0, 1u);
        store<U32>(6562100u, 0, value11);
        word1 = value11;
    done8:;
        formatlabel(word0, word1, 0ull, 1u);
        store<U8>(frame, 22, 255u);
        store<U8>(frame, 18, 0u);
        store<U8>(frame, 290, 255u);
        store<U16>(frame, 280, 0u);
        store<U8>(frame, 282, 0u);
        store<U16>(frame, 288, 65535u);
        store<U16>(frame, 20, 65535u);
        store<U16>(frame, 16, 0u);
        word1 = load<U32>(frame, 296);
        word2 = load<U32>(frame, 300);
        word0 = browserhooks402(6562040u, word1, word2, 14.0f, (frame + 20u), 0.11999999731779099f, (frame + 16u));
        store<U8>(6562088u, 0, 1u);
    }
    value15 = paths389(6561988u);
    value17 = load<F32>(6562028u, 0);
    value18 = load<F32>(6562032u, 0);
    value21 = paths389(6562040u);
    value25 = load<F32>(6562080u, 0);
    value20 = load<F32>(6562084u, 0);
    store<U32>(frame, 276, 1103101952u);
    value19 = value14 + 10.0f;
    store<F32>(frame, 268, value19);
    value16 = F32((F64(S32(arg5)) * 0.1));
    real0 = value15;
    value15 = value18 * value17;
    value15 = value15 + value15;
    real1 = value15;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done10;
    }
    word1 = 2147483648u;
done10:;
    value15 = real0 + (F32(S32((word1 << 1))));
    word0 = frame;
    real1 = value21;
    value17 = value20 * value25;
    value17 = value17 + value17;
    real2 = value17;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value17);
        goto done12;
    }
    word2 = 2147483648u;
done12:;
    value17 = real1 + (F32(S32((word2 << 1))));
    value15 = (U32(value15 < value17) ? value17 : value15) + 10.0f;
    store<F32>(word0, 272, value15);
    value17 = value13 - value15;
    store<F32>(frame, 264, value17);
    savecanvas(load<U32>(arg2, 228));
    arg5 = copymemory(((frame + 72u) | 4u), arg2, 184u);
    value22 = load<F32>(arg2, 20);
    value23 = load<F32>(arg2, 4);
    value26 = value23 * 0.0f;
    value18 = load<F32>(arg2, 12);
    value21 = value22 + (value26 + (value18 * value16));
    store<F32>(arg2, 20, value21);
    value24 = load<F32>(arg2, 16);
    value27 = load<F32>(arg2, 0);
    value28 = value27 * 0.0f;
    value25 = load<F32>(arg2, 8);
    value20 = value24 + (value28 + (value25 * value16));
    store<F32>(arg2, 16, value20);
    value16 = value22 * 0.0f;
    value22 = value16 + (value26 + value18);
    store<F32>(arg2, 12, value22);
    value24 = value24 * 0.0f;
    value26 = value24 + (value28 + value25);
    store<F32>(arg2, 8, value26);
    value16 = value16 + (value23 + (value18 * 0.0f));
    store<F32>(arg2, 4, value16);
    value18 = value24 + (value27 + (value25 * 0.0f));
    store<F32>(arg2, 0, value18);
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 16));
    store<U64>(frame, 56, load<U64>(arg2, 8));
    store<U64>(frame, 48, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value25 = F32(S32(arg4));
    value23 = (value25 - value13) * 0.5f;
    value24 = value22 * 0.0f;
    store<F32>(arg2, 20, (value21 + ((value16 * value23) + value24)));
    real2 = value18 * value23;
    value23 = value26 * 0.0f;
    store<F32>(arg2, 16, (value20 + (real2 + value23)));
    value21 = value21 * 0.0f;
    store<F32>(arg2, 12, (value21 + ((value16 * 0.0f) + value22)));
    value20 = value20 * 0.0f;
    store<F32>(arg2, 8, (value20 + ((value18 * 0.0f) + value26)));
    store<F32>(arg2, 4, (value21 + (value16 + value24)));
    store<F32>(arg2, 0, (value20 + (value18 + value23)));
    real1 = value13;
    value13 = value14 + 39.0f;
    arg4 = arg10 & 255u;
    value21 = arg7 ? value13 : (arg4 ? value13 : value14);
    recordwriters2490(arg2, real1, value21, arg6);
    if (!arg4) goto done14;
    value31 = F64((__builtin_wasm_min_f32((F32(((F64((arg9 & 255u))) / 100.0))), 1.0f)));
    value29 = F64(load<F32>(arg1, 1272));
    value30 = expmone((F64(arg3) * -0.013388613078852581));
    minimum = __builtin_wasm_min_f64((-value30), 1.0);
    value32 = U32(value30 > 0.0) ? 0.0 : minimum;
    value30 = ((value31 - value29) * value32) + value29;
    if (!U32(value32 > 0.0)) goto done15;
    if (value29 != value30) goto done15;
    value30 = nextfloat(value29, value31);
done15:;
    store<F32>(arg1, 1272, F32(value30));
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arg3 = value19 + 12.0f;
    movepath(load<U32>(arg2, 228), 10.0f, arg3);
    applytransform(arg2);
    value13 = value17 + -20.0f;
    linepath(load<U32>(arg2, 228), value13, arg3);
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 42, 0u);
    store<U16>(frame, 40, 0u);
    store<U16>(frame, 12, 0u);
    setstrokecolor(arg2, (frame + 12u));
    store<U32>(arg2, 60, 1101004800u);
    setlinewidth(load<U32>(arg2, 228), 20.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (!U32(F64(load<F32>(arg1, 1272)) > 0.0001)) goto done14;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 10.0f, arg3);
    value14 = load<F32>(arg1, 1272);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), ((value14 * (value13 + -10.0f)) + 10.0f), arg3);
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 34, 255u);
    store<U16>(frame, 32, 65535u);
    store<U16>(frame, 8, 65535u);
    setstrokecolor(arg2, (frame + 8u));
    value29 = F64(load<F32>(arg1, 1272)) * 30.0;
    decimal2 = __builtin_wasm_min_f64(value29, 1.0) * 14.0;
    arg3 = F32((U32(value29 < 0.0) ? 0.0 : decimal2));
    store<F32>(arg2, 60, arg3);
    setlinewidth(load<U32>(arg2, 228), arg3);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
done14:;
    if (!arg7) goto done17;
    arg4 = arg7 == 2u;
    arg6 = arg4 ? 4294967259u : 119u;
    store<U8>(frame, 6, arg6);
    store<U8>(frame, 329, (arg4 ? 159u : 119u));
    store<U8>(frame, 328, (arg4 ? 90u : 119u));
    store<U8>(frame, 330, arg6);
    store<U16>(frame, 4, U32(load<U16>(frame, 328)));
    owners470(arg2, (arg1 + 8u), (frame + 4u), 3.0f, 3.0f, value17, value19, value15, 24.0f, arg4, 0u);
    value11 = 6561988u;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 8);
    arg4 = reinterpret_cast<U32(*)(U32)>(word1)(arg1);
    if (textlength(arg4) == 8u) {
        word2 = comparebytes(394306u, arg4, 8u);
        value11 = word2 ? 6561988u : 6562040u;
    }
    value20 = paths389(value11);
    value22 = load<F32>(value11, 40);
    arg3 = load<F32>(value11, 44);
    store<U64>(frame, 344, load<U64>(arg2, 16));
    store<U64>(frame, 336, load<U64>(arg2, 8));
    store<U64>(frame, 328, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value26 = load<F32>(arg2, 16);
    value16 = value26 * 0.0f;
    value13 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value16 + (value13 + (value14 * 0.0f))));
    store<F32>(arg2, 8, (value16 + (value14 + (value13 * 0.0f))));
    value23 = load<F32>(arg2, 20);
    value24 = value23 * 0.0f;
    value16 = load<F32>(arg2, 4);
    value18 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value24 + (value16 + (value18 * 0.0f))));
    store<F32>(arg2, 12, (value24 + (value18 + (value16 * 0.0f))));
    real0 = value14;
    value14 = F32(((F64((value19 + 12.0f))) + ((F64((F32((F64(arg3) * -1.4))))) * 0.5)));
    value19 = real0 * value14;
    word0 = arg2;
    real1 = value26;
    real2 = value13;
    decimal3 = F64((value17 + (value15 * 0.5f)));
    real4 = value20;
    arg3 = arg3 * value22;
    arg3 = arg3 + arg3;
    real5 = arg3;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(arg3);
        goto done19;
    }
    word5 = 2147483648u;
done19:;
    arg3 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * arg3) + value19)));
    store<F32>(arg2, 20, (value23 + ((value16 * arg3) + (value18 * value14))));
    paths401(value11, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 344));
    store<U64>(arg2, 8, load<U64>(frame, 336));
    store<U64>(arg2, 0, load<U64>(frame, 328));
    store<U8>(arg2, 48, 1u);
    if (arg7 != 2u) goto done17;
    paths763(arg2, (frame + 264u));
done17:;
    store<U64>(arg2, 0, load<U64>(frame, 48));
    store<U64>(arg2, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(arg2, 8, load<U64>(frame, 56));
    store<U8>(arg2, 48, 1u);
    if (arg8) {
        store<U64>(frame, 344, load<U64>(arg2, 16));
        store<U64>(frame, 336, load<U64>(arg2, 8));
        store<U64>(frame, 328, load<U64>(arg2, 0));
        value13 = 0.0f;
        value14 = 0.0f;
        arg4 = load<U32>(arg8, 4);
        if (arg4) {
            value11 = 0u;
            do {
                browserhooks562((frame + 48u), arg8, value11);
                arg3 = load<F32>(frame, 48);
                value13 = U32(arg3 > value13) ? arg3 : value13;
                value14 = value14 + load<F32>(frame, 52);
                ++value11;
                word0 = value11;
            } while (word0 != arg4);
        }
        store<U8>(arg2, 48, 1u);
        value16 = load<F32>(arg2, 20);
        value18 = value16 * 0.0f;
        arg3 = load<F32>(arg2, 4);
        value19 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value18 + ((arg3 * 0.0f) + value19)));
        value20 = load<F32>(arg2, 16);
        value22 = value20 * 0.0f;
        value15 = load<F32>(arg2, 0);
        value17 = load<F32>(arg2, 8);
        store<F32>(arg2, 8, (value22 + ((value15 * 0.0f) + value17)));
        store<F32>(arg2, 4, (value18 + (arg3 + (value19 * 0.0f))));
        real2 = arg3;
        arg3 = (value25 - value13) * 0.5f;
        real3 = value19;
        value19 = value21 + 20.0f;
        store<F32>(arg2, 20, (value16 + ((real2 * arg3) + (real3 * value19))));
        store<F32>(arg2, 16, (value20 + ((value15 * arg3) + (value19 * value17))));
        store<F32>(arg2, 0, (value22 + (value15 + (value17 * 0.0f))));
        recordwriters2490(arg2, value13, value14, arg8);
        store<U64>(arg2, 16, load<U64>(frame, 344));
        store<U64>(arg2, 8, load<U64>(frame, 336));
        store<U64>(arg2, 0, load<U64>(frame, 328));
    }
    word0 = 0u;
    if (arg7 != 2u) goto done24;
    word0 = 0u;
    word1 = load<U32>(arg1, 456);
    if (word1 != load<U32>(5438104u, 0)) goto done24;
    word0 = 1u;
    if (load<U8>(arg1, 448)) goto done24;
    word0 = load<U32>(arg1, 520) != 0u;
done24:;
    arg1 = word0;
    arg2 = copymemory(arg2, arg5, 178u);
    beginpath(load<U32>(arg2, 228));
    restorecanvas(load<U32>(arg2, 228));
    clientmem::popframe(frame, 352);
    return arg1;
}

// 原函式 1600
void paths1600(U32 arg1, F32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    F32 value5 = 0;
    frame = clientmem::pushframe(16);
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    store<U8>(frame, 14, U32(load<U8>(arg3, 2)));
    store<U16>(frame, 12, U32(load<U16>(arg3, 0)));
    setstrokecolor(value4, (frame + 12u));
    word0 = load<U32>(arg1, 0);
    value4 = load<U32>(word0, 0);
    store<U8>(frame, 10, U32(load<U8>(arg3, 2)));
    store<U16>(frame, 8, U32(load<U16>(arg3, 0)));
    setfillcolor(value4, (frame + 8u));
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    movepath(load<U32>(arg3, 228), arg2, 0.0f);
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    linepath(load<U32>(arg3, 228), (arg2 * 0.4999999701976776f), (arg2 * 0.866025447845459f));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    linepath(load<U32>(arg3, 228), (arg2 * -0.5000000596046448f), (arg2 * 0.8660253882408142f));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    linepath(load<U32>(arg3, 228), (-arg2), (arg2 * -8.742277657347586e-08f));
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    value5 = arg2 * -0.866025447845459f;
    linepath(load<U32>(arg3, 228), (arg2 * -0.49999991059303284f), value5);
    word0 = load<U32>(arg1, 0);
    arg3 = load<U32>(word0, 0);
    applytransform(arg3);
    linepath(load<U32>(arg3, 228), (arg2 * 0.49999991059303284f), value5);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    closepath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    fillpath(load<U32>(arg1, 228));
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
    clientmem::popframe(frame, 16);
}

// 原函式 1607
void drawanthead(U32 arg1, F32 arg2, F32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 word0, word1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0;
    F64 value17 = 0, value18 = 0, decimal0, decimal1;
    F64 minimum;
    frame = clientmem::pushframe(16);
    value5 = load<U32>(arg1, 4);
    word0 = load<U32>(arg1, 0);
    value3 = load<U32>(word0, 0);
    store<U8>(value3, 48, 1u);
    value11 = load<F32>(value3, 16);
    value9 = load<F32>(value3, 0);
    value12 = load<F32>(value3, 8);
    value13 = value12 * 0.0f;
    store<F32>(value3, 16, (value11 + ((value9 * arg2) + value13)));
    value14 = load<F32>(value3, 20);
    value15 = value14 * 0.0f;
    value10 = load<F32>(value3, 4);
    value16 = load<F32>(value3, 12);
    store<F32>(value3, 12, (value15 + ((value10 * 0.0f) + value16)));
    value11 = value11 * 0.0f;
    store<F32>(value3, 8, (value11 + (value12 + (value9 * 0.0f))));
    store<F32>(value3, 0, (value11 + (value9 + value13)));
    value9 = value16 * 0.0f;
    store<F32>(value3, 20, (value14 + ((value10 * arg2) + value9)));
    store<F32>(value3, 4, (value15 + (value10 + value9)));
    value7 = load<U16>(value5, 4);
    if ((value7 & 255u) != 82u) {
        value3 = load<U32>(arg1, 8);
        decimal0 = F64(U32(load<U8>(value3, 2))) / 255.0;
        value18 = __builtin_sqrt(decimal0) * 0.8999999985098839;
        value18 = values379(((value18 * value18) * 255.0));
        if (U32(value18 < 4294967296.0) & U32(value18 >= 0.0)) {
            word0 = __builtin_wasm_trunc_u_i32_f64(value18);
            goto done3;
        }
        word0 = 0u;
    done3:;
        value6 = word0;
        value18 = load<F64>(value5, 16);
        value9 = load<F32>(value5, 8);
        word0 = load<U32>(arg1, 0);
        value5 = load<U32>(word0, 0);
        value8 = U32(load<U8>(value3, 0));
        value3 = U32(load<U8>(value3, 1));
        store<U8>(frame, 6, value6);
        word0 = frame;
        value17 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
        value17 = values379(((value17 * value17) * 255.0));
        if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value17);
            goto done5;
        }
        word1 = 0u;
    done5:;
        store<U8>(word0, 9, word1);
        word0 = frame;
        value17 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
        value17 = values379(((value17 * value17) * 255.0));
        if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value17);
            goto done7;
        }
        word1 = 0u;
    done7:;
        store<U8>(word0, 8, word1);
        store<U8>(frame, 10, value6);
        store<U16>(frame, 4, U32(load<U16>(frame, 8)));
        setstrokecolor(value5, (frame + 4u));
        value17 = trigcosine((value18 * 0.03));
        decimal1 = F64((F32((((trigcosine((value18 * 0.01))) * -0.5) + 0.5))));
        minimum = __builtin_wasm_min_f64(F64(value9), 1.0);
        value18 = U32(value9 < 0.0f) ? 0.0 : minimum;
        value10 = F32(((decimal1 * (1.0 - value18)) + (value18 * (F64((F32(((value17 * -0.5) + 0.5))))))));
        value9 = 10.0f - value10;
        value10 = 5.0f - value10;
        value11 = arg3 * 22.0f;
        if (((value7 - 45u) & 255u) >= 4u) {
            word0 = load<U32>(arg1, 0);
            word0 = load<U32>(word0, 0);
            beginpath(load<U32>(word0, 228));
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            movepath(load<U32>(value3, 228), 0.0f, (arg3 * -7.0f));
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            value12 = arg3 * 11.0f;
            quadraticpath(load<U32>(value3, 228), value12, ((-value9) * arg3), value11, ((-value10) * arg3));
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            strokepath(load<U32>(value3, 228));
            word0 = load<U32>(arg1, 0);
            word0 = load<U32>(word0, 0);
            beginpath(load<U32>(word0, 228));
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            movepath(load<U32>(value3, 228), 0.0f, (arg3 * 7.0f));
            word0 = load<U32>(arg1, 0);
            value3 = load<U32>(word0, 0);
            applytransform(value3);
            quadraticpath(load<U32>(value3, 228), value12, (value9 * arg3), value11, (value10 * arg3));
            goto done9;
        }
        word0 = load<U32>(arg1, 0);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        movepath(load<U32>(value3, 228), 0.0f, (arg3 * -7.0f));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        value12 = arg3 * 15.0f;
        linepath(load<U32>(value3, 228), value12, ((-value9) * arg3));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        linepath(load<U32>(value3, 228), value11, ((-value10) * arg3));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        strokepath(load<U32>(value3, 228));
        word0 = load<U32>(arg1, 0);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        movepath(load<U32>(value3, 228), 0.0f, (arg3 * 7.0f));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        linepath(load<U32>(value3, 228), value12, (value9 * arg3));
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        linepath(load<U32>(value3, 228), value11, (value10 * arg3));
    done9:;
        word0 = load<U32>(arg1, 0);
        value3 = load<U32>(word0, 0);
        applytransform(value3);
        strokepath(load<U32>(value3, 228));
    }
    drawantsegment(load<U32>(arg1, 12), 0.0f, (arg3 * 14.0f));
    word0 = load<U32>(arg1, 0);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value12 = load<F32>(arg1, 16);
    arg3 = load<F32>(arg1, 8);
    value9 = load<F32>(arg1, 0);
    store<F32>(arg1, 16, (value12 + ((arg3 * -0.0f) - (value9 * arg2))));
    value13 = load<F32>(arg1, 20);
    value14 = value13 * 0.0f;
    value10 = load<F32>(arg1, 4);
    value11 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value14 + ((value10 * 0.0f) + value11)));
    value12 = value12 * 0.0f;
    store<F32>(arg1, 8, (value12 + (arg3 + (value9 * 0.0f))));
    store<F32>(arg1, 0, (value12 + (value9 + (arg3 * 0.0f))));
    store<F32>(arg1, 20, (value13 + ((value11 * -0.0f) - (value10 * arg2))));
    store<F32>(arg1, 4, (value14 + (value10 + (value11 * 0.0f))));
    clientmem::popframe(frame, 16);
}

// 原函式 1704
void paths1704(U32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    F32 value5 = 0, value6 = 0, real1;
    F64 value7 = 0, value8 = 0, value9 = 0, value10 = 0, decimal0, decimal2;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    value2 = load<U32>(arg1, 4);
    value5 = load<F32>(value2, 120);
    value7 = load<F64>(value2, 0);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    applytransform(value2);
    decimal0 = (values453(((value7 * 0.004) * 0.9571978732611047), 6.283185307179586)) + 0.45531042388792997;
    value7 = trigsine(decimal0);
    value5 = value5 + 0.0f;
    value6 = sinef(value5);
    value5 = cosinef(value5);
    real1 = value5;
    decimal2 = value7;
    value5 = arg2 / 25.0f;
    value7 = F64((value5 + value5));
    value9 = F64(arg2);
    arg2 = F32(((decimal2 * value7) + value9));
    movepath(load<U32>(value2, 228), (real1 * arg2), (value6 * arg2));
    value2 = 1u;
    do {
        value4 = load<U32>(arg1, 4);
        arg2 = load<F32>(value4, 120);
        value8 = load<F64>(value4, 0);
        word0 = load<U32>(arg1, 0);
        value4 = load<U32>(word0, 0);
        applytransform(value4);
        word0 = (((value2 * 380141568u) | ((value2 * 3432918353u) >> 17)) * 461845907u) ^ 1111638594u;
        value3 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
        value3 = ((value3 ^ (value3 >> 16)) ^ 4u) * 2246822507u;
        value3 = ((value3 >> 13) ^ value3) * 3266489909u;
        value10 = F64(((value3 >> 16) ^ value3));
        decimal0 = values453(value10, 6.283185307179586);
        decimal0 = decimal0 + (values453((((value10 / 4294967295.0) + 0.7) * (value8 * 0.004)), 6.283185307179586));
        value8 = trigsine(decimal0);
        arg2 = F32((((F64(value2) * 6.283185307179586) / 13.0) + F64(arg2)));
        value5 = sinef(arg2);
        arg2 = cosinef(arg2);
        real1 = arg2;
        arg2 = F32(((value7 * value8) + value9));
        linepath(load<U32>(value4, 228), (real1 * arg2), (value5 * arg2));
        ++value2;
        word0 = value2;
    } while (word0 != 13u);
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    closepath(load<U32>(word0, 228));
}

// 原函式 1954
void paths1954(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word2;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, real0, real1;
    F32 real2;
    F64 value28 = 0, value29 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(512);
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 16));
    store<U64>(frame, 56, load<U64>(arg2, 8));
    store<U64>(frame, 48, load<U64>(arg2, 0));
    value12 = load<F32>(arg1, 428);
    value6 = 1u;
    store<U8>(arg2, 48, 1u);
    value14 = load<F32>(arg2, 20);
    value15 = load<F32>(arg2, 4);
    value13 = value15 * 0.0f;
    value16 = load<F32>(arg2, 12);
    value19 = value16 * 0.0f;
    value17 = value14 + (value13 + value19);
    value14 = value14 * 0.0f;
    value15 = value14 + ((value15 * value12) + value19);
    value19 = value15 * 0.0f;
    value13 = value14 + (value13 + (value12 * value16));
    value14 = value13 * 0.0f;
    value16 = value17 + (value19 + value14);
    value17 = value17 * 0.0f;
    value14 = value17 + ((value15 * 0.001953125f) + value14);
    value15 = value17 + (value19 + (value13 * 0.001953125f));
    store<F32>(arg2, 20, (value16 + ((value14 * -256.0f) + (value15 * -256.0f))));
    value13 = load<F32>(arg2, 16);
    value19 = load<F32>(arg2, 0);
    value17 = value19 * 0.0f;
    value18 = load<F32>(arg2, 8);
    value20 = value18 * 0.0f;
    value21 = value13 + (value17 + value20);
    value13 = value13 * 0.0f;
    value19 = value13 + ((value19 * value12) + value20);
    value20 = value19 * 0.0f;
    value13 = value13 + (value17 + (value12 * value18));
    value12 = value13 * 0.0f;
    value17 = value21 + (value20 + value12);
    value18 = value21 * 0.0f;
    value12 = value18 + ((value19 * 0.001953125f) + value12);
    value13 = value18 + (value20 + (value13 * 0.001953125f));
    store<F32>(arg2, 16, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 12, (value16 + ((value14 * 0.0f) + value15)));
    value19 = value17 * 0.0f;
    store<F32>(arg2, 8, (value19 + ((value12 * 0.0f) + value13)));
    store<F32>(arg2, 4, (value16 + (value14 + (value15 * 0.0f))));
    store<F32>(arg2, 0, (value19 + (value12 + (value13 * 0.0f))));
    value10 = arg1 + 432u;
    real0 = load<F32>(arg1, 444);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 448);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 452) + -512.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    real0 = load<F32>(arg1, 456) + -512.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done4;
    value4 = U32(load<U8>(arg1, 460));
    word0 = value4;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done5;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done5;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done5:;
    if (!(word0 == (word1 & 1u))) {
    done4:;
        store<U64>(arg1, 444, 0ull);
        store<U64>(arg1, 452, 4899916395719950336ull);
        if (load<U8>(4649505u, 0)) goto done7;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            value6 = U32(load<U8>(4649505u, 0));
            goto done7;
        }
        store<U8>(4649505u, 0, 1u);
    done7:;
        store<U8>(arg1, 460, (value6 & 1u));
        value4 = load<U32>(arg1, 432);
        if (value4) {
            value3 = load<U32>(arg1, 440);
            value5 = value3 + (value4 * 240u);
            do {
                value6 = load<U32>(value3, 228);
                if (value6 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done12;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done12;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done12:;
                    value7 = load<U32>(value3, 196);
                    if (value7) {
                        store<U32>(value7, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value6);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done2;
                if (load<U32>(value3, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done2;
                value3 = value3 + 240u;
                word0 = value3;
            } while (word0 != value5);
        }
        store<U32>(value10, 0, 0u);
    }
    if (!load<U8>(arg2, 144)) {
        value12 = load<F32>(arg2, 12);
        value14 = load<F32>(arg2, 8);
        value15 = load<F32>(arg2, 4);
        real0 = load<F32>(arg2, 0);
        goto done15;
    }
    value15 = load<F32>(arg2, 100) * 0.0f;
    value13 = load<F32>(arg2, 84);
    value14 = load<F32>(arg2, 8);
    value16 = load<F32>(arg2, 92);
    value19 = load<F32>(arg2, 12);
    value12 = value15 + ((value13 * value14) + (value16 * value19));
    value17 = load<F32>(arg2, 96) * 0.0f;
    value18 = load<F32>(arg2, 80);
    value20 = load<F32>(arg2, 88);
    value14 = value17 + ((value18 * value14) + (value20 * value19));
    real1 = value13;
    value13 = load<F32>(arg2, 0);
    real2 = value16;
    value16 = load<F32>(arg2, 4);
    value15 = value15 + ((real1 * value13) + (real2 * value16));
    real0 = value17 + ((value18 * value13) + (value20 * value16));
done15:;
    value13 = real0;
    real0 = load<F32>(arg1, 452);
    real0 = real0 - load<F32>(arg1, 444);
    value14 = __builtin_fabsf(value14);
    value15 = __builtin_fabsf(value15);
    value14 = U32(value14 > value15) ? value14 : value15;
    value12 = __builtin_fabsf(value12);
    value15 = __builtin_fabsf(value13);
    value12 = U32(value12 > value15) ? value12 : value15;
    value12 = U32(value12 < value14) ? value14 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done17;
    real1 = load<F32>(arg1, 456);
    if ((value12 * (real1 - load<F32>(arg1, 448))) < 0.5f) goto done17;
    value11 = U32(load<U8>(arg2, 192));
    value5 = load<U32>(arg1, 440);
    value8 = load<U32>(arg1, 432);
    value7 = value5 + (value8 * 240u);
    value3 = value5;
    if (!value8) goto done19;
    do {
        if (load<U32>(value3, 228) == 4294967295u) goto done19;
        value3 = value3 + 240u;
        word0 = value3;
    } while (word0 != value7);
    value4 = value7;
    goto done18;
done19:;
    if (value3 == value7) {
        value4 = value3;
        goto done18;
    }
    value6 = value3 + 240u;
    if (value7 == value6) {
        value4 = value3;
        goto done18;
    }
    value4 = value3;
    do {
        value5 = value6;
        if (load<U32>(value3, 468) != 4294967295u) {
            if (value4 != value5) {
                value8 = load<U32>(value4, 228);
                if (value8 != 4294967295u) {
                    value6 = load<U32>(value4, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value4, 196));
                        goto done27;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value4) goto done27;
                    store<U32>(clientmem::activehead, 0, load<U32>(value4, 196));
                done27:;
                    value9 = load<U32>(value4, 196);
                    if (value9) {
                        store<U32>(value9, 200, value6);
                    }
                    store<U64>(value4, 196, 0ull);
                    releasecanvasid(value8);
                    store<U32>(value4, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value4, 196)) goto done2;
                if (load<U32>(value4, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == value4) goto done2;
                movecanvas(value4, value5);
            }
            store<U8>(value4, 236, U32(load<U8>(value3, 476)));
            store<U32>(value4, 232, load<U32>(value3, 472));
            value4 = value4 + 240u;
        }
        value3 = value5;
        value6 = value3 + 240u;
        word0 = value6;
    } while (word0 != value7);
    value8 = load<U32>(arg1, 432);
    value5 = load<U32>(arg1, 440);
done18:;
    value7 = value5 + (value8 * 240u);
    if (value4 != value7) {
        value3 = value4;
        do {
            value8 = load<U32>(value3, 228);
            if (value8 != 4294967295u) {
                value6 = load<U32>(value3, 200);
                if (value6) {
                    store<U32>(value6, 196, load<U32>(value3, 196));
                    goto done33;
                }
                if (load<U32>(clientmem::activehead, 0) != value3) goto done33;
                store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
            done33:;
                value9 = load<U32>(value3, 196);
                if (value9) {
                    store<U32>(value9, 200, value6);
                }
                store<U64>(value3, 196, 0ull);
                releasecanvasid(value8);
                store<U32>(value3, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value3, 196)) goto done2;
            if (load<U32>(value3, 200)) goto done2;
            if (load<U32>(clientmem::activehead, 0) == value3) goto done2;
            value3 = value3 + 240u;
            word0 = value3;
        } while (word0 != value7);
    }
    store<U32>(arg1, 432, (sdiv<S32>((value4 - value5), 240u)));
    store<U64>(frame, 304, 0ull);
    store<U64>(frame, 296, 4575657221408423936ull);
    value4 = 0u;
    store<U16>(frame, 332, 0u);
    store<U64>(frame, 376, 4575657221408423936ull);
    store<U64>(frame, 360, 0ull);
    store<U64>(frame, 352, 4575657221408423936ull);
    store<U64>(frame, 324, 1065353216ull);
    store<U8>(frame, 320, 0u);
    store<U32>(frame, 316, 0u);
    store<U8>(frame, 312, 1u);
    store<U64>(frame, 288, 1065353216ull);
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 4575657221408423936ull);
    store<U64>(frame, 264, 1065353216ull);
    store<U64>(frame, 368, 1065353216ull);
    store<U64>(frame, 344, 1065353216ull);
    store<U16>(frame, 340, 0u);
    store<U32>(frame, 336, 1092616192u);
    store<U64>(frame, 392, 0ull);
    store<U64>(frame, 384, 0ull);
    store<U16>(frame, 452, 256u);
    store<U8>(frame, 420, 0u);
    store<U32>(frame, 448, 1148846080u);
    store<U64>(frame, 400, 18446744073709551615ull);
    store<U64>(frame, 460, 0ull);
    store<U8>(frame, 456, 0u);
    store<U8>(frame, 441, 0u);
    store<U64>(frame, 432, 4607182418800017408ull);
    store<U32>(frame, 424, 0u);
    store<U8>(frame, 412, 0u);
    store<U8>(frame, 408, 0u);
    time_ms = clockms();
    store<U8>(frame, 500, value11);
    store<U64>(frame, 488, 18446744069414584321ull);
    store<U64>(frame, 480, 4294967296ull);
    store<F64>(frame, 472, time_ms);
    store<F32>(frame, 496, value12);
    value28 = F64(value12);
    value29 = value28 * 1.1;
    value5 = load<U32>(arg1, 432);
    if (value5) {
        value3 = load<U32>(arg1, 440);
        value7 = value3 + (value5 * 240u);
        value15 = F32((value28 * 1.4286));
        value13 = F32((value28 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(value3, 236)) != value11) goto done39;
            value14 = load<F32>(value3, 232);
            real0 = value14;
            if (real0 < value13) goto done39;
            if (value14 > value15) goto done39;
            value6 = U32(U32(value12 <= value14) ? U32(U32(value29 >= F64(value14)) ? 2u : 1u) : 0u);
            if (!value5) goto done40;
            if (S32(value4) < S32(value6)) goto done40;
            if (value4 != value6) goto done39;
            if (!U32(value14 > load<F32>(value5, 232))) goto done39;
        done40:;
            value5 = value3;
            value4 = value6;
        done39:;
            value3 = value3 + 240u;
            word0 = value3;
        } while (word0 != value7);
        if (value5) goto done36;
    }
    value12 = F32(value29);
    store<F32>(frame, 496, value12);
    real0 = load<F32>(arg1, 456);
    real0 = (real0 - load<F32>(arg1, 448)) * value12;
    value14 = __builtin_ceilf(real0);
    real0 = value14;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done41;
    }
    word0 = 2147483648u;
done41:;
    value4 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value5 = frame + 264u;
    word0 = value5;
    real1 = load<F32>(arg1, 452);
    real1 = (real1 - load<F32>(arg1, 444)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done43;
    }
    word1 = 2147483648u;
done43:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value4);
    resetcanvas(value5);
    store<U8>(frame, 456, U32(load<U8>(frame, 500)));
    savecanvas(load<U32>(frame, 492));
    copydest = copymemory(((frame + 72u) | 4u), value5, 184u);
    value12 = load<F32>(frame, 284);
    value14 = load<F32>(frame, 268);
    value15 = value14 * 0.0f;
    value13 = load<F32>(frame, 276);
    value16 = value13 * 0.0f;
    value19 = value12 + (value15 + value16);
    value17 = value12 * 0.0f;
    value12 = load<F32>(frame, 496);
    value14 = value17 + ((value14 * value12) + value16);
    value16 = -load<F32>(arg1, 444);
    value15 = value17 + (value15 + (value12 * value13));
    value17 = load<F32>(arg1, 448);
    store<F32>(frame, 284, (value19 + ((value14 * value16) - (value15 * value17))));
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 312, 1u);
    value13 = load<F32>(frame, 280);
    value18 = load<F32>(frame, 264);
    value20 = value18 * 0.0f;
    value21 = load<F32>(frame, 272);
    value23 = value21 * 0.0f;
    value22 = value13 + (value20 + value23);
    value24 = value13 * 0.0f;
    value13 = value24 + ((value18 * value12) + value23);
    value12 = value24 + (value20 + (value12 * value21));
    store<F32>(frame, 280, (value22 + ((value13 * value16) - (value17 * value12))));
    value16 = value19 * 0.0f;
    store<F32>(frame, 276, (value16 + ((value14 * 0.0f) + value15)));
    value19 = value22 * 0.0f;
    store<F32>(frame, 272, (value19 + ((value13 * 0.0f) + value12)));
    store<F32>(frame, 268, (value16 + (value14 + (value15 * 0.0f))));
    store<F32>(frame, 264, (value19 + (value13 + (value12 * 0.0f))));
    store<U16>(frame, 12, 65535u);
    store<U8>(frame, 506, 255u);
    store<U16>(frame, 504, 65535u);
    setfillcolor(value5, (frame + 12u));
    value4 = owners382(arg1);
    if (load<U32>(value4, 0) != 4294967295u) {
        applytransform((frame + 264u));
        word0 = load<U32>(frame, 492);
        word1 = load<U32>(value4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg1, 388)));
    }
    value4 = frame + 264u;
    word0 = copymemory(value4, copydest, 178u);
    beginpath(load<U32>(frame, 492));
    restorecanvas(load<U32>(frame, 492));
    browserhooks532(value10, value4);
    word0 = load<U32>(arg1, 440);
    value5 = (word0 + (load<U32>(arg1, 432) * 240u)) - 240u;
    value6 = load<U32>(frame, 492);
    if (value6 == 4294967295u) goto done36;
    value4 = load<U32>(frame, 464);
    if (value4) {
        store<U32>(value4, 196, load<U32>(frame, 460));
        goto done47;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 264u)) goto done47;
    value3 = load<U32>(frame, 460);
    store<U32>(clientmem::activehead, 0, value3);
    goto done46;
done47:;
    value3 = load<U32>(frame, 460);
done46:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 460, 0ull);
    releasecanvasid(value6);
    store<U32>(frame, 492, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done36:;
    if (load<U32>(frame, 460)) goto done2;
    if (load<U32>(frame, 464)) goto done2;
    if (load<U32>(clientmem::activehead, 0) == (frame + 264u)) goto done2;
    value12 = load<F32>(arg1, 444);
    value19 = load<F32>(arg1, 452);
    value15 = load<F32>(value5, 232);
    value14 = load<F32>(arg1, 448);
    value17 = load<F32>(arg1, 456);
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 20);
    value16 = load<F32>(arg2, 4);
    value18 = value16 * 0.0f;
    value20 = load<F32>(arg2, 12);
    value21 = value20 * 0.0f;
    value23 = value13 + (value18 + value21);
    value22 = value13 * 0.0f;
    value13 = value22 + (value16 + value21);
    value18 = value22 + (value18 + value20);
    value20 = value18 * 0.0f;
    store<F32>(arg2, 20, (value23 + ((value13 * 0.0f) + value20)));
    value16 = load<F32>(arg2, 16);
    value21 = load<F32>(arg2, 0);
    value22 = value21 * 0.0f;
    value24 = load<F32>(arg2, 8);
    value25 = value24 * 0.0f;
    value26 = value16 + (value22 + value25);
    value27 = value16 * 0.0f;
    value16 = value27 + (value21 + value25);
    value21 = value27 + (value22 + value24);
    value22 = value21 * 0.0f;
    store<F32>(arg2, 16, (value26 + ((value16 * 0.0f) + value22)));
    value23 = value23 * 0.0f;
    store<F32>(arg2, 12, (value23 + ((value13 * -0.0f) + value18)));
    value18 = value26 * 0.0f;
    store<F32>(arg2, 8, (value18 + ((value16 * -0.0f) + value21)));
    store<F32>(arg2, 4, (value23 + (value13 + value20)));
    store<F32>(arg2, 0, (value18 + (value16 + value22)));
    arg1 = load<U8>(arg2, 177);
    if (arg1) {
        store<U8>(arg2, 177, 0u);
        setcomposite(load<U32>(arg2, 228), 0u);
    }
    value13 = value17 - value14;
    value16 = value15 * value13;
    value19 = value19 - value12;
    value15 = value19 * value15;
    if (load<U8>(arg2, 219)) {
        store<U64>(frame, 304, 0ull);
        store<U64>(frame, 296, 4575657221408423936ull);
        value4 = 0u;
        store<U16>(frame, 332, 0u);
        store<U64>(frame, 376, 4575657221408423936ull);
        store<U64>(frame, 360, 0ull);
        store<U64>(frame, 352, 4575657221408423936ull);
        store<U64>(frame, 324, 1065353216ull);
        store<U8>(frame, 320, 0u);
        store<U32>(frame, 316, 0u);
        store<U8>(frame, 312, 1u);
        store<U64>(frame, 288, 1065353216ull);
        store<U64>(frame, 280, 0ull);
        store<U64>(frame, 272, 4575657221408423936ull);
        store<U64>(frame, 264, 1065353216ull);
        store<U64>(frame, 368, 1065353216ull);
        store<U64>(frame, 344, 1065353216ull);
        store<U16>(frame, 340, 0u);
        store<U32>(frame, 336, 1092616192u);
        store<U64>(frame, 392, 0ull);
        store<U64>(frame, 384, 0ull);
        store<U16>(frame, 452, 256u);
        store<U8>(frame, 420, 0u);
        store<U32>(frame, 448, 3212836864u);
        store<U64>(frame, 400, 18446744073709551615ull);
        store<U64>(frame, 460, 0ull);
        store<U8>(frame, 456, 0u);
        store<U8>(frame, 441, 0u);
        store<U64>(frame, 432, 4607182418800017408ull);
        store<U32>(frame, 424, 0u);
        store<U8>(frame, 412, 0u);
        store<U8>(frame, 408, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 488, 18446744069414584321ull);
        store<U64>(frame, 480, 4294967296ull);
        store<F64>(frame, 472, time_ms2);
        value6 = 0u;
        if (load<U32>(value5, 228) != 4294967295u) {
            value6 = load<U32>(value5, 224);
            value4 = load<U32>(value5, 220);
        }
        value3 = frame + 264u;
        newcanvas(value3, U32(U32(S32(value4) > 1) ? value4 : 1u), U32(U32(S32(value6) > 1) ? value6 : 1u));
        resetcanvas(value3);
        if (load<U32>(value5, 228) != 4294967295u) {
            applytransform((frame + 264u));
            word0 = load<U32>(frame, 492);
            drawcanvasorigin(word0, load<U32>(value5, 228));
            store<F64>(value5, 208, clockms());
        }
        if (U32(load<U8>(frame, 441)) != 2u) {
            store<U8>(frame, 441, 2u);
            setcomposite(load<U32>(frame, 492), 2u);
        }
        word0 = frame;
        value5 = load<U8>(arg2, 219);
        value28 = F64(value5) / 255.0;
        if (value28 != 1.0) {
            value28 = value28 * load<F64>(frame, 432);
            minimum = __builtin_wasm_min_f64(value28, 1.0);
            value28 = U32(value28 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 432, value28);
            setopacity(load<U32>(frame, 492), F32(value28));
            word1 = load<U8>(arg2, 219);
            goto done59;
        }
        word1 = value5;
    done59:;
        value3 = word1 & 255u;
        if (value3) {
            value17 = F32((255.0 / F64(value3)));
            value18 = value17 * F32(U32(load<U8>(arg2, 217)));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done61;
            }
            word1 = 0u;
        done61:;
            word1 = word1 << 8;
            value18 = value17 * F32(U32(load<U8>(arg2, 218)));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            if (U32(value18 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done63;
            }
            word2 = 0u;
        done63:;
            value3 = word1 | (word2 << 16);
            value17 = value17 * F32(U32(load<U8>(arg2, 216)));
            value17 = U32(value17 < 255.0f) ? value17 : 255.0f;
            if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value17);
                goto done65;
            }
            word1 = 0u;
        done65:;
            word1 = word1 | value3;
            goto done60;
        }
        word1 = 0u;
    done60:;
        value5 = word1;
        value3 = word1 >> 16;
        store<U8>(word0, 10, value3);
        store<U16>(frame, 72, value5);
        store<U16>(frame, 8, value5);
        store<U8>(frame, 74, value3);
        value3 = frame + 264u;
        setfillcolor(value3, (frame + 8u));
        applytransform(value3);
        fillrect(load<U32>(frame, 492), 0.0f, 0.0f, F32(S32(value4)), F32(S32(value6)));
        if (load<U32>(frame, 492) == 4294967295u) goto done52;
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        drawcanvasregion(word0, load<U32>(frame, 492), 0.0f, 0.0f, value15, value16, value12, value14, value19, value13);
        store<F64>(frame, 472, clockms());
        value5 = load<U32>(frame, 492);
        if (value5 == 4294967295u) goto done52;
        value3 = load<U32>(frame, 464);
        if (value3) {
            store<U32>(value3, 196, load<U32>(frame, 460));
            goto done54;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 264u)) goto done54;
        value4 = load<U32>(frame, 460);
        store<U32>(clientmem::activehead, 0, value4);
        goto done53;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done51;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value15, value16, value12, value14, value19, value13);
    store<F64>(value5, 208, clockms());
    goto done51;
done54:;
    value4 = load<U32>(frame, 460);
done53:;
    if (value4) {
        store<U32>(value4, 200, value3);
    }
    store<U64>(frame, 460, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 492, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done52:;
    if (load<U32>(frame, 460)) goto done2;
    if (load<U32>(frame, 464)) goto done2;
    if (load<U32>(clientmem::activehead, 0) == (frame + 264u)) goto done2;
done51:;
    if (U32(load<U8>(arg2, 177)) == arg1) goto done17;
    store<U8>(arg2, 177, arg1);
    setcomposite(load<U32>(arg2, 228), arg1);
done17:;
    store<U64>(arg2, 0, load<U64>(frame, 48));
    store<U64>(arg2, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(arg2, 8, load<U64>(frame, 56));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 512);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1973
void paths1973(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0, word1;
    U32 word4, word5, word3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, real0, real1, real2;
    F32 real3, real4;
    F64 value27 = 0, decimal3;
    U64 value28 = 0;
    frame = clientmem::pushframe(512);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    value12 = load<F32>(5220904u, 0);
    applytransform(arg2);
    roundedrect(load<U32>(arg2, 228), 0.0f, 0.0f, 200.0f, value12, 5.0f, 5.0f, 5.0f, 5.0f);
    store<U8>(frame, 246, 85u);
    store<U8>(frame, 482, 85u);
    store<U16>(frame, 480, 21845u);
    store<U16>(frame, 244, 21845u);
    setfillcolor(arg2, (frame + 244u));
    store<U8>(frame, 242, 69u);
    store<U8>(frame, 474, 69u);
    store<U16>(frame, 472, 17733u);
    store<U16>(frame, 240, 17733u);
    setstrokecolor(arg2, (frame + 240u));
    store<U32>(arg2, 60, 1086324736u);
    setlinewidth(load<U32>(arg2, 228), 6.0f);
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (!load<U8>(6488912u, 0)) {
        store<U8>(frame, 238, 255u);
        store<U8>(frame, 234, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 236, 65535u);
        store<U16>(frame, 232, 0u);
        word0 = browserhooks402(6488432u, 4601969u, 0u, 16.0f, (frame + 236u), 0.11999999731779099f, (frame + 232u));
        store<U8>(frame, 230, 255u);
        store<U8>(frame, 226, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 228, 65535u);
        store<U16>(frame, 224, 0u);
        word0 = browserhooks402(6488480u, 4601969u, 0u, 16.0f, (frame + 228u), 0.11999999731779099f, (frame + 224u));
        store<U8>(frame, 222, 255u);
        store<U8>(frame, 218, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 220, 65535u);
        store<U16>(frame, 216, 0u);
        word0 = browserhooks402(6488528u, 4601969u, 0u, 16.0f, (frame + 220u), 0.11999999731779099f, (frame + 216u));
        store<U8>(frame, 214, 255u);
        store<U8>(frame, 210, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 212, 65535u);
        store<U16>(frame, 208, 0u);
        word0 = browserhooks402(6488576u, 4601969u, 0u, 16.0f, (frame + 212u), 0.11999999731779099f, (frame + 208u));
        store<U8>(frame, 206, 255u);
        store<U8>(frame, 202, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 204, 65535u);
        store<U16>(frame, 200, 0u);
        word0 = browserhooks402(6488624u, 4601969u, 0u, 16.0f, (frame + 204u), 0.11999999731779099f, (frame + 200u));
        store<U8>(frame, 198, 255u);
        store<U8>(frame, 194, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 196, 65535u);
        store<U16>(frame, 192, 0u);
        word0 = browserhooks402(6488672u, 4601969u, 0u, 16.0f, (frame + 196u), 0.11999999731779099f, (frame + 192u));
        store<U8>(frame, 190, 255u);
        store<U8>(frame, 186, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 188, 65535u);
        store<U16>(frame, 184, 0u);
        word0 = browserhooks402(6488720u, 4601969u, 0u, 16.0f, (frame + 188u), 0.11999999731779099f, (frame + 184u));
        store<U8>(frame, 182, 255u);
        store<U8>(frame, 178, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 180, 65535u);
        store<U16>(frame, 176, 0u);
        word0 = browserhooks402(6488768u, 4601969u, 0u, 16.0f, (frame + 180u), 0.11999999731779099f, (frame + 176u));
        store<U8>(frame, 174, 255u);
        store<U8>(frame, 170, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 172, 65535u);
        store<U16>(frame, 168, 0u);
        word0 = browserhooks402(6488816u, 4601969u, 0u, 16.0f, (frame + 172u), 0.11999999731779099f, (frame + 168u));
        store<U8>(frame, 166, 255u);
        store<U8>(frame, 162, 0u);
        store<U8>(frame, 466, 255u);
        store<U16>(frame, 456, 0u);
        store<U8>(frame, 458, 0u);
        store<U16>(frame, 464, 65535u);
        store<U16>(frame, 164, 65535u);
        store<U16>(frame, 160, 0u);
        word0 = browserhooks402(6488864u, 4601969u, 0u, 16.0f, (frame + 164u), 0.11999999731779099f, (frame + 160u));
        store<U8>(6488912u, 0, 1u);
    }
    if (!load<U8>(6489408u, 0)) {
        store<U8>(frame, 158, 255u);
        store<U8>(frame, 154, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 156, 65535u);
        store<U16>(frame, 152, 0u);
        word0 = browserhooks402(6488928u, 4601969u, 0u, 16.0f, (frame + 156u), 0.11999999731779099f, (frame + 152u));
        store<U8>(frame, 150, 255u);
        store<U8>(frame, 146, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 148, 65535u);
        store<U16>(frame, 144, 0u);
        word0 = browserhooks402(6488976u, 4601969u, 0u, 16.0f, (frame + 148u), 0.11999999731779099f, (frame + 144u));
        store<U8>(frame, 142, 255u);
        store<U8>(frame, 138, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 140, 65535u);
        store<U16>(frame, 136, 0u);
        word0 = browserhooks402(6489024u, 4601969u, 0u, 16.0f, (frame + 140u), 0.11999999731779099f, (frame + 136u));
        store<U8>(frame, 134, 255u);
        store<U8>(frame, 130, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 132, 65535u);
        store<U16>(frame, 128, 0u);
        word0 = browserhooks402(6489072u, 4601969u, 0u, 16.0f, (frame + 132u), 0.11999999731779099f, (frame + 128u));
        store<U8>(frame, 126, 255u);
        store<U8>(frame, 122, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 124, 65535u);
        store<U16>(frame, 120, 0u);
        word0 = browserhooks402(6489120u, 4601969u, 0u, 16.0f, (frame + 124u), 0.11999999731779099f, (frame + 120u));
        store<U8>(frame, 118, 255u);
        store<U8>(frame, 114, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 116, 65535u);
        store<U16>(frame, 112, 0u);
        word0 = browserhooks402(6489168u, 4601969u, 0u, 16.0f, (frame + 116u), 0.11999999731779099f, (frame + 112u));
        store<U8>(frame, 110, 255u);
        store<U8>(frame, 106, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 108, 65535u);
        store<U16>(frame, 104, 0u);
        word0 = browserhooks402(6489216u, 4601969u, 0u, 16.0f, (frame + 108u), 0.11999999731779099f, (frame + 104u));
        store<U8>(frame, 102, 255u);
        store<U8>(frame, 98, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 100, 65535u);
        store<U16>(frame, 96, 0u);
        word0 = browserhooks402(6489264u, 4601969u, 0u, 16.0f, (frame + 100u), 0.11999999731779099f, (frame + 96u));
        store<U8>(frame, 94, 255u);
        store<U8>(frame, 90, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 92, 65535u);
        store<U16>(frame, 88, 0u);
        word0 = browserhooks402(6489312u, 4601969u, 0u, 16.0f, (frame + 92u), 0.11999999731779099f, (frame + 88u));
        store<U8>(frame, 86, 255u);
        store<U8>(frame, 82, 0u);
        store<U8>(frame, 450, 255u);
        store<U16>(frame, 440, 0u);
        store<U8>(frame, 442, 0u);
        store<U16>(frame, 448, 65535u);
        store<U16>(frame, 84, 65535u);
        store<U16>(frame, 80, 0u);
        word0 = browserhooks402(6489360u, 4601969u, 0u, 16.0f, (frame + 84u), 0.11999999731779099f, (frame + 80u));
        store<U8>(6489408u, 0, 1u);
    }
    if (!(load<U8>(5220452u, 0))) goto branch6;
repeat7:;
    value3 = value10 * 48u;
    value6 = value3 + 6488432u;
    value8 = value10 * 44u;
    value4 = value8 + 5220456u;
    word0 = value4;
    if (!load<U8>(word0, 0)) {
        store<U32>(frame, 64, ((load<U32>((value8 + 5220496u), 0u)) & 32767u));
        word0 = recordwriters440(4648784u, 128u, 366782u, (frame + 64u));
        value4 = 4648784u;
    }
    value9 = value3 + 6488452u;
    word0 = load<U32>((value3 + 6488456u), 0u);
    value7 = load<U8>(value6, 31);
    value5 = S32(S8(value7)) < 0;
    word0 = value5 ? word0 : value7;
    value7 = textlength(value4);
    word1 = value7;
    if (word0 == word1) {
        if (!value7) goto done9;
        word0 = load<U32>(value9, 0);
        if (!(comparebytes((value5 ? word0 : value9), value4, value7))) goto done9;
    }
    if (load<U8>(value6, 4)) {
        store<U8>(value6, 4, 0u);
    }
    value5 = value3 + 6488448u;
    word0 = value5;
    if (load<U8>(word0, 0)) {
        store<U8>(value5, 0, 0u);
    }
    assigntextbytes(value9, value4, value7);
done9:;
    value9 = value3 + 6488476u;
    word0 = value9;
    if (load<F32>(word0, 0) == 13.0f) goto done13;
    store<U32>(value9, 0, 1095761920u);
    if (load<U8>(value6, 4)) {
        store<U8>(value6, 4, 0u);
    }
    value4 = value3 + 6488448u;
    word0 = value4;
    if (!load<U8>(word0, 0)) goto done13;
    store<U8>(value4, 0, 0u);
done13:;
    value4 = value3 + 6488464u;
    word0 = value4;
    if (U32(load<U8>(word0, 0)) != 255u) goto done16;
    if (U32(load<U8>((value3 + 6488465u), 0u)) != 255u) goto done16;
    if (U32(load<U8>((value3 + 6488466u), 0u)) == 255u) goto done15;
done16:;
    store<U8>(value4, 2, 255u);
    store<U16>(value4, 0, 65535u);
    if (load<U8>(value6, 4)) {
        store<U8>(value6, 4, 0u);
    }
    value4 = value3 + 6488448u;
    word0 = value4;
    if (!load<U8>(word0, 0)) goto done15;
    store<U8>(value4, 0, 0u);
done15:;
    word0 = load<U8>(5774226u, 0);
    if (word0 | U32(load<U8>(5774230u, 0))) {
        store<F64>(frame, 32, (F64((load<F32>((arg1 + (value10 << 2)), 12u)))));
        word0 = recordwriters440((frame + 304u), 128u, 393300u, (frame + 32u));
        goto done18;
    }
    store<U32>(frame, 48, (value8 + 5220476u));
    word0 = recordwriters440((frame + 304u), 128u, 378079u, (frame + 48u));
done18:;
    value7 = value3 + 6488948u;
    value4 = value3 + 6488928u;
    value5 = textlength((frame + 304u));
    word1 = load<U32>((value3 + 6488952u), 0u);
    value11 = load<U8>((value3 + 6488959u), 0u);
    word0 = value5 == U32(U32(S32(S8(value11)) < 0) ? word1 : value11);
    if (!(!word0)) {
        if (!(comparetextbytes(value7, (frame + 304u), value5))) goto done20;
    }
    if (load<U8>(value4, 4)) {
        store<U8>(value4, 4, 0u);
    }
    value5 = value3 + 6488944u;
    word0 = value5;
    if (load<U8>(word0, 0)) {
        store<U8>(value5, 0, 0u);
    }
    assignterminatedtext(value7, (frame + 304u));
done20:;
    value7 = value3 + 6488972u;
    word0 = value7;
    if (load<F32>(word0, 0) == 13.0f) goto done24;
    store<U32>(value7, 0, 1095761920u);
    if (load<U8>(value4, 4)) {
        store<U8>(value4, 4, 0u);
    }
    value5 = value3 + 6488944u;
    word0 = value5;
    if (!load<U8>(word0, 0)) goto done24;
    store<U8>(value5, 0, 0u);
done24:;
    value5 = value3 + 6488960u;
    word0 = value5;
    if (U32(load<U8>(word0, 0)) != 255u) goto done27;
    if (U32(load<U8>((value3 + 6488961u), 0u)) != 255u) goto done27;
    if (U32(load<U8>((value3 + 6488962u), 0u)) == 255u) goto done26;
done27:;
    store<U8>(value5, 2, 255u);
    store<U16>(value5, 0, 65535u);
    if (load<U8>(value4, 4)) {
        store<U8>(value4, 4, 0u);
    }
    value5 = value3 + 6488944u;
    word0 = value5;
    if (!load<U8>(word0, 0)) goto done26;
    store<U8>(value5, 0, 0u);
done26:;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    value12 = ((F32(value10) * 22.0f) + 48.0f) + 11.0f;
    movepath(load<U32>(arg2, 228), 20.0f, value12);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), 180.0f, value12);
    store<U32>(arg2, 60, 1101004800u);
    setlinewidth(load<U32>(arg2, 228), 20.0f);
    store<U8>(frame, 30, 68u);
    store<U8>(frame, 298, 68u);
    store<U16>(frame, 296, 17476u);
    store<U16>(frame, 28, 17476u);
    setstrokecolor(arg2, (frame + 28u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 20.0f, value12);
    value15 = load<F32>((value8 + 5220472u), 0u);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), ((value15 * 160.0f) + 20.0f), value12);
    store<U32>(arg2, 60, 1098907648u);
    setlinewidth(load<U32>(arg2, 228), 16.0f);
    word3 = load<U8>((value8 + 5220470u), 0u);
    word1 = word3 ? 16776289u : 5618517u;
    word3 = load<U8>((value8 + 5220471u), 0u);
    value8 = word3 ? word1 : 13816530u;
    store<U8>(frame, 26, value8);
    store<U8>(frame, 289, (value8 >> 8));
    store<U8>(frame, 288, (value8 >> 16));
    store<U8>(frame, 290, value8);
    store<U16>(frame, 24, U32(load<U16>(frame, 288)));
    setstrokecolor(arg2, (frame + 24u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    value19 = paths389(value6);
    value8 = value3 + 6488472u;
    value20 = load<F32>(value8, 0);
    value21 = load<F32>(value9, 0);
    value17 = paths389(value4);
    value18 = load<F32>((value3 + 6488968u), 0u);
    value23 = load<F32>(value7, 0);
    value22 = load<F32>(value9, 0);
    store<U64>(frame, 504, load<U64>(arg2, 16));
    store<U64>(frame, 496, load<U64>(arg2, 8));
    store<U64>(frame, 488, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value24 = load<F32>(arg2, 16);
    value13 = value24 * 0.0f;
    value15 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value13 + (value15 + (value14 * 0.0f))));
    store<F32>(arg2, 8, (value13 + (value14 + (value15 * 0.0f))));
    value25 = load<F32>(arg2, 20);
    value26 = value25 * 0.0f;
    value13 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value26 + (value13 + (value16 * 0.0f))));
    store<F32>(arg2, 12, (value26 + (value16 + (value13 * 0.0f))));
    real0 = value14;
    value27 = F64(value12);
    value14 = F32((value27 - ((F64((F32((F64(value22) * 1.4))))) * 0.5)));
    value22 = real0 * value14;
    word0 = arg2;
    real1 = value24;
    real2 = value15;
    real3 = value19;
    value12 = value21 * value20;
    value12 = value12 + value12;
    if (__builtin_fabsf(value12) < 2147483648.0f) {
        word4 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done29;
    }
    word4 = 2147483648u;
done29:;
    value3 = word4;
    real3 = (real3 + (F32(S32((word4 << 1))))) - F32(S32(value3));
    real4 = value17;
    value12 = value23 * value18;
    value12 = value12 + value12;
    if (__builtin_fabsf(value12) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done31;
    }
    word5 = 2147483648u;
done31:;
    value3 = word5;
    value12 = (((real3 + (real4 + (F32(S32((word5 << 1)))))) - F32(S32(value3))) * -0.5f) + 100.0f;
    store<F32>(word0, 16, (real1 + ((real2 * value12) + value22)));
    store<F32>(arg2, 20, (value25 + ((value13 * value12) + (value16 * value14))));
    paths401(value6, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 504));
    store<U64>(arg2, 8, load<U64>(frame, 496));
    store<U64>(arg2, 0, load<U64>(frame, 488));
    store<U8>(arg2, 48, 1u);
    value19 = paths389(value6);
    value20 = load<F32>(value8, 0);
    value21 = load<F32>(value9, 0);
    value17 = load<F32>(value7, 0);
    store<U64>(frame, 504, load<U64>(arg2, 16));
    store<U64>(frame, 496, load<U64>(arg2, 8));
    store<U64>(frame, 488, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value18 = load<F32>(arg2, 16);
    value13 = value18 * 0.0f;
    value15 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value13 + (value15 + (value14 * 0.0f))));
    store<F32>(arg2, 8, (value13 + (value14 + (value15 * 0.0f))));
    value23 = load<F32>(arg2, 20);
    value22 = value23 * 0.0f;
    value13 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value22 + (value13 + (value16 * 0.0f))));
    store<F32>(arg2, 12, (value22 + (value16 + (value13 * 0.0f))));
    real0 = value14;
    value14 = F32((value27 - ((F64((F32((F64(value17) * 1.4))))) * 0.5)));
    value17 = real0 * value14;
    word0 = arg2;
    real1 = value18;
    real2 = value15;
    real3 = value12;
    real4 = value19;
    value12 = value21 * value20;
    value12 = value12 + value12;
    if (__builtin_fabsf(value12) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done33;
    }
    word5 = 2147483648u;
done33:;
    value3 = word5;
    value12 = (real3 + (real4 + (F32(S32((word5 << 1)))))) - F32(S32(value3));
    store<F32>(word0, 16, (real1 + ((real2 * value12) + value17)));
    store<F32>(arg2, 20, (value23 + ((value13 * value12) + (value16 * value14))));
    paths401(value4, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 504));
    store<U64>(arg2, 8, load<U64>(frame, 496));
    store<U64>(arg2, 0, load<U64>(frame, 488));
    store<U8>(arg2, 48, 1u);
    ++value10;
    word0 = value10;
    if (word0 < U32(load<U8>(5220452u, 0))) goto repeat7;
branch6:;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    roundedrect(load<U32>(arg2, 228), 0.0f, 0.0f, 200.0f, 40.0f, 5.0f, 5.0f, 0.0f, 0.0f);
    store<U8>(frame, 22, 85u);
    store<U8>(frame, 282, 85u);
    store<U16>(frame, 280, 47957u);
    store<U16>(frame, 20, 47957u);
    setfillcolor(arg2, (frame + 20u));
    store<U8>(frame, 18, 69u);
    store<U8>(frame, 274, 69u);
    store<U16>(frame, 272, 38725u);
    store<U16>(frame, 16, 38725u);
    setstrokecolor(arg2, (frame + 16u));
    store<U32>(arg2, 60, 1086324736u);
    setlinewidth(load<U32>(arg2, 228), 6.0f);
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (!load<U8>(6489460u, 0)) {
        store<U8>(frame, 14, 255u);
        store<U8>(frame, 10, 0u);
        store<U8>(frame, 266, 255u);
        store<U16>(frame, 256, 0u);
        store<U8>(frame, 258, 0u);
        store<U16>(frame, 264, 65535u);
        store<U16>(frame, 12, 65535u);
        store<U16>(frame, 8, 0u);
        word0 = browserhooks402(6489412u, 4601969u, 0u, 18.0f, (frame + 12u), 0.11999999731779099f, (frame + 8u));
        store<U8>(6489460u, 0, 1u);
    }
    if (load<U8>(6489468u, 0)) {
        arg1 = load<U32>(6489464u, 0);
        goto done36;
    }
    arg1 = localization399(81604774862ull);
    store<U8>(6489468u, 0, 1u);
    store<U32>(6489464u, 0, arg1);
done36:;
    store<U8>(frame, 312, 3u);
    store<U32>(frame, 304, load<U32>(5220896u, 0));
    formatlabel((frame + 248u), arg1, ((U64((frame + 304u))) | 4294967296ull), 1u);
    value28 = load<U64>(frame, 248);
    arg1 = U32(value28);
    word0 = load<U32>(6489436u, 0);
    value3 = load<U8>(6489443u, 0);
    value6 = S32(S8(value3)) < 0;
    value3 = value6 ? word0 : value3;
    word0 = value3;
    value4 = U32((value28 >> (32ull & 63)));
    word1 = value4;
    if (word0 == word1) {
        if (!value3) goto done38;
        word0 = load<U32>(6489432u, 0);
        if (!(comparebytes((value6 ? word0 : 6489432u), arg1, value3))) goto done38;
    }
    if (load<U8>(6489416u, 0)) {
        store<U8>(6489416u, 0, 0u);
    }
    if (load<U8>(6489428u, 0)) {
        store<U8>(6489428u, 0, 0u);
    }
    assigntextbytes(6489432u, arg1, value4);
done38:;
    value19 = paths389(6489412u);
    value20 = load<F32>(6489452u, 0);
    value12 = load<F32>(6489456u, 0);
    store<U64>(frame, 320, load<U64>(arg2, 16));
    store<U64>(frame, 312, load<U64>(arg2, 8));
    store<U64>(frame, 304, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    value21 = load<F32>(arg2, 16);
    value13 = value21 * 0.0f;
    value15 = load<F32>(arg2, 0);
    value14 = load<F32>(arg2, 8);
    store<F32>(arg2, 0, (value13 + (value15 + (value14 * 0.0f))));
    store<F32>(arg2, 8, (value13 + (value14 + (value15 * 0.0f))));
    value17 = load<F32>(arg2, 20);
    value18 = value17 * 0.0f;
    value13 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value18 + (value13 + (value16 * 0.0f))));
    store<F32>(arg2, 12, (value18 + (value16 + (value13 * 0.0f))));
    real0 = value14;
    value14 = F32((((F64((F32((F64(value12) * -1.4))))) * 0.5) + 20.0));
    value18 = real0 * value14;
    word0 = arg2;
    real1 = value21;
    real2 = value15;
    decimal3 = 100.0;
    real4 = value19;
    value12 = value12 * value20;
    value12 = value12 + value12;
    if (__builtin_fabsf(value12) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done42;
    }
    word5 = 2147483648u;
done42:;
    value12 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value12) + value18)));
    store<F32>(arg2, 20, (value17 + ((value13 * value12) + (value16 * value14))));
    paths401(6489412u, arg2);
    store<U64>(arg2, 16, load<U64>(frame, 320));
    store<U64>(arg2, 8, load<U64>(frame, 312));
    store<U64>(arg2, 0, load<U64>(frame, 304));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 512);
}

// 原函式 2019
void paths2019(U32 arg1, U32 arg2, F32 arg3, F32 arg4) {
    U32 value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value10 = 0, value11 = 0, word0, word1;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, real2;
    F32 real0;
    U64 value23 = 0;
    frame = clientmem::pushframe(640);
    value4 = frame + 208u;
    owners418(value4, arg2, 0.0f, 0.0f, arg3, arg4);
    owners426(arg1, value4);
    if (!load<U8>(frame, 636)) goto done2;
    value4 = load<U32>(frame, 632);
    if (value4 == 4294967295u) goto done2;
    releasepathid(value4);
    store<U32>(frame, 632, 4294967295u);
done2:;
    if (!load<U8>(frame, 628)) goto done3;
    value4 = load<U32>(frame, 620);
    if (!value4) goto done3;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done3;
    indirect371((value4 + 4u));
    freeblock(value4);
done3:;
    if (!(U32(load<U8>(frame, 596)) & 1u)) goto done4;
    value4 = load<U32>(frame, 588);
    if (!value4) goto done4;
    freeblock(value4);
done4:;
    if (!(U32(load<U8>(frame, 520)) & 1u)) goto done5;
    value4 = load<U32>(frame, 512);
    if (!value4) goto done5;
    freeblock(value4);
done5:;
    if (!(U32(load<U8>(frame, 476)) & 1u)) goto done6;
    value4 = load<U32>(frame, 468);
    if (!value4) goto done6;
    freeblock(value4);
done6:;
    store<U8>(arg1, 628, 1u);
    if (load<U32>(arg1, 644)) goto done7;
    if (load<U32>(5438096u, 0) != arg1) goto done7;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 12);
    if (!(!reinterpret_cast<U32(*)(U32)>(word1)(arg1))) {
        browserhooks569(load<U32>(5438096u, 0));
    }
    store<U8>(load<U32>(5438096u, 0), 438u, 0u);
    store<U32>(5438096u, 0, 0u);
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 32);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done7:;
    value4 = load<U8>(arg1, 640);
    if (!value4) goto done9;
    value6 = load<U32>(arg1, 644);
    if (value6 > load<U32>(arg1, 636)) goto done9;
    store<U8>(arg1, 640, 1u);
    store<U32>(arg1, 636, (value6 - 1u));
done9:;
    value11 = arg1 + 656u;
    value7 = load<U32>(5438096u, 0);
    if (value7 == arg1) goto done14;
    if (value7 == value11) goto done14;
    if (value7 == (arg1 + 1440u)) goto done14;
    if (!(value7 != (arg1 + 2096u))) {
    done14:;
        if (!load<U8>(arg1, 439)) goto done11;
        if (value4) {
            store<U32>(arg1, 632, load<U32>(arg1, 636));
        }
        value4 = load<U32>(5438136u, 0);
        if (!value4) goto done11;
        value8 = load<U32>(5438144u, 0);
        value10 = value8 + (value4 << 2);
        value4 = U32(!value7);
        do {
            value6 = load<U32>(value8, 0);
            if (value7 == value6) {
                value6 = value4 & 1u;
                value4 = 1u;
                if (value6) goto done11;
                goto done17;
            }
            value9 = value4 & 1u;
            value4 = 0u;
            if (!value9) goto done17;
            word1 = load<U32>(value6, 0);
            word1 = load<U32>(word1, 24);
            value9 = reinterpret_cast<U32(*)(U32)>(word1)(value6);
            value7 = load<U32>(5438096u, 0);
            value4 = 1u;
            if (value9) goto done12;
        done17:;
            value8 = value8 + 4u;
            word0 = value8;
        } while (word0 != value10);
        value6 = load<U32>(5438136u, 0);
        if (!value6) goto done11;
        value8 = load<U32>(5438144u, 0);
        value10 = value8 + (value6 << 2);
        do {
            value6 = load<U32>(value8, 0);
            if (value7 != value6) {
                value9 = value4 & 1u;
                value4 = 0u;
                if (!value9) goto done20;
                word1 = load<U32>(value6, 0);
                word1 = load<U32>(word1, 24);
                value9 = reinterpret_cast<U32(*)(U32)>(word1)(value6);
                value7 = load<U32>(5438096u, 0);
                value4 = 1u;
                if (value9) goto done12;
                goto done20;
            }
            value6 = value4 & 1u;
            value4 = 1u;
            if (value6) goto done11;
        done20:;
            value8 = value8 + 4u;
            word0 = value8;
        } while (word0 != value10);
        goto done11;
    }
    store<U8>(arg1, 630, 0u);
    goto done10;
done12:;
    if (value6 == value7) goto done11;
    word1 = load<U32>(value6, 0);
    word1 = load<U32>(word1, 24);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(value6)) goto done11;
    value4 = load<U32>(5438096u, 0);
    if (value4) {
        word1 = load<U32>(value4, 0);
        word1 = load<U32>(word1, 12);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value4))) {
            browserhooks569(load<U32>(5438096u, 0));
        }
        store<U8>(load<U32>(5438096u, 0), 438u, 0u);
    }
    store<U32>(5438096u, 0, value6);
done11:;
    if (load<U8>(5774553u, 0)) {
        indirect1445(arg1);
    }
    if (load<U8>(arg1, 630)) {
        word0 = load<U32>(arg1, 448);
        value4 = word0 != load<U32>(5438104u, 0);
        word0 = value4;
        value6 = load<U8>(arg1, 437);
        if (!(value6 ? word0 : 1u)) goto done26;
        if (value4) goto done27;
        if (value6) goto done26;
        value4 = load<U32>(arg1, 456);
        if (!value4) goto done27;
        value8 = load<U32>(5438160u, 0);
        if (!value8) goto done27;
        value6 = load<U32>(arg1, 464);
        value7 = value6 ? value6 : (arg1 + 472u);
        value10 = value7 + (value4 << 3);
        value4 = load<U32>(5438168u, 0);
        value6 = value4 ? value4 : 5438176u;
        value8 = value6 + (value8 * 48u);
        do {
            value23 = load<U64>(value7, 0);
            value4 = value6;
            do {
                if (!(value23 != load<U64>(value4, 0))) goto branch31;
                value4 = value4 + 48u;
                word0 = value4;
            } while (word0 != value8);
            goto done29;
        branch31:;
            if (load<U8>(value4, 24)) goto done26;
        done29:;
            value7 = value7 + 8u;
            word0 = value7;
        } while (word0 != value10);
    done27:;
        if (!load<U8>(arg1, 439)) goto done10;
    done26:;
        indirect1445(arg1);
        goto done10;
    }
    store<U8>(arg1, 630, 1u);
done10:;
    value4 = load<U32>(5438096u, 0);
    if (value4 == arg1) goto done32;
    if (value4 == value11) goto done32;
    if (value4 == (arg1 + 1440u)) goto done32;
    if (value4 == (arg1 + 2096u)) goto done32;
    if (!load<U8>(arg1, 640)) goto done32;
    store<U8>(arg1, 640, 0u);
done32:;
    value13 = load<F32>(arg1, 2772);
    savecanvas(load<U32>(arg2, 228));
    value6 = copymemory(((frame + 208u) | 4u), arg2, 184u);
    store<F32>(arg2, 60, value13);
    setlinewidth(load<U32>(arg2, 228), value13);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = value14 * 0.0f;
    value16 = load<F32>(arg2, 8);
    value17 = value16 * 0.0f;
    store<F32>(arg2, 16, (value12 + (value15 + value17)));
    value18 = load<F32>(arg2, 20);
    value19 = value18 * 0.0f;
    value20 = load<F32>(arg2, 4);
    value21 = value20 * 0.0f;
    value22 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value19 + (value21 + value22)));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + (value15 + value16)));
    store<F32>(arg2, 0, (value12 + (value14 + value17)));
    value12 = value22 * 0.0f;
    store<F32>(arg2, 20, (value18 + (value21 + value12)));
    store<F32>(arg2, 4, (value19 + (value20 + value12)));
    if (load<U8>(arg1, 629)) {
        beginpath(load<U32>(arg2, 228));
        store<U8>(frame, 14, U32(load<U8>((arg1 + 2762u), 0u)));
        store<U16>(frame, 12, U32(load<U16>(arg1, 2760)));
        setfillcolor(arg2, (frame + 12u));
        applytransform(arg2);
        fillrect(load<U32>(arg2, 228), 0.0f, 0.0f, arg3, arg4);
        store<U8>(frame, 10, U32(load<U8>((arg1 + 2765u), 0u)));
        store<U16>(frame, 8, U32(load<U16>(arg1, 2763)));
        setstrokecolor(arg2, (frame + 8u));
        applytransform(arg2);
        strokerect(load<U32>(arg2, 228), 0.0f, 0.0f, arg3, arg4);
    }
    word0 = load<U32>(arg1, 632);
    if (word0 >= load<U32>(arg1, 644)) {
        arg3 = arg3 - arg4;
        goto done35;
    }
    savecanvas(load<U32>(arg2, 228));
    copydest = copymemory(((frame + 16u) | 4u), arg2, 184u);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arg3 = arg3 - arg4;
    rectpath(load<U32>(arg2, 228), 5.0f, 0.0f, ((arg3 + -5.0f) + -5.0f), arg4);
    clippath(load<U32>(arg2, 228));
    word0 = load<U32>(arg1, 652);
    value4 = word0 + (load<U32>(arg1, 632) * 52u);
    value12 = load<F32>(value4, 44);
    real0 = value12;
    value14 = F32((F64(arg4) * 0.65));
    if (real0 != value14) {
        store<F32>(value4, 44, value14);
        if (load<U8>(value4, 4)) {
            store<U8>(value4, 4, 0u);
        }
        if (load<U8>(value4, 16)) {
            store<U8>(value4, 16, 0u);
        }
        value12 = value14;
    }
    store<U8>(arg2, 48, 1u);
    value18 = load<F32>(arg2, 20);
    value19 = value18 * 0.0f;
    value14 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (value19 + ((value14 * 0.0f) + value15)));
    value20 = load<F32>(arg2, 16);
    value21 = value20 * 0.0f;
    value16 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 8);
    store<F32>(arg2, 8, (value21 + ((value16 * 0.0f) + value17)));
    store<F32>(arg2, 4, (value19 + (value14 + (value15 * 0.0f))));
    store<F32>(arg2, 0, (value21 + (value16 + (value17 * 0.0f))));
    value12 = F32(((F64((arg4 * 0.5f))) + ((F64((F32((F64(value12) * -1.4))))) * 0.5)));
    store<F32>(arg2, 20, (value18 + ((value14 * 5.0f) + (value15 * value12))));
    store<F32>(arg2, 16, (value20 + ((value16 * 5.0f) + (value17 * value12))));
    paths401(value4, arg2);
    copydest2 = copymemory(arg2, copydest, 178u);
    beginpath(load<U32>(copydest2, 228));
    restorecanvas(load<U32>(copydest2, 228));
done35:;
    store<U8>(arg2, 48, 1u);
    value14 = value13 / arg4;
    store<F32>(arg2, 60, value14);
    value13 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 4);
    value15 = load<F32>(arg2, 12);
    value16 = value15 * 0.0f;
    value17 = value13 + ((value12 * arg3) + value16);
    value13 = value13 * 0.0f;
    value16 = value13 + (value12 + value16);
    value18 = value16 * 0.0f;
    value13 = value13 + ((value12 * 0.0f) + value15);
    value15 = value13 * 0.0f;
    store<F32>(arg2, 20, (value17 + (value18 + value15)));
    value19 = load<F32>(arg2, 16);
    value12 = load<F32>(arg2, 0);
    real2 = value12 * arg3;
    arg3 = load<F32>(arg2, 8);
    value20 = arg3 * 0.0f;
    value21 = value19 + (real2 + value20);
    value19 = value19 * 0.0f;
    value20 = value19 + (value12 + value20);
    value22 = value20 * 0.0f;
    arg3 = value19 + ((value12 * 0.0f) + arg3);
    value12 = arg3 * 0.0f;
    store<F32>(arg2, 16, (value21 + (value22 + value12)));
    value17 = value17 * 0.0f;
    store<F32>(arg2, 12, (value17 + (value18 + (value13 * arg4))));
    value13 = value21 * 0.0f;
    store<F32>(arg2, 8, (value13 + (value22 + (arg3 * arg4))));
    store<F32>(arg2, 4, (value17 + ((value16 * arg4) + value15)));
    store<F32>(arg2, 0, (value13 + ((value20 * arg4) + value12)));
    setlinewidth(load<U32>(arg2, 228), value14);
    value4 = load<U32>(5438096u, 0);
    if (value4 == arg1) goto done41;
    if (value4 == value11) goto done41;
    if (value4 == (arg1 + 1440u)) goto done41;
    if (!(value4 != (arg1 + 2096u))) {
    done41:;
        store<U8>(arg2, 48, 1u);
        value12 = load<F32>(arg2, 20);
        arg3 = load<F32>(arg2, 4);
        arg4 = load<F32>(arg2, 12);
        value14 = value12 + ((arg3 * 0.5f) + (arg4 * 0.5f));
        value12 = value12 * 0.0f;
        value13 = value12 + (arg3 + (arg4 * 0.0f));
        value15 = value13 * 0.0f;
        arg4 = value12 + ((arg3 * 0.0f) + arg4);
        arg3 = arg4 * 0.0f;
        value16 = value14 + (value15 + arg3);
        value12 = value14 * 0.0f;
        arg3 = value12 + (value13 + arg3);
        arg4 = value12 + (value15 - arg4);
        store<F32>(arg2, 20, (value16 + ((arg3 * -0.5f) + (arg4 * -0.5f))));
        value13 = load<F32>(arg2, 16);
        value12 = load<F32>(arg2, 0);
        value14 = load<F32>(arg2, 8);
        value15 = value13 + ((value12 * 0.5f) + (value14 * 0.5f));
        value13 = value13 * 0.0f;
        value17 = value13 + (value12 + (value14 * 0.0f));
        value18 = value17 * 0.0f;
        value14 = value13 + ((value12 * 0.0f) + value14);
        value12 = value14 * 0.0f;
        value13 = value15 + (value18 + value12);
        value15 = value15 * 0.0f;
        value12 = value15 + (value17 + value12);
        value14 = value15 + (value18 - value14);
        store<F32>(arg2, 16, (value13 + ((value12 * -0.5f) + (value14 * -0.5f))));
        value15 = value16 * 0.0f;
        store<F32>(arg2, 12, (value15 + ((arg3 * 0.0f) + arg4)));
        value13 = value13 * 0.0f;
        store<F32>(arg2, 8, (value13 + ((value12 * 0.0f) + value14)));
        store<F32>(arg2, 4, (value15 + (arg3 + (arg4 * 0.0f))));
        store<F32>(arg2, 0, (value13 + (value12 + (value14 * 0.0f))));
    }
    value4 = arg1 + 2768u;
    store<U8>(frame, 6, U32(load<U8>(value4, 0)));
    store<U16>(frame, 4, U32(load<U16>(arg1, 2766)));
    setstrokecolor(arg2, (frame + 4u));
    store<U8>(frame, 2, U32(load<U8>(value4, 0)));
    store<U16>(frame, 0, U32(load<U16>(arg1, 2766)));
    setfillcolor(arg2, frame);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 0.30000001192092896f, 0.4000000059604645f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), 0.699999988079071f, 0.4000000059604645f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), 0.5f, 0.6000000238418579f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value6, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 640);
}

// 原函式 2086
void paths2086(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, scratch6 = 0, value7 = 0, value8 = 0;
    U32 framebase;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, real0, real1, real2;
    F64 value29 = 0, value30 = 0, value31 = 0, decimal0;
    F64 magnitude;
    F64 time_ms;
    U64 value32 = 0, value33 = 0;
    frame = clientmem::pushframe(544);
    word0 = load<U32>(arg1, 0);
    if (!(load<U8>(word0, 0))) goto branch7;
    value32 = load<U64>(arg3, 0);
    arg3 = U32((value32 >> (32ull & 63)));
    value33 = load<U64>(arg2, 0);
    value11 = U32((value33 >> (32ull & 63)));
    value20 = load<F32>(5222752u, 0);
    value18 = load<F32>(5222748u, 0);
    value15 = load<F32>(5222744u, 0);
    value14 = load<F32>(5222740u, 0);
    value9 = load<U32>(arg1, 4);
    value4 = load<U32>(value9, 8);
    value5 = U32(value32);
    value10 = U32(value33);
    arg1 = load<U32>(value9, 0);
    if (!load<U8>(arg1, 0)) {
        value27 = load<F32>(value4, 0);
        goto done8;
    }
    store<U8>(arg1, 0, 0u);
    word0 = load<U32>(value9, 4);
    arg1 = load<U32>(word0, 0);
    scratch6 = U32(load<U8>(arg1, 69));
    value8 = U32(load<U8>(arg1, 68));
    arg2 = load<U32>(arg1, 52);
    value27 = load<F32>(arg1, 60);
    arg1 = U32(load<U8>(arg1, 67));
    if (!load<U8>(value4, 12)) goto done10;
    if (load<F32>(value4, 0) != value27) goto done11;
    if (U32(load<U8>(value4, 4)) != arg1) goto done11;
    if (U32(load<U8>(value4, 5)) != value8) goto done11;
    if (U32(load<U8>(value4, 6)) != scratch6) goto done11;
    if (load<U32>(value4, 8) == arg2) goto done10;
done11:;
    value7 = browserhooks398((value4 + 16u));
    store<U64>(value7, 0, 0ull);
    store<U64>(value7, 24, 0ull);
    store<U64>(value7, 16, 0ull);
    store<U64>(value7, 8, 0ull);
done10:;
    store<U8>(value4, 12, 1u);
    store<U32>(value4, 8, arg2);
    store<U8>(value4, 6, scratch6);
    store<U8>(value4, 5, value8);
    store<U8>(value4, 4, arg1);
    store<F32>(value4, 0, value27);
done8:;
    value17 = value15 - value27;
    value16 = value14 - value27;
    value14 = value27 + value27;
    value28 = value14 + value20;
    value14 = value14 + value18;
    value23 = __builtin_bit_cast(F32, value11);
    value21 = __builtin_bit_cast(F32, arg3);
    value19 = __builtin_bit_cast(F32, value10);
    value22 = __builtin_bit_cast(F32, value5);
    value30 = F64(((value23 - value21) / (value19 - value22)));
    magnitude = __builtin_fabs(value30);
    if (!U32(magnitude < __builtin_inf())) {
        if (value16 > value19) goto done3;
        if ((value16 + value14) < value19) goto done3;
        value16 = value17;
        value14 = value16 + value28;
        value18 = value14;
        real0 = value18;
        do {
            value15 = value18;
            value18 = value16;
            real0 = value18;
            value16 = value15;
            real1 = value16;
        } while (real0 > real1);
        value16 = U32(value16 < value23) ? value16 : value23;
        do {
            value15 = value14;
            value14 = value17;
            real0 = value14;
            value17 = value15;
            real1 = value17;
        } while (real0 > real1);
        value21 = U32(value14 > value21) ? value14 : (U32(value17 < value21) ? value17 : value21);
        value26 = U32(value18 > value23) ? value18 : value16;
        value20 = value19;
        goto done12;
    }
    if (value19 <= value22) {
        value24 = value16 + value14;
        value25 = U32(value22 > value24) ? value24 : value22;
        value18 = U32(value16 < value19) ? value19 : value16;
        goto done16;
    }
    value25 = value16 + value14;
    value24 = U32(value19 > value25) ? value25 : value19;
    value18 = value16;
    value16 = U32(value16 < value22) ? value22 : value18;
done16:;
    if (value16 > value25) goto done3;
    value29 = F64(value23) - (value30 * F64(value19));
    value15 = value16;
    value14 = value25;
    if (!U32(value16 <= value19)) goto done20;
    if (!U32(value19 <= value25)) goto done20;
    value20 = value19;
    real0 = value23;
    if (!U32(value17 <= value23)) goto done19;
    value26 = value23;
    real0 = value26;
    if (!U32((value17 + value28) >= value23)) goto done19;
    goto done18;
done20:;
    do {
        value20 = value14;
        value14 = value15;
        real0 = value14;
        value15 = value20;
        real1 = value15;
    } while (real0 > real1);
    value20 = U32(value14 > value19) ? value14 : (U32(value15 < value19) ? value15 : value19);
    real0 = F32(((value30 * F64(value20)) + value29));
done19:;
    value26 = real0;
    value14 = value17 + value28;
    if (value17 > value26) {
        value15 = value17;
        goto done22;
    }
    value15 = value17;
    if (!U32(value14 < value26)) goto done18;
done22:;
    do {
        value20 = value14;
        value14 = value15;
        real0 = value14;
        value15 = value20;
        real1 = value15;
    } while (real0 > real1);
    value26 = U32(value14 > value26) ? value14 : (U32(value15 < value26) ? value15 : value26);
    value20 = F32(((F64(value26) - value29) / value30));
    value14 = __builtin_fabsf(value20);
    word0 = value14 > __builtin_inff();
    if (!U32(word0 | U32(value14 < __builtin_inff()))) goto done3;
    if (value16 > value20) goto done3;
    if (value20 > value25) goto done3;
done18:;
    if (value18 > value24) goto done3;
    value14 = value24;
    value15 = value18;
    real0 = value15;
    if (!U32(real0 <= value22)) goto done27;
    if (!U32(value22 <= value24)) goto done27;
    value14 = value17 + value28;
    if (!U32(value17 <= value21)) goto done26;
    if (!U32(value14 >= value21)) goto done26;
    goto done25;
done27:;
    do {
        value16 = value14;
        value14 = value15;
        real0 = value14;
        value15 = value16;
        real1 = value15;
    } while (real0 > real1);
    value22 = U32(value14 > value22) ? value14 : (U32(value15 < value22) ? value15 : value22);
    value21 = F32(((value30 * F64(value22)) + value29));
    value14 = value17 + value28;
done26:;
    if (!U32(U32(value14 < value21) | U32(value17 > value21))) goto done25;
    do {
        value15 = value14;
        value14 = value17;
        real0 = value14;
        value17 = value15;
        real1 = value17;
    } while (real0 > real1);
    value21 = U32(value14 > value21) ? value14 : (U32(value17 < value21) ? value17 : value21);
    value22 = F32(((F64(value21) - value29) / value30));
    value14 = __builtin_fabsf(value22);
    word0 = value14 > __builtin_inff();
    if (!U32(word0 | U32(value14 < __builtin_inff()))) goto done3;
    if (value18 > value22) goto done3;
    if (value22 > value24) goto done3;
done25:;
    value5 = U32(__builtin_bit_cast(U32, value22));
done12:;
    if (!U32(U32(value19 == value20) & U32(value23 == value26))) {
        value15 = value20 - value19;
        value29 = F64(value15);
        decimal0 = value29 * value29;
        value14 = value26 - value23;
        value29 = F64(value14);
        value16 = F32((__builtin_sqrt((decimal0 + (value29 * value29)))));
        real0 = value16;
        if (real0 < 1.1920928955078125e-07f) {
            value17 = 1.0f;
            real0 = 0.0f;
            goto done31;
        }
        value17 = value15 / value16;
        real0 = value14 / value16;
    done31:;
        word1 = load<U32>(value9, 12);
        value14 = load<F32>(word1, 0) + 10.0f;
        value14 = value14 * (__builtin_floorf((value16 / value14)));
        value23 = (real0 * value14) + value23;
        value11 = U32(__builtin_bit_cast(U32, value23));
        value19 = (value17 * value14) + value19;
        value10 = U32(__builtin_bit_cast(U32, value19));
    }
    value14 = __builtin_bit_cast(F32, value5);
    real0 = value14;
    if (U32(real0 == value19) & U32(value21 == value23)) goto done3;
    value23 = value21 - value23;
    value26 = value14 - value19;
    value22 = recordreaders651(value23, value26);
    word0 = load<U32>(value9, 4);
    value5 = load<U32>(word0, 0);
    value12 = load<U32>(value9, 12);
    store<U32>(frame, 36, value12);
    store<U32>(frame, 32, value4);
    value14 = load<F32>(value12, 0);
    store<U32>(frame, 540, value5);
    store<U32>(frame, 529, 0u);
    arg1 = 1u;
    store<U8>(frame, 528, 1u);
    value18 = value27 * 0.5f;
    value16 = value18 + 1.0f;
    store<F32>(frame, 524, value16);
    value17 = (value18 + value14) + 1.0f;
    store<F32>(frame, 520, value17);
    value15 = -1.0f - value18;
    store<F32>(frame, 516, value15);
    value14 = (0.0f - value18) + -1.0f;
    store<F32>(frame, 512, value14);
    value13 = value4 + 16u;
    real0 = load<F32>(value4, 28) - value14;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done34;
    real0 = load<F32>(value4, 32) - value15;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done34;
    real0 = load<F32>(value4, 36) - value17;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done34;
    real0 = load<F32>(value4, 40) - value16;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done34;
    arg2 = U32(load<U8>(value4, 44));
    word0 = arg2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done35;
    store<U32>(frame, 16, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done35;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done35:;
    if (!(word0 == (word1 & 1u))) {
    done34:;
        store<U64>(value4, 28, load<U64>(frame, 512));
        store<U64>(value4, 36, load<U64>(frame, 520));
        if (load<U8>(4649505u, 0)) goto done37;
        store<U32>(frame, 0, 0u);
        if (!browserint(4614591u, 303300u, frame)) {
            arg1 = U32(load<U8>(4649505u, 0));
            goto done37;
        }
        store<U8>(4649505u, 0, 1u);
    done37:;
        store<U8>(value4, 44, (arg1 & 1u));
        arg2 = load<U32>(value4, 16);
        if (arg2) {
            arg1 = load<U32>(value4, 24);
            value8 = arg1 + (arg2 * 240u);
            do {
                arg3 = load<U32>(arg1, 228);
                word0 = arg3;
                if (word0 != 4294967295u) {
                    scratch6 = load<U32>(arg1, 200);
                    if (scratch6) {
                        store<U32>(scratch6, 196, load<U32>(arg1, 196));
                        goto done42;
                    }
                    if (load<U32>(clientmem::activehead, 0) != arg1) goto done42;
                    store<U32>(clientmem::activehead, 0, load<U32>(arg1, 196));
                done42:;
                    arg2 = load<U32>(arg1, 196);
                    if (arg2) {
                        store<U32>(arg2, 200, scratch6);
                    }
                    store<U64>(arg1, 196, 0ull);
                    releasecanvasid(arg3);
                    store<U32>(arg1, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(arg1, 196)) goto done2;
                if (load<U32>(arg1, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == arg1) goto done2;
                arg1 = arg1 + 240u;
                word0 = arg1;
            } while (word0 != value8);
        }
        store<U32>(value13, 0, 0u);
    }
    if (!load<U8>(value5, 144)) {
        value15 = load<F32>(value5, 12);
        value14 = load<F32>(value5, 8);
        value18 = load<F32>(value5, 4);
        real0 = load<F32>(value5, 0);
        goto done45;
    }
    value24 = load<F32>(value5, 100) * 0.0f;
    value18 = load<F32>(value5, 84);
    value16 = load<F32>(value5, 8);
    value17 = load<F32>(value5, 92);
    value14 = load<F32>(value5, 12);
    value15 = value24 + ((value18 * value16) + (value17 * value14));
    value25 = load<F32>(value5, 96) * 0.0f;
    value19 = load<F32>(value5, 80);
    value20 = load<F32>(value5, 88);
    value14 = value25 + ((value19 * value16) + (value20 * value14));
    value16 = load<F32>(value5, 0);
    real2 = value17;
    value17 = load<F32>(value5, 4);
    value18 = value24 + ((value18 * value16) + (real2 * value17));
    real0 = value25 + ((value19 * value16) + (value20 * value17));
done45:;
    value16 = real0;
    real0 = load<F32>(value4, 36);
    real0 = real0 - load<F32>(value4, 28);
    value17 = __builtin_fabsf(value14);
    value14 = __builtin_fabsf(value18);
    value17 = U32(value14 < value17) ? value17 : value14;
    value15 = __builtin_fabsf(value15);
    value14 = __builtin_fabsf(value16);
    value14 = U32(value14 < value15) ? value15 : value14;
    value16 = U32(value14 < value17) ? value17 : value14;
    real1 = value16;
    if ((real0 * real1) < 0.5f) goto done3;
    real1 = load<F32>(value4, 40);
    if ((value16 * (real1 - load<F32>(value4, 32))) < 0.5f) goto done3;
    value8 = U32(load<U8>(value5, 192));
    store<U32>(frame, 508, 0u);
    arg3 = load<U32>(value4, 24);
    value7 = load<U32>(value4, 16);
    scratch6 = arg3 + (value7 * 240u);
    arg1 = arg3;
    if (!value7) goto done48;
    do {
        if (load<U32>(arg1, 228) == 4294967295u) goto done48;
        arg1 = arg1 + 240u;
        word0 = arg1;
    } while (word0 != scratch6);
    arg2 = scratch6;
    goto done47;
done48:;
    if (arg1 == scratch6) {
        arg2 = arg1;
        goto done47;
    }
    value5 = arg1 + 240u;
    word1 = value5;
    if (scratch6 == word1) {
        arg2 = arg1;
        goto done47;
    }
    arg2 = arg1;
    do {
        arg3 = value5;
        if (load<U32>(arg1, 468) != 4294967295u) {
            if (arg2 != arg3) {
                value7 = load<U32>(arg2, 228);
                if (value7 != 4294967295u) {
                    value9 = load<U32>(arg2, 200);
                    if (value9) {
                        store<U32>(value9, 196, load<U32>(arg2, 196));
                        goto done56;
                    }
                    if (load<U32>(clientmem::activehead, 0) != arg2) goto done56;
                    store<U32>(clientmem::activehead, 0, load<U32>(arg2, 196));
                done56:;
                    value5 = load<U32>(arg2, 196);
                    if (value5) {
                        store<U32>(value5, 200, value9);
                    }
                    store<U64>(arg2, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(arg2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(arg2, 196)) goto done2;
                if (load<U32>(arg2, 200)) goto done2;
                if (load<U32>(clientmem::activehead, 0) == arg2) goto done2;
                movecanvas(arg2, arg3);
            }
            store<U8>(arg2, 236, U32(load<U8>(arg1, 476)));
            store<U32>(arg2, 232, load<U32>(arg1, 472));
            arg2 = arg2 + 240u;
        }
        arg1 = arg3;
        value5 = arg1 + 240u;
        word0 = value5;
    } while (word0 != scratch6);
    value7 = load<U32>(value4, 16);
    arg3 = load<U32>(value4, 24);
done47:;
    value7 = arg3 + (value7 * 240u);
    if (arg2 != value7) {
        arg1 = arg2;
        do {
            value5 = load<U32>(arg1, 228);
            word0 = value5;
            if (word0 != 4294967295u) {
                value9 = load<U32>(arg1, 200);
                if (value9) {
                    store<U32>(value9, 196, load<U32>(arg1, 196));
                    goto done62;
                }
                if (load<U32>(clientmem::activehead, 0) != arg1) goto done62;
                store<U32>(clientmem::activehead, 0, load<U32>(arg1, 196));
            done62:;
                scratch6 = load<U32>(arg1, 196);
                if (scratch6) {
                    store<U32>(scratch6, 200, value9);
                }
                store<U64>(arg1, 196, 0ull);
                releasecanvasid(value5);
                store<U32>(arg1, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(arg1, 196)) goto done2;
            if (load<U32>(arg1, 200)) goto done2;
            if (load<U32>(clientmem::activehead, 0) == arg1) goto done2;
            arg1 = arg1 + 240u;
            word0 = arg1;
        } while (word0 != value7);
    }
    store<U32>(value4, 16, (sdiv<S32>((arg2 - arg3), 240u)));
    store<U64>(frame, 304, 0ull);
    store<U64>(frame, 296, 4575657221408423936ull);
    store<U16>(frame, 332, 0u);
    store<U64>(frame, 376, 4575657221408423936ull);
    store<U64>(frame, 360, 0ull);
    store<U64>(frame, 352, 4575657221408423936ull);
    store<U64>(frame, 324, 1065353216ull);
    store<U8>(frame, 320, 0u);
    store<U32>(frame, 316, 0u);
    store<U8>(frame, 312, 1u);
    store<U64>(frame, 288, 1065353216ull);
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 4575657221408423936ull);
    store<U64>(frame, 264, 1065353216ull);
    store<U64>(frame, 368, 1065353216ull);
    store<U64>(frame, 344, 1065353216ull);
    store<U16>(frame, 340, 0u);
    store<U32>(frame, 336, 1092616192u);
    store<U64>(frame, 392, 0ull);
    store<U64>(frame, 384, 0ull);
    store<U16>(frame, 452, 256u);
    store<U8>(frame, 420, 0u);
    store<U32>(frame, 448, 1148846080u);
    store<U64>(frame, 400, 18446744073709551615ull);
    store<U64>(frame, 460, 0ull);
    store<U8>(frame, 456, 0u);
    store<U8>(frame, 441, 0u);
    store<U64>(frame, 432, 4607182418800017408ull);
    store<U32>(frame, 424, 0u);
    store<U8>(frame, 412, 0u);
    store<U8>(frame, 408, 0u);
    time_ms = clockms();
    store<U8>(frame, 500, value8);
    store<U64>(frame, 488, 18446744069414584321ull);
    store<U64>(frame, 480, 4294967296ull);
    store<F64>(frame, 472, time_ms);
    store<F32>(frame, 496, value16);
    value30 = F64(value16);
    value7 = load<U32>(frame, 508);
    arg2 = load<U32>(value4, 16);
    if (arg2) {
        arg1 = load<U32>(value4, 24);
        scratch6 = arg1 + (arg2 * 240u);
        value15 = F32((value30 * 1.4286));
        value14 = F32((value30 * 0.8333));
        value29 = value30 * 1.1;
        arg2 = value8;
        value8 = 0u;
        do {
            if (U32(load<U8>(arg1, 236)) != arg2) goto done67;
            value17 = load<F32>(arg1, 232);
            real0 = value17;
            if (real0 < value14) goto done67;
            if (value15 < value17) goto done67;
            arg3 = U32(U32(value16 <= value17) ? U32(U32(value29 >= F64(value17)) ? 2u : 1u) : 0u);
            if (!value7) goto done68;
            if (S32(arg3) > S32(value8)) goto done68;
            if (arg3 != value8) goto done67;
            if (!U32(value17 > load<F32>(value7, 232))) goto done67;
        done68:;
            value7 = arg1;
            value8 = arg3;
        done67:;
            arg1 = arg1 + 240u;
            word0 = arg1;
        } while (word0 != scratch6);
    }
    store<U32>(frame, 508, value7);
    if (value7) goto done4;
    value15 = F32((value30 * 1.1));
    store<F32>(frame, 496, value15);
    real0 = load<F32>(value4, 40);
    real0 = (real0 - load<F32>(value4, 32)) * value15;
    value14 = __builtin_ceilf(real0);
    real0 = value14;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done69;
    }
    word0 = 2147483648u;
done69:;
    arg1 = word0;
    arg3 = U32(U32(S32(arg1) > 1) ? word0 : 1u);
    arg1 = frame + 264u;
    word0 = arg1;
    real1 = load<F32>(value4, 36);
    real1 = (real1 - load<F32>(value4, 28)) * value15;
    value14 = __builtin_ceilf(real1);
    real1 = value14;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done71;
    }
    word1 = 2147483648u;
done71:;
    arg2 = word1;
    newcanvas(word0, U32(U32(S32(arg2) > 1) ? word1 : 1u), arg3);
    resetcanvas(arg1);
    store<U8>(frame, 456, U32(load<U8>(frame, 500)));
    savecanvas(load<U32>(frame, 492));
    arg2 = copymemory(((frame + 72u) | 4u), arg1, 184u);
    value14 = load<F32>(frame, 284);
    value18 = load<F32>(frame, 268);
    value16 = value18 * 0.0f;
    value17 = load<F32>(frame, 276);
    value15 = value17 * 0.0f;
    value24 = value14 + (value16 + value15);
    value14 = value14 * 0.0f;
    value21 = load<F32>(frame, 496);
    value27 = value14 + ((value18 * value21) + value15);
    value25 = -load<F32>(value4, 28);
    value28 = value14 + (value16 + (value21 * value17));
    value19 = load<F32>(value4, 32);
    store<F32>(frame, 284, (value24 + ((value27 * value25) - (value28 * value19))));
    store<U8>(frame, 312, 1u);
    value14 = load<F32>(frame, 280);
    value20 = load<F32>(frame, 264);
    value18 = value20 * 0.0f;
    value16 = load<F32>(frame, 272);
    value15 = value16 * 0.0f;
    value17 = value14 + (value18 + value15);
    value14 = value14 * 0.0f;
    value20 = value14 + ((value20 * value21) + value15);
    value16 = value14 + (value18 + (value21 * value16));
    store<F32>(frame, 280, (value17 + ((value20 * value25) - (value19 * value16))));
    value15 = value24 * 0.0f;
    store<F32>(frame, 276, (value15 + ((value27 * 0.0f) + value28)));
    value14 = value17 * 0.0f;
    store<F32>(frame, 272, (value14 + ((value20 * 0.0f) + value16)));
    store<F32>(frame, 268, (value15 + (value27 + (value28 * 0.0f))));
    store<F32>(frame, 264, (value14 + (value20 + (value16 * 0.0f))));
    framebase = clientmem::pushframe(16);
    value8 = load<U32>(frame, 32);
    arg3 = load<U32>(value8, 8);
    word0 = arg3;
    if (word0 != load<U32>(arg1, 52)) {
        store<U32>(arg1, 52, arg3);
        setlinecap(load<U32>(arg1, 228), (arg3 & 255u));
    }
    value14 = load<F32>(value8, 0);
    store<F32>(arg1, 60, value14);
    setlinewidth(load<U32>(arg1, 228), value14);
    store<U8>(framebase, 14, U32(load<U8>(value8, 6)));
    store<U16>(framebase, 12, U32(load<U16>(value8, 4)));
    setstrokecolor(arg1, (framebase + 12u));
    beginpath(load<U32>(arg1, 228));
    applytransform(arg1);
    movepath(load<U32>(arg1, 228), 0.0f, 0.0f);
    word0 = load<U32>(frame, 36);
    value14 = load<F32>(word0, 0);
    applytransform(arg1);
    linepath(load<U32>(arg1, 228), value14, 0.0f);
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
    clientmem::popframe(framebase, 16);
    word0 = copymemory(arg1, arg2, 178u);
    beginpath(load<U32>(frame, 492));
    restorecanvas(load<U32>(frame, 492));
    browserhooks532(value13, arg1);
    word1 = load<U32>(value4, 24);
    value7 = (word1 + (load<U32>(value4, 16) * 240u)) - 240u;
    store<U32>(frame, 508, value7);
    arg2 = load<U32>(frame, 492);
    if (arg2 == 4294967295u) goto done4;
    arg3 = load<U32>(frame, 464);
    if (arg3) {
        store<U32>(arg3, 196, load<U32>(frame, 460));
        goto done6;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 264u)) goto done6;
    arg1 = load<U32>(frame, 460);
    store<U32>(clientmem::activehead, 0, arg1);
    goto done5;
branch7:;
    word0 = load<U32>(arg1, 8);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    value15 = load<F32>(arg2, 4);
    value14 = load<F32>(arg2, 0);
    word0 = load<U32>(arg1, 8);
    arg2 = load<U32>(word0, 0);
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), value14, value15);
    value15 = load<F32>(arg3, 4);
    value14 = load<F32>(arg3, 0);
    word0 = load<U32>(arg1, 8);
    arg2 = load<U32>(word0, 0);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), value14, value15);
    word0 = load<U32>(arg1, 8);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
    goto done3;
done6:;
    arg1 = load<U32>(frame, 460);
done5:;
    if (arg1) {
        store<U32>(arg1, 200, arg3);
    }
    store<U64>(frame, 460, 0ull);
    releasecanvasid(arg2);
    store<U32>(frame, 492, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done4:;
    if (load<U32>(frame, 460)) goto done2;
    if (load<U32>(frame, 464)) goto done2;
    if (load<U32>(clientmem::activehead, 0) == (frame + 264u)) goto done2;
    value20 = load<F32>(value4, 28);
    value17 = load<F32>(value4, 36);
    value18 = load<F32>(value7, 232);
    value16 = load<F32>(value4, 32);
    value14 = load<F32>(value4, 40);
    store<U64>(frame, 56, 0ull);
    value15 = value14 - value16;
    store<F32>(frame, 68, (value18 * value15));
    value14 = value17 - value20;
    store<F32>(frame, 64, (value18 * value14));
    store<F32>(frame, 52, value15);
    store<F32>(frame, 48, value14);
    store<F32>(frame, 44, value16);
    store<F32>(frame, 40, value20);
    store<U32>(frame, 72, value13);
    value14 = 0.0f;
    store<U32>(frame, 92, (frame + 512u));
    store<U32>(frame, 88, (frame + 540u));
    store<U32>(frame, 84, (frame + 40u));
    store<U32>(frame, 80, (frame + 56u));
    store<U32>(frame, 76, (frame + 508u));
    value31 = F64(value26);
    value30 = F64(value23);
    value25 = F32((__builtin_sqrt(((value31 * value31) + (value30 * value30)))));
    real0 = value25;
    if (!U32(real0 > 0.0f)) goto done3;
    value29 = 1.0 / F64(value25);
    value19 = F32((value29 * value30));
    value20 = F32((value29 * value31));
    value18 = __builtin_bit_cast(F32, value11);
    value16 = __builtin_bit_cast(F32, value10);
    value15 = load<F32>(value12, 0);
    do {
        real1 = value15 + value14;
        value15 = load<F32>(value4, 0) * 0.5f;
        real2 = value15;
        if (value25 < (real1 + real2)) {
            store<U8>(frame, 292, 1u);
            value17 = value15 + 1.0f;
            value24 = -1.0f - value15;
            arg1 = value17 < value24;
            value15 = arg1 ? value17 : value24;
            store<F32>(frame, 280, value15);
            store<F32>(frame, 288, ((arg1 ? value24 : value17) - value15));
            value17 = value25 - value14;
            arg1 = value17 < value24;
            value15 = arg1 ? value17 : value24;
            store<F32>(frame, 276, value15);
            store<F32>(frame, 284, ((arg1 ? value24 : value17) - value15));
            store<F32>(frame, 272, value22);
            store<F32>(frame, 268, ((value14 * value19) + value18));
            store<F32>(frame, 264, ((value14 * value20) + value16));
            paths1550((frame + 72u), (frame + 264u));
            goto done3;
        }
        store<U8>(frame, 292, 0u);
        store<U8>(frame, 276, 0u);
        store<U32>(frame, 272, 0u);
        store<F32>(frame, 272, value22);
        store<F32>(frame, 268, ((value14 * value19) + value18));
        store<F32>(frame, 264, ((value14 * value20) + value16));
        paths1550((frame + 72u), (frame + 264u));
        value15 = load<F32>(value12, 0);
        value14 = value14 + (value15 + 10.0f);
        real0 = value14;
    } while (real0 < value25);
done3:;
    clientmem::popframe(frame, 544);
    return;
done2:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

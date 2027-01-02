#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 7099
void paths7099(U32 input) {
    U32 scratch1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 framebase;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U32 copydest;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, real0, real1, real2;
    F64 value23 = 0, value24 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715852u, 0)) {
        store<U64>(5715841u, 0, 0ull);
        store<U64>(5715836u, 0, 0ull);
        store<U64>(5715828u, 0, 0ull);
        store<U64>(5715820u, 0, 0ull);
        store<U8>(5715852u, 0, 1u);
    }
    real0 = load<F32>(5715832u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715836u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715840u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715844u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    scratch1 = U32(load<U8>(5715848u, 0));
    word0 = scratch1;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715840u, 0, 4728779609840025600ull);
        store<U64>(5715832u, 0, 13952151648842285056ull);
        word0 = 5715848u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715820u, 0);
        if (value3) {
            scratch1 = load<U32>(5715828u, 0);
            value5 = scratch1 + (value3 * 240u);
            do {
                value4 = load<U32>(scratch1, 228);
                if (value4 != 4294967295u) {
                    value3 = load<U32>(scratch1, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(scratch1, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != scratch1) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(scratch1, 196));
                done13:;
                    value7 = load<U32>(scratch1, 196);
                    if (value7) {
                        store<U32>(value7, 200, value3);
                    }
                    store<U64>(scratch1, 196, 0ull);
                    releasecanvasid(value4);
                    store<U32>(scratch1, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(scratch1, 196)) goto done3;
                if (load<U32>(scratch1, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == scratch1) goto done3;
                scratch1 = scratch1 + 240u;
                word0 = scratch1;
            } while (word0 != value5);
        }
        store<U32>(5715820u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value10 = load<F32>(input, 12);
        value12 = load<F32>(input, 8);
        value13 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value13 = load<F32>(input, 100) * 0.0f;
    value11 = load<F32>(input, 84);
    value12 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value10 = value13 + ((value11 * value12) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value12 = value14 + ((value15 * value12) + (value18 * value17));
    real1 = value11;
    value11 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value13 = value13 + ((real1 * value11) + (real2 * value16));
    real0 = value14 + ((value15 * value11) + (value18 * value16));
done16:;
    value11 = real0;
    real0 = load<F32>(5715840u, 0);
    real0 = real0 - load<F32>(5715832u, 0);
    value12 = __builtin_fabsf(value12);
    value13 = __builtin_fabsf(value13);
    value12 = U32(value12 > value13) ? value12 : value13;
    value10 = __builtin_fabsf(value10);
    value13 = __builtin_fabsf(value11);
    value10 = U32(value10 > value13) ? value10 : value13;
    value10 = U32(value10 < value12) ? value12 : value10;
    real1 = value10;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715844u, 0);
    if ((value10 * (real1 - load<F32>(5715836u, 0))) < 0.5f) goto done18;
    value8 = U32(load<U8>(input, 192));
    value5 = load<U32>(5715828u, 0);
    value6 = load<U32>(5715820u, 0);
    value7 = value5 + (value6 * 240u);
    scratch1 = value5;
    if (!value6) goto done20;
    do {
        if (load<U32>(scratch1, 228) == 4294967295u) goto done20;
        scratch1 = scratch1 + 240u;
        word0 = scratch1;
    } while (word0 != value7);
    value3 = value7;
    goto done19;
done20:;
    if (scratch1 == value7) {
        value3 = scratch1;
        goto done19;
    }
    value4 = scratch1 + 240u;
    if (value7 == value4) {
        value3 = scratch1;
        goto done19;
    }
    value3 = scratch1;
    do {
        if (load<U32>(scratch1, 468) != 4294967295u) {
            if (value3 != value4) {
                value6 = load<U32>(value3, 228);
                if (value6 != 4294967295u) {
                    value5 = load<U32>(value3, 200);
                    if (value5) {
                        store<U32>(value5, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value9 = load<U32>(value3, 196);
                    if (value9) {
                        store<U32>(value9, 200, value5);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value6);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value4);
            }
            store<U8>(value3, 236, U32(load<U8>(scratch1, 476)));
            store<U32>(value3, 232, load<U32>(scratch1, 472));
            value3 = value3 + 240u;
        }
        scratch1 = value4;
        value4 = scratch1 + 240u;
        word0 = value4;
    } while (word0 != value7);
    value6 = load<U32>(5715820u, 0);
    value5 = load<U32>(5715828u, 0);
done19:;
    value7 = value5 + (value6 * 240u);
    if (value3 != value7) {
        scratch1 = value3;
        do {
            value6 = load<U32>(scratch1, 228);
            if (value6 != 4294967295u) {
                value4 = load<U32>(scratch1, 200);
                if (value4) {
                    store<U32>(value4, 196, load<U32>(scratch1, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != scratch1) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(scratch1, 196));
            done34:;
                value9 = load<U32>(scratch1, 196);
                if (value9) {
                    store<U32>(value9, 200, value4);
                }
                store<U64>(scratch1, 196, 0ull);
                releasecanvasid(value6);
                store<U32>(scratch1, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(scratch1, 196)) goto done3;
            if (load<U32>(scratch1, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == scratch1) goto done3;
            scratch1 = scratch1 + 240u;
            word0 = scratch1;
        } while (word0 != value7);
    }
    value4 = 0u;
    store<U32>(5715820u, 0, (sdiv<S32>((value3 - value5), 240u)));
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
    store<U8>(frame, 468, value8);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value10);
    value23 = F64(value10);
    value24 = value23 * 1.1;
    value3 = load<U32>(5715820u, 0);
    if (value3) {
        scratch1 = load<U32>(5715828u, 0);
        value7 = scratch1 + (value3 * 240u);
        value13 = F32((value23 * 1.4286));
        value11 = F32((value23 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(scratch1, 236)) != value8) goto done40;
            value12 = load<F32>(scratch1, 232);
            real0 = value12;
            if (real0 < value11) goto done40;
            if (value12 > value13) goto done40;
            value3 = U32(U32(value10 <= value12) ? U32(U32(value24 >= F64(value12)) ? 2u : 1u) : 0u);
            if (!value5) goto done41;
            if (S32(value3) > S32(value4)) goto done41;
            if (value3 != value4) goto done40;
            if (!U32(value12 > load<F32>(value5, 232))) goto done40;
        done41:;
            value5 = scratch1;
            value4 = value3;
        done40:;
            scratch1 = scratch1 + 240u;
            word0 = scratch1;
        } while (word0 != value7);
        if (value5) goto done37;
    }
    value12 = load<F32>(5715836u, 0);
    value13 = load<F32>(5715844u, 0);
    value10 = F32(value24);
    store<F32>(frame, 464, value10);
    value12 = __builtin_ceilf(((value13 - value12) * value10));
    real0 = value12;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    scratch1 = frame + 232u;
    word0 = scratch1;
    real1 = load<F32>(5715840u, 0);
    real1 = (real1 - load<F32>(5715832u, 0)) * value10;
    value10 = __builtin_ceilf(real1);
    real1 = value10;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(scratch1);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), scratch1, 184u);
    value10 = load<F32>(frame, 252);
    value12 = load<F32>(frame, 236);
    value13 = value12 * 0.0f;
    value11 = load<F32>(frame, 244);
    value16 = value11 * 0.0f;
    value17 = value10 + (value13 + value16);
    value14 = value10 * 0.0f;
    value10 = load<F32>(frame, 464);
    value12 = value14 + ((value12 * value10) + value16);
    value16 = -load<F32>(5715832u, 0);
    value13 = value14 + (value13 + (value10 * value11));
    value14 = load<F32>(5715836u, 0);
    store<F32>(frame, 252, (value17 + ((value12 * value16) - (value13 * value14))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value15 = load<F32>(frame, 232);
    value18 = value15 * 0.0f;
    value19 = load<F32>(frame, 240);
    value20 = value19 * 0.0f;
    value21 = value11 + (value18 + value20);
    value22 = value11 * 0.0f;
    value11 = value22 + ((value15 * value10) + value20);
    value10 = value22 + (value18 + (value10 * value19));
    store<F32>(frame, 248, (value21 + ((value11 * value16) - (value14 * value10))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value21 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!(!load<U8>(6559248u, 0))) goto branch46;
    framebase = clientmem::pushframe(1728);
    store<U8>((framebase + 1270u), 0u, 0u);
    store<U32>((framebase + 1240u), 0u, (framebase + 1176u));
    store<U32>((framebase + 1164u), 0u, (framebase + 1132u));
    store<U64>((framebase + 1244u), 0u, 137438953472ull);
    store<U64>((framebase + 1168u), 0u, 274877906944ull);
    store<U8>((framebase + 1288u), 0u, 0u);
    value3 = framebase + 1280u;
    store<U8>(value3, 0, 0u);
    store<U16>(framebase, 1268, 0u);
    store<U32>(framebase, 1264, 4294967295u);
    store<U16>(framebase, 1252, 0u);
    store<U64>(framebase, 1124, 274877906944ull);
    store<U8>(framebase, 1284, 0u);
    store<U8>(framebase, 1272, 0u);
    store<U64>(framebase, 1256, 4ull);
    value5 = framebase + 864u;
    store<U32>(framebase, 1120, value5);
    store<U64>(framebase, 1304, 4656722015798951936ull);
    store<U64>(framebase, 1296, 13880094054801211392ull);
    value5 = recordwriters519(value5, (framebase + 1296u), 0u, 0u);
    if (load<U8>(value3, 0)) {
        value3 = load<U32>(framebase, 1272);
        if (!value3) goto done48;
        value4 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value4 - 1u));
        if (value4 != 1u) goto done48;
        indirect371((value3 + 4u));
        freeblock(value3);
    done48:;
        store<U8>(framebase, 1280, 0u);
    }
    if (load<U8>(framebase, 1288)) {
        value3 = load<U32>(framebase, 1284);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(framebase, 1284, 4294967295u);
        }
        store<U8>(framebase, 1288, 0u);
    }
    store<U8>(framebase, 838, 0u);
    store<U32>(framebase, 808, (framebase + 744u));
    store<U32>(framebase, 732, (framebase + 700u));
    store<U64>(framebase, 812, 137438953472ull);
    store<U64>(framebase, 736, 274877906944ull);
    store<U8>(framebase, 856, 0u);
    store<U8>(framebase, 848, 0u);
    store<U16>(framebase, 836, 0u);
    store<U32>(framebase, 832, 4294967295u);
    store<U16>(framebase, 820, 0u);
    store<U64>(framebase, 692, 274877906944ull);
    store<U8>(framebase, 852, 0u);
    store<U8>(framebase, 840, 0u);
    store<U64>(framebase, 824, 4ull);
    value3 = framebase + 432u;
    store<U32>(framebase, 688, value3);
    store<U64>(framebase, 1304, 4715268810941136896ull);
    store<U64>(framebase, 1296, 13938640849943396352ull);
    value4 = recordwriters519(value3, (framebase + 1296u), 0u, 0u);
    if (load<U8>(framebase, 848)) {
        value3 = load<U32>(framebase, 840);
        if (!value3) goto done52;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done52;
        indirect371((value3 + 4u));
        freeblock(value3);
    done52:;
        store<U8>(framebase, 848, 0u);
    }
    if (load<U8>(framebase, 856)) {
        value3 = load<U32>(framebase, 852);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(framebase, 852, 4294967295u);
        }
        store<U8>(framebase, 856, 0u);
    }
    owners563((framebase + 1296u), value5, value4);
    if (!load<U8>(framebase, 856)) goto done55;
    value3 = load<U32>(framebase, 852);
    if (value3 == 4294967295u) goto done55;
    releasepathid(value3);
    store<U32>(framebase, 852, 4294967295u);
done55:;
    if (!load<U8>(framebase, 848)) goto done56;
    value3 = load<U32>(framebase, 840);
    if (!value3) goto done56;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done56;
    indirect371((value3 + 4u));
    freeblock(value3);
done56:;
    if (!(U32(load<U8>(framebase, 816)) & 1u)) goto done57;
    value3 = load<U32>(framebase, 808);
    if (!value3) goto done57;
    freeblock(value3);
done57:;
    if (!(U32(load<U8>(framebase, 740)) & 1u)) goto done58;
    value3 = load<U32>(framebase, 732);
    if (!value3) goto done58;
    freeblock(value3);
done58:;
    if (!(U32(load<U8>(framebase, 696)) & 1u)) goto done59;
    value3 = load<U32>(framebase, 688);
    if (!value3) goto done59;
    freeblock(value3);
done59:;
    if (!load<U8>(framebase, 1288)) goto done60;
    value3 = load<U32>(framebase, 1284);
    if (value3 == 4294967295u) goto done60;
    releasepathid(value3);
    store<U32>(framebase, 1284, 4294967295u);
done60:;
    if (!load<U8>(framebase, 1280)) goto done61;
    value3 = load<U32>(framebase, 1272);
    if (!value3) goto done61;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done61;
    indirect371((value3 + 4u));
    freeblock(value3);
done61:;
    if (!(U32(load<U8>(framebase, 1248)) & 1u)) goto done62;
    value3 = load<U32>(framebase, 1240);
    if (!value3) goto done62;
    freeblock(value3);
done62:;
    if (!(U32(load<U8>(framebase, 1172)) & 1u)) goto done63;
    value3 = load<U32>(framebase, 1164);
    if (!value3) goto done63;
    freeblock(value3);
done63:;
    if (!(U32(load<U8>(framebase, 1128)) & 1u)) goto done64;
    value3 = load<U32>(framebase, 1120);
    if (!value3) goto done64;
    freeblock(value3);
done64:;
    value3 = framebase + 864u;
    value5 = framebase + 1296u;
    browserhooks403(value3, value5, 5.0f, 1u, 1u, 1.0f);
    value4 = framebase + 432u;
    owners563(value4, value5, value3);
    store<U64>(framebase, 32, 74079797248ull);
    store<U64>(framebase, 24, 0ull);
    store<U64>(framebase, 16, 4719772410549633024ull);
    store<U64>(framebase, 8, 1098907648ull);
    store<U64>(framebase, 0, 1065353216ull);
    value3 = browserhooks624(value4, framebase);
    if (load<U8>(value3, 416)) {
        value5 = load<U32>(value3, 408);
        if (!value5) goto done66;
        value4 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value4 - 1u));
        if (value4 != 1u) goto done66;
        indirect371((value5 + 4u));
        freeblock(value5);
    done66:;
        store<U8>(value3, 416, 0u);
    }
    if (load<U8>(value3, 424)) {
        value5 = load<U32>(value3, 420);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(value3, 420, 4294967295u);
        }
        store<U8>(value3, 424, 0u);
    }
    store<U64>(framebase, 32, 78374764544ull);
    store<U64>(framebase, 24, 0ull);
    store<U64>(framebase, 16, 1058642330ull);
    store<U64>(framebase, 8, 0ull);
    store<U64>(framebase, 0, 1058642330ull);
    value5 = browserhooks624(value3, framebase);
    if (load<U8>(value3, 416)) {
        value4 = load<U32>(value5, 408);
        if (!value4) goto done70;
        value6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value6 - 1u));
        if (value6 != 1u) goto done70;
        indirect371((value4 + 4u));
        freeblock(value4);
    done70:;
        store<U8>(value3, 416, 0u);
    }
    if (load<U8>(value3, 424)) {
        value4 = load<U32>(value3, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(value3, 420, 4294967295u);
        }
        store<U8>(value3, 424, 0u);
    }
    if (!U32(load<U8>((framebase + 1288u), 0u))) goto done73;
    value4 = load<U32>(framebase, 1284);
    if (value4 == 4294967295u) goto done73;
    releasepathid(value4);
    store<U32>(framebase, 1284, 4294967295u);
done73:;
    if (!U32(load<U8>((framebase + 1280u), 0u))) goto done74;
    value4 = load<U32>(framebase, 1272);
    if (!value4) goto done74;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done74;
    indirect371((value4 + 4u));
    freeblock(value4);
done74:;
    if (!(U32(load<U8>((framebase + 1248u), 0u)) & 1u)) goto done75;
    value4 = load<U32>((framebase + 1240u), 0u);
    if (!value4) goto done75;
    freeblock(value4);
done75:;
    if (!(U32(load<U8>((framebase + 1172u), 0u)) & 1u)) goto done76;
    value4 = load<U32>((framebase + 1164u), 0u);
    if (!value4) goto done76;
    freeblock(value4);
done76:;
    if (!(U32(load<U8>(framebase, 1128)) & 1u)) goto done77;
    value4 = load<U32>(framebase, 1120);
    if (!value4) goto done77;
    freeblock(value4);
done77:;
    if (!U32(load<U8>((framebase + 1720u), 0u))) goto done78;
    value4 = load<U32>(framebase, 1716);
    if (value4 == 4294967295u) goto done78;
    releasepathid(value4);
    store<U32>(framebase, 1716, 4294967295u);
done78:;
    if (!U32(load<U8>((framebase + 1712u), 0u))) goto done79;
    value4 = load<U32>(framebase, 1704);
    if (!value4) goto done79;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done79;
    indirect371((value4 + 4u));
    freeblock(value4);
done79:;
    if (!(U32(load<U8>((framebase + 1680u), 0u)) & 1u)) goto done80;
    value4 = load<U32>((framebase + 1672u), 0u);
    if (!value4) goto done80;
    freeblock(value4);
done80:;
    if (!(U32(load<U8>((framebase + 1604u), 0u)) & 1u)) goto done81;
    value4 = load<U32>((framebase + 1596u), 0u);
    if (!value4) goto done81;
    freeblock(value4);
done81:;
    if (!(U32(load<U8>(framebase, 1560)) & 1u)) goto done82;
    value4 = load<U32>(framebase, 1552);
    if (!value4) goto done82;
    freeblock(value4);
done82:;
    store<U8>((framebase + 1270u), 0u, 0u);
    store<U32>((framebase + 1240u), 0u, (framebase + 1176u));
    store<U32>((framebase + 1164u), 0u, (framebase + 1132u));
    store<U64>((framebase + 1244u), 0u, 137438953472ull);
    store<U64>((framebase + 1168u), 0u, 274877906944ull);
    store<U8>((framebase + 1288u), 0u, 0u);
    value4 = framebase + 1280u;
    store<U8>(value4, 0, 0u);
    store<U16>(framebase, 1268, 0u);
    store<U32>(framebase, 1264, 4294967295u);
    store<U16>(framebase, 1252, 0u);
    store<U64>(framebase, 1124, 274877906944ull);
    store<U8>(framebase, 1284, 0u);
    store<U8>(framebase, 1272, 0u);
    store<U64>(framebase, 1256, 4ull);
    value6 = framebase + 864u;
    store<U32>(framebase, 1120, value6);
    store<U64>(framebase, 1304, 4715268810954768384ull);
    store<U64>(framebase, 1296, 13938640849957027840ull);
    word0 = value6;
    value6 = framebase + 1296u;
    word0 = mathusers483(word0, value6, 0.0f, 180.0f);
    value6 = mathusers483(word0, value6, 180.0f, 180.0f);
    if (load<U8>(value4, 0)) {
        value4 = load<U32>(framebase, 1272);
        if (!value4) goto done84;
        value8 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value8 - 1u));
        if (value8 != 1u) goto done84;
        indirect371((value4 + 4u));
        freeblock(value4);
    done84:;
        store<U8>(framebase, 1280, 0u);
    }
    if (load<U8>(framebase, 1288)) {
        value4 = load<U32>(framebase, 1284);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(framebase, 1284, 4294967295u);
        }
        store<U8>(framebase, 1288, 0u);
    }
    browserhooks403(framebase, value5, 5.0f, 1u, 1u, 1.0f);
    owners768((framebase + 1296u), value6, framebase);
    if (!load<U8>(framebase, 424)) goto done87;
    value4 = load<U32>(framebase, 420);
    if (value4 == 4294967295u) goto done87;
    releasepathid(value4);
    store<U32>(framebase, 420, 4294967295u);
done87:;
    if (!load<U8>(framebase, 416)) goto done88;
    value4 = load<U32>(framebase, 408);
    if (!value4) goto done88;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done88;
    indirect371((value4 + 4u));
    freeblock(value4);
done88:;
    if (!(U32(load<U8>(framebase, 384)) & 1u)) goto done89;
    value4 = load<U32>(framebase, 376);
    if (!value4) goto done89;
    freeblock(value4);
done89:;
    if (!(U32(load<U8>(framebase, 308)) & 1u)) goto done90;
    value4 = load<U32>(framebase, 300);
    if (!value4) goto done90;
    freeblock(value4);
done90:;
    if (!(U32(load<U8>(framebase, 264)) & 1u)) goto done91;
    value4 = load<U32>(framebase, 256);
    if (!value4) goto done91;
    freeblock(value4);
done91:;
    if (!load<U8>(framebase, 1288)) goto done92;
    value4 = load<U32>(framebase, 1284);
    if (value4 == 4294967295u) goto done92;
    releasepathid(value4);
    store<U32>(framebase, 1284, 4294967295u);
done92:;
    if (!load<U8>(framebase, 1280)) goto done93;
    value4 = load<U32>(framebase, 1272);
    if (!value4) goto done93;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done93;
    indirect371((value4 + 4u));
    freeblock(value4);
done93:;
    if (!(U32(load<U8>(framebase, 1248)) & 1u)) goto done94;
    value4 = load<U32>(framebase, 1240);
    if (!value4) goto done94;
    freeblock(value4);
done94:;
    if (!(U32(load<U8>(framebase, 1172)) & 1u)) goto done95;
    value4 = load<U32>(framebase, 1164);
    if (!value4) goto done95;
    freeblock(value4);
done95:;
    if (!(U32(load<U8>(framebase, 1128)) & 1u)) goto done96;
    value4 = load<U32>(framebase, 1120);
    if (!value4) goto done96;
    freeblock(value4);
done96:;
    owners563(6558820u, value5, (framebase + 1296u));
    if (!U32(load<U8>((framebase + 1720u), 0u))) goto done97;
    value4 = load<U32>(framebase, 1716);
    if (value4 == 4294967295u) goto done97;
    releasepathid(value4);
    store<U32>(framebase, 1716, 4294967295u);
done97:;
    if (!U32(load<U8>((framebase + 1712u), 0u))) goto done98;
    value4 = load<U32>(framebase, 1704);
    if (!value4) goto done98;
    value6 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value6 - 1u));
    if (value6 != 1u) goto done98;
    indirect371((value4 + 4u));
    freeblock(value4);
done98:;
    if (!(U32(load<U8>((framebase + 1680u), 0u)) & 1u)) goto done99;
    value4 = load<U32>((framebase + 1672u), 0u);
    if (!value4) goto done99;
    freeblock(value4);
done99:;
    if (!(U32(load<U8>((framebase + 1604u), 0u)) & 1u)) goto done100;
    value4 = load<U32>((framebase + 1596u), 0u);
    if (!value4) goto done100;
    freeblock(value4);
done100:;
    if (!(U32(load<U8>(framebase, 1560)) & 1u)) goto done101;
    value4 = load<U32>(framebase, 1552);
    if (!value4) goto done101;
    freeblock(value4);
done101:;
    if (!load<U8>(value3, 424)) goto done102;
    value4 = load<U32>(value3, 420);
    if (value4 == 4294967295u) goto done102;
    releasepathid(value4);
    store<U32>(value3, 420, 4294967295u);
done102:;
    if (!load<U8>(value3, 416)) goto done103;
    value3 = load<U32>(value5, 408);
    if (!value3) goto done103;
    value4 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value4 - 1u));
    if (value4 != 1u) goto done103;
    indirect371((value3 + 4u));
    freeblock(value3);
done103:;
    if (!(U32(load<U8>(value5, 384)) & 1u)) goto done104;
    value3 = load<U32>(value5, 376);
    if (!value3) goto done104;
    freeblock(value3);
done104:;
    if (!(U32(load<U8>(value5, 308)) & 1u)) goto done105;
    value3 = load<U32>(value5, 300);
    if (!value3) goto done105;
    freeblock(value3);
done105:;
    if (!(U32(load<U8>(value5, 264)) & 1u)) goto done106;
    value3 = load<U32>(value5, 256);
    if (!value3) goto done106;
    freeblock(value3);
done106:;
    clientmem::popframe(framebase, 1728);
    store<U8>(6559248u, 0, 1u);
branch46:;
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 474, 255u);
    store<U16>(frame, 472, 65535u);
    store<U16>(frame, 12, 65535u);
    setfillcolor((frame + 232u), (frame + 12u));
    scratch1 = owners382(6558820u);
    if (load<U32>(scratch1, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(scratch1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6559208u, 0)));
    }
    scratch1 = frame + 232u;
    word0 = copymemory(scratch1, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715820u, scratch1);
    word0 = load<U32>(5715828u, 0);
    value5 = (word0 + (load<U32>(5715820u, 0) * 240u)) - 240u;
    value4 = load<U32>(frame, 460);
    if (value4 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done109;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done109;
    scratch1 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, scratch1);
    goto done108;
done109:;
    scratch1 = load<U32>(frame, 428);
done108:;
    if (scratch1) {
        store<U32>(scratch1, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value4);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715840u, 0);
    value10 = load<F32>(5715832u, 0);
    value13 = load<F32>(value5, 232);
    value16 = load<F32>(5715844u, 0);
    value12 = load<F32>(5715836u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value11 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value11 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value11 * 0.0f;
    value11 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value11 + value15)));
    store<F32>(input, 8, (value21 + ((value11 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value11 * 0.0f) + value15)));
    value11 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value11 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value11 * 0.0f;
    value11 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value11 + value15)));
    store<F32>(input, 12, (value21 + ((value11 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value11 * 0.0f) + value15)));
    scratch1 = load<U8>(input, 177);
    if (scratch1) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value11 = value16 - value12;
    value16 = value13 * value11;
    value17 = value17 - value10;
    value13 = value17 * value13;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value4 = 0u;
        if (load<U32>(value5, 228) != 4294967295u) {
            value4 = load<U32>(value5, 224);
            value3 = load<U32>(value5, 220);
        }
        value7 = frame + 232u;
        newcanvas(value7, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value4) > 1) ? value4 : 1u));
        resetcanvas(value7);
        if (load<U32>(value5, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value5, 228));
            store<F64>(value5, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value5 = load<U8>(input, 219);
        value23 = F64(value5) / 255.0;
        if (value23 != 1.0) {
            value23 = value23 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value23, 1.0);
            value23 = U32(value23 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value23);
            setopacity(load<U32>(frame, 460), F32(value23));
            word1 = load<U8>(input, 219);
            goto done121;
        }
        word1 = value5;
    done121:;
        value5 = word1 & 255u;
        if (value5) {
            value14 = F32((255.0 / F64(value5)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done123;
            }
            word1 = 0u;
        done123:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done125;
            }
            word2 = 0u;
        done125:;
            value5 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done127;
            }
            word1 = 0u;
        done127:;
            word1 = word1 | value5;
            goto done122;
        }
        word1 = 0u;
    done122:;
        value5 = word1;
        value7 = word1 >> 16;
        store<U8>(word0, 10, value7);
        store<U16>(frame, 472, value5);
        store<U16>(frame, 8, value5);
        store<U8>(frame, 474, value7);
        value5 = frame + 232u;
        setfillcolor(value5, (frame + 8u));
        applytransform(value5);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value4)));
        if (load<U32>(frame, 460) == 4294967295u) goto done114;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value13, value16, value10, value12, value17, value11);
        store<F64>(frame, 440, clockms());
        value4 = load<U32>(frame, 460);
        if (value4 == 4294967295u) goto done114;
        value5 = load<U32>(frame, 432);
        if (value5) {
            store<U32>(value5, 196, load<U32>(frame, 428));
            goto done116;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done116;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done115;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done113;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value13, value16, value10, value12, value17, value11);
    store<F64>(value5, 208, clockms());
    goto done113;
done116:;
    value3 = load<U32>(frame, 428);
done115:;
    if (value3) {
        store<U32>(value3, 200, value5);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value4);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done114:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done113:;
    if (scratch1 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, scratch1);
        setcomposite(load<U32>(input, 228), scratch1);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7100
void paths7100(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 real0, real1, real2;
    F64 value22 = 0, value23 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5716212u, 0)) {
        store<U64>(5716201u, 0, 0ull);
        store<U64>(5716196u, 0, 0ull);
        store<U64>(5716188u, 0, 0ull);
        store<U64>(5716180u, 0, 0ull);
        store<U8>(5716212u, 0, 1u);
    }
    real0 = load<F32>(5716192u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716196u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716200u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716204u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716208u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716200u, 0, 4740038608911073280ull);
        store<U64>(5716192u, 0, 13963410647913332736ull);
        word0 = 5716208u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716180u, 0);
        if (value3) {
            value2 = load<U32>(5716188u, 0);
            value5 = value2 + (value3 * 240u);
            do {
                value4 = load<U32>(value2, 228);
                if (value4 != 4294967295u) {
                    value6 = load<U32>(value2, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value3 = load<U32>(value2, 196);
                    if (value3) {
                        store<U32>(value3, 200, value6);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value4);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value5);
        }
        store<U32>(5716180u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value17 = load<F32>(input, 12);
        value19 = load<F32>(input, 8);
        value14 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value21 = load<F32>(input, 100) * 0.0f;
    value15 = load<F32>(input, 84);
    value11 = load<F32>(input, 8);
    value14 = load<F32>(input, 92);
    value10 = load<F32>(input, 12);
    value17 = value21 + ((value15 * value11) + (value14 * value10));
    value16 = load<F32>(input, 96) * 0.0f;
    value12 = load<F32>(input, 80);
    value13 = load<F32>(input, 88);
    value19 = value16 + ((value12 * value11) + (value13 * value10));
    value11 = load<F32>(input, 0);
    value10 = load<F32>(input, 4);
    value14 = value21 + ((value15 * value11) + (value14 * value10));
    real0 = value16 + ((value12 * value11) + (value13 * value10));
done16:;
    value12 = real0;
    real0 = load<F32>(5716200u, 0);
    real0 = real0 - load<F32>(5716192u, 0);
    value11 = __builtin_fabsf(value19);
    value10 = __builtin_fabsf(value14);
    value13 = U32(value10 < value11) ? value11 : value10;
    value11 = __builtin_fabsf(value17);
    value10 = __builtin_fabsf(value12);
    value10 = U32(value10 < value11) ? value11 : value10;
    value12 = U32(value10 < value13) ? value13 : value10;
    if ((real0 * value12) < 0.5f) goto done18;
    real1 = load<F32>(5716204u, 0);
    if ((value12 * (real1 - load<F32>(5716196u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value5 = load<U32>(5716188u, 0);
    value7 = load<U32>(5716180u, 0);
    value6 = value5 + (value7 * 240u);
    value2 = value5;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value4 = value2 + 240u;
    if (value6 == value4) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value4) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value8 = load<U32>(value3, 200);
                    if (value8) {
                        store<U32>(value8, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value5 = load<U32>(value3, 196);
                    if (value5) {
                        store<U32>(value5, 200, value8);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value4);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value4;
        value4 = value2 + 240u;
        word0 = value4;
    } while (word0 != value6);
    value7 = load<U32>(5716180u, 0);
    value5 = load<U32>(5716188u, 0);
done19:;
    value7 = value5 + (value7 * 240u);
    if (value3 != value7) {
        value2 = value3;
        do {
            value6 = load<U32>(value2, 228);
            if (value6 != 4294967295u) {
                value8 = load<U32>(value2, 200);
                if (value8) {
                    store<U32>(value8, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value4 = load<U32>(value2, 196);
                if (value4) {
                    store<U32>(value4, 200, value8);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value6);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value7);
    }
    value4 = 0u;
    store<U32>(5716180u, 0, (sdiv<S32>((value3 - value5), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value23 = F64(value12);
    value22 = value23 * 1.1;
    value3 = load<U32>(5716180u, 0);
    if (value3) {
        value2 = load<U32>(5716188u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value23 * 1.4286));
        value10 = F32((value23 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value22 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value5) goto done41;
            if (S32(value3) > S32(value4)) goto done41;
            if (value3 != value4) goto done40;
            if (!U32(value13 > load<F32>(value5, 232))) goto done40;
        done41:;
            value5 = value2;
            value4 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value5) goto done37;
    }
    value11 = load<F32>(5716196u, 0);
    value10 = load<F32>(5716204u, 0);
    value13 = F32(value22);
    store<F32>(frame, 464, value13);
    value10 = __builtin_ceilf(((value10 - value11) * value13));
    real0 = value10;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value4 = frame + 232u;
    word0 = value4;
    real1 = load<F32>(5716200u, 0);
    real1 = (real1 - load<F32>(5716192u, 0)) * value13;
    value10 = __builtin_ceilf(real1);
    real1 = value10;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value4);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value4, 184u);
    value10 = load<F32>(frame, 252);
    value16 = load<F32>(frame, 236);
    value12 = value16 * 0.0f;
    value13 = load<F32>(frame, 244);
    value11 = value13 * 0.0f;
    value19 = value10 + (value12 + value11);
    value10 = value10 * 0.0f;
    value18 = load<F32>(frame, 464);
    value20 = value10 + ((value16 * value18) + value11);
    value21 = -load<F32>(5716192u, 0);
    value17 = value10 + (value12 + (value18 * value13));
    value15 = load<F32>(5716196u, 0);
    store<F32>(frame, 252, (value19 + ((value20 * value21) - (value17 * value15))));
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 280, 1u);
    value10 = load<F32>(frame, 248);
    value14 = load<F32>(frame, 232);
    value16 = value14 * 0.0f;
    value12 = load<F32>(frame, 240);
    value11 = value12 * 0.0f;
    value13 = value10 + (value16 + value11);
    value10 = value10 * 0.0f;
    value14 = value10 + ((value14 * value18) + value11);
    value12 = value10 + (value16 + (value18 * value12));
    store<F32>(frame, 248, (value13 + ((value14 * value21) - (value15 * value12))));
    value11 = value19 * 0.0f;
    store<F32>(frame, 244, (value11 + ((value20 * 0.0f) + value17)));
    value10 = value13 * 0.0f;
    store<F32>(frame, 240, (value10 + ((value14 * 0.0f) + value12)));
    store<F32>(frame, 236, (value11 + (value20 + (value17 * 0.0f))));
    store<F32>(frame, 232, (value10 + (value14 + (value12 * 0.0f))));
    store<U16>(frame, 12, 65535u);
    store<U8>(frame, 474, 255u);
    store<U16>(frame, 472, 65535u);
    setfillcolor(value4, (frame + 12u));
    beginpath(load<U32>(frame, 460));
    applytransform(value4);
    arcpath(load<U32>(frame, 460), 0.0f, 0.0f, 20.0f, 0.0f, 6.2831854820251465f, 0u);
    applytransform(value4);
    arcpath(load<U32>(frame, 460), 0.0f, 0.0f, 16.0f, 0.0f, 6.2831854820251465f, 1u);
    fillpath(load<U32>(frame, 460));
    word0 = copymemory(value4, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5716180u, value4);
    word0 = load<U32>(5716188u, 0);
    value5 = (word0 + (load<U32>(5716180u, 0) * 240u)) - 240u;
    value3 = load<U32>(frame, 460);
    if (value3 == 4294967295u) goto done37;
    value4 = load<U32>(frame, 432);
    if (value4) {
        store<U32>(value4, 196, load<U32>(frame, 428));
        goto done47;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done47;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done46;
done47:;
    value2 = load<U32>(frame, 428);
done46:;
    if (value2) {
        store<U32>(value2, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value3);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value19 = load<F32>(5716200u, 0);
    value18 = load<F32>(5716192u, 0);
    value17 = load<F32>(value5, 232);
    value21 = load<F32>(5716204u, 0);
    value20 = load<F32>(5716196u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value15 = load<F32>(input, 0);
    value14 = value15 * 0.0f;
    value16 = load<F32>(input, 8);
    value11 = value16 * 0.0f;
    value12 = value10 + (value14 + value11);
    value13 = value12 * 0.0f;
    value10 = value10 * 0.0f;
    value15 = value10 + (value15 + value11);
    value11 = value10 + (value14 + value16);
    value10 = value11 * 0.0f;
    store<F32>(input, 0, (value13 + (value15 + value10)));
    store<F32>(input, 8, (value13 + ((value15 * -0.0f) + value11)));
    store<F32>(input, 16, (value12 + ((value15 * 0.0f) + value10)));
    value10 = load<F32>(input, 20);
    value15 = load<F32>(input, 4);
    value14 = value15 * 0.0f;
    value16 = load<F32>(input, 12);
    value11 = value16 * 0.0f;
    value12 = value10 + (value14 + value11);
    value13 = value12 * 0.0f;
    value10 = value10 * 0.0f;
    value15 = value10 + (value15 + value11);
    value11 = value10 + (value14 + value16);
    value10 = value11 * 0.0f;
    store<F32>(input, 4, (value13 + (value15 + value10)));
    store<F32>(input, 12, (value13 + ((value15 * -0.0f) + value11)));
    store<F32>(input, 20, (value12 + ((value15 * 0.0f) + value10)));
    value6 = load<U8>(input, 177);
    if (value6) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value14 = value21 - value20;
    value16 = value17 * value14;
    value12 = value19 - value18;
    value13 = value12 * value17;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value4 = 0u;
        if (load<U32>(value5, 228) != 4294967295u) {
            value4 = load<U32>(value5, 224);
            value3 = load<U32>(value5, 220);
        }
        value2 = frame + 232u;
        newcanvas(value2, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value4) > 1) ? value4 : 1u));
        resetcanvas(value2);
        if (load<U32>(value5, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value5, 228));
            store<F64>(value5, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value2 = load<U8>(input, 219);
        value22 = F64(value2) / 255.0;
        if (value22 != 1.0) {
            value22 = value22 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value22, 1.0);
            value22 = U32(value22 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value22);
            setopacity(load<U32>(frame, 460), F32(value22));
            word1 = load<U8>(input, 219);
            goto done59;
        }
        word1 = value2;
    done59:;
        value2 = word1 & 255u;
        if (value2) {
            value11 = F32((255.0 / F64(value2)));
            value10 = value11 * F32(U32(load<U8>(input, 217)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done61;
            }
            word1 = 0u;
        done61:;
            word1 = word1 << 8;
            value10 = value11 * F32(U32(load<U8>(input, 218)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real2 = value10;
            if (U32(real2 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done63;
            }
            word2 = 0u;
        done63:;
            value2 = word1 | (word2 << 16);
            value10 = value11 * F32(U32(load<U8>(input, 216)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done65;
            }
            word1 = 0u;
        done65:;
            word1 = word1 | value2;
            goto done60;
        }
        word1 = 0u;
    done60:;
        value5 = word1;
        value2 = word1 >> 16;
        store<U8>(word0, 10, value2);
        store<U16>(frame, 472, value5);
        store<U16>(frame, 8, value5);
        store<U8>(frame, 474, value2);
        value2 = frame + 232u;
        setfillcolor(value2, (frame + 8u));
        applytransform(value2);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value4)));
        if (load<U32>(frame, 460) == 4294967295u) goto done52;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value13, value16, value18, value20, value12, value14);
        store<F64>(frame, 440, clockms());
        value2 = load<U32>(frame, 460);
        if (value2 == 4294967295u) goto done52;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done54;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done54;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done53;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done51;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value13, value16, value18, value20, value12, value14);
    store<F64>(value5, 208, clockms());
    goto done51;
done54:;
    value3 = load<U32>(frame, 428);
done53:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value2);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done52:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done51:;
    if (value6 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value6);
        setcomposite(load<U32>(input, 228), value6);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7101
void paths7101(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U32 word3;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, real0, real1, real2;
    F64 value23 = 0, value24 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(528);
    if (!load<U8>(5716176u, 0)) {
        store<U64>(5716165u, 0, 0ull);
        store<U64>(5716160u, 0, 0ull);
        store<U64>(5716152u, 0, 0ull);
        store<U64>(5716144u, 0, 0ull);
        store<U8>(5716176u, 0, 1u);
    }
    real0 = load<F32>(5716156u, 0) + 30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716160u, 0) + 30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716164u, 0) + -30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716168u, 0) + -30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716172u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716164u, 0, 4751297607982120960ull);
        store<U64>(5716156u, 0, 13974669646984380416ull);
        word0 = 5716172u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716144u, 0);
        if (value3) {
            value2 = load<U32>(5716152u, 0);
            value5 = value2 + (value3 * 240u);
            do {
                value4 = load<U32>(value2, 228);
                if (value4 != 4294967295u) {
                    value6 = load<U32>(value2, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value3 = load<U32>(value2, 196);
                    if (value3) {
                        store<U32>(value3, 200, value6);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value4);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value5);
        }
        store<U32>(5716144u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value18 = load<F32>(input, 12);
        value19 = load<F32>(input, 8);
        value13 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value17 = load<F32>(input, 100) * 0.0f;
    value16 = load<F32>(input, 84);
    value11 = load<F32>(input, 8);
    value13 = load<F32>(input, 92);
    value10 = load<F32>(input, 12);
    value18 = value17 + ((value16 * value11) + (value13 * value10));
    value15 = load<F32>(input, 96) * 0.0f;
    value14 = load<F32>(input, 80);
    value12 = load<F32>(input, 88);
    value19 = value15 + ((value14 * value11) + (value12 * value10));
    value11 = load<F32>(input, 0);
    value10 = load<F32>(input, 4);
    value13 = value17 + ((value16 * value11) + (value13 * value10));
    real0 = value15 + ((value14 * value11) + (value12 * value10));
done16:;
    value14 = real0;
    real0 = load<F32>(5716164u, 0);
    real0 = real0 - load<F32>(5716156u, 0);
    value11 = __builtin_fabsf(value19);
    value10 = __builtin_fabsf(value13);
    value12 = U32(value10 < value11) ? value11 : value10;
    value11 = __builtin_fabsf(value18);
    value10 = __builtin_fabsf(value14);
    value10 = U32(value10 < value11) ? value11 : value10;
    value14 = U32(value10 < value12) ? value12 : value10;
    if ((real0 * value14) < 0.5f) goto done18;
    real1 = load<F32>(5716168u, 0);
    if ((value14 * (real1 - load<F32>(5716160u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value5 = load<U32>(5716152u, 0);
    value7 = load<U32>(5716144u, 0);
    value6 = value5 + (value7 * 240u);
    value2 = value5;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value4 = value2 + 240u;
    if (value6 == value4) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value4) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value8 = load<U32>(value3, 200);
                    if (value8) {
                        store<U32>(value8, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value5 = load<U32>(value3, 196);
                    if (value5) {
                        store<U32>(value5, 200, value8);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value4);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value4;
        value4 = value2 + 240u;
        word0 = value4;
    } while (word0 != value6);
    value7 = load<U32>(5716144u, 0);
    value5 = load<U32>(5716152u, 0);
done19:;
    value7 = value5 + (value7 * 240u);
    if (value3 != value7) {
        value2 = value3;
        do {
            value6 = load<U32>(value2, 228);
            if (value6 != 4294967295u) {
                value8 = load<U32>(value2, 200);
                if (value8) {
                    store<U32>(value8, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value4 = load<U32>(value2, 196);
                if (value4) {
                    store<U32>(value4, 200, value8);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value6);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value7);
    }
    value4 = 0u;
    store<U32>(5716144u, 0, (sdiv<S32>((value3 - value5), 240u)));
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 4575657221408423936ull);
    store<U16>(frame, 308, 0u);
    store<U64>(frame, 352, 4575657221408423936ull);
    store<U64>(frame, 336, 0ull);
    store<U64>(frame, 328, 4575657221408423936ull);
    store<U64>(frame, 300, 1065353216ull);
    store<U8>(frame, 296, 0u);
    store<U32>(frame, 292, 0u);
    store<U8>(frame, 288, 1u);
    store<U64>(frame, 264, 1065353216ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 4575657221408423936ull);
    store<U64>(frame, 240, 1065353216ull);
    store<U64>(frame, 344, 1065353216ull);
    store<U64>(frame, 320, 1065353216ull);
    store<U16>(frame, 316, 0u);
    store<U32>(frame, 312, 1092616192u);
    store<U64>(frame, 368, 0ull);
    store<U64>(frame, 360, 0ull);
    store<U16>(frame, 428, 256u);
    store<U8>(frame, 396, 0u);
    store<U32>(frame, 424, 1148846080u);
    store<U64>(frame, 376, 18446744073709551615ull);
    store<U64>(frame, 436, 0ull);
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 417, 0u);
    store<U64>(frame, 408, 4607182418800017408ull);
    store<U32>(frame, 400, 0u);
    store<U8>(frame, 388, 0u);
    store<U8>(frame, 384, 0u);
    time_ms = clockms();
    store<U8>(frame, 476, value9);
    store<U64>(frame, 464, 18446744069414584321ull);
    store<U64>(frame, 456, 4294967296ull);
    store<F64>(frame, 448, time_ms);
    store<F32>(frame, 472, value14);
    value24 = F64(value14);
    value23 = value24 * 1.1;
    value3 = load<U32>(5716144u, 0);
    if (value3) {
        value2 = load<U32>(5716152u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value24 * 1.4286));
        value10 = F32((value24 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value12 = load<F32>(value2, 232);
            real0 = value12;
            if (real0 < value10) goto done40;
            if (value11 < value12) goto done40;
            value3 = U32(U32(value12 >= value14) ? U32(U32(value23 >= F64(value12)) ? 2u : 1u) : 0u);
            if (!value5) goto done41;
            if (S32(value3) > S32(value4)) goto done41;
            if (value3 != value4) goto done40;
            if (!U32(value12 > load<F32>(value5, 232))) goto done40;
        done41:;
            value5 = value2;
            value4 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value5) goto done37;
    }
    value11 = load<F32>(5716160u, 0);
    value10 = load<F32>(5716168u, 0);
    value12 = F32(value23);
    store<F32>(frame, 472, value12);
    value10 = __builtin_ceilf(((value10 - value11) * value12));
    real0 = value10;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value4 = frame + 240u;
    word0 = value4;
    real1 = load<F32>(5716164u, 0);
    real1 = (real1 - load<F32>(5716156u, 0)) * value12;
    value10 = __builtin_ceilf(real1);
    real1 = value10;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value4);
    store<U8>(frame, 432, U32(load<U8>(frame, 476)));
    savecanvas(load<U32>(frame, 468));
    copydest = copymemory(((frame + 48u) | 4u), value4, 184u);
    value10 = load<F32>(frame, 260);
    value13 = load<F32>(frame, 244);
    value15 = value13 * 0.0f;
    value14 = load<F32>(frame, 252);
    value12 = value14 * 0.0f;
    value11 = value10 + (value15 + value12);
    value10 = value10 * 0.0f;
    value22 = load<F32>(frame, 472);
    value17 = value10 + ((value13 * value22) + value12);
    value21 = -load<F32>(5716156u, 0);
    value12 = value10 + (value15 + (value22 * value14));
    value16 = load<F32>(5716160u, 0);
    value13 = value11 + ((value17 * value21) - (value12 * value16));
    value10 = value11 * 0.0f;
    value15 = value10 + (value17 + (value12 * 0.0f));
    value14 = value15 * 0.0f;
    value12 = value10 + ((value17 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    value18 = value13 + (value14 + value11);
    value10 = value13 * 0.0f;
    value19 = value10 + ((value15 * 1.2000000476837158f) + value11);
    value17 = value19 * 0.0f;
    value20 = value10 + (value14 + (value12 * 1.2000000476837158f));
    store<F32>(frame, 260, (value18 + (value17 + (value20 * 5.0f))));
    store<U8>(frame, 288, 1u);
    value10 = load<F32>(frame, 256);
    value13 = load<F32>(frame, 240);
    value15 = value13 * 0.0f;
    value14 = load<F32>(frame, 248);
    value12 = value14 * 0.0f;
    value11 = value10 + (value15 + value12);
    value10 = value10 * 0.0f;
    value13 = value10 + ((value13 * value22) + value12);
    value15 = value10 + (value15 + (value22 * value14));
    value14 = value11 + ((value13 * value21) - (value16 * value15));
    value10 = value11 * 0.0f;
    value12 = value10 + (value13 + (value15 * 0.0f));
    value16 = value12 * 0.0f;
    value13 = value10 + ((value13 * 0.0f) + value15);
    value11 = value13 * 0.0f;
    value15 = value14 + (value16 + value11);
    value10 = value14 * 0.0f;
    value14 = value10 + ((value12 * 1.2000000476837158f) + value11);
    value12 = value14 * 0.0f;
    value13 = value10 + (value16 + (value13 * 1.2000000476837158f));
    store<F32>(frame, 256, (value15 + (value12 + (value13 * 5.0f))));
    value11 = value18 * 0.0f;
    store<F32>(frame, 252, (value11 + (value17 + value20)));
    value10 = value15 * 0.0f;
    store<F32>(frame, 248, (value10 + (value12 + value13)));
    store<F32>(frame, 244, (value11 + (value19 + (value20 * 0.0f))));
    store<F32>(frame, 240, (value10 + (value14 + (value13 * 0.0f))));
    if (!load<U8>(6561856u, 0)) {
        initpetals();
        initpetals();
        value2 = load<U32>(5716968u, 0);
        store<U64>(frame, 489, 0ull);
        store<U8>(frame, 504, 0u);
        store<U32>(frame, 500, 0u);
        store<U16>(frame, 480, 17u);
        store<U64>(frame, 482, 0ull);
        store<U32>(6561852u, 0, (reinterpret_cast<U32(*)(U32)>(value2)((frame + 480u))));
        store<U8>(6561856u, 0, 1u);
    }
    store<U64>(frame, 488, 72057598332895232ull);
    store<U8>(frame, 508, 0u);
    store<U64>(frame, 480, 0ull);
    store<U64>(frame, 500, 0ull);
    store<U8>(frame, 496, 0u);
    store<U8>(frame, 520, 1u);
    store<U64>(frame, 512, 0ull);
    value2 = load<U32>(6561852u, 0);
    word0 = value2;
    value4 = frame + 240u;
    word1 = value4;
    word2 = frame + 480u;
    word3 = load<U32>(value2, 0);
    word3 = load<U32>(word3, 168);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    word0 = copymemory(value4, copydest, 178u);
    beginpath(load<U32>(frame, 468));
    restorecanvas(load<U32>(frame, 468));
    browserhooks532(5716144u, value4);
    word0 = load<U32>(5716152u, 0);
    value5 = (word0 + (load<U32>(5716144u, 0) * 240u)) - 240u;
    value3 = load<U32>(frame, 468);
    if (value3 == 4294967295u) goto done37;
    value4 = load<U32>(frame, 440);
    if (value4) {
        store<U32>(value4, 196, load<U32>(frame, 436));
        goto done48;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done48;
    value2 = load<U32>(frame, 436);
    store<U32>(clientmem::activehead, 0, value2);
    goto done47;
done48:;
    value2 = load<U32>(frame, 436);
done47:;
    if (value2) {
        store<U32>(value2, 200, value4);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value3);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
    value19 = load<F32>(5716164u, 0);
    value20 = load<F32>(5716156u, 0);
    value18 = load<F32>(value5, 232);
    value17 = load<F32>(5716168u, 0);
    value21 = load<F32>(5716160u, 0);
    store<U64>((frame + 64u), 0u, load<U64>(input, 16));
    store<U64>(frame, 56, load<U64>(input, 8));
    store<U64>(frame, 48, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value16 = load<F32>(input, 0);
    value13 = value16 * 0.0f;
    value15 = load<F32>(input, 8);
    value11 = value15 * 0.0f;
    value14 = value10 + (value13 + value11);
    value12 = value14 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value13 + value15);
    value10 = value11 * 0.0f;
    store<F32>(input, 0, (value12 + (value16 + value10)));
    store<F32>(input, 8, (value12 + ((value16 * -0.0f) + value11)));
    store<F32>(input, 16, (value14 + ((value16 * 0.0f) + value10)));
    value10 = load<F32>(input, 20);
    value16 = load<F32>(input, 4);
    value13 = value16 * 0.0f;
    value15 = load<F32>(input, 12);
    value11 = value15 * 0.0f;
    value14 = value10 + (value13 + value11);
    value12 = value14 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value13 + value15);
    value10 = value11 * 0.0f;
    store<F32>(input, 4, (value12 + (value16 + value10)));
    store<F32>(input, 12, (value12 + ((value16 * -0.0f) + value11)));
    store<F32>(input, 20, (value14 + ((value16 * 0.0f) + value10)));
    value6 = load<U8>(input, 177);
    if (value6) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value13 = value17 - value21;
    value15 = value18 * value13;
    value14 = value19 - value20;
    value12 = value14 * value18;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 280, 0ull);
        store<U64>(frame, 272, 4575657221408423936ull);
        value3 = 0u;
        store<U16>(frame, 308, 0u);
        store<U64>(frame, 352, 4575657221408423936ull);
        store<U64>(frame, 336, 0ull);
        store<U64>(frame, 328, 4575657221408423936ull);
        store<U64>(frame, 300, 1065353216ull);
        store<U8>(frame, 296, 0u);
        store<U32>(frame, 292, 0u);
        store<U8>(frame, 288, 1u);
        store<U64>(frame, 264, 1065353216ull);
        store<U64>(frame, 256, 0ull);
        store<U64>(frame, 248, 4575657221408423936ull);
        store<U64>(frame, 240, 1065353216ull);
        store<U64>(frame, 344, 1065353216ull);
        store<U64>(frame, 320, 1065353216ull);
        store<U16>(frame, 316, 0u);
        store<U32>(frame, 312, 1092616192u);
        store<U64>(frame, 368, 0ull);
        store<U64>(frame, 360, 0ull);
        store<U16>(frame, 428, 256u);
        store<U8>(frame, 396, 0u);
        store<U32>(frame, 424, 3212836864u);
        store<U64>(frame, 376, 18446744073709551615ull);
        store<U64>(frame, 436, 0ull);
        store<U8>(frame, 432, 0u);
        store<U8>(frame, 417, 0u);
        store<U64>(frame, 408, 4607182418800017408ull);
        store<U32>(frame, 400, 0u);
        store<U8>(frame, 388, 0u);
        store<U8>(frame, 384, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 464, 18446744069414584321ull);
        store<U64>(frame, 456, 4294967296ull);
        store<F64>(frame, 448, time_ms2);
        value4 = 0u;
        if (load<U32>(value5, 228) != 4294967295u) {
            value4 = load<U32>(value5, 224);
            value3 = load<U32>(value5, 220);
        }
        value2 = frame + 240u;
        newcanvas(value2, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value4) > 1) ? value4 : 1u));
        resetcanvas(value2);
        if (load<U32>(value5, 228) != 4294967295u) {
            applytransform((frame + 240u));
            word0 = load<U32>(frame, 468);
            drawcanvasorigin(word0, load<U32>(value5, 228));
            store<F64>(value5, 208, clockms());
        }
        if (U32(load<U8>(frame, 417)) != 2u) {
            store<U8>(frame, 417, 2u);
            setcomposite(load<U32>(frame, 468), 2u);
        }
        word0 = frame;
        value2 = load<U8>(input, 219);
        value23 = F64(value2) / 255.0;
        if (value23 != 1.0) {
            value23 = value23 * load<F64>(frame, 408);
            minimum = __builtin_wasm_min_f64(value23, 1.0);
            value23 = U32(value23 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 408, value23);
            setopacity(load<U32>(frame, 468), F32(value23));
            word1 = load<U8>(input, 219);
            goto done60;
        }
        word1 = value2;
    done60:;
        value2 = word1 & 255u;
        if (value2) {
            value11 = F32((255.0 / F64(value2)));
            value10 = value11 * F32(U32(load<U8>(input, 217)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done62;
            }
            word1 = 0u;
        done62:;
            word1 = word1 << 8;
            value10 = value11 * F32(U32(load<U8>(input, 218)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real2 = value10;
            if (U32(real2 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done64;
            }
            word2 = 0u;
        done64:;
            value2 = word1 | (word2 << 16);
            value10 = value11 * F32(U32(load<U8>(input, 216)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done66;
            }
            word1 = 0u;
        done66:;
            word1 = word1 | value2;
            goto done61;
        }
        word1 = 0u;
    done61:;
        value5 = word1;
        value2 = word1 >> 16;
        store<U8>(word0, 14, value2);
        store<U16>(frame, 480, value5);
        store<U16>(frame, 12, value5);
        store<U8>(frame, 482, value2);
        value2 = frame + 240u;
        setfillcolor(value2, (frame + 12u));
        applytransform(value2);
        fillrect(load<U32>(frame, 468), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value4)));
        if (load<U32>(frame, 468) == 4294967295u) goto done53;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 468), 0.0f, 0.0f, value12, value15, value20, value21, value14, value13);
        store<F64>(frame, 448, clockms());
        value2 = load<U32>(frame, 468);
        if (value2 == 4294967295u) goto done53;
        value4 = load<U32>(frame, 440);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 436));
            goto done55;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done55;
        value3 = load<U32>(frame, 436);
        store<U32>(clientmem::activehead, 0, value3);
        goto done54;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done52;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value12, value15, value20, value21, value14, value13);
    store<F64>(value5, 208, clockms());
    goto done52;
done55:;
    value3 = load<U32>(frame, 436);
done54:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value2);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done53:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
done52:;
    if (value6 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value6);
        setcomposite(load<U32>(input, 228), value6);
    }
    store<U64>(input, 0, load<U64>(frame, 48));
    store<U64>(input, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(input, 8, load<U64>(frame, 56));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 528);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7102
void paths7102(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5716140u, 0)) {
        store<U64>(5716129u, 0, 0ull);
        store<U64>(5716124u, 0, 0ull);
        store<U64>(5716116u, 0, 0ull);
        store<U64>(5716108u, 0, 0ull);
        store<U8>(5716140u, 0, 1u);
    }
    real0 = load<F32>(5716120u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716124u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716128u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716132u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716136u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716128u, 0, 4740038608911073280ull);
        store<U64>(5716120u, 0, 13963410647913332736ull);
        word0 = 5716136u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716108u, 0);
        if (value3) {
            value2 = load<U32>(5716116u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5716108u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5716128u, 0);
    real0 = real0 - load<F32>(5716120u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5716132u, 0);
    if ((value12 * (real1 - load<F32>(5716124u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5716116u, 0);
    value7 = load<U32>(5716108u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5716108u, 0);
    value4 = load<U32>(5716116u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5716108u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5716108u, 0);
    if (value3) {
        value2 = load<U32>(5716116u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5716124u, 0);
    value11 = load<F32>(5716132u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5716128u, 0);
    real1 = (real1 - load<F32>(5716120u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5716120u, 0);
    value13 = load<F32>(5716124u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 30.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 30.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 30.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 30.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.0033333334140479565f) + value16);
    value13 = value14 + (value11 + (value10 * 0.0033333334140479565f));
    store<F32>(frame, 252, (value17 + ((value12 * 0.0f) + (value13 * 0.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.0033333334140479565f) + value15);
    value10 = value19 + (value16 + (value14 * 0.0033333334140479565f));
    store<F32>(frame, 248, (value18 + ((value11 * 0.0f) + (value10 * 0.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * -0.8414709568023682f) + (value10 * 0.5403022766113281f))));
    store<F32>(frame, 236, (value16 + ((value12 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
    store<F32>(frame, 232, (value17 + ((value11 * 0.5403022766113281f) + (value10 * 0.8414709568023682f))));
    if (!load<U8>(6561848u, 0)) {
        indirect410(6561420u, 403941u);
        store<U8>(6561848u, 0, 1u);
    }
    value2 = owners382(6561420u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6561808u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5716108u, value2);
    word0 = load<U32>(5716116u, 0);
    value4 = (word0 + (load<U32>(5716108u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5716128u, 0);
    value12 = load<F32>(5716120u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5716132u, 0);
    value13 = load<F32>(5716124u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7104
void paths7104(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5716104u, 0)) {
        store<U64>(5716093u, 0, 0ull);
        store<U64>(5716088u, 0, 0ull);
        store<U64>(5716080u, 0, 0ull);
        store<U64>(5716072u, 0, 0ull);
        store<U8>(5716104u, 0, 1u);
    }
    real0 = load<F32>(5716084u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716088u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716092u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716096u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716100u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716092u, 0, 4728779609840025600ull);
        store<U64>(5716084u, 0, 13952151648842285056ull);
        word0 = 5716100u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716072u, 0);
        if (value3) {
            value2 = load<U32>(5716080u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5716072u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5716092u, 0);
    real0 = real0 - load<F32>(5716084u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5716096u, 0);
    if ((value12 * (real1 - load<F32>(5716088u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5716080u, 0);
    value7 = load<U32>(5716072u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5716072u, 0);
    value4 = load<U32>(5716080u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5716072u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5716072u, 0);
    if (value3) {
        value2 = load<U32>(5716080u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5716088u, 0);
    value11 = load<F32>(5716096u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5716092u, 0);
    real1 = (real1 - load<F32>(5716084u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5716084u, 0);
    value13 = load<F32>(5716088u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6561416u, 0)) {
        indirect410(6560988u, 321351u);
        store<U8>(6561416u, 0, 1u);
    }
    value2 = owners382(6560988u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6561376u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5716072u, value2);
    word0 = load<U32>(5716080u, 0);
    value4 = (word0 + (load<U32>(5716072u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5716092u, 0);
    value12 = load<F32>(5716084u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5716096u, 0);
    value13 = load<F32>(5716088u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7107
void paths7107(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5716032u, 0)) {
        store<U64>(5716021u, 0, 0ull);
        store<U64>(5716016u, 0, 0ull);
        store<U64>(5716008u, 0, 0ull);
        store<U64>(5716000u, 0, 0ull);
        store<U8>(5716032u, 0, 1u);
    }
    real0 = load<F32>(5716012u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716016u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716020u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716024u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716028u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716020u, 0, 4740038608911073280ull);
        store<U64>(5716012u, 0, 13963410647913332736ull);
        word0 = 5716028u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716000u, 0);
        if (value3) {
            value2 = load<U32>(5716008u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5716000u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5716020u, 0);
    real0 = real0 - load<F32>(5716012u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5716024u, 0);
    if ((value12 * (real1 - load<F32>(5716016u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5716008u, 0);
    value7 = load<U32>(5716000u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5716000u, 0);
    value4 = load<U32>(5716008u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5716000u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5716000u, 0);
    if (value3) {
        value2 = load<U32>(5716008u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5716016u, 0);
    value11 = load<F32>(5716024u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5716020u, 0);
    real1 = (real1 - load<F32>(5716012u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5716012u, 0);
    value13 = load<F32>(5716016u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 25.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 25.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 25.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 25.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6560552u, 0)) {
        indirect410(6560124u, 333944u);
        store<U8>(6560552u, 0, 1u);
    }
    value2 = owners382(6560124u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6560512u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5716000u, value2);
    word0 = load<U32>(5716008u, 0);
    value4 = (word0 + (load<U32>(5716000u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5716020u, 0);
    value12 = load<F32>(5716012u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5716024u, 0);
    value13 = load<F32>(5716016u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7108
void paths7108(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5716068u, 0)) {
        store<U64>(5716057u, 0, 0ull);
        store<U64>(5716052u, 0, 0ull);
        store<U64>(5716044u, 0, 0ull);
        store<U64>(5716036u, 0, 0ull);
        store<U8>(5716068u, 0, 1u);
    }
    real0 = load<F32>(5716048u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716052u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716056u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5716060u, 0) + -25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5716064u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5716056u, 0, 4740038608911073280ull);
        store<U64>(5716048u, 0, 13963410647913332736ull);
        word0 = 5716064u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5716036u, 0);
        if (value3) {
            value2 = load<U32>(5716044u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5716036u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5716056u, 0);
    real0 = real0 - load<F32>(5716048u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5716060u, 0);
    if ((value12 * (real1 - load<F32>(5716052u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5716044u, 0);
    value7 = load<U32>(5716036u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5716036u, 0);
    value4 = load<U32>(5716044u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5716036u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5716036u, 0);
    if (value3) {
        value2 = load<U32>(5716044u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5716052u, 0);
    value11 = load<F32>(5716060u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5716056u, 0);
    real1 = (real1 - load<F32>(5716048u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5716048u, 0);
    value13 = load<F32>(5716052u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 25.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 25.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 25.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 25.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6560984u, 0)) {
        indirect410(6560556u, 314860u);
        store<U8>(6560984u, 0, 1u);
    }
    value2 = owners382(6560556u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6560944u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5716036u, value2);
    word0 = load<U32>(5716044u, 0);
    value4 = (word0 + (load<U32>(5716036u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5716056u, 0);
    value12 = load<F32>(5716048u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5716060u, 0);
    value13 = load<F32>(5716052u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7109
void paths7109(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    U32 word3;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(528);
    if (!load<U8>(5715996u, 0)) {
        store<U64>(5715985u, 0, 0ull);
        store<U64>(5715980u, 0, 0ull);
        store<U64>(5715972u, 0, 0ull);
        store<U64>(5715964u, 0, 0ull);
        store<U8>(5715996u, 0, 1u);
    }
    real0 = load<F32>(5715976u, 0) + 30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715980u, 0) + 30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715984u, 0) + -30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715988u, 0) + -30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715992u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715984u, 0, 4751297607982120960ull);
        store<U64>(5715976u, 0, 13974669646984380416ull);
        word0 = 5715992u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715964u, 0);
        if (value3) {
            value2 = load<U32>(5715972u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715964u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value11 = load<F32>(input, 12);
        value10 = load<F32>(input, 8);
        value12 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value12 = load<F32>(input, 100) * 0.0f;
    value13 = load<F32>(input, 84);
    value10 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value11 = value12 + ((value13 * value10) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value10 = value14 + ((value15 * value10) + (value18 * value17));
    real1 = value13;
    value13 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value12 = value12 + ((real1 * value13) + (real2 * value16));
    real0 = value14 + ((value15 * value13) + (value18 * value16));
done16:;
    value13 = real0;
    real0 = load<F32>(5715984u, 0);
    real0 = real0 - load<F32>(5715976u, 0);
    value10 = __builtin_fabsf(value10);
    value12 = __builtin_fabsf(value12);
    value10 = U32(value10 > value12) ? value10 : value12;
    value11 = __builtin_fabsf(value11);
    value12 = __builtin_fabsf(value13);
    value11 = U32(value11 > value12) ? value11 : value12;
    value11 = U32(value10 > value11) ? value10 : value11;
    real1 = value11;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715988u, 0);
    if ((value11 * (real1 - load<F32>(5715980u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715972u, 0);
    value7 = load<U32>(5715964u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715964u, 0);
    value4 = load<U32>(5715972u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715964u, 0, (sdiv<S32>((value3 - value4), 240u)));
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 4575657221408423936ull);
    store<U16>(frame, 308, 0u);
    store<U64>(frame, 352, 4575657221408423936ull);
    store<U64>(frame, 336, 0ull);
    store<U64>(frame, 328, 4575657221408423936ull);
    store<U64>(frame, 300, 1065353216ull);
    store<U8>(frame, 296, 0u);
    store<U32>(frame, 292, 0u);
    store<U8>(frame, 288, 1u);
    store<U64>(frame, 264, 1065353216ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 4575657221408423936ull);
    store<U64>(frame, 240, 1065353216ull);
    store<U64>(frame, 344, 1065353216ull);
    store<U64>(frame, 320, 1065353216ull);
    store<U16>(frame, 316, 0u);
    store<U32>(frame, 312, 1092616192u);
    store<U64>(frame, 368, 0ull);
    store<U64>(frame, 360, 0ull);
    store<U16>(frame, 428, 256u);
    store<U8>(frame, 396, 0u);
    store<U32>(frame, 424, 1148846080u);
    store<U64>(frame, 376, 18446744073709551615ull);
    store<U64>(frame, 436, 0ull);
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 417, 0u);
    store<U64>(frame, 408, 4607182418800017408ull);
    store<U32>(frame, 400, 0u);
    store<U8>(frame, 388, 0u);
    store<U8>(frame, 384, 0u);
    time_ms = clockms();
    store<U8>(frame, 476, value9);
    store<U64>(frame, 464, 18446744069414584321ull);
    store<U64>(frame, 456, 4294967296ull);
    store<F64>(frame, 448, time_ms);
    store<F32>(frame, 472, value11);
    value25 = F64(value11);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715964u, 0);
    if (value3) {
        value2 = load<U32>(5715972u, 0);
        value6 = value2 + (value3 * 240u);
        value12 = F32((value25 * 1.4286));
        value13 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value10 = load<F32>(value2, 232);
            real0 = value10;
            if (real0 < value13) goto done40;
            if (value10 > value12) goto done40;
            value3 = U32(U32(value10 >= value11) ? U32(U32(value26 >= F64(value10)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value10 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value10 = load<F32>(5715980u, 0);
    value12 = load<F32>(5715988u, 0);
    value11 = F32(value26);
    store<F32>(frame, 472, value11);
    value10 = __builtin_ceilf(((value12 - value10) * value11));
    real0 = value10;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 240u;
    word0 = value2;
    real1 = load<F32>(5715984u, 0);
    real1 = (real1 - load<F32>(5715976u, 0)) * value11;
    value11 = __builtin_ceilf(real1);
    real1 = value11;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value11);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 432, U32(load<U8>(frame, 476)));
    savecanvas(load<U32>(frame, 468));
    copydest = copymemory(((frame + 48u) | 4u), value2, 184u);
    value11 = load<F32>(frame, 260);
    value10 = load<F32>(frame, 244);
    value12 = value10 * 0.0f;
    value13 = load<F32>(frame, 252);
    value16 = value13 * 0.0f;
    value17 = value11 + (value12 + value16);
    value14 = value11 * 0.0f;
    value11 = load<F32>(frame, 472);
    value10 = value14 + ((value10 * value11) + value16);
    value16 = -load<F32>(5715976u, 0);
    value12 = value14 + (value12 + (value11 * value13));
    value13 = load<F32>(5715980u, 0);
    value14 = value17 + ((value10 * value16) - (value12 * value13));
    value17 = value17 * 0.0f;
    value15 = value17 + (value10 + (value12 * 0.0f));
    value18 = value15 * 0.0f;
    value12 = value17 + ((value10 * 0.0f) + value12);
    value17 = value12 * 0.0f;
    store<F32>(frame, 260, (value14 + (value18 + value17)));
    store<U8>(frame, 288, 1u);
    value10 = load<F32>(frame, 256);
    value19 = load<F32>(frame, 240);
    value20 = value19 * 0.0f;
    value21 = load<F32>(frame, 248);
    value22 = value21 * 0.0f;
    value23 = value10 + (value20 + value22);
    value24 = value10 * 0.0f;
    value10 = value24 + ((value19 * value11) + value22);
    value11 = value24 + (value20 + (value11 * value21));
    value13 = value23 + ((value10 * value16) - (value13 * value11));
    value16 = value23 * 0.0f;
    value19 = value16 + (value10 + (value11 * 0.0f));
    value20 = value19 * 0.0f;
    value11 = value16 + ((value10 * 0.0f) + value11);
    value10 = value11 * 0.0f;
    store<F32>(frame, 256, (value13 + (value20 + value10)));
    value16 = value14 * 0.0f;
    store<F32>(frame, 252, (value16 + (value18 + value12)));
    value12 = value13 * 0.0f;
    store<F32>(frame, 248, (value12 + (value20 + value11)));
    store<F32>(frame, 244, (value16 + (value15 + value17)));
    store<F32>(frame, 240, (value12 + (value19 + value10)));
    if (!load<U8>(6560120u, 0)) {
        initpetals();
        initpetals();
        value2 = load<U32>(5717448u, 0);
        store<U64>(frame, 489, 0ull);
        store<U8>(frame, 504, 0u);
        store<U32>(frame, 500, 0u);
        store<U16>(frame, 480, 29u);
        store<U64>(frame, 482, 0ull);
        store<U32>(6560116u, 0, (reinterpret_cast<U32(*)(U32)>(value2)((frame + 480u))));
        store<U8>(6560120u, 0, 1u);
    }
    store<U64>(frame, 488, 72057598332895232ull);
    store<U8>(frame, 508, 0u);
    store<U64>(frame, 480, 0ull);
    store<U64>(frame, 500, 0ull);
    store<U8>(frame, 496, 0u);
    store<U8>(frame, 520, 1u);
    store<U64>(frame, 512, 0ull);
    value4 = load<U32>(6560116u, 0);
    word0 = value4;
    value2 = frame + 240u;
    word1 = value2;
    word2 = frame + 480u;
    word3 = load<U32>(value4, 0);
    word3 = load<U32>(word3, 168);
    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 468));
    restorecanvas(load<U32>(frame, 468));
    browserhooks532(5715964u, value2);
    word0 = load<U32>(5715972u, 0);
    value4 = (word0 + (load<U32>(5715964u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 468);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 440);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 436));
        goto done48;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done48;
    value2 = load<U32>(frame, 436);
    store<U32>(clientmem::activehead, 0, value2);
    goto done47;
done48:;
    value2 = load<U32>(frame, 436);
done47:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
    value17 = load<F32>(5715984u, 0);
    value11 = load<F32>(5715976u, 0);
    value12 = load<F32>(value4, 232);
    value16 = load<F32>(5715988u, 0);
    value10 = load<F32>(5715980u, 0);
    store<U64>((frame + 64u), 0u, load<U64>(input, 16));
    store<U64>(frame, 56, load<U64>(input, 8));
    store<U64>(frame, 48, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value13 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value13 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value13 * 0.0f;
    value13 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value13 + value15)));
    store<F32>(input, 8, (value21 + ((value13 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value13 * 0.0f) + value15)));
    value13 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value13 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value13 * 0.0f;
    value13 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value13 + value15)));
    store<F32>(input, 12, (value21 + ((value13 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value13 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value13 = value16 - value10;
    value16 = value12 * value13;
    value17 = value17 - value11;
    value12 = value17 * value12;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 280, 0ull);
        store<U64>(frame, 272, 4575657221408423936ull);
        value3 = 0u;
        store<U16>(frame, 308, 0u);
        store<U64>(frame, 352, 4575657221408423936ull);
        store<U64>(frame, 336, 0ull);
        store<U64>(frame, 328, 4575657221408423936ull);
        store<U64>(frame, 300, 1065353216ull);
        store<U8>(frame, 296, 0u);
        store<U32>(frame, 292, 0u);
        store<U8>(frame, 288, 1u);
        store<U64>(frame, 264, 1065353216ull);
        store<U64>(frame, 256, 0ull);
        store<U64>(frame, 248, 4575657221408423936ull);
        store<U64>(frame, 240, 1065353216ull);
        store<U64>(frame, 344, 1065353216ull);
        store<U64>(frame, 320, 1065353216ull);
        store<U16>(frame, 316, 0u);
        store<U32>(frame, 312, 1092616192u);
        store<U64>(frame, 368, 0ull);
        store<U64>(frame, 360, 0ull);
        store<U16>(frame, 428, 256u);
        store<U8>(frame, 396, 0u);
        store<U32>(frame, 424, 3212836864u);
        store<U64>(frame, 376, 18446744073709551615ull);
        store<U64>(frame, 436, 0ull);
        store<U8>(frame, 432, 0u);
        store<U8>(frame, 417, 0u);
        store<U64>(frame, 408, 4607182418800017408ull);
        store<U32>(frame, 400, 0u);
        store<U8>(frame, 388, 0u);
        store<U8>(frame, 384, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 464, 18446744069414584321ull);
        store<U64>(frame, 456, 4294967296ull);
        store<F64>(frame, 448, time_ms2);
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 240u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 240u));
            word0 = load<U32>(frame, 468);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 417)) != 2u) {
            store<U8>(frame, 417, 2u);
            setcomposite(load<U32>(frame, 468), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 408);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 408, value25);
            setopacity(load<U32>(frame, 468), F32(value25));
            word1 = load<U8>(input, 219);
            goto done60;
        }
        word1 = value4;
    done60:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done62;
            }
            word1 = 0u;
        done62:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done64;
            }
            word2 = 0u;
        done64:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done66;
            }
            word1 = 0u;
        done66:;
            word1 = word1 | value4;
            goto done61;
        }
        word1 = 0u;
    done61:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 14, value6);
        store<U16>(frame, 480, value4);
        store<U16>(frame, 12, value4);
        store<U8>(frame, 482, value6);
        value4 = frame + 240u;
        setfillcolor(value4, (frame + 12u));
        applytransform(value4);
        fillrect(load<U32>(frame, 468), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 468) == 4294967295u) goto done53;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 468), 0.0f, 0.0f, value12, value16, value11, value10, value17, value13);
        store<F64>(frame, 448, clockms());
        value5 = load<U32>(frame, 468);
        if (value5 == 4294967295u) goto done53;
        value4 = load<U32>(frame, 440);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 436));
            goto done55;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done55;
        value3 = load<U32>(frame, 436);
        store<U32>(clientmem::activehead, 0, value3);
        goto done54;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done52;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value12, value16, value11, value10, value17, value13);
    store<F64>(value4, 208, clockms());
    goto done52;
done55:;
    value3 = load<U32>(frame, 436);
done54:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done53:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
done52:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 48));
    store<U64>(input, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(input, 8, load<U64>(frame, 56));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 528);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7112
void paths7112(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715960u, 0)) {
        store<U64>(5715949u, 0, 0ull);
        store<U64>(5715944u, 0, 0ull);
        store<U64>(5715936u, 0, 0ull);
        store<U64>(5715928u, 0, 0ull);
        store<U8>(5715960u, 0, 1u);
    }
    real0 = load<F32>(5715940u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715944u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715948u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715952u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715956u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715948u, 0, 4728779609840025600ull);
        store<U64>(5715940u, 0, 13952151648842285056ull);
        word0 = 5715956u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715928u, 0);
        if (value3) {
            value2 = load<U32>(5715936u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715928u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5715948u, 0);
    real0 = real0 - load<F32>(5715940u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715952u, 0);
    if ((value12 * (real1 - load<F32>(5715944u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715936u, 0);
    value7 = load<U32>(5715928u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715928u, 0);
    value4 = load<U32>(5715936u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715928u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715928u, 0);
    if (value3) {
        value2 = load<U32>(5715936u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5715944u, 0);
    value11 = load<F32>(5715952u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715948u, 0);
    real1 = (real1 - load<F32>(5715940u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5715940u, 0);
    value13 = load<F32>(5715944u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6560112u, 0)) {
        indirect410(6559684u, 340776u);
        store<U8>(6560112u, 0, 1u);
    }
    value2 = owners382(6559684u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6560072u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715928u, value2);
    word0 = load<U32>(5715936u, 0);
    value4 = (word0 + (load<U32>(5715928u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715948u, 0);
    value12 = load<F32>(5715940u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5715952u, 0);
    value13 = load<F32>(5715944u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7114
void paths7114(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715924u, 0)) {
        store<U64>(5715913u, 0, 0ull);
        store<U64>(5715908u, 0, 0ull);
        store<U64>(5715900u, 0, 0ull);
        store<U64>(5715892u, 0, 0ull);
        store<U8>(5715924u, 0, 1u);
    }
    real0 = load<F32>(5715904u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715908u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715912u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715916u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715920u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715912u, 0, 4728779609840025600ull);
        store<U64>(5715904u, 0, 13952151648842285056ull);
        word0 = 5715920u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715892u, 0);
        if (value3) {
            value2 = load<U32>(5715900u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715892u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5715912u, 0);
    real0 = real0 - load<F32>(5715904u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715916u, 0);
    if ((value12 * (real1 - load<F32>(5715908u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715900u, 0);
    value7 = load<U32>(5715892u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715892u, 0);
    value4 = load<U32>(5715900u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715892u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715892u, 0);
    if (value3) {
        value2 = load<U32>(5715900u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5715908u, 0);
    value11 = load<F32>(5715916u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715912u, 0);
    real1 = (real1 - load<F32>(5715904u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5715904u, 0);
    value13 = load<F32>(5715908u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6559680u, 0)) {
        indirect410(6559252u, 326433u);
        store<U8>(6559680u, 0, 1u);
    }
    value2 = owners382(6559252u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6559640u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715892u, value2);
    word0 = load<U32>(5715900u, 0);
    value4 = (word0 + (load<U32>(5715892u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715912u, 0);
    value12 = load<F32>(5715904u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5715916u, 0);
    value13 = load<F32>(5715908u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7115
void paths7115(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715780u, 0)) {
        store<U64>(5715769u, 0, 0ull);
        store<U64>(5715764u, 0, 0ull);
        store<U64>(5715756u, 0, 0ull);
        store<U64>(5715748u, 0, 0ull);
        store<U8>(5715780u, 0, 1u);
    }
    real0 = load<F32>(5715760u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715764u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715768u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715772u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715776u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715768u, 0, 4728779609840025600ull);
        store<U64>(5715760u, 0, 13952151648842285056ull);
        word0 = 5715776u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715748u, 0);
        if (value3) {
            value2 = load<U32>(5715756u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715748u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5715768u, 0);
    real0 = real0 - load<F32>(5715760u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715772u, 0);
    if ((value12 * (real1 - load<F32>(5715764u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715756u, 0);
    value7 = load<U32>(5715748u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715748u, 0);
    value4 = load<U32>(5715756u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715748u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715748u, 0);
    if (value3) {
        value2 = load<U32>(5715756u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5715764u, 0);
    value11 = load<F32>(5715772u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715768u, 0);
    real1 = (real1 - load<F32>(5715760u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5715760u, 0);
    value13 = load<F32>(5715764u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6558384u, 0)) {
        indirect410(6557956u, 337102u);
        store<U8>(6558384u, 0, 1u);
    }
    value2 = owners382(6557956u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6558344u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715748u, value2);
    word0 = load<U32>(5715756u, 0);
    value4 = (word0 + (load<U32>(5715748u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715768u, 0);
    value12 = load<F32>(5715760u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5715772u, 0);
    value13 = load<F32>(5715764u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7116
void paths7116(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715744u, 0)) {
        store<U64>(5715733u, 0, 0ull);
        store<U64>(5715728u, 0, 0ull);
        store<U64>(5715720u, 0, 0ull);
        store<U64>(5715712u, 0, 0ull);
        store<U8>(5715744u, 0, 1u);
    }
    real0 = load<F32>(5715724u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715728u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715732u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715736u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715740u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715732u, 0, 4728779609840025600ull);
        store<U64>(5715724u, 0, 13952151648842285056ull);
        word0 = 5715740u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715712u, 0);
        if (value3) {
            value2 = load<U32>(5715720u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715712u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5715732u, 0);
    real0 = real0 - load<F32>(5715724u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715736u, 0);
    if ((value12 * (real1 - load<F32>(5715728u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715720u, 0);
    value7 = load<U32>(5715712u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715712u, 0);
    value4 = load<U32>(5715720u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715712u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715712u, 0);
    if (value3) {
        value2 = load<U32>(5715720u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5715728u, 0);
    value11 = load<F32>(5715736u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715732u, 0);
    real1 = (real1 - load<F32>(5715724u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5715724u, 0);
    value13 = load<F32>(5715728u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6557952u, 0)) {
        indirect410(6557524u, 352514u);
        store<U8>(6557952u, 0, 1u);
    }
    value2 = owners382(6557524u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6557912u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715712u, value2);
    word0 = load<U32>(5715720u, 0);
    value4 = (word0 + (load<U32>(5715712u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715732u, 0);
    value12 = load<F32>(5715724u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5715736u, 0);
    value13 = load<F32>(5715728u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7117
void paths7117(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715708u, 0)) {
        store<U64>(5715697u, 0, 0ull);
        store<U64>(5715692u, 0, 0ull);
        store<U64>(5715684u, 0, 0ull);
        store<U64>(5715676u, 0, 0ull);
        store<U8>(5715708u, 0, 1u);
    }
    real0 = load<F32>(5715688u, 0) + 22.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715692u, 0) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715696u, 0) + -22.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715700u, 0) + -22.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715704u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715696u, 0, 4733283209468444672ull);
        store<U64>(5715688u, 0, 13963410647911759872ull);
        word0 = 5715704u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715676u, 0);
        if (value3) {
            value2 = load<U32>(5715684u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715676u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value11 = load<F32>(input, 8);
        value10 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value10 = load<F32>(input, 100) * 0.0f;
    value13 = load<F32>(input, 84);
    value11 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value10 + ((value13 * value11) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value11 = value14 + ((value15 * value11) + (value18 * value17));
    real1 = value13;
    value13 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value10 = value10 + ((real1 * value13) + (real2 * value16));
    real0 = value14 + ((value15 * value13) + (value18 * value16));
done16:;
    value13 = real0;
    real0 = load<F32>(5715696u, 0);
    real0 = real0 - load<F32>(5715688u, 0);
    value11 = __builtin_fabsf(value11);
    value10 = __builtin_fabsf(value10);
    value11 = U32(value10 < value11) ? value11 : value10;
    value12 = __builtin_fabsf(value12);
    value10 = __builtin_fabsf(value13);
    value12 = U32(value10 < value12) ? value12 : value10;
    value12 = U32(value11 > value12) ? value11 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715700u, 0);
    if ((value12 * (real1 - load<F32>(5715692u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715684u, 0);
    value7 = load<U32>(5715676u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715676u, 0);
    value4 = load<U32>(5715684u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715676u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715676u, 0);
    if (value3) {
        value2 = load<U32>(5715684u, 0);
        value6 = value2 + (value3 * 240u);
        value10 = F32((value25 * 1.4286));
        value13 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value11 = load<F32>(value2, 232);
            real0 = value11;
            if (real0 < value13) goto done40;
            if (value10 < value11) goto done40;
            value3 = U32(U32(value11 >= value12) ? U32(U32(value26 >= F64(value11)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value11 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value11 = load<F32>(5715692u, 0);
    value10 = load<F32>(5715700u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value11 = __builtin_ceilf(((value10 - value11) * value12));
    real0 = value11;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value11);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715696u, 0);
    real1 = (real1 - load<F32>(5715688u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value13 = load<F32>(5715688u, 0);
    value11 = load<F32>(5715692u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value10 = load<F32>(frame, 236);
    value16 = value10 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value10 = value18 + ((value10 * value12) + value14);
    value14 = -value13;
    value13 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value10 * value14) - (value11 * value13));
    value16 = value15 * 0.0f;
    value15 = value16 + (value10 + (value13 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value10 * 0.0f) + value13);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value10 = load<F32>(frame, 248);
    value13 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value13 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value10 + (value21 + value22);
    value24 = value10 * 0.0f;
    value10 = value24 + ((value13 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value11 = value23 + ((value10 * value14) - (value11 * value12));
    value13 = value23 * 0.0f;
    value16 = value13 + (value10 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value13 + ((value10 * 0.0f) + value12);
    value10 = value12 * 0.0f;
    store<F32>(frame, 248, (value11 + (value14 + value10)));
    value13 = value17 * 0.0f;
    store<F32>(frame, 244, (value13 + (value18 + (value19 * 22.0f))));
    value11 = value11 * 0.0f;
    store<F32>(frame, 240, (value11 + (value14 + (value12 * 22.0f))));
    store<F32>(frame, 236, (value13 + ((value15 * 22.0f) + value20)));
    store<F32>(frame, 232, (value11 + ((value16 * 22.0f) + value10)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value10 = value11 * 0.0f;
    value13 = load<F32>(frame, 244);
    value16 = value13 * 0.0f;
    value17 = value12 + (value10 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value11 * 0.00390625f) + value16);
    value11 = value14 + (value10 + (value13 * 0.00390625f));
    value13 = value17 + ((value12 * -256.0f) + (value11 * -256.0f));
    value10 = value17 * 0.0f;
    value16 = value10 + (value12 + (value11 * 0.0f));
    value17 = value16 * 0.0f;
    value12 = value10 + ((value12 * 0.0f) + value11);
    store<F32>(frame, 252, (value13 + (value17 + (value12 * -46.1879997253418f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value14 = value10 * 0.0f;
    value15 = load<F32>(frame, 240);
    value18 = value15 * 0.0f;
    value19 = value11 + (value14 + value18);
    value20 = value11 * 0.0f;
    value11 = value20 + ((value10 * 0.00390625f) + value18);
    value10 = value20 + (value14 + (value15 * 0.00390625f));
    value14 = value19 + ((value11 * -256.0f) + (value10 * -256.0f));
    value15 = value19 * 0.0f;
    value18 = value15 + (value11 + (value10 * 0.0f));
    value19 = value18 * 0.0f;
    value11 = value15 + ((value11 * 0.0f) + value10);
    store<F32>(frame, 248, (value14 + (value19 + (value11 * -46.1879997253418f))));
    value10 = value13 * 0.0f;
    store<F32>(frame, 244, (value10 + (value17 + value12)));
    value13 = value14 * 0.0f;
    store<F32>(frame, 240, (value13 + (value19 + value11)));
    store<F32>(frame, 236, (value10 + (value16 + (value12 * 0.0f))));
    store<F32>(frame, 232, (value13 + (value18 + (value11 * 0.0f))));
    if (!load<U8>(6557520u, 0)) {
        indirect410(6557092u, 304212u);
        store<U8>(6557520u, 0, 1u);
    }
    value2 = owners382(6557092u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6557480u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715676u, value2);
    word0 = load<U32>(5715684u, 0);
    value4 = (word0 + (load<U32>(5715676u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715696u, 0);
    value12 = load<F32>(5715688u, 0);
    value10 = load<F32>(value4, 232);
    value16 = load<F32>(5715700u, 0);
    value11 = load<F32>(5715692u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value13 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value13 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value13 * 0.0f;
    value13 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value13 + value15)));
    store<F32>(input, 8, (value21 + ((value13 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value13 * 0.0f) + value15)));
    value13 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value13 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value13 * 0.0f;
    value13 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value13 + value15)));
    store<F32>(input, 12, (value21 + ((value13 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value13 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value13 = value16 - value11;
    value16 = value10 * value13;
    value17 = value17 - value12;
    value10 = value17 * value10;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value10, value16, value12, value11, value17, value13);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value10, value16, value12, value11, value17, value13);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7122
void paths7122(U32 input) {
    U32 frame = 0;
    U64 value2 = 0;
    frame = clientmem::pushframe(48);
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    value2 = load<U64>(input, 0);
    store<U8>(frame, 6, 255u);
    store<U64>(frame, 24, value2);
    store<U16>(frame, 16, 65535u);
    store<U8>(frame, 18, 255u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(input, (frame + 4u));
    store<U8>(frame, 2, 255u);
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 8, 65535u);
    store<U16>(frame, 0, 65535u);
    setstrokecolor(input, frame);
    if (load<U32>(input, 52) != 1u) {
        store<U32>(input, 52, 1u);
        setlinecap(load<U32>(input, 228), 1u);
    }
    if (U32(load<U8>(input, 56)) != 1u) {
        store<U8>(input, 56, 1u);
        setlinejoin(load<U32>(input, 228), 1u);
    }
    store<U32>(input, 60, 1080033280u);
    setlinewidth(load<U32>(input, 228), 3.5f);
    applytransform(input);
    fillrect(load<U32>(input, 228), -4.5f, -11.5f, 21.0f, 7.0f);
    applytransform(input);
    strokerect(load<U32>(input, 228), -4.5f, -11.5f, 21.0f, 7.0f);
    applytransform(input);
    fillrect(load<U32>(input, 228), 2.5f, -18.5f, 7.0f, 21.0f);
    applytransform(input);
    strokerect(load<U32>(input, 228), 2.5f, -18.5f, 7.0f, 21.0f);
    store<U32>(input, 60, 1073741824u);
    setlinewidth(load<U32>(input, 228), 2.0f);
    applytransform(input);
    fillrect(load<U32>(input, 228), -21.0f, 3.0f, 12.0f, 4.0f);
    applytransform(input);
    strokerect(load<U32>(input, 228), -21.0f, 3.0f, 12.0f, 4.0f);
    applytransform(input);
    fillrect(load<U32>(input, 228), -17.0f, -1.0f, 4.0f, 12.0f);
    applytransform(input);
    strokerect(load<U32>(input, 228), -17.0f, -1.0f, 4.0f, 12.0f);
    store<U32>(input, 60, 1067450368u);
    setlinewidth(load<U32>(input, 228), 1.25f);
    applytransform(input);
    fillrect(load<U32>(input, 228), -3.75f, 18.75f, 7.5f, 2.5f);
    applytransform(input);
    strokerect(load<U32>(input, 228), -3.75f, 18.75f, 7.5f, 2.5f);
    applytransform(input);
    fillrect(load<U32>(input, 228), -1.25f, 16.25f, 2.5f, 7.5f);
    applytransform(input);
    strokerect(load<U32>(input, 228), -1.25f, 16.25f, 2.5f, 7.5f);
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 7123
void paths7123(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, value23 = 0, value24 = 0, real0, real1, real2;
    F64 value25 = 0, value26 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715672u, 0)) {
        store<U64>(5715661u, 0, 0ull);
        store<U64>(5715656u, 0, 0ull);
        store<U64>(5715648u, 0, 0ull);
        store<U64>(5715640u, 0, 0ull);
        store<U8>(5715672u, 0, 1u);
    }
    real0 = load<F32>(5715652u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715656u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715660u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715664u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715668u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715660u, 0, 4728779609840025600ull);
        store<U64>(5715652u, 0, 13952151648842285056ull);
        word0 = 5715668u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715640u, 0);
        if (value3) {
            value2 = load<U32>(5715648u, 0);
            value4 = value2 + (value3 * 240u);
            do {
                value5 = load<U32>(value2, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(value2, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value6 = load<U32>(value2, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value4);
        }
        store<U32>(5715640u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value12 = load<F32>(input, 12);
        value13 = load<F32>(input, 8);
        value11 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value11 = load<F32>(input, 100) * 0.0f;
    value10 = load<F32>(input, 84);
    value13 = load<F32>(input, 8);
    value16 = load<F32>(input, 92);
    value17 = load<F32>(input, 12);
    value12 = value11 + ((value10 * value13) + (value16 * value17));
    value14 = load<F32>(input, 96) * 0.0f;
    value15 = load<F32>(input, 80);
    value18 = load<F32>(input, 88);
    value13 = value14 + ((value15 * value13) + (value18 * value17));
    real1 = value10;
    value10 = load<F32>(input, 0);
    real2 = value16;
    value16 = load<F32>(input, 4);
    value11 = value11 + ((real1 * value10) + (real2 * value16));
    real0 = value14 + ((value15 * value10) + (value18 * value16));
done16:;
    value10 = real0;
    real0 = load<F32>(5715660u, 0);
    real0 = real0 - load<F32>(5715652u, 0);
    value13 = __builtin_fabsf(value13);
    value11 = __builtin_fabsf(value11);
    value13 = U32(value11 < value13) ? value13 : value11;
    value12 = __builtin_fabsf(value12);
    value11 = __builtin_fabsf(value10);
    value12 = U32(value11 < value12) ? value12 : value11;
    value12 = U32(value12 < value13) ? value13 : value12;
    real1 = value12;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715664u, 0);
    if ((value12 * (real1 - load<F32>(5715656u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715648u, 0);
    value7 = load<U32>(5715640u, 0);
    value6 = value4 + (value7 * 240u);
    value2 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value5 = value2 + 240u;
    if (value6 == value5) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value5) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value4 = load<U32>(value3, 200);
                    if (value4) {
                        store<U32>(value4, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value8 = load<U32>(value3, 196);
                    if (value8) {
                        store<U32>(value8, 200, value4);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value5);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value5;
        value5 = value2 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715640u, 0);
    value4 = load<U32>(5715648u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        value2 = value3;
        do {
            value7 = load<U32>(value2, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(value2, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value8 = load<U32>(value2, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715640u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<U8>(frame, 468, value9);
    store<U64>(frame, 456, 18446744069414584321ull);
    store<U64>(frame, 448, 4294967296ull);
    store<F64>(frame, 440, time_ms);
    store<F32>(frame, 464, value12);
    value25 = F64(value12);
    value26 = value25 * 1.1;
    value3 = load<U32>(5715640u, 0);
    if (value3) {
        value2 = load<U32>(5715648u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value25 * 1.4286));
        value10 = F32((value25 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value13 = load<F32>(value2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value26 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value13 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = value2;
            value5 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value13 = load<F32>(5715656u, 0);
    value11 = load<F32>(5715664u, 0);
    value12 = F32(value26);
    store<F32>(frame, 464, value12);
    value13 = __builtin_ceilf(((value11 - value13) * value12));
    real0 = value13;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value13);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value2 = frame + 232u;
    word0 = value2;
    real1 = load<F32>(5715660u, 0);
    real1 = (real1 - load<F32>(5715652u, 0)) * value12;
    value12 = __builtin_ceilf(real1);
    real1 = value12;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value12);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value2);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value2, 184u);
    value10 = load<F32>(5715652u, 0);
    value13 = load<F32>(5715656u, 0);
    store<U8>(frame, 14, 255u);
    value12 = load<F32>(frame, 252);
    value11 = load<F32>(frame, 236);
    value16 = value11 * 0.0f;
    value17 = load<F32>(frame, 244);
    value14 = value17 * 0.0f;
    value15 = value12 + (value16 + value14);
    value18 = value12 * 0.0f;
    value12 = load<F32>(frame, 464);
    value11 = value18 + ((value11 * value12) + value14);
    value14 = -value10;
    value10 = value18 + (value16 + (value12 * value17));
    value17 = value15 + ((value11 * value14) - (value13 * value10));
    value16 = value15 * 0.0f;
    value15 = value16 + (value11 + (value10 * 0.0f));
    value18 = value15 * 0.0f;
    value19 = value16 + ((value11 * 0.0f) + value10);
    value20 = value19 * 0.0f;
    store<F32>(frame, 252, (value17 + (value18 + value20)));
    store<U8>(frame, 280, 1u);
    store<U16>(frame, 12, 65535u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = load<F32>(frame, 240);
    store<U16>(frame, 472, 65535u);
    store<U8>(frame, 474, 255u);
    value21 = value10 * 0.0f;
    value22 = value16 * 0.0f;
    value23 = value11 + (value21 + value22);
    value24 = value11 * 0.0f;
    value11 = value24 + ((value10 * value12) + value22);
    value12 = value24 + (value21 + (value12 * value16));
    value13 = value23 + ((value11 * value14) - (value13 * value12));
    value10 = value23 * 0.0f;
    value16 = value10 + (value11 + (value12 * 0.0f));
    value14 = value16 * 0.0f;
    value12 = value10 + ((value11 * 0.0f) + value12);
    value11 = value12 * 0.0f;
    store<F32>(frame, 248, (value13 + (value14 + value11)));
    value10 = value17 * 0.0f;
    store<F32>(frame, 244, (value10 + (value18 + (value19 * 20.0f))));
    value13 = value13 * 0.0f;
    store<F32>(frame, 240, (value13 + (value14 + (value12 * 20.0f))));
    store<F32>(frame, 236, (value10 + ((value15 * 20.0f) + value20)));
    store<F32>(frame, 232, (value13 + ((value16 * 20.0f) + value11)));
    setfillcolor(value2, (frame + 12u));
    value12 = load<F32>(frame, 252);
    value13 = load<F32>(frame, 236);
    value11 = value13 * 0.0f;
    value10 = load<F32>(frame, 244);
    value16 = value10 * 0.0f;
    value17 = value12 + (value11 + value16);
    value14 = value12 * 0.0f;
    value12 = value14 + ((value13 * 0.00390625f) + value16);
    value13 = value14 + (value11 + (value10 * 0.00390625f));
    store<F32>(frame, 252, (value17 + ((value12 * -256.0f) + (value13 * -256.0f))));
    store<U8>(frame, 280, 1u);
    value11 = load<F32>(frame, 248);
    value10 = load<F32>(frame, 232);
    value16 = value10 * 0.0f;
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value18 = value11 + (value16 + value15);
    value19 = value11 * 0.0f;
    value11 = value19 + ((value10 * 0.00390625f) + value15);
    value10 = value19 + (value16 + (value14 * 0.00390625f));
    store<F32>(frame, 248, (value18 + ((value11 * -256.0f) + (value10 * -256.0f))));
    value16 = value17 * 0.0f;
    store<F32>(frame, 244, (value16 + ((value12 * 0.0f) + value13)));
    value17 = value18 * 0.0f;
    store<F32>(frame, 240, (value17 + ((value11 * 0.0f) + value10)));
    store<F32>(frame, 236, (value16 + (value12 + (value13 * 0.0f))));
    store<F32>(frame, 232, (value17 + (value11 + (value10 * 0.0f))));
    if (!load<U8>(6557088u, 0)) {
        indirect410(6556660u, 319073u);
        store<U8>(6557088u, 0, 1u);
    }
    value2 = owners382(6556660u);
    if (load<U32>(value2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(value2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6557048u, 0)));
    }
    value2 = frame + 232u;
    word0 = copymemory(value2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715640u, value2);
    word0 = load<U32>(5715648u, 0);
    value4 = (word0 + (load<U32>(5715640u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done49;
    value2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 428);
done48:;
    if (value2) {
        store<U32>(value2, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715660u, 0);
    value12 = load<F32>(5715652u, 0);
    value11 = load<F32>(value4, 232);
    value16 = load<F32>(5715664u, 0);
    value13 = load<F32>(5715656u, 0);
    store<U64>(frame, 56, load<U64>(input, 16));
    store<U64>(frame, 48, load<U64>(input, 8));
    store<U64>(frame, 40, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value14 = load<F32>(input, 0);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 8);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 0, (value21 + (value10 + value15)));
    store<F32>(input, 8, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 16, (value20 + ((value10 * 0.0f) + value15)));
    value10 = load<F32>(input, 20);
    value14 = load<F32>(input, 4);
    value15 = value14 * 0.0f;
    value18 = load<F32>(input, 12);
    value19 = value18 * 0.0f;
    value20 = value10 + (value15 + value19);
    value21 = value20 * 0.0f;
    value22 = value10 * 0.0f;
    value10 = value22 + (value14 + value19);
    value14 = value22 + (value15 + value18);
    value15 = value14 * 0.0f;
    store<F32>(input, 4, (value21 + (value10 + value15)));
    store<F32>(input, 12, (value21 + ((value10 * -0.0f) + value14)));
    store<F32>(input, 20, (value20 + ((value10 * 0.0f) + value15)));
    value2 = load<U8>(input, 177);
    if (value2) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value10 = value16 - value13;
    value16 = value11 * value10;
    value17 = value17 - value12;
    value11 = value17 * value11;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 272, 0ull);
        store<U64>(frame, 264, 4575657221408423936ull);
        value3 = 0u;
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
        value5 = 0u;
        if (load<U32>(value4, 228) != 4294967295u) {
            value5 = load<U32>(value4, 224);
            value3 = load<U32>(value4, 220);
        }
        value6 = frame + 232u;
        newcanvas(value6, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value5) > 1) ? value5 : 1u));
        resetcanvas(value6);
        if (load<U32>(value4, 228) != 4294967295u) {
            applytransform((frame + 232u));
            word0 = load<U32>(frame, 460);
            drawcanvasorigin(word0, load<U32>(value4, 228));
            store<F64>(value4, 208, clockms());
        }
        if (U32(load<U8>(frame, 409)) != 2u) {
            store<U8>(frame, 409, 2u);
            setcomposite(load<U32>(frame, 460), 2u);
        }
        word0 = frame;
        value4 = load<U8>(input, 219);
        value25 = F64(value4) / 255.0;
        if (value25 != 1.0) {
            value25 = value25 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value25);
            setopacity(load<U32>(frame, 460), F32(value25));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value4;
    done61:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value4;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value4 = word1;
        value6 = word1 >> 16;
        store<U8>(word0, 10, value6);
        store<U16>(frame, 472, value4);
        store<U16>(frame, 8, value4);
        store<U8>(frame, 474, value6);
        value4 = frame + 232u;
        setfillcolor(value4, (frame + 8u));
        applytransform(value4);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value5)));
        if (load<U32>(frame, 460) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done56;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value11, value16, value12, value13, value17, value10);
    store<F64>(value4, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 428);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done53:;
    if (value2 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value2);
        setcomposite(load<U32>(input, 228), value2);
    }
    store<U64>(input, 0, load<U64>(frame, 40));
    store<U64>(input, 16, load<U64>(frame, 56));
    store<U64>(input, 8, load<U64>(frame, 48));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 480);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7124
void paths7124(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 real0, real1, real2;
    F64 value22 = 0, value23 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(496);
    if (!load<U8>(5715888u, 0)) {
        store<U64>(5715877u, 0, 0ull);
        store<U64>(5715872u, 0, 0ull);
        store<U64>(5715864u, 0, 0ull);
        store<U64>(5715856u, 0, 0ull);
        store<U8>(5715888u, 0, 1u);
    }
    real0 = load<F32>(5715868u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715872u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715876u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715880u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    value2 = U32(load<U8>(5715884u, 0));
    word0 = value2;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done6;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done6;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done6:;
    if (!(word0 == (word1 & 1u))) {
    done5:;
        store<U64>(5715876u, 0, 4728779609840025600ull);
        store<U64>(5715868u, 0, 13952151648842285056ull);
        word0 = 5715884u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done8;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done8;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done8:;
        store<U8>(word0, 0, (word1 & 1u));
        value3 = load<U32>(5715856u, 0);
        if (value3) {
            value2 = load<U32>(5715864u, 0);
            value5 = value2 + (value3 * 240u);
            do {
                value4 = load<U32>(value2, 228);
                if (value4 != 4294967295u) {
                    value6 = load<U32>(value2, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
                done13:;
                    value3 = load<U32>(value2, 196);
                    if (value3) {
                        store<U32>(value3, 200, value6);
                    }
                    store<U64>(value2, 196, 0ull);
                    releasecanvasid(value4);
                    store<U32>(value2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value2, 196)) goto done3;
                if (load<U32>(value2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
                value2 = value2 + 240u;
                word0 = value2;
            } while (word0 != value5);
        }
        store<U32>(5715856u, 0, 0u);
    }
    if (!load<U8>(input, 144)) {
        value17 = load<F32>(input, 12);
        value19 = load<F32>(input, 8);
        value14 = load<F32>(input, 4);
        real0 = load<F32>(input, 0);
        goto done16;
    }
    value21 = load<F32>(input, 100) * 0.0f;
    value16 = load<F32>(input, 84);
    value11 = load<F32>(input, 8);
    value14 = load<F32>(input, 92);
    value10 = load<F32>(input, 12);
    value17 = value21 + ((value16 * value11) + (value14 * value10));
    value15 = load<F32>(input, 96) * 0.0f;
    value13 = load<F32>(input, 80);
    value12 = load<F32>(input, 88);
    value19 = value15 + ((value13 * value11) + (value12 * value10));
    value11 = load<F32>(input, 0);
    value10 = load<F32>(input, 4);
    value14 = value21 + ((value16 * value11) + (value14 * value10));
    real0 = value15 + ((value13 * value11) + (value12 * value10));
done16:;
    value13 = real0;
    real0 = load<F32>(5715876u, 0);
    real0 = real0 - load<F32>(5715868u, 0);
    value11 = __builtin_fabsf(value19);
    value10 = __builtin_fabsf(value14);
    value12 = U32(value10 < value11) ? value11 : value10;
    value11 = __builtin_fabsf(value17);
    value10 = __builtin_fabsf(value13);
    value10 = U32(value10 < value11) ? value11 : value10;
    value13 = U32(value10 < value12) ? value12 : value10;
    if ((real0 * value13) < 0.5f) goto done18;
    real1 = load<F32>(5715880u, 0);
    if ((value13 * (real1 - load<F32>(5715872u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value5 = load<U32>(5715864u, 0);
    value7 = load<U32>(5715856u, 0);
    value6 = value5 + (value7 * 240u);
    value2 = value5;
    if (!value7) goto done20;
    do {
        if (load<U32>(value2, 228) == 4294967295u) goto done20;
        value2 = value2 + 240u;
        word0 = value2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (value2 == value6) {
        value3 = value2;
        goto done19;
    }
    value4 = value2 + 240u;
    if (value6 == value4) {
        value3 = value2;
        goto done19;
    }
    value3 = value2;
    do {
        if (load<U32>(value2, 468) != 4294967295u) {
            if (value3 != value4) {
                value7 = load<U32>(value3, 228);
                if (value7 != 4294967295u) {
                    value8 = load<U32>(value3, 200);
                    if (value8) {
                        store<U32>(value8, 196, load<U32>(value3, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value3) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(value3, 196));
                done28:;
                    value5 = load<U32>(value3, 196);
                    if (value5) {
                        store<U32>(value5, 200, value8);
                    }
                    store<U64>(value3, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value3, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value3, 196)) goto done3;
                if (load<U32>(value3, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value3) goto done3;
                movecanvas(value3, value4);
            }
            store<U8>(value3, 236, U32(load<U8>(value2, 476)));
            store<U32>(value3, 232, load<U32>(value2, 472));
            value3 = value3 + 240u;
        }
        value2 = value4;
        value4 = value2 + 240u;
        word0 = value4;
    } while (word0 != value6);
    value7 = load<U32>(5715856u, 0);
    value5 = load<U32>(5715864u, 0);
done19:;
    value7 = value5 + (value7 * 240u);
    if (value3 != value7) {
        value2 = value3;
        do {
            value6 = load<U32>(value2, 228);
            if (value6 != 4294967295u) {
                value8 = load<U32>(value2, 200);
                if (value8) {
                    store<U32>(value8, 196, load<U32>(value2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != value2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(value2, 196));
            done34:;
                value4 = load<U32>(value2, 196);
                if (value4) {
                    store<U32>(value4, 200, value8);
                }
                store<U64>(value2, 196, 0ull);
                releasecanvasid(value6);
                store<U32>(value2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value2, 196)) goto done3;
            if (load<U32>(value2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value2) goto done3;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value7);
    }
    value4 = 0u;
    store<U32>(5715856u, 0, (sdiv<S32>((value3 - value5), 240u)));
    store<U64>(frame, 280, 0ull);
    store<U64>(frame, 272, 4575657221408423936ull);
    store<U16>(frame, 308, 0u);
    store<U64>(frame, 352, 4575657221408423936ull);
    store<U64>(frame, 336, 0ull);
    store<U64>(frame, 328, 4575657221408423936ull);
    store<U64>(frame, 300, 1065353216ull);
    store<U8>(frame, 296, 0u);
    store<U32>(frame, 292, 0u);
    store<U8>(frame, 288, 1u);
    store<U64>(frame, 264, 1065353216ull);
    store<U64>(frame, 256, 0ull);
    store<U64>(frame, 248, 4575657221408423936ull);
    store<U64>(frame, 240, 1065353216ull);
    store<U64>(frame, 344, 1065353216ull);
    store<U64>(frame, 320, 1065353216ull);
    store<U16>(frame, 316, 0u);
    store<U32>(frame, 312, 1092616192u);
    store<U64>(frame, 368, 0ull);
    store<U64>(frame, 360, 0ull);
    store<U16>(frame, 428, 256u);
    store<U8>(frame, 396, 0u);
    store<U32>(frame, 424, 1148846080u);
    store<U64>(frame, 376, 18446744073709551615ull);
    store<U64>(frame, 436, 0ull);
    store<U8>(frame, 432, 0u);
    store<U8>(frame, 417, 0u);
    store<U64>(frame, 408, 4607182418800017408ull);
    store<U32>(frame, 400, 0u);
    store<U8>(frame, 388, 0u);
    store<U8>(frame, 384, 0u);
    time_ms = clockms();
    store<U8>(frame, 476, value9);
    store<U64>(frame, 464, 18446744069414584321ull);
    store<U64>(frame, 456, 4294967296ull);
    store<F64>(frame, 448, time_ms);
    store<F32>(frame, 472, value13);
    value23 = F64(value13);
    value22 = value23 * 1.1;
    value3 = load<U32>(5715856u, 0);
    if (value3) {
        value2 = load<U32>(5715864u, 0);
        value6 = value2 + (value3 * 240u);
        value11 = F32((value23 * 1.4286));
        value10 = F32((value23 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(value2, 236)) != value9) goto done40;
            value12 = load<F32>(value2, 232);
            real0 = value12;
            if (real0 < value10) goto done40;
            if (value11 < value12) goto done40;
            value3 = U32(U32(value12 >= value13) ? U32(U32(value22 >= F64(value12)) ? 2u : 1u) : 0u);
            if (!value5) goto done41;
            if (S32(value3) > S32(value4)) goto done41;
            if (value3 != value4) goto done40;
            if (!U32(value12 > load<F32>(value5, 232))) goto done40;
        done41:;
            value5 = value2;
            value4 = value3;
        done40:;
            value2 = value2 + 240u;
            word0 = value2;
        } while (word0 != value6);
        if (value5) goto done37;
    }
    value11 = load<F32>(5715872u, 0);
    value10 = load<F32>(5715880u, 0);
    value12 = F32(value22);
    store<F32>(frame, 472, value12);
    value10 = __builtin_ceilf(((value10 - value11) * value12));
    real0 = value10;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    value3 = U32(U32(S32(word0) > 1) ? word0 : 1u);
    value4 = frame + 240u;
    word0 = value4;
    real1 = load<F32>(5715876u, 0);
    real1 = (real1 - load<F32>(5715868u, 0)) * value12;
    value10 = __builtin_ceilf(real1);
    real1 = value10;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), value3);
    resetcanvas(value4);
    store<U8>(frame, 432, U32(load<U8>(frame, 476)));
    savecanvas(load<U32>(frame, 468));
    copydest = copymemory(((frame + 48u) | 4u), value4, 184u);
    value10 = load<F32>(frame, 260);
    value14 = load<F32>(frame, 244);
    value15 = value14 * 0.0f;
    value13 = load<F32>(frame, 252);
    value12 = value13 * 0.0f;
    value11 = value10 + (value15 + value12);
    value10 = value10 * 0.0f;
    value18 = load<F32>(frame, 472);
    value14 = value10 + ((value14 * value18) + value12);
    value19 = -load<F32>(5715868u, 0);
    value12 = value10 + (value15 + (value18 * value13));
    value21 = load<F32>(5715872u, 0);
    value16 = value11 + ((value14 * value19) - (value12 * value21));
    value10 = value11 * 0.0f;
    value20 = value10 + (value14 + (value12 * 0.0f));
    value17 = value10 + ((value14 * 0.0f) + value12);
    store<F32>(frame, 260, (value16 + ((value20 * 0.0f) + (value17 * 0.0f))));
    store<U8>(frame, 288, 1u);
    value10 = load<F32>(frame, 256);
    value14 = load<F32>(frame, 240);
    value15 = value14 * 0.0f;
    value13 = load<F32>(frame, 248);
    value12 = value13 * 0.0f;
    value11 = value10 + (value15 + value12);
    value10 = value10 * 0.0f;
    value14 = value10 + ((value14 * value18) + value12);
    value13 = value10 + (value15 + (value18 * value13));
    value12 = value11 + ((value14 * value19) - (value21 * value13));
    value10 = value11 * 0.0f;
    value15 = value10 + (value14 + (value13 * 0.0f));
    value13 = value10 + ((value14 * 0.0f) + value13);
    store<F32>(frame, 256, (value12 + ((value15 * 0.0f) + (value13 * 0.0f))));
    value11 = value16 * 0.0f;
    store<F32>(frame, 252, (value11 + ((value20 * -0.8414709568023682f) + (value17 * 0.5403022766113281f))));
    value10 = value12 * 0.0f;
    store<F32>(frame, 248, (value10 + ((value15 * -0.8414709568023682f) + (value13 * 0.5403022766113281f))));
    store<F32>(frame, 244, (value11 + ((value20 * 0.5403022766113281f) + (value17 * 0.8414709568023682f))));
    store<F32>(frame, 240, (value10 + ((value15 * 0.5403022766113281f) + (value13 * 0.8414709568023682f))));
    beginpath(load<U32>(frame, 468));
    applytransform(value4);
    movepath(load<U32>(frame, 468), 0.0f, 0.0f);
    applytransform(value4);
    bezierpath(load<U32>(frame, 468), 30.0f, 0.0f, -1.3113416343912832e-06f, 30.0f, 0.0f, 0.0f);
    closepath(load<U32>(frame, 468));
    applytransform(value4);
    bezierpath(load<U32>(frame, 468), -1.3113416343912832e-06f, 30.0f, -30.0f, -2.6226832687825663e-06f, 0.0f, 0.0f);
    closepath(load<U32>(frame, 468));
    applytransform(value4);
    bezierpath(load<U32>(frame, 468), -30.0f, -2.6226832687825663e-06f, 3.5774641560237797e-07f, -30.0f, 0.0f, 0.0f);
    closepath(load<U32>(frame, 468));
    applytransform(value4);
    bezierpath(load<U32>(frame, 468), 3.5774641560237797e-07f, -30.0f, 30.0f, 5.245366537565133e-06f, 0.0f, 0.0f);
    closepath(load<U32>(frame, 468));
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 490, 255u);
    store<U16>(frame, 488, 65535u);
    store<U16>(frame, 12, 65535u);
    setfillcolor(value4, (frame + 12u));
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 482, 255u);
    store<U16>(frame, 480, 65535u);
    store<U16>(frame, 8, 65535u);
    setstrokecolor(value4, (frame + 8u));
    store<U32>(frame, 300, 1073741824u);
    setlinewidth(load<U32>(frame, 468), 2.0f);
    if (U32(load<U8>(frame, 296)) != 1u) {
        store<U8>(frame, 296, 1u);
        setlinejoin(load<U32>(frame, 468), 1u);
    }
    if (load<U32>(frame, 292) != 1u) {
        store<U32>(frame, 292, 1u);
        setlinecap(load<U32>(frame, 468), 1u);
    }
    fillpath(load<U32>(frame, 468));
    value3 = frame + 240u;
    applytransform(value3);
    strokepath(load<U32>(frame, 468));
    word0 = copymemory(value3, copydest, 178u);
    beginpath(load<U32>(frame, 468));
    restorecanvas(load<U32>(frame, 468));
    browserhooks532(5715856u, value3);
    word0 = load<U32>(5715864u, 0);
    value5 = (word0 + (load<U32>(5715856u, 0) * 240u)) - 240u;
    value3 = load<U32>(frame, 468);
    if (value3 == 4294967295u) goto done37;
    value4 = load<U32>(frame, 440);
    if (value4) {
        store<U32>(value4, 196, load<U32>(frame, 436));
        goto done49;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done49;
    value2 = load<U32>(frame, 436);
    store<U32>(clientmem::activehead, 0, value2);
    goto done48;
done49:;
    value2 = load<U32>(frame, 436);
done48:;
    if (value2) {
        store<U32>(value2, 200, value4);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value3);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
    value19 = load<F32>(5715876u, 0);
    value18 = load<F32>(5715868u, 0);
    value17 = load<F32>(value5, 232);
    value21 = load<F32>(5715880u, 0);
    value20 = load<F32>(5715872u, 0);
    store<U64>((frame + 64u), 0u, load<U64>(input, 16));
    store<U64>(frame, 56, load<U64>(input, 8));
    store<U64>(frame, 48, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value10 = load<F32>(input, 16);
    value16 = load<F32>(input, 0);
    value14 = value16 * 0.0f;
    value15 = load<F32>(input, 8);
    value11 = value15 * 0.0f;
    value13 = value10 + (value14 + value11);
    value12 = value13 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value14 + value15);
    value10 = value11 * 0.0f;
    store<F32>(input, 0, (value12 + (value16 + value10)));
    store<F32>(input, 8, (value12 + ((value16 * -0.0f) + value11)));
    store<F32>(input, 16, (value13 + ((value16 * 0.0f) + value10)));
    value10 = load<F32>(input, 20);
    value16 = load<F32>(input, 4);
    value14 = value16 * 0.0f;
    value15 = load<F32>(input, 12);
    value11 = value15 * 0.0f;
    value13 = value10 + (value14 + value11);
    value12 = value13 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value14 + value15);
    value10 = value11 * 0.0f;
    store<F32>(input, 4, (value12 + (value16 + value10)));
    store<F32>(input, 12, (value12 + ((value16 * -0.0f) + value11)));
    store<F32>(input, 20, (value13 + ((value16 * 0.0f) + value10)));
    value6 = load<U8>(input, 177);
    if (value6) {
        store<U8>(input, 177, 0u);
        setcomposite(load<U32>(input, 228), 0u);
    }
    value14 = value21 - value20;
    value15 = value17 * value14;
    value13 = value19 - value18;
    value12 = value13 * value17;
    if (load<U8>(input, 219)) {
        store<U64>(frame, 280, 0ull);
        store<U64>(frame, 272, 4575657221408423936ull);
        value3 = 0u;
        store<U16>(frame, 308, 0u);
        store<U64>(frame, 352, 4575657221408423936ull);
        store<U64>(frame, 336, 0ull);
        store<U64>(frame, 328, 4575657221408423936ull);
        store<U64>(frame, 300, 1065353216ull);
        store<U8>(frame, 296, 0u);
        store<U32>(frame, 292, 0u);
        store<U8>(frame, 288, 1u);
        store<U64>(frame, 264, 1065353216ull);
        store<U64>(frame, 256, 0ull);
        store<U64>(frame, 248, 4575657221408423936ull);
        store<U64>(frame, 240, 1065353216ull);
        store<U64>(frame, 344, 1065353216ull);
        store<U64>(frame, 320, 1065353216ull);
        store<U16>(frame, 316, 0u);
        store<U32>(frame, 312, 1092616192u);
        store<U64>(frame, 368, 0ull);
        store<U64>(frame, 360, 0ull);
        store<U16>(frame, 428, 256u);
        store<U8>(frame, 396, 0u);
        store<U32>(frame, 424, 3212836864u);
        store<U64>(frame, 376, 18446744073709551615ull);
        store<U64>(frame, 436, 0ull);
        store<U8>(frame, 432, 0u);
        store<U8>(frame, 417, 0u);
        store<U64>(frame, 408, 4607182418800017408ull);
        store<U32>(frame, 400, 0u);
        store<U8>(frame, 388, 0u);
        store<U8>(frame, 384, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 464, 18446744069414584321ull);
        store<U64>(frame, 456, 4294967296ull);
        store<F64>(frame, 448, time_ms2);
        value4 = 0u;
        if (load<U32>(value5, 228) != 4294967295u) {
            value4 = load<U32>(value5, 224);
            value3 = load<U32>(value5, 220);
        }
        value2 = frame + 240u;
        newcanvas(value2, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value4) > 1) ? value4 : 1u));
        resetcanvas(value2);
        if (load<U32>(value5, 228) != 4294967295u) {
            applytransform((frame + 240u));
            word0 = load<U32>(frame, 468);
            drawcanvasorigin(word0, load<U32>(value5, 228));
            store<F64>(value5, 208, clockms());
        }
        if (U32(load<U8>(frame, 417)) != 2u) {
            store<U8>(frame, 417, 2u);
            setcomposite(load<U32>(frame, 468), 2u);
        }
        word0 = frame;
        value2 = load<U8>(input, 219);
        value22 = F64(value2) / 255.0;
        if (value22 != 1.0) {
            value22 = value22 * load<F64>(frame, 408);
            minimum = __builtin_wasm_min_f64(value22, 1.0);
            value22 = U32(value22 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 408, value22);
            setopacity(load<U32>(frame, 468), F32(value22));
            word1 = load<U8>(input, 219);
            goto done61;
        }
        word1 = value2;
    done61:;
        value2 = word1 & 255u;
        if (value2) {
            value11 = F32((255.0 / F64(value2)));
            value10 = value11 * F32(U32(load<U8>(input, 217)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done63;
            }
            word1 = 0u;
        done63:;
            word1 = word1 << 8;
            value10 = value11 * F32(U32(load<U8>(input, 218)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real2 = value10;
            if (U32(real2 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done65;
            }
            word2 = 0u;
        done65:;
            value2 = word1 | (word2 << 16);
            value10 = value11 * F32(U32(load<U8>(input, 216)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done67;
            }
            word1 = 0u;
        done67:;
            word1 = word1 | value2;
            goto done62;
        }
        word1 = 0u;
    done62:;
        value5 = word1;
        value2 = word1 >> 16;
        store<U8>(word0, 6, value2);
        store<U16>(frame, 488, value5);
        store<U16>(frame, 4, value5);
        store<U8>(frame, 490, value2);
        value2 = frame + 240u;
        setfillcolor(value2, (frame + 4u));
        applytransform(value2);
        fillrect(load<U32>(frame, 468), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value4)));
        if (load<U32>(frame, 468) == 4294967295u) goto done54;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 468), 0.0f, 0.0f, value12, value15, value18, value20, value13, value14);
        store<F64>(frame, 448, clockms());
        value2 = load<U32>(frame, 468);
        if (value2 == 4294967295u) goto done54;
        value4 = load<U32>(frame, 440);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 436));
            goto done56;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 240u)) goto done56;
        value3 = load<U32>(frame, 436);
        store<U32>(clientmem::activehead, 0, value3);
        goto done55;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done53;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value12, value15, value18, value20, value13, value14);
    store<F64>(value5, 208, clockms());
    goto done53;
done56:;
    value3 = load<U32>(frame, 436);
done55:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 436, 0ull);
    releasecanvasid(value2);
    store<U32>(frame, 468, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 436)) goto done3;
    if (load<U32>(frame, 440)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 240u)) goto done3;
done53:;
    if (value6 != U32(load<U8>(input, 177))) {
        store<U8>(input, 177, value6);
        setcomposite(load<U32>(input, 228), value6);
    }
    store<U64>(input, 0, load<U64>(frame, 48));
    store<U64>(input, 16, (load<U64>((frame + 64u), 0u)));
    store<U64>(input, 8, load<U64>(frame, 56));
    store<U8>(input, 48, 1u);
done18:;
    clientmem::popframe(frame, 496);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

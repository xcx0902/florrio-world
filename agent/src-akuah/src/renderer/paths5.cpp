#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 7125
void paths7125(U32 input) {
    U32 scratch1 = 0, frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 framebase;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, real0, real1, real2;
    F64 value23 = 0, value24 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(480);
    if (!load<U8>(5715816u, 0)) {
        store<U64>(5715805u, 0, 0ull);
        store<U64>(5715800u, 0, 0ull);
        store<U64>(5715792u, 0, 0ull);
        store<U64>(5715784u, 0, 0ull);
        store<U8>(5715816u, 0, 1u);
    }
    real0 = load<F32>(5715796u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715800u, 0) + 20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715804u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5715808u, 0) + -20.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    scratch1 = U32(load<U8>(5715812u, 0));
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
        store<U64>(5715804u, 0, 4728779609840025600ull);
        store<U64>(5715796u, 0, 13952151648842285056ull);
        word0 = 5715812u;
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
        value3 = load<U32>(5715784u, 0);
        if (value3) {
            scratch1 = load<U32>(5715792u, 0);
            value4 = scratch1 + (value3 * 240u);
            do {
                value5 = load<U32>(scratch1, 228);
                if (value5 != 4294967295u) {
                    value3 = load<U32>(scratch1, 200);
                    if (value3) {
                        store<U32>(value3, 196, load<U32>(scratch1, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != scratch1) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(scratch1, 196));
                done13:;
                    value6 = load<U32>(scratch1, 196);
                    if (value6) {
                        store<U32>(value6, 200, value3);
                    }
                    store<U64>(scratch1, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(scratch1, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(scratch1, 196)) goto done3;
                if (load<U32>(scratch1, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == scratch1) goto done3;
                scratch1 = scratch1 + 240u;
                word0 = scratch1;
            } while (word0 != value4);
        }
        store<U32>(5715784u, 0, 0u);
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
    real0 = load<F32>(5715804u, 0);
    real0 = real0 - load<F32>(5715796u, 0);
    value12 = __builtin_fabsf(value12);
    value13 = __builtin_fabsf(value13);
    value12 = U32(value12 > value13) ? value12 : value13;
    value10 = __builtin_fabsf(value10);
    value13 = __builtin_fabsf(value11);
    value10 = U32(value10 > value13) ? value10 : value13;
    value10 = U32(value10 < value12) ? value12 : value10;
    real1 = value10;
    if ((real0 * real1) < 0.5f) goto done18;
    real1 = load<F32>(5715808u, 0);
    if ((value10 * (real1 - load<F32>(5715800u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(input, 192));
    value4 = load<U32>(5715792u, 0);
    value7 = load<U32>(5715784u, 0);
    value6 = value4 + (value7 * 240u);
    scratch1 = value4;
    if (!value7) goto done20;
    do {
        if (load<U32>(scratch1, 228) == 4294967295u) goto done20;
        scratch1 = scratch1 + 240u;
        word0 = scratch1;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (scratch1 == value6) {
        value3 = scratch1;
        goto done19;
    }
    value5 = scratch1 + 240u;
    if (value6 == value5) {
        value3 = scratch1;
        goto done19;
    }
    value3 = scratch1;
    do {
        if (load<U32>(scratch1, 468) != 4294967295u) {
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
            store<U8>(value3, 236, U32(load<U8>(scratch1, 476)));
            store<U32>(value3, 232, load<U32>(scratch1, 472));
            value3 = value3 + 240u;
        }
        scratch1 = value5;
        value5 = scratch1 + 240u;
        word0 = value5;
    } while (word0 != value6);
    value7 = load<U32>(5715784u, 0);
    value4 = load<U32>(5715792u, 0);
done19:;
    value6 = value4 + (value7 * 240u);
    if (value3 != value6) {
        scratch1 = value3;
        do {
            value7 = load<U32>(scratch1, 228);
            if (value7 != 4294967295u) {
                value5 = load<U32>(scratch1, 200);
                if (value5) {
                    store<U32>(value5, 196, load<U32>(scratch1, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != scratch1) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(scratch1, 196));
            done34:;
                value8 = load<U32>(scratch1, 196);
                if (value8) {
                    store<U32>(value8, 200, value5);
                }
                store<U64>(scratch1, 196, 0ull);
                releasecanvasid(value7);
                store<U32>(scratch1, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(scratch1, 196)) goto done3;
            if (load<U32>(scratch1, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == scratch1) goto done3;
            scratch1 = scratch1 + 240u;
            word0 = scratch1;
        } while (word0 != value6);
    }
    value5 = 0u;
    store<U32>(5715784u, 0, (sdiv<S32>((value3 - value4), 240u)));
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
    store<F32>(frame, 464, value10);
    value23 = F64(value10);
    value24 = value23 * 1.1;
    value3 = load<U32>(5715784u, 0);
    if (value3) {
        scratch1 = load<U32>(5715792u, 0);
        value6 = scratch1 + (value3 * 240u);
        value13 = F32((value23 * 1.4286));
        value11 = F32((value23 * 0.8333));
        value4 = 0u;
        do {
            if (U32(load<U8>(scratch1, 236)) != value9) goto done40;
            value12 = load<F32>(scratch1, 232);
            real0 = value12;
            if (real0 < value11) goto done40;
            if (value12 > value13) goto done40;
            value3 = U32(U32(value10 <= value12) ? U32(U32(value24 >= F64(value12)) ? 2u : 1u) : 0u);
            if (!value4) goto done41;
            if (S32(value3) > S32(value5)) goto done41;
            if (value3 != value5) goto done40;
            if (!U32(value12 > load<F32>(value4, 232))) goto done40;
        done41:;
            value4 = scratch1;
            value5 = value3;
        done40:;
            scratch1 = scratch1 + 240u;
            word0 = scratch1;
        } while (word0 != value6);
        if (value4) goto done37;
    }
    value12 = load<F32>(5715800u, 0);
    value13 = load<F32>(5715808u, 0);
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
    real1 = load<F32>(5715804u, 0);
    real1 = (real1 - load<F32>(5715796u, 0)) * value10;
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
    value16 = -load<F32>(5715796u, 0);
    value13 = value14 + (value13 + (value10 * value11));
    value14 = load<F32>(5715800u, 0);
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
    if (!(!load<U8>(6558816u, 0))) goto branch46;
    framebase = clientmem::pushframe(1296);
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
    store<U64>(framebase, 872, 4656722015798951936ull);
    store<U64>(framebase, 864, 13880094054801211392ull);
    value5 = recordwriters519(value3, (framebase + 864u), 0u, 0u);
    if (load<U8>(framebase, 848)) {
        value3 = load<U32>(framebase, 840);
        if (!value3) goto done48;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done48;
        indirect371((value3 + 4u));
        freeblock(value3);
    done48:;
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
    store<U8>(framebase, 406, 0u);
    store<U32>(framebase, 376, (framebase + 312u));
    store<U32>(framebase, 300, (framebase + 268u));
    store<U64>(framebase, 380, 137438953472ull);
    store<U64>(framebase, 304, 274877906944ull);
    store<U8>(framebase, 424, 0u);
    store<U8>(framebase, 416, 0u);
    store<U16>(framebase, 404, 0u);
    store<U32>(framebase, 400, 4294967295u);
    store<U16>(framebase, 388, 0u);
    store<U64>(framebase, 260, 274877906944ull);
    store<U8>(framebase, 420, 0u);
    store<U8>(framebase, 408, 0u);
    store<U64>(framebase, 392, 4ull);
    store<U32>(framebase, 256, framebase);
    store<U64>(framebase, 872, 4715268810941136896ull);
    store<U64>(framebase, 864, 13938640849943396352ull);
    value6 = recordwriters519(framebase, (framebase + 864u), 0u, 0u);
    if (load<U8>(framebase, 416)) {
        value3 = load<U32>(framebase, 408);
        if (!value3) goto done52;
        value7 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value7 - 1u));
        if (value7 != 1u) goto done52;
        indirect371((value3 + 4u));
        freeblock(value3);
    done52:;
        store<U8>(framebase, 416, 0u);
    }
    if (load<U8>(framebase, 424)) {
        value3 = load<U32>(framebase, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(framebase, 420, 4294967295u);
        }
        store<U8>(framebase, 424, 0u);
    }
    owners563((framebase + 864u), value5, value6);
    if (!load<U8>(framebase, 424)) goto done55;
    value3 = load<U32>(framebase, 420);
    if (value3 == 4294967295u) goto done55;
    releasepathid(value3);
    store<U32>(framebase, 420, 4294967295u);
done55:;
    if (!load<U8>(framebase, 416)) goto done56;
    value3 = load<U32>(framebase, 408);
    if (!value3) goto done56;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done56;
    indirect371((value3 + 4u));
    freeblock(value3);
done56:;
    if (!(U32(load<U8>(framebase, 384)) & 1u)) goto done57;
    value3 = load<U32>(framebase, 376);
    if (!value3) goto done57;
    freeblock(value3);
done57:;
    if (!(U32(load<U8>(framebase, 308)) & 1u)) goto done58;
    value3 = load<U32>(framebase, 300);
    if (!value3) goto done58;
    freeblock(value3);
done58:;
    if (!(U32(load<U8>(framebase, 264)) & 1u)) goto done59;
    value3 = load<U32>(framebase, 256);
    if (!value3) goto done59;
    freeblock(value3);
done59:;
    if (!load<U8>(framebase, 856)) goto done60;
    value3 = load<U32>(framebase, 852);
    if (value3 == 4294967295u) goto done60;
    releasepathid(value3);
    store<U32>(framebase, 852, 4294967295u);
done60:;
    if (!load<U8>(framebase, 848)) goto done61;
    value3 = load<U32>(framebase, 840);
    if (!value3) goto done61;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done61;
    indirect371((value3 + 4u));
    freeblock(value3);
done61:;
    if (!(U32(load<U8>(framebase, 816)) & 1u)) goto done62;
    value3 = load<U32>(framebase, 808);
    if (!value3) goto done62;
    freeblock(value3);
done62:;
    if (!(U32(load<U8>(framebase, 740)) & 1u)) goto done63;
    value3 = load<U32>(framebase, 732);
    if (!value3) goto done63;
    freeblock(value3);
done63:;
    if (!(U32(load<U8>(framebase, 696)) & 1u)) goto done64;
    value3 = load<U32>(framebase, 688);
    if (!value3) goto done64;
    freeblock(value3);
done64:;
    value3 = framebase + 432u;
    value5 = framebase + 864u;
    browserhooks403(value3, value5, 5.0f, 1u, 1u, 1.0f);
    owners563(6558388u, value5, value3);
    if (!load<U8>(framebase, 856)) goto done65;
    value3 = load<U32>(framebase, 852);
    if (value3 == 4294967295u) goto done65;
    releasepathid(value3);
    store<U32>(framebase, 852, 4294967295u);
done65:;
    if (!load<U8>(framebase, 848)) goto done66;
    value3 = load<U32>(framebase, 840);
    if (!value3) goto done66;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done66;
    indirect371((value3 + 4u));
    freeblock(value3);
done66:;
    if (!(U32(load<U8>(framebase, 816)) & 1u)) goto done67;
    value3 = load<U32>(framebase, 808);
    if (!value3) goto done67;
    freeblock(value3);
done67:;
    if (!(U32(load<U8>(framebase, 740)) & 1u)) goto done68;
    value3 = load<U32>(framebase, 732);
    if (!value3) goto done68;
    freeblock(value3);
done68:;
    if (!(U32(load<U8>(framebase, 696)) & 1u)) goto done69;
    value3 = load<U32>(framebase, 688);
    if (!value3) goto done69;
    freeblock(value3);
done69:;
    if (!U32(load<U8>((framebase + 1288u), 0u))) goto done70;
    value3 = load<U32>(framebase, 1284);
    if (value3 == 4294967295u) goto done70;
    releasepathid(value3);
    store<U32>(framebase, 1284, 4294967295u);
done70:;
    if (!U32(load<U8>((framebase + 1280u), 0u))) goto done71;
    value3 = load<U32>(framebase, 1272);
    if (!value3) goto done71;
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, (value5 - 1u));
    if (value5 != 1u) goto done71;
    indirect371((value3 + 4u));
    freeblock(value3);
done71:;
    if (!(U32(load<U8>((framebase + 1248u), 0u)) & 1u)) goto done72;
    value3 = load<U32>((framebase + 1240u), 0u);
    if (!value3) goto done72;
    freeblock(value3);
done72:;
    if (!(U32(load<U8>((framebase + 1172u), 0u)) & 1u)) goto done73;
    value3 = load<U32>((framebase + 1164u), 0u);
    if (!value3) goto done73;
    freeblock(value3);
done73:;
    if (!(U32(load<U8>(framebase, 1128)) & 1u)) goto done74;
    value3 = load<U32>(framebase, 1120);
    if (!value3) goto done74;
    freeblock(value3);
done74:;
    clientmem::popframe(framebase, 1296);
    store<U8>(6558816u, 0, 1u);
branch46:;
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 474, 255u);
    store<U16>(frame, 472, 65535u);
    store<U16>(frame, 12, 65535u);
    setfillcolor((frame + 232u), (frame + 12u));
    scratch1 = owners382(6558388u);
    if (load<U32>(scratch1, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(scratch1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6558776u, 0)));
    }
    scratch1 = frame + 232u;
    word0 = copymemory(scratch1, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5715784u, scratch1);
    word0 = load<U32>(5715792u, 0);
    value4 = (word0 + (load<U32>(5715784u, 0) * 240u)) - 240u;
    value5 = load<U32>(frame, 460);
    if (value5 == 4294967295u) goto done37;
    value3 = load<U32>(frame, 432);
    if (value3) {
        store<U32>(value3, 196, load<U32>(frame, 428));
        goto done77;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done77;
    scratch1 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, scratch1);
    goto done76;
done77:;
    scratch1 = load<U32>(frame, 428);
done76:;
    if (scratch1) {
        store<U32>(scratch1, 200, value3);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value17 = load<F32>(5715804u, 0);
    value10 = load<F32>(5715796u, 0);
    value13 = load<F32>(value4, 232);
    value16 = load<F32>(5715808u, 0);
    value12 = load<F32>(5715800u, 0);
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
        value23 = F64(value4) / 255.0;
        if (value23 != 1.0) {
            value23 = value23 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value23, 1.0);
            value23 = U32(value23 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value23);
            setopacity(load<U32>(frame, 460), F32(value23));
            word1 = load<U8>(input, 219);
            goto done89;
        }
        word1 = value4;
    done89:;
        value4 = word1 & 255u;
        if (value4) {
            value14 = F32((255.0 / F64(value4)));
            value15 = value14 * F32(U32(load<U8>(input, 217)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done91;
            }
            word1 = 0u;
        done91:;
            word1 = word1 << 8;
            value15 = value14 * F32(U32(load<U8>(input, 218)));
            value15 = U32(value15 < 255.0f) ? value15 : 255.0f;
            if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value15);
                goto done93;
            }
            word2 = 0u;
        done93:;
            value4 = word1 | (word2 << 16);
            value14 = value14 * F32(U32(load<U8>(input, 216)));
            value14 = U32(value14 < 255.0f) ? value14 : 255.0f;
            if (U32(value14 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done95;
            }
            word1 = 0u;
        done95:;
            word1 = word1 | value4;
            goto done90;
        }
        word1 = 0u;
    done90:;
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
        if (load<U32>(frame, 460) == 4294967295u) goto done82;
        applytransform(input);
        word0 = load<U32>(input, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value13, value16, value10, value12, value17, value11);
        store<F64>(frame, 440, clockms());
        value5 = load<U32>(frame, 460);
        if (value5 == 4294967295u) goto done82;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done84;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done84;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done83;
    }
    if (load<U32>(value4, 228) == 4294967295u) goto done81;
    applytransform(input);
    word0 = load<U32>(input, 228);
    drawcanvasregion(word0, load<U32>(value4, 228), 0.0f, 0.0f, value13, value16, value10, value12, value17, value11);
    store<F64>(value4, 208, clockms());
    goto done81;
done84:;
    value3 = load<U32>(frame, 428);
done83:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done82:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done81:;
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

// 原函式 7191
void paths7191(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    U32 word0, word1;
    F64 value17 = 0, value18 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value13 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 32);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value17 = F64(value3);
    value18 = trigsine(value17);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value17));
    value4 = F32(value18);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 32, (F32((decimal1 + F64(load<F32>(arg1, 32))))));
done2:;
    value12 = U32(load<U8>(arg3, 10));
    value14 = U32(load<U8>(arg3, 9));
    value15 = U32(load<U8>(arg3, 11));
    value16 = U32(load<U8>(arg3, 8));
    arg1 = U32(load<U16>(arg1, 4));
    store<U32>(arg2, 60, 1074790400u);
    setlinewidth(load<U32>(arg2, 228), 2.25f);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    word0 = frame;
    value3 = 1.0f - (F32((F64(value15) / 255.0)));
    value4 = ((value3 * 0.4117647111415863f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done5;
    }
    word1 = 0u;
done5:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    store<U8>(frame, 26, arg3);
    word0 = frame;
    value12 = U32(((arg1 & 65280u) >> 8) > 6u) ? 9109353u : 16771177u;
    value4 = ((value3 * (F32(((F64(((value12 >> 8) & 255u))) / 255.0)))) + (F32((F64(value14) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg1 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value3 = ((value3 * (F32(((F64((value12 >> 16))) / 255.0)))) + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done9;
    }
    word1 = 0u;
done9:;
    value12 = word1;
    store<U8>(word0, 24, word1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    word0 = frame;
    value17 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done11;
    }
    word1 = 0u;
done11:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done13;
    }
    word1 = 0u;
done13:;
    store<U8>(word0, 16, word1);
    word0 = frame;
    value17 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value17 = values379(((value17 * value17) * 255.0));
    if (U32(value17 < 4294967296.0) & U32(value17 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value17);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 17, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg2, (frame + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    rectpath(word0, -10.60660171508789f, -10.60660171508789f, 21.21320343017578f, 21.21320343017578f);
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7194
void paths7194(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F64 value8 = 0, value9 = 0, decimal1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, real2;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value5 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) < 4u) goto done2;
        store<U8>(arg2, 48, 1u);
        value12 = load<F32>(arg2, 16);
        value10 = load<F32>(arg2, 0);
        value11 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value12 + ((value10 * 0.0f) + (value11 * 0.0f))));
        value16 = load<F32>(arg2, 20);
        value13 = value16 * 0.0f;
        value14 = load<F32>(arg2, 4);
        real2 = value14 * (-1.2246469e-16f);
        value15 = load<F32>(arg2, 12);
        store<F32>(arg2, 12, (value13 + (real2 - value15)));
        value12 = value12 * 0.0f;
        store<F32>(arg2, 8, (value12 + ((value10 * (-1.2246469e-16f)) - value11)));
        store<F32>(arg2, 0, (value12 + ((value11 * 1.2246469e-16f) - value10)));
        store<F32>(arg2, 20, (value16 + ((value14 * 0.0f) + (value15 * 0.0f))));
        store<F32>(arg2, 4, (value13 + ((value15 * 1.2246469e-16f) - value14)));
        goto done2;
    }
    value10 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value13 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value13 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value11 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 4);
    value16 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value11 + ((value12 * 0.0f) + (value16 * 0.0f))));
    value8 = F64(value10);
    value9 = trigsine(value8);
    value17 = value11 * 0.0f;
    value10 = F32(trigcosine(value8));
    value11 = F32(value9);
    store<F32>(arg2, 12, (value17 + ((value16 * value10) - (value12 * value11))));
    value13 = value13 * 0.0f;
    store<F32>(arg2, 8, (value13 + ((value15 * value10) - (value14 * value11))));
    store<F32>(arg2, 4, (value17 + ((value12 * value10) + (value16 * value11))));
    store<F32>(arg2, 0, (value13 + ((value14 * value10) + (value15 * value11))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value4 = U32(load<U8>(arg3, 9));
    arg1 = U32(load<U8>(arg3, 10));
    value6 = U32(load<U8>(arg3, 11));
    value7 = U32(load<U8>(arg3, 8));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 7.0f, 0.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.500000476837158f, 6.062177658081055f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.4999992847442627f, -6.062178134918213f);
    closepath(load<U32>(arg2, 228));
    word0 = frame;
    value10 = (1.0f - (F32((F64(value6) / 255.0)))) * 0.20000000298023224f;
    value11 = (value10 + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    store<U8>(frame, 26, arg3);
    word0 = frame;
    value11 = (value10 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done6;
    }
    word1 = 0u;
done6:;
    arg1 = word1;
    store<U8>(word0, 24, word1);
    word0 = frame;
    value10 = (value10 + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done8;
    }
    word1 = 0u;
done8:;
    value4 = word1;
    store<U8>(word0, 25, word1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    word0 = frame;
    value8 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done10;
    }
    word1 = 0u;
done10:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg2, (frame + 8u));
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value5, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7196
void paths7196(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 value11 = 0, value12 = 0, word0, word1;
    F64 value13 = 0, value14 = 0, value15 = 0;
    value11 = stackptr + 4294967232u;
    stackptr = value11;
    store<U64>(value11, 56, load<U64>(arg2, 16));
    store<U64>(value11, 48, load<U64>(arg2, 8));
    store<U64>(value11, 40, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value4 = load<F32>(arg2, 8);
        value3 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
            goto done2;
        }
        value5 = load<F32>(arg2, 16);
        value6 = value4 * 0.0f;
        value7 = value5 + ((value3 * 5.0f) + value6);
        value8 = value5 * 0.0f;
        value5 = value8 + (value3 + value6);
        value3 = value8 + ((value3 * 0.0f) + value4);
        store<F32>(arg2, 16, (value7 + ((value5 * 0.0f) + (value3 * 0.0f))));
        value4 = value7 * 0.0f;
        store<F32>(arg2, 8, (value4 + ((value5 * (-1.2246469e-16f)) - value3)));
        store<F32>(arg2, 0, (value4 + ((value3 * 1.2246469e-16f) - value5)));
        value4 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value5 = load<F32>(arg2, 12);
        value6 = value5 * 0.0f;
        value7 = value4 + ((value3 * 5.0f) + value6);
        value8 = value7 * 0.0f;
        value9 = value4 * 0.0f;
        value4 = value9 + ((value3 * 0.0f) + value5);
        value3 = value9 + (value3 + value6);
        store<F32>(arg2, 4, (value8 + ((value4 * 1.2246469e-16f) - value3)));
        store<F32>(arg2, 20, (value7 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value8 + ((value3 * (-1.2246469e-16f)) - value4)));
        goto done2;
    }
    value14 = clockms();
    if (load<U8>(4648928u, 0)) {
        value13 = load<F64>(4648920u, 0);
        goto done5;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(value11, 16, 0u);
        value12 = browserint(4614215u, 303300u, (value11 + 16u));
        store<U8>(4648913u, 0, 1u);
        value12 = value12 != 0u;
        store<U8>(4648912u, 0, value12);
        goto done7;
    }
    value12 = U32(load<U8>(4648912u, 0));
done7:;
    value13 = browserdouble(((value12 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value13);
done5:;
    value15 = load<F64>(arg1, 56);
    value9 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value9 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value7 * 0.0f) + (value8 * 0.0f))));
    value10 = value3 * 0.0f;
    value13 = values453((((value14 - value13) - value15) * 0.01), 6.283185307179586);
    value3 = F32(trigcosine(value13));
    value4 = F32(trigsine(value13));
    store<F32>(arg2, 12, (value10 + ((value8 * value3) - (value7 * value4))));
    value9 = value9 * 0.0f;
    store<F32>(arg2, 8, (value9 + ((value6 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value7 * value3) + (value8 * value4))));
    store<F32>(arg2, 0, (value9 + ((value5 * value3) + (value6 * value4))));
done2:;
    store<U8>(arg2, 48, 1u);
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word0 = 0u;
done9:;
    arg1 = word0;
    value12 = U32(load<U8>(arg3, 9));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(value11, 14, arg1);
    store<U8>(value11, 34, arg1);
    word0 = value11;
    value4 = (value3 + (F32((F64(arg3) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done11;
    }
    word1 = 0u;
done11:;
    arg3 = word1;
    store<U8>(word0, 32, word1);
    word0 = value11;
    value3 = (value3 + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done13;
    }
    word1 = 0u;
done13:;
    value12 = word1;
    store<U8>(word0, 33, word1);
    store<U16>(value11, 12, U32(load<U16>(value11, 32)));
    setfillcolor(arg2, (value11 + 12u));
    word0 = value11;
    value13 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done15;
    }
    word1 = 0u;
done15:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = value11;
    value13 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 25, word1);
    word0 = value11;
    value13 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value13 = values379(((value13 * value13) * 255.0));
    if (U32(value13 < 4294967296.0) & U32(value13 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value13);
        goto done19;
    }
    word1 = 0u;
done19:;
    store<U8>(word0, 24, word1);
    store<U8>(value11, 26, arg1);
    store<U16>(value11, 8, U32(load<U16>(value11, 24)));
    setstrokecolor(arg2, (value11 + 8u));
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 15.0f, -1.5707963705062866f, 1.5707963705062866f, 0u);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 10.0f, 0.0f, 0.0f, -15.0f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    store<U64>(arg2, 16, load<U64>(value11, 56));
    store<U64>(arg2, 8, load<U64>(value11, 48));
    store<U64>(arg2, 0, load<U64>(value11, 40));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(value11, 64);
}

// 原函式 7197
void paths7197(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, real2;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * -0.8414709568023682f) + (value3 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.5403022766113281f) + (value3 * 0.8414709568023682f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * -0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * 0.8414709568023682f))));
            goto done3;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + (value4 + (value3 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) - value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 - value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + (value3 + (value4 * 6.123234e-17f))));
    done3:;
        store<U8>(arg2, 48, 1u);
    }
    store<U32>(arg2, 60, 1084227584u);
    setlinewidth(load<U32>(arg2, 228), 5.0f);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    value7 = U32(load<U8>(arg3, 9));
    value9 = U32(load<U8>(arg3, 8));
    word0 = arg1;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.20000000298023224f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word1 = 0u;
done6:;
    value8 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value4 = (value3 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    arg3 = word1;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value3 = (value3 + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done10;
    }
    word1 = 0u;
done10:;
    value7 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, value8);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 12u));
    store<U8>(arg1, 10, value8);
    store<U8>(arg1, 17, arg3);
    store<U8>(arg1, 16, value7);
    store<U8>(arg1, 18, value8);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setstrokecolor(arg2, (arg1 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 11.0f, 0.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -11.0f, -6.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -11.0f, 6.0f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

// 原函式 7204
void paths7204(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0;
    F64 minimum;
    F32 value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    value7 = U32(load<U8>(arg3, 9));
    value8 = U32(load<U8>(arg3, 10));
    value9 = U32(load<U8>(arg3, 11));
    value10 = U32(load<U8>(arg3, 8));
    value4 = load<F64>(arg2, 168);
    value3 = value4 * 0.7;
    minimum = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value3);
    setopacity(load<U32>(arg2, 228), F32(value3));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    word0 = arg1;
    value5 = 1.0f - (F32((F64(value9) / 255.0)));
    value6 = (value5 + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done2;
    }
    word1 = 0u;
done2:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value6 = (value5 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done4;
    }
    word1 = 0u;
done4:;
    value7 = word1;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value5 = (value5 + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done6;
    }
    word1 = 0u;
done6:;
    value8 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setstrokecolor(arg2, (arg1 + 12u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    value3 = load<F64>(arg2, 168) * 0.5;
    const F64 minimum2 = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value3);
    setopacity(load<U32>(arg2, 228), F32(value3));
    store<U8>(arg1, 10, arg3);
    store<U8>(arg1, 17, value7);
    store<U8>(arg1, 16, value8);
    store<U8>(arg1, 18, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 10.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 4.0f, -4.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    const F64 minimum3 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum3;
    store<F64>(arg2, 168, value4);
    setopacity(load<U32>(arg2, 228), F32(value4));
    clientmem::popframe(arg1, 32);
}

// 原函式 7211
void paths7211(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    F32 value9 = 0, value10 = 0;
    frame = clientmem::pushframe(32);
    value5 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 10));
    value7 = U32(load<U8>(arg3, 11));
    value8 = U32(load<U8>(arg3, 8));
    beginpath(load<U32>(arg2, 228));
    arg1 = U32(load<U8>(arg1, 5));
    applytransform(arg2);
    value3 = F64((F32((((F64(U32(U32(arg1 < 8u) ? arg1 : 8u))) * 0.5) + 13.0))));
    ellipsepath(load<U32>(arg2, 228), 0.0f, 0.0f, (F32((value3 * 0.85))), (F32((value3 * 1.15))), 0.0f);
    word0 = frame;
    value9 = 1.0f - (F32((F64(value7) / 255.0)));
    value10 = ((value9 * 0.7215686440467834f) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done2;
    }
    word1 = 0u;
done2:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    store<U8>(frame, 26, arg3);
    word0 = frame;
    value10 = (value9 + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg1 = word1;
    store<U8>(word0, 24, word1);
    word0 = frame;
    value9 = ((value9 * 0.9411764740943909f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done6;
    }
    word1 = 0u;
done6:;
    value5 = word1;
    store<U8>(word0, 25, word1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    word0 = frame;
    value3 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done8;
    }
    word1 = 0u;
done8:;
    arg3 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value3 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg2, (frame + 8u));
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    clientmem::popframe(frame, 32);
}

// 原函式 7217
void paths7217(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0;
    F32 value4 = 0, value5 = 0;
    U32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, word0, word1;
    arg1 = clientmem::pushframe(48);
    value6 = U32(load<U8>(arg3, 9));
    value7 = U32(load<U8>(arg3, 10));
    value8 = U32(load<U8>(arg3, 11));
    value9 = U32(load<U8>(arg3, 8));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 16.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    word0 = arg1;
    value4 = (1.0f - (F32((F64(value8) / 255.0)))) * 0.20000000298023224f;
    value5 = (value4 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done2;
    }
    word1 = 0u;
done2:;
    arg3 = word1;
    store<U8>(word0, 22, word1);
    store<U8>(arg1, 42, arg3);
    word0 = arg1;
    value5 = (value4 + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done4;
    }
    word1 = 0u;
done4:;
    value7 = word1;
    store<U8>(word0, 40, word1);
    word0 = arg1;
    value4 = (value4 + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word1 = 0u;
done6:;
    value6 = word1;
    store<U8>(word0, 41, word1);
    store<U16>(arg1, 20, U32(load<U16>(arg1, 40)));
    setfillcolor(arg2, (arg1 + 20u));
    word0 = arg1;
    value3 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done8;
    }
    word1 = 0u;
done8:;
    arg3 = word1;
    store<U8>(word0, 18, word1);
    word0 = arg1;
    value3 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 33, word1);
    word0 = arg1;
    value3 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value3 = values379(((value3 * value3) * 255.0));
    if (U32(value3 < 4294967296.0) & U32(value3 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value3);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 32, word1);
    store<U8>(arg1, 34, arg3);
    store<U16>(arg1, 16, U32(load<U16>(arg1, 32)));
    setstrokecolor(arg2, (arg1 + 16u));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    store<U8>(arg1, 14, 204u);
    store<U8>(arg1, 26, 204u);
    store<U16>(arg1, 24, 52428u);
    store<U16>(arg1, 12, 52428u);
    setfillcolor(arg2, (arg1 + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 6.0f, -6.0f, 4.599999904632568f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 48);
}

// 原函式 7218
void paths7218(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1;
    F64 value14 = 0, decimal1;
    F32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    F32 value21 = 0, value22 = 0;
    frame = clientmem::pushframe(144);
    value4 = U32(load<U8>(arg3, 10));
    value5 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 11));
    value7 = U32(load<U8>(arg3, 8));
    if (!load<U8>(arg3, 12)) {
        decimal1 = F64(load<F32>(arg3, 0)) * 0.01;
        value16 = F32((decimal1 + F64(load<F32>(arg1, 56))));
        store<F32>(arg1, 56, value16);
        store<U8>(arg2, 48, 1u);
        value15 = load<F32>(arg2, 20);
        value17 = load<F32>(arg2, 4);
        value18 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value15 + ((value17 * 0.0f) + (value18 * 0.0f))));
        value20 = load<F32>(arg2, 16);
        value19 = load<F32>(arg2, 0);
        value21 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value20 + ((value19 * 0.0f) + (value21 * 0.0f))));
        value22 = value15 * 0.0f;
        value14 = F64(value16);
        value16 = F32(trigcosine(value14));
        value15 = F32(trigsine(value14));
        store<F32>(arg2, 12, (value22 + ((value18 * value16) - (value17 * value15))));
        value20 = value20 * 0.0f;
        store<F32>(arg2, 8, (value20 + ((value21 * value16) - (value19 * value15))));
        store<F32>(arg2, 4, (value22 + ((value17 * value16) + (value18 * value15))));
        store<F32>(arg2, 0, (value20 + ((value19 * value16) + (value21 * value15))));
    }
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = frame;
    value16 = 1.0f - (F32((F64(value6) / 255.0)));
    value17 = F32((F64(value4) / 255.0));
    value15 = (value16 + value17) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done5;
    }
    word1 = 0u;
done5:;
    value6 = word1;
    store<U8>(word0, 54, word1);
    word0 = frame;
    value18 = F32((F64(value5) / 255.0));
    value15 = (value16 + value18) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done7;
    }
    word1 = 0u;
done7:;
    value8 = word1;
    store<U8>(word0, 137, word1);
    word0 = frame;
    value19 = F32((F64(value7) / 255.0));
    value15 = (value16 + value19) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done9;
    }
    word1 = 0u;
done9:;
    value9 = word1;
    store<U8>(word0, 136, word1);
    store<U8>(frame, 138, value6);
    store<U16>(frame, 52, U32(load<U16>(frame, 136)));
    setfillcolor(arg2, (frame + 52u));
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done11;
    }
    word1 = 0u;
done11:;
    value4 = word1;
    store<U8>(word0, 50, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value8) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done13;
    }
    word1 = 0u;
done13:;
    value10 = word1;
    store<U8>(word0, 129, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value9) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done15;
    }
    word1 = 0u;
done15:;
    value11 = word1;
    store<U8>(word0, 128, word1);
    store<U8>(frame, 130, value4);
    store<U16>(frame, 48, U32(load<U16>(frame, 128)));
    setstrokecolor(arg2, (frame + 48u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, -1.5707963705062866f, 1.5707963705062866f, 0u);
    word0 = frame;
    value16 = value16 * 0.20000000298023224f;
    value15 = (value16 + value17) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done17;
    }
    word1 = 0u;
done17:;
    value5 = word1;
    store<U8>(word0, 46, word1);
    word0 = frame;
    value15 = (value16 + value18) * 255.0f;
    if (U32(value15 < 4294967296.0f) & U32(value15 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value15);
        goto done19;
    }
    word1 = 0u;
done19:;
    value12 = word1;
    store<U8>(word0, 121, word1);
    word0 = frame;
    value16 = (value16 + value19) * 255.0f;
    if (U32(value16 < 4294967296.0f) & U32(value16 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value16);
        goto done21;
    }
    word1 = 0u;
done21:;
    value13 = word1;
    store<U8>(word0, 120, word1);
    store<U8>(frame, 122, value5);
    store<U16>(frame, 44, U32(load<U16>(frame, 120)));
    setfillcolor(arg2, (frame + 44u));
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done23;
    }
    word1 = 0u;
done23:;
    arg3 = word1;
    store<U8>(word0, 42, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done25;
    }
    word1 = 0u;
done25:;
    value7 = word1;
    store<U8>(word0, 113, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done27;
    }
    word1 = 0u;
done27:;
    arg1 = word1;
    store<U8>(word0, 112, word1);
    store<U8>(frame, 114, arg3);
    store<U16>(frame, 40, U32(load<U16>(frame, 112)));
    setstrokecolor(arg2, (frame + 40u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 6.0f, 6.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 38, value5);
    store<U8>(frame, 105, value12);
    store<U8>(frame, 104, value13);
    store<U8>(frame, 106, value5);
    store<U16>(frame, 36, U32(load<U16>(frame, 104)));
    setfillcolor(arg2, (frame + 36u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, -6.0f, 6.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 34, value6);
    store<U8>(frame, 97, value8);
    store<U8>(frame, 96, value9);
    store<U8>(frame, 98, value6);
    store<U16>(frame, 32, U32(load<U16>(frame, 96)));
    setfillcolor(arg2, (frame + 32u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, -1.5707963705062866f, 0.0f, 0u);
    store<U8>(frame, 30, arg3);
    store<U8>(frame, 89, value7);
    store<U8>(frame, 88, arg1);
    store<U8>(frame, 90, arg3);
    store<U16>(frame, 28, U32(load<U16>(frame, 88)));
    setstrokecolor(arg2, (frame + 28u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 1.5707963705062866f, -1.5707963705062866f, 0u);
    store<U8>(frame, 26, value4);
    store<U8>(frame, 81, value10);
    store<U8>(frame, 80, value11);
    store<U8>(frame, 82, value4);
    store<U16>(frame, 24, U32(load<U16>(frame, 80)));
    setstrokecolor(arg2, (frame + 24u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 1.5707963705062866f, 0u);
    store<U8>(frame, 22, arg3);
    store<U8>(frame, 73, value7);
    store<U8>(frame, 72, arg1);
    store<U8>(frame, 74, arg3);
    store<U16>(frame, 20, U32(load<U16>(frame, 72)));
    setstrokecolor(arg2, (frame + 20u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 6.0f, 6.0f, 1.5707963705062866f, -1.5707963705062866f, 0u);
    store<U8>(frame, 18, arg3);
    store<U8>(frame, 65, value7);
    store<U8>(frame, 64, arg1);
    store<U8>(frame, 66, arg3);
    store<U16>(frame, 16, U32(load<U16>(frame, 64)));
    setstrokecolor(arg2, (frame + 16u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, -6.0f, 6.0f, -1.5707963705062866f, 1.5707963705062866f, 0u);
    store<U8>(frame, 14, value4);
    store<U8>(frame, 57, value10);
    store<U8>(frame, 56, value11);
    store<U8>(frame, 58, value4);
    store<U16>(frame, 12, U32(load<U16>(frame, 56)));
    setstrokecolor(arg2, (frame + 12u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    clientmem::popframe(frame, 144);
}

// 原函式 7238
void paths7238(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F64 value8 = 0, decimal1;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0;
    frame = clientmem::pushframe(240);
    savecanvas(load<U32>(arg2, 228));
    value7 = copymemory(((frame + 40u) | 4u), arg2, 184u);
    value5 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value9 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value10 = ((value9 * 0.3607843220233917f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done2;
    }
    word1 = 0u;
done2:;
    value4 = word1;
    store<U8>(word0, 22, word1);
    store<U8>(frame, 34, value4);
    word0 = frame;
    value10 = ((value9 * 0.8784313797950745f) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done4;
    }
    word1 = 0u;
done4:;
    value6 = word1;
    store<U8>(word0, 32, word1);
    word0 = frame;
    value9 = ((value9 * 0.7843137383460999f) + (F32((F64(value5) / 255.0)))) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done6;
    }
    word1 = 0u;
done6:;
    value5 = word1;
    store<U8>(word0, 33, word1);
    store<U16>(frame, 20, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 20u));
    word0 = frame;
    value8 = (__builtin_sqrt((F64(value4) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done8;
    }
    word1 = 0u;
done8:;
    value4 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value8 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value4);
    store<U16>(frame, 16, U32(load<U16>(frame, 24)));
    setstrokecolor(arg2, (frame + 16u));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done14;
        value11 = load<F32>(arg2, 16);
        value9 = load<F32>(arg2, 0);
        value10 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 8, (value11 + ((value9 * -0.6442176699638367f) + (value10 * 0.7648422122001648f))));
        store<F32>(arg2, 0, (value11 + ((value9 * 0.7648422122001648f) + (value10 * 0.6442176699638367f))));
        value11 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value11 + ((value9 * 0.0f) + (value10 * 0.0f))));
        value11 = value11 * 0.0f;
        store<F32>(arg2, 12, (value11 + ((value9 * -0.6442176699638367f) + (value10 * 0.7648422122001648f))));
        store<F32>(arg2, 4, (value11 + ((value9 * 0.7648422122001648f) + (value10 * 0.6442176699638367f))));
        goto done15;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value9 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value9);
    value10 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value10 + ((value11 * 0.0f) + (value13 * 0.0f))));
    value12 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value15 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value12 + ((value14 * 0.0f) + (value15 * 0.0f))));
    value16 = value10 * 0.0f;
    value8 = F64(value9);
    value9 = F32(trigcosine(value8));
    value10 = F32(trigsine(value8));
    store<F32>(arg2, 12, (value16 + ((value13 * value9) - (value11 * value10))));
    value12 = value12 * 0.0f;
    store<F32>(arg2, 8, (value12 + ((value15 * value9) - (value14 * value10))));
    store<F32>(arg2, 4, (value16 + ((value11 * value9) + (value13 * value10))));
    store<F32>(arg2, 0, (value12 + ((value14 * value9) + (value15 * value10))));
done15:;
    store<U8>(arg2, 48, 1u);
done14:;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 34))) / 255.0;
    value8 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done18;
    }
    word1 = 0u;
done18:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 33))) / 255.0;
    value8 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U8>(word0, 233, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 32))) / 255.0;
    value8 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done22;
    }
    word1 = 0u;
done22:;
    store<U8>(word0, 232, word1);
    store<U8>(frame, 234, arg3);
    store<U16>(frame, 12, U32(load<U16>(frame, 232)));
    setstrokecolor(arg2, (frame + 12u));
    store<U8>(frame, 10, U32(load<U8>(frame, 34)));
    store<U16>(frame, 8, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 7.0f, 0.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), 3.499999761581421f, 6.062178134918213f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.500000476837158f, 6.062177658081055f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -7.0f, -6.119594218034763e-07f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.4999992847442627f, -6.062178134918213f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), 3.4999992847442627f, -6.062178134918213f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value7, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 240);
}

// 原函式 7239
void paths7239(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0;
    U32 word1;
    F64 value16 = 0, decimal1;
    frame = clientmem::pushframe(224);
    savecanvas(load<U32>(arg2, 228));
    value15 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    value13 = U32(load<U8>(arg3, 9));
    value14 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value3 = (1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)))) * 0.20000000298023224f;
    value4 = (value3 + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done2;
    }
    word1 = 0u;
done2:;
    value12 = word1;
    store<U8>(word0, 14, word1);
    store<U8>(frame, 26, value12);
    word0 = frame;
    value4 = (value3 + (F32((F64(value14) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word1 = 0u;
done4:;
    value14 = word1;
    store<U8>(word0, 24, word1);
    word0 = frame;
    value3 = (value3 + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word1 = 0u;
done6:;
    value13 = word1;
    store<U8>(word0, 25, word1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done8;
    }
    word1 = 0u;
done8:;
    value12 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, value12);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg2, (frame + 8u));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done14;
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.6442176699638367f) + (value4 * 0.7648422122001648f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.7648422122001648f) + (value4 * 0.6442176699638367f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.6442176699638367f) + (value4 * 0.7648422122001648f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.7648422122001648f) + (value4 * 0.6442176699638367f))));
        goto done15;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.002;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value7 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value6 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value4 * 0.0f;
    value16 = F64(value3);
    value3 = F32(trigcosine(value16));
    value4 = F32(trigsine(value16));
    store<F32>(arg2, 12, (value10 + ((value7 * value3) - (value5 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value9 * value3) - (value8 * value4))));
    store<F32>(arg2, 4, (value10 + ((value5 * value3) + (value7 * value4))));
    store<F32>(arg2, 0, (value6 + ((value8 * value3) + (value9 * value4))));
done15:;
    store<U8>(arg2, 48, 1u);
done14:;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 10.0f, 5.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 4.0f, -14.0f, -10.0f, 5.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 4.0f, 0.0f, 10.0f, 5.0f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value15, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7242
void paths7242(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, real2;
    U32 frame = 0, value12 = 0, value13 = 0, word0, word1;
    F64 value14 = 0, decimal1;
    frame = clientmem::pushframe(224);
    if (load<U8>(arg3, 12)) {
        value3 = load<F32>(arg2, 8);
        value4 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value5 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 8, (value5 + ((value4 * 0.8414709568023682f) + (value3 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value5 + ((value4 * 0.5403022766113281f) + (value3 * -0.8414709568023682f))));
            value5 = load<F32>(arg2, 20);
            value3 = load<F32>(arg2, 4);
            value4 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
            value5 = value5 * 0.0f;
            store<F32>(arg2, 12, (value5 + ((value3 * 0.8414709568023682f) + (value4 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value5 + ((value3 * 0.5403022766113281f) + (value4 * -0.8414709568023682f))));
            goto done2;
        }
        value5 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + (value4 + (value3 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value5 + ((value4 * 6.123234e-17f) - value3)));
        value5 = load<F32>(arg2, 20);
        value6 = value5 * 0.0f;
        value3 = load<F32>(arg2, 4);
        real2 = value3 * 6.123234e-17f;
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value6 + (real2 - value4)));
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        store<F32>(arg2, 12, (value6 + (value3 + (value4 * 6.123234e-17f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value3 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value3);
    value4 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value6 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value7 = load<F32>(arg2, 16);
    value8 = load<F32>(arg2, 0);
    value9 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value7 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value4 * 0.0f;
    value14 = F64(value3);
    value3 = F32(trigcosine(value14));
    value4 = F32(trigsine(value14));
    store<F32>(arg2, 12, (value10 + ((value6 * value3) - (value5 * value4))));
    value7 = value7 * 0.0f;
    store<F32>(arg2, 8, (value7 + ((value9 * value3) - (value8 * value4))));
    store<F32>(arg2, 4, (value10 + ((value5 * value3) + (value6 * value4))));
    store<F32>(arg2, 0, (value7 + ((value8 * value3) + (value9 * value4))));
done2:;
    store<U8>(arg2, 48, 1u);
    savecanvas(load<U32>(arg2, 228));
    value13 = copymemory(((frame + 32u) | 4u), arg2, 184u);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value3 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value4 = ((value3 * 0.24705882370471954f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done7;
    }
    word0 = 0u;
done7:;
    arg1 = word0;
    value12 = U32(load<U8>(arg3, 9));
    arg3 = U32(load<U8>(arg3, 8));
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 26, arg1);
    word0 = frame;
    value4 = ((value3 * 0.45490196347236633f) + (F32((F64(arg3) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done9;
    }
    word1 = 0u;
done9:;
    arg3 = word1;
    store<U8>(word0, 24, word1);
    word0 = frame;
    value3 = ((value3 * 0.7098039388656616f) + (F32((F64(value12) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done11;
    }
    word1 = 0u;
done11:;
    value12 = word1;
    store<U8>(word0, 25, word1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done13;
    }
    word1 = 0u;
done13:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 17, word1);
    word0 = frame;
    value14 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value14 = values379(((value14 * value14) * 255.0));
    if (U32(value14 < 4294967296.0) & U32(value14 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value14);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 16, word1);
    store<U8>(frame, 18, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setstrokecolor(arg2, (frame + 8u));
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 14.0f, 0.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, -12.0f, -14.0f, 0.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, 12.0f, 14.0f, 0.0f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    store<U32>(arg2, 60, 1073741824u);
    setlinewidth(load<U32>(arg2, 228), 2.0f);
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 14.0f, 0.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, -3.0f, -14.0f, 0.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7244
void paths7244(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest8;
    U32 copydest10;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 copydest4;
    U32 copydest5;
    U32 copydest6;
    U32 copydest7;
    U32 copydest11;
    U32 copydest12;
    U32 copydest13;
    U32 copydest14;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, value22 = 0, value23 = 0, value24 = 0, value26 = 0;
    U32 copydest2;
    U32 copydest9;
    U32 value27 = 0, word0;
    F32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0;
    F32 value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0, value39 = 0;
    F32 value40 = 0, real0, real1, real2, real3, real4;
    F32 real5;
    F64 value41 = 0, value42 = 0, value43 = 0, decimal1;
    frame = clientmem::pushframe(224);
    if (load<U8>(arg3, 12)) {
        value30 = load<F32>(arg2, 8);
        value28 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value29 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value29 + ((value28 * 0.0f) + (value30 * 0.0f))));
            value29 = value29 * 0.0f;
            store<F32>(arg2, 8, (value29 + ((value28 * 0.8414709568023682f) + (value30 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value29 + ((value28 * 0.5403022766113281f) + (value30 * -0.8414709568023682f))));
            value29 = load<F32>(arg2, 20);
            value30 = load<F32>(arg2, 4);
            value28 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value29 + ((value30 * 0.0f) + (value28 * 0.0f))));
            value29 = value29 * 0.0f;
            store<F32>(arg2, 12, (value29 + ((value30 * 0.8414709568023682f) + (value28 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value29 + ((value30 * 0.5403022766113281f) + (value28 * -0.8414709568023682f))));
            goto done2;
        }
        value29 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value29 + ((value28 * 0.0f) + (value30 * 0.0f))));
        value29 = value29 * 0.0f;
        store<F32>(arg2, 8, (value29 + (value28 + (value30 * 6.123234e-17f))));
        store<F32>(arg2, 0, (value29 + ((value28 * 6.123234e-17f) - value30)));
        value29 = load<F32>(arg2, 20);
        value32 = value29 * 0.0f;
        value30 = load<F32>(arg2, 4);
        real2 = value30 * 6.123234e-17f;
        value28 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value32 + (real2 - value28)));
        store<F32>(arg2, 20, (value29 + ((value30 * 0.0f) + (value28 * 0.0f))));
        store<F32>(arg2, 12, (value32 + (value30 + (value28 * 6.123234e-17f))));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.001;
    value30 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value30);
    value28 = load<F32>(arg2, 20);
    value29 = load<F32>(arg2, 4);
    value32 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value28 + ((value29 * 0.0f) + (value32 * 0.0f))));
    value34 = load<F32>(arg2, 16);
    value31 = load<F32>(arg2, 0);
    value35 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value34 + ((value31 * 0.0f) + (value35 * 0.0f))));
    value33 = value28 * 0.0f;
    value41 = F64(value30);
    value30 = F32(trigcosine(value41));
    value28 = F32(trigsine(value41));
    store<F32>(arg2, 12, (value33 + ((value32 * value30) - (value29 * value28))));
    value34 = value34 * 0.0f;
    store<F32>(arg2, 8, (value34 + ((value35 * value30) - (value31 * value28))));
    store<F32>(arg2, 4, (value33 + ((value29 * value30) + (value32 * value28))));
    store<F32>(arg2, 0, (value34 + ((value31 * value30) + (value35 * value28))));
done2:;
    store<U8>(arg2, 48, 1u);
    savecanvas(load<U32>(arg2, 228));
    value27 = copymemory(((frame + 8u) | 4u), arg2, 184u);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value30 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value32 = value30 * 0.21176470816135406f;
    value28 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value29 = (value32 + value28) * 255.0f;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done7;
    }
    word0 = 0u;
done7:;
    value13 = word0;
    value34 = value30 * 0.5215686559677124f;
    value29 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value31 = (value34 + value29) * 255.0f;
    if (U32(value31 < 4294967296.0f) & U32(value31 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value31);
        goto done9;
    }
    word0 = 0u;
done9:;
    value14 = word0;
    value31 = value30 * 0.26274511218070984f;
    value35 = (value31 + value28) * 255.0f;
    if (U32(value35 < 4294967296.0f) & U32(value35 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value35);
        goto done11;
    }
    word0 = 0u;
done11:;
    value15 = word0;
    value35 = value30 * 0.6431372761726379f;
    value30 = (value35 + value29) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done13;
    }
    word0 = 0u;
done13:;
    value16 = word0;
    value30 = (value34 + value28) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done15;
    }
    word0 = 0u;
done15:;
    value17 = word0;
    value34 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value30 = (value32 + value34) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done17;
    }
    word0 = 0u;
done17:;
    value11 = word0;
    value30 = (value32 + value29) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done19;
    }
    word0 = 0u;
done19:;
    value18 = word0;
    value30 = (value35 + value28) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done21;
    }
    word0 = 0u;
done21:;
    value19 = word0;
    value30 = (value31 + value34) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done23;
    }
    word0 = 0u;
done23:;
    value12 = word0;
    value30 = (value31 + value29) * 255.0f;
    if (U32(value30 < 4294967296.0f) & U32(value30 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value30);
        goto done25;
    }
    word0 = 0u;
done25:;
    value20 = word0;
    if (load<U8>(arg3, 40)) {
        value16 = 255u;
        value12 = 255u;
        value15 = 255u;
        value13 = 255u;
        value11 = 255u;
        value14 = 255u;
        value18 = 255u;
        value17 = 255u;
        value20 = 255u;
        value19 = 255u;
        real0 = 1.12f;
        goto done27;
    }
    real0 = 1.4f;
done27:;
    value30 = real0;
    value26 = 1u;
    store<U8>(arg2, 48, 1u);
    value29 = load<F32>(arg2, 16);
    value28 = load<F32>(arg2, 0);
    value32 = load<F32>(arg2, 8);
    value31 = value32 * 0.0f;
    value35 = value29 + ((value28 * -15.0f) + value31);
    value29 = value29 * 0.0f;
    value31 = value29 + (value28 + value31);
    value34 = value31 * 0.0f;
    value28 = value29 + ((value28 * 0.0f) + value32);
    value29 = value28 * 0.0f;
    store<F32>(arg2, 16, (value35 + (value34 + value29)));
    value32 = value35 * 0.0f;
    store<F32>(arg2, 8, (value32 + (value34 + (value28 * 0.6000000238418579f))));
    store<F32>(arg2, 0, (value32 + ((value31 * 0.6000000238418579f) + value29)));
    value29 = load<F32>(arg2, 20);
    value28 = load<F32>(arg2, 4);
    value32 = load<F32>(arg2, 12);
    value31 = value32 * 0.0f;
    value35 = value29 + ((value28 * -15.0f) + value31);
    value29 = value29 * 0.0f;
    value31 = value29 + (value28 + value31);
    value34 = value31 * 0.0f;
    value28 = value29 + ((value28 * 0.0f) + value32);
    value29 = value28 * 0.0f;
    store<F32>(arg2, 20, (value35 + (value34 + value29)));
    value32 = value35 * 0.0f;
    store<F32>(arg2, 12, (value32 + (value34 + (value28 * 0.6000000238418579f))));
    store<F32>(arg2, 4, (value32 + ((value31 * 0.6000000238418579f) + value29)));
    value42 = F64(value11) * 0.7152;
    value41 = (F64(value13) * 0.0722) + ((F64(value14) * 0.2126) + value42);
    if (U32(value41 < 4294967296.0) & U32(value41 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value41);
        goto done28;
    }
    word0 = 0u;
done28:;
    value21 = word0;
    value43 = F64(value12) * 0.7152;
    value41 = (F64(value15) * 0.0722) + ((F64(value16) * 0.2126) + value43);
    if (U32(value41 < 4294967296.0) & U32(value41 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value41);
        goto done30;
    }
    word0 = 0u;
done30:;
    value22 = word0;
    value41 = (F64(value17) * 0.0722) + ((F64(value18) * 0.2126) + value42);
    if (U32(value41 < 4294967296.0) & U32(value41 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value41);
        goto done32;
    }
    word0 = 0u;
done32:;
    value23 = word0;
    value41 = (F64(value19) * 0.0722) + ((F64(value20) * 0.2126) + value43);
    if (U32(value41 < 4294967296.0) & U32(value41 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value41);
        goto done34;
    }
    word0 = 0u;
done34:;
    value24 = word0;
    value7 = arg2 + 24u;
    arg3 = 0u;
repeat36:;
    value28 = 20.0f;
    if (!(arg3 & 1u)) goto done37;
    if (!load<U32>(arg2, 52)) goto done37;
    store<U32>(arg2, 52, 0u);
    setlinecap(load<U32>(arg2, 228), 0u);
done37:;
    value10 = 1u;
repeat38:;
    value28 = value30 * value28;
    store<F32>(arg2, 60, value28);
    value9 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value4 = clientstate::commandbytes::get();
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg1 = clientstate::commanddata::get();
        goto done40;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value5);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest = copymemory(arg1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(arg3);
done40:;
    store<U8>((arg1 + value4), 0u, 33u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value6 = value4 + 5u;
    if (word0 >= value6) {
        arg1 = clientstate::commanddata::get();
        goto done44;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value6);
    value8 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest2 = copymemory(arg1, value8, value5);
    freeblock(value8);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(arg3);
done44:;
    store<U32>((arg1 + value5), 0u, value9);
    clientstate::commandbytes::set(value6);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value4 = value4 + 9u;
    if (word0 >= value4) {
        arg1 = clientstate::commanddata::get();
        goto done48;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value4);
    value5 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest3 = copymemory(arg1, value5, value6);
    freeblock(value5);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(arg3);
done48:;
    store<F32>((arg1 + value6), 0u, value28);
    clientstate::commandbytes::set(value4);
    value4 = U32(load<U8>(arg2, 192));
    if (value10) {
        arg3 = value4 ? value23 : value17;
        arg1 = value4 ? value23 : value11;
        value4 = value4 ? value23 : value18;
        word0 = value4;
        value5 = load<U8>(arg2, 219);
        if (!value5) goto done53;
        value28 = 1.0f - (F32((F64(value5) / 255.0)));
        value29 = ((value28 * (F32((F64(arg3) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 218))) / 255.0)))) * 255.0f;
        if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value29);
            goto done54;
        }
        word0 = 0u;
    done54:;
        arg3 = word0;
        value29 = ((value28 * (F32((F64(arg1) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 217))) / 255.0)))) * 255.0f;
        if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value29);
            goto done56;
        }
        word0 = 0u;
    done56:;
        arg1 = word0;
        value28 = ((value28 * (F32((F64(value4) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 216))) / 255.0)))) * 255.0f;
        if (U32(value28 < 4294967296.0f) & U32(value28 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value28);
            goto done53;
        }
        word0 = 0u;
    done53:;
        value4 = word0;
        goto done51;
    }
    arg3 = value4 ? value24 : value19;
    arg1 = value4 ? value24 : value12;
    value4 = value4 ? value24 : value20;
    word0 = value4;
    value5 = load<U8>(arg2, 219);
    if (!value5) goto done59;
    value28 = 1.0f - (F32((F64(value5) / 255.0)));
    value29 = ((value28 * (F32((F64(arg3) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 218))) / 255.0)))) * 255.0f;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done60;
    }
    word0 = 0u;
done60:;
    arg3 = word0;
    value29 = ((value28 * (F32((F64(arg1) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 217))) / 255.0)))) * 255.0f;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done62;
    }
    word0 = 0u;
done62:;
    arg1 = word0;
    value28 = ((value28 * (F32((F64(value4) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 216))) / 255.0)))) * 255.0f;
    if (U32(value28 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done59;
    }
    word0 = 0u;
done59:;
    value4 = word0;
done51:;
    store<U8>(arg2, 77, 0u);
    store<U8>(arg2, 69, arg3);
    store<U8>(arg2, 68, arg1);
    store<U8>(arg2, 67, value4);
    setstrokergb(load<U32>(arg2, 228), value4, arg1, arg3);
    value8 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = clientstate::commandbytes::get();
    value4 = value5 + 1u;
    if (word0 >= value4) {
        arg1 = clientstate::commanddata::get();
        goto done66;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value4);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest4 = copymemory(arg1, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(arg3);
done66:;
    store<U8>((arg1 + value5), 0u, 14u);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = value5 + 5u;
    if (word0 >= value5) {
        arg1 = clientstate::commanddata::get();
        goto done70;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value5);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest5 = copymemory(arg1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest5);
    clientstate::commandcapacity::set(arg3);
done70:;
    store<U32>((arg1 + value4), 0u, value8);
    clientstate::commandbytes::set(value5);
    value41 = (F64(value10) * -0.5) + 40.0;
    if (!load<U8>(arg2, 48)) goto done73;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done74;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done74:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done73;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done73:;
    movepath(load<U32>(arg2, 228), F32(value41), 18.0f);
    if (!load<U8>(arg2, 48)) goto done76;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done77;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done77:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done76;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done76:;
    quadraticpath(load<U32>(arg2, 228), 0.0f, 30.0f, 0.0f, 0.0f);
    if (!load<U8>(arg2, 48)) goto done79;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done80;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done80:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done79;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done79:;
    value8 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value4 = clientstate::commandbytes::get();
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg1 = clientstate::commanddata::get();
        goto done83;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value5);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest6 = copymemory(arg1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest6);
    clientstate::commandcapacity::set(arg3);
done83:;
    store<U8>((arg1 + value4), 0u, 9u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    arg3 = value4 + 5u;
    if (word0 >= arg3) {
        value4 = clientstate::commanddata::get();
        goto done87;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < arg3);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest7 = copymemory(value4, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest7);
    clientstate::commandcapacity::set(arg1);
done87:;
    store<U32>((value4 + value5), 0u, value8);
    clientstate::commandbytes::set(arg3);
    value5 = 1u;
    arg1 = value10;
    value29 = 20.0f;
    value28 = 12.0f;
    value10 = 0u;
    if (arg1) goto repeat38;
repeat90:;
    value28 = value30 * value29;
    store<F32>(arg2, 60, value28);
    value9 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value10 = arg3 + 1u;
    if (word0 >= value10) {
        value4 = clientstate::commanddata::get();
        goto done92;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value10);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest8 = copymemory(value4, value6, arg3);
    freeblock(value6);
    clientstate::commanddata::set(copydest8);
    clientstate::commandcapacity::set(arg1);
done92:;
    store<U8>((arg3 + value4), 0u, 33u);
    clientstate::commandbytes::set(value10);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value6 = arg3 + 5u;
    if (word0 >= value6) {
        value4 = clientstate::commanddata::get();
        goto done96;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < value6);
    value8 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest9 = copymemory(value4, value8, value10);
    freeblock(value8);
    clientstate::commanddata::set(copydest9);
    clientstate::commandcapacity::set(arg1);
done96:;
    store<U32>((value4 + value10), 0u, value9);
    clientstate::commandbytes::set(value6);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value4 = arg3 + 9u;
    if (word0 >= value4) {
        arg1 = clientstate::commanddata::get();
        goto done100;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value4);
    value10 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest10 = copymemory(arg1, value10, value6);
    freeblock(value10);
    clientstate::commanddata::set(copydest10);
    clientstate::commandcapacity::set(arg3);
done100:;
    store<F32>((arg1 + value6), 0u, value28);
    clientstate::commandbytes::set(value4);
    value4 = U32(load<U8>(arg2, 192));
    value10 = value5;
    if (value10) {
        arg3 = value4 ? value21 : value13;
        arg1 = value4 ? value21 : value11;
        value4 = value4 ? value21 : value14;
        word0 = value4;
        value5 = load<U8>(arg2, 219);
        if (!value5) goto done105;
        value28 = 1.0f - (F32((F64(value5) / 255.0)));
        value29 = ((value28 * (F32((F64(arg3) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 218))) / 255.0)))) * 255.0f;
        if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value29);
            goto done106;
        }
        word0 = 0u;
    done106:;
        arg3 = word0;
        value29 = ((value28 * (F32((F64(arg1) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 217))) / 255.0)))) * 255.0f;
        if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value29);
            goto done108;
        }
        word0 = 0u;
    done108:;
        arg1 = word0;
        value28 = ((value28 * (F32((F64(value4) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 216))) / 255.0)))) * 255.0f;
        if (U32(value28 < 4294967296.0f) & U32(value28 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value28);
            goto done105;
        }
        word0 = 0u;
    done105:;
        value4 = word0;
        goto done103;
    }
    arg3 = value4 ? value22 : value15;
    arg1 = value4 ? value22 : value12;
    value4 = value4 ? value22 : value16;
    word0 = value4;
    value5 = load<U8>(arg2, 219);
    if (!value5) goto done111;
    value28 = 1.0f - (F32((F64(value5) / 255.0)));
    value29 = ((value28 * (F32((F64(arg3) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 218))) / 255.0)))) * 255.0f;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done112;
    }
    word0 = 0u;
done112:;
    arg3 = word0;
    value29 = ((value28 * (F32((F64(arg1) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 217))) / 255.0)))) * 255.0f;
    if (U32(value29 < 4294967296.0f) & U32(value29 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value29);
        goto done114;
    }
    word0 = 0u;
done114:;
    arg1 = word0;
    value28 = ((value28 * (F32((F64(value4) / 255.0)))) + (F32((F64(U32(load<U8>(arg2, 216))) / 255.0)))) * 255.0f;
    if (U32(value28 < 4294967296.0f) & U32(value28 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value28);
        goto done111;
    }
    word0 = 0u;
done111:;
    value4 = word0;
done103:;
    store<U8>(arg2, 77, 0u);
    store<U8>(arg2, 69, arg3);
    store<U8>(arg2, 68, arg1);
    store<U8>(arg2, 67, value4);
    setstrokergb(load<U32>(arg2, 228), value4, arg1, arg3);
    value8 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = clientstate::commandbytes::get();
    value4 = value5 + 1u;
    if (word0 >= value4) {
        arg1 = clientstate::commanddata::get();
        goto done118;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value4);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest11 = copymemory(arg1, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest11);
    clientstate::commandcapacity::set(arg3);
done118:;
    store<U8>((arg1 + value5), 0u, 14u);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value5 = value5 + 5u;
    if (word0 >= value5) {
        arg1 = clientstate::commanddata::get();
        goto done122;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value5);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest12 = copymemory(arg1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest12);
    clientstate::commandcapacity::set(arg3);
done122:;
    store<U32>((arg1 + value4), 0u, value8);
    clientstate::commandbytes::set(value5);
    value41 = (F64(value10) * -0.5) + 40.0;
    if (!load<U8>(arg2, 48)) goto done125;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done126;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done126:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done125;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done125:;
    movepath(load<U32>(arg2, 228), F32(value41), -18.0f);
    if (!load<U8>(arg2, 48)) goto done128;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done129;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done129:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done128;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done128:;
    quadraticpath(load<U32>(arg2, 228), 0.0f, -30.0f, 0.0f, 0.0f);
    if (!load<U8>(arg2, 48)) goto done131;
    store<U8>(arg2, 48, 0u);
    if (load<U8>(arg2, 144)) {
        value32 = load<F32>(arg2, 0);
        value31 = load<F32>(arg2, 4);
        value35 = load<F32>(arg2, 8);
        value34 = load<F32>(arg2, 12);
        value33 = load<F32>(arg2, 120);
        value28 = load<F32>(arg2, 104);
        value29 = load<F32>(arg2, 112);
        value36 = load<F32>(arg2, 124);
        value37 = load<F32>(arg2, 108);
        value39 = load<F32>(arg2, 16);
        value38 = load<F32>(arg2, 116);
        value40 = load<F32>(arg2, 20);
        store<F32>(frame, 220, (value36 + ((value37 * value39) + (value38 * value40))));
        store<F32>(frame, 216, (value33 + ((value28 * value39) + (value29 * value40))));
        value36 = value36 * 0.0f;
        store<F32>(frame, 212, (value36 + ((value37 * value35) + (value38 * value34))));
        value33 = value33 * 0.0f;
        store<F32>(frame, 208, (value33 + ((value28 * value35) + (value29 * value34))));
        store<F32>(frame, 204, (value36 + ((value37 * value32) + (value38 * value31))));
        store<F32>(frame, 200, (value33 + ((value28 * value32) + (value29 * value31))));
        goto done132;
    }
    store<U64>(frame, 216, load<U64>(arg2, 16));
    store<U64>(frame, 208, load<U64>(arg2, 8));
    store<U64>(frame, 200, load<U64>(arg2, 0));
done132:;
    if (!(comparebytes(value7, (frame + 200u), 24u))) goto done131;
    store<U64>(value7, 0, load<U64>(frame, 200));
    store<U64>(value7, 16, load<U64>(frame, 216));
    store<U64>(value7, 8, load<U64>(frame, 208));
    word0 = load<U32>(arg2, 228);
    real1 = load<F32>(frame, 200);
    real2 = load<F32>(frame, 204);
    real3 = load<F32>(frame, 208);
    real4 = load<F32>(frame, 212);
    real5 = load<F32>(frame, 216);
    settransform(word0, real1, real2, real3, real4, real5, load<F32>(frame, 220));
done131:;
    value8 = load<U32>(arg2, 228);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value4 = clientstate::commandbytes::get();
    value5 = value4 + 1u;
    if (word0 >= value5) {
        arg1 = clientstate::commanddata::get();
        goto done135;
    }
    arg1 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg3 = arg1;
        arg1 = arg3 << 1;
    } while (arg3 < value5);
    value6 = clientstate::commanddata::get();
    arg1 = allocblock(arg3);
    copydest13 = copymemory(arg1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest13);
    clientstate::commandcapacity::set(arg3);
done135:;
    store<U8>((arg1 + value4), 0u, 9u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    arg3 = value4 + 5u;
    if (word0 >= arg3) {
        value4 = clientstate::commanddata::get();
        goto done139;
    }
    value4 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value4;
        value4 = arg1 << 1;
    } while (arg1 < arg3);
    value6 = clientstate::commanddata::get();
    value4 = allocblock(arg1);
    copydest14 = copymemory(value4, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest14);
    clientstate::commandcapacity::set(arg1);
done139:;
    store<U32>((value4 + value5), 0u, value8);
    value5 = 0u;
    clientstate::commandbytes::set(arg3);
    value29 = 12.0f;
    if (value10) goto repeat90;
    arg3 = 1u;
    arg1 = value26;
    value26 = 0u;
    if (arg1) goto repeat36;
    arg1 = copymemory(arg2, value27, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 224);
}

// 原函式 7257
void paths7257(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0;
    F64 minimum;
    F32 value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    value7 = U32(load<U8>(arg3, 10));
    value8 = U32(load<U8>(arg3, 9));
    value9 = U32(load<U8>(arg3, 11));
    value10 = U32(load<U8>(arg3, 8));
    value4 = load<F64>(arg2, 168);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value3 = load<F64>(arg2, 168) * 0.7;
    minimum = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum;
    store<F64>(arg2, 168, value3);
    setopacity(load<U32>(arg2, 228), F32(value3));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    word0 = arg1;
    value5 = 1.0f - (F32((F64(value9) / 255.0)));
    value6 = (value5 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg3 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value6 = ((value5 * 0.6117647290229797f) + (F32((F64(value8) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done6;
    }
    word1 = 0u;
done6:;
    value7 = word1;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value5 = ((value5 * 0.9803921580314636f) + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done8;
    }
    word1 = 0u;
done8:;
    value8 = word1;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg3);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 24)));
    setstrokecolor(arg2, (arg1 + 12u));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    value3 = load<F64>(arg2, 168) * 0.5;
    const F64 minimum2 = __builtin_wasm_min_f64(value3, 1.0);
    value3 = U32(value3 < 0.0) ? 0.0 : minimum2;
    store<F64>(arg2, 168, value3);
    setopacity(load<U32>(arg2, 228), F32(value3));
    store<U8>(arg1, 10, arg3);
    store<U8>(arg1, 17, value7);
    store<U8>(arg1, 16, value8);
    store<U8>(arg1, 18, arg3);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 10.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), -5.5f, -3.5f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, -10.0f, 2.0f, 0.0f, 3.1415927410125732f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 2.5f, -2.5f, 2.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), -8.0f, 3.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 2.0f, 6.0f, 4.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    const F64 minimum3 = __builtin_wasm_min_f64(value4, 1.0);
    value4 = U32(value4 < 0.0) ? 0.0 : minimum3;
    store<F64>(arg2, 168, value4);
    setopacity(load<U32>(arg2, 228), F32(value4));
    clientmem::popframe(arg1, 32);
}

// 原函式 7264
void paths7264(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, real2;
    U32 frame = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 word0, word1;
    F64 value19 = 0, value20 = 0, decimal1;
    frame = clientmem::pushframe(240);
    savecanvas(load<U32>(arg2, 228));
    value17 = copymemory(((frame + 48u) | 4u), arg2, 184u);
    if (load<U8>(arg3, 12)) {
        value4 = load<F32>(arg2, 8);
        value3 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value7 = load<F32>(arg2, 16);
            value9 = value7 + ((value3 * 0.0f) + (value4 * 0.0f));
            store<F32>(arg2, 16, value9);
            value5 = value7 * 0.0f;
            value7 = value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f));
            store<F32>(arg2, 8, value7);
            value4 = value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f));
            store<F32>(arg2, 0, value4);
            value5 = load<F32>(arg2, 20);
            value8 = load<F32>(arg2, 4);
            value6 = load<F32>(arg2, 12);
            value3 = value5 + ((value8 * 0.0f) + (value6 * 0.0f));
            store<F32>(arg2, 20, value3);
            value10 = value5 * 0.0f;
            value5 = value10 + ((value8 * -0.0998334139585495f) + (value6 * 0.9950041770935059f));
            store<F32>(arg2, 12, value5);
            value8 = value10 + ((value8 * 0.9950041770935059f) + (value6 * 0.0998334139585495f));
            store<F32>(arg2, 4, value8);
            goto done2;
        }
        value7 = load<F32>(arg2, 16);
        value9 = value7 + ((value3 * 0.0f) + (value4 * 0.0f));
        store<F32>(arg2, 16, value9);
        value5 = value7 * 0.0f;
        value7 = value5 + (value3 + (value4 * 6.123234e-17f));
        store<F32>(arg2, 8, value7);
        value4 = value5 + ((value3 * 6.123234e-17f) - value4);
        store<F32>(arg2, 0, value4);
        value3 = load<F32>(arg2, 20);
        value10 = value3 * 0.0f;
        value5 = load<F32>(arg2, 4);
        real2 = value5 * 6.123234e-17f;
        value6 = load<F32>(arg2, 12);
        value8 = value10 + (real2 - value6);
        store<F32>(arg2, 4, value8);
        value3 = value3 + ((value5 * 0.0f) + (value6 * 0.0f));
        store<F32>(arg2, 20, value3);
        value5 = value10 + (value5 + (value6 * 6.123234e-17f));
        store<F32>(arg2, 12, value5);
        goto done2;
    }
    value4 = load<F32>(arg1, 56);
    value6 = load<F32>(arg2, 16);
    value9 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value9 * 0.0f) + (value7 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 4);
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value5 * 0.0f) + (value8 * 0.0f))));
    value19 = F64(value4);
    value20 = trigsine(value19);
    value10 = value3 * 0.0f;
    value4 = F32(trigcosine(value19));
    value3 = F32(value20);
    store<F32>(arg2, 12, (value10 + ((value8 * value4) - (value5 * value3))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value4) - (value9 * value3))));
    store<F32>(arg2, 4, (value10 + ((value5 * value4) + (value8 * value3))));
    store<F32>(arg2, 0, (value6 + ((value9 * value4) + (value7 * value3))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
    value3 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 12);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 16);
    value7 = load<F32>(arg2, 8);
    value4 = load<F32>(arg2, 0);
done2:;
    arg1 = U32(load<U8>(arg3, 10));
    value14 = U32(load<U8>(arg3, 9));
    value15 = U32(load<U8>(arg3, 11));
    value16 = U32(load<U8>(arg3, 8));
    store<U32>(arg2, 60, 1084227584u);
    store<U8>(arg2, 48, 1u);
    value6 = value8 * 0.0f;
    value10 = value5 * 0.0f;
    value12 = value3 + (value6 + value10);
    value11 = value3 * 0.0f;
    value3 = value11 + ((value8 * 0.5f) + value10);
    value5 = value11 + (value6 + (value5 * 0.5f));
    value8 = value5 * 0.0f;
    store<F32>(arg2, 20, (value12 + ((value3 * -3.0f) + value8)));
    value6 = value4 * 0.0f;
    value10 = value7 * 0.0f;
    value11 = value9 + (value6 + value10);
    value9 = value9 * 0.0f;
    value4 = value9 + ((value4 * 0.5f) + value10);
    value9 = value9 + (value6 + (value7 * 0.5f));
    value7 = value9 * 0.0f;
    store<F32>(arg2, 16, (value11 + ((value4 * -3.0f) + value7)));
    value6 = value12 * 0.0f;
    store<F32>(arg2, 12, (value6 + ((value3 * 0.0f) + value5)));
    value5 = value11 * 0.0f;
    store<F32>(arg2, 8, (value5 + ((value4 * 0.0f) + value9)));
    store<F32>(arg2, 4, (value6 + (value3 + value8)));
    store<F32>(arg2, 0, (value5 + (value4 + value7)));
    setlinewidth(load<U32>(arg2, 228), 5.0f);
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    word0 = frame;
    value4 = 1.0f - (F32((F64(value15) / 255.0)));
    value3 = ((value4 * 0.5254902243614197f) + (F32((F64(arg1) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word1 = 0u;
done8:;
    arg1 = word1;
    value19 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done7;
    }
    word1 = 0u;
done7:;
    arg3 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value3 = ((value4 * 0.8666666746139526f) + (F32((F64(value14) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done12;
    }
    word1 = 0u;
done12:;
    value14 = word1;
    value19 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done11;
    }
    word1 = 0u;
done11:;
    value15 = word1;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value4 = ((value4 * 0.9882352948188782f) + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done16;
    }
    word1 = 0u;
done16:;
    value16 = word1;
    value19 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done15;
    }
    word1 = 0u;
done15:;
    value18 = word1;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, arg3);
    store<U16>(frame, 20, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, (frame + 20u));
    store<U8>(frame, 18, arg3);
    store<U8>(frame, 33, value15);
    store<U8>(frame, 32, value18);
    store<U8>(frame, 34, arg3);
    store<U16>(frame, 16, U32(load<U16>(frame, 32)));
    setstrokecolor(arg2, (frame + 16u));
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 25, value14);
    store<U8>(frame, 24, value16);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 30.0f, -1.2566370964050293f, 1.2566370964050293f, 0u);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, 20.0f, -15.0f, 8.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), -20.0f, 0.0f, -15.0f, -8.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, -20.0f, 9.270508766174316f, -28.531696319580078f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    store<U32>(arg2, 60, 1082130432u);
    setlinewidth(load<U32>(arg2, 228), 4.0f);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 12.0f, 15.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, 8.0f, -8.0f, 5.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 17.399999618530273f, 6.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, 3.200000047683716f, -6.199999809265137f, 2.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 17.399999618530273f, -6.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, -3.200000047683716f, -6.199999809265137f, -2.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 12.0f, -15.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(arg2, 228), 0.0f, -8.0f, -8.0f, -5.0f);
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg2, value17, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    clientmem::popframe(frame, 240);
}

// 原函式 7274
void paths7274(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, word0;
    U32 word1;
    F64 value19 = 0, value20 = 0, decimal1;
    F64 minimum;
    F64 minimum2;
    value14 = stackptr + 4294967232u;
    stackptr = value14;
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value3 = load<F32>(arg2, 0);
        value4 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 0, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        value5 = load<F32>(arg2, 20);
        value3 = load<F32>(arg2, 4);
        value4 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value3 * 0.0f) + (value4 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value3 * -0.0998334139585495f) + (value4 * 0.9950041770935059f))));
        store<F32>(arg2, 4, (value5 + ((value3 * 0.9950041770935059f) + (value4 * 0.0998334139585495f))));
        goto done2;
    }
    value3 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value6 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value7 * 0.0f))));
    value4 = load<F32>(arg2, 20);
    value8 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value4 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value19 = F64(value3);
    value20 = trigsine(value19);
    value10 = value4 * 0.0f;
    value3 = F32(trigcosine(value19));
    value4 = F32(value20);
    store<F32>(arg2, 12, (value10 + ((value9 * value3) - (value8 * value4))));
    value6 = value6 * 0.0f;
    store<F32>(arg2, 8, (value6 + ((value7 * value3) - (value5 * value4))));
    store<F32>(arg2, 4, (value10 + ((value8 * value3) + (value9 * value4))));
    store<F32>(arg2, 0, (value6 + ((value5 * value3) + (value7 * value4))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    decimal1 = load<F64>(arg1, 64);
    decimal1 = decimal1 + F64(load<F32>(arg3, 0));
    store<F64>(arg1, 64, values453(decimal1, 628.3185307179587));
    value16 = U32(load<U8>(arg3, 9));
    value15 = U32(load<U8>(arg3, 10));
    value17 = U32(load<U8>(arg3, 11));
    value18 = U32(load<U8>(arg3, 8));
    store<U64>(value14, 56, load<U64>(arg2, 16));
    store<U64>(value14, 48, load<U64>(arg2, 8));
    store<U64>(value14, 40, load<U64>(arg2, 0));
    store<U32>(arg2, 60, 1077936128u);
    setlinewidth(load<U32>(arg2, 228), 3.0f);
    value3 = 1.0f - (F32((F64(value17) / 255.0)));
    value4 = ((value3 * 0.18039216101169586f) + (F32((F64(value15) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done4;
    }
    word0 = 0u;
done4:;
    value15 = word0;
    value4 = ((value3 * 0.7490196228027344f) + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done6;
    }
    word0 = 0u;
done6:;
    value16 = word0;
    value3 = ((value3 * 0.38823530077934265f) + (F32((F64(value18) / 255.0)))) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value17 = word0;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    value19 = load<F64>(arg1, 64);
    store<U8>(arg2, 48, 1u);
    value4 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value7 = value5 * 0.0f;
    value8 = load<F32>(arg2, 8);
    value9 = value8 * 0.0f;
    store<F32>(arg2, 16, (value4 + (value7 + value9)));
    value3 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value10 = value6 * 0.0f;
    value11 = load<F32>(arg2, 12);
    value12 = value11 * 0.0f;
    store<F32>(arg2, 20, (value3 + (value10 + value12)));
    value13 = value3 * 0.0f;
    value3 = F32((((trigsine((value19 * 0.01))) * 0.1) + 1.0));
    store<F32>(arg2, 12, (value13 + (value10 + (value11 * value3))));
    value4 = value4 * 0.0f;
    store<F32>(arg2, 8, (value4 + (value7 + (value8 * value3))));
    store<F32>(arg2, 4, (value13 + ((value6 * value3) + value12)));
    store<F32>(arg2, 0, (value4 + ((value5 * value3) + value9)));
    if (!(U32(load<U8>(6391000u, 0)) & 1u)) {
        indirect410(6390572u, 413106u);
        store<U8>(6391000u, 0, 1u);
    }
    if (!(U32(load<U8>(6391432u, 0)) & 1u)) {
        browserhooks403(6391004u, 6390572u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6391432u, 0, 1u);
    }
    store<U8>(value14, 14, value15);
    store<U8>(value14, 33, value16);
    store<U8>(value14, 32, value17);
    store<U8>(value14, 34, value15);
    store<U16>(value14, 12, U32(load<U16>(value14, 32)));
    setfillcolor(arg2, (value14 + 12u));
    value18 = owners382(6390572u);
    if (load<U32>(value18, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value18, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6390960u, 0)));
    }
    word0 = value14;
    value19 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done15;
    }
    word1 = 0u;
done15:;
    value15 = word1;
    store<U8>(word0, 10, word1);
    word0 = value14;
    value19 = (__builtin_sqrt((F64(value16) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 25, word1);
    word0 = value14;
    value19 = (__builtin_sqrt((F64(value17) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done19;
    }
    word1 = 0u;
done19:;
    store<U8>(word0, 24, word1);
    store<U8>(value14, 26, value15);
    store<U16>(value14, 8, U32(load<U16>(value14, 24)));
    setfillcolor(arg2, (value14 + 8u));
    value15 = owners382(6391004u);
    if (load<U32>(value15, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value15, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6391392u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(value14, 40));
    store<U64>(arg2, 16, load<U64>(value14, 56));
    store<U64>(arg2, 8, load<U64>(value14, 48));
    store<U8>(arg2, 48, 1u);
    if (!load<U8>(arg3, 12)) {
        value19 = load<F64>(arg2, 168);
        value20 = value19 * 0.1;
        minimum = __builtin_wasm_min_f64(value20, 1.0);
        value20 = U32(value20 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value20);
        setopacity(load<U32>(arg2, 228), F32(value20));
        beginpath(load<U32>(arg2, 228));
        value3 = load<F32>(arg1, 56);
        applytransform(arg2);
        value3 = sinef((value3 * 10.0f));
        arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, ((value3 * 50.0f) + 75.0f), 0.0f, 6.2831854820251465f, 0u);
        store<U8>(value14, 6, 46u);
        store<U8>(value14, 18, 46u);
        store<U16>(value14, 16, 48995u);
        store<U16>(value14, 4, 48995u);
        setfillcolor(arg2, (value14 + 4u));
        fillpath(load<U32>(arg2, 228));
        minimum2 = __builtin_wasm_min_f64(value19, 1.0);
        value19 = U32(value19 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value19);
        setopacity(load<U32>(arg2, 228), F32(value19));
    }
    clientmem::popframe(value14, 64);
}

// 原函式 7317
void paths7317(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, frame = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, real2;
    F64 value19 = 0, value20 = 0, decimal1;
    frame = clientmem::pushframe(512);
    store<U64>(frame, 504, load<U64>(arg2, 16));
    store<U64>(frame, 496, load<U64>(arg2, 8));
    store<U64>(frame, 488, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        value11 = load<F32>(arg2, 8);
        value12 = load<F32>(arg2, 0);
        if (U32(load<U8>(arg3, 15)) <= 1u) {
            value13 = load<F32>(arg2, 16);
            store<F32>(arg2, 16, (value13 + ((value12 * 0.0f) + (value11 * 0.0f))));
            value13 = value13 * 0.0f;
            store<F32>(arg2, 8, (value13 + ((value12 * 0.8414709568023682f) + (value11 * 0.5403022766113281f))));
            store<F32>(arg2, 0, (value13 + ((value12 * 0.5403022766113281f) + (value11 * -0.8414709568023682f))));
            value13 = load<F32>(arg2, 20);
            value11 = load<F32>(arg2, 4);
            value12 = load<F32>(arg2, 12);
            store<F32>(arg2, 20, (value13 + ((value11 * 0.0f) + (value12 * 0.0f))));
            value13 = value13 * 0.0f;
            store<F32>(arg2, 12, (value13 + ((value11 * 0.8414709568023682f) + (value12 * 0.5403022766113281f))));
            store<F32>(arg2, 4, (value13 + ((value11 * 0.5403022766113281f) + (value12 * -0.8414709568023682f))));
            goto done2;
        }
        value13 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value13 + ((value12 * 0.0f) + (value11 * 0.0f))));
        value13 = value13 * 0.0f;
        store<F32>(arg2, 8, (value13 + ((value11 * 6.123234e-17f) - value12)));
        store<F32>(arg2, 0, (value13 + ((value12 * 6.123234e-17f) + value11)));
        value13 = load<F32>(arg2, 20);
        value14 = value13 * 0.0f;
        value11 = load<F32>(arg2, 4);
        real2 = value11 * 6.123234e-17f;
        value12 = load<F32>(arg2, 12);
        store<F32>(arg2, 4, (value14 + (real2 + value12)));
        store<F32>(arg2, 20, (value13 + ((value11 * 0.0f) + (value12 * 0.0f))));
        store<F32>(arg2, 12, (value14 + ((value12 * 6.123234e-17f) - value11)));
        goto done2;
    }
    decimal1 = F64(load<F32>(arg3, 0)) * 0.005;
    value11 = F32((decimal1 + F64(load<F32>(arg1, 56))));
    store<F32>(arg1, 56, value11);
    value12 = load<F32>(arg2, 20);
    value13 = load<F32>(arg2, 4);
    value14 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value12 + ((value13 * 0.0f) + (value14 * 0.0f))));
    value16 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 0);
    value17 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value16 + ((value15 * 0.0f) + (value17 * 0.0f))));
    value18 = value12 * 0.0f;
    value19 = F64(value11);
    value11 = F32(trigcosine(value19));
    value12 = F32(trigsine(value19));
    store<F32>(arg2, 12, (value18 + ((value14 * value11) - (value13 * value12))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 8, (value16 + ((value17 * value11) - (value15 * value12))));
    store<F32>(arg2, 4, (value18 + ((value13 * value11) + (value14 * value12))));
    store<F32>(arg2, 0, (value16 + ((value15 * value11) + (value17 * value12))));
done2:;
    store<U8>(arg2, 48, 1u);
    if (!(U32(load<U8>(6400640u, 0)) & 1u)) {
        arg1 = clientmem::pushframe(16);
        store<U32>(6400612u, 0, 4294967295u);
        store<U32>(6400588u, 0, 6400524u);
        store<U32>(6400512u, 0, 6400480u);
        store<U32>(6400468u, 0, 6400212u);
        store<U64>(6400604u, 0, 4ull);
        store<U64>(6400592u, 0, 137438953472ull);
        store<U64>(6400516u, 0, 274877906944ull);
        store<U64>(6400472u, 0, 274877906944ull);
        store<U8>(6400618u, 0, 0u);
        store<U16>(6400600u, 0, 0u);
        store<U16>(6400616u, 0, 0u);
        store<U8>(6400636u, 0, 0u);
        store<U8>(6400632u, 0, 0u);
        store<U8>(6400628u, 0, 0u);
        store<U8>(6400620u, 0, 0u);
        store<U32>(6400612u, 0, 0u);
        store<U64>(arg1, 0, 0ull);
        browserhooks395(6400468u, arg1);
        store<U8>(arg1, 12, 0u);
        browserhooks380(6400512u, (arg1 + 12u));
        if (((U32(load<U8>(6400616u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6400616u, 0, 0u);
        }
        store<U32>(6400604u, 0, 4u);
        if (load<U8>(6400628u, 0)) {
            value3 = load<U32>(6400620u, 0);
            if (!value3) goto done8;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done8;
            indirect371((value3 + 4u));
            freeblock(value3);
        done8:;
            store<U8>(6400628u, 0, 0u);
        }
        if (load<U8>(6400636u, 0)) {
            value3 = load<U32>(6400632u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6400632u, 0, 4294967295u);
            }
            store<U8>(6400636u, 0, 0u);
        }
        recordwriters387(6400212u);
        value3 = browserhooks421(6400468u, 3u);
        store<U64>(value3, 16, 1098383360ull);
        store<U64>(value3, 8, 13862079654140051456ull);
        store<U64>(value3, 0, 13918374649466454016ull);
        store<U8>(arg1, 13, 4u);
        browserhooks380(6400512u, (arg1 + 13u));
        store<U32>(6400608u, 0, (load<U32>(6400608u, 0) | 8u));
        if (load<U8>(6400628u, 0)) {
            value3 = load<U32>(6400620u, 0);
            if (!value3) goto done12;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done12;
            indirect371((value3 + 4u));
            freeblock(value3);
        done12:;
            store<U8>(6400628u, 0, 0u);
        }
        if (load<U8>(6400636u, 0)) {
            value3 = load<U32>(6400632u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6400632u, 0, 4294967295u);
            }
            store<U8>(6400636u, 0, 0u);
        }
        recordwriters387(6400212u);
        value3 = browserhooks421(6400468u, 3u);
        store<U64>(value3, 16, 0ull);
        store<U64>(value3, 8, 4695002612611678208ull);
        store<U64>(value3, 0, 4638707617285275648ull);
        store<U8>(arg1, 14, 4u);
        browserhooks380(6400512u, (arg1 + 14u));
        store<U32>(6400608u, 0, (load<U32>(6400608u, 0) | 8u));
        if (load<U8>(6400628u, 0)) {
            value3 = load<U32>(6400620u, 0);
            if (!value3) goto done16;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done16;
            indirect371((value3 + 4u));
            freeblock(value3);
        done16:;
            store<U8>(6400628u, 0, 0u);
        }
        if (load<U8>(6400636u, 0)) {
            value3 = load<U32>(6400632u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6400632u, 0, 4294967295u);
            }
            store<U8>(6400636u, 0, 0u);
        }
        value3 = load<U32>(6400516u, 0);
        if (!value3) goto done19;
        word0 = (value3 + load<U32>(6400512u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done19;
        recordwriters387(6400212u);
        store<U8>(arg1, 15, 5u);
        browserhooks380(6400512u, (arg1 + 15u));
    done19:;
        if (load<U8>(6400628u, 0)) {
            value3 = load<U32>(6400620u, 0);
            if (!value3) goto done21;
            value6 = load<U32>(value3, 0);
            store<U32>(value3, 0, (value6 - 1u));
            if (value6 != 1u) goto done21;
            indirect371((value3 + 4u));
            freeblock(value3);
        done21:;
            store<U8>(6400628u, 0, 0u);
        }
        if (load<U8>(6400636u, 0)) {
            value3 = load<U32>(6400632u, 0);
            if (value3 != 4294967295u) {
                releasepathid(value3);
                store<U32>(6400632u, 0, 4294967295u);
            }
            store<U8>(6400636u, 0, 0u);
        }
        clientmem::popframe(arg1, 16);
        store<U8>(6400640u, 0, 1u);
    }
    if (!(U32(load<U8>(6401072u, 0)) & 1u)) {
        browserhooks403(6400644u, 6400212u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6401072u, 0, 1u);
    }
    value3 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value11 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value12 = ((value11 * 0.250980406999588f) + (F32((F64(U32(load<U8>(arg3, 10))) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done25;
    }
    word1 = 0u;
done25:;
    arg1 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value12 = ((value11 * 0.6196078658103943f) + (F32((F64(value3) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done27;
    }
    word1 = 0u;
done27:;
    value3 = word1;
    store<U8>(word0, 481, word1);
    word0 = frame;
    value11 = ((value11 * 0.1921568661928177f) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value11 < 4294967296.0f) & U32(value11 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value11);
        goto done29;
    }
    word1 = 0u;
done29:;
    value6 = word1;
    store<U8>(word0, 480, word1);
    store<U8>(frame, 482, arg1);
    store<U16>(frame, 20, U32(load<U16>(frame, 480)));
    setstrokecolor(arg2, (frame + 20u));
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    store<U32>(arg2, 60, 1084227584u);
    setlinewidth(load<U32>(arg2, 228), 5.0f);
    value19 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done33;
    }
    word0 = 0u;
done33:;
    value8 = word0;
    value19 = (__builtin_sqrt((F64(value3) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done35;
    }
    word0 = 0u;
done35:;
    value9 = word0;
    value19 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value19 = values379(((value19 * value19) * 255.0));
    if (U32(value19 < 4294967296.0) & U32(value19 >= 0.0)) {
        word0 = __builtin_wasm_trunc_u_i32_f64(value19);
        goto done37;
    }
    word0 = 0u;
done37:;
    value10 = word0;
    arg3 = 0u;
    do {
        store<U64>(frame, 48, load<U64>(arg2, 16));
        store<U64>(frame, 40, load<U64>(arg2, 8));
        store<U64>(frame, 32, load<U64>(arg2, 0));
        store<U8>(arg2, 48, 1u);
        value11 = load<F32>(arg2, 8);
        value19 = (F64(arg3) * 6.283185307179586) / 3.0;
        value20 = trigsine(value19);
        value19 = trigcosine(value19);
        value12 = load<F32>(arg2, 16);
        value14 = load<F32>(arg2, 0);
        value17 = value12 + ((value14 * 0.0f) + (value11 * 0.0f));
        value16 = value17 * 0.0f;
        value18 = value12 * 0.0f;
        value12 = F32(value19);
        value13 = F32(value20);
        value15 = value18 + ((value14 * value12) + (value11 * value13));
        value11 = value18 + ((value11 * value12) - (value14 * value13));
        value14 = value11 * 0.0f;
        store<F32>(arg2, 0, (value16 + (value15 + value14)));
        store<F32>(arg2, 8, (value16 + ((value15 * 0.0f) + value11)));
        store<F32>(arg2, 16, (value17 + ((value15 * 3.0f) + value14)));
        value15 = load<F32>(arg2, 20);
        value11 = load<F32>(arg2, 4);
        value14 = load<F32>(arg2, 12);
        value17 = value15 + ((value11 * 0.0f) + (value14 * 0.0f));
        value16 = value17 * 0.0f;
        value18 = value15 * 0.0f;
        value15 = value18 + ((value11 * value12) + (value14 * value13));
        value11 = value18 + ((value14 * value12) - (value11 * value13));
        value12 = value11 * 0.0f;
        store<F32>(arg2, 4, (value16 + (value15 + value12)));
        store<F32>(arg2, 12, (value16 + ((value15 * 0.0f) + value11)));
        store<F32>(arg2, 20, (value17 + ((value15 * 3.0f) + value12)));
        store<U8>(frame, 18, value8);
        store<U8>(frame, 473, value9);
        store<U8>(frame, 472, value10);
        store<U8>(frame, 474, value8);
        store<U16>(frame, 16, U32(load<U16>(frame, 472)));
        setfillcolor(arg2, (frame + 16u));
        value4 = owners382(6400644u);
        if (load<U32>(value4, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(value4, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6401032u, 0)));
        }
        store<U8>(frame, 14, arg1);
        store<U8>(frame, 465, value3);
        store<U8>(frame, 464, value6);
        store<U8>(frame, 466, arg1);
        store<U16>(frame, 12, U32(load<U16>(frame, 464)));
        setfillcolor(arg2, (frame + 12u));
        value4 = owners382(6400212u);
        if (load<U32>(value4, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(value4, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6400600u, 0)));
        }
        store<U64>(arg2, 0, load<U64>(frame, 32));
        store<U64>(arg2, 16, load<U64>(frame, 48));
        store<U64>(arg2, 8, load<U64>(frame, 40));
        store<U8>(arg2, 48, 1u);
        ++arg3;
        word0 = arg3;
    } while (word0 != 3u);
    if (!(!(U32(load<U8>(6401504u, 0)) & 1u))) goto branch42;
    arg3 = clientmem::pushframe(16);
    arg1 = frame + 32u;
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    value3 = arg1 + 300u;
    store<U32>(value3, 0, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    store<U64>(arg3, 0, 1080033280ull);
    store<U32>(arg1, 400, 0u);
    value6 = arg1 + 256u;
    browserhooks395(value6, arg3);
    store<U8>(arg3, 15, 0u);
    browserhooks380(value3, (arg3 + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done45;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done45;
        indirect371((value4 + 4u));
        freeblock(value4);
    done45:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    recordwriters387(arg1);
    value4 = browserhooks421(value6, 2u);
    store<U64>(value4, 8, 1096286208ull);
    store<U64>(value4, 0, 13835058056372682752ull);
    store<U8>(arg3, 0, 2u);
    browserhooks380(value3, arg3);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done49;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done49;
        indirect371((value4 + 4u));
        freeblock(value4);
    done49:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg3, 0, 4630260466711527426ull);
    value4 = load<U32>(arg1, 304);
    if (!value4) goto done55;
    word0 = (value4 + load<U32>(value3, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done55;
    value4 = load<U32>(arg1, 260);
    if (!value4) goto done53;
    word0 = (load<U32>(value6, 0) + (value4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(arg3, 0));
    goto done54;
done55:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value6, arg3);
    store<U8>(arg3, 15, 0u);
    browserhooks380(value3, (arg3 + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
done54:;
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done58;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done58;
        indirect371((value4 + 4u));
        freeblock(value4);
    done58:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    recordwriters387(arg1);
    value4 = browserhooks421(value6, 2u);
    store<U64>(value4, 8, 4700367943749861378ull);
    store<U64>(value4, 0, 4683096926756873750ull);
    store<U8>(arg3, 0, 2u);
    browserhooks380(value3, arg3);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done62;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done62;
        indirect371((value4 + 4u));
        freeblock(value4);
    done62:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    store<U64>(arg3, 0, 13853632507861270525ull);
    value4 = load<U32>(arg1, 304);
    if (!value4) goto done66;
    word0 = (value4 + load<U32>(value3, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done66;
    value4 = load<U32>(arg1, 260);
    if (!value4) goto done53;
    word0 = (load<U32>(value6, 0) + (value4 << 3)) - 8u;
    store<U64>(word0, 0, load<U64>(arg3, 0));
    goto done65;
done66:;
    store<U32>(arg1, 400, load<U32>(arg1, 260));
    browserhooks395(value6, arg3);
    store<U8>(arg3, 15, 0u);
    browserhooks380(value3, (arg3 + 15u));
    if (((U32(load<U8>(arg1, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg1, 404, 0u);
    }
    store<U32>(arg1, 392, 4u);
done65:;
    if (load<U8>(arg1, 416)) {
        value4 = load<U32>(arg1, 408);
        if (!value4) goto done69;
        value7 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value7 - 1u));
        if (value7 != 1u) goto done69;
        indirect371((value4 + 4u));
        freeblock(value4);
    done69:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value4 = load<U32>(arg1, 420);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    recordwriters387(arg1);
    value6 = browserhooks421(value6, 2u);
    store<U64>(value6, 8, 13923739984899604477ull);
    store<U64>(value6, 0, 13888454569408031988ull);
    store<U8>(arg3, 0, 2u);
    browserhooks380(value3, arg3);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 2u));
    if (load<U8>(arg1, 416)) {
        value3 = load<U32>(arg1, 408);
        if (!value3) goto done73;
        value6 = load<U32>(value3, 0);
        store<U32>(value3, 0, (value6 - 1u));
        if (value6 != 1u) goto done73;
        indirect371((value3 + 4u));
        freeblock(value3);
    done73:;
        store<U8>(arg1, 416, 0u);
    }
    if (load<U8>(arg1, 424)) {
        value3 = load<U32>(arg1, 420);
        if (value3 != 4294967295u) {
            releasepathid(value3);
            store<U32>(arg1, 420, 4294967295u);
        }
        store<U8>(arg1, 424, 0u);
    }
    clientmem::popframe(arg3, 16);
    goto done52;
done53:;
    __builtin_trap();
done52:;
    browserhooks403(6401076u, arg1, 3.0f, 1u, 1u, 1.0f);
    owners443(arg1);
    store<U8>(6401504u, 0, 1u);
branch42:;
    store<U8>(frame, 10, value8);
    store<U8>(frame, 25, value9);
    store<U8>(frame, 24, value10);
    store<U8>(frame, 26, value8);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6401076u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6401464u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 488));
    store<U64>(arg2, 16, load<U64>(frame, 504));
    store<U64>(arg2, 8, load<U64>(frame, 496));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 512);
}

// 原函式 7321
void paths7321(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, word0;
    U32 word1;
    F64 value16 = 0, value17 = 0, decimal1;
    frame = clientmem::pushframe(80);
    store<U64>(frame, 72, load<U64>(arg2, 16));
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    if (load<U8>(arg3, 12)) {
        if (U32(load<U8>(arg3, 15)) > 1u) goto done2;
        store<U8>(arg2, 48, 1u);
        value5 = load<F32>(arg2, 16);
        value4 = load<F32>(arg2, 0);
        value3 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 8, (value5 + ((value4 * -0.8414709568023682f) + (value3 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value5 + ((value4 * 0.5403022766113281f) + (value3 * 0.8414709568023682f))));
        value5 = load<F32>(arg2, 20);
        value4 = load<F32>(arg2, 4);
        value3 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value5 + ((value4 * 0.0f) + (value3 * 0.0f))));
        value5 = value5 * 0.0f;
        store<F32>(arg2, 12, (value5 + ((value4 * -0.8414709568023682f) + (value3 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value5 + ((value4 * 0.5403022766113281f) + (value3 * 0.8414709568023682f))));
        goto done2;
    }
    value4 = load<F32>(arg1, 56);
    store<U8>(arg2, 48, 1u);
    value8 = load<F32>(arg2, 16);
    value5 = load<F32>(arg2, 0);
    value6 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value8 + ((value5 * 0.0f) + (value6 * 0.0f))));
    value3 = load<F32>(arg2, 20);
    value7 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 12);
    store<F32>(arg2, 20, (value3 + ((value7 * 0.0f) + (value9 * 0.0f))));
    value16 = F64(value4);
    value17 = trigsine(value16);
    value10 = value3 * 0.0f;
    value4 = F32(trigcosine(value16));
    value3 = F32(value17);
    store<F32>(arg2, 12, (value10 + ((value9 * value4) - (value7 * value3))));
    value8 = value8 * 0.0f;
    store<F32>(arg2, 8, (value8 + ((value6 * value4) - (value5 * value3))));
    store<F32>(arg2, 4, (value10 + ((value7 * value4) + (value9 * value3))));
    store<F32>(arg2, 0, (value8 + ((value5 * value4) + (value6 * value3))));
    decimal1 = (F64(load<F32>(arg3, 0)) * 0.3) / 1000.0;
    store<F32>(arg1, 56, (F32((decimal1 + F64(load<F32>(arg1, 56))))));
done2:;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value5 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value3 = ((value4 * 0.29019609093666077f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done4;
    }
    word0 = 0u;
done4:;
    arg1 = word0;
    value6 = F32((F64(U32(load<U8>(arg3, 9))) / 255.0));
    value3 = ((value4 * 0.7098039388656616f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    value7 = F32((F64(U32(load<U8>(arg3, 8))) / 255.0));
    value3 = ((value4 * 0.2235294133424759f) + value7) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value13 = word0;
    value3 = ((value4 * 0.2823529541492462f) + value5) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done10;
    }
    word0 = 0u;
done10:;
    arg3 = word0;
    value3 = ((value4 * 0.7411764860153198f) + value6) * 255.0f;
    if (U32(value3 < 4294967296.0f) & U32(value3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value3);
        goto done12;
    }
    word0 = 0u;
done12:;
    value14 = word0;
    value4 = ((value4 * 0.9411764740943909f) + value7) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word0 = 0u;
done14:;
    value15 = word0;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    if (load<U32>(arg2, 52) != 1u) {
        store<U32>(arg2, 52, 1u);
        setlinecap(load<U32>(arg2, 228), 1u);
    }
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 12.0f, 0.0f, 6.2831854820251465f, 0u);
    store<U32>(arg2, 60, 1082130432u);
    setlinewidth(load<U32>(arg2, 228), 4.0f);
    store<U8>(frame, 22, arg3);
    store<U8>(frame, 50, arg3);
    store<U8>(frame, 48, value15);
    store<U8>(frame, 49, value14);
    store<U16>(frame, 20, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 20u));
    word0 = frame;
    value16 = (__builtin_sqrt((F64(arg3) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done18;
    }
    word1 = 0u;
done18:;
    arg3 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value14) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U8>(word0, 41, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value15) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done22;
    }
    word1 = 0u;
done22:;
    store<U8>(word0, 40, word1);
    store<U8>(frame, 42, arg3);
    store<U16>(frame, 16, U32(load<U16>(frame, 40)));
    setstrokecolor(arg2, (frame + 16u));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    if (!(U32(load<U8>(6401936u, 0)) & 1u)) {
        indirect410(6401508u, 413792u);
        store<U8>(6401936u, 0, 1u);
    }
    if (!(U32(load<U8>(6402368u, 0)) & 1u)) {
        browserhooks403(6401940u, 6401508u, 3.0f, 1u, 1u, 1.0f);
        store<U8>(6402368u, 0, 1u);
    }
    store<U8>(arg2, 48, 1u);
    value5 = load<F32>(arg2, 16);
    value4 = load<F32>(arg2, 0);
    value3 = load<F32>(arg2, 8);
    value6 = value5 + ((value4 * 6.0f) + (value3 * -6.0f));
    value7 = value5 * 0.0f;
    value5 = value7 + (value4 + (value3 * 0.0f));
    value4 = value7 + ((value4 * 0.0f) + value3);
    store<F32>(arg2, 16, (value6 + ((value5 * 0.0f) + (value4 * 0.0f))));
    value3 = value6 * 0.0f;
    store<F32>(arg2, 8, (value3 + ((value5 * -0.9553365111351013f) + (value4 * -0.29552021622657776f))));
    store<F32>(arg2, 0, (value3 + ((value5 * -0.29552021622657776f) + (value4 * 0.9553365111351013f))));
    value5 = load<F32>(arg2, 20);
    value4 = load<F32>(arg2, 4);
    value3 = load<F32>(arg2, 12);
    value6 = value5 + ((value4 * 6.0f) + (value3 * -6.0f));
    value7 = value5 * 0.0f;
    value5 = value7 + (value4 + (value3 * 0.0f));
    value4 = value7 + ((value4 * 0.0f) + value3);
    store<F32>(arg2, 20, (value6 + ((value5 * 0.0f) + (value4 * 0.0f))));
    value3 = value6 * 0.0f;
    store<F32>(arg2, 12, (value3 + ((value5 * -0.9553365111351013f) + (value4 * -0.29552021622657776f))));
    store<F32>(arg2, 4, (value3 + ((value5 * -0.29552021622657776f) + (value4 * 0.9553365111351013f))));
    store<U8>(frame, 14, arg1);
    store<U8>(frame, 33, value12);
    store<U8>(frame, 32, value13);
    store<U8>(frame, 34, arg1);
    store<U16>(frame, 12, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 12u));
    arg3 = owners382(6401508u);
    if (load<U32>(arg3, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg3, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6401896u, 0)));
    }
    word0 = frame;
    value16 = (__builtin_sqrt((F64(arg1) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done27;
    }
    word1 = 0u;
done27:;
    arg1 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done29;
    }
    word1 = 0u;
done29:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value16 = (__builtin_sqrt((F64(value13) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done31;
    }
    word1 = 0u;
done31:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, arg1);
    store<U16>(frame, 8, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 8u));
    arg1 = owners382(6401940u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6402328u, 0)));
    }
    store<U64>(arg2, 0, load<U64>(frame, 56));
    store<U64>(arg2, 16, load<U64>(frame, 72));
    store<U64>(arg2, 8, (load<U64>((frame + 64u), 0u)));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 80);
}

// 原函式 7503
void paths7503(U32 arg1, U32 arg2, U32 arg3, F32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 time_ms;
    F64 time_ms3;
    F64 value10 = 0, value11 = 0, decimal0, decimal1;
    F64 minimum;
    F64 minimum2;
    F64 time_ms2;
    F64 minimum3;
    F64 minimum4;
    F64 maximum;
    U32 value12 = 0, value13 = 0, frame = 0, value15 = 0, value16 = 0, value17 = 0;
    U32 value18 = 0, value19 = 0, word0, word1, word2;
    F32 value20 = 0, value21 = 0, value22 = 0, real0, real1;
    frame = clientmem::pushframe(48);
    value18 = load<U32>(arg2, 80);
    word0 = load<U32>(value18, 0);
    value12 = load<U32>(word0, 96);
    if (value12) {
        if ((U32(load<U8>(value12, 12)) & 8u)) goto done3;
    }
    value12 = value18;
    word0 = value12;
    if (!(U32(load<U8>(value12, 12)) != 5u)) {
    done3:;
        time_ms = clockms();
        store<U32>(arg1, 24, 0u);
        store<F64>(arg1, 16, time_ms);
        word0 = load<U32>(arg2, 80);
    }
    value12 = word0;
    value7 = F64(arg4);
    value4 = 1.0;
    word2 = load<U32>(arg2, 64);
    word2 = load<U8>(word2, 12);
    value5 = word2 ? 0.0 : 1.0;
    value6 = F64(load<F32>(arg1, 124));
    decimal0 = value5 - value6;
    if (!load<U8>(value12, 24)) {
        value4 = -(expmone((value7 * -0.013388613078852581)));
    }
    minimum = __builtin_wasm_min_f64(value4, 1.0);
    value8 = U32(value4 < 0.0) ? 0.0 : minimum;
    value4 = (decimal0 * value8) + value6;
    if (!U32(value8 > 0.0)) goto done7;
    if (value4 != value6) goto done7;
    value4 = nextfloat(value6, value5);
done7:;
    arg4 = F32(value4);
    store<F32>(arg1, 124, arg4);
    value6 = load<F64>(arg3, 168);
    store<U64>(frame, 40, load<U64>(arg3, 16));
    store<U64>(frame, 32, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 0));
    value4 = 1.0 - F64(arg4);
    if (value4 != 1.0) {
        value4 = value6 * value4;
        minimum2 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg3, 168, value4);
        setopacity(load<U32>(arg3, 228), F32(value4));
    }
    value17 = load<U32>(arg2, 76);
    value12 = load<U32>(arg2, 84);
    if (!load<U8>(value12, 352)) {
        mathusers452(value12);
    }
    value8 = load<F64>(value12, 368);
    value10 = load<F64>(value12, 360);
    store<U64>(arg3, 16, 0ull);
    store<U64>(arg3, 8, 4575657221408423936ull);
    store<U64>(arg3, 0, 1065353216ull);
    store<U8>(arg3, 48, 1u);
    word0 = load<U32>(arg2, 0);
    recordwriters797((load<U32>(word0, 1388) + 24936u), arg3);
    value15 = arg1 + 40u;
    time_ms2 = clockms();
    if (time_ms2 < load<F64>(arg1, 32)) {
        value13 = load<U8>(arg1, 40);
        if (value13) goto done10;
    }
    store<F64>(arg1, 32, (clockms() + 100.0));
    arg2 = arg1 + 44u;
    value12 = load<U8>(arg1, 40);
    value13 = arg2 + (value12 << 3);
    store<F32>(value13, 4, F32(value8));
    store<F32>(value13, 0, F32(value10));
    value13 = value12 + 1u;
    store<U8>(arg1, 40, value13);
    value12 = value13 & 255u;
    if (value12 < 10u) goto done10;
    word0 = value15;
    value16 = arg2 + ((value13 << 2) & 1016u);
    value19 = value16 + 8u;
    if (value19 != (arg2 + (value12 << 3))) {
        word1 = buffers447(value16, value19, ((((value15 + (value12 << 3)) - value16) - 4u) & 4294967288u));
        word1 = load<U8>(value15, 0);
        goto done12;
    }
    word1 = value13;
done12:;
    value13 = word1 - 1u;
    store<U8>(word0, 0, value13);
done10:;
    if ((value13 & 255u) < 2u) goto done13;
    arg4 = load<F32>(arg1, 48);
    value16 = arg1 + 44u;
    value20 = load<F32>(value16, 0);
    arg2 = 0u;
    value4 = expmone((value7 * -0.013388613078852581));
    minimum3 = __builtin_wasm_min_f64((-value4), 1.0);
    value4 = U32(value4 > 0.0) ? 0.0 : minimum3;
    if (value4 > 0.0) {
        do {
            value12 = arg2 << 3;
            ++arg2;
            value13 = value16 + (arg2 << 3);
            value21 = load<F32>(value13, 4);
            value22 = load<F32>(value13, 0);
            value9 = F64(value22);
            value5 = F64(value20);
            value7 = ((value9 - value5) * value4) + value5;
            if (value7 == value5) {
                value7 = nextfloat(value5, value9);
            }
            value12 = value12 + value16;
            word0 = value12;
            value11 = F64(value21);
            value5 = F64(arg4);
            value9 = ((value11 - value5) * value4) + value5;
            if (value9 == value5) {
                decimal1 = nextfloat(value5, value11);
                goto done17;
            }
            decimal1 = value9;
        done17:;
            store<F32>(word0, 4, F32(decimal1));
            store<F32>(value12, 0, F32(value7));
            arg4 = value21;
            value20 = value22;
            value13 = load<U8>(value15, 0);
            word1 = value13;
        } while (arg2 < (word1 - 1u));
        goto done13;
    }
    do {
        value12 = arg2 + 1u;
        value13 = value16 + (value12 << 3);
        value21 = load<F32>(value13, 4);
        arg2 = value16 + (arg2 << 3);
        value22 = load<F32>(value13, 0);
        value5 = F64(value20);
        store<F32>(arg2, 0, (F32((((F64(value22) - value5) * value4) + value5))));
        value5 = F64(arg4);
        store<F32>(arg2, 4, (F32((((F64(value21) - value5) * value4) + value5))));
        arg4 = value21;
        value20 = value22;
        arg2 = value12;
        word0 = arg2;
        value13 = load<U8>(value15, 0);
        word1 = value13;
    } while (word0 < (word1 - 1u));
done13:;
    if (value13 & 255u) {
        value4 = load<F64>(arg3, 168) * 0.2;
        minimum4 = __builtin_wasm_min_f64(value4, 1.0);
        value4 = U32(value4 < 0.0) ? 0.0 : minimum4;
        store<F64>(arg3, 168, value4);
        setopacity(load<U32>(arg3, 228), F32(value4));
        if (!load<U8>(value17, 32)) {
            real0 = load<F32>(value17, 16);
            goto done20;
        }
        time_ms3 = clockms();
        real0 = load<F32>(value17, 16);
        arg4 = load<F32>(value17, 20);
        decimal1 = (time_ms3 - load<F64>(value17, 24)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - arg4))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg4)));
    done20:;
        arg4 = real0;
        real1 = load<F32>(value18, 80);
        arg4 = arg4 * load<F32>(value17, 92);
        arg4 = real1 * (arg4 + arg4);
        store<F32>(arg3, 60, arg4);
        setlinewidth(load<U32>(arg3, 228), arg4);
        if (U32(load<U8>(arg3, 56)) != 1u) {
            store<U8>(arg3, 56, 1u);
            setlinejoin(load<U32>(arg3, 228), 1u);
        }
        if (load<U32>(arg3, 52) != 1u) {
            store<U32>(arg3, 52, 1u);
            setlinecap(load<U32>(arg3, 228), 1u);
        }
        store<U8>(frame, 14, 0u);
        store<U8>(frame, 18, 0u);
        store<U16>(frame, 16, 0u);
        store<U16>(frame, 12, 0u);
        setstrokecolor(arg3, (frame + 12u));
        beginpath(load<U32>(arg3, 228));
        if (!load<U8>(value15, 0)) goto done24;
        arg4 = load<F32>(arg1, 48);
        value18 = arg1 + 44u;
        value20 = load<F32>(value18, 0);
        applytransform(arg3);
        movepath(load<U32>(arg3, 228), value20, arg4);
        arg2 = 1u;
        if (U32(load<U8>(arg1, 40)) <= 1u) goto done24;
        do {
            arg1 = value18 + (arg2 << 3);
            arg4 = load<F32>(arg1, 4);
            value20 = load<F32>(arg1, 0);
            applytransform(arg3);
            linepath(load<U32>(arg3, 228), value20, arg4);
            ++arg2;
            word0 = arg2;
        } while (word0 < U32(load<U8>(value15, 0)));
    done24:;
        applytransform(arg3);
        linepath(load<U32>(arg3, 228), F32(value10), F32(value8));
        applytransform(arg3);
        strokepath(load<U32>(arg3, 228));
    }
    store<U64>(arg3, 0, load<U64>(frame, 24));
    store<U64>(arg3, 16, load<U64>(frame, 40));
    store<U64>(arg3, 8, load<U64>(frame, 32));
    store<U8>(arg3, 48, 1u);
    const F64 minimum5 = __builtin_wasm_min_f64(value6, 1.0);
    value4 = U32(value6 < 0.0) ? 0.0 : minimum5;
    store<F64>(arg3, 168, value4);
    setopacity(load<U32>(arg3, 228), F32(value4));
    clientmem::popframe(frame, 48);
}

// 原函式 7548
void paths7548(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 value22 = 0, real0, real1, real2;
    F64 value23 = 0, value24 = 0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    frame = clientmem::pushframe(544);
    value19 = load<F32>(arg2, 8);
    store<U8>(arg1, 48, 1u);
    value17 = load<F32>(arg1, 16);
    value18 = load<F32>(arg1, 0);
    value20 = value18 * 0.0f;
    value16 = load<F32>(arg1, 8);
    value14 = value16 * 0.0f;
    store<F32>(arg1, 16, (value17 + (value20 + value14)));
    value11 = load<F32>(arg1, 20);
    value15 = load<F32>(arg1, 4);
    value12 = value15 * 0.0f;
    value10 = load<F32>(arg1, 12);
    value13 = value10 * 0.0f;
    store<F32>(arg1, 20, (value11 + (value12 + value13)));
    value11 = value11 * 0.0f;
    real2 = value12;
    value12 = F32(((F64(value19) * 0.5) / 55.0));
    store<F32>(arg1, 12, (value11 + (real2 + (value10 * value12))));
    value10 = value17 * 0.0f;
    store<F32>(arg1, 8, (value10 + (value20 + (value16 * value12))));
    store<F32>(arg1, 4, (value11 + ((value15 * value12) + value13)));
    store<F32>(arg1, 0, (value10 + ((value18 * value12) + value14)));
    if (!load<U8>(5452016u, 0)) {
        store<U64>(5452005u, 0, 0ull);
        store<U64>(5452000u, 0, 0ull);
        store<U64>(5451992u, 0, 0ull);
        store<U64>(5451984u, 0, 0ull);
        store<U8>(5452016u, 0, 1u);
    }
    real0 = load<F32>(5451996u, 0) + 50.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5452000u, 0) + 50.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5452004u, 0) + -50.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    real0 = load<F32>(5452008u, 0) + -50.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done5;
    arg2 = U32(load<U8>(5452012u, 0));
    word0 = arg2;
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
        store<U64>(5452004u, 0, 4776067405938425856ull);
        store<U64>(5451996u, 0, 13999439444940685312ull);
        word0 = 5452012u;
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
        value3 = load<U32>(5451984u, 0);
        if (value3) {
            arg2 = load<U32>(5451992u, 0);
            value5 = arg2 + (value3 * 240u);
            do {
                value4 = load<U32>(arg2, 228);
                if (value4 != 4294967295u) {
                    value6 = load<U32>(arg2, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(arg2, 196));
                        goto done13;
                    }
                    if (load<U32>(clientmem::activehead, 0) != arg2) goto done13;
                    store<U32>(clientmem::activehead, 0, load<U32>(arg2, 196));
                done13:;
                    value3 = load<U32>(arg2, 196);
                    if (value3) {
                        store<U32>(value3, 200, value6);
                    }
                    store<U64>(arg2, 196, 0ull);
                    releasecanvasid(value4);
                    store<U32>(arg2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(arg2, 196)) goto done3;
                if (load<U32>(arg2, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == arg2) goto done3;
                arg2 = arg2 + 240u;
                word0 = arg2;
            } while (word0 != value5);
        }
        store<U32>(5451984u, 0, 0u);
    }
    if (!load<U8>(arg1, 144)) {
        value17 = load<F32>(arg1, 12);
        value18 = load<F32>(arg1, 8);
        value14 = load<F32>(arg1, 4);
        real0 = load<F32>(arg1, 0);
        goto done16;
    }
    value20 = load<F32>(arg1, 100) * 0.0f;
    value16 = load<F32>(arg1, 84);
    value11 = load<F32>(arg1, 8);
    value14 = load<F32>(arg1, 92);
    value10 = load<F32>(arg1, 12);
    value17 = value20 + ((value16 * value11) + (value14 * value10));
    value15 = load<F32>(arg1, 96) * 0.0f;
    value12 = load<F32>(arg1, 80);
    value13 = load<F32>(arg1, 88);
    value18 = value15 + ((value12 * value11) + (value13 * value10));
    value11 = load<F32>(arg1, 0);
    value10 = load<F32>(arg1, 4);
    value14 = value20 + ((value16 * value11) + (value14 * value10));
    real0 = value15 + ((value12 * value11) + (value13 * value10));
done16:;
    value12 = real0;
    real0 = load<F32>(5452004u, 0);
    real0 = real0 - load<F32>(5451996u, 0);
    value11 = __builtin_fabsf(value18);
    value10 = __builtin_fabsf(value14);
    value13 = U32(value10 < value11) ? value11 : value10;
    value11 = __builtin_fabsf(value17);
    value10 = __builtin_fabsf(value12);
    value10 = U32(value10 < value11) ? value11 : value10;
    value12 = U32(value10 < value13) ? value13 : value10;
    if ((real0 * value12) < 0.5f) goto done18;
    real1 = load<F32>(5452008u, 0);
    if ((value12 * (real1 - load<F32>(5452000u, 0))) < 0.5f) goto done18;
    value9 = U32(load<U8>(arg1, 192));
    value5 = load<U32>(5451992u, 0);
    value7 = load<U32>(5451984u, 0);
    value6 = value5 + (value7 * 240u);
    arg2 = value5;
    if (!value7) goto done20;
    do {
        if (load<U32>(arg2, 228) == 4294967295u) goto done20;
        arg2 = arg2 + 240u;
        word0 = arg2;
    } while (word0 != value6);
    value3 = value6;
    goto done19;
done20:;
    if (arg2 == value6) {
        value3 = arg2;
        goto done19;
    }
    value4 = arg2 + 240u;
    if (value6 == value4) {
        value3 = arg2;
        goto done19;
    }
    value3 = arg2;
    do {
        if (load<U32>(arg2, 468) != 4294967295u) {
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
            store<U8>(value3, 236, U32(load<U8>(arg2, 476)));
            store<U32>(value3, 232, load<U32>(arg2, 472));
            value3 = value3 + 240u;
        }
        arg2 = value4;
        value4 = arg2 + 240u;
        word0 = value4;
    } while (word0 != value6);
    value7 = load<U32>(5451984u, 0);
    value5 = load<U32>(5451992u, 0);
done19:;
    value7 = value5 + (value7 * 240u);
    if (value3 != value7) {
        arg2 = value3;
        do {
            value6 = load<U32>(arg2, 228);
            if (value6 != 4294967295u) {
                value8 = load<U32>(arg2, 200);
                if (value8) {
                    store<U32>(value8, 196, load<U32>(arg2, 196));
                    goto done34;
                }
                if (load<U32>(clientmem::activehead, 0) != arg2) goto done34;
                store<U32>(clientmem::activehead, 0, load<U32>(arg2, 196));
            done34:;
                value4 = load<U32>(arg2, 196);
                if (value4) {
                    store<U32>(value4, 200, value8);
                }
                store<U64>(arg2, 196, 0ull);
                releasecanvasid(value6);
                store<U32>(arg2, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(arg2, 196)) goto done3;
            if (load<U32>(arg2, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == arg2) goto done3;
            arg2 = arg2 + 240u;
            word0 = arg2;
        } while (word0 != value7);
    }
    value4 = 0u;
    store<U32>(5451984u, 0, (sdiv<S32>((value3 - value5), 240u)));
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
    value24 = F64(value12);
    value23 = value24 * 1.1;
    value3 = load<U32>(5451984u, 0);
    if (value3) {
        arg2 = load<U32>(5451992u, 0);
        value6 = arg2 + (value3 * 240u);
        value11 = F32((value24 * 1.4286));
        value10 = F32((value24 * 0.8333));
        value5 = 0u;
        do {
            if (U32(load<U8>(arg2, 236)) != value9) goto done40;
            value13 = load<F32>(arg2, 232);
            real0 = value13;
            if (real0 < value10) goto done40;
            if (value11 < value13) goto done40;
            value3 = U32(U32(value12 <= value13) ? U32(U32(value23 >= F64(value13)) ? 2u : 1u) : 0u);
            if (!value5) goto done41;
            if (S32(value3) > S32(value4)) goto done41;
            if (value3 != value4) goto done40;
            if (!U32(value13 > load<F32>(value5, 232))) goto done40;
        done41:;
            value5 = arg2;
            value4 = value3;
        done40:;
            arg2 = arg2 + 240u;
            word0 = arg2;
        } while (word0 != value6);
        if (value5) goto done37;
    }
    value11 = load<F32>(5452000u, 0);
    value10 = load<F32>(5452008u, 0);
    value13 = F32(value23);
    store<F32>(frame, 464, value13);
    value10 = __builtin_ceilf(((value10 - value11) * value13));
    real0 = value10;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done42;
    }
    word0 = 2147483648u;
done42:;
    arg2 = word0;
    value3 = U32(U32(S32(arg2) > 1) ? word0 : 1u);
    value4 = frame + 232u;
    word0 = value4;
    real1 = load<F32>(5452004u, 0);
    real1 = (real1 - load<F32>(5451996u, 0)) * value13;
    value10 = __builtin_ceilf(real1);
    real1 = value10;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value10);
        goto done44;
    }
    word1 = 2147483648u;
done44:;
    arg2 = word1;
    newcanvas(word0, U32(U32(S32(arg2) > 1) ? word1 : 1u), value3);
    resetcanvas(value4);
    store<U8>(frame, 424, U32(load<U8>(frame, 468)));
    savecanvas(load<U32>(frame, 460));
    copydest = copymemory(((frame + 40u) | 4u), value4, 184u);
    value10 = load<F32>(frame, 252);
    value14 = load<F32>(frame, 236);
    value15 = value14 * 0.0f;
    value12 = load<F32>(frame, 244);
    value13 = value12 * 0.0f;
    value11 = value10 + (value15 + value13);
    value10 = value10 * 0.0f;
    value22 = load<F32>(frame, 464);
    value14 = value10 + ((value14 * value22) + value13);
    value19 = -load<F32>(5451996u, 0);
    value12 = value10 + (value15 + (value22 * value12));
    value17 = load<F32>(5452000u, 0);
    value13 = value11 + ((value14 * value19) - (value12 * value17));
    value11 = value11 * 0.0f;
    value10 = value11 + (value14 + (value12 * 0.0f));
    value12 = value11 + ((value14 * 0.0f) + value12);
    value18 = value13 + ((value10 * 0.0f) + (value12 * 0.0f));
    value11 = value13 * 0.0f;
    value10 = value10 * 0.7071067690849304f;
    value21 = value11 + (value10 + (value12 * -0.7071067690849304f));
    value20 = value11 + (value10 + (value12 * 0.7071067690849304f));
    value16 = value20 * 0.0f;
    store<F32>(frame, 252, (value18 + ((value21 * -4.0f) + value16)));
    store<U32>(frame, 292, 1084227584u);
    store<U8>(frame, 280, 1u);
    value10 = load<F32>(frame, 248);
    value14 = load<F32>(frame, 232);
    value15 = value14 * 0.0f;
    value12 = load<F32>(frame, 240);
    value13 = value12 * 0.0f;
    value11 = value10 + (value15 + value13);
    value10 = value10 * 0.0f;
    value14 = value10 + ((value14 * value22) + value13);
    value12 = value10 + (value15 + (value22 * value12));
    value13 = value11 + ((value14 * value19) - (value17 * value12));
    value11 = value11 * 0.0f;
    value10 = value11 + (value14 + (value12 * 0.0f));
    value12 = value11 + ((value14 * 0.0f) + value12);
    value15 = value13 + ((value10 * 0.0f) + (value12 * 0.0f));
    value11 = value13 * 0.0f;
    value10 = value10 * 0.7071067690849304f;
    value14 = value11 + (value10 + (value12 * -0.7071067690849304f));
    value12 = value11 + (value10 + (value12 * 0.7071067690849304f));
    value13 = value12 * 0.0f;
    store<F32>(frame, 248, (value15 + ((value14 * -4.0f) + value13)));
    value11 = value18 * 0.0f;
    store<F32>(frame, 244, (value11 + ((value21 * 0.0f) + value20)));
    value10 = value15 * 0.0f;
    store<F32>(frame, 240, (value10 + ((value14 * 0.0f) + value12)));
    store<F32>(frame, 236, (value11 + (value21 + value16)));
    store<F32>(frame, 232, (value10 + (value14 + value13)));
    setlinewidth(load<U32>(frame, 460), 5.0f);
    if (U32(load<U8>(frame, 288)) != 1u) {
        store<U8>(frame, 288, 1u);
        setlinejoin(load<U32>(frame, 460), 1u);
    }
    if (load<U32>(frame, 284) != 1u) {
        store<U32>(frame, 284, 1u);
        setlinecap(load<U32>(frame, 460), 1u);
    }
    store<U8>(frame, 14, 255u);
    store<U8>(frame, 482, 255u);
    store<U16>(frame, 480, 65535u);
    store<U16>(frame, 12, 65535u);
    arg2 = frame + 232u;
    setstrokecolor(arg2, (frame + 12u));
    store<U8>(frame, 10, 255u);
    store<U8>(frame, 474, 255u);
    store<U16>(frame, 472, 65535u);
    store<U16>(frame, 8, 65535u);
    setfillcolor(arg2, (frame + 8u));
    beginpath(load<U32>(frame, 460));
    applytransform(arg2);
    movepath(load<U32>(frame, 460), -37.0f, 0.0f);
    applytransform(arg2);
    linepath(load<U32>(frame, 460), -25.0f, -9.0f);
    applytransform(arg2);
    linepath(load<U32>(frame, 460), -25.0f, 9.0f);
    closepath(load<U32>(frame, 460));
    fillpath(load<U32>(frame, 460));
    applytransform(arg2);
    strokepath(load<U32>(frame, 460));
    if (!load<U8>(6491152u, 0)) {
        indirect410(6490724u, 362657u);
        store<U8>(6491152u, 0, 1u);
    }
    if (!load<U8>(6491584u, 0)) {
        store<U32>(6491532u, 0, 6491468u);
        store<U32>(6491456u, 0, 6491424u);
        store<U32>(6491412u, 0, 6491156u);
        store<U32>(6491556u, 0, 4294967295u);
        store<U64>(6491536u, 0, 137438953472ull);
        store<U64>(6491460u, 0, 274877906944ull);
        store<U64>(6491416u, 0, 274877906944ull);
        store<U64>(6491548u, 0, 4ull);
        store<U8>(6491562u, 0, 0u);
        store<U16>(6491560u, 0, 0u);
        store<U16>(6491544u, 0, 0u);
        store<U8>(6491580u, 0, 0u);
        store<U8>(6491576u, 0, 0u);
        store<U8>(6491572u, 0, 0u);
        store<U8>(6491564u, 0, 0u);
        store<U64>(frame, 536, 69784829952ull);
        store<U64>(frame, 528, 0ull);
        store<U64>(frame, 520, 9223372037920129024ull);
        store<U64>(frame, 512, 2147483648ull);
        store<U64>(frame, 504, 1065353216ull);
        word0 = browserhooks624(6491156u, (frame + 504u));
        store<U64>(frame, 496, 4728779609845268480ull);
        store<U64>(frame, 488, 13952151648847527936ull);
        arg2 = frame + 488u;
        word0 = mathusers483(6491156u, arg2, 0.0f, 180.0f);
        word0 = mathusers483(6491156u, arg2, 180.0f, 180.0f);
        store<U64>(frame, 536, 69784829952ull);
        store<U64>(frame, 528, 0ull);
        store<U64>(frame, 520, 1065353216ull);
        store<U64>(frame, 512, 0ull);
        store<U64>(frame, 504, 1065353216ull);
        word0 = browserhooks624(6491156u, (frame + 504u));
        if (load<U8>(6491572u, 0)) {
            value4 = load<U32>(6491564u, 0);
            if (!value4) goto done51;
            arg2 = load<U32>(value4, 0);
            store<U32>(value4, 0, (arg2 - 1u));
            if (arg2 != 1u) goto done51;
            indirect371((value4 + 4u));
            freeblock(value4);
        done51:;
            store<U8>(6491572u, 0, 0u);
        }
        if (load<U8>(6491580u, 0)) {
            arg2 = load<U32>(6491576u, 0);
            if (arg2 != 4294967295u) {
                releasepathid(arg2);
                store<U32>(6491576u, 0, 4294967295u);
            }
            store<U8>(6491580u, 0, 0u);
        }
        store<U8>(6491584u, 0, 1u);
    }
    if (!load<U8>(6492016u, 0)) {
        owners585(6491588u, 6490724u, 6491156u);
        store<U8>(6492016u, 0, 1u);
    }
    arg2 = owners382(6491588u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform((frame + 232u));
        word0 = load<U32>(frame, 460);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6491976u, 0)));
    }
    beginpath(load<U32>(frame, 460));
    arg2 = frame + 232u;
    applytransform(arg2);
    ellipsepath(load<U32>(frame, 460), 0.0f, 0.0f, 30.0f, 20.0f, 0.0f);
    applytransform(arg2);
    strokepath(load<U32>(frame, 460));
    store<U32>(frame, 292, 1077936128u);
    setlinewidth(load<U32>(frame, 460), 3.0f);
    beginpath(load<U32>(frame, 460));
    applytransform(arg2);
    movepath(load<U32>(frame, 460), 25.0f, -5.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(frame, 460), 35.0f, -5.0f, 40.0f, -15.0f);
    applytransform(arg2);
    strokepath(load<U32>(frame, 460));
    beginpath(load<U32>(frame, 460));
    applytransform(arg2);
    arcpath(load<U32>(frame, 460), 40.0f, -15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(frame, 460));
    beginpath(load<U32>(frame, 460));
    applytransform(arg2);
    movepath(load<U32>(frame, 460), 25.0f, 5.0f);
    applytransform(arg2);
    quadraticpath(load<U32>(frame, 460), 35.0f, 5.0f, 40.0f, 15.0f);
    applytransform(arg2);
    strokepath(load<U32>(frame, 460));
    beginpath(load<U32>(frame, 460));
    applytransform(arg2);
    arcpath(load<U32>(frame, 460), 40.0f, 15.0f, 5.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(frame, 460));
    word0 = copymemory(arg2, copydest, 178u);
    beginpath(load<U32>(frame, 460));
    restorecanvas(load<U32>(frame, 460));
    browserhooks532(5451984u, arg2);
    word0 = load<U32>(5451992u, 0);
    value5 = (word0 + (load<U32>(5451984u, 0) * 240u)) - 240u;
    value3 = load<U32>(frame, 460);
    if (value3 == 4294967295u) goto done37;
    value4 = load<U32>(frame, 432);
    if (value4) {
        store<U32>(value4, 196, load<U32>(frame, 428));
        goto done57;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done57;
    arg2 = load<U32>(frame, 428);
    store<U32>(clientmem::activehead, 0, arg2);
    goto done56;
done57:;
    arg2 = load<U32>(frame, 428);
done56:;
    if (arg2) {
        store<U32>(arg2, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(value3);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done37:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
    value18 = load<F32>(5452004u, 0);
    value21 = load<F32>(5451996u, 0);
    value17 = load<F32>(value5, 232);
    value20 = load<F32>(5452008u, 0);
    value19 = load<F32>(5452000u, 0);
    store<U64>(frame, 56, load<U64>(arg1, 16));
    store<U64>(frame, 48, load<U64>(arg1, 8));
    store<U64>(frame, 40, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value10 = load<F32>(arg1, 16);
    value16 = load<F32>(arg1, 0);
    value14 = value16 * 0.0f;
    value15 = load<F32>(arg1, 8);
    value11 = value15 * 0.0f;
    value12 = value10 + (value14 + value11);
    value13 = value12 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value14 + value15);
    value10 = value11 * 0.0f;
    store<F32>(arg1, 0, (value13 + (value16 + value10)));
    store<F32>(arg1, 8, (value13 + ((value16 * -0.0f) + value11)));
    store<F32>(arg1, 16, (value12 + ((value16 * 0.0f) + value10)));
    value10 = load<F32>(arg1, 20);
    value16 = load<F32>(arg1, 4);
    value14 = value16 * 0.0f;
    value15 = load<F32>(arg1, 12);
    value11 = value15 * 0.0f;
    value12 = value10 + (value14 + value11);
    value13 = value12 * 0.0f;
    value10 = value10 * 0.0f;
    value16 = value10 + (value16 + value11);
    value11 = value10 + (value14 + value15);
    value10 = value11 * 0.0f;
    store<F32>(arg1, 4, (value13 + (value16 + value10)));
    store<F32>(arg1, 12, (value13 + ((value16 * -0.0f) + value11)));
    store<F32>(arg1, 20, (value12 + ((value16 * 0.0f) + value10)));
    value6 = load<U8>(arg1, 177);
    if (value6) {
        store<U8>(arg1, 177, 0u);
        setcomposite(load<U32>(arg1, 228), 0u);
    }
    value14 = value20 - value19;
    value15 = value17 * value14;
    value12 = value18 - value21;
    value13 = value12 * value17;
    if (load<U8>(arg1, 219)) {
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
        arg2 = frame + 232u;
        newcanvas(arg2, U32(U32(S32(value3) > 1) ? value3 : 1u), U32(U32(S32(value4) > 1) ? value4 : 1u));
        resetcanvas(arg2);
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
        arg2 = load<U8>(arg1, 219);
        value23 = F64(arg2) / 255.0;
        if (value23 != 1.0) {
            value23 = value23 * load<F64>(frame, 400);
            minimum = __builtin_wasm_min_f64(value23, 1.0);
            value23 = U32(value23 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 400, value23);
            setopacity(load<U32>(frame, 460), F32(value23));
            word1 = load<U8>(arg1, 219);
            goto done69;
        }
        word1 = arg2;
    done69:;
        arg2 = word1 & 255u;
        if (arg2) {
            value11 = F32((255.0 / F64(arg2)));
            value10 = value11 * F32(U32(load<U8>(arg1, 217)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done71;
            }
            word1 = 0u;
        done71:;
            word1 = word1 << 8;
            value10 = value11 * F32(U32(load<U8>(arg1, 218)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real2 = value10;
            if (U32(real2 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done73;
            }
            word2 = 0u;
        done73:;
            arg2 = word1 | (word2 << 16);
            value10 = value11 * F32(U32(load<U8>(arg1, 216)));
            value10 = U32(value10 < 255.0f) ? value10 : 255.0f;
            real1 = value10;
            if (U32(real1 < 4294967296.0f) & U32(value10 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value10);
                goto done75;
            }
            word1 = 0u;
        done75:;
            word1 = word1 | arg2;
            goto done70;
        }
        word1 = 0u;
    done70:;
        value5 = word1;
        arg2 = word1 >> 16;
        store<U8>(word0, 6, arg2);
        store<U16>(frame, 504, value5);
        store<U16>(frame, 4, value5);
        store<U8>(frame, 506, arg2);
        arg2 = frame + 232u;
        setfillcolor(arg2, (frame + 4u));
        applytransform(arg2);
        fillrect(load<U32>(frame, 460), 0.0f, 0.0f, F32(S32(value3)), F32(S32(value4)));
        if (load<U32>(frame, 460) == 4294967295u) goto done62;
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        drawcanvasregion(word0, load<U32>(frame, 460), 0.0f, 0.0f, value13, value15, value21, value19, value12, value14);
        store<F64>(frame, 440, clockms());
        arg2 = load<U32>(frame, 460);
        if (arg2 == 4294967295u) goto done62;
        value4 = load<U32>(frame, 432);
        if (value4) {
            store<U32>(value4, 196, load<U32>(frame, 428));
            goto done64;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 232u)) goto done64;
        value3 = load<U32>(frame, 428);
        store<U32>(clientmem::activehead, 0, value3);
        goto done63;
    }
    if (load<U32>(value5, 228) == 4294967295u) goto done61;
    applytransform(arg1);
    word0 = load<U32>(arg1, 228);
    drawcanvasregion(word0, load<U32>(value5, 228), 0.0f, 0.0f, value13, value15, value21, value19, value12, value14);
    store<F64>(value5, 208, clockms());
    goto done61;
done64:;
    value3 = load<U32>(frame, 428);
done63:;
    if (value3) {
        store<U32>(value3, 200, value4);
    }
    store<U64>(frame, 428, 0ull);
    releasecanvasid(arg2);
    store<U32>(frame, 460, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done62:;
    if (load<U32>(frame, 428)) goto done3;
    if (load<U32>(frame, 432)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 232u)) goto done3;
done61:;
    if (value6 != U32(load<U8>(arg1, 177))) {
        store<U8>(arg1, 177, value6);
        setcomposite(load<U32>(arg1, 228), value6);
    }
    store<U64>(arg1, 0, load<U64>(frame, 40));
    store<U64>(arg1, 16, load<U64>(frame, 56));
    store<U64>(arg1, 8, load<U64>(frame, 48));
    store<U8>(arg1, 48, 1u);
done18:;
    clientmem::popframe(frame, 544);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 7913
void paths7913(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, real2;
    F64 value16 = 0, value17 = 0;
    F64 time_ms;
    F64 minimum;
    F64 minimum2;
    frame = clientmem::pushframe(96);
    store<U64>(frame, 88, load<U64>(arg2, 16));
    store<U64>(frame, 80, load<U64>(arg2, 8));
    store<U64>(frame, 72, load<U64>(arg2, 0));
    if (!load<U8>(arg3, 12)) goto done4;
    if (load<U8>(arg3, 13)) goto done4;
    value9 = load<F32>(arg2, 8);
    value8 = load<F32>(arg2, 0);
    if (U32(load<U8>(arg3, 15)) <= 1u) {
        value10 = load<F32>(arg2, 16);
        store<F32>(arg2, 16, (value10 + ((value8 * 0.0f) + (value9 * 0.0f))));
        value10 = value10 * 0.0f;
        store<F32>(arg2, 8, (value10 + ((value8 * 0.8414709568023682f) + (value9 * 0.5403022766113281f))));
        store<F32>(arg2, 0, (value10 + ((value8 * 0.5403022766113281f) + (value9 * -0.8414709568023682f))));
        value10 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 4);
        value8 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value10 + ((value9 * 0.0f) + (value8 * 0.0f))));
        value10 = value10 * 0.0f;
        store<F32>(arg2, 12, (value10 + ((value9 * 0.8414709568023682f) + (value8 * 0.5403022766113281f))));
        store<F32>(arg2, 4, (value10 + ((value9 * 0.5403022766113281f) + (value8 * -0.8414709568023682f))));
        goto done3;
    }
    value10 = load<F32>(arg2, 16);
    store<F32>(arg2, 16, (value10 + ((value8 * 0.0f) + (value9 * 0.0f))));
    value10 = value10 * 0.0f;
    store<F32>(arg2, 8, (value10 + (value8 + (value9 * 6.123234e-17f))));
    store<F32>(arg2, 0, (value10 + ((value8 * 6.123234e-17f) - value9)));
    value10 = load<F32>(arg2, 20);
    value11 = value10 * 0.0f;
    value9 = load<F32>(arg2, 4);
    real2 = value9 * 6.123234e-17f;
    value8 = load<F32>(arg2, 12);
    store<F32>(arg2, 4, (value11 + (real2 - value8)));
    store<F32>(arg2, 20, (value10 + ((value9 * 0.0f) + (value8 * 0.0f))));
    store<F32>(arg2, 12, (value11 + (value9 + (value8 * 6.123234e-17f))));
    goto done3;
done4:;
    value4 = load<U8>(arg1, 5);
    if (!(value4 < 6u)) {
        time_ms = clockms();
        value17 = load<F64>(arg1, 56);
        value13 = load<F32>(arg2, 16);
        value10 = load<F32>(arg2, 0);
        value11 = load<F32>(arg2, 8);
        store<F32>(arg2, 16, (value13 + ((value10 * 0.0f) + (value11 * 0.0f))));
        value9 = load<F32>(arg2, 20);
        value12 = load<F32>(arg2, 4);
        value14 = load<F32>(arg2, 12);
        store<F32>(arg2, 20, (value9 + ((value12 * 0.0f) + (value14 * 0.0f))));
        value15 = value9 * 0.0f;
        value16 = (trigsine(((time_ms - value17) * 0.01))) * 0.1;
        value9 = F32(trigcosine(value16));
        value8 = F32(trigsine(value16));
        store<F32>(arg2, 12, (value15 + ((value14 * value9) - (value12 * value8))));
        value13 = value13 * 0.0f;
        store<F32>(arg2, 8, (value13 + ((value11 * value9) - (value10 * value8))));
        store<F32>(arg2, 4, (value15 + ((value12 * value9) + (value14 * value8))));
        store<F32>(arg2, 0, (value13 + ((value10 * value9) + (value11 * value8))));
    done3:;
        store<U8>(arg2, 48, 1u);
        value4 = U32(load<U8>(arg1, 5));
    }
    value5 = U32(load<U8>(arg3, 9));
    value6 = U32(load<U8>(arg3, 8));
    word0 = frame;
    value9 = 1.0f - (F32((F64(U32(load<U8>(arg3, 11))) / 255.0)));
    value10 = F32((F64(U32(load<U8>(arg3, 10))) / 255.0));
    value8 = ((value9 * 0.7803921699523926f) + value10) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done6;
    }
    word1 = 0u;
done6:;
    arg3 = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value11 = F32((F64(value5) / 255.0));
    value8 = ((value9 * 0.7647058963775635f) + value11) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done8;
    }
    word1 = 0u;
done8:;
    value5 = word1;
    store<U8>(word0, 65, word1);
    word0 = frame;
    value12 = F32((F64(value6) / 255.0));
    value8 = ((value9 * 0.7411764860153198f) + value12) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done10;
    }
    word1 = 0u;
done10:;
    value6 = word1;
    store<U8>(word0, 64, word1);
    store<U8>(frame, 66, arg3);
    store<U16>(frame, 20, U32(load<U16>(frame, 64)));
    setfillcolor(arg2, (frame + 20u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 14.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    word0 = frame;
    value4 = U32(value4 > 5u) ? 3447003u : 8026746u;
    value8 = ((value9 * (F32(((F64((value4 & 251u))) / 255.0)))) + value10) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done12;
    }
    word1 = 0u;
done12:;
    value7 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value8 = ((value9 * (F32(((F64(((value4 >> 8) & 250u))) / 255.0)))) + value11) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 57, word1);
    word0 = frame;
    value9 = ((value9 * (F32(((F64((value4 >> 16))) / 255.0)))) + value12) * 255.0f;
    if (U32(value9 < 4294967296.0f) & U32(value9 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value9);
        goto done16;
    }
    word1 = 0u;
done16:;
    store<U8>(word0, 56, word1);
    store<U8>(frame, 58, value7);
    store<U16>(frame, 16, U32(load<U16>(frame, 56)));
    setfillcolor(arg2, (frame + 16u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 11.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    if (U32(load<U8>(arg1, 5)) >= 6u) {
        store<U8>(frame, 14, 60u);
        store<U8>(frame, 50, 60u);
        store<U16>(frame, 48, 19687u);
        store<U16>(frame, 12, 19687u);
        setfillcolor(arg2, (frame + 12u));
        beginpath(load<U32>(arg2, 228));
        applytransform(arg2);
        movepath(load<U32>(arg2, 228), 11.0f, 0.0f);
        applytransform(arg2);
        linepath(load<U32>(arg2, 228), 0.0f, -4.0f);
        applytransform(arg2);
        linepath(load<U32>(arg2, 228), 0.0f, 4.0f);
        closepath(load<U32>(arg2, 228));
        fillpath(load<U32>(arg2, 228));
        store<U8>(frame, 10, 241u);
        store<U8>(frame, 42, 241u);
        store<U16>(frame, 40, 61676u);
        store<U16>(frame, 8, 61676u);
        setfillcolor(arg2, (frame + 8u));
        beginpath(load<U32>(arg2, 228));
        applytransform(arg2);
        movepath(load<U32>(arg2, 228), -11.0f, 0.0f);
        applytransform(arg2);
        linepath(load<U32>(arg2, 228), 0.0f, -4.0f);
        applytransform(arg2);
        linepath(load<U32>(arg2, 228), 0.0f, 4.0f);
        closepath(load<U32>(arg2, 228));
        fillpath(load<U32>(arg2, 228));
    }
    store<U8>(frame, 6, arg3);
    store<U8>(frame, 33, value5);
    store<U8>(frame, 32, value6);
    store<U8>(frame, 34, arg3);
    store<U16>(frame, 4, U32(load<U16>(frame, 32)));
    setfillcolor(arg2, (frame + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 2.799999952316284f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    if (U32(load<U8>(arg1, 5)) <= 5u) {
        if (!(U32(load<U8>(6427528u, 0)) & 1u)) {
            indirect410(6427100u, 403578u);
            store<U8>(6427528u, 0, 1u);
        }
        value16 = load<F64>(arg2, 168);
        value17 = value16 * 0.5;
        minimum = __builtin_wasm_min_f64(value17, 1.0);
        value17 = U32(value17 < 0.0) ? 0.0 : minimum;
        store<F64>(arg2, 168, value17);
        setopacity(load<U32>(arg2, 228), F32(value17));
        store<U8>(frame, 2, 255u);
        store<U8>(frame, 26, 255u);
        store<U16>(frame, 24, 65535u);
        store<U16>(frame, 0, 65535u);
        setfillcolor(arg2, frame);
        arg1 = owners382(6427100u);
        if (load<U32>(arg1, 0) != 4294967295u) {
            applytransform(arg2);
            word0 = load<U32>(arg2, 228);
            word1 = load<U32>(arg1, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(6427488u, 0)));
        }
        minimum2 = __builtin_wasm_min_f64(value16, 1.0);
        value16 = U32(value16 < 0.0) ? 0.0 : minimum2;
        store<F64>(arg2, 168, value16);
        setopacity(load<U32>(arg2, 228), F32(value16));
    }
    store<U64>(arg2, 0, load<U64>(frame, 72));
    store<U64>(arg2, 16, load<U64>(frame, 88));
    store<U64>(arg2, 8, load<U64>(frame, 80));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 96);
}

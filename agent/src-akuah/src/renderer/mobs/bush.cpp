#include "functions.hpp"

// 世界繪製共用類型：bush

// 原函式 7459
void artbush(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    U32 word2;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 canvasc;
    F32 canvasd2;
    F32 canvasb2;
    F32 canvasb3;
    F32 canvastranslatex;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 canvasb;
    F32 canvasd;
    F32 canvasd3;
    F32 canvasa;
    F32 canvasc2;
    F32 value26 = 0, value27 = 0, value28 = 0, real0, real1, real2;
    F32 real3;
    F64 value29 = 0, value30 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    F64 elapsedcast;
    F64 time_ms3;
    F64 minimum;
    U64 value31 = 0;
    frame = clientmem::pushframe(544);
    store<U64>(frame, 72, canvasview{canvas}.translationbits());
    store<U64>((frame + 64u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 56, canvasview{canvas}.matrixab());
    value13 = canvasview{canvas}.tintbits();
    if (entity) {
        value6 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value6}.interpolating()) {
            real0 = entities::radiusview{value6}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value6}.target();
        elapsed = entities::radiusview{value6}.start();
        decimal1 = (time_ms - entities::radiusview{value6}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - elapsed))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(elapsed)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    elapsed = real0;
    canvasview{canvas}.setdirty(1u);
    value15 = canvasview{canvas}.translatex();
    value14 = canvasview{canvas}.a();
    value16 = value14 * 0.0f;
    canvasc = canvasview{canvas}.c();
    value20 = canvasc * 0.0f;
    value19 = value15 + (value16 + value20);
    canvasview{canvas}.settranslatex(value19);
    value17 = value15 * 0.0f;
    value15 = value17 + (value16 + (elapsed * canvasc));
    canvasview{canvas}.setc(value15);
    value16 = value17 + ((value14 * elapsed) + value20);
    canvasview{canvas}.seta(value16);
    value14 = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value17 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value22 = canvasd * 0.0f;
    value18 = value14 + (value17 + value22);
    canvasview{canvas}.settranslatey(value18);
    value23 = value14 * 0.0f;
    value14 = value23 + (value17 + (elapsed * canvasd));
    canvasview{canvas}.setd(value14);
    elapsed = value23 + ((canvasb * elapsed) + value22);
    canvasview{canvas}.setb(elapsed);
    if (entity) {
        value6 = frame + 272u;
        body = entities::entityview{entity}.flash();
        composeflash(value6, body);
        composeflash(value6, body);
        composeflash((frame + 48u), body);
        canvasview{canvas}.settintbits(load<U32>(frame, 48));
        value18 = canvasview{canvas}.translatey();
        value14 = canvasview{canvas}.d();
        value19 = canvasview{canvas}.translatex();
        value15 = canvasview{canvas}.c();
        value16 = canvasview{canvas}.a();
        elapsed = canvasview{canvas}.b();
    }
    canvasview{canvas}.setdirty(1u);
    canvasview{canvas}.settranslatey((value18 + ((elapsed * -35.87099838256836f) + (value14 * -31.459999084472656f))));
    canvasview{canvas}.settranslatex((value19 + ((value16 * -35.87099838256836f) + (value15 * -31.459999084472656f))));
    value18 = value18 * 0.0f;
    canvasview{canvas}.setd((value18 + ((elapsed * 0.0f) + value14)));
    value19 = value19 * 0.0f;
    canvasview{canvas}.setc((value19 + ((value16 * 0.0f) + value15)));
    canvasview{canvas}.setb((value18 + (elapsed + (value14 * 0.0f))));
    canvasview{canvas}.seta((value19 + (value16 + (value15 * 0.0f))));
    if (!(U32(load<U8>(6340740u, 0)) & 1u)) {
        recordwriters547((frame + 40u), 388933u);
        word1 = load<U32>(frame, 40);
        word2 = load<U32>(frame, 44);
        word0 = browserhooks507(6340732u, word1, word2);
        store<U8>(6340740u, 0, 1u);
    }
    value5 = load<U32>(6340732u, 0);
    if (!value5) goto branch13;
    if (load<U8>((value5 + 64u), 0u)) {
        value14 = load<F32>(value5, 60);
        value15 = 0.0f;
        elapsed = 0.0f;
        real0 = load<F32>(value5, 56);
        goto done14;
    }
    if (load<U8>(value5, 116)) goto done16;
    body = load<U32>(value5, 36);
    if (body) {
        entity = load<U32>(value5, 44);
        body = entity + (body << 2);
        value31 = load<U64>(4428640u, 0);
        do {
            value6 = load<U32>(entity, 0);
            store<U32>(frame, 536, value5);
            value6 = load<U32>(value5, 8) + (value6 * 924u);
            value7 = load<U8>(value6, 920);
            if (value7 == 255u) goto done12;
            store<U32>(frame, 80, (frame + 536u));
            store<U64>(frame, 272, value31);
            word0 = frame + 80u;
            word1 = value6;
            word2 = load<U32>(((frame + 272u) + (value7 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            entity = entity + 4u;
            word0 = entity;
        } while (word0 != body);
        if (load<U8>(value5, 116)) goto done16;
    }
    store<U64>(value5, 100, 0ull);
    store<U64>(value5, 108, 0ull);
    store<U8>(value5, 116, 1u);
done16:;
    value15 = load<F32>(value5, 104);
    value14 = value15 + load<F32>(value5, 112);
    elapsed = load<F32>(value5, 100);
    real0 = elapsed + load<F32>(value5, 108);
done14:;
    value16 = real0;
    value11 = value5 + 68u;
    real0 = load<F32>(value5, 80) - elapsed;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done20;
    real0 = load<F32>(value5, 84) - value15;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done20;
    real0 = load<F32>(value5, 88) - value16;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done20;
    real0 = load<F32>(value5, 92) - value14;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done20;
    body = U32(load<U8>(value5, 96));
    word0 = body;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done21;
    store<U32>(frame, 32, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done21;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done21:;
    if (!(word0 == (word1 & 1u))) {
    done20:;
        store<F32>(value5, 80, elapsed);
        store<F32>(value5, 92, value14);
        store<F32>(value5, 88, value16);
        store<F32>(value5, 84, value15);
        word0 = value5;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done23;
        store<U32>(frame, 16, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 16u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done23;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done23:;
        store<U8>(word0, 96, (word1 & 1u));
        body = load<U32>(value5, 68);
        if (body) {
            entity = load<U32>(value5, 76);
            value6 = entity + (body * 240u);
            do {
                value7 = load<U32>(entity, 228);
                if (value7 != 4294967295u) {
                    body = load<U32>(entity, 200);
                    if (body) {
                        store<U32>(body, 196, load<U32>(entity, 196));
                        goto done28;
                    }
                    if (load<U32>(clientmem::activehead, 0) != entity) goto done28;
                    store<U32>(clientmem::activehead, 0, load<U32>(entity, 196));
                done28:;
                    value8 = load<U32>(entity, 196);
                    if (value8) {
                        store<U32>(value8, 200, body);
                    }
                    store<U64>(entity, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(entity, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(entity, 196)) goto done7;
                if (load<U32>(entity, 200)) goto done7;
                if (load<U32>(clientmem::activehead, 0) == entity) goto done7;
                entity = entity + 240u;
                word0 = entity;
            } while (word0 != value6);
        }
        store<U32>(value11, 0, 0u);
    }
    if (!canvasview{canvas}.hasparent()) {
        elapsed = canvasview{canvas}.d();
        value15 = canvasview{canvas}.c();
        value16 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done31;
    }
    value14 = load<F32>(canvas, 100) * 0.0f;
    value16 = load<F32>(canvas, 84);
    value15 = canvasview{canvas}.c();
    value19 = load<F32>(canvas, 92);
    canvasd2 = canvasview{canvas}.d();
    elapsed = value14 + ((value16 * value15) + (value19 * canvasd2));
    value20 = load<F32>(canvas, 96) * 0.0f;
    value17 = load<F32>(canvas, 80);
    value21 = load<F32>(canvas, 88);
    value15 = value20 + ((value17 * value15) + (value21 * canvasd2));
    real0 = value14;
    value14 = canvasview{canvas}.a();
    real2 = value19;
    canvasb2 = canvasview{canvas}.b();
    value16 = real0 + ((value16 * value14) + (real2 * canvasb2));
    real0 = value20 + ((value17 * value14) + (value21 * canvasb2));
done31:;
    value14 = real0;
    real0 = load<F32>(value5, 88);
    real0 = real0 - load<F32>(value5, 80);
    value15 = __builtin_fabsf(value15);
    value16 = __builtin_fabsf(value16);
    value15 = U32(value15 > value16) ? value15 : value16;
    elapsed = __builtin_fabsf(elapsed);
    value14 = __builtin_fabsf(value14);
    elapsed = U32(elapsed > value14) ? elapsed : value14;
    elapsed = U32(elapsed < value15) ? value15 : elapsed;
    real1 = elapsed;
    if ((real0 * real1) < 0.5f) goto done8;
    real1 = load<F32>(value5, 92);
    if ((elapsed * (real1 - load<F32>(value5, 84))) < 0.5f) goto done8;
    value12 = U32(canvasview{canvas}.grayscale());
    body = load<U32>(value5, 76);
    value9 = load<U32>(value5, 68);
    value8 = body + (value9 * 240u);
    entity = body;
    if (!value9) goto done34;
    do {
        if (load<U32>(entity, 228) == 4294967295u) goto done34;
        entity = entity + 240u;
        word0 = entity;
    } while (word0 != value8);
    value6 = value8;
    goto done33;
done34:;
    if (entity == value8) {
        value6 = entity;
        goto done33;
    }
    value7 = entity + 240u;
    if (value8 == value7) {
        value6 = entity;
        goto done33;
    }
    value6 = entity;
    do {
        if (load<U32>(entity, 468) != 4294967295u) {
            if (value6 != value7) {
                value9 = load<U32>(value6, 228);
                if (value9 != 4294967295u) {
                    body = load<U32>(value6, 200);
                    if (body) {
                        store<U32>(body, 196, load<U32>(value6, 196));
                        goto done42;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value6) goto done42;
                    store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
                done42:;
                    value10 = load<U32>(value6, 196);
                    if (value10) {
                        store<U32>(value10, 200, body);
                    }
                    store<U64>(value6, 196, 0ull);
                    releasecanvasid(value9);
                    store<U32>(value6, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value6, 196)) goto done7;
                if (load<U32>(value6, 200)) goto done7;
                if (load<U32>(clientmem::activehead, 0) == value6) goto done7;
                movecanvas(value6, value7);
            }
            store<U8>(value6, 236, U32(load<U8>(entity, 476)));
            store<U32>(value6, 232, load<U32>(entity, 472));
            value6 = value6 + 240u;
        }
        entity = value7;
        value7 = entity + 240u;
        word0 = value7;
    } while (word0 != value8);
    value9 = load<U32>(value5, 68);
    body = load<U32>(value5, 76);
done33:;
    value8 = body + (value9 * 240u);
    if (value6 != value8) {
        entity = value6;
        do {
            value9 = load<U32>(entity, 228);
            if (value9 != 4294967295u) {
                value7 = load<U32>(entity, 200);
                if (value7) {
                    store<U32>(value7, 196, load<U32>(entity, 196));
                    goto done48;
                }
                if (load<U32>(clientmem::activehead, 0) != entity) goto done48;
                store<U32>(clientmem::activehead, 0, load<U32>(entity, 196));
            done48:;
                value10 = load<U32>(entity, 196);
                if (value10) {
                    store<U32>(value10, 200, value7);
                }
                store<U64>(entity, 196, 0ull);
                releasecanvasid(value9);
                store<U32>(entity, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(entity, 196)) goto done7;
            if (load<U32>(entity, 200)) goto done7;
            if (load<U32>(clientmem::activehead, 0) == entity) goto done7;
            entity = entity + 240u;
            word0 = entity;
        } while (word0 != value8);
    }
    store<U32>(value5, 68, (sdiv<S32>((value6 - body), 240u)));
    store<U64>(frame, 312, 0ull);
    store<U64>(frame, 304, 4575657221408423936ull);
    body = 0u;
    store<U16>(frame, 340, 0u);
    store<U64>(frame, 384, 4575657221408423936ull);
    store<U64>(frame, 368, 0ull);
    store<U64>(frame, 360, 4575657221408423936ull);
    store<U64>(frame, 332, 1065353216ull);
    store<U8>(frame, 328, 0u);
    store<U32>(frame, 324, 0u);
    store<U8>(frame, 320, 1u);
    store<U64>(frame, 296, 1065353216ull);
    store<U64>(frame, 288, 0ull);
    store<U64>(frame, 280, 4575657221408423936ull);
    store<U64>(frame, 272, 1065353216ull);
    store<U64>(frame, 376, 1065353216ull);
    store<U64>(frame, 352, 1065353216ull);
    store<U16>(frame, 348, 0u);
    store<U32>(frame, 344, 1092616192u);
    store<U64>(frame, 400, 0ull);
    store<U64>(frame, 392, 0ull);
    store<U16>(frame, 460, 256u);
    store<U8>(frame, 428, 0u);
    store<U32>(frame, 456, 1148846080u);
    store<U64>(frame, 408, 18446744073709551615ull);
    store<U64>(frame, 468, 0ull);
    store<U8>(frame, 464, 0u);
    store<U8>(frame, 449, 0u);
    store<U64>(frame, 440, 4607182418800017408ull);
    store<U32>(frame, 432, 0u);
    store<U8>(frame, 420, 0u);
    store<U8>(frame, 416, 0u);
    time_ms2 = clockms();
    store<U8>(frame, 508, value12);
    store<U64>(frame, 496, 18446744069414584321ull);
    store<U64>(frame, 488, 4294967296ull);
    store<F64>(frame, 480, time_ms2);
    store<F32>(frame, 504, elapsed);
    elapsedcast = F64(elapsed);
    value30 = elapsedcast * 1.1;
    value6 = load<U32>(value5, 68);
    if (value6) {
        entity = load<U32>(value5, 76);
        value8 = entity + (value6 * 240u);
        value14 = F32((elapsedcast * 1.4286));
        value16 = F32((elapsedcast * 0.8333));
        value7 = 0u;
        do {
            if (U32(load<U8>(entity, 236)) != value12) goto done53;
            value15 = load<F32>(entity, 232);
            real0 = value15;
            if (real0 < value16) goto done53;
            if (value14 < value15) goto done53;
            value6 = U32(U32(elapsed <= value15) ? U32(U32(value30 >= F64(value15)) ? 2u : 1u) : 0u);
            if (!value7) goto done54;
            if (S32(body) < S32(value6)) goto done54;
            if (body != value6) goto done53;
            if (!U32(value15 > load<F32>(value7, 232))) goto done53;
        done54:;
            value7 = entity;
            body = value6;
        done53:;
            entity = entity + 240u;
            word0 = entity;
        } while (word0 != value8);
        if (value7) goto done9;
    }
    elapsed = F32(value30);
    store<F32>(frame, 504, elapsed);
    real0 = load<F32>(value5, 92);
    real0 = (real0 - load<F32>(value5, 84)) * elapsed;
    value15 = __builtin_ceilf(real0);
    real0 = value15;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done55;
    }
    word0 = 2147483648u;
done55:;
    body = word0;
    entity = U32(U32(S32(body) > 1) ? word0 : 1u);
    body = frame + 272u;
    word0 = body;
    real1 = load<F32>(value5, 88);
    real1 = (real1 - load<F32>(value5, 80)) * elapsed;
    elapsed = __builtin_ceilf(real1);
    real1 = elapsed;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(elapsed);
        goto done57;
    }
    word1 = 2147483648u;
done57:;
    newcanvas(word0, U32(U32(S32(word1) > 1) ? word1 : 1u), entity);
    resetcanvas(body);
    store<U8>(frame, 464, U32(load<U8>(frame, 508)));
    savecanvas(load<U32>(frame, 500));
    value6 = copymemory(((frame + 80u) | 4u), body, 184u);
    elapsed = load<F32>(frame, 292);
    value15 = load<F32>(frame, 276);
    value16 = value15 * 0.0f;
    value19 = load<F32>(frame, 284);
    value14 = value19 * 0.0f;
    value21 = elapsed + (value16 + value14);
    value18 = elapsed * 0.0f;
    elapsed = load<F32>(frame, 504);
    value14 = value18 + ((value15 * elapsed) + value14);
    value15 = -load<F32>(value5, 80);
    value16 = value18 + (value16 + (elapsed * value19));
    value20 = load<F32>(value5, 84);
    value19 = value21 + ((value14 * value15) - (value16 * value20));
    store<F32>(frame, 292, value19);
    store<U8>(frame, 320, 1u);
    value18 = load<F32>(frame, 288);
    value17 = load<F32>(frame, 272);
    value22 = value17 * 0.0f;
    value23 = load<F32>(frame, 280);
    value24 = value23 * 0.0f;
    value25 = value18 + (value22 + value24);
    value26 = value18 * 0.0f;
    value18 = value26 + ((value17 * elapsed) + value24);
    real3 = value20;
    value20 = value26 + (value22 + (elapsed * value23));
    value17 = value25 + ((value18 * value15) - (real3 * value20));
    store<F32>(frame, 288, value17);
    value21 = value21 * 0.0f;
    elapsed = value21 + ((value14 * 0.0f) + value16);
    store<F32>(frame, 284, elapsed);
    value22 = value25 * 0.0f;
    value15 = value22 + ((value18 * 0.0f) + value20);
    store<F32>(frame, 280, value15);
    value14 = value21 + (value14 + (value16 * 0.0f));
    store<F32>(frame, 276, value14);
    value16 = value22 + (value18 + (value20 * 0.0f));
    store<F32>(frame, 272, value16);
    store<U32>(frame, 524, body);
    if (load<U8>(value5, 64)) {
        value18 = load<F32>(value5, 52);
        value20 = load<F32>(value5, 48);
        store<U8>(frame, 320, 1u);
        value21 = value19 * 0.0f;
        store<F32>(frame, 284, (value21 + ((value14 * 0.0f) + elapsed)));
        value22 = value17 * 0.0f;
        store<F32>(frame, 280, (value22 + ((value16 * 0.0f) + value15)));
        store<F32>(frame, 276, (value21 + (value14 + (elapsed * 0.0f))));
        store<F32>(frame, 272, (value22 + (value16 + (value15 * 0.0f))));
        real2 = value14;
        value14 = -value20;
        store<F32>(frame, 292, (value19 + ((real2 * value14) - (elapsed * value18))));
        store<F32>(frame, 288, (value17 + ((value16 * value14) - (value15 * value18))));
    }
    body = load<U32>(value5, 36);
    if (body) {
        entity = load<U32>(value5, 44);
        body = entity + (body << 2);
        value31 = load<U64>(4556216u, 0);
        do {
            value7 = load<U32>(entity, 0);
            store<U32>(frame, 516, (frame + 524u));
            store<U32>(frame, 512, value5);
            value7 = load<U32>(value5, 8) + (value7 * 924u);
            value8 = load<U8>(value7, 920);
            if (value8 == 255u) goto done12;
            store<U32>(frame, 528, (frame + 512u));
            store<U64>(frame, 536, value31);
            word0 = frame + 528u;
            word1 = value7;
            word2 = load<U32>(((frame + 536u) + (value8 << 2)), 0u);
            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
            entity = entity + 4u;
            word0 = entity;
        } while (word0 != body);
    }
    body = frame + 272u;
    word0 = copymemory(body, value6, 178u);
    beginpath(load<U32>(frame, 500));
    restorecanvas(load<U32>(frame, 500));
    browserhooks532(value11, body);
    word0 = load<U32>(value5, 76);
    value7 = (word0 + (load<U32>(value5, 68) * 240u)) - 240u;
    value6 = load<U32>(frame, 500);
    if (value6 == 4294967295u) goto done9;
    body = load<U32>(frame, 472);
    if (body) {
        store<U32>(body, 196, load<U32>(frame, 468));
        goto done11;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 272u)) goto done11;
    entity = load<U32>(frame, 468);
    store<U32>(clientmem::activehead, 0, entity);
    goto done10;
branch13:;
    browserhooks436(380314u, 0u);
    __builtin_trap();
done12:;
    browserhooks413();
    __builtin_trap();
done11:;
    entity = load<U32>(frame, 468);
done10:;
    if (entity) {
        store<U32>(entity, 200, body);
    }
    store<U64>(frame, 468, 0ull);
    releasecanvasid(value6);
    store<U32>(frame, 500, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done9:;
    if (load<U32>(frame, 468)) goto done7;
    if (load<U32>(frame, 472)) goto done7;
    if (load<U32>(clientmem::activehead, 0) == (frame + 272u)) goto done7;
    elapsed = load<F32>(value5, 80);
    value18 = load<F32>(value5, 88);
    value14 = load<F32>(value7, 232);
    value15 = load<F32>(value5, 84);
    value20 = load<F32>(value5, 92);
    canvasview{canvas}.setdirty(1u);
    value16 = canvasview{canvas}.translatey();
    canvasb3 = canvasview{canvas}.b();
    value17 = canvasb3 * 0.0f;
    canvasd3 = canvasview{canvas}.d();
    value22 = canvasd3 * 0.0f;
    value23 = value16 + (value17 + value22);
    value24 = value16 * 0.0f;
    value16 = value24 + (canvasb3 + value22);
    value17 = value24 + (value17 + canvasd3);
    value21 = value17 * 0.0f;
    canvasview{canvas}.settranslatey((value23 + ((value16 * 0.0f) + value21)));
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value24 = canvasa * 0.0f;
    canvasc2 = canvasview{canvas}.c();
    value26 = canvasc2 * 0.0f;
    value27 = canvastranslatex + (value24 + value26);
    value28 = canvastranslatex * 0.0f;
    value19 = value28 + (canvasa + value26);
    value22 = value28 + (value24 + canvasc2);
    value24 = value22 * 0.0f;
    canvasview{canvas}.settranslatex((value27 + ((value19 * 0.0f) + value24)));
    value23 = value23 * 0.0f;
    canvasview{canvas}.setd((value23 + ((value16 * -0.0f) + value17)));
    value17 = value27 * 0.0f;
    canvasview{canvas}.setc((value17 + ((value19 * -0.0f) + value22)));
    canvasview{canvas}.setb((value23 + (value16 + value21)));
    canvasview{canvas}.seta((value17 + (value19 + value24)));
    entity = canvasview{canvas}.composite();
    if (entity) {
        canvasview{canvas}.setcomposite(0u);
        setcomposite(canvasview{canvas}.id(), 0u);
    }
    value16 = value20 - value15;
    value19 = value14 * value16;
    value18 = value18 - elapsed;
    value14 = value18 * value14;
    if (canvasview{canvas}.tintalpha()) {
        store<U64>(frame, 312, 0ull);
        store<U64>(frame, 304, 4575657221408423936ull);
        body = 0u;
        store<U16>(frame, 340, 0u);
        store<U64>(frame, 384, 4575657221408423936ull);
        store<U64>(frame, 368, 0ull);
        store<U64>(frame, 360, 4575657221408423936ull);
        store<U64>(frame, 332, 1065353216ull);
        store<U8>(frame, 328, 0u);
        store<U32>(frame, 324, 0u);
        store<U8>(frame, 320, 1u);
        store<U64>(frame, 296, 1065353216ull);
        store<U64>(frame, 288, 0ull);
        store<U64>(frame, 280, 4575657221408423936ull);
        store<U64>(frame, 272, 1065353216ull);
        store<U64>(frame, 376, 1065353216ull);
        store<U64>(frame, 352, 1065353216ull);
        store<U16>(frame, 348, 0u);
        store<U32>(frame, 344, 1092616192u);
        store<U64>(frame, 400, 0ull);
        store<U64>(frame, 392, 0ull);
        store<U16>(frame, 460, 256u);
        store<U8>(frame, 428, 0u);
        store<U32>(frame, 456, 3212836864u);
        store<U64>(frame, 408, 18446744073709551615ull);
        store<U64>(frame, 468, 0ull);
        store<U8>(frame, 464, 0u);
        store<U8>(frame, 449, 0u);
        store<U64>(frame, 440, 4607182418800017408ull);
        store<U32>(frame, 432, 0u);
        store<U8>(frame, 420, 0u);
        store<U8>(frame, 416, 0u);
        time_ms3 = clockms();
        store<U64>(frame, 496, 18446744069414584321ull);
        store<U64>(frame, 488, 4294967296ull);
        store<F64>(frame, 480, time_ms3);
        value6 = 0u;
        if (load<U32>(value7, 228) != 4294967295u) {
            value6 = load<U32>(value7, 224);
            body = load<U32>(value7, 220);
        }
        value8 = frame + 272u;
        newcanvas(value8, U32(U32(S32(body) > 1) ? body : 1u), U32(U32(S32(value6) > 1) ? value6 : 1u));
        resetcanvas(value8);
        if (load<U32>(value7, 228) != 4294967295u) {
            applytransform((frame + 272u));
            word0 = load<U32>(frame, 500);
            drawcanvasorigin(word0, load<U32>(value7, 228));
            store<F64>(value7, 208, clockms());
        }
        if (U32(load<U8>(frame, 449)) != 2u) {
            store<U8>(frame, 449, 2u);
            setcomposite(load<U32>(frame, 500), 2u);
        }
        word0 = frame;
        value7 = canvasview{canvas}.tintalpha();
        value29 = F64(value7) / 255.0;
        if (value29 != 1.0) {
            value29 = value29 * load<F64>(frame, 440);
            minimum = __builtin_wasm_min_f64(value29, 1.0);
            value29 = U32(value29 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 440, value29);
            setopacity(load<U32>(frame, 500), F32(value29));
            word1 = canvasview{canvas}.tintalpha();
            goto done73;
        }
        word1 = value7;
    done73:;
        value7 = word1 & 255u;
        if (value7) {
            value20 = F32((255.0 / F64(value7)));
            value17 = value20 * F32(U32(canvasview{canvas}.tintgreen()));
            value17 = U32(value17 < 255.0f) ? value17 : 255.0f;
            if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value17);
                goto done75;
            }
            word1 = 0u;
        done75:;
            word1 = word1 << 8;
            value17 = value20 * F32(U32(canvasview{canvas}.tintblue()));
            value17 = U32(value17 < 255.0f) ? value17 : 255.0f;
            if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value17);
                goto done77;
            }
            word2 = 0u;
        done77:;
            value7 = word1 | (word2 << 16);
            value20 = value20 * F32(U32(canvasview{canvas}.tintred()));
            value20 = U32(value20 < 255.0f) ? value20 : 255.0f;
            if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value20);
                goto done79;
            }
            word1 = 0u;
        done79:;
            word1 = word1 | value7;
            goto done74;
        }
        word1 = 0u;
    done74:;
        value7 = word1;
        value8 = word1 >> 16;
        store<U8>(word0, 14, value8);
        store<U16>(frame, 80, value7);
        store<U16>(frame, 12, value7);
        store<U8>(frame, 82, value8);
        value7 = frame + 272u;
        setfillcolor(value7, (frame + 12u));
        applytransform(value7);
        fillrect(load<U32>(frame, 500), 0.0f, 0.0f, F32(S32(body)), F32(S32(value6)));
        if (load<U32>(frame, 500) == 4294967295u) goto done66;
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        drawcanvasregion(canvasid, load<U32>(frame, 500), 0.0f, 0.0f, value14, value19, elapsed, value15, value18, value16);
        store<F64>(frame, 480, clockms());
        value7 = load<U32>(frame, 500);
        if (value7 == 4294967295u) goto done66;
        value6 = load<U32>(frame, 472);
        if (value6) {
            store<U32>(value6, 196, load<U32>(frame, 468));
            goto done68;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 272u)) goto done68;
        body = load<U32>(frame, 468);
        store<U32>(clientmem::activehead, 0, body);
        goto done67;
    }
    if (load<U32>(value7, 228) == 4294967295u) goto done65;
    applytransform(canvas);
    canvasid2 = canvasview{canvas}.id();
    drawcanvasregion(canvasid2, load<U32>(value7, 228), 0.0f, 0.0f, value14, value19, elapsed, value15, value18, value16);
    store<F64>(value7, 208, clockms());
    goto done65;
done68:;
    body = load<U32>(frame, 468);
done67:;
    if (body) {
        store<U32>(body, 200, value6);
    }
    store<U64>(frame, 468, 0ull);
    releasecanvasid(value7);
    store<U32>(frame, 500, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done66:;
    if (load<U32>(frame, 468)) goto done7;
    if (load<U32>(frame, 472)) goto done7;
    if (load<U32>(clientmem::activehead, 0) == (frame + 272u)) goto done7;
done65:;
    if (U32(canvasview{canvas}.composite()) == entity) goto done8;
    canvasview{canvas}.setcomposite(entity);
    setcomposite(canvasview{canvas}.id(), entity);
done8:;
    canvasview{canvas}.settintbits(value13);
    canvasview{canvas}.setmatrixab(load<U64>(frame, 56));
    canvasview{canvas}.setmatrixcd((load<U64>((frame + 64u), 0u)));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 72));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 544);
    return;
done7:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

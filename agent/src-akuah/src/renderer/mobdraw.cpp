#include "renderer/moblayers.hpp"
#include "renderer/moboverlay.hpp"

// 繪製怪物時保留畫布快照與各層狀態。
// 原函式 1261
void drawmobicon(U32 icon, U32 canvas, F64 elapsed, U32 direct) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, word0, word1, word2;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 word3;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvastranslatex2;
    F32 canvasa2;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasa3;
    F32 canvastranslatey2;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 canvasd;
    F32 canvasc;
    F32 canvasd2;
    F32 canvasd3;
    F32 canvasd4;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, real0, real1;
    F32 canvasc2;
    F32 real2;
    F64 value35 = 0, value36 = 0, decimal0;
    F64 time_ms;
    F64 time_ms2;
    F64 time_ms3;
    F64 time_ms4;
    U64 value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0, value44 = 0;
    U64 value45 = 0, value46 = 0, value47 = 0;
    frame = clientmem::pushframe(880);
    savecanvas(canvasview{canvas}.id());
    value18 = copymemory((frame + 240u) | 4u, canvas, 184);
    if (canvasview{canvas}.linejoin() != 1) {
        canvasview{canvas}.setlinejoin(1);
        setlinejoin(canvasview{canvas}.id(), 1);
    }
    renderer::savetransform(frame + 96, canvas);
    // 由 60 單位的圖示空間換算，平移量維持原值。
    {
        const F32 diameter = load<F32>(icon, 0);
        canvasview{canvas}.setdirty(1);
        const F32 ty = canvasview{canvas}.translatey();
        value22 = canvasview{canvas}.b(); value24 = canvasview{canvas}.d();
        const F32 b0 = value22 * 0.0f;
        value26 = value24 * 0.0f;
        canvasview{canvas}.settranslatey(ty + (b0 + value26));
        canvastranslatex = canvasview{canvas}.translatex();
        value25 = canvasview{canvas}.a(); value28 = canvasview{canvas}.c();
        value27 = value25 * 0.0f; value29 = value28 * 0.0f;
        canvasview{canvas}.settranslatex(canvastranslatex + (value27 + value29));
        value20 = ty * 0.0f; value19 = diameter / 60.0f;
        canvasview{canvas}.setd(value20 + (b0 + value24 * value19));
        value21 = canvastranslatex * 0.0f;
        canvasview{canvas}.setc(value21 + (value27 + value19 * value28));
        canvasview{canvas}.setb(value20 + (value22 * value19 + value26));
        canvasview{canvas}.seta(value21 + (value25 * value19 + value29));
    }
    if (!load<U8>(icon, 6)) goto done4;
    value8 = renderer::mob::preparebackdrop(frame, icon, canvas);
    if (direct) {
        renderer::mob::drawdirect<renderer::mob::layer::backdrop>(frame, canvas);
        goto done4;
    }
    value5 = value8 << 5;
    value11 = value5 + 5583312u;
    value13 = value5 + 5583324u;
    real0 = load<F32>(value13, 0) + 6.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done11;
    value5 = value8 << 5;
    real0 = (load<F32>((value5 + 5583328u), 0u)) + 6.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done11;
    real0 = (load<F32>((value5 + 5583332u), 0u)) + -66.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done11;
    value5 = value8 << 5;
    real0 = (load<F32>((value5 + 5583336u), 0u)) + -66.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done11;
    value5 = U32(load<U8>((value5 + 5583340u), 0u));
    word0 = value5;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done12;
    store<U32>(frame, 80, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 80u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done12;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done12:;
    if (!(word0 == (word1 & 1u))) {
    done11:;
        store<U32>(value13, 0, 3233808384u);
        value5 = value8 << 5;
        store<U32>((value5 + 5583336u), 0u, 1115947008u);
        store<U64>((value5 + 5583328u), 0u, 4792955906662858752ull);
        word0 = value5 + 5583340u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done14;
        store<U32>(frame, 64, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 64u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done14;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done14:;
        store<U8>(word0, 0, (word1 & 1u));
        value6 = load<U32>(value11, 0);
        if (value6) {
            value5 = load<U32>(value11, 8);
            value9 = value5 + (value6 * 240u);
            do {
                value7 = load<U32>(value5, 228);
                word0 = value7;
                if (word0 != 4294967295u) {
                    value6 = load<U32>(value5, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value5, 196));
                        goto done19;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done19;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done19:;
                    value10 = load<U32>(value5, 196);
                    if (value10) {
                        store<U32>(value10, 200, value6);
                    }
                    store<U64>(value5, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value5, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value5, 196)) goto done3;
                if (load<U32>(value5, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value5) goto done3;
                value5 = value5 + 240u;
                word0 = value5;
            } while (word0 != value9);
        }
        store<U32>(value11, 0, 0u);
    }
    if (!canvasview{canvas}.hasparent()) {
        value19 = canvasview{canvas}.d();
        value20 = canvasview{canvas}.c();
        value22 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done22;
    }
    value22 = load<F32>(canvas, 100) * 0.0f;
    value21 = load<F32>(canvas, 84);
    value20 = canvasview{canvas}.c();
    value24 = load<F32>(canvas, 92);
    canvasd = canvasview{canvas}.d();
    value19 = value22 + ((value21 * value20) + (value24 * canvasd));
    value23 = load<F32>(canvas, 96) * 0.0f;
    value25 = load<F32>(canvas, 80);
    value27 = load<F32>(canvas, 88);
    value20 = value23 + ((value25 * value20) + (value27 * canvasd));
    real1 = value21;
    canvasa = canvasview{canvas}.a();
    real2 = value24;
    value24 = canvasview{canvas}.b();
    value22 = value22 + ((real1 * canvasa) + (real2 * value24));
    real0 = value23 + ((value25 * canvasa) + (value27 * value24));
done22:;
    value21 = real0;
    value5 = value8 << 5;
    value15 = value5 + 5583332u;
    real0 = load<F32>(value15, 0);
    real0 = real0 - load<F32>(value13, 0);
    value20 = __builtin_fabsf(value20);
    value22 = __builtin_fabsf(value22);
    value20 = U32(value20 > value22) ? value20 : value22;
    value19 = __builtin_fabsf(value19);
    value22 = __builtin_fabsf(value21);
    value19 = U32(value19 > value22) ? value19 : value22;
    value19 = U32(value19 < value20) ? value20 : value19;
    real1 = value19;
    if ((real0 * real1) < 0.5f) goto done4;
    value16 = value5 + 5583336u;
    real1 = load<F32>(value16, 0);
    value14 = value5 + 5583328u;
    if ((value19 * (real1 - load<F32>(value14, 0))) < 0.5f) goto done4;
    value10 = U32(canvasview{canvas}.grayscale());
    value7 = load<U32>(value11, 8);
    value12 = load<U32>(value11, 0);
    value8 = value7 + (value12 * 240u);
    value5 = value7;
    if (!value12) goto done25;
    do {
        if (load<U32>(value5, 228) == 4294967295u) goto done25;
        value5 = value5 + 240u;
        word0 = value5;
    } while (word0 != value8);
    value6 = value8;
    goto done24;
done25:;
    if (value5 == value8) {
        value6 = value5;
        goto done24;
    }
    value9 = value5 + 240u;
    if (value8 == value9) {
        value6 = value5;
        goto done24;
    }
    value6 = value5;
    do {
        if (load<U32>(value5, 468) != 4294967295u) {
            if (value6 != value9) {
                value12 = load<U32>(value6, 228);
                if (value12 != 4294967295u) {
                    value7 = load<U32>(value6, 200);
                    if (value7) {
                        store<U32>(value7, 196, load<U32>(value6, 196));
                        goto done33;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value6) goto done33;
                    store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
                done33:;
                    value17 = load<U32>(value6, 196);
                    if (value17) {
                        store<U32>(value17, 200, value7);
                    }
                    store<U64>(value6, 196, 0ull);
                    releasecanvasid(value12);
                    store<U32>(value6, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value6, 196)) goto done3;
                if (load<U32>(value6, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value6) goto done3;
                movecanvas(value6, value9);
            }
            store<U8>(value6, 236, U32(load<U8>(value5, 476)));
            store<U32>(value6, 232, load<U32>(value5, 472));
            value6 = value6 + 240u;
        }
        value5 = value9;
        value9 = value5 + 240u;
        word0 = value9;
    } while (word0 != value8);
    value12 = load<U32>(value11, 0);
    value7 = load<U32>(value11, 8);
done24:;
    value8 = value7 + (value12 * 240u);
    word1 = value8;
    if (value6 != word1) {
        value5 = value6;
        do {
            value12 = load<U32>(value5, 228);
            if (value12 != 4294967295u) {
                value9 = load<U32>(value5, 200);
                if (value9) {
                    store<U32>(value9, 196, load<U32>(value5, 196));
                    goto done39;
                }
                if (load<U32>(clientmem::activehead, 0) != value5) goto done39;
                store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
            done39:;
                value17 = load<U32>(value5, 196);
                if (value17) {
                    store<U32>(value17, 200, value9);
                }
                store<U64>(value5, 196, 0ull);
                releasecanvasid(value12);
                store<U32>(value5, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value5, 196)) goto done3;
            if (load<U32>(value5, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value5) goto done3;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value8);
    }
    store<U32>(value11, 0, (sdiv<S32>((value6 - value7), 240u)));
    store<U64>(frame, 664, 0ull);
    store<U64>(frame, 656, 4575657221408423936ull);
    value8 = 0u;
    store<U16>(frame, 692, 0u);
    store<U64>(frame, 736, 4575657221408423936ull);
    store<U64>(frame, 720, 0ull);
    store<U64>(frame, 712, 4575657221408423936ull);
    store<U64>(frame, 684, 1065353216ull);
    store<U8>(frame, 680, 0u);
    store<U32>(frame, 676, 0u);
    store<U8>(frame, 672, 1u);
    store<U64>(frame, 648, 1065353216ull);
    store<U64>(frame, 640, 0ull);
    store<U64>(frame, 632, 4575657221408423936ull);
    store<U64>(frame, 624, 1065353216ull);
    store<U64>(frame, 728, 1065353216ull);
    store<U64>(frame, 704, 1065353216ull);
    store<U16>(frame, 700, 0u);
    store<U32>(frame, 696, 1092616192u);
    store<U64>(frame, 752, 0ull);
    store<U64>(frame, 744, 0ull);
    store<U16>(frame, 812, 256u);
    store<U8>(frame, 780, 0u);
    store<U32>(frame, 808, 1148846080u);
    store<U64>(frame, 760, 18446744073709551615ull);
    store<U64>(frame, 820, 0ull);
    store<U8>(frame, 816, 0u);
    store<U8>(frame, 801, 0u);
    store<U64>(frame, 792, 4607182418800017408ull);
    store<U32>(frame, 784, 0u);
    store<U8>(frame, 772, 0u);
    store<U8>(frame, 768, 0u);
    time_ms = clockms();
    store<U8>(frame, 860, value10);
    store<U64>(frame, 848, 18446744069414584321ull);
    store<U64>(frame, 840, 4294967296ull);
    store<F64>(frame, 832, time_ms);
    store<F32>(frame, 856, value19);
    value35 = F64(value19);
    value36 = value35 * 1.1;
    value6 = load<U32>(value11, 0);
    if (value6) {
        value5 = load<U32>(value11, 8);
        value9 = value5 + (value6 * 240u);
        value22 = F32((value35 * 1.4286));
        value21 = F32((value35 * 0.8333));
        value7 = 0u;
        do {
            if (U32(load<U8>(value5, 236)) != value10) goto done45;
            value20 = load<F32>(value5, 232);
            real0 = value20;
            if (real0 < value21) goto done45;
            if (value20 > value22) goto done45;
            value6 = U32(U32(value19 <= value20) ? U32(U32(value36 >= F64(value20)) ? 2u : 1u) : 0u);
            if (!value7) goto done46;
            if (S32(value6) > S32(value8)) goto done46;
            if (value6 != value8) goto done45;
            if (!U32(value20 > load<F32>(value7, 232))) goto done45;
        done46:;
            value7 = value5;
            value8 = value6;
        done45:;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value9);
        if (value7) goto done42;
    }
    value7 = renderer::mob::fillcache<renderer::mob::layer::backdrop>(frame, value11, value13, value14, value15, value16, value36);
    value9 = load<U32>(frame, 852);
    if (value9 == 4294967295u) goto done42;
    value6 = load<U32>(frame, 824);
    if (value6) {
        store<U32>(value6, 196, load<U32>(frame, 820));
        goto done52;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 624u)) goto done52;
    value5 = load<U32>(frame, 820);
    store<U32>(clientmem::activehead, 0, value5);
    goto done51;
done52:;
    value5 = load<U32>(frame, 820);
done51:;
    if (value5) {
        store<U32>(value5, 200, value6);
    }
    store<U64>(frame, 820, 0ull);
    releasecanvasid(value9);
    store<U32>(frame, 852, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done42:;
    if (renderer::mob::scratchlinked(frame)) goto done3;
    value19 = load<F32>(value13, 0);
    value26 = load<F32>(value15, 0);
    value22 = load<F32>(value7, 232);
    value20 = load<F32>(value14, 0);
    value24 = load<F32>(value16, 0);
    canvasview{canvas}.savetransform(frame, 432);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex2 = canvasview{canvas}.translatex();
    canvasa2 = canvasview{canvas}.a();
    value25 = canvasa2 * 0.0f;
    canvasc = canvasview{canvas}.c();
    value28 = canvasc * 0.0f;
    value29 = canvastranslatex2 + (value25 + value28);
    value30 = value29 * 0.0f;
    value31 = canvastranslatex2 * 0.0f;
    value21 = value31 + (canvasa2 + value28);
    value23 = value31 + (value25 + canvasc);
    value25 = value23 * 0.0f;
    canvasview{canvas}.seta((value30 + (value21 + value25)));
    canvasview{canvas}.setc((value30 + ((value21 * -0.0f) + value23)));
    canvasview{canvas}.settranslatex((value29 + ((value21 * 0.0f) + value25)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value25 = canvasb * 0.0f;
    canvasd2 = canvasview{canvas}.d();
    value28 = canvasd2 * 0.0f;
    value29 = canvastranslatey + (value25 + value28);
    value30 = value29 * 0.0f;
    value31 = canvastranslatey * 0.0f;
    value21 = value31 + (canvasb + value28);
    value23 = value31 + (value25 + canvasd2);
    value25 = value23 * 0.0f;
    canvasview{canvas}.setb((value30 + (value21 + value25)));
    canvasview{canvas}.setd((value30 + ((value21 * -0.0f) + value23)));
    canvasview{canvas}.settranslatey((value29 + ((value21 * 0.0f) + value25)));
    value5 = canvasview{canvas}.composite();
    if (value5) {
        canvasview{canvas}.setcomposite(0u);
        setcomposite(canvasview{canvas}.id(), 0u);
    }
    value21 = value24 - value20;
    value24 = value22 * value21;
    value26 = value26 - value19;
    value22 = value26 * value22;
    if (canvasview{canvas}.tintalpha()) {
        store<U64>(frame, 664, 0ull);
        store<U64>(frame, 656, 4575657221408423936ull);
        value6 = 0u;
        store<U16>(frame, 692, 0u);
        store<U64>(frame, 736, 4575657221408423936ull);
        store<U64>(frame, 720, 0ull);
        store<U64>(frame, 712, 4575657221408423936ull);
        store<U64>(frame, 684, 1065353216ull);
        store<U8>(frame, 680, 0u);
        store<U32>(frame, 676, 0u);
        store<U8>(frame, 672, 1u);
        store<U64>(frame, 648, 1065353216ull);
        store<U64>(frame, 640, 0ull);
        store<U64>(frame, 632, 4575657221408423936ull);
        store<U64>(frame, 624, 1065353216ull);
        store<U64>(frame, 728, 1065353216ull);
        store<U64>(frame, 704, 1065353216ull);
        store<U16>(frame, 700, 0u);
        store<U32>(frame, 696, 1092616192u);
        store<U64>(frame, 752, 0ull);
        store<U64>(frame, 744, 0ull);
        store<U16>(frame, 812, 256u);
        store<U8>(frame, 780, 0u);
        store<U32>(frame, 808, 3212836864u);
        store<U64>(frame, 760, 18446744073709551615ull);
        store<U64>(frame, 820, 0ull);
        store<U8>(frame, 816, 0u);
        store<U8>(frame, 801, 0u);
        store<U64>(frame, 792, 4607182418800017408ull);
        store<U32>(frame, 784, 0u);
        store<U8>(frame, 772, 0u);
        store<U8>(frame, 768, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 848, 18446744069414584321ull);
        store<U64>(frame, 840, 4294967296ull);
        store<F64>(frame, 832, time_ms2);
        value9 = 0u;
        if (load<U32>(value7, 228) != 4294967295u) {
            value9 = load<U32>(value7, 224);
            value6 = load<U32>(value7, 220);
        }
        renderer::mob::tintcachedlayer<renderer::mob::layer::backdrop>(frame, canvas, value7, value6, value9);
        if (load<U32>(frame, 852) == 4294967295u) goto done57;
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        drawcanvasregion(canvasid, load<U32>(frame, 852), 0.0f, 0.0f, value22, value24, value19, value20, value26, value21);
        store<F64>(frame, 832, clockms());
        value7 = load<U32>(frame, 852);
        word0 = value7;
        if (word0 == 4294967295u) goto done57;
        value9 = load<U32>(frame, 824);
        if (value9) {
            store<U32>(value9, 196, load<U32>(frame, 820));
            goto done59;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 624u)) goto done59;
        value6 = load<U32>(frame, 820);
        store<U32>(clientmem::activehead, 0, value6);
        goto done58;
    }
    if (load<U32>(value7, 228) == 4294967295u) goto done56;
    applytransform(canvas);
    canvasid2 = canvasview{canvas}.id();
    drawcanvasregion(canvasid2, load<U32>(value7, 228), 0.0f, 0.0f, value22, value24, value19, value20, value26, value21);
    store<F64>(value7, 208, clockms());
    goto done56;
done59:;
    value6 = load<U32>(frame, 820);
done58:;
    if (value6) {
        store<U32>(value6, 200, value9);
    }
    store<U64>(frame, 820, 0ull);
    releasecanvasid(value7);
    store<U32>(frame, 852, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done57:;
    if (renderer::mob::scratchlinked(frame)) goto done3;
done56:;
    if (value5 != U32(canvasview{canvas}.composite())) {
        canvasview{canvas}.setcomposite(value5);
        setcomposite(canvasview{canvas}.id(), value5);
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 432));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 448));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 440));
    canvasview{canvas}.setdirty(1u);
done4:;
    value6 = renderer::mob::preparebody(frame, icon);
    if (value6 == renderer::invalid) goto done75;
    if (direct) {
        renderer::mob::drawdirect<renderer::mob::layer::body>(frame, canvas);
        goto done75;
    }
    direct = value6 & 255u;
    value5 = direct << 5;
    value10 = value5 + 5583712u;
    value11 = value5 + 5583724u;
    real0 = load<F32>(value11, 0);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done79;
    value5 = direct << 5;
    real0 = load<F32>((value5 + 5583728u), 0u);
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done79;
    real0 = (load<F32>((value5 + 5583732u), 0u)) + -60.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done79;
    value5 = direct << 5;
    real0 = (load<F32>((value5 + 5583736u), 0u)) + -60.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done79;
    value5 = U32(load<U8>((value5 + 5583740u), 0u));
    word0 = value5;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done80;
    store<U32>(frame, 48, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 48u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done80;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done80:;
    if (!(word0 == (word1 & 1u))) {
    done79:;
        store<U32>(value11, 0, 0u);
        value5 = direct << 5;
        store<U32>((value5 + 5583736u), 0u, 1114636288u);
        store<U64>((value5 + 5583728u), 0u, 4787326403894837248ull);
        word0 = value5 + 5583740u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done82;
        store<U32>(frame, 32, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 32u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done82;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done82:;
        store<U8>(word0, 0, (word1 & 1u));
        value6 = load<U32>(value10, 0);
        if (value6) {
            value5 = load<U32>(value10, 8);
            value9 = value5 + (value6 * 240u);
            do {
                value7 = load<U32>(value5, 228);
                word0 = value7;
                if (word0 != 4294967295u) {
                    value6 = load<U32>(value5, 200);
                    if (value6) {
                        store<U32>(value6, 196, load<U32>(value5, 196));
                        goto done87;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done87;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done87:;
                    value8 = load<U32>(value5, 196);
                    if (value8) {
                        store<U32>(value8, 200, value6);
                    }
                    store<U64>(value5, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(value5, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value5, 196)) goto done3;
                if (load<U32>(value5, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value5) goto done3;
                value5 = value5 + 240u;
                word0 = value5;
            } while (word0 != value9);
        }
        store<U32>(value10, 0, 0u);
    }
    if (!canvasview{canvas}.hasparent()) {
        value22 = canvasview{canvas}.d();
        value19 = canvasview{canvas}.c();
        value20 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done90;
    }
    value20 = load<F32>(canvas, 100) * 0.0f;
    value21 = load<F32>(canvas, 84);
    value19 = canvasview{canvas}.c();
    value24 = load<F32>(canvas, 92);
    canvasd3 = canvasview{canvas}.d();
    value22 = value20 + ((value21 * value19) + (value24 * canvasd3));
    value23 = load<F32>(canvas, 96) * 0.0f;
    value25 = load<F32>(canvas, 80);
    value27 = load<F32>(canvas, 88);
    value19 = value23 + ((value25 * value19) + (value27 * canvasd3));
    real1 = value21;
    canvasa3 = canvasview{canvas}.a();
    real2 = value24;
    value24 = canvasview{canvas}.b();
    value20 = value20 + ((real1 * canvasa3) + (real2 * value24));
    real0 = value23 + ((value25 * canvasa3) + (value27 * value24));
done90:;
    value21 = real0;
    direct = direct << 5;
    value14 = direct + 5583732u;
    real0 = load<F32>(value14, 0);
    real0 = real0 - load<F32>(value11, 0);
    value19 = __builtin_fabsf(value19);
    value20 = __builtin_fabsf(value20);
    value19 = U32(value19 > value20) ? value19 : value20;
    value20 = __builtin_fabsf(value22);
    value22 = __builtin_fabsf(value21);
    value20 = U32(value20 > value22) ? value20 : value22;
    value19 = U32(value19 > value20) ? value19 : value20;
    real1 = value19;
    if ((real0 * real1) < 0.5f) goto done75;
    value15 = direct + 5583736u;
    real1 = load<F32>(value15, 0);
    value13 = direct + 5583728u;
    if ((value19 * (real1 - load<F32>(value13, 0))) < 0.5f) goto done75;
    value8 = U32(canvasview{canvas}.grayscale());
    value7 = load<U32>(value10, 8);
    value12 = load<U32>(value10, 0);
    direct = value7 + (value12 * 240u);
    value5 = value7;
    if (!value12) goto done93;
    do {
        if (load<U32>(value5, 228) == 4294967295u) goto done93;
        value5 = value5 + 240u;
        word0 = value5;
    } while (word0 != direct);
    value6 = direct;
    goto done92;
done93:;
    if (direct == value5) {
        value6 = value5;
        goto done92;
    }
    value9 = value5 + 240u;
    if (direct == value9) {
        value6 = value5;
        goto done92;
    }
    value6 = value5;
    do {
        if (load<U32>(value5, 468) != 4294967295u) {
            if (value6 != value9) {
                value12 = load<U32>(value6, 228);
                if (value12 != 4294967295u) {
                    value7 = load<U32>(value6, 200);
                    if (value7) {
                        store<U32>(value7, 196, load<U32>(value6, 196));
                        goto done101;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value6) goto done101;
                    store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
                done101:;
                    value16 = load<U32>(value6, 196);
                    if (value16) {
                        store<U32>(value16, 200, value7);
                    }
                    store<U64>(value6, 196, 0ull);
                    releasecanvasid(value12);
                    store<U32>(value6, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value6, 196)) goto done3;
                if (load<U32>(value6, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value6) goto done3;
                movecanvas(value6, value9);
            }
            store<U8>(value6, 236, U32(load<U8>(value5, 476)));
            store<U32>(value6, 232, load<U32>(value5, 472));
            value6 = value6 + 240u;
        }
        value5 = value9;
        value9 = value5 + 240u;
        word0 = value9;
    } while (word0 != direct);
    value12 = load<U32>(value10, 0);
    value7 = load<U32>(value10, 8);
done92:;
    value9 = value7 + (value12 * 240u);
    if (value6 != value9) {
        value5 = value6;
        do {
            value12 = load<U32>(value5, 228);
            if (value12 != 4294967295u) {
                direct = load<U32>(value5, 200);
                if (direct) {
                    store<U32>(direct, 196, load<U32>(value5, 196));
                    goto done107;
                }
                if (load<U32>(clientmem::activehead, 0) != value5) goto done107;
                store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
            done107:;
                value16 = load<U32>(value5, 196);
                if (value16) {
                    store<U32>(value16, 200, direct);
                }
                store<U64>(value5, 196, 0ull);
                releasecanvasid(value12);
                store<U32>(value5, 228, 4294967295u);
                store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            }
            if (load<U32>(value5, 196)) goto done3;
            if (load<U32>(value5, 200)) goto done3;
            if (load<U32>(clientmem::activehead, 0) == value5) goto done3;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value9);
    }
    store<U32>(value10, 0, (sdiv<S32>((value6 - value7), 240u)));
    store<U64>(frame, 664, 0ull);
    store<U64>(frame, 656, 4575657221408423936ull);
    direct = 0u;
    store<U16>(frame, 692, 0u);
    store<U64>(frame, 736, 4575657221408423936ull);
    store<U64>(frame, 720, 0ull);
    store<U64>(frame, 712, 4575657221408423936ull);
    store<U64>(frame, 684, 1065353216ull);
    store<U8>(frame, 680, 0u);
    store<U32>(frame, 676, 0u);
    store<U8>(frame, 672, 1u);
    store<U64>(frame, 648, 1065353216ull);
    store<U64>(frame, 640, 0ull);
    store<U64>(frame, 632, 4575657221408423936ull);
    store<U64>(frame, 624, 1065353216ull);
    store<U64>(frame, 728, 1065353216ull);
    store<U64>(frame, 704, 1065353216ull);
    store<U16>(frame, 700, 0u);
    store<U32>(frame, 696, 1092616192u);
    store<U64>(frame, 752, 0ull);
    store<U64>(frame, 744, 0ull);
    store<U16>(frame, 812, 256u);
    store<U8>(frame, 780, 0u);
    store<U32>(frame, 808, 1148846080u);
    store<U64>(frame, 760, 18446744073709551615ull);
    store<U64>(frame, 820, 0ull);
    store<U8>(frame, 816, 0u);
    store<U8>(frame, 801, 0u);
    store<U64>(frame, 792, 4607182418800017408ull);
    store<U32>(frame, 784, 0u);
    store<U8>(frame, 772, 0u);
    store<U8>(frame, 768, 0u);
    time_ms3 = clockms();
    store<U8>(frame, 860, value8);
    store<U64>(frame, 848, 18446744069414584321ull);
    store<U64>(frame, 840, 4294967296ull);
    store<F64>(frame, 832, time_ms3);
    store<F32>(frame, 856, value19);
    value35 = F64(value19);
    value36 = value35 * 1.1;
    value6 = load<U32>(value10, 0);
    if (value6) {
        value5 = load<U32>(value10, 8);
        value9 = value5 + (value6 * 240u);
        value22 = F32((value35 * 1.4286));
        value21 = F32((value35 * 0.8333));
        value7 = 0u;
        do {
            if (U32(load<U8>(value5, 236)) != value8) goto done113;
            value20 = load<F32>(value5, 232);
            real0 = value20;
            if (real0 < value21) goto done113;
            if (value20 > value22) goto done113;
            value6 = U32(U32(value19 <= value20) ? U32(U32(value36 >= F64(value20)) ? 2u : 1u) : 0u);
            if (!value7) goto done114;
            if (S32(direct) < S32(value6)) goto done114;
            if (direct != value6) goto done113;
            if (!U32(value20 > load<F32>(value7, 232))) goto done113;
        done114:;
            value7 = value5;
            direct = value6;
        done113:;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value9);
        if (value7) goto done110;
    }
    value7 = renderer::mob::fillcache<renderer::mob::layer::body>(frame, value10, value11, value13, value14, value15, value36);
    value6 = load<U32>(frame, 852);
    word0 = value6;
    if (word0 == 4294967295u) goto done110;
    direct = load<U32>(frame, 824);
    if (direct) {
        store<U32>(direct, 196, load<U32>(frame, 820));
        goto done120;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 624u)) goto done120;
    value5 = load<U32>(frame, 820);
    store<U32>(clientmem::activehead, 0, value5);
    goto done119;
done120:;
    value5 = load<U32>(frame, 820);
done119:;
    if (value5) {
        store<U32>(value5, 200, direct);
    }
    store<U64>(frame, 820, 0ull);
    releasecanvasid(value6);
    store<U32>(frame, 852, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done110:;
    if (renderer::mob::scratchlinked(frame)) goto done3;
    value19 = load<F32>(value11, 0);
    value26 = load<F32>(value14, 0);
    value22 = load<F32>(value7, 232);
    value20 = load<F32>(value13, 0);
    value23 = load<F32>(value15, 0);
    canvasview{canvas}.setdirty(1u);
    canvastranslatey2 = canvasview{canvas}.translatey();
    value24 = canvasview{canvas}.b();
    value25 = value24 * 0.0f;
    canvasd4 = canvasview{canvas}.d();
    value28 = canvasd4 * 0.0f;
    value29 = canvastranslatey2 + (value25 + value28);
    value30 = canvastranslatey2 * 0.0f;
    value21 = value30 + (value24 + value28);
    value25 = value30 + (value25 + canvasd4);
    value27 = value25 * 0.0f;
    canvasview{canvas}.settranslatey((value29 + ((value21 * 0.0f) + value27)));
    value24 = canvasview{canvas}.translatex();
    value28 = canvasview{canvas}.a();
    value30 = value28 * 0.0f;
    canvasc2 = canvasview{canvas}.c();
    value32 = canvasc2 * 0.0f;
    value33 = value24 + (value30 + value32);
    value34 = value24 * 0.0f;
    value24 = value34 + (value28 + value32);
    value28 = value34 + (value30 + canvasc2);
    value30 = value28 * 0.0f;
    canvasview{canvas}.settranslatex((value33 + ((value24 * 0.0f) + value30)));
    value29 = value29 * 0.0f;
    canvasview{canvas}.setd((value29 + ((value21 * -0.0f) + value25)));
    value25 = value33 * 0.0f;
    canvasview{canvas}.setc((value25 + ((value24 * -0.0f) + value28)));
    canvasview{canvas}.setb((value29 + (value21 + value27)));
    canvasview{canvas}.seta((value25 + (value24 + value30)));
    direct = canvasview{canvas}.composite();
    if (direct) {
        canvasview{canvas}.setcomposite(0u);
        setcomposite(canvasview{canvas}.id(), 0u);
    }
    value21 = value23 - value20;
    value24 = value22 * value21;
    value26 = value26 - value19;
    value22 = value26 * value22;
    if (canvasview{canvas}.tintalpha()) {
        store<U64>(frame, 664, 0ull);
        store<U64>(frame, 656, 4575657221408423936ull);
        value6 = 0u;
        store<U16>(frame, 692, 0u);
        store<U64>(frame, 736, 4575657221408423936ull);
        store<U64>(frame, 720, 0ull);
        store<U64>(frame, 712, 4575657221408423936ull);
        store<U64>(frame, 684, 1065353216ull);
        store<U8>(frame, 680, 0u);
        store<U32>(frame, 676, 0u);
        store<U8>(frame, 672, 1u);
        store<U64>(frame, 648, 1065353216ull);
        store<U64>(frame, 640, 0ull);
        store<U64>(frame, 632, 4575657221408423936ull);
        store<U64>(frame, 624, 1065353216ull);
        store<U64>(frame, 728, 1065353216ull);
        store<U64>(frame, 704, 1065353216ull);
        store<U16>(frame, 700, 0u);
        store<U32>(frame, 696, 1092616192u);
        store<U64>(frame, 752, 0ull);
        store<U64>(frame, 744, 0ull);
        store<U16>(frame, 812, 256u);
        store<U8>(frame, 780, 0u);
        store<U32>(frame, 808, 3212836864u);
        store<U64>(frame, 760, 18446744073709551615ull);
        store<U64>(frame, 820, 0ull);
        store<U8>(frame, 816, 0u);
        store<U8>(frame, 801, 0u);
        store<U64>(frame, 792, 4607182418800017408ull);
        store<U32>(frame, 784, 0u);
        store<U8>(frame, 772, 0u);
        store<U8>(frame, 768, 0u);
        time_ms4 = clockms();
        store<U64>(frame, 848, 18446744069414584321ull);
        store<U64>(frame, 840, 4294967296ull);
        store<F64>(frame, 832, time_ms4);
        value9 = 0u;
        if (load<U32>(value7, 228) != 4294967295u) {
            value9 = load<U32>(value7, 224);
            value6 = load<U32>(value7, 220);
        }
        renderer::mob::tintcachedlayer<renderer::mob::layer::body>(frame, canvas, value7, value6, value9);
        if (load<U32>(frame, 852) == 4294967295u) goto done125;
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        drawcanvasregion(canvasid3, load<U32>(frame, 852), 0.0f, 0.0f, value22, value24, value19, value20, value26, value21);
        store<F64>(frame, 832, clockms());
        value9 = load<U32>(frame, 852);
        if (value9 == 4294967295u) goto done125;
        value5 = load<U32>(frame, 824);
        if (value5) {
            store<U32>(value5, 196, load<U32>(frame, 820));
            goto done127;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 624u)) goto done127;
        value6 = load<U32>(frame, 820);
        store<U32>(clientmem::activehead, 0, value6);
        goto done126;
    }
    if (load<U32>(value7, 228) == 4294967295u) goto done124;
    applytransform(canvas);
    canvasid4 = canvasview{canvas}.id();
    drawcanvasregion(canvasid4, load<U32>(value7, 228), 0.0f, 0.0f, value22, value24, value19, value20, value26, value21);
    store<F64>(value7, 208, clockms());
    goto done124;
done127:;
    value6 = load<U32>(frame, 820);
done126:;
    if (value6) {
        store<U32>(value6, 200, value5);
    }
    store<U64>(frame, 820, 0ull);
    releasecanvasid(value9);
    store<U32>(frame, 852, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done125:;
    if (renderer::mob::scratchlinked(frame)) goto done3;
done124:;
    if (U32(canvasview{canvas}.composite()) == direct) goto done75;
    canvasview{canvas}.setcomposite(direct);
    setcomposite(canvasview{canvas}.id(), direct);
done75:;
    renderer::mob::centeroverlay(frame, icon, canvas);
    renderer::mob::drawcount(frame, icon, canvas, elapsed);
    renderer::mob::updatehighlight(icon, elapsed);
    value8 = renderer::mob::detailsource(icon);
    if (!value8) goto done146;
    value14 = mobdefinition(load<U8>(icon, 4));
    value6 = load<U8>(icon, 5);
    value7 = 0;
    renderer::mob::ensurediscovery();
    store<U8>(frame, 224, 0u);
    store<U64>(frame, 216, 11038065950720ull);
    store<U64>(frame, 208, 4607182418800017408ull);
    value5 = U32(clientstate::discoveryactive::get());
    word0 = load<U32>(value8, 0);
    direct = load<U32>(word0, 0);
    if (value6 > 6u) goto done151;
    if (!load<U8>(direct, 4)) goto done151;
    if (!U32(load<U8>((value5 ? 5650728u : 0u), 10536u))) goto done151;
    word0 = load<U32>(direct, 1388);
    decimal0 = load<F64>(word0, 536);
    if (decimal0 >= ((load<F64>((value5 ? 5650728u : 0u), 10528u)) + 3600.0)) goto done151;
    word3 = load<U32>((value5 ? 5650728u : 0u), 10552u);
    word3 = urem(word3, 7u);
    value7 = word3 ? 1u : 2u;
    store<U32>(frame, 216, value7);
done151:;
    if (!load<U8>(direct, 3)) goto done153;
    value13 = 1u;
    word0 = load<U32>(direct, 1388);
    if (!(U32(load<U8>(word0, 492)) & 1u)) goto done153;
    store<U8>(frame, 224, 1u);
    value9 = 10u;
    goto done152;
done153:;
    value9 = value5 ? 5650824u : 96u;
    value6 = 1u;
    do {
        direct = (value6 * 40u) + value9;
        value39 = value39 + U64(load<U32>(direct, 36));
        value40 = value40 + U64(load<U32>(direct, 32));
        value41 = value41 + U64(load<U32>(direct, 28));
        value42 = value42 + U64(load<U32>(direct, 24));
        value43 = value43 + U64(load<U32>(direct, 20));
        value44 = value44 + U64(load<U32>(direct, 16));
        value45 = value45 + U64(load<U32>(direct, 12));
        value46 = value46 + U64(load<U32>(direct, 8));
        value47 = value47 + U64(load<U32>(direct, 4));
        ++value6;
        word0 = value6;
    } while (word0 != 119u);
    value9 = 10u;
    value13 = 0u;
    if (value39 > 3ull) goto done152;
    value39 = 3ull - value39;
    if (value39 < value40) goto done152;
    value39 = value39 - value40;
    if ((value39 & 4294967295ull) < value41) goto done152;
    word0 = frame;
    word1 = 6u;
    value39 = value39 - value41;
    if ((value39 & 4294967295ull) < value42) goto done155;
    word1 = 5u;
    value39 = value39 - value42;
    if ((value39 & 4294967295ull) < value43) goto done155;
    word1 = 4u;
    value39 = value39 - value43;
    if ((value39 & 4294967295ull) < value44) goto done155;
    word1 = 3u;
    value39 = value39 - value44;
    if ((value39 & 4294967295ull) < value45) goto done155;
    word1 = 2u;
    value39 = value39 - value45;
    if ((value39 & 4294967295ull) < value46) goto done155;
    word1 = ((value39 - value46) & 4294967295ull) < value47;
done155:;
    value9 = word1 + 1u;
    store<U8>(word0, 221, value9);
    store<U8>(frame, 220, value9);
done152:;
    direct = 0u;
    word0 = value9;
    if (U32(load<U8>((value5 ? 5650728u : 0u), 11680u)) > 99u) goto done156;
    word0 = value9;
    if (!(U32(load<U8>(value8, 312)) & 4u)) goto done156;
    store<U8>(frame, 220, 0u);
    word0 = 0u;
done156:;
    value11 = word0;
    value6 = 0u;
    value5 = load<U32>(value8, 12);
    if (value5) {
        word0 = 10u;
        value6 = load<U32>(value5, 68);
        direct = load<U8>(value6, 34);
        word1 = direct;
        if ((word1 & 8u)) goto done158;
        word0 = 9u;
        if ((direct & 4u)) goto done158;
        word0 = 8u;
        if ((direct & 2u)) goto done158;
        word0 = 7u;
        if ((direct & 1u)) goto done158;
        word2 = S32(load<S8>(value6, 33)) >= 0;
        word0 = word2 ? 5u : 6u;
    done158:;
        value15 = word0;
        value12 = 0u;
        direct = U32(load<U16>(frame, 222));
        value8 = 0u;
        value5 = 0u;
        do {
            recordwriters1080((frame + 624u), value6, value5);
            value10 = load<U8>(frame, 624);
            if (!value10) goto done160;
            initpetals();
            if (value10 > 118u) goto done160;
            initpetals();
            if (!U32(load<U8>(((value10 * 40u) + 5716278u), 0u))) goto done160;
            if (value8 & 255u) {
                recordwriters1080((frame + 432u), value6, value5);
                direct = value12 & 255u;
                value8 = load<U8>(frame, 433);
                word0 = U32(direct > value8) ? direct : value8;
                goto done161;
            }
            recordwriters1080((frame + 432u), value6, value5);
            word0 = load<U8>(frame, 433);
        done161:;
            value12 = word0;
            direct = word0 | 256u;
            value8 = 1u;
        done160:;
            ++value5;
            word0 = value5;
        } while (word0 != value15);
        store<U16>(frame, 222, direct);
        value6 = (direct & 65280u) >> 8;
    }
    store<U32>(frame, 472, 0u);
    store<U32>(frame, 483, 0u);
    store<U32>(frame, 480, 0u);
    store<U64>(frame, 448, 4674736414292705280ull);
    store<U64>(frame, 440, 4674736414298996736ull);
    store<U64>(frame, 432, 0ull);
    if (!load<U8>(5634048u, 0)) {
        store<U8>(5634048u, 0, 1u);
    }
    word0 = U32(load<U8>(icon, 4)) * 560u;
    value5 = word0 + (U32(load<U8>(icon, 5)) * 56u);
    value8 = value5 + 5586448u;
    word0 = load<U8>(5774226u, 0);
    value10 = U32((word0 | U32(load<U8>(5774230u, 0))) != 0u);
    if (load<U8>((value5 + 5586496u), 0u)) {
        word0 = load<U32>(value8, 16);
        if (word0 != load<U32>(icon, 16)) goto done166;
        if (U32(load<U8>(value8, 20)) != value10) goto done166;
        if (load<F64>(value8, 24) != 1.0) goto done166;
        if (load<U32>(value8, 32) != value7) goto done166;
        if (U32(load<U8>(value8, 36)) != value11) goto done166;
        if (U32(load<U8>(value8, 37)) != value9) goto done166;
        value5 = load<U8>(value8, 39);
        word0 = value5;
        if (!word0) goto done168;
        if (!value6) goto done168;
        if (!(U32(load<U8>(value8, 38)) == (direct & 255u))) {
            goto done166;
        done168:;
            if (U32(value5 != 0u) ^ U32(value6 != 0u)) goto done166;
        }
        if (U32(load<U8>(value8, 40)) == value13) goto done164;
    done166:;
        value7 = load<U32>(value8, 12);
        direct = load<U32>(value8, 4);
        if (direct) {
            value9 = value7 + (direct << 5);
            value39 = load<U64>(4429136u, 0);
            do {
                value6 = load<U32>(value7, 8);
                direct = load<U32>(value7, 0);
                if (direct) {
                    value5 = value6;
                    if (direct & 1u) {
                        value5 = load<U8>(value6, 52);
                        word0 = value5;
                        if (word0 != 255u) {
                            store<U64>(frame, 624, value39);
                            word0 = frame + 96u;
                            word1 = value6 + 4u;
                            word2 = load<U32>(((frame + 624u) + (value5 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value6, 52, 255u);
                        value5 = value6 + 56u;
                    }
                    if ((direct - 1u) & 536870911u) {
                        direct = value6 + (direct * 56u);
                        do {
                            value6 = load<U8>(value5, 52);
                            word0 = value6;
                            if (!(word0 != 255u)) goto branch176;
                            store<U64>(frame, 624, value39);
                            word0 = frame + 96u;
                            word1 = value5 + 4u;
                            word2 = load<U32>(((frame + 624u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch176:;
                            store<U8>(value5, 52, 255u);
                            value6 = load<U8>(value5, 108);
                            word0 = value6;
                            if (!(word0 != 255u)) goto branch177;
                            store<U64>(frame, 624, value39);
                            word0 = frame + 96u;
                            word1 = value5 + 60u;
                            word2 = load<U32>(((frame + 624u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        branch177:;
                            store<U8>(value5, 108, 255u);
                            value5 = value5 + 112u;
                            word0 = value5;
                        } while (word0 != direct);
                    }
                    value6 = load<U32>(value7, 8);
                }
                store<U32>(value7, 0, 0u);
                freeblock(value6);
                value7 = value7 + 32u;
                word0 = value7;
            } while (word0 != value9);
            value7 = load<U32>(value8, 12);
        }
        store<U32>(value8, 4, 0u);
        freeblock(value7);
    }
    store<U64>(value8, 0, 0ull);
    store<U64>(value8, 40, 0ull);
    store<U64>(value8, 32, 0ull);
    store<U64>(value8, 24, 0ull);
    store<U64>(value8, 16, 0ull);
    store<U64>(value8, 8, 0ull);
    store<U8>(value8, 48, 1u);
    direct = load<U32>(icon, 16);
    store<U8>(value8, 20, value10);
    store<U32>(value8, 16, direct);
    store<U64>(value8, 24, load<U64>(frame, 208));
    store<U64>(value8, 32, load<U64>(frame, 216));
    store<U8>(value8, 40, U32(load<U8>(frame, 224)));
    direct = load<U16>(icon, 4);
    store<U16>(frame, 14, direct);
    store<U16>(frame, 200, direct);
    value12 = strings2429(value14, (frame + 14u), (frame + 208u));
    store<U8>(value8, 0, U32(load<U8>(value12, 0)));
    if (value8 == value12) goto done178;
    value7 = load<U32>(value8, 12);
    direct = load<U32>(value8, 4);
    if (direct) {
        value9 = value7 + (direct << 5);
        value39 = load<U64>(4429136u, 0);
        do {
            value6 = load<U32>(value7, 8);
            direct = load<U32>(value7, 0);
            if (direct) {
                value5 = value6;
                if (direct & 1u) {
                    value5 = load<U8>(value6, 52);
                    word0 = value5;
                    if (word0 != 255u) {
                        store<U64>(frame, 624, value39);
                        word0 = frame + 96u;
                        word1 = value6 + 4u;
                        word2 = load<U32>(((frame + 624u) + (value5 << 2)), 0u);
                        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                    }
                    store<U8>(value6, 52, 255u);
                    value5 = value6 + 56u;
                }
                if ((direct - 1u) & 536870911u) {
                    direct = value6 + (direct * 56u);
                    do {
                        value6 = load<U8>(value5, 52);
                        word0 = value6;
                        if (word0 != 255u) {
                            store<U64>(frame, 624, value39);
                            word0 = frame + 96u;
                            word1 = value5 + 4u;
                            word2 = load<U32>(((frame + 624u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value5, 52, 255u);
                        value6 = load<U8>(value5, 108);
                        word0 = value6;
                        if (word0 != 255u) {
                            store<U64>(frame, 624, value39);
                            word0 = frame + 96u;
                            word1 = value5 + 60u;
                            word2 = load<U32>(((frame + 624u) + (value6 << 2)), 0u);
                            reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
                        }
                        store<U8>(value5, 108, 255u);
                        value5 = value5 + 112u;
                        word0 = value5;
                    } while (word0 != direct);
                }
                value6 = load<U32>(value7, 8);
            }
            store<U32>(value7, 0, 0u);
            freeblock(value6);
            value7 = value7 + 32u;
            word0 = value7;
        } while (word0 != value9);
        value7 = load<U32>(value8, 12);
    }
    value13 = 0u;
    store<U32>(value8, 4, 0u);
    freeblock(value7);
    store<U32>(value8, 12, 0u);
    store<U64>(value8, 4, 0ull);
    value5 = load<U32>(value12, 4);
    if (value5) {
        value6 = 2u;
        do {
            direct = value6;
            value6 = direct << 1;
        } while (direct < value5);
        value13 = allocblock((direct << 5));
        store<U32>(value8, 12, value13);
        store<U32>(value8, 8, direct);
    }
    store<U32>(value8, 4, value5);
    if (!load<U32>(value12, 4)) goto done178;
    value15 = load<U32>(value12, 12);
    value39 = load<U64>(4519552u, 0);
    value7 = 0u;
    do {
        direct = value7 << 5;
        value10 = value13 + direct;
        store<U32>(value10, 8, 0u);
        store<U64>(value10, 0, 0ull);
        value6 = 1u;
        word0 = value10;
        value11 = direct + value15;
        value5 = load<U32>(value11, 0);
        word1 = value5;
        if (!word1) {
            value9 = 0u;
            word1 = 0u;
            goto done191;
        }
        do {
            direct = value6;
            value6 = direct << 1;
        } while (direct < value5);
        value9 = allocblock((direct * 56u));
        freeblock(0u);
        store<U32>(value10, 8, value9);
        store<U32>(value10, 4, direct);
        word1 = load<U32>(value11, 0);
    done191:;
        store<U32>(word0, 0, word1);
        if (load<U32>(value11, 0)) {
            value16 = load<U32>(value11, 8);
            value5 = 0u;
            do {
                value6 = value5 * 56u;
                direct = value9 + value6;
                store<U8>(direct, 4, 0u);
                store<U8>(direct, 52, 255u);
                value6 = value6 + value16;
                value17 = load<U8>(value6, 52);
                if (value17 != 255u) {
                    store<U64>(frame, 624, value39);
                    word0 = frame + 96u;
                    word1 = direct + 4u;
                    word2 = value6 + 4u;
                    word3 = load<U32>(((frame + 624u) + (value17 << 2)), 0u);
                    reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                    store<U8>(direct, 52, U32(load<U8>(value6, 52)));
                }
                ++value5;
                word0 = value5;
            } while (word0 < load<U32>(value11, 0));
        }
        store<U64>(value10, 12, load<U64>(value11, 12));
        store<U16>(value10, 28, U32(load<U16>(value11, 28)));
        store<U64>(value10, 20, load<U64>(value11, 20));
        ++value7;
        word0 = value7;
    } while (word0 < load<U32>(value12, 4));
done178:;
    direct = load<U32>(icon, 16);
    word0 = direct;
    if (S32(word0) < 2) goto done164;
    store<U16>(frame, 624, 30752u);
    value5 = frame + 624u;
    localization560((value5 | 2u), 62u, U64(direct));
    value5 = textlength(value5);
    store<U8>(frame, 112, 0u);
    store<U8>(frame, 104, 0u);
    store<U8>(frame, 100, 0u);
    store<U8>(frame, 96, 0u);
    if (value5 >= 4294967280u) goto done3;
    direct = frame + 116u;
    if (value5 >= 11u) {
        value6 = (value5 + 16u) & 4294967280u;
        value9 = newblock(value6);
        store<U32>(frame, 124, (value6 | 2147483648u));
        store<U32>(frame, 120, value5);
        store<U32>(frame, 116, value9);
        goto done198;
    }
    store<U8>(frame, 127, value5);
    value9 = direct;
    if (value5) {
    done198:;
        word0 = copymemory(value9, (frame + 624u), value5);
    }
    store<U8>((value5 + value9), 0u, 0u);
    store<U64>(frame, 136, 4719772410523796111ull);
    store<U16>(frame, 132, 0u);
    store<U64>(frame, 156, load<U64>(frame, 104));
    store<U8>(frame, 164, U32(load<U8>(frame, 112)));
    store<U32>(frame, 128, 16777215u);
    store<U64>(frame, 148, load<U64>(frame, 96));
    store<U32>(frame, 176, load<U32>(direct, 8));
    store<U64>(frame, 168, load<U64>(direct, 0));
    store<U64>(direct, 0, 0ull);
    store<U32>(direct, 8, 0u);
    store<U8>(frame, 196, 0u);
    store<U64>(frame, 188, load<U64>(frame, 136));
    store<U64>(frame, 180, load<U64>(frame, 128));
    indirect683(load<U32>(value8, 12), 0u, (frame + 144u));
    direct = load<U8>(frame, 196);
    word0 = direct;
    if (word0 != 255u) {
        store<U64>(frame, 872, load<U64>(4429136u, 0));
        word0 = frame + 232u;
        word1 = (frame + 144u) | 4u;
        word2 = load<U32>(((frame + 872u) + (direct << 2)), 0u);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
    }
    store<U8>(frame, 196, 255u);
done164:;
    if (load<U8>(icon, 8)) {
        direct = load<U16>(icon, 4);
        store<U16>(frame, 12, direct);
        store<U16>(frame, 624, direct);
        word0 = strings2429(value14, (frame + 12u), (frame + 208u));
        direct = load<U32>((value14 + ((direct >> 2) & 16320u)), 556u);
        store<U8>(frame, 485, 1u);
        store<U32>(frame, 480, direct);
        value19 = load<F32>(icon, 0);
        store<F32>(frame, 432, (load<F32>(frame, 432) + 100.0f));
        value5 = U32(load<U16>(icon, 4));
        store<U8>(frame, 118, U32(load<U8>(frame, 224)));
        store<U64>(frame, 110, load<U64>(frame, 216));
        store<U64>(frame, 102, load<U64>(frame, 208));
        direct = newblock(40u);
        store<U16>(direct, 8, value5);
        store<U32>(direct, 0, 4557304u);
        store<U64>(direct, 10, load<U64>(frame, 96));
        store<U64>(direct, 18, load<U64>(frame, 104));
        store<U64>(direct, 25, load<U64>(frame, 111));
        store<U32>(frame, 640, direct);
        direct = frame + 624u;
        indirect570(direct, (frame + 456u));
        value5 = load<U32>(frame, 640);
        word1 = value5;
        if (direct == word1) {
            value5 = frame + 624u;
            word0 = load<U32>(frame, 624) + 16u;
            goto done203;
        }
        if (!value5) goto done201;
        word0 = load<U32>(value5, 0) + 20u;
    done203:;
        direct = word0;
        word0 = value5;
        word1 = load<U32>(direct, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done201;
    }
    store<U8>(frame, 485, 1u);
    value19 = load<F32>(icon, 0);
done201:;
    renderer::mob::drawdetail(frame, icon, canvas, value8, value19);
    icon = load<U32>(frame, 472);
    word0 = icon;
    value6 = frame + 456u;
    word1 = value6;
    if (word0 == word1) {
        word0 = load<U32>(frame, 456) + 16u;
        goto done206;
    }
    if (!icon) goto done146;
    value6 = icon;
    word0 = load<U32>(value6, 0) + 20u;
done206:;
    icon = word0;
    word0 = value6;
    word1 = load<U32>(icon, 0);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
done146:;
    renderer::mob::restorelayer(canvas, value18);
    clientmem::popframe(frame, 880);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

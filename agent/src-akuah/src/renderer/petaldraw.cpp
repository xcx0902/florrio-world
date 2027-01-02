#include "renderer/icon.hpp"
#include "renderer/petalanimation.hpp"
#include "renderer/petallayout.hpp"

// 動態排列與快取繪製共用同一塊暫存區。
// 原函式 533
void drawpetal(U32 icon, U32 canvas, F64 elapsed, U32 direct) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 canvasa2;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 canvasa;
    F32 canvasb;
    F32 canvasd;
    F32 canvasc;
    F32 canvasa3;
    F32 canvasb2;
    F32 canvasb3;
    F32 value30 = 0, value31 = 0, value32 = 0, real0, real1, real2;
    F32 real4, real5;
    F64 value33 = 0, value34 = 0, value35 = 0, decimal1, decimal3, decimal0;
    F64 time_ms;
    F64 time_ms2;
    F64 minimum;
    F64 time_ms3;
    F64 time_ms4;
    F64 time_ms5;
    F64 time_ms6;
    F64 minimum2;
    U64 value37 = 0, value38 = 0, value39 = 0, wide1;
    frame = clientmem::pushframe(688);
    renderer::savetransform(frame + 160, canvas);
    value23 = load<F32>(icon, 4); // 花瓣直徑
    store<U8>(canvas, clientmem::canvasfield::dirty, 1); // 座標轉換已變更
    // 先在區域座標中置中，再依種類繪製。
    {
        const F32 ty = canvasview{canvas}.translatey();
        const F32 b = canvasview{canvas}.b(), d = canvasview{canvas}.d();
        value21 = ty; value26 = b; value20 = ty * 0.0f;
        value30 = value20 + (b * 0.0f + d);
        canvasview{canvas}.setd(value30);
        const F32 tx = canvasview{canvas}.translatex();
        const F32 a = canvasview{canvas}.a(), c = canvasview{canvas}.c();
        value25 = a; value22 = c;
        value28 = tx * 0.0f + (a * 0.0f + c);
        canvasview{canvas}.setc(value28);
        value29 = value20 + (b + d * 0.0f);
        canvasview{canvas}.setb(value29);
        value27 = tx * 0.0f + (a + c * 0.0f);
        canvasview{canvas}.seta(value27);
        const F32 radius = value23 * 0.5f;
        value18 = radius;
        value24 = ty + (b * radius + radius * d);
        canvasview{canvas}.settranslatey(value24);
        value19 = tx + (a * radius + radius * c);
        canvasview{canvas}.settranslatex(value19);
    }
    if (canvasview{canvas}.linejoin() != 1) {
        canvasview{canvas}.setlinejoin(1);
        setlinejoin(canvasview{canvas}.id(), 1);
        value24 = canvasview{canvas}.translatey(); value30 = canvasview{canvas}.d();
        value29 = canvasview{canvas}.b();  value28 = canvasview{canvas}.c();
        value27 = canvasview{canvas}.a();  value19 = canvasview{canvas}.translatex();
    }
    canvasview{canvas}.savetransform(frame, 136);
    value22 = load<F32>(icon, 4);
    value23 = value27 * 0.0f;
    value18 = value28 * 0.0f;
    canvasview{canvas}.settranslatex((value19 + (value23 + value18)));
    value21 = value29 * 0.0f;
    value20 = value30 * 0.0f;
    canvasview{canvas}.settranslatey((value24 + (value21 + value20)));
    canvasview{canvas}.setdirty(1u);
    value19 = value19 * 0.0f;
    value22 = value22 / 70.0f;
    canvasview{canvas}.seta((value19 + ((value27 * value22) + value18)));
    value18 = value24 * 0.0f;
    canvasview{canvas}.setb((value18 + ((value29 * value22) + value20)));
    canvasview{canvas}.setc((value19 + (value23 + (value22 * value28))));
    canvasview{canvas}.setd((value18 + (value21 + (value22 * value30))));
    if (!load<U8>(icon, 1)) goto done4;
    if (!load<U8>(5635104u, 0)) {
        store<U64>(5634741u, 0, 0ull);
        store<U64>(5634736u, 0, 0ull);
        store<U64>(5634728u, 0, 0ull);
        store<U64>(5634720u, 0, 0ull);
        store<U64>(5634752u, 0, 0ull);
        store<U64>(5634760u, 0, 0ull);
        store<U64>(5634768u, 0, 0ull);
        store<U64>(5634773u, 0, 0ull);
        store<U64>(5634784u, 0, 0ull);
        store<U64>(5634792u, 0, 0ull);
        store<U64>(5634800u, 0, 0ull);
        store<U64>(5634805u, 0, 0ull);
        store<U64>(5634816u, 0, 0ull);
        store<U64>(5634824u, 0, 0ull);
        store<U64>(5634832u, 0, 0ull);
        store<U64>(5634837u, 0, 0ull);
        store<U64>(5634869u, 0, 0ull);
        store<U64>(5634864u, 0, 0ull);
        store<U64>(5634856u, 0, 0ull);
        store<U64>(5634848u, 0, 0ull);
        store<U64>(5634901u, 0, 0ull);
        store<U64>(5634896u, 0, 0ull);
        store<U64>(5634888u, 0, 0ull);
        store<U64>(5634880u, 0, 0ull);
        store<U64>(5634912u, 0, 0ull);
        store<U64>(5634920u, 0, 0ull);
        store<U64>(5634928u, 0, 0ull);
        store<U64>(5634933u, 0, 0ull);
        store<U64>(5634944u, 0, 0ull);
        store<U64>(5634952u, 0, 0ull);
        store<U64>(5634960u, 0, 0ull);
        store<U64>(5634965u, 0, 0ull);
        store<U64>(5634976u, 0, 0ull);
        store<U64>(5634984u, 0, 0ull);
        store<U64>(5634992u, 0, 0ull);
        store<U64>(5634997u, 0, 0ull);
        store<U64>(5635029u, 0, 0ull);
        store<U64>(5635024u, 0, 0ull);
        store<U64>(5635016u, 0, 0ull);
        store<U64>(5635008u, 0, 0ull);
        store<U64>(5635061u, 0, 0ull);
        store<U64>(5635056u, 0, 0ull);
        store<U64>(5635040u, 0, 0ull);
        store<U64>(5635048u, 0, 0ull);
        store<U64>(5635088u, 0, 0ull);
        store<U64>(5635080u, 0, 0ull);
        store<U64>(5635072u, 0, 0ull);
        store<U64>(5635093u, 0, 0ull);
        store<U8>(5635104u, 0, 1u);
    }
    value8 = load<U8>(icon, 9);
    value5 = value8 * 3u;
    store<U8>(frame, 210, U32(load<U8>((value5 + 4423010u), 0u)));
    store<U16>(frame, 208, U32(load<U16>((value5 + 4423008u), 0u)));
    if (!load<U8>(icon, 8)) {
        store<U8>(frame, 210, 255u);
        store<U16>(frame, 208, 65535u);
        value8 = 10u;
        goto done6;
    }
    if (!canvasview{canvas}.grayscale()) goto done6;
    store<U8>(frame, 210, 119u);
    store<U16>(frame, 208, 30583u);
    value8 = 11u;
done6:;
    if (direct) {
        savecanvas(canvasview{canvas}.id());
        value6 = copymemory(((frame + 448u) | 4u), canvas, 184u);
        canvasview{canvas}.setdirty(1u);
        value18 = canvasview{canvas}.translatey();
        value23 = canvasview{canvas}.b();
        value21 = value23 * 0.0f;
        value20 = canvasview{canvas}.d();
        value19 = value20 * 0.0f;
        value26 = value18 + (value21 + value19);
        value18 = value18 * 0.0f;
        value27 = value18 + (value23 + value19);
        value24 = value18 + (value21 + value20);
        value25 = value24 * 0.0f;
        canvasview{canvas}.settranslatey((value26 + ((value27 * 0.0f) + value25)));
        value18 = canvasview{canvas}.translatex();
        value22 = canvasview{canvas}.a();
        value21 = value22 * 0.0f;
        value20 = canvasview{canvas}.c();
        value19 = value20 * 0.0f;
        value23 = value18 + (value21 + value19);
        value18 = value18 * 0.0f;
        value22 = value18 + (value22 + value19);
        value21 = value18 + (value21 + value20);
        value20 = value21 * 0.0f;
        canvasview{canvas}.settranslatex((value23 + ((value22 * 0.0f) + value20)));
        value19 = value26 * 0.0f;
        canvasview{canvas}.setd((value19 + ((value27 * -0.0f) + value24)));
        value18 = value23 * 0.0f;
        canvasview{canvas}.setc((value18 + ((value22 * -0.0f) + value21)));
        canvasview{canvas}.setb((value19 + (value27 + value25)));
        canvasview{canvas}.seta((value18 + (value22 + value20)));
        store<U8>(frame, 82, U32(load<U8>(frame, 210)));
        store<U16>(frame, 80, U32(load<U16>(frame, 208)));
        setfillcolor(canvas, (frame + 80u));
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 210))) / 255.0;
        value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value33 = values379(((value33 * value33) * 255.0));
        if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value33);
            goto done9;
        }
        word1 = 0u;
    done9:;
        value5 = word1;
        store<U8>(word0, 78, word1);
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 209))) / 255.0;
        value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value33 = values379(((value33 * value33) * 255.0));
        if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value33);
            goto done11;
        }
        word1 = 0u;
    done11:;
        store<U8>(word0, 257, word1);
        word0 = frame;
        decimal1 = F64(U32(load<U8>(frame, 208))) / 255.0;
        value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
        value33 = values379(((value33 * value33) * 255.0));
        if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
            word1 = __builtin_wasm_trunc_u_i32_f64(value33);
            goto done13;
        }
        word1 = 0u;
    done13:;
        store<U8>(word0, 256, word1);
        store<U8>(frame, 258, value5);
        store<U16>(frame, 76, U32(load<U16>(frame, 256)));
        setstrokecolor(canvas, (frame + 76u));
        paths653(canvas, 70.0f);
        value5 = copymemory(canvas, value6, 178u);
        beginpath(load<U32>(value5, 228));
        restorecanvas(load<U32>(value5, 228));
        goto done4;
    }
    value5 = value8 << 5;
    value14 = value5 + 5634720u;
    value17 = value5 + 5634732u;
    real0 = load<F32>(value17, 0) + 41.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done16;
    value5 = value8 << 5;
    real0 = (load<F32>((value5 + 5634736u), 0u)) + 41.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done16;
    real0 = (load<F32>((value5 + 5634740u), 0u)) + -41.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done16;
    value5 = value8 << 5;
    real0 = (load<F32>((value5 + 5634744u), 0u)) + -41.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done16;
    value5 = U32(load<U8>((value5 + 5634748u), 0u));
    word0 = value5;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done17;
    store<U32>(frame, 112, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 112u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done17;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done17:;
    if (!(word0 == (word1 & 1u))) {
    done16:;
        store<U32>(value17, 0, 3257139200u);
        value5 = value8 << 5;
        store<U32>((value5 + 5634744u), 0u, 1109655552u);
        store<U64>((value5 + 5634736u), 0u, 4765934308921966592ull);
        word0 = value5 + 5634748u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done19;
        store<U32>(frame, 96, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 96u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done19;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done19:;
        store<U8>(word0, 0, (word1 & 1u));
        value6 = load<U32>(value14, 0);
        if (value6) {
            value5 = load<U32>(value14, 8);
            value9 = value5 + (value6 * 240u);
            do {
                value7 = load<U32>(value5, 228);
                word0 = value7;
                if (word0 != 4294967295u) {
                    value11 = load<U32>(value5, 200);
                    if (value11) {
                        store<U32>(value11, 196, load<U32>(value5, 196));
                        goto done24;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done24;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done24:;
                    value6 = load<U32>(value5, 196);
                    if (value6) {
                        store<U32>(value6, 200, value11);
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
        store<U32>(value14, 0, 0u);
    }
    if (!canvasview{canvas}.hasparent()) {
        value19 = canvasview{canvas}.d();
        value30 = canvasview{canvas}.c();
        value28 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done27;
    }
    value26 = load<F32>(canvas, 100) * 0.0f;
    value24 = load<F32>(canvas, 84);
    value20 = canvasview{canvas}.c();
    value25 = load<F32>(canvas, 92);
    value18 = canvasview{canvas}.d();
    value19 = value26 + ((value24 * value20) + (value25 * value18));
    value22 = load<F32>(canvas, 96) * 0.0f;
    value23 = load<F32>(canvas, 80);
    value21 = load<F32>(canvas, 88);
    value30 = value22 + ((value23 * value20) + (value21 * value18));
    value20 = canvasview{canvas}.a();
    value18 = canvasview{canvas}.b();
    value28 = value26 + ((value24 * value20) + (value25 * value18));
    real0 = value22 + ((value23 * value20) + (value21 * value18));
done27:;
    value21 = real0;
    value5 = value8 << 5;
    value16 = value5 + 5634740u;
    real0 = load<F32>(value16, 0);
    real0 = real0 - load<F32>(value17, 0);
    value20 = __builtin_fabsf(value30);
    value18 = __builtin_fabsf(value28);
    value20 = U32(value18 < value20) ? value20 : value18;
    value19 = __builtin_fabsf(value19);
    value18 = __builtin_fabsf(value21);
    value18 = U32(value18 < value19) ? value19 : value18;
    value21 = U32(value18 < value20) ? value20 : value18;
    if ((real0 * value21) < 0.5f) goto done4;
    value10 = value5 + 5634744u;
    real1 = load<F32>(value10, 0);
    value15 = value5 + 5634736u;
    if ((value21 * (real1 - load<F32>(value15, 0))) < 0.5f) goto done4;
    value13 = U32(canvasview{canvas}.grayscale());
    value12 = load<U32>(value14, 8);
    value11 = load<U32>(value14, 0);
    value7 = value12 + (value11 * 240u);
    value5 = value12;
    if (!value11) goto done30;
    do {
        if (load<U32>(value5, 228) == 4294967295u) goto done30;
        value5 = value5 + 240u;
        word0 = value5;
    } while (word0 != value7);
    value6 = value7;
    goto done29;
done30:;
    if (value5 == value7) {
        value6 = value5;
        goto done29;
    }
    value9 = value5 + 240u;
    word1 = value9;
    if (value7 == word1) {
        value6 = value5;
        goto done29;
    }
    value6 = value5;
    do {
        if (load<U32>(value5, 468) != 4294967295u) {
            if (value6 != value9) {
                value11 = load<U32>(value6, 228);
                word0 = value11;
                if (word0 != 4294967295u) {
                    value12 = load<U32>(value6, 200);
                    if (value12) {
                        store<U32>(value12, 196, load<U32>(value6, 196));
                        goto done38;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value6) goto done38;
                    store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
                done38:;
                    value8 = load<U32>(value6, 196);
                    if (value8) {
                        store<U32>(value8, 200, value12);
                    }
                    store<U64>(value6, 196, 0ull);
                    releasecanvasid(value11);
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
    } while (word0 != value7);
    value11 = load<U32>(value14, 0);
    value12 = load<U32>(value14, 8);
done29:;
    value9 = value12 + (value11 * 240u);
    word1 = value9;
    if (value6 != word1) {
        value5 = value6;
        do {
            value8 = load<U32>(value5, 228);
            word0 = value8;
            if (word0 != 4294967295u) {
                value11 = load<U32>(value5, 200);
                if (value11) {
                    store<U32>(value11, 196, load<U32>(value5, 196));
                    goto done44;
                }
                if (load<U32>(clientmem::activehead, 0) != value5) goto done44;
                store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
            done44:;
                value7 = load<U32>(value5, 196);
                if (value7) {
                    store<U32>(value7, 200, value11);
                }
                store<U64>(value5, 196, 0ull);
                releasecanvasid(value8);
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
    store<U32>(value14, 0, (sdiv<S32>((value6 - value12), 240u)));
    store<U64>(frame, 488, 0ull);
    store<U64>(frame, 480, 4575657221408423936ull);
    value8 = 0u;
    store<U16>(frame, 516, 0u);
    store<U64>(frame, 560, 4575657221408423936ull);
    store<U64>(frame, 544, 0ull);
    store<U64>(frame, 536, 4575657221408423936ull);
    store<U64>(frame, 508, 1065353216ull);
    store<U8>(frame, 504, 0u);
    store<U32>(frame, 500, 0u);
    store<U8>(frame, 496, 1u);
    store<U64>(frame, 472, 1065353216ull);
    store<U64>(frame, 464, 0ull);
    store<U64>(frame, 456, 4575657221408423936ull);
    store<U64>(frame, 448, 1065353216ull);
    store<U64>(frame, 552, 1065353216ull);
    store<U64>(frame, 528, 1065353216ull);
    store<U16>(frame, 524, 0u);
    store<U32>(frame, 520, 1092616192u);
    store<U64>(frame, 576, 0ull);
    store<U64>(frame, 568, 0ull);
    store<U16>(frame, 636, 256u);
    store<U8>(frame, 604, 0u);
    store<U32>(frame, 632, 1148846080u);
    store<U64>(frame, 584, 18446744073709551615ull);
    store<U64>(frame, 644, 0ull);
    store<U8>(frame, 640, 0u);
    store<U8>(frame, 625, 0u);
    store<U64>(frame, 616, 4607182418800017408ull);
    store<U32>(frame, 608, 0u);
    store<U8>(frame, 596, 0u);
    store<U8>(frame, 592, 0u);
    time_ms = clockms();
    store<U8>(frame, 684, value13);
    store<U64>(frame, 672, 18446744069414584321ull);
    store<U64>(frame, 664, 4294967296ull);
    store<F64>(frame, 656, time_ms);
    store<F32>(frame, 680, value21);
    value34 = F64(value21);
    value33 = value34 * 1.1;
    value6 = load<U32>(value14, 0);
    if (value6) {
        value5 = load<U32>(value14, 8);
        value9 = value5 + (value6 * 240u);
        value19 = F32((value34 * 1.4286));
        value18 = F32((value34 * 0.8333));
        value7 = 0u;
        do {
            if (U32(load<U8>(value5, 236)) != value13) goto done50;
            value20 = load<F32>(value5, 232);
            real0 = value20;
            if (real0 < value18) goto done50;
            if (value19 < value20) goto done50;
            value6 = U32(U32(value20 >= value21) ? U32(U32(value33 >= F64(value20)) ? 2u : 1u) : 0u);
            if (!value7) goto done51;
            if (S32(value6) > S32(value8)) goto done51;
            if (value6 != value8) goto done50;
            if (!U32(value20 > load<F32>(value7, 232))) goto done50;
        done51:;
            value7 = value5;
            value8 = value6;
        done50:;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value9);
        if (value7) goto done47;
    }
    value19 = F32(value33);
    store<F32>(frame, 680, value19);
    real0 = load<F32>(value10, 0);
    real0 = (real0 - load<F32>(value15, 0)) * value19;
    value18 = __builtin_ceilf(real0);
    real0 = value18;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done52;
    }
    word0 = 2147483648u;
done52:;
    value5 = word0;
    value6 = U32(U32(S32(value5) > 1) ? word0 : 1u);
    value7 = frame + 448u;
    word0 = value7;
    real1 = load<F32>(value16, 0);
    real1 = (real1 - load<F32>(value17, 0)) * value19;
    value18 = __builtin_ceilf(real1);
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done54;
    }
    word1 = 2147483648u;
done54:;
    value5 = word1;
    newcanvas(word0, U32(U32(S32(value5) > 1) ? word1 : 1u), value6);
    resetcanvas(value7);
    store<U8>(frame, 640, U32(load<U8>(frame, 684)));
    savecanvas(load<U32>(frame, 676));
    value6 = copymemory(((frame + 256u) | 4u), value7, 184u);
    value18 = load<F32>(frame, 468);
    value23 = load<F32>(frame, 452);
    value21 = value23 * 0.0f;
    value20 = load<F32>(frame, 460);
    value19 = value20 * 0.0f;
    value26 = value18 + (value21 + value19);
    value18 = value18 * 0.0f;
    value28 = load<F32>(frame, 680);
    value29 = value18 + ((value23 * value28) + value19);
    value24 = -load<F32>(value17, 0);
    value27 = value18 + (value21 + (value28 * value20));
    value25 = load<F32>(value15, 0);
    store<F32>(frame, 468, (value26 + ((value29 * value24) - (value27 * value25))));
    store<U8>(frame, 94, U32(load<U8>(frame, 210)));
    store<U8>(frame, 496, 1u);
    value18 = load<F32>(frame, 464);
    value22 = load<F32>(frame, 448);
    value23 = value22 * 0.0f;
    value21 = load<F32>(frame, 456);
    value19 = value21 * 0.0f;
    value20 = value18 + (value23 + value19);
    value18 = value18 * 0.0f;
    value22 = value18 + ((value22 * value28) + value19);
    value21 = value18 + (value23 + (value28 * value21));
    store<F32>(frame, 464, (value20 + ((value22 * value24) - (value25 * value21))));
    value19 = value26 * 0.0f;
    store<F32>(frame, 460, (value19 + ((value29 * 0.0f) + value27)));
    value18 = value20 * 0.0f;
    store<F32>(frame, 456, (value18 + ((value22 * 0.0f) + value21)));
    store<F32>(frame, 452, (value19 + (value29 + (value27 * 0.0f))));
    store<F32>(frame, 448, (value18 + (value22 + (value21 * 0.0f))));
    store<U16>(frame, 92, U32(load<U16>(frame, 208)));
    setfillcolor(value7, (frame + 92u));
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 210))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done56;
    }
    word1 = 0u;
done56:;
    value5 = word1;
    store<U8>(word0, 90, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 209))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done58;
    }
    word1 = 0u;
done58:;
    store<U8>(word0, 185, word1);
    word0 = frame;
    decimal1 = F64(U32(load<U8>(frame, 208))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done60;
    }
    word1 = 0u;
done60:;
    store<U8>(word0, 184, word1);
    store<U8>(frame, 186, value5);
    store<U16>(frame, 88, U32(load<U16>(frame, 184)));
    value5 = frame + 448u;
    setstrokecolor(value5, (frame + 88u));
    paths653(value5, 70.0f);
    word0 = copymemory(value5, value6, 178u);
    beginpath(load<U32>(frame, 676));
    restorecanvas(load<U32>(frame, 676));
    browserhooks532(value14, value5);
    word0 = load<U32>(value14, 8);
    value7 = (word0 + (load<U32>(value14, 0) * 240u)) - 240u;
    value6 = load<U32>(frame, 676);
    word0 = value6;
    if (word0 == 4294967295u) goto done47;
    value8 = load<U32>(frame, 648);
    if (value8) {
        store<U32>(value8, 196, load<U32>(frame, 644));
        goto done63;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 448u)) goto done63;
    value5 = load<U32>(frame, 644);
    store<U32>(clientmem::activehead, 0, value5);
    goto done62;
done63:;
    value5 = load<U32>(frame, 644);
done62:;
    if (value5) {
        store<U32>(value5, 200, value8);
    }
    store<U64>(frame, 644, 0ull);
    releasecanvasid(value6);
    store<U32>(frame, 676, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done47:;
    if (load<U32>(frame, 644)) goto done3;
    if (load<U32>(frame, 648)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 448u)) goto done3;
    value28 = load<F32>(value17, 0);
    value26 = load<F32>(value16, 0);
    value27 = load<F32>(value7, 232);
    value29 = load<F32>(value15, 0);
    value24 = load<F32>(value10, 0);
    canvasview{canvas}.savetransform(frame, 256);
    canvasview{canvas}.setdirty(1u);
    value18 = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value22 = canvasa * 0.0f;
    value23 = canvasview{canvas}.c();
    value19 = value23 * 0.0f;
    value21 = value18 + (value22 + value19);
    value20 = value21 * 0.0f;
    value18 = value18 * 0.0f;
    value25 = value18 + (canvasa + value19);
    value19 = value18 + (value22 + value23);
    value18 = value19 * 0.0f;
    canvasview{canvas}.seta((value20 + (value25 + value18)));
    canvasview{canvas}.setc((value20 + ((value25 * -0.0f) + value19)));
    canvasview{canvas}.settranslatex((value21 + ((value25 * 0.0f) + value18)));
    value18 = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value22 = canvasb * 0.0f;
    value23 = canvasview{canvas}.d();
    value19 = value23 * 0.0f;
    value21 = value18 + (value22 + value19);
    value20 = value21 * 0.0f;
    value18 = value18 * 0.0f;
    value25 = value18 + (canvasb + value19);
    value19 = value18 + (value22 + value23);
    value18 = value19 * 0.0f;
    canvasview{canvas}.setb((value20 + (value25 + value18)));
    canvasview{canvas}.setd((value20 + ((value25 * -0.0f) + value19)));
    canvasview{canvas}.settranslatey((value21 + ((value25 * 0.0f) + value18)));
    value8 = canvasview{canvas}.composite();
    if (value8) {
        canvasview{canvas}.setcomposite(0u);
        setcomposite(canvasview{canvas}.id(), 0u);
    }
    value22 = value24 - value29;
    value23 = value27 * value22;
    value21 = value26 - value28;
    value20 = value21 * value27;
    if (canvasview{canvas}.tintalpha()) {
        store<U64>(frame, 488, 0ull);
        store<U64>(frame, 480, 4575657221408423936ull);
        value6 = 0u;
        store<U16>(frame, 516, 0u);
        store<U64>(frame, 560, 4575657221408423936ull);
        store<U64>(frame, 544, 0ull);
        store<U64>(frame, 536, 4575657221408423936ull);
        store<U64>(frame, 508, 1065353216ull);
        store<U8>(frame, 504, 0u);
        store<U32>(frame, 500, 0u);
        store<U8>(frame, 496, 1u);
        store<U64>(frame, 472, 1065353216ull);
        store<U64>(frame, 464, 0ull);
        store<U64>(frame, 456, 4575657221408423936ull);
        store<U64>(frame, 448, 1065353216ull);
        store<U64>(frame, 552, 1065353216ull);
        store<U64>(frame, 528, 1065353216ull);
        store<U16>(frame, 524, 0u);
        store<U32>(frame, 520, 1092616192u);
        store<U64>(frame, 576, 0ull);
        store<U64>(frame, 568, 0ull);
        store<U16>(frame, 636, 256u);
        store<U8>(frame, 604, 0u);
        store<U32>(frame, 632, 3212836864u);
        store<U64>(frame, 584, 18446744073709551615ull);
        store<U64>(frame, 644, 0ull);
        store<U8>(frame, 640, 0u);
        store<U8>(frame, 625, 0u);
        store<U64>(frame, 616, 4607182418800017408ull);
        store<U32>(frame, 608, 0u);
        store<U8>(frame, 596, 0u);
        store<U8>(frame, 592, 0u);
        time_ms2 = clockms();
        store<U64>(frame, 672, 18446744069414584321ull);
        store<U64>(frame, 664, 4294967296ull);
        store<F64>(frame, 656, time_ms2);
        value9 = 0u;
        if (load<U32>(value7, 228) != 4294967295u) {
            value9 = load<U32>(value7, 224);
            value6 = load<U32>(value7, 220);
        }
        value5 = frame + 448u;
        newcanvas(value5, U32(U32(S32(value6) > 1) ? value6 : 1u), U32(U32(S32(value9) > 1) ? value9 : 1u));
        resetcanvas(value5);
        if (load<U32>(value7, 228) != 4294967295u) {
            applytransform((frame + 448u));
            word0 = load<U32>(frame, 676);
            drawcanvasorigin(word0, load<U32>(value7, 228));
            store<F64>(value7, 208, clockms());
        }
        if (U32(load<U8>(frame, 625)) != 2u) {
            store<U8>(frame, 625, 2u);
            setcomposite(load<U32>(frame, 676), 2u);
        }
        word0 = frame;
        value5 = canvasview{canvas}.tintalpha();
        value33 = F64(value5) / 255.0;
        if (value33 != 1.0) {
            value33 = value33 * load<F64>(frame, 616);
            minimum = __builtin_wasm_min_f64(value33, 1.0);
            value33 = U32(value33 < 0.0) ? 0.0 : minimum;
            store<F64>(frame, 616, value33);
            setopacity(load<U32>(frame, 676), F32(value33));
            word1 = canvasview{canvas}.tintalpha();
            goto done75;
        }
        word1 = value5;
    done75:;
        value5 = word1 & 255u;
        if (value5) {
            value19 = F32((255.0 / F64(value5)));
            value18 = value19 * F32(U32(canvasview{canvas}.tintgreen()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real1 = value18;
            if (U32(real1 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done77;
            }
            word1 = 0u;
        done77:;
            word1 = word1 << 8;
            value18 = value19 * F32(U32(canvasview{canvas}.tintblue()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real2 = value18;
            if (U32(real2 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done79;
            }
            word2 = 0u;
        done79:;
            value5 = word1 | (word2 << 16);
            value18 = value19 * F32(U32(canvasview{canvas}.tintred()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real1 = value18;
            if (U32(real1 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done81;
            }
            word1 = 0u;
        done81:;
            word1 = word1 | value5;
            goto done76;
        }
        word1 = 0u;
    done76:;
        value7 = word1;
        value5 = word1 >> 16;
        store<U8>(word0, 86, value5);
        store<U16>(frame, 184, value7);
        store<U16>(frame, 84, value7);
        store<U8>(frame, 186, value5);
        value5 = frame + 448u;
        setfillcolor(value5, (frame + 84u));
        applytransform(value5);
        fillrect(load<U32>(frame, 676), 0.0f, 0.0f, F32(S32(value6)), F32(S32(value9)));
        if (load<U32>(frame, 676) == 4294967295u) goto done68;
        applytransform(canvas);
        word0 = canvasview{canvas}.id();
        drawcanvasregion(word0, load<U32>(frame, 676), 0.0f, 0.0f, value20, value23, value28, value29, value21, value22);
        store<F64>(frame, 656, clockms());
        value5 = load<U32>(frame, 676);
        word0 = value5;
        if (word0 == 4294967295u) goto done68;
        value7 = load<U32>(frame, 648);
        if (value7) {
            store<U32>(value7, 196, load<U32>(frame, 644));
            goto done70;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 448u)) goto done70;
        value6 = load<U32>(frame, 644);
        store<U32>(clientmem::activehead, 0, value6);
        goto done69;
    }
    if (load<U32>(value7, 228) == 4294967295u) goto done67;
    applytransform(canvas);
    word0 = canvasview{canvas}.id();
    drawcanvasregion(word0, load<U32>(value7, 228), 0.0f, 0.0f, value20, value23, value28, value29, value21, value22);
    store<F64>(value7, 208, clockms());
    goto done67;
done70:;
    value6 = load<U32>(frame, 644);
done69:;
    if (value6) {
        store<U32>(value6, 200, value7);
    }
    store<U64>(frame, 644, 0ull);
    releasecanvasid(value5);
    store<U32>(frame, 676, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done68:;
    if (load<U32>(frame, 644)) goto done3;
    if (load<U32>(frame, 648)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 448u)) goto done3;
done67:;
    if (value8 != U32(canvasview{canvas}.composite())) {
        canvasview{canvas}.setcomposite(value8);
        setcomposite(canvasview{canvas}.id(), value8);
    }
    canvasview{canvas}.setmatrixab(load<U64>(frame, 256));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 272));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 264));
    canvasview{canvas}.setdirty(1u);
done4:;
    if (load<U8>(icon, 0)) {
        canvasview{canvas}.setdirty(1u);
        value19 = canvasview{canvas}.translatey();
        value22 = canvasview{canvas}.b();
        value23 = value22 * 0.0f;
        canvasd = canvasview{canvas}.d();
        canvasview{canvas}.settranslatey((value19 + (value23 + (canvasd * -5.0f))));
        value18 = canvasview{canvas}.translatex();
        canvasa2 = canvasview{canvas}.a();
        value20 = canvasa2 * 0.0f;
        canvasc = canvasview{canvas}.c();
        canvasview{canvas}.settranslatex((value18 + (value20 + (canvasc * -5.0f))));
        value19 = value19 * 0.0f;
        canvasview{canvas}.setd((value19 + (value23 + canvasd)));
        value18 = value18 * 0.0f;
        canvasview{canvas}.setc((value18 + (value20 + canvasc)));
        canvasview{canvas}.setb((value19 + (value22 + (canvasd * 0.0f))));
        canvasview{canvas}.seta((value18 + (canvasa2 + (canvasc * 0.0f))));
    }
    if (!load<U8>(icon, 8)) goto done87;
    if (renderer::petal::trydrawgroup(frame, icon, canvas)) goto done87;
    if (!load<U8>(5635132u, 0)) {
        store<U64>(5635112u, 0, 0ull);
        store<U32>(5635108u, 0, 4519696u);
        store<U32>(5635128u, 0, 0u);
        store<U32>(5635120u, 0, 0u);
        store<U8>(5635132u, 0, 1u);
    }
    if (!load<U8>(5635144u, 0)) {
        time_ms3 = clockms();
        store<U8>(5635144u, 0, 1u);
        store<F64>(5635136u, 0, time_ms3);
    }
    time_ms4 = clockms();
    if (!U32(time_ms4 > load<F64>(5635136u, 0))) goto done132;
    store<F64>(5635136u, 0, clockms());
    value8 = load<U32>(5635108u, 0);
    value6 = value8;
    word0 = value6;
    value7 = load<U32>(5635112u, 0);
    value9 = value7;
    word0 = value9;
    value13 = load<S8>(value8, 0);
    word0 = value13;
    if (S32(word0) <= (-2)) {
        value9 = value7;
        value6 = value8;
        do {
            value37 = load<U64>(value6, 0);
            wide1 = (((value37 >> (7ull & 63)) & (value37 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value5 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value9 = value9 + (value5 << 6);
            value6 = value5 + value6;
            word0 = value6;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value15 = load<U32>(5635120u, 0);
    value16 = value8 + value15;
    word1 = value16;
    if (value6 == word1) goto done132;
    do {
        value11 = load<U32>(value9, 32);
        word0 = value11;
        if (!word0) goto done136;
        value5 = load<U32>(value9, 40);
        value12 = value5 + (value11 * 240u);
        do {
            value11 = load<U32>(value5, 228);
            word0 = value11;
            if (!(word0 == 4294967295u)) goto branch138;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value12);
    branch138:;
        if (value11 == 4294967295u) goto done136;
        value9 = value9 + 64u;
        value5 = U32(load<S8>(value6, 1));
        ++value6;
        if (S32(value5) <= (-2)) {
            do {
                value37 = load<U64>(value6, 0);
                wide1 = (((value37 >> (7ull & 63)) & (value37 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value5 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                value9 = value9 + (value5 << 6);
                value6 = value5 + value6;
                word0 = value6;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
    } while (value6 != value16);
    goto done132;
done136:;
    value12 = 0u;
    store<U32>(frame, 468, 0u);
    store<U32>(frame, 460, 0u);
    store<U64>(frame, 452, 0ull);
    value10 = 4519696u;
    store<U32>(frame, 448, 4519696u);
    value11 = value8;
    value6 = value7;
    if (S32(value13) <= (-2)) {
        do {
            value37 = load<U64>(value11, 0);
            wide1 = (((value37 >> (7ull & 63)) & (value37 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value5 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
            value6 = value6 + (value5 << 6);
            value11 = value5 + value11;
            word0 = value11;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    if (value11 == value16) {
        value9 = 0u;
        value13 = 0u;
        word0 = 0u;
        goto done143;
    }
    value13 = 0u;
    do {
        value7 = load<U32>(value6, 32);
        word0 = value7;
        if (!word0) goto done146;
        value5 = load<U32>(value6, 40);
        value8 = value5 + (value7 * 240u);
        do {
            value7 = load<U32>(value5, 228);
            word0 = value7;
            if (!(word0 == 4294967295u)) goto branch148;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value8);
    branch148:;
        if (value7 == 4294967295u) goto done146;
        value5 = load<U8>(value6, 0);
        word2 = __builtin_rotateleft32(((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u), 13u);
        value5 = load<U8>(value6, 1);
        word2 = ((word2 * 5u) - 430675100u) ^ ((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u);
        word2 = (U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u;
        word3 = load<U8>(value6, 4);
        word4 = load<U8>(value6, 5);
        word6 = load<U8>(value6, 20);
        value5 = recordreaders686(word3, word4, (value6 + 6u), word6);
        word2 = word2 ^ ((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u);
        value37 = (U64(((U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u))) * 3432918353ull;
        value5 = U32(((value37 >> (32ull & 63)) ^ value37));
        word2 = value5;
        if ((buffers2467((frame + 448u), value6, word2)) != 4294967295u) goto done146;
        value7 = recordwriters2466((frame + 448u), value5);
        value13 = load<U32>(frame, 452);
        value8 = value13 + (value7 << 6);
        store<U64>(value8, 0, load<U64>(value6, 0));
        value39 = load<U64>(value6, 8);
        value38 = load<U64>(value6, 16);
        value37 = load<U64>(value6, 24);
        store<U64>(value8, 32, 0ull);
        store<U64>(value8, 24, value37);
        store<U64>(value8, 16, value38);
        store<U64>(value8, 8, value39);
        store<U32>(value8, 40, 0u);
        store<U32>(value8, 32, load<U32>(value6, 32));
        store<U32>(value8, 36, load<U32>(value6, 36));
        store<U32>(value8, 40, load<U32>(value6, 40));
        store<U32>(value6, 40, 0u);
        store<U64>(value6, 32, 0ull);
        store<U16>(value8, 60, U32(load<U16>(value6, 60)));
        store<U64>(value8, 52, load<U64>(value6, 52));
        store<U64>(value8, 44, load<U64>(value6, 44));
        value10 = load<U32>(frame, 448);
        value5 = value5 & 127u;
        store<U8>((value7 + value10), 0u, value5);
        value12 = load<U32>(frame, 460);
        store<U8>((value10 + ((value12 & (value7 - 8u)) + (value12 & 7u))), 1u, value5);
    done146:;
        value6 = value6 + 64u;
        value5 = value11 + 1u;
        if (S32(load<S8>(value11, 1)) <= (-2)) {
            do {
                value37 = load<U64>(value5, 0);
                wide1 = (((value37 >> (7ull & 63)) & (value37 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
                value7 = (U32(U64(__builtin_ctzg(wide1, 64))) + 7u) >> 3;
                value6 = value6 + (value7 << 6);
                value5 = value5 + value7;
                word0 = value5;
            } while (S32(load<S8>(word0, 0)) < (-1));
        }
        value11 = value5;
        word1 = value11;
    } while (value16 != word1);
    value15 = load<U32>(5635120u, 0);
    value7 = load<U32>(5635112u, 0);
    value8 = load<U32>(5635108u, 0);
    value9 = load<U32>(frame, 456);
    word0 = load<U32>(frame, 468);
done143:;
    value6 = word0;
    value5 = 0u;
    store<U32>(5635128u, 0, value6);
    store<U32>(5635120u, 0, value12);
    store<U32>(5635116u, 0, value9);
    store<U32>(5635112u, 0, value13);
    store<U32>(5635108u, 0, value10);
    store<U32>(frame, 460, 0u);
    store<U64>(frame, 452, 0ull);
    store<U32>(frame, 448, 4519696u);
    if (!value15) goto done132;
    do {
        if (S32(U32(load<S8>((value5 + value8), 0u))) >= 0) {
            word0 = browserhooks398(((value7 + (value5 << 6)) + 32u));
        }
        ++value5;
        word0 = value5;
    } while (word0 != value15);
    freeblock(value8);
done132:;
    word2 = load<U8>(icon, 10);
    value7 = U32(load<U16>((word2 ? (icon + 10u) : (icon + 8u)), 0u));
    word0 = petalobject(icon);
    store<U16>(frame, 448, value7);
    store<U64>(frame, 460, load<U64>(icon, 224));
    value38 = load<U64>(icon, 232);
    store<U64>(frame, 468, value38);
    store<U32>(frame, 476, load<U32>(icon, 240));
    value37 = load<U64>(icon, 216);
    store<U64>(frame, 452, value37);
    value6 = frame + 448u;
    word1 = value6;
    value5 = value7 & 255u;
    word2 = __builtin_rotateleft32(((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u), 13u);
    value5 = value7 >> 8;
    word2 = ((word2 * 5u) - 430675100u) ^ ((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u);
    word2 = (U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u;
    word4 = load<U8>(frame, 453);
    value5 = recordreaders686(U32(value37), word4, (value6 | 6u), U32(value38));
    word2 = word2 ^ ((((value5 * 3432918353u) >> 17) | (value5 * 380141568u)) * 461845907u);
    value37 = (U64(((U32(__builtin_rotateleft32(word2, 13u)) * 5u) - 430675100u))) * 3432918353ull;
    value6 = U32(((value37 >> (32ull & 63)) ^ value37));
    value5 = buffers2467(5635108u, word1, value6);
    word0 = value5;
    if (word0 == 4294967295u) {
        value5 = recordwriters2466(5635108u, value6);
        value7 = load<U32>(5635112u, 0) + (value5 << 6);
        store<U64>(value7, 0, load<U64>(frame, 448));
        value39 = load<U64>(frame, 456);
        value38 = load<U64>(frame, 464);
        value37 = load<U64>(frame, 472);
        store<U64>(value7, 32, 0ull);
        store<U64>(value7, 24, value37);
        store<U64>(value7, 16, value38);
        store<U64>(value7, 8, value39);
        store<U64>(value7, 40, 0ull);
        store<U64>(value7, 48, 0ull);
        store<U64>(value7, 56, 0ull);
        value7 = value6 & 127u;
        store<U8>((value5 + load<U32>(5635108u, 0)), 0u, value7);
        word0 = load<U32>(5635108u, 0);
        value6 = load<U32>(5635120u, 0);
        store<U8>((word0 + ((value6 & (value5 - 8u)) + (value6 & 7u))), 1u, value7);
    }
    if (direct) {
        savecanvas(canvasview{canvas}.id());
        direct = copymemory(((frame + 448u) | 4u), canvas, 184u);
        canvasview{canvas}.setdirty(1u);
        value18 = canvasview{canvas}.translatey();
        value23 = canvasview{canvas}.b();
        value21 = value23 * 0.0f;
        value20 = canvasview{canvas}.d();
        value19 = value20 * 0.0f;
        value26 = value18 + (value21 + value19);
        value18 = value18 * 0.0f;
        value27 = value18 + (value23 + value19);
        value24 = value18 + (value21 + value20);
        value25 = value24 * 0.0f;
        canvasview{canvas}.settranslatey((value26 + ((value27 * 0.0f) + value25)));
        value18 = canvasview{canvas}.translatex();
        value22 = canvasview{canvas}.a();
        value21 = value22 * 0.0f;
        value20 = canvasview{canvas}.c();
        value19 = value20 * 0.0f;
        value23 = value18 + (value21 + value19);
        value18 = value18 * 0.0f;
        value22 = value18 + (value22 + value19);
        value21 = value18 + (value21 + value20);
        value20 = value21 * 0.0f;
        canvasview{canvas}.settranslatex((value23 + ((value22 * 0.0f) + value20)));
        value19 = value26 * 0.0f;
        canvasview{canvas}.setd((value19 + ((value27 * -0.0f) + value24)));
        value18 = value23 * 0.0f;
        canvasview{canvas}.setc((value18 + ((value22 * -0.0f) + value21)));
        canvasview{canvas}.setb((value19 + (value27 + value25)));
        canvasview{canvas}.seta((value18 + (value22 + value20)));
        petals2465(icon, canvas);
        direct = copymemory(canvas, direct, 178u);
        beginpath(load<U32>(direct, 228));
        restorecanvas(load<U32>(direct, 228));
        goto done87;
    }
    value10 = load<U32>(5635112u, 0) + (value5 << 6);
    value13 = value10 + 32u;
    real0 = load<F32>(value10, 44) + 30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done156;
    real0 = load<F32>(value10, 48) + 25.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done156;
    real0 = load<F32>(value10, 52) + -30.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done156;
    real0 = load<F32>(value10, 56) + -35.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done156;
    direct = U32(load<U8>(value10, 60));
    word0 = direct;
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done157;
    store<U32>(frame, 64, 0u);
    if (!(browserint(4614591u, 303300u, (frame + 64u)))) {
        word1 = load<U8>(4649505u, 0);
        goto done157;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done157:;
    if (!(word0 == (word1 & 1u))) {
    done156:;
        store<U64>(value10, 44, 13963410647915954176ull);
        store<U64>(value10, 52, 4759178907330019328ull);
        word0 = value10;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done159;
        store<U32>(frame, 48, 0u);
        if (!(browserint(4614591u, 303300u, (frame + 48u)))) {
            word1 = load<U8>(4649505u, 0);
            goto done159;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done159:;
        store<U8>(word0, 60, (word1 & 1u));
        direct = load<U32>(value10, 32);
        if (direct) {
            value5 = load<U32>(value10, 40);
            value7 = value5 + (direct * 240u);
            do {
                value6 = load<U32>(value5, 228);
                word0 = value6;
                if (word0 != 4294967295u) {
                    value8 = load<U32>(value5, 200);
                    if (value8) {
                        store<U32>(value8, 196, load<U32>(value5, 196));
                        goto done164;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value5) goto done164;
                    store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
                done164:;
                    direct = load<U32>(value5, 196);
                    if (direct) {
                        store<U32>(direct, 200, value8);
                    }
                    store<U64>(value5, 196, 0ull);
                    releasecanvasid(value6);
                    store<U32>(value5, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(value5, 196)) goto done3;
                if (load<U32>(value5, 200)) goto done3;
                if (load<U32>(clientmem::activehead, 0) == value5) goto done3;
                value5 = value5 + 240u;
                word0 = value5;
            } while (word0 != value7);
        }
        store<U32>(value13, 0, 0u);
    }
    if (!canvasview{canvas}.hasparent()) {
        value19 = canvasview{canvas}.d();
        value30 = canvasview{canvas}.c();
        value28 = canvasview{canvas}.b();
        real0 = canvasview{canvas}.a();
        goto done167;
    }
    value26 = load<F32>(canvas, 100) * 0.0f;
    value24 = load<F32>(canvas, 84);
    value20 = canvasview{canvas}.c();
    value25 = load<F32>(canvas, 92);
    value18 = canvasview{canvas}.d();
    value19 = value26 + ((value24 * value20) + (value25 * value18));
    value22 = load<F32>(canvas, 96) * 0.0f;
    value23 = load<F32>(canvas, 80);
    value21 = load<F32>(canvas, 88);
    value30 = value22 + ((value23 * value20) + (value21 * value18));
    value20 = canvasview{canvas}.a();
    value18 = canvasview{canvas}.b();
    value28 = value26 + ((value24 * value20) + (value25 * value18));
    real0 = value22 + ((value23 * value20) + (value21 * value18));
done167:;
    value21 = real0;
    real0 = load<F32>(value10, 52);
    real0 = real0 - load<F32>(value10, 44);
    value20 = __builtin_fabsf(value30);
    value18 = __builtin_fabsf(value28);
    value20 = U32(value18 < value20) ? value20 : value18;
    value19 = __builtin_fabsf(value19);
    value18 = __builtin_fabsf(value21);
    value18 = U32(value18 < value19) ? value19 : value18;
    value21 = U32(value18 < value20) ? value20 : value18;
    if ((real0 * value21) < 0.5f) goto done87;
    real1 = load<F32>(value10, 56);
    if ((value21 * (real1 - load<F32>(value10, 48))) < 0.5f) goto done87;
    value12 = U32(canvasview{canvas}.grayscale());
    value7 = load<U32>(value10, 40);
    value11 = load<U32>(value10, 32);
    direct = value7 + (value11 * 240u);
    value5 = value7;
    if (!value11) goto done170;
    do {
        if (load<U32>(value5, 228) == 4294967295u) goto done170;
        value5 = value5 + 240u;
        word0 = value5;
    } while (word0 != direct);
    value6 = direct;
    goto done169;
done170:;
    if (direct == value5) {
        value6 = value5;
        goto done169;
    }
    value9 = value5 + 240u;
    word1 = value9;
    if (direct == word1) {
        value6 = value5;
        goto done169;
    }
    value6 = value5;
    do {
        if (load<U32>(value5, 468) != 4294967295u) {
            if (value6 != value9) {
                value8 = load<U32>(value6, 228);
                word0 = value8;
                if (word0 != 4294967295u) {
                    value11 = load<U32>(value6, 200);
                    if (value11) {
                        store<U32>(value11, 196, load<U32>(value6, 196));
                        goto done178;
                    }
                    if (load<U32>(clientmem::activehead, 0) != value6) goto done178;
                    store<U32>(clientmem::activehead, 0, load<U32>(value6, 196));
                done178:;
                    value7 = load<U32>(value6, 196);
                    if (value7) {
                        store<U32>(value7, 200, value11);
                    }
                    store<U64>(value6, 196, 0ull);
                    releasecanvasid(value8);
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
    value11 = load<U32>(value10, 32);
    value7 = load<U32>(value10, 40);
done169:;
    value9 = value7 + (value11 * 240u);
    word1 = value9;
    if (value6 != word1) {
        value5 = value6;
        do {
            value8 = load<U32>(value5, 228);
            word0 = value8;
            if (word0 != 4294967295u) {
                value11 = load<U32>(value5, 200);
                if (value11) {
                    store<U32>(value11, 196, load<U32>(value5, 196));
                    goto done184;
                }
                if (load<U32>(clientmem::activehead, 0) != value5) goto done184;
                store<U32>(clientmem::activehead, 0, load<U32>(value5, 196));
            done184:;
                direct = load<U32>(value5, 196);
                if (direct) {
                    store<U32>(direct, 200, value11);
                }
                store<U64>(value5, 196, 0ull);
                releasecanvasid(value8);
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
    store<U32>(value10, 32, (sdiv<S32>((value6 - value7), 240u)));
    store<U64>(frame, 488, 0ull);
    store<U64>(frame, 480, 4575657221408423936ull);
    value8 = 0u;
    store<U16>(frame, 516, 0u);
    store<U64>(frame, 560, 4575657221408423936ull);
    store<U64>(frame, 544, 0ull);
    store<U64>(frame, 536, 4575657221408423936ull);
    store<U64>(frame, 508, 1065353216ull);
    store<U8>(frame, 504, 0u);
    store<U32>(frame, 500, 0u);
    store<U8>(frame, 496, 1u);
    store<U64>(frame, 472, 1065353216ull);
    store<U64>(frame, 464, 0ull);
    store<U64>(frame, 456, 4575657221408423936ull);
    store<U64>(frame, 448, 1065353216ull);
    store<U64>(frame, 552, 1065353216ull);
    store<U64>(frame, 528, 1065353216ull);
    store<U16>(frame, 524, 0u);
    store<U32>(frame, 520, 1092616192u);
    store<U64>(frame, 576, 0ull);
    store<U64>(frame, 568, 0ull);
    store<U16>(frame, 636, 256u);
    store<U8>(frame, 604, 0u);
    store<U32>(frame, 632, 1148846080u);
    store<U64>(frame, 584, 18446744073709551615ull);
    store<U64>(frame, 644, 0ull);
    store<U8>(frame, 640, 0u);
    store<U8>(frame, 625, 0u);
    store<U64>(frame, 616, 4607182418800017408ull);
    store<U32>(frame, 608, 0u);
    store<U8>(frame, 596, 0u);
    store<U8>(frame, 592, 0u);
    time_ms5 = clockms();
    store<U8>(frame, 684, value12);
    store<U64>(frame, 672, 18446744069414584321ull);
    store<U64>(frame, 664, 4294967296ull);
    store<F64>(frame, 656, time_ms5);
    store<F32>(frame, 680, value21);
    value34 = F64(value21);
    value33 = value34 * 1.1;
    direct = load<U32>(value10, 32);
    if (direct) {
        value5 = load<U32>(value10, 40);
        value6 = value5 + (direct * 240u);
        value19 = F32((value34 * 1.4286));
        value18 = F32((value34 * 0.8333));
        value7 = 0u;
        do {
            if (U32(load<U8>(value5, 236)) != value12) goto done190;
            value20 = load<F32>(value5, 232);
            real0 = value20;
            if (real0 < value18) goto done190;
            if (value19 < value20) goto done190;
            direct = U32(U32(value20 >= value21) ? U32(U32(value33 >= F64(value20)) ? 2u : 1u) : 0u);
            if (!value7) goto done191;
            if (S32(direct) > S32(value8)) goto done191;
            if (direct != value8) goto done190;
            if (!U32(value20 > load<F32>(value7, 232))) goto done190;
        done191:;
            value7 = value5;
            value8 = direct;
        done190:;
            value5 = value5 + 240u;
            word0 = value5;
        } while (word0 != value6);
        if (value7) goto done187;
    }
    value19 = F32(value33);
    store<F32>(frame, 680, value19);
    real0 = load<F32>(value10, 56);
    real0 = (real0 - load<F32>(value10, 48)) * value19;
    value18 = __builtin_ceilf(real0);
    real0 = value18;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done192;
    }
    word0 = 2147483648u;
done192:;
    direct = word0;
    value5 = U32(U32(S32(direct) > 1) ? word0 : 1u);
    value6 = frame + 448u;
    word0 = value6;
    real1 = load<F32>(value10, 52);
    real1 = (real1 - load<F32>(value10, 44)) * value19;
    value18 = __builtin_ceilf(real1);
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done194;
    }
    word1 = 2147483648u;
done194:;
    direct = word1;
    newcanvas(word0, U32(U32(S32(direct) > 1) ? word1 : 1u), value5);
    resetcanvas(value6);
    store<U8>(frame, 640, U32(load<U8>(frame, 684)));
    savecanvas(load<U32>(frame, 676));
    direct = copymemory(((frame + 256u) | 4u), value6, 184u);
    value18 = load<F32>(frame, 468);
    value23 = load<F32>(frame, 452);
    value21 = value23 * 0.0f;
    value20 = load<F32>(frame, 460);
    value19 = value20 * 0.0f;
    value26 = value18 + (value21 + value19);
    value18 = value18 * 0.0f;
    value28 = load<F32>(frame, 680);
    value29 = value18 + ((value23 * value28) + value19);
    value24 = -load<F32>(value10, 44);
    value27 = value18 + (value21 + (value28 * value20));
    value25 = load<F32>(value10, 48);
    store<F32>(frame, 468, (value26 + ((value29 * value24) - (value27 * value25))));
    store<U8>(frame, 496, 1u);
    value18 = load<F32>(frame, 464);
    value22 = load<F32>(frame, 448);
    value23 = value22 * 0.0f;
    value21 = load<F32>(frame, 456);
    value19 = value21 * 0.0f;
    value20 = value18 + (value23 + value19);
    value18 = value18 * 0.0f;
    value22 = value18 + ((value22 * value28) + value19);
    value21 = value18 + (value23 + (value28 * value21));
    store<F32>(frame, 464, (value20 + ((value22 * value24) - (value25 * value21))));
    value19 = value26 * 0.0f;
    store<F32>(frame, 460, (value19 + ((value29 * 0.0f) + value27)));
    value18 = value20 * 0.0f;
    store<F32>(frame, 456, (value18 + ((value22 * 0.0f) + value21)));
    store<F32>(frame, 452, (value19 + (value29 + (value27 * 0.0f))));
    store<F32>(frame, 448, (value18 + (value22 + (value21 * 0.0f))));
    petals2465(icon, value6);
    word0 = copymemory(value6, direct, 178u);
    beginpath(load<U32>(frame, 676));
    restorecanvas(load<U32>(frame, 676));
    browserhooks532(value13, value6);
    word0 = load<U32>(value10, 40);
    value7 = (word0 + (load<U32>(value10, 32) * 240u)) - 240u;
    direct = load<U32>(frame, 676);
    word0 = direct;
    if (word0 == 4294967295u) goto done187;
    value6 = load<U32>(frame, 648);
    if (value6) {
        store<U32>(value6, 196, load<U32>(frame, 644));
        goto done197;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 448u)) goto done197;
    value5 = load<U32>(frame, 644);
    store<U32>(clientmem::activehead, 0, value5);
    goto done196;
done197:;
    value5 = load<U32>(frame, 644);
done196:;
    if (value5) {
        store<U32>(value5, 200, value6);
    }
    store<U64>(frame, 644, 0ull);
    releasecanvasid(direct);
    store<U32>(frame, 676, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done187:;
    if (load<U32>(frame, 644)) goto done3;
    if (load<U32>(frame, 648)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 448u)) goto done3;
    value31 = load<F32>(value10, 44);
    value29 = load<F32>(value10, 52);
    value30 = load<F32>(value7, 232);
    value32 = load<F32>(value10, 48);
    value27 = load<F32>(value10, 56);
    canvasview{canvas}.setdirty(1u);
    value18 = canvasview{canvas}.translatey();
    value23 = canvasview{canvas}.b();
    value21 = value23 * 0.0f;
    value20 = canvasview{canvas}.d();
    value19 = value20 * 0.0f;
    value26 = value18 + (value21 + value19);
    value18 = value18 * 0.0f;
    value28 = value18 + (value23 + value19);
    value24 = value18 + (value21 + value20);
    value25 = value24 * 0.0f;
    canvasview{canvas}.settranslatey((value26 + ((value28 * 0.0f) + value25)));
    value18 = canvasview{canvas}.translatex();
    value22 = canvasview{canvas}.a();
    value21 = value22 * 0.0f;
    value20 = canvasview{canvas}.c();
    value19 = value20 * 0.0f;
    value23 = value18 + (value21 + value19);
    value18 = value18 * 0.0f;
    value22 = value18 + (value22 + value19);
    value21 = value18 + (value21 + value20);
    value20 = value21 * 0.0f;
    canvasview{canvas}.settranslatex((value23 + ((value22 * 0.0f) + value20)));
    value19 = value26 * 0.0f;
    canvasview{canvas}.setd((value19 + ((value28 * -0.0f) + value24)));
    value18 = value23 * 0.0f;
    canvasview{canvas}.setc((value18 + ((value22 * -0.0f) + value21)));
    canvasview{canvas}.setb((value19 + (value28 + value25)));
    canvasview{canvas}.seta((value18 + (value22 + value20)));
    value8 = canvasview{canvas}.composite();
    if (value8) {
        canvasview{canvas}.setcomposite(0u);
        setcomposite(canvasview{canvas}.id(), 0u);
    }
    value22 = value27 - value32;
    value23 = value30 * value22;
    value21 = value29 - value31;
    value20 = value21 * value30;
    if (canvasview{canvas}.tintalpha()) {
        store<U64>(frame, 488, 0ull);
        store<U64>(frame, 480, 4575657221408423936ull);
        value6 = 0u;
        store<U16>(frame, 516, 0u);
        store<U64>(frame, 560, 4575657221408423936ull);
        store<U64>(frame, 544, 0ull);
        store<U64>(frame, 536, 4575657221408423936ull);
        store<U64>(frame, 508, 1065353216ull);
        store<U8>(frame, 504, 0u);
        store<U32>(frame, 500, 0u);
        store<U8>(frame, 496, 1u);
        store<U64>(frame, 472, 1065353216ull);
        store<U64>(frame, 464, 0ull);
        store<U64>(frame, 456, 4575657221408423936ull);
        store<U64>(frame, 448, 1065353216ull);
        store<U64>(frame, 552, 1065353216ull);
        store<U64>(frame, 528, 1065353216ull);
        store<U16>(frame, 524, 0u);
        store<U32>(frame, 520, 1092616192u);
        store<U64>(frame, 576, 0ull);
        store<U64>(frame, 568, 0ull);
        store<U16>(frame, 636, 256u);
        store<U8>(frame, 604, 0u);
        store<U32>(frame, 632, 3212836864u);
        store<U64>(frame, 584, 18446744073709551615ull);
        store<U64>(frame, 644, 0ull);
        store<U8>(frame, 640, 0u);
        store<U8>(frame, 625, 0u);
        store<U64>(frame, 616, 4607182418800017408ull);
        store<U32>(frame, 608, 0u);
        store<U8>(frame, 596, 0u);
        store<U8>(frame, 592, 0u);
        time_ms6 = clockms();
        store<U64>(frame, 672, 18446744069414584321ull);
        store<U64>(frame, 664, 4294967296ull);
        store<F64>(frame, 656, time_ms6);
        value9 = 0u;
        if (load<U32>(value7, 228) != 4294967295u) {
            value9 = load<U32>(value7, 224);
            value6 = load<U32>(value7, 220);
        }
        direct = frame + 448u;
        newcanvas(direct, U32(U32(S32(value6) > 1) ? value6 : 1u), U32(U32(S32(value9) > 1) ? value9 : 1u));
        resetcanvas(direct);
        if (load<U32>(value7, 228) != 4294967295u) {
            applytransform((frame + 448u));
            word0 = load<U32>(frame, 676);
            drawcanvasorigin(word0, load<U32>(value7, 228));
            store<F64>(value7, 208, clockms());
        }
        if (U32(load<U8>(frame, 625)) != 2u) {
            store<U8>(frame, 625, 2u);
            setcomposite(load<U32>(frame, 676), 2u);
        }
        word0 = frame;
        direct = canvasview{canvas}.tintalpha();
        value33 = F64(direct) / 255.0;
        if (value33 != 1.0) {
            value33 = value33 * load<F64>(frame, 616);
            minimum2 = __builtin_wasm_min_f64(value33, 1.0);
            value33 = U32(value33 < 0.0) ? 0.0 : minimum2;
            store<F64>(frame, 616, value33);
            setopacity(load<U32>(frame, 676), F32(value33));
            word1 = canvasview{canvas}.tintalpha();
            goto done209;
        }
        word1 = direct;
    done209:;
        direct = word1 & 255u;
        if (direct) {
            value19 = F32((255.0 / F64(direct)));
            value18 = value19 * F32(U32(canvasview{canvas}.tintgreen()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real1 = value18;
            if (U32(real1 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done211;
            }
            word1 = 0u;
        done211:;
            word1 = word1 << 8;
            value18 = value19 * F32(U32(canvasview{canvas}.tintblue()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real2 = value18;
            if (U32(real2 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word2 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done213;
            }
            word2 = 0u;
        done213:;
            direct = word1 | (word2 << 16);
            value18 = value19 * F32(U32(canvasview{canvas}.tintred()));
            value18 = U32(value18 < 255.0f) ? value18 : 255.0f;
            real1 = value18;
            if (U32(real1 < 4294967296.0f) & U32(value18 >= 0.0f)) {
                word1 = __builtin_wasm_trunc_u_i32_f32(value18);
                goto done215;
            }
            word1 = 0u;
        done215:;
            word1 = word1 | direct;
            goto done210;
        }
        word1 = 0u;
    done210:;
        value5 = word1;
        direct = word1 >> 16;
        store<U8>(word0, 46, direct);
        store<U16>(frame, 256, value5);
        store<U16>(frame, 44, value5);
        store<U8>(frame, 258, direct);
        direct = frame + 448u;
        setfillcolor(direct, (frame + 44u));
        applytransform(direct);
        fillrect(load<U32>(frame, 676), 0.0f, 0.0f, F32(S32(value6)), F32(S32(value9)));
        if (load<U32>(frame, 676) == 4294967295u) goto done202;
        applytransform(canvas);
        word0 = canvasview{canvas}.id();
        drawcanvasregion(word0, load<U32>(frame, 676), 0.0f, 0.0f, value20, value23, value31, value32, value21, value22);
        store<F64>(frame, 656, clockms());
        direct = load<U32>(frame, 676);
        word0 = direct;
        if (word0 == 4294967295u) goto done202;
        value5 = load<U32>(frame, 648);
        if (value5) {
            store<U32>(value5, 196, load<U32>(frame, 644));
            goto done204;
        }
        if (load<U32>(clientmem::activehead, 0) != (frame + 448u)) goto done204;
        value6 = load<U32>(frame, 644);
        store<U32>(clientmem::activehead, 0, value6);
        goto done203;
    }
    if (load<U32>(value7, 228) == 4294967295u) goto done201;
    applytransform(canvas);
    word0 = canvasview{canvas}.id();
    drawcanvasregion(word0, load<U32>(value7, 228), 0.0f, 0.0f, value20, value23, value31, value32, value21, value22);
    store<F64>(value7, 208, clockms());
    goto done201;
done204:;
    value6 = load<U32>(frame, 644);
done203:;
    if (value6) {
        store<U32>(value6, 200, value5);
    }
    store<U64>(frame, 644, 0ull);
    releasecanvasid(direct);
    store<U32>(frame, 676, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done202:;
    if (load<U32>(frame, 644)) goto done3;
    if (load<U32>(frame, 648)) goto done3;
    if (load<U32>(clientmem::activehead, 0) == (frame + 448u)) goto done3;
done201:;
    if (U32(canvasview{canvas}.composite()) == value8) goto done87;
    canvasview{canvas}.setcomposite(value8);
    setcomposite(canvasview{canvas}.id(), value8);
done87:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 136));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 152));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 144));
    canvasview{canvas}.setdirty(1u);
    if (!load<U8>(icon, 8)) goto done219;
    if (!load<U8>(icon, 0)) goto done219;
    if (!load<U8>(icon, 28)) {
        value30 = load<F32>(icon, 4);
        value35 = F64(value30);
        goto done220;
    }
    store<U8>(icon, 28, 0u);
    if (load<U8>(6553280u, 0)) {
        value5 = load<U32>(6553276u, 0);
        goto done222;
    }
    buffers386((frame + 448u), 55834970481ull);
    word0 = 6553276u;
    if (!load<U8>(frame, 452)) {
        store<U32>(frame, 36, 395633u);
        store<U32>(frame, 32, 13u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done224;
    }
    word1 = load<U32>(frame, 448);
done224:;
    value5 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6553280u, 0, 1u);
done222:;
    direct = U32(load<U16>(icon, 8));
    store<U8>(frame, 456, 15u);
    store<U16>(frame, 448, direct);
    formatlabel((frame + 256u), value5, ((U64((frame + 448u))) | 4294967296ull), 1u);
    value8 = icon + 64u;
    value37 = load<U64>(frame, 256);
    value7 = U32(value37);
    word0 = load<U32>(icon, 68);
    direct = load<U8>(icon, 75);
    value5 = S32(S8(direct)) < 0;
    value6 = value5 ? word0 : direct;
    word0 = value6;
    direct = U32((value37 >> (32ull & 63)));
    word1 = direct;
    if (word0 == word1) {
        if (!value6) goto done226;
        word0 = load<U32>(value8, 0);
        if (!(comparebytes((value5 ? word0 : value8), value7, value6))) goto done226;
    }
    if (load<U8>(icon, 48)) {
        store<U8>(icon, 48, 0u);
    }
    if (load<U8>(icon, 60)) {
        store<U8>(icon, 60, 0u);
    }
    assigntextbytes(value8, value7, direct);
done226:;
    direct = icon + 44u;
    value28 = load<F32>(icon, 88);
    value30 = load<F32>(icon, 4);
    value19 = 14.0f;
    do {
        value18 = (value30 * value19) / 70.0f;
        real1 = value18;
        if (value28 == real1) goto done231;
        store<F32>(icon, 88, value18);
        if (load<U8>(icon, 48)) {
            store<U8>(icon, 48, 0u);
        }
        if (!load<U8>(icon, 60)) goto done231;
        store<U8>(icon, 60, 0u);
    done231:;
        value18 = paths389(direct);
        value30 = load<F32>(icon, 4);
        value35 = F64(value30);
        value33 = value35 * 0.85;
        decimal0 = value33;
        real1 = value18;
        value28 = load<F32>(icon, 88);
        value18 = value28 * load<F32>(icon, 84);
        value18 = value18 + value18;
        real2 = value18;
        if (__builtin_fabsf(real2) < 2147483648.0f) {
            word2 = __builtin_wasm_trunc_s_i32_f32(value18);
            goto done233;
        }
        word2 = 2147483648u;
    done233:;
        if (decimal0 > (F64((real1 + (F32(S32((word2 << 1)))))))) goto done220;
        value19 = value19 + -1.0f;
        real0 = value19;
    } while (real0 >= 6.0f);
done220:;
    direct = icon + 44u;
    value25 = paths389(direct);
    value22 = load<F32>(icon, 84);
    value29 = load<F32>(icon, 88);
    canvasview{canvas}.savetransform(frame, 448);
    canvasview{canvas}.setdirty(1u);
    value23 = canvasview{canvas}.translatex();
    value18 = value23 * 0.0f;
    canvasa3 = canvasview{canvas}.a();
    value19 = canvasview{canvas}.c();
    canvasview{canvas}.seta((value18 + (canvasa3 + (value19 * 0.0f))));
    canvasview{canvas}.setc((value18 + (value19 + (canvasa3 * 0.0f))));
    value21 = canvasview{canvas}.translatey();
    value18 = value21 * 0.0f;
    value26 = canvasview{canvas}.b();
    value24 = canvasview{canvas}.d();
    canvasview{canvas}.setb((value18 + (value26 + (value24 * 0.0f))));
    canvasview{canvas}.setd((value18 + (value24 + (value26 * 0.0f))));
    value20 = F32(((F64((F32(((F64((value30 * 0.5f))) + ((value35 * -18.0) / 70.0)))))) + ((F64((F32((F64(value29) * -1.4))))) * 0.5)));
    value19 = value19 * value20;
    word0 = canvas;
    real1 = value23;
    real2 = canvasa3;
    decimal3 = 0.0;
    real4 = value25;
    value18 = value29 * value22;
    value18 = value18 + value18;
    real5 = value18;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done235;
    }
    word5 = 2147483648u;
done235:;
    value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value18) + value19)));
    canvasview{canvas}.settranslatey((value21 + ((value26 * value18) + (value24 * value20))));
    paths401(direct, canvas);
    canvasview{canvas}.restoretransform(frame, 448);
    canvasview{canvas}.setdirty(1u);
done219:;
    value18 = renderer::petal::advancechannel(icon, 204, load<U8>(icon, 16) != 0, elapsed,
    (-0.013388613078852581));
    if (!(F64(value18) > 0.0001)) goto branch238;
    canvasview{canvas}.savetransform(frame, 256);
    value18 = canvasview{canvas}.translatex();
    value23 = canvasview{canvas}.a();
    value21 = value23 * 0.0f;
    value20 = canvasview{canvas}.c();
    value19 = value20 * 0.0f;
    value27 = value18 + (value21 + value19);
    value26 = value27 * 0.0f;
    value18 = value18 * 0.0f;
    value29 = load<F32>(icon, 4) / 70.0f;
    value24 = value18 + ((value23 * value29) + value19);
    value30 = value18 + (value21 + (value29 * value20));
    value28 = value26 + (value24 + (value30 * 0.0f));
    canvasview{canvas}.seta(value28);
    value19 = canvasview{canvas}.translatey();
    canvasb2 = canvasview{canvas}.b();
    value22 = canvasb2 * 0.0f;
    value23 = canvasview{canvas}.d();
    value18 = value23 * 0.0f;
    value21 = value19 + (value22 + value18);
    value20 = value21 * 0.0f;
    value19 = value19 * 0.0f;
    value18 = value19 + ((canvasb2 * value29) + value18);
    value23 = value19 + (value22 + (value29 * value23));
    value29 = value20 + (value18 + (value23 * 0.0f));
    canvasview{canvas}.setb(value29);
    value19 = value24 * 0.0f;
    value24 = value26 + (value19 + value30);
    canvasview{canvas}.setc(value24);
    value18 = value18 * 0.0f;
    value25 = value20 + (value18 + value23);
    canvasview{canvas}.setd(value25);
    value22 = value27 + (value19 + (value30 * -32.08333206176758f));
    canvasview{canvas}.settranslatex(value22);
    value19 = value21 + (value18 + (value23 * -32.08333206176758f));
    canvasview{canvas}.settranslatey(value19);
    value26 = load<F32>(icon, 204);
    canvasview{canvas}.setdirty(1u);
    value18 = value29 * 0.0f;
    value23 = value25 * 0.0f;
    canvasview{canvas}.settranslatey((value19 + (value18 + value23)));
    value21 = value28 * 0.0f;
    value20 = value24 * 0.0f;
    canvasview{canvas}.settranslatex((value22 + (value21 + value20)));
    value19 = value19 * 0.0f;
    canvasview{canvas}.setd((value19 + (value18 + (value25 * value26))));
    value18 = value22 * 0.0f;
    canvasview{canvas}.setc((value18 + (value21 + (value24 * value26))));
    canvasview{canvas}.setb((value19 + ((value29 * value26) + value23)));
    canvasview{canvas}.seta((value18 + ((value28 * value26) + value20)));
    if (!load<U8>(icon, 16)) goto done239;
    direct = frame + 448u;
    localization637(direct, 64u, F64(load<U32>(icon, 12)));
    value6 = icon + 176u;
    value5 = textlength(direct);
    word1 = load<U32>(icon, 180);
    direct = load<U8>(icon, 187);
    word0 = value5 == U32(U32(S32(S8(direct)) < 0) ? word1 : direct);
    if (!(!word0)) {
        if (!(comparetextbytes(value6, (frame + 448u), value5))) goto done239;
    }
    if (load<U8>(icon, 160)) {
        store<U8>(icon, 160, 0u);
    }
    if (load<U8>(icon, 172)) {
        store<U8>(icon, 172, 0u);
    }
    assignterminatedtext(value6, (frame + 448u));
done239:;
    value6 = icon + 156u;
    if (load<F32>(icon, 200) == 14.0f) goto done243;
    store<U32>(icon, 200, 1096810496u);
    if (load<U8>(icon, 160)) {
        store<U8>(icon, 160, 0u);
    }
    if (!load<U8>(icon, 172)) goto done243;
    store<U8>(icon, 172, 0u);
done243:;
    value19 = 44.0f;
    real0 = paths389(value6);
    value20 = load<F32>(icon, 200);
    value18 = value20 * load<F32>(icon, 196);
    value18 = value18 + value18;
    real1 = value18;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done246;
    }
    word1 = 2147483648u;
done246:;
    value18 = real0 + (F32(S32((word1 << 1))));
    real0 = value18;
    if (!U32(real0 > 44.0f)) {
        value19 = value18;
        goto done245;
    }
    value18 = 616.0f / value18;
    real1 = value18;
    if (value20 == real1) goto done245;
    store<F32>(icon, 200, value18);
    if (load<U8>(icon, 160)) {
        store<U8>(icon, 160, 0u);
    }
    if (!load<U8>(icon, 172)) goto done245;
    store<U8>(icon, 172, 0u);
done245:;
    word0 = frame;
    value5 = U32(load<U8>(icon, 9)) * 3u;
    decimal1 = (F64(U32(load<U8>((value5 + 4423010u), 0u)))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done250;
    }
    word1 = 0u;
done250:;
    direct = word1;
    store<U8>(word0, 30, word1);
    word0 = frame;
    decimal1 = (F64(U32(load<U8>((value5 + 4423009u), 0u)))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done252;
    }
    word1 = 0u;
done252:;
    store<U8>(word0, 129, word1);
    word0 = frame;
    decimal1 = (F64(U32(load<U8>((value5 + 4423008u), 0u)))) / 255.0;
    value33 = __builtin_sqrt(decimal1) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done254;
    }
    word1 = 0u;
done254:;
    store<U8>(word0, 128, word1);
    store<U8>(frame, 130, direct);
    store<U16>(frame, 28, U32(load<U16>(frame, 128)));
    setstrokecolor(canvas, (frame + 28u));
    canvasview{canvas}.setlinewidthbits(1098907648u);
    setlinewidth(canvasview{canvas}.id(), 16.0f);
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    value18 = value19 * 0.5f;
    movepath(canvasview{canvas}.id(), (4.0f - value18), 0.0f);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), (value18 + -4.0f), 0.0f);
    applytransform(canvas);
    strokepath(canvasview{canvas}.id());
    value25 = paths389(value6);
    value22 = load<F32>(icon, 196);
    value29 = load<F32>(icon, 200);
    canvasview{canvas}.setdirty(1u);
    value23 = canvasview{canvas}.translatey();
    value19 = value23 * 0.0f;
    canvasb3 = canvasview{canvas}.b();
    value20 = canvasview{canvas}.d();
    canvasview{canvas}.setd((value19 + ((canvasb3 * 0.0f) + value20)));
    value21 = canvasview{canvas}.translatex();
    value18 = value21 * 0.0f;
    value26 = canvasview{canvas}.a();
    value24 = canvasview{canvas}.c();
    canvasview{canvas}.setc((value18 + ((value26 * 0.0f) + value24)));
    canvasview{canvas}.setb((value19 + (canvasb3 + (value20 * 0.0f))));
    canvasview{canvas}.seta((value18 + (value26 + (value24 * 0.0f))));
    real0 = value20;
    value20 = F32((((F64((F32((F64(value29) * -1.4))))) * 0.5) + 0.0));
    value19 = real0 * value20;
    word0 = canvas;
    real1 = value23;
    real2 = canvasb3;
    decimal3 = 0.0;
    real4 = value25;
    value18 = value29 * value22;
    value18 = value18 + value18;
    real5 = value18;
    if (__builtin_fabsf(real5) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value18);
        goto done257;
    }
    word5 = 2147483648u;
done257:;
    value18 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 20, (real1 + ((real2 * value18) + value19)));
    canvasview{canvas}.settranslatex((value21 + ((value26 * value18) + (value24 * value20))));
    paths401(value6, canvas);
    canvasview{canvas}.restoretransform(frame, 256);
    canvasview{canvas}.setdirty(1u);
branch238:;
    renderer::petal::drawcount(frame, icon, canvas, elapsed);
    renderer::petal::drawupperoverlay(icon, canvas, elapsed);
    canvasview{canvas}.setmatrixab(load<U64>(frame, 160));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 176));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 168));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 688);
    return;
done3:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

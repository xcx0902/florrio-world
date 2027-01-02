#include "functions.hpp"

// 世界繪製共用類型：worm

// 原函式 7504
void artworm(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 word0, word1, word2, word3;
    U32 canvasid;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F32 canvasa;
    F32 canvasc;
    F32 canvasb;
    F32 canvasd;
    F32 canvasb2;
    F32 canvasd2;
    F32 canvastranslatex;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvasa3;
    F32 canvasb3;
    F32 canvasc3;
    F32 canvasparenta;
    F32 canvasparentc;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 canvasd3;
    F32 canvasparenttranslatex;
    F32 canvasparenttranslatey;
    F32 canvasparentb;
    F32 canvasparentd;
    F32 value28 = 0, value29 = 0, value30 = 0, real0;
    F32 canvastranslatex2;
    F32 canvastranslatey;
    F32 real2, real1, real3, real4, real5;
    F64 value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0, value38 = 0;
    F64 time_ms;
    F64 value39 = 0, value40 = 0, decimal1, decimal2, decimal3, decimal4;
    F64 maximum;
    frame = clientmem::pushframe(2016);
    word1 = load<U32>(body, 0);
    word1 = load<U32>(word1, 48);
    value16 = reinterpret_cast<F32(*)(U32)>(word1)(body);
    canvasview{canvas}.savetransform(frame, 936);
    value33 = F64(elapsed);
    store<F64>(body, 8, (load<F64>(body, 8) + value33));
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        elapsed = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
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
    value18 = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value19 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value21 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((value18 + (value19 + value21)));
    value18 = value18 * 0.0f;
    canvasview{canvas}.setc((value18 + (value19 + (elapsed * canvasc))));
    canvasview{canvas}.seta((value18 + ((canvasa * elapsed) + value21)));
    value18 = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value19 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value21 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((value18 + (value19 + value21)));
    value18 = value18 * 0.0f;
    canvasview{canvas}.setd((value18 + (value19 + (elapsed * canvasd))));
    canvasview{canvas}.setb((value18 + ((canvasb * elapsed) + value21)));
    if (entity) {
        value5 = frame + 1392u;
        value6 = entities::entityview{entity}.flash();
        composeflash(value5, value6);
        value7 = U32(load<U8>(frame, 1392));
        value9 = U32(load<U8>(frame, 1393));
        value11 = U32(load<U8>(frame, 1394));
        value10 = U32(load<U8>(frame, 1395));
        composeflash(value5, value6);
        value12 = U32(load<U8>(frame, 1392));
        value13 = U32(load<U8>(frame, 1393));
        value14 = U32(load<U8>(frame, 1394));
        value8 = U32(load<U8>(frame, 1395));
        value34 = clockms();
        value17 = load<F32>(body, 24);
        value35 = load<F64>(body, 16);
        value33 = expmone((value33 * -0.013388613078852581));
        elapsed = 1.0f - (F32((F64(value10) / 255.0)));
        value18 = ((elapsed * 0.0235294122248888f) + (F32((F64(value11) / 255.0)))) * 255.0f;
        real0 = value18;
        if (U32(real0 < 4294967296.0f) & U32(value18 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value18);
            goto done7;
        }
        word0 = 0u;
    done7:;
        value5 = word0;
        value34 = value34 - value35;
        value18 = ((elapsed * 0.21176470816135406f) + (F32((F64(value9) / 255.0)))) * 255.0f;
        real0 = value18;
        if (U32(real0 < 4294967296.0f) & U32(value18 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value18);
            goto done9;
        }
        word0 = 0u;
    done9:;
        value6 = word0;
        value35 = -value33;
        value9 = U32(value34 < 1050.0);
        elapsed = ((elapsed * 0.3607843220233917f) + (F32((F64(value7) / 255.0)))) * 255.0f;
        real0 = elapsed;
        if (U32(real0 < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done11;
        }
        word0 = 0u;
    done11:;
        value7 = word0;
        value10 = U32(value33 > 0.0);
        value34 = __builtin_wasm_min_f64(value35, 1.0);
        value35 = value9 ? 1.0 : 0.0;
        value33 = F64(value17);
        value18 = 1.0f - (F32((F64(value8) / 255.0)));
        value17 = value18 * 0.0f;
        elapsed = (value17 + (F32((F64(value14) / 255.0)))) * 255.0f;
        real0 = elapsed;
        if (U32(real0 < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done13;
        }
        word0 = 0u;
    done13:;
        value11 = word0;
        value34 = value10 ? 0.0 : value34;
        value36 = value35 - value33;
        elapsed = (value17 + (F32((F64(value13) / 255.0)))) * 255.0f;
        real0 = elapsed;
        if (U32(real0 < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done15;
        }
        word0 = 0u;
    done15:;
        value13 = word0;
        value36 = value36 * value34;
        value9 = U32(value34 > 0.0);
        elapsed = ((value18 * 0.1411764770746231f) + (F32((F64(value12) / 255.0)))) * 255.0f;
        real0 = elapsed;
        if (U32(real0 < 4294967296.0f) & U32(elapsed >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
            goto done17;
        }
        word0 = 0u;
    done17:;
        value10 = word0;
        value34 = value36 + value33;
        if (!value9) goto done19;
        if (value33 != value34) goto done19;
        value34 = nextfloat(value33, value35);
    done19:;
        elapsed = F32(value34);
        store<F32>(body, 24, elapsed);
        canvasview{canvas}.setdirty(1u);
        value18 = canvasview{canvas}.translatey();
        canvasb2 = canvasview{canvas}.b();
        value19 = canvasb2 * 0.0f;
        canvasd2 = canvasview{canvas}.d();
        value21 = canvasd2 * 0.0f;
        value23 = value18 + (value19 + value21);
        value22 = value18 * 0.0f;
        value18 = value16 / 33.0f;
        elapsed = ((1.0f - value18) * elapsed) + value18;
        value18 = value22 + ((canvasb2 * elapsed) + value21);
        value16 = value22 + (value19 + (elapsed * canvasd2));
        canvasview{canvas}.settranslatey((value23 + ((value18 * 0.0f) + (value16 * 0.0f))));
        canvastranslatex = canvasview{canvas}.translatex();
        canvasa2 = canvasview{canvas}.a();
        value20 = canvasa2 * 0.0f;
        canvasc2 = canvasview{canvas}.c();
        value22 = canvasc2 * 0.0f;
        value24 = canvastranslatex + (value20 + value22);
        value25 = canvastranslatex * 0.0f;
        value17 = value25 + ((canvasa2 * elapsed) + value22);
        elapsed = value25 + (value20 + (elapsed * canvasc2));
        canvasview{canvas}.settranslatex((value24 + ((value17 * 0.0f) + (elapsed * 0.0f))));
        value19 = value23 * 0.0f;
        canvasview{canvas}.setd((value19 + ((value16 * 6.123234e-17f) - value18)));
        value20 = value24 * 0.0f;
        canvasview{canvas}.setc((value20 + ((elapsed * 6.123234e-17f) - value17)));
        canvasview{canvas}.setb((value19 + ((value18 * 6.123234e-17f) + value16)));
        canvasview{canvas}.seta((value20 + ((value17 * 6.123234e-17f) + elapsed)));
        goto done5;
    }
    store<U32>(body, 24, 1065353216u);
    value5 = 6u;
    value6 = 54u;
    value7 = 92u;
    value10 = 36u;
done5:;
    word0 = frame;
    value33 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done20;
    }
    word1 = 0u;
done20:;
    value9 = word1;
    store<U8>(word0, 30, word1);
    word0 = frame;
    value33 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done22;
    }
    word1 = 0u;
done22:;
    value12 = word1;
    store<U8>(word0, 929, word1);
    word0 = frame;
    value33 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value33 = values379(((value33 * value33) * 255.0));
    if (U32(value33 < 4294967296.0) & U32(value33 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value33);
        goto done24;
    }
    word1 = 0u;
done24:;
    value14 = word1;
    store<U8>(word0, 928, word1);
    store<U8>(frame, 930, value9);
    store<U16>(frame, 28, U32(load<U16>(frame, 928)));
    setfillcolor(canvas, (frame + 28u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 33.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 26, value5);
    store<U8>(frame, 921, value6);
    store<U8>(frame, 920, value7);
    store<U8>(frame, 922, value5);
    store<U16>(frame, 24, U32(load<U16>(frame, 920)));
    setfillcolor(canvas, (frame + 24u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 30.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 22, value9);
    store<U8>(frame, 913, value12);
    store<U8>(frame, 912, value14);
    store<U8>(frame, 914, value9);
    store<U16>(frame, 20, U32(load<U16>(frame, 912)));
    setfillcolor(canvas, (frame + 20u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 0.0f, 0.0f, 27.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    value18 = load<F32>(body, 24);
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), -25.0f, 0.0f);
    applytransform(canvas);
    elapsed = value18 * -30.0f;
    bezierpath(canvasview{canvas}.id(), -25.0f, elapsed, 25.0f, elapsed, 25.0f, 0.0f);
    applytransform(canvas);
    value18 = value18 * 30.0f;
    bezierpath(canvasview{canvas}.id(), 25.0f, value18, -25.0f, value18, -25.0f, 0.0f);
    closepath(canvasview{canvas}.id());
    store<U8>(frame, 18, value11);
    store<U8>(frame, 905, value13);
    store<U8>(frame, 904, value10);
    store<U8>(frame, 906, value11);
    store<U16>(frame, 16, U32(load<U16>(frame, 904)));
    setfillcolor(canvas, (frame + 16u));
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 878, 0u);
    store<U32>(frame, 848, (frame + 784u));
    body = frame + 772u;
    store<U32>(body, 0, (frame + 740u));
    store<U64>(frame, 852, 137438953472ull);
    store<U64>(frame, 776, 274877906944ull);
    store<U8>(frame, 896, 0u);
    store<U8>(frame, 888, 0u);
    store<U64>(frame, 864, 4ull);
    store<U16>(frame, 860, 0u);
    store<U64>(frame, 732, 274877906944ull);
    store<U16>(frame, 876, 0u);
    store<U8>(frame, 892, 0u);
    store<U8>(frame, 880, 0u);
    store<U32>(frame, 872, 4294967295u);
    store<U32>(frame, 872, 0u);
    store<U32>(frame, 728, (frame + 472u));
    store<U64>(frame, 1392, 3251109888ull);
    value6 = frame + 728u;
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 0u);
    browserhooks380(body, (frame + 960u));
    if (((U32(load<U8>(frame, 876)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 876, 0u);
    }
    store<U32>(frame, 864, 4u);
    if (load<U8>(frame, 888)) {
        value5 = load<U32>(frame, 880);
        if (!value5) goto done28;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done28;
        indirect371((value5 + 4u));
        freeblock(value5);
    done28:;
        store<U8>(frame, 888, 0u);
    }
    if (load<U8>(frame, 896)) {
        value5 = load<U32>(frame, 892);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 892, 4294967295u);
        }
        store<U8>(frame, 896, 0u);
    }
    recordwriters387((frame + 472u));
    value5 = browserhooks421(value6, 3u);
    store<U64>(value5, 16, 1103626240ull);
    store<F32>(value5, 4, elapsed);
    store<U32>(value5, 0, 3251109888u);
    store<U64>(value5, 8, ((U64(U32(__builtin_bit_cast(U32, elapsed))) << (32ull & 63)) | 1103626240ull));
    store<U8>(frame, 1392, 4u);
    browserhooks380(body, (frame + 1392u));
    store<U32>(frame, 868, (load<U32>(frame, 868) | 8u));
    if (load<U8>(frame, 888)) {
        value5 = load<U32>(frame, 880);
        if (!value5) goto done32;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done32;
        indirect371((value5 + 4u));
        freeblock(value5);
    done32:;
        store<U8>(frame, 888, 0u);
    }
    if (load<U8>(frame, 896)) {
        value5 = load<U32>(frame, 892);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 892, 4294967295u);
        }
        store<U8>(frame, 896, 0u);
    }
    store<U64>(frame, 1392, 4751297607989198848ull);
    recordwriters387((frame + 472u));
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 1u);
    browserhooks380(body, (frame + 960u));
    store<U32>(frame, 868, (load<U32>(frame, 868) | 1u));
    if (load<U8>(frame, 888)) {
        value5 = load<U32>(frame, 880);
        if (!value5) goto done36;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done36;
        indirect371((value5 + 4u));
        freeblock(value5);
    done36:;
        store<U8>(frame, 888, 0u);
    }
    if (load<U8>(frame, 896)) {
        value5 = load<U32>(frame, 892);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 892, 4294967295u);
        }
        store<U8>(frame, 896, 0u);
    }
    store<U64>(frame, 1392, 4751297610136682496ull);
    recordwriters387((frame + 472u));
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 1u);
    browserhooks380(body, (frame + 960u));
    store<U32>(frame, 868, (load<U32>(frame, 868) | 1u));
    if (load<U8>(frame, 888)) {
        value5 = load<U32>(frame, 880);
        if (!value5) goto done40;
        value6 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value6 - 1u));
        if (value6 != 1u) goto done40;
        indirect371((value5 + 4u));
        freeblock(value5);
    done40:;
        store<U8>(frame, 888, 0u);
    }
    if (load<U8>(frame, 896)) {
        value5 = load<U32>(frame, 892);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 892, 4294967295u);
        }
        store<U8>(frame, 896, 0u);
    }
    value5 = load<U32>(frame, 776);
    if (!value5) goto done43;
    word0 = (value5 + load<U32>(frame, 772)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done43;
    recordwriters387((frame + 472u));
    store<U8>(frame, 1392, 5u);
    browserhooks380(body, (frame + 1392u));
done43:;
    if (load<U8>(frame, 888)) {
        body = load<U32>(frame, 880);
        if (!body) goto done45;
        value5 = load<U32>(body, 0);
        store<U32>(body, 0, (value5 - 1u));
        if (value5 != 1u) goto done45;
        indirect371((body + 4u));
        freeblock(body);
    done45:;
        store<U8>(frame, 888, 0u);
    }
    if (load<U8>(frame, 896)) {
        body = load<U32>(frame, 892);
        if (body != 4294967295u) {
            releasepathid(body);
            store<U32>(frame, 892, 4294967295u);
        }
        store<U8>(frame, 896, 0u);
    }
    store<U8>(frame, 446, 0u);
    store<U32>(frame, 416, (frame + 352u));
    body = frame + 340u;
    store<U32>(body, 0, (frame + 308u));
    store<U64>(frame, 420, 137438953472ull);
    store<U64>(frame, 344, 274877906944ull);
    store<U8>(frame, 464, 0u);
    store<U8>(frame, 456, 0u);
    store<U64>(frame, 432, 4ull);
    store<U16>(frame, 428, 0u);
    store<U64>(frame, 300, 274877906944ull);
    store<U16>(frame, 444, 0u);
    store<U8>(frame, 460, 0u);
    store<U8>(frame, 448, 0u);
    store<U32>(frame, 440, 4294967295u);
    store<U32>(frame, 440, 0u);
    store<U32>(frame, 296, (frame + 40u));
    store<U64>(frame, 1392, 1103626240ull);
    value6 = frame + 296u;
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 0u);
    browserhooks380(body, (frame + 960u));
    if (((U32(load<U8>(frame, 444)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 444, 0u);
    }
    store<U32>(frame, 432, 4u);
    if (load<U8>(frame, 456)) {
        value5 = load<U32>(frame, 448);
        if (!value5) goto done50;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done50;
        indirect371((value5 + 4u));
        freeblock(value5);
    done50:;
        store<U8>(frame, 456, 0u);
    }
    if (load<U8>(frame, 464)) {
        value5 = load<U32>(frame, 460);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 460, 4294967295u);
        }
        store<U8>(frame, 464, 0u);
    }
    recordwriters387((frame + 40u));
    value5 = browserhooks421(value6, 3u);
    store<U64>(value5, 16, 3251109888ull);
    store<F32>(value5, 4, value18);
    store<U32>(value5, 0, 1103626240u);
    store<U64>(value5, 8, ((U64(U32(__builtin_bit_cast(U32, value18))) << (32ull & 63)) | 3251109888ull));
    store<U8>(frame, 1392, 4u);
    browserhooks380(body, (frame + 1392u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 8u));
    if (load<U8>(frame, 456)) {
        value5 = load<U32>(frame, 448);
        if (!value5) goto done54;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done54;
        indirect371((value5 + 4u));
        freeblock(value5);
    done54:;
        store<U8>(frame, 456, 0u);
    }
    if (load<U8>(frame, 464)) {
        value5 = load<U32>(frame, 460);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 460, 4294967295u);
        }
        store<U8>(frame, 464, 0u);
    }
    store<U64>(frame, 1392, 13974669646991458304ull);
    recordwriters387((frame + 40u));
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 1u);
    browserhooks380(body, (frame + 960u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    if (load<U8>(frame, 456)) {
        value5 = load<U32>(frame, 448);
        if (!value5) goto done58;
        value7 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value7 - 1u));
        if (value7 != 1u) goto done58;
        indirect371((value5 + 4u));
        freeblock(value5);
    done58:;
        store<U8>(frame, 456, 0u);
    }
    if (load<U8>(frame, 464)) {
        value5 = load<U32>(frame, 460);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 460, 4294967295u);
        }
        store<U8>(frame, 464, 0u);
    }
    store<U64>(frame, 1392, 13974669644843974656ull);
    recordwriters387((frame + 40u));
    browserhooks395(value6, (frame + 1392u));
    store<U8>(frame, 960, 1u);
    browserhooks380(body, (frame + 960u));
    store<U32>(frame, 436, (load<U32>(frame, 436) | 1u));
    if (load<U8>(frame, 456)) {
        value5 = load<U32>(frame, 448);
        if (!value5) goto done62;
        value6 = load<U32>(value5, 0);
        store<U32>(value5, 0, (value6 - 1u));
        if (value6 != 1u) goto done62;
        indirect371((value5 + 4u));
        freeblock(value5);
    done62:;
        store<U8>(frame, 456, 0u);
    }
    if (load<U8>(frame, 464)) {
        value5 = load<U32>(frame, 460);
        if (value5 != 4294967295u) {
            releasepathid(value5);
            store<U32>(frame, 460, 4294967295u);
        }
        store<U8>(frame, 464, 0u);
    }
    value5 = load<U32>(frame, 344);
    if (!value5) goto done65;
    word0 = (value5 + load<U32>(frame, 340)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done65;
    recordwriters387((frame + 40u));
    store<U8>(frame, 1392, 5u);
    browserhooks380(body, (frame + 1392u));
done65:;
    if (load<U8>(frame, 456)) {
        body = load<U32>(frame, 448);
        if (!body) goto done67;
        value5 = load<U32>(body, 0);
        store<U32>(body, 0, (value5 - 1u));
        if (value5 != 1u) goto done67;
        indirect371((body + 4u));
        freeblock(body);
    done67:;
        store<U8>(frame, 456, 0u);
    }
    if (load<U8>(frame, 464)) {
        body = load<U32>(frame, 460);
        if (body != 4294967295u) {
            releasepathid(body);
            store<U32>(frame, 460, 4294967295u);
        }
        store<U8>(frame, 464, 0u);
    }
    store<U8>(frame, 14, 237u);
    store<U8>(frame, 34, 237u);
    store<U16>(frame, 32, 64255u);
    store<U16>(frame, 12, 64255u);
    setfillcolor(canvas, (frame + 12u));
    if (entity) {
        body = entities::entityview{entity}.handle();
        value6 = (body & 32767u) ^ (body >> 15);
        if (value6) goto done70;
    }
    value6 = 1u;
done70:;
    do {
        body = udiv(value6, 44488u);
        entity = ((body * 4294922808u) + value6) * 48271u;
        body = body * 3399u;
        value6 = U32(U32(entity < body) ? 2147483647u : 0u) + (entity - body);
        body = value6 - 1u;
        word0 = body;
    } while (word0 > 2147483639u);
    value7 = canvas + 24u;
    value12 = frame + 1704u;
    value9 = frame + 1692u;
    value13 = frame + 1660u;
    value11 = frame + 1648u;
    value10 = frame + 1928u;
    value14 = (body & 7u) + 6u;
    body = 0u;
repeat73:;
    store<U8>(frame, 1798, 0u);
    store<U32>(frame, 1768, value12);
    store<U32>(frame, 1692, value13);
    store<U64>(frame, 1784, 4ull);
    store<U16>(frame, 1780, 0u);
    store<U64>(frame, 1772, 137438953472ull);
    store<U64>(frame, 1696, 274877906944ull);
    store<U64>(frame, 1652, 274877906944ull);
    store<U16>(frame, 1796, 0u);
    store<U8>(frame, 1816, 0u);
    store<U8>(frame, 1812, 0u);
    store<U8>(frame, 1808, 0u);
    store<U8>(frame, 1800, 0u);
    store<U32>(frame, 1792, 4294967295u);
    store<U32>(frame, 1792, 0u);
    store<U32>(frame, 1648, (frame + 1392u));
    store<U32>(frame, 960, 0u);
    entity = udiv(value6, 44488u);
    value5 = ((entity * 4294922808u) + value6) * 48271u;
    entity = entity * 3399u;
    value5 = U32(U32(value5 < entity) ? 2147483647u : 0u) + (value5 - entity);
    entity = udiv(value5, 44488u);
    value6 = ((entity * 4294922808u) + value5) * 48271u;
    entity = entity * 3399u;
    value6 = U32(U32(value6 < entity) ? 2147483647u : 0u) + (value6 - entity);
    value16 = (((F32((value6 - 1u))) * 4.656613e-10f) * 7.0f) + 5.0f;
    store<F32>(frame, 964, (value16 * -0.5f));
    browserhooks395(value11, (frame + 960u));
    store<U8>(frame, 1912, 0u);
    browserhooks380(value9, (frame + 1912u));
    if (((U32(load<U8>(frame, 1796)) - 1u) & 255u) <= 1u) {
        store<U8>(frame, 1796, 0u);
    }
    store<U32>(frame, 1784, 4u);
    if (load<U8>(frame, 1808)) {
        entity = load<U32>(frame, 1800);
        word0 = entity;
        if (!word0) goto done76;
        value8 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value8 - 1u));
        if (value8 != 1u) goto done76;
        indirect371((entity + 4u));
        freeblock(entity);
    done76:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        entity = load<U32>(frame, 1812);
        word0 = entity;
        if (word0 != 4294967295u) {
            releasepathid(entity);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    store<U32>(frame, 960, 0u);
    store<F32>(frame, 964, (value16 * 0.5f));
    recordwriters387((frame + 1392u));
    browserhooks395(value11, (frame + 960u));
    store<U8>(frame, 1912, 1u);
    browserhooks380(value9, (frame + 1912u));
    store<U32>(frame, 1788, (load<U32>(frame, 1788) | 1u));
    if (load<U8>(frame, 1808)) {
        entity = load<U32>(frame, 1800);
        word0 = entity;
        if (!word0) goto done80;
        value8 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value8 - 1u));
        if (value8 != 1u) goto done80;
        indirect371((entity + 4u));
        freeblock(entity);
    done80:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        entity = load<U32>(frame, 1812);
        word0 = entity;
        if (word0 != 4294967295u) {
            releasepathid(entity);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    store<U32>(frame, 964, 0u);
    store<F32>(frame, 960, value16);
    recordwriters387((frame + 1392u));
    browserhooks395(value11, (frame + 960u));
    store<U8>(frame, 1912, 1u);
    browserhooks380(value9, (frame + 1912u));
    store<U32>(frame, 1788, (load<U32>(frame, 1788) | 1u));
    if (load<U8>(frame, 1808)) {
        entity = load<U32>(frame, 1800);
        word0 = entity;
        if (!word0) goto done84;
        value8 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value8 - 1u));
        if (value8 != 1u) goto done84;
        indirect371((entity + 4u));
        freeblock(entity);
    done84:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        entity = load<U32>(frame, 1812);
        word0 = entity;
        if (word0 != 4294967295u) {
            releasepathid(entity);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    entity = load<U32>(frame, 1696);
    word0 = entity;
    if (!word0) goto done87;
    word0 = (entity + load<U32>(frame, 1692)) - 1u;
    if (U32(load<U8>(word0, 0)) == 5u) goto done87;
    recordwriters387((frame + 1392u));
    store<U8>(frame, 960, 5u);
    browserhooks380(value9, (frame + 960u));
done87:;
    if (load<U8>(frame, 1808)) {
        entity = load<U32>(frame, 1800);
        word0 = entity;
        if (!word0) goto done89;
        value8 = load<U32>(entity, 0);
        store<U32>(entity, 0, (value8 - 1u));
        if (value8 != 1u) goto done89;
        indirect371((entity + 4u));
        freeblock(entity);
    done89:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        entity = load<U32>(frame, 1812);
        word0 = entity;
        if (word0 != 4294967295u) {
            releasepathid(entity);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    store<U32>(frame, 988, 0u);
    store<U32>(frame, 968, 0u);
    store<U64>(frame, 992, 825699074048ull);
    store<U64>(frame, 980, 0ull);
    real3 = (((F32((value5 - 1u))) * 4.656613e-10f) * 0.7999999523162842f) + 0.10000000149011612f;
    value33 = F64(real3);
    value34 = 1.0 - value33;
    value38 = value34 * value34;
    value36 = value38 * -3.0;
    value39 = value38 * 3.0;
    value5 = body;
    entity = value5 & 1u;
    value35 = F64((entity ? elapsed : value18));
    value40 = (value33 * 6.0) * value34;
    value16 = F32((value40 * value35));
    value37 = (value33 * 3.0) * value33;
    real2 = (((((F32((value36 * 0.0))) + (F32((value39 * value35)))) - value16) - (F32((value37 * value35)))) + value16) + (F32((value37 * 0.0)));
    decimal3 = value36;
    value36 = entity ? -25.0 : 25.0;
    real3 = ((F32((decimal3 * value36))) + (F32((value39 * value36)))) - (F32((value40 * value36)));
    decimal4 = value37;
    value37 = entity ? 25.0 : -25.0;
    value16 = F32((decimal4 * value37));
    decimal2 = (F64((recordreaders651(real2, (((real3 - value16) + (F32((value40 * value37)))) + value16))))) + 1.5707963267948966;
    value16 = (F32((decimal2 * 57.29577951308232))) * 0.01745329238474369f;
    value17 = cosinef(value16);
    word3 = __builtin_fabsf(value17) <= 1.52587890625e-05f;
    value17 = word3 ? 0.0f : value17;
    store<F32>(frame, 976, value17);
    store<F32>(frame, 960, value17);
    value16 = sinef(value16);
    word3 = __builtin_fabsf(value16) <= 1.52587890625e-05f;
    value16 = word3 ? 0.0f : value16;
    store<F32>(frame, 972, value16);
    store<F32>(frame, 964, (-value16));
    value38 = value34 * value38;
    value39 = value39 * value33;
    value34 = ((value34 * 3.0) * value33) * value33;
    value16 = ((F32((value38 * 0.0))) + (F32((value39 * value35)))) + (F32((value34 * value35)));
    value33 = (value33 * value33) * value33;
    value17 = F32((value33 * 0.0));
    value8 = browserhooks624((frame + 1392u), (frame + 960u));
    if (load<U8>(frame, 1808)) {
        body = load<U32>(frame, 1800);
        if (!body) goto done93;
        value15 = load<U32>(body, 0);
        store<U32>(body, 0, (value15 - 1u));
        if (value15 != 1u) goto done93;
        indirect371((body + 4u));
        freeblock(body);
    done93:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        body = load<U32>(frame, 1812);
        if (body != 4294967295u) {
            releasepathid(body);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    store<U32>(frame, 992, 1065353216u);
    store<U64>(frame, 984, 0ull);
    store<U64>(frame, 972, 4575657221408423936ull);
    store<U64>(frame, 960, 1065353216ull);
    value16 = value16 + value17;
    store<F32>(frame, 980, value16);
    value17 = (((F32((value38 * value36))) + (F32((value39 * value36)))) + (F32((value34 * value37)))) + (F32((value33 * value37)));
    store<F32>(frame, 968, value17);
    store<U32>(frame, 996, U32(U32(value17 != 0.0f) ? 17u : U32(U32(value16 != 0.0f) ? 17u : 16u)));
    value8 = browserhooks624(value8, (frame + 960u));
    if (load<U8>(frame, 1808)) {
        body = load<U32>(frame, 1800);
        if (!body) goto done97;
        value15 = load<U32>(body, 0);
        store<U32>(body, 0, (value15 - 1u));
        if (value15 != 1u) goto done97;
        indirect371((body + 4u));
        freeblock(body);
    done97:;
        store<U8>(frame, 1808, 0u);
    }
    if (load<U8>(frame, 1816)) {
        body = load<U32>(frame, 1812);
        if (body != 4294967295u) {
            releasepathid(body);
            store<U32>(frame, 1812, 4294967295u);
        }
        store<U8>(frame, 1816, 0u);
    }
    owners585((frame + 960u), (entity ? (frame + 472u) : (frame + 40u)), value8);
    beginpath(canvasview{canvas}.id());
    if (load<U8>(frame, 1376)) {
        body = load<U32>(frame, 1368);
        goto done100;
    }
    owners471((frame + 1824u), (frame + 960u), 0u);
    if (!load<U8>(frame, 1376)) goto done102;
    body = load<U32>(frame, 1368);
    if (!body) goto done102;
    entity = load<U32>(body, 0);
    store<U32>(body, 0, (entity - 1u));
    if (entity != 1u) goto done102;
    indirect371((body + 4u));
    freeblock(body);
done102:;
    body = load<U32>(frame, 1824);
    store<U32>(frame, 1368, body);
    store<U8>(frame, 1376, 1u);
    store<U16>(frame, 1372, U32(load<U16>(frame, 1828)));
done100:;
    store<U32>(frame, 1912, load<U32>(body, 36));
    entity = load<U32>(body, 56);
    value8 = load<U32>(body, 52);
    store<U32>(frame, 1916, value8);
    store<U32>(frame, 1920, (entity + value8));
    body = load<U32>(body, 44);
    store<U32>(frame, 1924, (body ? (body - 4u) : 0u));
    store<U64>(value10, 8, 0ull);
    store<U64>(value10, 0, 0ull);
    store<U16>(frame, 1976, 0u);
repeat103:;
    switch (((recordwriters1079((frame + 1912u), (frame + 1872u))) - 1u)) {
        case 0: goto done109;
        case 1: goto done108;
        case 2: goto done107;
        case 3: goto done106;
        case 4: goto done105;
        case 5: goto done104;
        default: goto done110;
    }
done110:;
    value16 = load<F32>(frame, 1876);
    value17 = load<F32>(frame, 1872);
    applytransform(canvas);
    movepath(canvasview{canvas}.id(), value17, value16);
    goto repeat103;
done109:;
    value16 = load<F32>(frame, 1884);
    value17 = load<F32>(frame, 1880);
    applytransform(canvas);
    linepath(canvasview{canvas}.id(), value17, value16);
    goto repeat103;
done108:;
    value16 = load<F32>(frame, 1892);
    value17 = load<F32>(frame, 1888);
    value19 = load<F32>(frame, 1884);
    value20 = load<F32>(frame, 1880);
    applytransform(canvas);
    quadraticpath(canvasview{canvas}.id(), value20, value19, value17, value16);
    goto repeat103;
done107:;
    word0 = load<U32>(frame, 1924);
    value16 = load<F32>(word0, 0);
    store<U64>(frame, 1984, load<U64>(frame, 1872));
    store<U64>(frame, 1992, load<U64>(frame, 1880));
    store<U64>(frame, 2000, load<U64>(frame, 1888));
    value17 = value16 - value16;
    store<F32>(frame, 2008, (U32(value16 > 0.0f) ? (U32(value17 == value17) ? value16 : 1.0f) : 1.0f));
    value8 = recordwriters1561((frame + 1984u), (frame + 1824u), 1u);
    entity = 0u;
    do {
        body = (frame + 1824u) + (entity << 4);
        value27 = load<F32>(body, 12);
        value28 = load<F32>(body, 8);
        value29 = load<F32>(body, 20);
        value30 = load<F32>(body, 16);
        if (!canvasview{canvas}.dirty()) goto done112;
        canvasview{canvas}.setdirty(0u);
        if (canvasview{canvas}.hasparent()) {
            canvasa3 = canvasview{canvas}.a();
            canvasb3 = canvasview{canvas}.b();
            canvasc3 = canvasview{canvas}.c();
            canvasd3 = canvasview{canvas}.d();
            canvasparenttranslatex = canvasview{canvas}.parenttranslatex();
            canvasparenta = canvasview{canvas}.parenta();
            canvasparentc = canvasview{canvas}.parentc();
            canvasparenttranslatey = canvasview{canvas}.parenttranslatey();
            canvasparentb = canvasview{canvas}.parentb();
            canvastranslatex2 = canvasview{canvas}.translatex();
            canvasparentd = canvasview{canvas}.parentd();
            canvastranslatey = canvasview{canvas}.translatey();
            store<F32>(frame, 2004, (canvasparenttranslatey + ((canvasparentb * canvastranslatex2) + (canvasparentd * canvastranslatey))));
            store<F32>(frame, 2000, (canvasparenttranslatex + ((canvasparenta * canvastranslatex2) + (canvasparentc * canvastranslatey))));
            value26 = canvasparenttranslatey * 0.0f;
            store<F32>(frame, 1996, (value26 + ((canvasparentb * canvasc3) + (canvasparentd * canvasd3))));
            value22 = canvasparenttranslatex * 0.0f;
            store<F32>(frame, 1992, (value22 + ((canvasparenta * canvasc3) + (canvasparentc * canvasd3))));
            store<F32>(frame, 1988, (value26 + ((canvasparentb * canvasa3) + (canvasparentd * canvasb3))));
            store<F32>(frame, 1984, (value22 + ((canvasparenta * canvasa3) + (canvasparentc * canvasb3))));
            goto done113;
        }
        store<U64>((frame + 2000u), 0u, canvasview{canvas}.translationbits());
        store<U64>((frame + 1992u), 0u, canvasview{canvas}.matrixcd());
        store<U64>(frame, 1984, canvasview{canvas}.matrixab());
    done113:;
        if (!(comparebytes(value7, (frame + 1984u), 24u))) goto done112;
        store<U64>(value7, 0, load<U64>(frame, 1984));
        body = frame + 2000u;
        store<U64>(value7, 16, load<U64>(body, 0));
        value15 = frame + 1992u;
        store<U64>(value7, 8, load<U64>(value15, 0));
        canvasid = canvasview{canvas}.id();
        real1 = load<F32>(frame, 1984);
        real2 = load<F32>(frame, 1988);
        real3 = load<F32>(value15, 0);
        real4 = load<F32>(frame, 1996);
        real5 = load<F32>(body, 0);
        settransform(canvasid, real1, real2, real3, real4, real5, load<F32>(frame, 2004));
    done112:;
        quadraticpath(canvasview{canvas}.id(), value28, value27, value30, value29);
        ++entity;
        word1 = entity;
    } while (value8 != word1);
    goto repeat103;
done106:;
    value16 = load<F32>(frame, 1900);
    value17 = load<F32>(frame, 1896);
    value19 = load<F32>(frame, 1892);
    value20 = load<F32>(frame, 1888);
    value21 = load<F32>(frame, 1884);
    value23 = load<F32>(frame, 1880);
    applytransform(canvas);
    bezierpath(canvasview{canvas}.id(), value23, value21, value20, value19, value17, value16);
    goto repeat103;
done105:;
    closepath(canvasview{canvas}.id());
    goto repeat103;
done104:;
    fillpath(canvasview{canvas}.id());
    if (!load<U8>(frame, 1384)) goto done115;
    body = load<U32>(frame, 1380);
    if (body == 4294967295u) goto done115;
    releasepathid(body);
    store<U32>(frame, 1380, 4294967295u);
done115:;
    if (!load<U8>(frame, 1376)) goto done116;
    body = load<U32>(frame, 1368);
    if (!body) goto done116;
    entity = load<U32>(body, 0);
    store<U32>(body, 0, (entity - 1u));
    if (entity != 1u) goto done116;
    indirect371((body + 4u));
    freeblock(body);
done116:;
    if (!(U32(load<U8>(frame, 1344)) & 1u)) goto done117;
    body = load<U32>(frame, 1336);
    if (!body) goto done117;
    freeblock(body);
done117:;
    if (!(U32(load<U8>(frame, 1268)) & 1u)) goto done118;
    body = load<U32>(frame, 1260);
    if (!body) goto done118;
    freeblock(body);
done118:;
    if (!(U32(load<U8>(frame, 1224)) & 1u)) goto done119;
    body = load<U32>(frame, 1216);
    if (!body) goto done119;
    freeblock(body);
done119:;
    if (!load<U8>(frame, 1816)) goto done120;
    body = load<U32>(frame, 1812);
    if (body == 4294967295u) goto done120;
    releasepathid(body);
    store<U32>(frame, 1812, 4294967295u);
done120:;
    if (!load<U8>(frame, 1808)) goto done121;
    body = load<U32>(frame, 1800);
    if (!body) goto done121;
    entity = load<U32>(body, 0);
    store<U32>(body, 0, (entity - 1u));
    if (entity != 1u) goto done121;
    indirect371((body + 4u));
    freeblock(body);
done121:;
    if (!(U32(load<U8>(frame, 1776)) & 1u)) goto done122;
    body = load<U32>(frame, 1768);
    if (!body) goto done122;
    freeblock(body);
done122:;
    if (!(U32(load<U8>(frame, 1700)) & 1u)) goto done123;
    body = load<U32>(frame, 1692);
    if (!body) goto done123;
    freeblock(body);
done123:;
    if (!(U32(load<U8>(frame, 1656)) & 1u)) goto done124;
    body = load<U32>(frame, 1648);
    if (!body) goto done124;
    freeblock(body);
done124:;
    body = value5 + 1u;
    if (value5 != value14) goto repeat73;
    if (!load<U8>(frame, 464)) goto done125;
    body = load<U32>(frame, 460);
    if (body == 4294967295u) goto done125;
    releasepathid(body);
    store<U32>(frame, 460, 4294967295u);
done125:;
    if (!load<U8>(frame, 456)) goto done126;
    body = load<U32>(frame, 448);
    if (!body) goto done126;
    entity = load<U32>(body, 0);
    store<U32>(body, 0, (entity - 1u));
    if (entity != 1u) goto done126;
    indirect371((body + 4u));
    freeblock(body);
done126:;
    if (!(U32(load<U8>(frame, 424)) & 1u)) goto done127;
    body = load<U32>(frame, 416);
    if (!body) goto done127;
    freeblock(body);
done127:;
    if (!(U32(load<U8>(frame, 348)) & 1u)) goto done128;
    body = load<U32>(frame, 340);
    if (!body) goto done128;
    freeblock(body);
done128:;
    if (!(U32(load<U8>(frame, 304)) & 1u)) goto done129;
    body = load<U32>(frame, 296);
    if (!body) goto done129;
    freeblock(body);
done129:;
    if (!load<U8>(frame, 896)) goto done130;
    body = load<U32>(frame, 892);
    if (body == 4294967295u) goto done130;
    releasepathid(body);
    store<U32>(frame, 892, 4294967295u);
done130:;
    if (!load<U8>(frame, 888)) goto done131;
    body = load<U32>(frame, 880);
    if (!body) goto done131;
    entity = load<U32>(body, 0);
    store<U32>(body, 0, (entity - 1u));
    if (entity != 1u) goto done131;
    indirect371((body + 4u));
    freeblock(body);
done131:;
    if (!(U32(load<U8>(frame, 856)) & 1u)) goto done132;
    body = load<U32>(frame, 848);
    if (!body) goto done132;
    freeblock(body);
done132:;
    if (!(U32(load<U8>(frame, 780)) & 1u)) goto done133;
    body = load<U32>(frame, 772);
    if (!body) goto done133;
    freeblock(body);
done133:;
    if (!(U32(load<U8>(frame, 736)) & 1u)) goto done134;
    body = load<U32>(frame, 728);
    if (!body) goto done134;
    freeblock(body);
done134:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 936));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 952));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 944));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 2016);
}

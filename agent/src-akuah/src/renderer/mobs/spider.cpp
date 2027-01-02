#include "functions.hpp"

// 世界繪製共用類型：spider、spiderhel、spidermecha

// 原函式 7537
void artspider(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2, word3;
    F64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F64 time_ms;
    F64 elapsedcast;
    F64 decimal0, decimal1;
    F64 maximum;
    F64 minimum;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value22 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvasc;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvasd;
    F32 real0, real1;
    frame = clientmem::pushframe(160);
    store<U32>(frame, 156, canvas);
    canvasview{canvas}.savetransform(frame, 128);
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        word0 = value5;
        if (!entities::radiusview{word0}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value17 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value17))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value17)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value17 = real0;
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value20 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value22 = canvasc * 0.0f;
    canvasview{canvas}.settranslatex((canvastranslatex + (value20 + value22)));
    value18 = canvastranslatex * 0.0f;
    canvasview{canvas}.setc((value18 + (value20 + (value17 * canvasc))));
    canvasview{canvas}.seta((value18 + ((canvasa * value17) + value22)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value20 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value22 = canvasd * 0.0f;
    canvasview{canvas}.settranslatey((canvastranslatey + (value20 + value22)));
    value18 = canvastranslatey * 0.0f;
    canvasview{canvas}.setd((value18 + (value20 + (value17 * canvasd))));
    canvasview{canvas}.setb((value18 + ((canvasb * value17) + value22)));
    if (!entity) goto done5;
    if (!U32(elapsed > 0.0f)) goto done5;
    value5 = entities::entityview{entity}.pose();
    word0 = value5;
    if (!entities::poseview{word0}.ready()) {
        mathusers452(value5);
    }
    value11 = entities::poseview{value5}.worldy();
    value12 = entities::poseview{value5}.worldx();
    if (load<U8>(body, 32)) {
        value13 = F64(load<F32>(body, 24)) - value12;
        decimal0 = value13 * value13;
        value13 = F64(load<F32>(body, 28)) - value11;
        elapsedcast = F64(elapsed);
        value15 = (__builtin_sqrt((decimal0 + (value13 * value13)))) / elapsedcast;
        value13 = F64(load<F32>(body, 36));
        value14 = expmone((elapsedcast * -0.030649537425959442));
        minimum = __builtin_wasm_min_f64((-value14), 1.0);
        value16 = U32(value14 > 0.0) ? 0.0 : minimum;
        value14 = ((value15 - value13) * value16) + value13;
        if (!U32(value16 > 0.0)) goto done9;
        if (value13 != value14) goto done9;
        value14 = nextfloat(value13, value15);
    done9:;
        store<F32>(body, 28, F32(value11));
        store<F32>(body, 24, F32(value12));
        value17 = F32(value14);
        store<F32>(body, 36, value17);
        goto done7;
    }
    store<U8>(body, 32, 1u);
    store<F32>(body, 28, F32(value11));
    store<F32>(body, 24, F32(value12));
    value17 = load<F32>(body, 36);
done7:;
    store<F64>(body, 8, (load<F64>(body, 8) + (F64(((value17 * 4.0f) * elapsed)))));
    store<F64>(body, 16, (load<F64>(body, 16) + (F64(((value17 * 6.0f) * elapsed)))));
done5:;
    canvasview{canvas}.setlinewidthbits(1084227584u);
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    store<U32>(frame, 124, body);
    store<U32>(frame, 120, (frame + 156u));
    store<F64>(body, 16, ((F64(elapsed) * 0.3) + load<F64>(body, 16)));
    value11 = load<F64>(body, 8);
    word3 = U32(load<U8>(body, 4)) == 58u;
    value5 = word3 ? 2039583u : 3355443u;
    store<U8>(frame, 38, value5);
    store<U8>(frame, 113, (value5 >> 8));
    store<U8>(frame, 112, (value5 >> 16));
    store<U8>(frame, 114, value5);
    store<U16>(frame, 36, U32(load<U16>(frame, 112)));
    setstrokecolor(canvas, (frame + 36u));
    value5 = frame + 120u;
    elapsed = F32((value11 * 0.015));
    value11 = (F64((F32((((F64((cosinef((elapsed + -1.5707963705062866f))))) * -0.5) + 0.5))))) + -0.5;
    paths854(value5, (F32((-3.141592653589793 - (F64((F32((((F64((F32((value11 + value11))))) * 0.2) + -0.9)))))))));
    value11 = (F64((F32((((F64((cosinef((elapsed + 0.0f))))) * -0.5) + 0.5))))) + -0.5;
    real1 = F32((-3.141592653589793 - (F64((F32((((F64((F32((value11 + value11))))) * 0.2) + -0.30000000000000004)))))));
    paths854(value5, real1);
    value11 = (F64((F32((((F64((cosinef((elapsed + 1.5707963705062866f))))) * -0.5) + 0.5))))) + -0.5;
    value11 = (F64((F32((value11 + value11))))) * 0.2;
    paths854(value5, (F32((-3.141592653589793 - (F64((F32((value11 + 0.29999999999999993)))))))));
    value12 = (F64((F32((((F64((cosinef((elapsed + 3.1415927410125732f))))) * -0.5) + 0.5))))) + -0.5;
    value12 = (F64((F32((value12 + value12))))) * 0.2;
    paths854(value5, (F32((-3.141592653589793 - (F64((F32((value12 + 0.9)))))))));
    paths854(value5, (F32((value11 + -0.9))));
    paths854(value5, (F32((value12 + -0.30000000000000004))));
    value11 = (F64((F32((((F64((cosinef((elapsed + 4.71238899230957f))))) * -0.5) + 0.5))))) + -0.5;
    paths854(value5, (F32((((F64((F32((value11 + value11))))) * 0.2) + 0.29999999999999993))));
    value11 = (F64((F32((((F64((cosinef((elapsed + 6.2831854820251465f))))) * -0.5) + 0.5))))) + -0.5;
    paths854(value5, (F32((((F64((F32((value11 + value11))))) * 0.2) + 0.9))));
    value5 = 46u;
    value7 = 65u;
    value6 = 79u;
    switch ((U32(load<U8>(body, 4)) - 58u)) {
        case 0: goto done15;
        case 1: goto done13;
        case 2: goto done13;
        case 3: goto done13;
        case 4: goto done13;
        case 5: goto done13;
        case 6: goto done13;
        case 7: goto done13;
        case 8: goto done13;
        case 9: goto done13;
        case 10: goto done13;
        case 11: goto done13;
        case 12: goto done13;
        case 13: goto done13;
        case 14: goto done14;
        default: goto done13;
    }
done15:;
    value5 = load<U32>(frame, 156);
    store<U32>(value5, 60, 1073741824u);
    setlinewidth(load<U32>(value5, 228), 2.0f);
    store<U8>(frame, 34, 31u);
    store<U16>(frame, 104, 7967u);
    store<U8>(frame, 106, 31u);
    store<U16>(frame, 32, 7967u);
    setstrokecolor(load<U32>(frame, 156), (frame + 32u));
    value5 = 0u;
    do {
        value11 = load<F64>(body, 16);
        word0 = load<U32>(frame, 156);
        beginpath(load<U32>(word0, 228));
        value12 = (F64(S32(value5)) / 3.0) + -0.5;
        value12 = (F64((F32((value12 + value12))))) * 0.629999989271164;
        value17 = F32((value12 + 0.08));
        elapsed = cosinef(value17);
        value17 = sinef(value17);
        value6 = load<U32>(frame, 156);
        applytransform(value6);
        value18 = 20.0f - ((elapsed * 15.0f) + (value17 * -0.0f));
        value19 = 0.0f - ((value17 * 15.0f) + (elapsed * 0.0f));
        movepath(load<U32>(value6, 228), value18, value19);
        value17 = F32((value12 + -0.08));
        elapsed = cosinef(value17);
        value17 = sinef(value17);
        value6 = load<U32>(frame, 156);
        applytransform(value6);
        value20 = 20.0f - ((elapsed * 15.0f) + (value17 * -0.0f));
        elapsed = 0.0f - ((value17 * 15.0f) + (elapsed * 0.0f));
        linepath(load<U32>(value6, 228), value20, elapsed);
        value11 = trigsine(((value11 * 0.015) + (F64(S32((value5 * 7u))))));
        value6 = load<U32>(frame, 156);
        applytransform(value6);
        value11 = F64((F32((value11 * 0.04))));
        value12 = value11 + 0.6;
        value11 = 0.4 - value11;
        real1 = (F32((value12 * (F64(((value18 + value20) * 0.5f)))))) + (F32((value11 * 20.0)));
        linepath(load<U32>(value6, 228), real1, ((F32((value12 * (F64(((value19 + elapsed) * 0.5f)))))) + (F32((value11 * 0.0)))));
        word0 = load<U32>(frame, 156);
        closepath(load<U32>(word0, 228));
        value6 = load<U32>(frame, 156);
        applytransform(value6);
        strokepath(load<U32>(value6, 228));
        ++value5;
        word0 = value5;
    } while (word0 != 4u);
    if (!(U32(load<U8>(6325420u, 0)) & 1u)) {
        body = stackptr - 16u;
        stackptr = body;
        store<U32>(6325368u, 0, 6325304u);
        store<U32>(6325292u, 0, 6325260u);
        store<U32>(6325248u, 0, 6324992u);
        store<U32>(6325392u, 0, 4294967295u);
        store<U64>(6325372u, 0, 137438953472ull);
        store<U64>(6325296u, 0, 274877906944ull);
        store<U64>(6325252u, 0, 274877906944ull);
        store<U64>(6325384u, 0, 4ull);
        store<U8>(6325398u, 0, 0u);
        store<U16>(6325396u, 0, 0u);
        store<U16>(6325380u, 0, 0u);
        store<U8>(6325416u, 0, 0u);
        store<U8>(6325412u, 0, 0u);
        store<U8>(6325408u, 0, 0u);
        store<U8>(6325400u, 0, 0u);
        store<U64>(body, 8, 4715268810954768384ull);
        store<U64>(body, 0, 13938640849957027840ull);
        word0 = mathusers483(6324992u, body, 40.1070442199707f, 279.7859191894531f);
        if (load<U8>(6325408u, 0)) {
            value5 = load<U32>(6325400u, 0);
            word0 = value5;
            if (!word0) goto done19;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done19;
            indirect371((value5 + 4u));
            freeblock(value5);
        done19:;
            store<U8>(6325408u, 0, 0u);
        }
        if (load<U8>(6325416u, 0)) {
            value5 = load<U32>(6325412u, 0);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6325412u, 0, 4294967295u);
            }
            store<U8>(6325416u, 0, 0u);
        }
        recordwriters387(6324992u);
        value5 = browserhooks421(6325248u, 2u);
        store<U64>(value5, 8, 4691234294221737960ull);
        store<U64>(value5, 0, 1073741824ull);
        store<U8>(body, 0, 2u);
        browserhooks380(6325292u, body);
        store<U32>(6325388u, 0, (load<U32>(6325388u, 0) | 2u));
        if (load<U8>(6325408u, 0)) {
            value5 = load<U32>(6325400u, 0);
            word0 = value5;
            if (!word0) goto done23;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done23;
            indirect371((value5 + 4u));
            freeblock(value5);
        done23:;
            store<U8>(6325408u, 0, 0u);
        }
        if (load<U8>(6325416u, 0)) {
            value5 = load<U32>(6325412u, 0);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6325412u, 0, 4294967295u);
            }
            store<U8>(6325416u, 0, 0u);
        }
        value5 = load<U32>(6325296u, 0);
        word0 = value5;
        if (!word0) goto done26;
        word0 = (value5 + load<U32>(6325292u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done26;
        recordwriters387(6324992u);
        store<U8>(body, 0, 5u);
        browserhooks380(6325292u, body);
    done26:;
        if (load<U8>(6325408u, 0)) {
            value5 = load<U32>(6325400u, 0);
            word0 = value5;
            if (!word0) goto done28;
            value6 = load<U32>(value5, 0);
            store<U32>(value5, 0, (value6 - 1u));
            if (value6 != 1u) goto done28;
            indirect371((value5 + 4u));
            freeblock(value5);
        done28:;
            store<U8>(6325408u, 0, 0u);
        }
        if (load<U8>(6325416u, 0)) {
            value5 = load<U32>(6325412u, 0);
            word0 = value5;
            if (word0 != 4294967295u) {
                releasepathid(value5);
                store<U32>(6325412u, 0, 4294967295u);
            }
            store<U8>(6325416u, 0, 0u);
        }
        stackptr = (body + 16u);
        store<U8>(6325420u, 0, 1u);
    }
    if (!(U32(load<U8>(6325852u, 0)) & 1u)) {
        browserhooks403(6325424u, 6324992u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6325852u, 0, 1u);
    }
    if (!entity) {
        value5 = 36u;
        body = 44u;
        word0 = 85u;
        goto done32;
    }
    composeflash((frame + 96u), entities::entityview{entity}.flash());
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 99))) / 255.0)));
    value17 = ((elapsed * 0.1411764770746231f) + (F32((F64(U32(load<U8>(frame, 98))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done34;
    }
    word0 = 0u;
done34:;
    value5 = word0;
    value17 = ((elapsed * 0.1725490242242813f) + (F32((F64(U32(load<U8>(frame, 97))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done36;
    }
    word0 = 0u;
done36:;
    body = word0;
    elapsed = ((elapsed * 0.3333333432674408f) + (F32((F64(U32(load<U8>(frame, 96))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(elapsed);
        goto done32;
    }
    word0 = 0u;
done32:;
    entity = word0;
    store<U8>(frame, 30, value5);
    store<U8>(frame, 89, body);
    store<U8>(frame, 88, entity);
    store<U8>(frame, 90, value5);
    store<U16>(frame, 28, U32(load<U16>(frame, 88)));
    setfillcolor(load<U32>(frame, 156), (frame + 28u));
    value6 = load<U32>(frame, 156);
    value7 = owners382(6324992u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(value6);
        word0 = load<U32>(value6, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6325380u, 0)));
    }
    word0 = frame;
    value11 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done40;
    }
    word1 = 0u;
done40:;
    value5 = word1;
    store<U8>(word0, 26, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(body) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done42;
    }
    word1 = 0u;
done42:;
    store<U8>(word0, 81, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(entity) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done44;
    }
    word1 = 0u;
done44:;
    store<U8>(word0, 80, word1);
    store<U8>(frame, 82, value5);
    store<U16>(frame, 24, U32(load<U16>(frame, 80)));
    setfillcolor(load<U32>(frame, 156), (frame + 24u));
    body = load<U32>(frame, 156);
    entity = owners382(6325424u);
    if (load<U32>(entity, 0) == 4294967295u) goto done12;
    applytransform(body);
    word0 = load<U32>(body, 228);
    word1 = load<U32>(entity, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6325812u, 0)));
    goto done12;
done14:;
    value6 = 153u;
    value7 = 153u;
    value5 = 153u;
done13:;
    if (!entity) goto done46;
    composeflash((frame + 96u), entities::entityview{entity}.flash());
    elapsed = 1.0f - (F32((F64(U32(load<U8>(frame, 99))) / 255.0)));
    value17 = ((elapsed * (F32((F64(value5) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 98))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done47;
    }
    word0 = 0u;
done47:;
    value5 = word0;
    value17 = ((elapsed * (F32((F64(value7) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 97))) / 255.0)))) * 255.0f;
    if (U32(value17 < 4294967296.0f) & U32(value17 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value17);
        goto done49;
    }
    word0 = 0u;
done49:;
    value7 = word0;
    elapsed = ((elapsed * (F32((F64(value6) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 96))) / 255.0)))) * 255.0f;
    if (U32(elapsed < 4294967296.0f) & U32(elapsed >= 0.0f)) {
        value6 = U32(__builtin_wasm_trunc_u_i32_f32(elapsed));
        goto done46;
    }
    value6 = 0u;
done46:;
    word0 = frame;
    value11 = (__builtin_sqrt((F64(value5) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done52;
    }
    word1 = 0u;
done52:;
    entity = word1;
    store<U8>(word0, 22, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done54;
    }
    word1 = 0u;
done54:;
    value8 = word1;
    store<U8>(word0, 73, word1);
    word0 = frame;
    value11 = (__builtin_sqrt((F64(value6) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done56;
    }
    word1 = 0u;
done56:;
    value9 = word1;
    store<U8>(word0, 72, word1);
    store<U8>(frame, 74, entity);
    store<U16>(frame, 20, U32(load<U16>(frame, 72)));
    setfillcolor(load<U32>(frame, 156), (frame + 20u));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    value10 = load<U32>(frame, 156);
    applytransform(value10);
    arcpath(load<U32>(value10, 228), 0.0f, 0.0f, 17.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    store<U8>(frame, 18, value5);
    store<U8>(frame, 65, value7);
    store<U8>(frame, 64, value6);
    store<U8>(frame, 66, value5);
    store<U16>(frame, 16, U32(load<U16>(frame, 64)));
    setfillcolor(load<U32>(frame, 156), (frame + 16u));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    value5 = load<U32>(frame, 156);
    applytransform(value5);
    arcpath(load<U32>(value5, 228), 0.0f, 0.0f, 12.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    if (U32(load<U8>(body, 4)) != 72u) goto done12;
    store<U8>(frame, 14, entity);
    store<U8>(frame, 57, value8);
    store<U8>(frame, 56, value9);
    store<U8>(frame, 58, entity);
    store<U16>(frame, 12, U32(load<U16>(frame, 56)));
    setfillcolor(load<U32>(frame, 156), (frame + 12u));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), -3.5f, -10.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), 3.5f, -10.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), -3.5f, 10.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), 3.5f, 10.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    fillrect(load<U32>(body, 228), -1.5f, -15.0f, 3.0f, 30.0f);
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), 0.0f, 0.0f, 7.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    store<U8>(frame, 10, 0u);
    store<U16>(frame, 48, 207u);
    store<U8>(frame, 50, 0u);
    store<U16>(frame, 8, 207u);
    setfillcolor(load<U32>(frame, 156), (frame + 8u));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), 0.0f, 0.0f, 4.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
    store<U8>(frame, 6, 0u);
    store<U16>(frame, 40, 255u);
    store<U8>(frame, 42, 0u);
    store<U16>(frame, 4, 255u);
    setfillcolor(load<U32>(frame, 156), (frame + 4u));
    word0 = load<U32>(frame, 156);
    beginpath(load<U32>(word0, 228));
    body = load<U32>(frame, 156);
    applytransform(body);
    arcpath(load<U32>(body, 228), 0.0f, 0.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(frame, 156);
    fillpath(load<U32>(word0, 228));
done12:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 128));
    canvasview{canvas}.settranslationbits(load<U64>(frame, 144));
    canvasview{canvas}.setmatrixcd(load<U64>(frame, 136));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 160);
}

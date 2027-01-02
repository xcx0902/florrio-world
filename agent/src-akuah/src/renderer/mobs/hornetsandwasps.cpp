#include "functions.hpp"

// 世界繪製共用類型：hornet、wasp、wasphel、waspmecha

// 原函式 7529
void arthornetsandwasps(U32 body, U32 entity, U32 canvas, F32 elapsed) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    U32 value28 = 0, value29 = 0, value30 = 0, value31 = 0, word0, word1;
    U32 canvasid;
    U32 canvasid2;
    U32 canvasid3;
    U32 canvasid4;
    U32 canvasid5;
    U32 canvasid6;
    U32 canvasid7;
    U32 canvasid8;
    U32 canvasid9;
    U32 canvasid10;
    U32 word2;
    F32 value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0, value37 = 0;
    F32 canvastranslatex;
    F32 canvasa;
    F32 canvastranslatey;
    F32 canvasb;
    F32 canvastranslatex2;
    F32 canvasa2;
    F32 canvasc2;
    F32 canvastranslatey2;
    F32 canvasb2;
    F32 canvasd2;
    F32 canvastranslatex3;
    F32 canvasa3;
    F32 canvastranslatey3;
    F32 canvasb3;
    F32 canvastranslatex4;
    F32 canvasa4;
    F32 canvasc4;
    F32 canvastranslatey4;
    F32 canvasb4;
    F32 value38 = 0, value39 = 0, value40 = 0, value41 = 0, value42 = 0, value43 = 0;
    F32 canvasc;
    F32 canvasd;
    F32 canvasc3;
    F32 canvasd3;
    F32 canvasd4;
    F32 value44 = 0, value45 = 0, real0;
    F64 value46 = 0, value47 = 0, value48 = 0, value49 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 elapsedcast;
    F64 minimum;
    U64 value50 = 0, value51 = 0, wide0;
    frame = clientmem::pushframe(3168);
    store<U64>((frame + 3160u), 0u, canvasview{canvas}.translationbits());
    store<U64>((frame + 3152u), 0u, canvasview{canvas}.matrixcd());
    store<U64>(frame, 3144, canvasview{canvas}.matrixab());
    if (entity) {
        value5 = entities::entityview{entity}.radius();
        if (!entities::radiusview{value5}.interpolating()) {
            real0 = entities::radiusview{value5}.target();
            goto done3;
        }
        time_ms = clockms();
        real0 = entities::radiusview{value5}.target();
        value32 = entities::radiusview{value5}.start();
        decimal1 = (time_ms - entities::radiusview{value5}.starttime()) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value32))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value32)));
    done3:;
        word2 = load<U32>(body, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(body);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value32 = real0;
    canvasview{canvas}.setlinewidthbits(1084227584u);
    canvasview{canvas}.setdirty(1u);
    canvastranslatex = canvasview{canvas}.translatex();
    canvasa = canvasview{canvas}.a();
    value35 = canvasa * 0.0f;
    canvasc = canvasview{canvas}.c();
    value36 = canvasc * 0.0f;
    value37 = canvastranslatex + (value35 + value36);
    value33 = canvastranslatex * 0.0f;
    value34 = value33 + ((canvasa * value32) + value36);
    value36 = value34 * 0.0f;
    value33 = value33 + (value35 + (value32 * canvasc));
    value35 = value33 * 0.0f;
    canvasview{canvas}.settranslatex((value37 + (value36 + value35)));
    value38 = value37 * 0.0f;
    canvasview{canvas}.setc((value38 + (value36 + (value33 * 1.2999999523162842f))));
    canvasview{canvas}.seta((value38 + ((value34 * 1.2999999523162842f) + value35)));
    canvastranslatey = canvasview{canvas}.translatey();
    canvasb = canvasview{canvas}.b();
    value35 = canvasb * 0.0f;
    canvasd = canvasview{canvas}.d();
    value36 = canvasd * 0.0f;
    value37 = canvastranslatey + (value35 + value36);
    value33 = canvastranslatey * 0.0f;
    value34 = value33 + ((canvasb * value32) + value36);
    value36 = value34 * 0.0f;
    value32 = value33 + (value35 + (value32 * canvasd));
    value33 = value32 * 0.0f;
    canvasview{canvas}.settranslatey((value37 + (value36 + value33)));
    value35 = value37 * 0.0f;
    canvasview{canvas}.setd((value35 + (value36 + (value32 * 1.2999999523162842f))));
    canvasview{canvas}.setb((value35 + ((value34 * 1.2999999523162842f) + value33)));
    setlinewidth(canvasview{canvas}.id(), 5.0f);
    if (U32(canvasview{canvas}.linejoin()) != 1u) {
        canvasview{canvas}.setlinejoin(1u);
        setlinejoin(canvasview{canvas}.id(), 1u);
    }
    if (canvasview{canvas}.linecap() != 1u) {
        canvasview{canvas}.setlinecap(1u);
        setlinecap(canvasview{canvas}.id(), 1u);
    }
    value20 = 51u;
    value8 = 60u;
    value14 = 128u;
    value15 = 200u;
    value10 = 52u;
    value12 = 115u;
    value11 = 183u;
    value21 = 51u;
    value18 = 51u;
    value5 = load<U16>(body, 4);
    switch (((value5 & 255u) - 56u)) {
        case 0: goto done11;
        case 1: goto done12;
        case 2: goto done12;
        case 3: goto done12;
        case 4: goto done12;
        case 5: goto done10;
        case 6: goto done12;
        case 7: goto done12;
        case 8: goto done12;
        case 9: goto done12;
        case 10: goto done12;
        case 11: goto done12;
        case 12: goto done12;
        case 13: goto done12;
        case 14: goto done12;
        case 15: goto done13;
        default: goto done12;
    }
done13:;
    value18 = 34u;
    value21 = 238u;
    value20 = 245u;
    value15 = 153u;
    value11 = 124u;
    value12 = 124u;
    value10 = 124u;
    value14 = 153u;
    value8 = 153u;
    goto done11;
done12:;
    value8 = 99u;
    value10 = 70u;
    value12 = 173u;
    value11 = 211u;
    value15 = 255u;
    value14 = 211u;
done11:;
    decimal0 = 51.0;
    if (!entity) {
        store<U64>((frame + 2280u), 0u, canvasview{canvas}.translationbits());
        store<U64>((frame + 2272u), 0u, canvasview{canvas}.matrixcd());
        store<U64>(frame, 2264, canvasview{canvas}.matrixab());
        store<U64>((frame + 2728u), 0u, 0ull);
        store<U64>(frame, 2720, 0ull);
        value5 = value5 & 255u;
        store<U8>(frame, 2716, U32(U32(value5 == 71u) ? 11u : U32(U32(value5 == 56u) ? 7u : 2u)));
        store<U32>(frame, 2712, 4432908u);
        value6 = frame + 2736u;
        value5 = 19780503u;
        do {
            value9 = udiv(value5, 53668u);
            value5 = (value5 + (value9 * 4294913628u)) * 40014u;
            value9 = value9 * 12211u;
            value5 = U32(U32(value5 < value9) ? 2147483563u : 0u) + (value5 - value9);
            store<U32>((value6 + (value7 << 2)), 0u, (value5 & 16777215u));
            ++value7;
            word0 = value7;
        } while (word0 != 24u);
        store<U64>((frame + 2836u), 0u, 0ull);
        store<U32>((frame + 2832u), 0u, U32(!(load<U32>((frame + 2828u), 0u))));
        canvasview{canvas}.setdirty(1u);
        canvastranslatex2 = canvasview{canvas}.translatex();
        canvasa2 = canvasview{canvas}.a();
        canvasc2 = canvasview{canvas}.c();
        value35 = canvasc2 * 0.0f;
        value38 = canvastranslatex2 + ((canvasa2 * -36.0f) + value35);
        value36 = value38 * 0.0f;
        value37 = canvastranslatex2 * 0.0f;
        value33 = value37 + ((canvasa2 * 0.0f) + canvasc2);
        value32 = value37 + (canvasa2 + value35);
        canvasview{canvas}.seta((value36 + ((value33 * 1.2246469e-16f) - value32)));
        canvasview{canvas}.setc((value36 + ((value32 * (-1.2246469e-16f)) - value33)));
        canvasview{canvas}.settranslatex((value38 + ((value32 * 0.0f) + (value33 * 0.0f))));
        canvastranslatey2 = canvasview{canvas}.translatey();
        canvasb2 = canvasview{canvas}.b();
        canvasd2 = canvasview{canvas}.d();
        value35 = canvasd2 * 0.0f;
        value38 = canvastranslatey2 + ((canvasb2 * -36.0f) + value35);
        value36 = value38 * 0.0f;
        value37 = canvastranslatey2 * 0.0f;
        value33 = value37 + ((canvasb2 * 0.0f) + canvasd2);
        value32 = value37 + (canvasb2 + value35);
        canvasview{canvas}.setb((value36 + ((value33 * 1.2246469e-16f) - value32)));
        canvasview{canvas}.setd((value36 + ((value32 * (-1.2246469e-16f)) - value33)));
        canvasview{canvas}.settranslatey((value38 + ((value32 * 0.0f) + (value33 * 0.0f))));
        worldlayers1101((frame + 2712u), canvas, 0.0f, 0u);
        canvasview{canvas}.settranslationbits((load<U64>((frame + 2280u), 0u)));
        canvasview{canvas}.setmatrixcd((load<U64>((frame + 2272u), 0u)));
        canvasview{canvas}.setmatrixab(load<U64>(frame, 2264));
        canvasview{canvas}.setdirty(1u);
        value9 = 51u;
        value17 = 51u;
        value16 = 51u;
        value5 = 51u;
        value7 = 51u;
        value19 = 51u;
        goto done7;
    done10:;
        if (!entity) goto done8;
        value11 = 140u;
        value10 = 19u;
        value15 = 173u;
        value8 = 23u;
        value14 = 23u;
        value12 = 19u;
        decimal0 = 31.0;
    }
    value46 = decimal0;
    word0 = load<U32>(entity, 100);
    if (U32(load<U8>(word0, 14)) & 1u) {
        value14 = 231u;
        value15 = 255u;
        value10 = 70u;
        value12 = 189u;
        value11 = 211u;
        value8 = 99u;
    }
    value5 = frame + 2712u;
    value6 = entities::entityview{entity}.flash();
    composeflash(value5, value6);
    value7 = U32(load<U8>(frame, 2712));
    value16 = U32(load<U8>(frame, 2713));
    value9 = U32(load<U8>(frame, 2714));
    value17 = U32(load<U8>(frame, 2715));
    composeflash(value5, value6);
    value13 = U32(load<U8>(frame, 2712));
    value19 = U32(load<U8>(frame, 2713));
    value22 = U32(load<U8>(frame, 2714));
    value23 = U32(load<U8>(frame, 2715));
    composeflash(value5, value6);
    value24 = U32(load<U8>(frame, 2712));
    value25 = U32(load<U8>(frame, 2713));
    value26 = U32(load<U8>(frame, 2714));
    value27 = U32(load<U8>(frame, 2715));
    composeflash(value5, value6);
    value28 = U32(load<U8>(frame, 2712));
    value29 = U32(load<U8>(frame, 2713));
    value30 = U32(load<U8>(frame, 2714));
    value31 = U32(load<U8>(frame, 2715));
    composeflash(value5, value6);
    value34 = F32((value46 / 255.0));
    value32 = (1.0f - (F32((F64(value17) / 255.0)))) * value34;
    value33 = (value32 + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done16;
    }
    word0 = 0u;
done16:;
    value9 = word0;
    value33 = (value32 + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done18;
    }
    word0 = 0u;
done18:;
    value17 = word0;
    value32 = (value32 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value32 < 4294967296.0f) & U32(value32 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value32);
        goto done20;
    }
    word0 = 0u;
done20:;
    value16 = word0;
    value32 = (1.0f - (F32((F64(value23) / 255.0)))) * value34;
    value33 = (value32 + (F32((F64(value22) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done22;
    }
    word0 = 0u;
done22:;
    value5 = word0;
    value33 = (value32 + (F32((F64(value19) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done24;
    }
    word0 = 0u;
done24:;
    value7 = word0;
    value32 = (value32 + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value32 < 4294967296.0f) & U32(value32 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value32);
        goto done26;
    }
    word0 = 0u;
done26:;
    value19 = word0;
    value32 = 1.0f - (F32((F64(value27) / 255.0)));
    value33 = ((value32 * (F32((F64(value18) / 255.0)))) + (F32((F64(value26) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done28;
    }
    word0 = 0u;
done28:;
    value18 = word0;
    value33 = ((value32 * (F32((F64(value21) / 255.0)))) + (F32((F64(value25) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done30;
    }
    word0 = 0u;
done30:;
    value21 = word0;
    value32 = ((value32 * (F32((F64(value20) / 255.0)))) + (F32((F64(value24) / 255.0)))) * 255.0f;
    if (U32(value32 < 4294967296.0f) & U32(value32 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value32);
        goto done32;
    }
    word0 = 0u;
done32:;
    value20 = word0;
    value32 = 1.0f - (F32((F64(value31) / 255.0)));
    value33 = ((value32 * (F32((F64(value8) / 255.0)))) + (F32((F64(value30) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done34;
    }
    word0 = 0u;
done34:;
    value8 = word0;
    value33 = ((value32 * (F32((F64(value14) / 255.0)))) + (F32((F64(value29) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done36;
    }
    word0 = 0u;
done36:;
    value14 = word0;
    value32 = ((value32 * (F32((F64(value15) / 255.0)))) + (F32((F64(value28) / 255.0)))) * 255.0f;
    if (U32(value32 < 4294967296.0f) & U32(value32 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value32);
        goto done38;
    }
    word0 = 0u;
done38:;
    value15 = word0;
    value32 = 1.0f - (F32((F64(U32(load<U8>(frame, 2715))) / 255.0)));
    value33 = ((value32 * (F32((F64(value10) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2714))) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done40;
    }
    word0 = 0u;
done40:;
    value10 = word0;
    value33 = ((value32 * (F32((F64(value12) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2713))) / 255.0)))) * 255.0f;
    if (U32(value33 < 4294967296.0f) & U32(value33 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value33);
        goto done42;
    }
    word0 = 0u;
done42:;
    value12 = word0;
    value32 = ((value32 * (F32((F64(value11) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 2712))) / 255.0)))) * 255.0f;
    if (U32(value32 < 4294967296.0f) & U32(value32 >= 0.0f)) {
        value11 = U32(__builtin_wasm_trunc_u_i32_f32(value32));
        goto done7;
    }
    value11 = 0u;
    goto done7;
done8:;
    value8 = frame + 2736u;
    value6 = frame + 2720u;
    value9 = 4432832u;
    value16 = 4294967295u;
    do {
        value10 = frame + 2280u;
        store<U64>(value10, 0, canvasview{canvas}.translationbits());
        value11 = frame + 2272u;
        store<U64>(value11, 0, canvasview{canvas}.matrixcd());
        store<U64>(frame, 2264, canvasview{canvas}.matrixab());
        canvastranslatex3 = canvasview{canvas}.translatex();
        value33 = canvastranslatex3 * 0.0f;
        canvasa3 = canvasview{canvas}.a();
        canvasc3 = canvasview{canvas}.c();
        value36 = canvasc3 * 0.0f;
        value32 = value33 + ((canvasa3 * 0.7692307829856873f) + value36);
        canvasview{canvas}.seta(value32);
        value35 = canvasa3 * 0.0f;
        value33 = value33 + (value35 + (canvasc3 * 0.7692307829856873f));
        canvasview{canvas}.setc(value33);
        value38 = canvastranslatex3 + (value35 + value36);
        canvasview{canvas}.settranslatex(value38);
        canvastranslatey3 = canvasview{canvas}.translatey();
        value35 = canvastranslatey3 * 0.0f;
        canvasb3 = canvasview{canvas}.b();
        canvasd3 = canvasview{canvas}.d();
        value40 = canvasd3 * 0.0f;
        value34 = value35 + ((canvasb3 * 0.7692307829856873f) + value40);
        canvasview{canvas}.setb(value34);
        value37 = canvasb3 * 0.0f;
        value35 = value35 + (value37 + (canvasd3 * 0.7692307829856873f));
        canvasview{canvas}.setd(value35);
        value36 = canvastranslatey3 + (value37 + value40);
        canvasview{canvas}.settranslatey(value36);
        value37 = load<F32>(value9, 0);
        value39 = load<F32>(value9, 4);
        canvasview{canvas}.setdirty(1u);
        ++value16;
        value46 = F64((load<F32>(((value16 << 2) + 4432880u), 0u)));
        value47 = trigsine(value46);
        value41 = value36 * 0.0f;
        value40 = value41 + (value34 + (value35 * 0.0f));
        value41 = value41 + ((value34 * 0.0f) + value35);
        value34 = value36 + ((value34 * value37) + (value35 * value39));
        value42 = ((value40 * 0.0f) + (value41 * 0.0f)) + value34;
        value36 = value34 * 0.0f;
        value34 = F32(trigcosine(value46));
        value35 = F32(value47);
        value43 = value36 + ((value40 * value34) + (value41 * value35));
        value44 = value43 * 0.0f;
        value41 = value36 + ((value41 * value34) - (value40 * value35));
        value45 = value41 * 0.0f;
        canvasview{canvas}.settranslatey((value42 + (value44 + value45)));
        value40 = value38 * 0.0f;
        value36 = value40 + (value32 + (value33 * 0.0f));
        value40 = value40 + ((value32 * 0.0f) + value33);
        value32 = value38 + ((value32 * value37) + (value33 * value39));
        value33 = ((value36 * 0.0f) + (value40 * 0.0f)) + value32;
        value32 = value32 * 0.0f;
        value38 = value32 + ((value36 * value34) + (value40 * value35));
        value37 = value38 * 0.0f;
        value32 = value32 + ((value40 * value34) - (value36 * value35));
        value34 = value32 * 0.0f;
        canvasview{canvas}.settranslatex((value33 + (value37 + value34)));
        value35 = value42 * 0.0f;
        canvasview{canvas}.setd((value35 + (value44 + (value41 * 0.3636363744735718f))));
        value33 = value33 * 0.0f;
        canvasview{canvas}.setc((value33 + (value37 + (value32 * 0.3636363744735718f))));
        canvasview{canvas}.setb((value35 + ((value43 * 0.3636363744735718f) + value45)));
        canvasview{canvas}.seta((value33 + ((value38 * 0.3636363744735718f) + value34)));
        store<U8>(frame, 2716, 9u);
        store<U32>(frame, 2712, 4432908u);
        store<U64>(value6, 8, 0ull);
        store<U64>(value6, 0, 0ull);
        value5 = 19780503u;
        value7 = 0u;
        do {
            value12 = udiv(value5, 53668u);
            value5 = (value5 + (value12 * 4294913628u)) * 40014u;
            value12 = value12 * 12211u;
            value5 = U32(U32(value5 < value12) ? 2147483563u : 0u) + (value5 - value12);
            store<U32>((value8 + (value7 << 2)), 0u, (value5 & 16777215u));
            ++value7;
            word0 = value7;
        } while (word0 != 24u);
        store<U64>(frame, 2836, 0ull);
        store<U32>(frame, 2832, U32(!load<U32>(frame, 2828)));
        worldlayers1101((frame + 2712u), canvas, 0.0f, 0u);
        canvasview{canvas}.settranslationbits(load<U64>(value10, 0));
        canvasview{canvas}.setmatrixcd(load<U64>(value11, 0));
        canvasview{canvas}.setmatrixab(load<U64>(frame, 2264));
        canvasview{canvas}.setdirty(1u);
        value9 = value9 + 8u;
        word0 = value9;
    } while (word0 != 4432872u);
    value11 = 140u;
    value10 = 19u;
    value15 = 173u;
    value8 = 23u;
    value9 = 31u;
    value17 = 31u;
    value16 = 31u;
    value5 = 31u;
    value7 = 31u;
    value19 = 31u;
    value14 = 23u;
    value12 = 19u;
done7:;
    if (!(U32(load<U8>(6314180u, 0)) & 1u)) {
        value6 = stackptr + 4294967232u;
        stackptr = value6;
        store<U32>(6314128u, 0, 6314064u);
        store<U32>(6314052u, 0, 6314020u);
        store<U32>(6314008u, 0, 6313752u);
        store<U32>(6314152u, 0, 4294967295u);
        store<U64>(6314132u, 0, 137438953472ull);
        store<U64>(6314056u, 0, 274877906944ull);
        store<U64>(6314012u, 0, 274877906944ull);
        store<U64>(6314144u, 0, 4ull);
        store<U8>(6314158u, 0, 0u);
        store<U16>(6314156u, 0, 0u);
        store<U16>(6314140u, 0, 0u);
        store<U8>(6314176u, 0, 0u);
        store<U8>(6314172u, 0, 0u);
        store<U8>(6314168u, 0, 0u);
        store<U8>(6314160u, 0, 0u);
        store<U64>(value6, 56, 69784829952ull);
        store<U64>(value6, 48, 0ull);
        store<U64>(value6, 40, 9223372037920129024ull);
        store<U64>(value6, 32, 2147483648ull);
        store<U64>(value6, 24, 1065353216ull);
        word0 = browserhooks624(6313752u, (value6 + 24u));
        store<U64>(value6, 16, 4728779609845268480ull);
        store<U64>(value6, 8, 13952151648847527936ull);
        value13 = value6 + 8u;
        word0 = mathusers483(6313752u, value13, 0.0f, 180.0f);
        word0 = mathusers483(6313752u, value13, 180.0f, 180.0f);
        store<U64>(value6, 56, 69784829952ull);
        store<U64>(value6, 48, 0ull);
        store<U64>(value6, 40, 1065353216ull);
        store<U64>(value6, 32, 0ull);
        store<U64>(value6, 24, 1065353216ull);
        word0 = browserhooks624(6313752u, (value6 + 24u));
        if (load<U8>(6314168u, 0)) {
            value13 = load<U32>(6314160u, 0);
            if (!value13) goto done49;
            value22 = load<U32>(value13, 0);
            store<U32>(value13, 0, (value22 - 1u));
            if (value22 != 1u) goto done49;
            indirect371((value13 + 4u));
            freeblock(value13);
        done49:;
            store<U8>(6314168u, 0, 0u);
        }
        if (load<U8>(6314176u, 0)) {
            value13 = load<U32>(6314172u, 0);
            if (value13 != 4294967295u) {
                releasepathid(value13);
                store<U32>(6314172u, 0, 4294967295u);
            }
            store<U8>(6314176u, 0, 0u);
        }
        clientmem::popframe(value6, 64);
        store<U8>(6314180u, 0, 1u);
    }
    if (!(U32(load<U8>(6314612u, 0)) & 1u)) {
        value6 = frame + 2712u;
        indirect410(value6, 413446u);
        owners768(6314184u, 6313752u, value6);
        owners443(value6);
        store<U8>(6314612u, 0, 1u);
    }
    store<U8>(frame, 46, value8);
    store<U8>(frame, 2705, value14);
    store<U8>(frame, 2704, value15);
    store<U8>(frame, 2706, value8);
    store<U16>(frame, 44, U32(load<U16>(frame, 2704)));
    setfillcolor(canvas, (frame + 44u));
    value6 = (U32(load<U16>(body, 4)) & 255u) == 61u;
    value8 = owners382((value6 ? 6314184u : 6313752u));
    if (load<U32>(value8, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid = canvasview{canvas}.id();
        word1 = load<U32>(value8, 0);
        fillstoredpath(canvasid, word1, U32(!U32(load<U8>((value6 ? 6314572u : 6314140u), 0u))));
    }
    store<U8>(frame, 42, value5);
    store<U8>(frame, 2697, value7);
    store<U8>(frame, 2696, value19);
    store<U8>(frame, 2698, value5);
    store<U16>(frame, 40, U32(load<U16>(frame, 2696)));
    setfillcolor(canvas, (frame + 40u));
    if (!(U32(load<U8>(6315044u, 0)) & 1u)) {
        value5 = frame + 2264u;
        owners1278(value5, 5.0f, 10.0f);
        value6 = frame + 1832u;
        owners1278(value6, -15.0f, 15.0f);
        value7 = frame + 2712u;
        owners563(value7, value5, value6);
        owners585(6314616u, value7, 6313752u);
        owners443(value7);
        owners443(value6);
        owners443(value5);
        store<U8>(6315044u, 0, 1u);
    }
    switch ((U32(load<U8>(body, 4)) - 56u)) {
        case 0: goto done57;
        case 1: goto done56;
        case 2: goto done56;
        case 3: goto done56;
        case 4: goto done56;
        case 5: goto done57;
        case 6: goto done56;
        case 7: goto done56;
        case 8: goto done56;
        case 9: goto done56;
        case 10: goto done56;
        case 11: goto done56;
        case 12: goto done56;
        case 13: goto done56;
        case 14: goto done56;
        case 15: goto done58;
        default: goto done56;
    }
done58:;
    if (!(U32(load<U8>(6315476u, 0)) & 1u)) {
        value5 = frame + 1832u;
        owners1278(value5, 7.0f, 6.0f);
        value6 = frame + 1400u;
        owners1278(value6, -13.0f, 11.0f);
        value7 = frame + 2264u;
        owners563(value7, value5, value6);
        value8 = frame + 2712u;
        owners585(value8, value7, 6313752u);
        value14 = frame + 536u;
        owners2528(value14, 15.0f);
        value15 = frame + 104u;
        owners2528(value15, -5.0f);
        value13 = frame + 968u;
        owners563(value13, value14, value15);
        owners585(6315048u, value8, value13);
        owners443(value13);
        owners443(value15);
        owners443(value14);
        owners443(value8);
        owners443(value7);
        owners443(value6);
        owners443(value5);
        store<U8>(6315476u, 0, 1u);
    }
    value5 = owners382(6314616u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid2 = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid2, word1, U32(!load<U8>(6315004u, 0)));
    }
    store<U8>(frame, 38, value18);
    store<U8>(frame, 97, value21);
    store<U8>(frame, 96, value20);
    store<U8>(frame, 98, value18);
    store<U16>(frame, 36, U32(load<U16>(frame, 96)));
    setfillcolor(canvas, (frame + 36u));
    value5 = owners382(6315048u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid3 = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid3, word1, U32(!load<U8>(6315436u, 0)));
    }
    store<U8>(frame, 34, value10);
    store<U8>(frame, 89, value12);
    store<U8>(frame, 88, value11);
    store<U8>(frame, 90, value10);
    store<U16>(frame, 32, U32(load<U16>(frame, 88)));
    setfillcolor(canvas, (frame + 32u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), -21.5f, -8.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), -21.5f, 8.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 13.5f, -11.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 13.5f, 11.0f, 1.5f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    goto done55;
done57:;
    value5 = owners382(6314616u);
    if (load<U32>(value5, 0) == 4294967295u) goto done55;
    applytransform(canvas);
    canvasid4 = canvasview{canvas}.id();
    word1 = load<U32>(value5, 0);
    fillstoredpath(canvasid4, word1, U32(!load<U8>(6315004u, 0)));
    goto done55;
done56:;
    if (!(U32(load<U8>(6315908u, 0)) & 1u)) {
        value5 = frame + 2712u;
        indirect410(value5, 413743u);
        owners585(6315480u, value5, 6313752u);
        owners443(value5);
        store<U8>(6315908u, 0, 1u);
    }
    if (!(U32(load<U8>(6316340u, 0)) & 1u)) {
        value5 = frame + 2712u;
        indirect410(value5, 413767u);
        owners585(6315912u, value5, 6313752u);
        owners443(value5);
        store<U8>(6316340u, 0, 1u);
    }
    if (!(U32(load<U8>(6316772u, 0)) & 1u)) {
        value5 = frame + 2712u;
        indirect410(value5, 413718u);
        owners585(6316344u, value5, 6313752u);
        owners443(value5);
        store<U8>(6316772u, 0, 1u);
    }
    value5 = owners382(6315480u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid5 = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid5, word1, U32(!load<U8>(6315868u, 0)));
    }
    value5 = owners382(6315912u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid6 = canvasview{canvas}.id();
        word1 = load<U32>(value5, 0);
        fillstoredpath(canvasid6, word1, U32(!load<U8>(6316300u, 0)));
    }
    value5 = owners382(6316344u);
    if (load<U32>(value5, 0) == 4294967295u) goto done55;
    applytransform(canvas);
    canvasid7 = canvasview{canvas}.id();
    word1 = load<U32>(value5, 0);
    fillstoredpath(canvasid7, word1, U32(!load<U8>(6316732u, 0)));
done55:;
    if (!(U32(load<U8>(6317204u, 0)) & 1u)) {
        browserhooks403(6316776u, 6313752u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6317204u, 0, 1u);
    }
    store<U8>(frame, 30, value10);
    store<U8>(frame, 81, value12);
    store<U8>(frame, 80, value11);
    store<U8>(frame, 82, value10);
    store<U16>(frame, 28, U32(load<U16>(frame, 80)));
    setfillcolor(canvas, (frame + 28u));
    if (U32(load<U8>(body, 4)) == 61u) {
        if (!(U32(load<U8>(6317636u, 0)) & 1u)) {
            browserhooks403(6317208u, 6314184u, 5.0f, 1u, 1u, 1.0f);
            store<U8>(6317636u, 0, 1u);
        }
        value5 = 6317596u;
        value7 = owners382(6317208u);
        word0 = value7;
        if (load<U32>(word0, 0) != 4294967295u) goto done69;
        goto done68;
    }
    value5 = 6317164u;
    value7 = owners382(6316776u);
    word0 = value7;
    if (load<U32>(word0, 0) == 4294967295u) goto done68;
done69:;
    applytransform(canvas);
    canvasid8 = canvasview{canvas}.id();
    word1 = load<U32>(value7, 0);
    fillstoredpath(canvasid8, word1, U32(!load<U8>(value5, 0)));
done68:;
    if (!(U32(load<U8>(body, 4)) != 61u)) goto branch72;
    store<U8>(frame, 26, value9);
    store<U8>(frame, 73, value17);
    store<U8>(frame, 72, value16);
    store<U8>(frame, 74, value9);
    store<U16>(frame, 24, U32(load<U16>(frame, 72)));
    setfillcolor(canvas, (frame + 24u));
    value46 = F64(load<F32>(body, 8));
    value47 = 0.0;
    if (entity) {
        value6 = entities::entityview{entity}.handle();
        value50 = (U64(((value6 & 32767u) ^ (value6 >> 15)))) * 3432918353ull;
        value50 = (value50 >> (32ull & 63)) ^ value50;
        value51 = (value50 & 127ull) * 72340172838076673ull;
        value5 = U32(value50) >> 7;
        entity = entities::entityview{entity}.registry();
        value10 = load<U32>(entity, 432);
        value7 = load<U32>(entity, 440);
        value11 = load<U32>(entity, 428);
        value8 = 0u;
    repeat74:;
        entity = value5 & value7;
        value50 = (load<U64>((value11 + entity), 0u)) ^ value51;
        value50 = ((value50 ^ 18446744073709551615ull) & (value50 - 72340172838076673ull)) & 9259542123273814144ull;
        if (!U32(!value50)) {
            do {
                value5 = value10 + ((((U32(U64(__builtin_ctzg(value50, 64))) >> 3) + entity) & value7) << 3);
                if (load<U32>(value5, 0) == value6) goto done75;
                value50 = (value50 - 1ull) & value50;
                wide0 = value50;
            } while (wide0 != 0ull);
        }
        value8 = value8 + 8u;
        value5 = value8 + entity;
        goto repeat74;
    done75:;
        word2 = load<U32>(value5, 4);
        word2 = (U32(load<U8>(word2, 12)) & 2u) >> 1;
        value47 = word2 ? 1.0 : 0.0;
    }
    value48 = expmone((F64(elapsed) * -0.013388613078852581));
    minimum = __builtin_wasm_min_f64((-value48), 1.0);
    value49 = U32(value48 > 0.0) ? 0.0 : minimum;
    value48 = ((value47 - value46) * value49) + value46;
    if (!U32(value49 > 0.0)) goto done78;
    if (value46 != value48) goto done78;
    value48 = nextfloat(value46, value47);
done78:;
    elapsed = F32(value48);
    store<F32>(body, 8, elapsed);
    value46 = 0.0;
    elapsedcast = F64(elapsed);
    if (elapsedcast > 0.001) {
        value47 = elapsedcast * 0.2;
        value48 = clockms();
        if (load<U8>(4648928u, 0)) {
            value46 = load<F64>(4648920u, 0);
            goto done80;
        }
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 16, 0u);
            entity = browserint(4614215u, 303300u, (frame + 16u));
            store<U8>(4648913u, 0, 1u);
            value5 = entity != 0u;
            store<U8>(4648912u, 0, value5);
            goto done82;
        }
        value5 = U32(load<U8>(4648912u, 0));
    done82:;
        value46 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value46);
    done80:;
        decimal1 = values453(((value48 - value46) * 0.03), 6.283185307179586);
        value46 = F64((F32((value47 * trigsine(decimal1)))));
    }
    elapsed = F32(trigcosine(value46));
    value38 = F32(trigsine(value46));
    value36 = -value38;
    entity = 4294967295u;
repeat84:;
    value7 = frame + 1848u;
    store<U64>(value7, 0, canvasview{canvas}.translationbits());
    value8 = frame + 1840u;
    store<U64>(value8, 0, canvasview{canvas}.matrixcd());
    store<U64>(frame, 1832, canvasview{canvas}.matrixab());
    canvasview{canvas}.setdirty(1u);
    canvastranslatex4 = canvasview{canvas}.translatex();
    canvasa4 = canvasview{canvas}.a();
    value35 = canvasa4 * 0.0f;
    canvasc4 = canvasview{canvas}.c();
    value34 = canvasc4 * 0.0f;
    value39 = canvastranslatex4 + (value35 + value34);
    value40 = value39 * 0.0f;
    value32 = canvastranslatex4 * 0.0f;
    value34 = value32 + (canvasa4 + value34);
    value5 = entity;
    value41 = F32(S32(value5));
    value35 = value32 + (value35 + (canvasc4 * value41));
    value32 = value40 + (value34 + (value35 * 0.0f));
    canvasview{canvas}.seta(value32);
    value33 = value40 + ((value34 * 0.0f) + value35);
    canvasview{canvas}.setc(value33);
    value37 = value39 + ((value34 * 25.0f) + (value35 * 5.0f));
    canvasview{canvas}.settranslatex(value37);
    canvastranslatey4 = canvasview{canvas}.translatey();
    canvasb4 = canvasview{canvas}.b();
    value40 = canvasb4 * 0.0f;
    canvasd4 = canvasview{canvas}.d();
    value39 = canvasd4 * 0.0f;
    value43 = canvastranslatey4 + (value40 + value39);
    value44 = value43 * 0.0f;
    value34 = canvastranslatey4 * 0.0f;
    value39 = value34 + (canvasb4 + value39);
    value40 = value34 + (value40 + (canvasd4 * value41));
    value34 = value44 + (value39 + (value40 * 0.0f));
    canvasview{canvas}.setb(value34);
    value35 = value44 + ((value39 * 0.0f) + value40);
    canvasview{canvas}.setd(value35);
    value39 = value43 + ((value39 * 25.0f) + (value40 * 5.0f));
    canvasview{canvas}.settranslatey(value39);
    if (F64(load<F32>(body, 8)) > 0.001) {
        canvasview{canvas}.settranslatey((value39 + ((value34 * 0.0f) + (value35 * 0.0f))));
        canvasview{canvas}.settranslatex((value37 + ((value32 * 0.0f) + (value33 * 0.0f))));
        value39 = value39 * 0.0f;
        canvasview{canvas}.setd((value39 + ((value34 * value36) + (value35 * elapsed))));
        value37 = value37 * 0.0f;
        canvasview{canvas}.setc((value37 + ((value32 * value36) + (value33 * elapsed))));
        canvasview{canvas}.setb((value39 + ((value34 * elapsed) + (value35 * value38))));
        canvasview{canvas}.seta((value37 + ((value32 * elapsed) + (value33 * value38))));
    }
    switch ((U32(load<U8>(body, 4)) - 56u)) {
        case 0: goto done88;
        case 1: goto done87;
        case 2: goto done87;
        case 3: goto done87;
        case 4: goto done87;
        case 5: goto done87;
        case 6: goto done87;
        case 7: goto done87;
        case 8: goto done87;
        case 9: goto done87;
        case 10: goto done87;
        case 11: goto done87;
        case 12: goto done87;
        case 13: goto done87;
        case 14: goto done87;
        case 15: goto done88;
        default: goto done87;
    }
done88:;
    if (!(U32(load<U8>(6318068u, 0)) & 1u)) {
        indirect410(6317640u, 413836u);
        store<U8>(6318068u, 0, 1u);
    }
    if (!(U32(load<U8>(6318500u, 0)) & 1u)) {
        entity = frame + 2264u;
        browserhooks403(entity, 6317640u, 3.0f, 1u, 1u, 1.0f);
        value6 = frame + 2712u;
        owners563(value6, 6317640u, entity);
        owners629(6318072u, value6);
        owners443(value6);
        owners443(entity);
        store<U8>(6318500u, 0, 1u);
    }
    entity = owners382(6318072u);
    if (load<U32>(entity, 0) != 4294967295u) {
        applytransform(canvas);
        canvasid9 = canvasview{canvas}.id();
        word1 = load<U32>(entity, 0);
        fillstoredpath(canvasid9, word1, U32(!load<U8>(6318460u, 0)));
    }
    if (U32(load<U8>(body, 4)) != 71u) goto done86;
    store<U8>(frame, 14, 0u);
    store<U8>(frame, 66, 0u);
    store<U16>(frame, 64, 207u);
    store<U16>(frame, 12, 207u);
    setfillcolor(canvas, (frame + 12u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 33.0f, 14.0f, 3.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 10, 0u);
    store<U8>(frame, 58, 0u);
    store<U16>(frame, 56, 255u);
    store<U16>(frame, 8, 255u);
    setfillcolor(canvas, (frame + 8u));
    beginpath(canvasview{canvas}.id());
    applytransform(canvas);
    arcpath(canvasview{canvas}.id(), 33.0f, 14.0f, 2.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(canvasview{canvas}.id());
    store<U8>(frame, 6, value9);
    store<U8>(frame, 49, value17);
    store<U8>(frame, 48, value16);
    store<U8>(frame, 50, value9);
    store<U16>(frame, 4, U32(load<U16>(frame, 48)));
    setfillcolor(canvas, (frame + 4u));
    goto done86;
done87:;
    if (!(U32(load<U8>(6318932u, 0)) & 1u)) {
        indirect410(6318504u, 413862u);
        store<U8>(6318932u, 0, 1u);
    }
    if (!(U32(load<U8>(6319364u, 0)) & 1u)) {
        entity = frame + 2264u;
        browserhooks403(entity, 6318504u, 3.0f, 1u, 1u, 1.0f);
        value6 = frame + 2712u;
        owners563(value6, 6318504u, entity);
        owners629(6318936u, value6);
        owners443(value6);
        owners443(entity);
        store<U8>(6319364u, 0, 1u);
    }
    entity = owners382(6318936u);
    if (load<U32>(entity, 0) == 4294967295u) goto done86;
    applytransform(canvas);
    canvasid10 = canvasview{canvas}.id();
    word1 = load<U32>(entity, 0);
    fillstoredpath(canvasid10, word1, U32(!load<U8>(6319324u, 0)));
done86:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 1832));
    canvasview{canvas}.settranslationbits(load<U64>(value7, 0));
    canvasview{canvas}.setmatrixcd(load<U64>(value8, 0));
    canvasview{canvas}.setdirty(1u);
    entity = value5 + 2u;
    if (S32(value5) < 0) goto repeat84;
branch72:;
    canvasview{canvas}.setmatrixab(load<U64>(frame, 3144));
    canvasview{canvas}.settranslationbits((load<U64>((frame + 3160u), 0u)));
    canvasview{canvas}.setmatrixcd((load<U64>((frame + 3152u), 0u)));
    canvasview{canvas}.setdirty(1u);
    clientmem::popframe(frame, 3168);
}

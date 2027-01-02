#include "functions.hpp"

// 原函式 855
void worldlayers855(U32 arg1, U32 arg2, F64 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1, word2;
    F32 value11 = 0, real0;
    F64 decimal1;
    F64 maximum;
    frame = clientmem::pushframe(16);
    value8 = load<U32>(arg2, 20);
    value4 = load<U32>(arg2, 0);
    value5 = load<U32>(value4, 76);
    if ((U32(load<U8>(value4, 59)) & 1u)) goto done2;
    value3 = load<U32>(value4, 0);
    if (!load<U32>(value3, 576)) goto done2;
    word0 = load<U32>(value3, 584);
    value3 = load<U32>(word0, 0);
    if (!value3) goto done2;
    value3 = load<U32>(value3, 12);
    if (!value3) goto done2;
    word0 = load<U32>(value3, 68);
    value8 = (load<U32>(word0, 20) & 8192u) ^ value8;
done2:;
    value10 = load<U32>(value4, 28);
    value6 = load<U32>(value4, 96);
    value3 = load<U32>(value4, 64);
    value9 = load<U32>(value4, 80);
    store<U8>(arg1, 12, 0u);
    store<F32>(arg1, 0, F32(arg3));
    value4 = U32(load<U8>(arg1, 13));
    if (!load<U8>(value5, 32)) {
        real0 = load<F32>(value5, 16);
        goto done3;
    }
    arg3 = clockms();
    real0 = load<F32>(value5, 16);
    value11 = load<F32>(value5, 20);
    decimal1 = (arg3 - load<F64>(value5, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - value11))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value11)));
done3:;
    value11 = real0;
    store<U32>(arg1, 8, value8);
    store<F32>(arg1, 4, value11);
    value6 = U32(load<U8>(value6, 12));
    value3 = U32(load<U8>(value3, 12));
    composeflash((frame + 8u), value9);
    store<U32>(arg1, 14, load<U32>(frame, 8));
    store<F32>(arg1, 20, (F32(((F64(U32(load<U8>(arg2, 15))) * 6.283185307179586) / 255.0))));
    store<U32>(arg1, 24, U32(load<U8>(arg2, 16)));
    store<U8>(arg1, 32, ((U32(load<U8>(value9, 13)) ^ 4294967295u) & 1u));
    word1 = load<U32>(arg2, 0);
    word1 = (U32(load<U8>(word1, 59)) << 5) & 32u;
    word2 = (value6 << 2) & 16u;
    arg2 = value6 << 1;
    word1 = word1 | (word2 | (((value6 >> 1) & 8u) | ((arg2 & 4u) | ((arg2 & 2u) | (U32(!value3) | (value4 & 4294967232u))))));
    store<U8>(arg1, 13, word1);
    word0 = arg1;
    arg1 = value10 & 32767u;
    arg1 = (((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u;
    arg1 = ((((arg1 ^ 39u) << 13) | (arg1 >> 19)) * 5u) - 430675100u;
    arg1 = ((arg1 ^ (arg1 >> 16)) ^ 4u) * 2246822507u;
    arg1 = ((arg1 >> 13) ^ arg1) * 3266489909u;
    arg3 = (F64(((arg1 >> 16) ^ arg1))) / 4294967295.0;
    value11 = F32((((arg3 + arg3) * 3.141592653589793) + -3.141592653589793));
    store<F32>(word0, 28, (F32(((U32(value11 >= 0.0f) ? 6.283185307179586 : -6.283185307179586) + F64(value11)))));
    clientmem::popframe(frame, 16);
}

// 原函式 869
void worldlayers869(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9) {
    U32 frame = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, word0;
    U32 word1, word2, word3, word5;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, real1;
    F32 real2, real3, real0, real4;
    F32 magnitude4;
    F32 magnitude5;
    F64 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, decimal0;
    F64 time_ms;
    F64 time_ms2;
    F64 magnitude3;
    F64 decimal1, decimal2, decimal3;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 magnitude;
    F64 magnitude2;
    F64 minimum7;
    F64 minimum8;
    F64 minimum9;
    F64 minimum10;
    F64 minimum11;
    F64 minimum12;
    F64 minimum13;
    F64 minimum14;
    F64 minimum15;
    F64 minimum16;
    F64 minimum17;
    F64 minimum18;
    F64 minimum19;
    U64 value30 = 0, value31 = 0, value32 = 0, value33 = 0, wide0, wide2;
    frame = clientmem::pushframe(1040);
    value11 = load<U32>(arg1, 16);
    if (!arg4) goto done3;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    if (!load<U32>(word0, 12)) goto done3;
    word0 = load<U32>(arg4, 84);
    word0 = resolveparent(word0);
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 0);
    word1 = load<U32>(word1, 12);
    word1 = load<U32>(word1, 84);
    if (!(word0 == resolveparent(word1))) {
    done3:;
        arg4 = 0u;
    }
    if (arg3 & 1u) {
        if (!load<U32>(arg5, 4)) {
            store<U32>(frame, 160, (load<U32>(arg8, 0) & 32767u));
            word0 = recordwriters440(4648784u, 128u, 366782u, (frame + 160u));
            store<U32>(arg5, 4, textlength(4648784u));
            store<U32>(arg5, 0, 4648784u);
        }
        arg8 = arg2 + 20u;
        value30 = load<U64>(arg5, 0);
        arg5 = U32(value30);
        value10 = textview{arg2, 20}.size(value12);
        word0 = value10;
        value13 = U32((value30 >> (32ull & 63)));
        word1 = value13;
        if (word0 == word1) {
            if (!value10) goto done10;
            word0 = load<U32>(arg2, 20);
            if (!(comparebytes((value12 ? word0 : arg8), arg5, value10))) goto done10;
        }
        if (load<U8>(arg2, 4)) {
            store<U8>(arg2, 4, 0u);
        }
        if (load<U8>(arg2, 16)) {
            store<U8>(arg2, 16, 0u);
        }
        assigntextbytes(arg8, arg5, value13);
    done10:;
        if (arg7) goto done7;
        arg5 = arg2 + 68u;
        word0 = !textview{arg2, 68}.size();
        if (!(!word0)) {
            if (!comparetextbytes(arg5, 4601969u, 0u)) goto done6;
        }
        if (load<U8>(arg2, 52)) {
            store<U8>(arg2, 52, 0u);
        }
        if (load<U8>((arg2 + 64u), 0u)) {
            store<U8>(arg2, 64, 0u);
        }
        if (S32(load<S8>(arg2, 79)) < 0) {
            store<U32>(arg2, 72, 0u);
            arg5 = load<U32>(arg2, 68);
            goto done17;
        }
        store<U8>(arg2, 79, 0u);
    done17:;
        store<U8>(arg5, 0, 0u);
        goto done6;
    }
    value26 = F64(load<F32>(arg2, 520));
    word2 = load<U32>(arg1, 4);
    decimal2 = load<F64>(word2, 0) * -0.013388613078852581;
    value25 = expmone(decimal2);
    minimum = __builtin_wasm_min_f64((-value25), 1.0);
    value27 = U32(value25 > 0.0) ? 0.0 : minimum;
    value25 = ((0.0 - value26) * value27) + value26;
    if (!U32(value27 > 0.0)) goto done19;
    if (value25 != value26) goto done19;
    value25 = nextfloat(value26, 0.0);
done19:;
    arg8 = 0u;
    store<U32>(arg2, 528, 0u);
    value14 = F32(value25);
    store<F32>(arg2, 520, value14);
    store<U32>(arg2, 272, 0u);
    goto done5;
done7:;
    store<U32>(frame, 148, arg6);
    store<U32>(frame, 144, arg7);
    strings539((arg2 + 48u), 402439u, (frame + 144u));
done6:;
    value26 = F64(load<F32>(arg2, 520));
    word2 = load<U32>(arg1, 4);
    value28 = load<F64>(word2, 0);
    value25 = expmone((value28 * -0.013388613078852581));
    minimum2 = __builtin_wasm_min_f64((-value25), 1.0);
    value27 = U32(value25 > 0.0) ? 0.0 : minimum2;
    value25 = ((1.0 - value26) * value27) + value26;
    if (!U32(value27 > 0.0)) goto done20;
    if (value25 != value26) goto done20;
    value25 = nextfloat(value26, 1.0);
done20:;
    value14 = F32(value25);
    store<F32>(arg2, 520, value14);
    if (arg4) {
        arg5 = load<U32>(arg4, 64);
        arg6 = load<U32>(arg4, 68);
        word0 = copymemory((arg2 + 96u), (arg6 + 272u), 124u);
        arg3 = frame + 608u;
        worldlayers855(arg3, arg6, 0.0);
        store<U8>(arg2, 256, U32(load<U8>(frame, 640)));
        store<U64>(arg2, 248, load<U64>(frame, 632));
        store<U64>(arg2, 240, load<U64>(frame, 624));
        store<U64>(arg2, 232, load<U64>(frame, 616));
        store<U64>(arg2, 224, load<U64>(frame, 608));
        store<U8>(arg2, 236, 1u);
        buildhealthmodel(arg3, arg5);
        word0 = copymemory((arg2 + 432u), arg3, 88u);
        word2 = load<U32>(arg4, 64);
        word2 = load<U8>(word2, 12);
        value27 = word2 ? 1.0 : 0.0;
        value26 = F64(load<F32>(arg2, 528));
        word2 = load<U32>(arg1, 4);
        decimal2 = load<F64>(word2, 0) * -0.013388613078852581;
        value25 = expmone(decimal2);
        minimum3 = __builtin_wasm_min_f64((-value25), 1.0);
        value28 = U32(value25 > 0.0) ? 0.0 : minimum3;
        value25 = ((value27 - value26) * value28) + value26;
        if (!U32(value28 > 0.0)) goto done22;
        if (value25 != value26) goto done22;
        value25 = nextfloat(value26, value27);
    done22:;
        store<U64>(arg2, 444, 1124204544ull);
        store<U32>(arg2, 228, 1103626240u);
        store<F32>(arg2, 528, F32(value25));
        store<U32>(arg2, 440, 1106247680u);
        store<U16>(arg2, 453, 1u);
        if (load<U8>(arg2, 516)) {
            store<U8>(arg2, 516, 0u);
        }
        arg5 = load<U32>(arg1, 8);
        arg3 = load<U32>(arg4, 84);
        word0 = arg3;
        if (!load<U8>(word0, 352)) {
            mathusers452(arg3);
        }
        decimal1 = load<F64>(arg3, 368);
        decimal1 = decimal1 - F64(load<F32>(arg5, 4));
        decimal2 = load<F64>(arg3, 360);
        decimal2 = decimal2 - F64(load<F32>(arg5, 0));
        store<F32>(arg2, 532, F32(recordreaders1249(decimal1, decimal2)));
        arg3 = load<U32>(arg4, 80);
        word0 = load<U32>(arg3, 0);
        arg4 = load<U32>(word0, 96);
        if (arg4) {
            word0 = 5u;
            if ((U32(load<U8>(arg4, 12)) & 8u)) goto done25;
        }
        word0 = load<U8>(arg3, 12);
    done25:;
        arg8 = U32((word0 & 255u) == 5u);
        value14 = load<F32>(arg2, 520);
        arg6 = 0u;
        word0 = 1u;
        goto done4;
    }
    if (arg3 & 4u) {
        arg8 = 0u;
        store<U32>(arg2, 432, 0u);
        store<F32>(arg2, 532, (F32(((value28 / 100.0) + F64(load<F32>(arg2, 532))))));
        value26 = F64(load<F32>(arg2, 528));
        value25 = ((0.0 - value26) * value27) + value26;
        if (!U32(value27 > 0.0)) goto done28;
        if (value25 != value26) goto done28;
        value25 = nextfloat(value26, 0.0);
    done28:;
        store<F32>(arg2, 528, F32(value25));
        arg6 = 1u;
        word0 = 1u;
        goto done4;
    }
    arg8 = 0u;
    store<U32>(arg2, 432, 0u);
    store<U32>(arg2, 238, 0u);
    store<U8>(arg2, 237, (U32(load<U8>(arg2, 237)) | 1u));
    word1 = load<U32>(arg1, 4);
    value25 = load<F64>(word1, 0);
    store<F32>(arg2, 532, (F32(((value25 / 100.0) + F64(load<F32>(arg2, 532))))));
    value26 = F64(load<F32>(arg2, 528));
    value25 = expmone((value25 * -0.013388613078852581));
    minimum4 = __builtin_wasm_min_f64((-value25), 1.0);
    value27 = U32(value25 > 0.0) ? 0.0 : minimum4;
    value25 = ((0.0 - value26) * value27) + value26;
    if (!U32(value27 > 0.0)) goto done29;
    if (value25 != value26) goto done29;
    value25 = nextfloat(value26, 0.0);
done29:;
    store<F32>(arg2, 528, F32(value25));
done5:;
    arg6 = 0u;
    word0 = 0u;
done4:;
    arg5 = word0;
    if (!(!U32(F64(value14) < 0.0001))) goto branch30;
    word0 = load<U32>(arg1, 12);
    value10 = load<U32>(word0, 0);
    savecanvas(load<U32>(value10, 228));
    value13 = copymemory(((frame + 264u) | 4u), value10, 184u);
    arg4 = arg1;
    value14 = 1.0f;
    value15 = load<F32>(arg2, 520);
    if (value15 != 1.0f) {
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        value25 = load<F64>(arg1, 168) * F64(value15);
        minimum5 = __builtin_wasm_min_f64(value25, 1.0);
        value25 = U32(value25 < 0.0) ? 0.0 : minimum5;
        store<F64>(arg1, 168, value25);
        setopacity(load<U32>(arg1, 228), F32(value25));
        value14 = load<F32>(arg2, 520);
    }
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value16 = load<F32>(arg1, 20);
    value18 = value16 * 0.0f;
    value15 = load<F32>(arg1, 4);
    value19 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value18 + ((value15 * 0.0f) + value19)));
    value20 = load<F32>(arg1, 16);
    value21 = value20 * 0.0f;
    value17 = load<F32>(arg1, 0);
    value22 = load<F32>(arg1, 8);
    store<F32>(arg1, 8, (value21 + ((value17 * 0.0f) + value22)));
    real1 = value21;
    value21 = value22 * 0.0f;
    store<F32>(arg1, 0, (real1 + (value17 + value21)));
    real1 = value18;
    value18 = value19 * 0.0f;
    store<F32>(arg1, 4, (real1 + (value15 + value18)));
    minimum6 = __builtin_wasm_min_f64(F64(value14), 1.0);
    value25 = U32(value14 < 0.0f) ? 0.0 : minimum6;
    value14 = F32((((1.0 - value25) * -300.0) + (value25 * 60.0)));
    store<F32>(arg1, 20, (value16 + ((value15 * value14) + value18)));
    store<F32>(arg1, 16, (value20 + ((value17 * value14) + value21)));
    word0 = load<U32>(arg4, 12);
    arg3 = load<U32>(word0, 0);
    savecanvas(load<U32>(arg3, 228));
    value12 = copymemory(((frame + 608u) | 4u), arg3, 184u);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U32>(arg1, 60, 1106247680u);
    setlinewidth(load<U32>(arg1, 228), 30.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (load<U32>(word0, 52) != 1u) {
        store<U32>(arg1, 52, 1u);
        setlinecap(load<U32>(arg1, 228), 1u);
        word0 = load<U32>(arg4, 12);
        word0 = load<U32>(word0, 0);
        goto done32;
    }
    word0 = arg1;
done32:;
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    movepath(load<U32>(arg1, 228), 0.0f, 0.0f);
    value14 = load<F32>(arg2, 228);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    linepath(load<U32>(arg1, 228), ((value14 + 20.0f) + 130.0f), 0.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(frame, 142, 0u);
    store<U8>(frame, 258, 0u);
    store<U16>(frame, 256, 0u);
    store<U16>(frame, 140, 0u);
    setstrokecolor(arg1, (frame + 140u));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
    value15 = load<F32>(arg2, 228);
    value17 = load<F32>(arg2, 444);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value16 = load<F32>(arg1, 16);
    value14 = load<F32>(arg1, 0);
    value17 = (value15 + 20.0f) + (value17 * 0.5f);
    value18 = load<F32>(arg1, 8);
    value19 = value18 * 0.0f;
    store<F32>(arg1, 16, (value16 + ((value14 * value17) + value19)));
    value20 = load<F32>(arg1, 20);
    value21 = value20 * 0.0f;
    value15 = load<F32>(arg1, 4);
    value22 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value21 + ((value15 * 0.0f) + value22)));
    value16 = value16 * 0.0f;
    store<F32>(arg1, 8, (value16 + (value18 + (value14 * 0.0f))));
    store<F32>(arg1, 0, (value16 + (value14 + value19)));
    value14 = value22 * 0.0f;
    store<F32>(arg1, 20, (value20 + ((value15 * value17) + value14)));
    store<F32>(arg1, 4, (value21 + (value15 + value14)));
    word0 = load<U32>(arg4, 12);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg4, 4);
    drawhealthlayers(word0, load<F64>(word1, 0), (arg2 + 260u), (arg2 + 432u));
    arg1 = copymemory(arg3, value12, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
    arg3 = arg2 + 224u;
    word0 = arg3;
    if (arg5) {
        real1 = 0.0f;
        goto done33;
    }
    word1 = load<U32>(arg4, 4);
    real1 = F32(load<F64>(word1, 0));
done33:;
    store<F32>(word0, 0, real1);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    if (arg6) {
        beginpath(load<U32>(arg1, 228));
        value14 = load<F32>(arg2, 228);
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        applytransform(arg1);
        arcpath(load<U32>(arg1, 228), 0.0f, 0.0f, (value14 + 3.0f), 0.0f, 6.2831854820251465f, 0u);
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        store<U8>(frame, 134, 0u);
        store<U8>(frame, 250, 0u);
        store<U16>(frame, 248, 0u);
        store<U16>(frame, 132, 0u);
        setfillcolor(arg1, (frame + 132u));
        word0 = load<U32>(arg4, 12);
        word0 = load<U32>(word0, 0);
        fillpath(load<U32>(word0, 228));
        if (!load<U8>(6304052u, 0)) {
            store<U8>(frame, 130, 255u);
            store<U8>(frame, 126, 0u);
            store<U8>(frame, 242, 255u);
            store<U16>(frame, 232, 0u);
            store<U8>(frame, 234, 0u);
            store<U16>(frame, 240, 65535u);
            store<U16>(frame, 128, 65535u);
            store<U16>(frame, 124, 0u);
            word0 = browserhooks402(6304004u, 418247u, 1u, 24.0f, (frame + 128u), 0.11999999731779099f, (frame + 124u));
            store<U8>(6304052u, 0, 1u);
        }
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        value19 = paths389(6304004u);
        value20 = load<F32>(6304044u, 0);
        value14 = load<F32>(6304048u, 0);
        store<U64>(frame, 624, load<U64>(arg1, 16));
        store<U64>(frame, 616, load<U64>(arg1, 8));
        store<U64>(frame, 608, load<U64>(arg1, 0));
        store<U8>(arg1, 48, 1u);
        value21 = load<F32>(arg1, 16);
        value16 = value21 * 0.0f;
        value15 = load<F32>(arg1, 0);
        value17 = load<F32>(arg1, 8);
        store<F32>(arg1, 0, (value16 + (value15 + (value17 * 0.0f))));
        store<F32>(arg1, 8, (value16 + (value17 + (value15 * 0.0f))));
        value22 = load<F32>(arg1, 20);
        value23 = value22 * 0.0f;
        value16 = load<F32>(arg1, 4);
        value18 = load<F32>(arg1, 12);
        store<F32>(arg1, 4, (value23 + (value16 + (value18 * 0.0f))));
        store<F32>(arg1, 12, (value23 + (value18 + (value16 * 0.0f))));
        real0 = value17;
        value17 = F32((((F64((F32((F64(value14) * -1.4))))) * 0.5) + 0.0));
        value23 = real0 * value17;
        word0 = arg1;
        real1 = value21;
        real2 = value15;
        decimal3 = 0.0;
        real4 = value19;
        value14 = value14 * value20;
        value14 = value14 + value14;
        if (__builtin_fabsf(value14) < 2147483648.0f) {
            word5 = __builtin_wasm_trunc_s_i32_f32(value14);
            goto done37;
        }
        word5 = 2147483648u;
    done37:;
        value14 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
        store<F32>(word0, 16, (real1 + ((real2 * value14) + value23)));
        store<F32>(arg1, 20, (value22 + ((value16 * value14) + (value18 * value17))));
        paths401(6304004u, arg1);
        store<U64>(arg1, 16, load<U64>(frame, 624));
        store<U64>(arg1, 8, load<U64>(frame, 616));
        store<U64>(arg1, 0, load<U64>(frame, 608));
        store<U8>(arg1, 48, 1u);
        goto done34;
    }
    if (arg8) {
        store<U8>(frame, 138, 0u);
        store<U8>(frame, 226, 0u);
        store<U16>(frame, 224, 0u);
        store<U16>(frame, 136, 0u);
        setfillcolor(arg1, (frame + 136u));
        word0 = load<U32>(arg4, 12);
        word0 = load<U32>(word0, 0);
        beginpath(load<U32>(word0, 228));
        value14 = load<F32>(arg2, 228);
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        applytransform(arg1);
        arcpath(load<U32>(arg1, 228), 0.0f, 0.0f, (value14 + 3.0f), 0.0f, 6.2831854820251465f, 0u);
        word0 = load<U32>(arg4, 12);
        word0 = load<U32>(word0, 0);
        fillpath(load<U32>(word0, 228));
        goto done34;
    }
    paths616(arg1, (arg2 + 96u), arg3);
done34:;
    if (!arg7) goto done40;
    if (arg9) goto done40;
    value19 = load<F32>(arg2, 92);
    value14 = load<F32>(arg2, 228);
    word1 = load<U32>(arg4, 12);
    arg1 = load<U32>(word1, 0);
    store<U64>(frame, 624, load<U64>(arg1, 16));
    store<U64>(frame, 616, load<U64>(arg1, 8));
    store<U64>(frame, 608, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value20 = load<F32>(arg1, 16);
    value16 = value20 * 0.0f;
    value15 = load<F32>(arg1, 0);
    value17 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value16 + (value15 + (value17 * 0.0f))));
    store<F32>(arg1, 8, (value16 + (value17 + (value15 * 0.0f))));
    value21 = load<F32>(arg1, 20);
    value22 = value21 * 0.0f;
    value16 = load<F32>(arg1, 4);
    value18 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value22 + (value16 + (value18 * 0.0f))));
    store<F32>(arg1, 12, (value22 + (value18 + (value16 * 0.0f))));
    real2 = value15 * value14;
    value15 = F32((((F64((F32((F64(value19) * -1.4))))) * 0.5) + 24.0));
    store<F32>(arg1, 16, (value20 + (real2 + (value17 * value15))));
    store<F32>(arg1, 20, (value21 + ((value16 * value14) + (value18 * value15))));
    paths401((arg2 + 48u), arg1);
    store<U64>(arg1, 16, load<U64>(frame, 624));
    store<U64>(arg1, 8, load<U64>(frame, 616));
    store<U64>(arg1, 0, load<U64>(frame, 608));
    store<U8>(arg1, 48, 1u);
done40:;
    if (!arg9) goto branch42;
    word0 = load<U32>(value11, 0);
    arg1 = load<U32>(word0, 1388);
    arg5 = load<U32>(arg1, 0);
    word0 = arg5;
    if (!load<U32>(word0, 520)) goto done44;
    word0 = load<U32>(arg5, 528);
    arg3 = load<U32>(word0, 0);
    word0 = arg3;
    if (!word0) goto done44;
    word0 = mapproperties((arg3 + 24u));
    if (load<U8>(word0, 137)) goto done43;
    arg5 = load<U32>(arg1, 0);
done44:;
    if (load<U8>(arg5, 3)) {
        word0 = load<U32>(arg5, 1388);
        if ((U32(load<U8>(word0, 492)) & 1u)) goto done43;
    }
    if (!(!load<U8>(6304912u, 0))) goto branch46;
    arg6 = clientmem::pushframe(1744);
    store<U8>(arg6, 48, 0u);
    store<U8>(arg6, 40, 0u);
    store<U8>(arg6, 96, 0u);
    store<U8>(arg6, 88, 0u);
    store<U8>(arg6, 84, 0u);
    store<U64>(arg6, 72, 4719772410523796111ull);
    store<U16>(arg6, 68, 0u);
    store<U8>(arg6, 100, 0u);
    store<U8>(arg6, 132, 0u);
    store<U8>(arg6, 136, 0u);
    store<U8>(arg6, 144, 0u);
    store<U32>(arg6, 112, 16777215u);
    store<U16>(arg6, 116, 0u);
    store<U64>(arg6, 120, 4719772410523796111ull);
    store<U8>(arg6, 63, 0u);
    store<U8>(arg6, 36, 0u);
    store<U8>(arg6, 32, 0u);
    store<U8>(arg6, 111, 0u);
    store<U8>(arg6, 80, 0u);
    store<U32>(arg6, 64, 16777215u);
    store<U8>(arg6, 52, 0u);
    store<U8>(arg6, 128, 0u);
    store<U8>(arg6, 159, 0u);
    store<U64>(arg6, 168, 4719772410523796111ull);
    store<U16>(arg6, 164, 0u);
    store<U32>(arg6, 160, 16777215u);
    store<U8>(arg6, 148, 0u);
    store<U32>(arg6, 176, 443412u);
    owners424((arg6 + 180u));
    store<U32>(arg6, 615, 0u);
    store<U32>(arg6, 612, 0u);
    store<U32>(arg6, 800, 0u);
    store<U32>(arg6, 752, 0u);
    store<U64>(arg6, 744, 0ull);
    store<U32>(arg6, 696, 0u);
    store<U64>(arg6, 688, 0ull);
    store<U32>(arg6, 640, 0u);
    store<U64>(arg6, 632, 0ull);
    store<U32>(arg6, 624, 4294967295u);
    store<U8>(arg6, 621, 0u);
    store<U16>(arg6, 619, 257u);
    store<U32>(arg6, 832, 0u);
    store<U8>(arg6, 824, 0u);
    store<U8>(arg6, 816, 0u);
    store<U16>(arg6, 804, 0u);
    store<U32>(arg6, 176, 4428252u);
    store<U32>(arg6, 856, 0u);
    arg3 = arg6 + 864u;
    store<U32>(arg6, 880, arg3);
    store<U64>(arg6, 848, 0ull);
    store<U32>(arg3, 0, 4429056u);
    store<U32>(arg6, 868, 633u);
    store<U32>(arg6, 12, 633u);
    store<U32>(arg6, 8, 4429056u);
    store<U64>(arg6, 840, 4417130516512768000ull);
    store<U32>(arg6, 24, (arg6 + 8u));
    store<U8>(arg6, 904, U32(load<U8>(arg6, 48)));
    store<U64>(arg6, 896, load<U64>(arg6, 40));
    store<U32>(arg6, 916, load<U32>(arg6, 60));
    store<U32>(arg6, 60, 0u);
    store<U64>(arg6, 888, load<U64>(arg6, 32));
    store<U64>(arg6, 908, load<U64>(arg6, 52));
    store<U64>(arg6, 52, 0ull);
    store<U64>(arg6, 928, load<U64>(arg6, 72));
    store<U64>(arg6, 920, load<U64>(arg6, 64));
    store<U8>(arg6, 952, U32(load<U8>(arg6, 96)));
    store<U64>(arg6, 944, load<U64>(arg6, 88));
    store<U64>(arg6, 936, load<U64>(arg6, 80));
    store<U32>(arg6, 964, load<U32>(arg6, 108));
    store<U64>(arg6, 956, load<U64>(arg6, 100));
    store<U32>(arg6, 108, 0u);
    store<U64>(arg6, 100, 0ull);
    store<U64>(arg6, 976, load<U64>(arg6, 120));
    store<U64>(arg6, 968, load<U64>(arg6, 112));
    store<U8>(arg6, 1000, U32(load<U8>(arg6, 144)));
    store<U64>(arg6, 992, load<U64>(arg6, 136));
    store<U64>(arg6, 984, load<U64>(arg6, 128));
    store<U32>(arg6, 1012, load<U32>(arg6, 156));
    store<U64>(arg6, 1004, load<U64>(arg6, 148));
    store<U32>(arg6, 156, 0u);
    store<U64>(arg6, 148, 0ull);
    store<U64>((arg6 + 1024u), 0u, load<U64>(arg6, 168));
    arg9 = arg6 + 1016u;
    store<U64>(arg9, 0, load<U64>(arg6, 160));
    value11 = arg6 + 176u;
    arg7 = recordwriters367((arg6 + 1032u), value11);
    store<U32>(arg7, 0, 4428252u);
    store<U16>((arg6 + 1660u), 0u, U32(load<U16>(arg6, 804)));
    store<U64>((arg6 + 1672u), 0u, load<U64>(arg6, 816));
    store<U64>((arg6 + 1680u), 0u, load<U64>(arg6, 824));
    store<U32>((arg6 + 1688u), 0u, load<U32>(arg6, 832));
    arg1 = load<U32>(arg6, 848);
    store<U32>(arg6, 848, 0u);
    store<U32>((arg6 + 1704u), 0u, arg1);
    value30 = load<U64>(arg6, 852);
    store<U64>(arg6, 852, 0ull);
    store<U64>((arg6 + 1708u), 0u, value30);
    store<U64>(arg6, 1664, load<U64>(arg6, 808));
    store<U64>(arg6, 1696, load<U64>(arg6, 840));
    arg1 = arg6 + 1720u;
    arg5 = arg6 + 1664u;
    arg8 = load<U32>(arg6, 880);
    word0 = arg8;
    if (!word0) {
        store<U32>((arg6 + 1736u), 0u, 0u);
        goto done47;
    }
    if (arg3 == arg8) {
        store<U32>(arg6, 1736, arg1);
        word0 = arg3;
        word1 = arg1;
        word2 = load<U32>(arg6, 864);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        goto done47;
    }
    store<U32>(arg6, 880, 0u);
    store<U32>(arg6, 1736, arg8);
done47:;
    store<U64>(6304056u, 0, load<U64>(arg6, 888));
    store<U8>(6304072u, 0, U32(load<U8>(arg6, 904)));
    store<U64>(6304064u, 0, load<U64>(arg6, 896));
    store<U32>(6304084u, 0, load<U32>(arg6, 916));
    store<U64>(6304076u, 0, load<U64>(arg6, 908));
    store<U64>(arg6, 908, 0ull);
    store<U32>(arg6, 916, 0u);
    store<U64>(6304096u, 0, load<U64>(arg6, 928));
    store<U64>(6304088u, 0, load<U64>(arg6, 920));
    store<U64>(6304104u, 0, load<U64>(arg6, 936));
    store<U64>(6304112u, 0, load<U64>(arg6, 944));
    store<U8>(6304120u, 0, U32(load<U8>(arg6, 952)));
    store<U32>(6304132u, 0, load<U32>(arg6, 964));
    store<U64>(6304124u, 0, load<U64>(arg6, 956));
    store<U64>(arg6, 956, 0ull);
    store<U32>(arg6, 964, 0u);
    store<U64>(6304144u, 0, load<U64>(arg6, 976));
    store<U64>(6304136u, 0, load<U64>(arg6, 968));
    store<U64>(6304152u, 0, load<U64>(arg6, 984));
    store<U64>(6304160u, 0, load<U64>(arg6, 992));
    store<U8>(6304168u, 0, U32(load<U8>(arg6, 1000)));
    store<U32>(6304180u, 0, load<U32>(arg6, 1012));
    store<U64>(6304172u, 0, load<U64>(arg6, 1004));
    store<U64>(arg6, 1004, 0ull);
    store<U32>(arg6, 1012, 0u);
    store<U64>(6304192u, 0, load<U64>(arg9, 8));
    store<U64>(6304184u, 0, load<U64>(arg6, 1016));
    word0 = recordwriters367(6304200u, arg7);
    store<U32>(6304200u, 0, 4428252u);
    store<U16>(6304828u, 0, U32(load<U16>(arg6, 1660)));
    arg8 = load<U32>(arg5, 24);
    value30 = load<U64>(arg5, 16);
    value31 = load<U64>(arg5, 8);
    value32 = load<U64>(arg5, 0);
    store<U64>(6304864u, 0, load<U64>(arg6, 1696));
    store<U32>(6304872u, 0, load<U32>(arg6, 1704));
    store<U64>(6304876u, 0, load<U64>(arg6, 1708));
    store<U64>(6304832u, 0, value32);
    store<U64>(6304840u, 0, value31);
    store<U64>(6304848u, 0, value30);
    store<U32>(6304856u, 0, arg8);
    store<U64>(arg6, 1708, 0ull);
    store<U32>(arg6, 1704, 0u);
    arg5 = load<U32>((arg6 + 1736u), 0u);
    word0 = arg5;
    if (!word0) {
        store<U32>(6304904u, 0, 0u);
        goto done50;
    }
    if (arg1 == arg5) {
        store<U32>(6304904u, 0, 6304888u);
        word0 = arg1;
        word1 = 6304888u;
        word2 = load<U32>(arg6, 1720);
        word2 = load<U32>(word2, 12);
        reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
        arg5 = load<U32>(arg6, 1736);
        word1 = arg5;
        if (arg1 == word1) {
            word0 = load<U32>(arg6, 1720) + 16u;
            goto done53;
        }
        if (!arg5) goto done50;
        arg1 = arg5;
        word0 = load<U32>(arg1, 0) + 20u;
    done53:;
        arg5 = word0;
        word0 = arg1;
        word1 = load<U32>(arg5, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        goto done50;
    }
    store<U32>(6304904u, 0, arg5);
    store<U32>(arg6, 1736, 0u);
done50:;
    store<U32>(arg6, 1704, 0u);
    freeblock(load<U32>(arg6, 1712));
    word0 = owners370(arg7);
    textview{arg6, 1004}.release();
    textview{arg6, 956}.release();
    textview{arg6, 908}.release();
    arg1 = load<U32>(arg6, 880);
    word1 = arg1;
    if (arg3 == word1) {
        word0 = load<U32>(arg6, 864) + 16u;
        goto done59;
    }
    if (arg1) {
        arg3 = arg1;
        word0 = load<U32>(arg3, 0) + 20u;
    done59:;
        arg1 = word0;
        word0 = arg3;
        word1 = load<U32>(arg1, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    store<U32>(arg6, 848, 0u);
    freeblock(load<U32>(arg6, 856));
    word0 = owners370(value11);
    textview{arg6, 148}.release();
    textview{arg6, 100}.release();
    textview{arg6, 52}.release();
    arg1 = load<U32>(arg6, 24);
    word0 = arg1;
    if (word0 == (arg6 + 8u)) {
        arg1 = arg6 + 8u;
        word0 = load<U32>(arg6, 8) + 16u;
        goto done65;
    }
    if (arg1) {
        word0 = load<U32>(arg1, 0) + 20u;
    done65:;
        arg3 = word0;
        word0 = arg1;
        word1 = load<U32>(arg3, 0);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
    }
    clientmem::popframe(arg6, 1744);
    store<U8>(6304912u, 0, 1u);
branch46:;
    word1 = load<U32>(arg4, 12);
    arg8 = load<U32>(word1, 0);
    arg1 = arg8;
    store<U64>(frame, 216, load<U64>(arg1, 16));
    store<U64>(frame, 208, load<U64>(arg8, 8));
    store<U64>(frame, 200, load<U64>(arg8, 0));
    value18 = load<F32>(arg2, 228);
    store<U8>(arg8, 48, 1u);
    value19 = load<F32>(arg8, 20);
    value20 = value19 * 0.0f;
    value14 = load<F32>(arg8, 4);
    value15 = load<F32>(arg8, 12);
    store<F32>(arg8, 12, (value20 + ((value14 * 0.0f) + value15)));
    value21 = load<F32>(arg1, 16);
    value22 = value21 * 0.0f;
    value17 = load<F32>(arg8, 0);
    value16 = load<F32>(arg8, 8);
    store<F32>(arg8, 8, (value22 + ((value17 * 0.0f) + value16)));
    store<F32>(arg8, 4, (value20 + (value14 + (value15 * 0.0f))));
    store<F32>(arg8, 0, (value22 + (value17 + (value16 * 0.0f))));
    real2 = value14;
    value14 = value18 + 20.0f;
    store<F32>(arg8, 20, (value19 + ((real2 * value14) + (value15 * 18.0f))));
    store<F32>(arg1, 16, (value21 + ((value17 * value14) + (value16 * 18.0f))));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    word0 = arg1;
    if (load<U32>(word0, 52) != 1u) {
        store<U32>(arg1, 52, 1u);
        setlinecap(load<U32>(arg1, 228), 1u);
        word0 = load<U32>(arg4, 12);
        word0 = load<U32>(word0, 0);
        goto done67;
    }
    word0 = arg1;
done67:;
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    movepath(load<U32>(arg1, 228), 6.0f, 6.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    linepath(load<U32>(arg1, 228), 124.0f, 6.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U32>(arg1, 60, 1097859072u);
    setlinewidth(load<U32>(arg1, 228), 15.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(frame, 114, 0u);
    store<U8>(frame, 194, 0u);
    store<U16>(frame, 192, 0u);
    store<U16>(frame, 112, 0u);
    setstrokecolor(arg1, (frame + 112u));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    strokepath(load<U32>(arg1, 228));
    word0 = load<U32>(arg4, 12);
    arg5 = load<U32>(word0, 0);
    word0 = load<U32>(arg4, 4);
    value28 = load<F64>(word0, 0);
    arg9 = load<U32>(6304856u, 0);
    if (!(U32(load<U8>(6257176u, 0)) & 1u)) {
        store<U8>(6257176u, 0, 1u);
    }
    arg1 = frame + 608u;
    owners418(arg1, arg5, 0.0f, 0.0f, 130.0f, 12.0f);
    store<U8>(6304828u, 0, 0u);
    owners426(6304200u, arg1);
    if (!U32(load<U8>((frame + 1036u), 0u))) goto done69;
    arg1 = load<U32>(frame, 1032);
    word0 = arg1;
    if (word0 == 4294967295u) goto done69;
    releasepathid(arg1);
    store<U32>(frame, 1032, 4294967295u);
done69:;
    if (!U32(load<U8>((frame + 1028u), 0u))) goto done70;
    arg1 = load<U32>(frame, 1020);
    word0 = arg1;
    if (!word0) goto done70;
    arg3 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, (arg3 - 1u));
    if (arg3 != 1u) goto done70;
    indirect371((arg1 + 4u));
    freeblock(arg1);
done70:;
    if (!(U32(load<U8>(frame, 996)) & 1u)) goto done71;
    arg1 = load<U32>(frame, 988);
    word0 = arg1;
    if (!word0) goto done71;
    freeblock(arg1);
done71:;
    if (!(U32(load<U8>(frame, 920)) & 1u)) goto done72;
    arg1 = load<U32>(frame, 912);
    word0 = arg1;
    if (!word0) goto done72;
    freeblock(arg1);
done72:;
    if (!(U32(load<U8>(frame, 876)) & 1u)) goto done73;
    arg1 = load<U32>(frame, 868);
    word0 = arg1;
    if (!word0) goto done73;
    freeblock(arg1);
done73:;
    clientstate::ensurediscovery();
    if (!(clientstate::discoveryactive::get())) goto branch76;
    if (load<U8>(6257168u, 0)) {
        word0 = load<U32>(6257124u, 0);
        arg3 = load<U8>(6257131u, 0);
        arg6 = S32((arg3 << 24)) >> (24 & 31);
        value11 = S32(arg6) < 0;
        value12 = value11 ? word0 : arg3;
        word0 = value12;
        word1 = load<U32>(5650740u, 0);
        arg1 = load<U8>(5650747u, 0);
        word2 = arg1;
        arg1 = S32(S8(arg1)) < 0;
        word3 = arg1;
        if (word0 != (word3 ? word1 : word2)) goto done81;
        word0 = load<U32>(5650736u, 0);
        arg1 = arg1 ? word0 : 5650736u;
        arg7 = 6257120u;
        if (!value11) {
            if (!arg6) goto done77;
            do {
                word0 = load<U8>(arg7, 0);
                if (word0 != U32(load<U8>(arg1, 0))) goto done81;
                ++arg1;
                ++arg7;
                --arg3;
            } while (arg3);
            goto done77;
        }
        if (!value12) goto done77;
        arg7 = load<U32>(6257120u, 0);
        word0 = arg7;
        if (!((comparebytes((value11 ? word0 : 6257120u), arg1, value12)))) {
            goto done77;
        done81:;
            if (S32(arg6) >= 0) goto done79;
            arg7 = load<U32>(6257120u, 0);
        }
        freeblock(arg7);
    done79:;
        store<U8>(6257168u, 0, 0u);
    }
    store<U64>(6257160u, 0, 0ull);
    store<U64>(6257152u, 0, 0ull);
    store<U64>(6257144u, 0, 0ull);
    store<U64>(6257136u, 0, 0ull);
    store<U64>(6257128u, 0, 0ull);
    store<U64>(6257120u, 0, 0ull);
    time_ms = clockms();
    store<U8>(6257168u, 0, 1u);
    store<U64>(6257152u, 0, 4294967296ull);
    store<F64>(6257144u, 0, time_ms);
    store<U16>(6257160u, 0, 0u);
    arg3 = load<U8>(5650747u, 0);
    arg1 = U32(S32((arg3 << 24)) >> (24 & 31));
    if (S32(load<S8>(6257131u, 0)) >= 0) {
        if (S32(arg1) >= 0) {
            store<U32>(6257128u, 0, load<U32>(5650744u, 0));
            store<U64>(6257120u, 0, load<U64>(5650736u, 0));
            goto done84;
        }
        word1 = load<U32>(5650736u, 0);
        word2 = load<U32>(5650740u, 0);
        word0 = assigninlinetext(6257120u, word1, word2);
        goto done84;
    }
    word1 = load<U32>(5650736u, 0);
    arg1 = S32(arg1) < 0;
    word2 = load<U32>(5650740u, 0);
    word0 = assignheaptext(6257120u, (arg1 ? word1 : 5650736u), (arg1 ? word2 : arg3));
done84:;
    arg3 = load<U32>(5662388u, 0);
    store<U32>(6257156u, 0, arg3);
    word0 = 6257152u;
    if (arg3 <= 199u) {
        decimal1 = F64(S64(load<U64>(5662392u, 0)));
        if (arg3 >= 2u) {
            value31 = 1ull;
            arg1 = 0u;
            decimal2 = (powerof(1.05, (F64(((arg3 << 1) - 1u))))) * (F64(((arg3 * 82u) + 21u)));
            value25 = values379(decimal2);
            magnitude = __builtin_fabs(value25);
            if (magnitude < 9.223372036854776e+18) {
                wide2 = __builtin_wasm_trunc_s_i64_f64(value25);
                goto done90;
            }
            wide2 = 9223372036854775808ull;
        done90:;
            value30 = wide2;
            if (!wide2) {
                arg6 = 0u;
                wide2 = 0ull;
                goto done89;
            }
            arg7 = 0u;
            do {
                arg3 = arg7;
                arg6 = arg1;
                value31 = value31 * 10ull;
                value32 = value30 + 9ull;
                wide2 = value30;
                value30 = sdiv<S64>(value30, 10ull);
                value33 = wide2 + (value30 * 18446744073709551606ull);
                arg7 = U32(value33);
                arg1 = arg3;
            } while (value32 > 18ull);
            wide2 = value33 & 255ull;
        done89:;
            value30 = wide2;
            wide2 = udiv(value31, 100ull) * U64(U64(U64(U32(arg1 + U32((arg6 & 255u) > 4u)))) & 255ull);
            decimal2 = F64(S64((wide2 + (udiv(value31, 10ull) * value30))));
            goto done88;
        }
        decimal2 = 15.0;
    done88:;
        decimal1 = decimal1 / decimal2;
        goto done87;
    }
    decimal1 = 1.0;
done87:;
    store<F32>(word0, 0, F32(decimal1));
done77:;
    arg3 = load<U32>(5662388u, 0);
    store<U32>(6257132u, 0, arg3);
    word0 = 6257136u;
    if (arg3 <= 199u) {
        decimal1 = F64(S64(load<U64>(5662392u, 0)));
        if (arg3 >= 2u) {
            value31 = 1ull;
            arg1 = 0u;
            decimal2 = (powerof(1.05, (F64(((arg3 << 1) - 1u))))) * (F64(((arg3 * 82u) + 21u)));
            value25 = values379(decimal2);
            magnitude2 = __builtin_fabs(value25);
            if (magnitude2 < 9.223372036854776e+18) {
                wide2 = __builtin_wasm_trunc_s_i64_f64(value25);
                goto done97;
            }
            wide2 = 9223372036854775808ull;
        done97:;
            value30 = wide2;
            if (!wide2) {
                arg6 = 0u;
                wide2 = 0ull;
                goto done96;
            }
            arg7 = 0u;
            do {
                arg3 = arg7;
                arg6 = arg1;
                value31 = value31 * 10ull;
                value32 = value30 + 9ull;
                wide2 = value30;
                value30 = sdiv<S64>(value30, 10ull);
                value33 = wide2 + (value30 * 18446744073709551606ull);
                arg7 = U32(value33);
                arg1 = arg3;
            } while (value32 > 18ull);
            wide2 = value33 & 255ull;
        done96:;
            value30 = wide2;
            wide2 = udiv(value31, 100ull) * U64(U64(U64(U32(arg1 + U32((arg6 & 255u) > 4u)))) & 255ull);
            decimal2 = F64(S64((wide2 + (udiv(value31, 10ull) * value30))));
            goto done95;
        }
        decimal2 = 15.0;
    done95:;
        decimal1 = decimal1 / decimal2;
        goto done94;
    }
    decimal1 = 1.0;
done94:;
    store<F32>(word0, 0, F32(decimal1));
branch76:;
    if (load<U32>(arg5, 52) != 1u) {
        store<U32>(arg5, 52, 1u);
        setlinecap(load<U32>(arg5, 228), 1u);
    }
    if (!arg9) {
        if (load<F32>(6304100u, 0) == 10.199999809265137f) goto done105;
        store<U32>(6304100u, 0, 1092825907u);
        if (load<U8>(6304060u, 0)) {
            store<U8>(6304060u, 0, 0u);
        }
        if (!load<U8>(6304072u, 0)) goto done105;
        store<U8>(6304072u, 0, 0u);
    done105:;
        if (load<F32>(6304148u, 0) == 9.0f) goto done102;
        store<U32>(6304148u, 0, 1091567616u);
        if (load<U8>(6304108u, 0)) {
            store<U8>(6304108u, 0, 0u);
        }
        if (load<U8>(6304120u, 0)) goto done103;
        goto done102;
    }
    beginpath(load<U32>(arg5, 228));
    applytransform(arg5);
    movepath(load<U32>(arg5, 228), 6.0f, 6.0f);
    applytransform(arg5);
    linepath(load<U32>(arg5, 228), 124.0f, 6.0f);
    store<U32>(arg5, 60, 1094713344u);
    setlinewidth(load<U32>(arg5, 228), 12.0f);
    store<U8>(frame, 110, 51u);
    store<U8>(frame, 602, 51u);
    store<U16>(frame, 600, 13107u);
    store<U16>(frame, 108, 13107u);
    setstrokecolor(arg5, (frame + 108u));
    applytransform(arg5);
    strokepath(load<U32>(arg5, 228));
    if (load<F32>(6304100u, 0) == 4.800000190734863f) goto done108;
    store<U32>(6304100u, 0, 1083808154u);
    if (load<U8>(6304060u, 0)) {
        store<U8>(6304060u, 0, 0u);
    }
    if (!load<U8>(6304072u, 0)) goto done108;
    store<U8>(6304072u, 0, 0u);
done108:;
    if (load<F32>(6304148u, 0) == 4.199999809265137f) goto done102;
    store<U32>(6304148u, 0, 1082549862u);
    if (load<U8>(6304108u, 0)) {
        store<U8>(6304108u, 0, 0u);
    }
    if (!load<U8>(6304120u, 0)) goto done102;
done103:;
    store<U8>(6304120u, 0, 0u);
done102:;
    if (load<F32>(6304196u, 0) == 4.800000190734863f) goto done111;
    store<U32>(6304196u, 0, 1083808154u);
    if (load<U8>(6304156u, 0)) {
        store<U8>(6304156u, 0, 0u);
    }
    if (!load<U8>(6304168u, 0)) goto done111;
    store<U8>(6304168u, 0, 0u);
done111:;
    if (!(load<U8>(6257168u, 0))) goto branch114;
    arg7 = 0u;
    time_ms2 = clockms();
    value14 = F32((time_ms2 - load<F64>(6257144u, 0)));
    if (value14 > 0.0f) {
        store<F64>(6257144u, 0, clockms());
        store<U8>(6257161u, 0, 0u);
        if (load<U8>(6257160u, 0)) {
            value26 = F64(load<F32>(6257152u, 0));
            value25 = expmone((F64(value14) * -0.013388613078852581));
            minimum7 = __builtin_wasm_min_f64((-value25), 1.0);
            value27 = U32(value25 > 0.0) ? 0.0 : minimum7;
            value25 = ((0.0 - value26) * value27) + value26;
            if (!U32(value27 > 0.0)) goto done119;
            if (value25 != value26) goto done119;
            value25 = nextfloat(value26, 0.0);
        done119:;
            value14 = F32(value25);
            store<F32>(6257152u, 0, value14);
            if (!U32(F64(value14) < 0.001)) goto done115;
            store<U8>(6257160u, 0, 0u);
            goto done115;
        }
        arg1 = load<U32>(6257132u, 0);
        word0 = arg1;
        arg3 = load<U32>(6257156u, 0);
        word1 = arg3;
        if (word0 > word1) {
            value26 = F64(load<F32>(6257152u, 0));
            value25 = expmone((F64(value14) * -0.013388613078852581));
            minimum8 = __builtin_wasm_min_f64((-value25), 1.0);
            value27 = U32(value25 > 0.0) ? 0.0 : minimum8;
            value25 = ((1.0 - value26) * value27) + value26;
            if (!U32(value27 > 0.0)) goto done121;
            if (value25 != value26) goto done121;
            value25 = nextfloat(value26, 1.0);
        done121:;
            value14 = F32(value25);
            store<F32>(6257152u, 0, value14);
            if (!U32(F64(value14) > 0.999)) goto done115;
            store<U8>(6257160u, 0, 1u);
            if (load<U8>(6304848u, 0)) {
                store<U8>(6304848u, 0, 0u);
            }
            store<U8>(6257161u, 0, 1u);
            store<U32>(6257156u, 0, (arg3 + 1u));
            goto done116;
        }
        store<U32>(6257156u, 0, arg1);
        value27 = F64(load<F32>(6257136u, 0));
        value26 = F64(load<F32>(6257152u, 0));
        value25 = expmone((F64(value14) * -0.013388613078852581));
        minimum9 = __builtin_wasm_min_f64((-value25), 1.0);
        value29 = U32(value25 > 0.0) ? 0.0 : minimum9;
        value25 = ((value27 - value26) * value29) + value26;
        if (!U32(value29 > 0.0)) goto done123;
        if (value25 != value26) goto done123;
        value25 = nextfloat(value26, value27);
    done123:;
        store<F32>(6257152u, 0, F32(value25));
        goto done115;
    }
    if (!load<U8>(6257161u, 0)) goto done115;
done116:;
    do {
        arg1 = owners628(6304872u);
        store<U16>(arg1, 8, 65525u);
        store<U8>(arg1, 10, 101u);
        store<F32>(arg1, 4, (load<F32>(arg1, 4) + 6.0f));
        store<F32>(arg1, 12, (load<F32>(arg1, 12) + 0.0f));
        store<F32>(arg1, 16, (load<F32>(arg1, 16) + 0.0f));
        store<F32>(arg1, 0, ((((F32(arg7) * 118.0f) / 50.0f) + 6.0f) + load<F32>(arg1, 0)));
        ++arg7;
        word0 = arg7;
    } while (word0 != 50u);
done115:;
    value30 = 15ull;
    arg3 = load<U32>(6257156u, 0);
    word0 = arg3;
    if (word0 >= 2u) {
        value31 = 1ull;
        arg1 = 0u;
        decimal0 = (powerof(1.05, (F64(((arg3 << 1) - 1u))))) * (F64(((arg3 * 82u) + 21u)));
        value25 = values379(decimal0);
        magnitude3 = __builtin_fabs(value25);
        if (magnitude3 < 9.223372036854776e+18) {
            wide0 = __builtin_wasm_trunc_s_i64_f64(value25);
            goto done127;
        }
        wide0 = 9223372036854775808ull;
    done127:;
        value30 = wide0;
        if (!wide0) {
            arg6 = 0u;
            wide0 = 0ull;
            goto done126;
        }
        arg7 = 0u;
        do {
            arg3 = arg7;
            arg6 = arg1;
            value31 = value31 * 10ull;
            value32 = value30 + 9ull;
            wide0 = value30;
            value30 = sdiv<S64>(value30, 10ull);
            value33 = wide0 + (value30 * 18446744073709551606ull);
            arg7 = U32(value33);
            arg1 = arg3;
        } while (value32 > 18ull);
        wide0 = value33 & 255ull;
    done126:;
        value30 = wide0;
        wide0 = udiv(value31, 100ull) * U64(U64(U64(U32(arg1 + U32((arg6 & 255u) > 4u)))) & 255ull);
        value30 = wide0 + (udiv(value31, 10ull) * value30);
    }
    value14 = load<F32>(6257152u, 0);
    real0 = value14;
    if (!load<U8>(6304848u, 0)) goto done131;
    value26 = load<F64>(6304840u, 0);
    if (value26 < (F64(value14) + 0.001)) {
        store<U8>(6304848u, 0, 0u);
        real0 = value14;
        goto done131;
    }
    value25 = expmone((value28 * -0.013388613078852581));
    minimum10 = __builtin_wasm_min_f64((-value25), 1.0);
    value27 = U32(value25 > 0.0) ? 0.0 : minimum10;
    value25 = ((0.0 - value26) * value27) + value26;
    if (!U32(value27 > 0.0)) goto done133;
    if (value25 != value26) goto done133;
    value25 = nextfloat(value26, 0.0);
done133:;
    store<F64>(6304840u, 0, value25);
    value26 = load<F64>(arg5, 168);
    minimum11 = __builtin_wasm_min_f64(value25, 1.0);
    value27 = U32(value25 < 0.0) ? 0.0 : minimum11;
    value25 = value27 * 30.0;
    minimum12 = __builtin_wasm_min_f64(value25, 1.0);
    value25 = U32(value25 < 0.0) ? 0.0 : minimum12;
    if (value25 != 1.0) {
        value29 = value26 * value25;
        minimum13 = __builtin_wasm_min_f64(value29, 1.0);
        value29 = U32(value29 < 0.0) ? 0.0 : minimum13;
        store<F64>(arg5, 168, value29);
        setopacity(load<U32>(arg5, 228), F32(value29));
    }
    value15 = F32((value25 * 9.0));
    store<F32>(arg5, 60, value15);
    setlinewidth(load<U32>(arg5, 228), value15);
    beginpath(load<U32>(arg5, 228));
    applytransform(arg5);
    movepath(load<U32>(arg5, 228), 6.0f, 6.0f);
    applytransform(arg5);
    linepath(load<U32>(arg5, 228), (F32(((value27 * 118.0) + 6.0))), 6.0f);
    store<U8>(frame, 106, 60u);
    store<U8>(frame, 594, 60u);
    store<U16>(frame, 592, 37260u);
    store<U16>(frame, 104, 37260u);
    setstrokecolor(arg5, (frame + 104u));
    applytransform(arg5);
    strokepath(load<U32>(arg5, 228));
    minimum14 = __builtin_wasm_min_f64(value26, 1.0);
    value25 = U32(value26 < 0.0) ? 0.0 : minimum14;
    store<F64>(arg5, 168, value25);
    setopacity(load<U32>(arg5, 228), F32(value25));
    real0 = load<F32>(6257152u, 0);
done131:;
    value15 = real0;
    value27 = load<F64>(arg5, 168);
    if (load<U8>(6257160u, 0)) {
        if (value15 != 1.0f) {
            value25 = value27 * F64(value15);
            minimum15 = __builtin_wasm_min_f64(value25, 1.0);
            value25 = U32(value25 < 0.0) ? 0.0 : minimum15;
            store<F64>(arg5, 168, value25);
            setopacity(load<U32>(arg5, 228), F32(value25));
            real0 = load<F32>(6257152u, 0);
            goto done137;
        }
        real0 = 1.0f;
    done137:;
        value26 = ((F64(real0) * -0.5) + 1.5) * 10.2;
        value25 = 1.0;
        goto done135;
    }
    value25 = F64(value15);
    value26 = value25 * 30.0;
    decimal1 = __builtin_wasm_min_f64(value26, 1.0) * 10.2;
    value26 = U32(value26 < 0.0) ? 0.0 : decimal1;
done135:;
    value15 = F32(value26);
    store<F32>(arg5, 60, value15);
    setlinewidth(load<U32>(arg5, 228), value15);
    value26 = value25 * 30.0;
    minimum16 = __builtin_wasm_min_f64(value26, 1.0);
    value26 = U32(value26 < 0.0) ? 0.0 : minimum16;
    if (value26 != 1.0) {
        value26 = value26 * load<F64>(arg5, 168);
        minimum17 = __builtin_wasm_min_f64(value26, 1.0);
        value26 = U32(value26 < 0.0) ? 0.0 : minimum17;
        store<F64>(arg5, 168, value26);
        setopacity(load<U32>(arg5, 228), F32(value26));
    }
    value14 = value14 * F32(S64(value30));
    value26 = F64(value14);
    beginpath(load<U32>(arg5, 228));
    applytransform(arg5);
    movepath(load<U32>(arg5, 228), 6.0f, 6.0f);
    applytransform(arg5);
    linepath(load<U32>(arg5, 228), (F32(((value25 * 118.0) + 6.0))), 6.0f);
    store<U8>(frame, 102, 101u);
    store<U8>(frame, 586, 101u);
    store<U16>(frame, 584, 65525u);
    store<U16>(frame, 100, 65525u);
    setstrokecolor(arg5, (frame + 100u));
    applytransform(arg5);
    strokepath(load<U32>(arg5, 228));
    minimum18 = __builtin_wasm_min_f64(value27, 1.0);
    value25 = U32(value27 < 0.0) ? 0.0 : minimum18;
    store<F64>(arg5, 168, value25);
    setopacity(load<U32>(arg5, 228), F32(value25));
    if (!arg9) goto branch139;
    if (load<U8>(6304920u, 0)) {
        arg3 = load<U32>(6304916u, 0);
        goto done140;
    }
    buffers386((frame + 608u), 98784663407ull);
    word0 = 6304916u;
    if (!load<U8>(frame, 612)) {
        store<U32>(frame, 84, 415599u);
        store<U32>(frame, 80, 23u);
        recordwriters381(376503u, (frame + 80u));
        word1 = 0u;
        goto done142;
    }
    word1 = load<U32>(frame, 608);
done142:;
    arg3 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304920u, 0, 1u);
done140:;
    arg7 = 0u;
    arg1 = load<U32>(6257156u, 0);
    arg6 = arg1 + 1u;
    word0 = arg6;
    if (!word0) goto done145;
    word0 = (udiv((arg1 + 6u), 10u)) + arg1;
    arg7 = word0 + (udiv(arg6, 10u) * 9u);
    if (arg1) goto done145;
    word0 = 0u;
    goto done144;
done145:;
    word0 = arg1 + (udiv(arg1, 10u) * 9u);
    word0 = (word0 + (udiv((arg1 + 5u), 10u))) - 1u;
done144:;
    arg1 = word0;
    store<U8>(frame, 616, 3u);
    store<U32>(frame, 608, (arg7 - arg1));
    formatlabel((frame + 576u), arg3, ((U64((frame + 608u))) | 4294967296ull), 1u);
    value31 = load<U64>(frame, 576);
    arg1 = U32(value31);
    word0 = load<U32>(6304128u, 0);
    arg3 = load<U8>(6304135u, 0);
    arg6 = S32(S8(arg3)) < 0;
    arg3 = arg6 ? word0 : arg3;
    word0 = arg3;
    arg7 = U32((value31 >> (32ull & 63)));
    word1 = arg7;
    if (word0 == word1) {
        if (!arg3) goto done146;
        word0 = load<U32>(6304124u, 0);
        if (!(comparebytes((arg6 ? word0 : 6304124u), arg1, arg3))) goto done146;
    }
    if (load<U8>(6304108u, 0)) {
        store<U8>(6304108u, 0, 0u);
    }
    if (load<U8>(6304120u, 0)) {
        store<U8>(6304120u, 0, 0u);
    }
    assigntextbytes(6304124u, arg1, arg7);
done146:;
    value20 = paths389(6304104u);
    value21 = load<F32>(6304144u, 0);
    value15 = load<F32>(6304148u, 0);
    store<U64>(frame, 624, load<U64>(arg5, 16));
    store<U64>(frame, 616, load<U64>(arg5, 8));
    store<U64>(frame, 608, load<U64>(arg5, 0));
    store<U8>(arg5, 48, 1u);
    value22 = load<F32>(arg5, 16);
    value18 = value22 * 0.0f;
    value17 = load<F32>(arg5, 0);
    value16 = load<F32>(arg5, 8);
    store<F32>(arg5, 0, (value18 + (value17 + (value16 * 0.0f))));
    store<F32>(arg5, 8, (value18 + (value16 + (value17 * 0.0f))));
    value23 = load<F32>(arg5, 20);
    value24 = value23 * 0.0f;
    value18 = load<F32>(arg5, 4);
    value19 = load<F32>(arg5, 12);
    store<F32>(arg5, 4, (value24 + (value18 + (value19 * 0.0f))));
    store<F32>(arg5, 12, (value24 + (value19 + (value18 * 0.0f))));
    real0 = value16;
    value16 = (F32((F64(value15) * -1.4))) + -1.0f;
    value24 = real0 * value16;
    word0 = arg5;
    real1 = value22;
    real2 = value17;
    real3 = 124.0f;
    real4 = value20;
    value15 = value15 * value21;
    value15 = value15 + value15;
    if (__builtin_fabsf(value15) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value15);
        goto done150;
    }
    word5 = 2147483648u;
done150:;
    value15 = real3 - (real4 + (F32(S32((word5 << 1)))));
    store<F32>(word0, 16, (real1 + ((real2 * value15) + value24)));
    store<F32>(arg5, 20, (value23 + ((value18 * value15) + (value16 * value19))));
    paths401(6304104u, arg5);
    store<U64>(arg5, 16, load<U64>(frame, 624));
    store<U64>(arg5, 8, load<U64>(frame, 616));
    store<U64>(arg5, 0, load<U64>(frame, 608));
    store<U8>(arg5, 48, 1u);
    localization560((frame + 608u), 64u, value30);
    if (value26 == __builtin_floor(value26)) {
        magnitude4 = __builtin_fabsf(value14);
        if (magnitude4 < 9.223372e+18f) {
            wide0 = __builtin_wasm_trunc_s_i64_f32(value14);
            goto done154;
        }
        wide0 = 9223372036854775808ull;
    done154:;
        value30 = wide0;
        if (S64(wide0) < S64(0ull)) {
            store<U8>(frame, 512, 45u);
            localization560(((frame + 512u) | 1u), 63u, (0ull - value30));
            goto done152;
        }
        localization560((frame + 512u), 64u, value30);
        goto done152;
    }
    store<F64>(frame, 64, value26);
    word0 = recordwriters440((frame + 512u), 64u, 393295u, (frame + 64u));
done152:;
    if (load<U8>(6304928u, 0)) {
        arg1 = load<U32>(6304924u, 0);
        goto done157;
    }
    buffers386((frame + 456u), 94489695961ull);
    word0 = 6304924u;
    if (!load<U8>(frame, 460)) {
        store<U32>(frame, 52, 415449u);
        store<U32>(frame, 48, 22u);
        recordwriters381(376503u, (frame + 48u));
        word1 = 0u;
        goto done159;
    }
    word1 = load<U32>(frame, 456);
done159:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304928u, 0, 1u);
done157:;
    store<U8>(frame, 464, 3u);
    store<U32>(frame, 456, load<U32>(6257156u, 0));
    arg3 = frame + 512u;
    store<U32>(frame, 472, arg3);
    arg3 = textlength(arg3);
    store<U8>(frame, 480, 11u);
    store<U32>(frame, 476, arg3);
    arg3 = frame + 608u;
    store<U32>(frame, 488, arg3);
    arg3 = textlength(arg3);
    store<U8>(frame, 496, 11u);
    store<U32>(frame, 492, arg3);
    formatlabel((frame + 504u), arg1, ((U64((frame + 456u))) | 12884901888ull), 1u);
    value30 = load<U64>(frame, 504);
    arg1 = U32(value30);
    word0 = load<U32>(6304080u, 0);
    arg3 = load<U8>(6304087u, 0);
    arg6 = S32(S8(arg3)) < 0;
    arg3 = arg6 ? word0 : arg3;
    word0 = arg3;
    arg7 = U32((value30 >> (32ull & 63)));
    word1 = arg7;
    if (word0 == word1) {
        if (!arg3) goto done113;
        word0 = load<U32>(6304076u, 0);
        if (!(comparebytes((arg6 ? word0 : 6304076u), arg1, arg3))) goto done113;
    }
    if (load<U8>(6304060u, 0)) {
        store<U8>(6304060u, 0, 0u);
    }
    if (load<U8>(6304072u, 0)) {
        store<U8>(6304072u, 0, 0u);
    }
    assigntextbytes(6304076u, arg1, arg7);
    goto done113;
branch139:;
    word0 = load<U32>(6304648u, 0);
    if (word0 != load<U32>(5438104u, 0)) goto done164;
    if (!load<U8>(6304642u, 0)) {
        if (load<U32>(5438096u, 0) != 6304200u) goto done164;
    }
    if (value26 == __builtin_floor(value26)) {
        magnitude5 = __builtin_fabsf(value14);
        if (magnitude5 < 9.223372e+18f) {
            wide0 = __builtin_wasm_trunc_s_i64_f32(value14);
            goto done168;
        }
        wide0 = 9223372036854775808ull;
    done168:;
        value31 = wide0;
        if (S64(wide0) < S64(0ull)) {
            store<U8>(frame, 608, 45u);
            localization560(((frame + 608u) | 1u), 63u, (0ull - value31));
            goto done166;
        }
        localization560((frame + 608u), 64u, value31);
        goto done166;
    }
    store<F64>(frame, 16, value26);
    word0 = recordwriters440((frame + 608u), 64u, 393295u, (frame + 16u));
done166:;
    localization560((frame + 512u), 64u, value30);
    if (load<U8>(6304936u, 0)) {
        arg1 = load<U32>(6304932u, 0);
        goto done171;
    }
    buffers386((frame + 456u), 60129957616ull);
    word0 = 6304932u;
    if (!load<U8>(frame, 460)) {
        store<U32>(frame, 4, 415472u);
        store<U32>(frame, 0, 14u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done173;
    }
    word1 = load<U32>(frame, 456);
done173:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304936u, 0, 1u);
done171:;
    arg3 = frame + 608u;
    store<U32>(frame, 456, arg3);
    arg3 = textlength(arg3);
    store<U8>(frame, 464, 11u);
    store<U32>(frame, 460, arg3);
    arg3 = frame + 512u;
    store<U32>(frame, 472, arg3);
    arg3 = textlength(arg3);
    store<U8>(frame, 480, 11u);
    store<U32>(frame, 476, arg3);
    formatlabel((frame + 576u), arg1, ((U64((frame + 456u))) | 8589934592ull), 1u);
    value30 = load<U64>(frame, 576);
    arg1 = U32(value30);
    word0 = load<U32>(6304080u, 0);
    arg3 = load<U8>(6304087u, 0);
    arg6 = S32(S8(arg3)) < 0;
    arg3 = arg6 ? word0 : arg3;
    word0 = arg3;
    arg7 = U32((value30 >> (32ull & 63)));
    word1 = arg7;
    if (word0 == word1) {
        if (!arg3) goto done113;
        word0 = load<U32>(6304076u, 0);
        if (!(comparebytes((arg6 ? word0 : 6304076u), arg1, arg3))) goto done113;
    }
    if (load<U8>(6304060u, 0)) {
        store<U8>(6304060u, 0, 0u);
    }
    if (load<U8>(6304072u, 0)) {
        store<U8>(6304072u, 0, 0u);
    }
    assigntextbytes(6304076u, arg1, arg7);
    goto done113;
done164:;
    if (load<U8>(6304944u, 0)) {
        arg1 = load<U32>(6304940u, 0);
        goto done178;
    }
    buffers386((frame + 608u), 73014829338ull);
    word0 = 6304940u;
    if (!load<U8>(frame, 612)) {
        store<U32>(frame, 36, 385306u);
        store<U32>(frame, 32, 17u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done180;
    }
    word1 = load<U32>(frame, 608);
done180:;
    arg1 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6304944u, 0, 1u);
done178:;
    store<U8>(frame, 616, 3u);
    store<U32>(frame, 608, load<U32>(6257156u, 0));
    formatlabel((frame + 512u), arg1, ((U64((frame + 608u))) | 4294967296ull), 1u);
    value30 = load<U64>(frame, 512);
    arg1 = U32(value30);
    word0 = load<U32>(6304080u, 0);
    arg3 = load<U8>(6304087u, 0);
    arg6 = S32(S8(arg3)) < 0;
    arg3 = arg6 ? word0 : arg3;
    word0 = arg3;
    arg7 = U32((value30 >> (32ull & 63)));
    word1 = arg7;
    if (word0 == word1) {
        if (!arg3) goto done113;
        word0 = load<U32>(6304076u, 0);
        if (!(comparebytes((arg6 ? word0 : 6304076u), arg1, arg3))) goto done113;
    }
    if (load<U8>(6304060u, 0)) {
        store<U8>(6304060u, 0, 0u);
    }
    if (load<U8>(6304072u, 0)) {
        store<U8>(6304072u, 0, 0u);
    }
    assigntextbytes(6304076u, arg1, arg7);
    goto done113;
branch114:;
    word0 = load<U32>(6304080u, 0);
    arg1 = load<U8>(6304087u, 0);
    word0 = !U32(U32(S32(S8(arg1)) < 0) ? word0 : arg1);
    if (!(!word0)) {
        if (!comparetextbytes(6304076u, 4601969u, 0u)) goto done185;
    }
    if (load<U8>(6304060u, 0)) {
        store<U8>(6304060u, 0, 0u);
    }
    if (load<U8>(6304072u, 0)) {
        store<U8>(6304072u, 0, 0u);
    }
    if (S32(load<S8>(6304087u, 0)) < 0) {
        store<U32>(6304080u, 0, 0u);
        word0 = load<U32>(6304076u, 0);
        goto done189;
    }
    store<U8>(6304087u, 0, 0u);
    word0 = 6304076u;
done189:;
    store<U8>(word0, 0, 0u);
done185:;
    if (!load<U8>(6304848u, 0)) goto done113;
    store<U8>(6304848u, 0, 0u);
done113:;
    value19 = paths389(6304056u);
    value20 = load<F32>(6304096u, 0);
    value14 = load<F32>(6304100u, 0);
    store<U64>(frame, 624, load<U64>(arg5, 16));
    store<U64>(frame, 616, load<U64>(arg5, 8));
    store<U64>(frame, 608, load<U64>(arg5, 0));
    store<U8>(arg5, 48, 1u);
    value21 = load<F32>(arg5, 16);
    value16 = value21 * 0.0f;
    value15 = load<F32>(arg5, 0);
    value17 = load<F32>(arg5, 8);
    store<F32>(arg5, 0, (value16 + (value15 + (value17 * 0.0f))));
    store<F32>(arg5, 8, (value16 + (value17 + (value15 * 0.0f))));
    value22 = load<F32>(arg5, 20);
    value23 = value22 * 0.0f;
    value16 = load<F32>(arg5, 4);
    value18 = load<F32>(arg5, 12);
    store<F32>(arg5, 4, (value23 + (value16 + (value18 * 0.0f))));
    store<F32>(arg5, 12, (value23 + (value18 + (value16 * 0.0f))));
    real0 = value17;
    value17 = F32((((F64((F32((F64(value14) * -1.4))))) * 0.5) + 6.0));
    value23 = real0 * value17;
    word0 = arg5;
    real1 = value21;
    real2 = value15;
    decimal3 = 65.0;
    real4 = value19;
    value14 = value14 * value20;
    value14 = value14 + value14;
    if (__builtin_fabsf(value14) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done191;
    }
    word5 = 2147483648u;
done191:;
    value14 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value14) + value23)));
    store<F32>(arg5, 20, (value22 + ((value16 * value14) + (value18 * value17))));
    paths401(6304056u, arg5);
    store<U64>(arg5, 16, load<U64>(frame, 624));
    store<U64>(arg5, 8, load<U64>(frame, 616));
    store<U64>(arg5, 0, load<U64>(frame, 608));
    store<U8>(arg5, 48, 1u);
    paths614(6304864u, arg5, F32(value28));
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (!load<U8>(6241332u, 0)) goto done194;
    arg1 = load<U32>(6241340u, 0);
    word0 = arg1;
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 60);
    if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done194;
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U64>(frame, 616, 4724276010236248064ull);
    store<U64>(frame, 608, 13853072457017065472ull);
    paths763(arg1, (frame + 608u));
done194:;
    store<U64>(arg8, 0, load<U64>(frame, 200));
    store<U64>(arg8, 16, load<U64>(frame, 216));
    store<U64>(arg8, 8, load<U64>(frame, 208));
    store<U8>(arg8, 48, 1u);
done43:;
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    value19 = load<F32>(arg2, 228);
    value20 = paths389(arg2);
    value21 = load<F32>(arg2, 40);
    value14 = load<F32>(arg2, 44);
    store<U64>(frame, 624, load<U64>(arg1, 16));
    store<U64>(frame, 616, load<U64>(arg1, 8));
    store<U64>(frame, 608, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value22 = load<F32>(arg1, 16);
    value16 = value22 * 0.0f;
    value15 = load<F32>(arg1, 0);
    value17 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value16 + (value15 + (value17 * 0.0f))));
    store<F32>(arg1, 8, (value16 + (value17 + (value15 * 0.0f))));
    value23 = load<F32>(arg1, 20);
    value24 = value23 * 0.0f;
    value16 = load<F32>(arg1, 4);
    value18 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value24 + (value16 + (value18 * 0.0f))));
    store<F32>(arg1, 12, (value24 + (value18 + (value16 * 0.0f))));
    real0 = value17;
    value17 = F32((((F64((F32((F64(value14) * -1.4))))) * 0.5) + 0.0));
    value24 = real0 * value17;
    word0 = arg1;
    real1 = value22;
    real2 = value15;
    decimal3 = F64(((value19 + 20.0f) + 65.0f));
    real4 = value20;
    value14 = value14 * value21;
    value14 = value14 + value14;
    if (__builtin_fabsf(value14) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done195;
    }
    word5 = 2147483648u;
done195:;
    value14 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value14) + value24)));
    store<F32>(arg1, 20, (value23 + ((value16 * value14) + (value18 * value17))));
    paths401(arg2, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 624));
    store<U64>(arg1, 8, load<U64>(frame, 616));
    store<U64>(arg1, 0, load<U64>(frame, 608));
    store<U8>(arg1, 48, 1u);
    goto done41;
branch42:;
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    value19 = load<F32>(arg2, 228);
    value20 = paths389(arg2);
    value21 = load<F32>(arg2, 40);
    value14 = load<F32>(arg2, 44);
    store<U64>(frame, 624, load<U64>(arg1, 16));
    store<U64>(frame, 616, load<U64>(arg1, 8));
    store<U64>(frame, 608, load<U64>(arg1, 0));
    store<U8>(arg1, 48, 1u);
    value22 = load<F32>(arg1, 16);
    value16 = value22 * 0.0f;
    value15 = load<F32>(arg1, 0);
    value17 = load<F32>(arg1, 8);
    store<F32>(arg1, 0, (value16 + (value15 + (value17 * 0.0f))));
    store<F32>(arg1, 8, (value16 + (value17 + (value15 * 0.0f))));
    value23 = load<F32>(arg1, 20);
    value24 = value23 * 0.0f;
    value16 = load<F32>(arg1, 4);
    value18 = load<F32>(arg1, 12);
    store<F32>(arg1, 4, (value24 + (value16 + (value18 * 0.0f))));
    store<F32>(arg1, 12, (value24 + (value18 + (value16 * 0.0f))));
    real0 = value17;
    value17 = F32((((F64((F32((F64(value14) * -1.4))))) * 0.5) + 0.0));
    value24 = real0 * value17;
    word0 = arg1;
    real1 = value22;
    real2 = value15;
    decimal3 = F64(((value19 + 20.0f) + 65.0f));
    real4 = value20;
    value14 = value14 * value21;
    value14 = value14 + value14;
    if (__builtin_fabsf(value14) < 2147483648.0f) {
        word5 = __builtin_wasm_trunc_s_i32_f32(value14);
        goto done197;
    }
    word5 = 2147483648u;
done197:;
    value14 = F32((decimal3 - ((F64((real4 + (F32(S32((word5 << 1))))))) * 0.5)));
    store<F32>(word0, 16, (real1 + ((real2 * value14) + value24)));
    store<F32>(arg1, 20, (value23 + ((value16 * value14) + (value18 * value17))));
    paths401(arg2, arg1);
    store<U64>(arg1, 16, load<U64>(frame, 624));
    store<U64>(arg1, 8, load<U64>(frame, 616));
    store<U64>(arg1, 0, load<U64>(frame, 608));
    store<U8>(arg1, 48, 1u);
    word0 = load<U32>(arg4, 12);
    arg3 = load<U32>(word0, 0);
    savecanvas(load<U32>(arg3, 228));
    arg5 = copymemory(((frame + 608u) | 4u), arg3, 184u);
    value14 = load<F32>(arg2, 528);
    if (value14 != 1.0f) {
        word0 = load<U32>(arg4, 12);
        arg1 = load<U32>(word0, 0);
        value25 = load<F64>(arg1, 168) * F64(value14);
        minimum19 = __builtin_wasm_min_f64(value25, 1.0);
        value25 = U32(value25 < 0.0) ? 0.0 : minimum19;
        store<F64>(arg1, 168, value25);
        setopacity(load<U32>(arg1, 228), F32(value25));
    }
    value14 = load<F32>(arg2, 532);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value20 = load<F32>(arg1, 16);
    value17 = load<F32>(arg1, 0);
    value16 = load<F32>(arg1, 8);
    store<F32>(arg1, 16, (value20 + ((value17 * 0.0f) + (value16 * 0.0f))));
    value15 = load<F32>(arg1, 20);
    value18 = load<F32>(arg1, 4);
    value19 = load<F32>(arg1, 12);
    store<F32>(arg1, 20, (value15 + ((value18 * 0.0f) + (value19 * 0.0f))));
    value25 = F64(value14);
    value26 = trigsine(value25);
    value21 = value15 * 0.0f;
    value14 = F32(trigcosine(value25));
    value15 = F32(value26);
    store<F32>(arg1, 12, (value21 + ((value19 * value14) - (value18 * value15))));
    value20 = value20 * 0.0f;
    store<F32>(arg1, 8, (value20 + ((value16 * value14) - (value17 * value15))));
    store<F32>(arg1, 4, (value21 + ((value18 * value14) + (value19 * value15))));
    store<F32>(arg1, 0, (value20 + ((value17 * value14) + (value16 * value15))));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(arg1, 48, 1u);
    value17 = load<F32>(arg1, 16);
    value14 = load<F32>(arg1, 0);
    value16 = load<F32>(arg1, 8);
    value18 = value16 * 0.0f;
    store<F32>(arg1, 16, (value17 + ((value14 * 30.0f) + value18)));
    value19 = load<F32>(arg1, 20);
    value20 = value19 * 0.0f;
    value15 = load<F32>(arg1, 4);
    value21 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (value20 + ((value15 * 0.0f) + value21)));
    value17 = value17 * 0.0f;
    store<F32>(arg1, 8, (value17 + (value16 + (value14 * 0.0f))));
    store<F32>(arg1, 0, (value17 + (value14 + value18)));
    value14 = value21 * 0.0f;
    store<F32>(arg1, 20, (value19 + ((value15 * 30.0f) + value14)));
    store<F32>(arg1, 4, (value20 + (value15 + value14)));
    word0 = load<U32>(arg4, 12);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    movepath(load<U32>(arg1, 228), 10.0f, 0.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    linepath(load<U32>(arg1, 228), 0.0f, 10.0f);
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    applytransform(arg1);
    linepath(load<U32>(arg1, 228), 0.0f, -10.0f);
    word0 = load<U32>(arg4, 12);
    word0 = load<U32>(word0, 0);
    closepath(load<U32>(word0, 228));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(frame, 122, 255u);
    store<U8>(frame, 186, 255u);
    store<U16>(frame, 184, 65535u);
    store<U16>(frame, 120, 65535u);
    setfillcolor(arg1, (frame + 120u));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U8>(frame, 118, 0u);
    store<U8>(frame, 178, 0u);
    store<U16>(frame, 176, 0u);
    store<U16>(frame, 116, 0u);
    setstrokecolor(arg1, (frame + 116u));
    word0 = load<U32>(arg4, 12);
    arg1 = load<U32>(word0, 0);
    store<U32>(arg1, 60, 1073741824u);
    setlinewidth(load<U32>(arg1, 228), 2.0f);
    word0 = load<U32>(arg4, 12);
    arg2 = load<U32>(word0, 0);
    word0 = arg2;
    if (U32(load<U8>(word0, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
        word0 = load<U32>(arg4, 12);
        arg2 = load<U32>(word0, 0);
    }
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    arg1 = copymemory(arg3, arg5, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
done41:;
    arg1 = copymemory(value10, value13, 178u);
    beginpath(load<U32>(arg1, 228));
    restorecanvas(load<U32>(arg1, 228));
branch30:;
    clientmem::popframe(frame, 1040);
}

// 原函式 1101
void worldlayers1101(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 word0, word1, word3;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 minimum;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0, value25 = 0;
    F32 value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    F32 real0;
    U64 value32 = 0, value33 = 0, wide0;
    frame = clientmem::pushframe(128);
    store<U64>(frame, 120, load<U64>(arg2, 16));
    store<U64>(frame, 112, load<U64>(arg2, 8));
    store<U64>(frame, 104, load<U64>(arg2, 0));
    value5 = load<U8>(arg1, 4);
    value7 = U32(U32(value5 == 11u) ? 4294967193u : U32(U32(value5 == 9u) ? 31u : 51u));
    if (!arg4) {
        value11 = 1u;
        value6 = value7;
        value8 = value6;
        word0 = value8;
        goto done2;
    }
    value5 = load<U32>(arg4, 80);
    value6 = load<U32>(arg4, 104);
    if (value6) {
        value8 = U32(load<U8>(value6, 13));
        value6 = load<U32>(arg4, 76);
        if (!load<U8>(value6, 32)) {
            real0 = load<F32>(value6, 16);
            goto done6;
        }
        time_ms = clockms();
        real0 = load<F32>(value6, 16);
        value21 = load<F32>(value6, 20);
        decimal1 = (time_ms - load<F64>(value6, 24)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value21))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value21)));
    done6:;
        value21 = real0;
        store<U8>(arg2, 48, 1u);
        value20 = load<F32>(arg2, 16);
        value25 = load<F32>(arg2, 0);
        value26 = value25 * 0.0f;
        value27 = load<F32>(arg2, 8);
        value24 = value27 * 0.0f;
        store<F32>(arg2, 16, (value20 + (value26 + value24)));
        value22 = load<F32>(arg2, 20);
        value23 = load<F32>(arg2, 4);
        value28 = value23 * 0.0f;
        value29 = load<F32>(arg2, 12);
        value30 = value29 * 0.0f;
        store<F32>(arg2, 20, (value22 + (value28 + value30)));
        value22 = value22 * 0.0f;
        value21 = F32(((F64(value21) * 1.3) / 11.0));
        store<F32>(arg2, 12, (value22 + (value28 + (value29 * value21))));
        value20 = value20 * 0.0f;
        store<F32>(arg2, 8, (value20 + (value26 + (value27 * value21))));
        store<F32>(arg2, 4, (value22 + ((value23 * value21) + value30)));
        store<F32>(arg2, 0, (value20 + ((value25 * value21) + value24)));
        word0 = value8 & 1u;
        goto done4;
    }
    word0 = 1u;
    value6 = load<U32>(arg4, 72);
    if (!value6) goto done4;
    word0 = U32(load<U8>(value6, 12)) & 1u;
done4:;
    value11 = word0;
    composeflash((frame + 96u), value5);
    value21 = (1.0f - (F32((F64(U32(load<U8>(frame, 99))) / 255.0)))) * (F32(((F64((value7 & 255u))) / 255.0)));
    value20 = (value21 + (F32((F64(U32(load<U8>(frame, 98))) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done8;
    }
    word0 = 0u;
done8:;
    value8 = word0;
    value20 = (value21 + (F32((F64(U32(load<U8>(frame, 97))) / 255.0)))) * 255.0f;
    if (U32(value20 < 4294967296.0f) & U32(value20 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value20);
        goto done10;
    }
    word0 = 0u;
done10:;
    value6 = word0;
    value21 = (value21 + (F32((F64(U32(load<U8>(frame, 96))) / 255.0)))) * 255.0f;
    if (U32(value21 < 4294967296.0f) & U32(value21 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value21);
        goto done12;
    }
    word0 = 0u;
done12:;
    value7 = word0;
    value5 = 0u;
    if (!(U32(load<U8>(arg4, 60)) & 4u)) goto done14;
    value9 = load<U32>(arg4, 136);
    if (!value9) goto done14;
    value10 = load<U32>(value9, 100);
    if (!value10) goto done14;
    value10 = load<U8>(value10, 12);
    switch ((value10 - 56u)) {
        case 0: goto done15;
        case 1: goto done14;
        case 2: goto done14;
        case 3: goto done14;
        case 4: goto done14;
        case 5: goto done14;
        case 6: goto done14;
        case 7: goto done14;
        case 8: goto done14;
        case 9: goto done14;
        case 10: goto done14;
        case 11: goto done14;
        case 12: goto done14;
        case 13: goto done14;
        case 14: goto done14;
        case 15: goto done15;
        default: goto done16;
    }
done16:;
    if (value10 != 11u) goto done14;
done15:;
    value10 = load<U32>(value9, 28);
    value32 = (U64(((value10 & 32767u) ^ (value10 >> 15)))) * 3432918353ull;
    value32 = (value32 >> (32ull & 63)) ^ value32;
    value33 = (value32 & 127ull) * 72340172838076673ull;
    value5 = U32(value32) >> 7;
    value9 = load<U32>(value9, 0);
    value13 = load<U32>(value9, 432);
    value12 = load<U32>(value9, 440);
    value14 = load<U32>(value9, 428);
    value9 = 0u;
repeat17:;
    value5 = value5 & value12;
    value32 = (load<U64>((value14 + value5), 0u)) ^ value33;
    value32 = ((value32 ^ 18446744073709551615ull) & (value32 - 72340172838076673ull)) & 9259542123273814144ull;
    if (!U32(!value32)) {
        do {
            value15 = value13 + ((((U32(U64(__builtin_ctzg(value32, 64))) >> 3) + value5) & value12) << 3);
            if (load<U32>(value15, 0) == value10) goto done18;
            value32 = (value32 - 1ull) & value32;
            wide0 = value32;
        } while (wide0 != 0ull);
    }
    value9 = value9 + 8u;
    value5 = value9 + value5;
    goto repeat17;
done18:;
    word0 = load<U32>(value15, 4);
    value5 = (U32(load<U8>(word0, 12)) & 4u) >> 2;
done14:;
    value18 = F64(value5);
    value16 = F64(load<F32>(arg1, 8));
    value17 = expmone((F64(arg3) * -0.013388613078852581));
    minimum = __builtin_wasm_min_f64((-value17), 1.0);
    value19 = U32(value17 > 0.0) ? 0.0 : minimum;
    value17 = ((value18 - value16) * value19) + value16;
    if (!U32(value19 > 0.0)) goto done21;
    if (value16 != value17) goto done21;
    value17 = nextfloat(value16, value18);
done21:;
    store<F32>(arg1, 8, F32(value17));
    store<U8>(arg2, 48, 1u);
    value27 = load<F32>(arg2, 20);
    value21 = load<F32>(arg2, 4);
    value24 = load<F32>(arg2, 12);
    value22 = value24 * 0.0f;
    value25 = value27 + ((value21 * -11.0f) + value22);
    store<F32>(arg2, 20, value25);
    value23 = load<F32>(arg2, 16);
    value20 = load<F32>(arg2, 0);
    value28 = load<F32>(arg2, 8);
    value29 = value28 * 0.0f;
    value26 = value23 + ((value20 * -11.0f) + value29);
    store<F32>(arg2, 16, value26);
    value30 = value27 * 0.0f;
    value27 = value30 + (value24 + (value21 * 0.0f));
    store<F32>(arg2, 12, value27);
    value23 = value23 * 0.0f;
    value24 = value23 + (value28 + (value20 * 0.0f));
    store<F32>(arg2, 8, value24);
    value21 = value30 + (value21 + value22);
    store<F32>(arg2, 4, value21);
    value20 = value23 + (value20 + value29);
    store<F32>(arg2, 0, value20);
    value16 = F64(load<F32>(arg1, 8));
    if (value16 > 0.0001) {
        value17 = value16 * 0.2;
        value18 = clockms();
        if (load<U8>(4648928u, 0)) {
            value16 = load<F64>(4648920u, 0);
            goto done23;
        }
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 32, 0u);
            value5 = browserint(4614215u, 303300u, (frame + 32u));
            store<U8>(4648913u, 0, 1u);
            value5 = value5 != 0u;
            store<U8>(4648912u, 0, value5);
            goto done25;
        }
        value5 = U32(load<U8>(4648912u, 0));
    done25:;
        value16 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value16);
    done23:;
        value20 = load<F32>(arg2, 20);
        value21 = load<F32>(arg2, 4);
        value23 = load<F32>(arg2, 12);
        value25 = value20 + ((value21 * 0.0f) + (value23 * 0.0f));
        value24 = load<F32>(arg2, 16);
        value28 = load<F32>(arg2, 0);
        value29 = load<F32>(arg2, 8);
        value26 = value24 + ((value28 * 0.0f) + (value29 * 0.0f));
        decimal1 = values453(((value18 - value16) * 0.03), 6.283185307179586);
        value16 = value17 * trigsine(decimal1);
        value17 = trigsine(value16);
        value30 = value20 * 0.0f;
        value20 = F32(trigcosine(value16));
        value22 = F32(value17);
        value27 = value30 + ((value23 * value20) - (value21 * value22));
        value31 = value24 * 0.0f;
        value24 = value31 + ((value29 * value20) - (value28 * value22));
        value21 = value30 + ((value21 * value20) + (value23 * value22));
        value20 = value31 + ((value28 * value20) + (value29 * value22));
    }
    store<U8>(arg2, 48, 1u);
    value22 = value27 * 0.0f;
    store<F32>(arg2, 20, (value25 + ((value21 * 11.0f) + value22)));
    value23 = value24 * 0.0f;
    store<F32>(arg2, 16, (value26 + ((value20 * 11.0f) + value23)));
    value25 = value25 * 0.0f;
    store<F32>(arg2, 12, (value25 + ((value21 * 0.0f) + value27)));
    value26 = value26 * 0.0f;
    store<F32>(arg2, 8, (value26 + ((value20 * 0.0f) + value24)));
    store<F32>(arg2, 4, (value25 + (value21 + value22)));
    store<F32>(arg2, 0, (value26 + (value20 + value23)));
    value5 = U32(load<U8>(arg1, 4));
done2:;
    switch (((value5 & 255u) - 7u)) {
        case 0: goto done29;
        case 1: goto done28;
        case 2: goto done28;
        case 3: goto done28;
        case 4: goto done30;
        default: goto done28;
    }
done30:;
    if (!arg4) {
        value5 = arg1 + 24u;
        value21 = 0.0f;
        real0 = (-33.0f);
        goto done31;
    }
    decimal1 = F64((F32(((F64(arg3) * 0.015) + F64(load<F32>(arg1, 12))))));
    value21 = F32(values453(decimal1, 6.283185307179586));
    store<F32>(arg1, 12, value21);
    value20 = sinef(value21);
    value5 = arg1 + 24u;
    decimal0 = (F64(((recordwriters1641(value5) * 6.0f) + -3.0f))) * (((F64((F32((1.0 - ((F64(value20) + 1.0) * 0.5)))))) * 0.5) + 0.5);
    value21 = (F32((decimal0 + 0.0))) + 0.0f;
    real0 = ((value20 * 5.0f) + -20.0f) + -13.0f;
done31:;
    value20 = real0;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), -13.0f, -7.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), value20, value21);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -13.0f, 7.0f);
    closepath(load<U32>(arg2, 228));
    store<U8>(frame, 26, 52u);
    store<U8>(frame, 90, 52u);
    store<U16>(frame, 88, 19691u);
    store<U16>(frame, 24, 19691u);
    setfillcolor(arg2, (frame + 24u));
    fillpath(load<U32>(arg2, 228));
    if (!arg4) {
        value21 = 0.0f;
        real0 = (-19.0f);
        goto done33;
    }
    real0 = load<F32>(arg1, 12);
    value20 = sinef(real0);
    decimal0 = (F64(((recordwriters1641(value5) * 6.0f) + -3.0f))) * (((F64((F32((1.0 - ((F64(value20) + 1.0) * 0.5)))))) * 0.5) + 0.5);
    value21 = ((F32((decimal0 + 0.0))) * 0.30000001192092896f) + 0.0f;
    real0 = (((value20 * 5.0f) + -20.0f) * 0.30000001192092896f) + -13.0f;
done33:;
    value20 = real0;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), -13.0f, -2.1000001430511475f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), value20, value21);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -13.0f, 2.1000001430511475f);
    closepath(load<U32>(arg2, 228));
    store<U8>(frame, 22, 52u);
    store<U8>(frame, 90, 52u);
    store<U16>(frame, 88, 59627u);
    store<U16>(frame, 20, 59627u);
    setfillcolor(arg2, (frame + 20u));
    fillpath(load<U32>(arg2, 228));
    if (!(U32(load<U8>(6319796u, 0)) & 1u)) {
        indirect410(6319368u, 413564u);
        store<U8>(6319796u, 0, 1u);
    }
    if (!(U32(load<U8>(6320228u, 0)) & 1u)) {
        browserhooks403(6319800u, 6319368u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6320228u, 0, 1u);
    }
    word0 = frame;
    value16 = (__builtin_sqrt(((F64((value8 & 255u))) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done37;
    }
    word1 = 0u;
done37:;
    value5 = word1;
    store<U8>(word0, 18, word1);
    word0 = frame;
    value16 = (__builtin_sqrt(((F64((value6 & 255u))) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done39;
    }
    word1 = 0u;
done39:;
    store<U8>(word0, 81, word1);
    word0 = frame;
    value16 = (__builtin_sqrt(((F64((value7 & 255u))) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done41;
    }
    word1 = 0u;
done41:;
    store<U8>(word0, 80, word1);
    store<U8>(frame, 82, value5);
    store<U16>(frame, 16, U32(load<U16>(frame, 80)));
    setfillcolor(arg2, (frame + 16u));
    value5 = owners382(6319800u);
    if (load<U32>(value5, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value5, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6320188u, 0)));
    }
    store<U8>(frame, 14, value8);
    store<U8>(frame, 73, value6);
    store<U8>(frame, 72, value7);
    store<U8>(frame, 74, value8);
    store<U16>(frame, 12, U32(load<U16>(frame, 72)));
    setfillcolor(arg2, (frame + 12u));
    value7 = owners382(6319368u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6319756u, 0)));
    }
    word0 = frame;
    if (!value11) {
        store<U64>(arg1, 16, 0ull);
        word1 = 10066329u;
        goto done46;
    }
    value16 = load<F64>(arg1, 16) + F64(arg3);
    store<F64>(arg1, 16, value16);
    word1 = 16711680u;
    if (!arg4) goto done46;
    word3 = values453(value16, 400.0) < 200.0;
    word1 = word3 ? 16711680u : 10066329u;
done46:;
    arg1 = word1;
    value16 = (__builtin_sqrt(((F64((word1 & 255u))) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done45;
    }
    word1 = 0u;
done45:;
    arg4 = word1;
    store<U8>(word0, 10, word1);
    word0 = frame;
    value7 = arg1 >> 16;
    value16 = (__builtin_sqrt((F64(value7) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done49;
    }
    word1 = 0u;
done49:;
    store<U8>(word0, 64, word1);
    word0 = frame;
    value6 = arg1 >> 8;
    value16 = (__builtin_sqrt(((F64((value6 & 255u))) / 255.0))) * 0.8999999985098839;
    value16 = values379(((value16 * value16) * 255.0));
    if (U32(value16 < 4294967296.0) & U32(value16 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value16);
        goto done51;
    }
    word1 = 0u;
done51:;
    store<U8>(word0, 65, word1);
    store<U8>(frame, 66, arg4);
    store<U16>(frame, 8, U32(load<U16>(frame, 64)));
    setfillcolor(arg2, (frame + 8u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 2.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U8>(frame, 6, arg1);
    store<U8>(frame, 57, value6);
    store<U8>(frame, 56, value7);
    store<U8>(frame, 58, arg1);
    store<U16>(frame, 4, U32(load<U16>(frame, 56)));
    setfillcolor(arg2, (frame + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, 1.3333333730697632f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    goto done27;
done29:;
    if (!(U32(load<U8>(6320660u, 0)) & 1u)) {
        indirect410(6320232u, 413564u);
        store<U8>(6320660u, 0, 1u);
    }
    if (!(U32(load<U8>(6321092u, 0)) & 1u)) {
        browserhooks403(6320664u, 6320232u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6321092u, 0, 1u);
    }
    store<U8>(frame, 30, value8);
    store<U8>(frame, 49, value6);
    store<U8>(frame, 48, value7);
    store<U8>(frame, 50, value8);
    store<U16>(frame, 28, U32(load<U16>(frame, 48)));
    setfillcolor(arg2, (frame + 28u));
    arg1 = owners382(6320232u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6320620u, 0)));
    }
    arg1 = owners382(6320664u);
    if (load<U32>(arg1, 0) == 4294967295u) goto done27;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg1, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6321052u, 0)));
    goto done27;
done28:;
    if (!(U32(load<U8>(6321524u, 0)) & 1u)) {
        indirect410(6321096u, 409671u);
        store<U8>(6321524u, 0, 1u);
    }
    if (!(U32(load<U8>(6321956u, 0)) & 1u)) {
        browserhooks403(6321528u, 6321096u, 5.0f, 1u, 1u, 1.0f);
        store<U8>(6321956u, 0, 1u);
    }
    store<U8>(frame, 2, value8);
    store<U8>(frame, 41, value6);
    store<U8>(frame, 40, value7);
    store<U8>(frame, 42, value8);
    store<U16>(frame, 0, U32(load<U16>(frame, 40)));
    setfillcolor(arg2, frame);
    arg1 = owners382(6321096u);
    if (load<U32>(arg1, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg1, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6321484u, 0)));
    }
    arg1 = owners382(6321528u);
    if (load<U32>(arg1, 0) == 4294967295u) goto done27;
    applytransform(arg2);
    word0 = load<U32>(arg2, 228);
    word1 = load<U32>(arg1, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6321916u, 0)));
done27:;
    store<U64>(arg2, 0, load<U64>(frame, 104));
    store<U64>(arg2, 16, load<U64>(frame, 120));
    store<U64>(arg2, 8, load<U64>(frame, 112));
    store<U8>(arg2, 48, 1u);
    clientmem::popframe(frame, 128);
}

// 原函式 1602
void worldlayers1602(U32 arg1, U32 arg2, F32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F32 value7 = 0, value8 = 0;
    frame = clientmem::pushframe(32);
    value4 = arg2 >> 8;
    value5 = arg2 >> 16;
    word0 = value5;
    word1 = load<U32>(arg1, 0);
    value6 = load<U32>(word1, 0);
    if (!value6) goto done2;
    composeflash((frame + 24u), value6);
    value7 = 1.0f - (F32((F64(U32(load<U8>(frame, 27))) / 255.0)));
    value8 = ((value7 * (F32(((F64((arg2 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 26))) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done3;
    }
    word0 = 0u;
done3:;
    arg2 = word0;
    value8 = ((value7 * (F32(((F64((value4 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 25))) / 255.0)))) * 255.0f;
    if (U32(value8 < 4294967296.0f) & U32(value8 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value8);
        goto done5;
    }
    word0 = 0u;
done5:;
    value4 = word0;
    value7 = ((value7 * (F32(((F64((value5 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 24))) / 255.0)))) * 255.0f;
    if (U32(value7 < 4294967296.0f) & U32(value7 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value7);
        goto done2;
    }
    word0 = 0u;
done2:;
    value5 = word0;
    word0 = load<U32>(arg1, 4);
    value6 = load<U32>(word0, 0);
    store<U8>(frame, 14, arg2);
    store<U8>(frame, 17, value4);
    store<U8>(frame, 16, value5);
    store<U8>(frame, 18, arg2);
    store<U16>(frame, 12, U32(load<U16>(frame, 16)));
    setfillcolor(value6, (frame + 12u));
    word0 = load<U32>(arg1, 4);
    word0 = load<U32>(word0, 0);
    beginpath(load<U32>(word0, 228));
    word0 = load<U32>(arg1, 4);
    arg2 = load<U32>(word0, 0);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, arg3, 0.0f, 6.2831854820251465f, 0u);
    word0 = load<U32>(arg1, 4);
    word0 = load<U32>(word0, 0);
    fillpath(load<U32>(word0, 228));
    clientmem::popframe(frame, 32);
}

// 原函式 1604
void worldlayers1604(U32 arg1, U32 arg2, U32 arg3) {
    U32 scratch3 = 0, value4 = 0, frame = 0, scratch6 = 0, value7 = 0, value8 = 0;
    U32 framebase;
    U32 framebase2;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    U32 value15 = 0, value16 = 0, value17 = 0, word0, word1, word2;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, real0;
    F64 value26 = 0, value27 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    U64 value28 = 0;
    frame = clientmem::pushframe(528);
    store<U64>(frame, 520, load<U64>(arg3, 16));
    store<U64>(frame, 512, load<U64>(arg3, 8));
    store<U64>(frame, 504, load<U64>(arg3, 0));
    if (arg2) {
        value4 = load<U32>(arg2, 76);
        if (!load<U8>(value4, 32)) {
            real0 = load<F32>(value4, 16);
            goto done3;
        }
        time_ms = clockms();
        real0 = load<F32>(value4, 16);
        value18 = load<F32>(value4, 20);
        decimal1 = (time_ms - load<F64>(value4, 24)) / 120.0;
        maximum = __builtin_wasm_max_f64(decimal1, 0.0);
        real0 = F32((((F64((real0 - value18))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(value18)));
    done3:;
        word2 = load<U32>(arg1, 0);
        word2 = load<U32>(word2, 48);
        real0 = real0 / reinterpret_cast<F32(*)(U32)>(word2)(arg1);
        goto done2;
    }
    real0 = 1.0f;
done2:;
    value18 = real0;
    store<U32>(arg3, 60, 1088421888u);
    store<U8>(arg3, 48, 1u);
    value19 = load<F32>(arg3, 16);
    value20 = load<F32>(arg3, 0);
    value21 = value20 * 0.0f;
    value22 = load<F32>(arg3, 8);
    value23 = value22 * 0.0f;
    store<F32>(arg3, 16, (value19 + (value21 + value23)));
    value19 = value19 * 0.0f;
    store<F32>(arg3, 8, (value19 + (value21 + (value18 * value22))));
    store<F32>(arg3, 0, (value19 + ((value20 * value18) + value23)));
    value19 = load<F32>(arg3, 20);
    value20 = load<F32>(arg3, 4);
    value21 = value20 * 0.0f;
    value22 = load<F32>(arg3, 12);
    value23 = value22 * 0.0f;
    store<F32>(arg3, 20, (value19 + (value21 + value23)));
    value19 = value19 * 0.0f;
    store<F32>(arg3, 12, (value19 + (value21 + (value18 * value22))));
    store<F32>(arg3, 4, (value19 + ((value20 * value18) + value23)));
    setlinewidth(load<U32>(arg3, 228), 7.0f);
    if (U32(load<U8>(arg3, 56)) != 1u) {
        store<U8>(arg3, 56, 1u);
        setlinejoin(load<U32>(arg3, 228), 1u);
    }
    if (load<U32>(arg3, 52) != 1u) {
        store<U32>(arg3, 52, 1u);
        setlinecap(load<U32>(arg3, 228), 1u);
    }
    value9 = load<U8>(arg1, 4);
    value28 = U64(value9);
    value4 = 176u;
    value7 = 93u;
    scratch3 = 144u;
    value11 = 51u;
    value12 = 51u;
    value13 = 51u;
    switch ((value9 - 14u)) {
        case 0: goto done7;
        case 1: goto done8;
        case 2: goto done9;
        default: goto done8;
    }
done9:;
    value4 = 110u;
    value7 = 198u;
    scratch3 = 212u;
    goto done7;
done8:;
    value4 = (value9 - 59u) & 255u;
    value11 = U32(value4 < 2u) ? 2039583u : 3355443u;
    value12 = value11 >> 8;
    value13 = value11 >> 16;
    if (value9 == 17u) {
        value4 = 110u;
        value7 = 198u;
        scratch3 = 212u;
        goto done7;
    }
    if (value4 > 1u) {
        value4 = value9 == 15u;
        scratch3 = value4 ? 4294967184u : 4294967178u;
        value7 = value4 ? 93u : 4294967234u;
        value4 = value4 ? 4294967216u : 85u;
        goto done7;
    }
    value7 = 23u;
    scratch3 = 173u;
    value4 = 23u;
done7:;
    if (!arg2) goto done12;
    scratch6 = frame + 24u;
    value10 = load<U32>(arg2, 80);
    composeflash(scratch6, value10);
    value14 = U32(load<U8>(frame, 24));
    value15 = U32(load<U8>(frame, 25));
    value16 = U32(load<U8>(frame, 26));
    value8 = U32(load<U8>(frame, 27));
    composeflash(scratch6, value10);
    value18 = 1.0f - (F32((F64(value8) / 255.0)));
    value19 = ((value18 * (F32(((F64((value11 & 255u))) / 255.0)))) + (F32((F64(value16) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done13;
    }
    word0 = 0u;
done13:;
    value11 = word0;
    value19 = ((value18 * (F32(((F64((value12 & 255u))) / 255.0)))) + (F32((F64(value15) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done15;
    }
    word0 = 0u;
done15:;
    value12 = word0;
    value18 = ((value18 * (F32((F64(value13) / 255.0)))) + (F32((F64(value14) / 255.0)))) * 255.0f;
    real0 = value18;
    if (U32(real0 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value18);
        goto done17;
    }
    word0 = 0u;
done17:;
    value13 = word0;
    value18 = 1.0f - (F32((F64(U32(load<U8>(frame, 27))) / 255.0)));
    value19 = ((value18 * (F32(((F64((value4 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 26))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done19;
    }
    word0 = 0u;
done19:;
    value4 = word0;
    value19 = ((value18 * (F32(((F64((value7 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 25))) / 255.0)))) * 255.0f;
    if (U32(value19 < 4294967296.0f) & U32(value19 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value19);
        goto done21;
    }
    word0 = 0u;
done21:;
    value7 = word0;
    value18 = ((value18 * (F32(((F64((scratch3 & 255u))) / 255.0)))) + (F32((F64(U32(load<U8>(frame, 24))) / 255.0)))) * 255.0f;
    real0 = value18;
    if (U32(real0 < 4294967296.0f) & U32(value18 >= 0.0f)) {
        scratch3 = U32(__builtin_wasm_trunc_u_i32_f32(value18));
        goto done12;
    }
    scratch3 = 0u;
done12:;
    store<U8>(frame, 22, value11);
    store<U8>(frame, 497, value12);
    store<U8>(frame, 496, value13);
    store<U8>(frame, 498, value11);
    store<U16>(frame, 20, U32(load<U16>(frame, 496)));
    setfillcolor(arg3, (frame + 20u));
    beginpath(load<U32>(arg3, 228));
    applytransform(arg3);
    arcpath(load<U32>(arg3, 228), 0.0f, -30.0f, 15.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg3, 228));
    beginpath(load<U32>(arg3, 228));
    applytransform(arg3);
    arcpath(load<U32>(arg3, 228), 0.0f, 30.0f, 15.0f, 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg3, 228));
    if (!(U32(load<U8>(6322388u, 0)) & 1u)) {
        framebase = clientmem::pushframe(16);
        store<U32>(6322336u, 0, 6322272u);
        store<U32>(6322260u, 0, 6322228u);
        store<U32>(6322216u, 0, 6321960u);
        store<U32>(6322360u, 0, 4294967295u);
        store<U64>(6322340u, 0, 137438953472ull);
        store<U64>(6322264u, 0, 274877906944ull);
        store<U64>(6322220u, 0, 274877906944ull);
        store<U64>(6322352u, 0, 4ull);
        store<U8>(6322366u, 0, 0u);
        store<U16>(6322364u, 0, 0u);
        store<U16>(6322348u, 0, 0u);
        store<U8>(6322384u, 0, 0u);
        store<U8>(6322380u, 0, 0u);
        store<U8>(6322376u, 0, 0u);
        store<U8>(6322368u, 0, 0u);
        store<U64>(framebase, 8, 4759178907331854336ull);
        store<U64>(framebase, 0, 13982550946334113792ull);
        word0 = mathusers483(6321960u, framebase, 0.0f, 180.0f);
        word0 = mathusers483(6321960u, framebase, 180.0f, 180.0f);
        if (load<U8>(6322376u, 0)) {
            value10 = load<U32>(6322368u, 0);
            if (!value10) goto done26;
            value14 = load<U32>(value10, 0);
            store<U32>(value10, 0, (value14 - 1u));
            if (value14 != 1u) goto done26;
            indirect371((value10 + 4u));
            freeblock(value10);
        done26:;
            store<U8>(6322376u, 0, 0u);
        }
        if (load<U8>(6322384u, 0)) {
            value10 = load<U32>(6322380u, 0);
            if (value10 != 4294967295u) {
                releasepathid(value10);
                store<U32>(6322380u, 0, 4294967295u);
            }
            store<U8>(6322384u, 0, 0u);
        }
        clientmem::popframe(framebase, 16);
        store<U8>(6322388u, 0, 1u);
    }
    value9 = U32((U32((576460752303509504ull >> (value28 & 63)))) & U32(value9 < 60u));
    if (arg2) {
        arg2 = load<U32>(arg2, 28);
        word0 = (arg2 & 32767u) ^ (arg2 >> 15);
        goto done31;
    }
    word0 = !value9;
done31:;
    arg2 = word0;
    if (!(word0 & 3u)) goto done30;
    if (((U32(load<U8>(arg1, 4)) - 61u) & 255u) < 254u) goto done30;
    if (!(U32(load<U8>(6322820u, 0)) & 1u)) {
        indirect410(6322392u, 410460u);
        store<U8>(6322820u, 0, 1u);
    }
    if (!(U32(load<U8>(6323252u, 0)) & 1u)) {
        owners768(6322824u, 6321960u, 6322392u);
        store<U8>(6323252u, 0, 1u);
    }
    if (!(U32(load<U8>(6323684u, 0)) & 1u)) {
        browserhooks403(6323256u, 6322824u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6323684u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(arg3, 16));
    store<U64>(frame, 32, load<U64>(arg3, 8));
    store<U64>(frame, 24, load<U64>(arg3, 0));
    store<U8>(arg3, 48, 1u);
    value18 = load<F32>(arg3, 16);
    value20 = load<F32>(arg3, 0);
    value21 = load<F32>(arg3, 8);
    store<F32>(arg3, 16, (value18 + ((value20 * 0.0f) + (value21 * 0.0f))));
    value24 = load<F32>(arg3, 20);
    value22 = load<F32>(arg3, 4);
    value23 = load<F32>(arg3, 12);
    store<F32>(arg3, 20, (value24 + ((value22 * 0.0f) + (value23 * 0.0f))));
    arg2 = urem(arg2, 2147483647u);
    scratch6 = udiv(arg2, 44488u);
    arg2 = ((scratch6 * 4294922808u) + arg2) * 48271u;
    scratch6 = scratch6 * 3399u;
    real0 = F32(U32((arg2 + (scratch6 ^ 4294967295u)) + U32(U32(arg2 < scratch6) ? 2147483647u : 0u)));
    value26 = F64((((real0 * 4.656613e-10f) * 6.2831854820251465f) + 0.0f));
    value27 = trigsine(value26);
    value25 = value18 * 0.0f;
    value18 = F32(trigcosine(value26));
    value19 = F32(value27);
    store<F32>(arg3, 0, (value25 + ((value20 * value18) + (value21 * value19))));
    store<F32>(arg3, 8, (value25 + ((value21 * value18) - (value20 * value19))));
    value20 = value24 * 0.0f;
    store<F32>(arg3, 4, (value20 + ((value22 * value18) + (value23 * value19))));
    store<F32>(arg3, 12, (value20 + ((value23 * value18) - (value22 * value19))));
    store<U8>(frame, 18, value4);
    store<U8>(frame, 489, value7);
    store<U8>(frame, 488, scratch3);
    store<U8>(frame, 490, value4);
    store<U16>(frame, 16, U32(load<U16>(frame, 488)));
    setfillcolor(arg3, (frame + 16u));
    arg2 = owners382(6322824u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg3);
        word0 = load<U32>(arg3, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6323212u, 0)));
    }
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((value4 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done37;
    }
    word1 = 0u;
done37:;
    arg2 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((value7 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done39;
    }
    word1 = 0u;
done39:;
    store<U8>(word0, 481, word1);
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((scratch3 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done41;
    }
    word1 = 0u;
done41:;
    store<U8>(word0, 480, word1);
    store<U8>(frame, 482, arg2);
    store<U16>(frame, 12, U32(load<U16>(frame, 480)));
    setfillcolor(arg3, (frame + 12u));
    arg2 = owners382(6323256u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg3);
        word0 = load<U32>(arg3, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6323644u, 0)));
    }
    store<U64>(arg3, 0, load<U64>(frame, 24));
    store<U64>(arg3, 16, load<U64>(frame, 40));
    store<U64>(arg3, 8, load<U64>(frame, 32));
    store<U8>(arg3, 48, 1u);
    goto done29;
done30:;
    if (!(U32(load<U8>(6324116u, 0)) & 1u)) {
        browserhooks403(6323688u, 6321960u, 7.0f, 1u, 1u, 1.0f);
        store<U8>(6324116u, 0, 1u);
    }
    store<U8>(frame, 10, value4);
    store<U8>(frame, 473, value7);
    store<U8>(frame, 472, scratch3);
    store<U8>(frame, 474, value4);
    store<U16>(frame, 8, U32(load<U16>(frame, 472)));
    setfillcolor(arg3, (frame + 8u));
    arg2 = owners382(6321960u);
    if (load<U32>(arg2, 0) != 4294967295u) {
        applytransform(arg3);
        word0 = load<U32>(arg3, 228);
        word1 = load<U32>(arg2, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6322348u, 0)));
    }
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((value4 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done46;
    }
    word1 = 0u;
done46:;
    arg2 = word1;
    store<U8>(word0, 6, word1);
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((value7 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done48;
    }
    word1 = 0u;
done48:;
    store<U8>(word0, 465, word1);
    word0 = frame;
    value26 = (__builtin_sqrt(((F64((scratch3 & 255u))) / 255.0))) * 0.8999999985098839;
    value26 = values379(((value26 * value26) * 255.0));
    if (U32(value26 < 4294967296.0) & U32(value26 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value26);
        goto done50;
    }
    word1 = 0u;
done50:;
    store<U8>(word0, 464, word1);
    store<U8>(frame, 466, arg2);
    store<U16>(frame, 4, U32(load<U16>(frame, 464)));
    setfillcolor(arg3, (frame + 4u));
    arg2 = owners382(6323688u);
    if (load<U32>(arg2, 0) == 4294967295u) goto done29;
    applytransform(arg3);
    word0 = load<U32>(arg3, 228);
    word1 = load<U32>(arg2, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(6324076u, 0)));
done29:;
    if (!value9) goto done52;
    if (!(!(U32(load<U8>(6324548u, 0)) & 1u))) goto branch53;
    framebase2 = clientmem::pushframe(1728);
    store<U8>((framebase2 + 1702u), 0u, 0u);
    store<U32>((framebase2 + 1672u), 0u, (framebase2 + 1608u));
    store<U32>((framebase2 + 1596u), 0u, (framebase2 + 1564u));
    store<U64>((framebase2 + 1676u), 0u, 137438953472ull);
    store<U64>((framebase2 + 1600u), 0u, 274877906944ull);
    store<U8>((framebase2 + 1720u), 0u, 0u);
    store<U8>((framebase2 + 1712u), 0u, 0u);
    store<U16>(framebase2, 1700, 0u);
    store<U32>(framebase2, 1696, 4294967295u);
    store<U16>(framebase2, 1684, 0u);
    store<U64>(framebase2, 1556, 274877906944ull);
    store<U8>(framebase2, 1716, 0u);
    store<U8>(framebase2, 1704, 0u);
    store<U64>(framebase2, 1688, 4ull);
    store<U32>(framebase2, 1552, (framebase2 + 1296u));
    value10 = framebase2 + 744u;
    value14 = framebase2 + 700u;
    value15 = framebase2 + 1176u;
    value7 = framebase2 + 1164u;
    value16 = framebase2 + 1132u;
    value9 = framebase2 + 1120u;
    value4 = 4294967295u;
repeat54:;
    store<U8>(framebase2, 1270, 0u);
    store<U32>(framebase2, 1240, value15);
    store<U32>(framebase2, 1164, value16);
    store<U64>(framebase2, 1256, 4ull);
    store<U16>(framebase2, 1252, 0u);
    store<U64>(framebase2, 1244, 137438953472ull);
    store<U64>(framebase2, 1168, 274877906944ull);
    store<U64>(framebase2, 1124, 274877906944ull);
    store<U16>(framebase2, 1268, 0u);
    store<U8>(framebase2, 1288, 0u);
    store<U8>(framebase2, 1284, 0u);
    store<U8>(framebase2, 1280, 0u);
    store<U8>(framebase2, 1272, 0u);
    store<U32>(framebase2, 1264, 4294967295u);
    store<U32>(framebase2, 1264, 0u);
    store<U32>(framebase2, 1120, (framebase2 + 864u));
    store<U32>(framebase2, 432, 1103626240u);
    arg2 = value4;
    value18 = F32(S32((arg2 * 5u)));
    value18 = value18 + value18;
    store<F32>(framebase2, 436, value18);
    browserhooks395(value9, (framebase2 + 432u));
    store<U8>(framebase2, 0, 0u);
    browserhooks380(value7, framebase2);
    if (((U32(load<U8>(framebase2, 1268)) - 1u) & 255u) <= 1u) {
        store<U8>(framebase2, 1268, 0u);
    }
    store<U32>(framebase2, 1256, 4u);
    if (load<U8>(framebase2, 1280)) {
        value4 = load<U32>(framebase2, 1272);
        if (!value4) goto done57;
        scratch6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (scratch6 - 1u));
        if (scratch6 != 1u) goto done57;
        indirect371((value4 + 4u));
        freeblock(value4);
    done57:;
        store<U8>(framebase2, 1280, 0u);
    }
    if (load<U8>(framebase2, 1288)) {
        value4 = load<U32>(framebase2, 1284);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(framebase2, 1284, 4294967295u);
        }
        store<U8>(framebase2, 1288, 0u);
    }
    recordwriters387((framebase2 + 864u));
    value4 = browserhooks421(value9, 2u);
    store<F32>(value4, 4, value18);
    store<U32>(value4, 0, 1110704128u);
    value18 = F32(S32((arg2 * 15u)));
    value18 = value18 + value18;
    store<U64>(value4, 8, ((U64(U32(__builtin_bit_cast(U32, value18))) << (32ull & 63)) | 1113325568ull));
    store<U8>(framebase2, 432, 2u);
    browserhooks380(value7, (framebase2 + 432u));
    store<U32>(framebase2, 1260, (load<U32>(framebase2, 1260) | 2u));
    if (load<U8>(framebase2, 1280)) {
        value4 = load<U32>(framebase2, 1272);
        if (!value4) goto done61;
        scratch6 = load<U32>(value4, 0);
        store<U32>(value4, 0, (scratch6 - 1u));
        if (scratch6 != 1u) goto done61;
        indirect371((value4 + 4u));
        freeblock(value4);
    done61:;
        store<U8>(framebase2, 1280, 0u);
    }
    if (load<U8>(framebase2, 1288)) {
        value4 = load<U32>(framebase2, 1284);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(framebase2, 1284, 4294967295u);
        }
        store<U8>(framebase2, 1288, 0u);
    }
    browserhooks403(framebase2, (framebase2 + 864u), 3.0f, 1u, 1u, 1.0f);
    value4 = framebase2 + 432u;
    scratch6 = framebase2 + 1296u;
    owners563(value4, scratch6, framebase2);
    scratch6 = owners516(scratch6, value4);
    if (!load<U8>(framebase2, 856)) goto done64;
    value4 = load<U32>(framebase2, 852);
    if (value4 == 4294967295u) goto done64;
    releasepathid(value4);
    store<U32>(framebase2, 852, 4294967295u);
done64:;
    if (!load<U8>(framebase2, 848)) goto done65;
    value4 = load<U32>(framebase2, 840);
    if (!value4) goto done65;
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    if (value8 != 1u) goto done65;
    indirect371((value4 + 4u));
    freeblock(value4);
done65:;
    if (!(U32(load<U8>(framebase2, 816)) & 1u)) goto done66;
    value4 = load<U32>(framebase2, 808);
    if (!value4) goto done66;
    freeblock(value4);
done66:;
    if (!(U32(load<U8>(framebase2, 740)) & 1u)) goto done67;
    value4 = load<U32>(framebase2, 732);
    if (!value4) goto done67;
    freeblock(value4);
done67:;
    if (!(U32(load<U8>(framebase2, 696)) & 1u)) goto done68;
    value4 = load<U32>(framebase2, 688);
    if (!value4) goto done68;
    freeblock(value4);
done68:;
    if (!load<U8>(framebase2, 424)) goto done69;
    value4 = load<U32>(framebase2, 420);
    if (value4 == 4294967295u) goto done69;
    releasepathid(value4);
    store<U32>(framebase2, 420, 4294967295u);
done69:;
    if (!load<U8>(framebase2, 416)) goto done70;
    value4 = load<U32>(framebase2, 408);
    if (!value4) goto done70;
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    if (value8 != 1u) goto done70;
    indirect371((value4 + 4u));
    freeblock(value4);
done70:;
    if (!(U32(load<U8>(framebase2, 384)) & 1u)) goto done71;
    value4 = load<U32>(framebase2, 376);
    if (!value4) goto done71;
    freeblock(value4);
done71:;
    if (!(U32(load<U8>(framebase2, 308)) & 1u)) goto done72;
    value4 = load<U32>(framebase2, 300);
    if (!value4) goto done72;
    freeblock(value4);
done72:;
    if (!(U32(load<U8>(framebase2, 264)) & 1u)) goto done73;
    value4 = load<U32>(framebase2, 256);
    if (!value4) goto done73;
    freeblock(value4);
done73:;
    store<U8>(framebase2, 838, 0u);
    store<U32>(framebase2, 808, value10);
    store<U32>(framebase2, 732, value14);
    store<U16>(framebase2, 836, 0u);
    store<U32>(framebase2, 832, 4294967295u);
    store<U16>(framebase2, 820, 0u);
    store<U64>(framebase2, 812, 137438953472ull);
    store<U64>(framebase2, 736, 274877906944ull);
    store<U64>(framebase2, 692, 274877906944ull);
    store<U8>(framebase2, 856, 0u);
    store<U8>(framebase2, 852, 0u);
    store<U8>(framebase2, 848, 0u);
    store<U8>(framebase2, 840, 0u);
    store<U64>(framebase2, 824, 4ull);
    value4 = framebase2 + 432u;
    store<U32>(framebase2, 688, value4);
    store<U32>(framebase2, 8, 1114636288u);
    store<U32>(framebase2, 0, 1112014848u);
    value18 = value18 + -5.0f;
    store<F32>(framebase2, 4, value18);
    store<F32>(framebase2, 12, (value18 + 10.0f));
    word0 = mathusers483(value4, framebase2, 0.0f, 180.0f);
    value8 = mathusers483(word0, framebase2, 180.0f, 180.0f);
    if (load<U8>(framebase2, 848)) {
        value4 = load<U32>(framebase2, 840);
        if (!value4) goto done75;
        value17 = load<U32>(value4, 0);
        store<U32>(value4, 0, (value17 - 1u));
        if (value17 != 1u) goto done75;
        indirect371((value4 + 4u));
        freeblock(value4);
    done75:;
        store<U8>(framebase2, 848, 0u);
    }
    if (load<U8>(framebase2, 856)) {
        value4 = load<U32>(framebase2, 852);
        if (value4 != 4294967295u) {
            releasepathid(value4);
            store<U32>(framebase2, 852, 4294967295u);
        }
        store<U8>(framebase2, 856, 0u);
    }
    owners563(framebase2, scratch6, value8);
    scratch6 = owners516(scratch6, framebase2);
    if (!load<U8>(framebase2, 424)) goto done78;
    value4 = load<U32>(framebase2, 420);
    if (value4 == 4294967295u) goto done78;
    releasepathid(value4);
    store<U32>(framebase2, 420, 4294967295u);
done78:;
    if (!load<U8>(framebase2, 416)) goto done79;
    value4 = load<U32>(framebase2, 408);
    if (!value4) goto done79;
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    if (value8 != 1u) goto done79;
    indirect371((value4 + 4u));
    freeblock(value4);
done79:;
    if (!(U32(load<U8>(framebase2, 384)) & 1u)) goto done80;
    value4 = load<U32>(framebase2, 376);
    if (!value4) goto done80;
    freeblock(value4);
done80:;
    if (!(U32(load<U8>(framebase2, 308)) & 1u)) goto done81;
    value4 = load<U32>(framebase2, 300);
    if (!value4) goto done81;
    freeblock(value4);
done81:;
    if (!(U32(load<U8>(framebase2, 264)) & 1u)) goto done82;
    value4 = load<U32>(framebase2, 256);
    if (!value4) goto done82;
    freeblock(value4);
done82:;
    if (!load<U8>(framebase2, 856)) goto done83;
    value4 = load<U32>(framebase2, 852);
    if (value4 == 4294967295u) goto done83;
    releasepathid(value4);
    store<U32>(framebase2, 852, 4294967295u);
done83:;
    if (!load<U8>(framebase2, 848)) goto done84;
    value4 = load<U32>(framebase2, 840);
    if (!value4) goto done84;
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    if (value8 != 1u) goto done84;
    indirect371((value4 + 4u));
    freeblock(value4);
done84:;
    if (!(U32(load<U8>(framebase2, 816)) & 1u)) goto done85;
    value4 = load<U32>(framebase2, 808);
    if (!value4) goto done85;
    freeblock(value4);
done85:;
    if (!(U32(load<U8>(framebase2, 740)) & 1u)) goto done86;
    value4 = load<U32>(framebase2, 732);
    if (!value4) goto done86;
    freeblock(value4);
done86:;
    if (!(U32(load<U8>(framebase2, 696)) & 1u)) goto done87;
    value4 = load<U32>(framebase2, 688);
    if (!value4) goto done87;
    freeblock(value4);
done87:;
    if (!load<U8>(framebase2, 1288)) goto done88;
    value4 = load<U32>(framebase2, 1284);
    if (value4 == 4294967295u) goto done88;
    releasepathid(value4);
    store<U32>(framebase2, 1284, 4294967295u);
done88:;
    if (!load<U8>(framebase2, 1280)) goto done89;
    value4 = load<U32>(framebase2, 1272);
    if (!value4) goto done89;
    value8 = load<U32>(value4, 0);
    store<U32>(value4, 0, (value8 - 1u));
    if (value8 != 1u) goto done89;
    indirect371((value4 + 4u));
    freeblock(value4);
done89:;
    if (!(U32(load<U8>(framebase2, 1248)) & 1u)) goto done90;
    value4 = load<U32>(framebase2, 1240);
    if (!value4) goto done90;
    freeblock(value4);
done90:;
    if (!(U32(load<U8>(framebase2, 1172)) & 1u)) goto done91;
    value4 = load<U32>(framebase2, 1164);
    if (!value4) goto done91;
    freeblock(value4);
done91:;
    if (!(U32(load<U8>(framebase2, 1128)) & 1u)) goto done92;
    value4 = load<U32>(framebase2, 1120);
    if (!value4) goto done92;
    freeblock(value4);
done92:;
    value4 = arg2 + 2u;
    if (S32(arg2) < 0) goto repeat54;
    owners629(6324120u, scratch6);
    if (!load<U8>(framebase2, 1720)) goto done93;
    arg2 = load<U32>(framebase2, 1716);
    if (arg2 == 4294967295u) goto done93;
    releasepathid(arg2);
    store<U32>(framebase2, 1716, 4294967295u);
done93:;
    if (!load<U8>(framebase2, 1712)) goto done94;
    arg2 = load<U32>(framebase2, 1704);
    if (!arg2) goto done94;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (value4 - 1u));
    if (value4 != 1u) goto done94;
    indirect371((arg2 + 4u));
    freeblock(arg2);
done94:;
    if (!(U32(load<U8>(framebase2, 1680)) & 1u)) goto done95;
    arg2 = load<U32>(framebase2, 1672);
    if (!arg2) goto done95;
    freeblock(arg2);
done95:;
    if (!(U32(load<U8>(framebase2, 1604)) & 1u)) goto done96;
    arg2 = load<U32>(framebase2, 1596);
    if (!arg2) goto done96;
    freeblock(arg2);
done96:;
    if (!(U32(load<U8>(framebase2, 1560)) & 1u)) goto done97;
    arg2 = load<U32>(framebase2, 1552);
    if (!arg2) goto done97;
    freeblock(arg2);
done97:;
    clientmem::popframe(framebase2, 1728);
    store<U8>(6324548u, 0, 1u);
branch53:;
    store<U8>(frame, 2, value11);
    store<U8>(frame, 457, value12);
    store<U8>(frame, 456, value13);
    store<U8>(frame, 458, value11);
    store<U16>(frame, 0, U32(load<U16>(frame, 456)));
    setfillcolor(arg3, frame);
    if (((U32(load<U8>(arg1, 4)) - 59u) & 255u) <= 1u) {
        if (!(U32(load<U8>(6324980u, 0)) & 1u)) {
            arg1 = frame + 24u;
            indirect410(arg1, 411395u);
            owners768(6324552u, 6324120u, arg1);
            owners443(arg1);
            store<U8>(6324980u, 0, 1u);
        }
        arg2 = 6324940u;
        value4 = owners382(6324552u);
        if (load<U32>(value4, 0) != 4294967295u) goto done98;
        goto done52;
    }
    arg2 = 6324508u;
    value4 = owners382(6324120u);
    if (load<U32>(value4, 0) == 4294967295u) goto done52;
done98:;
    applytransform(arg3);
    word0 = load<U32>(arg3, 228);
    word1 = load<U32>(value4, 0);
    fillstoredpath(word0, word1, U32(!load<U8>(arg2, 0)));
done52:;
    store<U64>(arg3, 0, load<U64>(frame, 504));
    store<U64>(arg3, 16, load<U64>(frame, 520));
    store<U64>(arg3, 8, load<U64>(frame, 512));
    store<U8>(arg3, 48, 1u);
    clientmem::popframe(frame, 528);
}

// 原函式 1971
void worldlayers1971(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, word0;
    F32 value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    F32 value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 value35 = 0, value36 = 0, value37 = 0, real0, real1, real2;
    F32 real3;
    F64 value38 = 0, value39 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(192);
    value5 = load<U32>((arg2 + 24u), 0u);
    store<U64>(frame, 112, (load<U64>((value5 + 16u), 0u)));
    store<U64>(frame, 104, load<U64>(value5, 8));
    store<U64>(frame, 96, load<U64>(value5, 0));
    browserhooks1934((frame + 72u), load<U32>(arg1, 0), arg2);
    value21 = load<F32>(arg2, 0);
    value22 = load<F32>(frame, 72);
    value2 = load<U32>(arg2, 24);
    store<U8>(value2, 48, 1u);
    value13 = load<F32>(value2, 20);
    value15 = value13 * 0.0f;
    value11 = load<F32>(value2, 4);
    value17 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value15 + ((value11 * 0.0f) + value17)));
    value16 = load<F32>(value2, 16);
    value14 = value16 * 0.0f;
    value12 = load<F32>(value2, 0);
    value18 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value14 + ((value12 * 0.0f) + value18)));
    real1 = value14;
    value14 = value18 * 0.0f;
    store<F32>(value2, 0, (real1 + (value12 + value14)));
    real1 = value13;
    real3 = value21 * 0.5f;
    value21 = value22 * 0.5f;
    value22 = real3 - value21;
    value13 = value17 * 0.0f;
    store<F32>(value2, 20, (real1 + ((value11 * value22) + value13)));
    store<F32>(value2, 16, (value16 + ((value12 * value22) + value14)));
    store<F32>(value2, 4, (value15 + (value11 + value13)));
    value6 = load<U32>(arg1, 0);
    store<U64>((frame + 64u), 0u, load<U64>(arg2, 56));
    store<U64>(frame, 56, load<U64>(arg2, 48));
    store<U64>(frame, 48, load<U64>(arg2, 40));
    store<U64>(frame, 40, load<U64>(arg2, 32));
    store<U64>(frame, 32, load<U64>(arg2, 24));
    store<U64>(frame, 24, load<U64>(arg2, 16));
    store<U64>(frame, 16, load<U64>(arg2, 8));
    store<U64>(frame, 8, load<U64>(arg2, 0));
    real1 = load<F32>(frame, 52);
    store<F32>(frame, 52, (real1 + ((load<F32>(arg2, 0) * 0.5f) - value21)));
    store<F32>(frame, 56, (load<F32>(frame, 56) + 0.0f));
    browserhooks1934((frame + 168u), value6, (frame + 8u));
    value30 = load<F32>(value6, 37412);
    arg1 = load<U32>(frame, 32);
    store<U64>(frame, 136, (load<U64>((arg1 + 16u), 0u)));
    store<U64>(frame, 128, load<U64>(arg1, 8));
    store<U64>(frame, 120, load<U64>(arg1, 0));
    arg2 = load<U8>(value6, 0);
    if (!arg2) goto branch2;
    value2 = value6 + 8u;
    value8 = value2 + (arg2 * 440u);
    value9 = value6 + 37412u;
    value35 = value30 * 0.5f;
    arg2 = arg1;
    value7 = 4294967295u;
    value21 = 0.0f;
repeat3:;
    ++value7;
    value4 = value9 + (value7 * 40u);
    value11 = load<F32>(value4, 44);
    value31 = load<F32>(frame, 36);
    real0 = value31;
    switch ((load<U32>(value6, 37408) - 1u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done8;
    }
done8:;
    value12 = load<F32>(value4, 40);
    real1 = 0.0f;
    goto done5;
done7:;
    value12 = load<F32>(value4, 40);
    real1 = value35 + (value12 * -0.5f);
    goto done5;
done6:;
    value12 = load<F32>(value4, 40);
    real1 = value30 - value12;
done5:;
    value22 = real1;
    value32 = real1 + load<F32>(frame, 52);
    real1 = value32;
    value13 = load<F32>(value4, 24);
    real3 = value13;
    if (real0 > (real1 + (U32(value12 < value13) ? value12 : real3))) goto done4;
    value36 = value31 + load<F32>(frame, 44);
    if (value36 < value32) goto done4;
    value33 = load<F32>(frame, 40);
    real0 = value33;
    value34 = value21 + load<F32>(frame, 56);
    real1 = value34;
    value12 = load<F32>(value4, 28);
    real3 = value12;
    if (real0 > (real1 + (U32(value11 < value12) ? value11 : real3))) goto done4;
    value37 = value33 + load<F32>(frame, 48);
    if (value37 < value34) goto done4;
    value15 = load<F32>(value4, 36);
    value17 = load<F32>(value4, 32);
    store<U8>(arg2, 48, 1u);
    value14 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value18 = load<F32>(arg2, 8);
    value19 = value14 + ((value11 * value22) + (value21 * value18));
    store<F32>(arg2, 16, value19);
    value20 = load<F32>((arg2 + 20u), 0u);
    value25 = value20 * 0.0f;
    value24 = load<F32>(arg2, 4);
    value23 = load<F32>(arg2, 12);
    value16 = value25 + ((value24 * 0.0f) + value23);
    store<F32>((arg2 + 12u), 0u, value16);
    value27 = value14 * 0.0f;
    value14 = value27 + (value18 + (value11 * 0.0f));
    store<F32>(arg2, 8, value14);
    value11 = value27 + (value11 + (value18 * 0.0f));
    store<F32>(arg2, 0, value11);
    value20 = value20 + ((value24 * value22) + (value21 * value23));
    store<F32>(arg2, 20, value20);
    value18 = value25 + (value24 + (value23 * 0.0f));
    store<F32>(arg2, 4, value18);
    value38 = F64(load<F32>(value2, 424));
    if (!(value38 > 0.0001)) goto branch9;
    store<U64>(frame, 160, (load<U64>((arg2 + 16u), 0u)));
    store<U64>(frame, 152, (load<U64>((arg2 + 8u), 0u)));
    store<U64>(frame, 144, load<U64>(arg2, 0));
    if (value38 <= 0.9999) {
        if (load<U8>(value2, 408)) {
            value23 = load<F32>(value2, 304);
            real0 = load<F32>(value2, 308);
            goto done11;
        }
        store<U8>(value2, 408, 1u);
        store<U64>(value2, 304, 4812096202982555648ull);
        store<U64>(value2, 400, 4776067404826411008ull);
        store<U64>(value2, 392, 4776067404826411008ull);
        store<U64>(value2, 384, 4776067404826411008ull);
        store<F32>(value2, 376, value17);
        store<F32>(value2, 368, value13);
        store<U64>(value2, 360, 4776067405963591680ull);
        store<U64>(value2, 352, 4776067405963591680ull);
        store<U64>(value2, 344, 4776067405963591680ull);
        store<F32>(value2, 340, value15);
        store<F32>(value2, 336, value17);
        store<F32>(value2, 332, value12);
        store<F32>(value2, 328, value13);
        store<U64>(value2, 320, 4812096202982555648ull);
        store<U64>(value2, 312, 4812096202982555648ull);
        store<F32>(value2, 380, (__builtin_wasm_max_f32((value15 + -50.0f), 0.0f)));
        store<F32>(value2, 372, (__builtin_wasm_max_f32((value12 + -50.0f), 0.0f)));
        value20 = load<F32>(arg2, 20);
        value16 = load<F32>(arg2, 12);
        value18 = load<F32>(arg2, 4);
        value19 = load<F32>(arg2, 16);
        value14 = load<F32>(arg2, 8);
        value11 = load<F32>(arg2, 0);
        value23 = 400.0f;
        real0 = 1e+02f;
    done11:;
        value24 = real0;
        value26 = value20 * 0.0f;
        value25 = value26 + ((value18 * 0.0f) + value16);
        store<F32>(arg2, 12, value25);
        value28 = value19 * 0.0f;
        value27 = value28 + ((value11 * 0.0f) + value14);
        store<F32>(arg2, 8, value27);
        value26 = value26 + (value18 + (value16 * 0.0f));
        store<F32>(arg2, 4, value26);
        value28 = value28 + (value11 + (value14 * 0.0f));
        store<F32>(arg2, 0, value28);
        real1 = value20;
        real2 = value18;
        value18 = value23 * 0.5f;
        value20 = value24 * 0.5f;
        value16 = real1 + ((real2 * value18) + (value16 * value20));
        store<F32>(arg2, 20, value16);
        value14 = value19 + ((value11 * value18) + (value14 * value20));
        store<F32>(arg2, 16, value14);
        value11 = load<F32>(value2, 424);
        store<U8>(arg2, 48, 1u);
        value18 = value26 * 0.0f;
        value19 = value25 * 0.0f;
        value20 = (value18 + value19) + value16;
        value29 = value16 * 0.0f;
        value16 = value29 + ((value26 * value11) + value19);
        value19 = value23 * -0.5f;
        value24 = value24 * -0.5f;
        value18 = value29 + (value18 + (value25 * value11));
        store<F32>(arg2, 20, (value20 + ((value16 * value19) + (value24 * value18))));
        value23 = value28 * 0.0f;
        value25 = value27 * 0.0f;
        value26 = (value23 + value25) + value14;
        value29 = value14 * 0.0f;
        value14 = value29 + ((value28 * value11) + value25);
        value11 = value29 + (value23 + (value27 * value11));
        store<F32>(arg2, 16, (value26 + ((value14 * value19) + (value24 * value11))));
        value19 = value20 * 0.0f;
        store<F32>(arg2, 12, (value19 + ((value16 * 0.0f) + value18)));
        value20 = value26 * 0.0f;
        store<F32>(arg2, 8, (value20 + ((value14 * 0.0f) + value11)));
        store<F32>(arg2, 4, (value19 + (value16 + (value18 * 0.0f))));
        store<F32>(arg2, 0, (value20 + (value14 + (value11 * 0.0f))));
    }
    if (load<U8>(value2, 408)) {
        real0 = load<F32>(value2, 304);
        goto done13;
    }
    store<U8>(value2, 408, 1u);
    store<U64>(value2, 304, 4812096202982555648ull);
    store<U64>(value2, 400, 4776067404826411008ull);
    store<U64>(value2, 392, 4776067404826411008ull);
    store<U64>(value2, 384, 4776067404826411008ull);
    store<F32>(value2, 376, value17);
    store<F32>(value2, 368, value13);
    store<U64>(value2, 360, 4776067405963591680ull);
    store<U64>(value2, 352, 4776067405963591680ull);
    store<U64>(value2, 344, 4776067405963591680ull);
    store<F32>(value2, 340, value15);
    store<F32>(value2, 336, value17);
    store<F32>(value2, 332, value12);
    store<F32>(value2, 328, value13);
    store<U64>(value2, 320, 4812096202982555648ull);
    store<U64>(value2, 312, 4812096202982555648ull);
    store<F32>(value2, 380, (__builtin_wasm_max_f32((value15 + -50.0f), 0.0f)));
    store<F32>(value2, 372, (__builtin_wasm_max_f32((value12 + -50.0f), 0.0f)));
    real0 = 4e+02f;
done13:;
    value11 = real0;
    real0 = value31;
    real1 = value32;
    switch ((load<U32>(value2, 300) - 1u)) {
        case 0: goto done18;
        case 1: goto done17;
        default: goto done19;
    }
done19:;
    value12 = load<F32>(value2, 344);
    real2 = 0.0f;
    goto done16;
done18:;
    value12 = load<F32>(value2, 344);
    real2 = (value11 * 0.5f) - (value12 * 0.5f);
    goto done16;
done17:;
    value12 = load<F32>(value2, 344);
    real2 = value11 - value12;
done16:;
    value11 = real2;
    value13 = real1 + real2;
    real1 = value13;
    value15 = load<F32>(value2, 328);
    real3 = value15;
    if (real0 > (real1 + (U32(value12 < value15) ? value12 : real3))) goto done15;
    if (value13 > value36) goto done15;
    value12 = value34 + 0.0f;
    real1 = value12;
    value13 = load<F32>(value2, 348);
    real2 = value13;
    value15 = load<F32>(value2, 332);
    real3 = value15;
    if (value33 > (real1 + (U32(value13 < value15) ? real2 : real3))) goto done15;
    if (value12 > value37) goto done15;
    store<U8>(arg2, 48, 1u);
    value12 = load<F32>(arg2, 20);
    value15 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    value18 = value13 * 0.0f;
    value16 = value12 + ((value15 * value11) + value18);
    store<F32>(arg2, 20, value16);
    value19 = load<F32>(arg2, 16);
    value17 = load<F32>(arg2, 0);
    value20 = load<F32>(arg2, 8);
    value24 = value20 * 0.0f;
    value14 = value19 + ((value17 * value11) + value24);
    store<F32>(arg2, 16, value14);
    value23 = value12 * 0.0f;
    value12 = value23 + (value13 + (value15 * 0.0f));
    store<F32>(arg2, 12, value12);
    value19 = value19 * 0.0f;
    value13 = value19 + (value20 + (value17 * 0.0f));
    store<F32>(arg2, 8, value13);
    value15 = value23 + (value15 + value18);
    store<F32>(arg2, 4, value15);
    value17 = value19 + (value17 + value24);
    store<F32>(arg2, 0, value17);
    value10 = U32(load<U8>(value2, 16)) * 100u;
    if (load<U8>((value10 + 6476368u), 0u)) {
        word0 = copymemory((value2 + 192u), (value10 + 6476276u), 88u);
        value16 = load<F32>(arg2, 20);
        value15 = load<F32>(arg2, 4);
        value14 = load<F32>(arg2, 16);
        value13 = load<F32>(arg2, 8);
        value17 = load<F32>(arg2, 0);
        value12 = load<F32>(arg2, 12);
    }
    store<U64>(frame, 184, load<U64>(arg2, 16));
    store<U64>(frame, 176, load<U64>(arg2, 8));
    store<U64>(frame, 168, load<U64>(arg2, 0));
    store<U8>(arg2, 48, 1u);
    store<F32>(arg2, 20, (value16 + ((value15 * 200.0f) + (value12 * 25.0f))));
    store<F32>(arg2, 16, (value14 + ((value17 * 200.0f) + (value13 * 25.0f))));
    value16 = value16 * 0.0f;
    store<F32>(arg2, 12, (value16 + ((value15 * 0.0f) + value12)));
    value14 = value14 * 0.0f;
    store<F32>(arg2, 8, (value14 + ((value17 * 0.0f) + value13)));
    store<F32>(arg2, 4, (value16 + (value15 + (value12 * 0.0f))));
    store<F32>(arg2, 0, (value14 + (value17 + (value13 * 0.0f))));
    if (load<F32>(value2, 92) == 36.0f) goto done21;
    store<U32>(value2, 92, 1108344832u);
    if (load<U8>(value2, 52)) {
        store<U8>(value2, 52, 0u);
    }
    if (!U32(load<U8>((value2 + 64u), 0u))) goto done21;
    store<U8>(value2, 64, 0u);
done21:;
    if (load<F32>(value2, 188) == 22.0f) goto done23;
    store<U32>(value2, 188, 1102053376u);
    if (load<U8>(value2, 148)) {
        store<U8>(value2, 148, 0u);
    }
    if (!load<U8>(value2, 160)) goto done23;
    store<U8>(value2, 160, 0u);
done23:;
    store<U64>(value2, 264, 13871086852301127680ull);
    store<U8>(value2, 224, 1u);
    store<U64>(value2, 200, 4877116922577551360ull);
    store<U32>(value2, 208, 0u);
    time_ms = clockms();
    value39 = load<F64>((value2 + 280u), 0u);
    store<F64>(value2, 280, time_ms);
    drawhealthlayers(arg2, (F64((F32((time_ms - value39))))), (value2 + 20u), (value2 + 192u));
    store<U64>(arg2, 16, load<U64>(frame, 184));
    store<U64>(arg2, 8, load<U64>(frame, 176));
    store<U64>(arg2, 0, load<U64>(frame, 168));
    value16 = load<F32>(arg2, 20);
    value12 = load<F32>(arg2, 12);
    value13 = load<F32>(arg2, 4);
    store<F32>(arg2, 20, (value16 + ((value12 * -0.0f) - (value13 * value11))));
    value14 = load<F32>(arg2, 16);
    value15 = load<F32>(arg2, 8);
    value17 = load<F32>(arg2, 0);
    store<F32>(arg2, 16, (value14 + ((value15 * -0.0f) - (value17 * value11))));
    value11 = value16 * 0.0f;
    store<F32>(arg2, 12, (value11 + (value12 + (value13 * 0.0f))));
    value16 = value14 * 0.0f;
    store<F32>(arg2, 8, (value16 + (value15 + (value17 * 0.0f))));
    store<F32>(arg2, 4, (value11 + (value13 + (value12 * 0.0f))));
    store<F32>(arg2, 0, (value16 + (value17 + (value15 * 0.0f))));
done15:;
    store<U64>(arg2, 0, load<U64>(frame, 144));
    store<U64>(arg2, 16, load<U64>(frame, 160));
    store<U64>(arg2, 8, load<U64>(frame, 152));
    store<U8>(arg2, 48, 1u);
branch9:;
    arg2 = load<U32>(frame, 32);
    store<U8>(arg2, 48, 1u);
    value15 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value17 = -value22;
    value12 = load<F32>(arg2, 8);
    store<F32>(arg2, 16, (value15 + ((value11 * value17) - (value12 * value21))));
    value16 = load<F32>((arg2 + 20u), 0u);
    value14 = value16 * 0.0f;
    value22 = load<F32>(arg2, 4);
    value13 = load<F32>(arg2, 12);
    store<F32>((arg2 + 12u), 0u, (value14 + ((value22 * 0.0f) + value13)));
    value15 = value15 * 0.0f;
    store<F32>(arg2, 8, (value15 + (value12 + (value11 * 0.0f))));
    store<F32>(arg2, 0, (value15 + (value11 + (value12 * 0.0f))));
    store<F32>(arg2, 20, (value16 + ((value22 * value17) - (value13 * value21))));
    store<F32>(arg2, 4, (value14 + (value22 + (value13 * 0.0f))));
    value11 = load<F32>(value4, 44);
done4:;
    value21 = value21 + value11;
    value2 = value2 + 440u;
    if (value2 != value8) goto repeat3;
branch2:;
    store<U64>(arg1, 0, load<U64>(frame, 120));
    store<U64>(arg1, 16, load<U64>(frame, 136));
    store<U64>(arg1, 8, load<U64>(frame, 128));
    store<U8>(arg1, 48, 1u);
    store<U64>(value5, 16, load<U64>(frame, 112));
    store<U64>(value5, 8, load<U64>(frame, 104));
    store<U64>(value5, 0, load<U64>(frame, 96));
    store<U8>(value5, 48, 1u);
    clientmem::popframe(frame, 192);
}

// 原函式 2409
void worldlayers2409(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 copydest;
    U32 copydest2;
    U32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    U32 value20 = 0, value21 = 0, value22 = 0, word0, word1, word2;
    U32 word3, word4, word5;
    F32 value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0;
    F32 rootvalue;
    F32 value29 = 0, value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0;
    F32 value35 = 0, real1, real3;
    F32 minimum7;
    F64 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    F64 value42 = 0, decimal0, decimal1, decimal2;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum8;
    F64 minimum9;
    U64 value43 = 0, value44 = 0;
    frame = clientmem::pushframe(208);
    value16 = load<U32>(arg1, 8);
    switch ((arg2 - 3u)) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done6;
        case 3: goto done3;
        case 4: goto done3;
        case 5: goto done3;
        case 6: goto done3;
        case 7: goto done7;
        default: goto done3;
    }
done7:;
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    word0 = load<U32>(arg1, 4);
    value36 = load<F64>(word0, 0);
    value3 = U32(load<U8>(6243808u, 0));
    word1 = load<U32>(arg1, 0);
    value5 = load<U32>(word1, 0);
    store<U32>(frame, 172, value5);
    if (!load<U8>(5213080u, 0)) {
        store<U32>(5213072u, 0, 0u);
        store<U32>(5213068u, 0, 0u);
        store<U32>(5213076u, 0, 0u);
        store<U8>(5213080u, 0, 1u);
    }
    value23 = F32(value36);
    if (!load<U8>(5213136u, 0)) {
        store<U32>(frame, 188, 633u);
        store<U32>(frame, 184, 4429056u);
        value2 = frame + 184u;
        store<U32>(frame, 200, value2);
        indirect989(5213088u, value2);
        value5 = load<U32>(frame, 200);
        word1 = value5;
        if (value2 == word1) {
            value5 = frame + 184u;
            word0 = load<U32>(frame, 184) + 16u;
            goto done12;
        }
        if (value5) {
            word0 = load<U32>(value5, 0) + 20u;
        done12:;
            value2 = word0;
            word0 = value5;
            word1 = load<U32>(value2, 0);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
        }
        store<U8>(5213136u, 0, 1u);
        value5 = load<U32>(frame, 172);
    }
    store<U32>(5213088u, 0, 0u);
    paths614(5213088u, value5, value23);
    value3 = load<U32>((value3 ? 6243688u : 2320u), 0u);
    word0 = value3;
    if (!load<U8>(word0, 3)) {
        value19 = 6u;
        word0 = 7u;
        goto done14;
    }
    word2 = load<U32>(value3, 1388);
    value2 = U32(load<U8>(word2, 492)) & 1u;
    value19 = value2 ? 4u : 6u;
    word0 = value2 ? 5u : 7u;
done14:;
    value20 = word0;
    value2 = load<U32>(value3, 328);
    value6 = load<U32>(value3, 284);
    value5 = value2 > value6;
    word3 = load<U32>(value3, 372);
    value6 = word3 < U32(U32(value2 < value6) ? value2 : value6);
    value2 = load<U32>((value3 + (value6 ? 372u : (value5 ? 284u : 328u))), 0u);
    word0 = value2;
    if (!word0) goto done4;
    value15 = value6 ? (value3 + 372u) : (value5 ? (value3 + 284u) : (value3 + 328u));
    value6 = load<U32>(value15, 8);
    value43 = load<U64>(4429088u, 0);
    value5 = 0u;
repeat16:;
    word0 = load<U32>((value6 + (value5 << 2)), 0u);
    value3 = load<U32>(word0, 0);
    value9 = load<U32>(value3, 88);
    if (!load<U8>(value9, 36)) {
        value2 = load<U8>(value9, 15);
        word0 = value2;
        if (word0 == 255u) goto done2;
        value10 = load<U32>(value3, 80);
        value17 = load<U32>(value3, 84);
        store<U32>(frame, 120, (frame + 96u));
        store<U64>(frame, 144, value43);
        word2 = load<U32>(((frame + 144u) + (value2 << 2)), 0u);
        value21 = reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 120u), (value9 + 13u));
        value22 = load<U32>(value3, 28) & 32767u;
        value2 = load<U32>(5213072u, 0);
        word0 = value2;
        value13 = load<U32>(5213068u, 0);
        value7 = value13 + 1u;
        word1 = value7;
        if (word0 >= word1) {
            value6 = load<U32>(5213076u, 0);
            goto done18;
        }
        value3 = value2 ? (value2 << 1) : 3u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value7);
        value8 = load<U32>(5213076u, 0);
        value6 = allocblock((value2 * 20u));
        if (!value13) goto done21;
        value11 = 0u;
        value3 = 0u;
        if ((value13 - 1u) >= 3u) {
            value18 = value13 & 4294967292u;
            do {
                value12 = value3 * 20u;
                value14 = value6 + value12;
                value12 = value8 + value12;
                store<U64>(value14, 0, load<U64>(value12, 0));
                store<U32>(value14, 16, load<U32>(value12, 16));
                store<U64>(value14, 8, load<U64>(value12, 8));
                value12 = (value3 | 1u) * 20u;
                value14 = value6 + value12;
                value12 = value8 + value12;
                store<U32>(value14, 16, load<U32>(value12, 16));
                store<U64>(value14, 8, load<U64>(value12, 8));
                store<U64>(value14, 0, load<U64>(value12, 0));
                value12 = (value3 | 2u) * 20u;
                value14 = value6 + value12;
                value12 = value8 + value12;
                store<U32>(value14, 16, load<U32>(value12, 16));
                store<U64>(value14, 8, load<U64>(value12, 8));
                store<U64>(value14, 0, load<U64>(value12, 0));
                value12 = (value3 | 3u) * 20u;
                value14 = value6 + value12;
                value12 = value8 + value12;
                store<U32>(value14, 16, load<U32>(value12, 16));
                store<U64>(value14, 8, load<U64>(value12, 8));
                store<U64>(value14, 0, load<U64>(value12, 0));
                value3 = value3 + 4u;
                word0 = value3;
            } while (word0 != value18);
        }
        value18 = value13 & 3u;
        if (!value18) goto done21;
        do {
            value12 = value3 * 20u;
            value14 = value6 + value12;
            value12 = value8 + value12;
            store<U64>(value14, 0, load<U64>(value12, 0));
            store<U32>(value14, 16, load<U32>(value12, 16));
            store<U64>(value14, 8, load<U64>(value12, 8));
            ++value3;
            ++value11;
            word0 = value11;
        } while (word0 != value18);
    done21:;
        freeblock(value8);
        store<U32>(5213076u, 0, value6);
        store<U32>(5213072u, 0, value2);
    done18:;
        value2 = value6 + (value13 * 20u);
        store<U32>(value2, 16, value22);
        store<U32>(value2, 12, value21);
        store<U32>(value2, 8, value9);
        store<U32>(value2, 4, value10);
        store<U32>(value2, 0, value17);
        store<U32>(5213068u, 0, value7);
        value2 = load<U32>(value15, 0);
    }
    do {
        ++value5;
        word0 = value5;
        if (word0 >= value2) goto done4;
        value6 = load<U32>(value15, 8);
        word0 = load<U32>((value6 + (value5 << 2)), 0u);
        value3 = load<U32>(word0, 0);
        store<U32>(frame, 144, 224u);
        value3 = U32(load<U8>(value3, 57));
        store<U8>(frame, 123, 0u);
        store<U16>(frame, 121, 0u);
        store<U8>(frame, 120, (value3 & 224u));
    } while ((comparebytes((frame + 120u), (frame + 144u), 4u)));
    goto repeat16;
done6:;
    value2 = load<U32>(value16, 152);
    word0 = value2;
    if (!word0) goto done3;
    value6 = load<U32>(value16, 160);
    value13 = value6 + (value2 << 2);
    word0 = load<U32>(arg1, 0);
    value2 = load<U32>(word0, 0);
    word1 = load<U32>(arg1, 4);
    value23 = F32(load<F64>(word1, 0));
    value36 = expmone((F64(value23) * -0.006321630939469577));
    minimum = __builtin_wasm_min_f64((-value36), 1.0);
    value37 = U32(value36 > 0.0) ? 0.0 : minimum;
    do {
        word0 = load<U32>(value6, 0);
        value5 = load<U32>(word0, 0);
        store<U64>(frame, 200, load<U64>(value2, 16));
        store<U64>(frame, 192, load<U64>(value2, 8));
        store<U64>(frame, 184, load<U64>(value2, 0));
        value3 = load<U32>(value5, 80);
        word0 = value3;
        if (!load<U8>(word0, 24)) goto done27;
        word0 = load<U32>(value3, 0);
        if (!(U32(load<U8>(word0, 56)) & 1u)) goto done27;
        store<U32>(value3, 80, 0u);
    done27:;
        value38 = F64(load<F32>(value3, 80));
        value36 = ((1.0 - value38) * value37) + value38;
        if (!U32(value37 > 0.0)) goto done28;
        if (value36 != value38) goto done28;
        value36 = nextfloat(value38, 1.0);
    done28:;
        store<F32>(value3, 80, F32(value36));
        value5 = load<U32>(value5, 100);
        if (value5) {
            value3 = load<U32>(value5, 32);
            if (value3) goto done31;
            word0 = load<U32>(value5, 0);
            value3 = load<U32>(word0, 0);
            word0 = value3;
            if (load<U8>(word0, 3)) {
                word0 = load<U32>(value3, 1388);
                word0 = U32(load<U8>(word0, 492)) & 1u;
                goto done32;
            }
            word0 = 0u;
        done32:;
            value3 = word0;
            word0 = load<U8>(value5, 12);
            value8 = mobdefinition(word0);
            value9 = U32(load<U16>(value5, 12));
            store<U8>(frame, 146, value3);
            store<U16>(frame, 144, value9);
            word1 = load<U32>(value8, 144);
            value3 = reinterpret_cast<U32(*)(U32)>(word1)((frame + 144u));
            value8 = load<U32>(value5, 32);
            store<U32>(value5, 32, value3);
            if (!value8) goto done31;
            word0 = value8;
            word1 = load<U32>(value8, 0);
            word1 = load<U32>(word1, 4);
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            value3 = load<U32>(value5, 32);
        done31:;
            word0 = value3;
            word1 = load<U32>(value5, 0);
            word2 = value2;
            real3 = value23;
            word4 = load<U32>(value3, 0);
            word4 = load<U32>(word4, 40);
            reinterpret_cast<void(*)(U32, U32, U32, F32)>(word4)(word0, word1, word2, real3);
            goto done29;
        }
        recordwriters2550(value3, value2);
    done29:;
        store<U64>(value2, 0, load<U64>(frame, 184));
        store<U64>(value2, 16, load<U64>(frame, 200));
        store<U64>(value2, 8, load<U64>(frame, 192));
        store<U8>(value2, 48, 1u);
        value6 = value6 + 4u;
        word0 = value6;
    } while (word0 != value13);
    goto done3;
done5:;
    value2 = load<U32>((value16 - 24936u), 0u);
    word0 = value2;
    word3 = load<U32>(value2, 328);
    value3 = word3 > load<U32>(value2, 40);
    word3 = value3;
    if (!(load<U32>((word0 + (word3 ? 40u : 328u)), 0u))) goto done3;
    value8 = value3 ? (value2 + 40u) : (value2 + 328u);
    value6 = load<U32>(value8, 8);
repeat33:;
    word0 = load<U32>((value6 + (value5 << 2)), 0u);
    value2 = load<U32>(word0, 0);
    word0 = value2;
    word1 = load<U32>(arg1, 12);
    word1 = load<U32>(word1, 0);
    if (word0 == load<U32>(word1, 12)) goto done34;
    value6 = load<U32>(value2, 64);
    word0 = value6;
    if (!(U32(load<U8>(word0, 14)) & 2u)) goto done34;
    value3 = load<U32>(value2, 84);
    word0 = resolveparent(value3);
    word1 = load<U32>(arg1, 16);
    if (word0 != load<U32>(word1, 0)) goto done34;
    word1 = load<U32>(arg1, 0);
    value2 = load<U32>(word1, 0);
    store<U64>(frame, 200, load<U64>(value2, 16));
    store<U64>(frame, 192, load<U64>(value2, 8));
    store<U64>(frame, 184, load<U64>(value2, 0));
    if (!load<U8>(value3, 352)) {
        mathusers452(value3);
    }
    value36 = load<F64>(value3, 360);
    value38 = load<F64>(value3, 368);
    store<U8>(value2, 48, 1u);
    value27 = load<F32>(value2, 20);
    value28 = value27 * 0.0f;
    value23 = load<F32>(value2, 4);
    value24 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value28 + ((value23 * 0.0f) + value24)));
    value29 = load<F32>(value2, 16);
    value30 = value29 * 0.0f;
    value25 = load<F32>(value2, 0);
    value26 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value30 + ((value25 * 0.0f) + value26)));
    real1 = value27;
    value27 = F32(value36);
    value31 = F32(value38);
    store<F32>(value2, 20, (real1 + ((value23 * value27) + (value24 * value31))));
    store<F32>(value2, 16, (value29 + ((value25 * value27) + (value26 * value31))));
    store<F32>(value2, 4, (value28 + (value23 + (value24 * 0.0f))));
    store<F32>(value2, 0, (value30 + (value25 + (value26 * 0.0f))));
    word1 = load<U32>(arg1, 0);
    word1 = load<U32>(word1, 0);
    word2 = load<U32>(arg1, 4);
    drawhealthbar(value6, word1, load<F64>(word2, 0));
    store<U64>(value2, 16, load<U64>(frame, 200));
    store<U64>(value2, 8, load<U64>(frame, 192));
    store<U64>(value2, 0, load<U64>(frame, 184));
    store<U8>(value2, 48, 1u);
done34:;
    value2 = load<U32>(value8, 0);
    do {
        ++value5;
        word0 = value5;
        if (word0 >= value2) goto done3;
        value6 = load<U32>(value8, 8);
        word0 = load<U32>((value6 + (value5 << 2)), 0u);
        value3 = load<U32>(word0, 0);
        store<U32>(frame, 184, 65u);
        value3 = U32(load<U8>(value3, 57));
        store<U8>(frame, 147, 0u);
        store<U16>(frame, 145, 0u);
        store<U8>(frame, 144, (value3 & 65u));
    } while ((comparebytes((frame + 144u), (frame + 184u), 4u)));
    goto repeat33;
done4:;
    value2 = load<U32>(5213076u, 0);
    value5 = load<U32>(5213068u, 0);
    value6 = value2 + (value5 * 20u);
    value3 = 0u;
    word0 = value2;
    word1 = value6;
    if (value5 >= 2u) {
        do {
            ++value3;
            value2 = U32(value5 > 3u);
            value5 = value5 >> 1;
        } while (value2);
        word2 = value3 << 1;
        goto done37;
    }
    word2 = 0u;
done37:;
    recordwriters1555(word0, word1, word2);
    value2 = load<U32>(5213068u, 0);
    if (!value2) goto branch39;
    value15 = load<U32>(5213076u, 0);
    value12 = value15 + (value2 * 20u);
    value36 = F64(value23);
    value40 = value36 / 500.0;
    value41 = value36 * -0.013388613078852581;
    value43 = load<U64>(4429104u, 0);
    value44 = load<U64>(4429096u, 0);
repeat40:;
    value13 = load<U32>(value15, 0);
    value8 = load<U32>(value15, 8);
    value6 = load<U32>(value8, 32);
    word0 = value6;
    if (!word0) {
        value6 = newblock(32u);
        store<U64>(value6, 0, 0ull);
        value36 = clockms();
        store<U64>(value6, 16, 4575657221408423937ull);
        store<F64>(value6, 8, value36);
        store<F64>(value6, 24, clockms());
        value2 = load<U32>(value8, 32);
        store<U32>(value8, 32, value6);
        if (value2) {
            freeblock(value2);
            value6 = load<U32>(value8, 32);
        }
        word0 = load<U32>(value8, 0);
        if (U32(load<U8>(word0, 56)) & 1u) {
            if (!(U32(load<U8>(6245124u, 0)) & 1u)) {
                browserhooks588();
                store<U8>(6245124u, 0, 1u);
            }
            if (U32(load<U8>(6245088u, 0)) < 2u) goto done43;
            value14 = value8 + 13u;
            value5 = 0u;
            do {
                if (!load<U8>(value13, 352)) {
                    mathusers452(value13);
                }
                value2 = load<U8>(value8, 15);
                word0 = value2;
                if (word0 == 255u) goto done2;
                value36 = load<F64>(value13, 360);
                value38 = load<F64>(value13, 368);
                store<U32>(frame, 120, (frame + 176u));
                store<U64>(frame, 144, value44);
                word0 = frame + 96u;
                word1 = frame + 120u;
                word2 = value14;
                word3 = load<U32>(((frame + 144u) + (value2 << 2)), 0u);
                reinterpret_cast<void(*)(U32, U32, U32)>(word3)(word0, word1, word2);
                value23 = F32(value38);
                value24 = F32(value36);
                word0 = 5221884u;
                word1 = 2147483647u;
                word2 = 0u;
                word3 = 2147483647u;
                word4 = 0u;
                if (load<U8>(5221888u, 0)) {
                    word5 = load<U32>(5221884u, 0);
                    goto done48;
                }
                if (!load<U8>(5221881u, 0)) {
                    value2 = newblock(16u);
                    store<U32>(frame, 144, value2);
                    store<U64>(frame, 148, 9223372105574252556ull);
                    store<U32>(value2, 8, load<U32>(384583u, 0));
                    store<U64>(value2, 0, load<U64>(384575u, 0));
                    store<U8>(value2, 12, 0u);
                    actions611((frame + 144u));
                    textview{frame, 144}.release();
                    owners626();
                    store<U8>(5221881u, 0, 1u);
                }
                value2 = browserhooks586();
                store<U8>(5221888u, 0, 1u);
                value2 = urem(value2, 2147483647u);
                word5 = value2 ? value2 : 1u;
            done48:;
                value2 = word5;
                value2 = udiv(value2, 44488u);
                value3 = (word5 + (value2 * 4294922808u)) * 48271u;
                value2 = value2 * 3399u;
                value2 = U32(U32(value3 < value2) ? word3 : word4) + (value3 - value2);
                value3 = udiv(value2, 44488u);
                value9 = ((value3 * 4294922808u) + value2) * 48271u;
                value3 = value3 * 3399u;
                value3 = U32(U32(value9 < value3) ? word1 : word2) + (value9 - value3);
                store<U32>(word0, 0, value3);
                value25 = (((F32((value2 - 1u))) * 4.656613e-10f) + 0.0f) * 400.0f;
                value26 = (((F32((value3 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f;
                value27 = value25 * sinef(value26);
                value25 = value25 * cosinef(value26);
                value2 = load<U32>(5213100u, 0);
                word0 = value2;
                value9 = load<U32>(5213096u, 0);
                value11 = value9 + 1u;
                word1 = value11;
                if (word0 >= word1) {
                    value7 = load<U32>(5213104u, 0);
                    goto done52;
                }
                value3 = value2 ? (value2 << 1) : 1u;
                do {
                    value2 = value3;
                    value3 = value2 << 1;
                } while (value2 < value11);
                value3 = load<U32>(5213104u, 0);
                value7 = allocblock((value2 * 36u));
                copydest = copymemory(value7, value3, (value9 * 36u));
                freeblock(value3);
                store<U32>(5213104u, 0, copydest);
                store<U32>(5213100u, 0, value2);
                value3 = load<U32>(5221884u, 0);
            done52:;
                value2 = value7 + (value9 * 36u);
                store<U64>(value2, 24, 0ull);
                store<U64>(value2, 16, 0ull);
                store<U64>(value2, 8, 0ull);
                store<U32>(value2, 32, 0u);
                store<U32>(value2, 24, 1065353216u);
                value9 = udiv(value3, 44488u);
                value3 = (value3 + (value9 * 4294922808u)) * 48271u;
                value9 = value9 * 3399u;
                value3 = U32(U32(value3 < value9) ? 2147483647u : 0u) + (value3 - value9);
                value9 = udiv(value3, 44488u);
                value7 = ((value9 * 4294922808u) + value3) * 48271u;
                value9 = value9 * 3399u;
                value9 = U32(U32(value7 < value9) ? 2147483647u : 0u) + (value7 - value9);
                value7 = udiv(value9, 44488u);
                value10 = ((value7 * 4294922808u) + value9) * 48271u;
                value7 = value7 * 3399u;
                value7 = U32(U32(value10 < value7) ? 2147483647u : 0u) + (value10 - value7);
                store<F32>(value2, 20, ((((F32((value7 - 1u))) * 4.656613e-10f) * 500.0f) + 500.0f));
                value10 = udiv(value7, 44488u);
                value7 = (value7 + (value10 * 4294922808u)) * 48271u;
                value10 = value10 * 3399u;
                value7 = U32(U32(value7 < value10) ? 2147483647u : 0u) + (value7 - value10);
                value10 = udiv(value7, 44488u);
                value17 = ((value10 * 4294922808u) + value7) * 48271u;
                value10 = value10 * 3399u;
                value10 = U32(U32(value17 < value10) ? 2147483647u : 0u) + (value17 - value10);
                store<U32>(5221884u, 0, value10);
                real1 = (((F32((value10 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f;
                store<F32>(value2, 32, real1);
                store<U32>(5213096u, 0, value11);
                real1 = value27 + (((((F32((value9 - 1u))) * 4.656613e-10f) * 700.0f) + -500.0f) * 0.0f);
                store<F32>(value2, 16, real1);
                real1 = value25 + (((((F32((value3 - 1u))) * 4.656613e-10f) * 1000.0f) + -500.0f) * 0.0f);
                store<F32>(value2, 12, real1);
                store<F32>(value2, 4, (value23 + 0.0f));
                store<F32>(value2, 0, (value24 + 0.0f));
                store<U16>(value2, 8, U32(load<U16>(frame, 96)));
                store<U8>(value2, 10, U32(load<U8>(frame, 98)));
                value23 = (((F32((value7 - 1u))) * 4.656613e-10f) * 3.0f) + 2.0f;
                store<F32>(value2, 28, (value23 + value23));
                ++value5;
                word0 = value5;
            } while (word0 != 10u);
            goto done43;
        }
        word3 = U32(load<U8>(value8, 12)) & 1u;
        store<F32>(value6, 0, (word3 ? 0.0f : 1.0f));
    done43:;
        store<F32>(value6, 4, owners425(-0.10000000149011612f, 0.10000000149011612f));
        store<U32>(value6, 16, load<U32>(value8, 16));
    }
    value9 = load<U32>(frame, 172);
    store<U64>(frame, 152, load<U64>(value9, 8));
    store<U64>(frame, 160, load<U64>(value9, 16));
    store<U64>(frame, 144, load<U64>(value9, 0));
    value38 = load<F64>(value9, 168);
    word2 = U32(load<U8>(value8, 12)) & 1u;
    value39 = word2 ? 0.0 : 1.0;
    value37 = F64(load<F32>(value6, 0));
    value36 = expmone(value41);
    minimum2 = __builtin_wasm_min_f64((-value36), 1.0);
    value42 = U32(value36 > 0.0) ? 0.0 : minimum2;
    value36 = ((value39 - value37) * value42) + value37;
    if (!U32(value42 > 0.0)) goto done55;
    if (value36 != value37) goto done55;
    value36 = nextfloat(value37, value39);
done55:;
    value23 = F32(value36);
    store<F32>(value6, 0, value23);
    if (!(!U32(F64(value23) < 0.0001))) goto branch56;
    value2 = load<U32>(value8, 16);
    word0 = value2;
    if (word0 != load<U32>(value6, 16)) {
        store<U32>(value6, 20, 0u);
        store<U32>(value6, 16, value2);
    }
    rootvalue = __builtin_sqrtf(value23);
    if (rootvalue != 1.0f) {
        value36 = value38 * F64(rootvalue);
        minimum3 = __builtin_wasm_min_f64(value36, 1.0);
        value36 = U32(value36 < 0.0) ? 0.0 : minimum3;
        store<F64>(value9, 168, value36);
        setopacity(load<U32>(value9, 228), F32(value36));
    }
    if ((U32(load<U8>(value8, 12)) & 1u)) goto done59;
    if (load<U8>(value8, 15)) goto done59;
    value2 = load<U8>(value8, 14);
    word0 = value2;
    if (!(word0 >= value19)) goto branch60;
repeat61:;
    if (!load<U8>(4648928u, 0)) {
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 64, 0u);
            value2 = browserint(4614215u, 303300u, (frame + 64u));
            store<U8>(4648913u, 0, 1u);
            value5 = value2 != 0u;
            store<U8>(4648912u, 0, value5);
            goto done63;
        }
        value5 = U32(load<U8>(4648912u, 0));
    done63:;
        value36 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
        store<U8>(4648928u, 0, 1u);
        store<F64>(4648920u, 0, value36);
    }
    if (load<U8>(6236056u, 0)) {
        decimal0 = load<F64>(6236048u, 0);
        goto done65;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 48, 0u);
        value2 = browserint(4614215u, 303300u, (frame + 48u));
        store<U8>(4648913u, 0, 1u);
        value5 = value2 != 0u;
        store<U8>(4648912u, 0, value5);
        goto done67;
    }
    value5 = U32(load<U8>(4648912u, 0));
done67:;
    decimal0 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
done65:;
    value36 = decimal0;
    value37 = load<F64>(value6, 24);
    decimal1 = value37;
    if (!U32(value36 < decimal1)) {
        if (!load<U8>(4648928u, 0)) {
            if (!load<U8>(4648913u, 0)) {
                store<U32>(frame, 32, 0u);
                value2 = browserint(4614215u, 303300u, (frame + 32u));
                store<U8>(4648913u, 0, 1u);
                value5 = value2 != 0u;
                store<U8>(4648912u, 0, value5);
                goto done71;
            }
            value5 = U32(load<U8>(4648912u, 0));
        done71:;
            value36 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
            store<U8>(4648928u, 0, 1u);
            store<F64>(4648920u, 0, value36);
        }
        value36 = value37 + 20.0;
        word0 = value6;
        if (load<U8>(6236056u, 0)) {
            decimal1 = load<F64>(6236048u, 0);
            goto done73;
        }
        if (!load<U8>(4648913u, 0)) {
            store<U32>(frame, 16, 0u);
            value2 = browserint(4614215u, 303300u, (frame + 16u));
            store<U8>(4648913u, 0, 1u);
            value5 = value2 != 0u;
            store<U8>(4648912u, 0, value5);
            goto done75;
        }
        value5 = U32(load<U8>(4648912u, 0));
    done75:;
        decimal1 = browserdouble(((value5 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    done73:;
        value37 = decimal1 + -300.0;
        store<F64>(word0, 24, (U32(value36 < value37) ? value37 : value36));
        if (!load<U8>(value13, 352)) {
            mathusers452(value13);
        }
        value5 = (U32(load<U8>(value8, 14)) * 3u) + 4423008u;
        value23 = F32(load<F64>(value13, 368));
        value24 = F32(load<F64>(value13, 360));
        word0 = 5221884u;
        word1 = 2147483647u;
        word2 = 0u;
        word3 = 2147483647u;
        word4 = 0u;
        if (load<U8>(5221888u, 0)) {
            word5 = load<U32>(5221884u, 0);
            goto done78;
        }
        if (!load<U8>(5221881u, 0)) {
            value2 = newblock(16u);
            store<U32>(frame, 120, value2);
            store<U64>(frame, 124, 9223372105574252556ull);
            store<U32>(value2, 8, load<U32>(384583u, 0));
            store<U64>(value2, 0, load<U64>(384575u, 0));
            store<U8>(value2, 12, 0u);
            actions611((frame + 120u));
            textview{frame, 120}.release();
            owners626();
            store<U8>(5221881u, 0, 1u);
        }
        value2 = browserhooks586();
        store<U8>(5221888u, 0, 1u);
        value2 = urem(value2, 2147483647u);
        word5 = value2 ? value2 : 1u;
    done78:;
        value2 = word5;
        value2 = udiv(value2, 44488u);
        value3 = (word5 + (value2 * 4294922808u)) * 48271u;
        value2 = value2 * 3399u;
        value2 = U32(U32(value3 < value2) ? word3 : word4) + (value3 - value2);
        value3 = udiv(value2, 44488u);
        value11 = ((value3 * 4294922808u) + value2) * 48271u;
        value3 = value3 * 3399u;
        value3 = U32(U32(value11 < value3) ? word1 : word2) + (value11 - value3);
        store<U32>(word0, 0, value3);
        value25 = (((F32((value2 - 1u))) * 4.656613e-10f) + 0.0f) * 400.0f;
        value26 = (((F32((value3 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f;
        value27 = value25 * sinef(value26);
        value25 = value25 * cosinef(value26);
        value2 = load<U32>(5213100u, 0);
        word0 = value2;
        value7 = load<U32>(5213096u, 0);
        value14 = value7 + 1u;
        word1 = value14;
        if (word0 >= word1) {
            value11 = load<U32>(5213104u, 0);
            goto done82;
        }
        value3 = value2 ? (value2 << 1) : 1u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value14);
        value3 = load<U32>(5213104u, 0);
        value11 = allocblock((value2 * 36u));
        copydest2 = copymemory(value11, value3, (value7 * 36u));
        freeblock(value3);
        store<U32>(5213104u, 0, copydest2);
        store<U32>(5213100u, 0, value2);
        value3 = load<U32>(5221884u, 0);
    done82:;
        value2 = value11 + (value7 * 36u);
        store<U64>(value2, 24, 0ull);
        store<U64>(value2, 16, 0ull);
        store<U64>(value2, 8, 0ull);
        store<U32>(value2, 32, 0u);
        store<U32>(value2, 24, 1065353216u);
        value11 = udiv(value3, 44488u);
        value3 = (value3 + (value11 * 4294922808u)) * 48271u;
        value11 = value11 * 3399u;
        value3 = U32(U32(value3 < value11) ? 2147483647u : 0u) + (value3 - value11);
        value11 = udiv(value3, 44488u);
        value7 = ((value11 * 4294922808u) + value3) * 48271u;
        value11 = value11 * 3399u;
        value11 = U32(U32(value7 < value11) ? 2147483647u : 0u) + (value7 - value11);
        value7 = udiv(value11, 44488u);
        value10 = ((value7 * 4294922808u) + value11) * 48271u;
        value7 = value7 * 3399u;
        value7 = U32(U32(value10 < value7) ? 2147483647u : 0u) + (value10 - value7);
        store<F32>(value2, 20, ((((F32((value7 - 1u))) * 4.656613e-10f) * 500.0f) + 500.0f));
        value10 = udiv(value7, 44488u);
        value7 = (value7 + (value10 * 4294922808u)) * 48271u;
        value10 = value10 * 3399u;
        value7 = U32(U32(value7 < value10) ? 2147483647u : 0u) + (value7 - value10);
        value26 = (((F32((value7 - 1u))) * 4.656613e-10f) * 3.0f) + 2.0f;
        store<F32>(value2, 28, value26);
        value10 = udiv(value7, 44488u);
        value7 = (value7 + (value10 * 4294922808u)) * 48271u;
        value10 = value10 * 3399u;
        value7 = U32(U32(value7 < value10) ? 2147483647u : 0u) + (value7 - value10);
        store<U32>(5221884u, 0, value7);
        real1 = (((F32((value7 - 1u))) * 4.656613e-10f) * 6.2831854820251465f) + 0.0f;
        store<F32>(value2, 32, real1);
        store<U32>(5213096u, 0, value14);
        real1 = value27 + (((((F32((value11 - 1u))) * 4.656613e-10f) * 700.0f) + -500.0f) * 0.0f);
        store<F32>(value2, 16, real1);
        real1 = value25 + (((((F32((value3 - 1u))) * 4.656613e-10f) * 1000.0f) + -500.0f) * 0.0f);
        store<F32>(value2, 12, real1);
        store<F32>(value2, 4, (value23 + 0.0f));
        store<F32>(value2, 0, (value24 + 0.0f));
        store<U16>(value2, 8, U32(load<U16>(value5, 0)));
        store<U8>(value2, 10, U32(load<U8>(value5, 2)));
        store<F32>(value2, 28, (value26 * 3.0f));
        goto repeat61;
    }
    word0 = load<U8>(value8, 14);
    goto done60;
branch60:;
    word0 = value2;
done60:;
    if (word0 < value20) goto done59;
    if (!load<U8>(5213568u, 0)) {
        indirect410(5213140u, 411336u);
        store<U8>(5213568u, 0, 1u);
    }
    if (!load<U8>(5214000u, 0)) {
        browserhooks403(5213572u, 5213140u, 0.5f, 1u, 1u, 1.0f);
        store<U8>(5214000u, 0, 1u);
    }
    if (!load<U8>(5214432u, 0)) {
        owners563(5214004u, 5213140u, 5213572u);
        store<U8>(5214432u, 0, 1u);
    }
    value11 = load<U32>(frame, 172);
    value36 = load<F64>(value11, 168);
    value37 = value36 * 0.5;
    minimum4 = __builtin_wasm_min_f64(value37, 1.0);
    value37 = U32(value37 < 0.0) ? 0.0 : minimum4;
    store<F64>(value11, 168, value37);
    setopacity(load<U32>(value11, 228), F32(value37));
    value2 = load<U32>(frame, 172);
    store<U64>(frame, 136, load<U64>(value2, 16));
    store<U64>(frame, 128, load<U64>(value2, 8));
    store<U64>(frame, 120, load<U64>(value2, 0));
    if (!load<U8>(value13, 352)) {
        mathusers452(value13);
    }
    value37 = load<F64>(value13, 360);
    value39 = load<F64>(value13, 368);
    store<U8>(value2, 48, 1u);
    value27 = load<F32>(value2, 20);
    value28 = value27 * 0.0f;
    value23 = load<F32>(value2, 4);
    value24 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value28 + ((value23 * 0.0f) + value24)));
    value29 = load<F32>(value2, 16);
    value30 = value29 * 0.0f;
    value25 = load<F32>(value2, 0);
    value26 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value30 + ((value25 * 0.0f) + value26)));
    store<F32>(value2, 0, (value30 + (value25 + (value26 * 0.0f))));
    real1 = value27;
    value27 = F32(value37);
    value30 = F32(value39);
    store<F32>(value2, 20, (real1 + ((value23 * value27) + (value24 * value30))));
    store<F32>(value2, 16, (value29 + ((value25 * value27) + (value26 * value30))));
    store<F32>(value2, 4, (value28 + (value23 + (value24 * 0.0f))));
    value23 = load<F32>(value6, 0);
    value3 = load<U32>(frame, 172);
    store<U8>(value3, 48, 1u);
    value24 = load<F32>(value3, 16);
    value25 = load<F32>(value3, 0);
    value26 = value25 * 0.0f;
    value27 = load<F32>(value3, 8);
    value28 = value27 * 0.0f;
    store<F32>(value3, 16, (value24 + (value26 + value28)));
    value24 = value24 * 0.0f;
    store<F32>(value3, 8, (value24 + (value26 + (value23 * value27))));
    store<F32>(value3, 0, (value24 + ((value25 * value23) + value28)));
    value24 = load<F32>(value3, 20);
    value25 = load<F32>(value3, 4);
    value26 = value25 * 0.0f;
    value27 = load<F32>(value3, 12);
    value28 = value27 * 0.0f;
    store<F32>(value3, 20, (value24 + (value26 + value28)));
    value24 = value24 * 0.0f;
    store<F32>(value3, 12, (value24 + (value26 + (value23 * value27))));
    store<F32>(value3, 4, (value24 + ((value25 * value23) + value28)));
    value3 = load<U32>(frame, 172);
    store<U64>(frame, 104, load<U64>(value3, 8));
    store<U64>(frame, 112, load<U64>(value3, 16));
    store<U64>(frame, 96, load<U64>(value3, 0));
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value3, 20);
    value24 = load<F32>(value3, 4);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value3, 12);
    value27 = value26 * 0.0f;
    store<F32>(value3, 20, (value23 + (value25 + value27)));
    value28 = load<F32>(value3, 16);
    value29 = load<F32>(value3, 0);
    value30 = value29 * 0.0f;
    value31 = load<F32>(value3, 8);
    value32 = value31 * 0.0f;
    store<F32>(value3, 16, (value28 + (value30 + value32)));
    value33 = value23 * 0.0f;
    value23 = F32(((((trigsine(((value37 - value39) * 0.01))) * 0.3) + 1.0) * 2.5));
    store<F32>(value3, 12, (value33 + (value25 + (value26 * value23))));
    value25 = value28 * 0.0f;
    store<F32>(value3, 8, (value25 + (value30 + (value31 * value23))));
    store<F32>(value3, 4, (value33 + ((value24 * value23) + value27)));
    store<F32>(value3, 0, (value25 + ((value29 * value23) + value32)));
    value5 = load<U32>(frame, 172);
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value5, 48, 1u);
    value23 = load<F32>(value5, 20);
    value25 = load<F32>(value5, 4);
    value26 = load<F32>(value5, 12);
    store<F32>(value5, 20, (value23 + ((value25 * 0.0f) + (value26 * 0.0f))));
    value29 = load<F32>(value5, 16);
    value27 = load<F32>(value5, 0);
    value28 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value29 + ((value27 * 0.0f) + (value28 * 0.0f))));
    value30 = value23 * 0.0f;
    value37 = (value37 - value39) * 0.001;
    value23 = F32(trigcosine(value37));
    value24 = F32(trigsine(value37));
    store<F32>(value5, 12, (value30 + ((value26 * value23) - (value25 * value24))));
    value29 = value29 * 0.0f;
    store<F32>(value5, 8, (value29 + ((value28 * value23) - (value27 * value24))));
    store<F32>(value5, 4, (value30 + ((value25 * value23) + (value26 * value24))));
    store<F32>(value5, 0, (value29 + ((value27 * value23) + (value28 * value24))));
    store<U8>(frame, 14, 255u);
    store<U16>(frame, 88, 65535u);
    store<U8>(frame, 90, 255u);
    store<U16>(frame, 12, 65535u);
    setfillcolor(load<U32>(frame, 172), (frame + 12u));
    value5 = load<U32>(frame, 172);
    value7 = owners382(5214004u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5214392u, 0)));
    }
    store<U64>(value3, 0, load<U64>(frame, 96));
    store<U64>(value3, 16, load<U64>(frame, 112));
    store<U64>(value3, 8, load<U64>(frame, 104));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(frame, 172);
    store<U64>(frame, 104, load<U64>(value3, 8));
    store<U64>(frame, 112, load<U64>(value3, 16));
    store<U64>(frame, 96, load<U64>(value3, 0));
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value3, 20);
    value24 = load<F32>(value3, 4);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value3, 12);
    value27 = value26 * 0.0f;
    store<F32>(value3, 20, (value23 + (value25 + value27)));
    value28 = load<F32>(value3, 16);
    value29 = load<F32>(value3, 0);
    value30 = value29 * 0.0f;
    value31 = load<F32>(value3, 8);
    value32 = value31 * 0.0f;
    store<F32>(value3, 16, (value28 + (value30 + value32)));
    value33 = value23 * 0.0f;
    value37 = ((trigsine((((value37 - value39) * 0.0137) + 2.0))) * 0.3) + 1.0;
    value23 = F32((value37 + value37));
    store<F32>(value3, 12, (value33 + (value25 + (value26 * value23))));
    value25 = value28 * 0.0f;
    store<F32>(value3, 8, (value25 + (value30 + (value31 * value23))));
    store<F32>(value3, 4, (value33 + ((value24 * value23) + value27)));
    store<F32>(value3, 0, (value25 + ((value29 * value23) + value32)));
    value5 = load<U32>(frame, 172);
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value5, 48, 1u);
    value23 = load<F32>(value5, 20);
    value25 = load<F32>(value5, 4);
    value26 = load<F32>(value5, 12);
    store<F32>(value5, 20, (value23 + ((value25 * 0.0f) + (value26 * 0.0f))));
    value29 = load<F32>(value5, 16);
    value27 = load<F32>(value5, 0);
    value28 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value29 + ((value27 * 0.0f) + (value28 * 0.0f))));
    value30 = value23 * 0.0f;
    value37 = ((value37 - value39) * 0.001321) + 2.0;
    value23 = F32(trigcosine(value37));
    value24 = F32(trigsine(value37));
    store<F32>(value5, 12, (value30 + ((value26 * value23) - (value25 * value24))));
    value29 = value29 * 0.0f;
    store<F32>(value5, 8, (value29 + ((value28 * value23) - (value27 * value24))));
    store<F32>(value5, 4, (value30 + ((value25 * value23) + (value26 * value24))));
    store<F32>(value5, 0, (value29 + ((value27 * value23) + (value28 * value24))));
    store<U8>(frame, 10, 255u);
    store<U16>(frame, 80, 65535u);
    store<U8>(frame, 82, 255u);
    store<U16>(frame, 8, 65535u);
    setfillcolor(load<U32>(frame, 172), (frame + 8u));
    value5 = load<U32>(frame, 172);
    value7 = owners382(5214004u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5214392u, 0)));
    }
    store<U64>(value3, 0, load<U64>(frame, 96));
    store<U64>(value3, 16, load<U64>(frame, 112));
    store<U64>(value3, 8, load<U64>(frame, 104));
    store<U8>(value3, 48, 1u);
    value3 = load<U32>(frame, 172);
    store<U64>(frame, 104, load<U64>(value3, 8));
    store<U64>(frame, 112, load<U64>(value3, 16));
    store<U64>(frame, 96, load<U64>(value3, 0));
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value3, 48, 1u);
    value23 = load<F32>(value3, 20);
    value24 = load<F32>(value3, 4);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value3, 12);
    value27 = value26 * 0.0f;
    store<F32>(value3, 20, (value23 + (value25 + value27)));
    value28 = load<F32>(value3, 16);
    value29 = load<F32>(value3, 0);
    value30 = value29 * 0.0f;
    value31 = load<F32>(value3, 8);
    value32 = value31 * 0.0f;
    store<F32>(value3, 16, (value28 + (value30 + value32)));
    value33 = value23 * 0.0f;
    value23 = F32(((((trigsine((((value37 - value39) * 0.0232) + 3.0))) * 0.3) + 1.0) * 2.3));
    store<F32>(value3, 12, (value33 + (value25 + (value26 * value23))));
    value25 = value28 * 0.0f;
    store<F32>(value3, 8, (value25 + (value30 + (value31 * value23))));
    store<F32>(value3, 4, (value33 + ((value24 * value23) + value27)));
    store<F32>(value3, 0, (value25 + ((value29 * value23) + value32)));
    value5 = load<U32>(frame, 172);
    value37 = clockms();
    value39 = load<F64>(value6, 8);
    store<U8>(value5, 48, 1u);
    value23 = load<F32>(value5, 20);
    value25 = load<F32>(value5, 4);
    value26 = load<F32>(value5, 12);
    store<F32>(value5, 20, (value23 + ((value25 * 0.0f) + (value26 * 0.0f))));
    value29 = load<F32>(value5, 16);
    value27 = load<F32>(value5, 0);
    value28 = load<F32>(value5, 8);
    store<F32>(value5, 16, (value29 + ((value27 * 0.0f) + (value28 * 0.0f))));
    value30 = value23 * 0.0f;
    value37 = ((value37 - value39) * 0.002212) + 3.0;
    value23 = F32(trigcosine(value37));
    value24 = F32(trigsine(value37));
    store<F32>(value5, 12, (value30 + ((value26 * value23) - (value25 * value24))));
    value29 = value29 * 0.0f;
    store<F32>(value5, 8, (value29 + ((value28 * value23) - (value27 * value24))));
    store<F32>(value5, 4, (value30 + ((value25 * value23) + (value26 * value24))));
    store<F32>(value5, 0, (value29 + ((value27 * value23) + (value28 * value24))));
    store<U8>(frame, 6, 255u);
    store<U16>(frame, 72, 65535u);
    store<U8>(frame, 74, 255u);
    store<U16>(frame, 4, 65535u);
    setfillcolor(load<U32>(frame, 172), (frame + 4u));
    value5 = load<U32>(frame, 172);
    value7 = owners382(5214004u);
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(value5);
        word0 = load<U32>(value5, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(5214392u, 0)));
    }
    store<U64>(value3, 0, load<U64>(frame, 96));
    store<U64>(value3, 16, load<U64>(frame, 112));
    store<U64>(value3, 8, load<U64>(frame, 104));
    store<U8>(value3, 48, 1u);
    store<U64>(value2, 16, load<U64>(frame, 136));
    store<U64>(value2, 8, load<U64>(frame, 128));
    store<U64>(value2, 0, load<U64>(frame, 120));
    store<U8>(value2, 48, 1u);
    minimum5 = __builtin_wasm_min_f64(value36, 1.0);
    value36 = U32(value36 < 0.0) ? 0.0 : minimum5;
    store<F64>(value11, 168, value36);
    setopacity(load<U32>(value11, 228), F32(value36));
done59:;
    value2 = load<U32>(frame, 172);
    if (!load<U8>(value13, 352)) {
        mathusers452(value13);
    }
    value36 = load<F64>(value13, 360);
    value37 = load<F64>(value13, 368);
    store<U8>(value2, 48, 1u);
    value27 = load<F32>(value2, 20);
    value28 = value27 * 0.0f;
    value23 = load<F32>(value2, 4);
    value24 = load<F32>(value2, 12);
    store<F32>(value2, 12, (value28 + ((value23 * 0.0f) + value24)));
    value29 = load<F32>(value2, 16);
    value30 = value29 * 0.0f;
    value25 = load<F32>(value2, 0);
    value26 = load<F32>(value2, 8);
    store<F32>(value2, 8, (value30 + ((value25 * 0.0f) + value26)));
    store<F32>(value2, 0, (value30 + (value25 + (value26 * 0.0f))));
    real1 = value27;
    value27 = F32(value36);
    value30 = F32(value37);
    store<F32>(value2, 20, (real1 + ((value23 * value27) + (value24 * value30))));
    store<F32>(value2, 16, (value29 + ((value25 * value27) + (value26 * value30))));
    store<F32>(value2, 4, (value28 + (value23 + (value24 * 0.0f))));
    value23 = load<F32>(value6, 0);
    value2 = load<U32>(frame, 172);
    store<U8>(value2, 48, 1u);
    value24 = load<F32>(value2, 16);
    value25 = load<F32>(value2, 0);
    value26 = value25 * 0.0f;
    value27 = load<F32>(value2, 8);
    value28 = value27 * 0.0f;
    store<F32>(value2, 16, (value24 + (value26 + value28)));
    value24 = value24 * 0.0f;
    store<F32>(value2, 8, (value24 + (value26 + (value23 * value27))));
    store<F32>(value2, 0, (value24 + ((value25 * value23) + value28)));
    value24 = load<F32>(value2, 20);
    value25 = load<F32>(value2, 4);
    value26 = value25 * 0.0f;
    value27 = load<F32>(value2, 12);
    value28 = value27 * 0.0f;
    store<F32>(value2, 20, (value24 + (value26 + value28)));
    value24 = value24 * 0.0f;
    store<F32>(value2, 12, (value24 + (value26 + (value23 * value27))));
    store<F32>(value2, 4, (value24 + ((value25 * value23) + value28)));
    value2 = load<U32>(frame, 172);
    value36 = clockms();
    value37 = load<F64>(value6, 8);
    store<U8>(value2, 48, 1u);
    value23 = load<F32>(value2, 20);
    value24 = load<F32>(value2, 4);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value2, 12);
    value27 = value26 * 0.0f;
    store<F32>(value2, 20, (value23 + (value25 + value27)));
    value28 = load<F32>(value2, 16);
    value29 = load<F32>(value2, 0);
    value30 = value29 * 0.0f;
    value31 = load<F32>(value2, 8);
    value32 = value31 * 0.0f;
    store<F32>(value2, 16, (value28 + (value30 + value32)));
    value33 = value23 * 0.0f;
    value23 = F32((((trigsine(((value36 - value37) * 0.01))) * 0.03) + 1.0));
    store<F32>(value2, 12, (value33 + (value25 + (value26 * value23))));
    value25 = value28 * 0.0f;
    store<F32>(value2, 8, (value25 + (value30 + (value31 * value23))));
    store<F32>(value2, 4, (value33 + ((value24 * value23) + value27)));
    store<F32>(value2, 0, (value25 + ((value29 * value23) + value32)));
    value23 = load<F32>(value6, 20);
    value2 = load<U32>(frame, 172);
    store<U8>(value2, 48, 1u);
    value29 = load<F32>(value2, 16);
    value25 = load<F32>(value2, 0);
    value26 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value29 + ((value25 * 0.0f) + (value26 * 0.0f))));
    value24 = load<F32>(value2, 20);
    value27 = load<F32>(value2, 4);
    value28 = load<F32>(value2, 12);
    store<F32>(value2, 20, (value24 + ((value27 * 0.0f) + (value28 * 0.0f))));
    value30 = value24 * 0.0f;
    value36 = (F64((F32((trigsine((F64(value23) * 3.141592653589793))))))) * 0.2;
    value23 = F32(trigcosine(value36));
    value24 = F32(trigsine(value36));
    store<F32>(value2, 12, (value30 + ((value28 * value23) - (value27 * value24))));
    value29 = value29 * 0.0f;
    store<F32>(value2, 8, (value29 + ((value26 * value23) - (value25 * value24))));
    store<F32>(value2, 4, (value30 + ((value27 * value23) + (value28 * value24))));
    store<F32>(value2, 0, (value29 + ((value25 * value23) + (value26 * value24))));
    value2 = load<U32>(frame, 172);
    store<U8>(value2, 48, 1u);
    value23 = load<F32>(value2, 16);
    value24 = load<F32>(value2, 0);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value2, 8);
    value27 = value26 * 0.0f;
    store<F32>(value2, 16, (value23 + (value25 + value27)));
    value28 = value23 * 0.0f;
    value23 = F32((value36 + 1.0));
    store<F32>(value2, 8, (value28 + (value25 + (value26 * value23))));
    store<F32>(value2, 0, (value28 + ((value24 * value23) + value27)));
    value24 = load<F32>(value2, 20);
    value25 = load<F32>(value2, 4);
    value26 = value25 * 0.0f;
    value27 = load<F32>(value2, 12);
    value28 = value27 * 0.0f;
    store<F32>(value2, 20, (value24 + (value26 + value28)));
    value24 = value24 * 0.0f;
    store<F32>(value2, 12, (value24 + (value26 + (value27 * value23))));
    store<F32>(value2, 4, (value24 + ((value25 * value23) + value28)));
    real1 = F32((value40 + F64(load<F32>(value6, 20))));
    store<F32>(value6, 20, __builtin_wasm_min_f32(real1, 1.0f));
    value2 = load<U32>(frame, 172);
    store<U8>(value2, 48, 1u);
    value23 = load<F32>(value2, 16);
    value24 = load<F32>(value2, 0);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value2, 8);
    value27 = value26 * 0.0f;
    store<F32>(value2, 16, (value23 + (value25 + value27)));
    value23 = value23 * 0.0f;
    store<F32>(value2, 8, (value23 + (value25 + (value26 * 0.7142857313156128f))));
    store<F32>(value2, 0, (value23 + ((value24 * 0.7142857313156128f) + value27)));
    value23 = load<F32>(value2, 20);
    value24 = load<F32>(value2, 4);
    value25 = value24 * 0.0f;
    value26 = load<F32>(value2, 12);
    value27 = value26 * 0.0f;
    store<F32>(value2, 20, (value23 + (value25 + value27)));
    value23 = value23 * 0.0f;
    store<F32>(value2, 12, (value23 + (value25 + (value26 * 0.7142857313156128f))));
    store<F32>(value2, 4, (value23 + ((value24 * 0.7142857313156128f) + value27)));
    value23 = load<F32>(value6, 4);
    value24 = load<F32>(value6, 0);
    value2 = load<U32>(frame, 172);
    store<U8>(value2, 48, 1u);
    value29 = load<F32>(value2, 16);
    value25 = load<F32>(value2, 0);
    value26 = load<F32>(value2, 8);
    store<F32>(value2, 16, (value29 + ((value25 * 0.0f) + (value26 * 0.0f))));
    value30 = load<F32>(value2, 20);
    value27 = load<F32>(value2, 4);
    value28 = load<F32>(value2, 12);
    store<F32>(value2, 20, (value30 + ((value27 * 0.0f) + (value28 * 0.0f))));
    value30 = value30 * 0.0f;
    value36 = (F64(value24) * 12.566370614359172) + F64(value23);
    value23 = F32(trigcosine(value36));
    value24 = F32(trigsine(value36));
    store<F32>(value2, 12, (value30 + ((value28 * value23) - (value27 * value24))));
    value29 = value29 * 0.0f;
    store<F32>(value2, 8, (value29 + ((value26 * value23) - (value25 * value24))));
    store<F32>(value2, 4, (value30 + ((value27 * value23) + (value28 * value24))));
    store<F32>(value2, 0, (value29 + ((value25 * value23) + (value26 * value24))));
    store<U32>(frame, 120, load<U32>(value8, 16));
    value2 = frame + 172u;
    store<U32>(frame, 128, value2);
    store<U32>(frame, 124, value2);
    value2 = load<U8>(value8, 15);
    word0 = value2;
    if (word0 == 255u) goto done2;
    store<U32>(frame, 176, (frame + 120u));
    store<U64>(frame, 96, value43);
    word0 = frame + 176u;
    word1 = value8 + 13u;
    word2 = load<U32>(((frame + 96u) + (value2 << 2)), 0u);
    reinterpret_cast<void(*)(U32, U32)>(word2)(word0, word1);
branch56:;
    minimum6 = __builtin_wasm_min_f64(value38, 1.0);
    value36 = U32(value38 < 0.0) ? 0.0 : minimum6;
    store<F64>(value9, 168, value36);
    setopacity(load<U32>(value9, 228), F32(value36));
    store<U64>(value9, 16, load<U64>(frame, 160));
    store<U64>(value9, 8, load<U64>(frame, 152));
    store<U64>(value9, 0, load<U64>(frame, 144));
    store<U8>(value9, 48, 1u);
    value15 = value15 + 20u;
    if (value15 != value12) goto repeat40;
branch39:;
    store<U32>(5213068u, 0, 0u);
done3:;
    word0 = load<U32>(arg1, 0);
    value5 = load<U32>(word0, 0);
    word0 = load<U32>(arg1, 4);
    value38 = load<F64>(word0, 0);
    value36 = clockms();
    value8 = value16 + (arg2 * 12u);
    value3 = load<U32>(value8, 184);
    arg1 = load<U32>(value8, 176);
    arg2 = value3 + (arg1 * 48u);
    value2 = value3;
    if (!arg1) goto done94;
    do {
        decimal0 = F64(load<F32>(value2, 32));
        if (decimal0 <= (value36 - load<F64>(value2, 40))) goto done94;
        value2 = value2 + 48u;
        word0 = value2;
    } while (word0 != arg2);
    value6 = arg2;
    goto done93;
done94:;
    if (arg2 == value2) {
        value6 = value2;
        goto done93;
    }
    arg1 = value2 + 48u;
    word1 = arg1;
    if (arg2 == word1) {
        value6 = value2;
        goto done93;
    }
    value6 = value2;
    do {
        decimal0 = F64(load<F32>(value2, 80));
        if (!U32(decimal0 <= (value36 - load<F64>(value2, 88)))) {
            store<U64>(value6, 0, load<U64>(arg1, 0));
            store<U64>(value6, 40, load<U64>(arg1, 40));
            store<U64>(value6, 32, load<U64>(arg1, 32));
            store<U64>(value6, 24, load<U64>(arg1, 24));
            store<U64>(value6, 16, load<U64>(arg1, 16));
            store<U64>(value6, 8, load<U64>(arg1, 8));
            value6 = value6 + 48u;
        }
        value2 = arg1;
        arg1 = value2 + 48u;
        word0 = arg1;
    } while (word0 != arg2);
    value3 = load<U32>(value8, 184);
done93:;
    arg1 = sdiv<S32>((value6 - value3), 48u);
    store<U32>(value8, 176, arg1);
    if (value3 != value6) {
        arg1 = value3 + (arg1 * 48u);
        value31 = F32(value38);
        value40 = F64(value31) / 1000.0;
        value24 = 0.0f;
        value25 = 0.0f;
        do {
            value38 = load<F64>(value5, 168);
            store<U64>(frame, 200, load<U64>(value5, 16));
            store<U64>(frame, 192, load<U64>(value5, 8));
            store<U64>(frame, 184, load<U64>(value5, 0));
            value23 = load<F32>(value3, 20);
            if (value23 < 1.0f) {
                value37 = F64(value23);
                if (value23 != value24) {
                    value25 = F32(powerof(value37, value40));
                    value24 = value23;
                }
                value23 = load<F32>(value3, 12);
                store<F32>(value3, 12, (value25 * value23));
                value26 = load<F32>(value3, 16);
                store<F32>(value3, 16, (value25 * value26));
                value37 = (F64(value25) + -1.0) / (value37 + -1.0);
                value23 = load<F32>(value3, 4) + (F32((value37 * F64(value23))));
                store<F32>(value3, 4, value23);
                value26 = load<F32>(value3, 8) + (F32((value37 * F64(value26))));
                store<F32>(value3, 8, value26);
                goto done102;
            }
            real1 = (load<F32>(value3, 12) * value31) / 1000.0f;
            value23 = real1 + load<F32>(value3, 4);
            store<F32>(value3, 4, value23);
            real1 = (load<F32>(value3, 16) * value31) / 1000.0f;
            value26 = real1 + load<F32>(value3, 8);
            store<F32>(value3, 8, value26);
        done102:;
            decimal2 = value36 - load<F64>(value3, 40);
            value27 = F32((1.0 - (decimal2 / F64(load<F32>(value3, 32)))));
            minimum7 = __builtin_wasm_min_f32(value27, 1.0f);
            value27 = U32(value27 < 0.0f) ? 0.0f : minimum7;
            if (value27 != 1.0f) {
                value37 = value38 * F64(value27);
                minimum8 = __builtin_wasm_min_f64(value37, 1.0);
                value37 = U32(value37 < 0.0) ? 0.0 : minimum8;
                store<F64>(value5, 168, value37);
                setopacity(load<U32>(value5, 228), F32(value37));
                value26 = load<F32>(value3, 8);
                value23 = load<F32>(value3, 4);
            }
            value34 = load<F32>(value5, 20);
            value27 = load<F32>(value5, 4);
            value28 = load<F32>(value5, 12);
            value29 = value34 + ((value27 * value23) + (value26 * value28));
            store<F32>(value5, 20, value29);
            value35 = load<F32>(value5, 16);
            value30 = load<F32>(value5, 0);
            value32 = load<F32>(value5, 8);
            value33 = value35 + ((value30 * value23) + (value26 * value32));
            store<F32>(value5, 16, value33);
            value34 = value34 * 0.0f;
            value23 = value34 + (value28 + (value27 * 0.0f));
            store<F32>(value5, 12, value23);
            value35 = value35 * 0.0f;
            value26 = value35 + (value32 + (value30 * 0.0f));
            store<F32>(value5, 8, value26);
            value27 = value34 + (value27 + (value28 * 0.0f));
            store<F32>(value5, 4, value27);
            value28 = value35 + (value30 + (value32 * 0.0f));
            store<F32>(value5, 0, value28);
            value30 = load<F32>(value3, 28);
            store<U8>(value5, 48, 1u);
            store<F32>(value5, 20, (value29 + ((value27 * 0.0f) + (value23 * 0.0f))));
            store<F32>(value5, 16, (value33 + ((value28 * 0.0f) + (value26 * 0.0f))));
            value37 = F64(value30);
            value41 = trigsine(value37);
            value32 = value29 * 0.0f;
            value29 = F32(trigcosine(value37));
            value30 = F32(value41);
            store<F32>(value5, 12, (value32 + ((value23 * value29) - (value27 * value30))));
            value33 = value33 * 0.0f;
            store<F32>(value5, 8, (value33 + ((value26 * value29) - (value28 * value30))));
            store<F32>(value5, 4, (value32 + ((value27 * value29) + (value23 * value30))));
            store<F32>(value5, 0, (value33 + ((value28 * value29) + (value26 * value30))));
            store<U8>(frame, 2, U32(load<U8>(value3, 2)));
            store<U16>(frame, 0, U32(load<U16>(value3, 0)));
            setfillcolor(value5, frame);
            if (load<U8>(value3, 3)) {
                beginpath(load<U32>(value5, 228));
                value23 = load<F32>(value3, 24);
                applytransform(value5);
                arcpath(load<U32>(value5, 228), 0.0f, 0.0f, (value23 * 0.5f), 0.0f, 6.2831854820251465f, 0u);
                fillpath(load<U32>(value5, 228));
                goto done106;
            }
            value23 = load<F32>(value3, 24);
            applytransform(value5);
            value26 = value23 * -0.5f;
            fillrect(load<U32>(value5, 228), value26, value26, value23, value23);
        done106:;
            store<U64>(value5, 0, load<U64>(frame, 184));
            store<U64>(value5, 16, load<U64>(frame, 200));
            store<U64>(value5, 8, load<U64>(frame, 192));
            store<U8>(value5, 48, 1u);
            minimum9 = __builtin_wasm_min_f64(value38, 1.0);
            value38 = U32(value38 < 0.0) ? 0.0 : minimum9;
            store<F64>(value5, 168, value38);
            setopacity(load<U32>(value5, 228), F32(value38));
            value3 = value3 + 48u;
            word0 = value3;
        } while (word0 != arg1);
    }
    clientmem::popframe(frame, 208);
    return;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2520
void worldlayers2520(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0, word1;
    F64 value7 = 0, value8 = 0, value9 = 0, decimal0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, real0;
    arg1 = clientmem::pushframe(32);
    if (!arg4) {
        value7 = 51.0;
        value8 = 51.0;
        decimal0 = 51.0;
        goto done2;
    }
    composeflash((arg1 + 24u), load<U32>(arg4, 80));
    arg3 = (1.0f - (F32((F64(U32(load<U8>(arg1, 27))) / 255.0)))) * 0.20000000298023224f;
    value10 = (arg3 + (F32((F64(U32(load<U8>(arg1, 26))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done4;
    }
    word0 = 0u;
done4:;
    value4 = word0;
    value10 = (arg3 + (F32((F64(U32(load<U8>(arg1, 25))) / 255.0)))) * 255.0f;
    if (U32(value10 < 4294967296.0f) & U32(value10 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value10);
        goto done6;
    }
    word0 = 0u;
done6:;
    value5 = word0;
    arg3 = (arg3 + (F32((F64(U32(load<U8>(arg1, 24))) / 255.0)))) * 255.0f;
    if (U32(arg3 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value6 = word0;
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done10;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done10:;
    arg3 = real0;
    store<U8>(arg2, 48, 1u);
    value10 = load<F32>(arg2, 16);
    value11 = load<F32>(arg2, 0);
    value12 = value11 * 0.0f;
    value13 = load<F32>(arg2, 8);
    value14 = value13 * 0.0f;
    store<F32>(arg2, 16, (value10 + (value12 + value14)));
    value10 = value10 * 0.0f;
    arg3 = arg3 / 9.0f;
    store<F32>(arg2, 8, (value10 + (value12 + (value13 * arg3))));
    store<F32>(arg2, 0, (value10 + ((value11 * arg3) + value14)));
    value10 = load<F32>(arg2, 20);
    value11 = load<F32>(arg2, 4);
    value12 = value11 * 0.0f;
    value13 = load<F32>(arg2, 12);
    value14 = value13 * 0.0f;
    store<F32>(arg2, 20, (value10 + (value12 + value14)));
    value10 = value10 * 0.0f;
    store<F32>(arg2, 12, (value10 + (value12 + (arg3 * value13))));
    store<F32>(arg2, 4, (value10 + ((value11 * arg3) + value14)));
    value8 = F64(value4);
    value7 = F64(value5);
    decimal0 = F64(value6);
done2:;
    value9 = decimal0;
    if (!(U32(load<U8>(6305460u, 0)) & 1u)) {
        arg4 = clientmem::pushframe(16);
        store<U32>(6305432u, 0, 4294967295u);
        store<U32>(6305408u, 0, 6305344u);
        store<U32>(6305332u, 0, 6305300u);
        store<U32>(6305288u, 0, 6305032u);
        store<U64>(6305424u, 0, 4ull);
        store<U64>(6305412u, 0, 137438953472ull);
        store<U64>(6305336u, 0, 274877906944ull);
        store<U64>(6305292u, 0, 274877906944ull);
        store<U8>(6305438u, 0, 0u);
        store<U16>(6305420u, 0, 0u);
        store<U16>(6305436u, 0, 0u);
        store<U8>(6305456u, 0, 0u);
        store<U8>(6305452u, 0, 0u);
        store<U8>(6305448u, 0, 0u);
        store<U8>(6305440u, 0, 0u);
        store<U32>(6305432u, 0, 0u);
        store<U64>(arg4, 0, 1092616192ull);
        browserhooks395(6305288u, arg4);
        store<U8>(arg4, 15, 0u);
        browserhooks380(6305332u, (arg4 + 15u));
        if (((U32(load<U8>(6305436u, 0)) - 1u) & 255u) <= 1u) {
            store<U8>(6305436u, 0, 0u);
        }
        store<U32>(6305424u, 0, 4u);
        if (load<U8>(6305448u, 0)) {
            value4 = load<U32>(6305440u, 0);
            if (!value4) goto done15;
            value5 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value5 - 1u));
            if (value5 != 1u) goto done15;
            indirect371((value4 + 4u));
            freeblock(value4);
        done15:;
            store<U8>(6305448u, 0, 0u);
        }
        if (load<U8>(6305456u, 0)) {
            value4 = load<U32>(6305452u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6305452u, 0, 4294967295u);
            }
            store<U8>(6305456u, 0, 0u);
        }
        store<U64>(arg4, 0, 13852265456261705056ull);
        recordwriters387(6305032u);
        browserhooks395(6305288u, arg4);
        store<U8>(arg4, 15, 1u);
        browserhooks380(6305332u, (arg4 + 15u));
        store<U32>(6305428u, 0, (load<U32>(6305428u, 0) | 1u));
        if (load<U8>(6305448u, 0)) {
            value4 = load<U32>(6305440u, 0);
            if (!value4) goto done19;
            value5 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value5 - 1u));
            if (value5 != 1u) goto done19;
            indirect371((value4 + 4u));
            freeblock(value4);
        done19:;
            store<U8>(6305448u, 0, 0u);
        }
        if (load<U8>(6305456u, 0)) {
            value4 = load<U32>(6305452u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6305452u, 0, 4294967295u);
            }
            store<U8>(6305456u, 0, 0u);
        }
        store<U64>(arg4, 0, 4628893427996863840ull);
        recordwriters387(6305032u);
        browserhooks395(6305288u, arg4);
        store<U8>(arg4, 15, 1u);
        browserhooks380(6305332u, (arg4 + 15u));
        store<U32>(6305428u, 0, (load<U32>(6305428u, 0) | 1u));
        if (load<U8>(6305448u, 0)) {
            value4 = load<U32>(6305440u, 0);
            if (!value4) goto done23;
            value5 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value5 - 1u));
            if (value5 != 1u) goto done23;
            indirect371((value4 + 4u));
            freeblock(value4);
        done23:;
            store<U8>(6305448u, 0, 0u);
        }
        if (load<U8>(6305456u, 0)) {
            value4 = load<U32>(6305452u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6305452u, 0, 4294967295u);
            }
            store<U8>(6305456u, 0, 0u);
        }
        value4 = load<U32>(6305336u, 0);
        if (!value4) goto done26;
        word0 = (value4 + load<U32>(6305332u, 0)) - 1u;
        if (U32(load<U8>(word0, 0)) == 5u) goto done26;
        recordwriters387(6305032u);
        store<U8>(arg4, 0, 5u);
        browserhooks380(6305332u, arg4);
    done26:;
        if (load<U8>(6305448u, 0)) {
            value4 = load<U32>(6305440u, 0);
            if (!value4) goto done28;
            value5 = load<U32>(value4, 0);
            store<U32>(value4, 0, (value5 - 1u));
            if (value5 != 1u) goto done28;
            indirect371((value4 + 4u));
            freeblock(value4);
        done28:;
            store<U8>(6305448u, 0, 0u);
        }
        if (load<U8>(6305456u, 0)) {
            value4 = load<U32>(6305452u, 0);
            if (value4 != 4294967295u) {
                releasepathid(value4);
                store<U32>(6305452u, 0, 4294967295u);
            }
            store<U8>(6305456u, 0, 0u);
        }
        clientmem::popframe(arg4, 16);
        store<U8>(6305460u, 0, 1u);
    }
    word0 = arg1;
    value8 = (__builtin_sqrt((value8 / 255.0))) * 0.8999999985098839;
    value8 = values379(((value8 * value8) * 255.0));
    if (U32(value8 < 4294967296.0) & U32(value8 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value8);
        goto done31;
    }
    word1 = 0u;
done31:;
    arg4 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value7 = (__builtin_sqrt((value7 / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done33;
    }
    word1 = 0u;
done33:;
    store<U8>(word0, 17, word1);
    word0 = arg1;
    value7 = (__builtin_sqrt((value9 / 255.0))) * 0.8999999985098839;
    value7 = values379(((value7 * value7) * 255.0));
    if (U32(value7 < 4294967296.0) & U32(value7 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value7);
        goto done35;
    }
    word1 = 0u;
done35:;
    store<U8>(word0, 16, word1);
    store<U8>(arg1, 18, arg4);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 12u));
    arg4 = owners382(6305032u);
    if (load<U32>(arg4, 0) != 4294967295u) {
        applytransform(arg2);
        word0 = load<U32>(arg2, 228);
        word1 = load<U32>(arg4, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(6305420u, 0)));
    }
    clientmem::popframe(arg1, 32);
}

// 原函式 2521
void worldlayers2521(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, real0;
    U32 value10 = 0, value11 = 0, value12 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    if (!arg4) {
        value11 = 51u;
        value12 = 51u;
        value10 = 51u;
        goto done2;
    }
    composeflash((arg1 + 24u), load<U32>(arg4, 80));
    arg3 = (1.0f - (F32((F64(U32(load<U8>(arg1, 27))) / 255.0)))) * 0.20000000298023224f;
    value5 = (arg3 + (F32((F64(U32(load<U8>(arg1, 26))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done4;
    }
    word0 = 0u;
done4:;
    value10 = word0;
    value5 = (arg3 + (F32((F64(U32(load<U8>(arg1, 25))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done6;
    }
    word0 = 0u;
done6:;
    value12 = word0;
    arg3 = (arg3 + (F32((F64(U32(load<U8>(arg1, 24))) / 255.0)))) * 255.0f;
    if (U32(arg3 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word0 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done8;
    }
    word0 = 0u;
done8:;
    value11 = word0;
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done10;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done10:;
    arg3 = real0;
    store<U8>(arg2, 48, 1u);
    value5 = load<F32>(arg2, 16);
    value6 = load<F32>(arg2, 0);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg2, 8);
    value9 = value8 * 0.0f;
    store<F32>(arg2, 16, (value5 + (value7 + value9)));
    value5 = value5 * 0.0f;
    arg3 = arg3 * 0.25f;
    store<F32>(arg2, 8, (value5 + (value7 + (value8 * arg3))));
    store<F32>(arg2, 0, (value5 + ((value6 * arg3) + value9)));
    value5 = load<F32>(arg2, 20);
    value6 = load<F32>(arg2, 4);
    value7 = value6 * 0.0f;
    value8 = load<F32>(arg2, 12);
    value9 = value8 * 0.0f;
    store<F32>(arg2, 20, (value5 + (value7 + value9)));
    value5 = value5 * 0.0f;
    store<F32>(arg2, 12, (value5 + (value7 + (arg3 * value8))));
    store<F32>(arg2, 4, (value5 + ((value6 * arg3) + value9)));
done2:;
    if (U32(load<U8>(arg2, 56)) != 1u) {
        store<U8>(arg2, 56, 1u);
        setlinejoin(load<U32>(arg2, 228), 1u);
    }
    store<U32>(arg2, 60, 1082130432u);
    setlinewidth(load<U32>(arg2, 228), 4.0f);
    store<U8>(arg1, 6, value10);
    store<U8>(arg1, 18, value10);
    store<U8>(arg1, 16, value11);
    store<U8>(arg1, 17, value12);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 4u));
    word0 = arg1;
    value4 = (__builtin_sqrt((F64(value10) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done13;
    }
    word1 = 0u;
done13:;
    value10 = word1;
    store<U8>(word0, 2, word1);
    word0 = arg1;
    value4 = (__builtin_sqrt((F64(value12) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done15;
    }
    word1 = 0u;
done15:;
    store<U8>(word0, 9, word1);
    word0 = arg1;
    value4 = (__builtin_sqrt((F64(value11) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done17;
    }
    word1 = 0u;
done17:;
    store<U8>(word0, 8, word1);
    store<U8>(arg1, 10, value10);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 8)));
    setstrokecolor(arg2, arg1);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    movepath(load<U32>(arg2, 228), 3.5f, 0.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.5f, -7.0f);
    applytransform(arg2);
    linepath(load<U32>(arg2, 228), -3.5f, 7.0f);
    closepath(load<U32>(arg2, 228));
    fillpath(load<U32>(arg2, 228));
    applytransform(arg2);
    strokepath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

// 原函式 5361
void worldlayers5361(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 word0, word1;
    F32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F32 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, real1;
    F32 real2, real0;
    F64 value21 = 0, value22 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F64 time_ms2;
    frame = clientmem::pushframe(544);
    arg1 = load<U32>(arg4, 80);
    store<U8>(frame, 34, 51u);
    store<U16>(frame, 32, 13107u);
    composeflash((frame + 264u), arg1);
    word0 = frame;
    value10 = 1.0f - (F32((F64(U32(load<U8>(frame, 267))) / 255.0)));
    arg3 = (value10 + (F32((F64(U32(load<U8>(frame, 266))) / 255.0)))) * 255.0f;
    real1 = arg3;
    if (U32(real1 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done2;
    }
    word1 = 0u;
done2:;
    value6 = word1;
    store<U8>(word0, 26, word1);
    word0 = frame;
    arg3 = (value10 + (F32((F64(U32(load<U8>(frame, 265))) / 255.0)))) * 255.0f;
    real1 = arg3;
    if (U32(real1 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done4;
    }
    word1 = 0u;
done4:;
    value5 = word1;
    store<U8>(word0, 25, word1);
    word0 = frame;
    arg3 = (value10 + (F32((F64(U32(load<U8>(frame, 264))) / 255.0)))) * 255.0f;
    real1 = arg3;
    if (U32(real1 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done6;
    }
    word1 = 0u;
done6:;
    arg1 = word1;
    store<U8>(word0, 24, word1);
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done8;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done8:;
    value13 = real0;
    store<U8>(arg2, 48, 1u);
    arg3 = load<F32>(arg2, 16);
    value14 = load<F32>(arg2, 0);
    value11 = value14 * 0.0f;
    value12 = load<F32>(arg2, 8);
    value10 = value12 * 0.0f;
    store<F32>(arg2, 16, (arg3 + (value11 + value10)));
    arg3 = arg3 * 0.0f;
    value13 = value13 / 9.0f;
    store<F32>(arg2, 8, (arg3 + (value11 + (value12 * value13))));
    store<F32>(arg2, 0, (arg3 + ((value14 * value13) + value10)));
    arg3 = load<F32>(arg2, 20);
    value14 = load<F32>(arg2, 4);
    value11 = value14 * 0.0f;
    value12 = load<F32>(arg2, 12);
    value10 = value12 * 0.0f;
    store<F32>(arg2, 20, (arg3 + (value11 + value10)));
    arg3 = arg3 * 0.0f;
    store<F32>(arg2, 12, (arg3 + (value11 + (value13 * value12))));
    store<F32>(arg2, 4, (arg3 + ((value14 * value13) + value10)));
    if (!(U32(load<U8>(6553412u, 0)) & 1u)) {
        store<U64>(6553401u, 0, 0ull);
        store<U64>(6553396u, 0, 0ull);
        store<U64>(6553388u, 0, 0ull);
        store<U64>(6553380u, 0, 0ull);
        store<U8>(6553412u, 0, 1u);
    }
    store<U32>(frame, 20, (frame + 24u));
    store<U32>(frame, 16, (frame + 32u));
    store<U32>(frame, 540, arg2);
    store<U32>(frame, 529, 0u);
    store<U8>(frame, 528, 1u);
    store<U64>(frame, 520, 4701758012069511168ull);
    store<U64>(frame, 512, 13925130051080159232ull);
    if (!U32(U32(arg1 == 255u) & U32(value5 == 255u))) {
        store<U8>(frame, 529, 1u);
        goto done14;
    }
    store<U8>(frame, 529, U32(value6 != 255u));
    if (!(value6 == 255u)) {
    done14:;
        savecanvas(load<U32>(arg2, 228));
        arg1 = copymemory(((frame + 264u) | 4u), arg2, 184u);
        store<U8>(arg2, 48, 1u);
        arg3 = load<F32>(arg2, 20);
        value14 = load<F32>(arg2, 4);
        value11 = value14 * 0.0f;
        value12 = load<F32>(arg2, 12);
        value10 = value12 * 0.0f;
        value16 = arg3 + (value11 + value10);
        arg3 = arg3 * 0.0f;
        value15 = arg3 + (value14 + value10);
        value17 = arg3 + (value11 + value12);
        value18 = value17 * 0.0f;
        store<F32>(arg2, 20, (value16 + ((value15 * 0.0f) + value18)));
        arg3 = load<F32>(arg2, 16);
        value13 = load<F32>(arg2, 0);
        value11 = value13 * 0.0f;
        value12 = load<F32>(arg2, 8);
        value10 = value12 * 0.0f;
        value14 = arg3 + (value11 + value10);
        arg3 = arg3 * 0.0f;
        value13 = arg3 + (value13 + value10);
        value11 = arg3 + (value11 + value12);
        value12 = value11 * 0.0f;
        store<F32>(arg2, 16, (value14 + ((value13 * 0.0f) + value12)));
        value10 = value16 * 0.0f;
        store<F32>(arg2, 12, (value10 + ((value15 * -0.0f) + value17)));
        arg3 = value14 * 0.0f;
        store<F32>(arg2, 8, (arg3 + ((value13 * -0.0f) + value11)));
        store<F32>(arg2, 4, (value10 + (value15 + value18)));
        store<F32>(arg2, 0, (arg3 + (value13 + value12)));
        recordwriters2389((frame + 16u), arg2);
        arg1 = copymemory(arg2, arg1, 178u);
        beginpath(load<U32>(arg1, 228));
        restorecanvas(load<U32>(arg1, 228));
        goto done12;
    }
    real0 = load<F32>(6553392u, 0) + 24.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done17;
    real0 = load<F32>(6553396u, 0) + 12.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done17;
    real0 = load<F32>(6553400u, 0) + -12.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done17;
    real0 = load<F32>(6553404u, 0) + -12.0f;
    if (F64(__builtin_fabsf(real0)) > 0.01) goto done17;
    word0 = load<U8>(6553408u, 0);
    arg4 = clientmem::pushframe(16);
    word1 = 1u;
    if (load<U8>(4649505u, 0)) goto done19;
    store<U32>(arg4, 0, 0u);
    if (!browserint(4614591u, 303300u, arg4)) {
        word1 = load<U8>(4649505u, 0);
        goto done19;
    }
    store<U8>(4649505u, 0, 1u);
    word1 = 1u;
done19:;
    arg1 = word1;
    clientmem::popframe(arg4, 16);
    if (!(word0 == (arg1 & 1u))) {
    done17:;
        store<U64>(6553392u, 0, load<U64>(frame, 512));
        store<U64>(6553400u, 0, load<U64>(frame, 520));
        word0 = 6553408u;
        word1 = 1u;
        if (load<U8>(4649505u, 0)) goto done21;
        store<U32>(frame, 0, 0u);
        if (!browserint(4614591u, 303300u, frame)) {
            word1 = load<U8>(4649505u, 0);
            goto done21;
        }
        store<U8>(4649505u, 0, 1u);
        word1 = 1u;
    done21:;
        store<U8>(word0, 0, (word1 & 1u));
        arg1 = load<U32>(6553380u, 0);
        if (arg1) {
            arg4 = load<U32>(6553388u, 0);
            value6 = arg4 + (arg1 * 240u);
            do {
                value5 = load<U32>(arg4, 228);
                if (value5 != 4294967295u) {
                    value7 = load<U32>(arg4, 200);
                    if (value7) {
                        store<U32>(value7, 196, load<U32>(arg4, 196));
                        goto done26;
                    }
                    if (load<U32>(clientmem::activehead, 0) != arg4) goto done26;
                    store<U32>(clientmem::activehead, 0, load<U32>(arg4, 196));
                done26:;
                    arg1 = load<U32>(arg4, 196);
                    if (arg1) {
                        store<U32>(arg1, 200, value7);
                    }
                    store<U64>(arg4, 196, 0ull);
                    releasecanvasid(value5);
                    store<U32>(arg4, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(arg4, 196)) goto done11;
                if (load<U32>(arg4, 200)) goto done11;
                if (load<U32>(clientmem::activehead, 0) == arg4) goto done11;
                arg4 = arg4 + 240u;
                word0 = arg4;
            } while (word0 != value6);
        }
        store<U32>(6553380u, 0, 0u);
    }
    if (!load<U8>(arg2, 144)) {
        value15 = load<F32>(arg2, 12);
        value16 = load<F32>(arg2, 8);
        value13 = load<F32>(arg2, 4);
        real0 = load<F32>(arg2, 0);
        goto done29;
    }
    value17 = load<F32>(arg2, 100) * 0.0f;
    value18 = load<F32>(arg2, 84);
    value10 = load<F32>(arg2, 8);
    value13 = load<F32>(arg2, 92);
    arg3 = load<F32>(arg2, 12);
    value15 = value17 + ((value18 * value10) + (value13 * arg3));
    value14 = load<F32>(arg2, 96) * 0.0f;
    value11 = load<F32>(arg2, 80);
    value12 = load<F32>(arg2, 88);
    value16 = value14 + ((value11 * value10) + (value12 * arg3));
    value10 = load<F32>(arg2, 0);
    arg3 = load<F32>(arg2, 4);
    value13 = value17 + ((value18 * value10) + (value13 * arg3));
    real0 = value14 + ((value11 * value10) + (value12 * arg3));
done29:;
    value11 = real0;
    real0 = load<F32>(6553400u, 0);
    real0 = real0 - load<F32>(6553392u, 0);
    value10 = __builtin_fabsf(value16);
    arg3 = __builtin_fabsf(value13);
    value12 = U32(arg3 < value10) ? value10 : arg3;
    value10 = __builtin_fabsf(value15);
    arg3 = __builtin_fabsf(value11);
    arg3 = U32(arg3 < value10) ? value10 : arg3;
    value11 = U32(arg3 < value12) ? value12 : arg3;
    if ((real0 * value11) < 0.5f) goto done12;
    real1 = load<F32>(6553404u, 0);
    if ((value11 * (real1 - load<F32>(6553396u, 0))) < 0.5f) goto done12;
    value9 = U32(load<U8>(arg2, 192));
    store<U32>(frame, 508, 0u);
    value5 = load<U32>(6553388u, 0);
    value7 = load<U32>(6553380u, 0);
    value6 = value5 + (value7 * 240u);
    arg1 = value5;
    if (!value7) goto done34;
    do {
        if (load<U32>(arg1, 228) == 4294967295u) goto done34;
        arg1 = arg1 + 240u;
        word0 = arg1;
    } while (word0 != value6);
    arg2 = value6;
    goto done33;
done34:;
    if (arg1 == value6) {
        arg2 = arg1;
        goto done33;
    }
    arg4 = arg1 + 240u;
    if (value6 == arg4) {
        arg2 = arg1;
        goto done33;
    }
    arg2 = arg1;
    do {
        if (load<U32>(arg1, 468) != 4294967295u) {
            if (arg2 != arg4) {
                value7 = load<U32>(arg2, 228);
                if (value7 != 4294967295u) {
                    value8 = load<U32>(arg2, 200);
                    if (value8) {
                        store<U32>(value8, 196, load<U32>(arg2, 196));
                        goto done42;
                    }
                    if (load<U32>(clientmem::activehead, 0) != arg2) goto done42;
                    store<U32>(clientmem::activehead, 0, load<U32>(arg2, 196));
                done42:;
                    value5 = load<U32>(arg2, 196);
                    if (value5) {
                        store<U32>(value5, 200, value8);
                    }
                    store<U64>(arg2, 196, 0ull);
                    releasecanvasid(value7);
                    store<U32>(arg2, 228, 4294967295u);
                    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
                }
                if (load<U32>(arg2, 196)) goto done32;
                if (load<U32>(arg2, 200)) goto done32;
                if (load<U32>(clientmem::activehead, 0) == arg2) goto done32;
                movecanvas(arg2, arg4);
            }
            store<U8>(arg2, 236, U32(load<U8>(arg1, 476)));
            store<U32>(arg2, 232, load<U32>(arg1, 472));
            arg2 = arg2 + 240u;
        }
        arg1 = arg4;
        arg4 = arg1 + 240u;
        word0 = arg4;
    } while (word0 != value6);
    value7 = load<U32>(6553380u, 0);
    value5 = load<U32>(6553388u, 0);
done33:;
    value7 = value5 + (value7 * 240u);
    if (value7 == arg2) goto done31;
    arg1 = arg2;
    do {
        value6 = load<U32>(arg1, 228);
        if (value6 != 4294967295u) {
            value8 = load<U32>(arg1, 200);
            if (value8) {
                store<U32>(value8, 196, load<U32>(arg1, 196));
                goto done47;
            }
            if (load<U32>(clientmem::activehead, 0) != arg1) goto done47;
            store<U32>(clientmem::activehead, 0, load<U32>(arg1, 196));
        done47:;
            arg4 = load<U32>(arg1, 196);
            if (arg4) {
                store<U32>(arg4, 200, value8);
            }
            store<U64>(arg1, 196, 0ull);
            releasecanvasid(value6);
            store<U32>(arg1, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
        }
        if (load<U32>(arg1, 196)) goto done32;
        if (load<U32>(arg1, 200)) goto done32;
        if (load<U32>(clientmem::activehead, 0) == arg1) goto done32;
        arg1 = arg1 + 240u;
        word1 = arg1;
    } while (value7 != word1);
    goto done31;
done32:;
    abortapp();
    __builtin_trap();
done31:;
    store<U32>(6553380u, 0, (sdiv<S32>((arg2 - value5), 240u)));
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
    time_ms2 = clockms();
    store<U8>(frame, 500, value9);
    store<U64>(frame, 488, 18446744069414584321ull);
    store<U64>(frame, 480, 4294967296ull);
    store<F64>(frame, 472, time_ms2);
    arg1 = load<U32>(6553380u, 0);
    arg4 = load<U32>(6553388u, 0);
    store<F32>(frame, 496, value11);
    value22 = F64(value11);
    value5 = load<U32>(frame, 508);
    if (arg1) {
        value6 = arg4 + (arg1 * 240u);
        value10 = F32((value22 * 1.4286));
        arg3 = F32((value22 * 0.8333));
        value21 = value22 * 1.1;
        arg2 = 0u;
        do {
            if (U32(load<U8>(arg4, 236)) != value9) goto done52;
            value12 = load<F32>(arg4, 232);
            real0 = value12;
            if (real0 < arg3) goto done52;
            if (value10 < value12) goto done52;
            arg1 = U32(U32(value11 <= value12) ? U32(U32(value21 >= F64(value12)) ? 2u : 1u) : 0u);
            if (!value5) goto done53;
            if (S32(arg1) > S32(arg2)) goto done53;
            if (arg1 != arg2) goto done52;
            if (!U32(value12 > load<F32>(value5, 232))) goto done52;
        done53:;
            value5 = arg4;
            arg2 = arg1;
        done52:;
            arg4 = arg4 + 240u;
            word0 = arg4;
        } while (word0 != value6);
    }
    store<U32>(frame, 508, value5);
    if (value5) goto done54;
    value10 = load<F32>(6553396u, 0);
    arg3 = load<F32>(6553404u, 0);
    value12 = F32((value22 * 1.1));
    store<F32>(frame, 496, value12);
    arg3 = __builtin_ceilf(((arg3 - value10) * value12));
    real0 = arg3;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(arg3);
        goto done55;
    }
    word0 = 2147483648u;
done55:;
    arg1 = word0;
    arg2 = U32(U32(S32(arg1) > 1) ? word0 : 1u);
    arg4 = frame + 264u;
    word0 = arg4;
    real1 = load<F32>(6553400u, 0);
    real1 = (real1 - load<F32>(6553392u, 0)) * value12;
    arg3 = __builtin_ceilf(real1);
    real1 = arg3;
    if (__builtin_fabsf(real1) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(arg3);
        goto done57;
    }
    word1 = 2147483648u;
done57:;
    arg1 = word1;
    newcanvas(word0, U32(U32(S32(arg1) > 1) ? word1 : 1u), arg2);
    resetcanvas(arg4);
    store<U8>(frame, 456, U32(load<U8>(frame, 500)));
    savecanvas(load<U32>(frame, 492));
    arg1 = copymemory(((frame + 72u) | 4u), arg4, 184u);
    arg3 = load<F32>(frame, 284);
    value14 = load<F32>(frame, 268);
    value11 = value14 * 0.0f;
    value12 = load<F32>(frame, 276);
    value10 = value12 * 0.0f;
    value16 = arg3 + (value11 + value10);
    arg3 = arg3 * 0.0f;
    value19 = load<F32>(frame, 496);
    value20 = arg3 + ((value14 * value19) + value10);
    value17 = -load<F32>(6553392u, 0);
    value15 = arg3 + (value11 + (value19 * value12));
    value18 = load<F32>(6553396u, 0);
    store<F32>(frame, 284, (value16 + ((value20 * value17) - (value15 * value18))));
    store<U8>(frame, 312, 1u);
    arg3 = load<F32>(frame, 280);
    value13 = load<F32>(frame, 264);
    value14 = value13 * 0.0f;
    value11 = load<F32>(frame, 272);
    value10 = value11 * 0.0f;
    value12 = arg3 + (value14 + value10);
    arg3 = arg3 * 0.0f;
    value13 = arg3 + ((value13 * value19) + value10);
    value11 = arg3 + (value14 + (value19 * value11));
    store<F32>(frame, 280, (value12 + ((value13 * value17) - (value18 * value11))));
    value10 = value16 * 0.0f;
    store<F32>(frame, 276, (value10 + ((value20 * 0.0f) + value15)));
    arg3 = value12 * 0.0f;
    store<F32>(frame, 272, (arg3 + ((value13 * 0.0f) + value11)));
    store<F32>(frame, 268, (value10 + (value20 + (value15 * 0.0f))));
    store<F32>(frame, 264, (arg3 + (value13 + (value11 * 0.0f))));
    recordwriters2389((frame + 16u), arg4);
    word0 = copymemory(arg4, arg1, 178u);
    beginpath(load<U32>(frame, 492));
    restorecanvas(load<U32>(frame, 492));
    browserhooks532(6553380u, arg4);
    word1 = load<U32>(6553388u, 0);
    value5 = (word1 + (load<U32>(6553380u, 0) * 240u)) - 240u;
    store<U32>(frame, 508, value5);
    arg1 = load<U32>(frame, 492);
    if (arg1 == 4294967295u) goto done54;
    arg2 = load<U32>(frame, 464);
    if (arg2) {
        store<U32>(arg2, 196, load<U32>(frame, 460));
        goto done60;
    }
    if (load<U32>(clientmem::activehead, 0) != (frame + 264u)) goto done60;
    arg4 = load<U32>(frame, 460);
    store<U32>(clientmem::activehead, 0, arg4);
    goto done59;
done60:;
    arg4 = load<U32>(frame, 460);
done59:;
    if (arg4) {
        store<U32>(arg4, 200, arg2);
    }
    store<U64>(frame, 460, 0ull);
    releasecanvasid(arg1);
    store<U32>(frame, 492, 4294967295u);
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
done54:;
    if (load<U32>(frame, 460)) goto done11;
    if (load<U32>(frame, 464)) goto done11;
    if (load<U32>(clientmem::activehead, 0) == (frame + 264u)) goto done11;
    arg3 = load<F32>(value5, 232);
    store<U64>(frame, 56, 0ull);
    real2 = load<F32>(6553404u, 0);
    value11 = load<F32>(6553396u, 0);
    value12 = real2 - value11;
    store<F32>(frame, 68, (arg3 * value12));
    real1 = arg3;
    real2 = load<F32>(6553400u, 0);
    value10 = load<F32>(6553392u, 0);
    arg3 = real2 - value10;
    store<F32>(frame, 64, (real1 * arg3));
    store<F32>(frame, 52, value12);
    store<F32>(frame, 48, arg3);
    store<F32>(frame, 44, value11);
    store<F32>(frame, 40, value10);
    store<U32>(frame, 72, 6553380u);
    store<U32>(frame, 92, (frame + 512u));
    store<U32>(frame, 88, (frame + 540u));
    store<U32>(frame, 84, (frame + 40u));
    store<U32>(frame, 80, (frame + 56u));
    store<U32>(frame, 76, (frame + 508u));
    store<U8>(frame, 292, 0u);
    store<U64>(frame, 264, 0ull);
    store<U64>(frame, 269, 0ull);
    paths1550((frame + 72u), (frame + 264u));
done12:;
    clientmem::popframe(frame, 544);
    return;
done11:;
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 5362
void worldlayers5362(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value5 = 0, value6 = 0, real0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1;
    arg1 = clientmem::pushframe(32);
    value7 = load<U32>(arg4, 80);
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done2;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done2:;
    arg3 = real0;
    composeflash((arg1 + 24u), value7);
    word0 = arg1;
    value5 = 1.0f - (F32((F64(U32(load<U8>(arg1, 27))) / 255.0)));
    value6 = ((value5 * 0.38823530077934265f) + (F32((F64(U32(load<U8>(arg1, 26))) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done5;
    }
    word1 = 0u;
done5:;
    arg4 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done4;
    }
    word1 = 0u;
done4:;
    value8 = word1;
    store<U8>(word0, 6, word1);
    word0 = arg1;
    value6 = (value5 + (F32((F64(U32(load<U8>(arg1, 24))) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done9;
    }
    word1 = 0u;
done9:;
    value9 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 16, word1);
    word0 = arg1;
    value5 = ((value5 * 0.9058823585510254f) + (F32((F64(U32(load<U8>(arg1, 25))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done13;
    }
    word1 = 0u;
done13:;
    value7 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 17, word1);
    store<U8>(arg1, 18, value8);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    value4 = F64(arg3) / 7.0;
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (F32((value4 * 8.5))), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    store<U8>(arg1, 2, arg4);
    store<U8>(arg1, 9, value7);
    store<U8>(arg1, 8, value9);
    store<U8>(arg1, 10, arg4);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 8)));
    setfillcolor(arg2, arg1);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (F32((value4 * 5.5))), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

// 原函式 5363
void worldlayers5363(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, real0;
    U32 value6 = 0, word0, word1;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    arg1 = clientmem::pushframe(32);
    value6 = load<U32>(arg4, 80);
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done2;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done2:;
    arg3 = real0;
    composeflash((arg1 + 16u), value6);
    word0 = arg1;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg1, 19))) / 255.0)));
    value5 = ((value4 * 0.18039216101169586f) + (F32((F64(U32(load<U8>(arg1, 18))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg4 = word1;
    store<U8>(word0, 6, word1);
    word0 = arg1;
    value5 = ((value4 * 0.6509804129600525f) + (F32((F64(U32(load<U8>(arg1, 17))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value4 = ((value4 * 0.47058823704719543f) + (F32((F64(U32(load<U8>(arg1, 16))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg4);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + 1.5f), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    composeflash((arg1 + 16u), value6);
    word0 = arg1;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg1, 19))) / 255.0)));
    value5 = ((value4 * 0.27450981736183167f) + (F32((F64(U32(load<U8>(arg1, 18))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done10;
    }
    word1 = 0u;
done10:;
    arg4 = word1;
    store<U8>(word0, 2, word1);
    word0 = arg1;
    value5 = ((value4 * 0.800000011920929f) + (F32((F64(U32(load<U8>(arg1, 17))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 9, word1);
    word0 = arg1;
    value4 = ((value4 * 0.6039215922355652f) + (F32((F64(U32(load<U8>(arg1, 16))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 8, word1);
    store<U8>(arg1, 10, arg4);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 8)));
    setfillcolor(arg2, arg1);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + -1.5f), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

// 原函式 5365
void worldlayers5365(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, decimal1;
    F64 time_ms;
    F64 maximum;
    F32 value5 = 0, value6 = 0, real0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, word0, word1;
    arg1 = clientmem::pushframe(48);
    value7 = arg1 + 40u;
    value8 = load<U32>(arg4, 80);
    composeflash(value7, value8);
    value11 = U32(load<U8>(arg1, 42));
    value9 = U32(load<U8>(arg1, 41));
    value10 = U32(load<U8>(arg1, 40));
    value12 = U32(load<U8>(arg1, 43));
    composeflash(value7, value8);
    value7 = U32(load<U8>(arg1, 42));
    value13 = U32(load<U8>(arg1, 41));
    value14 = U32(load<U8>(arg1, 40));
    value15 = U32(load<U8>(arg1, 43));
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done2;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done2:;
    arg3 = real0;
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + 1.5f), 0.0f, 6.2831854820251465f, 0u);
    word0 = arg1;
    value5 = 1.0f - (F32((F64(value12) / 255.0)));
    value6 = ((value5 * 0.8196078538894653f) + (F32((F64(value11) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done5;
    }
    word1 = 0u;
done5:;
    arg4 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done4;
    }
    word1 = 0u;
done4:;
    value8 = word1;
    store<U8>(word0, 14, word1);
    word0 = arg1;
    value6 = (value5 + (F32((F64(value10) / 255.0)))) * 255.0f;
    if (U32(value6 < 4294967296.0f) & U32(value6 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value6);
        goto done9;
    }
    word1 = 0u;
done9:;
    value10 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 32, word1);
    word0 = arg1;
    value5 = ((value5 * 0.9882352948188782f) + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done13;
    }
    word1 = 0u;
done13:;
    value9 = word1;
    value4 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value4 = values379(((value4 * value4) * 255.0));
    if (U32(value4 < 4294967296.0) & U32(value4 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value4);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 33, word1);
    store<U8>(arg1, 34, value8);
    store<U16>(arg1, 12, U32(load<U16>(arg1, 32)));
    setfillcolor(arg2, (arg1 + 12u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + -1.5f), 0.0f, 6.2831854820251465f, 0u);
    store<U8>(arg1, 10, arg4);
    store<U8>(arg1, 25, value9);
    store<U8>(arg1, 24, value10);
    store<U8>(arg1, 26, arg4);
    store<U16>(arg1, 8, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 8u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 5.0f, -5.0f, 4.0f, 0.0f, 6.2831854820251465f, 0u);
    word0 = arg1;
    arg3 = 1.0f - (F32((F64(value15) / 255.0)));
    value5 = (arg3 + (F32((F64(value7) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done16;
    }
    word1 = 0u;
done16:;
    arg4 = word1;
    store<U8>(word0, 6, word1);
    word0 = arg1;
    value5 = (arg3 + (F32((F64(value13) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done18;
    }
    word1 = 0u;
done18:;
    store<U8>(word0, 17, word1);
    word0 = arg1;
    arg3 = (arg3 + (F32((F64(value14) / 255.0)))) * 255.0f;
    if (U32(arg3 < 4294967296.0f) & U32(arg3 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(arg3);
        goto done20;
    }
    word1 = 0u;
done20:;
    store<U8>(word0, 16, word1);
    store<U8>(arg1, 18, arg4);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 16)));
    setfillcolor(arg2, (arg1 + 4u));
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 48);
}

// 原函式 5375
void worldlayers5375(U32 arg1, U32 arg2, F32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, real0;
    U32 value6 = 0, word0, word1;
    F64 decimal1;
    F64 time_ms;
    F64 maximum;
    arg1 = clientmem::pushframe(32);
    value6 = load<U32>(arg4, 80);
    arg4 = load<U32>(arg4, 76);
    if (!load<U8>(arg4, 32)) {
        real0 = load<F32>(arg4, 16);
        goto done2;
    }
    time_ms = clockms();
    real0 = load<F32>(arg4, 16);
    arg3 = load<F32>(arg4, 20);
    decimal1 = (time_ms - load<F64>(arg4, 24)) / 120.0;
    maximum = __builtin_wasm_max_f64(decimal1, 0.0);
    real0 = F32((((F64((real0 - arg3))) * __builtin_wasm_min_f64(maximum, 1.0)) + F64(arg3)));
done2:;
    arg3 = real0;
    composeflash((arg1 + 16u), value6);
    word0 = arg1;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg1, 19))) / 255.0)));
    value5 = ((value4 * 0.21960784494876862f) + (F32((F64(U32(load<U8>(arg1, 18))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done4;
    }
    word1 = 0u;
done4:;
    arg4 = word1;
    store<U8>(word0, 6, word1);
    word0 = arg1;
    value5 = ((value4 * 0.5411764979362488f) + (F32((F64(U32(load<U8>(arg1, 17))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 25, word1);
    word0 = arg1;
    value4 = ((value4 * 0.16862745583057404f) + (F32((F64(U32(load<U8>(arg1, 16))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done8;
    }
    word1 = 0u;
done8:;
    store<U8>(word0, 24, word1);
    store<U8>(arg1, 26, arg4);
    store<U16>(arg1, 4, U32(load<U16>(arg1, 24)));
    setfillcolor(arg2, (arg1 + 4u));
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + 2.200000047683716f), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    composeflash((arg1 + 16u), value6);
    word0 = arg1;
    value4 = 1.0f - (F32((F64(U32(load<U8>(arg1, 19))) / 255.0)));
    value5 = ((value4 * 0.21960784494876862f) + (F32((F64(U32(load<U8>(arg1, 18))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done10;
    }
    word1 = 0u;
done10:;
    arg4 = word1;
    store<U8>(word0, 2, word1);
    word0 = arg1;
    value5 = ((value4 * 0.5411764979362488f) + (F32((F64(U32(load<U8>(arg1, 17))) / 255.0)))) * 255.0f;
    if (U32(value5 < 4294967296.0f) & U32(value5 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value5);
        goto done12;
    }
    word1 = 0u;
done12:;
    store<U8>(word0, 9, word1);
    word0 = arg1;
    value4 = ((value4 * 0.16862745583057404f) + (F32((F64(U32(load<U8>(arg1, 16))) / 255.0)))) * 255.0f;
    if (U32(value4 < 4294967296.0f) & U32(value4 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value4);
        goto done14;
    }
    word1 = 0u;
done14:;
    store<U8>(word0, 8, word1);
    store<U8>(arg1, 10, arg4);
    store<U16>(arg1, 0, U32(load<U16>(arg1, 8)));
    setfillcolor(arg2, arg1);
    beginpath(load<U32>(arg2, 228));
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (arg3 + -2.200000047683716f), 0.0f, 6.2831854820251465f, 0u);
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(arg1, 32);
}

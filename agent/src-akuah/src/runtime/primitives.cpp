#include "functions.hpp"

// 原函式 363
void releaseblock(U32 input) {
    freeblock(input);
}

// 原函式 364
U32 identityvalue(U32 input) {
    return input;
}

// 原函式 373
U32 newblock(U32 input) {
    input = input ? input : 1u;
    input = allocblock(input);
    if (!input) {
        abortapp();
        __builtin_trap();
    }
    return input;
}

// 原函式 377
U32 comparetext(U32 left, U32 right) {
    U32 value2 = 0, value3 = 0;
    value2 = U32(load<U8>(right, 0));
    value3 = load<U8>(left, 0);
    if (!value3) goto done2;
    if (value2 != value3) goto done2;
    do {
        value2 = U32(load<U8>(right, 1));
        value3 = load<U8>(left, 1);
        if (!value3) goto done2;
        ++right;
        ++left;
    } while (value2 == value3);
done2:;
    return (value3 - value2);
}

// 原函式 378
U32 comparebytes(U32 left, U32 right, U32 size) {
    U32 value3 = 0, value4 = 0, word0;
    if (size >= 4u) {
        if (((left | right) & 3u)) goto done3;
        do {
            word0 = load<U32>(left, 0);
            if (word0 != load<U32>(right, 0)) goto done3;
            right = right + 4u;
            left = left + 4u;
            size = size - 4u;
            word0 = size;
        } while (word0 > 3u);
    }
    word0 = 0u;
    goto done2;
done3:;
    word0 = 1u;
done2:;
    value3 = word0;
repeat6:;
    if (!value3) {
        if (size) goto done7;
        return 0u;
    }
    value3 = load<U8>(left, 0);
    word0 = value3;
    value4 = load<U8>(right, 0);
    if (word0 == value4) {
        ++right;
        ++left;
        --size;
        goto done9;
    }
    return (value3 - value4);
done9:;
    value3 = 0u;
    goto repeat6;
done7:;
    value3 = 1u;
    goto repeat6;
    __builtin_unreachable();
}

// 原函式 383
void formatlabel(U32 arg1, U32 arg2, U64 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, word0, word1, word2;
    U64 value11 = 0, wide1;
    frame = clientmem::pushframe(304);
    if (!load<U8>(5990352u, 0)) {
        word0 = fillmemory(5989584u, 0u, 768u);
        store<U8>(5990352u, 0, 1u);
    }
    store<U32>(frame, 224, 4598368u);
    store<U32>(frame, 160, 4598348u);
    store<U32>(frame, 168, 4598308u);
    store<U32>(frame, 164, 0u);
    value10 = frame + 224u;
    value5 = frame + 172u;
    buffers735(value10, value5);
    store<U32>(frame, 224, 4598328u);
    store<U32>(frame, 160, 4598288u);
    store<U64>(frame, 296, 18446744069414584320ull);
    store<U32>(frame, 168, 4598308u);
    value7 = recordwriters734(value5);
    store<U32>(value7, 0, 4597800u);
    store<U64>(frame, 212, 0ull);
    store<U64>(frame, 204, 0ull);
    store<U32>(frame, 220, 24u);
    if (!load<U8>(6485068u, 0)) {
        if (!load<U8>(5989568u, 0)) {
            strings1259();
            store<U8>(5989568u, 0, 1u);
        }
        value5 = load<U32>(5989556u, 0);
        word1 = load<U32>(5989560u, 0);
        value6 = load<U8>(5989567u, 0);
        word2 = value6;
        value6 = S32(S8(value6)) < 0;
        store<U32>(frame, 116, (value6 ? word1 : word2));
        store<U32>(frame, 112, (value6 ? value5 : 5989556u));
        store<U64>(frame, 88, load<U64>(frame, 112));
        owners1245(6485056u, (frame + 88u));
        store<U8>(6485068u, 0, 1u);
    }
    value5 = load<U32>(6485064u, 0) + (arg2 * 12u);
    word0 = value5;
    if (load<U8>(word0, 8)) {
        value11 = load<U64>(value5, 0);
        store<U64>(frame, 144, arg3);
        store<U64>(frame, 152, value11);
        store<U64>(frame, 80, value11);
        store<U64>(frame, 72, arg3);
        browserhooks1068(6485056u, (frame + 80u), (frame + 160u), (frame + 72u), 1u);
        goto done5;
    }
    if (!load<U8>(6485084u, 0)) {
        owners2393();
        store<U8>(6485084u, 0, 1u);
    }
    value5 = load<U32>(6485080u, 0) + arg2;
    word0 = value5;
    if (!load<U8>(word0, 0)) {
        store<U8>(value5, 0, 1u);
        recordwriters2390((frame + 112u), arg2);
        wide1 = load<U64>(frame, 112);
        store<U64>(frame, 64, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(376529u, (frame + 64u));
    }
    if (!load<U8>(6485100u, 0)) {
        store<U32>(frame, 116, 5u);
        store<U32>(frame, 112, 414816u);
        store<U64>(frame, 56, load<U64>(frame, 112));
        owners1245(6485088u, (frame + 56u));
        store<U8>(6485100u, 0, 1u);
    }
    value5 = load<U32>(6485096u, 0) + (arg2 * 12u);
    word0 = value5;
    if (!load<U8>(word0, 8)) goto done5;
    value11 = load<U64>(value5, 0);
    store<U64>(frame, 128, arg3);
    store<U64>(frame, 136, value11);
    store<U64>(frame, 48, value11);
    store<U64>(frame, 40, arg3);
    browserhooks1068(6485088u, (frame + 48u), (frame + 160u), (frame + 40u), 1u);
done5:;
    value5 = load<U32>(5990356u, 0);
    store<U32>(5990356u, 0, (value5 + 1u));
    textfromstreambuffer((frame + 112u), value7);
    value6 = (value5 & 63u) * 12u;
    value5 = value6 + 5989584u;
    if (S32(U32(load<S8>((value6 + 5989595u), 0u))) < 0) {
        freeblock(load<U32>(value5, 0));
    }
    store<U64>(value5, 0, load<U64>(frame, 112));
    store<U32>(value5, 8, load<U32>(frame, 120));
    value8 = load<U32>(value5, 4);
    word0 = value8;
    value6 = load<U8>(value5, 11);
    word1 = value6;
    value9 = S32((value6 << 24)) >> (24 & 31);
    word2 = value9;
    if (U32(S32(word2) < 0) ? word0 : word1) goto done11;
    if (!arg4) goto done11;
    if (!load<U8>(6485084u, 0)) {
        owners2393();
        store<U8>(6485084u, 0, 1u);
    }
    arg4 = load<U32>(6485080u, 0) + arg2;
    word0 = arg4;
    if (!load<U8>(word0, 0)) {
        store<U8>(arg4, 0, 1u);
        recordwriters2390((frame + 112u), arg2);
        wide1 = load<U64>(frame, 112);
        store<U64>(frame, 32, U64(__builtin_rotateleft64(wide1, 32ull)));
        recordwriters381(376529u, (frame + 32u));
    }
    if (!load<U8>(6485100u, 0)) {
        store<U32>(frame, 116, 5u);
        store<U32>(frame, 112, 414816u);
        store<U64>(frame, 24, load<U64>(frame, 112));
        owners1245(6485088u, (frame + 24u));
        store<U8>(6485100u, 0, 1u);
    }
    arg2 = load<U32>(6485096u, 0) + (arg2 * 12u);
    word0 = arg2;
    if (load<U8>(word0, 8)) {
        value11 = load<U64>(arg2, 0);
        store<U64>(frame, 96, arg3);
        store<U64>(frame, 104, value11);
        store<U64>(frame, 16, value11);
        store<U64>(frame, 8, arg3);
        browserhooks1068(6485088u, (frame + 16u), (frame + 160u), (frame + 8u), 1u);
    }
    textfromstreambuffer((frame + 112u), value7);
    textview{value5}.release();
    store<U64>(value5, 0, load<U64>(frame, 112));
    store<U32>(value5, 8, load<U32>(frame, 120));
    value8 = load<U32>(value5, 4);
    value6 = load<U8>(value5, 11);
    value9 = value6;
    word0 = value9;
done11:;
    arg2 = load<U32>(value5, 0);
    arg4 = S32(S8(value9)) < 0;
    store<U32>(arg1, 4, (arg4 ? value8 : value6));
    store<U32>(arg1, 0, (arg4 ? arg2 : value5));
    store<U32>(frame, 224, 4598328u);
    store<U32>(frame, 160, 4598288u);
    store<U32>(frame, 168, 4598308u);
    store<U32>(value7, 0, 4597800u);
    textview{frame, 204}.release();
    word0 = indirect669(value7);
    actions685(value10);
    clientmem::popframe(frame, 304);
}

// 原函式 392
F64 expmone(F64 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, decimal0, decimal3;
    U32 value5 = 0, word0;
    U64 value6 = 0;
    value6 = __builtin_bit_cast(U64, input);
    value5 = (U32((value6 >> (32ull & 63)))) & 2147483647u;
    if (value5 >= 1078159482u) {
        word0 = (U64(__builtin_bit_cast(U64, input)) & 9223372036854775807ull) > 9218868437227405312ull;
        if (word0) goto done2;
        if (S64(value6) < S64(0ull)) {
            return -1.0;
        }
        if (!U32(input > 709.782712893384)) goto done6;
        return (input * 8.98846567431158e+307);
    }
    if (!(value5 < 1071001155u)) {
        if (value5 > 1072734897u) goto done6;
        if (S64(value6) >= S64(0ull)) {
            value5 = 1u;
            value1 = 1.9082149292705877e-10;
            decimal0 = input + -0.6931471803691238;
            goto done5;
        }
        value5 = 4294967295u;
        value1 = (-1.9082149292705877e-10);
        decimal0 = input + 0.6931471803691238;
        goto done5;
    done6:;
        value1 = (input * 1.4426950408889634) + __builtin_copysign(0.5, input);
        if (__builtin_fabs(value1) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value1);
            goto done10;
        }
        word0 = 2147483648u;
    done10:;
        value5 = word0;
        value2 = F64(S32(word0));
        value1 = value2 * 1.9082149292705877e-10;
        decimal0 = input + (value2 * -0.6931471803691238);
    done5:;
        input = decimal0;
        input = input - value1;
        value1 = (decimal0 - input) - value1;
        goto done3;
    }
    if (value5 < 1016070144u) goto done2;
    value5 = 0u;
done3:;
    value3 = input * 0.5;
    value2 = input * value3;
    decimal3 = value2 * ((value2 * ((value2 * -2.0109921818362437e-07) + 4.008217827329362e-06)) + -7.93650757867488e-05);
    value4 = (value2 * ((value2 * (decimal3 + 0.0015873015872548146)) + -0.03333333333333313)) + 1.0;
    value3 = 3.0 - (value4 * value3);
    value3 = value2 * ((value4 - value3) / (6.0 - (input * value3)));
    if (!value5) {
        return (input - ((input * value3) - value2));
    }
    value1 = ((input * (value3 - value1)) - value1) - value2;
    switch ((value5 + 1u)) {
        case 0: goto done15;
        case 1: goto done13;
        case 2: goto done14;
        default: goto done13;
    }
done15:;
    return (((input - value1) * 0.5) + -0.5);
done14:;
    if (input < -0.25) {
        return ((value1 - (input + 0.5)) * -2.0);
    }
    input = input - value1;
    return ((input + input) + 1.0);
done13:;
    value2 = __builtin_bit_cast(F64, ((U64((value5 + 1023u))) << (52ull & 63)));
    if (value5 >= 57u) {
        input = (input - value1) + 1.0;
        decimal0 = (input + input) * 8.98846567431158e+307;
        return ((U32(value5 == 1024u) ? decimal0 : (input * value2)) + -1.0);
    }
    value3 = __builtin_bit_cast(F64, ((U64((1023u - value5))) << (52ull & 63)));
    input = (U32(value5 <= 19u) ? ((1.0 - value3) + (input - value1)) : ((input - (value1 + value3)) + 1.0)) * value2;
done2:;
    return input;
}

// 原函式 393
void sdlerror(U32 arg1, U32 arg2) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    if (arg1) {
        store<U32>(6568000u, 0, 1u);
        store<U32>(frame, 12, arg2);
        word0 = buffers736(6568004u, 128u, arg1, arg2);
    }
    clientmem::popframe(frame, 16);
}

// 原函式 416
F32 cosinef(F32 input) {
    U32 frame = 0, value2 = 0, value3 = 0;
    F64 value4 = 0, decimal0;
    F32 real0;
    frame = clientmem::pushframe(16);
    value3 = __builtin_bit_cast(U32, input);
    value2 = value3 & 2147483647u;
    if (value2 <= 1061752794u) {
        real0 = 1.0f;
        if (value2 < 964689920u) goto done2;
        real0 = values711(F64(input));
        goto done2;
    }
    if (value2 <= 1081824209u) {
        if (value2 >= 1075235812u) {
            real0 = -(values711(((U32(S32(value3) < 0) ? 3.141592653589793 : -3.141592653589793) + F64(input))));
            goto done2;
        }
        value4 = F64(input);
        if (S32(value3) < 0) {
            real0 = values712((value4 + 1.5707963267948966));
            goto done2;
        }
        real0 = values712((1.5707963267948966 - value4));
        goto done2;
    }
    if (value2 <= 1088565717u) {
        if (value2 >= 1085271520u) {
            real0 = values711(((U32(S32(value3) < 0) ? 6.283185307179586 : -6.283185307179586) + F64(input)));
            goto done2;
        }
        if (S32(value3) < 0) {
            real0 = values712((-4.71238898038469 - F64(input)));
            goto done2;
        }
        real0 = values712((F64(input) + -4.71238898038469));
        goto done2;
    }
    real0 = input - input;
    if (value2 >= 2139095040u) goto done2;
    switch (((recordwriters1331(input, (frame + 8u))) & 3u)) {
        case 0: goto done13;
        case 1: goto done12;
        case 2: goto done11;
        default: goto done10;
    }
done13:;
    decimal0 = load<F64>(frame, 8);
    real0 = values711(decimal0);
    goto done2;
done12:;
    decimal0 = -load<F64>(frame, 8);
    real0 = values712(decimal0);
    goto done2;
done11:;
    decimal0 = load<F64>(frame, 8);
    real0 = -values711(decimal0);
    goto done2;
done10:;
    decimal0 = load<F64>(frame, 8);
    real0 = values712(decimal0);
done2:;
    input = real0;
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 417
F32 sinef(F32 input) {
    U32 frame = 0, value2 = 0, value3 = 0;
    F64 value4 = 0, decimal0;
    frame = clientmem::pushframe(16);
    value3 = __builtin_bit_cast(U32, input);
    value2 = value3 & 2147483647u;
    if (value2 <= 1061752794u) {
        if (value2 < 964689920u) goto done2;
        input = values712(F64(input));
        goto done2;
    }
    if (value2 <= 1081824209u) {
        value4 = F64(input);
        if (value2 <= 1075235811u) {
            if (S32(value3) < 0) {
                input = -(values711((value4 + 1.5707963267948966)));
                goto done2;
            }
            input = values711((value4 + -1.5707963267948966));
            goto done2;
        }
        input = values712((-((U32(S32(value3) >= 0) ? -3.141592653589793 : 3.141592653589793) + value4)));
        goto done2;
    }
    if (value2 <= 1088565717u) {
        if (value2 <= 1085271519u) {
            value4 = F64(input);
            if (S32(value3) < 0) {
                input = values711((value4 + 4.71238898038469));
                goto done2;
            }
            input = -(values711((value4 + -4.71238898038469)));
            goto done2;
        }
        input = values712(((U32(S32(value3) < 0) ? 6.283185307179586 : -6.283185307179586) + F64(input)));
        goto done2;
    }
    if (value2 >= 2139095040u) {
        input = input - input;
        goto done2;
    }
    switch (((recordwriters1331(input, (frame + 8u))) & 3u)) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done12;
        default: goto done11;
    }
done14:;
    decimal0 = load<F64>(frame, 8);
    input = values712(decimal0);
    goto done2;
done13:;
    decimal0 = load<F64>(frame, 8);
    input = values711(decimal0);
    goto done2;
done12:;
    decimal0 = -load<F64>(frame, 8);
    input = values712(decimal0);
    goto done2;
done11:;
    decimal0 = load<F64>(frame, 8);
    input = -values711(decimal0);
done2:;
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 429
void initpetals() {
    U32 frame = 0, value1 = 0;
    U64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    frame = clientmem::pushframe(1248);
    if (!(!load<U8>(5721016u, 0))) goto branch2;
    store<U32>(5716288u, 0, 309u);
    store<U16>(5716280u, 0, 257u);
    store<U64>(5716272u, 0, 0ull);
    store<U32>(5716268u, 0, 4294967295u);
    store<U16>(5716260u, 0, 256u);
    store<U32>(5716256u, 0, 395079u);
    store<U32>(5716928u, 0, 310u);
    store<U16>(5716920u, 0, 257u);
    store<U64>(5716908u, 0, 4629700421231837183ull);
    store<U16>(5716904u, 0, 64767u);
    store<U32>(5716900u, 0, 4236181760u);
    store<U32>(5716896u, 0, 392737u);
    store<U32>(5716888u, 0, 311u);
    store<U16>(5716880u, 0, 257u);
    store<U64>(5716868u, 0, 4575657225703391231ull);
    store<U16>(5716864u, 0, 64766u);
    store<U32>(5716860u, 0, 4236116224u);
    store<U32>(5716856u, 0, 383556u);
    store<U32>(5716848u, 0, 312u);
    store<U16>(5716840u, 0, 257u);
    store<U64>(5716828u, 0, 4629700421231837183ull);
    store<U16>(5716824u, 0, 64766u);
    store<U32>(5716820u, 0, 4236116224u);
    store<U32>(5716816u, 0, 383903u);
    store<U32>(5716808u, 0, 313u);
    store<U32>(5716802u, 0, 1526726656u);
    store<U16>(5716800u, 0, 257u);
    store<U8>(5716796u, 0, 1u);
    store<U64>(5716788u, 0, 4629700421231837183ull);
    store<U16>(5716784u, 0, 64767u);
    store<U32>(5716780u, 0, 4236181760u);
    store<U32>(5716776u, 0, 396617u);
    store<U32>(5716768u, 0, 314u);
    store<U16>(5716760u, 0, 257u);
    store<U64>(5716748u, 0, 4611686022722355199ull);
    store<U16>(5716744u, 0, 64767u);
    store<U32>(5716740u, 0, 4236181760u);
    store<U32>(5716736u, 0, 378745u);
    store<U32>(5716728u, 0, 315u);
    store<U32>(5716722u, 0, 1442840576u);
    store<U16>(5716720u, 0, 257u);
    store<U64>(5716708u, 0, 4611686022722355199ull);
    store<U16>(5716704u, 0, 64767u);
    store<U32>(5716700u, 0, 4236181760u);
    store<U32>(5716696u, 0, 372259u);
    store<U32>(5716688u, 0, 316u);
    store<U32>(5716682u, 0, 1375731712u);
    store<U16>(5716680u, 0, 257u);
    store<U64>(5716668u, 0, 4611686022722355199ull);
    store<U16>(5716664u, 0, 64767u);
    store<U32>(5716660u, 0, 4236181760u);
    store<U32>(5716656u, 0, 375505u);
    store<U32>(5716648u, 0, 317u);
    store<U32>(5716642u, 0, 1476395008u);
    store<U16>(5716640u, 0, 257u);
    store<U64>(5716628u, 0, 4575657225703391231ull);
    store<U16>(5716624u, 0, 64766u);
    store<U32>(5716620u, 0, 4236116224u);
    store<U32>(5716616u, 0, 396507u);
    store<U32>(5716608u, 0, 318u);
    store<U16>(5716600u, 0, 257u);
    store<U64>(5716588u, 0, 4611686022722355199ull);
    store<U16>(5716584u, 0, 64767u);
    store<U32>(5716580u, 0, 4236181760u);
    store<U32>(5716576u, 0, 392018u);
    store<U32>(5716568u, 0, 319u);
    store<U16>(5716560u, 0, 257u);
    store<U64>(5716548u, 0, 4629700421231837183ull);
    store<U16>(5716544u, 0, 64766u);
    store<U32>(5716540u, 0, 4236116224u);
    store<U32>(5716536u, 0, 374950u);
    store<U32>(5716528u, 0, 320u);
    store<U32>(5716522u, 0, 1409286144u);
    store<U16>(5716520u, 0, 257u);
    store<U64>(5716508u, 0, 4647714819741319167ull);
    store<U16>(5716504u, 0, 64767u);
    store<U32>(5716500u, 0, 4236181760u);
    store<U32>(5716496u, 0, 380001u);
    store<U32>(5716488u, 0, 321u);
    store<U32>(5716482u, 0, 1358954496u);
    store<U16>(5716480u, 0, 257u);
    store<U64>(5716468u, 0, 4629700421231837183ull);
    store<U16>(5716464u, 0, 64767u);
    store<U32>(5716460u, 0, 4236181760u);
    store<U32>(5716456u, 0, 394541u);
    store<U32>(5716448u, 0, 322u);
    store<U16>(5716440u, 0, 257u);
    store<U64>(5716432u, 0, 4294967296ull);
    store<U32>(5716428u, 0, 4294967295u);
    store<U16>(5716424u, 0, 64767u);
    store<U32>(5716420u, 0, 4227924224u);
    store<U32>(5716416u, 0, 394723u);
    store<U32>(5716408u, 0, 323u);
    store<U16>(5716400u, 0, 257u);
    store<U64>(5716388u, 0, 4629700421231837183ull);
    store<U16>(5716384u, 0, 64767u);
    store<U32>(5716380u, 0, 4236181760u);
    store<U32>(5716376u, 0, 386248u);
    store<U32>(5716368u, 0, 324u);
    store<U16>(5716360u, 0, 257u);
    store<U64>(5716348u, 0, 4647714819741319167ull);
    store<U16>(5716344u, 0, 64767u);
    store<U32>(5716340u, 0, 4236181760u);
    store<U32>(5716336u, 0, 370710u);
    store<U32>(5716328u, 0, 325u);
    store<U16>(5716320u, 0, 257u);
    store<U64>(5716312u, 0, 0ull);
    store<U32>(5716308u, 0, 4294967295u);
    store<U16>(5716304u, 0, 64766u);
    store<U32>(5716300u, 0, 4236116224u);
    store<U32>(5716296u, 0, 401537u);
    store<U32>(5716262u, 0, 4244634751u);
    store<U8>(5716799u, 0, 0u);
    store<U16>(5716797u, 0, 0u);
    store<U32>(5716292u, 0, 0u);
    store<U32>(5716282u, 0, 0u);
    store<U32>(5716932u, 0, 0u);
    store<U32>(5716922u, 0, 0u);
    store<U32>(5716916u, 0, 0u);
    store<U32>(5716892u, 0, 0u);
    store<U32>(5716882u, 0, 0u);
    store<U32>(5716876u, 0, 0u);
    store<U32>(5716852u, 0, 0u);
    store<U32>(5716842u, 0, 0u);
    store<U32>(5716836u, 0, 0u);
    store<U32>(5716812u, 0, 0u);
    store<U32>(5716772u, 0, 0u);
    store<U32>(5716762u, 0, 0u);
    store<U32>(5716756u, 0, 0u);
    store<U32>(5716732u, 0, 0u);
    store<U32>(5716716u, 0, 0u);
    store<U32>(5716692u, 0, 0u);
    store<U32>(5716676u, 0, 0u);
    store<U32>(5716652u, 0, 0u);
    store<U32>(5716636u, 0, 0u);
    store<U32>(5716612u, 0, 0u);
    store<U32>(5716602u, 0, 0u);
    store<U32>(5716596u, 0, 0u);
    store<U32>(5716572u, 0, 0u);
    store<U32>(5716562u, 0, 0u);
    store<U32>(5716556u, 0, 0u);
    store<U32>(5716532u, 0, 0u);
    store<U32>(5716516u, 0, 0u);
    store<U32>(5716492u, 0, 0u);
    store<U32>(5716476u, 0, 0u);
    store<U32>(5716452u, 0, 0u);
    store<U32>(5716442u, 0, 0u);
    store<U32>(5716412u, 0, 0u);
    store<U32>(5716402u, 0, 0u);
    store<U32>(5716396u, 0, 0u);
    store<U32>(5716372u, 0, 0u);
    store<U32>(5716362u, 0, 0u);
    store<U32>(5716356u, 0, 0u);
    store<U32>(5716332u, 0, 0u);
    store<U32>(5716322u, 0, 0u);
    store<U64>(frame, 1224, 0ull);
    store<U32>(frame, 1220, 4294967295u);
    store<U32>(frame, 1208, 398549u);
    store<U32>(frame, 1244, 0u);
    store<U32>(frame, 1240, 326u);
    store<U32>(frame, 1234, 0u);
    store<U16>(frame, 1232, 257u);
    store<U16>(frame, 1216, 64767u);
    store<U32>(frame, 1212, 4236181505u);
    store<U32>(frame, 1224, 1073741824u);
    value1 = recordwriters526((frame + 1208u), 2u);
    store<U32>(frame, 1220, 1u);
    store<U64>(5716936u, 0, load<U64>(value1, 0));
    store<U64>(5716944u, 0, load<U64>(value1, 8));
    store<U64>(5716952u, 0, load<U64>(value1, 16));
    store<U64>(5716960u, 0, load<U64>(value1, 24));
    store<U64>(5716968u, 0, load<U64>(value1, 32));
    store<U64>(frame, 1184, 0ull);
    store<U32>(frame, 1180, 4294967295u);
    store<U16>(frame, 1172, 256u);
    store<U32>(frame, 1168, 363295u);
    store<U32>(frame, 1204, 0u);
    store<U32>(frame, 1200, 327u);
    store<U32>(frame, 1194, 0u);
    store<U16>(frame, 1192, 257u);
    store<U32>(frame, 1174, 4244634751u);
    store<U32>(frame, 1184, 1082130432u);
    value1 = recordwriters526((frame + 1168u), 2u);
    store<U64>(5716976u, 0, load<U64>(value1, 0));
    store<U64>(5717008u, 0, load<U64>(value1, 32));
    store<U64>(5717000u, 0, load<U64>(value1, 24));
    store<U64>(5716992u, 0, load<U64>(value1, 16));
    store<U64>(5716984u, 0, load<U64>(value1, 8));
    store<U64>(frame, 1144, 0ull);
    store<U32>(frame, 1140, 4294967295u);
    store<U16>(frame, 1132, 256u);
    store<U32>(frame, 1128, 392556u);
    store<U32>(frame, 1164, 0u);
    store<U32>(frame, 1160, 328u);
    store<U32>(frame, 1154, 0u);
    store<U16>(frame, 1152, 257u);
    store<U32>(frame, 1134, 4244634751u);
    store<U32>(frame, 1144, 1077936128u);
    value1 = recordwriters526((frame + 1128u), 2u);
    store<U64>(5717016u, 0, load<U64>(value1, 0));
    store<U64>(5717048u, 0, load<U64>(value1, 32));
    store<U64>(5717040u, 0, load<U64>(value1, 24));
    store<U64>(5717032u, 0, load<U64>(value1, 16));
    store<U64>(5717024u, 0, load<U64>(value1, 8));
    store<U32>(5717088u, 0, 329u);
    store<U16>(5717080u, 0, 257u);
    store<U64>(5717068u, 0, 4611686022722355199ull);
    store<U16>(5717064u, 0, 64766u);
    store<U32>(5717060u, 0, 4236116224u);
    store<U32>(5717056u, 0, 401870u);
    store<U32>(5717092u, 0, 0u);
    store<U32>(5717082u, 0, 0u);
    store<U32>(5717076u, 0, 0u);
    store<U64>(frame, 1104, 0ull);
    store<U32>(frame, 1100, 4294967295u);
    store<U16>(frame, 1092, 256u);
    store<U32>(frame, 1088, 364238u);
    store<U32>(frame, 1124, 0u);
    store<U32>(frame, 1120, 330u);
    store<U32>(frame, 1114, 0u);
    store<U16>(frame, 1112, 257u);
    store<U32>(frame, 1094, 4244634751u);
    store<U32>(frame, 1104, 1077936128u);
    value1 = recordwriters526((frame + 1088u), 2u);
    store<U64>(5717096u, 0, load<U64>(value1, 0));
    store<U64>(5717128u, 0, load<U64>(value1, 32));
    store<U64>(5717120u, 0, load<U64>(value1, 24));
    store<U64>(5717112u, 0, load<U64>(value1, 16));
    store<U64>(5717104u, 0, load<U64>(value1, 8));
    store<U32>(5717408u, 0, 331u);
    store<U16>(5717400u, 0, 257u);
    store<U64>(5717388u, 0, 4575657225703391231ull);
    store<U16>(5717384u, 0, 64766u);
    store<U32>(5717380u, 0, 4236116224u);
    store<U32>(5717376u, 0, 402406u);
    store<U32>(5717368u, 0, 332u);
    store<U16>(5717360u, 0, 257u);
    store<U64>(5717348u, 0, 4611686022722355199ull);
    store<U16>(5717344u, 0, 64766u);
    store<U32>(5717340u, 0, 4236116224u);
    store<U32>(5717336u, 0, 380548u);
    store<U32>(5717328u, 0, 333u);
    store<U16>(5717320u, 0, 257u);
    store<U64>(5717308u, 0, 4611686022722355199ull);
    store<U16>(5717304u, 0, 64767u);
    store<U32>(5717300u, 0, 4236181760u);
    store<U32>(5717296u, 0, 399181u);
    store<U32>(5717288u, 0, 334u);
    store<U16>(5717280u, 0, 257u);
    store<U64>(5717268u, 0, 4647714819741319167ull);
    store<U16>(5717264u, 0, 64767u);
    store<U32>(5717260u, 0, 4236181760u);
    store<U32>(5717256u, 0, 381991u);
    store<U32>(5717248u, 0, 335u);
    store<U16>(5717240u, 0, 257u);
    store<U64>(5717228u, 0, 4647714819741319167ull);
    store<U16>(5717224u, 0, 64767u);
    store<U32>(5717220u, 0, 4236181760u);
    store<U32>(5717216u, 0, 398246u);
    store<U32>(5717208u, 0, 336u);
    store<U16>(5717200u, 0, 257u);
    store<U64>(5717188u, 0, 4629700421231837183ull);
    store<U16>(5717184u, 0, 64766u);
    store<U32>(5717180u, 0, 4236115968u);
    store<U32>(5717176u, 0, 370551u);
    store<U32>(5717168u, 0, 337u);
    store<U32>(5717162u, 0, 1426063360u);
    store<U16>(5717160u, 0, 257u);
    store<U64>(5717148u, 0, 4629700421231837183ull);
    store<U16>(5717144u, 0, 64766u);
    store<U32>(5717140u, 0, 4236116224u);
    store<U32>(5717136u, 0, 393148u);
    store<U32>(5717412u, 0, 0u);
    store<U32>(5717402u, 0, 0u);
    store<U32>(5717396u, 0, 0u);
    store<U32>(5717372u, 0, 0u);
    store<U32>(5717362u, 0, 0u);
    store<U32>(5717356u, 0, 0u);
    store<U32>(5717332u, 0, 0u);
    store<U32>(5717322u, 0, 0u);
    store<U32>(5717316u, 0, 0u);
    store<U32>(5717292u, 0, 0u);
    store<U32>(5717282u, 0, 0u);
    store<U32>(5717276u, 0, 0u);
    store<U32>(5717252u, 0, 0u);
    store<U32>(5717242u, 0, 0u);
    store<U32>(5717236u, 0, 0u);
    store<U32>(5717212u, 0, 0u);
    store<U32>(5717202u, 0, 0u);
    store<U32>(5717196u, 0, 0u);
    store<U32>(5717172u, 0, 0u);
    store<U32>(5717156u, 0, 0u);
    store<U64>(frame, 1064, 0ull);
    store<U32>(frame, 1060, 4294967295u);
    store<U16>(frame, 1052, 256u);
    store<U32>(frame, 1048, 371134u);
    store<U32>(frame, 1084, 0u);
    store<U32>(frame, 1080, 338u);
    store<U32>(frame, 1074, 0u);
    store<U16>(frame, 1072, 257u);
    store<U32>(frame, 1054, 4244634751u);
    store<U32>(frame, 1064, 1073741824u);
    value1 = recordwriters526((frame + 1048u), 2u);
    store<U8>(frame, 1053, 0u);
    store<U64>(5717416u, 0, load<U64>(value1, 0));
    store<U64>(5717424u, 0, load<U64>(value1, 8));
    store<U64>(5717432u, 0, load<U64>(value1, 16));
    store<U64>(5717440u, 0, load<U64>(value1, 24));
    store<U64>(5717448u, 0, load<U64>(value1, 32));
    store<U64>(frame, 1024, 0ull);
    store<U32>(frame, 1020, 4294967295u);
    store<U16>(frame, 1012, 256u);
    store<U32>(frame, 1008, 385162u);
    store<U32>(frame, 1044, 0u);
    store<U32>(frame, 1040, 339u);
    store<U32>(frame, 1034, 0u);
    store<U16>(frame, 1032, 257u);
    store<U32>(frame, 1014, 4244634751u);
    store<U32>(frame, 1024, 1120403456u);
    value1 = recordwriters526((frame + 1008u), 4u);
    store<U8>(frame, 1033, 0u);
    store<U64>(5717456u, 0, load<U64>(value1, 0));
    store<U64>(5717464u, 0, load<U64>(value1, 8));
    store<U64>(5717472u, 0, load<U64>(value1, 16));
    store<U64>(5717480u, 0, load<U64>(value1, 24));
    store<U64>(5717488u, 0, load<U64>(value1, 32));
    store<U32>(5717808u, 0, 340u);
    store<U16>(5717800u, 0, 257u);
    store<U64>(5717788u, 0, 4611686022722355199ull);
    store<U16>(5717784u, 0, 64766u);
    store<U32>(5717780u, 0, 4236116224u);
    store<U32>(5717776u, 0, 402336u);
    store<U32>(5717768u, 0, 341u);
    store<U16>(5717760u, 0, 257u);
    store<U64>(5717748u, 0, 4692750811720056833ull);
    store<U16>(5717744u, 0, 64767u);
    store<U32>(5717740u, 0, 4236181505u);
    store<U32>(5717736u, 0, 378729u);
    store<U32>(5717728u, 0, 342u);
    store<U16>(5717720u, 0, 257u);
    store<U64>(5717708u, 0, 4611686022722355199ull);
    store<U16>(5717704u, 0, 64767u);
    store<U32>(5717700u, 0, 4236181760u);
    store<U32>(5717696u, 0, 385110u);
    store<U32>(5717688u, 0, 343u);
    store<U16>(5717680u, 0, 257u);
    store<U64>(5717668u, 0, 4629700421231837183ull);
    store<U16>(5717664u, 0, 64767u);
    store<U32>(5717660u, 0, 4236181760u);
    store<U32>(5717656u, 0, 365530u);
    store<U32>(5717648u, 0, 344u);
    store<U16>(5717640u, 0, 257u);
    store<U64>(5717628u, 0, 4611686022722355199ull);
    store<U16>(5717624u, 0, 64767u);
    store<U32>(5717620u, 0, 4236181760u);
    store<U32>(5717616u, 0, 364136u);
    store<U32>(5717608u, 0, 345u);
    store<U16>(5717600u, 0, 257u);
    store<U64>(5717588u, 0, 4629700421231837183ull);
    store<U16>(5717584u, 0, 64766u);
    store<U32>(5717580u, 0, 4236116224u);
    store<U32>(5717576u, 0, 392188u);
    store<U32>(5717568u, 0, 346u);
    store<U16>(5717560u, 0, 257u);
    store<U64>(5717548u, 0, 4575657225703391231ull);
    store<U16>(5717544u, 0, 64766u);
    store<U32>(5717540u, 0, 4236116224u);
    store<U32>(5717536u, 0, 385020u);
    store<U32>(5717528u, 0, 347u);
    store<U16>(5717520u, 0, 257u);
    store<U64>(5717508u, 0, 4629700421231837183ull);
    store<U16>(5717504u, 0, 64766u);
    store<U32>(5717500u, 0, 4236116224u);
    store<U32>(5717496u, 0, 388599u);
    store<U32>(5717812u, 0, 0u);
    store<U32>(5717802u, 0, 0u);
    store<U32>(5717796u, 0, 0u);
    store<U32>(5717772u, 0, 0u);
    store<U32>(5717762u, 0, 0u);
    store<U32>(5717756u, 0, 0u);
    store<U32>(5717732u, 0, 0u);
    store<U32>(5717722u, 0, 0u);
    store<U32>(5717716u, 0, 0u);
    store<U32>(5717692u, 0, 0u);
    store<U32>(5717682u, 0, 0u);
    store<U32>(5717676u, 0, 0u);
    store<U32>(5717652u, 0, 0u);
    store<U32>(5717642u, 0, 0u);
    store<U32>(5717636u, 0, 0u);
    store<U32>(5717612u, 0, 0u);
    store<U32>(5717602u, 0, 0u);
    store<U32>(5717596u, 0, 0u);
    store<U32>(5717572u, 0, 0u);
    store<U32>(5717562u, 0, 0u);
    store<U32>(5717556u, 0, 0u);
    store<U32>(5717532u, 0, 0u);
    store<U32>(5717522u, 0, 0u);
    store<U32>(5717516u, 0, 0u);
    store<U64>(frame, 984, 0ull);
    store<U32>(frame, 980, 4294967295u);
    store<U32>(frame, 968, 384417u);
    store<U32>(frame, 1004, 0u);
    store<U32>(frame, 1000, 348u);
    store<U32>(frame, 994, 0u);
    store<U16>(frame, 992, 257u);
    store<U16>(frame, 976, 64767u);
    store<U32>(frame, 972, 4236181760u);
    store<U32>(frame, 984, 1084227584u);
    value1 = recordwriters526((frame + 968u), 2u);
    store<U64>(5717816u, 0, load<U64>(value1, 0));
    store<U64>(5717848u, 0, load<U64>(value1, 32));
    store<U64>(5717840u, 0, load<U64>(value1, 24));
    store<U64>(5717832u, 0, load<U64>(value1, 16));
    store<U64>(5717824u, 0, load<U64>(value1, 8));
    store<U32>(5717968u, 0, 349u);
    store<U16>(5717960u, 0, 257u);
    store<U64>(5717948u, 0, 4611686022722355199ull);
    store<U16>(5717944u, 0, 64766u);
    store<U32>(5717940u, 0, 4236116224u);
    store<U32>(5717936u, 0, 392602u);
    store<U32>(5717928u, 0, 350u);
    store<U16>(5717920u, 0, 257u);
    store<U64>(5717908u, 0, 4665729218250801151ull);
    store<U16>(5717904u, 0, 64767u);
    store<U32>(5717900u, 0, 4236181760u);
    store<U32>(5717896u, 0, 385184u);
    store<U32>(5717888u, 0, 351u);
    store<U16>(5717880u, 0, 257u);
    store<U64>(5717868u, 0, 4647714819741319167ull);
    store<U16>(5717864u, 0, 64766u);
    store<U32>(5717860u, 0, 4236115968u);
    store<U32>(5717856u, 0, 396906u);
    store<U32>(5717972u, 0, 0u);
    store<U32>(5717962u, 0, 0u);
    store<U32>(5717956u, 0, 0u);
    store<U32>(5717932u, 0, 0u);
    store<U32>(5717922u, 0, 0u);
    store<U32>(5717916u, 0, 0u);
    store<U32>(5717892u, 0, 0u);
    store<U32>(5717882u, 0, 0u);
    store<U32>(5717876u, 0, 0u);
    store<U64>(frame, 944, 0ull);
    store<U32>(frame, 940, 4294967295u);
    store<U8>(frame, 933, 1u);
    store<U8>(frame, 932, 0u);
    store<U32>(frame, 928, 393475u);
    store<U32>(frame, 964, 0u);
    store<U32>(frame, 960, 352u);
    store<U32>(frame, 954, 0u);
    store<U8>(frame, 953, 1u);
    store<U8>(frame, 952, 1u);
    store<U16>(frame, 936, 64767u);
    store<U16>(frame, 934, 64639u);
    store<U32>(frame, 944, 1092616192u);
    value1 = recordwriters526((frame + 928u), 5u);
    store<U32>(frame, 940, 1u);
    store<U8>(frame, 933, 0u);
    store<U8>(frame, 932, 1u);
    store<U8>(value1, 29, 87u);
    store<U64>(5718008u, 0, load<U64>(value1, 32));
    store<U64>(5717992u, 0, load<U64>(value1, 16));
    store<U64>(5717984u, 0, load<U64>(value1, 8));
    store<U64>(5717976u, 0, load<U64>(value1, 0));
    store<U64>(5718000u, 0, load<U64>(value1, 24));
    store<U32>(5718048u, 0, 353u);
    store<U32>(5718042u, 0, 1375731712u);
    store<U16>(5718040u, 0, 257u);
    store<U64>(5718028u, 0, 4611686022722355199ull);
    store<U16>(5718024u, 0, 64767u);
    store<U32>(5718020u, 0, 4236181760u);
    store<U32>(5718016u, 0, 376175u);
    store<U32>(5718052u, 0, 0u);
    store<U32>(5718036u, 0, 0u);
    store<U64>(frame, 904, 0ull);
    store<U32>(frame, 900, 4294967295u);
    store<U8>(frame, 893, 1u);
    store<U8>(frame, 892, 0u);
    store<U32>(frame, 888, 386385u);
    store<U32>(frame, 924, 0u);
    store<U32>(frame, 920, 354u);
    store<U32>(frame, 914, 0u);
    store<U8>(frame, 913, 1u);
    store<U8>(frame, 912, 1u);
    store<U16>(frame, 896, 64767u);
    store<U16>(frame, 894, 64639u);
    store<U32>(frame, 904, 1084227584u);
    value1 = recordwriters526((frame + 888u), 3u);
    store<U8>(value1, 29, 89u);
    store<U64>(5718056u, 0, load<U64>(value1, 0));
    store<U64>(5718088u, 0, load<U64>(value1, 32));
    store<U64>(5718080u, 0, load<U64>(value1, 24));
    store<U64>(5718072u, 0, load<U64>(value1, 16));
    store<U64>(5718064u, 0, load<U64>(value1, 8));
    store<U32>(5718128u, 0, 355u);
    store<U16>(5718120u, 0, 257u);
    store<U64>(5718108u, 0, 4611686022722355199ull);
    store<U16>(5718104u, 0, 64767u);
    store<U32>(5718100u, 0, 4236181504u);
    store<U32>(5718096u, 0, 378608u);
    store<U32>(5718132u, 0, 0u);
    store<U32>(5718122u, 0, 0u);
    store<U32>(5718116u, 0, 0u);
    store<U64>(frame, 864, 0ull);
    store<U32>(frame, 860, 4294967295u);
    store<U8>(frame, 853, 1u);
    store<U8>(frame, 852, 0u);
    store<U32>(frame, 848, 380243u);
    store<U32>(frame, 884, 0u);
    store<U32>(frame, 880, 356u);
    store<U32>(frame, 874, 0u);
    store<U8>(frame, 873, 1u);
    store<U8>(frame, 872, 1u);
    store<U16>(frame, 856, 64767u);
    store<U16>(frame, 854, 64639u);
    store<U32>(frame, 864, 1073741824u);
    value1 = recordwriters526((frame + 848u), 2u);
    store<U8>(value1, 20, 1u);
    store<U8>(frame, 853, 0u);
    store<U64>(5718136u, 0, load<U64>(value1, 0));
    store<U64>(5718144u, 0, load<U64>(value1, 8));
    store<U64>(5718152u, 0, load<U64>(value1, 16));
    store<U64>(5718160u, 0, load<U64>(value1, 24));
    store<U64>(5718168u, 0, load<U64>(value1, 32));
    store<U32>(5718208u, 0, 357u);
    store<U16>(5718200u, 0, 257u);
    store<U64>(5718188u, 0, 4539628428684427263ull);
    store<U16>(5718184u, 0, 64767u);
    store<U32>(5718180u, 0, 4236181505u);
    store<U32>(5718176u, 0, 378494u);
    store<U32>(5718212u, 0, 0u);
    store<U32>(5718202u, 0, 0u);
    store<U32>(5718196u, 0, 0u);
    store<U64>(frame, 824, 0ull);
    store<U32>(frame, 820, 4294967295u);
    store<U8>(frame, 813, 1u);
    store<U8>(frame, 812, 0u);
    store<U32>(frame, 808, 385172u);
    store<U32>(frame, 844, 0u);
    store<U32>(frame, 840, 358u);
    store<U32>(frame, 834, 0u);
    store<U8>(frame, 833, 1u);
    store<U8>(frame, 832, 1u);
    store<U16>(frame, 816, 64767u);
    store<U16>(frame, 814, 64639u);
    store<U32>(frame, 824, 1077936128u);
    value1 = recordwriters526((frame + 808u), 5u);
    store<U64>(5718216u, 0, load<U64>(value1, 0));
    store<U64>(5718248u, 0, load<U64>(value1, 32));
    store<U64>(5718240u, 0, load<U64>(value1, 24));
    store<U64>(5718232u, 0, load<U64>(value1, 16));
    store<U64>(5718224u, 0, load<U64>(value1, 8));
    store<U32>(5719088u, 0, 359u);
    store<U16>(5719080u, 0, 257u);
    store<U64>(5719068u, 0, 4629700421231837183ull);
    store<U16>(5719064u, 0, 64767u);
    store<U32>(5719060u, 0, 4236181760u);
    store<U32>(5719056u, 0, 371168u);
    store<U32>(5719048u, 0, 360u);
    store<U16>(5719040u, 0, 257u);
    store<U64>(5719028u, 0, 4611686022722355199ull);
    store<U16>(5719024u, 0, 64767u);
    store<U32>(5719020u, 0, 4236181760u);
    store<U32>(5719016u, 0, 363787u);
    store<U32>(5719008u, 0, 361u);
    store<U16>(5719000u, 0, 257u);
    store<U64>(5718988u, 0, 4575657225703391231ull);
    store<U16>(5718984u, 0, 64767u);
    store<U32>(5718980u, 0, 4236181760u);
    store<U32>(5718976u, 0, 384356u);
    store<U32>(5718968u, 0, 362u);
    store<U16>(5718960u, 0, 257u);
    store<U64>(5718948u, 0, 4647714819741319167ull);
    store<U16>(5718944u, 0, 64767u);
    store<U32>(5718940u, 0, 4236181760u);
    store<U32>(5718936u, 0, 398267u);
    store<U32>(5718928u, 0, 363u);
    store<U16>(5718920u, 0, 257u);
    store<U8>(5718916u, 0, 1u);
    store<U64>(5718908u, 0, 4629700421231837183ull);
    store<U16>(5718904u, 0, 64767u);
    store<U32>(5718900u, 0, 4236181760u);
    store<U32>(5718896u, 0, 388647u);
    store<U32>(5718888u, 0, 364u);
    store<U16>(5718880u, 0, 257u);
    store<U64>(5718868u, 0, 4611686022722355199ull);
    store<U16>(5718864u, 0, 64767u);
    store<U32>(5718860u, 0, 4236181504u);
    store<U32>(5718856u, 0, 370182u);
    store<U32>(5718848u, 0, 365u);
    store<U16>(5718840u, 0, 257u);
    store<U64>(5718828u, 0, 4647714819741319167ull);
    store<U16>(5718824u, 0, 64767u);
    store<U32>(5718820u, 0, 4236181760u);
    store<U32>(5718816u, 0, 378089u);
    store<U32>(5718808u, 0, 366u);
    store<U32>(5718802u, 0, 1409286144u);
    store<U16>(5718800u, 0, 257u);
    store<U64>(5718788u, 0, 4629700421231837183ull);
    store<U16>(5718784u, 0, 64767u);
    store<U32>(5718780u, 0, 4236181760u);
    store<U32>(5718776u, 0, 379981u);
    store<U32>(5718768u, 0, 367u);
    store<U16>(5718760u, 0, 257u);
    store<U64>(5718748u, 0, 4629700421231837183ull);
    store<U16>(5718744u, 0, 64767u);
    store<U32>(5718740u, 0, 4236181760u);
    store<U32>(5718736u, 0, 380591u);
    store<U32>(5718728u, 0, 368u);
    store<U16>(5718720u, 0, 1u);
    store<U64>(5718708u, 0, 4629700421231837183ull);
    store<U16>(5718704u, 0, 64767u);
    store<U32>(5718700u, 0, 4236181760u);
    store<U32>(5718696u, 0, 386149u);
    store<U32>(5718688u, 0, 369u);
    store<U32>(5718682u, 0, 65536u);
    store<U16>(5718680u, 0, 257u);
    store<U64>(5718668u, 0, 4629700421231837183ull);
    store<U16>(5718664u, 0, 64767u);
    store<U32>(5718660u, 0, 4236181760u);
    store<U32>(5718656u, 0, 381479u);
    store<U32>(5718648u, 0, 370u);
    store<U16>(5718640u, 0, 257u);
    store<U64>(5718628u, 0, 4611686022722355199ull);
    store<U16>(5718624u, 0, 64767u);
    store<U32>(5718620u, 0, 4236181760u);
    store<U32>(5718616u, 0, 386206u);
    store<U32>(5718608u, 0, 371u);
    store<U16>(5718600u, 0, 257u);
    store<U64>(5718588u, 0, 4629700421231837183ull);
    store<U16>(5718584u, 0, 64767u);
    store<U32>(5718580u, 0, 4236181760u);
    store<U32>(5718576u, 0, 395084u);
    store<U32>(5718568u, 0, 372u);
    store<U16>(5718560u, 0, 257u);
    store<U64>(5718548u, 0, 4611686022722355199ull);
    store<U16>(5718544u, 0, 64767u);
    store<U32>(5718540u, 0, 4236181760u);
    store<U32>(5718536u, 0, 370175u);
    store<U32>(5718528u, 0, 373u);
    store<U32>(5718522u, 0, 1392508928u);
    store<U16>(5718520u, 0, 257u);
    store<U64>(5718508u, 0, 4611686022722355199ull);
    store<U16>(5718504u, 0, 64767u);
    store<U32>(5718500u, 0, 4236181760u);
    store<U32>(5718496u, 0, 382286u);
    store<U32>(5718488u, 0, 374u);
    store<U16>(5718480u, 0, 1u);
    store<U64>(5718468u, 0, 4611686022722355199ull);
    store<U16>(5718464u, 0, 64767u);
    store<U32>(5718460u, 0, 4236181760u);
    store<U32>(5718456u, 0, 401838u);
    store<U32>(5718448u, 0, 375u);
    store<U16>(5718440u, 0, 257u);
    store<U64>(5718428u, 0, 4611686022722355199ull);
    store<U16>(5718424u, 0, 64767u);
    store<U32>(5718420u, 0, 4236181760u);
    store<U32>(5718416u, 0, 372247u);
    store<U32>(5718408u, 0, 376u);
    store<U16>(5718400u, 0, 257u);
    store<U64>(5718388u, 0, 4575657225703391231ull);
    store<U16>(5718384u, 0, 64766u);
    store<U32>(5718380u, 0, 4236115969u);
    store<U32>(5718376u, 0, 401563u);
    store<U32>(5718368u, 0, 377u);
    store<U16>(5718360u, 0, 257u);
    store<U64>(5718348u, 0, 4575657225703391231ull);
    store<U16>(5718344u, 0, 64766u);
    store<U32>(5718340u, 0, 4236115968u);
    store<U32>(5718336u, 0, 381522u);
    store<U32>(5718328u, 0, 378u);
    store<U16>(5718320u, 0, 257u);
    store<U64>(5718308u, 0, 4611686022722355199ull);
    store<U16>(5718304u, 0, 64767u);
    store<U32>(5718300u, 0, 4236181760u);
    store<U32>(5718296u, 0, 392717u);
    store<U32>(5718288u, 0, 379u);
    store<U16>(5718280u, 0, 257u);
    store<U64>(5718268u, 0, 4575657225703391231ull);
    store<U16>(5718264u, 0, 64766u);
    store<U32>(5718260u, 0, 4236116224u);
    store<U32>(5718256u, 0, 396917u);
    store<U8>(5718919u, 0, 0u);
    store<U16>(5718917u, 0, 0u);
    store<U32>(5719092u, 0, 0u);
    store<U32>(5719082u, 0, 0u);
    store<U32>(5719076u, 0, 0u);
    store<U32>(5719052u, 0, 0u);
    store<U32>(5719042u, 0, 0u);
    store<U32>(5719036u, 0, 0u);
    store<U32>(5719012u, 0, 0u);
    store<U32>(5719002u, 0, 0u);
    store<U32>(5718996u, 0, 0u);
    store<U32>(5718972u, 0, 0u);
    store<U32>(5718962u, 0, 0u);
    store<U32>(5718956u, 0, 0u);
    store<U32>(5718932u, 0, 0u);
    store<U32>(5718922u, 0, 0u);
    store<U32>(5718892u, 0, 0u);
    store<U32>(5718882u, 0, 0u);
    store<U32>(5718876u, 0, 0u);
    store<U32>(5718852u, 0, 0u);
    store<U32>(5718842u, 0, 0u);
    store<U32>(5718836u, 0, 0u);
    store<U32>(5718812u, 0, 0u);
    store<U32>(5718796u, 0, 0u);
    store<U32>(5718772u, 0, 0u);
    store<U32>(5718762u, 0, 0u);
    store<U32>(5718756u, 0, 0u);
    store<U32>(5718732u, 0, 0u);
    store<U32>(5718722u, 0, 0u);
    store<U32>(5718716u, 0, 0u);
    store<U32>(5718692u, 0, 0u);
    store<U32>(5718676u, 0, 0u);
    store<U32>(5718652u, 0, 0u);
    store<U32>(5718642u, 0, 0u);
    store<U32>(5718636u, 0, 0u);
    store<U32>(5718612u, 0, 0u);
    store<U32>(5718602u, 0, 0u);
    store<U32>(5718596u, 0, 0u);
    store<U32>(5718572u, 0, 0u);
    store<U32>(5718562u, 0, 0u);
    store<U32>(5718556u, 0, 0u);
    store<U32>(5718532u, 0, 0u);
    store<U32>(5718516u, 0, 0u);
    store<U32>(5718492u, 0, 0u);
    store<U32>(5718482u, 0, 0u);
    store<U32>(5718476u, 0, 0u);
    store<U32>(5718452u, 0, 0u);
    store<U32>(5718442u, 0, 0u);
    store<U32>(5718436u, 0, 0u);
    store<U32>(5718412u, 0, 0u);
    store<U32>(5718402u, 0, 0u);
    store<U32>(5718396u, 0, 0u);
    store<U32>(5718372u, 0, 0u);
    store<U32>(5718362u, 0, 0u);
    store<U32>(5718356u, 0, 0u);
    store<U32>(5718332u, 0, 0u);
    store<U32>(5718322u, 0, 0u);
    store<U32>(5718316u, 0, 0u);
    store<U32>(5718292u, 0, 0u);
    store<U32>(5718282u, 0, 0u);
    store<U32>(5718276u, 0, 0u);
    store<U64>(frame, 784, 0ull);
    store<U32>(frame, 780, 4294967295u);
    store<U8>(frame, 773, 1u);
    store<U8>(frame, 772, 0u);
    store<U32>(frame, 768, 373061u);
    store<U32>(frame, 804, 0u);
    store<U32>(frame, 800, 380u);
    store<U32>(frame, 794, 0u);
    store<U8>(frame, 793, 1u);
    store<U8>(frame, 792, 1u);
    store<U16>(frame, 776, 64767u);
    store<U16>(frame, 774, 64639u);
    store<U32>(frame, 784, 1084227584u);
    value1 = recordwriters526((frame + 768u), 6u);
    store<U8>(frame, 794, 1u);
    store<U8>(value1, 27, 1u);
    store<U64>(5719128u, 0, load<U64>(value1, 32));
    store<U64>(5719112u, 0, load<U64>(value1, 16));
    store<U64>(5719104u, 0, load<U64>(value1, 8));
    store<U64>(5719096u, 0, load<U64>(value1, 0));
    store<U64>(5719120u, 0, load<U64>(value1, 24));
    store<U32>(5719248u, 0, 381u);
    store<U16>(5719240u, 0, 257u);
    store<U64>(5719232u, 0, 0ull);
    store<U32>(5719228u, 0, 4294967295u);
    store<U16>(5719220u, 0, 256u);
    store<U32>(5719216u, 0, 383616u);
    store<U32>(5719208u, 0, 382u);
    store<U16>(5719200u, 0, 257u);
    store<U64>(5719188u, 0, 4629700421231837183ull);
    store<U16>(5719184u, 0, 64767u);
    store<U32>(5719180u, 0, 4236181504u);
    store<U32>(5719176u, 0, 385219u);
    store<U32>(5719168u, 0, 383u);
    store<U16>(5719160u, 0, 257u);
    store<U64>(5719148u, 0, 4656722018996060159ull);
    store<U16>(5719144u, 0, 64767u);
    store<U32>(5719140u, 0, 4236181505u);
    store<U32>(5719136u, 0, 401277u);
    store<U32>(5719252u, 0, 0u);
    store<U32>(5719242u, 0, 0u);
    store<U32>(5719212u, 0, 0u);
    store<U32>(5719202u, 0, 0u);
    store<U32>(5719196u, 0, 0u);
    store<U32>(5719172u, 0, 0u);
    store<U32>(5719162u, 0, 0u);
    store<U32>(5719156u, 0, 0u);
    store<U32>(5719288u, 0, 384u);
    store<U16>(5719280u, 0, 257u);
    store<U64>(5719272u, 0, 0ull);
    store<U32>(5719268u, 0, 4294967295u);
    store<U16>(5719260u, 0, 256u);
    store<U32>(5719256u, 0, 381193u);
    store<U32>(5719222u, 0, 4244634751u);
    store<U32>(5719262u, 0, 4244634751u);
    store<U32>(5719292u, 0, 0u);
    store<U32>(5719282u, 0, 0u);
    store<U64>(frame, 744, 0ull);
    store<U32>(frame, 740, 4294967295u);
    store<U8>(frame, 733, 1u);
    store<U8>(frame, 732, 0u);
    store<U32>(frame, 728, 398707u);
    store<U32>(frame, 764, 0u);
    store<U32>(frame, 760, 385u);
    store<U32>(frame, 754, 0u);
    store<U8>(frame, 753, 1u);
    store<U8>(frame, 752, 1u);
    store<U16>(frame, 736, 64767u);
    store<U16>(frame, 734, 64639u);
    store<U32>(frame, 744, 1073741824u);
    value1 = recordwriters526((frame + 728u), 2u);
    store<U64>(5719296u, 0, load<U64>(value1, 0));
    store<U64>(5719328u, 0, load<U64>(value1, 32));
    store<U64>(5719320u, 0, load<U64>(value1, 24));
    store<U64>(5719312u, 0, load<U64>(value1, 16));
    store<U64>(5719304u, 0, load<U64>(value1, 8));
    store<U64>(frame, 704, 0ull);
    store<U32>(frame, 700, 4294967295u);
    store<U8>(frame, 693, 1u);
    store<U8>(frame, 692, 0u);
    store<U32>(frame, 688, 382580u);
    store<U32>(frame, 724, 0u);
    store<U32>(frame, 720, 386u);
    store<U32>(frame, 714, 0u);
    store<U8>(frame, 713, 1u);
    store<U8>(frame, 712, 1u);
    store<U16>(frame, 696, 64767u);
    store<U16>(frame, 694, 64639u);
    store<U32>(frame, 704, 1092616192u);
    value1 = recordwriters526((frame + 688u), 6u);
    store<U8>(frame, 713, 0u);
    store<U8>(frame, 693, 0u);
    store<U64>(5719336u, 0, load<U64>(value1, 0));
    store<U64>(5719344u, 0, load<U64>(value1, 8));
    store<U64>(5719352u, 0, load<U64>(value1, 16));
    store<U64>(5719360u, 0, load<U64>(value1, 24));
    store<U64>(5719368u, 0, load<U64>(value1, 32));
    store<U32>(5719448u, 0, 387u);
    store<U16>(5719440u, 0, 257u);
    store<U64>(5719428u, 0, 4611686022722355199ull);
    store<U16>(5719424u, 0, 64767u);
    store<U32>(5719420u, 0, 4236181760u);
    store<U32>(5719416u, 0, 373069u);
    store<U32>(5719408u, 0, 388u);
    store<U16>(5719400u, 0, 257u);
    store<U64>(5719388u, 0, 4575657225703391231ull);
    store<U16>(5719384u, 0, 64766u);
    store<U32>(5719380u, 0, 4236116224u);
    store<U32>(5719376u, 0, 370920u);
    store<U32>(5719452u, 0, 0u);
    store<U32>(5719442u, 0, 0u);
    store<U32>(5719436u, 0, 0u);
    store<U32>(5719412u, 0, 0u);
    store<U32>(5719402u, 0, 0u);
    store<U32>(5719396u, 0, 0u);
    store<U64>(frame, 664, 0ull);
    store<U32>(frame, 660, 4294967295u);
    store<U8>(frame, 653, 1u);
    store<U8>(frame, 652, 0u);
    store<U32>(frame, 648, 382678u);
    store<U32>(frame, 684, 0u);
    store<U32>(frame, 680, 389u);
    store<U32>(frame, 674, 0u);
    store<U8>(frame, 673, 1u);
    store<U8>(frame, 672, 1u);
    store<U16>(frame, 656, 64767u);
    store<U16>(frame, 654, 64639u);
    store<U32>(frame, 664, 1084227584u);
    value1 = recordwriters526((frame + 648u), 6u);
    store<U8>(frame, 672, 0u);
    store<U8>(frame, 653, 0u);
    store<U8>(frame, 652, 1u);
    store<U8>(frame, 656, (U32(load<U8>(frame, 656)) & 128u));
    value2 = load<U64>(value1, 32);
    value3 = load<U64>(value1, 24);
    value4 = load<U64>(value1, 16);
    value5 = load<U64>(value1, 8);
    value6 = load<U64>(value1, 0);
    store<U8>(5719518u, 0, 1u);
    store<U64>(5719456u, 0, value6);
    store<U64>(5719464u, 0, value5);
    store<U64>(5719472u, 0, value4);
    store<U64>(5719480u, 0, value3);
    store<U64>(5719488u, 0, value2);
    store<U32>(5719728u, 0, 390u);
    store<U16>(5719720u, 0, 257u);
    store<U32>(5719716u, 0, 16777216u);
    store<U64>(5719708u, 0, 4611686022722355199ull);
    store<U16>(5719704u, 0, 64767u);
    store<U32>(5719700u, 0, 4236181760u);
    store<U32>(5719696u, 0, 372253u);
    store<U32>(5719688u, 0, 391u);
    store<U16>(5719680u, 0, 257u);
    store<U32>(5719676u, 0, 16777216u);
    store<U64>(5719668u, 0, 4629700421231837183ull);
    store<U16>(5719664u, 0, 64766u);
    store<U32>(5719660u, 0, 4236116224u);
    store<U32>(5719656u, 0, 393142u);
    store<U32>(5719648u, 0, 392u);
    store<U16>(5719640u, 0, 257u);
    store<U32>(5719636u, 0, 16777216u);
    store<U64>(5719628u, 0, 4647714819741319167ull);
    store<U16>(5719624u, 0, 64767u);
    store<U32>(5719620u, 0, 4236181760u);
    store<U32>(5719616u, 0, 379995u);
    store<U32>(5719608u, 0, 393u);
    store<U16>(5719600u, 0, 257u);
    store<U32>(5719596u, 0, 16777216u);
    store<U64>(5719588u, 0, 4611686022722355199ull);
    store<U16>(5719584u, 0, 64767u);
    store<U32>(5719580u, 0, 4236181760u);
    store<U32>(5719576u, 0, 382280u);
    store<U32>(5719568u, 0, 394u);
    store<U16>(5719560u, 0, 257u);
    store<U32>(5719556u, 0, 16777216u);
    store<U64>(5719548u, 0, 4611686022722355199ull);
    store<U16>(5719544u, 0, 64767u);
    store<U32>(5719540u, 0, 4236181760u);
    store<U32>(5719536u, 0, 375760u);
    store<U32>(5719528u, 0, 395u);
    store<U8>(5719521u, 0, 1u);
    store<U16>(5719519u, 0, 257u);
    store<U64>(5719508u, 0, 4629700421231837183ull);
    store<U16>(5719504u, 0, 64767u);
    store<U32>(5719500u, 0, 4236181760u);
    store<U32>(5719496u, 0, 401653u);
    store<U16>(5719516u, 0, 0u);
    store<U32>(5719732u, 0, 0u);
    store<U32>(5719722u, 0, 0u);
    store<U32>(5719692u, 0, 0u);
    store<U32>(5719682u, 0, 0u);
    store<U32>(5719652u, 0, 0u);
    store<U32>(5719642u, 0, 0u);
    store<U32>(5719612u, 0, 0u);
    store<U32>(5719602u, 0, 0u);
    store<U32>(5719572u, 0, 0u);
    store<U32>(5719562u, 0, 0u);
    store<U32>(5719532u, 0, 0u);
    store<U32>(5719522u, 0, 0u);
    store<U64>(frame, 624, 72057594037927936ull);
    store<U32>(frame, 620, 4294967295u);
    store<U8>(frame, 613, 1u);
    store<U8>(frame, 612, 0u);
    store<U32>(frame, 608, 393485u);
    store<U32>(frame, 644, 0u);
    store<U32>(frame, 640, 396u);
    store<U32>(frame, 634, 0u);
    store<U8>(frame, 633, 1u);
    store<U8>(frame, 632, 1u);
    store<U16>(frame, 616, 64767u);
    store<U16>(frame, 614, 64639u);
    store<U32>(frame, 624, 1092616192u);
    value1 = recordwriters526((frame + 608u), 5u);
    store<U32>(frame, 620, 1u);
    store<U8>(frame, 613, 0u);
    store<U8>(frame, 612, 1u);
    store<U64>(5719736u, 0, load<U64>(value1, 0));
    store<U64>(5719744u, 0, load<U64>(value1, 8));
    store<U64>(5719752u, 0, load<U64>(value1, 16));
    store<U64>(5719760u, 0, load<U64>(value1, 24));
    store<U64>(5719768u, 0, load<U64>(value1, 32));
    store<U32>(5719808u, 0, 397u);
    store<U16>(5719800u, 0, 257u);
    store<U32>(5719796u, 0, 16777216u);
    store<U64>(5719788u, 0, 4575657225703391231ull);
    store<U16>(5719784u, 0, 64766u);
    store<U32>(5719780u, 0, 4236116224u);
    store<U32>(5719776u, 0, 396487u);
    store<U32>(5719812u, 0, 0u);
    store<U32>(5719802u, 0, 0u);
    store<U64>(frame, 584, 72057594037927936ull);
    store<U32>(frame, 580, 4294967295u);
    store<U8>(frame, 573, 1u);
    store<U8>(frame, 572, 0u);
    store<U32>(frame, 568, 386379u);
    store<U32>(frame, 604, 0u);
    store<U32>(frame, 600, 398u);
    store<U32>(frame, 594, 0u);
    store<U8>(frame, 593, 1u);
    store<U8>(frame, 592, 1u);
    store<U16>(frame, 576, 64767u);
    store<U16>(frame, 574, 64639u);
    store<U32>(frame, 584, 1084227584u);
    value1 = recordwriters526((frame + 568u), 3u);
    store<U64>(5719816u, 0, load<U64>(value1, 0));
    value2 = load<U64>(value1, 8);
    value3 = load<U64>(value1, 16);
    value4 = load<U64>(value1, 24);
    value5 = load<U64>(value1, 32);
    store<U8>(5719919u, 0, 1u);
    store<U64>(5719848u, 0, value5);
    store<U64>(5719840u, 0, value4);
    store<U64>(5719832u, 0, value3);
    store<U64>(5719824u, 0, value2);
    store<U32>(5719968u, 0, 399u);
    store<U16>(5719960u, 0, 257u);
    store<U64>(5719948u, 0, 4656722018996060159ull);
    store<U16>(5719944u, 0, 64713u);
    store<U32>(5719940u, 0, 4232642560u);
    store<U32>(5719936u, 0, 380605u);
    store<U32>(5719928u, 0, 400u);
    store<U16>(5719920u, 0, 257u);
    store<U8>(5719916u, 0, 1u);
    store<U64>(5719908u, 0, 4629700421231837183ull);
    store<U16>(5719904u, 0, 64767u);
    store<U32>(5719900u, 0, 4236181504u);
    store<U32>(5719896u, 0, 396611u);
    store<U32>(5719888u, 0, 401u);
    store<U16>(5719880u, 0, 257u);
    store<U64>(5719868u, 0, 4629700421231837183ull);
    store<U16>(5719864u, 0, 64767u);
    store<U32>(5719860u, 0, 4236181760u);
    store<U32>(5719856u, 0, 385912u);
    store<U16>(5719917u, 0, 0u);
    store<U32>(5719972u, 0, 0u);
    store<U32>(5719962u, 0, 0u);
    store<U32>(5719956u, 0, 0u);
    store<U32>(5719932u, 0, 0u);
    store<U32>(5719922u, 0, 0u);
    store<U32>(5719892u, 0, 0u);
    store<U32>(5719882u, 0, 0u);
    store<U32>(5719876u, 0, 0u);
    store<U64>(frame, 544, 0ull);
    store<U32>(frame, 540, 4294967295u);
    store<U8>(frame, 533, 1u);
    store<U8>(frame, 532, 0u);
    store<U32>(frame, 528, 401557u);
    store<U32>(frame, 564, 0u);
    store<U32>(frame, 560, 402u);
    store<U32>(frame, 554, 0u);
    store<U8>(frame, 553, 1u);
    store<U8>(frame, 552, 0u);
    store<U16>(frame, 536, 64767u);
    store<U16>(frame, 534, 64639u);
    store<U32>(frame, 544, 1106247680u);
    value1 = recordwriters526((frame + 528u), 6u);
    store<U64>(5719976u, 0, load<U64>(value1, 0));
    store<U64>(5720008u, 0, load<U64>(value1, 32));
    store<U64>(5720000u, 0, load<U64>(value1, 24));
    store<U64>(5719992u, 0, load<U64>(value1, 16));
    store<U64>(5719984u, 0, load<U64>(value1, 8));
    store<U64>(frame, 504, 0ull);
    store<U32>(frame, 500, 4294967295u);
    store<U8>(frame, 493, 1u);
    store<U8>(frame, 492, 0u);
    store<U32>(frame, 488, 378480u);
    store<U32>(frame, 524, 0u);
    store<U32>(frame, 520, 403u);
    store<U32>(frame, 514, 0u);
    store<U8>(frame, 513, 1u);
    store<U8>(frame, 512, 1u);
    store<U16>(frame, 496, 64767u);
    store<U16>(frame, 494, 64639u);
    store<U32>(frame, 504, 1065353216u);
    value1 = recordwriters526((frame + 488u), 5u);
    store<U64>(5720016u, 0, load<U64>(value1, 0));
    store<U64>(5720048u, 0, load<U64>(value1, 32));
    store<U64>(5720040u, 0, load<U64>(value1, 24));
    store<U64>(5720032u, 0, load<U64>(value1, 16));
    store<U64>(5720024u, 0, load<U64>(value1, 8));
    store<U64>(frame, 464, 0ull);
    store<U32>(frame, 460, 4294967295u);
    store<U8>(frame, 453, 1u);
    store<U8>(frame, 452, 0u);
    store<U32>(frame, 448, 396501u);
    store<U32>(frame, 484, 0u);
    store<U32>(frame, 480, 404u);
    store<U32>(frame, 474, 0u);
    store<U8>(frame, 473, 1u);
    store<U8>(frame, 472, 1u);
    store<U16>(frame, 456, 64767u);
    store<U16>(frame, 454, 64639u);
    store<U32>(frame, 464, 1073741824u);
    value1 = recordwriters526((frame + 448u), 5u);
    store<U8>(value1, 28, 1u);
    store<U8>(value1, 29, 88u);
    store<U64>(5720056u, 0, load<U64>(value1, 0));
    store<U64>(5720088u, 0, load<U64>(value1, 32));
    store<U64>(5720080u, 0, load<U64>(value1, 24));
    store<U64>(5720072u, 0, load<U64>(value1, 16));
    store<U64>(5720064u, 0, load<U64>(value1, 8));
    store<U64>(frame, 424, 0ull);
    store<U32>(frame, 420, 4294967295u);
    store<U8>(frame, 413, 1u);
    store<U8>(frame, 412, 0u);
    store<U32>(frame, 408, 365010u);
    store<U32>(frame, 444, 0u);
    store<U32>(frame, 440, 405u);
    store<U32>(frame, 434, 0u);
    store<U8>(frame, 433, 1u);
    store<U8>(frame, 432, 1u);
    store<U16>(frame, 416, 64767u);
    store<U16>(frame, 414, 64639u);
    store<U32>(frame, 424, 1073741824u);
    value1 = recordwriters526((frame + 408u), 2u);
    store<U8>(frame, 413, 0u);
    store<U8>(frame, 433, 0u);
    store<U64>(5720096u, 0, load<U64>(value1, 0));
    store<U64>(5720104u, 0, load<U64>(value1, 8));
    store<U64>(5720112u, 0, load<U64>(value1, 16));
    store<U64>(5720120u, 0, load<U64>(value1, 24));
    store<U64>(5720128u, 0, load<U64>(value1, 32));
    store<U64>(frame, 384, 0ull);
    store<U32>(frame, 380, 4294967295u);
    store<U8>(frame, 373, 1u);
    store<U8>(frame, 372, 0u);
    store<U32>(frame, 368, 393120u);
    store<U32>(frame, 404, 0u);
    store<U32>(frame, 400, 406u);
    store<U32>(frame, 394, 0u);
    store<U8>(frame, 393, 1u);
    store<U8>(frame, 392, 1u);
    store<U16>(frame, 376, 64767u);
    store<U16>(frame, 374, 64639u);
    store<U32>(frame, 384, 1092616192u);
    value1 = recordwriters526((frame + 368u), 6u);
    store<U8>(value1, 29, 85u);
    store<U64>(5720136u, 0, load<U64>(value1, 0));
    store<U64>(5720168u, 0, load<U64>(value1, 32));
    store<U64>(5720160u, 0, load<U64>(value1, 24));
    store<U64>(5720152u, 0, load<U64>(value1, 16));
    store<U64>(5720144u, 0, load<U64>(value1, 8));
    store<U32>(5720208u, 0, 407u);
    store<U16>(5720200u, 0, 257u);
    store<U64>(5720188u, 0, 4611686022722355199ull);
    store<U16>(5720184u, 0, 64767u);
    store<U32>(5720180u, 0, 4236181760u);
    store<U32>(5720176u, 0, 391900u);
    store<U32>(5720212u, 0, 0u);
    store<U32>(5720202u, 0, 0u);
    store<U32>(5720196u, 0, 0u);
    store<U64>(frame, 344, 0ull);
    store<U32>(frame, 340, 4294967295u);
    store<U8>(frame, 332, 0u);
    store<U32>(frame, 328, 402157u);
    store<U32>(frame, 364, 0u);
    store<U32>(frame, 360, 408u);
    store<U32>(frame, 354, 0u);
    store<U8>(frame, 353, 1u);
    store<U8>(frame, 352, 1u);
    store<U16>(frame, 336, 64767u);
    store<U16>(frame, 334, 64639u);
    store<U8>(frame, 333, 0u);
    store<U32>(frame, 344, 1077936128u);
    value1 = recordwriters526((frame + 328u), 4u);
    store<U64>(5720216u, 0, load<U64>(value1, 0));
    store<U64>(5720248u, 0, load<U64>(value1, 32));
    store<U64>(5720240u, 0, load<U64>(value1, 24));
    store<U64>(5720232u, 0, load<U64>(value1, 16));
    store<U64>(5720224u, 0, load<U64>(value1, 8));
    store<U64>(frame, 304, 0ull);
    store<U32>(frame, 300, 4294967295u);
    store<U32>(frame, 288, 398543u);
    store<U32>(frame, 324, 0u);
    store<U32>(frame, 320, 409u);
    store<U32>(frame, 314, 0u);
    store<U8>(frame, 313, 1u);
    store<U8>(frame, 312, 1u);
    store<U16>(frame, 296, 64767u);
    store<U16>(frame, 294, 64639u);
    store<U8>(frame, 293, 0u);
    store<U8>(frame, 292, 1u);
    store<U32>(frame, 304, 1073741824u);
    value1 = recordwriters526((frame + 288u), 2u);
    store<U32>(frame, 300, 1u);
    store<U64>(5720256u, 0, load<U64>(value1, 0));
    store<U64>(5720264u, 0, load<U64>(value1, 8));
    store<U64>(5720272u, 0, load<U64>(value1, 16));
    store<U64>(5720280u, 0, load<U64>(value1, 24));
    store<U64>(5720288u, 0, load<U64>(value1, 32));
    store<U32>(5720368u, 0, 410u);
    store<U16>(5720360u, 0, 257u);
    store<U64>(5720348u, 0, 4611686022722355199ull);
    store<U16>(5720344u, 0, 64767u);
    store<U32>(5720340u, 0, 4236181760u);
    store<U32>(5720336u, 0, 381526u);
    store<U32>(5720328u, 0, 411u);
    store<U32>(5720322u, 0, 65536u);
    store<U16>(5720320u, 0, 257u);
    store<U64>(5720308u, 0, 4629700421231837183ull);
    store<U16>(5720304u, 0, 64767u);
    store<U32>(5720300u, 0, 4236181760u);
    store<U32>(5720296u, 0, 378826u);
    store<U32>(5720372u, 0, 0u);
    store<U32>(5720362u, 0, 0u);
    store<U32>(5720356u, 0, 0u);
    store<U32>(5720332u, 0, 0u);
    store<U32>(5720316u, 0, 0u);
    store<U64>(frame, 264, 0ull);
    store<U32>(frame, 260, 4294967295u);
    store<U32>(frame, 248, 397651u);
    store<U32>(frame, 284, 0u);
    store<U32>(frame, 280, 412u);
    store<U32>(frame, 274, 0u);
    store<U8>(frame, 273, 1u);
    store<U8>(frame, 272, 1u);
    store<U16>(frame, 256, 64767u);
    store<U16>(frame, 254, 64639u);
    store<U8>(frame, 253, 0u);
    store<U8>(frame, 252, 1u);
    store<U32>(frame, 264, 1082130432u);
    value1 = recordwriters526((frame + 248u), 5u);
    store<U8>(frame, 272, 0u);
    store<U32>(frame, 260, 1u);
    store<U64>(5720376u, 0, load<U64>(value1, 0));
    store<U64>(5720384u, 0, load<U64>(value1, 8));
    store<U64>(5720392u, 0, load<U64>(value1, 16));
    store<U64>(5720400u, 0, load<U64>(value1, 24));
    store<U64>(5720408u, 0, load<U64>(value1, 32));
    store<U32>(frame, 244, 0u);
    store<U32>(frame, 240, 413u);
    store<U32>(frame, 234, 0u);
    store<U8>(frame, 233, 1u);
    store<U8>(frame, 232, 1u);
    store<U64>(frame, 224, 0ull);
    store<U32>(frame, 220, 4294967295u);
    store<U32>(frame, 208, 381761u);
    store<U16>(frame, 216, 64767u);
    store<U16>(frame, 214, 64639u);
    store<U8>(frame, 213, 0u);
    store<U8>(frame, 212, 1u);
    value1 = recordwriters526((frame + 208u), 9u);
    store<U8>((value1 + 7u), 0u, (U32(load<U8>(value1, 7)) | 2u));
    store<U32>(frame, 244, 5716252u);
    store<U64>(5720416u, 0, load<U64>(value1, 0));
    store<U64>(5720424u, 0, load<U64>(value1, 8));
    store<U64>(5720432u, 0, load<U64>(value1, 16));
    store<U64>(5720440u, 0, load<U64>(value1, 24));
    store<U64>(5720448u, 0, load<U64>(value1, 32));
    store<U32>(5720528u, 0, 414u);
    store<U16>(5720520u, 0, 257u);
    store<U64>(5720508u, 0, 4611686022722355199ull);
    store<U16>(5720504u, 0, 64767u);
    store<U32>(5720500u, 0, 4236181760u);
    store<U32>(5720496u, 0, 396554u);
    store<U32>(5720488u, 0, 415u);
    store<U16>(5720480u, 0, 257u);
    store<U64>(5720468u, 0, 4611686022722355199ull);
    store<U16>(5720464u, 0, 64766u);
    store<U32>(5720460u, 0, 4236116224u);
    store<U32>(5720456u, 0, 384713u);
    store<U32>(5720532u, 0, 0u);
    store<U32>(5720522u, 0, 0u);
    store<U32>(5720516u, 0, 0u);
    store<U32>(5720492u, 0, 0u);
    store<U32>(5720482u, 0, 0u);
    store<U32>(5720476u, 0, 0u);
    store<U64>(frame, 184, 0ull);
    store<U32>(frame, 180, 4294967295u);
    store<U8>(frame, 173, 1u);
    store<U8>(frame, 172, 0u);
    store<U32>(frame, 168, 401861u);
    store<U32>(frame, 204, 0u);
    store<U32>(frame, 200, 416u);
    store<U32>(frame, 194, 0u);
    store<U8>(frame, 193, 1u);
    store<U8>(frame, 192, 1u);
    store<U16>(frame, 176, 64767u);
    store<U16>(frame, 174, 64639u);
    store<U32>(frame, 184, 1073741824u);
    value1 = recordwriters526((frame + 168u), 2u);
    store<U64>(5720536u, 0, load<U64>(value1, 0));
    store<U64>(5720568u, 0, load<U64>(value1, 32));
    store<U64>(5720560u, 0, load<U64>(value1, 24));
    store<U64>(5720552u, 0, load<U64>(value1, 16));
    store<U64>(5720544u, 0, load<U64>(value1, 8));
    store<U32>(frame, 164, 0u);
    store<U32>(frame, 160, 417u);
    store<U32>(frame, 154, 0u);
    store<U8>(frame, 153, 1u);
    store<U8>(frame, 152, 1u);
    store<U64>(frame, 144, 0ull);
    store<U32>(frame, 140, 4294967295u);
    store<U8>(frame, 133, 1u);
    store<U8>(frame, 132, 0u);
    store<U32>(frame, 128, 398257u);
    store<U16>(frame, 136, 64767u);
    store<U16>(frame, 134, 64639u);
    value1 = recordwriters526((frame + 128u), 7u);
    store<U8>(frame, 152, 0u);
    store<U8>(frame, 133, 0u);
    store<U8>(frame, 132, 1u);
    store<U8>(frame, 134, (U32(load<U8>(frame, 134)) | 128u));
    store<U64>(5720576u, 0, load<U64>(value1, 0));
    store<U64>(5720584u, 0, load<U64>(value1, 8));
    store<U64>(5720592u, 0, load<U64>(value1, 16));
    store<U64>(5720600u, 0, load<U64>(value1, 24));
    store<U64>(5720608u, 0, load<U64>(value1, 32));
    store<U64>(frame, 104, 0ull);
    store<U32>(frame, 100, 4294967295u);
    store<U8>(frame, 93, 1u);
    store<U8>(frame, 92, 0u);
    store<U32>(frame, 88, 397892u);
    store<U32>(frame, 124, 0u);
    store<U32>(frame, 120, 418u);
    store<U32>(frame, 114, 0u);
    store<U8>(frame, 113, 1u);
    store<U8>(frame, 112, 1u);
    store<U16>(frame, 96, 64767u);
    store<U16>(frame, 94, 64639u);
    store<U32>(frame, 104, 1092616192u);
    value1 = recordwriters526((frame + 88u), 5u);
    store<U64>(5720616u, 0, load<U64>(value1, 0));
    store<U64>(5720648u, 0, load<U64>(value1, 32));
    store<U64>(5720640u, 0, load<U64>(value1, 24));
    store<U64>(5720632u, 0, load<U64>(value1, 16));
    store<U64>(5720624u, 0, load<U64>(value1, 8));
    store<U32>(5720808u, 0, 419u);
    store<U16>(5720800u, 0, 257u);
    store<U64>(5720788u, 0, 4575657225703391231ull);
    store<U16>(5720784u, 0, 64767u);
    store<U32>(5720780u, 0, 4236181760u);
    store<U32>(5720776u, 0, 385155u);
    store<U32>(5720768u, 0, 420u);
    store<U16>(5720760u, 0, 257u);
    store<U64>(5720748u, 0, 4575657225703391231ull);
    store<U16>(5720744u, 0, 64767u);
    store<U32>(5720740u, 0, 4236181760u);
    store<U32>(5720736u, 0, 387816u);
    store<U32>(5720728u, 0, 421u);
    store<U16>(5720720u, 0, 257u);
    store<U64>(5720708u, 0, 4575657225703391231ull);
    store<U16>(5720704u, 0, 64767u);
    store<U32>(5720700u, 0, 4236181760u);
    store<U32>(5720696u, 0, 369729u);
    store<U32>(5720688u, 0, 422u);
    store<U32>(5720682u, 0, 65536u);
    store<U16>(5720680u, 0, 257u);
    store<U64>(5720668u, 0, 4575657225703391231ull);
    store<U16>(5720664u, 0, 64767u);
    store<U32>(5720660u, 0, 4236181760u);
    store<U32>(5720656u, 0, 364848u);
    store<U32>(5720812u, 0, 0u);
    store<U32>(5720802u, 0, 0u);
    store<U32>(5720796u, 0, 0u);
    store<U32>(5720772u, 0, 0u);
    store<U32>(5720762u, 0, 0u);
    store<U32>(5720756u, 0, 0u);
    store<U32>(5720732u, 0, 0u);
    store<U32>(5720722u, 0, 0u);
    store<U32>(5720716u, 0, 0u);
    store<U32>(5720692u, 0, 0u);
    store<U32>(5720676u, 0, 0u);
    store<U64>(frame, 64, 0ull);
    store<U32>(frame, 60, 4294967295u);
    store<U8>(frame, 53, 1u);
    store<U8>(frame, 52, 0u);
    store<U32>(frame, 48, 393132u);
    store<U32>(frame, 84, 0u);
    store<U32>(frame, 80, 423u);
    store<U32>(frame, 74, 0u);
    store<U8>(frame, 73, 1u);
    store<U8>(frame, 72, 1u);
    store<U16>(frame, 56, 64767u);
    store<U16>(frame, 54, 64639u);
    store<U32>(frame, 64, 1082130432u);
    value1 = recordwriters526((frame + 48u), 5u);
    store<U8>(value1, 29, 85u);
    store<U64>(5720816u, 0, load<U64>(value1, 0));
    store<U64>(5720848u, 0, load<U64>(value1, 32));
    store<U64>(5720840u, 0, load<U64>(value1, 24));
    store<U64>(5720832u, 0, load<U64>(value1, 16));
    store<U64>(5720824u, 0, load<U64>(value1, 8));
    store<U32>(5720968u, 0, 424u);
    store<U16>(5720960u, 0, 257u);
    store<U64>(5720948u, 0, 4611686022722355199ull);
    store<U16>(5720944u, 0, 64767u);
    store<U32>(5720940u, 0, 4236181760u);
    store<U32>(5720936u, 0, 384374u);
    store<U32>(5720928u, 0, 425u);
    store<U16>(5720920u, 0, 257u);
    store<U64>(5720908u, 0, 4575657225703391231ull);
    store<U16>(5720904u, 0, 64767u);
    store<U32>(5720900u, 0, 4236181505u);
    store<U32>(5720896u, 0, 375705u);
    store<U32>(5720888u, 0, 426u);
    store<U16>(5720880u, 0, 256u);
    store<U64>(5720872u, 0, 0ull);
    store<U32>(5720868u, 0, 4294967295u);
    store<U16>(5720864u, 0, 64767u);
    store<U32>(5720860u, 0, 4236181505u);
    store<U32>(5720856u, 0, 378736u);
    store<U32>(5720972u, 0, 0u);
    store<U32>(5720962u, 0, 0u);
    store<U32>(5720956u, 0, 0u);
    store<U32>(5720932u, 0, 0u);
    store<U32>(5720922u, 0, 0u);
    store<U32>(5720916u, 0, 0u);
    store<U32>(5720892u, 0, 0u);
    store<U32>(5720882u, 0, 0u);
    store<U32>(frame, 44, 0u);
    store<U32>(frame, 40, 427u);
    store<U32>(frame, 34, 0u);
    store<U8>(frame, 33, 1u);
    store<U8>(frame, 32, 1u);
    store<U64>(frame, 24, 0ull);
    store<U32>(frame, 20, 4294967295u);
    store<U32>(frame, 8, 381746u);
    store<U16>(frame, 16, 64767u);
    store<U16>(frame, 14, 64639u);
    store<U8>(frame, 13, 0u);
    store<U8>(frame, 12, 1u);
    value1 = recordwriters526((frame + 8u), 9u);
    store<U32>(frame, 44, 5716252u);
    store<U64>(5720976u, 0, load<U64>(value1, 0));
    store<U64>(5720984u, 0, load<U64>(value1, 8));
    store<U64>(5720992u, 0, load<U64>(value1, 16));
    store<U64>(5721000u, 0, load<U64>(value1, 24));
    store<U64>(5721008u, 0, load<U64>(value1, 32));
    store<U8>(5721016u, 0, 1u);
branch2:;
    clientmem::popframe(frame, 1248);
}

// 原函式 468
U32 pushevent(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 rootvalue;
    F32 value20 = 0, value21 = 0, value22 = 0, value23 = 0, real0, real1;
    F32 real2;
    F64 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F64 value30 = 0, value31 = 0;
    U64 value32 = 0, value33 = 0;
    frame = clientmem::pushframe(576);
    store<U32>(input, 4, recordwriters772());
    value4 = load<U32>(6564536u, 0);
    word0 = value4;
    value5 = load<U32>(6564532u, 0);
    word1 = value5;
    if (U32(!word0) & U32(S32(word1) <= 0)) goto done3;
    if (value4) {
        word0 = load<U32>(6564540u, 0);
        if (!reinterpret_cast<U32(*)(U32, U32)>(value4)(word0, input)) goto done2;
        value5 = load<U32>(6564532u, 0);
    }
    if (S32(value5) <= 0) goto done3;
    store<U8>(6564548u, 0, 1u);
    value2 = load<U32>(6564528u, 0);
    if (value5 != 1u) {
        value10 = value5 & 1u;
        value5 = value5 & 4294967294u;
        do {
            value4 = value2 + (value1 * 12u);
            if (!load<U32>(value4, 8)) {
                word0 = load<U32>(value4, 4);
                word2 = load<U32>(value4, 0);
                word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, input);
                value2 = load<U32>(6564528u, 0);
            }
            value4 = value2 + ((value1 | 1u) * 12u);
            if (!load<U32>(value4, 8)) {
                word0 = load<U32>(value4, 4);
                word2 = load<U32>(value4, 0);
                word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, input);
                value2 = load<U32>(6564528u, 0);
            }
            value1 = value1 + 2u;
            word0 = value1;
        } while (word0 != value5);
        if (!value10) goto done5;
    }
    value1 = value2 + (value1 * 12u);
    word0 = value1;
    if (load<U32>(word0, 8)) goto done5;
    word0 = load<U32>(value1, 4);
    word2 = load<U32>(value1, 0);
    word0 = reinterpret_cast<U32(*)(U32, U32)>(word2)(word0, input);
    value2 = load<U32>(6564528u, 0);
done5:;
    store<U8>(6564548u, 0, 0u);
    if (!load<U8>(6564552u, 0)) goto done3;
    value1 = load<U32>(6564532u, 0);
    if (value1) {
        do {
            value4 = value1;
            value1 = value4 - 1u;
            value5 = value2 + (value1 * 12u);
            word0 = value5;
            if (!load<U32>(word0, 8)) goto done12;
            value10 = load<U32>(6564532u, 0);
            value7 = value10 - 1u;
            store<U32>(6564532u, 0, value7);
            if (S32(value4) >= S32(value10)) goto done12;
            word0 = buffers447(value5, (value2 + (value4 * 12u)), ((value7 - value1) * 12u));
            value2 = load<U32>(6564528u, 0);
        done12:;
        } while (value1);
    }
    store<U8>(6564552u, 0, 0u);
done3:;
    value1 = 1u;
    if (S32(indirect815(input, 1u, 0u, 0u, 0u, 0u)) <= 0) {
        value1 = 4294967295u;
        goto done2;
    }
    value2 = load<U32>(input, 0);
    word0 = value2;
    if ((word0 - 1792u) > 2u) goto done2;
    value5 = 0u;
    value7 = load<U32>(6564608u, 0);
    word0 = value7;
    if (S32(word0) <= 0) goto done2;
    value32 = load<U64>(input, 8);
    value10 = load<U32>(6564612u, 0);
    do {
        value4 = value10 + (value5 * 8232u);
        if (!(value32 != load<U64>(value4, 0))) goto branch15;
        ++value5;
        word1 = value5;
    } while (value7 != word1);
    goto done2;
branch15:;
    value21 = load<F32>(input, 28);
    value22 = load<F32>(input, 24);
    switch ((value2 - 1792u)) {
        case 0: goto done16;
        case 1: goto done18;
        case 2: goto done17;
        default: goto done2;
    }
done18:;
    input = value10 + (value5 * 8232u);
    store<U16>(input, 8216, (U32(load<U16>(input, 8216)) - 1u));
    value13 = input + 8216u;
    if (!load<U32>(input, 8228)) goto branch20;
    store<U32>((input + 8228u), 0u, 0u);
    word0 = input + 16u;
    input = frame + 64u;
    mathusers1797(word0, input, 1u);
    if (!value4) {
        value7 = 0u;
        value1 = load<U32>(6564608u, 0);
        if (value1) {
            word0 = 4294967295u;
            if (S32(value1) <= 0) goto done21;
            goto done24;
        }
        sdlerror(399980u, 0u);
        word0 = 4294967295u;
        goto done21;
    done24:;
    repeat26:;
        value8 = load<U32>(6564612u, 0) + (value7 * 8232u);
        value6 = load<U32>(value8, 8224);
        value2 = load<U32>(value8, 8220);
        value9 = value2 * 516u;
        value1 = value9 + 516u;
        word2 = clientstate::reallochook::get();
        value1 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value6, ((value1 | value6) ? value1 : 1u));
        if (value6) goto done28;
        if (!value1) goto done28;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done27;
    done28:;
        if (value1) goto done27;
        sdlerror(363739u, 0u);
        word0 = 4294967295u;
        goto done21;
    done27:;
        value11 = value8 + 8220u;
        store<U32>((value8 + 8224u), 0u, value1);
        value8 = copymemory((value1 + value9), input, 512u);
        value6 = 5381u;
        value1 = 0u;
        do {
            value6 = value6 * 33u;
            value9 = value1 << 3;
            value12 = value8 + value9;
            value14 = load<F32>(value12, 0);
            real0 = value14;
            if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word0 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done30;
            }
            word0 = 0u;
        done30:;
            value6 = (word0 + value6) * 33u;
            value14 = load<F32>(value12, 4);
            real0 = value14;
            if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word0 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done32;
            }
            word0 = 0u;
        done32:;
            value6 = (word0 + value6) * 33u;
            value9 = value8 + (value9 | 8u);
            value14 = load<F32>(value9, 0);
            real0 = value14;
            if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word0 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done34;
            }
            word0 = 0u;
        done34:;
            value6 = (word0 + value6) * 33u;
            value14 = load<F32>(value9, 4);
            real0 = value14;
            if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
                word0 = __builtin_wasm_trunc_u_i32_f32(value14);
                goto done36;
            }
            word0 = 0u;
        done36:;
            value6 = word0 + value6;
            value1 = value1 + 2u;
            word0 = value1;
        } while (word0 != 64u);
        store<U32>(value8, 512, value6);
        store<U32>(value11, 0, (load<U32>(value11, 0) + 1u));
        if (S32(value2) >= 0) {
            ++value7;
            word0 = value7;
            if (S32(word0) >= S32(load<U32>(6564608u, 0))) goto done22;
            goto repeat26;
        }
        word0 = 4294967295u;
        goto done21;
    }
    value1 = load<U32>(value4, 8224);
    value2 = load<U32>(value4, 8220);
    value7 = (value2 * 516u) + 516u;
    word2 = clientstate::reallochook::get();
    value7 = reinterpret_cast<U32(*)(U32, U32)>(word2)(value1, ((value1 | value7) ? value7 : 1u));
    if (value1) goto done40;
    if (!value7) goto done40;
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    goto done39;
done40:;
    if (value7) goto done39;
    sdlerror(363739u, 0u);
    word0 = 4294967295u;
    goto done21;
done39:;
    store<U32>(value4, 8224, value7);
    value8 = copymemory((value7 + (value2 * 516u)), input, 512u);
    input = 5381u;
    value1 = 0u;
    do {
        input = input * 33u;
        value6 = value1 << 3;
        value11 = value8 + value6;
        value14 = load<F32>(value11, 0);
        real0 = value14;
        if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value14);
            goto done42;
        }
        word0 = 0u;
    done42:;
        input = (word0 + input) * 33u;
        value14 = load<F32>(value11, 4);
        real0 = value14;
        if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value14);
            goto done44;
        }
        word0 = 0u;
    done44:;
        input = (word0 + input) * 33u;
        value6 = value8 + (value6 | 8u);
        value14 = load<F32>(value6, 0);
        real0 = value14;
        if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value14);
            goto done46;
        }
        word0 = 0u;
    done46:;
        input = (word0 + input) * 33u;
        value14 = load<F32>(value6, 4);
        real0 = value14;
        if (U32(real0 < 4294967296.0f) & U32(value14 >= 0.0f)) {
            word0 = __builtin_wasm_trunc_u_i32_f32(value14);
            goto done48;
        }
        word0 = 0u;
    done48:;
        input = word0 + input;
        value1 = value1 + 2u;
        word0 = value1;
    } while (word0 != 64u);
    store<U32>((value7 + (value2 * 516u)), 512u, input);
    store<U32>(value4, 8220, (load<U32>(value4, 8220) + 1u));
done22:;
    word0 = value2;
done21:;
    input = word0;
    if (S32(word0) >= 0) {
        word0 = (load<U32>((value10 + (value5 * 8232u)), 8224u)) + (input * 516u);
        value32 = U64(load<U32>(word0, 512));
        input = load<U32>(6563536u, 0);
        if (input) {
            if ((U32(load<U8>(input, 0)) & 2u)) goto done19;
        }
        store<U32>(frame, 8, 2049u);
        value33 = load<U64>(value4, 0);
        store<U64>(frame, 24, value32);
        store<U64>(frame, 16, value33);
        word0 = pushevent((frame + 8u));
        goto done19;
    }
    input = load<U32>(6563536u, 0);
    if (input) {
        if ((U32(load<U8>(input, 0)) & 2u)) goto done19;
    }
    store<U32>(frame, 8, 2049u);
    value32 = load<U64>(value4, 0);
    store<U64>(frame, 24, 18446744073709551615ull);
    store<U64>(frame, 16, value32);
    word0 = pushevent((frame + 8u));
    goto done19;
branch20:;
    value7 = 0u;
    value1 = frame + 64u;
    word0 = fillmemory(value1, 0u, 512u);
    mathusers1797((input + 16u), value1, 0u);
    value11 = load<U32>(input, 8220);
    if (S32(value11) <= 0) goto done19;
    value6 = load<U32>((value10 + (value5 * 8232u)), 8224u);
    value20 = 10000.0f;
    input = 4294967295u;
    do {
        value8 = value6 + (value7 * 516u);
        value15 = 0.0f;
        value1 = 0u;
        value2 = 0u;
        value17 = 0.0f;
        do {
            value9 = value2 << 3;
            value12 = value9 + (frame + 64u);
            value25 = F64(load<F32>(value12, 0));
            value26 = F64(load<F32>(value12, 4));
            value9 = value8 + value9;
            value14 = (F32(((value25 * 0.9828612374600018) + (value26 * 0.18434692267188546)))) - load<F32>(value9, 0);
            real1 = value14 * value14;
            value14 = (F32(((value25 * -0.18434692267188546) + (value26 * 0.9828612374600018)))) - load<F32>(value9, 4);
            value17 = value17 + (__builtin_sqrtf((real1 + (value14 * value14))));
            ++value2;
            word0 = value2;
        } while (word0 != 64u);
        do {
            value2 = value1 << 3;
            value9 = value2 + (frame + 64u);
            value25 = F64(load<F32>(value9, 0));
            value26 = F64(load<F32>(value9, 4));
            value2 = value2 + value8;
            value14 = (F32(((value25 * 0.9828612374600018) + (value26 * -0.18434692267188546)))) - load<F32>(value2, 0);
            real1 = value14 * value14;
            value14 = (F32(((value25 * 0.18434692267188546) + (value26 * 0.9828612374600018)))) - load<F32>(value2, 4);
            value15 = value15 + (__builtin_sqrtf((real1 + (value14 * value14))));
            ++value1;
            word0 = value1;
        } while (word0 != 64u);
        value18 = value15 * 0.015625f;
        value14 = 0.185407355427742f;
        value19 = -0.185407355427742f;
        value25 = -0.7853981633974483;
        value26 = 0.7853981633974483;
    repeat56:;
        value27 = value26 * 0.618033989;
        value15 = value17 * 0.015625f;
        value16 = value19;
    repeat57:;
        if ((__builtin_fabs((value25 - value26))) > 0.03490658503988659) {
            if (value15 < value18) {
                value26 = F64(value14);
                value19 = F32(((value25 * 0.618033989) + (value26 * 0.38196601100000005)));
                value24 = F64(value19);
                value27 = trigsine(value24);
                value28 = -value27;
                value17 = 0.0f;
                value1 = 0u;
                value24 = trigcosine(value24);
                do {
                    value2 = value1 << 3;
                    value9 = value2 + (frame + 64u);
                    value29 = F64(load<F32>(value9, 0));
                    value30 = F64(load<F32>(value9, 4));
                    value2 = value2 + value8;
                    value14 = (F32(((value29 * value24) + (value28 * value30)))) - load<F32>(value2, 0);
                    real1 = value14 * value14;
                    value14 = (F32(((value29 * value27) + (value24 * value30)))) - load<F32>(value2, 4);
                    value17 = value17 + (__builtin_sqrtf((real1 + (value14 * value14))));
                    ++value1;
                    word0 = value1;
                } while (word0 != 64u);
                value14 = value16;
                value18 = value15;
                goto repeat56;
            }
            value25 = F64(value16);
            value19 = F32(((value25 * 0.38196601100000005) + value27));
            value24 = F64(value19);
            value28 = trigsine(value24);
            value29 = -value28;
            value17 = 0.0f;
            value1 = 0u;
            value24 = trigcosine(value24);
            do {
                value2 = value1 << 3;
                value9 = value2 + (frame + 64u);
                value30 = F64(load<F32>(value9, 0));
                value31 = F64(load<F32>(value9, 4));
                value2 = value2 + value8;
                value16 = (F32(((value30 * value24) + (value29 * value31)))) - load<F32>(value2, 0);
                real1 = value16 * value16;
                value16 = (F32(((value30 * value28) + (value24 * value31)))) - load<F32>(value2, 4);
                value17 = value17 + (__builtin_sqrtf((real1 + (value16 * value16))));
                ++value1;
                word0 = value1;
            } while (word0 != 64u);
            value16 = value14;
            value15 = value18;
            value14 = value19;
            value18 = value17 * 0.015625f;
            goto repeat57;
        }
        value14 = U32(value15 < value18) ? value15 : value18;
        value1 = value14 < value20;
        value20 = value1 ? value14 : value20;
        input = value1 ? value7 : input;
        ++value7;
        word0 = value7;
    } while (word0 != value11);
    if (S32(input) < 0) goto done19;
    value32 = U64(load<U32>((value6 + (input * 516u)), 512u));
    input = load<U32>(6563536u, 0);
    if (input) {
        if ((U32(load<U8>(input, 0)) & 1u)) goto done19;
    }
    store<U32>(frame, 64, 2048u);
    store<U64>(frame, 72, load<U64>(value4, 0));
    input = value10 + (value5 * 8232u);
    store<F32>(frame, 96, load<F32>(input, 8));
    value14 = load<F32>(input, 12);
    store<F32>(frame, 92, value20);
    store<U64>(frame, 80, value32);
    store<F32>(frame, 100, value14);
    store<U32>(frame, 88, (U32(load<U16>(value13, 0)) + 1u));
    word0 = pushevent((frame + 64u));
done19:;
    value1 = load<U16>(value13, 0);
    if (value1) {
        input = value10 + (value5 * 8232u);
        value14 = F32(S32((value1 + 1u)));
        value16 = F32(value1);
        store<F32>(input, 8, (((load<F32>(input, 8) * value14) - value22) / value16));
        store<F32>(input, 12, (((load<F32>(input, 12) * value14) - value21) / value16));
    }
    value1 = 1u;
    goto done2;
done17:;
    value14 = load<F32>(input, 36);
    value16 = load<F32>(input, 32);
    input = value10 + (value5 * 8232u);
    value5 = load<U32>(input, 20);
    word0 = value5;
    if (S32(word0) <= 1023) {
        value1 = (input + 16u) + (value5 << 3);
        value15 = load<F32>(input, 8);
        store<F32>(value1, 8, value15);
        value18 = load<F32>(input, 12);
        store<F32>(value1, 12, value18);
        real1 = load<F32>(input, 16);
        value15 = value15 - load<F32>(value1, 0);
        real2 = value15 * value15;
        value15 = value18 - load<F32>(value1, 4);
        store<F32>(input, 16, (real1 + (__builtin_sqrtf((real2 + (value15 * value15))))));
        store<U32>(input, 20, (value5 + 1u));
    }
    value17 = load<F32>(input, 12);
    value1 = load<U16>(input, 8216);
    value15 = F32(value1);
    value18 = value17 + (value14 / value15);
    store<F32>(input, 12, value18);
    value20 = load<F32>(input, 8);
    value15 = value20 + (value16 / value15);
    store<F32>(input, 8, value15);
    if (value1 < 2u) {
        value1 = 1u;
        goto done2;
    }
    value1 = load<U32>(6563536u, 0);
    word0 = value1;
    if (!word0) goto done66;
    if (!(U32(load<U8>(value1, 0)) & 4u)) goto done66;
    value1 = 1u;
    goto done2;
done66:;
    store<U32>(frame, 64, 2050u);
    store<U64>(frame, 72, load<U64>(value4, 0));
    store<F32>(frame, 88, load<F32>(input, 8));
    value23 = load<F32>(input, 12);
    value15 = value22 - value15;
    value18 = value21 - value18;
    rootvalue = __builtin_sqrtf(((value15 * value15) + (value18 * value18)));
    value16 = (value22 - value16) - value20;
    value17 = (value21 - value14) - value17;
    value14 = __builtin_sqrtf(((value16 * value16) + (value17 * value17)));
    value1 = value14 == 0.0f;
    store<F32>(frame, 84, (value1 ? 0.0f : (rootvalue - value14)));
    value16 = value16 / value14;
    value18 = value18 / rootvalue;
    value15 = value15 / rootvalue;
    value14 = value17 / value14;
    real2 = F32((recordreaders1249((F64(((value16 * value18) - (value15 * value14)))), (F64(((value16 * value15) + (value14 * value18)))))));
    store<F32>(frame, 80, (value1 ? 0.0f : real2));
    store<F32>(frame, 92, value23);
    store<U16>(frame, 96, U32(load<U16>((input + 8216u), 0u)));
    word0 = pushevent((frame + 64u));
    value1 = 1u;
    goto done2;
done16:;
    input = value10 + (value5 * 8232u);
    store<U64>(input, 16, 4294967296ull);
    store<F32>(input, 28, value21);
    store<F32>(input, 24, value22);
    value4 = U32(load<U16>(input, 8216)) + 1u;
    store<U16>(input, 8216, value4);
    value4 = value4 & 65535u;
    value14 = F32(S32((value4 - 1u)));
    value16 = F32(value4);
    store<F32>(input, 8, (((load<F32>(input, 8) * value14) + value22) / value16));
    store<F32>(input, 12, (((load<F32>(input, 12) * value14) + value21) / value16));
done2:;
    clientmem::popframe(frame, 576);
    return value1;
}

// 原函式 481
F64 powerof(F64 arg1, F64 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, value10 = 0, decimal0, decimal1, decimal2;
    F64 decimal4, decimal5, decimal6;
    U64 value11 = 0, value12 = 0, value13 = 0, wide1;
    U32 scratch14 = 0, value15 = 0, value16 = 0, frame = 0, value18 = 0, value19 = 0;
    U32 word0, word2;
    frame = clientmem::pushframe(16);
    value12 = __builtin_bit_cast(U64, arg2);
    value16 = U32((value12 >> (52ull & 63)));
    value18 = value16 & 2047u;
    value19 = value18 - 1086u;
    word0 = value19;
    value11 = __builtin_bit_cast(U64, arg1);
    scratch14 = U32((value11 >> (52ull & 63)));
    if (U32(word0 > 4294967167u) & U32((scratch14 - 2047u) >= 4294965250u)) goto done3;
    value13 = value12 << (1ull & 63);
    if ((value13 - 1ull) >= 18437736874454810623ull) {
        value2 = 1.0;
        if (value11 == 4607182418800017408ull) goto done2;
        if (!value13) goto done2;
        value11 = value11 << (1ull & 63);
        wide1 = value11;
        if (!U32(U32(value13 < 18437736874454810625ull) & U32(wide1 <= 18437736874454810624ull))) {
            value2 = arg1 + arg2;
            goto done2;
        }
        if (value11 == 9214364837600034816ull) goto done2;
        value2 = U32(U32(value11 > 9214364837600034815ull) ^ U32(S64(value12) >= S64(0ull))) ? 0.0 : (arg2 * arg2);
        goto done2;
    }
    if (((value11 << (1ull & 63)) - 1ull) >= 18437736874454810623ull) {
        value2 = arg1 * arg1;
        if (S64(value11) < S64(0ull)) {
            word2 = values2447(value12) == 1u;
            value2 = word2 ? (-value2) : value2;
        }
        if (S64(value12) >= S64(0ull)) goto done2;
        store<F64>(frame, 8, (1.0 / value2));
        value2 = load<F64>(frame, 8);
        goto done2;
    }
    if (S64(value11) < S64(0ull)) {
        value15 = values2447(value12);
        if (!value15) {
            arg1 = arg1 - arg1;
            value2 = arg1 / arg1;
            goto done2;
        }
        scratch14 = scratch14 & 2047u;
        value15 = U32(U32(value15 == 1u) << 18);
        value11 = value11 & 9223372036854775807ull;
    }
    if (value19 <= 4294967167u) {
        value2 = 1.0;
        if (value11 == 4607182418800017408ull) goto done2;
        if (value18 <= 957u) {
            value2 = (U32(value11 > 4607182418800017408ull) ? arg2 : (-arg2)) + 1.0;
            goto done2;
        }
        if (U32(value16 < 2048u) != U32(value11 < 4607182418800017409ull)) {
            scratch14 = stackptr - 16u;
            store<F64>(scratch14, 8, 3.105036184601418e+231);
            decimal0 = load<F64>(scratch14, 8);
            value2 = decimal0 * 3.105036184601418e+231;
            goto done2;
        }
        scratch14 = stackptr - 16u;
        store<F64>(scratch14, 8, 1.2882297539194267e-231);
        decimal0 = load<F64>(scratch14, 8);
        value2 = decimal0 * 1.2882297539194267e-231;
        goto done2;
    }
    if (scratch14) goto done3;
    decimal0 = arg1 * 4503599627370496.0;
    value11 = (U64(__builtin_bit_cast(U64, decimal0)) & 9223372036854775807ull) - 234187180623265792ull;
done3:;
    value6 = __builtin_bit_cast(F64, (value12 & 18446744073575333888ull));
    wide1 = value11;
    value11 = value11 - 4604531861337669632ull;
    value12 = wide1 - (value11 & 18442240474082181120ull);
    value2 = __builtin_bit_cast(F64, ((value12 + 2147483648ull) & 18446744069414584320ull));
    scratch14 = ((U32((value11 >> (45ull & 63)))) & 127u) << 5;
    value4 = load<F64>((scratch14 + 10016u), 0u);
    arg1 = (value2 * value4) + -1.0;
    value3 = load<F64>(9960u, 0);
    value5 = arg1 * value3;
    value7 = arg1 * value5;
    value8 = F64(S32((U32(U64(S64(value11) >> (S64(52ull) & 63))))));
    decimal2 = value8 * load<F64>(9944u, 0);
    value9 = decimal2 + (load<F64>((scratch14 + 10032u), 0u));
    value10 = value4 * (__builtin_bit_cast(F64, value12) - value2);
    arg1 = arg1 + value10;
    value2 = value9 + arg1;
    value4 = value7 + value2;
    value3 = value3 * arg1;
    decimal4 = value8 * load<F64>(9952u, 0);
    decimal2 = (value7 + (value2 - value4)) + ((value10 * (value5 + value3)) + ((decimal4 + (load<F64>((scratch14 + 10040u), 0u))) + (arg1 + (value9 - value2))));
    value2 = arg1 * value3;
    decimal6 = arg1 * load<F64>(10008u, 0);
    decimal5 = value2 * (decimal6 + load<F64>(10000u, 0));
    decimal6 = arg1 * load<F64>(9992u, 0);
    decimal4 = value2 * (decimal5 + (decimal6 + load<F64>(9984u, 0)));
    decimal5 = arg1 * load<F64>(9976u, 0);
    value5 = decimal2 + ((arg1 * value2) * (decimal4 + (decimal5 + load<F64>(9968u, 0))));
    value2 = value4 + value5;
    wide1 = U64(__builtin_bit_cast(U64, value2)) & 18446744073575333888ull;
    value3 = __builtin_bit_cast(F64, wide1);
    arg1 = value6 * value3;
    value11 = __builtin_bit_cast(U64, arg1);
    scratch14 = (U32((value11 >> (52ull & 63)))) & 2047u;
    if ((scratch14 - 969u) < 63u) goto done13;
    if (scratch14 <= 968u) {
        arg1 = arg1 + 1.0;
        value2 = value15 ? (-arg1) : arg1;
        goto done2;
    }
    value16 = U32(scratch14 < 1033u);
    scratch14 = 0u;
    if (value16) goto done13;
    if (S64(value11) < S64(0ull)) {
        scratch14 = stackptr - 16u;
        decimal1 = (-1.2882297539194267e-231);
        decimal2 = 1.2882297539194267e-231;
        store<F64>(scratch14, 8, (value15 ? decimal1 : decimal2));
        decimal0 = load<F64>(scratch14, 8);
        value2 = decimal0 * 1.2882297539194267e-231;
        goto done2;
    }
    scratch14 = stackptr - 16u;
    decimal1 = (-3.105036184601418e+231);
    decimal2 = 3.105036184601418e+231;
    store<F64>(scratch14, 8, (value15 ? decimal1 : decimal2));
    decimal0 = load<F64>(scratch14, 8);
    value2 = decimal0 * 3.105036184601418e+231;
    goto done2;
done13:;
    decimal0 = ((arg2 - value6) * value3) + (((value5 + (value4 - value2)) + (value2 - value3)) * arg2);
    decimal1 = arg1 * load<F64>(7784u, 0);
    arg2 = load<F64>(7792u, 0);
    value2 = decimal1 + arg2;
    arg2 = value2 - arg2;
    decimal1 = arg2 * load<F64>(7808u, 0);
    arg1 = decimal0 + (decimal1 + ((arg2 * load<F64>(7800u, 0)) + arg1));
    arg2 = arg1 * arg1;
    decimal1 = arg1 * load<F64>(7840u, 0);
    decimal0 = (arg2 * arg2) * (decimal1 + load<F64>(7832u, 0));
    decimal2 = arg1 * load<F64>(7824u, 0);
    decimal1 = arg2 * (decimal2 + load<F64>(7816u, 0));
    value12 = __builtin_bit_cast(U64, value2);
    value16 = (U32(value12) << 4) & 2032u;
    arg1 = decimal0 + (decimal1 + ((load<F64>((value16 + 7896u), 0u)) + arg1));
    value11 = (load<U64>((value16 + 7904u), 0u)) + ((value12 + U64(value15)) << (45ull & 63));
    if (!scratch14) {
        scratch14 = clientmem::pushframe(16);
        if (!(value12 & 2147483648ull)) {
            arg2 = __builtin_bit_cast(F64, (value11 - 4544132024016830464ull));
            decimal0 = ((arg2 * arg1) + arg2) * 5.486124068793689e+303;
            goto done17;
        }
        value11 = value11 + 4602678819172646912ull;
        arg2 = __builtin_bit_cast(F64, value11);
        value4 = arg2 * arg1;
        arg1 = value4 + arg2;
        decimal0 = arg1;
        if (__builtin_fabs(decimal0) < 1.0) {
            store<U64>(scratch14, 8, 4503599627370496ull);
            decimal1 = load<F64>(scratch14, 8);
            store<F64>(scratch14, 8, (decimal1 * 2.2250738585072014e-308));
            decimal0 = __builtin_bit_cast(F64, (value11 & 9223372036854775808ull));
            value2 = U32(arg1 < 0.0) ? -1.0 : 1.0;
            value3 = arg1 + value2;
            arg1 = (value3 + ((value4 + (arg2 - arg1)) + (arg1 + (value2 - value3)))) - value2;
            decimal0 = U32(arg1 == 0.0) ? decimal0 : arg1;
            goto done19;
        }
        decimal0 = arg1;
    done19:;
        decimal0 = decimal0 * 2.2250738585072014e-308;
    done17:;
        value2 = decimal0;
        clientmem::popframe(scratch14, 16);
        goto done2;
    }
    arg2 = __builtin_bit_cast(F64, value11);
    value2 = (arg2 * arg1) + arg2;
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 485
void movecanvas(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0;
    F64 time_ms;
    store<U64>(arg1, 60, 1065353216ull);
    store<U8>(arg1, 56, 0u);
    store<U32>(arg1, 52, 0u);
    store<U8>(arg1, 48, 1u);
    store<U64>(arg1, 24, 1065353216ull);
    store<U64>(arg1, 16, 0ull);
    store<U64>(arg1, 8, 4575657221408423936ull);
    store<U64>(arg1, 0, 1065353216ull);
    store<U64>(arg1, 104, 1065353216ull);
    store<U64>(arg1, 80, 1065353216ull);
    store<U16>(arg1, 76, 0u);
    store<U32>(arg1, 72, 1092616192u);
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 32, 4575657221408423936ull);
    store<U16>(arg1, 68, 0u);
    store<U64>(arg1, 112, 4575657221408423936ull);
    store<U64>(arg1, 96, 0ull);
    store<U64>(arg1, 88, 4575657221408423936ull);
    store<U64>(arg1, 128, 0ull);
    store<U64>(arg1, 120, 0ull);
    store<U64>(arg1, 136, 18446744073709551615ull);
    store<U64>(arg1, 196, 0ull);
    store<U16>(arg1, 188, 256u);
    store<U8>(arg1, 192, 0u);
    store<U32>(arg1, 184, 3212836864u);
    store<U8>(arg1, 177, 0u);
    store<U64>(arg1, 168, 4607182418800017408ull);
    store<U32>(arg1, 160, 0u);
    store<U8>(arg1, 156, 0u);
    store<U8>(arg1, 148, 0u);
    store<U8>(arg1, 144, 0u);
    time_ms = clockms();
    store<U64>(arg1, 224, 18446744069414584321ull);
    store<U64>(arg1, 216, 4294967296ull);
    store<F64>(arg1, 208, time_ms);
    value2 = copymemory(arg1, arg2, 178u);
    store<U16>(arg1, 188, U32(load<U16>(arg2, 188)));
    store<U32>(value2, 184, load<U32>(arg2, 184));
    store<U8>(value2, 192, U32(load<U8>(arg2, 192)));
    arg1 = load<U32>(clientmem::activehead, 0);
    value4 = load<U32>(arg2, 200);
    value3 = load<U32>(arg2, 196);
    if (value3) goto done3;
    if (value4) goto done3;
    if (!(arg1 != arg2)) {
    done3:;
        if (value4) {
            store<U32>(value4, 196, value3);
            value3 = load<U32>(arg2, 196);
            goto done4;
        }
        if (arg1 != arg2) goto done4;
        store<U32>(clientmem::activehead, 0, value3);
        arg1 = value3;
    done4:;
        if (value3) {
            store<U32>(value3, 200, value4);
        }
        store<U64>(arg2, 196, 0ull);
        if (arg1) {
            store<U32>(value2, 196, arg1);
            store<U32>(arg1, 200, value2);
        }
        store<U32>(clientmem::activehead, 0, value2);
    }
    store<U64>(value2, 208, load<U64>(arg2, 208));
    store<U32>(value2, 220, load<U32>(arg2, 220));
    store<U32>(value2, 224, load<U32>(arg2, 224));
    store<U32>(value2, 228, load<U32>(arg2, 228));
    store<U32>(arg2, 228, 4294967295u);
}

// 原函式 509
U32 readenv(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0;
    value1 = strings1753(input, 61u);
    if (input == value1) {
        return 0u;
    }
    value4 = value1 - input;
    if (load<U8>((input + value4), 0u)) goto done3;
    value1 = load<U32>(6579112u, 0);
    if (!value1) goto done3;
    value2 = load<U32>(value1, 0);
    if (!value2) goto done3;
    do {
        if (!recordreaders1127(input, value2, value4)) {
            value2 = value2 + value4;
            if (U32(load<U8>(value2, 0)) == 61u) goto done5;
        }
        value2 = load<U32>(value1, 4);
        value1 = value1 + 4u;
    } while (value2);
    goto done3;
done5:;
    value3 = value2 + 1u;
done3:;
    return value3;
}

// 原函式 557
U32 matchessearch(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    frame = clientmem::pushframe(160);
    value11 = 1u;
    word0 = load<U32>(5669056u, 0);
    value2 = load<U8>(5669063u, 0);
    word0 = !U32(U32(S32(S8(value2)) < 0) ? word0 : value2);
    if (word0) goto done3;
    word0 = U32(load<U8>(input, 0)) * 120u;
    value2 = word0 + (U32(load<U8>(input, 1)) * 12u);
    value6 = value2 + 5669920u;
    value9 = value2 + 5669924u;
    word0 = load<U32>(value9, 0);
    value2 = load<U8>((value2 + 5669931u), 0u);
    word1 = value2;
    if (U32(S32(S8(value2)) < 0) ? word0 : word1) goto done4;
    if (load<U8>(6370660u, 0)) {
        value2 = load<U32>(6370656u, 0);
        goto done5;
    }
    buffers386((frame + 96u), 55834970481ull);
    word0 = 6370656u;
    if (!load<U8>(frame, 100)) {
        store<U32>(frame, 36, 395633u);
        store<U32>(frame, 32, 13u);
        recordwriters381(376503u, (frame + 32u));
        word1 = 0u;
        goto done7;
    }
    word1 = load<U32>(frame, 96);
done7:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6370660u, 0, 1u);
done5:;
    input = U32(load<U16>(input, 0));
    store<U8>(frame, 104, 15u);
    store<U16>(frame, 96, input);
    formatlabel((frame + 112u), value2, ((U64((frame + 96u))) | 4294967296ull), 1u);
    if (load<U8>(6370668u, 0)) {
        value2 = load<U32>(6370664u, 0);
        goto done9;
    }
    buffers386((frame + 72u), 73014839571ull);
    word0 = 6370664u;
    if (!load<U8>(frame, 76)) {
        store<U32>(frame, 20, 395539u);
        store<U32>(frame, 16, 17u);
        recordwriters381(376503u, (frame + 16u));
        word1 = 0u;
        goto done11;
    }
    word1 = load<U32>(frame, 72);
done11:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6370668u, 0, 1u);
done9:;
    store<U8>(frame, 80, 15u);
    store<U16>(frame, 72, input);
    formatlabel((frame + 88u), value2, ((U64((frame + 72u))) | 4294967296ull), 1u);
    if (load<U8>(6370676u, 0)) {
        value2 = load<U32>(6370672u, 0);
        goto done13;
    }
    buffers386((frame + 48u), 73014839489ull);
    word0 = 6370672u;
    if (!load<U8>(frame, 52)) {
        store<U32>(frame, 4, 395457u);
        store<U32>(frame, 0, 17u);
        recordwriters381(376503u, frame);
        word1 = 0u;
        goto done15;
    }
    word1 = load<U32>(frame, 48);
done15:;
    value2 = word1;
    store<U32>(word0, 0, word1);
    store<U8>(6370676u, 0, 1u);
done13:;
    store<U8>(frame, 56, 15u);
    store<U16>(frame, 48, input);
    formatlabel((frame + 64u), value2, ((U64((frame + 48u))) | 4294967296ull), 1u);
    store<U32>(frame, 128, 0u);
    store<U64>(frame, 120, 0ull);
    value4 = frame + 120u;
    value3 = load<U32>(frame, 68);
    value2 = load<U32>(frame, 116);
    input = load<U32>(frame, 92);
    reservetext(value4, ((value3 + (value2 + input)) + 2u));
    word1 = load<U32>(frame, 112);
    word0 = appendtextbytes(value4, word1, value2);
    word0 = appendtextbytes(word0, 444627u, 1u);
    word1 = load<U32>(frame, 88);
    word0 = appendtextbytes(word0, word1, input);
    word0 = appendtextbytes(word0, 444627u, 1u);
    word1 = load<U32>(frame, 64);
    value3 = appendtextbytes(word0, word1, value3);
    word0 = load<U32>(value3, 0);
    value2 = load<U8>(value3, 11);
    input = S32(S8(value2)) < 0;
    word1 = load<U32>(value3, 4);
    value4 = owners760((input ? word0 : value3), (input ? word1 : value2), (frame + 156u));
    word0 = value4;
    if (S32(word0) < 0) {
        store<U32>(frame, 139, 0u);
        store<U32>(frame, 136, 0u);
        word0 = 0u;
        goto done17;
    }
    value2 = load<U32>(frame, 156);
    if (value4 >= 11u) {
        input = (value4 + 16u) & 4294967280u;
        value7 = newblock(input);
        store<U32>(frame, 152, (input | 2147483648u));
        store<U32>(frame, 144, value7);
        store<U32>(frame, 148, value4);
        goto done20;
    }
    store<U8>(frame, 155, value4);
    value7 = frame + 144u;
    if (value4) {
    done20:;
        word0 = copymemory(value7, value2, value4);
    }
    store<U8>((value4 + value7), 0u, 0u);
    freeblock(load<U32>(frame, 156));
    store<U32>(frame, 136, load<U32>(frame, 148));
    store<U32>(frame, 139, load<U32>(frame, 151));
    value7 = U32(load<U8>(frame, 155));
    word0 = load<U32>(frame, 144);
done17:;
    value5 = word0;
    textview{value6}.release();
    store<U32>(value6, 0, value5);
    store<U32>(value9, 3, load<U32>(frame, 139));
    store<U32>(value9, 0, load<U32>(frame, 136));
    store<U8>(value6, 11, value7);
    if (S32(load<S8>(value3, 11)) < 0) {
        freeblock(load<U32>(value3, 0));
        value7 = U32(load<U8>(value6, 11));
        value5 = load<U32>(value6, 0);
    }
    input = S32(S8(value7)) < 0;
    value3 = input ? value5 : value6;
    value12 = load<U32>(value6, 4);
    value10 = value7 & 255u;
    value8 = input ? value12 : value10;
    value4 = value3 + value8;
    value2 = value3;
    if (!value8) goto done25;
    do {
        input = U32(load<U8>(value2, 0)) - 9u;
        word0 = input;
        if (((1u << (input & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u) goto done25;
        ++value2;
        word0 = value2;
    } while (word0 != value4);
    value2 = value4;
    goto done24;
done25:;
    if (value2 == value4) goto done24;
    input = value2 + 1u;
    word0 = input;
    if (word0 == value4) goto done24;
    value3 = value3 + value8;
    value10 = (value3 - value2) - 2u;
    value8 = (value3 + (value2 ^ 4294967295u)) & 3u;
    if (value8) {
        value7 = 0u;
        do {
            value5 = load<U8>(input, 0);
            value3 = value5 - 9u;
            word0 = value3;
            if (!U32(((1u << (value3 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u)) {
                store<U8>(value2, 0, value5);
                ++value2;
            }
            ++input;
            ++value7;
            word0 = value7;
        } while (word0 != value8);
    }
    if (value10 >= 3u) {
        do {
            value5 = load<U8>(input, 0);
            value3 = value5 - 9u;
            word0 = value3;
            if (!U32(((1u << (value3 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u)) {
                store<U8>(value2, 0, value5);
                ++value2;
            }
            value5 = load<U8>(input, 1);
            value3 = value5 - 9u;
            word0 = value3;
            if (!U32(((1u << (value3 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u)) {
                store<U8>(value2, 0, value5);
                ++value2;
            }
            value5 = load<U8>(input, 2);
            value3 = value5 - 9u;
            word0 = value3;
            if (!U32(((1u << (value3 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u)) {
                store<U8>(value2, 0, value5);
                ++value2;
            }
            value5 = load<U8>(input, 3);
            value3 = value5 - 9u;
            word0 = value3;
            if (!U32(((1u << (value3 & 31)) & 8388635u) ? U32(word0 <= 23u) : 0u)) {
                store<U8>(value2, 0, value5);
                ++value2;
            }
            input = input + 4u;
            word0 = input;
        } while (word0 != value4);
    }
    value12 = load<U32>(value6, 4);
    value5 = load<U32>(value6, 0);
    value10 = load<U8>(value6, 11);
    value7 = value10;
    word0 = value7;
done24:;
    input = S32(S8(value7)) < 0;
    value3 = input ? value12 : value10;
    word0 = value3;
    input = input ? value5 : value6;
    value4 = value2 - input;
    word1 = value4;
    if (!(word0 < word1)) {
        input = (input + value3) - value2;
        word0 = input;
        if (word0 == 4294967295u) {
            if (S32(S8(value7)) < 0) {
                store<U32>(value9, 0, value4);
                goto done37;
            }
            store<U8>(value6, 11, value4);
            value5 = value6;
        done37:;
            store<U8>((value4 + value5), 0u, 0u);
            goto done4;
        }
        erasetextrange(value6, value4, input);
    done4:;
        word0 = load<U32>(5669056u, 0);
        input = load<U8>(5669063u, 0);
        value4 = S32(S8(input)) < 0;
        value8 = value4 ? word0 : input;
        word0 = value8;
        if (!word0) goto done3;
        word0 = load<U32>(value6, 0);
        value3 = load<U8>(value6, 11);
        input = S32(S8(value3)) < 0;
        value2 = input ? word0 : value6;
        word1 = load<U32>(value9, 0);
        input = input ? word1 : value3;
        value3 = value2 + input;
        if (S32(input) < S32(value8)) goto done40;
        word0 = load<U32>(5669052u, 0);
        value5 = value4 ? word0 : 5669052u;
        value4 = U32(load<U8>(value5, 0));
        value7 = value2;
        do {
            input = (input - value8) + 1u;
            word0 = input;
            if (!word0) goto done40;
            input = recordreaders492(value7, value4, input);
            word0 = input;
            if (!word0) goto done40;
            if (!comparebytes(input, value5, value8)) goto done39;
            value7 = input + 1u;
            input = value3 - value7;
            word0 = input;
        } while (S32(word0) >= S32(value8));
    done40:;
        input = value3;
    done39:;
        value11 = U32(U32(input != value3) & U32((input - value2) != 4294967295u));
    done3:;
        clientmem::popframe(frame, 160);
        return value11;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 581
U32 equippedcount(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, frame = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word2;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(5189044u, 0);
    if (value2) {
        value3 = load<U32>(5189052u, 0);
        value2 = value3 + (value2 * 384u);
        value4 = arg1 & 255u;
        do {
            if (U32(load<U8>(value3, 0)) != value4) goto done5;
            if (U32(load<U8>(value3, 1)) != (arg2 & 255u)) goto done5;
            value8 = load<U8>(value3, 376);
            if (value8 == 255u) goto done2;
            store<U32>(frame, 8, frame);
            word2 = load<U32>(((value8 << 2) + 4428672u), 0u);
            value5 = (reinterpret_cast<U32(*)(U32, U32)>(word2)((frame + 8u), (value3 + 320u))) + value5;
        done5:;
            value3 = value3 + 384u;
            word0 = value3;
        } while (word0 != value2);
    }
    if (!load<U8>(clientmem::worldactive, 0)) goto done6;
    if (!load<U32>(5440920u, 0)) goto done6;
    word0 = load<U32>(5440928u, 0);
    value2 = load<U32>(word0, 0);
    if (!value2) goto done6;
    value3 = load<U32>(value2, 80);
    word0 = value3;
    if (!word0) goto done6;
    value9 = load<U32>(value2, 88);
    value12 = value9 + (value3 * 12u);
    do {
        value2 = load<U32>(value9, 0);
        if (value2) {
            word0 = 20u;
            value6 = load<U32>(value2, 68);
            value2 = load<U8>(value6, 34);
            if ((value2 & 8u)) goto done9;
            word0 = 18u;
            if ((value2 & 4u)) goto done9;
            word0 = 16u;
            if ((value2 & 2u)) goto done9;
            word0 = 14u;
            if ((value2 & 1u)) goto done9;
            word2 = S32(load<S8>(value6, 33)) >= 0;
            word0 = word2 ? 10u : 12u;
        done9:;
            value8 = word0;
            value11 = value6 + 52u;
            value3 = 0u;
            do {
                value2 = load<U16>((value11 + (value3 << 1)), 0u);
                value10 = value2 >> 8;
                if ((value2 & 255u) != 93u) goto done11;
                word0 = 10u;
                value4 = load<U8>(value6, 34);
                value13 = value4 & 8u;
                if (value13) goto done12;
                word0 = 9u;
                if ((value4 & 4u)) goto done12;
                word0 = 8u;
                if ((value4 & 2u)) goto done12;
                word0 = 7u;
                if ((value4 & 1u)) goto done12;
                word2 = S32(load<S8>(value6, 33)) >= 0;
                word0 = word2 ? 5u : 6u;
            done12:;
                if (word0 <= value3) {
                    value2 = 93u;
                    goto done11;
                }
                value2 = value3 ? value3 : 10u;
                if (value3) goto done14;
                if (value13) goto done14;
                value2 = 9u;
                if ((value4 & 4u)) goto done14;
                value2 = 8u;
                if ((value4 & 2u)) goto done14;
                value2 = 7u;
                if ((value4 & 1u)) goto done14;
                word2 = S32(load<S8>(value6, 33)) >= 0;
                value2 = word2 ? 5u : 6u;
            done14:;
                value2 = load<U8>((((value2 << 1) + value11) - 2u), 0u);
                if (!value2) {
                    value2 = 0u;
                    goto done11;
                }
                initpetals();
                if (value2 > 118u) goto done11;
                initpetals();
                value4 = load<U8>(((value2 * 40u) + 5716280u), 0u);
                value10 = value4 ? value10 : 0u;
                value2 = value4 ? value2 : 0u;
            done11:;
                value5 = U32(value5 + U32(U32((value2 & 255u) == (arg1 & 255u)) & U32(value10 == (arg2 & 255u))));
                ++value3;
                word0 = value3;
            } while (word0 != value8);
        }
        value9 = value9 + 12u;
        word0 = value9;
    } while (word0 != value12);
done6:;
    clientmem::popframe(frame, 16);
    return value5;
done2:;
    browserhooks413();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 676
U32 displayindex(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, frame = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    value1 = load<U32>(6568176u, 0);
    word0 = value1;
    if (!word0) {
        sdlerror(399562u, 0u);
        value2 = 4294967295u;
        goto done2;
    }
    if (input) {
        if (load<U32>(input, 0) == (value1 + 388u)) goto done4;
    }
    sdlerror(365336u, 0u);
    value2 = 4294967295u;
    goto done2;
done4:;
    value2 = load<U32>(value1, 136);
    if (value2) {
        value2 = reinterpret_cast<U32(*)(U32, U32)>(value2)(value1, input);
        goto done2;
    }
    value3 = load<U32>(input, 16);
    value2 = value3 & 4294901760u;
    word0 = value2;
    if (!U32(U32(word0 != 805240832u) & U32(value2 != 536805376u))) {
        input = value3 & 65535u;
        word2 = S32(input) < S32(load<U32>(value1, 372));
        value2 = word2 ? input : 0u;
        goto done2;
    }
    value5 = load<U32>(input, 20);
    value2 = value5 & 4294901760u;
    word0 = value2;
    if (word0 == 536805376u) goto done8;
    if (value2 == 805240832u) goto done8;
    value2 = 4294967295u;
    value6 = load<U32>(value1, 372);
    word0 = value6;
    if (S32(word0) <= 0) goto done9;
    value7 = load<U32>(value1, 376);
    value1 = 0u;
    do {
        if (input == (load<U32>((value7 + (value1 * 72u)), 60u))) {
            value2 = value1;
            goto done2;
        }
        ++value1;
        word0 = value1;
    } while (word0 != value6);
    word0 = load<U32>(input, 28);
    value1 = sdiv<S32>(word0, 2u);
    word0 = load<U32>(input, 24);
    input = sdiv<S32>(word0, 2u);
    if (S32(value6) <= 0) goto done9;
    value5 = value1 + value5;
    value6 = input + value3;
    value1 = 2147483647u;
    input = 0u;
    do {
        displaybounds(input, frame);
        value9 = load<U32>(frame, 8);
        word0 = value9;
        value7 = load<U32>(frame, 12);
        if (!U32(U32(S32(word0) > 0) & U32(S32(value7) > 0))) {
            value3 = load<U32>(frame, 4);
            value8 = load<U32>(frame, 0);
            goto done13;
        }
        value3 = load<U32>(frame, 4);
        value8 = load<U32>(frame, 0);
        if (S32(value6) < S32(value8)) goto done13;
        if (S32(value6) >= S32((value8 + value9))) goto done13;
        if (S32(value3) > S32(value5)) goto done13;
        if (S32(value5) >= S32((value3 + value7))) goto done13;
        value2 = input;
        goto done2;
    done13:;
        value3 = (value5 - value3) + sdiv<S32>(value7, 4294967294u);
        word0 = value3 * value3;
        value3 = (value6 - value8) + sdiv<S32>(value9, 4294967294u);
        value3 = word0 + (value3 * value3);
        word0 = value3;
        value3 = S32(value1) > S32(value3);
        value1 = value3 ? word0 : value1;
        value2 = value3 ? input : value2;
        ++input;
        word0 = input;
        word1 = load<U32>(6568176u, 0);
    } while (S32(word0) < S32(load<U32>(word1, 372)));
    if (S32(value2) >= 0) goto done2;
done9:;
    sdlerror(372118u, 0u);
    goto done2;
done8:;
    input = value5 & 65535u;
    word2 = S32(input) < S32(load<U32>(value1, 372));
    value2 = word2 ? input : 0u;
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 689
void registercanvas(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 copydest;
    U32 copydest3;
    U32 copydest4;
    U32 copydest6;
    U32 value7 = 0, word0;
    U32 copydest2;
    U32 copydest5;
    store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) + 1u));
    word0 = fillmemory((input + 48u), 0u, 136u);
    store<U64>(input, 60, 1065353216ull);
    store<U8>(input, 48, 1u);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 32, 4575657221408423936ull);
    store<U64>(input, 24, 1065353216ull);
    store<U64>(input, 16, 0ull);
    store<U64>(input, 8, 4575657221408423936ull);
    store<U64>(input, 0, 1065353216ull);
    store<U16>(input, 68, 0u);
    store<U32>(input, 116, 1065353216u);
    store<U32>(input, 104, 1065353216u);
    store<U32>(input, 92, 1065353216u);
    store<U32>(input, 80, 1065353216u);
    store<U32>(input, 72, 1092616192u);
    store<U64>(input, 128, 0ull);
    store<U64>(input, 120, 0ull);
    store<U64>(input, 168, 4607182418800017408ull);
    store<U32>(input, 160, 0u);
    store<U64>(input, 136, 18446744073709551615ull);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = load<U32>(input, 228);
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = clientstate::commandbytes::get();
    value4 = value3 + 1u;
    if (word0 >= value4) {
        value1 = clientstate::commanddata::get();
        goto done3;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value4);
    value5 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest = copymemory(value1, value5, value3);
    freeblock(value5);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value2);
done3:;
    store<U8>((value1 + value3), 0u, 2u);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value5 = value3 + 5u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done7;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value6 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest2 = copymemory(value1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value2);
done7:;
    store<U32>((value1 + value4), 0u, value7);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = value3 + 6u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done11;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest3 = copymemory(value1, value4, value5);
    freeblock(value4);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(value2);
done11:;
    store<U8>((value1 + value5), 0u, 1u);
    clientstate::commandbytes::set(value3);
    store<U64>(input, 168, 4607182418800017408ull);
    setopacity(load<U32>(input, 228), 1.0f);
    store<U32>(input, 60, 1065353216u);
    setlinewidth(load<U32>(input, 228), 1.0f);
    if (load<U32>(input, 52)) {
        store<U32>(input, 52, 0u);
        setlinecap(load<U32>(input, 228), 0u);
    }
    if (load<U8>(input, 56)) {
        store<U8>(input, 56, 0u);
        setlinejoin(load<U32>(input, 228), 0u);
    }
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value7 = load<U32>(input, 228);
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = clientstate::commandbytes::get();
    value4 = value3 + 1u;
    if (word0 >= value4) {
        value1 = clientstate::commanddata::get();
        goto done17;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value4);
    value5 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest4 = copymemory(value1, value5, value3);
    freeblock(value5);
    clientstate::commanddata::set(copydest4);
    clientstate::commandcapacity::set(value2);
done17:;
    store<U8>((value1 + value3), 0u, 46u);
    clientstate::commandbytes::set(value4);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value5 = value3 + 5u;
    if (word0 >= value5) {
        value1 = clientstate::commanddata::get();
        goto done21;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value5);
    value6 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest5 = copymemory(value1, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest5);
    clientstate::commandcapacity::set(value2);
done21:;
    store<U32>((value1 + value4), 0u, value7);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value1 = clientstate::commandcapacity::get();
    word0 = value1;
    value3 = value3 + 9u;
    if (word0 >= value3) {
        value1 = clientstate::commanddata::get();
        goto done25;
    }
    value1 = value1 ? (value1 << 1) : 64u;
    do {
        value2 = value1;
        value1 = value2 << 1;
    } while (value2 < value3);
    value4 = clientstate::commanddata::get();
    value1 = allocblock(value2);
    copydest6 = copymemory(value1, value4, value5);
    freeblock(value4);
    clientstate::commanddata::set(copydest6);
    clientstate::commandcapacity::set(value2);
done25:;
    store<U32>((value1 + value5), 0u, 1092616192u);
    clientstate::commandbytes::set(value3);
    applytransform(input);
    store<U32>(input, 72, 1092616192u);
    setfontsize(load<U32>(input, 228), 10.0f);
    store<U8>(input, 176, 3u);
    setsmoothing(load<U32>(input, 228), 1u);
}

// 原函式 837
void firstpointer(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    U64 value12 = 0;
    store<U32>(arg1, 8, 0u);
    store<U64>(arg1, 0, 0ull);
    word0 = load<U32>(arg2, 448);
    if (word0 != load<U32>(5438104u, 0)) goto done2;
    if (!load<U8>(arg2, 437)) goto done2;
    value4 = 1u;
    store<U32>(arg1, 0, 1u);
    store<U64>(arg1, 16, 18446744073709551615ull);
done2:;
    value2 = load<U32>(arg2, 456);
    if (!value2) goto done3;
    value5 = load<U32>(5438160u, 0);
    if (!value5) goto done3;
    value6 = load<U32>(arg2, 464);
    value7 = value6 ? value6 : (arg2 + 472u);
    value11 = value7 + (value2 << 3);
    value8 = arg1 + 16u;
    value9 = load<U32>(5438168u, 0);
    do {
        if (value5) {
            arg2 = value9 ? value9 : 5438176u;
            value2 = arg2 + (value5 * 48u);
            value12 = load<U64>(value7, 0);
            do {
                if (!(value12 != load<U64>(arg2, 0))) goto branch8;
                arg2 = arg2 + 48u;
                word0 = arg2;
            } while (word0 != value2);
            goto done5;
        branch8:;
            if (!load<U8>(arg2, 24)) goto done5;
            word0 = load<U32>(arg1, 4);
            arg2 = value3 ? word0 : 4u;
            word0 = arg2;
            value2 = value4 + 1u;
            if (word0 < value2) {
                do {
                    value6 = arg2;
                    arg2 = value6 << 1;
                    word0 = arg2;
                } while (word0 < value2);
                value10 = value3 ? value3 : value8;
                value3 = allocblock((value6 << 4));
                copydest = copymemory(value3, value10, (value4 << 3));
                if (value8 != value10) {
                    freeblock(value10);
                    value9 = load<U32>(5438168u, 0);
                    value5 = load<U32>(5438160u, 0);
                }
                store<U32>(arg1, 8, copydest);
                store<U32>(arg1, 4, arg2);
                value12 = load<U64>(value7, 0);
            }
            store<U64>(((value4 << 3) + (value3 ? value3 : value8)), 0u, value12);
            store<U32>(arg1, 0, value2);
            value4 = value2;
            goto done5;
        }
        value5 = 0u;
    done5:;
        value7 = value7 + 8u;
        word0 = value7;
    } while (word0 != value11);
done3:;
}

// 原函式 1173
U32 initsdl(U32 input) {
    U32 value1 = 0, value2 = 0, scratch3 = 0, value4 = 0, frame = 0, value6 = 0;
    U32 value7 = 0, scratch8 = 0, value9 = 0, value10 = 0, word0, word1;
    U32 word2, word3, word5;
    frame = clientmem::pushframe(176);
    word1 = clientstate::allocatehook::get();
    value1 = reinterpret_cast<U32(*)(U32)>(word1)(12u);
    if (value1) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        sdlerror(370027u, 0u);
        store<U64>(value1, 0, 0ull);
        store<U32>(value1, 8, 0u);
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done2;
    }
    sdlerror(363739u, 0u);
done2:;
    input = ((input >> 4) & 512u) | input;
    value7 = (input & 560u) ? (input | 16384u) : input;
    store<U32>(6568000u, 0, 0u);
    if (load<U8>(6567944u, 0)) goto done4;
    store<U8>(6567944u, 0, 1u);
    if (!browserhooks1139(6567952u)) {
        store<U8>(6567968u, 0, 1u);
        goto done4;
    }
    browserhooks1138(6567976u);
done4:;
    if (value7 & 16384u) {
        word0 = 6563282u;
        input = load<U8>(6563282u, 0);
        if (input) {
            word1 = input;
            goto done7;
        }
        strings660(415111u, 1370u, 0u);
        strings660(415022u, 1371u, 0u);
        strings660(416351u, 1372u, 0u);
        strings660(416227u, 1373u, 0u);
        strings752(771u, 0u);
        strings752(770u, 0u);
        strings752(513u, 0u);
        store<U32>(4611612u, 0, 1u);
        value4 = readenv(415046u);
        input = load<U32>(6564616u, 0);
        word1 = input;
        if (!word1) goto done11;
        do {
            word2 = load<U32>(input, 0);
            if (!comparetext(415046u, word2)) {
                if (value4) {
                    if (load<U32>(input, 8) != 2u) goto done10;
                }
                value4 = load<U32>(input, 4);
                goto done11;
            }
            input = load<U32>(input, 16);
        } while (input);
    done11:;
        if (!value4) goto done9;
    done10:;
        input = load<U8>(value4, 0);
        word1 = input;
        if (!word1) goto done9;
        if (input == 48u) goto done9;
        if (recordreaders522(value4, 394568u)) goto done8;
    done9:;
        buffers773(2u, 0u, (frame + 32u));
        if (!load<U32>(frame, 32)) {
            store<U32>(frame, 32, 1374u);
            buffers773(2u, (frame + 32u), 0u);
        }
        buffers773(15u, 0u, (frame + 32u));
        if (load<U32>(frame, 32)) goto done8;
        store<U32>(frame, 32, 1374u);
        buffers773(15u, (frame + 32u), 0u);
    done8:;
        word1 = load<U8>(6563282u, 0);
    done7:;
        store<U8>(word0, 0, (word1 + 1u));
        value4 = 16384u;
    }
    if (value7 & 1u) {
        store<U8>(6563232u, 0, (U32(load<U8>(6563232u, 0)) + 1u));
        value4 = value4 | 1u;
    }
    if (!(value7 & 32u)) goto branch21;
    word0 = 6563248u;
    input = load<U8>(6563248u, 0);
    if (input) {
        word1 = input;
        goto done22;
    }
    if (load<U32>(6568176u, 0)) {
        indirect1137();
    }
    if (load<U8>(6567944u, 0)) goto done24;
    store<U8>(6567944u, 0, 1u);
    if (!browserhooks1139(6567952u)) {
        store<U8>(6567968u, 0, 1u);
        goto done24;
    }
    browserhooks1138(6567976u);
done24:;
    if (S32(initsdl(16384u)) < 0) goto done18;
    word1 = copymemory(6565672u, 4561568u, 2048u);
    input = fillmemory(6567724u, 0u, 176u);
    strings660(416775u, 1375u, input);
    strings660(414822u, 1376u, input);
    strings660(416947u, 1377u, input);
    strings660(416976u, 1378u, input);
    strings660(414902u, 1379u, input);
    strings660(414879u, 1380u, input);
    strings660(416669u, 1381u, input);
    store<U32>(6567892u, 0, 1u);
    store<U32>(6567848u, 0, 0u);
    scratch3 = readenv(415346u);
    input = load<U32>(6564616u, 0);
    word1 = input;
    if (!word1) goto done29;
    do {
        word2 = load<U32>(input, 0);
        if (!comparetext(415346u, word2)) {
            if (scratch3) {
                if (load<U32>(input, 8) != 2u) goto done28;
            }
            scratch3 = load<U32>(input, 4);
            goto done29;
        }
        input = load<U32>(input, 16);
    } while (input);
done29:;
    if (scratch3) {
    done28:;
        if (load<U8>(scratch3, 0)) {
            value1 = scratch3;
            do {
                input = recordreaders592(value1, 44u);
                if (input) {
                    word1 = input - value1;
                    goto done36;
                }
                word1 = textlength(value1);
            done36:;
                scratch8 = word1;
                value2 = 0u;
                value6 = 1u;
                value9 = load<U32>(4612192u, 0);
                if (textlength(value9) != scratch8) goto done38;
                if (recordreaders619(value9, value1, scratch8)) goto done38;
                value6 = 0u;
                word2 = load<U32>(4612200u, 0);
                value2 = reinterpret_cast<U32(*)(U32)>(word2)(0u);
            done38:;
                if (!input) goto done33;
                if (!load<U8>(input, 1)) goto done33;
                value1 = input + 1u;
            } while (!value2);
            goto done33;
        }
        word2 = load<U32>(4612200u, 0);
        value2 = reinterpret_cast<U32(*)(U32)>(word2)(0u);
    done33:;
        if (value2) goto done26;
        store<U32>(frame, 16, scratch3);
        sdlerror(396727u, (frame + 16u));
        goto done19;
    }
    word2 = load<U32>(4612200u, 0);
    value2 = reinterpret_cast<U32(*)(U32)>(word2)(0u);
    if (!value2) goto done20;
done26:;
    store<U32>(6568176u, 0, value2);
    word2 = load<U32>(((value6 << 2) + 4576748u), 0u);
    store<U32>(value2, 0, load<U32>(word2, 0));
    input = load<U32>(6568176u, 0);
    store<U32>(input, 348, 0u);
    store<U32>(input, 392, 1u);
    store<U64>(input, 408, 12884901891ull);
    store<U32>(input, 772, 0u);
    store<U64>(input, 416, 2ull);
    store<U64>(input, 440, 0ull);
    store<U64>(input, 432, 4294967296ull);
    store<U64>(input, 424, 16ull);
    store<U64>(input, 448, 0ull);
    store<U64>(input, 456, 0ull);
    store<U32>(input, 464, 0u);
    store<U64>(input, 508, 1ull);
    value1 = input + 484u;
    store<U32>(value1, 0, 4u);
    scratch3 = input + 476u;
    store<U32>(scratch3, 0, 0u);
    store<U64>(input, 468, 12884901887ull);
    value2 = load<U32>(input, 232);
    if (value2) {
        word1 = input;
        word2 = value1;
        word3 = input + 472u;
        reinterpret_cast<void(*)(U32, U32, U32, U32)>(value2)(word1, word2, word3, scratch3);
        input = load<U32>(6568176u, 0);
    }
    store<U32>(input, 504, 0u);
    store<U32>(input, 480, 0u);
    store<U64>(input, 496, 0ull);
    store<U64>(input, 488, 4294967296ull);
    input = load<U32>(6567992u, 0) + 1u;
    store<U32>(6567992u, 0, input);
    store<U32>(load<U32>(6568176u, 0), 784u, input);
    value1 = load<U32>(6567992u, 0) + 1u;
    store<U32>(6567992u, 0, value1);
    input = load<U32>(6568176u, 0);
    store<U32>(input, 788, value1);
    word2 = load<U32>(input, 4);
    if (S32(reinterpret_cast<U32(*)(U32)>(word2)(input)) < 0) {
        indirect1137();
        goto done18;
    }
    value1 = load<U32>(6568176u, 0);
    if (!load<U32>(value1, 372)) {
        indirect1137();
        sdlerror(372145u, 0u);
        goto done18;
    }
    value2 = readenv(415362u);
    input = load<U32>(6564616u, 0);
    word1 = input;
    if (!word1) goto done48;
    do {
        word2 = load<U32>(input, 0);
        if (!comparetext(415362u, word2)) {
            if (value2) {
                if (load<U32>(input, 8) != 2u) goto done47;
            }
            value2 = load<U32>(input, 4);
            goto done48;
        }
        input = load<U32>(input, 16);
    } while (input);
done48:;
    if (!value2) goto done46;
done47:;
    input = load<U8>(value2, 0);
    word1 = input;
    if (!word1) goto done46;
    if (input == 48u) goto done46;
    if (!(recordreaders522(value2, 394568u))) {
    done46:;
        if (!value1) goto done43;
        if (load<U32>(value1, 360)) goto done44;
        store<U32>(value1, 360, 1u);
        input = load<U32>(value1, 284);
        word1 = input;
        if (!word1) goto done44;
        word1 = value1;
        word2 = input;
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        value1 = load<U32>(6568176u, 0);
    }
    if (!value1) goto done43;
done44:;
    input = load<U32>(value1, 308);
    word1 = input;
    if (!word1) goto done43;
    if (reinterpret_cast<U32(*)(U32)>(input)(value1)) goto done42;
done43:;
    strings752(771u, 1u);
    strings752(770u, 1u);
    value1 = load<U32>(6568176u, 0);
    if (!value1) goto done42;
    input = load<U32>(value1, 380);
    word1 = input;
    if (!word1) goto done52;
    do {
        if (!(!(U32(load<U8>(input, 49)) & 2u))) goto branch55;
        input = load<U32>(input, 172);
    } while (input);
    goto done53;
branch55:;
    scratch3 = load<U32>(value1, 312);
    if (!scratch3) goto done52;
    word1 = value1;
    word2 = input;
    reinterpret_cast<void(*)(U32, U32)>(scratch3)(word1, word2);
    value1 = load<U32>(6568176u, 0);
done53:;
    if (!value1) goto done42;
done52:;
    input = load<U32>(value1, 288);
    word1 = input;
    if (!word1) goto done42;
    word1 = value1;
    word2 = input;
    reinterpret_cast<void(*)(U32)>(word2)(word1);
done42:;
    word1 = load<U8>(6563248u, 0);
done22:;
    store<U8>(word0, 0, (word1 + 1u));
    value4 = value4 | 32u;
branch21:;
    if (!(value7 & 16u)) goto branch56;
    word0 = 6563236u;
    input = load<U8>(6563236u, 0);
    if (input) {
        word1 = input;
        goto done57;
    }
    if (load<U32>(6563300u, 0)) {
        indirect1808();
    }
    store<U64>(6563480u, 0, 0ull);
    store<U64>(6563472u, 0, 0ull);
    store<U64>(6563464u, 0, 0ull);
    store<U64>(6563456u, 0, 0ull);
    store<U64>(6563448u, 0, 0ull);
    store<U64>(6563440u, 0, 0ull);
    store<U64>(6563432u, 0, 0ull);
    store<U64>(6563424u, 0, 0ull);
    value1 = readenv(415330u);
    input = load<U32>(6564616u, 0);
    word1 = input;
    if (!word1) goto done66;
    do {
        word2 = load<U32>(input, 0);
        if (!comparetext(415330u, word2)) {
            if (value1) {
                if (load<U32>(input, 8) != 2u) goto done65;
            }
            value1 = load<U32>(input, 4);
            goto done66;
        }
        input = load<U32>(input, 16);
    } while (input);
done66:;
    if (!value1) goto done64;
done65:;
    if (!load<U8>(value1, 0)) goto done64;
    value6 = 0u;
    input = value1;
    value2 = 0u;
repeat70:;
    if (!load<U8>(input, 0)) goto done71;
    if (value2) goto done71;
    value2 = 0u;
    scratch3 = recordreaders592(input, 44u);
    if (scratch3) {
        word1 = scratch3 - input;
        goto done77;
    }
    word1 = textlength(input);
done77:;
    switch ((word1 - 4u)) {
        case 0: goto done75;
        case 1: goto done74;
        case 2: goto done72;
        case 3: goto done72;
        case 4: goto done72;
        case 5: goto done72;
        case 6: goto done76;
        default: goto done72;
    }
done76:;
    if (recordreaders619(383847u, input, 10u)) goto done72;
    word1 = 4561304u;
    goto done73;
done75:;
    if (recordreaders619(386065u, input, 4u)) goto done72;
    word1 = 4561272u;
    goto done73;
done74:;
    if (recordreaders619(363943u, input, 5u)) goto done72;
    word1 = 4561288u;
done73:;
    input = word1;
    value2 = fillmemory(6563308u, 0u, 104u);
    store<U64>(6563300u, 0, load<U64>(input, 0));
    value6 = 1u;
    word2 = load<U32>(input, 8);
    value2 = reinterpret_cast<U32(*)(U32)>(word2)(value2);
done72:;
    input = scratch3 + 1u;
    if (scratch3) goto repeat70;
done71:;
    if (!value2) {
        if (value6) goto done61;
        store<U32>(frame, 0, value1);
        sdlerror(396744u, frame);
        goto done61;
    done64:;
        word1 = fillmemory(6563308u, 0u, 104u);
        store<U32>(6563304u, 0, 378655u);
        store<U32>(6563300u, 0, 383847u);
        store<U32>(6563372u, 0, 1u);
        store<U32>(6563344u, 0, 1382u);
        store<U32>(6563312u, 0, 1383u);
        store<U32>(6563352u, 0, 1384u);
        store<U32>(6563364u, 0, 1u);
        store<U32>(6563348u, 0, 1384u);
        store<U8>(frame, 32, 0u);
        if (!(browsercall3(4633926u, (frame + 32u), 0u))) goto done62;
        store<U8>(frame, 175, 0u);
        input = (browsercall3(4634073u, (frame + 175u), 0u)) != 0u;
        store<U32>(6563376u, 0, input);
        store<U32>(6563368u, 0, input);
    }
    word2 = clientstate::allocatehook::get();
    input = reinterpret_cast<U32(*)(U32)>(word2)(12u);
    word1 = input;
    if (!(!word1)) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        sdlerror(370027u, 0u);
        store<U64>(input, 0, 0ull);
        store<U32>(input, 8, 0u);
        word1 = input;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done59;
    done62:;
        sdlerror(396700u, 0u);
    done61:;
        word1 = fillmemory(6563300u, 0u, 112u);
        goto done18;
    }
    sdlerror(363739u, 0u);
done59:;
    store<U32>(6563384u, 0, 0u);
    input = load<U32>(6563308u, 0);
    word1 = input;
    if (!word1) {
        store<U32>(6563308u, 0, 1385u);
        input = 1385u;
    }
    if (!load<U32>(6563312u, 0)) {
        store<U32>(6563312u, 0, 1386u);
    }
    if (!load<U32>(6563316u, 0)) {
        store<U32>(6563316u, 0, 1387u);
    }
    if (!load<U32>(6563320u, 0)) {
        store<U32>(6563320u, 0, 1388u);
    }
    if (!load<U32>(6563324u, 0)) {
        store<U32>(6563324u, 0, 1389u);
    }
    if (!load<U32>(6563328u, 0)) {
        store<U32>(6563328u, 0, 1390u);
    }
    if (!load<U32>(6563332u, 0)) {
        store<U32>(6563332u, 0, 1391u);
    }
    if (!load<U32>(6563336u, 0)) {
        store<U32>(6563336u, 0, 1392u);
    }
    if (!load<U32>(6563340u, 0)) {
        store<U32>(6563340u, 0, 1393u);
    }
    if (!load<U32>(6563344u, 0)) {
        store<U32>(6563344u, 0, 1394u);
    }
    if (!load<U32>(6563348u, 0)) {
        store<U32>(6563348u, 0, 1395u);
    }
    if (!load<U32>(6563352u, 0)) {
        store<U32>(6563352u, 0, 1396u);
    }
    if (!load<U32>(6563356u, 0)) {
        store<U32>(6563356u, 0, 1397u);
    }
    if (!load<U32>(6563360u, 0)) {
        store<U32>(6563360u, 0, 1398u);
    }
    word1 = input;
    reinterpret_cast<void(*)()>(word1)();
    word1 = load<U8>(6563236u, 0);
done57:;
    store<U8>(word0, 0, (word1 + 1u));
    value4 = value4 | 16u;
branch56:;
    if (!(value7 & 512u)) goto branch93;
    word0 = 6563264u;
    input = load<U8>(6563264u, 0);
    if (input) {
        word1 = input;
        goto done94;
    }
    scratch8 = clientmem::pushframe(1088);
    strings1017(424716u, 0u);
    strings1017(425118u, 0u);
    value1 = readenv(416803u);
    input = load<U32>(6564616u, 0);
    word1 = input;
    if (!word1) goto done97;
    do {
        word2 = load<U32>(input, 0);
        if (!comparetext(416803u, word2)) {
            if (value1) {
                if (load<U32>(input, 8) != 2u) goto done96;
            }
            value1 = load<U32>(input, 4);
            goto done97;
        }
        input = load<U32>(input, 16);
    } while (input);
done97:;
    if (!value1) goto done95;
done96:;
    if (!load<U8>(value1, 0)) goto done95;
    if (strings456(scratch8, value1, 1024u) > 1023u) goto done95;
    input = browserhooks1346(scratch8, 401654u);
    word1 = input;
    if (!word1) {
        sdlerror(373639u, 0u);
        goto done95;
    }
    word2 = load<U32>(input, 0);
    value1 = U32(reinterpret_cast<U64(*)(U32)>(word2)(input));
    scratch3 = value1 + 1u;
    word2 = clientstate::allocatehook::get();
    scratch3 = reinterpret_cast<U32(*)(U32)>(word2)((scratch3 ? scratch3 : 1u));
    if (!scratch3) {
        word2 = load<U32>(input, 16);
        word1 = reinterpret_cast<U32(*)(U32)>(word2)(input);
        sdlerror(363691u, 0u);
        goto done95;
    }
    clientstate::allocations::set((clientstate::allocations::get() + 1u));
    word5 = load<U32>(input, 8);
    value2 = reinterpret_cast<U32(*)(U32, U32, U32, U32)>(word5)(input, scratch3, value1, 1u);
    word2 = load<U32>(input, 16);
    word1 = reinterpret_cast<U32(*)(U32)>(word2)(input);
    if (value2 != 1u) {
        word1 = scratch3;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        sdlerror(418227u, 0u);
        goto done95;
    }
    value2 = value1 + scratch3;
    store<U8>(value2, 0, 0u);
    if (S32(value1) > 0) {
        input = scratch3;
        do {
            value1 = value2;
            value6 = recordreaders592(input, 10u);
            if (value6) {
                store<U8>(value6, 0, 0u);
                value1 = value6;
            }
            value6 = buffers675(input, 418447u);
            if (!value6) goto done107;
            value6 = value6 + 9u;
            value9 = recordreaders592(value6, 44u);
            if (!value9) goto done107;
            value9 = value9 - value6;
            if ((value9 + 2u) > 63u) goto done107;
            value10 = scratch8 + 1024u;
            word2 = value6;
            value6 = value9 + 1u;
            word1 = strings456(value10, word2, value6);
            if (recordreaders619(value10, 383858u, value6)) goto done107;
            strings1017(input, 1u);
        done107:;
            input = value1 + 1u;
            word1 = input;
        } while (word1 < value2);
    }
    word1 = scratch3;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done95:;
    value1 = readenv(416389u);
    input = load<U32>(6564616u, 0);
    word1 = input;
    if (!word1) goto done110;
    do {
        word2 = load<U32>(input, 0);
        if (!comparetext(416389u, word2)) {
            if (value1) {
                if (load<U32>(input, 8) != 2u) goto done109;
            }
            value1 = load<U32>(input, 4);
            goto done110;
        }
        input = load<U32>(input, 16);
    } while (input);
done110:;
    if (!value1) goto done108;
done109:;
    if (!load<U8>(value1, 0)) goto done108;
    input = textlength(value1);
    scratch3 = input + 1u;
    word2 = clientstate::allocatehook::get();
    scratch3 = reinterpret_cast<U32(*)(U32)>(word2)((scratch3 ? scratch3 : 1u));
    if (scratch3) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
    }
    value1 = copymemory(scratch3, value1, input);
    store<U8>((value1 + input), 0u, 0u);
    input = value1;
repeat115:;
    scratch3 = recordreaders592(input, 10u);
    if (scratch3) {
        store<U8>(scratch3, 0, 0u);
        strings1017(input, 2u);
        input = scratch3 + 1u;
        goto repeat115;
    }
    strings1017(input, 2u);
    if (!value1) goto done108;
    word1 = value1;
    word2 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word2)(word1);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done108:;
    strings660(415244u, 1408u, 0u);
    strings660(414604u, 1409u, 0u);
    clientmem::popframe(scratch8, 1088);
    word2 = clientstate::allocatehook::get();
    input = reinterpret_cast<U32(*)(U32)>(word2)(12u);
    if (input) {
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        sdlerror(370027u, 0u);
        store<U64>(input, 0, 0ull);
        store<U32>(input, 8, 0u);
        word1 = input;
        word2 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word2)(word1);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
        goto done117;
    }
    sdlerror(363739u, 0u);
done117:;
    strings660(414925u, 1399u, 0u);
    if (S32(initsdl(16384u)) < 0) goto done18;
    input = 0u;
    scratch3 = clientmem::pushframe(1440);
    store<U32>(6567928u, 0, 0u);
    value1 = 4294967295u;
    if (browsercall286() == 4294967295u) {
        sdlerror(399774u, 0u);
        goto done119;
    }
    value1 = browsercall275();
    if (S32(value1) > 0) {
        do {
            if (!(browsercall264(input, (scratch3 + 8u)))) {
                word1 = strings1764(input, (scratch3 + 8u), input);
            }
            ++input;
            word1 = input;
        } while (word1 != value1);
    }
    value1 = 0u;
    if (!(!browsercall9(0u, 0u, 1410u, 2u))) {
        input = load<U32>(6567940u, 0);
        if (input) {
            do {
                value1 = load<U32>(input, 1320);
                value2 = load<U32>(input, 8);
                if (value2) {
                    word1 = value2;
                    word2 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word2)(word1);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                value2 = load<U32>(input, 4);
                if (value2) {
                    word1 = value2;
                    word2 = clientstate::freehook::get();
                    reinterpret_cast<void(*)(U32)>(word2)(word1);
                    clientstate::allocations::set((clientstate::allocations::get() - 1u));
                }
                word1 = input;
                word2 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word2)(word1);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
                input = value1;
            } while (input);
        }
        store<U32>(6567940u, 0, 0u);
        store<U32>(6567936u, 0, 0u);
        store<U32>(6567928u, 0, 0u);
        store<U32>(6567932u, 0, 0u);
        word1 = browsercall9(0u, 0u, 0u, 2u);
        word1 = browsercall8(0u, 0u, 0u, 2u);
        sdlerror(386822u, 0u);
        goto done124;
    }
    if (!browsercall8(0u, 0u, 1411u, 2u)) goto done119;
    input = load<U32>(6567940u, 0);
    if (input) {
        do {
            value1 = load<U32>(input, 1320);
            value2 = load<U32>(input, 8);
            if (value2) {
                word1 = value2;
                word2 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word2)(word1);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            value2 = load<U32>(input, 4);
            if (value2) {
                word1 = value2;
                word2 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word2)(word1);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word1 = input;
            word2 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word2)(word1);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            input = value1;
        } while (input);
    }
    store<U32>(6567940u, 0, 0u);
    store<U32>(6567936u, 0, 0u);
    store<U32>(6567928u, 0, 0u);
    store<U32>(6567932u, 0, 0u);
    word1 = browsercall9(0u, 0u, 0u, 2u);
    word1 = browsercall8(0u, 0u, 0u, 2u);
    sdlerror(386780u, 0u);
done124:;
    value1 = 4294967295u;
done119:;
    clientmem::popframe(scratch3, 1440);
    if (S32(value1) < 0) goto done18;
    word1 = load<U8>(6563264u, 0);
done94:;
    store<U8>(word0, 0, (word1 + 1u));
    value4 = value4 | 512u;
branch93:;
    if (value7 & 8192u) {
        word0 = 6563280u;
        input = load<U8>(6563280u, 0);
        if (input) {
            word1 = input;
            goto done135;
        }
        value1 = load<U32>(6564528u, 0);
        input = (load<U32>(6564532u, 0) * 12u) + 12u;
        word3 = clientstate::reallochook::get();
        input = reinterpret_cast<U32(*)(U32, U32)>(word3)(value1, ((input | value1) ? input : 1u));
        if (value1) goto done138;
        if (!input) goto done138;
        clientstate::allocations::set((clientstate::allocations::get() + 1u));
        goto done137;
    done138:;
        if (input) {
        done137:;
            store<U32>(6564528u, 0, input);
            value1 = load<U32>(6564532u, 0);
            input = input + (value1 * 12u);
            store<U64>(input, 4, 0ull);
            store<U32>(input, 0, 1400u);
            store<U32>(6564532u, 0, (value1 + 1u));
        }
        input = 0u;
    repeat139:;
        if (S32(load<U32>(6567928u, 0)) > S32(input)) {
            if (!(!strings1349(input))) {
                store<U32>(frame, 40, input);
                store<U32>(frame, 32, 1619u);
                word1 = pushevent((frame + 32u));
            }
            ++input;
            goto repeat139;
        }
        word1 = load<U8>(6563280u, 0);
    done135:;
        store<U8>(word0, 0, (word1 + 1u));
        value4 = value4 | 8192u;
    }
    word0 = 0u;
    if (value7 & 4096u) {
        sdlerror(370061u, 0u);
        goto done18;
    done20:;
        sdlerror(398184u, 0u);
    done19:;
        indirect1807();
        strings1806();
        strings1136(16384u);
    done18:;
        strings1136(value4);
        word0 = 4294967295u;
    }
    input = word0;
    clientmem::popframe(frame, 176);
    return input;
}

// 原函式 1194
U32 initdrag(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0;
    store<U32>(arg1, 4, arg3);
    store<U16>(arg1, 0, arg2);
    recordwriters466((arg1 + 8u), 60.0f);
    store<U64>(arg1, 304, 4575657222473777152ull);
    store<U64>(arg1, 296, 4575657221408423936ull);
    store<U8>(arg1, 292, 0u);
    store<U8>(arg1, 284, 0u);
    arg3 = newblock(632u);
    store<U32>(arg3, 0, 443412u);
    owners424((arg3 + 4u));
    store<U32>(arg3, 439, 0u);
    store<U32>(arg3, 436, 0u);
    store<U32>(arg3, 624, 0u);
    store<U32>(arg3, 576, 0u);
    store<U64>(arg3, 568, 0ull);
    store<U32>(arg3, 520, 0u);
    store<U64>(arg3, 512, 0ull);
    store<U32>(arg3, 464, 0u);
    store<U64>(arg3, 456, 0ull);
    store<U32>(arg3, 448, 4294967295u);
    store<U8>(arg3, 445, 0u);
    store<U16>(arg3, 443, 257u);
    store<U16>(arg3, 628, 0u);
    store<U32>(arg3, 0, 4428252u);
    store<U8>(arg1, 376, 4u);
    store<U32>(arg1, 320, 0u);
    store<U32>(arg1, 312, arg3);
    if (U32(load<U8>(arg1, 16)) != (arg2 & 255u)) goto done5;
    if (U32(load<U8>(arg1, 17)) != ((arg2 & 65280u) >> 8)) goto done5;
    value3 = load<F32>(arg1, 12);
    goto done4;
done5:;
    store<U16>(arg1, 16, arg2);
    store<U8>(arg1, 36, 1u);
    value3 = load<F32>(arg1, 12);
    if (!(value3 == -1.0f)) {
        if (!(arg2 & 255u)) {
            arg2 = 0u;
            goto done4;
        }
        arg2 = 1u;
        value4 = (value3 * 16.0f) / 60.0f;
        if (value4 == load<F32>(arg1, 156)) goto done4;
        store<F32>(arg1, 156, value4);
        if (load<U8>(arg1, 116)) {
            store<U8>(arg1, 116, 0u);
        }
        if (!load<U8>(arg1, 128)) goto done4;
        store<U8>(arg1, 128, 0u);
    done4:;
        if (value3 == 60.0f) goto done2;
    }
    store<U8>(arg1, 36, 1u);
    store<U32>(arg1, 12, 1114636288u);
    if (!(arg2 & 255u)) goto done2;
    if (load<F32>(arg1, 156) == 16.0f) goto done2;
    store<U32>(arg1, 156, 1098907648u);
    if (load<U8>(arg1, 116)) {
        store<U8>(arg1, 116, 0u);
    }
    if (!load<U8>(arg1, 128)) goto done2;
    store<U8>(arg1, 128, 0u);
done2:;
    store<U8>(arg1, 9, 0u);
    return arg1;
}

// 原函式 1195
void growdrags(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value6 = 0;
    U32 allocatedblock;
    U32 word0;
    value2 = load<U32>(5189048u, 0);
    if (input > value2) {
        value1 = value2 ? (value2 << 1) : 1u;
        do {
            value2 = value1;
            value1 = value2 << 1;
        } while (input > value2);
        value4 = load<U32>(5189052u, 0);
        allocatedblock = allocblock((value2 * 384u));
        if (load<U32>(5189044u, 0)) {
            do {
                input = value3 * 384u;
                value1 = allocatedblock + input;
                input = input + value4;
                store<U64>(value1, 0, load<U64>(input, 0));
                recordwriters432((value1 + 8u), (input + 8u));
                store<U32>(value1, 308, load<U32>(input, 308));
                store<U64>(value1, 300, load<U64>(input, 300));
                store<U64>(value1, 292, load<U64>(input, 292));
                store<U64>(value1, 284, load<U64>(input, 284));
                value6 = load<U32>(input, 312);
                store<U32>(input, 312, 0u);
                store<U32>(value1, 312, value6);
                store<U64>(value1, 320, load<U64>(input, 320));
                store<U64>(value1, 328, load<U64>(input, 328));
                store<U64>(value1, 336, load<U64>(input, 336));
                store<U64>(value1, 344, load<U64>(input, 344));
                store<U64>(value1, 352, load<U64>(input, 352));
                store<U64>(value1, 360, load<U64>(input, 360));
                store<U64>(value1, 368, load<U64>(input, 368));
                store<U64>(value1, 376, load<U64>(input, 376));
                word0 = indirect908(input);
                ++value3;
                word0 = value3;
            } while (word0 < load<U32>(5189044u, 0));
        }
        freeblock(value4);
        store<U32>(5189052u, 0, allocatedblock);
        store<U32>(5189048u, 0, value2);
    }
}

// 原函式 1407
void displaybounds(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, word1;
    frame = clientmem::pushframe(16);
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    value3 = load<U32>(value2, 372);
    if (!U32(U32(S32(value3) > S32(arg1)) & U32(S32(arg1) >= 0))) {
        store<U32>(frame, 0, (value3 - 1u));
        sdlerror(401236u, frame);
        goto done2;
    }
    if (!arg2) goto done2;
    value3 = load<U32>(value2, 376);
    value5 = load<U32>(value2, 16);
    if (value5) {
        if (!(reinterpret_cast<U32(*)(U32, U32, U32)>(value5)(value2, (value3 + (arg1 * 72u)), arg2))) goto done2;
    }
    if (!arg1) {
        store<U64>(arg2, 0, 0ull);
        goto done6;
    }
    displaybounds((arg1 - 1u), arg2);
    word1 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, (word1 + load<U32>(arg2, 8)));
done6:;
    arg1 = value3 + (arg1 * 72u);
    store<U32>(arg2, 8, load<U32>(arg1, 40));
    store<U32>(arg2, 12, load<U32>(arg1, 44));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1514
void initregistry(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 allocatedblock;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, word0, word1, word2;
    F64 value15 = 0, value16 = 0;
    F64 time_ms;
    frame = clientmem::pushframe(96);
    store<U32>(input, 8, 128u);
    store<U64>(input, 0, 0ull);
    store<U64>(input, 40, 0ull);
    store<U64>(input, 84, 0ull);
    store<U64>(input, 128, 0ull);
    store<U64>(input, 12, 0ull);
    store<U64>(input, 20, 0ull);
    store<U64>(input, 28, 0ull);
    store<U64>(input, 56, 0ull);
    store<U64>(input, 48, 549755813888ull);
    store<U64>((input + 64u), 0u, 0ull);
    store<U64>(input, 72, 0ull);
    store<U64>(input, 100, 0ull);
    store<U64>(input, 92, 549755813888ull);
    store<U64>(input, 108, 0ull);
    store<U64>(input, 116, 0ull);
    store<U64>(input, 136, 549755813888ull);
    store<U64>(input, 144, 0ull);
    store<U64>(input, 152, 0ull);
    store<U64>(input, 160, 0ull);
    store<U64>(input, 180, 549755813888ull);
    store<U64>(input, 172, 0ull);
    store<U64>(input, 188, 0ull);
    store<U64>(input, 196, 0ull);
    store<U64>(input, 204, 0ull);
    store<U32>(input, 216, 4432096u);
    store<U32>(input, 228, 0u);
    store<U64>(input, 220, 0ull);
    store<U64>(input, 236, 0ull);
    store<U64>(input, 244, 0ull);
    store<U64>(input, 256, 0ull);
    store<U32>(input, 252, 128u);
    store<U64>(input, 264, 0ull);
    store<U64>(input, 272, 0ull);
    store<U64>(input, 284, 0ull);
    store<U64>(input, 292, 549755813888ull);
    store<U64>(input, 300, 0ull);
    store<U64>(input, 308, 0ull);
    store<U64>(input, 316, 0ull);
    store<U64>(input, 336, 549755813888ull);
    store<U64>(input, 328, 0ull);
    store<U64>(input, 360, 0ull);
    store<U64>(input, 352, 0ull);
    store<U64>(input, 344, 0ull);
    store<U64>(input, 388, 0ull);
    store<U64>(input, 380, 0ull);
    store<U64>(input, 372, 0ull);
    store<U64>(input, 416, 0ull);
    store<U32>(input, 396, 128u);
    store<U64>(input, 408, 0ull);
    store<U64>(input, 400, 0ull);
    store<U64>(input, 432, 0ull);
    store<U32>(input, 440, 0u);
    store<U32>(input, 428, 4432096u);
    store<U64>(input, 448, 0ull);
    store<U64>(input, 456, 0ull);
    store<U32>(input, 464, 128u);
    store<U64>(input, 484, 0ull);
    store<U64>(input, 476, 0ull);
    store<U64>(input, 468, 0ull);
    store<U32>(input, 508, 0u);
    store<U64>(input, 500, 0ull);
    store<U32>(input, 496, 4432096u);
    store<U32>(input, 540, 0u);
    store<U64>(input, 532, 0ull);
    store<U64>(input, 524, 0ull);
    store<U64>(input, 516, 0ull);
    store<U32>(input, 544, 128u);
    store<U64>(input, 564, 0ull);
    store<U64>(input, 556, 0ull);
    store<U64>(input, 548, 0ull);
    store<U64>(input, 584, 549755813888ull);
    store<U64>(input, 576, 0ull);
    store<U64>(input, 608, 0ull);
    store<U64>(input, 600, 0ull);
    store<U64>(input, 592, 0ull);
    store<U64>(input, 628, 549755813888ull);
    store<U64>(input, 620, 0ull);
    store<U64>(input, 652, 0ull);
    store<U64>(input, 644, 0ull);
    store<U64>(input, 636, 0ull);
    store<U32>(input, 676, 0u);
    store<U64>(input, 668, 0ull);
    store<U32>(input, 664, 4432096u);
    store<U64>(input, 692, 0ull);
    store<U64>(input, 684, 0ull);
    store<U32>(input, 700, 128u);
    store<U64>(input, 720, 0ull);
    store<U64>(input, 712, 0ull);
    store<U64>(input, 704, 0ull);
    store<U32>(input, 744, 0u);
    store<U64>(input, 736, 0ull);
    store<U32>(input, 732, 4432096u);
    store<U64>(input, 760, 0ull);
    store<U64>(input, 752, 0ull);
    store<U32>(input, 768, 128u);
    store<U64>(input, 788, 0ull);
    store<U64>(input, 780, 0ull);
    store<U64>(input, 772, 0ull);
    store<U64>(input, 816, 0ull);
    store<U64>(input, 808, 0ull);
    store<U64>(input, 800, 0ull);
    store<U32>(input, 824, 128u);
    store<U64>(input, 844, 0ull);
    store<U64>(input, 836, 0ull);
    store<U64>(input, 828, 0ull);
    store<U32>(input, 868, 0u);
    store<U64>(input, 860, 0ull);
    store<U32>(input, 856, 4432096u);
    store<U64>(input, 884, 0ull);
    store<U64>(input, 876, 0ull);
    store<U32>(input, 892, 128u);
    store<U64>(input, 912, 0ull);
    store<U64>(input, 904, 0ull);
    store<U64>(input, 896, 0ull);
    store<U32>(input, 936, 0u);
    store<U64>(input, 928, 0ull);
    store<U32>(input, 924, 4432096u);
    store<U32>(input, 968, 0u);
    store<U64>(input, 960, 0ull);
    store<U64>(input, 952, 0ull);
    store<U64>(input, 944, 0ull);
    store<U32>(input, 972, 128u);
    store<U64>(input, 992, 0ull);
    store<U64>(input, 984, 0ull);
    store<U64>(input, 976, 0ull);
    store<U32>(input, 1016, 0u);
    store<U64>(input, 1008, 0ull);
    store<U32>(input, 1004, 4432096u);
    store<U64>((input + 1032u), 0u, 0ull);
    store<U64>((input + 1024u), 0u, 0ull);
    store<U32>(input, 1040, 128u);
    store<U64>((input + 1060u), 0u, 0ull);
    store<U64>((input + 1052u), 0u, 0ull);
    store<U64>((input + 1044u), 0u, 0ull);
    store<U32>((input + 1084u), 0u, 0u);
    store<U64>((input + 1076u), 0u, 0ull);
    store<U32>(input, 1072, 4432096u);
    store<U64>((input + 1100u), 0u, 0ull);
    store<U64>((input + 1092u), 0u, 0ull);
    store<U32>(input, 1108, 128u);
    store<U64>((input + 1128u), 0u, 0ull);
    store<U64>((input + 1120u), 0u, 0ull);
    store<U64>((input + 1112u), 0u, 0ull);
    store<U64>((input + 1180u), 0u, 0ull);
    store<U64>((input + 1172u), 0u, 0ull);
    store<U64>((input + 1164u), 0u, 0ull);
    store<U64>((input + 1156u), 0u, 0ull);
    store<U64>((input + 1148u), 0u, 0ull);
    store<U64>(input, 1140, 0ull);
    store<U32>(input, 1188, 128u);
    store<U64>((input + 1208u), 0u, 0ull);
    store<U64>((input + 1200u), 0u, 0ull);
    store<U64>((input + 1192u), 0u, 0ull);
    store<U32>((input + 1252u), 0u, 0u);
    store<U64>((input + 1244u), 0u, 0ull);
    store<U64>((input + 1236u), 0u, 0ull);
    store<U64>((input + 1228u), 0u, 0ull);
    store<U64>(input, 1220, 0ull);
    store<U32>(input, 1256, 128u);
    store<U64>((input + 1276u), 0u, 0ull);
    store<U64>((input + 1268u), 0u, 0ull);
    store<U64>((input + 1260u), 0u, 0ull);
    store<U64>((input + 1296u), 0u, 549755813888ull);
    store<U64>(input, 1288, 0ull);
    store<U64>((input + 1320u), 0u, 0ull);
    store<U64>((input + 1312u), 0u, 0ull);
    store<U64>((input + 1304u), 0u, 0ull);
    store<U32>((input + 1416u), 0u, 0u);
    store<U64>(input, 1408, 0ull);
    store<U8>((input + 1400u), 0u, 0u);
    store<U64>((input + 1385u), 0u, 0ull);
    store<U64>((input + 1380u), 0u, 0ull);
    store<U64>((input + 1372u), 0u, 0ull);
    store<U64>((input + 1364u), 0u, 0ull);
    store<U64>((input + 1356u), 0u, 0ull);
    store<U64>((input + 1348u), 0u, 0ull);
    store<U64>((input + 1340u), 0u, 0ull);
    store<U64>(input, 1332, 0ull);
    store<U32>(input, 1420, 1u);
    store<U8>((input + 1448u), 0u, 0u);
    store<U64>((input + 1440u), 0u, 0ull);
    store<U64>((input + 1432u), 0u, 0ull);
    store<U64>(input, 1424, 0ull);
    store<U64>((input + 1468u), 0u, 0ull);
    store<U64>((input + 1460u), 0u, 0ull);
    store<U64>(input, 1452, 0ull);
    store<U32>((input + 1488u), 0u, 0u);
    store<U64>((input + 1480u), 0u, 0ull);
    store<U32>(input, 1476, 4432080u);
    word0 = fillmemory((input + 1496u), 0u, 264u);
    value1 = newblock(29560u);
    store<U8>(value1, 24808, 0u);
    store<U32>(value1, 0, input);
    store<U8>((value1 + 24824u), 0u, 0u);
    time_ms = clockms();
    value2 = value1 + 24872u;
    store<U32>((value1 + 24888u), 0u, value2);
    store<U32>((value1 + 24864u), 0u, 0u);
    store<U64>((value1 + 24856u), 0u, 0ull);
    store<U64>((value1 + 24848u), 0u, 4417130516512768000ull);
    store<U32>((value1 + 24840u), 0u, 0u);
    store<F64>((value1 + 24832u), 0u, time_ms);
    store<U64>((value1 + 24904u), 0u, 0ull);
    store<U8>(value1, 24900, 0u);
    store<U32>((value1 + 24876u), 0u, 633u);
    store<U32>(value2, 0, 4429056u);
    store<U64>((value1 + 24912u), 0u, 0ull);
    store<U8>((value1 + 25044u), 0u, 0u);
    store<U8>((value1 + 25040u), 0u, 0u);
    store<U8>((value1 + 25032u), 0u, 0u);
    store<U8>((value1 + 25024u), 0u, 0u);
    store<U32>((value1 + 25016u), 0u, 0u);
    store<U64>((value1 + 25008u), 0u, 0ull);
    store<U8>((value1 + 25000u), 0u, 0u);
    store<U64>((value1 + 24956u), 0u, 4294967297ull);
    store<U64>((value1 + 24948u), 0u, 4575657222473777152ull);
    store<U64>((value1 + 24940u), 0u, 0ull);
    store<U8>(value1, 24936, 0u);
    store<U8>(value1, 24929, 0u);
    store<U8>((value1 + 24920u), 0u, 1u);
    store<U64>((value1 + 25056u), 0u, 0ull);
    store<U64>((value1 + 25048u), 0u, 0ull);
    store<U64>((value1 + 24964u), 0u, 0ull);
    store<U64>((value1 + 24972u), 0u, 0ull);
    store<U64>((value1 + 24980u), 0u, 0ull);
    store<U64>((value1 + 24985u), 0u, 0ull);
    store<U32>((value1 + 25064u), 0u, 1065353216u);
    store<U64>((value1 + 25068u), 0u, 0ull);
    store<U64>((value1 + 25076u), 0u, 0ull);
    store<U32>((value1 + 25084u), 0u, 1065353216u);
    word0 = fillmemory((value1 + 25088u), 0u, 252u);
    value2 = value1 + 25376u;
    store<U32>(value2, 0, 443412u);
    store<U32>((value1 + 25368u), 0u, 0u);
    store<U64>(value1, 25360, 0ull);
    store<U32>(value1, 25352, 0u);
    owners424((value1 + 25380u));
    store<U32>((value1 + 25815u), 0u, 0u);
    store<U32>((value1 + 25812u), 0u, 0u);
    store<U8>((value1 + 26064u), 0u, 0u);
    store<U8>((value1 + 26060u), 0u, 0u);
    store<U8>((value1 + 26052u), 0u, 0u);
    store<U8>((value1 + 26048u), 0u, 0u);
    store<U32>((value1 + 26012u), 0u, 4294967295u);
    store<U8>((value1 + 26010u), 0u, 0u);
    store<U16>((value1 + 26008u), 0u, 0u);
    store<U64>((value1 + 26000u), 0u, 18446744069414584320ull);
    store<U32>((value1 + 25952u), 0u, 0u);
    store<U64>((value1 + 25944u), 0u, 0ull);
    store<U32>((value1 + 25896u), 0u, 0u);
    store<U64>((value1 + 25888u), 0u, 0ull);
    store<U32>((value1 + 25840u), 0u, 0u);
    store<U64>((value1 + 25832u), 0u, 0ull);
    store<U32>((value1 + 25824u), 0u, 4294967295u);
    store<U8>((value1 + 25821u), 0u, 0u);
    store<U16>((value1 + 25819u), 0u, 257u);
    store<U64>((value1 + 26037u), 0u, 0ull);
    store<U64>((value1 + 26032u), 0u, 0ull);
    store<U64>((value1 + 26024u), 0u, 0ull);
    store<U64>((value1 + 26016u), 0u, 0ull);
    store<U32>(value1, 26075, 0u);
    store<U32>((value1 + 26078u), 0u, 0u);
    store<U64>((value1 + 26084u), 0u, 4719772410523796111ull);
    store<U8>(value1, 26123, 0u);
    store<U8>((value1 + 26108u), 0u, 0u);
    store<U8>((value1 + 26100u), 0u, 0u);
    store<U8>((value1 + 26096u), 0u, 0u);
    store<U8>((value1 + 26092u), 0u, 0u);
    store<U32>((value1 + 26124u), 0u, 16777215u);
    store<U16>((value1 + 26128u), 0u, 0u);
    store<U64>((value1 + 26132u), 0u, 4719772410523796111ull);
    store<U8>((value1 + 26160u), 0u, 0u);
    store<U8>((value1 + 26156u), 0u, 0u);
    store<U8>((value1 + 26148u), 0u, 0u);
    store<U8>((value1 + 26144u), 0u, 0u);
    store<U8>((value1 + 26140u), 0u, 0u);
    store<U8>((value1 + 26112u), 0u, 0u);
    store<U32>((value1 + 26174u), 0u, 0u);
    store<U32>(value1, 26171, 0u);
    store<U64>((value1 + 26180u), 0u, 4719772410523796111ull);
    store<U32>(value2, 0, 4429560u);
    store<U64>((value1 + 26188u), 0u, 0ull);
    value2 = value1 + 26208u;
    store<U32>(value2, 0, 443412u);
    store<U32>((value1 + 26196u), 0u, 1143087650u);
    store<U16>((value1 + 26200u), 0u, 17476u);
    owners424((value1 + 26212u));
    store<U32>((value1 + 26647u), 0u, 0u);
    store<U32>((value1 + 26644u), 0u, 0u);
    store<U32>((value1 + 26832u), 0u, 0u);
    store<U32>((value1 + 26784u), 0u, 0u);
    store<U64>((value1 + 26776u), 0u, 0ull);
    store<U32>((value1 + 26728u), 0u, 0u);
    store<U64>((value1 + 26720u), 0u, 0ull);
    store<U32>((value1 + 26672u), 0u, 0u);
    store<U64>((value1 + 26664u), 0u, 0ull);
    store<U32>((value1 + 26656u), 0u, 4294967295u);
    store<U8>((value1 + 26653u), 0u, 0u);
    store<U16>((value1 + 26651u), 0u, 257u);
    store<U32>((value1 + 26860u), 0u, 0u);
    store<U8>(value1, 26840, 0u);
    store<U16>((value1 + 26836u), 0u, 256u);
    store<U32>(value2, 0, 4428252u);
    store<U64>((value1 + 26849u), 0u, 0ull);
    store<U64>((value1 + 26844u), 0u, 0ull);
    store<U64>((value1 + 26880u), 0u, 0ull);
    store<U8>((value1 + 26872u), 0u, 0u);
    store<U8>((value1 + 26864u), 0u, 0u);
    value16 = clockms();
    if (load<U8>(4648928u, 0)) {
        value15 = load<F64>(4648920u, 0);
        goto done2;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 48, 0u);
        value2 = browserint(4614215u, 303300u, (frame + 48u));
        store<U8>(4648913u, 0, 1u);
        value2 = value2 != 0u;
        store<U8>(4648912u, 0, value2);
        goto done4;
    }
    value2 = U32(load<U8>(4648912u, 0));
done4:;
    value15 = browserdouble(((value2 & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value15);
done2:;
    store<U8>(value1, 26905, 0u);
    store<F64>(value1, 26896, (value16 - value15));
    value6 = value1 + 26912u;
    do {
        value2 = value6 + (value4 * 12u);
        store<U32>(value2, 0, 0u);
        value5 = value2 + 12u;
        store<U32>(value5, 0, 0u);
        store<U32>(value2, 20, value5);
        store<U32>(value2, 16, value5);
        value5 = value2 + 24u;
        store<U32>(value2, 32, value5);
        store<U32>(value2, 28, value5);
        store<U32>(value2, 24, 0u);
        value5 = value2 + 36u;
        store<U32>(value2, 44, value5);
        store<U32>(value2, 40, value5);
        store<U32>(value2, 36, 0u);
        value5 = value2 + 48u;
        store<U32>(value2, 56, value5);
        store<U32>(value2, 52, value5);
        store<U32>(value2, 48, 0u);
        store<U32>(value2, 8, value2);
        store<U32>(value2, 4, value2);
        value4 = value4 + 5u;
        word0 = value4;
    } while (word0 != 220u);
    value2 = load<U32>(input, 1388);
    store<U32>(input, 1388, value1);
    if (value2) {
        freeblock(indirect2282(value2));
        value1 = load<U32>(input, 1388);
    }
    store<U32>(input, 1344, 0u);
    store<U32>(5650724u, 0, (load<U32>(5650724u, 0) + 1u));
    if (U32(load<U8>(5650720u, 0)) == 2u) {
        store<U8>(5650720u, 0, 0u);
    }
    owners2347((value1 + 24900u));
    value2 = load<U32>(input, 1388);
    store<U32>(frame, 92, 0u);
    store<U64>(frame, 84, 0ull);
    store<U64>(frame, 76, 0ull);
    store<U64>(frame, 68, 0ull);
    store<U64>(frame, 60, 0ull);
    store<U8>(frame, 56, 0u);
    if (!load<U8>(6235976u, 0)) {
        store<U32>(frame, 32, 0u);
        value1 = browserint(4626668u, 303300u, (frame + 32u));
        store<U8>(6235976u, 0, 1u);
        store<U32>(6235972u, 0, value1);
    }
    if (!load<U8>(6235984u, 0)) {
        store<U32>(frame, 16, 0u);
        value1 = browserint(4626717u, 303300u, (frame + 16u));
        store<U8>(6235984u, 0, 1u);
        store<U32>(6235980u, 0, value1);
    }
    if (!load<U8>(6235992u, 0)) {
        store<U32>(frame, 0, 0u);
        value1 = browserint(4626764u, 303300u, frame);
        store<U8>(6235992u, 0, 1u);
        store<U32>(6235988u, 0, value1);
    }
    value5 = (frame + 56u) | 4u;
    assignterminatedtext(value5, load<U32>(6235972u, 0));
    store<U8>(frame, 56, 1u);
    value7 = frame + 72u;
    assignterminatedtext(value7, load<U32>(6235980u, 0));
    value9 = frame + 84u;
    assignterminatedtext(value9, load<U32>(6235988u, 0));
    value4 = load<U32>(value2, 0);
    allocatedblock = newblock(28u);
    store<U32>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 0, 4429636u);
    store<U64>(allocatedblock, 4, 0ull);
    value2 = allocblock(64u);
    store<U32>(allocatedblock, 24, value2);
    store<U32>(allocatedblock, 20, 64u);
    store<U8>(value2, 0, 95u);
    store<U32>(allocatedblock, 16, 1u);
    value8 = allocatedblock + 12u;
    value10 = U32(load<U8>(frame, 56));
    if (load<U32>(allocatedblock, 12)) {
        store<U32>(value8, 0, 0u);
    }
    value11 = load<U32>((frame + 64u), 0u);
    value12 = load<U32>(frame, 60);
    value1 = U32(load<U8>(frame, 71));
    store<U8>(value2, 1, value10);
    store<U32>(allocatedblock, 16, 2u);
    value2 = S32(S8(value1)) < 0;
    owners544(value8, (value2 ? value12 : value5), (value2 ? value11 : value1));
    word1 = load<U32>(frame, 72);
    value2 = load<U8>(frame, 83);
    value1 = S32(S8(value2)) < 0;
    word2 = load<U32>(frame, 76);
    owners544(value8, (value1 ? word1 : value7), (value1 ? word2 : value2));
    word1 = load<U32>(frame, 84);
    value2 = load<U8>(frame, 95);
    value1 = S32(S8(value2)) < 0;
    word2 = load<U32>(frame, 88);
    owners544(value8, (value1 ? word1 : value9), (value1 ? word2 : value2));
    value12 = load<U32>(value4, 1420);
    store<U32>(value4, 1420, (value12 + 1u));
    value2 = load<U32>((value4 + 1412u), 0u);
    word0 = value2;
    value13 = load<U32>(value4, 1408);
    value9 = value13 + 1u;
    word1 = value9;
    if (word0 < word1) {
        value2 = value2 ? (value2 << 1) : 4u;
        do {
            value1 = value2;
            value2 = value1 << 1;
        } while (value1 < value9);
        value10 = load<U32>((value4 + 1416u), 0u);
        value11 = allocblock((value1 << 4));
        value14 = load<U32>(value4, 1408);
        if (value14) {
            value5 = 0u;
            do {
                value2 = value5 << 4;
                value7 = value11 + value2;
                value2 = value2 + value10;
                store<U32>(value7, 0, load<U32>(value2, 0));
                store<U32>(value7, 4, load<U32>(value2, 4));
                store<U32>(value7, 8, load<U32>(value2, 8));
                store<U64>(value2, 4, 0ull);
                store<U8>(value7, 12, U32(load<U8>(value2, 12)));
                ++value5;
                word0 = value5;
            } while (word0 != value14);
        }
        freeblock(value10);
        store<U32>(value4, 1416, value11);
        store<U32>(value4, 1412, value1);
    }
    value2 = (load<U32>((value4 + 1416u), 0u)) + (value13 << 4);
    store<U32>(value2, 4, value8);
    store<U32>(value2, 0, value12);
    store<U8>(value2, 12, 1u);
    store<U32>(value2, 8, allocatedblock);
    store<U32>(value4, 1408, value9);
    textview{frame, 84}.release();
    textview{frame, 72}.release();
    textview{frame, 60}.release();
    if (!load<U8>(5634704u, 0)) {
        owners551(5634544u);
        store<U32>(5634544u, 0, 4424016u);
        store<U32>(5634680u, 0, 0u);
        store<U8>(5634672u, 0, 0u);
        store<U8>(5634616u, 0, 0u);
        store<U32>(5634608u, 0, 0u);
        store<U8>(5634600u, 0, 0u);
        store<U8>(5634592u, 0, 0u);
        store<U8>(5634588u, 0, 0u);
        store<U8>(5634576u, 0, 0u);
        store<U16>(5634568u, 0, 0u);
        store<U8>(5634704u, 0, 1u);
    }
    word0 = 5634544u;
    word1 = load<U32>(5634544u, 0);
    word1 = load<U32>(word1, 8);
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    value1 = 1u;
    input = load<U32>(input, 1388);
    store<U8>(input, 26905, 1u);
    strings2417((input + 26905u));
    if (!load<U8>(5736305u, 0)) {
        do {
            input = mobdefinition((value1 & 255u));
            value2 = load<U8>(input, 163);
            word0 = value2;
            if (!word0) goto done23;
            value5 = mobdefinition(value2);
        repeat24:;
            value2 = load<U8>(value5, 163);
            if (value2) {
                value5 = mobdefinition(value2);
                goto repeat24;
            }
            if (input == value5) goto done23;
            store<U8>(input, 8, 0u);
            word0 = input;
            value6 = load<U8>(value5, 8);
            if (value6) {
                value2 = input + 16u;
                input = 0u;
                value8 = value5 + 16u;
                value4 = value8;
                word1 = value4;
                value7 = value6 & 3u;
                if (value7) {
                    do {
                        store<U64>(value2, 0, load<U64>(value4, 0));
                        store<U64>(value2, 8, load<U64>(value4, 8));
                        value4 = value4 + 16u;
                        value2 = value2 + 16u;
                        ++input;
                        word1 = input;
                    } while (word1 != value7);
                }
                if (((value6 - 1u) & 268435455u) > 2u) {
                    input = value8 + (value6 << 4);
                    do {
                        store<U64>(value2, 0, load<U64>(value4, 0));
                        store<U64>(value2, 8, load<U64>(value4, 8));
                        store<U64>(value2, 24, load<U64>(value4, 24));
                        store<U64>(value2, 16, load<U64>(value4, 16));
                        store<U64>(value2, 40, load<U64>(value4, 40));
                        store<U64>(value2, 32, load<U64>(value4, 32));
                        store<U64>(value2, 48, load<U64>(value4, 48));
                        store<U64>(value2, 56, load<U64>(value4, 56));
                        value2 = value2 + 64u;
                        value4 = value4 + 64u;
                        word1 = value4;
                    } while (word1 != input);
                }
                word1 = load<U8>(value5, 8);
                goto done26;
            }
            word1 = 0u;
        done26:;
            store<U8>(word0, 8, word1);
        done23:;
            ++value1;
            word0 = value1;
        } while (word0 != 85u);
        store<U8>(5736305u, 0, 1u);
    }
    if (load<U8>(6303256u, 0)) {
        store<U8>(6303256u, 0, 0u);
    }
    if (!load<U32>(5401440u, 0)) goto done32;
    input = load<U32>(5401444u, 0);
    word0 = input;
    if (!word0) goto done32;
    store<U32>(5401440u, 0, 0u);
    word0 = load<U32>(5401432u, 0);
    store<U8>(((fillmemory(word0, 128u, (input + 8u))) + input), 0u, 255u);
    store<U32>(5401448u, 0, U32(U32(input == 7u) ? 6u : (input - (input >> 3))));
done32:;
    store<U64>(5401480u, 0, 0ull);
    store<U64>(5401472u, 0, 0ull);
    store<U64>(5401464u, 0, 0ull);
    store<U64>(5401456u, 0, 0ull);
    if (!(U32(load<U8>(6243840u, 0)) & 1u)) {
        paths451();
        store<U8>(6243840u, 0, 1u);
    }
    if (load<U8>(6243808u, 0)) {
        store<U8>(6243802u, 0, 0u);
    }
    clientmem::popframe(frame, 96);
}

// 原函式 1585
void flushicon(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, frame = 0, value5 = 0, word0;
    U32 allocatedblock;
    frame = clientmem::pushframe(32);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandbytes::get();
    store<U64>(4648944u, 0, 0ull);
    value3 = clientstate::commanddata::get();
    clientstate::commanddata::set(0u);
    store<U32>(frame, 16, value3);
    store<U32>(frame, 20, value2);
    word0 = browserint(4625431u, 4423038u, (frame + 16u));
    freeblock(value3);
    store<U64>(4648940u, 0, 0ull);
    value3 = clientstate::commandcapacity::get();
    word0 = value3;
    value5 = value2 + (value2 >> 4);
    if (word0 < value5) {
        value3 = value3 ? (value3 << 1) : 64u;
        do {
            value2 = value3;
            value3 = value2 << 1;
        } while (value2 < value5);
        value3 = clientstate::commanddata::get();
        allocatedblock = allocblock(value2);
        freeblock(value3);
        clientstate::commanddata::set(allocatedblock);
        clientstate::commandcapacity::set(value2);
    }
    store<U32>(frame, 0, load<U32>(arg2, 228));
    value3 = browserint(4614526u, 303300u, frame);
    value2 = textlength(value3);
    if (value2 < 4294967280u) {
        if (value2 >= 11u) {
            value5 = (value2 + 16u) & 4294967280u;
            arg2 = newblock(value5);
            store<U32>(arg1, 8, (value5 | 2147483648u));
            store<U32>(arg1, 0, arg2);
            store<U32>(arg1, 4, value2);
            arg1 = arg2;
            goto done7;
        }
        store<U8>(arg1, 11, value2);
        if (value2) {
        done7:;
            word0 = copymemory(arg1, value3, value2);
        }
        store<U8>((arg1 + value2), 0u, 0u);
        freeblock(value3);
        clientmem::popframe(frame, 32);
        return;
    }
    abortapp();
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1922
void destroywindow(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0, word1, word3;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    value1 = load<U32>(6568176u, 0);
    if (!value1) {
        sdlerror(399562u, 0u);
        goto done2;
    }
    if (input) {
        if (load<U32>(input, 0) == (value1 + 388u)) goto done4;
    }
    sdlerror(365336u, 0u);
    goto done2;
done4:;
    store<U32>(input, 124, 1u);
    if ((load<U32>(input, 48) & 2052u) != 4u) goto done6;
    store<U32>(input, 120, 1u);
    indirect699(input, 0u);
    value2 = load<U32>(6568176u, 0);
    value1 = load<U32>(value2, 88);
    if (value1) {
        reinterpret_cast<void(*)(U32, U32)>(value1)(value2, input);
    }
    store<U32>(input, 120, 0u);
    value1 = load<U32>(input, 48);
    if (!(value1 & 4u)) goto done6;
    store<U32>(input, 48, ((value1 & 4294967283u) | 8u));
    indirect699(input, 0u);
    value1 = load<U32>(6563512u, 0);
    if (value1) {
        if ((U32(load<U8>(value1, 0)) & 1u)) goto done6;
    }
    store<U64>(value3, 24, 0ull);
    store<U8>(value3, 20, 2u);
    store<U32>(value3, 8, 512u);
    store<U32>(value3, 16, load<U32>(input, 4));
    word0 = pushevent((value3 + 8u));
done6:;
    if (input == load<U32>(6564640u, 0)) {
        indirect1790(0u);
    }
    if (input == load<U32>(6567768u, 0)) {
        indirect1131(0u);
    }
    if (!(U32(load<U8>(input, 48)) & 2u)) goto done11;
    value4 = load<U32>(6568176u, 0);
    if (load<U32>(value4, 776) != input) goto done11;
    value1 = load<U32>(6567996u, 0);
    if (value1) {
        value5 = load<U32>(value4, 784);
        value2 = value1;
        do {
            if (!load<U32>(value2, 0)) goto done15;
            value2 = load<U32>(value2, 8);
        } while (value2);
        goto done14;
    done15:;
        if (!value5) goto done14;
        value2 = load<U32>(value2, 4);
        if (!value2) goto done14;
        if (load<U32>(value2, 0) < value5) goto done14;
        value6 = load<U32>((((value5 << 3) + value2) - 4u), 0u);
    done14:;
        if (input != value6) goto done12;
        if (!value1) goto done11;
        value2 = load<U32>(value4, 788);
        do {
            if (!load<U32>(value1, 0)) goto branch18;
            value1 = load<U32>(value1, 8);
        } while (value1);
        goto done11;
    branch18:;
        if (!value2) goto done11;
        value1 = load<U32>(value1, 4);
        if (!value1) goto done11;
        if (load<U32>(value1, 0) < value2) goto done11;
        if (!(load<U32>((((value2 << 3) + value1) - 4u), 0u))) goto done11;
        goto done12;
    }
    if (!input) goto done11;
done12:;
    word3 = load<U32>(value4, 208);
    if (reinterpret_cast<U32(*)(U32, U32, U32)>(word3)(value4, 0u, 0u)) goto done11;
    value1 = load<U32>(6568176u, 0);
    store<U64>(value1, 776, 0ull);
    indirect1763(load<U32>(value1, 784));
    word0 = load<U32>(6568176u, 0);
    indirect1763(load<U32>(word0, 788));
done11:;
    value1 = load<U32>(input, 112);
    if (value1) {
        store<U32>(value1, 0, (load<U32>(value1, 0) & 4294967291u));
        indirect715(value1);
        store<U64>(input, 112, 0ull);
    }
    value2 = load<U32>(6568176u, 0);
    if (!load<U32>(value2, 352)) goto done20;
    value1 = load<U32>(value2, 164);
    if (!value1) goto done20;
    reinterpret_cast<void(*)(U32, U32)>(value1)(value2, input);
    value2 = load<U32>(6568176u, 0);
done20:;
    value1 = load<U32>(value2, 152);
    if (value1) {
        reinterpret_cast<void(*)(U32, U32)>(value1)(value2, input);
    }
    if (!(U32(load<U8>(input, 48)) & 2u)) goto done22;
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        goto done22;
    }
    value1 = load<U32>(value2, 512);
    if (S32(value1) <= 0) goto done22;
    store<U32>(value2, 512, (value1 - 1u));
    if (value1 != 1u) goto done22;
    value1 = load<U32>(value2, 200);
    if (!value1) goto done22;
    reinterpret_cast<void(*)(U32)>(value1)(value2);
done22:;
    if (!(U32(load<U8>(input, 51)) & 16u)) goto done24;
    value2 = load<U32>(6568176u, 0);
    if (!value2) {
        sdlerror(399562u, 0u);
        goto done24;
    }
    value1 = load<U32>(value2, 804);
    if (S32(value1) <= 0) goto done24;
    store<U32>(value2, 804, (value1 - 1u));
    if (value1 != 1u) goto done24;
    value1 = load<U32>(value2, 240);
    if (!value1) goto done24;
    reinterpret_cast<void(*)(U32)>(value1)(value2);
done24:;
    value2 = 0u;
    value1 = displayindex(input);
    if (S32(value1) >= 0) {
        word0 = load<U32>(6568176u, 0);
        value2 = load<U32>(word0, 376) + (value1 * 72u);
    }
    if (input == load<U32>(value2, 60)) {
        store<U32>(value2, 60, 0u);
    }
    store<U32>(input, 0, 0u);
    value1 = load<U32>(input, 8);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    indirect715(load<U32>(input, 12));
    value1 = load<U32>(input, 104);
    if (value1) {
        word0 = value1;
        word1 = clientstate::freehook::get();
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        clientstate::allocations::set((clientstate::allocations::get() - 1u));
    }
    value2 = load<U32>(input, 160);
    if (value2) {
        do {
            store<U32>(input, 160, load<U32>(value2, 8));
            value1 = load<U32>(value2, 0);
            if (value1) {
                word0 = value1;
                word1 = clientstate::freehook::get();
                reinterpret_cast<void(*)(U32)>(word1)(word0);
                clientstate::allocations::set((clientstate::allocations::get() - 1u));
            }
            word0 = value2;
            word1 = clientstate::freehook::get();
            reinterpret_cast<void(*)(U32)>(word1)(word0);
            clientstate::allocations::set((clientstate::allocations::get() - 1u));
            value2 = load<U32>(input, 160);
        } while (value2);
    }
    value2 = load<U32>(input, 172);
    if (value2) {
        store<U32>(value2, 168, load<U32>(input, 168));
    }
    value1 = load<U32>(input, 168);
    word1 = load<U32>(6568176u, 0) + 380u;
    store<U32>((value1 ? (value1 + 172u) : word1), 0u, value2);
    word0 = input;
    word1 = clientstate::freehook::get();
    reinterpret_cast<void(*)(U32)>(word1)(word0);
    clientstate::allocations::set((clientstate::allocations::get() - 1u));
done2:;
    clientmem::popframe(value3, 64);
}

// 原函式 2248
void initappcanvas(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1, word2;
    value1 = stackptr + 4294967232u;
    stackptr = value1;
    value2 = value1 + 8u;
    browsercall80(value2);
    store<U64>(value1, 44, 4294967296ull);
    store<U64>(value1, 36, 8589934593ull);
    value2 = browsercall77(376167u, value2);
    if (value2) {
        word0 = browsercall76(value2);
        value2 = load<U32>(6568176u, 0);
        if (!value2) goto done3;
        input = load<U32>(input, 4);
        if (!input) goto done2;
        if (load<U32>(input, 0) != (value2 + 388u)) goto done2;
        value3 = load<U32>(value2, 212);
        if (value3) {
            word0 = value2;
            word1 = input;
            word2 = value1 + 4u;
            reinterpret_cast<void(*)(U32, U32, U32, U32)>(value3)(word0, word1, word2, value1);
            input = load<U32>(value1, 0);
            value2 = load<U32>(value1, 4);
            goto done5;
        }
        value2 = load<U32>(input, 24);
        store<U32>(value1, 4, value2);
        input = load<U32>(input, 28);
        store<U32>(value1, 0, input);
    done5:;
        browsercall72(0u, 0u, value2, input);
        browsercall62(0.0f, 0.0f, 0.0f, 1.0f);
        browsercall14(0u);
        browsercall361(1.0f);
        browsercall41(1u);
        browsercall340(17664u);
        clientmem::popframe(value1, 64);
        return;
    }
    word0 = writerecords(427667u, 25u, 1u, 4612208u);
    abortapp();
    __builtin_trap();
done3:;
    sdlerror(399562u, 0u);
    __builtin_trap();
done2:;
    sdlerror(365336u, 0u);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 2251
U32 opencanvas(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 copydest3;
    U32 word0;
    U32 copydest;
    U32 copydest2;
    value2 = clientstate::canvasfreecount::get();
    if (value2) {
        word0 = (clientstate::canvasfreeids::get() + (value2 << 2)) - 4u;
        value7 = load<U32>(word0, 0);
        clientstate::canvasfreecount::set((value2 - 1u));
        goto done2;
    }
    value7 = clientstate::canvasnextid::get();
    clientstate::canvasnextid::set((value7 + 1u));
done2:;
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value4 = clientstate::commandbytes::get();
    value5 = value4 + 1u;
    if (word0 >= value5) {
        value2 = clientstate::commanddata::get();
        goto done5;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value5);
    value6 = clientstate::commanddata::get();
    value2 = allocblock(value3);
    copydest = copymemory(value2, value6, value4);
    freeblock(value6);
    clientstate::commanddata::set(copydest);
    clientstate::commandcapacity::set(value3);
done5:;
    store<U8>((value2 + value4), 0u, 53u);
    clientstate::commandbytes::set(value5);
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    value2 = clientstate::commandcapacity::get();
    word0 = value2;
    value4 = value4 + 5u;
    if (word0 >= value4) {
        value2 = clientstate::commanddata::get();
        goto done9;
    }
    value2 = value2 ? (value2 << 1) : 64u;
    do {
        value3 = value2;
        value2 = value3 << 1;
    } while (value3 < value4);
    value6 = clientstate::commanddata::get();
    value2 = allocblock(value3);
    copydest2 = copymemory(value2, value6, value5);
    freeblock(value6);
    clientstate::commanddata::set(copydest2);
    clientstate::commandcapacity::set(value3);
done9:;
    store<U32>((value2 + value5), 0u, value7);
    clientstate::commandbytes::set(value4);
    owners544(4648940u, arg1, textlength(arg1));
    if (clientstate::commandpending::get()) {
        clientstate::commandpending::set(0u);
    }
    arg1 = clientstate::commandcapacity::get();
    word0 = arg1;
    value3 = clientstate::commandbytes::get();
    value5 = value3 + 1u;
    if (word0 >= value5) {
        value2 = clientstate::commanddata::get();
        goto done13;
    }
    value2 = arg1 ? (arg1 << 1) : 64u;
    do {
        arg1 = value2;
        value2 = arg1 << 1;
    } while (arg1 < value5);
    value4 = clientstate::commanddata::get();
    value2 = allocblock(arg1);
    copydest3 = copymemory(value2, value4, value3);
    freeblock(value4);
    clientstate::commanddata::set(copydest3);
    clientstate::commandcapacity::set(arg1);
done13:;
    store<U8>((value2 + value3), 0u, arg2);
    clientstate::commandbytes::set(value5);
    return value7;
}

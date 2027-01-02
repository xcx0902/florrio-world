#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 400
F64 trigsine(F64 input) {
    U32 frame = 0, value2 = 0;
    F64 decimal0, decimal1;
    frame = clientmem::pushframe(16);
    value2 = (U32((U64(__builtin_bit_cast(U64, input)) >> (32ull & 63)))) & 2147483647u;
    if (value2 <= 1072243195u) {
        if (value2 < 1045430272u) goto done2;
        input = values1006(input, 0.0, 0u);
        goto done2;
    }
    if (value2 >= 2146435072u) {
        input = input - input;
        goto done2;
    }
    switch ((recordwriters1743(input, frame) & 3u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done6;
        default: goto done5;
    }
done8:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    input = values1006(decimal0, decimal1, 1u);
    goto done2;
done7:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    input = values1005(decimal0, decimal1);
    goto done2;
done6:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    input = -values1006(decimal0, decimal1, 1u);
    goto done2;
done5:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    input = -values1005(decimal0, decimal1);
done2:;
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 405
F64 trigcosine(F64 input) {
    U32 frame = 0, value2 = 0;
    F64 decimal0, decimal1;
    frame = clientmem::pushframe(16);
    value2 = (U32((U64(__builtin_bit_cast(U64, input)) >> (32ull & 63)))) & 2147483647u;
    if (value2 <= 1072243195u) {
        decimal0 = 1.0;
        if (value2 < 1044816030u) goto done2;
        decimal0 = values1005(input, 0.0);
        goto done2;
    }
    decimal0 = input - input;
    if (value2 >= 2146435072u) goto done2;
    switch ((recordwriters1743(input, frame) & 3u)) {
        case 0: goto done7;
        case 1: goto done6;
        case 2: goto done5;
        default: goto done4;
    }
done7:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal0 = values1005(decimal0, decimal1);
    goto done2;
done6:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal0 = -values1006(decimal0, decimal1, 1u);
    goto done2;
done5:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal0 = -values1005(decimal0, decimal1);
    goto done2;
done4:;
    decimal0 = load<F64>(frame, 0);
    decimal1 = load<F64>(frame, 8);
    decimal0 = values1006(decimal0, decimal1, 1u);
done2:;
    input = decimal0;
    clientmem::popframe(frame, 16);
    return input;
}

// 原函式 415
void assigntextbytes(U32 dest, U32 src, U32 length) {
    const textview text{dest};
    const U32 capacity = text.capacity();
    if (length <= capacity) {
        // 來源可能是同一字串的子區間。
        const U32 data = moveifnonempty(text.data(), src, length);
        finishtextwrite(dest, data, length);
        return;
    }
    const U32 oldsize = text.size();
    growandreplacetext(dest, capacity, length - capacity, oldsize, 0u, oldsize, length, src);
}

// 原函式 492
U32 recordreaders492(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0;
    value3 = U32(arg3 != 0u);
    if (!(arg1 & 3u)) goto done5;
    if (!arg3) goto done5;
    value4 = arg2 & 255u;
    do {
        if (U32(load<U8>(arg1, 0)) == value4) goto done4;
        --arg3;
        value3 = U32(arg3 != 0u);
        ++arg1;
        word0 = arg1;
        if (!(word0 & 3u)) goto done5;
    } while (arg3);
done5:;
    if (!value3) goto done2;
    if (U32(load<U8>(arg1, 0)) == (arg2 & 255u)) goto done4;
    if (arg3 < 4u) goto done4;
    value3 = (arg2 & 255u) * 16843009u;
    do {
        value4 = load<U32>(arg1, 0) ^ value3;
        if ((((value4 ^ 4294967295u) & (value4 - 16843009u)) & 2155905152u)) goto done3;
        arg1 = arg1 + 4u;
        arg3 = arg3 - 4u;
        word0 = arg3;
    } while (word0 > 3u);
done4:;
    if (!arg3) goto done2;
done3:;
    do {
        if (U32(load<U8>(arg1, 0)) == (arg2 & 255u)) {
            return arg1;
        }
        ++arg1;
        --arg3;
    } while (arg3);
done2:;
    return 0u;
}

// 原函式 522
U32 recordreaders522(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0;
    value2 = load<U8>(arg1, 0);
    if (!value2) goto done2;
    do {
        value3 = load<U8>(arg2, 0);
        if (!value3) goto done4;
        if (value2 != value3) {
            word0 = U32(U32((value2 - 65u) < 26u) ? (value2 | 32u) : value2) != U32(U32((value3 - 65u) < 26u) ? (value3 | 32u) : value3);
            if (word0) goto done4;
        }
        ++arg2;
        value2 = U32(load<U8>(arg1, 1));
        ++arg1;
    } while (value2);
    goto done2;
done4:;
    value4 = value2;
done2:;
    arg1 = value4 & 255u;
    word0 = U32((arg1 - 65u) < 26u) ? (arg1 | 32u) : arg1;
    arg1 = load<U8>(arg2, 0);
    return U32(word0 - U32(U32((arg1 - 65u) < 26u) ? (arg1 | 32u) : arg1));
}

// 原函式 531
U32 recordreaders531(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word2;
    F64 value8 = 0;
    value6 = load<U32>(arg2, 0);
    value3 = load<U32>(value6, 96);
    if (value3) {
        value4 = 5u;
        if ((U32(load<U8>(value3, 12)) & 8u)) goto done2;
    }
    value4 = load<U8>(arg2, 12);
    switch ((value4 - 15u)) {
        case 0: goto done5;
        case 1: goto done4;
        default: goto done2;
    }
done5:;
    value3 = load<U32>(5315592u, 0);
    value5 = load<U32>(5315584u, 0);
    value4 = value3 + (value5 << 2);
    if (!value5) goto done6;
    do {
        if (load<U32>(value3, 0) == arg2) goto done6;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != value4);
    value3 = value4;
done6:;
    value4 = U32(U32(value3 == value4) ? 15u : 17u);
    goto done2;
done4:;
    word2 = load<U32>(arg1, 0) == arg2;
    value4 = word2 ? 18u : 16u;
done2:;
    value5 = load<U32>(arg3, 0);
    value7 = load<U32>(value5, 96);
    if (value7) {
        value3 = 5u;
        if ((U32(load<U8>(value7, 12)) & 8u)) goto done8;
    }
    value3 = load<U8>(arg3, 12);
    switch ((value3 - 15u)) {
        case 0: goto done11;
        case 1: goto done10;
        default: goto done8;
    }
done11:;
    value3 = load<U32>(5315592u, 0);
    value7 = load<U32>(5315584u, 0);
    arg1 = value3 + (value7 << 2);
    if (!value7) goto done12;
    do {
        if (load<U32>(value3, 0) == arg3) goto done12;
        value3 = value3 + 4u;
        word0 = value3;
    } while (word0 != arg1);
    value3 = arg1;
done12:;
    value3 = U32(U32(arg1 == value3) ? 15u : 17u);
    goto done8;
done10:;
    word2 = load<U32>(arg1, 0) == arg3;
    value3 = word2 ? 18u : 16u;
done8:;
    if (value3 != value4) {
        return U32(value3 > value4);
    }
    arg1 = load<U32>(value6, 84);
    if (!arg1) goto done16;
    value3 = load<U32>(value5, 84);
    if (!value3) goto done16;
    if (!load<U8>(arg1, 352)) {
        mathusers452(arg1);
    }
    value8 = load<F64>(arg1, 368);
    if (!load<U8>(value3, 352)) {
        mathusers452(value3);
    }
    if (!(value8 != load<F64>(value3, 368))) {
        value5 = load<U32>(arg3, 0);
        value6 = load<U32>(arg2, 0);
    done16:;
        word0 = load<U32>(value6, 28) & 32767u;
        return U32(word0 < (load<U32>(value5, 28) & 32767u));
    }
    if (!load<U8>(arg1, 352)) {
        mathusers452(arg1);
    }
    value8 = load<F64>(arg1, 368);
    if (!load<U8>(value3, 352)) {
        mathusers452(value3);
    }
    return U32(value8 < load<F64>(value3, 368));
}

// 原函式 552
U32 recordreaders552(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0, word1;
    value1 = 15u;
    if (load<F32>(input, 24) != 0.0f) goto done2;
    if (load<F32>(input, 28) != 0.0f) goto done2;
    if (load<F32>(input, 32) != 1.0f) goto done2;
    value1 = load<U32>(input, 16);
    value1 = U32(U32(S32(value1) < 0) ? (0u - (value1 & 2147483647u)) : value1);
    value2 = load<U32>(input, 0);
    value2 = U32(U32(S32(value2) < 0) ? (0u - (value2 & 2147483647u)) : value2);
    word0 = load<F32>(input, 8) != 0.0f;
    value4 = U32(word0 | U32(load<F32>(input, 20) != 0.0f));
    value3 = load<U32>(input, 12);
    value3 = U32(S32(value3) < 0) ? (0u - (value3 & 2147483647u)) : value3;
    word0 = value3;
    input = load<U32>(input, 4);
    input = U32(S32(input) < 0) ? (0u - (input & 2147483647u)) : input;
    word1 = input;
    if (word0 | word1) {
        return (((input ? (value3 ? (U32(!(value1 | value2)) << 4) : 0u) : 0u) | value4) | 6u);
    }
    input = value4 | 2u;
    word0 = U32(value2 == 1065353216u) ? U32(U32(value1 == 1065353216u) ? value4 : input) : input;
    value1 = U32(word0 | U32(value2 ? U32(U32(value1 != 0u) << 4) : 0u));
done2:;
    return value1;
}

// 原函式 571
U32 recordreaders571(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 0);
    word0 = indirect1728(word0);
    return input;
}

// 原函式 582
U32 recordreaders582(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 0);
    word0 = indirect1722(word0);
    return input;
}

// 原函式 591
void recordreaders591(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    if (!(U32(load<U8>(arg1, 0)) & 32u)) {
        word0 = indirect1339(arg2, arg3, arg1);
    }
}

// 原函式 592
U32 recordreaders592(U32 arg1, U32 arg2) {
    U32 word2;
    arg1 = strings1753(arg1, arg2);
    word2 = U32(load<U8>(arg1, 0)) == (arg2 & 255u);
    return (word2 ? arg1 : 0u);
}

// 原函式 619
U32 recordreaders619(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0;
    if (!arg3) {
        return 0u;
    }
    value3 = load<U8>(arg1, 0);
    if (!value3) goto done3;
    do {
        value4 = load<U8>(arg2, 0);
        if (!value4) goto done5;
        --arg3;
        word0 = arg3;
        if (!word0) goto done5;
        if (value3 != value4) {
            word0 = U32(U32((value3 - 65u) < 26u) ? (value3 | 32u) : value3) != U32(U32((value4 - 65u) < 26u) ? (value4 | 32u) : value4);
            if (word0) goto done5;
        }
        ++arg2;
        value3 = U32(load<U8>(arg1, 1));
        ++arg1;
    } while (value3);
    goto done3;
done5:;
    value5 = value3;
done3:;
    arg1 = value5 & 255u;
    word0 = U32((arg1 - 65u) < 26u) ? (arg1 | 32u) : arg1;
    arg1 = load<U8>(arg2, 0);
    return U32(word0 - U32(U32((arg1 - 65u) < 26u) ? (arg1 | 32u) : arg1));
}

// 原函式 638
U32 recordreaders638(U32 arg1, U32 arg2) {
    U32 word0, word1;
    arg2 = recordwriters525(arg2);
    word1 = load<U32>(arg1, 12);
    arg1 = load<U32>(arg1, 8);
    if (arg2 < U32(S32((word1 - arg1)) >> (2 & 31))) {
        word0 = (load<U32>((arg1 + (arg2 << 2)), 0u)) != 0u;
        goto done2;
    }
    word0 = 0u;
done2:;
    if (!word0) {
        browserhooks413();
        __builtin_trap();
    }
    return (load<U32>((arg1 + (arg2 << 2)), 0u));
}

// 原函式 651
F32 recordreaders651(F32 arg1, F32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 real0;
    F32 magnitude;
    word0 = (U32(__builtin_bit_cast(U32, arg1)) & 2147483647u) < 2139095041u;
    if (!U32(word0 & U32((U32(__builtin_bit_cast(U32, arg2)) & 2147483647u) <= 2139095040u))) {
        return (arg1 + arg2);
    }
    value2 = __builtin_bit_cast(U32, arg2);
    if (value2 == 1065353216u) {
        return recordreaders1758(arg1);
    }
    value5 = (value2 >> 30) & 2u;
    value3 = __builtin_bit_cast(U32, arg1);
    value4 = value5 | (value3 >> 31);
    value3 = value3 & 2147483647u;
    if (!(!value3)) goto branch6;
    switch ((value4 - 2u)) {
        case 0: goto done8;
        case 1: goto done7;
        default: goto done5;
    }
done8:;
    return 3.1415927410125732f;
done7:;
    return -3.1415927410125732f;
branch6:;
    value2 = value2 & 2147483647u;
    if (!(value2 != 2139095040u)) goto branch9;
    if (!value2) {
        return __builtin_copysignf(1.5707963705062866f, arg1);
    }
    if (!U32(U32(value3 != 2139095040u) & U32((value2 + 218103808u) >= value3))) {
        return __builtin_copysignf(1.5707963705062866f, arg1);
    }
    if (value5) {
        real0 = 0.0f;
        if ((value3 + 218103808u) < value2) goto done12;
    }
    magnitude = __builtin_fabsf((arg1 / arg2));
    real0 = recordreaders1758(magnitude);
done12:;
    arg1 = real0;
    switch (value4) {
        case 0: goto done5;
        case 1: goto done16;
        case 2: goto done15;
        default: goto done14;
    }
done16:;
    return (-arg1);
done15:;
    return (3.1415927410125732f - (arg1 + 8.742277657347586e-08f));
done14:;
    return ((arg1 + 8.742277657347586e-08f) + -3.1415927410125732f);
branch9:;
    if (!(value3 == 2139095040u)) {
        arg1 = load<F32>(((value4 << 2) + 4593584u), 0u);
    done5:;
        return arg1;
    }
    return (load<F32>(((value4 << 2) + 4593568u), 0u));
}

// 原函式 658
U32 recordreaders658(U32 arg1, U32 arg2, U32 arg3) {
    arg3 = arg3 & 176u;
    if (arg3 == 32u) {
        return arg2;
    }
    if (arg3 != 16u) goto done3;
    arg3 = load<U8>(arg1, 0);
    switch ((arg3 - 43u)) {
        case 0: goto done5;
        case 1: goto done4;
        case 2: goto done5;
        default: goto done4;
    }
done5:;
    return (arg1 + 1u);
done4:;
    if (S32((arg2 - arg1)) < 2) goto done3;
    if (arg3 != 48u) goto done3;
    if ((U32(load<U8>(arg1, 1)) | 32u) != 120u) goto done3;
    arg1 = arg1 + 2u;
done3:;
    return arg1;
}

// 原函式 667
F64 recordreaders667(U32 arg1, U32 arg2) {
    U32 frame = 0;
    F64 value3 = 0;
    U64 wide0, wide1;
    frame = clientmem::pushframe(16);
    recordwriters1332(frame, arg1, arg2, 1u);
    wide0 = load<U64>(frame, 0);
    wide1 = load<U64>(frame, 8);
    value3 = recordreaders1533(wide0, wide1);
    clientmem::popframe(frame, 16);
    return value3;
}

// 原函式 672
void recordreaders672(U32 arg1, U32 arg2) {
    recordwriters897(arg1, (load<U32>(arg1, 16) | arg2));
}

// 原函式 686
U32 recordreaders686(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word1, word2;
    arg1 = arg1 & 255u;
    word0 = __builtin_rotateleft32(((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u), 13u);
    arg1 = arg2 & 255u;
    word0 = ((word0 * 5u) - 430675100u) ^ ((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u);
    arg1 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
    word0 = __builtin_rotateleft32(((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u), 13u);
    arg1 = load<U32>(arg3, 0) * 1540483477u;
    word1 = ((((arg1 >> 24) ^ arg1) * 1540483477u) ^ 91932198u) * 1540483477u;
    arg1 = load<U32>(arg3, 4) * 1540483477u;
    word1 = (word1 ^ (((arg1 >> 24) ^ arg1) * 1540483477u)) * 1540483477u;
    word2 = load<U8>(arg3, 12);
    arg1 = load<U32>(arg3, 8) * 1540483477u;
    word1 = word1 ^ (word2 ^ ((((arg1 >> 24) ^ arg1) * 1540483477u) ^ (U32(load<U8>(arg3, 13)) << 8)));
    arg1 = word1 * 1540483477u;
    arg1 = ((arg1 >> 13) ^ arg1) * 1540483477u;
    arg1 = (arg1 >> 15) ^ arg1;
    word1 = __builtin_rotateleft32(((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u), 13u);
    arg1 = (word1 * 5u) - 430675100u;
    word1 = __builtin_rotateleft32(((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u), 13u);
    arg1 = (word1 * 5u) - 430675100u;
    word0 = ((word0 * 5u) - 430675100u) ^ ((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u);
    word0 = (U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u;
    arg1 = arg4 & 255u;
    word0 = word0 ^ ((((arg1 * 3432918353u) >> 17) | (arg1 * 380141568u)) * 461845907u);
    return ((U32(__builtin_rotateleft32(word0, 13u)) * 5u) - 430675100u);
}

// 原函式 695
U32 recordreaders695(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, word0;
    do {
        value1 = input;
        input = value1 + 1u;
        value3 = load<S8>(value1, 0);
        word0 = value3;
    } while (U32(word0 == 32u) | U32((value3 - 9u) < 5u));
    switch ((value3 - 43u)) {
        case 0: goto done4;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    value4 = 1u;
done4:;
    value1 = input;
done3:;
repeat6:;
    input = load<S8>(value1, 0);
    if ((input - 48u) < 10u) {
        ++value1;
        value2 = ((value2 * 10u) - input) + 48u;
        goto repeat6;
    }
    return (value4 ? value2 : (0u - value2));
}

// 原函式 739
U32 recordreaders739(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    U32 word1;
    F32 value9 = 0, value10 = 0, real0, real1;
    if (!arg1) goto done3;
    if (arg2 != arg2) goto done3;
    if (arg2 < 0.0f) goto done4;
    value9 = arg2;
    real0 = value9;
    arg2 = load<F32>(arg1, 40);
    if (!U32(real0 > arg2)) goto done4;
    value9 = arg2;
done4:;
    value5 = load<U32>(arg1, 12);
    value4 = load<U32>(arg1, 20);
    word0 = value4;
    if (S32(word0) <= 0) {
        value4 = 4294967295u;
        goto done5;
    }
    --value4;
    word0 = value4;
    if (!word0) {
        value4 = 0u;
        goto done7;
    }
    do {
        value7 = (value4 + value6) >> 1;
        value8 = (load<F32>((value5 + (value7 * 12u)), 0u)) < value9;
        value6 = value8 ? (value7 + 1u) : value6;
        word0 = value6;
        value4 = value8 ? value4 : value7;
        word1 = value4;
    } while (word0 < word1);
done7:;
    arg2 = load<F32>((value5 + (value4 * 12u)), 0u);
    if (value9 > arg2) {
        value4 = 4294967294u - value4;
        goto done5;
    }
    if (!U32(arg2 > value9)) goto done5;
    value4 = value4 ^ 4294967295u;
done5:;
    value4 = U32(S32(value4) >> (31 & 31)) ^ value4;
    value6 = value5 + (value4 * 12u);
    arg2 = 0.0f;
    if (S32(value4) <= 0) {
        goto done11;
    }
    value7 = value6 - 12u;
    value10 = load<F32>(value7, 0);
    word0 = load<U32>(value7, 4);
    if (word0 != (load<U32>((value5 + (value4 * 12u)), 4u))) goto done11;
    real0 = F32(S32((load<U32>(value7, 8) & 1073741823u)));
    arg2 = real0 * 9.313226e-10f;
done11:;
    value4 = value5 + (value4 * 12u);
    value5 = load<U32>(value4, 8);
    real1 = (value9 - value10) * (((F32(S32((value5 & 1073741823u)))) * 9.313226e-10f) - arg2);
    arg2 = arg2 + (real1 / (load<F32>(value6, 0) - value10));
    if (arg2 == arg2) {
        value4 = load<U32>(value4, 4);
        word0 = value4;
        if (S32(word0) < 0) goto done2;
        if (S32(load<U32>(arg1, 36)) <= S32(value4)) goto done2;
        recordwriters1919((load<U32>(arg1, 28) + (value4 << 3)), (value5 >> 30), arg2, arg3, arg4);
    }
    value4 = U32(arg2 == arg2);
done3:;
    return value4;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 767
U32 recordreaders767(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1, word2, word3;
    U32 word4, word5, word6, word7;
    if (!arg2) {
        return 0u;
    }
    arg1 = arg1 ^ 4294967295u;
    if (!arg3) goto done3;
    if (!(arg2 & 3u)) goto done3;
    word0 = (((U32(load<U8>(arg2, 0)) ^ arg1) & 255u) << 2) + 4582768u;
    arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
    value3 = arg2 + 1u;
    value4 = arg3 - 1u;
    if (!value4) goto done4;
    if (!(value3 & 3u)) goto done4;
    word0 = (((U32(load<U8>(arg2, 1)) ^ arg1) & 255u) << 2) + 4582768u;
    arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
    value3 = arg2 + 2u;
    value4 = arg3 - 2u;
    if (!value4) goto done5;
    if (!(value3 & 3u)) goto done5;
    word0 = (((U32(load<U8>(arg2, 2)) ^ arg1) & 255u) << 2) + 4582768u;
    arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
    value3 = arg2 + 3u;
    value4 = arg3 - 3u;
    if (!value4) goto done6;
    if (!(value3 & 3u)) goto done6;
    word0 = (((U32(load<U8>(arg2, 3)) ^ arg1) & 255u) << 2) + 4582768u;
    arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
    arg3 = arg3 - 4u;
    arg2 = arg2 + 4u;
    goto done3;
done6:;
    arg2 = value3;
    arg3 = value4;
    goto done3;
done5:;
    arg2 = value3;
    arg3 = value4;
    goto done3;
done4:;
    arg2 = value3;
    arg3 = value4;
done3:;
    if (arg3 > 31u) {
        do {
            word0 = load<U32>(arg2, 28);
            word1 = load<U32>(arg2, 24);
            word2 = load<U32>(arg2, 20);
            word3 = load<U32>(arg2, 16);
            word4 = load<U32>(arg2, 12);
            word5 = load<U32>(arg2, 8);
            word6 = load<U32>(arg2, 4);
            arg1 = load<U32>(arg2, 0) ^ arg1;
            word7 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word7 = word7 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word7 = word7 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word6 ^ (word7 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word6 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word6 = word6 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word6 = word6 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word5 ^ (word6 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word5 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word5 = word5 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word5 = word5 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word4 ^ (word5 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word4 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word4 = word4 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word4 = word4 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word3 ^ (word4 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word3 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word3 = word3 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word3 = word3 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word2 ^ (word3 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word2 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word2 = word2 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word2 = word2 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word1 ^ (word2 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word1 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word1 = word1 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word1 = word1 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word0 ^ (word1 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u)));
            word0 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word0 = word0 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word0 = word0 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word0 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u));
            arg2 = arg2 + 32u;
            arg3 = arg3 - 32u;
            word0 = arg3;
        } while (word0 > 31u);
    }
    if (arg3 > 3u) {
        do {
            arg1 = load<U32>(arg2, 0) ^ arg1;
            word0 = load<U32>((((arg1 >> 6) & 1020u) + 4584816u), 0u);
            word0 = word0 ^ (load<U32>((((arg1 & 255u) << 2) + 4585840u), 0u));
            word0 = word0 ^ (load<U32>((((arg1 >> 14) & 1020u) + 4583792u), 0u));
            arg1 = word0 ^ (load<U32>((((arg1 >> 22) & 1020u) + 4582768u), 0u));
            arg2 = arg2 + 4u;
            arg3 = arg3 - 4u;
            word0 = arg3;
        } while (word0 > 3u);
    }
    if (!arg3) goto done11;
    if (arg3 & 1u) {
        word0 = (((U32(load<U8>(arg2, 0)) ^ arg1) & 255u) << 2) + 4582768u;
        arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
        ++arg2;
        word0 = arg3 - 1u;
        goto done12;
    }
    word0 = arg3;
done12:;
    value3 = word0;
    if (arg3 == 1u) goto done11;
    do {
        word0 = (((U32(load<U8>(arg2, 0)) ^ arg1) & 255u) << 2) + 4582768u;
        arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
        word0 = (((arg1 ^ U32(load<U8>(arg2, 1))) & 255u) << 2) + 4582768u;
        arg1 = load<U32>(word0, 0) ^ (arg1 >> 8);
        arg2 = arg2 + 2u;
        value3 = value3 - 2u;
    } while (value3);
done11:;
    return (arg1 ^ 4294967295u);
}

// 原函式 831
F32 recordreaders831(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word2;
    arg2 = 0u;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    value2 = load<U32>(word0, 4);
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    if (!load<U32>(5440920u, 0)) goto done2;
    word0 = load<U32>(5440928u, 0);
    arg1 = load<U32>(word0, 0);
    if (!arg1) goto done2;
    arg1 = load<U32>(arg1, 12);
    if (!arg1) goto done2;
    arg2 = 10u;
    value3 = load<U32>(arg1, 68);
    arg1 = load<U8>(value3, 34);
    if ((arg1 & 8u)) goto done2;
    arg2 = 9u;
    if ((arg1 & 4u)) goto done2;
    arg2 = 8u;
    if ((arg1 & 2u)) goto done2;
    arg2 = 7u;
    if ((arg1 & 1u)) goto done2;
    word2 = S32(load<S8>(value3, 33)) >= 0;
    arg2 = word2 ? 5u : 6u;
done2:;
    return (U32(arg2 > value2) ? 0.0f : 1.0f);
}

// 原函式 843
U32 recordreaders843(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U32 word1;
    if (input <= 211u) {
        word0 = recordwriters1733(4597344u, 4597536u, input);
        value2 = load<U32>(word0, 0);
        goto done2;
    }
    if (input >= 4294967292u) {
        browserhooks413();
        __builtin_trap();
    }
    value5 = udiv(input, 210u);
    value2 = value5 * 210u;
    value4 = U32(S32(((recordwriters1733(4597536u, 4597728u, (input - value2))) - 4597536u)) >> (2 & 31));
repeat5:;
    value2 = (load<U32>(((value4 << 2) + 4597536u), 0u)) + value2;
    input = 5u;
repeat6:;
    if (!(input == 47u)) goto branch8;
    input = 211u;
repeat9:;
    value1 = udiv(value2, input);
    if (value1 < input) goto done2;
    if (value2 == (input * value1)) goto done7;
    value1 = input + 10u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 12u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 16u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 18u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 22u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 28u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 30u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 36u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 40u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 42u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 46u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 52u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 58u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 60u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 66u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 70u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 72u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 78u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 82u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 88u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 96u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 100u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 102u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 106u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 108u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 112u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 120u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 126u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 130u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 136u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 138u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 142u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 148u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 150u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 156u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 162u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 166u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 168u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 172u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 178u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 180u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 186u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 190u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 192u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 196u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 198u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    if (value2 == (value1 * value3)) goto done7;
    value1 = input + 208u;
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    input = input + 210u;
    if (value2 != (value1 * value3)) goto repeat9;
    goto done7;
branch8:;
    value1 = load<U32>(((input << 2) + 4597344u), 0u);
    value3 = udiv(value2, value1);
    if (value3 < value1) goto done2;
    ++input;
    if (value2 != (value1 * value3)) goto repeat6;
done7:;
    input = value4 + 1u;
    word1 = input;
    input = input == 48u;
    value4 = input ? 0u : word1;
    value5 = input + value5;
    value2 = value5 * 210u;
    goto repeat5;
done2:;
    return value2;
}

// 原函式 872
U32 recordreaders872(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    return load<U32>(word0, 4);
}

// 原函式 885
F32 recordreaders885(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1, word3;
    F32 value5 = 0;
    value5 = 1.0f;
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    if (!load<U32>(5440920u, 0)) goto done2;
    word0 = load<U32>(5440928u, 0);
    arg2 = load<U32>(word0, 0);
    if (!arg2) goto done2;
    value2 = load<U32>(arg2, 12);
    if (!value2) goto done2;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    arg2 = load<U32>(word0, 4);
    value3 = load<U32>(value2, 68);
    arg1 = load<U8>(value3, 34);
    word0 = arg1;
    if (!(word0 & 8u)) {
        if (!(arg1 & 4u)) {
            if (!(arg1 & 2u)) {
                if (!(arg1 & 1u)) {
                    word3 = S32(load<S8>(value3, 33)) >= 0;
                    arg1 = word3 ? 5u : 6u;
                    word1 = arg1;
                    if (arg2 < word1) goto done3;
                    goto done2;
                }
                arg1 = 7u;
                if (arg2 < 7u) goto done3;
                goto done2;
            }
            arg1 = 8u;
            if (arg2 < 8u) goto done3;
            goto done2;
        }
        arg1 = 9u;
        if (arg2 < 9u) goto done3;
        goto done2;
    }
    arg1 = 10u;
    if (arg2 > 9u) goto done2;
done3:;
    if (arg1 <= arg2) goto done2;
    word0 = load<U32>(value2, 64);
    if (!load<U8>(word0, 12)) goto done2;
    arg1 = 0u;
    value2 = load<U32>(5440584u, 0);
    if (!value2) goto done2;
    value3 = load<U32>(5440592u, 0);
    do {
        value4 = load<U32>((value3 + (arg1 << 2)), 0u);
        if (!(U32(load<U8>(value4, 19)) != arg2)) goto branch9;
        ++arg1;
        word1 = arg1;
    } while (value2 != word1);
    goto done2;
branch9:;
    value5 = F32((F64(U32(load<U16>(value4, 16))) / 65535.0));
done2:;
    return value5;
}

// 原函式 925
U32 recordreaders925(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    if (arg1 == arg2) {
        return 0u;
    }
    value2 = load<U32>(arg2, 4);
    word0 = value2;
    value3 = load<U32>(arg1, 4);
    if (word0 != value3) goto done3;
    value2 = load<U32>(arg2, 8);
    word0 = value2;
    value3 = load<U32>(arg1, 8);
    if (word0 != value3) goto done3;
    value2 = load<U32>(arg2, 0);
    value3 = (value2 >> 8) & 255u;
    word0 = value3;
    value4 = load<U32>(arg1, 0);
    value5 = (value4 >> 8) & 255u;
    if (word0 != value5) {
        return (value3 - value5);
    }
    value2 = (value2 >> 16) & 15u;
    word0 = value2;
    value3 = (value4 >> 16) & 15u;
    if (word0 != value3) goto done3;
    arg2 = load<U32>(arg2, 12);
    arg1 = load<U32>(arg1, 12);
    return U32(U32(arg1 == arg2) ? 0u : (arg2 - arg1));
done3:;
    return (value2 - value3);
}

// 原函式 994
F64 recordreaders994(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, decimal0;
    F64 magnitude2;
    F64 decimal1;
    if (!load<U8>(input, 24)) {
        return load<F64>(input, 8);
    }
    const F64 time_ms = clockms();
    decimal0 = load<F64>(input, 8);
    value3 = values453(decimal0, 6.283185307179586);
    decimal0 = load<F64>(input, 0);
    value2 = values453(decimal0, 6.283185307179586);
    decimal0 = (time_ms - load<F64>(input, 16)) / 120.0;
    const F64 maximum = __builtin_wasm_max_f64(decimal0, 0.0);
    value1 = U32(value2 < -3.141592653589793) ? (value2 + 6.283185307179586) : value2;
    value2 = U32(value1 > 3.141592653589793) ? (value1 + -6.283185307179586) : value1;
    value1 = value2 + 6.283185307179586;
    value3 = U32(value3 < -3.141592653589793) ? (value3 + 6.283185307179586) : value3;
    value4 = U32(value3 > 3.141592653589793) ? (value3 + -6.283185307179586) : value3;
    const F64 magnitude = __builtin_fabs((value1 - value4));
    value3 = __builtin_fabs((value2 - value4));
    if (magnitude < value3) {
        do {
            value3 = __builtin_fabs((value1 - value4));
            decimal0 = value3;
            value2 = value1;
            value1 = value2 + 6.283185307179586;
            decimal1 = value1;
        } while (decimal0 > (__builtin_fabs((decimal1 - value4))));
    }
    value1 = value2 + -6.283185307179586;
    if (value3 > (__builtin_fabs((value1 - value4)))) {
        do {
            value2 = value1;
            value1 = value2 + -6.283185307179586;
            magnitude2 = __builtin_fabs((value1 - value4));
        } while (magnitude2 < (__builtin_fabs((value2 - value4))));
    }
    return (((value4 - value2) * __builtin_wasm_min_f64(maximum, 1.0)) + value2);
}

// 原函式 1030
F32 recordreaders1030(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 0);
    return load<F32>(word0, 0);
}

// 原函式 1033
void recordreaders1033(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    if (load<U8>(input, 6)) {
        value3 = input + 8u;
        do {
            value1 = value3 + (value2 * 9536u);
            word0 = indirect384((value1 + 8608u));
            word0 = indirect384((value1 + 7656u));
            word0 = indirect384((value1 + 6704u));
            word0 = indirect384((value1 + 5752u));
            word0 = indirect384((value1 + 4800u));
            word0 = indirect384((value1 + 3848u));
            word0 = indirect384((value1 + 2896u));
            word0 = indirect384((value1 + 1944u));
            word0 = indirect384((value1 + 992u));
            word0 = indirect384((value1 + 40u));
            ++value2;
            word0 = value2;
        } while (word0 < U32(load<U8>(input, 6)));
    }
}

// 原函式 1055
void recordreaders1055(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    if (load<U8>(input, 6)) {
        value3 = input + 8u;
        do {
            value1 = value3 + (value2 * 8384u);
            word0 = indirect384((value1 + 7048u));
            word0 = indirect384((value1 + 6048u));
            word0 = indirect384((value1 + 5048u));
            word0 = indirect384((value1 + 4048u));
            word0 = indirect384((value1 + 3048u));
            word0 = indirect384((value1 + 2048u));
            word0 = indirect384((value1 + 1048u));
            word0 = indirect384((value1 + 48u));
            ++value2;
            word0 = value2;
        } while (word0 < U32(load<U8>(input, 6)));
    }
}

// 原函式 1095
U32 recordreaders1095(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, word0, word1;
    if (arg2 != 4294967295u) {
        value3 = 1u;
        word0 = load<U32>(arg3, 32) + (arg2 * 12u);
        if (load<U32>(word0, 0)) goto done2;
    }
    if (arg1 != 4294967295u) {
        value3 = 1u;
        value4 = load<U32>(arg3, 8);
        arg2 = value4 + (arg1 * 28u);
        word0 = load<U32>(arg2, 16);
        word1 = load<U32>(arg2, 24);
        if (recordreaders1095(word0, word1, arg3)) goto done2;
        word0 = load<U32>(arg2, 44);
        word1 = load<U32>(arg2, 52);
        if (recordreaders1095(word0, word1, arg3)) goto done2;
        arg1 = (arg1 * 28u) + value4;
        word0 = load<U32>(arg1, 72);
        word1 = load<U32>(arg1, 80);
        if (recordreaders1095(word0, word1, arg3)) goto done2;
        word0 = load<U32>(arg1, 100);
        word1 = load<U32>(arg1, 108);
        if (recordreaders1095(word0, word1, arg3)) goto done2;
    }
    value3 = 0u;
done2:;
    return value3;
}

// 原函式 1102
U32 writerecords(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, word0, word1;
    value4 = arg2 * arg3;
    word0 = value4;
    if (S32(load<U32>(arg4, 76)) < 0) {
        word1 = indirect1339(arg1, value4, arg4);
        goto done2;
    }
    word1 = indirect1339(arg1, value4, arg4);
done2:;
    arg1 = word1;
    if (word0 == word1) {
        return (arg2 ? arg3 : 0u);
    }
    return udiv(arg1, arg2);
}

// 原函式 1127
U32 recordreaders1127(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0;
    if (!arg3) {
        return 0u;
    }
    value3 = load<U8>(arg1, 0);
    if (!value3) goto done3;
    do {
        value5 = load<U8>(arg2, 0);
        if (!value5) goto done5;
        --arg3;
        word0 = arg3;
        if (!word0) goto done5;
        if (value3 != value5) goto done5;
        ++arg2;
        value3 = U32(load<U8>(arg1, 1));
        ++arg1;
    } while (value3);
    goto done3;
done5:;
    value4 = value3;
done3:;
    return ((value4 & 255u) - U32(load<U8>(arg2, 0)));
}

// 原函式 1147
U32 recordreaders1147(U32 arg1, U32 arg2, U32 arg3, F64 arg4, F64 arg5, U32 arg6, U32 arg7, U32 arg8) {
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 word0, word1;
    F64 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F64 decimal0, decimal1;
    value9 = arg2;
    do {
        value8 = load<U32>(value9, 20);
        word1 = value8;
        if (value9 != word1) {
            do {
                if (load<U8>(value8, 24)) goto done7;
                value11 = load<U32>(value8, 16);
                word0 = value11;
                if (load<U32>(word0, 32) != arg6) goto done7;
                if (value8 != value11) goto done7;
                value15 = load<F64>(value9, 0);
                value11 = value15 <= arg4;
                value12 = value11 ? value9 : value12;
                value10 = value11 ? value8 : value10;
                if (!U32(arg4 <= value15)) goto done4;
                decimal0 = 1.0;
                if (!value10) goto done2;
                decimal0 = value15;
                value15 = load<F64>(value12, 0);
                value14 = decimal0 - value15;
                decimal0 = value14;
                if (decimal0 == 0.0) {
                    decimal0 = 1.0;
                    goto done8;
                }
                decimal0 = (arg4 - value15) / value14;
            done8:;
                value15 = decimal0;
                decimal0 = load<F64>(value8, 0);
                value14 = load<F64>(value10, 0);
                decimal0 = ((decimal0 - value14) * value15) + value14;
                goto done2;
            done7:;
                value8 = load<U32>(value8, 20);
                word0 = value8;
            } while (word0 != value9);
        }
        decimal0 = 1.0;
        if (load<F64>(value9, 0) == 1.0) goto done2;
    done4:;
        value9 = load<U32>(value9, 64);
    } while (value9);
    decimal0 = 1.0;
done2:;
    value18 = decimal0;
    value11 = 0u;
    value10 = 0u;
    do {
        value8 = load<U32>(arg2, 20);
        word1 = value8;
        if (arg2 != word1) {
            do {
                if (load<U8>(value8, 24)) goto done14;
                value9 = load<U32>(value8, 16);
                word0 = value9;
                if (load<U32>(word0, 32) != arg6) goto done14;
                if (value8 != value9) goto done14;
                value15 = load<F64>(arg2, 0);
                value9 = value15 <= arg5;
                value10 = value9 ? arg2 : value10;
                value11 = value9 ? value8 : value11;
                if (!U32(arg5 <= value15)) goto done11;
                decimal0 = 1.0;
                if (!value11) goto done9;
                decimal0 = value15;
                value15 = load<F64>(value10, 0);
                value14 = decimal0 - value15;
                decimal0 = value14;
                if (decimal0 == 0.0) {
                    decimal0 = 1.0;
                    goto done15;
                }
                decimal0 = (arg5 - value15) / value14;
            done15:;
                value14 = decimal0;
                decimal0 = load<F64>(value8, 0);
                value15 = load<F64>(value11, 0);
                decimal0 = ((decimal0 - value15) * value14) + value15;
                goto done9;
            done14:;
                value8 = load<U32>(value8, 20);
                word0 = value8;
            } while (word0 != arg2);
        }
        decimal0 = 1.0;
        if (load<F64>(arg2, 0) == 1.0) goto done9;
    done11:;
        arg2 = load<U32>(arg2, 64);
    } while (arg2);
    decimal0 = 1.0;
done9:;
    value15 = decimal0;
    value9 = arg6;
    do {
        value12 = load<U32>(value9, 20);
        value13 = load<U32>(value9, 32);
        arg2 = 100000u;
        value10 = 0u;
        value19 = load<F64>(value9, 0);
        value14 = value19;
        decimal0 = value14;
        value16 = value19;
        value8 = value9;
    repeat19:;
        value8 = load<U32>(value8, 20);
        word1 = value8;
        if (value9 != word1) {
            value11 = 0u;
            --arg2;
            word0 = arg2;
            if (!word0) goto done16;
            if (value8 == value10) goto done16;
            word0 = load<U32>(value8, 16);
            if (load<U32>(word0, 32) != value13) goto repeat19;
            value10 = value12;
            value17 = load<F64>(value8, 0);
            value14 = U32(value14 > value17) ? value17 : value14;
            decimal0 = value14;
            value16 = U32(value16 < value17) ? value17 : value16;
            decimal1 = value16;
            if (!U32(((decimal0 - value18) * (decimal1 - value18)) <= 0.0)) goto repeat19;
            if (!U32(((value14 - value15) * (value16 - value15)) <= 0.0)) goto repeat19;
            goto done17;
        }
        if (!(value19 != 1.0)) goto branch21;
        value9 = load<U32>(value9, 64);
    } while (value9);
branch21:;
    value10 = 0u;
    value12 = 0u;
    arg2 = load<U32>(arg3, 16);
    value9 = arg2;
    word0 = value9;
    do {
        value8 = load<U32>(value9, 20);
        word1 = value8;
        if (value9 != word1) {
            do {
                if (load<U8>(value8, 24)) goto done27;
                arg3 = load<U32>(value8, 16);
                if (load<U32>(arg3, 32) != arg7) goto done27;
                if (arg3 != value8) goto done27;
                value14 = load<F64>(value9, 0);
                arg3 = value14 <= arg4;
                value12 = arg3 ? value9 : value12;
                value10 = arg3 ? value8 : value10;
                if (!U32(arg4 <= value14)) goto done24;
                decimal0 = 1.0;
                if (!value10) goto done22;
                decimal0 = value14;
                value14 = load<F64>(value12, 0);
                value16 = decimal0 - value14;
                decimal0 = value16;
                if (decimal0 == 0.0) {
                    decimal0 = 1.0;
                    goto done28;
                }
                decimal0 = (arg4 - value14) / value16;
            done28:;
                arg4 = decimal0;
                decimal0 = load<F64>(value8, 0);
                value14 = load<F64>(value10, 0);
                decimal0 = ((decimal0 - value14) * arg4) + value14;
                goto done22;
            done27:;
                value8 = load<U32>(value8, 20);
                word0 = value8;
            } while (word0 != value9);
        }
        decimal0 = 1.0;
        if (load<F64>(value9, 0) == 1.0) goto done22;
    done24:;
        value9 = load<U32>(value9, 64);
    } while (value9);
    decimal0 = 1.0;
done22:;
    value14 = decimal0;
    value11 = 0u;
    value10 = 0u;
    do {
        value8 = load<U32>(arg2, 20);
        word1 = value8;
        if (arg2 != word1) {
            do {
                if (load<U8>(value8, 24)) goto done34;
                arg3 = load<U32>(value8, 16);
                if (load<U32>(arg3, 32) != arg7) goto done34;
                if (arg3 != value8) goto done34;
                arg4 = load<F64>(arg2, 0);
                arg3 = arg4 <= arg5;
                value10 = arg3 ? arg2 : value10;
                value11 = arg3 ? value8 : value11;
                if (!U32(arg4 >= arg5)) goto done31;
                decimal0 = 1.0;
                if (!value11) goto done29;
                decimal0 = arg4;
                arg4 = load<F64>(value10, 0);
                value16 = decimal0 - arg4;
                decimal0 = value16;
                if (decimal0 == 0.0) {
                    decimal0 = 1.0;
                    goto done35;
                }
                decimal0 = (arg5 - arg4) / value16;
            done35:;
                arg5 = decimal0;
                decimal0 = load<F64>(value8, 0);
                arg4 = load<F64>(value11, 0);
                decimal0 = ((decimal0 - arg4) * arg5) + arg4;
                goto done29;
            done34:;
                value8 = load<U32>(value8, 20);
                word0 = value8;
            } while (word0 != arg2);
        }
        decimal0 = 1.0;
        if (load<F64>(arg2, 0) == 1.0) goto done29;
    done31:;
        arg2 = load<U32>(arg2, 64);
    } while (arg2);
    decimal0 = 1.0;
done29:;
    arg4 = decimal0;
    value9 = arg7;
    do {
        arg3 = load<U32>(value9, 20);
        value12 = load<U32>(value9, 32);
        arg2 = 100000u;
        value10 = 0u;
        value19 = load<F64>(value9, 0);
        arg5 = value19;
        decimal0 = arg5;
        value16 = value19;
        value8 = value9;
    repeat37:;
        value8 = load<U32>(value8, 20);
        word1 = value8;
        if (value9 != word1) {
            value11 = 0u;
            --arg2;
            word0 = arg2;
            if (!word0) goto done16;
            if (value8 == value10) goto done16;
            word0 = load<U32>(value8, 16);
            if (load<U32>(word0, 32) != value12) goto repeat37;
            value10 = arg3;
            value17 = load<F64>(value8, 0);
            arg5 = U32(arg5 > value17) ? value17 : arg5;
            decimal0 = arg5;
            value16 = U32(value16 < value17) ? value17 : value16;
            decimal1 = value16;
            if (!U32(((decimal0 - value14) * (decimal1 - value14)) <= 0.0)) goto repeat37;
            value11 = 1u;
            if (!U32(((arg5 - arg4) * (value16 - arg4)) <= 0.0)) goto repeat37;
            goto done16;
        }
        if (!(value19 != 1.0)) goto branch39;
        value9 = load<U32>(value9, 64);
    } while (value9);
branch39:;
    if (!U32(value15 < value18)) {
        arg5 = value18;
        value18 = value15;
        value15 = value14;
        value14 = arg4;
        goto done40;
    }
    arg5 = value15;
    value15 = arg4;
done40:;
    word0 = owners1859(arg1, arg6, arg7, arg5, value18, value15, value14, arg8);
done17:;
    value11 = 1u;
done16:;
    return value11;
}

// 原函式 1249
F64 recordreaders1249(F64 arg1, F64 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0;
    F64 decimal0;
    F64 magnitude;
    word0 = (U64(__builtin_bit_cast(U64, arg1)) & 9223372036854775807ull) < 9218868437227405313ull;
    word0 = !U32(word0 & U32((U64(__builtin_bit_cast(U64, arg2)) & 9223372036854775807ull) <= 9218868437227405312ull));
    if (!(!word0)) {
        return (arg1 + arg2);
    }
    value7 = __builtin_bit_cast(U64, arg2);
    value2 = U32((value7 >> (32ull & 63)));
    word0 = value2;
    value5 = U32(value7);
    if (!((word0 - 1072693248u) | value5)) {
        return recordreaders1759(arg1);
    }
    value6 = (value2 >> 30) & 2u;
    value7 = __builtin_bit_cast(U64, arg1);
    value3 = value6 | (U32((value7 >> (63ull & 63))));
    value4 = (U32((value7 >> (32ull & 63)))) & 2147483647u;
    if (!(!(value4 | U32(value7)))) goto branch5;
    switch ((value3 - 2u)) {
        case 0: goto done7;
        case 1: goto done6;
        default: goto done4;
    }
done7:;
    return 3.141592653589793;
done6:;
    return -3.141592653589793;
branch5:;
    value2 = value2 & 2147483647u;
    if (!(value2 | value5)) {
        return __builtin_copysign(1.5707963267948966, arg1);
    }
    if (value2 == 2146435072u) {
        if (value4 != 2146435072u) goto done9;
        return (load<F64>(((value3 << 3) + 4593504u), 0u));
    }
    if (!U32(U32(value4 != 2146435072u) & U32((value2 + 67108864u) >= value4))) {
        return __builtin_copysign(1.5707963267948966, arg1);
    }
    if (value6) {
        decimal0 = 0.0;
        if ((value4 + 67108864u) < value2) goto done12;
    }
    magnitude = __builtin_fabs((arg1 / arg2));
    decimal0 = recordreaders1759(magnitude);
done12:;
    arg1 = decimal0;
    switch (value3) {
        case 0: goto done4;
        case 1: goto done16;
        case 2: goto done15;
        default: goto done14;
    }
done16:;
    return (-arg1);
done15:;
    return (3.141592653589793 - (arg1 + (-1.2246467991473532e-16)));
done14:;
    return ((arg1 + (-1.2246467991473532e-16)) + -3.141592653589793);
done9:;
    arg1 = load<F64>(((value3 << 3) + 4593536u), 0u);
done4:;
    return arg1;
}

// 原函式 1315
U32 recordreaders1315(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 8);
    if (word0 != owners505()) {
        owners1719(load<U32>(input, 8));
    }
    return input;
}

// 原函式 1321
U32 recordreaders1321(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
repeat2:;
    if (arg1 != arg2) {
        if (load<U32>(arg1, 0) != arg3) goto done3;
        word0 = arg1;
        goto done4;
    }
    word0 = arg2;
done4:;
    return word0;
done3:;
    arg1 = arg1 + 4u;
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 1325
U32 recordreaders1325(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    arg3 = arg3 & 255u;
repeat2:;
    if (arg1 != arg2) {
        if (U32(load<U8>(arg1, 0)) != arg3) goto done3;
        word0 = arg1;
        goto done4;
    }
    word0 = arg2;
done4:;
    return word0;
done3:;
    ++arg1;
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 1358
U32 recordreaders1358(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0, word1;
    U32 word2;
    F64 value6 = 0, value7 = 0;
    value6 = load<F64>(arg2, 0);
    value7 = load<F64>(arg1, 0);
    value4 = U32(value6 < value7) ? arg2 : arg1;
    value3 = load<U32>(value4, 68);
    word0 = value3;
    if (word0 == 2147483649u) {
        word0 = load<U32>(value4, 32);
        word0 = load<U32>(word0, 152);
        word0 = load<U32>(word0, 0);
        value2 = load<U32>(word0, 8);
        value3 = 0u;
        do {
            if (!(!browserhooks688(value4, value2))) goto branch6;
            value5 = U32(value3 < 9u);
            ++value3;
        } while (value5);
    branch6:;
        value2 = 2147483649u;
        value3 = load<U32>(value4, 68);
        word0 = value3;
        if (word0 == 2147483649u) {
            value6 = load<F64>(arg2, 0);
            value7 = load<F64>(arg1, 0);
            goto done2;
        }
        value7 = load<F64>(arg1, 0);
        value6 = load<F64>(arg2, 0);
    }
    if (value6 < value7) {
        word0 = 0u - load<U32>(arg2, 76);
        goto done3;
    }
    word0 = load<U32>(arg1, 76);
done3:;
    value2 = word0;
    if (!value3) {
        value2 = 0u;
        goto done2;
    }
    value2 = value3 - value2;
    word0 = value2;
    word2 = S32(value2) < 0;
    value4 = S32(value2) >> (31 & 31);
    value2 = (value2 ^ value4) - value4;
    value4 = S32(value3) >> (31 & 31);
    value4 = (value3 ^ value4) - value4;
    value2 = U32(U32(value3 != 2147483647u) ? U32(U32(U32(value2 == value4) ? word2 : U32(value2 < value4)) ? word0 : value3) : value3);
done2:;
    word0 = value2 == 2147483649u;
    if (value6 > value7) {
        word1 = 0u - load<U32>(arg1, 76);
        goto done10;
    }
    word1 = load<U32>(arg2, 76);
done10:;
    word0 = load<U8>(U32(U32(U32(word0 | U32(word1 != value2)) | U32(U32(value2 != 0u) << 1)) + 4560416u), 0u);
    return word0;
}

// 原函式 1378
void recordreaders1378(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word3;
    F64 value3 = 0, decimal3, decimal4;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 0.0) goto done2;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 0.0) goto done2;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 16);
    decimal4 = load<F64>(value1, 24);
    value3 = indirect936(word0, 2u, value1, decimal3, decimal4);
    if (value3 < 0.0) goto done2;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4);
    word0 = recordwriters433(word0, value3, 0.0, word3);
done2:;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 1.0) goto done4;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 1.0) goto done4;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 0);
    decimal4 = load<F64>(value1, 8);
    value3 = indirect936(word0, 2u, (value1 + 16u), decimal3, decimal4);
    if (value3 < 0.0) goto done4;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4) + 16u;
    word0 = recordwriters433(word0, value3, 1.0, word3);
done4:;
}

// 原函式 1384
void recordreaders1384(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word3;
    F64 value3 = 0, decimal3, decimal4;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 0.0) goto done2;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 0.0) goto done2;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 16);
    decimal4 = load<F64>(value1, 24);
    value3 = indirect936(word0, 4u, value1, decimal3, decimal4);
    if (value3 < 0.0) goto done2;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4);
    word0 = recordwriters433(word0, value3, 0.0, word3);
done2:;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 1.0) goto done4;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 1.0) goto done4;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 0);
    decimal4 = load<F64>(value1, 8);
    value3 = indirect936(word0, 4u, (value1 + 16u), decimal3, decimal4);
    if (value3 < 0.0) goto done4;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4) + 16u;
    word0 = recordwriters433(word0, value3, 1.0, word3);
done4:;
}

// 原函式 1388
void recordreaders1388(U32 input) {
    U32 value1 = 0, value2 = 0, word0, word3;
    F64 value3 = 0, decimal3, decimal4;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 0.0) goto done2;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 0.0) goto done2;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 16);
    decimal4 = load<F64>(value1, 24);
    value3 = indirect936(word0, 3u, value1, decimal3, decimal4);
    if (value3 < 0.0) goto done2;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4);
    word0 = recordwriters433(word0, value3, 0.0, word3);
done2:;
    value1 = load<U32>(input, 8);
    value2 = load<U8>(value1, 454);
    if (value2) {
        if (load<F64>(value1, 344) == 1.0) goto done4;
        if ((load<F64>(((value2 << 3) + value1), 336u)) == 1.0) goto done4;
    }
    word0 = load<U32>(input, 0);
    value1 = load<U32>(input, 4);
    decimal3 = load<F64>(value1, 0);
    decimal4 = load<F64>(value1, 8);
    value3 = indirect936(word0, 3u, (value1 + 16u), decimal3, decimal4);
    if (value3 < 0.0) goto done4;
    word0 = load<U32>(input, 8);
    word3 = load<U32>(input, 4) + 16u;
    word0 = recordwriters433(word0, value3, 1.0, word3);
done4:;
}

// 原函式 1390
U32 recordreaders1390(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, word0;
    U32 word1;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, real0, real1;
    U64 value27 = 0;
    F64 value28 = 0, value29 = 0;
    value27 = load<U64>(input, 8);
    value2 = U32((value27 >> (32ull & 63)));
    word0 = value2;
    if (S32(word0) <= 0) goto done2;
    value4 = U32(value27);
    value8 = value4 + value2;
    value3 = load<U32>(input, 0);
    value5 = value4 + 1u;
    if (value2 == 1u) {
        value1 = 1u;
        goto done3;
    }
    value1 = 1u;
repeat5:;
    switch (U32(load<U8>(value5, 0))) {
        case 0: goto done3;
        case 1: goto done9;
        case 2: goto done8;
        case 3: goto done8;
        case 4: goto done7;
        default: goto done6;
    }
done9:;
    ++value1;
    goto done6;
done8:;
    value1 = value1 + 2u;
    goto done6;
done7:;
    value1 = value1 + 3u;
done6:;
    ++value5;
    word0 = value5;
    if (word0 != value8) goto repeat5;
    value5 = value8;
done3:;
    value26 = load<F32>(input, 28);
repeat10:;
    if (S32(value1) >= 3) {
        value10 = value1 - 1u;
        value4 = value10 & 3u;
        value18 = load<F32>(value3, 4);
        value6 = 0u;
        input = 1u;
        if ((value1 - 2u) < 3u) {
            value2 = 0u;
            goto done13;
        }
        value7 = value10 & 4294967292u;
        value2 = 0u;
        value9 = 0u;
        do {
            value11 = input + 3u;
            value19 = load<F32>((value3 + (value11 << 3)), 4u);
            value12 = input + 2u;
            value20 = load<F32>((value3 + (value12 << 3)), 4u);
            value13 = input + 1u;
            value21 = load<F32>((value3 + (value13 << 3)), 4u);
            value22 = load<F32>((value3 + (input << 3)), 4u);
            value14 = value18 < value22;
            value18 = value14 ? value22 : value18;
            value15 = value18 < value21;
            value18 = value15 ? value21 : value18;
            value16 = value18 < value20;
            value18 = value16 ? value20 : value18;
            value17 = value18 < value19;
            value18 = value17 ? value19 : value18;
            value2 = value17 ? value11 : (value16 ? value12 : (value15 ? value13 : (value14 ? input : value2)));
            input = input + 4u;
            value9 = value9 + 4u;
            word0 = value9;
        } while (word0 != value7);
        input = value7 | 1u;
    done13:;
        if (value4) {
            do {
                value19 = load<F32>((value3 + (input << 3)), 4u);
                value7 = value18 < value19;
                value18 = value7 ? value19 : value18;
                value2 = value7 ? input : value2;
                ++input;
                ++value6;
                word0 = value6;
            } while (word0 != value4);
        }
        value9 = value3 + (value2 << 3);
        value18 = load<F32>(value9, 4);
        real0 = value18;
        if (real0 < value26) goto done18;
        input = value2;
        value6 = input + 1u;
        word0 = value3 + (srem<S32>(value6, value1) << 3);
        if (load<F32>(word0, 4) != value18) goto done20;
        if (S32(value1) <= S32(value6)) goto done20;
        value4 = value2;
        value7 = value4;
        word0 = value7;
        value20 = load<F32>(value9, 0);
        value21 = value20;
        real0 = value21;
        do {
            input = value3 + (value6 << 3);
            word1 = input;
            if (!(value18 == load<F32>(word1, 4))) goto branch22;
            value19 = load<F32>(input, 0);
            real1 = value19;
            if (value20 > real1) {
                value7 = value6;
                value20 = value19;
                goto done23;
            }
            if (!U32(value19 > value21)) goto done23;
            value21 = value19;
            value4 = value6;
        done23:;
            ++value6;
            word0 = value6;
        } while (word0 != value1);
    branch22:;
        input = value2;
        if (value4 == value7) goto done20;
        real0 = F32(S32((value7 - value4)));
        goto done19;
    done20:;
        do {
            input = srem<S32>((input + value10), value1);
            word0 = input;
            if (word0 == value2) goto done18;
            value4 = value3 + (input << 3);
            value22 = load<F32>(value4, 4);
            value19 = load<F32>(value9, 0);
            real0 = value19;
            value25 = load<F32>(value4, 0);
            real1 = value25;
        } while (U32(real0 == real1) & U32(value18 == value22));
        input = value2;
        do {
            input = srem<S32>((input + 1u), value1);
            word1 = input;
            if (value2 == word1) {
                value20 = value18;
                value21 = value19;
                goto done27;
            }
            value4 = value3 + (input << 3);
            value20 = load<F32>(value4, 4);
            value21 = load<F32>(value4, 0);
            real1 = value21;
            if (value19 != real1) goto done27;
        } while (value18 == value20);
    done27:;
        value23 = ((value19 - value25) * (value20 - value22)) - ((value21 - value25) * (value18 - value22));
        if (value23 == 0.0f) {
            value28 = F64(value25);
            value29 = F64(value22);
            value23 = F32((((F64(value19) - value28) * (F64(value20) - value29)) - ((F64(value21) - value28) * (F64(value18) - value29))));
        }
        real0 = U32(value23 == 0.0f) ? (U32(value18 == value22) ? (U32(value18 == value20) ? (value19 - value21) : value23) : value23) : value23;
    done19:;
        value19 = real0;
        if (real0 == 0.0f) goto done18;
        value24 = value19;
        value26 = value18;
    done18:;
        if (value5 < value8) goto done11;
        goto done2;
    }
    if (value5 >= value8) goto done2;
done11:;
    value3 = value3 + (value1 << 3);
    value1 = 1u;
    ++value5;
    word0 = value5;
    if (word0 >= value8) goto repeat10;
repeat30:;
    switch (U32(load<U8>(value5, 0))) {
        case 0: goto repeat10;
        case 1: goto done34;
        case 2: goto done33;
        case 3: goto done33;
        case 4: goto done32;
        default: goto done31;
    }
done34:;
    ++value1;
    goto done31;
done33:;
    value1 = value1 + 2u;
    goto done31;
done32:;
    value1 = value1 + 3u;
done31:;
    ++value5;
    word0 = value5;
    if (word0 != value8) goto repeat30;
    value5 = value8;
    goto repeat10;
done2:;
    return U32(U32(value24 != 0.0f) ? U32(!U32(value24 > 0.0f)) : 2u);
}

// 原函式 1393
U32 recordreaders1393(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 word0, word1;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    F32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    F32 real0, real1;
    value14 = load<F32>(input, 0);
    value13 = load<F32>(input, 4);
    value15 = load<F32>(input, 8);
    value17 = load<F32>(input, 12);
    value16 = (((value14 - value14) * value13) * value15) * value17;
    real0 = value16;
    if (real0 != value16) goto done3;
    if (!U32(value14 <= value15)) goto done3;
    if (!U32(value13 <= value17)) goto done3;
    value24 = load<F32>(input, 16);
    real0 = value24;
    value16 = load<F32>(input, 24);
    real1 = value16;
    if (!values1162(real0, real1, value14, value15)) goto done3;
    value20 = load<F32>(input, 40);
    real0 = value20;
    value18 = load<F32>(input, 32);
    real1 = value18;
    if (!values1162(real0, real1, value14, value15)) goto done3;
    value21 = load<F32>(input, 20);
    real0 = value21;
    value23 = load<F32>(input, 44);
    real1 = value23;
    if (!values1162(real0, real1, value13, value17)) goto done3;
    value19 = load<F32>(input, 28);
    real0 = value19;
    value22 = load<F32>(input, 36);
    real1 = value22;
    if (!values1162(real0, real1, value13, value17)) goto done3;
    if (value16 != value18) goto done5;
    if (value19 != value22) goto done5;
    word0 = U32(value16 == value24) & U32(value19 == value21);
    goto done4;
done5:;
    word0 = 0u;
done4:;
    value1 = word0;
    value4 = load<U32>(input, 48);
    if (value4 > 5u) goto done3;
    value2 = value20 == 0.0f;
    value6 = value23 == 0.0f;
    value7 = value18 == 0.0f;
    value8 = value22 == 0.0f;
    value9 = value19 == 0.0f;
    value10 = value16 == 0.0f;
    value11 = value24 == 0.0f;
    value12 = value21 == 0.0f;
    input = (((value2 | value6) & (value7 | value8)) & (value9 | value10)) & (value11 | value12);
    value3 = value22 == value23;
    value1 = U32(U32(value3 & U32(value18 == value20)) & value1);
    value3 = U32(U32(U32(U32(value20 == value24) & U32(value19 == value21)) & U32(value16 == value18)) & value3);
    value2 = (((value2 & value6) & value7) & value8) & ((value11 & value12) & (value9 & value10));
    switch (value4) {
        case 0: goto done14;
        case 1: goto done13;
        case 2: goto done12;
        case 3: goto done11;
        case 4: goto done10;
        case 5: goto done9;
        default: goto done6;
    }
done14:;
    if (U32(value14 < value15) & U32(value13 < value17)) goto done3;
    if (((value1 & value2) & input)) goto done6;
    goto done3;
done13:;
    if (!U32(value14 < value15)) goto done3;
    if (!U32(value13 < value17)) goto done3;
    if (((value1 & value2) & input)) goto done6;
    goto done3;
done12:;
    if (U32(U32(!value1) | U32(U32(U32(!U32(value14 < value15)) | U32(!U32(value13 < value17))) | value2)) | input) goto done3;
    value13 = F32(((F64(value17) - F64(value13)) * 0.5));
    input = __builtin_bit_cast(U32, value13);
    value2 = U32(U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u));
    value1 = U32(U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u));
    value14 = F32(((F64(value15) - F64(value14)) * 0.5));
    value15 = __builtin_fabsf((value24 - value14));
    input = __builtin_bit_cast(U32, value14);
    if (U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u)) {
        input = 1u;
        if (!U32((__builtin_fabsf((value21 - value13))) <= 0.000244140625f)) {
            input = __builtin_bit_cast(U32, value21);
            if (value1 | U32(U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u))) goto done3;
            input = U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u);
            input = U32(U32(U32(input < value2) ? (value2 - input) : (input - value2)) < 5u);
        }
        if (!U32(value15 <= 0.000244140625f)) goto done2;
        if (input) goto done7;
        goto done2;
    }
    input = U32(U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u));
    value3 = 1u;
    if (!value1) {
        if (value15 <= 0.000244140625f) goto done18;
        value1 = __builtin_bit_cast(U32, value24);
        if ((value1 & 2139095040u) == 2139095040u) {
            value3 = 0u;
            if ((value1 & 8388607u)) goto done18;
        }
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value3 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) < 5u);
    done18:;
        value1 = 1u;
        if (!U32((__builtin_fabsf((value21 - value13))) <= 0.000244140625f)) {
            value1 = __builtin_bit_cast(U32, value21);
            if ((value1 & 2139095040u) == 2139095040u) {
                if ((value1 & 8388607u)) goto done3;
            }
            value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
            value1 = U32(U32(U32(value1 < value2) ? (value2 - value1) : (value1 - value2)) < 5u);
        }
        if (!(value1 & value3)) goto done3;
        value3 = 1u;
        word0 = 1u;
        if ((__builtin_fabsf((value16 - value14))) <= 0.000244140625f) goto done22;
        value4 = __builtin_bit_cast(U32, value16);
        if ((value4 & 2139095040u) == 2139095040u) {
            word0 = 0u;
            if ((value4 & 8388607u)) goto done22;
        }
        value1 = U32(S32(value4) < 0) ? (0u - value4) : (value4 | 2147483648u);
        word0 = U32(U32(input > value1) ? (input - value1) : (value1 - input)) < 5u;
    done22:;
        value1 = word0;
        if (!U32((__builtin_fabsf((value19 - value13))) <= 0.000244140625f)) {
            value3 = __builtin_bit_cast(U32, value19);
            if ((value3 & 8388607u) ? U32((value3 & 2139095040u) == 2139095040u) : 0u) goto done3;
            value3 = U32(S32(value3) < 0) ? (0u - value3) : (value3 | 2147483648u);
            value3 = U32(U32(U32(value2 > value3) ? (value2 - value3) : (value3 - value2)) < 5u);
        }
        value4 = 1u;
        if (!(value1 & value3)) goto done3;
        if ((__builtin_fabsf((value18 - value14))) <= 0.000244140625f) goto done25;
        value1 = __builtin_bit_cast(U32, value18);
        if ((value1 & 2139095040u) == 2139095040u) {
            value4 = 0u;
            if ((value1 & 8388607u)) goto done25;
        }
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value4 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) < 5u);
    done25:;
        value1 = 1u;
        if ((__builtin_fabsf((value22 - value13))) <= 0.000244140625f) {
            word0 = 1u;
            goto done27;
        }
        value1 = __builtin_bit_cast(U32, value22);
        if ((value1 & 8388607u) ? U32((value1 & 2139095040u) == 2139095040u) : 0u) goto done3;
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        word0 = U32(U32(value1 < value2) ? (value2 - value1) : (value1 - value2)) < 5u;
    done27:;
        if (!(word0 & value4)) goto done3;
        value3 = 1u;
        word0 = 1u;
        if ((__builtin_fabsf((value20 - value14))) <= 0.000244140625f) goto done28;
        value4 = __builtin_bit_cast(U32, value20);
        if ((value4 & 2139095040u) == 2139095040u) {
            word0 = 0u;
            if ((value4 & 8388607u)) goto done28;
        }
        value1 = U32(S32(value4) < 0) ? (0u - value4) : (value4 | 2147483648u);
        word0 = U32(U32(input > value1) ? (input - value1) : (value1 - input)) < 5u;
    done28:;
        if ((__builtin_fabsf((value23 - value13))) <= 0.000244140625f) {
            word1 = 1u;
            goto done30;
        }
        input = __builtin_bit_cast(U32, value23);
        if ((input & 8388607u) ? U32((input & 2139095040u) == 2139095040u) : 0u) goto done3;
        input = U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u);
        word1 = U32(U32(input < value2) ? (value2 - input) : (input - value2)) < 5u;
    done30:;
        if ((word0 & word1)) goto done6;
        goto done3;
    }
    value1 = 0u;
    if (!U32(value15 <= 0.000244140625f)) {
        value1 = __builtin_bit_cast(U32, value24);
        if ((value1 & 8388607u) ? U32((value1 & 2139095040u) == 2139095040u) : 0u) goto done3;
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value1 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) > 4u);
    }
    if (!U32((__builtin_fabsf((value21 - value13))) <= 0.000244140625f)) goto done3;
    if (value1) {
        goto done3;
    done11:;
        word0 = !U32(U32(U32(!value1) | U32(U32(U32(!U32(value14 < value15)) | U32(!U32(value13 < value17))) | value2)) | input);
        if (word0) goto done6;
        goto done3;
    done10:;
        if (U32(U32(U32(U32(!U32(value14 < value15)) | U32(!U32(value13 < value17))) | value2) | value1) | input) goto done3;
        if (value3) goto done6;
        goto done3;
    done9:;
        if (value3 | U32(U32(U32(U32(U32(!U32(value14 < value15)) | U32(!U32(value13 < value17))) | value2) | value1) | input)) goto done3;
        goto done6;
    }
    value1 = 0u;
    if (!U32((__builtin_fabsf((value16 - value14))) <= 0.000244140625f)) {
        value1 = __builtin_bit_cast(U32, value16);
        if ((value1 & 8388607u) ? U32((value1 & 2139095040u) == 2139095040u) : 0u) goto done3;
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value1 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) > 4u);
    }
    if (!U32((__builtin_fabsf((value19 - value13))) <= 0.000244140625f)) goto done3;
    if (value1) goto done3;
    value1 = 0u;
    if (!U32((__builtin_fabsf((value18 - value14))) <= 0.000244140625f)) {
        value1 = __builtin_bit_cast(U32, value18);
        if ((value1 & 8388607u) ? U32((value1 & 2139095040u) == 2139095040u) : 0u) goto done3;
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value1 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) > 4u);
    }
    if (!U32((__builtin_fabsf((value22 - value13))) <= 0.000244140625f)) goto done3;
    if (value1) goto done3;
    value1 = 0u;
    if (!U32((__builtin_fabsf((value20 - value14))) <= 0.000244140625f)) {
        value1 = __builtin_bit_cast(U32, value20);
        if ((value1 & 8388607u) ? U32((value1 & 2139095040u) == 2139095040u) : 0u) goto done3;
        value1 = U32(S32(value1) < 0) ? (0u - value1) : (value1 | 2147483648u);
        value1 = U32(U32(U32(input > value1) ? (input - value1) : (value1 - input)) > 4u);
    }
    if (!U32((__builtin_fabsf((value23 - value13))) <= 0.000244140625f)) goto done3;
    if (!value1) goto done6;
    goto done3;
done7:;
    input = 1u;
    if (!U32((__builtin_fabsf((value19 - value13))) <= 0.000244140625f)) {
        input = __builtin_bit_cast(U32, value19);
        if (value1 | U32(U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u))) goto done3;
        input = U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u);
        input = U32(U32(U32(input < value2) ? (value2 - input) : (input - value2)) < 5u);
    }
    if (!U32((__builtin_fabsf((value16 - value14))) <= 0.000244140625f)) goto done2;
    if (!input) goto done2;
    input = 1u;
    if (!U32((__builtin_fabsf((value22 - value13))) <= 0.000244140625f)) {
        input = __builtin_bit_cast(U32, value22);
        if (value1 | U32(U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u))) goto done3;
        input = U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u);
        input = U32(U32(U32(input < value2) ? (value2 - input) : (input - value2)) < 5u);
    }
    if (!U32((__builtin_fabsf((value18 - value14))) <= 0.000244140625f)) goto done2;
    if (!input) goto done2;
    input = 1u;
    if (!U32((__builtin_fabsf((value23 - value13))) <= 0.000244140625f)) {
        input = __builtin_bit_cast(U32, value23);
        if (value1 | U32(U32((input & 2139095040u) == 2139095040u) & U32((input & 8388607u) != 0u))) goto done3;
        input = U32(S32(input) < 0) ? (0u - input) : (input | 2147483648u);
        input = U32(U32(U32(input < value2) ? (value2 - input) : (input - value2)) < 5u);
    }
    if (!U32((__builtin_fabsf((value20 - value14))) <= 0.000244140625f)) goto done2;
    if (!input) goto done3;
done6:;
    value5 = 1u;
done3:;
    return value5;
done2:;
    return 0u;
}

// 原函式 1434
U32 recordreaders1434(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0;
    if (arg2 == arg3) goto done3;
    value4 = load<S8>(arg2, 0);
    switch ((value4 - 34u)) {
        case 0: goto done12;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done4;
        case 4: goto done4;
        case 5: goto done4;
        case 6: goto done4;
        case 7: goto done4;
        case 8: goto done4;
        case 9: goto done4;
        case 10: goto done4;
        case 11: goto done4;
        case 12: goto done4;
        case 13: goto done12;
        case 14: goto done4;
        case 15: goto done4;
        case 16: goto done4;
        case 17: goto done4;
        case 18: goto done4;
        case 19: goto done4;
        case 20: goto done4;
        case 21: goto done4;
        case 22: goto done4;
        case 23: goto done4;
        case 24: goto done4;
        case 25: goto done4;
        case 26: goto done4;
        case 27: goto done4;
        case 28: goto done4;
        case 29: goto done4;
        case 30: goto done4;
        case 31: goto done4;
        case 32: goto done4;
        case 33: goto done4;
        case 34: goto done4;
        case 35: goto done4;
        case 36: goto done4;
        case 37: goto done4;
        case 38: goto done4;
        case 39: goto done4;
        case 40: goto done4;
        case 41: goto done4;
        case 42: goto done4;
        case 43: goto done4;
        case 44: goto done4;
        case 45: goto done4;
        case 46: goto done4;
        case 47: goto done4;
        case 48: goto done4;
        case 49: goto done4;
        case 50: goto done4;
        case 51: goto done4;
        case 52: goto done4;
        case 53: goto done4;
        case 54: goto done4;
        case 55: goto done4;
        case 56: goto done4;
        case 57: goto done4;
        case 58: goto done12;
        case 59: goto done4;
        case 60: goto done4;
        case 61: goto done4;
        case 62: goto done4;
        case 63: goto done11;
        case 64: goto done10;
        case 65: goto done4;
        case 66: goto done4;
        case 67: goto done4;
        case 68: goto done9;
        case 69: goto done4;
        case 70: goto done4;
        case 71: goto done4;
        case 72: goto done4;
        case 73: goto done4;
        case 74: goto done4;
        case 75: goto done4;
        case 76: goto done8;
        case 77: goto done4;
        case 78: goto done4;
        case 79: goto done4;
        case 80: goto done7;
        case 81: goto done4;
        case 82: goto done6;
        case 83: goto done4;
        case 84: goto done5;
        default: goto done4;
    }
done12:;
    if (arg4) {
        recordwriters565(arg4, value4);
        goto done13;
    }
    indirect556(arg1, value4);
done13:;
    goto done2;
done11:;
    if (arg4) {
        recordwriters565(arg4, 7u);
        goto done15;
    }
    indirect556(arg1, 7u);
done15:;
    goto done2;
done10:;
    if (arg4) {
        recordwriters565(arg4, 8u);
        goto done17;
    }
    indirect556(arg1, 8u);
done17:;
    goto done2;
done9:;
    if (arg4) {
        recordwriters565(arg4, 12u);
        goto done19;
    }
    indirect556(arg1, 12u);
done19:;
    goto done2;
done8:;
    if (arg4) {
        recordwriters565(arg4, 10u);
        goto done21;
    }
    indirect556(arg1, 10u);
done21:;
    goto done2;
done7:;
    if (arg4) {
        recordwriters565(arg4, 13u);
        goto done23;
    }
    indirect556(arg1, 13u);
done23:;
    goto done2;
done6:;
    if (arg4) {
        recordwriters565(arg4, 9u);
        goto done25;
    }
    indirect556(arg1, 9u);
done25:;
    goto done2;
done5:;
    if (arg4) {
        recordwriters565(arg4, 11u);
        goto done27;
    }
    indirect556(arg1, 11u);
done27:;
    goto done2;
done4:;
    if ((value4 & 4294967288u) != 48u) goto done3;
    value5 = value4 - 48u;
    value4 = arg2 + 1u;
    if (value4 == arg3) goto done29;
    value6 = load<U8>(value4, 0);
    if ((value6 & 248u) != 48u) {
        arg3 = value4;
        goto done29;
    }
    value5 = ((value5 << 3) + value6) - 48u;
    value4 = arg2 + 2u;
    if (value4 == arg3) goto done29;
    value6 = load<U8>(value4, 0);
    if ((value6 & 248u) != 48u) {
        arg3 = value4;
        goto done29;
    }
    arg3 = arg2 + 3u;
    value5 = ((value5 << 3) + value6) - 48u;
done29:;
    if (arg4) {
        recordwriters565(arg4, U32(S32((value5 << 24)) >> (24 & 31)));
        return arg3;
    }
    indirect556(arg1, U32(S32((value5 << 24)) >> (24 & 31)));
    return arg3;
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    return (arg2 + 1u);
}

// 原函式 1516
U64 recordreaders1516(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    U64 value6 = 0, value7 = 0, value8 = 0, wide1;
    value2 = load<U32>(input, 28);
    value3 = load<U32>(input, 24);
    if (S32(load<S8>(value3, 0)) > (-2)) {
        value1 = value3;
        goto done2;
    }
    value1 = value3;
    do {
        value6 = load<U64>(value1, 0);
        wide1 = (((value6 >> (7ull & 63)) & (value6 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
        value4 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
        value2 = value2 + (value4 & 248u);
        value1 = value1 + (value4 >> 3);
        word0 = value1;
    } while (S32(load<S8>(word0, 0)) < (-1));
done2:;
    value6 = 0ull;
    value3 = value3 + load<U32>(input, 36);
    if (!(value3 != value1)) goto branch5;
repeat6:;
    value7 = U64(load<U32>(value2, 4));
    value8 = 0ull;
    input = load<U16>(value2, 0);
    value4 = input & 255u;
    value5 = value4 - 94u;
    if (((1u << (value5 & 31)) & 16794625u) ? U32(value5 <= 24u) : 0u) goto done7;
    switch ((value4 - 1u)) {
        case 0: goto done7;
        case 1: goto done8;
        case 2: goto done8;
        case 3: goto done7;
        default: goto done8;
    }
done8:;
    if (input > 2047u) goto done7;
    value8 = (load<U64>((((input >> 8) << 3) + 443216u), 0u)) * value7;
done7:;
    value2 = value2 + 8u;
    input = value1 + 1u;
    if (S32(load<S8>(value1, 1)) <= (-2)) {
        do {
            value7 = load<U64>(input, 0);
            wide1 = (((value7 >> (7ull & 63)) & (value7 ^ 18446744073709551615ull)) | 71775015237779198ull) + 1ull;
            value1 = U32(U64(__builtin_ctzg(wide1, 64))) + 7u;
            value2 = value2 + (value1 & 248u);
            input = input + (value1 >> 3);
            word0 = input;
        } while (S32(load<S8>(word0, 0)) < (-1));
    }
    value6 = value6 + value8;
    value1 = input;
    if (value3 != value1) goto repeat6;
branch5:;
    return value6;
}

// 原函式 1533
F64 recordreaders1533(U64 arg1, U64 arg2) {
    U64 value2 = 0, value3 = 0, wide0;
    U32 frame = 0, value5 = 0;
    frame = clientmem::pushframe(32);
    value3 = arg2 & 9223372036854775807ull;
    if ((value3 - 4323737117252386816ull) < (value3 - 4899634919602388992ull)) {
        value3 = (arg2 << (4ull & 63)) | (arg1 >> (60ull & 63));
        arg1 = arg1 & 1152921504606846975ull;
        if (arg1 >= 576460752303423489ull) {
            value2 = value3 + 4611686018427387905ull;
            goto done2;
        }
        value2 = value3 - 13835058055282163712ull;
        if (arg1 != 576460752303423488ull) goto done2;
        value2 = value2 + (value3 & 1ull);
        goto done2;
    }
    if (!U32(U32(value3 == 9223090561878065152ull) ? U32(!arg1) : U32(value3 < 9223090561878065152ull))) {
        value2 = (((arg2 << (4ull & 63)) | (arg1 >> (60ull & 63))) & 2251799813685247ull) | 9221120237041090560ull;
        goto done2;
    }
    value2 = 9218868437227405312ull;
    if (value3 > 4899634919602388991ull) goto done2;
    value2 = 0ull;
    value5 = U32((value3 >> (48ull & 63)));
    if (value5 < 15249u) goto done2;
    value2 = (arg2 & 281474976710655ull) | 281474976710656ull;
    recordwriters613((frame + 16u), arg1, value2, (value5 - 15233u));
    recordwriters907(frame, arg1, value2, (15361u - value5));
    wide0 = load<U64>(frame, 8) << (4ull & 63);
    arg1 = load<U64>(frame, 0);
    value2 = wide0 | (arg1 >> (60ull & 63));
    wide0 = load<U64>(frame, 16);
    arg1 = U64(U64(U32((wide0 | load<U64>(frame, 24)) != 0ull))) | (arg1 & 1152921504606846975ull);
    if (arg1 >= 576460752303423489ull) {
        value2 = value2 + 1ull;
        goto done2;
    }
    if (arg1 != 576460752303423488ull) goto done2;
    value2 = (value2 & 1ull) + value2;
done2:;
    clientmem::popframe(frame, 32);
    return (__builtin_bit_cast(F64, (value2 | (arg2 & 9223372036854775808ull))));
}

// 原函式 1551
U32 recordreaders1551(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = load<U32>(arg2, 0);
    return U32(word0 == load<U32>(arg3, 0));
}

// 原函式 1574
U32 recordreaders1574(U32 input) {
    return U32(load<U8>(input, 628));
}

// 原函式 1635
F32 recordreaders1635(U32 input) {
    F32 value1 = 0;
    input = load<U8>(input, 5);
    value1 = F32(S32(U32(U32(7u - U32(U32(input < 8u) ? input : 8u)) * 100u)));
    return (U32(value1 > 100.0f) ? value1 : 100.0f);
}

// 原函式 1636
F32 recordreaders1636(U32 input) {
    input = 8u - U32(load<U8>(input, 5));
    return (F32(((F64(U32(U32(input > 8u) ? 0u : input))) * 250.0)));
}

// 原函式 1661
U32 recordreaders1661(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    arg2 = 0u;
    arg1 = arg3;
repeat2:;
    if (arg1 >= arg4) goto done3;
    if (arg2 >= arg5) goto done3;
    value6 = 1u;
    value5 = load<S8>(arg1, 0);
    if (S32(value5) >= 0) goto done4;
    if (value5 < 4294967234u) goto done3;
    if (value5 <= 4294967263u) {
        if (S32((arg4 - arg1)) < 2) goto done3;
        value6 = 2u;
        if ((U32(load<U8>(arg1, 1)) & 192u) == 128u) goto done4;
        goto done3;
    }
    value6 = value5 & 255u;
    if (value5 <= 4294967279u) {
        if (S32((arg4 - arg1)) < 3) goto done3;
        value7 = U32(load<U8>(arg1, 2));
        value5 = U32(load<U8>(arg1, 1));
        if (value6 == 237u) goto done7;
        if (value6 == 224u) {
            if ((value5 & 224u) == 160u) goto done6;
            goto done3;
        }
        if ((value5 & 192u) != 128u) goto done3;
        goto done6;
    }
    if (value5 > 4294967284u) goto done3;
    if (S32((arg4 - arg1)) < 4) goto done3;
    if ((arg5 - arg2) < 2u) goto done3;
    value7 = U32(load<U8>(arg1, 3));
    value8 = U32(load<U8>(arg1, 2));
    value5 = U32(load<U8>(arg1, 1));
    switch ((value6 - 240u)) {
        case 0: goto done13;
        case 1: goto done11;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done12;
        default: goto done11;
    }
done13:;
    if (((value5 + 112u) & 255u) < 48u) goto done10;
    goto done3;
done12:;
    if ((value5 & 240u) == 128u) goto done10;
    goto done3;
done11:;
    if ((value5 & 192u) != 128u) goto done3;
done10:;
    if ((value8 & 192u) != 128u) goto done3;
    if ((value7 & 192u) != 128u) goto done3;
    if ((((value6 << 18) & 1835008u) | ((value5 & 48u) << 12)) > 1114111u) goto done3;
    ++arg2;
    value6 = 4u;
    goto done4;
done7:;
    if ((value5 & 224u) != 128u) goto done3;
done6:;
    value6 = 3u;
    if ((value7 & 192u) != 128u) goto done3;
done4:;
    ++arg2;
    arg1 = arg1 + value6;
    goto repeat2;
done3:;
    return (arg1 - arg3);
}

// 原函式 1664
U32 recordreaders1664(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    arg1 = arg3;
repeat2:;
    if (arg1 >= arg4) goto done3;
    if (arg5 <= value7) goto done3;
    value5 = 1u;
    arg2 = load<S8>(arg1, 0);
    if (S32(arg2) >= 0) goto done4;
    if (arg2 < 4294967234u) goto done3;
    if (arg2 <= 4294967263u) {
        if (S32((arg4 - arg1)) < 2) goto done3;
        value5 = 2u;
        if ((U32(load<U8>(arg1, 1)) & 192u) == 128u) goto done4;
        goto done3;
    }
    value6 = arg2 & 255u;
    if (arg2 <= 4294967279u) {
        if (S32((arg4 - arg1)) < 3) goto done3;
        value8 = U32(load<U8>(arg1, 2));
        arg2 = U32(load<U8>(arg1, 1));
        if (value6 == 237u) goto done7;
        if (value6 == 224u) {
            if ((arg2 & 224u) == 160u) goto done6;
            goto done3;
        }
        if ((arg2 & 192u) != 128u) goto done3;
        goto done6;
    }
    if (arg2 > 4294967284u) goto done3;
    if (S32((arg4 - arg1)) < 4) goto done3;
    value5 = U32(load<U8>(arg1, 3));
    value8 = U32(load<U8>(arg1, 2));
    arg2 = U32(load<U8>(arg1, 1));
    switch ((value6 - 240u)) {
        case 0: goto done13;
        case 1: goto done11;
        case 2: goto done11;
        case 3: goto done11;
        case 4: goto done12;
        default: goto done11;
    }
done13:;
    if (((arg2 + 112u) & 255u) < 48u) goto done10;
    goto done3;
done12:;
    if ((arg2 & 240u) == 128u) goto done10;
    goto done3;
done11:;
    if ((arg2 & 192u) != 128u) goto done3;
done10:;
    if ((value8 & 192u) != 128u) goto done3;
    if ((value5 & 192u) != 128u) goto done3;
    value5 = 4u;
    if ((((value6 << 18) & 1835008u) | ((arg2 & 48u) << 12)) > 1114111u) goto done3;
    goto done4;
done7:;
    if ((arg2 & 224u) != 128u) goto done3;
done6:;
    value5 = 3u;
    if ((value8 & 192u) != 128u) goto done3;
done4:;
    ++value7;
    arg1 = arg1 + value5;
    goto repeat2;
done3:;
    return (arg1 - arg3);
}

// 原函式 1668
void recordreaders1668(U32 arg1, F64 arg2) {
    applytransform(arg1);
    arcpath(load<U32>(arg1, 228), 0.0f, 0.0f, F32(arg2), 0.0f, 6.2831854820251465f, 0u);
}

// 原函式 1735
U32 recordreaders1735(U32 input) {
    U32 value1 = 0, value2 = 0;
    value1 = input;
    do {
        value2 = value1;
        value1 = value2 + 4u;
    } while (load<U32>(value2, 0));
    return U32(S32((value2 - input)) >> (2 & 31));
}

// 原函式 1752
U32 recordreaders1752(U32 arg1, U32 arg2) {
    U32 word0;
    --arg1;
    arg1 = load<S8>(((((arg1 & (0u - arg1)) * 124511785u) >> 27) + 4593632u), 0u);
    if (arg1) {
        word0 = arg1;
        goto done2;
    }
    arg1 = load<S8>((((((0u - arg2) & arg2) * 124511785u) >> 27) + 4593632u), 0u);
    word0 = arg1 ? (arg1 + 32u) : 0u;
done2:;
    return word0;
}

// 原函式 1758
F32 recordreaders1758(F32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word2;
    F32 value4 = 0, value5 = 0, value6 = 0, real0, real1;
    value2 = __builtin_bit_cast(U32, input);
    value1 = value2 & 2147483647u;
    if (value1 >= 1283457024u) {
        real1 = __builtin_copysignf(1.570796251296997f, input);
        word2 = (U32(__builtin_bit_cast(U32, input)) & 2147483647u) > 2139095040u;
        return (word2 ? input : real1);
    }
    if (value1 <= 1054867455u) {
        word0 = 4294967295u;
        if (value1 >= 964689920u) goto done4;
        goto done3;
    }
    input = __builtin_fabsf(input);
    if (value1 <= 1066926079u) {
        if (value1 <= 1060110335u) {
            input = ((input + input) + -1.0f) / (input + 2.0f);
            word0 = 0u;
            goto done4;
        }
        input = (input + -1.0f) / (input + 1.0f);
        word0 = 1u;
        goto done4;
    }
    if (value1 <= 1075576831u) {
        input = (input + -1.5f) / ((input * 1.5f) + 1.0f);
        word0 = 2u;
        goto done4;
    }
    input = -1.0f / input;
    word0 = 3u;
done4:;
    value3 = word0;
    value5 = input * input;
    value4 = value5 * value5;
    value6 = value4 * ((value4 * -0.106480173766613f) + -0.19999158382415771f);
    value4 = value5 * ((value4 * ((value4 * 0.06168760731816292f) + 0.14253635704517365f)) + 0.333333283662796f);
    if (value1 <= 1054867455u) {
        return (input - (input * (value6 + value4)));
    }
    value1 = value3 << 2;
    real0 = load<F32>((value1 + 4593600u), 0u);
    input = real0 - (((input * (value6 + value4)) - (load<F32>((value1 + 4593616u), 0u))) - input);
    input = U32(S32(value2) < 0) ? (-input) : input;
done3:;
    return input;
}

// 原函式 1759
F64 recordreaders1759(F64 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, decimal0, decimal1, decimal2;
    F64 decimal3;
    U32 value4 = 0, value5 = 0, word0, word2;
    U64 value6 = 0;
    value6 = __builtin_bit_cast(U64, input);
    value4 = (U32((value6 >> (32ull & 63)))) & 2147483647u;
    if (value4 >= 1141899264u) {
        decimal1 = __builtin_copysign(1.5707963267948966, input);
        word2 = (U64(__builtin_bit_cast(U64, input)) & 9223372036854775807ull) > 9218868437227405312ull;
        return (word2 ? input : decimal1);
    }
    if (value4 <= 1071382527u) {
        word0 = 4294967295u;
        if (value4 >= 1044381696u) goto done4;
        goto done3;
    }
    input = __builtin_fabs(input);
    if (value4 <= 1072889855u) {
        if (value4 <= 1072037887u) {
            input = ((input + input) + -1.0) / (input + 2.0);
            word0 = 0u;
            goto done4;
        }
        input = (input + -1.0) / (input + 1.0);
        word0 = 1u;
        goto done4;
    }
    if (value4 <= 1073971199u) {
        input = (input + -1.5) / ((input * 1.5) + 1.0);
        word0 = 2u;
        goto done4;
    }
    input = -1.0 / input;
    word0 = 3u;
done4:;
    value5 = word0;
    value2 = input * input;
    value1 = value2 * value2;
    decimal2 = value1 * ((value1 * ((value1 * -0.036531572744216916) + -0.058335701337905735)) + -0.0769187620504483);
    value3 = value1 * ((value1 * (decimal2 + -0.11111110405462356)) + -0.19999999999876483);
    decimal3 = value1 * ((value1 * ((value1 * 0.016285820115365782) + 0.049768779946159324)) + 0.06661073137387531);
    value1 = value2 * ((value1 * ((value1 * (decimal3 + 0.09090887133436507)) + 0.14285714272503466)) + 0.3333333333333293);
    if (value4 <= 1071382527u) {
        return (input - (input * (value3 + value1)));
    }
    value4 = value5 << 3;
    decimal0 = load<F64>((value4 + 4593440u), 0u);
    input = decimal0 - (((input * (value3 + value1)) - (load<F64>((value4 + 4593472u), 0u))) - input);
    input = U32(S64(value6) < S64(0ull)) ? (-input) : input;
done3:;
    return input;
}

// 原函式 1798
U32 recordreaders1798() {
    U32 value0 = 0, value1 = 0;
    value1 = 1u;
    value0 = load<U32>(6563528u, 0);
    if (!value0) goto done2;
    value0 = load<U32>(value0, 0);
    if ((value0 & 63u) != 63u) goto done2;
    value1 = ((value0 ^ 4294967295u) >> 6) & 1u;
done2:;
    return value1;
}

// 原函式 1824
U32 recordreaders1824(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F64 decimal0, decimal1, decimal2;
    U32 word0;
    value1 = load<F64>(input, 8);
    value3 = load<F64>(input, 40);
    value4 = value1 - value3;
    decimal1 = value1;
    value1 = load<F64>(input, 24);
    decimal0 = value4 * (decimal1 - value1);
    value2 = load<F64>(input, 16);
    value5 = load<F64>(input, 32);
    decimal1 = value2 - value5;
    decimal2 = value2;
    value2 = load<F64>(input, 48);
    value6 = decimal2 - value2;
    if ((decimal0 + (decimal1 * value6)) > 0.0) {
        word0 = ((value4 * (value1 - value3)) + (value6 * (value5 - value2))) > 0.0;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 1825
U32 recordreaders1825(U32 input) {
    U32 word0;
    F64 value2 = 0, value3 = 0, decimal0, decimal1, decimal2, decimal3;
    value2 = load<F64>(input, 8);
    decimal0 = value2;
    value3 = load<F64>(input, 16);
    decimal1 = value3;
    decimal2 = load<F64>(input, 24);
    decimal3 = load<F64>(input, 32);
    if (!(!values529(decimal0, decimal1, decimal2, decimal3))) {
        decimal2 = load<F64>(input, 40);
        decimal3 = load<F64>(input, 48);
        word0 = values529(value2, value3, decimal2, decimal3);
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 1833
U32 recordreaders1833(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word2;
    F64 value10 = 0, value11 = 0, decimal0;
    value3 = input;
    do {
        value9 = 1000u;
        value6 = value3;
        value7 = load<U32>(value3, 48);
        if (S32(value7) < 2) goto done3;
        do {
            --value9;
            word0 = value9;
            if (!word0) {
                return 0u;
            }
            value4 = load<U32>(value6, 16);
            if (load<U32>(value4, 48) == value7) goto done7;
            if (load<U8>(value4, 24)) goto done7;
            value1 = value4;
            value2 = value1;
            word0 = value2;
            if (load<U32>(value1, 32) == input) goto done7;
        repeat8:;
            value1 = load<U32>(value1, 44);
            word0 = value1;
            if (!word0) {
                value10 = load<F64>(value4, 0);
                goto done9;
            }
            decimal0 = load<F64>(value1, 0);
            value10 = load<F64>(value4, 0);
            if (!U32((__builtin_fabs((decimal0 - value10))) < 7.62939453125e-06)) goto done9;
            if (load<U32>(value1, 48) == value7) goto repeat8;
            word2 = load<U8>(value1, 24);
            value2 = word2 ? value2 : value1;
            goto repeat8;
        done9:;
            value11 = value10;
            value1 = value4;
            value5 = value1;
            word0 = value5;
        repeat11:;
            if (value11 == 1.0) goto done12;
            value1 = load<U32>(value1, 64);
            word0 = value1;
            if (!word0) goto done12;
            value11 = load<F64>(value1, 0);
            if (!U32((__builtin_fabs((value11 - value10))) < 7.62939453125e-06)) goto done12;
            if (load<U32>(value1, 48) == value7) goto repeat11;
            word2 = load<U8>(value1, 24);
            value5 = word2 ? value5 : value1;
            goto repeat11;
        done12:;
            if (value2 == value5) goto done7;
            do {
                if (value2 == value4) goto done14;
                value8 = load<U32>(value2, 20);
                if (value8 == value2) goto done14;
                value1 = value3;
                word0 = load<U32>(value8, 16);
                value8 = load<U32>(word0, 32);
                if (value8 == input) goto done14;
                do {
                    word0 = load<U32>(value1, 16);
                    if (load<U32>(word0, 32) == value8) goto done6;
                    value1 = load<U32>(value1, 20);
                    word0 = value1;
                } while (word0 != value3);
            done14:;
                if (value2 == value5) goto done7;
                value2 = load<U32>(value2, 64);
            } while (value2);
        done7:;
            value6 = load<U32>(value6, 20);
            word0 = value6;
        } while (word0 != value3);
        goto done3;
    done6:;
        word0 = recordwriters1160(value2, value4);
        word0 = recordwriters1150(value2, value4);
    done3:;
        if (!(load<F64>(value3, 0) != 1.0)) goto branch16;
        value3 = load<U32>(value3, 64);
    } while (value3);
branch16:;
    return 1u;
}

// 原函式 1874
U32 recordreaders1874(U32 arg1, F64 arg2, F64 arg3, F64 arg4, F64 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 word0, word1, word2;
    F64 value11 = 0, value12 = 0, decimal2, decimal0;
    F32 value13 = 0, value14 = 0;
    value9 = load<U8>(arg1, 454);
    word0 = value9;
    if (!word0) {
        value5 = 4294967295u;
        goto done2;
    }
    value10 = arg1 + 240u;
    value5 = 4294967295u;
    do {
        value7 = value5;
        word0 = value7;
        value11 = load<F64>((value10 + (value6 << 3)), 0u);
        if (!U32(((arg2 - value11) * (arg3 - value11)) <= 0.0)) goto done5;
        word0 = value6;
        if (S32(value7) < 0) goto done5;
        value5 = arg1 + (value7 << 4);
        decimal0 = load<F64>(value5, 0) - arg4;
        value8 = arg1 + (value6 << 4);
        value11 = decimal0 * (load<F64>(value8, 8) - arg5);
        value13 = F32(value11);
        word0 = value6;
        word1 = value7;
        decimal2 = load<F64>(value5, 8) - arg5;
        value12 = decimal2 * (load<F64>(value8, 0) - arg4);
        value14 = F32(value12);
        word2 = __builtin_fabsf(value14) <= 9.5367431640625e-07f;
        if (word2 & U32(__builtin_fabsf(value13) <= 9.5367431640625e-07f)) goto done7;
        value5 = __builtin_bit_cast(U32, value14);
        value8 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        word2 = value8;
        value5 = __builtin_bit_cast(U32, value13);
        value5 = U32(S32(value5) < 0) ? (0u - (value5 & 2147483647u)) : value5;
        if (U32(S32(word2) < S32((value5 + 16u))) & U32(S32(value5) < S32((value8 + 16u)))) goto done7;
        decimal2 = value12 - value11;
        goto done6;
    done7:;
        decimal2 = 0.0;
    done6:;
        word0 = U32(decimal2 < 0.0) ? word0 : word1;
    done5:;
        value5 = word0;
        ++value6;
        word0 = value6;
    } while (word0 < value9);
done2:;
    return value5;
}

// 原函式 1876
U32 recordreaders1876(U32 arg1, F64 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal0, decimal1, decimal2;
    U32 frame = 0, value10 = 0, value11 = 0, word0, word2;
    frame = clientmem::pushframe(48);
    decimal0 = load<F64>(arg1, 48);
    value3 = load<F64>(arg1, 0);
    value4 = load<F64>(arg1, 16) * 3.0;
    value6 = load<F64>(arg1, 32) * 3.0;
    value10 = mathusers1158((decimal0 - ((value3 - value4) + value6)), (value6 + ((value3 * 3.0) - (value4 + value4))), ((value3 * -3.0) + value4), (value3 - arg2), arg3);
    if (S32(value10) <= 0) goto done2;
    value6 = load<F64>(arg1, 48);
    value8 = load<F64>(arg1, 32);
    value7 = load<F64>(arg1, 16);
    value4 = load<F64>(arg1, 0);
    do {
        decimal0 = value4;
        value5 = load<F64>((arg3 + (value11 << 3)), 0u);
        if (value5 == 0.0) goto done4;
        decimal0 = value6;
        if (value5 == 1.0) goto done4;
        value3 = value5 * value5;
        decimal0 = value3;
        decimal1 = value3;
        value3 = 1.0 - value5;
        decimal1 = (decimal1 * (value3 * 3.0)) * value8;
        decimal2 = value3;
        value3 = value3 * value3;
        decimal0 = ((decimal0 * value5) * value6) + (decimal1 + (((decimal2 * value3) * value4) + (((value3 * 3.0) * value5) * value7)));
    done4:;
        if (!U32((__builtin_fabs((decimal0 - arg2))) < 1.1920928955078125e-07)) {
            value3 = value8 + ((value4 - value7) - value7);
            word2 = recordwriters573((((value7 - value8) * 3.0) + (value6 - value4)), (value3 + value3), (value7 - value4), frame);
            value10 = recordwriters1381(arg1, frame, word2, arg2, 0u, arg3);
            goto done2;
        }
        ++value11;
        word0 = value11;
    } while (word0 != value10);
done2:;
    clientmem::popframe(frame, 48);
    return value10;
}

// 原函式 1877
U32 recordreaders1877(U32 arg1, F64 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal0, decimal1, decimal2;
    U32 frame = 0, value10 = 0, value11 = 0, word0, word2;
    frame = clientmem::pushframe(48);
    decimal0 = load<F64>(arg1, 56);
    value3 = load<F64>(arg1, 8);
    value4 = load<F64>(arg1, 24) * 3.0;
    value6 = load<F64>(arg1, 40) * 3.0;
    value10 = mathusers1158((decimal0 - ((value3 - value4) + value6)), (value6 + ((value3 * 3.0) - (value4 + value4))), ((value3 * -3.0) + value4), (value3 - arg2), arg3);
    if (S32(value10) <= 0) goto done2;
    value6 = load<F64>(arg1, 56);
    value8 = load<F64>(arg1, 40);
    value7 = load<F64>(arg1, 24);
    value4 = load<F64>(arg1, 8);
    do {
        decimal0 = value4;
        value5 = load<F64>((arg3 + (value11 << 3)), 0u);
        if (value5 == 0.0) goto done4;
        decimal0 = value6;
        if (value5 == 1.0) goto done4;
        value3 = value5 * value5;
        decimal0 = value3;
        decimal1 = value3;
        value3 = 1.0 - value5;
        decimal1 = (decimal1 * (value3 * 3.0)) * value8;
        decimal2 = value3;
        value3 = value3 * value3;
        decimal0 = ((decimal0 * value5) * value6) + (decimal1 + (((decimal2 * value3) * value4) + (((value3 * 3.0) * value5) * value7)));
    done4:;
        if (!U32((__builtin_fabs((decimal0 - arg2))) < 1.1920928955078125e-07)) {
            value3 = value8 + ((value4 - value7) - value7);
            word2 = recordwriters573((((value7 - value8) * 3.0) + (value6 - value4)), (value3 + value3), (value7 - value4), frame);
            value10 = recordwriters1381(arg1, frame, word2, arg2, 1u, arg3);
            goto done2;
        }
        ++value11;
        word0 = value11;
    } while (word0 != value10);
done2:;
    clientmem::popframe(frame, 48);
    return value10;
}

// 原函式 1917
U32 recordreaders1917(U32 input) {
    F32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real0, real1;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, word2, word3;
    value1 = load<F32>(input, 12);
    value2 = load<F32>(input, 4);
    value3 = __builtin_fabsf((value1 - value2));
    value6 = load<F32>(input, 8);
    value4 = load<F32>(input, 0);
    value5 = __builtin_fabsf((value6 - value4));
    value3 = U32(value3 > value5) ? value3 : value5;
    value13 = value3 > -1.0f;
    word3 = value13;
    value3 = value13 ? value3 : -1.0f;
    value5 = load<F32>(input, 20);
    value2 = __builtin_fabsf((value5 - value2));
    value7 = load<F32>(input, 16);
    value4 = __builtin_fabsf((value7 - value4));
    value2 = U32(value2 > value4) ? value2 : value4;
    value13 = value3 < value2;
    word2 = value13 ? 2u : word3;
    value8 = value13 ? value2 : value3;
    value1 = __builtin_fabsf((value5 - value1));
    value2 = __builtin_fabsf((value7 - value6));
    value7 = U32(value1 > value2) ? value1 : value2;
    value13 = value8 < value7;
    value14 = value13 ? 2u : word2;
    value15 = input + (value14 << 3);
    value9 = load<F32>(value15, 0);
    value16 = input + (value13 << 3);
    value2 = load<F32>(value16, 0);
    value1 = value9 - value2;
    input = input + (((value13 ^ value14) ^ 3u) << 3);
    value10 = load<F32>(input, 0);
    value3 = value10 - value2;
    value11 = load<F32>(input, 4);
    value6 = load<F32>(value16, 4);
    value4 = value11 - value6;
    value12 = load<F32>(value15, 4);
    value5 = value12 - value6;
    value1 = ((value1 * value3) + (value4 * value5)) / ((value1 * value1) + (value5 * value5));
    real0 = value1;
    if (!U32(real0 >= 0.0f)) goto done3;
    if (!U32(value1 <= 1.0f)) goto done3;
    real1 = value2;
    value2 = 1.0f - value1;
    value3 = ((value9 * value1) + (real1 * value2)) - value10;
    value1 = ((value12 * value1) + (value6 * value2)) - value11;
    real0 = (value3 * value3) + (value1 * value1);
    goto done2;
done3:;
    real0 = (value3 * value3) + (value4 * value4);
done2:;
    value1 = real0;
    value2 = value13 ? value7 : value8;
    return U32(value1 <= ((value2 * value2) * 4.999999873689376e-06f));
}

// 原函式 1951
U32 recordreaders1951(U32 arg1, U32 arg2) {
    return U32(F64(load<F32>(arg2, 0)) > 0.9999);
}

// 原函式 1952
U32 recordreaders1952(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = load<U8>(arg2, 0);
    word0 = word0 == U32(load<U8>(arg3, 0));
    word1 = load<U8>(arg2, 1);
    return U32(word0 & U32(word1 == U32(load<U8>(arg3, 1))));
}

// 原函式 1981
U32 recordreaders1981(U32 arg1, U32 arg2, U32 arg3) {
    if (arg2 == arg3) goto done2;
    if ((arg2 + 1u) == arg3) goto done2;
    if (U32(load<U8>(arg2, 0)) != 92u) goto done2;
    arg3 = load<S8>(arg2, 1);
    switch ((arg3 - 36u)) {
        case 0: goto done3;
        case 1: goto done2;
        case 2: goto done2;
        case 3: goto done2;
        case 4: goto done2;
        case 5: goto done2;
        case 6: goto done3;
        case 7: goto done2;
        case 8: goto done2;
        case 9: goto done2;
        case 10: goto done3;
        case 11: goto done2;
        case 12: goto done2;
        case 13: goto done2;
        case 14: goto done2;
        case 15: goto done2;
        case 16: goto done2;
        case 17: goto done2;
        case 18: goto done2;
        case 19: goto done2;
        case 20: goto done2;
        case 21: goto done2;
        case 22: goto done2;
        case 23: goto done2;
        case 24: goto done2;
        case 25: goto done2;
        case 26: goto done2;
        case 27: goto done2;
        case 28: goto done2;
        case 29: goto done2;
        case 30: goto done2;
        case 31: goto done2;
        case 32: goto done2;
        case 33: goto done2;
        case 34: goto done2;
        case 35: goto done2;
        case 36: goto done2;
        case 37: goto done2;
        case 38: goto done2;
        case 39: goto done2;
        case 40: goto done2;
        case 41: goto done2;
        case 42: goto done2;
        case 43: goto done2;
        case 44: goto done2;
        case 45: goto done2;
        case 46: goto done2;
        case 47: goto done2;
        case 48: goto done2;
        case 49: goto done2;
        case 50: goto done2;
        case 51: goto done2;
        case 52: goto done2;
        case 53: goto done2;
        case 54: goto done2;
        case 55: goto done3;
        case 56: goto done3;
        case 57: goto done2;
        case 58: goto done3;
        default: goto done2;
    }
done3:;
    indirect556(arg1, arg3);
    arg2 = arg2 + 2u;
done2:;
    return arg2;
}

// 原函式 1985
U32 recordreaders1985(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    if (!(arg2 != arg3)) goto branch4;
    value5 = load<U8>(arg2, 0);
    value4 = S32((value5 << 24)) >> (24 & 31);
    switch ((value4 - 48u)) {
        case 0: goto done6;
        case 1: goto done5;
        case 2: goto done5;
        case 3: goto done5;
        case 4: goto done5;
        case 5: goto done5;
        case 6: goto done5;
        case 7: goto done5;
        case 8: goto done5;
        case 9: goto done5;
        case 10: goto done5;
        case 11: goto done5;
        case 12: goto done5;
        case 13: goto done5;
        case 14: goto done5;
        case 15: goto done5;
        case 16: goto done5;
        case 17: goto done5;
        case 18: goto done5;
        case 19: goto done5;
        case 20: goto done5;
        case 21: goto done5;
        case 22: goto done5;
        case 23: goto done5;
        case 24: goto done5;
        case 25: goto done5;
        case 26: goto done5;
        case 27: goto done5;
        case 28: goto done5;
        case 29: goto done5;
        case 30: goto done5;
        case 31: goto done5;
        case 32: goto done5;
        case 33: goto done5;
        case 34: goto done5;
        case 35: goto done5;
        case 36: goto done5;
        case 37: goto done5;
        case 38: goto done5;
        case 39: goto done5;
        case 40: goto done5;
        case 41: goto done5;
        case 42: goto done5;
        case 43: goto done5;
        case 44: goto done5;
        case 45: goto done5;
        case 46: goto done5;
        case 47: goto done5;
        case 48: goto done5;
        case 49: goto done5;
        case 50: goto done5;
        case 51: goto done9;
        case 52: goto done5;
        case 53: goto done5;
        case 54: goto done14;
        case 55: goto done5;
        case 56: goto done5;
        case 57: goto done5;
        case 58: goto done5;
        case 59: goto done5;
        case 60: goto done5;
        case 61: goto done5;
        case 62: goto done13;
        case 63: goto done5;
        case 64: goto done5;
        case 65: goto done5;
        case 66: goto done12;
        case 67: goto done5;
        case 68: goto done11;
        case 69: goto done8;
        case 70: goto done10;
        case 71: goto done5;
        case 72: goto done7;
        default: goto done5;
    }
done14:;
    if (arg4) {
        recordwriters565(arg4, 12u);
        goto done15;
    }
    indirect556(arg1, 12u);
done15:;
    goto done2;
done13:;
    if (arg4) {
        recordwriters565(arg4, 10u);
        goto done17;
    }
    indirect556(arg1, 10u);
done17:;
    goto done2;
done12:;
    if (arg4) {
        recordwriters565(arg4, 13u);
        goto done19;
    }
    indirect556(arg1, 13u);
done19:;
    goto done2;
done11:;
    if (arg4) {
        recordwriters565(arg4, 9u);
        goto done21;
    }
    indirect556(arg1, 9u);
done21:;
    goto done2;
done10:;
    if (arg4) {
        recordwriters565(arg4, 11u);
        goto done23;
    }
    indirect556(arg1, 11u);
done23:;
    goto done2;
done9:;
    if ((arg2 + 1u) == arg3) goto done3;
    arg3 = load<S8>(arg2, 1);
    if (S32(arg3) < 65) goto done3;
    if (U32(((arg3 - 97u) & 255u) > 25u) & U32(arg3 >= 91u)) goto done3;
    arg3 = arg3 & 31u;
    if (arg4) {
        recordwriters565(arg4, arg3);
        goto done25;
    }
    indirect556(arg1, arg3);
done25:;
    return (arg2 + 2u);
done8:;
    if ((arg2 + 1u) == arg3) goto done3;
    value4 = load<U8>(arg2, 1);
    if ((value4 & 248u) == 48u) goto done27;
    if ((value4 & 254u) == 56u) goto done27;
    if ((((value4 | 32u) - 97u) & 255u) >= 6u) goto done3;
done27:;
    arg2 = arg2 + 2u;
    if (arg2 == arg3) goto done3;
    value4 = load<U8>(arg2, 0);
    if ((value4 & 248u) == 48u) goto done7;
    if ((value4 & 254u) == 56u) goto done7;
    if ((((value4 | 32u) - 97u) & 255u) >= 6u) goto done3;
done7:;
    if ((arg2 + 1u) == arg3) goto done3;
    value5 = 208u;
    value4 = load<U8>(arg2, 1);
    if ((value4 & 248u) == 48u) goto done28;
    if ((value4 & 254u) == 56u) goto done28;
    value5 = 169u;
    value4 = value4 | 32u;
    if (((value4 - 97u) & 255u) >= 6u) goto done3;
done28:;
    if ((arg2 + 2u) == arg3) goto done3;
    value6 = 208u;
    arg3 = load<U8>(arg2, 2);
    if ((arg3 & 248u) == 48u) goto done29;
    if ((arg3 & 254u) == 56u) goto done29;
    value6 = 169u;
    arg3 = arg3 | 32u;
    if (((arg3 - 97u) & 255u) >= 6u) goto done3;
done29:;
    arg3 = (arg3 + value6) + ((value4 + value5) << 4);
    if (arg4) {
        recordwriters565(arg4, U32(S32((arg3 << 24)) >> (24 & 31)));
        goto done30;
    }
    indirect556(arg1, U32(S32((arg3 << 24)) >> (24 & 31)));
done30:;
    return (arg2 + 3u);
done6:;
    if (arg4) {
        recordwriters565(arg4, 0u);
        goto done32;
    }
    indirect556(arg1, 0u);
done32:;
    goto done2;
done5:;
    if (value4 == 95u) goto done3;
    if (S32(value4) >= 0) {
        word0 = load<U32>(arg1, 4);
        word0 = load<U32>(word0, 8) + (value5 << 2);
        if ((U32(load<U8>(word0, 0)) & 96u)) goto done3;
    }
    if (arg4) {
        recordwriters565(arg4, value4);
        goto done35;
    }
    indirect556(arg1, value4);
done35:;
    word0 = arg2 + 1u;
    goto done4;
branch4:;
    word0 = arg2;
done4:;
    return word0;
done3:;
    browserhooks413();
    __builtin_trap();
done2:;
    return (arg2 + 1u);
}

// 原函式 2007
U32 recordreaders2007(U32 arg1, F64 arg2, U32 arg3) {
    U32 value3 = 0;
    if (!U32(load<U8>((arg1 + 10568u), 0u))) goto done2;
    if (!U32((load<F64>((arg1 + 10560u), 0u)) > arg2)) goto done2;
    return U32(arg3 == 4u);
done2:;
    recordwriters480();
    if (arg3 > 4u) goto done4;
    value3 = 1u;
    if (((U32(load<U8>((arg1 + 10436u), 0u)) >> (arg3 & 31)) & 1u)) goto done3;
    if (arg3) goto done4;
    recordwriters480();
    if ((U32(load<U8>(arg1, 10436)) & 1u)) goto done3;
    recordwriters480();
    if ((U32(load<U8>(arg1, 10436)) & 2u)) goto done3;
    recordwriters480();
    if ((U32(load<U8>(arg1, 10436)) & 4u)) goto done3;
    recordwriters480();
    if ((U32(load<U8>(arg1, 10436)) & 8u)) goto done3;
    recordwriters480();
    if ((U32(load<U8>(arg1, 10436)) & 16u)) goto done3;
    recordwriters480();
done4:;
    value3 = 0u;
done3:;
    return value3;
}

// 原函式 2195
F32 recordreaders2195(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0, word2;
    arg1 = 0u;
    value2 = load<U32>(arg2, 8);
    if (!load<U8>(clientmem::worldactive, 0)) goto done2;
    if (!load<U32>(5440920u, 0)) goto done2;
    word0 = load<U32>(5440928u, 0);
    arg2 = load<U32>(word0, 0);
    if (!arg2) goto done2;
    arg2 = load<U32>(arg2, 12);
    if (!arg2) goto done2;
    arg1 = 10u;
    value3 = load<U32>(arg2, 68);
    arg2 = load<U8>(value3, 34);
    if ((arg2 & 8u)) goto done2;
    arg1 = 9u;
    if ((arg2 & 4u)) goto done2;
    arg1 = 8u;
    if ((arg2 & 2u)) goto done2;
    arg1 = 7u;
    if ((arg2 & 1u)) goto done2;
    word2 = S32(load<S8>(value3, 33)) >= 0;
    arg1 = word2 ? 5u : 6u;
done2:;
    return (U32(arg1 > value2) ? 0.0f : 1.0f);
}

// 原函式 2274
void recordreaders2274(U32 arg1, U32 arg2) {
    U32 word0, word1, word2;
    arg1 = load<U32>(arg1, 0);
    word0 = load<U32>(arg1, 4);
    if (!load<U32>(word0, 0)) {
        arg1 = load<U32>(arg1, 0) + 8u;
        arg2 = load<U8>(arg2, 0);
        if (arg2 > 9u) {
            word0 = indirect412(arg1, 418247u, 1u);
            return;
        }
        word0 = arg1;
        arg1 = arg2 << 2;
        word1 = load<U32>((arg1 + 4559452u), 0u);
        word2 = load<U32>((arg1 + 4559492u), 0u);
        word0 = indirect412(word0, word1, word2);
        return;
    }
    recordwriters381(394851u, 0u);
}

// 原函式 2280
U32 recordreaders2280(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0;
    value5 = ((arg1 & 8191u) << 1) + 284048u;
    value7 = arg1 >> 13;
    word0 = value7;
    if (word0 != 7u) {
        word0 = value5;
        goto done2;
    }
    value7 = U32(load<U16>(value5, 0));
    word0 = value5 + 2u;
done2:;
    arg1 = word0;
    do {
        value5 = load<U16>(arg1, 0);
        if ((value5 & 63488u) == 55296u) {
            value5 = (((value5 << 10) & 1047552u) | (U32(load<U16>(arg1, 2)) & 1023u)) + 65536u;
            arg1 = arg1 + 2u;
        }
        value6 = U32(recordwriters2301(value5, (arg2 + (value6 << 2)), U32(U32(S32(arg3) > S32(value6)) ? (arg3 - value6) : 0u), arg4, arg5)) + value6;
        if (S32(value6) < 0) {
            return 4294967294u;
        }
        arg1 = arg1 + 2u;
        value5 = U32(S32(value7) > 0);
        --value7;
    } while (value5);
    return value6;
}

// 原函式 2314
void initunsignedtext(U32 dest, U32 value) {
    const U32 frame = clientmem::pushframe(32);
    const U32 begin = frame + 21u;
    const U32 end = frame + 32u;
    formatunsigneddecimal(frame + 8u, begin, end, value);
    inittextrange(dest, begin, load<U32>(frame, 8));
    stackptr = end;
}

// 原函式 2323
U32 recordreaders2323(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    U32 worldactive2;
    frame = clientmem::pushframe(16);
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    if (!(load<U32>((worldactive2 ? clientmem::worldbase : 0u), 584u))) goto done2;
    word0 = load<U32>((worldactive2 ? clientmem::worldbase : 0u), 592u);
    value2 = load<U32>(word0, 0);
    if (!value2) goto done2;
    value2 = load<U32>(value2, 12);
    if (!value2) goto done2;
    word0 = load<U32>(value2, 64);
    if (!load<U8>(word0, 12)) goto done2;
    value2 = load<U32>(value2, 96);
    if (!load<U8>(value2, 16)) goto done2;
    word0 = load<U8>(arg2, 1);
    if (word0 != U32(load<U8>(value2, 15))) goto done2;
    value2 = U32(load<U8>(value2, 14));
    recordwriters761((frame + 8u));
    if (load<U32>(frame, 12) <= value2) goto done2;
    recordwriters761((frame + 8u));
    value4 = load<U32>(frame, 8);
    if (!value4) goto done2;
    value2 = value4 + (value2 * 88u);
    value4 = load<U8>(value2, 0);
    if (!value4) goto done2;
    value2 = value2 + 4u;
    value4 = value2 + (value4 << 3);
    arg2 = U32(load<U8>(arg2, 0));
    do {
        if (!(arg2 != U32(load<U8>(value2, 0)))) goto branch4;
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value4);
    goto done2;
branch4:;
    word0 = load<U32>(arg1, 60);
    value5 = word0 * load<U32>(value2, 4);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 2325
void recordreaders2325(U32 arg1, U32 arg2) {
    U32 word1;
    word1 = load<U32>(arg1, 0);
    owners493(arg2, load<U32>(word1, 0));
}

// 原函式 2345
U32 recordreaders2345(U32 arg1, U32 arg2) {
    U32 word0, word2;
    word0 = load<U32>(arg1, 28);
    word2 = load<U8>(arg1, 25);
    word2 = word2 == U32(load<U8>(arg2, 1));
    word0 = word2 ? word0 : 0u;
    word2 = load<U8>(arg1, 24);
    word2 = word2 == U32(load<U8>(arg2, 0));
    return (word2 ? word0 : 0u);
}

// 原函式 2384
F32 recordreaders2384(U64 arg1, U64 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0;
    U64 value5 = 0, wide0, wide1;
    frame = clientmem::pushframe(32);
    value5 = arg2 & 9223372036854775807ull;
    if ((value5 - 4575938696385134592ull) < (value5 - 4647433340469641216ull)) {
        value4 = U32((arg2 >> (25ull & 63)));
        value5 = arg2 & 33554431ull;
        if (!U32(U32(value5 == 16777216ull) ? U32(!arg1) : U32(value5 < 16777216ull))) {
            value2 = value4 + 1073741825u;
            goto done2;
        }
        value2 = value4 + 1073741824u;
        if ((arg1 | (value5 ^ 16777216ull)) != 0ull) goto done2;
        value2 = value2 + (value4 & 1u);
        goto done2;
    }
    if (!U32(U32(value5 == 9223090561878065152ull) ? U32(!arg1) : U32(value5 < 9223090561878065152ull))) {
        value2 = ((U32((arg2 >> (25ull & 63)))) & 4194303u) | 2143289344u;
        goto done2;
    }
    value2 = 2139095040u;
    if (value5 > 4647433340469641215ull) goto done2;
    value2 = 0u;
    value4 = U32((value5 >> (48ull & 63)));
    if (value4 < 16145u) goto done2;
    value5 = (arg2 & 281474976710655ull) | 281474976710656ull;
    recordwriters613((frame + 16u), arg1, value5, (value4 - 16129u));
    recordwriters907(frame, arg1, value5, (16257u - value4));
    arg1 = load<U64>(frame, 8);
    value2 = U32((arg1 >> (25ull & 63)));
    wide0 = load<U64>(frame, 0);
    wide1 = load<U64>(frame, 16);
    value5 = wide0 | U64(U64(U32((wide1 | load<U64>(frame, 24)) != 0ull)));
    wide0 = value5;
    arg1 = arg1 & 33554431ull;
    if (!U32(U32(arg1 == 16777216ull) ? U32(!wide0) : U32(arg1 < 16777216ull))) {
        ++value2;
        goto done2;
    }
    if ((value5 | (arg1 ^ 16777216ull)) != 0ull) goto done2;
    value2 = (value2 & 1u) + value2;
done2:;
    clientmem::popframe(frame, 32);
    return (__builtin_bit_cast(F32, (value2 | ((U32((arg2 >> (32ull & 63)))) & 2147483648u))));
}

// 原函式 2396
U32 recordreaders2396(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = load<U32>(arg2, 0);
    return U32(word0 != load<U32>(arg3, 0));
}

// 原函式 2440
U32 recordreaders2440(U32 input) {
    return U32(load<U8>(input, 629));
}

// 原函式 2516
U32 recordreaders2516(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0;
    U32 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0;
    U32 value21 = 0, word0;
    value4 = load<F64>(arg4, 16);
    value10 = load<F64>(arg3, 16);
    value5 = value4 - value10;
    value6 = load<F64>(arg2, 8);
    value7 = load<F64>(arg4, 8);
    value8 = load<F64>(arg2, 16);
    value11 = load<F64>(arg3, 8);
    value12 = value7 - value11;
    value9 = (value5 * (value6 - value7)) - ((value8 - value4) * value12);
    value15 = U32(U32(value9 > 0.0) - U32(value9 < 0.0));
    decimal0 = value5;
    value5 = load<F64>(arg1, 8);
    value9 = load<F64>(arg1, 16);
    value12 = (decimal0 * (value5 - value7)) - ((value9 - value4) * value12);
    value16 = U32(U32(value12 > 0.0) - U32(value12 < 0.0));
    value17 = 1u;
    value12 = value8 - value9;
    value13 = value6 - value5;
    value14 = (value12 * (value11 - value6)) - ((value10 - value8) * value13);
    value20 = U32(value14 > 0.0) - U32(value14 < 0.0);
    word0 = value20;
    value12 = (value12 * (value7 - value6)) - ((value4 - value8) * value13);
    value21 = U32(value12 > 0.0) - U32(value12 < 0.0);
    if (U32(word0 != value21) & U32(value15 != value16)) goto done2;
    value18 = arg1 + 8u;
    value19 = arg2 + 8u;
    arg1 = arg1 + 16u;
    arg2 = arg2 + 16u;
    if (value20) goto done3;
    if (!U32(value11 <= (U32(value5 < value6) ? value6 : value5))) goto done3;
    if (!U32(value11 >= (load<F64>(U32(U32(value5 > value6) ? value19 : value18), 0u)))) goto done3;
    if (!U32(value10 <= (U32(value8 > value9) ? value8 : value9))) goto done3;
    if (value10 >= (load<F64>(U32(U32(value8 < value9) ? arg2 : arg1), 0u))) goto done2;
done3:;
    if (value21) goto done4;
    if (!U32(value7 <= (U32(value5 < value6) ? value6 : value5))) goto done4;
    if (!U32(value7 >= (load<F64>(U32(U32(value5 > value6) ? value19 : value18), 0u)))) goto done4;
    if (!U32(value4 <= (U32(value8 > value9) ? value8 : value9))) goto done4;
    if (value4 >= (load<F64>(U32(U32(value8 < value9) ? arg2 : arg1), 0u))) goto done2;
done4:;
    arg1 = arg4 + 16u;
    arg2 = arg4 + 8u;
    arg4 = arg3 + 16u;
    arg3 = arg3 + 8u;
    if (value16) goto done5;
    if (!U32(value5 <= (U32(value7 > value11) ? value7 : value11))) goto done5;
    if (!U32(value5 >= (load<F64>(U32(U32(value7 < value11) ? arg2 : arg3), 0u)))) goto done5;
    if (!U32(value9 <= (U32(value4 > value10) ? value4 : value10))) goto done5;
    if (value9 >= (load<F64>(U32(U32(value4 < value10) ? arg1 : arg4), 0u))) goto done2;
done5:;
    if (value15) goto done6;
    if (!U32(value6 <= (U32(value7 > value11) ? value7 : value11))) goto done6;
    if (!U32(value6 >= (load<F64>(U32(U32(value7 < value11) ? arg2 : arg3), 0u)))) goto done6;
    if (!U32(value8 <= (U32(value4 > value10) ? value4 : value10))) goto done6;
    if (value8 >= (load<F64>(U32(U32(value4 < value10) ? arg1 : arg4), 0u))) goto done2;
done6:;
    value17 = 0u;
done2:;
    return value17;
}

// 原函式 2525
U32 recordreaders2525(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, word0, word1;
    if (!arg2) goto done2;
    value3 = arg3 * 1540483477u;
    value3 = (((value3 >> 24) ^ value3) * 1540483477u) ^ 1866966612u;
    value3 = ((value3 >> 13) ^ value3) * 1540483477u;
    value5 = (value3 >> 15) ^ value3;
    word0 = arg1;
    word1 = (arg2 - 1u) & value5;
    value4 = __builtin_popcountg(arg2);
    if (value4 <= 1u) goto done3;
    word1 = value5;
    if (arg2 > value5) goto done3;
    word1 = urem(value5, arg2);
done3:;
    value3 = word1;
    arg1 = load<U32>((word0 + (word1 << 2)), 0u);
    if (!arg1) goto done2;
    arg1 = load<U32>(arg1, 0);
    if (!arg1) goto done2;
    if (value4 <= 1u) {
        value4 = arg2 - 1u;
        do {
            arg2 = load<U32>(arg1, 4);
            word0 = arg2;
            if (word0 != value5) {
                if ((arg2 & value4) != value3) goto done2;
                goto done7;
            }
            if (load<U32>(arg1, 8) == arg3) goto done4;
        done7:;
            arg1 = load<U32>(arg1, 0);
        } while (arg1);
        goto done2;
    }
    do {
        value4 = load<U32>(arg1, 4);
        if (value4 != value5) {
            if (arg2 <= value4) {
                word0 = urem(value4, arg2);
                goto done12;
            }
            word0 = value4;
        done12:;
            if (word0 != value3) goto done2;
            goto done10;
        }
        if (load<U32>(arg1, 8) == arg3) goto done4;
    done10:;
        arg1 = load<U32>(arg1, 0);
    } while (arg1);
    goto done2;
done4:;
    arg2 = 0u;
    do {
        ++arg2;
        arg1 = load<U32>(arg1, 0);
        if (!arg1) goto done14;
    } while (load<U32>(arg1, 8) == arg3);
done14:;
    value6 = U32(arg2 != 0u);
done2:;
    return value6;
}

// 原函式 2584
U32 recordreaders2584(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    value3 = arg1 & 65535u;
    value4 = arg1 >> 16;
    arg1 = 1u;
    if (arg3 == 1u) {
        arg1 = value3 + U32(load<U8>(arg2, 0));
        arg1 = U32(arg1 > 65520u) ? (arg1 - 65521u) : arg1;
        arg2 = arg1 + value4;
        arg3 = arg2 << 16;
        return U32(U32(U32(arg2 > 65520u) ? (arg3 + 983040u) : arg3) | arg1);
    }
    if (arg2) {
        if (arg3 >= 16u) {
            if (arg3 > 5551u) {
                do {
                    value5 = 347u;
                    arg1 = arg2;
                    do {
                        value3 = value3 + U32(load<U8>(arg1, 0));
                        word0 = value3;
                        value3 = value3 + U32(load<U8>(arg1, 1));
                        word0 = (word0 + value4) + value3;
                        value3 = value3 + U32(load<U8>(arg1, 2));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 3));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 4));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 5));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 6));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 7));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 8));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 9));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 10));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 11));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 12));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 13));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 14));
                        word0 = word0 + value3;
                        value3 = value3 + U32(load<U8>(arg1, 15));
                        value4 = word0 + value3;
                        arg1 = arg1 + 16u;
                        --value5;
                    } while (value5);
                    value4 = urem(value4, 65521u);
                    value3 = urem(value3, 65521u);
                    arg2 = arg2 + 5552u;
                    arg3 = arg3 - 5552u;
                    word0 = arg3;
                } while (word0 > 5551u);
                if (!arg3) goto done5;
                if (arg3 <= 15u) goto done7;
            }
            do {
                arg1 = value3 + U32(load<U8>(arg2, 0));
                word0 = arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 1));
                word0 = (word0 + value4) + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 2));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 3));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 4));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 5));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 6));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 7));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 8));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 9));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 10));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 11));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 12));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 13));
                word0 = word0 + arg1;
                arg1 = arg1 + U32(load<U8>(arg2, 14));
                value3 = arg1 + U32(load<U8>(arg2, 15));
                value4 = (word0 + arg1) + value3;
                arg2 = arg2 + 16u;
                arg3 = arg3 - 16u;
                word0 = arg3;
            } while (word0 > 15u);
            if (!arg3) goto done6;
        done7:;
            value7 = arg3 - 1u;
            value6 = arg3 & 3u;
            if (value6) {
                arg3 = arg3 & 4294967292u;
                value5 = 0u;
                arg1 = arg2;
                do {
                    value3 = value3 + U32(load<U8>(arg1, 0));
                    value4 = value3 + value4;
                    ++arg1;
                    ++value5;
                    word0 = value5;
                } while (word0 != value6);
                arg2 = arg2 + value6;
            }
            if (value7 < 3u) goto done6;
            do {
                arg1 = value3 + U32(load<U8>(arg2, 0));
                value5 = arg1 + U32(load<U8>(arg2, 1));
                value6 = value5 + U32(load<U8>(arg2, 2));
                value3 = value6 + U32(load<U8>(arg2, 3));
                value4 = value3 + (value6 + (value5 + (arg1 + value4)));
                arg2 = arg2 + 4u;
                arg3 = arg3 - 4u;
            } while (arg3);
        done6:;
            value4 = urem(value4, 65521u);
            value3 = urem(value3, 65521u);
        done5:;
            return ((value4 << 16) | value3);
        }
        if (!arg3) goto done15;
        value7 = arg3 - 1u;
        value6 = arg3 & 3u;
        if (value6) {
            arg3 = arg3 & 4294967292u;
            arg1 = arg2;
            do {
                value3 = value3 + U32(load<U8>(arg1, 0));
                value4 = value3 + value4;
                ++arg1;
                ++value5;
                word0 = value5;
            } while (word0 != value6);
            arg2 = arg2 + value6;
        }
        if (value7 < 3u) goto done15;
        do {
            arg1 = value3 + U32(load<U8>(arg2, 0));
            value5 = arg1 + U32(load<U8>(arg2, 1));
            value6 = value5 + U32(load<U8>(arg2, 2));
            value3 = value6 + U32(load<U8>(arg2, 3));
            value4 = value3 + (value6 + (value5 + (arg1 + value4)));
            arg2 = arg2 + 4u;
            arg3 = arg3 - 4u;
        } while (arg3);
    done15:;
        word0 = urem(value4, 65521u) << 16;
        word0 = word0 | U32(U32(value3 > 65520u) ? (value3 - 65521u) : value3);
        goto done3;
    }
    word0 = 1u;
done3:;
    return word0;
}

// 原函式 2588
U32 recordreaders2588(U32 input) {
    input = load<U8>(input, 5);
    return U32(U32(input > 5u) ? 5u : U32(U32(input == 5u) ? 3u : 1u));
}

// 原函式 2610
U32 recordreaders2610(U32 arg1, U32 arg2) {
    return U32(U32(load<U8>(arg1, 5)) < 7u);
}

// 原函式 2611
U32 recordreaders2611(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg2, 64);
    return U32(!load<U8>(word0, 12));
}

// 原函式 2615
F32 recordreaders2615(U32 input) {
    U32 word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    return (F32(((load<F64>((word0 + (word3 ? 4422848u : 4422928u)), 0u)) * 1.2)));
}

// 原函式 2622
F32 recordreaders2622(U32 input) {
    U32 word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    return (F32(((load<F64>((word0 + (word3 ? 4422848u : 4422928u)), 0u)) * 10.0)));
}

// 原函式 2634
F32 recordreaders2634(U32 input) {
    U32 word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    return (F32(((load<F64>((word0 + (word3 ? 4422848u : 4422928u)), 0u)) * 5.4)));
}

// 原函式 2655
F32 recordreaders2655(U32 input) {
    U32 word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    return (F32(((load<F64>((word0 + (word3 ? 4422848u : 4422928u)), 0u)) * 5.0)));
}

// 原函式 2665
void recordreaders2665(U32 input) {
    input = load<U32>(5328372u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328360u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328348u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328336u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328324u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328312u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328300u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328288u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328276u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328264u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328252u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328240u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328228u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328216u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328204u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328192u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328180u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328168u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328156u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328144u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328132u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328120u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328108u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328096u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328084u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328072u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328060u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328048u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328036u, 0);
    if (input) {
        indirect419(input);
    }
    input = load<U32>(5328024u, 0);
    if (input) {
        indirect419(input);
    }
}

// 原函式 2670
U32 recordreaders2670(U32 input) {
    input = load<U8>(input, 5);
    return U32(U32(input > 6u) ? 3u : U32(U32(input == 6u) ? 2u : 1u));
}

// 原函式 2734
U32 recordreaders2734(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg2, 64);
    if (!load<U8>(word0, 12)) {
        return 1u;
    }
    word0 = load<U32>(arg2, 96);
    return U32(!(U32(load<U8>(word0, 12)) & 16u));
}

// 原函式 2781
U32 recordreaders2781(U32 input) {
    U32 word0;
    word0 = load<U32>((input - 25347u), 0u);
    return U32(load<U8>(word0, 6));
}

// 原函式 2798
U32 recordreaders2798(U32 input) {
    U32 word0, word1;
    word0 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(word0, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    input = load<U32>(word0, 0);
    if (load<U8>(input, 3)) {
        word0 = 0u;
        word1 = load<U32>(input, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    if (!load<U8>(6245084u, 0)) {
        return 1u;
    }
    word0 = U32(load<U8>(6245058u, 0)) != 0u;
done2:;
    return word0;
}

// 原函式 2807
void recordreaders2807(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6) {
    U32 word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, arg6))) {
        recordwriters1309(arg2, arg3, arg4, arg5);
    }
}

// 原函式 2812
void recordreaders2812(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, 0u))) {
        recordwriters1308(arg2, arg3, arg4);
        return;
    }
    value4 = load<U32>(arg1, 12);
    value5 = arg1 + 16u;
    word0 = load<U32>(value5, 0);
    indirect1649(word0, load<U32>(arg1, 20), arg2, arg3, arg4);
    arg1 = arg1 + 24u;
    word0 = arg1;
    value4 = value5 + (value4 << 3);
    if (word0 >= value4) goto done3;
    do {
        word0 = load<U32>(arg1, 0);
        indirect1649(word0, load<U32>(arg1, 4), arg2, arg3, arg4);
        if (load<U8>(arg2, 54)) goto done3;
        arg1 = arg1 + 8u;
        word0 = arg1;
    } while (word0 < value4);
done3:;
}

// 原函式 2813
void recordreaders2813(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word1;
    word1 = load<U32>(arg2, 8);
    if (!(!strings657(arg1, word1, 0u))) {
        recordwriters1308(arg2, arg3, arg4);
    }
}

// 原函式 2829
U32 recordreaders2829(U32 arg1, U32 arg2) {
    U32 word0;
    if (S32(arg2) >= 0) {
        word0 = load<U32>((((arg2 & 255u) << 2) + 4599168u), 0u);
        goto done2;
    }
    word0 = arg2;
done2:;
    return U32(S32((word0 << 24)) >> (24 & 31));
}

// 原函式 2831
U32 recordreaders2831(U32 arg1, U32 arg2) {
    U32 word0;
    if (S32(arg2) >= 0) {
        word0 = load<U32>((((arg2 & 255u) << 2) + 4600704u), 0u);
        goto done2;
    }
    word0 = arg2;
done2:;
    return U32(S32((word0 << 24)) >> (24 & 31));
}

// 原函式 2838
U32 recordreaders2838(U32 arg1, U32 arg2) {
    U32 word0;
    if (arg2 <= 127u) {
        word0 = load<U32>(((arg2 << 2) + 4599168u), 0u);
        goto done2;
    }
    word0 = arg2;
done2:;
    return word0;
}

// 原函式 2840
U32 recordreaders2840(U32 arg1, U32 arg2) {
    U32 word0;
    if (arg2 <= 127u) {
        word0 = load<U32>(((arg2 << 2) + 4600704u), 0u);
        goto done2;
    }
    word0 = arg2;
done2:;
    return word0;
}

// 原函式 2841
U32 recordreaders2841(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
repeat3:;
    if (!(arg3 == arg4)) {
        arg1 = load<U32>(arg3, 0);
        if (arg1 > 127u) goto done4;
        if (!((load<U32>(((arg1 << 2) + 4602256u), 0u)) & arg2)) goto done4;
        arg3 = arg3 + 4u;
        goto repeat3;
    done4:;
        arg4 = arg3;
    }
    return arg4;
}

// 原函式 2842
U32 recordreaders2842(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0;
repeat2:;
    if (arg3 != arg4) {
        arg1 = load<U32>(arg3, 0);
        if (arg1 > 127u) goto done3;
        if (!((load<U32>(((arg1 << 2) + 4602256u), 0u)) & arg2)) goto done3;
        word0 = arg3;
        goto done4;
    }
    word0 = arg4;
done4:;
    return word0;
done3:;
    arg3 = arg3 + 4u;
    goto repeat2;
    __builtin_unreachable();
}

// 原函式 2844
U32 recordreaders2844(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    arg1 = 0u;
    if (arg3 <= 127u) {
        word0 = ((load<U32>(((arg3 << 2) + 4602256u), 0u)) & arg2) != 0u;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 2847
U32 recordreaders2847(U32 input) {
    input = load<U32>(input, 8);
    if (!input) {
        return 1u;
    }
    return recordwriters1658(input);
}

// 原函式 2859
U32 recordreaders2859(U32 input) {
    return U32(load<S8>(input, 9));
}

// 原函式 2860
U32 recordreaders2860(U32 input) {
    return U32(load<S8>(input, 8));
}

// 原函式 2865
U32 recordreaders2865(U32 input) {
    return load<U32>(input, 12);
}

// 原函式 2866
U32 recordreaders2866(U32 input) {
    return load<U32>(input, 8);
}

// 原函式 2910
U32 recordreaders2910(U32 input) {
    U32 word0, word1;
    word0 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(word0, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    input = load<U32>(word0, 0);
    word0 = input;
    if (load<U8>(word0, 3)) {
        word0 = 0u;
        word1 = load<U32>(input, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    word0 = load<U32>(5983996u, 0);
    input = load<U8>(5984003u, 0);
    word0 = U32(U32(S32(S8(input)) < 0) ? word0 : input) != 0u;
done2:;
    return word0;
}

// 原函式 2970
U32 recordreaders2970(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    arg1 = 0u;
repeat2:;
    if (arg2 == arg3) {
        word0 = arg1;
        goto done3;
    }
    arg1 = load<U32>(arg2, 0) + (arg1 << 4);
    value3 = arg1 & 4026531840u;
    arg1 = ((value3 >> 24) | value3) ^ arg1;
    arg2 = arg2 + 4u;
    goto repeat2;
done3:;
    return word0;
}

// 原函式 2972
U32 recordreaders2972(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, word0;
repeat3:;
    if (arg4 != arg5) {
        arg1 = 4294967295u;
        if (arg2 == arg3) goto done2;
        value5 = load<U32>(arg2, 0);
        word0 = value5;
        value6 = load<U32>(arg4, 0);
        if (S32(word0) < S32(value6)) goto done2;
        if (S32(value5) > S32(value6)) {
            return 1u;
        }
        arg4 = arg4 + 4u;
        arg2 = arg2 + 4u;
        goto repeat3;
    }
    arg1 = U32(arg2 != arg3);
done2:;
    return arg1;
}

// 原函式 2973
U32 recordreaders2973(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    arg1 = 0u;
repeat2:;
    if (arg2 == arg3) {
        word0 = arg1;
        goto done3;
    }
    arg1 = U32(load<S8>(arg2, 0)) + (arg1 << 4);
    value3 = arg1 & 4026531840u;
    arg1 = ((value3 >> 24) | value3) ^ arg1;
    ++arg2;
    goto repeat2;
done3:;
    return word0;
}

// 原函式 2975
U32 recordreaders2975(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, word0;
    value5 = arg2 + (arg5 - arg4);
repeat3:;
    if (arg4 != arg5) {
        arg1 = 4294967295u;
        if (arg2 == arg3) goto done2;
        value6 = load<S8>(arg2, 0);
        word0 = value6;
        value7 = load<S8>(arg4, 0);
        if (S32(word0) < S32(value7)) goto done2;
        if (S32(value6) > S32(value7)) {
            return 1u;
        }
        ++arg4;
        ++arg2;
        goto repeat3;
    }
    arg1 = U32(arg3 != value5);
done2:;
    return arg1;
}

// 原函式 2978
void recordreaders2978(U32 input) {
    U32 word1;
    word1 = load<U32>(input, 0) - 12u;
    owners1326((input + load<U32>(word1, 0)));
}

// 原函式 2979
U32 recordreaders2979(U32 input) {
    U32 word0, word1;
    word1 = load<U32>(input, 0) - 12u;
    word0 = input + load<U32>(word1, 0);
    return recordwriters1119(word0);
}

// 原函式 2990
U32 recordreaders2990(U32 input) {
    U32 word0, word2;
    word0 = load<U32>(input, 0);
    word2 = (U32(load<U8>(input, 11)) & 128u) >> 7;
    return (word2 ? word0 : input);
}

// 原函式 2991
U32 recordreaders2991(U32 arg1, U32 arg2) {
    U32 value2 = 0, word0;
    arg1 = 0u;
    arg2 = load<U32>(arg2, 0);
    if (!load<U32>(arg2, 576)) goto done2;
    word0 = load<U32>(arg2, 584);
    arg2 = load<U32>(word0, 0);
    if (!arg2) goto done2;
    value2 = load<U32>(arg2, 12);
    if (value2) {
        word0 = load<U32>(value2, 64);
        if (load<U8>(word0, 12)) goto done2;
    }
    arg1 = U32(!load<U32>(arg2, 80));
done2:;
    return arg1;
}

// 原函式 2992
void recordreaders2992(U32 input) {
    U32 word1;
    word1 = load<U32>(input, 0) - 12u;
    owners1732((input + load<U32>(word1, 0)));
}

// 原函式 2993
U32 recordreaders2993(U32 input) {
    U32 word0, word1;
    word1 = load<U32>(input, 0) - 12u;
    word0 = input + load<U32>(word1, 0);
    return values1328(word0);
}

// 原函式 3010
U32 recordreaders3010(U32 input) {
    U32 word0, word1;
    word0 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(word0, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    input = load<U32>(word0, 0);
    if (load<U8>(input, 3)) {
        word0 = 0u;
        word1 = load<U32>(input, 1388);
        if ((U32(load<U8>(word1, 492)) & 1u)) goto done2;
    }
    if (!load<U8>(6245084u, 0)) {
        return 1u;
    }
    word0 = U32(load<U8>(6245060u, 0)) != 0u;
done2:;
    return word0;
}

// 原函式 3018
U32 recordreaders3018(U32 arg1, U32 arg2) {
    U32 word0, word1;
    if (load<U32>(arg2, 0) != 512u) goto done3;
    if (U32(load<U8>(arg2, 12)) != 3u) goto done3;
    word0 = 0u;
    word1 = load<U32>(arg2, 8);
    if (!(word1 == load<U32>(arg1, 8))) {
    done3:;
        word0 = 1u;
    }
    return word0;
}

// 原函式 3020
U32 recordreaders3020(U32 arg1, U32 arg2) {
    U32 word0, word1;
    if (load<U32>(arg2, 0) != 512u) goto done3;
    if (U32(load<U8>(arg2, 12)) != 4u) goto done3;
    word0 = 0u;
    word1 = load<U32>(arg2, 8);
    if (!(word1 == load<U32>(arg1, 8))) {
    done3:;
        word0 = 1u;
    }
    return word0;
}

// 原函式 3021
U32 recordreaders3021(U32 arg1, U32 arg2) {
    U32 word0, word1;
    if (load<U32>(arg2, 0) != 512u) goto done3;
    if (((U32(load<U8>(arg2, 12)) - 5u) & 255u) > 1u) goto done3;
    word0 = 0u;
    word1 = load<U32>(arg2, 8);
    if (!(word1 == load<U32>(arg1, 8))) {
    done3:;
        word0 = 1u;
    }
    return word0;
}

// 原函式 3034
U32 recordreaders3034(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word3;
    word0 = load<U32>(arg3, 4);
    word3 = load<U32>(arg2, 0);
    strings646(word0, (word3 ? 2u : 1u), 0u, 0u);
    return 0u;
}

// 原函式 3039
U32 recordreaders3039(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    arg3 = load<U32>(arg2, 36);
    if (arg3 > 222u) goto done2;
    value3 = load<U32>(((arg3 << 2) + 4575856u), 0u);
    if (!arg3) {
        value4 = arg2 + 44u;
        value6 = recordreaders1127(value4, 370816u, 9u);
        if (!recordreaders1127(value4, 370739u, 10u)) goto done4;
        value3 = value6 ? value3 : 271u;
    }
    if (!value3) goto done2;
    goto done3;
done4:;
    value3 = 270u;
done3:;
    switch ((load<U32>(arg2, 8) - 2u)) {
        case 0: goto done8;
        case 1: goto done7;
        default: goto done6;
    }
done8:;
    value3 = U32(U32((value3 & 4294967292u) == 224u) ? (value3 + 4u) : value3);
    goto done6;
done7:;
    switch ((value3 - 30u)) {
        case 0: goto done19;
        case 1: goto done18;
        case 2: goto done17;
        case 3: goto done16;
        case 4: goto done15;
        case 5: goto done14;
        case 6: goto done13;
        case 7: goto done12;
        case 8: goto done11;
        case 9: goto done20;
        case 10: goto done10;
        case 11: goto done6;
        case 12: goto done6;
        case 13: goto done6;
        case 14: goto done6;
        case 15: goto done6;
        case 16: goto done6;
        case 17: goto done6;
        case 18: goto done6;
        case 19: goto done6;
        case 20: goto done6;
        case 21: goto done6;
        case 22: goto done6;
        case 23: goto done6;
        case 24: goto done6;
        case 25: goto done6;
        case 26: goto done6;
        case 27: goto done6;
        case 28: goto done6;
        case 29: goto done6;
        case 30: goto done6;
        case 31: goto done6;
        case 32: goto done6;
        case 33: goto done6;
        case 34: goto done6;
        case 35: goto done6;
        case 36: goto done6;
        case 37: goto done6;
        case 38: goto done6;
        case 39: goto done6;
        case 40: goto done6;
        case 41: goto done6;
        case 42: goto done6;
        case 43: goto done20;
        case 44: goto done13;
        case 45: goto done11;
        case 46: goto done9;
        case 47: goto done19;
        case 48: goto done17;
        case 49: goto done14;
        case 50: goto done16;
        case 51: goto done18;
        case 52: goto done12;
        default: goto done6;
    }
done20:;
    value3 = 98u;
    goto done6;
done19:;
    value3 = 89u;
    goto done6;
done18:;
    value3 = 90u;
    goto done6;
done17:;
    value3 = 91u;
    goto done6;
done16:;
    value3 = 92u;
    goto done6;
done15:;
    value3 = 93u;
    goto done6;
done14:;
    value3 = 94u;
    goto done6;
done13:;
    value3 = 95u;
    goto done6;
done12:;
    value3 = 96u;
    goto done6;
done11:;
    value3 = 97u;
    goto done6;
done10:;
    value3 = 88u;
    goto done6;
done9:;
    value3 = 99u;
done6:;
    value5 = U32(strings1134(1u, U32(arg1 == 2u), value3));
    arg3 = load<U32>(arg2, 36);
done2:;
    value4 = arg3 - 8u;
    if (value4 >= 33u) {
        value3 = 1u;
        if ((arg3 - 112u) < 24u) goto done21;
        goto done22;
    }
    value3 = 1u;
    if (((U32((8053063683ull >> (U64(value4) & 63)))) & 1u)) goto done21;
    if ((arg3 - 112u) <= 23u) goto done21;
done22:;
    value3 = U32(load<U32>(arg2, 12) != 0u);
done21:;
    if (arg1 != 2u) goto done25;
    arg3 = 0u;
    arg1 = load<U32>(6563516u, 0);
    if (arg1) {
        if ((((U32(load<U8>(arg1, 0)) & 8u) >> 3) | value3)) goto done25;
        goto done24;
    }
    if (!value3) goto done24;
done25:;
    arg3 = value5;
done24:;
    return arg3;
}

// 原函式 3042
U32 recordreaders3042(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    if (arg1 == 12u) {
        arg2 = 0u;
        do {
            if (U32(load<U8>((arg2 + 6565158u), 0u)) == 1u) {
                word0 = strings1134(1u, 0u, arg2);
            }
            ++arg2;
            word0 = arg2;
        } while (word0 != 512u);
    }
    arg2 = 0u;
    word0 = load<U32>(arg3, 4);
    strings646(word0, U32(U32(arg1 == 13u) ? 12u : 13u), 0u, 0u);
    arg1 = load<U32>(6563512u, 0);
    if (arg1) {
        if ((U32(load<U8>(arg1, 0)) & 1u)) goto done5;
    }
    arg2 = 1u;
done5:;
    return arg2;
}

// 原函式 3056
U32 recordreaders3056(U32 arg1, U32 arg2, U32 arg3) {
    U32 word1;
    if (!arg2) {
        return indirect1336(arg1, 0u, arg3);
    }
    word1 = load<U32>(arg2, 164);
    word1 = load<U32>(word1, 0);
    return indirect1336(arg1, word1, arg3);
}

// 原函式 3060
U32 recordreaders3060(U32 input) {
    input = load<U32>(input, 1076);
    if (!input) {
        sdlerror(399542u, 0u);
        return 0u;
    }
    return load<U32>(input, 16);
}

// 原函式 3167
U32 recordreaders3167(U32 input) {
    U32 word0;
    input = load<U32>((input - 25347u), 0u);
    if (!load<U32>(input, 1096)) {
        return 0u;
    }
    word0 = load<U32>((input + 1104u), 0u);
    return U32(load<U32>(word0, 0) != 0u);
}

// 原函式 3236
U32 recordreaders3236(U32 input) {
    return load<U32>(input, 0);
}

// 原函式 3237
U32 recordreaders3237(U32 input) {
    U32 word0;
    word0 = load<U16>(input, 0);
    return (word0 | (U32(load<U8>(input, 2)) << 16));
}

// 原函式 3238
U32 recordreaders3238(U32 input) {
    return U32(load<U16>(input, 0));
}

// 原函式 3240
U32 recordreaders3240(U32 input) {
    return U32(load<U8>(input, 0));
}

// 原函式 3256
U64 recordreaders3256(U32 arg1, U64 arg2, U32 arg3) {
    U32 value3 = 0, word0;
    U64 wide0;
    if (arg3 >= 3u) {
        sdlerror(427159u, 0u);
        goto done3;
    }
    value3 = load<U32>(arg1, 28);
    if (S32(load<U32>(value3, 76)) < 0) {
        word0 = indirect1755(value3, arg2, arg3);
        goto done5;
    }
    word0 = indirect1755(value3, arg2, arg3);
done5:;
    if (!word0) {
        arg1 = load<U32>(arg1, 28);
        if (S32(load<U32>(arg1, 76)) < 0) {
            wide0 = indirect1754(arg1);
            goto done8;
        }
        wide0 = indirect1754(arg1);
    done8:;
        arg2 = wide0;
        if (S64(wide0) >= S64(0ull)) goto done2;
        sdlerror(370927u, 0u);
        goto done3;
    }
    sdlerror(384904u, 0u);
done3:;
    arg2 = 18446744073709551615ull;
done2:;
    return arg2;
}

// 原函式 3258
U32 recordreaders3258(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 word0, word3;
    word3 = load<U32>(arg1, 28);
    arg2 = writerecords(arg2, arg3, arg4, word3);
    if (arg2) goto done2;
    arg1 = load<U32>(arg1, 28);
    if (S32(load<U32>(arg1, 76)) < 0) {
        word0 = load<U32>(arg1, 0);
        goto done3;
    }
    word0 = load<U32>(arg1, 0);
done3:;
    if (!((word0 >> 5) & 1u)) goto done2;
    sdlerror(384876u, 0u);
done2:;
    return arg2;
}

// 原函式 3273
void recordreaders3273(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 96);
    strings931(load<U32>(word0, 4));
}

// 原函式 3275
U32 recordreaders3275(U32 input) {
    U32 word0;
    word0 = load<U32>(input, 96);
    return load<U32>(word0, 8);
}

// 原函式 3304
U32 recordreaders3304(U32 input) {
    U32 word0;
    word0 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(word0, 1388) + 25352u;
    return mapusers2472(word0);
}

// 原函式 3305
U32 recordreaders3305(U32 arg1, U32 arg2) {
    F32 real0;
    real0 = load<F32>(arg2, 8);
    return U32(real0 < load<F32>(arg1, 8));
}

// 原函式 3306
U32 recordreaders3306(U32 arg1, U32 arg2) {
    F32 real0;
    real0 = load<F32>(arg1, 8);
    return U32(real0 < load<F32>(arg2, 8));
}

// 原函式 3307
U32 recordreaders3307(U32 arg1, U32 arg2) {
    F32 real0;
    real0 = load<F32>(arg2, 12);
    return U32(real0 < load<F32>(arg1, 12));
}

// 原函式 3308
U32 recordreaders3308(U32 arg1, U32 arg2) {
    F32 real0;
    real0 = load<F32>(arg1, 12);
    return U32(real0 < load<F32>(arg2, 12));
}

// 原函式 3311
U32 recordreaders3311(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, decimal0;
    value5 = F64(load<F32>(arg1, 0));
    value4 = F64(arg2);
    value6 = F64(arg3);
    value4 = ((F64(load<F32>(arg1, 8)) * value4) - (value6 * value4)) + value6;
    decimal0 = (value5 - (value4 + value4)) + F64(load<F32>(arg1, 16));
    value4 = value4 - value5;
    return (recordwriters573(decimal0, (value4 + value4), (value5 - value6), arg4));
}

// 原函式 3312
U32 recordreaders3312(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, decimal0;
    value5 = F64(load<F32>(arg1, 4));
    value4 = F64(arg2);
    value6 = F64(arg3);
    value4 = ((F64(load<F32>(arg1, 12)) * value4) - (value6 * value4)) + value6;
    decimal0 = (value5 - (value4 + value4)) + F64(load<F32>(arg1, 20));
    value4 = value4 - value5;
    return (recordwriters573(decimal0, (value4 + value4), (value5 - value6), arg4));
}

// 原函式 3313
U32 recordreaders3313(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, decimal0;
    value5 = F64(load<F32>(arg1, 0));
    value4 = F64(load<F32>(arg1, 8));
    decimal0 = (value5 - (value4 + value4)) + F64(load<F32>(arg1, 16));
    value4 = value4 - value5;
    return (recordwriters573(decimal0, (value4 + value4), (value5 - F64(arg3)), arg4));
}

// 原函式 3315
U32 recordreaders3315(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, decimal0;
    value5 = F64(load<F32>(arg1, 4));
    value4 = F64(load<F32>(arg1, 12));
    decimal0 = (value5 - (value4 + value4)) + F64(load<F32>(arg1, 20));
    value4 = value4 - value5;
    return (recordwriters573(decimal0, (value4 + value4), (value5 - F64(arg3)), arg4));
}

// 原函式 3340
U32 recordreaders3340(U32 input) {
    F64 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F64 value7 = 0, value8 = 0, decimal0, decimal1;
    U32 value9 = 0;
    value1 = load<F64>(input, 8);
    value5 = load<F64>(input, 56);
    value3 = value1 - value5;
    value7 = load<F64>(input, 24);
    decimal0 = value3 * (value1 - value7);
    value2 = load<F64>(input, 16);
    value8 = load<F64>(input, 32);
    decimal1 = value2 - value8;
    value6 = load<F64>((input + 64u), 0u);
    value4 = value2 - value6;
    if (!U32((decimal0 + (decimal1 * value4)) > 0.0)) goto done2;
    decimal1 = value1;
    value1 = load<F64>(input, 40);
    decimal0 = value3 * (decimal1 - value1);
    decimal1 = value2;
    value2 = load<F64>(input, 48);
    if (!U32((decimal0 + ((decimal1 - value2) * value4)) > 0.0)) goto done2;
    if (!U32(((value3 * (value7 - value5)) + (value4 * (value8 - value6))) > 0.0)) goto done2;
    value9 = U32(((value3 * (value1 - value5)) + (value4 * (value2 - value6))) > 0.0);
done2:;
    return value9;
}

// 原函式 3342
U32 recordreaders3342(U32 input) {
    U32 value1 = 0;
    F64 value2 = 0, value3 = 0, decimal0, decimal1, decimal2, decimal3;
    value2 = load<F64>(input, 8);
    decimal0 = value2;
    value3 = load<F64>(input, 16);
    decimal1 = value3;
    decimal2 = load<F64>(input, 24);
    decimal3 = load<F64>(input, 32);
    if (!values529(decimal0, decimal1, decimal2, decimal3)) goto done2;
    decimal2 = load<F64>(input, 40);
    decimal3 = load<F64>(input, 48);
    if (!values529(value2, value3, decimal2, decimal3)) goto done2;
    decimal2 = load<F64>(input, 56);
    decimal3 = load<F64>((input + 64u), 0u);
    value1 = values529(value2, value3, decimal2, decimal3);
done2:;
    return value1;
}

// 原函式 3370
U32 recordreaders3370(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(value1, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    value2 = load<U32>(word0, 0);
    if (load<U8>(value2, 3)) {
        input = 0u;
        word0 = load<U32>(value2, 1388);
        if ((U32(load<U8>(word0, 492)) & 1u)) goto done2;
    }
    input = 0u;
    if (!load<U32>(value1, 1096)) goto done2;
    word0 = load<U32>((value1 + 1104u), 0u);
    if (!load<U32>(word0, 0)) goto done2;
    if (!load<U8>(6245084u, 0)) {
        return 1u;
    }
    input = U32(U32(load<U8>(6245078u, 0)) != 0u);
done2:;
    return input;
}

// 原函式 3379
void recordreaders3379(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F32 value5 = 0, value6 = 0, value7 = 0, real1, real2;
    U32 word0;
    U64 wide1, wide2;
    value5 = load<F32>(arg3, 4);
    value7 = load<F32>(arg3, 0);
    value6 = value7 + load<F32>(arg2, 4);
    wide1 = (U64(U32(__builtin_bit_cast(U32, (value5 + value6))))) << (32ull & 63);
    value5 = load<F32>(arg2, 0) - value5;
    wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, (value7 + value5)))));
    wide2 = U64(U32(__builtin_bit_cast(U32, value5)));
    wide2 = wide2 | (U64(U32(__builtin_bit_cast(U32, value6))) << (32ull & 63));
    word0 = browserhooks642(arg1, wide1, wide2, 0.7071067690849304f);
    real1 = value5 - load<F32>(arg3, 0);
    wide1 = U64(U32(__builtin_bit_cast(U32, real1)));
    real2 = value6 - load<F32>(arg3, 4);
    wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, real2))) << (32ull & 63));
    wide2 = load<U64>(arg4, 0);
    word0 = browserhooks642(word0, wide1, wide2, 0.7071067690849304f);
}

// 原函式 3394
U32 recordreaders3394(U32 input) {
    input = input - 9u;
    return (input - load<U32>(input, 0));
}

// 原函式 3468
U32 recordreaders3468(U32 input) {
    input = load<U32>(input, 1816);
    if (!input) {
        return 0u;
    }
    return U32(load<U32>(input, 104) == 2u);
}

// 原函式 3491
void recordreaders3491(U32 input) {
    if (load<U8>(5481600u, 0)) {
        owners1938();
    }
}

// 原函式 3513
F32 recordreaders3513(U32 arg1, U32 arg2) {
    return load<F32>(arg2, 0);
}

// 原函式 3514
F32 recordreaders3514(U32 arg1, U32 arg2) {
    U32 word2;
    F32 real0;
    real0 = load<F32>(arg2, 40);
    word2 = load<U8>(arg2, 44);
    return (word2 ? real0 : 90.0f);
}

// 原函式 3518
U32 recordreaders3518(U32 arg1, U32 arg2) {
    return load<U32>(arg2, 8);
}

// 原函式 3520
U32 recordreaders3520(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0;
    word0 = load<U8>(arg2, 0);
    return U32(word0 == U32(load<U8>(arg3, 0)));
}

// 原函式 3715
U32 recordreaders3715(U32 input) {
    U32 word0;
    input = load<U32>((input - 25347u), 0u);
    if (!load<U32>(input, 1028)) {
        return 1u;
    }
    word0 = load<U32>((input + 1036u), 0u);
    return U32(!load<U32>(word0, 0));
}

// 原函式 3754
void recordreaders3754(U32 arg1, U32 arg2) {
    arg1 = load<U32>(arg2, 0);
    applytransform(arg1);
    fillrect(load<U32>(arg1, 228), -0.75f, -0.75f, 1.5f, 1.5f);
}

// 原函式 3777
U32 recordreaders3777(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    value1 = load<U32>((input - 25347u), 0u);
    word0 = load<U32>(value1, 1388);
    word0 = load<U32>(word0, 0);
    word0 = load<U32>(word0, 1388);
    value2 = load<U32>(word0, 0);
    if (load<U8>(value2, 3)) {
        input = 0u;
        word0 = load<U32>(value2, 1388);
        if ((U32(load<U8>(word0, 492)) & 1u)) goto done2;
    }
    input = 0u;
    if (!load<U32>(value1, 1028)) goto done2;
    word0 = load<U32>((value1 + 1036u), 0u);
    if (!load<U32>(word0, 0)) goto done2;
    if (!load<U8>(6245084u, 0)) {
        return 1u;
    }
    input = U32(U32(load<U8>(6245080u, 0)) != 0u);
done2:;
    return input;
}

// 原函式 3972
U32 recordreaders3972(U32 input) {
    U32 word0;
    if (!load<U8>(clientmem::worldactive, 0)) goto done3;
    word0 = load<U32>(5441732u, 0);
    input = load<U32>(word0, 0);
    if (!load<U32>(input, 576)) goto done3;
    word0 = load<U32>(input, 584);
    input = load<U32>(word0, 0);
    if (!input) goto done3;
    word0 = 1u;
    if (!(load<U32>(input, 12))) {
    done3:;
        word0 = 0u;
    }
    return word0;
}

// 原函式 3975
void recordreaders3975(U32 input) {
    if (load<U8>(clientmem::worldactive, 0)) {
        components2416((load<U32>(5441732u, 0) + 26840u), 0.0f, 1u);
    }
}

// 原函式 4015
U32 recordreaders4015(U32 input) {
    return U32(load<U8>(input, 1801));
}

// 原函式 5115
void recordreaders5115(U32 input) {
    indirect1513(load<U32>(input, 4));
}

// 原函式 5118
void recordreaders5118(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = load<U32>(arg1, 4);
    word1 = load<U32>(arg2, 0);
    indirect2277(word0, word1, load<U32>(arg3, 0));
}

// 原函式 5133
U32 recordreaders5133(U32 input) {
    U32 value1 = 0, value2 = 0, word0;
    if (load<U32>(input, 104) == 2u) {
        value1 = load<U32>(input, 140);
        if (!value1) {
            return 1u;
        }
        input = load<U32>(input, 148);
        value1 = input + (value1 << 2);
        do {
            word0 = load<U32>(input, 0);
            value2 = load<U32>(word0, 104);
            if (!(value2 != 2u)) goto branch5;
            input = input + 4u;
            word0 = input;
        } while (word0 != value1);
    branch5:;
        word0 = value2 != 2u;
        goto done2;
    }
    word0 = 0u;
done2:;
    return word0;
}

// 原函式 5163
U32 recordreaders5163(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    value2 = 1u;
    if (U32(load<U8>(arg2, 0)) == 1u) {
        if (!load<U8>(arg2, 1)) goto done2;
    }
    word0 = arg1;
    arg1 = load<U16>(arg2, 0);
    if (!recordwriters1057(word0, arg1)) goto done2;
    arg2 = arg1 & 255u;
    value3 = arg2 - 94u;
    if (((1u << (value3 & 31)) & 16794625u) ? U32(value3 <= 24u) : 0u) goto done2;
    switch ((arg2 - 1u)) {
        case 0: goto done2;
        case 1: goto done4;
        case 2: goto done4;
        case 3: goto done2;
        default: goto done4;
    }
done4:;
    value2 = U32(arg1 > 2047u);
done2:;
    return value2;
}

// 原函式 5167
U32 recordreaders5167(U32 arg1, U32 arg2) {
    U32 frame = 0, word0, word1, word2;
    frame = clientmem::pushframe(16);
    word2 = load<U8>(arg2, 0);
    recordwriters1064((frame + 8u), (arg1 + 24u), word2, U32(load<U8>(arg2, 1)));
    word0 = load<U32>(frame, 8);
    word1 = load<U32>(arg1, 24);
    if (word0 == (word1 + load<U32>(arg1, 36))) {
        word0 = 0u;
        goto done2;
    }
    word0 = load<U32>(frame, 12);
    word0 = load<U32>(word0, 4);
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 5237
U32 recordreaders5237(U32 arg1, U32 arg2) {
    U32 word0, word1;
    if (load<U8>(arg1, 27)) {
        word0 = 0u;
        goto done2;
    }
    word0 = load<U8>(arg1, 24);
    word0 = word0 == U32(load<U8>(arg2, 0));
    word1 = load<U8>(arg1, 25);
    word0 = word0 & U32(word1 == U32(load<U8>(arg2, 1)));
done2:;
    return word0;
}

// 原函式 5243
U32 recordreaders5243(U32 input) {
    return U32(load<U8>(input, 632));
}

// 原函式 5268
U32 recordreaders5268(U32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(16);
    if (!load<U8>(arg1, 80)) goto done2;
    word0 = load<U8>(arg2, 1);
    if (word0 != U32(load<U8>(arg1, 65))) goto done2;
    value2 = U32(load<U8>(arg1, 64));
    recordwriters761((frame + 8u));
    if (load<U32>(frame, 12) <= value2) goto done2;
    recordwriters761((frame + 8u));
    value4 = load<U32>(frame, 8);
    if (!value4) goto done2;
    value2 = value4 + (value2 * 88u);
    value4 = load<U8>(value2, 0);
    if (!value4) goto done2;
    value2 = value2 + 4u;
    value4 = value2 + (value4 << 3);
    arg2 = U32(load<U8>(arg2, 0));
    do {
        if (arg2 == U32(load<U8>(value2, 0))) {
            word0 = load<U32>(arg1, 68);
            value5 = word0 * load<U32>(value2, 4);
            goto done2;
        }
        value2 = value2 + 8u;
        word0 = value2;
    } while (word0 != value4);
done2:;
    clientmem::popframe(frame, 16);
    return value5;
}

// 原函式 5288
void recordreaders5288(U32 input) {
    owners1524(load<U32>(4655480u, 0));
}

// 原函式 5349
U32 recordreaders5349(U32 arg1, U32 arg2) {
    return U32(load<U8>(arg2, 1));
}

// 原函式 5396
void recordreaders5396(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U32 value6 = 0, word0;
    arg1 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    value4 = load<F64>(arg2, 24);
    value5 = load<F64>(arg2, 16);
    value2 = load<F64>(arg2, 8);
    value3 = load<F64>(arg2, 0);
    word0 = load<U32>(arg1, 0);
    if (load<U8>(word0, 0)) {
        value4 = value4 + 16.0;
        value5 = value5 + 16.0;
        value3 = value3 + -16.0;
        value2 = value2 + -16.0;
    }
    arg1 = load<U32>(value6, 0);
    applytransform(arg1);
    fillrect(load<U32>(arg1, 228), F32(value3), F32(value2), (F32((value5 - value3))), (F32((value4 - value2))));
}

// 原函式 5410
U32 recordreaders5410(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = load<U16>(arg2, 0);
    word0 = word0 != U32(load<U16>(arg3, 0));
    word1 = load<U32>(arg2, 4);
    word0 = word0 | U32(word1 != load<U32>(arg3, 4));
    word1 = load<U32>(arg2, 16);
    return U32(word0 | U32(word1 != load<U32>(arg3, 16)));
}

// 原函式 5411
U32 recordreaders5411(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = load<U16>(arg2, 0);
    word0 = word0 == U32(load<U16>(arg3, 0));
    word1 = load<U32>(arg2, 4);
    word0 = word0 & U32(word1 == load<U32>(arg3, 4));
    word1 = load<U32>(arg2, 16);
    return U32(word0 & U32(word1 == load<U32>(arg3, 16)));
}

// 原函式 5569
U32 recordreaders5569(U32 input) {
    return U32(load<U8>(input, 2096));
}

// 原函式 6339
void recordreaders6339(U32 input) {
    if (load<U8>(5650632u, 0)) {
        owners991(5650520u);
    }
}

// 原函式 7046
U32 recordreaders7046(U32 arg1, U32 arg2) {
    U32 word1, word2, word3;
    word2 = load<U32>(arg1, 28);
    word3 = load<U8>(arg1, 25);
    word3 = word3 != U32(load<U8>(arg2, 1));
    word1 = word3 ? 0u : word2;
    word2 = load<U8>(arg1, 24);
    word2 = word2 != U32(load<U8>(arg2, 0));
    return (word2 ? 0u : word1);
}

// 原函式 7055
void recordreaders7055(U32 input) {
    if (clientstate::discoveryactive::get()) {
        indirect1284();
    }
}

// 原函式 7062
void recordreaders7062(U32 arg1, U32 arg2) {
    recordwriters986(load<U32>(arg2, 0), 0u);
}

// 原函式 7186
U32 recordreaders7186(U32 input) {
    U32 value1 = 0;
    input = load<U8>(input, 5);
    if (!input) {
        return 1u;
    }
    value1 = 2u;
    return U32(U32(input >= 3u) ? U32(U32(input < 5u) ? 3u : 5u) : 2u);
}

// 原函式 7192
F32 recordreaders7192(U32 input) {
    F32 real0;
    real0 = 3.6e+06f;
    input = load<U8>(input, 5);
    if (input > 7u) goto done2;
    real0 = 6e+05f;
    input = U32(input < 8u) ? input : 8u;
    if (input == 7u) goto done2;
    real0 = U32(input == 6u) ? 120000.0f : 60000.0f;
done2:;
    return real0;
}

// 原函式 7193
F32 recordreaders7193(U32 input) {
    F64 value1 = 0, decimal0;
    U32 value2 = 0, word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    decimal0 = (load<F64>((word0 + (word3 ? 4422848u : 4422768u)), 0u)) * 7.5;
    value2 = load<S8>(input, 8);
    value1 = (value2 & 64u) ? 1.15 : 1.0;
    value1 = U32(S32(value2) < 0) ? (value1 * 1.15) : value1;
    value2 = load<U8>(input, 9);
    value1 = (value2 & 1u) ? (value1 * 1.15) : value1;
    value1 = (value2 & 2u) ? (value1 * 1.15) : value1;
    value1 = (value2 & 4u) ? (value1 * 1.15) : value1;
    word3 = S32(load<S8>(input, 10)) < 0;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 11)) & 1u;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 14)) & 1u;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 19)) & 64u;
    return (F32((decimal0 * (word3 ? (value1 * 1.3224999999999998) : value1))));
}

// 原函式 7205
U32 recordreaders7205(U32 input) {
    U32 value1 = 0;
    input = load<U16>(input, 4);
    value1 = input >> 8;
    return U32(U32(input < 256u) ? 1u : U32(U32(value1 < 3u) ? value1 : 3u));
}

// 原函式 7208
U32 recordreaders7208(U32 input) {
    input = load<U8>(input, 5);
    return U32(U32(input > 5u) ? 3u : U32(U32(input == 5u) ? 2u : 1u));
}

// 原函式 7268
F32 recordreaders7268(U32 input) {
    F64 value1 = 0, decimal0;
    U32 value2 = 0, word0, word3;
    word0 = U32(load<U8>(input, 5)) << 3;
    word3 = load<U8>(input, 28);
    decimal0 = (load<F64>((word0 + (word3 ? 4422848u : 4422768u)), 0u)) * 3.75;
    value2 = load<S8>(input, 8);
    value1 = (value2 & 64u) ? 1.15 : 1.0;
    value1 = U32(S32(value2) < 0) ? (value1 * 1.15) : value1;
    value2 = load<U8>(input, 9);
    value1 = (value2 & 1u) ? (value1 * 1.15) : value1;
    value1 = (value2 & 2u) ? (value1 * 1.15) : value1;
    value1 = (value2 & 4u) ? (value1 * 1.15) : value1;
    word3 = S32(load<S8>(input, 10)) < 0;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 11)) & 1u;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 14)) & 1u;
    value1 = word3 ? (value1 * 1.15) : value1;
    word3 = U32(load<U8>(input, 19)) & 64u;
    return (F32(((decimal0 * (word3 ? (value1 * 1.3224999999999998) : value1)) / 3.0)));
}

// 原函式 7386
F32 recordreaders7386(U32 input) {
    U32 word2;
    word2 = ((U32(load<U8>(input, 4)) - 19u) & 255u) < 2u;
    return (word2 ? 85.0f : 60.0f);
}

// 原函式 7451
void recordreaders7451(U32 arg1, U32 arg2, U32 arg3) {
    arg3 = load<U8>(arg2, 4);
    if (!U32(U32(arg3 != 49u) & U32(arg3 != 24u))) {
        localization1092(arg1, arg2);
        return;
    }
    localization598(arg1, arg2, arg2);
}

// 原函式 7455
void recordreaders7455(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg1, 0);
    owners2527(load<U32>(word0, 4), arg2);
}

// 原函式 7457
void recordreaders7457(U32 arg1, U32 arg2) {
    U32 word0;
    word0 = load<U32>(arg1, 0);
    owners2527((load<U32>(word0, 0) + 100u), arg2);
}

// 原函式 7490
F32 recordreaders7490(U32 input) {
    U32 word2;
    word2 = ((U32(load<U8>(input, 4)) - 59u) & 255u) < 2u;
    return (word2 ? 30.0f : 10.0f);
}

// 原函式 7491
U32 recordreaders7491() {
    U32 value0 = 0, word0;
    U32 worldactive2;
    U32 worldbase2;
    worldactive2 = load<U8>(clientmem::worldactive, 0);
    worldbase2 = worldactive2 ? clientmem::worldbase : 0u;
    if (load<U8>(worldbase2, 11)) {
        word0 = load<U32>(worldbase2, 1396);
        if ((U32(load<U8>(word0, 492)) & 1u)) goto done2;
    }
    value0 = 1u;
done2:;
    return value0;
}

// 原函式 7492
F32 recordreaders7492(U32 input) {
    U32 word2;
    word2 = ((U32(load<U8>(input, 4)) - 59u) & 255u) < 2u;
    return (word2 ? 50.0f : 25.0f);
}

// 原函式 7532
F32 recordreaders7532(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 71u;
    return (word2 ? 2.0f : 0.0f);
}

// 原函式 7540
F32 recordreaders7540(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 72u;
    return (word2 ? 2.0f : 0.0f);
}

// 原函式 7541
U32 recordreaders7541(U32 input) {
    return U32(U32(load<U8>(input, 4)) == 72u);
}

// 原函式 7542
F32 recordreaders7542(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 72u;
    return (word2 ? 30.0f : 15.0f);
}

// 原函式 7543
F32 recordreaders7543(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 58u;
    return (word2 ? 150.0f : 60.0f);
}

// 原函式 7572
F32 recordreaders7572(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 74u;
    return (word2 ? 2.0f : 0.0f);
}

// 原函式 7573
F32 recordreaders7573(U32 input) {
    U32 word2;
    word2 = U32(load<U8>(input, 4)) == 74u;
    return (word2 ? 15.0f : 25.0f);
}

// 原函式 7654
F32 recordreaders7654(U32 input) {
    U32 value1 = 0;
    F32 real0;
    input = load<U16>(input, 4);
    value1 = input & 255u;
    if (value1 == 55u) {
        return 150.0f;
    }
    if (value1 != 78u) {
        real0 = 7e+01f;
        if (((input - 77u) & 255u) < 2u) goto done3;
        return (U32((input & 255u) == 67u) ? 50.0f : 100.0f);
    }
    real0 = 1e+02f;
done3:;
    return real0;
}

// 原函式 7667
F32 recordreaders7667(U32 input) {
    F32 value1 = 0;
    value1 = 17.5f;
    switch ((U32(load<U8>(input, 4)) - 6u)) {
        case 0: goto done3;
        case 1: goto done3;
        case 2: goto done5;
        case 3: goto done4;
        case 4: goto done4;
        case 5: goto done4;
        case 6: goto done4;
        case 7: goto done4;
        case 8: goto done4;
        case 9: goto done4;
        case 10: goto done4;
        case 11: goto done4;
        case 12: goto done4;
        case 13: goto done4;
        case 14: goto done4;
        case 15: goto done4;
        case 16: goto done4;
        case 17: goto done3;
        case 18: goto done4;
        case 19: goto done4;
        case 20: goto done4;
        case 21: goto done4;
        case 22: goto done4;
        case 23: goto done4;
        case 24: goto done4;
        case 25: goto done4;
        case 26: goto done4;
        case 27: goto done4;
        case 28: goto done4;
        case 29: goto done4;
        case 30: goto done4;
        case 31: goto done2;
        case 32: goto done3;
        case 33: goto done5;
        case 34: goto done4;
        case 35: goto done4;
        case 36: goto done4;
        case 37: goto done4;
        case 38: goto done4;
        case 39: goto done2;
        case 40: goto done3;
        case 41: goto done3;
        case 42: goto done5;
        case 43: goto done4;
        case 44: goto done4;
        case 45: goto done4;
        case 46: goto done4;
        case 47: goto done4;
        case 48: goto done4;
        case 49: goto done4;
        case 50: goto done4;
        case 51: goto done4;
        case 52: goto done4;
        case 53: goto done4;
        case 54: goto done4;
        case 55: goto done4;
        case 56: goto done4;
        case 57: goto done4;
        case 58: goto done4;
        case 59: goto done4;
        case 60: goto done4;
        case 61: goto done4;
        case 62: goto done4;
        case 63: goto done4;
        case 64: goto done4;
        case 65: goto done4;
        case 66: goto done4;
        case 67: goto done4;
        case 68: goto done4;
        case 69: goto done4;
        case 70: goto done4;
        case 71: goto done4;
        case 72: goto done4;
        case 73: goto done4;
        case 74: goto done4;
        case 75: goto done4;
        case 76: goto done3;
        default: goto done2;
    }
done5:;
    return 40.0f;
done4:;
    __builtin_trap();
done3:;
    value1 = 20.0f;
done2:;
    return value1;
}

// 原函式 7673
F32 recordreaders7673(U32 input) {
    F32 value1 = 0;
    value1 = 10.0f;
    input = U32(load<U8>(input, 4)) - 23u;
    if (input > 16u) goto done2;
    if (!((1u << (input & 31)) & 114689u)) goto done2;
    value1 = 20.0f;
done2:;
    return value1;
}

// 原函式 7674
F32 recordreaders7674(U32 input) {
    F32 value1 = 0;
    value1 = 25.0f;
    switch ((U32(load<U8>(input, 4)) - 6u)) {
        case 0: goto done3;
        case 1: goto done6;
        case 2: goto done5;
        case 3: goto done4;
        case 4: goto done4;
        case 5: goto done4;
        case 6: goto done4;
        case 7: goto done4;
        case 8: goto done4;
        case 9: goto done4;
        case 10: goto done4;
        case 11: goto done4;
        case 12: goto done4;
        case 13: goto done4;
        case 14: goto done4;
        case 15: goto done4;
        case 16: goto done4;
        case 17: goto done6;
        case 18: goto done4;
        case 19: goto done4;
        case 20: goto done4;
        case 21: goto done4;
        case 22: goto done4;
        case 23: goto done4;
        case 24: goto done4;
        case 25: goto done4;
        case 26: goto done4;
        case 27: goto done4;
        case 28: goto done4;
        case 29: goto done4;
        case 30: goto done4;
        case 31: goto done2;
        case 32: goto done3;
        case 33: goto done5;
        case 34: goto done4;
        case 35: goto done4;
        case 36: goto done4;
        case 37: goto done4;
        case 38: goto done4;
        case 39: goto done2;
        case 40: goto done3;
        case 41: goto done6;
        case 42: goto done4;
        case 43: goto done4;
        case 44: goto done4;
        case 45: goto done4;
        case 46: goto done4;
        case 47: goto done4;
        case 48: goto done4;
        case 49: goto done4;
        case 50: goto done4;
        case 51: goto done4;
        case 52: goto done4;
        case 53: goto done4;
        case 54: goto done4;
        case 55: goto done4;
        case 56: goto done4;
        case 57: goto done4;
        case 58: goto done4;
        case 59: goto done4;
        case 60: goto done4;
        case 61: goto done4;
        case 62: goto done4;
        case 63: goto done4;
        case 64: goto done4;
        case 65: goto done4;
        case 66: goto done4;
        case 67: goto done4;
        case 68: goto done4;
        case 69: goto done4;
        case 70: goto done4;
        case 71: goto done4;
        case 72: goto done4;
        case 73: goto done4;
        case 74: goto done4;
        case 75: goto done4;
        case 76: goto done6;
        default: goto done2;
    }
done6:;
    return 100.0f;
done5:;
    return 250.0f;
done4:;
    __builtin_trap();
done3:;
    value1 = 60.0f;
done2:;
    return value1;
}

// 原函式 7705
void recordreaders7705(U32 arg1, U32 arg2, U32 arg3) {
    U32 word0, word1;
    word0 = load<U32>(arg3, 0);
    word0 = load<U32>(word0, 0);
    word1 = load<U32>(arg3, 4);
    recordwriters2538(word0, load<U32>(word1, 0), 673650979u, arg1);
}

// 原函式 7741
void recordreaders7741(U32 input) {
    applytransform(input);
    fillrect(load<U32>(input, 228), -0.5f, -0.5f, 1.0f, 1.0f);
}

// 原函式 7744
void recordreaders7744(U32 arg1, U32 arg2, U32 arg3, F32 arg4) {
    recordwriters2550(load<U32>(arg2, 80), arg3);
}

// 原函式 7806
U32 recordreaders7806(U32 input) {
    return U32(U32(load<U8>(input, 104)) < 10u);
}

// 原函式 7831
void recordreaders7831(U32 input) {
    if (load<U8>(5471396u, 0)) {
        indirect2450();
    }
}

// 原函式 7865
F32 recordreaders7865(U32 input) {
    U32 word0;
    word0 = (U32(load<U8>(input, 5)) << 2) + 4533952u;
    return load<F32>(word0, 0);
}

// 原函式 7889
F32 recordreaders7889(U32 input) {
    input = 8u - U32(load<U8>(input, 5));
    return (F32(((values799(1.0, U32(U32(input > 8u) ? 0u : input))) * 1000.0)));
}

// 原函式 7914
F32 recordreaders7914(U32 input) {
    input = load<U8>(input, 5);
    return (F32(((F64(U32(U32(9u - U32(U32(input < 8u) ? input : 8u)) & 255u))) * 1000.0)));
}

// 原函式 7925
F32 recordreaders7925(U32 input) {
    input = load<U8>(input, 5);
    const F64 minimum = __builtin_wasm_min_f64((F64(((F32(U32(U32(input < 8u) ? input : 8u))) * 0.125f))), 1.0);
    return (F32((((1.0 - minimum) * 15000.0) + (minimum * 2000.0))));
}

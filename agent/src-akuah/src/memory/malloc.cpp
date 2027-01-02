#include "functions.hpp"

// 原函式 369
U32 allocblock(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, frame = 0, word0;
    U32 word1, word2, word3;
    frame = clientmem::pushframe(16);
    if (input <= 244u) {
        value7 = load<U32>(6579120u, 0);
        value6 = U32(input < 11u) ? 16u : ((input + 11u) & 4294967288u);
        input = value6 >> 3;
        value1 = value7 >> (input & 31);
        word0 = value1;
        if (word0 & 3u) {
            value2 = ((value1 ^ 4294967295u) & 1u) + input;
            value1 = value2 << 3;
            input = value1 + 6579160u;
            word0 = input;
            value1 = load<U32>((value1 + 6579168u), 0u);
            value3 = load<U32>(value1, 8);
            word1 = value3;
            if (word0 == word1) {
                store<U32>(6579120u, 0, (value7 & U32(__builtin_rotateleft32(4294967294u, value2))));
                goto done14;
            }
            store<U32>(value3, 12, input);
            store<U32>(input, 8, value3);
        done14:;
            input = value1 + 8u;
            value2 = value2 << 3;
            store<U32>(value1, 4, (value2 | 3u));
            value1 = value1 + value2;
            store<U32>(value1, 4, (load<U32>(value1, 4) | 1u));
            goto done2;
        }
        value8 = load<U32>(6579128u, 0);
        if (value6 <= value8) goto done11;
        if (value1) {
            value2 = 2u << (input & 31);
            input = (value2 | (0u - value2)) & (value1 << (input & 31));
            input = (input & (0u - input)) - 1u;
            word0 = input;
            input = (input >> 12) & 16u;
            value1 = word0 >> (input & 31);
            value2 = (value1 >> 5) & 8u;
            word0 = value2 | input;
            input = value1 >> (value2 & 31);
            value1 = (input >> 2) & 4u;
            word0 = word0 | value1;
            input = input >> (value1 & 31);
            value1 = (input >> 1) & 2u;
            word0 = word0 | value1;
            input = input >> (value1 & 31);
            value1 = (input >> 1) & 1u;
            value1 = (word0 | value1) + (input >> (value1 & 31));
            input = value1 << 3;
            value2 = input + 6579160u;
            word0 = value2;
            input = load<U32>((input + 6579168u), 0u);
            value3 = load<U32>(input, 8);
            word1 = value3;
            if (word0 == word1) {
                value7 = value7 & U32(__builtin_rotateleft32(4294967294u, value1));
                store<U32>(6579120u, 0, value7);
                goto done17;
            }
            store<U32>(value3, 12, value2);
            store<U32>(value2, 8, value3);
        done17:;
            store<U32>(input, 4, (value6 | 3u));
            value5 = input + value6;
            value1 = value1 << 3;
            value3 = value1 - value6;
            store<U32>(value5, 4, (value3 | 1u));
            store<U32>((input + value1), 0u, value3);
            if (value8) {
                value1 = (value8 & 4294967288u) + 6579160u;
                value2 = load<U32>(6579140u, 0);
                value4 = 1u << ((value8 >> 3) & 31);
                word1 = value4;
                if (!(value7 & word1)) {
                    store<U32>(6579120u, 0, (value4 | value7));
                    word0 = value1;
                    goto done20;
                }
                word0 = load<U32>(value1, 8);
            done20:;
                value4 = word0;
                store<U32>(value1, 8, value2);
                store<U32>(value4, 12, value2);
                store<U32>(value2, 12, value1);
                store<U32>(value2, 8, value4);
            }
            input = input + 8u;
            store<U32>(6579140u, 0, value5);
            store<U32>(6579128u, 0, value3);
            goto done2;
        }
        value10 = load<U32>(6579124u, 0);
        word0 = value10;
        if (!word0) goto done11;
        input = (value10 & (0u - value10)) - 1u;
        word0 = input;
        input = (input >> 12) & 16u;
        value1 = word0 >> (input & 31);
        value2 = (value1 >> 5) & 8u;
        word0 = value2 | input;
        input = value1 >> (value2 & 31);
        value1 = (input >> 2) & 4u;
        word0 = word0 | value1;
        input = input >> (value1 & 31);
        value1 = (input >> 1) & 2u;
        word0 = word0 | value1;
        input = input >> (value1 & 31);
        value1 = (input >> 1) & 1u;
        value1 = load<U32>(((((word0 | value1) + (input >> (value1 & 31))) << 2) + 6579424u), 0u);
        value3 = (load<U32>(value1, 4) & 4294967288u) - value6;
        value2 = value1;
    repeat22:;
        input = load<U32>(value2, 16);
        word0 = input;
        if (!word0) {
            input = load<U32>(value2, 20);
            word0 = input;
            if (!word0) goto done23;
        }
        value2 = (load<U32>(input, 4) & 4294967288u) - value6;
        word0 = value2;
        value2 = value2 < value3;
        value3 = value2 ? word0 : value3;
        value1 = value2 ? input : value1;
        value2 = input;
        goto repeat22;
    done23:;
        value9 = load<U32>(value1, 24);
        value4 = load<U32>(value1, 12);
        word1 = value4;
        if (value1 != word1) {
            input = load<U32>(value1, 8);
            word0 = input < load<U32>(6579136u, 0);
            store<U32>(input, 12, value4);
            store<U32>(value4, 8, input);
            goto done3;
        }
        value2 = value1 + 20u;
        input = load<U32>(value2, 0);
        word0 = input;
        if (!word0) {
            input = load<U32>(value1, 16);
            word0 = input;
            if (!word0) goto done10;
            value2 = value1 + 16u;
        }
    repeat27:;
        value5 = value2;
        value4 = input;
        value2 = value4 + 20u;
        input = load<U32>(value2, 0);
        if (input) goto repeat27;
        value2 = value4 + 16u;
        input = load<U32>(value4, 16);
        if (input) goto repeat27;
        store<U32>(value5, 0, 0u);
        goto done3;
    }
    value6 = 4294967295u;
    if (input > 4294967231u) goto done11;
    input = input + 11u;
    value6 = input & 4294967288u;
    value7 = load<U32>(6579124u, 0);
    word0 = value7;
    if (!word0) goto done11;
    value3 = 0u - value6;
    word0 = 0u;
    if (value6 < 256u) goto done31;
    word0 = 31u;
    if (value6 > 16777215u) goto done31;
    input = input >> 8;
    word1 = input;
    input = ((input + 1048320u) >> 16) & 8u;
    value1 = word1 << (input & 31);
    value2 = ((value1 + 520192u) >> 16) & 4u;
    word1 = value2 | input;
    input = value1 << (value2 & 31);
    value1 = ((input + 245760u) >> 16) & 2u;
    input = ((word1 | value1) ^ 14u) + ((input << (value1 & 31)) >> 15);
    word0 = ((value6 >> ((input + 7u) & 31)) & 1u) | (input << 1);
done31:;
    value8 = word0;
    value2 = load<U32>(((word0 << 2) + 6579424u), 0u);
    word0 = value2;
    if (!word0) {
        input = 0u;
        goto done30;
    }
    input = 0u;
    value1 = U32(value6 << (U32(U32(value8 == 31u) ? 0u : (25u - (value8 >> 1))) & 31));
    do {
        value5 = (load<U32>(value2, 4) & 4294967288u) - value6;
        word0 = value5;
        if (word0 >= value3) goto done34;
        value4 = value2;
        value3 = value5;
        if (value3) goto done34;
        value3 = 0u;
        input = value2;
        goto done29;
    done34:;
        value5 = load<U32>(value2, 20);
        value2 = load<U32>((value2 + ((value1 >> 29) & 4u)), 16u);
        input = U32(value5 ? U32(U32(value5 == value2) ? input : value5) : input);
        value1 = value1 << 1;
    } while (value2);
done30:;
    if (!(input | value4)) {
        value4 = 0u;
        input = 2u << (value8 & 31);
        input = (input | (0u - input)) & value7;
        word0 = input;
        if (!word0) goto done11;
        input = (input & (0u - input)) - 1u;
        word0 = input;
        input = (input >> 12) & 16u;
        value1 = word0 >> (input & 31);
        value2 = (value1 >> 5) & 8u;
        word0 = value2 | input;
        input = value1 >> (value2 & 31);
        value1 = (input >> 2) & 4u;
        word0 = word0 | value1;
        input = input >> (value1 & 31);
        value1 = (input >> 1) & 2u;
        word0 = word0 | value1;
        input = input >> (value1 & 31);
        value1 = (input >> 1) & 1u;
        input = load<U32>(((((word0 | value1) + (input >> (value1 & 31))) << 2) + 6579424u), 0u);
    }
    if (input) {
    done29:;
        do {
            value2 = (load<U32>(input, 4) & 4294967288u) - value6;
            value1 = U32(value2 < value3);
            value3 = value1 ? value2 : value3;
            value4 = value1 ? input : value4;
            value1 = load<U32>(input, 16);
            if (value1) {
                word0 = value1;
                goto done37;
            }
            word0 = load<U32>(input, 20);
        done37:;
            input = word0;
        } while (word0);
    }
    if (!value4) goto done11;
    if (value3 >= (load<U32>(6579128u, 0) - value6)) goto done11;
    value8 = load<U32>(value4, 24);
    value1 = load<U32>(value4, 12);
    word1 = value1;
    if (value4 != word1) {
        input = load<U32>(value4, 8);
        word0 = input < load<U32>(6579136u, 0);
        store<U32>(input, 12, value1);
        store<U32>(value1, 8, input);
        goto done4;
    }
    value2 = value4 + 20u;
    input = load<U32>(value2, 0);
    word0 = input;
    if (!word0) {
        input = load<U32>(value4, 16);
        word0 = input;
        if (!word0) goto done9;
        value2 = value4 + 16u;
    }
repeat40:;
    value5 = value2;
    value1 = input;
    value2 = value1 + 20u;
    input = load<U32>(value2, 0);
    if (input) goto repeat40;
    value2 = value1 + 16u;
    input = load<U32>(value1, 16);
    if (input) goto repeat40;
    store<U32>(value5, 0, 0u);
    goto done4;
done11:;
    value1 = load<U32>(6579128u, 0);
    word1 = value1;
    if (value6 <= word1) {
        input = load<U32>(6579140u, 0);
        value2 = value1 - value6;
        word0 = value2;
        if (word0 >= 16u) {
            store<U32>(6579128u, 0, value2);
            value3 = input + value6;
            store<U32>(6579140u, 0, value3);
            store<U32>(value3, 4, (value2 | 1u));
            store<U32>((input + value1), 0u, value2);
            store<U32>(input, 4, (value6 | 3u));
            goto done42;
        }
        store<U32>(6579140u, 0, 0u);
        store<U32>(6579128u, 0, 0u);
        store<U32>(input, 4, (value1 | 3u));
        value1 = input + value1;
        store<U32>(value1, 4, (load<U32>(value1, 4) | 1u));
    done42:;
        input = input + 8u;
        goto done2;
    }
    value1 = load<U32>(6579132u, 0);
    word1 = value1;
    if (value6 < word1) {
        value1 = value1 - value6;
        store<U32>(6579132u, 0, value1);
        input = load<U32>(6579144u, 0);
        value2 = input + value6;
        store<U32>(6579144u, 0, value2);
        store<U32>(value2, 4, (value1 | 1u));
        store<U32>(input, 4, (value6 | 3u));
        input = input + 8u;
        goto done2;
    }
    input = 0u;
    value5 = value6 + 47u;
    word0 = value5;
    if (load<U32>(6579592u, 0)) {
        word1 = load<U32>(6579600u, 0);
        goto done45;
    }
    store<U64>(6579604u, 0, 18446744073709551615ull);
    store<U64>(6579596u, 0, 17592186048512ull);
    store<U32>(6579592u, 0, (((frame + 12u) & 4294967280u) ^ 1431655768u));
    store<U32>(6579612u, 0, 0u);
    store<U32>(6579564u, 0, 0u);
    word1 = 4096u;
done45:;
    value2 = word1;
    value7 = word0 + word1;
    value8 = 0u - value2;
    value2 = value7 & value8;
    word0 = value2;
    if (word0 <= value6) goto done2;
    value3 = load<U32>(6579560u, 0);
    if (value3) {
        value4 = load<U32>(6579552u, 0);
        value9 = value4 + value2;
        word0 = value9;
        if (word0 <= value4) goto done2;
        if (value3 < value9) goto done2;
    }
    if (!((U32(load<U8>(6579564u, 0)) & 4u))) {
        value4 = load<U32>(6579144u, 0);
        if (value4) {
            value3 = 6579568u;
            do {
                value9 = load<U32>(value3, 0);
                if (value4 >= value9) {
                    if ((value9 + load<U32>(value3, 4)) > value4) goto done49;
                }
                value3 = load<U32>(value3, 8);
            } while (value3);
        }
        value1 = browserhooks964(0u);
        word0 = value1;
        if (word0 == 4294967295u) goto done7;
        value4 = value2;
        value3 = load<U32>(6579596u, 0);
        value7 = value3 - 1u;
        word0 = value7;
        if (word0 & value1) {
            value4 = (value2 - value1) + ((value1 + value7) & (0u - value3));
        }
        if (value4 <= value6) goto done7;
        if (value4 > 2147483646u) goto done7;
        value3 = load<U32>(6579560u, 0);
        if (value3) {
            value7 = load<U32>(6579552u, 0);
            value8 = value7 + value4;
            word0 = value8;
            if (word0 <= value7) goto done7;
            if (value3 < value8) goto done7;
        }
        value3 = browserhooks964(value4);
        word0 = value3;
        if (!(word0 != value1)) {
            goto done5;
        done49:;
            value4 = (value7 - value1) & value8;
            word0 = value4;
            if (word0 > 2147483646u) goto done7;
            value1 = browserhooks964(value4);
            word0 = value1;
            word1 = load<U32>(value3, 0);
            if (word0 == (word1 + load<U32>(value3, 4))) goto done8;
            value3 = value1;
        }
        if (value3 == 4294967295u) goto done55;
        if ((value6 + 48u) <= value4) goto done55;
        value1 = load<U32>(6579600u, 0);
        value1 = (value1 + (value5 - value4)) & (0u - value1);
        word0 = value1;
        if (word0 > 2147483646u) {
            value1 = value3;
            goto done5;
        }
        if (browserhooks964(value1) != 4294967295u) {
            value4 = value1 + value4;
            value1 = value3;
            goto done5;
        }
        word0 = browserhooks964((0u - value4));
        goto done7;
    done55:;
        value1 = value3;
        word0 = value1;
        if (word0 != 4294967295u) goto done5;
        goto done7;
    done10:;
        value4 = 0u;
        goto done3;
    done9:;
        value1 = 0u;
        goto done4;
    done8:;
        if (value1 != 4294967295u) goto done5;
    done7:;
        store<U32>(6579564u, 0, (load<U32>(6579564u, 0) | 4u));
    }
    if (value2 > 2147483646u) goto done2;
    value1 = load<U32>(4612508u, 0);
    input = (value2 + 3u) & 4294967292u;
    value3 = value1 + input;
    if (!input) goto done59;
    if (value1 < value3) goto done59;
    value3 = value1;
    value1 = 4294967295u;
    goto done58;
done59:;
    if (value3 <= (U32(__builtin_wasm_memory_size(0)) << 16)) goto done60;
    if (browsercall11(value3)) goto done60;
    value3 = load<U32>(4612508u, 0);
    value1 = 4294967295u;
    goto done58;
done60:;
    store<U32>(4612508u, 0, value3);
done58:;
    if (value3 <= (U32(__builtin_wasm_memory_size(0)) << 16)) goto done61;
    if (browsercall11(value3)) goto done61;
    input = 0u;
    goto done2;
done61:;
    input = 0u;
    store<U32>(4612508u, 0, value3);
    if (value1 == 4294967295u) goto done2;
    if (value3 == 4294967295u) goto done2;
    if (value1 >= value3) goto done2;
    value4 = value3 - value1;
    word0 = value4;
    if (word0 <= (value6 + 40u)) goto done2;
done5:;
    input = load<U32>(6579552u, 0) + value4;
    store<U32>(6579552u, 0, input);
    if (load<U32>(6579556u, 0) < input) {
        store<U32>(6579556u, 0, input);
    }
    value3 = load<U32>(6579144u, 0);
    if (value3) {
        input = 6579568u;
        do {
            value2 = load<U32>(input, 0);
            word1 = value2;
            value5 = load<U32>(input, 4);
            word2 = value5;
            if (value1 == (word1 + word2)) goto done65;
            input = load<U32>(input, 8);
        } while (input);
        goto done64;
    }
    input = load<U32>(6579136u, 0);
    word0 = input;
    if (!U32(U32(input <= value1) ? word0 : 0u)) {
        store<U32>(6579136u, 0, value1);
    }
    input = 0u;
    store<U32>(6579572u, 0, value4);
    store<U32>(6579568u, 0, value1);
    store<U32>(6579152u, 0, 4294967295u);
    store<U32>(6579156u, 0, load<U32>(6579592u, 0));
    store<U32>(6579580u, 0, 0u);
    do {
        value2 = input << 3;
        value3 = value2 + 6579160u;
        store<U32>((value2 + 6579168u), 0u, value3);
        store<U32>((value2 + 6579172u), 0u, value3);
        ++input;
        word0 = input;
    } while (word0 != 32u);
    input = value4 - 40u;
    value2 = ((value1 + 8u) & 7u) ? ((4294967288u - value1) & 7u) : 0u;
    value3 = input - value2;
    store<U32>(6579132u, 0, value3);
    value2 = value1 + value2;
    store<U32>(6579144u, 0, value2);
    store<U32>(value2, 4, (value3 | 1u));
    store<U32>((input + value1), 4u, 40u);
    store<U32>(6579148u, 0, load<U32>(6579608u, 0));
    goto done63;
done65:;
    if ((U32(load<U8>(input, 12)) & 8u)) goto done64;
    if (value2 > value3) goto done64;
    if (value1 <= value3) goto done64;
    store<U32>(input, 4, (value4 + value5));
    input = ((value3 + 8u) & 7u) ? ((4294967288u - value3) & 7u) : 0u;
    value1 = value3 + input;
    store<U32>(6579144u, 0, value1);
    value2 = load<U32>(6579132u, 0) + value4;
    input = value2 - input;
    store<U32>(6579132u, 0, input);
    store<U32>(value1, 4, (input | 1u));
    store<U32>((value2 + value3), 4u, 40u);
    store<U32>(6579148u, 0, load<U32>(6579608u, 0));
    goto done63;
done64:;
    if (load<U32>(6579136u, 0) > value1) {
        store<U32>(6579136u, 0, value1);
    }
    value5 = value1 + value4;
    value2 = 6579568u;
    do {
        if (!(value5 != load<U32>(value2, 0))) goto branch73;
        input = 6579568u;
        value2 = load<U32>(value2, 8);
    } while (value2);
    goto done71;
branch73:;
    input = 6579568u;
    if ((U32(load<U8>(value2, 12)) & 8u)) goto done71;
    store<U32>(value2, 0, value1);
    store<U32>(value2, 4, (load<U32>(value2, 4) + value4));
    value8 = value1 + (((value1 + 8u) & 7u) ? ((4294967288u - value1) & 7u) : 0u);
    store<U32>(value8, 4, (value6 | 3u));
    value4 = value5 + (((value5 + 8u) & 7u) ? ((4294967288u - value5) & 7u) : 0u);
    value5 = value6 + value8;
    input = value4 - value5;
    if (value3 == value4) {
        store<U32>(6579144u, 0, value5);
        input = load<U32>(6579132u, 0) + input;
        store<U32>(6579132u, 0, input);
        store<U32>(value5, 4, (input | 1u));
        goto done74;
    }
    if (load<U32>(6579140u, 0) == value4) {
        store<U32>(6579140u, 0, value5);
        input = load<U32>(6579128u, 0) + input;
        store<U32>(6579128u, 0, input);
        store<U32>(value5, 4, (input | 1u));
        store<U32>((input + value5), 0u, input);
        goto done74;
    }
    value3 = load<U32>(value4, 4);
    word0 = value3;
    if ((word0 & 3u) == 1u) {
        value9 = value3 & 4294967288u;
        if (value3 <= 255u) {
            value1 = load<U32>(value4, 8);
            value3 = value3 >> 3;
            word0 = value1 == ((value3 << 3) + 6579160u);
            value2 = load<U32>(value4, 12);
            word1 = value2;
            if (value1 == word1) {
                word1 = load<U32>(6579120u, 0);
                store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value3))));
                goto done78;
            }
            store<U32>(value1, 12, value2);
            store<U32>(value2, 8, value1);
            goto done78;
        }
        value7 = load<U32>(value4, 24);
        value1 = load<U32>(value4, 12);
        word1 = value1;
        if (value4 != word1) {
            value2 = load<U32>(value4, 8);
            store<U32>(value2, 12, value1);
            store<U32>(value1, 8, value2);
            goto done81;
        }
        value3 = value4 + 20u;
        value2 = load<U32>(value3, 0);
        if (value2) goto done83;
        value3 = value4 + 16u;
        value2 = load<U32>(value3, 0);
        if (value2) goto done83;
        value1 = 0u;
        goto done81;
    done83:;
    repeat84:;
        value6 = value3;
        value1 = value2;
        value3 = value1 + 20u;
        value2 = load<U32>(value3, 0);
        if (value2) goto repeat84;
        value3 = value1 + 16u;
        value2 = load<U32>(value1, 16);
        if (value2) goto repeat84;
        store<U32>(value6, 0, 0u);
    done81:;
        if (!value7) goto done78;
        value2 = load<U32>(value4, 28);
        value3 = (value2 << 2) + 6579424u;
        word0 = value3;
        if (load<U32>(word0, 0) == value4) {
            store<U32>(value3, 0, value1);
            if (value1) goto done85;
            word1 = load<U32>(6579124u, 0);
            store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value2))));
            goto done78;
        }
        word3 = load<U32>(value7, 16) == value4;
        store<U32>((value7 + (word3 ? 16u : 20u)), 0u, value1);
        if (!value1) goto done78;
    done85:;
        store<U32>(value1, 24, value7);
        value2 = load<U32>(value4, 16);
        if (value2) {
            store<U32>(value1, 16, value2);
            store<U32>(value2, 24, value1);
        }
        value2 = load<U32>(value4, 20);
        word0 = value2;
        if (!word0) goto done78;
        store<U32>(value1, 20, value2);
        store<U32>(value2, 24, value1);
    done78:;
        value4 = value4 + value9;
        value3 = load<U32>(value4, 4);
        input = input + value9;
    }
    store<U32>(value4, 4, (value3 & 4294967294u));
    store<U32>(value5, 4, (input | 1u));
    store<U32>((input + value5), 0u, input);
    if (input <= 255u) {
        value1 = (input & 4294967288u) + 6579160u;
        value2 = load<U32>(6579120u, 0);
        word0 = value2;
        input = 1u << ((input >> 3) & 31);
        word1 = input;
        if (!(word0 & word1)) {
            store<U32>(6579120u, 0, (input | value2));
            word0 = value1;
            goto done89;
        }
        word0 = load<U32>(value1, 8);
    done89:;
        input = word0;
        store<U32>(value1, 8, value5);
        store<U32>(input, 12, value5);
        store<U32>(value5, 12, value1);
        store<U32>(value5, 8, input);
        goto done74;
    }
    value3 = 31u;
    if (input <= 16777215u) {
        value1 = input >> 8;
        word1 = value1;
        value1 = ((value1 + 1048320u) >> 16) & 8u;
        value2 = word1 << (value1 & 31);
        value3 = ((value2 + 520192u) >> 16) & 4u;
        word1 = value3 | value1;
        value1 = value2 << (value3 & 31);
        value2 = ((value1 + 245760u) >> 16) & 2u;
        value1 = ((word1 | value2) ^ 14u) + ((value1 << (value2 & 31)) >> 15);
        value3 = ((input >> ((value1 + 7u) & 31)) & 1u) | (value1 << 1);
    }
    store<U32>(value5, 28, value3);
    store<U64>(value5, 16, 0ull);
    value1 = (value3 << 2) + 6579424u;
    value2 = load<U32>(6579124u, 0);
    word0 = value2;
    value4 = 1u << (value3 & 31);
    word1 = value4;
    if (!(word0 & word1)) {
        store<U32>(6579124u, 0, (value2 | value4));
        store<U32>(value1, 0, value5);
        store<U32>(value5, 24, value1);
        goto done93;
    }
    value3 = U32(input << (U32(U32(value3 == 31u) ? 0u : (25u - (value3 >> 1))) & 31));
    value1 = load<U32>(value1, 0);
    do {
        value2 = value1;
        word0 = value2;
        if ((load<U32>(word0, 4) & 4294967288u) == input) goto done92;
        value1 = value3 >> 29;
        value3 = value3 << 1;
        value4 = value2 + (value1 & 4u);
        value1 = load<U32>(value4, 16);
    } while (value1);
    store<U32>(value4, 16, value5);
    store<U32>(value5, 24, value2);
done93:;
    store<U32>(value5, 12, value5);
    store<U32>(value5, 8, value5);
    goto done74;
done92:;
    input = load<U32>(value2, 8);
    store<U32>(input, 12, value5);
    store<U32>(value2, 8, value5);
    store<U32>(value5, 24, 0u);
    store<U32>(value5, 12, value2);
    store<U32>(value5, 8, input);
done74:;
    input = value8 + 8u;
    goto done2;
done71:;
repeat96:;
    value2 = load<U32>(input, 0);
    word1 = value2;
    if (value3 >= word1) {
        value5 = value2 + load<U32>(input, 4);
        word0 = value5;
        if (word0 > value3) goto done97;
    }
    input = load<U32>(input, 8);
    goto repeat96;
done97:;
    input = value4 - 40u;
    value2 = ((value1 + 8u) & 7u) ? ((4294967288u - value1) & 7u) : 0u;
    value7 = input - value2;
    store<U32>(6579132u, 0, value7);
    value2 = value1 + value2;
    store<U32>(6579144u, 0, value2);
    store<U32>(value2, 4, (value7 | 1u));
    store<U32>((input + value1), 4u, 40u);
    store<U32>(6579148u, 0, load<U32>(6579608u, 0));
    input = (value5 + (((value5 - 39u) & 7u) ? ((39u - value5) & 7u) : 0u)) - 47u;
    value2 = U32(input < (value3 + 16u)) ? value3 : input;
    store<U32>(value2, 4, 27u);
    store<U64>(value2, 16, load<U64>(6579576u, 0));
    store<U64>(value2, 8, load<U64>(6579568u, 0));
    store<U32>(6579576u, 0, (value2 + 8u));
    store<U32>(6579572u, 0, value4);
    store<U32>(6579568u, 0, value1);
    store<U32>(6579580u, 0, 0u);
    input = value2 + 24u;
    do {
        store<U32>(input, 4, 7u);
        value1 = input + 8u;
        input = input + 4u;
    } while (value1 < value5);
    if (value2 == value3) goto done63;
    store<U32>(value2, 4, (load<U32>(value2, 4) & 4294967294u));
    value5 = value2 - value3;
    store<U32>(value3, 4, (value5 | 1u));
    store<U32>(value2, 0, value5);
    if (value5 <= 255u) {
        input = (value5 & 4294967288u) + 6579160u;
        value1 = load<U32>(6579120u, 0);
        word0 = value1;
        value2 = 1u << ((value5 >> 3) & 31);
        word1 = value2;
        if (!(word0 & word1)) {
            store<U32>(6579120u, 0, (value1 | value2));
            word0 = input;
            goto done101;
        }
        word0 = load<U32>(input, 8);
    done101:;
        value1 = word0;
        store<U32>(input, 8, value3);
        store<U32>(value1, 12, value3);
        store<U32>(value3, 12, input);
        store<U32>(value3, 8, value1);
        goto done63;
    }
    input = 31u;
    if (value5 <= 16777215u) {
        input = value5 >> 8;
        word1 = input;
        input = ((input + 1048320u) >> 16) & 8u;
        value1 = word1 << (input & 31);
        value2 = ((value1 + 520192u) >> 16) & 4u;
        word1 = value2 | input;
        input = value1 << (value2 & 31);
        value1 = ((input + 245760u) >> 16) & 2u;
        input = ((word1 | value1) ^ 14u) + ((input << (value1 & 31)) >> 15);
        input = ((value5 >> ((input + 7u) & 31)) & 1u) | (input << 1);
    }
    store<U32>(value3, 28, input);
    store<U64>(value3, 16, 0ull);
    value1 = (input << 2) + 6579424u;
    value2 = load<U32>(6579124u, 0);
    word0 = value2;
    value4 = 1u << (input & 31);
    word1 = value4;
    if (!(word0 & word1)) {
        store<U32>(6579124u, 0, (value2 | value4));
        store<U32>(value1, 0, value3);
        goto done105;
    }
    input = U32(value5 << (U32(U32(input == 31u) ? 0u : (25u - (input >> 1))) & 31));
    value4 = load<U32>(value1, 0);
    do {
        value1 = value4;
        word0 = value1;
        if ((load<U32>(word0, 4) & 4294967288u) == value5) goto done104;
        value2 = input >> 29;
        input = input << 1;
        value2 = value1 + (value2 & 4u);
        value4 = load<U32>(value2, 16);
    } while (value4);
    store<U32>(value2, 16, value3);
done105:;
    store<U32>(value3, 24, value1);
    store<U32>(value3, 12, value3);
    store<U32>(value3, 8, value3);
    goto done63;
done104:;
    input = load<U32>(value1, 8);
    store<U32>(input, 12, value3);
    store<U32>(value1, 8, value3);
    store<U32>(value3, 24, 0u);
    store<U32>(value3, 12, value1);
    store<U32>(value3, 8, input);
done63:;
    input = 0u;
    value1 = load<U32>(6579132u, 0);
    word0 = value1;
    if (word0 <= value6) goto done2;
    value1 = value1 - value6;
    store<U32>(6579132u, 0, value1);
    input = load<U32>(6579144u, 0);
    value2 = input + value6;
    store<U32>(6579144u, 0, value2);
    store<U32>(value2, 4, (value1 | 1u));
    store<U32>(input, 4, (value6 | 3u));
    input = input + 8u;
    goto done2;
done4:;
    if (!value8) goto done108;
    input = load<U32>(value4, 28);
    value2 = (input << 2) + 6579424u;
    word0 = value2;
    if (load<U32>(word0, 0) == value4) {
        store<U32>(value2, 0, value1);
        if (value1) goto done109;
        value7 = value7 & U32(__builtin_rotateleft32(4294967294u, input));
        store<U32>(6579124u, 0, value7);
        goto done108;
    }
    word3 = load<U32>(value8, 16) == value4;
    store<U32>((value8 + (word3 ? 16u : 20u)), 0u, value1);
    if (!value1) goto done108;
done109:;
    store<U32>(value1, 24, value8);
    input = load<U32>(value4, 16);
    if (input) {
        store<U32>(value1, 16, input);
        store<U32>(input, 24, value1);
    }
    input = load<U32>(value4, 20);
    word0 = input;
    if (!word0) goto done108;
    store<U32>(value1, 20, input);
    store<U32>(input, 24, value1);
done108:;
    if (value3 <= 15u) {
        input = value3 + value6;
        store<U32>(value4, 4, (input | 3u));
        input = input + value4;
        store<U32>(input, 4, (load<U32>(input, 4) | 1u));
        goto done112;
    }
    store<U32>(value4, 4, (value6 | 3u));
    value2 = value4 + value6;
    store<U32>(value2, 4, (value3 | 1u));
    store<U32>((value2 + value3), 0u, value3);
    if (value3 <= 255u) {
        input = (value3 & 4294967288u) + 6579160u;
        value1 = load<U32>(6579120u, 0);
        word0 = value1;
        value3 = 1u << ((value3 >> 3) & 31);
        word1 = value3;
        if (!(word0 & word1)) {
            store<U32>(6579120u, 0, (value1 | value3));
            word0 = input;
            goto done115;
        }
        word0 = load<U32>(input, 8);
    done115:;
        value1 = word0;
        store<U32>(input, 8, value2);
        store<U32>(value1, 12, value2);
        store<U32>(value2, 12, input);
        store<U32>(value2, 8, value1);
        goto done112;
    }
    input = 31u;
    if (value3 <= 16777215u) {
        input = value3 >> 8;
        word1 = input;
        input = ((input + 1048320u) >> 16) & 8u;
        value1 = word1 << (input & 31);
        value6 = ((value1 + 520192u) >> 16) & 4u;
        word1 = value6 | input;
        input = value1 << (value6 & 31);
        value1 = ((input + 245760u) >> 16) & 2u;
        input = ((word1 | value1) ^ 14u) + ((input << (value1 & 31)) >> 15);
        input = ((value3 >> ((input + 7u) & 31)) & 1u) | (input << 1);
    }
    store<U32>(value2, 28, input);
    store<U64>(value2, 16, 0ull);
    value1 = (input << 2) + 6579424u;
    value6 = 1u << (input & 31);
    if (!(value7 & value6)) {
        store<U32>(6579124u, 0, (value6 | value7));
        store<U32>(value1, 0, value2);
        goto done119;
    }
    input = U32(value3 << (U32(U32(input == 31u) ? 0u : (25u - (input >> 1))) & 31));
    value6 = load<U32>(value1, 0);
    do {
        value1 = value6;
        word0 = value1;
        if ((load<U32>(word0, 4) & 4294967288u) == value3) goto done118;
        value6 = input >> 29;
        input = input << 1;
        value5 = value1 + (value6 & 4u);
        value6 = load<U32>(value5, 16);
    } while (value6);
    store<U32>(value5, 16, value2);
done119:;
    store<U32>(value2, 24, value1);
    store<U32>(value2, 12, value2);
    store<U32>(value2, 8, value2);
    goto done112;
done118:;
    input = load<U32>(value1, 8);
    store<U32>(input, 12, value2);
    store<U32>(value1, 8, value2);
    store<U32>(value2, 24, 0u);
    store<U32>(value2, 12, value1);
    store<U32>(value2, 8, input);
done112:;
    input = value4 + 8u;
    goto done2;
done3:;
    if (!value9) goto done122;
    input = load<U32>(value1, 28);
    value2 = (input << 2) + 6579424u;
    word0 = value2;
    if (load<U32>(word0, 0) == value1) {
        store<U32>(value2, 0, value4);
        if (value4) goto done123;
        store<U32>(6579124u, 0, (value10 & U32(__builtin_rotateleft32(4294967294u, input))));
        goto done122;
    }
    word3 = load<U32>(value9, 16) == value1;
    store<U32>((value9 + (word3 ? 16u : 20u)), 0u, value4);
    if (!value4) goto done122;
done123:;
    store<U32>(value4, 24, value9);
    input = load<U32>(value1, 16);
    if (input) {
        store<U32>(value4, 16, input);
        store<U32>(input, 24, value4);
    }
    input = load<U32>(value1, 20);
    word0 = input;
    if (!word0) goto done122;
    store<U32>(value4, 20, input);
    store<U32>(input, 24, value4);
done122:;
    if (value3 <= 15u) {
        input = value3 + value6;
        store<U32>(value1, 4, (input | 3u));
        input = input + value1;
        store<U32>(input, 4, (load<U32>(input, 4) | 1u));
        goto done126;
    }
    store<U32>(value1, 4, (value6 | 3u));
    value4 = value1 + value6;
    store<U32>(value4, 4, (value3 | 1u));
    store<U32>((value3 + value4), 0u, value3);
    if (value8) {
        input = (value8 & 4294967288u) + 6579160u;
        value2 = load<U32>(6579140u, 0);
        value6 = 1u << ((value8 >> 3) & 31);
        word0 = value6;
        if (!(word0 & value7)) {
            store<U32>(6579120u, 0, (value6 | value7));
            word0 = input;
            goto done129;
        }
        word0 = load<U32>(input, 8);
    done129:;
        value6 = word0;
        store<U32>(input, 8, value2);
        store<U32>(value6, 12, value2);
        store<U32>(value2, 12, input);
        store<U32>(value2, 8, value6);
    }
    store<U32>(6579140u, 0, value4);
    store<U32>(6579128u, 0, value3);
done126:;
    input = value1 + 8u;
done2:;
    clientmem::popframe(frame, 16);
    return input;
}

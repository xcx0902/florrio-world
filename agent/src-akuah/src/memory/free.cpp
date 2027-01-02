#include "functions.hpp"

// 原函式 362
void freeblock(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, word0, word1, word3;
    if (!input) goto done2;
    value2 = input - 8u;
    value1 = load<U32>((input - 4u), 0u);
    input = value1 & 4294967288u;
    value5 = value2 + input;
    if ((value1 & 1u)) goto done3;
    if (!(value1 & 3u)) goto done2;
    value1 = load<U32>(value2, 0);
    value2 = value2 - value1;
    if (value2 < load<U32>(6579136u, 0)) goto done2;
    input = input + value1;
    if (load<U32>(6579140u, 0) != value2) {
        if (value1 <= 255u) {
            value4 = load<U32>(value2, 8);
            value1 = value1 >> 3;
            word0 = value4 == ((value1 << 3) + 6579160u);
            value3 = load<U32>(value2, 12);
            if (value4 == value3) {
                word1 = load<U32>(6579120u, 0);
                store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value1))));
                goto done3;
            }
            store<U32>(value4, 12, value3);
            store<U32>(value3, 8, value4);
            goto done3;
        }
        value6 = load<U32>(value2, 24);
        value1 = load<U32>(value2, 12);
        if (value2 != value1) {
            value3 = load<U32>(value2, 8);
            store<U32>(value3, 12, value1);
            store<U32>(value1, 8, value3);
            goto done7;
        }
        value4 = value2 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done9;
        value4 = value2 + 16u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done9;
        value1 = 0u;
        goto done7;
    done9:;
    repeat10:;
        value7 = value4;
        value1 = value3;
        value4 = value1 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto repeat10;
        value4 = value1 + 16u;
        value3 = load<U32>(value1, 16);
        if (value3) goto repeat10;
        store<U32>(value7, 0, 0u);
    done7:;
        if (!value6) goto done3;
        value4 = load<U32>(value2, 28);
        value3 = (value4 << 2) + 6579424u;
        if (load<U32>(value3, 0) == value2) {
            store<U32>(value3, 0, value1);
            if (value1) goto done11;
            word1 = load<U32>(6579124u, 0);
            store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value4))));
            goto done3;
        }
        word3 = load<U32>(value6, 16) == value2;
        store<U32>((value6 + (word3 ? 16u : 20u)), 0u, value1);
        if (!value1) goto done3;
    done11:;
        store<U32>(value1, 24, value6);
        value3 = load<U32>(value2, 16);
        if (value3) {
            store<U32>(value1, 16, value3);
            store<U32>(value3, 24, value1);
        }
        value3 = load<U32>(value2, 20);
        if (!value3) goto done3;
        store<U32>(value1, 20, value3);
        store<U32>(value3, 24, value1);
        goto done3;
    }
    value1 = load<U32>(value5, 4);
    if ((value1 & 3u) != 3u) goto done3;
    store<U32>(6579128u, 0, input);
    store<U32>(value5, 4, (value1 & 4294967294u));
    store<U32>(value2, 4, (input | 1u));
    store<U32>((input + value2), 0u, input);
    return;
done3:;
    if (value2 >= value5) goto done2;
    value1 = load<U32>(value5, 4);
    if (!(value1 & 1u)) goto done2;
    if (!(value1 & 2u)) {
        if (load<U32>(6579144u, 0) == value5) {
            store<U32>(6579144u, 0, value2);
            input = load<U32>(6579132u, 0) + input;
            store<U32>(6579132u, 0, input);
            store<U32>(value2, 4, (input | 1u));
            if (value2 != load<U32>(6579140u, 0)) goto done2;
            store<U32>(6579128u, 0, 0u);
            store<U32>(6579140u, 0, 0u);
            return;
        }
        if (load<U32>(6579140u, 0) == value5) {
            store<U32>(6579140u, 0, value2);
            input = load<U32>(6579128u, 0) + input;
            store<U32>(6579128u, 0, input);
            store<U32>(value2, 4, (input | 1u));
            store<U32>((input + value2), 0u, input);
            return;
        }
        input = (value1 & 4294967288u) + input;
        if (value1 <= 255u) {
            value4 = load<U32>(value5, 8);
            value1 = value1 >> 3;
            word0 = value4 == ((value1 << 3) + 6579160u);
            value3 = load<U32>(value5, 12);
            if (value4 == value3) {
                word1 = load<U32>(6579120u, 0);
                store<U32>(6579120u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value1))));
                goto done18;
            }
            store<U32>(value4, 12, value3);
            store<U32>(value3, 8, value4);
            goto done18;
        }
        value6 = load<U32>(value5, 24);
        value1 = load<U32>(value5, 12);
        if (value5 != value1) {
            value3 = load<U32>(value5, 8);
            word0 = value3 < load<U32>(6579136u, 0);
            store<U32>(value3, 12, value1);
            store<U32>(value1, 8, value3);
            goto done21;
        }
        value4 = value5 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done23;
        value4 = value5 + 16u;
        value3 = load<U32>(value4, 0);
        if (value3) goto done23;
        value1 = 0u;
        goto done21;
    done23:;
    repeat24:;
        value7 = value4;
        value1 = value3;
        value4 = value1 + 20u;
        value3 = load<U32>(value4, 0);
        if (value3) goto repeat24;
        value4 = value1 + 16u;
        value3 = load<U32>(value1, 16);
        if (value3) goto repeat24;
        store<U32>(value7, 0, 0u);
    done21:;
        if (!value6) goto done18;
        value4 = load<U32>(value5, 28);
        value3 = (value4 << 2) + 6579424u;
        if (load<U32>(value3, 0) == value5) {
            store<U32>(value3, 0, value1);
            if (value1) goto done25;
            word1 = load<U32>(6579124u, 0);
            store<U32>(6579124u, 0, (word1 & U32(__builtin_rotateleft32(4294967294u, value4))));
            goto done18;
        }
        word3 = load<U32>(value6, 16) == value5;
        store<U32>((value6 + (word3 ? 16u : 20u)), 0u, value1);
        if (!value1) goto done18;
    done25:;
        store<U32>(value1, 24, value6);
        value3 = load<U32>(value5, 16);
        if (value3) {
            store<U32>(value1, 16, value3);
            store<U32>(value3, 24, value1);
        }
        value3 = load<U32>(value5, 20);
        if (!value3) goto done18;
        store<U32>(value1, 20, value3);
        store<U32>(value3, 24, value1);
    done18:;
        store<U32>(value2, 4, (input | 1u));
        store<U32>((input + value2), 0u, input);
        if (value2 != load<U32>(6579140u, 0)) goto done14;
        store<U32>(6579128u, 0, input);
        return;
    }
    store<U32>(value5, 4, (value1 & 4294967294u));
    store<U32>(value2, 4, (input | 1u));
    store<U32>((input + value2), 0u, input);
done14:;
    if (input <= 255u) {
        value1 = (input & 4294967288u) + 6579160u;
        value3 = load<U32>(6579120u, 0);
        word0 = value3;
        input = 1u << ((input >> 3) & 31);
        if (!(word0 & input)) {
            store<U32>(6579120u, 0, (input | value3));
            word0 = value1;
            goto done29;
        }
        word0 = load<U32>(value1, 8);
    done29:;
        input = word0;
        store<U32>(value1, 8, value2);
        store<U32>(input, 12, value2);
        store<U32>(value2, 12, value1);
        store<U32>(value2, 8, input);
        return;
    }
    value4 = 31u;
    if (input <= 16777215u) {
        value1 = input >> 8;
        value4 = ((value1 + 1048320u) >> 16) & 8u;
        value3 = value1 << (value4 & 31);
        value1 = ((value3 + 520192u) >> 16) & 4u;
        word1 = value1;
        value3 = value3 << (value1 & 31);
        value1 = ((value3 + 245760u) >> 16) & 2u;
        value1 = (((word1 | value4) | value1) ^ 14u) + ((value3 << (value1 & 31)) >> 15);
        value4 = ((input >> ((value1 + 7u) & 31)) & 1u) | (value1 << 1);
    }
    store<U32>(value2, 28, value4);
    store<U64>(value2, 16, 0ull);
    value7 = (value4 << 2) + 6579424u;
    value3 = load<U32>(6579124u, 0);
    word0 = value3;
    value1 = 1u << (value4 & 31);
    if (!(word0 & value1)) {
        store<U32>(6579124u, 0, (value1 | value3));
        store<U32>(value7, 0, value2);
        store<U32>(value2, 24, value7);
        goto done34;
    }
    value4 = U32(input << (U32(U32(value4 == 31u) ? 0u : (25u - (value4 >> 1))) & 31));
    value1 = load<U32>(value7, 0);
    do {
        value3 = value1;
        if ((load<U32>(value3, 4) & 4294967288u) == input) goto done33;
        value1 = value4 >> 29;
        value4 = value4 << 1;
        value7 = value3 + (value1 & 4u);
        value1 = load<U32>((value7 + 16u), 0u);
    } while (value1);
    store<U32>(value7, 16, value2);
    store<U32>(value2, 24, value3);
done34:;
    store<U32>(value2, 12, value2);
    store<U32>(value2, 8, value2);
    goto done32;
done33:;
    input = load<U32>(value3, 8);
    store<U32>(input, 12, value2);
    store<U32>(value3, 8, value2);
    store<U32>(value2, 24, 0u);
    store<U32>(value2, 12, value3);
    store<U32>(value2, 8, input);
done32:;
    input = load<U32>(6579152u, 0) - 1u;
    store<U32>(6579152u, 0, (input ? input : 4294967295u));
done2:;
}

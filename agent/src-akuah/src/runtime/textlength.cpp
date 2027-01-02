#include "functions.hpp"

// 原函式 397
U32 textlength(U32 text) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    value1 = text;
    word0 = value1;
    if (word0 & 3u) {
        do {
            if (!load<U8>(value1, 0)) goto done2;
            ++value1;
            word0 = value1;
        } while ((word0 & 3u));
    }
    do {
        value2 = value1;
        value1 = value2 + 4u;
        value3 = load<U32>(value2, 0);
        word0 = value3;
    } while (!(((word0 ^ 4294967295u) & (value3 - 16843009u)) & 2155905152u));
    do {
        value1 = value2;
        value2 = value1 + 1u;
    } while (load<U8>(value1, 0));
done2:;
    return (value1 - text);
}

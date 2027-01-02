#include "functions.hpp"

// 原函式 396
U32 fillmemory(U32 dest, U32 value, U32 size) {
    U32 value3 = 0, value4 = 0, word0;
    U64 value5 = 0;
    if (!size) goto done2;
    store<U8>(dest, 0, value);
    value3 = dest + size;
    store<U8>((value3 - 1u), 0u, value);
    if (size < 3u) goto done2;
    store<U8>(dest, 2, value);
    store<U8>(dest, 1, value);
    store<U8>((value3 - 3u), 0u, value);
    store<U8>((value3 - 2u), 0u, value);
    if (size < 7u) goto done2;
    store<U8>(dest, 3, value);
    store<U8>((value3 - 4u), 0u, value);
    if (size < 9u) goto done2;
    value4 = (0u - dest) & 3u;
    value3 = dest + value4;
    value = (value & 255u) * 16843009u;
    store<U32>(value3, 0, value);
    value4 = (size - value4) & 4294967292u;
    size = value3 + value4;
    store<U32>((size - 4u), 0u, value);
    if (value4 < 9u) goto done2;
    store<U32>(value3, 8, value);
    store<U32>(value3, 4, value);
    store<U32>((size - 8u), 0u, value);
    store<U32>((size - 12u), 0u, value);
    if (value4 < 25u) goto done2;
    store<U32>(value3, 24, value);
    store<U32>(value3, 20, value);
    store<U32>(value3, 16, value);
    store<U32>(value3, 12, value);
    store<U32>((size - 16u), 0u, value);
    store<U32>((size - 20u), 0u, value);
    store<U32>((size - 24u), 0u, value);
    store<U32>((size - 28u), 0u, value);
    word0 = value4;
    value4 = (value3 & 4u) | 24u;
    size = word0 - value4;
    if (size < 32u) goto done2;
    value5 = U64(value) * 4294967297ull;
    value = value3 + value4;
    do {
        store<U64>(value, 24, value5);
        store<U64>(value, 16, value5);
        store<U64>(value, 8, value5);
        store<U64>(value, 0, value5);
        value = value + 32u;
        size = size - 32u;
        word0 = size;
    } while (word0 > 31u);
done2:;
    return dest;
}

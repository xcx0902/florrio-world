#pragma once
#include "runtime.hpp"

// 兩位十進位字元與十的冪次表都位於原用戶端的線性記憶體。
INLINE U16 decimalpair(U32 pair) {
    return load<U16>((pair << 1) + 4609920u, 0);
}

INLINE U32 decimaldigits(U32 value) {
    const U32 bits = 32u - U32(__builtin_clzg(value | 1u, 32));
    const U32 estimate = (bits * 1233u) >> 12;
    const U32 threshold = load<U32>((estimate << 2) + 4610128u, 0);
    return estimate + U32(threshold <= value);
}

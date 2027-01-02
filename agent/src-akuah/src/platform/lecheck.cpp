#include "functions.hpp"

// 原函式 6974
void lecheck(U32 value) {
    if (value) return;
    store<U8>(6303148, 0, 1);
    store<U8>(6303144, 0, 1);
}

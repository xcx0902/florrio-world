#include "functions.hpp"

// 原函式 6988
void forcedisconnect() {
    constexpr U32 disconnectrequested = 5442248;
    store<U8>(disconnectrequested, 0, 1);
}

#include "functions.hpp"

// 原函式 7003
U32 utilgetassemblermatrix() {
    constexpr U32 matrix = 443300;
    constexpr U32 payloadbytes = 10;
    const U32 result = allocblock(payloadbytes + 1);
    store<U8>(result, payloadbytes, 0);
    store<U16>(result, 8, load<U16>(matrix, 8));
    store<U64>(result, 0, load<U64>(matrix, 0));
    return result;
}

#include "functions.hpp"

namespace {
constexpr U64 joinwords(U32 low, U32 high) { return U64(low) | (U64(high) << 32); }
inline U32 splitresult(U64 value) {
    browsercall36(U32(value >> 32)); // 高 32 位元另行傳給瀏覽器。
    return U32(value);
}
}

// 原函式 2805
U32 dyncallji(U32 slot, U32 arg0) {
    using callback = U64(*)(U32);
    return splitresult(reinterpret_cast<callback>(slot)(arg0));
}

// 原函式 2806
U32 dyncalljiji(U32 slot, U32 arg0, U32 lo1, U32 hi1, U32 arg2) {
    using callback = U64(*)(U32, U64, U32);
    return splitresult(reinterpret_cast<callback>(slot)(arg0, joinwords(lo1, hi1), arg2));
}

// 原函式 2804
void dyncallviijii(U32 slot, U32 arg0, U32 arg1, U32 lo2, U32 hi2, U32 arg3, U32 arg4) {
    using callback = void(*)(U32, U32, U64, U32, U32);
    reinterpret_cast<callback>(slot)(arg0, arg1, joinwords(lo2, hi2), arg3, arg4);
}

// 原函式 2802
U32 dyncalliiiiij(U32 slot, U32 arg0, U32 arg1, U32 arg2, U32 arg3, U32 lo4, U32 hi4) {
    using callback = U32(*)(U32, U32, U32, U32, U64);
    return reinterpret_cast<callback>(slot)(arg0, arg1, arg2, arg3, joinwords(lo4, hi4));
}

// 原函式 2801
U32 dyncalliiiiijj(U32 slot, U32 arg0, U32 arg1, U32 arg2, U32 arg3, U32 lo4, U32 hi4, U32 lo5, U32 hi5) {
    using callback = U32(*)(U32, U32, U32, U32, U64, U64);
    return reinterpret_cast<callback>(slot)(arg0, arg1, arg2, arg3, joinwords(lo4, hi4), joinwords(lo5, hi5));
}

// 原函式 2800
U32 dyncalliiiiiijj(U32 slot, U32 arg0, U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 lo5, U32 hi5, U32 lo6, U32 hi6) {
    using callback = U32(*)(U32, U32, U32, U32, U32, U64, U64);
    return reinterpret_cast<callback>(slot)(arg0, arg1, arg2, arg3, arg4, joinwords(lo5, hi5), joinwords(lo6, hi6));
}

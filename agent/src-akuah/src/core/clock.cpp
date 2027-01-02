#include "functions.hpp"

namespace {
F64 readclock(U32 args) {
    U32 hasperformance;
    if (load<U8>(4648913, 0)) {
        hasperformance = load<U8>(4648912, 0);
    } else {
        store<U32>(args, 0, 0);
        hasperformance = browserint(4614215, 303300, args) != 0;
        store<U8>(4648913, 0, 1);
        store<U8>(4648912, 0, hasperformance);
    }
    // 由瀏覽器取得毫秒時間。
    return browserdouble(hasperformance ? 4614279 : 4614309, 4601969, 0);
}
}

// 原函式 375
F64 clockms() {
    const U32 frame = clientmem::pushframe(32);
    if (!load<U8>(4648928, 0)) {
        const F64 epoch = readclock(frame + 16);
        store<U8>(4648928, 0, 1);
        store<F64>(4648920, 0, epoch);
    }
    const F64 now = load<U8>(6236056, 0) ? load<F64>(6236048, 0) : readclock(frame);
    clientmem::popframe(frame, 32);
    return now;
}

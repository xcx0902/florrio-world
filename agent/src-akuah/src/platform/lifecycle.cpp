#include "functions.hpp"

// 原函式 6992
U32 browserquitconfirmation() {
    const U32 listener = load<U32>(4649536, 0);
    if (!listener) return 0;

    const U32 slot = load<U32>(load<U32>(listener, 0), 24);
    return reinterpret_cast<U32(*)(U32)>(slot)(listener);
}

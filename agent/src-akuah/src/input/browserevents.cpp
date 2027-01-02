#include "functions.hpp"

// 原函式 6983
void mousewheel(F64 delta) {
    constexpr U32 pendingdelta = 5773992;
    store<F64>(pendingdelta, 0, load<F64>(pendingdelta, 0) + delta);
}

// 原函式 6977
void windowblur() {
    constexpr U32 held = 5774000, released = 5775024, listener = 4649560;
    for (U32 key = 0; key < 512; ++key) {
        if (!load<U8>(held + key, 0)) continue;
        store<U8>(held + key, 0, 0);
        store<U8>(released + key, 0, 1);
    }
    const U32 object = load<U32>(listener, 0);
    if (!object) return;
    const U32 slot = load<U32>(load<U32>(object, 0), 24);
    reinterpret_cast<void(*)(U32)>(slot)(object);
}

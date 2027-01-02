#pragma once
#include "functions.hpp"

namespace entities {
// 12 位元組字串：末位元組為負表示使用堆積配置，首欄位才是待釋放的指標。
INLINE void releasetext(U32 base, U32 offset) {
    textview{base, offset}.release();
}

// 按原來的逆序逐槽讀取標記；釋放後才檢查下一槽。
template<U32 Count> INLINE void releasetexts(U32 base, U32 offset) {
    static_assert(Count > 0);
    releasetext(base, offset + (Count - 1u) * 12u);
    if constexpr (Count > 1) releasetexts<Count - 1>(base, offset);
}

INLINE void releaserostertexts(U32 owner) {
    releasetexts<rosterlayout::count>(owner, rosterlayout::inowner + rosterlayout::texts);
}

INLINE void releasepairedtexts(U32 component) {
    releasetexts<pairedlayout::count>(component, pairedlayout::secondtexts);
    releasetexts<pairedlayout::count>(component, pairedlayout::firsttexts);
}
}

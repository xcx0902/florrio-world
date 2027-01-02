#pragma once
#include "ui/caption.hpp"

namespace inventory {
using uitext::caption;
using uitext::labellayout;
using uitext::lookup;
using uitext::makelabel;
constexpr caption speed{400608,18,6255780}, titletext{395813,18,6370688};
constexpr caption instructions{373827,25,6370696}, stack{386681,18,6370708};
constexpr labellayout heading{titletext, 1400, 20984, 280, 8656, 5408, 24.0f};
constexpr labellayout help{instructions, 65056, 12168, 272, 65824, 45160, 16.0f};
constexpr labellayout stackbutton{stack, 2128, 18792, 264, 45112, 42376, 16.0f};

// 搬移標籤時保留偏移 17～19，文字緩衝區的擁有權一併轉移。

inline void movelabelheader(U32 dest, U32 src) {
    store<U8>(dest, 16, load<U8>(src, 16));
    store<U64>(dest, 8, load<U64>(src, 8));
    store<U64>(dest, 0, load<U64>(src, 0));
}

__attribute__((always_inline)) inline void movecaption(U32 dest, U32 src, U32 scratch, U32& firstword, U32& lastbyte) {
    movelabelheader(dest, src);
    firstword = load<U32>(src, 20);
    // 重疊寫入兩個字組，維持七個位元組的內容。
    store<U32>(scratch, 3, load<U32>(src, 27));
    store<U32>(scratch, 0, load<U32>(src, 24));
    store<U64>(src, 20, 0);
    lastbyte = load<U8>(src, 31);
    store<U32>(src, 28, 0);
    store<U32>(dest, 20, firstword);
    store<U32>(dest, 24, load<U32>(scratch, 0));
    store<U32>(dest, 27, load<U32>(scratch, 3));
    store<U8>(dest, 31, lastbyte);
    store<U32>(scratch, 0, 0);
    store<U32>(scratch, 3, 0);
    store<U64>(dest, 32, load<U64>(src, 32));
    store<U64>(dest, 40, load<U64>(src, 40));
}

inline void movestacklabel(U32 dest, U32 src) {
    movelabelheader(dest, src);
    store<U32>(dest, 28, load<U32>(src, 28));
    store<U64>(dest, 20, load<U64>(src, 20));
    store<U64>(src, 20, 0);
    store<U32>(src, 28, 0);
    store<U64>(dest, 40, load<U64>(src, 40));
    store<U64>(dest, 32, load<U64>(src, 32));
}

inline void requestrarityrows(U32 frame) {
    constexpr U32 state = 5687276;
    if (load<U32>(state, 0) == 0xffffffffu) return;
    store<U32>(frame, 58440, frame + 45304);
    store<U32>(frame, 51832, frame + 58440);
    indirect2229(state, frame + 51832, 1244);
}
}

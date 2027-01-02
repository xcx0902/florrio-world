#pragma once
#include "ui/caption.hpp"

namespace settingsmenu {
struct tab {
    uitext::caption title, label;
    U32 views, flag, page;
    bool last;
};
constexpr tab game{{396005, 17, 6475232}, {395736, 16, 6475240}, 328, 5824, 5745224, false};
constexpr tab graphics{{396005, 17, 6475248}, {376094, 20, 6475256}, 312, 32520, 5752032, false};
constexpr tab controls{{396005, 17, 6475264}, {374527, 20, 6475272}, 296, 27824, 5757504, false};
constexpr tab credits{{396005, 17, 6475280}, {372783, 19, 6475288}, 280, 30504, 5767984, true};

__attribute__((always_inline)) inline U32 maketab(U32 frame, U32 out, tab tab, U32& scratch) {
    const U32 title = frame + tab.views, label = title - 8;
    uitext::format(title, tab.title, scratch);
    uitext::format(label, tab.label, scratch);
    store<U8>(frame, tab.flag, tab.last);
    const U32 titletext = load<U32>(title, 0), titlelength = load<U32>(title, 4);
    const U32 text = load<U32>(label, 0), length = load<U32>(label, 4);
    return browserhooks882(out, titletext, titlelength, text, length, tab.page, frame + tab.flag);
}
}

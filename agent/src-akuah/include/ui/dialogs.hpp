#pragma once
#include "ui/caption.hpp"

namespace dialogs {
// 只處理本地化文字，顯示條件與按鈕行為由上層決定。
constexpr uitext::caption changingmap{392492, 15, 6303164};
constexpr uitext::labellayout linkfirst{{422516, 17, 6277068}, 190208, 190216, 212, 190200, 190192, 14.0f};
constexpr uitext::labellayout linksecond{{421581, 17, 6277076}, 190088, 190096, 204, 190080, 190072, 14.0f};
constexpr uitext::caption linkcancel{385411, 22, 6277084};
constexpr uitext::labellayout buypetaltitle{{396098, 22, 6277120}, 147808, 147816, 156, 147800, 147792, 24.0f};
constexpr uitext::caption buypetalhelp{374106, 29, 6277128};
constexpr uitext::caption buypetalcancel{385489, 23, 6277136};
constexpr uitext::labellayout petalerrortitle{{396023, 29, 6277144}, 141632, 141640, 132, 141624, 141616, 24.0f};
constexpr uitext::caption petalerrorcancel{385458, 30, 6277160};
constexpr uitext::labellayout loyaltytitle{{395791, 21, 6277168}, 136792, 136800, 108, 136784, 136776, 24.0f};
constexpr uitext::caption loyaltyhelp{373798, 28, 6277176};
constexpr uitext::labellayout leavetitle{{396173, 20, 6485320}, 5304, 5312, 76, 5296, 5288, 24.0f};
constexpr uitext::labellayout leavehelp{{374161, 27, 6485328}, 5184, 5192, 68, 5176, 5168, 14.0f};
constexpr uitext::caption leaveconfirm{384506, 22, 6485336};
constexpr uitext::caption leavecancel{385513, 21, 6485344};
constexpr uitext::labellayout afktitle{{396121, 17, 6474776}, 1416, 2640, 462, 1464, 1368, 24.0f};
constexpr uitext::caption reconnecting{392080, 15, 6475296};

__attribute__((always_inline)) inline void makereconnectlabel(U32 frame, U32& scratch) {
    // 標籤長期保存，不是單幀暫存。
    uitext::format(frame + 912, reconnecting, scratch);
    store<U8>(frame, 448, 255); store<U8>(frame, 444, 0);
    store<U8>(frame, 906, 255); store<U16>(frame, 896, 0);
    store<U8>(frame, 898, 0); store<U16>(frame, 904, 65535);
    store<U16>(frame, 446, 65535); store<U16>(frame, 442, 0);
    const U32 data = load<U32>(frame, 912), length = load<U32>(frame, 916);
    browserhooks402(5775856, data, length, 16.0f, frame + 446, __builtin_bit_cast(F32, 1039516303u), frame + 442);
}
}

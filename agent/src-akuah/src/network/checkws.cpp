#include "functions.hpp"

// 原函式 6989
void checkws() {
    const U32 frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 4424196);

    const U32 self = frame + 8;
    const U32 table = load<U32>(self, 0);
    auto check = reinterpret_cast<void (*)(U32, U32)>(load<U32>(table, 8));
    check(self, frame);
    clientmem::popframe(frame, 16);
}

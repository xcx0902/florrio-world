#include "functions.hpp"

// 原函式 6973
void xsollacloseiframe() {
    const U32 frame = stackptr -= 32;
    store<U32>(frame, 16, 0);
    if (browserint(4642654, 303300, frame + 16)) {
        store<U32>(frame, 0, 0);
        browserint(4641915, 303300, frame);
    }
    clientmem::popframe(frame, 32);
}

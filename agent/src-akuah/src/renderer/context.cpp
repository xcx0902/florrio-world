#include "functions.hpp"

// 原函式 6991
void canvascontextlost(U32 context) {
    const U32 frame = clientmem::pushframe(16);
    U32 next = load<U32>(clientmem::activehead, 0);
    while (next) {
        const U32 node = next;
        next = load<U32>(node, 196);
        if (load<U32>(node, 228) != context || load<F32>(node, 184) >= 0.0f) continue;
        store<U32>(frame, 0, context);
        recordwriters381(401023, frame);
    }
    clientmem::popframe(frame, 16);
}

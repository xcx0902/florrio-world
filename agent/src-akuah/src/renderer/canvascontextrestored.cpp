#include "functions.hpp"

// 原函式 6990
void canvascontextrestored(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, word0;
    frame = clientmem::pushframe(32);
    value1 = load<U32>(clientmem::activehead, 0);
    if (!value1) goto done2;
    if (input == 4294967295u) {
        do {
            input = value1;
            value1 = load<U32>(input, 196);
            if (load<U32>(input, 228) != 4294967295u) goto done5;
            if (load<F32>(input, 184) >= 0.0f) goto done5;
            store<U32>(frame, 0, 4294967295u);
            recordwriters2454(frame);
        done5:;
        } while (value1);
        goto done2;
    }
    do {
        value2 = value1;
        value1 = load<U32>(value2, 196);
        if (load<U32>(value2, 228) != input) goto done7;
        if (load<F32>(value2, 184) >= 0.0f) {
            value4 = load<U32>(value2, 200);
            if (value4) {
                store<U32>(value4, 196, value1);
                word0 = load<U32>(value2, 196);
                goto done9;
            }
            word0 = value1;
            if (load<U32>(clientmem::activehead, 0) != value2) goto done9;
            store<U32>(clientmem::activehead, 0, value1);
            word0 = value1;
        done9:;
            value5 = word0;
            if (!(!word0)) {
                store<U32>(value5, 200, value4);
            }
            store<U64>(value2, 196, 0ull);
            releasecanvasid(input);
            store<U32>(value2, 228, 4294967295u);
            store<U32>(clientmem::activecount, 0, (load<U32>(clientmem::activecount, 0) - 1u));
            goto done7;
        }
        store<U32>(frame, 16, input);
        recordwriters2454((frame + 16u));
    done7:;
    } while (value1);
done2:;
    clientmem::popframe(frame, 32);
}

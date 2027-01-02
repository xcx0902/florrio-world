#include "functions.hpp"

// 原函式 6987
void forcejsinterfaceflush() {
    const U32 frame = stackptr -= 16;
    if (clientstate::commandpending::get()) clientstate::commandpending::set(0);
    const U32 size = clientstate::commandbytes::get();
    store<U64>(4648944, 0, 0);
    const U32 data = clientstate::commanddata::get();
    clientstate::commanddata::set(0);

    store<U32>(frame, 0, data);
    store<U32>(frame, 4, size);
    browserint(4625431, 4423038, frame);
    freeblock(data);

    // 呼叫期間可能換過緩衝區，重新讀取容量和位址。
    store<U64>(4648940, 0, 0);
    U32 capacity = clientstate::commandcapacity::get();
    const U32 need = size + (size >> 4);
    if (capacity < need) {
        capacity = capacity ? capacity * 2 : 64;
        while (capacity < need) capacity *= 2;
        const U32 old = clientstate::commanddata::get();
        const U32 next = allocblock(capacity);
        freeblock(old);
        clientstate::commanddata::set(next);
        clientstate::commandcapacity::set(capacity);
    }
    clientmem::popframe(frame, 16);
}

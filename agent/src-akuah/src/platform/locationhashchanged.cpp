#include "functions.hpp"

static void readhash(U32 frame) {
    store<U32>(frame, 0, 0);
    const U32 text = browserint(4615629, 303300, frame);
    U32 size = 0, tag = 0;
    if (!text) {
        store<U8>(frame, 16, 0);
        store<U8>(frame, 27, 0);
    } else {
        const U32 length = textlength(text);
        if (length >= 0xfffffff0u) {
            abortapp();
            __builtin_trap();
        }

        U32 data = frame + 32;
        if (length >= 11) {
            const U32 capacity = (length + 16) & ~15u;
            data = newblock(capacity);
            store<U32>(frame, 40, capacity | 0x80000000u);
            store<U32>(frame, 32, data);
            store<U32>(frame, 36, length);
        } else {
            store<U8>(frame, 43, length);
        }
        if (length) copymemory(data, text, length);
        store<U8>(data + length, 0, 0);
        freeblock(text);

        store<U32>(frame, 24, load<U32>(frame, 40));
        store<U64>(frame, 16, load<U64>(frame, 32));
        size = load<U32>(frame, 20);
        tag = load<U8>(frame, 27);
    }

    // 短字串直接指向堆疊上的內容。
    const U32 ptr = load<U32>(frame, 16);
    store<U32>(frame, 36, tag & 128 ? size : tag);
    store<U32>(frame, 32, tag & 128 ? ptr : frame + 16);
}

// 原函式 6984
void locationhashchanged() {
    const U32 frame = stackptr -= 48;
    if (load<U32>(4655584, 0)) {
        readhash(frame);
        const U32 listener = load<U32>(4655584, 0);
        if (!listener) {
            browserhooks413();
            __builtin_trap();
        }
        const U32 slot = load<U32>(load<U32>(listener, 0), 24);
        reinterpret_cast<void(*)(U32, U32)>(slot)(listener, frame + 32);
        if (load<S8>(frame, 27) < 0) freeblock(load<U32>(frame, 16));
    }
    clientmem::popframe(frame, 48);
}

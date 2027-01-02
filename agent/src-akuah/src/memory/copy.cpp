#include "functions.hpp"

// 原函式 365
U32 copymemory(U32 dest, U32 source, U32 size) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0;
    if (size >= 512u) {
        browsercopy(dest, source, size);
        return dest;
    }
    value3 = dest + size;
    if (!((dest ^ source) & 3u)) {
        if (!(dest & 3u)) {
            size = dest;
            goto done5;
        }
        if (!size) {
            size = dest;
            goto done5;
        }
        size = dest;
        do {
            store<U8>(size, 0, U32(load<U8>(source, 0)));
            ++source;
            ++size;
            word0 = size;
            if (!(word0 & 3u)) goto done5;
        } while (size < value3);
    done5:;
        value4 = value3 & 4294967292u;
        if (value4 < 64u) goto done9;
        value5 = value4 + 4294967232u;
        if (size > value5) goto done9;
        do {
            store<U32>(size, 0, load<U32>(source, 0));
            store<U32>(size, 4, load<U32>(source, 4));
            store<U32>(size, 8, load<U32>(source, 8));
            store<U32>(size, 12, load<U32>(source, 12));
            store<U32>(size, 16, load<U32>(source, 16));
            store<U32>(size, 20, load<U32>(source, 20));
            store<U32>(size, 24, load<U32>(source, 24));
            store<U32>(size, 28, load<U32>(source, 28));
            store<U32>(size, 32, load<U32>(source, 32));
            store<U32>(size, 36, load<U32>(source, 36));
            store<U32>(size, 40, load<U32>(source, 40));
            store<U32>(size, 44, load<U32>(source, 44));
            store<U32>(size, 48, load<U32>(source, 48));
            store<U32>(size, 52, load<U32>(source, 52));
            store<U32>(size, 56, load<U32>(source, 56));
            store<U32>(size, 60, load<U32>(source, 60));
            source = source + 64u;
            size = size + 64u;
            word0 = size;
        } while (word0 <= value5);
    done9:;
        if (size >= value4) goto done3;
        do {
            store<U32>(size, 0, load<U32>(source, 0));
            source = source + 4u;
            size = size + 4u;
            word0 = size;
        } while (word0 < value4);
        goto done3;
    }
    if (value3 < 4u) {
        size = dest;
        goto done3;
    }
    value4 = value3 - 4u;
    if (dest > value4) {
        size = dest;
        goto done3;
    }
    size = dest;
    do {
        store<U8>(size, 0, U32(load<U8>(source, 0)));
        store<U8>(size, 1, U32(load<U8>(source, 1)));
        store<U8>(size, 2, U32(load<U8>(source, 2)));
        store<U8>(size, 3, U32(load<U8>(source, 3)));
        source = source + 4u;
        size = size + 4u;
        word0 = size;
    } while (word0 <= value4);
done3:;
    if (size < value3) {
        do {
            store<U8>(size, 0, U32(load<U8>(source, 0)));
            ++source;
            ++size;
            word0 = size;
        } while (word0 != value3);
    }
    return dest;
}

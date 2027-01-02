#include "functions.hpp"

// 原函式 6979
void textinputfocus(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0, word1;
    value1 = load<U32>(5438124u, 0);
    if (!value1) goto done2;
    value2 = load<U32>(5438132u, 0);
    value3 = value2 + (value1 << 2);
    do {
        value1 = load<U32>(value2, 0);
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 12);
        if (!reinterpret_cast<U32(*)(U32)>(word1)(word0)) goto done4;
        if (load<U32>(value1, 628) != input) goto done4;
        if (load<U32>(5438096u, 0) == value1) goto done2;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 24);
        if (!(!reinterpret_cast<U32(*)(U32)>(word1)(value1))) {
            input = load<U32>(5438096u, 0);
            if (input) {
                word1 = load<U32>(input, 0);
                word1 = load<U32>(word1, 12);
                if (!(!reinterpret_cast<U32(*)(U32)>(word1)(input))) {
                    browserhooks569(load<U32>(5438096u, 0));
                }
                store<U8>(load<U32>(5438096u, 0), 438u, 0u);
            }
            store<U32>(5438096u, 0, value1);
        }
        word0 = value1;
        word1 = load<U32>(value1, 0);
        word1 = load<U32>(word1, 36);
        reinterpret_cast<void(*)(U32)>(word1)(word0);
        return;
    done4:;
        value2 = value2 + 4u;
        word0 = value2;
    } while (word0 != value3);
done2:;
}

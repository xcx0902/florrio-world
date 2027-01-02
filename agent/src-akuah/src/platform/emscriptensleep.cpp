#include "functions.hpp"

// 原函式 6976
void emscriptensleep(U32) {
    abortapp();
    __builtin_trap();
}

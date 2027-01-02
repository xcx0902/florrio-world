#pragma once
#include "functions.hpp"

namespace inventory {
U32 translation(U32 cache, U32 scratch, U32 errorargs, U32 address, U32 length);
constexpr U32 kindcount = 5721065, sortedkinds = 5721066;
inline void drawtierstrip(U32 row, U32 layout) {
    for (U32 i = 0; i < 10; ++i) drawinventorycell(row + 8 + i * 952, layout);
}

inline void drawlistcell(U32 list, U32 index, U32 layout) {
    drawinventorycell(list + index * 960 + 16, layout);
}
}

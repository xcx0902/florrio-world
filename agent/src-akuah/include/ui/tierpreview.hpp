#pragma once
#include "renderer/localtransform.hpp"

namespace ui {
// 一次繪製八筆相鄰紀錄，裁切交由上層處理。
inline void drawtierpreview(U32 group, U32 scratch, U32 canvas, U32 tier, F32 x, F32 y) {
    constexpr U32 records = 6160, stride = 736;
    const U32 record = group + records + tier * stride;
    renderer::shiftlocal(canvas, x, y);
    const U32 spec = mobdefinition(load<U8>(record, 0));
    if (load<U8>(spec, 154) <= tier) drawgallerytile(record + 16, scratch + 1992);
    // 繪製回呼可能更換畫布，完成後要重新取得。
    renderer::shiftlocal<true>(load<U32>(scratch, 1880), x, y);
}
}

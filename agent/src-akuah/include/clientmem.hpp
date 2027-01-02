#pragma once
// 共用記憶體的位址與畫布欄位，單位為位元組。
namespace clientmem {
constexpr U32 worldactive = 5440332, worldbase = 5440336;
constexpr U32 activehead = 4648936, activecount = 4648932;
constexpr U32 previousframetime = 5716216, fallbackcanvas = 6241096;
constexpr U32 browserwidth = 4615897, browserheight = 4615967;
namespace canvasfield {
constexpr U32 a = 0, b = 4, c = 8, d = 12;
constexpr U32 translatex = 16, translatey = 20;
constexpr U32 dirty = 48, opacity = 168, id = 228;
}

// 保留原本的無號運算和顯式退棧時機，不假設所有分支都會正常返回。
INLINE U32 pushframe(U32 bytes) {
    const U32 base = stackptr - bytes;
    stackptr = base;
    return base;
}
INLINE void popframe(U32 base, U32 bytes) { stackptr = base + bytes; }
}

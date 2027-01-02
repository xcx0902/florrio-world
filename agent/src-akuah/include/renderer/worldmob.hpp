#pragma once
#include "functions.hpp"

namespace renderer {
// 世界怪物工廠只讀種類、稀有度與旗標，保留第四個位元組。

inline U32 worldmobrenderer(U32 mob, U32 frame) {
    const U32 cached = entities::mobview{mob}.renderer();
    if (cached) return cached;

    const U32 world = load<U32>(entities::mobview{mob}.owner(), 0);
    const U32 flag = load<U8>(world, 3) ? (load<U8>(load<U32>(world, 1388), 492) & 1u) : 0u;
    const U32 definition = mobdefinition(entities::mobview{mob}.kind());
    const U32 typeandrarity = load<U16>(mob, 12);
    store<U8>(frame, 10, flag);
    store<U16>(frame, 8, typeandrarity);
    const auto create = reinterpret_cast<U32(*)(U32)>(load<U32>(definition, 144));
    const U32 created = create(frame + 8u);

    // 兩次回呼都可能替換物件，呼叫後重新取得。
    const U32 displaced = entities::mobview{mob}.renderer();
    entities::mobview{mob}.setrenderer(created);
    if (!displaced) return created;
    const U32 release = load<U32>(load<U32>(displaced, 0), 4);
    reinterpret_cast<void(*)(U32)>(release)(displaced);
    return entities::mobview{mob}.renderer();
}

inline void drawworldmob(U32 mob, U32 canvas, F32 delta) {
    const U32 frame = stackptr - 16u;
    stackptr = frame;
    const U32 instance = worldmobrenderer(mob, frame);
    const U32 entity = entities::mobview{mob}.owner();
    const U32 draw = load<U32>(load<U32>(instance, 0), 36);
    reinterpret_cast<void(*)(U32, U32, U32, F32)>(draw)(instance, entity, canvas, delta);
    stackptr = frame + 16u;
}
}

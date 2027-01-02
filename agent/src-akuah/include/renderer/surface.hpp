#pragma once
#include "functions.hpp"

namespace renderer {
struct rgb {
    U8 red, green, blue;

    static INLINE F32 unit(U32 byte) { return F32(F64(byte) / 255.0); }
    static INLINE U8 mix(F32 source, F32 weight, U32 tint) {
        return U8(U32((weight * source + unit(tint)) * 255.0f));
    }
};

// 畫布位址指向共用記憶體，不把整個狀態複製到 C++ 堆疊。
struct surface {
    U32 base;
    INLINE U32 id() const { return load<U32>(base, 228); }
    INLINE void dirty() const { store<U8>(base, 48, 1); }

    INLINE void opacity(F64 factor) const {
        const F64 raw = load<F64>(base, 168) * factor;
        const F64 alpha = raw < 0 ? 0 : __builtin_wasm_min_f64(raw, 1.0);
        store<F64>(base, 168, alpha);
        setopacity(id(), F32(alpha));
    }

    INLINE void scale(F32 amount) const {
        dirty();
        const F32 y = load<F32>(base, 20);
        const F32 b = load<F32>(base, 4), d = load<F32>(base, 12);
        store<F32>(base, 20, y + (b * 0.0f + d * 0.0f));
        const F32 x = load<F32>(base, 16);
        const F32 a = load<F32>(base, 0), c = load<F32>(base, 8);
        store<F32>(base, 16, x + (a * 0.0f + c * 0.0f));
        store<F32>(base, 12, y * 0.0f + (b * 0.0f + amount * d));
        store<F32>(base, 8, x * 0.0f + (a * 0.0f + amount * c));
        store<F32>(base, 4, y * 0.0f + (b * amount + d * 0.0f));
        store<F32>(base, 0, x * 0.0f + (a * amount + c * 0.0f));
    }

    // 圖層備份包含 184 個位元組；還原時保留末端六個位元組。
    INLINE U32 save(U32 dest) const {
        savecanvas(id());
        return copymemory(dest, base, 184);
    }
    INLINE void restore(U32 saved) const {
        const surface restored{copymemory(base, saved, 178)};
        beginpath(restored.id());
        restorecanvas(restored.id());
    }
};
}

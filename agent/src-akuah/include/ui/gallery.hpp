#pragma once
#include "ui/tierpreview.hpp"

namespace ui {
struct gallery {
    U32 group, scratch;

    INLINE U32 layout() const { return scratch + 1856; }
    INLINE U32 canvas() const { return load<U32>(scratch, 1880); }
    INLINE U32 alignment() const { return load<U32>(group, 12052); }

    INLINE bool revealed() const {
        const U32 spec = mobdefinition(load<U8>(group, 0));
        const U32 first = load<U8>(spec, 154);
        for (U32 tier = first; tier < 8; ++tier) {
            const U8 kind = load<U8>(group, 0);
            store<U8>(scratch, 1993, tier);
            store<U8>(scratch, 1992, kind);
            store<U16>(scratch, 14, load<U16>(scratch, 1992));
            if (mobvisible(scratch + 14)) return true;
        }
        return false;
    }

    static INLINE F32 align(U32 mode, F32 space, F32 height) {
        if (mode == 1) return space * 0.5f - height * 0.5f;
        if (mode == 2) return space - height;
        return 0;
    }

    // 邊界剛好相接仍算可見。不要以取反的 <= 取代，非數值的比較結果不同。
    INLINE bool intersects(U32 clip, F32 x, F32 y, F32 width, F32 height) const {
        const F32 left = load<F32>(clip, 0);
        if (left > x + width || left + load<F32>(clip, 8) < x) return false;
        const F32 top = load<F32>(clip, 4);
        if (top > y + height || top + load<F32>(clip, 12) < y) return false;
        return true;
    }

    INLINE bool place(U32 cell, F32 x, F32 y, F32 width, F32 height) const {
        // 配置紀錄前 44 個位元組包含裁切範圍與畫布，複製時略過尾端填補區。
        const U32 parent = layout(), temp = scratch + 1944, result = scratch + 1992;
        store<U32>(temp, 40, load<U32>(parent, 40));
        for (U32 pos = 40; pos; pos -= 8)
            store<U64>(temp, pos - 8, load<U64>(parent, pos - 8));
        store<U64>(temp, 8, load<U64>(cell, 8));
        store<U64>(temp, 0, load<U64>(cell, 0));
        const F32 limitx = load<F32>(cell, 0), limity = load<F32>(cell, 4);
        const F32 dx = load<F32>(parent, 44), dy = load<F32>(parent, 48);
        const U32 flags = load<U32>(parent, 60);
        store<U32>(result, 40, load<U32>(temp, 40));
        for (U32 pos = 40; pos > 8; pos -= 8)
            store<U64>(result, pos - 8, load<U64>(temp, pos - 8));
        store<U32>(result, 60, flags);
        const F32 top = y + dy, left = x + dx;
        store<F32>(result, 48, top);
        store<F32>(result, 44, left);
        store<U64>(result, 0, load<U64>(temp, 0));
        const F32 h = limity > height ? height : limity;
        const F32 w = limitx > width ? width : limitx;
        store<F32>(result, 56, h);
        store<F32>(result, 52, w);
        return intersects(result + 28, left, top, w, h);
    }

    INLINE void divider(F32 right, F32 space, U32 mode) const {
        const F32 width = load<F32>(group, 12416);
        const F32 x = right - width;
        const F32 height = load<F32>(group, 12420);
        const F32 y = align(mode, space, height);
        const F32 left = load<F32>(scratch, 1884);
        const F32 px = x + load<F32>(scratch, 1900);
        const F32 line = load<F32>(group, 12400);
        if (left > px + (width < line ? width : line)) return;
        if (left + load<F32>(scratch, 1892) < px) return;
        const F32 top = load<F32>(scratch, 1888);
        const F32 py = y + load<F32>(scratch, 1904);
        const F32 limit = load<F32>(group, 12404);
        if (top > py + (limit > height ? height : limit)) return;
        if (top + load<F32>(scratch, 1896) < py) return;

        const U32 target = canvas();
        renderer::shiftlocal(target, x, y);
        store<U8>(scratch, 12, 61);
        store<U16>(scratch, 10, 44721);
        store<U8>(scratch, 1994, 61);
        store<U16>(scratch, 1992, 44721);
        setstrokecolor(target, scratch + 10);
        store<F32>(target, 60, 10.0f);
        setlinewidth(load<U32>(target, 228), 10.0f);
        if (load<U32>(target, 52) != 1) {
            store<U32>(target, 52, 1);
            setlinecap(load<U32>(target, 228), 1);
        }
        beginpath(load<U32>(target, 228));
        applytransform(target);
        movepath(load<U32>(target, 228), 10.0f, 35.0f);
        applytransform(target);
        linepath(load<U32>(target, 228), line - 10.0f, 35.0f);
        applytransform(target);
        strokepath(load<U32>(target, 228));
        renderer::shiftlocal<true>(canvas(), x, y);
    }

    INLINE void tiers() const {
        measuregallerytiers(scratch + 1992, group + 6152, layout());
        const U32 target = canvas();
        store<U64>(scratch, 1936, load<U64>(target, 16));
        store<U64>(scratch, 1928, load<U64>(target, 8));
        store<U64>(scratch, 1920, load<U64>(target, 0));
        F32 right = load<F32>(group, 12056);
        F32 width = load<F32>(group, 12096);
        const F32 height = load<F32>(group, 12060);
        U32 mode = alignment();
        for (U32 i = 0; i < 8; ++i) {
            const U32 cell = group + 12080 + i * 40;
            if (i) width = load<F32>(cell, 16);
            right -= width;
            const F32 h = load<F32>(cell, 20);
            const F32 y = align(mode, height, h);
            if (!place(cell, right, y, width, h)) continue;
            drawtierpreview(group, scratch, i ? canvas() : target, 7 - i, right, y);
            mode = alignment();
        }
        divider(right, height, mode);
        store<U64>(target, 0, load<U64>(scratch, 1920));
        store<U64>(target, 16, load<U64>(scratch, 1936));
        store<U64>(target, 8, load<U64>(scratch, 1928));
        store<U8>(target, 48, 1);
    }

    INLINE void rows() const {
        const U32 first = group + 32, cursor = scratch + 1944;
        measuregalleryrows(scratch + 1992, first, layout());
        const U32 target = canvas();
        store<U64>(scratch, 2000, load<U64>(target, 8));
        store<U64>(scratch, 2008, load<U64>(target, 16));
        store<U64>(scratch, 1992, load<U64>(target, 0));
        store<F32>(scratch, 1920, load<F32>(group, 5804));
        store<F32>(scratch, 2060, load<F32>(group, 5800));
        store<U32>(scratch, 2056, ~0u);
        store<U32>(cursor, 12, first);
        store<U32>(cursor, 4, group + 5800);
        store<U32>(cursor, 20, layout());
        store<U32>(cursor, 16, scratch + 1920);
        store<U32>(cursor, 8, scratch + 2060);
        store<U32>(cursor, 0, scratch + 2056);
        for (U32 i = 8; i; --i) layoutpreview(cursor, first + (i - 1) * 720);
        store<U64>(target, 16, load<U64>(scratch, 2008));
        store<U64>(target, 8, load<U64>(scratch, 2000));
        store<U64>(target, 0, load<U64>(scratch, 1992));
        store<U8>(target, 48, 1);
    }

    INLINE void draw() const {
        if (!revealed()) return;
        const U32 spec = mobdefinition(load<U8>(group, 16));
        if (load<U8>(spec, 154)) tiers();
        else rows();
    }
};
}

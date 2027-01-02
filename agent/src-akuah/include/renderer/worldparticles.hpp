#pragma once
#include "functions.hpp"
#include "renderer/radius.hpp"

namespace renderer::worldparticles {
// 兩條粒子串列每筆 48 位元組，玩家與樣式使用不同的位移檢查。

template<bool playerlist>
inline U32 particleslot(U32 owner, U32 count, U32 capacity) {
    const U32 next = count + 1u;
    const U32 database = playerlist ? owner + 25228u : owner;
    constexpr U32 dataoffset = playerlist ? 0u : 328u;
    if (capacity >= next) return load<U32>(database, dataoffset) + count * 48u;

    U32 grown = capacity ? capacity << 1 : 1u;
    while (grown < next) grown <<= 1;
    const U32 old = load<U32>(database, dataoffset);
    const U32 buffer = allocblock(grown * 48u);
    const U32 copied = copymemory(buffer, old, count * 48u);
    freeblock(old);
    store<U32>(database, dataoffset, copied);
    store<U32>(owner, playerlist ? 25224u : 324u, grown);
    return buffer + count * 48u;
}

inline F64 sampleworldx(U32 transform) {
    if (load<U8>(transform, 352)) return load<F64>(transform, 360);
    mathusers452(transform);
    const F64 x = load<F64>(transform, 360);
    // 先取橫座標，必要時再更新縱座標。
    if (!load<U8>(transform, 352)) mathusers452(transform);
    return x;
}

inline void emitlivingplayerparticles(U32 player) {
    if (!(load<U8>(player, 21) & 24u)) return;
    constexpr F64 turn = 6.283185307179586;
    for (;;) {
        const F64 now = clockms();
        const F64 due = load<F64>(player, 400);
        if (now < due) return;
        const U32 health = load<U32>(load<U32>(player, 0), 64);
        if (!load<U8>(health, 12)) return;
        const F64 sampled = clockms();
        const F64 next = due + 50.0;
        store<F64>(player, 400, next < sampled ? sampled : next);

        const F32 radius = scaledradius(load<U32>(load<U32>(player, 0), 76));
        const F64 direction = F64(owners425(0.0f, 1.0f)) * turn;
        const F64 born = clockms();
        const U32 color = load<U32>(player, 20) & 4096u ? 0u : 0xffffffu;
        const F64 rotation = F64(owners425(0.0f, 1.0f)) * turn;
        const U32 transform = load<U32>(load<U32>(player, 0), 84);
        const F64 worldx = sampleworldx(transform);
        const F32 angle = F32(rotation);
        const F64 worldy = load<F64>(transform, 368);
        const F32 size = owners425(4.0f, 6.0f);
        const F32 variation = owners425(0.0f, 1.0f);
        const F32 sine = sinef(F32(direction));
        const F32 magnitude = F32(F64(radius) * 1.2 * (F64(variation) * 0.7 + 0.3));
        const F32 dy = sine * magnitude;
        const F32 cosine = cosinef(F32(direction));
        const F32 dx = cosine * magnitude;
        const F32 y = F32(worldy + F64(radius * sine));
        const F32 x = F32(worldx + F64(radius * cosine));

        const U32 world = load<U32>(load<U32>(player, 0), 0);
        const U32 owner = load<U32>(world, 1388);
        const U32 capacity = load<U32>(owner + 25224u, 0);
        const U32 count = load<U32>(owner + 25220u, 0);
        const U32 slot = particleslot<true>(owner, count, capacity);
        store<F64>(slot, 40, born);
        store<U32>(slot, 32, 1140457472u); // 500.0f
        store<F32>(slot, 28, angle);
        store<F32>(slot, 24, size);
        store<U32>(slot, 20, 1065353216u); // 1.0f
        store<F32>(slot, 16, dy);
        store<F32>(slot, 12, dx);
        store<F32>(slot, 8, y);
        store<F32>(slot, 4, x);
        store<U8>(slot, 3, 1);
        store<U8>(slot, 2, color);
        store<U8>(slot, 1, color >> 8);
        store<U8>(slot, 0, color >> 16);
        store<U32>(owner, 25220, count + 1u);
    }
}

inline void updatestyleparticles(U32 view, U32 style, U32 radiuscomponent, U32 transform, U32 state) {
    if (radiuscomponent && !load<U8>(style, 24) && load<U8>(style, 25) != state) {
        const F32 radius = scaledradius(radiuscomponent);
        const F64 worldx = sampleworldx(transform);
        const F64 worldy = load<F64>(transform, 368);
        constexpr F64 turn = 6.283185307179586;
        for (U32 i = 0; i != 15u; ++i) {
            const F64 born = clockms();
            const F64 factor = F64(owners425(0.0f, 1.0f)) * 0.7 + 0.3;
            const F32 direction = F32(F64(i) * turn / 15.0);
            // 兩軸分別捨入後再縮放。
            const F32 sine = sinef(direction);
            const F32 dy = F32(factor * F64(radius * F32(F64(sine) * 1.2)));
            const F32 cosine = cosinef(direction);
            const F32 dx = F32(factor * F64(radius * F32(F64(cosine) * 1.2)));
            const F32 sizesample = owners425(0.0f, 1.0f);
            const F32 rotation = owners425(0.0f, 1.0f);
            const F32 lifetime = owners425(0.0f, 1.0f) * 1000.0f + 1000.0f;
            const F32 angle = F32(F64(rotation) * turn);
            const F32 size = F32((F64(sizesample) * 0.5 + 0.5) * F64(radius) * 0.15);
            const F32 y = F32(worldy + F64(radius * sine));
            const F32 x = F32(worldx + F64(radius * cosine));

            const U32 capacity = load<U32>(view, 324);
            const U32 count = load<U32>(view, 320);
            const U32 slot = particleslot<false>(view, count, capacity);
            store<F64>(slot, 40, born);
            store<F32>(slot, 32, lifetime);
            store<F32>(slot, 28, angle);
            store<F32>(slot, 24, size);
            store<U32>(slot, 20, 1036831949u); // 0.1f
            store<F32>(slot, 16, dy);
            store<F32>(slot, 12, dx);
            store<F32>(slot, 8, y);
            store<F32>(slot, 4, x);
            store<U32>(slot, 0, 3032681u);
            store<U32>(view, 320, count + 1u);
        }
    }
    store<U8>(style, 25, state);
}
}

#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 710
U32 makemobantsandtermites(U32 descriptor) {
    const U32 allocatedblock = newblock(24u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4432576u);
    return allocatedblock;
}

// 原函式 857
U32 makemobcentipede(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4432928u);
    return allocatedblock;
}

// 原函式 1094
U32 makemobbeetle(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4432704u);
    store<U64>(allocatedblock, 24, 0ull);
    return allocatedblock;
}

// 原函式 1286
U32 makemobhornetsandwasps(U32 descriptor) {
    const U32 allocatedblock = newblock(12u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4432768u);
    return allocatedblock;
}

// 原函式 1609
U32 makemobinsecteggs(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4434524u);
    return allocatedblock;
}

// 原函式 1610
U32 makemobspider(U32 descriptor) {
    const U32 allocatedblock = newblock(48u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 44, 0u);
    store<U64>(allocatedblock, 36, 0ull);
    store<U8>(allocatedblock, 32, 0u);
    store<U32>(allocatedblock, 0, 4433056u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U64>(allocatedblock, 16, 0ull);
    store<U8>(allocatedblock, 24, 0u);
    return allocatedblock;
}

// 原函式 1611
U32 makemobinsectnests(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4432640u);
    return allocatedblock;
}

// 原函式 1612
U32 makemobladybug(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4432448u);
    return allocatedblock;
}

// 原函式 2554
U32 makemobfirefly(U32 descriptor) {
    const U32 allocatedblock = newblock(24u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4435036u);
    return allocatedblock;
}

// 原函式 2555
U32 makemobleafbug(U32 descriptor) {
    const U32 allocatedblock = newblock(48u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 36, 0ull);
    store<U8>(allocatedblock, 32, 0u);
    store<U32>(allocatedblock, 0, 4434652u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U64>(allocatedblock, 16, 0ull);
    store<U8>(allocatedblock, 24, 0u);
    return allocatedblock;
}

// 原函式 2556
U32 makemobleech(U32 descriptor) {
    const U32 allocatedblock = newblock(24u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4434396u);
    return allocatedblock;
}

// 原函式 2557
U32 makemobcrab(U32 descriptor) {
    const U32 allocatedblock = newblock(48u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 44, 0u);
    store<U64>(allocatedblock, 36, 0ull);
    store<U8>(allocatedblock, 32, 0u);
    store<U8>(allocatedblock, 24, 0u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4434088u);
    return allocatedblock;
}

// 原函式 7752
U32 makemobcrystal(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4436020u);
    return allocatedblock;
}

// 原函式 7753
U32 makemobghost(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435944u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7754
U32 makemobgarbage(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4435880u);
    return allocatedblock;
}

// 原函式 7756
U32 makemobsilverfish(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 28, 0u);
    store<U8>(allocatedblock, 24, 0u);
    store<U8>(allocatedblock, 16, 0u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435816u);
    return allocatedblock;
}

// 原函式 7757
U32 makemobtomb(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4435752u);
    return allocatedblock;
}

// 原函式 7758
U32 makemobbarrel(U32 descriptor) {
    const U32 allocatedblock = newblock(16u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U8>(allocatedblock, 12, 0u);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4435688u);
    return allocatedblock;
}

// 原函式 7759
U32 makemobassembler(U32 descriptor) {
    F32 value2 = 0;
    const U32 allocatedblock = newblock(48u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4435624u);
    value2 = owners425(-6.2831854820251465f, 6.2831854820251465f);
    store<U32>(allocatedblock, 20, 0u);
    store<F32>(allocatedblock, 16, value2);
    store<F64>(allocatedblock, 24, clockms());
    value2 = owners425(-6.2831854820251465f, 6.2831854820251465f);
    store<U32>(allocatedblock, 36, 0u);
    store<F32>(allocatedblock, 32, value2);
    store<F64>(allocatedblock, 40, clockms());
    return allocatedblock;
}

// 原函式 7760
U32 makemobmechaflower(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435560u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7761
U32 makemobwormguts(U32 descriptor) {
    const U32 allocatedblock = newblock(16u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435496u);
    return allocatedblock;
}

// 原函式 7762
U32 makemobworm(U32 descriptor) {
    const U32 allocatedblock = newblock(128u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435432u);
    const F64 time_ms = clockms();
    store<U32>(allocatedblock, 24, 1065353216u);
    store<F64>(allocatedblock, 16, time_ms);
    const F64 time_ms2 = clockms();
    store<U32>(allocatedblock, 124, 0u);
    store<U8>(allocatedblock, 40, 0u);
    store<F64>(allocatedblock, 32, time_ms2);
    return allocatedblock;
}

// 原函式 7763
U32 makemobtitan(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435368u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7764
U32 makemoboracle(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435304u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7765
U32 makemobgambler(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435228u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7767
U32 makemobtrader(U32 descriptor) {
    const U32 allocatedblock = newblock(144u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435164u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 136, 0u);
    store<U8>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 80, 0u);
    store<U8>(allocatedblock, 72, 1u);
    return allocatedblock;
}

// 原函式 7768
U32 makemobdummy(U32 descriptor) {
    const U32 allocatedblock = newblock(136u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4435100u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 32, 0ull);
    store<U64>(allocatedblock, 40, 0ull);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 56, 0ull);
    store<U32>(allocatedblock, 128, 0u);
    store<U8>(allocatedblock, 120, 0u);
    store<U8>(allocatedblock, 72, 0u);
    store<U8>((allocatedblock + 64u), 0u, 1u);
    return allocatedblock;
}

// 原函式 7769
U32 makemobmoth(U32 descriptor) {
    const U32 allocatedblock = newblock(24u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 16, 0u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4434972u);
    return allocatedblock;
}

// 原函式 7770
U32 makemobroach(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4434908u);
    return allocatedblock;
}

// 原函式 7771
U32 makemobbush(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4434844u);
    return allocatedblock;
}

// 原函式 7772
U32 makemobtermiteovermind(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 28, 0u);
    store<U16>(allocatedblock, 24, 0u);
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4434780u);
    return allocatedblock;
}

// 原函式 7773
U32 makemobmantis(U32 descriptor) {
    const U32 allocatedblock = newblock(40u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 28, 0ull);
    store<U8>(allocatedblock, 24, 0u);
    store<U8>(allocatedblock, 16, 0u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4434716u);
    return allocatedblock;
}

// 原函式 7774
U32 makemobfly(U32 descriptor) {
    const U32 allocatedblock = newblock(24u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 16, 0ull);
    store<U32>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4434588u);
    return allocatedblock;
}

// 原函式 7775
U32 makemobdandelion(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4434460u);
    return allocatedblock;
}

// 原函式 7776
U32 makemobsponge(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4434320u);
    return allocatedblock;
}

// 原函式 7777
U32 makemobdigger(U32 descriptor) {
    const U32 allocatedblock = newblock(56u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U8>(allocatedblock, 48, 1u);
    store<U64>(allocatedblock, 40, 0ull);
    store<U32>(allocatedblock, 32, 1084227584u);
    store<U64>(allocatedblock, 24, 0ull);
    store<U64>(allocatedblock, 16, 1084227584ull);
    store<U64>(allocatedblock, 8, 1065353216ull);
    store<U32>(allocatedblock, 0, 4434256u);
    return allocatedblock;
}

// 原函式 7778
U32 makemobjellyfish(U32 descriptor) {
    const U32 allocatedblock = newblock(16u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4434192u);
    return allocatedblock;
}

// 原函式 7779
U32 makemobstarfish(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 12, 0ull);
    store<U32>(allocatedblock, 8, 5u);
    store<U32>(allocatedblock, 0, 4433460u);
    store<U64>(allocatedblock, 20, 0ull);
    store<U32>(allocatedblock, 28, 0u);
    return allocatedblock;
}

// 原函式 7780
U32 makemobshell(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4433396u);
    return allocatedblock;
}

// 原函式 7781
U32 makemobbumblebee(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4433332u);
    return allocatedblock;
}

// 原函式 7783
U32 makemobbubble(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4433268u);
    return allocatedblock;
}

// 原函式 7784
U32 makemobsandstorm(U32 descriptor) {
    const U32 allocatedblock = newblock(16u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 8, 0ull);
    store<U32>(allocatedblock, 0, 4433204u);
    return allocatedblock;
}

// 原函式 7785
U32 makemobscorpion(U32 descriptor) {
    const U32 allocatedblock = newblock(48u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U64>(allocatedblock, 36, 0ull);
    store<U8>(allocatedblock, 32, 0u);
    store<U32>(allocatedblock, 0, 4433120u);
    store<U64>(allocatedblock, 8, 0ull);
    store<U64>(allocatedblock, 16, 0ull);
    store<U8>(allocatedblock, 24, 0u);
    return allocatedblock;
}

// 原函式 7786
U32 makemobsquare(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4432992u);
    return allocatedblock;
}

// 原函式 7788
U32 makemobbee(U32 descriptor) {
    const U32 allocatedblock = newblock(8u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U32>(allocatedblock, 0, 4432512u);
    return allocatedblock;
}

// 原函式 7789
U32 makemobcactus(U32 descriptor) {
    const U32 allocatedblock = newblock(872u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U8>(allocatedblock, 868, 0u);
    store<U8>(allocatedblock, 440, 0u);
    store<U8>(allocatedblock, 436, 0u);
    store<U8>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4432364u);
    return allocatedblock;
}

// 原函式 7790
U32 makemobrock(U32 descriptor) {
    const U32 allocatedblock = newblock(872u);
    store<U8>(allocatedblock, 6, U32(load<U8>(descriptor, 2)));
    store<U16>(allocatedblock, 4, U32(load<U16>(descriptor, 0)));
    store<U8>(allocatedblock, 868, 0u);
    store<U8>(allocatedblock, 440, 0u);
    store<U8>(allocatedblock, 436, 0u);
    store<U8>(allocatedblock, 8, 0u);
    store<U32>(allocatedblock, 0, 4432300u);
    return allocatedblock;
}

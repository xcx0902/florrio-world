#include "functions.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 2273
U32 makepetalwebandelectricweb(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4525608u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3830
U32 makepetalchampioncrown(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4545100u);
    return allocatedblock;
}

// 原函式 3836
U32 makepetalsplitter(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4544544u);
    return allocatedblock;
}

// 原函式 3837
U32 makepetalgoggles(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4544724u);
    return allocatedblock;
}

// 原函式 3841
U32 makepetalbean(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4544904u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3844
U32 makepetaldeadleaf(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 16.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock, 0, 4544348u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 3849
U32 makepetalclay(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(920u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4543564u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U8>(allocatedblock, 916, 0u);
    store<U8>(allocatedblock, 60, 0u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 3854
U32 makepetaldust(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(492u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406883172352ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4543760u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 13.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U8>(allocatedblock, 488, 0u);
    store<U8>(allocatedblock, 60, 0u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 3859
U32 makepetalbroccoli(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4543956u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3860
U32 makepetallentil(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4544152u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 13.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3865
U32 makepetalsawblade(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1101004800u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4543368u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 25.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 40.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3871
U32 makepetalsacrifice(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4543188u);
    return allocatedblock;
}

// 原函式 3875
U32 makepetaltotem(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4542796u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, (F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586))));
    return allocatedblock;
}

// 原函式 3882
U32 makepetaltriangle(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4542992u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, (F32((F64(owners425(0.0f, 1.0f)) * 6.283185307179586))));
    return allocatedblock;
}

// 原函式 3888
U32 makepetalpharaohcrown(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4542616u);
    return allocatedblock;
}

// 原函式 3892
U32 makepetalbandage(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4542436u);
    return allocatedblock;
}

// 原函式 3897
U32 makepetallaser(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4541872u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    return allocatedblock;
}

// 原函式 3903
U32 makepetaldomino(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4542068u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 16.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3908
U32 makepetalmechaantennae(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4541692u);
    return allocatedblock;
}

// 原函式 3912
U32 makepetalmonstera(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4541496u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 75.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3920
U32 makepetalcog(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4541300u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 13.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 19.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3925
U32 makepetalgoldenleaf(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 16.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock, 0, 4541104u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 3934
U32 makepetalwax(U32 descriptor) {
    U32 value2 = 0, word1, word4;
    F64 value3 = 0;
    const U32 allocatedblock = newblock(56u);
    value2 = U32(load<U8>(descriptor, 1));
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 0, 4540908u);
    store<F32>(allocatedblock, 32, (F32(S32(U32(U32(U32(U32(value2 < 8u) ? value2 : 8u) * 30u) + 30u)))));
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    word4 = load<U8>(allocatedblock, 28);
    value3 = load<F64>((word1 + (word4 ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value3 * 1000.0))));
    store<F32>(allocatedblock, 36, (F32((value3 * 0.0))));
    return allocatedblock;
}

// 原函式 3940
U32 makepetalmechamissile(U32 descriptor) {
    U32 value2 = 0, value3 = 0, value4 = 0, word0, word1;
    U32 word3;
    F64 value5 = 0;
    const U32 allocatedblock = newblock(192u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    value2 = load<U32>(descriptor, 24);
    store<U32>(allocatedblock, 28, value2);
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1093664768u);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U8>(allocatedblock, 60, 11u);
    store<U32>(allocatedblock, 56, 4432908u);
    store<U32>(allocatedblock, 0, 4540712u);
    store<U64>(allocatedblock, 72, 0ull);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value5 = load<F64>((word1 + ((value2 & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value5 + value5))));
    store<F32>(allocatedblock, 36, (F32((value5 * 35.0))));
    value3 = allocatedblock + 80u;
    descriptor = 19780503u;
    value2 = 0u;
    do {
        word3 = descriptor;
        descriptor = udiv(descriptor, 53668u);
        value4 = (word3 + (descriptor * 4294913628u)) * 40014u;
        descriptor = descriptor * 12211u;
        descriptor = U32(U32(value4 < descriptor) ? 2147483563u : 0u) + (value4 - descriptor);
        store<U32>((value3 + (value2 << 2)), 0u, (descriptor & 16777215u));
        ++value2;
        word0 = value2;
    } while (word0 != 24u);
    store<U64>(allocatedblock, 180, 0ull);
    store<U32>(allocatedblock, 176, U32(!load<U32>(allocatedblock, 172)));
    return allocatedblock;
}

// 原函式 3951
U32 makepetalmjolnir(U32 descriptor) {
    U32 word1;
    U32 allocatedblock;
    F32 value2 = 0;
    if (U32(load<U8>(descriptor, 1)) != 9u) {
        allocatedblock = newblock(920u);
        store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
        store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
        store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
        descriptor = load<U32>(descriptor, 24);
        store<U8>(allocatedblock, 54, 255u);
        store<U16>(allocatedblock, 52, 65535u);
        store<U64>(allocatedblock, 44, 4764808406882189312ull);
        store<U32>(allocatedblock, 32, 1088421888u);
        store<U32>(allocatedblock, 28, descriptor);
        store<U8>(allocatedblock, 912, 0u);
        store<U8>(allocatedblock, 56, 0u);
        store<U32>(allocatedblock, 0, 4540320u);
        word1 = U32(load<U8>(allocatedblock, 5)) << 3;
        value2 = F32((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)));
        store<F32>(allocatedblock, 40, value2);
        store<F32>(allocatedblock, 36, value2);
        store<F32>(allocatedblock, 916, owners425(0.0f, 6.2831854820251465f));
        return allocatedblock;
    }
    const U32 allocatedblock2 = newblock(64u);
    store<U64>(allocatedblock2, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock2, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock2, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock2, 54, 255u);
    store<U16>(allocatedblock2, 52, 65535u);
    store<U64>(allocatedblock2, 44, 4792392954596032512ull);
    store<U32>(allocatedblock2, 32, 1102577664u);
    store<U32>(allocatedblock2, 28, descriptor);
    store<U32>(allocatedblock2, 0, 4540516u);
    word1 = U32(load<U8>(allocatedblock2, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 50.0));
    store<F32>(allocatedblock2, 40, value2);
    store<F32>(allocatedblock2, 36, value2);
    value2 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock2, 60, 0u);
    store<F32>(allocatedblock2, 56, value2);
    return allocatedblock2;
}

// 原函式 3961
U32 makepetalmimic(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4540140u);
    return allocatedblock;
}

// 原函式 3966
U32 makepetalcoral(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4539552u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 11.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3970
U32 makepetalmagicbubble(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4539748u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 0.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 3979
U32 makepetalnazar(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4539944u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3982
U32 makepetalmagicstick(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1103626240u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4539356u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 3992
U32 makepetalmagicmissile(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4539160u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 + value2))));
    store<F32>(allocatedblock, 36, (F32((value2 * 35.0))));
    return allocatedblock;
}

// 原函式 4001
U32 makepetalmagiceye(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4538980u);
    return allocatedblock;
}

// 原函式 4002
U32 makepetalorb(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 245u);
    store<U16>(allocatedblock, 52, 58178u);
    store<U64>(allocatedblock, 44, 4764808406867378176ull);
    store<U32>(allocatedblock, 32, 1091567616u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4537804u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 25.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    return allocatedblock;
}

// 原函式 4005
U32 makepetalblueberries(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 245u);
    store<U16>(allocatedblock, 52, 58178u);
    store<U64>(allocatedblock, 44, 13799029261476036608ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4538000u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 20.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 120.0))));
    return allocatedblock;
}

// 原函式 4009
U32 makepetalmagiccotton(U32 descriptor) {
    U32 value2 = 0, value3 = 0;
    F32 value4 = 0;
    F64 value5 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    value2 = U32(load<U8>(allocatedblock, 5)) << 3;
    value3 = value2 + 4422848u;
    descriptor = descriptor & 255u;
    store<F32>(allocatedblock, 36, (F32(((load<F64>((descriptor ? value3 : (value2 + 4422688u)), 0u)) * 0.0))));
    value4 = owners425(0.0f, 6.2831854820251465f);
    value5 = load<F64>((descriptor ? value3 : (value2 + 4422768u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value5 + value5))));
    store<F32>(allocatedblock, 56, value4);
    store<U32>(allocatedblock, 0, 4538196u);
    return allocatedblock;
}

// 原函式 4014
U32 makepetalmagicstinger(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4538392u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 100.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4025
U32 makepetalmagicleaf(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 16.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock, 0, 4538588u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 4036
U32 makepetalmagiccactus(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4538784u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 7.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4048
U32 makepetalcorruption(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4537624u);
    return allocatedblock;
}

// 原函式 4059
U32 makepetalprivet(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 74u);
    store<U16>(allocatedblock, 52, 9797u);
    store<U64>(allocatedblock, 44, 4764808406882844672ull);
    store<U32>(allocatedblock, 32, 1086324736u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4537232u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 0.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4070
U32 makepetalglass(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(920u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U16>(allocatedblock, 461, 0u);
    store<U32>(allocatedblock, 440, 32u);
    store<U32>(allocatedblock, 432, (allocatedblock + 368u));
    store<U32>(allocatedblock, 364, 64u);
    store<U32>(allocatedblock, 356, (allocatedblock + 324u));
    store<U32>(allocatedblock, 320, 64u);
    store<U32>(allocatedblock, 312, (allocatedblock + 56u));
    store<U32>(allocatedblock, 52, 16777215u);
    store<U32>(allocatedblock, 0, 4537428u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 22.0))));
    store<U8>(allocatedblock, 460, 0u);
    store<U64>(allocatedblock, 452, 18446744069414584320ull);
    store<U16>(allocatedblock, 444, 0u);
    store<U32>(allocatedblock, 436, 0u);
    store<U32>(allocatedblock, 360, 0u);
    store<U32>(allocatedblock, 316, 0u);
    store<U32>(allocatedblock, 448, 4u);
    store<U32>(allocatedblock, 740, (allocatedblock + 484u));
    store<U32>(allocatedblock, 748, 64u);
    store<U32>(allocatedblock, 784, (allocatedblock + 752u));
    store<U32>(allocatedblock, 792, 64u);
    store<U32>(allocatedblock, 860, (allocatedblock + 796u));
    store<U32>(allocatedblock, 868, 32u);
    store<U16>(allocatedblock, 889, 0u);
    store<U8>(allocatedblock, 480, 0u);
    store<U8>(allocatedblock, 476, 0u);
    store<U8>(allocatedblock, 472, 0u);
    store<U8>(allocatedblock, 464, 0u);
    store<U8>(allocatedblock, 888, 0u);
    store<U64>(allocatedblock, 880, 18446744069414584320ull);
    store<U16>(allocatedblock, 872, 0u);
    store<U32>(allocatedblock, 864, 0u);
    store<U32>(allocatedblock, 788, 0u);
    store<U32>(allocatedblock, 744, 0u);
    store<U8>(allocatedblock, 892, 0u);
    store<U8>(allocatedblock, 900, 0u);
    store<U8>(allocatedblock, 904, 0u);
    store<U8>(allocatedblock, 908, 0u);
    store<U32>(allocatedblock, 876, 4u);
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock, 916, 0u);
    store<F32>(allocatedblock, 912, value3);
    return allocatedblock;
}

// 原函式 4081
U32 makepetalmoon(U32 descriptor) {
    U32 value2 = 0, word1, word4;
    F64 value3 = 0;
    F32 value4 = 0;
    const U32 allocatedblock = newblock(920u);
    value2 = U32(load<U8>(descriptor, 1));
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 0, 4537036u);
    store<F32>(allocatedblock, 32, (F32(((F64(U32(U32(U32(value2 < 8u) ? value2 : 8u) + 1u))) * 28.5714286))));
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    word4 = load<U8>(allocatedblock, 28);
    value3 = load<F64>((word1 + (word4 ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value3 * 5000.0))));
    store<F32>(allocatedblock, 36, (F32((value3 * 3.0))));
    value4 = owners425(0.0f, 6.2831854820251465f);
    store<U8>(allocatedblock, 470, 0u);
    store<U32>(allocatedblock, 440, (allocatedblock + 376u));
    store<U32>(allocatedblock, 364, (allocatedblock + 332u));
    store<U32>(allocatedblock, 320, (allocatedblock + 64u));
    store<U8>(allocatedblock, 60, 0u);
    store<F32>(allocatedblock, 56, value4);
    store<U16>(allocatedblock, 468, 0u);
    store<U32>(allocatedblock, 464, 4294967295u);
    store<U16>(allocatedblock, 452, 0u);
    store<U64>(allocatedblock, 444, 137438953472ull);
    store<U64>(allocatedblock, 368, 274877906944ull);
    store<U64>(allocatedblock, 324, 274877906944ull);
    store<U16>(allocatedblock, 897, 0u);
    store<U32>(allocatedblock, 876, 32u);
    store<U32>(allocatedblock, 868, (allocatedblock + 804u));
    store<U32>(allocatedblock, 800, 64u);
    store<U32>(allocatedblock, 792, (allocatedblock + 760u));
    store<U32>(allocatedblock, 756, 64u);
    store<U32>(allocatedblock, 748, (allocatedblock + 492u));
    store<U8>(allocatedblock, 488, 0u);
    store<U8>(allocatedblock, 484, 0u);
    store<U8>(allocatedblock, 480, 0u);
    store<U8>(allocatedblock, 472, 0u);
    store<U64>(allocatedblock, 456, 4ull);
    store<U8>(allocatedblock, 896, 0u);
    store<U64>(allocatedblock, 888, 18446744069414584320ull);
    store<U16>(allocatedblock, 880, 0u);
    store<U32>(allocatedblock, 872, 0u);
    store<U32>(allocatedblock, 796, 0u);
    store<U32>(allocatedblock, 752, 0u);
    store<U32>(allocatedblock, 884, 4u);
    store<U8>(allocatedblock, 916, 0u);
    store<U8>(allocatedblock, 912, 0u);
    store<U8>(allocatedblock, 908, 0u);
    store<U8>(allocatedblock, 900, 0u);
    return allocatedblock;
}

// 原函式 4092
U32 makepetalcard(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4536840u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4103
U32 makepetalchip(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4536580u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, F32(value2));
    store<F32>(allocatedblock, 36, (F32((value2 * 7.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4114
U32 makepetaldisc(U32 descriptor) {
    const U32 allocatedblock = newblock(80u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U8>(allocatedblock, 72, 1u);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 56, 1084227584u);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 40, 1084227584ull);
    store<U64>(allocatedblock, 32, 1065353216ull);
    store<U32>(allocatedblock, 0, 4536008u);
    return allocatedblock;
}

// 原函式 4125
U32 makepetalshovel(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4536188u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4136
U32 makepetalcoin(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4536384u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4147
U32 makepetalcompass(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(72u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4535812u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 40.0))));
    store<F64>(allocatedblock, 56, clockms());
    store<F32>(allocatedblock, 64, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4159
U32 makepetalorange(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4531624u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 20.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 24.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4170
U32 makepetaleggant(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4531820u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 0.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4181
U32 makepetalpoo(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4532016u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4192
U32 makepetalrelic(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4532212u);
    return allocatedblock;
}

// 原函式 4203
U32 makepetallotus(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4532392u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4214
U32 makepetalbulb(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1084227584u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4532588u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4225
U32 makepetalcotton(U32 descriptor) {
    U32 value2 = 0, value3 = 0;
    F32 value4 = 0;
    F64 value5 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    value2 = U32(load<U8>(allocatedblock, 5)) << 3;
    value3 = value2 + 4422848u;
    descriptor = descriptor & 255u;
    store<F32>(allocatedblock, 36, (F32(((load<F64>((descriptor ? value3 : (value2 + 4422688u)), 0u)) * 0.0))));
    value4 = owners425(0.0f, 6.2831854820251465f);
    value5 = load<F64>((descriptor ? value3 : (value2 + 4422768u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value5 + value5))));
    store<F32>(allocatedblock, 56, value4);
    store<U32>(allocatedblock, 0, 4532784u);
    return allocatedblock;
}

// 原函式 4236
U32 makepetalcarrot(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4532980u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 18.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4247
U32 makepetalbone(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4533176u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 14.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4258
U32 makepetalplank(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1106247680u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4533372u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 18.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4270
U32 makepetaltomato(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4533568u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4281
U32 makepetalmark(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4533764u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    return allocatedblock;
}

// 原函式 4292
U32 makepetalrubber(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534000u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 30.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4303
U32 makepetalbloodstinger(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534196u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 100.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4314
U32 makepetalbur(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882844672ull);
    store<U32>(allocatedblock, 32, 1091567616u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534392u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4325
U32 makepetalroot(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534588u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4336
U32 makepetalankh(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1105199104u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534784u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    return allocatedblock;
}

// 原函式 4347
U32 makepetaldice(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(88u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4534980u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    value2 = owners425(0.0f, 6.2831854820251465f);
    store<U8>(allocatedblock, 72, 0u);
    store<U8>(allocatedblock, 64, 0u);
    store<U32>(allocatedblock, 60, 0u);
    store<F32>(allocatedblock, 56, value2);
    return allocatedblock;
}

// 原函式 4358
U32 makepetaltalisman(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4535224u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4369
U32 makepetalbattery(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4535420u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 50.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4381
U32 makepetalamulet(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4535616u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4392
U32 makepetalbasil(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1095761920u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4531428u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4402
U32 makepetalair(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4531248u);
    return allocatedblock;
}

// 原函式 4413
U32 makepetalpowder(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(64u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4530920u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 60, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4424
U32 makepetalclover(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4530724u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4435
U32 makepetalstick(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1103626240u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4530528u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4446
U32 makepetalpeas(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 85u);
    store<U16>(allocatedblock, 52, 49802u);
    store<U64>(allocatedblock, 44, 13799029261476036608ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4530332u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 20.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 60.0))));
    return allocatedblock;
}

// 原函式 4457
U32 makepetalthirdeye(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4530152u);
    return allocatedblock;
}

// 原函式 4468
U32 makepetalsponge(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4529564u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4479
U32 makepetalsoil(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4529760u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4491
U32 makepetalfang(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4529956u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4502
U32 makepetaluranium(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(72u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4529368u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 75.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U64>(allocatedblock, 64, 0ull);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 4513
U32 makepetalstarfish(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4527804u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 7.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    return allocatedblock;
}

// 原函式 4524
U32 makepetalpearl(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 209u);
    store<U16>(allocatedblock, 52, 64767u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1098907648u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4528000u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 50.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 20.0))));
    return allocatedblock;
}

// 原函式 4535
U32 makepetallightning(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1101004800u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4528196u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 20.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4546
U32 makepetaljelly(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4528392u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4557
U32 makepetalclaw(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4528588u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4568
U32 makepetalshell(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4528784u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 25.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4579
U32 makepetalcutter(U32 descriptor) {
    const U32 allocatedblock = newblock(80u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U8>(allocatedblock, 72, 1u);
    store<U64>((allocatedblock + 64u), 0u, 0ull);
    store<U32>(allocatedblock, 56, 1084227584u);
    store<U64>(allocatedblock, 48, 0ull);
    store<U64>(allocatedblock, 40, 1084227584ull);
    store<U64>(allocatedblock, 32, 1065353216ull);
    store<U32>(allocatedblock, 0, 4528980u);
    return allocatedblock;
}

// 原函式 4590
U32 makepetaldahlia(U32 descriptor) {
    U32 value1 = 0, frame = 0, word1;
    F64 value3 = 0, value4 = 0;
    F32 value5 = 0;
    frame = clientmem::pushframe(16);
    value1 = newblock(96u);
    store<U32>(value1, 0, 4423364u);
    store<U64>(value1, 4, load<U64>(descriptor, 0));
    store<U64>(value1, 12, load<U64>(descriptor, 8));
    store<U64>(value1, 20, load<U64>(descriptor, 16));
    descriptor = load<U32>(descriptor, 24);
    store<U32>(value1, 28, descriptor);
    store<U8>(value1, 54, 201u);
    store<U16>(value1, 52, 38143u);
    store<U64>(value1, 44, 4764808406873800704ull);
    store<U32>(value1, 32, 1088421888u);
    store<U8>((value1 + 64u), 0u, 0u);
    store<U8>(value1, 56, 0u);
    word1 = U32(load<U8>(value1, 5)) << 3;
    value5 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(value1, 40, value5);
    store<F32>(value1, 36, value5);
    value4 = clockms();
    if (load<U8>(4648928u, 0)) {
        value3 = load<F64>(4648920u, 0);
        goto done2;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 0, 0u);
        descriptor = browserint(4614215u, 303300u, frame);
        store<U8>(4648913u, 0, 1u);
        descriptor = descriptor != 0u;
        store<U8>(4648912u, 0, descriptor);
        goto done4;
    }
    descriptor = U32(load<U8>(4648912u, 0));
done4:;
    value3 = browserdouble(((descriptor & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value3);
done2:;
    store<U64>(value1, 80, 0ull);
    store<U32>(value1, 0, 4529160u);
    descriptor = value1 + 84u;
    store<U32>(value1, 92, descriptor);
    store<U32>(value1, 88, descriptor);
    store<F64>(value1, 72, (value4 - value3));
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 4601
U32 makepetalyggdrasil(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4527608u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    return allocatedblock;
}

// 原函式 4612
U32 makepetalmagnet(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1098907648u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4527412u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 36, F32(value2));
    store<F32>(allocatedblock, 40, (F32((value2 * 30.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4623
U32 makepetalleaf(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 12.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 16.0))));
    value3 = owners425(0.0f, 6.2831854820251465f);
    store<U32>(allocatedblock, 0, 4526040u);
    store<F32>(allocatedblock, 56, value3);
    return allocatedblock;
}

// 原函式 4634
U32 makepetalsalt(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(924u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U64>(allocatedblock, 916, 0ull);
    store<U8>(allocatedblock, 912, 0u);
    store<U8>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4526236u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4645
U32 makepetalrice(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406883500032ull);
    store<U32>(allocatedblock, 32, 1084227584u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4526432u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, F32(value2));
    store<F32>(allocatedblock, 36, (F32((value2 * 4.0))));
    return allocatedblock;
}

// 原函式 4656
U32 makepetalcorn(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1099431936u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4526628u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 200.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 8.0))));
    return allocatedblock;
}

// 原函式 4667
U32 makepetalsand(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406883172352ull);
    store<U32>(allocatedblock, 32, 1084227584u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4526824u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 20.0))));
    return allocatedblock;
}

// 原函式 4678
U32 makepetalpincer(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4527020u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4689
U32 makepetalyucca(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4527216u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 10.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4700
U32 makepetalhoney(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4525844u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 50.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 0.0))));
    return allocatedblock;
}

// 原函式 4722
U32 makepetalyinyang(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4525412u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4733
U32 makepetalheavy(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4792392954596032512ull);
    store<U32>(allocatedblock, 32, 1098907648u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4525216u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 150.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 13.0))));
    return allocatedblock;
}

// 原函式 4754
U32 makepetalantennae(U32 descriptor) {
    const U32 allocatedblock = newblock(32u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4524996u);
    return allocatedblock;
}

// 原函式 4765
U32 makepetalbasic(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 0, 4521656u);
    store<U32>(allocatedblock, 28, descriptor);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 10.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4776
U32 makepetallight(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406883172352ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4521852u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 13.0))));
    return allocatedblock;
}

// 原函式 4787
U32 makepetalrock(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(920u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4781696905482338304ull);
    store<U32>(allocatedblock, 32, 1096810496u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 916, 0u);
    store<U8>(allocatedblock, 912, 0u);
    store<U8>(allocatedblock, 56, 0u);
    store<U32>(allocatedblock, 0, 4522048u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 30.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 22.0))));
    return allocatedblock;
}

// 原函式 4798
U32 makepetalsquare(U32 descriptor) {
    const U32 allocatedblock = newblock(36u);
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U32>(allocatedblock, 0, 4522244u);
    store<F32>(allocatedblock, 32, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4809
U32 makepetalrose(U32 descriptor) {
    U32 value1 = 0, frame = 0, word1;
    F64 value3 = 0, value4 = 0;
    F32 value5 = 0;
    frame = clientmem::pushframe(16);
    value1 = newblock(96u);
    store<U32>(value1, 0, 4423364u);
    store<U64>(value1, 4, load<U64>(descriptor, 0));
    store<U64>(value1, 12, load<U64>(descriptor, 8));
    store<U64>(value1, 20, load<U64>(descriptor, 16));
    descriptor = load<U32>(descriptor, 24);
    store<U32>(value1, 28, descriptor);
    store<U8>(value1, 54, 201u);
    store<U16>(value1, 52, 38143u);
    store<U64>(value1, 44, 4764808406873800704ull);
    store<U32>(value1, 32, 1092616192u);
    store<U8>((value1 + 64u), 0u, 0u);
    store<U8>(value1, 56, 0u);
    word1 = U32(load<U8>(value1, 5)) << 3;
    value5 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(value1, 40, value5);
    store<F32>(value1, 36, value5);
    value4 = clockms();
    if (load<U8>(4648928u, 0)) {
        value3 = load<F64>(4648920u, 0);
        goto done2;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 0, 0u);
        descriptor = browserint(4614215u, 303300u, frame);
        store<U8>(4648913u, 0, 1u);
        descriptor = descriptor != 0u;
        store<U8>(4648912u, 0, descriptor);
        goto done4;
    }
    descriptor = U32(load<U8>(4648912u, 0));
done4:;
    value3 = browserdouble(((descriptor & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value3);
done2:;
    store<U64>(value1, 80, 0ull);
    store<U32>(value1, 0, 4522424u);
    descriptor = value1 + 84u;
    store<U32>(value1, 92, descriptor);
    store<U32>(value1, 88, descriptor);
    store<F64>(value1, 72, (value4 - value3));
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 4820
U32 makepetalstinger(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4522840u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 0.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 100.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4831
U32 makepetaliris(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 219u);
    store<U16>(allocatedblock, 52, 30414u);
    store<U64>(allocatedblock, 44, 4764808406882844672ull);
    store<U32>(allocatedblock, 32, 1086324736u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4523036u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 5.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4842
U32 makepetalwing(U32 descriptor) {
    U32 value1 = 0, frame = 0, word1;
    F64 value3 = 0, value4 = 0;
    frame = clientmem::pushframe(16);
    value1 = newblock(64u);
    store<U64>(value1, 4, load<U64>(descriptor, 0));
    store<U64>(value1, 20, load<U64>(descriptor, 16));
    store<U64>(value1, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(value1, 54, 255u);
    store<U16>(value1, 52, 65535u);
    store<U64>(value1, 44, 4764808406882189312ull);
    store<U32>(value1, 32, 1097859072u);
    store<U32>(value1, 28, descriptor);
    store<U32>(value1, 0, 4523232u);
    word1 = U32(load<U8>(value1, 5)) << 3;
    value3 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(value1, 40, (F32((value3 * 10.0))));
    store<F32>(value1, 36, (F32((value3 * 20.0))));
    value4 = clockms();
    if (load<U8>(4648928u, 0)) {
        value3 = load<F64>(4648920u, 0);
        goto done2;
    }
    if (!load<U8>(4648913u, 0)) {
        store<U32>(frame, 0, 0u);
        descriptor = browserint(4614215u, 303300u, frame);
        store<U8>(4648913u, 0, 1u);
        descriptor = descriptor != 0u;
        store<U8>(4648912u, 0, descriptor);
        goto done4;
    }
    descriptor = U32(load<U8>(4648912u, 0));
done4:;
    value3 = browserdouble(((descriptor & 255u) ? 4614279u : 4614309u), 4601969u, 0u);
    store<U8>(4648928u, 0, 1u);
    store<F64>(4648920u, 0, value3);
done2:;
    store<F64>(value1, 56, (value4 - value3));
    clientmem::popframe(frame, 16);
    return value1;
}

// 原函式 4853
U32 makepetalmissile(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1092616192u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4523428u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 + value2))));
    store<F32>(allocatedblock, 36, (F32((value2 * 35.0))));
    return allocatedblock;
}

// 原函式 4864
U32 makepetalgrapes(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 219u);
    store<U16>(allocatedblock, 52, 30414u);
    store<U64>(allocatedblock, 44, 13799029261476036608ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4523624u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 20.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 12.0))));
    return allocatedblock;
}

// 原函式 4875
U32 makepetalcactus(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(60u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 32, 1097859072u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4523820u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 15.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 7.0))));
    store<F32>(allocatedblock, 56, owners425(0.0f, 6.2831854820251465f));
    return allocatedblock;
}

// 原函式 4886
U32 makepetalfaster(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 201u);
    store<U16>(allocatedblock, 52, 65534u);
    store<U64>(allocatedblock, 44, 4764808406883172352ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4524016u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 12.0))));
    return allocatedblock;
}

// 原函式 4897
U32 makepetalbubble(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406873800704ull);
    store<U32>(allocatedblock, 32, 1094713344u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4524212u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 0.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4908
U32 makepetalpollen(U32 descriptor) {
    U32 word1;
    F64 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 99u);
    store<U16>(allocatedblock, 52, 59391u);
    store<U64>(allocatedblock, 44, 13799029261476036608ull);
    store<U32>(allocatedblock, 32, 1088421888u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4524408u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u);
    store<F32>(allocatedblock, 40, (F32((value2 * 5.0))));
    store<F32>(allocatedblock, 36, (F32((value2 * 38.0))));
    return allocatedblock;
}

// 原函式 4919
U32 makepetaldandelion(U32 descriptor) {
    U32 word1;
    F32 value2 = 0;
    const U32 allocatedblock = newblock(56u);
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    descriptor = load<U32>(descriptor, 24);
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406889398272ull);
    store<U32>(allocatedblock, 32, 1091567616u);
    store<U32>(allocatedblock, 28, descriptor);
    store<U32>(allocatedblock, 0, 4524604u);
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    value2 = F32(((load<F64>((word1 + ((descriptor & 255u) ? 4422848u : 4422688u)), 0u)) * 8.0));
    store<F32>(allocatedblock, 40, value2);
    store<F32>(allocatedblock, 36, value2);
    return allocatedblock;
}

// 原函式 4930
U32 makepetalbeetleegg(U32 descriptor) {
    U32 value2 = 0, word1, word4;
    F32 value3 = 0;
    const U32 allocatedblock = newblock(56u);
    value2 = U32(load<U8>(descriptor, 1));
    store<U32>(allocatedblock, 28, load<U32>(descriptor, 24));
    store<U64>(allocatedblock, 4, load<U64>(descriptor, 0));
    store<U64>(allocatedblock, 20, load<U64>(descriptor, 16));
    store<U64>(allocatedblock, 12, load<U64>(descriptor, 8));
    store<U8>(allocatedblock, 54, 255u);
    store<U16>(allocatedblock, 52, 65535u);
    store<U64>(allocatedblock, 44, 4764808406882189312ull);
    store<U32>(allocatedblock, 0, 4524800u);
    store<F32>(allocatedblock, 32, (F32((((F64(U32(U32(value2 < 8u) ? value2 : 8u))) * 0.5) + 13.0))));
    word1 = U32(load<U8>(allocatedblock, 5)) << 3;
    word4 = load<U8>(allocatedblock, 28);
    value3 = F32(((load<F64>((word1 + (word4 ? 4422848u : 4422688u)), 0u)) * 0.0));
    store<F32>(allocatedblock, 40, value3);
    store<F32>(allocatedblock, 36, value3);
    return allocatedblock;
}

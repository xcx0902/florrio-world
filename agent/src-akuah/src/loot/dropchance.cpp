#include "functions.hpp"

// 原函式 7007
F64 utilcalculatedropchance(F64 basechance, U32 mobrarity, U32 petalrarity) {
    constexpr U32 maxtier = 9;
    const U32 frame = clientmem::pushframe(48);
    // 描述資料與封裝參數都會留在記憶體，兩份都要寫入。
    store<U8>(frame, 16, 0); // 一般花瓣
    store<U8>(frame, 17, petalrarity < maxtier ? petalrarity : maxtier);
    store<U8>(frame, 40, 0); // 一般世界，不是裂隙
    store<U64>(frame, 32, 0x00000a0a00000000ull);
    store<F64>(frame, 24, 1.0);
    store<U16>(frame, 14, load<U16>(frame, 16));
    const U32 tier = mobrarity < maxtier ? mobrarity : maxtier;
    const F64 chance = dropchance(0, tier, frame + 24, frame + 14, basechance);
    clientmem::popframe(frame, 48);
    return chance;
}

// 原函式 1262
F64 dropchance(U32 source, U32 mobrarity, U32 rules, U32 petal, F64 basechance) {
    constexpr U32 worldthreshold = 443064, riftthreshold = 442984;
    constexpr U32 worldweight = 4423136, riftweight = 4423056;
    constexpr U32 petalregistry = 5716256, recordsize = 40;
    const U32 frame = clientmem::pushframe(16);
    const U32 mask = frame + 8;
    const U32 tier = load<U8>(petal, 1);
    F64 lower = 1.0;
    if (tier <= 9) {
        const U32 table = load<U8>(rules, 16) ? riftthreshold : worldthreshold;
        lower = load<F64>(table + 8 * tier, 0);
    }
    const U32 moblimit = load<U8>(rules, 13);
    const U32 mobtier = U8(mobrarity) < moblimit ? U8(mobrarity) : moblimit;
    const U32 petalid = load<U8>(petal, 0);
    if (petalid) initpetals();
    const bool specific = petalid != 0 && petalid < 119;
    const U32 record = petalregistry + recordsize * petalid;
    if (specific) initpetals();
    const U32 sourcerecord = mobdefinition(U8(source));
    const bool rift = load<U8>(rules, 16) != 0;
    U32 allowed = 0xffffu;
    if (specific) {
        U32 bits = record + 6;
        if (rift && !(load<U8>(bits, 0) & 0x3fu)) {
            // 裂隙在第六階以下沒有符合條件的項目時，回退到第五階。
            bits = 5721018;
            if (!load<U8>(5721020, 0)) {
                store<U8>(5721020, 0, 1);
                store<U16>(bits, 0, 1u << 5);
            }
        }
        allowed = load<U16>(bits, 0);
    }
    store<U16>(mask, 0, allowed);
    const auto captiers = [mask](U32 firstexcluded) {
        for (U32 t = firstexcluded; t < 10; ++t) {
            const U32 addr = mask + (t >> 3);
            store<U8>(addr, 0, load<U8>(addr, 0) & ~(1u << (t & 7)));
        }
    };
    if (rift) {
        captiers(6);
    } else {
        const U32 rulecap = load<U8>(rules, 12);
        const U32 mobcap = mobtier > 6 ? 9 : (mobtier ? mobtier : 1);
        captiers(1 + (rulecap < mobcap ? rulecap : mobcap));
    }
    const auto finish = [frame](F64 value) { clientmem::popframe(frame, 16); return value; };
    if (specific && load<U8>(record, 23) &&
        !(sourcerecord && load<U8>(sourcerecord, 162))) {
        if (!load<U8>(rules, 15)) return finish(0.0);
        captiers(1 + load<U8>(rules, 14));
    }
    const auto eligible = [mask](U32 t) {
        return (load<U8>(mask + (t >> 3), 0) >> (t & 7)) & 1u;
    };
    if (!eligible(tier)) return finish(0.0);
    U32 next = U8(tier + 1);
    while (next < 10 && !eligible(next)) ++next;
    const U32 thresholds = rift ? riftthreshold : worldthreshold;
    const F64 upper = next >= 10 ? 1.0 : load<F64>(thresholds + next * 8, 0);
    // 分開計算兩次乘加，避免高階數值放大捨入誤差。
    const F64 complement = 1.0 - basechance;
    const F64 upperbase = complement + upper * basechance;
    const F64 lowerbase = complement + lower * basechance;
    const U32 weights = rift ? riftweight : worldweight;
    const F64 multiplier = load<F64>(rules, 0);
    const F64 firstweight = load<F64>(weights, 0);
    const F64 weight = mobtier <= 9 ? load<F64>(weights + 8 * mobtier, 0) : 0.0;
    const F64 exponent = multiplier * ((firstweight / weight) * 5.0);
    const F64 lowercdf = powerof(lowerbase, exponent);
    return finish(powerof(upperbase, exponent) - lowercdf);
}

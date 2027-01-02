#include "functions.hpp"
#include "flatset.hpp"
#include "textdigits.hpp"
#include "renderer/healthbar.hpp"
#include "renderer/worldmob.hpp"
#include "renderer/worldparticles.hpp"
#include "ui/inventorygrid.hpp"

// 原函式 1282
void recordwriters1282(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, word0, word3, word4;
    F64 value10 = 0, decimal1;
    F64 magnitude;
    value7 = load<U32>(arg1, 0);
    value6 = load<U32>(arg1, 4);
    if (load<U32>(arg1, 12)) {
        store<U32>(arg1, 12, 0u);
        value4 = load<U32>(arg1, 8);
        value2 = value4 + 1u;
        value3 = value4 + 2u;
        if (value3 > value6) goto done2;
        store<U32>(arg1, 8, value3);
        value2 = load<S8>((value2 + value7), 0u);
        value5 = value2 & 127u;
        if (S32(value2) >= 0) {
            value2 = value3;
            goto done2;
        }
        if (value3 != value6) goto done3;
        value2 = value3;
        goto done2;
    }
    value2 = load<U32>(arg1, 8);
    value3 = value2 + 1u;
    if (value3 > value6) goto done2;
    store<U32>(arg1, 8, value3);
    value4 = load<S8>((value2 + value7), 0u);
    value5 = value4 & 127u;
    if (S32(value4) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value4 = 0u;
    value2 = value2 + 2u;
    if (value6 < value2) {
        value2 = value3;
        goto done8;
    }
    store<U32>(arg1, 8, value2);
    value4 = U32(load<U8>((value3 + value7), 0u));
done8:;
    value5 = ((value4 & 127u) << 7) | value5;
    if (S32(S8(value4)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value6 < value3) {
        value3 = value2;
        goto done10;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done10:;
    value5 = ((value4 & 127u) << 14) | value5;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = 0u;
    value4 = value3 + 1u;
    if (value6 < value4) {
        value4 = value3;
        goto done14;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done14:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value2 = value4 + 1u;
    if (value6 < value2) {
        value2 = value4;
        goto done2;
    }
    store<U32>(arg1, 8, value2);
    value5 = (U32(load<U8>((value4 + value7), 0u)) << 28) | value5;
    goto done2;
done3:;
    value2 = value4 + 3u;
    if (value6 < value2) {
        value2 = value3;
        goto done19;
    }
    store<U32>(arg1, 8, value2);
    value8 = U32(load<U8>((value3 + value7), 0u));
done19:;
    value5 = ((value8 & 127u) << 7) | value5;
    if (S32(S8(value8)) >= 0) goto done2;
    if (value2 == value6) goto done2;
    value4 = 0u;
    value3 = value2 + 1u;
    if (value6 < value3) {
        value3 = value2;
        goto done21;
    }
    store<U32>(arg1, 8, value3);
    value4 = U32(load<U8>((value2 + value7), 0u));
done21:;
    value5 = ((value4 & 127u) << 14) | value5;
    if (S32(S8(value4)) >= 0) {
        value2 = value3;
        goto done2;
    }
    if (value3 == value6) {
        value2 = value3;
        goto done2;
    }
    value2 = 0u;
    value4 = value3 + 1u;
    if (value6 < value4) {
        value4 = value3;
        goto done25;
    }
    store<U32>(arg1, 8, value4);
    value2 = U32(load<U8>((value3 + value7), 0u));
done25:;
    value5 = ((value2 & 127u) << 21) | value5;
    if (S32(S8(value2)) >= 0) {
        value2 = value4;
        goto done2;
    }
    if (value4 == value6) {
        value2 = value4;
        goto done2;
    }
    value3 = 0u;
    value2 = value4 + 1u;
    if (value6 < value2) {
        value2 = value4;
        goto done29;
    }
    store<U32>(arg1, 8, value2);
    value3 = U32(load<U8>((value4 + value7), 0u)) << 28;
done29:;
    value5 = value3 | value5;
done2:;
    word0 = arg1;
    arg1 = value6 - value2;
    value3 = U32(arg1 < value5) ? arg1 : value5;
    store<U32>(word0, 8, (value3 + value2));
    if (!value3) goto done31;
    arg1 = value2 + value7;
    word0 = arg1;
    if (!(U32(load<U8>(word0, 0)) & 1u)) goto done31;
    store<U8>(arg2, 8, 1u);
    store<U64>(arg2, 0, 0ull);
    word0 = arg2;
    if (value3 >= 9u) {
        value10 = load<F64>(arg1, 1);
        magnitude = __builtin_fabs(value10);
        word4 = magnitude >= __builtin_inf();
        word3 = magnitude < 2.2250738585072014e-308;
        decimal1 = word3 ? 0.0 : (U32(value10 == value10) ? (word4 ? 0.0 : value10) : 0.0);
        goto done32;
    }
    decimal1 = 0.0;
done32:;
    store<F64>(word0, 0, decimal1);
    return;
done31:;
    if (load<U8>(arg2, 8)) {
        store<U8>(arg2, 8, 0u);
    }
}

// 原函式 1283
U64 recordwriters1283(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0;
    U64 value6 = 0, value7 = 0;
    value5 = load<U32>(input, 0);
    value4 = load<U32>(input, 4);
    if (load<U32>(input, 12)) {
        store<U32>(input, 12, 0u);
        value1 = load<U32>(input, 8);
        value2 = value1 + 1u;
        store<U32>(input, 8, value2);
        value1 = value1 + 2u;
        if (value1 > value4) goto done2;
        store<U32>(input, 8, value1);
        value2 = load<S8>((value2 + value5), 0u);
        value7 = U64((value2 & 127u));
        if (S32(value2) >= 0) goto done2;
        if (value1 == value4) goto done2;
        value6 = 7ull;
        do {
            value3 = 0u;
            value2 = value1 + 1u;
            if (value4 >= value2) {
                store<U32>(input, 8, value2);
                value3 = U32(load<U8>((value1 + value5), 0u));
                value1 = value2;
            }
            value7 = ((U64(value3) & 127ull) << (value6 & 63)) | value7;
            if (S32(S8(value3)) >= 0) goto done2;
            if (value6 > 56ull) goto done2;
            value6 = value6 + 7ull;
        } while (value1 != value4);
        goto done2;
    }
    value1 = load<U32>(input, 8);
    do {
        value3 = 0u;
        value2 = value1 + 1u;
        if (value4 >= value2) {
            store<U32>(input, 8, value2);
            value3 = U32(load<U8>((value1 + value5), 0u));
            value1 = value2;
        }
        value7 = ((U64(value3) & 127ull) << (value6 & 63)) | value7;
        if (S32(S8(value3)) >= 0) goto done2;
        if (value6 > 56ull) goto done2;
        value6 = value6 + 7ull;
    } while (value1 != value4);
done2:;
    return ((0ull - (value7 & 1ull)) ^ (value7 >> (1ull & 63)));
}

// 原函式 1287
void recordwriters1287(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 word0;
    value4 = 1u;
    value6 = arg2;
    value7 = load<U8>(arg2, 0);
    value2 = value7;
    word0 = value2;
    if (value7 == 48u) {
        word0 = 0u;
        value2 = load<U8>(arg2, 1);
        if (value2 == 48u) goto done3;
        value4 = 2u;
        value6 = arg2 + 1u;
    }
    value3 = value2 - 48u;
    if ((value3 & 255u) < 10u) goto done5;
    switch ((value2 - 65u)) {
        case 0: goto done6;
        case 1: goto done6;
        case 2: goto done6;
        case 3: goto done6;
        case 4: goto done6;
        case 5: goto done6;
        case 6: goto done7;
        case 7: goto done7;
        case 8: goto done7;
        case 9: goto done7;
        case 10: goto done7;
        case 11: goto done7;
        case 12: goto done7;
        case 13: goto done7;
        case 14: goto done7;
        case 15: goto done7;
        case 16: goto done7;
        case 17: goto done7;
        case 18: goto done7;
        case 19: goto done7;
        case 20: goto done7;
        case 21: goto done7;
        case 22: goto done7;
        case 23: goto done7;
        case 24: goto done7;
        case 25: goto done7;
        case 26: goto done7;
        case 27: goto done7;
        case 28: goto done7;
        case 29: goto done7;
        case 30: goto done7;
        case 31: goto done7;
        case 32: goto done6;
        case 33: goto done6;
        case 34: goto done6;
        case 35: goto done6;
        case 36: goto done6;
        case 37: goto done6;
        default: goto done7;
    }
done7:;
    value2 = 0u;
    value4 = 0u;
    word0 = value4;
    if (arg2 != value6) goto done3;
    goto done2;
done6:;
    if (((value2 - 97u) & 255u) <= 5u) {
        value3 = value2 - 87u;
        goto done5;
    }
    value3 = value2 - 55u;
done5:;
    if (value7 == 48u) goto done9;
    value7 = arg2 + 2u;
    arg2 = arg2 + value4;
    value2 = load<U8>(arg2, 0);
    value5 = value2 - 48u;
    if ((value5 & 255u) < 10u) goto done11;
    if (((value2 - 97u) & 255u) <= 5u) {
        value5 = value2 - 87u;
        goto done11;
    }
    value5 = 0u;
    if (!(((value2 - 65u) & 255u) > 5u)) {
        value5 = value2 - 55u;
    done11:;
        arg2 = U32(U32((value3 & 255u) > 15u) ? arg2 : (value6 + 2u));
        value3 = value3 << 4;
    }
    if (arg2 != value7) {
        value4 = 0u;
        arg2 = load<U8>(arg2, 0);
        if (((arg2 - 48u) & 255u) < 10u) {
            value2 = 0u;
            goto done2;
        }
        if (((arg2 - 97u) & 255u) < 6u) {
            value2 = 0u;
            goto done2;
        }
        if (((arg2 - 65u) & 255u) < 6u) {
            value2 = 0u;
            goto done2;
        }
        value2 = 0u;
        if ((value5 & 255u) <= ((value3 ^ 4294967295u) & 255u)) goto done9;
        goto done2;
    }
    value4 = 0u;
    value2 = 0u;
    if ((value5 & 255u) > ((value3 ^ 4294967295u) & 255u)) goto done2;
done9:;
    word0 = value3 + value5;
done3:;
    value4 = word0;
    value2 = 1u;
done2:;
    store<U8>(arg1, 1, value2);
    store<U8>(arg1, 0, value4);
}

// 原函式 1294
U32 claimtextslot(U32 base, U32 hash) {
    U32 slot = 0, growth = 0, control = 0, mask = 0, index = 0, bound = 0;
    U32 scratch = 0, tags = 0, frame = 0, offset = 0, address = 0, check;
    U32 test;
    U64 bits = 0, found, more;
    U32 step = 0;
    frame = clientmem::pushframe(16);
    control = load<U32>(base, 0);
    mask = load<U32>(base, 12);
    slot = mask & (hash >> 7);
    bits = load<U64>((control + slot), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        do {
            step = step + 8u;
            slot = (step + slot) & mask;
            bits = load<U64>((control + slot), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            found = bits;
        } while (!found);
    }
    slot = ((flatset::firstlane(bits)) + slot) & mask;
    growth = load<U32>(base, 20);
    if (growth) goto claim;
    growth = 0u;
    if (U32(load<U8>((slot + control), 0u)) == flatset::deleted) goto claim;
    mask = load<U32>(base, 12);
    check = mask;
    if (!check) {
        rehashtextset(base, 1u);
        goto retry;
    }
    check = load<U32>(base, 8);
    if (!(check <= U32(U32(mask == 7u) ? 3u : ((mask - (mask >> 3)) >> 1)))) goto grow;
    // 元素不超過成長上限的一半時，原地清除刪除標記。
    scratch = stackptr - 16u;
    flatset::preparetext(base);
    check = base;
    bound = load<U32>(base, 12);
    if (!bound) goto none;
    index = 0u;
scan:;
    tags = load<U32>(base, 0);
    address = tags + index;
    test = address;
    if (U32(load<U8>(test, 0)) != flatset::deleted) goto advance;
    offset = index * 12u;
    // 此段重用區域變數：growth 指向字串資料、slot 為剩餘長度、control 為混合值。
    slot = offset + load<U32>(base, 4);
    test = load<U32>(slot, 0);
    control = load<U8>(slot, 11);
    mask = S32(S8(control)) < 0;
    growth = mask ? test : slot;
    test = load<U32>(slot, 4);
    slot = mask ? test : control;
    test = slot;
    if (test < 4u) {
        control = slot;
        mask = control;
        test = mask;
        goto remaining;
    }
    mask = slot - 4u;
    test = mask;
    if (test & 4u) {
        control = slot;
        goto pairs;
    }
    control = load<U32>(growth, 0) * flatset::mixer;
    control = (((control >> 24) ^ control) * flatset::mixer) ^ (slot * flatset::mixer);
    growth = growth + 4u;
    slot = mask;
pairs:;
    if (mask < 4u) goto remaining;
    do {
        mask = load<U32>(growth, 4) * flatset::mixer;
        test = ((mask >> 24) ^ mask) * flatset::mixer;
        mask = load<U32>(growth, 0) * flatset::mixer;
        control = test ^ (((((mask >> 24) ^ mask) * flatset::mixer) ^ (control * flatset::mixer)) * flatset::mixer);
        growth = growth + 8u;
        slot = slot - 8u;
        mask = slot;
        test = mask;
    } while (slot > 3u);
remaining:;
    switch ((mask - 1u)) {
        case 0: goto one;
        case 1: goto two;
        case 2: goto three;
        default: goto mixed;
    }
three:;
    control = (U32(load<U8>(growth, 2)) << 16) ^ control;
two:;
    control = (U32(load<U8>(growth, 1)) << 8) ^ control;
one:;
    control = (control ^ U32(load<U8>(growth, 0))) * flatset::mixer;
mixed:;
    mask = flatset::finishhash(control);
    // 重新探測：mask 為雜湊，control 為起點，growth 為候選槽。
    control = (mask >> 7) & bound;
    growth = control;
    test = growth;
    bits = load<U64>((control + tags), 0u);
    bits = (bits & (~bits << 7)) & flatset::highs;
    if (!bits) {
        slot = 0u;
        growth = control;
        do {
            slot = slot + 8u;
            growth = (slot + growth) & bound;
            bits = load<U64>((tags + growth), 0u);
            bits = (bits & (~bits << 7)) & flatset::highs;
            more = bits;
        } while (!more);
    }
    growth = ((flatset::firstlane(bits)) + growth) & bound;
    test = growth;
    // 留在同一探測組只需還原標記，否則搬到空槽或交換後重試。
    if ((((test - control) ^ (index - control)) & bound) <= 7u) {
        slot = mask & 127u;
        store<U8>(address, 0, slot);
        test = load<U32>(base, 0);
        growth = load<U32>(base, 12);
        store<U8>((test + ((growth & (index - 8u)) + (growth & 7u))), 1u, slot);
        goto advance;
    }
    slot = growth + tags;
    bound = U32(load<U8>(slot, 0));
    test = slot;
    slot = mask & 127u;
    store<U8>(test, 0, slot);
    test = load<U32>(base, 0);
    control = load<U32>(base, 12);
    store<U8>((test + ((control & (growth - 8u)) + (control & 7u))), 1u, slot);
    control = load<U32>(base, 4);
    if (bound == flatset::empty) {
        growth = control + (growth * 12u);
        slot = control + offset;
        store<U64>(growth, 0, load<U64>(slot, 0));
        store<U32>(growth, 8, load<U32>(slot, 8));
        store<U64>(slot, 0, 0ull);
        store<U32>(slot, 8, 0u);
        store<U8>((load<U32>(base, 0) + index), 0u, flatset::empty);
        test = load<U32>(base, 0);
        slot = load<U32>(base, 12);
        store<U8>((test + ((slot & (index - 8u)) + (slot & 7u))), 1u, flatset::empty);
        goto advance;
    }
    flatset::swaptext(base, control, offset, growth, scratch);
    --index;
advance:;
    ++index;
    test = index;
    bound = load<U32>(base, 12);
    if (test != bound) goto scan;
    test = U32(index == 7u) ? 6u : (index - (index >> 3));
    goto update;
none:;
    test = 0u;
update:;
    store<U32>(check, 20, (test - load<U32>(base, 8)));
    goto retry;
grow:;
    rehashtextset(base, ((mask << 1) | 1u));
retry:;
    control = load<U32>(base, 0);
    probehashslot((frame + 8u), control, load<U32>(base, 12), hash);
    slot = load<U32>(frame, 8);
    growth = load<U32>(base, 20);
claim:;
    // 呼叫端另寫入字串與標記，只有占用空槽才扣除成長額度。
    store<U32>(base, 8, (load<U32>(base, 8) + 1u));
    store<U32>(base, 20, U32(growth - U32(U32(load<U8>((slot + control), 0u)) == flatset::empty)));
    clientmem::popframe(frame, 16);
    return slot;
}

// 原函式 1296
U32 recordwriters1296(U32 input) {
    U32 value1 = 0, value2 = 0, frame = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 word0, word1, word2, word3, word4;
    F32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0;
    F32 value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0, value36 = 0;
    F32 rootvalue;
    F32 value37 = 0, value38 = 0, value39 = 0, value40 = 0, real0, real1;
    F32 real2, real3, real4;
    F64 value41 = 0, value42 = 0, value43 = 0, value44 = 0, value45 = 0, value46 = 0;
    F64 value47 = 0, value48 = 0, value49 = 0, value50 = 0, value51 = 0, value52 = 0;
    F64 value53 = 0, value54 = 0, value55 = 0, value56 = 0, decimal1, decimal0;
    F64 rootvalue3;
    F64 decimal2;
    F64 rootvalue2;
    U64 value57 = 0, wide1;
    frame = clientmem::pushframe(528);
    store<U8>(input, 96, 0u);
    if (load<U8>(input, 98)) goto done2;
    value7 = input + 56u;
    value14 = load<U32>(input, 56);
    value15 = load<U32>(input, 44);
    value2 = load<U8>(value15, 0);
    word0 = value2;
    if (!(word0 != 6u)) goto branch5;
    value18 = value15 + load<U32>(input, 92);
    value19 = input + 84u;
    value5 = load<U32>(input, 12);
    value11 = load<U32>(input, 28);
    value20 = frame + 432u;
    value21 = frame + 16u;
    value22 = frame + 440u;
    value23 = frame + 492u;
repeat6:;
    value24 = value1;
repeat7:;
    if (value15 == value18) {
        store<U8>(input, 96, 1u);
    }
    ++value15;
    value13 = 0u;
    value17 = value2 & 255u;
    switch (value17) {
        case 0: goto done20;
        case 1: goto done19;
        case 2: goto done18;
        case 3: goto done17;
        case 4: goto done16;
        case 5: goto done15;
        default: goto done2;
    }
done20:;
    if (value14) {
        if (!load<U32>(value14, 244)) goto done21;
        value1 = U32(load<U8>(input, 97));
        recordwriters1020(value7);
        value2 = load<U32>(input, 56);
        if (value1) {
            if (!value2) goto done21;
            if (!load<U32>(value2, 244)) goto done21;
            store<U64>(value2, 232, load<U64>(value2, 184));
            store<U64>(value2, 224, load<U64>(value2, 176));
            value4 = 0u;
            value1 = load<U32>(value2, 164);
            word0 = value1;
            if (!word0) goto done22;
            value25 = load<F32>(value2, 224);
            do {
                value28 = load<F32>(value1, 180);
                value26 = load<F32>(value1, 176);
                value29 = load<F32>(value1, 172);
                value27 = load<F32>(value1, 168);
                real0 = value27;
                if (real0 < value25) {
                    store<F32>(value2, 224, value27);
                    value25 = value27;
                }
                if (value29 < load<F32>(value2, 228)) {
                    store<F32>(value2, 228, value29);
                }
                if (value26 > load<F32>(value2, 232)) {
                    store<F32>(value2, 232, value26);
                }
                if (value28 > load<F32>(value2, 236)) {
                    store<F32>(value2, 236, value28);
                }
                value1 = load<U32>(value1, 156);
            } while (value1);
            goto done22;
        }
        if (!value2) goto done21;
        if (!load<U32>(value2, 244)) goto done21;
        store<U64>(value2, 232, load<U64>(value2, 184));
        store<U64>(value2, 224, load<U64>(value2, 176));
        value4 = 0u;
        value1 = load<U32>(value2, 164);
        word0 = value1;
        if (!word0) goto done22;
        value25 = load<F32>(value2, 224);
        do {
            value28 = load<F32>(value1, 180);
            value26 = load<F32>(value1, 176);
            value29 = load<F32>(value1, 172);
            value27 = load<F32>(value1, 168);
            real0 = value27;
            if (real0 < value25) {
                store<F32>(value2, 224, value27);
                value25 = value27;
            }
            if (value29 < load<F32>(value2, 228)) {
                store<F32>(value2, 228, value29);
            }
            if (value26 > load<F32>(value2, 232)) {
                store<F32>(value2, 232, value26);
            }
            if (value28 > load<F32>(value2, 236)) {
                store<F32>(value2, 236, value28);
            }
            value1 = load<U32>(value1, 156);
        } while (value1);
        goto done22;
    }
    value2 = load<U32>(input, 80);
    word1 = load<U32>(value2, 0);
    value1 = load<U32>(word1, 0);
    value4 = load<U32>(value1, 4);
    value6 = (0u - value4) & 7u;
    word0 = value6;
    if ((word0 | 264u) > (load<U32>(value1, 8) - value4)) {
        browserhooks491(value1, 264u, 8u);
        value4 = load<U32>(value1, 4);
        value6 = (0u - value4) & 7u;
    }
    value4 = value4 + value6;
    store<U32>(value1, 4, (value4 + 264u));
    store<U64>(value4, 184, 0ull);
    store<U64>(value4, 176, 0ull);
    store<U8>(value4, 252, 0u);
    store<U32>(value4, 244, 0u);
    store<U64>(value4, 216, 0ull);
    store<U64>(value4, 224, 0ull);
    store<U64>(value4, 232, 0ull);
    do {
        value1 = value2;
        value2 = load<U32>(value1, 220);
    } while (value2);
    store<U32>(value1, 220, value4);
    value14 = value4;
done22:;
    recordwriters1020(value7);
    store<U32>(value7, 0, value4);
done21:;
    value1 = load<U8>(input, 96);
    value4 = load<U32>((value19 + (value1 << 2)), 0u);
    value2 = load<U32>(input, 0);
    store<U8>(value14, 253, value1);
    store<U32>(value14, 0, value2);
    value1 = 1u;
    store<U8>(value14, 255, U32(value4 == 1u));
    value5 = value5 + (value24 << 3);
    value2 = load<U8>(value15, 0);
    word0 = value2;
    if (word0 != 6u) goto repeat6;
    recordwriters1020(value7);
    goto done4;
done19:;
    word0 = input;
    if (load<U8>(input, 76)) {
        real1 = load<F32>(input, 60);
        if (real1 != load<F32>(value5, 8)) goto done39;
        real1 = load<F32>(input, 64);
        if (real1 != load<F32>(value5, 12)) goto done39;
        real1 = load<F32>(input, 68);
        if (real1 != load<F32>(value5, 0)) goto done39;
        word1 = 0u;
        real2 = load<F32>(input, 72);
        if (real2 == load<F32>(value5, 4)) goto done37;
    done39:;
        word2 = load<U32>(value7, 0);
        word2 = load<U32>(word2, 0);
        value2 = load<U32>(word2, 0);
        value1 = load<U32>(value2, 4);
        value4 = (0u - value1) & 3u;
        word1 = value4;
        if ((word1 | 16u) > (load<U32>(value2, 8) - value1)) {
            browserhooks491(value2, 16u, 4u);
            value1 = load<U32>(value2, 4);
            value4 = (0u - value1) & 3u;
        }
        value1 = value1 + value4;
        store<U32>(value2, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    store<U64>(input, 60, load<U64>(value5, 0));
    store<U64>(input, 68, load<U64>(value5, 8));
    word1 = 1u;
done37:;
    store<U8>(word0, 76, word1);
    goto done9;
done18:;
    value26 = load<F32>(value5, 8);
    value27 = load<F32>(value5, 0);
    value30 = value26 - value27;
    value29 = load<F32>(value5, 16);
    value36 = value29 - value26;
    real0 = value30 * value36;
    value33 = load<F32>(value5, 12);
    value28 = load<F32>(value5, 4);
    value31 = value33 - value28;
    real1 = value31;
    value32 = load<F32>(value5, 20);
    value35 = value32 - value33;
    if (!U32((real0 + (real1 * value35)) < 0.0f)) goto done10;
    value25 = ((value27 - value26) - value26) + value29;
    value34 = ((value28 - value33) - value33) + value32;
    value37 = (value30 * value25) + (value31 * value34);
    if (value37 >= 0.0f) goto done10;
    value25 = (value25 * value25) + (value34 * value34);
    real0 = value25;
    value34 = -value37;
    if (real0 <= value34) goto done10;
    value25 = value34 / value25;
    if (!U32(value25 > 0.0f)) goto done10;
    if (!U32(value25 < 1.0f)) goto done10;
    value30 = (value25 * value30) + value27;
    value31 = (value25 * value31) + value28;
    value26 = value26 + (value25 * value36);
    value34 = value30 + (value25 * (value26 - value30));
    real2 = value25;
    value25 = value33 + (value25 * value35);
    value33 = value31 + (real2 * (value25 - value31));
    value36 = (((((((((value27 - value27) * value28) * value30) * value31) * value34) * value33) * value26) * value25) * value29) * value32;
    if (value36 != value36) goto done2;
    word3 = __builtin_fabsf(value32) < 1.9073486328125e-06f;
    value32 = word3 ? 0.0f : value32;
    store<F32>(frame, 36, value32);
    word3 = __builtin_fabsf(value29) < 1.9073486328125e-06f;
    store<F32>(frame, 32, (word3 ? 0.0f : value29));
    word3 = __builtin_fabsf(value25) < 1.9073486328125e-06f;
    value25 = word3 ? 0.0f : value25;
    store<F32>(frame, 28, value25);
    word3 = __builtin_fabsf(value26) < 1.9073486328125e-06f;
    store<F32>(frame, 24, (word3 ? 0.0f : value26));
    word3 = __builtin_fabsf(value27) < 1.9073486328125e-06f;
    value27 = word3 ? 0.0f : value27;
    store<F32>(frame, 0, value27);
    word3 = __builtin_fabsf(value28) < 1.9073486328125e-06f;
    value28 = word3 ? 0.0f : value28;
    store<F32>(frame, 4, value28);
    word3 = __builtin_fabsf(value30) < 1.9073486328125e-06f;
    value26 = word3 ? 0.0f : value30;
    store<F32>(frame, 8, value26);
    word3 = __builtin_fabsf(value31) < 1.9073486328125e-06f;
    value29 = word3 ? 0.0f : value31;
    store<F32>(frame, 12, value29);
    word3 = __builtin_fabsf(value34) < 1.9073486328125e-06f;
    value30 = word3 ? 0.0f : value34;
    store<F32>(frame, 16, value30);
    word3 = __builtin_fabsf(value33) < 1.9073486328125e-06f;
    value33 = word3 ? 0.0f : value33;
    store<F32>(frame, 20, value33);
    value41 = F64(value33);
    store<F64>(frame, 504, value41);
    store<F64>(frame, 496, F64(value30));
    store<F64>(frame, 488, F64(value29));
    store<F64>(frame, 480, F64(value26));
    store<F64>(frame, 472, F64(value28));
    store<F64>(frame, 464, F64(value27));
    value1 = recordwriters933((frame + 64u), (frame + 464u));
    word0 = value1;
    if (word0 == 2u) {
        store<F32>(frame, 420, F32(load<F64>(frame, 72)));
        store<F32>(frame, 416, F32(load<F64>(frame, 64)));
        store<F32>(frame, 428, F32(load<F64>(frame, 88)));
        store<F32>(frame, 424, F32(load<F64>(frame, 80)));
    }
    store<F64>(frame, 472, value41);
    store<F64>(frame, 464, F64(load<F32>(frame, 16)));
    store<F64>(frame, 488, F64(value25));
    store<F64>(frame, 480, F64(load<F32>(frame, 24)));
    store<F64>(frame, 504, F64(value32));
    store<F64>(frame, 496, F64(load<F32>(frame, 32)));
    value4 = recordwriters933((frame + 64u), (frame + 464u));
    word0 = value4;
    if (word0 == 2u) {
        store<F32>(frame, 436, F32(load<F64>(frame, 72)));
        store<F32>(frame, 432, F32(load<F64>(frame, 64)));
        store<F32>(frame, 444, F32(load<F64>(frame, 88)));
        store<F32>(frame, 440, F32(load<F64>(frame, 80)));
    }
    --value1;
    word0 = value1;
    if (!word0) goto done10;
    value6 = value4 - 1u;
    value10 = S32((1u << (value6 & 31))) >> (1 & 31);
    value8 = value10 == 1u;
    value9 = value8 ? value20 : value21;
    value4 = frame + 416u;
    value13 = S32((1u << (value1 & 31))) >> (1 & 31);
    value12 = value13 == 1u;
    value2 = value12 ? value4 : frame;
    value16 = value8 ? value4 : frame;
    value1 = 0u;
    do {
        value4 = value2 + (value1 << 3);
        real2 = load<F32>(value4, 0);
        value57 = load<U64>(value4, 0);
        word3 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value4, 0, (word3 ? 0.0f : real2));
        real2 = load<F32>(value4, 4);
        word3 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value4, 4, (word3 ? 0.0f : real2));
        value4 = U32(value1 == value13);
        ++value1;
    } while (!value4);
    if (value12) {
        real0 = load<F32>(value2, 0);
        real1 = load<F32>(frame, 420);
        real2 = load<F32>(frame, 424);
        real3 = load<F32>(frame, 428);
        value4 = values554(real0, real1, real2, real3);
        if (!value6) goto done10;
        value1 = 0u;
        if (!value4) goto done44;
        goto done10;
    }
    value1 = 0u;
    if (!value6) goto done10;
done44:;
    do {
        value4 = value9 + (value1 << 3);
        real2 = load<F32>(value4, 0);
        value57 = load<U64>(value4, 0);
        word3 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value4, 0, (word3 ? 0.0f : real2));
        real2 = load<F32>(value4, 4);
        word3 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value4, 4, (word3 ? 0.0f : real2));
        value4 = U32(value1 == value10);
        ++value1;
    } while (!value4);
    if (value8) {
        real0 = load<F32>(value16, 16);
        real1 = load<F32>(frame, 436);
        real2 = load<F32>(frame, 440);
        real3 = load<F32>(frame, 444);
        if (values554(real0, real1, real2, real3)) goto done10;
    }
    recordwriters1019(value7, value13, value2, 1.0f);
    recordwriters1019(value7, value10, value9, 1.0f);
    goto done9;
done17:;
    value4 = value11 + 4u;
    value28 = load<F32>(value11, 0);
    value32 = load<F32>(value5, 8);
    value27 = load<F32>(value5, 0);
    value25 = value32 - value27;
    value29 = load<F32>(value5, 16);
    real0 = value25 * (value29 - value32);
    value30 = load<F32>(value5, 12);
    value26 = load<F32>(value5, 4);
    value31 = value30 - value26;
    real1 = value31;
    value33 = load<F32>(value5, 20);
    real2 = value33;
    if (!U32((real0 + (real1 * (real2 - value30))) < 0.0f)) goto done11;
    real0 = value25;
    value25 = ((value27 - value32) - value32) + value29;
    real1 = value31;
    value31 = ((value26 - value30) - value30) + value33;
    value34 = (real0 * value25) + (real1 * value31);
    if (value34 >= 0.0f) goto done11;
    value25 = (value25 * value25) + (value31 * value31);
    real0 = value25;
    value31 = -value34;
    if (real0 <= value31) goto done11;
    value25 = value31 / value25;
    if (!U32(value25 > 0.0f)) goto done11;
    if (!U32(value25 < 1.0f)) goto done11;
    wide1 = U64(U32(__builtin_bit_cast(U32, value29)));
    store<U64>(frame, 508, (wide1 | (U64(U32(__builtin_bit_cast(U32, value33))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, value27)));
    store<U64>(frame, 464, (wide1 | (U64(U32(__builtin_bit_cast(U32, value26))) << (32ull & 63))));
    value31 = value28 - value28;
    value31 = U32(value28 > 0.0f) ? (U32(value31 == value31) ? value28 : 1.0f) : 1.0f;
    value30 = value31 * value30;
    value38 = ((value33 - value30) * value25) + value30;
    value34 = ((1.0f - value31) * value25) + value31;
    value36 = value38 / value34;
    store<F32>(frame, 504, value36);
    value35 = value31 * value32;
    value40 = ((value29 - value35) * value25) + value35;
    value37 = value40 / value34;
    store<F32>(frame, 500, value37);
    value30 = ((value30 - value26) * value25) + value26;
    value32 = ((value31 + -1.0f) * value25) + 1.0f;
    value31 = value30 / value32;
    store<F32>(frame, 476, value31);
    value35 = ((value35 - value27) * value25) + value27;
    value39 = value35 / value32;
    store<F32>(frame, 472, value39);
    real1 = ((value38 - value30) * value25) + value30;
    value38 = ((value34 - value32) * value25) + value32;
    value30 = real1 / value38;
    store<F32>(frame, 496, value30);
    value25 = (((value40 - value35) * value25) + value35) / value38;
    store<F32>(frame, 492, value25);
    store<F32>(frame, 484, value30);
    store<F32>(frame, 480, value25);
    rootvalue = __builtin_sqrtf(value38);
    value34 = value34 / rootvalue;
    store<F32>(frame, 516, value34);
    value32 = value32 / rootvalue;
    store<F32>(frame, 488, value32);
    real0 = ((((((((((((value27 - value27) * value26) * value39) * value31) * value25) * value30) * value32) * value25) * value30) * value37) * value36) * value29) * value33;
    value35 = real0 * value34;
    if (value35 != value35) {
        if (load<U8>(input, 76)) {
            word1 = load<U32>(value7, 0);
            word1 = load<U32>(word1, 0);
            value2 = load<U32>(word1, 0);
            value1 = load<U32>(value2, 4);
            value6 = (0u - value1) & 3u;
            word0 = value6;
            if ((word0 | 16u) > (load<U32>(value2, 8) - value1)) {
                browserhooks491(value2, 16u, 4u);
                value1 = load<U32>(value2, 4);
                value6 = (0u - value1) & 3u;
            }
            value1 = value1 + value6;
            store<U32>(value2, 4, (value1 + 16u));
            store<U64>(value1, 8, load<U64>(input, 68));
            store<U64>(value1, 0, load<U64>(input, 60));
            buffers633(load<U32>(input, 56), value1);
            store<U8>(input, 76, 0u);
        }
        buffers1363(load<U32>(value7, 0), value5, value28);
        value11 = value4;
        goto done9;
    }
    value41 = F64(value30);
    store<F64>(frame, 40, value41);
    value43 = F64(value25);
    store<F64>(frame, 32, value43);
    store<F64>(frame, 24, F64(value31));
    store<F64>(frame, 16, F64(value39));
    store<F64>(frame, 8, F64(value26));
    store<F64>(frame, 0, F64(value27));
    value1 = recordwriters933((frame + 64u), frame);
    word0 = value1;
    if (word0 == 2u) {
        store<F32>(frame, 420, F32(load<F64>(frame, 72)));
        store<F32>(frame, 416, F32(load<F64>(frame, 64)));
        store<F32>(frame, 428, F32(load<F64>(frame, 88)));
        store<F32>(frame, 424, F32(load<F64>(frame, 80)));
    }
    store<F64>(frame, 40, F64(value33));
    store<F64>(frame, 32, F64(value29));
    store<F64>(frame, 24, F64(value36));
    store<F64>(frame, 16, F64(value37));
    store<F64>(frame, 8, value41);
    store<F64>(frame, 0, value43);
    value1 = 1u << ((value1 - 1u) & 31);
    value2 = S32(value1) >> (1 & 31);
    value2 = U32(value2 == 2u) ? 3u : value2;
    value6 = U32(U32(S32(value1) > 3) ? U32(U32(value32 == 1.0f) ? 2u : value2) : value2);
    value1 = recordwriters933((frame + 64u), frame);
    word0 = value1;
    if (word0 == 2u) {
        store<F32>(frame, 444, F32(load<F64>(frame, 72)));
        store<F32>(frame, 440, F32(load<F64>(frame, 64)));
        store<F32>(frame, 452, F32(load<F64>(frame, 88)));
        store<F32>(frame, 448, F32(load<F64>(frame, 80)));
    }
    if (!value6) goto done11;
    value11 = 1u << ((value1 - 1u) & 31);
    value1 = S32(value11) >> (1 & 31);
    value8 = U32(value1 == 2u) ? 3u : value1;
    value9 = U32(U32(value34 == 1.0f) ? 2u : value8);
    value13 = value6 == 1u;
    value10 = value13 ? (frame + 416u) : (frame + 464u);
    value1 = value6 + 1u;
    value2 = value1 >> 2;
    word1 = value2;
    if (value6 >= word1) {
        value12 = value1 - value2;
        value1 = 0u;
        do {
            value2 = value10 + (value1 << 3);
            real2 = load<F32>(value2, 0);
            value57 = load<U64>(value2, 0);
            word3 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
            store<F32>(value2, 0, (word3 ? 0.0f : real2));
            real2 = load<F32>(value2, 4);
            word3 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
            store<F32>(value2, 4, (word3 ? 0.0f : real2));
            ++value1;
            word0 = value1;
        } while (word0 != value12);
    }
    value2 = U32(U32(S32(value11) > 3) ? value9 : value8);
    if (value13) {
        real0 = load<F32>(value10, 0);
        real1 = load<F32>(frame, 420);
        real2 = load<F32>(frame, 424);
        real3 = load<F32>(frame, 428);
        value1 = values554(real0, real1, real2, real3);
        if (!value2) goto done11;
        if (!value1) goto done55;
        goto done11;
    }
    if (!value2) goto done11;
done55:;
    value9 = value2 == 1u;
    value8 = value9 ? value22 : value23;
    value1 = value2 + 1u;
    value11 = value1 >> 2;
    if (value2 >= value11) {
        value13 = value1 - value11;
        value1 = 0u;
        do {
            value11 = value8 + (value1 << 3);
            real2 = load<F32>(value11, 0);
            value57 = load<U64>(value11, 0);
            word3 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
            store<F32>(value11, 0, (word3 ? 0.0f : real2));
            real2 = load<F32>(value11, 4);
            word3 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
            store<F32>(value11, 4, (word3 ? 0.0f : real2));
            ++value1;
            word0 = value1;
        } while (word0 != value13);
    }
    if (value9) {
        real0 = load<F32>(value8, 0);
        real1 = load<F32>(frame, 444);
        real2 = load<F32>(frame, 448);
        real3 = load<F32>(frame, 452);
        if (values554(real0, real1, real2, real3)) goto done11;
    }
    recordwriters1019(value7, value6, value10, load<F32>(frame, 488));
    recordwriters1019(value7, value2, value8, load<F32>(frame, 516));
    value11 = value4;
    goto done9;
done16:;
    value4 = value5;
    value25 = load<F32>((value4 + 28u), 0u);
    value48 = F64(value25);
    value27 = load<F32>(value4, 24);
    value51 = F64(value27);
    value52 = F64((load<F32>((value4 + 20u), 0u)));
    value44 = F64(load<F32>(value4, 16));
    value49 = F64((load<F32>((value4 + 12u), 0u)));
    value41 = F64(load<F32>(value4, 8));
    value28 = load<F32>((value4 + 4u), 0u);
    value45 = F64(value28);
    value26 = load<F32>(value4, 0);
    value43 = F64(value26);
    if (value26 <= value27) {
        if (!U32((value43 - value41) < 8.881784197001252e-16)) goto done60;
        if (!U32((value41 - value51) < 8.881784197001252e-16)) goto done60;
        if (!U32((value43 - value44) < 8.881784197001252e-16)) goto done60;
        if ((value44 - value51) < 8.881784197001252e-16) goto done61;
        goto done60;
    }
    if (!U32((value41 - value43) < 8.881784197001252e-16)) goto done60;
    if (!U32((value51 - value41) < 8.881784197001252e-16)) goto done60;
    if (!U32((value44 - value43) < 8.881784197001252e-16)) goto done60;
    if (!U32((value51 - value44) < 8.881784197001252e-16)) goto done60;
done61:;
    if (value25 >= value28) {
        if (!U32((value45 - value49) < 8.881784197001252e-16)) goto done60;
        if (!U32((value49 - value48) < 8.881784197001252e-16)) goto done60;
        if (!U32((value45 - value52) < 8.881784197001252e-16)) goto done60;
        if (!U32((value52 - value48) < 8.881784197001252e-16)) goto done60;
        goto done12;
    }
    if (!U32((value49 - value45) < 8.881784197001252e-16)) goto done60;
    if (!U32((value48 - value49) < 8.881784197001252e-16)) goto done60;
    if (!U32((value52 - value45) < 8.881784197001252e-16)) goto done60;
    if ((value48 - value52) < 8.881784197001252e-16) goto done12;
done60:;
    value53 = value49 - value45;
    value47 = (((value41 * value45) - (value43 * value49)) + (((value43 - value41) * value52) + (value53 * value44))) * 3.0;
    value46 = ((value43 * value48) - (value45 * value51)) + (((value45 - value48) * value41) + ((value51 - value43) * value49));
    value42 = value47 - value46;
    decimal0 = value42;
    value50 = __builtin_fabs(value47);
    value54 = __builtin_fabs(value42);
    value55 = value48 - value52;
    value46 = (((value51 * value52) - (value48 * value44)) + (((value44 - value51) * value45) + (value55 * value43))) + (value42 - value46);
    value42 = __builtin_fabs(value46);
    value42 = U32(value42 < value54) ? value54 : value42;
    wide1 = 9218868437227405311ull - U64(__builtin_bit_cast(U64, (U32(value42 < value50) ? value50 : value42)));
    value50 = __builtin_bit_cast(F64, (wide1 & 9218868437227405312ull));
    value42 = decimal0 * value50;
    value46 = value46 * value50;
    if (value46 != 0.0) {
        value47 = value47 * value50;
        value50 = ((value42 * 3.0) * value42) + (value47 * (value46 * -4.0));
        decimal0 = value50;
        if (!U32(decimal0 < 0.0)) goto done64;
        value47 = (value42 * value42) - (value46 * value47);
        value47 = value47 + value47;
        decimal0 = value47;
        decimal1 = value47;
        rootvalue2 = __builtin_sqrt((-value50));
        value47 = value42 + __builtin_copysign(rootvalue2, value42);
        value54 = value46 * value47;
        value42 = __builtin_copysign(decimal0, (decimal1 * value54));
        value56 = -value42;
        value50 = value46 + value46;
        decimal2 = value47 * __builtin_copysign(value54, value50);
        value1 = decimal2 > (value42 * __builtin_fabs(value50));
        value42 = value1 ? value56 : value47;
        value54 = -__builtin_fabs(value54);
        value46 = value1 ? value54 : value50;
        if (value46 >= 0.0) {
            if (!U32((0.0 - value42) < 7.62939453125e-06)) goto done64;
            if ((value42 - value46) < 7.62939453125e-06) goto done66;
            goto done64;
        }
        if (!U32(value42 < 7.62939453125e-06)) goto done64;
        if (!U32((value46 - value42) < 7.62939453125e-06)) goto done64;
    done66:;
        value47 = value1 ? value47 : value56;
        value50 = value1 ? value50 : value54;
        decimal0 = value50;
        if (decimal0 >= 0.0) {
            if (!U32((0.0 - value47) < 7.62939453125e-06)) goto done64;
            if ((value47 - value50) < 7.62939453125e-06) goto done68;
            goto done64;
        }
        if (!U32(value47 < 7.62939453125e-06)) goto done64;
        if (!U32((value50 - value47) < 7.62939453125e-06)) goto done64;
    done68:;
        value25 = F32((((value42 * value50) + (value46 * value47)) / ((value46 + value46) * value50)));
        store<F32>(frame, 416, value25);
        value8 = U32(U32(value25 < 1.0f) & U32(value25 > 0.0f));
        goto done13;
    }
    if (value42 == 0.0) goto done12;
done64:;
    value42 = (value44 - (value41 + value41)) + value43;
    value48 = (((value49 - value52) * 3.0) + value48) - value45;
    value46 = (((value41 - value44) * 3.0) + value51) - value43;
    value45 = (value52 - (value49 + value49)) + value45;
    value43 = value41 - value43;
    value6 = recordwriters573(((value42 * value48) - (value46 * value45)), ((value43 * value48) - (value46 * value53)), ((value43 * value45) - (value42 * value53)), (frame + 464u));
    decimal1 = ((value42 * 3.0) * value46) + ((value45 * 3.0) * value48);
    decimal2 = (((value42 + value42) * value42) + (value43 * value46)) + (((value45 + value45) * value45) + (value53 * value48));
    value1 = mathusers1158(((value46 * value46) + (value48 * value48)), decimal1, decimal2, ((value43 * value42) + (value53 * value45)), (frame + 64u));
    if (value6 == 2u) {
        if (S32(value1) <= 0) goto done12;
        value2 = 0u;
        value43 = load<F64>(frame, 472);
        value44 = load<F64>(frame, 464);
        do {
            value41 = load<F64>(((frame + 64u) + (value2 << 3)), 0u);
            if (!(!U32(((value44 - value41) * (value43 - value41)) <= 0.0))) goto branch72;
            ++value2;
            word1 = value2;
        } while (value1 != word1);
        goto done12;
    branch72:;
        value25 = F32(value41);
        store<F32>(frame, 416, value25);
        value8 = U32(U32(value25 < 1.0f) & U32(value25 > 0.0f));
        goto done13;
    }
    if (S32(value1) <= 0) {
        value8 = 0u;
        goto done14;
    }
    rootvalue3 = __builtin_sqrt(((value43 * value43) + (value53 * value53)));
    value41 = value44 - value41;
    value49 = value52 - value49;
    decimal0 = rootvalue3 + (__builtin_sqrt(((value41 * value41) + (value49 * value49))));
    value45 = value51 - value44;
    value44 = (decimal0 + (__builtin_sqrt(((value45 * value45) + (value55 * value55))))) * 0.00390625;
    value51 = value44 + value44;
    value49 = value49 + value49;
    value52 = value41 + value41;
    value2 = 0u;
    value8 = 0u;
    do {
        value41 = load<F64>(((frame + 64u) + (value2 << 3)), 0u);
        if (value41 <= 0.0) goto done75;
        if (value41 >= 1.0) goto done75;
        value44 = 1.0 - value41;
        value48 = (((value45 * value41) * value41) + (((value43 * value44) * value44) + (value44 * (value52 * value41)))) * 3.0;
        decimal0 = value48;
        value44 = (((value55 * value41) * value41) + (((value53 * value44) * value44) + (value44 * (value49 * value41)))) * 3.0;
        if (!U32((__builtin_sqrt(((decimal0 * value48) + (value44 * value44)))) < value51)) goto done75;
        store<F32>(((frame + 416u) + (value8 << 2)), 0u, F32(value41));
        ++value8;
    done75:;
        ++value2;
        word1 = value2;
    } while (value1 != word1);
    goto done14;
done15:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value2 = load<U32>(word1, 0);
        value1 = load<U32>(value2, 4);
        value4 = (0u - value1) & 3u;
        word0 = value4;
        if ((word0 | 16u) > (load<U32>(value2, 8) - value1)) {
            browserhooks491(value2, 16u, 4u);
            value1 = load<U32>(value2, 4);
            value4 = (0u - value1) & 3u;
        }
        value1 = value1 + value4;
        store<U32>(value2, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    value1 = load<U32>(value7, 0);
    word0 = value1;
    if (!word0) goto done78;
    if (!load<U32>(value1, 244)) goto done78;
    store<U64>(value1, 232, load<U64>(value1, 184));
    store<U64>(value1, 224, load<U64>(value1, 176));
    value2 = load<U32>(value1, 164);
    if (value2) {
        value25 = load<F32>(value1, 224);
        do {
            value28 = load<F32>(value2, 180);
            value26 = load<F32>(value2, 176);
            value29 = load<F32>(value2, 172);
            value27 = load<F32>(value2, 168);
            real0 = value27;
            if (real0 < value25) {
                store<F32>(value1, 224, value27);
                value25 = value27;
            }
            if (value29 < load<F32>(value1, 228)) {
                store<F32>(value1, 228, value29);
            }
            if (value26 > load<F32>(value1, 232)) {
                store<F32>(value1, 232, value26);
            }
            if (value28 > load<F32>(value1, 236)) {
                store<F32>(value1, 236, value28);
            }
            value2 = load<U32>(value2, 156);
        } while (value2);
    }
    recordwriters1020(value7);
    store<U32>(value7, 0, 0u);
done78:;
    value14 = 0u;
    value2 = load<U8>(value15, 0);
    word0 = value2;
    if (word0 != 6u) goto repeat7;
    recordwriters1020(value7);
    goto done3;
done14:;
    if (value6 != 1u) goto done13;
    if (value8) goto done13;
    value25 = F32(load<F64>(frame, 464));
    store<F32>(frame, 416, value25);
    value8 = U32(U32(value25 < 1.0f) & U32(value25 > 0.0f));
done13:;
    if (!value8) goto done12;
    if (S32(value8) >= 2) {
        value1 = value8 & 1073741823u;
        recordwriters1847((64u - (U32(__builtin_clzg((value1 - 2u), 32)) << 1)), (frame + 416u), value1);
        value1 = 0u;
        goto done85;
    }
    value1 = 0u;
    if (S32(value8) < 0) goto done9;
done85:;
    do {
        value6 = (frame + 64u) + (value1 * 88u);
        word0 = value6;
        if (value1) {
            real1 = load<F32>(((value1 << 2) + frame), 412u);
            goto done88;
        }
        real1 = 0.0f;
    done88:;
        value41 = F64(real1);
        store<F64>(word0, 0, value41);
        value25 = 1.0f;
        word0 = value6;
        if (S32(value1) < S32(value8)) {
            real1 = load<F32>(((frame + 416u) + (value1 << 2)), 0u);
            goto done89;
        }
        real1 = 1.0f;
    done89:;
        value43 = F64(real1);
        store<F64>(word0, 8, value43);
        store<F64>(frame, 464, F64(load<F32>(value5, 0)));
        store<F64>(frame, 472, F64(load<F32>(value5, 4)));
        store<F64>(frame, 480, F64(load<F32>(value5, 8)));
        store<F64>(frame, 488, F64(load<F32>(value4, 12)));
        store<F64>(frame, 496, F64(load<F32>(value5, 16)));
        store<F64>(frame, 504, F64(load<F32>(value4, 20)));
        store<F64>(frame, 512, F64(load<F32>(value5, 24)));
        store<F64>(frame, 520, F64(load<F32>(value4, 28)));
        recordwriters1359(frame, (frame + 464u), value41, value43);
        value25 = F32(load<F64>(frame, 0));
        word3 = __builtin_fabsf(value25) < 1.9073486328125e-06f;
        value25 = word3 ? 0.0f : value25;
        store<F32>(value6, 16, value25);
        value27 = F32(load<F64>(frame, 8));
        word3 = __builtin_fabsf(value27) < 1.9073486328125e-06f;
        value27 = word3 ? 0.0f : value27;
        store<F32>(value6, 20, value27);
        value28 = F32(load<F64>(frame, 16));
        word3 = __builtin_fabsf(value28) < 1.9073486328125e-06f;
        value28 = word3 ? 0.0f : value28;
        store<F32>(value6, 24, value28);
        value26 = F32(load<F64>(frame, 24));
        word3 = __builtin_fabsf(value26) < 1.9073486328125e-06f;
        value26 = word3 ? 0.0f : value26;
        store<F32>(value6, 28, value26);
        value29 = F32(load<F64>(frame, 32));
        word3 = __builtin_fabsf(value29) < 1.9073486328125e-06f;
        value29 = word3 ? 0.0f : value29;
        store<F32>(value6, 32, value29);
        value33 = F32(load<F64>(frame, 40));
        word3 = __builtin_fabsf(value33) < 1.9073486328125e-06f;
        value33 = word3 ? 0.0f : value33;
        store<F32>(value6, 36, value33);
        value32 = F32(load<F64>(frame, 48));
        word3 = __builtin_fabsf(value32) < 1.9073486328125e-06f;
        value32 = word3 ? 0.0f : value32;
        store<F32>(value6, 40, value32);
        value30 = F32(load<F64>(frame, 56));
        word3 = __builtin_fabsf(value30) < 1.9073486328125e-06f;
        value30 = word3 ? 0.0f : value30;
        store<F32>(value6, 44, value30);
        value25 = (((((((value25 - value25) * value27) * value28) * value26) * value29) * value33) * value32) * value30;
        if (value25 != value25) goto done2;
        value2 = value6 + 16u;
        value10 = value6 + 48u;
        value9 = recordwriters1360(value2, value10);
        store<U32>(value6, 80, value9);
        word0 = value6;
        word1 = 0u;
        if (!value9) goto done90;
        value2 = U32(value9 == 4u) ? value2 : value10;
        real3 = load<F32>(value2, 0);
        value57 = load<U64>(value2, 0);
        word4 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 0, (word4 ? 0.0f : real3));
        real3 = load<F32>(value2, 4);
        word4 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 4, (word4 ? 0.0f : real3));
        value12 = value9 + 1u;
        value12 = value12 - (value12 >> 2);
        word1 = value12;
        if (word1 == 1u) goto done91;
        real3 = load<F32>(value2, 8);
        value57 = load<U64>(value2, 8);
        word4 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 8, (word4 ? 0.0f : real3));
        real3 = load<F32>(value2, 12);
        word4 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 12, (word4 ? 0.0f : real3));
        if (value12 == 2u) goto done91;
        real3 = load<F32>(value2, 16);
        value57 = load<U64>(value2, 16);
        word4 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 16, (word4 ? 0.0f : real3));
        real3 = load<F32>(value2, 20);
        word4 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 20, (word4 ? 0.0f : real3));
        if (value12 == 3u) goto done91;
        real3 = load<F32>(value2, 24);
        value57 = load<U64>(value2, 24);
        word4 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 24, (word4 ? 0.0f : real3));
        real3 = load<F32>(value2, 28);
        word4 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 28, (word4 ? 0.0f : real3));
        if (value12 == 4u) goto done91;
        real3 = load<F32>(value2, 32);
        value57 = load<U64>(value2, 32);
        word4 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 32, (word4 ? 0.0f : real3));
        real3 = load<F32>(value2, 36);
        word4 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
        store<F32>(value2, 36, (word4 ? 0.0f : real3));
    done91:;
        word1 = 1u;
        if (value9 != 1u) goto done90;
        real1 = load<F32>(value2, 0);
        real2 = load<F32>(value10, 4);
        real3 = load<F32>(value10, 8);
        real4 = load<F32>(value10, 12);
        word1 = values554(real1, real2, real3, real4) ^ 1u;
    done90:;
        store<U8>(word0, 84, word1);
        value2 = U32(value1 == value8);
        ++value1;
    } while (!value2);
    value12 = U32(U32(S32(value8) < 3) ? value8 : 3u);
    value6 = 0u;
    do {
        value9 = (frame + 64u) + (value6 * 88u);
        word0 = value9;
        if (load<U8>(word0, 84)) {
            value1 = value6;
            do {
                value2 = value1;
                word0 = value2;
                if (S32(word0) <= 0) {
                    value2 = 0u;
                    goto done95;
                }
                value1 = value2 - 1u;
                word1 = value1;
            } while (!U32(load<U8>(((frame + 64u) + (word1 * 88u)), 84u)));
        done95:;
            value4 = value6;
            word0 = value4;
            if (S32(word0) > S32(value2)) {
                value1 = (frame + 64u) + (value2 * 88u);
                store<F64>(value9, 0, load<F64>(value1, 0));
                store<U64>(value9, 16, load<U64>(value1, 16));
            }
            value10 = U32(U32(S32(value6) < S32(value12)) ? value12 : value6);
            do {
                value1 = value4;
                word1 = value1;
                if (value10 == word1) {
                    value1 = value10;
                    goto done99;
                }
                value4 = value1 + 1u;
                word1 = value4;
            } while (!U32(load<U8>(((frame + 64u) + (word1 * 88u)), 84u)));
        done99:;
            if (value1 > value6) {
                value1 = (frame + 64u) + (value1 * 88u);
                store<F64>(value9, 8, load<F64>(value1, 8));
                store<U64>(value9, 40, load<U64>(value1, 40));
                goto done102;
            }
            if (S32(value2) < S32(value6)) goto done102;
            value4 = load<U32>(value9, 80);
            goto done101;
        done102:;
            value4 = recordwriters1360((value9 + 16u), (value9 + 48u));
            store<U32>(value9, 80, value4);
        done101:;
            if (!value4) goto done2;
            value10 = U32(U32(value4 == 4u) ? (value9 + 16u) : (value9 + 48u));
            value1 = value4 + 1u;
            value2 = S32(value1) >> (2 & 31);
            word1 = value2;
            if (S32(value4) >= S32(word1)) {
                value16 = value1 - value2;
                value1 = 0u;
                do {
                    value2 = value10 + (value1 << 3);
                    real2 = load<F32>(value2, 0);
                    value57 = load<U64>(value2, 0);
                    word3 = (__builtin_bit_cast(F32, (U32(value57) & 2147483647u))) < 1.9073486328125e-06f;
                    store<F32>(value2, 0, (word3 ? 0.0f : real2));
                    real2 = load<F32>(value2, 4);
                    word3 = (__builtin_bit_cast(F32, ((U32((value57 >> (32ull & 63)))) & 2147483647u))) < 1.9073486328125e-06f;
                    store<F32>(value2, 4, (word3 ? 0.0f : real2));
                    ++value1;
                    word0 = value1;
                } while (word0 != value16);
            }
            if (value4 == 1u) {
                real0 = load<F32>(value10, 0);
                real1 = load<F32>(value9, 52);
                real2 = load<F32>(value9, 56);
                real3 = load<F32>(value9, 60);
                if (values554(real0, real1, real2, real3)) goto done2;
            }
            recordwriters1019(value7, load<U32>(value9, 80), value10, 1.0f);
        }
        value1 = U32(value6 == value8);
        ++value6;
    } while (!value1);
    goto done9;
done12:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value2 = load<U32>(word1, 0);
        value1 = load<U32>(value2, 4);
        value4 = (0u - value1) & 3u;
        word0 = value4;
        if ((word0 | 16u) > (load<U32>(value2, 8) - value1)) {
            browserhooks491(value2, 16u, 4u);
            value1 = load<U32>(value2, 4);
            value4 = (0u - value1) & 3u;
        }
        value1 = value1 + value4;
        store<U32>(value2, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    buffers1851(load<U32>(value7, 0), value5);
    goto done9;
done11:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value2 = load<U32>(word1, 0);
        value1 = load<U32>(value2, 4);
        value6 = (0u - value1) & 3u;
        word0 = value6;
        if ((word0 | 16u) > (load<U32>(value2, 8) - value1)) {
            browserhooks491(value2, 16u, 4u);
            value1 = load<U32>(value2, 4);
            value6 = (0u - value1) & 3u;
        }
        value1 = value1 + value6;
        store<U32>(value2, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    buffers1363(load<U32>(value7, 0), value5, value28);
    value11 = value4;
    goto done9;
done10:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value2 = load<U32>(word1, 0);
        value1 = load<U32>(value2, 4);
        value4 = (0u - value1) & 3u;
        word0 = value4;
        if ((word0 | 16u) > (load<U32>(value2, 8) - value1)) {
            browserhooks491(value2, 16u, 4u);
            value1 = load<U32>(value2, 4);
            value4 = (0u - value1) & 3u;
        }
        value1 = value1 + value4;
        store<U32>(value2, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    buffers1849(load<U32>(value7, 0), value5);
done9:;
    value5 = value5 + ((value17 - ((value17 + 1u) >> 2)) << 3);
    value2 = load<U8>(value15, 0);
    word0 = value2;
    if (word0 != 6u) goto repeat7;
branch5:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value4 = load<U32>(word1, 0);
        value1 = load<U32>(value4, 4);
        value5 = (0u - value1) & 3u;
        if ((value5 | 16u) > (load<U32>(value4, 8) - value1)) {
            browserhooks491(value4, 16u, 4u);
            value1 = load<U32>(value4, 4);
            value5 = (0u - value1) & 3u;
        }
        value1 = value1 + value5;
        store<U32>(value4, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    if (!value14) goto done3;
done4:;
    if (!load<U32>(value14, 244)) goto done3;
    if (load<U8>(input, 97)) goto done3;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value4 = load<U32>(word1, 0);
        value1 = load<U32>(value4, 4);
        value5 = (0u - value1) & 3u;
        if ((value5 | 16u) > (load<U32>(value4, 8) - value1)) {
            browserhooks491(value4, 16u, 4u);
            value1 = load<U32>(value4, 4);
            value5 = (0u - value1) & 3u;
        }
        value1 = value1 + value5;
        store<U32>(value4, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    value1 = load<U32>(value7, 0);
    word0 = value1;
    if (!word0) goto done3;
    if (!load<U32>(value1, 244)) goto done3;
    store<U64>(value1, 232, load<U64>(value1, 184));
    store<U64>(value1, 224, load<U64>(value1, 176));
    value2 = load<U32>(value1, 164);
    if (value2) {
        value25 = load<F32>(value1, 224);
        do {
            value28 = load<F32>(value2, 180);
            value26 = load<F32>(value2, 176);
            value29 = load<F32>(value2, 172);
            value27 = load<F32>(value2, 168);
            real0 = value27;
            if (real0 < value25) {
                store<F32>(value1, 224, value27);
                value25 = value27;
            }
            if (value29 < load<F32>(value1, 228)) {
                store<F32>(value1, 228, value29);
            }
            if (value26 > load<F32>(value1, 232)) {
                store<F32>(value1, 232, value26);
            }
            if (value28 > load<F32>(value1, 236)) {
                store<F32>(value1, 236, value28);
            }
            value2 = load<U32>(value2, 156);
        } while (value2);
    }
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value4 = load<U32>(word1, 0);
        value1 = load<U32>(value4, 4);
        value5 = (0u - value1) & 3u;
        if ((value5 | 16u) > (load<U32>(value4, 8) - value1)) {
            browserhooks491(value4, 16u, 4u);
            value1 = load<U32>(value4, 4);
            value5 = (0u - value1) & 3u;
        }
        value1 = value1 + value5;
        store<U32>(value4, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    store<U32>(value7, 0, 0u);
done3:;
    if (load<U8>(input, 76)) {
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value4 = load<U32>(word1, 0);
        value1 = load<U32>(value4, 4);
        value5 = (0u - value1) & 3u;
        if ((value5 | 16u) > (load<U32>(value4, 8) - value1)) {
            browserhooks491(value4, 16u, 4u);
            value1 = load<U32>(value4, 4);
            value5 = (0u - value1) & 3u;
        }
        value1 = value1 + value5;
        store<U32>(value4, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
    }
    value13 = 1u;
    value1 = load<U32>(value7, 0);
    word0 = value1;
    if (!word0) goto done2;
    if (load<U32>(value1, 244)) {
        store<U64>(value1, 232, load<U64>(value1, 184));
        store<U64>(value1, 224, load<U64>(value1, 176));
        value2 = load<U32>(value1, 164);
        if (value2) {
            value25 = load<F32>(value1, 224);
            do {
                value28 = load<F32>(value2, 180);
                value26 = load<F32>(value2, 176);
                value29 = load<F32>(value2, 172);
                value27 = load<F32>(value2, 168);
                real0 = value27;
                if (real0 < value25) {
                    store<F32>(value1, 224, value27);
                    value25 = value27;
                }
                if (value29 < load<F32>(value1, 228)) {
                    store<F32>(value1, 228, value29);
                }
                if (value26 > load<F32>(value1, 232)) {
                    store<F32>(value1, 232, value26);
                }
                if (value28 > load<F32>(value1, 236)) {
                    store<F32>(value1, 236, value28);
                }
                value2 = load<U32>(value2, 156);
            } while (value2);
        }
        if (!load<U8>(input, 76)) goto done127;
        word1 = load<U32>(value7, 0);
        word1 = load<U32>(word1, 0);
        value4 = load<U32>(word1, 0);
        value1 = load<U32>(value4, 4);
        value5 = (0u - value1) & 3u;
        if ((value5 | 16u) > (load<U32>(value4, 8) - value1)) {
            browserhooks491(value4, 16u, 4u);
            value1 = load<U32>(value4, 4);
            value5 = (0u - value1) & 3u;
        }
        value1 = value1 + value5;
        store<U32>(value4, 4, (value1 + 16u));
        store<U64>(value1, 8, load<U64>(input, 68));
        store<U64>(value1, 0, load<U64>(input, 60));
        buffers633(load<U32>(input, 56), value1);
        store<U8>(input, 76, 0u);
        goto done127;
    }
    value2 = load<U32>(input, 80);
    word1 = value2;
    if (value1 == word1) goto done2;
    do {
        input = value2;
        value2 = load<U32>(input, 220);
        word0 = value2;
    } while (word0 != value1);
    value7 = input + 220u;
done127:;
    store<U32>(value7, 0, 0u);
done2:;
    clientmem::popframe(frame, 528);
    return value13;
}

// 原函式 1299
void recordwriters1299(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, word0, word1;
    F64 value11 = 0;
    F32 value12 = 0, value13 = 0;
    frame = clientmem::pushframe(32);
    value4 = U32(load<U8>(arg3, 9));
    value5 = U32(load<U8>(arg1, 53));
    value6 = U32(load<U8>(arg3, 10));
    value7 = U32(load<U8>(arg1, 54));
    value8 = U32(load<U8>(arg3, 11));
    value9 = U32(load<U8>(arg3, 8));
    value10 = U32(load<U8>(arg1, 52));
    beginpath(load<U32>(arg2, 228));
    value12 = load<F32>(arg1, 32);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (value12 + 1.5f), 0.0f, 6.2831854820251465f, 0u);
    word0 = frame;
    value12 = 1.0f - (F32((F64(value8) / 255.0)));
    value13 = ((value12 * (F32((F64(value7) / 255.0)))) + (F32((F64(value6) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done3;
    }
    word1 = 0u;
done3:;
    arg3 = word1;
    value11 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done2;
    }
    word1 = 0u;
done2:;
    value6 = word1;
    store<U8>(word0, 14, word1);
    word0 = frame;
    value13 = ((value12 * (F32((F64(value5) / 255.0)))) + (F32((F64(value4) / 255.0)))) * 255.0f;
    if (U32(value13 < 4294967296.0f) & U32(value13 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value13);
        goto done7;
    }
    word1 = 0u;
done7:;
    value5 = word1;
    value11 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done6;
    }
    word1 = 0u;
done6:;
    store<U8>(word0, 25, word1);
    word0 = frame;
    value12 = ((value12 * (F32((F64(value10) / 255.0)))) + (F32((F64(value9) / 255.0)))) * 255.0f;
    if (U32(value12 < 4294967296.0f) & U32(value12 >= 0.0f)) {
        word1 = __builtin_wasm_trunc_u_i32_f32(value12);
        goto done11;
    }
    word1 = 0u;
done11:;
    value4 = word1;
    value11 = (__builtin_sqrt((F64(word1) / 255.0))) * 0.8999999985098839;
    value11 = values379(((value11 * value11) * 255.0));
    if (U32(value11 < 4294967296.0) & U32(value11 >= 0.0)) {
        word1 = __builtin_wasm_trunc_u_i32_f64(value11);
        goto done10;
    }
    word1 = 0u;
done10:;
    store<U8>(word0, 24, word1);
    store<U8>(frame, 26, value6);
    store<U16>(frame, 12, U32(load<U16>(frame, 24)));
    setfillcolor(arg2, (frame + 12u));
    fillpath(load<U32>(arg2, 228));
    beginpath(load<U32>(arg2, 228));
    value12 = load<F32>(arg1, 32);
    applytransform(arg2);
    arcpath(load<U32>(arg2, 228), 0.0f, 0.0f, (value12 + -1.5f), 0.0f, 6.2831854820251465f, 0u);
    store<U8>(frame, 10, arg3);
    store<U8>(frame, 17, value5);
    store<U8>(frame, 16, value4);
    store<U8>(frame, 18, arg3);
    store<U16>(frame, 8, U32(load<U16>(frame, 16)));
    setfillcolor(arg2, (frame + 8u));
    fillpath(load<U32>(arg2, 228));
    clientmem::popframe(frame, 32);
}

// 原函式 1302
void recordwriters1302(U32 arg1, U32 arg2) {
    U64 value2 = 0;
    store<U64>(arg1, 60, 1065353216ull);
    store<U8>(arg1, 56, 0u);
    store<U32>(arg1, 52, 0u);
    store<U8>(arg1, 48, 1u);
    store<U64>(arg1, 24, 1065353216ull);
    store<U64>(arg1, 16, 0ull);
    store<U64>(arg1, 8, 4575657221408423936ull);
    store<U64>(arg1, 0, 1065353216ull);
    store<U64>(arg1, 104, 1065353216ull);
    store<U64>(arg1, 80, 1065353216ull);
    store<U16>(arg1, 76, 0u);
    store<U32>(arg1, 72, 1092616192u);
    store<U64>(arg1, 40, 0ull);
    store<U64>(arg1, 32, 4575657221408423936ull);
    store<U16>(arg1, 68, 0u);
    store<U64>(arg1, 112, 4575657221408423936ull);
    store<U64>(arg1, 96, 0ull);
    store<U64>(arg1, 88, 4575657221408423936ull);
    store<U64>(arg1, 128, 0ull);
    store<U64>(arg1, 120, 0ull);
    store<U64>(arg1, 168, 4607182418800017408ull);
    store<U32>(arg1, 160, 0u);
    store<U64>(arg1, 136, 18446744073709551615ull);
    store<U8>(arg1, 177, 0u);
    store<U8>(arg1, 156, 0u);
    store<U8>(arg1, 148, 0u);
    store<U8>(arg1, 144, 0u);
    value2 = load<U64>(arg2, 0);
    store<U64>(arg1, 196, 0ull);
    store<U8>(arg1, 192, 0u);
    store<U64>(arg1, 184, value2);
    const F64 time_ms = clockms();
    store<U64>(arg1, 224, 18446744069414584321ull);
    store<U64>(arg1, 216, 4294967296ull);
    store<F64>(arg1, 208, time_ms);
}

// 原函式 1306
void recordwriters1306(U32 arg1, F64 arg2) {
    U32 value2 = 0, value3 = 0;
    U64 value4 = 0;
    F64 decimal0;
    value4 = __builtin_bit_cast(U64, arg2);
    value3 = U32((value4 >> (52ull & 63)));
    value2 = value3 & 2047u;
    if (!value2) {
        decimal0 = arg2 * 9.223372036854776e+18;
        value4 = __builtin_bit_cast(U64, decimal0);
        value2 = (U32((value4 >> (52ull & 63)))) & 2047u;
        value2 = value2 ? (value2 - 63u) : 2048u;
    }
    store<U32>(arg1, 12, (value3 & 2048u));
    store<U32>(arg1, 8, (value2 - 1076u));
    store<U64>(arg1, 0, (((value4 << (1ull & 63)) & 9007199254740990ull) | 9007199254740992ull));
}

// 原函式 1308
void recordwriters1308(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0;
    value3 = load<U32>(arg1, 16);
    if (!value3) {
        store<U32>(arg1, 36, 1u);
        store<U32>(arg1, 24, arg3);
        store<U32>(arg1, 16, arg2);
        return;
    }
    if (arg2 == value3) {
        if (load<U32>(arg1, 24) != 2u) goto done3;
        store<U32>(arg1, 24, arg3);
        return;
    }
    store<U8>(arg1, 54, 1u);
    store<U32>(arg1, 24, 2u);
    store<U32>(arg1, 36, (load<U32>(arg1, 36) + 1u));
done3:;
}

// 原函式 1309
void recordwriters1309(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    store<U8>(arg1, 53, 1u);
    if (load<U32>(arg1, 4) != arg3) goto done2;
    store<U8>(arg1, 52, 1u);
    arg3 = load<U32>(arg1, 16);
    if (!arg3) {
        store<U32>(arg1, 36, 1u);
        store<U32>(arg1, 24, arg4);
        store<U32>(arg1, 16, arg2);
        if (arg4 != 1u) goto done2;
        if (load<U32>(arg1, 48) == 1u) goto done3;
        goto done2;
    }
    if (arg2 == arg3) {
        arg3 = load<U32>(arg1, 24);
        if (arg3 == 2u) {
            store<U32>(arg1, 24, arg4);
            arg3 = arg4;
        }
        if (load<U32>(arg1, 48) != 1u) goto done2;
        if (arg3 == 1u) goto done3;
        goto done2;
    }
    store<U32>(arg1, 36, (load<U32>(arg1, 36) + 1u));
done3:;
    store<U8>(arg1, 54, 1u);
done2:;
}

// 原函式 1310
U32 writeuptofourdigits(U32 dest, U32 value) {
    if (value <= 99u) return writeuptotwodigits(dest, value);
    if (value <= 999u) {
        const U32 hundreds = udiv(value, 100u);
        store<U8>(dest, 0, hundreds + '0');
        ++dest;
        store<U16>(dest, 0, decimalpair(value - hundreds * 100u));
        return dest + 2u;
    }
    return writefourdigits(dest, value);
}

// 原函式 1312
void finishtextwrite(U32 dest, U32 data, U32 length) {
    if (textview{dest}.external()) store<U32>(dest, 4, length);
    else store<U8>(dest, 11, length);
    store<U8>(data + length, 0, 0u);
}

// 原函式 1313
U32 recordwriters1313(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(16);
    arg3 = recordwriters713((frame + 8u), arg3);
    arg2 = recordwriters1330(arg1, arg2);
    arg1 = load<U32>(arg3, 0);
    if (arg1) {
        word0 = load<U32>(6568924u, 0);
        if (arg1) {
            store<U32>(6568924u, 0, U32(U32(arg1 == 4294967295u) ? 6579704u : arg1));
        }
    }
    clientmem::popframe(frame, 16);
    return arg2;
}

// 原函式 1314
void recordwriters1314(U32 arg1, F64 arg2) {
    store<U16>(arg1, 404, 0u);
    store<U32>(arg1, 400, 4294967295u);
    store<U16>(arg1, 388, 0u);
    store<U64>(arg1, 260, 274877906944ull);
    store<U8>(arg1, 420, 0u);
    store<U8>(arg1, 408, 0u);
    store<U64>(arg1, 392, 4ull);
    store<U8>(arg1, 406, 0u);
    store<U32>(arg1, 376, (arg1 + 312u));
    store<U32>(arg1, 300, (arg1 + 268u));
    store<U64>(arg1, 380, 137438953472ull);
    store<U64>(arg1, 304, 274877906944ull);
    store<U8>(arg1, 424, 0u);
    store<U8>(arg1, 416, 0u);
    store<U32>(arg1, 256, arg1);
    owners677(arg1, 0.0, 0.0, arg2, 0.0, 6.283185307179586);
}

// 原函式 1316
void recordwriters1316(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, word0;
    value3 = load<U8>(arg1, 11);
    if (!((value3 & 128u) >> 7)) {
        value2 = 1u;
        value3 = value3 & 255u;
        if (value3 == 1u) goto done4;
        store<U8>(arg1, 11, (value3 + 1u));
        value2 = arg1;
        goto done2;
    }
    value3 = load<U32>(arg1, 4);
    word0 = value3;
    value2 = (load<U32>(arg1, 8) & 2147483647u) - 1u;
    if (!(word0 != value2)) {
    done4:;
        owners1680(arg1, value2, 1u, value2, value2);
        value3 = value2;
    }
    value2 = load<U32>(arg1, 0);
    store<U32>(arg1, 4, (value3 + 1u));
done2:;
    arg1 = value2 + (value3 << 2);
    store<U32>(arg1, 0, arg2);
    store<U32>(arg1, 4, 0u);
}

// 原函式 1319
U32 recordwriters1319(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11, U32 arg12) {
    U32 word0, word1;
    if (arg1 == arg6) {
        if (!load<U8>(arg2, 0)) goto done2;
        arg6 = 0u;
        store<U8>(arg2, 0, 0u);
        arg1 = load<U32>(arg5, 0);
        store<U32>(arg5, 0, (arg1 + 1u));
        store<U8>(arg1, 0, 46u);
        if (!textview{arg8}.size()) goto done3;
        arg1 = load<U32>(arg10, 0);
        word0 = arg1;
        if (S32((word0 - arg9)) > 159) goto done3;
        arg2 = load<U32>(arg11, 0);
        store<U32>(arg10, 0, (arg1 + 4u));
        store<U32>(arg1, 0, arg2);
        return 0u;
    }
    if (arg1 != arg7) goto done5;
    if (!textview{arg8}.size()) goto done5;
    if (!load<U8>(arg2, 0)) goto done2;
    arg6 = 0u;
    arg1 = load<U32>(arg10, 0);
    word0 = arg1;
    if (S32((word0 - arg9)) > 159) goto done3;
    arg2 = load<U32>(arg11, 0);
    store<U32>(arg10, 0, (arg1 + 4u));
    store<U32>(arg1, 0, arg2);
    store<U32>(arg11, 0, 0u);
    return 0u;
done5:;
    arg6 = 4294967295u;
    arg1 = (recordreaders1321(arg12, (arg12 + 128u), arg1)) - arg12;
    word0 = arg1;
    if (S32(word0) > 124) goto done3;
    arg7 = U32(load<U8>((U32(S32(arg1) >> (2 & 31)) + 4601936u), 0u));
    arg6 = arg1 & 4294967291u;
    word0 = arg6;
    if (word0 != 88u) {
        if (arg6 != 96u) goto done7;
        arg1 = load<U32>(arg5, 0);
        word1 = arg1;
        if (arg4 != word1) {
            arg6 = 4294967295u;
            word0 = U32(load<U8>((arg1 - 1u), 0u)) & 95u;
            if (word0 != (U32(load<U8>(arg3, 0)) & 127u)) goto done3;
        }
        store<U32>(arg5, 0, (arg1 + 1u));
        store<U8>(arg1, 0, arg7);
        return 0u;
    }
    store<U8>(arg3, 0, 80u);
    goto done6;
done7:;
    arg4 = arg7 & 95u;
    word0 = arg4;
    if (word0 != U32(load<U8>(arg3, 0))) goto done6;
    store<U8>(arg3, 0, (arg4 | 128u));
    if (!load<U8>(arg2, 0)) goto done6;
    store<U8>(arg2, 0, 0u);
    if (!textview{arg8}.size()) goto done6;
    arg2 = load<U32>(arg10, 0);
    word0 = arg2;
    if (S32((word0 - arg9)) > 159) goto done6;
    arg3 = load<U32>(arg11, 0);
    store<U32>(arg10, 0, (arg2 + 4u));
    store<U32>(arg2, 0, arg3);
done6:;
    arg2 = load<U32>(arg5, 0);
    store<U32>(arg5, 0, (arg2 + 1u));
    store<U8>(arg2, 0, arg7);
    arg6 = 0u;
    if (S32(arg1) > 84) goto done3;
    store<U32>(arg11, 0, (load<U32>(arg11, 0) + 1u));
done3:;
    return arg6;
done2:;
    return 4294967295u;
}

// 原函式 1322
U32 recordwriters1322(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9, U32 arg10, U32 arg11, U32 arg12) {
    U32 word0, word1;
    if (arg1 == arg6) {
        if (!load<U8>(arg2, 0)) goto done2;
        arg6 = 0u;
        store<U8>(arg2, 0, 0u);
        arg1 = load<U32>(arg5, 0);
        store<U32>(arg5, 0, (arg1 + 1u));
        store<U8>(arg1, 0, 46u);
        if (!textview{arg8}.size()) goto done3;
        arg1 = load<U32>(arg10, 0);
        word0 = arg1;
        if (S32((word0 - arg9)) > 159) goto done3;
        arg2 = load<U32>(arg11, 0);
        store<U32>(arg10, 0, (arg1 + 4u));
        store<U32>(arg1, 0, arg2);
        return 0u;
    }
    if (arg1 != arg7) goto done5;
    if (!textview{arg8}.size()) goto done5;
    if (!load<U8>(arg2, 0)) goto done2;
    arg6 = 0u;
    arg1 = load<U32>(arg10, 0);
    word0 = arg1;
    if (S32((word0 - arg9)) > 159) goto done3;
    arg2 = load<U32>(arg11, 0);
    store<U32>(arg10, 0, (arg1 + 4u));
    store<U32>(arg1, 0, arg2);
    store<U32>(arg11, 0, 0u);
    return 0u;
done5:;
    arg6 = 4294967295u;
    arg1 = (recordreaders1325(arg12, (arg12 + 32u), arg1)) - arg12;
    word0 = arg1;
    if (S32(word0) > 31) goto done3;
    arg7 = U32(load<U8>((arg1 + 4601936u), 0u));
    switch (((arg1 & 4294967294u) - 22u)) {
        case 0: goto done8;
        case 1: goto done7;
        case 2: goto done9;
        default: goto done7;
    }
done9:;
    arg1 = load<U32>(arg5, 0);
    word1 = arg1;
    if (arg4 != word1) {
        word0 = U32(load<U8>((arg1 - 1u), 0u)) & 95u;
        if (word0 != (U32(load<U8>(arg3, 0)) & 127u)) goto done3;
    }
    store<U32>(arg5, 0, (arg1 + 1u));
    store<U8>(arg1, 0, arg7);
    return 0u;
done8:;
    store<U8>(arg3, 0, 80u);
    goto done6;
done7:;
    arg4 = arg7 & 95u;
    word0 = arg4;
    if (word0 != U32(load<U8>(arg3, 0))) goto done6;
    store<U8>(arg3, 0, (arg4 | 128u));
    if (!load<U8>(arg2, 0)) goto done6;
    store<U8>(arg2, 0, 0u);
    if (!textview{arg8}.size()) goto done6;
    arg2 = load<U32>(arg10, 0);
    word0 = arg2;
    if (S32((word0 - arg9)) > 159) goto done6;
    arg3 = load<U32>(arg11, 0);
    store<U32>(arg10, 0, (arg2 + 4u));
    store<U32>(arg2, 0, arg3);
done6:;
    arg2 = load<U32>(arg5, 0);
    store<U32>(arg5, 0, (arg2 + 1u));
    store<U8>(arg2, 0, arg7);
    arg6 = 0u;
    if (S32(arg1) > 21) goto done3;
    store<U32>(arg11, 0, (load<U32>(arg11, 0) + 1u));
done3:;
    return arg6;
done2:;
    return 4294967295u;
}

// 原函式 1327
U32 recordwriters1327(U32 input) {
    U32 word0;
    store<U32>(input, 0, 4597800u);
    word0 = releasetextbuffer((input + 32u));
    return indirect669(input);
}

// 原函式 1330
U32 recordwriters1330(U32 arg1, U32 arg2) {
    U32 word0;
    if (arg1) {
        if (arg2 <= 127u) goto done2;
        word0 = load<U32>(6568924u, 0);
        if (!load<U32>(word0, 0)) {
            if ((arg2 & 4294967168u) == 57216u) goto done2;
            goto done4;
        }
        if (arg2 <= 2047u) {
            store<U8>(arg1, 1, ((arg2 & 63u) | 128u));
            store<U8>(arg1, 0, ((arg2 >> 6) | 192u));
            return 2u;
        }
        if (!U32(U32((arg2 & 4294959104u) != 57344u) & U32(arg2 >= 55296u))) {
            store<U8>(arg1, 2, ((arg2 & 63u) | 128u));
            store<U8>(arg1, 0, ((arg2 >> 12) | 224u));
            store<U8>(arg1, 1, (((arg2 >> 6) & 63u) | 128u));
            return 3u;
        }
        if ((arg2 - 65536u) <= 1048575u) {
            store<U8>(arg1, 3, ((arg2 & 63u) | 128u));
            store<U8>(arg1, 0, ((arg2 >> 18) | 240u));
            store<U8>(arg1, 2, (((arg2 >> 6) & 63u) | 128u));
            store<U8>(arg1, 1, (((arg2 >> 12) & 63u) | 128u));
            return 4u;
        }
    done4:;
        store<U32>(6568180u, 0, 25u);
        word0 = 4294967295u;
        goto done3;
    }
    word0 = 1u;
done3:;
    return word0;
done2:;
    store<U8>(arg1, 0, arg2);
    return 1u;
}

// 原函式 1331
U32 recordwriters1331(F32 arg1, U32 arg2) {
    U32 value2 = 0, frame = 0, value4 = 0, word0, word1;
    F64 value5 = 0, value6 = 0, value7 = 0, decimal2;
    frame = clientmem::pushframe(16);
    value4 = __builtin_bit_cast(U32, arg1);
    value2 = value4 & 2147483647u;
    word0 = value2;
    if (word0 <= 1305022426u) {
        value6 = F64(arg1);
        decimal2 = (value6 * 0.6366197723675814) + 6755399441055744.0;
        value5 = decimal2 + (-6755399441055744.0);
        value7 = (value6 + (value5 * -1.5707963109016418)) + (value5 * -1.5893254773528196e-08);
        store<F64>(arg2, 0, value7);
        value4 = U32(value7 < -0.7853981852531433);
        if (__builtin_fabs(value5) < 2147483648.0) {
            word0 = __builtin_wasm_trunc_s_i32_f64(value5);
            goto done4;
        }
        word0 = 2147483648u;
    done4:;
        value2 = word0;
        if (value4) {
            value5 = value5 + -1.0;
            store<F64>(arg2, 0, ((value6 + (value5 * -1.5707963109016418)) + (value5 * -1.5893254773528196e-08)));
            --value2;
            goto done2;
        }
        if (!U32(value7 > 0.7853981852531433)) goto done2;
        value5 = value5 + 1.0;
        store<F64>(arg2, 0, ((value6 + (value5 * -1.5707963109016418)) + (value5 * -1.5893254773528196e-08)));
        ++value2;
        goto done2;
    }
    if (value2 >= 2139095040u) {
        store<F64>(arg2, 0, (F64((arg1 - arg1))));
        value2 = 0u;
        goto done2;
    }
    word1 = value2;
    value2 = (value2 >> 23) - 150u;
    store<F64>(frame, 8, (F64((__builtin_bit_cast(F32, (word1 - (value2 << 23)))))));
    value2 = recordwriters1744((frame + 8u), frame, value2, 1u, 0u);
    value5 = load<F64>(frame, 0);
    if (S32(value4) < 0) {
        store<F64>(arg2, 0, (-value5));
        value2 = 0u - value2;
        goto done2;
    }
    store<F64>(arg2, 0, value5);
done2:;
    clientmem::popframe(frame, 16);
    return value2;
}

// 原函式 1332
void recordwriters1332(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word2;
    U64 value6 = 0, value7 = 0;
    frame = clientmem::pushframe(160);
    store<U32>(frame, 60, arg2);
    store<U32>(frame, 20, arg2);
    store<U32>(frame, 24, 4294967295u);
    value5 = frame + 16u;
    recordwriters714(value5, 0ull);
    recordwriters1747(frame, value5, arg4, 1u);
    value6 = load<U64>(frame, 8);
    value7 = load<U64>(frame, 0);
    if (arg3) {
        word2 = load<U32>(frame, 20);
        word2 = word2 + load<U32>(frame, 136);
        store<U32>(arg3, 0, (arg2 + (word2 - load<U32>(frame, 60))));
    }
    store<U64>(arg1, 8, value6);
    store<U64>(arg1, 0, value7);
    clientmem::popframe(frame, 160);
}

// 原函式 1333
void recordwriters1333(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    U32 word1;
    frame = clientmem::pushframe(240);
    store<U32>(frame, 0, arg1);
    value5 = 1u;
    if (S32(arg2) < 2) goto done2;
    value3 = arg1;
    do {
        value3 = value3 - 20u;
        value7 = arg2 - 2u;
        value6 = value3 - (load<U32>((arg3 + (value7 << 2)), 0u));
        word1 = value6;
        if (S32(recordreaders925(arg1, word1)) >= 0) {
            if (S32(recordreaders925(arg1, value3)) >= 0) goto done2;
        }
        word1 = value6;
        value6 = S32(recordreaders925(value6, value3)) >= 0;
        value3 = value6 ? word1 : value3;
        store<U32>((frame + (value5 << 2)), 0u, value3);
        ++value5;
        arg2 = value6 ? (arg2 - 1u) : value7;
        word0 = arg2;
    } while (S32(word0) > 1);
done2:;
    buffers1751(frame, value5);
    clientmem::popframe(frame, 240);
}

// 原函式 1340
void recordwriters1340(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, word0, word1, word2;
    value1 = load<U32>(input, 28);
    value2 = value1 - 1u;
    store<U32>(input, 28, value2);
    word0 = load<U32>(input, 4) << 16;
    word1 = load<U32>(input, 24);
    value4 = sdiv<S32>(word0, word1);
    word0 = load<U32>(input, 8) << 16;
    value10 = sdiv<S32>(word0, value1);
    if (value1) {
        value6 = sdiv<S32>(value10, 2u);
        value11 = sdiv<S32>(value4, 2u);
        value12 = value11 + value4;
        value13 = (value11 >> 14) & 262140u;
        value3 = load<U32>(input, 20);
        do {
            word0 = input;
            value5 = load<U32>(input, 24);
            if (value5) {
                value7 = value6 >> 16;
                value8 = load<U32>(input, 0);
                value9 = value5;
                value2 = value3;
                value1 = value11;
                if (value5 & 1u) {
                    word2 = (value8 + value13) + (load<U32>(input, 12) * value7);
                    store<U32>(value3, 0, load<U32>(word2, 0));
                    value2 = value3 + 4u;
                    value9 = value5 - 1u;
                    value1 = value12;
                }
                if (value5 != 1u) {
                    do {
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 0, load<U32>(word2, 0));
                        value1 = value1 + value4;
                        word2 = (value8 + (load<U32>(input, 12) * value7)) + ((value1 >> 14) & 262140u);
                        store<U32>(value2, 4, load<U32>(word2, 0));
                        value2 = value2 + 8u;
                        value1 = value1 + value4;
                        value9 = value9 - 2u;
                    } while (value9);
                }
                word1 = load<U32>(input, 28);
                goto done4;
            }
            word1 = value2;
        done4:;
            value1 = word1;
            value2 = word1 - 1u;
            store<U32>(word0, 28, value2);
            value6 = value6 + value10;
            value3 = value3 + load<U32>(input, 32);
        } while (value1);
        store<U32>(input, 20, value3);
    }
}

// 原函式 1345
void recordwriters1345(U32 arg1, U32 arg2) {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg2);
    indirect1789(0u, 3u, arg1, arg2);
    clientmem::popframe(frame, 16);
}

// 原函式 1352
U32 recordwriters1352(U32 arg1, U32 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F64 value8 = 0;
    store<F64>(arg1, 120, arg3);
    value8 = load<F64>(arg2, 128);
    store<F64>(arg1, 128, value8);
    if (arg3 != value8) {
        store<F64>(arg2, 128, arg3);
        if (load<F64>(arg2, 120) != arg3) goto done2;
        word0 = arg2;
        goto done3;
    }
    word0 = arg1;
done3:;
    store<U8>(word0, 144, 1u);
    return 0u;
done2:;
    store<U32>(arg1, 76, arg2);
    store<U32>(arg1, 80, load<U32>(arg2, 80));
    store<U8>(arg1, 146, U32(load<U8>(arg2, 146)));
    store<U8>(arg1, 147, U32(load<U8>(arg2, 147)));
    store<U32>(arg2, 80, arg1);
    value5 = load<U32>(arg1, 80);
    if (value5) {
        store<U32>(value5, 76, arg1);
    }
    value6 = load<U32>(arg2, 72);
    store<U32>(arg1, 72, 0u);
    if (value6) {
        arg2 = load<U32>(arg4, 4);
        value5 = 0u;
        do {
            value7 = load<U32>(value6, 0);
            value4 = (0u - arg2) & 3u;
            if ((load<U32>(arg4, 8) - arg2) < (value4 | 8u)) {
                browserhooks491(arg4, 8u, 4u);
                arg2 = load<U32>(arg4, 4);
                value4 = (0u - arg2) & 3u;
                value5 = load<U32>(arg1, 72);
            }
            value4 = arg2 + value4;
            arg2 = value4 + 8u;
            store<U32>(arg4, 4, arg2);
            store<U32>(value4, 4, value5);
            store<U32>(value4, 0, value7);
            store<U32>(arg1, 72, value4);
            value5 = value4;
            value6 = load<U32>(value6, 4);
        } while (value6);
        do {
            value5 = load<U32>(value4, 0);
            value6 = (0u - arg2) & 3u;
            if ((load<U32>(arg4, 8) - arg2) < (value6 | 8u)) {
                browserhooks491(arg4, 8u, 4u);
                arg2 = load<U32>(arg4, 4);
                value6 = (0u - arg2) & 3u;
            }
            value7 = arg2 + value6;
            arg2 = value7 + 8u;
            store<U32>(arg4, 4, arg2);
            store<U32>(value7, 0, arg1);
            store<U32>(value7, 4, load<U32>(value5, 72));
            store<U32>(value5, 72, value7);
            value4 = load<U32>(value4, 4);
        } while (value4);
    }
    return 1u;
}

// 原函式 1353
U32 recordwriters1353(F64 arg1, F64 arg2, F64 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, word0, word1, word2;
    F64 value6 = 0, value7 = 0, value8 = 0, decimal0, decimal2;
    F64 magnitude;
    F64 rootvalue;
    F64 magnitude2;
    if (arg1 == 0.0) {
        if (__builtin_fabs(arg2) < 1.1920928955078125e-07) {
            goto done3;
        }
        goto done2;
    }
    value6 = arg3 / arg1;
    value7 = arg2 / (arg1 + arg1);
    if (!U32(__builtin_fabs(arg1) < 1.1920928955078125e-07)) {
        value8 = __builtin_fabs(value6);
        goto done6;
    }
    if (!U32(__builtin_fabs(value7) > 8388608.0)) {
        value8 = __builtin_fabs(value6);
        decimal0 = value8;
        if (!U32(decimal0 > 8388608.0)) goto done6;
    }
    if (__builtin_fabs(arg2) < 1.1920928955078125e-07) {
        goto done3;
    }
    goto done2;
done6:;
    arg1 = value7 * value7;
    arg2 = __builtin_fabs(arg1);
    decimal0 = arg2;
    if (!U32(decimal0 < 3.4028234663852886e+38)) goto done11;
    if (!U32(value8 < 3.4028234663852886e+38)) goto done11;
    value4 = __builtin_bit_cast(U32, F32(arg1));
    value5 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    value4 = __builtin_bit_cast(U32, F32(value6));
    value4 = U32(S32(value4) < 0) ? (0u - (value4 & 2147483647u)) : value4;
    word0 = U32(S32(value5) < S32((value4 + 16u))) & U32(S32(value4) < S32((value5 + 16u)));
    goto done10;
done11:;
    magnitude = __builtin_fabs((arg1 - value6));
    word0 = (magnitude / (U32(arg2 < value8) ? value8 : arg2)) < 1.9073486328125e-06;
done10:;
    value4 = word0;
    if (arg1 < value6) {
        word0 = 0u;
        if (!value4) goto done12;
    }
    rootvalue = __builtin_sqrt((arg1 - value6));
    arg2 = U32(arg1 > value6) ? rootvalue : 0.0;
    arg1 = arg2 - value7;
    store<F64>(arg4, 0, arg1);
    arg2 = (-arg2) - value7;
    store<F64>(arg4, 8, arg2);
    arg3 = __builtin_fabs(arg2);
    word0 = 1u;
    word1 = 2u;
    value6 = __builtin_fabs(arg1);
    decimal2 = value6;
    if (!U32(decimal2 < 3.4028234663852886e+38)) goto done15;
    if (!U32(arg3 < 3.4028234663852886e+38)) goto done15;
    arg4 = __builtin_bit_cast(U32, F32(arg1));
    value4 = U32(S32(arg4) < 0) ? (0u - (arg4 & 2147483647u)) : arg4;
    arg4 = __builtin_bit_cast(U32, F32(arg2));
    arg4 = U32(S32(arg4) < 0) ? (0u - (arg4 & 2147483647u)) : arg4;
    word2 = U32(S32(value4) < S32((arg4 + 16u))) & U32(S32(arg4) < S32((value4 + 16u)));
    goto done14;
done15:;
    magnitude2 = __builtin_fabs((arg1 - arg2));
    word2 = (magnitude2 / (U32(arg3 > value6) ? arg3 : value6)) < 1.9073486328125e-06;
done14:;
    word0 = word2 ? word0 : word1;
done12:;
    return word0;
done3:;
    store<U64>(arg4, 0, 0ull);
    return U32(arg3 == 0.0);
done2:;
    store<F64>(arg4, 0, ((-arg3) / arg2));
    return 1u;
}

// 原函式 1355
U32 recordwriters1355(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, frame = 0, value8 = 0, value9 = 0;
    U32 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    U32 value16 = 0, value17 = 0, word0, word1;
    F64 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F64 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, decimal0;
    F64 magnitude;
    F64 decimal1, decimal2;
    frame = clientmem::pushframe(80);
    value21 = load<F64>(arg1, 40);
    decimal0 = value21;
    value19 = load<F64>(arg1, 8);
    decimal1 = value19;
    value20 = load<F64>(arg1, 24);
    if (!U32(decimal1 > value20)) {
        decimal1 = value19;
        if (value19 != value20) goto done3;
        decimal1 = value19;
        decimal2 = load<F64>(arg1, 0);
        if (!U32(decimal2 > load<F64>(arg1, 16))) goto done3;
    }
    value5 = 1u;
    decimal1 = value20;
done3:;
    value18 = decimal1;
    if (!U32(decimal0 < decimal1)) {
        if (value18 != value21) goto done2;
        decimal0 = load<F64>((arg1 + (value5 << 4)), 0u);
        if (!U32(decimal0 > load<F64>(arg1, 32))) goto done2;
    }
    value5 = 2u;
done2:;
    value4 = arg1 + (value5 << 4);
    value22 = load<F64>(value4, 8);
    decimal0 = value22;
    value18 = load<F64>(arg1, 56);
    if (!U32(decimal0 > value18)) {
        if (value18 != value22) goto done6;
        decimal0 = load<F64>(value4, 0);
        if (!U32(decimal0 > load<F64>(arg1, 48))) goto done6;
    }
    value5 = 3u;
done6:;
    value22 = load<F64>(arg1, 32);
    value27 = load<F64>(arg1, 48);
    value26 = value22 - value27;
    decimal0 = value26 * value26;
    value26 = value21 - value18;
    value28 = decimal0 + (value26 * value26);
    value26 = load<F64>(arg1, 0);
    value23 = value22 - value26;
    decimal1 = value23 * value23;
    value23 = value21 - value19;
    value23 = decimal1 + (value23 * value23);
    value23 = U32(value23 > value28) ? value28 : value23;
    value28 = load<F64>(arg1, 16);
    value24 = value28 - value27;
    decimal1 = value24 * value24;
    value24 = value20 - value18;
    value24 = decimal1 + (value24 * value24);
    value25 = value28 - value26;
    decimal2 = value25 * value25;
    value25 = value20 - value19;
    value25 = decimal2 + (value25 * value25);
    value24 = U32(value24 < value25) ? value24 : value25;
    value25 = __builtin_fabs((U32(value23 < value24) ? value23 : value24));
    value12 = U32(U32(value22 == value27) & U32(value18 == value21));
    value13 = U32(U32(value22 == value26) & U32(value19 == value21));
    value16 = U32(U32(value27 == value28) & U32(value18 == value20));
    value17 = U32(U32(value26 == value28) & U32(value19 == value20));
    value14 = (value5 << 4) + frame;
    value6 = 4294967295u;
    value10 = value5;
    value4 = 0u;
    value9 = 4294967295u;
    word0 = frame;
repeat19:;
    if (value4 == value5) goto done20;
    value8 = (1u >> ((3u - (value4 ^ value5)) & 31)) ^ 3u;
    value11 = value8 ^ value4;
    value8 = value5 ^ value8;
    if (!(recordwriters1362(arg1, value5, value4, (frame + 16u)))) goto done10;
    value15 = frame + 16u;
    decimal1 = load<F64>((value15 + (value11 << 4)), 8u);
    value18 = load<F64>(value14, 24);
    value19 = decimal1 - value18;
    value18 = (load<F64>(((value8 << 4) + value15), 8u)) - value18;
    switch (U32(U32(U32(value19 > 0.0) + U32(value19 >= 0.0)) ^ U32(U32(value18 > 0.0) + U32(value18 >= 0.0)))) {
        case 0: goto done21;
        case 1: goto done20;
        case 2: goto done22;
        default: goto done20;
    }
done22:;
    if (S32(value6) < 0) {
        value6 = value4;
        goto done20;
    }
    value6 = value16 | value17;
    if (!(((value6 | value13) | value12))) {
        value10 = 0u;
        value6 = value4;
        if (!U32(value25 < 1.1920928955078125e-07)) goto done20;
        goto done15;
    done21:;
        value9 = value4;
    done20:;
        ++value4;
        word1 = value4;
        if (word1 != 4u) goto repeat19;
        word1 = value5;
        if (S32(value6) >= 0) goto done16;
        if (S32(value9) >= 0) goto done17;
        word1 = value5;
        goto done16;
    }
    store<U16>(frame, 8, 768u);
    word0 = (value6 ? 2u : 1u); goto done13;
done17:;
    value14 = (value9 << 4) + frame;
    value5 = 4294967295u;
    value4 = 0u;
repeat24:;
    if (value4 == value9) goto done25;
    value8 = (1u >> ((3u - (value4 ^ value9)) & 31)) ^ 3u;
    value11 = value8 ^ value4;
    value8 = value8 ^ value9;
    if (!(recordwriters1362(arg1, value9, value4, (frame + 16u)))) goto done10;
    value15 = frame + 16u;
    decimal1 = load<F64>((value15 + (value11 << 4)), 8u);
    value18 = load<F64>(value14, 24);
    value19 = decimal1 - value18;
    value18 = (load<F64>(((value8 << 4) + value15), 8u)) - value18;
    switch (U32(U32(U32(value19 > 0.0) + U32(value19 >= 0.0)) ^ U32(U32(value18 > 0.0) + U32(value18 >= 0.0)))) {
        case 0: goto done27;
        case 1: goto done25;
        case 2: goto done26;
        default: goto done25;
    }
done27:;
    value5 = value4;
    goto done25;
done26:;
    if (S32(value6) < 0) {
        value6 = value4;
        goto done25;
    }
    value6 = value16 | value17;
    if (!(((value6 | value13) | value12))) {
        value10 = 0u;
        value6 = value4;
        if (value25 < 1.1920928955078125e-07) goto done15;
    done25:;
        ++value4;
        word1 = value4;
        if (word1 != 4u) goto repeat24;
        word1 = U32(S32(value6) >= 0) ? value9 : U32(U32(S32(value5) < 0) ? value9 : value5);
    done16:;
        value10 = word1;
        store<U8>(word0, 8, word1);
        value4 = U32(S32(value6) < 0) ? (value10 ^ 3u) : value6;
        value8 = (1u >> ((3u - (value4 ^ value10)) & 31)) ^ 3u;
        value6 = value8 ^ value10;
        store<U8>(frame, 9, value6);
        value5 = 2u;
        value8 = value4 ^ value8;
        if ((recordwriters1362(arg1, value6, value8, (frame + 16u)))) goto done12;
        value8 = value4;
        value11 = 3u;
        goto done11;
    done15:;
        store<U16>(frame, 8, 768u);
        word0 = U32(value23 > value24) ? 2u : 1u;
        goto done13;
    }
    store<U16>(frame, 8, 768u);
    word0 = value6 ? 2u : 1u;
done13:;
    value11 = word0;
    value10 = 0u;
    goto done9;
done12:;
    value11 = 4u;
    value9 = frame + 16u;
    decimal0 = load<F64>((value9 + (value4 << 4)), 8u);
    value18 = load<F64>(((value6 << 4) + value9), 8u);
    value19 = decimal0 - value18;
    value18 = (load<F64>(((value10 << 4) + value9), 8u)) - value18;
    word0 = U32(U32(U32(value19 > 0.0) + U32(value19 >= 0.0)) ^ U32(U32(value18 > 0.0) + U32(value18 >= 0.0))) != 2u;
    if (!(!word0)) {
        value11 = 3u;
        goto done11;
    }
    store<U8>(frame, 10, value4);
    value5 = 3u;
done11:;
    store<U8>(((frame + 8u) | value5), 0u, value8);
    goto done8;
done10:;
    store<U8>(frame, 9, value8);
    store<U8>(frame, 8, value10);
done9:;
    store<U8>(frame, 10, value11);
    value11 = 3u;
done8:;
    value4 = S32((value10 << 24)) >> (24 & 31);
    value5 = arg1 + (value4 << 4);
    value8 = 0u;
    value10 = 1u;
    do {
        value8 = srem<S32>((value8 + 1u), value11);
        value6 = load<S8>((value8 + (frame + 8u)), 0u);
        value12 = (1u >> ((3u - (value4 ^ value6)) & 31)) ^ 3u;
        value13 = arg1 + ((value12 ^ value4) << 4);
        decimal0 = load<F64>(value13, 8);
        value20 = load<F64>(value5, 8);
        value9 = arg1 + (value6 << 4);
        decimal1 = load<F64>(value9, 0);
        value21 = load<F64>(value5, 0);
        value22 = decimal1 - value21;
        value27 = load<F64>(value9, 8) - value20;
        value18 = ((decimal0 - value20) * value22) - (value27 * (load<F64>(value13, 0) - value21));
        decimal0 = value18;
        value12 = arg1 + ((value6 ^ value12) << 4);
        decimal1 = (load<F64>(value12, 8) - value20) * value22;
        value19 = decimal1 - (value27 * (load<F64>(value12, 0) - value21));
        if ((decimal0 * value19) < 0.0) goto done32;
        if (__builtin_fabs(value18) < 1.1920928955078125e-07) {
            value18 = value19;
            if (__builtin_fabs(value18) < 1.1920928955078125e-07) goto done32;
        }
        value10 = 0u;
        value4 = 0u;
        do {
            value5 = arg2 + (value4 << 4);
            decimal1 = (load<F64>(value5, 8) - value20) * value22;
            value19 = decimal1 - (value27 * (load<F64>(value5, 0) - value21));
            if (!U32((value18 * value19) > 0.0)) goto done35;
            magnitude = __builtin_fabs(value19);
            if (magnitude < 8.881784197001252e-16) goto done35;
            value5 = value9;
            value4 = value6;
            goto done32;
        done35:;
            ++value4;
            word0 = value4;
        } while (word0 != arg3);
        word0 = 0u;
        goto done30;
    done32:;
    } while (value8);
    store<U8>(arg4, 0, (value10 & 1u));
    word0 = 1u;
done30:;
    value4 = word0;
    clientmem::popframe(frame, 80);
    return value4;
}

// 原函式 1356
U32 recordwriters1356(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0, word2;
    F64 decimal3;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 12, arg1);
    word2 = arg2;
    decimal3 = load<F64>(arg1, 0);
    arg2 = decimal3 < load<F64>(arg2, 0);
    arg1 = arg2 ? arg1 : word2;
    store<U32>(frame, 8, arg1);
    store<U32>(frame, 4, (arg2 ? 1u : 4294967295u));
    arg2 = load<U8>(arg1, 88);
    if (arg2) goto done2;
    value5 = load<U32>(arg1, 68);
    if (value5 == 2147483649u) goto done3;
    if (arg3 == value5) goto done3;
    word0 = load<U32>(arg1, 32);
    word0 = load<U32>(word0, 152);
    store<U8>(load<U32>(word0, 0), 17u, 1u);
    goto done2;
done3:;
    store<U32>(arg1, 68, arg3);
done2:;
    arg1 = U32(!arg2);
    store<U32>(frame, 0, 0u);
    arg2 = 1000u;
repeat5:;
    if (!(recordwriters751((frame + 12u), (frame + 4u), (frame + 8u), frame))) goto done6;
    --arg2;
    word0 = arg2;
    if (!word0) {
        arg1 = 0u;
        goto done4;
    }
    value5 = load<U32>(frame, 8);
    if (load<U32>(value5, 68) != 2147483649u) goto done6;
    if (load<U8>(value5, 88)) goto repeat5;
    store<U32>(value5, 68, arg3);
    goto repeat5;
done6:;
    if (!arg4) goto done4;
    store<U32>(arg4, 0, load<U32>(frame, 0));
done4:;
    clientmem::popframe(frame, 16);
    return arg1;
}

// 原函式 1357
void recordwriters1357(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, frame = 0, value5 = 0, value6 = 0, word0, word1;
    U32 word2;
    U64 value7 = 0;
    F32 real0;
    frame = clientmem::pushframe(16);
    value6 = load<U32>(arg2, 844);
    if (!value6) {
        word1 = load<U32>(arg2, 848);
        value7 = load<U64>(word1, 8);
        store<U64>(frame, 0, value7);
        value3 = arg2 + 708u;
        value5 = load<U32>(arg2, 712);
        if (!value5) goto done5;
        word0 = (value5 + load<U32>(value3, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done5;
        value3 = load<U32>(arg2, 668);
        if (!value3) goto done2;
        store<U64>(((load<U32>(arg2, 664) + (value3 << 3)) - 8u), 0u, value7);
        goto done3;
    done5:;
        store<U32>(arg2, 808, load<U32>(arg2, 668));
        browserhooks395((arg2 + 664u), frame);
        store<U8>(frame, 15, 0u);
        browserhooks380(value3, (frame + 15u));
        if (((U32(load<U8>(arg2, 812)) - 1u) & 255u) <= 1u) {
            store<U8>(arg2, 812, 0u);
        }
        store<U32>(arg2, 800, 4u);
        goto done3;
    }
    value5 = load<U32>(arg2, 840);
    if (value6 == value5) goto done3;
    if (value5) {
        value3 = value5;
        do {
            value3 = load<U32>(value3, 20);
            if (!(value5 != value3)) goto branch9;
        } while (value3 != value6);
    branch9:;
        if (value3 != value5) goto done3;
    }
    word0 = frame;
    if (load<U32>(arg2, 712)) {
        word1 = value6;
        goto done10;
    }
    word2 = load<U32>(arg2, 848);
    store<U64>(frame, 0, load<U64>(word2, 8));
    store<U32>(arg2, 808, load<U32>(arg2, 668));
    browserhooks395((arg2 + 664u), frame);
    store<U8>(frame, 15, 0u);
    browserhooks380((arg2 + 708u), (frame + 15u));
    if (((U32(load<U8>(arg2, 812)) - 1u) & 255u) <= 1u) {
        store<U8>(arg2, 812, 0u);
    }
    store<U32>(arg2, 800, 4u);
    word1 = load<U32>(arg2, 844);
done10:;
    store<U64>(word0, 0, load<U64>(word1, 8));
    recordwriters387((arg2 + 408u));
    browserhooks395((arg2 + 664u), frame);
    store<U8>(frame, 15, 1u);
    browserhooks380((arg2 + 708u), (frame + 15u));
    store<U32>(arg2, 804, (load<U32>(arg2, 804) | 1u));
done3:;
    value7 = load<U64>(arg3, 8);
    store<U64>(arg1, 0, value7);
    value5 = load<U32>(arg2, 848);
    if (!value5) goto done12;
    value3 = value5;
    real0 = load<F32>(value5, 8);
    if (real0 == __builtin_bit_cast(F32, U32(value7))) {
        real0 = load<F32>(value5, 12);
        if (real0 == (__builtin_bit_cast(F32, (U32((value7 >> (32ull & 63))))))) goto done12;
    }
    do {
        value3 = load<U32>(value3, 20);
        value6 = value3 == value5;
        if (!(!value6)) goto branch15;
    } while (arg3 != value3);
branch15:;
    if (value6) goto done12;
    store<U64>(arg1, 0, load<U64>(value5, 8));
done12:;
    store<U32>(arg2, 840, arg3);
    store<U32>(arg2, 844, arg3);
    clientmem::popframe(frame, 16);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1359
void recordwriters1359(U32 arg1, U32 arg2, F64 arg3, F64 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0, value15 = 0;
    F64 value16 = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    F64 decimal0, decimal1, decimal2, decimal3;
    U32 frame = 0;
    frame = stackptr - 112u;
    if (!U32(U32(arg3 != 0.0) & U32(arg4 != 1.0))) {
        if (arg3 != 0.0) goto done4;
        if (arg4 != 1.0) goto done4;
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        goto done2;
    done4:;
        arg4 = U32(arg3 == 0.0) ? arg4 : arg3;
        decimal0 = arg4;
        if (decimal0 == 0.5) {
            store<U64>(frame, 8, load<U64>(arg2, 8));
            store<U64>(frame, 0, load<U64>(arg2, 0));
            value7 = load<F64>(arg2, 0);
            arg4 = load<F64>(arg2, 16);
            store<F64>(frame, 16, ((value7 + arg4) * 0.5));
            value8 = load<F64>(arg2, 8);
            value4 = load<F64>(arg2, 24);
            store<F64>(frame, 24, ((value8 + value4) * 0.5));
            value5 = load<F64>(arg2, 32);
            store<F64>(frame, 32, (((value7 + (arg4 + arg4)) + value5) * 0.25));
            value6 = load<F64>(arg2, 40);
            store<F64>(frame, 40, (((value8 + (value4 + value4)) + value6) * 0.25));
            decimal1 = value7 + ((arg4 + value5) * 3.0);
            value7 = load<F64>(arg2, 48);
            store<F64>(frame, 48, ((decimal1 + value7) * 0.125));
            value10 = load<F64>(arg2, 56);
            store<F64>(frame, 88, ((value6 + value10) * 0.5));
            store<F64>(frame, 72, ((value10 + (value4 + (value6 + value6))) * 0.25));
            store<F64>(frame, 56, ((value10 + (value8 + ((value4 + value6) * 3.0))) * 0.125));
            store<F64>(frame, 80, ((value5 + value7) * 0.5));
            store<F64>(frame, 64, ((value7 + (arg4 + (value5 + value5))) * 0.25));
            store<U64>(frame, 104, load<U64>(arg2, 56));
            store<U64>(frame, 96, load<U64>(arg2, 48));
            goto done5;
        }
        value4 = load<F64>(arg2, 32);
        value5 = load<F64>(arg2, 16);
        value6 = load<F64>(arg2, 0);
        value7 = load<F64>(arg2, 48);
        store<F64>(frame, 96, value7);
        store<F64>(frame, 0, value6);
        value6 = value6 + ((value5 - value6) * arg4);
        store<F64>(frame, 16, value6);
        value5 = value5 + ((value4 - value5) * arg4);
        value6 = ((value5 - value6) * arg4) + value6;
        store<F64>(frame, 32, value6);
        value4 = value4 + ((value7 - value4) * arg4);
        store<F64>(frame, 80, value4);
        value4 = ((value4 - value5) * arg4) + value5;
        store<F64>(frame, 64, value4);
        store<F64>(frame, 48, (((value4 - value6) * arg4) + value6));
        value4 = load<F64>(arg2, 24);
        value5 = load<F64>(arg2, 40);
        value6 = load<F64>(arg2, 8);
        value7 = load<F64>(arg2, 56);
        store<F64>(frame, 104, value7);
        value8 = value5 + ((value7 - value5) * arg4);
        store<F64>(frame, 88, value8);
        value7 = value6 + ((value4 - value6) * arg4);
        store<F64>(frame, 24, value7);
        value4 = value4 + ((value5 - value4) * arg4);
        value5 = ((value8 - value4) * arg4) + value4;
        store<F64>(frame, 72, value5);
        value4 = ((value4 - value7) * arg4) + value7;
        store<F64>(frame, 40, value4);
        store<F64>(frame, 56, (((value5 - value4) * arg4) + value4));
        store<F64>(frame, 8, value6);
    done5:;
        arg2 = U32(arg3 == 0.0) ? frame : (frame + 48u);
        store<U64>(arg1, 0, load<U64>(arg2, 0));
        goto done2;
    }
    value11 = load<F64>(arg2, 56);
    value5 = load<F64>(arg2, 40);
    value6 = load<F64>(arg2, 24);
    value7 = load<F64>(arg2, 8);
    decimal1 = load<F64>(arg2, 48);
    value8 = load<F64>(arg2, 32);
    value13 = decimal1 - value8;
    value10 = load<F64>(arg2, 16);
    value14 = value8 - value10;
    value4 = (value14 * arg4) + value10;
    decimal1 = ((((value13 * arg4) + value8) - value4) * arg4) + value4;
    decimal2 = value4;
    value12 = load<F64>(arg2, 0);
    value15 = value10 - value12;
    value4 = (value15 * arg4) + value12;
    value4 = ((decimal2 - value4) * arg4) + value4;
    value18 = ((decimal1 - value4) * arg4) + value4;
    store<F64>(arg1, 48, value18);
    value4 = value10 + (value14 * arg3);
    decimal1 = (((value8 + (value13 * arg3)) - value4) * arg3) + value4;
    decimal2 = value4;
    value4 = value12 + (value15 * arg3);
    value4 = ((decimal2 - value4) * arg3) + value4;
    value19 = ((decimal1 - value4) * arg3) + value4;
    store<F64>(arg1, 0, value19);
    value11 = value11 - value5;
    value16 = value5 - value6;
    value4 = value6 + (value16 * arg4);
    decimal1 = (((value5 + (value11 * arg4)) - value4) * arg4) + value4;
    decimal2 = value4;
    value17 = value6 - value7;
    value4 = value7 + (value17 * arg4);
    value4 = ((decimal2 - value4) * arg4) + value4;
    value20 = ((decimal1 - value4) * arg4) + value4;
    store<F64>(arg1, 56, value20);
    value4 = value6 + (value16 * arg3);
    decimal1 = (((value5 + (value11 * arg3)) - value4) * arg3) + value4;
    decimal2 = value4;
    value4 = value7 + (value17 * arg3);
    value4 = ((decimal2 - value4) * arg3) + value4;
    value21 = ((decimal1 - value4) * arg3) + value4;
    store<F64>(arg1, 8, value21);
    value4 = ((arg4 + arg4) + arg3) / 3.0;
    value9 = value6 + (value16 * value4);
    decimal1 = (((value5 + (value11 * value4)) - value9) * value4) + value9;
    decimal2 = value9;
    value9 = value7 + (value17 * value4);
    value9 = ((decimal2 - value9) * value4) + value9;
    value9 = (((((decimal1 - value9) * value4) + value9) * 27.0) - value21) + (value20 * -8.0);
    arg3 = ((arg3 + arg3) + arg4) / 3.0;
    arg4 = value6 + (value16 * arg3);
    decimal2 = (((value5 + (value11 * arg3)) - arg4) * arg3) + arg4;
    decimal3 = arg4;
    arg4 = value7 + (value17 * arg3);
    arg4 = ((decimal3 - arg4) * arg3) + arg4;
    arg4 = (((((decimal2 - arg4) * arg3) + arg4) * 27.0) + (value21 * -8.0)) - value20;
    store<F64>(arg1, 40, (((value9 + value9) - arg4) / 18.0));
    value5 = value10 + (value14 * value4);
    decimal1 = (((value8 + (value13 * value4)) - value5) * value4) + value5;
    decimal2 = value5;
    value5 = value12 + (value15 * value4);
    value5 = ((decimal2 - value5) * value4) + value5;
    value4 = (((((decimal1 - value5) * value4) + value5) * 27.0) - value19) + (value18 * -8.0);
    value5 = value10 + (value14 * arg3);
    decimal2 = (((value8 + (value13 * arg3)) - value5) * arg3) + value5;
    decimal3 = value5;
    value5 = value12 + (value15 * arg3);
    value5 = ((decimal3 - value5) * arg3) + value5;
    arg3 = (((((decimal2 - value5) * arg3) + value5) * 27.0) + (value19 * -8.0)) - value18;
    store<F64>(arg1, 32, (((value4 + value4) - arg3) / 18.0));
    store<F64>(arg1, 24, (((arg4 + arg4) - value9) / 18.0));
    store<F64>(arg1, 16, (((arg3 + arg3) - value4) / 18.0));
    return;
done2:;
    store<U64>(arg1, 56, load<U64>(arg2, 56));
    store<U64>(arg1, 48, load<U64>(arg2, 48));
    store<U64>(arg1, 40, load<U64>(arg2, 40));
    store<U64>(arg1, 32, load<U64>(arg2, 32));
    store<U64>(arg1, 24, load<U64>(arg2, 24));
    store<U64>(arg1, 16, load<U64>(arg2, 16));
    store<U64>(arg1, 8, load<U64>(arg2, 8));
}

// 原函式 1360
U32 recordwriters1360(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F64 value14 = 0, decimal1, decimal4, decimal5, decimal3;
    F64 rootvalue;
    F64 rootvalue2;
    F64 decimal0, decimal2;
    F64 magnitude;
    U32 frame = 0, value17 = 0, value18 = 0, value19 = 0, value20 = 0, value21 = 0;
    U32 word0, word2, word3, word4;
    F32 value22 = 0, value23 = 0, value24 = 0, value25 = 0, value26 = 0, value27 = 0;
    F32 real0, real1, real2, real3;
    frame = clientmem::pushframe(128);
    value24 = load<F32>(arg1, 20);
    value25 = load<F32>(arg1, 16);
    value22 = load<F32>(arg1, 0);
    real0 = value22;
    value23 = load<F32>(arg1, 4);
    real1 = value23;
    value26 = load<F32>(arg1, 8);
    real2 = value26;
    value27 = load<F32>(arg1, 12);
    if (!values554(real0, real1, real2, value27)) goto done3;
    if (!values554(value22, value23, value25, value24)) goto done3;
    real2 = load<F32>(arg1, 24);
    real3 = load<F32>(arg1, 28);
    if (!values554(value22, value23, real2, real3)) goto done3;
    store<U64>(arg2, 0, load<U64>(arg1, 0));
    word0 = 0u;
    goto done2;
done3:;
    value5 = F64(value24);
    store<F64>(frame, 104, value5);
    value10 = F64(value27);
    store<F64>(frame, 88, value10);
    value6 = F64(value25);
    store<F64>(frame, 96, value6);
    value9 = F64(value26);
    store<F64>(frame, 80, value9);
    value12 = F64(value23);
    store<F64>(frame, 72, value12);
    value11 = F64(value22);
    store<F64>(frame, 64, value11);
    value13 = F64(load<F32>(arg1, 24));
    store<F64>(frame, 112, value13);
    value14 = F64(load<F32>(arg1, 28));
    store<F64>(frame, 120, value14);
    arg1 = 2u;
    value17 = 1u;
    value19 = 1u;
    value20 = frame + 64u;
    value18 = value23 > value27;
    word4 = (load<F64>(((value18 << 4) + value20), 8u)) > value5;
    value18 = word4 ? 2u : value18;
    word3 = (load<F64>(((frame + 64u) + (value18 << 4)), 8u)) > value14;
    value7 = load<F64>((value20 + ((word3 ? 3u : value18) << 4)), 8u);
    value3 = __builtin_fabs(value7);
    value18 = value22 > value26;
    word4 = (load<F64>(((frame + 64u) + (value18 << 4)), 0u)) > value6;
    value18 = word4 ? 2u : value18;
    word3 = (load<F64>(((frame + 64u) + (value18 << 4)), 0u)) > value13;
    value8 = load<F64>((((word3 ? 3u : value18) << 4) + value20), 0u);
    value2 = __builtin_fabs(value8);
    value3 = U32(value2 < value3) ? value3 : value2;
    value2 = __builtin_fabs(value12);
    value2 = U32(value2 < value3) ? value3 : value2;
    value4 = __builtin_fabs(value11);
    value2 = U32(value2 > value4) ? value2 : value4;
    decimal0 = value2;
    if (decimal0 != 0.0) {
        value2 = 1.0 / value2;
        value19 = U32((__builtin_fabs(((value2 * value12) - (value7 * value2)))) < 5.960464477539063e-08);
        value17 = U32((__builtin_fabs(((value2 * value11) - (value8 * value2)))) < 5.960464477539063e-08);
    }
    value18 = 2u;
    value2 = __builtin_fabs(value10);
    value2 = U32(value2 < value3) ? value3 : value2;
    value4 = __builtin_fabs(value9);
    value2 = U32(value2 > value4) ? value2 : value4;
    decimal0 = value2;
    if (decimal0 != 0.0) {
        value2 = 1.0 / value2;
        value18 = U32(U32((__builtin_fabs(((value2 * value10) - (value7 * value2)))) < 5.960464477539063e-08) << 1);
        word0 = U32((__builtin_fabs(((value2 * value9) - (value8 * value2)))) < 5.960464477539063e-08) << 1;
        goto done5;
    }
    word0 = 2u;
done5:;
    value20 = word0 | value17;
    arg1 = 4u;
    value17 = 4u;
    value2 = __builtin_fabs(value5);
    value2 = U32(value2 < value3) ? value3 : value2;
    value4 = __builtin_fabs(value6);
    value2 = U32(value2 > value4) ? value2 : value4;
    decimal0 = value2;
    if (decimal0 != 0.0) {
        value2 = 1.0 / value2;
        value17 = U32(U32((__builtin_fabs(((value2 * value5) - (value7 * value2)))) < 5.960464477539063e-08) << 2);
        word0 = U32((__builtin_fabs(((value2 * value6) - (value8 * value2)))) < 5.960464477539063e-08) << 2;
        goto done6;
    }
    word0 = 4u;
done6:;
    value20 = word0 | value20;
    value19 = (value18 | value19) | value17;
    arg1 = 8u;
    value17 = 8u;
    value2 = __builtin_fabs(value14);
    value3 = U32(value2 < value3) ? value3 : value2;
    value2 = __builtin_fabs(value13);
    value3 = U32(value2 < value3) ? value3 : value2;
    decimal0 = value3;
    if (decimal0 != 0.0) {
        value3 = 1.0 / value3;
        value17 = U32(U32((__builtin_fabs(((value3 * value14) - (value7 * value3)))) < 5.960464477539063e-08) << 3);
        arg1 = U32(U32((__builtin_fabs(((value3 * value13) - (value8 * value3)))) < 5.960464477539063e-08) << 3);
    }
    value18 = frame + 112u;
    value17 = value17 | value19;
    if ((arg1 | value20) == 15u) {
        value19 = 1u;
        if (value17 == 15u) goto done8;
        goto done11;
    }
    if (value17 == 15u) {
        goto done11;
    }
    if (!(!values1838(value11, value12, value13, value14))) {
        value3 = 0.0;
        value7 = 0.0;
        value8 = 0.0;
        value2 = value12 - value5;
        value4 = value6 - value11;
        rootvalue = __builtin_sqrt(((value2 * value2) + (value4 * value4)));
        if (!U32(__builtin_fabs(rootvalue) < 1.1920928955078125e-07)) {
            value8 = 1.0 / rootvalue;
            value3 = ((value11 * value5) - (value12 * value6)) * value8;
            value7 = value4 * value8;
            value8 = value2 * value8;
        }
        value3 = value3 + ((value8 * value9) + (value7 * value10));
        decimal0 = value3;
        if (decimal0 == 0.0) goto done14;
        magnitude = __builtin_fabs(value3);
        value3 = U32(value22 > value23) ? value12 : value11;
        value3 = U32(value3 > value9) ? value9 : value3;
        value3 = U32(value3 > value10) ? value10 : value3;
        value3 = U32(value3 > value6) ? value6 : value3;
        value3 = -(U32(value3 > value5) ? value5 : value3);
        value7 = U32(value22 < value23) ? value12 : value11;
        value7 = U32(value7 < value9) ? value9 : value7;
        value7 = U32(value7 < value10) ? value10 : value7;
        value7 = U32(value6 > value7) ? value6 : value7;
        value7 = U32(value5 > value7) ? value5 : value7;
        if (magnitude < (__builtin_fabs(((U32(value3 > value7) ? value3 : value7) * 1.1920928955078125e-07)))) goto done14;
        goto done10;
    }
    value3 = 0.0;
    value7 = 0.0;
    value8 = 0.0;
    value2 = value12 - value14;
    value4 = value13 - value11;
    rootvalue2 = __builtin_sqrt(((value2 * value2) + (value4 * value4)));
    if (!U32(__builtin_fabs(rootvalue2) < 1.1920928955078125e-07)) {
        value8 = 1.0 / rootvalue2;
        value7 = ((value11 * value14) - (value12 * value13)) * value8;
        value3 = value4 * value8;
        value8 = value2 * value8;
    }
    value2 = U32(value22 > value23) ? value12 : value11;
    value2 = U32(value2 > value9) ? value9 : value2;
    value2 = U32(value2 > value10) ? value10 : value2;
    value2 = U32(value2 > value6) ? value6 : value2;
    value2 = U32(value2 > value5) ? value5 : value2;
    value2 = U32(value2 > value13) ? value13 : value2;
    value2 = -(U32(value2 > value14) ? value14 : value2);
    value4 = U32(value22 < value23) ? value12 : value11;
    value4 = U32(value4 < value9) ? value9 : value4;
    value4 = U32(value4 < value10) ? value10 : value4;
    value4 = U32(value4 < value6) ? value6 : value4;
    value4 = U32(value4 < value5) ? value5 : value4;
    value4 = U32(value4 < value13) ? value13 : value4;
    value4 = U32(value4 < value14) ? value14 : value4;
    value2 = __builtin_fabs(((U32(value2 > value4) ? value2 : value4) * 1.1920928955078125e-07));
    value4 = value7 + ((value8 * value9) + (value3 * value10));
    decimal1 = value4;
    word2 = __builtin_fabs(value4) < value2;
    if (word2 ? 0u : U32(decimal1 != 0.0)) goto done10;
    value3 = value7 + ((value8 * value6) + (value3 * value5));
    decimal0 = value3;
    if (decimal0 == 0.0) goto done14;
    if (!U32(__builtin_fabs(value3) < value2)) goto done10;
done14:;
done11:;
    store<U64>(frame, 8, load<U64>(frame, 72));
    store<U64>(frame, 0, load<U64>(frame, 64));
    store<U64>(frame, 24, load<U64>(value18, 8));
    store<U64>(frame, 16, load<U64>(value18, 0));
    decimal2 = load<F64>(frame, 0);
    decimal3 = load<F64>(frame, 8);
    decimal4 = load<F64>(frame, 16);
    decimal5 = load<F64>(frame, 24);
    arg1 = values529(decimal2, decimal3, decimal4, decimal5);
    value19 = arg1 ? 1u : 2u;
    if (arg1) {
        goto done8;
    done10:;
        value6 = ((value6 - value13) * 3.0) * 0.5;
        value11 = (((value9 - value11) * 3.0) * 0.5) + value11;
        value9 = value11 - value13;
        decimal0 = value9;
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) {
            value19 = 4u;
            if ((__builtin_fabs((value9 - value6))) < 1.1920928955078125e-07) goto done18;
            goto done8;
        }
        value19 = 4u;
        value22 = F32(value9);
        value23 = F32(value6);
        value24 = (value22 - value22) * value23;
        if (value24 != value24) goto done8;
        word0 = __builtin_fabsf(value22) <= 9.5367431640625e-07f;
        if (word0 & U32(__builtin_fabsf(value23) <= 9.5367431640625e-07f)) goto done18;
        arg1 = __builtin_bit_cast(U32, value22);
        value17 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        word0 = value17;
        arg1 = __builtin_bit_cast(U32, value23);
        arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        if (S32(word0) >= S32((arg1 + 16u))) goto done8;
        if (S32(arg1) >= S32((value17 + 16u))) goto done8;
    done18:;
        value5 = ((value5 - value14) * 3.0) * 0.5;
        value10 = (((value10 - value12) * 3.0) * 0.5) + value12;
        value6 = value10 - value14;
        decimal0 = value6;
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) {
            if ((__builtin_fabs((value6 - value5))) < 1.1920928955078125e-07) goto done20;
            goto done8;
        }
        value22 = F32(value6);
        value23 = F32(value5);
        value24 = (value22 - value22) * value23;
        if (value24 != value24) goto done8;
        word0 = __builtin_fabsf(value22) <= 9.5367431640625e-07f;
        if (word0 & U32(__builtin_fabsf(value23) <= 9.5367431640625e-07f)) goto done20;
        arg1 = __builtin_bit_cast(U32, value22);
        value17 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        word0 = value17;
        arg1 = __builtin_bit_cast(U32, value23);
        arg1 = U32(S32(arg1) < 0) ? (0u - (arg1 & 2147483647u)) : arg1;
        if (S32(word0) >= S32((arg1 + 16u))) goto done8;
        if (S32(arg1) >= S32((value17 + 16u))) goto done8;
    done20:;
        store<F64>(frame, 24, value10);
        store<U64>(frame, 8, load<U64>(frame, 72));
        store<U64>(frame, 0, load<U64>(frame, 64));
        store<F64>(frame, 16, value11);
        store<U64>(frame, 40, load<U64>(value18, 8));
        store<U64>(frame, 32, load<U64>(value18, 0));
        value19 = 3u;
    }
    value18 = value19 & 2u;
    value17 = 0u;
    do {
        value20 = value17 << 4;
        value21 = frame + value20;
        value5 = load<F64>(value21, 0);
        arg1 = arg2;
        store<F32>(arg1, 4, F32(load<F64>(value21, 8)));
        store<F32>(arg1, 0, F32(value5));
        arg2 = frame + (value20 | 16u);
        value5 = load<F64>(arg2, 0);
        store<F32>(arg1, 12, F32(load<F64>(arg2, 8)));
        store<F32>(arg1, 8, F32(value5));
        arg2 = arg1 + 16u;
        value17 = value17 + 2u;
        word0 = value17;
    } while (word0 != value18);
    if (!(value19 & 1u)) goto done8;
    arg2 = frame + (value17 << 4);
    value5 = load<F64>(arg2, 0);
    store<F32>(arg1, 20, F32(load<F64>(arg2, 8)));
    store<F32>(arg1, 16, F32(value5));
done8:;
    word0 = S32((1u << ((value19 - 1u) & 31))) >> (1 & 31);
done2:;
    arg1 = word0;
    clientmem::popframe(frame, 128);
    return arg1;
}

// 原函式 1361
void recordwriters1361(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, word0;
    F32 real0, real2;
    value4 = load<U32>(arg1, 52);
    real0 = arg2;
    real2 = load<F32>(arg4, 0);
    arg2 = load<F32>(arg4, 4);
    if (!values554(real0, arg3, real2, arg2)) {
        if (S32(load<U32>(arg1, 48)) > S32(value4)) {
            ++value4;
            store<U32>(arg1, 52, value4);
            goto done5;
        }
        browserhooks506((arg1 + 40u), value4, 1u, 0u);
        value4 = load<U32>(arg1, 52);
    done5:;
        store<U8>(((load<U32>(arg1, 44) + value4) - 1u), 0u, 1u);
        value4 = load<U32>(arg1, 20);
        word0 = value4;
        if (S32(word0) < S32(load<U32>(arg1, 16))) {
            ++value4;
            store<U32>(arg1, 20, value4);
            goto done7;
        }
        browserhooks506((arg1 + 8u), value4, 1u, 0u);
        value4 = load<U32>(arg1, 20);
    done7:;
        word0 = (load<U32>(arg1, 12) + (value4 << 3)) - 8u;
        store<U64>(word0, 0, load<U64>(arg4, 0));
        goto done3;
    }
    if (S32(value4) <= 0) goto done2;
    value5 = load<U32>(arg1, 20);
    value6 = value4 - 1u;
    word0 = value6 + load<U32>(arg1, 44);
    if (U32(load<U8>(word0, 0)) == 1u) {
        if (S32(value5) <= 1) goto done2;
        value4 = load<U32>(arg1, 12);
        value7 = (value4 + (value5 << 3)) - 16u;
        real0 = load<F32>(value7, 0);
        if (real0 != load<F32>(arg4, 0)) goto done9;
        if (load<F32>(value7, 4) != arg2) goto done9;
        store<U32>(arg1, 52, value6);
        store<U32>(arg1, 20, (value5 - 1u));
        goto done3;
    }
    if (S32(value5) <= 0) goto done2;
    value4 = load<U32>(arg1, 12);
done9:;
    store<U64>((((value5 << 3) + value4) - 8u), 0u, load<U64>(arg4, 0));
done3:;
    arg4 = load<U32>(arg1, 52);
    word0 = arg4;
    if (S32(word0) < S32(load<U32>(arg1, 48))) {
        ++arg4;
        store<U32>(arg1, 52, arg4);
        goto done11;
    }
    browserhooks506((arg1 + 40u), arg4, 1u, 0u);
    arg4 = load<U32>(arg1, 52);
done11:;
    store<U8>(((load<U32>(arg1, 44) + arg4) - 1u), 0u, 5u);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1362
U32 recordwriters1362(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F64 value4 = 0, value5 = 0, value6 = 0, decimal0, decimal1;
    U32 value7 = 0, value8 = 0, value9 = 0;
    value7 = arg1 + (arg3 << 4);
    decimal0 = load<F64>(value7, 0);
    value8 = arg1 + (arg2 << 4);
    value4 = decimal0 - load<F64>(value8, 0);
    decimal0 = load<F64>(value7, 8);
    value5 = decimal0 - load<F64>(value8, 8);
    if (!U32(__builtin_fabs(value5) < 1.1920928955078125e-07)) {
        decimal1 = load<F64>(arg1, 0) * value4;
        value6 = load<F64>(arg1, 8);
        store<F64>(arg4, 0, (decimal1 + (value5 * value6)));
        store<F64>(arg4, 8, ((value6 * value4) - (value5 * load<F64>(arg1, 0))));
        decimal1 = load<F64>(arg1, 16) * value4;
        value6 = load<F64>(arg1, 24);
        store<F64>(arg4, 16, (decimal1 + (value5 * value6)));
        store<F64>(arg4, 24, ((value6 * value4) - (value5 * load<F64>(arg1, 16))));
        decimal1 = load<F64>(arg1, 32) * value4;
        value6 = load<F64>(arg1, 40);
        store<F64>(arg4, 32, (decimal1 + (value5 * value6)));
        store<F64>(arg4, 40, ((value6 * value4) - (value5 * load<F64>(arg1, 32))));
        decimal1 = load<F64>(arg1, 48) * value4;
        value6 = load<F64>(arg1, 56);
        store<F64>(arg4, 48, (decimal1 + (value5 * value6)));
        value4 = (value6 * value4) - (value5 * load<F64>(arg1, 48));
        arg2 = 3u;
        goto done4;
    }
    value7 = 0u;
    if (__builtin_fabs(value4) < 1.1920928955078125e-07) goto done2;
    store<U64>(arg4, 0, load<U64>(arg1, 0));
    store<U64>(arg4, 56, load<U64>(arg1, 56));
    store<U64>(arg4, 48, load<U64>(arg1, 48));
    store<U64>(arg4, 40, load<U64>(arg1, 40));
    store<U64>(arg4, 32, load<U64>(arg1, 32));
    store<U64>(arg4, 24, load<U64>(arg1, 24));
    store<U64>(arg4, 16, load<U64>(arg1, 16));
    store<U64>(arg4, 8, load<U64>(arg1, 8));
    if (!(value5 == 0.0)) {
        store<F64>((arg4 + (arg3 << 4)), 8u, load<F64>(value8, 8));
        value7 = 1u;
        value9 = (1u >> ((3u - (arg2 ^ arg3)) & 31)) ^ 3u;
        arg2 = value9 ^ arg2;
        arg3 = (arg3 ^ value9) << 4;
        decimal0 = load<F64>((arg1 + arg3), 8u);
        value4 = load<F64>(value8, 8);
        if ((__builtin_fabs((decimal0 - value4))) < 1.1920928955078125e-07) {
            store<F64>((arg3 + arg4), 8u, value4);
            value4 = load<F64>(value8, 8);
        }
        decimal0 = (load<F64>((arg1 + (arg2 << 4)), 8u)) - value4;
        if (!U32(__builtin_fabs(decimal0) < 1.1920928955078125e-07)) goto done2;
    done4:;
        store<F64>((arg4 + (arg2 << 4)), 8u, value4);
    }
    value7 = 1u;
done2:;
    return value7;
}

// 原函式 1364
U32 recordwriters1364(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    U32 value14 = 0, word0, word1, word2;
    F64 value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, decimal0;
    F64 decimal2;
    store<U64>(arg2, 0, 0ull);
    value7 = load<U32>(arg1, 0);
    if (!value7) {
        return 1u;
    }
repeat3:;
    value9 = load<U32>(value7, 0);
    if (!value9) {
        return 1u;
    }
    word0 = load<U32>(value7, 12);
    word0 = load<U32>(word0, 16);
    value11 = load<U32>(word0, 32);
    word0 = load<U32>(value7, 4);
    word0 = load<U32>(word0, 16);
    value12 = load<U32>(word0, 32);
repeat6:;
    value14 = load<U32>(value9, 4);
    word1 = load<U32>(value14, 16);
    value8 = load<U32>(word1, 32);
    if (value12 == value8) goto done8;
    value10 = load<U32>(value9, 12);
    word0 = load<U32>(value10, 16);
    value13 = load<U32>(word0, 32);
    if (value8 != value11) goto done10;
    value4 = load<U32>(value7, 12);
    value17 = load<F64>(value4, 0);
    value18 = load<F64>(value14, 0);
    value5 = load<U32>(value9, 8);
    value19 = load<F64>(value5, 0);
    value3 = value18 < value19;
    value15 = value3 ? value18 : value19;
    decimal0 = value17 - value15;
    value2 = load<U32>(value7, 16);
    value16 = load<F64>(value2, 0);
    if ((decimal0 * (value16 - value15)) <= 0.0) {
        word0 = value3 ? value14 : value5;
        goto done11;
    }
    arg1 = U32(value16 > value17) ? value4 : value2;
    value15 = load<F64>(arg1, 0);
    word0 = U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u;
done11:;
    value6 = word0;
    value3 = value3 ? value5 : value14;
    value15 = load<F64>(value3, 0);
    if (!U32(((value17 - value15) * (value16 - value15)) <= 0.0)) {
        arg1 = U32(value16 > value17) ? value2 : value4;
        value15 = load<F64>(arg1, 0);
        value3 = U32(U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u);
    }
    if (value3 == value6) goto done10;
    if (!value6) goto done10;
    if (value3) goto done9;
done10:;
    if (value12 != value13) goto done14;
    value4 = load<U32>(value7, 4);
    value17 = load<F64>(value4, 0);
    value18 = load<F64>(value10, 0);
    value5 = load<U32>(value9, 16);
    value19 = load<F64>(value5, 0);
    value3 = value18 < value19;
    value15 = value3 ? value18 : value19;
    decimal0 = value17 - value15;
    value2 = load<U32>(value7, 8);
    value16 = load<F64>(value2, 0);
    if ((decimal0 * (value16 - value15)) <= 0.0) {
        word0 = value3 ? value10 : value5;
        goto done15;
    }
    arg1 = U32(value16 > value17) ? value4 : value2;
    value15 = load<F64>(arg1, 0);
    word0 = U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u;
done15:;
    value6 = word0;
    value3 = value3 ? value5 : value10;
    value15 = load<F64>(value3, 0);
    if (!U32(((value17 - value15) * (value16 - value15)) <= 0.0)) {
        arg1 = U32(value16 > value17) ? value2 : value4;
        value15 = load<F64>(arg1, 0);
        value3 = U32(U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u);
    }
    if (value3 == value6) goto done14;
    if (!value6) goto done14;
    if (value3) goto done9;
done14:;
    if (value11 != value13) goto done8;
    value4 = load<U32>(value7, 12);
    value17 = load<F64>(value4, 0);
    value18 = load<F64>(value10, 0);
    value5 = load<U32>(value9, 16);
    value19 = load<F64>(value5, 0);
    value3 = value18 < value19;
    value15 = value3 ? value18 : value19;
    decimal0 = value17 - value15;
    value2 = load<U32>(value7, 16);
    value16 = load<F64>(value2, 0);
    if ((decimal0 * (value16 - value15)) <= 0.0) {
        word0 = value3 ? value10 : value5;
        goto done18;
    }
    arg1 = U32(value16 > value17) ? value4 : value2;
    value15 = load<F64>(arg1, 0);
    word0 = U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u;
done18:;
    value6 = word0;
    value3 = value3 ? value5 : value10;
    value15 = load<F64>(value3, 0);
    if (!U32(((value17 - value15) * (value16 - value15)) <= 0.0)) {
        arg1 = U32(value16 > value17) ? value2 : value4;
        value15 = load<F64>(arg1, 0);
        value3 = U32(U32(((value18 - value15) * (value19 - value15)) <= 0.0) ? arg1 : 0u);
    }
    if (value3 == value6) goto done8;
    if (!value6) goto done8;
    if (!value3) goto done8;
done9:;
    value4 = value6;
    do {
        word1 = load<U32>(value4, 16);
        if (value12 == load<U32>(word1, 32)) {
            if (!load<U8>(value4, 24)) goto done21;
        }
        value4 = load<U32>(value4, 20);
        word0 = value4;
    } while (word0 != value6);
    value4 = 0u;
done21:;
    arg1 = value3;
    do {
        word1 = load<U32>(arg1, 16);
        if (value12 == load<U32>(word1, 32)) {
            if (!load<U8>(arg1, 24)) goto done24;
        }
        arg1 = load<U32>(arg1, 20);
        word0 = arg1;
    } while (word0 != value3);
    goto done7;
done24:;
    if (!value4) goto done7;
    if (!arg1) goto done7;
    value2 = value6;
    value16 = load<F64>(value4, 0);
    value15 = load<F64>(arg1, 0);
    word0 = load<U32>(U32(U32(value16 < value15) ? value4 : arg1), 16u);
    if (!load<U32>(word0, 76)) {
        do {
            word0 = load<U32>(value2, 16);
            if (load<U32>(word0, 32) != value11) goto done30;
            if (load<U8>(value2, 24)) goto done30;
            word0 = value2;
            goto done28;
        done30:;
            value2 = load<U32>(value2, 20);
            word0 = value2;
        } while (word0 != value6);
        word0 = 0u;
    done28:;
        value4 = word0;
        arg1 = value3;
        do {
            word1 = load<U32>(arg1, 16);
            if (value11 == load<U32>(word1, 32)) {
                if (!load<U8>(arg1, 24)) goto done32;
            }
            arg1 = load<U32>(arg1, 20);
            word1 = arg1;
        } while (value3 != word1);
        goto done7;
    done32:;
        if (!value4) goto done7;
        if (!arg1) goto done7;
        value16 = load<F64>(value4, 0);
        value15 = load<F64>(arg1, 0);
        word0 = load<U32>(U32(U32(value16 < value15) ? value4 : arg1), 16u);
        if (!load<U32>(word0, 76)) goto done8;
    }
    value5 = value6;
    do {
        word1 = load<U32>(value5, 16);
        if (value8 == load<U32>(word1, 32)) {
            if (!load<U8>(value5, 24)) goto done34;
        }
        value5 = load<U32>(value5, 20);
        word0 = value5;
    } while (word0 != value6);
    value5 = 0u;
done34:;
    value2 = value3;
    do {
        word1 = load<U32>(value2, 16);
        if (value8 == load<U32>(word1, 32)) {
            if (!load<U8>(value2, 24)) goto done38;
        }
        value2 = load<U32>(value2, 20);
        word1 = value2;
    } while (value3 != word1);
    goto done7;
done38:;
    if (!value5) goto done7;
    if (!value2) goto done7;
    value8 = value6;
    decimal2 = load<F64>(value5, 0);
    word2 = decimal2 < load<F64>(value2, 0);
    word0 = load<U32>((word2 ? value5 : value2), 16u);
    if (!load<U32>(word0, 76)) {
        do {
            word0 = load<U32>(value8, 16);
            if (load<U32>(word0, 32) != value13) goto done43;
            if (load<U8>(value8, 24)) goto done43;
            word0 = value8;
            goto done41;
        done43:;
            value8 = load<U32>(value8, 20);
            word0 = value8;
        } while (word0 != value6);
        word0 = 0u;
    done41:;
        value5 = word0;
        value2 = value3;
        do {
            word1 = load<U32>(value2, 16);
            if (value13 == load<U32>(word1, 32)) {
                if (!load<U8>(value2, 24)) goto done45;
            }
            value2 = load<U32>(value2, 20);
            word1 = value2;
        } while (value3 != word1);
        goto done7;
    done45:;
        if (!value5) goto done7;
        if (!value2) goto done7;
        decimal2 = load<F64>(value5, 0);
        word2 = decimal2 < load<F64>(value2, 0);
        word0 = load<U32>((word2 ? value5 : value2), 16u);
        if (!load<U32>(word0, 76)) goto done8;
    }
    word0 = load<U32>(value4, 16);
    word0 = load<U32>(word0, 32);
    word1 = load<U32>(value5, 16);
    if (word0 == load<U32>(word1, 32)) goto done8;
    if (!U32(value15 < value16)) {
        value3 = value4;
        value4 = arg1;
        arg1 = value5;
        value5 = value2;
        goto done47;
    }
    value3 = arg1;
    arg1 = value2;
done47:;
    recordwriters1159(arg2, value3, value4, arg1, value5);
done8:;
    value9 = load<U32>(value9, 0);
    if (value9) goto repeat6;
    goto done5;
done7:;
    return 0u;
done5:;
    value7 = load<U32>(value7, 0);
    if (value7) goto repeat3;
    return 1u;
}

// 原函式 1365
U32 recordwriters1365(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, word0;
    F64 value10 = 0, decimal1;
    value3 = load<U32>(input, 0);
    if (value3) {
        do {
            word0 = load<U32>(value3, 12);
            word0 = load<U32>(word0, 16);
            value4 = load<U32>(word0, 32);
            word0 = load<U32>(value3, 4);
            value5 = load<U32>(word0, 16);
            value8 = load<U32>(value5, 32);
            value6 = 0u;
            value1 = load<U32>(value5, 44);
            if (!value1) goto done4;
            do {
                value2 = load<U32>(value1, 20);
                if (value2 == value1) goto done4;
            repeat6:;
                if (load<U8>(value2, 24)) goto done7;
                value9 = load<U32>(value2, 16);
                if (load<U32>(value9, 32) != value4) goto done7;
                if (value2 != value9) goto done7;
                decimal1 = load<F64>(value1, 0);
                decimal1 = (decimal1 + load<F64>(value5, 0)) * 0.5;
                if (!indirect1855(value8, decimal1, value4)) goto done4;
                store<U32>(value3, 4, value1);
                value6 = 1u;
                store<U8>(value1, 26, 1u);
                store<U32>(value3, 12, value2);
                store<U8>(value2, 26, 1u);
                value5 = load<U32>(value1, 16);
                value1 = load<U32>(value5, 44);
            } while (value1);
            goto done4;
        done7:;
            value2 = load<U32>(value2, 20);
            if (value2 != value1) goto repeat6;
        done4:;
            word0 = load<U32>(value3, 8);
            value1 = load<U32>(word0, 16);
            value10 = load<F64>(value1, 0);
            if (value10 == 1.0) goto done10;
            value1 = load<U32>(value1, 64);
            if (!value1) goto done10;
        repeat11:;
            if (load<U8>(value1, 24)) goto done10;
            value2 = load<U32>(value1, 20);
            if (value1 != value2) {
                do {
                    if (load<U8>(value2, 24)) goto done14;
                    value5 = load<U32>(value2, 16);
                    if (load<U32>(value5, 32) != value4) goto done14;
                    if (value2 != value5) goto done14;
                    decimal1 = (value10 + load<F64>(value1, 0)) * 0.5;
                    if (!indirect1855(value8, decimal1, value4)) goto done10;
                    store<U32>(value3, 8, value1);
                    store<U8>(value1, 26, 1u);
                    store<U32>(value3, 16, value2);
                    store<U8>(value2, 26, 1u);
                    value1 = load<U32>(value1, 16);
                    value10 = load<F64>(value1, 0);
                    if (value10 == 1.0) goto done9;
                    value6 = 1u;
                    value1 = load<U32>(value1, 64);
                    if (!value1) goto done9;
                    goto repeat11;
                done14:;
                    value2 = load<U32>(value2, 20);
                    word0 = value2;
                } while (word0 != value1);
            }
            if (value6) goto done9;
            goto done8;
        done10:;
            if (!value6) goto done8;
        done9:;
            value2 = load<U32>(input, 0);
            do {
                if (value2 == value3) goto done16;
                word0 = load<U32>(value3, 4);
                if (word0 != load<U32>(value2, 4)) goto done16;
                word0 = load<U32>(value3, 12);
                if (word0 != load<U32>(value2, 12)) goto done16;
                value1 = input;
                do {
                    value7 = 1u;
                    value4 = value1;
                    value1 = load<U32>(value4, 0);
                    if (!value1) goto done8;
                } while (value1 != value2);
                store<U32>(value4, 0, load<U32>(value2, 0));
                goto done8;
            done16:;
                value2 = load<U32>(value2, 0);
            } while (value2);
            value7 = 1u;
        done8:;
            value3 = load<U32>(value3, 0);
        } while (value3);
    }
    return value7;
}

// 原函式 1366
U32 recordwriters1366(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0;
    U32 value19 = 0, word0, word1, word3;
    F64 value20 = 0, decimal2;
    if (input) {
        do {
            word0 = load<U32>(input, 4);
            value3 = load<U32>(word0, 16);
            value20 = load<F64>(value3, 0);
            if (value20 == 1.0) {
                return 0u;
            }
            if (load<U8>(value3, 24)) goto done7;
            word0 = load<U32>(input, 8);
            value11 = load<U32>(word0, 16);
            if (value11 == value3) goto done8;
            if (value20 < load<F64>(value11, 0)) goto done8;
            return 0u;
        done8:;
            value4 = load<U32>(input, 16);
            value2 = load<U32>(input, 12);
            decimal2 = load<F64>(value2, 0);
            value5 = decimal2 > load<F64>(value4, 0);
            value1 = load<U32>((value5 ? value4 : value2), 16u);
            word0 = value1;
            if (load<F64>(word0, 0) == 1.0) {
                return 0u;
            }
            if (load<U8>(value1, 24)) goto done7;
            value12 = load<U32>(value1, 32);
            value13 = load<U32>(value12, 152);
            value6 = U32(load<U8>(value13, 253));
            value14 = load<U32>(value3, 32);
            value15 = load<U32>(value14, 152);
            value7 = U32(load<U8>(value15, 253));
            if (!value5) goto done10;
            value2 = load<U32>((value5 ? value2 : value4), 16u);
            word0 = value2;
            if (load<U8>(word0, 24)) goto done7;
            do {
                value4 = load<U32>(value1, 64);
                word0 = value4;
                if (word0 == value2) goto done10;
                value1 = value4;
                word0 = value1;
            } while (load<F64>(word0, 0) != 1.0);
            return 0u;
        done10:;
            value7 = U32(U32(value7 != 0u) ^ U32(value6 != 0u));
        repeat12:;
            value19 = value5 ? 44u : 64u;
            value4 = value1;
            value6 = load<U32>(value4, 80);
            value2 = load<U32>(value1, 76);
        repeat13:;
            value8 = value7 ? value6 : value2;
            value9 = 0u - value8;
            value16 = load<U32>(value3, 80);
            value1 = load<U32>(value3, 76);
            value17 = value7 ? value16 : value1;
            value18 = 0u - value17;
            if (!value1) goto done17;
            value10 = value5 ? value8 : value9;
            if (S32(value10) >= S32(value1)) {
                if (value1 != value10) goto done17;
                if (S32(value2) > S32((value5 ? value17 : value18))) goto done17;
            }
            if (!(!load<U8>(value3, 88))) {
                goto done15;
            done17:;
                if (!load<U8>(value4, 88)) goto done15;
            }
            word0 = 0u;
            value1 = (value5 ? value9 : value8) + value1;
            word3 = load<U8>(value15, 255);
            value8 = word3 ? (value1 & 1u) : value1;
            word1 = value8;
            if (S32(word1) < 0) goto done3;
            value9 = U32(load<U8>(value15, 256));
            store<U32>(value3, 76, value8);
            value1 = value7 ? value2 : value6;
            value2 = 0u;
            value1 = (value5 ? (0u - value1) : value1) + value16;
            value1 = value9 ? (value1 & 1u) : value1;
            store<U32>(value3, 80, value1);
            value6 = 0u;
            goto done14;
        done15:;
            value9 = U32(load<U8>(value13, 255));
            value10 = U32(load<U8>(value13, 256));
            store<U64>(value3, 76, 0ull);
            value8 = 0u;
            value2 = (value5 ? value18 : value17) + value2;
            value2 = value9 ? (value2 & 1u) : value2;
            word0 = value2;
            if (S32(word0) < 0) goto done2;
            value1 = value7 ? value1 : value16;
            value1 = value6 + (value5 ? (0u - value1) : value1);
            value6 = value10 ? (value1 & 1u) : value1;
            value1 = 0u;
        done14:;
            store<U32>(value4, 80, value6);
            store<U32>(value4, 76, value2);
            if ((value1 | value8)) goto done19;
            if (load<U8>(value3, 88)) goto done19;
            store<U8>(value3, 88, 1u);
            store<U32>(value14, 192, (load<U32>(value14, 192) + 1u));
        done19:;
            if ((value2 | value6)) goto done20;
            if (load<U8>(value4, 88)) goto done20;
            store<U8>(value4, 88, 1u);
            store<U32>(value12, 192, (load<U32>(value12, 192) + 1u));
        done20:;
            value3 = load<U32>(value3, 64);
            if (value3 == value11) goto done7;
            if (load<F64>(value3, 0) == 1.0) {
                return 0u;
            }
            value1 = load<U32>((value4 + value19), 0u);
            word0 = value1;
            if (!word0) goto repeat13;
            if (load<F64>(value1, 0) == 1.0) goto repeat13;
            goto repeat12;
        done7:;
            input = load<U32>(input, 0);
        } while (input);
    }
    word0 = 1u;
done3:;
    return word0;
done2:;
    return 0u;
}

// 原函式 1367
void recordwriters1367(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, word0, word1, word2;
    F64 value6 = 0, value7 = 0, decimal1, decimal3;
    if (S32(arg3) <= 32) goto done3;
    do {
        if (!arg1) {
            arg1 = arg3 >> 1;
            do {
                value3 = arg1;
                arg1 = value3 - 1u;
                value6 = load<F64>((arg2 + (arg1 << 3)), 0u);
                value5 = arg1;
                value4 = value3 << 1;
                if (value4 > arg3) goto done8;
                do {
                    --value3;
                    if (arg3 > value4) {
                        value5 = arg2 + (value4 << 3);
                        decimal1 = load<F64>((value5 - 8u), 0u);
                        value4 = U32(value4 | U32(decimal1 < load<F64>(value5, 0)));
                    }
                    value5 = value4 - 1u;
                    value7 = load<F64>((arg2 + (value5 << 3)), 0u);
                    if (!U32(value6 < value7)) {
                        value5 = value3;
                        goto done8;
                    }
                    store<F64>((arg2 + (value3 << 3)), 0u, value7);
                    value3 = value4;
                    value4 = value3 << 1;
                    word0 = value4;
                } while (word0 <= arg3);
            done8:;
                store<F64>((arg2 + (value5 << 3)), 0u, value6);
            } while (arg1);
            goto done5;
        }
        value3 = arg2 + (((arg3 << 2) - 4u) & 4294967288u);
        value6 = load<F64>(value3, 0);
        value5 = (arg2 + (arg3 << 3)) - 8u;
        store<F64>(value3, 0, load<F64>(value5, 0));
        store<F64>(value5, 0, value6);
        --arg1;
        value3 = arg2;
        value4 = value3;
        word0 = value4;
        if (arg2 >= value5) {
            goto done12;
        }
        do {
            value7 = load<F64>(value4, 0);
            if (value6 > value7) {
                store<F64>(value4, 0, load<F64>(value3, 0));
                store<F64>(value3, 0, value7);
                value3 = value3 + 8u;
            }
            value4 = value4 + 8u;
            word0 = value4;
        } while (word0 < value5);
        value6 = load<F64>(value5, 0);
    done12:;
        value7 = load<F64>(value3, 0);
        store<F64>(value3, 0, value6);
        store<F64>(value5, 0, value7);
        value3 = S32((value3 - arg2)) >> (3 & 31);
        recordwriters1367(arg1, arg2, value3);
        ++value3;
        arg2 = arg2 + (value3 << 3);
        arg3 = arg3 - value3;
        word0 = arg3;
    } while (S32(word0) >= 33);
    goto done3;
done5:;
    --arg3;
    word0 = arg3;
    if (!word0) goto done2;
repeat16:;
    value6 = load<F64>(arg2, 0);
    arg1 = arg2 + (arg3 << 3);
    store<F64>(arg2, 0, load<F64>(arg1, 0));
    store<F64>(arg1, 0, value6);
    if (arg3 == 1u) goto done2;
    value6 = load<F64>(arg2, 0);
    value3 = 2u;
    value5 = 1u;
    do {
        word0 = ((value5 << 3) + arg2) - 8u;
        word1 = arg2;
        if (arg3 <= value3) {
            word2 = value3;
            goto done18;
        }
        arg1 = arg2 + (value3 << 3);
        decimal3 = load<F64>((arg1 - 8u), 0u);
        word2 = value3 | U32(decimal3 < load<F64>(arg1, 0));
    done18:;
        value4 = word2;
        arg1 = word2 - 1u;
        store<F64>(word0, 0, (load<F64>((word1 + (arg1 << 3)), 0u)));
        value5 = value4;
        value3 = value4 << 1;
        word0 = value3;
    } while (word0 <= arg3);
    if (value4 < 2u) goto done19;
    do {
        value3 = value4 - 1u;
        value5 = value4 >> 1;
        arg1 = value5 - 1u;
        value7 = load<F64>((arg2 + (arg1 << 3)), 0u);
        if (!U32(value7 < value6)) {
            arg1 = value3;
            goto done19;
        }
        store<F64>((arg2 + (value3 << 3)), 0u, value7);
        value3 = U32(value4 > 3u);
        value4 = value5;
    } while (value3);
done19:;
    store<F64>((arg2 + (arg1 << 3)), 0u, value6);
    --arg3;
    goto repeat16;
done3:;
    if (S32(arg3) < 2) goto done2;
    value5 = ((arg3 << 3) + arg2) - 8u;
    value4 = arg2 + 8u;
    value3 = arg2;
    do {
        arg1 = value4;
        value6 = load<F64>(value3, 8);
        if (value6 < load<F64>(value3, 0)) {
            do {
                arg3 = value4 - 8u;
                store<F64>(value4, 0, load<F64>(arg3, 0));
                if (arg2 >= arg3) goto done25;
                value3 = value4 - 16u;
                value4 = arg3;
            } while (value6 < load<F64>(value3, 0));
        done25:;
            store<F64>(arg3, 0, value6);
        }
        value3 = arg1;
        value4 = value3 + 8u;
        word0 = value4;
    } while (word0 <= value5);
done2:;
}

// 原函式 1368
void recordwriters1368(U32 arg1, U32 arg2, F64 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, value12 = 0, decimal1, decimal2;
    F64 decimal3;
    value9 = load<F64>(arg2, 48);
    value5 = load<F64>(arg2, 32);
    value3 = 1.0 - arg3;
    value6 = load<F64>(arg2, 16);
    value10 = load<F64>(arg2, 0);
    value4 = value5 - value6;
    value4 = ((((value9 - value5) * arg3) * arg3) + (((value3 * (value6 - value10)) * value3) + (value3 * ((value4 + value4) * arg3)))) * 3.0;
    store<F64>(arg1, 0, value4);
    value11 = load<F64>(arg2, 56);
    value7 = load<F64>(arg2, 40);
    value8 = load<F64>(arg2, 24);
    value12 = load<F64>(arg2, 8);
    decimal2 = (value3 * (value8 - value12)) * value3;
    decimal3 = value3;
    value3 = value7 - value8;
    value3 = ((((value11 - value7) * arg3) * arg3) + (decimal2 + (decimal3 * ((value3 + value3) * arg3)))) * 3.0;
    store<F64>(arg1, 8, value3);
    if (value4 != 0.0) goto done2;
    if (value3 != 0.0) goto done2;
    if (arg3 == 0.0) {
        value3 = value7 - value12;
        store<F64>(arg1, 8, value3);
        value4 = value5 - value10;
        store<F64>(arg1, 0, value4);
        goto done3;
    }
    if (arg3 == 1.0) {
        value3 = value11 - value8;
        store<F64>(arg1, 8, value3);
        value4 = value9 - value6;
        store<F64>(arg1, 0, value4);
        goto done3;
    }
    recordwriters868(401647u);
done3:;
    if (U32(arg3 != 0.0) & U32(arg3 != 1.0)) goto done2;
    if (value4 != 0.0) goto done2;
    if (value3 != 0.0) goto done2;
    arg3 = load<F64>(arg2, 0);
    value3 = load<F64>(arg2, 48);
    decimal1 = load<F64>(arg2, 56);
    store<F64>(arg1, 8, (decimal1 - load<F64>(arg2, 8)));
    store<F64>(arg1, 0, (value3 - arg3));
done2:;
}

// 原函式 1369
void recordwriters1369(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, value5 = 0, word0;
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F64 value18 = 0, decimal1, decimal0, decimal2;
    frame = clientmem::pushframe(80);
    store<F64>(frame, 0, F64(load<F32>(arg1, 0)));
    store<F64>(frame, 8, F64(load<F32>(arg1, 4)));
    store<F64>(frame, 16, F64(load<F32>(arg1, 8)));
    store<F64>(frame, 24, F64(load<F32>(arg1, 12)));
    store<F64>(frame, 32, F64(load<F32>(arg1, 16)));
    store<F64>(frame, 40, F64(load<F32>(arg1, 20)));
    store<F64>(frame, 48, F64(load<F32>(arg1, 24)));
    store<F64>(frame, 56, F64(load<F32>(arg1, 28)));
    store<U8>(frame, 76, 1u);
    store<U32>(frame, 72, arg4);
    store<U32>(frame, 68, arg3);
    store<U32>(frame, 64, frame);
    store<U8>(arg4, 455, 4u);
    arg3 = arg4 + 240u;
    arg1 = recordwriters1380((frame + 64u), arg3);
    store<U8>(arg4, 454, arg1);
    if (arg1 & 255u) {
        arg1 = 0u;
        value9 = load<F64>(frame, 56);
        value13 = load<F64>(frame, 40);
        value14 = load<F64>(frame, 24);
        value10 = load<F64>(frame, 8);
        value11 = load<F64>(frame, 48);
        value15 = load<F64>(frame, 32);
        value16 = load<F64>(frame, 16);
        value12 = load<F64>(frame, 0);
        do {
            value6 = value10;
            decimal0 = value12;
            value7 = load<F64>((arg3 + (arg1 << 3)), 0u);
            if (value7 == 0.0) goto done4;
            value6 = value9;
            decimal0 = value11;
            if (value7 == 1.0) goto done4;
            value6 = value7 * value7;
            value8 = value6 * value7;
            decimal1 = value6;
            value6 = 1.0 - value7;
            value17 = decimal1 * (value6 * 3.0);
            decimal2 = value6;
            value6 = value6 * value6;
            value18 = decimal2 * value6;
            value7 = (value6 * 3.0) * value7;
            value6 = (value8 * value9) + ((value17 * value13) + ((value18 * value10) + (value7 * value14)));
            decimal0 = (value8 * value11) + ((value17 * value15) + ((value18 * value12) + (value7 * value16)));
        done4:;
            value8 = decimal0;
            value5 = arg4 + (arg1 << 4);
            store<F64>(value5, 8, value6);
            store<F64>(value5, 0, value8);
            ++arg1;
            word0 = arg1;
        } while (word0 < U32(load<U8>(arg4, 454)));
    }
    clientmem::popframe(frame, 80);
}

// 原函式 1370
void recordwriters1370(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, word0;
    value4 = stackptr + 4294967232u;
    stackptr = value4;
    store<F64>(value4, 8, F64(load<F32>(arg1, 0)));
    store<F64>(value4, 16, F64(load<F32>(arg1, 4)));
    store<F64>(value4, 24, F64(load<F32>(arg1, 8)));
    store<F64>(value4, 32, F64(load<F32>(arg1, 12)));
    store<F64>(value4, 40, F64(load<F32>(arg1, 16)));
    store<F64>(value4, 48, F64(load<F32>(arg1, 20)));
    store<F32>(value4, 56, arg2);
    word0 = recordwriters1385(arg4, (value4 + 8u), arg3);
    clientmem::popframe(value4, 64);
}

// 原函式 1371
void recordwriters1371(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0, word0;
    frame = clientmem::pushframe(48);
    store<F64>(frame, 0, F64(load<F32>(arg1, 0)));
    store<F64>(frame, 8, F64(load<F32>(arg1, 4)));
    store<F64>(frame, 16, F64(load<F32>(arg1, 8)));
    store<F64>(frame, 24, F64(load<F32>(arg1, 12)));
    store<F64>(frame, 32, F64(load<F32>(arg1, 16)));
    store<F64>(frame, 40, F64(load<F32>(arg1, 20)));
    word0 = recordwriters1375(arg4, frame, arg3);
    clientmem::popframe(frame, 48);
}

// 原函式 1372
void recordwriters1372(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    U32 frame = 0;
    frame = clientmem::pushframe(32);
    store<F64>(frame, 0, F64(load<F32>(arg1, 0)));
    store<F64>(frame, 8, F64(load<F32>(arg1, 4)));
    store<F64>(frame, 16, F64(load<F32>(arg1, 8)));
    store<F64>(frame, 24, F64(load<F32>(arg1, 12)));
    recordwriters1379(arg4, frame, arg3);
    clientmem::popframe(frame, 32);
}

// 原函式 1374
U32 recordwriters1374(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 word0;
    F64 value7 = 0, value8 = 0, decimal0;
    if (load<U8>(input, 228)) {
        return U32(!load<U8>(input, 226));
    }
    store<U8>(input, 228, 1u);
    value4 = load<U32>(input, 208);
    value8 = load<F64>(value4, 0);
    value3 = load<U32>(input, 212);
    value7 = load<F64>(value3, 0);
    value5 = value8 < value7;
    value1 = value5;
    if (!U32(value1 & U32(value7 == 1.0))) {
        value6 = load<U32>(value4, 32);
        if (!value1) goto done10;
        value1 = value3;
        do {
            value2 = load<U32>(value1, 32);
            do {
                value7 = load<F64>(value2, 0);
                if (value1 == value2) goto done14;
                if (load<U32>(value2, 32) != value6) goto done14;
                decimal0 = value7 - load<F64>(value1, 0);
                if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done8;
            done14:;
                if (!(value7 != 1.0)) goto branch15;
                value2 = load<U32>(value2, 64);
            } while (value2);
        branch15:;
            if (load<F64>(value1, 0) == 1.0) goto done7;
            value1 = load<U32>(value1, 64);
        } while (value1);
        goto done9;
    }
    goto done3;
done10:;
    value1 = value3;
    do {
        value2 = load<U32>(value1, 32);
        do {
            value7 = load<F64>(value2, 0);
            if (value1 == value2) goto done18;
            if (load<U32>(value2, 32) != value6) goto done18;
            decimal0 = value7 - load<F64>(value1, 0);
            if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done8;
        done18:;
            if (!(value7 != 1.0)) goto branch19;
            value2 = load<U32>(value2, 64);
        } while (value2);
    branch19:;
        value1 = load<U32>(value1, 44);
    } while (value1);
done9:;
    value1 = 0u;
done8:;
    if (value5) {
        if (!value1) goto done7;
        value2 = load<U32>(value1, 44);
        goto done4;
    done7:;
        word0 = load<U32>(value3, 32);
        goto done5;
    }
    if (value1) {
        value2 = load<U32>(value1, 64);
        goto done4;
    }
    word0 = load<U32>(value3, 32) + 96u;
done5:;
    value2 = word0;
    value1 = 0u;
done4:;
    if (value2 == value4) goto done3;
    if (value1 == value3) goto done3;
    if (!(value2 != value3)) {
        goto done3;
    }
    if (!U32(U32(U32(U32(value8 < load<F64>(value2, 0)) ^ value5) ^ 4294967295u) & 1u)) {
        goto done3;
    }
    store<U32>(input, 216, value2);
    store<U32>(input, 212, value2);
    recordwriters1024(input);
    recordwriters1023(input);
    store<U32>(input, 212, value3);
    return U32(!load<U8>(input, 226));
done3:;
    store<U8>(input, 226, 1u);
    return 0u;
}

// 原函式 1375
U32 recordwriters1375(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 decimal1, decimal2, decimal0;
    U32 value9 = 0, value10 = 0, word0, word1;
    store<U8>(arg1, 455, 5u);
    decimal1 = load<F64>(arg2, 8);
    value3 = load<F64>(arg3, 8);
    decimal2 = load<F64>(arg3, 16);
    value4 = load<F64>(arg3, 0);
    value5 = decimal2 - value4;
    value6 = load<F64>(arg3, 24) - value3;
    value7 = ((decimal1 - value3) * value5) - (value6 * (load<F64>(arg2, 0) - value4));
    decimal2 = (load<F64>(arg2, 24) - value3) * value5;
    value8 = decimal2 - (value6 * (load<F64>(arg2, 16) - value4));
    decimal2 = (load<F64>(arg2, 40) - value3) * value5;
    decimal1 = (value7 - (value8 + value8)) + (decimal2 - (value6 * (load<F64>(arg2, 32) - value4)));
    value3 = value8 - value7;
    value10 = arg1 + 240u;
    arg3 = recordwriters573(decimal1, (value3 + value3), value7, value10);
    store<U8>(arg1, 454, arg3);
    if (!(arg3 & 255u)) {
        goto done2;
    }
    arg3 = 0u;
    do {
        value3 = load<F64>((value10 + (arg3 << 3)), 0u);
        if (value3 == 0.0) {
            value3 = load<F64>(arg2, 8);
            decimal0 = load<F64>(arg2, 0);
            goto done5;
        }
        if (value3 == 1.0) {
            value3 = load<F64>(arg2, 40);
            decimal0 = load<F64>(arg2, 32);
            goto done5;
        }
        value5 = value3 * value3;
        decimal0 = value5 * load<F64>(arg2, 40);
        value4 = 1.0 - value3;
        value6 = value4 * value4;
        decimal1 = value6 * load<F64>(arg2, 8);
        value4 = (value4 + value4) * value3;
        value3 = decimal0 + (decimal1 + (value4 * load<F64>(arg2, 24)));
        decimal0 = value5 * load<F64>(arg2, 32);
        decimal1 = value6 * load<F64>(arg2, 0);
        decimal0 = decimal0 + (decimal1 + (value4 * load<F64>(arg2, 16)));
    done5:;
        value4 = decimal0;
        value9 = arg1 + (arg3 << 4);
        store<F64>(value9, 8, value3);
        store<F64>(value9, 0, value4);
        ++arg3;
        word0 = arg3;
        value9 = load<U8>(arg1, 454);
        word1 = value9;
    } while (word0 < word1);
done2:;
    return value9;
}

// 原函式 1376
void recordwriters1376(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, decimal1, decimal2;
    value1 = load<U32>(input, 8);
    value5 = load<U8>(value1, 454);
    if (value5 >= 2u) {
        value8 = value5 - 1u;
        value5 = 0u;
        do {
            value3 = load<U32>(input, 0);
            word0 = load<U32>(input, 4);
            value4 = value1 + 240u;
            value10 = value5 << 3;
            value11 = value4 + value10;
            decimal1 = load<F64>(value11, 0);
            value2 = value5 + 1u;
            value6 = value2 << 3;
            value9 = value4 + value6;
            value12 = (decimal1 + load<F64>(value9, 0)) * 0.5;
            if (value12 == 0.0) {
                value12 = load<F64>(value3, 8);
                decimal1 = load<F64>(value3, 0);
                goto done5;
            }
            if (value12 == 1.0) {
                value12 = load<F64>(value3, 40);
                decimal1 = load<F64>(value3, 32);
                goto done5;
            }
            value14 = value12 * value12;
            decimal1 = value14 * load<F64>(value3, 40);
            value13 = 1.0 - value12;
            value15 = value13 * value13;
            decimal2 = value15 * load<F64>(value3, 8);
            value13 = (value13 + value13) * value12;
            value12 = decimal1 + (decimal2 + (value13 * load<F64>(value3, 24)));
            decimal1 = value14 * load<F64>(value3, 32);
            decimal2 = value15 * load<F64>(value3, 0);
            decimal1 = decimal1 + (decimal2 + (value13 * load<F64>(value3, 16)));
        done5:;
            if (recordwriters620(word0, decimal1, value12, 0u) < 0.0) {
                value5 = value2;
                goto done4;
            }
            value3 = 1u << (value5 & 31);
            word0 = value3;
            value7 = load<U16>(value1, 448);
            if (word0 & value7) {
                value4 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value4);
                value4 = (value4 & 255u) - value5;
                if (S32(value4) > 0) {
                    word0 = buffers447((value1 + (value5 << 4)), (value1 + (value2 << 4)), (value4 << 4));
                    value2 = value4 << 3;
                    word0 = buffers447(value11, value9, value2);
                    value4 = value1 + 344u;
                    word0 = buffers447((value4 + value10), (value4 + value6), value2);
                    value2 = load<U16>(value1, 448);
                    value4 = value2 & value3;
                    value6 = 0u - value3;
                    store<U16>(value1, 448, (value2 - (value4 + (value6 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value6) + value4)));
                }
                --value8;
                goto done9;
            }
            value4 = 1u << (value2 & 31);
            if (value4 & value7) {
                value7 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value7);
                value7 = (value7 & 255u) - value2;
                if (S32(value7) > 0) {
                    word0 = value1 + (value2 << 4);
                    value2 = value5 + 2u;
                    word0 = buffers447(word0, (value1 + (value2 << 4)), (value7 << 4));
                    word0 = value9;
                    value2 = value2 << 3;
                    value9 = value7 << 3;
                    word0 = buffers447(word0, ((value1 + value2) + 240u), value9);
                    word0 = value6;
                    value6 = value1 + 344u;
                    word0 = buffers447((word0 + value6), (value2 + value6), value9);
                    value2 = load<U16>(value1, 448);
                    value6 = value2 & value4;
                    value4 = 0u - value4;
                    store<U16>(value1, 448, (value2 - (value6 + (value4 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value4) + value6)));
                }
                --value8;
                goto done9;
            }
            store<U16>(value1, 448, (value3 | value7));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
            value3 = value4;
            value5 = value2;
        done9:;
            value1 = load<U32>(input, 8);
            store<U16>(value1, 448, (U32(load<U16>(value1, 448)) | value3));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
        done4:;
        } while (S32(value5) < S32(value8));
    }
}

// 原函式 1377
U32 recordwriters1377(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, decimal0, decimal1;
    U32 value9 = 0, word3;
    F32 value10 = 0, value11 = 0, real0, real1, real2, real3;
    value5 = load<F64>(arg3, 0);
    if (!U32(value5 < 1.000000238418579)) goto done2;
    if (!U32(value5 > -2.384185791015625e-07)) goto done2;
    value5 = load<F64>(arg2, 0);
    word3 = value5 < 8.881784197001252e-16;
    value5 = word3 ? 0.0 : (U32(value5 > 0.9999999999999991) ? 1.0 : value5);
    store<F64>(arg2, 0, value5);
    value6 = load<F64>(arg3, 0);
    word3 = value6 < 8.881784197001252e-16;
    value7 = word3 ? 0.0 : (U32(value6 > 0.9999999999999991) ? 1.0 : value6);
    store<F64>(arg3, 0, value7);
    if (value7 == 0.0) goto done6;
    if (value7 == 1.0) goto done6;
    if (value5 == 1.0) goto done5;
    if (arg5) goto done5;
    if (value5 == 0.0) goto done5;
done6:;
    arg5 = load<U32>(arg1, 4);
    if (value7 == 0.0) {
        value5 = load<F64>(arg5, 8);
        value6 = load<F64>(arg5, 0);
        goto done4;
    }
    if (value7 == 1.0) {
        value5 = load<F64>(arg5, 24);
        value6 = load<F64>(arg5, 16);
        goto done4;
    }
    value5 = 1.0 - value7;
    decimal0 = value5 * load<F64>(arg5, 0);
    value6 = decimal0 + (load<F64>(arg5, 16) * value7);
    decimal0 = value5 * load<F64>(arg5, 8);
    value5 = decimal0 + (load<F64>(arg5, 24) * value7);
    goto done4;
done5:;
    if (arg5) {
        value5 = load<F64>(arg4, 8);
        value6 = load<F64>(arg4, 0);
        goto done3;
    }
    arg5 = load<U32>(arg1, 0);
    if (value5 == 0.0) {
        value5 = load<F64>(arg5, 8);
        value6 = load<F64>(arg5, 0);
        goto done4;
    }
    if (value5 == 1.0) {
        value5 = load<F64>(arg5, 40);
        value6 = load<F64>(arg5, 32);
        goto done4;
    }
    value7 = value5 * value5;
    decimal0 = value7 * load<F64>(arg5, 40);
    value6 = 1.0 - value5;
    value8 = value6 * value6;
    decimal1 = value8 * load<F64>(arg5, 8);
    value6 = (value6 + value6) * value5;
    value5 = decimal0 + (decimal1 + (value6 * load<F64>(arg5, 24)));
    decimal0 = value7 * load<F64>(arg5, 32);
    decimal1 = value8 * load<F64>(arg5, 0);
    value6 = decimal0 + (decimal1 + (value6 * load<F64>(arg5, 16)));
done4:;
    store<F64>(arg4, 8, value5);
    store<F64>(arg4, 0, value6);
done3:;
    value7 = 0.0;
    value10 = F32(value6);
    real0 = value10;
    value11 = F32(value5);
    real1 = value11;
    arg5 = load<U32>(arg1, 4);
    real2 = F32(load<F64>(arg5, 0));
    real3 = F32(load<F64>(arg5, 8));
    if (!values554(real0, real1, real2, real3)) {
        real2 = F32(load<F64>(arg5, 16));
        real3 = F32(load<F64>(arg5, 24));
        if (!values554(value10, value11, real2, real3)) goto done12;
        value7 = 1.0;
        arg5 = arg5 + 16u;
    }
    store<U64>(arg4, 0, load<U64>(arg5, 0));
    store<U64>(arg4, 8, load<U64>(arg5, 8));
    store<F64>(arg3, 0, value7);
done12:;
    arg5 = load<U32>(arg1, 8);
    if (load<U8>(arg5, 454)) {
        decimal0 = load<F64>(arg5, 344);
        decimal0 = decimal0 - load<F64>(arg3, 0);
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done2;
    }
    arg3 = load<U32>(arg1, 0);
    if (F32(load<F64>(arg3, 0)) == value10) {
        decimal0 = 0.0;
        if (value11 == F32(load<F64>(arg3, 8))) goto done15;
    }
    value9 = 1u;
    if (value10 != F32(load<F64>(arg3, 32))) goto done2;
    if (value11 != F32(load<F64>(arg3, 40))) goto done2;
    arg3 = arg3 + 32u;
    decimal0 = 1.0;
done15:;
    value5 = decimal0;
    store<U64>(arg4, 0, load<U64>(arg3, 0));
    store<U64>(arg4, 8, load<U64>(arg3, 8));
    store<F64>(arg2, 0, value5);
    value9 = 1u;
done2:;
    return value9;
}

// 原函式 1379
void recordwriters1379(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F64 value9 = 0, value10 = 0, value11 = 0, decimal0, decimal1;
    F32 value12 = 0, value13 = 0, real1;
    U32 value14 = 0, word0;
    U64 value15 = 0;
    store<U8>(arg1, 455, 2u);
    decimal0 = load<F64>(arg2, 24);
    value5 = load<F64>(arg2, 8);
    value6 = decimal0 - value5;
    value4 = -value6;
    decimal0 = load<F64>(arg3, 24);
    value7 = load<F64>(arg3, 8);
    value10 = decimal0 - value7;
    decimal1 = load<F64>(arg2, 16);
    value8 = load<F64>(arg2, 0);
    value3 = decimal1 - value8;
    decimal1 = load<F64>(arg3, 16);
    value9 = load<F64>(arg3, 0);
    value11 = decimal1 - value9;
    value6 = (value10 * value3) - (value11 * value6);
    if (!U32(__builtin_fabs(value6) < 1.1920928955078125e-07)) {
        value5 = value5 - value7;
        decimal1 = value5 * value3;
        value3 = value8 - value9;
        store<F64>(arg1, 344, ((decimal1 + (value3 * value4)) / value6));
        value3 = ((value5 * value11) - (value3 * value10)) / value6;
        store<F64>(arg1, 240, value3);
        if (value3 == 0.0) {
            value4 = load<F64>(arg2, 8);
            decimal0 = load<F64>(arg2, 0);
            goto done3;
        }
        if (value3 == 1.0) {
            value4 = load<F64>(arg2, 24);
            decimal0 = load<F64>(arg2, 16);
            goto done3;
        }
        value5 = 1.0 - value3;
        decimal0 = value5 * load<F64>(arg2, 8);
        value4 = decimal0 + (load<F64>(arg2, 24) * value3);
        decimal0 = value5 * load<F64>(arg2, 0);
        decimal0 = decimal0 + (load<F64>(arg2, 16) * value3);
    done3:;
        value3 = decimal0;
        store<U8>(arg1, 454, 1u);
        store<F64>(arg1, 8, value4);
        store<F64>(arg1, 0, value3);
        return;
    }
    value12 = F32(((value3 * value5) + (value8 * value4)));
    word0 = __builtin_fabsf(value12) <= 9.5367431640625e-07f;
    value13 = F32(((value3 * value7) + (value9 * value4)));
    real1 = value13;
    if (word0 & U32(__builtin_fabsf(real1) <= 9.5367431640625e-07f)) goto done6;
    arg3 = __builtin_bit_cast(U32, value12);
    value14 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
    word0 = value14;
    arg3 = __builtin_bit_cast(U32, value13);
    arg3 = U32(S32(arg3) < 0) ? (0u - (arg3 & 2147483647u)) : arg3;
    if (U32(S32(word0) < S32((arg3 + 16u))) & U32(S32(arg3) < S32((value14 + 16u)))) goto done6;
    store<U8>(arg1, 454, 0u);
    return;
done6:;
    store<U64>(arg1, 240, 0ull);
    store<U64>(arg1, 352, 4607182418800017408ull);
    store<U64>(arg1, 344, 4607182418800017408ull);
    value15 = load<U64>(arg2, 0);
    store<U64>(arg1, 8, load<U64>(arg2, 8));
    store<U64>(arg1, 0, value15);
    store<U8>(arg1, 454, 2u);
    word0 = arg1;
    value4 = load<F64>(arg1, 248);
    if (value4 == 0.0) {
        value3 = load<F64>(arg2, 8);
        decimal1 = load<F64>(arg2, 0);
        goto done7;
    }
    if (value4 == 1.0) {
        value3 = load<F64>(arg2, 24);
        decimal1 = load<F64>(arg2, 16);
        goto done7;
    }
    value5 = 1.0 - value4;
    decimal1 = value5 * load<F64>(arg2, 8);
    value3 = decimal1 + (load<F64>(arg2, 24) * value4);
    decimal1 = value5 * load<F64>(arg2, 0);
    decimal1 = decimal1 + (load<F64>(arg2, 16) * value4);
done7:;
    store<F64>(word0, 16, decimal1);
    store<F64>(arg1, 24, value3);
}

// 原函式 1380
U32 recordwriters1380(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F64 value8 = 0, value9 = 0, decimal1, decimal2, decimal3, decimal0;
    U32 value10 = 0, frame = 0, value12 = 0, word0, word2;
    frame = clientmem::pushframe(112);
    value10 = load<U32>(arg1, 0);
    decimal1 = load<F64>(value10, 8);
    value12 = load<U32>(arg1, 4);
    value2 = load<F64>(value12, 8);
    decimal2 = load<F64>(value12, 16);
    value4 = load<F64>(value12, 0);
    value6 = decimal2 - value4;
    value7 = load<F64>(value12, 24) - value2;
    value5 = ((decimal1 - value2) * value6) - (value7 * (load<F64>(value10, 0) - value4));
    store<F64>(frame, 48, value5);
    decimal1 = (load<F64>(value10, 24) - value2) * value6;
    value8 = decimal1 - (value7 * (load<F64>(value10, 16) - value4));
    store<F64>(frame, 64, value8);
    decimal1 = (load<F64>(value10, 40) - value2) * value6;
    value9 = decimal1 - (value7 * (load<F64>(value10, 32) - value4));
    store<F64>(frame, 80, value9);
    decimal1 = (load<F64>(value10, 56) - value2) * value6;
    value4 = decimal1 - (value7 * (load<F64>(value10, 48) - value4));
    store<F64>(frame, 96, value4);
    value2 = value8 * 3.0;
    value3 = value9 * 3.0;
    value10 = mathusers1158((value4 - ((value5 - value2) + value3)), (value3 + ((value5 * 3.0) - (value2 + value2))), ((value5 * -3.0) + value2), value5, arg2);
    if (S32(value10) <= 0) goto done2;
    value12 = 0u;
    do {
        decimal0 = value5;
        value3 = load<F64>((arg2 + (value12 << 3)), 0u);
        if (value3 == 0.0) goto done4;
        decimal0 = value4;
        if (value3 == 1.0) goto done4;
        value2 = value3 * value3;
        decimal0 = value2;
        decimal1 = value2;
        value2 = 1.0 - value3;
        decimal1 = (decimal1 * (value2 * 3.0)) * value9;
        decimal2 = value2;
        value2 = value2 * value2;
        decimal0 = ((decimal0 * value3) * value4) + (decimal1 + (((decimal2 * value2) * value5) + (((value2 * 3.0) * value3) * value8)));
    done4:;
        if (!U32(__builtin_fabs(decimal0) < 1.1920928955078125e-07)) {
            value10 = load<U32>(arg1, 0);
            decimal1 = load<F64>(value10, 8);
            arg1 = load<U32>(arg1, 4);
            value2 = load<F64>(arg1, 8);
            decimal3 = load<F64>(value10, 0);
            value3 = load<F64>(arg1, 0);
            store<F64>(frame, 56, (((decimal1 - value2) * value7) + (value6 * (decimal3 - value3))));
            decimal1 = (load<F64>(value10, 24) - value2) * value7;
            store<F64>(frame, 72, (decimal1 + (value6 * (load<F64>(value10, 16) - value3))));
            decimal1 = (load<F64>(value10, 40) - value2) * value7;
            store<F64>(frame, 88, (decimal1 + (value6 * (load<F64>(value10, 32) - value3))));
            decimal1 = (load<F64>(value10, 56) - value2) * value7;
            store<F64>(frame, 104, (decimal1 + (value6 * (load<F64>(value10, 48) - value3))));
            value2 = value9 + ((value5 - value8) - value8);
            word2 = recordwriters573((((value8 - value9) * 3.0) + (value4 - value5)), (value2 + value2), (value8 - value5), frame);
            value10 = recordwriters1381((frame + 48u), frame, word2, 0.0, 0u, arg2);
            goto done2;
        }
        ++value12;
        word0 = value12;
    } while (word0 != value10);
done2:;
    clientmem::popframe(frame, 112);
    return value10;
}

// 原函式 1381
U32 recordwriters1381(U32 arg1, U32 arg2, U32 arg3, F64 arg4, U32 arg5, U32 arg6) {
    F64 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F64 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F64 value24 = 0, value25 = 0, decimal1, decimal2, decimal3, decimal0;
    U32 frame = 0, value27 = 0, value28 = 0, value29 = 0, value30 = 0, value31 = 0;
    U32 value32 = 0, value33 = 0;
    frame = clientmem::pushframe(48);
    value11 = load<F64>(arg1, 0);
    value8 = load<F64>(arg1, 32);
    value10 = load<F64>(arg1, 16);
    value13 = value11 + (value8 - (value10 + value10));
    value6 = load<F64>(arg1, 24);
    value9 = load<F64>(arg1, 40);
    decimal2 = ((value6 - value9) * 3.0) + load<F64>(arg1, 56);
    value12 = load<F64>(arg1, 8);
    value14 = decimal2 - value12;
    value8 = (((value10 - value8) * 3.0) + load<F64>(arg1, 48)) - value11;
    value7 = value12 + (value9 - (value6 + value6));
    decimal1 = (value13 * value14) - (value8 * value7);
    value9 = value10 - value11;
    decimal3 = value8;
    value8 = value6 - value12;
    value30 = (recordwriters573(decimal1, ((value9 * value14) - (decimal3 * value8)), ((value9 * value7) - (value13 * value8)), (arg2 + (arg3 << 3)))) + arg3;
    value29 = value30 << 3;
    arg3 = arg2 + value29;
    store<U64>(arg3, 0, 0ull);
    store<U64>(arg3, 8, 4607182418800017408ull);
    arg3 = value29 + 16u;
    if (S32(arg3) >= 16) {
        arg3 = arg3 >> 3;
        recordwriters1367((64u - (U32(__builtin_clzg((arg3 - 2u), 32)) << 1)), arg2, arg3);
    }
    if (S32(value30) < 0) goto done3;
    value28 = arg1 + 48u;
    arg3 = arg5 << 3;
    value32 = frame + arg3;
    value33 = (frame + 16u) + arg3;
    value31 = (frame + 32u) + arg3;
    arg5 = 0u;
repeat4:;
    arg3 = arg5;
    value16 = load<F64>((arg2 + (arg3 << 3)), 0u);
    decimal0 = value16;
    arg5 = arg3 + 1u;
    value23 = load<F64>((arg2 + (arg5 << 3)), 0u);
    if (decimal0 == value23) goto done5;
    value8 = (value16 + value23) * 0.5;
    if (value8 == 0.0) {
        store<U64>(frame, 40, load<U64>(arg1, 8));
        store<U64>(frame, 32, load<U64>(arg1, 0));
        goto done6;
    }
    if (value8 == 1.0) {
        store<U64>(frame, 40, load<U64>(value28, 8));
        store<U64>(frame, 32, load<U64>(value28, 0));
        goto done6;
    }
    value10 = load<F64>(arg1, 48);
    value6 = load<F64>(arg1, 32);
    value11 = load<F64>(arg1, 16);
    value12 = load<F64>(arg1, 0);
    value9 = value8 * value8;
    value13 = value8 * value9;
    decimal1 = value13 * load<F64>(arg1, 56);
    decimal2 = value9;
    value9 = 1.0 - value8;
    value14 = decimal2 * (value9 * 3.0);
    decimal2 = value14 * load<F64>(arg1, 40);
    decimal3 = value9;
    value9 = value9 * value9;
    value7 = decimal3 * value9;
    decimal3 = value7 * load<F64>(arg1, 8);
    value9 = value8 * (value9 * 3.0);
    store<F64>(frame, 40, (decimal1 + (decimal2 + (decimal3 + (value9 * load<F64>(arg1, 24))))));
    store<F64>(frame, 32, ((value13 * value10) + ((value14 * value6) + ((value7 * value12) + (value9 * value11)))));
done6:;
    value17 = value8 - value16;
    value24 = load<F64>(value31, 0);
    value9 = value24 - arg4;
    value11 = load<F64>(arg1, 56);
    value18 = load<F64>(arg1, 40);
    value19 = load<F64>(arg1, 24);
    value12 = load<F64>(arg1, 8);
    value13 = load<F64>(arg1, 48);
    value20 = load<F64>(arg1, 32);
    value21 = load<F64>(arg1, 16);
    value14 = load<F64>(arg1, 0);
    do {
        value17 = value17 * 0.5;
        value7 = value8 - value17;
        value7 = U32(value7 > value16) ? value7 : value16;
        decimal0 = value7;
        if (decimal0 == 0.0) {
            store<U64>(frame, 24, load<U64>(arg1, 8));
            store<U64>(frame, 16, load<U64>(arg1, 0));
            goto done10;
        }
        if (value7 == 1.0) {
            store<U64>(frame, 24, load<U64>(value28, 8));
            store<U64>(frame, 16, load<U64>(value28, 0));
            goto done10;
        }
        value6 = value7 * value7;
        value22 = value7 * value6;
        decimal2 = value6;
        value6 = 1.0 - value7;
        value15 = decimal2 * (value6 * 3.0);
        decimal3 = value6;
        value6 = value6 * value6;
        value10 = decimal3 * value6;
        value6 = value7 * (value6 * 3.0);
        store<F64>(frame, 24, ((value22 * value11) + ((value15 * value18) + ((value10 * value12) + (value6 * value19)))));
        store<F64>(frame, 16, ((value22 * value13) + ((value15 * value20) + ((value10 * value14) + (value6 * value21)))));
    done10:;
        decimal0 = load<F64>(frame, 16);
        value25 = load<F64>(frame, 32);
        if ((__builtin_fabs((decimal0 - value25))) < 5.960464477539063e-08) {
            decimal0 = load<F64>(frame, 24);
            decimal0 = decimal0 - load<F64>(frame, 40);
            if (__builtin_fabs(decimal0) < 5.960464477539063e-08) goto done5;
        }
        value6 = load<F64>(value33, 0) - arg4;
        value29 = value9 > 0.0;
        if (value29) {
            if (!U32(value6 < value9)) goto done17;
            goto done16;
        }
        if (value6 > value9) goto done16;
    done17:;
        value7 = value8 + value17;
        decimal0 = value7;
        if (decimal0 > value23) goto done5;
        if (value7 == 0.0) {
            store<U64>(frame, 8, load<U64>(arg1, 8));
            store<U64>(frame, 0, load<U64>(arg1, 0));
            goto done19;
        }
        if (value7 == 1.0) {
            store<U64>(frame, 8, load<U64>(value28, 8));
            store<U64>(frame, 0, load<U64>(value28, 0));
            goto done19;
        }
        value6 = value7 * value7;
        value22 = value7 * value6;
        decimal2 = value6;
        value6 = 1.0 - value7;
        value15 = decimal2 * (value6 * 3.0);
        decimal3 = value6;
        value6 = value6 * value6;
        value10 = decimal3 * value6;
        value6 = value7 * (value6 * 3.0);
        store<F64>(frame, 8, ((value22 * value11) + ((value15 * value18) + ((value10 * value12) + (value6 * value19)))));
        store<F64>(frame, 0, ((value22 * value13) + ((value15 * value20) + ((value10 * value14) + (value6 * value21)))));
    done19:;
        decimal0 = load<F64>(frame, 0) - value25;
        if (__builtin_fabs(decimal0) < 5.960464477539063e-08) {
            decimal0 = load<F64>(frame, 8);
            decimal0 = decimal0 - load<F64>(frame, 40);
            if (__builtin_fabs(decimal0) < 5.960464477539063e-08) goto done5;
        }
        value6 = load<F64>(value32, 0) - arg4;
        if (value29) {
            if (!U32(value6 >= value9)) goto done16;
            goto done15;
        }
        if (value6 <= value9) goto done15;
    done16:;
        value9 = value12;
        decimal0 = value14;
        if (value7 == 0.0) goto done24;
        value9 = value11;
        decimal0 = value13;
        if (value7 == 1.0) goto done24;
        value8 = value7 * value7;
        value15 = value7 * value8;
        decimal1 = value8;
        value8 = 1.0 - value7;
        value10 = decimal1 * (value8 * 3.0);
        decimal2 = value8;
        value8 = value8 * value8;
        value6 = decimal2 * value8;
        value8 = value7 * (value8 * 3.0);
        value9 = (value15 * value11) + ((value10 * value18) + ((value6 * value12) + (value8 * value19)));
        decimal0 = (value15 * value13) + ((value10 * value20) + ((value6 * value14) + (value8 * value21)));
    done24:;
        value8 = decimal0;
        store<F64>(frame, 40, value9);
        store<F64>(frame, 32, value8);
        value24 = load<F64>(value31, 0);
        value6 = value24 - arg4;
        value9 = value6;
        decimal0 = value9;
        value8 = value7;
        goto done14;
    done15:;
        value6 = value24 - arg4;
        value7 = value8;
    done14:;
    } while (!U32(__builtin_fabs(value6) < 1.1920928955078125e-07));
    if (!U32(value7 >= 0.0)) goto done5;
    if (S32(value27) > 2) {
        value27 = 0u;
        goto done3;
    }
    store<F64>((arg6 + (value27 << 3)), 0u, value7);
    ++value27;
done5:;
    if (arg3 != value30) goto repeat4;
done3:;
    clientmem::popframe(frame, 48);
    return value27;
}

// 原函式 1382
void recordwriters1382(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, decimal1;
    F64 decimal2, decimal3;
    value1 = load<U32>(input, 8);
    value5 = load<U8>(value1, 454);
    if (value5 >= 2u) {
        value8 = value5 - 1u;
        value5 = 0u;
        do {
            value3 = load<U32>(input, 0);
            word0 = load<U32>(input, 4);
            value4 = value1 + 240u;
            value10 = value5 << 3;
            value11 = value4 + value10;
            decimal1 = load<F64>(value11, 0);
            value2 = value5 + 1u;
            value6 = value2 << 3;
            value9 = value4 + value6;
            value12 = (decimal1 + load<F64>(value9, 0)) * 0.5;
            if (value12 == 0.0) {
                value12 = load<F64>(value3, 8);
                decimal1 = load<F64>(value3, 0);
                goto done5;
            }
            if (value12 == 1.0) {
                value12 = load<F64>(value3, 56);
                decimal1 = load<F64>(value3, 48);
                goto done5;
            }
            value13 = value12 * value12;
            value14 = value13 * value12;
            decimal1 = value14 * load<F64>(value3, 56);
            decimal2 = value13;
            value13 = 1.0 - value12;
            value15 = decimal2 * (value13 * 3.0);
            decimal2 = value15 * load<F64>(value3, 40);
            decimal3 = value13;
            value13 = value13 * value13;
            value16 = decimal3 * value13;
            decimal3 = value16 * load<F64>(value3, 8);
            value13 = (value13 * 3.0) * value12;
            value12 = decimal1 + (decimal2 + (decimal3 + (value13 * load<F64>(value3, 24))));
            decimal1 = value14 * load<F64>(value3, 48);
            decimal2 = value15 * load<F64>(value3, 32);
            decimal3 = value16 * load<F64>(value3, 0);
            decimal1 = decimal1 + (decimal2 + (decimal3 + (value13 * load<F64>(value3, 16))));
        done5:;
            if (recordwriters620(word0, decimal1, value12, 0u) < 0.0) {
                value5 = value2;
                goto done4;
            }
            value3 = 1u << (value5 & 31);
            word0 = value3;
            value7 = load<U16>(value1, 448);
            if (word0 & value7) {
                value4 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value4);
                value4 = (value4 & 255u) - value5;
                if (S32(value4) > 0) {
                    word0 = buffers447((value1 + (value5 << 4)), (value1 + (value2 << 4)), (value4 << 4));
                    value2 = value4 << 3;
                    word0 = buffers447(value11, value9, value2);
                    value4 = value1 + 344u;
                    word0 = buffers447((value4 + value10), (value4 + value6), value2);
                    value2 = load<U16>(value1, 448);
                    value4 = value2 & value3;
                    value6 = 0u - value3;
                    store<U16>(value1, 448, (value2 - (value4 + (value6 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value6) + value4)));
                }
                --value8;
                goto done9;
            }
            value4 = 1u << (value2 & 31);
            if (value4 & value7) {
                value7 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value7);
                value7 = (value7 & 255u) - value2;
                if (S32(value7) > 0) {
                    word0 = value1 + (value2 << 4);
                    value2 = value5 + 2u;
                    word0 = buffers447(word0, (value1 + (value2 << 4)), (value7 << 4));
                    word0 = value9;
                    value2 = value2 << 3;
                    value9 = value7 << 3;
                    word0 = buffers447(word0, ((value1 + value2) + 240u), value9);
                    word0 = value6;
                    value6 = value1 + 344u;
                    word0 = buffers447((word0 + value6), (value2 + value6), value9);
                    value2 = load<U16>(value1, 448);
                    value6 = value2 & value4;
                    value4 = 0u - value4;
                    store<U16>(value1, 448, (value2 - (value6 + (value4 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value4) + value6)));
                }
                --value8;
                goto done9;
            }
            store<U16>(value1, 448, (value3 | value7));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
            value3 = value4;
            value5 = value2;
        done9:;
            value1 = load<U32>(input, 8);
            store<U16>(value1, 448, (U32(load<U16>(value1, 448)) | value3));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
        done4:;
        } while (S32(value5) < S32(value8));
    }
}

// 原函式 1383
U32 recordwriters1383(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    F64 value11 = 0, value12 = 0, value13 = 0, value14 = 0, decimal0, decimal1;
    F64 rootvalue;
    F64 decimal2, decimal3;
    U32 frame = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0, word0;
    U32 word3;
    F32 value20 = 0, value21 = 0, real0;
    frame = stackptr - 32u;
    value6 = load<F64>(arg3, 0);
    if (!U32(value6 < 1.0000001192092896)) goto done2;
    if (!U32(value6 > -1.1920928955078125e-07)) goto done2;
    value6 = load<F64>(arg2, 0);
    word3 = value6 < 8.881784197001252e-16;
    value6 = word3 ? 0.0 : (U32(value6 > 0.9999999999999991) ? 1.0 : value6);
    store<F64>(arg2, 0, value6);
    value7 = load<F64>(arg3, 0);
    word3 = value7 < 8.881784197001252e-16;
    value7 = word3 ? 0.0 : (U32(value7 > 0.9999999999999991) ? 1.0 : value7);
    store<F64>(arg3, 0, value7);
    value17 = load<U32>(arg1, 4);
    if (value7 == 0.0) {
        store<U64>(frame, 24, load<U64>(value17, 8));
        store<U64>(frame, 16, load<U64>(value17, 0));
        goto done3;
    }
    if (value7 == 1.0) {
        store<U64>(frame, 24, load<U64>(value17, 24));
        store<U64>(frame, 16, load<U64>(value17, 16));
        goto done3;
    }
    value5 = load<F64>(value17, 24);
    value10 = load<F64>(value17, 8);
    value8 = 1.0 - value7;
    decimal1 = value8 * load<F64>(value17, 0);
    store<F64>(frame, 16, (decimal1 + (load<F64>(value17, 16) * value7)));
    store<F64>(frame, 24, ((value8 * value10) + (value5 * value7)));
done3:;
    value16 = load<U32>(arg1, 0);
    if (value6 == 0.0) {
        store<U64>(frame, 8, load<U64>(value16, 8));
        store<U64>(frame, 0, load<U64>(value16, 0));
        goto done6;
    }
    if (value6 == 1.0) {
        store<U64>(frame, 8, load<U64>(value16, 56));
        store<U64>(frame, 0, load<U64>(value16, 48));
        goto done6;
    }
    value10 = load<F64>(value16, 48);
    value8 = load<F64>(value16, 32);
    value11 = load<F64>(value16, 16);
    value9 = load<F64>(value16, 0);
    value5 = value6 * value6;
    value12 = value5 * value6;
    decimal1 = value12 * load<F64>(value16, 56);
    decimal2 = value5;
    value5 = 1.0 - value6;
    value13 = decimal2 * (value5 * 3.0);
    decimal2 = value13 * load<F64>(value16, 40);
    decimal3 = value5;
    value5 = value5 * value5;
    value14 = decimal3 * value5;
    decimal3 = value14 * load<F64>(value16, 8);
    value5 = (value5 * 3.0) * value6;
    store<F64>(frame, 8, (decimal1 + (decimal2 + (decimal3 + (value5 * load<F64>(value16, 24))))));
    store<F64>(frame, 0, ((value12 * value10) + ((value13 * value8) + ((value14 * value9) + (value5 * value11)))));
done6:;
    value8 = load<F64>(frame, 16);
    value11 = load<F64>(frame, 0);
    value12 = value8 - value11;
    word0 = __builtin_fabs(value12) < 7.62939453125e-06;
    value5 = load<F64>(frame, 24);
    value10 = load<F64>(frame, 8);
    value9 = value5 - value10;
    decimal1 = value9;
    if (word0 & U32(__builtin_fabs(decimal1) < 7.62939453125e-06)) goto done9;
    rootvalue = __builtin_sqrt(((value12 * value12) + (value9 * value9)));
    value9 = U32(value8 > value11) ? value11 : value8;
    value9 = U32(value5 < value9) ? value5 : value9;
    value9 = -(U32(value9 > value10) ? value10 : value9);
    value8 = U32(value8 < value11) ? value11 : value8;
    value5 = U32(value5 > value8) ? value5 : value8;
    value5 = U32(value5 < value10) ? value10 : value5;
    value5 = U32(value5 < value9) ? value9 : value5;
    value20 = F32((rootvalue + value5));
    value21 = F32(value5);
    word0 = __builtin_fabsf(value21) <= 6.103515625e-05f;
    if (word0 & U32(__builtin_fabsf(value20) <= 6.103515625e-05f)) goto done9;
    value16 = 0u;
    value18 = __builtin_bit_cast(U32, value21);
    value19 = U32(S32(value18) < 0) ? (0u - (value18 & 2147483647u)) : value18;
    word0 = value19;
    value18 = __builtin_bit_cast(U32, value20);
    value18 = U32(S32(value18) < 0) ? (0u - (value18 & 2147483647u)) : value18;
    if (S32(word0) >= S32((value18 + 256u))) goto done2;
    if (S32(value18) >= S32((value19 + 256u))) goto done2;
done9:;
    value16 = frame + 16u;
    if (value7 == 0.0) goto done11;
    if (value7 == 1.0) goto done11;
    if (!arg5) {
        value16 = U32(U32(value6 != 1.0) ? U32(arg5 ? frame : U32(U32(value6 != 0.0) ? (frame + 16u) : frame)) : frame);
    done11:;
        store<U64>(arg4, 0, load<U64>(value16, 0));
        store<U64>(arg4, 8, load<U64>(value16, 8));
        value17 = load<U32>(arg1, 4);
    }
    value20 = F32(load<F64>(arg4, 8));
    value21 = F32(load<F64>(arg4, 0));
    real0 = value21;
    if (real0 == F32(load<F64>(value17, 0))) {
        value6 = 0.0;
        if (value20 == F32(load<F64>(value17, 8))) goto done13;
    }
    if (value21 != F32(load<F64>(value17, 16))) goto done12;
    value6 = 1.0;
    if (value20 != F32(load<F64>(value17, 24))) goto done12;
done13:;
    store<F64>(arg3, 0, value6);
done12:;
    arg1 = load<U32>(arg1, 0);
    if (value21 != F32(load<F64>(arg1, 0))) goto done16;
    if (value20 != F32(load<F64>(arg1, 8))) goto done16;
    value6 = 0.0;
    decimal0 = load<F64>(arg2, 0);
    if (!(__builtin_fabs(decimal0) < 1.1920928955078125e-07)) {
    done16:;
        value16 = 1u;
        if (value21 != F32(load<F64>(arg1, 48))) goto done2;
        if (value20 != F32(load<F64>(arg1, 56))) goto done2;
        value6 = 1.0;
        decimal0 = load<F64>(arg2, 0) + -1.0;
        if (!U32(__builtin_fabs(decimal0) < 1.1920928955078125e-07)) goto done2;
    }
    store<F64>(arg2, 0, value6);
    value16 = 1u;
done2:;
    return value16;
}

// 原函式 1385
U32 recordwriters1385(U32 arg1, U32 arg2, U32 arg3) {
    F64 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, decimal1;
    F64 decimal2, decimal3, decimal0;
    U32 value8 = 0, value9 = 0, word0, word1;
    F32 value10 = 0;
    store<U8>(arg1, 455, 4u);
    decimal1 = load<F64>(arg2, 40);
    value3 = load<F64>(arg3, 8);
    decimal2 = load<F64>(arg3, 16);
    value4 = load<F64>(arg3, 0);
    value5 = decimal2 - value4;
    value6 = load<F64>(arg3, 24) - value3;
    decimal1 = ((decimal1 - value3) * value5) - (value6 * (load<F64>(arg2, 32) - value4));
    decimal2 = (load<F64>(arg2, 8) - value3) * value5;
    value7 = decimal2 - (value6 * (load<F64>(arg2, 0) - value4));
    decimal3 = (load<F64>(arg2, 24) - value3) * value5;
    decimal3 = decimal3 - (value6 * (load<F64>(arg2, 16) - value4));
    value3 = F64(load<F32>(arg2, 48));
    value3 = ((decimal3 * value3) + (value3 * -0.0)) + 0.0;
    decimal1 = decimal1 + (value7 - (value3 + value3));
    value3 = value3 - value7;
    value9 = arg1 + 240u;
    arg3 = recordwriters573(decimal1, (value3 + value3), value7, value9);
    store<U8>(arg1, 454, arg3);
    if (!(arg3 & 255u)) {
        goto done2;
    }
    arg3 = 0u;
    do {
        value3 = load<F64>((value9 + (arg3 << 3)), 0u);
        if (value3 == 0.0) {
            value4 = load<F64>(arg2, 8);
            decimal0 = load<F64>(arg2, 0);
            goto done5;
        }
        if (value3 == 1.0) {
            value4 = load<F64>(arg2, 40);
            decimal0 = load<F64>(arg2, 32);
            goto done5;
        }
        value4 = load<F64>(arg2, 8);
        decimal1 = load<F64>(arg2, 40);
        decimal2 = load<F64>(arg2, 24);
        value10 = load<F32>(arg2, 48);
        value6 = F64(value10);
        value5 = decimal2 * value6;
        decimal0 = (value4 + (decimal1 - (value5 + value5))) * value3;
        value5 = value5 - value4;
        decimal0 = ((decimal0 + (value5 + value5)) * value3) + value4;
        value10 = value10 + -1.0f;
        value4 = F64((value10 + value10));
        value7 = ((value4 - (value4 * value3)) * value3) + 1.0;
        value4 = decimal0 / value7;
        value5 = load<F64>(arg2, 0);
        decimal1 = load<F64>(arg2, 32);
        value6 = load<F64>(arg2, 16) * value6;
        decimal0 = (value5 + (decimal1 - (value6 + value6))) * value3;
        value6 = value6 - value5;
        decimal0 = (((decimal0 + (value6 + value6)) * value3) + value5) / value7;
    done5:;
        value3 = decimal0;
        value8 = arg1 + (arg3 << 4);
        store<F64>(value8, 8, value4);
        store<F64>(value8, 0, value3);
        ++arg3;
        word0 = arg3;
        value8 = load<U8>(arg1, 454);
        word1 = value8;
    } while (word0 < word1);
done2:;
    return value8;
}

// 原函式 1386
void recordwriters1386(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    U32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, word0;
    F64 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, decimal1;
    F64 decimal2, decimal3;
    F32 value17 = 0;
    value1 = load<U32>(input, 8);
    value5 = load<U8>(value1, 454);
    if (value5 >= 2u) {
        value8 = value5 - 1u;
        value5 = 0u;
        do {
            value3 = load<U32>(input, 0);
            word0 = load<U32>(input, 4);
            value4 = value1 + 240u;
            value10 = value5 << 3;
            value11 = value4 + value10;
            decimal1 = load<F64>(value11, 0);
            value2 = value5 + 1u;
            value6 = value2 << 3;
            value9 = value4 + value6;
            value13 = (decimal1 + load<F64>(value9, 0)) * 0.5;
            if (value13 == 0.0) {
                value12 = load<F64>(value3, 8);
                decimal1 = load<F64>(value3, 0);
                goto done5;
            }
            if (value13 == 1.0) {
                value12 = load<F64>(value3, 40);
                decimal1 = load<F64>(value3, 32);
                goto done5;
            }
            value12 = load<F64>(value3, 8);
            decimal2 = load<F64>(value3, 40);
            decimal3 = load<F64>(value3, 24);
            value17 = load<F32>(value3, 48);
            value15 = F64(value17);
            value14 = decimal3 * value15;
            decimal1 = (value12 + (decimal2 - (value14 + value14))) * value13;
            value14 = value14 - value12;
            decimal1 = ((decimal1 + (value14 + value14)) * value13) + value12;
            value17 = value17 + -1.0f;
            value12 = F64((value17 + value17));
            value16 = ((value12 - (value12 * value13)) * value13) + 1.0;
            value12 = decimal1 / value16;
            value14 = load<F64>(value3, 0);
            decimal2 = load<F64>(value3, 32);
            value15 = load<F64>(value3, 16) * value15;
            decimal1 = (value14 + (decimal2 - (value15 + value15))) * value13;
            value15 = value15 - value14;
            decimal1 = (((decimal1 + (value15 + value15)) * value13) + value14) / value16;
        done5:;
            if (recordwriters620(word0, decimal1, value12, 0u) < 0.0) {
                value5 = value2;
                goto done4;
            }
            value3 = 1u << (value5 & 31);
            word0 = value3;
            value7 = load<U16>(value1, 448);
            if (word0 & value7) {
                value4 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value4);
                value4 = (value4 & 255u) - value5;
                if (S32(value4) > 0) {
                    word0 = buffers447((value1 + (value5 << 4)), (value1 + (value2 << 4)), (value4 << 4));
                    value2 = value4 << 3;
                    word0 = buffers447(value11, value9, value2);
                    value4 = value1 + 344u;
                    word0 = buffers447((value4 + value10), (value4 + value6), value2);
                    value2 = load<U16>(value1, 448);
                    value4 = value2 & value3;
                    value6 = 0u - value3;
                    store<U16>(value1, 448, (value2 - (value4 + (value6 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value6) + value4)));
                }
                --value8;
                goto done9;
            }
            value4 = 1u << (value2 & 31);
            if (value4 & value7) {
                value7 = U32(load<U8>(value1, 454)) - 1u;
                store<U8>(value1, 454, value7);
                value7 = (value7 & 255u) - value2;
                if (S32(value7) > 0) {
                    word0 = value1 + (value2 << 4);
                    value2 = value5 + 2u;
                    word0 = buffers447(word0, (value1 + (value2 << 4)), (value7 << 4));
                    word0 = value9;
                    value2 = value2 << 3;
                    value9 = value7 << 3;
                    word0 = buffers447(word0, ((value1 + value2) + 240u), value9);
                    word0 = value6;
                    value6 = value1 + 344u;
                    word0 = buffers447((word0 + value6), (value2 + value6), value9);
                    value2 = load<U16>(value1, 448);
                    value6 = value2 & value4;
                    value4 = 0u - value4;
                    store<U16>(value1, 448, (value2 - (value6 + (value4 & (value2 >> 1)))));
                    value2 = load<U16>(value1, 450);
                    store<U16>((value1 + 450u), 0u, (value2 - (((value2 >> 1) & value4) + value6)));
                }
                --value8;
                goto done9;
            }
            store<U16>(value1, 448, (value3 | value7));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
            value3 = value4;
            value5 = value2;
        done9:;
            value1 = load<U32>(input, 8);
            store<U16>(value1, 448, (U32(load<U16>(value1, 448)) | value3));
            store<U16>((value1 + 450u), 0u, (U32(load<U16>(value1, 450)) | value3));
        done4:;
        } while (S32(value5) < S32(value8));
    }
}

// 原函式 1387
U32 recordwriters1387(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    F64 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, decimal0;
    F64 decimal1, decimal2;
    F32 value10 = 0, value11 = 0, real3, real1, real2, real0;
    U32 value12 = 0, word3;
    value5 = load<F64>(arg3, 0);
    if (!U32(value5 < 1.000000238418579)) goto done2;
    if (!U32(value5 > -2.384185791015625e-07)) goto done2;
    value5 = load<F64>(arg2, 0);
    word3 = value5 < 8.881784197001252e-16;
    value6 = word3 ? 0.0 : (U32(value5 > 0.9999999999999991) ? 1.0 : value5);
    store<F64>(arg2, 0, value6);
    value5 = load<F64>(arg3, 0);
    word3 = value5 < 8.881784197001252e-16;
    value5 = word3 ? 0.0 : (U32(value5 > 0.9999999999999991) ? 1.0 : value5);
    store<F64>(arg3, 0, value5);
    if (value5 == 0.0) goto done6;
    if (value5 == 1.0) goto done6;
    if (value6 == 1.0) goto done5;
    if (arg5) goto done5;
    if (value6 == 0.0) goto done5;
done6:;
    arg5 = load<U32>(arg1, 4);
    if (value5 == 0.0) {
        value5 = load<F64>(arg5, 8);
        value6 = load<F64>(arg5, 0);
        goto done4;
    }
    if (value5 == 1.0) {
        value5 = load<F64>(arg5, 24);
        value6 = load<F64>(arg5, 16);
        goto done4;
    }
    value7 = 1.0 - value5;
    decimal0 = value7 * load<F64>(arg5, 0);
    value6 = decimal0 + (load<F64>(arg5, 16) * value5);
    decimal0 = value7 * load<F64>(arg5, 8);
    value5 = decimal0 + (load<F64>(arg5, 24) * value5);
    goto done4;
done5:;
    if (arg5) {
        value5 = load<F64>(arg4, 8);
        value6 = load<F64>(arg4, 0);
        goto done3;
    }
    arg5 = load<U32>(arg1, 0);
    if (value6 == 0.0) {
        value5 = load<F64>(arg5, 8);
        value6 = load<F64>(arg5, 0);
        goto done4;
    }
    if (value6 == 1.0) {
        value5 = load<F64>(arg5, 40);
        value6 = load<F64>(arg5, 32);
        goto done4;
    }
    value5 = load<F64>(arg5, 8);
    decimal1 = load<F64>(arg5, 40);
    decimal2 = load<F64>(arg5, 24);
    value10 = load<F32>(arg5, 48);
    value8 = F64(value10);
    value7 = decimal2 * value8;
    decimal0 = (value5 + (decimal1 - (value7 + value7))) * value6;
    value7 = value7 - value5;
    decimal0 = ((decimal0 + (value7 + value7)) * value6) + value5;
    value10 = value10 + -1.0f;
    value5 = F64((value10 + value10));
    value9 = ((value5 - (value5 * value6)) * value6) + 1.0;
    value5 = decimal0 / value9;
    value7 = load<F64>(arg5, 0);
    decimal1 = load<F64>(arg5, 32);
    value8 = load<F64>(arg5, 16) * value8;
    decimal0 = (value7 + (decimal1 - (value8 + value8))) * value6;
    value8 = value8 - value7;
    value6 = (((decimal0 + (value8 + value8)) * value6) + value7) / value9;
done4:;
    store<F64>(arg4, 8, value5);
    store<F64>(arg4, 0, value6);
done3:;
    value7 = 0.0;
    value10 = F32(value6);
    real0 = value10;
    value11 = F32(value5);
    real1 = value11;
    arg5 = load<U32>(arg1, 4);
    real2 = F32(load<F64>(arg5, 0));
    real3 = F32(load<F64>(arg5, 8));
    if (!values554(real0, real1, real2, real3)) {
        real2 = F32(load<F64>(arg5, 16));
        real3 = F32(load<F64>(arg5, 24));
        if (!values554(value10, value11, real2, real3)) goto done12;
        value7 = 1.0;
        arg5 = arg5 + 16u;
    }
    store<U64>(arg4, 0, load<U64>(arg5, 0));
    store<U64>(arg4, 8, load<U64>(arg5, 8));
    store<F64>(arg3, 0, value7);
done12:;
    arg5 = load<U32>(arg1, 8);
    if (load<U8>(arg5, 454)) {
        decimal0 = load<F64>(arg5, 344);
        decimal0 = decimal0 - load<F64>(arg3, 0);
        if (__builtin_fabs(decimal0) < 1.1920928955078125e-07) goto done2;
    }
    arg3 = load<U32>(arg1, 0);
    if (F32(load<F64>(arg3, 0)) == value10) {
        decimal0 = 0.0;
        if (value11 == F32(load<F64>(arg3, 8))) goto done15;
    }
    value12 = 1u;
    if (value10 != F32(load<F64>(arg3, 32))) goto done2;
    if (value11 != F32(load<F64>(arg3, 40))) goto done2;
    arg3 = arg3 + 32u;
    decimal0 = 1.0;
done15:;
    value5 = decimal0;
    store<U64>(arg4, 0, load<U64>(arg3, 0));
    store<U64>(arg4, 8, load<U64>(arg3, 8));
    store<F64>(arg2, 0, value5);
    value12 = 1u;
done2:;
    return value12;
}

// 原函式 1389
void recordwriters1389(U32 arg1, U32 arg2) {
    U32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    U32 value8 = 0, value9 = 0, word0, word1, word2;
    F64 value10 = 0, value11 = 0, value12 = 0;
    value2 = load<U8>(arg1, 454);
    word0 = value2;
    if (word0 >= 3u) {
        value3 = arg1 + 360u;
        value4 = arg1 + 352u;
        value5 = arg1 + 256u;
        value6 = arg1 + 248u;
        value7 = arg1 + 32u;
        value8 = arg1 + 16u;
        do {
            --value2;
            store<U8>(arg1, 454, value2);
            value2 = value2 & 255u;
            word0 = value2;
            if (word0 < 2u) goto done3;
            --value2;
            word0 = buffers447(value8, value7, (value2 << 4));
            value2 = value2 << 3;
            word0 = buffers447(value6, value5, value2);
            word0 = buffers447(value4, value3, value2);
            value2 = load<U16>(arg1, 448);
            value9 = value2 & 2u;
            store<U16>(arg1, 448, (value2 - (value9 + ((value2 >> 1) & 32766u))));
            value2 = load<U16>(arg1, 450);
            store<U16>(arg1, 450, (value2 - (((value2 >> 1) & 32766u) + value9)));
            value2 = load<U8>(arg1, 454);
            word0 = value2;
        } while (word0 > 2u);
    }
    if (value2 != 2u) goto done7;
    if (arg2) goto done7;
    value2 = 1u;
    arg2 = 1u;
    value11 = load<F64>(arg1, 240);
    if (value11 != 0.0) {
        value10 = load<F64>(arg1, 344);
        arg2 = U32(U32(value10 == 0.0) | U32(value10 == 1.0));
    }
    value10 = load<F64>(arg1, 248);
    if (value10 == 1.0) goto done10;
    value12 = load<F64>(arg1, 352);
    value2 = U32(value12 == 0.0) | U32(value12 == 1.0);
    word1 = value2;
    if ((arg2 | word1)) goto done10;
    store<U8>(arg1, 454, 1u);
    value2 = 0u;
    goto done9;
done10:;
    if (!(!U32((__builtin_fabs((value11 - value10))) < 1.1920928955078125e-07))) {
        if (arg2 & value2) {
            if (value11 == 0.0) {
                value11 = load<F64>(arg1, 344);
                if (value11 == 0.0) goto done2;
                if (value11 == 1.0) goto done2;
                if (value10 == 1.0) goto done12;
                goto done2;
            }
            if (value10 != 1.0) goto done2;
        done12:;
            value10 = load<F64>(arg1, 352);
            if (U32(value10 != 0.0) & U32(value10 != 1.0)) goto done2;
            store<U8>(arg1, 454, 1u);
            value2 = 0u;
            goto done9;
        }
        store<U8>(arg1, 454, 1u);
        if (value2) goto done3;
    done9:;
        arg2 = value2 + 1u;
        value3 = value2 ^ 1u;
        word0 = buffers447((arg1 + (value2 << 4)), (arg1 + (arg2 << 4)), (value3 << 4));
        value4 = arg1 + 240u;
        value5 = value2 << 3;
        arg2 = arg2 << 3;
        value3 = value3 << 3;
        word0 = buffers447((value4 + value5), (value4 + arg2), value3);
        value4 = arg1 + 344u;
        word0 = buffers447((value4 + value5), (arg2 + value4), value3);
        arg2 = load<U16>(arg1, 448);
        word1 = arg2;
        value2 = 1u << (value2 & 31);
        value3 = 0u - value2;
        word2 = value3 & (arg2 >> 1);
        arg2 = arg2 & value2;
        store<U16>(arg1, 448, (word1 - (word2 + arg2)));
        value2 = load<U16>(arg1, 450);
        store<U16>(arg1, 450, (value2 - (((value2 >> 1) & value3) + arg2)));
        value2 = U32(load<U8>(arg1, 454));
    done7:;
        if (value2 != 2u) goto done3;
    }
    store<U32>(arg1, 448, 196611u);
done3:;
    return;
done2:;
    store<U8>(arg1, 454, 1u);
}

// 原函式 1391
U32 recordwriters1391(F32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 magnitude;
    F32 value10 = 0, value11 = 0, value12 = 0, real0, real1, real2;
    F32 real3;
    U32 frame = 0, value14 = 0, word0;
    F64 value15 = 0, value16 = 0, value17 = 0;
    U64 value18 = 0;
    frame = clientmem::pushframe(32);
    value7 = load<F32>(arg3, 0);
    real1 = load<F32>(arg2, 0);
    value5 = load<F32>(arg2, 8);
    value18 = load<U64>(arg2, 0);
    value8 = __builtin_bit_cast(F32, U32(value18));
    value6 = value5 - value8;
    value9 = load<F32>(arg2, 16);
    value6 = value7 - (real1 + (((value6 + value6) + (((value9 - (value5 + value5)) + value8) * 0.5f)) * 0.5f));
    real0 = value6 * value6;
    value6 = load<F32>(arg3, 4);
    real2 = load<F32>(arg2, 4);
    value4 = load<F32>(arg2, 12);
    value10 = __builtin_bit_cast(F32, (U32((value18 >> (32ull & 63)))));
    value12 = value4 - value10;
    real3 = value12 + value12;
    value12 = load<F32>(arg2, 20);
    value11 = value6 - (real2 + ((real3 + (((value12 - (value4 + value4)) + value10) * 0.5f)) * 0.5f));
    if ((real0 + (value11 * value11)) <= (arg1 * arg1)) {
        value6 = load<F32>(arg4, 8);
        arg1 = value6 - load<F32>(arg4, 0);
        value4 = load<F32>(arg4, 12);
        value7 = value4 - load<F32>(arg4, 4);
        value5 = (arg1 * arg1) + (value7 * value7);
        real0 = value5;
        value6 = value6 - load<F32>(arg4, 16);
        value4 = value4 - load<F32>(arg4, 20);
        value9 = (value6 * value6) + (value4 * value4);
        real1 = value9;
        if (!U32(real0 > real1)) {
            value8 = value7;
            value10 = arg1;
            value7 = value4;
            arg1 = value6;
            value5 = value9;
            goto done4;
        }
        value8 = value4;
        value10 = value6;
    done4:;
        value14 = 2u;
        value15 = F64(value10);
        value16 = F64(value8);
        value17 = F64(value5) / (__builtin_sqrt(((value15 * value15) + (value16 * value16))));
        value5 = F32((value17 * value15));
        value6 = F32((value17 * value16));
        value4 = (value5 - value5) * value6;
        real0 = value4;
        if (real0 != value4) goto done2;
        if (U32(value5 == 0.0f) & U32(value6 == 0.0f)) goto done2;
        value14 = U32(U32(!U32(((value5 * arg1) + (value7 * value6)) > 0.0f)) << 1);
        goto done2;
    }
    value11 = U32(value5 < value8) ? value5 : value8;
    real2 = value11;
    if ((value7 + arg1) < (U32(value9 < value11) ? value9 : real2)) goto done2;
    value11 = U32(value5 > value8) ? value5 : value8;
    real2 = value11;
    if ((value7 - arg1) > (U32(value9 > value11) ? value9 : real2)) goto done2;
    value11 = U32(value4 < value10) ? value4 : value10;
    real2 = value11;
    if ((value6 + arg1) < (U32(value11 > value12) ? value12 : real2)) goto done2;
    value11 = U32(value4 > value10) ? value4 : value10;
    real2 = value11;
    if ((value6 - arg1) > (U32(value11 < value12) ? value12 : real2)) goto done2;
    value11 = load<F32>(arg3, 8) - value7;
    real1 = value9 - value7;
    value9 = load<F32>(arg3, 12) - value6;
    value8 = (value11 * (value10 - value6)) - ((value8 - value7) * value9);
    value5 = (value11 * (value4 - value6)) - ((value5 - value7) * value9);
    real0 = ((value11 * (value12 - value6)) - (real1 * value9)) + (value8 - (value5 + value5));
    value5 = value5 - value8;
    real1 = value5;
    if ((recordwriters589(real0, (real1 + value5), value8, (frame + 16u))) != 1u) goto done2;
    value8 = load<F32>(arg2, 20);
    value5 = load<F32>(arg2, 12);
    value10 = load<F32>(arg2, 4);
    real1 = load<F32>(arg2, 0);
    value4 = load<F32>(arg2, 8);
    value18 = load<U64>(arg2, 0);
    value9 = __builtin_bit_cast(F32, U32(value18));
    value12 = value4 - value9;
    real3 = (load<F32>(arg2, 16) - (value4 + value4)) + value9;
    value4 = load<F32>(frame, 16);
    store<F32>(frame, 8, (real1 + (((value12 + value12) + (real3 * value4)) * value4)));
    real1 = value10;
    value10 = __builtin_bit_cast(F32, (U32((value18 >> (32ull & 63)))));
    value9 = value5 - value10;
    store<F32>(frame, 12, (real1 + (((value9 + value9) + (((value8 - (value5 + value5)) + value10) * value4)) * value4)));
    value7 = value7 - load<F32>(frame, 8);
    real0 = value7 * value7;
    value7 = value6 - load<F32>(frame, 12);
    real0 = real0 + (value7 * value7);
    magnitude = __builtin_fabsf((value4 + -0.5f));
    arg1 = (1.0f - (magnitude + magnitude)) * arg1;
    if (!U32(real0 <= (arg1 * arg1))) goto done2;
    value6 = load<F32>(arg4, 8);
    value7 = value6 - load<F32>(arg4, 0);
    store<F32>(frame, 24, value7);
    value4 = load<F32>(arg4, 12);
    arg1 = value4 - load<F32>(arg4, 4);
    store<F32>(frame, 28, arg1);
    value5 = (value7 * value7) + (arg1 * arg1);
    real0 = value5;
    value6 = value6 - load<F32>(arg4, 16);
    value4 = value4 - load<F32>(arg4, 20);
    value8 = (value6 * value6) + (value4 * value4);
    real1 = value8;
    if (!U32(real0 > real1)) {
        arg1 = value4;
        value7 = value6;
        value5 = value8;
        goto done6;
    }
    store<F32>(frame, 28, value4);
    store<F32>(frame, 24, value6);
done6:;
    arg2 = 0u;
    value6 = 0.0f;
    word0 = frame;
    real1 = 0.0f;
    value15 = F64(load<F32>(frame, 24));
    value16 = F64(load<F32>(frame, 28));
    value17 = F64(value5) / (__builtin_sqrt(((value15 * value15) + (value16 * value16))));
    value5 = F32((value17 * value15));
    value4 = F32((value17 * value16));
    value8 = (value5 - value5) * value4;
    real2 = value8;
    if (real2 != value8) goto done8;
    if (value5 == 0.0f) {
        real1 = 0.0f;
        if (value4 == 0.0f) goto done8;
    }
    arg2 = 1u;
    value6 = value5;
    real1 = value4;
done8:;
    store<F32>(word0, 28, real1);
    store<F32>(frame, 24, value6);
    if (!arg2) {
        value14 = 2u;
        goto done2;
    }
    real0 = load<F32>(frame, 24) * value7;
    value14 = U32(U32(!U32((real0 + (arg1 * load<F32>(frame, 28))) > 0.0f)) << 1);
done2:;
    clientmem::popframe(frame, 32);
    return value14;
}

// 原函式 1392
void recordwriters1392(U32 arg1, F32 arg2, F32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 frame = 0, value12 = 0, value13 = 0, value14 = 0, word0, word1;
    F32 value15 = 0, value16 = 0, real0, real1, real2;
    U64 value17 = 0;
    frame = clientmem::pushframe(32);
    if (!arg1) goto done3;
    arg2 = __builtin_wasm_max_f32(arg2, 0.0f);
    real0 = arg2;
    value15 = load<F32>(arg1, 40);
    value16 = U32(arg3 > value15) ? value15 : arg3;
    if (!U32(real0 <= value16)) goto done3;
    value8 = load<U32>(arg1, 20);
    word0 = value8;
    if (!word0) goto done3;
    value7 = load<U32>(arg1, 12);
    if (S32(value8) <= 0) {
        value6 = 4294967295u;
        goto done4;
    }
    value6 = value8 - 1u;
    word0 = value6;
    if (!word0) {
        value6 = 0u;
        goto done6;
    }
    do {
        value9 = (value5 + value6) >> 1;
        value10 = (load<F32>((value7 + (value9 * 12u)), 0u)) < arg2;
        value5 = value10 ? (value9 + 1u) : value5;
        word0 = value5;
        value6 = value10 ? value6 : value9;
        word1 = value6;
    } while (word0 < word1);
done6:;
    arg3 = load<F32>((value7 + (value6 * 12u)), 0u);
    real1 = arg3;
    if (arg2 > real1) {
        value6 = 4294967294u - value6;
        goto done4;
    }
    if (!U32(arg2 < arg3)) goto done4;
    value6 = value6 ^ 4294967295u;
done4:;
    value9 = U32(S32(value6) >> (31 & 31)) ^ value6;
    value6 = value7 + (value9 * 12u);
    arg3 = 0.0f;
    if (S32(value9) <= 0) {
        value15 = 0.0f;
        goto done10;
    }
    value5 = value6 - 12u;
    value15 = load<F32>(value5, 0);
    word0 = load<U32>(value5, 4);
    if (word0 != (load<U32>((value7 + (value9 * 12u)), 4u))) goto done10;
    real0 = F32(S32((load<U32>(value5, 8) & 1073741823u)));
    arg3 = real0 * 9.313226e-10f;
done10:;
    value12 = value7 + (value9 * 12u);
    value13 = load<U32>(value12, 8);
    real1 = (arg2 - value15) * (((F32(S32((value13 & 1073741823u)))) * 9.313226e-10f) - arg3);
    arg2 = arg3 + (real1 / (load<F32>(value6, 0) - value15));
    arg3 = arg2 - arg2;
    real0 = arg3;
    if (real0 != arg3) goto done3;
    if (S32(value8) <= 0) {
        value5 = 4294967295u;
        goto done12;
    }
    value10 = 0u;
    value5 = value8 - 1u;
    word0 = value5;
    if (!word0) {
        value5 = 0u;
        goto done14;
    }
    do {
        value8 = (value5 + value10) >> 1;
        value14 = (load<F32>((value7 + (value8 * 12u)), 0u)) < value16;
        value10 = value14 ? (value8 + 1u) : value10;
        word0 = value10;
        value5 = value14 ? value5 : value8;
        word1 = value5;
    } while (word0 < word1);
done14:;
    arg3 = load<F32>((value7 + (value5 * 12u)), 0u);
    real1 = arg3;
    if (value16 > real1) {
        value5 = 4294967294u - value5;
        goto done12;
    }
    if (!U32(arg3 > value16)) goto done12;
    value5 = value5 ^ 4294967295u;
done12:;
    value8 = U32(S32(value5) >> (31 & 31)) ^ value5;
    value5 = value7 + (value8 * 12u);
    arg3 = 0.0f;
    if (S32(value8) <= 0) {
        value15 = 0.0f;
        goto done18;
    }
    value10 = value5 - 12u;
    value15 = load<F32>(value10, 0);
    word0 = load<U32>(value10, 4);
    if (word0 != load<U32>(value5, 4)) goto done18;
    real0 = F32(S32((load<U32>(value10, 8) & 1073741823u)));
    arg3 = real0 * 9.313226e-10f;
done18:;
    real2 = F32(S32((load<U32>(value5, 8) & 1073741823u)));
    real1 = (value16 - value15) * ((real2 * 9.313226e-10f) - arg3);
    arg3 = arg3 + (real1 / (load<F32>(value5, 0) - value15));
    value15 = arg3 - arg3;
    real0 = value15;
    if (real0 != value15) goto done3;
    if (!arg5) goto done20;
    arg5 = load<U32>((value7 + (value9 * 12u)), 4u);
    if (S32(arg5) < 0) goto done2;
    if (S32(load<U32>(arg1, 36)) <= S32(arg5)) goto done2;
    recordwriters1919((load<U32>(arg1, 28) + (arg5 << 3)), (value13 >> 30), arg2, (frame + 8u), 0u);
    value17 = load<U64>(frame, 8);
    store<U64>(frame, 16, value17);
    arg5 = arg4 + 300u;
    value5 = load<U32>(arg4, 304);
    word0 = value5;
    if (!word0) goto done21;
    word0 = (value5 + load<U32>(arg5, 0)) - 1u;
    if (load<U8>(word0, 0)) goto done21;
    arg5 = load<U32>(arg4, 260);
    if (!arg5) goto done2;
    store<U64>(((load<U32>(arg4, 256) + (arg5 << 3)) - 8u), 0u, value17);
    goto done20;
done21:;
    store<U32>(arg4, 400, load<U32>(arg4, 260));
    browserhooks395((arg4 + 256u), (frame + 16u));
    store<U8>(frame, 31, 0u);
    browserhooks380(arg5, (frame + 31u));
    if (((U32(load<U8>(arg4, 404)) - 1u) & 255u) <= 1u) {
        store<U8>(arg4, 404, 0u);
    }
    store<U32>(arg4, 392, 4u);
done20:;
    arg5 = load<U32>((value7 + (value9 * 12u)), 4u);
    word0 = arg5;
    value7 = value7 + (value8 * 12u);
    if (word0 != load<U32>(value7, 4)) {
        do {
            arg5 = load<U32>(value6, 4);
            if (S32(arg5) < 0) goto done2;
            if (S32(load<U32>(arg1, 36)) <= S32(arg5)) goto done2;
            word0 = load<U32>(arg1, 28) + (arg5 << 3);
            recordwriters1405(word0, (load<U32>(value6, 8) >> 30), arg2, 1.0f, arg4);
            value9 = load<U32>(value6, 4);
            do {
                arg5 = value6;
                value6 = arg5 + 12u;
                value5 = load<U32>(arg5, 16);
                word0 = value5;
            } while (word0 == value9);
            arg2 = 0.0f;
        } while (value5 < load<U32>(value7, 4));
        if (S32(value5) < 0) goto done2;
        if (S32(load<U32>(arg1, 36)) <= S32(value5)) goto done2;
        word0 = load<U32>(arg1, 28) + (value5 << 3);
        recordwriters1405(word0, (load<U32>(arg5, 20) >> 30), 0.0f, arg3, arg4);
        goto done3;
    }
    if (S32(arg5) < 0) goto done2;
    if (S32(load<U32>(arg1, 36)) <= S32(arg5)) goto done2;
    word0 = load<U32>(arg1, 28) + (arg5 << 3);
    recordwriters1405(word0, (load<U32>(value12, 8) >> 30), arg2, arg3, arg4);
done3:;
    clientmem::popframe(frame, 32);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1394
void recordwriters1394(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0;
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0;
    U64 value15 = 0, value16 = 0, value17 = 0, wide1;
    value3 = stackptr + 4294967232u;
    stackptr = value3;
    if (S32(arg3) > 0) {
        value7 = load<F32>(arg2, 20);
        value9 = load<F32>(arg2, 12);
        value4 = load<U32>(arg2, 28);
        value8 = load<F32>(arg2, 16);
        value10 = load<F32>(arg2, 8);
        value5 = load<U32>(arg2, 24);
        value6 = load<U32>(arg2, 0);
        arg2 = load<U32>(arg2, 4);
        store<U64>(value3, 0, (U64(value6) | (U64(arg2) << (32ull & 63))));
        store<U64>(value3, 48, (U64(value5) | (U64(value4) << (32ull & 63))));
        value11 = __builtin_bit_cast(F32, value6);
        value11 = ((value10 - value11) * 0.5f) + value11;
        wide1 = U64(U32(__builtin_bit_cast(U32, value11)));
        value12 = __builtin_bit_cast(F32, arg2);
        value12 = ((value9 - value12) * 0.5f) + value12;
        store<U64>(value3, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value12))) << (32ull & 63))));
        value13 = value8 + ((__builtin_bit_cast(F32, value5) - value8) * 0.5f);
        wide1 = U64(U32(__builtin_bit_cast(U32, value13)));
        value14 = value7 + ((__builtin_bit_cast(F32, value4) - value7) * 0.5f);
        store<U64>(value3, 40, (wide1 | (U64(U32(__builtin_bit_cast(U32, value14))) << (32ull & 63))));
        value8 = value10 + ((value8 - value10) * 0.5f);
        value10 = value11 + ((value8 - value11) * 0.5f);
        wide1 = U64(U32(__builtin_bit_cast(U32, value10)));
        value7 = value9 + ((value7 - value9) * 0.5f);
        value9 = value12 + ((value7 - value12) * 0.5f);
        store<U64>(value3, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value9))) << (32ull & 63))));
        value8 = value8 + ((value13 - value8) * 0.5f);
        wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
        value7 = value7 + ((value14 - value7) * 0.5f);
        store<U64>(value3, 32, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
        wide1 = U64(U32(__builtin_bit_cast(U32, (value10 + ((value8 - value10) * 0.5f)))));
        wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value9 + ((value7 - value9) * 0.5f)))))) << (32ull & 63));
        store<U64>(value3, 24, wide1);
        arg2 = arg3 - 1u;
        recordwriters1394(arg1, value3, arg2);
        recordwriters1394(arg1, (value3 + 24u), arg2);
        goto done2;
    }
    value15 = load<U64>(arg2, 8);
    value16 = load<U64>(arg2, 16);
    value17 = load<U64>(arg2, 24);
    recordwriters387(arg1);
    arg2 = browserhooks421((arg1 + 256u), 3u);
    store<U64>(arg2, 16, value17);
    store<U64>(arg2, 8, value16);
    store<U64>(arg2, 0, value15);
    store<U8>(value3, 0, 4u);
    browserhooks380((arg1 + 300u), value3);
    store<U32>(arg1, 396, (load<U32>(arg1, 396) | 8u));
done2:;
    clientmem::popframe(value3, 64);
}

// 原函式 1395
void recordwriters1395(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, word0;
    U64 value5 = 0;
    F32 real0;
    frame = clientmem::pushframe(16);
    if (arg1 & 255u) {
        value5 = load<U64>(arg3, 0);
        store<U64>(frame, 0, value5);
        arg1 = arg2 + 300u;
        arg3 = load<U32>(arg2, 304);
        if (!arg3) goto done5;
        word0 = (arg3 + load<U32>(arg1, 0)) - 1u;
        if (load<U8>(word0, 0)) goto done5;
        arg1 = load<U32>(arg2, 260);
        if (!arg1) goto done2;
        store<U64>(((load<U32>(arg2, 256) + (arg1 << 3)) - 8u), 0u, value5);
        goto done3;
    done5:;
        store<U32>(arg2, 400, load<U32>(arg2, 260));
        browserhooks395((arg2 + 256u), frame);
        store<U8>(frame, 15, 0u);
        browserhooks380(arg1, (frame + 15u));
        if (((U32(load<U8>(arg2, 404)) - 1u) & 255u) <= 1u) {
            store<U8>(arg2, 404, 0u);
        }
        store<U32>(arg2, 392, 4u);
        goto done3;
    }
    arg1 = load<U32>(arg2, 260);
    if (!arg1) goto done2;
    value4 = arg2 + 256u;
    arg1 = (load<U32>(value4, 0) + (arg1 << 3)) - 8u;
    real0 = load<F32>(arg1, 0);
    real0 = real0 - load<F32>(arg3, 0);
    if (__builtin_fabsf(real0) <= 0.000244140625f) {
        real0 = load<F32>(arg1, 4);
        real0 = real0 - load<F32>(arg3, 4);
        if (__builtin_fabsf(real0) <= 0.000244140625f) goto done3;
    }
    store<U64>(frame, 0, load<U64>(arg3, 0));
    recordwriters387(arg2);
    browserhooks395(value4, frame);
    store<U8>(frame, 15, 1u);
    browserhooks380((arg2 + 300u), (frame + 15u));
    store<U32>(arg2, 396, (load<U32>(arg2, 396) | 1u));
done3:;
    clientmem::popframe(frame, 16);
    return;
done2:;
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1396
void recordwriters1396() {
    U32 frame = 0;
    frame = clientmem::pushframe(16);
    store<U32>(frame, 8, 401968u);
    store<U32>(frame, 4, 220u);
    store<U32>(frame, 0, 380693u);
    recordwriters634(428047u, frame);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1397
U32 recordwriters1397(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real0;
    F32 real1, real2;
    U32 value9 = 0, frame = 0, value11 = 0;
    frame = clientmem::pushframe(16);
    value7 = load<F32>(arg1, 20);
    real0 = value7;
    value4 = load<F32>(arg1, 4);
    real1 = value4;
    value11 = value4 > value7;
    if ((value11 ? real0 : real1) > arg3) goto done2;
    value8 = value11 ? value4 : value7;
    real0 = value8;
    if (real0 < arg3) goto done2;
    value6 = load<F32>(arg1, 0);
    if (value4 == value7) {
        value5 = load<F32>(arg1, 16);
        real1 = value5;
        if (!U32(((value6 - arg2) * (real1 - arg2)) <= 0.0f)) goto done3;
        if (arg2 != value5) goto done4;
        goto done3;
    }
    if (arg2 != value6) goto done3;
    if (arg3 != value4) goto done3;
done4:;
    store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    goto done2;
done3:;
    if (arg3 == value8) goto done2;
    value9 = value11 ? 4294967295u : 1u;
    real2 = load<F32>(arg1, 12);
    value8 = load<F32>(arg1, 24);
    value5 = ((real2 * value8) - (value8 * arg3)) + arg3;
    real0 = value7 + (value4 - (value5 + value5));
    value5 = value5 - value4;
    real1 = value5;
    if (!(recordwriters589(real0, (real1 + value5), (value4 - arg3), (frame + 8u)))) {
        real0 = load<F32>((arg1 + ((1u - value9) << 3)), 0u);
        goto done7;
    }
    real1 = load<F32>(arg1, 16);
    value5 = value8 * load<F32>(arg1, 8);
    value4 = load<F32>(frame, 8);
    real0 = (value6 + (real1 - (value5 + value5))) * value4;
    value5 = value5 - value6;
    real0 = ((real0 + (value5 + value5)) * value4) + value6;
    value6 = value8 + -1.0f;
    value6 = value6 + value6;
    real0 = real0 / (((value6 - (value6 * value4)) * value4) + 1.0f);
done7:;
    value4 = real0;
    if (!U32((__builtin_fabsf((real0 - arg2))) <= 0.000244140625f)) goto done6;
    if (U32(arg2 == load<F32>(arg1, 16)) & U32(arg3 == value7)) goto done6;
    store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    value9 = 0u;
    goto done2;
done6:;
    value9 = U32(U32(arg2 > value4) ? value9 : 0u);
done2:;
    clientmem::popframe(frame, 16);
    return value9;
}

// 原函式 1398
U32 recordwriters1398(U32 arg1, F32 arg2, F32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, real0;
    F32 real1;
    U32 value9 = 0, frame = 0, value11 = 0;
    frame = clientmem::pushframe(16);
    value6 = load<F32>(arg1, 20);
    real0 = value6;
    value4 = load<F32>(arg1, 4);
    real1 = value4;
    value11 = value4 > value6;
    if ((value11 ? real0 : real1) > arg3) goto done2;
    value5 = value11 ? value4 : value6;
    real0 = value5;
    if (real0 < arg3) goto done2;
    value7 = load<F32>(arg1, 0);
    if (value4 == value6) {
        value8 = load<F32>(arg1, 16);
        real1 = value8;
        if (!U32(((value7 - arg2) * (real1 - arg2)) <= 0.0f)) goto done3;
        if (arg2 != value8) goto done4;
        goto done3;
    }
    if (arg2 != value7) goto done3;
    if (arg3 != value4) goto done3;
done4:;
    store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    goto done2;
done3:;
    if (arg3 == value5) goto done2;
    value9 = value11 ? 4294967295u : 1u;
    value5 = load<F32>(arg1, 12);
    real0 = value6 + (value4 - (value5 + value5));
    value5 = value5 - value4;
    real1 = value5;
    if (!(recordwriters589(real0, (real1 + value5), (value4 - arg3), (frame + 8u)))) {
        real0 = load<F32>((arg1 + ((1u - value9) << 3)), 0u);
        goto done7;
    }
    real1 = load<F32>(arg1, 16);
    value4 = load<F32>(arg1, 8);
    value5 = load<F32>(frame, 8);
    real0 = (value7 + (real1 - (value4 + value4))) * value5;
    value4 = value4 - value7;
    real0 = ((real0 + (value4 + value4)) * value5) + value7;
done7:;
    value4 = real0;
    if (!U32((__builtin_fabsf((real0 - arg2))) <= 0.000244140625f)) goto done6;
    if (U32(arg2 == load<F32>(arg1, 16)) & U32(arg3 == value6)) goto done6;
    store<U32>(arg4, 0, (load<U32>(arg4, 0) + 1u));
    value9 = 0u;
    goto done2;
done6:;
    value9 = U32(U32(arg2 > value4) ? value9 : 0u);
done2:;
    clientmem::popframe(frame, 16);
    return value9;
}

// 原函式 1399
U32 recordwriters1399(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 real1;
    U32 value15 = 0, value16 = 0, word0, word1;
    U64 value17 = 0, value18 = 0, wide1;
    value15 = stackptr + 4294967232u;
    stackptr = value15;
    if (!arg3) {
        store<U64>(arg2, 0, load<U64>(arg1, 8));
        store<U64>(arg2, 8, load<U64>(arg1, 16));
        word0 = arg2 + 16u;
        goto done2;
    }
    value7 = load<F32>(arg1, 0);
    value11 = load<F32>(arg1, 4);
    value18 = load<U64>(arg1, 0);
    value4 = load<F32>(arg1, 24);
    value3 = 1.0f / (value4 + 1.0f);
    value8 = value4 * value3;
    value6 = load<F32>(arg1, 12);
    value9 = value8 * value6;
    value5 = load<F32>(arg1, 20);
    value12 = value3 * value5;
    value10 = value9 + value12;
    wide1 = U64(U32(__builtin_bit_cast(U32, value10))) << (32ull & 63);
    value8 = load<F32>(arg1, 8) * value8;
    value13 = value3 * load<F32>(arg1, 16);
    store<U64>(value15, 36, (wide1 | (U64(U32(__builtin_bit_cast(U32, (value8 + value13)))))));
    store<U64>(value15, 0, value18);
    value14 = value7 * value3;
    wide1 = U64(U32(__builtin_bit_cast(U32, (value14 + value8))));
    value3 = value11 * value3;
    value7 = value3 + value9;
    store<U64>(value15, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, (((value14 * 0.5f) + value8) + (value13 * 0.5f)))));
    value3 = ((value3 * 0.5f) + value9) + (value12 * 0.5f);
    value17 = wide1 | (U64(U32(__builtin_bit_cast(U32, value3))) << (32ull & 63));
    store<U64>(value15, 28, value17);
    store<U64>(value15, 16, value17);
    value17 = load<U64>(arg1, 16);
    value4 = __builtin_sqrtf(((value4 * 0.5f) + 0.5f));
    store<F32>(value15, 52, value4);
    store<U64>(value15, 44, value17);
    store<F32>(value15, 24, value4);
    arg1 = value15 + 28u;
    value16 = U32((value18 >> (32ull & 63)));
    value4 = __builtin_bit_cast(F32, value16);
    real1 = value4;
    if (!U32(((value5 - value6) * (real1 - value6)) <= 0.0f)) goto done4;
    if (!U32(((value4 - value3) * (value5 - value3)) <= 0.0f)) {
        value6 = value3 - value4;
        value3 = value3 - value5;
        value3 = U32((U32(value6 < 0.0f) ? (-value6) : value6) < (U32(value3 < 0.0f) ? (-value3) : value3)) ? value4 : value5;
        store<F32>(value15, 20, value3);
        store<F32>(value15, 32, value3);
    }
    if (!U32(((value4 - value7) * (value3 - value7)) <= 0.0f)) {
        store<U32>(value15, 12, value16);
    }
    if (((value3 - value10) * (value5 - value10)) <= 0.0f) goto done4;
    store<F32>(value15, 40, value5);
done4:;
    word0 = arg1;
    arg1 = arg3 - 1u;
    word1 = recordwriters1399(value15, arg2, arg1);
    word0 = recordwriters1399(word0, word1, arg1);
done2:;
    arg1 = word0;
    clientmem::popframe(value15, 64);
    return arg1;
}

// 原函式 1400
U32 recordwriters1400(U32 arg1, F32 arg2, U32 arg3) {
    U32 frame = 0;
    F64 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F64 value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0;
    frame = clientmem::pushframe(80);
    value13 = load<F32>(arg1, 0);
    value7 = F64(value13);
    store<F64>(frame, 16, value7);
    value14 = load<F32>(arg1, 4);
    value8 = F64(value14);
    store<F64>(frame, 24, value8);
    value5 = F64(load<F32>(arg1, 8));
    store<F64>(frame, 32, value5);
    value6 = F64(load<F32>(arg1, 12));
    store<F64>(frame, 40, value6);
    value9 = F64(load<F32>(arg1, 16));
    store<F64>(frame, 48, value9);
    value10 = F64(load<F32>(arg1, 20));
    store<F64>(frame, 56, value10);
    value15 = load<F32>(arg1, 24);
    value11 = F64(value15);
    store<F64>(frame, 64, value11);
    value16 = load<F32>(arg1, 28);
    value12 = F64(value16);
    store<F64>(frame, 72, value12);
    store<U64>(frame, 8, 0ull);
    arg1 = mathusers1910((frame + 16u), 1u, F64(arg2), (frame + 8u));
    if (arg1) {
        value4 = load<F64>(frame, 8);
        store<F32>(arg3, 48, value15);
        store<F32>(arg3, 4, value14);
        store<F32>(arg3, 0, value13);
        store<F32>(arg3, 52, value16);
        value12 = (value4 * (value12 - value10)) + value10;
        store<F32>(arg3, 44, F32(value12));
        value11 = (value4 * (value11 - value9)) + value9;
        store<F32>(arg3, 40, F32(value11));
        value8 = (value4 * (value6 - value8)) + value8;
        store<F32>(arg3, 12, F32(value8));
        value7 = (value4 * (value5 - value7)) + value7;
        store<F32>(arg3, 8, F32(value7));
        value6 = (value4 * (value10 - value6)) + value6;
        value10 = (value4 * (value12 - value6)) + value6;
        store<F32>(arg3, 36, F32(value10));
        value5 = (value4 * (value9 - value5)) + value5;
        value9 = (value4 * (value11 - value5)) + value5;
        store<F32>(arg3, 32, F32(value9));
        value6 = (value4 * (value6 - value8)) + value8;
        store<F32>(arg3, 20, F32(value6));
        value5 = (value4 * (value5 - value7)) + value7;
        store<F32>(arg3, 16, F32(value5));
        store<F32>(arg3, 28, (F32(((value4 * (value10 - value6)) + value6))));
        store<F32>(arg3, 24, (F32(((value4 * (value9 - value5)) + value5))));
    }
    clientmem::popframe(frame, 80);
    return arg1;
}

// 原函式 1401
void recordwriters1401(U32 arg1, F32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, real1, real3, real4;
    F32 real0;
    U64 wide1, wide2;
    if (arg3) {
        value4 = load<F32>(arg1, 0);
        value5 = load<F32>(arg1, 8);
        value6 = load<F32>(arg1, 16);
        real3 = (((value4 + (value6 - (value5 + value5))) * 3.0f) + (((load<F32>(arg1, 24) + ((value5 - value6) * 3.0f)) - value4) * arg2)) * arg2;
        wide1 = U64(U32(__builtin_bit_cast(U32, (value4 + ((((value5 - value4) * 3.0f) + real3) * arg2)))));
        value4 = load<F32>(arg1, 4);
        value5 = load<F32>(arg1, 12);
        value6 = load<F32>(arg1, 20);
        real4 = (((value4 + (value6 - (value5 + value5))) * 3.0f) + (((load<F32>(arg1, 28) + ((value5 - value6) * 3.0f)) - value4) * arg2)) * arg2;
        wide2 = (U64(U32(__builtin_bit_cast(U32, (value4 + ((((value5 - value4) * 3.0f) + real4) * arg2)))))) << (32ull & 63);
        store<U64>(arg3, 0, (wide1 | wide2));
    }
    if (!arg4) goto done4;
    if (arg2 != 0.0f) goto done8;
    value6 = load<F32>(arg1, 0);
    if (value6 != load<F32>(arg1, 8)) goto done8;
    value7 = load<F32>(arg1, 4);
    if (value7 != load<F32>(arg1, 12)) goto done8;
    value4 = load<F32>(arg1, 20);
    value5 = load<F32>(arg1, 16);
    goto done7;
done8:;
    if (arg2 != 1.0f) {
        value6 = load<F32>(arg1, 28);
        value4 = load<F32>(arg1, 20);
        value8 = load<F32>(arg1, 24);
        value5 = load<F32>(arg1, 16);
        goto done3;
    }
    value6 = load<F32>(arg1, 28);
    value4 = load<F32>(arg1, 20);
    value5 = load<F32>(arg1, 16);
    real0 = value5;
    value8 = load<F32>(arg1, 24);
    if (real0 != value8) goto done3;
    if (value4 != value6) goto done3;
    if (!(arg2 != 0.0f)) {
        value7 = load<F32>(arg1, 4);
        value6 = load<F32>(arg1, 0);
    done7:;
        value4 = value4 - value7;
        real0 = value5 - value6;
        goto done5;
    }
    value4 = value6 - load<F32>(arg1, 12);
    real0 = value8 - load<F32>(arg1, 8);
done5:;
    arg2 = real0;
    store<F32>(arg4, 4, value4);
    store<F32>(arg4, 0, arg2);
    if (arg2 != 0.0f) goto done4;
    if (value4 != 0.0f) goto done4;
    arg2 = load<F32>(arg1, 28);
    value4 = load<F32>(arg1, 4);
    real1 = load<F32>(arg1, 24);
    store<F32>(arg4, 0, (real1 - load<F32>(arg1, 0)));
    store<F32>(arg4, 4, (arg2 - value4));
done4:;
    return;
done3:;
    value7 = load<F32>(arg1, 12);
    value9 = load<F32>(arg1, 4);
    value10 = load<F32>(arg1, 8);
    value11 = load<F32>(arg1, 0);
    value12 = value11 + (value5 - (value10 + value10));
    store<F32>(arg4, 0, ((value10 - value11) + (((value12 + value12) + (((value8 + ((value10 - value5) * 3.0f)) - value11) * arg2)) * arg2)));
    value5 = value9 + (value4 - (value7 + value7));
    store<F32>(arg4, 4, ((value7 - value9) + (((value5 + value5) + (((value6 + ((value7 - value4) * 3.0f)) - value9) * arg2)) * arg2)));
}

// 原函式 1402
F32 recordwriters1402(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, real0;
    F32 magnitude;
    F32 real1, real2;
    U32 value18 = 0, word0, word2;
    F64 value19 = 0, decimal0;
    U64 wide1;
    value18 = stackptr + 4294967232u;
    stackptr = value18;
    if (!U32(U32(S32(arg7) <= 7) & U32((arg5 - arg4) > 1023u))) {
        value9 = load<F32>(arg2, 28);
        value7 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 24);
        value8 = load<F32>(arg2, 0);
        goto done3;
    }
    value11 = load<F32>(arg1, 20);
    real0 = value11;
    value9 = load<F32>(arg2, 28);
    value7 = load<F32>(arg2, 4);
    value12 = value9 - value7;
    value15 = load<F32>(arg2, 12);
    value13 = __builtin_fabsf((((value12 * 0.3333333432674408f) + value7) - value15));
    real1 = value13;
    value10 = load<F32>(arg2, 24);
    value8 = load<F32>(arg2, 0);
    value14 = value10 - value8;
    value16 = load<F32>(arg2, 8);
    magnitude = __builtin_fabsf((((value14 * 0.3333333432674408f) + value8) - value16));
    real2 = magnitude;
    if (real0 < (U32(value13 > magnitude) ? real1 : real2)) {
        value11 = load<F32>(arg2, 20);
        value12 = load<F32>(arg2, 16);
        goto done5;
    }
    real0 = value11;
    value11 = load<F32>(arg2, 20);
    value13 = __builtin_fabsf((((value12 * 0.6666666865348816f) + value7) - value11));
    real1 = value13;
    value12 = load<F32>(arg2, 16);
    value14 = __builtin_fabsf((((value14 * 0.6666666865348816f) + value8) - value12));
    real2 = value14;
    if (!U32(real0 < (U32(value13 > value14) ? real1 : real2))) goto done3;
done5:;
    wide1 = U64(U32(__builtin_bit_cast(U32, value10)));
    store<U64>(value18, 48, (wide1 | (U64(U32(__builtin_bit_cast(U32, value9))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
    store<U64>(value18, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    value8 = ((value16 - value8) * 0.5f) + value8;
    wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
    value7 = ((value15 - value7) * 0.5f) + value7;
    store<U64>(value18, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    value13 = value12 + ((value10 - value12) * 0.5f);
    wide1 = U64(U32(__builtin_bit_cast(U32, value13)));
    value14 = value11 + ((value9 - value11) * 0.5f);
    store<U64>(value18, 40, (wide1 | (U64(U32(__builtin_bit_cast(U32, value14))) << (32ull & 63))));
    value9 = value16 + ((value12 - value16) * 0.5f);
    value8 = value8 + ((value9 - value8) * 0.5f);
    wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
    value10 = value15 + ((value11 - value15) * 0.5f);
    value7 = value7 + ((value10 - value7) * 0.5f);
    store<U64>(value18, 16, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    value9 = value9 + ((value13 - value9) * 0.5f);
    wide1 = U64(U32(__builtin_bit_cast(U32, value9)));
    value10 = value10 + ((value14 - value10) * 0.5f);
    store<U64>(value18, 32, (wide1 | (U64(U32(__builtin_bit_cast(U32, value10))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, (value8 + ((value9 - value8) * 0.5f)))));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value7 + ((value10 - value7) * 0.5f)))))) << (32ull & 63));
    store<U64>(value18, 24, wide1);
    word0 = arg1;
    word2 = arg1;
    arg1 = S32((arg4 + arg5)) >> (1 & 31);
    arg2 = arg7 + 1u;
    real2 = recordwriters1402(word2, value18, arg3, arg4, arg1, arg6, arg2);
    value7 = recordwriters1402(word0, (value18 + 24u), real2, arg1, arg5, arg6, arg2);
    goto done2;
done3:;
    value8 = value8 - value10;
    value7 = value7 - value9;
    value9 = (value8 * value8) + (value7 * value7);
    value10 = value9 - value9;
    real0 = value10;
    if (real0 == value10) {
        real0 = __builtin_sqrtf(value9);
        goto done7;
    }
    value19 = F64(value8);
    decimal0 = value19 * value19;
    value19 = F64(value7);
    real0 = F32((__builtin_sqrt((decimal0 + (value19 * value19)))));
done7:;
    value7 = real0 + arg3;
    real0 = value7;
    if (!U32(real0 > arg3)) goto done2;
    arg2 = load<U32>(arg1, 40);
    word0 = arg2;
    if (S32(word0) < S32(load<U32>(arg1, 36))) {
        ++arg2;
        store<U32>(arg1, 40, arg2);
        goto done9;
    }
    browserhooks506((arg1 + 28u), arg2, 1u, 0u);
    arg2 = load<U32>(arg1, 40);
done9:;
    arg1 = (load<U32>(arg1, 32) + (arg2 * 12u)) - 12u;
    store<U32>(arg1, 8, ((arg5 & 1073741823u) | 2147483648u));
    store<U32>(arg1, 4, arg6);
    store<F32>(arg1, 0, value7);
done2:;
    clientmem::popframe(value18, 64);
    return value7;
}

// 原函式 1403
F32 recordwriters1403(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7, U32 arg8, U32 arg9) {
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 magnitude;
    F32 magnitude2;
    F32 value15 = 0, real0, real1, real2, real3;
    U32 frame = 0, value17 = 0, word0, word1, word2, word3;
    F64 value18 = 0, decimal0;
    frame = clientmem::pushframe(16);
    value14 = load<F32>(arg2, 20);
    value13 = load<F32>(arg2, 12);
    value11 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 0);
    real1 = value9;
    real2 = load<F32>(arg2, 8);
    value12 = load<F32>(arg2, 24);
    value10 = real2 * value12;
    value15 = value10 - value9;
    real3 = value9 + (load<F32>(arg2, 16) - (value10 + value10));
    value17 = S32((arg4 + arg6)) >> (1 & 31);
    value9 = F32(S32(value17)) * 9.313226e-10f;
    real1 = real1 + (((value15 + value15) + (real3 * value9)) * value9);
    value10 = value12 + -1.0f;
    value10 = value10 + value10;
    value15 = ((value10 + ((0.0f - value10) * value9)) * value9) + 1.0f;
    value10 = real1 / value15;
    store<F32>(frame, 8, value10);
    value12 = value13 * value12;
    value13 = value12 - value11;
    value9 = (value11 + (((value13 + value13) + ((value11 + (value14 - (value12 + value12))) * value9)) * value9)) / value15;
    store<F32>(frame, 12, value9);
    value11 = (value10 - value10) * value9;
    if (value11 != value11) {
        value9 = arg3;
        goto done2;
    }
    if (!U32(U32(S32(arg9) <= 7) & U32((arg6 - arg4) > 1023u))) {
        value11 = load<F32>(arg7, 4);
        value12 = load<F32>(arg5, 4);
        value9 = load<F32>(arg7, 0);
        value10 = load<F32>(arg5, 0);
        goto done4;
    }
    real0 = load<F32>(arg1, 20);
    value12 = load<F32>(arg5, 4);
    value11 = load<F32>(arg7, 4);
    magnitude = __builtin_fabsf((value9 - ((value12 + value11) * 0.5f)));
    real1 = magnitude;
    real2 = value10;
    value10 = load<F32>(arg5, 0);
    value9 = load<F32>(arg7, 0);
    magnitude2 = __builtin_fabsf((real2 - ((value10 + value9) * 0.5f)));
    real2 = magnitude2;
    if (!U32(real0 < (U32(magnitude2 < magnitude) ? real1 : real2))) goto done4;
    word0 = arg1;
    word1 = arg2;
    word2 = arg1;
    word3 = arg2;
    arg2 = frame + 8u;
    arg1 = arg9 + 1u;
    real2 = recordwriters1403(word2, word3, arg3, arg4, arg5, value17, arg2, arg8, arg1);
    value9 = recordwriters1403(word0, word1, real2, value17, arg2, arg6, arg7, arg8, arg1);
    goto done2;
done4:;
    value9 = value10 - value9;
    value11 = value12 - value11;
    value10 = (value9 * value9) + (value11 * value11);
    value12 = value10 - value10;
    if (value12 == value12) {
        real0 = __builtin_sqrtf(value10);
        goto done6;
    }
    value18 = F64(value9);
    decimal0 = value18 * value18;
    value18 = F64(value11);
    real0 = F32((__builtin_sqrt((decimal0 + (value18 * value18)))));
done6:;
    value9 = real0 + arg3;
    if (!U32(value9 > arg3)) goto done2;
    arg2 = load<U32>(arg1, 40);
    word0 = arg2;
    if (S32(word0) < S32(load<U32>(arg1, 36))) {
        ++arg2;
        store<U32>(arg1, 40, arg2);
        goto done8;
    }
    browserhooks506((arg1 + 28u), arg2, 1u, 0u);
    arg2 = load<U32>(arg1, 40);
done8:;
    arg1 = (load<U32>(arg1, 32) + (arg2 * 12u)) - 12u;
    store<U32>(arg1, 8, (arg6 | 3221225472u));
    store<U32>(arg1, 4, arg8);
    store<F32>(arg1, 0, value9);
done2:;
    clientmem::popframe(frame, 16);
    return value9;
}

// 原函式 1404
F32 recordwriters1404(U32 arg1, U32 arg2, F32 arg3, U32 arg4, U32 arg5, U32 arg6, U32 arg7) {
    F32 value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0;
    F32 real0, real1, real2;
    F32 magnitude;
    F32 magnitude2;
    U32 frame = 0, word0, word2;
    F64 value16 = 0, decimal0;
    U64 wide1;
    frame = clientmem::pushframe(48);
    if (!U32(U32(S32(arg7) <= 7) & U32((arg5 - arg4) > 1023u))) {
        value9 = load<F32>(arg2, 20);
        value7 = load<F32>(arg2, 4);
        value10 = load<F32>(arg2, 16);
        value8 = load<F32>(arg2, 0);
        goto done3;
    }
    real0 = load<F32>(arg1, 20);
    value11 = load<F32>(arg2, 12);
    value7 = load<F32>(arg2, 4);
    value9 = load<F32>(arg2, 20);
    magnitude = __builtin_fabsf(((value11 * 0.5f) - (((value7 + value9) * 0.5f) * 0.5f)));
    real1 = magnitude;
    value12 = load<F32>(arg2, 8);
    value8 = load<F32>(arg2, 0);
    value10 = load<F32>(arg2, 16);
    magnitude2 = __builtin_fabsf(((value12 * 0.5f) - (((value8 + value10) * 0.5f) * 0.5f)));
    real2 = magnitude2;
    if (!U32(real0 < (U32(magnitude > magnitude2) ? real1 : real2))) goto done3;
    wide1 = U64(U32(__builtin_bit_cast(U32, value10)));
    store<U64>(frame, 32, (wide1 | (U64(U32(__builtin_bit_cast(U32, value9))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
    store<U64>(frame, 0, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    value10 = value12 + ((value10 - value12) * 0.5f);
    wide1 = U64(U32(__builtin_bit_cast(U32, value10)));
    value9 = value11 + ((value9 - value11) * 0.5f);
    store<U64>(frame, 24, (wide1 | (U64(U32(__builtin_bit_cast(U32, value9))) << (32ull & 63))));
    value8 = ((value12 - value8) * 0.5f) + value8;
    wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
    value7 = ((value11 - value7) * 0.5f) + value7;
    store<U64>(frame, 8, (wide1 | (U64(U32(__builtin_bit_cast(U32, value7))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, (value8 + ((value10 - value8) * 0.5f)))));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value7 + ((value9 - value7) * 0.5f)))))) << (32ull & 63));
    store<U64>(frame, 16, wide1);
    word0 = arg1;
    word2 = arg1;
    arg1 = S32((arg4 + arg5)) >> (1 & 31);
    arg2 = arg7 + 1u;
    real2 = recordwriters1404(word2, frame, arg3, arg4, arg1, arg6, arg2);
    value7 = recordwriters1404(word0, (frame + 16u), real2, arg1, arg5, arg6, arg2);
    goto done2;
done3:;
    value8 = value8 - value10;
    value7 = value7 - value9;
    value9 = (value8 * value8) + (value7 * value7);
    value10 = value9 - value9;
    real0 = value10;
    if (real0 == value10) {
        real0 = __builtin_sqrtf(value9);
        goto done5;
    }
    value16 = F64(value8);
    decimal0 = value16 * value16;
    value16 = F64(value7);
    real0 = F32((__builtin_sqrt((decimal0 + (value16 * value16)))));
done5:;
    value7 = real0 + arg3;
    real0 = value7;
    if (!U32(real0 > arg3)) goto done2;
    arg2 = load<U32>(arg1, 40);
    word0 = arg2;
    if (S32(word0) < S32(load<U32>(arg1, 36))) {
        ++arg2;
        store<U32>(arg1, 40, arg2);
        goto done7;
    }
    browserhooks506((arg1 + 28u), arg2, 1u, 0u);
    arg2 = load<U32>(arg1, 40);
done7:;
    arg1 = (load<U32>(arg1, 32) + (arg2 * 12u)) - 12u;
    store<U32>(arg1, 8, ((arg5 & 1073741823u) | 1073741824u));
    store<U32>(arg1, 4, arg6);
    store<F32>(arg1, 0, value7);
done2:;
    clientmem::popframe(frame, 48);
    return value7;
}

// 原函式 1405
void recordwriters1405(U32 arg1, U32 arg2, F32 arg3, F32 arg4, U32 arg5) {
    U32 frame = 0, value6 = 0, value7 = 0, word0, word1;
    F32 value8 = 0, value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0;
    F32 value14 = 0, value15 = 0, value16 = 0, value17 = 0, value18 = 0, value19 = 0;
    F32 rootvalue;
    F32 value20 = 0, real0, real1, real3, real4, real5;
    F32 real7;
    U64 value21 = 0, value22 = 0, value23 = 0, wide1, wide2;
    frame = clientmem::pushframe(144);
    if (arg3 == arg4) {
        if (!load<U32>(arg5, 304)) goto done2;
        arg1 = load<U32>(arg5, 260);
        if (arg1) {
            if (S32(arg1) > 0) goto done4;
            __builtin_trap();
        }
        browserhooks413();
        __builtin_trap();
    done4:;
        word1 = (load<U32>(arg5, 256) + (arg1 << 3)) - 8u;
        store<U64>(frame, 80, load<U64>(word1, 0));
        recordwriters387(arg5);
        browserhooks395((arg5 + 256u), (frame + 80u));
        store<U8>(frame, 16, 1u);
        browserhooks380((arg5 + 300u), (frame + 16u));
        store<U32>(arg5, 396, (load<U32>(arg5, 396) | 1u));
        goto done2;
    }
    switch (arg2) {
        case 0: goto done11;
        case 1: goto done10;
        case 2: goto done8;
        case 3: goto done9;
        default: goto done7;
    }
done11:;
    if (arg4 != 1.0f) goto done6;
    store<U64>(frame, 80, load<U64>(arg1, 8));
    recordwriters387(arg5);
    browserhooks395((arg5 + 256u), (frame + 80u));
    store<U8>(frame, 16, 1u);
    browserhooks380((arg5 + 300u), (frame + 16u));
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 1u));
    goto done2;
done10:;
    if (arg3 == 0.0f) {
        if (arg4 == 1.0f) {
            value21 = load<U64>(arg1, 8);
            value22 = load<U64>(arg1, 16);
            recordwriters387(arg5);
            arg1 = browserhooks421((arg5 + 256u), 2u);
            store<U64>(arg1, 8, value22);
            store<U64>(arg1, 0, value21);
            store<U8>(frame, 80, 2u);
            browserhooks380((arg5 + 300u), (frame + 80u));
            store<U32>(arg5, 396, (load<U32>(arg5, 396) | 2u));
            goto done2;
        }
        arg3 = load<F32>(arg1, 12);
        arg2 = load<U32>(arg1, 20);
        value8 = load<F32>(arg1, 8);
        value6 = load<U32>(arg1, 16);
        value7 = load<U32>(arg1, 0);
        arg1 = load<U32>(arg1, 4);
        store<U64>(frame, 80, (U64(value7) | (U64(arg1) << (32ull & 63))));
        store<U64>(frame, 112, (U64(value6) | (U64(arg2) << (32ull & 63))));
        value9 = __builtin_bit_cast(F32, value7);
        value9 = ((value8 - value9) * arg4) + value9;
        wide1 = U64(U32(__builtin_bit_cast(U32, value9)));
        value10 = __builtin_bit_cast(F32, arg1);
        value10 = ((arg3 - value10) * arg4) + value10;
        value21 = wide1 | (U64(U32(__builtin_bit_cast(U32, value10))) << (32ull & 63));
        store<U64>(frame, 88, value21);
        value8 = value8 + ((__builtin_bit_cast(F32, value6) - value8) * arg4);
        wide1 = U64(U32(__builtin_bit_cast(U32, value8)));
        arg3 = arg3 + ((__builtin_bit_cast(F32, arg2) - arg3) * arg4);
        store<U64>(frame, 104, (wide1 | (U64(U32(__builtin_bit_cast(U32, arg3))) << (32ull & 63))));
        wide1 = U64(U32(__builtin_bit_cast(U32, (value9 + ((value8 - value9) * arg4)))));
        value22 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value10 + ((arg3 - value10) * arg4)))))) << (32ull & 63));
        store<U64>(frame, 96, value22);
        recordwriters387(arg5);
        arg1 = browserhooks421((arg5 + 256u), 2u);
        store<U64>(arg1, 8, value22);
        store<U64>(arg1, 0, value21);
        store<U8>(frame, 16, 2u);
        browserhooks380((arg5 + 300u), (frame + 16u));
        store<U32>(arg5, 396, (load<U32>(arg5, 396) | 2u));
        goto done2;
    }
    value8 = load<F32>(arg1, 12);
    arg2 = load<U32>(arg1, 20);
    value9 = load<F32>(arg1, 8);
    value6 = load<U32>(arg1, 16);
    value7 = load<U32>(arg1, 0);
    arg1 = load<U32>(arg1, 4);
    store<U64>(frame, 80, (U64(value7) | (U64(arg1) << (32ull & 63))));
    value21 = U64(value6) | (U64(arg2) << (32ull & 63));
    store<U64>(frame, 112, value21);
    value10 = __builtin_bit_cast(F32, value7);
    value10 = ((value9 - value10) * arg3) + value10;
    wide1 = U64(U32(__builtin_bit_cast(U32, value10)));
    value12 = __builtin_bit_cast(F32, arg1);
    value12 = ((value8 - value12) * arg3) + value12;
    store<U64>(frame, 88, (wide1 | (U64(U32(__builtin_bit_cast(U32, value12))) << (32ull & 63))));
    value9 = value9 + ((__builtin_bit_cast(F32, value6) - value9) * arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, value9)));
    value8 = value8 + ((__builtin_bit_cast(F32, arg2) - value8) * arg3);
    value22 = wide1 | (U64(U32(__builtin_bit_cast(U32, value8))) << (32ull & 63));
    store<U64>(frame, 104, value22);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value10 + ((value9 - value10) * arg3)))));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value12 + ((value8 - value12) * arg3)))))) << (32ull & 63));
    store<U64>(frame, 96, wide1);
    if (arg4 == 1.0f) {
        recordwriters387(arg5);
        arg1 = browserhooks421((arg5 + 256u), 2u);
        store<U64>(arg1, 8, value21);
        store<U64>(arg1, 0, value22);
        store<U8>(frame, 16, 2u);
        browserhooks380((arg5 + 300u), (frame + 16u));
        store<U32>(arg5, 396, (load<U32>(arg5, 396) | 2u));
        goto done2;
    }
    value8 = load<F32>(frame, 108);
    arg1 = load<U32>(frame, 116);
    value9 = load<F32>(frame, 104);
    arg2 = load<U32>(frame, 112);
    value6 = load<U32>(frame, 96);
    value7 = load<U32>(frame, 100);
    store<U64>(frame, 16, (U64(value6) | (U64(value7) << (32ull & 63))));
    store<U64>(frame, 48, (U64(arg2) | (U64(arg1) << (32ull & 63))));
    value10 = __builtin_bit_cast(F32, value6);
    arg3 = (arg4 - arg3) / (1.0f - arg3);
    arg4 = ((value9 - value10) * arg3) + value10;
    wide1 = U64(U32(__builtin_bit_cast(U32, arg4)));
    value10 = __builtin_bit_cast(F32, value7);
    value10 = ((value8 - value10) * arg3) + value10;
    store<U64>(frame, 24, (wide1 | (U64(U32(__builtin_bit_cast(U32, value10))) << (32ull & 63))));
    value9 = value9 + ((__builtin_bit_cast(F32, arg2) - value9) * arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, value9)));
    value8 = value8 + ((__builtin_bit_cast(F32, arg1) - value8) * arg3);
    store<U64>(frame, 40, (wide1 | (U64(U32(__builtin_bit_cast(U32, value8))) << (32ull & 63))));
    wide1 = U64(U32(__builtin_bit_cast(U32, (arg4 + ((value9 - arg4) * arg3)))));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (value10 + ((value8 - value10) * arg3)))))) << (32ull & 63));
    store<U64>(frame, 32, wide1);
    value21 = load<U64>(frame, 24);
    value22 = load<U64>(frame, 32);
    arg1 = clientmem::pushframe(16);
    recordwriters387(arg5);
    arg2 = browserhooks421((arg5 + 256u), 2u);
    store<U64>(arg2, 8, value22);
    store<U64>(arg2, 0, value21);
    store<U8>(arg1, 15, 2u);
    browserhooks380((arg5 + 300u), (arg1 + 15u));
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 2u));
    clientmem::popframe(arg1, 16);
    goto done2;
done9:;
    value8 = load<F32>(arg1, 8);
    value23 = load<U64>(arg1, 0);
    store<U64>(frame, 80, value23);
    value22 = load<U64>(arg1, 16);
    store<U64>(frame, 88, value22);
    value21 = load<U64>(arg1, 24);
    value9 = value8 - value8;
    value8 = U32(value8 > 0.0f) ? (U32(value9 == value9) ? value8 : 1.0f) : 1.0f;
    store<F32>(frame, 104, value8);
    store<U64>(frame, 96, value21);
    value10 = __builtin_bit_cast(F32, (U32((value23 >> (32ull & 63)))));
    value11 = __builtin_bit_cast(F32, (U32((value22 >> (32ull & 63)))));
    value12 = __builtin_bit_cast(F32, (U32((value21 >> (32ull & 63)))));
    value9 = __builtin_bit_cast(F32, U32(value23));
    value13 = __builtin_bit_cast(F32, U32(value22));
    value14 = __builtin_bit_cast(F32, U32(value21));
    if (arg3 == 0.0f) {
        if (arg4 == 1.0f) {
            word0 = browserhooks642(arg5, value22, value21, value8);
            goto done2;
        }
        real0 = (value9 - value9) * value10;
        value13 = value8 * value13;
        value9 = ((value13 - value9) * arg4) + value9;
        arg3 = ((value8 + -1.0f) * arg4) + 1.0f;
        value15 = value9 / arg3;
        value11 = value8 * value11;
        value10 = ((value11 - value10) * arg4) + value10;
        value16 = value10 / arg3;
        value17 = ((value14 - value13) * arg4) + value13;
        real1 = ((value17 - value9) * arg4) + value9;
        value8 = ((1.0f - value8) * arg4) + value8;
        value9 = ((value8 - arg3) * arg4) + arg3;
        value13 = real1 / value9;
        value11 = ((value12 - value11) * arg4) + value11;
        arg4 = (((value11 - value10) * arg4) + value10) / value9;
        real0 = (((real0 * value15) * value16) * value13) * arg4;
        real1 = arg3;
        arg3 = __builtin_sqrtf(value9);
        value9 = real1 / arg3;
        arg3 = (((((((real0 * value9) * value13) * arg4) * (value17 / value8)) * (value11 / value8)) * value14) * value12) * (value8 / arg3);
        real0 = arg3;
        if (real0 != arg3) goto done2;
        wide1 = U64(U32(__builtin_bit_cast(U32, value15)));
        wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, value16))) << (32ull & 63));
        wide2 = U64(U32(__builtin_bit_cast(U32, value13)));
        wide2 = wide2 | (U64(U32(__builtin_bit_cast(U32, arg4))) << (32ull & 63));
        word0 = browserhooks642(arg5, wide1, wide2, value9);
        goto done2;
    }
    if (arg4 == 1.0f) {
        real0 = (value9 - value9) * value10;
        value13 = value8 * value13;
        value9 = ((value13 - value9) * arg3) + value9;
        arg4 = ((value8 + -1.0f) * arg3) + 1.0f;
        value11 = value8 * value11;
        value10 = ((value11 - value10) * arg3) + value10;
        real0 = (real0 * (value9 / arg4)) * (value10 / arg4);
        value13 = ((value14 - value13) * arg3) + value13;
        real1 = ((value13 - value9) * arg3) + value9;
        value8 = ((1.0f - value8) * arg3) + value8;
        value9 = ((value8 - arg4) * arg3) + arg4;
        value15 = real1 / value9;
        value11 = ((value12 - value11) * arg3) + value11;
        arg3 = (((value11 - value10) * arg3) + value10) / value9;
        real1 = arg4;
        arg4 = __builtin_sqrtf(value9);
        real0 = ((((real0 * value15) * arg3) * (real1 / arg4)) * value15) * arg3;
        arg3 = value13 / value8;
        value9 = value11 / value8;
        arg4 = value8 / arg4;
        value8 = ((((real0 * arg3) * value9) * value14) * value12) * arg4;
        real0 = value8;
        if (real0 != value8) goto done2;
        wide1 = U64(U32(__builtin_bit_cast(U32, arg3)));
        wide1 = wide1 | (U64(U32(__builtin_bit_cast(U32, value9))) << (32ull & 63));
        word0 = browserhooks642(arg5, wide1, value21, arg4);
        goto done2;
    }
    arg2 = frame + 80u;
    arg1 = stackptr + 4294967232u;
    if (arg3 == 0.0f) goto done21;
    if (arg4 == 1.0f) goto done21;
    value8 = load<F32>(frame, 104);
    value11 = value8 + -1.0f;
    value9 = load<F32>(frame, 88) * value8;
    value10 = load<F32>(frame, 92) * value8;
    value15 = load<F32>(frame, 100);
    value16 = load<F32>(frame, 96);
    value12 = load<F32>(frame, 84);
    value8 = load<F32>(frame, 80);
    goto done20;
done21:;
    if (arg3 != 0.0f) goto done22;
    if (arg4 != 1.0f) goto done22;
    store<U64>(frame, 16, load<U64>(frame, 80));
    goto done19;
done22:;
    value10 = load<F32>(frame, 100);
    value13 = load<F32>(frame, 92);
    value15 = load<F32>(frame, 80);
    value21 = load<U64>(frame, 80);
    value11 = load<F32>(frame, 84);
    real1 = load<F32>(frame, 96);
    value12 = load<F32>(frame, 104);
    value9 = value12 * load<F32>(frame, 88);
    arg2 = arg3 != 0.0f;
    value8 = arg2 ? arg3 : arg4;
    value18 = ((real1 - value9) * value8) + value9;
    value14 = ((1.0f - value12) * value8) + value12;
    value19 = value18 / value14;
    store<F32>(arg1, 36, value19);
    real1 = value10;
    value10 = value12 * value13;
    value13 = ((real1 - value10) * value8) + value10;
    value20 = value13 / value14;
    store<F32>(arg1, 40, value20);
    value16 = value11 + ((value10 - value11) * value8);
    value11 = value12 + -1.0f;
    value12 = (value11 * value8) + 1.0f;
    value17 = ((value14 - value12) * value8) + value12;
    value13 = (((value13 - value16) * value8) + value16) / value17;
    store<F32>(arg1, 32, value13);
    store<F32>(arg1, 20, value13);
    store<U64>(arg1, 0, value21);
    value15 = value15 + ((value9 - value15) * value8);
    value8 = (((value18 - value15) * value8) + value15) / value17;
    store<F32>(arg1, 28, value8);
    store<F32>(arg1, 16, value8);
    value16 = value16 / value12;
    store<F32>(arg1, 12, value16);
    value15 = value15 / value12;
    store<F32>(arg1, 8, value15);
    value22 = load<U64>(frame, 96);
    real1 = value14;
    rootvalue = __builtin_sqrtf(value17);
    value17 = real1 / rootvalue;
    store<F32>(arg1, 52, value17);
    store<U64>(arg1, 44, value22);
    value12 = value12 / rootvalue;
    store<F32>(arg1, 24, value12);
    real4 = value8;
    real5 = value12;
    real7 = value8;
    value8 = __builtin_bit_cast(F32, U32(value21));
    value12 = __builtin_bit_cast(F32, (U32((value21 >> (32ull & 63)))));
    real1 = value20 * (value19 * (value13 * (real4 * (real5 * (value13 * (real7 * (value16 * (value15 * ((value8 - value8) * value12)))))))));
    value16 = __builtin_bit_cast(F32, U32(value22));
    value15 = __builtin_bit_cast(F32, (U32((value22 >> (32ull & 63)))));
    value14 = value17 * ((real1 * value16) * value15);
    if (value14 != value14) goto done20;
    arg2 = arg1 + (arg2 * 28u);
    store<U64>(frame, 16, load<U64>(arg2, 0));
    goto done19;
done20:;
    value14 = (arg3 + arg4) * 0.5f;
    value11 = value11 + value11;
    value17 = 0.0f - value11;
    value13 = (value14 * (value11 + (value14 * value17))) + 1.0f;
    real1 = value13 + value13;
    value13 = ((value11 + (value17 * arg3)) * arg3) + 1.0f;
    value11 = ((value11 + (value17 * arg4)) * arg4) + 1.0f;
    value17 = real1 - ((value13 + value11) * 0.5f);
    store<F32>(frame, 40, (value17 / (__builtin_sqrtf((value13 * value11)))));
    value18 = value9 - value8;
    value18 = value18 + value18;
    value9 = value8 + (value16 - (value9 + value9));
    value19 = value8 + ((value18 + (value9 * arg4)) * arg4);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value19 / value11))));
    value16 = value10 - value12;
    value16 = value16 + value16;
    value10 = value12 + (value15 - (value10 + value10));
    arg4 = value12 + ((value16 + (value10 * arg4)) * arg4);
    store<U64>(frame, 32, (wide1 | ((U64(U32(__builtin_bit_cast(U32, (arg4 / value11))))) << (32ull & 63))));
    value11 = value8 + ((value18 + (value9 * arg3)) * arg3);
    wide1 = U64(U32(__builtin_bit_cast(U32, (value11 / value13))));
    arg3 = value12 + ((value16 + (value10 * arg3)) * arg3);
    store<U64>(frame, 16, (wide1 | ((U64(U32(__builtin_bit_cast(U32, (arg3 / value13))))) << (32ull & 63))));
    value8 = value8 + (value14 * (value18 + (value14 * value9)));
    wide1 = U64(U32(__builtin_bit_cast(U32, (((value8 + value8) - ((value11 + value19) * 0.5f)) / value17))));
    value8 = value12 + (value14 * (value16 + (value14 * value10)));
    wide1 = wide1 | ((U64(U32(__builtin_bit_cast(U32, (((value8 + value8) - ((arg3 + arg4) * 0.5f)) / value17))))) << (32ull & 63));
    store<U64>(frame, 24, wide1);
    goto done18;
done19:;
    store<U32>(frame, 40, load<U32>(arg2, 24));
    store<U64>(frame, 32, load<U64>(arg2, 16));
    store<U64>(frame, 24, load<U64>(arg2, 8));
done18:;
    wide1 = load<U64>(frame, 24);
    wide2 = load<U64>(frame, 32);
    real3 = load<F32>(frame, 40);
    word0 = browserhooks642(arg5, wide1, wide2, real3);
    goto done2;
done8:;
    if (arg3 == 0.0f) {
        if (arg4 == 1.0f) {
            value21 = load<U64>(arg1, 8);
            value22 = load<U64>(arg1, 16);
            value23 = load<U64>(arg1, 24);
            recordwriters387(arg5);
            arg1 = browserhooks421((arg5 + 256u), 3u);
            store<U64>(arg1, 16, value23);
            store<U64>(arg1, 8, value22);
            store<U64>(arg1, 0, value21);
            store<U8>(frame, 80, 4u);
            browserhooks380((arg5 + 300u), (frame + 80u));
            store<U32>(arg5, 396, (load<U32>(arg5, 396) | 8u));
            goto done2;
        }
        recordwriters716(arg1, (frame + 80u), arg4);
        value21 = load<U64>(frame, 88);
        value22 = load<U64>(frame, 96);
        value23 = load<U64>(frame, 104);
        recordwriters387(arg5);
        arg1 = browserhooks421((arg5 + 256u), 3u);
        store<U64>(arg1, 16, value23);
        store<U64>(arg1, 8, value22);
        store<U64>(arg1, 0, value21);
        store<U8>(frame, 16, 4u);
        browserhooks380((arg5 + 300u), (frame + 16u));
        store<U32>(arg5, 396, (load<U32>(arg5, 396) | 8u));
        goto done2;
    }
    recordwriters716(arg1, (frame + 80u), arg3);
    if (arg4 == 1.0f) {
        value21 = load<U64>(frame, 112);
        value22 = load<U64>(frame, 120);
        value23 = load<U64>(frame, 128);
        recordwriters387(arg5);
        arg1 = browserhooks421((arg5 + 256u), 3u);
        store<U64>(arg1, 16, value23);
        store<U64>(arg1, 8, value22);
        store<U64>(arg1, 0, value21);
        store<U8>(frame, 16, 4u);
        browserhooks380((arg5 + 300u), (frame + 16u));
        store<U32>(arg5, 396, (load<U32>(arg5, 396) | 8u));
        goto done2;
    }
    recordwriters716((frame + 104u), (frame + 16u), ((arg4 - arg3) / (1.0f - arg3)));
    value21 = load<U64>(frame, 24);
    value22 = load<U64>(frame, 32);
    value23 = load<U64>(frame, 40);
    arg1 = clientmem::pushframe(16);
    recordwriters387(arg5);
    arg2 = browserhooks421((arg5 + 256u), 3u);
    store<U64>(arg2, 16, value23);
    store<U64>(arg2, 8, value22);
    store<U64>(arg2, 0, value21);
    store<U8>(arg1, 15, 4u);
    browserhooks380((arg5 + 300u), (arg1 + 15u));
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 8u));
    clientmem::popframe(arg1, 16);
    goto done2;
done7:;
    store<U32>(frame, 4, 133u);
    store<U32>(frame, 0, 380817u);
    recordwriters634(427914u, frame);
    __builtin_trap();
done6:;
    value8 = load<F32>(arg1, 12);
    arg3 = load<F32>(arg1, 4);
    real1 = load<F32>(arg1, 8);
    value9 = load<F32>(arg1, 0);
    store<F32>(frame, 80, (((real1 - value9) * arg4) + value9));
    store<F32>(frame, 84, (arg3 + ((value8 - arg3) * arg4)));
    recordwriters387(arg5);
    browserhooks395((arg5 + 256u), (frame + 80u));
    store<U8>(frame, 16, 1u);
    browserhooks380((arg5 + 300u), (frame + 16u));
    store<U32>(arg5, 396, (load<U32>(arg5, 396) | 1u));
done2:;
    clientmem::popframe(frame, 144);
}

// 原函式 1408
U32 recordwriters1408(U32 input) {
    U32 frame = 0, value2 = 0, value3 = 0, word0;
    frame = clientmem::pushframe(80);
    value3 = load<U32>(input, 0);
    value2 = load<U8>(value3, 88);
    if (value2 != 4u) goto done2;
    value2 = load<U8>(value3, 88);
    if (value2 != 4u) goto done2;
    if (load<U8>(6563216u, 0)) {
        value2 = load<U32>(6563212u, 0);
        goto done3;
    }
    store<U8>(frame, 72, 0u);
    store<U64>(frame, 32, (load<U64>((frame + 64u), 0u)));
    store<U32>(frame, 40, load<U32>(frame, 72));
    store<U8>(frame, 56, 0u);
    store<U64>(frame, 24, load<U64>(frame, 56));
    owners541((frame + 48u), 0u, 0u, 0u, 0u, 0u, 0u, (frame + 24u), 0u, 0u);
    store<U8>(6563216u, 0, 1u);
    value2 = load<U32>(frame, 48);
    store<U32>(6563212u, 0, value2);
done3:;
    if (value2 == value3) {
        word0 = 3u;
        goto done5;
    }
    value2 = load<U32>(input, 0);
    store<U32>(frame, 56, load<U32>(value2, 36));
    store<U32>(frame, 60, load<U32>(value2, 40));
    store<U32>(frame, 48, load<U32>(value2, 52));
    store<U32>(frame, 52, load<U32>(value2, 56));
    value3 = load<U32>(value2, 48);
    value2 = load<U32>(value2, 44);
    store<U64>(frame, 16, load<U64>(frame, 56));
    store<U64>(frame, 8, load<U64>(frame, 48));
    word0 = recordwriters1903((frame + 16u), (frame + 8u), value2, value3);
done5:;
    value2 = word0;
    store<U8>(load<U32>(input, 0), 88u, value2);
done2:;
    clientmem::popframe(frame, 80);
    return U32(value2 < 3u);
}

// 原函式 1409
U32 recordwriters1409(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, real0, real1;
    U32 value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0, frame = 0;
    U32 value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0, value24 = 0;
    U32 value25 = 0, value26 = 0, value27 = 0, value28 = 0, word0;
    frame = stackptr - 16u;
    if (U32(load<U8>(arg1, 89)) != 1u) goto done2;
    value15 = load<U32>(arg1, 40);
    if (value15 < 4u) goto done2;
    value14 = load<U32>(arg1, 56);
    word0 = value14;
    if (word0 < 4u) goto done2;
    value22 = load<U32>(arg1, 52);
    value13 = load<U32>(arg1, 36);
    if (value15 != 4u) goto done4;
    if (value14 != 5u) goto done4;
    if (load<U8>(value22, 0)) goto done4;
    if (U32(load<U8>(value22, 1)) != 1u) goto done4;
    if (U32(load<U8>(value22, 2)) != 1u) goto done4;
    if (U32(load<U8>(value22, 3)) != 1u) goto done4;
    if (U32(load<U8>(value22, 4)) != 5u) goto done4;
    value5 = load<F32>(value13, 24);
    value6 = load<F32>(value13, 16);
    arg1 = (value5 - value6) == 0.0f;
    word0 = arg1;
    value4 = load<F32>(value13, 0);
    real1 = value4;
    if (word0 == U32((real1 - value5) == 0.0f)) goto done4;
    value7 = load<F32>(value13, 28);
    value5 = load<F32>(value13, 20);
    value15 = (value7 - value5) == 0.0f;
    word0 = value15;
    value8 = load<F32>(value13, 4);
    real1 = value8;
    if (!U32(word0 ^ U32((real1 - value7) == 0.0f))) goto done4;
    value7 = load<F32>(value13, 8);
    value9 = value7 - value4;
    value16 = value9 == 0.0f;
    word0 = value16;
    value10 = load<F32>(value13, 12);
    value11 = value10 - value8;
    value19 = value11 == 0.0f;
    if (!(word0 ^ value19)) goto done4;
    value7 = value6 - value7;
    value20 = value7 == 0.0f;
    if (!(value16 ^ value20)) goto done4;
    value10 = value5 - value10;
    value16 = value10 == 0.0f;
    if (!(value19 ^ value16)) goto done4;
    if (!(arg1 ^ value20)) goto done4;
    if (!(value15 ^ value16)) goto done4;
    value14 = U32(!U32(((value9 * value10) - (value7 * value11)) > 0.0f));
    value7 = U32(value5 > value8) ? value5 : value8;
    value9 = U32(value4 < value6) ? value6 : value4;
    value5 = U32(value5 < value8) ? value5 : value8;
    value4 = U32(value4 > value6) ? value6 : value4;
    word0 = 1u;
    goto done3;
done4:;
    store<U8>(frame, 12, 255u);
    store<U32>(frame, 8, 4294967295u);
    value28 = U32(U32(value14 > 1u) ? value14 : 1u);
    arg1 = 0u;
    value24 = 255u;
    value15 = 0u;
    value16 = 0u;
    value20 = 0u;
    value19 = 0u;
    value8 = 0.0f;
    value5 = 0.0f;
repeat7:;
    value7 = value6;
    value9 = value4;
    value25 = 0u;
    value23 = 1u;
    value14 = value19;
    switch (U32(load<U8>((arg1 + value22), 0u))) {
        case 0: goto done11;
        case 1: goto done13;
        case 2: goto done6;
        case 3: goto done6;
        case 4: goto done6;
        case 5: goto done12;
        default: goto done8;
    }
done13:;
    value25 = 1u;
    value23 = value15;
    value20 = value13;
    value14 = value20;
    value13 = value14 + 8u;
done12:;
    value15 = value23;
    value23 = load<U32>(value14, 4);
    value10 = __builtin_bit_cast(F32, value23);
    value6 = value10 - value8;
    value14 = load<U32>(value14, 0);
    value11 = __builtin_bit_cast(F32, value14);
    value4 = value11 - value5;
    real0 = value4;
    if (U32(real0 != 0.0f) & U32(value6 != 0.0f)) goto done6;
    value12 = (value4 - value4) * value6;
    if (value12 != value12) goto done6;
    if (U32(value5 == value11) & U32(value8 == value10)) goto done9;
    value21 = U32(U32(value4 != 0.0f) | U32(U32(value4 > 0.0f) ? 2u : U32(U32(value6 > 0.0f) << 1)));
    if (!value17) {
        store<U8>(frame, 8, value21);
        value17 = 1u;
        value16 = 0u;
        value24 = value21;
        value6 = value7;
        value4 = value9;
        value5 = value11;
        value8 = value10;
        goto done8;
    }
    if ((value16 & 1u)) goto done6;
    if (U32(value21 == U32(S32((value24 << 24)) >> (24 & 31))) & value15) {
        value15 = 1u;
        value16 = 0u;
        goto done9;
    }
    if (U32(load<S8>((value17 + frame), 7u)) == value21) {
        if (U32(!value25) | U32(value17 != 3u)) goto done10;
        value17 = 3u;
        value26 = value14;
        value27 = value23;
        goto done10;
    }
    store<U8>(((frame + 8u) + value17), 0u, value21);
    value21 = value17 - 1u;
    value17 = 2u;
    value6 = value5;
    value4 = value8;
    value5 = value11;
    value8 = value10;
    value16 = value15;
    switch (value21) {
        case 0: goto done8;
        case 1: goto done18;
        case 2: goto done17;
        default: goto done6;
    }
done18:;
    value17 = 3u;
    value26 = value14;
    value27 = value23;
    value6 = value7;
    value4 = value9;
    if ((U32(load<U8>(frame, 10)) ^ (value24 & 255u)) == 2u) goto done8;
    goto done6;
done17:;
    value17 = 4u;
    value6 = value7;
    value4 = value9;
    word0 = load<U8>(frame, 11);
    if ((word0 ^ U32(load<U8>(frame, 9))) == 2u) goto done8;
    goto done6;
done11:;
    value14 = value13;
    if (!value17) goto done19;
    real0 = load<F32>(value19, 0);
    if ((real0 - load<F32>(value20, 0)) == 0.0f) {
        value14 = value19;
        goto done19;
    }
    value14 = value19;
    real0 = load<F32>(value14, 4);
    if ((real0 - load<F32>(value20, 4)) != 0.0f) goto done6;
done19:;
    value8 = load<F32>(value13, 4);
    value5 = load<F32>(value13, 0);
    value16 = 1u;
    value6 = value7;
    value4 = value9;
    value19 = value14;
    value13 = value13 + 8u;
    goto done8;
done10:;
    value6 = value7;
    value4 = value9;
    value5 = value11;
    value8 = value10;
    value16 = value15;
    goto done8;
done9:;
    value6 = value7;
    value4 = value9;
done8:;
    ++arg1;
    word0 = arg1;
    if (word0 != value28) goto repeat7;
    if ((value17 - 5u) < 4294967294u) goto done6;
    real0 = load<F32>(value19, 0);
    if ((real0 - load<F32>(value20, 0)) == 0.0f) goto done5;
    real0 = load<F32>(value19, 4);
    if ((real0 - load<F32>(value20, 4)) == 0.0f) goto done5;
done6:;
    return 0u;
done5:;
    value14 = U32((value24 & 255u) != ((U32(load<U8>(frame, 9)) + 1u) & 3u));
    value5 = __builtin_bit_cast(F32, value27);
    value7 = U32(value4 < value5) ? value5 : value4;
    value5 = U32(value4 > value5) ? value5 : value4;
    value4 = __builtin_bit_cast(F32, value26);
    value9 = U32(value4 > value6) ? value4 : value6;
    value4 = U32(value4 < value6) ? value4 : value6;
    word0 = value15 & 1u;
done3:;
    arg1 = word0;
    if (arg2) {
        store<F32>(arg2, 12, value7);
        store<F32>(arg2, 8, value9);
        store<F32>(arg2, 4, value5);
        store<F32>(arg2, 0, value4);
    }
    if (arg3) {
        store<U8>(arg3, 0, arg1);
    }
    value13 = 1u;
    if (!arg4) goto done2;
    store<U8>(arg4, 0, value14);
done2:;
    return value13;
}

// 原函式 1410
U32 recordwriters1410(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0;
    U32 value11 = 0, word0;
    value8 = load<U32>(arg3, 0);
    value9 = load<U32>(value8, 4);
    value7 = load<U32>(arg1, 0);
    value11 = load<U32>(value7, 4);
    word0 = value11;
    value5 = load<U32>(arg2, 0);
    value10 = load<U32>(value5, 4);
    if (S32(word0) >= S32(value10)) {
        if (S32(value9) <= S32(value10)) {
            value5 = value8;
            goto done2;
        }
        store<U32>(arg2, 0, value8);
        store<U32>(arg3, 0, value5);
        value6 = 1u;
        value7 = load<U32>(arg1, 0);
        word0 = load<U32>(value7, 4);
        value8 = load<U32>(arg2, 0);
        if (S32(word0) >= S32(load<U32>(value8, 4))) goto done2;
        store<U32>(arg1, 0, value8);
        store<U32>(arg2, 0, value7);
        value5 = load<U32>(arg3, 0);
        value6 = 2u;
        goto done2;
    }
    if (S32(value9) > S32(value10)) {
        store<U32>(arg1, 0, value8);
        store<U32>(arg3, 0, value7);
        word0 = 1u;
        goto done5;
    }
    store<U32>(arg1, 0, value5);
    store<U32>(arg2, 0, value7);
    value6 = 1u;
    value5 = load<U32>(arg3, 0);
    if (S32(value11) >= S32(load<U32>(value5, 4))) goto done2;
    store<U32>(arg2, 0, value5);
    store<U32>(arg3, 0, value7);
    word0 = 2u;
done5:;
    value6 = word0;
    value5 = value7;
done2:;
    word0 = load<U32>(value5, 4);
    value7 = load<U32>(arg4, 0);
    if (S32(word0) >= S32(load<U32>(value7, 4))) goto done7;
    store<U32>(arg3, 0, value7);
    store<U32>(arg4, 0, value5);
    value5 = load<U32>(arg2, 0);
    word0 = load<U32>(value5, 4);
    value7 = load<U32>(arg3, 0);
    if (S32(word0) >= S32(load<U32>(value7, 4))) {
        ++value6;
        goto done7;
    }
    store<U32>(arg2, 0, value7);
    store<U32>(arg3, 0, value5);
    value5 = load<U32>(arg1, 0);
    word0 = load<U32>(value5, 4);
    value7 = load<U32>(arg2, 0);
    if (S32(word0) >= S32(load<U32>(value7, 4))) {
        value6 = value6 + 2u;
        goto done7;
    }
    store<U32>(arg1, 0, value7);
    store<U32>(arg2, 0, value5);
    value6 = value6 + 3u;
done7:;
    value5 = load<U32>(arg4, 0);
    word0 = load<U32>(value5, 4);
    value7 = load<U32>(arg5, 0);
    if (S32(word0) < S32(load<U32>(value7, 4))) {
        store<U32>(arg4, 0, value7);
        store<U32>(arg5, 0, value5);
        arg5 = load<U32>(arg3, 0);
        word0 = load<U32>(arg5, 4);
        value5 = load<U32>(arg4, 0);
        if (S32(word0) >= S32(load<U32>(value5, 4))) {
            return (value6 + 1u);
        }
        store<U32>(arg3, 0, value5);
        store<U32>(arg4, 0, arg5);
        arg4 = load<U32>(arg2, 0);
        word0 = load<U32>(arg4, 4);
        arg5 = load<U32>(arg3, 0);
        if (S32(word0) >= S32(load<U32>(arg5, 4))) {
            return (value6 + 2u);
        }
        store<U32>(arg2, 0, arg5);
        store<U32>(arg3, 0, arg4);
        arg3 = load<U32>(arg1, 0);
        word0 = load<U32>(arg3, 4);
        arg4 = load<U32>(arg2, 0);
        if (S32(word0) >= S32(load<U32>(arg4, 4))) {
            return (value6 + 3u);
        }
        store<U32>(arg1, 0, arg4);
        store<U32>(arg2, 0, arg3);
        word0 = value6 + 4u;
        goto done10;
    }
    word0 = value6;
done10:;
    return word0;
}

// 原函式 1415
void recordwriters1415() {
    U32 value0 = 0, value1 = 0, word0, word1, word2;
    value1 = load<U8>(5440271u, 0);
    value0 = U32(S32((value1 << 24)) >> (24 & 31));
    if (S32(load<S8>(5440307u, 0)) >= 0) {
        if (S32(value0) >= 0) {
            store<U32>(5440304u, 0, load<U32>(5440268u, 0));
            store<U64>(5440296u, 0, load<U64>(5440260u, 0));
            goto done2;
        }
        word1 = load<U32>(5440260u, 0);
        word2 = load<U32>(5440264u, 0);
        word0 = assigninlinetext(5440296u, word1, word2);
        goto done2;
    }
    word1 = load<U32>(5440260u, 0);
    value0 = S32(value0) < 0;
    word2 = load<U32>(5440264u, 0);
    word0 = assignheaptext(5440296u, (value0 ? word1 : 5440260u), (value0 ? word2 : value1));
done2:;
    value1 = load<U8>(5440283u, 0);
    value0 = U32(S32((value1 << 24)) >> (24 & 31));
    if (S32(load<S8>(5440319u, 0)) >= 0) {
        if (S32(value0) >= 0) {
            store<U32>(5440316u, 0, load<U32>(5440280u, 0));
            store<U64>(5440308u, 0, load<U64>(5440272u, 0));
            goto done5;
        }
        word1 = load<U32>(5440272u, 0);
        word2 = load<U32>(5440276u, 0);
        word0 = assigninlinetext(5440308u, word1, word2);
        goto done5;
    }
    word1 = load<U32>(5440272u, 0);
    value0 = S32(value0) < 0;
    word2 = load<U32>(5440276u, 0);
    word0 = assignheaptext(5440308u, (value0 ? word1 : 5440272u), (value0 ? word2 : value1));
done5:;
    value1 = load<U8>(5440295u, 0);
    value0 = U32(S32((value1 << 24)) >> (24 & 31));
    if (S32(load<S8>(5440331u, 0)) >= 0) {
        if (S32(value0) >= 0) {
            store<U32>(5440328u, 0, load<U32>(5440292u, 0));
            store<U64>(5440320u, 0, load<U64>(5440284u, 0));
            return;
        }
        word1 = load<U32>(5440284u, 0);
        word2 = load<U32>(5440288u, 0);
        word0 = assigninlinetext(5440320u, word1, word2);
        return;
    }
    word1 = load<U32>(5440284u, 0);
    value0 = S32(value0) < 0;
    word2 = load<U32>(5440288u, 0);
    word0 = assignheaptext(5440320u, (value0 ? word1 : 5440284u), (value0 ? word2 : value1));
}

// 原函式 1417
U32 recordwriters1417(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, value7 = 0, value8 = 0, word0;
    F32 value9 = 0, value10 = 0, value11 = 0, real0;
    value8 = load<U32>(arg3, 0);
    value9 = load<F32>(value8, 60);
    value5 = load<U32>(arg2, 0);
    value10 = load<F32>(value5, 60);
    real0 = value10;
    value7 = load<U32>(arg1, 0);
    value11 = load<F32>(value7, 60);
    if (!U32(real0 < value11)) {
        if (!U32(value9 < value10)) {
            value5 = value8;
            goto done2;
        }
        store<U32>(arg2, 0, value8);
        store<U32>(arg3, 0, value5);
        value6 = 1u;
        value7 = load<U32>(arg2, 0);
        real0 = load<F32>(value7, 60);
        value8 = load<U32>(arg1, 0);
        if (!U32(real0 < load<F32>(value8, 60))) goto done2;
        store<U32>(arg1, 0, value7);
        store<U32>(arg2, 0, value8);
        value5 = load<U32>(arg3, 0);
        value6 = 2u;
        goto done2;
    }
    if (value9 < value10) {
        store<U32>(arg1, 0, value8);
        store<U32>(arg3, 0, value7);
        word0 = 1u;
        goto done5;
    }
    store<U32>(arg1, 0, value5);
    store<U32>(arg2, 0, value7);
    value6 = 1u;
    value5 = load<U32>(arg3, 0);
    if (!U32(load<F32>(value5, 60) < value11)) goto done2;
    store<U32>(arg2, 0, value5);
    store<U32>(arg3, 0, value7);
    word0 = 2u;
done5:;
    value6 = word0;
    value5 = value7;
done2:;
    value7 = load<U32>(arg4, 0);
    real0 = load<F32>(value7, 60);
    if (!U32(real0 < load<F32>(value5, 60))) goto done7;
    store<U32>(arg3, 0, value7);
    store<U32>(arg4, 0, value5);
    value5 = load<U32>(arg3, 0);
    real0 = load<F32>(value5, 60);
    value7 = load<U32>(arg2, 0);
    if (!U32(real0 < load<F32>(value7, 60))) {
        ++value6;
        goto done7;
    }
    store<U32>(arg2, 0, value5);
    store<U32>(arg3, 0, value7);
    value5 = load<U32>(arg2, 0);
    real0 = load<F32>(value5, 60);
    value7 = load<U32>(arg1, 0);
    if (!U32(real0 < load<F32>(value7, 60))) {
        value6 = value6 + 2u;
        goto done7;
    }
    store<U32>(arg1, 0, value5);
    store<U32>(arg2, 0, value7);
    value6 = value6 + 3u;
done7:;
    value5 = load<U32>(arg5, 0);
    real0 = load<F32>(value5, 60);
    value7 = load<U32>(arg4, 0);
    if (real0 < load<F32>(value7, 60)) {
        store<U32>(arg4, 0, value5);
        store<U32>(arg5, 0, value7);
        arg5 = load<U32>(arg4, 0);
        real0 = load<F32>(arg5, 60);
        value5 = load<U32>(arg3, 0);
        if (!U32(real0 < load<F32>(value5, 60))) {
            return (value6 + 1u);
        }
        store<U32>(arg3, 0, arg5);
        store<U32>(arg4, 0, value5);
        arg4 = load<U32>(arg3, 0);
        real0 = load<F32>(arg4, 60);
        arg5 = load<U32>(arg2, 0);
        if (!U32(real0 < load<F32>(arg5, 60))) {
            return (value6 + 2u);
        }
        store<U32>(arg2, 0, arg4);
        store<U32>(arg3, 0, arg5);
        arg3 = load<U32>(arg2, 0);
        real0 = load<F32>(arg3, 60);
        arg4 = load<U32>(arg1, 0);
        if (!U32(real0 < load<F32>(arg4, 60))) {
            return (value6 + 3u);
        }
        store<U32>(arg1, 0, arg3);
        store<U32>(arg2, 0, arg4);
        word0 = value6 + 4u;
        goto done10;
    }
    word0 = value6;
done10:;
    return word0;
}

// 原函式 1418
void recordwriters1418(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2;
    F32 value13 = 0, value14 = 0, value15 = 0, real0, real1;
repeat3:;
    value7 = arg2 - 4u;
repeat4:;
    value3 = arg1;
    value11 = arg2 - value3;
    value10 = S32(value11) >> (2 & 31);
    switch (value10) {
        case 0: goto done5;
        case 1: goto done5;
        case 2: goto done12;
        case 3: goto done11;
        case 4: goto done10;
        case 5: goto done8;
        default: goto done9;
    }
done12:;
    arg2 = load<U32>(value7, 0);
    real0 = load<F32>(arg2, 60);
    arg1 = load<U32>(value3, 0);
    word1 = arg1;
    if (!U32(real0 < load<F32>(word1, 60))) goto done5;
    store<U32>(value3, 0, arg2);
    store<U32>(value7, 0, arg1);
    return;
done11:;
    arg2 = load<U32>(value7, 0);
    value14 = load<F32>(arg2, 60);
    arg1 = load<U32>(value3, 4);
    value15 = load<F32>(arg1, 60);
    real0 = value15;
    arg3 = load<U32>(value3, 0);
    value13 = load<F32>(arg3, 60);
    if (!U32(real0 < value13)) {
        if (!U32(value14 < value15)) goto done5;
        store<U32>(value3, 4, arg2);
        store<U32>(value7, 0, arg1);
        arg2 = load<U32>(value3, 4);
        real0 = load<F32>(arg2, 60);
        arg1 = load<U32>(value3, 0);
        word1 = arg1;
        if (!U32(real0 < load<F32>(word1, 60))) goto done5;
        goto done2;
    }
    if (value14 < value15) {
        store<U32>(value3, 0, arg2);
        store<U32>(value7, 0, arg3);
        return;
    }
    store<U32>(value3, 4, arg3);
    store<U32>(value3, 0, arg1);
    arg1 = load<U32>(value7, 0);
    word0 = arg1;
    if (!U32(load<F32>(word0, 60) < value13)) goto done5;
    store<U32>(value3, 4, arg1);
    store<U32>(value7, 0, arg3);
    return;
done10:;
    value6 = value3 + 8u;
    value5 = value3 + 4u;
    arg3 = load<U32>(value3, 8);
    value14 = load<F32>(arg3, 60);
    value9 = load<U32>(value3, 4);
    value15 = load<F32>(value9, 60);
    real0 = value15;
    arg1 = load<U32>(value3, 0);
    value13 = load<F32>(arg1, 60);
    if (!U32(real0 < value13)) {
        if (value14 < value15) goto done17;
        value4 = arg3;
        goto done15;
    }
    value8 = value3;
    arg2 = value6;
    value4 = arg1;
    if (value14 < value15) goto done16;
    store<U32>(value3, 4, arg1);
    store<U32>(value3, 0, value9);
    value8 = value5;
    if (value13 > value14) goto done16;
    value4 = arg3;
    goto done15;
done17:;
    store<U32>(value5, 0, arg3);
    store<U32>(value6, 0, value9);
    value8 = value3;
    arg2 = value5;
    value4 = value9;
    if (!U32(value13 > value14)) goto done15;
done16:;
    store<U32>(value8, 0, arg3);
    store<U32>(arg2, 0, arg1);
done15:;
    arg1 = load<U32>(value7, 0);
    real0 = load<F32>(arg1, 60);
    if (!U32(real0 < load<F32>(value4, 60))) goto done5;
    store<U32>(value6, 0, arg1);
    store<U32>(value7, 0, value4);
    arg2 = load<U32>(value6, 0);
    value13 = load<F32>(arg2, 60);
    real0 = value13;
    arg1 = load<U32>(value5, 0);
    word1 = arg1;
    if (!U32(real0 < load<F32>(word1, 60))) goto done5;
    store<U32>(value3, 8, arg1);
    store<U32>(value3, 4, arg2);
    arg1 = load<U32>(value3, 0);
    word1 = arg1;
    if (!U32(value13 < load<F32>(word1, 60))) goto done5;
    goto done2;
done9:;
    if (S32(value11) <= 123) {
        arg1 = value3 + 4u;
        value4 = value3 + 8u;
        value7 = load<U32>(value3, 8);
        value14 = load<F32>(value7, 60);
        value5 = load<U32>(value3, 4);
        value15 = load<F32>(value5, 60);
        real0 = value15;
        arg3 = load<U32>(value3, 0);
        value13 = load<F32>(arg3, 60);
        if (!U32(real0 < value13)) {
            if (!U32(value14 < value15)) goto done20;
            store<U32>(arg1, 0, value7);
            store<U32>(value4, 0, value5);
            value6 = value3;
            value8 = arg1;
            if (value13 > value14) goto done21;
            goto done20;
        }
        value6 = value3;
        value8 = value4;
        if (value14 < value15) goto done21;
        store<U32>(value3, 4, arg3);
        store<U32>(value3, 0, value5);
        value6 = arg1;
        if (!U32(value13 > value14)) goto done20;
    done21:;
        store<U32>(value6, 0, value7);
        store<U32>(value8, 0, arg3);
    done20:;
        arg1 = value3 + 12u;
        word0 = arg1;
        if (word0 == arg2) goto done5;
        do {
            arg3 = arg1;
            value5 = arg3;
            word0 = value5;
            value6 = load<U32>(arg1, 0);
            value13 = load<F32>(value6, 60);
            real0 = value13;
            value8 = load<U32>(value4, 0);
            word1 = value8;
            if (real0 < load<F32>(word1, 60)) {
                do {
                    store<U32>(value5, 0, value8);
                    arg1 = value4;
                    word1 = arg1;
                    if (value3 == word1) {
                        arg1 = value3;
                        goto done26;
                    }
                    value5 = arg1;
                    value4 = arg1 - 4u;
                    value8 = load<U32>(value4, 0);
                    word1 = value8;
                } while (value13 < load<F32>(word1, 60));
            done26:;
                store<U32>(arg1, 0, value6);
            }
            value4 = arg3;
            arg1 = value4 + 4u;
            word0 = arg1;
        } while (word0 != arg2);
        goto done5;
    }
    if (!arg3) {
        if (arg2 == value3) goto done5;
        value9 = (value10 - 2u) >> 1;
        arg1 = value9;
        word0 = arg1;
        do {
            value5 = arg1;
            if (S32(value9) < S32(value5)) goto done30;
            value8 = value3 + (value5 << 2);
            value4 = value5 << 1;
            arg3 = value4 | 1u;
            arg1 = value3 + (arg3 << 2);
            value4 = value4 + 2u;
            if (S32(value10) <= S32(value4)) {
                value4 = arg3;
                goto done31;
            }
            word0 = load<U32>(arg1, 0);
            real0 = load<F32>(word0, 60);
            word1 = load<U32>(arg1, 4);
            if (!U32(real0 < load<F32>(word1, 60))) {
                value4 = arg3;
                goto done31;
            }
            arg1 = arg1 + 4u;
        done31:;
            value6 = load<U32>(value8, 0);
            value13 = load<F32>(value6, 60);
            real0 = value13;
            value7 = load<U32>(arg1, 0);
            if (real0 > load<F32>(value7, 60)) goto done30;
            do {
                arg3 = value8;
                value8 = arg1;
                store<U32>(arg3, 0, value7);
                if (S32(value4) > S32(value9)) goto done35;
                value4 = value4 << 1;
                arg3 = value4 | 1u;
                arg1 = value3 + (arg3 << 2);
                value4 = value4 + 2u;
                if (S32(value10) <= S32(value4)) {
                    value4 = arg3;
                    goto done36;
                }
                word0 = load<U32>(arg1, 0);
                real0 = load<F32>(word0, 60);
                word1 = load<U32>(arg1, 4);
                if (!U32(real0 < load<F32>(word1, 60))) {
                    value4 = arg3;
                    goto done36;
                }
                arg1 = arg1 + 4u;
            done36:;
                value7 = load<U32>(arg1, 0);
                word0 = value7;
            } while (!U32(load<F32>(word0, 60) < value13));
        done35:;
            store<U32>(value8, 0, value6);
        done30:;
            arg1 = value5 - 1u;
        } while (S32(value5) > 0);
        value10 = value3 + 8u;
        value6 = value3 + 4u;
        value11 = value11 >> 2;
        arg3 = load<U32>(value3, 0);
        do {
            arg2 = arg2 - 4u;
            store<U32>(value3, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, arg3);
            if (value11 == 2u) goto done5;
            arg1 = value6;
            word0 = 1u;
            value9 = value11 - 1u;
            if (value9 < 3u) goto done40;
            word0 = 1u;
            word1 = load<U32>(value6, 0);
            real1 = load<F32>(word1, 60);
            word2 = load<U32>(value10, 0);
            if (!U32(real1 < load<F32>(word2, 60))) goto done40;
            arg1 = value10;
            word0 = 2u;
        done40:;
            value4 = word0;
            arg3 = load<U32>(value3, 0);
            value13 = load<F32>(arg3, 60);
            real0 = value13;
            value8 = load<U32>(arg1, 0);
            word1 = value8;
            if (!U32(real0 > load<F32>(word1, 60))) {
                value12 = (value11 - 3u) >> 1;
                value5 = value3;
                do {
                    value7 = value5;
                    value5 = arg1;
                    store<U32>(value7, 0, value8);
                    if (S32(value4) > S32(value12)) goto done43;
                    value4 = value4 << 1;
                    value8 = value4 | 1u;
                    arg1 = value3 + (value8 << 2);
                    value4 = value4 + 2u;
                    if (S32(value9) <= S32(value4)) {
                        value4 = value8;
                        goto done44;
                    }
                    word0 = load<U32>(arg1, 0);
                    real0 = load<F32>(word0, 60);
                    word1 = load<U32>(arg1, 4);
                    if (!U32(real0 < load<F32>(word1, 60))) {
                        value4 = value8;
                        goto done44;
                    }
                    arg1 = arg1 + 4u;
                done44:;
                    value8 = load<U32>(arg1, 0);
                    word0 = value8;
                } while (!U32(load<F32>(word0, 60) < value13));
            done43:;
                store<U32>(value5, 0, arg3);
                arg3 = load<U32>(value3, 0);
            }
            arg1 = U32(S32(value11) > 2);
            value11 = value9;
        } while (arg1);
        goto done5;
    }
    value5 = value10 >> 1;
    if (value11 >= 3997u) {
        arg1 = value10 & 4294967292u;
        value6 = value3 + (value5 << 2);
        word0 = recordwriters1417(value3, (value3 + arg1), value6, (arg1 + value6), value7);
        goto done47;
    }
    value4 = load<U32>(value7, 0);
    value14 = load<F32>(value4, 60);
    value6 = value3 + ((value5 & 32767u) << 2);
    arg1 = load<U32>(value6, 0);
    value15 = load<F32>(arg1, 60);
    real0 = value15;
    value5 = load<U32>(value3, 0);
    value13 = load<F32>(value5, 60);
    if (!U32(real0 < value13)) {
        word0 = 0u;
        if (!U32(value14 < value15)) goto done47;
        store<U32>(value6, 0, value4);
        store<U32>(value7, 0, arg1);
        word0 = 1u;
        value4 = load<U32>(value6, 0);
        real1 = load<F32>(value4, 60);
        arg1 = load<U32>(value3, 0);
        word2 = arg1;
        if (!U32(real1 < load<F32>(word2, 60))) goto done47;
        store<U32>(value3, 0, value4);
        store<U32>(value6, 0, arg1);
        goto done49;
    }
    if (value14 < value15) {
        store<U32>(value3, 0, value4);
        store<U32>(value7, 0, value5);
        word0 = 1u;
        goto done47;
    }
    store<U32>(value3, 0, arg1);
    store<U32>(value6, 0, value5);
    word0 = 1u;
    arg1 = load<U32>(value7, 0);
    word1 = arg1;
    if (!U32(load<F32>(word1, 60) < value13)) goto done47;
    store<U32>(value6, 0, arg1);
    store<U32>(value7, 0, value5);
done49:;
    word0 = 2u;
done47:;
    value8 = word0;
    --arg3;
    arg1 = value7;
    value5 = load<U32>(value3, 0);
    value15 = load<F32>(value5, 60);
    real0 = value15;
    word1 = load<U32>(value6, 0);
    value13 = load<F32>(word1, 60);
    if (real0 < value13) {
        goto done52;
    }
    do {
        arg1 = arg1 - 4u;
        word0 = arg1;
        if (word0 == value3) {
            value5 = value3 + 4u;
            value4 = load<U32>(value7, 0);
            if (value15 < load<F32>(value4, 60)) goto done6;
            if (value5 == value7) goto done5;
            do {
                arg1 = load<U32>(value5, 0);
                word0 = arg1;
                if (load<F32>(word0, 60) > value15) {
                    store<U32>(value5, 0, value4);
                    store<U32>(value7, 0, arg1);
                    value5 = value5 + 4u;
                    goto done6;
                }
                value5 = value5 + 4u;
                word0 = value5;
            } while (word0 != value7);
            goto done5;
        }
        value4 = load<U32>(arg1, 0);
        word0 = value4;
    } while (!U32(load<F32>(word0, 60) < value13));
    store<U32>(value3, 0, value4);
    store<U32>(arg1, 0, value5);
    ++value8;
done52:;
    value5 = value3 + 4u;
    if (value5 >= arg1) goto done7;
repeat58:;
    word0 = load<U32>(value6, 0);
    value13 = load<F32>(word0, 60);
    do {
        value4 = value5;
        value5 = value4 + 4u;
        value10 = load<U32>(value4, 0);
        word0 = value10;
    } while (load<F32>(word0, 60) < value13);
    do {
        arg1 = arg1 - 4u;
        value9 = load<U32>(arg1, 0);
        word0 = value9;
    } while (!U32(load<F32>(word0, 60) < value13));
    if (arg1 < value4) {
        value5 = value4;
        goto done7;
    }
    store<U32>(value4, 0, value9);
    store<U32>(arg1, 0, value10);
    value6 = U32(U32(value4 == value6) ? arg1 : value6);
    ++value8;
    goto repeat58;
done8:;
    word0 = recordwriters1417(value3, (value3 + 4u), (value3 + 8u), (value3 + 12u), value7);
    goto done5;
done7:;
    if (value5 == value6) goto done62;
    value4 = load<U32>(value6, 0);
    real0 = load<F32>(value4, 60);
    arg1 = load<U32>(value5, 0);
    word1 = arg1;
    if (!U32(real0 < load<F32>(word1, 60))) goto done62;
    store<U32>(value5, 0, value4);
    store<U32>(value6, 0, arg1);
    ++value8;
done62:;
    if (!value8) {
        value4 = recordwriters1933(value3, value5);
        arg1 = value5 + 4u;
        word0 = arg1;
        if (!(!recordwriters1933(word0, arg2))) {
            arg1 = value3;
            arg2 = value5;
            if (!value4) goto repeat3;
            goto done5;
        }
        if (value4) goto repeat4;
    }
    if ((value5 - value3) < (arg2 - value5)) {
        recordwriters1418(value3, value5, arg3);
        arg1 = value5 + 4u;
        goto repeat4;
    }
    recordwriters1418((value5 + 4u), arg2, arg3);
    arg1 = value3;
    arg2 = value5;
    goto repeat3;
done6:;
    value4 = value7;
    if (value4 == value5) goto done5;
repeat66:;
    word0 = load<U32>(value3, 0);
    value13 = load<F32>(word0, 60);
    do {
        arg1 = value5;
        value5 = arg1 + 4u;
        value6 = load<U32>(arg1, 0);
        word1 = value6;
    } while (!U32(value13 < load<F32>(word1, 60)));
    do {
        value4 = value4 - 4u;
        value8 = load<U32>(value4, 0);
        word1 = value8;
    } while (value13 < load<F32>(word1, 60));
    if (arg1 >= value4) goto repeat4;
    store<U32>(arg1, 0, value8);
    store<U32>(value4, 0, value6);
    goto repeat66;
done5:;
    return;
done2:;
    store<U32>(value3, 4, arg1);
    store<U32>(value3, 0, arg2);
}

// 原函式 1420
void recordwriters1420(U32 arg1, U32 arg2) {
    U32 frame = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, real0, real1;
    U64 value12 = 0;
    frame = clientmem::pushframe(96);
    if (load<U8>(5476912u, 0)) goto done2;
    value3 = frame + 64u;
    store<U64>(value3, 0, load<U64>(arg2, 8));
    store<U64>(frame, 56, load<U64>(arg2, 0));
    store<U64>(frame, 48, load<U64>(arg2, 8));
    store<U64>(frame, 40, load<U64>(arg2, 0));
    value9 = load<F32>(value3, 0);
    value5 = load<F32>(frame, 56);
    value6 = paths389(5474432u);
    real1 = load<F32>(frame, 68);
    value7 = load<F32>(5474476u, 0);
    value8 = (F32((F64(value7) * 1.4))) + 0.0f;
    value4 = __builtin_wasm_max_f32((real1 - value8), 0.0f);
    store<F32>(frame, 68, value4);
    store<U64>(frame, 32, load<U64>(value3, 0));
    store<F32>(frame, 68, (__builtin_wasm_max_f32((value4 + -10.0f), 0.0f)));
    store<U64>(frame, 16, load<U64>(value3, 0));
    real1 = load<F32>(frame, 60) - value8;
    value4 = __builtin_wasm_max_f32(real1, 0.0f);
    store<F32>(frame, 60, value4);
    value12 = load<U64>(frame, 56);
    store<F32>(frame, 60, (__builtin_wasm_max_f32((value4 + -10.0f), 0.0f)));
    store<U64>(frame, 24, value12);
    store<U64>(frame, 8, load<U64>(frame, 56));
    value10 = load<F32>(5474472u, 0);
    recordwriters1943((frame + 72u), (frame + 56u));
    store<U64>(5476904u, 0, load<U64>(frame, 88));
    store<U64>(5476896u, 0, load<U64>(frame, 80));
    store<U64>(5476888u, 0, load<U64>(frame, 72));
    value4 = value8 + 10.0f;
    store<F32>(5476788u, 0, (value4 + load<F32>(frame, 92)));
    store<F32>(5476780u, 0, (value4 + load<F32>(frame, 84)));
    store<F32>(5476772u, 0, (value4 + load<F32>(frame, 76)));
    value4 = load<F32>(frame, 88);
    value9 = (__builtin_wasm_max_f32((value9 + -16.0f), 0.0f)) + 16.0f;
    value11 = U32(value9 > 0.0f) ? value9 : 0.0f;
    store<F32>(5476784u, 0, (U32(value4 > value11) ? value4 : value11));
    value4 = __builtin_wasm_max_f32((value5 + -16.0f), 0.0f);
    value5 = value7 * value10;
    value5 = value5 + value5;
    real0 = value5;
    if (__builtin_fabsf(real0) < 2147483648.0f) {
        word0 = __builtin_wasm_trunc_s_i32_f32(value5);
        goto done3;
    }
    word0 = 2147483648u;
done3:;
    arg2 = word0;
    value7 = load<F32>(frame, 80);
    value5 = value6 + (F32(S32((arg2 << 1))));
    value5 = (U32(value4 < value5) ? value5 : value4) + 16.0f;
    value6 = U32(value5 > 0.0f) ? value5 : 0.0f;
    store<F32>(5476776u, 0, (U32(value6 < value7) ? value7 : value6));
    value6 = load<F32>(frame, 72);
    value4 = value4 + 16.0f;
    value7 = U32(value4 > 0.0f) ? value4 : 0.0f;
    store<F32>(5476768u, 0, (U32(value6 > value7) ? value6 : value7));
    arg2 = U32(load<U8>(5476912u, 0));
    store<U64>(5476800u, 0, load<U64>(frame, 48));
    store<U64>(5476792u, 0, load<U64>(frame, 40));
    store<F32>(5476828u, 0, value8);
    store<F32>(5476824u, 0, value9);
    store<F32>(5476820u, 0, value8);
    store<F32>(5476816u, 0, value5);
    store<F32>(5476812u, 0, value8);
    store<F32>(5476808u, 0, value4);
    store<U64>(5476840u, 0, load<U64>(frame, 32));
    store<U64>(5476832u, 0, load<U64>(frame, 24));
    store<U64>(5476864u, 0, 4692750811720056832ull);
    store<U64>(5476856u, 0, 4692750811720056832ull);
    store<U64>(5476848u, 0, 4692750811720056832ull);
    store<U64>(5476880u, 0, load<U64>(frame, 16));
    store<U64>(5476872u, 0, load<U64>(frame, 8));
    if (arg2) goto done2;
    store<U8>(5476912u, 0, 1u);
done2:;
    store<U64>(arg1, 16, load<U64>(5476784u, 0));
    store<U64>(arg1, 8, load<U64>(5476776u, 0));
    store<U64>(arg1, 0, load<U64>(5476768u, 0));
    clientmem::popframe(frame, 96);
}

// 原函式 1421
U32 recordwriters1421(U32 arg1, U32 arg2, U32 arg3, U32 arg4) {
    U32 value4 = 0, value5 = 0, value6 = 0, word0;
    U64 value7 = 0;
    F32 value8 = 0, value9 = 0, real0;
    value8 = load<F32>(arg3, 8);
    value9 = load<F32>(arg2, 8);
    if (!U32(value9 < load<F32>(arg1, 8))) {
        if (!U32(value8 < value9)) goto done2;
        value4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value4);
        value7 = load<U64>(arg2, 4);
        store<U64>(arg2, 4, load<U64>(arg3, 4));
        store<U64>(arg3, 4, value7);
        real0 = load<F32>(arg2, 8);
        if (!U32(real0 < load<F32>(arg1, 8))) {
            value8 = __builtin_bit_cast(F32, (U32((value7 >> (32ull & 63)))));
            value4 = 1u;
            goto done2;
        }
        value4 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, value4);
        value6 = arg1 + 4u;
        word0 = arg2 + 4u;
        goto done4;
    }
    value4 = load<U32>(arg1, 0);
    if (value8 < value9) {
        store<U32>(arg1, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, value4);
        value5 = arg3 + 4u;
        value6 = arg1 + 4u;
        word0 = 1u;
        goto done3;
    }
    store<U32>(arg1, 0, load<U32>(arg2, 0));
    store<U32>(arg2, 0, value4);
    value7 = load<U64>(arg1, 4);
    store<U64>(arg1, 4, load<U64>(arg2, 4));
    store<U64>(arg2, 4, value7);
    value4 = 1u;
    value8 = load<F32>(arg3, 8);
    if (!U32(value8 < (__builtin_bit_cast(F32, (U32((value7 >> (32ull & 63)))))))) goto done2;
    value6 = arg2 + 4u;
    value4 = load<U32>(arg2, 0);
    store<U32>(arg2, 0, load<U32>(arg3, 0));
    store<U32>(arg3, 0, value4);
    word0 = arg3 + 4u;
done4:;
    value5 = word0;
    word0 = 2u;
done3:;
    value4 = word0;
    value7 = load<U64>(value6, 0);
    store<U64>(value6, 0, load<U64>(value5, 0));
    store<U64>(value5, 0, value7);
    value8 = load<F32>(arg3, 8);
done2:;
    if (value8 > load<F32>(arg4, 8)) {
        value5 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, value5);
        value7 = load<U64>(arg3, 4);
        store<U64>(arg3, 4, load<U64>(arg4, 4));
        store<U64>(arg4, 4, value7);
        real0 = load<F32>(arg3, 8);
        if (!U32(real0 < load<F32>(arg2, 8))) {
            return (value4 + 1u);
        }
        arg4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, arg4);
        value7 = load<U64>(arg2, 4);
        store<U64>(arg2, 4, load<U64>(arg3, 4));
        store<U64>(arg3, 4, value7);
        real0 = load<F32>(arg2, 8);
        if (!U32(real0 < load<F32>(arg1, 8))) {
            return (value4 + 2u);
        }
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        value7 = load<U64>(arg1, 4);
        store<U64>(arg1, 4, load<U64>(arg2, 4));
        store<U64>(arg2, 4, value7);
        word0 = value4 + 3u;
        goto done8;
    }
    word0 = value4;
done8:;
    return word0;
}

// 原函式 1422
U32 recordwriters1422(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U64 value5 = 0;
    U32 value6 = 0, value7 = 0, word0;
    F32 real0;
    value6 = recordwriters1421(arg1, arg2, arg3, arg4);
    real0 = load<F32>(arg5, 8);
    if (real0 < load<F32>(arg4, 8)) {
        value7 = load<U32>(arg4, 0);
        store<U32>(arg4, 0, load<U32>(arg5, 0));
        store<U32>(arg5, 0, value7);
        value5 = load<U64>(arg4, 4);
        store<U64>(arg4, 4, load<U64>(arg5, 4));
        store<U64>(arg5, 4, value5);
        real0 = load<F32>(arg4, 8);
        if (!U32(real0 < load<F32>(arg3, 8))) {
            return (value6 + 1u);
        }
        arg5 = load<U32>(arg3, 0);
        store<U32>(arg3, 0, load<U32>(arg4, 0));
        store<U32>(arg4, 0, arg5);
        value5 = load<U64>(arg3, 4);
        store<U64>(arg3, 4, load<U64>(arg4, 4));
        store<U64>(arg4, 4, value5);
        real0 = load<F32>(arg3, 8);
        if (!U32(real0 < load<F32>(arg2, 8))) {
            return (value6 + 2u);
        }
        arg4 = load<U32>(arg2, 0);
        store<U32>(arg2, 0, load<U32>(arg3, 0));
        store<U32>(arg3, 0, arg4);
        value5 = load<U64>(arg2, 4);
        store<U64>(arg2, 4, load<U64>(arg3, 4));
        store<U64>(arg3, 4, value5);
        real0 = load<F32>(arg2, 8);
        if (!U32(real0 < load<F32>(arg1, 8))) {
            return (value6 + 3u);
        }
        arg3 = load<U32>(arg1, 0);
        store<U32>(arg1, 0, load<U32>(arg2, 0));
        store<U32>(arg2, 0, arg3);
        value5 = load<U64>(arg1, 4);
        store<U64>(arg1, 4, load<U64>(arg2, 4));
        store<U64>(arg2, 4, value5);
        word0 = value6 + 4u;
        goto done2;
    }
    word0 = value6;
done2:;
    return word0;
}

// 原函式 1424
void recordwriters1424(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 2932) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 1425
void recordwriters1425(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, word0;
    F32 value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0, value9 = 0;
    F32 value10 = 0, value11 = 0, value12 = 0, real0, real1, real2;
    F32 real3;
    value1 = load<U32>(input, 8);
    value2 = load<U32>(input, 0);
    word0 = value2;
    value2 = load<U32>(value2, 0) + 1u;
    store<U32>(word0, 0, value2);
    value2 = load<U32>(input, 4) + (value2 * 40u);
    switch ((load<U32>(value1, 3420) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value5 = load<F32>(value2, 44);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value5 = load<F32>(value2, 44);
    real0 = real0 - (value5 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value5 = load<F32>(value2, 44);
    real0 = real0 - value5;
done2:;
    value10 = real0;
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value8 = load<F32>(value2, 40);
    value4 = load<F32>(value2, 24);
    real1 = U32(value4 > value8) ? value8 : value4;
    real2 = load<F32>(value1, 44);
    value3 = load<U32>(input, 20);
    value4 = load<F32>(value3, 0);
    value6 = real2 + value4;
    if (real0 > (real1 + value6)) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value6) goto done6;
    value7 = load<F32>(value1, 32);
    real0 = value7;
    value6 = value10 + load<F32>(value1, 48);
    real1 = value6;
    value9 = load<F32>(value2, 28);
    real3 = value9;
    if (real0 > (real1 + (U32(value5 < value9) ? value5 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 40)) < value6) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value9 = load<F32>(value1, 16);
    value5 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value9 + ((value5 * value4) + (value10 * value8))));
    value11 = load<F32>(value1, 20);
    value12 = value11 * 0.0f;
    value7 = load<F32>(value1, 4);
    value6 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value12 + ((value7 * 0.0f) + value6)));
    value9 = value9 * 0.0f;
    store<F32>(value1, 8, (value9 + (value8 + (value5 * 0.0f))));
    store<F32>(value1, 0, (value9 + (value5 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value11 + ((value7 * value4) + (value10 * value6))));
    store<F32>(value1, 4, (value12 + (value7 + (value6 * 0.0f))));
    word0 = load<U32>(input, 20);
    value4 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value6 = load<F32>(value1, 16);
    value5 = load<F32>(value1, 0);
    value9 = -value4;
    value4 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value6 + ((value5 * value9) - (value4 * value10))));
    value11 = load<F32>(value1, 20);
    value12 = value11 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value12 + ((value8 * 0.0f) + value7)));
    value6 = value6 * 0.0f;
    store<F32>(value1, 8, (value6 + (value4 + (value5 * 0.0f))));
    store<F32>(value1, 0, (value6 + (value5 + (value4 * 0.0f))));
    store<F32>(value1, 20, (value11 + ((value8 * value9) - (value7 * value10))));
    store<F32>(value1, 4, (value12 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value2, 40);
    value3 = load<U32>(input, 20);
    value4 = load<F32>(value3, 0);
done6:;
    store<F32>(value3, 0, (value8 + value4));
}

// 原函式 1427
void recordwriters1427(U32 arg1, U32 arg2, U32 arg3) {
    U32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    U32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, word0, word1;
    U32 word2;
    U64 value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, real0, real2;
repeat2:;
    value8 = arg2 - 8u;
    value11 = arg2 - 4u;
    value6 = arg2 - 12u;
repeat3:;
    value3 = arg1;
    value7 = arg2 - value3;
    value10 = sdiv<S32>(value7, 12u);
    switch (value10) {
        case 0: goto done4;
        case 1: goto done4;
        case 2: goto done11;
        case 3: goto done10;
        case 4: goto done7;
        case 5: goto done9;
        default: goto done8;
    }
done11:;
    real0 = load<F32>(value11, 0);
    if (!U32(real0 < load<F32>(value3, 8))) goto done4;
    arg1 = load<U32>(value3, 0);
    store<U32>(value3, 0, load<U32>(value6, 0));
    store<U32>(value6, 0, arg1);
    value13 = load<U64>(value3, 4);
    store<U64>(value3, 4, load<U64>(value8, 0));
    store<U64>(value8, 0, value13);
    return;
done10:;
    value15 = load<F32>(value11, 0);
    value16 = load<F32>(value3, 20);
    if (!U32(value16 < load<F32>(value3, 8))) {
        if (!U32(value15 < value16)) goto done4;
        arg1 = load<U32>(value3, 12);
        store<U32>(value3, 12, load<U32>(value6, 0));
        store<U32>(value6, 0, arg1);
        arg1 = value3 + 16u;
        value13 = load<U64>(arg1, 0);
        store<U64>(value3, 16, load<U64>(value8, 0));
        store<U64>(value8, 0, value13);
        real0 = load<F32>(value3, 20);
        if (!U32(real0 < load<F32>(value3, 8))) goto done4;
        arg2 = load<U32>(value3, 12);
        store<U32>(value3, 12, load<U32>(value3, 0));
        store<U32>(value3, 0, arg2);
        value4 = value3 + 4u;
        goto done12;
    }
    arg1 = load<U32>(value3, 0);
    if (value15 < value16) {
        store<U32>(value3, 0, load<U32>(value6, 0));
        store<U32>(value6, 0, arg1);
        value4 = value3 + 4u;
        goto done14;
    }
    arg2 = load<U32>(value3, 12);
    store<U32>(value3, 12, arg1);
    store<U32>(value3, 0, arg2);
    value13 = load<U64>(value3, 4);
    value4 = value3 + 16u;
    store<U64>(value3, 4, load<U64>(value4, 0));
    store<U64>(value3, 16, value13);
    real0 = load<F32>(value11, 0);
    if (!U32(real0 < (__builtin_bit_cast(F32, (U32((value13 >> (32ull & 63)))))))) goto done4;
    store<U32>(value3, 12, load<U32>(value6, 0));
    store<U32>(value6, 0, arg1);
done14:;
    arg1 = value8;
done12:;
    value13 = load<U64>(value4, 0);
    store<U64>(value4, 0, load<U64>(arg1, 0));
    store<U64>(arg1, 0, value13);
    return;
done9:;
    word0 = recordwriters1422(value3, (value3 + 12u), (value3 + 24u), (value3 + 36u), value6);
    return;
done8:;
    if (S32(value7) <= 83) {
        value15 = load<F32>(value3, 32);
        value16 = load<F32>(value3, 20);
        real0 = value16;
        value17 = load<F32>(value3, 8);
        if (!U32(real0 < value17)) {
            if (!U32(value15 < value16)) goto done17;
            arg3 = load<U32>(value3, 24);
            store<U32>(value3, 24, load<U32>(value3, 12));
            store<U32>(value3, 12, arg3);
            arg1 = value3 + 16u;
            value13 = load<U64>(arg1, 0);
            value14 = load<U64>(value3, 28);
            store<U64>(value3, 16, value14);
            store<U64>(value3, 28, value13);
            if (!U32(value17 > (__builtin_bit_cast(F32, (U32((value14 >> (32ull & 63)))))))) goto done17;
            store<U32>(value3, 12, load<U32>(value3, 0));
            store<U32>(value3, 0, arg3);
            value4 = value3 + 4u;
            goto done18;
        }
        arg1 = load<U32>(value3, 0);
        if (value15 < value16) {
            arg3 = load<U32>(value3, 24);
            store<U32>(value3, 24, arg1);
            store<U32>(value3, 0, arg3);
            arg1 = value3 + 28u;
            value4 = value3 + 4u;
            goto done18;
        }
        arg3 = load<U32>(value3, 12);
        store<U32>(value3, 12, arg1);
        store<U32>(value3, 0, arg3);
        value13 = load<U64>(value3, 4);
        value4 = value3 + 16u;
        store<U64>(value3, 4, load<U64>(value4, 0));
        store<U64>(value3, 16, value13);
        if (!U32(value15 < (__builtin_bit_cast(F32, (U32((value13 >> (32ull & 63)))))))) goto done17;
        arg3 = load<U32>(value3, 24);
        store<U32>(value3, 24, arg1);
        store<U32>(value3, 12, arg3);
        arg1 = value3 + 28u;
    done18:;
        value13 = load<U64>(value4, 0);
        store<U64>(value4, 0, load<U64>(arg1, 0));
        store<U64>(arg1, 0, value13);
    done17:;
        arg3 = value3 + 36u;
        word0 = arg3;
        if (word0 == arg2) goto done4;
        value5 = value3 + 24u;
        do {
            value15 = load<F32>(arg3, 8);
            if (value15 < load<F32>(value5, 8)) {
                value6 = load<U32>(arg3, 4);
                value8 = load<U32>(arg3, 0);
                value4 = arg3;
                do {
                    arg1 = value5;
                    store<U32>(value4, 0, load<U32>(arg1, 0));
                    store<U64>(value4, 4, load<U64>(arg1, 4));
                    if (arg1 == value3) {
                        arg1 = value3;
                        goto done24;
                    }
                    value4 = arg1;
                    value5 = arg1 - 12u;
                    word1 = value5;
                } while (value15 < load<F32>(word1, 8));
            done24:;
                store<U32>(arg1, 4, value6);
                store<U32>(arg1, 0, value8);
                store<F32>(arg1, 8, value15);
            }
            value5 = arg3;
            arg1 = value5 + 12u;
            arg3 = arg1;
            word0 = arg3;
        } while (arg1 != arg2);
        goto done4;
    }
    if (!arg3) {
        if (arg2 == value3) goto done4;
        value8 = (value10 - 2u) >> 1;
        arg1 = value8;
        word0 = arg1;
        do {
            value6 = arg1;
            if (S32(value8) < S32(value6)) goto done28;
            value5 = value3 + (value6 * 12u);
            value4 = value6 << 1;
            arg3 = value4 | 1u;
            arg1 = value3 + (arg3 * 12u);
            value4 = value4 + 2u;
            word1 = value4;
            if (S32(value10) <= S32(word1)) {
                value4 = arg3;
                goto done29;
            }
            real0 = load<F32>(arg1, 8);
            if (!U32(real0 < load<F32>(arg1, 20))) {
                value4 = arg3;
                goto done29;
            }
            arg1 = arg1 + 12u;
        done29:;
            value15 = load<F32>(value5, 8);
            if (value15 > load<F32>(arg1, 8)) goto done28;
            value9 = load<U32>(value5, 4);
            value11 = load<U32>(value5, 0);
            do {
                arg3 = value5;
                value5 = arg1;
                store<U32>(arg3, 0, load<U32>(value5, 0));
                store<U64>(arg3, 4, load<U64>(arg1, 4));
                if (S32(value4) > S32(value8)) goto done33;
                value4 = value4 << 1;
                arg3 = value4 | 1u;
                arg1 = value3 + (arg3 * 12u);
                value4 = value4 + 2u;
                word1 = value4;
                if (S32(value10) <= S32(word1)) {
                    value4 = arg3;
                    goto done34;
                }
                real0 = load<F32>(arg1, 8);
                if (!U32(real0 < load<F32>(arg1, 20))) {
                    value4 = arg3;
                    goto done34;
                }
                arg1 = arg1 + 12u;
            done34:;
            } while (!U32(load<F32>(arg1, 8) < value15));
        done33:;
            store<U32>(value5, 4, value9);
            store<U32>(value5, 0, value11);
            store<F32>(value5, 8, value15);
        done28:;
            arg1 = value6 - 1u;
        } while (S32(value6) > 0);
        value10 = value3 + 24u;
        arg3 = value3 + 12u;
        value8 = udiv(value7, 12u);
        do {
            arg1 = load<U32>(value3, 0);
            arg2 = arg2 - 12u;
            store<U32>(value3, 0, load<U32>(arg2, 0));
            store<U32>(arg2, 0, arg1);
            value13 = load<U64>(value3, 4);
            store<U64>(value3, 4, (load<U64>((arg2 + 4u), 0u)));
            store<U64>(arg2, 4, value13);
            if (value8 == 2u) goto done4;
            value4 = 1u;
            value15 = load<F32>(value3, 8);
            real0 = value15;
            word1 = arg3;
            value7 = value8 - 1u;
            word2 = value7;
            if (word2 < 3u) goto done38;
            word1 = arg3;
            real2 = load<F32>(value3, 20);
            if (!U32(real2 < load<F32>(value3, 32))) goto done38;
            value4 = 2u;
            word1 = value10;
        done38:;
            arg1 = word1;
            if (!U32(real0 > load<F32>(word1, 8))) {
                value9 = (value8 - 3u) >> 1;
                value11 = load<U32>(value3, 4);
                value12 = load<U32>(value3, 0);
                value5 = value3;
                do {
                    value6 = value5;
                    value5 = arg1;
                    store<U32>(value6, 0, load<U32>(value5, 0));
                    store<U64>(value6, 4, load<U64>(arg1, 4));
                    if (S32(value4) > S32(value9)) goto done41;
                    value4 = value4 << 1;
                    value6 = value4 | 1u;
                    arg1 = value3 + (value6 * 12u);
                    value4 = value4 + 2u;
                    word1 = value4;
                    if (S32(value7) <= S32(word1)) {
                        value4 = value6;
                        goto done42;
                    }
                    real0 = load<F32>(arg1, 8);
                    if (!U32(real0 < load<F32>(arg1, 20))) {
                        value4 = value6;
                        goto done42;
                    }
                    arg1 = arg1 + 12u;
                done42:;
                } while (!U32(load<F32>(arg1, 8) < value15));
            done41:;
                store<U32>(value5, 4, value11);
                store<U32>(value5, 0, value12);
                store<F32>(value5, 8, value15);
            }
            arg1 = U32(S32(value8) > 2);
            value8 = value7;
        } while (arg1);
        goto done4;
    }
    value5 = (value10 >> 1) * 12u;
    value7 = value3 + value5;
    if (value10 >= 1000u) {
        arg1 = (value10 >> 2) * 12u;
        value9 = recordwriters1422(value3, (value3 + arg1), value7, (arg1 + value7), value6);
        goto done45;
    }
    value15 = load<F32>(value11, 0);
    value16 = load<F32>((value7 + 8u), 0u);
    if (!U32(value16 < load<F32>(value3, 8))) {
        value9 = 0u;
        if (!U32(value15 < value16)) goto done45;
        arg1 = load<U32>(value7, 0);
        store<U32>(value7, 0, load<U32>(value6, 0));
        store<U32>(value6, 0, arg1);
        value13 = load<U64>(value7, 4);
        store<U64>(value7, 4, load<U64>(value8, 0));
        store<U64>(value8, 0, value13);
        value9 = 1u;
        real0 = load<F32>(value7, 8);
        if (!U32(real0 < load<F32>(value3, 8))) goto done45;
        arg1 = load<U32>(value3, 0);
        store<U32>(value3, 0, load<U32>(value7, 0));
        store<U32>(value7, 0, arg1);
        arg1 = value3 + 4u;
        value9 = 2u;
        word0 = value7 + 4u;
        goto done47;
    }
    value4 = load<U32>(value3, 0);
    if (value15 < value16) {
        store<U32>(value3, 0, load<U32>(value6, 0));
        store<U32>(value6, 0, value4);
        arg1 = value3 + 4u;
        word0 = 1u;
        goto done49;
    }
    store<U32>(value3, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, value4);
    arg1 = value3 + 4u;
    value13 = load<U64>(arg1, 0);
    word0 = arg1;
    arg1 = arg1 + value5;
    store<U64>(word0, 0, load<U64>(arg1, 0));
    store<U64>(arg1, 0, value13);
    value9 = 1u;
    real0 = load<F32>(value11, 0);
    if (!U32(real0 < (__builtin_bit_cast(F32, (U32((value13 >> (32ull & 63)))))))) goto done45;
    store<U32>(value7, 0, load<U32>(value6, 0));
    store<U32>(value6, 0, value4);
    word0 = 2u;
done49:;
    value9 = word0;
    word0 = value8;
done47:;
    value4 = word0;
    value13 = load<U64>(arg1, 0);
    store<U64>(arg1, 0, load<U64>(value4, 0));
    store<U64>(value4, 0, value13);
done45:;
    --arg3;
    value4 = value6;
    value15 = load<F32>(value3, 8);
    real0 = value15;
    value16 = load<F32>(value7, 8);
    if (real0 < value16) {
        goto done51;
    }
    do {
        arg1 = value4;
        value4 = arg1 - 12u;
        word0 = value4;
        if (word0 == value3) {
            value5 = value3 + 12u;
            if (value15 < load<F32>(value11, 0)) goto done5;
            if (value5 == value6) goto done4;
            do {
                if (load<F32>(value5, 8) > value15) {
                    arg1 = load<U32>(value5, 0);
                    store<U32>(value5, 0, load<U32>(value6, 0));
                    store<U32>(value6, 0, arg1);
                    value13 = load<U64>(value5, 4);
                    store<U64>(value5, 4, load<U64>(value8, 0));
                    store<U64>(value8, 0, value13);
                    value5 = value5 + 12u;
                    goto done5;
                }
                value5 = value5 + 12u;
                word0 = value5;
            } while (word0 != value6);
            goto done4;
        }
    } while (!U32((load<F32>((arg1 - 4u), 0u)) < value16));
    value5 = load<U32>(value3, 0);
    store<U32>(value3, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, value5);
    value13 = load<U64>(value3, 4);
    arg1 = arg1 - 8u;
    store<U64>(value3, 4, load<U64>(arg1, 0));
    store<U64>(arg1, 0, value13);
    ++value9;
done51:;
    value5 = value3 + 12u;
    if (value5 >= value4) goto done6;
repeat57:;
    value15 = load<F32>(value7, 8);
    do {
        arg1 = value5;
        value5 = arg1 + 12u;
    } while (load<F32>(arg1, 8) < value15);
    do {
        value10 = value4;
        value4 = value10 - 12u;
        word0 = value4;
    } while (!U32(load<F32>(word0, 8) < value15));
    if (arg1 > value4) {
        value5 = arg1;
        goto done6;
    }
    value12 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, value12);
    value13 = load<U64>(arg1, 4);
    value10 = value10 - 8u;
    store<U64>(arg1, 4, load<U64>(value10, 0));
    store<U64>(value10, 0, value13);
    value7 = U32(U32(arg1 == value7) ? value4 : value7);
    ++value9;
    goto repeat57;
done7:;
    word0 = recordwriters1421(value3, (value3 + 12u), (value3 + 24u), value6);
    goto done4;
done6:;
    if (value5 == value7) goto done61;
    real0 = load<F32>(value7, 8);
    if (!U32(real0 < load<F32>(value5, 8))) goto done61;
    arg1 = load<U32>(value5, 0);
    store<U32>(value5, 0, load<U32>(value7, 0));
    store<U32>(value7, 0, arg1);
    value13 = load<U64>(value5, 4);
    store<U64>(value5, 4, load<U64>(value7, 4));
    store<U64>(value7, 4, value13);
    ++value9;
done61:;
    if (!value9) {
        value4 = recordwriters1950(value3, value5);
        arg1 = value5 + 12u;
        if (!(!recordwriters1950(arg1, arg2))) {
            arg1 = value3;
            arg2 = value5;
            if (!value4) goto repeat2;
            goto done4;
        }
        if (value4) goto repeat3;
    }
    word0 = sdiv<S32>((value5 - value3), 12u);
    if (word0 < (sdiv<S32>((arg2 - value5), 12u))) {
        recordwriters1427(value3, value5, arg3);
        arg1 = value5 + 12u;
        goto repeat3;
    }
    recordwriters1427((value5 + 12u), arg2, arg3);
    arg1 = value3;
    arg2 = value5;
    goto repeat2;
done5:;
    value4 = value6;
    word0 = value4;
    if (word0 == value5) goto done4;
repeat65:;
    value15 = load<F32>(value3, 8);
    do {
        arg1 = value5;
        value5 = arg1 + 12u;
    } while (!U32(value15 < load<F32>(arg1, 8)));
    do {
        value7 = value4;
        value4 = value7 - 12u;
        word1 = value4;
    } while (value15 < load<F32>(word1, 8));
    if (arg1 >= value4) goto repeat3;
    value10 = load<U32>(arg1, 0);
    store<U32>(arg1, 0, load<U32>(value4, 0));
    store<U32>(value4, 0, value10);
    value13 = load<U64>(arg1, 4);
    word0 = arg1;
    arg1 = value7 - 8u;
    store<U64>(word0, 4, load<U64>(arg1, 0));
    store<U64>(arg1, 0, value13);
    goto repeat65;
done4:;
}

// 原函式 1429
void recordwriters1429(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 1532) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 1446
void recordwriters1446(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, real0, real1;
    F32 real2;
    U32 value7 = 0, value8 = 0, value9 = 0, word0, word1, word2;
    value7 = load<U32>(arg1, 0);
    value8 = load<U32>(value7, 0);
    word0 = value8;
    value8 = load<U32>(value8, 0) + 1u;
    store<U32>(word0, 0, value8);
    value8 = load<U32>(value7, 4) + (value8 * 40u);
    value9 = load<U32>(value7, 8);
    store<U64>(value8, 32, load<U64>(value9, 8));
    store<U64>(value8, 24, load<U64>(value9, 0));
    value3 = paths389(arg2);
    value4 = load<F32>(arg2, 40);
    word0 = load<U32>(value7, 4);
    word1 = load<U32>(value7, 0);
    value8 = word0 + (load<U32>(word1, 0) * 40u);
    value6 = load<F32>(arg2, 44);
    value5 = F32((F64(value6) * 1.4));
    store<F32>(value8, 60, value5);
    store<F32>(value8, 52, value5);
    store<F32>(value8, 44, value5);
    word0 = value8;
    real1 = value3;
    value4 = value6 * value4;
    value4 = value4 + value4;
    real2 = value4;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done2;
    }
    word2 = 2147483648u;
done2:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 56, value3);
    store<F32>(value8, 48, value3);
    store<F32>(value8, 40, value3);
    arg2 = load<U32>(value7, 12);
    store<F32>(arg2, 0, (value3 + load<F32>(arg2, 0)));
    store<F32>(arg2, 16, (value3 + load<F32>(arg2, 16)));
    store<F32>(arg2, 8, (value3 + load<F32>(arg2, 8)));
    value4 = load<F32>(arg2, 4);
    store<F32>(arg2, 4, (U32(value4 < value5) ? value5 : value4));
    value4 = load<F32>(arg2, 20);
    store<F32>(arg2, 20, (U32(value4 < value5) ? value5 : value4));
    value4 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, (U32(value4 < value5) ? value5 : value4));
    arg2 = load<U32>(value7, 8);
    real1 = load<F32>(arg2, 0) - value3;
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8) - value3;
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    value7 = load<U32>(arg1, 0);
    arg2 = load<U32>(value7, 0);
    word0 = arg2;
    arg2 = load<U32>(arg2, 0) + 1u;
    store<U32>(word0, 0, arg2);
    arg2 = load<U32>(value7, 4) + (arg2 * 40u);
    value8 = load<U32>(value7, 8);
    store<U64>(arg2, 32, load<U64>(value8, 8));
    store<U64>(arg2, 24, load<U64>(value8, 0));
    word0 = load<U32>(value7, 4);
    word1 = load<U32>(value7, 0);
    arg2 = word0 + (load<U32>(word1, 0) * 40u);
    store<U64>(arg2, 56, 1084227584ull);
    store<U64>(arg2, 48, 1084227584ull);
    store<U64>(arg2, 40, 1084227584ull);
    arg2 = load<U32>(value7, 12);
    real1 = load<F32>(arg2, 4);
    store<F32>(arg2, 4, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 20);
    store<F32>(arg2, 20, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 12);
    store<F32>(arg2, 12, __builtin_wasm_max_f32(real1, 0.0f));
    store<F32>(arg2, 0, (load<F32>(arg2, 0) + 5.0f));
    store<F32>(arg2, 16, (load<F32>(arg2, 16) + 5.0f));
    store<F32>(arg2, 8, (load<F32>(arg2, 8) + 5.0f));
    arg2 = load<U32>(value7, 8);
    real1 = load<F32>(arg2, 0) + -5.0f;
    store<F32>(arg2, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg2, 8) + -5.0f;
    store<F32>(arg2, 8, __builtin_wasm_max_f32(real1, 0.0f));
    arg2 = load<U32>(arg3, 0);
    value7 = load<U32>(arg1, 0);
    arg1 = load<U32>(value7, 0);
    word0 = arg1;
    arg1 = load<U32>(arg1, 0) + 1u;
    store<U32>(word0, 0, arg1);
    arg1 = load<U32>(value7, 4) + (arg1 * 40u);
    arg3 = load<U32>(value7, 8);
    store<U64>(arg1, 32, load<U64>(arg3, 8));
    store<U64>(arg1, 24, load<U64>(arg3, 0));
    if (load<U8>(arg2, 4)) {
        arg3 = arg2 + 2808u;
        word0 = load<U32>(value7, 8);
        value5 = load<F32>(word0, 0);
        goto done5;
    }
    arg3 = arg2 + 2808u;
    value3 = load<F32>(arg2, 2808);
    value5 = (value3 + 5.0f) + 5.0f;
    if (load<U8>(arg2, 5)) {
        value8 = load<U32>(arg2, 652);
        if (!value8) goto done4;
        arg1 = load<U32>(arg2, 660);
        value8 = arg1 + (value8 * 52u);
        value4 = F32((F64(value3) * 0.65));
        do {
            if (load<F32>(arg1, 44) == value4) goto done9;
            store<F32>(arg1, 44, value4);
            if (load<U8>(arg1, 4)) {
                store<U8>(arg1, 4, 0u);
            }
            if (!load<U8>(arg1, 16)) goto done9;
            store<U8>(arg1, 16, 0u);
        done9:;
            real0 = value3;
            real1 = paths389(arg1);
            real2 = load<F32>(arg1, 44);
            value6 = real2 * load<F32>(arg1, 40);
            value6 = value6 + value6;
            real2 = value6;
            if (__builtin_fabsf(real2) < 2147483648.0f) {
                word2 = __builtin_wasm_trunc_s_i32_f32(value6);
                goto done11;
            }
            word2 = 2147483648u;
        done11:;
            value6 = ((real0 + (real1 + (F32(S32((word2 << 1)))))) + 5.0f) + 5.0f;
            value5 = U32(value5 < value6) ? value6 : value5;
            arg1 = arg1 + 52u;
            word0 = arg1;
        } while (word0 != value8);
        goto done5;
    }
    arg1 = load<U32>(arg2, 640);
    if (arg1 >= load<U32>(arg2, 652)) goto done4;
    value3 = F32((F64(value3) * 0.65));
    real0 = value3;
    arg1 = load<U32>(arg2, 660) + (arg1 * 52u);
    if (real0 == load<F32>(arg1, 44)) goto done13;
    store<F32>(arg1, 44, value3);
    if (load<U8>(arg1, 4)) {
        store<U8>(arg1, 4, 0u);
    }
    if (!load<U8>(arg1, 16)) goto done13;
    store<U8>(arg1, 16, 0u);
done13:;
    real0 = value5;
    real1 = paths389(arg1);
    real2 = load<F32>(arg1, 44);
    value4 = real2 * load<F32>(arg1, 40);
    value4 = value4 + value4;
    real2 = value4;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value4);
        goto done15;
    }
    word2 = 2147483648u;
done15:;
    value5 = real0 + (real1 + (F32(S32((word2 << 1)))));
done5:;
    value3 = load<F32>(arg3, 0);
done4:;
    word0 = load<U32>(value7, 4);
    word1 = load<U32>(value7, 0);
    arg1 = word0 + (load<U32>(word1, 0) * 40u);
    store<F32>(arg1, 60, value3);
    store<F32>(arg1, 56, value5);
    store<F32>(arg1, 52, value3);
    store<F32>(arg1, 48, value5);
    store<F32>(arg1, 44, value3);
    store<F32>(arg1, 40, value5);
    arg1 = load<U32>(value7, 12);
    store<F32>(arg1, 0, (value5 + load<F32>(arg1, 0)));
    store<F32>(arg1, 16, (value5 + load<F32>(arg1, 16)));
    store<F32>(arg1, 8, (value5 + load<F32>(arg1, 8)));
    value4 = load<F32>(arg1, 4);
    store<F32>(arg1, 4, (U32(value3 > value4) ? value3 : value4));
    value4 = load<F32>(arg1, 20);
    store<F32>(arg1, 20, (U32(value3 > value4) ? value3 : value4));
    value4 = load<F32>(arg1, 12);
    store<F32>(arg1, 12, (U32(value3 > value4) ? value3 : value4));
    arg1 = load<U32>(value7, 8);
    real1 = load<F32>(arg1, 0) - value5;
    store<F32>(arg1, 0, __builtin_wasm_max_f32(real1, 0.0f));
    real1 = load<F32>(arg1, 8) - value5;
    store<F32>(arg1, 8, __builtin_wasm_max_f32(real1, 0.0f));
}

// 原函式 1447
void recordwriters1447(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 2884) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 1448
void recordwriters1448(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 7852) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 1449
void recordwriters1449(U32 input) {
    U32 value1 = 0, value2 = 0, value3 = 0, value4 = 0, value5 = 0, word0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 value12 = 0, value13 = 0, value14 = 0, real0, real1, real2;
    F32 real3;
    value3 = load<U32>(input, 8);
    value1 = load<U32>(input, 0);
    value2 = load<U32>(value1, 0) + 1u;
    store<U32>(value1, 0, value2);
    value5 = load<U32>(input, 4);
    value4 = value5 + (value2 * 40u);
    value1 = value4;
    word0 = value1;
    switch ((load<U32>(value3, 3268) - 1u)) {
        case 0: goto done4;
        case 1: goto done3;
        default: goto done5;
    }
done5:;
    value6 = load<F32>(value1, 40);
    real0 = 0.0f;
    goto done2;
done4:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0) * 0.5f;
    value6 = load<F32>(value1, 40);
    real0 = real0 - (value6 * 0.5f);
    goto done2;
done3:;
    word0 = load<U32>(input, 12);
    real0 = load<F32>(word0, 0);
    value6 = load<F32>(value1, 40);
    real0 = real0 - value6;
done2:;
    value11 = real0;
    value3 = value5 + (value2 * 40u);
    value8 = load<F32>((value3 + 44u), 0u);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
    value1 = load<U32>(input, 16);
    value7 = load<F32>(value1, 28);
    real0 = value7;
    value10 = value11 + load<F32>(value1, 44);
    real1 = value10;
    value12 = load<F32>(value4, 24);
    real3 = value12;
    if (real0 > (real1 + (U32(value6 < value12) ? value6 : real3))) goto done6;
    if ((value7 + load<F32>(value1, 36)) < value10) goto done6;
    value6 = load<F32>(value1, 32);
    real0 = value6;
    value7 = load<F32>(value4, 28);
    real1 = U32(value7 > value8) ? value8 : value7;
    value7 = load<F32>(value1, 48) + value9;
    real2 = value7;
    if (real0 > (real1 + real2)) goto done6;
    if ((value6 + load<F32>(value1, 40)) < value7) goto done6;
    value1 = load<U32>(value1, 24);
    store<U8>(value1, 48, 1u);
    value12 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value8 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value12 + ((value6 * value11) + (value9 * value8))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value7 = load<F32>(value1, 4);
    value10 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value7 * 0.0f) + value10)));
    value12 = value12 * 0.0f;
    store<F32>(value1, 8, (value12 + (value8 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value12 + (value6 + (value8 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value7 * value11) + (value9 * value10))));
    store<F32>(value1, 4, (value14 + (value7 + (value10 * 0.0f))));
    word0 = load<U32>(input, 20);
    value9 = load<F32>(word0, 0);
    word0 = load<U32>(input, 16);
    value1 = load<U32>(word0, 24);
    store<U8>(value1, 48, 1u);
    value10 = load<F32>(value1, 16);
    value6 = load<F32>(value1, 0);
    value12 = -value11;
    value11 = load<F32>(value1, 8);
    store<F32>(value1, 16, (value10 + ((value6 * value12) - (value9 * value11))));
    value13 = load<F32>(value1, 20);
    value14 = value13 * 0.0f;
    value8 = load<F32>(value1, 4);
    value7 = load<F32>(value1, 12);
    store<F32>(value1, 12, (value14 + ((value8 * 0.0f) + value7)));
    value10 = value10 * 0.0f;
    store<F32>(value1, 8, (value10 + (value11 + (value6 * 0.0f))));
    store<F32>(value1, 0, (value10 + (value6 + (value11 * 0.0f))));
    store<F32>(value1, 20, (value13 + ((value8 * value12) - (value7 * value9))));
    store<F32>(value1, 4, (value14 + (value8 + (value7 * 0.0f))));
    value8 = load<F32>(value3, 44);
    value2 = load<U32>(input, 20);
    value9 = load<F32>(value2, 0);
done6:;
    store<F32>(value2, 0, (value8 + value9));
}

// 原函式 1450
U32 recordwriters1450(U32 input) {
    U32 value1 = 0;
    value1 = load<U32>(input, 72);
    store<U32>(input, 72, ((value1 - 1u) | value1));
    value1 = load<U32>(input, 0);
    if (value1 & 8u) {
        store<U32>(input, 0, (value1 | 32u));
        return 4294967295u;
    }
    store<U64>(input, 4, 0ull);
    value1 = load<U32>(input, 44);
    store<U32>(input, 28, value1);
    store<U32>(input, 20, value1);
    store<U32>(input, 16, (value1 + load<U32>(input, 48)));
    return 0u;
}

// 原函式 1452
void recordwriters1452(U32 input) {
    U32 frame = 0;
    F32 value2 = 0, value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0;
    F32 value8 = 0;
    frame = clientmem::pushframe(48);
    if (!load<U8>(6486268u, 0)) {
        store<U8>(frame, 6, 255u);
        store<U8>(frame, 10, 255u);
        store<U16>(frame, 8, 65535u);
        store<U16>(frame, 4, 65535u);
        browserhooks1257(6485804u, 2362232434599ull, (frame + 4u));
        store<U8>(6486268u, 0, 1u);
    }
    store<U64>(frame, 40, load<U64>(input, 16));
    store<U64>(frame, 32, load<U64>(input, 8));
    store<U64>(frame, 24, load<U64>(input, 0));
    store<U8>(input, 48, 1u);
    value2 = load<F32>(input, 16);
    value4 = load<F32>(input, 0);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 8);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 0, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 8, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 16, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    value2 = load<F32>(input, 20);
    value4 = load<F32>(input, 4);
    value5 = value4 * 0.0f;
    value6 = load<F32>(input, 12);
    value3 = value6 * 0.0f;
    value7 = value2 + (value5 + value3);
    value8 = value7 * 0.0f;
    value2 = value2 * 0.0f;
    value3 = value2 + ((value4 * 0.001953125f) + value3);
    value2 = value2 + (value5 + (value6 * 0.001953125f));
    store<F32>(input, 4, (value8 + (value3 + (value2 * 0.0f))));
    store<F32>(input, 12, (value8 + ((value3 * 0.0f) + value2)));
    store<F32>(input, 20, (value7 + ((value3 * -256.0f) + (value2 * -256.0f))));
    store<U32>(frame, 20, 6485804u);
    store<U32>(frame, 16, 6486232u);
    paths787(6486236u, input, (frame + 16u));
    store<U64>(input, 16, load<U64>(frame, 40));
    store<U64>(input, 8, load<U64>(frame, 32));
    store<U64>(input, 0, load<U64>(frame, 24));
    store<U8>(input, 48, 1u);
    clientmem::popframe(frame, 48);
}

// 原函式 1458
void recordwriters1458(U32 arg1, U32 arg2, U32 arg3) {
    U64 value3 = 0, wide1;
    U32 word0, word1;
    arg1 = clientmem::pushframe(16);
    arg2 = load<U32>(arg2, 0);
    word0 = load<U32>(arg2, 112);
    value3 = load<U64>(word0, 0);
    word1 = load<U32>(arg2, 116);
    wide1 = load<U64>(word1, 0);
    store<U64>(arg1, 8, U64(__builtin_rotateleft64(wide1, 32ull)));
    store<U64>(arg1, 0, U64(__builtin_rotateleft64(value3, 32ull)));
    browserhooks436(376458u, arg1);
    __builtin_trap();
    __builtin_unreachable();
}

// 原函式 1459
void recordwriters1459(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, value12 = 0, value13 = 0, value14 = 0;
    F32 value15 = 0, value16 = 0, value17 = 0, real0, real1, real2;
    F32 real3;
    U32 frame = 0, value19 = 0, value20 = 0;
    frame = clientmem::pushframe(48);
    value20 = arg2 + 16u;
    if (load<U8>(arg2, 64)) goto done2;
    store<U64>(frame, 16, 9187343241974906880ull);
    store<U64>(frame, 8, 9187343241974906880ull);
    value6 = __builtin_inff();
    value5 = __builtin_inff();
    value4 = load<F32>(arg2, 96);
    real0 = value4;
    if (!U32(real0 >= 0.0f)) goto done3;
    value19 = load<U32>(arg2, 68);
    if (value19 <= 1u) {
        real2 = load<F32>(arg3, 0);
        real3 = load<F32>(arg2, 748);
        value3 = load<F32>(arg2, 740) * 0.5f;
        value3 = real3 + (value3 + (value3 + load<F32>(arg2, 744)));
        value5 = value4 * (real2 - value3);
        store<F32>(frame, 8, value5);
        value6 = value4 * (load<F32>(arg3, 8) - value3);
        store<F32>(frame, 16, value6);
    }
    switch (value19) {
        case 0: goto done5;
        case 1: goto done3;
        case 2: goto done5;
        default: goto done3;
    }
done5:;
    real2 = load<F32>(arg3, 4);
    real3 = load<F32>(arg2, 748);
    value3 = load<F32>(arg2, 740) * 0.5f;
    value3 = real3 + (value3 + (value3 + load<F32>(arg2, 744)));
    store<F32>(frame, 12, (value4 * (real2 - value3)));
    store<F32>(frame, 20, (value4 * (load<F32>(arg3, 12) - value3)));
done3:;
    value19 = load<U32>(arg2, 8);
    if (!load<U8>(6245084u, 0)) goto done7;
    if (!load<U8>(6245048u, 0)) goto done7;
    widgets1457((frame + 24u), load<U32>(arg2, 12), (frame + 8u));
    goto done6;
done7:;
    buffers1456((frame + 24u), value19, (frame + 8u));
done6:;
    value3 = load<F32>(frame, 32);
    value12 = U32(value3 > value5) ? value3 : value5;
    value8 = load<F32>(frame, 44);
    value13 = load<F32>(frame, 36);
    value9 = load<F32>(frame, 28);
    value4 = 0.0f;
    if (!U32(load<F32>(arg2, 96) >= 0.0f)) goto done8;
    value19 = load<U32>(arg2, 68);
    if (value19 <= 1u) {
        real1 = load<F32>(arg2, 748);
        value3 = load<F32>(arg2, 740) * 0.5f;
        value3 = real1 + (value3 + (value3 + load<F32>(arg2, 744)));
        value12 = value12 + value3;
        value5 = value5 + value3;
        value6 = value6 + value3;
    }
    switch (value19) {
        case 0: goto done10;
        case 1: goto done8;
        case 2: goto done10;
        default: goto done8;
    }
done10:;
    real1 = load<F32>(arg2, 748);
    value3 = load<F32>(arg2, 740) * 0.5f;
    value3 = real1 + (value3 + (value3 + load<F32>(arg2, 744)));
    value13 = value13 + value3;
    value8 = value8 + value3;
    value9 = value9 + value3;
done8:;
    value10 = load<F32>(arg3, 0);
    do {
        value14 = value10;
        value10 = value4;
        real0 = value10;
        value4 = value14;
        real1 = value4;
    } while (real0 > real1);
    value4 = load<F32>(arg3, 4);
    value3 = 0.0f;
    do {
        value15 = value4;
        value4 = value3;
        real0 = value4;
        value3 = value15;
        real1 = value3;
    } while (real0 > real1);
    value3 = load<F32>(arg3, 8);
    do {
        value16 = value3;
        value3 = value7;
        real0 = value3;
        value7 = value16;
        real1 = value7;
    } while (real0 > real1);
    value7 = load<F32>(arg3, 12);
    do {
        value17 = value7;
        value7 = value11;
        real0 = value7;
        value11 = value17;
        real1 = value11;
    } while (real0 > real1);
    store<F32>(arg2, 60, value8);
    store<F32>(arg2, 56, value6);
    store<F32>(arg2, 52, value13);
    store<F32>(arg2, 48, value12);
    store<F32>(arg2, 44, value9);
    store<F32>(arg2, 40, value5);
    store<U64>(arg2, 24, 0ull);
    store<F32>(arg2, 36, (U32(value7 > value8) ? value7 : (U32(value8 > value11) ? value11 : value8)));
    store<F32>(arg2, 32, (U32(value3 > value6) ? value3 : (U32(value6 > value16) ? value16 : value6)));
    store<F32>(arg2, 20, (U32(value4 > value9) ? value4 : (U32(value9 > value15) ? value15 : value9)));
    store<F32>(arg2, 16, (U32(value5 < value10) ? value10 : (U32(value5 > value14) ? value14 : value5)));
    if (load<U8>(arg2, 64)) goto done2;
    store<U8>(arg2, 64, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value20, 0));
    store<U64>(arg1, 16, load<U64>(value20, 16));
    store<U64>(arg1, 8, load<U64>(value20, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1461
U32 recordwriters1461(U32 arg1, U32 arg2, U32 arg3, U32 arg4, U32 arg5) {
    U32 value5 = 0, value6 = 0, word0, word1;
    value5 = recordwriters826(arg1, arg2, arg3);
    word0 = load<U8>(arg4, 0);
    word1 = load<U8>(arg3, 0);
    if (!localization512(word0, word1)) goto done2;
    value6 = U32(load<U8>(arg3, 0));
    store<U8>(arg3, 0, U32(load<U8>(arg4, 0)));
    store<U8>(arg4, 0, value6);
    word0 = load<U8>(arg3, 0);
    word1 = load<U8>(arg2, 0);
    if (!localization512(word0, word1)) {
        ++value5;
        goto done2;
    }
    value6 = U32(load<U8>(arg2, 0));
    store<U8>(arg2, 0, U32(load<U8>(arg3, 0)));
    store<U8>(arg3, 0, value6);
    word0 = load<U8>(arg2, 0);
    word1 = load<U8>(arg1, 0);
    if (!localization512(word0, word1)) {
        value5 = value5 + 2u;
        goto done2;
    }
    value6 = U32(load<U8>(arg1, 0));
    store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
    store<U8>(arg2, 0, value6);
    value5 = value5 + 3u;
done2:;
    word0 = load<U8>(arg5, 0);
    word1 = load<U8>(arg4, 0);
    if (!(!localization512(word0, word1))) {
        value6 = U32(load<U8>(arg4, 0));
        store<U8>(arg4, 0, U32(load<U8>(arg5, 0)));
        store<U8>(arg5, 0, value6);
        word0 = load<U8>(arg4, 0);
        word1 = load<U8>(arg3, 0);
        if (!localization512(word0, word1)) {
            return (value5 + 1u);
        }
        arg5 = U32(load<U8>(arg3, 0));
        store<U8>(arg3, 0, U32(load<U8>(arg4, 0)));
        store<U8>(arg4, 0, arg5);
        word0 = load<U8>(arg3, 0);
        word1 = load<U8>(arg2, 0);
        if (!localization512(word0, word1)) {
            return (value5 + 2u);
        }
        arg4 = U32(load<U8>(arg2, 0));
        store<U8>(arg2, 0, U32(load<U8>(arg3, 0)));
        store<U8>(arg3, 0, arg4);
        word0 = load<U8>(arg2, 0);
        word1 = load<U8>(arg1, 0);
        if (!localization512(word0, word1)) {
            return (value5 + 3u);
        }
        arg3 = U32(load<U8>(arg1, 0));
        store<U8>(arg1, 0, U32(load<U8>(arg2, 0)));
        store<U8>(arg2, 0, arg3);
        word0 = value5 + 4u;
        goto done5;
    }
    word0 = value5;
done5:;
    return word0;
}

// 原函式 1463
void recordwriters1463(U32 arg1, U32 arg2) {
    F64 value2 = 0, value3 = 0;
    F64 minimum;
    F64 minimum2;
    F64 minimum3;
    F64 minimum4;
    F64 minimum5;
    F64 minimum6;
    F64 minimum7;
    F32 value4 = 0, real0;
    U32 frame = 0, value6 = 0, value7 = 0, word0, word1;
    word0 = load<U32>(arg1, 0);
    word0 = load<U32>(word0, 4);
    arg1 = load<U32>(word0, 0);
    frame = clientmem::pushframe(16);
    if (load<U8>(arg2, 916)) {
        if (!load<U8>(arg2, 36)) goto done5;
        real0 = load<F32>(arg2, 56);
        value4 = real0 * load<F32>(arg2, 32);
        if (value4 <= 0.0f) goto done5;
        if (value4 < 1.0f) {
            value2 = load<F64>(arg1, 168);
            if (value4 != 1.0f) {
                value3 = value2 * F64(value4);
                minimum = __builtin_wasm_min_f64(value3, 1.0);
                value3 = U32(value3 < 0.0) ? 0.0 : minimum;
                store<F64>(arg1, 168, value3);
                setopacity(load<U32>(arg1, 228), F32(value3));
            }
            word0 = arg1;
            goto done6;
        }
        word0 = 0u;
    done6:;
        value6 = word0;
        store<U8>(frame, 14, U32(load<U8>(arg2, 30)));
        store<U16>(frame, 12, U32(load<U16>(arg2, 28)));
        setfillcolor(arg1, (frame + 12u));
        value7 = owners382((arg2 + 488u));
        if (load<U32>(value7, 0) != 4294967295u) {
            applytransform(arg1);
            word0 = load<U32>(arg1, 228);
            word1 = load<U32>(value7, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(arg2, 876)));
        }
        if (!U32(value4 < 1.0f)) goto done5;
        minimum2 = __builtin_wasm_min_f64(value2, 1.0);
        value2 = U32(value2 < 0.0) ? 0.0 : minimum2;
        store<F64>(value6, 168, value2);
        setopacity(load<U32>(value6, 228), F32(value2));
    done5:;
        if (!load<U8>(arg2, 24)) goto done2;
        real0 = load<F32>(arg2, 56);
        value4 = real0 * load<F32>(arg2, 20);
        if (value4 <= 0.0f) goto done2;
        if (value4 < 1.0f) {
            value2 = load<F64>(arg1, 168);
            if (value4 != 1.0f) {
                value3 = value2 * F64(value4);
                minimum3 = __builtin_wasm_min_f64(value3, 1.0);
                value3 = U32(value3 < 0.0) ? 0.0 : minimum3;
                store<F64>(arg1, 168, value3);
                setopacity(load<U32>(arg1, 228), F32(value3));
            }
            word0 = arg1;
            goto done9;
        }
        word0 = 0u;
    done9:;
        value6 = word0;
        store<U8>(frame, 10, U32(load<U8>(arg2, 18)));
        store<U16>(frame, 8, U32(load<U16>(arg2, 16)));
        setfillcolor(arg1, (frame + 8u));
        value7 = owners382((arg2 + 60u));
        if (load<U32>(value7, 0) != 4294967295u) {
            applytransform(arg1);
            word0 = load<U32>(arg1, 228);
            word1 = load<U32>(value7, 0);
            fillstoredpath(word0, word1, U32(!load<U8>(arg2, 448)));
        }
        if (value4 < 1.0f) goto done3;
        goto done2;
    }
    if (!load<U8>(arg2, 24)) goto done12;
    real0 = load<F32>(arg2, 56);
    value4 = real0 * load<F32>(arg2, 20);
    if (value4 <= 0.0f) goto done12;
    if (value4 < 1.0f) {
        value2 = load<F64>(arg1, 168);
        if (value4 != 1.0f) {
            value3 = value2 * F64(value4);
            minimum4 = __builtin_wasm_min_f64(value3, 1.0);
            value3 = U32(value3 < 0.0) ? 0.0 : minimum4;
            store<F64>(arg1, 168, value3);
            setopacity(load<U32>(arg1, 228), F32(value3));
        }
        word0 = arg1;
        goto done13;
    }
    word0 = 0u;
done13:;
    value6 = word0;
    store<U8>(frame, 6, U32(load<U8>(arg2, 18)));
    store<U16>(frame, 4, U32(load<U16>(arg2, 16)));
    setfillcolor(arg1, (frame + 4u));
    value7 = owners382((arg2 + 60u));
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg2, 448)));
    }
    if (!U32(value4 < 1.0f)) goto done12;
    minimum5 = __builtin_wasm_min_f64(value2, 1.0);
    value2 = U32(value2 < 0.0) ? 0.0 : minimum5;
    store<F64>(value6, 168, value2);
    setopacity(load<U32>(value6, 228), F32(value2));
done12:;
    if (!load<U8>(arg2, 36)) goto done2;
    real0 = load<F32>(arg2, 56);
    value4 = real0 * load<F32>(arg2, 32);
    if (value4 <= 0.0f) goto done2;
    if (value4 < 1.0f) {
        value2 = load<F64>(arg1, 168);
        if (value4 != 1.0f) {
            value3 = value2 * F64(value4);
            minimum6 = __builtin_wasm_min_f64(value3, 1.0);
            value3 = U32(value3 < 0.0) ? 0.0 : minimum6;
            store<F64>(arg1, 168, value3);
            setopacity(load<U32>(arg1, 228), F32(value3));
        }
        word0 = arg1;
        goto done16;
    }
    word0 = 0u;
done16:;
    value6 = word0;
    store<U8>(frame, 2, U32(load<U8>(arg2, 30)));
    store<U16>(frame, 0, U32(load<U16>(arg2, 28)));
    setfillcolor(arg1, frame);
    value7 = owners382((arg2 + 488u));
    if (load<U32>(value7, 0) != 4294967295u) {
        applytransform(arg1);
        word0 = load<U32>(arg1, 228);
        word1 = load<U32>(value7, 0);
        fillstoredpath(word0, word1, U32(!load<U8>(arg2, 876)));
    }
    if (!U32(value4 < 1.0f)) goto done2;
done3:;
    minimum7 = __builtin_wasm_min_f64(value2, 1.0);
    value2 = U32(value2 < 0.0) ? 0.0 : minimum7;
    store<F64>(value6, 168, value2);
    setopacity(load<U32>(value6, 228), F32(value2));
done2:;
    clientmem::popframe(frame, 16);
}

// 原函式 1465
void recordwriters1465(U32 arg1, U32 arg2, U32 arg3) {
    U32 frame = 0, value4 = 0, value5 = 0;
    F32 value6 = 0, value7 = 0, value8 = 0, value9 = 0, value10 = 0, value11 = 0;
    F32 maximum;
    F32 maximum2;
    F32 maximum3;
    F32 value12 = 0, value13 = 0, value14 = 0, value15 = 0, value16 = 0, value17 = 0;
    F32 maximum4;
    F32 value18 = 0, value19 = 0, value20 = 0, value21 = 0, value22 = 0, value23 = 0;
    F32 value24 = 0, value25 = 0, value26 = 0, value27 = 0, value28 = 0, value29 = 0;
    F32 value30 = 0, value31 = 0, value32 = 0, value33 = 0, value34 = 0, value35 = 0;
    F32 value36 = 0, value37 = 0, value38 = 0, value39 = 0, value40 = 0, value41 = 0;
    F32 value42 = 0, value43 = 0, value44 = 0, value45 = 0;
    F32 maximum5;
    F32 maximum6;
    frame = clientmem::pushframe(48);
    value5 = arg2 + 10448u;
    if (load<U8>(arg2, 10672)) goto done2;
    value31 = load<F32>(arg3, 0);
    value6 = load<F32>(arg3, 4);
    value32 = load<F32>(arg3, 8);
    value10 = load<F32>(arg3, 12);
    maximum = __builtin_wasm_max_f32((value10 + -20.0f), 0.0f);
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value32 + -20.0f), 0.0f)));
    maximum2 = __builtin_wasm_max_f32((value6 + -20.0f), 0.0f);
    store<F32>(frame, 12, maximum2);
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value31 + -20.0f), 0.0f)));
    arg3 = frame + 24u;
    value4 = frame + 8u;
    recordwriters955(arg3, (arg2 + 8u), value4);
    value17 = load<F32>(frame, 28);
    value33 = load<F32>(frame, 32);
    value40 = load<F32>(frame, 36);
    value41 = load<F32>(frame, 44);
    value18 = load<F32>(frame, 24);
    value19 = load<F32>(frame, 40);
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 12, maximum2);
    value19 = value19 + 20.0f;
    maximum3 = __builtin_wasm_max_f32((value32 - value19), 0.0f);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((maximum3 + -20.0f), 0.0f)));
    value18 = value18 + 20.0f;
    maximum4 = __builtin_wasm_max_f32((value31 - value18), 0.0f);
    store<F32>(frame, 8, (__builtin_wasm_max_f32((maximum4 + -20.0f), 0.0f)));
    recordwriters955(arg3, (arg2 + 2096u), value4);
    value20 = load<F32>(frame, 28);
    value34 = load<F32>(frame, 32);
    value42 = load<F32>(frame, 36);
    value43 = load<F32>(frame, 44);
    value21 = load<F32>(frame, 24);
    value22 = load<F32>(frame, 40);
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 12, maximum2);
    value22 = value22 + 20.0f;
    value13 = __builtin_wasm_max_f32((maximum3 - value22), 0.0f);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value13 + -20.0f), 0.0f)));
    value21 = value21 + 20.0f;
    value14 = __builtin_wasm_max_f32((maximum4 - value21), 0.0f);
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value14 + -20.0f), 0.0f)));
    recordwriters955(arg3, (arg2 + 4184u), value4);
    value23 = load<F32>(frame, 28);
    value35 = load<F32>(frame, 32);
    value44 = load<F32>(frame, 36);
    value45 = load<F32>(frame, 44);
    value24 = load<F32>(frame, 24);
    value25 = load<F32>(frame, 40);
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 12, maximum2);
    value25 = value25 + 20.0f;
    value15 = __builtin_wasm_max_f32((value13 - value25), 0.0f);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((value15 + -20.0f), 0.0f)));
    value24 = value24 + 20.0f;
    value16 = __builtin_wasm_max_f32((value14 - value24), 0.0f);
    store<F32>(frame, 8, (__builtin_wasm_max_f32((value16 + -20.0f), 0.0f)));
    recordwriters955(arg3, (arg2 + 6272u), value4);
    value26 = load<F32>(frame, 28);
    value36 = load<F32>(frame, 32);
    value27 = load<F32>(frame, 36);
    value28 = load<F32>(frame, 44);
    value29 = load<F32>(frame, 24);
    value9 = load<F32>(frame, 40);
    store<F32>(frame, 20, maximum);
    store<F32>(frame, 12, maximum2);
    value7 = value9 + 20.0f;
    maximum5 = __builtin_wasm_max_f32((value15 - value7), 0.0f);
    store<F32>(frame, 16, (__builtin_wasm_max_f32((maximum5 + -20.0f), 0.0f)));
    value8 = value29 + 20.0f;
    maximum6 = __builtin_wasm_max_f32((value16 - value8), 0.0f);
    store<F32>(frame, 8, (__builtin_wasm_max_f32((maximum6 + -20.0f), 0.0f)));
    recordwriters955(arg3, (arg2 + 8360u), value4);
    value37 = load<F32>(frame, 24);
    value30 = load<F32>(frame, 28);
    value38 = load<F32>(frame, 32);
    value9 = load<F32>(frame, 36);
    value39 = load<F32>(frame, 40);
    value29 = load<F32>(frame, 44) + 20.0f;
    store<F32>(arg2, 10668, value29);
    value39 = value39 + 20.0f;
    store<F32>(arg2, 10664, value39);
    value9 = value9 + 20.0f;
    store<F32>(arg2, 10660, value9);
    value38 = value38 + 20.0f;
    store<F32>(arg2, 10656, value38);
    value30 = value30 + 20.0f;
    store<F32>(arg2, 10652, value30);
    value37 = value37 + 20.0f;
    store<F32>(arg2, 10648, value37);
    store<F32>(arg2, 10644, value10);
    store<F32>(arg2, 10640, maximum5);
    store<F32>(arg2, 10636, value6);
    store<F32>(arg2, 10632, maximum6);
    value28 = value28 + 20.0f;
    store<F32>(arg2, 10628, value28);
    store<F32>(arg2, 10624, value7);
    value27 = value27 + 20.0f;
    store<F32>(arg2, 10620, value27);
    value36 = value36 + 20.0f;
    store<F32>(arg2, 10616, value36);
    value26 = value26 + 20.0f;
    store<F32>(arg2, 10612, value26);
    store<F32>(arg2, 10608, value8);
    store<F32>(arg2, 10604, value10);
    store<F32>(arg2, 10600, value15);
    store<F32>(arg2, 10596, value6);
    store<F32>(arg2, 10592, value16);
    value15 = value45 + 20.0f;
    store<F32>(arg2, 10588, value15);
    store<F32>(arg2, 10584, value25);
    value16 = value44 + 20.0f;
    store<F32>(arg2, 10580, value16);
    value35 = value35 + 20.0f;
    store<F32>(arg2, 10576, value35);
    value23 = value23 + 20.0f;
    store<F32>(arg2, 10572, value23);
    store<F32>(arg2, 10568, value24);
    store<F32>(arg2, 10564, value10);
    store<F32>(arg2, 10560, value13);
    store<F32>(arg2, 10556, value6);
    store<F32>(arg2, 10552, value14);
    value13 = value43 + 20.0f;
    store<F32>(arg2, 10548, value13);
    store<F32>(arg2, 10544, value22);
    value14 = value42 + 20.0f;
    store<F32>(arg2, 10540, value14);
    value34 = value34 + 20.0f;
    store<F32>(arg2, 10536, value34);
    value20 = value20 + 20.0f;
    store<F32>(arg2, 10532, value20);
    store<F32>(arg2, 10528, value21);
    store<F32>(arg2, 10524, value10);
    store<F32>(arg2, 10520, maximum3);
    store<F32>(arg2, 10516, value6);
    store<F32>(arg2, 10512, maximum4);
    value11 = value41 + 20.0f;
    store<F32>(arg2, 10508, value11);
    store<F32>(arg2, 10504, value19);
    value12 = value40 + 20.0f;
    store<F32>(arg2, 10500, value12);
    value33 = value33 + 20.0f;
    store<F32>(arg2, 10496, value33);
    value17 = value17 + 20.0f;
    store<F32>(arg2, 10492, value17);
    store<F32>(arg2, 10488, value18);
    store<F32>(arg2, 10484, value10);
    store<F32>(arg2, 10480, value32);
    store<F32>(arg2, 10476, value6);
    store<F32>(arg2, 10472, value31);
    store<F32>(arg2, 10464, (((((value19 + 0.0f) + value22) + value25) + value7) + value39));
    store<F32>(arg2, 10456, (((((value33 + 0.0f) + value34) + value35) + value36) + value38));
    store<F32>(arg2, 10448, (((((value18 + 0.0f) + value21) + value24) + value8) + value37));
    value6 = U32(value11 > 0.0f) ? value11 : 0.0f;
    value6 = U32(value6 < value13) ? value13 : value6;
    value6 = U32(value6 < value15) ? value15 : value6;
    value6 = U32(value6 < value28) ? value28 : value6;
    store<F32>(arg2, 10468, (U32(value6 < value29) ? value29 : value6));
    value6 = U32(value12 > 0.0f) ? value12 : 0.0f;
    value6 = U32(value6 < value14) ? value14 : value6;
    value6 = U32(value6 < value16) ? value16 : value6;
    value6 = U32(value6 < value27) ? value27 : value6;
    store<F32>(arg2, 10460, (U32(value6 < value9) ? value9 : value6));
    value6 = U32(value17 > 0.0f) ? value17 : 0.0f;
    value6 = U32(value6 < value20) ? value20 : value6;
    value6 = U32(value6 < value23) ? value23 : value6;
    value6 = U32(value6 < value26) ? value26 : value6;
    store<F32>(arg2, 10452, (U32(value6 < value30) ? value30 : value6));
    if (load<U8>(arg2, 10672)) goto done2;
    store<U8>(arg2, 10672, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value5, 0));
    store<U64>(arg1, 16, load<U64>(value5, 16));
    store<U64>(arg1, 8, load<U64>(value5, 8));
    clientmem::popframe(frame, 48);
}

// 原函式 1467
void recordwriters1467(U32 arg1, U32 arg2, U32 arg3) {
    F32 value3 = 0, value4 = 0, value5 = 0, value6 = 0, value7 = 0, value8 = 0;
    F32 value9 = 0, value10 = 0, value11 = 0, real0;
    F32 maximum;
    F32 maximum2;
    F32 real1, real2;
    F32 maximum3;
    F32 maximum4;
    U32 value14 = 0, word0, word1, word2;
    value14 = arg2 + 1040u;
    if (load<U8>(arg2, 1224)) goto done2;
    value10 = load<F32>(arg3, 12);
    value3 = load<F32>(arg3, 8);
    value9 = load<F32>(arg3, 4);
    value5 = load<F32>(arg3, 0);
    localization1466((arg2 + 4u));
    real0 = paths389((arg2 + 8u));
    value8 = load<F32>(arg2, 52);
    value6 = value8 * load<F32>(arg2, 48);
    value6 = value6 + value6;
    if (__builtin_fabsf(value6) < 2147483648.0f) {
        word1 = __builtin_wasm_trunc_s_i32_f32(value6);
        goto done3;
    }
    word1 = 2147483648u;
done3:;
    value6 = real0 + (F32(S32((word1 << 1))));
    value7 = value6;
    real0 = value7;
    value8 = F32((F64(value8) * 1.4));
    value4 = value8;
    real0 = value4;
    if (value5 < value6) {
        value7 = value5 / value6;
        value4 = value7 * value8;
        value7 = value6 * value7;
    }
    if (value4 > value9) {
        value11 = value9 / value4;
        value4 = value4 * value11;
        value7 = value7 * value11;
    }
    localization2105((arg2 + 56u));
    value11 = paths389((arg2 + 60u));
    store<U64>(arg2, 1216, 4751297607996276736ull);
    store<U64>(arg2, 1208, 4751297607996276736ull);
    store<U64>(arg2, 1200, 4751297607996276736ull);
    store<F32>(arg2, 1192, value3);
    store<F32>(arg2, 1184, value5);
    store<U64>(arg2, 1176, 4715268809856909312ull);
    store<U64>(arg2, 1168, 4715268809856909312ull);
    store<U64>(arg2, 1160, 4715268809856909312ull);
    store<F32>(arg2, 1152, value3);
    store<F32>(arg2, 1144, value5);
    maximum = __builtin_wasm_max_f32((value10 - value8), 0.0f);
    store<F32>(arg2, 1116, maximum);
    store<F32>(arg2, 1112, value3);
    maximum2 = __builtin_wasm_max_f32((value9 - value4), 0.0f);
    store<F32>(arg2, 1108, maximum2);
    store<F32>(arg2, 1104, value5);
    store<F32>(arg2, 1100, value8);
    store<F32>(arg2, 1096, value6);
    store<F32>(arg2, 1092, value8);
    store<F32>(arg2, 1088, value6);
    store<F32>(arg2, 1084, value4);
    store<F32>(arg2, 1080, value7);
    store<F32>(arg2, 1076, value10);
    store<F32>(arg2, 1072, value3);
    store<F32>(arg2, 1068, value9);
    store<F32>(arg2, 1064, value5);
    value3 = load<F32>(arg2, 104);
    value5 = F32((F64(value3) * 1.4));
    store<F32>(arg2, 1140, value5);
    store<F32>(arg2, 1132, value5);
    store<F32>(arg2, 1124, value5);
    value9 = __builtin_wasm_max_f32((maximum - value5), 0.0f);
    store<F32>(arg2, 1156, value9);
    value10 = __builtin_wasm_max_f32((maximum2 - value5), 0.0f);
    store<F32>(arg2, 1148, value10);
    word0 = arg2;
    real1 = value11;
    value3 = value3 * load<F32>(arg2, 100);
    value3 = value3 + value3;
    real2 = value3;
    if (__builtin_fabsf(real2) < 2147483648.0f) {
        word2 = __builtin_wasm_trunc_s_i32_f32(value3);
        goto done7;
    }
    word2 = 2147483648u;
done7:;
    value3 = real1 + (F32(S32((word2 << 1))));
    store<F32>(word0, 1136, value3);
    store<F32>(arg2, 1128, value3);
    store<F32>(arg2, 1120, value3);
    value8 = (((value8 + 0.0f) + value5) + 15.0f) + 30.0f;
    store<F32>(arg2, 1060, value8);
    store<F32>(arg2, 1052, value8);
    store<F32>(arg2, 1044, ((((value4 + 0.0f) + value5) + 15.0f) + 30.0f));
    store<F32>(arg2, 1196, (__builtin_wasm_max_f32((value9 + -15.0f), 0.0f)));
    store<F32>(arg2, 1188, (__builtin_wasm_max_f32((value10 + -15.0f), 0.0f)));
    value4 = U32(value6 > 0.0f) ? value6 : 0.0f;
    maximum3 = __builtin_wasm_max_f32((U32(value3 > value4) ? value3 : value4), 0.0f);
    value4 = __builtin_wasm_max_f32(maximum3, 100.0f);
    store<F32>(arg2, 1056, value4);
    store<F32>(arg2, 1048, value4);
    value4 = U32(value7 > 0.0f) ? value7 : 0.0f;
    maximum4 = __builtin_wasm_max_f32((U32(value3 > value4) ? value3 : value4), 0.0f);
    store<F32>(arg2, 1040, __builtin_wasm_max_f32(maximum4, 100.0f));
    if (load<U8>(arg2, 1224)) goto done2;
    store<U8>(arg2, 1224, 1u);
done2:;
    store<U64>(arg1, 0, load<U64>(value14, 0));
    store<U64>(arg1, 16, load<U64>(value14, 16));
    store<U64>(arg1, 8, load<U64>(value14, 8));
}
